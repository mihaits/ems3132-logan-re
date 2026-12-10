#!/usr/bin/env python3
"""Calibration-only flasher over K-line that keeps the EEPROM area (history, adaptations, immobilizer pairing).

Session (one ignition cycle, KKL cable, ignition on, engine OFF; re/e2/FIRMWARE.md 13.2-13.4):
  1. 5-baud init, 21 F0/F1: the unit's own seed constant; no key unless it equals SEED_CONST.
  2. 27 FD -> seed, 27 FE <level-2 key> sent ONCE -> 67 FE (grant FD0A.8). The ECU is now in the boot loop.
  3. 3D x8 + 31 FA 00: l2_cal_erase.py, which erases ONLY the calibration sector 0x8000-0xFFFF (cal 0x7FF2 := 0
     first) and sets the boot's own "calibration erased" + level-1 flags, then returns to the boot loop.
     Poll 31 81 01 -> 02 (04 = erase failed).
  4. 34 81 AH AM AL N <data> <~CRC-16/X.25 lo hi>: every 48-byte block of cal 0x8000-0xFFEF that is not all FF.
     74 02 = written, 74 04 = flash write failed (stop), 74 0A = frame CRC bad (re-send).
  5. 31 82 00, poll 31 82 01 -> 02: the boot's own CRC check of boot, program and calibration (stamps).
  6. 35 80 read-back of every written block, compared with the image.
  7. 34 83 00 00 00 30 <48-byte programming record>: next history slot, then the boot sets cal 0x7FF2 = F0.
     Only after this does the ECU start the application again.
Any stop before step 7 leaves cal 0x7FF2 = 0: the ECU powers up in the boot loader and can be flashed again over the
K-line (this tool again, or the boot's standard 31 81 81 path). Program sectors and the EEPROM area are never erased
or written. Note: the boot accepts 34 82 to program addresses once the calibration is erased (FD0A.2), even with the
program not erased (handler 0x0EDA), so only this tool's block plan keeps a calibration run off the program.

--program (program patches): step 3 uses the l2_prog_erase payload (l2_cal_erase.py --program), which erases the
calibration sector first (cal 0x7FF2 invalid before any program byte is touched) and then the three program sectors
0x10000-0x3FFFF with the boot's own group-2 step; step 4 also writes every non-blank program block with 34 82 and
step 6 reads them back. ~165 KB of program: ~8 min writing + ~8 min read-back. Program bytes may differ from the
reference read only inside PROGRAM_SITES (reviewed patch sites + the program CRC stamp): start-up, task 11, the K-line
path and the seed gates stay as they are, so the boot loader stays reachable (re/e2/FIRMWARE.md 13.3). The EEPROM
area and the boot block are still never erased or written.

After the run: ignition OFF ~30 s, then `--stage check` (5-baud init, 21 80 = image, 27 FD answered, no key), then
ignition off again and start the engine. Image rules: 256 KB, program + boot identical to the reference full read,
calibration CRC stamp recomputes, only cal 0x0000-0x7FEF may differ (0x7FF0-0x7FFF are the boot's flags).

  python3 -I projects/dumper_flasher/flash_write.py --selftest                       # offline, boot code emulated
  python3 -I projects/dumper_flasher/flash_write.py --image IMG --port kkl:/dev/ttyUSB0 --dry-run   # checks only
  python3 -I projects/dumper_flasher/flash_write.py --image IMG --emulate      # the whole session for IMG, offline
  add --program to each of these for an image with program patches (PROGRAM_SITES)
  python3 -I projects/dumper_flasher/flash_write.py --image IMG --port kkl:/dev/ttyUSB0             # write
  python3 -I projects/dumper_flasher/flash_write.py --image IMG --port kkl:/dev/ttyUSB0 --stage check
"""
import argparse
import os
import re
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "projects", "security_verifier"))
sys.path.insert(0, HERE)
import ems3132_keygen as kg          # noqa: E402
import l2_cal_erase as ce            # noqa: E402
import l2_dump as ld                 # noqa: E402

SIZE = 0x40000
REFERENCE = os.path.join(HERE, "dumps", "car_8200483739_full.bin")
CAL_LO, CAL_HI = 0x8000, 0xFFF0       # 34 81 / 35 80 window for calibration: [CAL_LO, CAL_HI)
BLOCK = 48
SECTORS = ((0x0000, 0x4000), (0x4000, 0x6000), (0x6000, 0x8000), (0x8000, 0x10000),
           (0x10000, 0x20000), (0x20000, 0x30000), (0x30000, 0x40000))      # AM29F200 bottom-boot
