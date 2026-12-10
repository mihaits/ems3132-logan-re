#!/usr/bin/env python3
"""Run the E2 boot loader's own SecurityAccess code in a small C167 interpreter, offline.

Why: a level-2 key cannot be tried on the car without risk (a wrong key writes 0x00 -> cal 0x7FF0). The
keygens in this folder are hand transcriptions of the boot code. This tool executes the boot code itself
(instruction by instruction, from the Ghidra listing re/e2/export_named/disasm/000000.s) so a key can be
checked against the real seed handler kwp_security_request_seed 0x0B02 and send-key handler
kwp_security_send_key 0x0BF8 before it goes near the car.

The interpreter covers the instructions these routines use (mov/movb/movbz, add/sub/cmp families with
C166 flags incl. the chained Z of addc/subc, logic, shifts, mulu/divu/divl, bit ops, jumps/calls, extp/exts).
GPRs live in RAM at CP, as on the chip. Code missing from the export is embedded below, disassembled with
re/tools/ghidra/Disasm.java on the E2 image: kwp_get_seed 0x13F2, lib_near_to_far 0x33F0, and the program-class
end check of boot_addr_range_valid 0x2E14-0x2E2A (end <= 0x3FFFF; without it every 34 82 / 35 80 program address
fell through to "invalid").
Stubs: far_call_trampoline 0x33DC (app hook, returns 1), boot_flash_write_byte 0x0732 (records the write),
boot_main_loop 0x323E (not reached in boot mode). Per instance, `Emu.stubs` can drop a stub and `Emu.hooks` maps an
address to a Python routine run in its place (../dumper_flasher/flash_write.py models the flash chip this way).

Self-test (all offline):
  1. boot CRC routines: crc16_ccitt 0x6CC("123456789") = 0x6F91, crc16_a001 0x2BD2 = 0x4B37
  2. car truth: with the car's seed constant 0x9DD8 the emulated 0x0B02 must produce the car's seed fd000301
     and the emulated 0x0BF8 must grant level 1 for the car-accepted key 6eb8409b (and write the marker for a
     wrong key)
  3. level 2: for random seeds, ems3132_keygen_lvl2.key_from_seed must be granted by the emulated 0x0BF8

  python3 -I emu_boot.py                 # self-test
  python3 -I emu_boot.py --seeds 500     # more level-2 vectors
"""
import argparse
import os
import random
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import ems3132_keygen as kg          # noqa: E402
import ems3132_keygen_lvl2 as kg2    # noqa: E402

IMAGE = os.path.join(ROOT, "firmware", "extracted", "logan16_S110140011A_E2_full.bin")
LISTING = os.path.join(ROOT, "re", "e2", "export_named", "disasm", "000000.s")
EXTRA = """
0013f2: mov [-r0],r12
0013f4: mov [-r0],r9
0013f6: mov [-r0],r8
0013f8: sub r0,#0x6
0013fa: mov r4,0xfc96
0013fe: mov [r0+#0x4],r4
001402: movb RL4,[r0+#0xb]
001406: movb [r0],RL4
001408: movb RL5,[r0+#0xa]
00140c: movb [r0+#0x1],RL5
001410: movb RL3,[r0+#0x5]
001414: movb [r0+#0x2],RL3
001418: movb RL2,[r0+#0x4]
00141c: movb [r0+#0x3],RL2
001420: mov r12,r0
001422: mov r13,#0x4
001424: calls 0x0006cc
001428: mov 0xfcb6,r4
00142c: movb RL4,[r0+#0x5]
001430: movb [r0],RL4
001432: movb RL5,[r0+#0x4]
001436: movb [r0+#0x1],RL5
00143a: movb RL3,[r0+#0xb]
00143e: movb [r0+#0x2],RL3
001442: movb RL2,[r0+#0xa]
001446: movb [r0+#0x3],RL2
00144a: mov r12,r0
00144c: mov r13,#0x4
00144e: calls 0x0006cc
001452: mov 0xfcb8,r4
001456: mov r8,0xfcb6
00145a: mov r9,#0x0
00145c: mov r9,r8
00145e: mov r8,0xff1c
001462: mov r5,#0x0
001464: add r8,r4
001466: addc r9,r5
001468: mov r4,r8
00146a: mov r5,r9
00146c: add r0,#0x6
00146e: mov r8,[r0+]
001470: mov r9,[r0+]
001472: add r0,#0x2
001474: rets
002e14: add r4,r10
002e16: addc r5,r11
002e18: sub r4,#0x1
002e1a: subc r5,#0x0
002e1c: mov r10,#0xffff
002e20: mov r11,#0x3
002e22: sub r4,r10
002e24: subc r5,r11
002e26: jmpr cc_UGT,0x002e2c
002e28: movb RL4,#0x1
002e2a: ret
0033f0: mov r5,r4
0033f2: shr r5,#0xe
0033f4: shl r5,#0x1
0033f6: mov r5,[r5+#0xfe00]
0033fa: bmov r4.0xe,r5.0x0
0033fe: bmov r4.0xf,r5.0x1
003402: shr r5,#0x2
003404: rets
"""

