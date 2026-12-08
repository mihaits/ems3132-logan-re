
;;;; sens_tps_relative @ 13c0a2  callers: 13b8c4 13bca6
13c0a2:  mov [-r0],r9
13c0a4:  mov [-r0],r6
13c0a6:  mov r9,#0x0
13c0a8:  jnb 0xfd8c.0xc,0x13c0cc
13c0ac:  jnb 0xfdda.0xc,0x13c0cc
13c0b0:  jnb 0xfd8c.0xd,0x13c0de
13c0b4:  jnb 0xfdda.0xd,0x13c0de
13c0b8:  mov r12,#0x21b7
13c0bc:  mov r13,#0x5dac
13c0c0:  movbz r14,0xe194
13c0c4:  calls 0x13e65a
13c0c8:  movbz r9,RL4
13c0ca:  jmpr cc_UC,0x13c0de
13c0cc:  jb 0xfd68.0x5,0x13c0de
13c0d0:  movbz r12,0xe29b
13c0d4:  movbz r13,0xe76b
13c0d8:  calls 0x13f36c
13c0dc:  movbz r9,RL4
13c0de:  mov r4,r9
13c0e0:  movb 0xe29c,RL4
13c0e4:  cmpb RL4,0x21a0
13c0e8:  jmpr cc_UGT,0x13c0ee
13c0ea:  bclr 0xfd68.0x6
13c0ec:  jmpr cc_UC,0x13c102
13c0ee:  movbz r4,0x21a0
13c0f2:  movbz r5,0x219f
13c0f6:  add r4,r5
13c0f8:  movbz r5,0xe29c
13c0fc:  cmp r5,r4
13c0fe:  jmpr cc_C,0x13c102
13c100:  bset 0xfd68.0x6
13c102:  movb RL4,0xe194
13c106:  cmpb RL4,#0x28
13c10a:  jmpr cc_UGT,0x13c110
13c10c:  mov r9,#0x0
13c10e:  jmpr cc_UC,0x13c124
13c110:  movbz r9,0xe194
13c114:  shl r9,#0x2
13c116:  sub r9,#0xa0
13c11a:  cmp r9,#0xff
13c11e:  jmpr cc_ULE,0x13c124
13c120:  mov r9,#0xff
13c124:  mov r12,#0x21a1
13c128:  mov r13,#0x5dac
13c12c:  mov r4,r9
13c12e:  movbz r14,RL4
13c130:  calls 0x13e65a
13c134:  movbz r4,RL4
13c136:  mov r9,r4
13c138:  movbz r6,0xe29c
13c13c:  cmp r6,r9
13c13e:  jmpr cc_UGT,0x13c144
13c140:  bclr 0xfd4a.0x8
13c142:  jmpr cc_UC,0x13c150
13c144:  movbz r4,0x219f
13c148:  add r4,r9
13c14a:  cmp r6,r4
13c14c:  jmpr cc_C,0x13c150
13c14e:  bset 0xfd4a.0x8
13c150:  mov r6,[r0+]
13c152:  mov r9,[r0+]
13c154:  rets

;;;; load_baro_state_reset @ 13c156  callers: 13b96c 13b966
13c156:  movb 0xe2a2,0xff1c
13c15a:  bclr 0xfd4a.0x0
13c15c:  movb RL4,0x21b6
13c160:  movb 0xe2a6,RL4
13c164:  movb 0xe298,0xff1c
13c168:  bclr 0xfd4a.0x3
13c16a:  rets

;;;; batt_adapt_out_recalc1 @ 13c16c  callers: 12c516
13c16c:  calls 0x13c344
13c170:  rets

;;;; batt_adapt_out_recalc2 @ 13c172  callers: 12c3ca
13c172:  calls 0x13c344
13c176:  rets

;;;; batt_adapt_out_recalc3 @ 13c178  callers: 12c5e8
13c178:  calls 0x13c344
13c17c:  rets

;;;; batt_adapt_reset @ 13c17e  callers: 138da6
13c17e:  mov [-r0],r12
13c180:  movb 0xe76c,0xff1e
13c184:  calls 0x13c344
13c188:  add r0,#0x2
13c18a:  rets

;;;; inj_calc_deadtime @ 13c18c  callers: 139276
13c18c:  calls 0x13c272
13c190:  mov r12,#0x21dd
13c194:  mov r13,#0x5dac
13c198:  mov r14,0xe596
13c19c:  shr r14,#0x8
13c19e:  calls 0x13e65a
13c1a2:  movb 0xe2ac,RL4
13c1a6:  rets

;;;; dtc_nvm_fault_check @ 13c1a8  callers: 13951c
13c1a8:  jb 0xfd50.0x7,0x13c1b4
13c1ac:  jb 0xfd50.0x8,0x13c1b4
13c1b0:  jnb 0xfdd0.0x0,0x13c1c8
13c1b4:  mov r12,#0x1
13c1b6:  mov r13,#0x1
13c1ba:  mov r14,#0x0
13c1bc:  calls 0x129daa
13c1c0:  bclr 0xfdd0.0x0
13c1c2:  bclr 0xfd50.0x8
13c1c4:  bclr 0xfd50.0x7
13c1c6:  rets
13c1c8:  jb 0xfd50.0x5,0x13c1d8
13c1cc:  mov r12,#0x0
13c1ce:  mov r13,#0x1
13c1d2:  mov r14,#0x0
13c1d4:  calls 0x129daa
13c1d8:  rets

;;;; batt_slow_filter @ 13c1da  callers: 1394ee
13c1da:  jnb 0xfd1a.0x1,0x13c1e6
13c1de:  movb RL4,0x21d0
13c1e2:  movb 0xe01c,RL4
13c1e6:  movb RL4,0xe01c
13c1ea:  jmpr cc_NE,0x13c204
13c1ec:  mov r12,0xe59c
13c1f0:  mov r13,0xe596
13c1f4:  movbz r14,0x21cf
13c1f8:  shl r14,#0x8
13c1fa:  calls 0x13f616
13c1fe:  mov 0xe59c,r4
13c202:  rets
13c204:  mov r4,0xe596
13c208:  mov 0xe59c,r4
13c20c:  rets

;;;; batt_adapt_update @ 13c20e  callers: 13959a
13c20e:  mov [-r0],r7
13c210:  mov [-r0],r6
13c212:  mov r4,0xe59c
13c216:  shr r4,#0x8
13c218:  movb RL7,RL4
13c21a:  movb RL4,0xe01c
13c21e:  jmpr cc_NE,0x13c268
13c220:  cmpb RL7,0x21d1
13c224:  jmpr cc_C,0x13c248
13c226:  movbz r12,0x21d3
13c22a:  movb RL5,RL7
13c22c:  subb RL5,0x21d1
13c230:  movbz r13,RL5
13c232:  calls 0x13f452
13c236:  movb RL6,RL4
13c238:  movbz r12,0xe76c
13c23c:  movbz r13,RL6
13c23e:  calls 0x13f25e
13c242:  movb 0xe76c,RL4
13c246:  jmpr cc_UC,0x13c268
13c248:  movbz r12,0x21d2
13c24c:  movb RL4,0x21d1
13c250:  subb RL4,RL7
13c252:  movbz r13,RL4
13c254:  calls 0x13f452
13c258:  movb RL6,RL4
13c25a:  movbz r12,0xe76c
13c25e:  movbz r13,RL6
13c260:  calls 0x13f36c
13c264:  movb 0xe76c,RL4
13c268:  calls 0x13c344
13c26c:  mov r6,[r0+]
13c26e:  mov r7,[r0+]
13c270:  rets

;;;; adc_battery_filter @ 13c272  callers: 13c18c
13c272:  mov [-r0],r9
13c274:  mov [-r0],r6
13c276:  mov r12,#0x639c
13c27a:  mov r13,0xf9b6
13c27e:  mov r14,#0xe394
13c282:  calls 0x12ad44
13c286:  mov r4,0xe396
13c28a:  mov 0xe59e,r4
13c28e:  mov r12,r4
13c290:  mov r13,#0x4000
13c294:  calls 0x13f394
13c298:  mov r12,r4
13c29a:  mov r13,#0x4000
13c29e:  calls 0x13f4b2
13c2a2:  mov r9,r4
13c2a4:  shr r4,#0x8
13c2a6:  movb 0xe2ae,RL4
13c2aa:  mov r12,0xe59e
13c2ae:  mov r13,0x63bc
13c2b2:  calls 0x13f394
13c2b6:  mov r12,r4
13c2b8:  mov r13,#0x4000
13c2bc:  calls 0x13f4b2
13c2c0:  shr r4,#0x8
13c2c2:  movb 0xe2ab,RL4
13c2c6:  mov r12,#0x63ac
13c2ca:  mov r13,0xf9b8
13c2ce:  mov r14,#0xe394
13c2d2:  calls 0x12ad44
13c2d6:  mov r4,0xe396
13c2da:  mov 0xe59a,r4
13c2de:  mov r5,0x63be
13c2e2:  cmp r5,0xe59a
13c2e6:  jmpr cc_ULE,0x13c2ee
13c2e8:  mov r4,0xe59e
13c2ec:  jmpr cc_UC,0x13c304
13c2ee:  mov r6,0xe59a
13c2f2:  sub r6,0x63be
13c2f6:  cmp r6,0xe59e
13c2fa:  jmpr cc_NC,0x13c302
13c2fc:  mov r4,0xe59e
13c300:  jmpr cc_UC,0x13c304
13c302:  mov r4,r6
13c304:  mov 0xe598,r4
13c308:  jnb 0xfd8c.0xe,0x13c31a
13c30c:  jnb 0xfdda.0xe,0x13c31a
13c310:  movbz r5,0x21ce
13c314:  shl r5,#0x8
13c316:  mov 0xe596,r5
13c31a:  jb 0xfd8c.0xe,0x13c33c
13c31e:  jnb 0xfd1a.0x1,0x13c328
13c322:  mov 0xe596,r9
13c326:  jmpr cc_UC,0x13c33c
13c328:  mov r12,0xe596
13c32c:  mov r13,r9
13c32e:  movbz r14,0x21cd
13c332:  shl r14,#0x8
13c334:  calls 0x13f616
13c338:  mov 0xe596,r4
13c33c:  bset 0xfd4a.0xa
13c33e:  mov r6,[r0+]
13c340:  mov r9,[r0+]
13c342:  rets

;;;; batt_adapt_out_calc @ 13c344  callers: 13c16c 13c172 13c178 13c17e 13c20e
13c344:  mov r12,#0x21d4
13c348:  mov r13,#0x5dac
13c34c:  movbz r14,0xe76c
13c350:  calls 0x13e65a
13c354:  movb 0xe2ad,RL4
13c358:  rets

;;;; load_lowflag_init @ 13c35a  callers: 12c516
13c35a:  movbz r12,0xe29a
13c35e:  movbz r4,0xe7f8
13c362:  mov r13,#0xff
13c366:  sub r13,r4
13c368:  calls 0x13f590
13c36c:  mov [-r0],r4
13c36e:  mov r12,#0x21e6
13c372:  mov r13,#0x5dad
13c376:  movbz r14,0xe194
13c37a:  calls 0x13e65a
13c37e:  mov r5,[r0+]
13c380:  cmpb RL5,RL4
13c382:  jmpr cc_ULE,0x13c388
13c384:  bclr 0xfd6e.0xd
13c386:  jmpr cc_UC,0x13c38a
13c388:  bset 0xfd6e.0xd
13c38a:  calls 0x12ffc2
13c38e:  rets

;;;; load_lowflag_update @ 13c390  callers: 1393f4
13c390:  mov [-r0],r6
13c392:  movbz r12,0xe29a
13c396:  movbz r4,0xe7f8
13c39a:  mov r13,#0xff
13c39e:  sub r13,r4
13c3a0:  calls 0x13f590
13c3a4:  movb RL6,RL4
13c3a6:  mov r12,#0x21e6
13c3aa:  mov r13,#0x5dad
13c3ae:  movbz r14,0xe194
13c3b2:  calls 0x13e65a
13c3b6:  cmpb RL6,RL4
13c3b8:  jmpr cc_ULE,0x13c3be
13c3ba:  bclr 0xfd6e.0xd
13c3bc:  jmpr cc_UC,0x13c3d4
13c3be:  mov r12,#0x21f7
13c3c2:  mov r13,#0x5dad
13c3c6:  movbz r14,0xe194
13c3ca:  calls 0x13e65a
13c3ce:  cmpb RL6,RL4
13c3d0:  jmpr cc_NC,0x13c3d4
13c3d2:  bset 0xfd6e.0xd
13c3d4:  calls 0x12ffc2
13c3d8:  mov r6,[r0+]
13c3da:  rets

;;;; vss_network_init @ 13c3dc  callers: 12c516
13c3dc:  movb 0xe2b0,0xff1e
13c3e0:  movb 0xe2b7,0xff1e
13c3e4:  bmov 0xfd76.0x1,0xfdd6.0x1
13c3e8:  movbz r4,0x13e
13c3ec:  and r4,#0x40
13c3f0:  jmpr cc_EQ,0x13c3f6
13c3f2:  calls 0x1192cc
13c3f6:  rets

;;;; vss_gear_reset @ 13c3f8  callers: 12c5e8
13c3f8:  movb 0xe2b1,0xff1c
13c3fc:  movb RL4,0x221d
13c400:  movb 0xe2b8,RL4
13c404:  bclr 0xfd4c.0x2
13c406:  movb 0xe2b9,0xff1c
13c40a:  bclr 0xfd4c.0x1
13c40c:  movbz r4,0x13e
13c410:  and r4,#0x40
13c414:  jmpr cc_EQ,0x13c43a
13c416:  movb 0xe2bb,0xff1e
13c41a:  movb 0xe2bc,0xff1e
13c41e:  movb 0xe2bd,0xff1e
13c422:  mov r4,#0xff00
13c426:  mov 0xe5a0,r4
13c42a:  mov r5,#0xff00
13c42e:  mov 0xe5a2,r5
13c432:  mov r2,#0xff00
13c436:  mov 0xe5a4,r2
13c43a:  rets

;;;; vss_state_reset @ 13c43c  callers: 12c3ca
13c43c:  bclr 0xfd4a.0xd
13c43e:  movb 0xe2b5,0xff1c
13c442:  movb 0xe2b3,0xff1c
13c446:  movb 0xe2b6,0xff1c
13c44a:  bclr 0xfd4a.0xf
13c44c:  bclr 0xfd4c.0x0
13c44e:  bclr 0xfd4a.0xe
13c450:  movb 0xe2b4,0xff1c
13c454:  movb 0xe2b9,0xff1c
13c458:  bclr 0xfd4c.0x1
13c45a:  bclr 0xfd4c.0x2
13c45c:  bclr 0xfd4c.0x3
13c45e:  movb 0xf6f8,0xff1c
13c462:  movbz r4,0x13e
13c466:  and r4,#0x40
13c46a:  jmpr cc_EQ,0x13c490
13c46c:  movb 0xe2bb,0xff1e
13c470:  movb 0xe2bc,0xff1e
13c474:  movb 0xe2bd,0xff1e
13c478:  mov r4,#0xff00
13c47c:  mov 0xe5a0,r4
13c480:  mov r5,#0xff00
13c484:  mov 0xe5a2,r5
13c488:  mov r2,#0xff00
13c48c:  mov 0xe5a4,r2
13c490:  rets

;;;; vss_clear_fd4c_2 @ 13c492  callers: 12c4ac
13c492:  bclr 0xfd4c.0x2
13c494:  rets

;;;; vss_speed_flags_reset @ 13c496  callers: 138da6
13c496:  bclr 0xfdd6.0x0
13c498:  bclr 0xfdd6.0x1
13c49a:  bclr 0xfd76.0x1
13c49c:  rets

;;;; vss_pulse_monitor @ 13c49e  callers: 139276
13c49e:  mov [-r0],r6
13c4a0:  movb RL4,0x13e
13c4a4:  andb RL4,#0x40
13c4a8:  jmpr cc_NE,0x13c554
13c4aa:  movb RL6,0xf6f9
13c4ae:  cmpb RL6,0xe2ba
13c4b2:  jmpr cc_EQ,0x13c50c
13c4b4:  bclr 0xfd4c.0x1
13c4b6:  movb 0xe2b9,0xff1c
13c4ba:  jb 0xfd4a.0xb,0x13c4f8
13c4be:  jb 0xfd8c.0x7,0x13c4f8
13c4c2:  jb 0xfd06.0xa,0x13c4f8
13c4c6:  movb 0xe2b2,0xff1c
13c4ca:  movb 0xf6f8,0xff1c
13c4ce:  bclr 0xfd4c.0x3
13c4d0:  movbz r4,0xe2ba
13c4d4:  movbz r5,RL6
13c4d6:  sub r5,r4
13c4d8:  cmp r5,#0x1
13c4da:  jmpr cc_EQ,0x13c4ea
13c4dc:  cmpb RL6,#0x0
13c4de:  jmpr cc_NE,0x13c550
13c4e0:  movbz r4,0xe2ba
13c4e4:  cmp r4,#0xff
13c4e8:  jmpr cc_NE,0x13c550
13c4ea:  jnb 0xffc0.0x6,0x13c550
13c4ee:  movb RL4,#0x1
13c4f0:  movb 0xe2b9,RL4
13c4f4:  bset 0xfd4c.0x1
13c4f6:  jmpr cc_UC,0x13c550
13c4f8:  bset 0xfd4c.0x2
13c4fa:  movb RL4,0x221b
13c4fe:  movb 0xe049,RL4
13c502:  bset 0xfd4c.0x3
13c504:  jb 0xfd8c.0x7,0x13c550
13c508:  bset 0xfd4a.0xb
13c50a:  jmpr cc_UC,0x13c550
13c50c:  jnb 0xfd4c.0x1,0x13c54c
13c510:  jnb 0xffc0.0x6,0x13c544
13c514:  subb 0xe2b9,0xff1e
13c518:  movb RL4,0xe2b9
13c51c:  cmpb RL4,#0x2
13c51e:  jmpr cc_NE,0x13c550
13c520:  bclr 0xfd4c.0x1
13c522:  movb 0xe2b9,0xff1c
13c526:  jb 0xfd4c.0x2,0x13c52e
13c52a:  bset 0xfd4c.0x2
13c52c:  jmpr cc_UC,0x13c550
13c52e:  jb 0xfd8c.0x7,0x13c550
13c532:  bset 0xfd4a.0xb
13c534:  movb RL4,0x221b
13c538:  movb 0xe049,RL4
13c53c:  movb 0xf6f8,0xff1c
13c540:  bset 0xfd4c.0x3
13c542:  jmpr cc_UC,0x13c550
13c544:  bclr 0xfd4c.0x1
13c546:  movb 0xe2b9,0xff1c
13c54a:  jmpr cc_UC,0x13c550
13c54c:  movb 0xe2b9,0xff1c
13c550:  movb 0xe2ba,RL6
13c554:  movbz r4,0x137
13c558:  and r4,#0x80
13c55c:  jmpr cc_EQ,0x13c590
13c55e:  bmov 0xfd68.0x1,0xfdb8.0x5
13c562:  jmpr cc_NN,0x13c57a
13c564:  movb RL4,0xe2b0
13c568:  cmpb RL4,0x2233
13c56c:  jmpr cc_UGT,0x13c572
13c56e:  jnb 0xfd8c.0x7,0x13c57a
13c572:  bset 0xfd4a.0xc
13c574:  bset 0xfdd6.0x1
13c576:  bset 0xfd76.0x1
13c578:  jmpr cc_UC,0x13c592
13c57a:  jb 0xfd68.0x1,0x13c582
13c57e:  bclr 0xfd4a.0xc
13c580:  jmpr cc_UC,0x13c592
13c582:  movb RL4,0xe2b0
13c586:  cmpb RL4,0x2234
13c58a:  jmpr cc_UGT,0x13c592
13c58c:  bclr 0xfd4a.0xc
13c58e:  jmpr cc_UC,0x13c592
13c590:  bclr 0xfd4a.0xc
13c592:  mov r6,[r0+]
13c594:  rets

;;;; vss_gear_task @ 13c596  callers: 1394d8
13c596:  movb RL4,0x13e
13c59a:  andb RL4,#0x40
13c59e:  jmpr cc_NE,0x13c5a4
13c5a0:  calls 0x13c884
13c5a4:  calls 0x13ca06
13c5a8:  rets

;;;; vss_nv_ratio @ 13c5aa  callers: 12a98c
13c5aa:  mov [-r0],r9
13c5ac:  mov [-r0],r8
13c5ae:  mov [-r0],r7
13c5b0:  movb RL4,0xe2af
13c5b4:  cmpb RL4,#0x0
13c5b6:  jmpr cc_ULE,0x13c5bc
13c5b8:  bset 0xfd4a.0xb
13c5ba:  jmpr cc_UC,0x13c5be
13c5bc:  bclr 0xfd4a.0xb
13c5be:  jnb 0xfd8c.0x7,0x13c5c6
13c5c2:  jmpa cc_UC,0x13c738
13c5c6:  jb 0xfd4a.0xb,0x13c5ce
13c5ca:  jmpa cc_UC,0x13c738
13c5ce:  mov r4,0xe468
13c5d2:  movbz r2,0x2235
13c5d6:  mulu r4,r2
13c5d8:  mov r5,0xfe0c
13c5dc:  mov r4,0xfe0e
13c5e0:  mov r10,0xf7be
13c5e4:  mov r11,#0x0
13c5e6:  sub r4,r10
13c5e8:  subc r5,r11
13c5ea:  jmpr cc_NC,0x13c5f2
13c5ec:  movb 0xe2bb,0xff1c
13c5f0:  jmpr cc_UC,0x13c620
13c5f2:  mov r12,0xe468
13c5f6:  movbz r4,0x2235
13c5fa:  mulu r12,r4
13c5fc:  mov r13,0xfe0c
13c600:  mov r12,0xfe0e
13c604:  mov r14,0xf7be
13c608:  calls 0x13f5a8
13c60c:  mov r7,r4
13c60e:  cmp r7,#0xff
13c612:  jmpr cc_ULE,0x13c61a
13c614:  movb 0xe2bb,0xff1e
13c618:  jmpr cc_UC,0x13c620
13c61a:  mov r4,r7
13c61c:  movb 0xe2bb,RL4
13c620:  mov r4,0xe5a2
13c624:  mov 0xe5a4,r4
13c628:  mov r5,0xe5a0
13c62c:  mov 0xe5a2,r5
13c630:  mov r2,0x348c
13c634:  movbz r1,0xe2bd
13c638:  mulu r2,r1
13c63a:  mov r3,0xfe0c
13c63e:  mov 0xe5a6,0xfe0e
13c642:  mov 0xe5a8,r3
13c646:  mov r1,0x348e
13c64a:  mov r4,r1
13c64c:  mov r2,0xe5a2
13c650:  mulu r4,r2
13c652:  mov r5,0xfe0c
13c656:  mov 0xe5aa,0xfe0e
13c65a:  mov r4,0xfe0e
13c65e:  mov 0xe5ac,r5
13c662:  mov r2,0x3490
13c666:  mov r1,0xe5a4
13c66a:  mulu r2,r1
13c66c:  mov r3,0xfe0c
13c670:  mov r2,0xfe0e
13c674:  shr r2,#0x1
13c676:  bmov r2.0xf,r3.0x0
13c67a:  shr r3,#0x1
13c67c:  mov 0xe5ae,r2
13c680:  mov 0xe5b0,r3
13c684:  sub r4,0xe5ae
13c688:  subc r5,0xe5b0
13c68c:  jmpr cc_C,0x13c6bc
13c68e:  mov r8,0xe5aa
13c692:  mov r9,0xe5ac
13c696:  sub r8,0xe5ae
13c69a:  subc r9,0xe5b0
13c69e:  mov r4,r9
13c6a0:  shr r8,#0x7
13c6a2:  shr r9,#0x7
13c6a4:  shl r4,#0x9
13c6a6:  or r8,r4
13c6a8:  add r8,0xe5a6
13c6ac:  addc r9,0xe5a8
13c6b0:  mov r4,r9
13c6b2:  shr r8,#0x8
13c6b4:  shr r9,#0x8
13c6b6:  shl r4,#0x8
13c6b8:  or r8,r4
13c6ba:  jmpr cc_UC,0x13c6f4
13c6bc:  mov r4,0xe5ae
13c6c0:  mov r5,0xe5b0
13c6c4:  sub r4,0xe5aa
13c6c8:  subc r5,0xe5ac
13c6cc:  mov r2,r5
13c6ce:  shr r4,#0x7
13c6d0:  shr r5,#0x7
13c6d2:  shl r2,#0x9
13c6d4:  or r4,r2
13c6d6:  mov r10,r4
13c6d8:  mov r11,r5
13c6da:  mov r4,0xe5a6
13c6de:  mov r5,0xe5a8
13c6e2:  sub r4,r10
13c6e4:  subc r5,r11
13c6e6:  mov r10,#0x100
13c6ea:  mov r11,#0x0
13c6ec:  calls 0x13ed94
13c6f0:  mov r8,r4
13c6f2:  mov r9,r5
13c6f4:  cmp r9,#0x0
13c6f6:  jmpr cc_SLT,0x13c718
13c6f8:  jmpr cc_SGT,0x13c6fe
13c6fa:  cmp r8,#0x0
13c6fc:  jmpr cc_ULE,0x13c718
13c6fe:  cmp r9,#0x0
13c700:  jmpr cc_SLT,0x13c710
13c702:  jmpr cc_SGT,0x13c70a
13c704:  cmp r8,#0xffff
13c708:  jmpr cc_ULE,0x13c710
13c70a:  mov 0xe5a0,0xff1e
13c70e:  jmpr cc_UC,0x13c71c
13c710:  mov r4,r8
13c712:  mov 0xe5a0,r4
13c716:  jmpr cc_UC,0x13c71c
13c718:  mov 0xe5a0,0xff1c
13c71c:  mov r4,0xe5a0
13c720:  shr r4,#0x8
13c722:  movb 0xe2b0,RL4
13c726:  movb RL5,0xe2bc
13c72a:  movb 0xe2bd,RL5
13c72e:  movb RL3,0xe2bb
13c732:  movb 0xe2bc,RL3
13c736:  jmpr cc_UC,0x13c73c
13c738:  movb 0xe2b0,0xff1e
13c73c:  mov r7,[r0+]
13c73e:  mov r8,[r0+]
13c740:  mov r9,[r0+]
13c742:  rets