SITE = b"DIY-K-LINE"                  # 10 ASCII bytes in the programming record (bytes 29-38)
ALLOWED_SIDS = {0x10, 0x21, 0x27, 0x31, 0x34, 0x35, 0x3D, 0x82}
PROG_LO = 0x10000                     # 34 82 / 35 80 window for program: [PROG_LO, SIZE)
# The only program bytes --program lets differ from the car's read: [start, end) file offsets, each reviewed.
PROGRAM_SITES = [
    (0x10010, 0x10012, "program CRC stamp 0x110010"),
    (0x3BA1C, 0x3BA20, "two_step --trigger wot: bmov FD6C.1 source in vss_pulse_monitor 0x13BA1C"),
    (0x14EF0, 0x14F48, "two_step --cut spark: coil A factory spark-cut test block 0x114EF0"),
    (0x1549C, 0x154F4, "two_step --cut spark: coil B factory spark-cut test block 0x11549C"),
]
log = LOG = ld.log


def x25(data):
    c = 0xFFFF
    for b in data:
        c ^= b
        for _ in range(8):
            c = (c >> 1) ^ 0x8408 if c & 1 else c >> 1
    return c ^ 0xFFFF


def with_crc(frame):
    """Append ~CRC-16/X.25 low byte first: the boot checks the residue 0xF0B8 over the whole frame."""
    c = x25(frame)
    return bytes(frame) + bytes([c & 0xFF, c >> 8])


def write_frame(addr, data):
    """34 81 for calibration, 34 82 for program (needs FD0A.3, set only by the program-erase payload)."""
    return with_crc(bytes([0x34, 0x82 if addr >= PROG_LO else 0x81, addr >> 16, addr >> 8 & 0xFF, addr & 0xFF,
                           len(data)]) + data)


def blocks_to_write(img, program=False):
    """(address, <= 48 bytes) for every block of [CAL_LO, CAL_HI), and with program of [PROG_LO, SIZE), that is not
    blank after the erase."""
    out = []
    for lo, hi in ((CAL_LO, CAL_HI),) + (((PROG_LO, SIZE),) if program else ()):
        for a in range(lo, hi, BLOCK):
            d = bytes(img[a:min(a + BLOCK, hi)])
            if d != b"\xff" * len(d):
                out.append((a, d))
    return out


def program_diff(img, ref):
    return [a for a in range(PROG_LO, SIZE) if img[a] != ref[a]]


def check_image(img, ref, program=False):
    """Offline rules; returns a list of problems (empty = OK) and a one-line description."""
    bad = []
    if len(img) != SIZE:
        return ["image is %d bytes, not 256 KB" % len(img)], ""
    if img[:0x4000] != ref[:0x4000]:
        bad.append("boot block differs from the reference read (this tool never writes it)")
    if img[0x4000:0x8000] != ref[0x4000:0x8000]:
        bad.append("EEPROM area 0x4000-0x7FFF differs from the reference read (this tool never writes it)")
    pd = program_diff(img, ref)
    if pd and not program:
        bad.append("program differs from the reference read in %d bytes (calibration-only run: add --program)" % len(pd))
    outside = [a for a in pd if not any(s <= a < e for s, e, _ in PROGRAM_SITES)]
    if program and outside:
        bad.append("program differs outside the reviewed patch sites at %s (PROGRAM_SITES)"
                   % ", ".join("0x%X" % (0x100000 + a) for a in outside[:8]))
    if img[0xFFF0:0x10000] != ref[0xFFF0:0x10000]:
        bad.append("cal 0x7FF0-0x7FFF differ from the reference (the boot owns them)")
    st, cs = ld.stamps(img)[2]
    if st != cs:
        bad.append("calibration CRC stamp 0x%04X stored, 0x%04X computed: fix the stamp first" % (st, cs))
    for name, (s, c) in zip(("boot", "program"), ld.stamps(img)[:2]):
        if c is not None and s != c:
            bad.append("%s CRC stamp 0x%04X stored, 0x%04X computed" % (name, s, c))
    diff = sum(1 for a in range(CAL_LO, CAL_HI) if img[a] != ref[a])
    desc = "stock mirror (calibration = the car's read)" if diff == 0 else "%d calibration bytes differ from the car's read" % diff
    if pd:
        sites = sorted({n for a in pd for s, e, n in PROGRAM_SITES if s <= a < e})
        desc += "; %d program bytes differ (%s)" % (len(pd), "; ".join(sites))
    return bad, desc