PSW, MDH, MDL, CPREG, ZEROS, ONES = 0xFF10, 0xFE0C, 0xFE0E, 0xFE10, 0xFF1C, 0xFF1E
S0TBUF, S0RBUF, S0TIC, S0RIC, S0CON = 0xFEB0, 0xFEB2, 0xFF6C, 0xFF6E, 0xFFB0


class SoftwareReset(Exception):
    pass
F_N, F_C, F_V, F_Z, F_E = 0, 1, 2, 3, 4
STUB_RETURN = 0x33DC, 0x0732, 0x323E
COND = {
    "cc_UC": lambda f: True, "cc_Z": lambda f: f[F_Z], "cc_EQ": lambda f: f[F_Z], "cc_NZ": lambda f: not f[F_Z],
    "cc_NE": lambda f: not f[F_Z], "cc_V": lambda f: f[F_V], "cc_NV": lambda f: not f[F_V],
    "cc_N": lambda f: f[F_N], "cc_NN": lambda f: not f[F_N], "cc_C": lambda f: f[F_C],
    "cc_ULT": lambda f: f[F_C], "cc_NC": lambda f: not f[F_C], "cc_UGE": lambda f: not f[F_C],
    "cc_UGT": lambda f: not f[F_C] and not f[F_Z], "cc_ULE": lambda f: f[F_C] or f[F_Z],
    "cc_SLT": lambda f: f[F_N] != f[F_V], "cc_SGE": lambda f: f[F_N] == f[F_V],
    "cc_SGT": lambda f: not f[F_Z] and f[F_N] == f[F_V], "cc_SLE": lambda f: f[F_Z] or f[F_N] != f[F_V],
}


def load_listing():
    prog = {}
    lines = open(LISTING).read().splitlines() + EXTRA.strip().splitlines()
    for l in lines:
        m = re.match(r"([0-9a-f]{6}):\s+(\S+)\s*(.*)$", l)
        if m:
            prog[int(m.group(1), 16)] = (m.group(2), m.group(3).strip())
    addrs = sorted(prog)
    nxt = {a: b for a, b in zip(addrs, addrs[1:])}
    return prog, nxt


