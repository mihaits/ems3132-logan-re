# q_os_rest — remaining scheduler / boot items (EMS3132 S110140011A E2)

Static analysis only, read-only on `logan16_S110140011A_E2_full.bin`. fCPU = 16 MHz.
Confidence: high = code shows it directly; med = consistent evidence from >1 place; low = reasoned guess.

This note resolves the open items left by `subsys/os.md` §"Open questions". Addresses are run-time
(application segment 0x11xxxx, boot/page-0 segment 0x00xxxx). "cal 0xNNNN" = flash 0x8000+0xNNNN,
reachable in the 16 KB window at 0x108000 via DPP0 = 0x42 (code masks offsets with 0x3FFF).

---

## 1. Boot background service 0x2810, called from the idle loop

**What it is:** `tp_state_machine` 0x2810 — the **boot block's KWP2000 transport-protocol / block-download
state machine** (flags `fc78`, per-block CRC via `crc16_a001_byte`, block counters fc84/86/88/8a).
Confidence **high** for the call path, **med** for the runtime effect.

**How the idle loop reaches it** (disasm `os_scheduler_loop` 0x11845E, tail at 0x11853E):
after the dispatcher finds FD00 = 0 (no task pending), FD5A.8 clear (no tick pending) **and** all three
job-queue read/write indices equal (queues A/B/C empty), it executes

```
118560  extp #0, #2          ; page 0, 2 instructions
118564  mov  r4,0x206        ; r4 = *(0x000206)
118568  mov  r5,0x208        ; r5 = *(0x000208)
11856c  calls 0x13e12e       ; os_far_call -> r5:r4
```

i.e. it far-calls the pointer at page-0 offset **0x206**, which is **0x2810** (see §2). So 0x2810 is the
deep-idle hook: it runs only when the engine-management scheduler has nothing else to do.

**What it does when called in the running application:** on entry it tests `tp_state_flags` (fc78) bits
0x1000 and 0x800. With no K-line download session active (the normal case while the car runs) **neither bit
is set and the function returns having done nothing** — it is a cheap poll. It only advances a block
transfer when a tester has an active TP session (bit 0x800/0x1000), feeding bytes through `crc16_a001_byte`
and finishing via `boot_send_response` 0x0652. In other words the application keeps the boot loader's
download engine alive during idle, but it is inert unless a diagnostic/reflash transfer is in progress.
Confidence med (the flag source fc78 is only written by boot-block K-line code, not by the running app).

---

## 2. Page-0 boot service table at 0x000202, and the boot↔application interfaces

### 2.1 Page-0 service table (already named `boot_export_table` @ 0x200)

4-byte far pointers {offset-LE, segment-LE} that the **application** calls by `extp #0,#2 ; mov r4,<off>`.
Parsed from flash 0x200 (confidence **high**):

| addr | pointer | routine | app caller(s) | role |
|---|---|---|---|---|
| 0x200 | word 0xE206 | — | — | leading data word (not a pointer) |
| 0x202 | 0x00323E | `boot_main_loop` | (boot-internal) | reprogramming loop entry |
| **0x206** | **0x002810** | `tp_state_machine` | **0x118564 idle loop** | deep-idle K-line/TP poll (§1) |
| 0x20A | 0x00269C | boot EEPROM-emul **erase** (magic-gated) | 0x13DE28 `flash_erase_page` | protected NV erase |
| 0x20E | 0x0024CC | boot flash **program** (magic-gated) | 0x13DE00 `flash_program_copy` | protected NV program |
| 0x212 | 0x001E0C | `kline_init_sm` body | 0x11BC9A (task 11) | KWP2000 protocol step |
| 0x216 | 0x001DF2 | `kline_init_tick` | 0x11BCAC | 4 ms K-line housekeeping |
| 0x21A | 0x001D78 | `kline_io_setup` | 0x1185BA (init) | ASC0/K-line init |
| 0x21E | 0x001DA6 | `kline_io_setup2` | 0x13DC2E | K-line re-init |
| 0x222 | 0x003230 | 8 ms comm-timer service (decrements 0xFCA6) | 0x13DC80 | K-line inter-byte timer |
| 0x226 | 0x0033D0 | boot helper | — | (unused by app) |
| 0x22A | 0x0033D0 | boot helper | — | (unused by app) |
| 0x22E | 0x002BD2 | `crc16_a001` | 0x1194B8/… (NV code, 7×) | CRC-16/A001 for the NV image |

The two protected write services (0x24CC program, 0x269C erase) are **magic-gated**: `FUN_0024cc`
checks `0xFCD0 ∈ {'S','e'}`, `0xFCD1 ∈ {0xAC,0x96}`, `0xFCD2 = 0xF0`, `0xFCD3 = 0x5A` before touching the
AM29F200. The application sets exactly those bytes (`flash_unlock_key='S'/'e', 0xFCD1=0xAC/0x96 …`) around
every NV write (see `pwr_state_machine`, `eep_write_word`). 'S' = full-buffer program, 'e' = single/masked
write. Confidence high.

