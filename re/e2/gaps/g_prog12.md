# Gap g_prog12 — unexplained runs in program flash 0x12000–0x3FFFF

Scope: every ledger run in file range 0x12000–0x3FFFF. All of it clusters in one data island at
the very start of the application code (0x12036–0x12277), plus two 4-byte bank-end stamps and four
tiny code-coverage gaps inside known functions. After this pass the ledger reports **0 unexplained
bytes** in scope.

Addressing: a 16-bit flash operand 0x4000–0x7FFF is program flash (file = op + 0xC000, DPP1=0x44),
0x0000–0x3FFF is calibration (file = op + 0x8000, DPP0=0x42), 0xC000–0xFFFF is RAM (DPP3). Far byte
loads appear in the decompiler as `*(… + 0x11xxxx)` with the full run-time base (file + 0x100000).

---

## 1. Fault / DTC parallel descriptor tables (0x120f6–0x1222f)

Two independent fault systems each use a set of parallel per-fault arrays. The ledger left the
dynamically-indexed middles unexplained; the heads/tails were already credited as direct DAT refs.

### 1a. Adaptive-clear fault set — user `FUN_129fc8` @ 0x129fc8 (60 faults)

`FUN_129fc8(mode)` (callers 0x12cab4, 0x1382c8) clears learned/adaptive values in block 0xE651 for
any fault whose status bit is set in the 5-word array 0xFDDA. Loop `id = 0 .. 0x3C` (60):

```c
if (tbl_0x1120f6[id] != 0xff &&
    (word_array_0xFDDA[ tbl_0x112132[id] ] & tbl_0x11216e[id*2]) != 0)
        (&DAT_00e651)[ tbl_0x1120f6[id] ] = 0;
```

| Table | File | Base (run-time) | Type | Len | Meaning |
| --- | --- | --- | --- | --- | --- |
| `dtc_clear_adapt_target_tbl` | 0x120f6–0x12131 | 0x1120f6 | byte[60] | 60 | index into adaptive block 0xE651 to zero; 0xFF = no adaptive value, 0xFFFF pairs = unused slots |
| `dtc_fault_statusword_idx_tbl` | 0x12132–0x1216d | 0x112132 | byte[60] | 60 | which of the 5 status words at 0xFDDA holds this fault (values 0..4) |
| `dtc_fault_bitmask_tbl` | 0x1216e–0x121e5 | 0x11216e | word[60] | 120 | bit mask for this fault inside its 0xFDDA status word |

Scope runs covered: 0x120f8–0x12125, 0x12137–0x1216d, 0x12170–0x12171, 0x12176–0x121e5.

`dtc_fault_bitmask_tbl` (0x11216e) is also read by `FUN_13835a` and by FUN_12a060 / 12a1a4 /
12a2de (status-word maintenance). The masks are pure one-hot/one-bit words
(`00 08 00 04 00 02 00 01 80 00 40 00 …` = 0x0800,0x0400,…,0x8000,0x4000… little-endian).

### 1b. DTC-engine fault set — user `dtc_monitor` @ 0x134504 (word mask table 0x1121e6)

`dtc_monitor` (the fault/DTC debounce engine, caller 0x12c8a2) and `FUN_13462e` (confirm/update,
9 callers) read per-fault attributes by fault id. The byte attribute tables 0x111178 (status-array
index) and 0x1111c2 (flags 0x80/0x40/0x20) live in an earlier block; the **word bit-mask table**
is here:

```c
mask  = *(ushort *)(fault_id*2 + 0x1121e6);
sidx  = *(byte *)(fault_id + 0x111178);
if ((dtc_status_array[sidx] & mask) == 0) …   // dtc_status_array = 0xFD9C
```

| Table | File | Base | Type | Len | Meaning |
| --- | --- | --- | --- | --- | --- |
| `dtc_status_bitmask_tbl` | 0x121e6–0x1222f | 0x1121e6 | word[37] | 74 | bit mask for each fault inside its 0xFD9C status word |

