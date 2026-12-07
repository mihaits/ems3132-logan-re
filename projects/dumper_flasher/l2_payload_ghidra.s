# Ghidra (C166 module) disassembly of the l2_payload.py RAM image, base 0xE000 - the independent decode the
# self-test runs. Regenerate after any payload change: python3 -I l2_payload.py --ghidra-fixture
00e014: bclr 0xff6c.0x6
00e016: bclr 0xff6e.0x6
00e018: bclr 0xffb0.0x4
00e01a: mov r4,#0x4f
00e01e: callr 0x00e09c
00e020: mov r4,#0x4b
00e024: callr 0x00e09c
00e026: bclr 0xff6e.0x7
00e028: movb RL4,0xfeb2
00e02c: bset 0xffb0.0x4
00e02e: callr 0x00e0ac
00e030: movbz r8,RL4
00e032: callr 0x00e0ac
00e034: movbz r9,RL4
00e036: callr 0x00e0ac
00e038: movbz r10,RL4
00e03a: callr 0x00e0ac
00e03c: movbz r11,RL4
00e03e: callr 0x00e0ac
00e040: movbz r12,RL4
00e042: bclr 0xffb0.0x4
00e044: cmp r8,#0x58
00e048: jmpr cc_EQ,0x00e098
00e04a: cmp r8,#0x52
00e04e: jmpr cc_NE,0x00e026
00e050: mov r6,r10
00e052: shl r6,#0x8
00e054: or r6,r11
00e056: mov r7,r9
00e058: mov r13,#0x0
00e05c: mov r4,#0xa5
00e060: callr 0x00e09c
00e062: mov r4,r9
00e064: callr 0x00e09c
00e066: mov r4,r10
00e068: callr 0x00e09c
00e06a: mov r4,r11
00e06c: callr 0x00e09c
00e06e: mov r4,r12
00e070: callr 0x00e09c
00e072: cmp r12,#0x0
00e074: jmpr cc_NE,0x00e07a
00e076: mov r12,#0x100
00e07a: exts r7, #0x1
00e07c: movb RL4,[r6]
00e07e: movbz r4,RL4
00e080: add r13,r4
00e082: callr 0x00e09c
00e084: add r6,#0x1
00e086: addc r7,#0x0
00e088: sub r12,#0x1
00e08a: jmpr cc_NE,0x00e07a
00e08c: mov r4,r13
00e08e: callr 0x00e09c
00e090: mov r4,r13
00e092: movb RL4,RH4
00e094: callr 0x00e09c
00e096: jmpr cc_UC,0x00e026
00e098: srst
00e09c: bclr 0xff6c.0x7
00e09e: mov 0xfeb0,r4
00e0a2: srvwdt
00e0a6: jnb 0xff6c.0x7,0x00e0a2
00e0aa: ret
00e0ac: srvwdt
00e0b0: jnb 0xff6e.0x7,0x00e0ac
00e0b4: bclr 0xff6e.0x7
00e0b6: movb RL4,0xfeb2
00e0ba: ret
