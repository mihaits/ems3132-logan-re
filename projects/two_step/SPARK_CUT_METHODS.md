# Advanced spark-cut / rev-limit strategies: survey and fit for the Logan K7M / EMS3132 (E2)

Survey of 2026-12-20 for the two-step (`README.md` §5). Confidence: high / med / low. **[web]** = taken from the cited
source; **[own]** = reasoning or arithmetic; **[code]** = read from the E2 disassembly.

## 0. What the ECU can do per spark event (baseline for every verdict)

| Fact | Source | Conf |
|---|---|---|
| One coil event every 180° crank, alternating coil A (cyl 1+4) / coil B (cyl 2+3); 8.6 ms between events at 3500 rpm | crank_isr.md §5; arithmetic | high |
| The cut decision is taken at the anchor tooth, 49 teeth (294° crank) before the spark reference tooth, i.e. about 270° BTDC of the cylinder that fires: during its **intake** stroke | crank_isr.md §5 (anchor 90→ref 19, 30→79) [own arithmetic] | med (TDC tooth from the doc is M) |
| Each coil event belongs to one known cylinder: coil A alternates cyl 1 / cyl 4 and the ISR already selects that cylinder's advance (F756/F758 by FD5E.4). **Wasted spark does not stop a per-cylinder cut**: skipping a coil-A event removes exactly one cylinder's combustion, and the next coil-A event is the other cylinder | crank_isr.md §5 [own] | high |
| Injection is sequential, one channel per cylinder, with per-injector cut/skip masks (0xFDBC/0xFDCA, rotating 13-step cut pattern 0xFDC2 in E3 doc) | crank_isr.md §7 (E3 addresses; E2 equivalents not checked here) | med |
| Retard path exists: nitrous patch point 0x12B954 subtracts N×0.375° from the per-cylinder advance (task rate, not per-event) | projects/nitrous/PATCH_RETARD.md | high |
| Advance floor: deg BTDC = 0.375·raw − 23 ⇒ raw 0 = 23° ATDC | re/e2/FIRMWARE.md §6.1 | high |
| No clutch switch, no wheel-speed input; VSS from the gearbox (driven wheels, 100 ms update, 8-pulse periods); free input P2.5 (reverse switch, unwired) | README.md §4, §6 | high |

### Factory skip test, read again in the E2 asm (0x114F06-0x114F44, coil B 0x1154B2-0x1154F0) [code]

The README §5 calls cal 0x23E5 a "bit pattern". The code says otherwise (high):

```
counter mode (cal 0x23E3 != 0):  F75A += 1; if F75A >= cal 0x23E4 { F75A = 0; skip }
pattern mode (cal 0x23E3 == 0):  i = F75B; F75B += 1 (8-bit wrap); if byte cal[0x23E5 + i] == 0 { skip }
```

- **F75A and F75B are shared by both coils** (both ISRs increment the same bytes). The sequence of events is
  cyl 1, 3, 4, 2, 1, 3, … so the counters step once per 180°.
- **Counter mode** skips exactly one event in N (N = cal 0x23E4): only 100%, 50%, 33%, 25%, 20% … With N = 2 or 4
  the skip always lands on the same coil / same cylinder (period of the firing order = 4 events). Odd N rotates
  over all cylinders.
- **Pattern mode is a 256-entry byte table, cal 0x23E5-0x24E4**, indexed by the wrapping counter; 0 = skip,
  nonzero = fire. In the car's calibration (= E2) **the whole 256-byte range is 0xFF** and nothing else uses it
  (dump read in this session: next data starts at cal 0x24E6). 256 is a multiple of 4, so entry i always maps to
  the same cylinder slot (i mod 4) relative to wherever the counter started: any per-cylinder pattern with a period
  dividing 256 events (64 engine cycles) is expressible **by calibration alone**.
- Neither mode is gated by rpm or a launch flag (only cal 0x23E2 ≠ 0 and the anchor/state checks). The current
  `--cut spark` patch removes both modes; a better patch keeps the table lookup and adds the launch/rpm gate.
- README §5 corrected accordingly (2026-12-20).

## 1. Progressive / soft cut

