
;;;; ign_altmode_reset_trampoline1 @ 13c02c  callers: 12c90c
13c02c:  calls 0x13c16e
13c030:  rets

;;;; ign_altmode_reset_trampoline2 @ 13c032  callers: 12c7c0
13c032:  calls 0x13c16e
13c036:  rets

;;;; ign_altmode_reset_trampoline3 @ 13c038  callers: 12c9d6
13c038:  calls 0x13c16e
13c03c:  rets

;;;; ign_altmode_switch @ 13c03e  callers: 13895c
13c03e:  mov [-r0],r7
13c040:  mov [-r0],r6
13c042:  movbz r4,0x33e
13c046:  and r4,#0x1
13c048:  jmpa cc_EQ,0x13c146
13c04c:  mov r12,#0xff
13c050:  movbz r13,0xe7f8
13c054:  calls 0x13e710
13c058:  movbz r13,RL4
13c05a:  movbz r12,0xe26c
13c05e:  calls 0x13e918
13c062:  movb RL7,RL4
13c064:  movb 0xe2ca,RL7
13c068:  mov r12,#0x5adb
13c06c:  movbz r13,RL7
13c06e:  calls 0x13e3c2
13c072:  mov r12,#0x2f2a
13c076:  mov r13,0xe43e
13c07a:  calls 0x13e416
13c07e:  mov r12,#0x22fb
13c082:  calls 0x13e49a
13c086:  movb RL6,RL4
13c088:  jb 0xfd50.0xb,0x13c0b8
13c08c:  jnb 0xfd20.0xd,0x13c0de
13c090:  movb RL4,0xe225
13c094:  cmpb RL4,0x22f0
13c098:  jmpr cc_ULE,0x13c0de
13c09a:  jb 0xfd50.0x0,0x13c0de
13c09e:  mov r4,0xe564
13c0a2:  cmp r4,0x2f28
13c0a6:  jmpr cc_ULE,0x13c0de
13c0a8:  cmpb RL6,0x22f7
13c0ac:  jmpr cc_ULE,0x13c0de
13c0ae:  bset 0xfd50.0xb
13c0b0:  bset 0xfd50.0xa
13c0b2:  movb 0xe290,0xff1c
13c0b6:  jmpr cc_UC,0x13c0de
13c0b8:  movb RL4,0xe225
13c0bc:  cmpb RL4,0x22f0
13c0c0:  jmpr cc_C,0x13c0d6
13c0c2:  mov r4,0xe564
13c0c6:  cmp r4,0x2f28
13c0ca:  jmpr cc_C,0x13c0d6
13c0cc:  jb 0xfd50.0x0,0x13c0d6
13c0d0:  cmpb RL6,0x22f8
13c0d4:  jmpr cc_NC,0x13c0de
13c0d6:  bclr 0xfd50.0xb
13c0d8:  bset 0xfd50.0xa
13c0da:  movb 0xe290,0xff1c
13c0de:  jb 0xfd50.0xb,0x13c114
13c0e2:  movb RL4,0xe290
13c0e6:  cmpb RL4,0x22f1
13c0ea:  jmpr cc_ULE,0x13c0ee
13c0ec:  bclr 0xfd72.0xb
13c0ee:  movb RL4,0xe290
13c0f2:  cmpb RL4,0x22f2
13c0f6:  jmpr cc_ULE,0x13c0fa
13c0f8:  bclr 0xfd50.0x8
13c0fa:  movb RL4,0xe290
13c0fe:  cmpb RL4,0x22f3
13c102:  jmpr cc_ULE,0x13c106
13c104:  bclr 0xfd50.0x9
13c106:  movb RL4,0xe290
13c10a:  cmpb RL4,0x22f9
13c10e:  jmpr cc_ULE,0x13c154
13c110:  bclr 0xfd50.0xa
13c112:  jmpr cc_UC,0x13c154
13c114:  movb RL4,0xe290
13c118:  cmpb RL4,0x22f4
13c11c:  jmpr cc_ULE,0x13c120
13c11e:  bset 0xfd72.0xb
13c120:  movb RL4,0xe290
13c124:  cmpb RL4,0x22f5
13c128:  jmpr cc_ULE,0x13c12c
13c12a:  bset 0xfd50.0x8
13c12c:  movb RL4,0xe290
13c130:  cmpb RL4,0x22f6
13c134:  jmpr cc_ULE,0x13c138
13c136:  bset 0xfd50.0x9
13c138:  movb RL4,0xe290
13c13c:  cmpb RL4,0x22fa
13c140:  jmpr cc_ULE,0x13c154
13c142:  bclr 0xfd50.0xa
13c144:  jmpr cc_UC,0x13c154
13c146:  bclr 0xfd50.0xb
13c148:  movb 0xe290,0xff1c
13c14c:  bclr 0xfd72.0xb
13c14e:  bclr 0xfd50.0x9
13c150:  bclr 0xfd50.0x8
13c152:  bclr 0xfd50.0xa
13c154:  calls 0x13bffa
13c158:  mov r6,[r0+]
13c15a:  mov r7,[r0+]
13c15c:  rets

;;;; ign_altmode_timer_tick @ 13c15e  callers: 13866a
13c15e:  movbz r12,0xe290
13c162:  mov r13,#0x1
13c164:  calls 0x13e602
13c168:  movb 0xe290,RL4
13c16c:  rets

;;;; ign_altmode_reset @ 13c16e  callers: 13c02c 13c032 13c038
13c16e:  bclr 0xfd50.0xb
13c170:  bclr 0xfd50.0x8
13c172:  bclr 0xfd50.0x9
13c174:  bclr 0xfd72.0xb
13c176:  bclr 0xfd50.0xa
13c178:  movb 0xe290,0xff1c
13c17c:  calls 0x13bffa
13c180:  rets

;;;; vss_aux_chan_enable @ 13c182  callers: 12c7c0
13c182:  movb RL4,0x342
13c186:  andb RL4,#0x1
13c188:  jmpr cc_EQ,0x13c1a0
13c18a:  jb 0xfd52.0x2,0x13c1a0
13c18e:  calls 0x13c634
13c192:  calls 0x119272
13c196:  calls 0x119240
13c19a:  calls 0x1192a6
13c19e:  jmpr cc_UC,0x13c1be
13c1a0:  bclr 0xfd52.0x1
13c1a2:  movb RL4,0x342
13c1a6:  andb RL4,#0x1
13c1a8:  jmpr cc_NE,0x13c1be
13c1aa:  bclr 0xfdd6.0x3
13c1ac:  calls 0x119272
13c1b0:  bclr 0xfdd6.0x4
13c1b2:  calls 0x119240
13c1b6:  bclr 0xfdd6.0x2
13c1b8:  calls 0x1192a6
13c1bc:  bclr 0xfd52.0x2
13c1be:  bmov 0xfd50.0xe,0xfdd6.0x3
13c1c2:  bmov 0xfd50.0xf,0xfdd6.0x4
13c1c6:  bmov 0xfd50.0xd,0xfdd6.0x2
13c1ca:  rets

;;;; vss_aux_init @ 13c1cc  callers: 12c90c
13c1cc:  mov [-r0],r6
13c1ce:  movb RL4,0xf6f7
13c1d2:  movb 0xe298,RL4
13c1d6:  mov 0xe582,0xff1e
13c1da:  mov 0xe580,0xff1e
13c1de:  mov 0xe584,0xff1c
13c1e2:  mov 0xe586,0xff1c
13c1e6:  movb 0xe069,0xff1c
13c1ea:  movb 0xe04a,0xff1c
13c1ee:  bclr 0xfd52.0x4
13c1f0:  bclr 0xfd50.0xc
13c1f2:  mov r4,#0x0
13c1f4:  bmov r4.0x0,0xfdd6.0x3
13c1f8:  shl r4,#0x2
13c1fa:  movb RL6,RL4
13c1fc:  mov r4,#0x0
13c1fe:  bmov r4.0x0,0xfdd6.0x4
13c202:  shl r4,#0x1
13c204:  orb RL6,RL4
13c206:  movb RL4,#0x0
13c208:  bmov r4.0x0,0xfdd6.0x2
13c20c:  orb RL6,RL4
13c20e:  calls 0x119240
13c212:  calls 0x119272
13c216:  calls 0x1192a6
13c21a:  cmpb RL6,#0x1
13c21c:  jmpr cc_EQ,0x13c228
13c21e:  cmpb RL6,#0x2
13c220:  jmpr cc_EQ,0x13c22e
13c222:  cmpb RL6,#0x4
13c224:  jmpr cc_EQ,0x13c234
13c226:  jmpr cc_UC,0x13c23a
13c228:  calls 0x11927c
13c22c:  jmpr cc_UC,0x13c242
13c22e:  calls 0x119218
13c232:  jmpr cc_UC,0x13c242
13c234:  calls 0x119248
13c238:  jmpr cc_UC,0x13c242
13c23a:  movb RL6,#0x0
13c23c:  bclr 0xfdd6.0x3
13c23e:  bclr 0xfdd6.0x4
13c240:  bclr 0xfdd6.0x2
13c242:  cmpb RL6,#0x0
13c244:  jmpr cc_EQ,0x13c24a
13c246:  bset 0xfd52.0x2
13c248:  jmpr cc_UC,0x13c24c
13c24a:  bclr 0xfd52.0x2
13c24c:  bmov 0xfd50.0xe,0xfdd6.0x3
13c250:  bmov 0xfd50.0xf,0xfdd6.0x4
13c254:  bmov 0xfd50.0xd,0xfdd6.0x2
13c258:  mov r6,[r0+]
13c25a:  rets

;;;; vss_aux_disable @ 13c25c  callers: 1382c8
13c25c:  mov [-r0],r12
13c25e:  bclr 0xfdd6.0x2
13c260:  bclr 0xfdd6.0x4
13c262:  bclr 0xfdd6.0x3
13c264:  bclr 0xfd52.0x2
13c266:  calls 0x119240
13c26a:  calls 0x119272
13c26e:  calls 0x1192a6
13c272:  movbz r4,0x342
13c276:  and r4,#0x1
13c278:  jmpr cc_EQ,0x13c27e
13c27a:  calls 0x13c634
13c27e:  bmov 0xfd50.0xe,0xfdd6.0x3
13c282:  bmov 0xfd50.0xf,0xfdd6.0x4
13c286:  bmov 0xfd50.0xd,0xfdd6.0x2
13c28a:  add r0,#0x2
13c28c:  rets

;;;; vss_aux_scan_task @ 13c28e  callers: 1389b0
13c28e:  jnb 0xfd52.0x1,0x13c31a
13c292:  bclr 0xfd52.0x0
13c294:  bclr 0xfd52.0x3
13c296:  movb RL4,0xe294
13c29a:  jmpr cc_EQ,0x13c2a6
13c29c:  cmpb RL4,#0x1
13c29e:  jmpr cc_EQ,0x13c2c6
13c2a0:  cmpb RL4,#0x2
13c2a2:  jmpr cc_EQ,0x13c2ea
13c2a4:  jmpr cc_UC,0x13c30e
13c2a6:  movb RL4,0xe297
13c2aa:  jmpr cc_EQ,0x13c2b4
13c2ac:  calls 0x11927c
13c2b0:  movb 0xe297,0xff1c
13c2b4:  calls 0x13c530
13c2b8:  bmov 0xfdd6.0x2,0xfd52.0x0
13c2bc:  jnb 0xfd52.0x3,0x13c31a
13c2c0:  calls 0x1192a6
13c2c4:  jmpr cc_UC,0x13c31a
13c2c6:  movb RL4,0xe297
13c2ca:  cmpb RL4,#0x1
13c2cc:  jmpr cc_EQ,0x13c2d8
13c2ce:  calls 0x119248
13c2d2:  movb RL4,#0x1
13c2d4:  movb 0xe297,RL4
13c2d8:  calls 0x13c530
13c2dc:  bmov 0xfdd6.0x3,0xfd52.0x0
13c2e0:  jnb 0xfd52.0x3,0x13c31a
13c2e4:  calls 0x119272
13c2e8:  jmpr cc_UC,0x13c31a
13c2ea:  movb RL4,0xe297
13c2ee:  cmpb RL4,#0x2
13c2f0:  jmpr cc_EQ,0x13c2fc
13c2f2:  calls 0x119218
13c2f6:  movb RL4,#0x2
13c2f8:  movb 0xe297,RL4
13c2fc:  calls 0x13c530
13c300:  bmov 0xfdd6.0x4,0xfd52.0x0
13c304:  jnb 0xfd52.0x3,0x13c31a
13c308:  calls 0x119240
13c30c:  jmpr cc_UC,0x13c31a
13c30e:  movb 0xe294,0xff1c
13c312:  movb 0xe295,0xff1c
13c316:  movb 0xe297,0xff1e
13c31a:  bmov 0xfd50.0xe,0xfdd6.0x3
13c31e:  bmov 0xfd50.0xf,0xfdd6.0x4
13c322:  bmov 0xfd50.0xd,0xfdd6.0x2
13c326:  rets

