
//////// isr_vec01_reserved_hang @ 110214  size 4
// callers: 

/* [high/b03] app vector 0x01 (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec01_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec02_nmi_app_unused @ 110218  size 4
// callers: 

/* [high/b03] app vector 0x02: JMPS self; unreachable (boot vector 2 handled in boot block) */

void isr_vec02_nmi_app_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec03_reserved_hang @ 11021c  size 4
// callers: 

/* [high/b03] app vector 0x03 (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec03_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec04_stkof_app_unused @ 110220  size 4
// callers: 

/* [high/b03] app vector 0x04: JMPS self; unreachable (boot vector 4 handled in boot block) */

void isr_vec04_stkof_app_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec05_reserved_hang @ 110224  size 4
// callers: 

/* [high/b03] app vector 0x05 (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec05_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec07_reserved_hang @ 11022c  size 4
// callers: 

/* [high/b03] app vector 0x07 (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec07_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec08_reserved_hang @ 110230  size 4
// callers: 

/* [high/b03] app vector 0x08 (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec08_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec09_reserved_hang @ 110234  size 4
// callers: 

/* [high/b03] app vector 0x09 (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec09_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec0b_reserved_hang @ 11023c  size 4
// callers: 

/* [high/b03] app vector 0x0B (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec0b_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec0c_reserved_hang @ 110240  size 4
// callers: 

/* [high/b03] app vector 0x0C (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec0c_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec0d_reserved_hang @ 110244  size 4
// callers: 

/* [high/b03] app vector 0x0D (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec0d_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec0e_reserved_hang @ 110248  size 4
// callers: 

/* [high/b03] app vector 0x0E (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec0e_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec0f_reserved_hang @ 11024c  size 4
// callers: 

/* [high/b03] app vector 0x0F (reserved trap): JMPS self; no TRAP uses it, WDT reset if entered */

void isr_vec0f_reserved_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec10_cc0_redirect @ 110250  size 4
// callers: 

/* [high/b03] app vector 0x10: JMPS 0x1164EC */

void isr_vec10_cc0_redirect(void)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  byte bVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  ushort uVar11;
  ushort in_r2;
  ushort in_r3;
  short in_r4;
  short sVar12;
  undefined2 in_MDH;
  undefined2 in_MDL;
  undefined2 in_MDC;
  
  uVar11 = CCM0;
  CCM0 = uVar11 & 0xfff8;
  uVar11 = P2;
  if ((uVar11 & 1) == 0) {
    uVar11 = CCM0;
    if ((uVar11 & 8) != 0) {
      uVar11 = knk_window_start_ticks;
      bVar7 = knock_win_tooth;
      puVar8 = (undefined1 *)(bVar7 + 0x1e);
      if (0x78 < puVar8) {
        puVar8 = (undefined1 *)(bVar7 - 0x5a);
      }
      knock_win_tooth = (char)puVar8;
      puVar9 = puVar8 + ((uVar11 >> 4) - 1);
      if (0x78 < puVar9) {
        puVar9 = puVar8 + ((uVar11 >> 4) - 0x79);
      }
      CC0 = puVar9;
      uVar11 = CCM0;
      CCM0 = uVar11 & 0xfff0 | 6;
      if ((sync_nocam_phase_enable != '\0') && (uVar11 = os_flags, (uVar11 & 8) != 0)) {
        uVar11 = os_flags;
        os_flags = uVar11 & 0xfff7;
        cVar1 = knock_win_cyl;
        bVar7 = cVar1 + 2;
        if (3 < bVar7) {
          bVar7 = cVar1 - 2;
        }
        knock_win_cyl = bVar7;
      }
      uVar11 = P2;
      P2 = uVar11 & 0xfffe;
      uVar11 = T0;
      if (((uVar11 < 0x29) && (0xf < uVar11)) &&
         ((cVar1 = knock_win_tooth, cVar1 != '-' ||
          ((cVar1 = knock_win_cyl, cVar1 != '\0' && (cVar1 != '\x02')))))) {
        isr_vec66_trap_fatal_reset();
      }
      cVar1 = knock_win_cyl;
      bVar7 = cVar1 + 1;
      if (3 < bVar7) {
        bVar7 = 0;
      }
      knock_win_cyl = bVar7;
      uVar3 = os_flags;
      uVar4 = ssc_req_mask;
      uVar11 = os_flags;
      os_flags = uVar11 & 0xfffb | ((uVar4 & 0x40) >> 6) << 2;
      knk_spi_frame = 0x46;
      bVar7 = knk_chip_channel;
      DAT_00f728 = bVar7 & 0x1f | 0xe0;
      bVar7 = knk_chip_freq;
      DAT_00f729 = bVar7 & 0x3f;
      bVar7 = knk_chip_gain;
      DAT_00f72a = bVar7 & 0x3f | 0x80;
      bVar7 = knk_chip_int_tc;
      DAT_00f72b = bVar7 & 0x1f | 0xc0;
      uVar11 = ssc_state_flags;
      ssc_state_flags = uVar11 | 2;
      uVar11 = ssc_req_mask;
      ssc_req_mask = uVar11 & 0xffbf;
      uVar11 = ssc_req_mask;
      ssc_req_mask = uVar11 | 0x4000;
      uVar11 = ssc_state_flags;
      if ((uVar11 & 0x4000) == 0) {
        uVar11 = SSCTIC;
        SSCTIC = uVar11 & 0xff3f | 0xc0;
      }
      uVar11 = adc_inject_req;
      adc_inject_req = uVar11 | 0x4000;
      __atomic(3);
      uVar11 = DAT_00fd68;
      if ((uVar11 & 2) == 0) {
        uVar11 = DAT_00fd68;
        DAT_00fd68 = uVar11 | 2;
        uVar11 = ADEIC;
        ADEIC = uVar11 | 0x80;
      }
      uVar4 = os_task_overrun;
      uVar11 = os_task_pending;
      uVar5 = os_task_overrun;
      os_task_overrun = uVar5 & 0xbfff | uVar4 & 0x4000 | uVar11 & 0x4000;
      uVar3 = os_task_pending;
      uVar4 = os_task_enable;
      uVar11 = os_task_pending;
      os_task_pending = uVar11 & 0xbfff | uVar4 & 0x4000;
      return;
    }
    sVar12 = CC15;
    sVar2 = T0;
    sVar6 = CC0;
    if (sVar2 == sVar6) {
      uVar11 = os_flags;
      os_flags = uVar11 & 0xffbf;
    }
    else {
      uVar11 = os_flags;
      os_flags = uVar11 | 0x40;
      sVar12 = CC15;
    }
    sVar6 = CC15;
    sVar2 = crank_tooth_time_prev;
    puVar8 = (undefined1 *)(sVar6 - sVar2);
    sVar2 = CC15;
    if ((sVar6 == sVar2) && (0x1d < puVar8)) {
      crank_tooth_period = puVar8;
    }
    else {
      puVar8 = (undefined1 *)crank_tooth_period;
    }
    *(undefined2 *)(puVar8 + -2) = in_MDC;
    *(undefined2 *)(puVar8 + -4) = in_MDH;
    *(undefined2 *)(puVar8 + -6) = in_MDL;
    uVar11 = os_flags;
    if ((uVar11 & 0x20) == 0) {
      in_r2 = in_r2 & 0xf;
      uVar11 = os_flags;
      if ((uVar11 & 0x40) == 0) {
        in_r2 = in_r2 + 0x10;
      }
    }
    puVar9 = (undefined1 *)(undefined1 *)((uint)in_r2 * ZEXT24(puVar8 + -6));
    if ((short)((uint)in_r2 * ZEXT24(puVar8 + -6) >> 0x10) != 0) {
      puVar9 = (undefined1 *)((short)&os_cal_programmed_word + 1);
    }
    uVar11 = (ushort)puVar9 >> 4;
    uVar4 = os_flags;
    if ((uVar4 & 0x20) != 0) {
      uVar4 = os_flags;
      os_flags = uVar4 & 0xffdf;
      sVar12 = CC0;
    }
    CC0 = uVar11 + sVar12;
    uVar4 = CCM0;
    CCM0 = uVar4 & 0xfff0 | 0xd;
    puVar8 = (undefined1 *)T1;
    if ((undefined1 *)(uVar11 + sVar12 + 6) == puVar8 ||
        (short)((uVar11 + sVar12 + 6) - (short)puVar8) < 0) {
      uVar11 = P2;
      P2 = uVar11 | 1;
      uVar11 = CC0IC;
      CC0IC = uVar11 | 0x80;
      return;
    }
    return;
  }
  uVar11 = CCM0;
  if ((uVar11 & 8) == 0) {
    uVar11 = os_flags;
    if ((uVar11 & 0x20) == 0) {
      sVar12 = CC15;
      sVar2 = T0;
      sVar6 = CC0;
      if (sVar2 == sVar6) {
        uVar11 = os_flags;
        os_flags = uVar11 & 0xffbf;
      }
      else {
        uVar11 = os_flags;
        os_flags = uVar11 | 0x40;
        sVar12 = CC15;
      }
      sVar6 = CC15;
      sVar2 = crank_tooth_time_prev;
      puVar8 = (undefined1 *)(sVar6 - sVar2);
      sVar2 = CC15;
      if ((sVar6 == sVar2) && (0x1d < puVar8)) {
        crank_tooth_period = puVar8;
      }
      else {
        puVar8 = (undefined1 *)crank_tooth_period;
      }
      *(undefined2 *)(puVar8 + -2) = in_MDC;
      *(undefined2 *)(puVar8 + -4) = in_MDH;
      *(undefined2 *)(puVar8 + -6) = in_MDL;
      uVar11 = os_flags;
      if ((uVar11 & 0x20) == 0) {
        in_r3 = in_r3 & 0xf;
        uVar11 = os_flags;
        if ((uVar11 & 0x40) == 0) {
          in_r3 = in_r3 + 0x10;
        }
      }
      puVar9 = (undefined1 *)(undefined1 *)((uint)in_r3 * ZEXT24(puVar8 + -6));
      if ((short)((uint)in_r3 * ZEXT24(puVar8 + -6) >> 0x10) != 0) {
        puVar9 = (undefined1 *)((short)&os_cal_programmed_word + 1);
      }
      uVar11 = os_flags;
      if ((uVar11 & 0x20) != 0) {
        uVar11 = os_flags;
        os_flags = uVar11 & 0xffdf;
        sVar12 = CC0;
      }
      CC0 = ((ushort)puVar9 >> 4) + sVar12;
      puVar10 = (undefined1 *)(((ushort)puVar9 >> 4) + sVar12 + 6);
      uVar11 = CCM0;
      CCM0 = uVar11 & 0xfff0 | 0xd;
    }
    else {
      uVar11 = in_r3 - in_r2;
      sVar2 = CC15;
      sVar12 = crank_tooth_time_prev;
      puVar8 = (undefined1 *)(sVar2 - sVar12);
      sVar12 = CC15;
      if ((sVar2 == sVar12) && (0x1d < puVar8)) {
        crank_tooth_period = puVar8;
      }
      else {
        puVar8 = (undefined1 *)crank_tooth_period;
      }
      *(undefined2 *)(puVar8 + -2) = in_MDC;
      *(undefined2 *)(puVar8 + -4) = in_MDH;
      *(undefined2 *)(puVar8 + -6) = in_MDL;
      uVar4 = os_flags;
      if ((uVar4 & 0x20) == 0) {
        uVar11 = uVar11 & 0xf;
        uVar4 = os_flags;
        if ((uVar4 & 0x40) == 0) {
          uVar11 = uVar11 + 0x10;
        }
      }
      puVar9 = (undefined1 *)(undefined1 *)((uint)uVar11 * ZEXT24(puVar8 + -6));
      if ((short)((uint)uVar11 * ZEXT24(puVar8 + -6) >> 0x10) != 0) {
        puVar9 = (undefined1 *)((short)&os_cal_programmed_word + 1);
      }
      uVar11 = os_flags;
      if ((uVar11 & 0x20) != 0) {
        uVar11 = os_flags;
        os_flags = uVar11 & 0xffdf;
        in_r4 = CC0;
      }
      CC0 = ((ushort)puVar9 >> 4) + in_r4;
      puVar10 = (undefined1 *)(((ushort)puVar9 >> 4) + in_r4 + 6);
      uVar11 = CCM0;
      CCM0 = uVar11 & 0xfff0 | 0xd;
    }
    puVar8 = (undefined1 *)T1;
    if (puVar10 == puVar8 || (short)puVar10 - (short)puVar8 < 0) {
      uVar11 = P2;
      P2 = uVar11 & 0xfffe;
      uVar11 = CC0IC;
      CC0IC = uVar11 | 0x80;
      return;
    }
    return;
  }
  bVar7 = knock_win_tooth;
  sVar12 = (ushort)bVar7 + (in_r3 >> 4);
  puVar8 = (undefined1 *)(sVar12 - 1);
  if ((undefined1 *)0x78 < puVar8) {
    puVar8 = (undefined1 *)(sVar12 + -0x79);
  }
  puVar9 = (undefined1 *)T0;
  if (puVar9 < puVar8) {
    if (0x3b < (ushort)((short)puVar8 - (short)puVar9)) goto LAB_11652e;
  }
  else if (-0x3d < (short)puVar8 - (short)puVar9) {
LAB_11652e:
    uVar11 = os_flags;
    os_flags = uVar11 | 0x20;
    uVar11 = CC0IC;
    CC0IC = uVar11 | 0x80;
    goto LAB_116554;
  }
  uVar11 = CCM0;
  CCM0 = uVar11 & 0xfff0 | 6;
  CC0 = puVar8;
  puVar9 = (undefined1 *)T0;
  if (puVar9 < puVar8) {
    if ((ushort)((short)puVar8 - (short)puVar9) < 0x3c) goto LAB_116554;
  }
  else if ((short)puVar8 - (short)puVar9 < -0x3c) goto LAB_116554;
  uVar11 = CC0IC;
  CC0IC = uVar11 | 0x80;
LAB_116554:
  uVar11 = CCM0;
  CCM0 = uVar11 & 0xfff0 | 6;
  return;
}



//////// isr_vec11_cc1_redirect @ 110254  size 4
// callers: 

/* [high/b03] app vector 0x11: JMPS 0x114E86 */

void isr_vec11_cc1_redirect(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  undefined1 *puVar8;
  ushort uVar9;
  ushort unaff_r7;
  undefined2 in_MDH;
  undefined2 in_MDL;
  undefined2 in_MDC;
  
  uVar6 = PSW;
  PSW = 0xa800;
  uVar9 = CCM0;
  CCM0 = uVar9 & 0xff0f;
  uVar9 = ign_coil_a_flags;
  if ((uVar9 & 0x400) != 0) {
    out_ign_a_test_pulse(uVar6);
    return;
  }
  uVar9 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar9 & 0xfdff;
  uVar9 = ign_coil_a_flags;
  if ((uVar9 & 0x100) != 0) {
    PSW = uVar6;
    uVar6 = PSW;
    uVar6 = PSW;
    uVar6 = PSW;
    return;
  }
  uVar9 = ign_coil_dwell_flags;
  if ((uVar9 & 2) == 0) {
    ign_coil_a_anchor_tooth = 0x5a;
    puVar8 = (undefined1 *)0x13;
    ign_coil_a_ref_tooth = 0x13;
    uVar9 = ign_coil_a_flags;
    if ((uVar9 & 0x8000) == 0) {
      bVar1 = ign_adv_isr_k0;
    }
    else {
      bVar1 = ign_adv_isr_k2;
    }
    uVar9 = (ushort)bVar1;
  }
  else {
    ign_coil_a_anchor_tooth = 0x1e;
    puVar8 = (undefined1 *)0x4f;
    ign_coil_a_ref_tooth = 0x4f;
    uVar9 = ign_coil_a_flags;
    if ((uVar9 & 0x8000) == 0) {
      bVar1 = ign_adv_isr_k2;
      uVar9 = (ushort)bVar1;
    }
    else {
      bVar1 = ign_adv_isr_k0;
      uVar9 = (ushort)bVar1;
    }
  }
  *(undefined2 *)(puVar8 + -2) = in_MDC;
  *(undefined2 *)(puVar8 + -4) = in_MDH;
  *(undefined2 *)(puVar8 + -6) = in_MDL;
  if (ign_spark_cut_test != '\0') {
    sVar7 = CC1;
    sVar4 = ign_coil_a_anchor_tooth;
    if ((sVar7 == sVar4) && (unaff_r7 == DAT_11061a)) {
      if (ign_spark_cut_test_1 == '\0') {
        bVar1 = DAT_00f75b;
        cVar2 = DAT_00f75b;
        DAT_00f75b = cVar2 + '\x01';
        if (*(char *)((uint3)(bVar1 + 0xa3e5) + 0x100000) == '\0') {
          uVar9 = ign_coil_a_flags;
          ign_coil_a_flags = uVar9 | 0x2000;
LAB_11535c:
          uVar9 = P2;
          P2 = uVar9 & 0xfffd;
          uVar9 = ign_coil_a_flags;
          if ((uVar9 & 0x80) == 0) {
            uVar9 = ign_coil_dwell_flags;
            ign_coil_dwell_flags = uVar9 & 0xfffd;
          }
          else {
            uVar6 = ign_coil_dwell_flags;
            uVar9 = ign_coil_dwell_flags;
            uVar5 = ign_coil_dwell_flags;
            ign_coil_dwell_flags = uVar5 & 0xfffd | ((uVar9 & 2) >> 1 ^ 1) << 1;
          }
          uVar9 = ign_coil_dwell_flags;
          if ((uVar9 & 2) == 0) {
            CC1 = 0x5a;
          }
          else {
            CC1 = 0x1e;
          }
          uVar9 = CCM0;
          CCM0 = uVar9 & 0xff0f | 0x60;
          out_ign_a_state_exit();
          return;
        }
      }
      else {
        cVar2 = DAT_00f75a;
        DAT_00f75a = cVar2 + '\x01';
        bVar1 = DAT_00f75a;
        bVar3 = DAT_00f75a;
        if (ign_spark_cut_test_2 == bVar3 || ign_spark_cut_test_2 < bVar1) {
          DAT_00f75a = 0;
          uVar9 = ign_coil_a_flags;
          ign_coil_a_flags = uVar9 | 0x2000;
          goto LAB_11535c;
        }
      }
    }
  }
  uVar5 = ign_coil_a_flags;
  ign_coil_a_flags = uVar5 & 0xdfff;
  if (unaff_r7 == 0) {
    unaff_r7 = DAT_11061a;
  }
  ign_coil_a_adv16 = uVar9 << 4;
                    /* WARNING: Could not recover jumptable at 0x114f58. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)unaff_r7 | 0x110000))();
  return;
}



//////// isr_vec12_cc2_redirect @ 110258  size 4
// callers: 

/* [high/b03] app vector 0x12: JMPS 0x115432 */

void isr_vec12_cc2_redirect(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  undefined1 *puVar8;
  ushort uVar9;
  ushort unaff_r8;
  undefined2 in_MDH;
  undefined2 in_MDL;
  undefined2 in_MDC;
  
  uVar6 = PSW;
  PSW = 0xa800;
  uVar9 = CCM0;
  CCM0 = uVar9 & 0xf0ff;
  uVar9 = ign_coil_a_flags;
  if ((uVar9 & 0x400) != 0) {
    out_ign_b_test_pulse(uVar6);
    return;
  }
  uVar9 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar9 & 0xbfff;
  uVar9 = ign_coil_a_flags;
  if ((uVar9 & 0x200) != 0) {
    PSW = uVar6;
    uVar6 = PSW;
    uVar6 = PSW;
    uVar6 = PSW;
    return;
  }
  uVar9 = ign_coil_dwell_flags;
  if ((uVar9 & 0x20) == 0) {
    Ram00f93e = 0x78;
    puVar8 = (undefined1 *)0x31;
    ign_coil_b_ref_tooth = 0x31;
    uVar9 = ign_coil_a_flags;
    if ((uVar9 & 0x8000) == 0) {
      bVar1 = ign_adv_isr_k1;
    }
    else {
      bVar1 = ign_adv_isr_k3;
    }
    uVar9 = (ushort)bVar1;
  }
  else {
    Ram00f93e = 0x3c;
    puVar8 = (undefined1 *)0x6d;
    ign_coil_b_ref_tooth = 0x6d;
    uVar9 = ign_coil_a_flags;
    if ((uVar9 & 0x8000) == 0) {
      bVar1 = ign_adv_isr_k3;
      uVar9 = (ushort)bVar1;
    }
    else {
      bVar1 = ign_adv_isr_k1;
      uVar9 = (ushort)bVar1;
    }
  }
  *(undefined2 *)(puVar8 + -2) = in_MDC;
  *(undefined2 *)(puVar8 + -4) = in_MDH;
  *(undefined2 *)(puVar8 + -6) = in_MDL;
  if (ign_spark_cut_test != '\0') {
    sVar7 = CC2;
    sVar4 = Ram00f93e;
    if ((sVar7 == sVar4) && (unaff_r8 == DAT_110628)) {
      if (ign_spark_cut_test_1 == '\0') {
        bVar1 = DAT_00f75b;
        cVar2 = DAT_00f75b;
        DAT_00f75b = cVar2 + '\x01';
        if (*(char *)((uint3)(bVar1 + 0xa3e5) + 0x100000) == '\0') {
          uVar9 = ign_coil_a_flags;
          ign_coil_a_flags = uVar9 | 0x4000;
LAB_115908:
          uVar9 = P2;
          P2 = uVar9 & 0xfffb;
          uVar9 = ign_coil_a_flags;
          if ((uVar9 & 0x80) == 0) {
            uVar9 = ign_coil_dwell_flags;
            ign_coil_dwell_flags = uVar9 & 0xffdf;
          }
          else {
            uVar6 = ign_coil_dwell_flags;
            uVar9 = ign_coil_dwell_flags;
            uVar5 = ign_coil_dwell_flags;
            ign_coil_dwell_flags = uVar5 & 0xffdf | ((uVar9 & 0x20) >> 5 ^ 1) << 5;
          }
          uVar9 = ign_coil_dwell_flags;
          if ((uVar9 & 0x20) == 0) {
            CC2 = 0x78;
          }
          else {
            CC2 = 0x3c;
          }
          uVar9 = CCM0;
          CCM0 = uVar9 & 0xf0ff | 0x600;
          os_isr_restore_psw();
          return;
        }
      }
      else {
        cVar2 = DAT_00f75a;
        DAT_00f75a = cVar2 + '\x01';
        bVar1 = DAT_00f75a;
        bVar3 = DAT_00f75a;
        if (ign_spark_cut_test_2 == bVar3 || ign_spark_cut_test_2 < bVar1) {
          DAT_00f75a = 0;
          uVar9 = ign_coil_a_flags;
          ign_coil_a_flags = uVar9 | 0x4000;
          goto LAB_115908;
        }
      }
    }
  }
  uVar5 = ign_coil_a_flags;
  ign_coil_a_flags = uVar5 & 0xbfff;
  if (unaff_r8 == 0) {
    unaff_r8 = DAT_110628;
  }
  ign_coil_b_adv16 = uVar9 << 4;
                    /* WARNING: Could not recover jumptable at 0x115504. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)unaff_r8 | 0x110000))();
  return;
}



//////// isr_vec13_cc3_unused_hang @ 11025c  size 4
// callers: 

/* [high/b03] app vector 0x13: JMPS self; interrupt never enabled */

void isr_vec13_cc3_unused_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec14_cc4_redirect @ 110260  size 4
// callers: 

/* [high/b03] app vector 0x14: JMPS 0x116C6A */

void isr_vec14_cc4_redirect(void)

{
  undefined2 *puVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  
  uVar5 = PSW;
  PSW = 0xc800;
  PECC5 = 4;
  sVar4 = CC4;
  sVar3 = crank_freq_prev;
  crank_freq_prev = sVar4;
  bVar2 = crank_freq_ring_idx;
  crank_freq_in_period = sVar4 - sVar3;
  *(short *)((ushort)bVar2 * 2 + -0x762) = sVar4 - sVar3;
  puVar1 = (undefined2 *)(bVar2 + 1 & 7);
  crank_freq_ring_idx = (char)puVar1;
  PSW = *puVar1;
  uVar5 = PSW;
  uVar5 = PSW;
  uVar5 = PSW;
  return;
}



//////// isr_vec15_cc5_unused_hang @ 110264  size 4
// callers: 

/* [high/b03] app vector 0x15: JMPS self; interrupt never enabled */

void isr_vec15_cc5_unused_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec16_cc6_redirect @ 110268  size 4
// callers: 

/* [high/b03] app vector 0x16: JMPS 0x11686A */

void isr_vec16_cc6_redirect(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  ushort uVar4;
  short sVar5;
  ushort uVar6;
  ushort in_r2;
  ushort in_r3;
  short in_r4;
  short sVar7;
  short unaff_r7;
  
  sVar7 = T1;
  do {
    sVar5 = T1;
  } while ((ushort)(sVar5 - sVar7) < 5);
  uVar1 = P2;
  if ((uVar1 & 0x40) != 0) {
    cVar3 = vss_edge_count;
    if (cVar3 == '\0') {
      uVar1 = CC6;
      if (((uVar1 & 0x8000) != 0) && (uVar1 = T1, (uVar1 & 0x8000) == 0)) {
        do {
          uVar1 = T1IC;
        } while ((uVar1 & 0x80) != 0);
      }
    }
    else {
      uVar4 = crank_t180_lo;
      sVar7 = crank_t180_hi;
      uVar1 = in_r4 + sVar7 + (ushort)CARRY2(in_r3,uVar4);
      cVar3 = vss_edge_count;
      if (cVar3 == '\b') {
        sVar7 = crank_t1_ovf;
        uVar6 = CC6;
        if (((uVar6 & 0x8000) != 0) && (uVar2 = T1, (uVar2 & 0x8000) == 0)) {
          do {
            uVar2 = T1IC;
          } while ((uVar2 & 0x80) != 0);
          sVar7 = crank_t1_ovf;
          sVar7 = sVar7 + -1;
        }
        uVar2 = (sVar7 - unaff_r7) - (ushort)(uVar6 < in_r2);
        if (uVar2 < 8) {
          sVar7 = (uVar6 - in_r2 >> 3) + uVar2 * 0x2000;
        }
        else {
          sVar7 = -1;
        }
        crank_cc6_period = sVar7;
        if (uVar1 < 2) {
          sVar7 = (in_r3 + uVar4 >> 1) + uVar1 * -0x8000;
        }
        else {
          sVar7 = -1;
        }
        crank_cc6_eng_ref = sVar7;
      }
    }
    cVar3 = vss_edge_count;
    if (cVar3 != -1) {
      cVar3 = vss_edge_count;
      vss_edge_count = cVar3 + '\x01';
    }
    cVar3 = DAT_00f6f9;
    DAT_00f6f9 = cVar3 + '\x01';
  }
  return;
}



//////// isr_vec17_cc7_redirect @ 11026c  size 4
// callers: 

/* [high/b03] app vector 0x17: JMPS 0x11778C */

void isr_vec17_cc7_redirect(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort in_r1;
  short in_r2;
  short in_r3;
  short in_r4;
  
  if ((in_r1 & 1) == 0) {
    uVar1 = os_flags;
    if ((uVar1 & 2) == 0) {
      uVar2 = CC7;
    }
    else {
      uVar2 = CC7;
    }
    __atomic(4);
    uVar2 = T1;
    CC7 = uVar2;
    sVar3 = CC7;
    CC7 = sVar3 + 7;
    uVar1 = CCM1;
    CCM1 = uVar1 & 0x8fff | 0x6000;
    uVar1 = CC7IC;
    CC7IC = uVar1 & 0xff7f;
  }
  else {
    uVar1 = os_flags;
    if ((uVar1 & 2) == 0) {
      uVar1 = P2;
      if ((uVar1 & 0x80) != 0) {
        uVar1 = os_flags;
        os_flags = uVar1 | 2;
        uVar1 = eep_status_flags;
        eep_status_flags = uVar1 | 0x8000;
      }
    }
    else {
      uVar1 = P2;
      if ((uVar1 & 0x80) == 0) {
        uVar2 = os_flags;
        uVar1 = os_flags;
        if ((uVar1 & 1) == 1) {
          cc7_high_time = in_r2 - in_r4;
          cc7_low_time = in_r3 - in_r4;
        }
        else {
          uVar1 = os_flags;
          os_flags = uVar1 | 1;
        }
        uVar1 = os_flags;
        os_flags = uVar1 & 0xfffd;
        uVar1 = eep_status_flags;
        eep_status_flags = uVar1 | 0x8000;
      }
    }
    uVar1 = os_flags;
    if ((uVar1 & 2) == 0) {
      uVar1 = CCM1;
      CCM1 = uVar1 & 0x8fff | 0x1000;
    }
    else {
      uVar1 = CCM1;
      CCM1 = uVar1 & 0x8fff | 0x2000;
    }
    uVar1 = CC7IC;
    CC7IC = uVar1 & 0xff7f;
  }
  return;
}



//////// isr_vec18_cc8_redirect @ 110270  size 4
// callers: 

/* [high/b03] app vector 0x18: JMPS 0x115A70 */

void isr_vec18_cc8_redirect(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  undefined2 uStack_4;
  
  puVar3 = &uStack_4;
  uStack_4 = PSW;
  PSW = 0xa800;
  uVar1 = ign_coil_dwell_flags;
  if (((uVar1 & 1) != 0) && (uVar1 = ign_coil_dwell_flags, puVar3 = &uStack_4, (uVar1 & 4) != 0)) {
    uVar1 = CCM0;
    CCM0 = uVar1 & 0xff0f;
    __atomic(2);
    uVar1 = P2;
    P2 = uVar1 & 0xfffd;
    uVar2 = T1;
    CC1 = uVar2;
    puVar3 = (undefined2 *)CC1;
    ign_coil_a_spark_time = puVar3;
    uVar1 = CC1IC;
    CC1IC = uVar1 | 0x80;
  }
  uVar1 = ign_coil_dwell_flags;
  if (((uVar1 & 0x10) != 0) && (uVar1 = ign_coil_dwell_flags, (uVar1 & 0x40) != 0)) {
    uVar1 = CCM0;
    CCM0 = uVar1 & 0xf0ff;
    __atomic(2);
    uVar1 = P2;
    P2 = uVar1 & 0xfffb;
    uVar2 = T1;
    CC2 = uVar2;
    puVar3 = (undefined2 *)CC2;
    ign_coil_b_spark_time = puVar3;
    uVar1 = CC2IC;
    CC2IC = uVar1 | 0x80;
  }
  PSW = *puVar3;
  uVar2 = PSW;
  uVar2 = PSW;
  uVar2 = PSW;
  return;
}



//////// isr_vec19_cc9_redirect @ 110274  size 4
// callers: 

/* [high/b03] app vector 0x19: JMPS 0x115AC4 */

void isr_vec19_cc9_redirect(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  undefined2 uStack_4;
  
  puVar3 = &uStack_4;
  uStack_4 = PSW;
  PSW = 0xa800;
  uVar1 = ign_coil_dwell_flags;
  if (((uVar1 & 1) != 0) && (uVar1 = ign_coil_dwell_flags, puVar3 = &uStack_4, (uVar1 & 4) == 0)) {
    uVar1 = CCM0;
    CCM0 = uVar1 & 0xff0f;
    __atomic(2);
    uVar1 = P2;
    P2 = uVar1 & 0xfffd;
    uVar2 = T1;
    CC1 = uVar2;
    puVar3 = (undefined2 *)CC1;
    ign_coil_a_spark_time = puVar3;
    uVar1 = CC1IC;
    CC1IC = uVar1 | 0x80;
  }
  uVar1 = ign_coil_dwell_flags;
  if (((uVar1 & 0x10) != 0) && (uVar1 = ign_coil_dwell_flags, (uVar1 & 0x40) == 0)) {
    uVar1 = CCM0;
    CCM0 = uVar1 & 0xf0ff;
    __atomic(2);
    uVar1 = P2;
    P2 = uVar1 & 0xfffb;
    uVar2 = T1;
    CC2 = uVar2;
    puVar3 = (undefined2 *)CC2;
    ign_coil_b_spark_time = puVar3;
    uVar1 = CC2IC;
    CC2IC = uVar1 | 0x80;
  }
  PSW = *puVar3;
  uVar2 = PSW;
  uVar2 = PSW;
  uVar2 = PSW;
  return;
}



//////// isr_vec1a_cc10_unused_hang @ 110278  size 4
// callers: 

/* [high/b03] app vector 0x1A: JMPS self; interrupt never enabled */

void isr_vec1a_cc10_unused_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec1b_cc11_redirect @ 11027c  size 4
// callers: 

/* [high/b03] app vector 0x1B: JMPS 0x11433A */

void isr_vec1b_cc11_redirect(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  short sVar6;
  undefined2 uVar7;
  byte bVar8;
  byte bVar9;
  byte bVar12;
  undefined2 uVar10;
  short sVar11;
  short unaff_r9;
  ushort in_r10;
  
  uVar7 = PSW;
  PSW = 0x7800;
  uVar2 = inj_mode_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar2 = inj_mode_flags;
    inj_mode_flags = uVar2 & 0xbfff;
    uVar2 = CCM2;
    if ((uVar2 & 0x8000) == 0) {
      if (unaff_r9 == 0) {
        unaff_r9 = 0xd;
      }
      uVar2 = DAT_00fdc0;
      if (in_r10 != uVar2) {
        in_r10 = DAT_00fdc0;
        uVar2 = DAT_00fdc0;
        if ((uVar2 & 0x8000) != 0) {
          unaff_r9 = 0xd;
          uVar2 = DAT_00fdc0;
          DAT_00fdc0 = uVar2 & 0x7fff;
        }
      }
      if (unaff_r9 != 0 && 1 < (in_r10 & 1 << unaff_r9 + -1)) {
        uVar2 = inj_skip_flags;
        inj_skip_flags = uVar2 | 4;
      }
      uVar3 = inj_skip_flags;
      uVar2 = DAT_00fdbc;
      uVar4 = inj_skip_flags;
      inj_skip_flags = uVar4 & 0xfffb | uVar3 & 4 | uVar2 & 4;
      uVar3 = inj_skip_flags;
      uVar2 = inj_diag_cut_mask;
      uVar4 = inj_skip_flags;
      inj_skip_flags = uVar4 & 0xfffb | uVar3 & 4 | uVar2 & 4;
      uVar2 = inj_mode_flags;
      if ((((uVar2 & 0x800) == 0) && (uVar2 = inj_skip_flags, (uVar2 & 4) == 0)) &&
         (uVar2 = DAT_00fdba, (uVar2 & 4) == 0)) {
        uVar2 = inj_mode_flags;
        if ((uVar2 & 0x40) == 0) {
          uVar2 = inj_skip_flags;
          inj_skip_flags = uVar2 | 0x400;
          uVar2 = crank_intake_flags;
          crank_intake_flags = uVar2 | 4;
          uVar10 = DAT_00f976;
          bVar9 = (byte)uVar10;
          bVar8 = inj_dead_time;
          bVar12 = (byte)((ushort)uVar10 >> 8);
          sVar11 = CONCAT11(bVar12 + CARRY1(bVar9,bVar8),bVar9 + bVar8);
          if (CARRY1(bVar12,CARRY1(bVar9,bVar8))) {
            sVar11 = -1;
          }
          uVar2 = CCM2;
          CCM2 = uVar2 & 0xfff;
          uVar2 = CC11IC;
          CC11IC = uVar2 & 0xff7f;
          __atomic(3);
          sVar6 = T1;
          CC11 = sVar11 + sVar6;
          uVar2 = P2;
          P2 = uVar2 & 0xf7ff;
          uVar2 = CCM2;
          CCM2 = uVar2 & 0xfff | 0xd000;
        }
        else {
          uVar2 = inj_skip_flags;
          inj_skip_flags = uVar2 | 0x400;
          uVar2 = crank_intake_flags;
          crank_intake_flags = uVar2 | 4;
          cVar5 = T0._0_1_;
          cVar1 = DAT_00f766;
          bVar8 = cVar5 - cVar1;
          if ((char)bVar8 < '\0') {
            bVar8 = bVar8 + 0x78;
          }
          if (bVar8 < 0x3d) {
            uVar10 = DAT_00f96e;
          }
          else {
            uVar10 = DAT_00f976;
          }
          bVar9 = (byte)uVar10;
          bVar8 = inj_dead_time;
          bVar12 = (byte)((ushort)uVar10 >> 8);
          sVar11 = CONCAT11(bVar12 + CARRY1(bVar9,bVar8),bVar9 + bVar8);
          if (CARRY1(bVar12,CARRY1(bVar9,bVar8))) {
            sVar11 = -1;
          }
          uVar2 = CCM2;
          CCM2 = uVar2 & 0xfff;
          if (sVar11 != 0) {
            uVar2 = CC11IC;
            CC11IC = uVar2 & 0xff7f;
            __atomic(3);
            sVar6 = T1;
            CC11 = sVar11 + sVar6;
            uVar2 = P2;
            P2 = uVar2 & 0xf7ff;
            uVar2 = CCM2;
            CCM2 = uVar2 & 0xfff | 0xd000;
          }
        }
      }
    }
    else {
      uVar2 = CCM2;
      CCM2 = uVar2 & 0xfff;
    }
  }
  else {
    uVar2 = CCM2;
    CCM2 = uVar2 & 0xfff;
    uVar2 = inj_mode_flags;
    if ((uVar2 & 0x4000) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 0x4000;
      __atomic(3);
      uVar2 = P2;
      P2 = uVar2 & 0xf7ff;
      uVar10 = T1;
      CC11 = uVar10;
      sVar11 = CC11;
      CC11 = sVar11 + 0x7d;
      uVar2 = CCM2;
      CCM2 = uVar2 & 0xfff | 0xd000;
    }
    else {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 & 0xbfff;
      CC11 = 0xfff;
      uVar2 = inj_mode_flags;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = CC11IC;
        CC11IC = uVar2 & 0xffbf;
      }
    }
  }
  PSW = uVar7;
  uVar7 = PSW;
  uVar7 = PSW;
  uVar7 = PSW;
  return;
}



