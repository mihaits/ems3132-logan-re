# q_os_rest — remaining scheduler / boot items (EMS3132 S110140023A, E3)

Static analysis only, read-only on `logan16_S110140023A_E3_full.bin`. fCPU = 16 MHz. All addresses E3 unless marked
E2; boot-block addresses are the same in E2 and E3 (the boot block keeps its layout, `re/e3/port/findings_a1.md`).
Confidence: high = code shows it directly; med = consistent evidence from more than one place; low = reasoned guess.

This note resolves the open items of `subsys/os.md`. "cal 0xNNNN" = flash 0x108000 + 0xNNNN (DPP0 = 0x42); 16-bit
operands 0x4000-0x7FFF are program data 0x110000 + (op − 0x4000) (DPP1 = 0x44).

---

## 1. Boot background service [0x206], called from the idle loop

**What it is:** **`cks_bg_verify_step` 0x2810**, the boot block's **background flash-integrity checker**: each call
feeds one byte into one of three running CRC-16/A001 checks (boot block, program, calibration) and, when a check
completes, compares it with the stored stamp and reports through `boot_mem_check_result` 0x0652
(`fn_docs/b02.md`). Confidence **high**. (The E2 note called it the K-line transport-protocol state machine
`tp_state_machine` 0x2D78; both the address and the role were wrong, see the corrections.)

**How the idle loop reaches it** (`os_scheduler_loop` 0x118428, tail 0x118570-0x118588): after FD00 = 0, FD54.13 clear
(no tick), all three job-queue index pairs equal and, new in E3, **FDAA = 0** (no second-group task):

```
118578  extp #0, #2          ; page 0, 2 instructions
11857c  mov  r4,0x206        ; r4 = *(0x000206) = 0x2810
118580  mov  r5,0x208        ; r5 = *(0x000208) = 0x0000
118584  calls 0x13ed60       ; os_far_call -> r5:r4
118588  jmpa 0x11842c        ; back to the loop head
```

**What it does in the running application** — not inert: the application itself starts the checks.
`dtc2_cycle_maturation` 0x129C66 writes fc78 = 0x1000 (0x129C8E; boot-block check). Its only caller is
`os_worker_list_a` 0x12C3CA, the power-on hook list run by `pwr_state_machine` state 0 (and again when the ignition
returns during afterrun), so the check chain starts once per key-on. Each finished check calls back the application through boot→app table 1 slot [6]
= **0x12A1C8** (`cks_report_callback`; the E2 name `tps_selftest_debounce` was wrong), which posts the result and chains the next check:

| fc78 state at call-back | result bit | fault id posted (0x129EE4) | next fc78 |
|---|---|---|---|
| 0x2000 (boot block done) | 0x400 = OK | **0x38** | 0x80 (program check) |
| 0x100 (program done) | 0x20 = OK | **0x37** | 4 (calibration check) |
| otherwise (calibration done) | 0x1 = OK | **0x36**; **E3: forced "passed" when FD56.2** (0x12A224) | — (FD1E.1 cleared) |

So the idle time is used for a continuous checksum test of boot, program and calibration flash, with fault ids
0x38/0x37/0x36 (high for the code; the id-to-region mapping follows from the fc78 bit sequence of `fn_docs/b02.md`,
high). On the calibration-RAM board (FD56.2) the calibration-CRC fault is suppressed, because the working page in CS2
RAM may differ from the stamped flash (med).

---

## 2. Page-0 boot service table at 0x000202, and the boot↔application interfaces

### 2.1 Page-0 export table (`boot_export_table` 0x200)

4-byte far pointers {offset, segment} that the application calls by `extp #0,#2 ; mov r4,<off> ; mov r5,<off+2> ;
calls os_far_call 0x13ED60`. Parsed from flash 0x200 (identical in E2 and E3, high):

