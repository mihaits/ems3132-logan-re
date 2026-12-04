;;;; diag_immo_status_bits @ 124186  callers: 123c66 124208 123a9c 1235a8 123e70 123634 123b4e 124946 123dc2 123bc6 123d04 124250 123406
124186:  mov r4,0xe34c
12418a:  cmp r4,#0x2
12418c:  jmpr cc_SLT,0x124192
12418e:  mov r5,#0x1
124190:  jmpr cc_UC,0x124194
124192:  mov r5,#0x0
124194:  shl r5,#0x1
124196:  movb RL4,#0x0
124198:  bmov r4.0x0,0xfd6e.0xf
12419c:  orb RL4,RL5
12419e:  mov r5,0xe34c
1241a2:  cmp r5,#0x2
1241a4:  jmpr cc_SGE,0x1241aa
1241a6:  mov r2,#0x1
1241a8:  jmpr cc_UC,0x1241ac
1241aa:  mov r2,#0x0
1241ac:  shl r2,#0x2
1241ae:  orb RL4,RL2
1241b0:  jb 0xfd6e.0xf,0x1241b8
1241b4:  mov r5,#0x1
1241b6:  jmpr cc_UC,0x1241ba
1241b8:  mov r5,#0x0
1241ba:  shl r5,#0x3
1241bc:  orb RL4,RL5
1241be:  rets

;;;; kwp_immo_access_check @ 1241c0  callers: 123c66 124208 122abc 123a9c 123e70 1238d0 123634 122fa8 123b4e 123324 123dc2 123bc6 123d04 124250 1241fe 123406 124268
1241c0:  mov [-r0],r6
1241c2:  mov r6,r12
1241c4:  movbz r4,RL6
1241c6:  and r4,#0x40
1241ca:  jmpr cc_EQ,0x1241dc
1241cc:  calls 0x124306
1241d0:  cmpb RL4,#0x0
1241d2:  jmpr cc_EQ,0x1241d8
1241d4:  movb RL4,#0x0
1241d6:  jmpr cc_UC,0x1241fa
1241d8:  movb RL4,#0x1
1241da:  jmpr cc_UC,0x1241fa
1241dc:  movbz r4,RL6
1241de:  and r4,#0x20
1241e2:  jmpr cc_EQ,0x1241f8
1241e4:  jnb 0xfd6c.0x7,0x1241f4
1241e8:  calls 0x124306
1241ec:  cmpb RL4,#0x0
1241ee:  jmpr cc_EQ,0x1241f4
1241f0:  movb RL4,#0x0
1241f2:  jmpr cc_UC,0x1241fa
1241f4:  movb RL4,#0x1
1241f6:  jmpr cc_UC,0x1241fa
1241f8:  movb RL4,#0x1
1241fa:  mov r6,[r0+]
1241fc:  rets

;;;; kwp_immo_access_check_40 @ 1241fe  callers: 
1241fe:  mov r12,#0x40
124202:  calls 0x1241c0
124206:  rets

;;;; kwp_immo_access_gate @ 124208  callers: 
124208:  calls 0x124186
12420c:  movbz r4,RL4
12420e:  and r4,#0x3
124210:  jmpr cc_EQ,0x124216
124212:  movb RL4,#0x0
124214:  rets
124216:  mov r12,#0x40
12421a:  calls 0x1241c0
12421e:  rets

;;;; obd_cond_engine_run_keyon_noimmo @ 124220  callers: 
124220:  jb 0xfd20.0xa,0x124228
124224:  jnb 0xfd20.0xb,0x124238
124228:  jnb 0xfd6c.0x7,0x124238
12422c:  calls 0x124306
124230:  cmpb RL4,#0x0
124232:  jmpr cc_NE,0x124238
124234:  movb RL4,#0x1
124236:  rets
124238:  movb RL4,#0x0
12423a:  rets

;;;; obd_cond_immo_gate_a @ 124250  callers: 
124250:  calls 0x124186
124254:  movbz r4,RL4
124256:  and r4,#0x3
124258:  jmpr cc_EQ,0x12425e
12425a:  movb RL4,#0x0
12425c:  rets
12425e:  mov r12,#0x40
124262:  calls 0x1241c0
124266:  rets

;;;; obd_cond_immo_gate_b @ 124268  callers: 
124268:  mov r12,#0x40
12426c:  calls 0x1241c0
124270:  rets

;;;; immo_is_authorized @ 124306  callers: 1241c0 124220
124306:  movb RL4,0x341
12430a:  andb RL4,#0x20
12430e:  jmpr cc_NE,0x124318
124310:  movb RL4,#0x0
124312:  bmov r4.0x0,0xfdfc.0x0
124316:  rets
124318:  movb RL4,0xe798
12431c:  andb RL4,#0x1
12431e:  rets

