## 4. Record area at base+0x1F2  *(confidence: med)* — belongs to the immobilizer

`eep_active_data_ptr` 0xF8AE/0xF8B0 = `base+0x1F2` after a good read or write. `eep_write_word(index)` 0x119C7C
programs one 16-bit word at `ptr + 2·index` (range-checked to 0x4000..0x7FFF, error sets 0xFD54.0);
`eep_record_present(index)` 0x121E0E returns 1 when the word equals its mirror at `+4`. Records are added to an
already-written page by programming 0xFF words, so they do not change the page CRC range (which ends at +0x1EF).
In this image 4–6 bytes of the first 10 are programmed in each page. The records belong to the immobilizer:
category and purpose only; contents are not documented here.

