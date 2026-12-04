# Gap g_prog11a — program flash 0x11000-0x117FF

Scope: every unexplained byte run in the program-flash file window **0x11000-0x117FF**.
Runtime address = file offset + 0x100000 (program segment). The 16-bit DPP form used in code is
`file 0x10000+x -> 0x4000+x`, so file 0x11xxx appears in the decompiler as `0x5xxx` (e.g. file
0x113e0 = pointer `0x53e0`). Bytes 0x11000-0x110FF are erased flash (0xFF) and already accounted.

This window holds, in order: the application **DTC / fault attribute and translation tables**, a
**diagnostic jump-table pool**, one **ADC conversion descriptor**, the **KWP ReadDataByLocalIdentifier
source-address pool**, the 4 **diagnostic-session sub-function codes**, and the head of the **KWP
application service-handler table**. All consumers are static-evidence-confirmed except where noted.

Confidence: **high** unless stated.

---

## 1. Fault / DTC attribute tables (0x11100-0x111E6)

Two parallel id spaces are in play:

* **fault_report_id** — the `param_2` slot used by the *fault-reporting* engine
  `dtc_report_fault` 0x13462E and `FUN_12a1a4` (the 0xE651 fault engine). Tables indexed by it run
  0x11100 and 0x1113C (60 entries each, 0x00..0x3B).
* **dtc_fault_id** — the smaller id used by the *status/debounce* engine `dtc_monitor` 0x134504.
  Tables indexed by it run 0x11178, 0x1119D and 0x111C2 (37 entries each, 0x00..0x24).

### 1a. 0x11100-0x1113B — fault_report_id -> chained sub-fault-id (data_table)

60 bytes, one per fault_report_id. 0xFF = "no chained fault". Where non-0xFF, the fault engine
re-enters itself for the linked fault:

```
// FUN_12a1a4 @ 0x12a1a4 (128000.c:3562)
if (*(char *)((uint3)param_2 + 0x111100) != -1)
    FUN_13462e(param_1, *(char *)((uint3)param_2 + 0x111100), param_3);   // dtc_report_fault
```

Values are small indices (0x00..0x1D) with 0xFF holes — a sparse "this fault also implies fault N"
map. Users: 0x12A1A4, 0x13462E.

### 1b. 0x1113C-0x11177 — fault_report_id -> freeze-frame fault code (data_table)

60 bytes. The value is handed to the freeze-frame capture routine as the fault code to store:

```
// FUN_12a1a4 @ 0x12a1a4 (128000.c:3557)
FUN_1227c0(*(undefined1 *)((uint3)param_2 + 0x11113c));   // dtc_freeze_frame_capture, stores to 0xE643 block
```

Section layout (observed bytes): 0xA0..0xB2, 0xCE..0xD1, 0xB3..0xCB, 0x00, then a descending tail
0xF7 0xF6 0xF5 0xF4 0xF3 0xF2 0xF1 0xF0, 0xFA 0xF9 0xF8 at 0x11170. The tail sub-block at **0x11170**
is separately addressed: `130000.c:5634` does `DAT_00e464 = 0x5170` (file 0x11170), i.e. RAM pointer
0xE464 is parked on that sub-section. Users: 0x12A1A4 (-> 0x1227C0 `dtc_freeze_frame_capture`).

### 1c. 0x11178-0x1119C — dtc_fault_id -> status-word index (data_table)

37 bytes, values 0..3. Selects which of the four status words in `dtc_status_array`
(0xFD9C/0xFD9E/0xFDA0/0xFDA2) a fault lives in:

```
// dtc_monitor @ 0x134504 (134000.c:599)
bVar1 = *(byte *)((uint3)uVar3 + 0x111178);          // uVar3 = fault id
... (&dtc_status_array)[bVar1] & mask ...
```

Observed: ten 0x00, nine 0x01, ten 0x02, eight 0x03. Users: 0x134504.

### 1d. 0x1119D-0x1111C1 — dtc code table (fault_id/scan-slot -> Renault DTC display code) (data_table)

37 bytes. The byte is the external DTC/display code reported to the tester and latched:

```
// dtc_report_fault @ 0x13462e (134000.c:821)
(&DAT_00e6a6)[slot] = *(undefined1 *)((uint3)param_2 + 0x11119d);
// dtc_scan_and_latch @ 0x13835a (138000.c:438)
uVar6 = *(undefined1 *)((uint3)scan_slot + 0x11119d);  DAT_00e200 = uVar6;  // dtc_latched_code
```

Observed codes: 0x21..0x26, 0x2B 0x2C 0x2A 0x2D, 0x28 0x29 0x27, 0x40..0x50 (reordered),
then 0x02 0x04 0x01 0x03 0x11 0x12 0x10. Users: 0x13462E, 0x13835A.