class Emu:
    def __init__(self, image, prog, nxt):
        self.mem = bytearray(0x140000)
        self.mem[0x000000:0x004000] = image[:0x4000]          # boot block, segment 0
        self.mem[0x100000:0x140000] = image                    # whole image at 0x100000
        self.prog, self.nxt = prog, nxt
        self.calls = []                                         # (stub address, r12, r13, r14)
        self.stubs = set(STUB_RETURN)                           # per instance: a flash model may drop 0x0732
        self.hooks = {}                                         # address -> python routine run instead (then return)
        self.w16(0xFE00, 0); self.w16(0xFE02, 1); self.w16(0xFE04, 2); self.w16(0xFE06, 3)   # DPP0-3 reset
        self.w16(CPREG, 0xF600)
        self.extp = None                                        # (page, remaining) / (seg, remaining, 'exts')
        self.rx_queue, self.tx_out = [], bytearray()            # simulated K-line (ASC0)
        self.rbuf_taken, self.rx_gap = True, 0

    # ---- memory
    def r16(self, a): return self.r8(a) | self.r8(a + 1) << 8
    def w8(self, a, v):
        self.mem[a] = v & 0xFF
        if a == S0TBUF:
            self.transmit(v)

    def w16(self, a, v):
        self.mem[a] = v & 0xFF; self.mem[a + 1] = (v >> 8) & 0xFF
        if a == S0TBUF:
            self.transmit(v)

    def transmit(self, v):
        """ASC0: a byte written to S0TBUF is sent at once; end of transmission sets S0TIC.IR."""
        self.tx_out.append(v & 0xFF)
        self.mem[S0TIC] |= 0x80

    def uart_tick(self):
        """ASC0 receive: with S0CON.REN set, the next queued byte lands in S0RBUF and sets S0RIC.IR - but only
        after the previous byte was read and some time has passed (a byte takes ~1 ms on the K-line)."""
        self.rx_gap -= 1
        if self.rx_queue and self.mem[S0CON] & 0x10 and self.rbuf_taken and self.rx_gap <= 0:
            self.mem[S0RBUF] = self.rx_queue.pop(0)
            self.mem[S0RIC] |= 0x80
            self.rbuf_taken, self.rx_gap = False, 30

    def r8(self, a):
        if a == S0RBUF:
            self.rbuf_taken = True
        return 0 if a in (ZEROS, ZEROS + 1) else 0xFF if a in (ONES, ONES + 1) else self.mem[a]

    def phys(self, near):
        """16-bit data address -> physical, via DPPn or an active EXTP/EXTS."""
        near &= 0xFFFF
        if self.extp:
            kind, val = self.extp[2], self.extp[0]
            return (val << 16 | near) if kind == "exts" else (val << 14 | (near & 0x3FFF))
        return self.r16(0xFE00 + 2 * (near >> 14)) << 14 | (near & 0x3FFF)

    def gpr(self, n): return self.r16(self.r16(CPREG) + 2 * n)
    def sgpr(self, n, v): self.w16(self.r16(CPREG) + 2 * n, v)
    def flags(self):
        p = self.r16(PSW)
        return [bool(p >> i & 1) for i in range(5)]
    def setf(self, **kw):
        p = self.r16(PSW)
        for k, b in (("N", F_N), ("C", F_C), ("V", F_V), ("Z", F_Z), ("E", F_E)):
            if k in kw:
                p = p | 1 << b if kw[k] else p & ~(1 << b)
        self.w16(PSW, p)

    # ---- operands: returns (get, set, width) closures
    def operand(self, s, byte):
        s = s.strip()
        m = re.fullmatch(r"r(\d+)", s)
        if m:
            n = int(m.group(1))
            return (lambda: self.gpr(n)), (lambda v: self.sgpr(n, v)), 16
        m = re.fullmatch(r"R([LH])(\d+)", s)
        if m:
            a = self.r16(CPREG) + 2 * int(m.group(2)) + (m.group(1) == "H")
            return (lambda: self.mem[a]), (lambda v: self.w8(a, v)), 8
        m = re.fullmatch(r"#(0x[0-9a-f]+|\d+)", s)
        if m:
            v = int(m.group(1), 0)
            return (lambda: v), None, 8 if byte else 16
        m = re.fullmatch(r"\[(-?)r(\d+)(\+?)(?:#(0x[0-9a-f]+))?\]", s)
        if m:
            pre, n, post, off = m.group(1), int(m.group(2)), m.group(3), m.group(4)
            step = 1 if byte else 2
            if pre:
                self.sgpr(n, self.gpr(n) - step)
            a = self.phys(self.gpr(n) + (int(off, 16) if off else 0))
            if post and not off:
                self.sgpr(n, self.gpr(n) + step)
            if byte:
                return (lambda: self.r8(a)), (lambda v: self.w8(a, v)), 8
            return (lambda: self.r16(a)), (lambda v: self.w16(a, v)), 16
        m = re.fullmatch(r"0x([0-9a-f]+)", s)
        if m:
            near = int(m.group(1), 16)
            a = near if near >= 0xFE00 and not self.extp else self.phys(near)     # SFRs: direct
            if byte:
                return (lambda: self.r8(a)), (lambda v: self.w8(a, v)), 8
            return (lambda: self.r16(a)), (lambda v: self.w16(a, v)), 16
        raise ValueError("operand %r" % s)

    def bitop(self, s):
        word, bit = s.rsplit(".", 1)
        bit = int(bit, 16)
        m = re.fullmatch(r"r(\d+)", word)
        a = self.r16(CPREG) + 2 * int(m.group(1)) if m else int(word, 16)
        return a, bit

    # ---- arithmetic helpers
    def add(self, a, b, w, carry=0, chain_z=False):
        mask, sign = (1 << w) - 1, 1 << (w - 1)
        r = a + b + carry
        res = r & mask
        z = res == 0 and (self.flags()[F_Z] if chain_z else True)
        v = bool(~(a ^ b) & (a ^ res) & sign)
        self.setf(C=r > mask, V=v, Z=z, N=bool(res & sign), E=b == sign)
        return res

    def sub(self, a, b, w, borrow=0, chain_z=False):
        mask, sign = (1 << w) - 1, 1 << (w - 1)
        r = a - b - borrow
        res = r & mask
        z = res == 0 and (self.flags()[F_Z] if chain_z else True)
        v = bool((a ^ b) & (a ^ res) & sign)
        self.setf(C=r < 0, V=v, Z=z, N=bool(res & sign), E=b == sign)
        return res

    def logic(self, res, w):
        res &= (1 << w) - 1
        self.setf(C=0, V=0, Z=res == 0, N=bool(res >> (w - 1)), E=0)
        return res

    # ---- run a routine until it returns to the caller
    def call(self, addr, regs=None, limit=5000000):
        for n, v in (regs or {}).items():
            self.sgpr(n, v)
        stack, pc = ["RET"], addr
        for _ in range(limit):
            if pc in self.hooks:
                self.hooks[pc]()
                pc = stack.pop()
                if pc == "RET":
                    return
                continue
            if pc in self.stubs:
                self.calls.append((pc, self.gpr(12), self.gpr(13), self.gpr(14)))
                if pc == 0x33DC:
                    self.sgpr(4, 1)
                pc = stack.pop()
                if pc == "RET":
                    return
                continue
            if pc not in self.prog:
                raise RuntimeError("no instruction at %06X" % pc)
            self.uart_tick()
            mn, ops = self.prog[pc]
            npc = self.nxt.get(pc)
            ext = self.extp
            target = self.step(mn, ops, npc, stack)
            if ext is not None and self.extp is ext:                 # count down EXTP/EXTS scope
                left = ext[1] - 1
                self.extp = (ext[0], left, ext[2]) if left else None
            if target == "RET":
                return
            pc = target if target is not None else npc
        raise RuntimeError("instruction limit")

    def step(self, mn, ops, npc, stack):
        args = [o.strip() for o in re.split(r",(?![^\[]*\])", ops)] if ops else []
        if mn in ("mov", "movb"):
            byte = mn == "movb"
            src = self.operand(args[1], byte)[0]()
            dst = self.operand(args[0], byte)
            dst[1](src)
            w = 8 if byte else 16
            self.setf(Z=src == 0, N=bool(src >> (w - 1) & 1), E=src == 1 << (w - 1))
        elif mn in ("movbz", "movbs"):
            v = self.operand(args[1], True)[0]()
            if mn == "movbs" and v & 0x80:
                v |= 0xFF00
            self.operand(args[0], False)[1](v)
            self.setf(Z=v == 0, N=bool(v & 0x8000), E=0)
        elif mn in ("add", "addb", "addc", "addcb", "sub", "subb", "subc", "subcb", "cmp", "cmpb"):
            byte = mn in ("addb", "addcb", "subb", "subcb", "cmpb")
            d = self.operand(args[0], byte)
            s = self.operand(args[1], byte)[0]()
            w = 8 if byte else 16
            c = self.flags()[F_C]
            if mn.startswith("add"):
                r = self.add(d[0](), s, w, c if "c" in mn[3:] else 0, chain_z="c" in mn[3:])
            else:
                r = self.sub(d[0](), s, w, c if mn.startswith("subc") else 0, chain_z=mn.startswith("subc"))
            if not mn.startswith("cmp"):
                d[1](r)
        elif mn in ("and", "or", "xor", "andb", "orb", "xorb"):
            byte = mn in ("andb", "orb", "xorb")
            d = self.operand(args[0], byte)
            s = self.operand(args[1], byte)[0]()
            op = {"a": lambda x, y: x & y, "o": lambda x, y: x | y, "x": lambda x, y: x ^ y}[mn[0]]
            d[1](self.logic(op(d[0](), s), 8 if byte else 16))
        elif mn in ("cpl", "cplb"):
            d = self.operand(args[0], mn == "cplb")
            d[1](self.logic(~d[0](), 8 if mn == "cplb" else 16))
        elif mn in ("neg", "negb"):
            d = self.operand(args[0], mn == "negb")
            d[1](self.sub(0, d[0](), 8 if mn == "negb" else 16))
        elif mn in ("shl", "shr", "ashr"):
            d = self.operand(args[0], False)
            n = self.operand(args[1], False)[0]() & 0xF
            v = d[0]()
            c = 0
            if mn == "shl":
                r = (v << n) & 0xFFFF
                c = (v << n) >> 16 & 1 if n else 0
            else:
                c = (v >> (n - 1)) & 1 if n else 0
                r = v >> n
                if mn == "ashr" and v & 0x8000:
                    r |= (0xFFFF << (16 - n)) & 0xFFFF if n else 0
            d[1](r)
            self.setf(C=c, V=0, Z=r == 0, N=bool(r & 0x8000), E=0)
        elif mn in ("mulu", "mul"):
            a, b = self.operand(args[0], False)[0](), self.operand(args[1], False)[0]()
            if mn == "mul":
                a, b = (a - 0x10000 if a & 0x8000 else a), (b - 0x10000 if b & 0x8000 else b)
            r = (a * b) & 0xFFFFFFFF
            self.w16(MDL, r); self.w16(MDH, r >> 16)
            self.setf(Z=r == 0, N=bool(r & 0x80000000), C=0, V=(r >> 16) != 0, E=0)
        elif mn in ("divu", "div", "divl", "divlu"):
            d = self.operand(args[0], False)[0]()
            if mn in ("divu", "div"):
                n = self.r16(MDL)
            else:
                n = self.r16(MDH) << 16 | self.r16(MDL)
            if d == 0:
                self.setf(V=1)
                return None
            if mn in ("div", "divl"):
                if mn == "divl":
                    sn = n - (1 << 32) if n & 0x80000000 else n
                else:
                    sn = n - 0x10000 if n & 0x8000 else n
                sd = d - 0x10000 if d & 0x8000 else d
                q = int(sn / sd)
                rm = sn - q * sd
                ov = not -0x8000 <= q <= 0x7FFF
            else:
                q, rm = divmod(n, d)
                ov = q > 0xFFFF
            self.w16(MDL, q); self.w16(MDH, rm)
            self.setf(V=ov, C=0, Z=(q & 0xFFFF) == 0, N=bool(q & 0x8000), E=0)
        elif mn in ("bset", "bclr"):
            a, b = self.bitop(args[0])
            old = self.r16(a) >> b & 1
            self.w16(a, self.r16(a) | 1 << b if mn == "bset" else self.r16(a) & ~(1 << b))
            self.setf(Z=not old, N=old, C=0, V=0, E=0)
        elif mn in ("bmov", "bmovn"):
            (da, db), (sa, sb) = self.bitop(args[0]), self.bitop(args[1])
            v = self.r16(sa) >> sb & 1
            if mn == "bmovn":
                v ^= 1
            src = self.r16(sa) >> sb & 1
            self.w16(da, (self.r16(da) & ~(1 << db)) | v << db)
            self.setf(Z=not src, N=src, C=0, V=0, E=0)
        elif mn in ("jb", "jnb"):
            a, b = self.bitop(args[0])
            bit = self.r16(a) >> b & 1
            if bit == (mn == "jb"):
                return int(args[1], 16)
        elif mn in ("jmpr", "jmpa"):
            if COND[args[0]](self.flags()):
                return int(args[1], 16)
        elif mn in ("calls", "callr"):
            stack.append(npc)
            return int(args[0], 16)
        elif mn == "jmps":
            return int(args[0], 16)
        elif mn == "srvwdt":
            pass
        elif mn == "srst":
            raise SoftwareReset()
        elif mn == "calla":
            if COND[args[0]](self.flags()):
                stack.append(npc)
                return int(args[1], 16)
        elif mn in ("calli", "jmpi"):                  # indirect, within segment 0 (boot code)
            if COND[args[0]](self.flags()):
                if mn == "calli":
                    stack.append(npc)
                return self.gpr(int(args[1].strip("[]r")))
        elif mn in ("ret", "rets"):
            return stack.pop()
        elif mn in ("extp", "exts"):
            val = self.operand(args[0], False)[0]() if args[0].startswith("r") else int(args[0], 16)
            cnt = int(args[1].lstrip("#"), 16)
            self.extp = (val, cnt, mn)              # covers the next cnt instructions
        elif mn == "nop":
            pass
        else:
            raise NotImplementedError("%s %s" % (mn, ops))
        return None


