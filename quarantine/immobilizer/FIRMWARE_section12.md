# FIRMWARE.md §12 — immobilizer summary (moved here from re/FIRMWARE.md)


Full decode: [subsys/immo_full.md](subsys/immo_full.md) (names in `names/immo_full.json`). Summary, purpose and I/O
only; no key value, no handshake algorithm and no bypass is given here or there.

**Line and frame.** A fixed code arrives from the Renault/Dacia UCH body computer on one wire, ECU port **P2.10**,
timed-sampled by **CC27** (`immo_line_sample_isr` 0x116D18, interval CC27 += 0x401 ≈ 4.1 ms) into the shift register
0xF89C — software sampling, not a UART. Task 10 (0x138732) runs `immo_frame_decode` 0x121BA4: it waits for a sync
pattern of nine 1-bits, then assembles the payload into `immo_rx_code` 0xE5D4; `immo_get_bit` 0x122570 turns three
line samples into one bit by majority vote (noise-robust). (high)

**Compare / learn.** `immo_state_machine` 0x1219C0 (task 0x1389E6) and `immo_key_on_manager` 0x122066 run the
per-key-on handshake and compare; `immo_learn_compare` 0x122292 learns a code only when two consecutive receptions
are identical and the code is not a reject sentinel (cal 0x3000 = 0x7000, 0x3002 = 0x7FFF, 0x7FF0, 0). Virgin
(`0xFD58` bit 0x2000) or error (bit 0x4000) state triggers relearn — the dealer "virginize → marry" path. The stored
code and its one's-complement live in the shared NVM block 0xE780 (bytes 0xE795-0xE79D, see §11); the value itself is
not transcribed. (high)

**Authorisation (three redundant forms + anti-tamper).** The decision is held three ways so a single flipped RAM bit
cannot force it: `engine_authorize_flags` 0xFDFC bit0, `immo_flags` 0xFD0E bit 0x10 (= copy in `immo_status_word`
0xFD6E bit 0x400), and a coded mirror pair 0xE7A0/0xE7A1 ({1,2} locked, {2,3} authorised). `immo_set_authorized`
0x12247C / `immo_set_locked` 0x122492 set them together; `immo_authorize_integrity_check` 0x121DDC (run from
power-down save 0x137CE8 and 0x138210) faults if the coded mirror and the plain flag disagree. Master option:
cal 0x341 bit5 — **0 = immobilizer active**, as in this image. (high)

**What is inhibited (positive-enable design).** The live engine gate is `immo_flags` bit 0x10, read through
`FUN_121B9C` by the crank/run state machine `FUN_1296FC` (task 9). While not authorised, that state machine never
sets `immo_status_word` bit 0x8000 — the fuel-pump-enable latch (`pump_relay_logic` 0x128EE8 energises the pump only
with FD6C.0x80 **and** that bit) — and the crank state 0xE35C never advances to the run value 0x20. So nothing is
actively "cut"; the pump-enable and the crank-to-run transition are only reached on authorisation, which is harder to
defeat than a single injector-kill branch. The anti-tamper flag `0xFDFC`/`immo_status_word` bit 0x400 and the getter
`immo_is_authorized` 0x124306 feed **diagnostics only**. (high)

**Lamp.** `FUN_128658` (task 9) blinks telltale-request bit 0xFD70.0x100 while unauthorised and RPM is in a window;
the chain 0xFD70.0x100 → FD62.2 → FDB0.2 reaches an output-staging word (physical pin not isolated). A separate fault
telltale FD70.0x10 is raised on EEPROM-error relearn. (med)

**Donor-ECU repair** (owner's own unit, factual): a replacement ECU runs this car only if its stored code matches
what this car's UCH sends (copying the code alone does not bypass the per-start handshake), or if it is virgin and
relearns on a stable double-read, or if cal 0x341 bit5 is set to disable the immobilizer (which also changes the
calibration checksum). The key-counter records and the coded mirrors are not independent obstacles. (immo_full.md §9)

---

