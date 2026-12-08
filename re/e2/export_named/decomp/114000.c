
//////// isr_cc15_crank_tooth @ 114058  size 104
// callers: 

/* [high/crank_isr] CC15 crank tooth ISR (<500 rpm or gap mode): T4 reload, stall check, gap edge
   stamp */

void isr_cc15_crank_tooth(void)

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



//////// isr_trap5f_sync_reset @ 1140c0  size 18
// callers: 

/* [high/crank_isr] trap 0x5F: reset tooth table pointer to pre-sync list 0x1104F4 */

void isr_trap5f_sync_reset(void)

{
  return;
}



//////// adc_isr_inject_done @ 1140d2  size 100
// callers: 

/* [high/os] ADEINT: ADC channel-injection complete, request mask 0xF99E, descriptors 0x110600 */

void adc_isr_inject_done(void)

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



//////// isr_cc13_inj0 @ 114136  size 258
// callers: 

/* [high/crank_isr] injector k0 CC13/P2.13: start on T0 tooth, end T1+PW */

void isr_cc13_inj0(void)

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



//////// isr_cc14_inj1 @ 114238  size 258
// callers: 

/* [high/crank_isr] injector k1 CC14/P2.14 */

void isr_cc14_inj1(void)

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



//////// isr_cc11_inj2 @ 11433a  size 258
// callers: 

/* [high/crank_isr] injector k2 CC11/P2.11 */

void isr_cc11_inj2(void)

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



//////// isr_cc12_inj3 @ 11443c  size 258
// callers: 

/* [high/crank_isr] injector k3 CC12/P2.12 */

void isr_cc12_inj3(void)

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



//////// isr_cc25_inj_scheduler @ 11453e  size 20
// callers: 

/* [high/crank_isr] CC25/T7 per-cylinder injection start scheduler (state list 0x110608) */

void isr_cc25_inj_scheduler(void)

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



//////// out_inj_sched_0 @ 1145a8  size 280
// callers: 

/* [med/crank_isr] schedule injector k0 start tooth, ref teeth F765/F766 */

void out_inj_sched_0(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  
  uVar1 = inj_mode_flags;
  if ((uVar1 & 0x400) == 0) {
    cVar2 = inj_phase_teeth;
    bVar5 = cVar2 + 0xf;
  }
  else {
    cVar2 = inj_phase_teeth;
    bVar5 = cVar2 + 0x4b;
  }
  if (0x78 < bVar5) {
    bVar5 = bVar5 + 0x88;
  }
  DAT_00f765 = bVar5;
  bVar6 = inj_start_window;
  if (bVar6 < 0x5a) {
    bVar6 = 0x5a;
  }
  bVar5 = bVar5 + bVar6;
  if (0x78 < bVar5) {
    bVar5 = bVar5 + 0x88;
  }
  bVar3 = CC25._0_1_;
  CC25 = (ushort)bVar5;
  bVar6 = T7;
  bVar5 = bVar6 - bVar3;
  if (bVar6 < bVar3) {
    bVar5 = bVar5 + 0x78;
  }
  bVar4 = CC25._0_1_;
  bVar6 = bVar4 - bVar3;
  if (bVar4 < bVar3) {
    bVar6 = bVar6 + 0x78;
  }
  if (bVar6 <= bVar5) {
    uVar1 = CC25IC;
    CC25IC = uVar1 | 0x80;
  }
  uVar1 = DAT_00fdb8;
  if ((uVar1 & 1) == 0) {
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xff0f;
    uVar1 = P2;
    P2 = uVar1 | 0x2000;
    uVar1 = inj_skip_flags;
    inj_skip_flags = uVar1 & 0xfffe;
    uVar1 = inj_skip_flags;
    if ((uVar1 & 0x100) == 0) {
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 & 0xfffe;
    }
    else {
      uVar1 = inj_skip_flags;
      inj_skip_flags = uVar1 & 0xfeff;
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 | 1;
    }
    uVar1 = inj_mode_flags;
    if ((uVar1 & 0x10) == 0) {
      bVar5 = inj_start_ofs_b;
    }
    else {
      bVar5 = inj_start_ofs_a;
    }
    if (bVar5 < 2) {
      bVar5 = 2;
    }
    cVar2 = inj_ref_tooth;
    bVar5 = bVar5 + cVar2;
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    CC13 = (ushort)bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xff0f | 0x60;
  }
  uVar1 = inj_mode_flags;
  if (((uVar1 & 0x40) != 0) && (uVar1 = DAT_00fdb8, (uVar1 & 4) == 0)) {
    uVar1 = inj_mode_flags;
    if ((uVar1 & 0x400) == 0) {
      cVar2 = inj_phase_teeth;
      bVar5 = cVar2 + 0x2d;
    }
    else {
      cVar2 = inj_phase_teeth;
      bVar5 = cVar2 + 0x69;
    }
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    DAT_00f766 = bVar5;
    uVar1 = CCM2;
    CCM2 = uVar1 & 0xfff;
    uVar1 = P2;
    P2 = uVar1 | 0x800;
    uVar1 = inj_skip_flags;
    inj_skip_flags = uVar1 & 0xfffb;
    uVar1 = inj_skip_flags;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 & 0xfffb;
    }
    else {
      uVar1 = inj_skip_flags;
      inj_skip_flags = uVar1 & 0xfbff;
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 | 4;
    }
    bVar5 = DAT_00f968;
    if (bVar5 < 0x3e) {
      bVar5 = 0x3e;
    }
    cVar2 = DAT_00f766;
    bVar5 = bVar5 + cVar2;
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    CC11 = (ushort)bVar5;
    uVar1 = CCM2;
    CCM2 = uVar1 & 0xfff | 0x6000;
  }
  out_inj_sched_reti();
  return;
}



//////// out_inj_sched_1 @ 1146c0  size 280
// callers: 

/* [med/crank_isr] schedule next injector start */

void out_inj_sched_1(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  
  uVar1 = inj_mode_flags;
  if ((uVar1 & 0x400) == 0) {
    cVar2 = inj_phase_teeth;
    bVar5 = cVar2 + 0x2d;
  }
  else {
    cVar2 = inj_phase_teeth;
    bVar5 = cVar2 + 0x69;
  }
  if (0x78 < bVar5) {
    bVar5 = bVar5 + 0x88;
  }
  DAT_00f766 = bVar5;
  bVar6 = inj_start_window;
  if (bVar6 < 0x5a) {
    bVar6 = 0x5a;
  }
  bVar5 = bVar5 + bVar6;
  if (0x78 < bVar5) {
    bVar5 = bVar5 + 0x88;
  }
  bVar3 = CC25._0_1_;
  CC25 = (ushort)bVar5;
  bVar6 = T7;
  bVar5 = bVar6 - bVar3;
  if (bVar6 < bVar3) {
    bVar5 = bVar5 + 0x78;
  }
  bVar4 = CC25._0_1_;
  bVar6 = bVar4 - bVar3;
  if (bVar4 < bVar3) {
    bVar6 = bVar6 + 0x78;
  }
  if (bVar6 <= bVar5) {
    uVar1 = CC25IC;
    CC25IC = uVar1 | 0x80;
  }
  uVar1 = DAT_00fdb8;
  if ((uVar1 & 2) == 0) {
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xf0ff;
    uVar1 = P2;
    P2 = uVar1 | 0x4000;
    uVar1 = inj_skip_flags;
    inj_skip_flags = uVar1 & 0xfffd;
    uVar1 = inj_skip_flags;
    if ((uVar1 & 0x200) == 0) {
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 & 0xfffd;
    }
    else {
      uVar1 = inj_skip_flags;
      inj_skip_flags = uVar1 & 0xfdff;
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 | 2;
    }
    uVar1 = inj_mode_flags;
    if ((uVar1 & 0x20) == 0) {
      bVar5 = DAT_00f967;
    }
    else {
      bVar5 = DAT_00f963;
    }
    if (bVar5 < 2) {
      bVar5 = 2;
    }
    cVar2 = DAT_00f765;
    bVar5 = bVar5 + cVar2;
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    CC14 = (ushort)bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xf0ff | 0x600;
  }
  uVar1 = inj_mode_flags;
  if (((uVar1 & 0x80) != 0) && (uVar1 = DAT_00fdb8, (uVar1 & 8) == 0)) {
    uVar1 = inj_mode_flags;
    if ((uVar1 & 0x400) == 0) {
      cVar2 = inj_phase_teeth;
      bVar5 = cVar2 + 0x4b;
    }
    else {
      cVar2 = inj_phase_teeth;
      bVar5 = cVar2 + 0xf;
    }
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    DAT_00f767 = bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xfff0;
    uVar1 = P2;
    P2 = uVar1 | 0x1000;
    uVar1 = inj_skip_flags;
    inj_skip_flags = uVar1 & 0xfff7;
    uVar1 = inj_skip_flags;
    if ((uVar1 & 0x800) == 0) {
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 & 0xfff7;
    }
    else {
      uVar1 = inj_skip_flags;
      inj_skip_flags = uVar1 & 0xf7ff;
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 | 8;
    }
    bVar5 = DAT_00f969;
    if (bVar5 < 0x3e) {
      bVar5 = 0x3e;
    }
    cVar2 = DAT_00f767;
    bVar5 = bVar5 + cVar2;
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    CC12 = (ushort)bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xfff0 | 6;
  }
  out_inj_sched_reti();
  return;
}



//////// out_inj_sched_2 @ 1147d8  size 280
// callers: 

/* [med/crank_isr] schedule next injector start */

void out_inj_sched_2(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  
  uVar1 = inj_mode_flags;
  if ((uVar1 & 0x400) == 0) {
    cVar2 = inj_phase_teeth;
    bVar5 = cVar2 + 0x4b;
  }
  else {
    cVar2 = inj_phase_teeth;
    bVar5 = cVar2 + 0xf;
  }
  if (0x78 < bVar5) {
    bVar5 = bVar5 + 0x88;
  }
  DAT_00f767 = bVar5;
  bVar6 = inj_start_window;
  if (bVar6 < 0x5a) {
    bVar6 = 0x5a;
  }
  bVar5 = bVar5 + bVar6;
  if (0x78 < bVar5) {
    bVar5 = bVar5 + 0x88;
  }
  bVar3 = CC25._0_1_;
  CC25 = (ushort)bVar5;
  bVar6 = T7;
  bVar5 = bVar6 - bVar3;
  if (bVar6 < bVar3) {
    bVar5 = bVar5 + 0x78;
  }
  bVar4 = CC25._0_1_;
  bVar6 = bVar4 - bVar3;
  if (bVar4 < bVar3) {
    bVar6 = bVar6 + 0x78;
  }
  if (bVar6 <= bVar5) {
    uVar1 = CC25IC;
    CC25IC = uVar1 | 0x80;
  }
  uVar1 = DAT_00fdb8;
  if ((uVar1 & 4) == 0) {
    uVar1 = CCM2;
    CCM2 = uVar1 & 0xfff;
    uVar1 = P2;
    P2 = uVar1 | 0x800;
    uVar1 = inj_skip_flags;
    inj_skip_flags = uVar1 & 0xfffb;
    uVar1 = inj_skip_flags;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 & 0xfffb;
    }
    else {
      uVar1 = inj_skip_flags;
      inj_skip_flags = uVar1 & 0xfbff;
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 | 4;
    }
    uVar1 = inj_mode_flags;
    if ((uVar1 & 0x40) == 0) {
      bVar5 = DAT_00f968;
    }
    else {
      bVar5 = DAT_00f964;
    }
    if (bVar5 < 2) {
      bVar5 = 2;
    }
    cVar2 = DAT_00f766;
    bVar5 = bVar5 + cVar2;
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    CC11 = (ushort)bVar5;
    uVar1 = CCM2;
    CCM2 = uVar1 & 0xfff | 0x6000;
  }
  uVar1 = inj_mode_flags;
  if (((uVar1 & 0x10) != 0) && (uVar1 = DAT_00fdb8, (uVar1 & 1) == 0)) {
    uVar1 = inj_mode_flags;
    if ((uVar1 & 0x400) == 0) {
      cVar2 = inj_phase_teeth;
      bVar5 = cVar2 + 0x69;
    }
    else {
      cVar2 = inj_phase_teeth;
      bVar5 = cVar2 + 0x2d;
    }
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    inj_ref_tooth = bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xff0f;
    uVar1 = P2;
    P2 = uVar1 | 0x2000;
    uVar1 = inj_skip_flags;
    inj_skip_flags = uVar1 & 0xfffe;
    uVar1 = inj_skip_flags;
    if ((uVar1 & 0x100) == 0) {
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 & 0xfffe;
    }
    else {
      uVar1 = inj_skip_flags;
      inj_skip_flags = uVar1 & 0xfeff;
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 | 1;
    }
    bVar5 = inj_start_ofs_b;
    if (bVar5 < 0x3e) {
      bVar5 = 0x3e;
    }
    cVar2 = inj_ref_tooth;
    bVar5 = bVar5 + cVar2;
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    CC13 = (ushort)bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xff0f | 0x60;
  }
  out_inj_sched_reti();
  return;
}



//////// out_inj_sched_3 @ 1148f0  size 278
// callers: 

/* [med/crank_isr] schedule next injector start */

void out_inj_sched_3(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  
  uVar1 = inj_mode_flags;
  if ((uVar1 & 0x400) == 0) {
    cVar2 = inj_phase_teeth;
    bVar5 = cVar2 + 0x69;
  }
  else {
    cVar2 = inj_phase_teeth;
    bVar5 = cVar2 + 0x2d;
  }
  if (0x78 < bVar5) {
    bVar5 = bVar5 + 0x88;
  }
  inj_ref_tooth = bVar5;
  bVar6 = inj_start_window;
  if (bVar6 < 0x5a) {
    bVar6 = 0x5a;
  }
  bVar5 = bVar5 + bVar6;
  if (0x78 < bVar5) {
    bVar5 = bVar5 + 0x88;
  }
  bVar3 = CC25._0_1_;
  CC25 = (ushort)bVar5;
  bVar6 = T7;
  bVar5 = bVar6 - bVar3;
  if (bVar6 < bVar3) {
    bVar5 = bVar5 + 0x78;
  }
  bVar4 = CC25._0_1_;
  bVar6 = bVar4 - bVar3;
  if (bVar4 < bVar3) {
    bVar6 = bVar6 + 0x78;
  }
  if (bVar6 <= bVar5) {
    uVar1 = CC25IC;
    CC25IC = uVar1 | 0x80;
  }
  uVar1 = DAT_00fdb8;
  if ((uVar1 & 8) == 0) {
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xfff0;
    uVar1 = P2;
    P2 = uVar1 | 0x1000;
    uVar1 = inj_skip_flags;
    inj_skip_flags = uVar1 & 0xfff7;
    uVar1 = inj_skip_flags;
    if ((uVar1 & 0x800) == 0) {
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 & 0xfff7;
    }
    else {
      uVar1 = inj_skip_flags;
      inj_skip_flags = uVar1 & 0xf7ff;
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 | 8;
    }
    uVar1 = inj_mode_flags;
    if ((uVar1 & 0x80) == 0) {
      bVar5 = DAT_00f969;
    }
    else {
      bVar5 = DAT_00f965;
    }
    if (bVar5 < 2) {
      bVar5 = 2;
    }
    cVar2 = DAT_00f767;
    bVar5 = bVar5 + cVar2;
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    CC12 = (ushort)bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xfff0 | 6;
  }
  uVar1 = inj_mode_flags;
  if (((uVar1 & 0x20) != 0) && (uVar1 = DAT_00fdb8, (uVar1 & 2) == 0)) {
    uVar1 = inj_mode_flags;
    if ((uVar1 & 0x400) == 0) {
      cVar2 = inj_phase_teeth;
      bVar5 = cVar2 + 0xf;
    }
    else {
      cVar2 = inj_phase_teeth;
      bVar5 = cVar2 + 0x4b;
    }
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    DAT_00f765 = bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xf0ff;
    uVar1 = P2;
    P2 = uVar1 | 0x4000;
    uVar1 = inj_skip_flags;
    inj_skip_flags = uVar1 & 0xfffd;
    uVar1 = inj_skip_flags;
    if ((uVar1 & 0x200) == 0) {
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 & 0xfffd;
    }
    else {
      uVar1 = inj_skip_flags;
      inj_skip_flags = uVar1 & 0xfdff;
      uVar1 = inj_prime_flags;
      inj_prime_flags = uVar1 | 2;
    }
    bVar5 = DAT_00f967;
    if (bVar5 < 0x3e) {
      bVar5 = 0x3e;
    }
    cVar2 = DAT_00f765;
    bVar5 = bVar5 + cVar2;
    if (0x78 < bVar5) {
      bVar5 = bVar5 + 0x88;
    }
    CC14 = (ushort)bVar5;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xf0ff | 0x600;
  }
  out_inj_sched_reti();
  return;
}



//////// out_inj_sched_reti @ 114a06  size 6
// callers: 1148f0 1145a8 1146c0 1147d8

/* [high/b07] RETI epilogue shared by the 4 CC25 injection-scheduler states (pop CP/regs, reti) */

void out_inj_sched_reti(undefined2 unaff_00000000)

{
  undefined2 uVar1;
  
  PSW = unaff_00000000;
  uVar1 = PSW;
  uVar1 = PSW;
  uVar1 = PSW;
  return;
}



//////// isr_xp2_inj_update @ 114a0c  size 734
// callers: 