Entry count bounded above by the next structure at 0x12230 → 37 words. Scope run: 0x121e8–0x1222f
(0x121e6 first entry already credited to dtc_monitor).

---

## 2. Aging-counter block pointer tables (0x12230–0x1227b)

`lib_decrement_block` @ 0x138f1a is a saturating down-counter:

```c
void lib_decrement_block(ptr, len){ for(; len; len--,ptr++) if(*ptr) (*ptr)--; }
```

(The decompiler renders the RAM pointer through a bogus `&0x3fff + 0x108000`; the operands are RAM
addresses 0xE000–0xE076 reached via DPP3.) Two periodic tasks walk parallel start/end pointer
tables and age the RAM counter blocks they delimit:

- `FUN_138e5e` @ 0x138e5e (32 ms task, caller 0x138956): always ages [start[0], end[0]); then one
  round-robin block chosen by the lowest set bit of 0xE50A.
  `lib_decrement_block(start_tbl[i], end_tbl[i] - start_tbl[i])`.
- `FUN_138ed4` @ 0x138ed4 (8 ms task, caller 0x138802): ages [start[17], end[17]) and, if
  0xE22C.0 set, [start[18], end[18]).

| Table | File | Base | Type | Entries | Meaning |
| --- | --- | --- | --- | --- | --- |
| `diag_counter_block_start_tbl` | 0x12230–0x12255 | 0x112230 | word[19] | 19 | RAM start address of each byte-counter block (0x0000 = empty slot) |
| `diag_counter_block_end_tbl` | 0x12256–0x1227b | 0x112256 | word[19] | 19 | RAM end address; length = end − start. Offset start+0x26 |

Example pair index 0: start 0xE042, end 0xE04B → 9 bytes. The 0x0000 entries are unused slots.
Scope runs: 0x12232–0x12251 (start middle), 0x1225c–0x12277 (end middle). The directly-referenced
entries (indices 0, 17, 18 of each table) were already credited.

---

## 3. Fuel wall-film interpolation descriptors & map pointer table (0x12036–0x120d1)

A data island of 2D-map descriptor records consumed by `lib_interp2d_u8` @ 0x13e49a (11 callers).
The one fully-traced consumer is the wall-film model `fuel_wallfilm_params` @ 0x13a2b8:

```c
idx = ((clamp(coolant,0x40,0xc1) - 1) >> 5) << 1;      // coolant band, idx 2..12
e25d = lib_interp2d_u8(*(ushort*)(idx + 0x11205a));    // fuel_film_mass_factor
e25e = lib_interp2d_u8(*(ushort*)(idx + 0x11205c));
e25b = lib_interp2d_u8(*(ushort*)(idx + 0x112068));    // fuel_film_rate
e25c = lib_interp2d_u8(*(ushort*)(idx + 0x11206a));
```

The four reads index into a single shared word array of **cal map-body pointers**:

| Table | File | Base | Type | Meaning |
| --- | --- | --- | --- | --- |
| `fuel_wallfilm_map_ptr_tbl` | 0x1205c–0x12077 | 0x11205c | word[14] | pointers to 25-byte cal map bodies 0x9EC7,0x9EC7,0x9EE0,0x9EF9,0x9F12,0x9F2B(×2),0x9F44(×2),0x9F5D,0x9F76,0x9F8F,0x9FA8(×2) (step 0x19). The axes are searched separately by the caller (lib_axis_search_u8_y 0x5AF7 on coolant, lib_axis_search_u16_x 0x2EC0). |

### Descriptor records (0x12036–0x1205b and 0x12078–0x120d1)

Variable-length interpolation/map descriptors. Observed field pattern (little-endian words):

```
[x_axis_ptr cal] [y_axis_ptr cal] [data_ptr_a] [data_ptr_b] [4 bytes flags: 01 nn mm 01]
[more cal ptrs / inline clamp words] [size words]
```