| addr | pointer | routine | E3 application caller(s) | role |
|---|---|---|---|---|
| 0x200 | word 0xE206 | — | — | leading data word |
| 0x202 | 0x00323E | `boot_main_loop` | (boot-internal) | reprogramming loop |
| **0x206** | **0x002810** | `cks_bg_verify_step` | **0x11857C** (idle loop) | background flash CRC check (§1) |
| 0x20A | 0x00269C | `boot_flash_erase_sector` (magic-gated) | `flash_erase_page` 0x13EA52 (0x13EA62); **E3 new:** `calram_store_at_powerdown` 0x11CDCC (0x11CE90) | sector erase |
| 0x20E | 0x0024CC | `boot_flash_program` (magic-gated) | `flash_program_copy` 0x13EA1E (0x13EA3A; callers `nvm_write_snapshot` 0x119368, `eep_write_word` 0x119C7C); **E3 new:** `calram_program_flash` 0x11CF88 (0x11D024, 0x11D0A6), `ccp_resume_save` 0x11D0D4 (0x11D160, 0x11D1B2, 0x11D1E8) | flash program |
| 0x212 | 0x001E0C | `kline_init_sm` | `os_task11_kline` 0x11BD72 (0x11BD76) | K-line link/KWP step |
| 0x216 | 0x001DF2 | `kline_init_tick` | `os_boot_svc_216` 0x11BD84 (0x11BD88) | 4 ms K-line housekeeping |
| 0x21A | 0x001D78 | `kline_io_setup` | `init_main` (0x1185F0) | ASC0/K-line init |
| 0x21E | 0x001DA6 | `kline_io_setup2` | `os_hook_power_on` 0x13E870 (0x13E880) | K-line re-init |
| 0x222 | 0x003230 | `kwp_sa_delay_tick` | `os_hook_task7` 0x13E8CE (0x13E8D2) | 8 ms: security-access delay 0xFCA6 −1 |
| 0x226 / 0x22A | 0x0033D0 | `boot_svc_stub_rets` | — | unused |
| 0x22E | 0x002BD2 | `crc16_a001` | NV code 0x119570, 0x119594, 0x1195D6, 0x11978E, 0x1197B2, 0x1197F4, 0x119B84 | CRC-16/A001 of the NV image |

The two write services are **magic-gated**: `boot_flash_program` / `boot_flash_erase_sector` require
`0xFCD0 ∈ {'S','e'}`, `0xFCD1 ∈ {0xAC,0x96}`, `0xFCD2 = 0xF0`, `0xFCD3 = 0x5A` before touching the AM29F200. The
application sets exactly those bytes around every NV write (`pwr_state_machine`, `eep_write_word`) and, in E3, around
the calibration-flash writes (0x11CDCC: 65/AC/F0/5A erase; 0x11CF88/0x11D0D4: 53/AC/F0/5A program). High.

### 2.2 Boot → application call-back table 1, 0x110416 (12 slots)

Read by the boot block; slot 0 is the target of `boot_decide` 0x1901 when cal 0x7FF2 says "programmed". Parsed from
the E3 image (high):

`[0]=0x11858E init_main` · `[1]=0x121FCE diag_lamp_on_req` · `[2]=0x121FD8 diag_lamp_off_req` ·
`[3]=0x123860 obd_service_dispatch` · `[4]=0x12383E obd_svc_session_abort` · `[5]=0x123922 obd_resp_continue` ·
`[6]=0x12A1C8` (memory-check report, §1) · `[7]=0x1239AC obd_svc_stopcomm_clear` · `[8]=0x12FFF6 (rets)` ·
`[9]=0x110010` · `[10]=0x110070` · `[11]=0x003FE6`. Slots 1-7 are the K-line/OBD call-backs the boot K-line loop uses
in the resident application (diag subsystem). The three far pointers after them are CRC descriptors for the
background checker: 0x11043A → 0x110010 (program table), 0x11043E → 0x110070 (program init word), 0x110442 → 0x3FE6
(boot init word); further words at 0x11045E → cal table (E3 0x10F7F0) and 0x110462 → 0x10805A (cal init word) (high).

### 2.3 Boot → application call-back table 2, 0x110472 (18 slots)

Called from boot code 0x0400-0x0466 when the application is resident. Parsed (high): `[0]=0x121F18 dtc_ff_init`
`[1]=0x121F6E kwp_service_dispatch` `[2]=0x121FB6 kwp_session_cleanup` `[3]=0x12208E (rets)` `[4]=0x122090`
(LID 0x80 ident fill) `[5]=0x118650 hw_outputs_safe_state` `[6]=0x121FF8 kwp_read_data_by_lid`
`[7..9]=0x12FFF6 (rets)` `[10]=0x11FDCC` `[11]=0x11FDD6` `[12]=0x11FDEE` `[13]=0x11FE1E` `[14]=0x11FE36`
`[15]=0x11FE0A` (KWP/OBD access and condition gates) `[16..17]=0x12FFF8 (movb RL4,#0; rets)`. Slot 5
(`hw_outputs_safe_state` 0x118650) is what the loader runs to put every output in a safe state before erasing; in E3
it also drives P3.15 low unless FD56.2.