/* [med/crank_isr] XP2 (sw-triggered): apply new PW/start to in-flight injections */

void isr_xp2_inj_update(void)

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



//////// isr_xp1_inj_prime @ 114cea  size 26
// callers: 

/* [med/crank_isr] XP1 every 4 ms: simultaneous start/prime pulse (0xF960) state list 0x110612 */

void isr_xp1_inj_prime(ushort param_1)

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



//////// isr_xp1_prime_state1 @ 114dc6  size 70
// callers: 

/* [med/b07] XP1 prime state: at ref tooth either enable all 4 injector pins low (prime) or fall
   through, per FDC4/FDC6 */

void isr_xp1_prime_state1(undefined2 param_1)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  byte unaff_RL7;
  
  bVar5 = T0._0_1_;
  bVar6 = T0._0_1_;
  if (unaff_RL7 == bVar6 || unaff_RL7 < bVar5) {
    sVar1 = inj_prime_pw_2;
    if (((sVar1 == 0) || (uVar3 = sync_status, (uVar3 & 0x8000) == 0)) ||
       (uVar3 = inj_prime_flags, (uVar3 & 0x800) != 0)) {
      uVar2 = inj_mode_flags;
      uVar4 = sync_status;
      uVar3 = inj_mode_flags;
      inj_mode_flags = uVar3 & 0xfff7 | ((uVar4 & 0x100) >> 8) << 3;
      param_1 = DAT_110618;
    }
    else {
      uVar3 = inj_prime_flags;
      inj_prime_flags = uVar3 | 0x400;
      DAT_00fdb8._0_1_ = 0xf;
      uVar3 = inj_prime_flags;
      inj_prime_flags = uVar3 | 0x200;
      uVar3 = inj_diag_cut_mask;
      if ((uVar3 & 1) == 0) {
        uVar3 = P2;
        P2 = uVar3 & 0xdfff;
      }
      uVar3 = inj_diag_cut_mask;
      if ((uVar3 & 2) == 0) {
        uVar3 = P2;
        P2 = uVar3 & 0xbfff;
      }
      uVar3 = inj_diag_cut_mask;
      if ((uVar3 & 4) == 0) {
        uVar3 = P2;
        P2 = uVar3 & 0xf7ff;
      }
      uVar3 = inj_diag_cut_mask;
      if ((uVar3 & 8) == 0) {
        uVar3 = P2;
        P2 = uVar3 & 0xefff;
      }
      param_1 = DAT_110616;
    }
  }
  isr_xp1_prime_reti(param_1);
  return;
}



//////// isr_xp1_prime_state2 @ 114e0c  size 42
// callers: 

/* [med/b07] XP1 prime state: end of prime, set injector pins back high (idle) per skip mask FDC8 */

void isr_xp1_prime_state2(undefined2 param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  short in_r11;
  
  if (in_r11 == 1) {
    uVar1 = inj_mode_flags;
    uVar3 = sync_status;
    uVar2 = inj_mode_flags;
    inj_mode_flags = uVar2 & 0xfff7 | ((uVar3 & 0x100) >> 8) << 3;
    uVar2 = inj_skip_flags;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = P2;
      P2 = uVar2 | 0x2000;
    }
    uVar2 = inj_skip_flags;
    if ((uVar2 & 0x200) == 0) {
      uVar2 = P2;
      P2 = uVar2 | 0x4000;
    }
    uVar2 = inj_skip_flags;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = P2;
      P2 = uVar2 | 0x800;
    }
    uVar2 = inj_skip_flags;
    if ((uVar2 & 0x800) == 0) {
      uVar2 = P2;
      P2 = uVar2 | 0x1000;
    }
    param_1 = DAT_110618;
  }
  isr_xp1_prime_reti(param_1);
  return;
}



//////// isr_xp1_prime_reti_thunk @ 114e36  size 2
// callers: 

/* [high/b07] jmpr to isr_xp1_prime_reti; terminal entry of XP1 prime state list 0x110612 */

void isr_xp1_prime_reti_thunk(undefined2 unaff_00000000)

{
  undefined2 uVar1;
  
  PSW = unaff_00000000;
  uVar1 = PSW;
  uVar1 = PSW;
  uVar1 = PSW;
  return;
}



//////// isr_xp1_prime_reti @ 114e38  size 6
// callers: 114e0c 114dc6

/* [high/b07] RETI epilogue for XP1 prime states (pop CP/regs, reti) */

void isr_xp1_prime_reti(undefined2 unaff_00000000)

{
  undefined2 uVar1;
  
  PSW = unaff_00000000;
  uVar1 = PSW;
  uVar1 = PSW;
  uVar1 = PSW;
  return;
}



//////// isr_trap7d_inj_init @ 114e3e  size 72
// callers: 

/* [high/crank_isr] trap 0x7D: all injector pins idle high, T0 mode, clear state */

void isr_trap7d_inj_init(void)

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



//////// isr_cc1_ign_coil_a @ 114e86  size 212
// callers: 

/* [high/crank_isr] CC1/P2.1 ignition coil A (cyl 1/4) dwell/spark state machine */

void isr_cc1_ign_coil_a(void)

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



//////// out_ign_a_dwell_start @ 114ffa  size 224
// callers: 

/* [high/crank_isr] coil A: schedule dwell start = spark time - dwell (F934) */

void out_ign_a_dwell_start(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  undefined1 *puVar6;
  byte bVar7;
  undefined2 in_r3;
  ushort uVar8;
  short sVar9;
  ushort uVar10;
  
  uVar2 = CC1;
  uVar10 = ign_coil_a_anchor_tooth;
  bVar7 = (char)uVar2 - (char)uVar10;
  if (uVar2 < uVar10) {
    bVar7 = bVar7 + 0x78;
  }
  sVar4 = CC15;
  sVar9 = crank_tooth_time_prev;
  uVar10 = sVar4 - sVar9;
  sVar9 = CC15;
  if ((sVar4 == sVar9) && (0x1d < uVar10)) {
    crank_tooth_period = uVar10;
  }
  else {
    uVar10 = crank_tooth_period;
  }
  bVar1 = (char)((ushort)in_r3 >> 8) + 0x21;
  puVar6 = (undefined1 *)CONCAT11(bVar1 - bVar7,(char)in_r3);
  if (bVar1 < bVar7) {
    puVar6 = (undefined1 *)0x0;
  }
  if (0x1e < (byte)((ushort)puVar6 >> 8)) {
    puVar6 = (undefined1 *)CONCAT11(0x1f,(char)puVar6);
  }
  uVar2 = (ushort)((ZEXT24(puVar6) * (uint)uVar10) / 0x100);
  uVar8 = (ushort)(((uint)uVar10 * 0x1e00) / 0x100);
  uVar3 = ign_dwell_time;
  if (uVar3 <= uVar8) {
    uVar8 = ign_dwell_time;
  }
  ign_dwell_a_used = uVar8;
  sVar9 = uVar2 - uVar8;
  if (uVar8 <= uVar2) {
    sVar4 = CC15;
    CC1 = sVar9 + sVar4;
    uVar2 = CCM0;
    CCM0 = uVar2 & 0xff0f | 0xd0;
    sVar9 = CC1;
    sVar4 = T1;
    sVar9 = sVar9 - sVar4;
    if (0 < sVar9) {
      uVar5 = ign_coil_a_adv16;
      ign_coil_a_spark_pos = uVar5;
      goto LAB_1150ce;
    }
  }
  __atomic(2);
  uVar2 = P2;
  P2 = uVar2 | 2;
  uVar5 = T1;
  CC1 = uVar5;
  uVar2 = CC1IC;
  CC1IC = uVar2 | 0x80;
  sVar4 = ign_coil_a_adv16;
  uVar10 = (short)(((uint)(ushort)-sVar9 * 0x100 & 0xffff | (uint)((ushort)-sVar9 >> 8) << 0x10) /
                  (uint)uVar10) + sVar4;
  if (uVar10 < 0xff1) {
    ign_coil_a_spark_pos = uVar10 & 0xff0;
  }
  else {
    ign_coil_a_spark_pos = 0xff0;
  }
LAB_1150ce:
  uVar5 = CC1;
  ign_coil_a_dwell_save = uVar5;
  uVar5 = CC1;
  ign_coil_a_dwell_start = uVar5;
  out_ign_a_state_exit();
  return;
}



//////// out_ign_a_spark_sched @ 1150da  size 312
// callers: 

/* WARNING: Removing unreachable block (ram,0x115116) */
/* [high/crank_isr] coil A: arm CC8 dwell guard, schedule spark (time or re-anchor tooth) */

void out_ign_a_spark_sched(void)

{
  short sVar1;
  undefined2 uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  short sVar7;
  byte bVar10;
  undefined1 *puVar8;
  undefined1 *puVar9;
  byte bVar11;
  ushort uVar12;
  
  sVar6 = CC15;
  sVar1 = crank_tooth_time_prev;
  uVar12 = sVar6 - sVar1;
  sVar1 = CC15;
  if ((sVar6 == sVar1) && (0x1d < uVar12)) {
    crank_tooth_period = uVar12;
  }
  else {
    uVar12 = crank_tooth_period;
  }
  uVar4 = ign_dwell_a_used;
  sVar1 = CC1;
  sVar1 = (short)(((uint)uVar4 * 0x100 & 0xffff | (uint)(uVar4 >> 8) << 0x10) / 0xcc) + sVar1;
  uVar4 = ign_coil_dwell_flags;
  if ((uVar4 & 0x40) == 0) {
    uVar4 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar4 | 4;
    CC8 = sVar1;
    uVar4 = CCM2;
    CCM2 = uVar4 & 0xfff0 | 0xe;
  }
  else {
    uVar4 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar4 & 0xfffb;
    CC9 = sVar1;
    uVar4 = CCM2;
    CCM2 = uVar4 & 0xff0f | 0xe0;
  }
  uVar4 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar4 | 1;
  uVar4 = P2;
  P2 = uVar4 | 2;
  uVar2 = ign_coil_a_spark_pos;
  uVar5 = T0;
  uVar4 = ign_coil_a_anchor_tooth;
  bVar11 = (char)uVar5 - (char)uVar4;
  if (uVar5 < uVar4) {
    bVar11 = bVar11 + 0x78;
  }
  if (bVar11 < 0x20) {
    cVar3 = ign_coil_a_anchor_tooth._0_1_;
    puVar9 = (undefined1 *)((ushort)(byte)(cVar3 + 0x20U) << 8);
    if (cVar3 != 'X' && 0x77 < (byte)(cVar3 + 0x20U)) {
      puVar9 = (undefined1 *)((ushort)(byte)(cVar3 + 0xa8) << 8);
    }
    CC1 = (ushort)puVar9 >> 8;
    uVar4 = CCM0;
    CCM0 = uVar4 & 0xff0f | 0x60;
    uVar5 = CC1;
    uVar4 = T0;
    if (uVar4 < uVar5) {
      if (uVar5 - uVar4 < 0x3c) goto LAB_11520e;
    }
    else if ((short)(uVar5 - uVar4) < -0x3c) goto LAB_11520e;
    uVar4 = CC1IC;
    CC1IC = uVar4 | 0x80;
  }
  else {
    bVar10 = (byte)((ushort)uVar2 >> 8);
    if ((byte)(bVar11 - 0x20) < bVar10) {
      cVar3 = ign_coil_a_anchor_tooth._0_1_;
      bVar11 = bVar10 + 0x20 + cVar3;
      puVar8 = (undefined1 *)((ushort)bVar11 << 8);
      if (0x78 < bVar11) {
        puVar8 = (undefined1 *)((ushort)(byte)(bVar11 + 0x88) << 8);
      }
      CC1 = (ushort)puVar8 >> 8;
      uVar4 = CCM0;
      CCM0 = uVar4 & 0xff0f | 0x60;
      uVar5 = CC1;
      uVar4 = T0;
      if (uVar4 < uVar5) {
        if (uVar5 - uVar4 < 0x3c) goto LAB_11520e;
      }
      else if ((short)(uVar5 - uVar4) < -0x3c) goto LAB_11520e;
      uVar4 = CC1IC;
      CC1IC = uVar4 | 0x80;
    }
    else {
      sVar6 = CC1;
      sVar7 = CC1;
      sVar1 = ign_dwell_a_used;
      CC1 = sVar7 + sVar1;
      uVar4 = CCM0;
      CCM0 = uVar4 & 0xff0f | 0xd0;
      sVar1 = T1;
      sVar7 = CC1;
      if ((ushort)(sVar7 - sVar6) <= (ushort)(sVar1 - sVar6)) {
        __atomic(2);
        uVar4 = P2;
        P2 = uVar4 & 0xfffd;
        uVar2 = T1;
        CC1 = uVar2;
        uVar4 = CC1IC;
        CC1IC = uVar4 | 0x80;
      }
      uVar2 = CC1;
      ign_coil_a_spark_time = uVar2;
    }
  }
LAB_11520e:
  out_ign_a_state_exit(uVar12);
  return;
}



//////// out_ign_a_spark_anchor @ 115212  size 104
// callers: 

/* [med/b07] coil A spark state: re-anchor spark compare on a T0 tooth (anchor+0x20+F92E), CC1 T0
   mode 2 */

void out_ign_a_spark_anchor(void)

{
  byte bVar1;
  undefined2 uVar2;
  char cVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  
  sVar7 = CC15;
  sVar4 = crank_tooth_time_prev;
  uVar8 = sVar7 - sVar4;
  sVar4 = CC15;
  if ((sVar7 == sVar4) && (0x1d < uVar8)) {
    crank_tooth_period = uVar8;
  }
  else {
    uVar8 = crank_tooth_period;
  }
  uVar2 = ign_coil_a_spark_pos;
  cVar3 = ign_coil_a_anchor_tooth._0_1_;
  bVar1 = (char)((ushort)uVar2 >> 8) + ' ' + cVar3;
  if (0x78 < bVar1) {
    bVar1 = bVar1 + 0x88;
  }
  CC1 = (ushort)bVar1;
  uVar5 = CCM0;
  CCM0 = uVar5 & 0xff0f | 0x60;
  uVar6 = CC1;
  uVar5 = T0;
  if (uVar5 < uVar6) {
    if (uVar6 - uVar5 < 0x3c) goto LAB_115276;
  }
  else if ((short)(uVar6 - uVar5) < -0x3c) goto LAB_115276;
  uVar5 = CC1IC;
  CC1IC = uVar5 | 0x80;
LAB_115276:
  out_ign_a_state_exit(uVar8);
  return;
}



//////// out_ign_a_spark_fire @ 11527a  size 128
// callers: 

/* [med/b07] coil A spark state: convert fractional tooth offset to T1 time, arm CC1 toggle, fire
   P2.1 low if past, save F94A */

void out_ign_a_spark_fire(void)

{
  byte bVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  undefined1 *puVar6;
  byte bVar7;
  ushort uVar8;
  
  uVar4 = CC1;
  uVar8 = ign_coil_a_anchor_tooth;
  bVar7 = (char)uVar4 - (char)uVar8;
  if (uVar4 < uVar8) {
    bVar7 = bVar7 + 0x78;
  }
  sVar5 = CC15;
  sVar3 = crank_tooth_time_prev;
  uVar8 = sVar5 - sVar3;
  sVar3 = CC15;
  if ((sVar5 == sVar3) && (0x1d < uVar8)) {
    crank_tooth_period = uVar8;
  }
  else {
    uVar8 = crank_tooth_period;
  }
  uVar2 = ign_coil_a_spark_pos;
  bVar1 = (char)((ushort)uVar2 >> 8) + 0x21;
  puVar6 = (undefined1 *)CONCAT11(bVar1 - bVar7,(char)uVar2);
  if (bVar1 < bVar7) {
    puVar6 = (undefined1 *)0x0;
  }
  sVar3 = CC15;
  CC1 = (short)((ZEXT24(puVar6) * (uint)uVar8) / 0x100) + sVar3;
  uVar8 = CCM0;
  CCM0 = uVar8 & 0xff0f | 0xd0;
  sVar5 = CC1;
  sVar3 = T1;
  if (sVar5 == sVar3 || sVar5 - sVar3 < 0) {
    __atomic(2);
    uVar8 = P2;
    P2 = uVar8 & 0xfffd;
    uVar2 = T1;
    CC1 = uVar2;
    uVar8 = CC1IC;
    CC1IC = uVar8 | 0x80;
  }
  uVar2 = CC1;
  ign_coil_a_spark_time = uVar2;
  out_ign_a_state_exit();
  return;
}



//////// out_ign_a_spark_done @ 1152fa  size 136
// callers: 

/* [med/b07] coil A spark state: spark complete; clear dwell-guard flags FD64, handle actuator-test
   pulse (F914/F916), phase bookkeeping */