;;;; vss_plausibility @ 13c744  callers: 13951c
13c744:  mov [-r0],r9
13c746:  movb RL4,0x13e
13c74a:  andb RL4,#0x40
13c74e:  jmpa cc_NE,0x13c880
13c752:  bclr r9.0x0
13c754:  movb RL4,0x220a
13c758:  cmpb RL4,0xe194
13c75c:  jmpr cc_NC,0x13c7ae
13c75e:  movb RL5,0xe194
13c762:  cmpb RL5,0x220b
13c766:  jmpr cc_NC,0x13c7ae
13c768:  movb RL3,0xe29a
13c76c:  cmpb RL3,0x220c
13c770:  jmpr cc_ULE,0x13c7ae
13c772:  movbz r12,RL3
13c774:  mov r13,0xe458
13c778:  shr r13,#0x8
13c77a:  calls 0x13f34c
13c77e:  cmpb RL4,0x220d
13c782:  jmpr cc_NC,0x13c7ae
13c784:  jb 0xfd8c.0xd,0x13c7ae
13c788:  jb 0xfd8c.0xc,0x13c7ae
13c78c:  movb RL4,0xe2b2
13c790:  cmpb RL4,0x220e
13c794:  jmpr cc_NC,0x13c7aa
13c796:  mov r12,#0xe2b5
13c79a:  movbz r13,0x220f
13c79e:  calls 0x13cb04
13c7a2:  cmpb RL4,#0x0
13c7a4:  jmpr cc_EQ,0x13c7b2
13c7a6:  bset 0xfd4a.0xf
13c7a8:  jmpr cc_UC,0x13c7b2
13c7aa:  bset r9.0x0
13c7ac:  jmpr cc_UC,0x13c7b2
13c7ae:  movb 0xe2b5,0xff1c
13c7b2:  jb 0xfd8c.0xc,0x13c80c
13c7b6:  jnb 0xfd68.0x5,0x13c80c
13c7ba:  jb 0xfd8c.0xd,0x13c80c
13c7be:  jb 0xfd68.0x0,0x13c80c
13c7c2:  movbz r12,0xe29d
13c7c6:  movbz r13,0xe7f8
13c7ca:  calls 0x13f25e
13c7ce:  mov [-r0],r4
13c7d0:  mov r12,#0x2212
13c7d4:  mov r13,#0x5dac
13c7d8:  movbz r14,0xe194
13c7dc:  calls 0x13e65a
13c7e0:  mov r5,[r0+]
13c7e2:  cmpb RL5,RL4
13c7e4:  jmpr cc_NC,0x13c80c
13c7e6:  movb RL4,0xe2b2
13c7ea:  jmpr cc_NE,0x13c808
13c7ec:  movb RL5,0xe29d
13c7f0:  cmpb RL5,#0x0
13c7f2:  jmpr cc_ULE,0x13c810
13c7f4:  mov r12,#0xe2b6
13c7f8:  movbz r13,0x2210
13c7fc:  calls 0x13cb04
13c800:  cmpb RL4,#0x0
13c802:  jmpr cc_EQ,0x13c810
13c804:  bset 0xfd4c.0x0
13c806:  jmpr cc_UC,0x13c810
13c808:  bset r9.0x0
13c80a:  jmpr cc_UC,0x13c810
13c80c:  movb 0xe2b6,0xff1c
13c810:  jnb r9.0x0,0x13c83e
13c814:  jnb 0xfd4a.0xe,0x13c836
13c818:  bclr 0xfd4a.0xe
13c81a:  bclr 0xfd4a.0xd
13c81c:  mov r12,#0x0
13c81e:  mov r13,#0x8
13c822:  mov r14,#0x0
13c824:  calls 0x129daa
13c828:  bset 0xfd4a.0xb
13c82a:  movb RL4,0xe2b2
13c82e:  movb 0xe2af,RL4
13c832:  bclr 0xfd4a.0xf
13c834:  bclr 0xfd4c.0x0
13c836:  movb 0xe2b5,0xff1c
13c83a:  movb 0xe2b6,0xff1c
13c83e:  movb RL4,0xe049
13c842:  jmpr cc_NE,0x13c862
13c844:  movb 0xe2b2,0xff1c
13c848:  movb 0xe2af,0xff1c
13c84c:  movb 0xe2b0,0xff1e
13c850:  bclr 0xfd4a.0xb
13c852:  movb 0xf6f8,0xff1c
13c856:  movb 0xf6f9,0xff1c
13c85a:  movb 0xe2ba,0xff1c
13c85e:  bclr 0xfd4c.0x3
13c860:  jmpr cc_UC,0x13c870
13c862:  jnb 0xfd8c.0x7,0x13c870
13c866:  movb 0xe2af,0xff1c
13c86a:  movb 0xe2b0,0xff1e
13c86e:  bclr 0xfd4a.0xb
13c870:  movb RL4,0xe2af
13c874:  cmpb RL4,0x221c
13c878:  jmpr cc_ULE,0x13c87c
13c87a:  bset 0xfdd6.0x0
13c87c:  bmov 0xfd76.0x7,0xfdd6.0x0
13c880:  mov r9,[r0+]
13c882:  rets

;;;; vss_speed_calc @ 13c884  callers: 13c596
13c884:  mov [-r0],r9
13c886:  mov [-r0],r8
13c888:  mov [-r0],r6
13c88a:  movb RL4,0xe02d
13c88e:  jmpa cc_NE,0x13c99e
13c892:  calls 0x1192c6
13c896:  movb RL4,0xf6f8
13c89a:  cmpb RL4,#0x8
13c89e:  jmpa cc_ULE,0x13c99e
13c8a2:  jb 0xfd4c.0x3,0x13c8aa
13c8a6:  jmpa cc_UC,0x13c99e
13c8aa:  mov r4,0xf8ce
13c8ae:  cmp r4,0x3488
13c8b2:  jmpr cc_NC,0x13c8f6
13c8b4:  movb RL4,0xe2b3
13c8b8:  cmpb RL4,0x2208
13c8bc:  jmpr cc_C,0x13c8f0
13c8be:  calls 0x1192cc
13c8c2:  jb 0xfd8c.0x7,0x13c8ca
13c8c6:  movb 0xe2b2,0xff1c
13c8ca:  mov r12,#0x1
13c8cc:  mov r13,#0x8
13c8d0:  mov r14,#0x0
13c8d2:  calls 0x129daa
13c8d6:  movb RL4,0x2211
13c8da:  movb 0xe02d,RL4
13c8de:  bset 0xfd4a.0xd
13c8e0:  bclr 0xfd4a.0xe
13c8e2:  movb 0xe2af,0xff1c
13c8e6:  bclr 0xfd4a.0xb
13c8e8:  movb 0xe2b0,0xff1e
13c8ec:  bclr 0xfd4c.0x3
13c8ee:  jmpr cc_UC,0x13c99a
13c8f0:  subb 0xe2b3,0xff1e
13c8f4:  jmpr cc_UC,0x13c99a
13c8f6:  bclr r9.0x0
13c8f8:  jb 0xfd8c.0x7,0x13c900
13c8fc:  jnb 0xfd4a.0xd,0x13c904
13c900:  jnb 0xfd4a.0xe,0x13c90c
13c904:  movb 0xe2b4,0xff1c
13c908:  bset r9.0x0
13c90a:  jmpr cc_UC,0x13c920
13c90c:  subb 0xe2b4,0xff1e
13c910:  movb RL4,0xe2b4
13c914:  cmpb RL4,#0x2
13c916:  jmpr cc_NE,0x13c920
13c918:  movb 0xe2b4,0xff1c
13c91c:  bset 0xfd4a.0xe
13c91e:  bset r9.0x0
13c920:  jnb r9.0x0,0x13c996
13c924:  mov r4,0xf8ce
13c928:  mov r10,r4
13c92a:  mov r4,0x348a
13c92e:  mov r5,#0x0
13c930:  mov r2,r10
13c932:  mov r10,#0x0
13c934:  mov r11,#0x1
13c936:  calls 0x13ed74
13c93a:  mov 0xfe0c,r5
13c93e:  mov 0xfe0e,r4
13c942:  divlu r2
13c944:  mov r2,0xfe0e
13c948:  shr r2,#0x8
13c94a:  movb 0xe2b2,RL2
13c94e:  jb 0xfd8c.0x7,0x13c99a
13c952:  mov r4,0xf8ce
13c956:  movbz r2,0x2209
13c95a:  mulu r4,r2
13c95c:  mov r5,0xfe0c
13c960:  mov r4,0xfe0e
13c964:  movb RL4,RH4
13c966:  movb RH4,RL5
13c968:  shr r5,#0x8
13c96a:  mov r8,r4
13c96c:  mov r4,0xf8d0
13c970:  mov r10,r4
13c972:  mov r4,r8
13c974:  mov r5,#0x0
13c976:  mov r2,r10
13c978:  mov r10,#0x0
13c97a:  mov r11,#0x1
13c97c:  calls 0x13ed74
13c980:  mov 0xfe0c,r5
13c984:  mov 0xfe0e,r4
13c988:  divlu r2
13c98a:  mov r2,0xfe0e
13c98e:  shr r2,#0x8
13c990:  movb 0xe2b0,RL2
13c994:  jmpr cc_UC,0x13c99a
13c996:  movb 0xe2b2,0xff1c
13c99a:  movb 0xf6f8,0xff1c
13c99e:  jb 0xfd8c.0x7,0x13c9fa
13c9a2:  mov r12,#0x222a
13c9a6:  mov r13,#0x5dac
13c9aa:  movbz r14,0xe2af
13c9ae:  calls 0x13e65a
13c9b2:  movbz r8,RL4
13c9b4:  movbz r12,0xe2af
13c9b8:  movbz r13,0xe2b2
13c9bc:  calls 0x13f34c
13c9c0:  mov r6,r8
13c9c2:  cmpb RL4,RL6
13c9c4:  jmpr cc_ULE,0x13c9f0
13c9c6:  movb RL4,0xe2b2
13c9ca:  cmpb RL4,0xe2af
13c9ce:  jmpr cc_ULE,0x13c9e0
13c9d0:  movbz r12,0xe2af
13c9d4:  movbz r13,RL6
13c9d6:  calls 0x13f25e
13c9da:  movb 0xe2af,RL4
13c9de:  jmpr cc_UC,0x13c9fe
13c9e0:  movbz r12,0xe2af
13c9e4:  movbz r13,RL6
13c9e6:  calls 0x13f36c
13c9ea:  movb 0xe2af,RL4
13c9ee:  jmpr cc_UC,0x13c9fe
13c9f0:  movb RL4,0xe2b2
13c9f4:  movb 0xe2af,RL4
13c9f8:  jmpr cc_UC,0x13c9fe
13c9fa:  movb 0xe2af,0xff1c
13c9fe:  mov r6,[r0+]
13ca00:  mov r8,[r0+]
13ca02:  mov r9,[r0+]
13ca04:  rets

;;;; vss_gear_detect @ 13ca06  callers: 13c596
13ca06:  mov [-r0],r9
13ca08:  mov [-r0],r8
13ca0a:  mov [-r0],r7
13ca0c:  mov [-r0],r6
13ca0e:  movb RL4,0xe2b0
13ca12:  cmpb RL4,0x2223
13ca16:  jmpr cc_ULE,0x13ca22
13ca18:  movb RL6,0x2222
13ca1c:  movb RL7,0x2220
13ca20:  jmpr cc_UC,0x13ca2a
13ca22:  movb RL6,0x2221
13ca26:  movb RL7,0x221f
13ca2a:  movb RL4,0xe2b0
13ca2e:  cmpb RL4,#0xff
13ca32:  jmpr cc_EQ,0x13cae6
13ca34:  movbz r12,0xe2b7
13ca38:  movbz r13,RL4
13ca3a:  calls 0x13f34c
13ca3e:  cmpb RL4,RL6
13ca40:  jmpr cc_UGT,0x13cae6
13ca42:  movb RL4,0xe2b1
13ca46:  jmpr cc_NE,0x13cafa
13ca48:  movbz r4,0xe13e
13ca4c:  movbz r5,0x221e
13ca50:  add r4,r5
13ca52:  movbz r5,0xe194
13ca56:  cmp r5,r4
13ca58:  jmpr cc_ULE,0x13cad4
13ca5a:  movb RL4,0xe2b8
13ca5e:  jmpr cc_EQ,0x13ca68
13ca60:  subb RL4,#0x1
13ca62:  movb 0xe2b8,RL4
13ca66:  jmpr cc_UC,0x13cafa
13ca68:  movb RL6,#0x0
13ca6a:  mov r8,#0x0
13ca6c:  movbz r12,0xe2b0
13ca70:  movbz r13,RL7
13ca72:  calls 0x13f25e
13ca76:  mov r9,r4
13ca78:  movbz r12,0xe2b0
13ca7c:  movbz r13,RL7
13ca7e:  calls 0x13f36c
13ca82:  movb RL7,RL4
13ca84:  jmpr cc_UC,0x13cabc
13ca86:  movb 0xe2f9,RL6
13ca8a:  mov r1,#0x2224
13ca8e:  movbz r4,RL6
13ca90:  add r1,r4
13ca92:  cmpb RL7,[r1]
13ca94:  jmpr cc_UGT,0x13caba
13ca96:  movb RL4,[r1]
13ca98:  mov r5,r9
13ca9a:  cmpb RL4,RL5
13ca9c:  jmpr cc_UGT,0x13caba
13ca9e:  movb RL4,0xe2b0
13caa2:  movb 0xe2b7,RL4
13caa6:  mov r8,#0x1
13caa8:  cmpb RL6,#0x0
13caaa:  jmpr cc_NE,0x13cab4
13caac:  movb RL5,#0x6
13caae:  movb 0xe2b1,RL5
13cab2:  jmpr cc_UC,0x13cabc
13cab4:  movb 0xe2b1,RL6
13cab8:  jmpr cc_UC,0x13cabc
13caba:  addb RL6,#0x1
13cabc:  cmpb RL6,#0x6
13cabe:  jmpr cc_NC,0x13cac6
13cac0:  mov r4,r8
13cac2:  cmpb RL4,#0x0
13cac4:  jmpr cc_EQ,0x13ca86
13cac6:  cmpb RL6,#0x6
13cac8:  jmpr cc_NE,0x13cafa
13caca:  movb RL4,0x221d
13cace:  movb 0xe2b8,RL4
13cad2:  jmpr cc_UC,0x13cafa
13cad4:  movb RL4,0xe2b0
13cad8:  movb 0xe2b7,RL4
13cadc:  movb RL5,0x221d
13cae0:  movb 0xe2b8,RL5
13cae4:  jmpr cc_UC,0x13cafa
13cae6:  movb RL4,0xe2b0
13caea:  movb 0xe2b7,RL4
13caee:  movb RL5,0x221d
13caf2:  movb 0xe2b8,RL5
13caf6:  movb 0xe2b1,0xff1c
13cafa:  mov r6,[r0+]
13cafc:  mov r7,[r0+]
13cafe:  mov r8,[r0+]
13cb00:  mov r9,[r0+]
13cb02:  rets

;;;; vss_plaus_counter_inc @ 13cb04  callers: 13c744
13cb04:  mov [-r0],r13
13cb06:  mov [-r0],r9
13cb08:  mov r9,r12
13cb0a:  movb RL4,[r9]
13cb0c:  addb RL4,#0x1
13cb0e:  movb [r9],RL4
13cb10:  movb RL4,[r9]
13cb12:  mov r5,r13
13cb14:  cmpb RL4,RL5
13cb16:  jmpr cc_C,0x13cb34
13cb18:  jb 0xfd8c.0x7,0x13cb20
13cb1c:  movb 0xe2b2,0xff1c
13cb20:  mov r12,#0x1
13cb22:  mov r13,#0x8
13cb26:  mov r14,#0x0
13cb28:  calls 0x129daa
13cb2c:  movb RL4,#0x0
13cb2e:  movb [r9],RL4
13cb30:  movb RL4,#0x1
13cb32:  jmpr cc_UC,0x13cb36
13cb34:  movb RL4,#0x0
13cb36:  mov r9,[r0+]
13cb38:  add r0,#0x2
13cb3a:  rets

;;;; out_altmode_p73 @ 13cb3c  callers: 13ccb0 13cb80
13cb3c:  movb RL4,0x13e
13cb40:  andb RL4,#0x80
13cb44:  jmpr cc_NE,0x13cb62
13cb46:  jb 0xfd32.0xd,0x13cb6c
13cb4a:  jnb 0xfd6e.0xb,0x13cb58
13cb4e:  bclr 0xfd5a.0xa
13cb50:  jb 0xfd5a.0x9,0x13cb6c
13cb54:  bclr 0xffd0.0x3
13cb56:  rets
13cb58:  bset 0xfd5a.0xa
13cb5a:  jb 0xfd5a.0x9,0x13cb6c
13cb5e:  bset 0xffd0.0x3
13cb60:  rets
13cb62:  mov r4,#0x40
13cb66:  or 0xf900,r4
13cb6a:  bset 0xfd8a.0x8
13cb6c:  rets

;;;; ign_altmode_reset_trampoline1 @ 13cb6e  callers: 12c516
13cb6e:  calls 0x13ccb0
13cb72:  rets

;;;; ign_altmode_reset_trampoline2 @ 13cb74  callers: 12c3ca
13cb74:  calls 0x13ccb0
13cb78:  rets

;;;; ign_altmode_reset_trampoline3 @ 13cb7a  callers: 12c5e8
13cb7a:  calls 0x13ccb0
13cb7e:  rets

;;;; ign_altmode_switch @ 13cb80  callers: 139484
13cb80:  mov [-r0],r7
13cb82:  mov [-r0],r6
13cb84:  movbz r4,0x13b
13cb88:  and r4,#0x1
13cb8a:  jmpa cc_EQ,0x13cc88
13cb8e:  mov r12,#0xff
13cb92:  movbz r13,0xe7f8
13cb96:  calls 0x13f36c
13cb9a:  movbz r13,RL4
13cb9c:  movbz r12,0xe29a
13cba0:  calls 0x13f590
13cba4:  movb RL7,RL4
13cba6:  movb 0xe2fa,RL7
13cbaa:  mov r12,#0x5dc5
13cbae:  movbz r13,RL7
13cbb0:  calls 0x13eff4
13cbb4:  mov r12,#0x3494
13cbb8:  mov r13,0xe46e
13cbbc:  calls 0x13f048
13cbc0:  mov r12,#0x2241
13cbc4:  calls 0x13f0cc
13cbc8:  movb RL6,RL4
13cbca:  jb 0xfd4c.0x7,0x13cbfa
13cbce:  jnb 0xfd1c.0x0,0x13cc20
13cbd2:  movb RL4,0xe253
13cbd6:  cmpb RL4,0x2236
13cbda:  jmpr cc_ULE,0x13cc20
13cbdc:  jb 0xfd4a.0xc,0x13cc20
13cbe0:  mov r4,0xe596
13cbe4:  cmp r4,0x3492
13cbe8:  jmpr cc_ULE,0x13cc20
13cbea:  cmpb RL6,0x223d
13cbee:  jmpr cc_ULE,0x13cc20
13cbf0:  bset 0xfd4c.0x7
13cbf2:  bset 0xfd4c.0x6
13cbf4:  movb 0xe2be,0xff1c
13cbf8:  jmpr cc_UC,0x13cc20
13cbfa:  movb RL4,0xe253
13cbfe:  cmpb RL4,0x2236
13cc02:  jmpr cc_C,0x13cc18
13cc04:  mov r4,0xe596
13cc08:  cmp r4,0x3492
13cc0c:  jmpr cc_C,0x13cc18
13cc0e:  jb 0xfd4a.0xc,0x13cc18
13cc12:  cmpb RL6,0x223e
13cc16:  jmpr cc_NC,0x13cc20
13cc18:  bclr 0xfd4c.0x7
13cc1a:  bset 0xfd4c.0x6
13cc1c:  movb 0xe2be,0xff1c
13cc20:  jb 0xfd4c.0x7,0x13cc56
13cc24:  movb RL4,0xe2be
13cc28:  cmpb RL4,0x2237
13cc2c:  jmpr cc_ULE,0x13cc30
13cc2e:  bclr 0xfd6e.0xb
13cc30:  movb RL4,0xe2be
13cc34:  cmpb RL4,0x2238
13cc38:  jmpr cc_ULE,0x13cc3c
13cc3a:  bclr 0xfd4c.0x4
13cc3c:  movb RL4,0xe2be
13cc40:  cmpb RL4,0x2239
13cc44:  jmpr cc_ULE,0x13cc48
13cc46:  bclr 0xfd4c.0x5
13cc48:  movb RL4,0xe2be
13cc4c:  cmpb RL4,0x223f
13cc50:  jmpr cc_ULE,0x13cc96
13cc52:  bclr 0xfd4c.0x6
13cc54:  jmpr cc_UC,0x13cc96
13cc56:  movb RL4,0xe2be
13cc5a:  cmpb RL4,0x223a
13cc5e:  jmpr cc_ULE,0x13cc62
13cc60:  bset 0xfd6e.0xb
13cc62:  movb RL4,0xe2be
13cc66:  cmpb RL4,0x223b
13cc6a:  jmpr cc_ULE,0x13cc6e
13cc6c:  bset 0xfd4c.0x4
13cc6e:  movb RL4,0xe2be
13cc72:  cmpb RL4,0x223c
13cc76:  jmpr cc_ULE,0x13cc7a
13cc78:  bset 0xfd4c.0x5
13cc7a:  movb RL4,0xe2be
13cc7e:  cmpb RL4,0x2240
13cc82:  jmpr cc_ULE,0x13cc96
13cc84:  bclr 0xfd4c.0x6
13cc86:  jmpr cc_UC,0x13cc96
13cc88:  bclr 0xfd4c.0x7
13cc8a:  movb 0xe2be,0xff1c
13cc8e:  bclr 0xfd6e.0xb
13cc90:  bclr 0xfd4c.0x5
13cc92:  bclr 0xfd4c.0x4
13cc94:  bclr 0xfd4c.0x6
13cc96:  calls 0x13cb3c
13cc9a:  mov r6,[r0+]
13cc9c:  mov r7,[r0+]
13cc9e:  rets

;;;; ign_altmode_timer_tick @ 13cca0  callers: 139148
13cca0:  movbz r12,0xe2be
13cca4:  mov r13,#0x1
13cca6:  calls 0x13f25e
13ccaa:  movb 0xe2be,RL4
13ccae:  rets

;;;; ign_altmode_reset @ 13ccb0  callers: 13cb7a 13cb6e 13cb74
13ccb0:  bclr 0xfd4c.0x7
13ccb2:  bclr 0xfd4c.0x4
13ccb4:  bclr 0xfd4c.0x5
13ccb6:  bclr 0xfd6e.0xb
13ccb8:  bclr 0xfd4c.0x6
13ccba:  movb 0xe2be,0xff1c
13ccbe:  calls 0x13cb3c
13ccc2:  rets

;;;; vss_aux_chan_enable @ 13ccc4  callers: 12c3ca
13ccc4:  movb RL4,0x13f
13ccc8:  andb RL4,#0x1
13ccca:  jmpr cc_EQ,0x13cce6
13cccc:  movb RL4,0xe2c6
13ccd0:  andb RL4,#0x2
13ccd2:  jmpr cc_NE,0x13cce6
13ccd4:  calls 0x13d332
13ccd8:  calls 0x11932a
13ccdc:  calls 0x1192f8
13cce0:  calls 0x11935e
13cce4:  jmpr cc_UC,0x13cd1e
13cce6:  movb RL4,#0xfb
13ccea:  andb 0xe2c6,RL4
13ccee:  movb RL4,0xe2c6
13ccf2:  movb RL5,0x13f
13ccf6:  andb RL5,#0x1
13ccf8:  jmpr cc_NE,0x13cd1e
13ccfa:  andb RL4,#0xbf
13ccfe:  movb 0xe2c6,RL4
13cd02:  calls 0x11932a
13cd06:  bclr 0xfdd6.0x3
13cd08:  calls 0x1192f8
13cd0c:  bclr 0xfdd6.0x2
13cd0e:  calls 0x11935e
13cd12:  movb RL4,#0xfd
13cd16:  andb 0xe2c6,RL4
13cd1a:  movb RL4,0xe2c6
13cd1e:  movbz r4,0xe2c6
13cd22:  and r4,#0x40
13cd26:  jmpr cc_EQ,0x13cd32
13cd28:  movb RL4,#0x20
13cd2c:  orb 0xe2c6,RL4
13cd30:  jmpr cc_UC,0x13cd3a
13cd32:  movb RL4,#0xdf
13cd36:  andb 0xe2c6,RL4
13cd3a:  jnb 0xfdd6.0x3,0x13cd48
13cd3e:  movb RL4,#0x10
13cd42:  orb 0xe2c6,RL4
13cd46:  jmpr cc_UC,0x13cd50
13cd48:  movb RL4,#0xef
13cd4c:  andb 0xe2c6,RL4
13cd50:  jnb 0xfdd6.0x2,0x13cd5e
13cd54:  movb RL4,#0x80
13cd58:  orb 0xe2c6,RL4
13cd5c:  jmpr cc_UC,0x13cd66
13cd5e:  movb RL4,#0x7f
13cd62:  andb 0xe2c6,RL4
13cd66:  rets

;;;; vss_aux_init @ 13cd68  callers: 12c516
13cd68:  mov [-r0],r6
13cd6a:  movb RL4,0xf6f7
13cd6e:  movb 0xe2c7,RL4
13cd72:  mov 0xe5b4,0xff1e
13cd76:  mov 0xe5b2,0xff1e
13cd7a:  mov 0xe5b6,0xff1c
13cd7e:  mov 0xe5b8,0xff1c
13cd82:  movb 0xe069,0xff1c
13cd86:  movb 0xe04a,0xff1c
13cd8a:  bclr 0xfd4c.0x9
13cd8c:  bclr 0xfd4c.0x8
13cd8e:  movbz r4,0xe2c6
13cd92:  and r4,#0x40
13cd96:  bmovn 0xff10.0x6,0xff10.0x3
13cd9a:  mov r4,#0x0
13cd9c:  bmov r4.0x0,0xff10.0x6
13cda0:  shl r4,#0x2
13cda2:  movb RL6,RL4
13cda4:  mov r4,#0x0
13cda6:  bmov r4.0x0,0xfdd6.0x3
13cdaa:  shl r4,#0x1
13cdac:  orb RL6,RL4
13cdae:  movb RL4,#0x0
13cdb0:  bmov r4.0x0,0xfdd6.0x2
13cdb4:  orb RL6,RL4
13cdb6:  calls 0x1192f8
13cdba:  calls 0x11932a
13cdbe:  calls 0x11935e
13cdc2:  cmpb RL6,#0x1
13cdc4:  jmpr cc_EQ,0x13cdd0
13cdc6:  cmpb RL6,#0x2
13cdc8:  jmpr cc_EQ,0x13cdd6
13cdca:  cmpb RL6,#0x4
13cdcc:  jmpr cc_EQ,0x13cddc
13cdce:  jmpr cc_UC,0x13cde2
13cdd0:  calls 0x119334
13cdd4:  jmpr cc_UC,0x13cdf4
13cdd6:  calls 0x1192d0
13cdda:  jmpr cc_UC,0x13cdf4
13cddc:  calls 0x119300
13cde0:  jmpr cc_UC,0x13cdf4
13cde2:  movb RL6,#0x0
13cde4:  movb RL4,#0xbf
13cde8:  andb 0xe2c6,RL4
13cdec:  movb RL4,0xe2c6
13cdf0:  bclr 0xfdd6.0x3
13cdf2:  bclr 0xfdd6.0x2
13cdf4:  cmpb RL6,#0x0
13cdf6:  jmpr cc_EQ,0x13ce04
13cdf8:  movb RL4,#0x2
13cdfa:  orb 0xe2c6,RL4
13cdfe:  movb RL4,0xe2c6
13ce02:  jmpr cc_UC,0x13ce10
13ce04:  movb RL4,#0xfd
13ce08:  andb 0xe2c6,RL4
13ce0c:  movb RL4,0xe2c6
13ce10:  movbz r4,0xe2c6
13ce14:  and r4,#0x40
13ce18:  jmpr cc_EQ,0x13ce24
13ce1a:  movb RL4,#0x20
13ce1e:  orb 0xe2c6,RL4
13ce22:  jmpr cc_UC,0x13ce2c
13ce24:  movb RL4,#0xdf
13ce28:  andb 0xe2c6,RL4
13ce2c:  jnb 0xfdd6.0x3,0x13ce3a
13ce30:  movb RL4,#0x10
13ce34:  orb 0xe2c6,RL4
13ce38:  jmpr cc_UC,0x13ce42
13ce3a:  movb RL4,#0xef
13ce3e:  andb 0xe2c6,RL4
13ce42:  jnb 0xfdd6.0x2,0x13ce50
13ce46:  movb RL4,#0x80
13ce4a:  orb 0xe2c6,RL4
13ce4e:  jmpr cc_UC,0x13ce58
13ce50:  movb RL4,#0x7f
13ce54:  andb 0xe2c6,RL4
13ce58:  mov r6,[r0+]
13ce5a:  rets

;;;; vss_aux_disable @ 13ce5c  callers: 138da6
13ce5c:  mov [-r0],r12
13ce5e:  bclr 0xfdd6.0x2
13ce60:  bclr 0xfdd6.0x3
13ce62:  movb RL4,#0xbf
13ce66:  andb 0xe2c6,RL4
13ce6a:  movb RL4,0xe2c6
13ce6e:  andb RL4,#0xfd
13ce72:  movb 0xe2c6,RL4
13ce76:  calls 0x1192f8
13ce7a:  calls 0x11932a
13ce7e:  calls 0x11935e
13ce82:  movbz r4,0x13f
13ce86:  and r4,#0x1
13ce88:  jmpr cc_EQ,0x13ce8e
13ce8a:  calls 0x13d332
13ce8e:  movbz r4,0xe2c6
13ce92:  and r4,#0x40
13ce96:  jmpr cc_EQ,0x13cea2
13ce98:  movb RL4,#0x20
13ce9c:  orb 0xe2c6,RL4
13cea0:  jmpr cc_UC,0x13ceaa
13cea2:  movb RL4,#0xdf
13cea6:  andb 0xe2c6,RL4
13ceaa:  jnb 0xfdd6.0x3,0x13ceb8
13ceae:  movb RL4,#0x10
13ceb2:  orb 0xe2c6,RL4
13ceb6:  jmpr cc_UC,0x13cec0
13ceb8:  movb RL4,#0xef
13cebc:  andb 0xe2c6,RL4
13cec0:  jnb 0xfdd6.0x2,0x13cece
13cec4:  movb RL4,#0x80
13cec8:  orb 0xe2c6,RL4
13cecc:  jmpr cc_UC,0x13ced6
13cece:  movb RL4,#0x7f
13ced2:  andb 0xe2c6,RL4
13ced6:  add r0,#0x2
13ced8:  rets

