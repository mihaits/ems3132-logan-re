# Subproject: two-step launch limiter (owner's car)

**Goal.** A second, lower rev limit that is active only while the car is stopped and a trigger is held, so the
engine sits at a fixed launch RPM; the normal 6000 rpm limit applies as soon as the car moves.

**Target.** The owner's car: **E2 program code S110140011A** (byte for byte, analysis in [`re/e2/`](../../re/e2/))
with its **own calibration 8200483739** ([`../dumper_flasher/CAR_VS_E2.md`](../dumper_flasher/CAR_VS_E2.md)). All
addresses below are E2. An earlier version of this design targeted E3 (S110140023A); none of the E3 addresses apply to
the car. The E3 → E2 mapping is in §9.

**Status.** Design and a build script, ported to E2 on 2026-12-06. Since 2026-12-07 the script builds by default from
the car's **level-1 boot read** (`../dumper_flasher/dumps/car_8200483739_l1full.bin`: calibration and program complete,
both stamps verify), so its outputs are stamp-consistent car images. They are for the calibration and program regions
only (boot block and EEPROM emulation are not in that read, see §3). **The WOT build (3500 rpm, fuel cut) is on the
car since 2026-12-20** (§3a, flash result in `../dumper_flasher/README.md`): engine runs, no faults. Since the
evening of 2026-12-20 with the pedal-gesture switch (`../features/README.md`): three full-throttle presses with the
engine off toggle it, the check-engine lamp answers (2 blinks on, 1 off); every ignition-on starts with it on. P2.5 reads 0
unwired, so `wot` is the trigger. **Next step: the stopped test (§7).**

| File | Contents |
| --- | --- |
| `README.md` | this design |
| [`build_two_step.py`](build_two_step.py) | applies the changes in §3 to a 256 KB image of the car, checks every changed byte against the car's K-line dump, recomputes the E2 CRC stamps, writes the patch list `<out>_patches` (JSON) |
| [`test_spark_cut.py`](test_spark_cut.py) + [`spark_cut_ghidra.s`](spark_cut_ghidra.s) | offline test of the `--cut spark` coil blocks: runs both blocks of an image in the C166 emulator from Ghidra's decode, 7 cases per coil (§5) |
| [`SPARK_CUT_METHODS.md`](SPARK_CUT_METHODS.md) | survey of advanced spark-cut and launch strategies (progressive/rotating cut, retard-then-cut, fuel+spark, anti-lag, flat shift, speed ramp, traction control) and their fit for this ECU |

## 1. Key finding: the stock code already has a two-step (high)

The fuel rev limiter in `fuel_cut_logic` 0x129A26 (8 ms task `os_task7_8ms` 0x138802), code at 0x129C8E-0x129CEA,
RPM word E438:

| Flag FD50.0 | Limit (car values = E2 values) | Release |
| --- | --- | --- |
| 0 | cal 0x2744 = 6000 rpm (FD22.6 warm path: cal 0x2746 / 0x2748, also 6000) | limit − cal 0x274A (9 rpm) |
| 1 | **cal 0x2742 = 5500 rpm** | cal 0x2742 − 9 rpm |

`vss_pulse_monitor` 0x13B95C (4 ms task `os_task9_4ms` 0x138780) drives FD50.0 (code at 0x13BA12-0x13BA4E,
disassembly checked):

```
if cal 0x033A bit 7 == 0:  FD50.0 = 0                       <- stock (car and E2): 0x033A = 0x00, feature off
FD6C.1 = FDB6.5                                             <- debounced input P2.5 (0x13BA1C, bmov)
if FD6C.1 and (E282 > cal 0x22ED or VSS fault FD90.7):  FD50.0 = 1, FDD6.1 = FD7A.1 = 1 (latched "used")
elif not FD6C.1 or E282 <= cal 0x22EE:                   FD50.0 = 0
```

E282 (`vss_nv_ratio`) is the engine-speed / road-speed ratio. `vss_speed_calc` 0x13BD42 writes **0xFF on VSS
time-out** (no pulses), so E282 = 0xFF means stopped or crawling (high; [`sensors_idle_ac.md` §2.1](../../re/e2/subsys/sensors_idle_ac.md)).
The car uses the wired-VSS path (cal 0x0341 = 0x10, bit 6 = 0: CAN speed off). Stock set/keep thresholds are 128 / 112
(car = E2), so the factory use is a switch-selected low-gear limit ([FIRMWARE §7.2](../../re/e2/FIRMWARE.md), I/O table
§9: P2.5 → FD6C.1). Calibration-only changes turn it into a launch limiter.

FD50.0 is written only by this function (all bit and word writes to FD50 checked). The limiter cuts **fuel only**
(FD20.7 zeroes every injector pulse, [`fuel.md` §4](../../re/e2/subsys/fuel.md)); stock never cuts spark, so no unburnt
fuel reaches the exhaust.