void out_ign_a_spark_done(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  
  uVar2 = ign_coil_dwell_flags;
  if ((uVar2 & 4) == 0) {
    uVar2 = CCM2;
    CCM2 = uVar2 & 0xff0f;
  }
  else {
    uVar2 = CCM2;
    CCM2 = uVar2 & 0xfff0;
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xfffb;
  }
  uVar2 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar2 & 0xfffe;
  uVar2 = ign_coil_a_flags;
  if ((uVar2 & 0x40) != 0) {
    uVar4 = T0;
    uVar2 = ign_coil_a_ref_tooth;
    if (uVar4 < uVar2) {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 | 8;
      uVar2 = P2;
      if ((uVar2 & 2) == 0) {
        sVar1 = ign_respark_delay;
        sVar5 = T1;
        CC1 = sVar1 + sVar5;
        uVar2 = CCM0;
        CCM0 = uVar2 & 0xff0f | 0xd0;
        sVar5 = CC1;
        sVar1 = T1;
        if (sVar5 == sVar1 || sVar5 - sVar1 < 0) {
          uVar2 = P2;
          P2 = uVar2 | 2;
          uVar2 = CC1IC;
          CC1IC = uVar2 | 0x80;
        }
      }
      else {
        sVar5 = CC1;
        sVar1 = ign_respark_dwell;
        CC1 = sVar5 + sVar1;
        uVar2 = CCM0;
        CCM0 = uVar2 & 0xff0f | 0xd0;
        sVar5 = CC1;
        sVar1 = T1;
        if (sVar5 == sVar1 || sVar5 - sVar1 < 0) {
          uVar2 = P2;
          P2 = uVar2 & 0xfffd;
          uVar2 = CC1IC;
          CC1IC = uVar2 | 0x80;
        }
      }
      goto LAB_115380;
    }
  }
  uVar2 = P2;
  P2 = uVar2 & 0xfffd;
  uVar2 = ign_coil_a_flags;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xfffd;
  }
  else {
    uVar3 = ign_coil_dwell_flags;
    uVar2 = ign_coil_dwell_flags;
    uVar4 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar4 & 0xfffd | ((uVar2 & 2) >> 1 ^ 1) << 1;
  }
  uVar2 = ign_coil_dwell_flags;
  if ((uVar2 & 2) == 0) {
    CC1 = 0x5a;
  }
  else {
    CC1 = 0x1e;
  }
  uVar2 = CCM0;
  CCM0 = uVar2 & 0xff0f | 0x60;
LAB_115380:
  out_ign_a_state_exit();
  return;
}



//////// out_ign_a_dwell_reanchor @ 115382  size 122
// callers: 

/* [med/b07] coil A state: re-anchor dwell on next T0 tooth when dwell window needs more teeth, else
   force CC1 IR */

void out_ign_a_dwell_reanchor(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  undefined1 *puVar4;
  byte bVar5;
  ushort uVar6;
  short in_r3;
  
  uVar1 = CC1;
  uVar6 = ign_coil_a_anchor_tooth;
  bVar5 = (char)uVar1 - (char)uVar6;
  if (uVar1 < uVar6) {
    bVar5 = bVar5 + 0x78;
  }
  sVar3 = CC15;
  sVar2 = crank_tooth_time_prev;
  uVar6 = sVar3 - sVar2;
  sVar2 = CC15;
  if ((sVar3 == sVar2) && (0x1d < uVar6)) {
    crank_tooth_period = uVar6;
  }
  else {
    uVar6 = crank_tooth_period;
  }
  uVar1 = ign_dwell_time;
  uVar6 = (ushort)(((uint)uVar1 * 0x100 & 0xffff | (uint)(uVar1 >> 8) << 0x10) / (uint)uVar6);
  if (0x1dff < uVar6) {
    uVar6 = 0x1e00;
  }
  if (bVar5 < (byte)((in_r3 + 0x2100) - uVar6 >> 8)) {
    sVar2 = CC1;
    puVar4 = (undefined1 *)(sVar2 + 1);
    if (0x78 < (byte)puVar4) {
      puVar4 = (undefined1 *)(ushort)(byte)((byte)puVar4 + 0x88);
    }
    CC1 = (ushort)puVar4 & 0xff;
    uVar6 = CCM0;
    CCM0 = uVar6 & 0xff0f | 0x60;
  }
  else {
    uVar6 = CC1IC;
    CC1IC = uVar6 | 0x80;
  }
  out_ign_a_state_exit();
  return;
}



//////// out_ign_a_state_exit @ 1153fc  size 8
// callers: 115382 1150da 115212 11527a 1152fa 114ffa

/* [high/b07] coil A state-machine epilogue: pop MDL/MDH/MDC, jmpr to shared CC1 ISR exit 0x11542c
    */

void out_ign_a_state_exit(undefined2 unaff_00000006)

{
  undefined2 uVar1;
  
  PSW = unaff_00000006;
  uVar1 = PSW;
  uVar1 = PSW;
  uVar1 = PSW;
  return;
}



//////// out_ign_a_test_pulse @ 115404  size 46
// callers: 114e86

/* [med/crank_isr] coil A actuator-test 3.5 ms pulse */

void out_ign_a_test_pulse(undefined2 unaff_00000000)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  
  uVar1 = ign_coil_dwell_flags;
  if ((uVar1 & 0x200) == 0) {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 | 0x200;
    __atomic(2);
    uVar1 = P2;
    P2 = uVar1 | 2;
    uVar2 = T1;
    CC1 = uVar2;
    uVar2 = CC1;
    ign_coil_a_dwell_start = uVar2;
    sVar3 = CC1;
    CC1 = sVar3 + 0x36b;
    uVar1 = CCM0;
    CCM0 = uVar1 & 0xff0f | 0xd0;
    uVar2 = CC1;
    ign_coil_a_spark_time = uVar2;
  }
  else {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 & 0xfdff;
    CC1 = 2;
    uVar1 = CC1IC;
    CC1IC = uVar1 & 0xffbf;
  }
  PSW = unaff_00000000;
  uVar2 = PSW;
  uVar2 = PSW;
  uVar2 = PSW;
  return;
}



//////// isr_cc2_ign_coil_b @ 115432  size 212
// callers: 

/* [high/crank_isr] CC2/P2.2 ignition coil B (cyl 2/3) dwell/spark state machine */

void isr_cc2_ign_coil_b(void)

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



//////// out_ign_b_dwell_start @ 1155a6  size 224
// callers: 

/* [high/b07] coil B state 0 (CC2/P2.2): compute spark pos + dwell F942, schedule dwell start,
   analog of out_ign_a_dwell_start */

void out_ign_b_dwell_start(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  undefined1 *puVar6;
  byte bVar7;
  undefined2 in_r3;
  ushort uVar8;
  short sVar9;
  ushort uVar10;
  
  uVar2 = CC2;
  uVar10 = Ram00f93e;
  bVar7 = (char)uVar2 - (char)uVar10;
  if (uVar2 < uVar10) {
    bVar7 = bVar7 + 0x78;
  }
  sVar4 = CC15;
  sVar9 = crank_tooth_time_prev;
  uVar10 = sVar4 - sVar9;
  sVar9 = CC15;
  if ((sVar4 == sVar9) && (0x1d < uVar10)) {
    crank_tooth_period = uVar10;
  }
  else {
    uVar10 = crank_tooth_period;
  }
  bVar1 = (char)((ushort)in_r3 >> 8) + 0x21;
  puVar6 = (undefined1 *)CONCAT11(bVar1 - bVar7,(char)in_r3);
  if (bVar1 < bVar7) {
    puVar6 = (undefined1 *)0x0;
  }
  if (0x1e < (byte)((ushort)puVar6 >> 8)) {
    puVar6 = (undefined1 *)CONCAT11(0x1f,(char)puVar6);
  }
  uVar2 = (ushort)((ZEXT24(puVar6) * (uint)uVar10) / 0x100);
  uVar8 = (ushort)(((uint)uVar10 * 0x1e00) / 0x100);
  uVar3 = ign_dwell_time;
  if (uVar3 <= uVar8) {
    uVar8 = ign_dwell_time;
  }
  ign_dwell_b_used = uVar8;
  sVar9 = uVar2 - uVar8;
  if (uVar8 <= uVar2) {
    sVar4 = CC15;
    CC2 = sVar9 + sVar4;
    uVar2 = CCM0;
    CCM0 = uVar2 & 0xf0ff | 0xd00;
    sVar9 = CC2;
    sVar4 = T1;
    sVar9 = sVar9 - sVar4;
    if (0 < sVar9) {
      uVar5 = ign_coil_b_adv16;
      ign_coil_b_spark_pos = uVar5;
      goto LAB_11567a;
    }
  }
  __atomic(2);
  uVar2 = P2;
  P2 = uVar2 | 4;
  uVar5 = T1;
  CC2 = uVar5;
  uVar2 = CC2IC;
  CC2IC = uVar2 | 0x80;
  sVar4 = ign_coil_b_adv16;
  uVar10 = (short)(((uint)(ushort)-sVar9 * 0x100 & 0xffff | (uint)((ushort)-sVar9 >> 8) << 0x10) /
                  (uint)uVar10) + sVar4;
  if (uVar10 < 0xff1) {
    ign_coil_b_spark_pos = uVar10 & 0xff0;
  }
  else {
    ign_coil_b_spark_pos = 0xff0;
  }
LAB_11567a:
  uVar5 = CC2;
  DAT_00f946 = uVar5;
  uVar5 = CC2;
  ign_coilb_test_time = uVar5;
  os_isr_restore_psw();
  return;
}



//////// out_ign_b_spark_sched @ 115686  size 312
// callers: 

/* WARNING: Removing unreachable block (ram,0x1156c2) */
/* [high/b07] coil B state 1: arm CC8/CC9 max-dwell guard at dwell start + F942*1.25,
   re-anchor/schedule spark, analog of out_ign_a_spark_sched */

void out_ign_b_spark_sched(void)

{
  short sVar1;
  undefined2 uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  short sVar7;
  byte bVar10;
  undefined1 *puVar8;
  undefined1 *puVar9;
  byte bVar11;
  ushort uVar12;
  
  sVar6 = CC15;
  sVar1 = crank_tooth_time_prev;
  uVar12 = sVar6 - sVar1;
  sVar1 = CC15;
  if ((sVar6 == sVar1) && (0x1d < uVar12)) {
    crank_tooth_period = uVar12;
  }
  else {
    uVar12 = crank_tooth_period;
  }
  uVar4 = ign_dwell_b_used;
  sVar1 = CC2;
  sVar1 = (short)(((uint)uVar4 * 0x100 & 0xffff | (uint)(uVar4 >> 8) << 0x10) / 0xcc) + sVar1;
  uVar4 = ign_coil_dwell_flags;
  if ((uVar4 & 4) == 0) {
    uVar4 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar4 | 0x40;
    CC8 = sVar1;
    uVar4 = CCM2;
    CCM2 = uVar4 & 0xfff0 | 0xe;
  }
  else {
    uVar4 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar4 & 0xffbf;
    CC9 = sVar1;
    uVar4 = CCM2;
    CCM2 = uVar4 & 0xff0f | 0xe0;
  }
  uVar4 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar4 | 0x10;
  uVar4 = P2;
  P2 = uVar4 | 4;
  uVar2 = ign_coil_b_spark_pos;
  uVar5 = T0;
  uVar4 = Ram00f93e;
  bVar11 = (char)uVar5 - (char)uVar4;
  if (uVar5 < uVar4) {
    bVar11 = bVar11 + 0x78;
  }
  if (bVar11 < 0x20) {
    cVar3 = ign_coil_b_anchor_tooth;
    puVar9 = (undefined1 *)((ushort)(byte)(cVar3 + 0x20U) << 8);
    if (cVar3 != 'X' && 0x77 < (byte)(cVar3 + 0x20U)) {
      puVar9 = (undefined1 *)((ushort)(byte)(cVar3 + 0xa8) << 8);
    }
    CC2 = (ushort)puVar9 >> 8;
    uVar4 = CCM0;
    CCM0 = uVar4 & 0xf0ff | 0x600;
    uVar5 = CC2;
    uVar4 = T0;
    if (uVar4 < uVar5) {
      if (uVar5 - uVar4 < 0x3c) goto LAB_1157ba;
    }
    else if ((short)(uVar5 - uVar4) < -0x3c) goto LAB_1157ba;
    uVar4 = CC2IC;
    CC2IC = uVar4 | 0x80;
  }
  else {
    bVar10 = (byte)((ushort)uVar2 >> 8);
    if ((byte)(bVar11 - 0x20) < bVar10) {
      cVar3 = ign_coil_b_anchor_tooth;
      bVar11 = bVar10 + 0x20 + cVar3;
      puVar8 = (undefined1 *)((ushort)bVar11 << 8);
      if (0x78 < bVar11) {
        puVar8 = (undefined1 *)((ushort)(byte)(bVar11 + 0x88) << 8);
      }
      CC2 = (ushort)puVar8 >> 8;
      uVar4 = CCM0;
      CCM0 = uVar4 & 0xf0ff | 0x600;
      uVar5 = CC2;
      uVar4 = T0;
      if (uVar4 < uVar5) {
        if (uVar5 - uVar4 < 0x3c) goto LAB_1157ba;
      }
      else if ((short)(uVar5 - uVar4) < -0x3c) goto LAB_1157ba;
      uVar4 = CC2IC;
      CC2IC = uVar4 | 0x80;
    }
    else {
      sVar6 = CC2;
      sVar7 = CC2;
      sVar1 = ign_dwell_b_used;
      CC2 = sVar7 + sVar1;
      uVar4 = CCM0;
      CCM0 = uVar4 & 0xf0ff | 0xd00;
      sVar1 = T1;
      sVar7 = CC2;
      if ((ushort)(sVar7 - sVar6) <= (ushort)(sVar1 - sVar6)) {
        __atomic(2);
        uVar4 = P2;
        P2 = uVar4 & 0xfffb;
        uVar2 = T1;
        CC2 = uVar2;
        uVar4 = CC2IC;
        CC2IC = uVar4 | 0x80;
      }
      uVar2 = CC2;
      ign_coil_b_spark_time = uVar2;
    }
  }
LAB_1157ba:
  os_isr_restore_psw(uVar12);
  return;
}



//////// out_ign_b_spark_anchor @ 1157be  size 104
// callers: 

/* [med/b07] coil B spark state: re-anchor spark compare on a T0 tooth (anchor+0x20+F93C), CC2 T0
   mode 2 */

void out_ign_b_spark_anchor(void)

{
  byte bVar1;
  undefined2 uVar2;
  char cVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  
  sVar7 = CC15;
  sVar4 = crank_tooth_time_prev;
  uVar8 = sVar7 - sVar4;
  sVar4 = CC15;
  if ((sVar7 == sVar4) && (0x1d < uVar8)) {
    crank_tooth_period = uVar8;
  }
  else {
    uVar8 = crank_tooth_period;
  }
  uVar2 = ign_coil_b_spark_pos;
  cVar3 = ign_coil_b_anchor_tooth;
  bVar1 = (char)((ushort)uVar2 >> 8) + ' ' + cVar3;
  if (0x78 < bVar1) {
    bVar1 = bVar1 + 0x88;
  }
  CC2 = (ushort)bVar1;
  uVar5 = CCM0;
  CCM0 = uVar5 & 0xf0ff | 0x600;
  uVar6 = CC2;
  uVar5 = T0;
  if (uVar5 < uVar6) {
    if (uVar6 - uVar5 < 0x3c) goto LAB_115822;
  }
  else if ((short)(uVar6 - uVar5) < -0x3c) goto LAB_115822;
  uVar5 = CC2IC;
  CC2IC = uVar5 | 0x80;
LAB_115822:
  os_isr_restore_psw(uVar8);
  return;
}



//////// ign_coilb_spark_isr_state @ 115826  size 128
// callers: 

/* [med/b08] CC2 ISR state: compute coil-B spark time from fire angle x tooth period, arm CC2
   compare, fire if already past */

void ign_coilb_spark_isr_state(void)

{
  byte bVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  undefined1 *puVar6;
  byte bVar7;
  ushort uVar8;
  
  uVar4 = CC2;
  uVar8 = Ram00f93e;
  bVar7 = (char)uVar4 - (char)uVar8;
  if (uVar4 < uVar8) {
    bVar7 = bVar7 + 0x78;
  }
  sVar5 = CC15;
  sVar3 = crank_tooth_time_prev;
  uVar8 = sVar5 - sVar3;
  sVar3 = CC15;
  if ((sVar5 == sVar3) && (0x1d < uVar8)) {
    crank_tooth_period = uVar8;
  }
  else {
    uVar8 = crank_tooth_period;
  }
  uVar2 = ign_coil_b_spark_pos;
  bVar1 = (char)((ushort)uVar2 >> 8) + 0x21;
  puVar6 = (undefined1 *)CONCAT11(bVar1 - bVar7,(char)uVar2);
  if (bVar1 < bVar7) {
    puVar6 = (undefined1 *)0x0;
  }
  sVar3 = CC15;
  CC2 = (short)((ZEXT24(puVar6) * (uint)uVar8) / 0x100) + sVar3;
  uVar8 = CCM0;
  CCM0 = uVar8 & 0xf0ff | 0xd00;
  sVar5 = CC2;
  sVar3 = T1;
  if (sVar5 == sVar3 || sVar5 - sVar3 < 0) {
    __atomic(2);
    uVar8 = P2;
    P2 = uVar8 & 0xfffb;
    uVar2 = T1;
    CC2 = uVar2;
    uVar8 = CC2IC;
    CC2IC = uVar8 | 0x80;
  }
  uVar2 = CC2;
  ign_coil_b_spark_time = uVar2;
  os_isr_restore_psw();
  return;
}



//////// ign_coilb_dwell_isr_state @ 1158a6  size 136
// callers: 

/* [med/b08] CC2 ISR state: coil-B dwell/spark sequencing around reference tooth, drives P2.2,
   reloads CC2 */

