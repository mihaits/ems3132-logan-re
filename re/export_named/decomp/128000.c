
//////// crank_accel_b_calc_e33a @ 1280fa  size 436
// callers: 13866a

/* [med/b20] per-180deg crank angular accel E33A from seg30 hist*RPMx8, minus adaptive E7CA/E7CC
   (phase-test input) */

void crank_accel_b_calc_e33a(void)

{
  bool bVar1;
  uint uVar2;
  short sVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  short local_8;
  short local_6;
  
  uVar9 = DAT_00fd68;
  if ((((uVar9 & 0x40) == 0) || (uVar9 = crank_rpm, uVar9 <= crank_accel_b2_rpm_min)) ||
     (crank_accel_b2_rpm_max <= uVar9)) {
    uVar9 = DAT_00fd1c;
    if ((uVar9 & 0x1000) != 0) {
      crank_accel_b_state_reset();
    }
  }
  else {
    uVar9 = DAT_00fd1c;
    DAT_00fd1c = uVar9 & 0x7fff;
    uVar9 = DAT_00fd1c;
    DAT_00fd1c = uVar9 & 0xefff;
    uVar9 = DAT_00fd1c;
    DAT_00fd1c = uVar9 & 0xf7ff;
    uVar9 = DAT_00fd68;
    if ((uVar9 & 0x10) != 0) {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x800;
    }
    uVar4 = crank_seg30_hist;
    uVar6 = DAT_00f9b6;
    uVar8 = DAT_00f9bc;
    uVar9 = (uVar4 - uVar6) + uVar8;
    uVar7 = DAT_00f9b8;
    local_8 = uVar9 - uVar7;
    local_6 = ((ushort)CARRY2(uVar4 - uVar6,uVar8) - (ushort)(uVar4 < uVar6)) -
              (ushort)(uVar9 < uVar7);
    uVar9 = PSW;
    if ((uVar9 & 1) == 0) {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 & 0xdfff;
    }
    else {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x2000;
      bVar1 = local_8 != 0;
      local_8 = -local_8;
      local_6 = -(local_6 + (ushort)bVar1);
    }
    if (local_6 == 0) {
      crank_accel_b_seg = local_8;
    }
    else {
      crank_accel_b_seg = 0xffff;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x800;
    }
    uVar9 = crank_accel_b_seg;
    uVar4 = crank_rpm_x8;
    uVar2 = (uint)uVar9 * (uint)uVar4 >> 0xc;
    if ((short)(uVar2 >> 0x10) == 0) {
      crank_accel_b_seg = (short)uVar2;
    }
    else {
      crank_accel_b_seg = 0xffff;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x800;
    }
    cVar5 = crank_cyl_seg;
    if ((cVar5 == '\0') || (cVar5 == '\x02')) {
      uVar9 = crank_accel_adapt_e;
    }
    else {
      uVar9 = crank_accel_adapt_d;
    }
    uVar4 = DAT_00fd1c;
    if ((uVar4 & 0x2000) == 0) {
      sVar3 = crank_accel_b_seg;
      crank_accel_b_seg = sVar3 + uVar9;
      uVar9 = PSW;
      if ((uVar9 & 2) != 0) {
        crank_accel_b_seg = 0xffff;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 0x800;
      }
    }
    else {
      uVar4 = crank_accel_b_seg;
      if (uVar9 < uVar4) {
        sVar3 = crank_accel_b_seg;
        crank_accel_b_seg = sVar3 - uVar9;
      }
      else {
        sVar3 = crank_accel_b_seg;
        crank_accel_b_seg = uVar9 - sVar3;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xdfff;
      }
    }
    uVar9 = crank_accel_b_seg;
    uVar4 = crank_rpm_x8;
    uVar2 = (uint)uVar9 * (uint)uVar4 >> 0xe;
    uVar9 = (ushort)uVar2;
    if ((short)(uVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar4 = DAT_00fd1c;
      DAT_00fd1c = uVar4 | 0x800;
    }
    uVar4 = crank_rpm_x8;
    uVar2 = (uint)uVar4 * (uint)uVar9 >> 0xe;
    uVar9 = (ushort)uVar2;
    if ((short)(uVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar4 = DAT_00fd1c;
      DAT_00fd1c = uVar4 | 0x800;
    }
    uVar9 = (ushort)((uint)crank_accel_b_gain * (uint)uVar9 >> 0x10);
    uVar4 = DAT_00fd1c;
    if ((uVar4 & 0x2000) == 0) {
      if (uVar9 < 0x8000) {
        crank_accel_180 = uVar9;
      }
      else {
        crank_accel_180 = 0x7fff;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 0x800;
      }
    }
    else if (uVar9 < 0x8001) {
      crank_accel_180 = -uVar9;
    }
    else {
      crank_accel_180 = 0x8000;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x800;
    }
    uVar9 = DAT_00fd1c;
    DAT_00fd1c = uVar9 | 0x1000;
  }
  return;
}



//////// crank_accel_b_calc_e348 @ 1282ae  size 420
// callers: 13870c

/* [low/b20] channel-B second term E346 from prior segment accel; E348 = E33A + E346 */

void crank_accel_b_calc_e348(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined2 uVar7;
  ushort uVar8;
  ushort uVar9;
  undefined2 uVar10;
  ushort uVar11;
  
  uVar11 = DAT_00fd1c;
  if ((uVar11 & 0x1000) != 0) {
    uVar11 = DAT_00fd68;
    if ((uVar11 & 0x40) == 0) {
      crank_accel_b_state_reset();
    }
    else {
      uVar11 = crank_rpm;
      if (uVar11 < crank_accel_b2_rpm_thr) {
        sVar2 = crank_accel_b_prev_be;
        if (sVar2 != 0) {
          uVar11 = DAT_00fd1c;
          DAT_00fd1c = uVar11 & 0xbfff;
          uVar11 = DAT_00fd68;
          if ((uVar11 & 0x20) != 0) {
            uVar11 = DAT_00fd1c;
            DAT_00fd1c = uVar11 | 0x4000;
          }
          uVar6 = crank_accel_b_prev_c0;
          uVar5 = crank_accel_b_prev_be;
          uVar8 = DAT_00f9be;
          uVar11 = (uVar6 - uVar5) + uVar8;
          uVar9 = DAT_00f9c0;
          uVar1 = uVar11 - uVar9;
          sVar2 = ((ushort)CARRY2(uVar6 - uVar5,uVar8) - (ushort)(uVar6 < uVar5)) -
                  (ushort)(uVar11 < uVar9);
          if ((sVar2 < 0) || ((sVar2 < 1 && (uVar1 < 0x8000)))) {
            if ((sVar2 < 0) && ((sVar2 < -1 || (uVar1 < 0x8000)))) {
              crank_accel_b_term2 = 0x8000;
              uVar11 = DAT_00fd1c;
              DAT_00fd1c = uVar11 | 0x4000;
            }
            else {
              crank_accel_b_term2 = uVar1;
            }
          }
          else {
            crank_accel_b_term2 = 0x7fff;
            uVar11 = DAT_00fd1c;
            DAT_00fd1c = uVar11 | 0x4000;
          }
          sVar2 = crank_accel_b_term2;
          if (sVar2 < 0) {
            uVar11 = -sVar2;
          }
          else {
            uVar11 = crank_accel_b_term2;
          }
          uVar1 = crank_rpm_x8;
          uVar4 = (uint)uVar1 * (uint)uVar11 >> 0xc;
          if (((short)(uVar4 >> 0x10) == 0) && ((uVar4 & 0x8000) == 0)) {
            uVar11 = (ushort)uVar4;
          }
          else {
            uVar11 = 0x7fff;
            uVar1 = DAT_00fd1c;
            DAT_00fd1c = uVar1 | 0x4000;
          }
          uVar1 = crank_rpm_x8;
          uVar4 = (uint)uVar1 * (uint)uVar11 >> 0xe;
          if (((short)(uVar4 >> 0x10) == 0) && ((uVar4 & 0x8000) == 0)) {
            uVar11 = (ushort)uVar4;
          }
          else {
            uVar11 = 0x7fff;
            uVar1 = DAT_00fd1c;
            DAT_00fd1c = uVar1 | 0x4000;
          }
          uVar1 = crank_rpm_x8;
          uVar4 = (uint)uVar1 * (uint)uVar11 >> 0xe;
          if (((short)(uVar4 >> 0x10) == 0) && ((uVar4 & 0x8000) == 0)) {
            uVar11 = (ushort)uVar4;
          }
          else {
            uVar11 = 0x7fff;
            uVar1 = DAT_00fd1c;
            DAT_00fd1c = uVar1 | 0x4000;
          }
          sVar3 = (short)((uint)crank_accel_b_gain * (uint)uVar11 >> 0x10);
          if (sVar2 < 0) {
            crank_accel_b_term2 = -sVar3;
          }
          else {
            crank_accel_b_term2 = sVar3;
          }
          uVar10 = crank_accel_180;
          uVar7 = crank_accel_b_term2;
          uVar10 = lib_add_s16_sat(uVar10,uVar7,uVar4);
          crank_accel_b_sum = uVar10;
          uVar11 = DAT_00fd1c;
          DAT_00fd1c = uVar11 | 0x8000;
        }
      }
      else {
        crank_accel_b_term2 = 0;
        uVar10 = crank_accel_180;
        crank_accel_b_sum = uVar10;
        uVar11 = DAT_00fd1c;
        DAT_00fd1c = uVar11 | 0x8000;
      }
      uVar10 = DAT_00f9be;
      crank_accel_b_prev_be = uVar10;
      uVar10 = DAT_00f9c0;
      crank_accel_b_prev_c0 = uVar10;
    }
  }
  return;
}



//////// crank_accel_adapt_de @ 128452  size 438
// callers: 13866a

/* [low/b20] learn adaptives E7CA/E7CC (via E71C/E71E) from channel-B accel (gain cal 0x1DC = 0:
   dormant) */

void crank_accel_adapt_de(void)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  char cVar4;
  bool bVar5;
  undefined2 uVar6;
  ushort uVar7;
  undefined2 uVar8;
  ushort uVar9;
  ushort local_e;
  
  uVar9 = fuel_film_flags;
  if ((((((uVar9 & 8) == 0) || (uVar9 = DAT_00fd1c, (uVar9 & 0x800) != 0)) ||
       (uVar9 = crank_rpm, uVar9 <= crank_accel_e_rpm_min)) || (crank_accel_e_rpm_max <= uVar9)) ||
     (((uVar9 = DAT_00fd24, (uVar9 & 0x80) == 0 || (uVar9 = DAT_00fd24, (uVar9 & 0x40) != 0)) &&
      ((ign_altmode_enable & 8) != 0)))) {
    crank_accel_b_odd = 0;
    crank_accel_b_even = 0;
  }
  else {
    uVar6 = crank_t180;
    uVar8 = crank_t180;
    uVar6 = lib_mul_u16_q12_sat(uVar6,uVar8);
    bVar1 = sens_map;
    local_e = bVar1 + 0x1c;
    if (0xff < local_e) {
      local_e = 0xff;
    }
    uVar6 = lib_mul_u16_q8_sat16(uVar6,local_e);
    uVar7 = lib_mul_u16_q8_sat16(uVar6,DAT_1089db);
    uVar9 = DAT_00fd1c;
    if ((uVar9 & 0x2000) == 0) {
      uVar6 = crank_accel_b_seg;
      uVar9 = lib_sub_u16_to_s16_sat(uVar7,uVar6);
      if ((short)uVar9 < 0) {
        bVar5 = true;
        uVar9 = -uVar9;
      }
      else {
        bVar5 = false;
      }
    }
    else {
      uVar2 = crank_accel_b_seg;
      uVar9 = uVar7 + uVar2;
      bVar5 = false;
      if ((CARRY2(uVar7,uVar2) != uVar9 < 0x7fff || uVar9 != 0x7fff) &&
          (CARRY2(uVar7,uVar2) || uVar9 >= 0x7fff)) {
        uVar9 = 0x7fff;
      }
    }
    cVar4 = crank_cyl_seg;
    if ((cVar4 == '\0') || (cVar4 == '\x02')) {
      if (bVar5) {
        crank_accel_b_even = -uVar9;
      }
      else {
        crank_accel_b_even = uVar9;
      }
      uVar6 = crank_accel_adapt_e_work;
      uVar8 = lib_mul_u16_q8_sat16(uVar9,DAT_1089dc);
      if (bVar5) {
        uVar6 = lib_sub_u16_floor0(uVar6,uVar8);
      }
      else {
        uVar6 = lib_add_u16_sat(uVar6,uVar8);
      }
      crank_accel_adapt_e_work = uVar6;
      uVar9 = crank_accel_adapt_e_work;
      nv_write_u16_cs(0xe7cc,uVar9 >> 4);
    }
    else {
      if (bVar5) {
        crank_accel_b_odd = -uVar9;
      }
      else {
        crank_accel_b_odd = uVar9;
      }
      uVar6 = crank_accel_adapt_d_work;
      uVar8 = lib_mul_u16_q8_sat16(uVar9,DAT_1089dc);
      if (bVar5) {
        uVar6 = lib_sub_u16_floor0(uVar6,uVar8);
      }
      else {
        uVar6 = lib_add_u16_sat(uVar6,uVar8);
      }
      crank_accel_adapt_d_work = uVar6;
      uVar9 = crank_accel_adapt_d_work;
      nv_write_u16_cs(0xe7ca,uVar9 >> 4);
    }
    sVar3 = crank_accel_adapt_de_cnt;
    if (sVar3 != -1) {
      crank_accel_adapt_de_cnt = sVar3 + 1;
    }
    uVar9 = crank_accel_adapt_de_cnt;
    if (crank_accel_de_count_thr <= uVar9) {
      nv_write_u8_cs(0xe7f3,1);
    }
  }
  return;
}



//////// crank_accel_b_state_reset @ 128608  size 42
// callers: 127e70 127e76 1282ae 1280fa

/* [med/b20] clear E348/E33A/E346/E33C/E33E/E340/E342/E344 and FD1C.11/.13/.14/.15 flags */

void crank_accel_b_state_reset(void)

{
  ushort uVar1;
  
  crank_accel_b_sum = 0;
  crank_accel_180 = 0;
  crank_accel_b_term2 = 0;
  crank_accel_b_seg = 0;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 & 0x7fff;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 & 0xefff;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 | 0x800;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 | 0x4000;
  crank_accel_b_prev_be = 0;
  crank_accel_b_prev_c0 = 0;
  crank_accel_b_odd = 0;
  crank_accel_b_even = 0;
  return;
}



//////// start_feature_gate_e009 @ 128632  size 38
// callers: 12c7c0

/* [low/b20] at crank-sync init set E009 = cal 0x300A (23) when immo-ok/boot flags allow, else 0 */

byte start_feature_gate_e009(void)

{
  ushort uVar1;
  
  if ((((immo_option_byte & 0x20) == 0) && (uVar1 = flags_fd16, (uVar1 & 1) != 0)) ||
     ((uVar1 = flags_fd1e, (uVar1 & 0x1000) == 0 && (uVar1 = boot_mode_bits, (uVar1 & 0x400) == 0)))
     ) {
    start_feature_e009 = start_feature_e009_val;
    return start_feature_e009_val;
  }
  start_feature_e009 = 0;
  return immo_option_byte & 0x20;
}



//////// immo_lamp_driver @ 128658  size 154
// body quarantined: quarantine/immobilizer/export_named/decomp/128000.c

//////// out_stage_diag_init @ 1286f2  size 106
// callers: 12c7c0

/* [final/zz_resolved] evidence 0x1286F2: clears E0C1, sets FD5C.7/FD1E.1 and clears all per-record
   fault bytes of the output-stage table flash 0x111B42 */

void out_stage_diag_init(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  ushort uVar4;
  
  out_stage_scan_end = 0;
  uVar4 = ssc_state_flags;
  ssc_state_flags = uVar4 | 0x80;
  uVar4 = flags_fd1e;
  flags_fd1e = uVar4 | 2;
  uVar4 = 0;
  do {
    sVar2 = uVar4 * 0x22;
    bVar3 = ~(byte)*(undefined2 *)((uint3)(sVar2 + 0x5b56U & 0x3fff) + 0x108000);
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5b5aU & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5b5eU & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5b5cU & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5b60U & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5b52U & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 0x16);
  uVar4 = flags_fd1e;
  flags_fd1e = uVar4 & 0xffef;
  dtc_reaction_timer = 0;
  return;
}



//////// out_stage_fault_publish @ 12875c  size 76
// callers: 12c90c

/* [final/zz_resolved] evidence 0x12875C: for each of the 22 output-stage records (flash 0x111B42)
   sets/clears the record mask in the status word at [+0x0E] from fault byte [+0x12] & mask [+0x14];
   clears E0C1 */

void out_stage_fault_publish(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  out_stage_scan_end = 0;
  uVar4 = 0;
  do {
    sVar3 = uVar4 * 0x22;
    uVar1 = *(ushort *)((uint3)(sVar3 + 0x5b44U & 0x3fff) + 0x108000);
    if (((ushort)*(byte *)((uint3)(*(ushort *)((uint3)(sVar3 + 0x5b54U & 0x3fff) + 0x108000) &
                                  0x3fff) + 0x108000) &
        *(ushort *)((uint3)(sVar3 + 0x5b56U & 0x3fff) + 0x108000)) == 0) {
      uVar2 = *(ushort *)((uint3)(sVar3 + 0x5b50U & 0x3fff) + 0x108000);
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~uVar1;
    }
    else {
      uVar2 = *(ushort *)((uint3)(sVar3 + 0x5b50U & 0x3fff) + 0x108000);
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) | uVar1;
    }
    uVar4 = uVar4 + 1;
  } while (uVar4 < 0x16);
  return;
}



//////// out_stage_diag_scan @ 1287a8  size 656
// callers: 138738

/* [final/zz_resolved] evidence 0x1287A8: walks 22 x 0x22-byte output-stage descriptors at PROG
   FLASH 0x111B42 (near 0x5B42 via DPP1, NOT cal 0x1B42) in phases 7/14/22 (E0C1), reads SPI driver
   status words F8DA..F8E4, sets fault-type bytes, reports DTC id from record via 0x12A1A4 (id 0x24
   debounced by E044) */

void out_stage_diag_scan(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  char cVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  
  uVar9 = ssc_state_flags;
  if ((uVar9 & 0x80) == 0) {
    cVar6 = out_stage_scan_end;
    if (cVar6 == '\0') {
      out_stage_scan_idx = 0;
      out_stage_scan_end = 7;
    }
    else {
      cVar6 = out_stage_scan_end;
      if (cVar6 == '\a') {
        out_stage_scan_end = 0xe;
      }
      else {
        out_stage_scan_end = 0x16;
      }
    }
    while( true ) {
      bVar7 = out_stage_scan_idx;
      bVar8 = out_stage_scan_end;
      if (bVar8 <= bVar7) break;
      bVar8 = out_stage_scan_idx;
      sVar5 = (ushort)bVar8 * 0x22;
      uVar4 = sVar5 + 0x5b42;
      uVar9 = *(ushort *)((uint3)(sVar5 + 0x5b56U & 0x3fff) + 0x108000);
      sVar2 = *(short *)((uint3)(sVar5 + 0x5b62U & 0x3fff) + 0x108000);
      uVar3 = *(ushort *)((uint3)(sVar5 + 0x5b44U & 0x3fff) + 0x108000);
      if ((*(ushort *)
            ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b4eU & 0x3fff) + 0x108000) & 0x3fff) + 0x108000)
          & uVar3) == 0) {
        bVar8 = (byte)uVar9;
        bVar7 = ~bVar8;
        uVar1 = *(ushort *)((uint3)(sVar5 + 0x5b5aU & 0x3fff) + 0x108000);
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar7;
        uVar1 = *(ushort *)((uint3)(sVar5 + 0x5b5cU & 0x3fff) + 0x108000);
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar7;
        uVar1 = *(ushort *)((uint3)(sVar5 + 0x5b5eU & 0x3fff) + 0x108000);
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar7;
        if (((*(ushort *)
               ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b4cU & 0x3fff) + 0x108000) & 0x3fff) +
               0x108000) & uVar3) == 0) ||
           (((*(byte *)((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b52U & 0x3fff) + 0x108000) & 0x3fff)
                       + 0x108000) |
             *(byte *)((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b54U & 0x3fff) + 0x108000) & 0x3fff) +
                      0x108000)) & uVar9) != 0)) {
          if (*(short *)((uint3)(sVar5 + 0x5b58U & 0x3fff) + 0x108000) == 0x24) {
            dtc_reaction_timer = 0;
            uVar9 = flags_fd1e;
            flags_fd1e = uVar9 & 0xffef;
            if (((ushort)*(byte *)((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b52U & 0x3fff) + 0x108000)
                                          & 0x3fff) + 0x108000) &
                *(ushort *)((uint3)(sVar5 + 0x5b56U & 0x3fff) + 0x108000)) == 0) {
              uVar9 = flags_fd1e;
              flags_fd1e = uVar9 & 0xfffe;
            }
            else if (((*(ushort *)
                        ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b48U & 0x3fff) + 0x108000) & 0x3fff)
                        + 0x108000) & uVar3) == 0) &&
                    ((*(ushort *)
                       ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b4aU & 0x3fff) + 0x108000) & 0x3fff)
                       + 0x108000) & uVar3) == 0)) {
              uVar9 = flags_fd1e;
              flags_fd1e = uVar9 & 0xfffe;
            }
            else {
              uVar9 = flags_fd1e;
              flags_fd1e = uVar9 | 1;
            }
          }
          uVar9 = 0;
          dtc2_set_clear_fault(0,*(undefined2 *)((uint3)(sVar5 + 0x5b58U & 0x3fff) + 0x108000),0);
        }
        else {
          if ((*(ushort *)
                ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b46U & 0x3fff) + 0x108000) & 0x3fff) +
                0x108000) & uVar3) == 0) {
            if ((*(ushort *)
                  ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5b48U & 0x3fff) + 0x108000) & 0x3fff) +
                  0x108000) & uVar3) == 0) {
              uVar1 = *(ushort *)((uint3)(sVar5 + 0x5b5eU & 0x3fff) + 0x108000);
              *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
                   *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) | bVar8;
              if (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) == 2) {
                uVar4 = *(ushort *)((uint3)(sVar5 + 0x5b5cU & 0x3fff) + 0x108000);
                *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
                     *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | bVar8;
              }
            }
            else {
              uVar1 = *(ushort *)((uint3)(sVar5 + 0x5b5cU & 0x3fff) + 0x108000);
              *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
                   *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) | bVar8;
              if (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) == 2) {
                uVar4 = *(ushort *)((uint3)(sVar5 + 0x5b5eU & 0x3fff) + 0x108000);
                *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
                     *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | bVar8;
              }
            }
          }
          else {
            uVar1 = *(ushort *)((uint3)(sVar5 + 0x5b5aU & 0x3fff) + 0x108000);
            *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
                 *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) | bVar8;
            if (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) == 1) {
              uVar4 = *(ushort *)((uint3)(sVar5 + 0x5b5cU & 0x3fff) + 0x108000);
              *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
                   *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | bVar8;
              uVar4 = *(ushort *)((uint3)(sVar5 + 0x5b5eU & 0x3fff) + 0x108000);
              *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
                   *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | bVar8;
            }
          }
          if (*(short *)((uint3)(sVar5 + 0x5b58U & 0x3fff) + 0x108000) == 0x24) {
            uVar4 = flags_fd1e;
            if ((uVar4 & 0x10) == 0) {
              uVar4 = flags_fd1e;
              flags_fd1e = uVar4 | 0x10;
              dtc_reaction_timer = dtc_reaction_hold;
            }
            else {
              cVar6 = dtc_reaction_timer;
              if (cVar6 == '\0') {
                dtc2_set_clear_fault
                          (1,*(undefined2 *)((uint3)(sVar5 + 0x5b58U & 0x3fff) + 0x108000),0);
              }
            }
          }
          else {
            dtc2_set_clear_fault(1,*(undefined2 *)((uint3)(sVar5 + 0x5b58U & 0x3fff) + 0x108000),0);
          }
          if ((uVar3 & 1) != 0) {
            dtc2_fault_e66a_set();
          }
          if ((uVar3 & 2) != 0) {
            dtc2_fault_e66b_set();
          }
        }
        uVar4 = flags_fd1e;
        if ((uVar4 & 2) != 0) {
          uVar4 = *(ushort *)((uint3)(sVar5 + 0x5b60U & 0x3fff) + 0x108000);
          *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
               *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | (byte)uVar9;
        }
        uVar4 = flags_fd1e;
        if (((uVar4 & 8) != 0) && (sVar2 != 0)) {
          bVar8 = (byte)sVar2;
          if (uVar9 == 0) {
            uVar9 = *(ushort *)((uint3)(sVar5 + 0x5b60U & 0x3fff) + 0x108000);
            *(byte *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
                 *(byte *)((uint3)(uVar9 & 0x3fff) + 0x108000) & ~bVar8;
          }
          else {
            uVar9 = *(ushort *)((uint3)(sVar5 + 0x5b60U & 0x3fff) + 0x108000);
            *(byte *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
                 *(byte *)((uint3)(uVar9 & 0x3fff) + 0x108000) | bVar8;
          }
        }
        uVar3 = ~uVar3;
        uVar9 = *(ushort *)((uint3)(sVar5 + 0x5b46U & 0x3fff) + 0x108000);
        *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) & uVar3;
        uVar9 = *(ushort *)((uint3)(sVar5 + 0x5b48U & 0x3fff) + 0x108000);
        *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) & uVar3;
        uVar9 = *(ushort *)((uint3)(sVar5 + 0x5b4aU & 0x3fff) + 0x108000);
        *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) & uVar3;
      }
      else {
        if ((uVar3 & 1) != 0) {
          dtc2_fault_e66a_set();
        }
        if ((uVar3 & 2) != 0) {
          dtc2_fault_e66b_set();
        }
      }
      cVar6 = out_stage_scan_idx;
      out_stage_scan_idx = cVar6 + '\x01';
    }
    cVar6 = out_stage_scan_end;
    if (cVar6 == '\x16') {
      uVar9 = flags_fd1e;
      if ((uVar9 & 8) != 0) {
        uVar9 = flags_fd16;
        flags_fd16 = uVar9 & 0xffef;
        uVar9 = flags_fd1e;
        flags_fd1e = uVar9 & 0xfff7;
      }
      uVar9 = flags_fd16;
      if ((uVar9 & 0x10) != 0) {
        uVar9 = flags_fd1e;
        flags_fd1e = uVar9 | 4;
      }
      out_stage_scan_end = 0;
      uVar9 = flags_fd1e;
      flags_fd1e = uVar9 & 0xfffd;
    }
  }
  return;
}



//////// crank_output_enable_seq @ 128a38  size 162
// callers: 1388cc

/* [high/b21] [high/crank_isr] re-enables injector CC13/14/11/12 then coil CC1/CC2 interrupts after
   sync, state 0xE34A */