### 2.2 Boot → application call-back table 0x110416 (16 slots)

Read by the boot block. Slot 0 is the one `boot_decide` 0x19C2 far-jumps to when cal 0x7FF2 says
"programmed". Parsed far pointers (confidence high):

`[0]=0x118576 init_main` · `[1]=0x1228C8` · `[2]=0x1228D2` · `[3]=0x124342` · `[4]=0x124320` ·
`[5]=0x124404` · `[6]=0x12A5C2` · `[7]=0x124476` · `[8]=0x13DE38 (rets)` · `[9]=0x110010` ·
`[10]=0x110070` · `[11]=0x003FE6`. Slots 1-7 are KWP2000 call-backs the boot K-line loop invokes into the
resident application (session start / request dispatch / read-memory etc., diag subsystem). Two trailing
far pointers at 0x1045E/0x10462 point to 0x10FFE0 (the flash-tool stamp record) and 0x10805A (cal area) —
boundary data for the loader, not call-backs.

### 2.3 Boot → application call-back table 0x110472 (18 slots)

Called from boot code 0x0400-0x0466 (`kwp_session_start_hook` etc.) when the app is resident. Parsed
(confidence high): `[0]=0x122812` `[1]=0x122868` `[2]=0x1228B0` `[3]=0x122988` `[4]=0x12298A`
`[5]=0x118624 hw_outputs_safe_state` `[6]=0x1228F2` `[7..9]=0x13DE38 (rets)` `[10]=0x1241FE`
`[11]=0x124208` `[12]=0x124220` `[13]=0x124250` `[14]=0x124268` `[15]=0x12423C` `[16..17]=0x13DE3A`.
Slot 5 (`hw_outputs_safe_state` 0x118624) is the one the loader runs to drive all outputs to the safe
state before erasing/reprogramming. The rest are the KWP2000 session hooks (start/dispatch/stop/
post-response) wired by the boot dispatcher at 0x400/0x416/0x43A/0x452 (diag subsystem).

**Summary of the boot↔app interface:** three fixed-address tables form a two-way ABI. The application
reaches down into the boot ROM through the page-0 table (0x202; K-line, CRC, protected flash). The boot
ROM reaches up into the resident application through 0x110416 (entry/diag) and 0x110472 (KWP session
hooks + safe-state). No checksum is verified across this handover (confirmed in diag_comm_boot.md).

---

## 3. XP1 software-interrupt dispatcher (register bank 0xFA3E)

**What it is:** `isr_xp1_inj_prime` 0x114CEA (vector 0x41, XP1IC = 0x0A → ILVL 2, raised in the kernel to
7). Confidence **med**.

**Trigger:** the CC26 1 ms tick (0x11614C) raises XP1 every 4 ms via `EXTR`/XP1IR, **unless** 0xF721 = 0x0F,
0xE5D0 = 0x0F or 0xF6F6 = 0xA5 (injection disabled / special states).

**Mechanism** (asm):

```
114cea  scxt CP,#0xfa3e      ; switch to register bank 0xFA3E
114cf2  bclr 0xf18e.6        ; clear XP1IR
114cf6  scxt 0xff10,#0x7800  ; set page/bus window for the jump
114cfa  cmp r12,#0           ; r12 = bank's continuation pointer
114cfe  mov r12,0x4612       ; if 0, default = *(0x110612)
114d02  jmpi [r12]           ; tail-jump to the current state routine
```

So XP1 is a **continuation dispatcher**: it tail-jumps (`jmpi [r12]`) to the state routine held in bank
register r12, defaulting to the list head at 0x110612. The bank register r12 is the "current step"; each
state routine advances it and the next 4 ms tick resumes there. The sequence it drives (per
`crank_isr.md` §inj) is the **pre-sync simultaneous injector prime**: before crank sync is achieved it
opens all four injectors at once for the priming pulse 0xF960, stepping through the state list at
0x110612. Bank 0xFA3E is shared with **XP2** `isr_xp2_inj_update` 0x114A0C (applies new pulse-width/start
to injections already scheduled or open) and with **trap 0x7D** 0x114E3E (CC11-14 injector compare
re-arm); sharing the bank lets them exchange the r12 state pointer and the injector-timing registers
without saving/restoring. So the bank-0xFA3E family is the **injection output driver**: XP1 = priming/
pre-sync, XP2 = mid-stroke pulse-width correction, trap 0x7D = re-arm. Not a general OS dispatcher.

---

## 4. CC22 compare sequencer behind task bit 0 (0x138738)