//////// isr_vec1c_cc12_redirect @ 110280  size 4
// callers: 

/* [high/b03] app vector 0x1C: JMPS 0x11443C */

void isr_vec1c_cc12_redirect(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  short sVar6;
  undefined2 uVar7;
  byte bVar8;
  byte bVar9;
  byte bVar12;
  undefined2 uVar10;
  short sVar11;
  short unaff_r9;
  ushort in_r10;
  
  uVar7 = PSW;
  PSW = 0x7800;
  uVar2 = inj_mode_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar2 = inj_mode_flags;
    inj_mode_flags = uVar2 & 0x7fff;
    uVar2 = CCM3;
    if ((uVar2 & 8) == 0) {
      if (unaff_r9 == 0) {
        unaff_r9 = 0xd;
      }
      uVar2 = DAT_00fdc0;
      if (in_r10 != uVar2) {
        in_r10 = DAT_00fdc0;
        uVar2 = DAT_00fdc0;
        if ((uVar2 & 0x8000) != 0) {
          unaff_r9 = 0xd;
          uVar2 = DAT_00fdc0;
          DAT_00fdc0 = uVar2 & 0x7fff;
        }
      }
      if (unaff_r9 != 0 && 1 < (in_r10 & 1 << unaff_r9 + -1)) {
        uVar2 = inj_skip_flags;
        inj_skip_flags = uVar2 | 8;
      }
      uVar3 = inj_skip_flags;
      uVar2 = DAT_00fdbc;
      uVar4 = inj_skip_flags;
      inj_skip_flags = uVar4 & 0xfff7 | uVar3 & 8 | uVar2 & 8;
      uVar3 = inj_skip_flags;
      uVar2 = inj_diag_cut_mask;
      uVar4 = inj_skip_flags;
      inj_skip_flags = uVar4 & 0xfff7 | uVar3 & 8 | uVar2 & 8;
      uVar2 = inj_mode_flags;
      if ((((uVar2 & 0x800) == 0) && (uVar2 = inj_skip_flags, (uVar2 & 8) == 0)) &&
         (uVar2 = DAT_00fdba, (uVar2 & 8) == 0)) {
        uVar2 = inj_mode_flags;
        if ((uVar2 & 0x80) == 0) {
          uVar2 = inj_skip_flags;
          inj_skip_flags = uVar2 | 0x800;
          uVar2 = crank_intake_flags;
          crank_intake_flags = uVar2 | 8;
          uVar10 = DAT_00f978;
          bVar9 = (byte)uVar10;
          bVar8 = inj_dead_time;
          bVar12 = (byte)((ushort)uVar10 >> 8);
          sVar11 = CONCAT11(bVar12 + CARRY1(bVar9,bVar8),bVar9 + bVar8);
          if (CARRY1(bVar12,CARRY1(bVar9,bVar8))) {
            sVar11 = -1;
          }
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xfff0;
          uVar2 = CC12IC;
          CC12IC = uVar2 & 0xff7f;
          __atomic(3);
          sVar6 = T1;
          CC12 = sVar11 + sVar6;
          uVar2 = P2;
          P2 = uVar2 & 0xefff;
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xfff0 | 0xd;
        }
        else {
          uVar2 = inj_skip_flags;
          inj_skip_flags = uVar2 | 0x800;
          uVar2 = crank_intake_flags;
          crank_intake_flags = uVar2 | 8;
          cVar5 = T0._0_1_;
          cVar1 = DAT_00f767;
          bVar8 = cVar5 - cVar1;
          if ((char)bVar8 < '\0') {
            bVar8 = bVar8 + 0x78;
          }
          if (bVar8 < 0x3d) {
            uVar10 = DAT_00f970;
          }
          else {
            uVar10 = DAT_00f978;
          }
          bVar9 = (byte)uVar10;
          bVar8 = inj_dead_time;
          bVar12 = (byte)((ushort)uVar10 >> 8);
          sVar11 = CONCAT11(bVar12 + CARRY1(bVar9,bVar8),bVar9 + bVar8);
          if (CARRY1(bVar12,CARRY1(bVar9,bVar8))) {
            sVar11 = -1;
          }
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xfff0;
          if (sVar11 != 0) {
            uVar2 = CC12IC;
            CC12IC = uVar2 & 0xff7f;
            __atomic(3);
            sVar6 = T1;
            CC12 = sVar11 + sVar6;
            uVar2 = P2;
            P2 = uVar2 & 0xefff;
            uVar2 = CCM3;
            CCM3 = uVar2 & 0xfff0 | 0xd;
          }
        }
      }
    }
    else {
      uVar2 = CCM3;
      CCM3 = uVar2 & 0xfff0;
    }
  }
  else {
    uVar2 = CCM3;
    CCM3 = uVar2 & 0xfff0;
    uVar2 = inj_mode_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 0x8000;
      __atomic(3);
      uVar2 = P2;
      P2 = uVar2 & 0xefff;
      uVar10 = T1;
      CC12 = uVar10;
      sVar11 = CC12;
      CC12 = sVar11 + 0x7d;
      uVar2 = CCM3;
      CCM3 = uVar2 & 0xfff0 | 0xd;
    }
    else {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 & 0x7fff;
      CC12 = 0xfff;
      uVar2 = inj_mode_flags;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = CC12IC;
        CC12IC = uVar2 & 0xffbf;
      }
    }
  }
  PSW = uVar7;
  uVar7 = PSW;
  uVar7 = PSW;
  uVar7 = PSW;
  return;
}



//////// isr_vec1d_cc13_redirect @ 110284  size 4
// callers: 

/* [high/b03] app vector 0x1D: JMPS 0x114136 */

void isr_vec1d_cc13_redirect(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  short sVar6;
  undefined2 uVar7;
  byte bVar8;
  byte bVar9;
  byte bVar12;
  undefined2 uVar10;
  short sVar11;
  short unaff_r9;
  ushort in_r10;
  
  uVar7 = PSW;
  PSW = 0x7800;
  uVar2 = inj_mode_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar2 = inj_mode_flags;
    inj_mode_flags = uVar2 & 0xefff;
    uVar2 = CCM3;
    if ((uVar2 & 0x80) == 0) {
      if (unaff_r9 == 0) {
        unaff_r9 = 0xd;
      }
      uVar2 = DAT_00fdc0;
      if (in_r10 != uVar2) {
        in_r10 = DAT_00fdc0;
        uVar2 = DAT_00fdc0;
        if ((uVar2 & 0x8000) != 0) {
          unaff_r9 = 0xd;
          uVar2 = DAT_00fdc0;
          DAT_00fdc0 = uVar2 & 0x7fff;
        }
      }
      if (unaff_r9 != 0 && 1 < (in_r10 & 1 << unaff_r9 + -1)) {
        uVar2 = inj_skip_flags;
        inj_skip_flags = uVar2 | 1;
      }
      uVar3 = inj_skip_flags;
      uVar2 = DAT_00fdbc;
      uVar4 = inj_skip_flags;
      inj_skip_flags = uVar4 & 0xfffe | uVar3 & 1 | uVar2 & 1;
      uVar3 = inj_skip_flags;
      uVar2 = inj_diag_cut_mask;
      uVar4 = inj_skip_flags;
      inj_skip_flags = uVar4 & 0xfffe | uVar3 & 1 | uVar2 & 1;
      uVar2 = inj_mode_flags;
      if ((((uVar2 & 0x800) == 0) && (uVar2 = inj_skip_flags, (uVar2 & 1) == 0)) &&
         (uVar2 = DAT_00fdba, (uVar2 & 1) == 0)) {
        uVar2 = inj_mode_flags;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = inj_skip_flags;
          inj_skip_flags = uVar2 | 0x100;
          uVar2 = crank_intake_flags;
          crank_intake_flags = uVar2 | 1;
          uVar10 = inj_pw_b;
          bVar9 = (byte)uVar10;
          bVar8 = inj_dead_time;
          bVar12 = (byte)((ushort)uVar10 >> 8);
          sVar11 = CONCAT11(bVar12 + CARRY1(bVar9,bVar8),bVar9 + bVar8);
          if (CARRY1(bVar12,CARRY1(bVar9,bVar8))) {
            sVar11 = -1;
          }
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xff0f;
          uVar2 = CC13IC;
          CC13IC = uVar2 & 0xff7f;
          __atomic(3);
          sVar6 = T1;
          CC13 = sVar11 + sVar6;
          uVar2 = P2;
          P2 = uVar2 & 0xdfff;
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xff0f | 0xd0;
        }
        else {
          uVar2 = inj_skip_flags;
          inj_skip_flags = uVar2 | 0x100;
          uVar2 = crank_intake_flags;
          crank_intake_flags = uVar2 | 1;
          cVar5 = T0._0_1_;
          cVar1 = inj_ref_tooth;
          bVar8 = cVar5 - cVar1;
          if ((char)bVar8 < '\0') {
            bVar8 = bVar8 + 0x78;
          }
          if (bVar8 < 0x3d) {
            uVar10 = inj_pw_a;
          }
          else {
            uVar10 = inj_pw_b;
          }
          bVar9 = (byte)uVar10;
          bVar8 = inj_dead_time;
          bVar12 = (byte)((ushort)uVar10 >> 8);
          sVar11 = CONCAT11(bVar12 + CARRY1(bVar9,bVar8),bVar9 + bVar8);
          if (CARRY1(bVar12,CARRY1(bVar9,bVar8))) {
            sVar11 = -1;
          }
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xff0f;
          if (sVar11 != 0) {
            uVar2 = CC13IC;
            CC13IC = uVar2 & 0xff7f;
            __atomic(3);
            sVar6 = T1;
            CC13 = sVar11 + sVar6;
            uVar2 = P2;
            P2 = uVar2 & 0xdfff;
            uVar2 = CCM3;
            CCM3 = uVar2 & 0xff0f | 0xd0;
          }
        }
      }
    }
    else {
      uVar2 = CCM3;
      CCM3 = uVar2 & 0xff0f;
    }
  }
  else {
    uVar2 = CCM3;
    CCM3 = uVar2 & 0xff0f;
    uVar2 = inj_mode_flags;
    if ((uVar2 & 0x1000) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 0x1000;
      __atomic(3);
      uVar2 = P2;
      P2 = uVar2 & 0xdfff;
      uVar10 = T1;
      CC13 = uVar10;
      sVar11 = CC13;
      CC13 = sVar11 + 0x7d;
      uVar2 = CCM3;
      CCM3 = uVar2 & 0xff0f | 0xd0;
    }
    else {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 & 0xefff;
      CC13 = 0xfff;
      uVar2 = inj_mode_flags;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = CC13IC;
        CC13IC = uVar2 & 0xffbf;
      }
    }
  }
  PSW = uVar7;
  uVar7 = PSW;
  uVar7 = PSW;
  uVar7 = PSW;
  return;
}



//////// isr_vec1e_cc14_redirect @ 110288  size 4
// callers: 

/* [high/b03] app vector 0x1E: JMPS 0x114238 */

void isr_vec1e_cc14_redirect(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  short sVar6;
  undefined2 uVar7;
  byte bVar8;
  byte bVar9;
  byte bVar12;
  undefined2 uVar10;
  short sVar11;
  short unaff_r9;
  ushort in_r10;
  
  uVar7 = PSW;
  PSW = 0x7800;
  uVar2 = inj_mode_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar2 = inj_mode_flags;
    inj_mode_flags = uVar2 & 0xdfff;
    uVar2 = CCM3;
    if ((uVar2 & 0x800) == 0) {
      if (unaff_r9 == 0) {
        unaff_r9 = 0xd;
      }
      uVar2 = DAT_00fdc0;
      if (in_r10 != uVar2) {
        in_r10 = DAT_00fdc0;
        uVar2 = DAT_00fdc0;
        if ((uVar2 & 0x8000) != 0) {
          unaff_r9 = 0xd;
          uVar2 = DAT_00fdc0;
          DAT_00fdc0 = uVar2 & 0x7fff;
        }
      }
      if (unaff_r9 != 0 && 1 < (in_r10 & 1 << unaff_r9 + -1)) {
        uVar2 = inj_skip_flags;
        inj_skip_flags = uVar2 | 2;
      }
      uVar3 = inj_skip_flags;
      uVar2 = DAT_00fdbc;
      uVar4 = inj_skip_flags;
      inj_skip_flags = uVar4 & 0xfffd | uVar3 & 2 | uVar2 & 2;
      uVar3 = inj_skip_flags;
      uVar2 = inj_diag_cut_mask;
      uVar4 = inj_skip_flags;
      inj_skip_flags = uVar4 & 0xfffd | uVar3 & 2 | uVar2 & 2;
      uVar2 = inj_mode_flags;
      if ((((uVar2 & 0x800) == 0) && (uVar2 = inj_skip_flags, (uVar2 & 2) == 0)) &&
         (uVar2 = DAT_00fdba, (uVar2 & 2) == 0)) {
        uVar2 = inj_mode_flags;
        if ((uVar2 & 0x20) == 0) {
          uVar2 = inj_skip_flags;
          inj_skip_flags = uVar2 | 0x200;
          uVar2 = crank_intake_flags;
          crank_intake_flags = uVar2 | 2;
          uVar10 = DAT_00f974;
          bVar9 = (byte)uVar10;
          bVar8 = inj_dead_time;
          bVar12 = (byte)((ushort)uVar10 >> 8);
          sVar11 = CONCAT11(bVar12 + CARRY1(bVar9,bVar8),bVar9 + bVar8);
          if (CARRY1(bVar12,CARRY1(bVar9,bVar8))) {
            sVar11 = -1;
          }
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xf0ff;
          uVar2 = CC14IC;
          CC14IC = uVar2 & 0xff7f;
          __atomic(3);
          sVar6 = T1;
          CC14 = sVar11 + sVar6;
          uVar2 = P2;
          P2 = uVar2 & 0xbfff;
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xf0ff | 0xd00;
        }
        else {
          uVar2 = inj_skip_flags;
          inj_skip_flags = uVar2 | 0x200;
          uVar2 = crank_intake_flags;
          crank_intake_flags = uVar2 | 2;
          cVar5 = T0._0_1_;
          cVar1 = DAT_00f765;
          bVar8 = cVar5 - cVar1;
          if ((char)bVar8 < '\0') {
            bVar8 = bVar8 + 0x78;
          }
          if (bVar8 < 0x3d) {
            uVar10 = DAT_00f96c;
          }
          else {
            uVar10 = DAT_00f974;
          }
          bVar9 = (byte)uVar10;
          bVar8 = inj_dead_time;
          bVar12 = (byte)((ushort)uVar10 >> 8);
          sVar11 = CONCAT11(bVar12 + CARRY1(bVar9,bVar8),bVar9 + bVar8);
          if (CARRY1(bVar12,CARRY1(bVar9,bVar8))) {
            sVar11 = -1;
          }
          uVar2 = CCM3;
          CCM3 = uVar2 & 0xf0ff;
          if (sVar11 != 0) {
            uVar2 = CC14IC;
            CC14IC = uVar2 & 0xff7f;
            __atomic(3);
            sVar6 = T1;
            CC14 = sVar11 + sVar6;
            uVar2 = P2;
            P2 = uVar2 & 0xbfff;
            uVar2 = CCM3;
            CCM3 = uVar2 & 0xf0ff | 0xd00;
          }
        }
      }
    }
    else {
      uVar2 = CCM3;
      CCM3 = uVar2 & 0xf0ff;
    }
  }
  else {
    uVar2 = CCM3;
    CCM3 = uVar2 & 0xf0ff;
    uVar2 = inj_mode_flags;
    if ((uVar2 & 0x2000) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 0x2000;
      __atomic(3);
      uVar2 = P2;
      P2 = uVar2 & 0xbfff;
      uVar10 = T1;
      CC14 = uVar10;
      sVar11 = CC14;
      CC14 = sVar11 + 0x7d;
      uVar2 = CCM3;
      CCM3 = uVar2 & 0xf0ff | 0xd00;
    }
    else {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 & 0xdfff;
      CC14 = 0xfff;
      uVar2 = inj_mode_flags;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = CC14IC;
        CC14IC = uVar2 & 0xffbf;
      }
    }
  }
  PSW = uVar7;
  uVar7 = PSW;
  uVar7 = PSW;
  uVar7 = PSW;
  return;
}



//////// isr_vec1f_cc15_redirect @ 11028c  size 4
// callers: 

/* [high/b03] app vector 0x1F: JMPS 0x114058 */

void isr_vec1f_cc15_redirect(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  short sVar6;
  
  uVar1 = sync_status;
  if ((uVar1 & 4) != 0) {
    uVar5 = T1;
    crank_gap_edge_time = uVar5;
    uVar1 = sync_status;
    sync_status = uVar1 | 1;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x1000;
    return;
  }
  uVar5 = crank_t4_delay;
  T4 = uVar5;
  sVar6 = CC15;
  sVar4 = crank_tooth_time_prev;
  uVar1 = sVar6 - sVar4;
  if (uVar1 < 0x208e) {
    uVar2 = flags_fd6a;
    if ((uVar2 & 0x20) != 0) {
      return;
    }
    uVar2 = flags_fd6a;
    if ((uVar2 & 0x40) == 0) {
      return;
    }
    uVar2 = crank_stall_tooth_timeout;
    uVar3 = crank_stall_tooth_timeout;
    if (uVar1 == uVar3 || uVar1 < uVar2) {
      return;
    }
  }
  crank_tooth_period = uVar1;
  uVar1 = CC24IC;
  CC24IC = uVar1 & 0xffbf;
  uVar1 = T6IC;
  T6IC = uVar1 & 0xffbf;
  uVar1 = CC17IC;
  CC17IC = uVar1 & 0xffbf;
  __atomic(1);
  uVar1 = CC15IC;
  CC15IC = uVar1 & 0xffbf;
  uVar1 = T5IC;
  T5IC = uVar1 & 0xffbf;
  uVar1 = T4IC;
  T4IC = uVar1 & 0xffbf;
  uVar1 = T4CON;
  T4CON = uVar1 & 0xffbf;
  uVar1 = T01CON;
  T01CON = uVar1 & 0xffbf;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xffbf;
  uVar1 = sync_status;
  sync_status = uVar1 | 0x80;
  uVar1 = sync_status;
  sync_status = uVar1 | 0x40;
  sVar4 = sync_abort_count;
  sync_abort_count = sVar4 + 1;
  return;
}



//////// isr_vec20_t0_unused_hang @ 110290  size 4
// callers: 

/* [high/b03] app vector 0x20: JMPS self; interrupt never enabled */

