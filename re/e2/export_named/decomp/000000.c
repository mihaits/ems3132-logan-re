
//////// isr_vec2a_asc0_tx @ 0000a8  size 4
// callers: 00323e

/* [high/b00] vector slot trap 0x2A (S0TINT): JMPS 0x35AA asc0_tx_isr; also entered by trap #0x2A
   from boot loop polling (0x3378) */

void isr_vec2a_asc0_tx(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = S0TIC;
  S0TIC = uVar2 & 0xff7f;
  bVar1 = asc0_tx_state;
  uVar2 = (ushort)bVar1;
  if (7 < uVar2) {
    uVar2 = 7;
  }
  (*(code *)(uint3)*(ushort *)(uint3)(uVar2 * 2 + 0x3c8))();
  return;
}



//////// isr_vec2b_asc0_rx @ 0000ac  size 4
// callers: 00323e

/* [high/b00] vector slot trap 0x2B (S0RINT): JMPS 0x3406 asc0_rx_isr; also trap #0x2B from boot
   loop (0x3370) */

void isr_vec2b_asc0_rx(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = S0RIC;
  S0RIC = uVar2 & 0xff7f;
  bVar1 = asc0_rx_state;
  uVar2 = (ushort)bVar1;
  if (6 < uVar2) {
    uVar2 = 6;
  }
  (*(code *)(uint3)*(ushort *)(uint3)(uVar2 * 2 + 0x3ba))();
  return;
}



//////// isr_vec48_trap_cc19_init @ 000120  size 4
// callers: 118e06

/* [high/b00] sw trap slot 0x48 -> 0x110330 -> 0x11692A os_trap48_cc19_init; trap from
   init_vbat_params 0x118EB4 */

void isr_vec48_trap_cc19_init(void)

{
  isr_vec48_trap_cc19_init_2();
  return;
}



//////// isr_vec5f_trap_sync_reset @ 00017c  size 4
// callers: 117a1e

/* [high/b00] sw trap slot 0x5F -> 0x11038C -> 0x1140C0; trap at crank_init 0x117A1E */

void isr_vec5f_trap_sync_reset(void)

{
  isr_vec5f_sync_reset();
  return;
}



//////// isr_vec60_trap_cc22_seq_start @ 000180  size 4
// callers: 118778

/* [high/b00] sw trap slot 0x60 -> 0x110390 -> 0x116D42; trap at 0x118788 hw_init_spi_inputs */

void isr_vec60_trap_cc22_seq_start(void)

{
  os_vec60_cc22_seq_start();
  return;
}



//////// isr_vec61_trap_asc0_bank_clear @ 000184  size 4
// callers: 001e0c

/* [high/b00] sw trap slot 0x61 -> boot 0x3672 (clear ASC0 bank 0xFCD6 RL0/RH0/RL1, clear FD06.14);
   trap from kline_init_sm 0x2170/0x223E */

void isr_vec61_trap_asc0_bank_clear(void)

{
  isr_trap61_kwp_rx_hdr_reset();
  return;
}



//////// isr_vec62_trap_spi_diag_debounce @ 000188  size 4
// callers: 118724

/* [high/b00] sw trap slot 0x62 -> 0x110398 -> 0x116D60; trap at 0x118774 (4 ms SPI refresh) */

void isr_vec62_trap_spi_diag_debounce(void)

{
  os_vec62_spi_diag_debounce();
  return;
}



//////// isr_vec63_trap_knock_init @ 00018c  size 4
// callers: 1135a6

/* [high/b00] sw trap slot 0x63 -> 0x11039C -> 0x116812; trap at sync_gained 0x1136C8 */

void isr_vec63_trap_knock_init(void)

{
  isr_vec63_knock_init();
  return;
}



//////// isr_vec64_trap_fatal_reset @ 000190  size 4
// callers: 13dfe2 13dfda 13dfde 11698c

/* [high/b00] sw trap slot 0x64 -> 0x1103A0 -> 0x11BCCA fatal srst; traps in idle_stepper_isr_cc19
   and os_fatal_64_a/b/c */

void isr_vec64_trap_fatal_reset(void)

{
  os_fatal_reason_ptr = 0xe631;
  os_fatal_reason_chk = 0x829e;
  do {
    __software_reset();
  } while( true );
}



//////// isr_vec66_trap_fatal_reset @ 000198  size 4
// callers: 1164ec 1136e8

/* [high/b00] sw trap slot 0x66 -> 0x1103A8 -> 0x11BCFE fatal srst; traps at 0x113944, 0x1166F2
   (invalid state) */

void isr_vec66_trap_fatal_reset(void)

{
  os_fatal_reason_ptr = 0xe62f;
  os_fatal_reason_chk = 0x829c;
  do {
    __software_reset();
  } while( true );
}



//////// isr_vec7d_trap_inj_init @ 0001f4  size 4
// callers: 117eac 113578

/* [high/b00] sw trap slot 0x7D -> 0x110404 -> 0x114E3E injector compare re-arm; traps at 0x113592,
   stub 0x117EAC */

void isr_vec7d_trap_inj_init(void)

{
  isr_vec_7d();
  return;
}



//////// isr_vec7e_trap_ign_sync_init @ 0001f8  size 4
// callers: 113d0e 1135a6 117d74

/* [high/b00] sw trap slot 0x7E -> 0x110408 -> 0x1159DE; traps at 0x1136C0, 0x113D84, stub 0x117D74
    */

void isr_vec7e_trap_ign_sync_init(void)

{
  isr_vec_7e();
  return;
}



//////// isr_vec7f_trap_1ms_ign @ 0001fc  size 4
// callers: 11614c

/* WARNING: Removing unreachable block (ram,0x115e96) */
/* WARNING: Removing unreachable block (ram,0x115ea4) */
/* WARNING: Removing unreachable block (ram,0x115c4e) */
/* WARNING: Removing unreachable block (ram,0x115ba8) */
/* WARNING: Removing unreachable block (ram,0x115c68) */
/* WARNING: Removing unreachable block (ram,0x115c76) */
/* WARNING: Removing unreachable block (ram,0x115dd6) */
/* WARNING: Removing unreachable block (ram,0x115e7c) */
/* [high/b00] sw trap slot 0x7F -> 0x11040C -> 0x115B18 (1 ms ignition routine); trap at 0x116376 in
   isr_cc26_tick_1ms */

void isr_vec7f_trap_1ms_ign(void)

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



//////// boot_export_table @ 000200  size 14
// callers: 

/* WARNING: Control flow encountered bad instruction data */
/* [high/b00] DATA not code: word 0xE206 + 15 far ptrs to boot services (0x323E,0x2810,0x269C
   erase,0x24CC program,0x1E0C,0x1DF2,0x1D78,0x1DA6,0x3230,0x33D0x2,0x2BD2
   crc16_a001,0x33D2x2,0x3F28 blank) used by app via extp #0 */

void boot_export_table(undefined1 param_1)