void ign_coilb_dwell_isr_state(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  
  uVar2 = ign_coil_dwell_flags;
  if ((uVar2 & 0x40) == 0) {
    uVar2 = CCM2;
    CCM2 = uVar2 & 0xff0f;
  }
  else {
    uVar2 = CCM2;
    CCM2 = uVar2 & 0xfff0;
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xffbf;
  }
  uVar2 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar2 & 0xffef;
  uVar2 = ign_coil_a_flags;
  if ((uVar2 & 0x40) != 0) {
    uVar4 = T0;
    uVar2 = ign_coil_b_ref_tooth;
    if (uVar4 < uVar2) {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 | 0x80;
      uVar2 = P2;
      if ((uVar2 & 4) == 0) {
        sVar1 = ign_respark_delay;
        sVar5 = T1;
        CC2 = sVar1 + sVar5;
        uVar2 = CCM0;
        CCM0 = uVar2 & 0xf0ff | 0xd00;
        sVar5 = CC2;
        sVar1 = T1;
        if (sVar5 == sVar1 || sVar5 - sVar1 < 0) {
          uVar2 = P2;
          P2 = uVar2 | 4;
          uVar2 = CC2IC;
          CC2IC = uVar2 | 0x80;
        }
      }
      else {
        sVar5 = CC2;
        sVar1 = ign_respark_dwell;
        CC2 = sVar5 + sVar1;
        uVar2 = CCM0;
        CCM0 = uVar2 & 0xf0ff | 0xd00;
        sVar5 = CC2;
        sVar1 = T1;
        if (sVar5 == sVar1 || sVar5 - sVar1 < 0) {
          uVar2 = P2;
          P2 = uVar2 & 0xfffb;
          uVar2 = CC2IC;
          CC2IC = uVar2 | 0x80;
        }
      }
      goto LAB_11592c;
    }
  }
  uVar2 = P2;
  P2 = uVar2 & 0xfffb;
  uVar2 = ign_coil_a_flags;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar2 & 0xffdf;
  }
  else {
    uVar3 = ign_coil_dwell_flags;
    uVar2 = ign_coil_dwell_flags;
    uVar4 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar4 & 0xffdf | ((uVar2 & 0x20) >> 5 ^ 1) << 5;
  }
  uVar2 = ign_coil_dwell_flags;
  if ((uVar2 & 0x20) == 0) {
    CC2 = 0x78;
  }
  else {
    CC2 = 0x3c;
  }
  uVar2 = CCM0;
  CCM0 = uVar2 & 0xf0ff | 0x600;
LAB_11592c:
  os_isr_restore_psw();
  return;
}



//////// ign_coilb_dwell_start_isr_state @ 11592e  size 122
// callers: 

/* [med/b08] CC2 ISR state: compute coil-B dwell-start angle (dwell/period) and arm CC2, else
   trigger spark */

void ign_coilb_dwell_start_isr_state(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  undefined1 *puVar4;
  byte bVar5;
  ushort uVar6;
  short in_r3;
  
  uVar1 = CC2;
  uVar6 = Ram00f93e;
  bVar5 = (char)uVar1 - (char)uVar6;
  if (uVar1 < uVar6) {
    bVar5 = bVar5 + 0x78;
  }
  sVar3 = CC15;
  sVar2 = crank_tooth_time_prev;
  uVar6 = sVar3 - sVar2;
  sVar2 = CC15;
  if ((sVar3 == sVar2) && (0x1d < uVar6)) {
    crank_tooth_period = uVar6;
  }
  else {
    uVar6 = crank_tooth_period;
  }
  uVar1 = ign_dwell_time;
  uVar6 = (ushort)(((uint)uVar1 * 0x100 & 0xffff | (uint)(uVar1 >> 8) << 0x10) / (uint)uVar6);
  if (0x1dff < uVar6) {
    uVar6 = 0x1e00;
  }
  if (bVar5 < (byte)((in_r3 + 0x2100) - uVar6 >> 8)) {
    sVar2 = CC2;
    puVar4 = (undefined1 *)(sVar2 + 1);
    if (0x78 < (byte)puVar4) {
      puVar4 = (undefined1 *)(ushort)(byte)((byte)puVar4 + 0x88);
    }
    CC2 = (ushort)puVar4 & 0xff;
    uVar6 = CCM0;
    CCM0 = uVar6 & 0xf0ff | 0x600;
  }
  else {
    uVar6 = CC2IC;
    CC2IC = uVar6 | 0x80;
  }
  os_isr_restore_psw();
  return;
}



//////// os_isr_restore_psw @ 1159a8  size 8
// callers: 1157be 115826 115686 1158a6 1155a6 11592e

/* [high/b08] ISR epilogue: restore PSW from saved r6 and read PSW x3 to flush pipeline before RETI
    */

void os_isr_restore_psw(undefined2 unaff_00000006)

{
  undefined2 uVar1;
  
  PSW = unaff_00000006;
  uVar1 = PSW;
  uVar1 = PSW;
  uVar1 = PSW;
  return;
}



//////// out_ign_b_test_pulse @ 1159b0  size 46
// callers: 115432

/* [med/b08] coil B actuator-test pulse (keep) */

void out_ign_b_test_pulse(undefined2 unaff_00000000)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  
  uVar1 = ign_coil_dwell_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 | 0x4000;
    __atomic(2);
    uVar1 = P2;
    P2 = uVar1 | 4;
    uVar2 = T1;
    CC2 = uVar2;
    uVar2 = CC2;
    ign_coilb_test_time = uVar2;
    sVar3 = CC2;
    CC2 = sVar3 + 0x36b;
    uVar1 = CCM0;
    CCM0 = uVar1 & 0xf0ff | 0xd00;
    uVar2 = CC2;
    ign_coil_b_spark_time = uVar2;
  }
  else {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 & 0xbfff;
    CC2 = 0x20;
    uVar1 = CC2IC;
    CC2IC = uVar1 & 0xffbf;
  }
  PSW = unaff_00000000;
  uVar2 = PSW;
  uVar2 = PSW;
  uVar2 = PSW;
  return;
}



//////// isr_trap7e_ign_sync_init @ 1159de  size 146
// callers: 

/* [med/b08] trap 0x7E: put CC1/CC2 in angle mode, phase-adjust by 60 teeth, arm CC8/CC9 guards
   (keep) */

void isr_trap7e_ign_sync_init(void)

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



//////// isr_cc8_dwell_limit @ 115a70  size 84
// callers: 

/* [high/b08] CC8 max-dwell guard: forced spark on coil A/B when dwell overruns (keep) */

void isr_cc8_dwell_limit(void)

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



//////// isr_cc9_dwell_limit @ 115ac4  size 84
// callers: 

/* [med/b08] CC9 second max-dwell guard: forced spark on coil A/B (keep) */

void isr_cc9_dwell_limit(void)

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



//////// isr_ign_coil_adc_diag @ 115b18  size 1164
// callers: 

/* WARNING: Removing unreachable block (ram,0x115e96) */
/* WARNING: Removing unreachable block (ram,0x115ea4) */
/* WARNING: Removing unreachable block (ram,0x115c4e) */
/* WARNING: Removing unreachable block (ram,0x115ba8) */
/* WARNING: Removing unreachable block (ram,0x115c68) */
/* WARNING: Removing unreachable block (ram,0x115c76) */
/* WARNING: Removing unreachable block (ram,0x115dd6) */
/* WARNING: Removing unreachable block (ram,0x115e7c) */
/* [med/q_io] trap ISR sampling ADC ch3 (0xF992) coil primary/flyback feedback around P2.1/P2.2 coil
   edges -> 0xF954/0xF956/0xF958 */

void isr_ign_coil_adc_diag(void)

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



//////// hw_ssc_tx_isr @ 115fa4  size 62
// callers: 

/* [med/b08] SSC transmit interrupt: pick highest-priority pending SPI request (0xFDAE), dispatch
   its handler from table 0x114636 */

void hw_ssc_tx_isr(void)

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



//////// hw_ssc_tx_cont_isr @ 115fe2  size 28
// callers: 

/* [low/b08] SSC transmit interrupt continuation: call in-progress transfer handler (ptr in r1),
   re-trigger or clear busy */

void hw_ssc_tx_cont_isr(void)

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



//////// hw_ssc_err_isr @ 115ffe  size 36
// callers: 

/* [med/b08] SSC error interrupt: clear SSCCON receive/phase error bits, call device handler from
   table 0x114646, retrigger tx */

void hw_ssc_err_isr(void)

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



//////// isr_stub_spin_a @ 116022  size 2
// callers: 

/* [low/b08] unused interrupt/trap stub: endless self-jump (jmpr $) placeholder until watchdog reset
    */

void isr_stub_spin_a(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_stub_ret_a @ 116024  size 2
// callers: 

/* [low/b08] do-nothing interrupt stub: bare RET/RETI */

void isr_stub_ret_a(void)

{
  return;
}



//////// isr_stub_spin_b @ 116026  size 2
// callers: 

/* [low/b08] unused interrupt/trap stub: endless self-jump placeholder */

void isr_stub_spin_b(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_stub_ret_b @ 116028  size 2
// callers: 

/* [low/b08] do-nothing interrupt stub: bare RET */

void isr_stub_ret_b(void)

{
  return;
}



//////// isr_stub_spin_c @ 11602a  size 2
// callers: 

/* [low/b08] unused interrupt/trap stub: endless self-jump placeholder */

void isr_stub_spin_c(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



//////// isr_stub_ret_c @ 11602c  size 2
// callers: 

/* [low/b08] do-nothing interrupt stub: bare RET */

void isr_stub_ret_c(void)

{
  return;
}



//////// hw_ssc_xfer_start_p62 @ 11602e  size 52
// callers: 

/* [low/b08] start SSC block transfer for P6.2 device: own register bank, reconfigure SSC (baud
   0xF), set busy, load first byte of buffer 0xF740 into SSCTB */

void hw_ssc_xfer_start_p62(void)

{
  ushort uVar1;
  
  uVar1 = SSCEIC;
  SSCEIC = uVar1 & 0xffbf;
  uVar1 = SSCCON;
  SSCCON = uVar1 & 0x7fff;
  SSCBR = 0xf;
  uVar1 = SSCCON;
  SSCCON = uVar1 & 0xff80 | 7;
  uVar1 = SSCCON;
  SSCCON = uVar1 & 0xf0ff | 0xf000;
  uVar1 = SSCCON;
  SSCCON = uVar1 | 0x8000;
  uVar1 = SSCEIC;
  SSCEIC = uVar1 | 0x40;
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 | 0x4000;
  uVar1 = P6;
  P6 = uVar1 & 0xfffb;
  SSCTB = DAT_10b740;
  return;
}



//////// hw_ssc_p62_rx_cb @ 116062  size 60
// callers: 

/* [low/b08] SSC rx callback for P6.2 device: store SSCRB into buffer 0xF740.., toggle CS P6.2, send
   next byte or finish and raise CC22 */

void hw_ssc_p62_rx_cb(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  short in_r1;
  ushort in_r2;
  
  uVar2 = P6;
  P6 = uVar2 | 4;
  uVar1 = SSCRB;
  *(undefined1 *)((uint3)(in_r2 & 0x3fff) + 0x108000) = uVar1;
  bVar3 = out_spi_frame_len;
  if (in_r2 + 1 == bVar3 - 0x8cd) {
    uVar2 = ssc_req_mask;
    ssc_req_mask = uVar2 & 0xefff;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 & 0xbfff;
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x400) != 0) {
      uVar2 = CC22IC;
      CC22IC = uVar2 & 0xff3f | 0xc0;
    }
  }
  else {
    uVar2 = P6;
    P6 = uVar2 & 0xfffb;
    SSCTB = *(undefined1 *)((uint3)(in_r1 + 1U & 0x3fff) + 0x108000);
  }
  return;
}



//////// hw_ssc_p62_abort_cb @ 11609e  size 16
// callers: 

/* [low/b08] SSC abort/finish callback for P6.2 device: set then clear request bit, release CS P6.2,
   clear busy */

void hw_ssc_p62_abort_cb(void)

{
  ushort uVar1;
  
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x10;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xefff;
  uVar1 = P6;
  P6 = uVar1 | 4;
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 & 0xbfff;
  return;
}



//////// knk_ssc_send_frame @ 1160ae  size 52
// callers: 

/* [high/b08] SSC transfer of F727..F72B to knock chip, CS P6.3 (keep) */

void knk_ssc_send_frame(void)

{
  ushort uVar1;
  byte *pbVar2;
  byte abStack_8d9 [2263];
  
  pbVar2 = abStack_8d9 + 0x8d7;
  uVar1 = ssc_state_flags;
  if ((uVar1 & 2) != 0) {
    uVar1 = ssc_state_flags;
    ssc_state_flags = uVar1 & 0xfffd;
    pbVar2 = (undefined1 *)0xf727;
    uVar1 = SSCEIC;
    SSCEIC = uVar1 & 0xffbf;
    uVar1 = SSCCON;
    SSCCON = uVar1 & 0x7fff;
    SSCBR = 0xf;
    uVar1 = SSCCON;
    SSCCON = uVar1 & 0xff80 | 0x17;
    uVar1 = SSCCON;
    SSCCON = uVar1 & 0xf0ff | 0xf000;
    uVar1 = SSCCON;
    SSCCON = uVar1 | 0x8000;
    uVar1 = SSCEIC;
    SSCEIC = uVar1 | 0x40;
  }
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 | 0x4000;
  uVar1 = P6;
  P6 = uVar1 & 0xfff7;
  Ram00f0b0 = (ushort)*pbVar2;
  return;
}



//////// knk_ssc_verify_cb @ 1160e2  size 38
// callers: 

/* [low/b08] SSC rx callback (knock chip P6.3): compare echoed SSCRB to expected, set retry bit on
   mismatch or end at frame end, release CS P6.3 */

void knk_ssc_verify_cb(undefined1 param_1)

{
  char cVar1;
  ushort uVar2;
  char in_RL1;
  undefined1 uStack0000;
  
  cVar1 = SSCRB;
  if (cVar1 == in_RL1) {
    if (&param_1 == (undefined1 *)0xf72d) {
      uVar2 = ssc_req_mask;
      ssc_req_mask = uVar2 & 0xbfff;
    }
  }
  else {
    uVar2 = ssc_req_mask;
    ssc_req_mask = uVar2 | 0x40;
    uVar2 = ssc_req_mask;
    ssc_req_mask = uVar2 & 0xbfff;
  }
  uVar2 = P6;
  P6 = uVar2 | 8;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xbfff;
  return;
}



//////// knk_ssc_retry_cb @ 116108  size 10
// callers: 

/* [low/b08] SSC callback (knock chip P6.3): request retry (set 0xFDAE bit6), release CS P6.3, clear
   busy */

void knk_ssc_retry_cb(void)

{
  ushort uVar1;
  
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x40;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xbfff;
  uVar1 = P6;
  P6 = uVar1 | 8;
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 & 0xbfff;
  return;
}



//////// hw_ssc_p65_start_cb @ 116112  size 34
// callers: 

/* [low/b08] SSC start callback for P6.5 device: reconfigure SSC (mode 7, baud 0xF), assert CS P6.5,
   transmit byte 0xF6F5 */

void hw_ssc_p65_start_cb(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = SSCEIC;
  SSCEIC = uVar2 & 0xffbf;
  uVar2 = SSCCON;
  SSCCON = uVar2 & 0x7fff;
  SSCBR = 0xf;
  uVar2 = SSCCON;
  SSCCON = uVar2 & 0xff80 | 7;
  uVar2 = SSCCON;
  SSCCON = uVar2 & 0xf0ff | 0xf000;
  uVar2 = SSCCON;
  SSCCON = uVar2 | 0x8000;
  uVar2 = SSCEIC;
  SSCEIC = uVar2 | 0x40;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 | 0x4000;
  uVar2 = P6;
  P6 = uVar2 & 0xffdf;
  uVar1 = ssc_p65_tx;
  SSCTB = uVar1;
  return;
}



//////// hw_ssc_p65_rx_cb @ 116134  size 14
// callers: 

/* [low/b08] SSC rx callback for P6.5 device: store SSCRB into 0xF6F4, clear request, release CS
   P6.5, clear busy */

void hw_ssc_p65_rx_cb(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = SSCRB;
  ssc_p65_rx = uVar1;
  uVar2 = ssc_req_mask;
  ssc_req_mask = uVar2 & 0xdfff;
  uVar2 = P6;
  P6 = uVar2 | 0x20;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xbfff;
  return;
}



//////// hw_ssc_p65_retry_cb @ 116142  size 10
// callers: 

/* [low/b08] SSC retry callback for P6.5 device: re-set request bit, release CS P6.5, clear busy */

void hw_ssc_p65_retry_cb(void)

{
  ushort uVar1;
  
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x20;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xdfff;
  uVar1 = P6;
  P6 = uVar1 | 0x20;
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 & 0xbfff;
  return;
}



//////// isr_cc26_tick_1ms @ 11614c  size 612
// callers: 

/* [high/b08] CC26 1 ms tick: reload CC26, inc ms counter, arm crank/stepper/timer HW on sync-arm,
   K-line byte pacing, /4 to 4 ms OS tick, 10 ms task8 (keep) */

void isr_cc26_tick_1ms(void)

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



//////// isr_t1_overflow @ 1163b0  size 6
// callers: 

/* [high/b08] T1 overflow counter 0xF8D4 (keep) */

void isr_t1_overflow(void)

{
  short sVar1;
  
  sVar1 = crank_t1_ovf;
  crank_t1_ovf = sVar1 + 1;
  return;
}



//////// isr_t8_overflow @ 1163b6  size 6
// callers: 

/* [high/b08] T8 overflow counter 0xF8D6 (keep) */

void isr_t8_overflow(void)

{
  short sVar1;
  
  sVar1 = crank_t8_ovf;
  crank_t8_ovf = sVar1 + 1;
  return;
}



//////// isr_cc28_dash_output @ 1163bc  size 304
// callers: 

/* [med/b08] CC28/P7.4 dashboard output: pulse-train or square-wave/PWM gauge drive, period/high
   from 0xFA06/0xFA08 (keep) */

void isr_cc28_dash_output(void)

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



//////// isr_cc0_knock_window @ 1164ec  size 806
// callers: 

/* [med/b08] CC0/P2.0 knock integration window per 180 deg, advances window tooth/cyl, sends knock
   IC SPI config (keep) */

void isr_cc0_knock_window(void)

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



//////// isr_trap63_knock_init @ 116812  size 88
// callers: 

/* [med/b08] trap 0x63: initialise knock window (tooth/cyl) at sync and arm CC0 (keep) */

void isr_trap63_knock_init(void)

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



//////// isr_cc6_speed_capture @ 11686a  size 192
// callers: 

/* [med/b08] CC6/P2.6 vehicle-speed: 8-edge period 0xF8B2 vs engine ref 0xF8B4 (keep) */

void isr_cc6_speed_capture(void)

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



//////// os_trap48_cc19_init @ 11692a  size 98
// callers: 

/* [low/b08] trap 0x48: rebuild stepper phase indices (0xE786..0xE790), call 0x119E90, arm CC19
   (keep) */

void os_trap48_cc19_init(void)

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



//////// idle_stepper_isr_cc19 @ 11698c  size 734
// callers: 

/* [high/b08] stepper step ISR, position E786 (0..204), phase table prog 0x44F0 via SSC (keep) */

undefined1 idle_stepper_isr_cc19(void)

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



//////// isr_cc4_freq_capture @ 116c6a  size 58
// callers: 

/* [med/b08] CC4/P2.4 period capture into ring 0xF89E, period 0xF8AE, 8-entry ring via PEC5 (keep)
    */

void isr_cc4_freq_capture(void)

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



//////// isr_cc30_freq_capture @ 116ca4  size 58
// callers: 

/* [med/b08] CC30/P7.6 frequency capture, variant of CC4 (keep) */

void isr_cc30_freq_capture(void)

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



//////// isr_cc20_freq_capture @ 116cde  size 58
// callers: 

/* [med/b08] CC20/P8.4 frequency capture, variant of CC4 (keep) */

void isr_cc20_freq_capture(void)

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



//////// immo_line_sample_isr @ 116d18  size 42
// callers: 

/* [high/b08] CC27 ISR: sample immo line P2.10 into shift register 0xF89C, self-reload, activate
   task bit10 (keep) */

void immo_line_sample_isr(void)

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



//////// os_trap60_cc22_seq_start @ 116d42  size 30
// callers: 

/* [med/b09] trap 0x60: select bank 0xFAE0 (r0=0x464E), arm CC22 compare for output-diag sequencer
    */

void os_trap60_cc22_seq_start(void)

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



//////// os_trap62_spi_diag_debounce @ 116d60  size 290
// callers: 

/* [low/b09] trap 0x62: debounce SPI smart-driver status bits 0xF8E0->0xF8E2 (reload 0x178) */

void os_trap62_spi_diag_debounce(void)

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



//////// isr_cc22_out_sequencer @ 116e82  size 70
// callers: 

/* [low/b09] CC22 compare ISR: calls current step via CP pointer, finalises pass + raises task bit 0
    */

void isr_cc22_out_sequencer(void)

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



//////// out_diag_ch_bit9_check @ 116ec8  size 104
// callers: 

/* [med/b09] output-driver diag check step for FDB4 bit9 (on/off output, maybe O2 heater) */

void out_diag_ch_bit9_check(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = ssc_state_flags;
  if ((((uVar2 & 0x100) != 0) || (uVar2 = out_driver_fault, (uVar2 & 8) != 0)) ||
     (uVar2 = out_diag_state_a, (uVar2 & 4) == 4)) {
    out_diag_ch_bit8_check();
    return;
  }
  uVar2 = out_diag_state_a;
  out_diag_state_a = uVar2 | 4;
  uVar3 = out_driver_image;
  uVar2 = out_diag_state_a;
  out_diag_state_a = uVar2 & 0xfff7 | ((uVar3 & 0x200) >> 9) << 3;
  uVar2 = out_driver_image;
  if ((uVar2 & 0x200) == 0x200) {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = true;
    }
    else {
      uVar2 = out_diag_active;
      bVar1 = (uVar2 & 8) == 0;
    }
  }
  else {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xfffb;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 & 0xfbff;
  }
  else {
    uVar4 = out_driver_image;
    uVar3 = PSW;
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xfdff | ((uVar3 & 2) >> 1 ^ 1) << 9;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 | 0x400;
  }
  out_diag_ret_tramp0();
  return;
}



