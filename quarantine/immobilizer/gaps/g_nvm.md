## 4. Immobilizer data block (`base+0x18E`, 32 B)  *(confidence: high; codes NOT decoded)*

Copy of RAM `0xE780`. Per task boundary the stored codes are **not** decoded. Structure only:
- word[0] (`0xE780`) is a checksum complement for the sensor block: `nv_checksum_check 0x13df1c`
  verifies `0xE780 + Σ bytes(0xE7C0..0xE7FF) == 0x539C`; maintained by `nv_write_u8_cs 0x13de40` /
  `nv_write_u16_cs 0x13de58` / `nv_checksum_update 0x13df32`.
- the learned immobilizer code and its one's-complement integrity copy live inside this block
  (RAM `immo_code_stored 0xE79A` and `0xE79C`). Values deliberately not transcribed here.

## 5. Discrete immobilizer record area (`base+0x1F2`)  *(confidence: med)*

After the CRC, `eep_active_data_ptr` points at a small array of 16-bit records. `eep_write_word(i)`
(`0x119bac`) programs a word at `active_ptr + i*2`; `eep_record_present(i)` (`0x12260a`) treats a
record as valid only when the word equals a mirror copy at `active_ptr + i*2 + 4`. Used by the
immobilizer key-on/learn code (`0x122066`, `0x122656`) to persist the immo code/key-count as
discrete records independent of the block image. In the newest snapshot only the first slot is
touched (`0x41F2`); older bank-B snapshots show leftover partially-erased slots (e.g. `0x61F2`).
Not decoded further (immo boundary); remainder of the sub-page is erased 0xFF.

