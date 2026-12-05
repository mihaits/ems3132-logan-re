# Byte-coverage gap `g_prog11b` — program flash 0x11800–0x11FFF

Static, read-only analysis. File offsets unless prefixed `0x1xxxxx` (mapped program/cal run-time) or
named as RAM/SFR (`0xExxx/0xFxxx`). Confidence tagged per claim. This closes every unexplained run in
file range **0x11800–0x11FFF** (program flash, run-time 0x111800–0x111FFF).

The whole region is **data tables, not code**. It is almost entirely the **application-mode KWP2000
diagnostic subsystem** (service dispatch, readData / writeData / routine / IO-control descriptor tables,
memory-range permission tables), plus the **fault/DTC reaction table**, several **sensor linearization
descriptors**, and the **NVM block descriptor tables** shared with `g_nvm`.

Boundary note: immobilizer / security-access handlers are documented at purpose/table level only; no key
algorithm is derived here.

Addressing: these tables are reached with full 24-bit pointers (`0x111840 …`) or via 16-bit pointers with
**DPP1 = 0x44** (program segment): a 16-bit value `0x4000–0x7FFF` maps to file `0x10000 + (v − 0x4000)`,
i.e. `0x5e4a → 0x111e4a`. The decompiler renders these as `(v & 0x3fff) + 0x108000` (a cal-DPP guess);
for the pointers in this region the true base is program `0x110000`, confirmed by the byte contents.

---

## 1. KWP2000 application service dispatch table  *(high)*

**`@0x1117f8`** (starts in the preceding region; body **0x11800–0x1183f** is in scope).
Scanned by `kwp_find_service` **0x122a44** (`stride 6`, `12` entries, compares byte[0] to `kwp_resp_sid`).

| Off | Len | Field | Meaning |
|---|---|---|---|
| +0 | 1 | `sid` | KWP2000 service id |
| +1 | 1 | `flags` | permission byte, checked by `kwp_perm_check` 0x1241c0 and 0x122a74 (bit6=needs immo auth, bit5=needs auth + FD6C.7) |
| +2 | 4 | `handler` | far pointer (LE) to the service handler |

12 entries:

| # | SID | service | handler |
|---|---|---|---|
| 0 | 0x10 | startDiagnosticSession | 0x122c1e |
| 1 | 0x11 | ecuReset / comms control | 0x123634 |
| 2 | 0x14 | clearDiagnosticInformation | 0x1235a8 |
| 3 | 0x21 | readDataByLocalIdentifier | 0x122c96 |
| 4 | 0x2c | dynamicallyDefineLocalIdentifier | 0x122fa8 |
| 5 | 0x30 | inputOutputControlByLocalIdentifier | 0x1238d0 |
| 6 | 0x31 | startRoutineByLocalIdentifier | 0x123706 |
| 7 | 0x32 | stopRoutineByLocalIdentifier | 0x123816 |
| 8 | 0x3b | writeDataByLocalIdentifier | 0x123406 |
| 9 | 0x3d | writeMemoryByAddress | 0x123324 |
| 10 | 0x3e | testerPresent | 0x1229dc |
| 11 | 0x82 | (stop/keep-alive) | 0x1229b8 |

## 2. readDataByLocalIdentifier descriptor table  *(high)*

**`@0x111840`** (0x11842–0x118ff in scope), `32 × 6B`. Read by `kwp_rdbli_find` **0x122abc**, response built
by **0x122c96** calling `0x122bd4(2, dataptr16, len)`.

| Off | Len | Field | Meaning |
|---|---|---|---|
| +0 | 1 | `localId` | record identifier |
| +1 | 1 | `flags` | permission (→ 0x1241c0) |
| +2 | 1 | `len` | number of 16-bit items returned |
| +3 | 1 | 0 | pad |
| +4 | 2 | `dataptr16` | LE pointer to a list of `len` 16-bit RAM addresses |

Consecutive `dataptr16` values differ by exactly `2·len`, confirming each record owns a `len`-entry list of
RAM variable addresses. A parallel **per-record cal permission byte** is read from `cal 0x1841 + 6·i`
(`(6i+0x5841)&0x3fff + 0x108000`) inside 0x122abc. `localId`s: `0x80,0x81,0x82,0x90–0x97,0xa0–0xaf,0xbd,
0xc6,0xc7,0xe0,0xe1`. Valid ranges are gated by the range table in §4.

## 3. Per-service sub-tables  *(high layout, med SID semantics)*