;;;; vss_aux_scan_task @ 13ceda  callers: 1394d8
13ceda:  movbz r4,0xe2c6
13cede:  and r4,#0x4
13cee0:  jmpr cc_EQ,0x13cfb6
13cee2:  movb RL4,#0xf7
13cee6:  andb 0xe2c6,RL4
13ceea:  movb RL4,0xe2c6
13ceee:  andb RL4,#0xfe
13cef2:  movb 0xe2c6,RL4
13cef6:  movb RL5,0xe2c2
13cefa:  jmpr cc_EQ,0x13cf06
13cefc:  cmpb RL5,#0x1
13cefe:  jmpr cc_EQ,0x13cf36
13cf00:  cmpb RL5,#0x2
13cf02:  jmpr cc_EQ,0x13cf76
13cf04:  jmpr cc_UC,0x13cfaa
13cf06:  movb RL4,0xe2c5
13cf0a:  jmpr cc_EQ,0x13cf14
13cf0c:  calls 0x119334
13cf10:  movb 0xe2c5,0xff1c
13cf14:  calls 0x13d20a
13cf18:  movbz r4,0xe2c6
13cf1c:  and r4,#0x8
13cf20:  bmovn 0xff10.0x6,0xff10.0x3
13cf24:  bmov 0xfdd6.0x2,0xff10.0x6
13cf28:  movbz r4,0xe2c6
13cf2c:  and r4,#0x1
13cf2e:  jmpr cc_EQ,0x13cfb6
13cf30:  calls 0x11935e
13cf34:  jmpr cc_UC,0x13cfb6
13cf36:  movb RL4,0xe2c5
13cf3a:  cmpb RL4,#0x1
13cf3c:  jmpr cc_EQ,0x13cf48
13cf3e:  calls 0x119300
13cf42:  movb RL4,#0x1
13cf44:  movb 0xe2c5,RL4
13cf48:  calls 0x13d20a
13cf4c:  movbz r4,0xe2c6
13cf50:  and r4,#0x8
13cf54:  jmpr cc_EQ,0x13cf60
13cf56:  movb RL4,#0x40
13cf5a:  orb 0xe2c6,RL4
13cf5e:  jmpr cc_UC,0x13cf68
13cf60:  movb RL4,#0xbf
13cf64:  andb 0xe2c6,RL4
13cf68:  movbz r4,0xe2c6
13cf6c:  and r4,#0x1
13cf6e:  jmpr cc_EQ,0x13cfb6
13cf70:  calls 0x11932a
13cf74:  jmpr cc_UC,0x13cfb6
13cf76:  movb RL4,0xe2c5
13cf7a:  cmpb RL4,#0x2
13cf7c:  jmpr cc_EQ,0x13cf88
13cf7e:  calls 0x1192d0
13cf82:  movb RL4,#0x2
13cf84:  movb 0xe2c5,RL4
13cf88:  calls 0x13d20a
13cf8c:  movbz r4,0xe2c6
13cf90:  and r4,#0x8
13cf94:  bmovn 0xff10.0x6,0xff10.0x3
13cf98:  bmov 0xfdd6.0x3,0xff10.0x6
13cf9c:  movbz r4,0xe2c6
13cfa0:  and r4,#0x1
13cfa2:  jmpr cc_EQ,0x13cfb6
13cfa4:  calls 0x1192f8
13cfa8:  jmpr cc_UC,0x13cfb6
13cfaa:  movb 0xe2c2,0xff1c
13cfae:  movb 0xe2c3,0xff1c
13cfb2:  movb 0xe2c5,0xff1e
13cfb6:  movbz r4,0xe2c6
13cfba:  and r4,#0x40
13cfbe:  jmpr cc_EQ,0x13cfca
13cfc0:  movb RL4,#0x20
13cfc4:  orb 0xe2c6,RL4
13cfc8:  jmpr cc_UC,0x13cfd2
13cfca:  movb RL4,#0xdf
13cfce:  andb 0xe2c6,RL4
13cfd2:  jnb 0xfdd6.0x3,0x13cfe0
13cfd6:  movb RL4,#0x10
13cfda:  orb 0xe2c6,RL4
13cfde:  jmpr cc_UC,0x13cfe8
13cfe0:  movb RL4,#0xef
13cfe4:  andb 0xe2c6,RL4
13cfe8:  jnb 0xfdd6.0x2,0x13cff6
13cfec:  movb RL4,#0x80
13cff0:  orb 0xe2c6,RL4
13cff4:  jmpr cc_UC,0x13cffe
13cff6:  movb RL4,#0x7f
13cffa:  andb 0xe2c6,RL4
13cffe:  rets

