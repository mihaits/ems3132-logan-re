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