void isr_vec20_t0_unused_hang(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec21_t1_redirect @ 110294  size 4
// callers: 

/* [high/b03] app vector 0x21: JMPS 0x1163B0 */

void isr_vec21_t1_redirect(void)

{
  short sVar1;
  
  sVar1 = crank_t1_ovf;
  crank_t1_ovf = sVar1 + 1;
  return;
}



//////// isr_vec22_t2_unused @ 110298  size 4
// callers: 

/* [high/b04] vector 0x22 T2INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec22_t2_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec23_t3_unused @ 11029c  size 4
// callers: 

/* [high/b04] vector 0x23 T3INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec23_t3_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec24_t4_pec_only @ 1102a0  size 4
// callers: 

/* [high/b04] vector 0x24 T4INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec24_t4_pec_only(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec25_t5 @ 1102a4  size 4
// callers: 

/* [high/b04] vector 0x25 T5INT redirect: JMPS 0x113FE6 (isr_t5_stall_watchdog) */

void isr_vec25_t5(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = crank_t5_ovf;
  crank_t5_ovf = sVar1 + 1;
  uVar5 = sync_status;
  if ((uVar5 & 8) == 0) {
    sVar1 = Ram00f050;
    sVar3 = crank_t7_snapshot;
    if (sVar1 == sVar3) {
      sVar1 = crank_stall_ovf_count;
      crank_stall_ovf_count = sVar1 + 1;
      uVar5 = sync_status;
      if ((uVar5 & 0x200) == 0) {
        uVar5 = 6;
      }
      else {
        uVar5 = 2;
      }
      uVar4 = crank_stall_ovf_count;
      if (uVar5 < uVar4) {
        uVar5 = CC24IC;
        CC24IC = uVar5 & 0xffbf;
        uVar5 = T6IC;
        T6IC = uVar5 & 0xffbf;
        uVar5 = CC17IC;
        CC17IC = uVar5 & 0xffbf;
        __atomic(1);
        uVar5 = CC15IC;
        CC15IC = uVar5 & 0xffbf;
        uVar5 = T5IC;
        T5IC = uVar5 & 0xffbf;
        uVar5 = T4IC;
        T4IC = uVar5 & 0xffbf;
        uVar5 = T4CON;
        T4CON = uVar5 & 0xffbf;
        uVar5 = T01CON;
        T01CON = uVar5 & 0xffbf;
        uVar5 = T78CON;
        T78CON = uVar5 & 0xffbf;
        uVar5 = sync_status;
        sync_status = uVar5 | 0x80;
        uVar5 = sync_status;
        sync_status = uVar5 | 0x40;
        sVar1 = sync_abort_count;
        sync_abort_count = sVar1 + 1;
      }
    }
    else {
      uVar2 = Ram00f050;
      crank_t7_snapshot = uVar2;
      crank_stall_ovf_count = 0;
    }
  }
  else {
    uVar5 = sync_status;
    sync_status = uVar5 & 0xfff7;
    uVar2 = Ram00f050;
    crank_t7_snapshot = uVar2;
    crank_stall_ovf_count = 0;
  }
  return;
}



//////// isr_vec26_t6 @ 1102a8  size 4
// callers: 

/* WARNING: Control flow encountered bad instruction data */
/* [high/b04] vector 0x26 T6INT redirect: JMPS 0x113F5E (isr_t6_gap_tooth) */

void isr_vec26_t6(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 in_r3;
  undefined2 unaff_r6;
  
  uVar3 = sync_status;
  if ((uVar3 & 4) == 0) {
    uVar3 = T78CON;
    T78CON = uVar3 & 0xffbf;
    uVar3 = T01CON;
    T01CON = uVar3 & 0xffbf;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  uVar3 = sync_status;
  sync_status = uVar3 | 2;
  uVar3 = sync_status;
  if ((uVar3 & 1) == 0) {
    uVar4 = T1;
    CC15 = uVar4;
    uVar4 = CC15;
    crank_tooth_time_prev = uVar4;
    T6CON = 0x80;
    T6 = 1;
    uVar3 = T01CON;
    T01CON = uVar3 & 0xffb0 | 0x48;
    uVar3 = T78CON;
    T78CON = uVar3 & 0xffb0 | 0x48;
    sVar1 = Ram00f050;
    uVar3 = T6CON;
    T6CON = uVar3 | 0x40;
    do {
      sVar2 = Ram00f050;
    } while (sVar1 == sVar2);
    T6CON = 0xc4;
    uVar3 = T01CON;
    T01CON = uVar3 & 0xffb0 | 9;
    uVar3 = T78CON;
    T78CON = uVar3 & 0xffb0 | 9;
  }
  else {
    uVar3 = sync_status;
    sync_status = uVar3 & 0xfffe;
    if ((byte)((ushort)in_r3 >> 8) < 3) {
      uVar3 = sync_status;
      sync_status = uVar3 | 8;
    }
    else {
      DAT_00f9e6 = in_r3;
      uVar3 = CC24IC;
      CC24IC = uVar3 & 0xffbf;
      uVar3 = T6IC;
      T6IC = uVar3 & 0xffbf;
      uVar3 = CC17IC;
      CC17IC = uVar3 & 0xffbf;
      __atomic(1);
      uVar3 = CC15IC;
      CC15IC = uVar3 & 0xffbf;
      uVar3 = T5IC;
      T5IC = uVar3 & 0xffbf;
      uVar3 = T4IC;
      T4IC = uVar3 & 0xffbf;
      uVar3 = T4CON;
      T4CON = uVar3 & 0xffbf;
      uVar3 = T01CON;
      T01CON = uVar3 & 0xffbf;
      uVar3 = T78CON;
      T78CON = uVar3 & 0xffbf;
      uVar3 = sync_status;
      sync_status = uVar3 | 0x80;
      uVar3 = sync_status;
      sync_status = uVar3 | 0x40;
      sVar1 = sync_abort_count;
      sync_abort_count = sVar1 + 1;
    }
  }
  T6 = unaff_r6;
  uVar3 = T6IC;
  T6IC = uVar3 & 0xff7f;
  return;
}



//////// isr_vec27_crint_pec_only @ 1102ac  size 4
// callers: 

/* [high/b04] vector 0x27 CRINT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec27_crint_pec_only(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec28_adc_pec_only @ 1102b0  size 4
// callers: 

/* [high/b04] vector 0x28 ADCINT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec28_adc_pec_only(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec29_adc_inject @ 1102b4  size 4
// callers: 

/* [high/b04] vector 0x29 ADEINT redirect: JMPS 0x1140D2 (adc_isr_inject_done) */

void isr_vec29_adc_inject(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined1 *puVar4;
  
  uVar1 = DAT_00fd68;
  if ((uVar1 & 8) != 0) {
    uVar1 = DAT_00fd68;
    if ((uVar1 & 4) != 0) {
      __atomic(2);
      ADCON = 0x2af;
      uVar3 = T1;
      adc_scan_start_t1 = uVar3;
      uVar1 = DAT_00fd68;
      DAT_00fd68 = uVar1 & 0xfffb;
    }
    sVar2 = adc_inject_cur;
    uVar1 = ADDAT2;
    **(ushort **)(sVar2 + 2) = uVar1 & 0x3ff;
    uVar1 = ADCON;
    ADCON = uVar1 & 0xfbff;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 & 0xfff7;
  }
  __atomic(3);
  sVar2 = adc_inject_req;
  if (sVar2 == 0) {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 & 0xfffd;
  }
  else {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 8;
    puVar4 = (undefined1 *)0x0;
    if (sVar2 != 0) {
      puVar4 = (undefined1 *)LZCOUNT(sVar2);
    }
    uVar1 = adc_inject_req;
    adc_inject_req = uVar1 & (0x7fffU >> (short)puVar4 | 0x7fff << 0x10 - (short)puVar4);
    adc_inject_cur = (undefined2 *)((short)puVar4 * 4 + 0x4600);
    ADDAT2 = *(undefined2 *)((short)puVar4 * 4 + 0x4600);
    uVar1 = ADCON;
    ADCON = uVar1 & 0xf7ff;
    uVar1 = ADCON;
    ADCON = uVar1 | 0x400;
    uVar1 = ADCON;
    ADCON = uVar1 | 0x800;
  }
  return;
}



//////// isr_vec2a_s0t_dead @ 1102b8  size 4
// callers: 

/* [high/b04] vector 0x2A S0TINT: dead stub (boot vector goes elsewhere), self-loop */

void isr_vec2a_s0t_dead(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec2b_s0r_dead @ 1102bc  size 4
// callers: 

/* [high/b04] vector 0x2B S0RINT: dead stub (boot vector goes elsewhere), self-loop */

void isr_vec2b_s0r_dead(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec2c_s0e_unused @ 1102c0  size 4
// callers: 

/* [high/b04] vector 0x2C S0EINT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec2c_s0e_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec2d_ssc_tx @ 1102c4  size 4
// callers: 

/* [high/b04] vector 0x2D SSCTINT redirect: JMPS 0x115FA4 ((unnamed 0x115FA4)) */

void isr_vec2d_ssc_tx(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  short extraout_r3;
  undefined1 auStack_82 [128];
  
  puVar5 = auStack_82 + 0x80;
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = ssc_req_mask;
    uVar1 = uVar1 & 0xff00;
    if (uVar1 != 0) {
      uVar2 = ssc_state_flags;
      if ((uVar2 & 0x8000) == 0) {
        puVar4 = (undefined1 *)0x0;
        if (uVar1 != 0) {
          puVar4 = (undefined1 *)LZCOUNT(uVar1);
        }
        puVar5 = *(undefined1 **)((short)puVar4 * 2 + 0x4636);
        uVar1 = ssc_state_flags;
        ssc_state_flags = uVar1 | 0x8000;
      }
      (*(code *)(ZEXT23(puVar5) | 0x110000))();
      sVar3 = ssc_req_mask;
      if (-1 < sVar3 << extraout_r3) {
        uVar1 = ssc_state_flags;
        ssc_state_flags = uVar1 & 0x7fff;
        uVar1 = SSCTIC;
        SSCTIC = uVar1 | 0x80;
      }
    }
  }
  return;
}



//////// isr_vec2e_ssc_rx @ 1102c8  size 4
// callers: 

/* [high/b04] vector 0x2E SSCRINT redirect: JMPS 0x115FE2 ((unnamed 0x115FE2)) */

void isr_vec2e_ssc_rx(void)

{
  ushort uVar1;
  short sVar2;
  ushort in_r1;
  short extraout_r3;
  
  (*(code *)((uint3)in_r1 | 0x110000))();
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 | 0x80;
    sVar2 = ssc_req_mask;
    if (-1 < sVar2 << extraout_r3) {
      uVar1 = ssc_state_flags;
      ssc_state_flags = uVar1 & 0x7fff;
    }
  }
  return;
}



//////// isr_vec2f_ssc_err @ 1102cc  size 4
// callers: 

/* [high/b04] vector 0x2F SSCEINT redirect: JMPS 0x115FFE ((unnamed 0x115FFE)) */

void isr_vec2f_ssc_err(void)

{
  ushort uVar1;
  short in_r3;
  
  uVar1 = SSCCON;
  if (((uVar1 & 0x200) != 0) || (uVar1 = SSCCON, (uVar1 & 0x400) != 0)) {
    uVar1 = SSCCON;
    SSCCON = uVar1 & 0xfdff;
    uVar1 = SSCCON;
    SSCCON = uVar1 & 0xfbff;
    (*(code *)((uint3)*(ushort *)(in_r3 * 2 + 0x4646) | 0x110000))();
    uVar1 = ssc_state_flags;
    ssc_state_flags = uVar1 & 0x7fff;
    uVar1 = SSCTIC;
    SSCTIC = uVar1 | 0x40;
  }
  return;
}



//////// isr_vec30_cc16_unused @ 1102d0  size 4
// callers: 

/* [high/b04] vector 0x30 CC16INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec30_cc16_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec31_cc17 @ 1102d4  size 4
// callers: 

/* WARNING: Removing unreachable block (ram,0x113ee8) */
/* [high/b04] vector 0x31 CC17INT redirect: JMPS 0x113EC6 (isr_cc17_phase_capture) */

void isr_vec31_cc17(void)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  undefined1 *puVar5;
  short sVar6;
  undefined1 *puVar7;
  short sVar8;
  undefined2 in_MDH;
  undefined2 in_MDL;
  undefined2 in_MDC;
  undefined1 auStack_82 [128];
  
  puVar7 = auStack_82 + 0x80;
  uVar2 = sync_status;
  if ((uVar2 & 0x200) != 0) {
    uVar4 = CC15;
    uVar4 = crank_tooth_time_prev;
    uVar4 = CC15;
    sVar3 = crank_tooth_period;
    puVar7 = (undefined1 *)T0;
    sVar8 = CC17;
    sVar6 = CC15;
    sVar8 = sVar8 - sVar6;
    if (sVar8 < 0) {
      sVar8 = sVar8 + sVar3;
      puVar5 = (undefined1 *)T0;
      if (puVar7 == puVar5) {
        puVar7 = puVar7 + -1;
      }
    }
    DAT_00f776 = (char)puVar7;
    DAT_00f9de = sVar8;
    DAT_00f9e0 = sVar3;
    uVar2 = sync_status;
    sync_status = uVar2 | 0x2000;
  }
  uVar2 = P8;
  if ((uVar2 & 2) != 0) {
    *(undefined2 *)(puVar7 + -2) = in_MDC;
    *(undefined2 *)(puVar7 + -4) = in_MDH;
    *(undefined2 *)(puVar7 + -6) = in_MDL;
    sVar8 = crank_t0_at_seg1;
    bVar1 = DAT_00f776;
    puVar7 = (undefined1 *)((ushort)bVar1 - sVar8);
    if (0x78 < puVar7) {
      puVar7 = puVar7 + 0x78;
    }
    sVar8 = DAT_00f9de;
    uVar2 = DAT_00f9e0;
    crank_phase_input_angle = (short)puVar7 * 6 + (ushort)(sVar8 * 6) / uVar2;
  }
  return;
}



//////// isr_vec32_cc18_unused @ 1102d8  size 4
// callers: 

/* [high/b04] vector 0x32 CC18INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec32_cc18_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec33_cc19 @ 1102dc  size 4
// callers: 

/* [high/b04] vector 0x33 CC19INT redirect: JMPS 0x11698C (idle_stepper_isr_cc19) */

undefined1 isr_vec33_cc19(void)

{
  char cVar1;
  undefined1 uVar2;
  char cVar3;
  byte bVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  short sVar11;
  char in_RL3;
  char extraout_RL3;
  char extraout_RL3_00;
  char extraout_RL3_01;
  char extraout_RL3_02;
  char in_RH3;
  char extraout_RH3;
  char extraout_RH3_00;
  char extraout_RH3_01;
  char extraout_RH3_02;
  undefined1 uVar12;
  byte bVar13;
  byte extraout_RH4;
  short in_r11;
  short extraout_r11;
  short extraout_r11_00;
  short extraout_r11_01;
  short extraout_r11_02;
  
  uVar5 = CCM4;
  CCM4 = uVar5 & 0x8fff;
  uVar5 = flags_fd56;
  if ((uVar5 & 0x4000) == 0) {
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf;
    cVar1 = idle_stepper_pos;
    cVar3 = idle_stepper_pos_p1;
    if (((char)(cVar1 + '\x01') != cVar3) ||
       (cVar3 = idle_stepper_pos_p2, (char)(cVar1 + '\x02') != cVar3)) {
      uVar5 = PSW;
      PSW = uVar5 | 0x40;
    }
    uVar5 = PSW;
    if ((uVar5 & 0x40) != 0) {
      isr_vec64_trap_fatal_reset();
      in_RL3 = extraout_RL3;
      in_RH3 = extraout_RH3;
      in_r11 = extraout_r11;
    }
  }
  else {
    cVar3 = idle_stepper_aux;
    cVar1 = idle_stepper_pos;
    idle_stepper_pos = cVar3 + cVar1;
    cVar1 = idle_stepper_pos;
    idle_stepper_pos = cVar1;
    idle_stepper_pos_p1 = cVar1 + '\x01';
    idle_stepper_pos_p2 = cVar1 + '\x02';
    uVar5 = flags_fd56;
    flags_fd56 = uVar5 & 0xbfff;
  }
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf;
  cVar1 = idle_stepper_ph2_idx;
  cVar3 = DAT_00e78f;
  if (((char)(cVar1 + '\x01') != cVar3) || (cVar3 = DAT_00e790, (char)(cVar1 + '\x02') != cVar3)) {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  uVar5 = PSW;
  if ((uVar5 & 0x40) != 0) {
    isr_vec64_trap_fatal_reset();
    in_RL3 = extraout_RL3_00;
    in_RH3 = extraout_RH3_00;
    in_r11 = extraout_r11_00;
  }
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf;
  cVar1 = idle_stepper_ph1_idx;
  cVar3 = DAT_00e78c;
  if (((char)(cVar1 + '\x01') != cVar3) || (cVar3 = DAT_00e78d, (char)(cVar1 + '\x02') != cVar3)) {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  uVar5 = PSW;
  if ((uVar5 & 0x40) != 0) {
    isr_vec64_trap_fatal_reset();
    in_RL3 = extraout_RL3_01;
    in_RH3 = extraout_RH3_01;
    in_r11 = extraout_r11_01;
  }
  bVar4 = ssc_p65_rx;
  bVar13 = DAT_00f6de;
  if ((bVar4 & 0xf0) != bVar13) {
    uVar5 = eep_status_flags;
    if ((uVar5 & 0x40) == 0) {
      uVar5 = ssc_req_mask;
      ssc_req_mask = uVar5 | 0x20;
    }
    else {
      uVar5 = eep_status_flags;
      eep_status_flags = uVar5 & 0xffbf;
    }
  }
  uVar5 = DAT_00f872;
  if (((uVar5 & 1) == 0) && (bVar13 = DAT_00f6de, (bVar13 & 0x30) != 0)) {
    bVar13 = ssc_p65_rx;
    bVar13 = ~bVar13;
    sVar6 = DAT_00f8fe;
    sVar11 = DAT_00f900;
    if ((sVar6 != sVar11) || (sVar6 != -1)) {
      bVar13 = bVar13 & 0xc;
    }
    bVar4 = DAT_00f6de;
    bVar13 = bVar13 & (bVar4 >> 4 | 0xc);
    if (bVar13 == 0) {
      uVar5 = eep_status_flags;
      eep_status_flags = uVar5 & 0xffdf;
      uVar5 = eep_status_flags;
      if ((uVar5 & 2) != 0) {
        in_r11 = 5000;
        in_RL3 = DAT_00f6df;
        in_RH3 = DAT_00f6dd;
        cVar1 = DAT_00f6e1;
        idle_stepper_pos = cVar1;
        idle_stepper_pos_p1 = cVar1 + '\x01';
        bVar13 = 0;
        idle_stepper_pos_p2 = cVar1 + '\x02';
      }
    }
    else {
      uVar5 = eep_status_flags;
      if ((uVar5 & 2) == 0) {
        bVar4 = DAT_00f6e2;
        if (bVar13 == bVar4) {
          uVar5 = eep_status_flags;
          eep_status_flags = uVar5 | 2;
          uVar5 = eep_status_flags;
          eep_status_flags = uVar5 | 0x20;
          in_r11 = 5000;
          in_RL3 = idle_stepper_ph2_idx;
          in_RH3 = idle_stepper_ph1_idx;
        }
      }
      else {
        uVar5 = eep_status_flags;
        eep_status_flags = uVar5 | 0x20;
        in_r11 = 5000;
        in_RL3 = DAT_00f6df;
        in_RH3 = DAT_00f6dd;
        cVar1 = DAT_00f6e1;
        idle_stepper_pos = cVar1;
        idle_stepper_pos_p1 = cVar1 + '\x01';
        idle_stepper_pos_p2 = cVar1 + '\x02';
      }
    }
    DAT_00f6e2 = bVar13;
  }
  else {
    uVar5 = eep_status_flags;
    eep_status_flags = uVar5 & 0xfffd;
    uVar5 = DAT_00f86e;
    DAT_00f86e = uVar5 & 0xfffe;
    uVar5 = DAT_00f870;
    DAT_00f870 = uVar5 & 0xfffe;
    DAT_00f6e3 = 0;
    uVar5 = eep_status_flags;
    eep_status_flags = uVar5 & 0xffdf;
    DAT_00f6e2 = 0;
  }
  uVar5 = eep_status_flags;
  if ((uVar5 & 2) != 0) {
    uVar5 = eep_status_flags;
    if ((uVar5 & 0x20) == 0) {
      cVar1 = DAT_00f6e3;
      bVar13 = cVar1 - 5;
      if (cVar1 != -1 && 0xf9 < bVar13) {
        bVar13 = 0;
      }
    }
    else {
      cVar1 = DAT_00f6e3;
      bVar13 = cVar1 + 0x16;
      if (bVar13 < 0x16) {
        bVar13 = 0xff;
      }
    }
    if (bVar13 == 0xff) {
      DAT_00f6e3 = 0x80;
      uVar5 = DAT_00f86e;
      DAT_00f86e = uVar5 | 1;
      uVar5 = DAT_00f870;
      DAT_00f870 = uVar5 & 0xfffe;
    }
    else {
      DAT_00f6e3 = bVar13;
      if (bVar13 == 0) {
        uVar5 = DAT_00f870;
        DAT_00f870 = uVar5 & 0xfffe;
        uVar5 = eep_status_flags;
        eep_status_flags = uVar5 & 0xfffd;
      }
      else {
        uVar5 = DAT_00f86e;
        if ((uVar5 & 1) == 0) {
          uVar5 = DAT_00f870;
          DAT_00f870 = uVar5 | 1;
        }
        else {
          uVar5 = DAT_00f870;
          DAT_00f870 = uVar5 & 0xfffe;
        }
      }
    }
  }
  uVar7 = eep_status_flags;
  uVar7 = DAT_00f87c;
  uVar8 = DAT_00f87e;
  uVar9 = idle_stepper_step_interval;
  uVar12 = idle_stepper_target;
  bVar13 = idle_stepper_pos;
  uVar10 = DAT_00f888;
  sVar6 = DAT_00f878;
  if (((sVar6 == 0) && (sVar6 = DAT_00f876, sVar6 != 0)) &&
     (uVar5 = eep_status_flags, (uVar5 & 2) == 0)) {
    uVar5 = flags_fd56;
    if ((uVar5 & 0x200) != 0) {
      if (bVar13 < 0xcc) {
        bVar13 = bVar13 + 1;
      }
      uVar5 = flags_fd56;
      flags_fd56 = uVar5 & 0xfdff;
    }
    uVar5 = flags_fd56;
    if ((uVar5 & 0x400) != 0) {
      if (bVar13 != 0) {
        bVar13 = bVar13 - 1;
      }
      uVar5 = flags_fd56;
      flags_fd56 = uVar5 & 0xfbff;
    }
  }
  else {
    uVar5 = flags_fd56;
    flags_fd56 = uVar5 & 0xfbff;
    uVar5 = flags_fd56;
    flags_fd56 = uVar5 & 0xfdff;
  }
  uVar5 = eep_status_flags;
  if ((uVar5 & 2) == 0) {
    uVar12 = idle_stepper_step(uVar9,uVar7,uVar8,uVar10);
    in_RL3 = extraout_RL3_02;
    in_RH3 = extraout_RH3_02;
    bVar13 = extraout_RH4;
    in_r11 = extraout_r11_02;
  }
  uVar5 = eep_status_flags;
  if ((uVar5 & 2) == 0) {
    uVar2 = DAT_00f6dc;
    DAT_00f6dd = uVar2;
    uVar2 = idle_stepper_ph1_idx;
    DAT_00f6dc = uVar2;
    idle_stepper_ph1_idx = in_RH3;
    DAT_00e78c = in_RH3 + '\x01';
    DAT_00e78d = in_RH3 + '\x02';
    uVar2 = DAT_00f6de;
    DAT_00f6df = uVar2;
    uVar2 = idle_stepper_ph2_idx;
    DAT_00f6de = uVar2;
    idle_stepper_ph2_idx = in_RL3;
    DAT_00e78f = in_RL3 + '\x01';
    DAT_00e790 = in_RL3 + '\x02';
    uVar2 = DAT_00f6e0;
    DAT_00f6e1 = uVar2;
    uVar2 = idle_stepper_pos;
    DAT_00f6e0 = uVar2;
  }
  idle_stepper_pos = bVar13;
  idle_stepper_pos_p1 = bVar13 + 1;
  idle_stepper_pos_p2 = bVar13 + 2;
  ssc_p65_tx = in_RL3;
  uVar5 = ssc_req_mask;
  ssc_req_mask = uVar5 | 0x2000;
  uVar5 = ssc_state_flags;
  if ((uVar5 & 0x4000) == 0) {
    uVar5 = SSCTIC;
    SSCTIC = uVar5 & 0xff3f | 0xc0;
  }
  sVar6 = CC19;
  CC19 = sVar6 + in_r11;
  uVar5 = CCM4;
  CCM4 = uVar5 & 0x8fff | 0x6000;
  return uVar12;
}



//////// isr_vec34_cc20 @ 1102e0  size 4
// callers: 

/* [high/b04] vector 0x34 CC20INT redirect: JMPS 0x116CDE (isr_cc20_freq_capture) */

void isr_vec34_cc20(void)

{
  undefined2 *puVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  
  uVar5 = PSW;
  PSW = 0xc800;
  PECC3 = 4;
  sVar4 = CC20;
  sVar3 = crank_freq_prev;
  crank_freq_prev = sVar4;
  bVar2 = crank_freq_ring_idx;
  crank_freq_in_period = sVar4 - sVar3;
  *(short *)((ushort)bVar2 * 2 + -0x762) = sVar4 - sVar3;
  puVar1 = (undefined2 *)(bVar2 + 1 & 7);
  crank_freq_ring_idx = (char)puVar1;
  PSW = *puVar1;
  uVar5 = PSW;
  uVar5 = PSW;
  uVar5 = PSW;
  return;
}



//////// isr_vec35_cc21_unused @ 1102e4  size 4
// callers: 

/* [high/b04] vector 0x35 CC21INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec35_cc21_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec36_cc22 @ 1102e8  size 4
// callers: 

/* [high/b04] vector 0x36 CC22INT redirect: JMPS 0x116E82 (isr_cc22_out_sequencer) */

void isr_vec36_cc22(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort unaff_CP;
  undefined1 auStack_82 [128];
  
  uVar1 = CCM5;
  CCM5 = uVar1 & 0xf8ff;
  uVar1 = CC22IC;
  CC22IC = uVar1 & 0xff3f;
  if (auStack_82 + 0x80 < (undefined1 *)0x469e) {
    (*(code *)((uint3)unaff_CP | 0x110000))();
  }
  else {
    uVar1 = ssc_state_flags;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = ssc_state_flags;
      ssc_state_flags = uVar1 & 0xff7f;
    }
    else {
      uVar1 = ssc_state_flags;
      ssc_state_flags = uVar1 & 0xefff;
    }
    out_diag_active = 0;
    uVar1 = spi_driver_status;
    spi_driver_status = uVar1 | 0x55;
    uVar3 = os_task_overrun;
    uVar1 = os_task_pending;
    uVar4 = os_task_overrun;
    os_task_overrun = uVar4 & 0xfffe | uVar3 & 1 | uVar1 & 1;
    uVar2 = os_task_pending;
    uVar3 = os_task_enable;
    uVar1 = os_task_pending;
    os_task_pending = uVar1 & 0xfffe | uVar3 & 1;
  }
  return;
}



//////// isr_vec37_cc23_unused @ 1102ec  size 4
// callers: 

/* [high/b04] vector 0x37 CC23INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec37_cc23_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec38_cc24 @ 1102f0  size 4
// callers: 

/* [high/b04] vector 0x38 CC24INT redirect: JMPS 0x113000 (isr_cc24_tooth_scheduler) */

void isr_vec38_cc24(void)

{
  undefined2 uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  ushort extraout_r1;
  ushort extraout_r1_00;
  short sVar5;
  short unaff_r6;
  ushort unaff_r8;
  undefined1 auStack_82 [128];
  
  uVar2 = sync_status;
  if ((uVar2 & 0x200) == 0) {
    sVar5 = (*(code *)(ZEXT23(auStack_82 + 0x80) | 0x110000))();
    uVar2 = sync_status;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = sync_status;
      if ((uVar2 & 0x200) == 0) {
        sVar5 = CC24;
        CC24 = sVar5 + 1;
      }
      else {
        uVar2 = sync_status;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = T78CON;
          T78CON = uVar2 & 0xffbf;
          crank_tooth_period_sync = unaff_r6;
          crank_tooth_period = unaff_r6;
          uVar1 = CC15;
          crank_tooth_time_prev = uVar1;
          sVar3 = crank_tooth_time_prev;
          crank_tooth_time_prev = sVar3 - unaff_r6;
          uVar1 = CC15;
          crank_gap_edge_time = uVar1;
          sVar3 = crank_gap_edge_time;
          crank_gap_edge_time = sVar3 - sVar5;
          CC24 = ign_base_map_fd26;
          uVar2 = sync_status;
          if ((uVar2 & 0x8000) != 0) {
            __atomic(1);
            uVar2 = CC15IC;
            CC15IC = uVar2 & 0xff00 | 0x73;
          }
          Ram00f050 = 1;
          uVar1 = Ram00f050;
          T0 = uVar1;
          uVar2 = T01CON;
          T01CON = uVar2 | 0x40;
          uVar2 = T78CON;
          T78CON = uVar2 | 0x40;
        }
        else {
          uVar2 = T78CON;
          T78CON = uVar2 & 0xffbf;
          crank_tooth_period_sync = unaff_r6;
          crank_tooth_period = unaff_r6;
          uVar1 = CC15;
          crank_tooth_time_prev = uVar1;
          sVar3 = crank_tooth_time_prev;
          crank_tooth_time_prev = sVar3 - unaff_r6;
          uVar1 = CC15;
          crank_gap_edge_time = uVar1;
          sVar3 = crank_gap_edge_time;
          crank_gap_edge_time = sVar3 - sVar5;
          CC24 = DAT_108582;
          uVar2 = sync_status;
          if ((uVar2 & 0x8000) != 0) {
            __atomic(1);
            uVar2 = CC15IC;
            CC15IC = uVar2 & 0xff00 | 0x73;
          }
          Ram00f050 = 0x3d;
          uVar1 = Ram00f050;
          T0 = uVar1;
          uVar2 = T01CON;
          T01CON = uVar2 | 0x40;
          uVar2 = T78CON;
          T78CON = uVar2 | 0x40;
        }
      }
      (*(code *)((uint3)extraout_r1 | 0x110000))();
    }
    else {
      uVar2 = sync_status;
      sync_status = uVar2 & 0xffbf;
    }
    uVar2 = sync_status;
    if ((uVar2 & 0x20) != 0) {
      uVar2 = sync_status;
      sync_status = uVar2 & 0xffdf;
    }
  }
  else {
    (*(code *)(ZEXT23(auStack_82 + 0x80) | 0x110000))();
    (*(code *)((uint3)extraout_r1_00 | 0x110000))();
    CC24 = *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0x108000);
  }
  uVar2 = Ram00f050;
  uVar4 = CC24;
  if (uVar4 <= uVar2) {
    uVar2 = CC24IC;
    CC24IC = uVar2 & 0xff7f | 0x80;
  }
  return;
}