**Two cooperating pieces** (confidence **med** for mechanism, **low** for the exact peripheral identity):

**(a) The CAPCOM CC22 output sequencer** — ISR `isr_cc22_out_sequencer` 0x116E82 (vector via CC22IC,
bank 0xFAE0), armed once at init by **trap 0x60** `os_trap60_cc22_seq_start` 0x116D42 (sets r0 = 0x464E,
CCM5/CC22 compare mode, CC22IC IE). It is a **pointer-stepped, self-timed sequence**:

```
116e92  cmp r0,#0x469e            ; r0 = step pointer in bank 0xFAE0
116e96  jmpr C,0x116ec0           ; if r0 < 0x469E: run a step
116ec0    mov r1,[r0]             ;   r1 = table slot  (0x11064E[])
116ec2    calli [r1]              ;   call the step routine it points to
...                               ; else (sequence finished):
116eb2  mov r0,#0x464e            ;   reset step pointer
116eb6  bor FD04.0,FD00.0         ;   activate OS task bit 0
116eba  bmov FD00.0,FD02.0
```

The step table is at **0x11064E** (r0 walks 0x464E→0x469E via DPP1=0x44, i.e. 0x11064E..0x11069E, 40
word slots). Each slot points into the step-routine block at 0x116EC8+. The step routines reprogram the
CC22 compare register **0xFE6C** (`mov 0xfe6c,r2` with a delay from 0xF052) and toggle one serial output
bit (image bit **0xFDB4.9**, with SFR 0xFF1C), i.e. they **bit-bang a serially-clocked output frame** one
edge per CC22 compare. When the 40-step frame completes, task bit 0 is posted. (CC22's physical pin could
not be pinned down from the SFRs touched; 0xFE6C = CC22 compare register is certain.)

**(b) Task bit 0** — 0x138738 runs `FUN_1287A8` three times (phases, 0xE508). `FUN_1287A8` 0x1287A8 walks
an **output-stage descriptor table** at **cal 0x1B42** (34-byte = 0x22 entries; active count in 0xE0C1,
staged 7 / 14 / 22 across phases). Each descriptor holds a channel bit-mask plus pointers (masked &0x3FFF,
+0x108000) to command and fault/status bytes; the handler ANDs/ORs those bytes to **update each output's
commanded state and latch its diagnostic result**. In the E2 image the table at cal 0x1B42 is populated
(entry 0 = `00 50 …`, index chain `0C 0B 0A … 00`), so the feature is configured, not blank.

**Conclusion:** task bit 0 + CC22 is the **low-side output-stage driver / actuator-diagnostic refresh**,
not the immobilizer (the immobilizer is CC27/P2.10, decoded by 0x121BA4 in a different path). This
supersedes the earlier "immobilizer/transponder?" guess in os.md. The CC22 sequence serially refreshes
the smart-driver output image (0xFDB4) and, on each completed frame, task 0 reconciles the descriptor
table. Confidence med/low — the serial target device is not separately identified.

---

## 5. Is background queue A / job 4 reachable?

**No — both are dead code in this image.** Confidence **high**.

* **Queue A:** the only writer of the queue-A write index `os_qa_wr` 0xF70A is `os_post_job_a` 0x1183DA
  (`xref f70a`: W only at 0x1183DA). `os_post_job_a` **has no callers** (`callers 0x1183DA` → empty), and
  the queue-A buffer 0xF70F has **no writers at all**. Since qa_wr is never advanced it stays equal to
  qa_rd (both 0 from reset), so the idle loop's `os_qa_rd == os_qa_wr` test is always true and queue A is
  never dispatched.
* **Job 4:** the job function `lam_adapt_learn` 0x121610 (per-band adaptive-trim learning with checksummed
  NV writes) is referenced **only** as slot 4 of the job table 0x11070E; `callers 0x121610` is empty and no
  code posts job id 4 to any queue (the alarm handlers post only ids 0,1,2,3,5,6,7,8 — see os.md §3.3).
  Even in principle job 4 could run only via queue A (which forces buffer index 0), and queue A is itself
  unreachable. So job 4 never executes in E2.

Practical note: the per-band lambda-trim least-squares learning in 0x121610 is therefore **not active** in
this calibration; adaptive trims are maintained by the other lambda paths (fuel.md), not by this job.

---

## 6. Reset / power-down sequence, main-relay hold (P6.6), ignition-off detection

Confidence **high** for the detection and relay release, **med** for the afterrun bookkeeping.

### 6.1 Ignition-off detection

The 1 ms CC26 tick ISR 0x11614C samples **ADC channel 13 = 0xF97E** (ignition/key-line voltage; copied to
0xF90E) and debounces it against the threshold **0x8E** (≈ 0.69 V of the 10-bit ADC) into flag **FD62.4**
(asm 0x1161FA-0x11624A):