**Summary of the boot↔app interface:** three fixed-address tables form a two-way ABI: application → boot through the
page-0 table 0x202 (K-line, CRC, protected flash), boot → application through 0x110416 (entry, diag call-backs, CRC
descriptors) and 0x110472 (KWP session hooks, safe state). The table addresses are the same in E2 and E3; all
targets moved.

---

## 3. Injection-prime software-interrupt dispatcher (register bank 0xFA5A)

**What it is:** `isr_xp3_inj_prime` 0x114CD4 — **vector 0x43 (XP3) in E3** (E2: XP1, vector 0x41), XP3IC = 0x0A
(ILVL 2) set by `hw_outputs_off_cc11_14` 0x117E76. Confidence **high** (vector and code), **med** (role).

**Trigger:** the CC26 1 ms tick 0x116112 requests XP3 every 4 ms (XP3IC 0xF19E IR+IE), unless `inj_run_state` 0xF721 =
0x0F, 0xE5D0 = 0x0F or `os_poweroff_flag` 0xF6F6 = 0xA5.

**Mechanism** (E3 asm):

```
114cd4  scxt 0xfe10,#0xfa5a   ; register bank 0xFA5A
114cda  extr #1
114cdc  bclr 0xf19e.6         ; XP3IC.IE off
114ce0  scxt 0xff10,#0x7800   ; SYSCON / bus window for the jump
114ce4  cmp  r12,#0           ; r12 = continuation pointer of the bank
114ce8  mov  r12,0x4612       ; if 0: default = *(0x110612) = 0x114CEE
114cec  jmpi cc_UC,[r12]      ; tail-jump to the current state
```

XP3 is a **continuation dispatcher**: it tail-jumps to the state routine held in bank register r12 (list 0x110612:
0x114CEE, 0x114DB0 `isr_xp3_prime_state1`, 0x114DF6 `isr_xp3_prime_state2`, 0x114E20 thunk to the `reti` 0x114E22). The
sequence is the **pre-sync simultaneous injector prime**: before full sync it opens all four injectors together for
`inj_prime_pw_2` 0xF97C. Bank 0xFA5A is shared with **XP2** `isr_xp2_inj_update` 0x114A06, the injector ISRs CC11-14,
the CC25 start scheduler 0x114538 and **trap 0x7D** 0x114E28 (injector compare re-arm), so they exchange the state
pointers and injector-timing registers without saving them. The bank-0xFA5A family is the **injection output driver**;
it is not a general OS dispatcher.

**E3 change:** XP1 is now the interrupt of the second CAN module (`isr_xp1_can2` 0x11D262, `subsys/os.md` §3.6); the
prime code moved unchanged to the free XP3 node (high).

---

## 4. CC22 compare sequencer behind task bit 0 (0x13922E)

**Two cooperating pieces** (confidence **high** for the mechanism, **med** for individual outputs;
`fn_docs/b09.md`, `b10.md`, `b21.md`):

**(a) CC22 output-driver diagnostic sequencer** — ISR `isr_cc22_out_sequencer` 0x116E48 (bank 0xFAFC), armed at init by
**trap 0x60** `os_trap60_cc22_seq_start` 0x116D08 (r0 = 0x464E, CCM5/CC22 compare, CC22IC IE). Pointer-stepped,
self-timed:

```
116e58  cmp r0,#0x469e            ; r0 = step pointer
116e5c  jmpr C,0x116e86           ; r0 < 0x469E: run a step
116e86    mov r1,[r0]             ;   r1 = step routine (table 0x11064E..0x11069D)
116e88    calli [r1]
...                               ; else (list finished):
116e68  0xF908 = 0; 0xF904 |= 0x55
116e78  mov r0,#0x464e            ;   reset step pointer
116e7c  bor FD04.0,FD00.0         ;   activate OS task bit 0
116e80  bmov FD00.0,FD02.0
```

