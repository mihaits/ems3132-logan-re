# Logan K7M Wet Nitrous Build Plan

Dec 3, 2026 · @Mihai Zăvoian

> **Updated 4 Dec 2026 from the finished firmware reverse-engineering**, and **re-targeted to the car's E3 (Euro 3)
> software S110140023A** (cal 8201010375; analysis under `../../re/e3/`, the earlier E2 analysis under `../../re/e2/`).
> Changed: the timing approach (a fixed retard, not a second table), the pin 18 override voltage, checksum handling
> (E3 checks CRCs in the background), how the ECU is read, Phase 0/1 and the old "Handover" section (now a status
> summary). Everything else is the original plan.

## Overview

The plan is a branded NX wet single-nozzle kit with purge on the Logan Mk1 1.6 8V (K7M), stepped 25 → 35 → 50 hp, with timing pulled by a patched stock EMS3132 ECU and every shot gated by fuel pressure and wideband logging. Track use only.

| Item | Choice |
| --- | --- |
| Car | Dacia Logan Mk1, 1.6 8V K7M, about 87 hp / 128 Nm stock |
| System | Wet, single nozzle before the throttle body (plastic intake manifold) |
| Kit | Nitrous Express Mainline EFI (ML2000), 10 lb bottle, plus NX purge kit |
| Shot plan | 25 hp → 35 hp → 50 hp ceiling on stock internals |
| Timing | Stock E3 ECU, patched: a fixed retard (N × 0.375°) subtracted from every cylinder's final advance while armed ([PATCH_RETARD.md](PATCH_RETARD.md)) |
| Arm signal | A/C pressure input (pin 18) overridden by a relay while armed and read directly by the patch, or the unused P2.7 input if it reaches a connector pin (choice open, see [README.md](README.md)) |
| Safety | Fuel pressure switch + logged sensor, wideband, RPM/TPS window on an ESP32 controller |

## Engine and ECU facts

The K7M is an understressed iron-block 8V with a low 9.5:1 compression ratio. Its EMS3132 ECU can be read and reflashed with a tool that supports it (for example PCMflash module 38) or on the bench. The running E3 application has no ReadMemoryByAddress, but its dynamic-identifier memory windows cover most of the program and part of the calibration (see [../dumper_flasher/](../dumper_flasher/README.md)).