void crank_output_enable_seq(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = flags_fd1e;
  if ((uVar2 & 4) == 0) {
    crank_output_enable_state = 0;
    return;
  }
  uVar1 = crank_output_enable_state;
  switch(uVar1) {
  case 0:
    break;
  case 1:
    uVar2 = inj_mode_flags;
    if ((uVar2 & 0x200) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 0x100;
      __atomic(1);
      uVar2 = CC13IC;
      CC13IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 2;
    return;
  case 2:
    uVar2 = inj_mode_flags;
    if ((uVar2 & 0x200) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 0x100;
      __atomic(1);
      uVar2 = CC14IC;
      CC14IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 3;
    return;
  case 3:
    uVar2 = inj_mode_flags;
    if ((uVar2 & 0x200) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 0x100;
      __atomic(1);
      uVar2 = CC11IC;
      CC11IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 4;
    return;
  case 4:
    uVar2 = inj_mode_flags;
    if ((uVar2 & 0x200) == 0) {
      uVar2 = inj_mode_flags;
      inj_mode_flags = uVar2 | 0x100;
      __atomic(1);
      uVar2 = CC12IC;
      CC12IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 5;
    return;
  case 5:
    uVar2 = sync_status;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = ign_coil_a_flags;
      ign_coil_a_flags = uVar2 | 0x400;
      __atomic(1);
      uVar2 = CC1IC;
      CC1IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 6;
    return;
  case 6:
    uVar2 = sync_status;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = ign_coil_a_flags;
      ign_coil_a_flags = uVar2 | 0x400;
      __atomic(1);
      uVar2 = CC2IC;
      CC2IC = uVar2 & 0xff3f | 0xc0;
    }
    uVar2 = flags_fd1e;
    flags_fd1e = uVar2 | 8;
  default:
    crank_output_enable_state = 0;
    uVar2 = flags_fd1e;
    flags_fd1e = uVar2 & 0xfffb;
    return;
  }
  uVar2 = ssc_state_flags;
  if ((uVar2 & 0x200) == 0) {
    return;
  }
  crank_output_enable_state = 1;
  return;
}



//////// pwr_hook_12ff0e @ 128ada  size 10
// callers: 12c9cc

/* [high/b21] [high/os] wrapper calling FUN_12ff0e(cal 0x0346) */

void pwr_hook_12ff0e(void)

{
  pwr_relay_mode_set(pwr_afterrun_time);
  return;
}



//////// init_engine_sw @ 128ae4  size 168
// callers: 118576

/* [med/b21] [med/os] software init: NV restore, module init lists, alarm init */

void init_engine_sw(void)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  undefined2 extraout_r10;
  undefined2 extraout_r11;
  
  uVar3 = eng_throttle_flags;
  uVar5 = ign_coil_a_flags;
  uVar6 = eng_throttle_flags;
  eng_throttle_flags = uVar6 & 0xff7f | ((uVar5 & 0x10) >> 4 ^ 1) << 7;
  nvm_powerdown_save();
  init_clear_flags_fd6c();
  uVar5 = ign_coil_a_flags;
  uVar6 = eng_throttle_flags;
  eng_throttle_flags = uVar6 & 0xff7f | ((uVar5 & 0x10) >> 4 ^ 1) << 7;
  immo_comm_state = 0;
  uVar5 = boot_mode_bits;
  if (((uVar5 & 0x400) != 0) && (cVar1 = reset_count_boot400, cVar1 != -1)) {
    reset_count_boot400 = cVar1 + '\x01';
  }
  init_modules_list1();
  init_modules_list2();
  sVar2 = eep_active_data_ptr;
  sVar4 = eep_active_data_ptr_hi;
  if (sVar2 != 0 || sVar4 != 0) {
    uVar3 = eep_active_data_ptr;
    uVar3 = eep_active_data_ptr_hi;
    lib_read_far_u32();
    DPP0 = 0x42;
    eep_restored_u32_lo = extraout_r10;
    eep_restored_u32_hi = extraout_r11;
  }
  uVar5 = boot_reset_status;
  if (((uVar5 & 2) == 0) && (uVar5 = boot_reset_status, (uVar5 & 4) == 0)) {
    dtc2_set_clear_fault_simple(0,0x39);
  }
  else {
    uVar7 = reset_count_cause;
    uVar7 = lib_add_u8_sat(uVar7,1);
    reset_count_cause = uVar7;
    dtc2_set_clear_fault_simple(1,0x39);
  }
  pwr_state = 0;
  pwr_state_machine();
  os_init_alarms();
  return;
}



//////// reset_counters_clear @ 128b8c  size 30
// callers: 12cab4

/* [med/b21] [med/os] clears reset-cause counters E64D/E64E/E64C and restored u32 E702/E704 on init
   code 0/5 */

void reset_counters_clear(short param_1)

{
  reset_count_boot400 = 0;
  if ((param_1 == 0) || (param_1 == 5)) {
    eep_restored_u32_lo = 0;
    eep_restored_u32_hi = 0;
    reset_count_cause = 0;
    reset_count_c = 0;
  }
  return;
}



//////// pwr_state_machine @ 128baa  size 554
// callers: 128ae4 138780

/* [med/b21] [med/os] ECU power/key state machine 0xE34E (init/run/afterrun/shutdown+EEPROM write)
    */

ushort pwr_state_machine(void)

{
  char cVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  ushort uVar6;
  byte bVar7;
  
  uVar6 = ign_coil_a_flags;
  uVar4 = eng_throttle_flags;
  eng_throttle_flags = uVar4 & 0xff7f | ((uVar6 & 0x10) >> 4 ^ 1) << 7;
  uVar6 = pwr_state;
  if (uVar6 == 0) {
    pwr_state = 1;
    immo_comm_state = 1;
    out_main_relay_hold(1);
    os_hook_power_on();
    uVar6 = os_worker_list_a();
    return uVar6;
  }
  if (uVar6 == 1) {
    uVar6 = eng_throttle_flags;
    if ((uVar6 & 0x80) != 0) {
      return 1;
    }
    pwr_state = 2;
    immo_comm_state = 2;
    os_hook_power_down();
    os_worker_list_b();
    pwr_run_delay = pwr_run_delay_init;
    uVar6 = immo_status_word;
    if ((uVar6 & 0x8000) == 0) {
      return (ushort)pwr_run_delay_init;
    }
    uVar6 = pwr_relay_mode_set(pwr_afterrun_time);
    return uVar6;
  }
  if (uVar6 != 2) {
    if (uVar6 != 3) {
      sVar2 = err_bad_param_cnt;
      err_bad_param_cnt = sVar2 + 1;
      return uVar6;
    }
    os_wrap_12204a();
    pwr_main_relay_selftest();
    nv_checksum_check();
    uVar6 = PSW;
    if ((uVar6 & 0x40) == 0) {
      cVar1 = nvm_write_guard_lo;
      lib_store_pair_93_b(0xe7b6,0xe7b7,cVar1 + '\x01');
      flash_unlock_key = 0x53;
      flash_unlock_key_1 = 0x96;
      flash_write_key_hi = 0xf0;
      flash_write_key_lo = 0x5a;
      uVar6 = PSW;
      PSW = uVar6 & 0xf7ff;
      nvm_restore_all(0x5f4e);
      lib_store_pair_93_b(0xe7b6,0xe7b7,0);
      uVar6 = flags_fd16;
      if ((uVar6 & 0x20) != 0) {
        diag_flash_prog_id();
      }
      sVar2 = eep_active_data_ptr;
      sVar3 = eep_active_data_ptr_hi;
      if (sVar2 != 0 || sVar3 != 0) {
        flash_unlock_key = 0x53;
        flash_unlock_key_1 = 0xac;
        flash_write_key_hi = 0xf0;
        flash_write_key_lo = 0x5a;
        eep_write_word(0xf00f,0);
        if ((immo_option_byte & 0x20) == 0) {
          bVar7 = immo_key_count;
        }
        else {
          bVar7 = immo_auth_counter;
        }
        if (bVar7 != 0) {
          flash_unlock_key = 0x65;
          flash_unlock_key_1 = 0xac;
          flash_write_key_hi = 0xf0;
          flash_write_key_lo = 0x5a;
          eep_write_word(-1 << (ushort)bVar7,2);
          flash_unlock_key = 0x65;
          flash_unlock_key_1 = 0xac;
          flash_write_key_hi = 0xf0;
          flash_write_key_lo = 0x5a;
          eep_write_word(-1 << (ushort)bVar7,4);
        }
      }
    }
    else {
      uVar6 = PSW;
      PSW = uVar6 & 0xf7ff;
    }
    nv_clear_e7c0();
    nv_clear_e7a0();
    uVar6 = os_power_off();
    return uVar6;
  }
  uVar6 = eng_throttle_flags;
  if ((char)((uVar6 & 0x80) >> 7) == '\x01') {
    uVar6 = flags_fd1e;
    flags_fd1e = uVar6 & 0xffbf;
    pwr_state = 1;
    immo_comm_state = 1;
    os_hook_power_on();
    uVar6 = os_worker_list_a();
    return uVar6;
  }
  if ((((fuel_options & 1) == 0) && (cVar1 = pwr_afterrun_timer, cVar1 != '\0')) ||
     (bVar7 = pwr_afterrun_timer,
     (short)((ushort)pwr_afterrun_time - (ushort)DAT_108347) < (short)(ushort)bVar7)) {
    uVar6 = flags_fd1e;
    flags_fd1e = uVar6 | 0x40;
  }
  else {
    uVar6 = flags_fd1e;
    flags_fd1e = uVar6 & 0xffbf;
  }
  cVar1 = pwr_run_delay;
  if (cVar1 == '\0') {
    uVar5 = reset_count_c;
    uVar5 = lib_add_u8_sat(uVar5,1);
    reset_count_c = uVar5;
  }
  bVar7 = pwr_run_delay;
  if (bVar7 != 0) {
    cVar1 = diag_cnt_e1f7;
    if (((cVar1 != '\0') && (uVar6 = flags_fd1e, (uVar6 & 0x40) != 0)) &&
       (uVar6 = flags_fd1e, (uVar6 & 0x20) == 0)) {
      return (ushort)bVar7;
    }
    bVar7 = pwr_hold_refcount;
    if (bVar7 != 0) {
      return (ushort)bVar7;
    }
  }
  pwr_state = 3;
  immo_comm_state = 3;
  return 3;
}



//////// nvm_write_guard_clear @ 128dd4  size 16
// callers: 137ce8

/* [high/b21] [high/nvm] clears flash write-in-progress guard E7B6/E7B7 */

void nvm_write_guard_clear(void)

{
  lib_store_pair_93_b(0xe7b6,0xe7b7,0);
  return;
}



//////// nvm_write_guard_check @ 128de4  size 20
// callers: 137ce8 138210

/* [high/b21] [high/nvm] checks guard E7B6/E7B7, returns value<<8|carry */

ushort nvm_write_guard_check(void)

{
  ushort uVar1;
  byte extraout_RH4;
  
  lib_check_pair_93_b(0xe7b6,0xe7b7);
  uVar1 = PSW;
  return (ushort)extraout_RH4 << 8 | (uVar1 & 0x40) >> 6;
}



//////// afterrun_poweroff_check @ 128df8  size 26
// callers: 13895c

/* [med/b21] [med/os] after-run timer E057 (cal 0x9E3); calls os_power_off when power gone and timer
   expires */

char afterrun_poweroff_check(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = ign_coil_a_flags;
  if ((uVar1 & 0x10) == 0) {
    afterrun_poweroff_timer = afterrun_poweroff_time;
    cVar2 = afterrun_poweroff_time;
  }
  else {
    cVar2 = afterrun_poweroff_timer;
    if (cVar2 == '\0') {
      cVar2 = os_power_off();
      return cVar2;
    }
  }
  return cVar2;
}



//////// pump_relay_output @ 128e12  size 28
// callers: 128e80 128ee8 128e66 128eac 128e5a

/* [high/b21] [high/sensors_idle_ac] FD70.14 -> FDB4.12 fuel pump relay */

void pump_relay_output(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd36;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x4000) == 0) {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 & 0xf7ff;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 0x400) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 & 0xefff;
      }
    }
    else {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 | 0x800;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 0x400) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 | 0x1000;
        return;
      }
    }
  }
  return;
}



//////// main_relay_output @ 128e2e  size 42
// callers: 128f62 128f5a

/* [med/b21] [med/sensors_idle_ac] FD70.15 -> FDB4.11 main relay from command byte */

void main_relay_output(char param_1)

{
  short sVar1;
  ushort uVar2;
  
  if (param_1 == '\x01') {
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 | 0x2000;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x1000) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 | 0x800;
    }
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 | 0x8000;
    return;
  }
  if (param_1 != '\0') {
    sVar1 = err_bad_param_cnt;
    err_bad_param_cnt = sVar1 + 1;
    return;
  }
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 & 0xdfff;
  uVar2 = out_diag_state_b;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xf7ff;
  }
  uVar2 = diag_lamp_status;
  diag_lamp_status = uVar2 & 0x7fff;
  return;
}



//////// stub_empty_128e58 @ 128e58  size 2
// callers: 

/* [high/b21] [high/os] empty RET stub, no callers */

void stub_empty_128e58(void)

{
  return;
}



//////// pump_handler_powerdown @ 128e5a  size 12
// callers: 12c90c

/* [med/b21] [med/sensors_idle_ac] power-down pump hook: clear FD1E.7, pump off, push output */

void pump_handler_powerdown(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0xff7f;
  pump_off();
  pump_relay_output();
  return;
}



//////// pump_handler_powerdown2 @ 128e66  size 26
// callers: 12c8a2

/* [med/b21] [med/sensors_idle_ac] power-down pump hook gated by FD1E.7 / immo status */

void pump_handler_powerdown2(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd1e;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = immo_status_word;
    if ((uVar1 & 0x8000) == 0) {
      pump_off();
    }
  }
  else {
    uVar1 = flags_fd1e;
    flags_fd1e = uVar1 & 0xff7f;
    pump_off();
  }
  pump_relay_output();
  return;
}



//////// pump_keyon_prime @ 128e80  size 44
// callers: 12c7c0

/* [med/b21] [med/sensors_idle_ac] key-on: main relay on, fuel pump prime cal 0x9E5 */

void pump_keyon_prime(void)

{
  ushort uVar1;
  
  main_relay_on();
  uVar1 = DAT_00fdd8;
  if (((((uVar1 & 2) == 0) && (uVar1 = DAT_00fdd8, (uVar1 & 1) != 0)) &&
      (uVar1 = eng_throttle_flags, (uVar1 & 0x40) != 0)) &&
     (uVar1 = DAT_00fd90, (uVar1 & 0x1000) == 0)) {
    uVar1 = flags_fd1e;
    flags_fd1e = uVar1 | 0x80;
    pump_on_for(pump_prime_time);
  }
  else {
    pump_on_for(8);
  }
  pump_relay_output();
  return;
}



//////// pump_handler_run @ 128eac  size 38
// callers: 12c9c6

/* [med/b21] [med/sensors_idle_ac] run-state pump hook, immo-gated (FUN_13d960) */

void pump_handler_run(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0xff7f;
  if (((immo_option_byte & 0x20) == 0) || (cVar2 = immo_alt_is_authorized(), cVar2 != '\0')) {
    pump_off();
  }
  else {
    pump_on_for(8);
  }
  pump_relay_output();
  return;
}



//////// pump_prime_req_latch @ 128ed2  size 16
// callers: 12ca84

/* [med/b21] [med/sensors_idle_ac] sets/clears pump-prime request latch FDD8.0/.1 */

void pump_prime_req_latch(short param_1)

{
  ushort uVar1;
  
  if (param_1 == 0) {
    uVar1 = DAT_00fdd8;
    DAT_00fdd8 = uVar1 & 0xfffd;
    uVar1 = DAT_00fdd8;
    DAT_00fdd8 = uVar1 | 1;
    return;
  }
  uVar1 = DAT_00fdd8;
  DAT_00fdd8 = uVar1 | 2;
  uVar1 = DAT_00fdd8;
  DAT_00fdd8 = uVar1 & 0xfffe;
  return;
}



//////// main_relay_off_wrap @ 128ee2  size 6
// callers: 

/* [high/b21] [high/sensors_idle_ac] wrapper -> main_relay_output(0), no callers */

void main_relay_off_wrap(void)

{
  main_relay_off();
  return;
}



//////// pump_relay_logic @ 128ee8  size 86
// callers: 138780

/* [med/b21] [med/sensors_idle_ac] fuel pump run timer E00A / RPM condition */

void pump_relay_logic(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  bVar1 = eng_speed_rpm32;
  if (pump_rpm_thr < bVar1) {
    uVar2 = flags_fd1e;
    flags_fd1e = uVar2 & 0xff7f;
    uVar2 = DAT_00fdd8;
    DAT_00fdd8 = uVar2 | 2;
    uVar2 = DAT_00fdd8;
    DAT_00fdd8 = uVar2 & 0xfffe;
  }
  uVar2 = flags_fd16;
  if ((uVar2 & 0x10) != 0) {
    pump_on_for(1);
  }
  cVar3 = pump_timer;
  if (cVar3 == '\0') {
    uVar2 = flags_fd1e;
    flags_fd1e = uVar2 & 0xff7f;
    pump_off();
  }
  if (((immo_option_byte & 0x20) == 0) || (cVar3 = immo_alt_is_authorized(), cVar3 == '\0')) {
    uVar2 = eng_throttle_flags;
    if (((uVar2 & 0x80) != 0) && (uVar2 = immo_status_word, (uVar2 & 0x8000) != 0)) {
      pump_on_for(8);
    }
  }
  else {
    uVar2 = flags_fd1e;
    if ((uVar2 & 0x80) == 0) {
      pump_off();
    }
  }
  pump_relay_output();
  return;
}



//////// pump_off @ 128f3e  size 8
// callers: 128e66 128ee8 128eac 128e5a

/* [high/b21] [high/sensors_idle_ac] pump_timer E00A=0, clear FD70.14 */

void pump_off(void)

{
  ushort uVar1;
  
  pump_timer = 0;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xbfff;
  return;
}



//////// pump_on_for @ 128f46  size 20
// callers: 128e80 128ee8 128eac

/* [high/b21] [high/sensors_idle_ac] timed pump run: pump_timer=n, set FD70.14 (if FUN_12aff2 ok) */

void pump_on_for(undefined2 param_1)

{
  ushort uVar1;
  char cVar2;
  
  cVar2 = immo_auth_complete_query(param_1);
  if (cVar2 == '\0') {
    pump_timer = (char)param_1;
    uVar1 = diag_lamp_status;
    diag_lamp_status = uVar1 | 0x4000;
  }
  return;
}



//////// main_relay_off @ 128f5a  size 8
// callers: 128ee2

/* [high/b21] [high/sensors_idle_ac] main_relay_output(0) */

void main_relay_off(void)

{
  main_relay_output(0);
  return;
}



//////// main_relay_on @ 128f62  size 8
// callers: 128e80

/* [high/b21] [high/sensors_idle_ac] main_relay_output(1) */

void main_relay_on(void)

{
  main_relay_output(1);
  return;
}



//////// stub_empty_128f6a @ 128f6a  size 2
// callers: 

/* [high/b21] [high/os] empty RET stub, no callers */

void stub_empty_128f6a(void)

{
  return;
}



//////// ign_transient_reset_wrap1 @ 128f6c  size 6
// callers: 12c7c0

/* [high/b21] [high/ignition] wrapper -> FUN_1294CE ign transient reset */

void ign_transient_reset_wrap1(void)

{
  ign_transient_reset();
  return;
}



//////// stub_empty_128f72 @ 128f72  size 2
// callers: 12c8a2

/* [high/b21] [high/os] empty RET stub hook */

void stub_empty_128f72(void)

{
  return;
}



//////// ign_transient_reset_wrap2 @ 128f74  size 6
// callers: 12c9d6

/* [high/b21] [high/ignition] wrapper -> FUN_1294CE ign transient reset */

void ign_transient_reset_wrap2(void)

{
  ign_transient_reset();
  return;
}



//////// antijerk_fault_cnt_clear @ 128f7a  size 26
// callers: 12cab4

/* [med/b21] [med/ignition] clears anti-jerk fault accumulators E64F/E650 on init code 0/5/2 */

void antijerk_fault_cnt_clear(short param_1)

{
  ushort uVar1;
  
  if (((param_1 == 0) || (param_1 == 5)) ||
     ((param_1 == 2 && (uVar1 = Ram00fdde, (uVar1 & 0x80) != 0)))) {
    ign_antijerk_fault_cnt_pos = 0;
    ign_antijerk_fault_cnt_neg = 0;
  }
  return;
}



//////// ign_antijerk_calc @ 128f94  size 444
// callers: 138802

/* [med/b21] [med/ignition] anti-jerk/dashpot transient spark corrector E354 (gain E0C8, integrators
   E356/E358); raises DTC 0x26 */

void ign_antijerk_calc(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  short sVar8;
  
  ign_antijerk_scratch_e58c = 0;
  ign_antijerk_scratch_e58e = 0;
  ign_transient_base = 0;
  uVar6 = ign_transient_offset_out;
  uVar7 = lib_sub_u16_to_s16_sat(uVar6,0);
  ign_transient_delta = uVar7;
  if ((cfg_opt_0350 & 2) == 0) {
    uVar1 = DAT_00fd72;
    if ((uVar1 & 0x80) == 0) {
      ign_antijerk_corr_2 = ign_transient_neutral;
      ign_antijerk_integ_dn_val = 0;
      ign_antijerk_integ_up_val = 0;
    }
    else {
      uVar6 = ign_transient_load;
      uVar6 = lib_interp1d_u8_equidistant(0xafd,0x5ac2,uVar6);
      ign_antijerk_gain = uVar6;
      ign_antijerk_integ_up();
      ign_antijerk_integ_down();
      bVar5 = ign_antijerk_gain;
      sVar2 = ign_antijerk_integ_up_val;
      uVar3 = (ushort)((int)sVar2 * 3);
      uVar1 = (ushort)bVar5 * 0x100 + uVar3;
      uVar4 = ign_antijerk_integ_dn_val;
      sVar8 = uVar1 + uVar4;
      sVar2 = (short)((uint)((int)sVar2 * 3) >> 0x10) + (ushort)CARRY2((ushort)bVar5 * 0x100,uVar3)
              + ((short)uVar4 >> 0xf) + (ushort)CARRY2(uVar1,uVar4);
      if ((sVar2 < 1) && (sVar2 < 0)) {
        sVar8 = 0;
      }
      else if ((-1 < sVar2) && (0 < sVar2)) {
        sVar8 = -1;
      }
      ign_antijerk_corr_2 = sVar8;
    }
  }
  else {
    uVar6 = ign_transient_load;
    uVar6 = lib_interp1d_u8_equidistant(0xafd,0x5ac2,uVar6);
    ign_antijerk_gain = uVar6;
    ign_antijerk_integ_up();
    ign_antijerk_integ_down();
    bVar5 = ign_antijerk_gain;
    sVar2 = ign_antijerk_integ_up_val;
    uVar3 = (ushort)((int)sVar2 * 3);
    uVar1 = (ushort)bVar5 * 0x100 + uVar3;
    uVar4 = ign_antijerk_integ_dn_val;
    sVar8 = uVar1 + uVar4;
    sVar2 = (short)((uint)((int)sVar2 * 3) >> 0x10) + (ushort)CARRY2((ushort)bVar5 * 0x100,uVar3) +
            ((short)uVar4 >> 0xf) + (ushort)CARRY2(uVar1,uVar4);
    if ((sVar2 < 1) && (sVar2 < 0)) {
      sVar8 = 0;
    }
    else if ((-1 < sVar2) && (0 < sVar2)) {
      sVar8 = -1;
    }
    ign_antijerk_corr_2 = sVar8;
  }
  uVar7 = ign_antijerk_corr_2;
  stub_ret_129640(uVar7);
  uVar1 = flags_fd1e;
  if ((uVar1 & 0x800) != 0) {
    sVar8 = ign_transient_delta;
    if (sVar8 < 0) {
      sVar8 = ign_transient_delta;
      sVar8 = -sVar8;
    }
    else {
      sVar8 = ign_transient_delta;
    }
    if ((((short)(ushort)ign_antijerk_fault_mag_thr < sVar8) &&
        (uVar1 = DAT_00fd94, (uVar1 & 0x40) == 0)) && (uVar1 = DAT_00fd92, (uVar1 & 0x2000) == 0)) {
      uVar1 = flags_fd1e;
      flags_fd1e = uVar1 | 0x400;
      uVar6 = ign_antijerk_fault_cnt;
      bVar5 = lib_add_u8_sat(uVar6,1);
      ign_antijerk_fault_cnt = bVar5;
      if (ign_antijerk_fault_cnt_thr <= bVar5) {
        ign_antijerk_fault_cnt = 0;
        ign_transient_dtc_delay = ign_antijerk_dtc_delay;
        dtc2_set_clear_fault(1,0x26,0);
        sVar8 = ign_transient_delta;
        if (sVar8 < 1) {
          uVar6 = ign_antijerk_fault_cnt_neg;
          uVar6 = lib_add_u8_sat(uVar6,ign_antijerk_fault_step);
          ign_antijerk_fault_cnt_neg = uVar6;
        }
        else {
          uVar6 = ign_antijerk_fault_cnt_pos;
          uVar6 = lib_add_u8_sat(uVar6,ign_antijerk_fault_step);
          ign_antijerk_fault_cnt_pos = uVar6;
        }
      }
    }
    else {
      ign_antijerk_fault_cnt = 0;
      uVar1 = flags_fd1e;
      flags_fd1e = uVar1 & 0xfbff;
    }
  }
  return;
}



//////// ign_transient_enable_eval @ 129150  size 712
// callers: 13895c

/* [med/b21] [med/ignition] evaluates soft-transition/alt-map enable (FD1E.9) and operands
   E0C5/E0C6/E0CA */