The step table at **0x11064E** (40 word slots) holds, for each output of the smart low-side driver (image
`out_driver_image` 0xFDB6 bits 8-14), a **check / arm / SPI-send** triple (0x116E8E.. 0x1174DA): the check step decides
whether the output may be tested, the arm step drives it to the test level and sets `CC22 = T8 + settle delay`
(0x32/0x3E/0x64 ticks ≈ 200/248/400 µs), the send step restores the commanded state and rebuilds the 5-byte SSC frame
0xF740..0xF744 (nibble tags 0x2n..0x5n, trailer 0xBF). The tail of the list handles the directly driven lines
**P8.5, P8.0, P7.3** (0x117552..0x117744: bit-banged test edges; P8.0/P8.5 are the O2-heater drivers, `q_io.md` §4).
Faults are latched in `out_driver_fault` 0xF900 and the driver status words 0xF8F6..0xF904.

**(b) Task bit 0** — `os_task0_cc22` 0x13922E runs **`fault_react` 0x1283C4** three times (phases, 0xE53A). It
walks the **output-stage descriptor table at program 0x111E2C** (E2 program 0x111B42), staged 7 / 14 / 22 entries per
phase (0xE0DA), and for each armed fault applies the reaction: sets/clears reaction-output bits, posts confirmed/cleared
status through `dtc2_set_clear_fault` 0x129DAA, and finalises FD18.3-.7 / FD12.13.

**Conclusion:** CC22 + task 0 = **output-stage open-load / short-circuit diagnosis** of the SPI smart driver and the
three directly driven outputs, not the immobilizer (the immobilizer line is CC27/P2.10). Unchanged in E3 apart from
relocation (high).

---

## 5. Is background queue A / job 4 reachable?

**No — both are dead code in E3, as in E2.** Confidence **high**.

* **Queue A:** the only writer of the write index `os_qa_wr` 0xF70A is `os_post_job_a` 0x1183A4 (xref: W only at
  0x1183B6); `os_post_job_a` has **no callers** and no far pointer to it exists in the image; the buffer `os_qa_buf`
  0xF70F has no other writer. The idle loop's `0xF709 == 0xF70A` test is always true, so queue A never dispatches.
* **Job 4:** `lam_adapt_learn` 0x11F858 is referenced **only** by job-table slot 4 (far pointer at 0x11075E; no other
  occurrence of the pointer in the image, no callers). The alarm call-backs post only ids 0, 1, 2, 3, 5, 6, 7, 8.
  Job 4 could only run through queue A, which is itself unreachable.

Practical note: the per-band least-squares lambda learning in 0x11F858 is **not active**; adaptive trims are kept by
the other lambda paths (`subsys/fuel.md`).

---

## 6. Reset / power-down sequence, main-relay hold (P6.6), ignition-off detection

Confidence **high** for the detection and the relay release, **med** for the afterrun bookkeeping.

### 6.1 Ignition-off detection

The 1 ms CC26 ISR 0x116112 reads **ADC channel 13 = `adc_ign_key_volt` 0xF99A** (copied to 0xF92A) and debounces it
against **0x8E** (10-bit counts) into **FD5C.9** (asm 0x1161C0-0x116204):

* FD5C.9 = 0 (key present): 0xF99A < 0x8E for a count of 8 (×1 ms) → `bset FD5C.9`;
* FD5C.9 = 1 (key gone): 0xF99A ≥ 0x8E for a count of 6 → `bclr FD5C.9`.

So **FD5C.9 = "key line below 0x8E" (ignition OFF), debounced ≈ 8 ms** (E2 FD62.4).

### 6.2 Power/key state machine `pwr_state_machine` 0x1287DE (state `pwr_state` 0xE37E)

Run every 4 ms (task 9) and once from `init_engine_sw`. On entry `FD68.7 = NOT FD5C.9` (ignition ON). States:

0. **start**: `out_main_relay_hold` 0x1381F8 (relay hold on), `os_hook_power_on` 0x13E870, `os_worker_list_a`
   0x12C3CA (power-on hook list), immobilizer state 1, → 1.
1. **run**: stays while FD68.7 is set. When FD68.7 clears → 2.
2. **afterrun**: ignition back → 1; else waits for the afterrun conditions (fuel option, counters 0xE058/0xE059,
   0xE225/0xE226, cal 0x7DF) and runs `os_worker_list_b` 0x12C4AC / `os_hook_power_down` 0x13E8A2, then → 3.
