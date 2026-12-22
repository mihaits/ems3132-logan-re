# Ghidra (C166 module) disassembly of the tach_test.py RAM image, base 0xE000 - the independent decode
# tach_test.py --test runs. Regenerate after any change: python3 -I tach_test.py --ghidra-fixture
00e014: movb RL4,#0x1
00e016: movb 0xfcb0,RL4
00e01a: bclr 0xffd4.0x7
00e01c: bset 0xffd6.0x7
00e01e: mov r6,#0xea6
00e022: mov r7,#0x85
00e026: callr 0x00e064
00e028: mov r6,#0x753
00e02c: mov r7,#0x10b
00e030: callr 0x00e064
00e032: mov r6,#0x4e2
00e036: mov r7,#0x190
00e03a: callr 0x00e064
00e03c: mov r6,#0x3a9
00e040: mov r7,#0x215
00e044: callr 0x00e064
00e046: mov r6,#0x2ee
00e04a: mov r7,#0x29b
00e04e: callr 0x00e064
00e050: mov r6,#0xea6
00e054: mov r7,#0x85
00e058: callr 0x00e064
00e05a: bclr 0xffd4.0x7
00e05c: movb RL4,#0x2
00e05e: movb 0xfcb0,RL4
00e062: ret
00e064: mov r4,0xfe52
00e068: srvwdt
00e06c: mov r3,0xfe52
00e070: sub r3,r4
00e072: cmp r3,r6
00e074: jmpr cc_C,0x00e068
00e076: add r4,r6
00e078: jb 0xffd4.0x7,0x00e080
00e07c: bset 0xffd4.0x7
00e07e: jmpr cc_UC,0x00e082
00e080: bclr 0xffd4.0x7
00e082: sub r7,#0x1
00e084: jmpr cc_NE,0x00e068
00e086: ret