char ign_transient_enable_eval(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  byte bVar5;
  char extraout_RL4;
  undefined1 extraout_RL4_00;
  char cVar6;
  ushort uVar7;
  byte unaff_RL6;
  
  uVar7 = fuel_cut_flags;
  if ((uVar7 & 0x2000) == 0) {
    uVar7 = flags_fd1e;
    flags_fd1e = uVar7 & 0xfdff;
    uVar7 = flags_fd1e;
    flags_fd1e = uVar7 & 0xfeff;
    goto LAB_129340;
  }
  uVar7 = dtc_control_word;
  if ((uVar7 & 0x10) == 0) {
    uVar4 = crank_rpm_axis;
    uVar1 = load_air_charge;
    uVar4 = lib_interp2d_u8_equidistant(0xaac,0x5ac7,uVar4,uVar1);
    uVar1 = ign_altmode_load_mult;
    unaff_RL6 = lib_mul_u8_q7_sat(uVar4,uVar1);
  }
  else {
    unaff_RL6 = ign_altmode_load_default;
  }
  if (((((ign_altmode_enable & 0x20) == 0) || (uVar7 = flags_fd1e, (uVar7 & 0x800) == 0)) ||
      (uVar7 = flags_fd1e, (uVar7 & 0x200) != 0)) ||
     ((uVar7 = fuel_start_flags, (uVar7 & 0x4000) == 0 ||
      (bVar3 = sens_coolant,
      (ushort)bVar3 <= (ushort)ign_altmode_coolant_thr + (ushort)ign_altmode_coolant_hyst)))) {
LAB_129274:
    uVar7 = flags_fd1e;
    if ((uVar7 & 0x200) != 0) {
      if ((((ign_altmode_enable & 0x20) != 0) && (uVar7 = fuel_start_flags, (uVar7 & 0x4000) != 0))
         && ((bVar3 = sens_coolant, ign_altmode_coolant_thr < bVar3 &&
             (bVar3 = sens_iat, ign_altmode_iat_thr < bVar3)))) {
        uVar1 = crank_rpm_axis;
        bVar5 = lib_interp1d_u8_equidistant(0xa9b,0x5ac2,uVar1);
        bVar3 = sens_tps_rel;
        if (((((bVar3 <= bVar5) &&
              (uVar7 = adc_batt_filt, (ushort)ign_altmode_batt_thr <= uVar7 >> 8)) &&
             (uVar7 = eng_throttle_flags, (uVar7 & 0x20) == 0)) &&
            ((bVar3 = load_baro_inv, bVar3 < ign_altmode_baro_limit &&
             ((((bVar3 = vss_nv_ratio, bVar3 <= ign_altmode_vssratio_limit &&
                (bVar3 = vss_speed, ign_altmode_speed_thr <= bVar3)) ||
               (uVar7 = DAT_00fd90, (uVar7 & 0x80) != 0)) &&
              ((ign_altmode_load_thr < unaff_RL6 &&
               ((uVar7 = DAT_00fd90, (uVar7 & 0x800) == 0 ||
                (uVar7 = diag_fault_flags, (uVar7 & 0x800) == 0)))))))))) &&
           (((uVar7 = DAT_00fd90, (uVar7 & 0x400) == 0 ||
             (uVar7 = diag_fault_flags, (uVar7 & 0x400) == 0)) &&
            ((((uVar7 = DAT_00fd90, (uVar7 & 0x1000) == 0 ||
               (uVar7 = diag_fault_flags, (uVar7 & 0x1000) == 0)) &&
              ((((uVar7 = DAT_00fd90, (uVar7 & 0x2000) == 0 ||
                 (uVar7 = diag_fault_flags, (uVar7 & 0x2000) == 0)) &&
                (((uVar7 = DAT_00fd92, (uVar7 & 0x2000) == 0 &&
                  (uVar7 = Ram00fddc, (uVar7 & 0x2000) == 0)) &&
                 (uVar7 = DAT_00fde8, (uVar7 & 0x2000) == 0)))) &&
               ((uVar7 = DAT_00fd94, (uVar7 & 0x40) == 0 &&
                (uVar7 = DAT_00fdec, (uVar7 & 0x40) == 0)))))) &&
             ((uVar7 = DAT_00fd94, (uVar7 & 0x80) == 0 && (uVar7 = DAT_00fdec, (uVar7 & 0x80) == 0))
             )))))) goto LAB_129332;
      }
      uVar7 = flags_fd1e;
      flags_fd1e = uVar7 & 0xfeff;
    }
  }
  else {
    uVar1 = crank_rpm_axis;
    uVar7 = lib_interp1d_u8_equidistant(0xa9b,0x5ac2,uVar1);
    bVar3 = sens_tps_rel;
    if ((((((short)((uVar7 & 0xff) - (ushort)ign_altmode_tps_offset) <= (short)(ushort)bVar3) ||
          ((uVar7 = adc_batt_filt,
           uVar7 >> 8 <= (ushort)ign_altmode_batt_thr + (ushort)ign_altmode_batt_hyst ||
           (bVar3 = sens_iat,
           (ushort)bVar3 <= (ushort)ign_altmode_iat_thr + (ushort)ign_altmode_iat_hyst)))) ||
         (uVar7 = eng_throttle_flags, (uVar7 & 0x20) != 0)) ||
        ((bVar3 = load_baro_inv, ign_altmode_baro_limit <= bVar3 ||
         (((bVar3 = vss_nv_ratio, ign_altmode_vssratio_limit < bVar3 ||
           (bVar3 = vss_speed,
           (ushort)bVar3 < (ushort)ign_altmode_speed_thr + (ushort)ign_altmode_speed_hyst)) &&
          (uVar7 = DAT_00fd90, (uVar7 & 0x80) == 0)))))) ||
       (((((ushort)unaff_RL6 <= (ushort)ign_altmode_load_thr + (ushort)ign_altmode_load_hyst ||
          (uVar7 = DAT_00fd90, (uVar7 & 0x800) != 0)) || (uVar7 = DAT_00fd90, (uVar7 & 0x400) != 0))
        || (((uVar7 = DAT_00fd90, (uVar7 & 0x1000) != 0 ||
             (uVar7 = DAT_00fd90, (uVar7 & 0x2000) != 0)) ||
            ((uVar7 = DAT_00fd92, (uVar7 & 0x2000) != 0 ||
             ((((uVar7 = DAT_00fd94, (uVar7 & 0x40) != 0 ||
                (uVar7 = DAT_00fde8, (uVar7 & 0x2000) != 0)) ||
               (uVar7 = DAT_00fdec, (uVar7 & 0x40) != 0)) ||
              ((uVar7 = DAT_00fd94, (uVar7 & 0x80) != 0 || (uVar7 = DAT_00fdec, (uVar7 & 0x80) != 0)
               ))))))))))) goto LAB_129274;
    uVar7 = flags_fd1e;
    flags_fd1e = uVar7 | 0x100;
  }
LAB_129332:
  uVar7 = immo_notauth_lamp_flag;
  if (((uVar7 & 0x20) == 0) || (uVar7 = flags_fd1e, (uVar7 & 0x100) == 0)) {
    uVar7 = flags_fd1e;
    flags_fd1e = uVar7 & 0xfdff;
  }
  else {
    uVar7 = flags_fd1e;
    flags_fd1e = uVar7 | 0x200;
  }
LAB_129340:
  uVar7 = flags_fd1e;
  if (((uVar7 & 0x200) == 0) || (uVar7 = dtc_control_word, (uVar7 & 8) != 0)) {
    uVar7 = DAT_00fd72;
    DAT_00fd72 = uVar7 & 0xff7f;
    ign_transient_load = 0;
    uVar7 = dtc_control_word;
    if ((uVar7 & 8) == 0) {
      uVar7 = flags_fd1e;
      flags_fd1e = uVar7 & 0xfdff;
    }
    else {
      uVar7 = flags_fd1e;
      flags_fd1e = uVar7 | 0x200;
    }
  }
  else {
    uVar7 = DAT_00fd72;
    DAT_00fd72 = uVar7 | 0x80;
    ign_transient_load = unaff_RL6;
  }
  if ((cfg_opt_0350 & 2) != 0) {
    ign_transient_load = ign_transient_load_forced;
  }
  cVar6 = ign_transient_load;
  if ((cVar6 == '\0') && (uVar7 = flags_fd1e, (uVar7 & 0x400) == 0)) {
    uVar1 = ign_transient_hold_cnt;
    lib_sub_u8_floor0(uVar1,1);
    ign_transient_hold_cnt = extraout_RL4;
    if ((extraout_RL4 == '\0') &&
       (((uVar7 = DAT_00fd92, (uVar7 & 0x2000) == 0 && (uVar7 = DAT_00fd94, (uVar7 & 0x40) == 0)) &&
        (uVar7 = Ram00fdde, (uVar7 & 0x40) == 0)))) {
      uVar1 = ign_transient_base;
      ign_transient_base_latched = uVar1;
      uVar7 = flags_fd1e;
      flags_fd1e = uVar7 | 0x800;
    }
  }
  else {
    ign_transient_hold_cnt = ign_transient_hold_init;
  }
  uVar7 = flags_fd1e;
  if ((uVar7 & 0x800) == 0) {
    uVar1 = ign_transient_base;
    ign_transient_offset_out = uVar1;
  }
  else {
    uVar4 = ign_transient_base_latched;
    uVar1 = ign_transient_load;
    lib_add_u8_sat(uVar4,uVar1);
    ign_transient_offset_out = extraout_RL4_00;
  }
  cVar6 = ign_transient_dtc_delay;
  if (cVar6 == '\0') {
    cVar6 = dtc2_set_clear_fault(0,0x26,0);
  }
  else {
    cVar2 = ign_transient_dtc_delay;
    ign_transient_dtc_delay = cVar2 + -1;
  }
  uVar7 = DAT_00fd72;
  if ((uVar7 & 0x80) == 0) {
    ign_adv_offset_target = 0;
  }
  else {
    uVar7 = dtc_control_word;
    if ((uVar7 & 0x10) == 0) {
      uVar4 = crank_rpm_axis;
      uVar1 = load_air_charge;
      cVar6 = lib_interp2d_u8_equidistant(0x9e6,0x5ac7,uVar4,uVar1);
      ign_adv_offset_target = cVar6;
    }
    else {
      ign_adv_offset_target = ign_adv_offset_altmode_val;
      cVar6 = ign_adv_offset_altmode_val;
    }
  }
  return cVar6;
}



//////// fuel_corr_e352 @ 129418  size 130
// callers: 1388cc

/* [low/b21] [low/fuel] ramped base-fuel correction E352 (map 0x0A3A, rate 0x0A8C) */

void fuel_corr_e352(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined2 uVar6;
  
  uVar3 = DAT_00fd72;
  if ((uVar3 & 0x80) == 0) {
    fuel_corr_e352_byte = fuel_corr_e352_default;
  }
  else {
    uVar3 = inj_seq_flags;
    if ((uVar3 & 0x80) == 0) {
      uVar2 = crank_rpm_axis;
      uVar4 = load_air_charge;
      uVar4 = lib_interp2d_u8_equidistant(0xa3a,0x5ac7,uVar2,uVar4);
      fuel_corr_e352_byte = uVar4;
    }
    else {
      uVar4 = diag_mon_e_fuel_target;
      fuel_corr_e352_byte = uVar4;
    }
  }
  uVar3 = fuel_cut_flags;
  if ((uVar3 & 0x2000) == 0) {
    fuel_corr_e352 = (ushort)fuel_corr_e352_default << 8;
  }
  else {
    uVar3 = inj_seq_flags;
    if ((uVar3 & 0x80) == 0) {
      uVar4 = crank_rpm_axis;
      bVar5 = lib_interp1d_u8_equidistant(0xa8c,0x5ac2,uVar4);
      uVar6 = fuel_corr_e352;
      bVar1 = fuel_corr_e352_byte;
      uVar6 = lib_lerp_u16(uVar6,(ushort)bVar1 << 8,(ushort)bVar5 << 8);
      fuel_corr_e352 = uVar6;
    }
    else {
      bVar1 = fuel_corr_e352_byte;
      fuel_corr_e352 = (ushort)bVar1 << 8;
    }
  }
  return;
}



//////// ign_adv_offset_filter @ 12949a  size 52
// callers: 13866a

/* [low/b21] [low/ignition] filters E0CA (map 0x09E6) into E350 */

void ign_adv_offset_filter(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  bVar1 = ign_adv_offset_target;
  uVar3 = ign_adv_offset_filt;
  if (uVar3 >> 8 < (ushort)bVar1) {
    bVar1 = ign_adv_offset_rate_up;
  }
  else {
    bVar1 = ign_adv_offset_rate_dn;
  }
  uVar4 = ign_adv_offset_filt;
  bVar2 = ign_adv_offset_target;
  uVar4 = lib_lerp_u16(uVar4,(ushort)bVar2 << 8,(ushort)bVar1 << 8);
  ign_adv_offset_filt = uVar4;
  return;
}



//////// ign_transient_reset @ 1294ce  size 50
// callers: 128f6c 128f74

/* [med/b21] [med/ignition] resets soft-transition/anti-jerk state to neutral (E354=cal 0x273A,
   clear FD72.7/FD1E 8-11) */

void ign_transient_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xff7f;
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0xfeff;
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0xfdff;
  ign_adv_offset_target = 0;
  fuel_corr_e352 = (ushort)fuel_corr_e352_default << 8;
  ign_antijerk_corr_2 = ign_transient_neutral;
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0xfbff;
  ign_transient_hold_cnt = ign_transient_hold_init;
  uVar1 = DAT_00fd94;
  DAT_00fd94 = uVar1 & 0xffbf;
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0xf7ff;
  stub_ret_129640(ign_transient_neutral);
  return;
}



//////// ign_antijerk_integ_up @ 129500  size 142
// callers: 128f94

/* [med/b21] [med/ignition] up integrator E356 from MAP curve 0x0B08/0x0B11 vs E35A deadband 0x0B06
    */

void ign_antijerk_integ_up(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  short sVar3;
  
  sVar3 = ign_transient_delta;
  if (sVar3 < 0) {
    sVar3 = ign_transient_delta;
    sVar3 = -sVar3;
  }
  else {
    sVar3 = ign_transient_delta;
  }
  if ((short)(ushort)ign_antijerk_db_up < sVar3) {
    sVar3 = ign_transient_delta;
    if (sVar3 < 1) {
      uVar1 = sens_map;
      uVar1 = lib_interp1d_u8_equidistant(0xb11,0x5ac2,uVar1);
      ign_antijerk_gain_up = uVar1;
      sVar3 = ign_transient_delta;
      sVar3 = lib_mul_s16_u16_sat(uVar1,-(ushort)ign_antijerk_db_up - sVar3);
      ign_antijerk_integ_up_val = -sVar3;
    }
    else {
      uVar1 = sens_map;
      uVar1 = lib_interp1d_u8_equidistant(0xb08,0x5ac2,uVar1);
      ign_antijerk_gain_up = uVar1;
      sVar3 = ign_transient_delta;
      uVar2 = lib_mul_s16_u16_sat(uVar1,sVar3 - (ushort)ign_antijerk_db_up);
      ign_antijerk_integ_up_val = uVar2;
    }
  }
  else {
    ign_antijerk_gain_up = 0;
    ign_antijerk_integ_up_val = 0;
  }
  return;
}



//////// ign_antijerk_integ_down @ 12958e  size 178
// callers: 128f94

/* [med/b21] [med/ignition] down integrator E358 from MAP curve 0x0B1A/0x0B23 vs deadband 0x0B07 */

void ign_antijerk_integ_down(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  short sVar4;
  undefined2 uVar5;
  
  sVar4 = ign_transient_delta;
  if (sVar4 < 0) {
    sVar4 = ign_transient_delta;
    sVar4 = -sVar4;
  }
  else {
    sVar4 = ign_transient_delta;
  }
  if ((short)(ushort)ign_antijerk_db_dn < sVar4) {
    sVar4 = ign_transient_delta;
    if (sVar4 < 1) {
      uVar2 = ign_antijerk_corr_2;
      if (ign_transient_neutral < uVar2) {
        uVar1 = sens_map;
        bVar3 = lib_interp1d_u8_equidistant(0xb23,0x5ac2,uVar1);
        ign_antijerk_gain_dn = bVar3;
        uVar5 = ign_antijerk_integ_dn_val;
        sVar4 = ign_transient_delta;
        if (sVar4 < 0) {
          sVar4 = ign_transient_delta;
          sVar4 = -sVar4;
        }
        else {
          sVar4 = ign_transient_delta;
        }
        uVar5 = lib_sub_offset16_sat(uVar5,sVar4 * (ushort)bVar3);
        ign_antijerk_integ_dn_val = uVar5;
      }
    }
    else {
      uVar2 = ign_antijerk_corr_2;
      if (uVar2 < (ushort)ign_transient_clamp_hi) {
        uVar1 = sens_map;
        bVar3 = lib_interp1d_u8_equidistant(0xb1a,0x5ac2,uVar1);
        ign_antijerk_gain_dn = bVar3;
        sVar4 = ign_transient_delta;
        uVar5 = ign_antijerk_integ_dn_val;
        uVar5 = lib_add_s16_sat_pos(sVar4 * (ushort)bVar3,uVar5);
        ign_antijerk_integ_dn_val = uVar5;
      }
    }
  }
  else {
    ign_antijerk_gain_dn = 0;
  }
  return;
}



//////// stub_ret_129640 @ 129640  size 2
// callers: 128f94 1294ce

/* [high/b21] [high/ignition] empty RET; no-op E354 publish hook */

void stub_ret_129640(void)

{
  return;
}



//////// ign_run_state_reset @ 129642  size 82
// callers: 12c90c

/* [med/b21] [med/ignition] run-state entry reset of ignition/transient flags; optional coil disable
   if cal 0x353.0 */

byte ign_run_state_reset(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd22;
  DAT_00fd22 = uVar2 & 0xffdf;
  if ((immo_option_byte & 0x20) == 0) {
    uVar3 = PSW;
    uVar2 = DAT_00fd22;
    DAT_00fd22 = uVar2 & 0xfeff | ((uVar3 & 8) >> 3 ^ 1) << 8;
  }
  uVar2 = immo_status_word;
  immo_status_word = uVar2 & 0x7fff;
  uVar2 = flags_fd1e;
  flags_fd1e = uVar2 & 0xefff;
  crank_run_state = 0;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 | 0x400;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0xf7ff;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0xefff;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0xdfff;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0xbfff;
  uVar2 = DAT_00fd22;
  DAT_00fd22 = uVar2 & 0xfffe;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0x7fff;
  crank_start_timer = 0;
  uVar2 = flags_fd1e;
  flags_fd1e = uVar2 | 0x4000;
  bVar1 = out_enable_nibble;
  out_enable_nibble = bVar1 | 0xf0;
  if ((ign_fixed_adv_override_opt & 1) != 0) {
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xfdff;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 & 0xfdff;
    }
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xf7ff;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 & 0xfeff;
    }
  }
  return ign_fixed_adv_override_opt & 1;
}



//////// out_p85_enable_on @ 129694  size 22
// callers: 12c8a2

/* [med/b22] [med/out] drive aux output P8.5 high when cal 0x33f.5 set */

byte out_p85_enable_on(void)

{
  ushort uVar1;
  
  if ((cfg_opt_033f & 0x20) != 0) {
    uVar1 = DAT_00fd72;
    DAT_00fd72 = uVar1 & 0xfffd;
    uVar1 = out_diag_state_b;
    out_diag_state_b = uVar1 | 0x20;
    uVar1 = out_diag_state_b;
    if ((uVar1 & 0x10) == 0) {
      uVar1 = P8;
      P8 = uVar1 | 0x20;
    }
  }
  return cfg_opt_033f & 0x20;
}



//////// crank_run_reinit @ 1296aa  size 26
// callers: 12c7c0

/* [med/b22] [med/crank_isr] re-init run state after restart: arm FD1E.14, exit fuel cut, clear
   substate */

void crank_run_reinit(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 | 0x4000;
  fuel_cut_exit();
  fuel_cut_substate_clear();
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0x7fff;
  crank_run_inhibit_code();
  crank_e00c_flag = crank_e00c_init;
  return;
}



//////// crank_run_reinit_outputs @ 1296c4  size 22
// callers: 12c9d6

/* [med/b22] [med/crank_isr] reset-list variant of crank_run_reinit, forces output nibble F730=0xf0
    */

void crank_run_reinit_outputs(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = flags_fd1e;
  flags_fd1e = uVar2 | 0x4000;
  fuel_cut_exit();
  fuel_cut_substate_clear();
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0xff7f;
  bVar1 = out_enable_nibble;
  out_enable_nibble = bVar1 | 0xf0;
  return;
}



//////// nvm_fdd2_clear_variant @ 1296da  size 34
// callers: 1382c8 137f18

/* [med/b22] [med/nvm] mode-dependent clear of FDD2.6/.7/.8/.9 on NVM restore/init */

void nvm_fdd2_clear_variant(short param_1)

{
  ushort uVar1;
  
  if (((param_1 == 0) || (param_1 == 5)) || (param_1 == 1)) {
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xffbf;
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 | 0x80;
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xfeff;
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xfdff;
    return;
  }
  if (param_1 == 3) {
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 | 0x80;
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xfeff;
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xfdff;
  }
  return;
}



//////// engine_run_gate @ 1296fc  size 774
// callers: 138780

/* [high/immo_full] crank/run state machine (e35c): advances to run and sets fuel-pump latch
   immo_status_word.0x8000 only when immo disabled OR authorized */

byte engine_run_gate(void)

{
  ushort uVar1;
  short sVar2;
  undefined1 uVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  bool bVar7;
  char cVar8;
  byte bVar9;
  
  if ((((immo_option_byte & 0x20) == 0) || (cVar8 = immo_alt_is_authorized(), cVar8 == '\0')) &&
     (((immo_option_byte & 0x20) != 0 || (cVar8 = immo_is_passed(), cVar8 == '\0')))) {
    bVar7 = false;
  }
  else {
    bVar7 = true;
  }
  uVar1 = PSW;
  uVar1 = (uVar1 & 8) >> 3 ^ 1;
  if ((immo_option_byte & 0x20) == 0) {
    uVar5 = DAT_00fd22;
    if ((uVar5 & 0x20) == 0) {
      if (bVar7) {
        crank_init();
        uVar5 = fuel_cut_flags;
        if ((uVar5 & 0x4000) != 0) {
          sVar2 = crank_run_state;
          if (sVar2 == 0x30) {
            uVar5 = ff_capture_flags;
            ff_capture_flags = uVar5 | 0x40;
            uVar5 = flags_fd16;
            if ((uVar5 & 0x10) == 0) {
              bVar9 = out_enable_nibble;
              out_enable_nibble = bVar9 | 0xf0;
            }
          }
          crank_run_state = 0x20;
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 & 0xfbff;
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 | 0x800;
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 & 0xefff;
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 & 0xdfff;
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 & 0xbfff;
          crank_run_rearm();
        }
        crank_timers_disable();
        uVar5 = DAT_00fd22;
        if (((uVar5 & 0x100) == 0) && (uVar1 != 0)) {
          sVar2 = eep_active_data_ptr;
          sVar4 = eep_active_data_ptr_hi;
          if (sVar2 != 0 || sVar4 != 0) {
            os_wrap_12204a();
            pwr_main_relay_selftest();
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            uVar3 = immo_timeout;
            eep_write_word(uVar3,1);
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            uVar3 = immo_timeout;
            eep_write_word(uVar3,3);
            immo_set_learn_pending();
          }
        }
      }
    }
    else if (!bVar7) {
      crank_init();
    }
    uVar6 = PSW;
    uVar5 = DAT_00fd22;
    DAT_00fd22 = uVar5 & 0xffdf | ((uVar6 & 8) >> 3 ^ 1) << 5;
    uVar5 = DAT_00fd22;
    DAT_00fd22 = uVar5 & 0xfeff | uVar1 << 8;
  }
  if (((immo_option_byte & 0x20) != 0) || (!bVar7)) {
    uVar1 = DAT_00fd36;
    if ((uVar1 & 0x200) != 0) {
      crank_stop();
    }
    uVar1 = immo_status_word;
    if ((((uVar1 & 0x8000) == 0) && (uVar1 = sync_status, (uVar1 & 0x100) != 0)) &&
       (uVar1 = eng_throttle_flags, (uVar1 & 0x80) != 0)) {
      uVar1 = immo_status_word;
      immo_status_word = uVar1 | 0x8000;
      os_wrap_128eac();
    }
    uVar1 = sync_status;
    uVar1 = (uVar1 & 0x80) >> 7;
    uVar5 = fuel_cut_flags;
    if ((uVar5 & 0x4000) == 0) {
      uVar5 = sync_status;
      if ((uVar5 & 0x100) != 0) {
        crank_run_state = 0x10;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xfbff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xf7ff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 | 0x1000;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xdfff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 | 0x4000;
      }
    }
    else if (uVar1 == 0) {
      sVar2 = crank_run_state;
      if ((sVar2 == 0x10) && (bVar9 = eng_speed_rpm32, crank_run_confirm_rpm < bVar9)) {
        crank_run_state = 0x30;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xfbff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xf7ff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xefff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 | 0x2000;
      }
    }
    else {
      sVar2 = crank_run_state;
      if (sVar2 == 0x10) {
        cVar8 = crank_state_flag;
        if (cVar8 == '\0') {
          uVar5 = flags_fd1e;
          flags_fd1e = uVar5 | 0x2000;
        }
      }
      else {
        sVar2 = crank_run_state;
        if ((sVar2 == 0x30) && (cVar8 = crank_state_flag, cVar8 == '\0')) {
          uVar5 = eng_throttle_flags;
          if (((uVar5 & 0x80) == 0) || (uVar5 = DAT_00fd22, (uVar5 & 0x400) != 0)) {
            uVar5 = ff_capture_flags;
            ff_capture_flags = uVar5 | 0x80;
          }
          else {
            uVar5 = ff_capture_flags;
            ff_capture_flags = uVar5 | 0x100;
          }
          crank_state_flag = crank_state_flag_init;
        }
      }
      crank_run_state = 0x20;
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 & 0xfbff;
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 | 0x800;
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 & 0xefff;
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 & 0xdfff;
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 & 0xbfff;
      crank_run_rearm();
    }
    uVar5 = flags_fd16;
    if ((uVar5 & 0x10) == 0) {
      sVar2 = crank_run_state;
      if (sVar2 == 0x30) {
        uVar5 = ssc_state_flags;
        if ((uVar5 & 0x200) == 0) {
          bVar9 = out_enable_nibble;
          out_enable_nibble = bVar9 & 0xf;
        }
      }
      else {
        uVar5 = ssc_state_flags;
        if ((uVar5 & 0x200) != 0) {
          bVar9 = out_enable_nibble;
          out_enable_nibble = bVar9 | 0xf0;
        }
      }
    }
    else {
      uVar5 = ssc_state_flags;
      if ((uVar5 & 0x200) == 0) {
        bVar9 = out_enable_nibble;
        out_enable_nibble = bVar9 & 0xf;
      }
    }
    sVar2 = crank_run_state;
    if (sVar2 == 0) {
      uVar5 = boot_mode_bits;
      if ((uVar5 & 0x400) == 0) {
        crank_restart_permit();
      }
      else {
        uVar5 = DAT_00fd22;
        DAT_00fd22 = uVar5 & 0xfffe;
      }
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 & 0x7fff;
      crank_start_timer = 0;
    }
    else if (sVar2 == 0x10) {
      uVar5 = ff_capture_flags;
      ff_capture_flags = uVar5 & 0xffbf;
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 | 0x8000;
      crank_start_timer = crank_state_timer_init;
      uVar5 = DAT_00fd28;
      if ((uVar5 & 0x100) != 0) {
        uVar5 = DAT_00fd22;
        DAT_00fd22 = uVar5 & 0xfffe;
      }
      bVar9 = eng_speed_rpm32;
      if (crank_run_rpm_thr <= bVar9) {
        uVar5 = ff_capture_flags;
        ff_capture_flags = uVar5 & 0xfeff;
        uVar5 = ff_capture_flags;
        ff_capture_flags = uVar5 & 0xff7f;
        uVar5 = flags_fd1e;
        flags_fd1e = uVar5 & 0xdfff;
        uVar5 = DAT_00fd22;
        DAT_00fd22 = uVar5 & 0xfbff;
      }
    }
    else if (sVar2 == 0x30) {
      uVar5 = DAT_00fd28;
      if ((uVar5 & 0x100) != 0) {
        uVar5 = DAT_00fd22;
        DAT_00fd22 = uVar5 & 0xfffe;
      }
      bVar9 = eng_speed_rpm32;
      if (bVar9 < crank_run_rpm_thr) {
        uVar5 = eng_throttle_flags;
        if ((uVar5 & 0x80) == 0) {
          uVar5 = DAT_00fd22;
          DAT_00fd22 = uVar5 | 0x400;
        }
      }
      else {
        uVar5 = ff_capture_flags;
        ff_capture_flags = uVar5 & 0xfeff;
        uVar5 = ff_capture_flags;
        ff_capture_flags = uVar5 & 0xff7f;
        uVar5 = flags_fd1e;
        flags_fd1e = uVar5 & 0xdfff;
        uVar5 = DAT_00fd22;
        DAT_00fd22 = uVar5 & 0xfbff;
      }
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 | 0x8000;
      crank_start_timer = crank_state_timer_init;
    }
    else if (sVar2 == 0x20) {
      crank_restart_permit();
    }
    uVar5 = DAT_00fd36;
    if (((uVar5 & 0x200) == 0) && ((uVar1 != 0 || (uVar1 = DAT_00fd36, (uVar1 & 0x400) != 0)))) {
      crank_init();
    }
  }
  if (bVar7) {
    uVar1 = DAT_00fd36;
    uVar5 = DAT_00fd36;
    DAT_00fd36 = uVar5 & 0xfbff | ((uVar1 & 0x200) >> 9) << 10;
  }
  else {
    uVar1 = DAT_00fd36;
    if (((uVar1 & 0x200) == 0) || (uVar1 = sync_status, (uVar1 & 0x80) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar5 = PSW;
    uVar1 = DAT_00fd36;
    DAT_00fd36 = uVar1 & 0xfbff | ((uVar5 & 0x40) >> 6) << 10;
  }
  if ((immo_option_byte & 0x20) == 0) {
    uVar1 = eng_throttle_flags;
    if (((uVar1 & 0x80) != 0) && (bVar7)) {
      uVar1 = ff_capture_flags;
      ff_capture_flags = uVar1 | 0x200;
    }
    uVar1 = flags_fd16;
    if ((uVar1 & 0x8000) != 0) {
      uVar1 = ff_capture_flags;
      ff_capture_flags = uVar1 & 0xfdff;
    }
  }
  bVar9 = ign_fixed_adv_override_opt & 1;
  if ((ign_fixed_adv_override_opt & 1) != 0) {
    uVar1 = boot_mode_bits;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = DAT_00fd22;
      DAT_00fd22 = uVar1 & 0xffef;
    }
    else {
      uVar1 = DAT_00fd22;
      DAT_00fd22 = uVar1 | 0x10;
    }
    bVar9 = ign_fixed_adv_override_opt & 4;
    if ((ign_fixed_adv_override_opt & 4) != 0) {
      uVar1 = sync_status;
      if ((uVar1 & 0x1000) != 0) {
        uVar1 = DAT_00fd22;
        DAT_00fd22 = uVar1 | 0x80;
      }
      uVar1 = DAT_00fd22;
      if ((uVar1 & 0x80) != 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 | 0x800;
        uVar1 = out_diag_state_a;
        if ((uVar1 & 0x400) == 0) {
          uVar1 = out_driver_image;
          out_driver_image = uVar1 | 0x100;
        }
      }
      uVar1 = DAT_00fd22;
      if ((uVar1 & 0x10) != 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 | 0x200;
        uVar1 = out_diag_state_a;
        if ((uVar1 & 0x100) == 0) {
          uVar1 = out_driver_image;
          out_driver_image = uVar1 | 0x200;
        }
      }
    }
  }
  return bVar9;
}



//////// ign_firstsync_crank_adv_latch @ 129a02  size 36
// callers: 13866a

/* [med/b22] [med/ignition] latch crank advance E00B at first sync, set FD1E.12, copy cyl index */

void ign_firstsync_crank_adv_latch(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = sync_status;
  if ((uVar1 & 0x800) != 0) {
    uVar2 = sens_coolant;
    uVar2 = lib_interp1d_u8_equidistant(0xb31,0x5ac2,uVar2);
    ign_firstsync_crank_timer = uVar2;
  }
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 | 0x1000;
  uVar2 = crank_cyl_seg;
  ign_cyl_idx = uVar2;
  return;
}



//////// fuel_cut_logic @ 129a26  size 804
// callers: 138802

/* [high/fuel] crank exit, overrun cut FD20.0, rev limiter FD20.7, flood clear FD20.8, full-load
   FD20.9 */

void fuel_cut_logic(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  bool bVar6;
  char cVar7;
  undefined1 uVar8;
  ushort uVar9;
  undefined1 unaff_RL6;
  undefined1 unaff_RL7;
  ushort unaff_r9;
  undefined1 local_a;
  
  crank_run_inhibit_code();
  uVar9 = flags_fd1e;
  if (((uVar9 & 0x4000) != 0) &&
     (((uVar9 = flags_fd1e, (uVar9 & 0x1000) != 0 &&
       (cVar7 = ign_firstsync_crank_timer, cVar7 == '\0')) ||
      (bVar1 = eng_speed_rpm32, fuel_crank_exit_rpm32 < bVar1)))) {
    uVar9 = flags_fd1e;
    flags_fd1e = uVar9 & 0xbfff;
    uVar8 = sens_coolant;
    uVar8 = lib_interp1d_u8_equidistant(0xb3b,0x5ac2,uVar8);
    fuel_cut_inhibit_timer = uVar8;
    fuel_fullload_crank_inhibit = fuel_fullload_crank_inhibit_init;
  }
  uVar9 = flags_fd1e;
  if ((uVar9 & 0x8000) == 0) {
    uVar9 = eng_throttle_flags;
    if (((uVar9 & 0x20) == 0) && (uVar9 = fuel_enrich_flags, (uVar9 & 0x20) != 0)) {
      uVar9 = DAT_00fd22;
      DAT_00fd22 = uVar9 | 2;
    }
    cVar7 = fuel_cut_closed_throttle(0);
    if ((cVar7 != '\0') && (cVar7 = fuel_cut_inhibit_timer, cVar7 == '\0')) {
      uVar9 = DAT_00fd90;
      if (((uVar9 & 0x80) != 0) || (uVar9 = DAT_00fd90, (uVar9 & 0x1000) != 0)) {
        bVar1 = idle_target_rpm32;
        bVar2 = eng_speed_rpm32;
        if ((ushort)bVar2 <= (ushort)bVar1 + (ushort)fuel_cut_min_rpm32_margin) goto LAB_129c2a;
      }
      uVar9 = fuel_film_flags;
      if ((((uVar9 & 0x10) != 0) && (uVar9 = DAT_00fd24, (uVar9 & 0x1000) == 0)) &&
         (uVar9 = DAT_00fd24, (uVar9 & 0x800) == 0)) {
        cVar7 = fuel_cut_gear_invalid();
        if (cVar7 == '\0') {
          bVar1 = vss_nv_ratio;
          if ((bVar1 < fuel_cut_vss_ratio_max) && (fuel_cut_vss_ratio_min < bVar1)) {
            bVar6 = false;
            unaff_r9 = unaff_r9 & 0xfffd | 1;
            local_a = fuel_cut_entry_rpm32_gear_alt;
            unaff_RL6 = fuel_cut_min_clt_gear;
            unaff_RL7 = fuel_cut_entry_rpm32_gear;
          }
          else {
            bVar6 = true;
          }
        }
        else {
          unaff_r9 = 0;
          bVar6 = false;
          uVar9 = eng_throttle_flags;
          if (((uVar9 & 0x8000) == 0) || (bVar1 = ac_torque, bVar1 < fuel_cut_ac_torque_thr)) {
            local_a = fuel_cut_entry_rpm32_alt;
          }
          else {
            local_a = fuel_cut_entry_rpm32_alt_ac;
          }
          unaff_RL6 = fuel_cut_min_clt;
          unaff_RL7 = fuel_cut_entry_rpm32;
        }
        if ((!bVar6) && (cVar7 = fuel_cut_entry_check(unaff_RL6,local_a,unaff_RL7), cVar7 != '\0'))
        {
          uVar9 = flags_fd1e;
          flags_fd1e = uVar9 | 0x8000;
          uVar9 = DAT_00fd22;
          DAT_00fd22 = uVar9 & 0xfffb | (unaff_r9 & 1) << 2;
        }
      }
    }
  }
  else {
    cVar7 = fuel_cut_gear_invalid();
    if (((cVar7 == '\0') && (uVar9 = DAT_00fd22, (uVar9 & 4) == 0)) ||
       (uVar9 = DAT_00fd24, (uVar9 & 0x1000) != 0)) {
      fuel_cut_exit();
    }
    else {
      cVar7 = fuel_cut_closed_throttle(1);
      if (cVar7 == '\0') {
        uVar9 = fuel_cut_flags;
        if ((uVar9 & 1) != 0) {
          uVar9 = fuel_cut_flags;
          fuel_cut_flags = uVar9 | 0x20;
          uVar9 = fuel_cut_flags;
          fuel_cut_flags = uVar9 | 0x40;
        }
        fuel_cut_exit();
      }
      else {
        uVar9 = eng_throttle_flags;
        if (((uVar9 & 0x8000) == 0) || (bVar1 = ac_torque, bVar1 < fuel_cut_ac_torque_thr)) {
          bVar1 = fuel_cut_exit_rpm32;
        }
        else {
          bVar1 = fuel_cut_exit_rpm32_ac;
        }
        bVar2 = idle_target_rpm32;
        bVar3 = eng_speed_rpm32;
        if ((((ushort)bVar2 + (ushort)bVar1 < (ushort)bVar3) ||
            (cVar7 = crank_accel, (short)cVar7 <= (short)(ushort)fuel_cut_exit_e16c_thr)) &&
           ((uVar9 = DAT_00fd24, (uVar9 & 0x1000) == 0 && (uVar9 = DAT_00fd24, (uVar9 & 0x800) == 0)
            ))) {
          uVar9 = DAT_00fd22;
          if ((uVar9 & 4) == 0) {
            uVar9 = eng_throttle_flags;
            if (((uVar9 & 0x8000) == 0) || (bVar1 = ac_torque, bVar1 < fuel_cut_ac_torque_thr)) {
              uVar9 = (ushort)fuel_cut_hold_rpm32;
            }
            else {
              uVar9 = (ushort)fuel_cut_hold_rpm32_ac;
            }
          }
          else {
            uVar9 = (ushort)fuel_cut_hold_rpm32_alt;
          }
          bVar1 = idle_target_rpm32;
          bVar2 = eng_speed_rpm32;
          if (bVar1 + uVar9 < (ushort)bVar2) {
            uVar9 = DAT_00fd22;
            if ((uVar9 & 8) == 0) {
              bVar1 = sens_map;
              if (bVar1 < fuel_cut_map_max) {
                uVar9 = DAT_00fd22;
                DAT_00fd22 = uVar9 | 8;
                uVar9 = DAT_00fd90;
                if (((uVar9 & 0x1000) == 0) && (uVar9 = DAT_00fd90, (uVar9 & 0x80) == 0)) {
                  fuel_cut_entry_delay = fuel_cut_entry_delay;
                }
                else {
                  fuel_cut_entry_delay = fuel_cut_entry_delay_alt;
                }
              }
            }
            else {
              uVar9 = fuel_cut_flags;
              if (((uVar9 & 1) == 0) && (cVar7 = fuel_cut_entry_delay, cVar7 == '\0')) {
                uVar9 = fuel_cut_flags;
                fuel_cut_flags = uVar9 | 1;
                uVar9 = DAT_00fd22;
                DAT_00fd22 = uVar9 & 0xfffd;
              }
            }
          }
          else {
            uVar9 = fuel_cut_flags;
            if ((uVar9 & 1) != 0) {
              uVar9 = fuel_cut_flags;
              fuel_cut_flags = uVar9 | 0x10;
              uVar9 = fuel_cut_flags;
              fuel_cut_flags = uVar9 | 8;
            }
            fuel_cut_exit();
          }
        }
        else {
          uVar9 = fuel_cut_flags;
          if ((uVar9 & 1) != 0) {
            uVar9 = fuel_cut_flags;
            fuel_cut_flags = uVar9 | 4;
            uVar9 = fuel_cut_flags;
            fuel_cut_flags = uVar9 | 2;
          }
          fuel_cut_exit();
        }
      }
    }
  }
LAB_129c2a:
  uVar9 = flags_fd1e;
  if ((uVar9 & 0x8000) == 0) {
    fuel_cut_state = 0;
  }
  else {
    uVar9 = DAT_00fd22;
    if ((uVar9 & 8) == 0) {
      fuel_cut_state = 0x10;
    }
    else {
      uVar9 = fuel_cut_flags;
      if ((uVar9 & 1) == 0) {
        fuel_cut_state = 0x20;
      }
      else {
        fuel_cut_state = 0x30;
      }
    }
  }
  uVar9 = fuel_cut_flags;
  if (((uVar9 & 0x400) == 0) && (uVar9 = fuel_cut_flags, (uVar9 & 0x800) == 0)) {
    bVar1 = sens_coolant;
    if ((fuel_coldstart_clt_thr < bVar1) && (cVar7 = fuel_coldstart_timer, cVar7 == '\0')) {
      uVar9 = lib_axis_clip_flags;
      lib_axis_clip_flags = uVar9 | 0x8000;
      uVar9 = DAT_00fd22;
      DAT_00fd22 = uVar9 | 0x40;
    }
  }
  else {
    uVar9 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar9 & 0x7fff;
    uVar9 = DAT_00fd22;
    DAT_00fd22 = uVar9 & 0xffbf;
    uVar8 = sens_coolant_at_start;
    uVar8 = lib_interp1d_u8_equidistant(0xb5c,0x5ac2,uVar8);
    fuel_coldstart_timer = uVar8;
  }
  uVar9 = DAT_00fd22;
  if ((uVar9 & 0x40) == 0) {
    uVar9 = fuel_revlim;
  }
  else {
    bVar1 = vss_nv_ratio;
    if (bVar1 < fuel_revlim_vss_thr) {
      uVar9 = fuel_revlim_b;
    }
    else {
      uVar9 = fuel_revlim_c;
    }
  }
  uVar4 = DAT_00fd50;
  if ((uVar4 & 1) == 0) {
    uVar4 = fuel_cut_flags;
    if ((uVar4 & 0x80) == 0) {
      uVar4 = crank_rpm;
      if (uVar9 < uVar4) {
        uVar4 = fuel_cut_flags;
        fuel_cut_flags = uVar4 | 0x80;
      }
    }
    else {
      uVar4 = crank_rpm;
      uVar5 = crank_rpm;
      if (uVar9 - fuel_revlim_hyst != uVar5 && uVar4 <= uVar9 - fuel_revlim_hyst) {
        uVar4 = fuel_cut_flags;
        fuel_cut_flags = uVar4 & 0xff7f;
      }
    }
  }
  else {
    uVar4 = crank_rpm;
    if (fuel_revlim_alt < uVar4) {
      uVar4 = fuel_cut_flags;
      fuel_cut_flags = uVar4 | 0x80;
    }
    else {
      uVar4 = crank_rpm;
      uVar5 = crank_rpm;
      if (fuel_revlim_alt - fuel_revlim_hyst != uVar5 && uVar4 <= fuel_revlim_alt - fuel_revlim_hyst
         ) {
        uVar4 = fuel_cut_flags;
        fuel_cut_flags = uVar4 & 0xff7f;
      }
    }
  }
  uVar4 = crank_rpm;
  if (uVar9 - fuel_revlim_warn < uVar4) {
    uVar9 = DAT_00fd22;
    DAT_00fd22 = uVar9 | 0x200;
  }
  else {
    uVar9 = DAT_00fd22;
    DAT_00fd22 = uVar9 & 0xfdff;
  }
  uVar9 = DAT_00fd90;
  if ((uVar9 & 0x1000) == 0) {
    uVar9 = flags_fd1e;
    if ((((uVar9 & 0x4000) == 0) || (bVar1 = sens_coolant, fuel_flood_clt_thr <= bVar1)) ||
       (uVar9 = eng_throttle_flags, (uVar9 & 0x40) == 0)) {
      uVar9 = fuel_cut_flags;
      fuel_cut_flags = uVar9 & 0xfeff;
    }
    else {
      uVar9 = fuel_cut_flags;
      fuel_cut_flags = uVar9 | 0x100;
    }
  }
  else {
    uVar9 = fuel_cut_flags;
    fuel_cut_flags = uVar9 & 0xfeff;
  }
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 0x200) == 0) {
    cVar7 = fuel_fullload_detect(fuel_fullload_hyst);
    if (cVar7 != '\0') {
      uVar9 = fuel_cut_flags;
      fuel_cut_flags = uVar9 | 0x200;
    }
  }
  else {
    cVar7 = fuel_fullload_detect(0);
    if (cVar7 == '\0') {
      uVar9 = fuel_cut_flags;
      fuel_cut_flags = uVar9 & 0xfdff;
    }
  }
  return;
}