3. **shutdown**: `pwr_main_relay_selftest` 0x11A0DA, then the NV save — `nv_checksum_check` 0x13EB4E, then (magic-gated, keys 'S'/0x96/0xF0/0x5A and
   'e'/0xAC/0xF0/0x5A) `nvm_write_snapshot` 0x119368 (descriptor 0x6238) and `eep_write_word` 0x119C7C to commit the
   adaptive blocks and the immobilizer key-count mask (function level only), clears 0xE7C0/0xE7A0
   (`nv_clear_e7c0`/`nv_clear_e7a0`), then **`os_power_off` 0x13E99C**.

**E3 additions, only when FD56.2 (calibration-RAM board):** at 0x1288F4 `ccp_resume_flags_save` 0x11EFA0 copies the
CCP RESUME request/attempt bytes 0xC012/0xC013 to NV RAM 0xE642/0xE643; at 0x128A10, just before `os_power_off`,
`calram_store_at_powerdown` 0x11CDCC executes pending CCP STORE / RESUME requests: it checks the three ID strings of
the RAM page (cal 0x1E/0x2E/0x3E) against the program copies 0x11004C/0x110058/0x110064, erases the calibration flash
sector and programs the RAM page (`calram_program_flash` 0x11CF88) or the RESUME block (`ccp_resume_save` 0x11D0D4,
flash 0x10F800..) (high for the code, `fn_docs/b14.md`).

### 6.3 `os_power_off` 0x13E99C and the main relay (P6.6)

```
PSW.IEN = 0                 ; interrupts off
ADCON = 0x0D; …             ; ADC single conversions (key-voltage watch)
0xE7B0 = 0xE7B2 = 0         ; clear the running marker (orderly shutdown: no unexpected-reset count)
P6 &= 0xFFBF                ; release P6.6 = MAIN-RELAY HOLD
while (os_power_off_voltage_low() is false)   ; 0x13E9D0: 8-sample ADC average < 0x8E ?
    { WDTCON = 0xF101; srvwdt; }
srst                        ; software reset if power is still present
```

P6.6 is the **main-relay hold** output: set by `hw_init_ports` 0x117FAC (P6 = DP6 bits 0x6C) at init, driven by
`out_main_relay_hold_drive` 0x11FFD8 (via `out_main_relay_hold` 0x1381F8), released here. If the key returns before
the supply collapses, `srst` restarts the firmware. In addition the SPI driver image bit 11 (`main_relay_output`
0x11FF68) carries a main-relay request; `hw_outputs_off_powerdown` 0x1186CA and `pwr_main_relay_selftest` 0x11A0DA
drop it. Main relay = P6.6: med (set at init, set by the relay driver, cleared only in the shutdown path).

### 6.4 Reset-reason bookkeeping (cross-check of `subsys/os.md` §5)

`os_reset_reason_update` 0x13EC30 at every init separates a clean power-down (running marker 0xE7B0/0xE7B2 cleared by
`os_power_off`) from an unexpected/watchdog reset (FCA8.0 set or marker still valid → 0xE630 += 1), and counts the
fatal traps 0x64/0x65/0x66 (0xE631/0xE62E/0xE62F). A key-off through §6.2-6.3 is therefore not counted as a fault;
a watchdog time-out or stall is.

---

## Confidence summary

| item | verdict | conf |
|---|---|---|
| [0x206] role and idle-loop call | 0x2810 background flash CRC checker; started by the application (fc78 = 0x1000 at 0x129C8E), results to fault ids 0x38/0x37/0x36 via 0x12A1C8 | high |
| page-0 table 0x202 and tables 0x110416 / 0x110472 | ABI mapped with E3 targets (§2) | high |
| XP3 (E2 XP1) bank 0xFA5A | injector prime / pre-sync continuation dispatcher; bank shared with XP2, CC11-14, CC25, trap 0x7D | high / med |
| CC22 sequencer + task 0 | output-stage open-load/short diagnosis (SPI driver + P8.0/P8.5/P7.3); task 0 = `fault_react` over program table 0x111E2C | high / med |
| queue A / job 4 | unreachable in E3 (as E2) | high |
| power-down / P6.6 / ignition off | key line ADC ch13 0xF99A < 0x8E → FD5C.9 → afterrun NV save (+ CCP STORE/RESUME on FD56.2) → release P6.6 → srst | high / med |