* while FD62.4 = 0 (key present): if 0xF97E < 0x8E for a debounce count of 8 (×1 ms) → **bset FD62.4**;
* while FD62.4 = 1 (key gone): if 0xF97E ≥ 0x8E for a count of 6 → **bclr FD62.4**.

So **FD62.4 = "key/ignition line below 0x8E" (ignition OFF), debounced ~8 ms**.

### 6.2 Power/key state machine `pwr_state_machine` 0x128BAA (state in 0xE34E)

Run every 4 ms (task 9, phase 0) and at init. On entry it mirrors the key flag:
`FD6C.7 = NOT FD62.4` (= ignition ON). States:

0. **init**: 0xE34E 0→1, immo state 1, power-on hooks, then run.
1. **run**: stays while FD6C.7 set (ignition on). When FD6C.7 clears (ignition off detected) → state 2.
2. **afterrun**: if ignition comes back (FD6C.7 set) it returns to state 1. Otherwise it waits for the
   afterrun conditions (fuel option, counters 0xE058/0xE059/0xE1F7/0xE1F8, cal 0x8346/0x8347) to finish,
   then → state 3.
3. **shutdown**: runs the NV-save path — `FUN_12cafc`, `nv_checksum_check`, then (magic-gated, keys
   'S'/0x96/0xF0/0x5A and 'e'/0xAC/0xF0/0x5A) `nvm_restore_all(0x5F4E)` / `eep_write_word` to commit the
   adaptive blocks and the immobilizer key-count mask, clears the preserved-RAM areas (0xE7C0/0xE7A0),
   then calls **`os_power_off` 0x13DD62**.

### 6.3 `os_power_off` 0x13DD62 and the main relay (P6.6)

```
PSW.IEN = 0                 ; interrupts off
ADCON = 0x0D; …             ; switch ADC to single conversions (key-voltage watch)
os_run_marker/chk = 0       ; clear the "running" marker (orderly shutdown, so no WDT-reset count)
P6 &= 0xFFBF                ; <-- release P6.6 = MAIN RELAY hold (ECU drops its own power latch)
while (os_power_off_voltage_low())   ; 0x13DD96: 8-sample ADC average < 0x8E ?
    { WDTCON=0xF101; srvwdt; }       ; spin, servicing the watchdog, until supply collapses
srst                        ; software reset (if power is still present)
```

P6.6 is the ECU's **main-relay hold output**: driven high at init (`hw_init_ports` 0x117FE6) and by the
run-time relay logic (0x12FF72), and released here so the ECU powers itself down after the afterrun NV
save. If the key comes back before the supply collapses, the `srst` restarts the firmware. Main-relay =
P6.6 confidence med (consistent: set at init, set by the relay driver, cleared only in the shutdown path).

### 6.4 Reset-reason bookkeeping (already in os.md §5, cross-checked)

`os_reset_reason_update` 0x13DFFE at every init distinguishes a clean power-down (run marker 0xE7B0/0xE7B2
cleared by `os_power_off`) from an unexpected/watchdog reset (FCA8.0 set or marker still valid → increment
0xE630), and folds any trap-0x64/65/66 fatal-reset counters (0xE62E/0xE62F/0xE631). This is how an
ignition-off that went through §6.2-6.3 is **not** charged as a fault, whereas a WDT timeout or stall is.

---

## Confidence summary

| item | verdict | conf |
|---|---|---|
| 0x2810 role + idle-loop call | boot TP/download engine, inert unless a K-line session is active | high / med |
| page-0 table 0x202 + tables 0x110416 / 0x110472 | full ABI mapped (see §2) | high |
| XP1 bank 0xFA3E | injector prime/pre-sync continuation dispatcher; bank shared with XP2 + trap 0x7D | med |
| CC22 sequencer + task 0 | self-timed serial output-stage driver → task 0 output-descriptor table (cal 0x1B42); NOT immobilizer | med / low |
| queue A / job 4 | both unreachable (dead code) in E2 | high |
| power-down / P6.6 / ign-off | ign-off = ADC ch13 (0xF97E) < 0x8E debounced → FD62.4 → afterrun NV save → release P6.6 → srst | high / med |

## Needs a measurement on the car
* **Which physical pin is CC22** (0xFE6C) and what device the bit-banged serial frame drives — a scope on
  the suspected output and the CC22 pin during key-on would confirm whether it is a cluster/accessory link
  or a smart-driver refresh. (The exact SFR 0xFF1C / image bit 0xFDB4.9 could not be tied to a pin
  statically.)
* **The 0x8E ignition-off threshold in volts** — confirm the divider on ADC ch13 (0xF97E) by measuring the
  key-line voltage at which the ECU begins its afterrun/power-down.
* Nothing in §1-§5 needs the car; those are settled from the code.
