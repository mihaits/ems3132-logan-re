;;;; immo_lamp_driver @ 128274  callers: 139276
128274:  mov [-r0],r6
128276:  movb RL4,0x13e
12827a:  andb RL4,#0x20
12827e:  jmpr cc_NE,0x12828c
128280:  calls 0x1213a0
128284:  cmpb RL4,#0x0
128286:  jmpr cc_EQ,0x12828c
128288:  movb RL6,#0x1
12828a:  jmpr cc_UC,0x12828e
12828c:  movb RL6,#0x0
12828e:  cmpb RL6,#0x0
128290:  jmpr cc_NE,0x1282b0
128292:  movb RL4,0xe194
128296:  cmpb RL4,0x3f8b
12829a:  jmpr cc_ULE,0x1282d4
12829c:  cmpb RL4,0x3f8c
1282a0:  jmpr cc_NC,0x1282d4
1282a2:  movb RL5,0xe009
1282a6:  jmpr cc_EQ,0x1282b0
1282a8:  movb RL3,0x134
1282ac:  andb RL3,#0x1
1282ae:  jmpr cc_NE,0x1282d4
1282b0:  jnb 0xfd12.0x8,0x1282d4
1282b4:  movb RL4,0xe0d9
1282b8:  jmpr cc_NE,0x1282ce
1282ba:  movb RL5,#0x1f
1282be:  movb 0xe0d9,RL5
1282c2:  jnb 0xfd6c.0x8,0x1282ca
1282c6:  bclr 0xfd6c.0x8
1282c8:  jmpr cc_UC,0x1282f0
1282ca:  bset 0xfd6c.0x8
1282cc:  jmpr cc_UC,0x1282f0
1282ce:  addb 0xe0d9,0xff1e
1282d2:  jmpr cc_UC,0x1282f0
1282d4:  jb 0xfd1c.0xe,0x1282e6
1282d8:  movb RL4,0xe009
1282dc:  jmpr cc_EQ,0x1282ea
1282de:  movb RL5,0x134
1282e2:  andb RL5,#0x1
1282e4:  jmpr cc_EQ,0x1282ea
1282e6:  bset 0xfd6c.0x8
1282e8:  jmpr cc_UC,0x1282ec
1282ea:  bclr 0xfd6c.0x8
1282ec:  movb 0xe0d9,0xff1c
1282f0:  jb 0xfd32.0x5,0x12830a
1282f4:  jnb 0xfd6c.0x8,0x128302
1282f8:  bset 0xfd5c.0x6
1282fa:  jb 0xfd5c.0x5,0x12830a
1282fe:  bset 0xfdb2.0x1
128300:  jmpr cc_UC,0x12830a
128302:  bclr 0xfd5c.0x6
128304:  jb 0xfd5c.0x5,0x12830a
128308:  bclr 0xfdb2.0x1
12830a:  mov r6,[r0+]
12830c:  rets

;;;; immo_fault_flag_set @ 129e74  callers: 121294 1217d0 121666
129e74:  mov [-r0],r12
129e76:  cmp r12,#0x0
129e78:  jmpr cc_EQ,0x129e8e
129e7a:  bset 0xfd8c.0x3
129e7c:  bset 0xfdda.0x3
129e7e:  mov r4,#0xc
129e82:  movb RL5,[r4+#0x513c]
129e86:  movbz r12,RL5
129e88:  calls 0x11fcb4
129e8c:  jmpr cc_UC,0x129e90
129e8e:  bclr 0xfd8c.0x3
129e90:  add r0,#0x2
129e92:  rets

;;;; net_immo_presence_eval @ 12a8be  callers: 13932a
12a8be:  movbz r4,0x13c
12a8c2:  and r4,#0x40
12a8c6:  jmpr cc_EQ,0x12a938
12a8c8:  movb RL4,0xf6ac
12a8cc:  cmpb RL4,#0x69
12a8d0:  jmpr cc_EQ,0x12a8d8
12a8d2:  cmpb RL4,#0x6a
12a8d6:  jmpr cc_NE,0x12a8f8
12a8d8:  movb RL4,0xf6a7
12a8dc:  cmpb RL4,0xa0a
12a8e0:  jmpr cc_C,0x12a8f8
12a8e2:  bset 0xfd20.0x6
12a8e4:  mov r12,#0x1
12a8e6:  mov r13,#0xf
12a8ea:  mov r14,#0x0
12a8ec:  calls 0x129daa
12a8f0:  movb 0xe10b,0xff1e
12a8f4:  bclr 0xfd20.0x4
12a8f6:  rets
12a8f8:  jb 0xfd20.0x6,0x12a906
12a8fc:  movb RL4,0xf6ac
12a900:  cmpb RL4,#0x68
12a904:  jmpr cc_NE,0x12a938
12a906:  mov r12,#0x0
12a908:  mov r13,#0xf
12a90c:  mov r14,#0x0
12a90e:  calls 0x129daa
12a912:  bset 0xfd20.0x6
12a914:  movb RL4,0xf69a
12a918:  movb 0xe10a,RL4
12a91c:  movb RL5,0xf69b
12a920:  movb 0xe10b,RL5
12a924:  movbz r4,RL4
12a926:  and r4,#0x7
12a928:  cmp r4,#0x6
12a92a:  jmpr cc_NE,0x12a936
12a92c:  cmpb RL5,#0x32
12a930:  jmpr cc_NE,0x12a936
12a932:  bset 0xfd20.0x4
12a934:  rets
12a936:  bclr 0xfd20.0x4
12a938:  rets

;;;; immo_input_status_update @ 12a966  callers: 1394fc
12a966:  calls 0x13e23a
12a96a:  movbz r4,0xf6a1
12a96e:  and r4,#0x2
12a970:  jmpr cc_EQ,0x12a97e
12a972:  movb RL4,#0x2
12a974:  orb 0xe0e9,RL4
12a978:  movb RL4,0xe0e9
12a97c:  rets
12a97e:  movb RL4,#0xfd
12a982:  andb 0xe0e9,RL4
12a986:  movb RL4,0xe0e9
12a98a:  rets

;;;; immo_auth_complete_query @ 12abfc  callers: 13e5a2 129b84 128b4e
12abfc:  movb RL4,0xe10c
12ac00:  cmpb RL4,#0xf
12ac04:  jmpr cc_NE,0x12ac0a
12ac06:  movb RL4,#0x1
12ac08:  rets
12ac0a:  movb RL4,#0x0
12ac0c:  rets