Each handler owns its own id→handler sub-table:

| Table | Stride | Entries | Range in scope | Owner handler | Record |
|---|---|---|---|---|---|
| `@0x111900` | 8 | 2 | 0x11902–0x11907 | 0x123406 (SID 0x3b write) | {id, flags, mask, 0, ptr32} |
| `@0x111910` | 8 | 4 | 0x11912–0x1192f | 0x123634 (SID 0x11) | {id, flags, len, 0, ptr32} |
| `@0x111930` | 10 | 6 | 0x11932–0x1196b | 0x123706 (SID 0x31 startRoutine) | {id, b1, flags, mask, 0,0, ptr32} |
| `@0x11196c` | 8 | 1 | 0x1196e–0x11973 | 0x123816 (SID 0x32 stopRoutine) | {id, flags, len, 0, ptr32} |
| `@0x111974` | 4 | 42 | 0x11977–0x11a1b | 0x1238d0 (SID 0x30 IO control) | {localId, 0, descptr16} |

The `@0x111974` IO-control map's `descptr16` (0x5e..–0x5f.. ⇒ program 0x111ec6–0x111f41) selects the
actuator descriptor list in §6. Sub-handler routines reached from here: 0x1327e6/0x132834/0x1328a6/0x1328c4.

## 4. Diagnostic permission / memory-range tables  *(high)*

Run **0x11a1f–0x11ac1** holds four tables plus scaling curves:

- **Valid-localId range table `@0x111a1c`** — `6 × {min,max}` u8 pairs: `{80,80}{82,82}{90,9f}{a0,cf}
  {e0,e1}{81,81}`. Used by 0x122abc to accept a localId before searching §2.
- **Permitted RAM regions `@0x111a28`** — `9 × {base u32, len u32}`: `{E000,5D0}{E62E,150}{E780,14}
  {E7AC,14}{E7C0,40}{EF00,100}{F686,4F4}{FD10,E8}{FDFA,04}`.
- **Permitted flash regions `@0x111a70`** — `4 × {base u32, len u32}`: `{10805E,2DA2}{110000,0E}
  {1104F0,2FB10}{…}`.
  Both region tables validate read/writeMemoryByAddress in `kwp_mem_range_check` **0x124272** (arg selects
  RAM path, 9 entries @0x5a28, or flash path, 4 entries @0x5a70).
- **Positive-response / session dispatch `@0x111a90`** — `8 × 6B {sid u8, subfn u8, handler_ptr32}`
  (handlers 0x12451c, 0x1247de, 0x124900, 0x124946, 0x124972, 0x124a82, 0x1229dc, 0x1229b8); scanned by
  `kwp_resp_dispatch` **0x124342** (`0x5a90`, 8 entries, match `kwp_resp_sid`).
- **Bit-mask table `@0x111abc`** (`80 40 20 10 08 04 02`) and small **equidistant scaling curves**
  `@0x111ac3`, `@0x111ad0…0x111af6` (`{count,0,values…}`), used via `lib_interp1d_u8_equidistant`
  (callers in 124000.c, e.g. 0x5ac2/0x5ac3). Runs 0x11ac4–0x11ac6, 0x11aca, 0x11af9–0x11afd are tails of
  these curves.

## 5. Fault / DTC monitor reaction table  *(high)*

**`@0x111b42`**, run **0x11b42–0x11e3f**. `22 × 34B (0x22)` records. Walked by:
- `out_fault_apply` **0x12875c** (caller 0x12c90c): loops 22 records (`i·0x22`), OR/AND-masks an output
  word per record.
- `fault_react` **0x1287a8** (caller task 0x138738): per record evaluates condition-flag words, sets/clears
  status bits, and logs the record's DTC via `0x12a1a4(0, dtc_code, 0)` when the fault latches (`== 0x24`).

Record (field offsets relative to the record base, read as `base+0x02 … base+0x22`):

| Off | Len | Field | Meaning |
|---|---|---|---|
| +0 | 2 | sel/enable | leading word (e.g. 0x0300) |
| +2 | 2 | `out_mask` | output/channel bit (0x0100, 0x0400, 0x1000 …) |
| +4..+0x14 | 2 each | flag pointers | condition/status word pointers (RAM 0xf8xx, 0xfdxx) read & masked |
| +0x16 | 2 | `dtc_code` | DTC id logged via 0x12a1a4 |
| +0x18.. | 2 each | flag/mask ptrs, index | set/clear targets and the DTC bit index |