//////// out_diag_ch_bit9_arm @ 116f30  size 24
// callers: 

/* [high/b09] arm CC22=T8+delay for bit9 diagnostic settle */

void out_diag_ch_bit9_arm(void)

{
  short sVar1;
  ushort uVar2;
  short in_r2;
  
  __atomic(3);
  sVar1 = T8;
  CC22 = in_r2 + sVar1;
  uVar2 = CCM5;
  CCM5 = uVar2 & 0xf8ff | 0x600;
  uVar2 = CC22IC;
  CC22IC = uVar2 | 0x40;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfbff;
  out_diag_ret_tramp0();
  return;
}



//////// out_diag_ch_bit9_spi_send @ 116f48  size 114
// callers: 

/* [high/b09] restore bit9 drive, rebuild SSC frame 0xF740.. and kick SSCTIC */

void out_diag_ch_bit9_spi_send(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = out_driver_image;
  uVar1 = out_diag_state_a;
  uVar3 = out_driver_image;
  out_driver_image = uVar3 & 0xfdff | ((uVar1 & 8) >> 3) << 9;
  uVar1 = out_diag_state_a;
  out_diag_state_a = uVar1 & 0xfffb;
  uVar2 = out_driver_image;
  out_spi_frame_b0 = (byte)uVar2 & 0xf | 0x20;
  uVar1 = out_driver_image;
  out_spi_frame_b1 = (byte)((uVar1 & 0xf0) >> 4) | 0x30;
  uVar2 = out_driver_image;
  out_spi_frame_b2 = (byte)((ushort)uVar2 >> 8) & 0xf | 0x40;
  uVar2 = out_driver_image;
  out_spi_frame_b3 = (byte)((ushort)uVar2 >> 0xc) | 0x50;
  out_spi_frame_b4 = 0xbf;
  out_spi_frame_len = 5;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xffef;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x1000;
  __atomic(2);
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  out_diag_ret_tramp0();
  return;
}



//////// out_diag_ret_pad0 @ 116fba  size 2
// callers: 

/* [high/b09] 2-byte fall-through pad -> return trampoline 0x116FBC */

void out_diag_ret_pad0(void)

{
  return;
}



//////// out_diag_ret_tramp0 @ 116fbc  size 4
// callers: 116ec8 116f48 116f30

/* [high/b09] bit9 steps far-return trampoline (jmpa 0x11778A) */

void out_diag_ret_tramp0(void)

{
  return;
}



//////// out_diag_ch_bit8_check @ 116fc0  size 100
// callers: 116ec8

/* [med/b09] output-driver diag check step for FDB4 bit8 (coolant over-temp warning lamp) */

void out_diag_ch_bit8_check(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = ssc_state_flags;
  if ((((uVar2 & 0x100) != 0) || (uVar2 = out_driver_fault, (uVar2 & 2) != 0)) ||
     (uVar2 = out_diag_state_a, (uVar2 & 0x40) == 0x40)) {
    out_diag_ch_bit10_check();
    return;
  }
  uVar2 = out_diag_state_a;
  out_diag_state_a = uVar2 | 0x40;
  uVar3 = out_driver_image;
  uVar2 = out_diag_state_a;
  out_diag_state_a = uVar2 & 0xff7f | ((uVar3 & 0x100) >> 8) << 7;
  uVar2 = out_driver_image;
  if ((uVar2 & 0x100) == 0x100) {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = true;
    }
    else {
      uVar2 = out_diag_active;
      bVar1 = (uVar2 & 2) == 0;
    }
  }
  else {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xffbf;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 & 0xfbff;
  }
  else {
    uVar4 = out_driver_image;
    uVar3 = PSW;
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xfeff | ((uVar3 & 2) >> 1 ^ 1) << 8;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 | 0x400;
  }
  out_diag_ret_tramp1();
  return;
}



//////// out_diag_ch_bit8_arm @ 117024  size 24
// callers: 

/* [high/b09] arm CC22=T8+delay for bit8 diagnostic settle */

void out_diag_ch_bit8_arm(void)

{
  short sVar1;
  ushort uVar2;
  short in_r2;
  
  __atomic(3);
  sVar1 = T8;
  CC22 = in_r2 + sVar1;
  uVar2 = CCM5;
  CCM5 = uVar2 & 0xf8ff | 0x600;
  uVar2 = CC22IC;
  CC22IC = uVar2 | 0x40;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfbff;
  out_diag_ret_tramp1();
  return;
}



//////// out_diag_ch_bit8_spi_send @ 11703c  size 114
// callers: 

/* [high/b09] restore bit8 drive, rebuild SSC frame and kick SSCTIC */

void out_diag_ch_bit8_spi_send(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = out_driver_image;
  uVar1 = out_diag_state_a;
  uVar3 = out_driver_image;
  out_driver_image = uVar3 & 0xfeff | ((uVar1 & 0x80) >> 7) << 8;
  uVar1 = out_diag_state_a;
  out_diag_state_a = uVar1 & 0xffbf;
  uVar2 = out_driver_image;
  out_spi_frame_b0 = (byte)uVar2 & 0xf | 0x20;
  uVar1 = out_driver_image;
  out_spi_frame_b1 = (byte)((uVar1 & 0xf0) >> 4) | 0x30;
  uVar2 = out_driver_image;
  out_spi_frame_b2 = (byte)((ushort)uVar2 >> 8) & 0xf | 0x40;
  uVar2 = out_driver_image;
  out_spi_frame_b3 = (byte)((ushort)uVar2 >> 0xc) | 0x50;
  out_spi_frame_b4 = 0xbf;
  out_spi_frame_len = 5;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xffef;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x1000;
  __atomic(2);
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  out_diag_ret_tramp1();
  return;
}



//////// out_diag_ret_pad1 @ 1170ae  size 2
// callers: 

/* [high/b09] 2-byte fall-through pad -> return trampoline 0x1170B0 */

void out_diag_ret_pad1(void)

{
  return;
}



//////// out_diag_ret_tramp1 @ 1170b0  size 4
// callers: 11703c 116fc0 117024

/* [high/b09] bit8 steps far-return trampoline (jmpa 0x11778A) */

void out_diag_ret_tramp1(void)

{
  return;
}



//////// out_diag_ch_bit10_check @ 1170b4  size 104
// callers: 116fc0

/* [high/b09] output-driver diag check step for FDB4 bit10 (A/C compressor clutch relay) */

void out_diag_ch_bit10_check(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = ssc_state_flags;
  if ((((uVar2 & 0x100) != 0) || (uVar2 = out_driver_fault, (uVar2 & 0x20) != 0)) ||
     (uVar2 = out_diag_state_b, (uVar2 & 0x40) == 0x40)) {
    out_diag_ch_bit14_check();
    return;
  }
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 | 0x40;
  uVar3 = out_driver_image;
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 & 0xff7f | ((uVar3 & 0x400) >> 10) << 7;
  uVar2 = out_driver_image;
  if ((uVar2 & 0x400) == 0x400) {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = true;
    }
    else {
      uVar2 = out_diag_active;
      bVar1 = (uVar2 & 0x20) == 0;
    }
  }
  else {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xffbf;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 & 0xfbff;
  }
  else {
    uVar4 = out_driver_image;
    uVar3 = PSW;
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xfbff | ((uVar3 & 2) >> 1 ^ 1) << 10;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 | 0x400;
  }
  out_diag_ret_tramp2();
  return;
}



//////// out_diag_ch_bit10_arm @ 11711c  size 24
// callers: 

/* [high/b09] arm CC22=T8+delay for bit10 diagnostic settle */

void out_diag_ch_bit10_arm(void)

{
  short sVar1;
  ushort uVar2;
  short in_r2;
  
  __atomic(3);
  sVar1 = T8;
  CC22 = in_r2 + sVar1;
  uVar2 = CCM5;
  CCM5 = uVar2 & 0xf8ff | 0x600;
  uVar2 = CC22IC;
  CC22IC = uVar2 | 0x40;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfbff;
  out_diag_ret_tramp2();
  return;
}



//////// out_diag_ch_bit10_spi_send @ 117134  size 114
// callers: 

/* [high/b09] restore bit10 drive, rebuild SSC frame and kick SSCTIC */

void out_diag_ch_bit10_spi_send(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = out_driver_image;
  uVar1 = out_diag_state_b;
  uVar3 = out_driver_image;
  out_driver_image = uVar3 & 0xfbff | ((uVar1 & 0x80) >> 7) << 10;
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xffbf;
  uVar2 = out_driver_image;
  out_spi_frame_b0 = (byte)uVar2 & 0xf | 0x20;
  uVar1 = out_driver_image;
  out_spi_frame_b1 = (byte)((uVar1 & 0xf0) >> 4) | 0x30;
  uVar2 = out_driver_image;
  out_spi_frame_b2 = (byte)((ushort)uVar2 >> 8) & 0xf | 0x40;
  uVar2 = out_driver_image;
  out_spi_frame_b3 = (byte)((ushort)uVar2 >> 0xc) | 0x50;
  out_spi_frame_b4 = 0xbf;
  out_spi_frame_len = 5;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xffef;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x1000;
  __atomic(2);
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  out_diag_ret_tramp2();
  return;
}



//////// out_diag_ret_pad2 @ 1171a6  size 2
// callers: 

/* [high/b09] 2-byte fall-through pad -> return trampoline 0x1171A8 */

void out_diag_ret_pad2(void)

{
  return;
}



//////// out_diag_ret_tramp2 @ 1171a8  size 4
// callers: 117134 1170b4 11711c

/* [high/b09] bit10 steps far-return trampoline (jmpa 0x11778A) */

void out_diag_ret_tramp2(void)

{
  return;
}



//////// out_diag_ch_bit14_check @ 1171ac  size 104
// callers: 1170b4

/* [high/b09] output-driver diag check step for FDB4 bit14 (cooling fan high) */

void out_diag_ch_bit14_check(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = ssc_state_flags;
  if ((((uVar2 & 0x100) != 0) || (uVar2 = out_driver_fault, (uVar2 & 0x2000) != 0)) ||
     (uVar2 = out_diag_state_a, (uVar2 & 1) == 1)) {
    out_diag_ch_bit13_check();
    return;
  }
  uVar2 = out_diag_state_a;
  out_diag_state_a = uVar2 | 1;
  uVar3 = out_driver_image;
  uVar2 = out_diag_state_a;
  out_diag_state_a = uVar2 & 0xfffd | ((uVar3 & 0x4000) >> 0xe) << 1;
  uVar2 = out_driver_image;
  if ((uVar2 & 0x4000) == 0x4000) {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = true;
    }
    else {
      uVar2 = out_diag_active;
      bVar1 = (uVar2 & 0x2000) == 0;
    }
  }
  else {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xfffe;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 & 0xfbff;
  }
  else {
    uVar4 = out_driver_image;
    uVar3 = PSW;
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xbfff | ((uVar3 & 2) >> 1 ^ 1) << 0xe;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 | 0x400;
  }
  out_diag_ret_tramp3();
  return;
}



//////// out_diag_ch_bit14_arm @ 117214  size 24
// callers: 

/* [high/b09] arm CC22=T8+delay for bit14 diagnostic settle */

void out_diag_ch_bit14_arm(void)

{
  short sVar1;
  ushort uVar2;
  short in_r2;
  
  __atomic(3);
  sVar1 = T8;
  CC22 = in_r2 + sVar1;
  uVar2 = CCM5;
  CCM5 = uVar2 & 0xf8ff | 0x600;
  uVar2 = CC22IC;
  CC22IC = uVar2 | 0x40;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfbff;
  out_diag_ret_tramp3();
  return;
}



//////// out_diag_ch_bit14_spi_send @ 11722c  size 114
// callers: 

/* [high/b09] restore bit14 drive, rebuild SSC frame and kick SSCTIC */

void out_diag_ch_bit14_spi_send(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = out_driver_image;
  uVar1 = out_diag_state_a;
  uVar3 = out_driver_image;
  out_driver_image = uVar3 & 0xbfff | ((uVar1 & 2) >> 1) << 0xe;
  uVar1 = out_diag_state_a;
  out_diag_state_a = uVar1 & 0xfffe;
  uVar2 = out_driver_image;
  out_spi_frame_b0 = (byte)uVar2 & 0xf | 0x20;
  uVar1 = out_driver_image;
  out_spi_frame_b1 = (byte)((uVar1 & 0xf0) >> 4) | 0x30;
  uVar2 = out_driver_image;
  out_spi_frame_b2 = (byte)((ushort)uVar2 >> 8) & 0xf | 0x40;
  uVar2 = out_driver_image;
  out_spi_frame_b3 = (byte)((ushort)uVar2 >> 0xc) | 0x50;
  out_spi_frame_b4 = 0xbf;
  out_spi_frame_len = 5;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xffef;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x1000;
  __atomic(2);
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  out_diag_ret_tramp3();
  return;
}