//////// out_p85_disable_logic @ 129d4a  size 56
// callers: 1388cc

/* [med/b22] [med/out] drive aux output P8.5 low near rev limit (FD22.9)/E00C; counterpart of
   out_p85_enable_on */

ushort out_p85_disable_logic(void)

{
  byte bVar1;
  ushort uVar2;
  ushort in_r4;
  
  uVar2 = DAT_00fd38;
  if ((uVar2 & 0x20) == 0) {
    in_r4 = cfg_opt_033f & 0x20;
    if ((cfg_opt_033f & 0x20) == 0) {
      uVar2 = DAT_00fd72;
      DAT_00fd72 = uVar2 & 0xfffd;
    }
    else {
      uVar2 = eng_throttle_flags;
      if ((uVar2 & 0x80) != 0) {
        bVar1 = crank_e00c_flag;
        if ((bVar1 != 0) || (uVar2 = DAT_00fd22, in_r4 = 0, (uVar2 & 0x200) != 0)) {
          uVar2 = DAT_00fd72;
          DAT_00fd72 = uVar2 | 2;
          uVar2 = out_diag_state_b;
          out_diag_state_b = uVar2 & 0xffdf;
          uVar2 = out_diag_state_b;
          if ((uVar2 & 0x10) == 0) {
            uVar2 = P8;
            P8 = uVar2 & 0xffdf;
            return (ushort)bVar1;
          }
          return (ushort)bVar1;
        }
      }
      uVar2 = DAT_00fd72;
      DAT_00fd72 = uVar2 & 0xfffd;
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 | 0x20;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 0x10) == 0) {
        uVar2 = P8;
        P8 = uVar2 | 0x20;
        return in_r4;
      }
    }
  }
  return in_r4;
}



//////// crank_run_rearm @ 129d82  size 28
// callers: 1296fc

/* [med/b22] [med/crank_isr] on run-confirmed: clear immo/FD1E bits and re-run module reset list */

void crank_run_rearm(void)

{
  ushort uVar1;
  
  uVar1 = immo_status_word;
  immo_status_word = uVar1 & 0x7fff;
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0xefff;
  out_ign_knock_off();
  uVar1 = eng_throttle_flags;
  if ((char)((uVar1 & 0x80) >> 7) == '\x01') {
    os_wrap_128ada_1377ac();
  }
  init_modules_list2();
  return;
}



//////// fuel_cut_gear_invalid @ 129d9e  size 34
// callers: 129a26

/* [med/b22] [med/fuel] returns 1 when gear not plausible (vss_nv_ratio out of band or FD90.7) */

undefined1 fuel_cut_gear_invalid(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  bVar1 = vss_nv_ratio;
  if (((fuel_cut_vss_ratio_max < bVar1) || (bVar1 = vss_nv_ratio, bVar1 < fuel_cut_vss_ratio_min))
     || (uVar2 = DAT_00fd90, (uVar2 & 0x80) != 0)) {
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}



//////// fuel_cut_closed_throttle @ 129dc0  size 108
// callers: 129a26

/* [med/fuel] closed-throttle / low-MAP test for overrun cut */

ushort fuel_cut_closed_throttle(short param_1)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  byte bVar5;
  ushort unaff_r6;
  
  bVar5 = load_baro_inv;
  bVar5 = (byte)((0xff - (ushort)bVar5) * (ushort)fuel_cut_map_frac >> 8);
  if (param_1 != 0) {
    if (param_1 == 1) {
      uVar4 = DAT_00fd90;
      if ((uVar4 & 0x1000) == 0) {
        uVar4 = eng_throttle_flags;
        unaff_r6 = (uVar4 & 0x20) >> 5;
      }
      else {
        bVar1 = sens_map;
        unaff_r6 = (ushort)((ushort)bVar1 <= (ushort)bVar5 + (ushort)fuel_cut_map_hold_offset);
      }
    }
    else {
      sVar3 = err_bad_param_cnt;
      err_bad_param_cnt = sVar3 + 1;
    }
    goto LAB_129e24;
  }
  uVar4 = eng_throttle_flags;
  if ((uVar4 & 0x20) == 0) {
    uVar4 = DAT_00fd90;
    if ((uVar4 & 0x1000) != 0) {
      bVar1 = sens_map;
      bVar2 = sens_map;
      if (bVar5 != bVar2 && bVar1 <= bVar5) goto LAB_129df4;
    }
    unaff_r6 = 0;
  }
  else {
LAB_129df4:
    unaff_r6 = 1;
  }
LAB_129e24:
  return unaff_r6 & 0xff;
}



//////// fuel_cut_entry_check @ 129e2c  size 56
// callers: 129a26

/* [med/fuel] coolant and RPM-above-idle entry test */

ushort fuel_cut_entry_check(ushort param_1,ushort param_2,ushort param_3)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = sens_coolant;
  if ((byte)param_1 < bVar1) {
    uVar2 = DAT_00fd22;
    if ((uVar2 & 2) == 0) {
LAB_129e4a:
      bVar1 = idle_target_rpm32;
      param_1 = (ushort)bVar1 + (param_3 & 0xff);
      bVar1 = eng_speed_rpm32;
      if (bVar1 <= param_1) goto LAB_129e60;
    }
    else {
      bVar1 = idle_target_rpm32;
      param_1 = (ushort)bVar1 + (param_2 & 0xff);
      bVar1 = eng_speed_rpm32;
      if (bVar1 <= param_1) goto LAB_129e4a;
    }
    param_1 = CONCAT11((char)(param_1 >> 8),1);
  }
  else {
LAB_129e60:
    param_1 = param_1 & 0xff00;
  }
  return param_1;
}



//////// fuel_cut_exit @ 129e64  size 14
// callers: 129a26 1296aa 1296c4

/* [high/fuel] leave overrun cut */

void fuel_cut_exit(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0x7fff;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xfff7;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xfffe;
  fuel_cut_state = 0;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xfffb;
  return;
}



//////// fuel_cut_substate_clear @ 129e72  size 18
// callers: 1296aa 1296c4

/* [high/b22] [high/fuel] clear fuel-cut substep bits in FD20/FD22 */

void fuel_cut_substate_clear(void)

{
  ushort uVar1;
  
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xfffd;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xfffb;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xfff7;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xffef;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xffdf;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xffbf;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xfffb;
  return;
}



//////// fuel_fullload_detect @ 129e84  size 218
// callers: 129a26

/* [med/fuel] full-load threshold E0CE (curves 0x0B7A/0x0B8E/0x0B66) vs E164 */

ushort fuel_fullload_detect(byte param_1)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  undefined1 uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar5 = DAT_00fd90;
  if ((uVar5 & 0x200) == 0) {
    uVar4 = knk_retard_adapt_max;
  }
  else {
    uVar4 = knk_fallback_retard;
  }
  cVar3 = ign_iat_corr;
  cVar3 = lib_sub_s8_offset_sat((short)cVar3,uVar4);
  lib_axis_save_x();
  uVar5 = lib_interp1d_u8(0xb66);
  sVar6 = (((short)(cVar3 * 6 & 8U) >> 3) + (cVar3 * 6 >> 4)) * (uVar5 & 0xff);
  if (sVar6 < 0x80) {
    if (sVar6 < -0x80) {
      sVar6 = -0x80;
    }
  }
  else {
    sVar6 = 0x7f;
  }
  uVar5 = DAT_00fd50;
  if ((uVar5 & 1) == 0) {
    uVar4 = lib_interp1d_u8(0xb7a);
    uVar5 = lib_add_u8_s8_sat(uVar4,(short)(char)sVar6);
    fuel_fullload_thresh = (char)uVar5;
  }
  else {
    uVar4 = lib_interp1d_u8(0xb8e);
    uVar5 = lib_add_u8_s8_sat(uVar4,(short)(char)sVar6);
    fuel_fullload_thresh = (char)uVar5;
  }
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x40) == 0) {
    bVar1 = fuel_fullload_thresh;
    uVar5 = (ushort)bVar1 + (ushort)param_1;
    bVar1 = load_map_pred;
    if (bVar1 <= uVar5) goto LAB_129f50;
  }
  cVar3 = fuel_fullload_crank_inhibit;
  uVar2 = uVar5 >> 8;
  uVar5 = uVar5 & 0xff00;
  if (cVar3 != '\0') {
    bVar1 = eng_speed_rpm32;
    uVar5 = CONCAT11((char)uVar2,bVar1);
    if (bVar1 < fuel_fullload_min_rpm) goto LAB_129f50;
  }
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x20) == 0) {
    return CONCAT11((char)(uVar5 >> 8),1);
  }
LAB_129f50:
  return uVar5 & 0xff00;
}



//////// crank_restart_permit @ 129f5e  size 32
// callers: 1296fc

/* [med/b22] [med/crank_isr] set FD22.0 hot-restart permit when coolant in band and throttle closed
    */

void crank_restart_permit(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = sens_coolant;
  if ((((crank_restart_clt_lo < bVar1) && (bVar1 < crank_restart_clt_hi)) &&
      (uVar2 = DAT_00fd90, (uVar2 & 0x800) == 0)) &&
     (uVar2 = eng_throttle_flags, (uVar2 & 0x20) != 0)) {
    uVar2 = DAT_00fd22;
    DAT_00fd22 = uVar2 | 1;
    return;
  }
  uVar2 = DAT_00fd22;
  DAT_00fd22 = uVar2 & 0xfffe;
  return;
}



//////// crank_run_inhibit_code @ 129f7e  size 74
// callers: 129a26 1296aa

/* [med/b22] [med/crank_isr] write engine-enable reason code E0CF (0x33 block / 0xf0 immo / 0xcc
   run) */

void crank_run_inhibit_code(void)

{
  char cVar1;
  
  cVar1 = immo_auth_complete_query();
  if (cVar1 != '\0') {
    crank_run_inhibit_code = 0x33;
    return;
  }
  if ((((immo_option_byte & 0x20) == 0) || (cVar1 = immo_alt_is_authorized(), cVar1 == '\0')) &&
     (((immo_option_byte & 0x20) != 0 || (cVar1 = immo_is_passed(), cVar1 == '\0')))) {
    crank_run_inhibit_code = 0xf0;
    return;
  }
  crank_run_inhibit_code = 0xcc;
  return;
}



//////// dtc_clear_adapt_on_fault @ 129fc8  size 152
// callers: 1382c8 12cab4

/* [high/g_prog12] clears adaptive block 0xE651 entries for faults set in 0xFDDA, via parallel
   tables 0x1120F6/0x112132/0x11216E */

void dtc_clear_adapt_on_fault(short param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  if (param_1 == 2) {
    for (uVar3 = 0; uVar3 < 0x3c; uVar3 = uVar3 + 1) {
      if ((*(byte *)((uint3)uVar3 + 0x1120f6) != 0xff) &&
         (((&diag_fault_flags)[*(byte *)((uint3)uVar3 + 0x112132)] &
          *(ushort *)((uint3)(uVar3 << 1) + 0x11216e)) != 0)) {
        (&dtc2_fault_counter)[(ushort)*(byte *)((uint3)uVar3 + 0x1120f6)] = 0;
      }
    }
  }
  else {
    for (uVar3 = 0; uVar3 < 0x2e; uVar3 = uVar3 + 1) {
      (&dtc2_fault_counter)[uVar3] = 0;
    }
  }
  uVar2 = DAT_00fde2;
  uVar1 = DAT_00fde0;
  for (uVar3 = 0; uVar3 < 5; uVar3 = uVar3 + 1) {
    *(undefined2 *)((int3)&diag_fault_flags + (uint3)(uVar3 << 1)) = 0;
  }
  if ((param_1 == 0) || (param_1 == 5)) {
    uVar3 = ff_capture_flags;
    ff_capture_flags = uVar3 & 0xf7ff;
    uVar3 = status_fd7a;
    status_fd7a = uVar3 & 0xfdff;
  }
  else {
    DAT_00fde2 = uVar2;
    DAT_00fde0 = uVar1;
  }
  dtc2_warmup_counter = 0;
  uVar3 = ff_capture_flags;
  ff_capture_flags = uVar3 & 0xfbff;
  return;
}



//////// dtc2_cycle_maturation @ 12a060  size 290
// callers: 12c7c0

/* [med/b22] [med/dtc] drive-cycle fault aging: decrement matured E651 counters, clear active bits
    */

ushort dtc2_cycle_maturation(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  short sVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar6 = DAT_00fd96;
  bVar5 = (uVar6 & 1) != 0;
  uVar6 = DAT_00fd96;
  if ((uVar6 & 2) != 0) {
    bVar5 = bVar5 | 2;
  }
  uVar6 = DAT_00fd96;
  if ((uVar6 & 4) != 0) {
    bVar5 = bVar5 | 4;
  }
  dtc2_selftest_timer_a = 0;
  dtc2_selftest_timer_b = 0;
  uVar6 = DAT_00fd22;
  DAT_00fd22 = uVar6 & 0xefff;
  uVar6 = DAT_00fd22;
  DAT_00fd22 = uVar6 & 0xdfff;
  cks_memcheck_flags = 0x1000;
  uVar6 = DAT_00fd22;
  DAT_00fd22 = uVar6 | 0x4000;
  uVar6 = DAT_00fd22;
  DAT_00fd22 = uVar6 & 0x7fff;
  uVar6 = DAT_00fd24;
  DAT_00fd24 = uVar6 & 0xfffe;
  uVar6 = DAT_00fd24;
  DAT_00fd24 = uVar6 & 0xfffd;
  for (uVar6 = 0; uVar6 < 5; uVar6 = uVar6 + 1) {
    *(undefined2 *)((int3)&DAT_00fd90 + (uint3)(uVar6 << 1)) = 0;
  }
  cVar3 = os_reset_cnt_trap64;
  if (cVar3 == '\0') {
    dtc2_set_clear_fault_simple(0,0x33);
  }
  else {
    dtc2_set_clear_fault_simple(1,0x33);
  }
  dtc2_set_clear_fault_simple(bVar5 & 1,0x3b);
  dtc2_set_clear_fault_simple(bVar5 & 2,0x3a);
  uVar6 = dtc2_set_clear_fault_simple(bVar5 & 4,0x39);
  uVar7 = ff_capture_flags;
  if ((uVar7 & 0x400) != 0) {
    for (uVar7 = 0; uVar7 < 0x3c; uVar7 = uVar7 + 1) {
      uVar2 = (ushort)*(byte *)((uint3)uVar7 + 0x1120f6);
      if ((uVar2 != 0xff) && (uVar1 = uVar2 * 2 + 0xbad, *(char *)((uint3)uVar1 + 0x108000) != 'U'))
      {
        bVar5 = dtc2_warmup_counter;
        uVar6 = (ushort)bVar5 & *(byte *)((uint3)uVar1 + 0x108000) - 1;
        if (uVar6 == 0) {
          sVar4 = (ushort)*(byte *)((uint3)(uVar2 + 0xe651 & 0x3fff) + 0x108000) -
                  (ushort)*(byte *)((uint3)*(byte *)((uint3)uVar7 + 0x1120f6) * 2 + 0x108bac);
          if (sVar4 < 1) {
            sVar4 = 0;
          }
          if ((byte)sVar4 < 0x80) {
            uVar6 = ~*(ushort *)((uint3)(uVar7 << 1) + 0x11216e);
            uVar1 = (ushort)*(byte *)((uint3)uVar7 + 0x112132) * 2 - 0x226;
            *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
                 *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) & uVar6;
          }
          *(byte *)((uint3)(uVar2 + 0xe651 & 0x3fff) + 0x108000) = (byte)sVar4;
        }
      }
    }
    uVar7 = ff_capture_flags;
    ff_capture_flags = uVar7 & 0xfbff;
    uVar7 = DAT_00fd78;
    DAT_00fd78 = uVar7 & 0xff7f;
    uVar7 = DAT_00fd78;
    DAT_00fd78 = uVar7 & 0xffdf;
    uVar7 = DAT_00fd78;
    DAT_00fd78 = uVar7 & 0xffbf;
    uVar7 = DAT_00fd78;
    DAT_00fd78 = uVar7 & 0xffef;
  }
  return uVar6;
}



//////// knk_window_cal_load @ 12a182  size 34
// callers: 12c90c

/* [low/b22] [low/knk] copy 4 cal words 0x2758.. into RAM F918/F91A/F91C/F91E */

void knk_window_cal_load(void)

{
  ign_coil_diag_thresh = ign_coil_diag_thresh_cal;
  DAT_00f91a = DAT_10a75a;
  DAT_00f91c = DAT_10a75c;
  DAT_00f91e = DAT_10a75e;
  return;
}



//////// dtc2_set_clear_fault @ 12a1a4  size 202
// callers: 138bf4 13af90 13c328 120cca 12b3d8 128f94 13b164 13b4b8 12a844 1287a8 138cd6 12f738 13105c 13bc02 13bfc2 13225a 13ae66 13b666 13bd42 12b43e 1315ac 129150 12adc0 12acb4

/* [med/b22] [med/dtc] generic set/clear fault in E651 engine: counter, latch, freeze-frame capture
    */

void dtc2_set_clear_fault(short param_1,ushort param_2,undefined2 param_3)