;;;; vss_aux_signal_monitor @ 13d000  callers: 13932a
13d000:  mov [-r0],r6
13d002:  movbz r4,0xe2c6
13d006:  and r4,#0x2
13d008:  jmpa cc_EQ,0x13d206
13d00c:  jmpa cc_UC,0x13d194
13d010:  movb RL4,0xe069
13d014:  jmpr cc_EQ,0x13d034
13d016:  mov r4,0xe5b2
13d01a:  mov 0xe5b4,r4
13d01e:  movb RL4,0xe2c7
13d022:  subb 0xe2c7,0xff1e
13d026:  movbz r4,RL4
13d028:  shl r4,#0x1
13d02a:  mov r5,[r4+#0xf8ba]
13d02e:  mov 0xe5b2,r5
13d032:  jmpr cc_UC,0x13d048
13d034:  mov 0xe5b2,0xff1e
13d038:  subb 0xe2c7,0xff1e
13d03c:  mov 0xe5b8,0xff1c
13d040:  movb RL4,0x229b
13d044:  movb 0xe02e,RL4
13d048:  movb RL4,#0x7
13d04a:  andb 0xe2c7,RL4
13d04e:  movb RL4,#0x1f
13d052:  movb 0xe069,RL4
13d056:  jb 0xfd8c.0x7,0x13d064
13d05a:  movb RL5,0xe2af
13d05e:  cmpb RL5,0x229a
13d062:  jmpr cc_UGT,0x13d084
13d064:  bclr 0xfd4c.0x9
13d066:  mov r12,#0x0
13d068:  mov r13,#0xb
13d06c:  mov r14,#0x0
13d06e:  calls 0x129daa
13d072:  movb RL4,0x229b
13d076:  movb 0xe02e,RL4
13d07a:  movb RL5,0x229c
13d07e:  movb 0xe02f,RL5
13d082:  jmpr cc_UC,0x13d0d6
13d084:  movb RL4,0xe02e
13d088:  jmpr cc_NE,0x13d0ce
13d08a:  mov r4,0xe5b2
13d08e:  cmp r4,0x34a8
13d092:  jmpr cc_UGT,0x13d0ac
13d094:  bclr 0xfd4c.0x9
13d096:  mov r12,#0x0
13d098:  mov r13,#0xb
13d09c:  mov r14,#0x0
13d09e:  calls 0x129daa
13d0a2:  movb RL4,0x229c
13d0a6:  movb 0xe02f,RL4
13d0aa:  jmpr cc_UC,0x13d0d6
13d0ac:  movb RL4,0xe02f
13d0b0:  jmpr cc_NE,0x13d0d6
13d0b2:  bset 0xfd4c.0x9
13d0b4:  mov r12,#0x1
13d0b6:  mov r13,#0xb
13d0ba:  mov r14,#0x0
13d0bc:  calls 0x129daa
13d0c0:  mov 0xe5b2,0xff1e
13d0c4:  movb RL4,0x229c
13d0c8:  movb 0xe02f,RL4
13d0cc:  jmpr cc_UC,0x13d0d6
13d0ce:  movb RL4,0x229c
13d0d2:  movb 0xe02f,RL4
13d0d6:  jb 0xfd8c.0x4,0x13d18e
13d0da:  mov r4,0xe5b4
13d0de:  cmp r4,0x34cc
13d0e2:  jmpr cc_NC,0x13d126
13d0e4:  mov r5,0xe5b2
13d0e8:  cmp r5,0x34cc
13d0ec:  jmpr cc_NC,0x13d126
13d0ee:  mov r12,r5
13d0f0:  mov r13,r4
13d0f2:  calls 0x13f384
13d0f6:  mov r5,#0x0
13d0f8:  mov r10,#0x0
13d0fa:  mov r11,#0x1
13d0fc:  calls 0x13ed74
13d100:  mov r12,r4
13d102:  mov r13,r5
13d104:  mov r14,0xe5b4
13d108:  calls 0x13f5a8
13d10c:  mov 0xe5b6,r4
13d110:  mov r12,0xe5b8
13d114:  mov r13,r4
13d116:  movbz r14,0x229d
13d11a:  shl r14,#0x8
13d11c:  calls 0x13f616
13d120:  mov 0xe5b8,r4
13d124:  jmpr cc_UC,0x13d12c
13d126:  mov 0xe5b8,0xff1c
13d12a:  bclr 0xfd4c.0x8
13d12c:  movbz r4,0xe2af
13d130:  mov r1,r4
13d132:  shl r1,#0x2
13d134:  sub r1,r4
13d136:  sub r1,#0x1e
13d13a:  cmp r1,#0xff
13d13e:  jmpr cc_SLE,0x13d146
13d140:  mov r4,#0xff
13d144:  jmpr cc_UC,0x13d150
13d146:  cmp r1,#0x0
13d148:  jmpr cc_SGE,0x13d14e
13d14a:  mov r4,#0x0
13d14c:  jmpr cc_UC,0x13d150
13d14e:  mov r4,r1
13d150:  movb RL6,RL4
13d152:  movb 0xe2fb,RL6
13d156:  mov r12,#0x5dcf
13d15a:  movbz r13,RL6
13d15c:  calls 0x13efa4
13d160:  movb RL4,0xe2af
13d164:  cmpb RL4,0x229f
13d168:  jmpr cc_ULE,0x13d184
13d16a:  mov r12,#0x34aa
13d16e:  calls 0x13f0b2
13d172:  cmp r4,0xe5b8
13d176:  jmpr cc_NC,0x13d184
13d178:  bset 0xfd4c.0x8
13d17a:  movb RL4,0x229e
13d17e:  movb 0xe04a,RL4
13d182:  jmpr cc_UC,0x13d194
13d184:  movb RL4,0xe04a
13d188:  jmpr cc_NE,0x13d194
13d18a:  bclr 0xfd4c.0x8
13d18c:  jmpr cc_UC,0x13d194
13d18e:  mov 0xe5b8,0xff1c
13d192:  bclr 0xfd4c.0x8
13d194:  movb RL4,0xe2c7
13d198:  cmpb RL4,0xf6f7
13d19c:  jmpa cc_NE,0x13d010
13d1a0:  movb RL5,0xe069
13d1a4:  jmpr cc_NE,0x13d206
13d1a6:  mov 0xe5b2,0xff1e
13d1aa:  bclr 0xfd4c.0x8
13d1ac:  jb 0xfd8c.0x7,0x13d1ba
13d1b0:  movb RL3,0xe2af
13d1b4:  cmpb RL3,0x229a
13d1b8:  jmpr cc_UGT,0x13d1da
13d1ba:  bclr 0xfd4c.0x9
13d1bc:  mov r12,#0x0
13d1be:  mov r13,#0xb
13d1c2:  mov r14,#0x0
13d1c4:  calls 0x129daa
13d1c8:  movb RL4,0x229b
13d1cc:  movb 0xe02e,RL4
13d1d0:  movb RL5,0x229c
13d1d4:  movb 0xe02f,RL5
13d1d8:  jmpr cc_UC,0x13d206
13d1da:  movb RL4,0xe02e
13d1de:  jmpr cc_NE,0x13d1fe
13d1e0:  movb RL5,0xe02f
13d1e4:  jmpr cc_NE,0x13d206
13d1e6:  bset 0xfd4c.0x9
13d1e8:  mov r12,#0x1
13d1ea:  mov r13,#0xb
13d1ee:  mov r14,#0x0
13d1f0:  calls 0x129daa
13d1f4:  movb RL4,0x229c
13d1f8:  movb 0xe02f,RL4
13d1fc:  jmpr cc_UC,0x13d206
13d1fe:  movb RL4,0x229c
13d202:  movb 0xe02f,RL4
13d206:  mov r6,[r0+]
13d208:  rets

;;;; vss_aux_plausibility @ 13d20a  callers: 13ceda
13d20a:  movbz r12,0xe2c3
13d20e:  mov r13,#0x1
13d210:  calls 0x13f25e
13d214:  movb 0xe2c3,RL4
13d218:  cmpb RL4,#0x5
13d21a:  jmpa cc_C,0x13d318
13d21e:  jnb 0xfd8c.0x7,0x13d226
13d222:  jmpa cc_UC,0x13d318
13d226:  movb RL5,0x2292
13d22a:  cmpb RL5,0xe2af
13d22e:  jmpa cc_NC,0x13d318
13d232:  movb RL3,0xe2af
13d236:  cmpb RL3,0x2293
13d23a:  jmpr cc_NC,0x13d318
13d23c:  movb RL2,0xe2b0
13d240:  cmpb RL2,0x2294
13d244:  jmpr cc_NC,0x13d318
13d246:  movbz r12,0xe2c4
13d24a:  mov r13,#0x1
13d24c:  calls 0x13f25e
13d250:  movb 0xe2c4,RL4
13d254:  mov r12,0xf8ca
13d258:  movbz r13,0x2295
13d25c:  mov r14,0xf8ce
13d260:  calls 0x13f5c0
13d264:  mov r12,r4
13d266:  calls 0x13f630
13d26a:  movb 0xe2c1,RL4
13d26e:  movb RL5,0xe2af
13d272:  cmpb RL5,0xe2bf
13d276:  jmpr cc_NC,0x13d28c
13d278:  movb 0xe2bf,RL5
13d27c:  movb RL3,0xe2af
13d280:  cmpb RL3,0xe2c0
13d284:  jmpr cc_ULE,0x13d29a
13d286:  movb 0xe2c0,RL3
13d28a:  jmpr cc_UC,0x13d29a
13d28c:  movb RL4,0xe2af
13d290:  cmpb RL4,0xe2c0
13d294:  jmpr cc_ULE,0x13d29a
13d296:  movb 0xe2c0,RL4
13d29a:  movb RL4,0x2296
13d29e:  cmpb RL4,0xe2c1
13d2a2:  jmpr cc_NC,0x13d2ee
13d2a4:  movb RL5,0xe2c1
13d2a8:  cmpb RL5,0x2297
13d2ac:  jmpr cc_NC,0x13d2ee
13d2ae:  movb RL3,0xe2c4
13d2b2:  cmpb RL3,0x2299
13d2b6:  jmpr cc_C,0x13d324
13d2b8:  movbz r12,0x2298
13d2bc:  movbz r4,0xe2bf
13d2c0:  mul r12,r4
13d2c2:  mov r12,0xfe0e
13d2c6:  ashr r12,#0x4
13d2c8:  calls 0x13f630
13d2cc:  cmpb RL4,0xe2c0
13d2d0:  jmpr cc_NC,0x13d324
13d2d2:  movb RL4,#0x2
13d2d4:  orb 0xe2c6,RL4
13d2d8:  movb RL4,0xe2c6
13d2dc:  orb RL4,#0x8
13d2e0:  movb 0xe2c6,RL4
13d2e4:  andb RL4,#0xfb
13d2e8:  movb 0xe2c6,RL4
13d2ec:  jmpr cc_UC,0x13d324
13d2ee:  movbz r12,0xe2c2
13d2f2:  mov r13,#0x1
13d2f4:  calls 0x13f25e
13d2f8:  movb 0xe2c2,RL4
13d2fc:  movb 0xe2c3,0xff1c
13d300:  movb 0xe2c4,0xff1c
13d304:  movb RL5,#0x1
13d306:  orb 0xe2c6,RL5
13d30a:  movb RL3,0xe2c6
13d30e:  movb 0xe2bf,0xff1e
13d312:  movb 0xe2c0,0xff1c
13d316:  jmpr cc_UC,0x13d324
13d318:  movb 0xe2c4,0xff1c
13d31c:  movb 0xe2bf,0xff1e
13d320:  movb 0xe2c0,0xff1c
13d324:  movb RL4,0xe2c2
13d328:  cmpb RL4,#0x3
13d32a:  jmpr cc_C,0x13d330
13d32c:  movb 0xe2c2,0xff1c
13d330:  rets

;;;; vss_aux_detect_reset @ 13d332  callers: 13ccc4 13ce5c
13d332:  movb RL4,#0x4
13d334:  orb 0xe2c6,RL4
13d338:  movb RL4,0xe2c6
13d33c:  movb 0xe2c2,0xff1c
13d340:  movb 0xe2c3,0xff1c
13d344:  movb 0xe2c4,0xff1c
13d348:  movb 0xe2bf,0xff1e
13d34c:  movb 0xe2c0,0xff1c
13d350:  movb 0xe2c5,0xff1e
13d354:  rets

;;;; idle_aux_load_clear_a @ 13d356  callers: 12c3ca
13d356:  calls 0x13d3a0
13d35a:  rets

;;;; idle_aux_load_clear_b @ 13d35c  callers: 12c4ac
13d35c:  calls 0x13d3a0
13d360:  rets

;;;; os_nop_stub_13c65c @ 13d362  callers: 12c516
13d362:  rets

;;;; idle_aux_load_clear_c @ 13d364  callers: 12c5e8
13d364:  calls 0x13d3a0
13d368:  rets

;;;; idle_aux_load_reset @ 13d36a  callers: 138da6
13d36a:  bclr 0xfdd6.0x4
13d36c:  rets

;;;; idle_aux_load_input @ 13d36e  callers: 1393f4
13d36e:  bmov 0xfd68.0x2,0xfdb8.0x9
13d372:  jmpr cc_NN,0x13d390
13d374:  jb 0xfd1e.0x5,0x13d384
13d378:  movbz r4,0x22a0
13d37c:  shl r4,#0x6
13d37e:  mov 0xe5ba,r4
13d382:  jmpr cc_UC,0x13d394
13d384:  movbz r4,0x22a1
13d388:  shl r4,#0x6
13d38a:  mov 0xe5ba,r4
13d38e:  jmpr cc_UC,0x13d394
13d390:  mov 0xe5ba,0xff1c
13d394:  jnb 0xfd68.0x2,0x13d39a
13d398:  bset 0xfdd6.0x4
13d39a:  bmov 0xfd76.0x6,0xfdd6.0x4
13d39e:  rets

;;;; idle_aux_load_clear @ 13d3a0  callers: 13d364 13d356 13d35c
13d3a0:  mov 0xe5ba,0xff1c
13d3a4:  rets

;;;; immo_seed_init @ 13d3a6  callers: 12c6a6
13d3a6:  jb 0xfd54.0x2,0x13d3ba
13d3aa:  movb RL4,0x13e
13d3ae:  andb RL4,#0x20
13d3b2:  jmpr cc_EQ,0x13d3c2
13d3b4:  mov r4,0xe79e
13d3b8:  jmpr cc_NE,0x13d3c2
13d3ba:  calla cc_UC,0x13d748
13d3be:  mov 0xe79e,r4
13d3c2:  rets

;;;; immo_challenge_gen @ 13d3c4  callers: 12c3ca
13d3c4:  movbz r4,0x13e
13d3c8:  and r4,#0x20
13d3cc:  jmpr cc_EQ,0x13d3e0
13d3ce:  mov r4,0xe79e
13d3d2:  jmpr cc_NE,0x13d3dc
13d3d4:  calla cc_UC,0x13d748
13d3d8:  mov 0xe79e,r4
13d3dc:  calla cc_UC,0x13d792
13d3e0:  rets

;;;; immo_response_check @ 13d3e2  callers: 13dd06
13d3e2:  cmp r13,0xe5f2
13d3e6:  jmpr cc_NE,0x13d3f2
13d3e8:  cmp r12,0xe5f0
13d3ec:  jmpr cc_NE,0x13d3f2
13d3ee:  movb RL4,#0x1
13d3f0:  rets
13d3f2:  movb RL4,#0x0
13d3f4:  rets

;;;; immo_response_compute @ 13d3f6  callers: 13dd06
13d3f6:  mov [-r0],r9
13d3f8:  mov [-r0],r8
13d3fa:  mov [-r0],r7
13d3fc:  mov [-r0],r6
13d3fe:  sub r0,#0x20
13d402:  movbz r4,0xe2c8
13d406:  and r4,#0x1
13d408:  jmpr cc_EQ,0x13d414
13d40a:  mov r4,#0xe620
13d40e:  mov [r0+#0x1a],r4
13d412:  jmpr cc_UC,0x13d41c
13d414:  mov r4,#0xe60c
13d418:  mov [r0+#0x1a],r4
13d41c:  movb RL6,#0x0
13d41e:  mov r4,[r0+#0x1a]
13d422:  movbz r5,RL6
13d424:  add r4,r5
13d426:  movb RL5,[r4]
13d428:  movbz r4,RL5
13d42a:  movbz r5,RL6
13d42c:  shl r5,#0x1
13d42e:  add r5,r0
13d430:  mov [r5+#0xa],r4
13d434:  addb RL6,#0x1
13d436:  cmpb RL6,#0x6
13d438:  jmpr cc_C,0x13d41e
13d43a:  movb RL6,#0x0
13d43c:  mov r4,[r0+#0x12]
13d440:  mov [r0+#0x16],r4
13d444:  mov r7,r4
13d446:  and r7,#0xaa
13d44a:  mov r5,r7
13d44c:  shr r5,#0x1
13d44e:  mov [r0+#0x18],r5
13d452:  mov r2,[r0+#0x14]
13d456:  mov [r0+#0x16],r2
13d45a:  mov r9,r2
13d45c:  and r9,#0xaa
13d460:  mov r8,r2
13d462:  and r8,#0x55
13d466:  shl r8,#0x1
13d468:  mov r4,[r0+#0x12]
13d46c:  xor r4,r9
13d46e:  xor r4,r5
13d470:  mov [r0+#0x14],r4
13d474:  mov r3,[r0+#0x10]
13d478:  xor r3,r7
13d47a:  xor r3,r5
13d47c:  mov [r0+#0x12],r3
13d480:  mov r1,[r0+#0xe]
13d484:  mov [r0+#0x10],r1
13d488:  mov r2,[r0+#0xc]
13d48c:  xor r2,r5
13d48e:  mov [r0+#0xe],r2
13d492:  mov r2,[r0+#0xa]
13d496:  mov [r0+#0xc],r2
13d49a:  xor r5,r7
13d49c:  xor r5,r8
13d49e:  mov [r0+#0xa],r5
13d4a2:  and r5,#0xf
13d4a6:  movb RL4,[r5+#0x63c0]
13d4aa:  movbz r12,RL4
13d4ac:  mov r13,r3
13d4ae:  calla cc_UC,0x13d870
13d4b2:  movbz r4,RL4
13d4b4:  mov [r0+#0x1c],r4
13d4b8:  mov r5,[r0+#0xa]
13d4bc:  shr r5,#0x4
13d4be:  and r5,#0xf
13d4c2:  movb RL4,[r5+#0x63d0]
13d4c6:  movbz r12,RL4
13d4c8:  mov r13,[r0+#0x14]
13d4cc:  calla cc_UC,0x13d870
13d4d0:  movbz r4,RL4
13d4d2:  mov [r0+#0x1e],r4
13d4d6:  mov r5,[r0+#0x1c]
13d4da:  xor r5,r4
13d4dc:  movbz r2,RL6
13d4de:  movb [r2+#0xe5f4],RL5
13d4e2:  addb RL6,#0x1
13d4e4:  cmpb RL6,#0x17
13d4e8:  jmpr cc_C,0x13d43c
13d4ea:  movbz r4,0xe5e6
13d4ee:  mov [r0],r4
13d4f0:  movbz r5,0xe5e5
13d4f4:  mov [r0+#0x2],r5
13d4f8:  movbz r2,0xe5e4
13d4fc:  mov [r0+#0x4],r2
13d500:  movbz r3,0xe5e3
13d504:  mov [r0+#0x6],r3
13d508:  movbz r1,0xe5e2
13d50c:  mov [r0+#0x8],r1
13d510:  movbz r12,0xe5f8
13d514:  mov r13,r4
13d516:  calla cc_UC,0x13d83c
13d51a:  movbz r4,RL4
13d51c:  mov [r0],r4
13d51e:  movbz r12,0xe5f7
13d522:  mov r13,[r0+#0x2]
13d526:  calla cc_UC,0x13d82c
13d52a:  movbz r4,RL4
13d52c:  mov [r0+#0x2],r4
13d530:  movbz r12,0xe5f6
13d534:  mov r13,[r0+#0x4]
13d538:  calla cc_UC,0x13d82c
13d53c:  movbz r4,RL4
13d53e:  mov [r0+#0x4],r4
13d542:  movbz r12,0xe5f5
13d546:  mov r13,[r0+#0x6]
13d54a:  calla cc_UC,0x13d82c
13d54e:  movbz r4,RL4
13d550:  mov [r0+#0x6],r4
13d554:  movbz r12,0xe5f4
13d558:  mov r13,[r0+#0x8]
13d55c:  calla cc_UC,0x13d82c
13d560:  movbz r4,RL4
13d562:  mov [r0+#0x8],r4
13d566:  mov r12,[r0]
13d568:  movbz r13,0xe5f9
13d56c:  calla cc_UC,0x13d82c
13d570:  movbz r4,RL4
13d572:  mov r5,[r0+#0x2]
13d576:  xor r5,r4
13d578:  mov [r0],r5
13d57a:  mov r12,r5
13d57c:  movbz r13,0xe5fa
13d580:  calla cc_UC,0x13d83c
13d584:  movbz r4,RL4
13d586:  mov r5,[r0+#0x4]
13d58a:  xor r4,r5
13d58c:  mov [r0+#0x2],r4
13d590:  mov r12,r4
13d592:  movbz r13,0xe5fb
13d596:  calla cc_UC,0x13d83c
13d59a:  movbz r4,RL4
13d59c:  mov r5,[r0+#0x6]
13d5a0:  xor r4,r5
13d5a2:  mov [r0+#0x4],r4
13d5a6:  mov r12,r4
13d5a8:  movbz r13,0xe5fc
13d5ac:  calla cc_UC,0x13d83c
13d5b0:  movbz r4,RL4
13d5b2:  mov r5,[r0+#0x8]
13d5b6:  xor r4,r5
13d5b8:  mov [r0+#0x6],r4
13d5bc:  movbz r12,0xe600
13d5c0:  mov r13,[r0]
13d5c2:  calla cc_UC,0x13d82c
13d5c6:  movbz r4,RL4
13d5c8:  mov [r0],r4
13d5ca:  movbz r12,0xe5ff
13d5ce:  mov r13,[r0+#0x2]
13d5d2:  calla cc_UC,0x13d82c
13d5d6:  movbz r4,RL4
13d5d8:  mov [r0+#0x2],r4
13d5dc:  movbz r12,0xe5fe
13d5e0:  mov r13,[r0+#0x4]
13d5e4:  calla cc_UC,0x13d83c
13d5e8:  movbz r4,RL4
13d5ea:  mov [r0+#0x4],r4
13d5ee:  movbz r12,0xe5fd
13d5f2:  mov r13,[r0+#0x6]
13d5f6:  calla cc_UC,0x13d83c
13d5fa:  movbz r4,RL4
13d5fc:  mov [r0+#0x6],r4
13d600:  mov r12,r4
13d602:  mov r5,[r0+#0x4]
13d606:  xor r12,r5
13d608:  movbz r13,0xe601
13d60c:  calla cc_UC,0x13d82c
13d610:  movbz r7,RL4
13d612:  mov r4,[r0+#0x6]
13d616:  xor r4,r7
13d618:  mov [r0+#0x6],r4
13d61c:  mov r5,[r0+#0x4]
13d620:  xor r5,r7
13d622:  mov [r0+#0x4],r5
13d626:  movbz r12,0xe602
13d62a:  mov r13,r5
13d62c:  calla cc_UC,0x13d83c
13d630:  movbz r4,RL4
13d632:  mov r5,[r0+#0x2]
13d636:  xor r5,r4
13d638:  mov [r0+#0x2],r5
13d63c:  movbz r12,0xe603
13d640:  mov r13,r5
13d642:  calla cc_UC,0x13d83c
13d646:  movbz r4,RL4
13d648:  mov r5,[r0]
13d64a:  xor r5,r4
13d64c:  mov [r0],r5
13d64e:  mov r12,[r0+#0x6]
13d652:  movbz r13,0xe604
13d656:  calla cc_UC,0x13d83c
13d65a:  movbz r4,RL4
13d65c:  mov [r0+#0x6],r4
13d660:  mov r12,[r0+#0x4]
13d664:  movbz r13,0xe605
13d668:  calla cc_UC,0x13d82c
13d66c:  movbz r4,RL4
13d66e:  mov [r0+#0x4],r4
13d672:  mov r12,[r0+#0x2]
13d676:  movbz r13,0xe606
13d67a:  calla cc_UC,0x13d82c
13d67e:  movbz r4,RL4
13d680:  mov [r0+#0x2],r4
13d684:  mov r12,[r0]
13d686:  movbz r13,0xe607
13d68a:  calla cc_UC,0x13d83c
13d68e:  movbz r4,RL4
13d690:  mov [r0],r4
13d692:  mov r9,[r0+#0x6]
13d696:  mov r5,[r0+#0x2]
13d69a:  xor r9,r5
13d69c:  movbz r2,0xe608
13d6a0:  xor r9,r2
13d6a2:  mov r8,[r0+#0x4]
13d6a6:  xor r8,r4
13d6a8:  movbz r2,0xe608
13d6ac:  xor r8,r2
13d6ae:  movbz r12,0xe609
13d6b2:  mov r13,r9
13d6b4:  calla cc_UC,0x13d83c
13d6b8:  movbz r4,RL4
13d6ba:  mov r9,r4
13d6bc:  movbz r12,0xe60a
13d6c0:  mov r13,r8
13d6c2:  calla cc_UC,0x13d83c
13d6c6:  movbz r4,RL4
13d6c8:  mov r8,r4
13d6ca:  mov r7,r9
13d6cc:  mov r12,r9
13d6ce:  mov r13,r8
13d6d0:  calla cc_UC,0x13d82c
13d6d4:  movbz r4,RL4
13d6d6:  mov r9,r4
13d6d8:  mov r4,r8
13d6da:  shl r4,#0x1
13d6dc:  and r4,#0xff
13d6e0:  sub r4,r7
13d6e2:  and r4,#0xff
13d6e6:  mov r8,r4
13d6e8:  mov r4,[r0+#0x6]
13d6ec:  xor r4,r9
13d6ee:  mov [r0+#0x6],r4
13d6f2:  mov r5,[r0+#0x4]
13d6f6:  xor r5,r8
13d6f8:  mov [r0+#0x4],r5
13d6fc:  mov r2,[r0+#0x2]
13d700:  xor r2,r9
13d702:  mov [r0+#0x2],r2
13d706:  mov r3,[r0]
13d708:  xor r3,r8
13d70a:  mov [r0],r3
13d70c:  shl r5,#0x8
13d70e:  or r4,r5
13d710:  mov r5,#0x0
13d712:  and r2,#0xf
13d716:  mov r3,#0x0
13d718:  mov r3,r2
13d71a:  mov r2,0xff1c
13d71e:  or r4,r2
13d720:  or r5,r3
13d722:  mov 0xe5f0,r4
13d726:  mov 0xe5f2,r5
13d72a:  mov r2,[r0+#0x2]
13d72e:  shr r2,#0x4
13d730:  mov r3,[r0]
13d732:  shl r3,#0x4
13d734:  or r2,r3
13d736:  mov 0xe5ee,r2
13d73a:  add r0,#0x20
13d73e:  mov r6,[r0+]
13d740:  mov r7,[r0+]
13d742:  mov r8,[r0+]
13d744:  mov r9,[r0+]
13d746:  rets

;;;; immo_seed_const @ 13d748  callers: 13d3a6 13d3c4
13d748:  extp 0x0, #0x1
13d74c:  movb RL4,0x3fa2
13d750:  jmpr cc_EQ,0x13d764
13d752:  movbz r4,RL4
13d754:  mov r5,r4
13d756:  extp 0x0, #0x1
13d75a:  movbz r4,0x3fa3
13d75e:  shl r4,#0x8
13d760:  add r4,r5
13d762:  ret
13d764:  extp 0x0, #0x1
13d768:  movb RL4,0x3f92
13d76c:  jmpr cc_EQ,0x13d780
13d76e:  movbz r4,RL4
13d770:  mov r5,r4
13d772:  extp 0x0, #0x1
13d776:  movbz r4,0x3f93
13d77a:  shl r4,#0x8
13d77c:  add r4,r5
13d77e:  ret
13d780:  mov r4,0xfe52
13d784:  jmpr cc_EQ,0x13d78c
13d786:  mov r4,0xfe52
13d78a:  ret
13d78c:  mov r4,#0xfe
13d790:  ret

;;;; immo_challenge_build @ 13d792  callers: 13d3c4
13d792:  mov [-r0],r9
13d794:  mov [-r0],r8
13d796:  mov [-r0],r6
13d798:  mov r12,0xe79e
13d79c:  calls 0x13ed42
13d7a0:  calls 0x13ecf4
13d7a4:  shl r4,#0x1
13d7a6:  add r4,#0x1
13d7a8:  mov 0xe79e,r4
13d7ac:  mov r8,r4
13d7ae:  mulu r8,r4
13d7b0:  mov r9,0xfe0c
13d7b4:  mov r8,0xfe0e
13d7b8:  movb RL4,0xfe52
13d7bc:  movb 0xe5e2,RL4
13d7c0:  movb RL6,#0x1
13d7c2:  mov r4,r8
13d7c4:  movbz r5,RL6
13d7c6:  movb [r5+#0xe5e2],RL4
13d7ca:  addb RL6,#0x1
13d7cc:  mov r4,r9
13d7ce:  shr r8,#0x8
13d7d0:  shr r9,#0x8
13d7d2:  shl r4,#0x8
13d7d4:  or r8,r4
13d7d6:  cmpb RL6,#0x5
13d7d8:  jmpr cc_C,0x13d7c2
13d7da:  movb RL4,#0xf
13d7dc:  andb 0xe5e6,RL4
13d7e0:  mov r4,0xf99e
13d7e4:  and r4,#0x3ff
13d7e8:  movb 0xe5e7,RL4
13d7ec:  mov r4,0xf9a4
13d7f0:  and r4,#0x3ff
13d7f4:  movb 0xe5e8,RL4
13d7f8:  mov r8,0xfe52
13d7fc:  mov r4,0xfe52
13d800:  mulu r8,r4
13d802:  mov r9,0xfe0c
13d806:  mov r8,0xfe0e
13d80a:  movb RL6,#0x2
13d80c:  mov r4,r8
13d80e:  movbz r5,RL6
13d810:  movb [r5+#0xe5e7],RL4
13d814:  addb RL6,#0x1
13d816:  mov r4,r9
13d818:  shr r8,#0x8
13d81a:  shr r9,#0x8
13d81c:  shl r4,#0x8
13d81e:  or r8,r4
13d820:  cmpb RL6,#0x6
13d822:  jmpr cc_C,0x13d80c
13d824:  mov r6,[r0+]
13d826:  mov r8,[r0+]
13d828:  mov r9,[r0+]
13d82a:  ret

;;;; immo_byte_add @ 13d82c  callers: 13d3f6
13d82c:  mov r4,r12
13d82e:  movbz r4,RL4
13d830:  mov r5,r13
13d832:  movbz r5,RL5
13d834:  add r4,r5
13d836:  and r4,#0xff
13d83a:  ret

;;;; immo_mod256 @ 13d83c  callers: 13d3f6
13d83c:  cmp r12,#0x0
13d83e:  jmpr cc_NE,0x13d844
13d840:  mov r12,#0x100
13d844:  cmp r13,#0x0
13d846:  jmpr cc_NE,0x13d84c
13d848:  mov r13,#0x100
13d84c:  mov r4,r12
13d84e:  mulu r4,r13
13d850:  mov r5,0xfe0c
13d854:  mov r4,0xfe0e
13d858:  mov r10,#0x101
13d85c:  mov r11,#0x0
13d85e:  calls 0x13ef24
13d862:  mov r14,r4
13d864:  cmp r14,#0x100
13d868:  jmpr cc_NE,0x13d86c
13d86a:  mov r14,#0x0
13d86c:  mov r4,r14
13d86e:  ret

;;;; immo_gf_mul @ 13d870  callers: 13d3f6
13d870:  mov [-r0],r9
13d872:  mov [-r0],r8
13d874:  mov r9,#0x0
13d876:  mov r14,#0xff
13d87a:  and r14,r13
13d87c:  mov r15,#0x0
13d87e:  mov r8,r12
13d880:  shr r8,r15
13d882:  and r8,#0x1
13d884:  jmpr cc_EQ,0x13d888
13d886:  xor r9,r14
13d888:  shl r14,#0x1
13d88a:  mov r4,#0x100
13d88e:  and r4,r14
13d890:  jmpr cc_EQ,0x13d89e
13d892:  mov r4,#0x69
13d896:  xor r4,r14
13d898:  and r4,#0xff
13d89c:  mov r14,r4
13d89e:  add r15,#0x1
13d8a0:  cmp r15,#0x8
13d8a4:  jmpr cc_C,0x13d87e
13d8a6:  mov r4,r9
13d8a8:  mov r8,[r0+]
13d8aa:  mov r9,[r0+]
13d8ac:  ret

;;;; immo_auth_task @ 13d8ae  callers: 12c516
13d8ae:  mov [-r0],r9
13d8b0:  mov [-r0],r6
13d8b2:  movbz r4,0x13e
13d8b6:  and r4,#0x20
13d8ba:  jmpa cc_EQ,0x13da0e
13d8be:  bset 0xfd4c.0xb
13d8c0:  calls 0x13e4f0
13d8c4:  calls 0x13db64
13d8c8:  cmpb RL4,#0x0
13d8ca:  jmpa cc_EQ,0x13d9ec
13d8ce:  movb RL4,0xe798
13d8d2:  andb RL4,#0x1
13d8d4:  jmpr cc_EQ,0x13d9ae
13d8d6:  movb RL4,0xe60b
13d8da:  andb RL4,#0x1
13d8dc:  jmpr cc_NE,0x13d9ae
13d8de:  movb RL4,0xe2c8
13d8e2:  andb RL4,#0x2
13d8e4:  jmpr cc_NE,0x13d9ae
13d8e6:  movb RL4,0xe797
13d8ea:  cmpb RL4,0x3f8d
13d8ee:  jmpr cc_NC,0x13d9ae
13d8f0:  mov r4,0xf8ae
13d8f4:  mov r5,0xf8b0
13d8f8:  add r4,#0x4
13d8fa:  addc r5,#0x0
13d8fc:  exts r5, #0x1
13d8fe:  mov r9,[r4]
13d900:  jmpa cc_EQ,0x13d9ec
13d904:  movb RL4,#0x65
13d908:  movb 0xfcd0,RL4
13d90c:  movb RL5,#0xac
13d910:  movb 0xfcd1,RL5
13d914:  movb RL3,#0xf0
13d918:  movb 0xfcd2,RL3
13d91c:  movb RL2,#0x5a
13d920:  movb 0xfcd3,RL2
13d924:  cmp r9,#0xffff
13d928:  jmpr cc_NE,0x13d966
13d92a:  mov r12,#0xfffe
13d92e:  mov r13,#0x2
13d930:  calls 0x119c7c
13d934:  movb RL4,#0x65
13d938:  movb 0xfcd0,RL4
13d93c:  movb RL5,#0xac
13d940:  movb 0xfcd1,RL5
13d944:  movb RL3,#0xf0
13d948:  movb 0xfcd2,RL3
13d94c:  movb RL2,#0x5a
13d950:  movb 0xfcd3,RL2
13d954:  mov r12,#0xfffe
13d958:  mov r13,#0x4
13d95a:  calls 0x119c7c
13d95e:  movb RL4,#0x1
13d960:  movb 0xe797,RL4
13d964:  jmpr cc_UC,0x13d9ec
13d966:  mov r6,r9
13d968:  shl r6,#0x1
13d96a:  mov r12,r6
13d96c:  mov r13,#0x2
13d96e:  calls 0x119c7c
13d972:  movb RL4,#0x65
13d976:  movb 0xfcd0,RL4
13d97a:  movb RL5,#0xac
13d97e:  movb 0xfcd1,RL5
13d982:  movb RL3,#0xf0
13d986:  movb 0xfcd2,RL3
13d98a:  movb RL2,#0x5a
13d98e:  movb 0xfcd3,RL2
13d992:  mov r12,r6
13d994:  mov r13,#0x4
13d996:  calls 0x119c7c
13d99a:  mov r5,r9
13d99c:  cpl r5
13d99e:  prior r4,r5
13d9a0:  mov r5,#0x10
13d9a4:  sub r5,r4
13d9a6:  add r5,#0x1
13d9a8:  movb 0xe797,RL5
13d9ac:  jmpr cc_UC,0x13d9ec
13d9ae:  movb RL4,0xe798
13d9b2:  andb RL4,#0x1
13d9b4:  jmpr cc_NE,0x13d9ec
13d9b6:  jnb 0xfdfc.0x2,0x13d9ec
13d9ba:  mov r4,0xf8ae
13d9be:  mov r5,0xf8b0
13d9c2:  add r4,#0x4
13d9c4:  addc r5,#0x0
13d9c6:  exts r5, #0x1
13d9c8:  mov r9,[r4]
13d9ca:  jmpr cc_EQ,0x13d9ec
13d9cc:  cmp r9,#0xffff
13d9d0:  jmpr cc_EQ,0x13d9ec
13d9d2:  mov r5,r9
13d9d4:  cpl r5
13d9d6:  prior r4,r5
13d9d8:  mov r5,#0x10
13d9dc:  sub r5,r4
13d9de:  add r5,#0x1
13d9e0:  movbz r4,0x3f8d
13d9e4:  cmp r5,r4
13d9e6:  jmpr cc_C,0x13d9ec
13d9e8:  calls 0x13db0e
13d9ec:  jnb 0xfdfc.0x2,0x13da0e
13d9f0:  mov r4,0xe61e
13d9f4:  cmp r4,#0xfffe
13d9f8:  jmpr cc_UGT,0x13da00
13d9fa:  add r4,#0x1
13d9fc:  mov 0xe61e,r4
13da00:  bclr 0xfdfc.0x2
13da02:  movb RL4,#0x1
13da04:  movb 0xe7a4,RL4
13da08:  movb RL5,#0x2
13da0a:  movb 0xe7a5,RL5
13da0e:  mov r6,[r0+]
13da10:  mov r9,[r0+]
13da12:  rets

;;;; immo_auth_count_reset @ 13da14  callers: 12c6a6
13da14:  jnb 0xfd54.0x2,0x13da20
13da18:  movb 0xe797,0xff1c
13da1c:  mov 0xe61e,0xff1c
13da20:  rets

;;;; immo_auth_flag_clear @ 13da22  callers: 1387c6
13da22:  bclr 0xfdfc.0x2
13da24:  movb RL4,#0x1
13da26:  movb 0xe7a4,RL4
13da2a:  movb RL5,#0x2
13da2c:  movb 0xe7a5,RL5
13da30:  rets

;;;; immo_auth_count_inc @ 13da32  callers: 13dd06
13da32:  jb 0xfd4c.0xb,0x13da6e
13da36:  calls 0x13db64
13da3a:  cmpb RL4,#0x0
13da3c:  jmpr cc_EQ,0x13da70
13da3e:  movb RL4,0xe798
13da42:  andb RL4,#0x1
13da44:  jmpr cc_EQ,0x13da70
13da46:  movb RL4,0xe60b
13da4a:  andb RL4,#0x1
13da4c:  jmpr cc_NE,0x13da70
13da4e:  movb RL4,0xe2c8
13da52:  andb RL4,#0x2
13da54:  jmpr cc_NE,0x13da70
13da56:  movb RL4,0xe797
13da5a:  cmpb RL4,0x3f8d
13da5e:  jmpr cc_NC,0x13da70
13da60:  movbz r12,RL4
13da62:  mov r13,#0x1
13da64:  calls 0x13f25e
13da68:  movb 0xe797,RL4
13da6c:  rets
13da6e:  bclr 0xfd4c.0xb
13da70:  rets

;;;; immo_auth_level_eval @ 13da72  callers: 13dd06
13da72:  mov [-r0],r9
13da74:  movb 0xe797,0xff1c
13da78:  calls 0x13db64
13da7c:  cmpb RL4,#0x0
13da7e:  jmpr cc_EQ,0x13dab4
13da80:  mov r4,0xf8ae
13da84:  mov r5,0xf8b0
13da88:  add r4,#0x4
13da8a:  addc r5,#0x0
13da8c:  exts r5, #0x1
13da8e:  mov r9,[r4]
13da90:  cmp r9,#0xffff
13da94:  jmpr cc_EQ,0x13dab4
13da96:  cmp r9,#0x0
13da98:  jmpr cc_EQ,0x13dab4
13da9a:  mov r5,r9
13da9c:  cpl r5
13da9e:  prior r4,r5
13daa0:  mov r5,#0x10
13daa4:  sub r5,r4
13daa6:  add r5,#0x1
13daa8:  mov r9,r5
13daaa:  movbz r4,0x3f8d
13daae:  cmp r9,r4
13dab0:  jmpr cc_C,0x13dab4
13dab2:  bset 0xfd4c.0xa
13dab4:  mov r9,[r0+]
13dab6:  rets

;;;; immo_auth_count_dec @ 13dab8  callers: 13dd06
13dab8:  movb RL4,0xe797
13dabc:  cmpb RL4,0x3f8e
13dac0:  jmpr cc_ULE,0x13dacc
13dac2:  subb RL4,0x3f8e
13dac6:  movb 0xe797,RL4
13daca:  rets
13dacc:  movb 0xe797,0xff1c
13dad0:  rets

;;;; immo_auth_count_clear @ 13dad2  callers: 13dd06
13dad2:  movb 0xe797,0xff1c
13dad6:  rets

;;;; immo_auth_state_check @ 13dad8  callers: 1387c6 138cee
13dad8:  movbz r4,0xe7a4
13dadc:  sub r4,#0x1
13dade:  mov r5,#0x0
13dae0:  bmov r5.0x0,0xfdfc.0x2
13dae4:  cmp r4,r5
13dae6:  jmpr cc_NE,0x13db06
13dae8:  movbz r4,0xe7a4
13daec:  add r4,#0x1
13daee:  movbz r5,0xe7a5
13daf2:  cmp r4,r5
13daf4:  jmpr cc_NE,0x13db06
13daf6:  movbz r4,0xe7a5
13dafa:  sub r4,#0x2
13dafc:  mov r5,#0x0
13dafe:  bmov r5.0x0,0xfdfc.0x2
13db02:  cmp r4,r5
13db04:  jmpr cc_EQ,0x13db0a
13db06:  movb RL4,#0x1
13db08:  jmpr cc_UC,0x13db0c
13db0a:  movb RL4,#0x0
13db0c:  rets

;;;; immo_auth_grant @ 13db0e  callers: 13d8ae 13dd06
13db0e:  movb RL4,#0x65
13db12:  movb 0xfcd0,RL4
13db16:  movb RL5,#0xac
13db1a:  movb 0xfcd1,RL5
13db1e:  movb RL3,#0xf0
13db22:  movb 0xfcd2,RL3
13db26:  movb RL2,#0x5a
13db2a:  movb 0xfcd3,RL2
13db2e:  mov r12,#0x0
13db30:  mov r13,#0x2
13db32:  calls 0x119c7c
13db36:  movb RL4,#0x65
13db3a:  movb 0xfcd0,RL4
13db3e:  movb RL5,#0xac
13db42:  movb 0xfcd1,RL5
13db46:  movb RL3,#0xf0
13db4a:  movb 0xfcd2,RL3
13db4e:  movb RL2,#0x5a
13db52:  movb 0xfcd3,RL2
13db56:  mov r12,#0x0
13db58:  mov r13,#0x4
13db5a:  calls 0x119c7c
13db5e:  calls 0x13dba0
13db62:  rets

;;;; immo_eep_record_valid @ 13db64  callers: 13d8ae 13da72 13da32
13db64:  mov r4,0xf8ae
13db68:  or r4,0xf8b0
13db6c:  jmpr cc_EQ,0x13db9c
13db6e:  mov r4,0xf8ae
13db72:  mov r5,0xf8b0
13db76:  add r4,#0x4
13db78:  addc r5,#0x0
13db7a:  exts r5, #0x1
13db7c:  mov r2,[r4]
13db7e:  mov r4,0xf8ae
13db82:  mov r5,0xf8b0
13db86:  add r4,#0x8
13db8a:  addc r5,#0x0
13db8c:  exts r5, #0x1
13db8e:  mov r3,[r4]
13db90:  cmp r2,r3
13db92:  jmpr cc_NE,0x13db98
13db94:  movb RL4,#0x1
13db96:  rets
13db98:  movb RL4,#0x0
13db9a:  rets
13db9c:  movb RL4,#0x0
13db9e:  rets

;;;; immo_auth_set_granted @ 13dba0  callers: 13db0e
13dba0:  bset 0xfdfc.0x2
13dba2:  movb RL4,#0x2
13dba4:  movb 0xe7a4,RL4
13dba8:  movb RL5,#0x3
13dbaa:  movb 0xe7a5,RL5
13dbae:  calls 0x13e7fe
13dbb2:  rets

;;;; immo_secret_shadow_init @ 13dbb4  callers: 12c6a6
13dbb4:  mov [-r0],r6
13dbb6:  jnb 0xfd54.0x2,0x13dbe2
13dbba:  movb RL6,#0x0
13dbbc:  movb RL4,#0x0
13dbbe:  mov r12,#0xe620
13dbc2:  movbz r5,RL6
13dbc4:  add r12,r5
13dbc6:  movb [r12],RL4
13dbc8:  movb RL4,[r12]
13dbca:  cplb RL4
13dbcc:  movbz r5,RL6
13dbce:  movb [r5+#0xe626],RL4
13dbd2:  addb RL6,#0x1
13dbd4:  cmpb RL6,#0x6
13dbd6:  jmpr cc_C,0x13dbbc
13dbd8:  movb RL4,#0x1
13dbda:  orb 0xe798,RL4
13dbde:  movb RL4,0xe798
13dbe2:  mov r6,[r0+]
13dbe4:  rets

;;;; immo_alt_init_lock @ 13dbe6  callers: 12c3ca
13dbe6:  mov [-r0],r6
13dbe8:  movbz r4,0x13e
13dbec:  and r4,#0x20
13dbf0:  jmpr cc_EQ,0x13dcc6
13dbf2:  movb 0xe61d,0xff1c
13dbf6:  movb RL4,#0xfb
13dbfa:  andb 0xe612,RL4
13dbfe:  movb RL4,0xe612
13dc02:  movb RL5,#0xef
13dc06:  andb 0xe60b,RL5
13dc0a:  movb RL3,0xe60b
13dc0e:  andb RL4,#0xfd
13dc12:  movb 0xe612,RL4
13dc16:  andb RL4,#0xf7
13dc1a:  movb 0xe612,RL4
13dc1e:  andb RL3,#0xdf
13dc22:  movb 0xe60b,RL3
13dc26:  andb RL3,#0x7f
13dc2a:  movb 0xe60b,RL3
13dc2e:  andb RL3,#0xbf
13dc32:  movb 0xe60b,RL3
13dc36:  andb RL4,#0xfe
13dc3a:  movb 0xe612,RL4
13dc3e:  mov 0xe616,0xff1c
13dc42:  mov 0xe618,0xff1c
13dc46:  movb RL6,#0x0
13dc48:  movb RL4,#0x0
13dc4a:  movbz r5,RL6
13dc4c:  movb [r5+#0xe60c],RL4
13dc50:  addb RL6,#0x1
13dc52:  cmpb RL6,#0x6
13dc54:  jmpr cc_C,0x13dc48
13dc56:  movbz r4,0xe798
13dc5a:  and r4,#0x1
13dc5c:  jmpr cc_EQ,0x13dc72
13dc5e:  movb RL4,#0xf
13dc60:  movb 0xe613,RL4
13dc64:  movb 0xe5d0,RL4
13dc68:  calls 0x12e4f6
13dc6c:  calls 0x118740
13dc70:  jmpr cc_UC,0x13dc86
13dc72:  movb RL4,#0xf0
13dc76:  movb 0xe613,RL4
13dc7a:  movb 0xe5d0,RL4
13dc7e:  calls 0x118748
13dc82:  calls 0x12e4fc
13dc86:  movb RL4,#0xbf
13dc8a:  andb 0xe612,RL4
13dc8e:  movb RL4,0xe612
13dc92:  andb RL4,#0xdf
13dc96:  movb 0xe612,RL4
13dc9a:  andb RL4,#0x7f
13dc9e:  movb 0xe612,RL4
13dca2:  movb 0xe614,0xff1c
13dca6:  calls 0x13dd06
13dcaa:  movbz r4,0xe612
13dcae:  and r4,#0x10
13dcb2:  jmpr cc_EQ,0x13dcc6
13dcb4:  mov r12,#0x3
13dcb6:  calls 0x13820e
13dcba:  movb RL4,#0xef
13dcbe:  andb 0xe612,RL4
13dcc2:  movb RL4,0xe612
13dcc6:  mov r6,[r0+]
13dcc8:  rets

;;;; immo_alt_init_wait @ 13dcca  callers: 12c4ac
13dcca:  movbz r4,0x13e
13dcce:  and r4,#0x20
13dcd2:  jmpr cc_EQ,0x13dd04
13dcd4:  movb 0xe61b,0xff1c
13dcd8:  movb RL4,0x3f90
13dcdc:  movb 0xe61d,RL4
13dce0:  movb RL5,#0x50
13dce4:  movb 0xe614,RL5
13dce8:  movb RL3,0xe612
13dcec:  andb RL3,#0x10
13dcf0:  jmpr cc_NE,0x13dd04
13dcf2:  mov r12,#0x2
13dcf4:  calls 0x13820e
13dcf8:  movb RL4,#0x10
13dcfc:  orb 0xe612,RL4
13dd00:  movb RL4,0xe612
13dd04:  rets

;;;; immo_alt_state_machine @ 13dd06  callers: 1393ea 13dbe6
13dd06:  mov [-r0],r8
13dd08:  mov [-r0],r7
13dd0a:  mov [-r0],r6
13dd0c:  movbz r4,0x13e
13dd10:  and r4,#0x20
13dd14:  jmpa cc_EQ,0x13e232
13dd18:  movb RL4,0xe61c
13dd1c:  jmpr cc_EQ,0x13dd24
13dd1e:  subb RL4,#0x1
13dd20:  movb 0xe61c,RL4
13dd24:  movb RL4,0xe61a
13dd28:  jmpr cc_EQ,0x13dd30
13dd2a:  subb RL4,#0x1
13dd2c:  movb 0xe61a,RL4
13dd30:  movb RL4,0xe2c9
13dd34:  cmpb RL4,#0xa
13dd38:  jmpr cc_NC,0x13dd42
13dd3a:  addb RL4,#0x1
13dd3c:  movb 0xe2c9,RL4
13dd40:  jmpr cc_UC,0x13dd5e
13dd42:  movb RL4,0xe61b
13dd46:  jmpr cc_EQ,0x13dd4e
13dd48:  subb RL4,#0x1
13dd4a:  movb 0xe61b,RL4
13dd4e:  movb RL4,0xe61d
13dd52:  jmpr cc_EQ,0x13dd5a
13dd54:  subb RL4,#0x1
13dd56:  movb 0xe61d,RL4
13dd5a:  movb 0xe2c9,0xff1c
13dd5e:  movb RL4,0xe614
13dd62:  jmpr cc_EQ,0x13dd90
13dd64:  cmpb RL4,#0x10
13dd68:  jmpa cc_EQ,0x13df62
13dd6c:  cmpb RL4,#0x20
13dd70:  jmpa cc_EQ,0x13dfcc
13dd74:  cmpb RL4,#0x30
13dd78:  jmpa cc_EQ,0x13e108
13dd7c:  cmpb RL4,#0x40
13dd80:  jmpa cc_EQ,0x13e1d2
13dd84:  cmpb RL4,#0x50
13dd88:  jmpa cc_EQ,0x13e1fe
13dd8c:  jmpa cc_UC,0x13e22a
13dd90:  movb RL4,#0xfb
13dd94:  andb 0xe60b,RL4
13dd98:  movb RL4,0xe60b
13dd9c:  andb RL4,#0xf7
13dda0:  movb 0xe60b,RL4
13dda4:  calls 0x13e4f0
13dda8:  jnb 0xfd56.0x2,0x13ddc0
13ddac:  movb RL4,0x141
13ddb0:  andb RL4,#0x2
13ddb2:  jmpr cc_EQ,0x13ddc0
13ddb4:  movb RL4,#0xfe
13ddb8:  andb 0xe798,RL4
13ddbc:  movb RL4,0xe798
13ddc0:  calls 0x13da32
13ddc4:  movb RL4,0xe797
13ddc8:  cmpb RL4,0x3f8d
13ddcc:  jmpr cc_C,0x13ddfa
13ddce:  movb RL5,0x3f8f
13ddd2:  movb 0xe61b,RL5
13ddd6:  movb RL3,#0xf7
13ddda:  andb 0xe60b,RL3
13ddde:  movb RL2,0xe60b
13dde2:  andb RL2,#0xfb
13dde6:  movb 0xe60b,RL2
13ddea:  calls 0x13e5a2
13ddee:  movb RL4,#0x40
13ddf2:  movb 0xe614,RL4
13ddf6:  jmpa cc_UC,0x13e22a
13ddfa:  jb 0xfd06.0xa,0x13de90
13ddfe:  movb RL4,0xe2c8
13de02:  andb RL4,#0x2
13de04:  jmpr cc_NE,0x13de0e
13de06:  movb RL4,0xe60b
13de0a:  andb RL4,#0x1
13de0c:  jmpr cc_EQ,0x13de90
13de0e:  movb RL4,0x3f93
13de12:  movb 0xe61c,RL4
13de16:  movb RL5,#0x8
13de18:  orb 0xe60b,RL5
13de1c:  movb RL3,0xe60b
13de20:  andb RL3,#0xfb
13de24:  movb 0xe60b,RL3
13de28:  andb RL3,#0x7f
13de2c:  movb 0xe60b,RL3
13de30:  andb RL3,#0xbf
13de34:  movb 0xe60b,RL3
13de38:  movb RL2,#0xfe
13de3c:  andb 0xe612,RL2
13de40:  movb RL1,0xe612
13de44:  movb RL1,0x141
13de48:  andb RL1,#0x4
13de4a:  jmpr cc_EQ,0x13de68
13de4c:  andb RL3,#0x1
13de4e:  jmpr cc_NE,0x13de68
13de50:  jnb 0xfd56.0x2,0x13de5c
13de54:  movb RL3,0x141
13de58:  andb RL3,#0x2
13de5a:  jmpr cc_NE,0x13de68
13de5c:  movb RL4,#0x1
13de5e:  orb 0xe798,RL4
13de62:  movb RL4,0xe798
13de66:  jmpr cc_UC,0x13de80
13de68:  cmpb RL1,#0x0
13de6a:  jmpr cc_NE,0x13de80
13de6c:  movb RL4,0xe60b
13de70:  andb RL4,#0x1
13de72:  jmpr cc_EQ,0x13de80
13de74:  movb RL4,#0xfe
13de78:  andb 0xe798,RL4
13de7c:  movb RL4,0xe798
13de80:  calls 0x13e5a2
13de84:  movb RL4,#0x10
13de88:  movb 0xe614,RL4
13de8c:  jmpa cc_UC,0x13e22a
13de90:  movb RL4,0xe60b
13de94:  andb RL4,#0x1
13de96:  jmpr cc_NE,0x13deca
13de98:  movb RL4,0xe798
13de9c:  andb RL4,#0x1
13de9e:  jmpr cc_EQ,0x13deca
13dea0:  movb RL4,0x3f91
13dea4:  movb 0xe61c,RL4
13dea8:  movb RL5,#0xf7
13deac:  andb 0xe60b,RL5
13deb0:  movb RL3,0xe60b
13deb4:  orb RL3,#0x4
13deb6:  movb 0xe60b,RL3
13deba:  calls 0x13d3f6
13debe:  movb RL4,#0x20
13dec2:  movb 0xe614,RL4
13dec6:  jmpa cc_UC,0x13e22a
13deca:  movb RL4,0xe798
13dece:  andb RL4,#0x1
13ded0:  jmpr cc_NE,0x13df1a
13ded2:  calls 0x13dad2
13ded6:  movb RL4,0x3f94
13deda:  movb 0xe61c,RL4
13dede:  movb RL5,#0xf7
13dee2:  andb 0xe60b,RL5
13dee6:  movb RL3,0xe60b
13deea:  andb RL3,#0xfb
13deee:  movb 0xe60b,RL3
13def2:  movb 0xe611,0xff1c
13def6:  movb 0xe610,0xff1c
13defa:  movb 0xe60f,0xff1c
13defe:  movb 0xe60e,0xff1c
13df02:  movb 0xe60d,0xff1c
13df06:  movb 0xe60c,0xff1c
13df0a:  calls 0x13e5a2
13df0e:  movb RL4,#0x30
13df12:  movb 0xe614,RL4
13df16:  jmpa cc_UC,0x13e22a
13df1a:  movb RL4,#0xf7
13df1e:  andb 0xe60b,RL4
13df22:  movb RL4,0xe60b
13df26:  andb RL4,#0xfb
13df2a:  movb 0xe60b,RL4
13df2e:  movb RL5,0x141
13df32:  andb RL5,#0x4
13df34:  jmpr cc_NE,0x13df48
13df36:  andb RL4,#0x1
13df38:  jmpr cc_EQ,0x13df48
13df3a:  movb RL4,#0xfe
13df3e:  andb 0xe798,RL4
13df42:  movb RL4,0xe798
13df46:  jmpr cc_UC,0x13df52
13df48:  movb RL4,#0x1
13df4a:  orb 0xe798,RL4
13df4e:  movb RL4,0xe798
13df52:  calls 0x13e5a2
13df56:  movb RL4,#0x40
13df5a:  movb 0xe614,RL4
13df5e:  jmpa cc_UC,0x13e22a
13df62:  movbz r4,0xe612
13df66:  and r4,#0x1
13df68:  jmpr cc_EQ,0x13df94
13df6a:  movb RL4,0x3f91
13df6e:  movb 0xe61c,RL4
13df72:  movb RL5,#0xf7
13df76:  andb 0xe60b,RL5
13df7a:  movb RL3,0xe60b
13df7e:  orb RL3,#0x4
13df80:  movb 0xe60b,RL3
13df84:  calls 0x13d3f6
13df88:  movb RL4,#0x20
13df8c:  movb 0xe614,RL4
13df90:  jmpa cc_UC,0x13e22a
13df94:  movb RL4,0xe61c
13df98:  jmpa cc_NE,0x13e22a
13df9c:  movb RL5,#0xfe
13dfa0:  andb 0xe612,RL5
13dfa4:  movb RL3,0xe612
13dfa8:  movb RL2,#0xf7
13dfac:  andb 0xe60b,RL2
13dfb0:  movb RL1,0xe60b
13dfb4:  andb RL1,#0xfb
13dfb8:  movb 0xe60b,RL1
13dfbc:  calls 0x13e5a2
13dfc0:  movb RL4,#0x40
13dfc4:  movb 0xe614,RL4
13dfc8:  jmpa cc_UC,0x13e22a
13dfcc:  movb RL4,0xe60b
13dfd0:  andb RL4,#0x10
13dfd4:  jmpr cc_EQ,0x13e002
13dfd6:  movb RL4,0xe612
13dfda:  andb RL4,#0x40
13dfde:  jmpr cc_EQ,0x13dfea
13dfe0:  movb RL4,0xe612
13dfe4:  andb RL4,#0x20
13dfe8:  jmpr cc_NE,0x13e002
13dfea:  movb RL4,0x3f92
13dfee:  movb 0xe61a,RL4
13dff2:  movb RL5,#0x40
13dff6:  orb 0xe612,RL5
13dffa:  movb RL3,0xe612
13dffe:  calls 0x13e5a2
13e002:  movbz r4,0xe60b
13e006:  and r4,#0x10
13e00a:  jmpr cc_EQ,0x13e016
13e00c:  movb RL4,#0x20
13e010:  orb 0xe612,RL4
13e014:  jmpr cc_UC,0x13e01e
13e016:  movb RL4,#0xdf
13e01a:  andb 0xe612,RL4
13e01e:  movb RL4,0xe61a
13e022:  jmpr cc_NE,0x13e028
13e024:  calls 0x13e5a2
13e028:  mov r12,0xe616
13e02c:  mov r13,0xe618
13e030:  calls 0x13d3e2
13e034:  cmpb RL4,#0x0
13e036:  jmpr cc_EQ,0x13e0d8
13e038:  movb RL4,0x3f94
13e03c:  movb 0xe61c,RL4
13e040:  movb RL5,#0xfe
13e044:  andb 0xe798,RL5
13e048:  movb RL3,0xe798
13e04c:  movb RL2,#0xf7
13e050:  andb 0xe60b,RL2
13e054:  movb RL1,0xe60b
13e058:  andb RL1,#0xfb
13e05c:  movb 0xe60b,RL1
13e060:  movb RL4,0xe612
13e064:  andb RL4,#0x1
13e066:  jmpr cc_EQ,0x13e0a4
13e068:  andb RL1,#0x1
13e06a:  jmpr cc_NE,0x13e078
13e06c:  cmpb RL1,#0x0
13e06e:  jmpr cc_NE,0x13e0a4
13e070:  movb RL4,0xe2c8
13e074:  andb RL4,#0x2
13e076:  jmpr cc_EQ,0x13e0a4
13e078:  movb RL7,#0x0
13e07a:  mov r1,#0xe60c
13e07e:  movbz r4,RL7
13e080:  add r1,r4
13e082:  mov r2,#0xe620
13e086:  movbz r4,RL7
13e088:  add r2,r4
13e08a:  movb [r2],[r1]
13e08c:  movb RL4,[r2]
13e08e:  cplb RL4
13e090:  movbz r5,RL7
13e092:  movb [r5+#0xe626],RL4
13e096:  movb RL4,#0x0
13e098:  movb [r1],RL4
13e09a:  addb RL7,#0x1
13e09c:  cmpb RL7,#0x6
13e09e:  jmpr cc_C,0x13e07a
13e0a0:  calls 0x13e4f0
13e0a4:  movb RL4,#0x7f
13e0a8:  andb 0xe60b,RL4
13e0ac:  movb RL4,0xe60b
13e0b0:  andb RL4,#0xbf
13e0b4:  movb 0xe60b,RL4
13e0b8:  movb RL5,#0xfe
13e0bc:  andb 0xe612,RL5
13e0c0:  movb RL3,0xe612
13e0c4:  calls 0x13e5a2
13e0c8:  movb RL4,#0x30
13e0cc:  movb 0xe614,RL4
13e0d0:  calls 0x13da72
13e0d4:  jmpa cc_UC,0x13e22a
13e0d8:  movb RL4,0xe61c
13e0dc:  jmpa cc_NE,0x13e22a
13e0e0:  movb RL5,#0xf7
13e0e4:  andb 0xe60b,RL5
13e0e8:  movb RL3,0xe60b
13e0ec:  andb RL3,#0xfb
13e0f0:  movb 0xe60b,RL3
13e0f4:  movb 0xe61a,0xff1c
13e0f8:  calls 0x13e5a2
13e0fc:  movb RL4,#0x40
13e100:  movb 0xe614,RL4
13e104:  jmpa cc_UC,0x13e22a
13e108:  movb RL6,#0x0
13e10a:  mov r8,#0x0
13e10c:  jmpr cc_UC,0x13e126
13e10e:  movbz r4,RL6
13e110:  movb RL5,[r4+#0xe60c]
13e114:  movbz r4,RL6
13e116:  movb RL3,[r4+#0xe620]
13e11a:  cmpb RL5,RL3
13e11c:  jmpr cc_NE,0x13e124
13e11e:  mov r4,r8
13e120:  addb RL4,#0x1
13e122:  mov r8,r4
13e124:  addb RL6,#0x1
13e126:  cmpb RL6,#0x6
13e128:  jmpr cc_C,0x13e10e
13e12a:  mov r4,r8
13e12c:  cmpb RL4,#0x6
13e12e:  jmpr cc_NE,0x13e1ae
13e130:  movb RL4,0xe60b
13e134:  andb RL4,#0x20
13e138:  jmpr cc_EQ,0x13e1ae
13e13a:  movb RL4,0xe612
13e13e:  andb RL4,#0x1
13e140:  jmpr cc_EQ,0x13e1ae
13e142:  movb RL6,#0x0
13e144:  movb RL4,#0x0
13e146:  movbz r5,RL6
13e148:  movb [r5+#0xe60c],RL4
13e14c:  mov r1,#0xe620
13e150:  movbz r5,RL6
13e152:  add r1,r5
13e154:  movb [r1],RL4
13e156:  movb RL4,[r1]
13e158:  cplb RL4
13e15a:  movbz r5,RL6
13e15c:  movb [r5+#0xe626],RL4
13e160:  addb RL6,#0x1
13e162:  cmpb RL6,#0x6
13e164:  jmpr cc_C,0x13e144
13e166:  calls 0x13e4f0
13e16a:  movb RL4,#0x1
13e16c:  orb 0xe798,RL4
13e170:  movb RL4,0xe798
13e174:  movb RL5,#0xf7
13e178:  andb 0xe60b,RL5
13e17c:  movb RL3,0xe60b
13e180:  andb RL3,#0xfb
13e184:  movb 0xe60b,RL3
13e188:  andb RL3,#0x7f
13e18c:  movb 0xe60b,RL3
13e190:  andb RL3,#0xbf
13e194:  movb 0xe60b,RL3
13e198:  movb RL2,#0xfe
13e19c:  andb 0xe612,RL2
13e1a0:  movb RL1,0xe612
13e1a4:  movb RL4,#0x40
13e1a8:  movb 0xe614,RL4
13e1ac:  jmpr cc_UC,0x13e22a
13e1ae:  movb RL4,0xe61c
13e1b2:  jmpr cc_NE,0x13e22a
13e1b4:  movb RL5,#0xf7
13e1b8:  andb 0xe60b,RL5
13e1bc:  movb RL3,0xe60b
13e1c0:  andb RL3,#0xfb
13e1c4:  movb 0xe60b,RL3
13e1c8:  movb RL2,#0x40
13e1cc:  movb 0xe614,RL2
13e1d0:  jmpr cc_UC,0x13e22a
13e1d2:  movb RL4,0xe61b
13e1d6:  jmpr cc_NE,0x13e22a
13e1d8:  movb RL5,0xe797
13e1dc:  cmpb RL5,0x3f8d
13e1e0:  jmpr cc_C,0x13e22a
13e1e2:  movb RL3,0xe612
13e1e6:  andb RL3,#0x80
13e1ea:  jmpr cc_NE,0x13e22a
13e1ec:  calls 0x13dab8
13e1f0:  movb RL4,#0x80
13e1f4:  orb 0xe612,RL4
13e1f8:  movb RL4,0xe612
13e1fc:  jmpr cc_UC,0x13e22a
13e1fe:  movb RL4,0xe61d
13e202:  jmpr cc_NE,0x13e22a
13e204:  movb RL5,#0x1
13e206:  orb 0xe798,RL5
13e20a:  movb RL3,0xe798
13e20e:  movbz r4,0xe612
13e212:  and r4,#0x10
13e216:  jmpr cc_EQ,0x13e22a
13e218:  mov r12,#0x3
13e21a:  calls 0x13820e
13e21e:  movb RL4,#0xef
13e222:  andb 0xe612,RL4
13e226:  movb RL4,0xe612
13e22a:  jnb 0xfd4c.0xa,0x13e232
13e22e:  calls 0x13db0e
13e232:  mov r6,[r0+]
13e234:  mov r7,[r0+]
13e236:  mov r8,[r0+]
13e238:  rets

;;;; immo_alt_rx_unpack @ 13e23a  callers: 12a966
13e23a:  mov [-r0],r7
13e23c:  mov [-r0],r6
13e23e:  movbz r4,0x13e
13e242:  and r4,#0x20
13e246:  jmpa cc_EQ,0x13e404
13e24a:  movbz r4,0xf69c
13e24e:  and r4,#0x1
13e250:  bmovn 0xff10.0x6,0xff10.0x3
13e254:  jnb 0xff10.0x6,0x13e260
13e258:  movb RL4,#0x4
13e25a:  orb 0xe612,RL4
13e25e:  jmpr cc_UC,0x13e268
13e260:  movb RL4,#0xfb
13e264:  andb 0xe612,RL4
13e268:  movbz r4,0xf69c
13e26c:  and r4,#0x2
13e26e:  bmovn 0xff10.0x6,0xff10.0x3
13e272:  jnb 0xff10.0x6,0x13e280
13e276:  movb RL4,#0x10
13e27a:  orb 0xe60b,RL4
13e27e:  jmpr cc_UC,0x13e288
13e280:  movb RL4,#0xef
13e284:  andb 0xe60b,RL4
13e288:  movbz r4,0xf69c
13e28c:  and r4,#0x4
13e28e:  bmovn 0xff10.0x6,0xff10.0x3
13e292:  jnb 0xff10.0x6,0x13e29e
13e296:  movb RL4,#0x2
13e298:  orb 0xe612,RL4
13e29c:  jmpr cc_UC,0x13e2a6
13e29e:  movb RL4,#0xfd
13e2a2:  andb 0xe612,RL4
13e2a6:  movbz r4,0xf69c
13e2aa:  and r4,#0x8
13e2ae:  bmovn 0xff10.0x6,0xff10.0x3
13e2b2:  jnb 0xff10.0x6,0x13e2be
13e2b6:  movb RL4,#0x8
13e2b8:  orb 0xe612,RL4
13e2bc:  jmpr cc_UC,0x13e2c6
13e2be:  movb RL4,#0xf7
13e2c2:  andb 0xe612,RL4
13e2c6:  movbz r4,0xf69c
13e2ca:  and r4,#0x10
13e2ce:  bmovn 0xff10.0x6,0xff10.0x3
13e2d2:  jnb 0xff10.0x6,0x13e2e0
13e2d6:  movb RL4,#0x20
13e2da:  orb 0xe60b,RL4
13e2de:  jmpr cc_UC,0x13e2e8
13e2e0:  movb RL4,#0xdf
13e2e4:  andb 0xe60b,RL4
13e2e8:  movbz r4,0xe612
13e2ec:  and r4,#0x2
13e2ee:  jmpa cc_EQ,0x13e404
13e2f2:  movb RL4,0xe612
13e2f6:  andb RL4,#0x1
13e2f8:  jmpr cc_NE,0x13e360
13e2fa:  movb RL4,0xe612
13e2fe:  andb RL4,#0x8
13e302:  jmpr cc_EQ,0x13e360
13e304:  movb RL4,0xe60b
13e308:  andb RL4,#0x10
13e30c:  jmpr cc_EQ,0x13e360
13e30e:  movbz r4,0xe612
13e312:  and r4,#0x4
13e314:  jmpr cc_EQ,0x13e334
13e316:  movb RL4,#0x80
13e31a:  orb 0xe60b,RL4
13e31e:  movb RL4,0xe60b
13e322:  movb RL5,0xf6a0
13e326:  movb 0xe610,RL5
13e32a:  movb RL3,0xf69f
13e32e:  movb 0xe611,RL3
13e332:  jmpr cc_UC,0x13e360
13e334:  movb RL4,#0x40
13e338:  orb 0xe60b,RL4
13e33c:  movb RL4,0xe60b
13e340:  movb RL5,0xf6a0
13e344:  movb 0xe60c,RL5
13e348:  movb RL3,0xf69f
13e34c:  movb 0xe60d,RL3
13e350:  movb RL2,0xf69e
13e354:  movb 0xe60e,RL2
13e358:  movb RL1,0xf69d
13e35c:  movb 0xe60f,RL1
13e360:  movb RL4,0xe60b
13e364:  andb RL4,#0x80
13e368:  jmpr cc_EQ,0x13e3b8
13e36a:  movb RL4,0xe60b
13e36e:  andb RL4,#0x40
13e372:  jmpr cc_EQ,0x13e3b8
13e374:  movb RL6,#0x0
13e376:  movb RL7,#0x0
13e378:  jmpr cc_UC,0x13e384
13e37a:  movbz r4,RL6
13e37c:  movb RL5,[r4+#0xe60c]
13e380:  orb RL7,RL5
13e382:  addb RL6,#0x1
13e384:  cmpb RL6,#0x6
13e386:  jmpr cc_C,0x13e37a
13e388:  cmpb RL7,#0x0
13e38a:  jmpr cc_EQ,0x13e398
13e38c:  movb RL4,#0x1
13e38e:  orb 0xe612,RL4
13e392:  movb RL4,0xe612
13e396:  jmpr cc_UC,0x13e3b8
13e398:  movb RL4,#0xfe
13e39c:  andb 0xe612,RL4
13e3a0:  movb RL4,0xe612
13e3a4:  movb RL5,#0x7f
13e3a8:  andb 0xe60b,RL5
13e3ac:  movb RL3,0xe60b
13e3b0:  andb RL3,#0xbf
13e3b4:  movb 0xe60b,RL3
13e3b8:  movb RL4,0xe612
13e3bc:  andb RL4,#0x8
13e3c0:  jmpr cc_NE,0x13e404
13e3c2:  movb RL4,0xe60b
13e3c6:  andb RL4,#0x20
13e3ca:  jmpr cc_NE,0x13e404
13e3cc:  movb RL4,0xe612
13e3d0:  andb RL4,#0x4
13e3d2:  jmpr cc_NE,0x13e404
13e3d4:  movbz r4,0xf69f
13e3d8:  shl r4,#0x8
13e3da:  movbz r5,0xf6a0
13e3de:  or r5,r4
13e3e0:  mov r10,r5
13e3e2:  mov r11,#0x0
13e3e4:  movbz r4,0xf69e
13e3e8:  mov r5,#0x0
13e3ea:  mov r5,r4
13e3ec:  mov r4,0xff1c
13e3f0:  or r10,r4
13e3f2:  or r11,r5
13e3f4:  and r10,#0xffff
13e3f8:  and r11,#0xf
13e3fc:  mov 0xe616,r10
13e400:  mov 0xe618,r11
13e404:  mov r6,[r0+]
13e406:  mov r7,[r0+]
13e408:  rets

;;;; immo_alt_build_tx @ 13e40a  callers: 12abf6
13e40a:  movbz r4,0x13e
13e40e:  and r4,#0x20
13e412:  jmpr cc_EQ,0x13e4ee
13e414:  movbz r4,0xe60b
13e418:  and r4,#0x4
13e41a:  bmovn 0xff10.0x6,0xff10.0x3
13e41e:  movb RL4,#0x0
13e420:  bmov r4.0x0,0xff10.0x6
13e424:  movbz r5,0xe60b
13e428:  and r5,#0x8
13e42c:  bmovn 0xff10.0x6,0xff10.0x3
13e430:  mov r5,#0x0
13e432:  bmov r5.0x0,0xff10.0x6
13e436:  shl r5,#0x1
13e438:  orb RL4,RL5
13e43a:  movbz r5,0xe798
13e43e:  and r5,#0x1
13e440:  bmovn 0xff10.0x6,0xff10.0x3
13e444:  mov r5,#0x0
13e446:  bmov r5.0x0,0xff10.0x6
13e44a:  shl r5,#0x2
13e44c:  orb RL4,RL5
13e44e:  movb 0xf690,RL4
13e452:  movbz r4,0xe60b
13e456:  and r4,#0x4
13e458:  jmpr cc_EQ,0x13e4be
13e45a:  movbz r4,0xe5e6
13e45e:  shl r4,#0x4
13e460:  movbz r5,0xe5e5
13e464:  shr r5,#0x4
13e466:  orb RL4,RL5
13e468:  movb 0xf691,RL4
13e46c:  movbz r4,0xe5e5
13e470:  shl r4,#0x4
13e472:  movbz r5,0xe5e4
13e476:  shr r5,#0x4
13e478:  orb RL4,RL5
13e47a:  movb 0xf692,RL4
13e47e:  movbz r4,0xe5e4
13e482:  shl r4,#0x4
13e484:  movbz r5,0xe5e3
13e488:  shr r5,#0x4
13e48a:  orb RL4,RL5
13e48c:  movb 0xf693,RL4
13e490:  movbz r4,0xe5e3
13e494:  shl r4,#0x4
13e496:  movbz r5,0xe5e2
13e49a:  shr r5,#0x4
13e49c:  orb RL4,RL5
13e49e:  movb 0xf694,RL4
13e4a2:  movbz r4,0xe5e2
13e4a6:  shl r4,#0x4
13e4a8:  mov r5,0xe5ee
13e4ac:  shr r5,#0x8
13e4ae:  orb RL4,RL5
13e4b0:  movb 0xf695,RL4
13e4b4:  movb RL5,0xe5ee
13e4b8:  movb 0xf696,RL5
13e4bc:  rets
13e4be:  movb RL4,0xe5e7
13e4c2:  movb 0xf691,RL4
13e4c6:  movb RL5,0xe5e8
13e4ca:  movb 0xf692,RL5
13e4ce:  movb RL3,0xe5e9
13e4d2:  movb 0xf693,RL3
13e4d6:  movb RL2,0xe5ea
13e4da:  movb 0xf694,RL2
13e4de:  movb RL1,0xe5eb
13e4e2:  movb 0xf695,RL1
13e4e6:  movb RL4,0xe5ec
13e4ea:  movb 0xf696,RL4
13e4ee:  rets

;;;; immo_alt_check_stored @ 13e4f0  callers: 13d8ae 13959a 13dd06
13e4f0:  mov [-r0],r9
13e4f2:  mov [-r0],r7
13e4f4:  mov [-r0],r6
13e4f6:  movbz r4,0x13e
13e4fa:  and r4,#0x20
13e4fe:  jmpr cc_EQ,0x13e57a
13e500:  movb RL6,#0x0
13e502:  bclr r9.0x0
13e504:  movb RL7,#0x0
13e506:  jmpr cc_UC,0x13e524
13e508:  mov r1,#0xe620
13e50c:  movbz r4,RL6
13e50e:  add r1,r4
13e510:  orb RL7,[r1]
13e512:  movbz r4,RL6
13e514:  movb RL5,[r4+#0xe626]
13e518:  movb RL4,[r1]
13e51a:  cplb RL4
13e51c:  cmpb RL5,RL4
13e51e:  jmpr cc_EQ,0x13e522
13e520:  bset r9.0x0
13e522:  addb RL6,#0x1
13e524:  cmpb RL6,#0x6
13e526:  jmpr cc_C,0x13e508
13e528:  jnb r9.0x0,0x13e540
13e52c:  movb RL4,#0x2
13e52e:  orb 0xe2c8,RL4
13e532:  movb RL4,0xe2c8
13e536:  andb RL4,#0xfe
13e53a:  movb 0xe2c8,RL4
13e53e:  jmpr cc_UC,0x13e57a
13e540:  movb RL4,#0xfd
13e544:  andb 0xe2c8,RL4
13e548:  movb RL4,0xe2c8
13e54c:  cmpb RL7,#0x0
13e54e:  jmpr cc_EQ,0x13e564
13e550:  orb RL4,#0x1
13e552:  movb 0xe2c8,RL4
13e556:  movb RL5,#0xfe
13e55a:  andb 0xe60b,RL5
13e55e:  movb RL3,0xe60b
13e562:  jmpr cc_UC,0x13e57a
13e564:  movb RL4,#0xfe
13e568:  andb 0xe2c8,RL4
13e56c:  movb RL4,0xe2c8
13e570:  movb RL5,#0x1
13e572:  orb 0xe60b,RL5
13e576:  movb RL3,0xe60b
13e57a:  mov r6,[r0+]
13e57c:  mov r7,[r0+]
13e57e:  mov r9,[r0+]
13e580:  rets

;;;; immo_alt_is_authorized @ 13e582  callers: 129b84 128ab4 128af0 12e48e 13bad2 129302
13e582:  movb RL4,0xe5d0
13e586:  cmpb RL4,#0xf0
13e58a:  jmpr cc_NE,0x13e590
13e58c:  movb RL4,#0x0
13e58e:  rets
13e590:  movb RL4,0xe5d0
13e594:  cmpb RL4,#0xf
13e598:  jmpr cc_NE,0x13e59e
13e59a:  movb RL4,#0x1
13e59c:  rets
13e59e:  movb RL4,#0x0
13e5a0:  rets

;;;; immo_alt_apply_authorize @ 13e5a2  callers: 13dd06
13e5a2:  movb RL4,0xe61a
13e5a6:  jmpr cc_NE,0x13e5b0
13e5a8:  movb RL5,0xe798
13e5ac:  andb RL5,#0x1
13e5ae:  jmpr cc_NE,0x13e5d4
13e5b0:  movb RL4,#0xf0
13e5b4:  movb 0xe5d0,RL4
13e5b8:  calls 0x12abfc
13e5bc:  cmpb RL4,#0x0
13e5be:  jmpr cc_NE,0x13e5f4
13e5c0:  movb RL4,0xe613
13e5c4:  cmpb RL4,0xe5d0
13e5c8:  jmpr cc_EQ,0x13e5f4
13e5ca:  calls 0x118748
13e5ce:  calls 0x12e4fc
13e5d2:  jmpr cc_UC,0x13e5f4
13e5d4:  movb RL4,#0xf
13e5d6:  movb 0xe5d0,RL4
13e5da:  calls 0x12abfc
13e5de:  cmpb RL4,#0x0
13e5e0:  jmpr cc_NE,0x13e5f4
13e5e2:  movb RL4,0xe613
13e5e6:  cmpb RL4,0xe5d0
13e5ea:  jmpr cc_EQ,0x13e5f4
13e5ec:  calls 0x12e4f6
13e5f0:  calls 0x118740
13e5f4:  movb RL4,0xe5d0
13e5f8:  movb 0xe613,RL4
13e5fc:  rets

;;;; in_clear_debounce @ 13e5fe  callers: 
13e5fe:  bclr 0xfd68.0x8
13e600:  bclr 0xfd4c.0xc
13e602:  movb 0xe2ca,0xff1c
13e606:  rets

;;;; out_clear_fd76_2_fdd6_5 @ 13e608  callers: 138da6
13e608:  bclr 0xfd76.0x2
13e60a:  bclr 0xfdd6.0x5
13e60c:  rets

;;;; in_debounce_p29 @ 13e60e  callers: 139276
13e60e:  bmovn 0xfd68.0x8,0xfdb8.0x9
13e612:  jmpr cc_NE,0x13e634
13e614:  jb 0xfd4c.0xc,0x13e634
13e618:  movb RL4,0xe2ca
13e61c:  cmpb RL4,#0x3
13e61e:  jmpr cc_NC,0x13e628
13e620:  addb RL4,#0x1
13e622:  movb 0xe2ca,RL4
13e626:  rets
13e628:  bset 0xfd4c.0xc
13e62a:  movb 0xe2ca,0xff1c
13e62e:  bset 0xfd76.0x2
13e630:  bset 0xfdd6.0x5
13e632:  rets
13e634:  jb 0xfd68.0x8,0x13e654
13e638:  jnb 0xfd4c.0xc,0x13e654
13e63c:  movb RL4,0xe2ca
13e640:  cmpb RL4,#0x3
13e642:  jmpr cc_NC,0x13e64c
13e644:  addb RL4,#0x1
13e646:  movb 0xe2ca,RL4
13e64a:  rets
13e64c:  bclr 0xfd4c.0xc
13e64e:  movb 0xe2ca,0xff1c
13e652:  rets
13e654:  movb 0xe2ca,0xff1c
13e658:  rets

;;;; lib_interp1d_u8_equidistant @ 13e65a  callers: 12dcfc 1343ce 1327f2 13962e 131f94 13a41c 13c0a2 130bc4 12d02e 12690e 13a692 13bca6 139dea 13a0de 12c0f6 132368 13198a 130e64 12e526 130812 137efe 12d9a8 13878c 13c18c 139eda 12d136 129196 138380 1323ce 136d7e 12d526 132584 13b0c8 13c344 129608 12df74 12f470 1239be 13075c 12d494 13e69a 1328ca 138526 13c884 13a018 139a56 13c390 137dea 13b542 129108 12962c 128d58 13c744 129020 13c35a 137422 13253c 13b9a8 13847a 13094c 13adfa 137b70 128b9c 13227c 12eb74 12e1f6 1337b4 136006 12d18e 1382cc 12555a 13a2d6 12d726 12cda8 1325ea 137d40 12bb72
13e65a:  mov r4,r14
13e65c:  movbz r4,RL4
13e65e:  movb RL5,[r13]
13e660:  movbz r5,RL5
13e662:  mov 0xfe0e,r4
13e666:  divu r5
13e668:  mov r4,0xfe0e
13e66c:  add r12,r4
13e66e:  movb RL4,[r12]
13e670:  movbz r4,RL4
13e672:  movb RL5,[r12+#0x1]
13e676:  movbz r5,RL5
13e678:  movb RL3,[r12]
13e67a:  movbz r2,RL3
13e67c:  sub r5,r2
13e67e:  mov r2,0xfe0c
13e682:  mul r5,r2
13e684:  mov r5,0xfe0e
13e688:  movb RL3,[r13]
13e68a:  movbz r2,RL3
13e68c:  mov 0xfe0e,r5
13e690:  div r2
13e692:  mov r5,0xfe0e
13e696:  add r4,r5
13e698:  rets

;;;; lib_interp2d_u8_equidistant @ 13e69a  callers: 13a692 12b9fe 126b92 13656a 128d58 131052 129020
13e69a:  mov [-r0],r15
13e69c:  mov [-r0],r14
13e69e:  mov [-r0],r13
13e6a0:  mov [-r0],r12
13e6a2:  mov [-r0],r6
13e6a4:  mov [-r0],r7
13e6a6:  mov [-r0],r8
13e6a8:  mov [-r0],r9
13e6aa:  mov r4,r14
13e6ac:  movbz r4,RL4
13e6ae:  movb RL5,[r13]
13e6b0:  movbz r5,RL5
13e6b2:  mov 0xfe0e,r4
13e6b6:  divu r5
13e6b8:  mov r4,0xfe0e
13e6bc:  mov r7,r4
13e6be:  mov r6,0xfe0c
13e6c2:  mov r8,#0x100
13e6c6:  movb RL4,[r13+#0x1]
13e6ca:  movbz r4,RL4
13e6cc:  mov 0xfe0e,r8
13e6d0:  div r4
13e6d2:  mov r8,0xfe0e
13e6d6:  add r8,#0x1
13e6d8:  mov r4,r7
13e6da:  mul r4,r8
13e6dc:  mov r4,0xfe0e
13e6e0:  mov r5,[r0+#0x8]
13e6e4:  add r5,r4
13e6e6:  mov [r0+#0x8],r5
13e6ea:  mov r12,r5
13e6ec:  mov r13,[r0+#0xa]
13e6f0:  add r13,#0x1
13e6f2:  movb RL4,[r0+#0xe]
13e6f6:  movbz r14,RL4
13e6f8:  calls 0x13e65a
13e6fc:  movbz r9,RL4
13e6fe:  mov r4,[r0+#0x8]
13e702:  add r4,r8
13e704:  mov [r0+#0x8],r4
13e708:  mov r12,r4
13e70a:  mov r13,[r0+#0xa]
13e70e:  add r13,#0x1
13e710:  movb RL4,[r0+#0xe]
13e714:  movbz r14,RL4
13e716:  calls 0x13e65a
13e71a:  movbz r4,RL4
13e71c:  sub r4,r9
13e71e:  mul r4,r6
13e720:  mov r4,0xfe0e
13e724:  mov r5,[r0+#0xa]
13e728:  movb RL3,[r5]
13e72a:  movbz r2,RL3
13e72c:  mov 0xfe0e,r4
13e730:  div r2
13e732:  mov r4,0xfe0e
13e736:  add r4,r9
13e738:  mov r9,[r0+]
13e73a:  mov r8,[r0+]
13e73c:  mov r7,[r0+]
13e73e:  mov r6,[r0+]
13e740:  add r0,#0x8
13e744:  rets

;;;; lib_axis_save_x @ 13e746  callers: 126b92 13062a 1343ce 129a8a 13a08c 12ed3a 13b542 12a65a 13656a 12c0f6 12f976 12b6aa 125dbe 1239be 12bb72
13e746:  mov r4,0xf7b2
13e74a:  mov 0xf7b0,r4
13e74e:  mov r5,0xf7b4
13e752:  mov 0xf7ae,r5
13e756:  movb RL4,0xf7b6
13e75a:  movb 0xf687,RL4
13e75e:  bmov 0xfd4c.0xd,0xfd4c.0xf
13e762:  rets

;;;; lib_axis_restore_x @ 13e764  callers: 126d16
13e764:  mov r4,0xf7b0
13e768:  mov 0xf7b2,r4
13e76c:  mov r5,0xf7ae
13e770:  mov 0xf7b4,r5
13e774:  movb RL4,0xf687
13e778:  movb 0xf7b6,RL4
13e77c:  bmov 0xfd4c.0xf,0xfd4c.0xd
13e780:  rets

;;;; hw_init_cc28_dash_pwm @ 13e782  callers: 12b2bc
13e782:  bset 0xffd0.0x4
13e784:  extr #0x1
13e786:  bclr 0xf1d2.0x4
13e788:  bset 0xffd2.0x4
13e78a:  bclr 0xfd64.0xe
13e78c:  bset 0xfd66.0x0
13e78e:  bclr 0xfd66.0x1
13e790:  mov r4,0xe3ae
13e794:  mov 0xfa22,r4
13e798:  mov r5,0xe3ac
13e79c:  mov 0xfa24,r5
13e7a0:  mov r2,0xfc96
13e7a4:  mov 0xfa26,r2
13e7a8:  bfldl 0xff28,#0xf,#0x0
13e7ac:  mov r3,0xf052
13e7b0:  add r3,0xfa22
13e7b4:  mov 0xfe78,r3
13e7b8:  extr #0x1
13e7ba:  mov 0xf178,#0x10
13e7be:  bfldl 0xff28,#0xf,#0xe
13e7c2:  extr #0x1
13e7c4:  bset 0xf178.0x6
13e7c6:  rets

;;;; hw_cc28_irq_disable @ 13e7c8  callers: 12b03e 118650
13e7c8:  extr #0x1
13e7ca:  bclr 0xf178.0x6
13e7cc:  rets

;;;; stub_ret_12ffd0 @ 13e7ce  callers: 13299c
13e7ce:  nop
13e7d0:  nop
13e7d2:  rets

;;;; stub_ret_12ffd6 @ 13e7d4  callers: 132b66
13e7d4:  nop
13e7d6:  nop
13e7d8:  rets

;;;; stub_ret_12ffdc @ 13e7da  callers: 13299c
13e7da:  nop
13e7dc:  nop
13e7de:  rets

;;;; stub_ret_12ffe2 @ 13e7e0  callers: 132b66
13e7e0:  nop
13e7e2:  nop
13e7e4:  rets

;;;; crank_cc15_capture_ready @ 13e7e6  callers: 13299c 132c12
13e7e6:  jb 0xfd64.0xc,0x13e7ee
13e7ea:  bclr 0xff96.0x7
13e7ec:  bset 0xfd64.0xc
13e7ee:  jnb 0xff96.0x7,0x13e7fa
13e7f2:  jb 0xfdcc.0x8,0x13e7fa
13e7f6:  movb RL4,#0x1
13e7f8:  rets
13e7fa:  movb RL4,#0x0
13e7fc:  rets

;;;; os_reset_clean @ 13e7fe  callers: 121a54 13dba0 12aa6c
13e7fe:  calls 0x13e80a
13e802:  srst
13e806:  jmpr cc_UC,0x13e802

;;;; os_nop_stub @ 13e808  callers: 
13e808:  rets

;;;; os_run_marker_clear @ 13e80a  callers: 13e7fe
13e80a:  mov r4,#0x0
13e80c:  mov 0xe7b0,r4
13e810:  mov r5,#0x0
13e812:  mov 0xe7b2,r5
13e816:  rets

;;;; nv_check_eep_wrap @ 13e818  callers: 1387c6
13e818:  calls 0x118e2a
13e81c:  jnb 0xff10.0x6,0x13e824
13e820:  bset 0xff10.0x6
13e822:  rets
13e824:  bclr 0xff10.0x6
13e826:  rets

;;;; lib_clr_usr0 @ 13e828  callers: 1387c6 138cee
13e828:  bclr 0xff10.0x6
13e82a:  rets

;;;; os_reinit_idle_crank_wdt @ 13e82c  callers: 138d7a 138bde
13e82c:  calls 0x118daa
13e830:  calls 0x13ea16
13e834:  calls 0x11bda0
13e838:  rets

;;;; kwp_clear_proto_flags @ 13e83a  callers: 1387c6
13e83a:  calls 0x11bd96
13e83e:  nop
13e840:  nop
13e842:  rets

;;;; os_clear_diag_counters @ 13e844  callers: 138d7a 138d50 138bde
13e844:  calls 0x13ea0c
13e848:  calls 0x13ecba
13e84c:  calls 0x117d84
13e850:  calls 0x11a1e8
13e854:  nop
13e856:  nop
13e858:  rets

;;;; out_ign_knock_off @ 13e85a  callers: 129988
13e85a:  bclr 0xffd4.0x7
13e85c:  mov r12,#0x80
13e860:  calls 0x117e14
13e864:  bclr 0xfd06.0xa
13e866:  calls 0x118c82
13e86a:  nop
13e86c:  nop
13e86e:  rets

;;;; os_hook_power_on @ 13e870  callers: 1287de
13e870:  jb 0xfd56.0x1,0x13e89a
13e874:  calls 0x118c04
13e878:  calls 0x118f70
13e87c:  extp 0x0, #0x2
13e880:  mov r4,0x21e
13e884:  mov r5,0x220
13e888:  calls 0x13ed60
13e88c:  bset 0xffc2.0x1
13e88e:  bset 0xffc2.0x2
13e890:  bset 0xffc2.0xd
13e892:  bset 0xffc2.0xe
13e894:  bset 0xffc2.0xb
13e896:  bset 0xffc2.0xc
13e898:  jmpr cc_UC,0x13e89c
13e89a:  bclr 0xfd56.0x1
13e89c:  nop
13e89e:  nop
13e8a0:  rets

;;;; os_hook_power_down @ 13e8a2  callers: 1287de
13e8a2:  calls 0x118c28
13e8a6:  bclr 0xffc2.0xd
13e8a8:  bclr 0xffc2.0xe
13e8aa:  bclr 0xffc2.0xb
13e8ac:  bclr 0xffc2.0xc
13e8ae:  bclr 0xffc2.0x1
13e8b0:  bclr 0xffc2.0x2
13e8b2:  nop
13e8b4:  nop
13e8b6:  rets

;;;; os_hook_task9_ph0 @ 13e8b8  callers: 139276
13e8b8:  calls 0x11bd84
13e8bc:  calls 0x117f1e
13e8c0:  calls 0x1187dc
13e8c4:  calls 0x118f80
13e8c8:  nop
13e8ca:  nop
13e8cc:  rets

;;;; os_hook_task7 @ 13e8ce  callers: 13932a
13e8ce:  extp 0x0, #0x2
13e8d2:  mov r4,0x222
13e8d6:  mov r5,0x224
13e8da:  calls 0x13ed60
13e8de:  calls 0x11b7aa
13e8e2:  nop
13e8e4:  nop
13e8e6:  rets

;;;; os_hook_task6 @ 13e8e8  callers: 1393f4
13e8e8:  calls 0x117da2
13e8ec:  calls 0x1190ec
13e8f0:  nop
13e8f2:  nop
13e8f4:  rets

;;;; os_hook_task4 @ 13e8f6  callers: 139484
13e8f6:  calls 0x11a16e
13e8fa:  calls 0x11b848
13e8fe:  nop
13e900:  nop
13e902:  rets

;;;; os_hook_task3 @ 13e904  callers: 1394d8
13e904:  nop
13e906:  nop
13e908:  movb RL4,0x5e
13e90c:  movb 0xf772,RL4
13e910:  rets

;;;; os_hook_job2 @ 13e912  callers: 13951c
13e912:  calls 0x11b880
13e916:  nop
13e918:  nop
13e91a:  rets

;;;; os_nop_stub2 @ 13e91c  callers: 
13e91c:  nop
13e91e:  nop
13e920:  rets

;;;; os_hook_job6 @ 13e922  callers: 139578
13e922:  nop
13e924:  nop
13e926:  rets

;;;; os_hook_job7 @ 13e928  callers: 13959a
13e928:  mov r12,#0xf6d9
13e92c:  calls 0x118f74
13e930:  nop
13e932:  nop
13e934:  rets

;;;; os_hook_job8 @ 13e936  callers: 1395d6
13e936:  nop
13e938:  nop
13e93a:  rets

;;;; hw_init_cc27_sampler @ 13e93c  callers: 11858e
13e93c:  extr #0x1
13e93e:  mov 0xf176,#0x55
13e942:  bfldh 0xff26,#0xf0,#0xd0
13e946:  mov r4,0xfe52
13e94a:  add r4,#0x401
13e94e:  mov 0xfe76,r4
13e952:  bclr 0xffc2.0xa
13e954:  rets

;;;; hw_cc24_26_mode_off @ 13e956  callers: 
13e956:  bfldh 0xff26,#0xf0,#0x0
13e95a:  rets

;;;; hw_engine_outputs_off @ 13e95c  callers: 
13e95c:  movb RL4,#0xa5
13e960:  movb 0xf6f6,RL4
13e964:  calls 0x117e76
13e968:  calls 0x117d3e
13e96c:  calls 0x118c82
13e970:  rets

;;;; os_srst_loop @ 13e972  callers: 
13e972:  srst
13e976:  jmpr cc_UC,0x13e972

;;;; os_stub_ret_a_2 @ 13e978  callers: 
13e978:  rets

;;;; hw_init_cc7_capture @ 13e97a  callers: 11e2aa 11858e
13e97a:  extr #0x1
13e97c:  bclr 0xf1c2.0x7
13e97e:  bclr 0xffc2.0x7
13e980:  bfldh 0xff54,#0xf0,#0xa0
13e984:  mov 0xff86,#0x4f
13e988:  bclr 0xfd54.0x5
13e98a:  bset 0xfd54.0x6
13e98c:  bclr 0xfd54.0x4
13e98e:  mov 0xf8b4,0xff1c
13e992:  mov 0xf8b6,0xff1c
13e996:  rets

;;;; hw_cc7_int_disable @ 13e998  callers: 
13e998:  bclr 0xff86.0x6
13e99a:  rets

;;;; os_power_off @ 13e99c  callers: 128a48 1287de
13e99c:  bclr 0xff10.0xb
13e99e:  nop
13e9a0:  mov 0xffa0,#0xd
13e9a4:  bclr 0xffa0.0x7
13e9a6:  bset 0xffa0.0x7
13e9a8:  mov r4,#0x0
13e9aa:  mov 0xe7b0,r4
13e9ae:  mov r5,#0x0
13e9b0:  mov 0xe7b2,r5
13e9b4:  bclr 0xffcc.0x6
13e9b6:  jmpr cc_UC,0x13e9c0
13e9b8:  mov 0xffae,#0xf101
13e9bc:  srvwdt
13e9c0:  calls 0x13e9d0
13e9c4:  cmpb RL4,#0x0
13e9c6:  jmpr cc_NE,0x13e9b8
13e9c8:  srst
13e9cc:  jmpr cc_UC,0x13e9c8

;;;; os_stub_ret_b @ 13e9ce  callers: 
13e9ce:  rets

;;;; os_power_off_voltage_low @ 13e9d0  callers: 13e99c
13e9d0:  mov [-r0],r6
13e9d2:  movb RL6,#0x8
13e9d4:  mov r12,#0x0
13e9d6:  jmpr cc_UC,0x13e9ec
13e9d8:  jb 0xffa0.0x8,0x13e9ec
13e9dc:  mov r4,0xfea0
13e9e0:  and r4,#0x3ff
13e9e4:  add r12,r4
13e9e6:  subb RL6,#0x1
13e9e8:  bclr 0xffa0.0x7
13e9ea:  bset 0xffa0.0x7
13e9ec:  cmpb RL6,#0x0
13e9ee:  jmpr cc_NE,0x13e9d8
13e9f0:  mov r13,r12
13e9f2:  shr r13,#0x3
13e9f4:  cmp r13,#0x8e
13e9f8:  jmpr cc_NC,0x13e9fe
13e9fa:  movb RL4,#0x1
13e9fc:  jmpr cc_UC,0x13ea00
13e9fe:  movb RL4,#0x0
13ea00:  mov r6,[r0+]
13ea02:  rets

;;;; crank_phase_bit_set @ 13ea04  callers: 
13ea04:  bset 0xfdfa.0x1
13ea06:  rets

;;;; crank_phase_bit_clear @ 13ea08  callers: 1253ee
13ea08:  bclr 0xfdfa.0x1
13ea0a:  rets

;;;; crank_phase_cnt_clear @ 13ea0c  callers: 1253ee 13e844
13ea0c:  mov 0xe778,0xff1c
13ea10:  mov 0xe77a,0xff1c
13ea14:  rets

;;;; crank_phase_state_reset @ 13ea16  callers: 13e82c
13ea16:  movb 0xe791,0xff1c
13ea1a:  bclr 0xfdfa.0x1
13ea1c:  rets

;;;; flash_program_copy @ 13ea1e  callers: 119c7c 119368 122104
13ea1e:  mov [-r0],r15
13ea20:  mov [-r0],r14
13ea22:  mov [-r0],r13
13ea24:  mov [-r0],r12
13ea26:  mov 0xfc8c,r12
13ea2a:  mov 0xfc8e,r13
13ea2e:  mov 0xfc90,r14
13ea32:  mov 0xfc92,r15
13ea36:  extp 0x0, #0x2
13ea3a:  mov r4,0x20e
13ea3e:  mov r5,0x210
13ea42:  calls 0x13ed60
13ea46:  jb 0xfd06.0x0,0x13ea4c
13ea4a:  bset 0xfd52.0xf
13ea4c:  add r0,#0x8
13ea50:  rets

;;;; flash_erase_page @ 13ea52  callers: 119368
13ea52:  mov [-r0],r13
13ea54:  mov [-r0],r12
13ea56:  mov 0xfc8c,r12
13ea5a:  mov 0xfc8e,r13
13ea5e:  extp 0x0, #0x2
13ea62:  mov r4,0x20a
13ea66:  mov r5,0x20c
13ea6a:  calls 0x13ed60
13ea6e:  add r0,#0x4
13ea70:  rets

;;;; nv_write_u8_cs @ 13ea72  callers: 1272f0 127790 11f11e 12806e 127492 13bad2 127a98 12786c 12f69a 12eabe 13b98c 11f858 12eb1a 12eed2 11f50c 13b9a8
13ea72:  movb RL4,[r12]
13ea74:  movbz r4,RL4
13ea76:  add r4,0xe780
13ea7a:  mov r5,r13
13ea7c:  movbz r5,RL5
13ea7e:  sub r4,r5
13ea80:  mov 0xe780,r4
13ea84:  mov r4,r13
13ea86:  movb [r12],RL4
13ea88:  rets

;;;; nv_write_u16_cs @ 13ea8a  callers: 12d880 1272f0 127790 12786c 12cd3a 11f11e 12806e 127492 11fc2a 11fc08 11f50c 127a98
13ea8a:  mov r14,r12
13ea8c:  movb RL4,[r14]
13ea8e:  movbz r4,RL4
13ea90:  add r4,0xe780
13ea94:  movb RL5,[r14+#0x1]
13ea98:  movbz r5,RL5
13ea9a:  add r4,r5
13ea9c:  mov r5,#0xff
13eaa0:  and r5,r13
13eaa2:  sub r4,r5
13eaa4:  mov r5,r13
13eaa6:  shr r5,#0x8
13eaa8:  sub r4,r5
13eaaa:  mov 0xe780,r4
13eaae:  mov [r12],r13
13eab0:  rets

;;;; lib_store_triple_w @ 13eab2  callers: 
13eab2:  mov [r12],r15
13eab4:  mov r4,#0x1
13eab6:  add r4,r15
13eab8:  mov [r13],r4
13eaba:  mov r4,#0x2
13eabc:  add r4,r15
13eabe:  mov [r14],r4
13eac0:  rets

;;;; lib_store_pair_6393 @ 13eac2  callers: 13ec30
13eac2:  mov [r12],r14
13eac4:  mov r4,r14
13eac6:  sub r4,#0x6393
13eaca:  mov [r13],r4
13eacc:  rets

;;;; lib_check_triple_w @ 13eace  callers: 
13eace:  mov r4,[r13]
13ead0:  mov r5,[r12]
13ead2:  add r5,#0x1
13ead4:  cmp r4,r5
13ead6:  jmpr cc_NE,0x13eae6
13ead8:  mov r4,[r14]
13eada:  mov r5,[r12]
13eadc:  add r5,#0x2
13eade:  cmp r4,r5
13eae0:  jmpr cc_NE,0x13eae6
13eae2:  bclr 0xff10.0x6
13eae4:  rets
13eae6:  bset 0xff10.0x6
13eae8:  rets

;;;; lib_check_pair_6393 @ 13eaea  callers: 13ec30
13eaea:  mov r4,[r12]
13eaec:  mov r5,[r13]
13eaee:  add r5,#0x6393
13eaf2:  cmp r4,r5
13eaf4:  jmpr cc_NE,0x13eafa
13eaf6:  bclr 0xff10.0x6
13eaf8:  rets
13eafa:  bset 0xff10.0x6
13eafc:  rets

;;;; lib_store_triple_b @ 13eafe  callers: 118daa
13eafe:  mov r4,r15
13eb00:  movb [r12],RL4
13eb02:  mov r4,r15
13eb04:  addb RL4,#0x1
13eb06:  movb [r13],RL4
13eb08:  mov r4,r15
13eb0a:  addb RL4,#0x2
13eb0c:  movb [r14],RL4
13eb0e:  rets

;;;; lib_store_pair_93_b @ 13eb10  callers: 128a24 1287de
13eb10:  mov r4,r14
13eb12:  movb [r12],RL4
13eb14:  mov r4,r14
13eb16:  subb RL4,#0x93
13eb1a:  movb [r13],RL4
13eb1c:  rets

;;;; lib_check_triple_b @ 13eb1e  callers: 118e2a
13eb1e:  movb RL4,[r13]
13eb20:  movb RL5,[r12]
13eb22:  addb RL5,#0x1
13eb24:  cmpb RL4,RL5
13eb26:  jmpr cc_NE,0x13eb36
13eb28:  movb RL4,[r14]
13eb2a:  movb RL5,[r12]
13eb2c:  addb RL5,#0x2
13eb2e:  cmpb RL4,RL5
13eb30:  jmpr cc_NE,0x13eb36
13eb32:  bclr 0xff10.0x6
13eb34:  rets
13eb36:  bset 0xff10.0x6
13eb38:  rets

;;;; lib_check_pair_93_b @ 13eb3a  callers: 128a34
13eb3a:  movb RL4,[r12]
13eb3c:  movb RL5,[r13]
13eb3e:  addb RL5,#0x93
13eb42:  cmpb RL4,RL5
13eb44:  jmpr cc_NE,0x13eb4a
13eb46:  bclr 0xff10.0x6
13eb48:  rets
13eb4a:  bset 0xff10.0x6
13eb4c:  rets

;;;; nv_checksum_check @ 13eb4e  callers: 1387c6 138cee 1287de
13eb4e:  calls 0x13ec18
13eb52:  add r4,0xe780
13eb56:  cmp r4,#0x539c
13eb5a:  jmpr cc_NE,0x13eb60
13eb5c:  bclr 0xff10.0x6
13eb5e:  rets
13eb60:  bset 0xff10.0x6
13eb62:  rets

;;;; nv_checksum_update @ 13eb64  callers: 138d7a 138bde
13eb64:  calls 0x13ec18
13eb68:  mov r5,#0x539c
13eb6c:  sub r5,r4
13eb6e:  mov 0xe780,r5
13eb72:  rets

;;;; nv_clear_e7c0 @ 13eb74  callers: 1387c6 1287de
13eb74:  mov r12,#0xe7c0
13eb78:  jmpr cc_UC,0x13eb82
13eb7a:  mov r4,#0x0
13eb7c:  mov r5,r12
13eb7e:  add r12,#0x2
13eb80:  mov [r5],r4
13eb82:  cmp r12,#0xe7fe
13eb86:  jmpr cc_ULE,0x13eb7a
13eb88:  mov 0xe780,0xff1e
13eb8c:  rets

;;;; nv_clear_e780 @ 13eb8e  callers: 1387c6 118650
13eb8e:  mov r12,#0xe780
13eb92:  jmpr cc_UC,0x13eb9c
13eb94:  mov r4,#0x0
13eb96:  mov r5,r12
13eb98:  add r12,#0x2
13eb9a:  mov [r5],r4
13eb9c:  cmp r12,#0xe79e
13eba0:  jmpr cc_ULE,0x13eb94
13eba2:  mov r12,#0xfdfa
13eba6:  jmpr cc_UC,0x13ebb0
13eba8:  mov r4,#0x0
13ebaa:  mov r5,r12
13ebac:  add r12,#0x2
13ebae:  mov [r5],r4
13ebb0:  cmp r12,#0xfdfa
13ebb4:  jmpr cc_ULE,0x13eba8
13ebb6:  rets

;;;; nv_clear_e7a0 @ 13ebb8  callers: 1287de
13ebb8:  mov r12,#0xe7a0
13ebbc:  jmpr cc_UC,0x13ebc6
13ebbe:  mov r4,#0x0
13ebc0:  mov r5,r12
13ebc2:  add r12,#0x2
13ebc4:  mov [r5],r4
13ebc6:  cmp r12,#0xe7be
13ebca:  jmpr cc_ULE,0x13ebbe
13ebcc:  mov r12,#0xfdfc
13ebd0:  jmpr cc_UC,0x13ebda
13ebd2:  mov r4,#0x0
13ebd4:  mov r5,r12
13ebd6:  add r12,#0x2
13ebd8:  mov [r5],r4
13ebda:  cmp r12,#0xfdfe
13ebde:  jmpr cc_ULE,0x13ebd2
13ebe0:  rets

;;;; nv_clear_e61e @ 13ebe2  callers: 1387c6
13ebe2:  mov r12,#0xe61e
13ebe6:  jmpr cc_UC,0x13ebf0
13ebe8:  mov r4,#0x0
13ebea:  mov r5,r12
13ebec:  add r12,#0x2
13ebee:  mov [r5],r4
13ebf0:  cmp r12,#0xe77c
13ebf4:  jmpr cc_ULE,0x13ebe8
13ebf6:  mov r12,#0xfdd0
13ebfa:  jmpr cc_UC,0x13ec04
13ebfc:  mov r4,#0x0
13ebfe:  mov r5,r12
13ec00:  add r12,#0x2
13ec02:  mov [r5],r4
13ec04:  cmp r12,#0xfdf8
13ec08:  jmpr cc_ULE,0x13ebfc
13ec0a:  rets

;;;; os_fatal_64_a @ 13ec0c  callers: 138cee
13ec0c:  trap #0x000190
13ec0e:  rets

;;;; os_fatal_64_b @ 13ec10  callers: 
13ec10:  trap #0x000190
13ec12:  rets

;;;; os_fatal_64_c @ 13ec14  callers: 138cee
13ec14:  trap #0x000190
13ec16:  rets

;;;; nv_checksum_sum @ 13ec18  callers: 13eb4e 13eb64
13ec18:  mov r12,#0x0
13ec1a:  mov r13,#0xe7c0
13ec1e:  jmpr cc_UC,0x13ec26
13ec20:  movb RL4,[r13+]
13ec22:  movbz r4,RL4
13ec24:  add r12,r4
13ec26:  cmp r13,#0xe7ff
13ec2a:  jmpr cc_ULE,0x13ec20
13ec2c:  mov r4,r12
13ec2e:  rets

;;;; os_reset_reason_update @ 13ec30  callers: 11858e
13ec30:  mov r12,#0xe7ac
13ec34:  mov r13,#0xe7ae
13ec38:  calls 0x13eaea
13ec3c:  jb 0xff10.0x6,0x13ec62
13ec40:  mov r2,#0xe62e
13ec44:  mov r4,0xe7ac
13ec48:  cmp r4,r2
13ec4a:  jmpr cc_C,0x13ec62
13ec4c:  cmp r4,#0xe633
13ec50:  jmpr cc_NC,0x13ec62
13ec52:  movb RL5,[r4]
13ec54:  cmpb RL5,#0xff
13ec58:  jmpr cc_NC,0x13ec9c
13ec5a:  movb RL5,[r4]
13ec5c:  addb RL5,#0x1
13ec5e:  movb [r4],RL5
13ec60:  jmpr cc_UC,0x13ec9c
13ec62:  mov r4,0xfca8
13ec66:  and r4,#0x1
13ec68:  jmpr cc_NE,0x13ec8c
13ec6a:  mov r12,#0xe7b0
13ec6e:  mov r13,#0xe7b2
13ec72:  calls 0x13eaea
13ec76:  jb 0xff10.0x6,0x13ec9c
13ec7a:  mov r2,#0xe62e
13ec7e:  mov r4,0xe7b0
13ec82:  cmp r4,r2
13ec84:  jmpr cc_C,0x13ec9c
13ec86:  cmp r4,#0xe633
13ec8a:  jmpr cc_NC,0x13ec9c
13ec8c:  mov r4,0xe7b0
13ec90:  movb RL5,[r4]
13ec92:  cmpb RL5,#0xff
13ec96:  jmpr cc_NC,0x13ec9c
13ec98:  subb 0xe630,0xff1e
13ec9c:  mov r4,#0x0
13ec9e:  mov 0xe7ac,r4
13eca2:  mov r5,#0x0
13eca4:  mov 0xe7ae,r5
13eca8:  mov r12,#0xe7b0
13ecac:  mov r13,#0xe7b2
13ecb0:  mov r14,#0xe630
13ecb4:  calls 0x13eac2
13ecb8:  rets

;;;; os_reset_counters_clear @ 13ecba  callers: 13e844
13ecba:  mov r12,#0xe62e
13ecbe:  jmpr cc_UC,0x13ecc8
13ecc0:  mov r4,#0x0
13ecc2:  mov r5,r12
13ecc4:  add r12,#0x2
13ecc6:  mov [r5],r4
13ecc8:  cmp r12,#0xe632
13eccc:  jmpr cc_ULE,0x13ecc0
13ecce:  rets

;;;; lib_memcpy_b @ 13ecd0  callers: 11a7f6 11a2bc 11a4f2 11a708
13ecd0:  mov r15,r12
13ecd2:  mov r4,r14
13ecd4:  sub r14,#0x1
13ecd6:  cmp r4,#0x0
13ecd8:  jmpr cc_EQ,0x13ecf0
13ecda:  mov r4,r13
13ecdc:  mov r5,r15
13ecde:  add r15,#0x1
13ece0:  movb [r5],[r4]
13ece2:  mov r4,r13
13ece4:  add r4,#0x1
13ece6:  mov r13,r4
13ece8:  mov r4,r14
13ecea:  sub r14,#0x1
13ecec:  cmp r4,#0x0
13ecee:  jmpr cc_NE,0x13ecda
13ecf0:  mov r4,r12
13ecf2:  rets

;;;; lib_rand @ 13ecf4  callers: 13d792
13ecf4:  mov r4,0xf7b8
13ecf8:  mov r5,0xf7ba
13ecfc:  mov r10,#0x4e6d
13ed00:  mov r11,#0x41c6
13ed04:  or r5,r5
13ed06:  jmpr cc_EQ,0x13ed0e
13ed08:  mulu r5,r10
13ed0a:  mov r5,0xfe0e
13ed0e:  mulu r11,r4
13ed10:  add r5,0xfe0e
13ed14:  mulu r4,r10
13ed16:  add r5,0xfe0c
13ed1a:  mov r4,0xfe0e
13ed1e:  add r4,#0x3039
13ed22:  addc r5,#0x0
13ed24:  mov 0xf7b8,r4
13ed28:  mov 0xf7ba,r5
13ed2c:  mov r10,#0x0
13ed2e:  mov r11,#0x1
13ed30:  calls 0x13edfa
13ed34:  mov r5,#0x0
13ed36:  mov r10,#0x8000
13ed3a:  mov r11,#0x0
13ed3c:  calls 0x13ee6c
13ed40:  rets

;;;; lib_srand @ 13ed42  callers: 13d792
13ed42:  mov r4,r12
13ed44:  mov r5,#0x0
13ed46:  mov 0xf7b8,r4
13ed4a:  mov 0xf7ba,r5
13ed4e:  rets

;;;; lib_memcpy_w @ 13ed50  callers: 1389f6 1387c6
13ed50:  mov r3,r14
13ed52:  mov r4,r13
13ed54:  mov r10,r12
13ed56:  mov [r10],[r4+]
13ed58:  add r10,#0x2
13ed5a:  cmpd1 r3,#0x1
13ed5c:  jmpr cc_UGT,0x13ed56
13ed5e:  rets

;;;; os_far_call @ 13ed60  callers: 11bd84 122d3a 122b0c 121f6e 137494 11cdcc 11858e 13e870 118438 11bd72 13ea1e 13e8ce 11d0d4 11c82a 122f1c 119368 118272 118578 13ea52 123860 1335d0 11cf88 11b29e 119898 122e0c
13ed60:  push r5
13ed62:  push r4
13ed64:  rets

;;;; lib_read_far_u32 @ 13ed66  callers: 128700 119368 119898 119d7c
13ed66:  exts r5, #0x1
13ed68:  mov r10,[r4]
13ed6a:  add r4,#0x2
13ed6c:  addc r5,#0x0
13ed6e:  exts r5, #0x1
13ed70:  mov r11,[r4]
13ed72:  rets

;;;; lib_mul32 @ 13ed74  callers: 12a65a 1304ae 13c884 13d000 131052 12fdcc 13b0c8 12b6aa 13b36e
13ed74:  or r5,r5
13ed76:  jmpr cc_EQ,0x13ed7e
13ed78:  mulu r5,r10
13ed7a:  mov r5,0xfe0e
13ed7e:  or r11,r11
13ed80:  jmpr cc_EQ,0x13ed88
13ed82:  mulu r11,r4
13ed84:  add r5,0xfe0e
13ed88:  mulu r4,r10
13ed8a:  add r5,0xfe0c
13ed8e:  mov r4,0xfe0e
13ed92:  rets

;;;; lib_div_s32 @ 13ed94  callers: 13c5aa 12fdcc 13143a 13b0c8 13b36e
13ed94:  sub r0,#0x2
13ed96:  mov [r0],0xff1c
13ed9a:  or r5,r5
13ed9c:  jmpr cc_SGE,0x13edb4
13ed9e:  neg r5
13eda0:  neg r4
13eda2:  subc r5,#0x0
13eda4:  mov [-r0],r5
13eda6:  mov r5,[r0+#0x2]
13edaa:  xor r5,0xff1e
13edae:  mov [r0+#0x2],r5
13edb2:  mov r5,[r0+]
13edb4:  or r11,r11
13edb6:  jmpr cc_SGE,0x13edce
13edb8:  neg r11
13edba:  neg r10
13edbc:  subc r11,#0x0
13edbe:  mov [-r0],r11
13edc0:  mov r11,[r0+#0x2]
13edc4:  xor r11,0xff1e
13edc8:  mov [r0+#0x2],r11
13edcc:  mov r11,[r0+]
13edce:  or r11,r11
13edd0:  jmpr cc_NE,0x13ede8
13edd2:  mov 0xfe0e,r5
13edd6:  divu r10
13edd8:  mov r5,0xfe0e
13eddc:  mov 0xfe0e,r4
13ede0:  divlu r10
13ede2:  mov r4,0xfe0e
13ede6:  jmpr cc_UC,0x13edec
13ede8:  calls 0x13ee14
13edec:  mov r11,[r0+]
13edee:  jnb r11.0x0,0x13edf8
13edf2:  neg r5
13edf4:  neg r4
13edf6:  subc r5,#0x0
13edf8:  rets

;;;; lib_div_u32 @ 13edfa  callers: 13ecf4 1190ec 13198a
13edfa:  or r11,r11
13edfc:  jmpr cc_NE,0x13ee14
13edfe:  mov 0xfe0e,r5
13ee02:  divu r10
13ee04:  mov r5,0xfe0e
13ee08:  mov 0xfe0e,r4
13ee0c:  divlu r10
13ee0e:  mov r4,0xfe0e
13ee12:  rets

;;;; lib_div_u32_long @ 13ee14  callers: 13ed94
13ee14:  mov [-r0],r4
13ee16:  mov [-r0],r5
13ee18:  mov [-r0],r10
13ee1a:  mov [-r0],r11
13ee1c:  shr r10,#0x1
13ee1e:  bmov r10.0xf,r11.0x0
13ee22:  shr r11,#0x1
13ee24:  shr r4,#0x1
13ee26:  bmov r4.0xf,r5.0x0
13ee2a:  shr r5,#0x1
13ee2c:  or r11,r11
13ee2e:  jmpr cc_NE,0x13ee1c
13ee30:  mov 0xfe0c,r5
13ee34:  mov 0xfe0e,r4
13ee38:  divlu r10
13ee3a:  mov r4,0xfe0e
13ee3e:  mov r10,[r0+]
13ee40:  mulu r4,r10
13ee42:  mov r5,0xfe0e
13ee46:  mov r10,[r0+]
13ee48:  mulu r4,r10
13ee4a:  mov r11,0xfe0e
13ee4e:  add r5,0xfe0c
13ee52:  jmpr cc_C,0x13ee64
13ee54:  mov r10,[r0]
13ee56:  cmp r5,r10
13ee58:  jmpr cc_UGT,0x13ee64
13ee5a:  jmpr cc_C,0x13ee66
13ee5c:  mov r10,[r0+#0x2]
13ee60:  cmp r11,r10
13ee62:  jmpr cc_ULE,0x13ee66
13ee64:  sub r4,#0x1
13ee66:  mov r5,#0x0
13ee68:  add r0,#0x4
13ee6a:  rets

;;;; lib_mod_s32 @ 13ee6c  callers: 13ecf4
13ee6c:  sub r0,#0x2
13ee6e:  mov [r0],0xff1c
13ee72:  or r5,r5
13ee74:  jmpr cc_SGE,0x13ee8c
13ee76:  neg r5
13ee78:  neg r4
13ee7a:  subc r5,#0x0
13ee7c:  mov [-r0],r5
13ee7e:  mov r5,[r0+#0x2]
13ee82:  xor r5,0xff1e
13ee86:  mov [r0+#0x2],r5
13ee8a:  mov r5,[r0+]
13ee8c:  or r11,r11
13ee8e:  jmpr cc_SGE,0x13ee96
13ee90:  neg r11
13ee92:  neg r10
13ee94:  subc r11,#0x0
13ee96:  or r11,r11
13ee98:  jmpr cc_NE,0x13eeb0
13ee9a:  mov 0xfe0e,r5
13ee9e:  divu r10
13eea0:  mov 0xfe0e,r4
13eea4:  divlu r10
13eea6:  mov r4,0xfe0c
13eeaa:  mov r5,#0x0
13eeac:  mov r11,[r0+]
13eeae:  jmpr cc_UC,0x13ef18
13eeb0:  mov [-r0],r5
13eeb2:  mov [-r0],r4
13eeb4:  mov [-r0],r11
13eeb6:  mov [-r0],r10
13eeb8:  shr r10,#0x1
13eeba:  bmov r10.0xf,r11.0x0
13eebe:  shr r11,#0x1
13eec0:  shr r4,#0x1
13eec2:  bmov r4.0xf,r5.0x0
13eec6:  shr r5,#0x1
13eec8:  or r11,r11
13eeca:  jmpr cc_NE,0x13eeb8
13eecc:  mov 0xfe0c,r5
13eed0:  mov 0xfe0e,r4
13eed4:  divlu r10
13eed6:  mov r4,0xfe0e
13eeda:  mov r10,[r0+#0x2]
13eede:  mulu r4,r10
13eee0:  mov r5,0xfe0e
13eee4:  mov r10,[r0]
13eee6:  mulu r4,r10
13eee8:  mov r4,0xfe0e
13eeec:  add r5,0xfe0c
13eef0:  jmpr cc_C,0x13ef04
13eef2:  mov r10,[r0+#0x6]
13eef6:  cmp r5,r10
13eef8:  jmpr cc_UGT,0x13ef04
13eefa:  jmpr cc_C,0x13ef0a
13eefc:  mov r10,[r0+#0x4]
13ef00:  cmp r4,r10
13ef02:  jmpr cc_ULE,0x13ef0a
13ef04:  sub r4,[r0+]
13ef06:  subc r5,[r0+]
13ef08:  jmpr cc_UC,0x13ef0c
13ef0a:  add r0,#0x4
13ef0c:  sub r4,[r0+]
13ef0e:  subc r5,[r0+]
13ef10:  neg r5
13ef12:  neg r4
13ef14:  subc r5,#0x0
13ef16:  mov r11,[r0+]
13ef18:  jnb r11.0x0,0x13ef22
13ef1c:  neg r5
13ef1e:  neg r4
13ef20:  subc r5,#0x0
13ef22:  rets

;;;; lib_mod_u32 @ 13ef24  callers: 13d83c
13ef24:  or r11,r11
13ef26:  jmpr cc_NE,0x13ef3c
13ef28:  mov 0xfe0e,r5
13ef2c:  divu r10
13ef2e:  mov 0xfe0e,r4
13ef32:  divlu r10
13ef34:  mov r4,0xfe0c
13ef38:  mov r5,#0x0
13ef3a:  rets
13ef3c:  mov [-r0],r5
13ef3e:  mov [-r0],r4
13ef40:  mov [-r0],r11
13ef42:  mov [-r0],r10
13ef44:  shr r10,#0x1
13ef46:  bmov r10.0xf,r11.0x0
13ef4a:  shr r11,#0x1
13ef4c:  shr r4,#0x1
13ef4e:  bmov r4.0xf,r5.0x0
13ef52:  shr r5,#0x1
13ef54:  or r11,r11
13ef56:  jmpr cc_NE,0x13ef44
13ef58:  mov 0xfe0c,r5
13ef5c:  mov 0xfe0e,r4
13ef60:  divlu r10
13ef62:  mov r4,0xfe0e
13ef66:  mov r10,[r0+#0x2]
13ef6a:  mulu r4,r10
13ef6c:  mov r5,0xfe0e
13ef70:  mov r10,[r0]
13ef72:  mulu r4,r10
13ef74:  mov r4,0xfe0e
13ef78:  add r5,0xfe0c
13ef7c:  jmpr cc_C,0x13ef90
13ef7e:  mov r10,[r0+#0x6]
13ef82:  cmp r5,r10
13ef84:  jmpr cc_UGT,0x13ef90
13ef86:  jmpr cc_C,0x13ef96
13ef88:  mov r10,[r0+#0x4]
13ef8c:  cmp r4,r10
13ef8e:  jmpr cc_ULE,0x13ef96
13ef90:  sub r4,[r0+]
13ef92:  subc r5,[r0+]
13ef94:  jmpr cc_UC,0x13ef98
13ef96:  add r0,#0x4
13ef98:  sub r4,[r0+]
13ef9a:  subc r5,[r0+]
13ef9c:  neg r5
13ef9e:  neg r4
13efa0:  subc r5,#0x0
13efa2:  rets

;;;; lib_axis_search_u8_x @ 13efa4  callers: 12dcfc 12f8e6 135994 12f7ba 12f6f4 13d000 13b86c 131f94 12fd24 130108 13b542 139dea 12fcd0 13198a 12eed2 12deda 139eda 13adfa 12f9dc 12e1f6 12d526 12d18e 1313d4 13656a 12fa5c 13b0c8 12f470 12fe2e 136f90
13efa4:  bclr 0xfd4c.0xd
13efa6:  mov r3,r12
13efa8:  movb RL2,[r3+]
13efaa:  movb RH2,#0x0
13efac:  add r3,r2
13efae:  mov r5,r13
13efb0:  movb 0xf687,RL2
13efb4:  movbz 0xf7ae,RL5
13efb8:  movb 0xf7b1,RH2
13efbc:  sub r3,#0x1
13efbe:  cmpb RL5,[r3]
13efc0:  jmpr cc_NC,0x13efce
13efc2:  subb RL2,#0x1
13efc4:  jmpr cc_NE,0x13efbc
13efc6:  movb 0xf687,RL2
13efca:  bset 0xfd4c.0xd
13efcc:  rets
13efce:  cmpb RL2,0xf687
13efd2:  jmpr cc_NE,0x13efde
13efd4:  bset 0xfd4c.0xd
13efd6:  subb RL2,#0x1
13efd8:  movb 0xf687,RL2
13efdc:  rets
13efde:  movb RH2,[r3+]
13efe0:  subb 0xf7ae,RH2
13efe4:  movb 0xf7b0,[r3]
13efe8:  subb 0xf7b0,RH2
13efec:  subb RL2,#0x1
13efee:  movb 0xf687,RL2
13eff2:  rets

;;;; lib_axis_search_u8_y @ 13eff4  callers: 126b92 1343ce 13adfa 12ed3a 13b542 12a65a 13656a 12fa5c 12eed2 12f976 12b6aa 12fe2e 125dbe 13cb80 12bb72 136f90
13eff4:  bclr 0xfd4c.0xe
13eff6:  mov r3,r12
13eff8:  movb RL2,[r3+]
13effa:  movb RH2,#0x0
13effc:  add r3,r2
13effe:  mov r5,r13
13f000:  movb 0xf686,RL2
13f004:  movb 0xf688,RL2
13f008:  movbz 0xf7aa,RL5
13f00c:  movb 0xf7ad,RH2
13f010:  sub r3,#0x1
13f012:  cmpb RL5,[r3]
13f014:  jmpr cc_NC,0x13f022
13f016:  subb RL2,#0x1
13f018:  jmpr cc_NE,0x13f010
13f01a:  movb 0xf686,RL2
13f01e:  bset 0xfd4c.0xe
13f020:  rets
13f022:  cmpb RL2,0xf686
13f026:  jmpr cc_NE,0x13f032
13f028:  bset 0xfd4c.0xe
13f02a:  subb RL2,#0x1
13f02c:  movb 0xf686,RL2
13f030:  rets
13f032:  movb RH2,[r3+]
13f034:  subb 0xf7aa,RH2
13f038:  movb 0xf7ac,[r3]
13f03c:  subb 0xf7ac,RH2
13f040:  subb RL2,#0x1
13f042:  movb 0xf686,RL2
13f046:  rets

;;;; lib_axis_search_u16_x @ 13f048  callers: 12b9fe 13adfa 126d16 13628c 12ad44 13cb80
13f048:  bclr 0xfd4c.0xd
13f04a:  mov r3,r12
13f04c:  mov r2,[r3+]
13f04e:  movb RL1,RL2
13f050:  add r2,r2
13f052:  add r3,r2
13f054:  mov r5,r13
13f056:  movb 0xf687,RL1
13f05a:  mov 0xf7ae,r5
13f05e:  sub r3,#0x2
13f060:  cmp r5,[r3]
13f062:  jmpr cc_NC,0x13f070
13f064:  subb RL1,#0x1
13f066:  jmpr cc_NE,0x13f05e
13f068:  movb 0xf687,RL1
13f06c:  bset 0xfd4c.0xd
13f06e:  rets
13f070:  cmpb RL1,0xf687
13f074:  jmpr cc_NE,0x13f080
13f076:  bset 0xfd4c.0xd
13f078:  subb RL1,#0x1
13f07a:  movb 0xf687,RL1
13f07e:  rets
13f080:  mov r2,[r3+]
13f082:  sub 0xf7ae,r2
13f086:  mov 0xf7b0,[r3]
13f08a:  sub 0xf7b0,r2
13f08e:  subb RL1,#0x1
13f090:  movb 0xf687,RL1
13f094:  rets

;;;; lib_interp1d_u8 @ 13f096  callers: 12dcfc 139eda 126b92 13062a 13b86c 129a8a 12f9dc 12e1f6 12d526 12d18e 13a08c 13b542 12b9fe 139dea 12a65a 13656a 12c0f6 12fa5c 13628c 13b0c8 1239be 136f90
13f096:  movbz r1,0xf687
13f09a:  add r1,r12
13f09c:  movb RL4,[r1]
13f09e:  movb RH4,#0x0
13f0a0:  jnb 0xfd4c.0xd,0x13f0a6
13f0a4:  rets
13f0a6:  movb RL2,[r1+#0x1]
13f0aa:  movb RH2,#0x0
13f0ac:  calls 0x13f164
13f0b0:  rets

;;;; lib_interp1d_u16 @ 13f0b2  callers: 12f8e6 135994 12f7ba 13adfa 12f6f4 13d000 12f9dc 12ad44 131f94 12fd24 130108 1313d4 12fcd0 12fa5c 13198a 13b0c8 12f470 12deda
13f0b2:  movbz r1,0xf687
13f0b6:  add r1,r1
13f0b8:  add r1,r12
13f0ba:  mov r4,[r1]
13f0bc:  jnb 0xfd4c.0xd,0x13f0c2
13f0c0:  rets
13f0c2:  mov r2,[r1+#0x2]
13f0c6:  calls 0x13f164
13f0ca:  rets

;;;; lib_interp2d_u8 @ 13f0cc  callers: 126b92 1343ce 13adfa 12ed3a 13b542 12a65a 13656a 12fa5c 12eed2 12f976 12b6aa 12fe2e 13cb80 12bb72
13f0cc:  movbz r10,0xf688
13f0d0:  movbz r1,0xf687
13f0d4:  mulu r10,r1
13f0d6:  movbz r1,0xf686
13f0da:  add r1,0xfe0e
13f0de:  add r1,r12
13f0e0:  movb RL4,[r1]
13f0e2:  movb RH4,#0x0
13f0e4:  jb 0xfd4c.0xe,0x13f0f2
13f0e8:  movb RL2,[r1+#0x1]
13f0ec:  movb RH2,#0x0
13f0ee:  calls 0x13f186
13f0f2:  jb 0xfd4c.0xd,0x13f118
13f0f6:  mov r10,r4
13f0f8:  movbz r2,0xf688
13f0fc:  add r1,r2
13f0fe:  movb RL4,[r1]
13f100:  movb RH4,#0x0
13f102:  jb 0xfd4c.0xe,0x13f110
13f106:  movb RL2,[r1+#0x1]
13f10a:  movb RH2,#0x0
13f10c:  calls 0x13f186
13f110:  mov r2,r4
13f112:  mov r4,r10
13f114:  calls 0x13f164
13f118:  rets

;;;; lib_interp2d_u16 @ 13f11a  callers: 125dbe 136f90
13f11a:  movbz r10,0xf688
13f11e:  movbz r1,0xf687
13f122:  mulu r10,r1
13f124:  movbz r1,0xf686
13f128:  add r1,0xfe0e
13f12c:  add r1,r1
13f12e:  add r1,r12
13f130:  mov r4,[r1]
13f132:  jb 0xfd4c.0xe,0x13f13e
13f136:  mov r2,[r1+#0x2]
13f13a:  calls 0x13f186
13f13e:  jb 0xfd4c.0xd,0x13f162
13f142:  mov r10,r4
13f144:  movbz r2,0xf688
13f148:  add r2,r2
13f14a:  add r1,r2
13f14c:  mov r4,[r1]
13f14e:  jb 0xfd4c.0xe,0x13f15a
13f152:  mov r2,[r1+#0x2]
13f156:  calls 0x13f186
13f15a:  mov r2,r4
13f15c:  mov r4,r10
13f15e:  calls 0x13f164
13f162:  rets

;;;; lib_interp_x @ 13f164  callers: 13f0b2 13f0cc 13f096 13f11a
13f164:  mov r5,0xf7ae
13f168:  mov r11,0xf7b0
13f16c:  sub r2,r4
13f16e:  jmpr cc_NC,0x13f17c
13f170:  neg r2
13f172:  mulu r2,r5
13f174:  divlu r11
13f176:  sub r4,0xfe0e
13f17a:  rets
13f17c:  mulu r2,r5
13f17e:  divlu r11
13f180:  add r4,0xfe0e
13f184:  rets

;;;; lib_interp_y @ 13f186  callers: 13f0cc 13f11a
13f186:  mov r5,0xf7aa
13f18a:  mov r11,0xf7ac
13f18e:  sub r2,r4
13f190:  jmpr cc_NC,0x13f19e
13f192:  neg r2
13f194:  mulu r2,r5
13f196:  divlu r11
13f198:  sub r4,0xfe0e
13f19c:  rets
13f19e:  mulu r2,r5
13f1a0:  divlu r11
13f1a2:  add r4,0xfe0e
13f1a6:  rets

;;;; lib_axis_search_u8_noint @ 13f1a8  callers: 137982 12f990 130e64
13f1a8:  mov r3,r12
13f1aa:  movb RL2,[r3+]
13f1ac:  movb RH2,#0x0
13f1ae:  add r3,r2
13f1b0:  mov r5,r13
13f1b2:  movb 0xf687,RL2
13f1b6:  sub r3,#0x1
13f1b8:  cmpb RL5,[r3]
13f1ba:  jmpr cc_NC,0x13f1c6
13f1bc:  subb RL2,#0x1
13f1be:  jmpr cc_NE,0x13f1b6
13f1c0:  movb 0xf687,RL2
13f1c4:  rets
13f1c6:  subb RL2,#0x1
13f1c8:  movb 0xf687,RL2
13f1cc:  rets

;;;; lib_axis_search_u8_noint_y @ 13f1ce  callers: 12f990
13f1ce:  mov r3,r12
13f1d0:  movb RL2,[r3+]
13f1d2:  movb RH2,#0x0
13f1d4:  add r3,r2
13f1d6:  mov r5,r13
13f1d8:  movb 0xf686,RL2
13f1dc:  movb 0xf688,RL2
13f1e0:  sub r3,#0x1
13f1e2:  cmpb RL5,[r3]
13f1e4:  jmpr cc_NC,0x13f1f0
13f1e6:  subb RL2,#0x1
13f1e8:  jmpr cc_NE,0x13f1e0
13f1ea:  movb 0xf686,RL2
13f1ee:  rets
13f1f0:  subb RL2,#0x1
13f1f2:  movb 0xf686,RL2
13f1f6:  rets

;;;; lib_table_u16_at_index @ 13f1f8  callers: 137982 130e64
13f1f8:  movbz r1,0xf687
13f1fc:  add r1,r1
13f1fe:  add r1,r12
13f200:  mov r4,[r1]
13f202:  rets

;;;; lib_add_s16_sat @ 13f204  callers: 130ca6 12d3bc 127012 131272 127492 12d880 12deda 130bc4 127eca 12b6aa 13094c 1258ea 12786c 136f90
13f204:  mov r14,r12
13f206:  add r14,r13
13f208:  cmp r12,#0x0
13f20a:  jmpr cc_SGE,0x13f21a
13f20c:  cmp r13,#0x0
13f20e:  jmpr cc_SGE,0x13f21a
13f210:  cmp r14,r13
13f212:  jmpr cc_SLE,0x13f22a
13f214:  mov r14,#0x8000
13f218:  jmpr cc_UC,0x13f22a
13f21a:  cmp r12,#0x0
13f21c:  jmpr cc_SLT,0x13f22a
13f21e:  cmp r13,#0x0
13f220:  jmpr cc_SLT,0x13f22a
13f222:  cmp r14,r13
13f224:  jmpr cc_SGE,0x13f22a
13f226:  mov r14,#0x7fff
13f22a:  mov r4,r14
13f22c:  rets

;;;; lib_add_s16_sat_pos @ 13f22e  callers: 13094c 127492 12786c 129196
13f22e:  mov r14,r12
13f230:  add r14,r13
13f232:  cmp r14,r13
13f234:  jmpr cc_SGE,0x13f23a
13f236:  mov r14,#0x7fff
13f23a:  mov r4,r14
13f23c:  rets

;;;; lib_add_u8_s8_sat @ 13f23e  callers: 12e526 12da94 129a8a 12fa5c 13075c 13a692 12dc9e 1328ca 12d494 12ed3a 12fb92 12eb74 12f470
13f23e:  mov r4,r12
13f240:  add r4,r13
13f242:  jb r13.0x7,0x13f250
13f246:  jnb r4.0x8,0x13f25c
13f24a:  movbz r4,0xff1e
13f24e:  jmpr cc_UC,0x13f25c
13f250:  jnb r4.0xf,0x13f25a
13f254:  mov r4,0xff1c
13f258:  jmpr cc_UC,0x13f25c
13f25a:  movbz r4,RL4
13f25c:  rets

;;;; lib_add_u8_sat @ 13f25e  callers: 13d20a 12e526 133fa4 125c82 1247de 1287de 12eed2 1337b4 11e694 13820e 128b9c 134afc 134ac0 134e4a 13ca06 13c744 1376a2 126b92 13b9a8 13cca0 128700 12df74 13b8c4 12dcfc 13c884 139674 125954 131d80 136006 12b6aa 128d58 12d18e 12d494 121294 13bfb8 13c20e 136d7e 12b048 13adfa 1253b4 12da58 12555a 12c0f6 13da32 13bad2 12caf2 125cfa 11f50c 138454 13a692 12d526 13628c 12f9dc 13090a 12f470 12da94 131ece 12f828 12186a 13198a 13bca6 1326c6 134d7e 12690e 121666
13f25e:  mov r4,r12
13f260:  add r4,r13
13f262:  jnb r4.0x8,0x13f26a
13f266:  movbz r4,0xff1e
13f26a:  rets

;;;; lib_add_u16_s16_sat @ 13f26c  callers: 13423c 139eda 13adfa 13b0c8 1337b4 130b0e 13a162 12d880 12deda 1308c2 131904 134510 13094c 12cda8 12d18e 137422 12ad44 12fdcc 131f94
13f26c:  add r12,r13
13f26e:  jnb 0xff10.0x1,0x13f282
13f272:  cmp r13,#0x8000
13f276:  jmpr cc_C,0x13f27c
13f278:  mov r4,r12
13f27a:  rets
13f27c:  mov r4,#0xffff
13f280:  rets
13f282:  cmp r13,#0x8000
13f286:  jmpr cc_C,0x13f28c
13f288:  mov r4,#0x0
13f28a:  rets
13f28c:  mov r4,r12
13f28e:  rets

;;;; lib_add_u16_sat @ 13f290  callers: 13656a 12e526 1247de 126534 12eed2 1337b4 13a0de 11e694 130b0e 134154 130bc4 12cfc6 13028e 139a56 12ed3a 125dbe 137422 1376a2 12d02e 130ca6 126898 12d726 13a162 12fd24 13143a 131d80 12cda8 12d18e 12af8a 12cfb4 12d9a8 13062a 12806e 134110 12caf2 13a692 136400 130d80 12fe62 139eda 1264ec 131ece 12a14c 13bca6 12d136 12deda 132fca 12684c 13094c 131f94
13f290:  add r12,r13
13f292:  jnb 0xff10.0x1,0x13f29c
13f296:  mov r4,#0xffff
13f29a:  rets
13f29c:  mov r4,r12
13f29e:  rets

;;;; lib_add_s32_sat @ 13f2a0  callers: 1304ae 11ecc2
13f2a0:  add r12,r14
13f2a2:  addc r13,r15
13f2a4:  jmpr cc_V,0x13f2ac
13f2a6:  mov r5,r13
13f2a8:  mov r4,r12
13f2aa:  jmpr cc_UC,0x13f2c0
13f2ac:  jmpr cc_NN,0x13f2b8
13f2ae:  mov r5,#0x7fff
13f2b2:  mov r4,0xff1e
13f2b6:  jmpr cc_UC,0x13f2c0
13f2b8:  mov r5,#0x8000
13f2bc:  mov r4,0xff1c
13f2c0:  rets

;;;; lib_sub_s8_offset_sat @ 13f2c2  callers: 129a8a 1328ca
13f2c2:  mov r4,r12
13f2c4:  addb RL4,#0x80
13f2c8:  mov r5,r13
13f2ca:  subb RL4,RL5
13f2cc:  mov r14,r4
13f2ce:  jnb 0xff10.0x1,0x13f2d8
13f2d2:  mov r14,#0x80
13f2d6:  jmpr cc_UC,0x13f2e0
13f2d8:  mov r4,r14
13f2da:  subb RL4,#0x80
13f2de:  mov r14,r4
13f2e0:  mov r4,r14
13f2e2:  rets

;;;; lib_sub_u8_to_s8_sat @ 13f2e4  callers: 12b4be 12fa5c 13a692 12dc9e 1328ca 12d494 12ed3a 12fb92
13f2e4:  mov r4,r12
13f2e6:  mov r5,r13
13f2e8:  subb RL4,RL5
13f2ea:  mov r14,r4
13f2ec:  mov r4,r13
13f2ee:  mov r5,r12
13f2f0:  cmpb RL5,RL4
13f2f2:  jmpr cc_ULE,0x13f304
13f2f4:  mov r4,r14
13f2f6:  cmpb RL4,#0x0
13f2f8:  jmpr cc_SLE,0x13f2fe
13f2fa:  mov r4,r14
13f2fc:  rets
13f2fe:  movb RL4,#0x7f
13f302:  rets
13f304:  mov r4,r14
13f306:  cmpb RL4,#0x0
13f308:  jmpr cc_SGT,0x13f30e
13f30a:  mov r4,r14
13f30c:  rets
13f30e:  movb RL4,#0x80
13f312:  rets

;;;; lib_sub_offset16_sat @ 13f314  callers: 127492 12786c 129196
13f314:  mov r14,#0x8000
13f318:  add r14,r12
13f31a:  sub r14,r13
13f31c:  jnb 0xff10.0x1,0x13f326
13f320:  mov r14,#0x8000
13f324:  jmpr cc_UC,0x13f32a
13f326:  sub r14,#0x8000
13f32a:  mov r4,r14
13f32c:  rets

;;;; lib_sub_u16_to_s16_sat @ 13f32e  callers: 12d880 12e526 12d3bc 131904 12bb72 12806e 128b9c 1326c6 127492 12fdcc
13f32e:  mov r14,r12
13f330:  sub r14,r13
13f332:  cmp r12,r13
13f334:  jmpr cc_C,0x13f340
13f336:  cmp r14,#0x0
13f338:  jmpr cc_SGE,0x13f348
13f33a:  mov r14,#0x7fff
13f33e:  jmpr cc_UC,0x13f348
13f340:  cmp r14,#0x0
13f342:  jmpr cc_SLE,0x13f348
13f344:  mov r14,#0x8000
13f348:  mov r4,r14
13f34a:  rets

;;;; lib_absdiff_u8 @ 13f34c  callers: 12e526 133fa4 126534 1337b4 12555a 13c884 130b0e 131272 13bca6 1372dc 13bffa 13ca06 13bad2 12690e 133eca 136006 13c744 12b2bc 11f50c 13628c 13736c 12c03e 136f90
13f34c:  mov r4,r13
13f34e:  mov r5,r12
13f350:  cmpb RL5,RL4
13f352:  jmpr cc_ULE,0x13f360
13f354:  mov r4,r12
13f356:  movbz r4,RL4
13f358:  mov r5,r13
13f35a:  movbz r5,RL5
13f35c:  sub r4,r5
13f35e:  rets
13f360:  mov r4,r13
13f362:  movbz r4,RL4
13f364:  mov r5,r12
13f366:  movbz r5,RL5
13f368:  sub r4,r5
13f36a:  rets

;;;; lib_sub_u8_floor0 @ 13f36c  callers: 133fa4 1247de 126534 12eed2 1337b4 11e694 13820e 13ca06 12fa5c 139a56 13bfc8 125dbe 1376a2 135c02 13b9a8 12df74 135994 13c884 138380 125954 131d80 12a8ae 12b6aa 128d58 12d18e 11ea56 121294 1343ce 13c20e 137efe 12da58 12555a 12c0f6 13bad2 11f50c 13628c 12e1f6 13a2d6 13c0a2 12e2cc 130026 13198a 12deda 12b9fe 13cb80 12690e 125d2e 12e348 12c88e 131f94
13f36c:  mov r4,r13
13f36e:  mov r5,r12
13f370:  cmpb RL5,RL4
13f372:  jmpr cc_C,0x13f380
13f374:  mov r4,r13
13f376:  mov r5,r12
13f378:  subb RL5,RL4
13f37a:  mov r12,r5
13f37c:  mov r4,r12
13f37e:  rets
13f380:  movb RL4,#0x0
13f382:  rets

;;;; lib_absdiff_u16 @ 13f384  callers: 130ca6 12d3bc 13adfa 13b0c8 12d726 135c5e 135994 13b36e 12d0ec 12d880 12da08 132420 13d000 12684c 13094c 11ea56 12d02e 136f90
13f384:  cmp r12,r13
13f386:  jmpr cc_ULE,0x13f38e
13f388:  mov r4,r12
13f38a:  sub r4,r13
13f38c:  rets
13f38e:  mov r4,r13
13f390:  sub r4,r12
13f392:  rets

;;;; lib_sub_u16_floor0 @ 13f394  callers: 13656a 11ecc2 12e526 126d4e 126534 1337b4 13b542 12a65a 1397d2 11e694 12806e 1266f8 134154 13a018 134110 12caf2 130bc4 1396f0 13c272 130ca6 1305d0 139eda 126898 11ee2c 139dea 127012 13b0c8 12d726 12a14c 13349c 11e0ba 12fd24 12b9fe 12690e 11e2aa 12684c 12cda8 12d18e
13f394:  sub r12,r13
13f396:  jnb 0xff10.0x1,0x13f39e
13f39a:  mov r4,#0x0
13f39c:  rets
13f39e:  mov r4,r12
13f3a0:  rets

;;;; lib_sub_s16_sat @ 13f3a2  callers: 126d4e 127012 12555a 1258fe 136f90
13f3a2:  mov r4,r12
13f3a4:  sub r4,r13
13f3a6:  cmp r12,r13
13f3a8:  jmpr cc_SLT,0x13f3b4
13f3aa:  cmp r4,#0x0
13f3ac:  jmpr cc_SGE,0x13f3bc
13f3ae:  mov r4,#0x7fff
13f3b2:  rets
13f3b4:  cmp r4,#0x0
13f3b6:  jmpr cc_SLE,0x13f3bc
13f3b8:  mov r4,#0x8000
13f3bc:  rets

;;;; lib_ret_stub @ 13f3be  callers: 
13f3be:  rets

;;;; lib_mul_s16_u16_sat @ 13f3c0  callers: 12e526 12d3bc 129108 131052 1327f2 131272 1326c6
13f3c0:  cmp r12,#0x0
13f3c2:  jmpr cc_SGE,0x13f3ec
13f3c4:  mov r4,r12
13f3c6:  neg r4
13f3c8:  mulu r4,r13
13f3ca:  mov r4,0xfe0e
13f3ce:  mov r4,0xfe0e
13f3d2:  cmp r4,#0x8000
13f3d6:  jmpr cc_UGT,0x13f3e6
13f3d8:  mov r4,0xfe0c
13f3dc:  jmpr cc_NE,0x13f3e6
13f3de:  mov r4,0xfe0e
13f3e2:  neg r4
13f3e4:  rets
13f3e6:  mov r4,#0x8000
13f3ea:  rets
13f3ec:  mov r4,r13
13f3ee:  mulu r4,r12
13f3f0:  mov r4,0xfe0e
13f3f4:  mov r4,0xfe0e
13f3f8:  cmp r4,#0x7fff
13f3fc:  jmpr cc_UGT,0x13f40a
13f3fe:  mov r4,0xfe0c
13f402:  jmpr cc_NE,0x13f40a
13f404:  mov r4,0xfe0e
13f408:  rets
13f40a:  mov r4,#0x7fff
13f40e:  rets

;;;; lib_mul_s16_u16_hi @ 13f410  callers: 12d880 131904 11f858 127492 12786c 136f90
13f410:  cmp r12,#0x0
13f412:  jmpr cc_SGE,0x13f420
13f414:  neg r12
13f416:  mulu r12,r13
13f418:  mov r4,0xfe0c
13f41c:  neg r4
13f41e:  rets
13f420:  mulu r13,r12
13f422:  mov r4,0xfe0c
13f426:  rets

;;;; lib_ret_stub_13e7cc @ 13f428  callers: 
13f428:  rets

;;;; lib_mul_u16_q8_sat @ 13f42a  callers: 13b0c8
13f42a:  mov r4,r12
13f42c:  mulu r4,r13
13f42e:  mov r4,0xfe0e
13f432:  mov r4,0xfe0c
13f436:  cmp r4,#0x80
13f43a:  jmpr cc_NC,0x13f44c
13f43c:  mov r4,0xfe0c
13f440:  shl r4,#0x8
13f442:  mov r5,0xfe0e
13f446:  shr r5,#0x8
13f448:  add r4,r5
13f44a:  rets
13f44c:  mov r4,#0x7fff
13f450:  rets

;;;; lib_mul_u8_q8 @ 13f452  callers: 13a692 12555a 13c20e
13f452:  mov r4,r12
13f454:  movbz r4,RL4
13f456:  mov r5,r13
13f458:  movbz r5,RL5
13f45a:  mul r4,r5
13f45c:  mov r4,0xfe0e
13f460:  mov r4,0xfe0e
13f464:  shr r4,#0x8
13f466:  rets

;;;; lib_mul_u8_q7_sat @ 13f468  callers: 139dea 128d58
13f468:  mov r4,r12
13f46a:  movbz r4,RL4
13f46c:  mov r5,r13
13f46e:  movbz r5,RL5
13f470:  mulu r4,r5
13f472:  mov r4,0xfe0e
13f476:  mov r4,0xfe0e
13f47a:  cmp r4,#0x8000
13f47e:  jmpr cc_NC,0x13f488
13f480:  mov r4,0xfe0e
13f484:  shr r4,#0x7
13f486:  rets
13f488:  movb RL4,#0xff
13f48c:  rets

;;;; lib_mul_u16_hi @ 13f48e  callers: 11f858 13a692 131f94
13f48e:  mulu r12,r13
13f490:  mov r4,0xfe0c
13f494:  rets

;;;; lib_mul_u16_q8_sat_b @ 13f496  callers: 12f828
13f496:  mulu r12,r13
13f498:  mov r5,0xfe0c
13f49c:  cmpb RH5,#0x0
13f49e:  jmpr cc_NE,0x13f4aa
13f4a0:  mov r4,0xfe0e
13f4a4:  shr r4,#0x8
13f4a6:  movb RH4,RL5
13f4a8:  rets
13f4aa:  mov r4,#0xffff
13f4ae:  rets

;;;; lib_ret_stub_13f4b0 @ 13f4b0  callers: 
13f4b0:  rets

;;;; lib_mul_u16_q12_sat @ 13f4b2  callers: 12684c 12806e 127492 131f94 13c272
13f4b2:  mulu r12,r13
13f4b4:  mov r13,#0x1000
13f4b8:  divlu r13
13f4ba:  jmpr cc_NV,0x13f4c0
13f4bc:  mov 0xfe0e,0xff1e
13f4c0:  mov r4,0xfe0e
13f4c4:  rets

;;;; lib_mul_u16_q15_sat @ 13f4c6  callers: 139eda 139dea 132368
13f4c6:  mov r4,r12
13f4c8:  mulu r4,r13
13f4ca:  mov r4,0xfe0e
13f4ce:  mov r4,0xfe0c
13f4d2:  cmp r4,#0x8000
13f4d6:  jmpr cc_NC,0x13f4e8
13f4d8:  mov r4,0xfe0c
13f4dc:  shl r4,#0x1
13f4de:  mov r5,0xfe0e
13f4e2:  shr r5,#0xf
13f4e4:  add r4,r5
13f4e6:  rets
13f4e8:  mov r4,#0xffff
13f4ec:  rets

;;;; lib_mul_u16_q8_sat16 @ 13f4ee  callers: 139eda 12e526 12bb72 13b0c8 13b542 13b86c 12dcfc 12806e 130026 13a162 1326c6 13a692 12d18e 12d494 131f94
13f4ee:  mulu r12,r13
13f4f0:  mov r13,#0x100
13f4f4:  divlu r13
13f4f6:  jmpr cc_NV,0x13f4fc
13f4f8:  mov 0xfe0e,0xff1e
13f4fc:  mov r4,0xfe0e
13f500:  rets

;;;; lib_mul_u32_u16_sat @ 13f502  callers: 12aea2
13f502:  mulu r13,r14
13f504:  cmp 0xfe0c,#0x0
13f508:  jmpr cc_NE,0x13f51c
13f50a:  mov r5,0xfe0e
13f50e:  mulu r12,r14
13f510:  add r5,0xfe0c
13f514:  jmpr cc_C,0x13f51c
13f516:  mov r4,0xfe0e
13f51a:  jmpr cc_UC,0x13f524
13f51c:  mov r5,0xff1e
13f520:  mov r4,0xff1e
13f524:  rets

;;;; lib_mul_u16_q14_sat @ 13f526  callers: 13062a
13f526:  mov r4,r12
13f528:  mulu r4,r13
13f52a:  mov r4,0xfe0e
13f52e:  mov r4,0xfe0c
13f532:  cmp r4,#0x4000
13f536:  jmpr cc_NC,0x13f548
13f538:  mov r4,0xfe0c
13f53c:  shl r4,#0x2
13f53e:  mov r5,0xfe0e
13f542:  shr r5,#0xe
13f544:  add r4,r5
13f546:  rets
13f548:  mov r4,#0xffff
13f54c:  rets

;;;; lib_mul_s16_q14_sat @ 13f54e  callers: 13a692
13f54e:  mov r14,#0x4000
13f552:  cmp r12,#0x0
13f554:  jmpr cc_SGE,0x13f574
13f556:  mov r4,r12
13f558:  neg r4
13f55a:  mulu r4,r13
13f55c:  divlu r14
13f55e:  jmpr cc_V,0x13f56e
13f560:  mov r4,0xfe0e
13f564:  cmp r4,#0x8000
13f568:  jmpr cc_NC,0x13f56e
13f56a:  neg r4
13f56c:  rets
13f56e:  mov r4,#0x8000
13f572:  rets
13f574:  mov r4,r13
13f576:  mulu r4,r12
13f578:  divlu r14
13f57a:  jmpr cc_V,0x13f588
13f57c:  mov r4,0xfe0e
13f580:  cmp r4,#0x7fff
13f584:  jmpr cc_NC,0x13f588
13f586:  rets
13f588:  mov r4,#0x7fff
13f58c:  rets

;;;; lib_ret_stub_13e916 @ 13f58e  callers: 
13f58e:  rets

;;;; lib_div_u16_q8 @ 13f590  callers: 126b92 13656a 13c35a 136ec2 13cb80 13c390
13f590:  mov 0xfe0c,r12
13f594:  mov 0xfe0e,0xff1c
13f598:  divlu r13
13f59a:  jmpr cc_NV,0x13f5a0
13f59c:  mov 0xfe0e,0xff1e
13f5a0:  mov r4,0xfe0e
13f5a4:  shr r4,#0x8
13f5a6:  rets

;;;; lib_div_u32_u16_sat @ 13f5a8  callers: 13c5aa 11ee2c 13d000 1239be 12d526 136400 1268f2 127492 12786c
13f5a8:  mov 0xfe0e,r12
13f5ac:  mov 0xfe0c,r13
13f5b0:  divlu r14
13f5b2:  jmpr cc_NV,0x13f5ba
13f5b4:  mov r4,0xff1e
13f5b8:  jmpr cc_UC,0x13f5be
13f5ba:  mov r4,0xfe0e
13f5be:  rets

;;;; lib_muldiv_u16_sat @ 13f5c0  callers: 139eda 13d20a 12e526 12690e 1266f8 125dbe 13420c
13f5c0:  mulu r12,r13
13f5c2:  divlu r14
13f5c4:  jmpr cc_NV,0x13f5cc
13f5c6:  mov r4,0xff1e
13f5ca:  jmpr cc_UC,0x13f5d0
13f5cc:  mov r4,0xfe0e
13f5d0:  rets

;;;; lib_clamp_s16 @ 13f5d2  callers: 12d880 12d3bc 12bb72 11f858
13f5d2:  cmp r12,r14
13f5d4:  jmpr cc_SLE,0x13f5da
13f5d6:  mov r4,r14
13f5d8:  rets
13f5da:  cmp r12,r13
13f5dc:  jmpr cc_SGE,0x13f5e2
13f5de:  mov r4,r13
13f5e0:  rets
13f5e2:  mov r4,r12
13f5e4:  rets

;;;; lib_clamp_u8 @ 13f5e6  callers: 12e526 13adfa 13a692
13f5e6:  mov r4,r14
13f5e8:  mov r5,r12
13f5ea:  cmpb RL5,RL4
13f5ec:  jmpr cc_ULE,0x13f5f2
13f5ee:  mov r4,r14
13f5f0:  rets
13f5f2:  mov r4,r13
13f5f4:  mov r5,r12
13f5f6:  cmpb RL5,RL4
13f5f8:  jmpr cc_NC,0x13f5fe
13f5fa:  mov r4,r13
13f5fc:  rets
13f5fe:  mov r4,r12
13f600:  rets

;;;; lib_clamp_u16 @ 13f602  callers: 12d880 126534 13028e 12cda8
13f602:  cmp r12,r14
13f604:  jmpr cc_ULE,0x13f60a
13f606:  mov r4,r14
13f608:  rets
13f60a:  cmp r12,r13
13f60c:  jmpr cc_NC,0x13f612
13f60e:  mov r4,r13
13f610:  rets
13f612:  mov r4,r12
13f614:  rets

;;;; lib_lerp_u16 @ 13f616  callers: 12e526 139a56 129020 12f470 1382cc 13c272 13423c 12bb72 13847a 12d726 13c1da 1344e2 13198a 138380 13bca6 1326c6 13a630 12b9fe 12690e 13d000 1344b4 134510 1290a2 13253c 12aea2 12cda8 13454a 13227c 1343ce 131f94
13f616:  sub r13,r12
13f618:  jmpr cc_C,0x13f624
13f61a:  mulu r14,r13
13f61c:  add r12,0xfe0c
13f620:  mov r4,r12
13f622:  jmpr cc_UC,0x13f62e
13f624:  neg r13
13f626:  mulu r14,r13
13f628:  sub r12,0xfe0c
13f62c:  mov r4,r12
13f62e:  rets

;;;; lib_limit_u8 @ 13f630  callers: 13d20a 124686 12b9fe 1246d0 12bb72 126534 1337b4 12a65a 13b36e 1268f2 137422
13f630:  cmp r12,#0xff
13f634:  jmpr cc_ULE,0x13f63c
13f636:  mov r4,#0xff
13f63a:  rets
13f63c:  mov r4,r12
13f63e:  rets

;;;; lib_ret_stub_13e9c8 @ 13f640  callers: 
13f640:  rets

;;;; lib_shr_u32_sat16 @ 13f642  callers: 12aea2
13f642:  mov r4,r12
13f644:  shr r4,r14
13f646:  mov r12,r13
13f648:  shr r12,r14
13f64a:  cmp r12,#0x0
13f64c:  jmpr cc_EQ,0x13f654
13f64e:  mov r4,0xff1e
13f652:  jmpr cc_UC,0x13f65e
13f654:  sub r14,#0x10
13f658:  neg r14
13f65a:  shl r13,r14
13f65c:  or r4,r13
13f65e:  rets

;;;; lib_shl3_s16_sat @ 13f660  callers: 127492
13f660:  cmp r12,#0xf000
13f664:  jmpr cc_SGE,0x13f66c
13f666:  mov r4,#0x8000
13f66a:  rets
13f66c:  cmp r12,#0x1000
13f670:  jmpr cc_SLE,0x13f678
13f672:  mov r4,#0x7fff
13f676:  rets
13f678:  shl r12,#0x3
13f67a:  mov r4,r12
13f67c:  rets
