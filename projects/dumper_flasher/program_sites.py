"""Reviewed program patch sites: the only program bytes flash_write.py lets an image differ from the car's read.

[start, end) file offsets with what each one is. Every entry must be reviewed (what the patch does, why it is safe:
start-up, task 11, the K-line path and the seed gates must stay untouched, so the boot loader stays reachable,
re/e2/FIRMWARE.md 13.3) before an image uses it.

This file is data, not flasher code: the tuner's tool fingerprint (projects/tuner/tuner.py TOOL_FILES) leaves it out,
so adding a site does not require a new `flash_write.py --selftest`; every image is still checked against this list by
`--dry-run` and `--emulate` before a write (owner decision 2026-12-20, CLAUDE.md "Flashing").
"""
PROGRAM_SITES = [
    (0x10010, 0x10012, "program CRC stamp 0x110010"),
    (0x3BA1C, 0x3BA20, "two_step --trigger wot: bmov FD6C.1 source in vss_pulse_monitor 0x13BA1C"),
    (0x14EF0, 0x14F48, "two_step --cut spark: coil A factory spark-cut test block 0x114EF0"),
    (0x1549C, 0x154F4, "two_step --cut spark: coil B factory spark-cut test block 0x11549C"),
    (0x388AA, 0x388AE, "features: task 7 phase 3 calls the pedal-gesture HOOK instead of 0x128F94 (HOOK jumps on to it)"),
    (0x3F000, 0x3F300, "features: TRIG + HOOK (+ rpm setting and CC23 ISR) code in erased flash (projects/features/feature_patch.py; 192 B --modes 2, 194 B --modes 3, 634 B --modes 4)"),
    (0x102EC, 0x102F0, "features --modes 4: vector 0x37 CC23INT (stock JMPS self, never enabled) -> jmps CC23 ISR (tach drive)"),
    (0x29CB6, 0x29CB8, "features --modes 4: fuel_cut_logic 0x129CB4 `cmp r4,cal 0x2742` address -> RAM 0xE5B8 (launch fuel limit)"),
    (0x29CC0, 0x29CC2, "features --modes 4: fuel_cut_logic 0x129CBE `mov r4,cal 0x2742` address -> RAM 0xE5B8"),
    (0x1FFFA, 0x1FFFC, "program CRC fill word, sector 0x10000 (image_tools.keep_program_stamp)"),
    (0x3FFFA, 0x3FFFC, "program CRC fill word, sector 0x30000 (image_tools.keep_program_stamp)"),
]