{
  ushort *puVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  if (param_1 == 0) {
    uVar3 = (ushort)*(byte *)((uint3)param_2 + 0x112132) * 2 - 0x270;
    *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
         *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) &
         ~*(ushort *)((uint3)(param_2 << 1) + 0x11216e);
  }
  else {
    puVar1 = (ushort *)(param_2 * 2 + 0x616e);
    uVar3 = (ushort)*(byte *)((uint3)(param_2 + 0x6132 & 0x3fff) + 0x108000) * 2 - 0x270;
    *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
         *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) | *puVar1;
    uVar3 = (ushort)*(byte *)((uint3)param_2 + 0x1120f6);
    uVar4 = eng_throttle_flags;
    if (((uVar4 & 0x80) != 0) && (uVar3 != 0xff)) {
      uVar4 = (ushort)*(byte *)((uint3)(uVar3 + 0xe651 & 0x3fff) + 0x108000) +
              (ushort)*(byte *)((uint3)*(byte *)((uint3)param_2 + 0x1120f6) * 2 + 0x108bac);
      if (0xfe < uVar4) {
        uVar4 = 0xff;
        uVar2 = (ushort)*(byte *)((uint3)(param_2 + 0x6132 & 0x3fff) + 0x108000) * 2 - 0x226;
        *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) | *puVar1;
        dtc_freeze_frame_capture(*(undefined1 *)((uint3)param_2 + 0x11113c));
      }
      (&dtc2_fault_counter)[uVar3] = (char)uVar4;
    }
  }
  if (*(char *)((uint3)param_2 + 0x111100) != -1) {
    dtc_report_fault(param_1,*(char *)((uint3)param_2 + 0x111100),param_3);
  }
  return;
}



//////// immo_fault_flag_set @ 12a26e  size 32
// body quarantined: quarantine/immobilizer/export_named/decomp/128000.c

//////// dtc2_counter_e653_inc @ 12a28e  size 80
// callers: 13b164

/* [med/b22] [med/dtc] increment fault counter E653, latch FDDA.13 and capture at saturation */

void dtc2_counter_e653_inc(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd90;
  DAT_00fd90 = uVar3 | 0x2000;
  bVar1 = dtc2_counter_e653;
  uVar3 = (ushort)bVar1 + (ushort)dtc2_counter_e653_step;
  if (0xfe < uVar3) {
    uVar3 = 0xff;
    uVar2 = diag_fault_flags;
    diag_fault_flags = uVar2 | 0x2000;
    dtc_freeze_frame_capture(DAT_11113e);
  }
  dtc2_counter_e653 = (char)uVar3;
  if (DAT_111102 != -1) {
    dtc_report_fault(1,DAT_111102,DAT_108c0a);
  }
  return;
}



//////// dtc2_set_clear_fault_simple @ 12a2de  size 158
// callers: 137ce8 12a3e4 12f738 128ae4 137f18 12a060 12a5c2

/* [med/b22] [med/dtc] set/clear a fault pending+latch bit, freeze-frame except self-test ids */

void dtc2_set_clear_fault_simple(short param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  uVar1 = *(ushort *)((uint3)(param_2 << 1) + 0x11216e);
  if (param_1 == 0) {
    uVar2 = (ushort)*(byte *)((uint3)param_2 + 0x112132) * 2 - 0x270;
    *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
         *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~uVar1;
  }
  else {
    sVar3 = (ushort)*(byte *)((uint3)param_2 + 0x112132) * 2;
    uVar2 = sVar3 - 0x270;
    *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
         *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) | uVar1;
    uVar2 = sVar3 - 0x226;
    *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
         *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) | uVar1;
    if ((((param_2 != 0x38) && (param_2 != 0x37)) && (param_2 != 0x36)) &&
       (((param_2 != 0x3b && (param_2 != 0x3a)) && ((param_2 != 0x33 && (param_2 != 0x39)))))) {
      dtc_freeze_frame_capture(*(undefined1 *)((uint3)param_2 + 0x11113c),param_1);
    }
  }
  return;
}



//////// dtc2_counter_e654_inc @ 12a37c  size 48
// callers: 13b4b8

/* [med/b22] [med/dtc] increment fault counter E654, latch FDDA.12 and capture at saturation */

void dtc2_counter_e654_inc(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  bVar1 = dtc2_counter_e654;
  uVar3 = (ushort)bVar1 + (ushort)dtc2_counter_e654_step;
  if (0xfe < uVar3) {
    uVar3 = 0xff;
    uVar2 = diag_fault_flags;
    diag_fault_flags = uVar2 | 0x1000;
    dtc_freeze_frame_capture(DAT_11113f);
  }
  dtc2_counter_e654 = (char)uVar3;
  return;
}



//////// dtc2_fault_e66a_set @ 12a3ac  size 28
// callers: 1287a8

/* [med/b22] [med/dtc] on FD62.8 force E66A=0xff, set FD92.3/FDDC.3, capture */

void dtc2_fault_e66a_set(void)

{
  ushort uVar1;
  
  uVar1 = ign_coil_a_flags;
  if ((uVar1 & 0x100) != 0) {
    DAT_00e66a = 0xff;
    uVar1 = DAT_00fd92;
    DAT_00fd92 = uVar1 | 8;
    uVar1 = Ram00fddc;
    Ram00fddc = uVar1 | 8;
    dtc_freeze_frame_capture(DAT_111157);
  }
  return;
}



//////// dtc2_fault_e66b_set @ 12a3c8  size 28
// callers: 1287a8

/* [med/b22] [med/dtc] on FD62.9 force E66B=0xff, set FD92.2/FDDC.2, capture */

void dtc2_fault_e66b_set(void)

{
  ushort uVar1;
  
  uVar1 = ign_coil_a_flags;
  if ((uVar1 & 0x200) != 0) {
    DAT_00e66b = 0xff;
    uVar1 = DAT_00fd92;
    DAT_00fd92 = uVar1 | 4;
    uVar1 = Ram00fddc;
    Ram00fddc = uVar1 | 4;
    dtc_freeze_frame_capture(DAT_111158);
  }
  return;
}



//////// dtc2_status_rollup @ 12a3e4  size 354
// callers: 1389e6

/* [med/b22] [med/dtc] background roll-up of E651 engine: warm-up count, FD78 summary bits */

void dtc2_status_rollup(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  undefined2 uVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  ushort uVar8;
  ushort uVar9;
  
  uVar8 = 0;
  for (uVar9 = 0; uVar9 < 5; uVar9 = uVar9 + 1) {
    uVar1 = uVar9 << 1;
    uVar8 = uVar8 | *(ushort *)((int3)&DAT_00fd90 + (uint3)uVar1) &
                    *(ushort *)((int3)&diag_fault_flags + (uint3)uVar1) &
                    *(ushort *)((uint3)uVar1 + 0x10a74e);
  }
  if (uVar8 == 0) {
    uVar9 = PSW;
    PSW = uVar9 | 0x40;
  }
  else {
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf;
  }
  uVar8 = PSW;
  uVar9 = DAT_00fd22;
  DAT_00fd22 = uVar9 & 0xf7ff | ((uVar8 & 0x40) >> 6 ^ 1) << 0xb;
  bVar2 = eng_speed_rpm32;
  if ((0x19 < bVar2) && (uVar9 = ff_capture_flags, (uVar9 & 0x400) == 0)) {
    uVar9 = ff_capture_flags;
    ff_capture_flags = uVar9 | 0x400;
    cVar3 = dtc2_warmup_counter;
    dtc2_warmup_counter = cVar3 + '\x01';
  }
  cVar5 = DAT_00fd90._1_1_;
  cVar3 = DAT_00fd90._0_1_;
  cVar6 = DAT_00fd92._1_1_;
  if ((cVar5 == '\0' && cVar3 == '\0') && cVar6 == '\0') {
    uVar9 = DAT_00fd78;
    DAT_00fd78 = uVar9 & 0xff7f;
  }
  else {
    uVar9 = DAT_00fd78;
    DAT_00fd78 = uVar9 | 0x80;
  }
  cVar5 = diag_fault_flags._1_1_;
  cVar3 = diag_fault_flags._0_1_;
  cVar6 = DAT_00fddd;
  if ((cVar5 == '\0' && cVar3 == '\0') && cVar6 == '\0') {
    uVar9 = DAT_00fd78;
    DAT_00fd78 = uVar9 & 0xffdf;
  }
  else {
    uVar9 = DAT_00fd78;
    DAT_00fd78 = uVar9 | 0x20;
  }
  cVar3 = DAT_00fd92._0_1_;
  cVar6 = DAT_00fd94._1_1_;
  cVar5 = DAT_00fd94._0_1_;
  cVar7 = DAT_00fd96._1_1_;
  if (((cVar3 == '\0' && cVar6 == '\0') && cVar5 == '\0') && cVar7 == '\0') {
    uVar9 = DAT_00fd78;
    DAT_00fd78 = uVar9 & 0xffbf;
  }
  else {
    uVar9 = DAT_00fd78;
    DAT_00fd78 = uVar9 | 0x40;
  }
  cVar3 = DAT_00fddc;
  cVar6 = DAT_00fddf;
  cVar5 = DAT_00fdde;
  cVar7 = DAT_00fde1;
  if (((cVar3 == '\0' && cVar6 == '\0') && cVar5 == '\0') && cVar7 == '\0') {
    uVar9 = DAT_00fd78;
    DAT_00fd78 = uVar9 & 0xffef;
  }
  else {
    uVar9 = DAT_00fd78;
    DAT_00fd78 = uVar9 | 0x10;
  }
  uVar9 = DAT_00fd98;
  if ((((((uVar9 & 1) == 0) && (uVar9 = DAT_00fd98, (uVar9 & 2) == 0)) &&
       (uVar9 = DAT_00fd98, (uVar9 & 4) == 0)) &&
      ((uVar9 = DAT_00fd98, (uVar9 & 8) == 0 && (uVar9 = DAT_00fd98, (uVar9 & 0x10) == 0)))) &&
     ((uVar9 = DAT_00fd96, (uVar9 & 1) == 0 &&
      ((uVar9 = DAT_00fd96, (uVar9 & 2) == 0 && (uVar9 = DAT_00fd96, (uVar9 & 4) == 0)))))) {
    uVar9 = diag_lamp_status;
    diag_lamp_status = uVar9 & 0xffdf;
  }
  else {
    uVar9 = diag_lamp_status;
    diag_lamp_status = uVar9 | 0x20;
  }
  uVar9 = sync_status;
  if ((((uVar9 & 0x1000) == 0) || (bVar2 = eng_speed_rpm32, bVar2 < 0x15)) ||
     (uVar9 = eng_throttle_flags, (uVar9 & 0x80) == 0)) {
    uVar9 = sync_status;
    if (((uVar9 & 0x1000) == 0) &&
       ((bVar2 = eng_speed_rpm32, bVar2 < 0x15 || (uVar9 = eng_throttle_flags, (uVar9 & 0x80) == 0))
       )) {
      dtc2_set_clear_fault_simple(0,0x32);
    }
  }
  else {
    dtc2_set_clear_fault_simple(1,0x32);
  }
  uVar9 = flags_fd6a;
  if ((uVar9 & 2) == 0) {
    dtc2_set_clear_fault_simple(0,0x31);
  }
  else {
    dtc2_set_clear_fault_simple(1,0x31);
  }
  for (uVar9 = 0; (uVar9 < 0x2e && ((&dtc2_fault_counter)[uVar9] == '\0')); uVar9 = uVar9 + 1) {
  }
  if (uVar9 < 0x2e) {
    uVar9 = ff_capture_flags;
    ff_capture_flags = uVar9 | 0x800;
  }
  uVar4 = status_fd7a;
  uVar8 = ff_capture_flags;
  uVar9 = status_fd7a;
  status_fd7a = uVar9 & 0xfdff | ((uVar8 & 0x800) >> 0xb) << 9;
  return;
}



//////// dtc2_selftest_timer @ 12a546  size 124
// callers: 13866a

/* [med/b22] [med/dtc] per-segment debounce timers E35E/E360 -> FD22.12/.13 self-test result */

void dtc2_selftest_timer(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  cVar2 = crank_cyl_seg;
  if ((cVar2 == '\0') || (cVar2 == '\x02')) {
    uVar3 = DAT_00fd92;
    if ((uVar3 & 8) == 0) {
      uVar4 = dtc2_selftest_timer_a;
      uVar4 = lib_sub_u16_floor0(uVar4,dtc2_selftest_step_down);
      dtc2_selftest_timer_a = uVar4;
    }
    else {
      uVar4 = dtc2_selftest_timer_a;
      uVar4 = lib_add_u16_sat(uVar4,dtc2_selftest_step_up);
      dtc2_selftest_timer_a = uVar4;
    }
    sVar1 = dtc2_selftest_timer_a;
    if (sVar1 == -1) {
      uVar3 = DAT_00fd22;
      DAT_00fd22 = uVar3 | 0x1000;
    }
  }
  cVar2 = crank_cyl_seg;
  if ((cVar2 == '\x01') || (cVar2 == '\x03')) {
    uVar3 = DAT_00fd92;
    if ((uVar3 & 4) == 0) {
      uVar4 = dtc2_selftest_timer_b;
      uVar4 = lib_sub_u16_floor0(uVar4,dtc2_selftest_step_down);
      dtc2_selftest_timer_b = uVar4;
    }
    else {
      uVar4 = dtc2_selftest_timer_b;
      uVar4 = lib_add_u16_sat(uVar4,dtc2_selftest_step_up);
      dtc2_selftest_timer_b = uVar4;
    }
    sVar1 = dtc2_selftest_timer_b;
    if (sVar1 == -1) {
      uVar3 = DAT_00fd22;
      DAT_00fd22 = uVar3 | 0x2000;
    }
  }
  return;
}



//////// tps_selftest_debounce @ 12a5c2  size 152
// callers: 

/* [med/b22] [med/dtc] throttle-position self-test sequencer, faults 0x36/0x37/0x38 via 0xfc78 state
    */

void tps_selftest_debounce(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd22;
  if ((uVar1 & 0x4000) != 0) {
    uVar1 = cks_memcheck_flags;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = cks_memcheck_flags;
      if ((uVar1 & 0x100) == 0) {
        uVar1 = cks_memcheck_flags;
        if ((uVar1 & 1) == 0) {
          uVar1 = DAT_00fd24;
          DAT_00fd24 = uVar1 | 2;
          dtc2_set_clear_fault_simple(1,0x36);
        }
        else {
          uVar1 = DAT_00fd24;
          DAT_00fd24 = uVar1 & 0xfffd;
          dtc2_set_clear_fault_simple(0,0x36);
        }
        uVar1 = DAT_00fd22;
        DAT_00fd22 = uVar1 & 0xbfff;
        return;
      }
      uVar1 = cks_memcheck_flags;
      if ((uVar1 & 0x20) == 0) {
        uVar1 = DAT_00fd24;
        DAT_00fd24 = uVar1 | 1;
        dtc2_set_clear_fault_simple(1,0x37);
      }
      else {
        uVar1 = DAT_00fd24;
        DAT_00fd24 = uVar1 & 0xfffe;
        dtc2_set_clear_fault_simple(0,0x37);
      }
      cks_memcheck_flags = 4;
      return;
    }
    uVar1 = cks_memcheck_flags;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = DAT_00fd22;
      DAT_00fd22 = uVar1 | 0x8000;
      dtc2_set_clear_fault_simple(1,0x38);
    }
    else {
      uVar1 = DAT_00fd22;
      DAT_00fd22 = uVar1 & 0x7fff;
      dtc2_set_clear_fault_simple(0,0x38);
    }
    cks_memcheck_flags = 0x80;
  }
  return;
}



//////// extmod_config_load @ 12a65a  size 254
// callers: 12c90c

/* [low/b22] [low/out] serial external-module init: load 24-byte config E0D1.. from cal 0xc0f */

void extmod_config_load(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar3 | 0x4000;
  DAT_00e0d1 = DAT_108c0f;
  kwp_status_defaults = DAT_108c10;
  DAT_00e0d3 = DAT_108c11;
  DAT_00e0d4 = DAT_108c12;
  DAT_00e0d5 = DAT_108c13;
  DAT_00e0d6 = DAT_108c14;
  DAT_00e0d7 = DAT_108c15;
  DAT_00e0d8 = DAT_108c16;
  DAT_00e0d9 = DAT_108c17;
  DAT_00e0da = DAT_108c18;
  DAT_00e0db = DAT_108c19;
  DAT_00e0dc = DAT_108c1a;
  DAT_00e0dd = DAT_108c1b;
  DAT_00e0de = DAT_108c1c;
  DAT_00e0df = DAT_108c1d;
  DAT_00e0e0 = DAT_108c1e;
  DAT_00e0e1 = DAT_108c1f;
  DAT_00e0e2 = DAT_108c20;
  DAT_00e0e3 = DAT_108c21;
  DAT_00e0e4 = DAT_108c22;
  DAT_00e0e5 = DAT_108c23;
  DAT_00e0e6 = DAT_108c24;
  DAT_00e0e7 = DAT_108c25;
  DAT_00e0e8 = DAT_108c26;
  diag_reset_cmd_byte1 = 0xff;
  diag_reset_cmd_byte2 = 0xff;
  bVar1 = os_shutdown_flags;
  os_shutdown_flags = bVar1 & 0xfd;
  cVar2 = extmod_present_state;
  if (cVar2 == -0x10) {
    immo_auth_marker = 0xf;
    inj_run_state = 0xf;
  }
  else {
    immo_auth_marker = 0xf0;
    inj_run_state = 0xf0;
  }
  net_diag_state_reset();
  return;
}



//////// extmod_enable @ 12a758  size 90
// callers: 12c7c0

/* [low/b22] [low/out] enable serial external module, seed E0F4/E362 from cal */

void extmod_enable(void)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  net_diag_state_reset();
  tmr_e0f4 = extmod_e0f4_default;
  bVar1 = can_net_status_flags;
  can_net_status_flags = bVar1 & 0xbf;
  uVar3 = PSW;
  uVar4 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  uVar3 = lib_axis_clip_flags;
  uVar5 = PSW;
  uVar4 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar4 & 0xdfff | ((uVar5 & 0x40) >> 6) << 0xd;
  DAT_00f689 = 0xff;
  out_fuel_count2 = 0;
  uVar4 = can_status_flags;
  can_status_flags = uVar4 & 0xfffe;
  can_tx_state_f68e = 0;
  uVar4 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar4 & 0x7fff;
  can_app_cmd_dispatch(1);
  cVar2 = extmod_present_state;
  if (cVar2 == -0x10) {
    eng_off_delay_cnt = extmod_e362_init;
  }
  return;
}



//////// extmod_activate @ 12a7b2  size 56
// callers: 12c8a2

/* [low/b22] [low/out] activation step for serial external module (one-shot E0F5.1) */

undefined1 extmod_activate(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  can_app_cmd_dispatch(2);
  uVar3 = eng_throttle_flags;
  eng_throttle_flags = uVar3 | 0x800;
  uVar3 = eng_throttle_flags;
  eng_throttle_flags = uVar3 & 0xfdff;
  uVar3 = DAT_00fd24;
  DAT_00fd24 = uVar3 & 0xf7ff;
  cVar2 = extmod_present_state;
  if (cVar2 == -0x10) {
    bVar1 = os_shutdown_flags;
    if ((bVar1 & 2) == 0) {
      diag_event_counter_bump(2);
      bVar1 = os_shutdown_flags;
      os_shutdown_flags = bVar1 | 2;
      uVar4 = os_shutdown_flags;
      return uVar4;
    }
    uVar4 = 0xf0;
  }
  else {
    uVar4 = 0xf;
    extmod_present_state = 0xf;
  }
  return uVar4;
}



//////// extmod_timer_preset @ 12a7ea  size 18
// callers: 12c9d6

/* [low/b22] [low/out] preset E0EC/F689 to 0x32 on reset */

void extmod_timer_preset(void)

{
  extmod_duty2 = 0x32;
  DAT_00f689 = 0x32;
  return;
}



//////// extmod_reset_variant @ 12a7fc  size 72
// callers: 1382c8 12cab4

/* [low/b22] [low/out] mode-dependent reset of serial module state/faults */

void extmod_reset_variant(short param_1)

{
  ushort uVar1;
  
  if (param_1 == 2) {
    can_app_cmd_dispatch(7);
    extmod_present_state = 0xf;
    os_shutdown_marker2 = 0xf;
  }
  else if (param_1 == 6) {
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xefff;
    can_node_lost_bits_a = 0;
    can_node_lost_bits_b = 0;
    DAT_00e63d = 0;
  }
  else {
    can_app_cmd_dispatch(7);
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xefff;
    extmod_present_state = 0xf;
    os_shutdown_marker2 = 0xf;
  }
  return;
}



//////// extmod_frame_decode_a @ 12a844  size 494
// callers: 138802

/* [low/b22] [low/out] decode received serial frame (F697-F6AB) into module state and comm faults */

ushort extmod_frame_decode_a(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  byte unaff_r9;
  
  bVar4 = eng_speed_rpm32;
  if ((DAT_108c0b < bVar4) && (uVar8 = lib_axis_clip_flags, (uVar8 & 0x1000) == 0)) {
    can_app_cmd_dispatch(0);
  }
  uVar8 = ign_altmode_enable & 8;
  if ((ign_altmode_enable & 8) != 0) {
    cVar1 = DAT_00e00e;
    if (cVar1 == '\0') {
      uVar8 = eng_throttle_flags;
      eng_throttle_flags = uVar8 & 0xfbff;
    }
    cVar1 = DAT_00f6ab;
    if (((cVar1 == 'i') || (cVar1 == 'j')) && (bVar4 = DAT_00f6a6, DAT_108c0c <= bVar4)) {
      uVar8 = out_dash_src_flag;
      out_dash_src_flag = uVar8 | 4;
      dtc2_set_clear_fault(1,0xe,0);
      dtc2_set_clear_fault(1,0x30,0);
      uVar8 = eng_throttle_flags;
      eng_throttle_flags = uVar8 & 0xf7ff;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 & 0xfff7;
      uVar6 = eng_throttle_flags;
      unaff_r9 = ((byte)((ushort)uVar6 >> 8) & 2) >> 1;
      uVar8 = eng_throttle_flags;
      eng_throttle_flags = uVar8 & 0xfdff;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 | 0x4000;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 & 0xff7f;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 | 0x100;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 & 0xffbf;
      DAT_00e0ed = 0;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 | 0x8000;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 | 0x400;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 & 0xfdff;
      uVar8 = DAT_00fd24;
      DAT_00fd24 = uVar8 & 0xf7ff;
    }
    else {
      uVar8 = out_dash_src_flag;
      if (((uVar8 & 4) != 0) || (cVar1 = DAT_00f6ab, cVar1 == 'h')) {
        dtc2_set_clear_fault(0,0xe,0);
        dtc2_set_clear_fault(0,0x30,0);
        uVar8 = out_dash_src_flag;
        out_dash_src_flag = uVar8 | 4;
        bVar4 = DAT_00f697;
        if (((bVar4 & 3) == 2) || ((bVar4 & 3) == 3)) {
          cVar1 = extmod_timer;
          if (cVar1 == '\0') {
            uVar8 = eng_throttle_flags;
            eng_throttle_flags = uVar8 & 0xf7ff;
          }
        }
        else {
          uVar8 = eng_throttle_flags;
          eng_throttle_flags = uVar8 | 0x800;
          extmod_timer = extmod_timer_init;
        }
        bVar4 = DAT_00f697;
        bVar4 = bVar4 & 0xc;
        if ((bVar4 == 8) || (bVar4 == 4)) {
          uVar8 = DAT_00fd24;
          if ((uVar8 & 8) == 0) {
            uVar8 = DAT_00fd24;
            DAT_00fd24 = uVar8 | 8;
            uVar8 = eng_throttle_flags;
            eng_throttle_flags = uVar8 | 0x400;
            DAT_00e00e = 0x18;
          }
          if (bVar4 == 8) {
            uVar8 = DAT_00fd24;
            DAT_00fd24 = uVar8 & 0xffdf;
          }
          else {
            uVar8 = DAT_00fd24;
            DAT_00fd24 = uVar8 | 0x20;
          }
        }
        else {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 & 0xfff7;
        }
        uVar6 = eng_throttle_flags;
        unaff_r9 = ((byte)((ushort)uVar6 >> 8) & 2) >> 1;
        bVar4 = DAT_00f697;
        if ((bVar4 & 0x10) == 0) {
          uVar8 = eng_throttle_flags;
          eng_throttle_flags = uVar8 & 0xfdff;
        }
        else {
          uVar8 = eng_throttle_flags;
          eng_throttle_flags = uVar8 | 0x200;
        }
        bVar5 = DAT_00f698;
        DAT_00e0ef = bVar5;
        bVar4 = bVar5 & 0xc;
        if (bVar4 == 0xc) {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 | 0x4000;
        }
        else {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 & 0xbfff;
        }
        bVar2 = DAT_00e0ed;
        if ((bVar2 & 0xc) != bVar4) {
          if (bVar4 == 0xc) {
            DAT_00e0ee = 0;
            uVar8 = DAT_00fd24;
            DAT_00fd24 = uVar8 & 0xffbf;
            uVar8 = DAT_00fd24;
            DAT_00fd24 = uVar8 & 0xff7f;
            uVar8 = DAT_00fd24;
            DAT_00fd24 = uVar8 | 0x100;
          }
          else if (((bVar2 & 0xc) != 0xc) || (bVar2 = DAT_00e0ee, (bVar2 & 0xc) != bVar4)) {
            DAT_00e046 = extmod_e046_init;
            uVar8 = DAT_00fd24;
            DAT_00fd24 = uVar8 | 0x40;
            if (bVar4 == 8) {
              uVar8 = DAT_00fd24;
              DAT_00fd24 = uVar8 | 0x80;
              uVar8 = DAT_00fd24;
              DAT_00fd24 = uVar8 & 0xfeff;
            }
            else if ((bVar5 & 0xc) == 0) {
              uVar8 = DAT_00fd24;
              DAT_00fd24 = uVar8 & 0xff7f;
              uVar8 = DAT_00fd24;
              DAT_00fd24 = uVar8 | 0x100;
            }
            else {
              uVar8 = DAT_00fd24;
              DAT_00fd24 = uVar8 & 0xff7f;
              uVar8 = DAT_00fd24;
              DAT_00fd24 = uVar8 & 0xfeff;
            }
          }
          uVar3 = DAT_00e0ef;
          DAT_00e0ed = uVar3;
        }
        cVar1 = DAT_00e046;
        if (cVar1 == '\0') {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 & 0xffbf;
        }
        bVar4 = DAT_00f698;
        if ((bVar4 & 1) == 0) {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 & 0xfdff;
        }
        else {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 | 0x200;
        }
        bVar4 = DAT_00f698;
        if ((bVar4 & 0x80) == 0) {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 & 0xf7ff;
          uVar8 = out_dash_src_flag;
          out_dash_src_flag = uVar8 & 0xfffe;
        }
        else {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 | 0x800;
          uVar8 = out_dash_src_flag;
          out_dash_src_flag = uVar8 | 1;
        }
        bVar4 = DAT_00f699;
        DAT_00e0f0 = bVar4;
        if ((bVar4 & 0xf0) == 0xf0) {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 | 0x8000;
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 | 0x400;
        }
        else {
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 & 0x7fff;
          uVar8 = DAT_00fd24;
          DAT_00fd24 = uVar8 & 0xfbff;
        }
      }
    }
    uVar6 = eng_throttle_flags;
    if ((bool)(((byte)((ushort)uVar6 >> 8) & 2) >> 1 ^ unaff_r9 & 1)) {
      dtc_update_mil();
    }
    uVar6 = DAT_00fd24;
    uVar7 = eng_throttle_flags;
    uVar8 = DAT_00fd24;
    DAT_00fd24 = uVar8 & 0xfffb | ((uVar7 & 0x800) >> 0xb ^ 1) << 2;
    uVar8 = cond_fd24_4_eval();
  }
  return uVar8;
}



//////// extmod_fault_mask_lookup @ 12aa32  size 30
// callers: 

/* [high/b22] [high/out] return mask 0xfd (in 0,1) else 0xfb */

undefined2 extmod_fault_mask_lookup(char param_1)

{
  if (param_1 == '\0') {
    return 0xfd;
  }
  if (param_1 == '\x01') {
    return 0xfd;
  }
  return 0xfb;
}



//////// extmod_duty_calc @ 12aa50  size 290
// callers: 13895c

/* [low/b22] [low/out] compute module duty/position E0EB/E0EC from MAP x density map and load */

