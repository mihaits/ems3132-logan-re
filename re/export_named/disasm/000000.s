
;;;; isr_vec2a_asc0_tx @ 0000a8  callers: 00323e
0000a8:  jmps 0x0035aa

;;;; isr_vec2b_asc0_rx @ 0000ac  callers: 00323e
0000ac:  jmps 0x003406

;;;; isr_vec48_trap_cc19_init @ 000120  callers: 118e06
000120:  jmps 0x110330

;;;; isr_vec5f_trap_sync_reset @ 00017c  callers: 117a1e
00017c:  jmps 0x11038c

;;;; isr_vec60_trap_cc22_seq_start @ 000180  callers: 118778
000180:  jmps 0x110390

;;;; isr_vec61_trap_asc0_bank_clear @ 000184  callers: 001e0c
000184:  jmps 0x003672

;;;; isr_vec62_trap_spi_diag_debounce @ 000188  callers: 118724
000188:  jmps 0x110398

;;;; isr_vec63_trap_knock_init @ 00018c  callers: 1135a6
00018c:  jmps 0x11039c

;;;; isr_vec64_trap_fatal_reset @ 000190  callers: 13dfe2 13dfda 13dfde 11698c
000190:  jmps 0x1103a0

;;;; isr_vec66_trap_fatal_reset @ 000198  callers: 1164ec 1136e8
000198:  jmps 0x1103a8

;;;; isr_vec7d_trap_inj_init @ 0001f4  callers: 117eac 113578
0001f4:  jmps 0x110404

;;;; isr_vec7e_trap_ign_sync_init @ 0001f8  callers: 113d0e 1135a6 117d74
0001f8:  jmps 0x110408

;;;; isr_vec7f_trap_1ms_ign @ 0001fc  callers: 11614c
0001fc:  jmps 0x11040c

;;;; boot_export_table @ 000200  callers: 
000200:  add 0xffc4,#0x323e
000204:  add r0,r0
000206:  addc r2,r8
000208:  add r0,r0
00020a:  jmpi cc_EQ,[r6]
00020c:  add r0,r0

;;;; kwp_command_table @ 00027a  callers: 

;;;; kwp_service_dispatch_map @ 00036a  callers: 

;;;; asc0_rx_state_table @ 0003ba  callers: 

;;;; asc0_tx_state_table @ 0003c8  callers: 

;;;; kwp_session_start_hook @ 000400  callers: 001e0c
000400:  calls 0x00048a
000404:  jb 0xfd06.0x4,0x000414
000408:  mov r4,0x4472
00040c:  mov r5,0x4474
000410:  calls 0x0033dc
000414:  rets

;;;; kwp_dispatch_request @ 000416  callers: 001e0c
000416:  calls 0x0004b8
00041a:  cmpb RL4,#0x0
00041c:  jmpr cc_NE,0x000438
00041e:  jnb 0xfd06.0x4,0x00042c
000422:  mov r12,#0x11
000426:  calls 0x00046c
00042a:  rets
00042c:  mov r4,0x4476
000430:  mov r5,0x4478
000434:  calls 0x0033dc
000438:  rets

;;;; kwp_session_end_hook @ 00043a  callers: 00244a
00043a:  jb 0xfd06.0x4,0x00044c
00043e:  mov r4,0x447a
000442:  mov r5,0x447c
000446:  calls 0x0033dc
00044a:  rets
00044c:  calls 0x0005ee
000450:  rets

;;;; kwp_post_response_hook @ 000452  callers: 001e0c
000452:  bclr 0xfd06.0x9
000454:  jnb 0xfd06.0x4,0x00045e
000458:  calls 0x000624
00045c:  rets
00045e:  mov r4,0x447e
000462:  mov r5,0x4480
000466:  calls 0x0033dc
00046a:  rets

;;;; kwp_send_neg_resp @ 00046c  callers: 0009b0 000d6a 000b02 00135e 0010ca 001258 000e06 000bf8 000fca 000eda 000416 000502 00089c 00115c 000cd4
00046c:  movb RL4,0xfc1d
000470:  movb 0xfc1e,RL4
000474:  movb RL4,#0x7f
000478:  movb 0xfc1d,RL4
00047c:  mov r4,r12
00047e:  movb 0xfc1f,RL4
000482:  movb RL4,#0x3
000484:  movb 0xfc5c,RL4
000488:  rets

;;;; boot_session_reset @ 00048a  callers: 000400
00048a:  bclr 0xfd0a.0x0
00048c:  bclr 0xfd0a.0x1
00048e:  bclr 0xfd0a.0x2
000490:  bclr 0xfd0a.0x3
000492:  bclr 0xfd0a.0x4
000494:  bclr 0xfd0a.0x5
000496:  bclr 0xfd0a.0x8
000498:  movb 0xfcb0,0xff1c
00049c:  movb 0xfcb1,0xff1c
0004a0:  mov 0xfcb2,0xff1c
0004a4:  movb RL4,0xbff0
0004a8:  cmpb RL4,#0xff
0004ac:  jmpr cc_EQ,0x0004b6
0004ae:  mov r4,#0x4e2
0004b2:  mov 0xfca6,r4
0004b6:  rets