**How it works [web].** The cut fraction rises across an rpm band above the limit instead of switching 0→100%.
Adaptronic: limit + 200 rpm band, 1% cut per 2 rpm, full cut at the top ([Adaptronic](https://s3.amazonaws.com/adaptronicupdaterfiles/Image/Support/EN/EN_MOD_014_ENGINEPROTECTION.html)).
MaxxECU "control range", recommended 200-400 rpm, small values give a harsh limit; patterns "Random (normal)"
or "Sequential" ([MaxxECU](https://maxxecu.com/webhelp/settings-limits-rev_limit.html)). Haltech soft cut
"randomly cut[s] individual injection or ignition outputs" ([Haltech Main Limiter](https://support.haltech.com/portal/en/kb/articles/main-limiter));
Haltech's Cut-Off type adds a cut % and a pattern "adder" ([Haltech Aux Limiter](https://support.haltech.com/portal/en/kb/articles/aux-limiter)).
Link G4X: progressive cut with an adjustable control range ([Link G4X spec](https://linkecu.com/documentation/G4X%20PlugIn%20ECU%20Specifications.pdf?swcfpc=1)).
Hondata: soft limiter = "progressive cylinder cut" starting up to ~200 rpm early ([Hondata](https://www.hondata.com/help/smanager/revlimits.htm)).
rusEFI exposes `setSparkSkipRatio()` (never skips two consecutive ignitions) and `setSparkHardSkipRatio()`
([rusEFI Lua wiki](https://github.com/rusefi/rusefi/wiki/Lua-Scripting)).

**Needs:** a per-event cut decision with a fraction input; a pattern generator that spreads cuts over cylinders.
Per-cylinder output control: yes (have it). Fast rpm: the limit decision is per 180° here (E438), adequate.

**Pattern choice for a 4-event cycle [own, high].** A deterministic "skip 1 in N" or a sigma-delta accumulator
locks onto one cylinder whenever the fraction is a multiple of 1/4 (25%, 50%, 75%): the same cylinder is always
cut (uneven plug/exhaust heat, rough). Fixes: (a) random (8-bit LFSR, ~10 instructions), (b) sigma-delta plus a
dither/rotation offset, (c) the factory table with hand-designed rotating patterns.

**Required cut fraction at the two-step [own, low-med, rough numbers].** Stopped at WOT, clutch in, 3500 rpm: the
engine must burn only enough to cover friction/pumping (~5-7 kW) out of ~50 kW indicated at WOT ⇒ **~85-90% of
events cut** in steady hold. Counter mode cannot express that (max non-full fraction 50%); a table or computed
fraction can.

**Fit for this ECU.**

| Implementation | Expressible? | Code | Verdict |
|---|---|---|---|
| Counter mode (cal only) | 1/N only, ≤50% or 100%, cylinder lock for even N | none, but ungated | Not useful at a WOT hold |
| Table mode: rows of patterns selected by rpm overshoot (e.g. 8 rows × 32 entries, row = min(7,(rpm−limit)/32)) | any fraction in 1/32 steps, rotation designed in | ~40-60 bytes, fits the 88-byte block (current patch leaves 52 bytes of NOPs) | **Feasible, recommended form** (med until bench-run) |
| Computed sigma-delta + LFSR | any fraction, random | ~30-50 bytes, uses F75A/F75B as state | Feasible |

Risks: same as any spark cut (§3): unburnt mixture into the exhaust at ~85-90% cut rate during a hold.

## 2. Retard-then-cut and pure retard limiters

**How it works [web].** Speeduino: soft limit applies an absolute timing, hard limit cuts ignition; the page itself
says retard alone is "generally not sufficient" to stop rpm rising ([Speeduino wiki mirror](https://gitea.interbiznw.com/speeduino/wiki.js/src/commit/2c4a48caefda56dc0f8cd7bc886db1155af6af28/configuration/Launch_Flatshift.md)).
MaxxECU adds an "Ignition retard" during limiting and warns retard builds boost on turbo engines ([MaxxECU](https://maxxecu.com/webhelp/settings-limits-rev_limit.html)).
HP Tuners' soft limiter is a closed-loop (P/I gains, feed-forward) controller with an ignition-retard part
([HPT](https://docs.hptuners.com/CORE_ECU_Parameter_Guide/Engine_Protection/Soft_Limiter/Tunable_Parameter/Soft_Limiter_Ignition_Retard_Enabled/)).
Haltech/Invent-labs: heavy retard (spark ATDC) in launch is a turbo anti-lag tool ([Haltech](https://support.haltech.com/portal/en/kb/articles/how-launch-control-works)).

**For this engine [own].**
- Pure retard hold at WOT, no load: torque must drop ~85-90%; even the advance floor (23° ATDC) will not do that,
  and late combustion sends the heat to the exhaust valves, manifold and catalyst. **Not feasible / not wanted.**
- Retard-then-cut: 5-10° retard ramped in over the last ~200 rpm before the limit, then cut. Smaller rpm
  overshoot, fewer cut events needed, softer feel; knock-safe direction. Mechanism exists (nitrous retard patch
  point, task rate). The ramp needs code (rpm-dependent N while FD50.0 is set). **Feasible, low value on an NA
  car**; moderate EGT increase, keep it mild.

## 3. Combined fuel + spark cut; pops, catalyst, wall film

**How it works [web].** MaxxECU offers "Fuel + ignition 100 rpm later" and "Ignition + fuel 100 rpm later", both
with a catalyst warning for the ignition variant ([MaxxECU](https://maxxecu.com/webhelp/settings-limits-rev_limit.html)).
HP Tuners: spark cut "could potentially damage catalytic converters and/or exhaust valves", fuel cut is slower
due to transport delay ([HPT cut mode](https://docs.hptuners.com/CORE_ECU_Parameter_Guide/Engine_Protection/Hard_Limiter/Tunable_Parameters/Hard_Limiter_Cut_Mode/)).
Adaptronic: unburnt fuel can burn in the exhaust or damage the catalyst; fuel cut with wall film can give a lean
fire; "both" is not recommended ([Adaptronic](https://s3.amazonaws.com/adaptronicupdaterfiles/Image/Support/EN/EN_MOD_014_ENGINEPROTECTION.html)).
HPA: unburnt charge igniting in the exhaust manifold makes a pressure spike that can hurt exhaust valves
([HPA Q&A](https://hpacademy.com/q-and-a/what-is-a-soft-and-hard-rev-limiter-how-do-they-work)). Hondata and
most OEMs default to fuel-only limiting ([Hondata](https://www.hondata.com/help/smanager/revlimits.htm)).

**Timing problem on this port-injected engine [own, med].** The spark decision is taken ~270° BTDC (intake
stroke); the injection for that cycle has normally already happened (closed-valve injection) or is under way,
so **the fuel cannot be withdrawn on the same cycle once the spark decision is taken**. A matched fuel+spark cut
has to be decided **≥ one engine cycle ahead** (choose the cut for cylinder k at an earlier event, set its
injector skip flag before its injection start tooth, then skip its spark). Even then the wall film on the port
still feeds that cylinder a part of its fuel, so a "dry" cycle is not dry; the first fuel event after the cut
is lean because the film has to rebuild (the ECU's film model, FD46 bits, handles transients, not single-cycle
skips; unverified, low).

**Catalyst load [own, low-med].** Per cut event at WOT ≈ 0.42 g air + ≈ 0.03 g fuel (≈1.3 kJ chemical energy).
At 3500 rpm (117 events/s) with ~85% cut, the unburnt fuel reaching the converter is on the order of 100+ kW if it
all oxidised there: far beyond what a catalyst survives for more than seconds. The car's downstream O2 sensor
monitors the converter, so damage would later show as a catalyst-efficiency fault. This is the main argument
against a spark-cut hold on this car.

**Wasted-spark nuance [own, low].** A cut cylinder still receives the wasted spark 360° later near its exhaust
TDC, while residual unburnt mixture is in the cylinder and the intake valve opens (overlap). That can light the
residual charge and the charge in the manifold → pops, and a small intake-backfire risk. Coil-on-plug systems do
not have this path.

| Variant | Exhaust content when cut | Pops | Catalyst | Feasible here |
|---|---|---|---|---|
| Fuel cut (current) | air (plus some film fuel) | few | cools, safe | yes, running |
| Spark cut only | full mixture | strong | **hot, risk of melt/crack on holds** | yes (patch ready) |
| Fuel + spark same cycle | air + film fuel | few | ≈ fuel cut | needs ≥1-cycle-ahead scheduler touching injector masks; med-high effort; brings little over fuel cut |
| Fuel first, spark 100-250 rpm higher (MaxxECU style) | mostly air; spark only on overshoot | rare | mostly safe | **yes, = current design with fuel backstop inverted**: fuel cut at limit, spark cut as fast backstop |

## 4. Anti-lag / "flames" / pop-and-bang

**How it works [web].** Retard to after TDC so energy goes to the turbine; rally systems add air into the exhaust
([Haltech](https://support.haltech.com/portal/en/kb/articles/how-launch-control-works)). "Pops and bangs" maps
leave fuel on during overrun and retard the spark.

**For this car [own, high]: no turbo ⇒ no boost to build, no launch benefit at all.** On the NA K7M the only
effect is noise, unburnt fuel in a catalyst-equipped exhaust, hot exhaust valves and manifold. Technically
possible (disable overrun fuel cut + retard), **not recommended**; in the EU it also amounts to emission tampering.

## 5. Launch features beyond the limiter

| Feature | How it works [web] | Needs | This ECU [own] |
|---|---|---|---|
| Flat shift / no-lift shift | Clutch pressed above a switch rpm ⇒ limit rpm near the shift point with cut/retard ([Speeduino](https://gitea.interbiznw.com/speeduino/wiki.js/src/commit/2c4a48caefda56dc0f8cd7bc886db1155af6af28/configuration/Launch_Flatshift.md); Cobb Ford: 80% pedal requirement, [Cobb](https://cobbtuning.atlassian.net/wiki/display/PRS/Ford+Focus+ST+Map+Notes)) | clutch switch (or shift detection) | No clutch switch; P2.5 + new wire would provide one. Without it, detect "clutch in" from rpm/VSS ratio leaving the gear band (needs code, 100 ms VSS = slow). NA: no boost to keep, gain only ~0.1-0.2 s; extra load on synchros/clutch. **Possible, low value.** |
| Rolling launch | Latched rpm or limit while moving, released by a button ([Link spec](https://linkecu.com/documentation/G4X%20PlugIn%20ECU%20Specifications.pdf?swcfpc=1); [Link forum](https://forums.linkecu.com/topic/16309-lc-rolling-launch-together-still-not-available/)) | button, speed | Current trigger is "stopped". A P2.5 switch could arm a limit at speed. Low value on NA. |
| Speed/time rpm ramp after release | Launch rpm vs ground speed (2D) or vs a timer axis ([HPA Link course](https://hpacademy.com/courses/link-g4-plus-software-tutorial/advanced-fuctions-launch-control); [Link forum](https://forums.linkecu.com/topic/17682-standing-lc-and-rolling-anti-lag/)) | speed or timer | VSS exists (E282 / speed, 100 ms). A limit = launch + k·speed for the first seconds is a crude anti-wheelspin aid. **Feasible** (task-level code, fuel cut is enough). Caveat: release currently needs ~1.7 m of travel (README §6). |
| Traction control (slip) | Driven vs undriven wheel speeds ⇒ slip target ⇒ cut/retard ([Haltech](https://support.haltech.com/portal/en/kb/articles/how-launch-control-works); Hondata: speed limiting "only useful with a rear wheel speed sensor") | undriven-wheel speeds, fast loop (10-20 ms) | Engine ECU has **no wheel-speed input**. ABS speeds (`21 C0`, 0.01 km/h) are only available by diagnostic request to the ABS unit (projects/abs_probe), the engine ECU is a K-line slave and cannot read them; an external box polling ABS (~50-100 ms per KWP request) and driving P2.5 would be too slow for real TC. **Not feasible in the ECU.** Driven-wheel-only fallback: flag spin when dVSS/dt exceeds a plausible ~0.8 g; 100 ms VSS makes it late. Low value. |
| OEM launch control | Second limit holding rpm; drive-by-wire cars use the throttle, mechanical-throttle cars fuel or spark cut ([Wikipedia](https://en.wikipedia.org/wiki/Launch_control_(automotive))) | — | The car has a cable throttle: fuel or spark cut only. |

## 6. Verdict summary

| Strategy | Needs per-cyl spark | Needs seq. injection | Needs wheel speeds | Feasible here | Recommend |
|---|---|---|---|---|---|
| Hard spark cut (current patch) | no | no | no | yes | short holds only |
| Progressive spark cut, rotating/random pattern | yes (have) | no | no | yes: table rows from cal 0x23E5 or LFSR, inside the 88-byte block | **best spark-cut upgrade**, if spark cut is kept |
| Factory counter mode | — | — | — | yes (cal) | no: ≤50% or 100%, cylinder lock |
| Retard-then-cut | no | no | no | yes (task-rate retard + cut) | optional, mild retard |
| Pure retard limiter | no | no | no | no (floor 23° ATDC insufficient) | no |
| Fuel + spark same cycle | yes | yes (have) | no | yes, ≥1-cycle-ahead scheduling | not worth the effort vs fuel cut |
| Fuel at limit, spark backstop above | yes | no | no | yes (swap the current margins) | **good compromise for the catalyst** |
| Anti-lag / pops | — | — | — | yes | no (NA: no boost) |
| Flat shift | — | — | — | needs clutch switch (P2.5) | low value |
| Speed-ramped launch limit | — | — | VSS only | yes | worth considering |
| Slip-based TC | — | — | yes | no input | no |

Overall [own]: for a naturally aspirated, catalyst-equipped car whose fuel-cut launch already "felt ok", the
strongest options are (1) keep fuel cut as the hold and use spark cut only as a fast backstop above it, and
(2) if a spark-cut hold is wanted, make it progressive with a rotating pattern using the unused 256-byte factory
table, limited to holds of a few seconds. Each option needs the emulator checks from the README (`test_spark_cut.py`, dry run,
emulated session) before any flash (owner decision).

## Open points that need the car or the emulator
- Injection phase F760 vs the anchor tooth: confirms whether any fuel for the cut cycle is still pending at the
  decision (logger: F760; affects §3).
- ~~Coil diagnosis reaction to skipped events~~: resolved, a skipped cycle has no dwell and is never evaluated
  (README §5, `../../re/e2/subsys/crank_isr.md`).
- Real cut fraction during a WOT hold (log FD62.13/14 counts per second during a launch run).