//////// isr_vec39_cc25 @ 1102f4  size 4
// callers: 

/* [high/b04] vector 0x39 CC25INT redirect: JMPS 0x11453E (isr_cc25_inj_scheduler) */

void isr_vec39_cc25(void)

{
  undefined2 uVar1;
  ushort unaff_r8;
  
  uVar1 = PSW;
  PSW = 0x7800;
  if (unaff_r8 == 0) {
    unaff_r8 = DAT_110608;
  }
                    /* WARNING: Could not recover jumptable at 0x114550. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)unaff_r8 | 0x110000))(uVar1);
  return;
}



//////// isr_vec3a_cc26 @ 1102f8  size 4
// callers: 

/* [high/b04] vector 0x3A CC26INT redirect: JMPS 0x11614C (isr_cc26_tick_1ms) */

void isr_vec3a_cc26(void)

{
  ushort uVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  ushort uVar5;
  byte bVar6;
  undefined2 uVar7;
  ushort uVar8;
  char in_RL2;
  char extraout_RH2;
  
  sVar3 = CC26;
  CC26 = sVar3 + 0xfa;
  sVar3 = os_ms_counter;
  os_ms_counter = sVar3 + 1;
  uVar1 = os_flags;
  if ((uVar1 & 0x4000) != 0) {
    uVar1 = sync_status;
    if ((uVar1 & 0x80) == 0) {
      uVar1 = CC24IC;
      CC24IC = uVar1 | 0x40;
      uVar1 = CCM6;
      CCM6 = uVar1 & 0xfff0 | 5;
    }
    uVar1 = CC19IC;
    CC19IC = uVar1 | 0x40;
    uVar1 = CCM4;
    CCM4 = uVar1 & 0xfff | 0xe000;
    uVar1 = T1IC;
    T1IC = uVar1 | 0x40;
    uVar1 = T01CON;
    T01CON = uVar1 & 0xb0ff | 0x4300;
    uVar7 = T01CON;
    T01CON = uVar7;
    uVar1 = T8IC;
    T8IC = uVar1 | 0x40;
    uVar1 = T78CON;
    T78CON = uVar1 & 0xb0ff | 0x4300;
    uVar7 = T78CON;
    T78CON = uVar7;
  }
  uVar1 = kline_rx_flags;
  if ((uVar1 & 4) != 0) {
    cVar2 = kline_periodic_tx_timer;
    if ((char)(cVar2 + -1) == '\0') {
      uVar1 = kline_rx_flags;
      if ((uVar1 & 2) != 0) {
        uVar1 = S0TIC;
        S0TIC = uVar1 | 0x40;
        bVar6 = kwp_resp_ready;
        S0TBUF._0_1_ = bVar6 | 0x80;
        uVar1 = kline_rx_flags;
        kline_rx_flags = uVar1 & 0xfffd;
      }
      kline_periodic_tx_timer = 0x2d;
    }
    else {
      kline_periodic_tx_timer = cVar2 + -1;
    }
  }
  cVar2 = os_cc26_div4;
  if (cVar2 == '\x03') {
    uVar1 = os_flags;
    os_flags = uVar1 | 0x100;
    os_cc26_div4 = 0;
  }
  else {
    cVar2 = os_cc26_div4;
    os_cc26_div4 = cVar2 + '\x01';
  }
  if ((((in_RL2 == '\x03') && (cVar2 = inj_run_state, cVar2 != '\x0f')) &&
      (cVar2 = immo_alt_authorize_code, cVar2 != '\x0f')) &&
     (cVar2 = os_poweroff_flag, cVar2 != -0x5b)) {
    uVar1 = XP1IC;
    XP1IC = uVar1 & 0xff3f | 0xc0;
  }
  uVar1 = adc_ign_key_volt;
  uVar1 = uVar1 & 0x3ff;
  adc_ign_key_volt_copy = uVar1;
  uVar5 = ign_coil_a_flags;
  if ((uVar5 & 0x10) == 0) {
    if (uVar1 < 0x8e) {
      cVar2 = DAT_00f753;
      DAT_00f753 = cVar2 + '\x01';
      cVar2 = DAT_00f753;
      if (cVar2 == '\b') {
        uVar5 = ign_coil_a_flags;
        ign_coil_a_flags = uVar5 | 0x10;
        DAT_00f753 = 0;
      }
    }
    else {
      DAT_00f753 = 0;
    }
  }
  else if (uVar1 < 0x8e) {
    DAT_00f753 = 0;
  }
  else {
    cVar2 = DAT_00f753;
    DAT_00f753 = cVar2 + '\x01';
    cVar2 = DAT_00f753;
    if (cVar2 == '\x06') {
      uVar5 = ign_coil_a_flags;
      ign_coil_a_flags = uVar5 & 0xffef;
      DAT_00f753 = 0;
    }
  }
  cVar2 = DAT_00f771;
  if (cVar2 == '\0') {
    DAT_00f771 = 4;
    uVar5 = DAT_00f9b0;
    adc_ch14_avg4 = uVar5 >> 2;
    DAT_00f9b0 = 0;
  }
  cVar2 = DAT_00f771;
  DAT_00f771 = cVar2 + -1;
  sVar3 = DAT_00f9b0;
  DAT_00f9b0 = sVar3 + uVar1;
  pwr_volt2_avg = (char)(uVar1 >> 2);
  uVar1 = adc_ch8_battery;
  cVar2 = DAT_00f770;
  if (cVar2 == '\0') {
    DAT_00f770 = 4;
    uVar5 = DAT_00f9ae;
    adc_batt_avg = uVar5 >> 2;
    DAT_00f9ae = 0;
  }
  cVar2 = DAT_00f770;
  DAT_00f770 = cVar2 + -1;
  sVar3 = DAT_00f9ae;
  DAT_00f9ae = sVar3 + (uVar1 & 0x3ff);
  pwr_vbat_avg = (char)((uVar1 & 0x3ff) >> 2);
  sVar3 = key_volt_hist_hi;
  sVar4 = DAT_00f8f8;
  key_volt_hist_hi = sVar3 << 1;
  DAT_00f8f8 = sVar4 * 2 - (sVar3 >> 0xf);
  sVar3 = DAT_00f8fa;
  sVar4 = DAT_00f8fc;
  DAT_00f8fa = sVar3 << 1;
  DAT_00f8fc = sVar4 * 2 - (sVar3 >> 0xf);
  uVar1 = adc_ign_key_volt;
  if (0xd4 < (uVar1 & 0x3ff)) {
    sVar3 = key_volt_hist_hi;
    key_volt_hist_hi = sVar3 + 1;
    sVar4 = DAT_00f8f8;
    DAT_00f8f8 = (sVar4 + 1) - (ushort)(sVar3 != -1);
  }
  if (0x162 < (uVar1 & 0x3ff)) {
    sVar3 = DAT_00f8fa;
    DAT_00f8fa = sVar3 + 1;
    sVar4 = DAT_00f8fc;
    DAT_00f8fc = (sVar4 + 1) - (ushort)(sVar3 != -1);
  }
  sVar3 = DAT_00f8fe;
  sVar4 = DAT_00f900;
  DAT_00f8fe = sVar3 << 1;
  DAT_00f900 = sVar4 * 2 - (sVar3 >> 0xf);
  sVar3 = DAT_00f902;
  sVar4 = DAT_00f904;
  DAT_00f902 = sVar3 << 1;
  DAT_00f904 = sVar4 * 2 - (sVar3 >> 0xf);
  uVar1 = adc_ch8_battery;
  if (0xd4 < (uVar1 & 0x3ff)) {
    sVar3 = DAT_00f8fe;
    DAT_00f8fe = sVar3 + 1;
    sVar4 = DAT_00f900;
    DAT_00f900 = (sVar4 + 1) - (ushort)(sVar3 != -1);
  }
  if (0x162 < (uVar1 & 0x3ff)) {
    sVar3 = DAT_00f902;
    DAT_00f902 = sVar3 + 1;
    sVar4 = DAT_00f904;
    DAT_00f904 = (sVar4 + 1) - (ushort)(sVar3 != -1);
  }
  uVar1 = ign_coil_a_flags;
  if ((uVar1 & 4) == 0) {
    uVar1 = adc_ch8_battery;
    adc_batt_snap = uVar1 & 0x3ff;
    uVar1 = adc_ch0_o2htr_fb1;
    adc_ch0_snap = uVar1 & 0x3ff;
    uVar1 = adc_ch1_o2htr_fb2;
    adc_ch1_snap = uVar1 & 0x3ff;
  }
  isr_vec7f_trap_1ms_ign();
  if (extraout_RH2 == '\t') {
    uVar5 = os_task_overrun;
    uVar1 = os_task_pending;
    uVar8 = os_task_overrun;
    os_task_overrun = uVar8 & 0xfeff | uVar5 & 0x100 | uVar1 & 0x100;
    uVar7 = os_task_pending;
    uVar5 = os_task_enable;
    uVar1 = os_task_pending;
    os_task_pending = uVar1 & 0xfeff | uVar5 & 0x100;
  }
  DAT_00fce2 = 0xf97a;
  __atomic(3);
  uVar1 = DAT_00fd68;
  if ((uVar1 & 8) == 0) {
    ADCON = 0x2af;
    uVar7 = T1;
    adc_scan_start_t1 = uVar7;
  }
  else {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 4;
  }
  return;
}



//////// isr_vec3b_cc27 @ 1102fc  size 4
// callers: 

/* [high/b04] vector 0x3B CC27INT redirect: JMPS 0x116D18 (immo_line_sample_isr) */

void isr_vec3b_cc27(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short in_r1;
  undefined1 auStack_82 [128];
  
  sVar5 = CC27;
  CC27 = sVar5 + 0x401;
  uVar1 = P2;
  if (7 < in_r1 + 1U) {
    immo_line_sample_reg = (short)(auStack_82 + 0x80) * 2 | (uVar1 & 0x400) >> 10;
    uVar3 = os_task_overrun;
    uVar1 = os_task_pending;
    uVar4 = os_task_overrun;
    os_task_overrun = uVar4 & 0xfbff | uVar3 & 0x400 | uVar1 & 0x400;
    uVar2 = os_task_pending;
    uVar3 = os_task_enable;
    uVar1 = os_task_pending;
    os_task_pending = uVar1 & 0xfbff | uVar3 & 0x400;
  }
  return;
}



//////// isr_vec3c_cc28 @ 110300  size 4
// callers: 

/* [high/b04] vector 0x3C CC28INT redirect: JMPS 0x1163BC (isr_cc28_dash_output) */

void isr_vec3c_cc28(void)

{
  undefined2 uVar1;
  short sVar2;
  byte bVar3;
  ushort uVar4;
  short sVar5;
  undefined1 auStack_82 [128];
  
  uVar4 = flags_fd6a;
  if ((uVar4 & 0x800) != 0) {
    uVar4 = CCM7;
    CCM7 = uVar4 & 0xfff8;
    bVar3 = out_fuel_pulse_count;
    out_fuel_pulse_count = 0;
    if (auStack_82 + bVar3 + 0x80 != (undefined1 *)0x0) {
      sVar5 = out_fuel_pulse_edge_cnt;
      out_fuel_pulse_edge_cnt = sVar5 + 1;
      uVar4 = P7;
      if ((uVar4 & 0x10) == 0) {
        uVar4 = P7;
        P7 = uVar4 | 0x10;
      }
      else {
        uVar4 = P7;
        P7 = uVar4 & 0xffef;
      }
    }
    sVar5 = T8;
    CC28 = sVar5 + 0xfa;
    uVar4 = CCM7;
    CCM7 = uVar4 & 0xfff8 | 6;
    return;
  }
  uVar4 = CCM7;
  CCM7 = uVar4 & 0xfff8;
  uVar4 = flags_fd6a;
  if ((uVar4 & 0x2000) == 0) {
    uVar4 = P7;
    if ((uVar4 & 0x10) == 0) {
      uVar4 = P7;
      P7 = uVar4 | 0x10;
      uVar4 = flags_fd6a;
      if (((uVar4 & 0x1000) == 0) || (uVar4 = out_dash_src_flag, (uVar4 & 0x100) != 0)) {
        sVar2 = os_ms_counter;
        sVar5 = out_dash_cc28_update_ms;
        if (999 < (ushort)(sVar2 - sVar5)) {
          uVar1 = os_ms_counter;
          out_dash_cc28_update_ms = uVar1;
          uVar4 = out_dash_src_flag;
          if ((uVar4 & 0x100) == 0) {
            sVar5 = out_dash_gauge_high;
            out_dash_cc28_high = sVar5;
            uVar1 = out_dash_gauge_period;
            out_dash_cc28_period = uVar1;
            goto LAB_1164d8;
          }
          uVar4 = flags_fd6a;
          flags_fd6a = uVar4 | 0x1000;
        }
        sVar5 = out_dash_pwm_high;
        out_dash_cc28_high = sVar5;
        uVar1 = out_dash_pwm_period;
        out_dash_cc28_period = uVar1;
      }
      else {
        sVar5 = out_dash_gauge_high;
        out_dash_cc28_high = sVar5;
        uVar1 = out_dash_gauge_period;
        out_dash_cc28_period = uVar1;
        uVar4 = flags_fd6a;
        flags_fd6a = uVar4 & 0xefff;
      }
    }
    else {
      uVar4 = P7;
      P7 = uVar4 & 0xffef;
      sVar5 = out_dash_cc28_period;
      sVar2 = out_dash_cc28_high;
      sVar5 = sVar5 - sVar2;
    }
  }
  else {
    uVar4 = P7;
    if ((uVar4 & 0x10) == 0) {
      uVar4 = P7;
      P7 = uVar4 | 0x10;
      uVar4 = flags_fd6a;
      if ((uVar4 & 0x4000) == 0) {
        uVar1 = out_dash_gauge_high;
        out_dash_cc28_high = uVar1;
        uVar1 = out_dash_gauge_period;
        out_dash_cc28_period = uVar1;
        uVar4 = flags_fd6a;
        flags_fd6a = uVar4 | 0x4000;
      }
      else {
        uVar1 = out_dash_pwm_high;
        out_dash_cc28_high = uVar1;
        uVar1 = out_dash_pwm_period;
        out_dash_cc28_period = uVar1;
        uVar4 = flags_fd6a;
        flags_fd6a = uVar4 & 0xbfff;
      }
      sVar2 = os_ms_counter;
      sVar5 = out_dash_cc28_update_ms;
      if ((ushort)(sVar2 - sVar5) < 1000) {
        sVar5 = out_dash_cc28_high;
      }
      else {
        uVar4 = flags_fd6a;
        flags_fd6a = uVar4 & 0xdfff;
        uVar1 = os_ms_counter;
        out_dash_cc28_update_ms = uVar1;
        sVar5 = out_dash_pwm_high;
        out_dash_cc28_high = sVar5;
        uVar1 = out_dash_pwm_period;
        out_dash_cc28_period = uVar1;
      }
    }
    else {
      uVar4 = P7;
      P7 = uVar4 & 0xffef;
      sVar5 = out_dash_cc28_period;
      sVar2 = out_dash_cc28_high;
      sVar5 = sVar5 - sVar2;
    }
  }
LAB_1164d8:
  sVar2 = T8;
  CC28 = sVar2 + sVar5;
  uVar4 = CCM7;
  CCM7 = uVar4 & 0xfff8 | 6;
  return;
}



//////// isr_vec3d_t7_unused @ 110304  size 4
// callers: 

/* [high/b04] vector 0x3D T7INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec3d_t7_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec3e_t8 @ 110308  size 4
// callers: 

/* [high/b04] vector 0x3E T8INT redirect: JMPS 0x1163B6 (isr_t8_overflow) */

void isr_vec3e_t8(void)

{
  short sVar1;
  
  sVar1 = crank_t8_ovf;
  crank_t8_ovf = sVar1 + 1;
  return;
}



//////// isr_vec3f_pwm @ 11030c  size 4
// callers: 

/* [high/b04] vector 0x3F PWMINT redirect: JMPS 0x1178D0 (isr_pwm_dispatch) */

void isr_vec3f_pwm(void)

{
  ushort uVar1;
  short sVar2;
  short extraout_r1;
  
  while( true ) {
    uVar1 = PWMCON0;
    sVar2 = PWMCON0;
    if (sVar2 == 0xfff || uVar1 < 0xfff) {
      return;
    }
    uVar1 = PWMCON0;
    uVar1 = uVar1 & 0x1000;
    if (uVar1 == 0) break;
    sVar2 = 0;
    if (uVar1 != 0) {
      sVar2 = LZCOUNT(uVar1);
    }
    uVar1 = PWMCON0;
    if ((uVar1 & 0x800U >> sVar2) != 0) {
      (*(code *)((uint3)*(ushort *)((uint3)(sVar2 * 2 + 0x469eU & 0x3fff) + 0x108000) | 0x110000))()
      ;
      sVar2 = extraout_r1;
    }
    uVar1 = PWMCON0;
    PWMCON0 = uVar1 & (0x7fffU >> sVar2 | 0x7fff << 0x10 - sVar2);
  }
  return;
}



//////// isr_vec40_xp0_can @ 110310  size 4
// callers: 

/* [high/b04] vector 0x40 XP0INT redirect: JMPS 0x1177FC (isr_xp0_can) */

void isr_vec40_xp0_can(void)

{
  byte bVar1;
  undefined2 uVar2;
  bool bVar3;
  undefined1 *puVar4;
  ushort uVar5;
  char cVar6;
  byte bVar7;
  ushort uVar8;
  short sVar9;
  ushort unaff_r8;
  ushort uVar10;
  
  uVar10 = unaff_r8 & 0xfffd;
  bVar3 = false;
  while (uVar8 = fuel_film_tipin_thresh_2 & 0xff, uVar8 != 0) {
    can_task2_buf = 0;
    if (uVar8 == 1) {
      uVar2 = PSW;
      if ((bool)((byte)uVar10 & 1 ^ (byte)uVar2 & 1)) {
        uVar8 = uVar10 & 1;
        uVar10 = DAT_10af00 >> 0xf;
        if (uVar8 == 1) {
          bVar7 = DAT_00f7f0;
          DAT_00f7f0 = bVar7 | 4;
        }
        else {
          bVar7 = DAT_00f7f0;
          DAT_00f7f0 = bVar7 | 8;
        }
      }
    }
    else {
      if (uVar8 == 2) {
        sVar9 = 0xe;
        uVar8 = 0xeff0;
        if ((DAT_10aff0 | 0xfcff) == 0xfeff) {
          uVar5 = 0xf7fe;
          cVar6 = '\b';
          puVar4 = (undefined1 *)0xeff7;
          do {
            *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x108000) = *puVar4;
            uVar5 = uVar5 + 1;
            cVar6 = cVar6 + -1;
            puVar4 = puVar4 + 1;
          } while (cVar6 != '\0');
          can_rx_dlc = (DAT_10aff6 & 0xf0) >> 4;
          DAT_10aff0 = 0x7dff;
        }
      }
      else {
        sVar9 = uVar8 - 3;
        uVar8 = sVar9 * 0x10 + 0xef10;
        *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x108000) = 0xfffd;
      }
      if ((*(byte *)((uint3)(uVar8 + 6 & 0x3fff) + 0x108000) & 8) == 0) {
        bVar7 = 2;
        uVar8 = DAT_00f7f4;
        DAT_00f7f4 = uVar8 | 0x8000U >> sVar9;
      }
      else {
        bVar7 = 1;
        uVar8 = DAT_00f7f2;
        DAT_00f7f2 = uVar8 | 0x8000U >> sVar9;
      }
      bVar1 = DAT_00f7f0;
      DAT_00f7f0 = bVar1 | bVar7;
    }
    bVar3 = true;
  }
  if (bVar3) {
    uVar8 = os_task_overrun;
    uVar10 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xfffb | uVar8 & 4 | uVar10 & 4;
    uVar2 = os_task_pending;
    uVar8 = os_task_enable;
    uVar10 = os_task_pending;
    os_task_pending = uVar10 & 0xfffb | uVar8 & 4;
  }
  return;
}



//////// isr_vec41_xp1 @ 110314  size 4
// callers: 

/* [high/b04] vector 0x41 XP1INT redirect: JMPS 0x114CEA (isr_xp1_inj_prime) */