void extmod_duty_calc(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 extraout_RH4;
  ushort uVar4;
  ushort uVar5;
  undefined1 extraout_RL5;
  short sVar6;
  
  lib_axis_save_x();
  uVar3 = sens_map;
  lib_axis_search_u8_y(0x5adb,uVar3);
  lib_interp2d_u8(0xc2e);
  uVar3 = fuel_density_corr;
  lib_mul32();
  uVar5 = fuel_corr_e352;
  uVar4 = lib_interp1d_u8(0xcf6);
  bVar1 = load_baro_inv;
  sVar6 = (short)((uint)((uVar5 >> 7) + 0x100) * (uint)CONCAT11(extraout_RL5,extraout_RH4) >> 8) +
          ((uVar4 & 0xff) * (ushort)bVar1 >> 8);
  uVar5 = fuel_cut_flags;
  if ((uVar5 & 1) == 0) {
    uVar5 = DAT_00fd30;
    if ((uVar5 & 1) != 0) {
      sVar6 = sVar6 + (ushort)DAT_108d0c;
    }
    uVar3 = lib_limit_u8(sVar6);
    extmod_duty = uVar3;
  }
  else {
    extmod_duty = 0;
  }
  uVar5 = DAT_00fd90;
  if ((((uVar5 & 0x2000) == 0) && (uVar5 = DAT_00fd90, (uVar5 & 0x20) == 0)) &&
     (uVar5 = DAT_00fd90, (uVar5 & 0x400) == 0)) {
    uVar5 = fuel_cut_flags;
    if ((uVar5 & 0x2000) == 0) {
      extmod_duty2 = 0x32;
    }
    else {
      bVar1 = extmod_duty;
      uVar5 = lib_interp1d_u8(0xce2);
      bVar2 = load_map_rel;
      uVar5 = lib_sub_u16_floor0(bVar1 + 100,
                                 ((0xff - (ushort)bVar2) * (ushort)DAT_108d0a >> 8) + (uVar5 & 0xff)
                                );
      uVar4 = DAT_00fd72;
      if ((uVar4 & 0x400) != 0) {
        bVar1 = ac_torque;
        uVar4 = crank_rpm;
        uVar5 = lib_sub_u16_floor0(uVar5,((ushort)bVar1 * (ushort)DAT_108d0b) / uVar4);
      }
      uVar5 = uVar5 >> 1;
      if (0xfa < uVar5) {
        uVar5 = 0xfa;
      }
      extmod_duty2 = (char)uVar5;
    }
  }
  else {
    extmod_duty2 = 0xff;
  }
  uVar3 = extmod_duty2;
  DAT_00f689 = uVar3;
  return;
}



//////// extmod_fault_debounce @ 12ab72  size 306
// callers: 1389d4

/* [low/b22] [low/out] 100ms debounce of serial-module channel faults E63B/E63C */

ushort extmod_fault_debounce(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  ushort in_r4;
  ushort uVar4;
  undefined1 uVar5;
  
  uVar4 = eng_throttle_flags;
  if (((uVar4 & 0x80) == 0) || (in_r4 = adc_batt_filt, in_r4 < extmod_batt_thr)) {
    bVar1 = can_net_status_flags;
    can_net_status_flags = bVar1 & 0xbf;
    uVar5 = (undefined1)(in_r4 >> 8);
    tmr_e0f4 = extmod_e0f4_default;
  }
  else {
    cVar2 = tmr_e0f4;
    uVar5 = (undefined1)(in_r4 >> 8);
    if (cVar2 == '\0') {
      bVar1 = can_net_status_flags;
      can_net_status_flags = bVar1 | 0x40;
    }
  }
  bVar1 = can_node_lost_bits_a;
  if ((bVar1 & 2) == 0) {
    bVar1 = kwp_status_defaults;
    if (bVar1 == 0) {
      bVar1 = can_node_lost_bits_a;
      can_node_lost_bits_a = bVar1 | 2;
    }
    else if (((bVar1 < 0xf8) && (bVar1 = can_net_status_flags, (bVar1 & 0x40) != 0)) &&
            (cVar2 = DAT_00f6ac, cVar2 == 'h')) {
      bVar1 = can_node_lost_bits_a;
      can_node_lost_bits_a = bVar1 | 2;
    }
  }
  bVar1 = can_node_lost_bits_a;
  if ((bVar1 & 4) == 0) {
    bVar1 = DAT_00e0d3;
    if (bVar1 == 0) {
      bVar1 = can_node_lost_bits_a;
      can_node_lost_bits_a = bVar1 | 4;
    }
    else if (((bVar1 < 0xf8) && (bVar1 = can_net_status_flags, (bVar1 & 0x40) != 0)) &&
            (cVar2 = DAT_00f6af, cVar2 == 'h')) {
      bVar1 = can_node_lost_bits_a;
      can_node_lost_bits_a = bVar1 | 4;
    }
  }
  bVar1 = can_node_lost_bits_a;
  if ((bVar1 & 8) == 0) {
    bVar1 = DAT_00e0d4;
    if (bVar1 == 0) {
      bVar1 = can_node_lost_bits_a;
      can_node_lost_bits_a = bVar1 | 8;
    }
    else if (((bVar1 < 0xf8) && (bVar1 = can_net_status_flags, (bVar1 & 0x40) != 0)) &&
            (cVar2 = DAT_00f6ad, cVar2 == 'h')) {
      bVar1 = can_node_lost_bits_a;
      can_node_lost_bits_a = bVar1 | 8;
    }
  }
  bVar1 = can_node_lost_bits_b;
  uVar4 = CONCAT11(uVar5,bVar1) & 0xff01;
  if ((bVar1 & 1) == 0) {
    bVar1 = DAT_00e0d9;
    uVar5 = (undefined1)(uVar4 >> 8);
    uVar4 = CONCAT11(uVar5,bVar1);
    if (bVar1 == 0) {
      bVar1 = can_node_lost_bits_b;
      can_node_lost_bits_b = bVar1 | 1;
      uVar3 = can_node_lost_bits_b;
      uVar4 = CONCAT11(uVar5,uVar3);
    }
    else if (((bVar1 < 0xf8) && (bVar1 = can_net_status_flags, (bVar1 & 0x40) != 0)) &&
            (cVar2 = DAT_00f6ab, cVar2 == 'h')) {
      bVar1 = can_node_lost_bits_b;
      can_node_lost_bits_b = bVar1 | 1;
      uVar5 = can_node_lost_bits_b;
      return uVar4;
    }
  }
  return uVar4;
}



//////// extmod_timer_decrement @ 12aca4  size 16
// callers: 138780

/* [high/b22] [high/out] decrement module timer E0E9 toward 0 */

void extmod_timer_decrement(void)

{
  undefined1 uVar1;
  
  uVar1 = extmod_timer;
  uVar1 = lib_sub_u8_floor0(uVar1,1);
  extmod_timer = uVar1;
  return;
}



//////// net_immo_presence_eval @ 12acb4  size 124
// body quarantined: quarantine/immobilizer/export_named/decomp/128000.c

//////// cond_speed_rpm_window @ 12ad30  size 44
// callers: 1388cc

/* [low/b23] set FD24.12 when FD26.1 and idle FD6C.5 and vss_speed>=cal0x0D0D and E169>=cal0x0D0E
   and not FD90 blocked */

void cond_speed_rpm_window(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = out_dash_src_flag;
  if (((((uVar2 & 2) == 0) || (uVar2 = eng_throttle_flags, (uVar2 & 0x20) == 0)) ||
      (uVar2 = DAT_00fd90, (uVar2 & 0x1000) != 0)) ||
     (((bVar1 = vss_speed, bVar1 < cond_vss_thr2 || (uVar2 = DAT_00fd90, (uVar2 & 0x80) != 0)) ||
      (bVar1 = eng_speed_rpm32, bVar1 < cond_rpm32_thr)))) {
    uVar2 = DAT_00fd24;
    DAT_00fd24 = uVar2 & 0xefff;
    return;
  }
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 | 0x1000;
  return;
}



//////// immo_input_status_update @ 12ad5c  size 38
// body quarantined: quarantine/immobilizer/export_named/decomp/128000.c

//////// net_vss_immo_process @ 12ad82  size 62
// body quarantined: quarantine/immobilizer/export_named/decomp/128000.c

//////// vss_network_speed @ 12adc0  size 162
// callers: 

/* [low/b23] E281/vss_speed from network message F7A2/100 (reused existing name) */

void vss_network_speed(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  char in_RL4;
  
  if (in_RL4 == 'h') {
    uVar4 = out_dash_src_flag;
    out_dash_src_flag = uVar4 | 0x10;
    bVar1 = can_net_status_flags;
    can_net_status_flags = bVar1 & 0xdf;
    uVar4 = ff_capture_flags;
    ff_capture_flags = uVar4 | 0x1000;
  }
  bVar1 = can_net_status_flags;
  if (((bVar1 & 0x20) == 0) &&
     (((sVar3 = vss_can_speed_raw, sVar3 != -1 || (cVar2 = DAT_00f6af, cVar2 != 'h')) ||
      (bVar1 = can_net_status_flags, (bVar1 & 0x40) == 0)))) {
    sVar3 = vss_can_speed_raw;
    if ((sVar3 == -1) || (cVar2 = DAT_00f6af, cVar2 != 'h')) {
      vss_speed = 0;
    }
    else {
      dtc2_set_clear_fault(0,8,0);
      uVar4 = vss_can_speed_raw;
      if (uVar4 < 0x65) {
        vss_speed = 0;
      }
      else {
        vss_speed = (char)(uVar4 / 100);
      }
    }
  }
  else {
    dtc2_set_clear_fault(1,8,0);
    uVar4 = diag_fault_flags;
    if ((uVar4 & 0x80) != 0) {
      vss_speed = 0;
    }
  }
  vss_nv_ratio();
  return;
}



//////// diag_ecu_reset_service @ 12ae62  size 282
// callers: 11b5ca

/* [med/b23] on KWP command F6A2=='T' & F6A3==cal0x0C2A: power down outputs, restore NVM, erase immo
   key-count words, reset ECU */

void diag_ecu_reset_service(void)

{
  char cVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  byte bVar5;
  
  cVar1 = diag_reset_cmd_byte1;
  if (((cVar1 == 'T') && (cVar1 = diag_reset_cmd_byte2, cVar1 == diag_reset_match_byte)) &&
     (cVar1 != -1)) {
    extmod_present_state = 0xf0;
    os_shutdown_marker2 = 0xf0;
    immo_auth_marker = 0xf;
    inj_run_state = 0xf;
    hw_outputs_off_powerdown();
    flash_unlock_key = 0x53;
    flash_unlock_key_1 = 0xac;
    flash_write_key_hi = 0xf0;
    flash_write_key_lo = 0x5a;
    uVar4 = PSW;
    PSW = uVar4 & 0xf7ff;
    nvm_restore_all(0x5f4e);
    sVar2 = eep_active_data_ptr;
    sVar3 = eep_active_data_ptr_hi;
    if (sVar2 != 0 || sVar3 != 0) {
      flash_unlock_key = 0x53;
      flash_unlock_key_1 = 0xac;
      flash_write_key_hi = 0xf0;
      flash_write_key_lo = 0x5a;
      eep_write_word(0xf00f,0);
      if ((immo_option_byte & 0x20) == 0) {
        bVar5 = immo_key_count;
      }
      else {
        bVar5 = immo_auth_counter;
      }
      if (bVar5 != 0) {
        flash_unlock_key = 0x65;
        flash_unlock_key_1 = 0xac;
        flash_write_key_hi = 0xf0;
        flash_write_key_lo = 0x5a;
        eep_write_word(-1 << (ushort)bVar5,2);
        flash_unlock_key = 0x65;
        flash_unlock_key_1 = 0xac;
        flash_write_key_hi = 0xf0;
        flash_write_key_lo = 0x5a;
        eep_write_word(-1 << (ushort)bVar5,4);
      }
    }
    os_reset_clean();
  }
  return;
}



//////// diag_comm_mode_select @ 12af7c  size 36
// callers: 11b8ee

/* [low/b23] set F68B comm state to 3/0/1 from cal0x033F.4 and FD52.15 */

byte diag_comm_mode_select(void)

{
  ushort uVar1;
  
  if ((cfg_opt_033f & 0x10) == 0) {
    diag_comm_mode = 3;
    return 3;
  }
  uVar1 = lib_axis_clip_flags;
  if ((uVar1 & 0x80) == 0) {
    diag_comm_mode = 0;
    return cfg_opt_033f & 0x10;
  }
  diag_comm_mode = 1;
  return 1;
}



//////// inst_signals_update @ 12afa0  size 76
// callers: 11b94a

/* [med/b23] instrument/network periodic: fuel-count (0x12B380), 0x126288, 0x12FE00; set engine-run
   state F68F from E438(rpm) vs cal0x2768(500) */

ushort inst_signals_update(void)

{
  char cVar1;
  undefined1 uVar3;
  ushort uVar2;
  
  out_fuel_count_update();
  lamp_coolant_can_flag();
  ign_altmode_state_calc();
  cVar1 = inst_engine_run_state;
  if (cVar1 == '\0') {
    uVar2 = crank_rpm;
    uVar3 = (undefined1)(uVar2 >> 8);
    if (uVar2 <= inst_rpm_run_thr) {
      inst_speedstate = inst_speedstate_val;
      return CONCAT11(uVar3,inst_speedstate_val);
    }
    cVar1 = inst_speedstate;
    uVar2 = CONCAT11(uVar3,cVar1);
    if (cVar1 == '\0') {
      inst_engine_run_state = 2;
      return uVar2;
    }
  }
  else {
    uVar2 = crank_rpm;
    if (uVar2 < inst_rpm_run_thr) {
      inst_engine_run_state = 0;
      return uVar2;
    }
    uVar2 = CONCAT11((char)(uVar2 >> 8),2);
    inst_engine_run_state = 2;
  }
  return uVar2;
}



//////// diag_tick_wrap_13d7e8 @ 12afec  size 6
// callers: 11ba06

/* [low/b23] thin wrapper calling 0x13D7E8 */

void diag_tick_wrap_13d7e8(void)

{
  immo_alt_build_tx();
  return;
}



//////// immo_auth_complete_query @ 12aff2  size 18
// body quarantined: quarantine/immobilizer/export_named/decomp/128000.c

//////// tmr_e0f4_dec @ 12b004  size 16
// callers: 1389d4

/* [low/b23] decrement byte timer E0F4 if non-zero (100 ms) */

void tmr_e0f4_dec(void)

{
  char cVar1;
  
  cVar1 = tmr_e0f4;
  if (cVar1 != '\0') {
    tmr_e0f4 = cVar1 + -1;
  }
  return;
}



//////// os_shutdown_sequencer @ 12b014  size 82
// callers: 138a64

/* [med/b23] after key-off (not FD6C.8, E680==0xF0): count E362 down then arm reset markers
   F6A2/F6A3=0xFF, E0F3/F721=0xF0, call 0x12FF16(3) */

void os_shutdown_sequencer(void)

{
  byte bVar1;
  undefined1 uVar2;
  short sVar3;
  char cVar4;
  ushort uVar5;
  
  uVar5 = eng_throttle_flags;
  if (((uVar5 & 0x80) == 0) && (cVar4 = extmod_present_state, cVar4 == -0x10)) {
    sVar3 = eng_off_delay_cnt;
    if (sVar3 == 0) {
      diag_reset_cmd_byte1 = 0xff;
      diag_reset_cmd_byte2 = 0xff;
      immo_auth_marker = 0xf0;
      inj_run_state = 0xf0;
      extmod_present_state = 0xf;
      bVar1 = os_shutdown_flags;
      if ((bVar1 & 2) != 0) {
        bVar1 = os_shutdown_flags;
        os_shutdown_flags = bVar1 & 0xfd;
        uVar2 = os_shutdown_flags;
        diag_event_counter_bump(3);
        return;
      }
    }
    else {
      sVar3 = eng_off_delay_cnt;
      eng_off_delay_cnt = sVar3 + -1;
    }
  }
  return;
}



//////// net_diag_state_reset @ 12b066  size 152
// callers: 12a758 12a65a

/* [med/b23] reset network/diagnostic state: clear many FD24/FD26/FD6C bits and E0xx vars at init */

void net_diag_state_reset(void)

{
  byte bVar1;
  ushort uVar2;
  
  DAT_00f697 = 0;
  DAT_00f698 = 0;
  DAT_00f699 = 0;
  uVar2 = out_dash_src_flag;
  out_dash_src_flag = uVar2 & 0xfffb;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xdfff;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xffdf;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xfffb;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xfff7;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xffef;
  uVar2 = eng_throttle_flags;
  eng_throttle_flags = uVar2 & 0xfbff;
  uVar2 = eng_throttle_flags;
  eng_throttle_flags = uVar2 | 0x800;
  uVar2 = eng_throttle_flags;
  eng_throttle_flags = uVar2 & 0xfdff;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xff7f;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xfeff;
  DAT_00e046 = 0;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xbfff;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xffbf;
  DAT_00e0ed = 0xc;
  DAT_00e0ee = 0xc;
  DAT_00e0ef = 0xc;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xfdff;
  uVar2 = out_dash_src_flag;
  out_dash_src_flag = uVar2 & 0xfffe;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xf7ff;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0x7fff;
  uVar2 = DAT_00fd24;
  DAT_00fd24 = uVar2 & 0xfbff;
  DAT_00e0f0 = 0;
  DAT_00f69a = 0;
  DAT_00f69b = 0;
  uVar2 = out_dash_src_flag;
  out_dash_src_flag = uVar2 & 0xfff7;
  net_immo_byte2 = 0xff;
  uVar2 = out_dash_src_flag;
  out_dash_src_flag = uVar2 & 0xfffd;
  net_immo_byte1 = 0;
  bVar1 = can_net_status_flags;
  can_net_status_flags = bVar1 | 2;
  bVar1 = can_net_status_flags;
  uVar2 = out_dash_src_flag;
  out_dash_src_flag = uVar2 & 0xffef;
  vss_can_speed_raw = 0;
  if ((immo_option_byte & 0x40) != 0) {
    can_net_status_flags = bVar1 & 0xdf;
    vss_speed = 0;
  }
  can_tx_state_f68e = 0;
  uVar2 = can_status_flags;
  can_status_flags = uVar2 & 0xfffe;
  out_fuel_count2 = 0;
  uVar2 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar2 & 0x7fff;
  diag_comm_mode = 3;
  return;
}



//////// cond_fd24_4_eval @ 12b0fe  size 60
// callers: 12a844

/* [low/b23] set/clear FD24.4 from FD28.5, FD24.3, idle FD6C.5, vss_speed vs cal0x0C2C, E00D; write
   E00D=cal0x0C2D */

byte cond_fd24_4_eval(void)

{
  ushort uVar1;
  byte in_RL4;
  
  uVar1 = DAT_00fd28;
  if ((uVar1 & 0x20) != 0) {
    cond_e00d_state = cond_e00d_val;
    uVar1 = DAT_00fd24;
    DAT_00fd24 = uVar1 & 0xffef;
    return cond_e00d_val;
  }
  uVar1 = DAT_00fd24;
  if ((((((uVar1 & 8) == 0) || (uVar1 = eng_throttle_flags, (uVar1 & 0x20) != 0)) ||
       ((in_RL4 = vss_speed, in_RL4 < cond_vss_thr && (uVar1 = DAT_00fd90, (uVar1 & 0x80) == 0))))
      || (in_RL4 = cond_e00d_state, in_RL4 != 0)) ||
     ((uVar1 = DAT_00fd90, (uVar1 & 2) != 0 && (uVar1 = diag_fault_flags, (uVar1 & 2) != 0)))) {
    uVar1 = DAT_00fd24;
    DAT_00fd24 = uVar1 & 0xffef;
    return in_RL4;
  }
  uVar1 = DAT_00fd24;
  DAT_00fd24 = uVar1 | 0x10;
  return 0;
}



//////// adc_convert_desc @ 12b13a  size 272
// callers: 13b164 120cca 138cd6 13b4b8 13ad82 138bf4 13105c 1315ac 13af90 13b730

/* [high/b23] generic sensor conversion via 16-byte descriptor (reused existing name) */

undefined2 adc_convert_desc(ushort param_1,ushort param_2,ushort param_3)

{
  ushort *puVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  uVar5 = 0;
  *(ushort *)((uint3)(param_3 & 0x3fff) + 0x108000) = param_2;
  if ((*(byte *)((uint3)(param_1 + 10 & 0x3fff) + 0x108000) & 1) != 0) {
    param_2 = (ushort)*(byte *)((uint3)(param_1 + 0xb & 0x3fff) + 0x108000) * 0x3ff - param_2;
  }
  bVar2 = *(byte *)((uint3)(param_1 + 0xb & 0x3fff) + 0x108000);
  uVar4 = lib_add_u16_s16_sat(param_2,-((short)*(char *)((uint3)(*(ushort *)
                                                                  ((uint3)(param_1 + 4 & 0x3fff) +
                                                                  0x108000) & 0x3fff) + 0x108000) *
                                        (ushort)*(byte *)((uint3)(param_1 + 8 & 0x3fff) + 0x108000)
                                       * (ushort)*(byte *)((uint3)(param_1 + 0xb & 0x3fff) +
                                                          0x108000)));
  uVar4 = (ushort)(((uint)uVar4 *
                    (uint)((ushort)*(byte *)((uint3)(*(ushort *)
                                                      ((uint3)(param_1 + 6 & 0x3fff) + 0x108000) &
                                                    0x3fff) + 0x108000) *
                          (ushort)*(byte *)((uint3)(param_1 + 9 & 0x3fff) + 0x108000)) >> 4) /
                  (uint)bVar2);
  uVar3 = PSW;
  if ((uVar3 & 4) != 0) {
    uVar4 = 0xffff;
  }
  if (*(short *)((uint3)(param_1 + 0xc & 0x3fff) + 0x108000) != 0) {
    lib_axis_search_u16_x(*(undefined2 *)((uint3)(param_1 + 0xe & 0x3fff) + 0x108000),uVar4);
    uVar4 = lib_interp1d_u16(*(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x108000));
  }
  *(ushort *)((uint3)(param_3 + 2 & 0x3fff) + 0x108000) = uVar4;
  if ((*(byte *)((uint3)(param_1 + 10 & 0x3fff) + 0x108000) & 2) == 0) {
    if (param_2 < **(ushort **)((uint3)(param_1 & 0x3fff) + 0x108000)) {
      uVar5 = 1;
    }
    else {
      puVar1 = *(ushort **)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      if (param_2 != *puVar1 && *puVar1 <= param_2) {
        uVar5 = 2;
      }
    }
  }
  else if (uVar4 < **(ushort **)((uint3)(param_1 & 0x3fff) + 0x108000)) {
    uVar5 = 1;
  }
  else {
    puVar1 = *(ushort **)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
    if (uVar4 != *puVar1 && *puVar1 <= uVar4) {
      uVar5 = 2;
    }
  }
  *(undefined2 *)((uint3)(param_3 + 4 & 0x3fff) + 0x108000) = uVar5;
  return uVar5;
}



//////// out_fuel_consumption_pulse_32ms @ 12b24a  size 78
// callers: 13895c

/* [med/b23] divide 32-bit injector-time accumulator E36A/E36C by out_fuel_pulse_div -> F6FC CC28
   fuel pulse count, carry remainder */

void out_fuel_consumption_pulse_32ms(void)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  short sVar7;
  
  uVar6 = out_fuel_injtime_acc_hi;
  uVar4 = out_fuel_injtime_acc_lo;
  uVar2 = CONCAT22(uVar6,uVar4) / (uint)out_fuel_pulse_div;
  uVar1 = (ushort)uVar2;
  out_fuel_injtime_acc_lo = (short)(CONCAT22(uVar6,uVar4) % (uint)out_fuel_pulse_div);
  out_fuel_injtime_acc_hi = 0;
  if (uVar1 < 0x100) {
    out_fuel_pulse_count = (char)uVar2;
    return;
  }
  out_fuel_pulse_count = 0xff;
  iVar3 = (uint)out_fuel_pulse_div * (uint)(uVar1 - 0xff);
  uVar1 = (ushort)iVar3;
  uVar5 = out_fuel_injtime_acc_lo;
  out_fuel_injtime_acc_lo = uVar5 + uVar1;
  sVar7 = out_fuel_injtime_acc_hi;
  out_fuel_injtime_acc_hi = sVar7 + (short)((uint)iVar3 >> 0x10) + (ushort)CARRY2(uVar5,uVar1);
  return;
}



//////// inst_fuel_rate_calc @ 12b298  size 168
// callers: 1389e6

/* [low/b23] instantaneous fuel-rate E370 from inj_pw_max*E438, lerp filter E36E, distance delta
   E590 from F8BA; disabled when cal0x0D11==0 */

ushort inst_fuel_rate_calc(void)

{
  uint uVar1;
  byte bVar2;
  char cVar3;
  short sVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  ushort uVar9;
  undefined4 uVar10;
  
  uVar6 = inj_pw_max;
  uVar9 = crank_rpm;
  uVar1 = (uint)uVar6 * (uint)uVar9 >> 8;
  uVar10 = lib_mul_u32_u16_sat((short)uVar1,(short)(uVar1 >> 0x10),inst_fuelrate_mul);
  uVar8 = lib_shr_u32_sat16((short)uVar10,(short)((uint)uVar10 >> 0x10),0xc);
  inst_fuel_rate = uVar8;
  uVar9 = fuel_film_flags;
  if ((uVar9 & 2) == 0) {
    sVar4 = inst_fuel_rate_filt;
    if (sVar4 == 0) {
      uVar8 = inst_fuel_rate;
      inst_fuel_rate_filt = uVar8;
    }
    else {
      uVar8 = inst_fuel_rate_filt;
      uVar5 = inst_fuel_rate;
      uVar8 = lib_lerp_u16(uVar8,uVar5,(ushort)inst_fuelrate_lerp_w << 8);
      inst_fuel_rate_filt = uVar8;
    }
  }
  else {
    inst_fuel_rate_filt = 0;
  }
  uVar9 = (ushort)inst_dist_enable;
  if (inst_dist_enable == 0) {
    inst_dist_delta = 0;
    uVar9 = out_fuel_pulse_edge_cnt;
    inst_dist_prev = uVar9;
    inst_dist_hold = 0;
  }
  else {
    bVar2 = inst_dist_hold;
    if (bVar2 < 2) {
      sVar7 = out_fuel_pulse_edge_cnt;
      sVar4 = inst_dist_prev;
      inst_dist_delta = sVar7 - sVar4;
      inst_dist_prev = sVar7;
      uVar9 = (ushort)inst_dist_enable;
      inst_dist_hold = inst_dist_enable;
    }
    else {
      cVar3 = inst_dist_hold;
      inst_dist_hold = cVar3 + -1;
    }
  }
  return uVar9;
}



//////// fuel_consumption_accumulate @ 12b340  size 64
// callers: 13866a

/* [med/b23] per-180deg add inj_pw_max into 32-bit accumulators E36A/E36C and E372/E374 when
   injectors active and not overrun */

void fuel_consumption_accumulate(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fdba;
  if (((((((uVar1 & 1) == 0) || (uVar1 = DAT_00fdba, (uVar1 & 2) == 0)) ||
        (uVar1 = DAT_00fdba, (uVar1 & 4) == 0)) || (uVar1 = DAT_00fdba, (uVar1 & 8) == 0)) &&
      (((uVar1 = DAT_00fdbc, (uVar1 & 1) == 0 || (uVar1 = DAT_00fdbc, (uVar1 & 2) == 0)) ||
       ((uVar1 = DAT_00fdbc, (uVar1 & 4) == 0 || (uVar1 = DAT_00fdbc, (uVar1 & 8) == 0)))))) &&
     ((uVar1 = fuel_film_flags, (uVar1 & 2) == 0 &&
      (uVar1 = ff_capture_flags, (uVar1 & 0x2000) == 0)))) {
    uVar3 = inj_pw_max;
    uVar1 = out_fuel_injtime_acc_lo;
    out_fuel_injtime_acc_lo = uVar1 + uVar3;
    sVar2 = out_fuel_injtime_acc_hi;
    out_fuel_injtime_acc_hi = sVar2 + (ushort)CARRY2(uVar1,uVar3);
    uVar1 = out_fuel_injtime_acc2_lo;
    out_fuel_injtime_acc2_lo = uVar1 + uVar3;
    sVar2 = out_fuel_injtime_acc2_hi;
    out_fuel_injtime_acc2_hi = sVar2 + (ushort)CARRY2(uVar1,uVar3);
  }
  return;
}



//////// out_fuel_count_update @ 12b380  size 78
// callers: 12afa0

/* [low/b23] divide accumulator E372/E374 by cal0x276C, add to F68D consumption count */

void out_fuel_count_update(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  uVar2 = out_fuel_injtime_acc2_hi;
  uVar1 = out_fuel_injtime_acc2_lo;
  out_fuel_injtime_acc2_lo = (short)(CONCAT22(uVar2,uVar1) % (uint)out_fuel_count_div);
  out_fuel_injtime_acc2_hi = 0;
  uVar3 = out_fuel_count2;
  uVar4 = lib_add_u16_sat((short)(CONCAT22(uVar2,uVar1) / (uint)out_fuel_count_div),uVar3);
  if (uVar4 < 0x100) {
    out_fuel_count2 = (char)uVar4;
  }
  else {
    out_fuel_count2 = (char)uVar4;
  }
  return;
}



//////// ign_altin_apply_118bae @ 12b3ce  size 10
// callers: 12c90c

/* [low/b23] if FDD2.13 set, call 0x118BAE (alt-map input module init apply) */

void ign_altin_apply_118bae(void)

{
  ushort uVar1;
  
  uVar1 = ff_capture_flags;
  if ((uVar1 & 0x2000) != 0) {
    hw_cc28_int_disable();
  }
  return;
}