| Item | Value | Note |
| --- | --- | --- |
| Engine | K7M 710, 1598 cc, 79.5 × 80.5 mm | [Wikipedia](https://en.wikipedia.org/wiki/Renault_K-Type_engine) |
| Output | 64 kW (87 PS) at 5500 rpm, 128 Nm at 3000 rpm | about 54 hp/litre |
| Block / head | Cast iron / aluminium 8V, CR 9.5–9.7 | [mymotorlist](https://mymotorlist.com/engines/renault/k7m/) |
| Rods / head | Shared with the 1.4 K7J | [lkard-lk](https://lkard-lk.ru/avtolyubitelyu/dvigatel-k7ma812-tehnicheskie-harakteristiki) |
| Intake manifold | Plastic | a turbo Logan owner swapped it for aluminium |
| ECU | Siemens/Continental EMS3132, C167 at 16 MHz (confirmed by the RE), 29F200 flash (256 KB); software S110140023A (E3), cal 8201010375 | [PCMflash module 38](https://iobd.io/pcmflash-module-38) |
| Rev limit | 6000 rpm, fuel cut only (E3 cal 0x2C62; E2 cal 0x2744) | from the RE; the 3000–5500 rpm spray window sits below it |
| Injectors | Bosch 0280158034 (Renault 8200227124), 116 g/min n-heptane at 3 bar | [cars245](https://cars245.com/en/item/bosch-0280158034-injector/) |
| Fuel system | Returnless, regulator in the tank module, 3–3.5 bar | [aubito](https://aubito.ru/en/renault-logan/removing-and-repairing-the-fuel-module-of-a-renault-logan) |
| Knock sensor | Yes: pin 19 shield, pin 20 signal | [EMS3132 pinout](https://www.digital-kaos.co.uk/forums/showthread.php/177015-Renault-EMS-3132-ECU-wiring-diagram) |
| Fuel pressure input | None: the ECU never sees rail pressure | add our own sensor |
| Spare inputs | Pin 18 (A/C pressure) and 85 (power steering) are in use on this car | pin 18 override is the plan |

Estimated injector duty at stock peak power is about 65–75%. A wet kit adds its own fuel, so injector headroom does not limit the shot.

## Evidence and shot sizing

Two Logan turbo builds ran roughly 115–130 hp on stock pistons and rods without engine failure, so a 50 hp shot is the ceiling and 35 hp the everyday setting.

| Build | Engine | Setup | Result |
| --- | --- | --- | --- |
| [Kaizzer, Moscow 2020](https://www.drive2.ru/l/573527531232166772/) | K7M 1.6 8V | IHI RHF5, 0.3 bar (0.5 planned), stock EMS3132 | 0–100 km/h in 9 s; differential ring broke on a hard launch, engine fine |
| [JackSS, Moscow 2016](https://www.drive2.ru/l/10266780/) | K7J 1.4 8V (same head and rods) | IHI turbo, 0.4 bar, stock injectors, reflashed ECU | 0–100 km/h about 8.5 s; about 26,000 km logged on stock internals |

The power figures are estimates from boost level; neither owner posted a dyno sheet.

| Shot | Added torque at 3500 rpm (est.) | Verdict |
| --- | --- | --- |
| 25 hp | about 50 Nm | First step, wide margin |
| 35 hp | about 70 Nm | Everyday setting |
| 50 hp | about 100 Nm | Ceiling on stock internals; clutch likely slips |
| 75 hp+ | — | Needs forged pistons; not proven on this engine |

What breaks first, in order: pistons from detonation, then the clutch and differential, then the head gasket.

## System design

The solenoids fire only when five conditions hold at once, and the ECU pulls timing from the same arm signal.

&#91;embedded content: activation interlocks · 4 software conditions, 1 hardware switch, timing path\]

The fuel pressure switch sits in series with the relay, so a lean shot is blocked even if the ESP32 fails; the purge button runs outside this chain.

**Plumbing**

- Bottle in the boot, upright, valve to the rear; -4AN braided feed under the car, away from the exhaust.
- NX purge solenoid teed in before the nitrous solenoid, venting outside the engine bay.
- Nitrous and fuel solenoids under the bonnet; the fuel side tees into the feed line at 3–3.5 bar (constant pressure suits a wet jet).
- One Piranha nozzle in the intake tube just before the throttle body, so the fuel spreads evenly over four cylinders and the plastic plenum stays out of a backfire's way as far as possible.

**Activation interlocks (ESP32 controller + hardware relays)**

1. Arming switch on.
2. Full throttle, read from the TPS signal.
3. Engine speed inside the window, about 3000–5500 rpm, read from the tachometer output (pin 70).
4. 3rd gear or higher (speed vs RPM ratio).
5. Fuel pressure above the switch setting; the Nitrous Outlet switch breaks the solenoid feed in hardware, independent of the ESP32.

**ECU timing patch**

- When armed, a relay switches EMS3132 pin 18 from the A/C pressure sensor to a fixed voltage of about **4.3–4.5 V**:
  above the stock high-pressure compressor cut (3.86 V) and below the stock sensor-fault threshold (4.75 V). The
  original 4.7 V left almost no margin to that fault threshold. Stock code ignores pin 18 until the A/C has been
  switched on once since key-on, so the E3 patch reads the ADC word 0xF9A0 itself, inside the retard code
  (`re/e3/subsys/sensors_idle_ac.md` §2; [PATCH_RETARD.md](PATCH_RETARD.md) §2 variant B).
- The patched firmware treats pin 18 above about 4.1 V as "nitrous armed" and subtracts N × 0.375° from every
  cylinder's final advance (E3 patch 0x12B55E; spare cal 0x0B1C holds N; 2° ≈ N 5–6 for 35 hp, 3–4° ≈ N 8–11 for
  50 hp — E3 runs up to 2–9° more base advance at high load than E2, so lean towards the upper values). It is one
  global retard, applied in all modes while armed; the WOT/RPM gating stays with the ESP32 arming logic.
- No fault is logged if the override stays inside 0.15–4.75 V; an out-of-range value sets the A/C-pressure fault
  but no OBD code or MIL. If the A/C path is active, the stock logic also cuts the compressor (wanted at WOT) and may
  switch the fan to high.
- Alternative arm input: P2.7 (in E3 the input of an alternative A/C PWM request that this calibration does not use;
  its debounced bit has no reader; connector pin still to be found by continuity). This leaves the A/C untouched.
  P2.4 is no longer a candidate (E3 has a consumer).
- Knock control stays active on top of the retard (up to 11.25° extra; a cylinder that knocks hard at high load is
  locked to a fixed 5.25° retard until reset). The new E3 knock adaptation is calibrated off and stays off.
- Checksums: E3 runs a background CRC check of program and calibration every key-on. A patch with stale stamps does
  not light the MIL (no OBD code), but sets internal self-test faults; the plan is to recompute both stamps
  ([PATCH_RETARD.md](PATCH_RETARD.md) §4).
- Fallback if the patch is not ready: a permanent WOT retard of 2–4° above 3000 rpm in the stock base spark map
  (E3 cal 0x0199; E2 0x039C) — also needs the calibration stamp updated.

**Logging**

Wideband lambda, rail fuel pressure, RPM, TPS, solenoid state and bottle pressure, logged on the ESP32 to microSD at 50 Hz or more.

ECU-side data (rpm, MAP, TPS, injector ms, final spark advance, O2, trims) comes from the OBD2 logger in
[../logger/](../logger/README.md) at about 3–10 Hz; it is what shows the retard is actually applied.

## Bill of materials

The branded build comes to about $1,255 before shipping and import, roughly €1,500 landed in Romania. Prices were checked on 3 Dec 2026 unless marked est.

| Part | Price (USD) | Where |
| --- | --- | --- |
| NX Mainline EFI single-nozzle kit, 10 lb bottle (ML2000) | 524.90 | [Nitrous Express](https://nitrousexpress.com/universal-nitrous-systems/mainline-efi-single-nozzle-system-with-10lb-bottle) |
| NX purge valve kit, -4AN manifold (15600) | 182.86 | [CSP Racing](https://www.cspracing.com/nitrous-express-15600-nitrous-purge-valve-4an-manifold-push-button-and-vent-tube/nxprs-15600/) |
| NX jets for 25/35 hp, nitrous + fuel (2 × 20.95) | 41.90 | Newegg NX listing; check NX jet chart for sizes |
| Nitrous Outlet fuel pressure safety switch, 20–120 psi (00-60001) | 66.99 | JEGS |
| Nitrous Outlet arming toggle with boot | 9.99 | Walmart |
| Spartan 3 Lite V2 wideband + LSU 4.9 | about 150 (controller alone 81.99) | [DIYAutoTune](https://diyautotune.com/products/spartan-3-lite-v2-wideband) |
| Fuel pressure sensor, 0–100 psi, 0.5–4.5 V, 1/8 NPT | 18.49 | [eBay](https://www.ebay.com/itm/315682429068) |
| PCMflash dongle + module 38 (Renault K-line, EMS3132) | 105 + 4% fee | [dongle](https://iobd.io/pcmflash-usb-key), [module](https://iobd.io/pcmflash-module-38) |
| J2534 K-line adapter (check PCMflash list) | about 40 (est.) | — |
| ESP32, ADS1115, microSD, optocouplers, relays for pin 18 and solenoids | about 25 (est.) | — |
| Fuel tee and quick-connect to AN adapter | about 25 (est.) | measure the feed line first |
| Wideband weld-in bung and welding | about 20 (est.) | — |
| Spark plugs, one step colder, set of 4 | about 25 (est.) | — |
| First nitrous fill, 10 lb | 60–100 (est.) | see supply plan |

Add about $100 shipping from the US, about 21% Romanian VAT and a few percent duty. Buy the clutch separately once you reach 50 hp.

## Nitrous supply in Romania

No motorsport refill service turned up in Romania, so the plan is an industrial gas cylinder plus your own transfer setup.

- **Source:** Linde, Messer or SIAD supply nitrous in 10 L (7.5 kg) and 40 L (30 kg) steel cylinders ([SIAD leaflet](https://mediately.co/ro/drugs/3Y8a9KLBAczlbeooHSZxCrx4YqP/protoxid-de-azot-medicinal-siad-gaz-medicinal-lichefiat)). Ask the Cluj depot for technical or food-grade (E942), not medical.
- **Transfer:** NX bottle transfer kit, [€395 at LL Racing](https://www.llracing.eu/spd/NX-15910/Bottle-Transfer-Kit), or a DIY gravity transfer (supplier cylinder inverted, your bottle chilled, fill by weight) for about €40 (est.).
- **Yield:** a 30 kg cylinder fills a 10 lb (4.5 kg) bottle about 6 times.
- **Benchmark:** US shops charge about $5–15 per lb, so $40–100 per 10 lb fill.
- **Shipping:** order bottles empty.

* [ ] Call the Linde or Messer depot in Cluj: availability, grade, price, rental terms
* [ ] Confirm the current Romanian rules on selling nitrous to individuals

## Build and tuning phases

Each phase ends with a check that must pass before the next one starts.

**Phase 0 — Baseline**

- [ ] Read and back up the EMS3132 flash and EEPROM; note HW/SW/calibration IDs
- [ ] Compression and leakdown test (the engine seeps oil)
- [ ] Fit the wideband and fuel pressure sensor; log stock WOT pulls (AFR, rail pressure, RPM)
- [ ] Measure injector pulse width: logged by the ECU logger (`inj_ms`); a scope on one injector is a cross-check
- [ ] Run the ECU logger on the car (`../logger/`), check its values against the dash and a timing light

**Phase 1 — ECU patch**

- [x] Map the flash, vectors, timing chain and the pin 18 ADC routine (done in Ghidra: `../../re/`)
- [ ] Confirm the car's own software is S110140023A (E3, logger `--probe` + full read); if not, re-find the offsets on the car's image
- [ ] Choose the arm input (pin 18 read in the patch, or P2.7); assemble the patch at 0x12B55E and verify the bytes
- [ ] Set N in cal 0x0B1C; keep cal 0x0150 = 0 and cal 0x7FF2 in 0xF0..0xFE; recompute the program stamp (0x110010) and the calibration stamp (cal 0x77F0); check what the flashing tool expects
- [ ] Bench-test on a spare E3 ECU with the arm input: retard appears in logged advance, no new DTCs, FD6C.5 / self-test faults clear (LID 0xA0 / 0x92)
- [ ] Fallback if needed: permanent 2–4° WOT retard above 3000 rpm in base map cal 0x0199

**Phase 2 — Install**

- [ ] Bottle, brackets, -4AN feed under the car, purge kit venting outside the bay
- [ ] Nozzle before the throttle body; fuel tee and solenoids
- [ ] Fuel pressure switch in hardware series with the solenoid relay
- [ ] ESP32 controller: arm, TPS, RPM window, gear check, logging
- [ ] Colder plugs, gap about 0.7–0.8 mm; 98–100 RON fuel

**Phase 3 — Tune in steps**

- [ ] 25 hp jets: short pulls, target AFR 11.5–12.0, read plugs, check rail pressure stays flat
- [ ] 35 hp jets: repeat; settle here for regular use
- [ ] 50 hp jets: only after a clean leakdown; expect clutch slip

## Risks and open questions

Detonation on the cast pistons is the main engine risk; the fuel pressure interlock and timing patch exist to prevent it.

| Risk | Mitigation |
| --- | --- |
| Lean shot from fuel pressure sag | Hardware pressure switch + logged sensor; pump flow test at 3.5 bar |
| Detonation | Timing patch, 98–100 RON, colder plugs, step-wise jetting |
| Backfire in the plastic intake | Nozzle before the throttle body; WOT and RPM window only; consider an aluminium manifold |
| Clutch and differential | Spray from 3rd gear only; clutch upgrade before 50 hp |
| Low-rpm spray | Window starts at about 3000 rpm |
| Legal | Not road-legal or RAR-approved; track use only; check insurance |

- [ ] Is the stock fuel pump healthy enough for 35–50 hp? (flow test)
- [ ] Does the patched ECU handle the pin 18 override without side effects? (From the code: no fault inside 0.15–4.75 V; compressor cut and fan-high are expected; confirm on the bench)
- [ ] Where to refill locally, and at what price?
- [ ] Which clutch fits the JH3 gearbox for 230 Nm?

## Firmware analysis status (E2 done 4 Dec 2026, ported to E3)

The analysis was first done on the free stock image `firmware/extracted/logan16_S110140011A_E2_full.bin` (E2) and
then repeated in full for the car's software, `firmware/extracted/logan16_S110140023A_E3_full.bin` (E3,
S110140023A). Nothing has been flashed. E3 results, with where to find them:

| Original question | Answer (E3) | Where |
| --- | --- | --- |
| CPU / flash | Infineon C167 at 16 MHz, AM29F200 256 KB, EEPROM emulated in flash 0x4000–0x7FFF | `re/e3/subsys/os.md`, `re/e3/subsys/nvm.md` |
| Pin 18 channel | ADC ch10 (0xF9A0), read by `ac_pressure_read` 0x11EE2C only after the A/C has been on once; fault < 0.15 V / > 4.75 V, compressor cut 3.86 V | `re/e3/subsys/sensors_idle_ac.md` §2 |
| Spark tables and knock | live base map cal 0x0199 (more advance at high load than E2); final per-cylinder advance 0x12B4BE; knock up to 11.25°; new knock adaptation calibrated off | `re/e3/subsys/ignition.md` |
| Patch point | 0x12B55E–0x12B573 (dead fixed-advance override), retard N in spare cal 0x0B1C | [PATCH_RETARD.md](PATCH_RETARD.md) |
| Checksum | start gate cal 0x7FF2 only; background CRC check of program (0x110010 = 0xBDFB) and calibration (cal 0x77F0) every key-on → internal faults 0x37/0x36, no MIL; recompute the stamps | `re/e3/subsys/diag_comm_boot.md` §4, PATCH_RETARD.md §4 |
| Free flash / RAM | patch fits in place; no unused RAM proven, so the patch tests a pin / reads the ADC directly | PATCH_RETARD.md |
| Live data for validation | KWP2000 identifiers over OBD2 (E3 map), logger written; generic OBD Modes 01–09 also answered on E3 | [../logger/](../logger/README.md), `re/e3/questions/q_kwp_app.md` |

Still to do on the car before any flashing:

- [ ] Read and back up the car's own ECU; confirm its software is S110140023A (E3), or re-find the offsets
- [ ] Board variant (A = production expected; B = calibration-RAM board with CCP over CAN2), from the backup / board
- [ ] Measure pin 18 with A/C off and on (expected roughly 1–3 V) and the ECU's 5 V sensor supply; size the override
      divider for 4.3–4.5 V from it; confirm pin 18 = AN10 by continuity
- [ ] Find the connector pin of P2.7 (or ADC ch14/ch15) if pin 18 is not used
- [ ] Spark zero point ±1° with a timing light against the logged advance
- [ ] Bench-test the patched image (stamps recomputed) on a spare ECU with the arm input: retard sets and clears, no
      fault logged, dash lamps unchanged
- [ ] Check the failure cases: relay stuck armed = A/C off + retarded timing (safe); stuck unarmed = stock timing, no nitrous

## Sources

- [Renault K-Type engine — Wikipedia](https://en.wikipedia.org/wiki/Renault_K-Type_engine)
- [K7M specs — mymotorlist](https://mymotorlist.com/engines/renault/k7m/)
- [K7M/K7J shared head and rods — lkard-lk](https://lkard-lk.ru/avtolyubitelyu/dvigatel-k7ma812-tehnicheskie-harakteristiki)
- [Logan fuel regulator in pump module — aubito](https://aubito.ru/en/renault-logan/removing-and-repairing-the-fuel-module-of-a-renault-logan)
- [EMS3132 pinout — digital-kaos](https://www.digital-kaos.co.uk/forums/showthread.php/177015-Renault-EMS-3132-ECU-wiring-diagram)
- [PCMflash module 38 — iobd.io](https://iobd.io/pcmflash-module-38)
- [Bosch 0280158034 injector — cars245](https://cars245.com/en/item/bosch-0280158034-injector/)
- [Turbo Logan K7M — drive2 (Kaizzer)](https://www.drive2.ru/l/573527531232166772/)
- [Turbo Logan K7J — drive2 (JackSS)](https://www.drive2.ru/l/10266780/)
- [NX Mainline ML2000](https://nitrousexpress.com/universal-nitrous-systems/mainline-efi-single-nozzle-system-with-10lb-bottle)
- [NX 15600 purge kit — CSP Racing](https://www.cspracing.com/nitrous-express-15600-nitrous-purge-valve-4an-manifold-push-button-and-vent-tube/nxprs-15600/)
- [Spartan 3 Lite V2 — DIYAutoTune](https://diyautotune.com/products/spartan-3-lite-v2-wideband)
- [NX bottle transfer kit — LL Racing](https://www.llracing.eu/spd/NX-15910/Bottle-Transfer-Kit)