## Needs a measurement on the car
* **The 0x8E key-off threshold in volts** — divider on ADC ch13 (0xF99A): measure the key-line voltage at which the
  afterrun starts.
* **Board variant** — whether RP0H bits 1-2 are 0 on the car's ECU (FD56.2, CS2 calibration RAM, CAN2/CCP). A read of
  FD56 or ADDRSEL2 over K-line, or board inspection.
* Physical identity of P7.3 (the third directly driven output of the CC22 sequencer).

## E3 vs E2

| what | E3 | E2 | effect | conf |
|---|---|---|---|---|
| Idle-loop gate | also requires FDAA = 0 (second task group) before [0x206] | FD00 and queues only | idle checker runs only when both task groups are idle | high |
| Injection-prime vector | XP3 (0x43), XP3IC 0xF19E | XP1 (0x41), XP1IC 0xF18E | XP1 serves CAN2 | high |
| Boot-service callers | +0x11CDCC ([0x20A]), +0x11CF88, +0x11D0D4 ([0x20E]) | `flash_erase_page`, `flash_program_copy` only | calibration flash writable by the application (FD56.2 only) | high |
| Memory-check report 0x12A1C8 | calibration-CRC fault 0x36 forced "passed" when FD56.2 | always evaluated | no cal-CRC fault on the calibration-RAM board | high |
| `pwr_state_machine` power-down | + `ccp_resume_flags_save` 0x11EFA0, + `calram_store_at_powerdown` 0x11CDCC (FD56.2 only) | — | CCP STORE/RESUME committed to flash at key-off | high |
| `hw_outputs_safe_state` 0x118650 | also drives P3.15 low unless FD56.2 | — | variant-B chip select | high |
| Callback tables | 0x110416/0x110472 entries retargeted; unused entries → 0x12FFF6 / 0x12FFF8 | 0x13DE38 / 0x13DE3A | relocation | high |
| Task-0 descriptor table | program 0x111E2C | program 0x111B42 | relocation (+0x2EA) | high |
| Addresses | `os_power_off` 0x13E99C, `os_reset_reason_update` 0x13EC30, `pwr_state_machine` 0x1287DE | 0x13DD62, 0x13DFFE, 0x128BAA | relocation | high |

## Corrections to the E2 document

| E2 statement | correction | conf |
|---|---|---|
| §1: [0x206] = "`tp_state_machine` 0x2D78, the KWP2000 transport-protocol / block-download state machine; inert unless a tester session is active" | [0x206] = **0x2810 `cks_bg_verify_step`**, the background CRC checker of boot, program and calibration flash. It is not inert: E2 0x12A060 (E3 0x129C8E) starts it, and the report call-back (E2 0x12A5C2, table slot [6]) chains the three checks and posts fault ids 0x38/0x37/0x36 | high |
| §2.1 table: 0x20A erase "0x2BBA", 0x212 "0x1D52", 0x21A "0x1CBA" (port artefacts) and 0x222 "comm timer" | 0x269C, 0x1E0C, 0x1D78; 0x3230 is the security-access delay timer 0xFCA6 | high |
| §2.2: slots 1-7 described only as KWP call-backs; slot [6] E2 0x12A5C2 | slot [6] is the memory-check report call-back (fault ids 0x36-0x38); E2 0x12A5C2 is named `tps_selftest_debounce` there too, which is wrong | high |
| §4: the CC22 steps "bit-bang a serially-clocked output frame on image bit 0xFDB4.9 / SFR 0xFF1C" | the steps are the per-output diagnostic check/arm/SPI-send triples of the smart driver plus test edges on P8.5/P8.0/P7.3 (0xFF1C is the constant-zero SFR, not an output) | high |
| §4: task-0 descriptor table "at cal 0x1B42 (0x22-byte entries)" | it is **program data 0x111B42** (DPP1 operand 0x5B42; E3 0x111E2C), read by `fault_react` | high |
| §6.3: `os_power_off` "0x12394C" (port artefact) | E2 0x13DD62 / E3 0x13E99C | high |
