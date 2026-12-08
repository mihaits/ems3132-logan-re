# Ghidra (C166 module) disassembly of the l2_cal_erase.py RAM image, base 0xE000 - the independent decode
# the flasher self-test runs. Regenerate after any payload change: python3 -I l2_cal_erase.py --ghidra-fixture
00e014: jmps 0x00e140
00e140: movb RL4,#0x1
00e142: movb 0xfcb0,RL4
00e146: bclr 0xfd0a.0x2
00e148: bclr 0xfd0a.0x3
00e14a: bset 0xfd0a.0x4
00e14c: mov r4,#0x5af0
00e150: mov 0xfcd2,r4
00e154: mov r12,#0x0
00e156: calla cc_UC,0x0007e0
00e15a: cmpb RL4,#0x0
00e15c: jmpr cc_EQ,0x00e16a
00e15e: bset 0xfd0a.0x2
00e160: bset 0xfd0a.0x1
00e162: movb RL4,#0x2
00e164: movb 0xfcb0,RL4
00e168: ret
00e16a: mov r12,#0xfff2
00e16e: mov r13,#0x10
00e172: mov r14,#0x0
00e174: calla cc_UC,0x000732
00e178: movb RL4,#0x4
00e17a: movb 0xfcb0,RL4
00e17e: ret