# ---------------------------------------------------------------- harness

R0_STACK = 0xFA00


def ecu(alpha=0x9DD8, beta=0x3F3F):
    img = bytearray(open(IMAGE, "rb").read())
    img[0x3DA2:0x3DA4] = alpha.to_bytes(2, "big")             # SEED_CONST bytes in address order
    img[0x3D72:0x3D74] = beta.to_bytes(2, "little")            # read as a word by 0x0B02/0x0BF8
    prog, nxt = load_listing()
    e = Emu(img, prog, nxt)
    return e


def boot_state(e):
    e.sgpr(0, R0_STACK)
    e.w16(0xFDFE, 1)            # kline_proto_flags.0: KWP link up
    e.w16(0xFD0A, 0)            # diag_session_flags
    e.w16(0xFD06, 1 << 4)       # boot_mode_bits.4: in the boot loop (no app gate)
    e.w16(0xFCA6, 0)            # security retry delay


def request_seed(e, subfn, ms):
    e.w16(0xFC96, ms)
    e.w8(0xFC1D, 0x27); e.w8(0xFC1E, subfn)
    e.call(0x0B02)
    resp = bytes(e.mem[0xFC1D:0xFC23])
    return resp


def send_key(e, subfn, key):
    e.w8(0xFC1D, 0x27); e.w8(0xFC1E, subfn)
    e.mem[0xFC1F:0xFC23] = key
    n = len(e.calls)
    e.call(0x0BF8)
    marker = any(c[0] == 0x0732 for c in e.calls[n:])
    return bytes(e.mem[0xFC1D:0xFC20]), e.r16(0xFD0A), marker


