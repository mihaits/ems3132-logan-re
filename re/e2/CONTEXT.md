# EMS3132 (Dacia Logan K7M, S110140011A "E2") — shared RE context

> Historical: the brief the first analysis passes were given. Some early guesses below are superseded;
> `FIRMWARE.md` (and its §17 corrections list) wins wherever they differ. Still useful for the memory map, the query
> tool and the name-file format.

Read-only analysis of a 256 KB flash image of a Siemens/Continental EMS3132 engine ECU (Infineon C167 CPU).
Image: `firmware/extracted/logan16_S110140011A_E2_full.bin`. Ghidra export (1,589 functions, all decompiled):
`re/e2/export_named/` → `functions.tsv` (entry, name, size, ncallers, callers, callees), `callgraph.tsv`, `memrefs.tsv`
(function, R/W, kind CAL/PROG/RAM/SFR/BOOT, target address, instruction address), `decomp/<16KB block>.c`,
`disasm/<block>.s`. The C166 decompiler output is usable but noisy: bit-field SFR names are sometimes missing,
`unaff_` registers mean values passed in registers, R/W in memrefs is a heuristic (writes are reliable, reads may be
over-reported).

## Query tool (use it — do not cat the whole 1.8 MB of C)
`python -I re/tools/q.py fn <addr>` (C; add `asm` for disassembly) · `xref <addr>...` (who reads/writes a RAM/cal/SFR
address; pad nothing, e.g. `xref e225 108345 fea0`) · `callers/callees <addr>` · `grep <regex>` over all C ·
`cal <off> [n]` dump calibration bytes · `flash <off> [n]` · `tree <addr> [depth]`.
Run from the project root (the folder that holds `re/`, `firmware/`, `projects/`).

## Memory map
- Flash file 0x00000-0x3FFFF is mapped at 0x100000-0x13FFFF. Segment 0 (0x0000-0xBFFF) mirrors file 0x0000-0xBFFF.
  - 0x00000-0x03FFF boot block (reset 0x19F4, KWP/flash loader, NMI/trap and ASC0 serial vectors).
  - 0x04000-0x07FFF EEPROM-emulation / immobilizer pages.
  - 0x08000-0x0FFFF calibration (32 KB). In the decompiled C a calibration item appears as `DAT_108xxx..10fxxx`,
    calibration offset = address - 0x108000. re/e2/tables/TABLES.md / re/e2/tables/tables.json name ~60 tables by that offset.
  - 0x10000-0x3FFFF program. Header at 0x110000 ("RE1F0000…", segment table), interrupt redirect table at 0x110210
    (vector n → JMPS at 0x110210+4n).
- 16-bit data pages: DPP0=0x42 (cal), DPP1=0x44 (0x110000), DPP2=0x43, DPP3=3 (RAM/SFR). So a 16-bit operand 0x0000-0x3FFF is
  calibration, 0x4000-0x7FFF is program flash 0x110000+, 0xC000-0xFFFF is RAM (0xF600-0xFDFF internal RAM, 0xFE00+ SFRs,
  0xF000-0xF1FF ESFRs). External RAM 0xC000-0xEFFF holds most engine variables (`DAT_00exxx`).
- Function pointers are 32-bit (offset, segment); `FUN_13e12e` is the far indirect call helper (push r5; push r4; rets)
  — the target is in r4/r5, which the decompiler loses: read the asm before the call to find it.

## Boot → application
Reset 0x19F4 → RAM/watchdog tests → `FUN_0019c2`: if cal byte 0x7FF2 (flash 0x10FFF2) says "programmed" (0xF0..0xFE)
it far-jumps to the first entry of the far-pointer table 0x110416 = **0x118576 (application init)**, else it runs the
boot/reprogramming loop 0x00323E (KWP2000 over K-line, ASC0).
0x118576 initialises hardware and drivers (calls 0x118058, 0x13DCEA, 0x11795E …) then enters the **idle/scheduler loop
0x11845E**.