def progrec(img, old_records, now=None):
    """48-byte programming record for 34 83: bytes 0-21 = the image's LID 0x80 ident (cal 0x235C-0x2371), the
    rest after the car's plant record; site SITE, next sequence number, date BCD; byte 45 left 0xFF (the boot
    writes the 0x5C marker itself after both halves are programmed); bytes 46-47 = ~CRC-16/X.25 over 0-45 with
    the marker in place."""
    t = time.localtime(now)
    last = old_records[-1]
    bcd = lambda v: (v // 10) << 4 | v % 10
    r = bytearray(last)
    r[0:22] = img[0x8000 + 0x235C:0x8000 + 0x2372]
    r[29:39] = SITE
    r[39] = last[39] + 1
    r[40:45] = bytes(bcd(v) for v in (t.tm_year % 100, t.tm_mon, t.tm_mday, t.tm_hour, t.tm_min))
    r[45] = 0x5C
    c = x25(r[:46])
    r[46:48] = bytes([c & 0xFF, c >> 8])
    r[45] = 0xFF
    return bytes(r)


def records(img):
    """Valid programming records (48 bytes each) at boot 0x3D74."""
    out = []
    for i in range(8):
        r = img[0x3D74 + 0x30 * i:0x3D74 + 0x30 * i + 0x30]
        if r[45] == 0x5C:
            out.append(bytes(r))
    return out


# ---------------------------------------------------------------- offline ECU (selftest)

class FlashSim:
    """The boot loop in the emulator: requests go through the boot's own dispatcher 0x04B8, post-response jobs
    through 0x0624, the 31 82 CRC check through the boot's background checker 0x2810. The flash chip is modelled
    at the boot's two hardware primitives: 0x269C sector erase and 0x24CC program (both check the unlock and write
    keys, program only clears bits, both zero RAM 0xE000-0xE137 like the real ones). The payload runs from Ghidra's
    independent decode of its RAM image (l2_cal_erase_ghidra.s)."""
    def __init__(self, image, fast_check=False, program=False):
        import emu_boot as eb
        self.eb = eb
        prog, nxt = eb.load_listing()
        self.e = e = eb.Emu(bytes(image), prog, nxt)
        eb.boot_state(e)
        e.w16(0xFD06, 0)                                      # application mode until the seed request
        e.w16(0xFE00, 0x42); e.w16(0xFE02, 0x44); e.w16(0xFE04, 0x43)   # DPP0-2 as the boot sets them (0x19FA)
        e.stubs.discard(0x0732)                                # flash byte writes go through the model
        e.hooks[0x269C] = self.hw_erase
        e.hooks[0x24CC] = self.hw_program
        self.erased, self.programmed, self.fast_check = [], 0, fast_check
        self.payload = {}
        for l in open(ce.fixture(program)):
            m = re.match(r"([0-9a-f]{6}):\s+(\S+)\s*(.*)$", l.strip())
            if m:
                self.payload[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())

    # -- flash chip
    def keys_ok(self):
        m = self.e.mem
        return m[0xFCD0] in (0x53, 0x65) and m[0xFCD1] in (0xAC, 0x96) and m[0xFCD2] == 0xF0 and m[0xFCD3] == 0x5A

    def target(self):
        off, seg = self.e.r16(0xFC8C), self.e.r16(0xFC8E)
        return ((seg - 0x10) if seg >= 0x10 else seg) << 16 | off

    def flash_set(self, o, v):
        self.e.mem[0x100000 + o] = v
        if o < 0x4000:
            self.e.mem[o] = v

    def wipe_ram(self):
        e = self.e
        e.mem[ce.WIPED[0]:ce.WIPED[1]] = bytes(ce.WIPED[1] - ce.WIPED[0])
        for a in [a for a in e.prog if ce.WIPED[0] <= a < ce.WIPED[1]]:
            del e.prog[a]                                      # code there is gone
        self.relink()

    def relink(self):
        addrs = sorted(self.e.prog)
        self.e.nxt = {a: b for a, b in zip(addrs, addrs[1:])}

    def hw_erase(self):
        e, o = self.e, self.target()
        if self.keys_ok():
            s = next(s for s in SECTORS if s[0] <= o < s[1])
            for a in range(*s):
                self.flash_set(a, 0xFF)
            self.erased.append(s)
            e.w16(0xFD06, e.r16(0xFD06) | 2)
        else:
            e.w16(0xFD06, e.r16(0xFD06) & ~2)
        self.wipe_ram()

    def hw_program(self):
        e, o = self.e, self.target()
        src, n = e.phys(e.r16(0xFC90)), e.r16(0xFC92) & 0xFF
        ok = self.keys_ok()
        if ok:
            for i in range(n):
                d = e.mem[src + i]
                v = e.mem[0x100000 + o + i] & d
                self.flash_set(o + i, v)
                ok &= v == d
            self.programmed += n
        e.w16(0xFD06, (e.r16(0xFD06) & ~1) | int(ok))
        self.wipe_ram()

    def flash(self):
        return bytes(self.e.mem[0x100000:0x140000])

    # -- link interface (as l2_dump.KLine)
    def connect(self): pass
    def close(self): pass

    def send(self, p, timeout=1.5):
        e, eb = self.e, self.eb
        p = bytes(p)
        if p[:2] == b"\x27\xfd":
            e.w16(0xFD06, 1 << 4)                              # accepted seed request: the boot loop takes over
            return bytes(eb.request_seed(e, 0xFD, 0x1234))
        if p[0] == 0x3D:                                       # RAM download: also load the decoded code
            pass
        e.mem[0xFC1D:0xFC1D + len(p)] = p
        e.w8(0xFC5C, len(p))
        e.call(0x04B8)
        r = bytes(e.mem[0xFC1D:0xFC1D + e.mem[0xFC5C]])
        if r[:3] == b"\x71\xfa\x01":                           # 31 FA accepted: the RAM routine is at E014
            e.prog.update(self.payload)
            self.relink()
        if e.r16(0xFCB2):
            e.call(0x0624)
        self.background()
        return r

    def background(self):
        """Boot loop idle work: the CRC checker, one byte per call, while a check is running."""
        e = self.e
        if e.mem[0xFCB1] != 1:
            return
        if self.fast_check:
            self.fast_check_result()
            return
        n = 0
        while e.mem[0xFCB1] == 1:
            e.call(0x2810)
            n += 1
            assert n < 400000, "checker did not finish"

    def fast_check_result(self):
        """--fast selftest: the three stamps computed in Python, then the boot's own result routine is skipped
        and the documented outcome written (FCB1 = 2 and FD0A.5 on a pass)."""
        e = self.e
        st = ld.stamps(self.flash())
        ok = all(s == c for s, c in st if c is not None)
        e.mem[0xFCB1] = 2 if ok else 8 if st[1][0] != st[1][1] else 4                 # 8 program, 4 calibration
        if ok:
            e.w16(0xFD0A, e.r16(0xFD0A) | 0x20)


# ---------------------------------------------------------------- session steps

def expect(r, prefix, what):
    if not r.startswith(prefix):
        raise IOError("%s -> %s (expected %s)" % (what, r.hex(" ") if r else "nothing", prefix.hex(" ")))


def poll(link, req, what, timeout, done=(2,)):
    """Repeat req until byte 2 of '71 xx s' is not 1 (running); NRC / no answer while the ECU is busy is retried."""
    end, last = time.monotonic() + timeout, b""
    while time.monotonic() < end:
        try:
            last = link.send(req, timeout=1.0)
        except Exception as e:
            last = str(e).encode()
            time.sleep(0.3)
            continue
        if last[:2] == bytes([0x71, req[1]]) and len(last) >= 3 and last[2] != 1:
            if last[2] in done:
                return last[2]
            raise IOError("%s finished with status %d" % (what, last[2]))
        time.sleep(0.2)
    raise IOError("%s: no result after %.0f s (last %r)" % (what, timeout, last))


def erase_cal(link, program=False):
    for f in ce.frames(program=program)[:-1]:
        for _ in range(3):
            r = link.send(list(f), timeout=1.5)
            if r[:1] == b"\x7d":
                break
        else:
            raise IOError("3D %02X%02X refused: %s" % (f[3], f[4], r.hex(" ")))
    r = link.send([0x31, 0xFA, 0x00], timeout=1.5)
    expect(r, b"\x71\xfa\x01", "31 FA 00")
    if program:
        log("program-erase payload running (calibration, then program 0x10000-0x3FFFF)")
        poll(link, [0x31, 0x81, 0x01], "calibration + program erase (4 = calibration failed, 8 = program failed)", 120)
        log("calibration and program sectors erased (31 81 01 -> 02); EEPROM area and boot block untouched")
    else:
        log("cal-erase payload running")
        poll(link, [0x31, 0x81, 0x01], "calibration erase", 30)
        log("calibration sector erased (31 81 01 -> 02); EEPROM and program untouched")


def write_cal(link, img, program=False):
    todo = blocks_to_write(img, program)
    t0 = time.monotonic()
    for i, (a, d) in enumerate(todo):
        f = list(write_frame(a, d))
        for attempt in range(4):
            try:
                r = link.send(f, timeout=1.5)
            except Exception as e:
                r = str(e).encode()
            if r[:2] == b"\x74\x02":
                break
            if r[:2] == b"\x74\x04":
                raise IOError("34 %02X at %05X: flash write failed (74 04)" % (f[1], a))
            time.sleep(0.05)                          # 74 0A (frame CRC) or no answer: same data again is safe
        else:
            raise IOError("34 %02X at %05X: %s" % (f[1], a, r.hex(" ") if isinstance(r, bytes) else r))
        if i % (500 if program else 50) == 0 or i == len(todo) - 1:
            el = time.monotonic() - t0
            log("written %d/%d blocks (%.0f B/s)" % (i + 1, len(todo), (i + 1) * BLOCK / el if el else 0))
    return todo


def crc_check(link):
    r = link.send([0x31, 0x82, 0x00], timeout=1.5)
    expect(r, b"\x71\x82\x01", "31 82 00")
    st = poll(link, [0x31, 0x82, 0x01], "boot CRC check (31 82)", 60)
    log("boot CRC check passed (31 82 01 -> %02X)" % st)


def read_back(link, todo, img):
    for i, (a, d) in enumerate(todo):
        for attempt in range(4):
            req = [0x35, 0x80, a >> 16, a >> 8 & 0xFF, a & 0xFF, len(d)]
            try:
                r = link.send(req, timeout=1.5)
            except Exception:
                continue
            if r[:6] == bytes([0x75] + req[1:]) and len(r) == 8 + len(d) and x25(r[:6 + len(d)]) == \
                    int.from_bytes(r[6 + len(d):], "little"):
                break
        else:
            raise IOError("35 80 at %05X: no clean answer" % a)
        if r[6:6 + len(d)] != d:
            raise IOError("read-back mismatch at %05X" % a)
        if len(todo) > 1000 and i % 1000 == 999:
            log("read back %d/%d blocks" % (i + 1, len(todo)))
    log("read-back: %d blocks equal the image" % len(todo))


def write_record(link, img):
    rec = progrec(img, records(img))
    r = link.send(list(with_crc(bytes([0x34, 0x83, 0, 0, 0, 0x30]) + rec)), timeout=3.0)
    if r[:2] not in (b"\x74\x02", b"\x74\x08"):
        raise IOError("34 83 -> %s" % r.hex(" "))
    log("34 83 -> %s: programming record %s, cal 0x7FF2 = F0 (application enabled)"
        % (r.hex(" "), "written" if r[1] == 2 else "slots full (not written)"))


def session(link, img, deadline, program=False):
    ok, seed, rec = ld.unlock(link, deadline)
    if not ok:
        raise IOError("level 2 not granted; nothing was erased")
    erase_cal(link, program)
    todo = write_cal(link, img, program)
    crc_check(link)
    read_back(link, todo, img)
    write_record(link, img)
    log("done: ignition OFF ~30 s, then --stage check")


# ---------------------------------------------------------------- self-test

def emulate(img, program=False):
    """The whole session for this image in the boot-code emulator, offline: the chip starts with the car's read, then
    unlock, calibration erase, write, the boot's own CRC checker 0x2810, read-back and record. True when the boot
    accepts the image and the final chip equals it apart from the new record (and cal 0x7FF2)."""
    ref = bytearray(open(REFERENCE, "rb").read())
    ref[0x3D74:0x3DA4] = kg.CAR_PROGREC0                        # factory record incl. the car's seed constant
    img = bytearray(img)
    img[0x3D74:0x3DA4] = kg.CAR_PROGREC0
    sim = FlashSim(ref, False, program)
    granted, _, _ = ld.unlock(sim, time.monotonic() + 5)
    if not granted:
        log("[-] level 2 not granted in the emulator")
        return False
    erase_cal(sim, program)
    todo = write_cal(sim, img, program)
    crc_check(sim)                                              # raises unless 31 82 01 -> 02
    read_back(sim, todo, img)
    write_record(sim, img)
    fl = sim.flash()
    slot = 0x3D74 + 0x30 * (len(records(fl)) - 1)
    diff = [i for i in range(SIZE) if fl[i] != img[i] and not slot <= i < slot + 0x30 and i != 0xFFF2]
    same = fl[0x4000:0x8000] == bytes(ref[0x4000:0x8000]) and (program or fl[0x10000:] == bytes(ref[0x10000:]))
    erased = [(0x8000, 0x10000)] + ([(0x10000, 0x20000), (0x20000, 0x30000), (0x30000, 0x40000)] if program else [])
    log("[%s] final chip = the image apart from the new record; EEPROM area%s unchanged; erased %s"
        % ("+" if not diff and same and fl[0xFFF2] == 0xF0 and sim.erased == erased else "-",
           "" if program else " and program", ", ".join("%05X-%05X" % s for s in sim.erased)))
    same &= sim.erased == erased
    return not diff and same and fl[0xFFF2] == 0xF0


def write_cal_plan(img):
    return blocks_to_write(img)


def prepared(ref, fast):
    """Simulated ECU after unlock, payload erase and the full calibration write (quiet)."""
    sim = FlashSim(ref, fast)
    ld.log = quiet = lambda m: None
    globals()["log"] = quiet
    try:
        ld.unlock(sim, time.monotonic() + 5)
        erase_cal(sim)
        write_cal(sim, ref)
    finally:
        ld.log = globals()["log"] = LOG
    return sim


def selftest(fast):
    ok = True

    def check(cond, text):
        nonlocal ok
        ok &= bool(cond)
        print("[%s] %s" % ("+" if cond else "-", text), flush=True)

    ref = bytearray(open(REFERENCE, "rb").read())
    ref[0x3D74:0x3DA4] = kg.CAR_PROGREC0                        # factory record incl. the car's seed constant
    fixture = [int(l[:6], 16) for l in open(ce.FIXTURE) if l.startswith("00e")]
    check(fixture == ce.code_addrs(), "Ghidra fixture matches the payload layout (%d instructions)" % len(fixture))
    bad, desc = check_image(ref, ref)
    check(not bad, "reference image passes the image rules: %s" % desc)

    # 1. the boot's standard path refuses without a grant; the payload path erases calibration only
    sim = FlashSim(ref, fast)
    check(sim.send([0x31, 0x81, 0x81, 0xF0, 0x5A])[:3] == b"\x7f\x31\x33", "31 81 81 without a grant -> 7F 31 33")
    ld.log = lambda m: None
    try:
        granted, seed, _ = ld.unlock(sim, time.monotonic() + 5)
    finally:
        ld.log = log
    check(granted, "level 2 granted through the emulated seed/key")
    before = sim.flash()
    erase_cal(sim)
    after = sim.flash()
    check(sim.erased == [(0x8000, 0x10000)], "erased sectors: %s (calibration only)" % sim.erased)
    check(after[0x8000:0x10000] == b"\xff" * 0x8000, "calibration sector blank, cal 0x7FF2 = FF")
    check(after[:0x8000] == before[:0x8000] and after[0x10000:] == before[0x10000:],
          "boot block, EEPROM area 0x4000-0x7FFF and program unchanged")
    check(sim.e.r16(0xFD0A) & 0x0E == 0x06, "FD0A = %04X: level-1 grant + calibration erased, program not"
          % sim.e.r16(0xFD0A))
    check(all(a not in sim.e.prog for a in range(*ce.WIPED)), "payload RAM 0xE000-0xE137 wiped by the erase "
          "primitive; code at 0xE140 returned to the boot loop")
    prog_before = sim.flash()[0x10000:]
    r = sim.send(list(with_crc(bytes([0x34, 0x82, 0x01, 0x00, 0x00, 1, 0xFF]))))   # FF: AND-only, changes nothing
    check(r[:2] in (b"\x74\x02", b"\x74\x04") and sim.flash()[0x10000:] == prog_before,
          "the boot accepts 34 82 once the calibration is erased (%s: programmed, then compared; FF changes nothing): "
          "only the block plan keeps a calibration run off the program" % r.hex(" "))
    check(all(CAL_LO <= a < CAL_HI for a, _ in blocks_to_write(ref)), "calibration-run block plan: calibration "
          "addresses only, no 34 82")
    f = bytearray(with_crc(bytes([0x34, 0x81, 0x00, 0x80, 0x00, 1, 0])))
    f[-1] ^= 0xFF
    r = sim.send(list(f))
    check(r[:2] == b"\x74\x0a" and sim.flash()[0x8000] == 0xFF, "34 81 with a bad frame CRC -> %s, nothing written"
          % r.hex(" "))

    # 2. write, check, read back, record
    t = time.monotonic()
    todo = write_cal(sim, ref)
    check(sim.flash()[0x8000:0xFFF0] == bytes(ref[0x8000:0xFFF0]),
          "34 81: %d blocks (%d bytes) written, calibration = image" % (len(todo), len(todo) * BLOCK))
    inside = next(a for a, d in todo if a >= 0x8060 and any(d))   # data block inside the CRC range (cal 0x005E-)
    r = sim.send(list(write_frame(inside, bytes(BLOCK))))
    check(r[:2] == b"\x74\x02", "zeros over written data are accepted (74 02: AND-only flash, nothing checks "
          "per write) -> the CRC check / read-back must catch it")
    try:
        crc_check(sim)
        check(False, "31 82 passed a corrupted calibration")
    except IOError as x:
        check("status 4" in str(x), "corrupted block %05X (inside the cal CRC): %s" % (inside, x))

    # a corruption the CRC does not cover: cal 0x0000-0x005D (file 0x8000-0x805D) is outside the stamp range
    sim = prepared(ref, fast)
    sim.send(list(write_frame(0x8000, bytes(BLOCK))))
    crc_check(sim)
    try:
        read_back(sim, write_cal_plan(ref), ref)
        check(False, "read-back missed a corrupted block")
    except IOError as x:
        check("08000" in str(x), "corrupted block 08000 (outside the cal CRC) passes 31 82, read-back stops it: %s" % x)

    # clean run
    sim = FlashSim(ref, fast)
    ld.log = lambda m: None
    try:
        ld.unlock(sim, time.monotonic() + 5)
    finally:
        ld.log = log
    erase_cal(sim)
    todo = write_cal(sim, ref)
    t = time.monotonic()
    crc_check(sim)
    check(sim.e.r16(0xFD0A) & 0x20, "31 82 passed on the written image (%s, %.0f s)"
          % ("python stamps" if fast else "boot checker 0x2810 emulated", time.monotonic() - t))
    read_back(sim, todo, ref)
    check(True, "35 80 read-back equals the image")
    write_record(sim, ref)
    fl = sim.flash()
    check(fl[0xFFF2] == 0xF0, "cal 0x7FF2 = F0: the application starts on the next power-up")
    recs = records(fl)
    check(len(recs) == len(records(ref)) + 1 and kg.progrec_ok(recs[-1]),
          "new programming record #%d valid (marker 5C, CRC ok): site %s seq %d"
          % (len(recs) - 1, recs[-1][29:39].decode(), recs[-1][39]))
    slot = 0x3D74 + 0x30 * (len(recs) - 1)
    check(fl[:slot] == bytes(ref[:slot]) and fl[slot + 0x30:0xFFF0] == bytes(ref[slot + 0x30:0xFFF0]) and
          fl[0x10000:] == bytes(ref[0x10000:]),
          "final flash: boot (except the new record), EEPROM, calibration and program = before")
    check(sim.erased == [(0x8000, 0x10000)], "sectors erased in the whole session: %s" % sim.erased)

    # 3. --program: the two_step wot trigger (4 bytes at 0x13BA1C) + the recomputed program stamp
    log("--program path")
    pimg = bytearray(ref)
    pimg[0x3BA1C:0x3BA20] = bytes.fromhex("4a 36 36 61")
    pimg[0x10010:0x10012] = ld.stamps(pimg)[1][1].to_bytes(2, "little")
    check(not check_image(pimg, ref, True)[0], "program-patched image passes the --program rules: %s"
          % check_image(pimg, ref, True)[1])
    check(check_image(pimg, ref)[0], "... and is refused without --program")
    bad = bytearray(pimg)
    bad[0x18576] ^= 1                                           # init_main: start-up must never change
    check(check_image(bad, ref, True)[0], "a program byte outside PROGRAM_SITES (init_main 0x118576) is refused")
    pfix = [int(l[:6], 16) for l in open(ce.FIXTURE_PROG) if l.startswith("00e")]
    check(pfix == ce.code_addrs(True), "Ghidra fixture matches the program payload layout (%d instructions)" % len(pfix))

    sim = FlashSim(ref, fast, True)
    ld.log = lambda m: None
    try:
        ld.unlock(sim, time.monotonic() + 5)
    finally:
        ld.log = log
    before = sim.flash()
    erase_cal(sim, True)
    fl = sim.flash()
    allp = [(0x8000, 0x10000), (0x10000, 0x20000), (0x20000, 0x30000), (0x30000, 0x40000)]
    check(sim.erased == allp, "program payload erased %s: calibration first, then program"
          % ", ".join("%05X-%05X" % x for x in sim.erased))
    check(fl[:0x8000] == before[:0x8000], "boot block and EEPROM area 0x4000-0x7FFF unchanged")
    check(sim.e.r16(0xFD0A) & 0x0E == 0x0E, "FD0A = %04X: level-1 grant, calibration and program erased"
          % sim.e.r16(0xFD0A))
    check(not 0xF0 <= fl[0xFFF2] <= 0xFE, "interrupted here: cal 0x7FF2 = %02X, so the next power-up stays in the "
          "boot loader (reflashable over the K-line)" % fl[0xFFF2])
    todo = write_cal(sim, pimg, True)
    check(sim.flash()[0x8000:0xFFF0] == bytes(pimg[0x8000:0xFFF0]) and sim.flash()[0x10000:] == bytes(pimg[0x10000:]),
          "34 81 + 34 82: %d blocks written, calibration and program = image" % len(todo))
    inside = next(a for a, d in todo if a >= 0x20000 and any(d))
    sim.send(list(write_frame(inside, bytes(BLOCK))))
    try:
        crc_check(sim)
        check(False, "31 82 passed a corrupted program")
    except IOError as x:
        check("status 8" in str(x), "corrupted program block %05X: %s" % (inside, x))

    sim = FlashSim(ref, fast, True)
    ld.log = lambda m: None
    try:
        ld.unlock(sim, time.monotonic() + 5)
    finally:
        ld.log = log
    erase_cal(sim, True)
    todo = write_cal(sim, pimg, True)
    t = time.monotonic()
    crc_check(sim)
    check(sim.e.r16(0xFD0A) & 0x20, "31 82 passed on the program-patched image (%s, %.0f s)"
          % ("python stamps" if fast else "boot checker 0x2810 emulated", time.monotonic() - t))
    read_back(sim, todo, pimg)
    write_record(sim, pimg)
    fl = sim.flash()
    recs = records(fl)
    slot = 0x3D74 + 0x30 * (len(recs) - 1)
    check(fl[0xFFF2] == 0xF0 and kg.progrec_ok(recs[-1]), "record written, cal 0x7FF2 = F0")
    check(fl[:slot] == bytes(pimg[:slot]) and fl[slot + 0x30:0xFFF0] == bytes(pimg[slot + 0x30:0xFFF0]) and
          fl[0x10000:] == bytes(pimg[0x10000:]),
          "final flash = the patched image apart from the new record; EEPROM area unchanged")
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--image", help="256 KB image to write (calibration part)")
    ap.add_argument("--reference", default=REFERENCE, help="the car's full read (program/boot must match)")
    ap.add_argument("--port", help="kkl:/dev/ttyUSB0")
    ap.add_argument("--stage", choices=("write", "check"), default="write")
    ap.add_argument("--dry-run", action="store_true", help="image checks only, nothing sent")
    ap.add_argument("--wait", type=float, default=120, help="seconds to watch for the ignition-on window")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--emulate", action="store_true", help="run the whole session for --image in the boot-code "
                    "emulator (offline, ~3 min; ~6 min with --program)")
    ap.add_argument("--program", action="store_true", help="the image has program patches (PROGRAM_SITES): erase and "
                    "write the program sectors too")
    ap.add_argument("--fast", action="store_true", help="selftest: python CRC stamps instead of the emulated checker")
    a = ap.parse_args()
    if a.selftest:
        sys.exit(0 if selftest(a.fast) else 1)
    if not a.image:
        ap.error("--image is required")
    img, ref = bytearray(open(a.image, "rb").read()), bytearray(open(a.reference, "rb").read())
    bad, desc = check_image(img, ref, a.program)
    for b in bad:
        log("[-] %s" % b)
    if bad:
        sys.exit(1)
    log("[+] image OK: %s; %d blocks to write" % (desc, len(blocks_to_write(img, a.program))))
    if a.emulate:
        try:
            ok = emulate(img, a.program)
        except IOError as x:
            log("[-] %s" % x)
            ok = False
        log("[%s] emulated session for %s" % ("+" if ok else "-", os.path.basename(a.image)))
        sys.exit(0 if ok else 1)
    if a.dry_run or not a.port:
        return
    ld.ALLOWED_SIDS = ALLOWED_SIDS
    link = ld.KLine(a.port)
    try:
        if a.stage == "check":
            reachability(link, img, time.monotonic() + a.wait)
        else:
            session(link, img, time.monotonic() + a.wait, a.program)
    finally:
        link.close()


def reachability(link, img, deadline):
    """After the write: the application answers 5-baud init, 21 80 equals the image's ident, and a 27 FD seed
    request is answered (no key). Leaves the ECU in the boot loop: ignition off afterwards."""
    while time.monotonic() < deadline:
        try:
            link.connect()
            break
        except Exception:
            time.sleep(0.3)
    else:
        raise IOError("no 5-baud answer")
    r = link.send([0x21, 0x80])
    want = bytes(img[0x8000 + 0x235C:0x8000 + 0x2372])
    # bytes 9-13 of the answer come from programming record 0 (the factory record), not the calibration (zeros
    # there): car 2026-12-10, `82 00 32 63 80` in the answer over `00 00 00 00 00` in the calibration
    same = len(r) >= 24 and all(r[2 + i] == want[i] for i in range(22) if not 9 <= i <= 13)
    log("[%s] 21 80 -> %s" % ("+" if same else "-", r.hex(" ")))
    r = link.send([0x27, 0xFD])
    log("[%s] 27 FD -> %s (no key sent)" % ("+" if r[:2] == b"\x67\xfd" else "-", r.hex(" ")))
    log("ignition OFF ~30 s before starting the engine")


if __name__ == "__main__":
    main()