//////// out_diag_ret_pad3 @ 11729e  size 2
// callers: 

/* [high/b09] 2-byte fall-through pad -> return trampoline 0x1172A0 */

void out_diag_ret_pad3(void)

{
  return;
}



//////// out_diag_ret_tramp3 @ 1172a0  size 4
// callers: 11722c 1171ac 117214

/* [high/b09] bit14 steps far-return trampoline (jmpa 0x11778A) */

void out_diag_ret_tramp3(void)

{
  return;
}



//////// out_diag_ch_bit13_check @ 1172a4  size 104
// callers: 1171ac

/* [high/b09] output-driver diag check step for FDB4 bit13 (cooling fan low) */

void out_diag_ch_bit13_check(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = ssc_state_flags;
  if ((((uVar2 & 0x100) != 0) || (uVar2 = out_driver_fault, (uVar2 & 0x800) != 0)) ||
     (uVar2 = out_diag_state_b, (uVar2 & 0x4000) == 0x4000)) {
    out_diag_ch_bit11_check();
    return;
  }
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 | 0x4000;
  uVar3 = out_driver_image;
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 & 0x7fff | ((uVar3 & 0x2000) >> 0xd) << 0xf;
  uVar2 = out_driver_image;
  if ((uVar2 & 0x2000) == 0x2000) {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = true;
    }
    else {
      uVar2 = out_diag_active;
      bVar1 = (uVar2 & 0x800) == 0;
    }
  }
  else {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xbfff;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 & 0xfbff;
  }
  else {
    uVar4 = out_driver_image;
    uVar3 = PSW;
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xdfff | ((uVar3 & 2) >> 1 ^ 1) << 0xd;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 | 0x400;
  }
  out_diag_ret_tramp4();
  return;
}



//////// out_diag_ch_bit13_arm @ 11730c  size 24
// callers: 

/* [high/b09] arm CC22=T8+delay for bit13 diagnostic settle */

void out_diag_ch_bit13_arm(void)

{
  short sVar1;
  ushort uVar2;
  short in_r2;
  
  __atomic(3);
  sVar1 = T8;
  CC22 = in_r2 + sVar1;
  uVar2 = CCM5;
  CCM5 = uVar2 & 0xf8ff | 0x600;
  uVar2 = CC22IC;
  CC22IC = uVar2 | 0x40;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfbff;
  out_diag_ret_tramp4();
  return;
}



//////// out_diag_ch_bit13_spi_send @ 117324  size 114
// callers: 

/* [high/b09] restore bit13 drive, rebuild SSC frame and kick SSCTIC */

void out_diag_ch_bit13_spi_send(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = out_driver_image;
  uVar1 = out_diag_state_b;
  uVar3 = out_driver_image;
  out_driver_image = uVar3 & 0xdfff | (uVar1 >> 0xf) << 0xd;
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xbfff;
  uVar2 = out_driver_image;
  out_spi_frame_b0 = (byte)uVar2 & 0xf | 0x20;
  uVar1 = out_driver_image;
  out_spi_frame_b1 = (byte)((uVar1 & 0xf0) >> 4) | 0x30;
  uVar2 = out_driver_image;
  out_spi_frame_b2 = (byte)((ushort)uVar2 >> 8) & 0xf | 0x40;
  uVar2 = out_driver_image;
  out_spi_frame_b3 = (byte)((ushort)uVar2 >> 0xc) | 0x50;
  out_spi_frame_b4 = 0xbf;
  out_spi_frame_len = 5;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xffef;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x1000;
  __atomic(2);
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  out_diag_ret_tramp4();
  return;
}



//////// out_diag_ret_pad4 @ 117396  size 2
// callers: 

/* [high/b09] 2-byte fall-through pad -> return trampoline 0x117398 */

void out_diag_ret_pad4(void)

{
  return;
}



//////// out_diag_ret_tramp4 @ 117398  size 4
// callers: 11730c 117324 1172a4

/* [high/b09] bit13 steps far-return trampoline (jmpa 0x11778A) */

void out_diag_ret_tramp4(void)

{
  return;
}



//////// out_diag_ch_bit11_check @ 11739c  size 104
// callers: 1172a4

/* [med/b09] output-driver diag check step for FDB4 bit11 (main relay / power latch) */

void out_diag_ch_bit11_check(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = ssc_state_flags;
  if ((((uVar2 & 0x100) != 0) || (uVar2 = out_driver_fault, (uVar2 & 0x80) != 0)) ||
     (uVar2 = out_diag_state_b, (uVar2 & 0x1000) == 0x1000)) {
    out_diag_ch_bit12_check();
    return;
  }
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 | 0x1000;
  uVar3 = out_driver_image;
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 & 0xdfff | ((uVar3 & 0x800) >> 0xb) << 0xd;
  uVar2 = out_driver_image;
  if ((uVar2 & 0x800) == 0x800) {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = true;
    }
    else {
      uVar2 = out_diag_active;
      bVar1 = (uVar2 & 0x80) == 0;
    }
  }
  else {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xefff;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 & 0xfbff;
  }
  else {
    uVar4 = out_driver_image;
    uVar3 = PSW;
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xf7ff | ((uVar3 & 2) >> 1 ^ 1) << 0xb;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 | 0x400;
  }
  out_diag_ret_tramp5();
  return;
}



//////// out_diag_ch_bit11_arm @ 117404  size 24
// callers: 

/* [high/b09] arm CC22=T8+delay for bit11 diagnostic settle */

void out_diag_ch_bit11_arm(void)

{
  short sVar1;
  ushort uVar2;
  short in_r2;
  
  __atomic(3);
  sVar1 = T8;
  CC22 = in_r2 + sVar1;
  uVar2 = CCM5;
  CCM5 = uVar2 & 0xf8ff | 0x600;
  uVar2 = CC22IC;
  CC22IC = uVar2 | 0x40;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfbff;
  out_diag_ret_tramp5();
  return;
}



//////// out_diag_ch_bit11_spi_send @ 11741c  size 114
// callers: 

/* [high/b09] restore bit11 drive, rebuild SSC frame and kick SSCTIC */

void out_diag_ch_bit11_spi_send(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = out_driver_image;
  uVar1 = out_diag_state_b;
  uVar3 = out_driver_image;
  out_driver_image = uVar3 & 0xf7ff | ((uVar1 & 0x2000) >> 0xd) << 0xb;
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xefff;
  uVar2 = out_driver_image;
  out_spi_frame_b0 = (byte)uVar2 & 0xf | 0x20;
  uVar1 = out_driver_image;
  out_spi_frame_b1 = (byte)((uVar1 & 0xf0) >> 4) | 0x30;
  uVar2 = out_driver_image;
  out_spi_frame_b2 = (byte)((ushort)uVar2 >> 8) & 0xf | 0x40;
  uVar2 = out_driver_image;
  out_spi_frame_b3 = (byte)((ushort)uVar2 >> 0xc) | 0x50;
  out_spi_frame_b4 = 0xbf;
  out_spi_frame_len = 5;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xffef;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x1000;
  __atomic(2);
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  out_diag_ret_tramp5();
  return;
}



//////// out_diag_ret_pad5 @ 11748e  size 2
// callers: 

/* [high/b09] 2-byte fall-through pad -> return trampoline 0x117490 */

void out_diag_ret_pad5(void)

{
  return;
}



//////// out_diag_ret_tramp5 @ 117490  size 4
// callers: 117404 11739c 11741c

/* [high/b09] bit11 steps far-return trampoline (jmpa 0x11778A) */

void out_diag_ret_tramp5(void)

{
  return;
}



//////// out_diag_ch_bit12_check @ 117494  size 104
// callers: 11739c

/* [high/b09] output-driver diag check step for FDB4 bit12 (fuel pump relay) */

void out_diag_ch_bit12_check(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = ssc_state_flags;
  if ((((uVar2 & 0x100) != 0) || (uVar2 = out_driver_fault, (uVar2 & 0x200) != 0)) ||
     (uVar2 = out_diag_state_b, (uVar2 & 0x400) == 0x400)) {
    out_diag_ch_p8_5_check();
    return;
  }
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 | 0x400;
  uVar3 = out_driver_image;
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 & 0xf7ff | ((uVar3 & 0x1000) >> 0xc) << 0xb;
  uVar2 = out_driver_image;
  if ((uVar2 & 0x1000) == 0x1000) {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = true;
    }
    else {
      uVar2 = out_diag_active;
      bVar1 = (uVar2 & 0x200) == 0;
    }
  }
  else {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x2000) == 0) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xfbff;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 & 0xfbff;
  }
  else {
    uVar4 = out_driver_image;
    uVar3 = PSW;
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xefff | ((uVar3 & 2) >> 1 ^ 1) << 0xc;
    uVar2 = ssc_state_flags;
    ssc_state_flags = uVar2 | 0x400;
  }
  out_diag_ret_tramp6();
  return;
}



//////// out_diag_ch_bit12_arm @ 1174fc  size 24
// callers: 

/* [high/b09] arm CC22=T8+delay for bit12 diagnostic settle */

void out_diag_ch_bit12_arm(void)

{
  short sVar1;
  ushort uVar2;
  short in_r2;
  
  __atomic(3);
  sVar1 = T8;
  CC22 = in_r2 + sVar1;
  uVar2 = CCM5;
  CCM5 = uVar2 & 0xf8ff | 0x600;
  uVar2 = CC22IC;
  CC22IC = uVar2 | 0x40;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfbff;
  out_diag_ret_tramp6();
  return;
}



//////// out_diag_ch_bit12_spi_send @ 117514  size 114
// callers: 

/* [high/b09] restore bit12 drive, rebuild SSC frame and kick SSCTIC */

void out_diag_ch_bit12_spi_send(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = out_driver_image;
  uVar1 = out_diag_state_b;
  uVar3 = out_driver_image;
  out_driver_image = uVar3 & 0xefff | ((uVar1 & 0x800) >> 0xb) << 0xc;
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xfbff;
  uVar2 = out_driver_image;
  out_spi_frame_b0 = (byte)uVar2 & 0xf | 0x20;
  uVar1 = out_driver_image;
  out_spi_frame_b1 = (byte)((uVar1 & 0xf0) >> 4) | 0x30;
  uVar2 = out_driver_image;
  out_spi_frame_b2 = (byte)((ushort)uVar2 >> 8) & 0xf | 0x40;
  uVar2 = out_driver_image;
  out_spi_frame_b3 = (byte)((ushort)uVar2 >> 0xc) | 0x50;
  out_spi_frame_b4 = 0xbf;
  out_spi_frame_len = 5;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xffef;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x1000;
  __atomic(2);
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  out_diag_ret_tramp6();
  return;
}



//////// out_diag_ret_pad6 @ 117586  size 2
// callers: 

/* [high/b09] 2-byte fall-through pad -> return trampoline 0x117588 */

void out_diag_ret_pad6(void)

{
  return;
}



//////// out_diag_ret_tramp6 @ 117588  size 4
// callers: 1174fc 117514 117494

/* [high/b09] bit12 steps far-return trampoline (jmpa 0x11778A) */

void out_diag_ret_tramp6(void)

{
  return;
}



//////// out_diag_ch_p8_5_check @ 11758c  size 26
// callers: 117494

/* [med/b09] output diag check step for P8.5 GPIO output: snapshot pin, set busy, else tail-call
   0x117636 */

void out_diag_ch_p8_5_check(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = out_driver_fault;
  if ((uVar1 & 4) == 0) {
    uVar2 = out_diag_state_b;
    uVar1 = out_diag_state_b;
    if ((uVar1 & 4) != 4) {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 | 4;
      uVar2 = out_diag_state_b;
      uVar3 = P8;
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 & 0xfff7 | ((uVar3 & 0x20) >> 5) << 3;
      out_seq_nop_a();
      return;
    }
  }
  out_seq_step_p80_begin();
  return;
}



//////// out_diag_ch_p8_5_measure @ 1175a6  size 122
// callers: 

/* [med/b09] P8.5 output measurement: toggle pin, read back carry, arm CC22 or restore */

void out_diag_ch_p8_5_measure(void)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar3 = P8;
  if ((uVar3 & 0x20) == 0) {
    uVar3 = ssc_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      sVar6 = 0x3e;
    }
    else {
      uVar3 = out_diag_active;
      if ((uVar3 & 4) == 0) {
        sVar6 = 0x3e;
      }
      else {
        sVar6 = 1;
      }
    }
    bVar1 = false;
  }
  else {
    uVar3 = ssc_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      sVar6 = 100;
      bVar1 = false;
    }
    else {
      sVar6 = 0;
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar3 = out_diag_state_b;
    out_diag_state_b = uVar3 & 0xfffb;
    uVar4 = P8;
    uVar3 = out_diag_state_b;
    uVar5 = P8;
    P8 = uVar5 & 0xffdf | ((uVar3 & 8) >> 3) << 5;
    out_seq_step_p80_begin();
    return;
  }
  if (sVar6 == 1) {
    __atomic(4);
    uVar4 = P8;
    uVar3 = PSW;
    uVar5 = P8;
    P8 = uVar5 & 0xffdf | ((uVar3 & 2) >> 1 ^ 1) << 5;
    __atomic(1);
    uVar4 = P8;
    uVar3 = PSW;
    uVar5 = P8;
    P8 = uVar5 & 0xffdf | ((uVar3 & 2) >> 1) << 5;
  }
  else {
    __atomic(4);
    uVar4 = P8;
    uVar3 = PSW;
    uVar5 = P8;
    P8 = uVar5 & 0xffdf | ((uVar3 & 2) >> 1 ^ 1) << 5;
    sVar2 = T8;
    CC22 = sVar6 + sVar2;
    uVar3 = CCM5;
    CCM5 = uVar3 & 0xf8ff | 0x600;
    uVar3 = CC22IC;
    CC22IC = uVar3 & 0xffbf | 0x40;
  }
  out_seq_nop_a();
  return;
}



//////// out_seq_step_p85_set @ 117620  size 8
// callers: 

/* [med/b10] CC22 seq step: P8.5 <- shadow FD5E.3 */

void out_seq_step_p85_set(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = P8;
  uVar1 = out_diag_state_b;
  uVar3 = P8;
  P8 = uVar3 & 0xffdf | ((uVar1 & 8) >> 3) << 5;
  out_seq_nop_a();
  return;
}



//////// out_seq_step_p85_set_clr @ 117628  size 10
// callers: 

/* [med/b10] CC22 seq step: P8.5 <- FD5E.3, clear FD5E.2 */

void out_seq_step_p85_set_clr(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = P8;
  uVar1 = out_diag_state_b;
  uVar3 = P8;
  P8 = uVar3 & 0xffdf | ((uVar1 & 8) >> 3) << 5;
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xfffb;
  out_seq_step_p80_begin();
  return;
}



//////// out_seq_nop_a @ 117632  size 4
// callers: 1175a6 117620 11758c

/* [high/b10] empty step terminator (thunk to 0x11778A) */

void out_seq_nop_a(void)

{
  return;
}



//////// out_seq_step_p80_begin @ 117636  size 26
// callers: 1175a6 117628 11758c

/* [med/b10] CC22 seq step: begin P8.0 channel, latch pin into FD5E.1 */

void out_seq_step_p80_begin(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = out_driver_fault;
  if ((uVar1 & 1) == 0) {
    uVar2 = out_diag_state_b;
    uVar1 = out_diag_state_b;
    if ((uVar1 & 1) != 1) {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 | 1;
      uVar2 = out_diag_state_b;
      uVar3 = P8;
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 & 0xfffd | (uVar3 & 1) << 1;
      out_seq_nop_b();
      return;
    }
  }
  out_seq_step_p73_begin();
  return;
}



//////// out_seq_step_p80_drive @ 117650  size 122
// callers: 

/* [med/b10] CC22 seq step: toggle P8.0, arm CC22 with bit delay */

void out_seq_step_p80_drive(void)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar3 = P8;
  if ((uVar3 & 1) == 0) {
    uVar3 = ssc_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      sVar6 = 0x3e;
    }
    else {
      uVar3 = out_diag_active;
      if ((uVar3 & 1) == 0) {
        sVar6 = 0x3e;
      }
      else {
        sVar6 = 1;
      }
    }
    bVar1 = false;
  }
  else {
    uVar3 = ssc_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      sVar6 = 100;
      bVar1 = false;
    }
    else {
      sVar6 = 0;
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar3 = out_diag_state_b;
    out_diag_state_b = uVar3 & 0xfffe;
    uVar4 = P8;
    uVar3 = out_diag_state_b;
    uVar5 = P8;
    P8 = uVar5 & 0xfffe | (uVar3 & 2) >> 1;
    out_seq_step_p73_begin();
    return;
  }
  if (sVar6 == 1) {
    __atomic(4);
    uVar4 = P8;
    uVar3 = PSW;
    uVar5 = P8;
    P8 = uVar5 & 0xfffe | (uVar3 & 2) >> 1 ^ 1;
    __atomic(1);
    uVar4 = P8;
    uVar3 = PSW;
    uVar5 = P8;
    P8 = uVar5 & 0xfffe | (uVar3 & 2) >> 1;
  }
  else {
    __atomic(4);
    uVar4 = P8;
    uVar3 = PSW;
    uVar5 = P8;
    P8 = uVar5 & 0xfffe | (uVar3 & 2) >> 1 ^ 1;
    sVar2 = T8;
    CC22 = sVar6 + sVar2;
    uVar3 = CCM5;
    CCM5 = uVar3 & 0xf8ff | 0x600;
    uVar3 = CC22IC;
    CC22IC = uVar3 & 0xffbf | 0x40;
  }
  out_seq_nop_b();
  return;
}