;;;; kwp_boot_service_dispatch @ 0004b8  callers: 000416
0004b8:  mov [-r0],r9
0004ba:  mov [-r0],r8
0004bc:  mov [-r0],r7
0004be:  mov [-r0],r6
0004c0:  sub r0,#0x6
0004c2:  mov r4,#0x36a
0004c6:  mov r5,#0x0
0004ca:  mov [r0+#0x2],r4
0004ce:  mov [r0+#0x4],r5
0004d2:  movb RL6,#0x0
0004d4:  bclr r9.0x0
0004d6:  jmpr cc_UC,0x00051c
0004d8:  mov r4,[r0+#0x2]
0004dc:  mov r5,[r0+#0x4]
0004e0:  exts r5, #0x1
0004e2:  movb RL3,[r4]
0004e4:  cmpb RL3,0xfc1d
0004e8:  jmpr cc_NE,0x000506
0004ea:  add r4,#0x2
0004ec:  addc r5,#0x0
0004ee:  calls 0x0033e2
0004f2:  mov 0xfe00,#0x42
0004f6:  mov r7,r10
0004f8:  mov r8,r11
0004fa:  shl r8,#0xe
0004fc:  or r7,r8
0004fe:  mov r8,r11
000500:  shr r8,#0x2

;;;; kwp_boot_service_dispatch_frag502 @ 000502  callers: 
000502:  bset r9.0x0
000504:  jmpr cc_UC,0x00051c
000506:  addb RL6,#0x1
000508:  mov r4,[r0+#0x2]
00050c:  mov r5,[r0+#0x4]
000510:  add r4,#0x6
000512:  addc r5,#0x0
000514:  mov [r0+#0x2],r4
000518:  mov [r0+#0x4],r5
00051c:  cmpb RL6,#0x8
000520:  jmpr cc_NC,0x000526
000522:  jnb r9.0x0,0x0004d8
000526:  jnb r9.0x0,0x0005d0
00052a:  movb RL6,#0x0
00052c:  bclr r9.0x0
00052e:  bclr r9.0x1
000530:  jmpr cc_UC,0x0005b0
000532:  mov r4,r7
000534:  mov r5,r8
000536:  add r4,#0x1
000538:  addc r5,#0x0
00053a:  exts r5, #0x1
00053c:  movb RL3,[r4]
00053e:  movb [r0],RL3
000540:  andb RL3,#0x2
000542:  jmpr cc_NE,0x00054e
000544:  exts r8, #0x1
000546:  movb RL4,[r7]
000548:  cmpb RL4,0xfc1e
00054c:  jmpr cc_NE,0x0005aa
00054e:  bset r9.0x0
000550:  jb 0xfd06.0x4,0x00055a
000554:  movb RL4,[r0]
000556:  andb RL4,#0x1
000558:  jmpr cc_NE,0x00059e
00055a:  jb 0xfd06.0x4,0x000564
00055e:  movb RL4,[r0]
000560:  andb RL4,#0x4
000562:  jmpr cc_NE,0x00059a
000564:  movb RL4,[r0]
000566:  andb RL4,#0x8
00056a:  jmpr cc_NE,0x00057e
00056c:  mov r4,r7
00056e:  mov r5,r8
000570:  add r4,#0x2
000572:  addc r5,#0x0
000574:  exts r5, #0x1
000576:  movb RL3,[r4]
000578:  cmpb RL3,0xfc5c
00057c:  jmpr cc_NE,0x00058e
00057e:  mov r4,r7
000580:  mov r5,r8
000582:  add r4,#0x4
000584:  addc r5,#0x0
000586:  exts r5, #0x1
000588:  mov r2,[r4]
00058a:  calli cc_UC,[r2]
00058c:  jmpr cc_UC,0x000596
00058e:  mov r12,#0x12
000592:  calls 0x00046c
000596:  bset r9.0x1
000598:  jmpr cc_UC,0x0005b0
00059a:  bclr r9.0x1
00059c:  jmpr cc_UC,0x0005b0
00059e:  mov r12,#0x11
0005a2:  calls 0x00046c
0005a6:  bset r9.0x1
0005a8:  jmpr cc_UC,0x0005b0
0005aa:  addb RL6,#0x1
0005ac:  add r7,#0x6
0005ae:  addc r8,#0x0
0005b0:  mov r4,[r0+#0x2]
0005b4:  mov r5,[r0+#0x4]
0005b8:  add r4,#0x1
0005ba:  addc r5,#0x0
0005bc:  exts r5, #0x1
0005be:  movb RL3,[r4]
0005c0:  cmpb RL6,RL3
0005c2:  jmpr cc_NC,0x0005c8
0005c4:  jnb r9.0x0,0x000532
0005c8:  movb RL4,#0x0
0005ca:  bmov r4.0x0,r9.0x1
0005ce:  jmpr cc_UC,0x0005e2
0005d0:  jnb 0xfd06.0x4,0x0005e0
0005d4:  mov r12,#0x11
0005d8:  calls 0x00046c
0005dc:  movb RL4,#0x1
0005de:  jmpr cc_UC,0x0005e2
0005e0:  movb RL4,#0x0
0005e2:  add r0,#0x6
0005e4:  mov r6,[r0+]
0005e6:  mov r7,[r0+]
0005e8:  mov r8,[r0+]
0005ea:  mov r9,[r0+]
0005ec:  rets

;;;; boot_session_end_wipe_reset @ 0005ee  callers: 00043a
0005ee:  mov [-r0],r9
0005f0:  jnb 0xfd06.0x4,0x000620
0005f4:  mov r9,#0xe7a0
0005f8:  jmpr cc_UC,0x000602
0005fa:  mov r4,#0x0
0005fc:  mov r5,r9
0005fe:  add r9,#0x2
000600:  mov [r5],r4
000602:  cmp r9,#0xe7be
000606:  jmpr cc_ULE,0x0005fa
000608:  mov r9,#0xfdfc
00060c:  jmpr cc_UC,0x000616
00060e:  mov r4,#0x0
000610:  mov r5,r9
000612:  add r9,#0x2
000614:  mov [r5],r4
000616:  cmp r9,#0xfdfe
00061a:  jmpr cc_ULE,0x00060e
00061c:  calls 0x0019ee
000620:  mov r9,[r0+]
000622:  rets

;;;; boot_post_response_action @ 000624  callers: 000452
000624:  mov r4,0xfcb2
000628:  cmp r4,#0x1
00062a:  jmpr cc_NE,0x000632
00062c:  calla cc_UC,0x001368
000630:  jmpr cc_UC,0x00064c
000632:  mov r4,0xfcb2
000636:  cmp r4,#0x3
000638:  jmpr cc_NE,0x000640
00063a:  calla cc_UC,0x0013ee
00063e:  jmpr cc_UC,0x00064c
000640:  mov r4,0xfcb2
000644:  cmp r4,#0x2
000646:  jmpr cc_NE,0x00064c
000648:  calla cc_UC,0x0013e8
00064c:  mov 0xfcb2,0xff1c
000650:  rets

;;;; boot_mem_check_result @ 000652  callers: 002810
000652:  mov [-r0],r9
000654:  mov [-r0],r6
000656:  movb RL6,0xfcb1
00065a:  mov r9,0xfc78
00065e:  cmpb RL6,#0x1
000660:  jmpr cc_NE,0x00069c
000662:  mov r4,#0x100
000666:  and r4,r9
000668:  jmpr cc_EQ,0x00067a
00066a:  mov r4,#0x20
00066e:  and r4,r9
000670:  jmpr cc_EQ,0x000676
000672:  mov r9,#0x4
000674:  jmpr cc_UC,0x000692
000676:  movb RL6,#0x8
000678:  jmpr cc_UC,0x000692
00067a:  mov r4,#0x8
00067c:  and r4,r9
00067e:  jmpr cc_EQ,0x000692
000680:  mov r4,#0x1
000682:  and r4,r9
000684:  jmpr cc_EQ,0x000690
000686:  jnb 0xfd0a.0x4,0x00068c
00068a:  bset 0xfd0a.0x5
00068c:  movb RL6,#0x2
00068e:  jmpr cc_UC,0x000692
000690:  movb RL6,#0x4
000692:  movb 0xfcb1,RL6
000696:  mov 0xfc78,r9
00069a:  jmpr cc_UC,0x0006c6
00069c:  movb RL4,#0xf0
0006a0:  cmpb RL4,0xbff2
0006a4:  jmpr cc_UGT,0x0006b4
0006a6:  movb RL4,0xbff2
0006aa:  cmpb RL4,#0xfe
0006ae:  jmpr cc_UGT,0x0006b4
0006b0:  mov r4,#0x1
0006b2:  jmpr cc_UC,0x0006b6
0006b4:  mov r4,#0x0
0006b6:  cmp r4,#0x0
0006b8:  jmpr cc_EQ,0x0006c6
0006ba:  mov r4,0x442e
0006be:  mov r5,0x4430
0006c2:  calls 0x0033dc
0006c6:  mov r6,[r0+]
0006c8:  mov r9,[r0+]
0006ca:  rets

;;;; crc16_ccitt @ 0006cc  callers: 001476 000fca 000eda 0010ca 00115c
0006cc:  mov [-r0],r7
0006ce:  mov [-r0],r6
0006d0:  mov r14,#0xffff
0006d4:  movb RL6,#0x0
0006d6:  jmpr cc_UC,0x000706
0006d8:  movbz r4,RL6
0006da:  mov r5,r12
0006dc:  add r5,r4
0006de:  movb RL4,[r5]
0006e0:  movbz r15,RL4
0006e2:  movb RL7,#0x0
0006e4:  mov r4,r14
0006e6:  xor r4,r15
0006e8:  and r4,#0x1
0006ea:  jmpr cc_EQ,0x0006f8
0006ec:  mov r4,r14
0006ee:  shr r4,#0x1
0006f0:  xor r4,#0x8408
0006f4:  mov r14,r4
0006f6:  jmpr cc_UC,0x0006fa
0006f8:  shr r14,#0x1
0006fa:  shr r15,#0x1
0006fc:  addb RL7,#0x1
0006fe:  cmpb RL7,#0x8
000702:  jmpr cc_C,0x0006e4
000704:  addb RL6,#0x1
000706:  mov r4,r13
000708:  cmpb RL6,RL4
00070a:  jmpr cc_C,0x0006d8
00070c:  mov r4,r14
00070e:  mov r6,[r0+]
000710:  mov r7,[r0+]
000712:  rets

;;;; boot_memcpy_far_to_near @ 000714  callers: 0009b0 000816 00089c
000714:  mov [-r0],r6
000716:  movb RL6,#0x0
000718:  jmpr cc_UC,0x000728
00071a:  exts r13, #0x1
00071c:  movb RL4,[r12]
00071e:  movb [r14],RL4
000720:  add r12,#0x1
000722:  addc r13,#0x0
000724:  add r14,#0x1
000726:  addb RL6,#0x1
000728:  mov r4,r15
00072a:  cmpb RL6,RL4
00072c:  jmpr cc_C,0x00071a
00072e:  mov r6,[r0+]
000730:  ret

;;;; boot_flash_write_byte @ 000732  callers: 0007e0 000bf8 001368 0007bc
000732:  mov [-r0],r14
000734:  mov [-r0],r13
000736:  mov [-r0],r12
000738:  mov r4,r14
00073a:  movb 0xfc27,RL4
00073e:  mov r12,[r0]
000740:  mov r13,[r0+#0x2]
000744:  mov r14,#0xfc27
000748:  mov r15,#0x1
00074a:  calla cc_UC,0x002e70
00074e:  add r0,#0x6
000750:  ret

;;;; boot_progrec_write_marker @ 000752  callers: 000fca
000752:  mov [-r0],r14
000754:  mov [-r0],r13
000756:  mov [-r0],r12
000758:  mov r4,r14
00075a:  movb 0xfc27,RL4
00075e:  mov r12,[r0]
000760:  mov r13,[r0+#0x2]
000764:  add r12,#0x2d
000768:  addc r13,#0x0
00076a:  mov r14,#0xfc27
00076e:  mov r15,#0x1
000770:  calla cc_UC,0x002e70
000774:  add r0,#0x6
000776:  ret

;;;; kwp_resp_74 @ 000778  callers: 000fca 0007bc 000eda 0010ca
000778:  movb RL4,#0x74
00077c:  movb 0xfc1d,RL4
000780:  mov r4,r12
000782:  movb 0xfc1e,RL4
000786:  movb RL4,#0x2
000788:  movb 0xfc5c,RL4
00078c:  ret

;;;; boot_progrec_last_index @ 00078e  callers: 000fca 00089c
00078e:  mov [-r0],r6
000790:  movb RL6,#0x0
000792:  jmpr cc_UC,0x00079c
000794:  addb RL6,#0x1
000796:  add r12,#0x30
00079a:  addc r13,#0x0
00079c:  movbz r4,RL6
00079e:  cmp r4,#0x7
0007a0:  jmpr cc_SGE,0x0007b6
0007a2:  mov r4,r12
0007a4:  mov r5,r13
0007a6:  add r4,#0x5d
0007aa:  addc r5,#0x0
0007ac:  exts r5, #0x1
0007ae:  movb RL3,[r4]
0007b0:  cmpb RL3,#0xff
0007b4:  jmpr cc_NE,0x000794
0007b6:  movb RL4,RL6
0007b8:  mov r6,[r0+]
0007ba:  ret

;;;; boot_mark_programmed @ 0007bc  callers: 000fca
0007bc:  mov [-r0],r12
0007be:  mov r12,#0xfff2
0007c2:  mov r13,#0x10
0007c6:  mov r14,#0xf0
0007ca:  callr 0x000732
0007cc:  bclr 0xfd0a.0x5
0007ce:  movb 0xfcd2,0xff1c
0007d2:  movb 0xfcd3,0xff1c
0007d6:  movb RL4,[r0]
0007d8:  movbz r12,RL4
0007da:  callr 0x000778
0007dc:  add r0,#0x2
0007de:  ret

;;;; boot_flash_erase_group @ 0007e0  callers: 001368
0007e0:  mov [-r0],r6
0007e2:  mov r6,r12
0007e4:  movbz r12,RL6
0007e6:  calla cc_UC,0x002c76
0007ea:  cmpb RL4,#0x0
0007ec:  jmpr cc_NE,0x000810
0007ee:  cmpb RL6,#0x0
0007f0:  jmpr cc_NE,0x0007fe
0007f2:  mov r12,#0xfff2
0007f6:  mov r13,#0x10
0007fa:  mov r14,#0x0
0007fc:  callr 0x000732
0007fe:  movbz r12,RL6
000800:  calla cc_UC,0x002d1a
000804:  cmpb RL4,#0x0
000806:  jmpr cc_EQ,0x00080c
000808:  movb RL4,#0x1
00080a:  jmpr cc_UC,0x000812
00080c:  movb RL4,#0x0
00080e:  jmpr cc_UC,0x000812
000810:  movb RL4,#0x1
000812:  mov r6,[r0+]
000814:  ret

;;;; kwp_rdlid80_ecu_ident @ 000816  callers: 
000816:  mov [-r0],r9
000818:  mov [-r0],r8
00081a:  mov [-r0],r6
00081c:  sub r0,#0x4
00081e:  mov r4,#0x3d74
000822:  mov r5,#0x0
000826:  mov [r0],r4
000828:  mov [r0+#0x2],r5
00082c:  mov r8,r4
00082e:  mov r9,r5
000830:  movb RL4,#0x61
000834:  movb 0xfc1d,RL4
000838:  movb RL4,#0x1a
00083c:  movb 0xfc5c,RL4
000840:  movb RL4,#0xf0
000844:  cmpb RL4,0xbff2
000848:  jmpr cc_UGT,0x000858
00084a:  movb RL4,0xbff2
00084e:  cmpb RL4,#0xfe
000852:  jmpr cc_UGT,0x000858
000854:  mov r4,#0x1
000856:  jmpr cc_UC,0x00085a
000858:  mov r4,#0x0
00085a:  cmp r4,#0x0
00085c:  jmpr cc_EQ,0x000880
00085e:  mov r4,0x4482
000862:  mov r5,0x4484
000866:  calls 0x0033dc
00086a:  mov r12,r8
00086c:  mov r13,r9
00086e:  add r12,#0x9
000872:  addc r13,#0x0
000874:  mov r14,#0xfc28
000878:  mov r15,#0x5
00087a:  calla cc_UC,0x000714
00087e:  jmpr cc_UC,0x000892
000880:  movb RL6,#0x0
000882:  movb RL4,#0x0
000884:  movbz r5,RL6
000886:  movb [r5+#0xfc1f],RL4
00088a:  addb RL6,#0x1
00088c:  cmpb RL6,#0x18
000890:  jmpr cc_C,0x000882
000892:  add r0,#0x4
000894:  mov r6,[r0+]
000896:  mov r8,[r0+]
000898:  mov r9,[r0+]
00089a:  ret

;;;; kwp_rdlid_prog_history @ 00089c  callers: 
00089c:  mov [-r0],r9
00089e:  mov [-r0],r8
0008a0:  mov [-r0],r7
0008a2:  mov [-r0],r6
0008a4:  sub r0,#0x6
0008a6:  bclr r9.0x0
0008a8:  mov r7,#0x3d74
0008ac:  mov r8,#0x0
0008b0:  movb RL6,0xfc1e
0008b4:  cmpb RL6,#0xf0
0008b8:  jmpr cc_NE,0x0008be
0008ba:  bset r9.0x0
0008bc:  jmpr cc_UC,0x000934
0008be:  cmpb RL6,#0xf1
0008c2:  jmpr cc_EQ,0x000934
0008c4:  mov r12,#0x3d74
0008c8:  mov r13,#0x0
0008cc:  calla cc_UC,0x00078e
0008d0:  movb [r0],RL4
0008d2:  mov r7,#0x3d74
0008d6:  mov r8,#0x0
0008da:  movbz r4,RL4
0008dc:  mov r5,r4
0008de:  shl r5,#0x2
0008e0:  sub r5,r4
0008e2:  shl r5,#0x4
0008e4:  add r7,r5
0008e6:  mov r4,r7
0008e8:  mov r5,r8
0008ea:  shl r5,#0xe
0008ec:  or r4,r5
0008ee:  mov r5,r8
0008f0:  shr r5,#0x2
0008f2:  mov r7,r4
0008f4:  mov r8,r5
0008f6:  movb RL4,RL6
0008f8:  negb RL4
0008fa:  subb RL4,#0x1
0008fc:  movbz r4,RL4
0008fe:  shr r4,#0x1
000900:  movb RL6,RL4
000902:  jnb 0xff10.0x1,0x000908
000906:  bset r9.0x0
000908:  movb RL4,[r0]
00090a:  jmpr cc_NE,0x000910
00090c:  cmpb RL6,#0x0
00090e:  jmpr cc_EQ,0x000920
000910:  movb RL4,[r0]
000912:  cmpb RL6,RL4
000914:  jmpr cc_ULE,0x000920
000916:  mov r12,#0x12
00091a:  calls 0x00046c
00091e:  jmpr cc_UC,0x0009a4
000920:  movbz r4,RL6
000922:  mov r5,r4
000924:  shl r5,#0x2
000926:  sub r5,r4
000928:  shl r5,#0x4
00092a:  mov r10,r5
00092c:  mov r11,r10
00092e:  ashr r11,#0xf
000930:  sub r7,r10
000932:  subc r8,r11
000934:  jb 0xfd06.0x4,0x000948
000938:  mov r4,0x449a
00093c:  mov r5,0x449c
000940:  calls 0x0033dc
000944:  cmpb RL4,#0x0
000946:  jmpr cc_EQ,0x00099c
000948:  jnb r9.0x0,0x00095e
00094c:  movb RL4,#0x18
000950:  movb 0xfc5c,RL4
000954:  mov [r0+#0x2],r7
000958:  mov [r0+#0x4],r8
00095c:  jmpr cc_UC,0x000978
00095e:  movb RL4,#0x18
000962:  movb 0xfc5c,RL4
000966:  mov r4,r7
000968:  mov r5,r8
00096a:  add r4,#0x18
00096e:  addc r5,#0x0
000970:  mov [r0+#0x2],r4
000974:  mov [r0+#0x4],r5
000978:  movb RL4,#0x61
00097c:  movb 0xfc1d,RL4
000980:  mov r12,[r0+#0x2]
000984:  mov r13,[r0+#0x4]
000988:  mov r14,#0xfc1f
00098c:  movbz r15,0xfc5c
000990:  calla cc_UC,0x000714
000994:  movb RL4,#0x2
000996:  addb 0xfc5c,RL4
00099a:  jmpr cc_UC,0x0009a4
00099c:  mov r12,#0x22
0009a0:  calls 0x00046c
0009a4:  add r0,#0x6
0009a6:  mov r6,[r0+]
0009a8:  mov r7,[r0+]
0009aa:  mov r8,[r0+]
0009ac:  mov r9,[r0+]
0009ae:  ret

;;;; kwp_rdlid_sw_ident @ 0009b0  callers: 
0009b0:  mov [-r0],r7
0009b2:  mov [-r0],r6
0009b4:  movb RL7,0xfc1e
0009b8:  jb 0xfd0a.0x8,0x0009c0
0009bc:  jmpa cc_UC,0x000af4
0009c0:  movb RL4,#0x61
0009c4:  movb 0xfc1d,RL4
0009c8:  cmpb RL7,#0x9a
0009cc:  jmpr cc_NE,0x000a14
0009ce:  mov r12,#0x3f00
0009d2:  mov r13,#0x0
0009d6:  mov r14,#0xfc1f
0009da:  mov r15,#0x10
0009de:  calla cc_UC,0x000714
0009e2:  mov r12,#0x3f10
0009e6:  mov r13,#0x0
0009ea:  mov r14,#0xfc2f
0009ee:  mov r15,#0x10
0009f2:  calla cc_UC,0x000714
0009f6:  mov r12,#0x3f98
0009fa:  mov r13,#0x0
0009fe:  mov r14,#0xfc3f
000a02:  mov r15,#0xe
000a04:  calla cc_UC,0x000714
000a08:  movb RL4,#0x30
000a0c:  movb 0xfc5c,RL4
000a10:  jmpa cc_UC,0x000afc
000a14:  cmpb RL7,#0x9b
000a18:  jmpr cc_NE,0x000a6c
000a1a:  mov r12,#0x3f20
000a1e:  mov r13,#0x0
000a22:  mov r14,#0xfc1f
000a26:  mov r15,#0x8
000a28:  calla cc_UC,0x000714
000a2c:  mov r12,#0x3f50
000a30:  mov r13,#0x0
000a34:  mov r14,#0xfc27
000a38:  mov r15,#0xc
000a3a:  calla cc_UC,0x000714
000a3e:  mov r12,#0x3f80
000a42:  mov r13,#0x0
000a46:  mov r14,#0xfc33
000a4a:  mov r15,#0xc
000a4c:  calla cc_UC,0x000714
000a50:  mov r12,#0x3f8c
000a54:  mov r13,#0x0
000a58:  mov r14,#0xfc3f
000a5c:  mov r15,#0xc
000a5e:  calla cc_UC,0x000714
000a62:  movb RL4,#0x2e
000a66:  movb 0xfc5c,RL4
000a6a:  jmpr cc_UC,0x000afc
000a6c:  mov r12,#0x3fa6
000a70:  mov r13,#0x0
000a74:  mov r14,#0xfc1f
000a78:  mov r15,#0xc
000a7a:  calla cc_UC,0x000714
000a7e:  mov r12,#0x3fda
000a82:  mov r13,#0x0
000a86:  mov r14,#0xfc2b
000a8a:  mov r15,#0xc
000a8c:  calla cc_UC,0x000714
000a90:  movb RL4,#0xf0
000a94:  cmpb RL4,0xbff2
000a98:  jmpr cc_UGT,0x000aa8
000a9a:  movb RL4,0xbff2
000a9e:  cmpb RL4,#0xfe
000aa2:  jmpr cc_UGT,0x000aa8
000aa4:  mov r4,#0x1
000aa6:  jmpr cc_UC,0x000aaa
000aa8:  mov r4,#0x0
000aaa:  cmp r4,#0x0
000aac:  jmpr cc_EQ,0x000ad4
000aae:  mov r12,#0x40
000ab2:  mov r13,#0x11
000ab6:  mov r14,#0xfc37
000aba:  mov r15,#0xc
000abc:  calla cc_UC,0x000714
000ac0:  mov r12,#0x804e
000ac4:  mov r13,#0x10
000ac8:  mov r14,#0xfc43
000acc:  mov r15,#0xc
000ace:  calla cc_UC,0x000714
000ad2:  jmpr cc_UC,0x000aea
000ad4:  movb RL6,#0x0
000ad6:  movb RL4,#0xff
000ada:  movbz r5,RL6
000adc:  movb [r5+#0xfc37],RL4
000ae0:  addb RL6,#0x1
000ae2:  movbz r4,RL6
000ae4:  cmp r4,#0x18
000ae8:  jmpr cc_SLT,0x000ad6
000aea:  movb RL4,#0x32
000aee:  movb 0xfc5c,RL4
000af2:  jmpr cc_UC,0x000afc
000af4:  mov r12,#0x22
000af8:  calls 0x00046c
000afc:  mov r6,[r0+]
000afe:  mov r7,[r0+]
000b00:  ret

;;;; kwp_security_request_seed @ 000b02  callers: 
000b02:  mov [-r0],r6
000b04:  sub r0,#0x6
000b06:  movb RL6,0xfc1e
000b0a:  jb 0xfdfe.0x0,0x000b12
000b0e:  jmpa cc_UC,0x000bea
000b12:  jb 0xfd0a.0x0,0x000bea
000b16:  mov r4,0xfca6
000b1a:  jmpr cc_NE,0x000bea
000b1c:  jb 0xfd06.0x4,0x000b4c
000b20:  cmpb RL6,#0x81
000b24:  jmpr cc_NE,0x000b36
000b26:  mov r4,0x44a2
000b2a:  mov r5,0x44a4
000b2e:  calls 0x0033dc
000b32:  cmpb RL4,#0x0
000b34:  jmpr cc_NE,0x000b4c
000b36:  cmpb RL6,#0xfd
000b3a:  jmpr cc_NE,0x000bea
000b3c:  mov r4,0x44ae
000b40:  mov r5,0x44b0
000b44:  calls 0x0033dc
000b48:  cmpb RL4,#0x0
000b4a:  jmpr cc_EQ,0x000bea
000b4c:  bset 0xfd0a.0x6
000b4e:  movb RL4,#0x20
000b52:  movb 0xfc19,RL4
000b56:  extp 0x0, #0x1
000b5a:  movb RL5,0x3da2
000b5e:  movb [r0+#0x5],RL5
000b62:  extp 0x0, #0x1
000b66:  movb RL3,0x3da3
000b6a:  movb [r0+#0x4],RL3
000b6e:  mov r12,[r0+#0x4]
000b72:  calls 0x0013f2
000b76:  mov [r0],r4
000b78:  mov [r0+#0x2],r5
000b7c:  cmpb RL6,#0x81
000b80:  jmpr cc_NE,0x000b94
000b82:  extp 0x0, #0x1
000b86:  mov r12,0x3d72
000b8a:  mov r13,[r0+#0x4]
000b8e:  calls 0x001476
000b92:  jmpr cc_UC,0x000b9e
000b94:  mov r12,[r0]
000b96:  mov r13,[r0+#0x2]
000b9a:  calls 0x001714
000b9e:  bset 0xfd0a.0x0
000ba0:  movb RL4,#0x6
000ba2:  movb 0xfc5c,RL4
000ba6:  movb RL4,#0x67
000baa:  movb 0xfc1d,RL4
000bae:  movb RL4,[r0+#0x3]
000bb2:  movb 0xfc1f,RL4
000bb6:  movb RL5,[r0+#0x2]
000bba:  movb 0xfc20,RL5
000bbe:  movb RL3,[r0+#0x1]
000bc2:  movb 0xfc21,RL3
000bc6:  movb 0xfc22,[r0]
000bca:  jb 0xfd06.0x4,0x000bf2
000bce:  bset 0xfd06.0x9
000bd0:  mov r4,#0x3
000bd2:  mov 0xfcb2,r4
000bd6:  mov r4,0x4486
000bda:  mov r5,0x4488
000bde:  calls 0x0033dc
000be2:  bset 0xfd06.0x8
000be4:  calla cc_UC,0x00323e
000be8:  jmpr cc_UC,0x000bf2
000bea:  mov r12,#0x22
000bee:  calls 0x00046c
000bf2:  add r0,#0x6
000bf4:  mov r6,[r0+]
000bf6:  ret

;;;; kwp_security_send_key @ 000bf8  callers: 
000bf8:  mov [-r0],r9
000bfa:  sub r0,#0x4
000bfc:  jnb 0xfd0a.0x0,0x000cc6
000c00:  mov r4,#0x4e2
000c04:  mov 0xfca6,r4
000c08:  movb RL4,0xfc1f
000c0c:  movb [r0+#0x3],RL4
000c10:  movb RL5,0xfc20
000c14:  movb [r0+#0x2],RL5
000c18:  movb RL3,0xfc21
000c1c:  movb [r0+#0x1],RL3
000c20:  movb [r0],0xfc22
000c24:  movb RL2,0xfc1e
000c28:  cmpb RL2,#0x82
000c2c:  jmpr cc_NE,0x000c44
000c2e:  mov r12,[r0]
000c30:  mov r13,[r0+#0x2]
000c34:  calls 0x001534
000c38:  cmpb RL4,#0x0
000c3a:  bmovn 0xff10.0x6,0xff10.0x3
000c3e:  bmov r9.0x0,0xff10.0x6
000c42:  jmpr cc_UC,0x000c58
000c44:  mov r12,[r0]
000c46:  mov r13,[r0+#0x2]
000c4a:  calls 0x0018a0
000c4e:  cmpb RL4,#0x0
000c50:  bmovn 0xff10.0x6,0xff10.0x3
000c54:  bmov r9.0x0,0xff10.0x6
000c58:  jb r9.0x0,0x000c74
000c5c:  movb RL4,0xfc1e
000c60:  cmpb RL4,#0x82
000c64:  jmpr cc_NE,0x000c94
000c66:  extp 0x0, #0x1
000c6a:  mov r4,0x3d72
000c6e:  cmp r4,#0xffff
000c72:  jmpr cc_NE,0x000c94
000c74:  movb RL4,0xfc1e
000c78:  cmpb RL4,#0x82
000c7c:  jmpr cc_NE,0x000c82
000c7e:  bset 0xfd0a.0x1
000c80:  jmpr cc_UC,0x000c84
000c82:  bset 0xfd0a.0x8
000c84:  movb RL4,#0x2
000c86:  movb 0xfc5c,RL4
000c8a:  movb RL4,#0x67
000c8e:  movb 0xfc1d,RL4
000c92:  jmpr cc_UC,0x000cce
000c94:  movb RL4,#0xf0
000c98:  movb 0xfcd2,RL4
000c9c:  movb RL5,#0x5a
000ca0:  movb 0xfcd3,RL5
000ca4:  mov r12,#0xfff0
000ca8:  mov r13,#0x10
000cac:  mov r14,#0x0
000cae:  calla cc_UC,0x000732
000cb2:  movb 0xfcd2,0xff1c
000cb6:  movb 0xfcd3,0xff1c
000cba:  bclr 0xfd0a.0x0
000cbc:  mov r12,#0x35
000cc0:  calls 0x00046c
000cc4:  jmpr cc_UC,0x000cce
000cc6:  mov r12,#0x22
000cca:  calls 0x00046c
000cce:  add r0,#0x4
000cd0:  mov r9,[r0+]
000cd2:  ret

;;;; kwp_routine81_flash_erase @ 000cd4  callers: 
000cd4:  mov [-r0],r6
000cd6:  movb RL6,0xfc1f
000cda:  cmpb RL6,#0x81
000cde:  jmpr cc_EQ,0x000ce6
000ce0:  cmpb RL6,#0x82
000ce4:  jmpr cc_NE,0x000d30
000ce6:  movb RL4,0xfc5c
000cea:  cmpb RL4,#0x5
000cec:  jmpr cc_NE,0x000d26
000cee:  jnb 0xfd0a.0x1,0x000d1c
000cf2:  movb RL4,#0x3
000cf4:  movb 0xfc5c,RL4
000cf8:  movb RL4,#0x71
000cfc:  movb 0xfc1d,RL4
000d00:  movb RL4,#0x1
000d02:  movb 0xfc1f,RL4
000d06:  cmpb RL6,#0x82
000d0a:  jmpr cc_NE,0x000d10
000d0c:  bset 0xfd0a.0x7
000d0e:  jmpr cc_UC,0x000d12
000d10:  bclr 0xfd0a.0x7
000d12:  bset 0xfd06.0x9
000d14:  mov r4,#0x1
000d16:  mov 0xfcb2,r4
000d1a:  jmpr cc_UC,0x000d66
000d1c:  mov r12,#0x33
000d20:  calls 0x00046c
000d24:  jmpr cc_UC,0x000d66
000d26:  mov r12,#0x12
000d2a:  calls 0x00046c
000d2e:  jmpr cc_UC,0x000d66
000d30:  cmpb RL6,#0x1
000d32:  jmpr cc_NE,0x000d5e
000d34:  movb RL4,0xfc5c
000d38:  cmpb RL4,#0x3
000d3a:  jmpr cc_NE,0x000d54
000d3c:  movb RL4,#0x3
000d3e:  movb 0xfc5c,RL4
000d42:  movb RL4,#0x71
000d46:  movb 0xfc1d,RL4
000d4a:  movb RL4,0xfcb0
000d4e:  movb 0xfc1f,RL4
000d52:  jmpr cc_UC,0x000d66
000d54:  mov r12,#0x12
000d58:  calls 0x00046c
000d5c:  jmpr cc_UC,0x000d66
000d5e:  mov r12,#0x12
000d62:  calls 0x00046c
000d66:  mov r6,[r0+]
000d68:  ret

;;;; kwp_routine82_mem_check @ 000d6a  callers: 
000d6a:  mov [-r0],r6
000d6c:  movb RL6,0xfc1f
000d70:  jmpr cc_NE,0x000dc0
000d72:  jb 0xfd06.0x4,0x000d86
000d76:  mov r4,0x44a6
000d7a:  mov r5,0x44a8
000d7e:  calls 0x0033dc
000d82:  cmpb RL4,#0x0
000d84:  jmpr cc_EQ,0x000db6
000d86:  movb RL4,#0x3
000d88:  movb 0xfc5c,RL4
000d8c:  movb RL4,#0x71
000d90:  movb 0xfc1d,RL4
000d94:  movb RL4,#0x1
000d96:  movb 0xfc1f,RL4
000d9a:  movb RL4,0xfcb1
000d9e:  cmpb RL4,#0x1
000da0:  jmpr cc_EQ,0x000e02
000da2:  movb RL5,#0x1
000da4:  movb 0xfcb1,RL5
000da8:  bclr 0xfd0a.0x2
000daa:  bclr 0xfd0a.0x3
000dac:  mov r4,#0x80
000db0:  mov 0xfc78,r4
000db4:  jmpr cc_UC,0x000e02
000db6:  mov r12,#0x22
000dba:  calls 0x00046c
000dbe:  jmpr cc_UC,0x000e02
000dc0:  cmpb RL6,#0x1
000dc2:  jmpr cc_NE,0x000dfa
000dc4:  jb 0xfd06.0x4,0x000dd8
000dc8:  mov r4,0x44aa
000dcc:  mov r5,0x44ac
000dd0:  calls 0x0033dc
000dd4:  cmpb RL4,#0x0
000dd6:  jmpr cc_EQ,0x000df0
000dd8:  movb RL4,#0x3
000dda:  movb 0xfc5c,RL4
000dde:  movb RL4,#0x71
000de2:  movb 0xfc1d,RL4
000de6:  movb RL4,0xfcb1
000dea:  movb 0xfc1f,RL4
000dee:  jmpr cc_UC,0x000e02
000df0:  mov r12,#0x22
000df4:  calls 0x00046c
000df8:  jmpr cc_UC,0x000e02
000dfa:  mov r12,#0x12
000dfe:  calls 0x00046c
000e02:  mov r6,[r0+]
000e04:  ret

;;;; kwp_checksum_routine @ 000e06  callers: 
000e06:  mov [-r0],r9
000e08:  mov [-r0],r8
000e0a:  mov [-r0],r7
000e0c:  mov [-r0],r6
000e0e:  sub r0,#0x2
000e10:  movb RL6,0xfc1f
000e14:  jnb 0xfd0a.0x8,0x000ec6
000e18:  cmpb RL6,#0x0
000e1a:  jmpr cc_NE,0x000ebc
000e1c:  mov r8,#0xe012
000e20:  mov r9,#0x0
000e24:  exts r9, #0x1
000e26:  movb RL4,[r8]
000e28:  cmpb RL4,#0x4d
000e2c:  jmpr cc_NE,0x000eb2
000e2e:  mov r4,r8
000e30:  mov r5,r9
000e32:  add r4,#0x1
000e34:  addc r5,#0x0
000e36:  exts r5, #0x1
000e38:  movb RL3,[r4]
000e3a:  cmpb RL3,#0x54
000e3e:  jmpr cc_NE,0x000eb2
000e40:  extp 0x3, #0x2
000e44:  mov r7,0x2012
000e48:  mov r4,0x2008
000e4c:  extp 0x3, #0x1
000e50:  sub r4,0x2004
000e54:  add r4,#0x1
000e56:  mov [r0],r4
000e58:  mov r4,#0xe004
000e5c:  mov r5,#0x0
000e60:  calls 0x0033e2
000e64:  mov 0xfe00,#0x42
000e68:  mov r8,r10
000e6a:  mov r9,r11
000e6c:  mov r12,r7
000e6e:  mov r13,r8
000e70:  mov r14,r9
000e72:  mov r15,[r0]
000e74:  calls 0x002bd2
000e78:  mov r7,r4
000e7a:  mov r4,#0xe000
000e7e:  mov r5,#0x0
000e82:  exts r5, #0x1
000e84:  mov r2,[r4]
000e86:  cmp r7,r2
000e88:  jmpr cc_NE,0x000ea8
000e8a:  movb RL4,#0x3
000e8c:  movb 0xfc5c,RL4
000e90:  movb RL4,#0x71
000e94:  movb 0xfc1d,RL4
000e98:  movb RL4,#0x1
000e9a:  movb 0xfc1f,RL4
000e9e:  bset 0xfd06.0x9
000ea0:  mov r4,#0x2
000ea2:  mov 0xfcb2,r4
000ea6:  jmpr cc_UC,0x000ece
000ea8:  mov r12,#0x22
000eac:  calls 0x00046c
000eb0:  jmpr cc_UC,0x000ece
000eb2:  mov r12,#0x40
000eb6:  calls 0x00046c
000eba:  jmpr cc_UC,0x000ece
000ebc:  mov r12,#0x12
000ec0:  calls 0x00046c
000ec4:  jmpr cc_UC,0x000ece
000ec6:  mov r12,#0x11
000eca:  calls 0x00046c
000ece:  add r0,#0x2
000ed0:  mov r6,[r0+]
000ed2:  mov r7,[r0+]
000ed4:  mov r8,[r0+]
000ed6:  mov r9,[r0+]
000ed8:  ret

;;;; kwp_flash_write_block @ 000eda  callers: 
000eda:  mov [-r0],r7
000edc:  mov [-r0],r6
000ede:  sub r0,#0x4
000ee0:  movb RL6,0xfc22
000ee4:  movb RL7,#0x8
000ee6:  addb RL7,RL6
000ee8:  cmpb RL7,0xfc5c
000eec:  jmpr cc_NE,0x000fba
000eee:  jnb 0xfd0a.0x1,0x000fb0
000ef2:  mov r12,#0xfc1d
000ef6:  movbz r13,RL7
000ef8:  calls 0x0006cc
000efc:  cmp r4,#0xf0b8
000f00:  jmpr cc_NE,0x000fa8
000f02:  cmpb RL6,#0x30
000f06:  jmpr cc_UGT,0x000f9e
000f08:  cmpb RL6,#0x0
000f0a:  jmpr cc_EQ,0x000f9e
000f0c:  movb RL4,#0x0
000f0e:  movb [r0+#0x3],RL4
000f12:  movb RL5,0xfc1f
000f16:  movb [r0+#0x2],RL5
000f1a:  movb RL3,0xfc20
000f1e:  movb [r0+#0x1],RL3
000f22:  movb [r0],0xfc21
000f26:  mov r12,[r0]
000f28:  mov r13,[r0+#0x2]
000f2c:  movbz r14,RL6
000f2e:  mov r15,#0x0
000f30:  calla cc_UC,0x002dba
000f34:  cmpb RL4,#0x0
000f36:  jmpr cc_NE,0x000f54
000f38:  movb RL4,0xfc1e
000f3c:  cmpb RL4,#0x82
000f40:  jmpr cc_NE,0x000f94
000f42:  mov r12,[r0]
000f44:  mov r13,[r0+#0x2]
000f48:  movbz r14,RL6
000f4a:  mov r15,#0x2
000f4c:  calla cc_UC,0x002dba
000f50:  cmpb RL4,#0x0
000f52:  jmpr cc_EQ,0x000f94
000f54:  movb RL4,0xfc1e
000f58:  cmpb RL4,#0x82
000f5c:  jmpr cc_NE,0x000f62
000f5e:  jb 0xfd0a.0x3,0x000f66
000f62:  jnb 0xfd0a.0x2,0x000f8a
000f66:  mov r12,[r0]
000f68:  mov r13,[r0+#0x2]
000f6c:  mov r14,#0xfc23
000f70:  movbz r15,RL6
000f72:  calla cc_UC,0x002e70
000f76:  cmpb RL4,#0x0
000f78:  jmpr cc_EQ,0x000f82
000f7a:  mov r12,#0x2
000f7c:  calla cc_UC,0x000778
000f80:  jmpr cc_UC,0x000fc2
000f82:  mov r12,#0x4
000f84:  calla cc_UC,0x000778
000f88:  jmpr cc_UC,0x000fc2
000f8a:  mov r12,#0x22
000f8e:  calls 0x00046c
000f92:  jmpr cc_UC,0x000fc2
000f94:  mov r12,#0x12
000f98:  calls 0x00046c
000f9c:  jmpr cc_UC,0x000fc2
000f9e:  mov r12,#0x12
000fa2:  calls 0x00046c
000fa6:  jmpr cc_UC,0x000fc2
000fa8:  mov r12,#0xa
000faa:  calla cc_UC,0x000778
000fae:  jmpr cc_UC,0x000fc2
000fb0:  mov r12,#0x33
000fb4:  calls 0x00046c
000fb8:  jmpr cc_UC,0x000fc2
000fba:  mov r12,#0x12
000fbe:  calls 0x00046c
000fc2:  add r0,#0x4
000fc4:  mov r6,[r0+]
000fc6:  mov r7,[r0+]
000fc8:  ret

;;;; kwp_write_prog_record @ 000fca  callers: 
000fca:  mov [-r0],r9
000fcc:  mov [-r0],r8
000fce:  mov [-r0],r6
000fd0:  jb 0xfd0a.0x1,0x000fd8
000fd4:  jmpa cc_UC,0x0010ba
000fd8:  mov r12,#0xfc1d
000fdc:  mov r13,#0x38
000fe0:  calls 0x0006cc
000fe4:  cmp r4,#0xf0b8
000fe8:  jmpr cc_NE,0x0010b2
000fea:  movb RL4,0xfc1f
000fee:  jmpr cc_NE,0x0010a8
000ff0:  movb RL4,0xfc20
000ff4:  jmpr cc_NE,0x0010a8
000ff6:  movb RL4,0xfc21
000ffa:  jmpr cc_NE,0x0010a8
000ffc:  movb RL4,0xfc22
001000:  cmpb RL4,#0x30
001004:  jmpr cc_NE,0x0010a8
001006:  jnb 0xfd0a.0x5,0x00109e
00100a:  mov r12,#0x3d74
00100e:  mov r13,#0x0
001012:  calla cc_UC,0x00078e
001016:  movb RL6,RL4
001018:  movbz r4,RL6
00101a:  cmp r4,#0x7
00101c:  jmpr cc_SGE,0x001096
00101e:  mov r8,#0x3da4
001022:  mov r9,#0x0
001026:  movbz r4,RL6
001028:  mov r5,r4
00102a:  shl r5,#0x2
00102c:  sub r5,r4
00102e:  shl r5,#0x4
001030:  add r8,r5
001032:  mov r4,r8
001034:  mov r5,r9
001036:  shl r5,#0xe
001038:  or r4,r5
00103a:  mov r5,r9
00103c:  shr r5,#0x2
00103e:  mov r8,r4
001040:  mov r9,r5
001042:  mov r12,r8
001044:  mov r13,r9
001046:  mov r14,#0xfc23
00104a:  mov r15,#0x18
00104e:  calla cc_UC,0x002e70
001052:  cmpb RL4,#0x0
001054:  jmpr cc_EQ,0x001084
001056:  mov r12,r8
001058:  mov r13,r9
00105a:  add r12,#0x18
00105e:  addc r13,#0x0
001060:  mov r14,#0xfc3b
001064:  mov r15,#0x18
001068:  calla cc_UC,0x002e70
00106c:  cmpb RL4,#0x0
00106e:  jmpr cc_EQ,0x001084
001070:  mov r12,r8
001072:  mov r13,r9
001074:  mov r14,#0x5c
001078:  calla cc_UC,0x000752
00107c:  mov r12,#0x2
00107e:  calla cc_UC,0x0007bc
001082:  jmpr cc_UC,0x0010c2
001084:  mov r12,r8
001086:  mov r13,r9
001088:  mov r14,#0x0
00108a:  calla cc_UC,0x000752
00108e:  mov r12,#0x4
001090:  calla cc_UC,0x000778
001094:  jmpr cc_UC,0x0010c2
001096:  mov r12,#0x8
001098:  calla cc_UC,0x0007bc
00109c:  jmpr cc_UC,0x0010c2
00109e:  mov r12,#0x22
0010a2:  calls 0x00046c
0010a6:  jmpr cc_UC,0x0010c2
0010a8:  mov r12,#0x12
0010ac:  calls 0x00046c
0010b0:  jmpr cc_UC,0x0010c2
0010b2:  mov r12,#0xa
0010b4:  calla cc_UC,0x000778
0010b8:  jmpr cc_UC,0x0010c2
0010ba:  mov r12,#0x33
0010be:  calls 0x00046c
0010c2:  mov r6,[r0+]
0010c4:  mov r8,[r0+]
0010c6:  mov r9,[r0+]
0010c8:  ret

;;;; kwp_write_sec_param @ 0010ca  callers: 
0010ca:  mov [-r0],r9
0010cc:  mov [-r0],r8
0010ce:  jnb 0xfd0a.0x1,0x00114e
0010d2:  mov r12,#0xfc1d
0010d6:  mov r13,#0xa
0010d8:  calls 0x0006cc
0010dc:  cmp r4,#0xf0b8
0010e0:  jmpr cc_NE,0x001146
0010e2:  movb RL4,0xfc1f
0010e6:  jmpr cc_NE,0x00113c
0010e8:  movb RL4,0xfc20
0010ec:  jmpr cc_NE,0x00113c
0010ee:  movb RL4,0xfc21
0010f2:  jmpr cc_NE,0x00113c
0010f4:  movb RL4,0xfc22
0010f8:  cmpb RL4,#0x2
0010fa:  jmpr cc_NE,0x00113c
0010fc:  mov r8,#0x3d72
001100:  mov r9,#0x0
001104:  mov r12,r8
001106:  mov r13,r9
001108:  mov r14,#0xfc24
00110c:  mov r15,#0x1
00110e:  calla cc_UC,0x002e70
001112:  cmpb RL4,#0x0
001114:  jmpr cc_EQ,0x001134
001116:  add r8,#0x1
001118:  addc r9,#0x0
00111a:  mov r12,r8
00111c:  mov r13,r9
00111e:  mov r14,#0xfc23
001122:  mov r15,#0x1
001124:  calla cc_UC,0x002e70
001128:  cmpb RL4,#0x0
00112a:  jmpr cc_EQ,0x001134
00112c:  mov r12,#0x2
00112e:  calla cc_UC,0x000778
001132:  jmpr cc_UC,0x001156
001134:  mov r12,#0x4
001136:  calla cc_UC,0x000778
00113a:  jmpr cc_UC,0x001156
00113c:  mov r12,#0x12
001140:  calls 0x00046c
001144:  jmpr cc_UC,0x001156
001146:  mov r12,#0xa
001148:  calla cc_UC,0x000778
00114c:  jmpr cc_UC,0x001156
00114e:  mov r12,#0x33
001152:  calls 0x00046c
001156:  mov r8,[r0+]
001158:  mov r9,[r0+]
00115a:  ret

;;;; kwp_read_memory @ 00115c  callers: 
00115c:  mov [-r0],r6
00115e:  sub r0,#0x6
001160:  movb RL6,0xfc22
001164:  jb 0xfd0a.0x1,0x00116c
001168:  jmpa cc_UC,0x00124a
00116c:  movb RL4,#0x0
00116e:  movb [r0+#0x3],RL4
001172:  movb RL5,0xfc1f
001176:  movb [r0+#0x2],RL5
00117a:  movb RL3,0xfc20
00117e:  movb [r0+#0x1],RL3
001182:  movb [r0],0xfc21
001186:  movb RL2,0xfc1e
00118a:  cmpb RL2,#0x80
00118e:  jmpr cc_NE,0x001240
001190:  cmpb RL6,#0x0
001192:  jmpr cc_EQ,0x001240
001194:  cmpb RL6,#0x30
001198:  jmpr cc_UGT,0x001240
00119a:  mov r12,[r0]
00119c:  mov r13,[r0+#0x2]
0011a0:  movbz r14,RL6
0011a2:  mov r15,#0x0
0011a4:  calla cc_UC,0x002dba
0011a8:  cmpb RL4,#0x0
0011aa:  jmpr cc_NE,0x0011d0
0011ac:  mov r12,[r0]
0011ae:  mov r13,[r0+#0x2]
0011b2:  movbz r14,RL6
0011b4:  mov r15,#0x2
0011b6:  calla cc_UC,0x002dba
0011ba:  cmpb RL4,#0x0
0011bc:  jmpr cc_NE,0x0011d0
0011be:  mov r12,[r0]
0011c0:  mov r13,[r0+#0x2]
0011c4:  movbz r14,RL6
0011c6:  mov r15,#0x1
0011c8:  calla cc_UC,0x002dba
0011cc:  cmpb RL4,#0x0
0011ce:  jmpr cc_EQ,0x001240
0011d0:  jb 0xfd06.0x4,0x0011e4
0011d4:  mov r4,0x449e
0011d8:  mov r5,0x44a0
0011dc:  calls 0x0033dc
0011e0:  cmpb RL4,#0x0
0011e2:  jmpr cc_EQ,0x001236
0011e4:  mov r12,[r0]
0011e6:  mov r13,[r0+#0x2]
0011ea:  mov r14,#0xfc23
0011ee:  movbz r15,RL6
0011f0:  calla cc_UC,0x002ec0
0011f4:  movb RL4,#0x8
0011f6:  addb RL4,RL6
0011f8:  movb 0xfc5c,RL4
0011fc:  movb RL4,#0x75
001200:  movb 0xfc1d,RL4
001204:  movb RL4,#0x80
001208:  movb 0xfc1e,RL4
00120c:  mov r12,#0xfc1d
001210:  movb RL4,#0x6
001212:  addb RL4,RL6
001214:  movbz r13,RL4
001216:  calls 0x0006cc
00121a:  cpl r4
00121c:  mov [r0+#0x4],r4
001220:  movb RL4,[r0+#0x4]
001224:  movbz r5,RL6
001226:  movb [r5+#0xfc23],RL4
00122a:  movb RL4,[r0+#0x5]
00122e:  movbz r5,RL6
001230:  movb [r5+#0xfc24],RL4
001234:  jmpr cc_UC,0x001252
001236:  mov r12,#0x22
00123a:  calls 0x00046c
00123e:  jmpr cc_UC,0x001252
001240:  mov r12,#0x12
001244:  calls 0x00046c
001248:  jmpr cc_UC,0x001252
00124a:  mov r12,#0x33
00124e:  calls 0x00046c
001252:  add r0,#0x6
001254:  mov r6,[r0+]
001256:  ret

;;;; kwp_write_ram @ 001258  callers: 
001258:  mov [-r0],r6
00125a:  sub r0,#0x4
00125c:  jnb 0xfd0a.0x8,0x00132e
001260:  movb RL4,0xfc22
001264:  jmpr cc_EQ,0x001324
001266:  movb RL4,0xfc22
00126a:  cmpb RL4,#0x30
00126e:  jmpr cc_UGT,0x001324
001270:  movb RL4,0xfc1e
001274:  jmpr cc_NE,0x001324
001276:  movbz r4,0xfc22
00127a:  movbz r5,0xfc5c
00127e:  sub r5,#0x6
001280:  cmp r5,r4
001282:  jmpr cc_NE,0x00131a
001284:  movb RL4,#0x0
001286:  movb [r0+#0x3],RL4
00128a:  movb RL5,0xfc1f
00128e:  movb [r0+#0x2],RL5
001292:  movb RL3,0xfc20
001296:  movb [r0+#0x1],RL3
00129a:  movb [r0],0xfc21
00129e:  mov r4,[r0]
0012a0:  mov r5,[r0+#0x2]
0012a4:  mov r10,#0xe000
0012a8:  mov r11,#0x0
0012ac:  sub r4,r10
0012ae:  subc r5,r11
0012b0:  jmpr cc_C,0x001310
0012b2:  mov r4,[r0]
0012b4:  mov r5,[r0+#0x2]
0012b8:  movbz r10,0xfc22
0012bc:  mov r11,#0x0
0012be:  add r4,r10
0012c0:  addc r5,r11
0012c2:  sub r4,#0x1
0012c4:  subc r5,#0x0
0012c6:  mov r10,#0xe1ff
0012ca:  mov r11,#0x0
0012ce:  sub r4,r10
0012d0:  subc r5,r11
0012d2:  jmpr cc_UGT,0x001310
0012d4:  movb RL6,#0x0
0012d6:  jmpr cc_UC,0x0012fa
0012d8:  movbz r4,RL6
0012da:  movb RL5,[r4+#0xfc23]
0012de:  mov r10,[r0]
0012e0:  mov r11,[r0+#0x2]
0012e4:  exts r11, #0x1
0012e6:  movb [r10],RL5
0012e8:  mov r4,[r0]
0012ea:  mov r5,[r0+#0x2]
0012ee:  add r4,#0x1
0012f0:  addc r5,#0x0
0012f2:  mov [r0],r4
0012f4:  mov [r0+#0x2],r5
0012f8:  addb RL6,#0x1
0012fa:  cmpb RL6,0xfc22
0012fe:  jmpr cc_C,0x0012d8
001300:  movb RL4,#0x7d
001304:  movb 0xfc1d,RL4
001308:  movb RL4,#0x1
00130a:  movb 0xfc5c,RL4
00130e:  jmpr cc_UC,0x001336
001310:  mov r12,#0x12
001314:  calls 0x00046c
001318:  jmpr cc_UC,0x001336
00131a:  mov r12,#0x12
00131e:  calls 0x00046c
001322:  jmpr cc_UC,0x001336
001324:  mov r12,#0x12
001328:  calls 0x00046c
00132c:  jmpr cc_UC,0x001336
00132e:  mov r12,#0x11
001332:  calls 0x00046c
001336:  add r0,#0x4
001338:  mov r6,[r0+]
00133a:  ret

;;;; kwp_stop_communication @ 00133c  callers: 
00133c:  bset 0xfd06.0x6
00133e:  movb RL4,#0xc2
001342:  movb 0xfc1d,RL4
001346:  movb RL4,#0x1
001348:  movb 0xfc5c,RL4
00134c:  ret

;;;; kwp_tester_present @ 00134e  callers: 
00134e:  movb RL4,#0x7e
001352:  movb 0xfc1d,RL4
001356:  movb RL4,#0x1
001358:  movb 0xfc5c,RL4
00135c:  ret

;;;; kwp_nrc_subfn_not_supported @ 00135e  callers: 
00135e:  mov r12,#0x12
001362:  calls 0x00046c
001366:  ret

;;;; boot_job_erase_flash @ 001368  callers: 000624
001368:  movb RL4,#0x1
00136a:  movb 0xfcb0,RL4
00136e:  bclr 0xfd0a.0x2
001370:  bclr 0xfd0a.0x3
001372:  bset 0xfd0a.0x4
001374:  movb RL5,0xfc20
001378:  movb 0xfcd2,RL5
00137c:  movb RL3,0xfc21
001380:  movb 0xfcd3,RL3
001384:  mov r12,#0x0
001386:  calla cc_UC,0x0007e0
00138a:  cmpb RL4,#0x0
00138c:  jmpr cc_EQ,0x0013d2
00138e:  mov r12,#0x1
001390:  calla cc_UC,0x0007e0
001394:  cmpb RL4,#0x0
001396:  jmpr cc_EQ,0x0013d2
001398:  bset 0xfd0a.0x2
00139a:  jnb 0xfd0a.0x7,0x0013ca
00139e:  bclr 0xfd0a.0x7
0013a0:  mov r12,#0x2
0013a2:  calla cc_UC,0x0007e0
0013a6:  cmpb RL4,#0x0
0013a8:  jmpr cc_EQ,0x0013b4
0013aa:  bset 0xfd0a.0x3
0013ac:  movb RL4,#0x2
0013ae:  movb 0xfcb0,RL4
0013b2:  ret
0013b4:  mov r12,#0xfff2
0013b8:  mov r13,#0x10
0013bc:  mov r14,#0x0
0013be:  calla cc_UC,0x000732
0013c2:  movb RL4,#0x8
0013c4:  movb 0xfcb0,RL4
0013c8:  ret
0013ca:  movb RL4,#0x2
0013cc:  movb 0xfcb0,RL4
0013d0:  ret
0013d2:  mov r12,#0xfff2
0013d6:  mov r13,#0x10
0013da:  mov r14,#0x0
0013dc:  calla cc_UC,0x000732
0013e0:  movb RL4,#0x4
0013e2:  movb 0xfcb0,RL4
0013e6:  ret

;;;; boot_job_exec_ram_routine @ 0013e8  callers: 000624
0013e8:  jmps 0x00e014

;;;; boot_ret_stub_13ec @ 0013ec  callers: 
0013ec:  ret

;;;; boot_job_handover_done @ 0013ee  callers: 000624
0013ee:  bclr 0xfd06.0x8
0013f0:  ret

;;;; kwp_get_seed @ 0013f2  callers: 000b02

;;;; kwp_key_calc_lvl1 @ 001476  callers: 000b02
001476:  mov [-r0],r13
001478:  mov [-r0],r12
00147a:  sub r0,#0x6
00147c:  mov r4,0xfcb6
001480:  mov 0xfcc2,r4
001484:  calls 0x001558
001488:  movb [r0],0xfcc5
00148c:  movb RL4,0xfcc4
001490:  movb [r0+#0x1],RL4
001494:  mov r4,0xfcc4
001498:  mov 0xfcba,r4
00149c:  mov r5,0xfcb8
0014a0:  mov 0xfcc2,r5
0014a4:  calls 0x0015da
0014a8:  movb RL4,0xfcc5
0014ac:  movb [r0+#0x2],RL4
0014b0:  movb RL5,0xfcc4
0014b4:  movb [r0+#0x3],RL5
0014b8:  mov r4,0xfcc4
0014bc:  mov 0xfcbc,r4
0014c0:  movb RL4,[r0+#0x7]
0014c4:  movb [r0+#0x4],RL4
0014c8:  movb RL3,[r0+#0x6]
0014cc:  movb [r0+#0x5],RL3
0014d0:  mov r12,r0
0014d2:  mov r13,#0x6
0014d4:  calls 0x0006cc
0014d8:  mov 0xfcbe,r4
0014dc:  movb RL4,[r0+#0x9]
0014e0:  movb [r0],RL4
0014e2:  movb RL5,[r0+#0x8]
0014e6:  movb [r0+#0x1],RL5
0014ea:  mov r4,0xfcb8
0014ee:  mov 0xfcc2,r4
0014f2:  calls 0x001558
0014f6:  movb RL4,0xfcc5
0014fa:  movb [r0+#0x2],RL4
0014fe:  movb RL5,0xfcc4
001502:  movb [r0+#0x3],RL5
001506:  mov r4,[r0+#0x6]
00150a:  mov 0xfcc2,r4
00150e:  calls 0x0015da
001512:  movb RL4,0xfcc5
001516:  movb [r0+#0x4],RL4
00151a:  movb RL5,0xfcc4
00151e:  movb [r0+#0x5],RL5
001522:  mov r12,r0
001524:  mov r13,#0x6
001526:  calls 0x0006cc
00152a:  mov 0xfcc0,r4
00152e:  add r0,#0xa
001532:  rets

;;;; kwp_key_check_lvl1 @ 001534  callers: 000bf8
001534:  mov r4,0xfcbe
001538:  mov r5,#0x0
00153a:  mov r5,r4
00153c:  mov r4,0xff1c
001540:  mov r10,0xfcc0
001544:  mov r11,#0x0
001546:  add r4,r10
001548:  addc r5,r11
00154a:  sub r4,r12
00154c:  subc r5,r13
00154e:  jmpr cc_NE,0x001554
001550:  movb RL4,#0x1
001552:  rets
001554:  movb RL4,#0x0
001556:  rets

;;;; kwp_key_lvl1_mix_a @ 001558  callers: 001476
001558:  mov [-r0],r14
00155a:  mov [-r0],r13
00155c:  mov [-r0],r12
00155e:  mov [-r0],r9
001560:  mov [-r0],r8
001562:  mov [-r0],r7
001564:  mov [-r0],r5
001566:  mov [-r0],r4
001568:  mov r12,0xfcc2
00156c:  mov r13,r12
00156e:  ashr r13,#0xf
001570:  mov r14,#0xb2
001574:  calls 0x0016a2
001578:  mov r8,r4
00157a:  mov r12,r8
00157c:  mov r13,#0xb2
001580:  calls 0x00165a
001584:  mov r13,r4
001586:  mov r12,0xfcc2
00158a:  calls 0x0016e0
00158e:  mov r7,r4
001590:  mov r12,r7
001592:  mov r13,#0xaa
001596:  calls 0x00165a
00159a:  mov [-r0],r4
00159c:  mov r12,r8
00159e:  mov r13,#0x3f
0015a2:  calls 0x00165a
0015a6:  mov r12,r4
0015a8:  cpl r12
0015aa:  add r12,#0x1
0015ac:  mov r13,[r0+]
0015ae:  calls 0x0016fc
0015b2:  mov r9,r4
0015b4:  cmp r9,#0x0
0015b6:  jmpr cc_SGE,0x0015c4
0015b8:  mov r12,#0x7673
0015bc:  mov r13,r9
0015be:  calls 0x0016fc
0015c2:  mov r9,r4
0015c4:  mov 0xfcc4,r9
0015c8:  mov r4,[r0+]
0015ca:  mov r5,[r0+]
0015cc:  mov r7,[r0+]
0015ce:  mov r8,[r0+]
0015d0:  mov r9,[r0+]
0015d2:  mov r12,[r0+]
0015d4:  mov r13,[r0+]
0015d6:  mov r14,[r0+]
0015d8:  rets

;;;; kwp_key_lvl1_mix_b @ 0015da  callers: 001476
0015da:  mov [-r0],r14
0015dc:  mov [-r0],r13
0015de:  mov [-r0],r12
0015e0:  mov [-r0],r9
0015e2:  mov [-r0],r8
0015e4:  mov [-r0],r7
0015e6:  mov [-r0],r5
0015e8:  mov [-r0],r4
0015ea:  mov r12,0xfcc2
0015ee:  mov r13,r12
0015f0:  ashr r13,#0xf
0015f2:  mov r14,#0xb1
0015f6:  calls 0x0016a2
0015fa:  mov r8,r4
0015fc:  mov r12,r8
0015fe:  mov r13,#0xb1
001602:  calls 0x00165a
001606:  mov r13,r4
001608:  mov r12,0xfcc2
00160c:  calls 0x0016e0
001610:  mov r7,r4
001612:  mov r12,r7
001614:  mov r13,#0xab
001618:  calls 0x00165a
00161c:  mov [-r0],r4
00161e:  mov r12,r8
001620:  cpl r12
001622:  add r12,#0x1
001624:  mov r13,r8
001626:  calls 0x0016e0
00162a:  mov r12,r4
00162c:  mov r13,[r0+]
00162e:  calls 0x0016fc
001632:  mov r9,r4
001634:  cmp r9,#0x0
001636:  jmpr cc_SGE,0x001644
001638:  mov r12,#0x763d
00163c:  mov r13,r9
00163e:  calls 0x0016fc
001642:  mov r9,r4
001644:  mov 0xfcc4,r9
001648:  mov r4,[r0+]
00164a:  mov r5,[r0+]
00164c:  mov r7,[r0+]
00164e:  mov r8,[r0+]
001650:  mov r9,[r0+]
001652:  mov r12,[r0+]
001654:  mov r13,[r0+]
001656:  mov r14,[r0+]
001658:  rets

;;;; lib_mul_sat_s16 @ 00165a  callers: 0015da 001558
00165a:  cmp r12,#0x0
00165c:  jmpr cc_SGE,0x001682
00165e:  mov r4,r12
001660:  neg r4
001662:  mulu r4,r13
001664:  mov r5,0xfe0e
001668:  cmp r5,#0x8000
00166c:  jmpr cc_UGT,0x00167c
00166e:  mov r5,0xfe0c
001672:  jmpr cc_NE,0x00167c
001674:  mov r4,0xfe0e
001678:  neg r4
00167a:  rets
00167c:  mov r4,#0x8000
001680:  rets
001682:  mov r4,r13
001684:  mulu r4,r12
001686:  mov r5,0xfe0e
00168a:  cmp r5,#0x7fff
00168e:  jmpr cc_UGT,0x00169c
001690:  mov r5,0xfe0c
001694:  jmpr cc_NE,0x00169c
001696:  mov r4,0xfe0e
00169a:  rets
00169c:  mov r4,#0x7fff
0016a0:  rets

;;;; lib_div_s32_s16_sat @ 0016a2  callers: 0015da 001558
0016a2:  cmp r14,#0x0
0016a4:  jmpr cc_EQ,0x0016d6
0016a6:  mov 0xfe0c,r13
0016aa:  mov 0xfe0e,r12
0016ae:  divl r14
0016b0:  jmpr cc_V,0x0016b8
0016b2:  mov r4,0xfe0e
0016b6:  rets
0016b8:  cmp r13,#0x8000
0016bc:  jmpr cc_NC,0x0016ca
0016be:  cmp r14,#0x8000
0016c2:  jmpr cc_NC,0x0016d0
0016c4:  mov r4,#0x7fff
0016c8:  rets
0016ca:  cmp r14,#0x8000
0016ce:  jmpr cc_NC,0x0016c4
0016d0:  mov r4,#0x8000
0016d4:  rets
0016d6:  cmp r13,#0x8000
0016da:  jmpr cc_NC,0x0016d0
0016dc:  jmpr cc_UC,0x0016c4

;;;; boot_rets_stub_16de @ 0016de  callers: 
0016de:  rets

;;;; lib_sub_sat_s16 @ 0016e0  callers: 0015da 001558
0016e0:  mov r4,r12
0016e2:  sub r4,r13
0016e4:  cmp r12,r13
0016e6:  jmpr cc_SLT,0x0016f2
0016e8:  cmp r4,#0x0
0016ea:  jmpr cc_SGE,0x0016fa
0016ec:  mov r4,#0x7fff
0016f0:  rets
0016f2:  cmp r4,#0x0
0016f4:  jmpr cc_SLE,0x0016fa
0016f6:  mov r4,#0x8000
0016fa:  rets

;;;; lib_add_sat_s16 @ 0016fc  callers: 0015da 001558
0016fc:  add r12,r13
0016fe:  jmpr cc_V,0x001704
001700:  mov r4,r12
001702:  rets
001704:  jmpr cc_N,0x00170c
001706:  mov r4,#0x8000
00170a:  rets
00170c:  mov r4,#0x7fff
001710:  rets

;;;; boot_rets_stub_1712 @ 001712  callers: 
001712:  rets

;;;; kwp_key_algo @ 001714  callers: 000b02
001714:  mov [-r0],r13
001716:  mov [-r0],r12
001718:  mov [-r0],r9
00171a:  mov [-r0],r6
00171c:  sub r0,#0xc
001720:  mov [r0],r12
001722:  mov [r0+#0x2],r13
001726:  movb RL4,#0x65
00172a:  movb [r0+#0x4],RL4
00172e:  movb RL5,#0x96
001732:  movb [r0+#0x5],RL5
001736:  movb RL3,[r0+#0x3]
00173a:  movb [r0+#0x6],RL3
00173e:  movb RL2,[r0+#0x2]
001742:  movb [r0+#0x7],RL2
001746:  movb RL1,[r0+#0x1]
00174a:  movb [r0+#0x8],RL1
00174e:  movb RL4,[r0]
001750:  movb [r0+#0x9],RL4
001754:  movb RL4,#0xac
001758:  movb [r0+#0xa],RL4
00175c:  movb RL4,#0x53
001760:  movb [r0+#0xb],RL4
001764:  mov r12,[r0]
001766:  mov r13,[r0+#0x2]
00176a:  calls 0x001998
00176e:  movb RL6,RL4
001770:  movbz r4,RL6
001772:  shr r4,#0x1
001774:  jnb 0xff10.0x1,0x0017a6
001778:  mov r4,[r0]
00177a:  mov r5,[r0+#0x2]
00177e:  shr r4,#0x1
001780:  bmov r4.0xf,r5.0x0
001784:  shr r5,#0x1
001786:  mov [r0],r4
001788:  mov [r0+#0x2],r5
00178c:  movb RL4,[r0+#0x9]
001790:  movbz r4,RL4
001792:  shr r4,#0x1
001794:  jnb 0xff10.0x1,0x0017a6
001798:  mov r4,[r0]
00179a:  or r4,#0x0
00179c:  or r5,#0x8000
0017a0:  mov [r0],r4
0017a2:  mov [r0+#0x2],r5
0017a6:  movb RL4,[r0+#0x6]
0017aa:  movbz r4,RL4
0017ac:  mov r5,#0x3
0017ae:  mov 0xfe0e,r4
0017b2:  divu r5
0017b4:  mov r4,0xfe0c
0017b8:  movb RL6,RL4
0017ba:  jmpr cc_NE,0x0017dc
0017bc:  movb RL4,[r0]
0017be:  movbz r12,RL4
0017c0:  movb RL5,[r0+#0x1]
0017c4:  movbz r13,RL5
0017c6:  movb RL3,[r0+#0x2]
0017ca:  movbz r14,RL3
0017cc:  movb RL2,[r0+#0x3]
0017d0:  movbz r15,RL2
0017d2:  calls 0x00194c
0017d6:  mov [r0],r4
0017d8:  mov [r0+#0x2],r5
0017dc:  cmpb RL6,#0x1
0017de:  jmpr cc_NE,0x001800
0017e0:  movb RL4,[r0]
0017e2:  movbz r12,RL4
0017e4:  movb RL5,[r0+#0x1]
0017e8:  movbz r13,RL5
0017ea:  movb RL3,[r0+#0x2]
0017ee:  movbz r14,RL3
0017f0:  movb RL2,[r0+#0x3]
0017f4:  movbz r15,RL2
0017f6:  calls 0x001900
0017fa:  mov [r0],r4
0017fc:  mov [r0+#0x2],r5
001800:  cmpb RL6,#0x2
001802:  jmpr cc_NE,0x001824
001804:  movb RL4,[r0]
001806:  movbz r12,RL4
001808:  movb RL5,[r0+#0x1]
00180c:  movbz r13,RL5
00180e:  movb RL3,[r0+#0x2]
001812:  movbz r14,RL3
001814:  movb RL2,[r0+#0x3]
001818:  movbz r15,RL2
00181a:  calls 0x0018b4
00181e:  mov [r0],r4
001820:  mov [r0+#0x2],r5
001824:  mov r9,#0x4
001826:  add r9,r0
001828:  mov r12,#0xffff
00182c:  mov r4,r9
00182e:  add r4,#0x2
001830:  calls 0x0033f0
001834:  mov r13,r4
001836:  mov r14,r5
001838:  mov r15,#0x6
00183a:  calls 0x002bd2
00183e:  mov 0xfcc6,r4
001842:  mov r12,#0xffff
001846:  mov r4,#0x4
001848:  add r4,r0
00184a:  calls 0x0033f0
00184e:  mov r13,r4
001850:  mov r14,r5
001852:  mov r15,#0x6
001854:  calls 0x002bd2
001858:  mov 0xfcc8,r4
00185c:  mov r4,[r0]
00185e:  mov r5,[r0+#0x2]
001862:  mov 0xfcca,r4
001866:  mov 0xfccc,r5
00186a:  mov r4,0xfcc8
00186e:  mov r5,#0x0
001870:  mov [r0],r4
001872:  mov [r0+#0x2],r5
001876:  mov r5,r4
001878:  mov r4,0xff1c
00187c:  mov r10,0xfcc6
001880:  mov r11,#0x0
001882:  add r4,r10
001884:  addc r5,r11
001886:  mov [r0],r4
001888:  mov [r0+#0x2],r5
00188c:  xor 0xfcca,r4
001890:  xor 0xfccc,r5
001894:  add r0,#0xc
001898:  mov r6,[r0+]
00189a:  mov r9,[r0+]
00189c:  add r0,#0x4
00189e:  rets

;;;; kwp_key_check_lvl2 @ 0018a0  callers: 000bf8
0018a0:  cmp r13,0xfccc
0018a4:  jmpr cc_NE,0x0018b0
0018a6:  cmp r12,0xfcca
0018aa:  jmpr cc_NE,0x0018b0
0018ac:  movb RL4,#0x1
0018ae:  rets
0018b0:  movb RL4,#0x0
0018b2:  rets

;;;; kwp_key_xform2 @ 0018b4  callers: 001714
0018b4:  mov [-r0],r9
0018b6:  mov [-r0],r8
0018b8:  mov r4,r14
0018ba:  movbz r8,RL4
0018bc:  mov r9,#0x0
0018be:  mov r4,r8
0018c0:  mov r5,r9
0018c2:  movb RH5,RL5
0018c4:  movb RL5,RH4
0018c6:  shl r4,#0x8
0018c8:  mov r3,r15
0018ca:  movbz r10,RL3
0018cc:  mov r11,#0x0
0018ce:  add r4,r10
0018d0:  addc r5,r11
0018d2:  mov r8,r4
0018d4:  mov r9,r5
0018d6:  movb RH5,RL5
0018d8:  movb RL5,RH4
0018da:  shl r4,#0x8
0018dc:  mov r3,r12
0018de:  movbz r10,RL3
0018e0:  add r4,r10
0018e2:  addc r5,r11
0018e4:  mov r8,r4
0018e6:  mov r9,r5
0018e8:  movb RH5,RL5
0018ea:  movb RL5,RH4
0018ec:  shl r4,#0x8
0018ee:  mov r3,r13
0018f0:  movbz r10,RL3
0018f2:  add r4,r10
0018f4:  addc r5,r11
0018f6:  mov r8,r4
0018f8:  mov r9,r5
0018fa:  mov r8,[r0+]
0018fc:  mov r9,[r0+]
0018fe:  rets

;;;; kwp_key_xform1 @ 001900  callers: 001714
001900:  mov [-r0],r9
001902:  mov [-r0],r8
001904:  mov r4,r12
001906:  movbz r8,RL4
001908:  mov r9,#0x0
00190a:  mov r4,r8
00190c:  mov r5,r9
00190e:  movb RH5,RL5
001910:  movb RL5,RH4
001912:  shl r4,#0x8
001914:  mov r3,r13
001916:  movbz r10,RL3
001918:  mov r11,#0x0
00191a:  add r4,r10
00191c:  addc r5,r11
00191e:  mov r8,r4
001920:  mov r9,r5
001922:  movb RH5,RL5
001924:  movb RL5,RH4
001926:  shl r4,#0x8
001928:  mov r3,r14
00192a:  movbz r10,RL3
00192c:  add r4,r10
00192e:  addc r5,r11
001930:  mov r8,r4
001932:  mov r9,r5
001934:  movb RH5,RL5
001936:  movb RL5,RH4
001938:  shl r4,#0x8
00193a:  mov r3,r15
00193c:  movbz r10,RL3
00193e:  add r4,r10
001940:  addc r5,r11
001942:  mov r8,r4
001944:  mov r9,r5
001946:  mov r8,[r0+]
001948:  mov r9,[r0+]
00194a:  rets

;;;; kwp_key_xform0 @ 00194c  callers: 001714
00194c:  mov [-r0],r9
00194e:  mov [-r0],r8
001950:  mov r4,r13
001952:  movbz r8,RL4
001954:  mov r9,#0x0
001956:  mov r4,r8
001958:  mov r5,r9
00195a:  movb RH5,RL5
00195c:  movb RL5,RH4
00195e:  shl r4,#0x8
001960:  mov r3,r12
001962:  movbz r10,RL3
001964:  mov r11,#0x0
001966:  add r4,r10
001968:  addc r5,r11
00196a:  mov r8,r4
00196c:  mov r9,r5
00196e:  movb RH5,RL5
001970:  movb RL5,RH4
001972:  shl r4,#0x8
001974:  mov r3,r15
001976:  movbz r10,RL3
001978:  add r4,r10
00197a:  addc r5,r11
00197c:  mov r8,r4
00197e:  mov r9,r5
001980:  movb RH5,RL5
001982:  movb RL5,RH4
001984:  shl r4,#0x8
001986:  mov r3,r14
001988:  movbz r10,RL3
00198a:  add r4,r10
00198c:  addc r5,r11
00198e:  mov r8,r4
001990:  mov r9,r5
001992:  mov r8,[r0+]
001994:  mov r9,[r0+]
001996:  rets

;;;; lib_popcount32 @ 001998  callers: 001714
001998:  mov [-r0],r6
00199a:  movb RL6,#0x0
00199c:  jmpr cc_UC,0x0019b6
00199e:  mov r4,#0x1
0019a0:  mov r5,#0x0
0019a2:  and r4,r12
0019a4:  and r5,r13
0019a6:  mov r2,r4
0019a8:  or r2,r5
0019aa:  jmpr cc_EQ,0x0019ae
0019ac:  addb RL6,#0x1
0019ae:  shr r12,#0x1
0019b0:  bmov r12.0xf,r13.0x0
0019b4:  shr r13,#0x1
0019b6:  mov r4,r12
0019b8:  or r4,r13
0019ba:  jmpr cc_NE,0x00199e
0019bc:  movb RL4,RL6
0019be:  mov r6,[r0+]
0019c0:  rets

;;;; boot_decide @ 0019c2  callers: 0019f4
0019c2:  calls 0x002c54
0019c6:  cmpb RL4,#0x0
0019c8:  jmpr cc_NE,0x0019e0
0019ca:  movb RL4,#0x10
0019ce:  movb 0xfc19,RL4
0019d2:  mov r4,0x4416
0019d6:  mov r5,0x4418
0019da:  calls 0x0033dc
0019de:  ret
0019e0:  movb RL4,#0x30
0019e4:  movb 0xfc19,RL4
0019e8:  calla cc_UC,0x00323e
0019ec:  ret

;;;; boot_software_reset @ 0019ee  callers: 002e70 0005ee
0019ee:  srst
0019f2:  rets

;;;; boot_reset_entry @ 0019f4  callers: 
0019f4:  mov 0xfe10,#0xf606
0019f8:  nop
0019fa:  mov 0xfe00,#0x42
0019fe:  mov 0xfe02,#0x44
001a02:  mov 0xfe04,#0x43
001a06:  bfldh 0xff12,#0xff,#0xe2
001a0a:  bfldl 0xff12,#0xff,#0x6
001a0e:  or 0xff12,#0x8
001a12:  mov 0xfe18,#0x1406
001a16:  mov 0xfe1a,#0xc1
001a1a:  mov 0xfe1c,#0xc1
001a1e:  mov 0xfe1e,#0xc1
001a22:  bfldh 0xff0c,#0xff,#0x44
001a26:  bfldl 0xff0c,#0xff,#0xaf
001a2a:  bfldh 0xff14,#0xff,#0x84
001a2e:  bfldl 0xff14,#0xff,#0xaf
001a32:  bfldh 0xff16,#0xff,#0x4
001a36:  bfldl 0xff16,#0xff,#0x8f
001a3a:  bfldh 0xff18,#0xff,#0x84
001a3e:  bfldl 0xff18,#0xff,#0xbf
001a42:  bfldh 0xff1a,#0xff,#0x44
001a46:  bfldl 0xff1a,#0xff,#0xbf
001a4a:  extr #0x1
001a4c:  mov 0xf1c4,#0xcf
001a50:  mov 0xfe14,#0xfb7a
001a54:  mov 0xfe16,#0xfc16
001a58:  mov 0xfe12,#0xfc16
001a5c:  einit
001a60:  mov r0,#0x5555
001a64:  mov r1,r0
001a66:  mov r2,r0
001a68:  mov r3,r0
001a6a:  mov r4,r0
001a6c:  mov r5,r0
001a6e:  mov r6,r0
001a70:  mov r7,r0
001a72:  mov r8,r0
001a74:  mov r9,r0
001a76:  mov r10,r0
001a78:  mov r11,r0
001a7a:  mov r12,r0
001a7c:  mov r13,r0
001a7e:  mov r14,r0
001a80:  mov r15,r0
001a82:  add r0,#0x5555
001a86:  add r1,#0x5555
001a8a:  add r2,#0x5555
001a8e:  add r3,#0x5555
001a92:  add r4,#0x5555
001a96:  add r5,#0x5555
001a9a:  add r6,#0x5555
001a9e:  add r7,#0x5555
001aa2:  add r8,#0x5555
001aa6:  add r9,#0x5555
001aaa:  add r10,#0x5555
001aae:  add r11,#0x5555
001ab2:  add r12,#0x5555
001ab6:  add r13,#0x5555
001aba:  add r14,#0x5555
001abe:  add r15,#0x5555
001ac2:  add r0,#0x5556
001ac6:  jmpr cc_NE,0x001b22
001ac8:  add r1,#0x5556
001acc:  jmpr cc_NE,0x001b22
001ace:  add r2,#0x5556
001ad2:  jmpr cc_NE,0x001b22
001ad4:  add r3,#0x5556
001ad8:  jmpr cc_NE,0x001b22
001ada:  add r4,#0x5556
001ade:  jmpr cc_NE,0x001b22
001ae0:  add r5,#0x5556
001ae4:  jmpr cc_NE,0x001b22
001ae6:  add r6,#0x5556
001aea:  jmpr cc_NE,0x001b22
001aec:  add r7,#0x5556
001af0:  jmpr cc_NE,0x001b22
001af2:  add r8,#0x5556
001af6:  jmpr cc_NE,0x001b22
001af8:  add r9,#0x5556
001afc:  jmpr cc_NE,0x001b22
001afe:  add r10,#0x5556
001b02:  jmpr cc_NE,0x001b22
001b04:  add r11,#0x5556
001b08:  jmpr cc_NE,0x001b22
001b0a:  add r12,#0x5556
001b0e:  jmpr cc_NE,0x001b22
001b10:  add r13,#0x5556
001b14:  jmpr cc_NE,0x001b22
001b16:  add r14,#0x5556
001b1a:  jmpr cc_NE,0x001b22
001b1c:  add r15,#0x5556
001b20:  jmpr cc_EQ,0x001b24
001b22:  jmpr cc_UC,0x001b22
001b24:  mov r1,#0xe206
001b28:  xor r1,0xff12
001b2c:  and r1,#0xff87
001b30:  cmp r1,0xff1c
001b34:  jmpr cc_EQ,0x001b3c
001b36:  srst
001b3a:  jmpr cc_UC,0x001b3c
001b3c:  jnb 0xffae.0x1,0x001b44
001b40:  or r15,#0x1
001b42:  jmpr cc_UC,0x001b44
001b44:  mov 0xffae,#0xb601
001b48:  srvwdt
001b4c:  jmpr cc_EQ,0x001b52
001b4e:  or r15,#0x8000
001b52:  mov r3,#0x0
001b54:  mov r4,#0x1
001b56:  mov r5,#0x2
001b58:  mov r6,#0x5555
001b5c:  mov r7,#0x5556
001b60:  mov r8,#0xaaaa
001b64:  mov r0,#0xf626
001b68:  mov r9,r15
001b6a:  and r9,#0x8000
001b6e:  jmpr cc_NE,0x001b80
001b70:  mov r1,0x4414
001b74:  bclr r1.0x0
001b76:  cmp r1,#0xfdf8
001b7a:  jmpr cc_UGT,0x001b80
001b7c:  cmp r0,r1
001b7e:  jmpr cc_C,0x001b84
001b80:  mov r1,#0xfdf8
001b84:  mov r11,#0x1
001b86:  mov [r0],r11
001b88:  nop
001b8a:  cmp r11,[r0]
001b8c:  jmpr cc_NE,0x001bd4
001b8e:  shl r11,#0x1
001b90:  jmpr cc_NC,0x001b86
001b92:  mov r12,#0xfffe
001b96:  mov [r0],r12
001b98:  nop
001b9a:  cmp r12,[r0]
001b9c:  jmpr cc_NE,0x001bd4
001b9e:  shl r12,#0x1
001ba0:  or r12,#0x1
001ba2:  cmp r12,0xff1e
001ba6:  jmpr cc_NE,0x001b96
001ba8:  mov r2,r1
001baa:  add r2,r5
001bac:  mov [-r2],r6
001bae:  cmp r2,r0
001bb0:  jmpr cc_UGT,0x001bac
001bb2:  mov r2,r1
001bb4:  mov r9,[r2]
001bb6:  add r9,r6
001bb8:  mov [r2],r9
001bba:  cmp r9,r8
001bbc:  jmpr cc_NE,0x001bd4
001bbe:  mov r9,[r2]
001bc0:  add r9,r7
001bc2:  mov [r2],r9
001bc4:  nop
001bc6:  mov r9,[r2]
001bc8:  jmpr cc_NE,0x001bd4
001bca:  sub r2,r5
001bcc:  jmpr cc_C,0x001be0
001bce:  cmp r2,r0
001bd0:  jmpr cc_NC,0x001bb4
001bd2:  jmpr cc_UC,0x001be0
001bd4:  or r15,#0x2
001bd6:  mov r2,r1
001bd8:  add r2,r5
001bda:  mov [-r2],r3
001bdc:  cmp r2,r0
001bde:  jmpr cc_UGT,0x001bda
001be0:  mov r3,#0x0
001be2:  mov r4,#0x1
001be4:  mov r5,#0x2
001be6:  mov r6,#0x5555
001bea:  mov r7,#0x5556
001bee:  mov r8,#0xaaaa
001bf2:  mov r0,#0xe000
001bf6:  mov r9,r15
001bf8:  and r9,#0x8000
001bfc:  jmpr cc_NE,0x001c0e
001bfe:  mov r1,0x4410
001c02:  bclr r1.0x0
001c04:  cmp r1,#0xe77e
001c08:  jmpr cc_UGT,0x001c0e
001c0a:  cmp r0,r1
001c0c:  jmpr cc_C,0x001c12
001c0e:  mov r1,#0xe77e
001c12:  mov r11,#0x1
001c14:  mov [r0],r11
001c16:  nop
001c18:  cmp r11,[r0]
001c1a:  jmpr cc_NE,0x001c62
001c1c:  shl r11,#0x1
001c1e:  jmpr cc_NC,0x001c14
001c20:  mov r12,#0xfffe
001c24:  mov [r0],r12
001c26:  nop
001c28:  cmp r12,[r0]
001c2a:  jmpr cc_NE,0x001c62
001c2c:  shl r12,#0x1
001c2e:  or r12,#0x1
001c30:  cmp r12,0xff1e
001c34:  jmpr cc_NE,0x001c24
001c36:  mov r2,r1
001c38:  add r2,r5
001c3a:  mov [-r2],r6
001c3c:  cmp r2,r0
001c3e:  jmpr cc_UGT,0x001c3a
001c40:  mov r2,r1
001c42:  mov r9,[r2]
001c44:  add r9,r6
001c46:  mov [r2],r9
001c48:  cmp r9,r8
001c4a:  jmpr cc_NE,0x001c62
001c4c:  mov r9,[r2]
001c4e:  add r9,r7
001c50:  mov [r2],r9
001c52:  nop
001c54:  mov r9,[r2]
001c56:  jmpr cc_NE,0x001c62
001c58:  sub r2,r5
001c5a:  jmpr cc_C,0x001c6e
001c5c:  cmp r2,r0
001c5e:  jmpr cc_NC,0x001c42
001c60:  jmpr cc_UC,0x001c6e
001c62:  or r15,#0x4
001c64:  mov r2,r1
001c66:  add r2,r5
001c68:  mov [-r2],r3
001c6a:  cmp r2,r0
001c6c:  jmpr cc_UGT,0x001c68
001c6e:  mov r0,#0xef00
001c72:  mov r1,#0xefff
001c76:  mov r4,r0
001c78:  movb RH5,#0x55
001c7c:  add r4,#0x10
001c80:  cmp r4,r1
001c82:  jmpr cc_UGT,0x001d1e
001c84:  mov r3,r4
001c86:  add r3,#0x7
001c88:  movb RL5,#0x1
001c8a:  movb [r3],RL5
001c8c:  nop
001c8e:  cmpb RL5,[r3]
001c90:  jmpr cc_NE,0x001cf8
001c92:  addb RL5,RL5
001c94:  jmpr cc_NE,0x001c8a
001c96:  movb RL5,#0xfe
001c9a:  movb [r3],RL5
001c9c:  nop
001c9e:  cmpb RL5,[r3]
001ca0:  jmpr cc_NE,0x001cf8
001ca2:  addb RL5,RL5
001ca4:  orb RL5,#0x1
001ca6:  cmpb RL5,0xff1e
001caa:  jmpr cc_NE,0x001c9a
001cac:  mov r2,r3
001cae:  add r2,#0x8
001cb2:  add r2,#0x1
001cb4:  movb [-r2],RH5
001cb6:  cmp r2,r3
001cb8:  jmpr cc_UGT,0x001cb4
001cba:  mov r2,r3
001cbc:  add r2,#0x7
001cbe:  movb RL5,[r2]
001cc0:  addb RL5,RH5
001cc2:  movb [r2],RL5
001cc4:  sub r2,#0x1
001cc6:  cmp r2,r3
001cc8:  jmpr cc_NC,0x001cbe
001cca:  mov r2,r3
001ccc:  add r2,#0x7
001cce:  movb RL5,[r2]
001cd0:  addb RL5,RH5
001cd2:  movb [r2],RL5
001cd4:  cmpb RL5,0xff1e
001cd8:  jmpr cc_NE,0x001cf8
001cda:  sub r2,#0x1
001cdc:  cmp r2,r3
001cde:  jmpr cc_NC,0x001cce
001ce0:  mov r2,r3
001ce2:  add r2,#0x7
001ce4:  movb RL5,[r2]
001ce6:  addb RL5,#0x1
001ce8:  movb [r2],RL5
001cea:  nop
001cec:  movb RL5,[r2]
001cee:  jmpr cc_NE,0x001cf8
001cf0:  sub r2,#0x1
001cf2:  cmp r2,r3
001cf4:  jmpr cc_NC,0x001ce4
001cf6:  jmpr cc_UC,0x001c7c
001cf8:  or r15,#0x10
001cfc:  mov r4,r0
001cfe:  add r4,#0x10
001d02:  cmp r4,r1
001d04:  jmpr cc_UGT,0x001d1e
001d06:  mov r3,r4
001d08:  add r3,#0x7
001d0a:  mov r2,r3
001d0c:  add r2,#0x8
001d10:  add r2,#0x1
001d12:  movb RL5,0xff1c
001d16:  movb [-r2],RL5
001d18:  cmp r2,r3
001d1a:  jmpr cc_UGT,0x001d16
001d1c:  jmpr cc_UC,0x001cfe
001d1e:  mov 0xfca8,r15
001d22:  mov 0xfcaa,r15
001d26:  mov r1,0xff1c
001d2a:  mov r2,0xff1c
001d2e:  mov r3,0xff1c
001d32:  mov r4,0xff1c
001d36:  mov r5,0xff1c
001d3a:  mov r6,0xff1c
001d3e:  mov r7,0xff1c
001d42:  mov r8,0xff1c
001d46:  mov r9,0xff1c
001d4a:  mov r10,0xff1c
001d4e:  mov r11,0xff1c
001d52:  mov r12,0xff1c
001d56:  mov r13,0xff1c
001d5a:  mov r14,0xff1c
001d5e:  mov r15,0xff1c
001d62:  mov 0xfe00,#0x42
001d66:  mov 0xfe02,#0x44
001d6a:  mov 0xfe04,#0x43
001d6e:  mov r0,#0xf686
001d72:  jmpa cc_UC,0x0019c2

;;;; boot_reti_stub_1d76 @ 001d76  callers: 
001d76:  reti

;;;; kline_io_setup @ 001d78  callers: 00323e
001d78:  jb 0xfd06.0x8,0x001da0
001d7c:  mov 0xffb0,#0x1
001d80:  bclr 0xffc6.0x7
001d82:  bclr 0xffc6.0xb
001d84:  bset 0xffc4.0xa
001d86:  bset 0xffc6.0xa
001d88:  mov 0xff6e,#0x8
001d8c:  mov 0xff6c,#0x9
001d90:  jnb 0xfdfe.0x3,0x001d98
001d94:  jb 0xfd06.0xa,0x001d9e
001d98:  bclr 0xfdfe.0x3
001d9a:  bclr 0xfd06.0xb
001d9c:  jmpr cc_UC,0x001da0
001d9e:  bset 0xfd06.0xb
001da0:  calls 0x001da6
001da4:  rets

;;;; kline_io_setup2 @ 001da6  callers: 00323e 001d78
001da6:  jb 0xfd06.0x8,0x001df0
001daa:  jb 0xfd06.0xb,0x001dc2
001dae:  jnb 0xfdfe.0x3,0x001db8
001db2:  calls 0x00244a
001db6:  rets
001db8:  mov r12,#0x33
001dbc:  calls 0x002480
001dc0:  rets
001dc2:  movb RL4,#0x14
001dc6:  movb 0xfc63,RL4
001dca:  movb RL5,#0x3f
001dce:  movb 0xfc62,RL5
001dd2:  movb RL3,#0x4
001dd4:  movb 0xfc66,RL3
001dd8:  movb RL2,#0x2
001dda:  movb 0xfc67,RL2
001dde:  movb RL1,#0xd
001de0:  movb 0xfc5d,RL1
001de4:  mov 0xfeb4,#0x2f
001de8:  bset 0xffb0.0xf
001dea:  bset 0xffb0.0x4
001dec:  bset 0xff6e.0x6
001dee:  bclr 0xfd06.0xb
001df0:  rets

;;;; kline_init_tick @ 001df2  callers: 00323e
001df2:  calls 0x00249e
001df6:  movb RL4,0xfc64
001dfa:  jmpr cc_EQ,0x001e0a
001dfc:  subb RL4,#0x1
001dfe:  movb 0xfc64,RL4
001e02:  cmpb RL4,#0x0
001e04:  jmpr cc_NE,0x001e0a
001e06:  calls 0x001e0c
001e0a:  rets

;;;; kline_init_sm @ 001e0c  callers: 00323e 00249e 001df2
001e0c:  mov [-r0],r7
001e0e:  mov [-r0],r6
001e10:  movb RL4,0xfc5d
001e14:  cmpb RL4,#0xf
001e18:  jmpa cc_UGT,0x002440
001e1c:  movbz r4,RL4
001e1e:  shl r4,#0x1
001e20:  mov 0xfe00,#0x0
001e24:  add r4,#0x39a
001e28:  mov r4,[r4]
001e2a:  mov 0xfe00,#0x42
001e2e:  jmpi cc_UC,[r4]
001e30:  movb RL6,#0x0
001e32:  bmov r6.0x0,0xffc4.0x7
001e36:  addb 0xfc5e,RL6
001e3a:  movb RL4,0xfc5e
001e3e:  jmpr cc_NE,0x001e4c
001e40:  movb RL5,#0x33
001e44:  movb 0xfc64,RL5
001e48:  jmpa cc_UC,0x002444
001e4c:  movb RL4,0xfc5e
001e50:  cmpb RL4,#0x2
001e52:  jmpr cc_C,0x001e6e
001e54:  bclr 0xff6e.0x7
001e56:  movb 0xfc66,0xff1c
001e5a:  mov 0xfeb4,#0x1
001e5e:  bset 0xffb0.0xf
001e60:  movb RL5,#0x1
001e62:  movb 0xfc5d,RL5
001e66:  bset 0xffb0.0x4
001e68:  bset 0xff6e.0x6
001e6a:  jmpa cc_UC,0x002444
001e6e:  movb 0xfc5e,RL6
001e72:  movb RL4,#0x3
001e74:  movb 0xfc64,RL4
001e78:  jmpa cc_UC,0x002444
001e7c:  mov 0xfeb4,#0x2f
001e80:  movb RL4,#0x2
001e82:  movb 0xfc5d,RL4
001e86:  movb RL5,#0x3
001e88:  movb 0xfc64,RL5
001e8c:  movb 0xfc5e,0xff1c
001e90:  jmpa cc_UC,0x002444
001e94:  mov r4,0xfc96
001e98:  sub r4,0xfcac
001e9c:  cmp r4,#0xc7
001ea0:  jmpr cc_ULE,0x001ed0
001ea2:  movb RL4,#0x3
001ea4:  movb 0xfc5d,RL4
001ea8:  mov r4,0xfc96
001eac:  sub r4,0xfcac
001eb0:  mov r5,#0x120
001eb4:  sub r5,r4
001eb6:  shr r5,#0x2
001eb8:  movb 0xfc64,RL5
001ebc:  movb 0xfc5e,0xff1c
001ec0:  movb 0xfc5f,0xff1c
001ec4:  movb 0xfc60,0xff1c
001ec8:  movb 0xfc61,0xff1c
001ecc:  jmpa cc_UC,0x002444
001ed0:  movb RL4,#0x0
001ed2:  bmov r4.0x0,0xffc4.0x7
001ed6:  addb RL4,0xfc5e
001eda:  mov r5,#0x0
001edc:  bmov r5.0x0,0xffc4.0xb
001ee0:  shl r5,#0x4
001ee2:  addb RL4,RL5
001ee4:  movb 0xfc5e,RL4
001ee8:  andb RL4,#0xf
001eec:  cmpb RL4,#0x2
001eee:  jmpr cc_NC,0x001efe
001ef0:  movb RL4,0xfc5e
001ef4:  andb RL4,#0xf0
001ef8:  cmpb RL4,#0x20
001efc:  jmpr cc_C,0x001f0a
001efe:  mov r12,#0x33
001f02:  calls 0x002480
001f06:  jmpa cc_UC,0x002444
001f0a:  movb RL4,#0x3
001f0c:  movb 0xfc64,RL4
001f10:  jmpa cc_UC,0x002444
001f14:  movb RL4,0xfc5f
001f18:  andb RL4,#0xf
001f1c:  cmpb RL4,#0x9
001f20:  jmpr cc_NC,0x001fea
001f22:  movb RL4,#0x0
001f24:  bmov r4.0x0,0xffc4.0x7
001f28:  addb RL4,0xfc5e
001f2c:  mov r5,#0x0
001f2e:  bmov r5.0x0,0xffc4.0xb
001f32:  shl r5,#0x4
001f34:  addb RL4,RL5
001f36:  movb 0xfc5e,RL4
001f3a:  movb RL5,#0x10
001f3e:  addb 0xfc5f,RL5
001f42:  movb RL3,0xfc5f
001f46:  andb RL3,#0xf0
001f4a:  cmpb RL3,#0x20
001f4e:  jmpr cc_UGT,0x001f5a
001f50:  movb RL3,#0x3
001f52:  movb 0xfc64,RL3
001f56:  jmpa cc_UC,0x002444
001f5a:  movb RL4,#0xf
001f5c:  andb 0xfc5f,RL4
001f60:  movb RL4,0xfc5f
001f64:  cmpb RL4,#0x8
001f68:  jmpr cc_NC,0x001fcc
001f6a:  movb RL5,0xfc5e
001f6e:  andb RL5,#0xf0
001f72:  cmpb RL5,#0x20
001f76:  jmpr cc_C,0x001f82
001f78:  movbz r4,RL4
001f7a:  mov r5,#0x1
001f7c:  shl r5,r4
001f7e:  orb 0xfc60,RL5
001f82:  movb RL4,#0xf
001f84:  andb 0xfc5e,RL4
001f88:  movb RL4,0xfc5e
001f8c:  cmpb RL4,#0x2
001f8e:  jmpr cc_C,0x001f9c
001f90:  movbz r4,0xfc5f
001f94:  mov r5,#0x1
001f96:  shl r5,r4
001f98:  orb 0xfc61,RL5
001f9c:  movb 0xfc5e,0xff1c
001fa0:  subb 0xfc5f,0xff1e
001fa4:  mov r4,0xfc96
001fa8:  sub r4,0xfcac
001fac:  movbz r5,0xfc5f
001fb0:  mov r2,r5
001fb2:  shl r2,#0x2
001fb4:  sub r2,r5
001fb6:  shl r2,#0x3
001fb8:  add r2,r5
001fba:  shl r2,#0x3
001fbc:  add r2,#0x120
001fc0:  sub r2,r4
001fc2:  shr r2,#0x2
001fc4:  movb 0xfc64,RL2
001fc8:  jmpa cc_UC,0x002444
001fcc:  mov r4,0xfc96
001fd0:  sub r4,0xfcac
001fd4:  mov r5,#0x7d0
001fd8:  sub r5,r4
001fda:  shr r5,#0x2
001fdc:  add r5,#0x1
001fde:  movb 0xfc64,RL5
001fe2:  subb 0xfc5f,0xff1e
001fe6:  jmpa cc_UC,0x002444
001fea:  movb RL4,0xfc5e
001fee:  andb RL4,#0xf
001ff2:  cmpb RL4,#0x2
001ff4:  jmpa cc_C,0x0020da
001ff8:  movb RL4,0xfc5e
001ffc:  andb RL4,#0xf0
002000:  cmpb RL4,#0x20
002004:  jmpr cc_C,0x0020da
002006:  movb RL4,0xfc60
00200a:  cmpb RL4,0xfc61
00200e:  jmpr cc_NE,0x0020da
002010:  cmpb RL4,#0x7a
002014:  jmpr cc_EQ,0x002024
002016:  cmpb RL4,#0xfa
00201a:  jmpr cc_EQ,0x00203c
00201c:  cmpb RL4,#0x33
002020:  jmpr cc_EQ,0x002054
002022:  jmpr cc_UC,0x00207c
002024:  bset 0xfdfe.0x0
002026:  bclr 0xfdfe.0x1
002028:  bclr 0xfdfe.0x2
00202a:  movb RL4,#0x4
00202c:  movb 0xfc5d,RL4
002030:  movb RL5,#0x1e
002034:  movb 0xfc64,RL5
002038:  jmpa cc_UC,0x002444
00203c:  bclr 0xfdfe.0x0
00203e:  bset 0xfdfe.0x1
002040:  bclr 0xfdfe.0x2
002042:  movb RL4,#0x4
002044:  movb 0xfc5d,RL4
002048:  movb RL5,#0x1e
00204c:  movb 0xfc64,RL5
002050:  jmpa cc_UC,0x002444
002054:  jb 0xfd06.0x4,0x002070
002058:  bclr 0xfdfe.0x0
00205a:  bclr 0xfdfe.0x1
00205c:  bset 0xfdfe.0x2
00205e:  movb RL4,#0x4
002060:  movb 0xfc5d,RL4
002064:  movb RL5,#0x1e
002068:  movb 0xfc64,RL5
00206c:  jmpa cc_UC,0x002444
002070:  mov r12,#0x33
002074:  calls 0x002480
002078:  jmpa cc_UC,0x002444
00207c:  movb RL6,#0x0
00207e:  movb RL7,#0x0
002080:  jmpr cc_UC,0x002094
002082:  movbz r4,RL6
002084:  mov r5,#0x1
002086:  shl r5,r4
002088:  movbz r4,0xfc60
00208c:  and r4,r5
00208e:  jmpr cc_EQ,0x002092
002090:  addb RL7,#0x1
002092:  addb RL6,#0x1
002094:  cmpb RL6,#0x8
002098:  jmpr cc_C,0x002082
00209a:  movbz r4,RL7
00209c:  and r4,#0x1
00209e:  jmpr cc_NE,0x0020ce
0020a0:  movb RL4,0xfc60
0020a4:  cmpb RL4,#0x80
0020a8:  jmpr cc_C,0x0020ce
0020aa:  bclr 0xfdfe.0x0
0020ac:  bset 0xfdfe.0x1
0020ae:  bclr 0xfdfe.0x2
0020b0:  movb RL5,#0x9
0020b2:  movb 0xfc5d,RL5
0020b6:  movb RL3,#0x1
0020b8:  movb 0xfc66,RL3
0020bc:  movb RL2,#0x46
0020c0:  movb 0xfc64,RL2
0020c4:  bclr 0xff6e.0x7
0020c6:  bset 0xffb0.0x4
0020c8:  bset 0xff6e.0x6
0020ca:  jmpa cc_UC,0x002444
0020ce:  mov r12,#0x33
0020d2:  calls 0x002480
0020d6:  jmpa cc_UC,0x002444
0020da:  mov r12,#0x33
0020de:  calls 0x002480
0020e2:  jmpa cc_UC,0x002444
0020e6:  movb RL4,#0x5
0020e8:  movb 0xfc5d,RL4
0020ec:  movb RL5,#0x3
0020ee:  movb 0xfc64,RL5
0020f2:  mov 0xfeb0,#0x55
0020f6:  jmpa cc_UC,0x002444
0020fa:  movb RL4,#0x6
0020fc:  movb 0xfc5d,RL4
002100:  movb RL5,#0x2
002102:  movb 0xfc64,RL5
002106:  jnb 0xfdfe.0x2,0x002112
00210a:  mov 0xfeb0,#0xe9
00210e:  jmpa cc_UC,0x002444
002112:  mov 0xfeb0,#0xd0
002116:  jmpa cc_UC,0x002444
00211a:  movb RL4,#0x7
00211c:  movb 0xfc5d,RL4
002120:  movb RL5,#0x46
002124:  movb 0xfc64,RL5
002128:  movb 0xfc67,0xff1c
00212c:  bclr 0xff6e.0x7
00212e:  bclr 0xff6c.0x7
002130:  bset 0xff6c.0x6
002132:  mov 0xfeb0,#0x8f
002136:  jmpa cc_UC,0x002444
00213a:  movb RL4,0xfc64
00213e:  jmpr cc_EQ,0x00215e
002140:  movb RL5,0xfeb2
002144:  movb RL7,RL5
002146:  movbz r4,RL5
002148:  cmp r4,#0x70
00214c:  jmpr cc_NE,0x00215e
00214e:  movb RL4,#0x8
002150:  movb 0xfc5d,RL4
002154:  movb RL5,#0x8
002156:  movb 0xfc64,RL5
00215a:  jmpa cc_UC,0x002444
00215e:  mov r12,#0x1
002160:  calls 0x002480
002164:  jmpa cc_UC,0x002444
002168:  bclr 0xfd06.0xd
00216a:  movb RL4,#0x4
00216c:  movb 0xfc66,RL4
002170:  trap #0x000184
002172:  movb RL4,#0x1
002174:  movb 0xfc67,RL4
002178:  bset 0xff6c.0x6
00217a:  jb 0xfdfe.0x2,0x002190
00217e:  movb 0xfc63,RL4
002182:  movb RL5,#0x3f
002186:  movb 0xfc62,RL5
00218a:  calls 0x000400
00218e:  jmpr cc_UC,0x0021ac
002190:  movb RL4,#0x14
002194:  movb 0xfc63,RL4
002198:  movb RL5,#0x3f
00219c:  movb 0xfc62,RL5
0021a0:  mov r4,0x4426
0021a4:  mov r5,0x4428
0021a8:  calls 0x0033dc
0021ac:  movb RL4,#0xd
0021ae:  movb 0xfc5d,RL4
0021b2:  bset 0xfdfe.0x3
0021b4:  movbz r4,0xfc60
0021b8:  cpl r4
0021ba:  and r4,#0xff
0021be:  mov 0xfeb0,r4
0021c2:  jmpa cc_UC,0x002444
0021c6:  movb RL4,0xfc64
0021ca:  jmpr cc_EQ,0x0021e8
0021cc:  movb RL5,0xfc65
0021d0:  cmpb RL5,#0x55
0021d4:  jmpr cc_NE,0x0021e8
0021d6:  movb RL5,#0xa
0021d8:  movb 0xfc5d,RL5
0021dc:  movb RL3,#0x46
0021e0:  movb 0xfc64,RL3
0021e4:  jmpa cc_UC,0x002444
0021e8:  mov r12,#0x1
0021ea:  calls 0x002480
0021ee:  jmpa cc_UC,0x002444
0021f2:  movb RL4,0xfc64
0021f6:  jmpr cc_EQ,0x00220a
0021f8:  movb 0xfc65,0xfeb2
0021fc:  movb RL5,#0xb
0021fe:  movb 0xfc5d,RL5
002202:  bset 0xffb0.0x4
002204:  bset 0xff6e.0x6
002206:  jmpa cc_UC,0x002444
00220a:  mov r12,#0x1
00220c:  calls 0x002480
002210:  jmpa cc_UC,0x002444
002214:  movb RL4,0xfc64
002218:  jmpr cc_EQ,0x002248
00221a:  movb RL5,0xfeb2
00221e:  movb RL6,RL5
002220:  movbz r4,RL5
002222:  movbz r5,0xfc65
002226:  cpl r5
002228:  and r5,#0xff
00222c:  cmp r4,r5
00222e:  jmpr cc_NE,0x002248
002230:  movb RL4,#0xc
002232:  movb 0xfc5d,RL4
002236:  bclr 0xfd06.0xd
002238:  movb RL5,#0x3
00223a:  movb 0xfc66,RL5
00223e:  trap #0x000184
002240:  bset 0xffb0.0x4
002242:  bset 0xff6e.0x6
002244:  jmpa cc_UC,0x002444
002248:  mov r12,#0x1
00224a:  calls 0x002480
00224e:  jmpa cc_UC,0x002444
002252:  movb RL4,0xfc64
002256:  jmpr cc_EQ,0x002292
002258:  movbz r4,0xfc65
00225c:  cpl r4
00225e:  and r4,#0xff
002262:  movbz r5,0xfc60
002266:  cmp r4,r5
002268:  jmpr cc_NE,0x002292
00226a:  movb RL4,#0x1
00226c:  movb 0xfc63,RL4
002270:  movb RL5,#0x3f
002274:  movb 0xfc62,RL5
002278:  calls 0x000400
00227c:  movb 0xfc64,0xff1c
002280:  movb RL4,#0xd
002282:  movb 0xfc5d,RL4
002286:  movb RL5,#0x2
002288:  movb 0xfc67,RL5
00228c:  bset 0xfdfe.0x3
00228e:  jmpa cc_UC,0x002444
002292:  mov r12,#0x1
002294:  calls 0x002480
002298:  jmpa cc_UC,0x002444
00229c:  movb RL4,0xfc63
0022a0:  jmpr cc_NE,0x0022aa
0022a2:  movb RL5,0xfc62
0022a6:  jmpa cc_EQ,0x00239a
0022aa:  movb RL4,#0x14
0022ae:  movb 0xfc63,RL4
0022b2:  movb RL5,#0x3f
0022b6:  movb 0xfc62,RL5
0022ba:  jnb 0xfd06.0xd,0x00234c
0022be:  bclr 0xfd06.0xd
0022c0:  movb RL3,#0xe
0022c2:  movb 0xfc5d,RL3
0022c6:  jnb 0xfdfe.0x2,0x0022f4
0022ca:  movb RL2,#0x8
0022cc:  movb 0xfc64,RL2
0022d0:  mov r4,0x4422
0022d4:  mov r5,0x4424
0022d8:  calls 0x0033dc
0022dc:  jnb 0xfd06.0x4,0x0022e4
0022e0:  jmpa cc_UC,0x002444
0022e4:  mov r4,0x441a
0022e8:  mov r5,0x441c
0022ec:  calls 0x0033dc
0022f0:  jmpa cc_UC,0x002444
0022f4:  movb RL4,#0x2
0022f6:  movb 0xfc64,RL4
0022fa:  calls 0x000416
0022fe:  jb 0xfd06.0x7,0x002336
002302:  jb 0xfd06.0x5,0x002318
002306:  jb 0xfd06.0x4,0x002330
00230a:  mov r4,0x441a
00230e:  mov r5,0x441c
002312:  calls 0x0033dc
002316:  jmpr cc_UC,0x002330
002318:  jnb 0xfd06.0x6,0x002322
00231c:  calls 0x00244a
002320:  jmpr cc_UC,0x002330
002322:  movb RL4,#0xd
002324:  movb 0xfc5d,RL4
002328:  movb 0xfc64,0xff1c
00232c:  bset 0xffb0.0x4
00232e:  bset 0xff6e.0x6
002330:  bclr 0xfd08.0x2
002332:  jmpa cc_UC,0x002444
002336:  movb RL4,#0xf
002338:  movb 0xfc68,RL4
00233c:  bset 0xfd08.0x2
00233e:  bset 0xfd08.0x1
002340:  movb 0xfc5d,RL4
002344:  movb 0xfc64,0xff1c
002348:  jmpa cc_UC,0x002444
00234c:  jb 0xfd06.0x7,0x002354
002350:  jmpa cc_UC,0x002444
002354:  mov r4,0xfc96
002358:  sub r4,0xfcac
00235c:  cmp r4,#0x7
00235e:  jmpr cc_ULE,0x002364
002360:  jnb 0xfd08.0x0,0x002376
002364:  mov r4,0xfc96
002368:  sub r4,0xfcac
00236c:  cmp r4,#0x15
002370:  jmpr cc_ULE,0x002392
002372:  jnb 0xfd08.0x0,0x002392
002376:  bclr 0xfd08.0x0
002378:  bclr 0xffb0.0x4
00237a:  bclr 0xff6e.0x6
00237c:  mov r4,0x448a
002380:  mov r5,0x448c
002384:  calls 0x0033dc
002388:  bset 0xfd08.0x1
00238a:  movb RL4,#0xf
00238c:  movb 0xfc5d,RL4
002390:  jmpr cc_UC,0x002444
002392:  movb RL4,#0x1
002394:  movb 0xfc64,RL4
002398:  jmpr cc_UC,0x002444
00239a:  calls 0x00244a
00239e:  jmpr cc_UC,0x002444
0023a0:  movb RL4,#0xf
0023a2:  movb 0xfc5d,RL4
0023a6:  bset 0xff6c.0x6
0023a8:  movbz r4,0xfc5c
0023ac:  or r4,#0x80
0023b0:  mov 0xfeb0,r4
0023b4:  jmpr cc_UC,0x002444
0023b6:  jb 0xfd06.0x6,0x00241e
0023ba:  jnb 0xfd06.0x7,0x0023fe
0023be:  jnb 0xfdfe.0x2,0x0023e0
0023c2:  bclr 0xffb0.0x4
0023c4:  bclr 0xff6e.0x6
0023c6:  mov r4,0x442a
0023ca:  mov r5,0x442c
0023ce:  calls 0x0033dc
0023d2:  movb RL4,#0x8
0023d4:  movb 0xfc64,RL4
0023d8:  movb RL5,#0xe
0023da:  movb 0xfc5d,RL5
0023de:  jmpr cc_UC,0x002414
0023e0:  movb RL4,#0xd
0023e2:  movb 0xfc5d,RL4
0023e6:  movb RL5,#0x14
0023ea:  movb 0xfc63,RL5
0023ee:  movb RL3,#0x3f
0023f2:  movb 0xfc62,RL3
0023f6:  movb RL2,#0x1
0023f8:  movb 0xfc64,RL2
0023fc:  jmpr cc_UC,0x002414
0023fe:  jb 0xfd06.0x4,0x00240e
002402:  mov r4,0x441e
002406:  mov r5,0x4420
00240a:  calls 0x0033dc
00240e:  movb RL4,#0xd
002410:  movb 0xfc5d,RL4
002414:  jnb 0xfd06.0x9,0x002444
002418:  calls 0x000452
00241c:  jmpr cc_UC,0x002444
00241e:  jb 0xfd06.0x4,0x00242e
002422:  mov r4,0x441e
002426:  mov r5,0x4420
00242a:  calls 0x0033dc
00242e:  mov r4,0x4432
002432:  mov r5,0x4434
002436:  calls 0x0033dc
00243a:  calls 0x00244a
00243e:  jmpr cc_UC,0x002444
002440:  calls 0x00244a
002444:  mov r6,[r0+]
002446:  mov r7,[r0+]
002448:  rets

;;;; kline_session_end @ 00244a  callers: 001e0c 001da6
00244a:  bclr 0xfd08.0x1
00244c:  bclr 0xfd08.0x2
00244e:  bclr 0xff6c.0x6
002450:  bclr 0xff6e.0x6
002452:  bclr 0xffb0.0x4
002454:  jb 0xfdfe.0x2,0x00245c
002458:  calls 0x00043a
00245c:  bclr 0xfdfe.0x3
00245e:  movb 0xfc63,0xff1c
002462:  movb 0xfc62,0xff1c
002466:  bclr 0xfd00.0xb
002468:  movb RL4,#0x0
00246a:  bmov r4.0x0,0xffc4.0x7
00246e:  movb 0xfc5e,RL4
002472:  movb 0xfc5d,0xff1c
002476:  movb RL5,#0x1
002478:  movb 0xfc64,RL5
00247c:  bclr 0xfd06.0x8
00247e:  rets

;;;; kline_restart_detect @ 002480  callers: 001da6 001e0c
002480:  bclr 0xff6c.0x6
002482:  bclr 0xff6e.0x6
002484:  bclr 0xffb0.0x4
002486:  bclr 0xfd00.0xb
002488:  movb RL4,#0x0
00248a:  bmov r4.0x0,0xffc4.0x7
00248e:  movb 0xfc5e,RL4
002492:  movb 0xfc5d,0xff1c
002496:  mov r5,r12
002498:  movb 0xfc64,RL5
00249c:  rets

;;;; kwp_p3_timeout_tick @ 00249e  callers: 001df2
00249e:  movb RL4,0xfc62
0024a2:  jmpr cc_EQ,0x0024ac
0024a4:  subb RL4,#0x1
0024a6:  movb 0xfc62,RL4
0024aa:  rets
0024ac:  movb RL4,0xfc63
0024b0:  jmpr cc_EQ,0x0024ca
0024b2:  subb RL4,#0x1
0024b4:  movb 0xfc63,RL4
0024b8:  cmpb RL4,#0x0
0024ba:  jmpr cc_EQ,0x0024c6
0024bc:  movb RL5,#0x3f
0024c0:  movb 0xfc62,RL5
0024c4:  rets
0024c6:  calls 0x001e0c
0024ca:  rets

;;;; boot_flash_program @ 0024cc  callers: 0027da
0024cc:  mov [-r0],r9
0024ce:  mov [-r0],r8
0024d0:  mov [-r0],r7
0024d2:  mov [-r0],r6
0024d4:  sub r0,#0x4
0024d6:  movb RL4,0xfcd0
0024da:  cmpb RL4,#0x53
0024de:  jmpr cc_EQ,0x0024e8
0024e0:  cmpb RL4,#0x65
0024e4:  jmpa cc_NE,0x00268a
0024e8:  movb RL4,0xfcd1
0024ec:  cmpb RL4,#0xac
0024f0:  jmpr cc_EQ,0x0024fa
0024f2:  cmpb RL4,#0x96
0024f6:  jmpa cc_NE,0x00268a
0024fa:  movb RL4,0xfcd2
0024fe:  cmpb RL4,#0xf0
002502:  jmpa cc_NE,0x00268a
002506:  movb RL5,0xfcd3
00250a:  cmpb RL5,#0x5a
00250e:  jmpa cc_NE,0x00268a
002512:  mov r4,#0x30f8
002516:  mov r5,#0x2fc0
00251a:  sub r4,r5
00251c:  mov r2,#0xe138
002520:  mov r3,#0xe000
002524:  sub r2,r3
002526:  cmp r4,r2
002528:  jmpa cc_UGT,0x002682
00252c:  movb RL6,#0xff
002530:  movb RL4,0xfcd0
002534:  cmpb RL4,#0x53
002538:  jmpr cc_NE,0x002574
00253a:  mov r7,#0x0
00253c:  mov r8,0xfc8c
002540:  mov r9,0xfc8e
002544:  mov r4,r8
002546:  mov r5,r9
002548:  mov r10,#0x0
00254a:  mov r11,#0x10
00254e:  sub r4,r10
002550:  subc r5,r11
002552:  jmpr cc_NC,0x00255a
002554:  add r8,#0x0
002556:  addc r9,#0x10
00255a:  mov r4,r8
00255c:  mov r5,r9
00255e:  add r8,#0x1
002560:  addc r9,#0x0
002562:  exts r5, #0x1
002564:  movb RL6,[r4]
002566:  add r7,#0x1
002568:  cmp r7,0xfc92
00256c:  jmpr cc_NC,0x002574
00256e:  cmpb RL6,#0xff
002572:  jmpr cc_EQ,0x00255a
002574:  mov r4,0xfc8c
002578:  mov r5,0xfc8e
00257c:  mov r10,#0x0
00257e:  mov r11,#0x10
002582:  sub r4,r10
002584:  subc r5,r11
002586:  jmpr cc_C,0x002596
002588:  mov r4,#0x0
00258a:  mov r5,#0x4
00258c:  add 0xfc8c,r4
002590:  addc 0xfc8e,r5
002594:  jmpr cc_UC,0x0025a4
002596:  mov r4,#0x0
002598:  mov r5,#0x14
00259c:  add 0xfc8c,r4
0025a0:  addc 0xfc8e,r5
0025a4:  cmpb RL6,#0xff
0025a8:  jmpa cc_NE,0x00267a
0025ac:  mov r4,0xfc8c
0025b0:  mov r5,0xfc8e
0025b4:  mov r1,r4
0025b6:  mov r2,r1
0025b8:  add r2,0xfc92
0025bc:  and r2,#0x1
0025be:  jmpr cc_EQ,0x0025c4
0025c0:  bset 0xfd06.0x3
0025c2:  jmpr cc_UC,0x0025c6
0025c4:  bclr 0xfd06.0x3
0025c6:  mov r4,#0x1
0025c8:  and r4,r1
0025ca:  jmpr cc_EQ,0x0025e2
0025cc:  bset 0xfd06.0x2
0025ce:  sub 0xfc92,0xff1e
0025d2:  add 0xfc90,0xff1e
0025d6:  add 0xfc8c,0xff1e
0025da:  addc 0xfc8e,0xff1e
0025de:  movb RL6,#0x1
0025e0:  jmpr cc_UC,0x0025e4
0025e2:  bclr 0xfd06.0x2
0025e4:  mov 0xffae,#0x3301
0025e8:  srvwdt
0025ec:  mov r4,#0x2fc0
0025f0:  mov r5,#0x0
0025f4:  mov [r0],r4
0025f6:  mov [r0+#0x2],r5
0025fa:  mov r8,#0xe000
0025fe:  mov r9,#0x0
002602:  mov r7,#0x2fc0
002606:  jmpr cc_UC,0x002626
002608:  mov r4,[r0]
00260a:  mov r5,[r0+#0x2]
00260e:  exts r5, #0x1
002610:  movb RL3,[r4]
002612:  exts r9, #0x1
002614:  movb [r8],RL3
002616:  add r4,#0x1
002618:  addc r5,#0x0
00261a:  mov [r0],r4
00261c:  mov [r0+#0x2],r5
002620:  add r8,#0x1
002622:  addc r9,#0x0
002624:  add r7,#0x1
002626:  mov r4,#0x30f8
00262a:  cmp r7,r4
00262c:  jmpr cc_C,0x002608
00262e:  mov 0xffae,#0x3301
002632:  srvwdt
002636:  push 0xff10
002638:  nop
00263a:  bclr 0xff10.0xb
00263c:  nop
00263e:  calls 0x00e000
002642:  pop 0xff10
002644:  nop
002646:  mov r8,#0xe000
00264a:  mov r9,#0x0
00264e:  mov r7,#0x2fc0
002652:  jmpr cc_UC,0x002660
002654:  movb RL4,#0x0
002656:  exts r9, #0x1
002658:  movb [r8],RL4
00265a:  add r7,#0x1
00265c:  add r8,#0x1
00265e:  addc r9,#0x0
002660:  mov r4,#0x30f8
002664:  cmp r7,r4
002666:  jmpr cc_C,0x002654
002668:  cmpb RL6,#0x1
00266a:  jmpr cc_NE,0x002690
00266c:  mov r5,0xfc92
002670:  jmpr cc_EQ,0x002690
002672:  sub r5,#0x1
002674:  mov 0xfc92,r5
002678:  jmpr cc_UC,0x002690
00267a:  bclr 0xfd06.0x0
00267c:  mov 0xfc92,0xff1c
002680:  jmpr cc_UC,0x002690
002682:  bclr 0xfd06.0x0
002684:  mov 0xfc92,0xff1c
002688:  jmpr cc_UC,0x002690
00268a:  bclr 0xfd06.0x0
00268c:  mov 0xfc92,0xff1c
002690:  add r0,#0x4
002692:  mov r6,[r0+]
002694:  mov r7,[r0+]
002696:  mov r8,[r0+]
002698:  mov r9,[r0+]
00269a:  rets

;;;; boot_flash_erase_sector @ 00269c  callers: 0027fc
00269c:  mov [-r0],r9
00269e:  mov [-r0],r8
0026a0:  mov [-r0],r7
0026a2:  sub r0,#0x4
0026a4:  mov r4,0xfc8c
0026a8:  mov r5,0xfc8e
0026ac:  mov r10,#0x0
0026ae:  mov r11,#0x10
0026b2:  sub r4,r10
0026b4:  subc r5,r11
0026b6:  jmpr cc_C,0x0026c6
0026b8:  mov r4,#0x0
0026ba:  mov r5,#0x4
0026bc:  add 0xfc8c,r4
0026c0:  addc 0xfc8e,r5
0026c4:  jmpr cc_UC,0x0026d4
0026c6:  mov r4,#0x0
0026c8:  mov r5,#0x14
0026cc:  add 0xfc8c,r4
0026d0:  addc 0xfc8e,r5
0026d4:  movb RL4,0xfcd0
0026d8:  cmpb RL4,#0x53
0026dc:  jmpr cc_EQ,0x0026e6
0026de:  cmpb RL4,#0x65
0026e2:  jmpa cc_NE,0x0027ce
0026e6:  movb RL4,0xfcd1
0026ea:  cmpb RL4,#0xac
0026ee:  jmpr cc_EQ,0x0026f8
0026f0:  cmpb RL4,#0x96
0026f4:  jmpa cc_NE,0x0027ce
0026f8:  movb RL4,0xfcd2
0026fc:  cmpb RL4,#0xf0
002700:  jmpa cc_NE,0x0027ce
002704:  movb RL5,0xfcd3
002708:  cmpb RL5,#0x5a
00270c:  jmpa cc_NE,0x0027ce
002710:  mov r4,#0x3230
002714:  mov r5,#0x30f8
002718:  sub r4,r5
00271a:  mov r2,#0xe138
00271e:  mov r3,#0xe000
002722:  sub r2,r3
002724:  cmp r4,r2
002726:  jmpa cc_UGT,0x0027ca
00272a:  movb RL4,0xfcd1
00272e:  cmpb RL4,#0x96
002732:  jmpr cc_NE,0x002744
002734:  mov 0xfc6e,0xff1c
002738:  movb RL5,#0x8
00273a:  movb 0xfc16,RL5
00273e:  mov 0xffa0,#0xd
002742:  bset 0xffa0.0x7
002744:  mov 0xffae,#0x3301
002748:  srvwdt
00274c:  mov r4,#0x30f8
002750:  mov r5,#0x0
002754:  mov [r0],r4
002756:  mov [r0+#0x2],r5
00275a:  mov r7,#0xe000
00275e:  mov r8,#0x0
002762:  mov r9,#0x30f8
002766:  jmpr cc_UC,0x002786
002768:  mov r4,[r0]
00276a:  mov r5,[r0+#0x2]
00276e:  exts r5, #0x1
002770:  movb RL3,[r4]
002772:  exts r8, #0x1
002774:  movb [r7],RL3
002776:  add r4,#0x1
002778:  addc r5,#0x0
00277a:  mov [r0],r4
00277c:  mov [r0+#0x2],r5
002780:  add r7,#0x1
002782:  addc r8,#0x0
002784:  add r9,#0x1
002786:  mov r4,#0x3230
00278a:  cmp r9,r4
00278c:  jmpr cc_C,0x002768
00278e:  mov 0xffae,#0x3301
002792:  srvwdt
002796:  push 0xff10
002798:  nop
00279a:  bclr 0xff10.0xb
00279c:  nop
00279e:  calls 0x00e000
0027a2:  pop 0xff10
0027a4:  nop
0027a6:  mov r7,#0xe000
0027aa:  mov r8,#0x0
0027ae:  mov r9,#0x30f8
0027b2:  jmpr cc_UC,0x0027c0
0027b4:  movb RL4,#0x0
0027b6:  exts r8, #0x1
0027b8:  movb [r7],RL4
0027ba:  add r9,#0x1
0027bc:  add r7,#0x1
0027be:  addc r8,#0x0
0027c0:  mov r4,#0x3230
0027c4:  cmp r9,r4
0027c6:  jmpr cc_C,0x0027b4
0027c8:  jmpr cc_UC,0x0027d0
0027ca:  bclr 0xfd06.0x1
0027cc:  jmpr cc_UC,0x0027d0
0027ce:  bclr 0xfd06.0x1
0027d0:  add r0,#0x4
0027d2:  mov r7,[r0+]
0027d4:  mov r8,[r0+]
0027d6:  mov r9,[r0+]
0027d8:  rets

;;;; boot_flash_program_args @ 0027da  callers: 002e70
0027da:  mov [-r0],r15
0027dc:  mov [-r0],r14
0027de:  mov [-r0],r13
0027e0:  mov [-r0],r12
0027e2:  mov 0xfc8c,r13
0027e6:  mov 0xfc8e,r14
0027ea:  mov 0xfc90,r12
0027ee:  mov 0xfc92,r15
0027f2:  calls 0x0024cc
0027f6:  add r0,#0x8
0027fa:  rets

;;;; boot_flash_erase_args @ 0027fc  callers: 002d1a
0027fc:  mov [-r0],r13
0027fe:  mov [-r0],r12
002800:  mov 0xfc8c,r12
002804:  mov 0xfc8e,r13
002808:  calls 0x00269c
00280c:  add r0,#0x4
00280e:  rets

;;;; cks_bg_verify_step @ 002810  callers: 00323e
002810:  mov [-r0],r7
002812:  mov [-r0],r6
002814:  mov r4,0xfc78
002818:  and r4,#0x1000
00281c:  jmpr cc_EQ,0x002884
00281e:  mov r4,#0xcfff
002822:  and 0xfc78,r4
002826:  extp 0x0, #0x2
00282a:  mov r4,0x3ef8
00282e:  mov r5,0x3efa
002832:  sub r4,#0xffff
002836:  subc r5,#0xffff
00283a:  jmpr cc_EQ,0x002876
00283c:  extp 0x0, #0x2
002840:  mov r4,0x3ef8
002844:  mov r5,0x3efa
002848:  mov 0xfc84,r4
00284c:  mov 0xfc86,r5
002850:  mov r4,0x4442
002854:  mov r5,0x4444
002858:  exts r5, #0x1
00285a:  movb RL3,[r4]
00285c:  movb 0xfc7c,RL3
002860:  add r4,#0x1
002862:  addc r5,#0x0
002864:  exts r5, #0x1
002866:  movb RL2,[r4]
002868:  movb 0xfc7d,RL2
00286c:  mov r4,#0x800
002870:  or 0xfc78,r4
002874:  jmpr cc_UC,0x0028f6
002876:  mov r4,#0x6000
00287a:  or 0xfc78,r4
00287e:  calls 0x000652
002882:  jmpr cc_UC,0x0028f6
002884:  mov r4,0xfc78
002888:  and r4,#0x800
00288c:  jmpr cc_EQ,0x0028f6
00288e:  extp 0x0, #0x2
002892:  mov r4,0x3efc
002896:  mov r5,0x3efe
00289a:  mov r10,0xfc84
00289e:  mov r11,0xfc86
0028a2:  sub r10,r4
0028a4:  subc r11,r5
0028a6:  jmpr cc_UGT,0x0028c2
0028a8:  mov r12,0xfc84
0028ac:  mov r13,0xfc86
0028b0:  mov r14,#0xfc7c
0028b4:  calls 0x002c22
0028b8:  sub 0xfc84,0xff1e
0028bc:  subc 0xfc86,0xff1e
0028c0:  jmpr cc_UC,0x0028f6
0028c2:  mov r4,0xfc7c
0028c6:  extp 0x0, #0x1
0028ca:  cmp r4,0x3ef4
0028ce:  jmpr cc_NE,0x0028e2
0028d0:  mov r5,#0xf7ff
0028d4:  and 0xfc78,r5
0028d8:  mov r2,#0x2400
0028dc:  or 0xfc78,r2
0028e0:  jmpr cc_UC,0x0028f2
0028e2:  mov r4,#0xf3ff
0028e6:  and 0xfc78,r4
0028ea:  mov r4,#0x2000
0028ee:  or 0xfc78,r4
0028f2:  calls 0x000652
0028f6:  mov r4,0xfc78
0028fa:  and r4,#0x80
0028fe:  jmpr cc_EQ,0x00298e
002900:  mov r4,#0xfe7f
002904:  and 0xfc78,r4
002908:  movb RL4,0x443a
00290c:  andb RL4,#0x1
00290e:  jmpr cc_NE,0x00297c
002910:  mov r6,0x443a
002914:  mov r7,0x443c
002918:  add r6,#0x4
00291a:  addc r7,#0x0
00291c:  mov r4,r6
00291e:  mov r5,r7
002920:  calls 0x0033e2
002924:  mov 0xfe00,#0x42
002928:  sub r10,#0xffff
00292c:  subc r11,#0xffff
002930:  jmpr cc_EQ,0x00296e
002932:  mov r4,r6
002934:  mov r5,r7
002936:  calls 0x0033e2
00293a:  mov 0xfe00,#0x42
00293e:  nop
002940:  mov 0xfc80,r10
002944:  mov 0xfc82,r11
002948:  mov r4,0x443e
00294c:  mov r5,0x4440
002950:  exts r5, #0x1
002952:  movb RL3,[r4]
002954:  movb 0xfc7a,RL3
002958:  add r4,#0x1
00295a:  addc r5,#0x0
00295c:  exts r5, #0x1
00295e:  movb RL2,[r4]
002960:  movb 0xfc7b,RL2
002964:  mov r4,#0x40
002968:  or 0xfc78,r4
00296c:  jmpr cc_UC,0x002988
00296e:  mov r4,#0x300
002972:  or 0xfc78,r4
002976:  calls 0x000652
00297a:  jmpr cc_UC,0x002988
00297c:  mov r4,#0x300
002980:  or 0xfc78,r4
002984:  calls 0x000652
002988:  movb 0xfc17,0xff1c
00298c:  jmpr cc_UC,0x002a62
00298e:  mov r4,0xfc78
002992:  and r4,#0x40
002996:  jmpr cc_EQ,0x002a62
002998:  movbz r4,0xfc17
00299c:  shl r4,#0x3
00299e:  mov r5,r4
0029a0:  ashr r5,#0xf
0029a2:  add r4,0x443a
0029a6:  addc r5,0x443c
0029aa:  add r4,#0x8
0029ae:  addc r5,#0x0
0029b0:  calls 0x0033e2
0029b4:  mov 0xfe00,#0x42
0029b8:  nop
0029ba:  mov r4,0xfc80
0029be:  mov r5,0xfc82
0029c2:  sub r4,r10
0029c4:  subc r5,r11
0029c6:  jmpr cc_UGT,0x0029e2
0029c8:  mov r12,0xfc80
0029cc:  mov r13,0xfc82
0029d0:  mov r14,#0xfc7a
0029d4:  calls 0x002c22
0029d8:  sub 0xfc80,0xff1e
0029dc:  subc 0xfc82,0xff1e
0029e0:  jmpr cc_UC,0x002a62
0029e2:  mov r4,0x443a
0029e6:  mov r5,0x443c
0029ea:  add r4,#0x2
0029ec:  addc r5,#0x0
0029ee:  exts r5, #0x1
0029f0:  mov r2,[r4]
0029f2:  subb 0xfc17,0xff1e
0029f6:  movb RL4,0xfc17
0029fa:  movbz r4,RL4
0029fc:  cmp r4,r2
0029fe:  jmpr cc_NC,0x002a2a
002a00:  movbz r4,0xfc17
002a04:  shl r4,#0x3
002a06:  mov r5,r4
002a08:  ashr r5,#0xf
002a0a:  add r4,0x443a
002a0e:  addc r5,0x443c
002a12:  add r4,#0x4
002a14:  addc r5,#0x0
002a16:  calls 0x0033e2
002a1a:  mov 0xfe00,#0x42
002a1e:  nop
002a20:  mov 0xfc80,r10
002a24:  mov 0xfc82,r11
002a28:  jmpr cc_UC,0x002a62
002a2a:  mov r4,0x443a
002a2e:  mov r5,0x443c
002a32:  exts r5, #0x1
002a34:  mov r2,[r4]
002a36:  cmp r2,0xfc7a
002a3a:  jmpr cc_NE,0x002a4e
002a3c:  mov r2,#0xffbf
002a40:  and 0xfc78,r2
002a44:  mov r2,#0x120
002a48:  or 0xfc78,r2
002a4c:  jmpr cc_UC,0x002a5e
002a4e:  mov r4,#0xff9f
002a52:  and 0xfc78,r4
002a56:  mov r4,#0x100
002a5a:  or 0xfc78,r4
002a5e:  calls 0x000652
002a62:  mov r4,0xfc78
002a66:  and r4,#0x4
002a68:  jmpr cc_EQ,0x002aec
002a6a:  mov r4,#0xfff3
002a6e:  and 0xfc78,r4
002a72:  movb RL4,0x445e
002a76:  andb RL4,#0x1
002a78:  jmpr cc_NE,0x002ada
002a7a:  mov r6,0x445e
002a7e:  mov r7,0x4460
002a82:  add r6,#0x2
002a84:  addc r7,#0x0
002a86:  exts r7, #0x1
002a88:  mov r4,[r6]
002a8a:  cmp r4,#0xffff
002a8e:  jmpr cc_EQ,0x002acc
002a90:  exts r7, #0x1
002a92:  mov r4,[r6]
002a94:  jmpr cc_EQ,0x002acc
002a96:  mov r4,0x445e
002a9a:  mov r5,0x4460
002a9e:  add r4,#0x4
002aa0:  addc r5,#0x0
002aa2:  calls 0x0033e2
002aa6:  mov 0xfe00,#0x42
002aaa:  nop
002aac:  mov 0xfc88,r10
002ab0:  mov 0xfc8a,r11
002ab4:  mov r4,0x4462
002ab8:  mov r5,0x4464
002abc:  exts r5, #0x1
002abe:  mov r2,[r4]
002ac0:  mov 0xfc7e,r2
002ac4:  mov r3,#0x2
002ac6:  or 0xfc78,r3
002aca:  jmpr cc_UC,0x002ae6
002acc:  mov r4,#0x18
002ad0:  or 0xfc78,r4
002ad4:  calls 0x000652
002ad8:  jmpr cc_UC,0x002ae6
002ada:  mov r4,#0x318
002ade:  or 0xfc78,r4
002ae2:  calls 0x000652
002ae6:  movb 0xfc18,0xff1c
002aea:  jmpr cc_UC,0x002bba
002aec:  mov r4,0xfc78
002af0:  and r4,#0x2
002af2:  jmpr cc_EQ,0x002bba
002af4:  movbz r4,0xfc18
002af8:  shl r4,#0x3
002afa:  mov r5,r4
002afc:  ashr r5,#0xf
002afe:  add r4,0x445e
002b02:  addc r5,0x4460
002b06:  add r4,#0x8
002b0a:  addc r5,#0x0
002b0c:  calls 0x0033e2
002b10:  mov 0xfe00,#0x42
002b14:  nop
002b16:  mov r4,0xfc88
002b1a:  mov r5,0xfc8a
002b1e:  sub r4,r10
002b20:  subc r5,r11
002b22:  jmpr cc_UGT,0x002b3e
002b24:  mov r12,0xfc88
002b28:  mov r13,0xfc8a
002b2c:  mov r14,#0xfc7e
002b30:  calls 0x002c22
002b34:  sub 0xfc88,0xff1e
002b38:  subc 0xfc8a,0xff1e
002b3c:  jmpr cc_UC,0x002bba
002b3e:  mov r4,0x445e
002b42:  mov r5,0x4460
002b46:  add r4,#0x2
002b48:  addc r5,#0x0
002b4a:  exts r5, #0x1
002b4c:  mov r2,[r4]
002b4e:  subb 0xfc18,0xff1e
002b52:  movb RL4,0xfc18
002b56:  movbz r4,RL4
002b58:  cmp r4,r2
002b5a:  jmpr cc_NC,0x002b86
002b5c:  movbz r4,0xfc18
002b60:  shl r4,#0x3
002b62:  mov r5,r4
002b64:  ashr r5,#0xf
002b66:  add r4,0x445e
002b6a:  addc r5,0x4460
002b6e:  add r4,#0x4
002b70:  addc r5,#0x0
002b72:  calls 0x0033e2
002b76:  mov 0xfe00,#0x42
002b7a:  nop
002b7c:  mov 0xfc88,r10
002b80:  mov 0xfc8a,r11
002b84:  jmpr cc_UC,0x002bba
002b86:  mov r4,0x445e
002b8a:  mov r5,0x4460
002b8e:  exts r5, #0x1
002b90:  mov r2,[r4]
002b92:  cmp r2,0xfc7e
002b96:  jmpr cc_NE,0x002ba8
002b98:  mov r2,#0xfffd
002b9c:  and 0xfc78,r2
002ba0:  mov r2,#0x9
002ba2:  or 0xfc78,r2
002ba6:  jmpr cc_UC,0x002bb6
002ba8:  mov r4,#0xfffc
002bac:  and 0xfc78,r4
002bb0:  mov r4,#0x8
002bb2:  or 0xfc78,r4
002bb6:  calls 0x000652
002bba:  mov r4,0xfc78
002bbe:  and r4,#0x10
002bc2:  jmpr cc_EQ,0x002bcc
002bc4:  mov r4,#0x10
002bc8:  or 0xfc78,r4
002bcc:  mov r6,[r0+]
002bce:  mov r7,[r0+]
002bd0:  rets

;;;; crc16_a001 @ 002bd2  callers: 000e06 001714
002bd2:  mov [-r0],r9
002bd4:  mov [-r0],r8
002bd6:  mov [-r0],r7
002bd8:  mov [-r0],r6
002bda:  mov r9,r12
002bdc:  mov r8,r15
002bde:  jmpr cc_UC,0x002c12
002be0:  mov r4,r13
002be2:  mov r5,r14
002be4:  add r13,#0x1
002be6:  addc r14,#0x0
002be8:  exts r5, #0x1
002bea:  movb RL3,[r4]
002bec:  movbz r7,RL3
002bee:  movb RL6,#0x0
002bf0:  mov r4,r9
002bf2:  xor r4,r7
002bf4:  and r4,#0x1
002bf6:  jmpr cc_EQ,0x002c04
002bf8:  mov r4,r9
002bfa:  shr r4,#0x1
002bfc:  xor r4,#0xa001
002c00:  mov r9,r4
002c02:  jmpr cc_UC,0x002c06
002c04:  shr r9,#0x1
002c06:  shr r7,#0x1
002c08:  addb RL6,#0x1
002c0a:  cmpb RL6,#0x8
002c0e:  jmpr cc_C,0x002bf0
002c10:  sub r8,#0x1
002c12:  cmp r8,#0x0
002c14:  jmpr cc_UGT,0x002be0
002c16:  mov r4,r9
002c18:  mov r6,[r0+]
002c1a:  mov r7,[r0+]
002c1c:  mov r8,[r0+]
002c1e:  mov r9,[r0+]
002c20:  rets

;;;; crc16_a001_byte @ 002c22  callers: 002810
002c22:  mov [-r0],r9
002c24:  exts r13, #0x1
002c26:  movb RL4,[r12]
002c28:  movbz r9,RL4
002c2a:  mov r15,#0x0
002c2c:  mov r4,[r14]
002c2e:  xor r4,r9
002c30:  and r4,#0x1
002c32:  jmpr cc_EQ,0x002c40
002c34:  mov r4,[r14]
002c36:  shr r4,#0x1
002c38:  xor r4,#0xa001
002c3c:  mov [r14],r4
002c3e:  jmpr cc_UC,0x002c46
002c40:  mov r4,[r14]
002c42:  shr r4,#0x1
002c44:  mov [r14],r4
002c46:  ashr r9,#0x1
002c48:  add r15,#0x1
002c4a:  cmp r15,#0x8
002c4e:  jmpr cc_C,0x002c2c
002c50:  mov r9,[r0+]
002c52:  rets

;;;; boot_check_programmed @ 002c54  callers: 0019c2
002c54:  movb RL4,0xbff2
002c58:  cmpb RL4,#0xf0
002c5c:  jmpr cc_NC,0x002c64
002c5e:  movb RL4,#0xff
002c62:  rets
002c64:  movb RL4,0xbff2
002c68:  cmpb RL4,#0xff
002c6c:  jmpr cc_NE,0x002c72
002c6e:  movb RL4,#0x1
002c70:  rets
002c72:  movb RL4,#0x0
002c74:  rets

;;;; boot_flash_region_blank @ 002c76  callers: 0007e0
002c76:  mov [-r0],r6
002c78:  mov r6,r12
002c7a:  cmpb RL6,#0x0
002c7c:  jmpr cc_NE,0x002c90
002c7e:  mov r12,#0x8000
002c82:  mov r13,#0x0
002c84:  mov r14,#0x8000
002c88:  mov r15,#0x0
002c8a:  calla cc_UC,0x002f20
002c8e:  jmpr cc_UC,0x002d16
002c90:  cmpb RL6,#0x1
002c92:  jmpr cc_NE,0x002cc8
002c94:  mov r12,#0x4000
002c98:  mov r13,#0x0
002c9a:  mov r14,#0x2000
002c9e:  mov r15,#0x0
002ca0:  calla cc_UC,0x002f20
002ca4:  cmpb RL4,#0x0
002ca6:  jmpr cc_NE,0x002cac
002ca8:  movb RL4,#0x0
002caa:  jmpr cc_UC,0x002d16
002cac:  mov r12,#0x6000
002cb0:  mov r13,#0x0
002cb2:  mov r14,#0x2000
002cb6:  mov r15,#0x0
002cb8:  calla cc_UC,0x002f20
002cbc:  cmpb RL4,#0x0
002cbe:  jmpr cc_NE,0x002cc4
002cc0:  movb RL4,#0x0
002cc2:  jmpr cc_UC,0x002d16
002cc4:  movb RL4,#0x1
002cc6:  jmpr cc_UC,0x002d16
002cc8:  cmpb RL6,#0x2
002cca:  jmpr cc_NE,0x002d0c
002ccc:  mov r12,#0x0
002cce:  mov r13,#0x1
002cd0:  mov r14,#0x0
002cd2:  mov r15,#0x1
002cd4:  calla cc_UC,0x002f20
002cd8:  cmpb RL4,#0x0
002cda:  jmpr cc_NE,0x002ce0
002cdc:  movb RL4,#0x0
002cde:  jmpr cc_UC,0x002d16
002ce0:  mov r12,#0x0
002ce2:  mov r13,#0x2
002ce4:  mov r14,#0x0
002ce6:  mov r15,#0x1
002ce8:  calla cc_UC,0x002f20
002cec:  cmpb RL4,#0x0
002cee:  jmpr cc_NE,0x002cf4
002cf0:  movb RL4,#0x0
002cf2:  jmpr cc_UC,0x002d16
002cf4:  mov r12,#0x0
002cf6:  mov r13,#0x3
002cf8:  mov r14,#0x0
002cfa:  mov r15,#0x1
002cfc:  calla cc_UC,0x002f20
002d00:  cmpb RL4,#0x0
002d02:  jmpr cc_NE,0x002d08
002d04:  movb RL4,#0x0
002d06:  jmpr cc_UC,0x002d16
002d08:  movb RL4,#0x1
002d0a:  jmpr cc_UC,0x002d16
002d0c:  cmpb RL6,#0x3
002d0e:  jmpr cc_NE,0x002d14
002d10:  movb RL4,#0x0
002d12:  jmpr cc_UC,0x002d16
002d14:  movb RL4,#0x0
002d16:  mov r6,[r0+]
002d18:  ret

;;;; boot_flash_region_erase @ 002d1a  callers: 0007e0
002d1a:  mov [-r0],r6
002d1c:  mov r6,r12
002d1e:  movb RL4,#0x65
002d22:  movb 0xfcd0,RL4
002d26:  movb RL5,#0xac
002d2a:  movb 0xfcd1,RL5
002d2e:  cmpb RL6,#0x0
002d30:  jmpr cc_NE,0x002d48
002d32:  mov r12,#0x8000
002d36:  mov r13,#0x0
002d38:  calls 0x0027fc
002d3c:  jnb 0xfd06.0x1,0x002d44
002d40:  movb RL4,#0x1
002d42:  jmpr cc_UC,0x002db6
002d44:  movb RL4,#0x0
002d46:  jmpr cc_UC,0x002db6
002d48:  cmpb RL6,#0x1
002d4a:  jmpr cc_NE,0x002d74
002d4c:  mov r12,#0x4000
002d50:  mov r13,#0x0
002d52:  calls 0x0027fc
002d56:  jb 0xfd06.0x1,0x002d5e
002d5a:  movb RL4,#0x0
002d5c:  jmpr cc_UC,0x002db6
002d5e:  mov r12,#0x6000
002d62:  mov r13,#0x0
002d64:  calls 0x0027fc
002d68:  jb 0xfd06.0x1,0x002d70
002d6c:  movb RL4,#0x0
002d6e:  jmpr cc_UC,0x002db6
002d70:  movb RL4,#0x1
002d72:  jmpr cc_UC,0x002db6
002d74:  cmpb RL6,#0x2
002d76:  jmpr cc_NE,0x002dac
002d78:  mov r12,#0x0
002d7a:  mov r13,#0x1
002d7c:  calls 0x0027fc
002d80:  jb 0xfd06.0x1,0x002d88
002d84:  movb RL4,#0x0
002d86:  jmpr cc_UC,0x002db6
002d88:  mov r12,#0x0
002d8a:  mov r13,#0x2
002d8c:  calls 0x0027fc
002d90:  jb 0xfd06.0x1,0x002d98
002d94:  movb RL4,#0x0
002d96:  jmpr cc_UC,0x002db6
002d98:  mov r12,#0x0
002d9a:  mov r13,#0x3
002d9c:  calls 0x0027fc
002da0:  jb 0xfd06.0x1,0x002da8
002da4:  movb RL4,#0x0
002da6:  jmpr cc_UC,0x002db6
002da8:  movb RL4,#0x1
002daa:  jmpr cc_UC,0x002db6
002dac:  cmpb RL6,#0x3
002dae:  jmpr cc_NE,0x002db4
002db0:  movb RL4,#0x0
002db2:  jmpr cc_UC,0x002db6
002db4:  movb RL4,#0x0
002db6:  mov r6,[r0+]
002db8:  ret

;;;; boot_addr_range_valid @ 002dba  callers: 000eda 00115c
002dba:  mov r4,r15
002dbc:  cmpb RL4,#0x0
002dbe:  jmpr cc_NE,0x002df6
002dc0:  mov r4,r12
002dc2:  mov r5,r13
002dc4:  mov r10,#0x8000
002dc8:  mov r11,#0x0
002dca:  sub r4,r10
002dcc:  subc r5,r11
002dce:  jmpr cc_C,0x002df2
002dd0:  mov r4,r14
002dd2:  movbz r10,RL4
002dd4:  mov r11,#0x0
002dd6:  mov r4,r12
002dd8:  mov r5,r13
002dda:  add r4,r10
002ddc:  addc r5,r11
002dde:  sub r4,#0x1
002de0:  subc r5,#0x0
002de2:  mov r10,#0xffef
002de6:  mov r11,#0x0
002de8:  sub r4,r10
002dea:  subc r5,r11
002dec:  jmpr cc_UGT,0x002df2
002dee:  movb RL4,#0x1
002df0:  ret
002df2:  movb RL4,#0x0
002df4:  ret
002df6:  mov r4,r15
002df8:  cmpb RL4,#0x2
002dfa:  jmpr cc_NE,0x002e30
002dfc:  mov r4,r12
002dfe:  mov r5,r13
002e00:  mov r10,#0x0
002e02:  mov r11,#0x1
002e04:  sub r4,r10
002e06:  subc r5,r11
002e08:  jmpr cc_C,0x002e2c
002e0a:  mov r4,r14
002e0c:  movbz r10,RL4
002e0e:  mov r11,#0x0
002e10:  mov r4,r12
002e12:  mov r5,r13
002e2c:  movb RL4,#0x0
002e2e:  ret
002e30:  mov r4,r15
002e32:  cmpb RL4,#0x1
002e34:  jmpr cc_NE,0x002e6c
002e36:  mov r4,r12
002e38:  mov r5,r13
002e3a:  mov r10,#0xfff0
002e3e:  mov r11,#0x0
002e40:  sub r4,r10
002e42:  subc r5,r11
002e44:  jmpr cc_C,0x002e68
002e46:  mov r4,r14
002e48:  movbz r10,RL4
002e4a:  mov r11,#0x0
002e4c:  mov r4,r12
002e4e:  mov r5,r13
002e50:  add r4,r10
002e52:  addc r5,r11
002e54:  sub r4,#0x1
002e56:  subc r5,#0x0
002e58:  mov r10,#0xfff7
002e5c:  mov r11,#0x0
002e5e:  sub r4,r10
002e60:  subc r5,r11
002e62:  jmpr cc_UGT,0x002e68
002e64:  movb RL4,#0x1
002e66:  ret
002e68:  movb RL4,#0x0
002e6a:  ret
002e6c:  movb RL4,#0x0
002e6e:  ret

;;;; boot_flash_write @ 002e70  callers: 000732 000eda 0010ca 000fca 000752
002e70:  mov [-r0],r15
002e72:  mov [-r0],r14
002e74:  mov [-r0],r13
002e76:  mov [-r0],r12
002e78:  movb RL4,#0x65
002e7c:  movb 0xfcd0,RL4
002e80:  movb RL5,#0xac
002e84:  movb 0xfcd1,RL5
002e88:  mov r12,[r0+#0x4]
002e8c:  mov r13,[r0]
002e8e:  mov r14,[r0+#0x2]
002e92:  movb RL3,[r0+#0x6]
002e96:  movbz r15,RL3
002e98:  calls 0x0027da
002e9c:  movb RL4,0xfcd2
002ea0:  cmpb RL4,#0xf0
002ea4:  jmpr cc_NE,0x002eb0
002ea6:  movb RL5,0xfcd3
002eaa:  cmpb RL5,#0x5a
002eae:  jmpr cc_EQ,0x002eb4
002eb0:  calls 0x0019ee
002eb4:  movb RL4,#0x0
002eb6:  bmov r4.0x0,0xfd06.0x0
002eba:  add r0,#0x8
002ebe:  ret

;;;; boot_read_mem @ 002ec0  callers: 00115c
002ec0:  mov [-r0],r9
002ec2:  mov [-r0],r8
002ec4:  mov [-r0],r7
002ec6:  mov [-r0],r6
002ec8:  mov r6,r14
002eca:  mov r8,r12
002ecc:  mov r9,r13
002ece:  mov r4,r12
002ed0:  mov r5,r13
002ed2:  mov r10,#0x7fff
002ed6:  mov r11,#0x0
002ed8:  sub r4,r10
002eda:  subc r5,r11
002edc:  jmpr cc_ULE,0x002ef6
002ede:  mov r4,r12
002ee0:  mov r5,r13
002ee2:  mov r10,#0x8000
002ee6:  mov r11,#0x10
002eea:  sub r4,r10
002eec:  subc r5,r11
002eee:  jmpr cc_NC,0x002ef6
002ef0:  add r8,#0x0
002ef2:  addc r9,#0x10
002ef6:  mov r7,#0x0
002ef8:  jmpr cc_UC,0x002f0e
002efa:  mov r4,r8
002efc:  mov r5,r9
002efe:  add r8,#0x1
002f00:  addc r9,#0x0
002f02:  exts r5, #0x1
002f04:  movb RL3,[r4]
002f06:  mov r4,r6
002f08:  add r6,#0x1
002f0a:  movb [r4],RL3
002f0c:  add r7,#0x1
002f0e:  mov r4,r15
002f10:  movbz r4,RL4
002f12:  cmp r7,r4
002f14:  jmpr cc_C,0x002efa
002f16:  mov r6,[r0+]
002f18:  mov r7,[r0+]
002f1a:  mov r8,[r0+]
002f1c:  mov r9,[r0+]
002f1e:  ret

;;;; boot_flash_blank_check @ 002f20  callers: 002c76
002f20:  mov [-r0],r9
002f22:  mov [-r0],r8
002f24:  mov [-r0],r7
002f26:  mov [-r0],r6
002f28:  sub r0,#0x2
002f2a:  mov r6,#0x0
002f2c:  mov r7,#0x0
002f2e:  mov [r0],0xffae
002f32:  mov 0xffae,#0x6d01
002f36:  srvwdt
002f3a:  mov r8,r12
002f3c:  mov r9,r13
002f3e:  mov r4,r12
002f40:  mov r5,r13
002f42:  mov r10,#0x7fff
002f46:  mov r11,#0x0
002f48:  sub r4,r10
002f4a:  subc r5,r11
002f4c:  jmpr cc_ULE,0x002f66
002f4e:  mov r4,r12
002f50:  mov r5,r13
002f52:  mov r10,#0x8000
002f56:  mov r11,#0x10
002f5a:  sub r4,r10
002f5c:  subc r5,r11
002f5e:  jmpr cc_NC,0x002f66
002f60:  add r8,#0x0
002f62:  addc r9,#0x10
002f66:  mov r4,r6
002f68:  mov r5,r7
002f6a:  add r6,#0x1
002f6c:  addc r7,#0x0
002f6e:  sub r4,r14
002f70:  subc r5,r15
002f72:  jmpr cc_NC,0x002f86
002f74:  mov r4,r8
002f76:  mov r5,r9
002f78:  add r8,#0x1
002f7a:  addc r9,#0x0
002f7c:  exts r5, #0x1
002f7e:  movb RL3,[r4]
002f80:  cmpb RL3,#0xff
002f84:  jmpr cc_EQ,0x002f66
002f86:  mov 0xffae,[r0]
002f8a:  srvwdt
002f8e:  sub r6,#0x1
002f90:  subc r7,#0x0
002f92:  mov r4,r6
002f94:  mov r5,r7
002f96:  sub r4,r14
002f98:  subc r5,r15
002f9a:  jmpr cc_NE,0x002fb2
002f9c:  sub r8,#0x1
002f9e:  subc r9,#0x0
002fa0:  mov r4,r8
002fa2:  mov r5,r9
002fa4:  exts r5, #0x1
002fa6:  movb RL3,[r4]
002fa8:  cmpb RL3,#0xff
002fac:  jmpr cc_NE,0x002fb2
002fae:  movb RL4,#0x1
002fb0:  jmpr cc_UC,0x002fb4
002fb2:  movb RL4,#0x0
002fb4:  add r0,#0x2
002fb6:  mov r6,[r0+]
002fb8:  mov r7,[r0+]
002fba:  mov r8,[r0+]
002fbc:  mov r9,[r0+]
002fbe:  ret

;;;; kwp_sa_delay_tick @ 003230  callers: 00323e
003230:  mov r4,0xfca6
003234:  jmpr cc_EQ,0x00323c
003236:  sub r4,#0x1
003238:  mov 0xfca6,r4
00323c:  rets

;;;; boot_main_loop @ 00323e  callers: 0019c2 000b02
00323e:  mov [-r0],r9
003240:  mov [-r0],r8
003242:  mov r0,#0xf686
003246:  bset 0xfd06.0x4
003248:  bclr 0xff10.0xb
00324a:  calla cc_UC,0x003384
00324e:  mov 0xfca0,0xfe52
003252:  mov r4,#0x4
003254:  mov 0xfc98,r4
003258:  mov r5,#0x2
00325a:  mov 0xfc9a,r5
00325e:  mov r2,#0x21
003262:  mov 0xfc9c,r2
003266:  mov r3,#0xfa
00326a:  mov 0xfc9e,r3
00326e:  mov r1,#0x1
003270:  mov 0xfca2,r1
003274:  bset 0xffcc.0x6
003276:  bset 0xffce.0x6
003278:  mov 0xfc6e,0xff1e
00327c:  movb RL4,#0x8
00327e:  movb 0xfc16,RL4
003282:  mov 0xffa0,#0xd
003286:  bset 0xffa0.0x7
003288:  mov 0xfc78,0xff1c
00328c:  bset 0xfd02.0xb
00328e:  calls 0x001d78
003292:  calls 0x001da6
003296:  mov r4,0xfe52
00329a:  sub r4,0xfca0
00329e:  cmp r4,#0xfa
0032a2:  jmpr cc_ULE,0x0032b8
0032a4:  mov r4,#0xfa
0032a8:  add 0xfca0,r4
0032ac:  sub 0xfc96,0xff1e
0032b0:  calla cc_UC,0x003396
0032b4:  add 0xfc98,0xff1e
0032b8:  jnb 0xfd00.0xb,0x0032c2
0032bc:  bclr 0xfd00.0xb
0032be:  calls 0x001e0c
0032c2:  mov r4,0xfc98
0032c6:  jmpa cc_NE,0x00336a
0032ca:  mov r5,#0x4
0032cc:  mov 0xfc98,r5
0032d0:  calls 0x001df2
0032d4:  add 0xfc9a,0xff1e
0032d8:  mov r4,0xfc9a
0032dc:  jmpa cc_NE,0x003346
0032e0:  mov r5,#0x2
0032e2:  mov 0xfc9a,r5
0032e6:  mov 0xffae,#0xf101
0032ea:  srvwdt
0032ee:  calls 0x003230
0032f2:  mov r4,0xfc6e
0032f6:  cmp r4,#0x8e
0032fa:  jmpa cc_NC,0x003344
0032fe:  cmp r9,#0x0
003300:  jmpa cc_NE,0x003340
003304:  jmpa cc_UC,0x00332e
003308:  mov 0xffae,#0xf101
00330c:  srvwdt
003310:  mov r8,0xfe52
003314:  jmpa cc_UC,0x00331a
003318:  nop
00331a:  mov r4,0xfe52
00331e:  sub r4,r8
003320:  cmp r4,#0x3a98
003324:  jmpa cc_C,0x003318
003328:  bclr 0xffcc.0x6
00332a:  calla cc_UC,0x003396
00332e:  mov r4,0xfc6e
003332:  cmp r4,#0x8e
003336:  jmpa cc_C,0x003308
00333a:  srst
00333e:  jmpr cc_UC,0x00333a
003340:  sub r9,#0x1
003342:  jmpr cc_UC,0x003346
003344:  mov r9,#0x0
003346:  add 0xfc9c,0xff1e
00334a:  mov r4,0xfc9c
00334e:  jmpr cc_NE,0x003358
003350:  mov r5,#0x20
003354:  mov 0xfc9c,r5
003358:  add 0xfc9e,0xff1e
00335c:  mov r4,0xfc9e
003360:  jmpr cc_NE,0x00336a
003362:  mov r5,#0xfa
003366:  mov 0xfc9e,r5
00336a:  bcmp 0xff6e.0x7,0xff6e.0x6
00336e:  jmpr cc_NC,0x003372
003370:  trap #0x0000ac
003372:  bcmp 0xff6c.0x7,0xff6c.0x6
003376:  jmpr cc_NC,0x00337a
003378:  trap #0x0000a8
00337a:  calls 0x002810
00337e:  jmpa cc_UC,0x003296

;;;; boot_stub_ret_3382 @ 003382  callers: 
003382:  ret

;;;; boot_t1_init @ 003384  callers: 00323e
003384:  mov 0xfe56,#0x0
003388:  mov 0xff9e,#0x0
00338c:  and 0xff50,#0xff
003390:  or 0xff50,#0x4300
003394:  ret

;;;; boot_adc_key_sample @ 003396  callers: 00323e
003396:  push r5
003398:  jb 0xffa0.0x8,0x0033cc
00339c:  mov r5,#0x3ff
0033a0:  and r5,0xfea0
0033a4:  add 0xfc6c,r5
0033a8:  bclr 0xffa0.0x7
0033aa:  bset 0xffa0.0x7
0033ac:  addb 0xfc16,0xff1e
0033b0:  movb RL5,0xfc16
0033b4:  cmpb RL5,#0x0
0033b6:  jmpr cc_UGT,0x0033cc
0033b8:  mov r5,0xfc6c
0033bc:  shr r5,#0x3
0033be:  mov 0xfc6e,r5
0033c2:  movb RL5,#0x8
0033c4:  movb 0xfc16,RL5
0033c8:  mov 0xfc6c,0xff1c
0033cc:  pop r5
0033ce:  ret

;;;; boot_svc_stub_rets @ 0033d0  callers: 
0033d0:  rets

;;;; boot_svc_stub_clear_byte @ 0033d2  callers: 
0033d2:  movb RL4,#0x0
0033d4:  exts r13, #0x1
0033d6:  movb [r12],RL4
0033d8:  mov r4,#0x0
0033da:  rets

;;;; far_call_trampoline @ 0033dc  callers: 000816 000416 00043a 001e0c 0019c2 000b02 000652 000452 000400 00089c 000d6a 00115c
0033dc:  push r5
0033de:  push r4
0033e0:  rets

;;;; load_far_ptr @ 0033e2  callers: 000e06 0004b8 002810
0033e2:  exts r5, #0x1
0033e4:  mov r10,[r4]
0033e6:  add r4,#0x2
0033e8:  addc r5,#0x0
0033ea:  exts r5, #0x1
0033ec:  mov r11,[r4]
0033ee:  rets

;;;; lib_near_to_far @ 0033f0  callers: 001714

;;;; asc0_rx_isr @ 003406  callers: 
003406:  scxt 0xfe10,#0xfcd6
00340a:  nop
00340c:  bclr 0xff6e.0x7
00340e:  movbz r3,0xfc66
003412:  cmp r3,#0x6
003414:  jmpr cc_ULE,0x003418
003416:  mov r3,#0x6
003418:  shl r3,#0x1
00341a:  exts 0x0, #0x2
00341e:  mov r3,[r3+#0x3ba]
003422:  calli cc_UC,[r3]
003424:  pop 0xfe10
003426:  reti

;;;; asc0_rx_st0_line_busy @ 003428  callers: 
003428:  bclr 0xff6e.0x6
00342a:  bclr 0xffb0.0x4
00342c:  mov r3,0xfc96
003430:  mov 0xfcac,r3
003434:  bor 0xfd04.0xb,0xfd00.0xb
003438:  bmov 0xfd00.0xb,0xfd02.0xb
00343c:  ret

;;;; asc0_rx_st1_store_byte @ 00343e  callers: 
00343e:  movb 0xfc65,0xfeb2
003442:  movb RL4,#0x2
003444:  movb 0xfc66,RL4
003448:  bor 0xfd04.0xb,0xfd00.0xb
00344c:  bmov 0xfd00.0xb,0xfd02.0xb
003450:  ret

;;;; asc0_rx_st2_discard @ 003452  callers: 
003452:  movb RL4,0xfeb2
003456:  movb RL4,#0x0
003458:  movb 0xfc66,RL4
00345c:  ret

;;;; asc0_rx_st3_first_byte @ 00345e  callers: 
00345e:  movb 0xfc65,0xfeb2
003462:  bset 0xfd06.0xf
003464:  movb RL4,#0x4
003466:  movb 0xfc66,RL4
00346a:  bor 0xfd04.0xb,0xfd00.0xb
00346e:  bmov 0xfd00.0xb,0xfd02.0xb
003472:  ret

;;;; asc0_rx_hdr @ 003474  callers: 
003474:  mov r3,0xfc96
003478:  bset 0xfd08.0x0
00347a:  jnb 0xfd06.0xf,0x003488
00347e:  bclr 0xfd06.0xf
003480:  bor 0xfd04.0xb,0xfd00.0xb
003484:  bmov 0xfd00.0xb,0xfd02.0xb
003488:  mov r4,r3
00348a:  sub r4,0xfcac
00348e:  jnb 0xfdfe.0x2,0x003498
003492:  cmp r4,#0x1e
003496:  jmpr cc_NC,0x00349e
003498:  cmp r4,#0xc8
00349c:  jmpr cc_C,0x0034ac
00349e:  movb RL0,0xff1c
0034a2:  movb RH0,0xff1c
0034a6:  movb RL1,0xfeb2
0034aa:  jmpr cc_UC,0x0034fe
0034ac:  movb RL0,RH0
0034ae:  movb RH0,RL1
0034b0:  movb RL1,0xfeb2
0034b4:  cmpb RL1,#0xf1
0034b8:  jmpr cc_NE,0x0034fe
0034ba:  movb RH1,RH0
0034bc:  addb RH1,RL1
0034be:  addb RH1,RL0
0034c0:  jnb 0xfdfe.0x2,0x0034d8
0034c4:  cmpb RH0,#0x33
0034c8:  jmpr cc_NE,0x0034fe
0034ca:  movb RL4,RL0
0034cc:  andb RL4,#0xc0
0034d0:  cmpb RL4,#0xc0
0034d4:  jmpr cc_NE,0x0034fe
0034d6:  jmpr cc_UC,0x0034e4
0034d8:  movb RL4,RL0
0034da:  andb RL4,#0xc0
0034de:  cmpb RL4,#0x80
0034e2:  jmpr cc_NE,0x0034fe
0034e4:  andb RL0,#0x3f
0034e8:  jmpr cc_EQ,0x0034fe
0034ea:  cmpb RL0,#0x3f
0034ee:  jmpr cc_UGT,0x0034fe
0034f0:  movb RL4,#0x5
0034f2:  movb 0xfc66,RL4
0034f6:  movb 0xfc5c,RL0
0034fa:  mov r2,#0xfc1d
0034fe:  mov 0xfcac,r3
003502:  ret

;;;; asc0_rx_data @ 003504  callers: 
003504:  mov r3,0xfc96
003508:  mov r4,r3
00350a:  sub r4,0xfcac
00350e:  jnb 0xfdfe.0x2,0x003518
003512:  cmp r4,#0x1e
003516:  jmpr cc_NC,0x00351e
003518:  cmp r4,#0xc8
00351c:  jmpr cc_C,0x003532
00351e:  movb RL4,#0x4
003520:  movb 0xfc66,RL4
003524:  movb RL0,0xff1c
003528:  movb RH0,0xff1c
00352c:  movb RL1,0xfeb2
003530:  jmpr cc_UC,0x0035a2
003532:  cmpb RL0,#0x0
003534:  jmpr cc_EQ,0x003540
003536:  movb [r2],0xfeb2
00353a:  addb RH1,[r2+]
00353c:  subb RL0,#0x1
00353e:  jmpr cc_UC,0x0035a2
003540:  movb RL4,#0x4
003542:  movb 0xfc66,RL4
003546:  movb RL4,0xfeb2
00354a:  cmpb RH1,RL4
00354c:  jmpr cc_EQ,0x003558
00354e:  movb RH0,0xff1c
003552:  movb RL1,0xff1c
003556:  jmpr cc_UC,0x0035a2
003558:  jnb 0xfdfe.0x2,0x003564
00355c:  cmpb RH0,#0x33
003560:  jmpr cc_EQ,0x003574
003562:  jmpr cc_UC,0x003592
003564:  cmpb RH0,#0x7a
003568:  jmpr cc_EQ,0x003574
00356a:  cmpb RH0,#0xff
00356e:  jmpr cc_NE,0x003592
003570:  jnb 0xfdfe.0x1,0x003592
003574:  bset 0xfd06.0xd
003576:  bclr 0xfd08.0x0
003578:  bclr 0xffb0.0x4
00357a:  bclr 0xff6e.0x6
00357c:  cmpb RH0,#0xff
003580:  jmpr cc_NE,0x00358e
003582:  movb RH0,0xff1c
003586:  movb RL1,0xff1c
00358a:  bset 0xfd06.0x5
00358c:  jmpr cc_UC,0x003590
00358e:  bclr 0xfd06.0x5
003590:  jmpr cc_UC,0x00359a
003592:  movb RH0,0xff1c
003596:  movb RL1,0xff1c
00359a:  bor 0xfd04.0xb,0xfd00.0xb
00359e:  bmov 0xfd00.0xb,0xfd02.0xb
0035a2:  mov 0xfcac,r3
0035a6:  ret

;;;; asc0_rx_st6_null @ 0035a8  callers: 003406
0035a8:  ret

;;;; asc0_tx_isr @ 0035aa  callers: 
0035aa:  scxt 0xfe10,#0xfcd6
0035ae:  nop
0035b0:  bclr 0xff6c.0x7
0035b2:  movbz r3,0xfc67
0035b6:  cmp r3,#0x7
0035b8:  jmpr cc_ULE,0x0035bc
0035ba:  mov r3,#0x7
0035bc:  shl r3,#0x1
0035be:  exts 0x0, #0x2
0035c2:  mov r3,[r3+#0x3c8]
0035c6:  calli cc_UC,[r3]
0035c8:  pop 0xfe10
0035ca:  reti

;;;; asc0_tx_st0_to_rx @ 0035cc  callers: 
0035cc:  bclr 0xff6c.0x6
0035ce:  bset 0xff6e.0x6
0035d0:  bset 0xffb0.0x4
0035d2:  ret

;;;; asc0_tx_st1_init_done @ 0035d4  callers: 
0035d4:  bclr 0xff6c.0x6
0035d6:  jb 0xfdfe.0x2,0x0035de
0035da:  bset 0xfd06.0xf
0035dc:  jmpr cc_UC,0x0035e0
0035de:  bclr 0xfd06.0xf
0035e0:  movb RL4,#0x2
0035e2:  movb 0xfc67,RL4
0035e6:  bset 0xff6e.0x6
0035e8:  bset 0xffb0.0x4
0035ea:  ret

;;;; asc0_tx_st2_target @ 0035ec  callers: 
0035ec:  mov 0xfeb0,#0xf1
0035f0:  movb RH1,0xfc5c
0035f4:  addb RH1,#0x71
0035f8:  movb RL4,#0x3
0035fa:  movb 0xfc67,RL4
0035fe:  ret

;;;; asc0_tx_st3_source @ 003600  callers: 
003600:  jnb 0xfdfe.0x2,0x00360e
003604:  movb 0xfeb0,0xfc6a
003608:  addb RH1,0xfc6a
00360c:  jmpr cc_UC,0x003616
00360e:  mov 0xfeb0,#0x7a
003612:  addb RH1,#0x7a
003616:  movb RL4,#0x4
003618:  movb 0xfc67,RL4
00361c:  mov r2,#0xfc1d
003620:  movb RL0,0xfc5c
003624:  ret

;;;; asc0_tx_st4_data @ 003626  callers: 
003626:  movb RL4,[r2]
003628:  movbz 0xfeb0,RL4
00362c:  addb RH1,[r2+]
00362e:  subb RL0,#0x1
003630:  jmpr cc_NE,0x003638
003632:  movb RL4,#0x5
003634:  movb 0xfc67,RL4
003638:  ret

;;;; asc0_tx_st5_checksum @ 00363a  callers: 
00363a:  movbz 0xfeb0,RH1
00363e:  movb RL4,#0x6
003640:  movb 0xfc67,RL4
003644:  ret

;;;; kwp_tx_st6_frame_done @ 003646  callers: 
003646:  bclr 0xff6c.0x6
003648:  mov r3,0xfc96
00364c:  mov 0xfcac,r3
003650:  movb RL4,#0x2
003652:  movb 0xfc67,RL4
003656:  movb RL0,0xff1c
00365a:  movb RH0,0xff1c
00365e:  movb RL1,0xff1c
003662:  bset 0xff6e.0x6
003664:  bset 0xffb0.0x4
003666:  bor 0xfd04.0xb,0xfd00.0xb
00366a:  bmov 0xfd00.0xb,0xfd02.0xb
00366e:  ret

;;;; kwp_tx_st7_idle @ 003670  callers: 0035aa
003670:  ret

;;;; isr_trap61_kwp_rx_hdr_reset @ 003672  callers: 000184
003672:  scxt 0xfe10,#0xfcd6
003676:  nop
003678:  movb RL0,0xff1c
00367c:  movb RH0,0xff1c
003680:  movb RL1,0xff1c
003684:  bclr 0xfd06.0xe
003686:  pop 0xfe10
003688:  reti

;;;; isr_vec02_nmi_boot @ 00368a  callers: 
00368a:  jmpr cc_UC,0x00369a

;;;; isr_vec04_stkof_boot @ 00368e  callers: 
00368e:  jmpr cc_UC,0x00369a

;;;; isr_vec06_stkuf_boot @ 003692  callers: 
003692:  jmpr cc_UC,0x00369a

;;;; isr_vec0a_classb_boot @ 003696  callers: 
003696:  jmpr cc_UC,0x00369a

;;;; boot_hwtrap_record_reset @ 00369a  callers: 
00369a:  mov 0xfe06,#0x3
00369e:  mov 0xfe0c,0xffac
0036a2:  mov 0xe7fe,0xfe0c
0036a6:  mov 0xffae,#0xff00
0036aa:  srvwdt
0036ae:  mov 0xfe0c,#0xff
0036b2:  add 0xfe0c,0xff1e
0036b6:  jmpr cc_NE,0x0036b2
0036b8:  srst
0036bc:  ret

;;;; boot_ecu_id_strings @ 003f20  callers: 