### 1e. 0x111C2-0x111E6 — dtc monitor-type flags (data_table)

37 bytes. `dtc_monitor` masks with 0xFE and branches: **0x80** = counter/confirm type (goes through
`dtc_confirm`), **0x40** = memory type, **0x20** = "sample now" (second pass, gated by
`dtc_check_enable_cond`).

```
// dtc_monitor @ 0x134504 (134000.c:620)
bVar2 = *(byte *)((uint3)uVar3 + 0x1111c2) & 0xfe;
```

Observed: 0x80 x30, 0x40 x4, 0x21 x3. Users: 0x134504.

### 1f. 0x111E7-0x11222 — dtc_scan_list (descriptor)

30 records of 2 bytes, iterated `uVar7 = 0 .. 0x1D` by `dtc_scan_and_latch` 0x13835A:

```
// FUN_13835a @ 0x13835a (138000.c:426-446)
bVar4 = *(byte *)((uint3)(uVar7 << 1) + 0x1111e8);                 // internal fault id
uVar5 = (&DAT_00fd90)[*(byte *)(bVar4 + 0x112132)] & *(ushort *)(bVar4*2 + 0x11216e);
...
uVar6 = *(undefined1 *)((uint3)*(byte *)((uVar7<<1) + 0x1111e7) + 0x11119d);  // -> display code
```

| field | offset within record | meaning |
|---|---|---|
| scan_slot_idx | +0 (stream at 0x1111E7, values 0x00..0x1D) | index into DTC code table 0x11119D and per-slot latch array 0xE201/0x1080xx |
| internal_fault_id | +1 (stream at 0x1111E8) | index into status-index 0x112132 and bit-mask 0x11216E tables |

fault_id stream: 02 03 04 05 06 08 09 0A 0B 30 10 11 12 17 18 19 1A 1B 1C 1E 1F 25 26 27 28 29 2A 2B 2C 2D.
Users: 0x13835A.

### 1g. 0x11223 — padding

Single 0xFF between the scan list and the jump-table pool.

---

## 2. 0x11224-0x113CD — diag_jumptable_pool (pointer_table)

A contiguous pool of **16-bit little-endian code offsets** within program segment 0x12. Each is used
as `(*(code *)( entry | 0x120000 ))()` — i.e. runtime address = `0x120000 | entry`. The pool is
carved into several indexed jump tables used by KWP / diagnostic state machines. Confirmed bases
(the decompiler renders them `base & 0x3FFF`, program-DPP form of file 0x112xx/0x1130x):

| base (16-bit / file) | width | user | note |
|---|---|---|---|
| 0x52CC / 0x112CC | 8 entries | `FUN_124...` (124000.c:1607) | `(*(code*)(idx*2+0x52cc \| 0x120000))()`, jumptable @0x124AEE |
| 0x52DC / 0x112DC | 16 entries | `FUN_124...` (124000.c:1624) | jumptable @0x124C06 |
| 0x530A / 0x1130A | 5 entries | `FUN_12c...` (12c000.c:767) | `*(ushort*)(idx*2+0x530a)`, state switch on 0xE38E |

Representative decoded entries: 0x441C->0x12441C, 0x4422->0x124422, 0x4428, 0x442E, 0x453A, 0x4564,
0x4646..0x47CC; **0x47CC (-> 0x1247CC) is the repeated filler/default handler** for unused jump slots.
Early entries 0x1C6C..0x1DB6 and 0x2CEE..0x2D1E are lower-offset handlers in the same segment
(0x121C6C.. / 0x122CEE..). Because many of these tables are reached through recovered-jumptable
indirection (the decompiler prints "Could not recover jumptable"), only the three bases above appear
as literals, but the whole 0x11224-0x113CD body is the backing store for them.

`0x539C` also appears in code (13c000.c) but is **not** a pointer into this pool — it is the
immobilizer NV-checksum complement constant (`nv_checksum_sum()+nvm_immo_block == 0x539c`); listed
here only to note it was excluded.

---

## 3. 0x113CE-0x113DF — ADC conversion descriptor (descriptor)

18 bytes consumed by the shared generic sensor converter `adc_convert_desc` 0x12B13A:

```
// 120000.c:1395
cVar1 = adc_convert_desc(0x53ce, uVar3 & 0x3ff, 0xe364);
```

`0x53CE` = file 0x113CE. The descriptor bytes (24 25 26 25 CC 53 CA 53 01 08 02 01 00 ...) feed the
converter's lookup/scale sequence (axis pointers 0x2524/0x2526, sub-pointers 0x53CC/0x53CA, control
bytes 01 08 02 01). Output goes to RAM 0xE364. Users: 0x12B13A (via 120000.c:1395).
Confidence med (exact field split of the descriptor not fully traced).