def selftest(nseeds=200, verbose=True):
    ok = True

    def check(cond, text):
        nonlocal ok
        ok &= bool(cond)
        if verbose:
            print("[%s] %s" % ("+" if cond else "-", text))

    # 1. CRC routines
    e = ecu(); e.sgpr(0, R0_STACK)
    e.mem[0xF800:0xF809] = b"123456789"
    e.call(0x06CC, {12: 0xF800, 13: 9})
    check(e.gpr(4) == 0x6F91, "crc16_ccitt 0x6CC('123456789') = 0x%04X (expect 0x6F91)" % e.gpr(4))
    e.call(0x2BD2, {12: 0xFFFF, 13: 0xF800, 14: 0, 15: 9})
    check(e.gpr(4) == 0x4B37, "crc16_a001 0x2BD2('123456789') = 0x%04X (expect 0x4B37)" % e.gpr(4))

    # 2. car truth (level 1, proven on the car 2026-12-07)
    ms = kg.resolve_seed(bytes.fromhex("fd000301"), 0x9DD8)
    check(len(ms) == 1, "seed fd000301 resolves to one ms under 0x9DD8: %s" % ms)
    e = ecu(); boot_state(e)
    resp = request_seed(e, 0x81, ms[0])
    check(resp == bytes.fromhex("6781fd000301"),
          "emulated 27 81 -> %s (car: 67 81 fd 00 03 01)" % resp.hex(" "))
    r, flags, marker = send_key(e, 0x82, bytes.fromhex("6eb8409b"))
    check(r[:2] == b"\x67\x82" and flags & 2 and not marker,
          "emulated 27 82 6eb8409b -> %s, FD0A=%04X, marker write: %s (car: 67 82)" % (r[:2].hex(" "), flags, marker))
    check(kg.key_bytes_from_seed(resp[2:6]) == bytes.fromhex("6eb8409b"), "python level-1 keygen agrees")
    e = ecu(); boot_state(e)
    request_seed(e, 0x81, ms[0])
    r, flags, marker = send_key(e, 0x82, bytes.fromhex("6eb8409c"))
    check(r == b"\x7f\x27\x35" and marker, "wrong level-1 key -> %s, marker write: %s" % (r.hex(" "), marker))

    # 2b. level 1, random seeds: python keygen vs the emulated boot code
    rnd = random.Random(1)
    good1 = 0
    for _ in range(nseeds):
        e = ecu(); boot_state(e)
        resp = request_seed(e, 0x81, rnd.getrandbits(16))
        r, flags, marker = send_key(e, 0x82, kg.key_bytes_from_seed(resp[2:6]))
        good1 += r[:2] == b"\x67\x82" and bool(flags & 2) and not marker
    check(good1 == nseeds, "level 1: %d/%d python keys granted by the emulated 0x0BF8" % (good1, nseeds))

    # 3. level 2
    good = swapped = 0
    first_bad = None
    for _ in range(nseeds):
        ms = rnd.getrandbits(16)
        e = ecu(); boot_state(e)
        resp = request_seed(e, 0xFD, ms)
        seed = resp[2:6]
        key = kg2.key_from_seed(seed)
        r, flags, marker = send_key(e, 0xFE, key)
        if r[:2] == b"\x67\xfe" and flags & 0x100 and not marker:
            good += 1
        else:
            first_bad = first_bad or (seed, key, e.mem[0xFCCA:0xFCCE])
            e2 = ecu(); boot_state(e2)
            request_seed(e2, 0xFD, ms)
            r2, f2, m2 = send_key(e2, 0xFE, key[2:] + key[:2])
            swapped += r2[:2] == b"\x67\xfe" and not m2
    check(good == nseeds, "level 2: %d/%d python keys granted by the emulated 0x0BF8 (67 FE, FD0A.8)" % (good, nseeds))
    if first_bad:
        s, k, exp = first_bad
        print("    first mismatch: seed %s python key %s, ECU expects FCCC=%s FCCA=%s"
              % (s.hex(" "), k.hex(" "), exp[2:4][::-1].hex(), exp[0:2][::-1].hex()))
        print("    with the two key words swapped: %d/%d granted" % (swapped, nseeds - good))
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--seeds", type=int, default=200, help="level-2 vectors in the self-test (default 200)")
    a = ap.parse_args()
    sys.exit(0 if selftest(a.seeds) else 1)


if __name__ == "__main__":
    main()
