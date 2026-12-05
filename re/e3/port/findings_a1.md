# Findings a1: E3 boot block (file 0x0000-0x3FFF)

Scope: fn_docs b00/b01/b02 (E3 functions 0x000000-0x00363F), ledger region 'boot', names `re/e3/names/e3_a1.json`.

## Method
- Byte comparison of the E2 and E3 images over 0x0000-0x3FFF: 973 differing bytes in 11 clusters. Boot **code** differs only in 3 places (below); everything else is data at 0x3D76-0x3FFE.
- So the E2 boot documentation is correct for E3 at every boot-internal address. The ported drafts were discarded and the docs rebuilt from the E2 docs; the `port_doc.py` translations in the boot drafts were wrong in many places (e.g. 0x19F4→0x1933, 0x1E24→0x1D6A, 0x115C→0x0F59, 0x1258→0x1055), because boot addresses do not move.
- All application-side addresses (callback targets, callers, trap sites, redirect targets) were read from the E3 image or the E3 export.
- The fn_status 'changed' label for ~100 boot functions is an operand-translation artefact: their bytes are identical.

## Functional differences E3 vs E2

| What | Where (E3) | Effect | Conf |
| --- | --- | --- | --- |
| Reset self-test rewritten: hardware variant from RP0H (0xF108) bits 1-2 (CSSEL strap). Variant B: PSW.USR0 = 1, XPERCON = 0x0C03, BUSCON0-4 = 0x45AF/0x85AF/0x052F/0x85BF/0x85BF, extra RAM test 0xC000-0xD7FE and byte-lane test 0xEE00-0xEEFF (status bit 10). | `boot_reset_entry` 0x1A06-0x1BDF, subroutines 0x1BE0 (RAM), 0x1C66 (byte lanes) | Boot supports two boards. Variant A bus set-up = E2 except BUSCON4 0x84BF (E2 0x44BF) and ADDRSEL2/3/4 0x8000 (E2 0x00C1). | high (code), med (strap meaning) |
| RAM-test limits now constants; application header words 0x110410/0x110414 no longer read; r15 bit-15 logic removed; 0xFCAA no longer written; no DPP reload before `boot_decide` | 0x1B46-0x1BDF | 0xFCAA keeps the value the RAM test left (0). The application reads only 0xFCA8 (0x12877C, 0x128784, 0x13EC62). | high |
| 0x1D24-0x1D75 = 41 NOPs (padding) | 0x1D24 (`FUN_001d24` in export) | none | high |
| writeMemoryByAddress (SID 0x3D) window end 0xE5CE (E2 0xE1FF) | `kwp_write_ram` 0x12C6 | RAM routines up to 0x5CF bytes can be downloaded (0xE000-0xE5CE) | high |
| K-line state 15: session time-out (fc63 = 0x14, fc62 = 0x3F) reloaded before the address test when FD06.7 is set | `kline_init_sm` 0x23BE-0x23F9 | OBD (address 0x33) multi-frame responses also restart the 5.12 s time-out | high |
| Calibration CRC descriptor moved to cal 0x77F0 (file 0xF7F0), pointer 0x11045E; range 0x10805E-0x10F7DF, CRC 0x7E7B; cal 0x7FE0 erased | data | the CRC no longer covers cal 0x77E0-0x7FFF | high (recomputed) |
| Program CRC 0xBDFB, second range ends 0x12FFFB; init words (program and cal) "43" = 0x3334 | 0x110010, 0x110070, cal 0x005A | stamps to update when patching | high (recomputed) |
| Boot CRC stamp 0x3229 (E2 0x2716), same range 0x0000-0x36BD | 0x3EF4 | follows the 973-byte change | high (recomputed) |
| Programming records: record 0 number/date fields and the seed constant bytes 0x3DA2/0x3DA3 differ; record 1 is now "FLINSECOS_" | 0x3D76-0x3DD3 | different factory/tool history; seed constant differs (value not reproduced) | high |
| ID strings: 0x3F50 "S120151001AD", 0x3F74 "S120161004A5", 0x3F80 "S110140023A0", 0x3F8C "877141290", 0x3F98 "07110018061734", 0x3FDA "S120150040A0", 0x3FE8 "111RE000"×3; application ID 0x110040 "10086355AA", calibration ID 0x10804E "10126208AA" | data | LID 0x9A/0x9B/0x9C responses | high |