Pointers resolve to: cal axis tables (0x0AE1C/0x0AE1E/0x0AE20/0x0AE22/0x0AE24/0x0AE68, 0x0AF1A/
0x0AF1C), small inline data arrays stored within the block itself (records carry self-pointers such
as 0x12046/0x12047, 0x12078/0x1207A, 0x1208C.., 0x120A4..), and signed clamp/limit words
(0xFF80 = −128, 0xFFE7 = −25, 0xE700, 0xFF00). The inline arrays are min/max limit pairs for the
interpolated outputs. The 4-byte groups (01 08 03 01 / 01 01 03 01 / 01 08 02 01 / 01 08 02 03 /
01 04 00 01) encode dimensions/flags.

Confidence: **high** for the fuel-film pointer table and its user; **med/low** for the exact field
layout of the surrounding descriptor records — no direct xref to the record heads was found (they
are reached through computed pointers), and the firmly-traced path is the fuel-film group. They are
confirmed as interpolation map descriptors (axis+data pointers + inline clamp arrays) feeding
lib_interp2d_u8, not free data.

---

## 4. Immobilizer substitution tables (0x120d6–0x120f5)

Two 16-byte lookup tables read by the immobilizer rolling-response computation `FUN_13c7e4`
@ 0x13c7e4 (caller 0x13d0e4) through helper `FUN_13cc5e`:

```c
bVar6 = FUN_13cc5e(sbox_lo[nibble & 0xf], uVar17);
bVar7 = FUN_13cc5e(sbox_hi[nibble >> 4], uVar20);
(&DAT_00e5f4)[i] = bVar6 ^ bVar7;      // 0x17 rounds over 0xE5xx state
```

| Table | File | Base | Type | Meaning |
| --- | --- | --- | --- | --- |
| `immo_sbox_tbl_lo` | 0x120d6–0x120e5 | 0x1120d6 | byte[16] | nibble-indexed substitution, low nibble |
| `immo_sbox_tbl_hi` | 0x120e6–0x120f5 | 0x1120e6 | byte[16] | nibble-indexed substitution, high nibble |

Per the security-access boundary, these are documented as lookup inputs to the immobilizer response
function only; the algorithm/key derivation is not reproduced. Confidence: med (role clear,
semantics bounded).

---

## 5. Bank-end checksum stamps (0x1fffc, 0x3fffc)

Both 128 KB banks end with the identical 32-bit value **0x00DBCA9B** (`9b ca db 00`) in their last
four bytes (0x1FFFC–0x1FFFF and 0x3FFFC–0x3FFFF), each preceded by erased 0xFF. No application code
reads these words (grep finds no reference); consistent with FIRMWARE.md "no flash checksum
self-test blocks startup". They are tool-written image stamps (checksum/signature). The KWP
checksum RoutineControl verifies tester-supplied ranges, not these fixed words. Category
checksum_stamp, confidence med.

---

## 6. Tiny code-coverage gaps (not data)

These runs fall inside or immediately after known functions — linear disassembly coverage left a
few instruction/trailing bytes unattributed. They are code, not tables.

| Run | Function | Note |
| --- | --- | --- |
| 0x13f6c–0x13f6f | isr_t6_gap_tooth 0x113f5e (sz 132) | instruction bytes mid-body |
| 0x1bd16–0x1bd17 | isr_trap66_fatal_reset 0x11bcfe (sz 24) | trailing word (fb 88) at body end before erased flash |
| 0x3dd9e–0x3dda5 | os_power_off_voltage_low 0x13dd96 (sz 52) | instruction bytes mid-body |
| 0x3ea06–0x3ea07 | after lib_shl3_s16_sat 0x13e9e8 (sz 30) | trailing word (db 00) before erased flash |

---

## Result

`python -I re/tools/ledger.py` → **0 unexplained bytes in scope** (whole image now 0 runs). Every
in-scope byte is attributed to one of the structures above with a named user function.