void isr_vec41_xp1(ushort param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = XP1IC;
  XP1IC = uVar1 & 0xffbf;
  uVar2 = PSW;
  PSW = 0x7800;
  if (param_1 == 0) {
    param_1 = DAT_110612;
  }
                    /* WARNING: Could not recover jumptable at 0x114d02. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)param_1 | 0x110000))(uVar2);
  return;
}



//////// isr_vec42_xp2 @ 110318  size 4
// callers: 

/* [high/b04] vector 0x42 XP2INT redirect: JMPS 0x114A0C (isr_xp2_inj_update) */

void isr_vec42_xp2(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  short sVar4;
  char cVar5;
  short sVar6;
  short sVar7;
  undefined2 uVar8;
  char in_RL1;
  char in_RH1;
  char in_RL2;
  char in_RH2;
  byte bVar9;
  
  uVar1 = XP2IC;
  XP2IC = uVar1 & 0xffbf;
  uVar8 = PSW;
  PSW = 0x7800;
  uVar1 = inj_skip_flags;
  if ((((((uVar1 & 1) == 0) && (uVar1 = inj_mode_flags, (uVar1 & 0x800) == 0)) &&
       (uVar1 = DAT_00fdb8, (uVar1 & 1) == 0)) &&
      ((uVar1 = DAT_00fdba, (uVar1 & 1) == 0 && (uVar1 = DAT_00fdbe, (uVar1 & 1) == 0)))) &&
     (uVar1 = inj_mode_flags, (uVar1 & 0x10) == 0)) {
    if (in_RL1 == '\0') {
      cVar5 = T0._0_1_;
      cVar3 = inj_ref_tooth;
      bVar9 = (cVar5 + '\x01') - cVar3;
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (bVar9 < 0x78) {
        bVar2 = inj_start_window;
        if ((bVar9 < bVar2) && (bVar2 = inj_start_ofs_b, bVar2 <= bVar9)) {
          uVar1 = CC13IC;
          CC13IC = uVar1 | 0x80;
        }
        else {
          cVar5 = inj_start_ofs_b;
          cVar3 = inj_ref_tooth;
          bVar9 = cVar5 + cVar3;
          if (0x78 < bVar9) {
            bVar9 = bVar9 + 0x88;
          }
          CC13 = (ushort)bVar9;
        }
        uVar1 = CCM3;
        CCM3 = uVar1 & 0xff0f | 0x60;
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 | 1;
    }
    else if (in_RL1 == '\x01') {
      sVar4 = inj_pw_delta;
      if (sVar4 != 0) {
        if (sVar4 < 0) {
          sVar7 = CC13;
          __atomic(4);
          sVar6 = CC13;
          CC13 = sVar6 + sVar4;
          sVar6 = T1;
          if ((ushort)(sVar7 - sVar6) <= (ushort)-sVar4) {
            uVar1 = CCM3;
            CCM3 = uVar1 & 0xff8f;
            uVar1 = P2;
            P2 = uVar1 | 0x2000;
          }
        }
        else {
          sVar6 = CC13;
          CC13 = sVar6 + sVar4;
        }
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 | 1;
    }
    else {
      sVar4 = inj_extra_pulse_2;
      if (sVar4 != 0) {
        uVar1 = P2;
        P2 = uVar1 & 0xdfff;
        uVar1 = CCM3;
        CCM3 = uVar1 & 0xff0f | 0xd0;
        sVar6 = T1;
        CC13 = sVar4 + sVar6;
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 & 0xfffe;
    }
  }
  PSW = uVar8;
  uVar8 = PSW;
  PSW = 0x7800;
  uVar1 = inj_skip_flags;
  if (((((uVar1 & 2) == 0) && (uVar1 = inj_mode_flags, (uVar1 & 0x800) == 0)) &&
      (uVar1 = DAT_00fdb8, (uVar1 & 2) == 0)) &&
     (((uVar1 = DAT_00fdba, (uVar1 & 2) == 0 && (uVar1 = DAT_00fdbe, (uVar1 & 2) == 0)) &&
      (uVar1 = inj_mode_flags, (uVar1 & 0x20) == 0)))) {
    if (in_RH1 == '\0') {
      cVar5 = T0._0_1_;
      cVar3 = DAT_00f765;
      bVar9 = (cVar5 + '\x01') - cVar3;
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (bVar9 < 0x78) {
        bVar2 = inj_start_window;
        if ((bVar9 < bVar2) && (bVar2 = DAT_00f967, bVar2 <= bVar9)) {
          uVar1 = CC14IC;
          CC14IC = uVar1 | 0x80;
        }
        else {
          cVar5 = DAT_00f967;
          cVar3 = DAT_00f765;
          bVar9 = cVar5 + cVar3;
          if (0x78 < bVar9) {
            bVar9 = bVar9 + 0x88;
          }
          CC14 = (ushort)bVar9;
        }
        uVar1 = CCM3;
        CCM3 = uVar1 & 0xf0ff | 0x600;
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 | 2;
    }
    else if (in_RH1 == '\x01') {
      sVar4 = inj_pw_delta;
      if (sVar4 != 0) {
        if (sVar4 < 0) {
          sVar7 = CC14;
          __atomic(4);
          sVar6 = CC14;
          CC14 = sVar6 + sVar4;
          sVar6 = T1;
          if ((ushort)(sVar7 - sVar6) <= (ushort)-sVar4) {
            uVar1 = CCM3;
            CCM3 = uVar1 & 0xf8ff;
            uVar1 = P2;
            P2 = uVar1 | 0x4000;
          }
        }
        else {
          sVar6 = CC14;
          CC14 = sVar6 + sVar4;
        }
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 | 2;
    }
    else {
      sVar4 = inj_extra_pulse_2;
      if (sVar4 != 0) {
        uVar1 = P2;
        P2 = uVar1 & 0xbfff;
        uVar1 = CCM3;
        CCM3 = uVar1 & 0xf0ff | 0xd00;
        sVar6 = T1;
        CC14 = sVar4 + sVar6;
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 & 0xfffd;
    }
  }
  PSW = uVar8;
  uVar8 = PSW;
  PSW = 0x7800;
  uVar1 = inj_skip_flags;
  if (((((uVar1 & 4) == 0) && (uVar1 = inj_mode_flags, (uVar1 & 0x800) == 0)) &&
      (uVar1 = DAT_00fdb8, (uVar1 & 4) == 0)) &&
     (((uVar1 = DAT_00fdba, (uVar1 & 4) == 0 && (uVar1 = DAT_00fdbe, (uVar1 & 4) == 0)) &&
      (uVar1 = inj_mode_flags, (uVar1 & 0x40) == 0)))) {
    if (in_RL2 == '\0') {
      cVar5 = T0._0_1_;
      cVar3 = DAT_00f766;
      bVar9 = (cVar5 + '\x01') - cVar3;
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (bVar9 < 0x78) {
        bVar2 = inj_start_window;
        if ((bVar9 < bVar2) && (bVar2 = DAT_00f968, bVar2 <= bVar9)) {
          uVar1 = CC11IC;
          CC11IC = uVar1 | 0x80;
        }
        else {
          cVar5 = DAT_00f968;
          cVar3 = DAT_00f766;
          bVar9 = cVar5 + cVar3;
          if (0x78 < bVar9) {
            bVar9 = bVar9 + 0x88;
          }
          CC11 = (ushort)bVar9;
        }
        uVar1 = CCM2;
        CCM2 = uVar1 & 0xfff | 0x6000;
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 | 4;
    }
    else if (in_RL2 == '\x01') {
      sVar4 = inj_pw_delta;
      if (sVar4 != 0) {
        if (sVar4 < 0) {
          sVar7 = CC11;
          __atomic(4);
          sVar6 = CC11;
          CC11 = sVar6 + sVar4;
          sVar6 = T1;
          if ((ushort)(sVar7 - sVar6) <= (ushort)-sVar4) {
            uVar1 = CCM2;
            CCM2 = uVar1 & 0x8fff;
            uVar1 = P2;
            P2 = uVar1 | 0x800;
          }
        }
        else {
          sVar6 = CC11;
          CC11 = sVar6 + sVar4;
        }
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 | 4;
    }
    else {
      sVar4 = inj_extra_pulse_2;
      if (sVar4 != 0) {
        uVar1 = P2;
        P2 = uVar1 & 0xf7ff;
        uVar1 = CCM2;
        CCM2 = uVar1 & 0xfff | 0xd000;
        sVar6 = T1;
        CC11 = sVar4 + sVar6;
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 & 0xfffb;
    }
  }
  PSW = uVar8;
  uVar8 = PSW;
  PSW = 0x7800;
  uVar1 = inj_skip_flags;
  if ((((((uVar1 & 8) == 0) && (uVar1 = inj_mode_flags, (uVar1 & 0x800) == 0)) &&
       (uVar1 = DAT_00fdb8, (uVar1 & 8) == 0)) &&
      ((uVar1 = DAT_00fdba, (uVar1 & 8) == 0 && (uVar1 = DAT_00fdbe, (uVar1 & 8) == 0)))) &&
     (uVar1 = inj_mode_flags, (uVar1 & 0x80) == 0)) {
    if (in_RH2 == '\0') {
      cVar5 = T0._0_1_;
      cVar3 = DAT_00f767;
      bVar9 = (cVar5 + '\x01') - cVar3;
      if ((char)bVar9 < '\0') {
        bVar9 = bVar9 + 0x78;
      }
      if (bVar9 < 0x78) {
        bVar2 = inj_start_window;
        if ((bVar9 < bVar2) && (bVar2 = DAT_00f969, bVar2 <= bVar9)) {
          uVar1 = CC12IC;
          CC12IC = uVar1 | 0x80;
        }
        else {
          cVar5 = DAT_00f969;
          cVar3 = DAT_00f767;
          bVar9 = cVar5 + cVar3;
          if (0x78 < bVar9) {
            bVar9 = bVar9 + 0x88;
          }
          CC12 = (ushort)bVar9;
        }
        uVar1 = CCM3;
        CCM3 = uVar1 & 0xfff0 | 6;
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 | 8;
    }
    else if (in_RH2 == '\x01') {
      sVar4 = inj_pw_delta;
      if (sVar4 != 0) {
        if (sVar4 < 0) {
          sVar7 = CC12;
          __atomic(4);
          sVar6 = CC12;
          CC12 = sVar6 + sVar4;
          sVar6 = T1;
          if ((ushort)(sVar7 - sVar6) <= (ushort)-sVar4) {
            uVar1 = CCM3;
            CCM3 = uVar1 & 0xfff8;
            uVar1 = P2;
            P2 = uVar1 | 0x1000;
          }
        }
        else {
          sVar6 = CC12;
          CC12 = sVar6 + sVar4;
        }
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 | 8;
    }
    else {
      sVar4 = inj_extra_pulse_2;
      if (sVar4 != 0) {
        uVar1 = P2;
        P2 = uVar1 & 0xefff;
        uVar1 = CCM3;
        CCM3 = uVar1 & 0xfff0 | 0xd;
        sVar6 = T1;
        CC12 = sVar4 + sVar6;
      }
      uVar1 = crank_intake_flags;
      crank_intake_flags = uVar1 & 0xfff7;
    }
  }
  PSW = uVar8;
  uVar8 = PSW;
  uVar8 = PSW;
  uVar8 = PSW;
  return;
}



//////// isr_vec43_xp3_unused @ 11031c  size 4
// callers: 

/* [high/b04] vector 0x43 XP3INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec43_xp3_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec44_cc29_unused @ 110320  size 4
// callers: 

/* [high/b04] vector 0x44 CC29INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec44_cc29_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec45_cc30 @ 110324  size 4
// callers: 

/* [high/b04] vector 0x45 CC30INT redirect: JMPS 0x116CA4 (isr_cc30_freq_capture) */

void isr_vec45_cc30(void)

{
  undefined2 *puVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  
  uVar5 = PSW;
  PSW = 0xc800;
  PECC4 = 4;
  sVar4 = CC30;
  sVar3 = crank_freq_prev;
  crank_freq_prev = sVar4;
  bVar2 = crank_freq_ring_idx;
  crank_freq_in_period = sVar4 - sVar3;
  *(short *)((ushort)bVar2 * 2 + -0x762) = sVar4 - sVar3;
  puVar1 = (undefined2 *)(bVar2 + 1 & 7);
  crank_freq_ring_idx = (char)puVar1;
  PSW = *puVar1;
  uVar5 = PSW;
  uVar5 = PSW;
  uVar5 = PSW;
  return;
}



//////// isr_vec46_cc31_unused @ 110328  size 4
// callers: 

/* [high/b04] vector 0x46 CC31INT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec46_cc31_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec47_s0tb_unused @ 11032c  size 4
// callers: 

/* [high/b04] vector 0x47 S0TBINT: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec47_s0tb_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec48_trap_cc19_init_2 @ 110330  size 4
// callers: 000120

/* [high/b04] vector 0x48 software TRAP #0x48 redirect: JMPS 0x11692A (os_trap48_cc19_init) */

void isr_vec48_trap_cc19_init_2(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  
  cVar2 = idle_stepper_ph1_idx;
  cVar3 = idle_stepper_ph2_idx;
  cVar1 = idle_stepper_pos;
  idle_stepper_ph1_idx = cVar2;
  DAT_00e78c = cVar2 + '\x01';
  DAT_00e78d = cVar2 + '\x02';
  idle_stepper_ph2_idx = cVar3;
  DAT_00e78f = cVar3 + '\x01';
  DAT_00e790 = cVar3 + '\x02';
  idle_stepper_pos = cVar1;
  idle_stepper_pos_p1 = cVar1 + '\x01';
  idle_stepper_pos_p2 = cVar1 + '\x02';
  idle_stepper_initial_phase();
  uVar4 = CCM4;
  CCM4 = uVar4 & 0xfff;
  sVar6 = CC19;
  sVar5 = idle_stepper_step_interval;
  CC19 = sVar6 + sVar5;
  uVar4 = CC19IC;
  CC19IC = uVar4 & 0xff10 | 0xef;
  uVar4 = CCM4;
  CCM4 = uVar4 & 0xfff | 0xe000;
  return;
}



//////// isr_vec49_unused @ 110334  size 4
// callers: 

/* [high/b04] vector 0x49 software TRAP #0x49: unused, JMPS-to-self trap (watchdog reset) */

void isr_vec49_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec4a_unused @ 110338  size 4
// callers: 

/* [high/b05] vector 0x4a redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec4a_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec4b_unused @ 11033c  size 4
// callers: 

/* [high/b05] vector 0x4b redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec4b_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec4c_unused @ 110340  size 4
// callers: 

/* [high/b05] vector 0x4c redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec4c_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec4d_unused @ 110344  size 4
// callers: 

/* [high/b05] vector 0x4d redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec4d_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec4e_unused @ 110348  size 4
// callers: 

/* [high/b05] vector 0x4e redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec4e_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec4f_unused @ 11034c  size 4
// callers: 

/* [high/b05] vector 0x4f redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec4f_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec50_unused @ 110350  size 4
// callers: 

/* [high/b05] vector 0x50 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec50_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec51_unused @ 110354  size 4
// callers: 

/* [high/b05] vector 0x51 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec51_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec52_unused @ 110358  size 4
// callers: 

/* [high/b05] vector 0x52 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec52_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec53_unused @ 11035c  size 4
// callers: 

/* [high/b05] vector 0x53 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec53_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec54_unused @ 110360  size 4
// callers: 

/* [high/b05] vector 0x54 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec54_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec55_unused @ 110364  size 4
// callers: 

/* [high/b05] vector 0x55 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec55_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec56_unused @ 110368  size 4
// callers: 

/* [high/b05] vector 0x56 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec56_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec57_unused @ 11036c  size 4
// callers: 

/* [high/b05] vector 0x57 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec57_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec58_unused @ 110370  size 4
// callers: 

/* [high/b05] vector 0x58 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec58_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec59_unused @ 110374  size 4
// callers: 

/* [high/b05] vector 0x59 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec59_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec5a_unused @ 110378  size 4
// callers: 

/* [high/b05] vector 0x5a redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec5a_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec5b_unused @ 11037c  size 4
// callers: 

/* [high/b05] vector 0x5b redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec5b_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec5c_unused @ 110380  size 4
// callers: 

/* [high/b05] vector 0x5c redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec5c_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec5d_unused @ 110384  size 4
// callers: 

/* [high/b05] vector 0x5d redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec5d_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec5e_unused @ 110388  size 4
// callers: 

/* [high/b05] vector 0x5e redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec5e_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec5f_sync_reset @ 11038c  size 4
// callers: 00017c

/* [high/b05] vector 0x5f redirect: JMPS 0x1140c0 (isr_trap5f_sync_reset) - reset tooth-table
   pointer to pre-sync list 0x1104F4 (crank sync) */

void isr_vec5f_sync_reset(void)

{
  return;
}



//////// os_vec60_cc22_seq_start @ 110390  size 4
// callers: 000180

/* [high/b05] vector 0x60 redirect: JMPS 0x116d42 (os_trap60_cc22_seq_start) - preload register bank
   0xFAE0 and arm the CC22 output sequencer */

void os_vec60_cc22_seq_start(void)

{
  ushort uVar1;
  
  uVar1 = CC22IC;
  CC22IC = uVar1 & 0xffc0 | 0x22;
  uVar1 = CC22IC;
  CC22IC = uVar1 & 0xff3f;
  uVar1 = CCM5;
  CCM5 = uVar1 & 0xf8ff | 0x800;
  return;
}



//////// os_vec61_unused @ 110394  size 4
// callers: 

/* [high/b05] vector 0x61 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec61_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec62_spi_diag_debounce @ 110398  size 4
// callers: 000188

/* [high/b05] vector 0x62 redirect: JMPS 0x116d60 (os_trap62_spi_diag_debounce) - debounce SPI
   driver status bits 0xF8E0->0xF8E2 */

void os_vec62_spi_diag_debounce(void)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = out_driver_status_raw;
  if ((uVar1 & 0x400) == 0) {
    sVar2 = out_driver_status_deb_cnt3;
    if (sVar2 == 0) {
      uVar1 = out_driver_status_deb;
      out_driver_status_deb = uVar1 & 0xfbff;
    }
    else {
      out_driver_status_deb_cnt3 = sVar2 + -1;
      uVar1 = out_driver_status_deb;
      out_driver_status_deb = uVar1 | 0x400;
    }
  }
  else {
    out_driver_status_deb_cnt3 = 0x178;
    uVar1 = out_driver_status_deb;
    out_driver_status_deb = uVar1 & 0xfbff;
  }
  uVar1 = out_driver_status_raw;
  if ((uVar1 & 0x4000) == 0) {
    sVar2 = out_driver_status_deb_cnt2;
    if (sVar2 == 0) {
      uVar1 = out_driver_status_deb;
      out_driver_status_deb = uVar1 & 0xbfff;
    }
    else {
      out_driver_status_deb_cnt2 = sVar2 + -1;
      uVar1 = out_driver_status_deb;
      out_driver_status_deb = uVar1 | 0x4000;
    }
  }
  else {
    out_driver_status_deb_cnt2 = 0x178;
    uVar1 = out_driver_status_deb;
    out_driver_status_deb = uVar1 & 0xbfff;
  }
  uVar1 = out_driver_status_raw;
  if ((uVar1 & 0x1000) == 0) {
    sVar2 = out_driver_status_deb_cnt1;
    if (sVar2 == 0) {
      uVar1 = out_driver_status_deb;
      out_driver_status_deb = uVar1 & 0xefff;
    }
    else {
      out_driver_status_deb_cnt1 = sVar2 + -1;
      uVar1 = out_driver_status_deb;
      out_driver_status_deb = uVar1 | 0x1000;
    }
  }
  else {
    out_driver_status_deb_cnt1 = 0x178;
    uVar1 = out_driver_status_deb;
    out_driver_status_deb = uVar1 & 0xefff;
  }
  uVar1 = out_driver_status_raw;
  if ((uVar1 & 0x100) == 0) {
    sVar2 = out_driver_status_deb_cnt0;
    if (sVar2 == 0) {
      uVar1 = out_driver_status_deb;
      out_driver_status_deb = uVar1 & 0xfeff;
    }
    else {
      out_driver_status_deb_cnt0 = sVar2 + -1;
      uVar1 = out_driver_status_deb;
      out_driver_status_deb = uVar1 | 0x100;
    }
  }
  else {
    out_driver_status_deb_cnt0 = 0x178;
    uVar1 = out_driver_status_deb;
    out_driver_status_deb = uVar1 & 0xfeff;
  }
  return;
}



//////// isr_vec63_knock_init @ 11039c  size 4
// callers: 00018c

/* [high/b05] vector 0x63 redirect: JMPS 0x116812 (isr_trap63_knock_init) - initialise the knock
   measurement window at sync */

void isr_vec63_knock_init(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = CC0IC;
  CC0IC = uVar2 & 0xffbf;
  uVar2 = P2;
  P2 = uVar2 & 0xfffe;
  uVar2 = CCM0;
  CCM0 = uVar2 & 0xfff8;
  uVar2 = sync_status;
  if ((uVar2 & 0x4000) == 0) {
    knock_win_tooth = 0xf;
  }
  else {
    knock_win_tooth = 0x4b;
  }
  uVar2 = os_flags;
  if ((uVar2 & 0x10) == 0) {
    knock_win_cyl = 0;
  }
  else {
    knock_win_cyl = 2;
  }
  uVar2 = os_flags;
  os_flags = uVar2 & 0xfff7;
  uVar2 = knk_window_start_ticks;
  uVar3 = knk_window_end_ticks;
  cVar1 = knock_win_tooth;
  CC0 = (ushort)(byte)(((char)(uVar2 >> 4) + cVar1) - 1);
  uVar2 = CCM0;
  CCM0 = uVar2 & 0xfff0 | 6;
  uVar2 = CC0IC;
  CC0IC = uVar2 & 0xff7f;
  uVar2 = CC0IC;
  CC0IC = uVar2 | 0x40;
  return;
}



//////// isr_vec64_fatal_reset @ 1103a0  size 4
// callers: 

/* [high/b05] vector 0x64 redirect: JMPS 0x11bcca (isr_trap64_fatal_reset) - store error code 0xE631
   and execute SRST software reset */

void isr_vec64_fatal_reset(void)

{
  os_fatal_reason_ptr = 0xe631;
  os_fatal_reason_chk = 0x829e;
  do {
    __software_reset();
  } while( true );
}



//////// isr_vec65_fatal_reset @ 1103a4  size 4
// callers: 

/* [high/b05] vector 0x65 redirect: JMPS 0x11bce4 (isr_trap65_fatal_reset) - store error code 0xE62E
   and execute SRST software reset */

void isr_vec65_fatal_reset(void)

{
  os_fatal_reason_ptr = 0xe62e;
  os_fatal_reason_chk = 0x829b;
  do {
    __software_reset();
  } while( true );
}



//////// isr_vec66_fatal_reset @ 1103a8  size 4
// callers: 

/* [high/b05] vector 0x66 redirect: JMPS 0x11bcfe (isr_trap66_fatal_reset) - store error code 0xE62F
   and execute SRST software reset */

void isr_vec66_fatal_reset(void)

{
  os_fatal_reason_ptr = 0xe62f;
  os_fatal_reason_chk = 0x829c;
  do {
    __software_reset();
  } while( true );
}



//////// os_vec67_unused @ 1103ac  size 4
// callers: 

/* [high/b05] vector 0x67 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec67_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec68_unused @ 1103b0  size 4
// callers: 

/* [high/b05] vector 0x68 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec68_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec69_unused @ 1103b4  size 4
// callers: 

/* [high/b05] vector 0x69 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec69_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec6a_unused @ 1103b8  size 4
// callers: 

/* [high/b05] vector 0x6a redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec6a_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec6b_unused @ 1103bc  size 4
// callers: 

/* [high/b05] vector 0x6b redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec6b_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec6c_unused @ 1103c0  size 4
// callers: 

/* [high/b05] vector 0x6c redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec6c_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec6d_unused @ 1103c4  size 4
// callers: 

/* [high/b05] vector 0x6d redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec6d_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec6e_unused @ 1103c8  size 4
// callers: 

/* [high/b05] vector 0x6e redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec6e_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec6f_unused @ 1103cc  size 4
// callers: 

/* [high/b05] vector 0x6f redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec6f_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec70_unused @ 1103d0  size 4
// callers: 

/* [high/b05] vector 0x70 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec70_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// os_vec71_unused @ 1103d4  size 4
// callers: 

/* [high/b05] vector 0x71 redirect slot, unused: JMPS to self (endless loop -> watchdog reset) */

void os_vec71_unused(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_72 @ 1103d8  size 4
// callers: 

void isr_vec_72(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_73 @ 1103dc  size 4
// callers: 

void isr_vec_73(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_74 @ 1103e0  size 4
// callers: 

void isr_vec_74(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_75 @ 1103e4  size 4
// callers: 

void isr_vec_75(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_76 @ 1103e8  size 4
// callers: 

void isr_vec_76(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_77 @ 1103ec  size 4
// callers: 

void isr_vec_77(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_78 @ 1103f0  size 4
// callers: 

void isr_vec_78(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_79 @ 1103f4  size 4
// callers: 

void isr_vec_79(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_7a @ 1103f8  size 4
// callers: 

void isr_vec_7a(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_7b @ 1103fc  size 4
// callers: 

void isr_vec_7b(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_7c @ 110400  size 4
// callers: 

void isr_vec_7c(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_vec_7d @ 110404  size 4
// callers: 0001f4

void isr_vec_7d(void)

{
  ushort uVar1;
  
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xff0f | 0x60;
  uVar1 = CC13IC;
  CC13IC = uVar1 | 0x40;
  uVar1 = P2;
  P2 = uVar1 | 0x2000;
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xf0ff | 0x600;
  uVar1 = CC14IC;
  CC14IC = uVar1 | 0x40;
  uVar1 = P2;
  P2 = uVar1 | 0x4000;
  uVar1 = CCM2;
  CCM2 = uVar1 & 0xfff | 0x6000;
  uVar1 = CC11IC;
  CC11IC = uVar1 | 0x40;
  uVar1 = P2;
  P2 = uVar1 | 0x800;
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xfff0 | 6;
  uVar1 = CC12IC;
  CC12IC = uVar1 | 0x40;
  uVar1 = P2;
  P2 = uVar1 | 0x1000;
  uVar1 = inj_mode_flags;
  inj_mode_flags = uVar1 & 0xfeff;
  uVar1 = inj_mode_flags;
  inj_mode_flags = uVar1 | 0x200;
  inj_prime_flags = 0;
  inj_skip_flags = 0;
  DAT_00fdb8 = 0;
  return;
}



//////// isr_vec_7e @ 110408  size 4
// callers: 0001f8

void isr_vec_7e(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  
  uVar2 = CCM0;
  CCM0 = uVar2 & 0xff0f | 0x60;
  uVar2 = CC1IC;
  CC1IC = uVar2 | 0x40;
  __atomic(1);
  uVar2 = CCM0;
  CCM0 = uVar2 & 0xf0ff | 0x600;
  uVar2 = CC2IC;
  CC2IC = uVar2 | 0x40;
  uVar2 = ign_coil_a_flags;
  ign_coil_a_flags = uVar2 | 0x80;
  uVar2 = ign_coil_a_flags;
  if ((uVar2 & 0x80) != 0) {
    cVar1 = crank_cyl_seg_p81;
    if ((cVar1 == '\0') || (cVar1 == '\x01')) {
      uVar2 = CC1;
      if (uVar2 < 0x3d) {
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 & 0xfffd;
      }
      else {
        sVar3 = CC1;
        CC1 = sVar3 + -0x3c;
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 | 2;
      }
      uVar2 = CC2;
      if (uVar2 < 0x3d) {
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 & 0xffdf;
      }
      else {
        sVar3 = CC2;
        CC2 = sVar3 + -0x3c;
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 | 0x20;
      }
    }
    else {
      uVar2 = CC1;
      sVar3 = CC1;
      if (sVar3 == 0x3c || 0x3c < uVar2) {
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 & 0xfffd;
      }
      else {
        sVar3 = CC1;
        CC1 = sVar3 + 0x3c;
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 | 2;
      }
      uVar2 = CC2;
      sVar3 = CC2;
      if (sVar3 == 0x3c || 0x3c < uVar2) {
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 & 0xffdf;
      }
      else {
        sVar3 = CC2;
        CC2 = sVar3 + 0x3c;
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 | 0x20;
      }
    }
  }
  uVar2 = ign_coil_a_flags;
  ign_coil_a_flags = uVar2 & 0xfbff;
  uVar2 = CC8IC;
  CC8IC = uVar2 & 0xff7f;
  uVar2 = CCM2;
  CCM2 = uVar2 & 0xfff0;
  __atomic(1);
  uVar2 = CC8IC;
  CC8IC = uVar2 & 0xff80 | 0x68;
  uVar2 = CC9IC;
  CC9IC = uVar2 & 0xff7f;
  uVar2 = CCM2;
  CCM2 = uVar2 & 0xff0f;
  __atomic(1);
  uVar2 = CC9IC;
  CC9IC = uVar2 & 0xff80 | 0x69;
  return;
}



//////// isr_vec_7f @ 11040c  size 4
// callers: 

/* WARNING: Removing unreachable block (ram,0x115e96) */
/* WARNING: Removing unreachable block (ram,0x115ea4) */
/* WARNING: Removing unreachable block (ram,0x115c4e) */
/* WARNING: Removing unreachable block (ram,0x115ba8) */
/* WARNING: Removing unreachable block (ram,0x115c68) */
/* WARNING: Removing unreachable block (ram,0x115c76) */
/* WARNING: Removing unreachable block (ram,0x115dd6) */
/* WARNING: Removing unreachable block (ram,0x115e7c) */

void isr_vec_7f(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  undefined2 uVar9;
  byte bVar10;
  undefined1 *puVar11;
  undefined1 uVar13;
  undefined2 *puVar12;
  undefined1 auStack_100 [254];
  
  uVar9 = PSW;
  PSW = 0xa800;
  cVar3 = ign_coil_diag_timer;
  uVar13 = (undefined1)((ushort)auStack_100 >> 8);
  if (cVar3 != '\0') {
    cVar3 = ign_coil_diag_timer;
    ign_coil_diag_timer = cVar3 + -1;
  }
  uVar1 = adc_ch3_coil_fb;
  uVar1 = uVar1 & 0x3ff;
  uVar2 = ign_coil_a_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar2 = P2;
    if (((uVar2 & 2) == 0) || (uVar2 = ign_coil_dwell_flags, (uVar2 & 8) != 0)) {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 & 0xfff7;
      uVar2 = ign_coil_dwell_flags;
      if ((uVar2 & 0x400) == 0) {
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 & 0xf7ff;
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 & 0xefff;
      }
      else {
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 & 0xfbff;
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 | 0x1000;
      }
    }
    else {
      uVar2 = ign_coil_dwell_flags;
      if ((uVar2 & 0x400) == 0) {
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 | 0x400;
        uVar2 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar2 | 0x800;
      }
    }
    uVar2 = ign_coil_dwell_flags;
    if ((uVar2 & 0x400) == 0) {
      sVar7 = adc_scan_start_t1;
      sVar4 = ign_coil_a_spark_time;
      if (sVar7 + 0x32 == sVar4 || (sVar7 + 0x32) - sVar4 < 0) goto LAB_115b74;
    }
    else {
LAB_115b74:
      uVar2 = ign_coil_dwell_flags;
      if ((uVar2 & 0x800) != 0) {
        sVar4 = ign_coil_a_dwell_start;
        sVar7 = adc_scan_start_t1;
        if (sVar4 + 0xc == sVar7 || (sVar4 + 0xc) - sVar7 < 0) {
          uVar2 = sync_status;
          if ((uVar2 & 0x10) == 0) {
            sVar4 = crank_t180_hi;
            uVar2 = crank_t180_lo;
            if ((sVar4 == 0) && (uVar2 < 5000)) {
              uVar5 = P2;
              uVar2 = PSW;
              PSW = uVar2 & 0xfffd | ((uVar5 & 4) >> 2) << 1;
              sVar7 = ign_coil_b_spark_time;
              sVar4 = DAT_00f91a;
              sVar8 = adc_scan_start_t1;
              if (sVar7 + sVar4 != sVar8 && -1 < (sVar7 + sVar4) - sVar8) goto LAB_115c12;
            }
          }
          DAT_00f954 = uVar1;
          uVar2 = DAT_00f956;
          uVar5 = DAT_00f956;
          if (uVar1 != uVar5 && uVar2 <= uVar1) {
            DAT_00f956 = uVar1;
          }
          cVar3 = hw_driver_err_cnt_a;
          uVar2 = DAT_00f91e;
          uVar5 = DAT_00f91e;
          if (uVar1 == uVar5 || uVar1 < uVar2) {
            bVar10 = cVar3 - 1;
            if (cVar3 == '\0') {
              bVar10 = 0;
            }
          }
          else {
            uVar2 = DAT_00f926;
            DAT_00f926 = uVar2 | 1;
            DAT_00f75d = 0x10;
            uVar2 = DAT_00f92a;
            DAT_00f92a = uVar2 & 0xfffe;
            bVar10 = cVar3 + 0x7f;
          }
          hw_driver_err_cnt_a = bVar10;
          if (bVar10 < 0x80) {
            uVar2 = ign_coil_a_flags;
            ign_coil_a_flags = uVar2 & 0xfeff;
          }
          else {
            uVar2 = ign_coil_a_flags;
            ign_coil_a_flags = uVar2 | 0x100;
          }
          uVar2 = ign_coil_dwell_flags;
          ign_coil_dwell_flags = uVar2 & 0xf7ff;
        }
      }
LAB_115c12:
      uVar2 = ign_coil_dwell_flags;
      if (((uVar2 & 0x1000) != 0) || (uVar2 = P2, (uVar2 & 2) != 0)) {
        sVar7 = ign_coil_a_dwell_start;
        sVar4 = ign_coil_diag_thresh;
        sVar8 = adc_scan_start_t1;
        if (sVar7 + sVar4 == sVar8 || (sVar7 + sVar4) - sVar8 < 0) {
          uVar2 = sync_status;
          if ((uVar2 & 0x10) == 0) {
            sVar4 = crank_t180_hi;
            uVar2 = crank_t180_lo;
            if ((sVar4 == 0) && (uVar2 < 5000)) {
              uVar2 = ign_coil_a_flags;
              if ((uVar2 & 0x80) == 0) {
                uVar5 = P2;
                uVar2 = PSW;
                PSW = uVar2 & 0xfffd | ((uVar5 & 4) >> 2) << 1;
              }
              sVar4 = ign_coil_b_spark_time;
              sVar7 = adc_scan_start_t1;
              if (-1 < sVar4 - sVar7) goto LAB_115c94;
              uVar5 = P2;
              uVar2 = PSW;
              PSW = uVar2 & 0xfffd | ((uVar5 & 4) >> 2) << 1;
            }
          }
          sVar4 = key_volt_hist_hi;
          if ((sVar4 == -1) && (uVar2 = ign_coil_a_flags, (uVar2 & 0x20) != 0)) {
            DAT_00f94c = uVar1;
            uVar2 = ign_coil_dwell_flags;
            ign_coil_dwell_flags = uVar2 | 0x2000;
          }
        }
      }
    }
LAB_115c94:
    uVar2 = ign_coil_dwell_flags;
    if (((uVar2 & 0x1000) != 0) && (uVar2 = ign_coil_dwell_flags, (uVar2 & 0x2000) != 0)) {
      uVar2 = DAT_00f94c;
      adc_track_min = uVar2;
      uVar5 = adc_track_max;
      if (uVar2 < uVar5) {
        adc_track_max = uVar2;
      }
      uVar5 = DAT_00f94c;
      uVar2 = DAT_00f91c;
      if (uVar5 < uVar2) {
        uVar2 = DAT_00f922;
        DAT_00f922 = uVar2 | 1;
        DAT_00f75d = 0x10;
        uVar2 = DAT_00f92a;
        DAT_00f92a = uVar2 & 0xfffe;
        uVar2 = DAT_00f924;
        DAT_00f924 = uVar2 | 1;
        DAT_00f75d = 0x10;
        uVar2 = DAT_00f92a;
        DAT_00f92a = uVar2 & 0xfffe;
        cVar3 = DAT_00e63f;
        DAT_00e63f = cVar3 + '\x01';
      }
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 & 0xefff;
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 & 0xf7ff;
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 & 0xdfff;
    }
    uVar6 = DAT_00f926;
    uVar5 = DAT_00f924;
    uVar2 = DAT_00f922;
    uVar2 = uVar6 | uVar5 | uVar2;
    DAT_00f928 = uVar2;
    cVar3 = ign_coil_diag_timer;
    puVar11 = (undefined1 *)(uVar2 & 0xff00);
    if (cVar3 == '\0') {
      uVar2 = DAT_00f928;
      if ((uVar2 & 1) == 0) {
        cVar3 = DAT_00f75d;
        if (cVar3 == '\0') {
          uVar2 = DAT_00f92a;
          puVar11 = (undefined1 *)(uVar2 & 0xfffe);
          DAT_00f92a = puVar11;
        }
        else {
          DAT_00f75d = cVar3 + -1;
          uVar2 = DAT_00f92a;
          puVar11 = (undefined1 *)(uVar2 | 1);
          DAT_00f92a = puVar11;
        }
      }
      else {
        DAT_00f75d = 0x10;
        uVar2 = DAT_00f92a;
        puVar11 = (undefined1 *)(uVar2 & 0xfffe);
        DAT_00f92a = puVar11;
      }
    }
    uVar13 = (undefined1)((ushort)puVar11 >> 8);
  }
  else {
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xfbff;
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xf7ff;
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xefff;
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xdfff;
  }
  uVar2 = ign_coil_a_flags;
  if ((uVar2 & 0x200) != 0) {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 & 0x7fff;
    uVar1 = inj_mode_flags;
    inj_mode_flags = uVar1 & 0xfffe;
    uVar1 = inj_mode_flags;
    inj_mode_flags = uVar1 & 0xfffd;
    uVar1 = inj_mode_flags;
    inj_mode_flags = uVar1 & 0xfffb;
    goto LAB_115f90;
  }
  uVar2 = P2;
  if (((uVar2 & 4) == 0) || (uVar2 = ign_coil_dwell_flags, (uVar2 & 0x80) != 0)) {
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xff7f;
    uVar2 = ign_coil_dwell_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 & 0xfffe;
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 & 0xfffd;
    }
    else {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 & 0x7fff;
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 2;
    }
  }
  else {
    uVar2 = ign_coil_dwell_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 | 0x8000;
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 1;
    }
  }
  uVar2 = ign_coil_dwell_flags;
  if ((uVar2 & 0x8000) == 0) {
    sVar7 = adc_scan_start_t1;
    sVar4 = ign_coil_b_spark_time;
    if (sVar7 + 0x32 == sVar4 || (sVar7 + 0x32) - sVar4 < 0) goto LAB_115da2;
  }
  else {
LAB_115da2:
    uVar2 = inj_mode_flags;
    if ((uVar2 & 1) != 0) {
      sVar4 = ign_coilb_test_time;
      sVar7 = adc_scan_start_t1;
      if (sVar4 + 0xc == sVar7 || (sVar4 + 0xc) - sVar7 < 0) {
        uVar2 = sync_status;
        if ((uVar2 & 0x10) == 0) {
          sVar4 = crank_t180_hi;
          uVar2 = crank_t180_lo;
          if ((sVar4 == 0) && (uVar2 < 5000)) {
            uVar5 = P2;
            uVar2 = PSW;
            PSW = uVar2 & 0xfffd | uVar5 & 2;
            sVar7 = ign_coil_a_spark_time;
            sVar4 = DAT_00f91a;
            sVar8 = adc_scan_start_t1;
            if (sVar7 + sVar4 != sVar8 && -1 < (sVar7 + sVar4) - sVar8) goto LAB_115e40;
          }
        }
        DAT_00f954 = uVar1;
        uVar2 = DAT_00f956;
        uVar5 = DAT_00f956;
        if (uVar1 != uVar5 && uVar2 <= uVar1) {
          DAT_00f956 = uVar1;
        }
        cVar3 = hw_driver_err_cnt_b;
        uVar2 = DAT_00f91e;
        uVar5 = DAT_00f91e;
        if (uVar1 == uVar5 || uVar1 < uVar2) {
          bVar10 = cVar3 - 1;
          if (cVar3 == '\0') {
            bVar10 = 0;
          }
        }
        else {
          uVar2 = DAT_00f926;
          DAT_00f926 = uVar2 | 2;
          DAT_00f75e = 0x10;
          uVar2 = DAT_00f92a;
          DAT_00f92a = uVar2 & 0xfffd;
          bVar10 = cVar3 + 0x7f;
        }
        hw_driver_err_cnt_b = bVar10;
        if (bVar10 < 0x80) {
          uVar2 = ign_coil_a_flags;
          ign_coil_a_flags = uVar2 & 0xfdff;
        }
        else {
          uVar2 = ign_coil_a_flags;
          ign_coil_a_flags = uVar2 | 0x200;
        }
        uVar2 = inj_mode_flags;
        inj_mode_flags = uVar2 & 0xfffe;
      }
    }
LAB_115e40:
    uVar2 = inj_mode_flags;
    if (((uVar2 & 2) != 0) || (uVar2 = P2, (uVar2 & 4) != 0)) {
      sVar7 = ign_coilb_test_time;
      sVar4 = ign_coil_diag_thresh;
      sVar8 = adc_scan_start_t1;
      if (sVar7 + sVar4 == sVar8 || (sVar7 + sVar4) - sVar8 < 0) {
        uVar2 = sync_status;
        if ((uVar2 & 0x10) == 0) {
          sVar4 = crank_t180_hi;
          uVar2 = crank_t180_lo;
          if ((sVar4 == 0) && (uVar2 < 5000)) {
            uVar2 = ign_coil_a_flags;
            if ((uVar2 & 0x80) == 0) {
              uVar5 = P2;
              uVar2 = PSW;
              PSW = uVar2 & 0xfffd | uVar5 & 2;
            }
            sVar4 = ign_coil_a_spark_time;
            sVar7 = adc_scan_start_t1;
            if (-1 < sVar4 - sVar7) goto LAB_115ec2;
            uVar5 = P2;
            uVar2 = PSW;
            PSW = uVar2 & 0xfffd | uVar5 & 2;
          }
        }
        sVar4 = key_volt_hist_hi;
        if ((sVar4 == -1) && (uVar2 = ign_coil_a_flags, (uVar2 & 0x20) != 0)) {
          DAT_00f952 = uVar1;
          uVar1 = inj_mode_flags;
          inj_mode_flags = uVar1 | 4;
        }
      }
    }
  }
LAB_115ec2:
  uVar1 = inj_mode_flags;
  if (((uVar1 & 2) != 0) && (uVar1 = inj_mode_flags, (uVar1 & 4) != 0)) {
    uVar1 = DAT_00f952;
    adc_track_min = uVar1;
    uVar2 = adc_track_max;
    if (uVar1 < uVar2) {
      adc_track_max = uVar1;
    }
    uVar2 = DAT_00f952;
    uVar1 = DAT_00f91c;
    if (uVar2 < uVar1) {
      uVar1 = DAT_00f922;
      DAT_00f922 = uVar1 | 2;
      DAT_00f75e = 0x10;
      uVar1 = DAT_00f92a;
      DAT_00f92a = uVar1 & 0xfffd;
      uVar1 = DAT_00f924;
      DAT_00f924 = uVar1 | 2;
      DAT_00f75e = 0x10;
      uVar1 = DAT_00f92a;
      DAT_00f92a = uVar1 & 0xfffd;
      cVar3 = DAT_00e641;
      DAT_00e641 = cVar3 + '\x01';
    }
    uVar1 = inj_mode_flags;
    inj_mode_flags = uVar1 & 0xfffd;
    uVar1 = inj_mode_flags;
    inj_mode_flags = uVar1 & 0xfffe;
    uVar1 = inj_mode_flags;
    inj_mode_flags = uVar1 & 0xfffb;
  }
  uVar5 = DAT_00f926;
  uVar2 = DAT_00f924;
  uVar1 = DAT_00f922;
  uVar1 = uVar5 | uVar2 | uVar1;
  DAT_00f928 = uVar1;
  cVar3 = ign_coil_diag_timer;
  puVar11 = (undefined1 *)(uVar1 & 0xff00);
  if (cVar3 == '\0') {
    uVar1 = DAT_00f928;
    if ((uVar1 & 2) == 0) {
      cVar3 = DAT_00f75e;
      if (cVar3 == '\0') {
        uVar1 = DAT_00f92a;
        puVar11 = (undefined1 *)(uVar1 & 0xfffd);
        DAT_00f92a = puVar11;
      }
      else {
        DAT_00f75e = cVar3 + -1;
        uVar1 = DAT_00f92a;
        puVar11 = (undefined1 *)(uVar1 | 2);
        DAT_00f92a = puVar11;
      }
    }
    else {
      DAT_00f75e = 0x10;
      uVar1 = DAT_00f92a;
      puVar11 = (undefined1 *)(uVar1 & 0xfffd);
      DAT_00f92a = puVar11;
    }
  }
  uVar13 = (undefined1)((ushort)puVar11 >> 8);
LAB_115f90:
  cVar3 = ign_coil_diag_timer;
  puVar12 = (undefined2 *)CONCAT11(uVar13,cVar3);
  if (cVar3 == '\0') {
    puVar12 = (undefined2 *)CONCAT11(uVar13,0x40);
    ign_coil_diag_timer = 0x40;
  }
  PSW = *puVar12;
  uVar9 = PSW;
  uVar9 = PSW;
  uVar9 = PSW;
  return;
}



//////// isr_cc24_tooth_scheduler @ 113000  size 200
// callers: 

/* [high/crank_isr] CC24 vs T7 per-tooth scheduler: runs {tooth,check,action} table entries
   (0x1104F4/0x110504) */

void isr_cc24_tooth_scheduler(void)

{
  undefined2 uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  ushort extraout_r1;
  ushort extraout_r1_00;
  short sVar5;
  short unaff_r6;
  ushort unaff_r8;
  undefined1 auStack_82 [128];
  
  uVar2 = sync_status;
  if ((uVar2 & 0x200) == 0) {
    sVar5 = (*(code *)(ZEXT23(auStack_82 + 0x80) | 0x110000))();
    uVar2 = sync_status;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = sync_status;
      if ((uVar2 & 0x200) == 0) {
        sVar5 = CC24;
        CC24 = sVar5 + 1;
      }
      else {
        uVar2 = sync_status;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = T78CON;
          T78CON = uVar2 & 0xffbf;
          crank_tooth_period_sync = unaff_r6;
          crank_tooth_period = unaff_r6;
          uVar1 = CC15;
          crank_tooth_time_prev = uVar1;
          sVar3 = crank_tooth_time_prev;
          crank_tooth_time_prev = sVar3 - unaff_r6;
          uVar1 = CC15;
          crank_gap_edge_time = uVar1;
          sVar3 = crank_gap_edge_time;
          crank_gap_edge_time = sVar3 - sVar5;
          CC24 = ign_base_map_fd26;
          uVar2 = sync_status;
          if ((uVar2 & 0x8000) != 0) {
            __atomic(1);
            uVar2 = CC15IC;
            CC15IC = uVar2 & 0xff00 | 0x73;
          }
          Ram00f050 = 1;
          uVar1 = Ram00f050;
          T0 = uVar1;
          uVar2 = T01CON;
          T01CON = uVar2 | 0x40;
          uVar2 = T78CON;
          T78CON = uVar2 | 0x40;
        }
        else {
          uVar2 = T78CON;
          T78CON = uVar2 & 0xffbf;
          crank_tooth_period_sync = unaff_r6;
          crank_tooth_period = unaff_r6;
          uVar1 = CC15;
          crank_tooth_time_prev = uVar1;
          sVar3 = crank_tooth_time_prev;
          crank_tooth_time_prev = sVar3 - unaff_r6;
          uVar1 = CC15;
          crank_gap_edge_time = uVar1;
          sVar3 = crank_gap_edge_time;
          crank_gap_edge_time = sVar3 - sVar5;
          CC24 = DAT_108582;
          uVar2 = sync_status;
          if ((uVar2 & 0x8000) != 0) {
            __atomic(1);
            uVar2 = CC15IC;
            CC15IC = uVar2 & 0xff00 | 0x73;
          }
          Ram00f050 = 0x3d;
          uVar1 = Ram00f050;
          T0 = uVar1;
          uVar2 = T01CON;
          T01CON = uVar2 | 0x40;
          uVar2 = T78CON;
          T78CON = uVar2 | 0x40;
        }
      }
      (*(code *)((uint3)extraout_r1 | 0x110000))();
    }
    else {
      uVar2 = sync_status;
      sync_status = uVar2 & 0xffbf;
    }
    uVar2 = sync_status;
    if ((uVar2 & 0x20) != 0) {
      uVar2 = sync_status;
      sync_status = uVar2 & 0xffdf;
    }
  }
  else {
    (*(code *)(ZEXT23(auStack_82 + 0x80) | 0x110000))();
    (*(code *)((uint3)extraout_r1_00 | 0x110000))();
    CC24 = *(undefined2 *)((uint3)(unaff_r8 & 0x3fff) + 0x108000);
  }
  uVar2 = Ram00f050;
  uVar4 = CC24;
  if (uVar4 <= uVar2) {
    uVar2 = CC24IC;
    CC24IC = uVar2 & 0xff7f | 0x80;
  }
  return;
}



//////// sync_tbl_check_nop @ 1130c8  size 2
// callers: 

/* [high/b06] no-op check slot (bare ret) used for every synced tooth-table entry with no gap check
    */

void sync_tbl_check_nop(void)

{
  return;
}



//////// sync_start_timers @ 1130ca  size 10
// callers: 

/* [med/crank_isr] pre-sync: start T5/T4 */

void sync_start_timers(void)

{
  ushort uVar1;
  
  uVar1 = sync_status;
  sync_status = uVar1 | 8;
  uVar1 = T5CON;
  T5CON = uVar1 | 0x40;
  uVar1 = T4CON;
  T4CON = uVar1 | 0x40;
  uVar1 = sync_status;
  sync_status = uVar1 | 0x20;
  return;
}



//////// sync_first_tooth @ 1130d4  size 100
// callers: 

/* [high/crank_isr] first tooth period plausibility (0x1E..0x208D) */

void sync_first_tooth(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  
  sVar3 = CC15;
  sVar2 = crank_tooth_time_prev;
  if ((ushort)(sVar3 - sVar2) < 0x208e) {
    if ((ushort)(sVar3 - sVar2) < 0x1e) {
      uVar1 = T78CON;
      T78CON = uVar1 & 0xffbf;
      uVar1 = sync_status;
      sync_status = uVar1 | 0x20;
      uVar1 = sync_status;
      sync_status = uVar1 | 0x40;
      CC24 = 0x8002;
      Ram00f050 = 0x8001;
      uVar1 = CC24IC;
      CC24IC = uVar1 & 0xff7f;
      uVar1 = T78CON;
      T78CON = uVar1 | 0x40;
    }
    else {
      uVar1 = sync_status;
      sync_status = uVar1 | 0x20;
      uVar1 = sync_status;
      sync_status = uVar1 | 0x400;
    }
  }
  else {
    uVar1 = CC24IC;
    CC24IC = uVar1 & 0xffbf;
    uVar1 = T6IC;
    T6IC = uVar1 & 0xffbf;
    uVar1 = CC17IC;
    CC17IC = uVar1 & 0xffbf;
    __atomic(1);
    uVar1 = CC15IC;
    CC15IC = uVar1 & 0xffbf;
    uVar1 = T5IC;
    T5IC = uVar1 & 0xffbf;
    uVar1 = T4IC;
    T4IC = uVar1 & 0xffbf;
    uVar1 = T4CON;
    T4CON = uVar1 & 0xffbf;
    uVar1 = T01CON;
    T01CON = uVar1 & 0xffbf;
    uVar1 = T78CON;
    T78CON = uVar1 & 0xffbf;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x80;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x40;
    sVar2 = sync_abort_count;
    sync_abort_count = sVar2 + 1;
  }
  return;
}



//////// sync_check_teeth @ 113138  size 182
// callers: 

/* [high/crank_isr] 8 consecutive teeth with ratio 0.5-2.0 vs predicted T^2/Tprev */

void sync_check_teeth(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  short sVar4;
  short sVar5;
  undefined2 uVar6;
  short in_r3;
  ushort in_r4;
  ushort unaff_r6;
  ushort uVar7;
  
  sVar5 = CC15;
  sVar4 = crank_tooth_time_prev;
  uVar1 = sVar5 - sVar4;
  if (uVar1 < 0x208e) {
    if (0x1d < uVar1) {
      uVar2 = ((uint)in_r4 * (uint)in_r4) / (uint)unaff_r6;
      uVar3 = CONCAT22(uVar1 >> 8,uVar1 * 0x100) / (uVar2 & 0xffff);
      uVar7 = (ushort)uVar3;
      if ((short)uVar2 == 0 || 0xffff < uVar3) {
        uVar7 = 0xffff;
      }
      if ((uVar7 < 0x201) && (0x7f < uVar7)) {
        uVar6 = P8;
        if (in_r3 != 1) {
          return;
        }
        uVar7 = sync_status;
        sync_status = uVar7 | 0x100;
        uVar7 = sync_status;
        sync_status = uVar7 | 0x20;
        uVar7 = sync_status;
        sync_status = uVar7 & 0x7fff;
        uVar7 = flags_fd6a;
        flags_fd6a = uVar7 & 0xffbf;
        if (uVar1 < 0x1f5) {
          return;
        }
        uVar1 = sync_status;
        sync_status = uVar1 | 0x8000;
        uVar1 = flags_fd6a;
        flags_fd6a = uVar1 | 0x40;
        return;
      }
    }
    uVar1 = T78CON;
    T78CON = uVar1 & 0xffbf;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x20;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x40;
    CC24 = 0x8002;
    Ram00f050 = 0x8001;
    uVar1 = CC24IC;
    CC24IC = uVar1 & 0xff7f;
    uVar1 = T78CON;
    T78CON = uVar1 | 0x40;
  }
  else {
    uVar1 = CC24IC;
    CC24IC = uVar1 & 0xffbf;
    uVar1 = T6IC;
    T6IC = uVar1 & 0xffbf;
    uVar1 = CC17IC;
    CC17IC = uVar1 & 0xffbf;
    __atomic(1);
    uVar1 = CC15IC;
    CC15IC = uVar1 & 0xffbf;
    uVar1 = T5IC;
    T5IC = uVar1 & 0xffbf;
    uVar1 = T4IC;
    T4IC = uVar1 & 0xffbf;
    uVar1 = T4CON;
    T4CON = uVar1 & 0xffbf;
    uVar1 = T01CON;
    T01CON = uVar1 & 0xffbf;
    uVar1 = T78CON;
    T78CON = uVar1 & 0xffbf;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x80;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x40;
    sVar4 = sync_abort_count;
    sync_abort_count = sVar4 + 1;
  }
  return;
}



//////// sync_gap_search @ 1131ee  size 352
// callers: 

/* WARNING: Removing unreachable block (ram,0x113270) */
/* WARNING: Removing unreachable block (ram,0x11327a) */
/* WARNING: Removing unreachable block (ram,0x113278) */
/* [high/crank_isr] missing-tooth detection: ratio 2.5-3.5 x predicted, <=100 ms */

void sync_gap_search(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  short sVar4;
  ushort uVar5;
  short sVar6;
  ushort in_r4;
  ushort unaff_r6;
  ushort uVar7;
  
  sVar6 = CC15;
  sVar4 = crank_tooth_time_prev;
  uVar1 = sVar6 - sVar4;
  if (uVar1 < 0x1e) {
    uVar1 = T78CON;
    T78CON = uVar1 & 0xffbf;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x20;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x40;
    CC24 = 0x8002;
    Ram00f050 = 0x8001;
    uVar1 = CC24IC;
    CC24IC = uVar1 & 0xff7f;
    uVar1 = T78CON;
    T78CON = uVar1 | 0x40;
    return;
  }
  uVar7 = flags_fd6a;
  if (((uVar7 & 8) == 0) && (uVar7 = flags_fd6a, (uVar7 & 0x40) != 0)) {
    sync_tooth_ratio = (short)(CONCAT22(in_r4 >> 8,in_r4 << 8) / (uint)unaff_r6);
  }
  uVar2 = ((uint)in_r4 * (uint)in_r4) / (uint)unaff_r6;
  uVar3 = CONCAT22(uVar1 >> 8,uVar1 * 0x100) / (uVar2 & 0xffff);
  uVar7 = (ushort)uVar3;
  if ((short)uVar2 == 0 || 0xffff < uVar3) {
    uVar7 = 0xffff;
  }
  if ((0x380 < uVar7) || (uVar7 < 0x280)) {
    if (0x208d < uVar1) {
      uVar1 = CC24IC;
      CC24IC = uVar1 & 0xffbf;
      uVar1 = T6IC;
      T6IC = uVar1 & 0xffbf;
      uVar1 = CC17IC;
      CC17IC = uVar1 & 0xffbf;
      __atomic(1);
      uVar1 = CC15IC;
      CC15IC = uVar1 & 0xffbf;
      uVar1 = T5IC;
      T5IC = uVar1 & 0xffbf;
      uVar1 = T4IC;
      T4IC = uVar1 & 0xffbf;
      uVar1 = T4CON;
      T4CON = uVar1 & 0xffbf;
      uVar1 = T01CON;
      T01CON = uVar1 & 0xffbf;
      uVar1 = T78CON;
      T78CON = uVar1 & 0xffbf;
      uVar1 = sync_status;
      sync_status = uVar1 | 0x80;
      uVar1 = sync_status;
      sync_status = uVar1 | 0x40;
      sVar4 = sync_abort_count;
      sync_abort_count = sVar4 + 1;
      return;
    }
    if ((uVar7 < 0x201) && (0x7f < uVar7)) {
      return;
    }
    uVar1 = T78CON;
    T78CON = uVar1 & 0xffbf;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x20;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x40;
    CC24 = 0x8002;
    Ram00f050 = 0x8001;
    uVar1 = CC24IC;
    CC24IC = uVar1 & 0xff7f;
    uVar1 = T78CON;
    T78CON = uVar1 | 0x40;
    return;
  }
  if (uVar1 < 25000) {
    uVar1 = flags_fd6a;
    if (((uVar1 & 8) == 0) && (uVar1 = flags_fd6a, (uVar1 & 0x40) != 0)) {
      uVar5 = sync_tooth_ratio;
      uVar1 = sync_tooth_ratio_max;
      uVar7 = sync_tooth_ratio_max;
      if (uVar5 != uVar7 && uVar1 <= uVar5) goto LAB_1132ac;
    }
    uVar1 = sync_status;
    sync_status = uVar1 & 0xbfff;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x20;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x200;
  }
  else {
LAB_1132ac:
    uVar1 = CC24IC;
    CC24IC = uVar1 & 0xffbf;
    uVar1 = T6IC;
    T6IC = uVar1 & 0xffbf;
    uVar1 = CC17IC;
    CC17IC = uVar1 & 0xffbf;
    __atomic(1);
    uVar1 = CC15IC;
    CC15IC = uVar1 & 0xffbf;
    uVar1 = T5IC;
    T5IC = uVar1 & 0xffbf;
    uVar1 = T4IC;
    T4IC = uVar1 & 0xffbf;
    uVar1 = T4CON;
    T4CON = uVar1 & 0xffbf;
    uVar1 = T01CON;
    T01CON = uVar1 & 0xffbf;
    uVar1 = T78CON;
    T78CON = uVar1 & 0xffbf;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x80;
    uVar1 = sync_status;
    sync_status = uVar1 | 0x40;
    sVar4 = sync_abort_count;
    sync_abort_count = sVar4 + 1;
  }
  return;
}



//////// sync_gap_verify @ 11334e  size 144
// callers: 

/* [high/crank_isr] tooth 1/61: gap >= 2x period and ratio <= cal 0x2F64, else shut down */

void sync_gap_verify(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 in_r3;
  ushort in_r10;
  
  DAT_00f9e6 = in_r3;
  if ((byte)((ushort)in_r3 >> 8) < 3) {
    sVar5 = CC15;
    sVar2 = crank_gap_edge_time;
    uVar1 = sVar5 - sVar2;
    uVar3 = crank_tooth_period_sync;
    if (uVar3 <= uVar1 >> 1) {
      uVar3 = flags_fd6a;
      if (((uVar3 & 0x10) == 0) && (uVar3 = flags_fd6a, (uVar3 & 0x40) != 0)) {
        sync_gap_ratio = (short)(CONCAT22(uVar1 >> 8,uVar1 * 0x100) / (uint)in_r10);
        uVar1 = sync_gap_ratio;
        uVar3 = sync_gap_ratio_max;
        uVar4 = sync_gap_ratio_max;
        if (uVar1 != uVar4 && uVar3 <= uVar1) goto LAB_1133b4;
      }
      sVar5 = CC15;
      sVar2 = crank_tooth_period_sync;
      crank_tooth_time_prev = sVar5 - sVar2;
      DAT_00fcfe = 0xf9ec;
      uVar1 = sync_status;
      sync_status = uVar1 | 8;
      return;
    }
  }
LAB_1133b4:
  uVar1 = sync_status;
  sync_status = uVar1 | 0x1000;
  uVar1 = CC24IC;
  CC24IC = uVar1 & 0xffbf;
  uVar1 = T6IC;
  T6IC = uVar1 & 0xffbf;
  uVar1 = CC17IC;
  CC17IC = uVar1 & 0xffbf;
  __atomic(1);
  uVar1 = CC15IC;
  CC15IC = uVar1 & 0xffbf;
  uVar1 = T5IC;
  T5IC = uVar1 & 0xffbf;
  uVar1 = T4IC;
  T4IC = uVar1 & 0xffbf;
  uVar1 = T4CON;
  T4CON = uVar1 & 0xffbf;
  uVar1 = T01CON;
  T01CON = uVar1 & 0xffbf;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xffbf;
  uVar1 = sync_status;
  sync_status = uVar1 | 0x80;
  uVar1 = sync_status;
  sync_status = uVar1 | 0x40;
  sVar2 = sync_abort_count;
  sync_abort_count = sVar2 + 1;
  return;
}



//////// sync_gap_arm @ 1133de  size 54
// callers: 

/* [high/crank_isr] tooth 56/116: arm T6 = 1.5 x period */

void sync_gap_arm(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar5 = T6CON;
  T6CON = uVar5 & 0xffbf;
  sVar2 = CC15;
  sVar1 = crank_tooth_time_prev;
  uVar5 = sVar2 - sVar1;
  if (uVar5 < 0x1e) {
    uVar5 = crank_tooth_period_sync;
  }
  else {
    crank_tooth_period_sync = uVar5;
  }
  uVar4 = T6IC;
  T6IC = uVar4 & 0xff7f;
  T6 = uVar5;
  sVar1 = T6;
  T6 = sVar1 + (uVar5 >> 1);
  uVar5 = T6CON;
  T6CON = uVar5 | 0x40;
  uVar5 = sync_status;
  sync_status = uVar5 & 0xfffd;
  uVar3 = CC15;
  crank_gap_edge_time = uVar3;
  return;
}



//////// sync_gap_arm2 @ 113414  size 104
// callers: 

/* [high/crank_isr] tooth 57/117: re-arm T6 */

void sync_gap_arm2(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar5 = sync_status;
  if ((uVar5 & 2) == 0) {
    uVar5 = T6CON;
    T6CON = uVar5 & 0xffbf;
    sVar2 = CC15;
    sVar1 = crank_tooth_time_prev;
    uVar5 = sVar2 - sVar1;
    if (uVar5 < 0x1e) {
      uVar5 = crank_tooth_period_sync;
    }
    else {
      crank_tooth_period_sync = uVar5;
    }
    uVar4 = T6IC;
    T6IC = uVar4 & 0xff7f;
    T6 = uVar5;
    sVar1 = T6;
    T6 = sVar1 + (uVar5 >> 1);
    uVar5 = T6CON;
    T6CON = uVar5 | 0x40;
    uVar5 = sync_status;
    sync_status = uVar5 & 0xfffd;
    uVar3 = CC15;
    crank_gap_edge_time = uVar3;
  }
  else {
    uVar5 = sync_status;
    sync_status = uVar5 & 0xfffd;
    uVar5 = sync_status;
    sync_status = uVar5 | 0x1000;
    uVar5 = T78CON;
    T78CON = uVar5 & 0xffbf;
    uVar5 = T01CON;
    T01CON = uVar5 & 0xffbf;
    uVar5 = sync_status;
    sync_status = uVar5 & 0xfffe;
    DAT_00fcfe = 0xff1e;
    uVar5 = EXICON;
    EXICON = uVar5 & 0x3fff | 0x4000;
    uVar5 = CCM3;
    CCM3 = uVar5 & 0xfff;
    uVar5 = sync_status;
    if ((uVar5 & 0x8000) == 0) {
      __atomic(1);
      uVar5 = CC15IC;
      CC15IC = uVar5 & 0xff00 | 0x73;
    }
    uVar5 = sync_status;
    sync_status = uVar5 | 4;
  }
  return;
}



//////// sync_gap_enter @ 11347c  size 130
// callers: 

/* [high/crank_isr] tooth 58/118: stop T0/T7, CC15 to fast-ext-int mode, gap mode */

void sync_gap_enter(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  
  uVar4 = sync_status;
  if ((uVar4 & 2) == 0) {
    uVar2 = CC15;
    crank_gap_edge_time = uVar2;
    sVar3 = CC15;
    sVar1 = crank_tooth_time_prev;
    uVar4 = sVar3 - sVar1;
    if (uVar4 < 0x1e) {
      uVar4 = crank_tooth_period_sync;
    }
    else {
      crank_tooth_period_sync = uVar4;
    }
    T6 = uVar4;
    uVar4 = T6IC;
    T6IC = uVar4 & 0xff7f;
    uVar4 = T78CON;
    T78CON = uVar4 & 0xffbf;
    uVar4 = T01CON;
    T01CON = uVar4 & 0xffbf;
    uVar4 = sync_status;
    sync_status = uVar4 & 0xfffe;
    DAT_00fcfe = 0xff1e;
    uVar4 = EXICON;
    EXICON = uVar4 & 0x3fff | 0x4000;
    uVar4 = CCM3;
    CCM3 = uVar4 & 0xfff;
    uVar4 = sync_status;
    if ((uVar4 & 0x8000) == 0) {
      __atomic(1);
      uVar4 = CC15IC;
      CC15IC = uVar4 & 0xff00 | 0x73;
    }
    uVar4 = sync_status;
    sync_status = uVar4 | 4;
  }
  else {
    uVar4 = sync_status;
    sync_status = uVar4 & 0xfffd;
    uVar4 = sync_status;
    if ((uVar4 & 4) == 0) {
      uVar4 = sync_status;
      sync_status = uVar4 | 0x1000;
      uVar4 = T78CON;
      T78CON = uVar4 & 0xffbf;
      uVar4 = T01CON;
      T01CON = uVar4 & 0xffbf;
      uVar4 = sync_status;
      sync_status = uVar4 & 0xfffe;
      DAT_00fcfe = 0xff1e;
      uVar4 = EXICON;
      EXICON = uVar4 & 0x3fff | 0x4000;
      uVar4 = CCM3;
      CCM3 = uVar4 & 0xfff;
      uVar4 = sync_status;
      if ((uVar4 & 0x8000) == 0) {
        __atomic(1);
        uVar4 = CC15IC;
        CC15IC = uVar4 & 0xff00 | 0x73;
      }
      uVar4 = sync_status;
      sync_status = uVar4 | 4;
    }
  }
  return;
}



//////// sync_gap_exit @ 1134fe  size 30
// callers: 

/* [high/crank_isr] tooth 60: CC15 capture + T0/T7 back on, CC15 via PEC */

void sync_gap_exit(void)

{
  ushort uVar1;
  
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xfff | 0x9000;
  uVar1 = T01CON;
  T01CON = uVar1 | 0x40;
  uVar1 = T78CON;
  T78CON = uVar1 | 0x40;
  uVar1 = EXICON;
  EXICON = uVar1 & 0x3fff;
  uVar1 = sync_status;
  if ((uVar1 & 0x8000) == 0) {
    __atomic(1);
    uVar1 = CC15IC;
    CC15IC = uVar1 & 0xff80 | 0x7e;
  }
  uVar1 = T6CON;
  T6CON = uVar1 & 0xffbf;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xfffb;
  return;
}



//////// sync_cycle_wrap @ 11351c  size 90
// callers: 

/* [high/crank_isr] tooth 120: check T0==T7, reset counters and table pointer */

void sync_cycle_wrap(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  
  sVar3 = T0;
  sVar1 = Ram00f050;
  if (sVar3 == sVar1) {
    T0 = 0;
    Ram00f050 = 0;
    uVar2 = CCM3;
    CCM3 = uVar2 & 0xfff | 0x9000;
    uVar2 = T01CON;
    T01CON = uVar2 | 0x40;
    uVar2 = T78CON;
    T78CON = uVar2 | 0x40;
    uVar2 = EXICON;
    EXICON = uVar2 & 0x3fff;
    uVar2 = sync_status;
    if ((uVar2 & 0x8000) == 0) {
      __atomic(1);
      uVar2 = CC15IC;
      CC15IC = uVar2 & 0xff80 | 0x7e;
    }
    uVar2 = T6CON;
    T6CON = uVar2 & 0xffbf;
    uVar2 = sync_status;
    sync_status = uVar2 & 0xfffb;
  }
  else {
    uVar2 = flags_fd6a;
    flags_fd6a = uVar2 | 2;
    uVar2 = CC24IC;
    CC24IC = uVar2 & 0xffbf;
    uVar2 = T6IC;
    T6IC = uVar2 & 0xffbf;
    uVar2 = CC17IC;
    CC17IC = uVar2 & 0xffbf;
    __atomic(1);
    uVar2 = CC15IC;
    CC15IC = uVar2 & 0xffbf;
    uVar2 = T5IC;
    T5IC = uVar2 & 0xffbf;
    uVar2 = T4IC;
    T4IC = uVar2 & 0xffbf;
    uVar2 = T4CON;
    T4CON = uVar2 & 0xffbf;
    uVar2 = T01CON;
    T01CON = uVar2 & 0xffbf;
    uVar2 = T78CON;
    T78CON = uVar2 & 0xffbf;
    uVar2 = sync_status;
    sync_status = uVar2 | 0x80;
    uVar2 = sync_status;
    sync_status = uVar2 | 0x40;
    sVar1 = sync_abort_count;
    sync_abort_count = sVar1 + 1;
  }
  return;
}



//////// sync_tbl_action_nop @ 113576  size 2
// callers: 

/* [high/b06] no-op action slot (bare ret) for the pre-sync first-tooth entry */

void sync_tbl_action_nop(void)

{
  return;
}



//////// sync_reset_start_counters @ 113578  size 40
// callers: 

/* [med/crank_isr] pre-sync: clear start counters, trap 0x7D injection init */

void sync_reset_start_counters(void)

{
  char cVar1;
  ushort uVar2;
  
  sync_presync_call_count = 0;
  cVar1 = inj_run_state;
  if ((cVar1 != '\x0f') && (cVar1 = os_poweroff_flag, cVar1 != -0x5b)) {
    isr_vec7d_trap_inj_init();
  }
  sync_teeth_before_sync = 0;
  uVar2 = DAT_00fd68;
  DAT_00fd68 = uVar2 & 0xfdff;
  uVar2 = DAT_00fd68;
  DAT_00fd68 = uVar2 & 0xf7ff;
  uVar2 = DAT_00fd68;
  DAT_00fd68 = uVar2 & 0xfbff;
  return;
}



//////// sync_tbl_action_nop2 @ 1135a0  size 6
// callers: 

/* [high/b06] pre-sync check-teeth action slot: reads sync_status then returns, effectively a no-op
    */

void sync_tbl_action_nop2(void)

{
  undefined2 uVar1;
  
  uVar1 = sync_status;
  return;
}



//////// sync_gained @ 1135a6  size 322
// callers: 

/* [med/crank_isr] on sync: phase choice (no-cam logic cal 0x25F/0x260), traps 0x63/0x7E,
   phase-agree counters */

void sync_gained(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  byte bVar7;
  undefined1 uVar8;
  char cVar9;
  byte bVar10;
  
  uVar3 = sync_status;
  if ((uVar3 & 0x20) == 0) {
    bVar10 = sync_presync_call_count;
    cVar9 = bVar10 + 1;
    if (0xfe < bVar10) {
      cVar9 = -1;
    }
    sync_presync_call_count = cVar9;
    bVar10 = sync_teeth_before_sync;
    cVar9 = bVar10 + 1;
    if (0xfe < bVar10) {
      cVar9 = -1;
    }
    sync_teeth_before_sync = cVar9;
    uVar4 = DAT_00fd68;
    uVar6 = P8;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 & 0xfeff | ((uVar6 & 2) >> 1) << 8;
  }
  else {
    uVar3 = P8;
    uVar4 = DAT_00fd68;
    if ((bool)((byte)((ushort)uVar4 >> 8) & 1 | (byte)((uVar3 & 2) >> 1))) {
      uVar3 = DAT_00fd68;
      DAT_00fd68 = uVar3 | 0x100;
      crank_cyl_seg_p81 = 2;
    }
    else {
      uVar3 = DAT_00fd68;
      DAT_00fd68 = uVar3 & 0xfeff;
      crank_cyl_seg_p81 = 0;
    }
    if (sync_nocam_phase_enable != '\0') {
      bVar10 = sync_teeth_before_sync;
      bVar2 = crank_phase_saved;
      bVar7 = bVar2;
      if (0x3c < bVar10) {
        bVar10 = bVar10 - 0x3c;
        bVar7 = bVar2 + 2;
        if (3 < (byte)(bVar2 + 2)) {
          bVar7 = bVar2 - 2;
        }
      }
      if (((bVar7 == 1) || ((bVar7 == 0 && (bVar2 = sync_phase_tooth_threshold, bVar2 <= bVar10))))
         || ((bVar7 == 2 && (bVar2 = sync_phase_tooth_threshold, bVar10 < bVar2)))) {
        uVar3 = DAT_00fd68;
        DAT_00fd68 = uVar3 | 0x200;
        uVar8 = 2;
        crank_cyl_seg_tooth = 2;
      }
      else {
        uVar3 = DAT_00fd68;
        DAT_00fd68 = uVar3 & 0xfdff;
        uVar8 = 0;
        crank_cyl_seg_tooth = 0;
      }
      crank_phase_saved = uVar8;
      uVar4 = DAT_00fd68;
      uVar5 = DAT_00fd68;
      if ((bool)((byte)((ushort)uVar4 >> 8) & 1 ^ ((byte)((ushort)uVar5 >> 8) & 2) >> 1)) {
        uVar3 = nvm_status_word;
        if ((uVar3 & 2) == 0) {
          sVar1 = crank_phase_agree_cnt_a;
          crank_phase_agree_cnt_a = sVar1 + 1;
        }
        else {
          sVar1 = crank_phase_agree_cnt_b;
          crank_phase_agree_cnt_b = sVar1 + 1;
          uVar3 = nvm_status_word;
          nvm_status_word = uVar3 & 0xfffd;
        }
      }
      else {
        uVar3 = nvm_status_word;
        if ((uVar3 & 2) == 0) {
          sVar1 = crank_phase_agree_cnt_b;
          crank_phase_agree_cnt_b = sVar1 + 1;
          uVar3 = nvm_status_word;
          nvm_status_word = uVar3 | 2;
        }
        else {
          sVar1 = crank_phase_agree_cnt_a;
          crank_phase_agree_cnt_a = sVar1 + 1;
        }
      }
    }
    if (sync_phase_source == '\0') {
      uVar8 = crank_cyl_seg_p81;
      crank_cyl_seg = uVar8;
      uVar3 = DAT_00fd68;
      uVar6 = DAT_00fd68;
      DAT_00fd68 = uVar6 & 0xff7f | ((uVar3 & 0x100) >> 8) << 7;
    }
    else {
      uVar8 = crank_cyl_seg_tooth;
      crank_cyl_seg = uVar8;
      uVar3 = DAT_00fd68;
      uVar6 = DAT_00fd68;
      DAT_00fd68 = uVar6 & 0xff7f | ((uVar3 & 0x200) >> 9) << 7;
    }
    uVar3 = flags_fd6a;
    flags_fd6a = uVar3 | 1;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 & 0xefff;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 & 0xdfff;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 & 0xbfff;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 & 0xffbf;
    cVar9 = os_poweroff_flag;
    if (cVar9 != -0x5b) {
      cVar9 = inj_run_state;
      if ((cVar9 != '\x0f') && (cVar9 = immo_alt_authorize_code, cVar9 != '\x0f')) {
        uVar4 = ign_coil_a_flags;
        uVar6 = DAT_00fd68;
        uVar3 = ign_coil_a_flags;
        ign_coil_a_flags = uVar3 & 0x7fff | ((uVar6 & 0x80) >> 7) << 0xf;
        uVar3 = flags_fd6a;
        if ((uVar3 & 0x80) == 0) {
          isr_vec7e_trap_ign_sync_init();
          uVar3 = inj_mode_flags;
          inj_mode_flags = uVar3 & 0xf7ff;
        }
        else {
          uVar3 = inj_mode_flags;
          inj_mode_flags = uVar3 | 0x800;
        }
      }
      uVar4 = os_flags;
      uVar6 = DAT_00fd68;
      uVar3 = os_flags;
      os_flags = uVar3 & 0xffef | ((uVar6 & 0x80) >> 7) << 4;
      isr_vec63_trap_knock_init();
      bVar10 = sync_presync_call_count;
      cVar9 = bVar10 + 0xe;
      if (0xf1 < bVar10) {
        cVar9 = -1;
      }
      sync_presync_call_count = cVar9;
      uVar4 = inj_mode_flags;
      uVar6 = DAT_00fd68;
      uVar3 = inj_mode_flags;
      inj_mode_flags = uVar3 & 0xfbff | ((uVar6 & 0x80) >> 7) << 10;
      uVar3 = CC25IC;
      CC25IC = uVar3 | 0x80;
      uVar3 = flags_fd6a;
      flags_fd6a = uVar3 & 0xfeff;
    }
  }
  return;
}



//////// crank_segment_180 @ 1136e8  size 644
// callers: 

/* WARNING: Removing unreachable block (ram,0x113798) */
/* WARNING: Removing unreachable block (ram,0x1137b4) */
/* [high/crank_isr] teeth 15/45/75/105: 180 deg time 0xF9D6/8, cylinder counters F773/F774/F777,
   CC15 PEC/ISR switch, stall */

void crank_segment_180(void)

{
  uint uVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  byte bVar8;
  ushort uVar9;
  short sVar10;
  short sVar11;
  
  uVar4 = P8;
  uVar9 = DAT_00fd68;
  DAT_00fd68 = uVar9 & 0xfeff | ((uVar4 & 2) >> 1) << 8;
  uVar9 = flags_fd6a;
  if ((uVar9 & 1) == 0) {
    uVar9 = sync_status;
    sync_status = uVar9 & 0xf7ff;
  }
  else {
    uVar9 = flags_fd6a;
    flags_fd6a = uVar9 & 0xfffe;
    uVar9 = sync_status;
    sync_status = uVar9 | 0x800;
  }
  adc_map_crank_sample = 0xffff;
  uVar9 = adc_inject_req;
  adc_inject_req = uVar9 | 0x8000;
  __atomic(3);
  uVar9 = DAT_00fd68;
  if ((uVar9 & 2) == 0) {
    uVar9 = DAT_00fd68;
    DAT_00fd68 = uVar9 | 2;
    uVar9 = ADEIC;
    ADEIC = uVar9 | 0x80;
  }
  sVar10 = crank_t1_ovf;
  uVar9 = CC15;
  if (((uVar9 & 0x8000) != 0) && (uVar4 = T1, (uVar4 & 0x8000) == 0)) {
    do {
      uVar4 = T1IC;
    } while ((uVar4 & 0x80) != 0);
    sVar10 = crank_t1_ovf;
    sVar10 = sVar10 + -1;
  }
  uVar4 = sync_status;
  if ((uVar4 & 0x10) == 0) {
    uVar4 = crank_seg_start_lo;
    crank_seg_start_lo = uVar9;
    sVar11 = crank_seg_start_hi;
    sVar11 = (sVar10 - sVar11) - (ushort)(uVar9 < uVar4);
    uVar1 = CONCAT22(sVar11,uVar9 - uVar4);
    crank_seg_start_hi = sVar10;
    crank_t180_lo = uVar9 - uVar4;
    crank_t180_hi = sVar11;
  }
  else {
    uVar4 = sync_status;
    sync_status = uVar4 & 0xffef;
    crank_seg_start_lo = uVar9;
    crank_seg_start_hi = sVar10;
    sVar11 = CC15;
    sVar10 = crank_tooth_time_prev;
    uVar9 = sVar11 - sVar10;
    if (uVar9 < 0x1e) {
      uVar9 = crank_tooth_period_sync;
    }
    else {
      crank_tooth_period_sync = uVar9;
    }
    uVar1 = (uint)uVar9 * 0x1e;
    crank_t180_lo = (short)uVar1;
    crank_t180_hi = (short)(uVar1 >> 0x10);
  }
  if (((short)(uVar1 >> 0x10) == 0) && ((ushort)uVar1 < 0x3a99)) {
    uVar9 = sync_status;
    if ((uVar9 & 0x8000) != 0) {
      uVar9 = sync_status;
      sync_status = uVar9 & 0x7fff;
      __atomic(1);
      uVar9 = CC15IC;
      CC15IC = uVar9 & 0xff80 | 0x7e;
    }
  }
  else {
    uVar9 = sync_status;
    if ((uVar9 & 0x8000) == 0) {
      uVar9 = sync_status;
      sync_status = uVar9 | 0x8000;
      __atomic(1);
      uVar9 = CC15IC;
      CC15IC = uVar9 & 0xff80 | 0x73;
    }
    if (ZEXT34(&UNK_00d090) < uVar1) {
      uVar9 = CC24IC;
      CC24IC = uVar9 & 0xffbf;
      uVar9 = T6IC;
      T6IC = uVar9 & 0xffbf;
      uVar9 = CC17IC;
      CC17IC = uVar9 & 0xffbf;
      __atomic(1);
      uVar9 = CC15IC;
      CC15IC = uVar9 & 0xffbf;
      uVar9 = T5IC;
      T5IC = uVar9 & 0xffbf;
      uVar9 = T4IC;
      T4IC = uVar9 & 0xffbf;
      uVar9 = T4CON;
      T4CON = uVar9 & 0xffbf;
      uVar9 = T01CON;
      T01CON = uVar9 & 0xffbf;
      uVar9 = T78CON;
      T78CON = uVar9 & 0xffbf;
      uVar9 = sync_status;
      sync_status = uVar9 | 0x80;
      uVar9 = sync_status;
      sync_status = uVar9 | 0x40;
      sVar10 = sync_abort_count;
      sync_abort_count = sVar10 + 1;
    }
  }
  sVar10 = crank_t5_ovf;
  uVar9 = CAPREL;
  if (((uVar9 & 0x8000) != 0) && (uVar4 = T5, (uVar4 & 0x8000) == 0)) {
    do {
      uVar4 = T5IC;
    } while ((uVar4 & 0x80) != 0);
    sVar10 = crank_t5_ovf;
    sVar10 = sVar10 + -1;
  }
  uVar4 = crank_seg30_capprev;
  sVar11 = uVar9 - uVar4;
  crank_seg30_capprev = uVar9;
  sVar5 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar10;
  if (sVar10 - sVar5 != (ushort)(uVar9 < uVar4)) {
    sVar11 = -1;
    uVar9 = DAT_00fd68;
    DAT_00fd68 = uVar9 | 0x1000;
    uVar9 = DAT_00fd68;
    DAT_00fd68 = uVar9 | 0x2000;
  }
  DAT_00f9d4 = sVar11;
  uVar6 = crank_seg30_ca;
  crank_seg30_hist = uVar6;
  uVar6 = crank_seg30_cc;
  DAT_00f9b4 = uVar6;
  uVar6 = crank_seg30_ce;
  DAT_00f9b6 = uVar6;
  uVar6 = crank_seg30_d0;
  DAT_00f9b8 = uVar6;
  uVar6 = crank_seg30_d2;
  DAT_00f9ba = uVar6;
  uVar6 = DAT_00f9d4;
  DAT_00f9bc = uVar6;
  uVar9 = DAT_00fd68;
  uVar4 = DAT_00fd68;
  DAT_00fd68 = uVar4 & 0xffef | ((uVar9 & 0x1000) >> 0xc) << 4;
  uVar9 = DAT_00fd68;
  DAT_00fd68 = uVar9 & 0xefff;
  cVar2 = os_poweroff_flag;
  if (cVar2 != -0x5b) {
    uVar9 = P8;
    P8 = uVar9 | 0x80;
    uVar4 = os_task_overrun;
    uVar9 = os_task_pending;
    uVar7 = os_task_overrun;
    os_task_overrun = uVar7 & 0x7fff | (uVar4 | uVar9) & 0x8000;
    uVar4 = os_task_enable;
    uVar9 = os_task_pending;
    os_task_pending = uVar9 & 0x7fff | uVar4 & 0x8000;
  }
  if (sync_nocam_phase_enable != '\0') {
    uVar9 = DAT_00fd68;
    if ((uVar9 & 0x800) != 0) {
      uVar9 = DAT_00fd68;
      DAT_00fd68 = uVar9 & 0xf7ff;
      uVar9 = nvm_status_word;
      uVar4 = nvm_status_word;
      nvm_status_word = uVar4 & 0xfffd | ((uVar9 & 2) >> 1 ^ 1) << 1;
      uVar9 = DAT_00fd68;
      uVar4 = DAT_00fd68;
      DAT_00fd68 = uVar4 & 0xfdff | ((uVar9 & 0x200) >> 9 ^ 1) << 9;
      cVar2 = crank_cyl_seg_tooth;
      bVar8 = cVar2 + 2;
      if (3 < bVar8) {
        bVar8 = cVar2 - 2;
      }
      crank_cyl_seg_tooth = bVar8;
    }
    uVar9 = DAT_00fd68;
    if ((uVar9 & 0x400) != 0) {
      uVar9 = DAT_00fd68;
      DAT_00fd68 = uVar9 & 0xfbff;
      uVar9 = ign_coil_a_flags;
      uVar4 = ign_coil_a_flags;
      ign_coil_a_flags = uVar4 & 0x7fff | (uVar9 >> 0xf ^ 1) << 0xf;
    }
    cVar2 = crank_cyl_seg_tooth;
    bVar8 = cVar2 + 1;
    if (3 < bVar8) {
      bVar8 = 0;
    }
    crank_cyl_seg_tooth = bVar8;
    crank_phase_saved = bVar8;
    if (bVar8 == 0) {
      uVar9 = DAT_00fd68;
      DAT_00fd68 = uVar9 & 0xfdff;
    }
    if (bVar8 == 2) {
      uVar9 = DAT_00fd68;
      DAT_00fd68 = uVar9 | 0x200;
    }
  }
  cVar2 = crank_cyl_seg_p81;
  bVar8 = cVar2 + 1;
  if (3 < bVar8) {
    bVar8 = 0;
  }
  crank_cyl_seg_p81 = bVar8;
  uVar9 = DAT_00fd68;
  if ((uVar9 & 0x8000) != 0) {
    uVar9 = DAT_00fd68;
    DAT_00fd68 = uVar9 & 0x7fff;
    uVar9 = DAT_00fd68;
    if ((((uVar9 & 0x100) == 0) && (uVar9 = P8, (uVar9 & 2) != 0)) &&
       (cVar2 = crank_cyl_seg_p81, cVar2 == '\x01')) {
      uVar9 = DAT_00fd68;
      DAT_00fd68 = uVar9 | 0x100;
    }
    uVar9 = DAT_00fd68;
    if ((((uVar9 & 0x100) != 0) && (uVar9 = P8, (uVar9 & 2) == 0)) &&
       (cVar2 = crank_cyl_seg_p81, cVar2 == '\x03')) {
      uVar9 = DAT_00fd68;
      DAT_00fd68 = uVar9 & 0xfeff;
    }
  }
  if (sync_phase_source == '\0') {
    uVar3 = crank_cyl_seg_p81;
    crank_cyl_seg = uVar3;
    uVar9 = DAT_00fd68;
    uVar4 = DAT_00fd68;
    DAT_00fd68 = uVar4 & 0xff7f | ((uVar9 & 0x100) >> 8) << 7;
  }
  else {
    uVar3 = crank_cyl_seg_tooth;
    crank_cyl_seg = uVar3;
    uVar9 = DAT_00fd68;
    uVar4 = DAT_00fd68;
    DAT_00fd68 = uVar4 & 0xff7f | ((uVar9 & 0x200) >> 9) << 7;
  }
  uVar9 = T0;
  if (((uVar9 < 0x2d) && (uVar9 = T0, 0xe < uVar9)) &&
     ((cVar2 = crank_cyl_seg, cVar2 != '\x01' && (cVar2 != '\x03')))) {
    isr_vec66_trap_fatal_reset();
  }
  cVar2 = crank_cyl_seg;
  if (cVar2 == '\x01') {
    uVar6 = T0;
    crank_t0_at_seg1 = uVar6;
  }
  bVar8 = crank_cyl_seg;
  if ((bVar8 & 1) == 0) {
    uVar6 = ign_coil_a_flags;
    uVar9 = ign_coil_a_flags;
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 & 0xefff | ((uVar9 & 0x2000) >> 0xd) << 0xc;
  }
  else {
    uVar6 = ign_coil_a_flags;
    uVar9 = ign_coil_a_flags;
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 & 0xefff | ((uVar9 & 0x4000) >> 0xe) << 0xc;
  }
  return;
}



//////// crank_map_sample_filter_hist @ 11396c  size 158
// callers: 

/* [med/crank_isr] MAP sample filter + history 0xF76B..F76F */

void crank_map_sample_filter_hist(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  
  sVar8 = adc_map_crank_sample;
  if (sVar8 == -1) {
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 1;
  }
  else {
    bVar1 = crank_map_filter_coef;
    uVar6 = map_adc_hist1;
    uVar3 = adc_map_crank_sample;
    if (uVar6 < uVar3) {
      sVar8 = map_adc_hist1;
      sVar8 = sVar8 + (short)((uint)bVar1 * 0x100 * (uint)-(uVar6 - uVar3) >> 0x10);
    }
    else {
      sVar8 = map_adc_hist1;
      sVar8 = sVar8 - (short)((uint)bVar1 * 0x100 * (uint)(uVar6 - uVar3) >> 0x10);
    }
    sVar5 = map_adc_hist2;
    sVar7 = map_adc_hist1;
    crank_map_sync_filt = sVar5 + sVar7 + sVar8;
    uVar4 = map_adc_hist1;
    map_adc_hist2 = uVar4;
    map_adc_hist1 = sVar8;
    uVar4 = adc_map_crank_sample;
    map_adc_latest = uVar4;
  }
  uVar2 = map_div4_3;
  map_div4_4 = uVar2;
  uVar2 = map_div4_2;
  map_div4_3 = uVar2;
  uVar2 = map_div4_1;
  map_div4_2 = uVar2;
  uVar2 = crank_map_hist;
  map_div4_1 = uVar2;
  uVar4 = crank_map_sync_filt;
  uVar2 = MDL;
  crank_map_hist = uVar2;
  return;
}



//////// crank_map_sample_filter @ 113a0a  size 100
// callers: 

/* [med/crank_isr] filter crank-synchronous MAP sample 0xF910 into 0xF9A4 */

void crank_map_sample_filter(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  short sVar6;
  short sVar7;
  
  sVar7 = adc_map_crank_sample;
  if (sVar7 == -1) {
    uVar2 = DAT_00fd68;
    DAT_00fd68 = uVar2 | 1;
  }
  else {
    bVar1 = crank_map_filter_coef;
    uVar5 = map_adc_hist1;
    uVar2 = adc_map_crank_sample;
    if (uVar5 < uVar2) {
      sVar7 = map_adc_hist1;
      sVar7 = sVar7 + (short)((uint)bVar1 * 0x100 * (uint)-(uVar5 - uVar2) >> 0x10);
    }
    else {
      sVar7 = map_adc_hist1;
      sVar7 = sVar7 - (short)((uint)bVar1 * 0x100 * (uint)(uVar5 - uVar2) >> 0x10);
    }
    sVar4 = map_adc_hist2;
    sVar6 = map_adc_hist1;
    crank_map_sync_filt = sVar4 + sVar6 + sVar7;
    uVar3 = map_adc_hist1;
    map_adc_hist2 = uVar3;
    map_adc_hist1 = sVar7;
    uVar3 = adc_map_crank_sample;
    map_adc_latest = uVar3;
  }
  return;
}



//////// crank_tooth_act_task12_a @ 113a6e  size 120
// callers: 

/* [med/os] crank tooth handler: activates task bit12 (teeth 26/86) */

void crank_tooth_act_task12_a(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  short sVar9;
  
  sVar9 = adc_map_crank_sample;
  if (sVar9 == -1) {
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 1;
  }
  else {
    bVar2 = crank_map_filter_coef;
    uVar6 = map_adc_hist1;
    uVar3 = adc_map_crank_sample;
    if (uVar6 < uVar3) {
      sVar9 = map_adc_hist1;
      sVar9 = sVar9 + (short)((uint)bVar2 * 0x100 * (uint)-(uVar6 - uVar3) >> 0x10);
    }
    else {
      sVar9 = map_adc_hist1;
      sVar9 = sVar9 - (short)((uint)bVar2 * 0x100 * (uint)(uVar6 - uVar3) >> 0x10);
    }
    sVar5 = map_adc_hist2;
    sVar7 = map_adc_hist1;
    crank_map_sync_filt = sVar5 + sVar7 + sVar9;
    uVar4 = map_adc_hist1;
    map_adc_hist2 = uVar4;
    map_adc_hist1 = sVar9;
    uVar4 = adc_map_crank_sample;
    map_adc_latest = uVar4;
  }
  uVar3 = P8;
  P8 = uVar3 & 0xff7f;
  cVar1 = os_poweroff_flag;
  if (cVar1 != -0x5b) {
    uVar6 = os_task_overrun;
    uVar3 = os_task_pending;
    uVar8 = os_task_overrun;
    os_task_overrun = uVar8 & 0xefff | uVar6 & 0x1000 | uVar3 & 0x1000;
    uVar4 = os_task_pending;
    uVar6 = os_task_enable;
    uVar3 = os_task_pending;
    os_task_pending = uVar3 & 0xefff | uVar6 & 0x1000;
  }
  return;
}



//////// crank_seg30_irq_enable @ 113ae6  size 134
// callers: 

/* [med/crank_isr] 30 deg segment time; re-enable CC0/1/2/11-14/25 IE */

void crank_seg30_irq_enable(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  
  sVar7 = crank_t5_ovf;
  uVar1 = CAPREL;
  if (((uVar1 & 0x8000) != 0) && (uVar3 = T5, (uVar3 & 0x8000) == 0)) {
    do {
      uVar3 = T5IC;
    } while ((uVar3 & 0x80) != 0);
    sVar7 = crank_t5_ovf;
    sVar7 = sVar7 + -1;
  }
  uVar3 = crank_seg30_capprev;
  sVar8 = uVar1 - uVar3;
  crank_seg30_capprev = uVar1;
  sVar4 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar7;
  if (sVar7 - sVar4 != (ushort)(uVar1 < uVar3)) {
    sVar8 = -1;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x1000;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x2000;
  }
  crank_seg30_ca = sVar8;
  uVar5 = DAT_00f9d4;
  DAT_00f9be = uVar5;
  uVar5 = crank_seg30_ca;
  DAT_00f9c0 = uVar5;
  uVar1 = DAT_00fd68;
  uVar3 = DAT_00fd68;
  DAT_00fd68 = uVar3 & 0xffdf | ((uVar1 & 0x2000) >> 0xd) << 5;
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd68;
  if ((uVar1 & 0x4000) == 0x4000) {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x40;
  }
  else {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x4000;
  }
  cVar2 = os_poweroff_flag;
  if (cVar2 != -0x5b) {
    uVar3 = os_task_overrun;
    uVar1 = os_task_pending;
    uVar6 = os_task_overrun;
    os_task_overrun = uVar6 & 0xdfff | uVar3 & 0x2000 | uVar1 & 0x2000;
    uVar5 = os_task_pending;
    uVar3 = os_task_enable;
    uVar1 = os_task_pending;
    os_task_pending = uVar1 & 0xdfff | uVar3 & 0x2000;
  }
  uVar1 = CC1IC;
  CC1IC = uVar1 | 0x40;
  uVar1 = CC2IC;
  CC2IC = uVar1 | 0x40;
  uVar1 = CC25IC;
  CC25IC = uVar1 | 0x40;
  uVar1 = CC13IC;
  CC13IC = uVar1 | 0x40;
  uVar1 = CC14IC;
  CC14IC = uVar1 | 0x40;
  uVar1 = CC11IC;
  CC11IC = uVar1 | 0x40;
  uVar1 = CC12IC;
  CC12IC = uVar1 | 0x40;
  uVar1 = CC0IC;
  CC0IC = uVar1 | 0x40;
  return;
}



//////// crank_adc_trigger_seg @ 113b6c  size 92
// callers: 

/* [med/crank_isr] trigger synchronous ADC (MAP) sample + 30 deg segment time */

void crank_adc_trigger_seg(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  adc_map_crank_sample = 0xffff;
  uVar1 = adc_inject_req;
  adc_inject_req = uVar1 | 0x8000;
  __atomic(3);
  uVar1 = DAT_00fd68;
  if ((uVar1 & 2) == 0) {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 2;
    uVar1 = ADEIC;
    ADEIC = uVar1 | 0x80;
  }
  sVar4 = crank_t5_ovf;
  uVar1 = CAPREL;
  if (((uVar1 & 0x8000) != 0) && (uVar2 = T5, (uVar2 & 0x8000) == 0)) {
    do {
      uVar2 = T5IC;
    } while ((uVar2 & 0x80) != 0);
    sVar4 = crank_t5_ovf;
    sVar4 = sVar4 + -1;
  }
  uVar2 = crank_seg30_capprev;
  sVar5 = uVar1 - uVar2;
  crank_seg30_capprev = uVar1;
  sVar3 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar4;
  if (sVar4 - sVar3 != (ushort)(uVar1 < uVar2)) {
    sVar5 = -1;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x1000;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x2000;
  }
  crank_seg30_cc = sVar5;
  return;
}



//////// crank_seg30_time_ce @ 113bc8  size 70
// callers: 

/* [med/crank_isr] 30 deg segment time 0xF9CE */

void crank_seg30_time_ce(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  
  sVar4 = crank_t5_ovf;
  uVar3 = CAPREL;
  if (((uVar3 & 0x8000) != 0) && (uVar1 = T5, (uVar1 & 0x8000) == 0)) {
    do {
      uVar1 = T5IC;
    } while ((uVar1 & 0x80) != 0);
    sVar4 = crank_t5_ovf;
    sVar4 = sVar4 + -1;
  }
  uVar1 = crank_seg30_capprev;
  sVar5 = uVar3 - uVar1;
  crank_seg30_capprev = uVar3;
  sVar2 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar4;
  if (sVar4 - sVar2 != (ushort)(uVar3 < uVar1)) {
    sVar5 = -1;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 0x1000;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 0x2000;
  }
  crank_seg30_ce = sVar5;
  return;
}



//////// crank_adc_trigger_seg_d0 @ 113c0e  size 92
// callers: 

/* [med/crank_isr] ADC sample trigger + segment time 0xF9D0 */

void crank_adc_trigger_seg_d0(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  adc_map_crank_sample = 0xffff;
  uVar1 = adc_inject_req;
  adc_inject_req = uVar1 | 0x8000;
  __atomic(3);
  uVar1 = DAT_00fd68;
  if ((uVar1 & 2) == 0) {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 2;
    uVar1 = ADEIC;
    ADEIC = uVar1 | 0x80;
  }
  sVar4 = crank_t5_ovf;
  uVar1 = CAPREL;
  if (((uVar1 & 0x8000) != 0) && (uVar2 = T5, (uVar2 & 0x8000) == 0)) {
    do {
      uVar2 = T5IC;
    } while ((uVar2 & 0x80) != 0);
    sVar4 = crank_t5_ovf;
    sVar4 = sVar4 + -1;
  }
  uVar2 = crank_seg30_capprev;
  sVar5 = uVar1 - uVar2;
  crank_seg30_capprev = uVar1;
  sVar3 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar4;
  if (sVar4 - sVar3 != (ushort)(uVar1 < uVar2)) {
    sVar5 = -1;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x1000;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x2000;
  }
  crank_seg30_d0 = sVar5;
  return;
}



//////// crank_seg30_time_d2 @ 113c6a  size 70
// callers: 

/* [med/crank_isr] 30 deg segment time 0xF9D2 */

void crank_seg30_time_d2(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  
  sVar4 = crank_t5_ovf;
  uVar3 = CAPREL;
  if (((uVar3 & 0x8000) != 0) && (uVar1 = T5, (uVar1 & 0x8000) == 0)) {
    do {
      uVar1 = T5IC;
    } while ((uVar1 & 0x80) != 0);
    sVar4 = crank_t5_ovf;
    sVar4 = sVar4 + -1;
  }
  uVar1 = crank_seg30_capprev;
  sVar5 = uVar3 - uVar1;
  crank_seg30_capprev = uVar3;
  sVar2 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar4;
  if (sVar4 - sVar2 != (ushort)(uVar3 < uVar1)) {
    sVar5 = -1;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 0x1000;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 0x2000;
  }
  crank_seg30_d2 = sVar5;
  return;
}



//////// crank_seg30_time_gap @ 113cb0  size 94
// callers: 

/* [med/crank_isr] segment time across gap (x2/x3) */

void crank_seg30_time_gap(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  sVar5 = crank_t5_ovf;
  uVar1 = CAPREL;
  if (((uVar1 & 0x8000) != 0) && (uVar2 = T5, (uVar2 & 0x8000) == 0)) {
    do {
      uVar2 = T5IC;
    } while ((uVar2 & 0x80) != 0);
    sVar5 = crank_t5_ovf;
    sVar5 = sVar5 + -1;
  }
  uVar2 = crank_seg30_capprev;
  sVar4 = uVar1 - uVar2;
  crank_seg30_capprev = uVar1;
  sVar3 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar5;
  if (sVar5 - sVar3 != (ushort)(uVar1 < uVar2)) {
    sVar4 = -1;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x1000;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x2000;
  }
  crank_seg30_gap_x2 = sVar4 * 2;
  uVar1 = crank_seg30_times;
  sVar5 = sVar4 * 3 + uVar1;
  if (CARRY2(sVar4 * 3,uVar1)) {
    sVar5 = -1;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x1000;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x2000;
  }
  crank_seg30_ce = sVar5;
  return;
}



//////// crank_cycle_start @ 113d0e  size 126
// callers: 

/* [med/crank_isr] tooth 1/61: segment time 0xF9C4, may trap 0x7E, sets FD68.15 */

void crank_cycle_start(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  short in_r3;
  short sVar5;
  short sVar6;
  
  if (in_r3 == 0) {
    sVar5 = crank_t5_ovf;
    uVar4 = CAPREL;
    if (((uVar4 & 0x8000) != 0) && (uVar2 = T5, (uVar2 & 0x8000) == 0)) {
      do {
        uVar2 = T5IC;
      } while ((uVar2 & 0x80) != 0);
      sVar5 = crank_t5_ovf;
      sVar5 = sVar5 + -1;
    }
    uVar2 = crank_seg30_capprev;
    sVar6 = uVar4 - uVar2;
    crank_seg30_capprev = uVar4;
    sVar3 = crank_seg30_ovfprev;
    crank_seg30_ovfprev = sVar5;
    if (sVar5 - sVar3 != (ushort)(uVar4 < uVar2)) {
      sVar6 = -1;
      uVar4 = DAT_00fd68;
      DAT_00fd68 = uVar4 | 0x1000;
      uVar4 = DAT_00fd68;
      DAT_00fd68 = uVar4 | 0x2000;
    }
    crank_seg30_times = sVar6;
  }
  else {
    uVar4 = DAT_00fd68;
    DAT_00fd68 = uVar4 & 0xefff;
    uVar4 = DAT_00fd68;
    DAT_00fd68 = uVar4 & 0xdfff;
    uVar4 = DAT_00fd68;
    DAT_00fd68 = uVar4 & 0xbfff;
    uVar4 = DAT_00fd68;
    DAT_00fd68 = uVar4 & 0xffbf;
  }
  cVar1 = immo_alt_authorize_code;
  if (((cVar1 != '\x0f') && (cVar1 = inj_run_state, cVar1 != '\x0f')) &&
     (uVar4 = flags_fd6a, (uVar4 & 0x100) != 0)) {
    uVar4 = inj_mode_flags;
    if ((uVar4 & 0x800) == 0) {
      uVar4 = os_flags;
      if ((uVar4 & 0x8000) == 0) goto LAB_113d86;
    }
    else {
      uVar4 = inj_mode_flags;
      inj_mode_flags = uVar4 & 0xf7ff;
    }
    uVar4 = os_flags;
    os_flags = uVar4 & 0x7fff;
    isr_vec7e_trap_ign_sync_init();
  }
LAB_113d86:
  uVar4 = DAT_00fd68;
  DAT_00fd68 = uVar4 | 0x8000;
  uVar4 = flags_fd6a;
  flags_fd6a = uVar4 | 0x100;
  return;
}



//////// crank_adc_trigger_gap @ 113d8c  size 118
// callers: 

/* [med/crank_isr] tooth 5: ADC trigger + gap-compensated segment time */

void crank_adc_trigger_gap(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  short sVar6;
  
  adc_map_crank_sample = 0xffff;
  uVar1 = adc_inject_req;
  adc_inject_req = uVar1 | 0x8000;
  __atomic(3);
  uVar1 = DAT_00fd68;
  if ((uVar1 & 2) == 0) {
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 2;
    uVar1 = ADEIC;
    ADEIC = uVar1 | 0x80;
  }
  sVar6 = crank_t5_ovf;
  uVar1 = CAPREL;
  if (((uVar1 & 0x8000) != 0) && (uVar5 = T5, (uVar5 & 0x8000) == 0)) {
    do {
      uVar5 = T5IC;
    } while ((uVar5 & 0x80) != 0);
    sVar6 = crank_t5_ovf;
    sVar6 = sVar6 + -1;
  }
  uVar2 = crank_seg30_capprev;
  uVar5 = uVar1 - uVar2;
  crank_seg30_capprev = uVar1;
  sVar4 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar6;
  if (sVar6 - sVar4 != (ushort)(uVar1 < uVar2)) {
    uVar5 = 0xffff;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x1000;
    uVar1 = DAT_00fd68;
    DAT_00fd68 = uVar1 | 0x2000;
  }
  uVar3 = crank_seg30_times;
  uVar2 = crank_seg30_gap_x2;
  uVar1 = uVar3 - uVar2;
  if (uVar1 == 0 || uVar3 < uVar2) {
    sVar6 = uVar5 + uVar1;
  }
  else {
    sVar6 = uVar5 + uVar1;
    if (CARRY2(uVar5,uVar1)) {
      sVar6 = -1;
      uVar1 = DAT_00fd68;
      DAT_00fd68 = uVar1 | 0x1000;
      uVar1 = DAT_00fd68;
      DAT_00fd68 = uVar1 | 0x2000;
    }
  }
  crank_seg30_d0 = sVar6;
  return;
}



//////// crank_tooth_act_task12_b @ 113e02  size 126
// callers: 

/* [med/os] crank tooth handler: activates task bit12 (teeth 56/116) */

void crank_tooth_act_task12_b(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  short sVar9;
  
  sVar9 = adc_map_crank_sample;
  if (sVar9 == -1) {
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 1;
  }
  else {
    bVar2 = crank_map_filter_coef;
    uVar6 = map_adc_hist1;
    uVar3 = adc_map_crank_sample;
    if (uVar6 < uVar3) {
      sVar9 = map_adc_hist1;
      sVar9 = sVar9 + (short)((uint)bVar2 * 0x100 * (uint)-(uVar6 - uVar3) >> 0x10);
    }
    else {
      sVar9 = map_adc_hist1;
      sVar9 = sVar9 - (short)((uint)bVar2 * 0x100 * (uint)(uVar6 - uVar3) >> 0x10);
    }
    sVar5 = map_adc_hist2;
    sVar7 = map_adc_hist1;
    crank_map_sync_filt = sVar5 + sVar7 + sVar9;
    uVar4 = map_adc_hist1;
    map_adc_hist2 = uVar4;
    map_adc_hist1 = sVar9;
    uVar4 = adc_map_crank_sample;
    map_adc_latest = uVar4;
  }
  uVar3 = P8;
  P8 = uVar3 & 0xff7f;
  cVar1 = os_poweroff_flag;
  if (cVar1 != -0x5b) {
    uVar6 = os_task_overrun;
    uVar3 = os_task_pending;
    uVar8 = os_task_overrun;
    os_task_overrun = uVar8 & 0xefff | uVar6 & 0x1000 | uVar3 & 0x1000;
    uVar4 = os_task_pending;
    uVar6 = os_task_enable;
    uVar3 = os_task_pending;
    os_task_pending = uVar3 & 0xefff | uVar6 & 0x1000;
    uVar3 = flags_fd6a;
    uVar8 = sync_status;
    uVar6 = flags_fd6a;
    flags_fd6a = uVar6 & 0xfffb | ((uVar3 & 4) >> 2 | (uVar8 & 0x1000) >> 0xc) << 2;
    uVar3 = sync_status;
    sync_status = uVar3 & 0xefff;
  }
  return;
}



//////// crank_seg_time_t57 @ 113e80  size 70
// callers: 

/* [med/b07] tooth 57/117 action: 30 deg segment time from CAPREL/T5-ovf into 0xF9C4, overflow ->
   FD68.12/.13 */

void crank_seg_time_t57(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  
  sVar4 = crank_t5_ovf;
  uVar3 = CAPREL;
  if (((uVar3 & 0x8000) != 0) && (uVar1 = T5, (uVar1 & 0x8000) == 0)) {
    do {
      uVar1 = T5IC;
    } while ((uVar1 & 0x80) != 0);
    sVar4 = crank_t5_ovf;
    sVar4 = sVar4 + -1;
  }
  uVar1 = crank_seg30_capprev;
  sVar5 = uVar3 - uVar1;
  crank_seg30_capprev = uVar3;
  sVar2 = crank_seg30_ovfprev;
  crank_seg30_ovfprev = sVar4;
  if (sVar4 - sVar2 != (ushort)(uVar3 < uVar1)) {
    sVar5 = -1;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 0x1000;
    uVar3 = DAT_00fd68;
    DAT_00fd68 = uVar3 | 0x2000;
  }
  crank_seg30_times = sVar5;
  return;
}



//////// isr_cc17_phase_capture @ 113ec6  size 152
// callers: 

/* WARNING: Removing unreachable block (ram,0x113ee8) */
/* [med/crank_isr] CC17/P8.1 phase input: angle 0xF9E2 in degrees */

void isr_cc17_phase_capture(void)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  undefined1 *puVar5;
  short sVar6;
  undefined1 *puVar7;
  short sVar8;
  undefined2 in_MDH;
  undefined2 in_MDL;
  undefined2 in_MDC;
  undefined1 auStack_82 [128];
  
  puVar7 = auStack_82 + 0x80;
  uVar2 = sync_status;
  if ((uVar2 & 0x200) != 0) {
    uVar4 = CC15;
    uVar4 = crank_tooth_time_prev;
    uVar4 = CC15;
    sVar3 = crank_tooth_period;
    puVar7 = (undefined1 *)T0;
    sVar8 = CC17;
    sVar6 = CC15;
    sVar8 = sVar8 - sVar6;
    if (sVar8 < 0) {
      sVar8 = sVar8 + sVar3;
      puVar5 = (undefined1 *)T0;
      if (puVar7 == puVar5) {
        puVar7 = puVar7 + -1;
      }
    }
    DAT_00f776 = (char)puVar7;
    DAT_00f9de = sVar8;
    DAT_00f9e0 = sVar3;
    uVar2 = sync_status;
    sync_status = uVar2 | 0x2000;
  }
  uVar2 = P8;
  if ((uVar2 & 2) != 0) {
    *(undefined2 *)(puVar7 + -2) = in_MDC;
    *(undefined2 *)(puVar7 + -4) = in_MDH;
    *(undefined2 *)(puVar7 + -6) = in_MDL;
    sVar8 = crank_t0_at_seg1;
    bVar1 = DAT_00f776;
    puVar7 = (undefined1 *)((ushort)bVar1 - sVar8);
    if (0x78 < puVar7) {
      puVar7 = puVar7 + 0x78;
    }
    sVar8 = DAT_00f9de;
    uVar2 = DAT_00f9e0;
    crank_phase_input_angle = (short)puVar7 * 6 + (ushort)(sVar8 * 6) / uVar2;
  }
  return;
}



//////// isr_t6_gap_tooth @ 113f5e  size 132
// callers: 

/* WARNING: Control flow encountered bad instruction data */
/* [high/crank_isr] T6: inserts missing teeth into T0/T7 and checks edge count in gap */

void isr_t6_gap_tooth(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 in_r3;
  undefined2 unaff_r6;
  
  uVar3 = sync_status;
  if ((uVar3 & 4) == 0) {
    uVar3 = T78CON;
    T78CON = uVar3 & 0xffbf;
    uVar3 = T01CON;
    T01CON = uVar3 & 0xffbf;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  uVar3 = sync_status;
  sync_status = uVar3 | 2;
  uVar3 = sync_status;
  if ((uVar3 & 1) == 0) {
    uVar4 = T1;
    CC15 = uVar4;
    uVar4 = CC15;
    crank_tooth_time_prev = uVar4;
    T6CON = 0x80;
    T6 = 1;
    uVar3 = T01CON;
    T01CON = uVar3 & 0xffb0 | 0x48;
    uVar3 = T78CON;
    T78CON = uVar3 & 0xffb0 | 0x48;
    sVar1 = Ram00f050;
    uVar3 = T6CON;
    T6CON = uVar3 | 0x40;
    do {
      sVar2 = Ram00f050;
    } while (sVar1 == sVar2);
    T6CON = 0xc4;
    uVar3 = T01CON;
    T01CON = uVar3 & 0xffb0 | 9;
    uVar3 = T78CON;
    T78CON = uVar3 & 0xffb0 | 9;
  }
  else {
    uVar3 = sync_status;
    sync_status = uVar3 & 0xfffe;
    if ((byte)((ushort)in_r3 >> 8) < 3) {
      uVar3 = sync_status;
      sync_status = uVar3 | 8;
    }
    else {
      DAT_00f9e6 = in_r3;
      uVar3 = CC24IC;
      CC24IC = uVar3 & 0xffbf;
      uVar3 = T6IC;
      T6IC = uVar3 & 0xffbf;
      uVar3 = CC17IC;
      CC17IC = uVar3 & 0xffbf;
      __atomic(1);
      uVar3 = CC15IC;
      CC15IC = uVar3 & 0xffbf;
      uVar3 = T5IC;
      T5IC = uVar3 & 0xffbf;
      uVar3 = T4IC;
      T4IC = uVar3 & 0xffbf;
      uVar3 = T4CON;
      T4CON = uVar3 & 0xffbf;
      uVar3 = T01CON;
      T01CON = uVar3 & 0xffbf;
      uVar3 = T78CON;
      T78CON = uVar3 & 0xffbf;
      uVar3 = sync_status;
      sync_status = uVar3 | 0x80;
      uVar3 = sync_status;
      sync_status = uVar3 | 0x40;
      sVar1 = sync_abort_count;
      sync_abort_count = sVar1 + 1;
    }
  }
  T6 = unaff_r6;
  uVar3 = T6IC;
  T6IC = uVar3 & 0xff7f;
  return;
}



//////// isr_t5_stall_watchdog @ 113fe6  size 114
// callers: 

/* [high/crank_isr] T5 overflow: 0xF9F2 extension; stop engine if T7 unchanged for 2 (synced) or 6
   overflows */

void isr_t5_stall_watchdog(void)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = crank_t5_ovf;
  crank_t5_ovf = sVar1 + 1;
  uVar5 = sync_status;
  if ((uVar5 & 8) == 0) {
    sVar1 = Ram00f050;
    sVar3 = crank_t7_snapshot;
    if (sVar1 == sVar3) {
      sVar1 = crank_stall_ovf_count;
      crank_stall_ovf_count = sVar1 + 1;
      uVar5 = sync_status;
      if ((uVar5 & 0x200) == 0) {
        uVar5 = 6;
      }
      else {
        uVar5 = 2;
      }
      uVar4 = crank_stall_ovf_count;
      if (uVar5 < uVar4) {
        uVar5 = CC24IC;
        CC24IC = uVar5 & 0xffbf;
        uVar5 = T6IC;
        T6IC = uVar5 & 0xffbf;
        uVar5 = CC17IC;
        CC17IC = uVar5 & 0xffbf;
        __atomic(1);
        uVar5 = CC15IC;
        CC15IC = uVar5 & 0xffbf;
        uVar5 = T5IC;
        T5IC = uVar5 & 0xffbf;
        uVar5 = T4IC;
        T4IC = uVar5 & 0xffbf;
        uVar5 = T4CON;
        T4CON = uVar5 & 0xffbf;
        uVar5 = T01CON;
        T01CON = uVar5 & 0xffbf;
        uVar5 = T78CON;
        T78CON = uVar5 & 0xffbf;
        uVar5 = sync_status;
        sync_status = uVar5 | 0x80;
        uVar5 = sync_status;
        sync_status = uVar5 | 0x40;
        sVar1 = sync_abort_count;
        sync_abort_count = sVar1 + 1;
      }
    }
    else {
      uVar2 = Ram00f050;
      crank_t7_snapshot = uVar2;
      crank_stall_ovf_count = 0;
    }
  }
  else {
    uVar5 = sync_status;
    sync_status = uVar5 & 0xfff7;
    uVar2 = Ram00f050;
    crank_t7_snapshot = uVar2;
    crank_stall_ovf_count = 0;
  }
  return;
}