The last bytes of the run (≈0x11e2e–0x11e3f) already contain the first sensor descriptor of §6.

## 6. Sensor linearization descriptors  *(high)*

`adc_convert_desc` **0x12b13a** (already named: "generic sensor conversion via 16-byte descriptor —
offset/gain/curve/limits, status 1/2") is called with these descriptor pointers (16-bit, DPP1 ⇒ program):

| Caller arg | Descriptor @ | Run |
|---|---|---|
| 0x5e4a | 0x111e4a | 0x11e48–0x11e7d |
| 0x5e5c | 0x111e5c | 0x11e48–0x11e7d |
| 0x5e6e | 0x111e6e | 0x11e48–0x11e7d |
| 0x5e88 | 0x111e88 | 0x11e82–0x11ec3 |
| 0x5e9e | 0x111e9e | 0x11e82–0x11ec3 |
| 0x5eb4 | 0x111eb4 | 0x11e82–0x11ec3 |
| 0x5fe2 | 0x111fe2 | 0x11fe2–0x11ff3 |

Each entry = a 2-byte enable/channel word followed by the 16-byte descriptor (the pointer skips the enable
word, so it lands at record+2). The descriptor holds offset/gain, a curve pointer, limits and two status
byte pointers (RAM 0x5exx). Results are written to the shared scratch `0xe364`. The descriptor @0x111fe2
uses the **monotonic 32-point axis `@0x111fa0`** (`0x17d1 … 0xffff`, already counted as a referenced curve);
run 0x11f9c–0x11f9f is that descriptor's scale constant (0x0b83).

## 7. inputOutputControl descriptor pool  *(med)*

**`@0x111ec6`**, run **0x11ec6–0x11f41**. Flat `4B` records `{a u8, b u8, u16}`. Records whose `u16` is
`0x17xx` carry a control-register pointer (into cal via DPP0); records with `u16 = 0` carry a bit value in
`a` (0x10/0x08/0x02/0x01) and a channel index in `b`. The §3 `@0x111974` map points one actuator's sub-list
here per localId. Consumed by `kwp_io_control` 0x1238d0 and its 0x1327e6/0x132834/0x1328a6/0x1328c4 helpers.

## 8. NVM block descriptor tables  *(high — shared with g_nvm)*

**`@0x111f4e`** (Group A) and **`@0x111f72`** (Group B); run **0x11f4e–0x11f95**. Entry = `6B
{ram_addr16, reserved16=0, len16}`, zero-terminated.

- **Group A** (full snapshot, arg `0x5f4e`): `{E61E,0x160}{FDD0,0x2A}{E780,0x20}{FDFA,0x02}{E7C0,0x40}{0}`.
- **Group B** (fast power-down subset, arg `0x5f72`): `{E61E,0x160}{FDD0,0x2A}{0}`.

Both consumed by `nvm_restore_all` 0x1192b0 and `nvm_save_all` 0x1197e0 (see `g_nvm`). A `4`-pointer array
**`@0x111f3e`** `{0x13835a, 0x13835a, 0x138464, 0x13856e}` (run 0x11f46–0x11f49 is its 3rd entry) holds the
NVM group save/restore routines invoked by the power-up / power-down paths. After Group B the table is
padded with a default/mask word array (`0x0080` ×8) and a few init constants (`0x00e7,0x22,0x23,0x24`).

---

## Users (function address index)

`kwp_find_service` 0x122a44 · `kwp_rdbli_find` 0x122abc · 0x122c96 · 0x122bd4 · `kwp_perm_check` 0x1241c0 ·
0x122a74 · `kwp_mem_range_check` 0x124272 · `kwp_resp_dispatch` 0x124342 · `kwp_write_data` 0x123406 ·
0x123634 · `kwp_start_routine` 0x123706 · `kwp_stop_routine` 0x123816 · `kwp_io_control` 0x1238d0 ·
`out_fault_apply` 0x12875c · `fault_react` 0x1287a8 · `adc_convert_desc` 0x12b13a · `nvm_restore_all`
0x1192b0 · `nvm_save_all` 0x1197e0.

## Open questions

- Exact per-byte meaning of the fault-record tail fields (§5 +0x18…) is only partially decoded (med).
- `@0x111ec6` records' `a/b` key semantics vs. the physical actuator are inferred (med).
- The `0x0080`×8 default array after Group B (§8) has no located reader (low); likely a defaults/mask table.
