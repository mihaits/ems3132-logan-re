;;;; immo_lamp_driver @ 128658  callers: 138780
128658:  mov [-r0],r6
12865a:  movb RL4,0x341
12865e:  andb RL4,#0x20
128662:  jmpr cc_NE,0x128670
128664:  calls 0x121b9c
128668:  cmpb RL4,#0x0
12866a:  jmpr cc_EQ,0x128670
12866c:  movb RL6,#0x1
12866e:  jmpr cc_UC,0x128672
128670:  movb RL6,#0x0
128672:  cmpb RL6,#0x0
128674:  jmpr cc_NE,0x128694
128676:  movb RL4,0xe169
12867a:  cmpb RL4,0x300b
12867e:  jmpr cc_ULE,0x1286b8
128680:  cmpb RL4,0x300c
128684:  jmpr cc_NC,0x1286b8
128686:  movb RL5,0xe009
12868a:  jmpr cc_EQ,0x128694
12868c:  movb RL3,0x337
128690:  andb RL3,#0x1
128692:  jmpr cc_NE,0x1286b8
128694:  jnb 0xfd14.0xf,0x1286b8
128698:  movb RL4,0xe0c0
12869c:  jmpr cc_NE,0x1286b2
12869e:  movb RL5,#0x1f
1286a2:  movb 0xe0c0,RL5
1286a6:  jnb 0xfd70.0x8,0x1286ae
1286aa:  bclr 0xfd70.0x8
1286ac:  jmpr cc_UC,0x1286d4
1286ae:  bset 0xfd70.0x8
1286b0:  jmpr cc_UC,0x1286d4
1286b2:  addb 0xe0c0,0xff1e
1286b6:  jmpr cc_UC,0x1286d4
1286b8:  jb 0xfd22.0xb,0x1286ca
1286bc:  movb RL4,0xe009
1286c0:  jmpr cc_EQ,0x1286ce
1286c2:  movb RL5,0x337
1286c6:  andb RL5,#0x1
1286c8:  jmpr cc_EQ,0x1286ce
1286ca:  bset 0xfd70.0x8
1286cc:  jmpr cc_UC,0x1286d0
1286ce:  bclr 0xfd70.0x8
1286d0:  movb 0xe0c0,0xff1c
1286d4:  jb 0xfd36.0xf,0x1286ee
1286d8:  jnb 0xfd70.0x8,0x1286e6
1286dc:  bset 0xfd62.0x1
1286de:  jb 0xfd62.0x0,0x1286ee
1286e2:  bset 0xfdb0.0x1
1286e4:  jmpr cc_UC,0x1286ee
1286e6:  bclr 0xfd62.0x1
1286e8:  jb 0xfd62.0x0,0x1286ee
1286ec:  bclr 0xfdb0.0x1
1286ee:  mov r6,[r0+]
1286f0:  rets

;;;; immo_fault_flag_set @ 12a26e  callers: 121e62 121fcc 121a90
12a26e:  mov [-r0],r12
12a270:  cmp r12,#0x0
12a272:  jmpr cc_EQ,0x12a288
12a274:  bset 0xfd90.0x3
12a276:  bset 0xfdda.0x3
12a278:  mov r4,#0xc
12a27c:  movb RL5,[r4+#0x513c]
12a280:  movbz r12,RL5
12a282:  calls 0x1227c0
12a286:  jmpr cc_UC,0x12a28a
12a288:  bclr 0xfd90.0x3
12a28a:  add r0,#0x2
12a28c:  rets

;;;; net_immo_presence_eval @ 12acb4  callers: 138802
12acb4:  movbz r4,0x33f
12acb8:  and r4,#0x40
12acbc:  jmpr cc_EQ,0x12ad2e
12acbe:  movb RL4,0xf6ac
12acc2:  cmpb RL4,#0x69
12acc6:  jmpr cc_EQ,0x12acce
12acc8:  cmpb RL4,#0x6a
12accc:  jmpr cc_NE,0x12acee
12acce:  movb RL4,0xf6a7
12acd2:  cmpb RL4,0xc0d
12acd6:  jmpr cc_C,0x12acee
12acd8:  bset 0xfd26.0x3
12acda:  mov r12,#0x1
12acdc:  mov r13,#0xf
12ace0:  mov r14,#0x0
12ace2:  calls 0x12a1a4
12ace6:  movb 0xe0f2,0xff1e
12acea:  bclr 0xfd26.0x1
12acec:  rets
12acee:  jb 0xfd26.0x3,0x12acfc
12acf2:  movb RL4,0xf6ac
12acf6:  cmpb RL4,#0x68
12acfa:  jmpr cc_NE,0x12ad2e
12acfc:  mov r12,#0x0
12acfe:  mov r13,#0xf
12ad02:  mov r14,#0x0
12ad04:  calls 0x12a1a4
12ad08:  bset 0xfd26.0x3
12ad0a:  movb RL4,0xf69a
12ad0e:  movb 0xe0f1,RL4
12ad12:  movb RL5,0xf69b
12ad16:  movb 0xe0f2,RL5
12ad1a:  movbz r4,RL4
12ad1c:  and r4,#0x7
12ad1e:  cmp r4,#0x6
12ad20:  jmpr cc_NE,0x12ad2c
12ad22:  cmpb RL5,#0x32
12ad26:  jmpr cc_NE,0x12ad2c
12ad28:  bset 0xfd26.0x1
12ad2a:  rets
12ad2c:  bclr 0xfd26.0x1
12ad2e:  rets

;;;; immo_input_status_update @ 12ad5c  callers: 1389d4
12ad5c:  calls 0x13d618
12ad60:  movbz r4,0xf6a1
12ad64:  and r4,#0x2
12ad66:  jmpr cc_EQ,0x12ad74
12ad68:  movb RL4,#0x2
12ad6a:  orb 0xe0d0,RL4
12ad6e:  movb RL4,0xe0d0
12ad72:  rets
12ad74:  movb RL4,#0xfd
12ad78:  andb 0xe0d0,RL4
12ad7c:  movb RL4,0xe0d0
12ad80:  rets

;;;; net_vss_immo_process @ 12ad82  callers: 138992
12ad82:  movbz r4,0x341
12ad86:  and r4,#0x40
12ad8a:  jmpa cc_EQ,0x12ae60
12ad8e:  movb RL4,0xf6af
12ad92:  cmpb RL4,#0x69
12ad96:  jmpr cc_EQ,0x12ad9e
12ad98:  cmpb RL4,#0x6a
12ad9c:  jmpr cc_NE,0x12adb8
12ad9e:  movb RL4,0xf6aa
12ada2:  cmpb RL4,0xc0e
12ada6:  jmpr cc_C,0x12adb8
12ada8:  bset 0xfd26.0x4
12adaa:  movb RL5,#0x20
12adae:  orb 0xe0d0,RL5
12adb2:  movb RL3,0xe0d0
12adb6:  jmpr cc_UC,0x12add6
12adb8:  jb 0xfd26.0x4,0x12adc6
12adbc:  movb RL4,0xf6af

;;;; immo_auth_complete_query @ 12aff2  callers: 128f46 13d980 129f7e
12aff2:  movb RL4,0xe0f3
12aff6:  cmpb RL4,#0xf
12affa:  jmpr cc_NE,0x12b000
12affc:  movb RL4,#0x1
12affe:  rets
12b000:  movb RL4,#0x0
12b002:  rets

