# Immobilizer completeness pass — DONE

Outputs: `quarantine/immobilizer/subsys/immo_full.md`, `quarantine/immobilizer/names/immo_full.json`, `quarantine/immobilizer/ledger/explained_immo.tsv`.
`immo_full.md` supersedes §3 of `nvm_immo.md`.

Key results (all evidence in immo_full.md):
- Stored code = **0x298D**, complement **0xD672** (= ~code), in RAM e79a/e79c, file +0x1a8 of
  every written EEPROM snapshot; identical and ~-consistent across all 9 written sub-pages.
- Full chain: UCH -> P2.10 / CC27 ISR (0x116d18) -> frame decode (0x121ba4, 9-bit sync, 3-sample
  majority vote 0x122570) -> compare vs e79a in immo_state_machine (0x1219c0) -> authorize.
- Authorize held 3× redundant (fdfc.0, immo_flags.0x10, coded mirrors e7a0/e7a1) + anti-tamper
  (0x121ddc).
- **Engine inhibit (clean):** live gate is immo_flags.0x10 -> FUN_121b9c -> engine_run_gate
  (FUN_1296fc). Not-authorized => crank state e35c never reaches run(0x20) AND the fuel-pump
  enable latch immo_status_word.0x8000 is never set => pump_relay_logic (0x128ee8) never runs the
  pump. Positive-enable design; no single "immo-cut" instruction. KWP getter immo_is_authorized
  (0x124306) is diagnostics-only.
- Warning lamp: fd70.0x100 blinked by immo_lamp_driver (0x128658) when not authorized + rpm in
  window; chain fd70.0x100 -> fd62.2 -> fdb0.2 (physical pin not isolated).

**Correction for the NVM ledger (explained_g_nvm.tsv):** the 32B RAM block 0xE780 is a SHARED
NVM block, NOT an immobilizer-only block. Immo owns only e795-e79d (file 0x41a3-0x41ad per
snapshot). e786-e791 = idle-stepper learned positions (CC19), e780/e781 = block checksum,
e79e/e79f = a 0x13c7xx subsystem value. The nvm ledger lines calling 0x418e-0x41ad
"shared NVM block" (formerly named nvm_immo_block) cover the whole 32-byte block; the immo-owned subset is in explained_immo.tsv.