## 2. Other things FD50.0 switches, and what the patch does with them

All eight readers of FD50.0 in the E2 code (grep of the E2 disassembly, each checked):

| Consumer (E2) | Stock effect while FD50.0 = 1 | Patch | Conf |
| --- | --- | --- | --- |
| `fuel_cut_logic` 0x129A26 @0x129CAC | second limit cal 0x2742 (§1) | `--rpm` | high |
| `ign_base_advance_calc` 0x126F76 @0x126FE2 | base spark map **0x07BB** instead of 0x039C: 1..42 raw = **7-22° ATDC** (0.375°/bit, deg BTDC = 0.375·raw − 23) | copy 0x039C → 0x07BB, optional `--retard` | high |
| same @0x127034 | wide-open-throttle add-on curve 0x066C (car: 0..3 raw, max +1.1° at mid rpm) skipped | none (cannot be done in the calibration) | high |
| same @0x12707C | coolant correction map 0x0722 term forced to 0 (car: +13 raw = +4.9° cold, 0 when warm) | none: only a cold engine loses some advance | high |
| `fuel_fullload_detect` 0x129E84 @0x129EF0 | full-load threshold curve 0x0B8E (all 0 → full load always detected) | copy 0x0B7A → 0x0B8E | high |
| `lam_calc_ol_target` 0x13062A @0x130632 | full-load lambda curve 0x15C2 (all 0), via pointer table prog 0x111E44 = {0x15AE, 0x15C2} | copy 0x15AE → 0x15C2 | high |
| `lam_fullload_delay` 0x130812 @0x13086E | FD30.6 held clear: open loop at full load starts with no delay (curve 0x15DE skipped) | none. Harmless while stopped. **New in E2 analysis, not in the E3 design** | med |
| `diag_mon_d_enable_cond` 0x1363D6 @0x136484 | monitor D enable FD76.1 cleared: **misfire-type monitor paused** (fault 0x23) | none. Wanted: the cut does not count as misfire | high (2026-12-21, §5) |
| `ign_altmode_switch` 0x13C03E @0x13C09A/0x13C0CC | blocks entry to the alternate mode | none (dormant: car cal 0x033E = 0xC6, bit 0 = 0) | high |
| FD7A.1 / FDD6.1 | latched "alternate limit was used" | none. FD7A is in LID 0xA2 and 0xA3, so a logger can see it | high |

After the copies, the engine runs as stock while the launch limit is active, apart from the limit itself and the
three small effects marked "none" above.

The normal base map is 0x039C only while FD26.6 = 0 (FD26.6 = FD6C.0, the ch12 input, copied at 0x12B6A0); with
FD26.6 = 1 it is 0x0504, which differs strongly from 0x039C in the car. **FD6C.0 = 0 on the car** (high): LID 0xA2
byte 0 was 0xA0 in every probe of 2026-12-09/10, idle and after the flash, so 0x039C is the map being copied.

## 3. Changes made by `build_two_step.py`

