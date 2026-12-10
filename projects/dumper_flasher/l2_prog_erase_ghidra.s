# Ghidra (C166 module) disassembly of the l2_cal_erase.py --program RAM image, base 0xE000 - the independent decode
# the flasher self-test runs. Regenerate after any payload change: python3 -I l2_cal_erase.py --program --ghidra-fixture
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
00e15c: jmpr cc_EQ,0x00e176
00e15e: bset 0xfd0a.0x2
00e160: mov r12,#0x2
00e162: calla cc_UC,0x0007e0
00e166: cmpb RL4,#0x0
00e168: jmpr cc_EQ,0x00e18c
00e16a: bset 0xfd0a.0x3
00e16c: bset 0xfd0a.0x1
00e16e: movb RL4,#0x2
00e170: movb 0xfcb0,RL4
00e174: ret
00e176: mov r12,#0xfff2
00e17a: mov r13,#0x10
00e17e: mov r14,#0x0
00e180: calla cc_UC,0x000732
00e184: movb RL4,#0x4
00e186: movb 0xfcb0,RL4
00e18a: ret
00e18c: mov r12,#0xfff2
00e190: mov r13,#0x10
00e194: mov r14,#0x0
00e196: calla cc_UC,0x000732
00e19a: movb RL4,#0x8
00e19c: movb 0xfcb0,RL4
00e1a0: ret