{
  short sVar1;
  ushort unaff_r6;
  undefined1 uStack0000;
  
  sVar1 = P3;
  P3 = sVar1 + 0x323e;
                    /* WARNING: Could not recover jumptable at 0x00020a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  if (((ushort)&param_1 & 0x3fff) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  (*(code *)(uint3)unaff_r6)();
  return;
}



//////// kwp_command_table @ 00027a  size 1
// callers: 

/* [high/g_boot] DATA: boot KWP2000 service-param table, 6-byte entries {match_key w, len/flags w,
   handler_ptr w}, ~40 entries 0x27A-0x369; scanned by boot dispatcher after service lookup */

void kwp_command_table(void)

{
  short sVar1;
  ushort unaff_r8;
  
  sVar1 = DPP0;
  DPP0 = sVar1 + sRam108816;
  sVar1 = DPP0;
  DPP0 = sVar1 + sRam10889c;
  sVar1 = DPP0;
  DPP0 = sVar1 + sRam10889c;
  DPP0 = uRam108002;
                    /* WARNING: Could not recover jumptable at 0x000290. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)(uint3)unaff_r8)();
  return;
}



//////// kwp_service_dispatch_map @ 00036a  size 1
// callers: 

/* WARNING: Control flow encountered bad instruction data */
/* [high/g_boot] DATA: 8x6-byte {service_id b, flag b, subtable_off w, seg w=0} mapping KWP SID
   0x21/27/31/34/35/3D/82/3E -> first entry in kwp_command_table 0x27A; walked by FUN_0004B8 (SID at
   RAM 0xFC1D) */

void kwp_service_dispatch_map(undefined1 param_1)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  short sVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  char in_RL2;
  char in_RH2;
  undefined1 uStack0000;
  
  uVar7 = (ushort)(byte)((char)((ushort)&param_1 >> 8) - in_RH2);
  uVar8 = uVar7 * 0x100;
  uVar2 = os_task_pending;
  uVar4 = os_task_overrun;
  uVar3 = os_task_pending;
  os_task_pending = uVar3 & 0xfffe | uVar2 & 1 ^ uVar4 & 1;
  cVar5 = UNK_00fe0a;
  UNK_00fe0a = cVar5 + '\b';
  bVar1 = in_RL2 != '\0' || in_RL2 == '\0' && CARRY2(uVar8,uVar8);
  uVar9 = CONCAT11((char)((uVar7 << 9) >> 8),-CARRY2(uVar8,uVar8) - in_RL2);
  uVar2 = DPP3;
  DPP3 = uVar2 + bVar1;
  sVar6 = Ram00fe0a;
  sRam10832e = (sRam10832e - sVar6) - (ushort)CARRY2(uVar2,(ushort)bVar1);
  cVar5 = DPP2._0_1_;
  lam_adapt_add_fast_hi = (lam_adapt_add_fast_hi - cVar5) - CARRY2(uVar9,uVar9);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//////// asc0_rx_state_table @ 0003ba  size 1
// callers: 

/* WARNING: Control flow encountered bad instruction data */
/* [high/g_boot] DATA: 7 word rx-state handlers (0x3428..0x35A8) for asc0_rx_isr 0x3406, indexed by
   asc0_rx_state 0xFC66 (<=6) */

void asc0_rx_state_table(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd68;
  DAT_00fd68 = uVar1 & 0xfff7;
  uVar1 = CC20;
  CC20 = uVar1 ^ uRam10b45e;
  uVar1 = CC20;
  uRam10b504 = uRam10b504 | uVar1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//////// asc0_tx_state_table @ 0003c8  size 1
// callers: 

/* WARNING: Control flow encountered bad instruction data */
/* [high/g_boot] DATA: 8 word tx-state handlers (0x35CC..0x3670) for asc0_tx_isr 0x35AA, indexed by
   asc0_tx_state 0xFC67 (<=7) */

void asc0_tx_state_table(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//////// kwp_session_start_hook @ 000400  size 22
// callers: 001e0c

/* [high/b00] KWP link established: boot_session_reset; in app mode far-call 0x110472 -> 0x122812 */

void kwp_session_start_hook(void)

{
  ushort uVar1;
  
  boot_session_reset();
  uVar1 = boot_mode_bits;
  if ((uVar1 & 0x10) == 0) {
    far_call_trampoline();
  }
  return;
}



//////// kwp_dispatch_request @ 000416  size 36
// callers: 001e0c

/* [high/b00] handle one received request: boot dispatcher 0x4B8; unhandled -> NRC 0x11 (boot) or
   app dispatcher 0x122868 via 0x110476 */

void kwp_dispatch_request(void)

{
  ushort uVar1;
  char cVar2;
  
  cVar2 = kwp_boot_service_dispatch();
  if (cVar2 == '\0') {
    uVar1 = boot_mode_bits;
    if ((uVar1 & 0x10) != 0) {
      kwp_send_neg_resp(0x11);
      return;
    }
    far_call_trampoline();
  }
  return;
}



//////// kwp_session_end_hook @ 00043a  size 24
// callers: 00244a

/* [high/b00] KWP link teardown: app mode far-call 0x11047A -> 0x1228B0; boot mode -> 0x5EE wipe +
   srst */

void kwp_session_end_hook(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  if ((uVar1 & 0x10) == 0) {
    far_call_trampoline();
    return;
  }
  boot_session_end_wipe_reset();
  return;
}



//////// kwp_post_response_hook @ 000452  size 26
// callers: 001e0c

/* [high/b00] after response sent (FD06.9): clear FD06.9, boot mode run deferred action 0x624, app
   mode call 0x11047E (rets) */

void kwp_post_response_hook(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xfdff;
  uVar1 = boot_mode_bits;
  if ((uVar1 & 0x10) == 0) {
    far_call_trampoline();
    return;
  }
  boot_post_response_action();
  return;
}



//////// kwp_send_neg_resp @ 00046c  size 30
// callers: 0009b0 000d6a 000b02 00135e 0010ca 001258 000e06 000bf8 000fca 000eda 000416 000502 00089c 00115c 000cd4

/* [high/b00] negative response in place: fc1e=SID, fc1d=0x7F, fc1f=NRC(r12), fc5c=3 */

void kwp_send_neg_resp(undefined1 param_1)

{
  undefined1 uVar1;
  
  uVar1 = kwp_resp_sid;
  kwp_req_subfn = uVar1;
  kwp_resp_sid = 0x7f;
  kwp_resp_byte0 = param_1;
  kwp_resp_ready = 3;
  return;
}



//////// boot_session_reset @ 00048a  size 46
// callers: 000400

/* [high/b00] clear FD0A.0-5/.8, fcb0/fcb1/fcb2; if cal 0x7FF0 != 0xFF load security retry delay
   fca6=1250 */

void boot_session_reset(void)

{
  ushort uVar1;
  
  uVar1 = diag_session_flags;
  diag_session_flags = uVar1 & 0xfffe;
  uVar1 = diag_session_flags;
  diag_session_flags = uVar1 & 0xfffd;
  uVar1 = diag_session_flags;
  diag_session_flags = uVar1 & 0xfffb;
  uVar1 = diag_session_flags;
  diag_session_flags = uVar1 & 0xfff7;
  uVar1 = diag_session_flags;
  diag_session_flags = uVar1 & 0xffef;
  uVar1 = diag_session_flags;
  diag_session_flags = uVar1 & 0xffdf;
  uVar1 = diag_session_flags;
  diag_session_flags = uVar1 & 0xfeff;
  boot_erase_status = 0;
  boot_memcheck_status = 0;
  boot_post_resp_action = 0;
  if (boot_seckey_fail_marker != -1) {
    kwp_sec_retry_delay = 0x4e2;
  }
  return;
}



//////// kwp_boot_service_dispatch @ 0004b8  size 74
// callers: 000416

/* [high/b00] table dispatcher: service table 0x36A (8 x {SID,n,farptr}) -> 6-byte subentries
   {sub,flags,len,pad,handler}; flags b0 boot-only, b1 wildcard, b2 delegate to app, b3 no length
   check; returns handled flag */

ushort kwp_boot_service_dispatch(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 extraout_RH4;
  byte bVar5;
  ushort unaff_r7;
  bool bVar6;
  ushort extraout_r10;
  short extraout_r11;
  ushort local_c;
  short sVar7;
  
  uVar4 = 0x36a;
  local_c = 0x36a;
  sVar7 = 0;
  bVar5 = 0;
  bVar6 = false;
  while ((bVar5 < 8 && (!bVar6))) {
    cVar2 = kwp_resp_sid;
    if (*(char *)(uint3)local_c == cVar2) {
      uVar4 = load_far_ptr(sVar7);
      DPP0 = 0x42;
      unaff_r7 = extraout_r10 | extraout_r11 << 0xe;
      bVar6 = true;
    }
    else {
      bVar5 = bVar5 + 1;
      uVar4 = local_c + 6;
      sVar7 = sVar7 + (ushort)(0xfff9 < local_c);
      local_c = uVar4;
    }
  }
  if (bVar6) {
    bVar5 = 0;
    uVar4 = 0;
    bVar6 = false;
    while ((bVar5 < *(byte *)(uint3)(local_c + 1) && (!bVar6))) {
      bVar1 = *(byte *)(uint3)(unaff_r7 + 1);
      if (((bVar1 & 2) == 0) && (cVar2 = kwp_req_subfn, *(char *)(uint3)unaff_r7 != cVar2)) {
        bVar5 = bVar5 + 1;
        unaff_r7 = unaff_r7 + 6;
      }
      else {
        uVar4 = boot_mode_bits;
        if (((uVar4 & 0x10) == 0) && ((bVar1 & 1) != 0)) {
          kwp_send_neg_resp(0x11);
          uVar4 = 3;
          bVar6 = true;
        }
        else {
          uVar4 = boot_mode_bits;
          if (((uVar4 & 0x10) == 0) && ((bVar1 & 4) != 0)) {
            uVar4 = 0;
            bVar6 = true;
          }
          else {
            if (((bVar1 & 8) == 0) &&
               (cVar2 = kwp_resp_ready, *(char *)(uint3)(unaff_r7 + 2) != cVar2)) {
              kwp_send_neg_resp(0x12);
            }
            else {
              (*(code *)(uint3)*(ushort *)(uint3)(unaff_r7 + 4))();
            }
            uVar4 = 3;
            bVar6 = true;
          }
        }
      }
    }
    uVar4 = local_c + 1 & 0xff00 | uVar4 >> 1;
  }
  else {
    uVar3 = boot_mode_bits;
    if ((uVar3 & 0x10) == 0) {
      uVar4 = uVar4 & 0xff00;
    }
    else {
      kwp_send_neg_resp(0x11);
      uVar4 = CONCAT11(extraout_RH4,1);
    }
  }
  return uVar4;
}



//////// kwp_boot_service_dispatch_frag502 @ 000502  size 236
// callers: 

/* WARNING: Removing unreachable block (ram,0x0004d8) */
/* WARNING: Removing unreachable block (ram,0x0004ea) */
/* WARNING: Removing unreachable block (ram,0x0004e8) */
/* WARNING: Removing unreachable block (ram,0x000526) */
/* WARNING: Removing unreachable block (ram,0x0005d4) */
/* WARNING: Removing unreachable block (ram,0x0005d0) */
/* [high/b00] not a function: tail of 0x4B8 split by Ghidra (bset r9.0 reached by fall-through from
   0x500) */

ushort kwp_boot_service_dispatch_frag502(short unaff_00000002)

{
  byte bVar1;
  char cVar2;
  bool bVar3;
  byte bVar4;
  ushort unaff_r7;
  ushort uVar5;
  
  bVar4 = 0;
  uVar5 = 0;
  bVar3 = false;
  while ((bVar4 < *(byte *)(uint3)(unaff_00000002 + 1U) && (!bVar3))) {
    bVar1 = *(byte *)(uint3)(unaff_r7 + 1);
    if (((bVar1 & 2) == 0) && (cVar2 = kwp_req_subfn, *(char *)(uint3)unaff_r7 != cVar2)) {
      bVar4 = bVar4 + 1;
      unaff_r7 = unaff_r7 + 6;
    }
    else {
      uVar5 = boot_mode_bits;
      if (((uVar5 & 0x10) == 0) && ((bVar1 & 1) != 0)) {
        kwp_send_neg_resp(0x11);
        uVar5 = 3;
        bVar3 = true;
      }
      else {
        uVar5 = boot_mode_bits;
        if (((uVar5 & 0x10) == 0) && ((bVar1 & 4) != 0)) {
          uVar5 = 0;
          bVar3 = true;
        }
        else {
          if (((bVar1 & 8) == 0) &&
             (cVar2 = kwp_resp_ready, *(char *)(uint3)(unaff_r7 + 2) != cVar2)) {
            kwp_send_neg_resp(0x12);
          }
          else {
            (*(code *)(uint3)*(ushort *)(uint3)(unaff_r7 + 4))();
          }
          uVar5 = 3;
          bVar3 = true;
        }
      }
    }
  }
  return unaff_00000002 + 1U & 0xff00 | uVar5 >> 1;
}



//////// boot_session_end_wipe_reset @ 0005ee  size 54
// callers: 00043a

/* [high/b00] boot mode: zero preserved RAM 0xE7A0-0xE7BF and 0xFDFC-0xFDFF (authorization mirrors,
   proto flags) then srst via 0x19EE */

void boot_session_end_wipe_reset(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  if ((uVar1 & 0x10) != 0) {
    for (uVar1 = 0xe7a0; uVar1 < 0xe7bf; uVar1 = uVar1 + 2) {
      *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
    }
    for (uVar1 = 0xfdfc; uVar1 < 0xfdff; uVar1 = uVar1 + 2) {
      *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
    }
    boot_software_reset();
  }
  return;
}



//////// boot_post_response_action @ 000624  size 46
// callers: 000452

/* [high/b00] run deferred action fcb2: 1 flash erase 0x1368, 2 jump to downloaded RAM routine
   0xE014 (via 0x13E8), 3 clear FD06.8 (0x13EE); then fcb2=0 */

void boot_post_response_action(void)

{
  short sVar1;
  
  sVar1 = boot_post_resp_action;
  if (sVar1 == 1) {
    boot_job_erase_flash();
  }
  else {
    sVar1 = boot_post_resp_action;
    if (sVar1 == 3) {
      boot_job_handover_done();
    }
    else {
      sVar1 = boot_post_resp_action;
      if (sVar1 == 2) {
        boot_job_exec_ram_routine();
      }
    }
  }
  boot_post_resp_action = 0;
  return;
}



//////// boot_mem_check_result @ 000652  size 122
// callers: 002810

/* [high/b00] completion callback of memory-CRC engine 0x2810 (was misnamed boot_send_response):
   updates routine-0x82 status fcb1 from fc78 result bits, chains app->cal stage, sets FD0A.5; else
   calls app 0x12A5C2 self-test reporter */

ushort boot_mem_check_result(void)

{
  char cVar1;
  ushort uVar2;
  bool bVar3;
  ushort uVar4;
  undefined1 uVar5;
  ushort uVar6;
  
  cVar1 = boot_memcheck_status;
  uVar6 = cks_memcheck_flags;
  if (cVar1 == '\x01') {
    uVar5 = 1;
    if ((uVar6 & 0x100) == 0) {
      if ((uVar6 & 8) == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = uVar6 & 1;
        if (uVar4 == 0) {
          uVar5 = 4;
        }
        else {
          uVar2 = diag_session_flags;
          if ((uVar2 & 0x10) != 0) {
            uVar2 = diag_session_flags;
            diag_session_flags = uVar2 | 0x20;
          }
          uVar5 = 2;
        }
      }
    }
    else {
      uVar4 = uVar6 & 0x20;
      if (uVar4 == 0) {
        uVar5 = 8;
      }
      else {
        uVar6 = 4;
      }
    }
    boot_memcheck_status = uVar5;
    cks_memcheck_flags = uVar6;
  }
  else {
    if ((boot_app_valid_flag < 0xf0) || (boot_app_valid_flag == 0xff)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if (bVar3) {
      uVar4 = far_call_trampoline();
    }
    else {
      uVar4 = 0;
    }
  }
  return uVar4;
}



//////// crc16_ccitt @ 0006cc  size 72
// callers: 001476 000fca 000eda 0010ca 00115c

/* [high/b00] CRC-16 poly 0x8408 reflected, init 0xFFFF, no xorout, over r13 bytes at near ptr r12;
   callers check X.25 residue 0xF0B8 */

ushort crc16_ccitt(short param_1,byte param_2)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = 0xffff;
  for (uVar1 = 0; (byte)uVar1 < param_2; uVar1 = (ushort)(byte)((byte)uVar1 + 1)) {
    uVar4 = (ushort)*(byte *)((uint3)(param_1 + uVar1 & 0x3fff) + 0x108000);
    bVar2 = 0;
    do {
      if (((uVar3 ^ uVar4) & 1) == 0) {
        uVar3 = uVar3 >> 1;
      }
      else {
        uVar3 = uVar3 >> 1 ^ 0x8408;
      }
      uVar4 = uVar4 >> 1;
      bVar2 = bVar2 + 1;
    } while (bVar2 < 8);
  }
  return uVar3;
}



//////// boot_memcpy_far_to_near @ 000714  size 30
// callers: 0009b0 000816 00089c

/* [high/b00] copy r15 bytes from far r13:r12 to near r14 (near ret) */

void boot_memcpy_far_to_near(ushort param_1,ushort param_2,byte param_3)

{
  byte bVar1;
  
  for (bVar1 = 0; bVar1 < param_3; bVar1 = bVar1 + 1) {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = *(undefined1 *)(uint3)param_1;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
  }
  return;
}



//////// boot_flash_write_byte @ 000732  size 32
// callers: 0007e0 000bf8 001368 0007bc

/* [high/b00] program byte r14 at far r13:r12 via 0x2E70 using buffer fc27; needs flash key
   fcd2/fcd3=F0/5A; returns FD06.0 */

void boot_flash_write_byte(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  boot_flash_byte_buf = (char)param_3;
  boot_flash_write(param_1,param_2,0xfc27,1,param_3);
  return;
}



//////// boot_progrec_write_marker @ 000752  size 38
// callers: 000fca

/* [high/b00] program byte r14 at programming-history record (r13:r12)+0x2D (0x5C valid / 0x00
   failed) */

void boot_progrec_write_marker(ushort param_1,short param_2,undefined2 param_3)

{
  boot_flash_byte_buf = (char)param_3;
  boot_flash_write(param_1 + 0x2d,param_2 + (ushort)(0xffd2 < param_1),0xfc27,1,param_3);
  return;
}



//////// kwp_resp_74 @ 000778  size 22
// callers: 000fca 0007bc 000eda 0010ca

/* [high/b00] positive requestDownload response {0x74, r12}, fc5c=2 */

void kwp_resp_74(undefined1 param_1)

{
  kwp_resp_sid = 0x74;
  kwp_req_subfn = param_1;
  kwp_resp_ready = 2;
  return;
}



//////// boot_progrec_last_index @ 00078e  size 46
// callers: 000fca 00089c

/* [high/b00] index 0..7 of last used 0x30-byte programming-history record at 0x3D74 (record i+1
   status byte +0x2D == 0xFF ends) */

undefined2 boot_progrec_last_index(short param_1)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 0;
  for (; (uVar1 = (ushort)bVar2, uVar1 < 7 && (uVar1 = param_1 + 0x5d, *(char *)(uint3)uVar1 != -1))
      ; param_1 = param_1 + 0x30) {
    bVar2 = bVar2 + 1;
  }
  return CONCAT11((char)(uVar1 >> 8),bVar2);
}



//////// boot_mark_programmed @ 0007bc  size 36
// callers: 000fca

/* [high/b00] write 0xF0 to cal 0x7FF2 (flash 0x10FFF2), clear FD0A.5 and flash key, respond
   {0x74,code} */

void boot_mark_programmed(undefined1 param_1)

{
  ushort uVar1;
  
  boot_flash_write_byte((short)&boot_app_valid_flag,0x10,0xf0);
  uVar1 = diag_session_flags;
  diag_session_flags = uVar1 & 0xffdf;
  flash_write_key_hi = 0;
  flash_write_key_lo = 0;
  kwp_resp_74(param_1);
  return;
}



//////// boot_flash_erase_group @ 0007e0  size 54
// callers: 001368

/* [high/b00] erase sector group r12 (0 cal 32K, 1 EEPROM 2x8K, 2 program 3x64K, 3 none) unless
   blank; group 0 first clears cal 0x7FF2; returns 1 ok */

undefined1 boot_flash_erase_group(char param_1)

{
  char cVar1;
  undefined1 uVar2;
  
  cVar1 = boot_flash_region_blank(param_1);
  if (cVar1 == '\0') {
    if (param_1 == '\0') {
      boot_flash_write_byte((short)&boot_app_valid_flag,0x10,0);
    }
    cVar1 = boot_flash_region_erase(param_1);
    if (cVar1 == '\0') {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}



//////// kwp_rdlid80_ecu_ident @ 000816  size 134
// callers: 

/* [high/b00] SID 0x21 LID 0x80: 24-byte ident (app callback 0x12298A via cal pointer list 0x1153E0
   + 5 bytes from record 0x3D7D) or zeros if not programmed */

void kwp_rdlid80_ecu_ident(void)

{
  byte bVar1;
  bool bVar2;
  ushort uVar3;
  
  kwp_resp_sid = 0x61;
  kwp_resp_ready = 0x1a;
  if ((boot_app_valid_flag < 0xf0) || (boot_app_valid_flag == 0xff)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if (bVar2) {
    far_call_trampoline(0x3d74,0);
    boot_memcpy_far_to_near(0x3d7d,0,0xfc28,5);
  }
  else {
    uVar3 = 0;
    do {
      (&kwp_resp_byte0)[uVar3] = 0;
      bVar1 = (char)uVar3 + 1;
      uVar3 = (ushort)bVar1;
    } while (bVar1 < 0x18);
  }
  return;
}



//////// kwp_rdlid_prog_history @ 00089c  size 276
// callers: 

/* [high/b00] SID 0x21 LID 0xF0-0xFF: return 24-byte half of a programming-history record at 0x3D74
   (F0/F1 first record, F2-FF newest-n); read only (was kwp_rw_param) */

void kwp_rdlid_prog_history(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  byte bVar5;
  char cVar6;
  bool bVar7;
  ushort local_c;
  short local_a;
  
  bVar7 = false;
  local_c = 0x3d74;
  local_a = 0;
  cVar6 = kwp_req_subfn;
  if (cVar6 == -0x10) {
    bVar7 = true;
  }
  else if (cVar6 != -0xf) {
    bVar5 = boot_progrec_last_index(0x3d74,0);
    uVar1 = (ushort)bVar5 * 0x30 + 0x3d74;
    bVar2 = (byte)(0xffU - cVar6) >> 1;
    uVar4 = PSW;
    bVar7 = (uVar4 & 2) != 0;
    if (((bVar5 != 0) || (bVar2 != 0)) && (bVar5 < bVar2)) {
      kwp_send_neg_resp(0x12);
      return;
    }
    local_c = uVar1 + (ushort)bVar2 * -0x30;
    local_a = -(ushort)(uVar1 < (ushort)bVar2 * 0x30);
  }
  uVar1 = boot_mode_bits;
  if (((uVar1 & 0x10) == 0) && (cVar6 = far_call_trampoline(), cVar6 == '\0')) {
    kwp_send_neg_resp(0x22);
  }
  else {
    if (bVar7) {
      kwp_resp_ready = 0x18;
    }
    else {
      kwp_resp_ready = 0x18;
      bVar7 = 0xffe7 < local_c;
      local_c = local_c + 0x18;
      local_a = local_a + (ushort)bVar7;
    }
    kwp_resp_sid = 0x61;
    uVar3 = kwp_resp_ready;
    boot_memcpy_far_to_near(local_c,local_a,0xfc1f,uVar3);
    cVar6 = kwp_resp_ready;
    kwp_resp_ready = cVar6 + '\x02';
  }
  return;
}



//////// kwp_rdlid_sw_ident @ 0009b0  size 338
// callers: 

/* [high/b00] SID 0x21 LID 0x9A-0x9C (boot-only, needs FD0A.8): ID strings from boot 0x3F00-0x3FE5,
   app 0x110040, cal 0x10804E */

void kwp_rdlid_sw_ident(void)

{
  bool bVar1;
  char cVar2;
  ushort uVar3;
  
  cVar2 = kwp_req_subfn;
  uVar3 = diag_session_flags;
  if ((uVar3 & 0x100) == 0) {
    kwp_send_neg_resp(0x22);
  }
  else {
    kwp_resp_sid = 0x61;
    if (cVar2 == -0x66) {
      boot_memcpy_far_to_near(0x3f00,0,0xfc1f,0x10);
      boot_memcpy_far_to_near(0x3f10,0,0xfc2f,0x10);
      boot_memcpy_far_to_near(0x3f98,0,0xfc3f,0xe);
      kwp_resp_ready = 0x30;
    }
    else if (cVar2 == -0x65) {
      boot_memcpy_far_to_near(0x3f20,0,0xfc1f,8);
      boot_memcpy_far_to_near(0x3f50,0,0xfc27,0xc);
      boot_memcpy_far_to_near(0x3f80,0,0xfc33,0xc);
      boot_memcpy_far_to_near(0x3f8c,0,0xfc3f,0xc);
      kwp_resp_ready = 0x2e;
    }
    else {
      boot_memcpy_far_to_near(0x3fa6,0,0xfc1f,0xc);
      boot_memcpy_far_to_near(0x3fda,0,0xfc2b,0xc);
      if ((boot_app_valid_flag < 0xf0) || (boot_app_valid_flag == 0xff)) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
      if (bVar1) {
        boot_memcpy_far_to_near(0x40,0x11,0xfc37,0xc);
        boot_memcpy_far_to_near(0x804e,0x10,0xfc43,0xc);
      }
      else {
        uVar3 = 0;
        do {
          (&DAT_00fc37)[uVar3] = 0xff;
          uVar3 = (ushort)(byte)((char)uVar3 + 1);
        } while (uVar3 < 0x18);
      }
      kwp_resp_ready = 0x32;
    }
  }
  return;
}



//////// kwp_security_request_seed @ 000b02  size 246
// callers: 

/* [high/b00] securityAccess requestSeed levels 0x81/0xFD: preconditions FDFE.0, !FD0A.0, fca6==0,
   app permission; returns 4-byte seed, sets FD0A.0/.6, fc19=0x20; in app mode hands over to
   boot_main_loop (function level only) */

void kwp_security_request_seed(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  char cVar4;
  undefined4 uVar5;
  undefined1 local_8;
  undefined1 uStack_7;
  undefined1 local_6;
  undefined1 uStack_5;
  
  cVar1 = kwp_req_subfn;
  uVar3 = kline_proto_flags;
  if (((((uVar3 & 1) == 0) || (uVar3 = diag_session_flags, (uVar3 & 1) != 0)) ||
      (sVar2 = kwp_sec_retry_delay, sVar2 != 0)) ||
     (((uVar3 = boot_mode_bits, (uVar3 & 0x10) == 0 &&
       ((cVar1 != -0x7f || (cVar4 = far_call_trampoline(), cVar4 == '\0')))) &&
      ((cVar1 != -3 || (cVar4 = far_call_trampoline(), cVar4 == '\0')))))) {
    kwp_send_neg_resp(0x22);
  }
  else {
    uVar3 = diag_session_flags;
    diag_session_flags = uVar3 | 0x40;
    boot_mode_flag = 0x20;
    uVar5 = kwp_get_seed(0x13f6);
    if (cVar1 == -0x7f) {
      kwp_key_calc_lvl1(0x3f3f,0x13f6);
    }
    else {
      kwp_key_algo((short)uVar5,(short)((uint)uVar5 >> 0x10));
    }
    uVar3 = diag_session_flags;
    diag_session_flags = uVar3 | 1;
    kwp_resp_ready = 6;
    kwp_resp_sid = 0x67;
    uStack_5 = (undefined1)((uint)uVar5 >> 0x18);
    kwp_resp_byte0 = uStack_5;
    local_6 = (undefined1)((uint)uVar5 >> 0x10);
    kwp_resp_byte1 = local_6;
    uStack_7 = (undefined1)((uint)uVar5 >> 8);
    kwp_resp_byte2 = uStack_7;
    local_8 = (undefined1)uVar5;
    kwp_resp_byte3 = local_8;
    uVar3 = boot_mode_bits;
    if ((uVar3 & 0x10) == 0) {
      uVar3 = boot_mode_bits;
      boot_mode_bits = uVar3 | 0x200;
      boot_post_resp_action = 3;
      far_call_trampoline();
      uVar3 = boot_mode_bits;
      boot_mode_bits = uVar3 | 0x100;
      boot_main_loop();
    }
  }
  return;
}



//////// kwp_security_send_key @ 000bf8  size 220
// callers: 

/* [high/b00] securityAccess sendKey levels 0x82/0xFE: compare via 0x1534/0x18A0; grant FD0A.1 or
   FD0A.8; on failure write 0x00 to cal 0x7FF0 and NRC 0x35; reload fca6 (function level only) */

void kwp_security_send_key(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 local_6;
  undefined2 local_4;
  
  uVar4 = diag_session_flags;
  if ((uVar4 & 1) == 0) {
    kwp_send_neg_resp(0x22);
  }
  else {
    kwp_sec_retry_delay = 0x4e2;
    uVar2 = kwp_resp_byte0;
    uVar3 = kwp_resp_byte1;
    local_4 = CONCAT11(uVar2,uVar3);
    uVar2 = kwp_resp_byte2;
    uVar3 = kwp_resp_byte3;
    local_6 = CONCAT11(uVar2,uVar3);
    cVar1 = kwp_req_subfn;
    if (cVar1 == -0x7e) {
      kwp_key_check_lvl1(local_6,local_4);
      uVar4 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
      uVar4 = PSW;
    }
    else {
      kwp_key_check_lvl2(local_6,local_4);
      uVar4 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
      uVar4 = PSW;
    }
    if ((uVar4 & 0x40) == 0) {
      uVar2 = kwp_req_subfn;
      flash_write_key_hi = 0xf0;
      flash_write_key_lo = 0x5a;
      boot_flash_write_byte(0xfff0,0x10,0);
      flash_write_key_hi = 0;
      flash_write_key_lo = 0;
      uVar4 = diag_session_flags;
      diag_session_flags = uVar4 & 0xfffe;
      kwp_send_neg_resp(0x35);
    }
    else {
      cVar1 = kwp_req_subfn;
      if (cVar1 == -0x7e) {
        uVar4 = diag_session_flags;
        diag_session_flags = uVar4 | 2;
      }
      else {
        uVar4 = diag_session_flags;
        diag_session_flags = uVar4 | 0x100;
      }
      kwp_resp_ready = 2;
      kwp_resp_sid = 0x67;
    }
  }
  return;
}



//////// kwp_routine81_flash_erase @ 000cd4  size 150
// callers: 

/* [high/b00] SID 0x31 routine 0x81: option 0x81/0x82 (len 5, needs FD0A.1) schedule erase action
   (0x82 includes program area, FD0A.7); option 0x01 returns status fcb0 */

void kwp_routine81_flash_erase(void)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  cVar1 = kwp_resp_byte0;
  if ((cVar1 == -0x7f) || (cVar1 == -0x7e)) {
    cVar2 = kwp_resp_ready;
    if (cVar2 == '\x05') {
      uVar4 = diag_session_flags;
      if ((uVar4 & 2) == 0) {
        kwp_send_neg_resp(0x33);
      }
      else {
        kwp_resp_ready = 3;
        kwp_resp_sid = 0x71;
        kwp_resp_byte0 = 1;
        if (cVar1 == -0x7e) {
          uVar4 = diag_session_flags;
          diag_session_flags = uVar4 | 0x80;
        }
        else {
          uVar4 = diag_session_flags;
          diag_session_flags = uVar4 & 0xff7f;
        }
        uVar4 = boot_mode_bits;
        boot_mode_bits = uVar4 | 0x200;
        boot_post_resp_action = 1;
      }
    }
    else {
      kwp_send_neg_resp(0x12);
    }
  }
  else if (cVar1 == '\x01') {
    cVar1 = kwp_resp_ready;
    if (cVar1 == '\x03') {
      kwp_resp_ready = 3;
      kwp_resp_sid = 0x71;
      uVar3 = boot_erase_status;
      kwp_resp_byte0 = uVar3;
    }
    else {
      kwp_send_neg_resp(0x12);
    }
  }
  else {
    kwp_send_neg_resp(0x12);
  }
  return;
}



//////// kwp_routine82_mem_check @ 000d6a  size 156
// callers: 

/* [high/b00] SID 0x31 routine 0x82: option 0 start flash CRC check (fcb1=1, fc78=0x80); option 1
   return fcb1 (1 run, 2 pass, 4 cal bad, 8 app bad) */

void kwp_routine82_mem_check(void)

{
  undefined1 uVar1;
  ushort uVar2;
  char cVar3;
  
  cVar3 = kwp_resp_byte0;
  if (cVar3 == '\0') {
    uVar2 = boot_mode_bits;
    if (((uVar2 & 0x10) == 0) && (cVar3 = far_call_trampoline(), cVar3 == '\0')) {
      kwp_send_neg_resp(0x22);
    }
    else {
      kwp_resp_ready = 3;
      kwp_resp_sid = 0x71;
      kwp_resp_byte0 = 1;
      cVar3 = boot_memcheck_status;
      if (cVar3 != '\x01') {
        boot_memcheck_status = 1;
        uVar2 = diag_session_flags;
        diag_session_flags = uVar2 & 0xfffb;
        uVar2 = diag_session_flags;
        diag_session_flags = uVar2 & 0xfff7;
        cks_memcheck_flags = 0x80;
      }
    }
  }
  else if (cVar3 == '\x01') {
    uVar2 = boot_mode_bits;
    if (((uVar2 & 0x10) == 0) && (cVar3 = far_call_trampoline(), cVar3 == '\0')) {
      kwp_send_neg_resp(0x22);
    }
    else {
      kwp_resp_ready = 3;
      kwp_resp_sid = 0x71;
      uVar1 = boot_memcheck_status;
      kwp_resp_byte0 = uVar1;
    }
  }
  else {
    kwp_send_neg_resp(0x12);
  }
  return;
}



//////// kwp_checksum_routine @ 000e06  size 212
// callers: 

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [high/b01] SID 0x31 routine 0xFA (boot only, needs FD0A.8): check 'MT' at RAM E012,
   crc16_a001(init=word E012, [farptr E004 .. word E008]) == word E000 -> resp 71 FA 01, fcb2=2 (run
   RAM routine E014); else NRC 0x22/0x40 */

undefined2 kwp_checksum_routine(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  undefined2 extraout_r10;
  undefined2 extraout_r11;
  
  cVar2 = kwp_resp_byte0;
  uVar3 = diag_session_flags;
  if ((uVar3 & 0x100) == 0) {
    uVar5 = kwp_send_neg_resp(0x11);
  }
  else if (cVar2 == '\0') {
    cVar2 = cksum_req_sig;
    if ((cVar2 == 'M') && (cVar2 = lam_heater1_diag_cnt, cVar2 == 'T')) {
      uVar5 = Ram00e012;
      sVar1 = Ram00e008;
      sVar4 = Ram00e004;
      load_far_ptr();
      DPP0 = 0x42;
      sVar4 = crc16_a001(uVar5,extraout_r10,extraout_r11,(sVar1 - sVar4) + 1);
      uVar5 = 0;
      if (sVar4 == _boot_ramcode_entry) {
        kwp_resp_ready = 3;
        kwp_resp_sid = 0x71;
        kwp_resp_byte0 = 1;
        uVar3 = boot_mode_bits;
        boot_mode_bits = uVar3 | 0x200;
        boot_post_resp_action = 2;
      }
      else {
        uVar5 = kwp_send_neg_resp(0x22);
      }
    }
    else {
      uVar5 = kwp_send_neg_resp(0x40);
    }
  }
  else {
    uVar5 = kwp_send_neg_resp(0x12);
  }
  return uVar5;
}



//////// kwp_flash_write_block @ 000eda  size 240
// callers: 

/* [high/b01] SID 0x34 sub 0x81/0x82: program <=48 bytes to flash cal [0x8000,0xFFEF] (0x82 also
   program 0x10000-0x3FFFF); frame CCITT residue 0xF0B8; needs FD0A.1 + erased FD0A.2/.3; resp 74
   02/04/0A (was kwp_transfer_data: not SID 0x36) */

void kwp_flash_write_block(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  char cVar6;
  short sVar7;
  undefined2 local_8;
  
  bVar4 = kwp_resp_byte3;
  cVar6 = kwp_resp_ready;
  if ((byte)(bVar4 + 8) == cVar6) {
    uVar5 = diag_session_flags;
    if ((uVar5 & 2) == 0) {
      kwp_send_neg_resp(0x33);
    }
    else {
      sVar7 = crc16_ccitt(0xfc1d,bVar4 + 8);
      if (sVar7 == -0xf48) {
        if ((bVar4 < 0x31) && (bVar4 != 0)) {
          uVar1 = kwp_resp_byte0;
          uVar2 = kwp_resp_byte1;
          uVar3 = kwp_resp_byte2;
          local_8 = CONCAT11(uVar2,uVar3);
          cVar6 = boot_addr_range_valid(local_8,uVar1,bVar4,0);
          if ((cVar6 == '\0') &&
             ((cVar6 = kwp_req_subfn, cVar6 != -0x7e ||
              (cVar6 = boot_addr_range_valid(local_8,uVar1,bVar4,2), cVar6 == '\0')))) {
            kwp_send_neg_resp(0x12);
          }
          else {
            cVar6 = kwp_req_subfn;
            if (((cVar6 == -0x7e) && (uVar5 = diag_session_flags, (uVar5 & 8) != 0)) ||
               (uVar5 = diag_session_flags, (uVar5 & 4) != 0)) {
              cVar6 = boot_flash_write(local_8,uVar1,0xfc23,bVar4);
              if (cVar6 == '\0') {
                kwp_resp_74(4);
              }
              else {
                kwp_resp_74(2);
              }
            }
            else {
              kwp_send_neg_resp(0x22);
            }
          }
        }
        else {
          kwp_send_neg_resp(0x12);
        }
      }
      else {
        kwp_resp_74(10);
      }
    }
  }
  else {
    kwp_send_neg_resp(0x12);
  }
  return;
}



//////// kwp_write_prog_record @ 000fca  size 256
// callers: 

/* [high/b01] SID 0x34 sub 0x83: write 48-byte programming record into first free of 7 slots at boot
   flash 0x3DA4 (+0x2D=0x5C valid), then set cal 0x7FF2=0xF0 (programmed); resp 74 02/04/08 */

void kwp_write_prog_record(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  short sVar4;
  
  uVar1 = diag_session_flags;
  if ((uVar1 & 2) == 0) {
    kwp_send_neg_resp(0x33);
  }
  else {
    sVar4 = crc16_ccitt(0xfc1d,0x38);
    if (sVar4 == -0xf48) {
      cVar3 = kwp_resp_byte0;
      if ((((cVar3 == '\0') && (cVar3 = kwp_resp_byte1, cVar3 == '\0')) &&
          (cVar3 = kwp_resp_byte2, cVar3 == '\0')) && (cVar3 = kwp_resp_byte3, cVar3 == '0')) {
        uVar1 = diag_session_flags;
        if ((uVar1 & 0x20) == 0) {
          kwp_send_neg_resp(0x22);
        }
        else {
          bVar2 = boot_progrec_last_index(0x3d74,0);
          if (bVar2 < 7) {
            sVar4 = (ushort)bVar2 * 0x30;
            uVar1 = sVar4 + 0x3da4;
            cVar3 = boot_flash_write(uVar1,0,0xfc23,0x18);
            if ((cVar3 == '\0') ||
               (cVar3 = boot_flash_write(sVar4 + 0x3dbc,0xffe7 < uVar1,0xfc3b,0x18), cVar3 == '\0'))
            {
              boot_progrec_write_marker(uVar1,0,0);
              kwp_resp_74(4);
            }
            else {
              boot_progrec_write_marker(uVar1,0,0x5c);
              boot_mark_programmed(2);
            }
          }
          else {
            boot_mark_programmed(8);
          }
        }
      }
      else {
        kwp_send_neg_resp(0x12);
      }
    }
    else {
      kwp_resp_74(10);
    }
  }
  return;
}



//////// kwp_write_sec_param @ 0010ca  size 146
// callers: 

/* [high/b01] SID 0x34 sub 0x88: program the 2-byte security parameter word at boot flash
   0x3D72/0x3D73; resp 74 02/04 */

void kwp_write_sec_param(void)

{
  ushort uVar1;
  char cVar2;
  short sVar3;
  
  uVar1 = diag_session_flags;
  if ((uVar1 & 2) == 0) {
    kwp_send_neg_resp(0x33);
  }
  else {
    sVar3 = crc16_ccitt(0xfc1d,10);
    if (sVar3 == -0xf48) {
      cVar2 = kwp_resp_byte0;
      if ((((cVar2 == '\0') && (cVar2 = kwp_resp_byte1, cVar2 == '\0')) &&
          (cVar2 = kwp_resp_byte2, cVar2 == '\0')) && (cVar2 = kwp_resp_byte3, cVar2 == '\x02')) {
        cVar2 = boot_flash_write(0x3d72,0,0xfc24,1);
        if ((cVar2 == '\0') || (cVar2 = boot_flash_write(0x3d73,0,0xfc23,1), cVar2 == '\0')) {
          kwp_resp_74(4);
        }
        else {
          kwp_resp_74(2);
        }
      }
      else {
        kwp_send_neg_resp(0x12);
      }
    }
    else {
      kwp_resp_74(10);
    }
  }
  return;
}



//////// kwp_read_memory @ 00115c  size 252
// callers: 

/* [high/b01] SID 0x35 sub 0x80 (requestUpload): read N<=48 bytes from cal [0x8000,0xFFEF],
   [0xFFF0,0xFFF7] or program [0x10000,0x3FFFF]; resp 75 80 addr N data ~crc16_ccitt; needs FD0A.1
   (+app hook 0x11049E in app mode). Was mislabelled flash program/erase */

void kwp_read_memory(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  ushort uVar6;
  undefined2 local_8;
  undefined1 local_4;
  undefined1 local_3;
  
  bVar4 = kwp_resp_byte3;
  uVar6 = diag_session_flags;
  if ((uVar6 & 2) == 0) {
    kwp_send_neg_resp(0x33);
  }
  else {
    uVar1 = kwp_resp_byte0;
    uVar2 = kwp_resp_byte1;
    uVar3 = kwp_resp_byte2;
    local_8 = CONCAT11(uVar2,uVar3);
    cVar5 = kwp_req_subfn;
    if ((((cVar5 == -0x80) && (bVar4 != 0)) && (bVar4 < 0x31)) &&
       (((cVar5 = boot_addr_range_valid(local_8,uVar1,bVar4,0), cVar5 != '\0' ||
         (cVar5 = boot_addr_range_valid(local_8,uVar1,bVar4,2), cVar5 != '\0')) ||
        (cVar5 = boot_addr_range_valid(local_8,uVar1,bVar4,1), cVar5 != '\0')))) {
      uVar6 = boot_mode_bits;
      if (((uVar6 & 0x10) == 0) && (cVar5 = far_call_trampoline(), cVar5 == '\0')) {
        kwp_send_neg_resp(0x22);
      }
      else {
        boot_read_mem(local_8,uVar1,0xfc23,bVar4);
        kwp_resp_ready = bVar4 + 8;
        kwp_resp_sid = 0x75;
        kwp_req_subfn = 0x80;
        uVar6 = crc16_ccitt(0xfc1d,bVar4 + 6);
        local_4 = (undefined1)~uVar6;
        (&kwp_resp_byte4)[bVar4] = local_4;
        local_3 = (undefined1)(~uVar6 >> 8);
        (&kwp_resp_byte5)[bVar4] = local_3;
      }
    }
    else {
      kwp_send_neg_resp(0x12);
    }
  }
  return;
}



//////// kwp_write_ram @ 001258  size 228
// callers: 

/* [high/b01] SID 0x3D writeMemoryByAddress: write <=48 bytes to RAM 0xE000-0xE1FF (RAM-routine
   download area); needs FD0A.8; resp 7D */

ushort kwp_write_ram(void)

{
  bool bVar1;
  short sVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  byte bVar7;
  ushort uVar8;
  ushort uVar9;
  undefined2 local_6;
  ushort local_4;
  
  uVar8 = diag_session_flags;
  if ((uVar8 & 0x100) == 0) {
    uVar8 = kwp_send_neg_resp(0x11);
  }
  else {
    cVar3 = kwp_resp_byte3;
    if (((cVar3 == '\0') || (bVar4 = kwp_resp_byte3, 0x30 < bVar4)) ||
       (cVar3 = kwp_req_subfn, cVar3 != '\0')) {
      uVar8 = kwp_send_neg_resp(0x12);
    }
    else {
      bVar4 = kwp_resp_byte3;
      bVar7 = kwp_resp_ready;
      if (bVar7 - 6 == (ushort)bVar4) {
        bVar4 = kwp_resp_byte0;
        local_4 = (ushort)bVar4;
        uVar5 = kwp_resp_byte1;
        uVar6 = kwp_resp_byte2;
        local_6 = CONCAT11(uVar5,uVar6);
        if (local_4 != 0 || 0xdfff < local_6) {
          bVar4 = kwp_resp_byte3;
          sVar2 = local_6 + bVar4;
          uVar9 = sVar2 - 1;
          sVar2 = (local_4 + CARRY2(local_6,(ushort)bVar4)) - (ushort)(sVar2 == 0);
          uVar8 = sVar2 - (ushort)(uVar9 < 0xe1ff);
          if (uVar8 == 0 && uVar9 == 0xe1ff || sVar2 == 0 && uVar9 < 0xe1ff) {
            uVar9 = 0;
            while( true ) {
              bVar4 = kwp_resp_byte3;
              if (bVar4 <= (byte)uVar9) break;
              *(undefined1 *)(uint3)local_6 = (&kwp_resp_byte4)[uVar9];
              bVar1 = 0xfffe < local_6;
              local_6 = local_6 + 1;
              uVar8 = local_4 + bVar1;
              uVar9 = (ushort)(byte)((byte)uVar9 + 1);
              local_4 = uVar8;
            }
            kwp_resp_sid = 0x7d;
            kwp_resp_ready = 1;
            return uVar8;
          }
        }
        uVar8 = kwp_send_neg_resp(0x12);
      }
      else {
        uVar8 = kwp_send_neg_resp(0x12);
      }
    }
  }
  return uVar8;
}



//////// kwp_stop_communication @ 00133c  size 18
// callers: 

/* [high/b01] SID 0x82 stopCommunication: resp C2, set FD06.6 -> session ends after response (boot:
   CPU reset) */

void kwp_stop_communication(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x40;
  kwp_resp_sid = 0xc2;
  kwp_resp_ready = 1;
  return;
}



//////// kwp_tester_present @ 00134e  size 16
// callers: 

/* [high/b01] SID 0x3E testerPresent: resp 7E */

void kwp_tester_present(void)

{
  kwp_resp_sid = 0x7e;
  kwp_resp_ready = 1;
  return;
}



//////// kwp_nrc_subfn_not_supported @ 00135e  size 10
// callers: 

/* [high/b01] catch-all sub-table entry: NRC 0x12 */

void kwp_nrc_subfn_not_supported(void)

{
  kwp_send_neg_resp(0x12);
  return;
}



//////// boot_job_erase_flash @ 001368  size 128
// callers: 000624

/* [high/b01] post-response job 1 (fcb2==1, after 31 81 8x F0 5A): copy fc20/fc21 to unlock
   fcd2/fcd3, erase cal 0x8000-0xFFFF + NVM 0x4000-0x7FFF (+program 0x10000-0x3FFFF if FD0A.7);
   invalidates cal 0x7FF2; status fcb0 1/2/4/8 */

void boot_job_erase_flash(void)

{
  undefined1 uVar1;
  ushort uVar2;
  char cVar3;
  
  boot_erase_status = 1;
  uVar2 = diag_session_flags;
  diag_session_flags = uVar2 & 0xfffb;
  uVar2 = diag_session_flags;
  diag_session_flags = uVar2 & 0xfff7;
  uVar2 = diag_session_flags;
  diag_session_flags = uVar2 | 0x10;
  uVar1 = kwp_resp_byte1;
  flash_write_key_hi = uVar1;
  uVar1 = kwp_resp_byte2;
  flash_write_key_lo = uVar1;
  cVar3 = boot_flash_erase_group(0);
  if ((cVar3 == '\0') || (cVar3 = boot_flash_erase_group(1), cVar3 == '\0')) {
    boot_flash_write_byte((short)&boot_app_valid_flag,0x10,0);
    boot_erase_status = 4;
    return;
  }
  uVar2 = diag_session_flags;
  diag_session_flags = uVar2 | 4;
  uVar2 = diag_session_flags;
  if ((uVar2 & 0x80) == 0) {
    boot_erase_status = 2;
    return;
  }
  uVar2 = diag_session_flags;
  diag_session_flags = uVar2 & 0xff7f;
  cVar3 = boot_flash_erase_group(2);
  if (cVar3 == '\0') {
    boot_flash_write_byte((short)&boot_app_valid_flag,0x10,0);
    boot_erase_status = 8;
    return;
  }
  uVar2 = diag_session_flags;
  diag_session_flags = uVar2 | 8;
  boot_erase_status = 2;
  return;
}



//////// boot_job_exec_ram_routine @ 0013e8  size 4
// callers: 000624

/* WARNING: Control flow encountered bad instruction data */
/* [high/b01] post-response job 2 (fcb2==2): jmps 0x00E014, run the RAM routine downloaded by SID
   0x3D and verified by 0xE06 */

void boot_job_exec_ram_routine(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



//////// boot_ret_stub_13ec @ 0013ec  size 2
// callers: 

/* [high/b01] unreferenced lone ret (padding/empty function) */

void boot_ret_stub_13ec(void)

{
  return;
}



//////// boot_job_handover_done @ 0013ee  size 4
// callers: 000624

/* [high/b01] post-response job 3 (fcb2==3): clear FD06.8 (app->boot K-line hand-over finished) */

void boot_job_handover_done(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xfeff;
  return;
}



//////// kwp_get_seed @ 0013f2  size 1
// callers: 000b02

/* [med/b01] security-access seed generator (function level): from ms counter FC96 and boot-flash
   constant word 0x3DA2/3 (=0x13F6, not a buffer); seed in FCB6/FCB8, returned r4/r5 */

undefined4 kwp_get_seed(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined1 auStack_c [6];
  
  uVar1 = os_ms_counter;
  uVar1 = crc16_ccitt(auStack_c,4);
  kwp_seed_w0 = uVar1;
  uVar2 = crc16_ccitt(auStack_c,4);
  kwp_seed_w1 = uVar2;
  uVar1 = kwp_seed_w0;
  return CONCAT22(uVar1,uVar2);
}



//////// kwp_key_calc_lvl1 @ 001476  size 190
// callers: 000b02

/* [high/b01] computes expected level-1 key (sub 0x81/0x82) into FCBE/FCC0 from seed FCB6/FCB8 and
   param word 0x3D72 (function level). Was kwp_seed_helper: it computes the key, not the seed */

void kwp_key_calc_lvl1(undefined2 param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined1 auStack_a [10];
  
  uVar2 = kwp_seed_w0;
  kwp_key1_mix_in = uVar2;
  kwp_key_lvl1_mix_a();
  uVar1 = kwp_key1_mix_out._1_1_;
  uVar1 = kwp_key1_mix_out._0_1_;
  uVar2 = kwp_key1_mix_out;
  kwp_key1_tmp0 = uVar2;
  uVar2 = kwp_seed_w1;
  kwp_key1_mix_in = uVar2;
  kwp_key_lvl1_mix_b();
  uVar1 = kwp_key1_mix_out._1_1_;
  uVar1 = kwp_key1_mix_out._0_1_;
  uVar2 = kwp_key1_mix_out;
  kwp_key1_tmp1 = uVar2;
  uVar2 = crc16_ccitt(auStack_a,6);
  kwp_key1_exp_hi = uVar2;
  uVar2 = kwp_seed_w1;
  kwp_key1_mix_in = uVar2;
  kwp_key_lvl1_mix_a();
  uVar1 = kwp_key1_mix_out._1_1_;
  uVar1 = kwp_key1_mix_out._0_1_;
  kwp_key1_mix_in = param_1;
  kwp_key_lvl1_mix_b();
  uVar1 = kwp_key1_mix_out._1_1_;
  uVar1 = kwp_key1_mix_out._0_1_;
  uVar2 = crc16_ccitt(auStack_a,6);
  kwp_key1_exp_lo = uVar2;
  return;
}



//////// kwp_key_check_lvl1 @ 001534  size 36
// callers: 000bf8

/* [high/b01] compare received key r12/r13 with FCC0/FCBE; RL4=1 if equal (sendKey 0x82) */

int kwp_key_check_lvl1(ushort param_1,short param_2)

{
  short sVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  sVar1 = kwp_key1_exp_hi;
  uVar2 = kwp_key1_exp_lo;
  sVar1 = (sVar1 - param_2) - (ushort)(uVar2 < param_1);
  uVar3 = (undefined1)(uVar2 - param_1 >> 8);
  if (sVar1 == 0 && uVar2 - param_1 == 0) {
    return CONCAT22(sVar1,CONCAT11(uVar3,1));
  }
  return (uint)CONCAT21(sVar1,uVar3) << 8;
}



//////// kwp_key_lvl1_mix_a @ 001558  size 130
// callers: 001476

/* [high/b01] level-1 key mixing step A (function level): FCC2 -> FCC4 using saturating lib ops */

undefined4 kwp_key_lvl1_mix_a(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  undefined2 in_r4;
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 in_r5;
  undefined4 uStackY_10;
  
  uStackY_10 = CONCAT22(in_r5,in_r4);
  sVar5 = kwp_key1_mix_in;
  uVar1 = lib_div_s32_s16_sat(sVar5 >> 0xf,0xb2,param_1,param_2,param_3);
  uVar2 = lib_mul_sat_s16(uVar1,0xb2);
  uVar3 = kwp_key1_mix_in;
  uVar3 = lib_sub_sat_s16(uVar3,uVar2);
  uVar3 = lib_mul_sat_s16(uVar3,0xaa);
  uVar4 = lib_mul_sat_s16(uVar1,0x3f);
  sVar5 = lib_add_sat_s16(~uVar4 + 1,uVar3);
  if (sVar5 < 0) {
    sVar5 = lib_add_sat_s16(0x7673,sVar5);
  }
  kwp_key1_mix_out = sVar5;
  return uStackY_10;
}



//////// kwp_key_lvl1_mix_b @ 0015da  size 128
// callers: 001476

/* [high/b01] level-1 key mixing step B (function level): FCC2 -> FCC4 using saturating lib ops */

undefined4 kwp_key_lvl1_mix_b(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  undefined2 in_r4;
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  short sVar4;
  undefined2 in_r5;
  undefined4 uStackY_10;
  
  uStackY_10 = CONCAT22(in_r5,in_r4);
  sVar4 = kwp_key1_mix_in;
  uVar1 = lib_div_s32_s16_sat(sVar4 >> 0xf,0xb1,param_1,param_2,param_3);
  uVar2 = lib_mul_sat_s16(uVar1,0xb1);
  uVar3 = kwp_key1_mix_in;
  uVar3 = lib_sub_sat_s16(uVar3,uVar2);
  uVar3 = lib_mul_sat_s16(uVar3,0xab);
  uVar2 = lib_sub_sat_s16(~uVar1 + 1,uVar1);
  sVar4 = lib_add_sat_s16(uVar2,uVar3);
  if (sVar4 < 0) {
    sVar4 = lib_add_sat_s16(0x763d,sVar4);
  }
  kwp_key1_mix_out = sVar4;
  return uStackY_10;
}



//////// lib_mul_sat_s16 @ 00165a  size 72
// callers: 0015da 001558

/* [high/b01] saturating multiply r12(signed)*r13(unsigned) -> r4 clamped to 0x8000..0x7FFF */

uint lib_mul_sat_s16(ushort param_1,ushort param_2)

{
  ushort uVar2;
  uint uVar1;
  ushort uVar3;
  ushort uVar4;
  
  if ((short)param_1 < 0) {
    uVar4 = (ushort)((uint)-param_1 * (uint)param_2);
    uVar2 = (ushort)((uint)-param_1 * (uint)param_2 >> 0x10);
    uVar3 = uVar4;
    if ((uVar4 < 0x8001) && (uVar3 = uVar2, uVar2 == 0)) {
      return (uint)-uVar4;
    }
    return CONCAT22(uVar3,0x8000);
  }
  uVar1 = (uint)param_2 * (uint)param_1;
  uVar4 = (ushort)uVar1;
  uVar2 = (ushort)(uVar1 >> 0x10);
  if ((uVar4 < 0x8000) && (uVar4 = uVar2, uVar2 == 0)) {
    return uVar1;
  }
  return CONCAT22(uVar4,0x7fff);
}



//////// lib_div_s32_s16_sat @ 0016a2  size 60
// callers: 0015da 001558

/* [high/b01] saturating signed divide r13:r12 / r14 -> r4 (0x7FFF/0x8000 on overflow or /0) */

short lib_div_s32_s16_sat(undefined2 param_1,ushort param_2,ushort param_3)

{
  bool bVar1;
  short sVar2;
  int iVar3;
  
  if (param_3 != 0) {
    iVar3 = CONCAT22(param_2,param_1) / (int)(short)param_3;
    sVar2 = (short)iVar3;
    if (param_3 != 0 && iVar3 == sVar2) {
      return sVar2;
    }
    bVar1 = 0x7fff < param_2;
    param_2 = param_3;
    if (bVar1) {
      if (param_3 < 0x8000) {
        return -0x8000;
      }
      return 0x7fff;
    }
  }
  if (param_2 < 0x8000) {
    return 0x7fff;
  }
  return -0x8000;
}



//////// boot_rets_stub_16de @ 0016de  size 2
// callers: 

/* [high/b01] unreferenced lone rets (padding/empty function) */

void boot_rets_stub_16de(void)

{
  return;
}



//////// lib_sub_sat_s16 @ 0016e0  size 28
// callers: 0015da 001558

/* [high/b01] saturating signed subtract r4 = r12 - r13 */

short lib_sub_sat_s16(short param_1,short param_2)

{
  short sVar1;
  
  sVar1 = param_1 - param_2;
  if (param_1 < param_2) {
    if (0 < sVar1) {
      sVar1 = -0x8000;
    }
  }
  else if (sVar1 < 0) {
    return 0x7fff;
  }
  return sVar1;
}



//////// lib_add_sat_s16 @ 0016fc  size 22
// callers: 0015da 001558

/* [high/b01] saturating signed add r4 = r12 + r13 */

short lib_add_sat_s16(short param_1,short param_2)

{
  if (!SCARRY2(param_1,param_2)) {
    return param_1 + param_2;
  }
  if (param_1 + param_2 < 0) {
    return 0x7fff;
  }
  return -0x8000;
}



//////// boot_rets_stub_1712 @ 001712  size 2
// callers: 

/* [high/b01] unreferenced lone rets (padding/empty function) */

void boot_rets_stub_1712(void)

{
  return;
}



//////// kwp_key_algo @ 001714  size 396
// callers: 000b02

/* [high/b01] computes expected level-2 key (sub 0xFD/0xFE) into FCCA/FCCC (intermediates FCC6/FCC8)
   (function level) */

void kwp_key_algo(ushort param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  undefined2 uVar5;
  uint uVar6;
  undefined4 uVar7;
  
  uVar2 = param_2 >> 8;
  lib_popcount32(param_1,param_2,0x65,(char)(param_1 >> 8),0xac,param_1,param_2);
  uVar1 = PSW;
  if ((uVar1 & 2) != 0) {
    param_1 = param_1 >> 1 | param_2 << 0xf;
    param_2 = param_2 >> 1;
    uVar1 = PSW;
    if ((uVar1 & 2) != 0) {
      param_2 = param_2 | 0x8000;
    }
  }
  uVar6 = CONCAT22(param_2,param_1);
  bVar4 = (byte)uVar2 % 3;
  if (bVar4 == 0) {
    uVar6 = kwp_key_xform0(param_1 & 0xff,(char)(param_1 >> 8),param_2 & 0xff,(char)(param_2 >> 8));
  }
  if (bVar4 == 1) {
    uVar6 = kwp_key_xform1((short)(uVar6 & 0xff00ff),(char)(uVar6 >> 8),
                           (short)((uVar6 & 0xff00ff) >> 0x10),(char)(uVar6 >> 0x18));
  }
  if (bVar4 == 2) {
    uVar6 = kwp_key_xform2((short)(uVar6 & 0xff00ff),(char)(uVar6 >> 8),
                           (short)((uVar6 & 0xff00ff) >> 0x10),(char)(uVar6 >> 0x18));
  }
  uVar7 = lib_near_to_far(0xffff,uVar6);
  uVar5 = crc16_a001((short)uVar7,(short)((uint)uVar7 >> 0x10),6);
  kwp_key_w0 = uVar5;
  uVar7 = lib_near_to_far(0xffff);
  uVar5 = crc16_a001((short)uVar7,(short)((uint)uVar7 >> 0x10),6);
  kwp_key_w1 = uVar5;
  kwp_key_w2 = (short)uVar6;
  kwp_key_w3 = (short)(uVar6 >> 0x10);
  uVar2 = kwp_key_w1;
  uVar1 = kwp_key_w0;
  uVar3 = kwp_key_w2;
  kwp_key_w2 = uVar3 ^ uVar1;
  uVar1 = kwp_key_w3;
  kwp_key_w3 = uVar1 ^ uVar2;
  return;
}



//////// kwp_key_check_lvl2 @ 0018a0  size 20
// callers: 000bf8

/* [high/b01] compare received key r12/r13 with FCCA/FCCC; RL4=1 if equal (sendKey 0xFE) */

undefined1 kwp_key_check_lvl2(short param_1,short param_2)

{
  short sVar1;
  
  sVar1 = kwp_key_w3;
  if ((param_2 == sVar1) && (sVar1 = kwp_key_w2, param_1 == sVar1)) {
    return 1;
  }
  return 0;
}



//////// kwp_key_xform2 @ 0018b4  size 76
// callers: 001714

/* [high/b01] level-2 key helper: pack 4 byte args into 32-bit (byte-order variant 2) (function
   level) */

undefined4 kwp_key_xform2(ushort param_1,ushort param_2,short param_3,ushort param_4)

{
  return CONCAT22(CONCAT11((char)(param_3 * 0x100 + (param_4 & 0xff) >> 8) +
                           CARRY2(param_4 * 0x100,param_1 & 0xff),
                           (char)(param_4 * 0x100 + (param_1 & 0xff) >> 8)) +
                  (ushort)CARRY2(param_1 * 0x100,param_2 & 0xff),param_1 * 0x100 + (param_2 & 0xff))
  ;
}



//////// kwp_key_xform1 @ 001900  size 76
// callers: 001714

/* [high/b01] level-2 key helper: pack 4 byte args into 32-bit (byte-order variant 1) (function
   level) */

undefined4 kwp_key_xform1(short param_1,ushort param_2,ushort param_3,ushort param_4)

{
  return CONCAT22(CONCAT11((char)(param_1 * 0x100 + (param_2 & 0xff) >> 8) +
                           CARRY2(param_2 * 0x100,param_3 & 0xff),
                           (char)(param_2 * 0x100 + (param_3 & 0xff) >> 8)) +
                  (ushort)CARRY2(param_3 * 0x100,param_4 & 0xff),param_3 * 0x100 + (param_4 & 0xff))
  ;
}



//////// kwp_key_xform0 @ 00194c  size 76
// callers: 001714

/* [high/b01] level-2 key helper: pack 4 byte args into 32-bit (byte-order variant 0) (function
   level) */

undefined4 kwp_key_xform0(ushort param_1,short param_2,ushort param_3,ushort param_4)

{
  return CONCAT22(CONCAT11((char)(param_2 * 0x100 + (param_1 & 0xff) >> 8) +
                           CARRY2(param_1 * 0x100,param_4 & 0xff),
                           (char)(param_1 * 0x100 + (param_4 & 0xff) >> 8)) +
                  (ushort)CARRY2(param_4 * 0x100,param_3 & 0xff),param_4 * 0x100 + (param_3 & 0xff))
  ;
}



//////// lib_popcount32 @ 001998  size 42
// callers: 001714

/* [high/b01] count set bits of r13:r12 -> RL4 */

char lib_popcount32(ushort param_1,ushort param_2)

{
  ushort uVar1;
  char cVar2;
  
  cVar2 = '\0';
  for (; param_1 != 0 || param_2 != 0; param_1 = param_1 >> 1 | uVar1) {
    if ((param_1 & 1) != 0) {
      cVar2 = cVar2 + '\x01';
    }
    uVar1 = param_2 << 0xf;
    param_2 = param_2 >> 1;
  }
  return cVar2;
}



//////// boot_decide @ 0019c2  size 44
// callers: 0019f4

/* [high/b01] cal 0x7FF2 in F0..FE -> fc19=0x10, far-jump app init 0x118576 (ptr 0x110416); else
   fc19=0x30, boot_main_loop */

void boot_decide(void)

{
  char cVar1;
  
  cVar1 = boot_check_programmed();
  if (cVar1 == '\0') {
    boot_mode_flag = 0x10;
    far_call_trampoline();
    return;
  }
  boot_mode_flag = 0x30;
  boot_main_loop();
  return;
}



//////// boot_software_reset @ 0019ee  size 6
// callers: 002e70 0005ee

/* [high/b01] srst (from boot session end 0x5EE and from flash write with bad unlock pair 0x2E70) */

void boot_software_reset(void)

{
  __software_reset();
  return;
}



//////// boot_reset_entry @ 0019f4  size 898
// callers: 

/* WARNING: This function may have set the stack pointer */
/* WARNING: Removing unreachable block (ram,0x001b14) */
/* WARNING: Removing unreachable block (ram,0x001b08) */
/* WARNING: Removing unreachable block (ram,0x001afc) */
/* WARNING: Removing unreachable block (ram,0x001af0) */
/* WARNING: Removing unreachable block (ram,0x001ae4) */
/* WARNING: Removing unreachable block (ram,0x001ad8) */
/* WARNING: Removing unreachable block (ram,0x001acc) */
/* WARNING: Removing unreachable block (ram,0x001ad2) */
/* WARNING: Removing unreachable block (ram,0x001ade) */
/* WARNING: Removing unreachable block (ram,0x001aea) */
/* WARNING: Removing unreachable block (ram,0x001af6) */
/* WARNING: Removing unreachable block (ram,0x001b02) */
/* WARNING: Removing unreachable block (ram,0x001b0e) */
/* WARNING: Removing unreachable block (ram,0x001b1a) */
/* WARNING: Removing unreachable block (ram,0x001b4c) */
/* WARNING: Removing unreachable block (ram,0x001ac6) */
/* WARNING: Removing unreachable block (ram,0x001b22) */
/* WARNING: Removing unreachable block (ram,0x001c2a) */
/* WARNING: Removing unreachable block (ram,0x001b70) */
/* WARNING: Removing unreachable block (ram,0x001b7a) */
/* WARNING: Removing unreachable block (ram,0x001b7c) */
/* WARNING: Removing unreachable block (ram,0x001b7e) */
/* WARNING: Removing unreachable block (ram,0x001c1a) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [high/b01] reset vector: CP/DPP/SYSCON/ADDRSEL/BUSCON/stack init, GPR test, SYSCON verify, WDT
   0xB601, int RAM F626-FDF8 + ext RAM E000-E77E march test (clears), byte-lane test EF17-EFFE;
   status r15 -> FCA8/FCAA; jmpa boot_decide */

void boot_reset_entry(void)

{
  bool bVar1;
  char cVar2;
  byte *pbVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  byte *pbVar7;
  ushort uVar8;
  byte bVar9;
  short sVar10;
  ushort uVar11;
  ushort uVar12;
  
  DPP0 = 0x42;
  DPP1 = 0x44;
  DPP2 = 0x43;
  uVar12 = SYSCON;
  SYSCON = uVar12 & 0xff | 0xe200;
  uVar12 = SYSCON;
  SYSCON = uVar12 & 0xff00 | 6;
  uVar12 = SYSCON;
  SYSCON = uVar12 | 8;
  ADDRSEL1 = 0x1406;
  ADDRSEL2 = 0xc1;
  ADDRSEL3 = 0xc1;
  ADDRSEL4 = 0xc1;
  uVar12 = BUSCON0;
  BUSCON0 = uVar12 & 0xff | 0x4400;
  uVar12 = BUSCON0;
  BUSCON0 = uVar12 & 0xff00 | 0xaf;
  uVar12 = BUSCON1;
  BUSCON1 = uVar12 & 0xff | 0x8400;
  uVar12 = BUSCON1;
  BUSCON1 = uVar12 & 0xff00 | 0xaf;
  uVar12 = BUSCON2;
  BUSCON2 = uVar12 & 0xff | 0x400;
  uVar12 = BUSCON2;
  BUSCON2 = uVar12 & 0xff00 | 0x8f;
  uVar12 = BUSCON3;
  BUSCON3 = uVar12 & 0xff | 0x8400;
  uVar12 = BUSCON3;
  BUSCON3 = uVar12 & 0xff00 | 0xbf;
  uVar12 = BUSCON4;
  BUSCON4 = uVar12 & 0xff | 0x4400;
  uVar12 = BUSCON4;
  BUSCON4 = uVar12 & 0xff00 | 0xbf;
  PICON = 0xcf;
  STKOV = 0xfb7a;
  STKUN = 0xfc16;
  SP = 0xfc16;
  __end_of_init();
  uVar12 = SYSCON;
  if (((uVar12 ^ 0xe206) & 0xff87) != 0) {
    __software_reset();
  }
  uVar12 = WDTCON;
  uVar6 = (ushort)((uVar12 & 2) != 0);
  WDTCON = 0xb601;
  __service_watchdog();
  uVar12 = uVar6 | 0x8000;
  uVar5 = 0xfdf8;
  sVar10 = 1;
  do {
    DAT_00f626 = sVar10;
    sVar4 = DAT_00f626;
    if (sVar10 != sVar4) goto LAB_001bd4;
    uVar11 = (ushort)sVar10 >> 0xf;
    sVar10 = sVar10 << 1;
  } while (!SUB21(uVar11,0));
  uVar11 = 0xfffe;
  do {
    DAT_00f626 = uVar11;
    uVar8 = DAT_00f626;
    if (uVar11 != uVar8) goto LAB_001bd4;
    uVar11 = uVar11 << 1 | 1;
  } while (uVar11 != 0xffff);
  uVar11 = 0xfdfa;
  do {
    uVar11 = uVar11 - 2;
    *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x108000) = 0x5555;
  } while (0xf626 < uVar11);
  do {
    sVar10 = *(short *)((uint3)(uVar5 & 0x3fff) + 0x108000) + 0x5555;
    *(short *)((uint3)(uVar5 & 0x3fff) + 0x108000) = sVar10;
    if ((sVar10 != -0x5556) ||
       (*(short *)((uint3)(uVar5 & 0x3fff) + 0x108000) =
             *(short *)((uint3)(uVar5 & 0x3fff) + 0x108000) + 0x5556,
       *(short *)((uint3)(uVar5 & 0x3fff) + 0x108000) != 0)) goto LAB_001bd4;
    bVar1 = 1 < uVar5;
    uVar5 = uVar5 - 2;
  } while ((bVar1) && (0xf625 < uVar5));
LAB_001be0:
  if (((uVar12 & 0x8000) != 0) ||
     ((uVar5 = DAT_110410 & 0xfffe, 0xe77e < uVar5 || (uVar5 < 0xe001)))) {
    uVar5 = 0xe77e;
  }
  sVar10 = 1;
  do {
    uVar6 = (ushort)sVar10 >> 0xf;
    sVar10 = sVar10 << 1;
  } while (!SUB21(uVar6,0));
  uVar6 = 0xfffe;
  do {
    _boot_ramcode_entry = uVar6;
    uVar6 = _boot_ramcode_entry << 1 | 1;
  } while (uVar6 != 0xffff);
  uVar6 = uVar5 + 2;
  do {
    uVar6 = uVar6 - 2;
    *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0x108000) = 0x5555;
  } while (0xe000 < uVar6);
  uVar6 = uVar5;
  while ((sVar10 = *(short *)((uint3)(uVar6 & 0x3fff) + 0x108000) + 0x5555,
         *(short *)((uint3)(uVar6 & 0x3fff) + 0x108000) = sVar10, sVar10 == -0x5556 &&
         (*(short *)((uint3)(uVar6 & 0x3fff) + 0x108000) =
               *(short *)((uint3)(uVar6 & 0x3fff) + 0x108000) + 0x5556,
         *(short *)((uint3)(uVar6 & 0x3fff) + 0x108000) == 0))) {
    bVar1 = uVar6 < 2;
    uVar6 = uVar6 - 2;
    if ((bVar1) || (uVar6 < 0xe000)) goto LAB_001c6e;
  }
  uVar12 = uVar12 | 4;
  uVar5 = uVar5 + 2;
  do {
    uVar5 = uVar5 - 2;
    *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x108000) = 0;
  } while (0xe000 < uVar5);
LAB_001c6e:
  uVar5 = 0xef00;
  while (uVar6 = uVar5 + 0x10, uVar6 < 0xf000) {
    pbVar3 = (byte *)(uVar5 + 0x17);
    bVar9 = 1;
    do {
      *(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x108000) = bVar9;
      if (bVar9 != *pbVar3) goto LAB_001cf8;
      bVar9 = bVar9 * '\x02';
    } while (bVar9 != 0);
    bVar9 = 0xfe;
    do {
      *(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x108000) = bVar9;
      if (bVar9 != *pbVar3) goto LAB_001cf8;
      bVar9 = bVar9 * '\x02' | 1;
    } while (bVar9 != 0xff);
    pbVar7 = (byte *)(uVar5 + 0x20);
    do {
      pbVar7 = pbVar7 + -1;
      *(undefined1 *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000) = 0x55;
    } while (pbVar3 < pbVar7);
    pbVar7 = (byte *)(uVar5 + 0x1e);
    do {
      *(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000) =
           *(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000) + 'U';
      pbVar7 = pbVar7 + -1;
    } while (pbVar3 <= pbVar7);
    pbVar7 = (byte *)(uVar5 + 0x1e);
    do {
      cVar2 = *(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000) + 'U';
      *(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000) = cVar2;
      if (cVar2 != -1) goto LAB_001cf8;
      pbVar7 = pbVar7 + -1;
    } while (pbVar3 <= pbVar7);
    pbVar7 = (byte *)(uVar5 + 0x1e);
    do {
      *(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000) =
           *(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000) + '\x01';
      if (*(char *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000) != '\0') goto LAB_001cf8;
      pbVar7 = pbVar7 + -1;
      uVar5 = uVar6;
    } while (pbVar3 <= pbVar7);
  }
  goto LAB_001d1e;
LAB_001bd4:
  uVar12 = uVar6 | 0x8002;
  uVar5 = 0xfdfa;
  do {
    uVar5 = uVar5 - 2;
    *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x108000) = 0;
  } while (0xf626 < uVar5);
  goto LAB_001be0;
LAB_001cf8:
  uVar12 = uVar12 | 0x10;
  uVar5 = 0xef00;
  while (uVar6 = uVar5 + 0x10, uVar6 < 0xf000) {
    uVar11 = uVar5 + 0x17;
    uVar8 = uVar5 + 0x20;
    do {
      uVar8 = uVar8 - 1;
      *(undefined1 *)((uint3)(uVar8 & 0x3fff) + 0x108000) = 0;
      uVar5 = uVar6;
    } while (uVar11 < uVar8);
  }
LAB_001d1e:
  boot_reset_status = uVar12;
  boot_reset_status_copy = uVar12;
  DPP0 = 0x42;
  DPP1 = 0x44;
  DPP2 = 0x43;
  boot_decide(0,0,0,0);
  return;
}



//////// boot_reti_stub_1d76 @ 001d76  size 2
// callers: 

/* [high/b01] unreferenced lone reti (unused default ISR stub) */

void boot_reti_stub_1d76(void)

{
  return;
}



//////// kline_io_setup @ 001d78  size 46
// callers: 00323e

/* [high/b01] K-line pins/ASC0 setup: S0CON=1, P3.7/P3.11 inputs, TXD P3.10 high output,
   S0RIC=8/S0TIC=9; decide session resume (FD06.B) from FDFE.3+FD06.A; skipped while FD06.8; then
   kline_io_setup2 */

void kline_io_setup(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  if ((uVar1 & 0x100) == 0) {
    S0CON = 1;
    uVar1 = DP3;
    DP3 = uVar1 & 0xff7f;
    uVar1 = DP3;
    DP3 = uVar1 & 0xf7ff;
    uVar1 = P3;
    P3 = uVar1 | 0x400;
    uVar1 = DP3;
    DP3 = uVar1 | 0x400;
    S0RIC = 8;
    S0TIC = 9;
    uVar1 = kline_proto_flags;
    if (((uVar1 & 8) == 0) || (uVar1 = boot_mode_bits, (uVar1 & 0x400) == 0)) {
      uVar1 = kline_proto_flags;
      kline_proto_flags = uVar1 & 0xfff7;
      uVar1 = boot_mode_bits;
      boot_mode_bits = uVar1 & 0xf7ff;
    }
    else {
      uVar1 = boot_mode_bits;
      boot_mode_bits = uVar1 | 0x800;
    }
  }
  kline_io_setup2();
  return;
}



//////// kline_io_setup2 @ 001da6  size 76
// callers: 00323e 001d78

/* [high/b01] resume live session at 10417 Bd (state 13, rx 4, tx 2, 5.1 s timeout) if FD06.B, else
   end session (FDFE.3) or restart idle detection (204 ms) */

void kline_io_setup2(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  if ((uVar1 & 0x100) == 0) {
    uVar1 = boot_mode_bits;
    if ((uVar1 & 0x800) == 0) {
      uVar1 = kline_proto_flags;
      if ((uVar1 & 8) == 0) {
        kline_restart_detect(0x33);
        return;
      }
      kline_session_end();
      return;
    }
    kline_session_timeout = 0x14;
    kline_session_presc = 0x3f;
    asc0_rx_state = 4;
    asc0_tx_state = 2;
    kline_init_state = 0xd;
    S0BG = 0x2f;
    uVar1 = S0CON;
    S0CON = uVar1 | 0x8000;
    uVar1 = S0CON;
    S0CON = uVar1 | 0x10;
    uVar1 = S0RIC;
    S0RIC = uVar1 | 0x40;
    uVar1 = boot_mode_bits;
    boot_mode_bits = uVar1 & 0xf7ff;
  }
  return;
}



//////// kline_init_tick @ 001df2  size 26
// callers: 00323e

/* [high/b01] 4 ms K-line tick (boot loop / app task9 hook via API 0x216): session timeout prescaler
   0x249E, one-shot delay fc64 -> kline_init_sm */

void kline_init_tick(void)

{
  char cVar1;
  
  kwp_p3_timeout_tick();
  cVar1 = kline_p2_timing;
  if ((cVar1 != '\0') && (kline_p2_timing = cVar1 + -1, (char)(cVar1 + -1) == '\0')) {
    kline_init_sm();
  }
  return;
}



//////// kline_init_sm @ 001e0c  size 1598
// callers: 00323e 00249e 001df2

/* [high/b01] K-line link-layer state machine (16 states, table 0x39A): idle detect, 5-baud address
   on P3.11+P3.7 (0x7A/0xFA/0x33), sync 55 + keybytes D0|E9 8F, ~addr ack, session timeout,
   request->dispatch->response turnaround, stopComm; triggered by 4 ms delay or task bit 11 */

ushort kline_init_sm(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  undefined1 uVar5;
  ushort uVar6;
  ushort uVar7;
  char cVar8;
  byte bVar9;
  byte bVar10;
  
  bVar10 = kline_init_state;
  if (bVar10 < 0x10) {
    DPP0 = 0;
    DPP0 = 0x42;
    switch(bVar10) {
    case 0:
      uVar7 = P3;
      cVar1 = kline_sample_acc;
      cVar8 = (char)((uVar7 & 0x80) >> 7);
      kline_sample_acc = cVar1 + cVar8;
      cVar1 = kline_sample_acc;
      if (cVar1 == '\0') {
        kline_p2_timing = 0x33;
        uVar7 = 0;
      }
      else {
        bVar10 = kline_sample_acc;
        uVar7 = (ushort)bVar10;
        if (bVar10 < 2) {
          kline_sample_acc = cVar8;
          uVar7 = 3;
          kline_p2_timing = 3;
        }
        else {
          uVar6 = S0RIC;
          S0RIC = uVar6 & 0xff7f;
          asc0_rx_state = 0;
          S0BG = 1;
          uVar6 = S0CON;
          S0CON = uVar6 | 0x8000;
          kline_init_state = 1;
          uVar6 = S0CON;
          S0CON = uVar6 | 0x10;
          uVar6 = S0RIC;
          S0RIC = uVar6 | 0x40;
        }
      }
      break;
    case 1:
      S0BG = 0x2f;
      uVar7 = 2;
      kline_init_state = 2;
      kline_p2_timing = 3;
      kline_sample_acc = 0;
      break;
    case 2:
      sVar3 = os_ms_counter;
      sVar4 = kline_rx_timestamp;
      if ((ushort)(sVar3 - sVar4) < 200) {
        uVar7 = P3;
        cVar1 = kline_sample_acc;
        uVar6 = P3;
        bVar10 = (char)((uVar7 & 0x80) >> 7) + cVar1 + (char)(((uVar6 & 0x800) >> 0xb) << 4);
        kline_sample_acc = bVar10;
        if (((bVar10 & 0xf) < 2) && (bVar10 = kline_sample_acc, (bVar10 & 0xf0) < 0x20)) {
          kline_p2_timing = 3;
          return 3;
        }
        uVar7 = kline_restart_detect(0x33);
      }
      else {
        kline_init_state = 3;
        sVar3 = os_ms_counter;
        sVar4 = kline_rx_timestamp;
        uVar7 = sVar3 - sVar4;
        kline_p2_timing = (char)(0x120 - uVar7 >> 2);
        kline_sample_acc = 0;
        kline_5baud_bitidx = 0;
        kline_5baud_addr_k = 0;
        kline_5baud_addr_p37 = 0;
      }
      break;
    case 3:
      bVar10 = kline_5baud_bitidx;
      if ((bVar10 & 0xf) < 9) {
        uVar7 = P3;
        cVar1 = kline_sample_acc;
        uVar6 = P3;
        bVar10 = (char)((uVar7 & 0x80) >> 7) + cVar1 + (char)(((uVar6 & 0x800) >> 0xb) << 4);
        uVar7 = (ushort)bVar10;
        kline_sample_acc = bVar10;
        cVar1 = kline_5baud_bitidx;
        kline_5baud_bitidx = cVar1 + '\x10';
        bVar10 = kline_5baud_bitidx;
        if ((bVar10 & 0xf0) < 0x21) {
          kline_p2_timing = 3;
        }
        else {
          bVar10 = kline_5baud_bitidx;
          kline_5baud_bitidx = bVar10 & 0xf;
          bVar10 = kline_5baud_bitidx;
          if (bVar10 < 8) {
            bVar9 = kline_sample_acc;
            if (0x1f < (bVar9 & 0xf0)) {
              bVar9 = kline_5baud_addr_k;
              kline_5baud_addr_k = bVar9 | (byte)(1 << (ushort)bVar10);
            }
            bVar10 = kline_sample_acc;
            kline_sample_acc = bVar10 & 0xf;
            bVar10 = kline_sample_acc;
            if (1 < bVar10) {
              bVar10 = kline_5baud_bitidx;
              bVar9 = kline_5baud_addr_p37;
              kline_5baud_addr_p37 = bVar9 | (byte)(1 << (ushort)bVar10);
            }
            kline_sample_acc = 0;
            cVar1 = kline_5baud_bitidx;
            kline_5baud_bitidx = cVar1 + '\x01';
            sVar3 = os_ms_counter;
            sVar4 = kline_rx_timestamp;
            uVar7 = sVar3 - sVar4;
            bVar10 = kline_5baud_bitidx;
            kline_p2_timing = (char)(((ushort)bVar10 * 200 + 0x120) - uVar7 >> 2);
          }
          else {
            sVar3 = os_ms_counter;
            sVar4 = kline_rx_timestamp;
            uVar7 = sVar3 - sVar4;
            kline_p2_timing = (char)(2000 - uVar7 >> 2) + '\x01';
            cVar1 = kline_5baud_bitidx;
            kline_5baud_bitidx = cVar1 + '\x01';
          }
        }
      }
      else {
        bVar10 = kline_sample_acc;
        if ((1 < (bVar10 & 0xf)) && (bVar10 = kline_sample_acc, 0x1f < (bVar10 & 0xf0))) {
          cVar1 = kline_5baud_addr_k;
          cVar8 = kline_5baud_addr_p37;
          if (cVar1 == cVar8) {
            if (cVar1 == 'z') {
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 | 1;
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 & 0xfffd;
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 & 0xfffb;
              kline_init_state = 4;
              kline_p2_timing = 0x1e;
              return 4;
            }
            if (cVar1 == -6) {
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 & 0xfffe;
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 | 2;
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 & 0xfffb;
              kline_init_state = 4;
              kline_p2_timing = 0x1e;
              return 4;
            }
            if (cVar1 != '3') {
              bVar10 = 0;
              for (bVar9 = 0; bVar9 < 8; bVar9 = bVar9 + 1) {
                bVar2 = kline_5baud_addr_k;
                if (((ushort)bVar2 & 1 << bVar9) != 0) {
                  bVar10 = bVar10 + 1;
                }
              }
              if (!(bool)(bVar10 & 1)) {
                bVar10 = kline_5baud_addr_k;
                if (0x7f < bVar10) {
                  uVar7 = kline_proto_flags;
                  kline_proto_flags = uVar7 & 0xfffe;
                  uVar7 = kline_proto_flags;
                  kline_proto_flags = uVar7 | 2;
                  uVar7 = kline_proto_flags;
                  kline_proto_flags = uVar7 & 0xfffb;
                  kline_init_state = 9;
                  asc0_rx_state = 1;
                  kline_p2_timing = 0x46;
                  uVar7 = S0RIC;
                  S0RIC = uVar7 & 0xff7f;
                  uVar7 = S0CON;
                  S0CON = uVar7 | 0x10;
                  uVar7 = S0RIC;
                  S0RIC = uVar7 | 0x40;
                  return (ushort)bVar10;
                }
              }
              uVar7 = kline_restart_detect(0x33);
              return uVar7;
            }
            uVar7 = boot_mode_bits;
            if ((uVar7 & 0x10) == 0) {
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 & 0xfffe;
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 & 0xfffd;
              uVar7 = kline_proto_flags;
              kline_proto_flags = uVar7 | 4;
              kline_init_state = 4;
              kline_p2_timing = 0x1e;
              return 4;
            }
            uVar7 = kline_restart_detect(0x33);
            return uVar7;
          }
        }
        uVar7 = kline_restart_detect(0x33);
      }
      break;
    case 4:
      uVar7 = 5;
      kline_init_state = 5;
      kline_p2_timing = 3;
      S0TBUF = 0x55;
      break;
    case 5:
      uVar7 = 6;
      kline_init_state = 6;
      kline_p2_timing = 2;
      uVar6 = kline_proto_flags;
      if ((uVar6 & 4) == 0) {
        S0TBUF = 0xd0;
      }
      else {
        S0TBUF = 0xe9;
      }
      break;
    case 6:
      uVar7 = 7;
      kline_init_state = 7;
      kline_p2_timing = 0x46;
      asc0_tx_state = 0;
      uVar6 = S0RIC;
      S0RIC = uVar6 & 0xff7f;
      uVar6 = S0TIC;
      S0TIC = uVar6 & 0xff7f;
      uVar6 = S0TIC;
      S0TIC = uVar6 | 0x40;
      S0TBUF = 0x8f;
      break;
    case 7:
      cVar1 = kline_p2_timing;
      if ((cVar1 == '\0') || (cVar1 = S0RBUF, cVar1 != 'p')) {
        uVar7 = kline_restart_detect(1);
      }
      else {
        uVar7 = 8;
        kline_init_state = 8;
        kline_p2_timing = 8;
      }
      break;
    case 8:
      uVar7 = boot_mode_bits;
      boot_mode_bits = uVar7 & 0xdfff;
      asc0_rx_state = 4;
      isr_vec61_trap_asc0_bank_clear();
      asc0_tx_state = 1;
      uVar7 = S0TIC;
      S0TIC = uVar7 | 0x40;
      uVar7 = kline_proto_flags;
      if ((uVar7 & 4) == 0) {
        kline_session_timeout = 1;
        kline_session_presc = 0x3f;
        kwp_session_start_hook();
      }
      else {
        kline_session_timeout = 0x14;
        kline_session_presc = 0x3f;
        far_call_trampoline();
      }
      kline_init_state = 0xd;
      uVar7 = kline_proto_flags;
      kline_proto_flags = uVar7 | 8;
      bVar10 = kline_5baud_addr_k;
      uVar7 = ~(ushort)bVar10 & 0xff;
      S0TBUF = uVar7;
      break;
    case 9:
      bVar10 = kline_p2_timing;
      uVar7 = (ushort)bVar10;
      if ((bVar10 == 0) || (cVar1 = kline_rx_byte, cVar1 != 'U')) {
        uVar7 = kline_restart_detect(1);
      }
      else {
        kline_init_state = 10;
        kline_p2_timing = 0x46;
      }
      break;
    case 10:
      bVar10 = kline_p2_timing;
      uVar7 = (ushort)bVar10;
      if (bVar10 == 0) {
        uVar7 = kline_restart_detect(1);
      }
      else {
        uVar5 = S0RBUF;
        kline_rx_byte = uVar5;
        kline_init_state = 0xb;
        uVar6 = S0CON;
        S0CON = uVar6 | 0x10;
        uVar6 = S0RIC;
        S0RIC = uVar6 | 0x40;
      }
      break;
    case 0xb:
      cVar1 = kline_p2_timing;
      if (cVar1 != '\0') {
        bVar9 = S0RBUF;
        bVar10 = kline_rx_byte;
        if (bVar9 == (byte)~bVar10) {
          kline_init_state = 0xc;
          uVar7 = boot_mode_bits;
          boot_mode_bits = uVar7 & 0xdfff;
          asc0_rx_state = 3;
          uVar6 = isr_vec61_trap_asc0_bank_clear();
          uVar7 = S0CON;
          S0CON = uVar7 | 0x10;
          uVar7 = S0RIC;
          S0RIC = uVar7 | 0x40;
          return uVar6;
        }
      }
      uVar7 = kline_restart_detect(1);
      break;
    case 0xc:
      cVar1 = kline_p2_timing;
      if (cVar1 != '\0') {
        bVar9 = kline_rx_byte;
        bVar10 = kline_5baud_addr_k;
        if ((byte)~bVar9 == bVar10) {
          kline_session_timeout = 1;
          kline_session_presc = 0x3f;
          kwp_session_start_hook();
          kline_p2_timing = 0;
          kline_init_state = 0xd;
          asc0_tx_state = 2;
          uVar7 = kline_proto_flags;
          kline_proto_flags = uVar7 | 8;
          return 0xd;
        }
      }
      uVar7 = kline_restart_detect(1);
      break;
    case 0xd:
      cVar1 = kline_session_timeout;
      if ((cVar1 == '\0') && (cVar1 = kline_session_presc, cVar1 == '\0')) {
        uVar7 = kline_session_end();
      }
      else {
        uVar7 = 0x14;
        kline_session_timeout = 0x14;
        kline_session_presc = 0x3f;
        uVar6 = boot_mode_bits;
        if ((uVar6 & 0x2000) == 0) {
          uVar6 = boot_mode_bits;
          if ((uVar6 & 0x80) != 0) {
            sVar3 = os_ms_counter;
            sVar4 = kline_rx_timestamp;
            if (((ushort)(sVar3 - sVar4) < 8) || (uVar7 = kline_rx_flags, (uVar7 & 1) != 0)) {
              sVar3 = os_ms_counter;
              sVar4 = kline_rx_timestamp;
              if (((ushort)(sVar3 - sVar4) < 0x16) || (uVar7 = kline_rx_flags, (uVar7 & 1) == 0)) {
                kline_p2_timing = 1;
                return 1;
              }
            }
            uVar7 = kline_rx_flags;
            kline_rx_flags = uVar7 & 0xfffe;
            uVar7 = S0CON;
            S0CON = uVar7 & 0xffef;
            uVar7 = S0RIC;
            S0RIC = uVar7 & 0xffbf;
            far_call_trampoline();
            uVar7 = kline_rx_flags;
            kline_rx_flags = uVar7 | 2;
            uVar7 = 0xf;
            kline_init_state = 0xf;
          }
        }
        else {
          uVar7 = boot_mode_bits;
          boot_mode_bits = uVar7 & 0xdfff;
          kline_init_state = 0xe;
          uVar7 = kline_proto_flags;
          if ((uVar7 & 4) == 0) {
            kline_p2_timing = 2;
            uVar7 = kwp_dispatch_request();
            uVar6 = boot_mode_bits;
            if ((uVar6 & 0x80) == 0) {
              uVar6 = boot_mode_bits;
              if ((uVar6 & 0x20) == 0) {
                uVar6 = boot_mode_bits;
                if ((uVar6 & 0x10) == 0) {
                  uVar7 = far_call_trampoline();
                }
              }
              else {
                uVar7 = boot_mode_bits;
                if ((uVar7 & 0x40) == 0) {
                  uVar7 = 0xd;
                  kline_init_state = 0xd;
                  kline_p2_timing = 0;
                  uVar6 = S0CON;
                  S0CON = uVar6 | 0x10;
                  uVar6 = S0RIC;
                  S0RIC = uVar6 | 0x40;
                }
                else {
                  uVar7 = kline_session_end();
                }
              }
              uVar6 = kline_rx_flags;
              kline_rx_flags = uVar6 & 0xfffb;
            }
            else {
              uVar7 = 0xf;
              kline_periodic_tx_timer = 0xf;
              uVar6 = kline_rx_flags;
              kline_rx_flags = uVar6 | 4;
              uVar6 = kline_rx_flags;
              kline_rx_flags = uVar6 | 2;
              kline_init_state = 0xf;
              kline_p2_timing = 0;
            }
          }
          else {
            kline_p2_timing = 8;
            uVar7 = far_call_trampoline();
            uVar6 = boot_mode_bits;
            if ((uVar6 & 0x10) == 0) {
              uVar7 = far_call_trampoline();
            }
          }
        }
      }
      break;
    case 0xe:
      kline_init_state = 0xf;
      uVar7 = S0TIC;
      S0TIC = uVar7 | 0x40;
      bVar10 = kwp_resp_ready;
      uVar7 = bVar10 | 0x80;
      S0TBUF = uVar7;
      break;
    case 0xf:
      uVar7 = boot_mode_bits;
      if ((uVar7 & 0x40) == 0) {
        uVar7 = boot_mode_bits;
        if ((uVar7 & 0x80) == 0) {
          uVar7 = boot_mode_bits;
          if ((uVar7 & 0x10) == 0) {
            far_call_trampoline();
          }
          uVar7 = 0xd;
          kline_init_state = 0xd;
        }
        else {
          uVar7 = kline_proto_flags;
          if ((uVar7 & 4) == 0) {
            uVar7 = 0xd;
            kline_init_state = 0xd;
            kline_session_timeout = 0x14;
            kline_session_presc = 0x3f;
            kline_p2_timing = 1;
          }
          else {
            uVar7 = S0CON;
            S0CON = uVar7 & 0xffef;
            uVar7 = S0RIC;
            S0RIC = uVar7 & 0xffbf;
            far_call_trampoline();
            uVar7 = 8;
            kline_p2_timing = 8;
            kline_init_state = 0xe;
          }
        }
        uVar6 = boot_mode_bits;
        if ((uVar6 & 0x200) != 0) {
          uVar7 = kwp_post_response_hook();
        }
      }
      else {
        uVar7 = boot_mode_bits;
        if ((uVar7 & 0x10) == 0) {
          far_call_trampoline();
        }
        far_call_trampoline();
        uVar7 = kline_session_end();
      }
    }
  }
  else {
    uVar7 = kline_session_end();
  }
  return uVar7;
}



//////// kline_session_end @ 00244a  size 54
// callers: 001e0c 001da6

/* [high/b01] end K-line session: disable ASC0 rx/tx ints, session-end hook (boot: clear
   E7A0-E7BF/FDFC-FDFF and SRST), clear FDFE.3/fc62/fc63/FD00.11/FD06.8, state 0 */

void kline_session_end(void)

{
  ushort uVar1;
  
  uVar1 = kline_rx_flags;
  kline_rx_flags = uVar1 & 0xfffd;
  uVar1 = kline_rx_flags;
  kline_rx_flags = uVar1 & 0xfffb;
  uVar1 = S0TIC;
  S0TIC = uVar1 & 0xffbf;
  uVar1 = S0RIC;
  S0RIC = uVar1 & 0xffbf;
  uVar1 = S0CON;
  S0CON = uVar1 & 0xffef;
  uVar1 = kline_proto_flags;
  if ((uVar1 & 4) == 0) {
    kwp_session_end_hook();
  }
  uVar1 = kline_proto_flags;
  kline_proto_flags = uVar1 & 0xfff7;
  kline_session_timeout = 0;
  kline_session_presc = 0;
  uVar1 = os_task_pending;
  os_task_pending = uVar1 & 0xf7ff;
  uVar1 = P3;
  kline_sample_acc = (char)((uVar1 & 0x80) >> 7);
  kline_init_state = 0;
  kline_p2_timing = 1;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xfeff;
  return;
}



//////// kline_restart_detect @ 002480  size 30
// callers: 001da6 001e0c

/* [high/b01] abort link attempt: disable ASC0 ints, clear FD00.11, state 0, fc5e=P3.7, fc64=r12 (4
   ms ticks) */

void kline_restart_detect(undefined1 param_1)

{
  ushort uVar1;
  
  uVar1 = S0TIC;
  S0TIC = uVar1 & 0xffbf;
  uVar1 = S0RIC;
  S0RIC = uVar1 & 0xffbf;
  uVar1 = S0CON;
  S0CON = uVar1 & 0xffef;
  uVar1 = os_task_pending;
  os_task_pending = uVar1 & 0xf7ff;
  uVar1 = P3;
  kline_sample_acc = (char)((uVar1 & 0x80) >> 7);
  kline_init_state = 0;
  kline_p2_timing = param_1;
  return;
}



//////// kwp_p3_timeout_tick @ 00249e  size 46
// callers: 001df2

/* [med/b02] 4 ms two-stage down-counter fc62(0x3F)/fc63(0x14) ~5.12 s K-line session timeout; on
   expiry calls kline_init_sm */

void kwp_p3_timeout_tick(void)

{
  char cVar1;
  
  cVar1 = kline_session_presc;
  if (cVar1 != '\0') {
    kline_session_presc = cVar1 + -1;
    return;
  }
  cVar1 = kline_session_timeout;
  if (cVar1 != '\0') {
    kline_session_timeout = cVar1 + -1;
    if ((char)(cVar1 + -1) != '\0') {
      kline_session_presc = 0x3f;
      return;
    }
    kline_init_sm();
  }
  return;
}



//////// boot_flash_program @ 0024cc  size 464
// callers: 0027da

/* WARNING: Removing unreachable block (ram,0x002528) */
/* [high/b02] copies RAM word-program routine 0x2FC0 to 0xE000 and programs fc92 bytes from fc90 to
   fc8c (write window 0x14xxxx); result fd06.0; wipes 0xE000-0xE137 */

void boot_flash_program(void)

{
  bool bVar1;
  undefined2 uVar2;
  ushort uVar3;
  short sVar4;
  char cVar5;
  undefined2 uVar6;
  char cVar7;
  ushort uVar8;
  ushort uVar9;
  ushort local_c;
  short sVar10;
  
  cVar7 = flash_unlock_key;
  if ((((cVar7 == 'S') || (cVar7 == 'e')) &&
      ((cVar7 = flash_unlock_key_1, cVar7 == -0x54 || (cVar7 == -0x6a)))) &&
     ((cVar7 = flash_write_key_hi, cVar7 == -0x10 && (cVar7 = flash_write_key_lo, cVar7 == 'Z')))) {
    cVar7 = -1;
    cVar5 = flash_unlock_key;
    if (cVar5 == 'S') {
      uVar9 = 0;
      uVar8 = flash_op_addr;
      uVar3 = DAT_00fc8e;
      if (uVar3 < 0x10) {
      }
      do {
        cVar7 = *(char *)(uint3)uVar8;
        uVar9 = uVar9 + 1;
        uVar3 = flash_op_len;
        if (uVar3 <= uVar9) break;
        uVar8 = uVar8 + 1;
      } while (cVar7 == -1);
    }
    uVar9 = DAT_00fc8e;
    if (uVar9 < 0x10) {
      uVar2 = flash_op_addr;
      flash_op_addr = uVar2;
      sVar10 = DAT_00fc8e;
      DAT_00fc8e = sVar10 + 0x14;
    }
    else {
      uVar2 = flash_op_addr;
      flash_op_addr = uVar2;
      sVar10 = DAT_00fc8e;
      DAT_00fc8e = sVar10 + 4;
    }
    if (cVar7 == -1) {
      uVar9 = flash_op_addr;
      sVar10 = flash_op_len;
      if ((uVar9 + sVar10 & 1) == 0) {
        uVar8 = boot_mode_bits;
        boot_mode_bits = uVar8 & 0xfff7;
      }
      else {
        uVar8 = boot_mode_bits;
        boot_mode_bits = uVar8 | 8;
      }
      if ((uVar9 & 1) == 0) {
        uVar9 = boot_mode_bits;
        boot_mode_bits = uVar9 & 0xfffb;
        cVar7 = -1;
      }
      else {
        uVar9 = boot_mode_bits;
        boot_mode_bits = uVar9 | 4;
        sVar10 = flash_op_len;
        flash_op_len = sVar10 + 1;
        sVar10 = flash_op_src;
        flash_op_src = sVar10 + -1;
        sVar10 = flash_op_addr;
        flash_op_addr = sVar10 + -1;
        sVar4 = DAT_00fc8e;
        DAT_00fc8e = sVar4 + -1 + (ushort)(sVar10 != 0);
        cVar7 = '\x01';
      }
      WDTCON = 0x3301;
      __service_watchdog();
      local_c = (ushort)&can_cal_req_reload_1;
      sVar10 = 0;
      uVar9 = 0xe000;
      for (uVar8 = (ushort)&can_cal_req_reload_1; uVar8 < 0x30f8; uVar8 = uVar8 + 1) {
        *(undefined1 *)(uint3)uVar9 = *(undefined1 *)(uint3)local_c;
        bVar1 = 0xfffe < local_c;
        local_c = local_c + 1;
        sVar10 = sVar10 + (ushort)bVar1;
        uVar9 = uVar9 + 1;
      }
      WDTCON = 0x3301;
      __service_watchdog();
      uVar2 = PSW;
      uVar6 = PSW;
      uVar6 = PSW;
      uVar9 = PSW;
      PSW = uVar9 & 0xf7ff;
      boot_ramcode_entry(uVar2,sVar10);
      PSW = uVar2;
      uVar8 = 0xe000;
      for (uVar9 = (ushort)&can_cal_req_reload_1; uVar9 < 0x30f8; uVar9 = uVar9 + 1) {
        *(undefined1 *)(uint3)uVar8 = 0;
        uVar8 = uVar8 + 1;
      }
      if ((cVar7 == '\x01') && (sVar10 = flash_op_len, sVar10 != 0)) {
        flash_op_len = sVar10 + -1;
      }
    }
    else {
      uVar9 = boot_mode_bits;
      boot_mode_bits = uVar9 & 0xfffe;
      flash_op_len = 0;
    }
  }
  else {
    uVar9 = boot_mode_bits;
    boot_mode_bits = uVar9 & 0xfffe;
    flash_op_len = 0;
  }
  return;
}



//////// boot_flash_erase_sector @ 00269c  size 318
// callers: 0027fc

/* WARNING: Removing unreachable block (ram,0x002726) */
/* [high/b02] copies RAM sector-erase routine 0x30F8 to 0xE000 and erases sector at fc8c; result
   fd06.1, time fc94; fcd1=0x96 variant aborts (SRST) if AN13 key voltage returns */

void boot_flash_erase_sector(void)

{
  bool bVar1;
  undefined2 uVar2;
  char cVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort local_a;
  short sVar7;
  
  uVar5 = DAT_00fc8e;
  if (uVar5 < 0x10) {
    uVar2 = flash_op_addr;
    flash_op_addr = uVar2;
    sVar7 = DAT_00fc8e;
    DAT_00fc8e = sVar7 + 0x14;
  }
  else {
    uVar2 = flash_op_addr;
    flash_op_addr = uVar2;
    sVar7 = DAT_00fc8e;
    DAT_00fc8e = sVar7 + 4;
  }
  cVar3 = flash_unlock_key;
  if ((((cVar3 == 'S') || (cVar3 == 'e')) &&
      ((cVar3 = flash_unlock_key_1, cVar3 == -0x54 || (cVar3 == -0x6a)))) &&
     ((cVar3 = flash_write_key_hi, cVar3 == -0x10 && (cVar3 = flash_write_key_lo, cVar3 == 'Z')))) {
    cVar3 = flash_unlock_key_1;
    if (cVar3 == -0x6a) {
      boot_key_adc_avg = 0;
      boot_key_adc_cnt = 8;
      ADCON = 0xd;
      uVar5 = ADCON;
      ADCON = uVar5 | 0x80;
    }
    WDTCON = 0x3301;
    __service_watchdog();
    local_a = 0x30f8;
    sVar7 = 0;
    uVar5 = 0xe000;
    for (uVar6 = 0x30f8; uVar6 < 0x3230; uVar6 = uVar6 + 1) {
      *(undefined1 *)(uint3)uVar5 = *(undefined1 *)(uint3)local_a;
      bVar1 = 0xfffe < local_a;
      local_a = local_a + 1;
      sVar7 = sVar7 + (ushort)bVar1;
      uVar5 = uVar5 + 1;
    }
    WDTCON = 0x3301;
    __service_watchdog();
    uVar2 = PSW;
    uVar4 = PSW;
    uVar4 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xf7ff;
    boot_ramcode_entry(uVar2,sVar7);
    PSW = uVar2;
    uVar6 = 0xe000;
    for (uVar5 = 0x30f8; uVar5 < 0x3230; uVar5 = uVar5 + 1) {
      *(undefined1 *)(uint3)uVar6 = 0;
      uVar6 = uVar6 + 1;
    }
  }
  else {
    uVar5 = boot_mode_bits;
    boot_mode_bits = uVar5 & 0xfffd;
  }
  return;
}



//////// boot_flash_program_args @ 0027da  size 34
// callers: 002e70

/* [high/b02] stores r13:r14->fc8c/8e, r12->fc90, r15->fc92 and calls boot_flash_program */

void boot_flash_program_args
               (undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  flash_op_addr = param_2;
  DAT_00fc8e = param_3;
  flash_op_src = param_1;
  flash_op_len = param_4;
  boot_flash_program(param_1,param_2,param_3,param_4);
  return;
}



//////// boot_flash_erase_args @ 0027fc  size 20
// callers: 002d1a

/* [high/b02] stores r12:r13->fc8c/8e and calls boot_flash_erase_sector */

void boot_flash_erase_args(undefined2 param_1,undefined2 param_2)

{
  flash_op_addr = param_1;
  DAT_00fc8e = param_2;
  boot_flash_erase_sector(param_1,param_2);
  return;
}



//////// cks_bg_verify_step @ 002810  size 962
// callers: 00323e

/* WARNING: Removing unreachable block (ram,0x00283a) */
/* [high/b02] background CRC-16/A001 verifier (1 byte/call) of boot (0x3EF4 stamp), program (table
   0x110010) and cal (table 0x10FFE0) areas, ASCII init words via app header ptrs; status in fc78.
   Replaces wrong name tp_state_machine */

undefined2 cks_bg_verify_step(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  short sVar5;
  ushort uVar6;
  undefined2 uVar7;
  short sVar8;
  undefined2 uVar9;
  short extraout_r10;
  undefined2 extraout_r10_00;
  ushort extraout_r10_01;
  undefined2 extraout_r10_02;
  undefined2 extraout_r10_03;
  ushort extraout_r10_04;
  undefined2 extraout_r10_05;
  short extraout_r11;
  undefined2 extraout_r11_00;
  ushort extraout_r11_01;
  undefined2 extraout_r11_02;
  undefined2 extraout_r11_03;
  ushort extraout_r11_04;
  undefined2 extraout_r11_05;
  
  uVar4 = cks_memcheck_flags;
  if ((uVar4 & 0x1000) == 0) {
    uVar4 = cks_memcheck_flags;
    if ((uVar4 & 0x800) != 0) {
      uVar4 = cks_boot_addr;
      uVar6 = DAT_00fc86;
      if (uVar6 == uVar4 < 0x36bd && uVar4 == 0x36bd || uVar6 == 0 && uVar4 < 0x36bd) {
        uVar9 = cks_boot_addr;
        uVar7 = DAT_00fc86;
        crc16_a001_byte(uVar9,uVar7,0xfc7c);
        sVar5 = cks_boot_addr;
        cks_boot_addr = sVar5 + 1;
        sVar8 = DAT_00fc86;
        DAT_00fc86 = (sVar8 + 1) - (ushort)(sVar5 != -1);
      }
      else {
        sVar5 = Ram00fc7c;
        if (sVar5 == (short)&crank_accel_adapt_a_restore) {
          uVar4 = cks_memcheck_flags;
          cks_memcheck_flags = uVar4 & 0xf7ff;
          uVar4 = cks_memcheck_flags;
          cks_memcheck_flags = uVar4 | 0x2400;
        }
        else {
          uVar4 = cks_memcheck_flags;
          cks_memcheck_flags = uVar4 & 0xf3ff;
          uVar4 = cks_memcheck_flags;
          cks_memcheck_flags = uVar4 | 0x2000;
        }
        boot_mem_check_result();
      }
    }
  }
  else {
    uVar4 = cks_memcheck_flags;
    cks_memcheck_flags = uVar4 & 0xcfff;
    cks_boot_addr = 0;
    DAT_00fc86 = 0;
    cks_boot_crc = *(undefined1 *)(uint3)DAT_110442;
    DAT_00fc7d = *(undefined1 *)(uint3)(DAT_110442 + 1);
    uVar4 = cks_memcheck_flags;
    cks_memcheck_flags = uVar4 | 0x800;
  }
  uVar4 = cks_memcheck_flags;
  if ((uVar4 & 0x80) == 0) {
    uVar4 = cks_memcheck_flags;
    if ((uVar4 & 0x40) != 0) {
      uVar1 = cks_prog_region_idx;
      load_far_ptr();
      DPP0 = 0x42;
      uVar4 = cks_prog_addr;
      uVar6 = DAT_00fc82;
      if (uVar6 - extraout_r11_01 == (ushort)(uVar4 < extraout_r10_01) && uVar4 == extraout_r10_01
          || (uVar6 < extraout_r11_01 || uVar6 == extraout_r11_01 && uVar4 < extraout_r10_01)) {
        uVar9 = cks_prog_addr;
        uVar7 = DAT_00fc82;
        crc16_a001_byte(uVar9,uVar7,0xfc7a);
        sVar5 = cks_prog_addr;
        cks_prog_addr = sVar5 + 1;
        sVar8 = DAT_00fc82;
        DAT_00fc82 = (sVar8 + 1) - (ushort)(sVar5 != -1);
      }
      else {
        cVar2 = cks_prog_region_idx;
        cks_prog_region_idx = cVar2 + '\x01';
        bVar3 = cks_prog_region_idx;
        if ((ushort)bVar3 < *(ushort *)(uint3)(DAT_11043a + 2)) {
          uVar1 = cks_prog_region_idx;
          load_far_ptr();
          DPP0 = 0x42;
          cks_prog_addr = extraout_r10_02;
          DAT_00fc82 = extraout_r11_02;
        }
        else {
          sVar5 = Ram00fc7a;
          if (*(short *)((uint3)DAT_11043a + 0x110000) == sVar5) {
            uVar4 = cks_memcheck_flags;
            cks_memcheck_flags = uVar4 & 0xffbf;
            uVar4 = cks_memcheck_flags;
            cks_memcheck_flags = uVar4 | 0x120;
          }
          else {
            uVar4 = cks_memcheck_flags;
            cks_memcheck_flags = uVar4 & 0xff9f;
            uVar4 = cks_memcheck_flags;
            cks_memcheck_flags = uVar4 | 0x100;
          }
          boot_mem_check_result();
        }
      }
    }
  }
  else {
    uVar4 = cks_memcheck_flags;
    cks_memcheck_flags = uVar4 & 0xfe7f;
    if ((DAT_11043a & 1) == 0) {
      load_far_ptr();
      DPP0 = 0x42;
      if (extraout_r11 + 1U == (ushort)(extraout_r10 != -1) && extraout_r10 == -1) {
        uVar4 = cks_memcheck_flags;
        cks_memcheck_flags = uVar4 | 0x300;
        boot_mem_check_result();
      }
      else {
        load_far_ptr();
        DPP0 = 0x42;
        cks_prog_addr = extraout_r10_00;
        DAT_00fc82 = extraout_r11_00;
        cks_prog_crc = *(undefined1 *)((uint3)DAT_11043e + 0x110000);
        DAT_00fc7b = *(undefined1 *)(uint3)(DAT_11043e + 1);
        uVar4 = cks_memcheck_flags;
        cks_memcheck_flags = uVar4 | 0x40;
      }
    }
    else {
      uVar4 = cks_memcheck_flags;
      cks_memcheck_flags = uVar4 | 0x300;
      boot_mem_check_result();
    }
    cks_prog_region_idx = 0;
  }
  uVar4 = cks_memcheck_flags;
  if ((uVar4 & 4) == 0) {
    uVar4 = cks_memcheck_flags;
    if ((uVar4 & 2) != 0) {
      uVar1 = cks_cal_region_idx;
      load_far_ptr();
      DPP0 = 0x42;
      uVar4 = cks_cal_addr;
      uVar6 = DAT_00fc8a;
      if (uVar6 - extraout_r11_04 == (ushort)(uVar4 < extraout_r10_04) && uVar4 == extraout_r10_04
          || (uVar6 < extraout_r11_04 || uVar6 == extraout_r11_04 && uVar4 < extraout_r10_04)) {
        uVar9 = cks_cal_addr;
        uVar7 = DAT_00fc8a;
        crc16_a001_byte(uVar9,uVar7,0xfc7e);
        sVar5 = cks_cal_addr;
        cks_cal_addr = sVar5 + 1;
        sVar8 = DAT_00fc8a;
        DAT_00fc8a = (sVar8 + 1) - (ushort)(sVar5 != -1);
      }
      else {
        cVar2 = cks_cal_region_idx;
        cks_cal_region_idx = cVar2 + '\x01';
        bVar3 = cks_cal_region_idx;
        if ((ushort)bVar3 < *(ushort *)(uint3)(DAT_11045e + 2)) {
          uVar1 = cks_cal_region_idx;
          load_far_ptr();
          DPP0 = 0x42;
          cks_cal_addr = extraout_r10_05;
          DAT_00fc8a = extraout_r11_05;
        }
        else {
          sVar5 = cks_cal_crc;
          if (*(short *)((uint3)DAT_11045e + 0x100000) == sVar5) {
            uVar4 = cks_memcheck_flags;
            cks_memcheck_flags = uVar4 & 0xfffd;
            uVar4 = cks_memcheck_flags;
            cks_memcheck_flags = uVar4 | 9;
          }
          else {
            uVar4 = cks_memcheck_flags;
            cks_memcheck_flags = uVar4 & 0xfffc;
            uVar4 = cks_memcheck_flags;
            cks_memcheck_flags = uVar4 | 8;
          }
          boot_mem_check_result();
        }
      }
    }
  }
  else {
    uVar4 = cks_memcheck_flags;
    cks_memcheck_flags = uVar4 & 0xfff3;
    if ((DAT_11045e & 1) == 0) {
      if ((*(short *)(uint3)(DAT_11045e + 2) == -1) || (*(short *)(uint3)(DAT_11045e + 2) == 0)) {
        uVar4 = cks_memcheck_flags;
        cks_memcheck_flags = uVar4 | 0x18;
        boot_mem_check_result();
      }
      else {
        load_far_ptr();
        DPP0 = 0x42;
        cks_cal_addr = extraout_r10_03;
        DAT_00fc8a = extraout_r11_03;
        cks_cal_crc = *(undefined2 *)((uint3)DAT_110462 + 0x100000);
        uVar4 = cks_memcheck_flags;
        cks_memcheck_flags = uVar4 | 2;
      }
    }
    else {
      uVar4 = cks_memcheck_flags;
      cks_memcheck_flags = uVar4 | 0x318;
      boot_mem_check_result();
    }
    cks_cal_region_idx = 0;
  }
  uVar4 = cks_memcheck_flags;
  if ((uVar4 & 0x10) == 0) {
    uVar9 = 0;
  }
  else {
    uVar9 = 0x10;
    uVar4 = cks_memcheck_flags;
    cks_memcheck_flags = uVar4 | 0x10;
  }
  return uVar9;
}



//////// crc16_a001 @ 002bd2  size 80
// callers: 000e06 001714

/* [high/b02] CRC-16 poly 0xA001 reflected over far buffer (r12 init, r13:r14 ptr, r15 len); also
   boot export 0x22E used by app NVM */

ushort crc16_a001(ushort param_1,ushort param_2,short param_3)

{
  byte bVar1;
  ushort uVar2;
  
  for (; param_3 != 0; param_3 = param_3 + -1) {
    uVar2 = (ushort)*(byte *)(uint3)param_2;
    bVar1 = 0;
    do {
      if (((param_1 ^ uVar2) & 1) == 0) {
        param_1 = param_1 >> 1;
      }
      else {
        param_1 = param_1 >> 1 ^ 0xa001;
      }
      uVar2 = uVar2 >> 1;
      bVar1 = bVar1 + 1;
    } while (bVar1 < 8);
    param_2 = param_2 + 1;
  }
  return param_1;
}



//////// crc16_a001_byte @ 002c22  size 50
// callers: 002810

/* [high/b02] fold byte at far r12:r13 into CRC-16/A001 accumulator word at near ptr r14
   (fc7a/fc7c/fc7e); earlier desc of 0x108000 accumulator was wrong */

void crc16_a001_byte(ushort param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = (ushort)*(byte *)(uint3)param_1;
  uVar2 = 0;
  do {
    if (((*(ushort *)((uint3)(param_2 & 0x3fff) + 0x108000) ^ uVar1) & 1) == 0) {
      *(ushort *)((uint3)(param_2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(param_2 & 0x3fff) + 0x108000) >> 1;
    }
    else {
      *(ushort *)((uint3)(param_2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(param_2 & 0x3fff) + 0x108000) >> 1 ^ 0xa001;
    }
    uVar1 = (short)uVar1 >> 1;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  return;
}



//////// boot_check_programmed @ 002c54  size 34
// callers: 0019c2

/* [high/b02] cal 0x7FF2: <0xF0 ->0xFF, ==0xFF ->1, 0xF0..0xFE ->0 (run app) */

undefined1 boot_check_programmed(void)

{
  if (boot_app_valid_flag < 0xf0) {
    return 0xff;
  }
  if (boot_app_valid_flag == 0xff) {
    return 1;
  }
  return 0;
}



//////// boot_flash_region_blank @ 002c76  size 164
// callers: 0007e0

/* [high/b02] region 0 cal 0x8000/32K, 1 EEPROM 0x4000+0x6000 (8K each), 2 program
   0x10000/0x20000/0x30000; returns 1 if all 0xFF; region 3 (boot) -> 0 */

undefined1 boot_flash_region_blank(char param_1)

{
  undefined1 uVar1;
  char cVar2;
  
  if (param_1 == '\0') {
    uVar1 = boot_flash_blank_check(0x8000,0,0x8000,0);
  }
  else if (param_1 == '\x01') {
    cVar2 = boot_flash_blank_check(0x4000,0,0x2000,0);
    if (cVar2 == '\0') {
      uVar1 = 0;
    }
    else {
      cVar2 = boot_flash_blank_check(0x6000,0,0x2000,0);
      if (cVar2 == '\0') {
        uVar1 = 0;
      }
      else {
        uVar1 = 1;
      }
    }
  }
  else if (param_1 == '\x02') {
    cVar2 = boot_flash_blank_check(0,1,0,1);
    if (cVar2 == '\0') {
      uVar1 = 0;
    }
    else {
      cVar2 = boot_flash_blank_check(0,2,0,1);
      if (cVar2 == '\0') {
        uVar1 = 0;
      }
      else {
        cVar2 = boot_flash_blank_check(0,3,0,1);
        if (cVar2 == '\0') {
          uVar1 = 0;
        }
        else {
          uVar1 = 1;
        }
      }
    }
  }
  else if (param_1 == '\x03') {
    uVar1 = 0;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



//////// boot_flash_region_erase @ 002d1a  size 160
// callers: 0007e0

/* [high/b02] erases every AM29F200B sector of region 0/1/2 with keys 65/AC; returns 1 if all
   erased; region 3 (boot sector) never erased */

undefined1 boot_flash_region_erase(char param_1)

{
  ushort uVar1;
  undefined1 uVar2;
  
  flash_unlock_key = 0x65;
  flash_unlock_key_1 = 0xac;
  if (param_1 == '\0') {
    boot_flash_erase_args(0x8000,0);
    uVar1 = boot_mode_bits;
    if ((uVar1 & 2) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else if (param_1 == '\x01') {
    boot_flash_erase_args(0x4000,0);
    uVar1 = boot_mode_bits;
    if ((uVar1 & 2) == 0) {
      uVar2 = 0;
    }
    else {
      boot_flash_erase_args(0x6000,0);
      uVar1 = boot_mode_bits;
      if ((uVar1 & 2) == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = 1;
      }
    }
  }
  else if (param_1 == '\x02') {
    boot_flash_erase_args(0,1);
    uVar1 = boot_mode_bits;
    if ((uVar1 & 2) == 0) {
      uVar2 = 0;
    }
    else {
      boot_flash_erase_args(0,2);
      uVar1 = boot_mode_bits;
      if ((uVar1 & 2) == 0) {
        uVar2 = 0;
      }
      else {
        boot_flash_erase_args(0,3);
        uVar1 = boot_mode_bits;
        if ((uVar1 & 2) == 0) {
          uVar2 = 0;
        }
        else {
          uVar2 = 1;
        }
      }
    }
  }
  else if (param_1 == '\x03') {
    uVar2 = 0;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



//////// boot_addr_range_valid @ 002dba  size 158
// callers: 000eda 00115c

/* [high/b02] block [addr,addr+len-1] inside class 0 cal 0x8000-0xFFEF, 1 cal tail 0xFFF0-0xFFF7, 2
   program 0x10000-0x3FFFF -> 1 */

uint boot_addr_range_valid(ushort param_1,short param_2,ushort param_3,undefined2 param_4)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  char cVar4;
  short sVar5;
  undefined2 in_r5;
  short sVar6;
  
  cVar4 = (char)param_4;
  if (cVar4 == '\0') {
    sVar5 = param_1 + 0x8000;
    sVar6 = param_2 - (ushort)(param_1 < 0x8000);
    if (param_2 != 0 || param_1 >= 0x8000) {
      sVar5 = param_1 + (param_3 & 0xff);
      sVar3 = (param_2 + (ushort)CARRY2(param_1,param_3 & 0xff)) - (ushort)(sVar5 == 0);
      bVar1 = sVar5 - 1U < 0xffef;
      sVar5 = sVar5 + 0x10;
      sVar6 = sVar3 - (ushort)bVar1;
      if (sVar6 == 0 && sVar5 == 0 || sVar3 == 0 && bVar1) {
        return CONCAT22(sVar6,CONCAT11((char)((ushort)sVar5 >> 8),1));
      }
    }
    return CONCAT22(sVar6,sVar5) & 0xffffff00;
  }
  if (cVar4 == '\x02') {
    if (param_2 == 0) {
      sVar5 = -1;
    }
    else {
      bVar1 = CARRY2(param_1,param_3 & 0xff);
      param_1 = param_1 + (param_3 & 0xff);
      uVar2 = (param_2 + (ushort)bVar1) - (ushort)(param_1 == 0);
      sVar5 = (uVar2 - 3) - (ushort)(param_1 != 0);
      if (sVar5 == 0 && param_1 == 0 || (uVar2 < 3 || uVar2 == 3 && param_1 != 0)) {
        return CONCAT22(sVar5,CONCAT11((char)(param_1 >> 8),1));
      }
    }
    return CONCAT22(sVar5,param_1) & 0xffffff00;
  }
  if (cVar4 != '\x01') {
    return CONCAT22(in_r5,param_4) & 0xffffff00;
  }
  sVar5 = param_1 + 0x10;
  sVar6 = param_2 - (ushort)(param_1 < 0xfff0);
  if (param_2 != 0 || param_1 >= 0xfff0) {
    sVar5 = param_1 + (param_3 & 0xff);
    sVar3 = (param_2 + (ushort)CARRY2(param_1,param_3 & 0xff)) - (ushort)(sVar5 == 0);
    bVar1 = sVar5 - 1U < 0xfff7;
    sVar5 = sVar5 + 8;
    sVar6 = sVar3 - (ushort)bVar1;
    if (sVar6 == 0 && sVar5 == 0 || sVar3 == 0 && bVar1) {
      return CONCAT22(sVar6,CONCAT11((char)((ushort)sVar5 >> 8),1));
    }
  }
  return CONCAT22(sVar6,sVar5) & 0xffffff00;
}



//////// boot_flash_write @ 002e70  size 80
// callers: 000732 000eda 0010ca 000fca 000752

/* [high/b02] flash write entry (r12:r13 dst, r14 src, r15 len) with keys 65/AC; SRST if fcd2/fcd3
   not F0/5A afterwards; returns fd06.0 */

ushort boot_flash_write(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined1 param_4)

{
  char cVar1;
  ushort uVar2;
  byte extraout_RH4;
  byte extraout_RH4_00;
  byte bVar3;
  
  flash_unlock_key = 0x65;
  flash_unlock_key_1 = 0xac;
  boot_flash_program_args(param_3,param_1,param_2,param_4);
  cVar1 = flash_write_key_hi;
  if ((cVar1 != -0x10) || (cVar1 = flash_write_key_lo, bVar3 = extraout_RH4, cVar1 != 'Z')) {
    boot_software_reset();
    bVar3 = extraout_RH4_00;
  }
  uVar2 = boot_mode_bits;
  return (ushort)bVar3 << 8 | uVar2 & 1;
}



//////// boot_read_mem @ 002ec0  size 96
// callers: 00115c

/* [high/b02] copy r15 bytes from logical address r12:r13 (0x8000..0x107FFF remapped +0x100000) to
   near buffer r14 */

ushort boot_read_mem(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = param_2 - (param_1 < 0x7fff);
  if (((uVar2 != 0 || param_1 != 0x7fff) && (param_2 != 0 || param_1 >= 0x7fff)) &&
     (uVar2 = (param_2 - 0x10) - (ushort)(param_1 < 0x8000),
     param_2 < 0x10 || param_2 == 0x10 && param_1 < 0x8000)) {
    param_2 = param_2 + 0x10;
  }
  for (uVar3 = 0; uVar3 < (param_4 & 0xff); uVar3 = uVar3 + 1) {
    bVar1 = 0xfffe < param_1;
    *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0x108000) = *(undefined1 *)(uint3)param_1;
    uVar2 = param_2;
    param_3 = param_3 + 1;
    param_1 = param_1 + 1;
    param_2 = param_2 + bVar1;
  }
  return uVar2;
}



//////// boot_flash_blank_check @ 002f20  size 160
// callers: 002c76

/* [high/b02] returns 1 if r14:r15 bytes from logical r12:r13 are all 0xFF; WDTCON 0x6D01 during
   scan */

undefined4 boot_flash_blank_check(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  ushort uVar1;
  ushort uVar2;
  char *pcVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar6 = 0;
  uVar8 = 0;
  uVar4 = WDTCON;
  WDTCON = 0x6d01;
  __service_watchdog();
  if (((param_2 != param_1 < 0x7fff || param_1 != 0x7fff) && (param_2 != 0 || param_1 >= 0x7fff)) &&
     (param_2 < 0x10 || param_2 == 0x10 && param_1 < 0x8000)) {
    param_2 = param_2 + 0x10;
  }
  do {
    uVar7 = uVar6;
    uVar2 = uVar8 + (0xfffe < uVar7);
    if (param_4 <= uVar8 && (uVar8 != param_4 || param_3 <= uVar7)) break;
    uVar1 = param_1 + 1;
    param_2 = param_2 + (0xfffe < param_1);
    pcVar3 = (char *)(uint3)param_1;
    uVar6 = uVar7 + 1;
    uVar8 = uVar2;
    param_1 = uVar1;
  } while (*pcVar3 == -1);
  WDTCON = uVar4;
  __service_watchdog();
  uVar6 = uVar7 - param_3;
  sVar5 = ((uVar2 - (uVar7 + 1 == 0)) - param_4) - (ushort)(uVar7 < param_3);
  if (sVar5 == 0 && uVar6 == 0) {
    uVar6 = param_1 - 1;
    sVar5 = param_2 - (param_1 == 0);
    if (*(char *)(uint3)uVar6 == -1) {
      uVar6 = CONCAT11((char)(uVar6 >> 8),1);
      goto LAB_002fb4;
    }
  }
  uVar6 = uVar6 & 0xff00;
LAB_002fb4:
  return CONCAT22(sVar5,uVar6);
}



//////// kwp_sa_delay_tick @ 003230  size 14
// callers: 00323e

/* [med/b02] 8 ms decrement of fca6 (security-access lockout delay, loaded 0x4E2 = 10 s); boot
   export 0x222 */

void kwp_sa_delay_tick(void)

{
  short sVar1;
  
  sVar1 = kwp_sec_retry_delay;
  if (sVar1 != 0) {
    kwp_sec_retry_delay = sVar1 + -1;
  }
  return;
}



//////// boot_main_loop @ 00323e  size 324
// callers: 0019c2 000b02

/* WARNING: This function may have set the stack pointer */
/* [high/b02] boot loop: T1 1 ms tick, 4/8 ms K-line and WDT service, AN13 key-off -> drop main
   relay P6.6 then SRST on key-on, ASC0 polled via TRAP 0x2B/0x2A, cks_bg_verify_step each pass */

void boot_main_loop(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  short unaff_r9;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x10;
  uVar1 = PSW;
  PSW = uVar1 & 0xf7ff;
  boot_t1_init();
  uVar3 = T1;
  boot_t1_last = uVar3;
  boot_div4_cnt = 4;
  boot_div8_cnt = 2;
  boot_unused_cnt128 = 0x21;
  boot_unused_cnt1s = 0xfa;
  boot_unused_fca2 = 1;
  uVar1 = P6;
  P6 = uVar1 | 0x40;
  uVar1 = DP6;
  DP6 = uVar1 | 0x40;
  boot_key_adc_avg = 0xffff;
  boot_key_adc_cnt = 8;
  ADCON = 0xd;
  uVar1 = ADCON;
  ADCON = uVar1 | 0x80;
  cks_memcheck_flags = 0;
  uVar1 = os_task_enable;
  os_task_enable = uVar1 | 0x800;
  kline_io_setup();
  kline_io_setup2();
  do {
    sVar4 = T1;
    sVar2 = boot_t1_last;
    if (0xfa < (ushort)(sVar4 - sVar2)) {
      sVar2 = boot_t1_last;
      boot_t1_last = sVar2 + 0xfa;
      sVar2 = os_ms_counter;
      os_ms_counter = sVar2 + 1;
      boot_adc_key_sample();
      sVar2 = boot_div4_cnt;
      boot_div4_cnt = sVar2 + -1;
    }
    uVar1 = os_task_pending;
    if ((uVar1 & 0x800) != 0) {
      uVar1 = os_task_pending;
      os_task_pending = uVar1 & 0xf7ff;
      kline_init_sm();
    }
    sVar2 = boot_div4_cnt;
    if (sVar2 == 0) {
      boot_div4_cnt = 4;
      kline_init_tick();
      sVar2 = boot_div8_cnt;
      boot_div8_cnt = sVar2 + -1;
      sVar2 = boot_div8_cnt;
      if (sVar2 == 0) {
        boot_div8_cnt = 2;
        WDTCON = 0xf101;
        __service_watchdog();
        kwp_sa_delay_tick();
        uVar1 = boot_key_adc_avg;
        if (uVar1 < 0x8e) {
          if (unaff_r9 == 0) {
            while (uVar1 = boot_key_adc_avg, uVar1 < 0x8e) {
              WDTCON = 0xf101;
              __service_watchdog();
              sVar2 = T1;
              do {
                sVar4 = T1;
              } while ((ushort)(sVar4 - sVar2) < 15000);
              uVar1 = P6;
              P6 = uVar1 & 0xffbf;
              boot_adc_key_sample();
            }
            do {
              __software_reset();
            } while( true );
          }
          unaff_r9 = unaff_r9 + -1;
        }
        else {
          unaff_r9 = 0;
        }
      }
      sVar2 = boot_unused_cnt128;
      boot_unused_cnt128 = sVar2 + -1;
      sVar2 = boot_unused_cnt128;
      if (sVar2 == 0) {
        boot_unused_cnt128 = 0x20;
      }
      sVar2 = boot_unused_cnt1s;
      boot_unused_cnt1s = sVar2 + -1;
      sVar2 = boot_unused_cnt1s;
      if (sVar2 == 0) {
        boot_unused_cnt1s = 0xfa;
      }
    }
    uVar1 = S0RIC;
    uVar5 = S0RIC;
    if ((bool)((byte)((uVar1 & 0x80) >> 7) & (byte)((uVar5 & 0x40) >> 6))) {
      isr_vec2b_asc0_rx();
    }
    uVar1 = S0TIC;
    uVar5 = S0TIC;
    if ((bool)((byte)((uVar1 & 0x80) >> 7) & (byte)((uVar5 & 0x40) >> 6))) {
      isr_vec2a_asc0_tx();
    }
    cks_bg_verify_step();
  } while( true );
}



//////// boot_stub_ret_3382 @ 003382  size 2
// callers: 

/* [high/b02] lone RET, unreferenced (dead) */

void boot_stub_ret_3382(void)

{
  return;
}



//////// boot_t1_init @ 003384  size 18
// callers: 00323e

/* [high/b02] T1REL=0, T1IC=0, T01CON hi=0x43: T1 running, 4 us/tick at 16 MHz. Replaces wrong name
   boot_asc0_init */

void boot_t1_init(void)

{
  ushort uVar1;
  
  T1REL = 0;
  T1IC = 0;
  uVar1 = T01CON;
  T01CON = uVar1 & 0xff;
  uVar1 = T01CON;
  T01CON = uVar1 | 0x4300;
  return;
}



//////// boot_adc_key_sample @ 003396  size 58
// callers: 00323e

/* [high/b02] 1 ms: accumulate AN13 (ignition key voltage) into fc6c, every 8 samples fc6e=avg;
   restarts ADC. Replaces wrong name boot_tick_helper */

undefined2 boot_adc_key_sample(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  undefined2 in_r5;
  
  uVar3 = ADCON;
  if ((uVar3 & 0x100) == 0) {
    uVar3 = ADDAT;
    sVar2 = boot_key_adc_sum;
    boot_key_adc_sum = sVar2 + (uVar3 & 0x3ff);
    uVar3 = ADCON;
    ADCON = uVar3 & 0xff7f;
    uVar3 = ADCON;
    ADCON = uVar3 | 0x80;
    cVar1 = boot_key_adc_cnt;
    boot_key_adc_cnt = cVar1 + -1;
    cVar1 = boot_key_adc_cnt;
    if (cVar1 == '\0') {
      uVar3 = boot_key_adc_sum;
      boot_key_adc_avg = uVar3 >> 3;
      boot_key_adc_cnt = 8;
      boot_key_adc_sum = 0;
    }
  }
  return in_r5;
}



//////// boot_svc_stub_rets @ 0033d0  size 2
// callers: 

/* [high/b02] empty RETS behind reserved boot exports 0x226/0x22A */

void boot_svc_stub_rets(void)

{
  return;
}



//////// boot_svc_stub_clear_byte @ 0033d2  size 10
// callers: 

/* [high/b02] writes 0 to byte at far r12:r13, returns 0; target of unused boot exports 0x232/0x236
    */

undefined2 boot_svc_stub_clear_byte(ushort param_1)

{
  *(undefined1 *)(uint3)param_1 = 0;
  return 0;
}



//////// far_call_trampoline @ 0033dc  size 6
// callers: 000816 000416 00043a 001e0c 0019c2 000b02 000652 000452 000400 00089c 000d6a 00115c

/* [high/b02] push r5; push r4; rets -- far jump/call to r5:r4 */

void far_call_trampoline(void)

{
  return;
}



//////// load_far_ptr @ 0033e2  size 14
// callers: 000e06 0004b8 002810

/* [high/b02] read dword at far r4:r5 into r10(lo)/r11(hi) */

short load_far_ptr(void)

{
  ushort in_r4;
  short in_r5;
  
  return in_r5 + (ushort)(0xfffd < in_r4);
}



//////// lib_near_to_far @ 0033f0  size 1
// callers: 001714

/* [high/b02] convert DPP-relative near address r4 to linear r4(offset)/r5(segment) using DPPn; 0x16
   bytes. Replaces wrong name kwp_key_buf6 */

undefined4 lib_near_to_far(void)

{
  ushort uVar1;
  ushort in_r4;
  
  uVar1 = *(ushort *)((uint3)((in_r4 >> 0xe) << 1) + 0xfe00);
  return CONCAT22(uVar1 >> 2,in_r4 & 0x3fff | (uVar1 & 1) << 0xe | ((uVar1 & 2) >> 1) << 0xf);
}



//////// asc0_rx_isr @ 003406  size 34
// callers: 

/* [high/b02] ASC0 rx ISR (bank CP=0xFCD6), dispatch fc66 (<=6) via table 0x3BA =
   3428,343E,3452,345E,3474,3504,35A8; shared by app via vector 0xAC */

void asc0_rx_isr(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = S0RIC;
  S0RIC = uVar2 & 0xff7f;
  bVar1 = asc0_rx_state;
  uVar2 = (ushort)bVar1;
  if (6 < uVar2) {
    uVar2 = 6;
  }
  (*(code *)(uint3)*(ushort *)(uint3)(uVar2 * 2 + 0x3ba))();
  return;
}



//////// asc0_rx_st0_line_busy @ 003428  size 22
// callers: 

/* [high/b02] rx state 0: disable receiver, timestamp fcac, raise K-line event fd00.11 */

void asc0_rx_st0_line_busy(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = S0RIC;
  S0RIC = uVar2 & 0xffbf;
  uVar2 = S0CON;
  S0CON = uVar2 & 0xffef;
  uVar1 = os_ms_counter;
  kline_rx_timestamp = uVar1;
  uVar3 = os_task_overrun;
  uVar2 = os_task_pending;
  uVar4 = os_task_overrun;
  os_task_overrun = uVar4 & 0xf7ff | uVar3 & 0x800 | uVar2 & 0x800;
  uVar1 = os_task_pending;
  uVar3 = os_task_enable;
  uVar2 = os_task_pending;
  os_task_pending = uVar2 & 0xf7ff | uVar3 & 0x800;
  return;
}



//////// asc0_rx_st1_store_byte @ 00343e  size 20
// callers: 

/* [high/b02] rx state 1: store byte in fc65, fc66=2, raise K-line event (init answer) */

void asc0_rx_st1_store_byte(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 uVar5;
  
  uVar5 = S0RBUF;
  kline_rx_byte = uVar5;
  asc0_rx_state = 2;
  uVar3 = os_task_overrun;
  uVar1 = os_task_pending;
  uVar4 = os_task_overrun;
  os_task_overrun = uVar4 & 0xf7ff | uVar3 & 0x800 | uVar1 & 0x800;
  uVar2 = os_task_pending;
  uVar3 = os_task_enable;
  uVar1 = os_task_pending;
  os_task_pending = uVar1 & 0xf7ff | uVar3 & 0x800;
  return;
}



//////// asc0_rx_st2_discard @ 003452  size 12
// callers: 

/* [med/b02] rx state 2: read and discard one byte (echo), fc66=0 */

void asc0_rx_st2_discard(void)

{
  undefined1 uVar1;
  
  uVar1 = S0RBUF;
  asc0_rx_state = 0;
  return;
}



//////// asc0_rx_st3_first_byte @ 00345e  size 22
// callers: 

/* [high/b02] rx state 3: store byte in fc65, set fd06.15, fc66=4 (header), raise K-line event */

void asc0_rx_st3_first_byte(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined1 uVar5;
  
  uVar5 = S0RBUF;
  kline_rx_byte = uVar5;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x8000;
  asc0_rx_state = 4;
  uVar3 = os_task_overrun;
  uVar1 = os_task_pending;
  uVar4 = os_task_overrun;
  os_task_overrun = uVar4 & 0xf7ff | uVar3 & 0x800 | uVar1 & 0x800;
  uVar2 = os_task_pending;
  uVar3 = os_task_enable;
  uVar1 = os_task_pending;
  os_task_pending = uVar1 & 0xf7ff | uVar3 & 0x800;
  return;
}



//////// asc0_rx_hdr @ 003474  size 144
// callers: 

/* [high/b02] rx state 4 (not 5): KWP header window, source 0xF1, fmt 0x80 phys / 0xC0+tgt 0x33 in
   OBD mode, len 1..63 -> fc5c, buffer 0xFC1D, fc66=5 */

void asc0_rx_hdr(void)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  char cVar8;
  byte unaff_RH0;
  char in_RL1;
  
  sVar2 = os_ms_counter;
  uVar4 = kline_rx_flags;
  kline_rx_flags = uVar4 | 1;
  uVar4 = boot_mode_bits;
  if ((uVar4 & 0x8000) != 0) {
    uVar4 = boot_mode_bits;
    boot_mode_bits = uVar4 & 0x7fff;
    uVar5 = os_task_overrun;
    uVar4 = os_task_pending;
    uVar6 = os_task_overrun;
    os_task_overrun = uVar6 & 0xf7ff | uVar5 & 0x800 | uVar4 & 0x800;
    uVar5 = os_task_enable;
    uVar4 = os_task_pending;
    os_task_pending = uVar4 & 0xf7ff | uVar5 & 0x800;
  }
  sVar3 = kline_rx_timestamp;
  uVar4 = kline_proto_flags;
  if ((((uVar4 & 4) == 0) || ((ushort)(sVar2 - sVar3) < 0x1e)) && ((ushort)(sVar2 - sVar3) < 200)) {
    cVar8 = S0RBUF;
    if (cVar8 == -0xf) {
      uVar4 = kline_proto_flags;
      if ((uVar4 & 4) == 0) {
        if ((unaff_RH0 & 0xc0) != 0x80) goto LAB_0034fe;
      }
      else if ((in_RL1 != '3') || ((unaff_RH0 & 0xc0) != 0xc0)) goto LAB_0034fe;
      bVar1 = unaff_RH0 & 0x3f;
      if ((bVar1 != 0) && (bVar1 < 0x40)) {
        asc0_rx_state = 5;
        kwp_resp_ready = bVar1;
      }
    }
  }
  else {
    uVar7 = S0RBUF;
  }
LAB_0034fe:
  kline_rx_timestamp = sVar2;
  return;
}



//////// asc0_rx_data @ 003504  size 164
// callers: 

/* [high/b02] rx state 5 (not 6): data into 0xFC1D.., checksum + target check (0x33 / 0x7A / 0xFF),
   fd06.13 request ready, receiver off, K-line event */

void asc0_rx_data(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  char cVar8;
  char unaff_RL0;
  char unaff_RH0;
  char in_RH1;
  ushort in_r2;
  
  sVar1 = os_ms_counter;
  sVar2 = kline_rx_timestamp;
  uVar3 = kline_proto_flags;
  if ((((uVar3 & 4) != 0) && (0x1d < (ushort)(sVar1 - sVar2))) || (199 < (ushort)(sVar1 - sVar2))) {
    asc0_rx_state = 4;
    uVar7 = S0RBUF;
    goto LAB_0035a2;
  }
  if (unaff_RL0 != '\0') {
    uVar7 = S0RBUF;
    *(undefined1 *)((uint3)(in_r2 & 0x3fff) + 0x108000) = uVar7;
    goto LAB_0035a2;
  }
  asc0_rx_state = 4;
  cVar8 = S0RBUF;
  if (in_RH1 != cVar8) goto LAB_0035a2;
  uVar3 = kline_proto_flags;
  if ((uVar3 & 4) == 0) {
    if ((unaff_RH0 == 'z') || ((unaff_RH0 == -1 && (uVar3 = kline_proto_flags, (uVar3 & 2) != 0))))
    {
LAB_003574:
      uVar3 = boot_mode_bits;
      boot_mode_bits = uVar3 | 0x2000;
      uVar3 = kline_rx_flags;
      kline_rx_flags = uVar3 & 0xfffe;
      uVar3 = S0CON;
      S0CON = uVar3 & 0xffef;
      uVar3 = S0RIC;
      S0RIC = uVar3 & 0xffbf;
      if (unaff_RH0 == -1) {
        uVar3 = boot_mode_bits;
        boot_mode_bits = uVar3 | 0x20;
      }
      else {
        uVar3 = boot_mode_bits;
        boot_mode_bits = uVar3 & 0xffdf;
      }
    }
  }
  else if (unaff_RH0 == '3') goto LAB_003574;
  uVar5 = os_task_overrun;
  uVar3 = os_task_pending;
  uVar6 = os_task_overrun;
  os_task_overrun = uVar6 & 0xf7ff | uVar5 & 0x800 | uVar3 & 0x800;
  uVar4 = os_task_pending;
  uVar5 = os_task_enable;
  uVar3 = os_task_pending;
  os_task_pending = uVar3 & 0xf7ff | uVar5 & 0x800;
LAB_0035a2:
  kline_rx_timestamp = sVar1;
  return;
}



//////// asc0_rx_st6_null @ 0035a8  size 2
// callers: 003406

/* [high/b02] rx state 6 / clamp: RET */

void asc0_rx_st6_null(void)

{
  return;
}



//////// asc0_tx_isr @ 0035aa  size 34
// callers: 

/* [high/b02] ASC0 tx ISR (bank 0xFCD6), dispatch fc67 (<=7) via table 0x3C8 =
   35CC,35D4,35EC,3600,3626,363A,3646,3670 */

void asc0_tx_isr(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = S0TIC;
  S0TIC = uVar2 & 0xff7f;
  bVar1 = asc0_tx_state;
  uVar2 = (ushort)bVar1;
  if (7 < uVar2) {
    uVar2 = 7;
  }
  (*(code *)(uint3)*(ushort *)(uint3)(uVar2 * 2 + 0x3c8))();
  return;
}



//////// asc0_tx_st0_to_rx @ 0035cc  size 8
// callers: 

/* [high/b02] tx state 0: tx IRQ off, receiver + rx IRQ on */

void asc0_tx_st0_to_rx(void)

{
  ushort uVar1;
  
  uVar1 = S0TIC;
  S0TIC = uVar1 & 0xffbf;
  uVar1 = S0RIC;
  S0RIC = uVar1 | 0x40;
  uVar1 = S0CON;
  S0CON = uVar1 | 0x10;
  return;
}



//////// asc0_tx_st1_init_done @ 0035d4  size 24
// callers: 

/* [med/b02] tx state 1: end of init transmission; fd06.15 = !fdfe.2, fc67=2, receiver on */

void asc0_tx_st1_init_done(void)

{
  ushort uVar1;
  
  uVar1 = S0TIC;
  S0TIC = uVar1 & 0xffbf;
  uVar1 = kline_proto_flags;
  if ((uVar1 & 4) == 0) {
    uVar1 = boot_mode_bits;
    boot_mode_bits = uVar1 | 0x8000;
  }
  else {
    uVar1 = boot_mode_bits;
    boot_mode_bits = uVar1 & 0x7fff;
  }
  asc0_tx_state = 2;
  uVar1 = S0RIC;
  S0RIC = uVar1 | 0x40;
  uVar1 = S0CON;
  S0CON = uVar1 | 0x10;
  return;
}



//////// asc0_tx_st2_target @ 0035ec  size 20
// callers: 

/* [high/b02] tx state 2: send target 0xF1, checksum seed len+0x71 (fmt 0x80|len + 0xF1) */

void asc0_tx_st2_target(void)

{
  S0TBUF = 0xf1;
  asc0_tx_state = 3;
  return;
}



//////// asc0_tx_st3_source @ 003600  size 38
// callers: 

/* [high/b02] tx state 3: send source (fc6a in OBD mode, else 0x7A), set up r2=0xFC1D, RL0=fc5c */

void asc0_tx_st3_source(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = kline_proto_flags;
  if ((uVar2 & 4) == 0) {
    S0TBUF = 0x7a;
  }
  else {
    uVar1 = kwp_obd_src_addr;
    S0TBUF._0_1_ = uVar1;
    uVar1 = kwp_obd_src_addr;
  }
  asc0_tx_state = 4;
  uVar1 = kwp_resp_ready;
  return;
}



//////// asc0_tx_st4_data @ 003626  size 20
// callers: 

/* [high/b02] tx state 4: send [r2+], update checksum, -> state 5 when done */

void asc0_tx_st4_data(void)

{
  char unaff_RL0;
  ushort in_r2;
  
  S0TBUF = (ushort)*(byte *)((uint3)(in_r2 & 0x3fff) + 0x108000);
  if (unaff_RL0 == '\x01') {
    asc0_tx_state = 5;
  }
  return;
}



//////// asc0_tx_st5_checksum @ 00363a  size 12
// callers: 

/* [high/b02] tx state 5: send checksum RH1, -> state 6 */

void asc0_tx_st5_checksum(void)

{
  byte in_RH1;
  
  S0TBUF = (ushort)in_RH1;
  asc0_tx_state = 6;
  return;
}



//////// kwp_tx_st6_frame_done @ 003646  size 42
// callers: 

/* [high/b03] ASC0 tx state 6: after last (checksum) byte sent: tx IE off, timestamp FCAC, tx
   state=2, clear hdr regs, enable rx+REN, activate task 11 */

void kwp_tx_st6_frame_done(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = S0TIC;
  S0TIC = uVar2 & 0xffbf;
  uVar1 = os_ms_counter;
  kline_rx_timestamp = uVar1;
  asc0_tx_state = 2;
  uVar2 = S0RIC;
  S0RIC = uVar2 | 0x40;
  uVar2 = S0CON;
  S0CON = uVar2 | 0x10;
  uVar3 = os_task_overrun;
  uVar2 = os_task_pending;
  uVar4 = os_task_overrun;
  os_task_overrun = uVar4 & 0xf7ff | uVar3 & 0x800 | uVar2 & 0x800;
  uVar1 = os_task_pending;
  uVar3 = os_task_enable;
  uVar2 = os_task_pending;
  os_task_pending = uVar2 & 0xf7ff | uVar3 & 0x800;
  return;
}



//////// kwp_tx_st7_idle @ 003670  size 2
// callers: 0035aa

/* [high/b03] ASC0 tx state 7 (clamp target, never set): bare ret */

void kwp_tx_st7_idle(void)

{
  return;
}



//////// isr_trap61_kwp_rx_hdr_reset @ 003672  size 24
// callers: 000184

/* [high/b03] trap 0x61 (from kline_init_sm): in ASC0 bank 0xFCD6 clear RL0/RH0/RL1 header shift
   regs, clear dead flag FD06.14 */

void isr_trap61_kwp_rx_hdr_reset(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xbfff;
  return;
}



//////// isr_vec02_nmi_boot @ 00368a  size 2
// callers: 

/* [high/b03] boot trap 2 (NMI) entry: jmpr 0x369A (+dead reti) */

void isr_vec02_nmi_boot(void)

{
  undefined2 uVar1;
  short sVar2;
  
  DPP3 = 3;
  uVar1 = TFR;
  os_hwtrap_tfr_record = uVar1;
  WDTCON = 0xff00;
  __service_watchdog();
  sVar2 = 0xff;
  do {
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  __software_reset();
  return;
}



//////// isr_vec04_stkof_boot @ 00368e  size 2
// callers: 

/* [high/b03] boot trap 4 (stack overflow) entry: jmpr 0x369A (+dead reti) */

void isr_vec04_stkof_boot(void)

{
  undefined2 uVar1;
  short sVar2;
  
  DPP3 = 3;
  uVar1 = TFR;
  os_hwtrap_tfr_record = uVar1;
  WDTCON = 0xff00;
  __service_watchdog();
  sVar2 = 0xff;
  do {
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  __software_reset();
  return;
}



//////// isr_vec06_stkuf_boot @ 003692  size 2
// callers: 

/* [high/b03] boot trap 6 (stack underflow) entry: jmpr 0x369A (+dead reti) */

void isr_vec06_stkuf_boot(void)

{
  undefined2 uVar1;
  short sVar2;
  
  DPP3 = 3;
  uVar1 = TFR;
  os_hwtrap_tfr_record = uVar1;
  WDTCON = 0xff00;
  __service_watchdog();
  sVar2 = 0xff;
  do {
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  __software_reset();
  return;
}



//////// isr_vec0a_classb_boot @ 003696  size 2
// callers: 

/* [high/b03] boot trap 0xA (class B hw trap) entry: jmpr 0x369A (+dead reti) */

void isr_vec0a_classb_boot(void)

{
  undefined2 uVar1;
  short sVar2;
  
  DPP3 = 3;
  uVar1 = TFR;
  os_hwtrap_tfr_record = uVar1;
  WDTCON = 0xff00;
  __service_watchdog();
  sVar2 = 0xff;
  do {
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  __software_reset();
  return;
}



//////// boot_hwtrap_record_reset @ 00369a  size 36
// callers: 

/* [high/b03] common hw-trap handler: DPP3=3, 0xE7FE=TFR, WDTCON=0xFF00 (32us), delay, srst (WDT
   reset normally first) */

void boot_hwtrap_record_reset(void)

{
  undefined2 uVar1;
  short sVar2;
  
  DPP3 = 3;
  uVar1 = TFR;
  os_hwtrap_tfr_record = uVar1;
  WDTCON = 0xff00;
  __service_watchdog();
  sVar2 = 0xff;
  do {
    sVar2 = sVar2 + -1;
  } while (sVar2 != 0);
  __software_reset();
  return;
}



//////// boot_ecu_id_strings @ 003f20  size 1
// callers: 

/* WARNING: Control flow encountered bad instruction data */
/* [high/g_boot] DATA: readEcuIdentification ASCII pool (FOIX, S120151001B0, S110140011A0 sw-id,
   866050087, S120161004Z9, S120150001A0) copied by kwp_handler_9b0 0x9B0 for LIDs 0x9A/0x9B/0x9C */

void boot_ecu_id_strings(undefined1 param_1)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  short sVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined2 uVar7;
  ushort uVar8;
  char cVar9;
  undefined2 in_r1;
  byte bVar11;
  undefined1 *puVar10;
  byte bVar12;
  short in_r2;
  byte bVar13;
  byte bVar14;
  short in_r3;
  undefined1 *in_r4;
  undefined1 *unaff_r6;
  undefined1 *unaff_r8;
  undefined1 uStack0000;
  
  sVar3 = in_r2 + (short)&param_1 * -2;
  bVar12 = CC17._0_1_;
  CC17._0_1_ = bVar12 ^ bRam10b032;
  bVar11 = (byte)((ushort)in_r1 >> 8);
  bVar13 = (byte)((ushort)sVar3 >> 8);
  bVar12 = (bVar11 - bVar13) - (bVar11 < bVar13);
  sVar4 = (in_r3 - CONCAT11(bVar12,(char)in_r1)) -
          (ushort)((byte)(bVar11 - bVar13) == '\0' && bVar11 < bVar13);
  bVar11 = CC17._0_1_;
  CC17._0_1_ = bVar11 ^ bRam10b032;
  bVar14 = (byte)sVar4;
  bVar11 = (bVar12 - bVar14) - (bVar12 < bVar14);
  puVar5 = (undefined1 *)
           ((sVar4 - (short)in_r4) - (ushort)((byte)(bVar12 - bVar14) == '\0' && bVar12 < bVar14));
  bVar12 = CC17._0_1_;
  CC17._0_1_ = bVar12 ^ bRam10b031;
  bVar12 = (byte)sVar3;
  puVar6 = puVar5 + (-(ushort)(bVar11 < bVar12) - (short)&param_1);
  bVar12 = ((bVar11 - bVar12) - (char)((ushort)&param_1 >> 8)) -
           (puVar5 < &param_1 || puVar5 == &param_1 && bVar11 < bVar12);
  puVar10 = (undefined1 *)CONCAT11(bVar12,(char)in_r1);
  puVar5 = puVar6 + -6;
  uVar8 = Ram00fe60;
  bVar1 = uVar8 < 0x3035 || uVar8 == 0x3035 && puVar6 < (undefined1 *)0x6;
  Ram00fe60 = (uVar8 + 0xcfcb) - (ushort)(puVar6 < (undefined1 *)0x6);
  bVar2 = puVar5 < unaff_r8 || puVar5 == unaff_r8 && bVar1;
  puVar5 = puVar5 + (-(ushort)bVar1 - (short)unaff_r8);
  bVar11 = T2;
  bVar1 = bVar11 < 0x20 || bVar11 == 0x20 && bVar2;
  T2 = (bVar11 - 0x20) - bVar2;
  bVar2 = puVar5 < unaff_r6 || puVar5 == unaff_r6 && bVar1;
  puVar5 = puVar5 + (-(ushort)bVar1 - (short)unaff_r6);
  bVar1 = puVar5 < puVar10 || puVar5 == puVar10 && bVar2;
  puVar5 = puVar5 + (-(ushort)bVar2 - (short)puVar10);
  cVar9 = CC17._0_1_;
  cRam10b331 = (cRam10b331 - cVar9) -
               (puVar5 + (-(ushort)bVar1 - (short)&param_1) < in_r4 ||
               puVar5 + (-(ushort)bVar1 - (short)&param_1) == in_r4 &&
               (bVar12 < bVar13 ||
               bVar12 == bVar13 && (puVar5 < &param_1 || puVar5 == &param_1 && bVar1)));
  bVar12 = CC17._0_1_;
  CC17._0_1_ = bVar12 ^ bRam10b032;
  uVar7 = DAT_00fd72;
  bVar12 = CC17._0_1_;
  CC17._0_1_ = bVar12 ^ bRam10b032;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