| Where | Stock (car) | New |
| --- | --- | --- |
| cal 0x033A | 0x00 | bit 7 set (0x80) |
| cal 0x2742 (word, rpm) | 5500 | `--rpm`, default **3500** (fuel cut) |
| cal 0x22ED / 0x22EE | 128 / 112 | **0xFE / 0xFE**: on only while E282 = 0xFF (stopped), off at the first valid speed reading |
| cal 0x07BB (20×9) | dormant retard map | = cal 0x039C (the car's own base map) − `--retard` (0.375° steps) |
| cal 0x0B8E, cal 0x15C2 (20 each) | zeros | = cal 0x0B7A, cal 0x15AE (the car's own curves) |
| prog 0x114EF0, 0x11549C (`--cut spark` only) | factory spark-cut test blocks (88 B each) | launch spark cut (§5) |
| cal 0x23E2 (word) | 0 | `--cut spark`: spark-cut rpm; cal 0x2742 then = rpm + `--fuel-margin` (default 250) |
| prog 0x13BA1C (`--trigger wot` only) | `4A 5B 36 51` bmov FD6C.1, FDB6.5 | `4A 36 36 61` bmov FD6C.1, FD6C.6 |
| program CRC stamp 0x110010 | 0x2FBA (E2 and the car) | **kept**: with `--trigger wot` or `--cut spark` a 2-byte CRC fill word in the patched sector (0x13FFFA for wot, erased flash nothing reads) is solved so the stamp stays 0x2FBA, and only that sector changes (`../dumper_flasher/image_tools.py`); `--restamp-program` recomputes the stamp instead |
| calibration CRC stamp, descriptor cal 0x7FE0 | 0xF5FF (E2; not read from the car) | recomputed |

E2 CRC layout used (high, recomputed on the E2 image: 0x2FBA and 0xF5FF match; [`re/e2/ERRATA.md`](../../re/e2/ERRATA.md)
rows for FIRMWARE §13.4 and gaps/g_boot.md; the E2 text in [`diag_comm_boot.md` §4](../../re/e2/subsys/diag_comm_boot.md)
still calls the record a tool stamp, which ERRATA overturns):

| Stamp | Range | Init | Pointer (prog) |
| --- | --- | --- | --- |
| program 0x110010 | 0x110210-0x11FFFF, 0x120000-0x12FFFF, 0x130000-0x13FFFF (segment table 0x110012) | word 0x110070 (0x3046) | 0x11043A / 0x11043E |
| calibration, descriptor cal 0x7FE0 = {CRC, 1, 0x10805E, 0x10FFCF} | cal 0x005E-0x7FCF | word cal 0x005A (0x3046) | 0x11045E / 0x110462 |

Stale stamps do not stop the engine; they raise faults 0x37 (program) / 0x36 (calibration) and fail tester routine
0x82 (ERRATA, high).

### What the script checks

| Check | Refuses when |
| --- | --- |
| identity | no `S110140011A` in the image (it sits in the boot block) and a program stamp other than E2's 0x2FBA, or no `8200483739` at cal 0x237C |
| CRC layout | pointer table, program segment table or calibration descriptor differ from E2's |
| program stamp | does not verify |
| calibration stamp | does not verify, unless `--reconstructed` is given |
| stock code | trigger at 0x13BA1C or either coil block is not stock (build from an unmodified read only) |
| **car dump** | any byte the script changes, or copies from, was not read in `../dumper_flasher/dumps/car_8200483739.bin` (`.map`) or differs from it. The two stamp words are exempt: neither was read over K-line, they are recomputed |
| options | `--rpm` < 1000, or the fuel limit above the main limit cal 0x2744; `--retard` outside 0..15° |

Output: the image, the JSON patch list `<out>_patches` (address, old, new, meaning of every changed run, plus input/output
stamps and options) and the same list on the console.

### Default input: the level-1 read → write cal + program only

`car_8200483739_l1full.bin` holds everything `35 80` can read: calibration 0x108000-0x10FFF7 and program
0x110000-0x13FFFF, both CRC stamps verified (program 0x2FBA, calibration 0x0816). File 0x0000-0x7FFF (boot block and
EEPROM emulation) is 0xFF in it. The script detects this, prints a `write:` line and sets `write_regions` in the JSON:
**write only cal + program** (the boot-loader `34 81/82` path; the boot block is never erased there). Never program the
whole 256 KB file with a chip programmer: the blank 0x0000-0x7FFF would erase the boot loader and the immobilizer /
adaptive data. Note that the boot-loader erase `31 81` always clears the EEPROM emulation too
(`../dumper_flasher/TOOLING_FEASIBILITY.md` §3).

### Reconstructed input → NOT FLASHABLE (superseded)

`../dumper_flasher/dumps/car_8200483739_reconstructed.bin` is the E2 image with every word read from the car put in.
Not read over K-line, so still E2 in that file: the boot block, the EEPROM emulation, the program header
0x11000E-0x1104EF (including the program stamp, its init word and the CRC pointers) and **cal 0x2E00-0x7FFF**
(real car data: coolant curve, injector dead time, CAN, the CRC descriptor). Its calibration stamp does not verify
(computed 0xB56E, stored 0xF5FF). The script accepts it only with `--reconstructed`; the output name gets
`_NOT_FLASHABLE`, a banner is printed and the JSON has `"flashable": false`. Use those images only to review the
patch, never to program an ECU. The level-1 read replaces it as the default input.

```bash
# build from the car's level-1 read (default --in)
python3 -I projects/two_step/build_two_step.py --out <image> --rpm 3500 --trigger p25
python3 -I projects/two_step/build_two_step.py --out <image> --rpm 3800 --trigger wot --cut spark
# old stand-in (NOT FLASHABLE)
python3 -I projects/two_step/build_two_step.py --in ../dumper_flasher/dumps/car_8200483739_reconstructed.bin --reconstructed --out <dir>/two_step.bin
```

Test run on the stand-in, 2026-12-06 (default options: `--rpm 3500 --trigger p25 --cut fuel`): 8 runs, 227 bytes,
445 patched/source bytes checked against the car dump, program stamp unchanged 0x2FBA, calibration stamp 0x678C
(meaningless for the car). With `--rpm 3800 --trigger wot --cut spark --retard 1.5`: 13 runs, 411 bytes, program stamp
0x7AA1. The patched coil blocks and trigger were disassembled in Ghidra (scratch import of the output): they decode
exactly as in §4/§5.

Run on the level-1 read, 2026-12-07: input stamps 0x2FBA / 0x0816 verify. Default options: 8 runs, 227 bytes, program
stamp unchanged 0x2FBA, calibration stamp 0xDAF4. `--trigger wot --cut spark`: 13 runs, 411 bytes, program 0x7AA1,
calibration 0xF02A. In both outputs only the listed bytes differ from the input, the boot/EEPROM area is untouched, and
both stamps recompute.

## 3a. Flash image for the car (2026-12-10)

The car's flasher (`../dumper_flasher/flash_write.py`, first car run 2026-12-10) writes the **calibration only** and
refuses an image whose boot or program differs from the car's full read. So today only the calibration-only build is
flashable: **`--trigger p25 --cut fuel`**. `--trigger wot` (4 program bytes) and `--cut spark` (2 × 88 program bytes)
need a program-sector flasher, which is not built. The image must be built from the **full level-2 read** (the
level-1 read has a blank boot block, which the flasher refuses):

```bash
python3 -I projects/two_step/build_two_step.py --in projects/dumper_flasher/dumps/car_8200483739_full.bin --out projects/dumper_flasher/dumps/patched/two_step_p25_fuel_3500.bin --rpm 3500 --trigger p25 --cut fuel
python3 -I projects/dumper_flasher/flash_write.py --image projects/dumper_flasher/dumps/patched/two_step_p25_fuel_3500.bin --dry-run
```

The output holds the car's boot block and EEPROM area (immobilizer data, VIN): keep it under the git-ignored
`projects/dumper_flasher/dumps/`, never in the repository.

| Check (offline) | Result |
| --- | --- |
| Build | 8 runs, 227 bytes; 445 patched / source bytes checked against the K-line dump; input stamps 0x2FBA / 0x0816 verify; output calibration stamp 0xDAF4, program unchanged |
| Byte diff against the full read | exactly the 227 listed bytes, all in cal 0x033A-0x7FE1 |
| `flash_write.py --dry-run` | image OK: 227 calibration bytes differ, 253 blocks to write |
| Whole flash session in the boot-code emulator (stock chip → this image) | level 2, calibration-only erase, write, **boot CRC checker 0x2810 passes the new stamp** (166 s), read-back equal, record `74 02`, cal 0x7FF2 = F0; final chip = the image apart from the new record; program and EEPROM area unchanged |

What it does on the car depends on P2.5, which nothing is wired to (§4): the limit is active while stopped **and**
FDB6.5 = 1. If the open pin reads 1, this image is a standstill limiter with no wiring (3500 rpm whenever the car is
stopped, any throttle); if it reads 0, nothing changes until a switch pulls P2.5 high. Read the level first (key on,
engine running, read-only): `python3 -I projects/logger/logger.py --port kkl:/dev/ttyUSB0 --session 80 --probe --lids 93`
(`fdb6_p2_5`).

**Measured 2026-12-10 (engine idling, high): P2.5 reads 0** (LID 0x93 all zero three times; the FDB6 word read through
DDLI = 0x0000, with FD6C / FD6E / FD7A in the same read equal to LID 0xA2). So this image changes nothing on the car
until a switch pulls P2.5 high, and P2.5 has no pin in the service manual's connector table (`re/e2/FIRMWARE.md` §9.6).
Not flashed.

### WOT trigger with the program flasher (2026-12-10)

`flash_write.py` (default minimal session, `../dumper_flasher/README.md`) flashes the `--trigger wot` build. Its
program changes are 2 bytes at 0x13BA1D/0x13BA1F (trigger) and the CRC fill word 0x13FFFA, all in the flasher's
reviewed `PROGRAM_SITES`; the program stamp keeps 0x2FBA, so only sector 0x30000 is erased besides the calibration.
The tuner app (`../tuner/`, Patches and Flash tabs) runs the same steps.

```bash
python3 -I projects/two_step/build_two_step.py --in projects/dumper_flasher/dumps/car_8200483739_full.bin --out projects/dumper_flasher/dumps/patched/two_step_wot_fuel_3500.bin --rpm 3500 --trigger wot --cut fuel
python3 -I projects/dumper_flasher/flash_write.py --image projects/dumper_flasher/dumps/patched/two_step_wot_fuel_3500.bin --dry-run
python3 -I projects/dumper_flasher/flash_write.py --image projects/dumper_flasher/dumps/patched/two_step_wot_fuel_3500.bin --emulate
```

| Check (offline) | Result |
| --- | --- |
| Build (2026-12-10, stamp kept) | 10 entries, 233 bytes listed; output stamps program 0x2FBA (unchanged; fill word 0x13FFFA = `41 38`), calibration 0xDAF4 |
| Byte diff against the full read | 227 calibration bytes + 4 program bytes (0x13BA1D, 0x13BA1F, 0x13FFFA-FB), all in sector 0x30000 |
| `--dry-run` | image OK; program sector 0x30000 only, 1503 blocks |
| `--emulate` (minimal session) | level 2; op 00 grant, `35 80` of the patch sites (the chip = the car's read); erase calibration + sector 0x30000 only; 1503 blocks written; **boot CRC checker 0x2810 passes** (stamp 0x2FBA unchanged, calibration 0xDAF4); 1503 blocks read back equal; op 10: cal 0x7FF2 = F0, no record; final chip = the image, boot block, records and EEPROM area unchanged |

On the car the session takes ~7 min with the ignition on and the engine off (1503 blocks written at ~364 B/s, then
read back): battery charger on. (The first build recomputed the program stamp instead: 3756 blocks, ~16 min with the
old `--program` session.) Behaviour: limit at 3500 rpm while stopped **and** at wide-open throttle (FD6C.6,
relative TPS > 164 counts, off at ≤ 158); a free rev at standstill below WOT is unlimited.

## 4. Trigger: choose one

| | `p25`: switch on input P2.5 | `wot`: wide-open throttle, no wiring |
| --- | --- | --- |
| Activates when | stopped **and** switch active | stopped **and** FD6C.6: relative TPS E26E > cal 0x225A + cal 0x2259 = 164 counts, off at ≤ 158 (`sens_tps_relative` 0x13B560) |
| Changes | calibration only | calibration + 4-byte code change |
| Wiring | switch to an ECU pin (clutch pedal switch = classic two-step) | none |
| Free-revving at standstill | normal while the switch is off | **always limited at WOT while stopped** |
| VSS fault (FD90.7) | limit whenever the switch is active, at any speed | **limit at WOT in every gear**: limp-like, but safe |
| Open points | **connector pin of P2.5 is unknown** (nothing wired to it per the service manual; `p25` needs a new wire); polarity: FDB6.5 = 1 when the pin reads high (P2.5 is not inverted, debounce `io_debounce_p2_inputs` 0x117F58, mask 0x3A8, inverted 0x180) | none in the ECU |

P2.5 is the ECU's **reverse-gear switch** input (DDT2000 name). It is **not wired on this car**: the service manual's diagrams wire the
reverse-lamp switch to the lamp only (`re/e2/FIRMWARE.md` §9.1). The car logs cannot show it either way, because FD6C.1 is read
only when cal 0x033A bit 7 = 1:
the factory FD50.0 mode is a reverse / low-gear limit, so `p25` reuses that input for a clutch or launch switch.

Recommendation: start with **`wot`**, because it needs no wiring and every part of the path is confirmed in the code.
Move to `p25` with a clutch switch once the pin is found (§7), if a free rev at standstill is wanted.

## 5. Cut type: fuel (default) or spark

**Stock E2 has no spark-cut limiter, but both coil ISRs contain a factory spark-cut test** (high). At the anchor-tooth
event of each coil cycle (`isr_cc1_ign_coil_a` 0x114E86, block 0x114EF0-0x114F47; `isr_cc2_ign_coil_b` 0x115432,
block 0x11549C-0x1154F3), if cal 0x23E2 ≠ 0, it skips the cycle by a counter (cal 0x23E3 ≠ 0: one event in cal 0x23E4, RAM 0xF75A) or a
**256-entry byte table** (cal 0x23E3 = 0: skip when cal byte 0x23E5 + F75B = 0, counter 0xF75B; 0x114F30-0x114F44;
corrected 2026-12-20, it is not a bit pattern). Both coil ISRs step the same counters, so they count every 180° event
in the firing order; the table (cal 0x23E5-0x24E4, all 0xFF in the car, read by nothing else) can express any per-
cylinder pattern. Neither mode is gated by rpm or a flag. Skipping jumps to the end-of-cycle state (0x11535C / 0x115908): the coil
is never charged, so there is no dwell and no spark, and FD62.13 / FD62.14 is set (copied to FD62.12 at 0x113960).
cal 0x23E2-0x23E5 = `00 00 00 FF` in the car and in E2, so it never runs. Nothing else reads cal 0x23E2-0x23E5
(grep of the E2 disassembly). Same structure as E3 (`fdiff` 0x114E70 / 0x11541E: identical apart from the cal
address); the E3 write-up is [`re/e3/subsys/crank_isr.md` §5](../../re/e3/subsys/crank_isr.md) (E3 addresses).

`--cut spark` replaces those two 88-byte test blocks with a launch cut (disassembled in Ghidra after patching, high):

```
0x114EF0  jnb  0xfd50.0, done            launch flag off -> normal spark
          exts #0x10,#1 ; mov r0, 0xa3e2 r0 = cal word 0x23E2 (spark-cut rpm)
          cmp  r0, 0xe438 ; jmpr cc_NC, done           RPM <= limit -> normal spark
          cmp  CC1, 0xf930 ; jmpr cc_NE, done          only at the anchor-tooth event (stock check)
          cmp  r7, 0x461a  ; jmpr cc_NE, done          ... and in state 0 (stock check)
          bset 0xfd62.13 ; jmpa 0x11535C               stock skip path: no dwell, no spark this cycle
          26 x nop (dead)
0x114F48  done: bclr 0xfd62.13 (stock)
coil B: CC2 0xFE84 / 0xF93E, r8 / 0x4628, FD62.14, skip state 0x115908, done 0x1154F4
```

- E438 is recomputed every 180° (`crank_calc_rpm` 0x132042), so the decision is made spark by spark. No hysteresis:
  the engine dithers around the limit with single sparks dropped.
- Wasted spark: one skipped coil cycle removes one cylinder's combustion (1+4 or 2+3; the partner is on its exhaust
  stroke).
- **Fuel keeps flowing**, so the fuel limit is a backstop at rpm + `--fuel-margin`.
- The misfire monitor (monitor D, fault 0x23) is paused while FD50.0 is set (high, asm 2026-12-21):
  `diag_mon_d_run` 0x135C52 runs every TDC (`os_task13_tdc` 0x13870C) and re-checks `diag_mon_d_enable_cond`
  0x1363D6, which clears the enable FD76.1 when FD50.0 is set (0x136484); with FD76.1 clear the running states 0x20 /
  0x40 fall back to idle 0x10 (0x135CF8, 0x135D1E), and counting starts again only after the settle count cal 0x19DB.
  FD50.0 is set as soon as the trigger is held while stopped, before rpm reaches the spark-cut limit, and the cut
  ends with FD50.0, so no skipped spark is ever counted. The same covers the fuel-cut hold.

| | Fuel cut (default) | Spark cut |
| --- | --- | --- |
| Code change | none (`--trigger p25`) | 2 × 88 bytes in the coil ISRs |
| What leaves the cylinder when cut | air only | **unburnt mixture** |
| Sound / feel | soft stutter | sharp crackle, pops in the exhaust |
| Catalyst | safe | **heats up fast, can melt or crack with long holds**; the car's calibration uses the downstream O2 sensor (catalyst monitoring, `CAR_VS_E2.md`) |
| Hold precision | ±9 rpm hysteresis, 8 ms task | spark by spark, every 180° |

**Recommendation: fuel cut for regular use.** Spark cut only for short holds (a few seconds), and expect catalyst
wear. A spark cut builds no boost on this naturally aspirated engine.

~~Open point~~ (resolved 2026-12-20, high): the coil diagnosis 0x115B18 evaluates the feedback only while the coil
output is driven (P2.1/P2.2 → FD64.10/.11) and inhibits a coil (FD62.8/.9) only after two over-threshold dwells in a
row; a skipped cycle has no dwell and is never evaluated ([`crank_isr.md`](../../re/e2/subsys/crank_isr.md), coil
diagnosis).

**Offline test of the patched blocks** (`test_spark_cut.py`, 2026-12-20): both blocks run in the C166 emulator from
Ghidra's decode (`spark_cut_ghidra.s`, the bytes it decoded are recorded and checked). 14 cases pass: no skip with
FD50.0 clear, at or below the limit, at another tooth or in another state (the stock CCx/state checks, which compare
with the *word at* 0x461A / 0x4628); skip to the stock end-of-cycle state and FD62.13 / FD62.14 set above the limit at
the anchor tooth. The ISR runs in its own register bank (`scxt CP,#0xFA5A` at 0x114E86), so the full-word load into r0
is safe (the stock block loads only RL0).

**Spark-cut image for the car** (2026-12-20): `two_step_wot_spark_3500` = WOT trigger + spark cut above 3500 rpm, fuel
cut above 3750 (`--fill-like` the WOT fuel image, so sector 0x30000 stays as on the car and the flash erases only the
calibration and sector 0x10000; program stamp 0x2FBA, calibration F02A).

```bash
python3 -I projects/two_step/build_two_step.py --in projects/dumper_flasher/dumps/car_8200483739_full.bin --trigger wot --cut spark --rpm 3500 --fill-like projects/dumper_flasher/dumps/patched/two_step_wot_fuel_3500.bin --out projects/dumper_flasher/dumps/patched/two_step_wot_spark_3500.bin
python3 -I projects/two_step/test_spark_cut.py projects/dumper_flasher/dumps/patched/two_step_wot_spark_3500.bin
```

## 6. Behaviour to expect

- Stopped, trigger on (fuel cut): engine holds at the launch RPM ±9 rpm (fuel on/off every 8 ms pass; hysteresis cal
  0x274A is shared with the main limiter, so it is not changed).
- Car starts to roll: the first valid VSS period sets E282 below 0xFF, and FD50.0 clears within a few 4 ms passes. A
  period needs 8 speed pulses (`isr_cc6_speed_capture` 0x11686A; `vss_speed_calc` 0x13BD42 every 100 ms) with no gap
  longer than the presence hold: `vss_present_timer` E049 = cal 0x22D5 (12, car = E2) × 32 ms (timer slot 0, prog
  0x112230) = **0.38 s**. So the limit releases after ~9 pulses ≈ 1.7 m of travel, once the car moves faster than one
  pulse per 0.38 s ≈ 1.8 km/h (at ~5295 pulses/km, FIRMWARE §18 item 4, med); at 5 km/h that is ~1.2 s. A wrapped
  ratio (byte cast) also releases: early release is the safe direction.
- Car stops again: 0.38 s after the last speed pulse `vss_plausibility` 0x13BC02 sets E282 = 0xFF and speed 0, so the
  two-step is armed again at every stop (med: pulse rate and timer slot not measured).
- Trigger released: FD50.0 clears on the next pass.
- RPM choice: K7M peak torque is about 3000 rpm; 3000-4000 rpm suits a front-wheel-drive car on street tyres. The
  script accepts 1000 rpm up to the main limit (6000).

## 7. Needs the car / bench

1. **Complete read: done for cal + program (2026-12-07).** The level-1 boot read (`../dumper_flasher/l1_read.py`) filled
   the program header and cal 0x2E00-0x7FFF; it is the default `--in`. The script verifies the car's own stamps and still
   checks every patched byte against the K-line dump. Still not read: boot block and EEPROM emulation (level 2 or bench),
   which matters only for a whole-chip backup, not for a cal + program write.
2. **`p25` only:** find what, if anything, is wired to P2.5 and its connector pin (continuity, ECU unplugged,
   [FIRMWARE §18](../../re/e2/FIRMWARE.md) item 6), and its idle level with the key on. Use a switch that drives the pin to
   the level that sets FDB6.5 = 1 while the clutch is pressed. FDB6.5 is visible in LID 0x93.
3. ~~**FD26.6 / FD6C.0** (ch12 input) = 0 at standstill~~: 0 in every car probe (§2).
4. **After the flash, before any test:** no fault 0x36/0x37 (Mode 03, LID 0xAF). `--cut spark`: the patched blocks pass
   the emulator test and the skipped cycles cannot trip the coil inhibit (§5); patched images go to the car without a
   bench test (owner decision 2026-12-10). On the car: short holds only, then faults (AF, AD) and the launch block log
   (FD20.7 should stay off below 3750: the spark cut holds the rpm, the fuel cut is only the backstop).
5. ~~**Car test, stopped**~~ (2026-12-20, WOT build 3500 rpm, neutral, `../logger/logs/run8_twostep_test.csv`, LIDs
   A2 + A3 at 13 rows/s; high):

   | Event | Result |
   | --- | --- |
   | WOT 1.5 s, then 3.6 s (TPS 91 %, speed 0) | rpm held at **3605 / 3601 mean** (3250-3851 and 3393-3816 at 76 ms samples): fuel-cut bounce around the 3500 limit with ~100 rpm overshoot in neutral |
   | Flags | FD6C byte 0x80 → **0xC2** at WOT (FD6C.6 WOT and FD6C.1 trigger set); FD7A.1 ("used", latched) set from the first WOT and stays |
   | Throttle released | FD6C.1 clears at once; the limit is off: rpm briefly 4067 with the throttle closing (fuel back on) |
   | Part throttle blips | up to ~2400 rpm, no flags, no cut |
   | Faults | none before the test (LIDs AF, AD) |
6. **Rolling release:** pull away slowly with the trigger held; check the RPM passes the launch limit at walking pace.
   ~~Logged~~ 2026-12-20 (`../logger/logs/run9_launch.csv`, launch block EB, 22.2 rows/s; high):

   | t (s) | What the log shows |
   | --- | --- |
   | 2.8-3.3 | throttle ~85 % while stopped: **FD6C.6 stays 0, so no two-step**: free rev to the 6000 limit (FD20.7). The WOT flag came on between 86.5 % and 90.3 % displayed TPS: the pedal must be fully down |
   | 5.76 | TPS 90 % → FD6C.6, FD6C.1 and FD50.0 set together |
   | 5.8-7.4 | held at 3400-3870 rpm (rev-limit cut FD20.7 toggling), MAP 92 kPa; advance drops to ~1.4° BTDC on each fuel return |
   | 7.47 | clutch biting: speed pulses present (FD50.7), rpm dips to 3114, still limited (FD50.0) |
   | 7.83 | first speed reading **16 km/h**, E282 255 → 205: FD50.0 clears, **0.36 s after the first pulses**; rpm 3532 |
   | 7.8-9.9 | normal acceleration in 1st (E282 203-206), no further limiting; lift at 5760 rpm, 40 km/h |

   The limit was active only while rpm was below the launch point anyway, so the release delay costs nothing, as felt.
   E282 cannot show wheelspin: the speed sensor sits on the gearbox, so rpm/speed stays the gear ratio while the
   driven wheels spin.

## 8. Relies on (E2)

[`re/e2/FIRMWARE.md`](../../re/e2/FIRMWARE.md) §6.2 (spark chain), §7.2 (cuts and limits), §9 (I/O table, P2.5),
§14.2 (LIDs), §18 (car measurements); [`fuel.md` §4](../../re/e2/subsys/fuel.md) (rev limiter, full-load detection and
lambda); [`ignition.md` §1-§2](../../re/e2/subsys/ignition.md) (units, base map selection);
[`sensors_idle_ac.md` §2.1](../../re/e2/subsys/sensors_idle_ac.md) (E282); [`crank_isr.md` §3, §5](../../re/e2/subsys/crank_isr.md)
(RPM, coil outputs); [`re/e2/tables/TABLES.md`](../../re/e2/tables/TABLES.md) (maps 0x039C, 0x07BB, 0x066C, 0x0722,
0x0B7A, 0x0B8E, 0x15AE, 0x15C2); [`re/e2/ERRATA.md`](../../re/e2/ERRATA.md) (CRC checker and stamps);
[`../dumper_flasher/CAR_VS_E2.md`](../dumper_flasher/CAR_VS_E2.md) (car calibration).

## 9. E3 → E2 mapping used for this port

Each E2 address was read in the E2 disassembly, not taken from a name. "fdiff" = `re/tools/fdiff.py` reports the
E3 function identical to the E2 one after address translation.

| Item | E3 (old design) | E2 / car | How verified | Conf |
| --- | --- | --- | --- | --- |
| trigger / stop logic | `vss_pulse_monitor` 0x13C49E | 0x13B95C | fdiff identical; E2 asm 0x13BA12-0x13BA4E | high |
| second-limit flag | FD4A.12 | FD50.0 | set/cleared only in 0x13B95C; 8 readers listed in §2 | high |
| option bit | cal 0x0137 bit 7 | cal 0x033A bit 7 | `movbz r4,0x33a; and #0x80` at 0x13BA12 | high |
| trigger bit / input | FD68.1 ← FDB8.5 | FD6C.1 ← FDB6.5 (P2.5) | bmov at 0x13BA1C; FDB6 = debounced P2 (0x117F58) | high |
| WOT flag | FD68.6 | FD6C.6 | set/cleared in `sens_tps_relative` 0x13B560 | high |
| set / keep thresholds | cal 0x2233 / 0x2234 | cal 0x22ED / 0x22EE | cmpb at 0x13BA26 / 0x13BA44 | high |
| N/V ratio | E2B0 | E282 | 0xFF on VSS time-out in `vss_speed_calc` 0x13BD42 (fdiff 0x13C884 identical) | high |
| VSS fault | FD8C.7 | FD90.7 | jnb at 0x13BA2C; DTC 8 path in 0x13BD42 | high |
| "used" latches | FD76.1 / FDD6.1 | FD7A.1 / FDD6.1 | bset at 0x13BA32/34 | high |
| rev limiter | `fuel_cut_logic` 0x12962C, cal 0x2C60 / 0x2C62 / 0x2C68, RPM E468 | 0x129A26, cal 0x2742 / 0x2744 / 0x274A, RPM E438 | fdiff identical; asm 0x129CAC-0x129CEA | high |
| spark map | `ign_base_advance_calc` 0x126B92, map 0x05B8 ← 0x0199 | 0x126F76, map 0x07BB ← 0x039C | fdiff identical; asm 0x126FE2 | high |
| full-load threshold | 0x098B ← 0x0977 | 0x0B8E ← 0x0B7A | asm 0x129EF0 | high |
| full-load lambda | 0x1500 ← 0x14EC | 0x15C2 ← 0x15AE | pointer table 0x111E44 read from the image | high |
| misfire-type monitor | 0x136D7E | 0x1363D6 | fdiff identical; asm 0x136484 | high (address) |
| alt-mode switch | 0x13CB80 | 0x13C03E | fdiff identical; asm 0x13C09A | high |
| coil ISRs, test block | 0x114EDA / 0x115488, cal 0x2900, FD5E.2/.3, skip 0x115348 / 0x1158F6 | 0x114EF0 / 0x11549C, cal 0x23E2, FD62.13/.14, skip 0x11535C / 0x115908 | fdiff 0x114E70 / 0x11541E (cal address only); patched blocks disassembled | high |
| CRC | prog init 0x110070 "43", range 2 to 0x12FFFB; cal descriptor cal 0x77F0, range to 0x10F7DF | prog init 0x3046, range 2 to 0x12FFFF; descriptor cal 0x7FE0, range to 0x10FFCF | recomputed on the E2 image: 0x2FBA / 0xF5FF match | high |

## 10. Next steps

1. ~~Read the whole ECU~~: cal + program read 2026-12-07 (§7 item 1); builds from it are stamp-consistent.
2. Decide the trigger and launch RPM; for `p25`, find the pin. Read P2.5's open level (§3a).
3. ~~Build from the full read~~ (§3a: `p25` / fuel / 3500, flasher dry run and emulated session pass); flash, then
   car test as in §7.
4. Optional: combine with the nitrous retard patch (`../nitrous/`) once that is ported to E2. Both change the
   calibration: build them in sequence and recompute the stamps once at the end.