//////// ign_altmap_input_reset @ 12b3d8  size 86
// callers: 12c7c0

/* [med/b23] reset alt-map A/D ch12 input state: debounce E05D/E05E/E05C, clear FD26/FD28 bits,
   clear DTC 0x16 */

byte ign_altmap_input_reset(void)

{
  ushort uVar1;
  ushort uVar2;
  
  ign_altin_debounce_a = ign_altin_debounce_a_init;
  ign_altin_debounce_b = 0;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xf7ff;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xfbff;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xefff;
  dtc2_set_clear_fault(0,0x16,0);
  ign_altin_debounce_c = ign_altin_e05c_init;
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0xfffe;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xff7f;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xffbf;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xffdf;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xdfff;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xbfff;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0x7fff;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xfffd;
  ign_altin_edge_b = 0;
  ign_altin_edge_a = 0;
  uVar2 = ff_capture_flags;
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xfffe | (uVar2 & 0x2000) >> 0xd;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xffef;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xfff7;
  if ((ign_knk_opts & 4) != 0) {
    uVar1 = DAT_00fd28;
    DAT_00fd28 = uVar1 & 0xfffb;
    uVar1 = out_dash_src_flag;
    out_dash_src_flag = uVar1 & 0xfeff;
  }
  return ign_knk_opts & 4;
}



//////// ign_altmap_latch_clear @ 12b42e  size 6
// callers: 1382c8

/* [med/b23] clear FDD2.13 and FD7A.0 (alt-map input latch) */

void ign_altmap_latch_clear(void)

{
  ushort uVar1;
  
  uVar1 = ff_capture_flags;
  ff_capture_flags = uVar1 & 0xdfff;
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xfffe;
  return;
}



//////// ign_altin_apply_13dba6 @ 12b434  size 10
// callers: 12c8a2

/* [low/b23] if FDD2.13 set, call 0x13DBA6 (alt-map input module apply) */

void ign_altin_apply_13dba6(void)

{
  ushort uVar1;
  
  uVar1 = ff_capture_flags;
  if ((uVar1 & 0x2000) != 0) {
    hw_cc28_irq_disable();
  }
  return;
}



//////// adc_ch12_threshold_input @ 12b43e  size 628
// callers: 138780

/* [med/q_io] option-gated (cal 0x338.2) thresholded analog input on ADC ch12 (0xF980), 2.25V
   hysteresis, on/off durations; sets FD26.6/.9 to select alternate spark map */

undefined2 adc_ch12_threshold_input(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  undefined1 uVar6;
  char cVar7;
  byte bVar8;
  ushort uVar9;
  undefined1 extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 extraout_RH4_01;
  undefined2 uVar10;
  
  uVar9 = 0;
  if ((ign_knk_opts & 4) == 0) {
    uVar9 = adc_ch12_thresh_in;
    uVar2 = ign_coil_a_flags;
    lib_hysteresis_u16(uVar9 & 0x3ff,0x1cd,0x1cd,(char)((uVar2 & 8) >> 3));
    uVar2 = PSW;
    uVar9 = ign_coil_a_flags;
    ign_coil_a_flags = uVar9 & 0xfff7 | ((uVar2 & 0x40) >> 6) << 3;
    uVar2 = ign_coil_a_flags;
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 & 0xfdff | ((uVar2 & 8) >> 3 ^ 1) << 9;
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 & 0xfbff;
    ign_altin_cnt_lo = 0;
    ign_altin_cnt_hi = 0;
    uVar6 = extraout_RH4_01;
    goto LAB_12b63c;
  }
  uVar2 = out_dash_src_flag;
  out_dash_src_flag = uVar2 & 0xfdff;
  uVar2 = eng_throttle_flags;
  if (((uVar2 & 0x80) == 0) || (uVar9 = adc_batt_filt, uVar9 < ign_altin_batt_thr)) {
    uVar6 = (undefined1)(uVar9 >> 8);
    ign_altin_debounce_a = ign_altin_debounce_a_init;
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 & 0xf7ff;
    goto LAB_12b63c;
  }
  cVar7 = ign_altin_debounce_a;
  uVar6 = (undefined1)(uVar9 >> 8);
  if (cVar7 != '\0') goto LAB_12b63c;
  uVar9 = out_dash_src_flag;
  out_dash_src_flag = uVar9 | 0x800;
  uVar10 = out_dash_src_flag;
  uVar9 = out_dash_src_flag;
  uVar2 = out_dash_src_flag;
  out_dash_src_flag = uVar2 & 0xdfff | ((uVar9 & 0x4000) >> 0xe) << 0xd;
  uVar9 = adc_ch12_thresh_in;
  uVar2 = ign_coil_a_flags;
  uVar9 = lib_hysteresis_u16(uVar9 & 0x3ff,0x1cd,0x1cd,(char)((uVar2 & 8) >> 3));
  uVar5 = PSW;
  uVar2 = ign_coil_a_flags;
  ign_coil_a_flags = uVar2 & 0xfff7 | ((uVar5 & 0x40) >> 6) << 3;
  uVar5 = ign_coil_a_flags;
  uVar2 = out_dash_src_flag;
  out_dash_src_flag = uVar2 & 0xbfff | ((uVar5 & 8) >> 3 ^ 1) << 0xe;
  uVar10 = out_dash_src_flag;
  uVar3 = out_dash_src_flag;
  if ((bool)(((byte)((ushort)uVar10 >> 8) & 0x20) >> 5 ^ ((byte)((ushort)uVar3 >> 8) & 0x40) >> 6))
  {
    uVar2 = out_dash_src_flag;
    if ((uVar2 & 0x4000) == 0) {
      uVar2 = out_dash_src_flag;
      out_dash_src_flag = uVar2 | 0x8000;
      uVar2 = DAT_00fd28;
      DAT_00fd28 = uVar2 & 0xfffe;
      uVar2 = DAT_00fd28;
      if ((uVar2 & 2) == 0) {
        uVar2 = DAT_00fd28;
        DAT_00fd28 = uVar2 | 2;
        ign_altin_edge_b = 0;
        ign_altin_edge_a = 0;
      }
      else {
        uVar6 = ign_altin_edge_b;
        uVar9 = lib_add_u8_sat(uVar6,1);
        ign_altin_cnt_hi = (char)uVar9;
        ign_altin_edge_b = 0;
        ign_altin_edge_a = 0;
      }
    }
    else {
      uVar2 = DAT_00fd28;
      DAT_00fd28 = uVar2 | 1;
      uVar2 = out_dash_src_flag;
      out_dash_src_flag = uVar2 & 0x7fff;
      uVar2 = DAT_00fd28;
      if ((uVar2 & 2) == 0) {
        ign_altin_edge_b = 0;
        ign_altin_edge_a = 0;
      }
      else {
        uVar6 = ign_altin_edge_a;
        uVar6 = lib_add_u8_sat(uVar6,1);
        ign_altin_cnt_lo = uVar6;
        uVar6 = ign_altin_edge_b;
        uVar9 = lib_add_u8_sat(uVar6,1);
        ign_altin_edge_b = (char)uVar9;
      }
    }
  }
  else {
    sVar4 = out_dash_src_flag;
    if (sVar4 < 0) {
      uVar6 = ign_altin_edge_a;
      uVar6 = lib_add_u8_sat(uVar6,1);
      ign_altin_edge_a = uVar6;
      uVar6 = ign_altin_edge_b;
      cVar7 = lib_add_u8_sat(uVar6,1);
      ign_altin_edge_b = cVar7;
      if (cVar7 != -1) {
        bVar8 = ign_altin_edge_a;
        uVar9 = (ushort)bVar8;
        if (uVar9 != 0xff) goto LAB_12b58c;
      }
      uVar6 = ign_altin_edge_b;
      uVar9 = 0;
      ign_altin_cnt_hi = uVar6;
      uVar6 = ign_altin_edge_a;
      ign_altin_cnt_lo = uVar6;
    }
    else {
      uVar9 = DAT_00fd28;
      if ((uVar9 & 1) == 0) {
        uVar6 = ign_altin_edge_b;
        bVar8 = lib_add_u8_sat(uVar6,1);
        ign_altin_edge_b = bVar8;
        uVar9 = (ushort)bVar8;
        if (uVar9 == 0xff) {
          uVar6 = ign_altin_edge_b;
          uVar9 = 0;
          ign_altin_cnt_hi = uVar6;
        }
      }
      else {
        uVar6 = ign_altin_edge_b;
        bVar8 = lib_add_u8_sat(uVar6,1);
        ign_altin_edge_b = bVar8;
        uVar9 = (ushort)bVar8;
        if (uVar9 == 0xff) {
          uVar6 = ign_altin_edge_b;
          uVar9 = 0;
          ign_altin_cnt_hi = uVar6;
        }
      }
    }
  }
LAB_12b58c:
  uVar6 = (undefined1)(uVar9 >> 8);
  bVar8 = ign_altin_cnt_hi;
  bVar1 = ign_altin_cnt_hi;
  if ((ign_altin_hi_lo == bVar1 || ign_altin_hi_lo < bVar8) &&
     (bVar8 = ign_altin_cnt_hi, bVar8 <= ign_altin_hi_hi)) {
    bVar8 = ign_altin_cnt_lo;
    bVar1 = ign_altin_cnt_lo;
    if ((ign_altin_lo_lo == bVar1 || ign_altin_lo_lo < bVar8) &&
       (bVar8 = ign_altin_cnt_lo, bVar8 <= ign_altin_lo_hi)) {
      uVar9 = out_dash_src_flag;
      out_dash_src_flag = uVar9 & 0xfbff;
      uVar9 = out_dash_src_flag;
      out_dash_src_flag = uVar9 & 0xefff;
    }
    else {
      bVar8 = ign_altin_cnt_lo;
      bVar1 = ign_altin_cnt_lo;
      if ((ign_altin_lo2_lo == bVar1 || ign_altin_lo2_lo < bVar8) &&
         (bVar8 = ign_altin_cnt_lo, bVar8 <= ign_altin_lo2_hi)) {
        uVar9 = out_dash_src_flag;
        out_dash_src_flag = uVar9 | 0x400;
        uVar9 = out_dash_src_flag;
        out_dash_src_flag = uVar9 & 0xefff;
      }
      else {
        uVar9 = out_dash_src_flag;
        out_dash_src_flag = uVar9 | 0x1000;
      }
    }
  }
  else {
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 | 0x1000;
  }
  uVar9 = ff_capture_flags;
  if ((uVar9 & 0x2000) != 0) {
    uVar9 = out_dash_src_flag;
    if ((uVar9 & 0x1000) == 0) {
      dtc2_set_clear_fault(0,0x16,0);
      ign_altin_debounce_b = ign_altin_debounce_b_init;
      uVar6 = extraout_RH4_00;
    }
    else {
      dtc2_set_clear_fault(1,0x16,0);
      cVar7 = ign_altin_debounce_b;
      uVar6 = extraout_RH4;
      if (cVar7 == '\0') {
        uVar9 = out_dash_src_flag;
        out_dash_src_flag = uVar9 & 0xfbff;
      }
    }
  }
LAB_12b63c:
  if ((ign_knk_opts & 4) == 0) {
    uVar9 = out_dash_src_flag;
    uVar2 = eng_throttle_flags;
    eng_throttle_flags = uVar2 & 0xfffe | (uVar9 & 0x200) >> 9;
  }
  else {
    uVar9 = out_dash_src_flag;
    uVar2 = eng_throttle_flags;
    eng_throttle_flags = uVar2 & 0xfffe | (uVar9 & 0x400) >> 10;
  }
  uVar9 = eng_throttle_flags;
  if ((uVar9 & 1) == 0) {
    cVar7 = ign_altin_e00f;
    if (cVar7 == '\0') {
      uVar9 = out_dash_src_flag;
      out_dash_src_flag = uVar9 & 0xff7f;
    }
  }
  else {
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 | 0x80;
    ign_altin_e00f = ign_altin_e00f_init;
  }
  if ((ign_knk_opts & 4) == 0) {
    uVar9 = eng_throttle_flags;
    if ((uVar9 & 1) == 0) {
      uVar10 = CONCAT11(uVar6,ign_altin_e05c_init);
      ign_altin_debounce_c = ign_altin_e05c_init;
    }
    else {
      cVar7 = ign_altin_debounce_c;
      uVar10 = CONCAT11(uVar6,cVar7);
      if (cVar7 == '\0') {
        uVar9 = ff_capture_flags;
        ff_capture_flags = uVar9 | 0x2000;
        uVar9 = status_fd7a;
        status_fd7a = uVar9 | 1;
      }
    }
  }
  else {
    uVar9 = out_dash_src_flag;
    if (((uVar9 & 0x800) == 0) || (uVar9 = out_dash_src_flag, (uVar9 & 0x1000) != 0)) {
      uVar10 = CONCAT11(uVar6,ign_altin_e05c_init);
      ign_altin_debounce_c = ign_altin_e05c_init;
    }
    else {
      cVar7 = ign_altin_debounce_c;
      uVar10 = CONCAT11(uVar6,cVar7);
      if (cVar7 == '\0') {
        uVar9 = ff_capture_flags;
        ff_capture_flags = uVar9 | 0x2000;
        uVar9 = status_fd7a;
        status_fd7a = uVar9 | 1;
      }
    }
  }
  uVar3 = out_dash_src_flag;
  uVar2 = eng_throttle_flags;
  uVar9 = out_dash_src_flag;
  out_dash_src_flag = uVar9 & 0xffbf | (uVar2 & 1) << 6;
  uVar9 = out_dash_src_flag;
  if (((uVar9 & 0x20) == 0) && (uVar9 = eng_throttle_flags, (uVar9 & 1) != 0)) {
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 | 0x20;
  }
  return uVar10;
}



//////// out_dash_gauge_pwm_update @ 12b6b2  size 400
// callers: 138802

/* [med/b23] compute CC28 dashboard gauge PWM out_dash_pwm_period/high from coolant (x8+0x80) or
   load_map_pred, plus shadow E378/E37A */

ushort out_dash_gauge_pwm_update(void)

{
  undefined1 uVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  undefined2 uVar5;
  byte bVar6;
  ushort uVar7;
  bool bVar8;
  
  if (((ign_knk_opts & 4) != 0) && (uVar7 = ff_capture_flags, (uVar7 & 0x2000) != 0)) {
    uVar7 = DAT_00fd28;
    uVar5 = DAT_00fd72;
    if ((bool)((byte)((uVar7 & 8) >> 3) ^ ((byte)((ushort)uVar5 >> 8) & 8) >> 3)) {
      uVar7 = DAT_00fd28;
      DAT_00fd28 = uVar7 | 0x10;
      uVar7 = DAT_00fd72;
      if ((uVar7 & 0x800) == 0) {
        out_dash_pwm_period = 5000;
        bVar6 = sens_coolant;
        out_dash_pwm_high = (ushort)bVar6 * 8 + 0x80;
      }
      else {
        out_dash_pwm_period = 0x157c;
        bVar6 = sens_coolant;
        out_dash_pwm_high = (ushort)bVar6 * 8 + 0x80;
      }
    }
    uVar7 = DAT_00fd28;
    if ((uVar7 & 0x10) == 0) {
      uVar7 = out_dash_src_flag;
      if ((uVar7 & 0x40) == 0) {
        out_dash_pwm_period = 0x1194;
      }
      else {
        uVar7 = flags_fd1e;
        if ((uVar7 & 0x8000) == 0) {
          uVar7 = DAT_00fd30;
          if ((uVar7 & 1) == 0) {
            uVar7 = DAT_00fd72;
            if ((uVar7 & 0x40) == 0) {
              out_dash_pwm_period = 4000;
            }
            else {
              out_dash_pwm_period = 0xdac;
            }
          }
          else {
            out_dash_pwm_period = 3000;
          }
        }
        else {
          out_dash_pwm_period = 0x9c4;
        }
      }
      bVar6 = load_map_pred;
      out_dash_pwm_high = (ushort)bVar6 * 8 + 0x80;
    }
    else {
      sVar3 = out_dash_cc28_period;
      sVar2 = out_dash_pwm_period;
      if (sVar3 == sVar2) {
        uVar7 = DAT_00fd28;
        DAT_00fd28 = uVar7 & 0xffef;
        uVar7 = out_dash_src_flag;
        if ((uVar7 & 0x40) == 0) {
          out_dash_pwm_period = 0x1194;
        }
        else {
          uVar7 = flags_fd1e;
          if ((uVar7 & 0x8000) == 0) {
            uVar7 = DAT_00fd30;
            if ((uVar7 & 1) == 0) {
              uVar7 = DAT_00fd72;
              if ((uVar7 & 0x40) == 0) {
                out_dash_pwm_period = 4000;
              }
              else {
                out_dash_pwm_period = 0xdac;
              }
            }
            else {
              out_dash_pwm_period = 3000;
            }
          }
          else {
            out_dash_pwm_period = 0x9c4;
          }
        }
        bVar6 = load_map_pred;
        out_dash_pwm_high = (ushort)bVar6 * 8 + 0x80;
      }
    }
    sVar3 = out_dash_cc28_period;
    sVar2 = out_dash_gauge_period;
    if (sVar3 == sVar2) {
      bVar8 = false;
    }
    else {
      sVar2 = out_dash_pwm_period;
      if (sVar3 == sVar2) {
        bVar8 = false;
      }
      else {
        bVar8 = true;
      }
    }
    uVar1 = load_map_pred;
    uVar7 = load_pred_filt_fast;
    bVar6 = lib_absdiff_u8(uVar1,uVar7 >> 8);
    if (((out_dash_load_change_thr < bVar6) || (bVar8)) &&
       ((uVar7 = fuel_cut_flags, (uVar7 & 0x1000) != 0 ||
        (uVar7 = fuel_cut_flags, (uVar7 & 0x2000) != 0)))) {
      uVar7 = out_dash_src_flag;
      out_dash_src_flag = uVar7 | 0x100;
    }
    else {
      uVar7 = out_dash_src_flag;
      out_dash_src_flag = uVar7 & 0xfeff;
    }
    uVar7 = DAT_00fd72;
    if ((uVar7 & 0x800) == 0) {
      out_dash_gauge_period = 5000;
      bVar6 = sens_coolant;
      out_dash_gauge_high = (ushort)bVar6 * 8 + 0x80;
    }
    else {
      out_dash_gauge_period = 0x157c;
      bVar6 = sens_coolant;
      out_dash_gauge_high = (ushort)bVar6 * 8 + 0x80;
    }
  }
  uVar4 = DAT_00fd72;
  uVar7 = DAT_00fd28;
  DAT_00fd28 = uVar7 & 0xfff7 | ((uVar4 & 0x800) >> 0xb) << 3;
  uVar7 = ign_knk_opts & 4;
  if ((((ign_knk_opts & 4) != 0) && (uVar4 = DAT_00fd28, (uVar4 & 4) == 0)) &&
     (uVar4 = ff_capture_flags, (uVar4 & 0x2000) != 0)) {
    hw_cc28_int_disable();
    uVar7 = hw_init_cc28_dash_pwm();
    uVar4 = DAT_00fd28;
    DAT_00fd28 = uVar4 | 4;
  }
  return uVar7;
}



//////// ign_crank_mode_init @ 12b842  size 100
// callers: 12c9d6

/* [med/b23] crank-mode ignition init: ign_mode=0, compute crank advance, fill ign_adv_cyl[4],
   ign_adv_next=0x3F, out_ign_load_isr_vars, dwell_calc, clear history */

void ign_crank_mode_init(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  ign_mode = 0;
  ign_state_e2a7 = 0;
  uVar3 = DAT_00fd28;
  DAT_00fd28 = uVar3 | 0x20;
  uVar3 = DAT_00fd28;
  DAT_00fd28 = uVar3 & 0xff7f;
  uVar3 = DAT_00fd28;
  DAT_00fd28 = uVar3 & 0xffbf;
  uVar3 = DAT_00fd28;
  DAT_00fd28 = uVar3 & 0xfeff;
  ign_state_e107 = 0;
  ign_crank_advance_calc();
  uVar3 = 0;
  do {
    uVar2 = ign_crank_adv;
    (&ign_adv_cyl)[uVar3] = uVar2;
    bVar1 = (char)uVar3 + 1;
    uVar3 = (ushort)bVar1;
  } while (bVar1 < 4);
  ign_adv_next = 0x3f;
  out_ign_load_isr_vars();
  dwell_calc();
  DAT_00e105 = 0;
  DAT_00e103 = 0;
  ign_adv_delta_hist = 0;
  DAT_00e106 = 0;
  DAT_00e104 = 0;
  DAT_00e102 = 0;
  DAT_00e0ff = 0x3f;
  ign_blend_e108 = 0;
  return;
}



//////// ign_blend_state_reset @ 12b8a6  size 14
// callers: 12c7c0

/* [low/b23] reset ignition transition blend state E0FF=0x3F, E108=0 */

void ign_blend_state_reset(void)

{
  DAT_00e0ff = 0x3f;
  ign_blend_e108 = 0;
  return;
}



//////// ign_final_advance @ 12b8b4  size 422
// callers: 13866a

/* [high/b23] E380 from mode sum, per-cyl knock retard, clamp -> E0FB..E0FE, E100 (reused existing
   name; patch point 0x12B954) */

void ign_final_advance(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  char cVar9;
  
  cVar9 = '\0';
  if ((((cfg_opt_0350 & 0x10) == 0) || (uVar8 = flags_fd1e, (uVar8 & 0x4000) != 0)) ||
     (bVar1 = eng_speed_rpm32, bVar1 < DAT_108d1d)) {
    uVar5 = ign_mode_advance_sum();
    ign_adv_sum = uVar5;
    cVar9 = '\x01';
  }
  else if ((cfg_opt_0350 & 8) == 0) {
    if ((cfg_opt_0350 & 4) == 0) {
      sVar7 = ign_mode_advance_sum();
      ign_adv_sum = sVar7 + (ushort)DAT_108d1e;
      cVar9 = '\x01';
    }
    else {
      bVar1 = ign_base_adv;
      ign_adv_sum = (ushort)bVar1 + (ushort)DAT_108d1e;
    }
  }
  else {
    cVar9 = '\0';
    if ((cfg_opt_0350 & 4) != 0) {
      cVar9 = '\x02';
    }
    ign_adv_sum = (ushort)ign_fixed_adv;
  }
  uVar8 = 0;
  do {
    uVar6 = ign_adv_sum;
    if (cVar9 == '\x02') {
      uVar6 = uVar6 + *(byte *)((uint3)uVar8 + 0x108d1f);
    }
    else if ((cVar9 == '\x01') && (sVar7 = ign_mode, sVar7 == 1)) {
      uVar6 = uVar6 - (byte)(&knk_retard_applied)[uVar8];
    }
    if (((ign_fixed_adv_override_opt & 1) != 0) && ((ign_fixed_adv_override_opt & 2) != 0)) {
      bVar1 = sens_map_raw;
      uVar6 = (ushort)bVar1;
    }
    if ((short)uVar6 < 0x100) {
      if ((short)uVar6 < 0) {
        uVar6 = 0;
      }
    }
    else {
      uVar6 = 0xff;
    }
    (&ign_adv_cyl)[uVar8] = (char)uVar6;
    bVar1 = (char)uVar8 + 1;
    uVar8 = (ushort)bVar1;
  } while (bVar1 < 4);
  bVar1 = ign_cyl_idx;
  ign_adv_next = (&ign_adv_cyl)[(bVar1 + 1) % 4];
  uVar4 = DAT_00e103;
  ign_adv_delta_hist = uVar4;
  uVar4 = DAT_00e104;
  DAT_00e102 = uVar4;
  uVar4 = DAT_00e105;
  DAT_00e103 = uVar4;
  uVar4 = DAT_00e106;
  DAT_00e104 = uVar4;
  uVar8 = DAT_00fd28;
  if ((uVar8 & 0x40) == 0) {
    DAT_00e106 = 0;
    uVar8 = DAT_00fd28;
    if ((uVar8 & 0x80) == 0) {
      DAT_00e105 = 0;
    }
    else {
      uVar8 = DAT_00fd22;
      if ((uVar8 & 1) == 0) {
        uVar3 = ign_idle_adv;
        uVar4 = ign_adv_next;
        uVar4 = lib_sub_u8_to_s8_sat(uVar3,uVar4);
        DAT_00e105 = uVar4;
      }
      else {
        DAT_00e105 = 0;
        DAT_00e106 = 0;
      }
    }
  }
  else {
    uVar8 = DAT_00fd24;
    if (((uVar8 & 0x10) == 0) && (cVar9 = ign_blend_e108, cVar9 == '\0')) {
      DAT_00e105 = 0;
      uVar8 = ign_adv_offset_filt;
      bVar1 = ign_base_adv;
      bVar2 = ign_adv_next;
      sVar7 = ((ushort)bVar1 + (uVar8 >> 8)) - (ushort)bVar2;
      if (sVar7 < 0x80) {
        if (sVar7 < -0x80) {
          sVar7 = -0x80;
        }
      }
      else {
        sVar7 = 0x7f;
      }
      DAT_00e106 = (char)sVar7;
    }
    else {
      DAT_00e106 = 0;
      DAT_00e104 = 0;
      DAT_00e102 = 0;
      DAT_00e105 = 0;
    }
  }
  out_ign_load_isr_vars();
  return;
}



//////// ign_crank_adv_refresh @ 12ba5a  size 36
// callers: 138a34

/* [med/b23] when not FD1E.12: recompute crank advance and refill ign_adv_cyl[4],
   out_ign_load_isr_vars (256 ms) */

void ign_crank_adv_refresh(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = flags_fd1e;
  if ((uVar3 & 0x1000) == 0) {
    ign_crank_advance_calc();
    uVar3 = 0;
    do {
      uVar2 = ign_crank_adv;
      (&ign_adv_cyl)[uVar3] = uVar2;
      bVar1 = (char)uVar3 + 1;
      uVar3 = (ushort)bVar1;
    } while (bVar1 < 4);
    out_ign_load_isr_vars();
  }
  return;
}



//////// lib_mask_select_fdfb @ 12ba7e  size 34
// callers: 

/* [low/b23] unreferenced helper: return 0xFD for arg 0x10/0x20 else 0xFB (dead code) */

undefined2 lib_mask_select_fdfb(char param_1)

{
  if (param_1 == '\x10') {
    return 0xfd;
  }
  if (param_1 == ' ') {
    return 0xfd;
  }
  return 0xfb;
}



//////// ign_mode_advance_sum @ 12baa0  size 776
// callers: 12b8b4

/* [high/b23] ignition mode E382 state machine and per-mode advance correction sum (reused existing
   name) */