//////// out_seq_step_p80_release @ 1176ca  size 8
// callers: 

/* [med/b10] CC22 seq step: P8.0 <- FD5E.1 (release) */

void out_seq_step_p80_release(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = P8;
  uVar1 = out_diag_state_b;
  uVar3 = P8;
  P8 = uVar3 & 0xfffe | (uVar1 & 2) >> 1;
  out_seq_nop_b();
  return;
}



//////// out_seq_step_p80_release_clr @ 1176d2  size 10
// callers: 

/* [med/b10] CC22 seq step: P8.0 <- FD5E.1, clear FD5E.0 */

void out_seq_step_p80_release_clr(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = P8;
  uVar1 = out_diag_state_b;
  uVar3 = P8;
  P8 = uVar3 & 0xfffe | (uVar1 & 2) >> 1;
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xfffe;
  out_seq_step_p73_begin();
  return;
}



//////// out_seq_nop_b @ 1176dc  size 2
// callers: 117636 1176ca 117650

/* [high/b10] empty step terminator (thunk to 0x11778A) */

void out_seq_nop_b(void)

{
  return;
}



//////// out_seq_step_p73_begin @ 1176de  size 28
// callers: 1176d2 117636 117650

/* [med/b10] CC22 seq step: begin P7.3 channel, latch pin into FD60.5 */

void out_seq_step_p73_begin(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = out_driver_fault;
  if ((uVar1 & 0x40) == 0) {
    uVar2 = out_diag_state_a;
    uVar1 = out_diag_state_a;
    if ((uVar1 & 0x10) != 0x10) {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 | 0x10;
      uVar2 = out_diag_state_a;
      uVar3 = P7;
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 & 0xffdf | ((uVar3 & 8) >> 3) << 5;
      out_seq_nop_c();
      return;
    }
  }
  out_seq_nop();
  return;
}



//////// out_seq_step_p73_drive @ 1176fa  size 124
// callers: 

/* [med/b10] CC22 seq step: toggle P7.3, arm CC22 with bit delay */

void out_seq_step_p73_drive(void)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar3 = P7;
  if ((uVar3 & 8) == 0) {
    uVar3 = ssc_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      sVar6 = 0x3e;
    }
    else {
      uVar3 = out_diag_active;
      if ((uVar3 & 0x40) == 0) {
        sVar6 = 0x3e;
      }
      else {
        sVar6 = 1;
      }
    }
    bVar1 = false;
  }
  else {
    uVar3 = ssc_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      sVar6 = 100;
      bVar1 = false;
    }
    else {
      sVar6 = 0;
      bVar1 = true;
    }
  }
  if (bVar1) {
    uVar3 = out_diag_state_a;
    out_diag_state_a = uVar3 & 0xffef;
    uVar4 = P7;
    uVar3 = out_diag_state_a;
    uVar5 = P7;
    P7 = uVar5 & 0xfff7 | ((uVar3 & 0x20) >> 5) << 3;
    out_seq_nop();
    return;
  }
  if (sVar6 == 1) {
    __atomic(4);
    uVar4 = P7;
    uVar3 = PSW;
    uVar5 = P7;
    P7 = uVar5 & 0xfff7 | ((uVar3 & 2) >> 1 ^ 1) << 3;
    __atomic(1);
    uVar4 = P7;
    uVar3 = PSW;
    uVar5 = P7;
    P7 = uVar5 & 0xfff7 | ((uVar3 & 2) >> 1) << 3;
  }
  else {
    __atomic(4);
    uVar4 = P7;
    uVar3 = PSW;
    uVar5 = P7;
    P7 = uVar5 & 0xfff7 | ((uVar3 & 2) >> 1 ^ 1) << 3;
    sVar2 = T8;
    CC22 = sVar6 + sVar2;
    uVar3 = CCM5;
    CCM5 = uVar3 & 0xf8ff | 0x600;
    uVar3 = CC22IC;
    CC22IC = uVar3 & 0xffbf | 0x40;
  }
  out_seq_nop_c();
  return;
}



//////// out_seq_step_p73_release @ 117776  size 8
// callers: 

/* [med/b10] CC22 seq step: P7.3 <- FD60.5 (release) */

void out_seq_step_p73_release(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = P7;
  uVar1 = out_diag_state_a;
  uVar3 = P7;
  P7 = uVar3 & 0xfff7 | ((uVar1 & 0x20) >> 5) << 3;
  out_seq_nop_c();
  return;
}



//////// out_seq_step_p73_release_clr @ 11777e  size 10
// callers: 

/* [med/b10] CC22 seq step: P7.3 <- FD60.5, clear FD60.4 */

void out_seq_step_p73_release_clr(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = P7;
  uVar1 = out_diag_state_a;
  uVar3 = P7;
  P7 = uVar3 & 0xfff7 | ((uVar1 & 0x20) >> 5) << 3;
  uVar1 = out_diag_state_a;
  out_diag_state_a = uVar1 & 0xffef;
  out_seq_nop();
  return;
}



//////// out_seq_nop_c @ 117788  size 2
// callers: 117776 1176fa 1176de

/* [high/b10] empty step terminator (thunk to 0x11778A) */

void out_seq_nop_c(void)

{
  return;
}



//////// out_seq_nop @ 11778a  size 2
// callers: 11777e 1176fa 1176de

/* [high/b10] empty routine (ret); sequencer step terminator */

void out_seq_nop(void)

{
  return;
}



//////// isr_cc7_pwm_capture @ 11778c  size 112
// callers: 

/* [low/crank_isr] CC7/P2.7 both-edge capture, high/low times 0xF898/0xF89A */

void isr_cc7_pwm_capture(void)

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



//////// isr_xp0_can @ 1177fc  size 212
// callers: 

/* [med/crank_isr] on-chip CAN interrupt */

void isr_xp0_can(void)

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



//////// isr_pwm_dispatch @ 1178d0  size 66
// callers: 

/* [med/crank_isr] PWM module interrupt dispatcher (table 0x11069E) */

void isr_pwm_dispatch(void)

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



//////// out_seq_nop_empty @ 117912  size 2
// callers: 

/* [high/b10] empty CC22 seq step (padding/disabled) */

void out_seq_nop_empty(void)

{
  return;
}



//////// out_seq_step_pwm0 @ 117914  size 74
// callers: 

/* [med/b10] final CC22 seq step: reprogram PWM0 (PP0/PW0 from F8C4/F8C6) */

void out_seq_step_pwm0(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  
  uVar3 = os_flags;
  if ((uVar3 & 0x80) == 0) {
    uVar3 = PWMCON0;
    PWMCON0 = uVar3 & 0xfffe;
    sVar1 = pwm0_period;
    PP0 = sVar1;
    sVar2 = pwm0_width_delta;
    PW0 = sVar1 - sVar2;
    PT0 = 0;
    uVar3 = PWMCON0;
    PWMCON0 = uVar3 | 1;
    uVar3 = PWMCON0;
    PWMCON0 = uVar3 & 0xfeff;
  }
  else {
    uVar3 = PWMCON0;
    PWMCON0 = uVar3 & 0xfffe;
    sVar1 = pwm0_period;
    PP0 = sVar1;
    PW0 = sVar1 + -1000;
    PT0 = 0;
    uVar3 = PWMCON0;
    PWMCON0 = uVar3 | 1;
    uVar3 = PWMCON0;
    PWMCON0 = uVar3 & 0xfeff;
    sVar1 = pwm0_period;
    sVar2 = pwm0_width_delta;
    PW0 = sVar1 - sVar2;
    uVar3 = os_flags;
    os_flags = uVar3 & 0xff7f;
  }
  return;
}



//////// hw_init_adc_pec @ 11795e  size 34
// callers: 118576

/* [high/os] ADC auto-scan ch15..0 via PEC0 into 0xF97A.. (ch n at 0xF998-2n), ADCON=0x2AF */

void hw_init_adc_pec(void)

{
  DAT_00fce2 = 0xf97a;
  DAT_00fce0 = 0xfea0;
  PECC0 = 0x2ff;
  ADCIC = 0x78;
  ADEIC = 0x67;
  ADCON = 0x2af;
  return;
}



//////// os_stub @ 117980  size 4
// callers: 118576

/* [high/os] empty function */

void os_stub(void)

{
  return;
}



//////// adc_read_map @ 117984  size 66
// callers: 13af90

/* [high/fuel] read MAP A/D F986 (x3) with history */

short adc_read_map(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  
  uVar2 = map_adc_hist1;
  map_adc_hist2 = uVar2;
  uVar2 = map_adc_latest;
  map_adc_hist1 = uVar2;
  uVar1 = adc_ch9_map;
  uVar1 = uVar1 & 0x3ff;
  map_adc_latest = uVar1;
  crank_map_sync_filt = uVar1 * 3;
  uVar3 = (undefined1)(uVar1 >> 2);
  crank_map_hist = uVar3;
  map_div4_1 = uVar3;
  map_div4_2 = uVar3;
  map_div4_3 = uVar3;
  map_div4_4 = uVar3;
  return uVar1 * 3;
}



//////// fuel_get_map_x3 @ 1179c6  size 6
// callers: 13b164

/* [high/b10] accessor: returns crank_map_sync_filt (MAP x3) */

undefined2 fuel_get_map_x3(void)

{
  undefined2 uVar1;
  
  uVar1 = crank_map_sync_filt;
  return uVar1;
}



//////// adc_read_map_init @ 1179cc  size 66
// callers: 13ad82

/* [high/fuel] read MAP A/D F986 (x3), F76D = adc/4 */

short adc_read_map_init(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  
  uVar1 = adc_ch9_map;
  map_adc_latest = uVar1 & 0x3ff;
  map_adc_hist2 = uVar1 & 0x3ff;
  uVar2 = map_adc_latest;
  map_adc_hist1 = uVar2;
  uVar1 = map_adc_latest;
  crank_map_sync_filt = uVar1 * 3;
  uVar3 = (undefined1)(uVar1 >> 2);
  crank_map_hist = uVar3;
  map_div4_1 = uVar3;
  map_div4_2 = uVar3;
  map_div4_3 = uVar3;
  map_div4_4 = uVar3;
  return uVar1 * 3;
}



//////// os_delay_t1 @ 117a0e  size 16
// callers: 

/* [high/b10] busy-wait delay, param = T1 counts (4us) */

void os_delay_t1(ushort param_1)

{
  short sVar1;
  short sVar2;
  
  sVar1 = T1;
  do {
    sVar2 = T1;
  } while ((ushort)(sVar2 - sVar1) < param_1);
  return;
}



//////// crank_init @ 117a1e  size 212
// callers: 1296fc 118576

/* [high/crank_isr] CAPCOM/GPT/PEC setup for crank processing */

void crank_init(void)

{
  ushort uVar1;
  
  isr_vec5f_trap_sync_reset();
  uVar1 = sync_status;
  sync_status = uVar1 & 0xffdf;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xffbf;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xfbff;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xff7f;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xfeff;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xfdff;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xfffe;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xdfff;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xfffb;
  uVar1 = sync_status;
  sync_status = uVar1 | 0x10;
  crank_t4_delay = 3;
  uVar1 = flags_fd6a;
  flags_fd6a = uVar1 & 0xfffb;
  uVar1 = sync_status;
  sync_status = uVar1 & 0xefff;
  sync_gap_ratio_max = sync_gap_ratio_max;
  sync_tooth_ratio_max = sync_tooth_ratio_max;
  DAT_00fce4 = 0xfe9e;
  DAT_00fce6 = 0xf9f8;
  PECC1 = 0xff;
  T4 = 0xffff;
  T4CON = 0x83;
  T4IC = 0x79;
  DAT_00fcf8 = 0xf9f6;
  DAT_00fcfa = 0xfe44;
  PECC6 = 0xff;
  uVar1 = EXICON;
  EXICON = uVar1 & 0x3fff;
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xfff | 0x9000;
  CC15IC = 0x7e;
  T5CON = 0x9000;
  T5 = 0;
  T5IC = 0x76;
  DAT_00fcfc = 0xf9f8;
  DAT_00fcfe = 0xf9ec;
  PECC7 = 0xff;
  CRIC = 0x7f;
  T6CON = 0x84;
  T6IC = 0x71;
  uVar1 = CCM6;
  CCM6 = uVar1 & 0xfff0 | 5;
  CC24 = 0x8001;
  CC24IC = 0x72;
  uVar1 = CCM4;
  CCM4 = uVar1 & 0xff0f | 0xb0;
  CC17IC = 0x6c;
  uVar1 = T01CON;
  T01CON = uVar1 & 0xffb0 | 9;
  T0 = 0x8000;
  T0IC = 5;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xffb0 | 9;
  Ram00f050 = 0x8000;
  T7IC = 6;
  uVar1 = T78CON;
  T78CON = uVar1 | 0x40;
  return;
}



//////// crank_stop @ 117af2  size 40
// callers: 1296fc 118624 118698

/* [high/crank_isr] disable crank interrupts/timers, mark stopped */

void crank_stop(void)

{
  ushort uVar1;
  short sVar2;
  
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



//////// crank_timers_disable @ 117b1a  size 24
// callers: 1296fc

/* [high/b10] disable crank ISRs/timers without setting stopped/abort flags */

void crank_timers_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC24IC;
  CC24IC = uVar1 & 0xffbf;
  uVar1 = T6IC;
  T6IC = uVar1 & 0xffbf;
  uVar1 = CC17IC;
  CC17IC = uVar1 & 0xffbf;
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
  return;
}



//////// hw_spi_out_refresh @ 117b32  size 358
// callers: 11a00a 118724 118b0c 118698

/* [med/b10] periodic SPI low-side driver refresh + diag-cycle command builder */

void hw_spi_out_refresh(ushort param_1)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  
  cVar2 = spi_diag_cnt1;
  spi_diag_cnt1 = cVar2 + '\x01';
  cVar2 = spi_diag_cnt2;
  spi_diag_cnt2 = cVar2 + '\x01';
  out_spi_frame_b0 = (byte)param_1 & 0xf | 0x20;
  out_spi_frame_b1 = (byte)((param_1 & 0xf0) >> 4) | 0x30;
  bVar1 = (byte)(param_1 >> 8);
  out_spi_frame_b2 = bVar1 & 0xf | 0x40;
  out_spi_frame_b3 = bVar1 >> 4 | 0x50;
  sVar6 = flags_fd6a;
  if (sVar6 < 0) {
    bVar1 = out_enable_nibble;
    out_spi_frame_b4 = bVar1 >> 4 | 0xa0;
    DAT_00f745 = 0xbf;
    out_spi_frame_len = 6;
  }
  else {
    cVar2 = spi_diag_cnt2;
    if (cVar2 == -6) {
      spi_diag_cnt2 = 0;
      out_spi_frame_b4 = 0xbf;
      DAT_00f745 = 0xdf;
      DAT_00f746 = 0xcf;
      DAT_00f747 = 0xef;
      DAT_00f748 = 0xff;
      DAT_00f749 = 0xbf;
      out_spi_frame_len = 10;
    }
    else {
      bVar1 = spi_diag_cnt1;
      if (bVar1 < 0x21) {
        out_spi_frame_b4 = 0xbf;
        out_spi_frame_len = 5;
      }
      else {
        uVar3 = PSW;
        uVar5 = PSW;
        PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
        uVar5 = PSW;
        uVar3 = ssc_state_flags;
        ssc_state_flags = uVar3 & 0xf7ff | ((uVar5 & 0x40) >> 6 ^ 1) << 0xb;
        spi_diag_cnt1 = 0;
        bVar1 = out_enable_nibble;
        out_spi_frame_b4 = bVar1 & 0xf | 0x10;
        bVar1 = out_enable_nibble;
        DAT_00f745 = bVar1 >> 4 | 0xa0;
        DAT_00f746 = 0x70;
        DAT_00f747 = 0xbf;
        out_spi_frame_len = 8;
      }
    }
  }
  uVar3 = ssc_state_flags;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar3 & 0x20) >> 5 ^ 1) << 6;
  uVar4 = out_diag_state_b;
  uVar3 = PSW;
  if ((bool)(((byte)((ushort)uVar4 >> 8) & 0x20) >> 5 & (byte)((uVar3 & 0x40) >> 6))) {
    spi_out_f72c = 2;
  }
  uVar3 = ssc_state_flags;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar3 & 0x40) >> 6 ^ 1) << 6;
  uVar4 = out_diag_state_b;
  uVar3 = PSW;
  if ((bool)(((byte)((ushort)uVar4 >> 8) & 8) >> 3 & (byte)((uVar3 & 0x40) >> 6))) {
    spi_out_f72d = 2;
  }
  uVar4 = ssc_state_flags;
  uVar5 = out_diag_state_b;
  uVar3 = ssc_state_flags;
  ssc_state_flags = uVar3 & 0xffdf | ((uVar5 & 0x2000) >> 0xd) << 5;
  uVar4 = ssc_state_flags;
  uVar5 = out_diag_state_b;
  uVar3 = ssc_state_flags;
  ssc_state_flags = uVar3 & 0xffbf | ((uVar5 & 0x800) >> 0xb) << 6;
  uVar3 = ssc_req_mask;
  ssc_req_mask = uVar3 & 0xffef;
  uVar3 = ssc_req_mask;
  ssc_req_mask = uVar3 | 0x1000;
  __atomic(2);
  uVar3 = ssc_state_flags;
  if ((uVar3 & 0x4000) == 0) {
    uVar3 = SSCTIC;
    SSCTIC = uVar3 & 0xff3f | 0xc0;
  }
  return;
}



