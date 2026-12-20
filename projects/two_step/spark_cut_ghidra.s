# Ghidra (C166 module) disassembly of the --cut spark coil blocks, image base 0x100000 - the independent decode
# test_spark_cut.py runs. Regenerate after any change to the blocks: python3 -I test_spark_cut.py --ghidra-fixture IMG
# bytes 0x114EF0: 9a282a00d7001000f2f0e2a342f038e49d23424130f93d2042f71a463d1ddf31ea005c53cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00
# bytes 0x11549C: 9a282a00d7001000f2f0e2a342f038e49d2342423ef93d2042f828463d1def31ea000859cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00cc00
114ef0: jnb 0xfd50.0x0,0x114f48
114ef4: exts 0x10, #0x1
114ef8: mov r0,0xa3e2
114efc: cmp r0,0xe438
114f00: jmpr cc_NC,0x114f48
114f02: cmp 0xfe82,0xf930
114f06: jmpr cc_NE,0x114f48
114f08: cmp r7,0x461a
114f0c: jmpr cc_NE,0x114f48
114f0e: bset 0xfd62.0xd
114f10: jmpa cc_UC,0x11535c
114f14: nop
114f16: nop
114f18: nop
114f1a: nop
114f1c: nop
114f1e: nop
114f20: nop
114f22: nop
114f24: nop
11549c: jnb 0xfd50.0x0,0x1154f4
1154a0: exts 0x10, #0x1
1154a4: mov r0,0xa3e2
1154a8: cmp r0,0xe438
1154ac: jmpr cc_NC,0x1154f4
1154ae: cmp 0xfe84,0xf93e
1154b2: jmpr cc_NE,0x1154f4
1154b4: cmp r8,0x4628
1154b8: jmpr cc_NE,0x1154f4
1154ba: bset 0xfd62.0xe
1154bc: jmpa cc_UC,0x115908
1154c0: nop
1154c2: nop
1154c4: nop
1154c6: nop
1154c8: nop
1154ca: nop
1154cc: nop
1154ce: nop
1154d0: nop