---

## 4. 0x113E0-0x117F3 — kwp_rdli_source_ptr_pool (pointer_table)

The backing store for KWP2000 **ReadDataByLocalIdentifier** (service 0x21, positive response 0x61).
Each 2-byte little-endian entry is a **source byte-address**; the service emits one response byte per
entry.

Selection path:

1. The tester's local id is matched by `kwp_rdli_find_record` 0x122ABC against the 32-entry record
   table at **0x111840** (stride 6, out of this gap's window):
   `{ LID(1), session_access(1), len(2 LE @ +2), ptr(2 LE @ +4) }`.
2. The response builder reads the block:

```
// caller 120000.c:5104 (service 0x21 handler)
FUN_122bd4(2, *(ushort *)(rec*6 + 0x111844),      // ptr  = pool pointer
              *(byte   *)(rec*6 + 0x111842));      // len  = entry count
kwp_resp_sid = 0x61;

// kwp_rdli_emit_block / FUN_122bd4 @ 0x122bd4 (120000.c:4648)
for (i = 0; i < count; i++) {
    kwp_resp_buf[i] = *(byte *)( *(ushort *)(pool_ptr) );   // deref each pool entry as a byte addr
    pool_ptr += 2;
}
```

A direct call `FUN_122bd4(2, 0x53e0, 0x18)` (120000.c:4381) fixes the pool start at **file 0x113E0**
(LID 0x80, 0x18 entries). Observed record pointers (from 0x111840) range 0x53E0..0x57CE -> files
0x113E0..0x117CE, i.e. the whole pool up to just before the session table at 0x117F4.

Entry address ranges seen: RAM measurement vars **0xE0xx/0xE1xx/0xE2xx/0xE3xx/0xE4xx/0xE5xx/0xE6xx/
0xE7xx**, timer/HW mirrors **0xF8xx/0xF9xx**, software status **0xFDxx**, and ROM/calibration
constants **0x23xx/0x25xx/0x84xx/0x85xx/0x8Axx/0xCCxx/0xD1xx-0xD5xx**. **0x53DE** (appears ~40 times)
is the **null/unused-slot sentinel**: it points at the zero word stored at file 0x113DE, so an unused
measurement reads back 0x00.

Example per-LID blocks:

| LID | len | ptr (16-bit / file) | first entries |
|---|---|---|---|
| 0x80 | 0x18 | 0x53E0 / 0x113E0 | 0x235C,0x235D,... (consecutive ROM byte block) |
| 0xA0 | 0x07 | 0x5410 / 0x11410 | 0xFD91,0xFDDB,0xFD90,... |
| 0xA1 | 0x14 | 0x541E / 0x1141E | 0xFD7D,0xFD7E,0xFD92,... |

Users: 0x122BD4 (emit), 0x122ABC (find), service handler at ~0x123324. Confidence high for the
mechanism; the semantic meaning of every individual variable in the pool is not enumerated here.

---

## 5. 0x117F4-0x117F7 — kwp_session_subfn_codes (data_table)

4 bytes `C0 B0 A0 80` — the sub-function codes of the four diagnostic sessions (0x80,0xA0,0xB0,0xC0),
scanned linearly:

```
// FUN_122a8e @ 0x122a8e (120000.c:4538)
if (*(char *)((uint3)idx + 0x1117f4) == kwp_req_subfn) break;   // idx 0..3
```

Users: 0x122A8E.

---

## 6. 0x117F8.. — KWP application service-handler table (head only)

6-byte records `{ service_id(1), session_access_mask(1), far_handler(4 LE: off_lo off_hi seg 00) }`,
12 records (0x1117F8..0x1183F; only record 0 and the id/access of record 1 fall inside this window).
Record 0 = `10 0F | 1E 2C 12 00` -> service id 0x10, access 0x0F, handler **0x00122C1E**
(`FUN_122c1e`). The dispatcher reads id at base, access at +1, and far-calls +2:

```
// FUN_122a44 @ 0x122a44 (120000.c:4481)
if (*(char *)((uint3)(idx*6) + 0x1117f8) == service_id) return 1;   // idx 0..0x0B
```

Only the handler far-pointer `0x1117FA-0x1117FD` was unexplained in this window (the id/access bytes
and the session codes were already covered by direct refs). Users: 0x122A44, dispatcher 0x122868.

---

## Result

After adding `re/ledger/explained_g_prog11a.tsv` and re-running `re/tools/ledger.py`, **0 bytes
remain unexplained in 0x11000-0x117FF**. The only lower-confidence items are the internal field
split of the ADC descriptor at 0x113CE (med) and the per-variable meaning of every RDLI pool entry
(mechanism high, individual semantics not exhaustively listed).