//////// hw_spi_out_build @ 117c98  size 220
// callers: 117fe6 118624

/* [med/os] builds SPI low-side-driver command bytes 0xF740..0xF747 from 16-bit output mask */

void hw_spi_out_build(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  
  out_enable_nibble = 4;
  out_spi_frame_b0 = (byte)param_1 & 0xf | 0x20;
  out_spi_frame_b1 = (byte)((param_1 & 0xf0) >> 4) | 0x30;
  bVar1 = (byte)(param_1 >> 8);
  out_spi_frame_b2 = bVar1 & 0xf | 0x40;
  out_spi_frame_b3 = bVar1 >> 4 | 0x50;
  bVar1 = out_enable_nibble;
  out_spi_frame_b4 = bVar1 >> 4 | 0xa0;
  DAT_00f745 = 0xbf;
  DAT_00f746 = 0xdf;
  DAT_00f747 = 0xcf;
  DAT_00f748 = 0xef;
  DAT_00f749 = 0xff;
  bVar1 = out_enable_nibble;
  DAT_00f74a = bVar1 & 0xf | 0x10;
  DAT_00f74b = 0x70;
  DAT_00f74c = 0xbf;
  out_spi_frame_len = 0xd;
  spi_diag_cnt1 = 0;
  spi_diag_cnt2 = 0;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xffdf;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xffbf;
  spi_out_f72c = 0;
  spi_out_f72d = 0;
  uVar2 = ssc_req_mask;
  ssc_req_mask = uVar2 & 0xffef;
  uVar2 = ssc_req_mask;
  ssc_req_mask = uVar2 | 0x1000;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfdff;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xf7ff;
  __atomic(2);
  uVar2 = ssc_state_flags;
  if ((uVar2 & 0x4000) == 0) {
    uVar2 = SSCTIC;
    SSCTIC = uVar2 & 0xff3f | 0xc0;
  }
  return;
}



//////// os_vec_7e_fwd @ 117d74  size 4
// callers: 

/* [med/b10] forwarder to boot-block vector 0x1F8 (trap 0x7E) */

void os_vec_7e_fwd(void)

{
  isr_vec7e_trap_ign_sync_init();
  return;
}



//////// hw_ign_outputs_init @ 117d78  size 70
// callers: 11870e 117e4e 118624 118698 13dd22

/* [med/os] P2.1/P2.2 (CC1/CC2) outputs low, CC8/CC9 int off (ignition coils?) */

void hw_ign_outputs_init(void)

{
  ushort uVar1;
  
  uVar1 = P2;
  P2 = uVar1 & 0xfffd;
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xfffd;
  uVar1 = DP2;
  DP2 = uVar1 | 2;
  CC1 = 2;
  CC1IC = 0x2a;
  uVar1 = CC1IC;
  CC1IC = uVar1 & 0xffbf;
  uVar1 = CCM0;
  CCM0 = uVar1 & 0xff0f;
  uVar1 = P2;
  P2 = uVar1 & 0xfffd;
  uVar1 = P2;
  P2 = uVar1 & 0xfffb;
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xfffb;
  uVar1 = DP2;
  DP2 = uVar1 | 4;
  CC2 = 0x20;
  CC2IC = 0x2b;
  uVar1 = CC2IC;
  CC2IC = uVar1 & 0xffbf;
  uVar1 = CCM0;
  CCM0 = uVar1 & 0xf0ff;
  uVar1 = P2;
  P2 = uVar1 & 0xfffb;
  CC8IC = 0x28;
  uVar1 = CC8IC;
  CC8IC = uVar1 & 0xffbf;
  uVar1 = CCM2;
  CCM2 = uVar1 & 0xfff0;
  CC9IC = 0x29;
  uVar1 = CC9IC;
  CC9IC = uVar1 & 0xffbf;
  uVar1 = CCM2;
  CCM2 = uVar1 & 0xff0f;
  return;
}



//////// hw_driver_err_clear @ 117dbe  size 18
// callers: 13dbf2

/* [high/b10] clear driver error words 0xE63E/0xE640 */

void hw_driver_err_clear(void)

{
  hw_driver_err_cnt_a = 0;
  DAT_00e63f = 0;
  hw_driver_err_cnt_b = 0;
  DAT_00e641 = 0;
  return;
}



//////// init_supply_debounce @ 117dd0  size 12
// callers: 118576

/* [low/os] 0xF754=32, clear FD62.5 */

void init_supply_debounce(void)

{
  ushort uVar1;
  
  ign_diag_enable_delay = 0x20;
  uVar1 = ign_coil_a_flags;
  ign_coil_a_flags = uVar1 & 0xffdf;
  return;
}



//////// ign_diag_supply_ok_update @ 117ddc  size 80
// callers: 13dc96

/* [final/zz_resolved] evidence 0x117DDC: sets FD62.5 when key-voltage bit-history F8F6==0xFFFF (16
   ms above ADC 0xD4, built in CC26 0x11614C) and FD5E.11; debounced 32 ticks via F754 when synced;
   FD62.5 gates coil-feedback capture in trap 0x115B18. Not a fault debounce */

short ign_diag_supply_ok_update(void)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  
  sVar2 = key_volt_hist_hi;
  sVar5 = -(ushort)(sVar2 != -1);
  if ((-(ushort)(sVar2 != -1) != 0 || sVar2 != -1) ||
     (uVar3 = out_diag_state_b, ((byte)((ushort)uVar3 >> 8) & 8) != 8)) {
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 & 0xffdf;
    ign_diag_enable_delay = 0x20;
    return sVar5;
  }
  uVar4 = sync_status;
  if ((uVar4 & 0x100) == 0) {
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 | 0x20;
    ign_diag_enable_delay = 0x20;
    return sVar5;
  }
  cVar1 = ign_diag_enable_delay;
  if (cVar1 == '\0') {
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 | 0x20;
    return sVar5;
  }
  ign_diag_enable_delay = cVar1 + -1;
  uVar4 = ign_coil_a_flags;
  ign_coil_a_flags = uVar4 & 0xffdf;
  return sVar5;
}



//////// ign_diag_init_thresholds @ 117e2c  size 34
// callers: 

/* [med/b10] init ign-coil diag thresholds F918..F91E from cal 0x2758 */

void ign_diag_init_thresholds(void)

{
  ign_coil_diag_thresh = ign_coil_diag_thresh_cal;
  DAT_00f91a = DAT_10a75a;
  DAT_00f91c = DAT_10a75c;
  DAT_00f91e = DAT_10a75e;
  return;
}



//////// hw_ign_outputs_off @ 117e4e  size 76
// callers: 118576 13dc08

/* [low/os] ign outputs off (0x117D78) + driver error counters 0xE63E/0xE640 */

void hw_ign_outputs_off(byte param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  hw_ign_outputs_init();
  bVar1 = hw_driver_err_cnt_a;
  bVar2 = hw_driver_err_cnt_a;
  if (param_1 == bVar2 || param_1 < bVar1) {
    cVar3 = hw_driver_err_cnt_a;
    hw_driver_err_cnt_a = cVar3 - param_1;
  }
  else {
    hw_driver_err_cnt_a = 0;
  }
  bVar1 = hw_driver_err_cnt_a;
  if (bVar1 < 0x80) {
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 & 0xfeff;
  }
  else {
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 | 0x100;
  }
  bVar1 = hw_driver_err_cnt_b;
  bVar2 = hw_driver_err_cnt_b;
  if (param_1 == bVar2 || param_1 < bVar1) {
    cVar3 = hw_driver_err_cnt_b;
    hw_driver_err_cnt_b = cVar3 - param_1;
  }
  else {
    hw_driver_err_cnt_b = 0;
  }
  bVar1 = hw_driver_err_cnt_b;
  if (bVar1 < 0x80) {
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 & 0xfdff;
  }
  else {
    uVar4 = ign_coil_a_flags;
    ign_coil_a_flags = uVar4 | 0x200;
  }
  return;
}



//////// init_adc_minmax @ 117e9a  size 18
// callers: 118576

/* [low/os] 0xF958/0xF95A=0x3FF */

void init_adc_minmax(void)

{
  adc_track_min = 0x3ff;
  adc_track_max = 0x3ff;
  return;
}



//////// os_vec_7d_fwd @ 117eac  size 4
// callers: 

/* [med/b10] forwarder to boot-block vector 0x1F4 (trap 0x7D) */

void os_vec_7d_fwd(void)

{
  isr_vec7d_trap_inj_init();
  return;
}



//////// hw_outputs_off_cc11_14 @ 117eb0  size 138
// callers: 118576 12e83e 118624 118698 13dd22

/* [med/os] CC11..CC14 (P2.11-14, injectors?) forced inactive; CC25, XP1IC/XP2IC sw-int setup */

void hw_outputs_off_cc11_14(void)

{
  ushort uVar1;
  
  uVar1 = inj_mode_flags;
  inj_mode_flags = uVar1 & 0xfff7;
  uVar1 = inj_mode_flags;
  inj_mode_flags = uVar1 & 0xfdff;
  uVar1 = P2;
  P2 = uVar1 | 0x2000;
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xdfff;
  uVar1 = DP2;
  DP2 = uVar1 | 0x2000;
  CC13 = 0xfff;
  CC13IC = 0x1c;
  uVar1 = CC13IC;
  CC13IC = uVar1 & 0xffbf;
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xff0f;
  uVar1 = P2;
  P2 = uVar1 | 0x2000;
  uVar1 = P2;
  P2 = uVar1 | 0x4000;
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xbfff;
  uVar1 = DP2;
  DP2 = uVar1 | 0x4000;
  CC14 = 0xfff;
  CC14IC = 0x1d;
  uVar1 = CC14IC;
  CC14IC = uVar1 & 0xffbf;
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xf0ff;
  uVar1 = P2;
  P2 = uVar1 | 0x4000;
  uVar1 = P2;
  P2 = uVar1 | 0x800;
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xf7ff;
  uVar1 = DP2;
  DP2 = uVar1 | 0x800;
  CC11 = 0xfff;
  CC11IC = 0x1e;
  uVar1 = CC11IC;
  CC11IC = uVar1 & 0xffbf;
  uVar1 = CCM2;
  CCM2 = uVar1 & 0xfff;
  uVar1 = P2;
  P2 = uVar1 | 0x800;
  uVar1 = P2;
  P2 = uVar1 | 0x1000;
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xefff;
  uVar1 = DP2;
  DP2 = uVar1 | 0x1000;
  CC12 = 0xfff;
  CC12IC = 0x1f;
  uVar1 = CC12IC;
  CC12IC = uVar1 & 0xffbf;
  uVar1 = CCM3;
  CCM3 = uVar1 & 0xfff0;
  uVar1 = P2;
  P2 = uVar1 | 0x1000;
  CC25 = 0xfff;
  CC25IC = 0x1a;
  uVar1 = CCM6;
  CCM6 = uVar1 & 0xff0f | 0x50;
  uVar1 = CC25IC;
  CC25IC = uVar1 | 0x40;
  XP2IC = 0xb;
  XP1IC = 10;
  inj_start_window = 0x78;
  return;
}



//////// inj_pins_set_high @ 117f3a  size 10
// callers: 12e746 12e8e8

/* [high/b11] [high/inj] drive injector pins P2.11-14 (0x800/0x1000/0x2000/0x4000) high = inactive
   (active-low injectors off) */

void inj_pins_set_high(void)

{
  ushort uVar1;
  
  uVar1 = P2;
  P2 = uVar1 | 0x2000;
  uVar1 = P2;
  P2 = uVar1 | 0x4000;
  uVar1 = P2;
  P2 = uVar1 | 0x800;
  uVar1 = P2;
  P2 = uVar1 | 0x1000;
  return;
}



//////// inj_cc_int_disable @ 117f44  size 10
// callers: 

/* [high/b11] [high/inj] clear IE bit (0x40) of CC13IC/CC14IC/CC11IC/CC12IC (injector compare
   interrupts off) */

void inj_cc_int_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC13IC;
  CC13IC = uVar1 & 0xffbf;
  uVar1 = CC14IC;
  CC14IC = uVar1 & 0xffbf;
  uVar1 = CC11IC;
  CC11IC = uVar1 & 0xffbf;
  uVar1 = CC12IC;
  CC12IC = uVar1 & 0xffbf;
  return;
}



//////// inj_cc_int_enable @ 117f4e  size 10
// callers: 

/* [high/b11] [high/inj] set IE bit (0x40) of CC13IC/CC14IC/CC11IC/CC12IC (injector compare
   interrupts on) */

void inj_cc_int_enable(void)

{
  ushort uVar1;
  
  uVar1 = CC13IC;
  CC13IC = uVar1 | 0x40;
  uVar1 = CC14IC;
  CC14IC = uVar1 | 0x40;
  uVar1 = CC11IC;
  CC11IC = uVar1 | 0x40;
  uVar1 = CC12IC;
  CC12IC = uVar1 | 0x40;
  return;
}



//////// io_debounce_p2_inputs @ 117f58  size 72
// callers: 13dc66 118576

/* [med/os] debounced P2 inputs (mask 0x3A8) -> 0xFDB6 */

void io_debounce_p2_inputs(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  ushort uVar6;
  
  uVar2 = P2;
  uVar1 = io_p2_debounced;
  uVar1 = (uVar2 ^ uVar1 ^ 0x180) & 0x3a8;
  sVar4 = T1;
  do {
    sVar5 = T1;
  } while ((ushort)(sVar5 - sVar4) < 10);
  if (uVar1 != 0) {
    uVar6 = P2;
    uVar2 = io_p2_debounced;
    uVar3 = io_p2_debounced;
    io_p2_debounced = (uVar6 ^ uVar2 ^ 0x180) & uVar1 ^ uVar3;
  }
  __atomic(1);
  uVar1 = DAT_00fdb0;
  DAT_00fdb0 = uVar1 & 0xffef;
  __atomic(1);
  return;
}



//////// lib_hysteresis_u16 @ 117fa0  size 30
// callers: 12b43e

/* [med/b11] [med/lib] Schmitt/hysteresis comparator: state->1 if val>on_thr, ->0 if val<=off_thr;
   returns state, sets PSW.USR0 */

undefined2 lib_hysteresis_u16(ushort param_1,ushort param_2,ushort param_3,undefined2 param_4)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  if ((char)param_4 == '\0') {
    if (param_2 < param_1) {
      param_4 = 1;
    }
  }
  else if (param_1 <= param_3) {
    param_4 = 0;
  }
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  return param_4;
}



//////// os_stub_ret @ 117fbe  size 2
// callers: 

/* [high/b11] [high/os] empty return stub (no callers) */

void os_stub_ret(void)

{
  return;
}



//////// init_wait_supply @ 117fc0  size 38
// callers: 118576

/* [med/os] wait <=150 ms (srvwdt) until A/D ch8 (0xF988) >= 0xD5 */

void init_wait_supply(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  
  sVar2 = T1;
  while ((uVar1 = adc_ch8_battery, (uVar1 & 0x3ff) < 0xd5 &&
         (sVar3 = T1, (ushort)(sVar3 - sVar2) <= (ushort)&idle_target_curve))) {
    __service_watchdog();
  }
  return;
}



//////// hw_init_ports @ 117fe6  size 84
// callers: 118576 118624

/* [med/os] port P3/P4/P6/P7/P8 data/dir/open-drain init + SPI output image 0xFDB4=0x800 */

void hw_init_ports(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  DAT_00fdb0 = 0;
  __atomic(1);
  uVar1 = P3;
  P3 = uVar1 & 0x6fff;
  uVar1 = DP3;
  DP3 = uVar1 & 0x6fff | 0x9000;
  uVar1 = P4;
  P4 = uVar1 & 0xffbf | 0x40;
  uVar1 = DP4;
  DP4 = uVar1 & 0xffbf | 0x40;
  uVar1 = P6;
  P6 = uVar1 & 0xff93 | 0x6c;
  uVar1 = DP6;
  DP6 = uVar1 & 0xff93 | 0x6c;
  uVar1 = P7;
  P7 = uVar1 & 0xfff7 | 8;
  uVar1 = DP7;
  DP7 = uVar1 & 0xfff7 | 8;
  uVar1 = P8;
  P8 = uVar1 & 0xff5e | 0x21;
  uVar1 = DP8;
  DP8 = uVar1 & 0xff5e | 0xa1;
  uVar1 = ODP3;
  ODP3 = uVar1 & 0x6fff;
  uVar1 = ODP6;
  ODP6 = uVar1 & 0xff93;
  uVar1 = ODP7;
  ODP7 = uVar1 & 0xfff7;
  uVar1 = ODP8;
  ODP8 = uVar1 & 0xff5e;
  out_driver_image = 0x800;
  uVar2 = out_driver_image;
  hw_spi_out_build(uVar2);
  return;
}