## Application-side changes seen from the boot block (for the application agents)

| What | Where (E3) | Conf |
| --- | --- | --- |
| Callback tables 0x110416/0x110472 all retargeted (full E2/E3 list in the b00 header). Unused entries now point to `rets` 0x12FFF6 | 0x110416-0x1104B7 | high |
| XP1 vector (trap 0x41) now goes to a new handler 0x11D262 (uses XBUS addresses 0xC01A/0xC01C and 0xEE00.., i.e. variant-B hardware); the E2 XP1 handler (E3 0x114CD4) is now on XP3 (trap 0x43, unused in E2) | redirect 0x110314 / 0x11031C | high (pointers), low (role of 0x11D262) |
| New routine 0x118756 repeats the RP0H test; in variant B it sets FD56.2, ADDRSEL2 = 0x1083 (CS2 over 0x108000-0x10FFFF) and checks that 0x10FFF0/0x10FFFE are writable: calibration RAM. Memory-check report 0x12A1C8 then skips the calibration CRC fault (0x12A224 `jb 0xfd56.2`). Interpretation: development / calibration-RAM board support | 0x118756, 0x12A224 | high (code), med-low (interpretation) |
| New flash users of boot services 0x20A/0x20E: 0x11CDCC → 0x11CF88/0x11D0D4 (arming 65/AC erase, 53/AC program); E2 `flash_program_copy` 0x13DDE4 has no E3 counterpart | 0x11CDCC.. | high (calls), role not analysed |
| LID 0x80 ident fill 0x122090 uses pointer list near 0x56C2 (0x1116C2 → cal 0x22A2..0x22B9). The E3 export name `kwp_read_id_block_53e0` is stale; the E2 doc's "0x1153E0" was a wrong DPP page (correct E2: 0x1113E0) | 0x122090 | med |
| Application starts the boot-block CRC check at 0x129C8E (fc78 = 0x1000) | 0x129C66 | high |
| Function names of the E3 export at 0x108/0x110 (`isr_vec41_xp1`, `isr_vec43_xp3_unused`) are off by one vector; corrected in e3_a1.json | 0x108, 0x110 | high |

## Corrections to E2 statements found while porting
- `boot_session_reset` notes: the 0xFCA6 delay (1250) runs on the boot loop 8 ms branch → about 10 s, not 1.25 s (b02 already said 10 s).
- b02 said "nothing sets fc78 = 0x1000, boot-block check is dead code": false in both images, the application sets it (E2 0x12A060, E3 0x129C8E).
- LID 0x80 pointer list address (above).

## Unresolved
- Exact meaning of XPERCON 0x0C03 and of the variant-B bus timing (bit layout depends on the derivative); which devices sit on CS2-CS4.
- Whether any production E3 unit is variant B (needs RP0H on the car or board inspection: P0H.1-2 strap).
- Role of the ID string 0x3F74 and the tag 0x3FE8 "111RE000" (no boot reader).
- The ledger was not re-run (`ledger.py --ver e3` rewrites shared files); the 20 boot runs in unexplained.tsv (432 bytes) are covered exactly by `re/e3/ledger/explained_e3_a1.tsv`.
- Functions 0x3646-0x36BD (tx states 6/7, trap 0x61, hardware-trap stubs) and `FUN_003f22` (string "FOIX" misread as code) are above the 0x363F function limit (b03 / other scope); their ledger bytes are explained here.