ushort ign_mode_advance_sum(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  char cVar9;
  byte bVar10;
  char cVar11;
  short sVar12;
  byte bVar13;
  undefined1 uVar14;
  undefined1 extraout_RH4;
  ushort uVar15;
  undefined1 extraout_RL5;
  
  bVar13 = idle_target_base;
  bVar13 = bVar13 >> 1;
  uVar15 = (ushort)bVar13;
  sVar12 = ign_mode;
  if (sVar12 == 0) {
    if (ign_mode_thresholds <= bVar13) {
      uVar15 = (ushort)ign_mode_thresholds;
    }
    bVar13 = eng_speed_rpm32;
    if ((short)(uVar15 - DAT_108d25) < (short)(ushort)bVar13) {
      uVar15 = DAT_00fd28;
      DAT_00fd28 = uVar15 & 0xffdf;
      uVar15 = eng_throttle_flags;
      if (((uVar15 & 0x20) == 0) &&
         ((uVar15 = DAT_00fd90, (uVar15 & 0x1000) == 0 ||
          (uVar15 = diag_fault_flags, (uVar15 & 0x1000) == 0)))) {
        ign_mode = 1;
        uVar15 = DAT_00fd28;
        DAT_00fd28 = uVar15 | 0x100;
      }
      else {
        ign_mode = 2;
      }
    }
    goto LAB_12bbf4;
  }
  if (sVar12 != 1) {
    if (sVar12 != 2) {
      uVar15 = DAT_00fd28;
      DAT_00fd28 = uVar15 & 0xff7f;
      uVar15 = DAT_00fd28;
      DAT_00fd28 = uVar15 & 0xffdf;
      ign_mode = 1;
      uVar15 = DAT_00fd28;
      DAT_00fd28 = uVar15 | 0x100;
      sVar12 = err_bad_param_cnt;
      err_bad_param_cnt = sVar12 + 1;
      goto LAB_12bbf4;
    }
    if (ign_mode_thresholds <= bVar13) {
      uVar15 = (ushort)ign_mode_thresholds;
    }
    bVar13 = eng_speed_rpm32;
    if ((short)(ushort)bVar13 < (short)(uVar15 - DAT_108d26)) {
      uVar15 = DAT_00fd28;
      DAT_00fd28 = uVar15 & 0xff7f;
      ign_mode = 0;
      goto LAB_12bbf4;
    }
    uVar15 = eng_throttle_flags;
    if (((uVar15 & 0x20) != 0) ||
       ((uVar15 = DAT_00fd90, (uVar15 & 0x1000) != 0 &&
        (uVar15 = diag_fault_flags, (uVar15 & 0x1000) != 0)))) {
      uVar15 = fuel_enrich_flags;
      if ((uVar15 & 0x8000) != 0) {
        bVar13 = idle_target_rpm32;
        bVar3 = eng_speed_rpm32;
        if ((ushort)bVar13 + (ushort)DAT_108d2b < (ushort)bVar3) goto LAB_12bbd4;
      }
      uVar15 = fuel_enrich_flags;
      if ((uVar15 & 0x8000) != 0) goto LAB_12bbf4;
      bVar13 = idle_target_rpm32;
      bVar3 = eng_speed_rpm32;
      if ((ushort)bVar3 <= (ushort)bVar13 + (ushort)DAT_108d2a) goto LAB_12bbf4;
    }
LAB_12bbd4:
    uVar15 = DAT_00fd28;
    DAT_00fd28 = uVar15 & 0xff7f;
    ign_mode = 1;
    ign_antijerk_filt_reset();
    uVar15 = DAT_00fd28;
    DAT_00fd28 = uVar15 | 0x100;
    goto LAB_12bbf4;
  }
  bVar3 = eng_speed_rpm32;
  if (DAT_108d27 <= bVar3) goto LAB_12bbf4;
  if (ign_mode_thresholds <= bVar13) {
    uVar15 = (ushort)ign_mode_thresholds;
  }
  bVar13 = eng_speed_rpm32;
  if ((short)(ushort)bVar13 < (short)(uVar15 - DAT_108d26)) {
    uVar15 = DAT_00fd28;
    DAT_00fd28 = uVar15 & 0xffbf;
    ign_mode = 0;
    goto LAB_12bbf4;
  }
  uVar15 = eng_throttle_flags;
  if (((uVar15 & 0x20) == 0) &&
     ((uVar15 = DAT_00fd90, (uVar15 & 0x1000) == 0 ||
      (uVar15 = diag_fault_flags, (uVar15 & 0x1000) == 0)))) goto LAB_12bbf4;
  uVar15 = fuel_enrich_flags;
  if ((uVar15 & 0x8000) == 0) {
LAB_12bb54:
    uVar15 = fuel_enrich_flags;
    if ((uVar15 & 0x8000) != 0) goto LAB_12bbf4;
    bVar13 = idle_target_rpm32;
    bVar3 = eng_speed_rpm32;
    if ((ushort)bVar13 + (ushort)DAT_108d28 < (ushort)bVar3) goto LAB_12bbf4;
  }
  else {
    bVar13 = idle_target_rpm32;
    bVar3 = eng_speed_rpm32;
    if ((ushort)bVar13 + (ushort)DAT_108d29 < (ushort)bVar3) goto LAB_12bb54;
  }
  uVar15 = DAT_00fd28;
  DAT_00fd28 = uVar15 & 0xffbf;
  ign_mode = 2;
  ign_antijerk_filt_reset();
LAB_12bbf4:
  sVar12 = ign_mode;
  if (sVar12 == 0) {
    uVar15 = DAT_00fd28;
    DAT_00fd28 = uVar15 | 0x20;
    ign_state_e2a7 = 0;
    ign_antijerk_idle_corr(0);
    ign_crank_advance_calc();
    bVar13 = ign_crank_adv;
    uVar15 = (ushort)bVar13;
  }
  else if (sVar12 == 2) {
    uVar15 = DAT_00fd28;
    DAT_00fd28 = uVar15 | 0x80;
    ign_state_e2a7 = 0x20;
    ign_idle_advance_calc();
    ign_antijerk_idle_corr(1);
    uVar15 = DAT_00fd22;
    if ((uVar15 & 1) == 0) {
      bVar3 = ign_idle_adv;
      cVar2 = ign_idle_speed_corr;
      cVar9 = ign_cyl_trim;
      bVar13 = ign_retard_evt_fd20_4;
      uVar15 = ((ushort)bVar3 + (short)cVar2 + (short)cVar9) - (ushort)bVar13;
    }
    else {
      uVar15 = DAT_00fd28;
      if ((uVar15 & 0x1000) == 0) {
        bVar13 = ign_crank_adv;
        uVar15 = (ushort)bVar13;
        ign_state_e107 = DAT_108d2d;
      }
      else {
        uVar14 = ign_state_e107;
        bVar13 = lib_add_u8_sat(uVar14,1);
        ign_state_e107 = bVar13;
        if (bVar13 < DAT_108d2d) {
          uVar15 = ign_adv_sum;
        }
        else {
          sVar12 = ign_adv_sum;
          uVar15 = (ushort)DAT_108d2c + sVar12;
          ign_state_e107 = 0;
        }
        bVar13 = ign_idle_adv;
        uVar1 = (ushort)bVar13;
        if ((short)uVar1 <= (short)uVar15) {
          uVar15 = uVar1;
        }
        if ((short)uVar1 <= (short)uVar15) {
          uVar1 = DAT_00fd28;
          DAT_00fd28 = uVar1 | 0x100;
          ign_state_e107 = 0;
        }
      }
    }
  }
  else {
    uVar15 = DAT_00fd28;
    DAT_00fd28 = uVar15 | 0x40;
    ign_state_e2a7 = 0x10;
    ign_antijerk_idle_corr(2);
    bVar13 = ign_base_adv;
    cVar2 = ign_antijerk_corr;
    cVar11 = ign_iat_corr;
    uVar15 = ign_adv_offset_filt;
    cVar9 = ign_cyl_trim;
    bVar6 = ign_retard_closed_throttle;
    bVar5 = ign_retard_evt_fd1e_f;
    bVar4 = ign_retard_evt_fd20_4;
    bVar3 = ign_retard_evt_fd20_6;
    bVar8 = ign_tipin_retard;
    bVar10 = ign_retard_fd70;
    bVar7 = ign_retard_e282;
    uVar15 = ((((((((ushort)bVar13 + (short)cVar2 + (short)cVar11 + (uVar15 >> 8) + (short)cVar9) -
                  (ushort)bVar6) - (ushort)bVar5) - (ushort)bVar4) - (ushort)bVar3) - (ushort)bVar8)
             - (ushort)bVar10) - (ushort)bVar7;
    uVar1 = DAT_00fd24;
    if ((uVar1 & 0x10) == 0) {
      cVar2 = ign_blend_e108;
      if (cVar2 == '\0') {
        DAT_00e0ff = 0x3f;
      }
      else {
        uVar14 = lib_sub_u8_floor0(cVar2,DAT_108d2e);
        ign_blend_e108 = uVar14;
        lib_axis_save_x();
        uVar14 = sens_map;
        lib_axis_search_u8_y(0x5adb,uVar14);
        uVar14 = lib_interp2d_u8(0xde3);
        DAT_00e0ff = uVar14;
        uVar14 = ign_blend_e108;
        lib_mul32(uVar15);
        uVar15 = lib_add_s16_sat(CONCAT11(extraout_RL5,extraout_RH4));
      }
    }
    else {
      lib_axis_save_x();
      uVar14 = sens_map;
      lib_axis_search_u8_y(0x5adb,uVar14);
      uVar15 = DAT_00fd24;
      if ((uVar15 & 0x20) == 0) {
        uVar14 = lib_interp2d_u8(0xd2f);
        DAT_00e0ff = uVar14;
        ign_blend_e108 = 0;
      }
      else {
        uVar14 = lib_interp2d_u8(0xde3);
        DAT_00e0ff = uVar14;
        ign_blend_e108 = 0xff;
      }
      bVar13 = DAT_00e0ff;
      uVar15 = (ushort)bVar13;
    }
  }
  return uVar15;
}



//////// out_ign_load_isr_vars @ 12bda8  size 76
// callers: 12b842 12b8b4 12ba5a

/* [high/b23] F756..F759 = 0xFF - per-cyl advance E0FB..E0FE (reused existing name) */

void out_ign_load_isr_vars(void)

{
  char cVar1;
  ushort uVar2;
  
  ign_respark_dwell = 0;
  ign_respark_delay = 0;
  uVar2 = ign_coil_a_flags;
  ign_coil_a_flags = uVar2 & 0xffbf;
  cVar1 = ign_adv_cyl;
  ign_adv_isr_k0 = -1 - cVar1;
  cVar1 = DAT_00e0fc;
  ign_adv_isr_k1 = -1 - cVar1;
  cVar1 = DAT_00e0fd;
  ign_adv_isr_k2 = -1 - cVar1;
  cVar1 = DAT_00e0fe;
  ign_adv_isr_k3 = -1 - cVar1;
  DAT_00f755 = ign_out_f755;
  return;
}



//////// dwell_calc @ 12bdf4  size 324
// callers: 12b842 1388cc

/* [high/b23] dwell F912 = 16*(curve0x0E9C(Ubatt)*curve0x0E98(RPM)/128) T1 ticks (reused existing
   name) */

void dwell_calc(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  
  if ((cfg_opt_0340 & 4) == 0) {
    uVar5 = adc_ubatt;
    lib_axis_search_u16_x(0x277a,uVar5);
    bVar4 = lib_interp1d_u8(0xe9c);
    uVar5 = crank_rpm;
    lib_axis_search_u16_x(0x2770,uVar5);
    uVar6 = lib_interp1d_u8(0xe98);
    sVar7 = ((ushort)bVar4 * (uVar6 & 0xff) >> 7) + (short)DAT_111e40;
    if (sVar7 < 0) {
      sVar7 = 0;
    }
    ign_dwell_time = sVar7 << 4;
    ign_evt_timer = 0;
    uVar6 = DAT_00fd28;
    DAT_00fd28 = uVar6 & 0xfdff;
    return;
  }
  uVar5 = adc_ubatt;
  uVar6 = lib_sub_u16_floor0(uVar5,0x3000);
  uVar3 = lib_limit_u8(uVar6 >> 7);
  DAT_00e2a8 = uVar3;
  uVar6 = fuel_cut_flags;
  if ((((uVar6 & 0x400) == 0) && (uVar6 = fuel_cut_flags, (uVar6 & 0x800) == 0)) &&
     (uVar6 = fuel_cut_flags, (uVar6 & 0x1000) == 0)) {
    uVar5 = DAT_00e384;
    bVar4 = sens_tps;
    uVar5 = lib_lerp_u16(uVar5,(ushort)bVar4 << 8,(ushort)(byte)PTR_DAT_108f48 << 8);
    DAT_00e384 = uVar5;
  }
  else {
    bVar4 = sens_tps;
    DAT_00e384 = (ushort)bVar4 << 8;
  }
  uVar6 = DAT_00e384;
  bVar4 = sens_tps;
  if (uVar6 >> 8 < (ushort)bVar4) {
    uVar2 = sens_tps;
    uVar6 = DAT_00e384;
    if (uVar6 >> 8 < 0x100) {
      uVar6 = DAT_00e384;
      uVar6 = uVar6 >> 8;
    }
    else {
      uVar6 = 0xff;
    }
    bVar4 = lib_sub_u8_floor0(uVar2,uVar6);
    if (DAT_108f46 < bVar4) {
      ign_evt_timer = DAT_108f47;
      uVar6 = DAT_00fd28;
      DAT_00fd28 = uVar6 | 0x200;
      goto LAB_12be9a;
    }
  }
  cVar1 = ign_evt_timer;
  if (cVar1 == '\0') {
    uVar6 = DAT_00fd28;
    DAT_00fd28 = uVar6 & 0xfdff;
  }
LAB_12be9a:
  uVar6 = DAT_00fd28;
  if (((uVar6 & 0x200) == 0) && (uVar6 = DAT_00fd28, (uVar6 & 0x20) == 0)) {
    uVar2 = eng_speed_rpm32;
    uVar6 = lib_interp2d_u8_equidistant(0xea4,0x5ac7,uVar3,uVar2);
    ign_dwell_time = (uVar6 & 0xff) << 4;
  }
  else {
    uVar2 = eng_speed_rpm32;
    uVar6 = lib_interp2d_u8_equidistant(0xef5,0x5ac7,uVar3,uVar2);
    ign_dwell_time = (uVar6 & 0xff) << 4;
  }
  return;
}



//////// ign_evt_timer_dec @ 12bf38  size 14
// callers: 13866a

/* [low/b23] decrement event timer E109 per 180 deg if non-zero */

void ign_evt_timer_dec(void)

{
  char cVar1;
  
  cVar1 = ign_evt_timer;
  if (cVar1 != '\0') {
    ign_evt_timer = cVar1 + -1;
  }
  return;
}



//////// ign_idlecorr_reset_b @ 12bf46  size 6
// callers: 12c9d6

/* [low/b23] module-reset entry: wrapper calling ign_idlecorr_state_reset (0x12BF52) */

void ign_idlecorr_reset_b(void)

{
  ign_idlecorr_state_reset();
  return;
}



//////// ign_idlecorr_reset_a @ 12bf4c  size 6
// callers: 12c7c0

/* [low/b23] module-init entry: wrapper calling ign_idlecorr_state_reset (0x12BF52) */

void ign_idlecorr_reset_a(void)

{
  ign_idlecorr_state_reset();
  return;
}



//////// ign_idlecorr_state_reset @ 12bf52  size 8
// callers: 12bf46 12bf4c

/* [low/b23] clear E109 and FD28.9 (idle-correction/load-step state) */

void ign_idlecorr_state_reset(void)

{
  ushort uVar1;
  
  ign_evt_timer = 0;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xfdff;
  return;
}



//////// ign_antijerk_flags_reset @ 12bf5a  size 14
// callers: 12c9d6

/* [low/b23] clear FD28 bits 10,11,12,13,14,15 (anti-jerk/idle-corr edge latches) */

void ign_antijerk_flags_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xefff;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0x7fff;
  return;
}



//////// ign_antijerk_idle_corr @ 12bf68  size 1218
// callers: 12baa0

/* [med/b23] anti-jerk correction E10A (mode1) and idle-speed spark PID E10B (mode2) (reused
   existing name) */

ushort ign_antijerk_idle_corr(ushort param_1)

{
  char cVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  undefined2 uVar5;
  byte bVar6;
  undefined1 uVar7;
  byte bVar8;
  ushort uVar9;
  undefined2 uVar10;
  short sVar11;
  char cVar12;
  ushort uVar13;
  ushort local_c;
  
  uVar9 = flags_fd1e;
  if ((uVar9 & 0x4000) == 0) {
    uVar9 = DAT_00fd28;
    if ((uVar9 & 0x4000) == 0) {
      bVar8 = idle_target_rpm32;
      bVar6 = eng_speed_rpm32;
      if ((short)((ushort)bVar8 + (short)ign_antijerk_rpm_off) < (short)(ushort)bVar6) {
        uVar9 = DAT_00fd28;
        DAT_00fd28 = uVar9 | 0x4000;
      }
    }
    uVar9 = DAT_00fd2c;
    if ((uVar9 & 0x40) == 0) {
      uVar9 = DAT_00fd28;
      if ((uVar9 & 0x2000) == 0) {
        uVar9 = ign_antijerk_rpm_filt;
        uVar13 = crank_rpm_x8;
        uVar4 = crank_rpm_x8;
        if (uVar9 != uVar4 && uVar13 <= uVar9) {
          uVar9 = DAT_00fd28;
          DAT_00fd28 = uVar9 | 0x2000;
        }
      }
    }
    else {
      uVar9 = DAT_00fd28;
      DAT_00fd28 = uVar9 & 0xdfff;
    }
    uVar9 = DAT_00fd28;
    if ((uVar9 & 0x8000) == 0) {
      sVar3 = ign_antijerk_rpm_dev_slow;
      sVar11 = ign_antijerk_rpm_dev;
      sVar2 = ign_antijerk_rpm_dev;
      if (sVar3 != sVar2 && sVar3 - sVar2 < 0 == SBORROW2(sVar3,sVar11)) {
        uVar9 = DAT_00fd28;
        DAT_00fd28 = uVar9 | 0x8000;
      }
    }
  }
  uVar9 = DAT_00fd28;
  if (((uVar9 & 0x4000) == 0) ||
     ((uVar9 = DAT_00fd28, (uVar9 & 0x80) != 0 && (cVar12 = ign_retard_evt_fd20_4, cVar12 != '\0')))
     ) {
    uVar10 = crank_rpm_x8;
    ign_antijerk_rpm_filt = uVar10;
    ign_antijerk_rpm_dev = 0;
    ign_antijerk_rpm_dev_slow = 0;
  }
  else {
    bVar8 = eng_speed_rpm32;
    if (ign_antijerk_rpm_hi < bVar8) {
      ign_antijerk_rpm_filt = (ushort)ign_antijerk_rpm_hi << 8;
      ign_antijerk_rpm_dev = 0;
      ign_antijerk_rpm_dev_slow = 0;
    }
    else {
      uVar9 = DAT_00fd28;
      if ((uVar9 & 0x800) == 0) {
        uVar9 = DAT_00fd28;
        if ((uVar9 & 0x1000) == 0) {
          bVar8 = trans_gear_index;
          uVar7 = *(undefined1 *)((uint3)bVar8 + 0x108f57);
        }
        else {
          uVar7 = DAT_108f56;
        }
      }
      else {
        uVar7 = DAT_108f5e;
      }
      uVar10 = crank_t180;
      uVar9 = lib_mul_u16_q8_sat16(uVar10,uVar7);
      uVar9 = uVar9 >> 5;
      if (0xff < uVar9) {
        uVar9 = 0xff;
      }
      ign_antijerk_filt_coef = (char)uVar9;
      uVar13 = DAT_00fd10;
      if ((uVar13 & 0x40) == 0) {
        uVar10 = ign_antijerk_rpm_filt;
        uVar5 = crank_rpm_x8;
        uVar10 = lib_lerp_u16(uVar10,uVar5,uVar9 << 8);
        ign_antijerk_rpm_filt = uVar10;
      }
      else {
        bVar8 = idle_target;
        ign_antijerk_rpm_filt = (ushort)bVar8 << 7;
      }
      uVar5 = crank_rpm_x8;
      uVar10 = ign_antijerk_rpm_filt;
      uVar10 = lib_sub_u16_to_s16_sat(uVar5,uVar10);
      sVar11 = lib_clamp_s16(uVar10,-ign_antijerk_dev_lo_clamp,ign_antijerk_dev_hi_clamp);
      ign_antijerk_rpm_dev = sVar11;
      uVar13 = DAT_00fd28;
      if ((uVar13 & 0x400) == 0) {
        uVar10 = ign_antijerk_rpm_dev;
        ign_antijerk_rpm_dev_slow = uVar10;
      }
      else {
        sVar2 = ign_antijerk_rpm_dev_slow;
        sVar11 = lib_lerp_u16(sVar2 + -0x8000,sVar11 + -0x8000,uVar9 << 8);
        ign_antijerk_rpm_dev_slow = sVar11 + -0x8000;
      }
    }
  }
  uVar9 = 0;
  uVar7 = 0;
  if (param_1 == 1) {
    ign_antijerk_corr = 0;
    uVar13 = DAT_00fd28;
    if ((uVar13 & 0x1000) != 0) {
      uVar9 = ign_antijerk_rpm_filt;
      uVar13 = crank_rpm_x8;
      if (uVar9 < uVar13) {
        sVar2 = crank_rpm_x8;
        sVar11 = ign_antijerk_rpm_filt;
        uVar9 = sVar2 - sVar11;
        uVar13 = uVar9 >> 3;
        cVar12 = -1;
        if (0x80 < uVar13) {
          uVar13 = 0x80;
        }
        ign_antijerk_rpm_err = -(char)uVar13;
      }
      else {
        sVar11 = crank_rpm_x8;
        uVar9 = uVar9 - sVar11;
        uVar13 = uVar9 >> 3;
        cVar12 = '\x01';
        if (0x7f < uVar13) {
          uVar13 = 0x7f;
        }
        ign_antijerk_rpm_err = (char)uVar13;
      }
      cVar1 = ign_antijerk_rpm_err;
      cVar1 = cVar1 + -0x80;
      uVar13 = DAT_00fd10;
      if ((uVar13 & 0x40) == 0) {
        uVar13 = DAT_00fd24;
        if ((uVar13 & 4) == 0) {
          uVar13 = fuel_start_flags;
          if ((uVar13 & 8) == 0) {
            uVar13 = fuel_start_flags;
            if ((uVar13 & 0x10) == 0) {
              uVar13 = fuel_start_flags;
              if ((uVar13 & 2) == 0) {
                uVar13 = fuel_start_flags;
                if ((uVar13 & 4) == 0) {
                  bVar8 = lib_interp1d_u8_equidistant(0xfc2,0x5ac2,cVar1);
                }
                else {
                  bVar8 = lib_interp1d_u8_equidistant(0xfb9,0x5ac2,cVar1);
                }
              }
              else {
                bVar8 = lib_interp1d_u8_equidistant(0xfb0,0x5ac2,cVar1);
              }
            }
            else {
              bVar8 = lib_interp1d_u8_equidistant(0xfa7,0x5ac2,cVar1);
            }
          }
          else {
            bVar8 = lib_interp1d_u8_equidistant(0xf9e,0x5ac2,cVar1);
          }
        }
        else {
          uVar13 = fuel_start_flags;
          if ((uVar13 & 8) == 0) {
            uVar13 = fuel_start_flags;
            if ((uVar13 & 0x10) == 0) {
              uVar13 = fuel_start_flags;
              if ((uVar13 & 2) == 0) {
                uVar13 = fuel_start_flags;
                if ((uVar13 & 4) == 0) {
                  bVar8 = lib_interp1d_u8_equidistant(0xf95,0x5ac2,cVar1);
                }
                else {
                  bVar8 = lib_interp1d_u8_equidistant(0xf8c,0x5ac2,cVar1);
                }
              }
              else {
                bVar8 = lib_interp1d_u8_equidistant(0xf83,0x5ac2,cVar1);
              }
            }
            else {
              bVar8 = lib_interp1d_u8_equidistant(0xf7a,0x5ac2,cVar1);
            }
          }
          else {
            bVar8 = lib_interp1d_u8_equidistant(0xf71,0x5ac2,cVar1);
          }
        }
        uVar13 = fuel_enrich_flags;
        if ((uVar13 & 0x8000) == 0) {
          uVar13 = fuel_start_flags;
          if ((uVar13 & 8) == 0) {
            uVar13 = fuel_start_flags;
            if ((uVar13 & 0x10) == 0) {
              uVar13 = fuel_start_flags;
              if ((uVar13 & 2) == 0) {
                uVar13 = fuel_start_flags;
                if ((uVar13 & 4) == 0) {
                  uVar13 = (ushort)DAT_108f6b;
                }
                else {
                  uVar13 = (ushort)DAT_108f6a;
                }
              }
              else {
                uVar13 = (ushort)DAT_108f69;
              }
            }
            else {
              uVar13 = (ushort)DAT_108f68;
            }
          }
          else {
            uVar13 = (ushort)DAT_108f67;
          }
          local_c = (ushort)DAT_108f61;
        }
        else {
          uVar13 = fuel_start_flags;
          if ((uVar13 & 8) == 0) {
            uVar13 = fuel_start_flags;
            if ((uVar13 & 0x10) == 0) {
              uVar13 = fuel_start_flags;
              if ((uVar13 & 2) == 0) {
                uVar13 = fuel_start_flags;
                if ((uVar13 & 4) == 0) {
                  uVar13 = (ushort)DAT_108f66;
                }
                else {
                  uVar13 = (ushort)DAT_108f65;
                }
              }
              else {
                uVar13 = (ushort)DAT_108f64;
              }
            }
            else {
              uVar13 = (ushort)DAT_108f63;
            }
          }
          else {
            uVar13 = (ushort)DAT_108f62;
          }
          if (DAT_108f5f < bVar8) {
            bVar8 = DAT_108f5f;
          }
          local_c = (ushort)DAT_108f60;
        }
      }
      else {
        uVar13 = fuel_enrich_flags;
        if ((uVar13 & 0x8000) == 0) {
          uVar13 = (ushort)DAT_108f6c;
          local_c = (ushort)DAT_108f61;
          bVar8 = DAT_108f6e;
        }
        else {
          uVar13 = (ushort)DAT_108f6d;
          local_c = (ushort)DAT_108f60;
          bVar8 = DAT_108f6f;
        }
      }
      sVar11 = lib_mul_u16_q8_sat16(uVar9 >> 1,bVar8);
      param_1 = sVar11 + local_c;
      uVar9 = param_1;
      if (uVar13 < param_1) {
        uVar9 = uVar13;
      }
      if (cVar12 < '\x01') {
        param_1 = -uVar9;
        uVar9 = param_1 & 0xff;
      }
    }
    ign_idle_speed_corr = (char)uVar9;
    goto LAB_12c41c;
  }
  ign_idle_speed_corr = 0;
  if (param_1 != 2) {
    ign_antijerk_corr = 0;
    goto LAB_12c41c;
  }
  bVar8 = eng_speed_rpm32;
  param_1 = (ushort)bVar8;
  if (((bVar8 <= DAT_108fcb) && (uVar9 = DAT_00fd28, (uVar9 & 0x400) != 0)) &&
     (uVar9 = DAT_00fd28, (uVar9 & 0x8000) != 0)) {
    sVar3 = ign_antijerk_rpm_dev_slow;
    sVar11 = ign_antijerk_rpm_dev;
    sVar2 = ign_antijerk_rpm_dev;
    if (sVar3 - sVar2 < 0 == SBORROW2(sVar3,sVar11)) {
      sVar11 = ign_antijerk_rpm_dev;
      uVar9 = sVar3 - sVar11;
      cVar12 = '\x01';
    }
    else {
      sVar11 = ign_antijerk_rpm_dev;
      sVar2 = ign_antijerk_rpm_dev_slow;
      uVar9 = sVar11 - sVar2;
      cVar12 = -1;
    }
    uVar7 = eng_speed_rpm32;
    param_1 = lib_interp1d_u8_equidistant(0xfd6,0x5ac2,uVar7);
    param_1 = param_1 & 0xff;
    if (param_1 < uVar9) {
      uVar13 = DAT_00fd28;
      if ((uVar13 & 0x800) == 0) {
        local_c = 0;
        lib_axis_save_x();
        uVar7 = sens_map;
        lib_axis_search_u8_y(0x5adb,uVar7);
        bVar6 = lib_interp2d_u8(0xfe6);
        bVar8 = trans_gear_index;
        uVar7 = lib_limit_u8((short)((ushort)*(byte *)((uint3)bVar8 + 0x108fdf) * (ushort)bVar6) >>
                             6);
      }
      else {
        local_c = (ushort)DAT_108fcd;
        uVar7 = DAT_108fcc;
      }
      sVar11 = lib_mul_u16_q8_sat16(uVar9,uVar7);
      local_c = sVar11 + local_c;
      uVar9 = fuel_start_flags;
      param_1 = local_c;
      if ((uVar9 & 8) == 0) {
LAB_12c38a:
        uVar9 = fuel_start_flags;
        if (((uVar9 & 0x10) == 0) ||
           (param_1 = CONCAT11((char)(param_1 >> 8),ign_mode2_opt_byte) & 0xff08,
           (ign_mode2_opt_byte & 8) == 0)) {
          uVar9 = fuel_start_flags;
          if (((uVar9 & 2) == 0) ||
             (param_1 = CONCAT11((char)(param_1 >> 8),ign_mode2_opt_byte) & 0xff08,
             (ign_mode2_opt_byte & 8) == 0)) {
            uVar7 = load_map_rel;
            bVar8 = lib_interp1d_u8_equidistant(0x10a3,0x5ac2,uVar7);
            bVar6 = sens_coolant;
            if ((bVar6 <= DAT_108fce) && ((byte)s____08DDDDF_FC____108fd5[0] < bVar8)) {
              bVar8 = s____08DDDDF_FC____108fd5[0];
            }
            uVar7 = load_map_rel;
            param_1 = lib_interp1d_u8_equidistant(0x109a,0x5ac2,uVar7);
            uVar9 = param_1 & 0xff;
          }
          else {
            uVar9 = (ushort)DAT_108fd3;
            bVar8 = DAT_108fd4;
          }
        }
        else {
          uVar9 = (ushort)DAT_108fd1;
          bVar8 = DAT_108fd2;
        }
      }
      else {
        param_1 = CONCAT11((char)(local_c >> 8),ign_mode2_opt_byte) & 0xff08;
        if ((ign_mode2_opt_byte & 8) == 0) goto LAB_12c38a;
        uVar9 = (ushort)DAT_108fcf;
        bVar8 = DAT_108fd0;
      }
      if (cVar12 < '\x01') {
        if (bVar8 < local_c) {
          local_c = (ushort)bVar8;
        }
        param_1 = -local_c;
        uVar7 = (undefined1)param_1;
      }
      else {
        if (uVar9 < local_c) {
          local_c = uVar9;
        }
        uVar7 = (undefined1)local_c;
      }
    }
    else {
      uVar7 = 0;
    }
  }
  ign_antijerk_corr = uVar7;
LAB_12c41c:
  return param_1;
}