## OS / scheduler (partially understood — verify)
OSEK-like, priority-bit based. RAM 0xFD00 = pending-task bit mask, 0xFD02/0xFD04 = related masks, 0xFD5A = OS flags
(bit 8 = tick pending → 0x11829C). The idle loop picks the highest set bit of 0xFD00 (LZCOUNT), clears it via the mask
table 0x11074E and far-calls the task from the 17-entry table **0x1106A6**:
13866a 138706 13870c 139b56 11bc96 138732 138780 1388c2 138802 1388cc 138956 13895c 1389b0 11a12a 1389d4 138738 118090.
Alarm/cyclic tables: 0x1106EC (n=3: 1180ac 1180bc 1180fe), 0x1106FC.., 0x11070E (n=16: 138992 1389c6 1389e6 138a2a 121610
138a34 138a42 138a64 138aa0 138aac…), 0x110472 (n=18), 0x111F3E (n=4: 13835a 13835a 138464 13856e). Tick handler 0x1182A8
counts down alarm counters (RAM 0xF6FD.., reload from calibration) and activates tasks (sets 0xFD00 bits).
Task 0x138802 runs a 4-phase round-robin (RAM 0xE504 phase) of engine-management functions.

## Interrupt handlers (vector → handler)
CAPCOM: CC0 0x1164EC, CC1 0x114E86, CC2 0x115432, CC4 0x116C6A, CC6 0x11686A, CC7 0x11778C, CC8 0x115A70, CC9 0x115AC4,
CC11 0x11433A, CC12 0x11443C, CC13 0x114136, CC14 0x114238, CC15 0x114058, CC17 0x113EC6, CC19 0x11698C, CC20 0x116CDE,
CC22 0x116E82, CC24 0x113000, CC25 0x11453E, CC26 0x11614C, CC27 0x116D18, CC28 0x1163BC.
Timers: T1 0x1163B0, T5 0x113FE6, T6 0x113F5E, T8 0x1163B6. PWM 0x1178D0. SSC (SPI, knock chip / output driver?)
0x115FA4/0x115FE2/0x115FFE. External interrupts XP0 0x1177FC, XP1 0x114CEA, XP2 0x114A0C. Software traps 0x29 0x1140D2,
0x45/0x48/0x5F/0x60/0x62-0x66 (0x11BCCA…), 0x7D-0x7F (0x114E3E, 0x1159DE, 0x115B18). Boot-block: ASC0 rx 0x3406 / tx 0x35AA.

## Known engine variables (confidence)
High: 0xE43E = RPM×8 (word), 0xE438 = RPM, 0xE169 = RPM/32, 0xE16A = clamp(2·RPM/32−50).
Medium: 0xE26C = engine load (filtered A/D 0xF986 via descriptor 0x6094, probably MAP), 0xE26B = load + offset 0xE7F8,
0xF76D = A/D 0xF986 /4, 0xE225 = coolant temp (A/D 0xF98C → curve cal 0x2E68), 0xE224 = intake air temp (A/D 0xF982),
0xE1E3 = coolant at start, 0xE1EA/0xE1EB = time since start, 0xE260 after-start timer (low).
A/D results are in 0xF980.. (one word per channel, ADC channel n → 0xF980+2n most likely).
Ignition: function 0x126F76 writes spark advance 0xE0BF; normal base map cal 0x039C (RPM axis 0x2550, load axis), knock
flags FD50.8/.9 set in 0x13C03E from 0xE290; FD50.0 set in 0x13B95C from 0xE282 vs cal 0x22ED/0x22EE (gated by option
bit cal 0x33A.7) — candidate A/C logic, 0xE282 candidate A/C pressure (ECU pin 18) value.

## Lookup routines (table interpolation)
Axis search 0x13E372 (byte), 0x13E416 (word), 0x13E576, 0x13E3C2; data 0x13E464/0x13E480 (1D byte/word),
0x13E49A/0x13E4E8 (2D byte/word), 0x13E59C; equidistant 0x13DA38 (1D), 0x13DA78 (2D); filter/ramp 0x12B13A with
descriptors in program flash. All ~266 tables are listed in `re/e2/tables/TABLES.md` with the function that uses each.

## Output format for subsystem work
Write `re/e2/subsys/<name>.md` (prose documentation: purpose, data flow, functions, variables, calibration items,
interrupts, open questions, with confidence levels) and `re/e2/names/<name>.json`:
```json
{"functions": {"0x126f76": {"name": "ign_calc_advance", "desc": "one line", "conf": "high|med|low"}},
 "ram":       {"0xe0bf":   {"name": "ign_advance", "desc": "...", "conf": "med"}},
 "cal":       {"0x039c":   {"name": "ign_base_map", "desc": "...", "conf": "high"}}}
```
Names: snake_case, subsystem prefix (os_, crank_, inj_, ign_, knock_, adc_, idle_, fuel_, lam_, ac_, diag_, kwp_, immo_,
eep_, boot_, ...). Only name what the evidence supports; mark guesses `low`. Cal keys are calibration offsets (0x0000-0x7FFF).