;;;; vss_aux_signal_monitor @ 13c328  callers: 138802
13c328:  mov [-r0],r6
13c32a:  jb 0xfd52.0x2,0x13c332
13c32e:  jmpa cc_UC,0x13c52c
13c332:  jmpa cc_UC,0x13c4ba
13c336:  movb RL4,0xe069
13c33a:  jmpr cc_EQ,0x13c35a
13c33c:  mov r4,0xe580
13c340:  mov 0xe582,r4
13c344:  movb RL4,0xe298
13c348:  subb 0xe298,0xff1e
13c34c:  movbz r4,RL4
13c34e:  shl r4,#0x1
13c350:  mov r5,[r4+#0xf89e]
13c354:  mov 0xe580,r5
13c358:  jmpr cc_UC,0x13c36e
13c35a:  mov 0xe580,0xff1e
13c35e:  subb 0xe298,0xff1e
13c362:  mov 0xe586,0xff1c
13c366:  movb RL4,0x2355
13c36a:  movb 0xe02e,RL4
13c36e:  movb RL4,#0x7
13c370:  andb 0xe298,RL4
13c374:  movb RL4,#0x1f
13c378:  movb 0xe069,RL4
13c37c:  jb 0xfd90.0x7,0x13c38a
13c380:  movb RL5,0xe281
13c384:  cmpb RL5,0x2354
13c388:  jmpr cc_UGT,0x13c3aa
13c38a:  bclr 0xfd52.0x4
13c38c:  mov r12,#0x0
13c38e:  mov r13,#0xb
13c392:  mov r14,#0x0
13c394:  calls 0x12a1a4
13c398:  movb RL4,0x2355
13c39c:  movb 0xe02e,RL4
13c3a0:  movb RL5,0x2356
13c3a4:  movb 0xe02f,RL5
13c3a8:  jmpr cc_UC,0x13c3fc
13c3aa:  movb RL4,0xe02e
13c3ae:  jmpr cc_NE,0x13c3f4
13c3b0:  mov r4,0xe580
13c3b4:  cmp r4,0x2f3e
13c3b8:  jmpr cc_UGT,0x13c3d2
13c3ba:  bclr 0xfd52.0x4
13c3bc:  mov r12,#0x0
13c3be:  mov r13,#0xb
13c3c2:  mov r14,#0x0
13c3c4:  calls 0x12a1a4
13c3c8:  movb RL4,0x2356
13c3cc:  movb 0xe02f,RL4
13c3d0:  jmpr cc_UC,0x13c3fc
13c3d2:  movb RL4,0xe02f
13c3d6:  jmpr cc_NE,0x13c3fc
13c3d8:  bset 0xfd52.0x4
13c3da:  mov r12,#0x1
13c3dc:  mov r13,#0xb
13c3e0:  mov r14,#0x0
13c3e2:  calls 0x12a1a4
13c3e6:  mov 0xe580,0xff1e
13c3ea:  movb RL4,0x2356
13c3ee:  movb 0xe02f,RL4
13c3f2:  jmpr cc_UC,0x13c3fc
13c3f4:  movb RL4,0x2356
13c3f8:  movb 0xe02f,RL4
13c3fc:  jb 0xfd90.0x4,0x13c4b4
13c400:  mov r4,0xe582
13c404:  cmp r4,0x2f62
13c408:  jmpr cc_NC,0x13c44c
13c40a:  mov r5,0xe580
13c40e:  cmp r5,0x2f62
13c412:  jmpr cc_NC,0x13c44c
13c414:  mov r12,r5
13c416:  mov r13,r4
13c418:  calls 0x13e728
13c41c:  mov r5,#0x0
13c41e:  mov r10,#0x0
13c420:  mov r11,#0x1
13c422:  calls 0x13e142
13c426:  mov r12,r4
13c428:  mov r13,r5
13c42a:  mov r14,0xe582
13c42e:  calls 0x13e930
13c432:  mov 0xe584,r4
13c436:  mov r12,0xe586
13c43a:  mov r13,r4
13c43c:  movbz r14,0x2357
13c440:  shl r14,#0x8
13c442:  calls 0x13e99e
13c446:  mov 0xe586,r4
13c44a:  jmpr cc_UC,0x13c452
13c44c:  mov 0xe586,0xff1c
13c450:  bclr 0xfd50.0xc
13c452:  movbz r4,0xe281
13c456:  mov r1,r4
13c458:  shl r1,#0x2
13c45a:  sub r1,r4
13c45c:  sub r1,#0x1e
13c460:  cmp r1,#0xff
13c464:  jmpr cc_SLE,0x13c46c
13c466:  mov r4,#0xff
13c46a:  jmpr cc_UC,0x13c476
13c46c:  cmp r1,#0x0
13c46e:  jmpr cc_SGE,0x13c474
13c470:  mov r4,#0x0
13c472:  jmpr cc_UC,0x13c476
13c474:  mov r4,r1
13c476:  movb RL6,RL4
13c478:  movb 0xe2cb,RL6
13c47c:  mov r12,#0x5ae5
13c480:  movbz r13,RL6
13c482:  calls 0x13e372
13c486:  movb RL4,0xe281
13c48a:  cmpb RL4,0x2359
13c48e:  jmpr cc_ULE,0x13c4aa
13c490:  mov r12,#0x2f40
13c494:  calls 0x13e480
13c498:  cmp r4,0xe586
13c49c:  jmpr cc_NC,0x13c4aa
13c49e:  bset 0xfd50.0xc
13c4a0:  movb RL4,0x2358
13c4a4:  movb 0xe04a,RL4
13c4a8:  jmpr cc_UC,0x13c4ba
13c4aa:  movb RL4,0xe04a
13c4ae:  jmpr cc_NE,0x13c4ba
13c4b0:  bclr 0xfd50.0xc
13c4b2:  jmpr cc_UC,0x13c4ba
13c4b4:  mov 0xe586,0xff1c
13c4b8:  bclr 0xfd50.0xc
13c4ba:  movb RL4,0xe298
13c4be:  cmpb RL4,0xf6f7
13c4c2:  jmpa cc_NE,0x13c336
13c4c6:  movb RL5,0xe069
13c4ca:  jmpr cc_NE,0x13c52c
13c4cc:  mov 0xe580,0xff1e
13c4d0:  bclr 0xfd50.0xc
13c4d2:  jb 0xfd90.0x7,0x13c4e0
13c4d6:  movb RL3,0xe281
13c4da:  cmpb RL3,0x2354
13c4de:  jmpr cc_UGT,0x13c500
13c4e0:  bclr 0xfd52.0x4
13c4e2:  mov r12,#0x0
13c4e4:  mov r13,#0xb
13c4e8:  mov r14,#0x0
13c4ea:  calls 0x12a1a4
13c4ee:  movb RL4,0x2355
13c4f2:  movb 0xe02e,RL4
13c4f6:  movb RL5,0x2356
13c4fa:  movb 0xe02f,RL5
13c4fe:  jmpr cc_UC,0x13c52c
13c500:  movb RL4,0xe02e
13c504:  jmpr cc_NE,0x13c524
13c506:  movb RL5,0xe02f
13c50a:  jmpr cc_NE,0x13c52c
13c50c:  bset 0xfd52.0x4
13c50e:  mov r12,#0x1
13c510:  mov r13,#0xb
13c514:  mov r14,#0x0
13c516:  calls 0x12a1a4
13c51a:  movb RL4,0x2356
13c51e:  movb 0xe02f,RL4
13c522:  jmpr cc_UC,0x13c52c
13c524:  movb RL4,0x2356
13c528:  movb 0xe02f,RL4
13c52c:  mov r6,[r0+]
13c52e:  rets

;;;; vss_aux_plausibility @ 13c530  callers: 13c28e
13c530:  movbz r12,0xe295
13c534:  mov r13,#0x1
13c536:  calls 0x13e602
13c53a:  movb 0xe295,RL4
13c53e:  cmpb RL4,#0x5
13c540:  jmpr cc_C,0x13c61a
13c542:  jb 0xfd90.0x7,0x13c61a
13c546:  movb RL5,0x234c
13c54a:  cmpb RL5,0xe281
13c54e:  jmpr cc_NC,0x13c61a
13c550:  movb RL3,0xe281
13c554:  cmpb RL3,0x234d
13c558:  jmpr cc_NC,0x13c61a
13c55a:  movb RL2,0xe282
13c55e:  cmpb RL2,0x234e
13c562:  jmpr cc_NC,0x13c61a
13c564:  movbz r12,0xe296
13c568:  mov r13,#0x1
13c56a:  calls 0x13e602
13c56e:  movb 0xe296,RL4
13c572:  mov r12,0xf8ae
13c576:  movbz r13,0x234f
13c57a:  mov r14,0xf8b2
13c57e:  calls 0x13e948
13c582:  mov r12,r4
13c584:  calls 0x13e9b8
13c588:  movb 0xe293,RL4
13c58c:  movb RL5,0xe281
13c590:  cmpb RL5,0xe291
13c594:  jmpr cc_NC,0x13c5aa
13c596:  movb 0xe291,RL5
13c59a:  movb RL3,0xe281
13c59e:  cmpb RL3,0xe292
13c5a2:  jmpr cc_ULE,0x13c5b8
13c5a4:  movb 0xe292,RL3
13c5a8:  jmpr cc_UC,0x13c5b8
13c5aa:  movb RL4,0xe281
13c5ae:  cmpb RL4,0xe292
13c5b2:  jmpr cc_ULE,0x13c5b8
13c5b4:  movb 0xe292,RL4
13c5b8:  movb RL4,0x2350
13c5bc:  cmpb RL4,0xe293
13c5c0:  jmpr cc_NC,0x13c5f8
13c5c2:  movb RL5,0xe293
13c5c6:  cmpb RL5,0x2351
13c5ca:  jmpr cc_NC,0x13c5f8
13c5cc:  movb RL3,0xe296
13c5d0:  cmpb RL3,0x2353
13c5d4:  jmpr cc_C,0x13c626
13c5d6:  movbz r12,0x2352
13c5da:  movbz r4,0xe291
13c5de:  mul r12,r4
13c5e0:  mov r12,0xfe0e
13c5e4:  ashr r12,#0x4
13c5e6:  calls 0x13e9b8
13c5ea:  cmpb RL4,0xe292
13c5ee:  jmpr cc_NC,0x13c626
13c5f0:  bset 0xfd52.0x2
13c5f2:  bset 0xfd52.0x0
13c5f4:  bclr 0xfd52.0x1
13c5f6:  jmpr cc_UC,0x13c626
13c5f8:  movbz r12,0xe294
13c5fc:  mov r13,#0x1
13c5fe:  calls 0x13e602
13c602:  movb 0xe294,RL4
13c606:  movb 0xe295,0xff1c
13c60a:  movb 0xe296,0xff1c
13c60e:  bset 0xfd52.0x3
13c610:  movb 0xe291,0xff1e
13c614:  movb 0xe292,0xff1c
13c618:  jmpr cc_UC,0x13c626
13c61a:  movb 0xe296,0xff1c
13c61e:  movb 0xe291,0xff1e
13c622:  movb 0xe292,0xff1c
13c626:  movb RL4,0xe294
13c62a:  cmpb RL4,#0x3
13c62c:  jmpr cc_C,0x13c632
13c62e:  movb 0xe294,0xff1c
13c632:  rets

;;;; vss_aux_detect_reset @ 13c634  callers: 13c25c 13c182
13c634:  bset 0xfd52.0x1
13c636:  movb 0xe294,0xff1c
13c63a:  movb 0xe295,0xff1c
13c63e:  movb 0xe296,0xff1c
13c642:  movb 0xe291,0xff1e
13c646:  movb 0xe292,0xff1c
13c64a:  movb 0xe297,0xff1e
13c64e:  rets

;;;; idle_aux_load_clear_a @ 13c650  callers: 12c7c0
13c650:  calls 0x13c69a
13c654:  rets

;;;; idle_aux_load_clear_b @ 13c656  callers: 12c8a2
13c656:  calls 0x13c69a
13c65a:  rets

;;;; os_nop_stub_13c65c @ 13c65c  callers: 12c90c
13c65c:  rets

;;;; idle_aux_load_clear_c @ 13c65e  callers: 12c9d6
13c65e:  calls 0x13c69a
13c662:  rets

;;;; idle_aux_load_reset @ 13c664  callers: 1382c8
13c664:  bclr 0xfdd6.0x5
13c666:  rets

;;;; idle_aux_load_input @ 13c668  callers: 1388cc
13c668:  bmov 0xfd6c.0x2,0xfdb6.0x9
13c66c:  jmpr cc_NN,0x13c68a
13c66e:  jb 0xfd24.0x2,0x13c67e
13c672:  movbz r4,0x235a
13c676:  shl r4,#0x6
13c678:  mov 0xe588,r4
13c67c:  jmpr cc_UC,0x13c68e
13c67e:  movbz r4,0x235b
13c682:  shl r4,#0x6
13c684:  mov 0xe588,r4
13c688:  jmpr cc_UC,0x13c68e
13c68a:  mov 0xe588,0xff1c
13c68e:  jnb 0xfd6c.0x2,0x13c694
13c692:  bset 0xfdd6.0x5
13c694:  bmov 0xfd7a.0x6,0xfdd6.0x5
13c698:  rets

;;;; idle_aux_load_clear @ 13c69a  callers: 13c656 13c650 13c65e
13c69a:  mov 0xe588,0xff1c
13c69e:  rets

;;;; diag_capture_180deg @ 13c6a0  callers: 13870c 13866a
13c6a0:  movbz r4,0x33d
13c6a4:  and r4,#0x1
13c6a6:  jmpr cc_EQ,0x13c6ca
13c6a8:  jnb 0xfd44.0xb,0x13c6e6
13c6ac:  jb 0xfd44.0xc,0x13c6e6
13c6b0:  mov r12,#0x1a6
13c6b4:  mov r13,#0x10
13c6b8:  calls 0x13c762
13c6bc:  mov r4,0xe4d8
13c6c0:  jmpr cc_EQ,0x13c6e6
13c6c2:  sub r4,#0x1
13c6c4:  mov 0xe4d8,r4
13c6c8:  rets
13c6ca:  mov r12,#0x5e
13c6ce:  movbz r4,0xf777
13c6d2:  mov r5,#0x52
13c6d6:  mulu r4,r5
13c6d8:  mov r4,0xfe0e
13c6dc:  add r12,r4
13c6de:  movbz r13,0xf777
13c6e2:  calls 0x13c762
13c6e6:  rets

;;;; diag_capture_4ms @ 13c6e8  callers: 138780
13c6e8:  movbz r4,0x33d
13c6ec:  and r4,#0x1
13c6ee:  jmpr cc_EQ,0x13c71a
13c6f0:  bxor 0xfd10.0x2,0xff1e.0x0
13c6f4:  jb 0xfd44.0xb,0x13c726
13c6f8:  jnb 0xfd10.0x2,0x13c726
13c6fc:  jb 0xfd44.0xc,0x13c726
13c700:  mov r12,#0x1a6
13c704:  mov r13,#0x10
13c708:  calls 0x13c762
13c70c:  mov r4,0xe4d8
13c710:  jmpr cc_EQ,0x13c726
13c712:  sub r4,#0x1
13c714:  mov 0xe4d8,r4
13c718:  jmpr cc_UC,0x13c726
13c71a:  mov r12,#0x1a6
13c71e:  mov r13,#0x10
13c722:  calls 0x13c762
13c726:  mov r4,0x5e
13c72a:  jmpr cc_NE,0x13c752
13c72c:  mov r5,0xb0
13c730:  jmpr cc_NE,0x13c752
13c732:  mov r2,0x102
13c736:  jmpr cc_NE,0x13c752
13c738:  mov r3,0x154
13c73c:  jmpr cc_NE,0x13c752
13c73e:  mov r1,0x1a6
13c742:  jmpr cc_NE,0x13c752
13c744:  mov r2,0x1f8
13c748:  jmpr cc_NE,0x13c752
13c74a:  movb RL4,#0x10
13c74e:  movb 0xc000,RL4
13c752:  rets

;;;; diag_capture_block6 @ 13c754  callers: 
13c754:  mov r12,#0x1f8
13c758:  mov r13,#0x20
13c75c:  calls 0x13c762
13c760:  rets

;;;; diag_capture_walk @ 13c762  callers: 13c6e8 13c6a0 13c754
13c762:  mov [-r0],r9
13c764:  mov [-r0],r6
13c766:  mov r14,[r12+]
13c768:  jmpr cc_EQ,0x13c78e
13c76a:  jmpr cc_UC,0x13c784
13c76c:  mov r15,[r12+]
13c76e:  cmp r15,#0xe000
13c772:  jmpr cc_C,0x13c782
13c774:  mov r2,r15
13c776:  mov r6,r2
13c778:  mov r9,r6
13c77a:  and r9,#0x3fff
13c77e:  mov r4,r9
13c780:  movb [r4],[r6]
13c782:  sub r14,#0x1
13c784:  cmp r14,#0x0
13c786:  jmpr cc_UGT,0x13c76c
13c788:  mov r4,r13
13c78a:  movb 0xc000,RL4
13c78e:  mov r6,[r0+]
13c790:  mov r9,[r0+]
13c792:  rets

;;;; immo_seed_init @ 13c794  callers: 12ca90
13c794:  jb 0xfd58.0xd,0x13c7a8
13c798:  movb RL4,0x341
13c79c:  andb RL4,#0x20
13c7a0:  jmpr cc_EQ,0x13c7b0
13c7a2:  mov r4,0xe79e
13c7a6:  jmpr cc_NE,0x13c7b0
13c7a8:  calla cc_UC,0x13cb36
13c7ac:  mov 0xe79e,r4
13c7b0:  rets

;;;; immo_challenge_gen @ 13c7b2  callers: 12c7c0
13c7b2:  movbz r4,0x341
13c7b6:  and r4,#0x20
13c7ba:  jmpr cc_EQ,0x13c7ce
13c7bc:  mov r4,0xe79e
13c7c0:  jmpr cc_NE,0x13c7ca
13c7c2:  calla cc_UC,0x13cb36
13c7c6:  mov 0xe79e,r4
13c7ca:  calla cc_UC,0x13cb80
13c7ce:  rets

;;;; immo_response_check @ 13c7d0  callers: 13d0e4
13c7d0:  cmp r13,0xe5f2
13c7d4:  jmpr cc_NE,0x13c7e0
13c7d6:  cmp r12,0xe5f0
13c7da:  jmpr cc_NE,0x13c7e0
13c7dc:  movb RL4,#0x1
13c7de:  rets
13c7e0:  movb RL4,#0x0
13c7e2:  rets

;;;; immo_response_compute @ 13c7e4  callers: 13d0e4
13c7e4:  mov [-r0],r9
13c7e6:  mov [-r0],r8
13c7e8:  mov [-r0],r7
13c7ea:  mov [-r0],r6
13c7ec:  sub r0,#0x20
13c7f0:  movbz r4,0xe299
13c7f4:  and r4,#0x1
13c7f6:  jmpr cc_EQ,0x13c802
13c7f8:  mov r4,#0xe620
13c7fc:  mov [r0+#0x1a],r4
13c800:  jmpr cc_UC,0x13c80a
13c802:  mov r4,#0xe60c
13c806:  mov [r0+#0x1a],r4
13c80a:  movb RL6,#0x0
13c80c:  mov r4,[r0+#0x1a]
13c810:  movbz r5,RL6
13c812:  add r4,r5
13c814:  movb RL5,[r4]
13c816:  movbz r4,RL5
13c818:  movbz r5,RL6
13c81a:  shl r5,#0x1
13c81c:  add r5,r0
13c81e:  mov [r5+#0xa],r4
13c822:  addb RL6,#0x1
13c824:  cmpb RL6,#0x6
13c826:  jmpr cc_C,0x13c80c
13c828:  movb RL6,#0x0
13c82a:  mov r4,[r0+#0x12]
13c82e:  mov [r0+#0x16],r4
13c832:  mov r7,r4
13c834:  and r7,#0xaa
13c838:  mov r5,r7
13c83a:  shr r5,#0x1
13c83c:  mov [r0+#0x18],r5
13c840:  mov r2,[r0+#0x14]
13c844:  mov [r0+#0x16],r2
13c848:  mov r9,r2
13c84a:  and r9,#0xaa
13c84e:  mov r8,r2
13c850:  and r8,#0x55
13c854:  shl r8,#0x1
13c856:  mov r4,[r0+#0x12]
13c85a:  xor r4,r9
13c85c:  xor r4,r5
13c85e:  mov [r0+#0x14],r4
13c862:  mov r3,[r0+#0x10]
13c866:  xor r3,r7
13c868:  xor r3,r5
13c86a:  mov [r0+#0x12],r3
13c86e:  mov r1,[r0+#0xe]
13c872:  mov [r0+#0x10],r1
13c876:  mov r2,[r0+#0xc]
13c87a:  xor r2,r5
13c87c:  mov [r0+#0xe],r2
13c880:  mov r2,[r0+#0xa]
13c884:  mov [r0+#0xc],r2
13c888:  xor r5,r7
13c88a:  xor r5,r8
13c88c:  mov [r0+#0xa],r5
13c890:  and r5,#0xf
13c894:  movb RL4,[r5+#0x60d6]
13c898:  movbz r12,RL4
13c89a:  mov r13,r3
13c89c:  calla cc_UC,0x13cc5e
13c8a0:  movbz r4,RL4
13c8a2:  mov [r0+#0x1c],r4
13c8a6:  mov r5,[r0+#0xa]
13c8aa:  shr r5,#0x4
13c8ac:  and r5,#0xf
13c8b0:  movb RL4,[r5+#0x60e6]
13c8b4:  movbz r12,RL4
13c8b6:  mov r13,[r0+#0x14]
13c8ba:  calla cc_UC,0x13cc5e
13c8be:  movbz r4,RL4
13c8c0:  mov [r0+#0x1e],r4
13c8c4:  mov r5,[r0+#0x1c]
13c8c8:  xor r5,r4
13c8ca:  movbz r2,RL6
13c8cc:  movb [r2+#0xe5f4],RL5
13c8d0:  addb RL6,#0x1
13c8d2:  cmpb RL6,#0x17
13c8d6:  jmpr cc_C,0x13c82a
13c8d8:  movbz r4,0xe5e6
13c8dc:  mov [r0],r4
13c8de:  movbz r5,0xe5e5
13c8e2:  mov [r0+#0x2],r5
13c8e6:  movbz r2,0xe5e4
13c8ea:  mov [r0+#0x4],r2
13c8ee:  movbz r3,0xe5e3
13c8f2:  mov [r0+#0x6],r3
13c8f6:  movbz r1,0xe5e2
13c8fa:  mov [r0+#0x8],r1
13c8fe:  movbz r12,0xe5f8
13c902:  mov r13,r4
13c904:  calla cc_UC,0x13cc2a
13c908:  movbz r4,RL4
13c90a:  mov [r0],r4
13c90c:  movbz r12,0xe5f7
13c910:  mov r13,[r0+#0x2]
13c914:  calla cc_UC,0x13cc1a
13c918:  movbz r4,RL4
13c91a:  mov [r0+#0x2],r4
13c91e:  movbz r12,0xe5f6
13c922:  mov r13,[r0+#0x4]
13c926:  calla cc_UC,0x13cc1a
13c92a:  movbz r4,RL4
13c92c:  mov [r0+#0x4],r4
13c930:  movbz r12,0xe5f5
13c934:  mov r13,[r0+#0x6]
13c938:  calla cc_UC,0x13cc1a
13c93c:  movbz r4,RL4
13c93e:  mov [r0+#0x6],r4
13c942:  movbz r12,0xe5f4
13c946:  mov r13,[r0+#0x8]
13c94a:  calla cc_UC,0x13cc1a
13c94e:  movbz r4,RL4
13c950:  mov [r0+#0x8],r4
13c954:  mov r12,[r0]
13c956:  movbz r13,0xe5f9
13c95a:  calla cc_UC,0x13cc1a
13c95e:  movbz r4,RL4
13c960:  mov r5,[r0+#0x2]
13c964:  xor r5,r4
13c966:  mov [r0],r5
13c968:  mov r12,r5
13c96a:  movbz r13,0xe5fa
13c96e:  calla cc_UC,0x13cc2a
13c972:  movbz r4,RL4
13c974:  mov r5,[r0+#0x4]
13c978:  xor r4,r5
13c97a:  mov [r0+#0x2],r4
13c97e:  mov r12,r4
13c980:  movbz r13,0xe5fb
13c984:  calla cc_UC,0x13cc2a
13c988:  movbz r4,RL4
13c98a:  mov r5,[r0+#0x6]
13c98e:  xor r4,r5
13c990:  mov [r0+#0x4],r4
13c994:  mov r12,r4
13c996:  movbz r13,0xe5fc
13c99a:  calla cc_UC,0x13cc2a
13c99e:  movbz r4,RL4
13c9a0:  mov r5,[r0+#0x8]
13c9a4:  xor r4,r5
13c9a6:  mov [r0+#0x6],r4
13c9aa:  movbz r12,0xe600
13c9ae:  mov r13,[r0]
13c9b0:  calla cc_UC,0x13cc1a
13c9b4:  movbz r4,RL4
13c9b6:  mov [r0],r4
13c9b8:  movbz r12,0xe5ff
13c9bc:  mov r13,[r0+#0x2]
13c9c0:  calla cc_UC,0x13cc1a
13c9c4:  movbz r4,RL4
13c9c6:  mov [r0+#0x2],r4
13c9ca:  movbz r12,0xe5fe
13c9ce:  mov r13,[r0+#0x4]
13c9d2:  calla cc_UC,0x13cc2a
13c9d6:  movbz r4,RL4
13c9d8:  mov [r0+#0x4],r4
13c9dc:  movbz r12,0xe5fd
13c9e0:  mov r13,[r0+#0x6]
13c9e4:  calla cc_UC,0x13cc2a
13c9e8:  movbz r4,RL4
13c9ea:  mov [r0+#0x6],r4
13c9ee:  mov r12,r4
13c9f0:  mov r5,[r0+#0x4]
13c9f4:  xor r12,r5
13c9f6:  movbz r13,0xe601
13c9fa:  calla cc_UC,0x13cc1a
13c9fe:  movbz r7,RL4
13ca00:  mov r4,[r0+#0x6]
13ca04:  xor r4,r7
13ca06:  mov [r0+#0x6],r4
13ca0a:  mov r5,[r0+#0x4]
13ca0e:  xor r5,r7
13ca10:  mov [r0+#0x4],r5
13ca14:  movbz r12,0xe602
13ca18:  mov r13,r5
13ca1a:  calla cc_UC,0x13cc2a
13ca1e:  movbz r4,RL4
13ca20:  mov r5,[r0+#0x2]
13ca24:  xor r5,r4
13ca26:  mov [r0+#0x2],r5
13ca2a:  movbz r12,0xe603
13ca2e:  mov r13,r5
13ca30:  calla cc_UC,0x13cc2a
13ca34:  movbz r4,RL4
13ca36:  mov r5,[r0]
13ca38:  xor r5,r4
13ca3a:  mov [r0],r5
13ca3c:  mov r12,[r0+#0x6]
13ca40:  movbz r13,0xe604
13ca44:  calla cc_UC,0x13cc2a
13ca48:  movbz r4,RL4
13ca4a:  mov [r0+#0x6],r4
13ca4e:  mov r12,[r0+#0x4]
13ca52:  movbz r13,0xe605
13ca56:  calla cc_UC,0x13cc1a
13ca5a:  movbz r4,RL4
13ca5c:  mov [r0+#0x4],r4
13ca60:  mov r12,[r0+#0x2]
13ca64:  movbz r13,0xe606
13ca68:  calla cc_UC,0x13cc1a
13ca6c:  movbz r4,RL4
13ca6e:  mov [r0+#0x2],r4
13ca72:  mov r12,[r0]
13ca74:  movbz r13,0xe607
13ca78:  calla cc_UC,0x13cc2a
13ca7c:  movbz r4,RL4
13ca7e:  mov [r0],r4
13ca80:  mov r9,[r0+#0x6]
13ca84:  mov r5,[r0+#0x2]
13ca88:  xor r9,r5
13ca8a:  movbz r2,0xe608
13ca8e:  xor r9,r2
13ca90:  mov r8,[r0+#0x4]
13ca94:  xor r8,r4
13ca96:  movbz r2,0xe608
13ca9a:  xor r8,r2
13ca9c:  movbz r12,0xe609
13caa0:  mov r13,r9
13caa2:  calla cc_UC,0x13cc2a
13caa6:  movbz r4,RL4
13caa8:  mov r9,r4
13caaa:  movbz r12,0xe60a
13caae:  mov r13,r8
13cab0:  calla cc_UC,0x13cc2a
13cab4:  movbz r4,RL4
13cab6:  mov r8,r4
13cab8:  mov r7,r9
13caba:  mov r12,r9
13cabc:  mov r13,r8
13cabe:  calla cc_UC,0x13cc1a
13cac2:  movbz r4,RL4
13cac4:  mov r9,r4
13cac6:  mov r4,r8
13cac8:  shl r4,#0x1
13caca:  and r4,#0xff
13cace:  sub r4,r7
13cad0:  and r4,#0xff
13cad4:  mov r8,r4
13cad6:  mov r4,[r0+#0x6]
13cada:  xor r4,r9
13cadc:  mov [r0+#0x6],r4
13cae0:  mov r5,[r0+#0x4]
13cae4:  xor r5,r8
13cae6:  mov [r0+#0x4],r5
13caea:  mov r2,[r0+#0x2]
13caee:  xor r2,r9
13caf0:  mov [r0+#0x2],r2
13caf4:  mov r3,[r0]
13caf6:  xor r3,r8
13caf8:  mov [r0],r3
13cafa:  shl r5,#0x8
13cafc:  or r4,r5
13cafe:  mov r5,#0x0
13cb00:  and r2,#0xf
13cb04:  mov r3,#0x0
13cb06:  mov r3,r2
13cb08:  mov r2,0xff1c
13cb0c:  or r4,r2
13cb0e:  or r5,r3
13cb10:  mov 0xe5f0,r4
13cb14:  mov 0xe5f2,r5
13cb18:  mov r2,[r0+#0x2]
13cb1c:  shr r2,#0x4
13cb1e:  mov r3,[r0]
13cb20:  shl r3,#0x4
13cb22:  or r2,r3
13cb24:  mov 0xe5ee,r2
13cb28:  add r0,#0x20
13cb2c:  mov r6,[r0+]
13cb2e:  mov r7,[r0+]
13cb30:  mov r8,[r0+]
13cb32:  mov r9,[r0+]
13cb34:  rets

;;;; immo_seed_const @ 13cb36  callers: 13c794 13c7b2
13cb36:  extp 0x0, #0x1
13cb3a:  movb RL4,0x3fa2
13cb3e:  jmpr cc_EQ,0x13cb52
13cb40:  movbz r4,RL4
13cb42:  mov r5,r4
13cb44:  extp 0x0, #0x1
13cb48:  movbz r4,0x3fa3
13cb4c:  shl r4,#0x8
13cb4e:  add r4,r5
13cb50:  ret
13cb52:  extp 0x0, #0x1
13cb56:  movb RL4,0x3f92
13cb5a:  jmpr cc_EQ,0x13cb6e
13cb5c:  movbz r4,RL4
13cb5e:  mov r5,r4
13cb60:  extp 0x0, #0x1
13cb64:  movbz r4,0x3f93
13cb68:  shl r4,#0x8
13cb6a:  add r4,r5
13cb6c:  ret
13cb6e:  mov r4,0xfe52
13cb72:  jmpr cc_EQ,0x13cb7a
13cb74:  mov r4,0xfe52
13cb78:  ret
13cb7a:  mov r4,#0xfe
13cb7e:  ret

;;;; immo_challenge_build @ 13cb80  callers: 13c7b2
13cb80:  mov [-r0],r9
13cb82:  mov [-r0],r8
13cb84:  mov [-r0],r6
13cb86:  mov r12,0xe79e
13cb8a:  calls 0x13e110
13cb8e:  calls 0x13e0c2
13cb92:  shl r4,#0x1
13cb94:  add r4,#0x1
13cb96:  mov 0xe79e,r4
13cb9a:  mov r8,r4
13cb9c:  mulu r8,r4
13cb9e:  mov r9,0xfe0c
13cba2:  mov r8,0xfe0e
13cba6:  movb RL4,0xfe52
13cbaa:  movb 0xe5e2,RL4
13cbae:  movb RL6,#0x1
13cbb0:  mov r4,r8
13cbb2:  movbz r5,RL6
13cbb4:  movb [r5+#0xe5e2],RL4
13cbb8:  addb RL6,#0x1
13cbba:  mov r4,r9
13cbbc:  shr r8,#0x8
13cbbe:  shr r9,#0x8
13cbc0:  shl r4,#0x8
13cbc2:  or r8,r4
13cbc4:  cmpb RL6,#0x5
13cbc6:  jmpr cc_C,0x13cbb0
13cbc8:  movb RL4,#0xf
13cbca:  andb 0xe5e6,RL4
13cbce:  mov r4,0xf982
13cbd2:  and r4,#0x3ff
13cbd6:  movb 0xe5e7,RL4
13cbda:  mov r4,0xf988
13cbde:  and r4,#0x3ff
13cbe2:  movb 0xe5e8,RL4
13cbe6:  mov r8,0xfe52
13cbea:  mov r4,0xfe52
13cbee:  mulu r8,r4
13cbf0:  mov r9,0xfe0c
13cbf4:  mov r8,0xfe0e
13cbf8:  movb RL6,#0x2
13cbfa:  mov r4,r8
13cbfc:  movbz r5,RL6
13cbfe:  movb [r5+#0xe5e7],RL4
13cc02:  addb RL6,#0x1
13cc04:  mov r4,r9
13cc06:  shr r8,#0x8
13cc08:  shr r9,#0x8
13cc0a:  shl r4,#0x8
13cc0c:  or r8,r4
13cc0e:  cmpb RL6,#0x6
13cc10:  jmpr cc_C,0x13cbfa
13cc12:  mov r6,[r0+]
13cc14:  mov r8,[r0+]
13cc16:  mov r9,[r0+]
13cc18:  ret

;;;; immo_byte_add @ 13cc1a  callers: 13c7e4
13cc1a:  mov r4,r12
13cc1c:  movbz r4,RL4
13cc1e:  mov r5,r13
13cc20:  movbz r5,RL5
13cc22:  add r4,r5
13cc24:  and r4,#0xff
13cc28:  ret

;;;; immo_mod256 @ 13cc2a  callers: 13c7e4
13cc2a:  cmp r12,#0x0
13cc2c:  jmpr cc_NE,0x13cc32
13cc2e:  mov r12,#0x100
13cc32:  cmp r13,#0x0
13cc34:  jmpr cc_NE,0x13cc3a
13cc36:  mov r13,#0x100
13cc3a:  mov r4,r12
13cc3c:  mulu r4,r13
13cc3e:  mov r5,0xfe0c
13cc42:  mov r4,0xfe0e
13cc46:  mov r10,#0x101
13cc4a:  mov r11,#0x0
13cc4c:  calls 0x13e2f2
13cc50:  mov r14,r4
13cc52:  cmp r14,#0x100
13cc56:  jmpr cc_NE,0x13cc5a
13cc58:  mov r14,#0x0
13cc5a:  mov r4,r14
13cc5c:  ret

;;;; immo_gf_mul @ 13cc5e  callers: 13c7e4
13cc5e:  mov [-r0],r9
13cc60:  mov [-r0],r8
13cc62:  mov r9,#0x0
13cc64:  mov r14,#0xff
13cc68:  and r14,r13
13cc6a:  mov r15,#0x0
13cc6c:  mov r8,r12
13cc6e:  shr r8,r15
13cc70:  and r8,#0x1
13cc72:  jmpr cc_EQ,0x13cc76
13cc74:  xor r9,r14
13cc76:  shl r14,#0x1
13cc78:  mov r4,#0x100
13cc7c:  and r4,r14
13cc7e:  jmpr cc_EQ,0x13cc8c
13cc80:  mov r4,#0x69
13cc84:  xor r4,r14
13cc86:  and r4,#0xff
13cc8a:  mov r14,r4
13cc8c:  add r15,#0x1
13cc8e:  cmp r15,#0x8
13cc92:  jmpr cc_C,0x13cc6c
13cc94:  mov r4,r9
13cc96:  mov r8,[r0+]
13cc98:  mov r9,[r0+]
13cc9a:  ret

;;;; immo_auth_task @ 13cc9c  callers: 12c90c
13cc9c:  mov [-r0],r9
13cc9e:  mov [-r0],r6
13cca0:  movbz r4,0x341
13cca4:  and r4,#0x20
13cca8:  jmpa cc_EQ,0x13cdfc
13ccac:  bset 0xfd52.0x6
13ccae:  calls 0x13d8ce
13ccb2:  calls 0x13cf52
13ccb6:  cmpb RL4,#0x0
13ccb8:  jmpa cc_EQ,0x13cdda
13ccbc:  movb RL4,0xe798
13ccc0:  andb RL4,#0x1
13ccc2:  jmpr cc_EQ,0x13cd9c
13ccc4:  movb RL4,0xe60b
13ccc8:  andb RL4,#0x1
13ccca:  jmpr cc_NE,0x13cd9c
13cccc:  movb RL4,0xe299
13ccd0:  andb RL4,#0x2
13ccd2:  jmpr cc_NE,0x13cd9c
13ccd4:  movb RL4,0xe797
13ccd8:  cmpb RL4,0x300d
13ccdc:  jmpr cc_NC,0x13cd9c
13ccde:  mov r4,0xf892
13cce2:  mov r5,0xf894
13cce6:  add r4,#0x4
13cce8:  addc r5,#0x0
13ccea:  exts r5, #0x1
13ccec:  mov r9,[r4]
13ccee:  jmpa cc_EQ,0x13cdda
13ccf2:  movb RL4,#0x65
13ccf6:  movb 0xfcd0,RL4
13ccfa:  movb RL5,#0xac
13ccfe:  movb 0xfcd1,RL5
13cd02:  movb RL3,#0xf0
13cd06:  movb 0xfcd2,RL3
13cd0a:  movb RL2,#0x5a
13cd0e:  movb 0xfcd3,RL2
13cd12:  cmp r9,#0xffff
13cd16:  jmpr cc_NE,0x13cd54
13cd18:  mov r12,#0xfffe
13cd1c:  mov r13,#0x2
13cd1e:  calls 0x119bac
13cd22:  movb RL4,#0x65
13cd26:  movb 0xfcd0,RL4
13cd2a:  movb RL5,#0xac
13cd2e:  movb 0xfcd1,RL5
13cd32:  movb RL3,#0xf0
13cd36:  movb 0xfcd2,RL3
13cd3a:  movb RL2,#0x5a
13cd3e:  movb 0xfcd3,RL2
13cd42:  mov r12,#0xfffe
13cd46:  mov r13,#0x4
13cd48:  calls 0x119bac
13cd4c:  movb RL4,#0x1
13cd4e:  movb 0xe797,RL4
13cd52:  jmpr cc_UC,0x13cdda
13cd54:  mov r6,r9
13cd56:  shl r6,#0x1
13cd58:  mov r12,r6
13cd5a:  mov r13,#0x2
13cd5c:  calls 0x119bac
13cd60:  movb RL4,#0x65
13cd64:  movb 0xfcd0,RL4
13cd68:  movb RL5,#0xac
13cd6c:  movb 0xfcd1,RL5
13cd70:  movb RL3,#0xf0
13cd74:  movb 0xfcd2,RL3
13cd78:  movb RL2,#0x5a
13cd7c:  movb 0xfcd3,RL2
13cd80:  mov r12,r6
13cd82:  mov r13,#0x4
13cd84:  calls 0x119bac
13cd88:  mov r5,r9
13cd8a:  cpl r5
13cd8c:  prior r4,r5
13cd8e:  mov r5,#0x10
13cd92:  sub r5,r4
13cd94:  add r5,#0x1
13cd96:  movb 0xe797,RL5
13cd9a:  jmpr cc_UC,0x13cdda
13cd9c:  movb RL4,0xe798
13cda0:  andb RL4,#0x1
13cda2:  jmpr cc_NE,0x13cdda
13cda4:  jnb 0xfdfc.0x2,0x13cdda
13cda8:  mov r4,0xf892
13cdac:  mov r5,0xf894
13cdb0:  add r4,#0x4
13cdb2:  addc r5,#0x0
13cdb4:  exts r5, #0x1
13cdb6:  mov r9,[r4]
13cdb8:  jmpr cc_EQ,0x13cdda
13cdba:  cmp r9,#0xffff
13cdbe:  jmpr cc_EQ,0x13cdda
13cdc0:  mov r5,r9
13cdc2:  cpl r5
13cdc4:  prior r4,r5
13cdc6:  mov r5,#0x10
13cdca:  sub r5,r4
13cdcc:  add r5,#0x1
13cdce:  movbz r4,0x300d
13cdd2:  cmp r5,r4
13cdd4:  jmpr cc_C,0x13cdda
13cdd6:  calls 0x13cefc
13cdda:  jnb 0xfdfc.0x2,0x13cdfc
13cdde:  mov r4,0xe61e
13cde2:  cmp r4,#0xfffe
13cde6:  jmpr cc_UGT,0x13cdee
13cde8:  add r4,#0x1
13cdea:  mov 0xe61e,r4
13cdee:  bclr 0xfdfc.0x2
13cdf0:  movb RL4,#0x1
13cdf2:  movb 0xe7a4,RL4
13cdf6:  movb RL5,#0x2
13cdf8:  movb 0xe7a5,RL5
13cdfc:  mov r6,[r0+]
13cdfe:  mov r9,[r0+]
13ce00:  rets

;;;; immo_auth_count_reset @ 13ce02  callers: 12ca90
13ce02:  jnb 0xfd58.0xd,0x13ce0e
13ce06:  movb 0xe797,0xff1c
13ce0a:  mov 0xe61e,0xff1c
13ce0e:  rets

;;;; immo_auth_flag_clear @ 13ce10  callers: 137ce8
13ce10:  bclr 0xfdfc.0x2
13ce12:  movb RL4,#0x1
13ce14:  movb 0xe7a4,RL4
13ce18:  movb RL5,#0x2
13ce1a:  movb 0xe7a5,RL5
13ce1e:  rets

;;;; immo_auth_count_inc @ 13ce20  callers: 13d0e4
13ce20:  jb 0xfd52.0x6,0x13ce5c
13ce24:  calls 0x13cf52
13ce28:  cmpb RL4,#0x0
13ce2a:  jmpr cc_EQ,0x13ce5e
13ce2c:  movb RL4,0xe798
13ce30:  andb RL4,#0x1
13ce32:  jmpr cc_EQ,0x13ce5e
13ce34:  movb RL4,0xe60b
13ce38:  andb RL4,#0x1
13ce3a:  jmpr cc_NE,0x13ce5e
13ce3c:  movb RL4,0xe299
13ce40:  andb RL4,#0x2
13ce42:  jmpr cc_NE,0x13ce5e
13ce44:  movb RL4,0xe797
13ce48:  cmpb RL4,0x300d
13ce4c:  jmpr cc_NC,0x13ce5e
13ce4e:  movbz r12,RL4
13ce50:  mov r13,#0x1
13ce52:  calls 0x13e602
13ce56:  movb 0xe797,RL4
13ce5a:  rets
13ce5c:  bclr 0xfd52.0x6
13ce5e:  rets

;;;; immo_auth_level_eval @ 13ce60  callers: 13d0e4
13ce60:  mov [-r0],r9
13ce62:  movb 0xe797,0xff1c
13ce66:  calls 0x13cf52
13ce6a:  cmpb RL4,#0x0
13ce6c:  jmpr cc_EQ,0x13cea2
13ce6e:  mov r4,0xf892
13ce72:  mov r5,0xf894
13ce76:  add r4,#0x4
13ce78:  addc r5,#0x0
13ce7a:  exts r5, #0x1
13ce7c:  mov r9,[r4]
13ce7e:  cmp r9,#0xffff
13ce82:  jmpr cc_EQ,0x13cea2
13ce84:  cmp r9,#0x0
13ce86:  jmpr cc_EQ,0x13cea2
13ce88:  mov r5,r9
13ce8a:  cpl r5
13ce8c:  prior r4,r5
13ce8e:  mov r5,#0x10
13ce92:  sub r5,r4
13ce94:  add r5,#0x1
13ce96:  mov r9,r5
13ce98:  movbz r4,0x300d
13ce9c:  cmp r9,r4
13ce9e:  jmpr cc_C,0x13cea2
13cea0:  bset 0xfd52.0x5
13cea2:  mov r9,[r0+]
13cea4:  rets

;;;; immo_auth_count_dec @ 13cea6  callers: 13d0e4
13cea6:  movb RL4,0xe797
13ceaa:  cmpb RL4,0x300e
13ceae:  jmpr cc_ULE,0x13ceba
13ceb0:  subb RL4,0x300e
13ceb4:  movb 0xe797,RL4
13ceb8:  rets
13ceba:  movb 0xe797,0xff1c
13cebe:  rets

;;;; immo_auth_count_clear @ 13cec0  callers: 13d0e4
13cec0:  movb 0xe797,0xff1c
13cec4:  rets

;;;; immo_auth_state_check @ 13cec6  callers: 138210 137ce8
13cec6:  movbz r4,0xe7a4
13ceca:  sub r4,#0x1
13cecc:  mov r5,#0x0
13cece:  bmov r5.0x0,0xfdfc.0x2
13ced2:  cmp r4,r5
13ced4:  jmpr cc_NE,0x13cef4
13ced6:  movbz r4,0xe7a4
13ceda:  add r4,#0x1
13cedc:  movbz r5,0xe7a5
13cee0:  cmp r4,r5
13cee2:  jmpr cc_NE,0x13cef4
13cee4:  movbz r4,0xe7a5
13cee8:  sub r4,#0x2
13ceea:  mov r5,#0x0
13ceec:  bmov r5.0x0,0xfdfc.0x2
13cef0:  cmp r4,r5
13cef2:  jmpr cc_EQ,0x13cef8
13cef4:  movb RL4,#0x1
13cef6:  jmpr cc_UC,0x13cefa
13cef8:  movb RL4,#0x0
13cefa:  rets

;;;; immo_auth_grant @ 13cefc  callers: 13cc9c 13d0e4
13cefc:  movb RL4,#0x65
13cf00:  movb 0xfcd0,RL4
13cf04:  movb RL5,#0xac
13cf08:  movb 0xfcd1,RL5
13cf0c:  movb RL3,#0xf0
13cf10:  movb 0xfcd2,RL3
13cf14:  movb RL2,#0x5a
13cf18:  movb 0xfcd3,RL2
13cf1c:  mov r12,#0x0
13cf1e:  mov r13,#0x2
13cf20:  calls 0x119bac
13cf24:  movb RL4,#0x65
13cf28:  movb 0xfcd0,RL4
13cf2c:  movb RL5,#0xac
13cf30:  movb 0xfcd1,RL5
13cf34:  movb RL3,#0xf0
13cf38:  movb 0xfcd2,RL3
13cf3c:  movb RL2,#0x5a
13cf40:  movb 0xfcd3,RL2
13cf44:  mov r12,#0x0
13cf46:  mov r13,#0x4
13cf48:  calls 0x119bac
13cf4c:  calls 0x13cf8e
13cf50:  rets

;;;; immo_eep_record_valid @ 13cf52  callers: 13ce20 13ce60 13cc9c
13cf52:  mov r4,0xf892
13cf56:  or r4,0xf894
13cf5a:  jmpr cc_EQ,0x13cf8a
13cf5c:  mov r4,0xf892
13cf60:  mov r5,0xf894
13cf64:  add r4,#0x4
13cf66:  addc r5,#0x0
13cf68:  exts r5, #0x1
13cf6a:  mov r2,[r4]
13cf6c:  mov r4,0xf892
13cf70:  mov r5,0xf894
13cf74:  add r4,#0x8
13cf78:  addc r5,#0x0
13cf7a:  exts r5, #0x1
13cf7c:  mov r3,[r4]
13cf7e:  cmp r2,r3
13cf80:  jmpr cc_NE,0x13cf86
13cf82:  movb RL4,#0x1
13cf84:  rets
13cf86:  movb RL4,#0x0
13cf88:  rets
13cf8a:  movb RL4,#0x0
13cf8c:  rets

;;;; immo_auth_set_granted @ 13cf8e  callers: 13cefc
13cf8e:  bset 0xfdfc.0x2
13cf90:  movb RL4,#0x2
13cf92:  movb 0xe7a4,RL4
13cf96:  movb RL5,#0x3
13cf98:  movb 0xe7a5,RL5
13cf9c:  calls 0x13dbac
13cfa0:  rets

;;;; immo_secret_shadow_init @ 13cfa2  callers: 12ca90
13cfa2:  mov [-r0],r6
13cfa4:  jnb 0xfd58.0xd,0x13cfd0
13cfa8:  movb RL6,#0x0
13cfaa:  movb RL4,#0x0
13cfac:  mov r12,#0xe620
13cfb0:  movbz r5,RL6
13cfb2:  add r12,r5
13cfb4:  movb [r12],RL4
13cfb6:  movb RL4,[r12]
13cfb8:  cplb RL4
13cfba:  movbz r5,RL6
13cfbc:  movb [r5+#0xe626],RL4
13cfc0:  addb RL6,#0x1
13cfc2:  cmpb RL6,#0x6
13cfc4:  jmpr cc_C,0x13cfaa
13cfc6:  movb RL4,#0x1
13cfc8:  orb 0xe798,RL4
13cfcc:  movb RL4,0xe798
13cfd0:  mov r6,[r0+]
13cfd2:  rets

;;;; immo_alt_init_lock @ 13cfd4  callers: 12c7c0
13cfd4:  mov [-r0],r6
13cfd6:  movbz r4,0x341
13cfda:  and r4,#0x20
13cfde:  jmpr cc_EQ,0x13d0a4
13cfe0:  movb 0xe61d,0xff1c
13cfe4:  movb RL4,#0xfb
13cfe8:  andb 0xe612,RL4
13cfec:  movb RL4,0xe612
13cff0:  movb RL5,#0xef
13cff4:  andb 0xe60b,RL5
13cff8:  movb RL3,0xe60b
13cffc:  andb RL4,#0xfd
13d000:  movb 0xe612,RL4
13d004:  andb RL4,#0xf7
13d008:  movb 0xe612,RL4
13d00c:  andb RL3,#0xdf
13d010:  movb 0xe60b,RL3
13d014:  andb RL3,#0x7f
13d018:  movb 0xe60b,RL3
13d01c:  andb RL3,#0xbf
13d020:  movb 0xe60b,RL3
13d024:  andb RL4,#0xfe
13d028:  movb 0xe612,RL4
13d02c:  mov 0xe616,0xff1c
13d030:  mov 0xe618,0xff1c
13d034:  movb RL6,#0x0
13d036:  movb RL4,#0x0
13d038:  movbz r5,RL6
13d03a:  movb [r5+#0xe60c],RL4
13d03e:  addb RL6,#0x1
13d040:  cmpb RL6,#0x6
13d042:  jmpr cc_C,0x13d036
13d044:  movb RL4,#0xf0
13d048:  movb 0xe613,RL4
13d04c:  movbz r4,0xe798
13d050:  and r4,#0x1
13d052:  jmpr cc_EQ,0x13d05c
13d054:  movb RL4,#0xf
13d056:  movb 0xe5d0,RL4
13d05a:  jmpr cc_UC,0x13d064
13d05c:  movb RL4,#0xf0
13d060:  movb 0xe5d0,RL4
13d064:  movb RL4,#0xbf
13d068:  andb 0xe612,RL4
13d06c:  movb RL4,0xe612
13d070:  andb RL4,#0xdf
13d074:  movb 0xe612,RL4
13d078:  andb RL4,#0x7f
13d07c:  movb 0xe612,RL4
13d080:  movb 0xe614,0xff1c
13d084:  calls 0x13d0e4
13d088:  movbz r4,0xe612
13d08c:  and r4,#0x10
13d090:  jmpr cc_EQ,0x13d0a4
13d092:  mov r12,#0x3
13d094:  calls 0x12ff16
13d098:  movb RL4,#0xef
13d09c:  andb 0xe612,RL4
13d0a0:  movb RL4,0xe612
13d0a4:  mov r6,[r0+]
13d0a6:  rets

;;;; immo_alt_init_wait @ 13d0a8  callers: 12c8a2
13d0a8:  movbz r4,0x341
13d0ac:  and r4,#0x20
13d0b0:  jmpr cc_EQ,0x13d0e2
13d0b2:  movb 0xe61b,0xff1c
13d0b6:  movb RL4,0x3010
13d0ba:  movb 0xe61d,RL4
13d0be:  movb RL5,#0x50
13d0c2:  movb 0xe614,RL5
13d0c6:  movb RL3,0xe612
13d0ca:  andb RL3,#0x10
13d0ce:  jmpr cc_NE,0x13d0e2
13d0d0:  mov r12,#0x2
13d0d2:  calls 0x12ff16
13d0d6:  movb RL4,#0x10
13d0da:  orb 0xe612,RL4
13d0de:  movb RL4,0xe612
13d0e2:  rets

;;;; immo_alt_state_machine @ 13d0e4  callers: 1388c2 13cfd4
13d0e4:  mov [-r0],r8
13d0e6:  mov [-r0],r7
13d0e8:  mov [-r0],r6
13d0ea:  movbz r4,0x341
13d0ee:  and r4,#0x20
13d0f2:  jmpa cc_EQ,0x13d610
13d0f6:  movb RL4,0xe61c
13d0fa:  jmpr cc_EQ,0x13d102
13d0fc:  subb RL4,#0x1
13d0fe:  movb 0xe61c,RL4
13d102:  movb RL4,0xe61a
13d106:  jmpr cc_EQ,0x13d10e
13d108:  subb RL4,#0x1
13d10a:  movb 0xe61a,RL4
13d10e:  movb RL4,0xe29a
13d112:  cmpb RL4,#0xa
13d116:  jmpr cc_NC,0x13d120
13d118:  addb RL4,#0x1
13d11a:  movb 0xe29a,RL4
13d11e:  jmpr cc_UC,0x13d13c
13d120:  movb RL4,0xe61b
13d124:  jmpr cc_EQ,0x13d12c
13d126:  subb RL4,#0x1
13d128:  movb 0xe61b,RL4
13d12c:  movb RL4,0xe61d
13d130:  jmpr cc_EQ,0x13d138
13d132:  subb RL4,#0x1
13d134:  movb 0xe61d,RL4
13d138:  movb 0xe29a,0xff1c
13d13c:  movb RL4,0xe614
13d140:  jmpr cc_EQ,0x13d16e
13d142:  cmpb RL4,#0x10
13d146:  jmpa cc_EQ,0x13d340
13d14a:  cmpb RL4,#0x20
13d14e:  jmpa cc_EQ,0x13d3aa
13d152:  cmpb RL4,#0x30
13d156:  jmpa cc_EQ,0x13d4e6
13d15a:  cmpb RL4,#0x40
13d15e:  jmpa cc_EQ,0x13d5b0
13d162:  cmpb RL4,#0x50
13d166:  jmpa cc_EQ,0x13d5dc
13d16a:  jmpa cc_UC,0x13d608
13d16e:  movb RL4,#0xfb
13d172:  andb 0xe60b,RL4
13d176:  movb RL4,0xe60b
13d17a:  andb RL4,#0xf7
13d17e:  movb 0xe60b,RL4
13d182:  calls 0x13d8ce
13d186:  jnb 0xfd5a.0xd,0x13d19e
13d18a:  movb RL4,0x344
13d18e:  andb RL4,#0x2
13d190:  jmpr cc_EQ,0x13d19e
13d192:  movb RL4,#0xfe
13d196:  andb 0xe798,RL4
13d19a:  movb RL4,0xe798
13d19e:  calls 0x13ce20
13d1a2:  movb RL4,0xe797
13d1a6:  cmpb RL4,0x300d
13d1aa:  jmpr cc_C,0x13d1d8
13d1ac:  movb RL5,0x300f
13d1b0:  movb 0xe61b,RL5
13d1b4:  movb RL3,#0xf7
13d1b8:  andb 0xe60b,RL3
13d1bc:  movb RL2,0xe60b
13d1c0:  andb RL2,#0xfb
13d1c4:  movb 0xe60b,RL2
13d1c8:  calls 0x13d980
13d1cc:  movb RL4,#0x40
13d1d0:  movb 0xe614,RL4
13d1d4:  jmpa cc_UC,0x13d608
13d1d8:  jb 0xfd06.0xa,0x13d26e
13d1dc:  movb RL4,0xe299
13d1e0:  andb RL4,#0x2
13d1e2:  jmpr cc_NE,0x13d1ec
13d1e4:  movb RL4,0xe60b
13d1e8:  andb RL4,#0x1
13d1ea:  jmpr cc_EQ,0x13d26e
13d1ec:  movb RL4,0x3013
13d1f0:  movb 0xe61c,RL4
13d1f4:  movb RL5,#0x8
13d1f6:  orb 0xe60b,RL5
13d1fa:  movb RL3,0xe60b
13d1fe:  andb RL3,#0xfb
13d202:  movb 0xe60b,RL3
13d206:  andb RL3,#0x7f
13d20a:  movb 0xe60b,RL3
13d20e:  andb RL3,#0xbf
13d212:  movb 0xe60b,RL3
13d216:  movb RL2,#0xfe
13d21a:  andb 0xe612,RL2
13d21e:  movb RL1,0xe612
13d222:  movb RL1,0x344
13d226:  andb RL1,#0x4
13d228:  jmpr cc_EQ,0x13d246
13d22a:  andb RL3,#0x1
13d22c:  jmpr cc_NE,0x13d246
13d22e:  jnb 0xfd5a.0xd,0x13d23a
13d232:  movb RL3,0x344
13d236:  andb RL3,#0x2
13d238:  jmpr cc_NE,0x13d246
13d23a:  movb RL4,#0x1
13d23c:  orb 0xe798,RL4
13d240:  movb RL4,0xe798
13d244:  jmpr cc_UC,0x13d25e
13d246:  cmpb RL1,#0x0
13d248:  jmpr cc_NE,0x13d25e
13d24a:  movb RL4,0xe60b
13d24e:  andb RL4,#0x1
13d250:  jmpr cc_EQ,0x13d25e
13d252:  movb RL4,#0xfe
13d256:  andb 0xe798,RL4
13d25a:  movb RL4,0xe798
13d25e:  calls 0x13d980
13d262:  movb RL4,#0x10
13d266:  movb 0xe614,RL4
13d26a:  jmpa cc_UC,0x13d608
13d26e:  movb RL4,0xe60b
13d272:  andb RL4,#0x1
13d274:  jmpr cc_NE,0x13d2a8
13d276:  movb RL4,0xe798
13d27a:  andb RL4,#0x1
13d27c:  jmpr cc_EQ,0x13d2a8
13d27e:  movb RL4,0x3011
13d282:  movb 0xe61c,RL4
13d286:  movb RL5,#0xf7
13d28a:  andb 0xe60b,RL5
13d28e:  movb RL3,0xe60b
13d292:  orb RL3,#0x4
13d294:  movb 0xe60b,RL3
13d298:  calls 0x13c7e4
13d29c:  movb RL4,#0x20
13d2a0:  movb 0xe614,RL4
13d2a4:  jmpa cc_UC,0x13d608
13d2a8:  movb RL4,0xe798
13d2ac:  andb RL4,#0x1
13d2ae:  jmpr cc_NE,0x13d2f8
13d2b0:  calls 0x13cec0
13d2b4:  movb RL4,0x3014
13d2b8:  movb 0xe61c,RL4
13d2bc:  movb RL5,#0xf7
13d2c0:  andb 0xe60b,RL5
13d2c4:  movb RL3,0xe60b
13d2c8:  andb RL3,#0xfb
13d2cc:  movb 0xe60b,RL3
13d2d0:  movb 0xe611,0xff1c
13d2d4:  movb 0xe610,0xff1c
13d2d8:  movb 0xe60f,0xff1c
13d2dc:  movb 0xe60e,0xff1c
13d2e0:  movb 0xe60d,0xff1c
13d2e4:  movb 0xe60c,0xff1c
13d2e8:  calls 0x13d980
13d2ec:  movb RL4,#0x30
13d2f0:  movb 0xe614,RL4
13d2f4:  jmpa cc_UC,0x13d608
13d2f8:  movb RL4,#0xf7
13d2fc:  andb 0xe60b,RL4
13d300:  movb RL4,0xe60b
13d304:  andb RL4,#0xfb
13d308:  movb 0xe60b,RL4
13d30c:  movb RL5,0x344
13d310:  andb RL5,#0x4
13d312:  jmpr cc_NE,0x13d326
13d314:  andb RL4,#0x1
13d316:  jmpr cc_EQ,0x13d326
13d318:  movb RL4,#0xfe
13d31c:  andb 0xe798,RL4
13d320:  movb RL4,0xe798
13d324:  jmpr cc_UC,0x13d330
13d326:  movb RL4,#0x1
13d328:  orb 0xe798,RL4
13d32c:  movb RL4,0xe798
13d330:  calls 0x13d980
13d334:  movb RL4,#0x40
13d338:  movb 0xe614,RL4
13d33c:  jmpa cc_UC,0x13d608
13d340:  movbz r4,0xe612
13d344:  and r4,#0x1
13d346:  jmpr cc_EQ,0x13d372
13d348:  movb RL4,0x3011
13d34c:  movb 0xe61c,RL4
13d350:  movb RL5,#0xf7
13d354:  andb 0xe60b,RL5
13d358:  movb RL3,0xe60b
13d35c:  orb RL3,#0x4
13d35e:  movb 0xe60b,RL3
13d362:  calls 0x13c7e4
13d366:  movb RL4,#0x20
13d36a:  movb 0xe614,RL4
13d36e:  jmpa cc_UC,0x13d608
13d372:  movb RL4,0xe61c
13d376:  jmpa cc_NE,0x13d608
13d37a:  movb RL5,#0xfe
13d37e:  andb 0xe612,RL5
13d382:  movb RL3,0xe612
13d386:  movb RL2,#0xf7
13d38a:  andb 0xe60b,RL2
13d38e:  movb RL1,0xe60b
13d392:  andb RL1,#0xfb
13d396:  movb 0xe60b,RL1
13d39a:  calls 0x13d980
13d39e:  movb RL4,#0x40
13d3a2:  movb 0xe614,RL4
13d3a6:  jmpa cc_UC,0x13d608
13d3aa:  movb RL4,0xe60b
13d3ae:  andb RL4,#0x10
13d3b2:  jmpr cc_EQ,0x13d3e0
13d3b4:  movb RL4,0xe612
13d3b8:  andb RL4,#0x40
13d3bc:  jmpr cc_EQ,0x13d3c8
13d3be:  movb RL4,0xe612
13d3c2:  andb RL4,#0x20
13d3c6:  jmpr cc_NE,0x13d3e0
13d3c8:  movb RL4,0x3012
13d3cc:  movb 0xe61a,RL4
13d3d0:  movb RL5,#0x40
13d3d4:  orb 0xe612,RL5
13d3d8:  movb RL3,0xe612
13d3dc:  calls 0x13d980
13d3e0:  movbz r4,0xe60b
13d3e4:  and r4,#0x10
13d3e8:  jmpr cc_EQ,0x13d3f4
13d3ea:  movb RL4,#0x20
13d3ee:  orb 0xe612,RL4
13d3f2:  jmpr cc_UC,0x13d3fc
13d3f4:  movb RL4,#0xdf
13d3f8:  andb 0xe612,RL4
13d3fc:  movb RL4,0xe61a
13d400:  jmpr cc_NE,0x13d406
13d402:  calls 0x13d980
13d406:  mov r12,0xe616
13d40a:  mov r13,0xe618
13d40e:  calls 0x13c7d0
13d412:  cmpb RL4,#0x0
13d414:  jmpr cc_EQ,0x13d4b6
13d416:  movb RL4,0x3014
13d41a:  movb 0xe61c,RL4
13d41e:  movb RL5,#0xfe
13d422:  andb 0xe798,RL5
13d426:  movb RL3,0xe798
13d42a:  movb RL2,#0xf7
13d42e:  andb 0xe60b,RL2
13d432:  movb RL1,0xe60b
13d436:  andb RL1,#0xfb
13d43a:  movb 0xe60b,RL1
13d43e:  movb RL4,0xe612
13d442:  andb RL4,#0x1
13d444:  jmpr cc_EQ,0x13d482
13d446:  andb RL1,#0x1
13d448:  jmpr cc_NE,0x13d456
13d44a:  cmpb RL1,#0x0
13d44c:  jmpr cc_NE,0x13d482
13d44e:  movb RL4,0xe299
13d452:  andb RL4,#0x2
13d454:  jmpr cc_EQ,0x13d482
13d456:  movb RL7,#0x0
13d458:  mov r1,#0xe60c
13d45c:  movbz r4,RL7
13d45e:  add r1,r4
13d460:  mov r2,#0xe620
13d464:  movbz r4,RL7
13d466:  add r2,r4
13d468:  movb [r2],[r1]
13d46a:  movb RL4,[r2]
13d46c:  cplb RL4
13d46e:  movbz r5,RL7
13d470:  movb [r5+#0xe626],RL4
13d474:  movb RL4,#0x0
13d476:  movb [r1],RL4
13d478:  addb RL7,#0x1
13d47a:  cmpb RL7,#0x6
13d47c:  jmpr cc_C,0x13d458
13d47e:  calls 0x13d8ce
13d482:  movb RL4,#0x7f
13d486:  andb 0xe60b,RL4
13d48a:  movb RL4,0xe60b
13d48e:  andb RL4,#0xbf
13d492:  movb 0xe60b,RL4
13d496:  movb RL5,#0xfe
13d49a:  andb 0xe612,RL5
13d49e:  movb RL3,0xe612
13d4a2:  calls 0x13d980
13d4a6:  movb RL4,#0x30
13d4aa:  movb 0xe614,RL4
13d4ae:  calls 0x13ce60
13d4b2:  jmpa cc_UC,0x13d608
13d4b6:  movb RL4,0xe61c
13d4ba:  jmpa cc_NE,0x13d608
13d4be:  movb RL5,#0xf7
13d4c2:  andb 0xe60b,RL5
13d4c6:  movb RL3,0xe60b
13d4ca:  andb RL3,#0xfb
13d4ce:  movb 0xe60b,RL3
13d4d2:  movb 0xe61a,0xff1c
13d4d6:  calls 0x13d980
13d4da:  movb RL4,#0x40
13d4de:  movb 0xe614,RL4
13d4e2:  jmpa cc_UC,0x13d608
13d4e6:  movb RL6,#0x0
13d4e8:  mov r8,#0x0
13d4ea:  jmpr cc_UC,0x13d504
13d4ec:  movbz r4,RL6
13d4ee:  movb RL5,[r4+#0xe60c]
13d4f2:  movbz r4,RL6
13d4f4:  movb RL3,[r4+#0xe620]
13d4f8:  cmpb RL5,RL3
13d4fa:  jmpr cc_NE,0x13d502
13d4fc:  mov r4,r8
13d4fe:  addb RL4,#0x1
13d500:  mov r8,r4
13d502:  addb RL6,#0x1
13d504:  cmpb RL6,#0x6
13d506:  jmpr cc_C,0x13d4ec
13d508:  mov r4,r8
13d50a:  cmpb RL4,#0x6
13d50c:  jmpr cc_NE,0x13d58c
13d50e:  movb RL4,0xe60b
13d512:  andb RL4,#0x20
13d516:  jmpr cc_EQ,0x13d58c
13d518:  movb RL4,0xe612
13d51c:  andb RL4,#0x1
13d51e:  jmpr cc_EQ,0x13d58c
13d520:  movb RL6,#0x0
13d522:  movb RL4,#0x0
13d524:  movbz r5,RL6
13d526:  movb [r5+#0xe60c],RL4
13d52a:  mov r1,#0xe620
13d52e:  movbz r5,RL6
13d530:  add r1,r5
13d532:  movb [r1],RL4
13d534:  movb RL4,[r1]
13d536:  cplb RL4
13d538:  movbz r5,RL6
13d53a:  movb [r5+#0xe626],RL4
13d53e:  addb RL6,#0x1
13d540:  cmpb RL6,#0x6
13d542:  jmpr cc_C,0x13d522
13d544:  calls 0x13d8ce
13d548:  movb RL4,#0x1
13d54a:  orb 0xe798,RL4
13d54e:  movb RL4,0xe798
13d552:  movb RL5,#0xf7
13d556:  andb 0xe60b,RL5
13d55a:  movb RL3,0xe60b
13d55e:  andb RL3,#0xfb
13d562:  movb 0xe60b,RL3
13d566:  andb RL3,#0x7f
13d56a:  movb 0xe60b,RL3
13d56e:  andb RL3,#0xbf
13d572:  movb 0xe60b,RL3
13d576:  movb RL2,#0xfe
13d57a:  andb 0xe612,RL2
13d57e:  movb RL1,0xe612
13d582:  movb RL4,#0x40
13d586:  movb 0xe614,RL4
13d58a:  jmpr cc_UC,0x13d608
13d58c:  movb RL4,0xe61c
13d590:  jmpr cc_NE,0x13d608
13d592:  movb RL5,#0xf7
13d596:  andb 0xe60b,RL5
13d59a:  movb RL3,0xe60b
13d59e:  andb RL3,#0xfb
13d5a2:  movb 0xe60b,RL3
13d5a6:  movb RL2,#0x40
13d5aa:  movb 0xe614,RL2
13d5ae:  jmpr cc_UC,0x13d608
13d5b0:  movb RL4,0xe61b
13d5b4:  jmpr cc_NE,0x13d608
13d5b6:  movb RL5,0xe797
13d5ba:  cmpb RL5,0x300d
13d5be:  jmpr cc_C,0x13d608
13d5c0:  movb RL3,0xe612
13d5c4:  andb RL3,#0x80
13d5c8:  jmpr cc_NE,0x13d608
13d5ca:  calls 0x13cea6
13d5ce:  movb RL4,#0x80
13d5d2:  orb 0xe612,RL4
13d5d6:  movb RL4,0xe612
13d5da:  jmpr cc_UC,0x13d608
13d5dc:  movb RL4,0xe61d
13d5e0:  jmpr cc_NE,0x13d608
13d5e2:  movb RL5,#0x1
13d5e4:  orb 0xe798,RL5
13d5e8:  movb RL3,0xe798
13d5ec:  movbz r4,0xe612
13d5f0:  and r4,#0x10
13d5f4:  jmpr cc_EQ,0x13d608
13d5f6:  mov r12,#0x3
13d5f8:  calls 0x12ff16
13d5fc:  movb RL4,#0xef
13d600:  andb 0xe612,RL4
13d604:  movb RL4,0xe612
13d608:  jnb 0xfd52.0x5,0x13d610
13d60c:  calls 0x13cefc
13d610:  mov r6,[r0+]
13d612:  mov r7,[r0+]
13d614:  mov r8,[r0+]
13d616:  rets

;;;; immo_alt_rx_unpack @ 13d618  callers: 12ad5c
13d618:  mov [-r0],r7
13d61a:  mov [-r0],r6
13d61c:  movbz r4,0x341
13d620:  and r4,#0x20
13d624:  jmpa cc_EQ,0x13d7e2
13d628:  movbz r4,0xf69c
13d62c:  and r4,#0x1
13d62e:  bmovn 0xff10.0x6,0xff10.0x3
13d632:  jnb 0xff10.0x6,0x13d63e
13d636:  movb RL4,#0x4
13d638:  orb 0xe612,RL4
13d63c:  jmpr cc_UC,0x13d646
13d63e:  movb RL4,#0xfb
13d642:  andb 0xe612,RL4
13d646:  movbz r4,0xf69c
13d64a:  and r4,#0x2
13d64c:  bmovn 0xff10.0x6,0xff10.0x3
13d650:  jnb 0xff10.0x6,0x13d65e
13d654:  movb RL4,#0x10
13d658:  orb 0xe60b,RL4
13d65c:  jmpr cc_UC,0x13d666
13d65e:  movb RL4,#0xef
13d662:  andb 0xe60b,RL4
13d666:  movbz r4,0xf69c
13d66a:  and r4,#0x4
13d66c:  bmovn 0xff10.0x6,0xff10.0x3
13d670:  jnb 0xff10.0x6,0x13d67c
13d674:  movb RL4,#0x2
13d676:  orb 0xe612,RL4
13d67a:  jmpr cc_UC,0x13d684
13d67c:  movb RL4,#0xfd
13d680:  andb 0xe612,RL4
13d684:  movbz r4,0xf69c
13d688:  and r4,#0x8
13d68c:  bmovn 0xff10.0x6,0xff10.0x3
13d690:  jnb 0xff10.0x6,0x13d69c
13d694:  movb RL4,#0x8
13d696:  orb 0xe612,RL4
13d69a:  jmpr cc_UC,0x13d6a4
13d69c:  movb RL4,#0xf7
13d6a0:  andb 0xe612,RL4
13d6a4:  movbz r4,0xf69c
13d6a8:  and r4,#0x10
13d6ac:  bmovn 0xff10.0x6,0xff10.0x3
13d6b0:  jnb 0xff10.0x6,0x13d6be
13d6b4:  movb RL4,#0x20
13d6b8:  orb 0xe60b,RL4
13d6bc:  jmpr cc_UC,0x13d6c6
13d6be:  movb RL4,#0xdf
13d6c2:  andb 0xe60b,RL4
13d6c6:  movbz r4,0xe612
13d6ca:  and r4,#0x2
13d6cc:  jmpa cc_EQ,0x13d7e2
13d6d0:  movb RL4,0xe612
13d6d4:  andb RL4,#0x1
13d6d6:  jmpr cc_NE,0x13d73e
13d6d8:  movb RL4,0xe612
13d6dc:  andb RL4,#0x8
13d6e0:  jmpr cc_EQ,0x13d73e
13d6e2:  movb RL4,0xe60b
13d6e6:  andb RL4,#0x10
13d6ea:  jmpr cc_EQ,0x13d73e
13d6ec:  movbz r4,0xe612
13d6f0:  and r4,#0x4
13d6f2:  jmpr cc_EQ,0x13d712
13d6f4:  movb RL4,#0x80
13d6f8:  orb 0xe60b,RL4
13d6fc:  movb RL4,0xe60b
13d700:  movb RL5,0xf6a0
13d704:  movb 0xe610,RL5
13d708:  movb RL3,0xf69f
13d70c:  movb 0xe611,RL3
13d710:  jmpr cc_UC,0x13d73e
13d712:  movb RL4,#0x40
13d716:  orb 0xe60b,RL4
13d71a:  movb RL4,0xe60b
13d71e:  movb RL5,0xf6a0
13d722:  movb 0xe60c,RL5
13d726:  movb RL3,0xf69f
13d72a:  movb 0xe60d,RL3
13d72e:  movb RL2,0xf69e
13d732:  movb 0xe60e,RL2
13d736:  movb RL1,0xf69d
13d73a:  movb 0xe60f,RL1
13d73e:  movb RL4,0xe60b
13d742:  andb RL4,#0x80
13d746:  jmpr cc_EQ,0x13d796
13d748:  movb RL4,0xe60b
13d74c:  andb RL4,#0x40
13d750:  jmpr cc_EQ,0x13d796
13d752:  movb RL6,#0x0
13d754:  movb RL7,#0x0
13d756:  jmpr cc_UC,0x13d762
13d758:  movbz r4,RL6
13d75a:  movb RL5,[r4+#0xe60c]
13d75e:  orb RL7,RL5
13d760:  addb RL6,#0x1
13d762:  cmpb RL6,#0x6
13d764:  jmpr cc_C,0x13d758
13d766:  cmpb RL7,#0x0
13d768:  jmpr cc_EQ,0x13d776
13d76a:  movb RL4,#0x1
13d76c:  orb 0xe612,RL4
13d770:  movb RL4,0xe612
13d774:  jmpr cc_UC,0x13d796
13d776:  movb RL4,#0xfe
13d77a:  andb 0xe612,RL4
13d77e:  movb RL4,0xe612
13d782:  movb RL5,#0x7f
13d786:  andb 0xe60b,RL5
13d78a:  movb RL3,0xe60b
13d78e:  andb RL3,#0xbf
13d792:  movb 0xe60b,RL3
13d796:  movb RL4,0xe612
13d79a:  andb RL4,#0x8
13d79e:  jmpr cc_NE,0x13d7e2
13d7a0:  movb RL4,0xe60b
13d7a4:  andb RL4,#0x20
13d7a8:  jmpr cc_NE,0x13d7e2
13d7aa:  movb RL4,0xe612
13d7ae:  andb RL4,#0x4
13d7b0:  jmpr cc_NE,0x13d7e2
13d7b2:  movbz r4,0xf69f
13d7b6:  shl r4,#0x8
13d7b8:  movbz r5,0xf6a0
13d7bc:  or r5,r4
13d7be:  mov r10,r5
13d7c0:  mov r11,#0x0
13d7c2:  movbz r4,0xf69e
13d7c6:  mov r5,#0x0
13d7c8:  mov r5,r4
13d7ca:  mov r4,0xff1c
13d7ce:  or r10,r4
13d7d0:  or r11,r5
13d7d2:  and r10,#0xffff
13d7d6:  and r11,#0xf
13d7da:  mov 0xe616,r10
13d7de:  mov 0xe618,r11
13d7e2:  mov r6,[r0+]
13d7e4:  mov r7,[r0+]
13d7e6:  rets

;;;; immo_alt_build_tx @ 13d7e8  callers: 12afec
13d7e8:  movbz r4,0x341
13d7ec:  and r4,#0x20
13d7f0:  jmpr cc_EQ,0x13d8cc
13d7f2:  movbz r4,0xe60b
13d7f6:  and r4,#0x4
13d7f8:  bmovn 0xff10.0x6,0xff10.0x3
13d7fc:  movb RL4,#0x0
13d7fe:  bmov r4.0x0,0xff10.0x6
13d802:  movbz r5,0xe60b
13d806:  and r5,#0x8
13d80a:  bmovn 0xff10.0x6,0xff10.0x3
13d80e:  mov r5,#0x0
13d810:  bmov r5.0x0,0xff10.0x6
13d814:  shl r5,#0x1
13d816:  orb RL4,RL5
13d818:  movbz r5,0xe798
13d81c:  and r5,#0x1
13d81e:  bmovn 0xff10.0x6,0xff10.0x3
13d822:  mov r5,#0x0
13d824:  bmov r5.0x0,0xff10.0x6
13d828:  shl r5,#0x2
13d82a:  orb RL4,RL5
13d82c:  movb 0xf690,RL4
13d830:  movbz r4,0xe60b
13d834:  and r4,#0x4
13d836:  jmpr cc_EQ,0x13d89c
13d838:  movbz r4,0xe5e6
13d83c:  shl r4,#0x4
13d83e:  movbz r5,0xe5e5
13d842:  shr r5,#0x4
13d844:  orb RL4,RL5
13d846:  movb 0xf691,RL4
13d84a:  movbz r4,0xe5e5
13d84e:  shl r4,#0x4
13d850:  movbz r5,0xe5e4
13d854:  shr r5,#0x4
13d856:  orb RL4,RL5
13d858:  movb 0xf692,RL4
13d85c:  movbz r4,0xe5e4
13d860:  shl r4,#0x4
13d862:  movbz r5,0xe5e3
13d866:  shr r5,#0x4
13d868:  orb RL4,RL5
13d86a:  movb 0xf693,RL4
13d86e:  movbz r4,0xe5e3
13d872:  shl r4,#0x4
13d874:  movbz r5,0xe5e2
13d878:  shr r5,#0x4
13d87a:  orb RL4,RL5
13d87c:  movb 0xf694,RL4
13d880:  movbz r4,0xe5e2
13d884:  shl r4,#0x4
13d886:  mov r5,0xe5ee
13d88a:  shr r5,#0x8
13d88c:  orb RL4,RL5
13d88e:  movb 0xf695,RL4
13d892:  movb RL5,0xe5ee
13d896:  movb 0xf696,RL5
13d89a:  rets
13d89c:  movb RL4,0xe5e7
13d8a0:  movb 0xf691,RL4
13d8a4:  movb RL5,0xe5e8
13d8a8:  movb 0xf692,RL5
13d8ac:  movb RL3,0xe5e9
13d8b0:  movb 0xf693,RL3
13d8b4:  movb RL2,0xe5ea
13d8b8:  movb 0xf694,RL2
13d8bc:  movb RL1,0xe5eb
13d8c0:  movb 0xf695,RL1
13d8c4:  movb RL4,0xe5ec
13d8c8:  movb 0xf696,RL4
13d8cc:  rets

;;;; immo_alt_check_stored @ 13d8ce  callers: 13cc9c 13d0e4 138a64
13d8ce:  mov [-r0],r9
13d8d0:  mov [-r0],r7
13d8d2:  mov [-r0],r6
13d8d4:  movbz r4,0x341
13d8d8:  and r4,#0x20
13d8dc:  jmpr cc_EQ,0x13d958
13d8de:  movb RL6,#0x0
13d8e0:  bclr r9.0x0
13d8e2:  movb RL7,#0x0
13d8e4:  jmpr cc_UC,0x13d902
13d8e6:  mov r1,#0xe620
13d8ea:  movbz r4,RL6
13d8ec:  add r1,r4
13d8ee:  orb RL7,[r1]
13d8f0:  movbz r4,RL6
13d8f2:  movb RL5,[r4+#0xe626]
13d8f6:  movb RL4,[r1]
13d8f8:  cplb RL4
13d8fa:  cmpb RL5,RL4
13d8fc:  jmpr cc_EQ,0x13d900
13d8fe:  bset r9.0x0
13d900:  addb RL6,#0x1
13d902:  cmpb RL6,#0x6
13d904:  jmpr cc_C,0x13d8e6
13d906:  jnb r9.0x0,0x13d91e
13d90a:  movb RL4,#0x2
13d90c:  orb 0xe299,RL4
13d910:  movb RL4,0xe299
13d914:  andb RL4,#0xfe
13d918:  movb 0xe299,RL4
13d91c:  jmpr cc_UC,0x13d958
13d91e:  movb RL4,#0xfd
13d922:  andb 0xe299,RL4
13d926:  movb RL4,0xe299
13d92a:  cmpb RL7,#0x0
13d92c:  jmpr cc_EQ,0x13d942
13d92e:  orb RL4,#0x1
13d930:  movb 0xe299,RL4
13d934:  movb RL5,#0xfe
13d938:  andb 0xe60b,RL5
13d93c:  movb RL3,0xe60b
13d940:  jmpr cc_UC,0x13d958
13d942:  movb RL4,#0xfe
13d946:  andb 0xe299,RL4
13d94a:  movb RL4,0xe299
13d94e:  movb RL5,#0x1
13d950:  orb 0xe60b,RL5
13d954:  movb RL3,0xe60b
13d958:  mov r6,[r0+]
13d95a:  mov r7,[r0+]
13d95c:  mov r9,[r0+]
13d95e:  rets

;;;; immo_alt_is_authorized @ 13d960  callers: 129f7e 1296fc 12e874 128eac 13af90 128ee8
13d960:  movb RL4,0xe5d0
13d964:  cmpb RL4,#0xf0
13d968:  jmpr cc_NE,0x13d96e
13d96a:  movb RL4,#0x0
13d96c:  rets
13d96e:  movb RL4,0xe5d0
13d972:  cmpb RL4,#0xf
13d976:  jmpr cc_NE,0x13d97c
13d978:  movb RL4,#0x1
13d97a:  rets
13d97c:  movb RL4,#0x0
13d97e:  rets

;;;; immo_alt_apply_authorize @ 13d980  callers: 13d0e4
13d980:  movb RL4,0xe5d0
13d984:  movb 0xe613,RL4
13d988:  movb RL5,0xe61a
13d98c:  jmpr cc_NE,0x13d996
13d98e:  movb RL3,0xe798
13d992:  andb RL3,#0x1
13d994:  jmpr cc_NE,0x13d9ba
13d996:  movb RL4,#0xf0
13d99a:  movb 0xe5d0,RL4
13d99e:  calls 0x12aff2
13d9a2:  cmpb RL4,#0x0
13d9a4:  jmpr cc_NE,0x13d9da
13d9a6:  movb RL4,0xe613
13d9aa:  cmpb RL4,0xe5d0
13d9ae:  jmpr cc_EQ,0x13d9da
13d9b0:  calls 0x118716
13d9b4:  calls 0x12e8e2
13d9b8:  rets
13d9ba:  movb RL4,#0xf
13d9bc:  movb 0xe5d0,RL4
13d9c0:  calls 0x12aff2
13d9c4:  cmpb RL4,#0x0
13d9c6:  jmpr cc_NE,0x13d9da
13d9c8:  movb RL4,0xe613
13d9cc:  cmpb RL4,0xe5d0
13d9d0:  jmpr cc_EQ,0x13d9da
13d9d2:  calls 0x12e8dc
13d9d6:  calls 0x11870e
13d9da:  rets

;;;; in_clear_debounce @ 13d9dc  callers: 
13d9dc:  bclr 0xfd6c.0x8
13d9de:  bclr 0xfd52.0x7
13d9e0:  movb 0xe29b,0xff1c
13d9e4:  rets

;;;; out_clear_fd7a2_fdd66 @ 13d9e6  callers: 1382c8
13d9e6:  bclr 0xfd7a.0x2
13d9e8:  bclr 0xfdd6.0x6
13d9ea:  rets

;;;; in_debounce_p29 @ 13d9ec  callers: 138780
13d9ec:  bmovn 0xfd6c.0x8,0xfdb6.0x9
13d9f0:  jmpr cc_NE,0x13da12
13d9f2:  jb 0xfd52.0x7,0x13da12
13d9f6:  movb RL4,0xe29b
13d9fa:  cmpb RL4,#0x3
13d9fc:  jmpr cc_NC,0x13da06
13d9fe:  addb RL4,#0x1
13da00:  movb 0xe29b,RL4
13da04:  rets
13da06:  bset 0xfd52.0x7
13da08:  movb 0xe29b,0xff1c
13da0c:  bset 0xfd7a.0x2
13da0e:  bset 0xfdd6.0x6
13da10:  rets
13da12:  jb 0xfd6c.0x8,0x13da32
13da16:  jnb 0xfd52.0x7,0x13da32
13da1a:  movb RL4,0xe29b
13da1e:  cmpb RL4,#0x3
13da20:  jmpr cc_NC,0x13da2a
13da22:  addb RL4,#0x1
13da24:  movb 0xe29b,RL4
13da28:  rets
13da2a:  bclr 0xfd52.0x7
13da2c:  movb 0xe29b,0xff1c
13da30:  rets
13da32:  movb 0xe29b,0xff1c
13da36:  rets

;;;; lib_interp1d_u8_equidistant @ 13da38  callers: 13ae66 13b164 131f8a 1363d6 13da78 1321a6 12dd8e 130e64 136a60 12e5dc 12d90c 12d87a 129150 13a2b8 12bf68 131ff0 13b84e 129a02 1377ee 129500 12d574 13b560 1333d2 12c4ec 133fb0 13220c 13bc02 13b818 139ba0 12ef34 139526 128f94 129a26 129418 131bb6 137a48 13992a 13749e 125bd0 130bc4 13aa00 1393e8 130812 13075c 1315ac 13a586 1378a2 13738a 137cae 138b18 12958e 1392ee 13b802 12e90c 12e0e2 13094c 13799c 12e35a 13bd42 132414 13215e 137110 138f5a 12d160 131e9e 12db0c 1324ec 12f738 13b64a 126cf6 13573a 1395ec 124488 1397e4 1372e0
13da38:  mov r4,r14
13da3a:  movbz r4,RL4
13da3c:  movb RL5,[r13]
13da3e:  movbz r5,RL5
13da40:  mov 0xfe0e,r4
13da44:  divu r5
13da46:  mov r4,0xfe0e
13da4a:  add r12,r4
13da4c:  movb RL4,[r12]
13da4e:  movbz r4,RL4
13da50:  movb RL5,[r12+#0x1]
13da54:  movbz r5,RL5
13da56:  movb RL3,[r12]
13da58:  movbz r2,RL3
13da5a:  sub r5,r2
13da5c:  mov r2,0xfe0c
13da60:  mul r5,r2
13da62:  mov r5,0xfe0e
13da66:  movb RL3,[r13]
13da68:  movbz r2,RL3
13da6a:  mov 0xfe0e,r5
13da6e:  div r2
13da70:  mov r5,0xfe0e
13da74:  add r4,r5
13da76:  rets

;;;; lib_interp2d_u8_equidistant @ 13da78  callers: 129418 129150 135c52 12f9d8 126f76 12bdf4 139ba0
13da78:  mov [-r0],r15
13da7a:  mov [-r0],r14
13da7c:  mov [-r0],r13
13da7e:  mov [-r0],r12
13da80:  mov [-r0],r6
13da82:  mov [-r0],r7
13da84:  mov [-r0],r8
13da86:  mov [-r0],r9
13da88:  mov r4,r14
13da8a:  movbz r4,RL4
13da8c:  movb RL5,[r13]
13da8e:  movbz r5,RL5
13da90:  mov 0xfe0e,r4
13da94:  divu r5
13da96:  mov r4,0xfe0e
13da9a:  mov r7,r4
13da9c:  mov r6,0xfe0c
13daa0:  mov r8,#0x100
13daa4:  movb RL4,[r13+#0x1]
13daa8:  movbz r4,RL4
13daaa:  mov 0xfe0e,r8
13daae:  div r4
13dab0:  mov r8,0xfe0e
13dab4:  add r8,#0x1
13dab6:  mov r4,r7
13dab8:  mul r4,r8
13daba:  mov r4,0xfe0e
13dabe:  mov r5,[r0+#0x8]
13dac2:  add r5,r4
13dac4:  mov [r0+#0x8],r5
13dac8:  mov r12,r5
13daca:  mov r13,[r0+#0xa]
13dace:  add r13,#0x1
13dad0:  movb RL4,[r0+#0xe]
13dad4:  movbz r14,RL4
13dad6:  calls 0x13da38
13dada:  movbz r9,RL4
13dadc:  mov r4,[r0+#0x8]
13dae0:  add r4,r8
13dae2:  mov [r0+#0x8],r4
13dae6:  mov r12,r4
13dae8:  mov r13,[r0+#0xa]
13daec:  add r13,#0x1
13daee:  movb RL4,[r0+#0xe]
13daf2:  movbz r14,RL4
13daf4:  calls 0x13da38
13daf8:  movbz r4,RL4
13dafa:  sub r4,r9
13dafc:  mul r4,r6
13dafe:  mov r4,0xfe0e
13db02:  mov r5,[r0+#0xa]
13db06:  movb RL3,[r5]
13db08:  movbz r2,RL3
13db0a:  mov 0xfe0e,r4
13db0e:  div r2
13db10:  mov r4,0xfe0e
13db14:  add r4,r9
13db16:  mov r9,[r0+]
13db18:  mov r8,[r0+]
13db1a:  mov r7,[r0+]
13db1c:  mov r6,[r0+]
13db1e:  add r0,#0x8
13db22:  rets

;;;; lib_axis_save_x @ 13db24  callers: 129e84 12c4ec 133fb0 12baa0 13aa00 126f76 12ef34 13062a 1263aa 135c52 12bf68 124488 12aa50 13959a
13db24:  mov r4,0xf796
13db28:  mov 0xf794,r4
13db2c:  mov r5,0xf798
13db30:  mov 0xf792,r5
13db34:  movb RL4,0xf79a
13db38:  movb 0xf687,RL4
13db3c:  bmov 0xfd52.0x8,0xfd52.0xa
13db40:  rets

;;;; lib_axis_restore_x @ 13db42  callers: 1270fa
13db42:  mov r4,0xf794
13db46:  mov 0xf796,r4
13db4a:  mov r5,0xf792
13db4e:  mov 0xf798,r5
13db52:  movb RL4,0xf687
13db56:  movb 0xf79a,RL4
13db5a:  bmov 0xfd52.0xa,0xfd52.0x8
13db5e:  rets

;;;; hw_init_cc28_dash_pwm @ 13db60  callers: 12b6b2
13db60:  bset 0xffd0.0x4
13db62:  extr #0x1
13db64:  bclr 0xf1d2.0x4
13db66:  bset 0xffd2.0x4
13db68:  bclr 0xfd6a.0xb
13db6a:  bset 0xfd6a.0xd
13db6c:  bclr 0xfd6a.0xe
13db6e:  mov r4,0xe37e
13db72:  mov 0xfa06,r4
13db76:  mov r5,0xe37c
13db7a:  mov 0xfa08,r5
13db7e:  mov r2,0xfc96
13db82:  mov 0xfa0a,r2
13db86:  bfldl 0xff28,#0xf,#0x0
13db8a:  mov r3,0xf052
13db8e:  add r3,0xfa06
13db92:  mov 0xfe78,r3
13db96:  extr #0x1
13db98:  mov 0xf178,#0x10
13db9c:  bfldl 0xff28,#0xf,#0xe
13dba0:  extr #0x1
13dba2:  bset 0xf178.0x6
13dba4:  rets

;;;; hw_cc28_irq_disable @ 13dba6  callers: 12b434 118624
13dba6:  extr #0x1
13dba8:  bclr 0xf178.0x6
13dbaa:  rets

;;;; os_reset_clean @ 13dbac  callers: 122250 12ae62 13cf8e
13dbac:  calls 0x13dbb8
13dbb0:  srst
13dbb4:  jmpr cc_UC,0x13dbb0

;;;; os_nop_stub @ 13dbb6  callers: 
13dbb6:  rets

;;;; os_run_marker_clear @ 13dbb8  callers: 13dbac
13dbb8:  mov r4,#0x0
13dbba:  mov 0xe7b0,r4
13dbbe:  mov r5,#0x0
13dbc0:  mov 0xe7b2,r5
13dbc4:  rets

;;;; nv_check_eep_wrap @ 13dbc6  callers: 137ce8
13dbc6:  calls 0x118d72
13dbca:  jnb 0xff10.0x6,0x13dbd2
13dbce:  bset 0xff10.0x6
13dbd0:  rets
13dbd2:  bclr 0xff10.0x6
13dbd4:  rets

;;;; lib_clr_usr0 @ 13dbd6  callers: 138210 137ce8
13dbd6:  bclr 0xff10.0x6
13dbd8:  rets

;;;; os_reinit_idle_crank_wdt @ 13dbda  callers: 138100 13829c
13dbda:  calls 0x118cf2
13dbde:  calls 0x13dddc
13dbe2:  calls 0x11bcc4
13dbe6:  rets

;;;; kwp_clear_proto_flags @ 13dbe8  callers: 137ce8
13dbe8:  calls 0x11bcba
13dbec:  nop
13dbee:  nop
13dbf0:  rets

;;;; os_clear_diag_counters @ 13dbf2  callers: 138272 138100 13829c
13dbf2:  calls 0x13ddd2
13dbf6:  calls 0x13e088
13dbfa:  calls 0x117dbe
13dbfe:  calls 0x11a118
13dc02:  nop
13dc04:  nop
13dc06:  rets

;;;; out_ign_knock_off @ 13dc08  callers: 129d82
13dc08:  bclr 0xffd4.0x7
13dc0a:  mov r12,#0x80
13dc0e:  calls 0x117e4e
13dc12:  bclr 0xfd06.0xa
13dc14:  calls 0x118bca
13dc18:  nop
13dc1a:  nop
13dc1c:  rets

;;;; os_hook_power_on @ 13dc1e  callers: 128baa
13dc1e:  jb 0xfd5a.0xc,0x13dc48
13dc22:  calls 0x118b4c
13dc26:  calls 0x118eb8
13dc2a:  extp 0x0, #0x2
13dc2e:  mov r4,0x21e
13dc32:  mov r5,0x220
13dc36:  calls 0x13e12e
13dc3a:  bset 0xffc2.0x1
13dc3c:  bset 0xffc2.0x2
13dc3e:  bset 0xffc2.0xd
13dc40:  bset 0xffc2.0xe
13dc42:  bset 0xffc2.0xb
13dc44:  bset 0xffc2.0xc
13dc46:  jmpr cc_UC,0x13dc4a
13dc48:  bclr 0xfd5a.0xc
13dc4a:  nop
13dc4c:  nop
13dc4e:  rets

;;;; os_hook_power_down @ 13dc50  callers: 128baa
13dc50:  calls 0x118b70
13dc54:  bclr 0xffc2.0xd
13dc56:  bclr 0xffc2.0xe
13dc58:  bclr 0xffc2.0xb
13dc5a:  bclr 0xffc2.0xc
13dc5c:  bclr 0xffc2.0x1
13dc5e:  bclr 0xffc2.0x2
13dc60:  nop
13dc62:  nop
13dc64:  rets

;;;; os_hook_task9_ph0 @ 13dc66  callers: 138780
13dc66:  calls 0x11bca8
13dc6a:  calls 0x117f58
13dc6e:  calls 0x118724
13dc72:  calls 0x118ec8
13dc76:  nop
13dc78:  nop
13dc7a:  rets

;;;; os_hook_task7 @ 13dc7c  callers: 138802
13dc7c:  extp 0x0, #0x2
13dc80:  mov r4,0x222
13dc84:  mov r5,0x224
13dc88:  calls 0x13e12e
13dc8c:  calls 0x11b6ce
13dc90:  nop
13dc92:  nop
13dc94:  rets

;;;; os_hook_task6 @ 13dc96  callers: 1388cc
13dc96:  calls 0x117ddc
13dc9a:  calls 0x119034
13dc9e:  nop
13dca0:  nop
13dca2:  rets

;;;; os_hook_task4 @ 13dca4  callers: 13895c
13dca4:  calls 0x11a09e
13dca8:  calls 0x11b76c
13dcac:  nop
13dcae:  nop
13dcb0:  rets

;;;; os_hook_task3 @ 13dcb2  callers: 1389b0
13dcb2:  nop
13dcb4:  nop
13dcb6:  movb RL4,0x25e
13dcba:  movb 0xf772,RL4
13dcbe:  rets

;;;; os_hook_job2 @ 13dcc0  callers: 1389e6
13dcc0:  calls 0x11b7a4
13dcc4:  nop
13dcc6:  nop
13dcc8:  rets

;;;; os_nop_stub2 @ 13dcca  callers: 
13dcca:  nop
13dccc:  nop
13dcce:  rets

;;;; os_hook_job6 @ 13dcd0  callers: 138a42
13dcd0:  nop
13dcd2:  nop
13dcd4:  rets

;;;; os_hook_job7 @ 13dcd6  callers: 138a64
13dcd6:  mov r12,#0xf6d9
13dcda:  calls 0x118ebc
13dcde:  nop
13dce0:  nop
13dce2:  rets

;;;; os_hook_job8 @ 13dce4  callers: 138aa0
13dce4:  nop
13dce6:  nop
13dce8:  rets

;;;; hw_init_os_tick_cc26 @ 13dcea  callers: 118576
13dcea:  extr #0x1
13dcec:  mov 0xf174,#0x5b
13dcf0:  bfldh 0xff26,#0xf,#0xd
13dcf4:  mov r4,0xfe52
13dcf8:  add r4,#0xfa
13dcfc:  mov 0xfe74,r4
13dd00:  rets

;;;; hw_init_cc27_sampler @ 13dd02  callers: 118576
13dd02:  extr #0x1
13dd04:  mov 0xf176,#0x55
13dd08:  bfldh 0xff26,#0xf0,#0xd0
13dd0c:  mov r4,0xfe52
13dd10:  add r4,#0x401
13dd14:  mov 0xfe76,r4
13dd18:  bclr 0xffc2.0xa
13dd1a:  rets

;;;; hw_cc24_26_mode_off @ 13dd1c  callers: 
13dd1c:  bfldh 0xff26,#0xf0,#0x0
13dd20:  rets

;;;; hw_engine_outputs_off @ 13dd22  callers: 
13dd22:  movb RL4,#0xa5
13dd26:  movb 0xf6f6,RL4
13dd2a:  calls 0x117eb0
13dd2e:  calls 0x117d78
13dd32:  calls 0x118bca
13dd36:  rets

;;;; os_srst_loop @ 13dd38  callers: 
13dd38:  srst
13dd3c:  jmpr cc_UC,0x13dd38

;;;; os_stub_ret_a @ 13dd3e  callers: 
13dd3e:  rets

;;;; hw_init_cc7_capture @ 13dd40  callers: 120290 118576
13dd40:  extr #0x1
13dd42:  bclr 0xf1c2.0x7
13dd44:  bclr 0xffc2.0x7
13dd46:  bfldh 0xff54,#0xf0,#0xa0
13dd4a:  mov 0xff86,#0x4f
13dd4e:  bclr 0xfd5a.0x0
13dd50:  bset 0xfd5a.0x1
13dd52:  bclr 0xfd58.0xf
13dd54:  mov 0xf898,0xff1c
13dd58:  mov 0xf89a,0xff1c
13dd5c:  rets

;;;; hw_cc7_int_disable @ 13dd5e  callers: 
13dd5e:  bclr 0xff86.0x6
13dd60:  rets

;;;; os_power_off @ 13dd62  callers: 128df8 128baa
13dd62:  bclr 0xff10.0xb
13dd64:  nop
13dd66:  mov 0xffa0,#0xd
13dd6a:  bclr 0xffa0.0x7
13dd6c:  bset 0xffa0.0x7
13dd6e:  mov r4,#0x0
13dd70:  mov 0xe7b0,r4
13dd74:  mov r5,#0x0
13dd76:  mov 0xe7b2,r5
13dd7a:  bclr 0xffcc.0x6
13dd7c:  jmpr cc_UC,0x13dd86
13dd7e:  mov 0xffae,#0xf101
13dd82:  srvwdt
13dd86:  calls 0x13dd96
13dd8a:  cmpb RL4,#0x0
13dd8c:  jmpr cc_NE,0x13dd7e
13dd8e:  srst
13dd92:  jmpr cc_UC,0x13dd8e

;;;; os_stub_ret_b @ 13dd94  callers: 
13dd94:  rets

;;;; os_power_off_voltage_low @ 13dd96  callers: 13dd62
13dd96:  mov [-r0],r6
13dd98:  movb RL6,#0x8
13dd9a:  mov r12,#0x0
13dd9c:  jmpr cc_UC,0x13ddb2
13dda6:  and r4,#0x3ff
13ddaa:  add r12,r4
13ddac:  subb RL6,#0x1
13ddae:  bclr 0xffa0.0x7
13ddb0:  bset 0xffa0.0x7
13ddb2:  cmpb RL6,#0x0
13ddb4:  jmpr cc_NE,0x13dd9e
13ddb6:  mov r13,r12
13ddb8:  shr r13,#0x3
13ddba:  cmp r13,#0x8e
13ddbe:  jmpr cc_NC,0x13ddc4
13ddc0:  movb RL4,#0x1
13ddc2:  jmpr cc_UC,0x13ddc6
13ddc4:  movb RL4,#0x0
13ddc6:  mov r6,[r0+]
13ddc8:  rets

;;;; crank_phase_bit_set @ 13ddca  callers: 
13ddca:  bset 0xfdfa.0x1
13ddcc:  rets

;;;; crank_phase_bit_clear @ 13ddce  callers: 125ad4
13ddce:  bclr 0xfdfa.0x1
13ddd0:  rets

;;;; crank_phase_cnt_clear @ 13ddd2  callers: 13dbf2 125ad4
13ddd2:  mov 0xe720,0xff1c
13ddd6:  mov 0xe722,0xff1c
13ddda:  rets

;;;; crank_phase_state_reset @ 13dddc  callers: 13dbda
13dddc:  movb 0xe791,0xff1c
13dde0:  bclr 0xfdfa.0x1
13dde2:  rets

;;;; flash_program_copy @ 13dde4  callers: 1192b0 1229fe 119bac
13dde4:  mov [-r0],r15
13dde6:  mov [-r0],r14
13dde8:  mov [-r0],r13
13ddea:  mov [-r0],r12
13ddec:  mov 0xfc8c,r12
13ddf0:  mov 0xfc8e,r13
13ddf4:  mov 0xfc90,r14
13ddf8:  mov 0xfc92,r15
13ddfc:  extp 0x0, #0x2
13de00:  mov r4,0x20e
13de04:  mov r5,0x210
13de08:  calls 0x13e12e
13de0c:  jb 0xfd06.0x0,0x13de12
13de10:  bset 0xfd58.0xa
13de12:  add r0,#0x8
13de16:  rets

;;;; flash_erase_page @ 13de18  callers: 1192b0
13de18:  mov [-r0],r13
13de1a:  mov [-r0],r12
13de1c:  mov 0xfc8c,r12
13de20:  mov 0xfc8e,r13
13de24:  extp 0x0, #0x2
13de28:  mov r4,0x20a
13de2c:  mov r5,0x20c
13de30:  calls 0x13e12e
13de34:  add r0,#0x4
13de36:  rets

;;;; os_stub_ret_c @ 13de38  callers: 
13de38:  rets

;;;; os_stub_ret0 @ 13de3a  callers: 
13de3a:  movb RL4,#0x0
13de3c:  rets

;;;; os_isr_dummy_reti @ 13de3e  callers: 
13de3e:  reti

;;;; nv_write_u8_cs @ 13de40  callers: 128452 13ae66 12ee8c 127b74 121610 13ae4a 13af90 120ed6 1276d4 127e7c 127876 1212c4 127c50 12f962 12eeda 12f292
13de40:  movb RL4,[r12]
13de42:  movbz r4,RL4
13de44:  add r4,0xe780
13de48:  mov r5,r13
13de4a:  movbz r5,RL5
13de4c:  sub r4,r5
13de4e:  mov 0xe780,r4
13de52:  mov r4,r13
13de54:  movb [r12],RL4
13de56:  rets

;;;; nv_write_u16_cs @ 13de58  callers: 128452 12dc66 120ed6 1276d4 127e7c 127876 127b74 122714 1212c4 12d120 127c50 122736
13de58:  mov r14,r12
13de5a:  movb RL4,[r14]
13de5c:  movbz r4,RL4
13de5e:  add r4,0xe780
13de62:  movb RL5,[r14+#0x1]
13de66:  movbz r5,RL5
13de68:  add r4,r5
13de6a:  mov r5,#0xff
13de6e:  and r5,r13
13de70:  sub r4,r5
13de72:  mov r5,r13
13de74:  shr r5,#0x8
13de76:  sub r4,r5
13de78:  mov 0xe780,r4
13de7c:  mov [r12],r13
13de7e:  rets

;;;; lib_store_triple_w @ 13de80  callers: 
13de80:  mov [r12],r15
13de82:  mov r4,#0x1
13de84:  add r4,r15
13de86:  mov [r13],r4
13de88:  mov r4,#0x2
13de8a:  add r4,r15
13de8c:  mov [r14],r4
13de8e:  rets

;;;; lib_store_pair_6393 @ 13de90  callers: 13dffe
13de90:  mov [r12],r14
13de92:  mov r4,r14
13de94:  sub r4,#0x6393
13de98:  mov [r13],r4
13de9a:  rets

;;;; lib_check_triple_w @ 13de9c  callers: 
13de9c:  mov r4,[r13]
13de9e:  mov r5,[r12]
13dea0:  add r5,#0x1
13dea2:  cmp r4,r5
13dea4:  jmpr cc_NE,0x13deb4
13dea6:  mov r4,[r14]
13dea8:  mov r5,[r12]
13deaa:  add r5,#0x2
13deac:  cmp r4,r5
13deae:  jmpr cc_NE,0x13deb4
13deb0:  bclr 0xff10.0x6
13deb2:  rets
13deb4:  bset 0xff10.0x6
13deb6:  rets

;;;; lib_check_pair_6393 @ 13deb8  callers: 13dffe
13deb8:  mov r4,[r12]
13deba:  mov r5,[r13]
13debc:  add r5,#0x6393
13dec0:  cmp r4,r5
13dec2:  jmpr cc_NE,0x13dec8
13dec4:  bclr 0xff10.0x6
13dec6:  rets
13dec8:  bset 0xff10.0x6
13deca:  rets

;;;; lib_store_triple_b @ 13decc  callers: 118cf2
13decc:  mov r4,r15
13dece:  movb [r12],RL4
13ded0:  mov r4,r15
13ded2:  addb RL4,#0x1
13ded4:  movb [r13],RL4
13ded6:  mov r4,r15
13ded8:  addb RL4,#0x2
13deda:  movb [r14],RL4
13dedc:  rets

;;;; lib_store_pair_93_b @ 13dede  callers: 128dd4 128baa
13dede:  mov r4,r14
13dee0:  movb [r12],RL4
13dee2:  mov r4,r14
13dee4:  subb RL4,#0x93
13dee8:  movb [r13],RL4
13deea:  rets

;;;; lib_check_triple_b @ 13deec  callers: 118d72
13deec:  movb RL4,[r13]
13deee:  movb RL5,[r12]
13def0:  addb RL5,#0x1
13def2:  cmpb RL4,RL5
13def4:  jmpr cc_NE,0x13df04
13def6:  movb RL4,[r14]
13def8:  movb RL5,[r12]
13defa:  addb RL5,#0x2
13defc:  cmpb RL4,RL5
13defe:  jmpr cc_NE,0x13df04
13df00:  bclr 0xff10.0x6
13df02:  rets
13df04:  bset 0xff10.0x6
13df06:  rets

;;;; lib_check_pair_93_b @ 13df08  callers: 128de4
13df08:  movb RL4,[r12]
13df0a:  movb RL5,[r13]
13df0c:  addb RL5,#0x93
13df10:  cmpb RL4,RL5
13df12:  jmpr cc_NE,0x13df18
13df14:  bclr 0xff10.0x6
13df16:  rets
13df18:  bset 0xff10.0x6
13df1a:  rets

;;;; nv_checksum_check @ 13df1c  callers: 138210 137ce8 128baa
13df1c:  calls 0x13dfe6
13df20:  add r4,0xe780
13df24:  cmp r4,#0x539c
13df28:  jmpr cc_NE,0x13df2e
13df2a:  bclr 0xff10.0x6
13df2c:  rets
13df2e:  bset 0xff10.0x6
13df30:  rets

;;;; nv_checksum_update @ 13df32  callers: 138100 13829c
13df32:  calls 0x13dfe6
13df36:  mov r5,#0x539c
13df3a:  sub r5,r4
13df3c:  mov 0xe780,r5
13df40:  rets

;;;; nv_clear_e7c0 @ 13df42  callers: 137ce8 128baa
13df42:  mov r12,#0xe7c0
13df46:  jmpr cc_UC,0x13df50
13df48:  mov r4,#0x0
13df4a:  mov r5,r12
13df4c:  add r12,#0x2
13df4e:  mov [r5],r4
13df50:  cmp r12,#0xe7fe
13df54:  jmpr cc_ULE,0x13df48
13df56:  mov 0xe780,0xff1e
13df5a:  rets

;;;; nv_clear_e780 @ 13df5c  callers: 137ce8 118624
13df5c:  mov r12,#0xe780
13df60:  jmpr cc_UC,0x13df6a
13df62:  mov r4,#0x0
13df64:  mov r5,r12
13df66:  add r12,#0x2
13df68:  mov [r5],r4
13df6a:  cmp r12,#0xe79e
13df6e:  jmpr cc_ULE,0x13df62
13df70:  mov r12,#0xfdfa
13df74:  jmpr cc_UC,0x13df7e
13df76:  mov r4,#0x0
13df78:  mov r5,r12
13df7a:  add r12,#0x2
13df7c:  mov [r5],r4
13df7e:  cmp r12,#0xfdfa
13df82:  jmpr cc_ULE,0x13df76
13df84:  rets

;;;; nv_clear_e7a0 @ 13df86  callers: 128baa
13df86:  mov r12,#0xe7a0
13df8a:  jmpr cc_UC,0x13df94
13df8c:  mov r4,#0x0
13df8e:  mov r5,r12
13df90:  add r12,#0x2
13df92:  mov [r5],r4
13df94:  cmp r12,#0xe7be
13df98:  jmpr cc_ULE,0x13df8c
13df9a:  mov r12,#0xfdfc
13df9e:  jmpr cc_UC,0x13dfa8
13dfa0:  mov r4,#0x0
13dfa2:  mov r5,r12
13dfa4:  add r12,#0x2
13dfa6:  mov [r5],r4
13dfa8:  cmp r12,#0xfdfe
13dfac:  jmpr cc_ULE,0x13dfa0
13dfae:  rets

;;;; nv_clear_e61e @ 13dfb0  callers: 137ce8
13dfb0:  mov r12,#0xe61e
13dfb4:  jmpr cc_UC,0x13dfbe
13dfb6:  mov r4,#0x0
13dfb8:  mov r5,r12
13dfba:  add r12,#0x2
13dfbc:  mov [r5],r4
13dfbe:  cmp r12,#0xe77c
13dfc2:  jmpr cc_ULE,0x13dfb6
13dfc4:  mov r12,#0xfdd0
13dfc8:  jmpr cc_UC,0x13dfd2
13dfca:  mov r4,#0x0
13dfcc:  mov r5,r12
13dfce:  add r12,#0x2
13dfd0:  mov [r5],r4
13dfd2:  cmp r12,#0xfdf8
13dfd6:  jmpr cc_ULE,0x13dfca
13dfd8:  rets

;;;; os_fatal_64_a @ 13dfda  callers: 138210
13dfda:  trap #0x000190
13dfdc:  rets

;;;; os_fatal_64_b @ 13dfde  callers: 
13dfde:  trap #0x000190
13dfe0:  rets

;;;; os_fatal_64_c @ 13dfe2  callers: 138210
13dfe2:  trap #0x000190
13dfe4:  rets

;;;; nv_checksum_sum @ 13dfe6  callers: 13df32 13df1c
13dfe6:  mov r12,#0x0
13dfe8:  mov r13,#0xe7c0
13dfec:  jmpr cc_UC,0x13dff4
13dfee:  movb RL4,[r13+]
13dff0:  movbz r4,RL4
13dff2:  add r12,r4
13dff4:  cmp r13,#0xe7ff
13dff8:  jmpr cc_ULE,0x13dfee
13dffa:  mov r4,r12
13dffc:  rets

;;;; os_reset_reason_update @ 13dffe  callers: 118576
13dffe:  mov r12,#0xe7ac
13e002:  mov r13,#0xe7ae
13e006:  calls 0x13deb8
13e00a:  jb 0xff10.0x6,0x13e030
13e00e:  mov r2,#0xe62e
13e012:  mov r4,0xe7ac
13e016:  cmp r4,r2
13e018:  jmpr cc_C,0x13e030
13e01a:  cmp r4,#0xe633
13e01e:  jmpr cc_NC,0x13e030
13e020:  movb RL5,[r4]
13e022:  cmpb RL5,#0xff
13e026:  jmpr cc_NC,0x13e06a
13e028:  movb RL5,[r4]
13e02a:  addb RL5,#0x1
13e02c:  movb [r4],RL5
13e02e:  jmpr cc_UC,0x13e06a
13e030:  mov r4,0xfca8
13e034:  and r4,#0x1
13e036:  jmpr cc_NE,0x13e05a
13e038:  mov r12,#0xe7b0
13e03c:  mov r13,#0xe7b2
13e040:  calls 0x13deb8
13e044:  jb 0xff10.0x6,0x13e06a
13e048:  mov r2,#0xe62e
13e04c:  mov r4,0xe7b0
13e050:  cmp r4,r2
13e052:  jmpr cc_C,0x13e06a
13e054:  cmp r4,#0xe633
13e058:  jmpr cc_NC,0x13e06a
13e05a:  mov r4,0xe7b0
13e05e:  movb RL5,[r4]
13e060:  cmpb RL5,#0xff
13e064:  jmpr cc_NC,0x13e06a
13e066:  subb 0xe630,0xff1e
13e06a:  mov r4,#0x0
13e06c:  mov 0xe7ac,r4
13e070:  mov r5,#0x0
13e072:  mov 0xe7ae,r5
13e076:  mov r12,#0xe7b0
13e07a:  mov r13,#0xe7b2
13e07e:  mov r14,#0xe630
13e082:  calls 0x13de90
13e086:  rets

;;;; os_reset_counters_clear @ 13e088  callers: 13dbf2
13e088:  mov r12,#0xe62e
13e08c:  jmpr cc_UC,0x13e096
13e08e:  mov r4,#0x0
13e090:  mov r5,r12
13e092:  add r12,#0x2
13e094:  mov [r5],r4
13e096:  cmp r12,#0xe632
13e09a:  jmpr cc_ULE,0x13e08e
13e09c:  rets

;;;; lib_memcpy_b @ 13e09e  callers: 11a422 11a71a 11a62c 11a1ec
13e09e:  mov r15,r12
13e0a0:  mov r4,r14
13e0a2:  sub r14,#0x1
13e0a4:  cmp r4,#0x0
13e0a6:  jmpr cc_EQ,0x13e0be
13e0a8:  mov r4,r13
13e0aa:  mov r5,r15
13e0ac:  add r15,#0x1
13e0ae:  movb [r5],[r4]
13e0b0:  mov r4,r13
13e0b2:  add r4,#0x1
13e0b4:  mov r13,r4
13e0b6:  mov r4,r14
13e0b8:  sub r14,#0x1
13e0ba:  cmp r4,#0x0
13e0bc:  jmpr cc_NE,0x13e0a8
13e0be:  mov r4,r12
13e0c0:  rets

;;;; lib_rand @ 13e0c2  callers: 13cb80
13e0c2:  mov r4,0xf79c
13e0c6:  mov r5,0xf79e
13e0ca:  mov r10,#0x4e6d
13e0ce:  mov r11,#0x41c6
13e0d2:  or r5,r5
13e0d4:  jmpr cc_EQ,0x13e0dc
13e0d6:  mulu r5,r10
13e0d8:  mov r5,0xfe0e
13e0dc:  mulu r11,r4
13e0de:  add r5,0xfe0e
13e0e2:  mulu r4,r10
13e0e4:  add r5,0xfe0c
13e0e8:  mov r4,0xfe0e
13e0ec:  add r4,#0x3039
13e0f0:  addc r5,#0x0
13e0f2:  mov 0xf79c,r4
13e0f6:  mov 0xf79e,r5
13e0fa:  mov r10,#0x0
13e0fc:  mov r11,#0x1
13e0fe:  calls 0x13e1c8
13e102:  mov r5,#0x0
13e104:  mov r10,#0x8000
13e108:  mov r11,#0x0
13e10a:  calls 0x13e23a
13e10e:  rets

;;;; lib_srand @ 13e110  callers: 13cb80
13e110:  mov r4,r12
13e112:  mov r5,#0x0
13e114:  mov 0xf79c,r4
13e118:  mov 0xf79e,r5
13e11c:  rets

;;;; lib_memcpy_w @ 13e11e  callers: 137ce8 137f18
13e11e:  mov r3,r14
13e120:  mov r4,r13
13e122:  mov r10,r12
13e124:  mov [r10],[r4+]
13e126:  add r10,#0x2
13e128:  cmpd1 r3,#0x1
13e12a:  jmpr cc_UGT,0x13e124
13e12c:  rets

;;;; os_far_call @ 13e12e  callers: 13dc7c 123816 1192b0 124342 122868 118576 123706 136ad2 13dde4 11b1c2 1197e0 123406 11bca8 1331f2 11bc96 13de18 11846e 1182a8 123634 118560 13dc1e
13e12e:  push r5
13e130:  push r4
13e132:  rets

;;;; lib_read_far_u32 @ 13e134  callers: 1197e0 119cac 128ae4 1192b0
13e134:  exts r5, #0x1
13e136:  mov r10,[r4]
13e138:  add r4,#0x2
13e13a:  addc r5,#0x0
13e13c:  exts r5, #0x1
13e13e:  mov r11,[r4]
13e140:  rets

;;;; lib_mul32 @ 13e142  callers: 13a82c 12baa0 12f9d8 13bd42 1304ae 13a586 13c328 12aa50
13e142:  or r5,r5
13e144:  jmpr cc_EQ,0x13e14c
13e146:  mulu r5,r10
13e148:  mov r5,0xfe0e
13e14c:  or r11,r11
13e14e:  jmpr cc_EQ,0x13e156
13e150:  mulu r11,r4
13e152:  add r5,0xfe0e
13e156:  mulu r4,r10
13e158:  add r5,0xfe0c
13e15c:  mov r4,0xfe0e
13e160:  rets

;;;; lib_div_s32 @ 13e162  callers: 13a82c 13105c 13a586 13ba68
13e162:  sub r0,#0x2
13e164:  mov [r0],0xff1c
13e168:  or r5,r5
13e16a:  jmpr cc_SGE,0x13e182
13e16c:  neg r5
13e16e:  neg r4
13e170:  subc r5,#0x0
13e172:  mov [-r0],r5
13e174:  mov r5,[r0+#0x2]
13e178:  xor r5,0xff1e
13e17c:  mov [r0+#0x2],r5
13e180:  mov r5,[r0+]
13e182:  or r11,r11
13e184:  jmpr cc_SGE,0x13e19c
13e186:  neg r11
13e188:  neg r10
13e18a:  subc r11,#0x0
13e18c:  mov [-r0],r11
13e18e:  mov r11,[r0+#0x2]
13e192:  xor r11,0xff1e
13e196:  mov [r0+#0x2],r11
13e19a:  mov r11,[r0+]
13e19c:  or r11,r11
13e19e:  jmpr cc_NE,0x13e1b6
13e1a0:  mov 0xfe0e,r5
13e1a4:  divu r10
13e1a6:  mov r5,0xfe0e
13e1aa:  mov 0xfe0e,r4
13e1ae:  divlu r10
13e1b0:  mov r4,0xfe0e
13e1b4:  jmpr cc_UC,0x13e1ba
13e1b6:  calls 0x13e1e2
13e1ba:  mov r11,[r0+]
13e1bc:  jnb r11.0x0,0x13e1c6
13e1c0:  neg r5
13e1c2:  neg r4
13e1c4:  subc r5,#0x0
13e1c6:  rets

;;;; lib_div_u32 @ 13e1c8  callers: 13e0c2 119034 1315ac
13e1c8:  or r11,r11
13e1ca:  jmpr cc_NE,0x13e1e2
13e1cc:  mov 0xfe0e,r5
13e1d0:  divu r10
13e1d2:  mov r5,0xfe0e
13e1d6:  mov 0xfe0e,r4
13e1da:  divlu r10
13e1dc:  mov r4,0xfe0e
13e1e0:  rets

;;;; lib_div_u32_long @ 13e1e2  callers: 13e162
13e1e2:  mov [-r0],r4
13e1e4:  mov [-r0],r5
13e1e6:  mov [-r0],r10
13e1e8:  mov [-r0],r11
13e1ea:  shr r10,#0x1
13e1ec:  bmov r10.0xf,r11.0x0
13e1f0:  shr r11,#0x1
13e1f2:  shr r4,#0x1
13e1f4:  bmov r4.0xf,r5.0x0
13e1f8:  shr r5,#0x1
13e1fa:  or r11,r11
13e1fc:  jmpr cc_NE,0x13e1ea
13e1fe:  mov 0xfe0c,r5
13e202:  mov 0xfe0e,r4
13e206:  divlu r10
13e208:  mov r4,0xfe0e
13e20c:  mov r10,[r0+]
13e20e:  mulu r4,r10
13e210:  mov r5,0xfe0e
13e214:  mov r10,[r0+]
13e216:  mulu r4,r10
13e218:  mov r11,0xfe0e
13e21c:  add r5,0xfe0c
13e220:  jmpr cc_C,0x13e232
13e222:  mov r10,[r0]
13e224:  cmp r5,r10
13e226:  jmpr cc_UGT,0x13e232
13e228:  jmpr cc_C,0x13e234
13e22a:  mov r10,[r0+#0x2]
13e22e:  cmp r11,r10
13e230:  jmpr cc_ULE,0x13e234
13e232:  sub r4,#0x1
13e234:  mov r5,#0x0
13e236:  add r0,#0x4
13e238:  rets

;;;; lib_mod_s32 @ 13e23a  callers: 13e0c2
13e23a:  sub r0,#0x2
13e23c:  mov [r0],0xff1c
13e240:  or r5,r5
13e242:  jmpr cc_SGE,0x13e25a
13e244:  neg r5
13e246:  neg r4
13e248:  subc r5,#0x0
13e24a:  mov [-r0],r5
13e24c:  mov r5,[r0+#0x2]
13e250:  xor r5,0xff1e
13e254:  mov [r0+#0x2],r5
13e258:  mov r5,[r0+]
13e25a:  or r11,r11
13e25c:  jmpr cc_SGE,0x13e264
13e25e:  neg r11
13e260:  neg r10
13e262:  subc r11,#0x0
13e264:  or r11,r11
13e266:  jmpr cc_NE,0x13e27e
13e268:  mov 0xfe0e,r5
13e26c:  divu r10
13e26e:  mov 0xfe0e,r4
13e272:  divlu r10
13e274:  mov r4,0xfe0c
13e278:  mov r5,#0x0
13e27a:  mov r11,[r0+]
13e27c:  jmpr cc_UC,0x13e2e6
13e27e:  mov [-r0],r5
13e280:  mov [-r0],r4
13e282:  mov [-r0],r11
13e284:  mov [-r0],r10
13e286:  shr r10,#0x1
13e288:  bmov r10.0xf,r11.0x0
13e28c:  shr r11,#0x1
13e28e:  shr r4,#0x1
13e290:  bmov r4.0xf,r5.0x0
13e294:  shr r5,#0x1
13e296:  or r11,r11
13e298:  jmpr cc_NE,0x13e286
13e29a:  mov 0xfe0c,r5
13e29e:  mov 0xfe0e,r4
13e2a2:  divlu r10
13e2a4:  mov r4,0xfe0e
13e2a8:  mov r10,[r0+#0x2]
13e2ac:  mulu r4,r10
13e2ae:  mov r5,0xfe0e
13e2b2:  mov r10,[r0]
13e2b4:  mulu r4,r10
13e2b6:  mov r4,0xfe0e
13e2ba:  add r5,0xfe0c
13e2be:  jmpr cc_C,0x13e2d2
13e2c0:  mov r10,[r0+#0x6]
13e2c4:  cmp r5,r10
13e2c6:  jmpr cc_UGT,0x13e2d2
13e2c8:  jmpr cc_C,0x13e2d8
13e2ca:  mov r10,[r0+#0x4]
13e2ce:  cmp r4,r10
13e2d0:  jmpr cc_ULE,0x13e2d8
13e2d2:  sub r4,[r0+]
13e2d4:  subc r5,[r0+]
13e2d6:  jmpr cc_UC,0x13e2da
13e2d8:  add r0,#0x4
13e2da:  sub r4,[r0+]
13e2dc:  subc r5,[r0+]
13e2de:  neg r5
13e2e0:  neg r4
13e2e2:  subc r5,#0x0
13e2e4:  mov r11,[r0+]
13e2e6:  jnb r11.0x0,0x13e2f0
13e2ea:  neg r5
13e2ec:  neg r4
13e2ee:  subc r5,#0x0
13e2f0:  rets

;;;; lib_mod_u32 @ 13e2f2  callers: 13cc2a
13e2f2:  or r11,r11
13e2f4:  jmpr cc_NE,0x13e30a
13e2f6:  mov 0xfe0e,r5
13e2fa:  divu r10
13e2fc:  mov 0xfe0e,r4
13e300:  divlu r10
13e302:  mov r4,0xfe0c
13e306:  mov r5,#0x0
13e308:  rets
13e30a:  mov [-r0],r5
13e30c:  mov [-r0],r4
13e30e:  mov [-r0],r11
13e310:  mov [-r0],r10
13e312:  shr r10,#0x1
13e314:  bmov r10.0xf,r11.0x0
13e318:  shr r11,#0x1
13e31a:  shr r4,#0x1
13e31c:  bmov r4.0xf,r5.0x0
13e320:  shr r5,#0x1
13e322:  or r11,r11
13e324:  jmpr cc_NE,0x13e312
13e326:  mov 0xfe0c,r5
13e32a:  mov 0xfe0e,r4
13e32e:  divlu r10
13e330:  mov r4,0xfe0e
13e334:  mov r10,[r0+#0x2]
13e338:  mulu r4,r10
13e33a:  mov r5,0xfe0e
13e33e:  mov r10,[r0]
13e340:  mulu r4,r10
13e342:  mov r4,0xfe0e
13e346:  add r5,0xfe0c
13e34a:  jmpr cc_C,0x13e35e
13e34c:  mov r10,[r0+#0x6]
13e350:  cmp r5,r10
13e352:  jmpr cc_UGT,0x13e35e
13e354:  jmpr cc_C,0x13e364
13e356:  mov r10,[r0+#0x4]
13e35a:  cmp r4,r10
13e35c:  jmpr cc_ULE,0x13e364
13e35e:  sub r4,[r0+]
13e360:  subc r5,[r0+]
13e362:  jmpr cc_UC,0x13e366
13e364:  add r0,#0x4
13e366:  sub r4,[r0+]
13e368:  subc r5,[r0+]
13e36a:  neg r5
13e36c:  neg r4
13e36e:  subc r5,#0x0
13e370:  rets

;;;; lib_axis_search_u8_x @ 13e372  callers: 1365e6 13ad2a 13aa00 1393e8 1315ac 13a586 13c328 12e5dc 12d90c 131bb6 12e2c0 135c52 13a2b8 1392ee 12fd5a 12f738 130026 12d574 12e0e2 12f292 135188
13e372:  bclr 0xfd52.0x8
13e374:  mov r3,r12
13e376:  movb RL2,[r3+]
13e378:  movb RH2,#0x0
13e37a:  add r3,r2
13e37c:  mov r5,r13
13e37e:  movb 0xf687,RL2
13e382:  movbz 0xf792,RL5
13e386:  movb 0xf795,RH2
13e38a:  sub r3,#0x1
13e38c:  cmpb RL5,[r3]
13e38e:  jmpr cc_NC,0x13e39c
13e390:  subb RL2,#0x1
13e392:  jmpr cc_NE,0x13e38a
13e394:  movb 0xf687,RL2
13e398:  bset 0xfd52.0x8
13e39a:  rets
13e39c:  cmpb RL2,0xf687
13e3a0:  jmpr cc_NE,0x13e3ac
13e3a2:  bset 0xfd52.0x8
13e3a4:  subb RL2,#0x1
13e3a6:  movb 0xf687,RL2
13e3aa:  rets
13e3ac:  movb RH2,[r3+]
13e3ae:  subb 0xf792,RH2
13e3b2:  movb 0xf794,[r3]
13e3b6:  subb 0xf794,RH2
13e3ba:  subb RL2,#0x1
13e3bc:  movb 0xf687,RL2
13e3c0:  rets

;;;; lib_axis_search_u8_y @ 13e3c2  callers: 1365e6 133fb0 12baa0 13aa00 13c03e 126f76 12ef34 1263aa 135c52 13a2b8 12bf68 12aa50 12f292
13e3c2:  bclr 0xfd52.0x9
13e3c4:  mov r3,r12
13e3c6:  movb RL2,[r3+]
13e3c8:  movb RH2,#0x0
13e3ca:  add r3,r2
13e3cc:  mov r5,r13
13e3ce:  movb 0xf686,RL2
13e3d2:  movb 0xf688,RL2
13e3d6:  movbz 0xf78e,RL5
13e3da:  movb 0xf791,RH2
13e3de:  sub r3,#0x1
13e3e0:  cmpb RL5,[r3]
13e3e2:  jmpr cc_NC,0x13e3f0
13e3e4:  subb RL2,#0x1
13e3e6:  jmpr cc_NE,0x13e3de
13e3e8:  movb 0xf686,RL2
13e3ec:  bset 0xfd52.0x9
13e3ee:  rets
13e3f0:  cmpb RL2,0xf686
13e3f4:  jmpr cc_NE,0x13e400
13e3f6:  bset 0xfd52.0x9
13e3f8:  subb RL2,#0x1
13e3fa:  movb 0xf686,RL2
13e3fe:  rets
13e400:  movb RH2,[r3+]
13e402:  subb 0xf78e,RH2
13e406:  movb 0xf790,[r3]
13e40a:  subb 0xf790,RH2
13e40e:  subb RL2,#0x1
13e410:  movb 0xf686,RL2
13e414:  rets

;;;; lib_axis_search_u16_x @ 13e416  callers: 13a2b8 13c03e 12bdf4 13597c 1270fa 12b13a
13e416:  bclr 0xfd52.0x8
13e418:  mov r3,r12
13e41a:  mov r2,[r3+]
13e41c:  movb RL1,RL2
13e41e:  add r2,r2
13e420:  add r3,r2
13e422:  mov r5,r13
13e424:  movb 0xf687,RL1
13e428:  mov 0xf792,r5
13e42c:  sub r3,#0x2
13e42e:  cmp r5,[r3]
13e430:  jmpr cc_NC,0x13e43e
13e432:  subb RL1,#0x1
13e434:  jmpr cc_NE,0x13e42c
13e436:  movb 0xf687,RL1
13e43a:  bset 0xfd52.0x8
13e43c:  rets
13e43e:  cmpb RL1,0xf687
13e442:  jmpr cc_NE,0x13e44e
13e444:  bset 0xfd52.0x8
13e446:  subb RL1,#0x1
13e448:  movb 0xf687,RL1
13e44c:  rets
13e44e:  mov r2,[r3+]
13e450:  sub 0xf792,r2
13e454:  mov 0xf794,[r3]
13e458:  sub 0xf794,r2
13e45c:  subb RL1,#0x1
13e45e:  movb 0xf687,RL1
13e462:  rets

;;;; lib_interp1d_u8 @ 13e464  callers: 129e84 1365e6 12c4ec 13ad2a 13aa00 1393e8 126f76 13a586 12e5dc 13062a 12d90c 135c52 1392ee 12bdf4 13597c 124488 12aa50 12d574 12e0e2 13959a
13e464:  movbz r1,0xf687
13e468:  add r1,r12
13e46a:  movb RL4,[r1]
13e46c:  movb RH4,#0x0
13e46e:  jnb 0xfd52.0x8,0x13e474
13e472:  rets
13e474:  movb RL2,[r1+#0x1]
13e478:  movb RH2,#0x0
13e47a:  calls 0x13e532
13e47e:  rets

;;;; lib_interp1d_u16 @ 13e480  callers: 131bb6 12e2c0 13a2b8 12fd5a 12f738 1315ac 130026 13a586 13c328 12b13a 135188
13e480:  movbz r1,0xf687
13e484:  add r1,r1
13e486:  add r1,r12
13e488:  mov r4,[r1]
13e48a:  jnb 0xfd52.0x8,0x13e490
13e48e:  rets
13e490:  mov r2,[r1+#0x2]
13e494:  calls 0x13e532
13e498:  rets

;;;; lib_interp2d_u8 @ 13e49a  callers: 133fb0 135c52 13a2b8 12baa0 12bf68 13aa00 13c03e 126f76 12ef34 12aa50 12f292
13e49a:  movbz r10,0xf688
13e49e:  movbz r1,0xf687
13e4a2:  mulu r10,r1
13e4a4:  movbz r1,0xf686
13e4a8:  add r1,0xfe0e
13e4ac:  add r1,r12
13e4ae:  movb RL4,[r1]
13e4b0:  movb RH4,#0x0
13e4b2:  jb 0xfd52.0x9,0x13e4c0
13e4b6:  movb RL2,[r1+#0x1]
13e4ba:  movb RH2,#0x0
13e4bc:  calls 0x13e554
13e4c0:  jb 0xfd52.0x8,0x13e4e6
13e4c4:  mov r10,r4
13e4c6:  movbz r2,0xf688
13e4ca:  add r1,r2
13e4cc:  movb RL4,[r1]
13e4ce:  movb RH4,#0x0
13e4d0:  jb 0xfd52.0x9,0x13e4de
13e4d4:  movb RL2,[r1+#0x1]
13e4d8:  movb RH2,#0x0
13e4da:  calls 0x13e554
13e4de:  mov r2,r4
13e4e0:  mov r4,r10
13e4e2:  calls 0x13e532
13e4e6:  rets

;;;; lib_interp2d_u16 @ 13e4e8  callers: 1263aa 1365e6
13e4e8:  movbz r10,0xf688
13e4ec:  movbz r1,0xf687
13e4f0:  mulu r10,r1
13e4f2:  movbz r1,0xf686
13e4f6:  add r1,0xfe0e
13e4fa:  add r1,r1
13e4fc:  add r1,r12
13e4fe:  mov r4,[r1]
13e500:  jb 0xfd52.0x9,0x13e50c
13e504:  mov r2,[r1+#0x2]
13e508:  calls 0x13e554
13e50c:  jb 0xfd52.0x8,0x13e530
13e510:  mov r10,r4
13e512:  movbz r2,0xf688
13e516:  add r2,r2
13e518:  add r1,r2
13e51a:  mov r4,[r1]
13e51c:  jb 0xfd52.0x9,0x13e528
13e520:  mov r2,[r1+#0x2]
13e524:  calls 0x13e554
13e528:  mov r2,r4
13e52a:  mov r4,r10
13e52c:  calls 0x13e532
13e530:  rets

;;;; lib_interp_x @ 13e532  callers: 13e4e8 13e464 13e480 13e49a
13e532:  mov r5,0xf792
13e536:  mov r11,0xf794
13e53a:  sub r2,r4
13e53c:  jmpr cc_NC,0x13e54a
13e53e:  neg r2
13e540:  mulu r2,r5
13e542:  divlu r11
13e544:  sub r4,0xfe0e
13e548:  rets
13e54a:  mulu r2,r5
13e54c:  divlu r11
13e54e:  add r4,0xfe0e
13e552:  rets

;;;; lib_interp_y @ 13e554  callers: 13e4e8 13e49a
13e554:  mov r5,0xf78e
13e558:  mov r11,0xf790
13e55c:  sub r2,r4
13e55e:  jmpr cc_NC,0x13e56c
13e560:  neg r2
13e562:  mulu r2,r5
13e564:  divlu r11
13e566:  sub r4,0xfe0e
13e56a:  rets
13e56c:  mulu r2,r5
13e56e:  divlu r11
13e570:  add r4,0xfe0e
13e574:  rets

;;;; lib_axis_search_u8_noint @ 13e576  callers: 136f84 130e64
13e576:  mov r3,r12
13e578:  movb RL2,[r3+]
13e57a:  movb RH2,#0x0
13e57c:  add r3,r2
13e57e:  mov r5,r13
13e580:  movb 0xf687,RL2
13e584:  sub r3,#0x1
13e586:  cmpb RL5,[r3]
13e588:  jmpr cc_NC,0x13e594
13e58a:  subb RL2,#0x1
13e58c:  jmpr cc_NE,0x13e584
13e58e:  movb 0xf687,RL2
13e592:  rets
13e594:  subb RL2,#0x1
13e596:  movb 0xf687,RL2
13e59a:  rets

;;;; lib_table_u16_at_index @ 13e59c  callers: 136f84 130e64
13e59c:  movbz r1,0xf687
13e5a0:  add r1,r1
13e5a2:  add r1,r12
13e5a4:  mov r4,[r1]
13e5a6:  rets

;;;; lib_add_s16_sat @ 13e5a8  callers: 1365e6 12baa0 130bc4 12d7a2 125e78 1273f6 12dc66 12e2c0 127876 127c50 1282ae 12fbf8 130ca6 13094c
13e5a8:  mov r14,r12
13e5aa:  add r14,r13
13e5ac:  cmp r12,#0x0
13e5ae:  jmpr cc_SGE,0x13e5be
13e5b0:  cmp r13,#0x0
13e5b2:  jmpr cc_SGE,0x13e5be
13e5b4:  cmp r14,r13
13e5b6:  jmpr cc_SLE,0x13e5ce
13e5b8:  mov r14,#0x8000
13e5bc:  jmpr cc_UC,0x13e5ce
13e5be:  cmp r12,#0x0
13e5c0:  jmpr cc_SLT,0x13e5ce
13e5c2:  cmp r13,#0x0
13e5c4:  jmpr cc_SLT,0x13e5ce
13e5c6:  cmp r14,r13
13e5c8:  jmpr cc_SGE,0x13e5ce
13e5ca:  mov r14,#0x7fff
13e5ce:  mov r4,r14
13e5d0:  rets

;;;; lib_add_s16_sat_pos @ 13e5d2  callers: 12958e 127876 127c50 13094c
13e5d2:  mov r14,r12
13e5d4:  add r14,r13
13e5d6:  cmp r14,r13
13e5d8:  jmpr cc_SGE,0x13e5de
13e5da:  mov r14,#0x7fff
13e5de:  mov r4,r14
13e5e0:  rets

;;;; lib_add_u8_s8_sat @ 13e5e2  callers: 12d87a 129e84 12de7a 1324ec 12e084 13075c 12f738 139ba0 12ef34 12e90c
13e5e2:  mov r4,r12
13e5e4:  add r4,r13
13e5e6:  jb r13.0x7,0x13e5f4
13e5ea:  jnb r4.0x8,0x13e600
13e5ee:  movbz r4,0xff1e
13e5f2:  jmpr cc_UC,0x13e600
13e5f4:  jnb r4.0xf,0x13e5fe
13e5f8:  mov r4,0xff1c
13e5fc:  jmpr cc_UC,0x13e600
13e5fe:  movbz r4,RL4
13e600:  rets

;;;; lib_add_u8_sat @ 13e602  callers: 1250a6 12de7a 125ee2 12de3e 13ae66 128ae4 136ce0 13b164 1363d6 1205de 12ced8 1319a2 1345f6 12d90c 12d87a 129150 13a2b8 12ff16 13492a 13462e 126210 12d574 1333d2 12c4ec 126288 13ce20 13bc02 13b476 139ba0 128f94 13b6cc 137976 131af0 125bd0 1212c4 138b78 1322e8 12f292 13485e 126f76 121a90 1315ac 13c15e 13090a 121e62 13597c 12e90c 12e0e2 12b43e 13c530 12e35a 12baa0 13bd42 122066 13af90 133bc0 125a9a 12f738 126cf6 128baa 13573a 13ad82 13bec4
13e602:  mov r4,r12
13e604:  add r4,r13
13e606:  jnb r4.0x8,0x13e60e
13e60a:  movbz r4,0xff1e
13e60e:  rets

;;;; lib_add_u16_s16_sat @ 13e610  callers: 1393e8 139670 13a586 133e1e 12d160 136a60 12b13a 1308c2 131bb6 12dc66 12e2c0 13a2b8 1340f2 130b0e 131526 12d574 13094c 1333d2
13e610:  add r12,r13
13e612:  jnb 0xff10.0x1,0x13e626
13e616:  cmp r13,#0x8000
13e61a:  jmpr cc_C,0x13e620
13e61c:  mov r4,r12
13e61e:  rets
13e620:  mov r4,#0xffff
13e624:  rets
13e626:  cmp r13,#0x8000
13e62a:  jmpr cc_C,0x13e630
13e62c:  mov r4,#0x0
13e62e:  rets
13e630:  mov r4,r12
13e632:  rets

;;;; lib_add_u16_sat @ 13e634  callers: 1250a6 130bc4 136ce0 13b164 133d70 1393e8 1205de 12ced8 12dd8e 1319a2 136a60 13062a 1263aa 135c52 126c80 130d80 130026 12b380 130ca6 12d574 12e90c 13094c 1333d2 128452 139670 133d2c 138f5a 12d160 139ba0 12ef34 126988 135af0 12db0c 132bec 131bb6 12e2c0 131af0 13105c 126c34 130b0e 1395ec 12a546 126948 12f292
13e634:  add r12,r13
13e636:  jnb 0xff10.0x1,0x13e640
13e63a:  mov r4,#0xffff
13e63e:  rets
13e640:  mov r4,r12
13e642:  rets

;;;; lib_add_s32_sat @ 13e644  callers: 120b60 1304ae
13e644:  add r12,r14
13e646:  addc r13,r15
13e648:  jmpr cc_V,0x13e650
13e64a:  mov r5,r13
13e64c:  mov r4,r12
13e64e:  jmpr cc_UC,0x13e664
13e650:  jmpr cc_NN,0x13e65c
13e652:  mov r5,#0x7fff
13e656:  mov r4,0xff1e
13e65a:  jmpr cc_UC,0x13e664
13e65c:  mov r5,#0x8000
13e660:  mov r4,0xff1c
13e664:  rets

;;;; lib_sub_s8_offset_sat @ 13e666  callers: 129e84 1324ec
13e666:  mov r4,r12
13e668:  addb RL4,#0x80
13e66c:  mov r5,r13
13e66e:  subb RL4,RL5
13e670:  mov r14,r4
13e672:  jnb 0xff10.0x1,0x13e67c
13e676:  mov r14,#0x80
13e67a:  jmpr cc_UC,0x13e684
13e67c:  mov r4,r14
13e67e:  subb RL4,#0x80
13e682:  mov r14,r4
13e684:  mov r4,r14
13e686:  rets

;;;; lib_sub_u8_to_s8_sat @ 13e688  callers: 12d87a 1324ec 12e084 139ba0 12ef34 12b8b4
13e688:  mov r4,r12
13e68a:  mov r5,r13
13e68c:  subb RL4,RL5
13e68e:  mov r14,r4
13e690:  mov r4,r13
13e692:  mov r5,r12
13e694:  cmpb RL5,RL4
13e696:  jmpr cc_ULE,0x13e6a8
13e698:  mov r4,r14
13e69a:  cmpb RL4,#0x0
13e69c:  jmpr cc_SLE,0x13e6a2
13e69e:  mov r4,r14
13e6a0:  rets
13e6a2:  movb RL4,#0x7f
13e6a6:  rets
13e6a8:  mov r4,r14
13e6aa:  cmpb RL4,#0x0
13e6ac:  jmpr cc_SGT,0x13e6b2
13e6ae:  mov r4,r14
13e6b0:  rets
13e6b2:  movb RL4,#0x80
13e6b6:  rets

;;;; lib_sub_offset16_sat @ 13e6b8  callers: 12958e 127876 127c50
13e6b8:  mov r14,#0x8000
13e6bc:  add r14,r12
13e6be:  sub r14,r13
13e6c0:  jnb 0xff10.0x1,0x13e6ca
13e6c4:  mov r14,#0x8000
13e6c8:  jmpr cc_UC,0x13e6ce
13e6ca:  sub r14,#0x8000
13e6ce:  mov r4,r14
13e6d0:  rets

;;;; lib_sub_u16_to_s16_sat @ 13e6d2  callers: 128452 12dc66 12bf68 127876 12d7a2 131526 12e90c 1322e8 128f94
13e6d2:  mov r14,r12
13e6d4:  sub r14,r13
13e6d6:  cmp r12,r13
13e6d8:  jmpr cc_C,0x13e6e4
13e6da:  cmp r14,#0x0
13e6dc:  jmpr cc_SGE,0x13e6ec
13e6de:  mov r14,#0x7fff
13e6e2:  jmpr cc_UC,0x13e6ec
13e6e4:  cmp r14,#0x0
13e6e6:  jmpr cc_SLE,0x13e6ec
13e6e8:  mov r14,#0x8000
13e6ec:  mov r4,r14
13e6ee:  rets

;;;; lib_absdiff_u8 @ 13e6f0  callers: 1365e6 13b164 13bd42 13b4b8 13bc02 1369aa 12c434 13af90 126988 12b6b2 133bc0 13691a 125bd0 126cf6 130b0e 13597c 1212c4 133ae6 13573a 12fbf8 12e90c 1333d2 13bec4
13e6f0:  mov r4,r13
13e6f2:  mov r5,r12
13e6f4:  cmpb RL5,RL4
13e6f6:  jmpr cc_ULE,0x13e704
13e6f8:  mov r4,r12
13e6fa:  movbz r4,RL4
13e6fc:  mov r5,r13
13e6fe:  movbz r5,RL5
13e700:  sub r4,r5
13e702:  rets
13e704:  mov r4,r13
13e706:  movbz r4,RL4
13e708:  mov r5,r12
13e70a:  movbz r5,RL5
13e70c:  sub r4,r5
13e70e:  rets

;;;; lib_sub_u8_floor0 @ 13e710  callers: 1250a6 125ee2 12de3e 13ae66 136ce0 1353f6 1205de 1319a2 12e5dc 1263aa 129150 12ff16 12d574 13b560 1333d2 12c4ec 133fb0 13c03e 12cb7e 13b6cc 131bb6 12e2c0 13749e 125bd0 12bdf4 1212c4 12f292 12aca4 121a90 1315ac 1378a2 130026 13597c 12e6b2 1262bc 12e35a 12baa0 13bd42 120926 138f5a 13af90 126988 12e72e 13b486 133bc0 126cf6 1397e4 13bec4 135188
13e710:  mov r4,r13
13e712:  mov r5,r12
13e714:  cmpb RL5,RL4
13e716:  jmpr cc_C,0x13e724
13e718:  mov r4,r13
13e71a:  mov r5,r12
13e71c:  subb RL5,RL4
13e71e:  mov r12,r5
13e720:  mov r4,r12
13e722:  rets
13e724:  movb RL4,#0x0
13e726:  rets

;;;; lib_absdiff_u16 @ 13e728  callers: 1365e6 135452 132042 13a586 13c328 120926 12d7a2 12d160 12db0c 12ddee 12dc66 13a82c 13a2b8 126c34 130ca6 13094c 135188
13e728:  cmp r12,r13
13e72a:  jmpr cc_ULE,0x13e732
13e72c:  mov r4,r12
13e72e:  sub r4,r13
13e730:  rets
13e732:  mov r4,r13
13e734:  sub r4,r12
13e736:  rets

;;;; lib_sub_u16_floor0 @ 13e738  callers: 130bc4 13aa00 133d70 1393e8 1200a8 1205de 12ced8 13a586 13b730 127132 120cca 1305d0 135c52 138bf4 126c80 1392ee 120290 130ca6 12aa50 12d574 12e90c 1333d2 120b60 128452 126b1a 133d2c 12d160 139526 126988 12db0c 1273f6 126cf6 138cd6 1330be 126c34 12bdf4 12a546
13e738:  sub r12,r13
13e73a:  jnb 0xff10.0x1,0x13e742
13e73e:  mov r4,#0x0
13e740:  rets
13e742:  mov r4,r12
13e744:  rets

;;;; lib_sub_s16_sat @ 13e746  callers: 1273f6 1365e6 125e8c 125bd0 127132
13e746:  mov r4,r12
13e748:  sub r4,r13
13e74a:  cmp r12,r13
13e74c:  jmpr cc_SLT,0x13e758
13e74e:  cmp r4,#0x0
13e750:  jmpr cc_SGE,0x13e760
13e752:  mov r4,#0x7fff
13e756:  rets
13e758:  cmp r4,#0x0
13e75a:  jmpr cc_SLE,0x13e760
13e75c:  mov r4,#0x8000
13e760:  rets

;;;; lib_ret_stub @ 13e762  callers: 
13e762:  rets

;;;; lib_mul_s16_u16_sat @ 13e764  callers: 12f9d8 132414 12d7a2 12fbf8 129500 12e90c 1322e8
13e764:  cmp r12,#0x0
13e766:  jmpr cc_SGE,0x13e790
13e768:  mov r4,r12
13e76a:  neg r4
13e76c:  mulu r4,r13
13e76e:  mov r4,0xfe0e
13e772:  mov r4,0xfe0e
13e776:  cmp r4,#0x8000
13e77a:  jmpr cc_UGT,0x13e78a
13e77c:  mov r4,0xfe0c
13e780:  jmpr cc_NE,0x13e78a
13e782:  mov r4,0xfe0e
13e786:  neg r4
13e788:  rets
13e78a:  mov r4,#0x8000
13e78e:  rets
13e790:  mov r4,r13
13e792:  mulu r4,r12
13e794:  mov r4,0xfe0e
13e798:  mov r4,0xfe0e
13e79c:  cmp r4,#0x7fff
13e7a0:  jmpr cc_UGT,0x13e7ae
13e7a2:  mov r4,0xfe0c
13e7a6:  jmpr cc_NE,0x13e7ae
13e7a8:  mov r4,0xfe0e
13e7ac:  rets
13e7ae:  mov r4,#0x7fff
13e7b2:  rets

;;;; lib_mul_s16_u16_hi @ 13e7b4  callers: 12dc66 1365e6 127876 131526 121610 127c50
13e7b4:  cmp r12,#0x0
13e7b6:  jmpr cc_SGE,0x13e7c4
13e7b8:  neg r12
13e7ba:  mulu r12,r13
13e7bc:  mov r4,0xfe0c
13e7c0:  neg r4
13e7c2:  rets
13e7c4:  mulu r13,r12
13e7c6:  mov r4,0xfe0c
13e7ca:  rets

;;;; lib_ret_stub_13e7cc @ 13e7cc  callers: 
13e7cc:  rets

;;;; lib_mul_u16_q8_sat @ 13e7ce  callers: 13a586
13e7ce:  mov r4,r12
13e7d0:  mulu r4,r13
13e7d2:  mov r4,0xfe0e
13e7d6:  mov r4,0xfe0c
13e7da:  cmp r4,#0x80
13e7de:  jmpr cc_NC,0x13e7f0
13e7e0:  mov r4,0xfe0c
13e7e4:  shl r4,#0x8
13e7e6:  mov r5,0xfe0e
13e7ea:  shr r5,#0x8
13e7ec:  add r4,r5
13e7ee:  rets
13e7f0:  mov r4,#0x7fff
13e7f4:  rets

;;;; lib_mul_u8_q8 @ 13e7f6  callers: 125bd0 139ba0 13b6cc
13e7f6:  mov r4,r12
13e7f8:  movbz r4,RL4
13e7fa:  mov r5,r13
13e7fc:  movbz r5,RL5
13e7fe:  mul r4,r5
13e800:  mov r4,0xfe0e
13e804:  mov r4,0xfe0e
13e808:  shr r4,#0x8
13e80a:  rets

;;;; lib_mul_u8_q7_sat @ 13e80c  callers: 129150 1392ee
13e80c:  mov r4,r12
13e80e:  movbz r4,RL4
13e810:  mov r5,r13
13e812:  movbz r5,RL5
13e814:  mulu r4,r5
13e816:  mov r4,0xfe0e
13e81a:  mov r4,0xfe0e
13e81e:  cmp r4,#0x8000
13e822:  jmpr cc_NC,0x13e82c
13e824:  mov r4,0xfe0e
13e828:  shr r4,#0x7
13e82a:  rets
13e82c:  movb RL4,#0xff
13e830:  rets

;;;; lib_mul_u16_hi @ 13e832  callers: 131bb6 139ba0 121610
13e832:  mulu r12,r13
13e834:  mov r4,0xfe0c
13e838:  rets

;;;; lib_mul_u16_q12_sat @ 13e83a  callers: 128452 131bb6 127876 126c34 13b730
13e83a:  mulu r12,r13
13e83c:  mov r13,#0x1000
13e840:  divlu r13
13e842:  jmpr cc_NV,0x13e848
13e844:  mov 0xfe0e,0xff1e
13e848:  mov r4,0xfe0e
13e84c:  rets

;;;; lib_mul_u16_q15_sat @ 13e84e  callers: 1392ee 1393e8 131f8a
13e84e:  mov r4,r12
13e850:  mulu r4,r13
13e852:  mov r4,0xfe0e
13e856:  mov r4,0xfe0c
13e85a:  cmp r4,#0x8000
13e85e:  jmpr cc_NC,0x13e870
13e860:  mov r4,0xfe0c
13e864:  shl r4,#0x1
13e866:  mov r5,0xfe0e
13e86a:  shr r5,#0xf
13e86c:  add r4,r5
13e86e:  rets
13e870:  mov r4,#0xffff
13e874:  rets

;;;; lib_mul_u16_q8_sat16 @ 13e876  callers: 128452 13ad2a 13aa00 1393e8 139670 13a586 139ba0 12d87a 131bb6 12bf68 130026 12d574 12e90c 12e0e2 1322e8
13e876:  mulu r12,r13
13e878:  mov r13,#0x100
13e87c:  divlu r13
13e87e:  jmpr cc_NV,0x13e884
13e880:  mov 0xfe0e,0xff1e
13e884:  mov r4,0xfe0e
13e888:  rets

;;;; lib_mul_u32_u16_sat @ 13e88a  callers: 12b298
13e88a:  mulu r13,r14
13e88c:  cmp 0xfe0c,#0x0
13e890:  jmpr cc_NE,0x13e8a4
13e892:  mov r5,0xfe0e
13e896:  mulu r12,r14
13e898:  add r5,0xfe0c
13e89c:  jmpr cc_C,0x13e8a4
13e89e:  mov r4,0xfe0e
13e8a2:  jmpr cc_UC,0x13e8ac
13e8a4:  mov r5,0xff1e
13e8a8:  mov r4,0xff1e
13e8ac:  rets

;;;; lib_mul_u16_q14_sat @ 13e8ae  callers: 13062a
13e8ae:  mov r4,r12
13e8b0:  mulu r4,r13
13e8b2:  mov r4,0xfe0e
13e8b6:  mov r4,0xfe0c
13e8ba:  cmp r4,#0x4000
13e8be:  jmpr cc_NC,0x13e8d0
13e8c0:  mov r4,0xfe0c
13e8c4:  shl r4,#0x2
13e8c6:  mov r5,0xfe0e
13e8ca:  shr r5,#0xe
13e8cc:  add r4,r5
13e8ce:  rets
13e8d0:  mov r4,#0xffff
13e8d4:  rets

;;;; lib_mul_s16_q14_sat @ 13e8d6  callers: 139ba0
13e8d6:  mov r14,#0x4000
13e8da:  cmp r12,#0x0
13e8dc:  jmpr cc_SGE,0x13e8fc
13e8de:  mov r4,r12
13e8e0:  neg r4
13e8e2:  mulu r4,r13
13e8e4:  divlu r14
13e8e6:  jmpr cc_V,0x13e8f6
13e8e8:  mov r4,0xfe0e
13e8ec:  cmp r4,#0x8000
13e8f0:  jmpr cc_NC,0x13e8f6
13e8f2:  neg r4
13e8f4:  rets
13e8f6:  mov r4,#0x8000
13e8fa:  rets
13e8fc:  mov r4,r13
13e8fe:  mulu r4,r12
13e900:  divlu r14
13e902:  jmpr cc_V,0x13e910
13e904:  mov r4,0xfe0e
13e908:  cmp r4,#0x7fff
13e90c:  jmpr cc_NC,0x13e910
13e90e:  rets
13e910:  mov r4,#0x7fff
13e914:  rets

;;;; lib_ret_stub_13e916 @ 13e916  callers: 
13e916:  rets

;;;; lib_div_u16_q8 @ 13e918  callers: 136518 135c52 13b84e 13c03e 126f76 13b818
13e918:  mov 0xfe0c,r12
13e91c:  mov 0xfe0e,0xff1c
13e920:  divlu r13
13e922:  jmpr cc_NV,0x13e928
13e924:  mov 0xfe0e,0xff1e
13e928:  mov r4,0xfe0e
13e92c:  shr r4,#0x8
13e92e:  rets

;;;; lib_div_u32_u16_sat @ 13e930  callers: 126cda 127876 13c328 13ba68 127c50 124488 120cca 135af0 12d90c
13e930:  mov 0xfe0e,r12
13e934:  mov 0xfe0c,r13
13e938:  divlu r14
13e93a:  jmpr cc_NV,0x13e942
13e93c:  mov r4,0xff1e
13e940:  jmpr cc_UC,0x13e946
13e942:  mov r4,0xfe0e
13e946:  rets

;;;; lib_muldiv_u16_sat @ 13e948  callers: 1263aa 13c530 126b1a 133dee 1393e8 126cf6 12e90c
13e948:  mulu r12,r13
13e94a:  divlu r14
13e94c:  jmpr cc_NV,0x13e954
13e94e:  mov r4,0xff1e
13e952:  jmpr cc_UC,0x13e958
13e954:  mov r4,0xfe0e
13e958:  rets

;;;; lib_clamp_s16 @ 13e95a  callers: 12dc66 12bf68 12d7a2 121610
13e95a:  cmp r12,r14
13e95c:  jmpr cc_SLE,0x13e962
13e95e:  mov r4,r14
13e960:  rets
13e962:  cmp r12,r13
13e964:  jmpr cc_SGE,0x13e96a
13e966:  mov r4,r13
13e968:  rets
13e96a:  mov r4,r12
13e96c:  rets

;;;; lib_clamp_u8 @ 13e96e  callers: 13a2b8 139ba0 12e90c
13e96e:  mov r4,r14
13e970:  mov r5,r12
13e972:  cmpb RL5,RL4
13e974:  jmpr cc_ULE,0x13e97a
13e976:  mov r4,r14
13e978:  rets
13e97a:  mov r4,r13
13e97c:  mov r5,r12
13e97e:  cmpb RL5,RL4
13e980:  jmpr cc_NC,0x13e986
13e982:  mov r4,r13
13e984:  rets
13e986:  mov r4,r12
13e988:  rets

;;;; lib_clamp_u16 @ 13e98a  callers: 12dc66 130026 12d160 126988
13e98a:  cmp r12,r14
13e98c:  jmpr cc_ULE,0x13e992
13e98e:  mov r4,r14
13e990:  rets
13e992:  cmp r12,r13
13e994:  jmpr cc_NC,0x13e99a
13e996:  mov r4,r13
13e998:  rets
13e99a:  mov r4,r12
13e99c:  rets

;;;; lib_lerp_u16 @ 13e99e  callers: 139b3e 13b164 1315ac 12949a 13c328 13b698 13b730 1378a2 12bf68 1340f2 134096 1377ee 12e90c 13412c 13799c 133fb0 13215e 133e1e 138f5a 12d160 131e9e 12db0c 129418 131bb6 12b298 12f738 126cf6 12bdf4 1322e8 1340c4
13e99e:  sub r13,r12
13e9a0:  jmpr cc_C,0x13e9ac
13e9a2:  mulu r14,r13
13e9a4:  add r12,0xfe0c
13e9a8:  mov r4,r12
13e9aa:  jmpr cc_UC,0x13e9b6
13e9ac:  neg r13
13e9ae:  mulu r14,r13
13e9b0:  sub r12,0xfe0c
13e9b4:  mov r4,r12
13e9b6:  rets

;;;; lib_limit_u8 @ 13e9b8  callers: 13c530 13a82c 12bf68 126cda 12bdf4 124f5e 124fa8 136a60 12aa50 126988 1333d2
13e9b8:  cmp r12,#0xff
13e9bc:  jmpr cc_ULE,0x13e9c4
13e9be:  mov r4,#0xff
13e9c2:  rets
13e9c4:  mov r4,r12
13e9c6:  rets

;;;; lib_ret_stub_13e9c8 @ 13e9c8  callers: 
13e9c8:  rets

;;;; lib_shr_u32_sat16 @ 13e9ca  callers: 12b298
13e9ca:  mov r4,r12
13e9cc:  shr r4,r14
13e9ce:  mov r12,r13
13e9d0:  shr r12,r14
13e9d2:  cmp r12,#0x0
13e9d4:  jmpr cc_EQ,0x13e9dc
13e9d6:  mov r4,0xff1e
13e9da:  jmpr cc_UC,0x13e9e6
13e9dc:  sub r14,#0x10
13e9e0:  neg r14
13e9e2:  shl r13,r14
13e9e4:  or r4,r13
13e9e6:  rets

;;;; lib_shl3_s16_sat @ 13e9e8  callers: 127876
13e9e8:  cmp r12,#0xf000
13e9ec:  jmpr cc_SGE,0x13e9f4
13e9ee:  mov r4,#0x8000
13e9f2:  rets
13e9f4:  cmp r12,#0x1000
13e9f8:  jmpr cc_SLE,0x13ea00
13e9fa:  mov r4,#0x7fff
13e9fe:  rets
13ea00:  shl r12,#0x3
13ea02:  mov r4,r12
13ea04:  rets
