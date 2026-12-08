
//////// crank_accel_adapt_de @ 12806e  size 438
// callers: 139148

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
  if ((((((uVar9 & 0x8000) == 0) || (uVar9 = DAT_00fd16, (uVar9 & 0x4000) != 0)) ||
       (uVar9 = crank_rpm_word, uVar9 <= crank_accel_e_rpm_min)) || (crank_accel_e_rpm_max <= uVar9)
      ) || (((uVar9 = DAT_00fd1e, (uVar9 & 0x400) == 0 || (uVar9 = DAT_00fd1e, (uVar9 & 0x200) != 0)
             ) && ((cfg_opt_013b & 8) != 0)))) {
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
    uVar7 = lib_mul_u16_q8_sat16(uVar6,crank_accel_b_scale);
    uVar9 = immo_comm_flags;
    if ((uVar9 & 1) == 0) {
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
      uVar8 = lib_mul_u16_q8_sat16(uVar9,crank_accel_de_learn_gain);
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
      uVar8 = lib_mul_u16_q8_sat16(uVar9,crank_accel_de_learn_gain);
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



//////// crank_accel_b_state_reset @ 128224  size 42
// callers: 127a8c 127d16 127eca 127a92

/* [med/b20] clear E348/E33A/E346/E33C/E33E/E340/E342/E344 and FD1C.11/.13/.14/.15 flags */

void crank_accel_b_state_reset(void)

{
  ushort uVar1;
  
  crank_accel_b_sum = 0;
  crank_accel_180 = 0;
  crank_accel_b_term2 = 0;
  crank_accel_b_seg = 0;
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xfffb;
  uVar1 = DAT_00fd16;
  DAT_00fd16 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd16;
  DAT_00fd16 = uVar1 | 0x4000;
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 | 2;
  crank_accel_b_prev_be = 0;
  crank_accel_b_prev_c0 = 0;
  crank_accel_b_odd = 0;
  crank_accel_b_even = 0;
  return;
}



//////// start_feature_gate_e009 @ 12824e  size 38
// callers: 12c3ca

/* [low/b20] at crank-sync init set E009 = cal 0x300A (23) when immo-ok/boot flags allow, else 0 */

byte start_feature_gate_e009(void)

{
  ushort uVar1;
  
  if ((((immo_option_byte & 0x20) == 0) && (uVar1 = immo_notauth_lamp_flag, (uVar1 & 0x200) != 0))
     || ((uVar1 = immo_comm_flags, (uVar1 & 0x8000) == 0 &&
         (uVar1 = boot_mode_bits, (uVar1 & 0x400) == 0)))) {
    cksum_req_end._1_1_ = start_feature_e009_val;
    return start_feature_e009_val;
  }
  cksum_req_end._1_1_ = 0;
  return immo_option_byte & 0x20;
}



//////// immo_lamp_driver @ 128274  size 154
// callers: 139276

/* [high/immo_full] blink immo telltale fd70.0x100 (reload e0c0=0x1F) when immo_flags.0x10 clear and
   rpm in window */

byte immo_lamp_driver(void)

{
  bool bVar1;
  char cVar2;
  ushort uVar3;
  byte bVar4;
  
  bVar4 = immo_option_byte & 0x20;
  if ((bVar4 == 0) && (bVar4 = immo_is_passed(), bVar4 != 0)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  if (((bVar1) ||
      (((bVar4 = eng_speed_rpm32, immo_lamp_rpm_lo < bVar4 && (bVar4 < immo_lamp_rpm_hi)) &&
       ((cVar2 = cksum_req_end._1_1_, cVar2 == '\0' || ((immo_option2 & 1) == 0)))))) &&
     (uVar3 = immo_notauth_lamp_flag, (uVar3 & 0x100) != 0)) {
    bVar4 = immo_lamp_blink_timer;
    if (bVar4 == 0) {
      immo_lamp_blink_timer = 0x1f;
      uVar3 = diag_lamp_status;
      if ((uVar3 & 0x100) == 0) {
        uVar3 = diag_lamp_status;
        diag_lamp_status = uVar3 | 0x100;
      }
      else {
        uVar3 = diag_lamp_status;
        diag_lamp_status = uVar3 & 0xfeff;
      }
    }
    else {
      cVar2 = immo_lamp_blink_timer;
      immo_lamp_blink_timer = cVar2 + -1;
    }
  }
  else {
    uVar3 = sys_mode_fd1e;
    if (((uVar3 & 0x4000) == 0) &&
       ((bVar4 = cksum_req_end._1_1_, bVar4 == 0 || ((immo_option2 & 1) == 0)))) {
      uVar3 = diag_lamp_status;
      diag_lamp_status = uVar3 & 0xfeff;
    }
    else {
      uVar3 = diag_lamp_status;
      diag_lamp_status = uVar3 | 0x100;
    }
    immo_lamp_blink_timer = 0;
  }
  uVar3 = DAT_00fd32;
  if ((uVar3 & 0x20) == 0) {
    uVar3 = diag_lamp_status;
    if ((uVar3 & 0x100) == 0) {
      uVar3 = DAT_00fd5c;
      DAT_00fd5c = uVar3 & 0xffbf;
      uVar3 = DAT_00fd5c;
      if ((uVar3 & 0x20) == 0) {
        uVar3 = DAT_00fdb2;
        DAT_00fdb2 = uVar3 & 0xfffd;
      }
    }
    else {
      uVar3 = DAT_00fd5c;
      DAT_00fd5c = uVar3 | 0x40;
      uVar3 = DAT_00fd5c;
      if ((uVar3 & 0x20) == 0) {
        uVar3 = DAT_00fdb2;
        DAT_00fdb2 = uVar3 | 2;
      }
    }
  }
  return bVar4;
}



//////// dtc_scan_init @ 12830e  size 106
// callers: 12c3ca

/* [high/b21] [high/diag] clears all fault-reaction outputs over the 22x0x22 fault table (cal
   ~0x1B42) */

void dtc_scan_init(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  ushort uVar4;
  
  dtc_scan_phase = 0;
  uVar4 = ssc_state_flags;
  ssc_state_flags = uVar4 | 0x1000;
  uVar4 = immo_comm_flags;
  immo_comm_flags = uVar4 | 0x10;
  uVar4 = 0;
  do {
    sVar2 = uVar4 * 0x22;
    bVar3 = ~(byte)*(undefined2 *)((uint3)(sVar2 + 0x5e40U & 0x3fff) + 0x108000);
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5e44U & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5e48U & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5e46U & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5e4aU & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar1 = *(ushort *)((uint3)(sVar2 + 0x5e3cU & 0x3fff) + 0x108000);
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar3;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 0x16);
  uVar4 = immo_comm_flags;
  immo_comm_flags = uVar4 & 0xff7f;
  dtc_reaction_timer = 0;
  return;
}



//////// dtc_scan_publish @ 128378  size 76
// callers: 12c516

/* [high/b21] [high/diag] sets/clears reaction-output words from each fault status&mask */

void dtc_scan_publish(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  dtc_scan_phase = 0;
  uVar4 = 0;
  do {
    sVar3 = uVar4 * 0x22;
    uVar1 = *(ushort *)((uint3)(sVar3 + 0x5e2eU & 0x3fff) + 0x108000);
    if (((ushort)*(byte *)((uint3)(*(ushort *)((uint3)(sVar3 + 0x5e3eU & 0x3fff) + 0x108000) &
                                  0x3fff) + 0x108000) &
        *(ushort *)((uint3)(sVar3 + 0x5e40U & 0x3fff) + 0x108000)) == 0) {
      uVar2 = *(ushort *)((uint3)(sVar3 + 0x5e3aU & 0x3fff) + 0x108000);
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~uVar1;
    }
    else {
      uVar2 = *(ushort *)((uint3)(sVar3 + 0x5e3aU & 0x3fff) + 0x108000);
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) | uVar1;
    }
    uVar4 = uVar4 + 1;
  } while (uVar4 < 0x16);
  return;
}



//////// fault_react @ 1283c4  size 656
// callers: 13922e

/* [high/g_prog11b] evaluates fault-reaction table 0x111b42, sets/clears status bits and logs DTCs
   via 0x12a1a4 */

void fault_react(void)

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
  if ((uVar9 & 0x1000) == 0) {
    cVar6 = dtc_scan_phase;
    if (cVar6 == '\0') {
      dtc_scan_idx = 0;
      dtc_scan_phase = 7;
    }
    else {
      cVar6 = dtc_scan_phase;
      if (cVar6 == '\a') {
        dtc_scan_phase = 0xe;
      }
      else {
        dtc_scan_phase = 0x16;
      }
    }
    while( true ) {
      bVar7 = dtc_scan_idx;
      bVar8 = dtc_scan_phase;
      if (bVar8 <= bVar7) break;
      bVar8 = dtc_scan_idx;
      sVar5 = (ushort)bVar8 * 0x22;
      uVar4 = sVar5 + 0x5e2c;
      uVar9 = *(ushort *)((uint3)(sVar5 + 0x5e40U & 0x3fff) + 0x108000);
      sVar2 = *(short *)((uint3)(sVar5 + 0x5e4cU & 0x3fff) + 0x108000);
      uVar3 = *(ushort *)((uint3)(sVar5 + 0x5e2eU & 0x3fff) + 0x108000);
      if ((*(ushort *)
            ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e38U & 0x3fff) + 0x108000) & 0x3fff) + 0x108000)
          & uVar3) == 0) {
        bVar8 = (byte)uVar9;
        bVar7 = ~bVar8;
        uVar1 = *(ushort *)((uint3)(sVar5 + 0x5e44U & 0x3fff) + 0x108000);
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar7;
        uVar1 = *(ushort *)((uint3)(sVar5 + 0x5e46U & 0x3fff) + 0x108000);
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar7;
        uVar1 = *(ushort *)((uint3)(sVar5 + 0x5e48U & 0x3fff) + 0x108000);
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & bVar7;
        if (((*(ushort *)
               ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e36U & 0x3fff) + 0x108000) & 0x3fff) +
               0x108000) & uVar3) == 0) ||
           (((*(byte *)((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e3cU & 0x3fff) + 0x108000) & 0x3fff)
                       + 0x108000) |
             *(byte *)((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e3eU & 0x3fff) + 0x108000) & 0x3fff) +
                      0x108000)) & uVar9) != 0)) {
          if (*(short *)((uint3)(sVar5 + 0x5e42U & 0x3fff) + 0x108000) == 0x24) {
            dtc_reaction_timer = 0;
            uVar9 = immo_comm_flags;
            immo_comm_flags = uVar9 & 0xff7f;
            if (((ushort)*(byte *)((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e3cU & 0x3fff) + 0x108000)
                                          & 0x3fff) + 0x108000) &
                *(ushort *)((uint3)(sVar5 + 0x5e40U & 0x3fff) + 0x108000)) == 0) {
              uVar9 = immo_comm_flags;
              immo_comm_flags = uVar9 & 0xfff7;
            }
            else if (((*(ushort *)
                        ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e32U & 0x3fff) + 0x108000) & 0x3fff)
                        + 0x108000) & uVar3) == 0) &&
                    ((*(ushort *)
                       ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e34U & 0x3fff) + 0x108000) & 0x3fff)
                       + 0x108000) & uVar3) == 0)) {
              uVar9 = immo_comm_flags;
              immo_comm_flags = uVar9 & 0xfff7;
            }
            else {
              uVar9 = immo_comm_flags;
              immo_comm_flags = uVar9 | 8;
            }
          }
          uVar9 = 0;
          dtc2_set_clear_fault(0,*(undefined2 *)((uint3)(sVar5 + 0x5e42U & 0x3fff) + 0x108000),0);
        }
        else {
          if ((*(ushort *)
                ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e30U & 0x3fff) + 0x108000) & 0x3fff) +
                0x108000) & uVar3) == 0) {
            if ((*(ushort *)
                  ((uint3)(*(ushort *)((uint3)(sVar5 + 0x5e32U & 0x3fff) + 0x108000) & 0x3fff) +
                  0x108000) & uVar3) == 0) {
              uVar1 = *(ushort *)((uint3)(sVar5 + 0x5e48U & 0x3fff) + 0x108000);
              *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
                   *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) | bVar8;
              if (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) == 2) {
                uVar4 = *(ushort *)((uint3)(sVar5 + 0x5e46U & 0x3fff) + 0x108000);
                *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
                     *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | bVar8;
              }
            }
            else {
              uVar1 = *(ushort *)((uint3)(sVar5 + 0x5e46U & 0x3fff) + 0x108000);
              *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
                   *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) | bVar8;
              if (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) == 2) {
                uVar4 = *(ushort *)((uint3)(sVar5 + 0x5e48U & 0x3fff) + 0x108000);
                *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
                     *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | bVar8;
              }
            }
          }
          else {
            uVar1 = *(ushort *)((uint3)(sVar5 + 0x5e44U & 0x3fff) + 0x108000);
            *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
                 *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) | bVar8;
            if (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) == 1) {
              uVar4 = *(ushort *)((uint3)(sVar5 + 0x5e46U & 0x3fff) + 0x108000);
              *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
                   *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | bVar8;
              uVar4 = *(ushort *)((uint3)(sVar5 + 0x5e48U & 0x3fff) + 0x108000);
              *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
                   *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | bVar8;
            }
          }
          if (*(short *)((uint3)(sVar5 + 0x5e42U & 0x3fff) + 0x108000) == 0x24) {
            uVar4 = immo_comm_flags;
            if ((uVar4 & 0x80) == 0) {
              uVar4 = immo_comm_flags;
              immo_comm_flags = uVar4 | 0x80;
              dtc_reaction_timer = dtc_reaction_hold;
            }
            else {
              cVar6 = dtc_reaction_timer;
              if (cVar6 == '\0') {
                dtc2_set_clear_fault
                          (1,*(undefined2 *)((uint3)(sVar5 + 0x5e42U & 0x3fff) + 0x108000),0);
              }
            }
          }
          else {
            dtc2_set_clear_fault(1,*(undefined2 *)((uint3)(sVar5 + 0x5e42U & 0x3fff) + 0x108000),0);
          }
          if ((uVar3 & 1) != 0) {
            dtc2_fault_e66a_set();
          }
          if ((uVar3 & 2) != 0) {
            dtc2_fault_e66b_set();
          }
        }
        uVar4 = immo_comm_flags;
        if ((uVar4 & 0x10) != 0) {
          uVar4 = *(ushort *)((uint3)(sVar5 + 0x5e4aU & 0x3fff) + 0x108000);
          *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) =
               *(byte *)((uint3)(uVar4 & 0x3fff) + 0x108000) | (byte)uVar9;
        }
        uVar4 = immo_comm_flags;
        if (((uVar4 & 0x40) != 0) && (sVar2 != 0)) {
          bVar8 = (byte)sVar2;
          if (uVar9 == 0) {
            uVar9 = *(ushort *)((uint3)(sVar5 + 0x5e4aU & 0x3fff) + 0x108000);
            *(byte *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
                 *(byte *)((uint3)(uVar9 & 0x3fff) + 0x108000) & ~bVar8;
          }
          else {
            uVar9 = *(ushort *)((uint3)(sVar5 + 0x5e4aU & 0x3fff) + 0x108000);
            *(byte *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
                 *(byte *)((uint3)(uVar9 & 0x3fff) + 0x108000) | bVar8;
          }
        }
        uVar3 = ~uVar3;
        uVar9 = *(ushort *)((uint3)(sVar5 + 0x5e30U & 0x3fff) + 0x108000);
        *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) & uVar3;
        uVar9 = *(ushort *)((uint3)(sVar5 + 0x5e32U & 0x3fff) + 0x108000);
        *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) & uVar3;
        uVar9 = *(ushort *)((uint3)(sVar5 + 0x5e34U & 0x3fff) + 0x108000);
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
      cVar6 = dtc_scan_idx;
      dtc_scan_idx = cVar6 + '\x01';
    }
    cVar6 = dtc_scan_phase;
    if (cVar6 == '\x16') {
      uVar9 = immo_comm_flags;
      if ((uVar9 & 0x40) != 0) {
        uVar9 = immo_notauth_lamp_flag;
        immo_notauth_lamp_flag = uVar9 & 0xdfff;
        uVar9 = immo_comm_flags;
        immo_comm_flags = uVar9 & 0xffbf;
      }
      uVar9 = immo_notauth_lamp_flag;
      if ((uVar9 & 0x2000) != 0) {
        uVar9 = immo_comm_flags;
        immo_comm_flags = uVar9 | 0x20;
      }
      dtc_scan_phase = 0;
      uVar9 = immo_comm_flags;
      immo_comm_flags = uVar9 & 0xffef;
    }
  }
  return;
}



//////// crank_output_enable_seq @ 128654  size 22
// callers: 1393f4

/* [high/b21] [high/crank_isr] re-enables injector CC13/14/11/12 then coil CC1/CC2 interrupts after
   sync, state 0xE34A */

void crank_output_enable_seq(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = immo_comm_flags;
  if ((uVar2 & 0x20) == 0) {
    crank_output_enable_state = 0;
    return;
  }
  uVar1 = crank_output_enable_state;
  switch(uVar1) {
  case 0:
    break;
  case 1:
    uVar2 = ign_coil_dwell_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 | 0x4000;
      __atomic(1);
      uVar2 = CC13IC;
      CC13IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 2;
    return;
  case 2:
    uVar2 = ign_coil_dwell_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 | 0x4000;
      __atomic(1);
      uVar2 = CC14IC;
      CC14IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 3;
    return;
  case 3:
    uVar2 = ign_coil_dwell_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 | 0x4000;
      __atomic(1);
      uVar2 = CC11IC;
      CC11IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 4;
    return;
  case 4:
    uVar2 = ign_coil_dwell_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar2 | 0x4000;
      __atomic(1);
      uVar2 = CC12IC;
      CC12IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 5;
    return;
  case 5:
    uVar2 = sync_status;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = DAT_00fd5c;
      DAT_00fd5c = uVar2 | 0x8000;
      __atomic(1);
      uVar2 = CC1IC;
      CC1IC = uVar2 & 0xff3f | 0xc0;
    }
    crank_output_enable_state = 6;
    return;
  case 6:
    uVar2 = sync_status;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = DAT_00fd5c;
      DAT_00fd5c = uVar2 | 0x8000;
      __atomic(1);
      uVar2 = CC2IC;
      CC2IC = uVar2 & 0xff3f | 0xc0;
    }
    uVar2 = immo_comm_flags;
    immo_comm_flags = uVar2 | 0x40;
  default:
    crank_output_enable_state = 0;
    uVar2 = immo_comm_flags;
    immo_comm_flags = uVar2 & 0xffdf;
    return;
  }
  uVar2 = ssc_state_flags;
  if ((uVar2 & 0x4000) == 0) {
    return;
  }
  crank_output_enable_state = 1;
  return;
}



//////// caseD_0 @ 12866a  size 12
// callers: 

void switchD_128668::caseD_0(void)

{
  ushort uVar1;
  
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    return;
  }
  crank_output_enable_state = 1;
  return;
}



//////// caseD_1 @ 128676  size 20
// callers: 

void switchD_128668::caseD_1(void)

{
  ushort uVar1;
  
  uVar1 = ign_coil_dwell_flags;
  if ((uVar1 & 0x8000) == 0) {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 | 0x4000;
    __atomic(1);
    uVar1 = CC13IC;
    CC13IC = uVar1 & 0xff3f | 0xc0;
  }
  crank_output_enable_state = 2;
  return;
}



//////// caseD_2 @ 12868a  size 20
// callers: 

void switchD_128668::caseD_2(void)

{
  ushort uVar1;
  
  uVar1 = ign_coil_dwell_flags;
  if ((uVar1 & 0x8000) == 0) {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 | 0x4000;
    __atomic(1);
    uVar1 = CC14IC;
    CC14IC = uVar1 & 0xff3f | 0xc0;
  }
  crank_output_enable_state = 3;
  return;
}



//////// caseD_3 @ 12869e  size 20
// callers: 

void switchD_128668::caseD_3(void)

{
  ushort uVar1;
  
  uVar1 = ign_coil_dwell_flags;
  if ((uVar1 & 0x8000) == 0) {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 | 0x4000;
    __atomic(1);
    uVar1 = CC11IC;
    CC11IC = uVar1 & 0xff3f | 0xc0;
  }
  crank_output_enable_state = 4;
  return;
}



//////// caseD_4 @ 1286b2  size 20
// callers: 

void switchD_128668::caseD_4(void)

{
  ushort uVar1;
  
  uVar1 = ign_coil_dwell_flags;
  if ((uVar1 & 0x8000) == 0) {
    uVar1 = ign_coil_dwell_flags;
    ign_coil_dwell_flags = uVar1 | 0x4000;
    __atomic(1);
    uVar1 = CC12IC;
    CC12IC = uVar1 & 0xff3f | 0xc0;
  }
  crank_output_enable_state = 5;
  return;
}



//////// caseD_5 @ 1286c6  size 20
// callers: 

void switchD_128668::caseD_5(void)

{
  ushort uVar1;
  
  uVar1 = sync_status;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = DAT_00fd5c;
    DAT_00fd5c = uVar1 | 0x8000;
    __atomic(1);
    uVar1 = CC1IC;
    CC1IC = uVar1 & 0xff3f | 0xc0;
  }
  crank_output_enable_state = 6;
  return;
}



//////// caseD_6 @ 1286da  size 22
// callers: 

void switchD_128668::caseD_6(void)

{
  ushort uVar1;
  
  uVar1 = sync_status;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = DAT_00fd5c;
    DAT_00fd5c = uVar1 | 0x8000;
    __atomic(1);
    uVar1 = CC2IC;
    CC2IC = uVar1 & 0xff3f | 0xc0;
  }
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 | 0x40;
  crank_output_enable_state = 0;
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xffdf;
  return;
}



//////// crank_output_enable_seq_done @ 1286f0  size 6
// callers: 

/* [high/e3_e] tail of crank_output_enable_seq 0x128654: state E37A = 0, rets (split off by Ghidra)
    */

void crank_output_enable_seq_done(void)

{
  crank_output_enable_state = 0;
  return;
}



//////// pwr_hook_12ff0e @ 1286f6  size 10
// callers: 12c5de

/* [high/b21] [high/os] wrapper calling FUN_12ff0e(cal 0x0346) */

void pwr_hook_12ff0e(void)

{
  pwr_relay_mode_set(pwr_mod_param_0346);
  return;
}



//////// init_engine_sw @ 128700  size 192
// callers: 11858e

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
  uVar5 = DAT_00fd5c;
  uVar6 = eng_throttle_flags;
  eng_throttle_flags = uVar6 & 0xff7f | ((uVar5 & 0x200) >> 9 ^ 1) << 7;
  nvm_startup_load();
  init_clear_flags_fd68();
  uVar5 = DAT_00fd5c;
  uVar6 = eng_throttle_flags;
  eng_throttle_flags = uVar6 & 0xff7f | ((uVar5 & 0x200) >> 9 ^ 1) << 7;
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
  uVar5 = boot_reset_selftest_status;
  if (((uVar5 & 2) == 0) && (uVar5 = boot_reset_selftest_status, (uVar5 & 4) == 0)) {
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



//////// reset_counters_clear @ 1287c0  size 30
// callers: 12c6ca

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



//////// pwr_state_machine @ 1287de  size 582
// callers: 128700 139276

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
  
  uVar6 = DAT_00fd5c;
  uVar4 = eng_throttle_flags;
  eng_throttle_flags = uVar4 & 0xff7f | ((uVar6 & 0x200) >> 9 ^ 1) << 7;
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
    uVar6 = pwr_relay_mode_set(pwr_mod_param_0346);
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
    uVar6 = ssc_state_flags;
    if ((char)((uVar6 & 4) >> 2) == '\x01') {
      ccp_resume_flags_save();
    }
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
      nvm_write_snapshot(0x6238);
      lib_store_pair_93_b(0xe7b6,0xe7b7,0);
      uVar6 = immo_notauth_lamp_flag;
      if ((uVar6 & 0x4000) != 0) {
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
    uVar6 = ssc_state_flags;
    if ((char)((uVar6 & 4) >> 2) == '\x01') {
      calram_store_at_powerdown();
    }
    uVar6 = os_power_off();
    return uVar6;
  }
  uVar6 = eng_throttle_flags;
  if ((char)((uVar6 & 0x80) >> 7) == '\x01') {
    uVar6 = immo_comm_flags;
    immo_comm_flags = uVar6 & 0xfdff;
    pwr_state = 1;
    immo_comm_state = 1;
    os_hook_power_on();
    uVar6 = os_worker_list_a();
    return uVar6;
  }
  if ((((fuel_options & 1) == 0) && (cVar1 = pwr_shutdown_hold, cVar1 != '\0')) ||
     (bVar7 = pwr_shutdown_hold,
     (short)((ushort)pwr_mod_param_0346 - (ushort)DAT_108144) < (short)(ushort)bVar7)) {
    uVar6 = immo_comm_flags;
    immo_comm_flags = uVar6 | 0x200;
  }
  else {
    uVar6 = immo_comm_flags;
    immo_comm_flags = uVar6 & 0xfdff;
  }
  cVar1 = pwr_run_delay;
  if (cVar1 == '\0') {
    uVar5 = reset_count_c;
    uVar5 = lib_add_u8_sat(uVar5,1);
    reset_count_c = uVar5;
  }
  bVar7 = pwr_run_delay;
  if (bVar7 != 0) {
    cVar1 = pwr_cycle_counter;
    if (((cVar1 != '\0') && (uVar6 = immo_comm_flags, (uVar6 & 0x200) != 0)) &&
       (uVar6 = immo_comm_flags, (uVar6 & 0x100) == 0)) {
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



//////// nvm_write_guard_clear @ 128a24  size 16
// callers: 1387c6

/* [high/b21] [high/nvm] clears flash write-in-progress guard E7B6/E7B7 */

void nvm_write_guard_clear(void)

{
  lib_store_pair_93_b(0xe7b6,0xe7b7,0);
  return;
}



//////// nvm_write_guard_check @ 128a34  size 20
// callers: 138cee 1387c6

/* [high/b21] [high/nvm] checks guard E7B6/E7B7, returns value<<8|carry */

ushort nvm_write_guard_check(void)

{
  ushort uVar1;
  byte extraout_RH4;
  
  lib_check_pair_93_b(0xe7b6,0xe7b7);
  uVar1 = PSW;
  return (ushort)extraout_RH4 << 8 | (uVar1 & 0x40) >> 6;
}



//////// afterrun_poweroff_check @ 128a48  size 26
// callers: 139484

/* [med/b21] [med/os] after-run timer E057 (cal 0x9E3); calls os_power_off when power gone and timer
   expires */

char afterrun_poweroff_check(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = DAT_00fd5c;
  if ((uVar1 & 0x200) == 0) {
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



//////// pump_handler_powerdown @ 128a62  size 12
// callers: 12c516

/* [high/e3_e] init-list hook: clear pump-prime flag FD18.A, pump_off 0x128B46, pump_relay_output
   0x11FF4C (= E2 0x128E5A, reported new by the port) */

void pump_handler_powerdown(void)

{
  ushort uVar1;
  
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xfbff;
  pump_off();
  pump_relay_output();
  return;
}



//////// pump_handler_powerdown2 @ 128a6e  size 26
// callers: 12c4ac

/* [high/e3_e] key-off hook: if FD18.A clear it and stop pump, else stop pump unless
   immo_status_word.15; push pump output (= E2 0x128E66, reported new by the port) */

void pump_handler_powerdown2(void)

{
  ushort uVar1;
  
  uVar1 = immo_comm_flags;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = immo_status_word;
    if ((uVar1 & 0x8000) == 0) {
      pump_off();
    }
  }
  else {
    uVar1 = immo_comm_flags;
    immo_comm_flags = uVar1 & 0xfbff;
    pump_off();
  }
  pump_relay_output();
  return;
}



//////// pump_keyon_prime @ 128a88  size 44
// callers: 12c3ca

/* [med/b21] [med/sensors_idle_ac] key-on: main relay on, fuel pump prime cal 0x9E5 */

void pump_keyon_prime(void)

{
  ushort uVar1;
  
  main_relay_on();
  uVar1 = DAT_00fdd8;
  if (((((uVar1 & 2) == 0) && (uVar1 = DAT_00fdd8, (uVar1 & 1) != 0)) &&
      (uVar1 = eng_throttle_flags, (uVar1 & 0x40) != 0)) &&
     (uVar1 = DAT_00fd8c, (uVar1 & 0x1000) == 0)) {
    uVar1 = immo_comm_flags;
    immo_comm_flags = uVar1 | 0x400;
    pump_on_for(DAT_1087e2);
  }
  else {
    pump_on_for(8);
  }
  pump_relay_output();
  return;
}



//////// pump_handler_run @ 128ab4  size 38
// callers: 12c5d8

/* [med/b21] [med/sensors_idle_ac] run-state pump hook, immo-gated (FUN_13d960) */

void pump_handler_run(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xfbff;
  if (((immo_option_byte & 0x20) == 0) || (cVar2 = immo_alt_is_authorized(), cVar2 != '\0')) {
    pump_off();
  }
  else {
    pump_on_for(8);
  }
  pump_relay_output();
  return;
}



//////// pump_prime_req_latch @ 128ada  size 16
// callers: 12c69a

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



//////// main_relay_off_wrap @ 128aea  size 6
// callers: 

/* [high/b21] [high/sensors_idle_ac] wrapper -> main_relay_output(0), no callers */

void main_relay_off_wrap(void)

{
  main_relay_off();
  return;
}



//////// pump_relay_logic @ 128af0  size 86
// callers: 139276

/* [med/b21] [med/sensors_idle_ac] fuel pump run timer E00A / RPM condition */

void pump_relay_logic(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  bVar1 = eng_speed_rpm32;
  if (bRam1087e1 < bVar1) {
    uVar2 = immo_comm_flags;
    immo_comm_flags = uVar2 & 0xfbff;
    uVar2 = DAT_00fdd8;
    DAT_00fdd8 = uVar2 | 2;
    uVar2 = DAT_00fdd8;
    DAT_00fdd8 = uVar2 & 0xfffe;
  }
  uVar2 = immo_notauth_lamp_flag;
  if ((uVar2 & 0x2000) != 0) {
    pump_on_for(1);
  }
  cVar3 = pump_timer;
  if (cVar3 == '\0') {
    uVar2 = immo_comm_flags;
    immo_comm_flags = uVar2 & 0xfbff;
    pump_off();
  }
  if (((immo_option_byte & 0x20) == 0) || (cVar3 = immo_alt_is_authorized(), cVar3 == '\0')) {
    uVar2 = eng_throttle_flags;
    if (((uVar2 & 0x80) != 0) && (uVar2 = immo_status_word, (uVar2 & 0x8000) != 0)) {
      pump_on_for(8);
    }
  }
  else {
    uVar2 = immo_comm_flags;
    if ((uVar2 & 0x400) == 0) {
      pump_off();
    }
  }
  pump_relay_output();
  return;
}



//////// pump_off @ 128b46  size 8
// callers: 128af0 128ab4 128a6e 128a62

/* [high/b21] [high/sensors_idle_ac] pump_timer E00A=0, clear FD70.14 */

void pump_off(void)

{
  ushort uVar1;
  
  pump_timer = 0;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xbfff;
  return;
}



//////// pump_on_for @ 128b4e  size 20
// callers: 128af0 128ab4 128a88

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



//////// main_relay_off @ 128b62  size 8
// callers: 128aea

/* [high/b21] [high/sensors_idle_ac] main_relay_output(0) */

void main_relay_off(void)

{
  main_relay_output(0);
  return;
}



//////// main_relay_on @ 128b6a  size 8
// callers: 128a88

/* [high/b21] [high/sensors_idle_ac] main_relay_output(1) */

void main_relay_on(void)

{
  main_relay_output(1);
  return;
}



//////// stub_empty_128f6a @ 128b72  size 2
// callers: 

/* [high/b21] [high/os] empty RET stub, no callers */

void stub_empty_128f6a(void)

{
  return;
}



//////// ign_transient_reset_wrap1 @ 128b74  size 6
// callers: 12c3ca

/* [high/b21] [high/ignition] wrapper -> FUN_1294CE ign transient reset */

void ign_transient_reset_wrap1(void)

{
  ign_transient_reset();
  return;
}



//////// stub_empty_128f72 @ 128b7a  size 2
// callers: 12c4ac

/* [high/b21] [high/os] empty RET stub hook */

void stub_empty_128f72(void)

{
  return;
}



//////// ign_transient_reset_wrap2 @ 128b7c  size 6
// callers: 12c5e8

/* [high/b21] [high/ignition] wrapper -> FUN_1294CE ign transient reset */

void ign_transient_reset_wrap2(void)

{
  ign_transient_reset();
  return;
}



//////// antijerk_fault_cnt_clear @ 128b82  size 26
// callers: 12c6ca

/* [med/b21] [med/ignition] clears anti-jerk fault accumulators E64F/E650 on init code 0/5/2 */

void antijerk_fault_cnt_clear(short param_1)

{
  ushort uVar1;
  
  if (((param_1 == 0) || (param_1 == 5)) ||
     ((param_1 == 2 && (uVar1 = DAT_00fdde, (uVar1 & 0x80) != 0)))) {
    ign_antijerk_fault_cnt_pos = 0;
    ign_antijerk_fault_cnt_neg = 0;
  }
  return;
}



//////// ign_antijerk_calc @ 128b9c  size 444
// callers: 13932a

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
  
  Ram00e5be = 0;
  Ram00e5c0 = 0;
  ign_transient_base = 0;
  uVar6 = ign_transient_offset_out;
  uVar7 = lib_sub_u16_to_s16_sat(uVar6,0);
  ign_transient_delta = uVar7;
  if ((ign_final_mode_opts & 2) == 0) {
    uVar1 = DAT_00fd6e;
    if ((uVar1 & 0x80) == 0) {
      ign_antijerk_corr_2 = ign_transient_neutral;
      ign_antijerk_integ_dn_val = 0;
      ign_antijerk_integ_up_val = 0;
    }
    else {
      uVar6 = ign_transient_load;
      uVar6 = lib_interp1d_u8_equidistant(0x8fa,0x5dac,uVar6);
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
    uVar6 = lib_interp1d_u8_equidistant(0x8fa,0x5dac,uVar6);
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
  stub_ret_11ff94(uVar7);
  uVar1 = immo_comm_flags;
  if ((uVar1 & 0x4000) != 0) {
    sVar8 = ign_transient_delta;
    if (sVar8 < 0) {
      sVar8 = ign_transient_delta;
      sVar8 = -sVar8;
    }
    else {
      sVar8 = ign_transient_delta;
    }
    if ((((short)(ushort)ign_antijerk_fault_mag_thr < sVar8) &&
        (uVar1 = DAT_00fd90, (uVar1 & 0x40) == 0)) && (uVar1 = DAT_00fd8e, (uVar1 & 0x2000) == 0)) {
      uVar1 = immo_comm_flags;
      immo_comm_flags = uVar1 | 0x2000;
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
      uVar1 = immo_comm_flags;
      immo_comm_flags = uVar1 & 0xdfff;
    }
  }
  return;
}



//////// ign_transient_enable_eval @ 128d58  size 712
// callers: 139484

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
  
  uVar7 = sys_mode_fd1e;
  if ((uVar7 & 1) == 0) {
    uVar7 = immo_comm_flags;
    immo_comm_flags = uVar7 & 0xefff;
    uVar7 = immo_comm_flags;
    immo_comm_flags = uVar7 & 0xf7ff;
    goto LAB_128f48;
  }
  uVar7 = DAT_00fd3a;
  if ((uVar7 & 0x800) == 0) {
    uVar4 = crank_rpm_axis;
    uVar1 = load_air_charge;
    uVar4 = lib_interp2d_u8_equidistant(0x8a9,0x5db1,uVar4,uVar1);
    uVar1 = ign_altmode_load_mult;
    unaff_RL6 = lib_mul_u8_q7_sat(uVar4,uVar1);
  }
  else {
    unaff_RL6 = ign_altmode_load_default;
  }
  if (((((cfg_opt_013b & 0x20) == 0) || (uVar7 = immo_comm_flags, (uVar7 & 0x4000) == 0)) ||
      (uVar7 = immo_comm_flags, (uVar7 & 0x1000) != 0)) ||
     ((uVar7 = fuel_start_flags, (uVar7 & 0x400) == 0 ||
      (bVar3 = sens_coolant,
      (ushort)bVar3 <= (ushort)ign_altmode_coolant_thr + (ushort)ign_altmode_coolant_hyst)))) {
LAB_128e7c:
    uVar7 = immo_comm_flags;
    if ((uVar7 & 0x1000) != 0) {
      if ((((cfg_opt_013b & 0x20) != 0) && (uVar7 = fuel_start_flags, (uVar7 & 0x400) != 0)) &&
         ((bVar3 = sens_coolant, ign_altmode_coolant_thr < bVar3 &&
          (bVar3 = sens_iat, ign_altmode_iat_thr < bVar3)))) {
        uVar1 = crank_rpm_axis;
        bVar5 = lib_interp1d_u8_equidistant(0x898,0x5dac,uVar1);
        bVar3 = sens_tps_rel;
        if (((((bVar3 <= bVar5) &&
              (uVar7 = adc_batt_filt, (ushort)ign_altmode_batt_thr <= uVar7 >> 8)) &&
             (uVar7 = eng_throttle_flags, (uVar7 & 0x20) == 0)) &&
            ((bVar3 = load_baro_inv, bVar3 < ign_altmode_baro_limit &&
             ((((bVar3 = vss_nv_ratio, bVar3 <= ign_altmode_vssratio_limit &&
                (bVar3 = vss_speed, ign_altmode_speed_thr <= bVar3)) ||
               (uVar7 = DAT_00fd8c, (uVar7 & 0x80) != 0)) &&
              ((ign_altmode_load_thr < unaff_RL6 &&
               ((uVar7 = DAT_00fd8c, (uVar7 & 0x800) == 0 ||
                (uVar7 = diag_fault_flags, (uVar7 & 0x800) == 0)))))))))) &&
           (((uVar7 = DAT_00fd8c, (uVar7 & 0x400) == 0 ||
             (uVar7 = diag_fault_flags, (uVar7 & 0x400) == 0)) &&
            ((((uVar7 = DAT_00fd8c, (uVar7 & 0x1000) == 0 ||
               (uVar7 = diag_fault_flags, (uVar7 & 0x1000) == 0)) &&
              ((((uVar7 = DAT_00fd8c, (uVar7 & 0x2000) == 0 ||
                 (uVar7 = diag_fault_flags, (uVar7 & 0x2000) == 0)) &&
                (((uVar7 = DAT_00fd8e, (uVar7 & 0x2000) == 0 &&
                  (uVar7 = DAT_00fddc, (uVar7 & 0x2000) == 0)) &&
                 (uVar7 = DAT_00fde8, (uVar7 & 0x2000) == 0)))) &&
               ((uVar7 = DAT_00fd90, (uVar7 & 0x40) == 0 &&
                (uVar7 = DAT_00fdec, (uVar7 & 0x40) == 0)))))) &&
             ((uVar7 = DAT_00fd90, (uVar7 & 0x80) == 0 && (uVar7 = DAT_00fdec, (uVar7 & 0x80) == 0))
             )))))) goto LAB_128f3a;
      }
      uVar7 = immo_comm_flags;
      immo_comm_flags = uVar7 & 0xf7ff;
    }
  }
  else {
    uVar1 = crank_rpm_axis;
    uVar7 = lib_interp1d_u8_equidistant(0x898,0x5dac,uVar1);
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
          (uVar7 = DAT_00fd8c, (uVar7 & 0x80) == 0)))))) ||
       (((((ushort)unaff_RL6 <= (ushort)ign_altmode_load_thr + (ushort)ign_altmode_load_hyst ||
          (uVar7 = DAT_00fd8c, (uVar7 & 0x800) != 0)) || (uVar7 = DAT_00fd8c, (uVar7 & 0x400) != 0))
        || (((uVar7 = DAT_00fd8c, (uVar7 & 0x1000) != 0 ||
             (uVar7 = DAT_00fd8c, (uVar7 & 0x2000) != 0)) ||
            ((uVar7 = DAT_00fd8e, (uVar7 & 0x2000) != 0 ||
             ((((uVar7 = DAT_00fd90, (uVar7 & 0x40) != 0 ||
                (uVar7 = DAT_00fde8, (uVar7 & 0x2000) != 0)) ||
               (uVar7 = DAT_00fdec, (uVar7 & 0x40) != 0)) ||
              ((uVar7 = DAT_00fd90, (uVar7 & 0x80) != 0 || (uVar7 = DAT_00fdec, (uVar7 & 0x80) != 0)
               ))))))))))) goto LAB_128e7c;
    uVar7 = immo_comm_flags;
    immo_comm_flags = uVar7 | 0x800;
  }
LAB_128f3a:
  uVar7 = DAT_00fd10;
  if (((uVar7 & 0x4000) == 0) || (uVar7 = immo_comm_flags, (uVar7 & 0x800) == 0)) {
    uVar7 = immo_comm_flags;
    immo_comm_flags = uVar7 & 0xefff;
  }
  else {
    uVar7 = immo_comm_flags;
    immo_comm_flags = uVar7 | 0x1000;
  }
LAB_128f48:
  uVar7 = immo_comm_flags;
  if (((uVar7 & 0x1000) == 0) || (uVar7 = DAT_00fd3a, (uVar7 & 0x400) != 0)) {
    uVar7 = DAT_00fd6e;
    DAT_00fd6e = uVar7 & 0xff7f;
    ign_transient_load = 0;
    uVar7 = DAT_00fd3a;
    if ((uVar7 & 0x400) == 0) {
      uVar7 = immo_comm_flags;
      immo_comm_flags = uVar7 & 0xefff;
    }
    else {
      uVar7 = immo_comm_flags;
      immo_comm_flags = uVar7 | 0x1000;
    }
  }
  else {
    uVar7 = DAT_00fd6e;
    DAT_00fd6e = uVar7 | 0x80;
    ign_transient_load = unaff_RL6;
  }
  if ((ign_final_mode_opts & 2) != 0) {
    ign_transient_load = ign_transient_load_forced;
  }
  cVar6 = ign_transient_load;
  if ((cVar6 == '\0') && (uVar7 = immo_comm_flags, (uVar7 & 0x2000) == 0)) {
    uVar1 = ign_transient_hold_cnt;
    lib_sub_u8_floor0(uVar1,1);
    ign_transient_hold_cnt = extraout_RL4;
    if ((extraout_RL4 == '\0') &&
       (((uVar7 = DAT_00fd8e, (uVar7 & 0x2000) == 0 && (uVar7 = DAT_00fd90, (uVar7 & 0x40) == 0)) &&
        (uVar7 = DAT_00fdde, (uVar7 & 0x40) == 0)))) {
      uVar1 = ign_transient_base;
      ign_transient_base_latched = uVar1;
      uVar7 = immo_comm_flags;
      immo_comm_flags = uVar7 | 0x4000;
    }
  }
  else {
    ign_transient_hold_cnt = ign_transient_hold_init;
  }
  uVar7 = immo_comm_flags;
  if ((uVar7 & 0x4000) == 0) {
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
  uVar7 = DAT_00fd6e;
  if ((uVar7 & 0x80) == 0) {
    ign_adv_offset_target = 0;
  }
  else {
    uVar7 = DAT_00fd3a;
    if ((uVar7 & 0x800) == 0) {
      uVar4 = crank_rpm_axis;
      uVar1 = load_air_charge;
      cVar6 = lib_interp2d_u8_equidistant(0x7e3,0x5db1,uVar4,uVar1);
      ign_adv_offset_target = cVar6;
    }
    else {
      ign_adv_offset_target = ign_adv_offset_altmode_val;
      cVar6 = ign_adv_offset_altmode_val;
    }
  }
  return cVar6;
}



//////// fuel_corr_e352 @ 129020  size 130
// callers: 1393f4

/* [low/b21] [low/fuel] ramped base-fuel correction E352 (map 0x0A3A, rate 0x0A8C) */

void fuel_corr_e352(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined2 uVar6;
  
  uVar3 = DAT_00fd6e;
  if ((uVar3 & 0x80) == 0) {
    fuel_corr_e352_byte = fuel_corr_e352_default;
  }
  else {
    uVar3 = DAT_00fd40;
    if ((uVar3 & 8) == 0) {
      uVar2 = crank_rpm_axis;
      uVar4 = load_air_charge;
      uVar4 = lib_interp2d_u8_equidistant(0x837,0x5db1,uVar2,uVar4);
      fuel_corr_e352_byte = uVar4;
    }
    else {
      uVar4 = fuel_corr_e352_hold;
      fuel_corr_e352_byte = uVar4;
    }
  }
  uVar3 = sys_mode_fd1e;
  if ((uVar3 & 1) == 0) {
    fuel_corr_e352 = (ushort)fuel_corr_e352_default << 8;
  }
  else {
    uVar3 = DAT_00fd40;
    if ((uVar3 & 8) == 0) {
      uVar4 = crank_rpm_axis;
      bVar5 = lib_interp1d_u8_equidistant(0x889,0x5dac,uVar4);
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



//////// ign_adv_offset_filter @ 1290a2  size 52
// callers: 139148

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



//////// ign_transient_reset @ 1290d6  size 50
// callers: 128b74 128b7c

/* [med/b21] [med/ignition] resets soft-transition/anti-jerk state to neutral (E354=cal 0x273A,
   clear FD72.7/FD1E 8-11) */

void ign_transient_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd6e;
  DAT_00fd6e = uVar1 & 0xff7f;
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xf7ff;
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xefff;
  ign_adv_offset_target = 0;
  fuel_corr_e352 = (ushort)fuel_corr_e352_default << 8;
  ign_antijerk_corr_2 = ign_transient_neutral;
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xdfff;
  ign_transient_hold_cnt = ign_transient_hold_init;
  uVar1 = DAT_00fd90;
  DAT_00fd90 = uVar1 & 0xffbf;
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xbfff;
  stub_ret_11ff94(ign_transient_neutral);
  return;
}



//////// ign_antijerk_integ_up @ 129108  size 142
// callers: 128b9c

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
      uVar1 = lib_interp1d_u8_equidistant(0x90e,0x5dac,uVar1);
      ign_antijerk_gain_up = uVar1;
      sVar3 = ign_transient_delta;
      sVar3 = lib_mul_s16_u16_sat(uVar1,-(ushort)ign_antijerk_db_up - sVar3);
      ign_antijerk_integ_up_val = -sVar3;
    }
    else {
      uVar1 = sens_map;
      uVar1 = lib_interp1d_u8_equidistant(0x905,0x5dac,uVar1);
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



//////// ign_antijerk_integ_down @ 129196  size 178
// callers: 128b9c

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
        bVar3 = lib_interp1d_u8_equidistant(0x920,0x5dac,uVar1);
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
        bVar3 = lib_interp1d_u8_equidistant(0x917,0x5dac,uVar1);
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



//////// ign_run_state_reset @ 129248  size 82
// callers: 12c516

/* [med/b21] [med/ignition] run-state entry reset of ignition/transient flags; optional coil disable
   if cal 0x353.0 */

byte ign_run_state_reset(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = sys_mode_fd1e;
  sys_mode_fd1e = uVar2 & 0xfeff;
  if ((immo_option_byte & 0x20) == 0) {
    uVar3 = PSW;
    uVar2 = sys_mode_fd1e;
    sys_mode_fd1e = uVar2 & 0xf7ff | ((uVar3 & 8) >> 3 ^ 1) << 0xb;
  }
  uVar2 = immo_status_word;
  immo_status_word = uVar2 & 0x7fff;
  uVar2 = immo_comm_flags;
  immo_comm_flags = uVar2 & 0x7fff;
  crank_run_state = 0;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 | 0x2000;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0xbfff;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0x7fff;
  uVar2 = sys_mode_fd1e;
  sys_mode_fd1e = uVar2 & 0xfffe;
  uVar2 = sys_mode_fd1e;
  sys_mode_fd1e = uVar2 & 0xfffd;
  uVar2 = sys_mode_fd1e;
  sys_mode_fd1e = uVar2 & 0xfff7;
  uVar2 = sys_mode_fd1e;
  sys_mode_fd1e = uVar2 & 0xfffb;
  load_adapt_state = 0;
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 | 2;
  bVar1 = out_enable_nibble;
  out_enable_nibble = bVar1 | 0xf0;
  if ((ign_fixed_adv_override_opt & 1) != 0) {
    uVar2 = DAT_00fd5a;
    DAT_00fd5a = uVar2 & 0xbfff;
    uVar2 = DAT_00fd5a;
    if ((uVar2 & 0x2000) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 & 0xfdff;
    }
    uVar2 = DAT_00fd5c;
    DAT_00fd5c = uVar2 & 0xfffe;
    uVar2 = DAT_00fd5a;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 & 0xfeff;
    }
  }
  return ign_fixed_adv_override_opt & 1;
}



//////// out_p85_enable_on @ 12929a  size 22
// callers: 12c4ac

/* [med/b22] [med/out] drive aux output P8.5 high when cal 0x33f.5 set */

byte out_p85_enable_on(void)

{
  ushort uVar1;
  
  if ((out_p85_option & 0x20) != 0) {
    uVar1 = DAT_00fd6e;
    DAT_00fd6e = uVar1 & 0xfffd;
    uVar1 = DAT_00fd58;
    DAT_00fd58 = uVar1 | 0x400;
    uVar1 = DAT_00fd58;
    if ((uVar1 & 0x200) == 0) {
      uVar1 = P8;
      P8 = uVar1 | 0x20;
    }
  }
  return out_p85_option & 0x20;
}



//////// crank_run_reinit @ 1292b0  size 26
// callers: 12c3ca

/* [med/b22] [med/crank_isr] re-init run state after restart: arm FD1E.14, exit fuel cut, clear
   substate */

void crank_run_reinit(void)

{
  ushort uVar1;
  
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 | 2;
  fuel_cut_exit();
  fuel_cut_substate_clear();
  uVar1 = sys_mode_fd1e;
  sys_mode_fd1e = uVar1 & 0xfffb;
  crank_run_inhibit_code();
  crank_e00c_flag = crank_e00c_init;
  return;
}



//////// crank_run_reinit_outputs @ 1292ca  size 22
// callers: 12c5e8

/* [med/b22] [med/crank_isr] reset-list variant of crank_run_reinit, forces output nibble F730=0xf0
    */

void crank_run_reinit_outputs(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 | 2;
  fuel_cut_exit();
  fuel_cut_substate_clear();
  uVar2 = fuel_cut_flags;
  fuel_cut_flags = uVar2 & 0xfbff;
  bVar1 = out_enable_nibble;
  out_enable_nibble = bVar1 | 0xf0;
  return;
}



//////// nvm_fdd2_clear_variant @ 1292e0  size 34
// callers: 138da6 1389f6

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



//////// engine_run_gate @ 129302  size 774
// callers: 139276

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
    uVar5 = sys_mode_fd1e;
    if ((uVar5 & 0x100) == 0) {
      if (bVar7) {
        crank_init();
        uVar5 = sys_mode_fd1e;
        if ((uVar5 & 2) != 0) {
          sVar2 = crank_run_state;
          if (sVar2 == 0x30) {
            uVar5 = ff_capture_flags;
            ff_capture_flags = uVar5 | 0x40;
            uVar5 = immo_notauth_lamp_flag;
            if ((uVar5 & 0x2000) == 0) {
              bVar9 = out_enable_nibble;
              out_enable_nibble = bVar9 | 0xf0;
            }
          }
          crank_run_state = 0x20;
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 & 0xdfff;
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 | 0x4000;
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 & 0x7fff;
          uVar5 = sys_mode_fd1e;
          sys_mode_fd1e = uVar5 & 0xfffe;
          uVar5 = sys_mode_fd1e;
          sys_mode_fd1e = uVar5 & 0xfffd;
          crank_run_rearm();
        }
        crank_timers_disable();
        uVar5 = sys_mode_fd1e;
        if (((uVar5 & 0x800) == 0) && (uVar1 != 0)) {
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
    uVar5 = sys_mode_fd1e;
    sys_mode_fd1e = uVar5 & 0xfeff | ((uVar6 & 8) >> 3 ^ 1) << 8;
    uVar5 = sys_mode_fd1e;
    sys_mode_fd1e = uVar5 & 0xf7ff | uVar1 << 0xb;
  }
  if (((immo_option_byte & 0x20) != 0) || (!bVar7)) {
    uVar1 = DAT_00fd30;
    if ((uVar1 & 0x8000) != 0) {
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
    uVar5 = sys_mode_fd1e;
    if ((uVar5 & 2) == 0) {
      uVar5 = sync_status;
      if ((uVar5 & 0x100) != 0) {
        crank_run_state = 0x10;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xdfff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xbfff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 | 0x8000;
        uVar5 = sys_mode_fd1e;
        sys_mode_fd1e = uVar5 & 0xfffe;
        uVar5 = sys_mode_fd1e;
        sys_mode_fd1e = uVar5 | 2;
      }
    }
    else if (uVar1 == 0) {
      sVar2 = crank_run_state;
      if ((sVar2 == 0x10) && (bVar9 = eng_speed_rpm32, crank_run_confirm_rpm < bVar9)) {
        crank_run_state = 0x30;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xdfff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xbfff;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0x7fff;
        uVar5 = sys_mode_fd1e;
        sys_mode_fd1e = uVar5 | 1;
      }
    }
    else {
      sVar2 = crank_run_state;
      if (sVar2 == 0x10) {
        cVar8 = crank_state_flag;
        if (cVar8 == '\0') {
          uVar5 = fuel_cut_flags;
          fuel_cut_flags = uVar5 | 1;
        }
      }
      else {
        sVar2 = crank_run_state;
        if ((sVar2 == 0x30) && (cVar8 = crank_state_flag, cVar8 == '\0')) {
          uVar5 = eng_throttle_flags;
          if (((uVar5 & 0x80) == 0) || (uVar5 = sys_mode_fd1e, (uVar5 & 0x2000) != 0)) {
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
      fuel_cut_flags = uVar5 & 0xdfff;
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 | 0x4000;
      uVar5 = fuel_cut_flags;
      fuel_cut_flags = uVar5 & 0x7fff;
      uVar5 = sys_mode_fd1e;
      sys_mode_fd1e = uVar5 & 0xfffe;
      uVar5 = sys_mode_fd1e;
      sys_mode_fd1e = uVar5 & 0xfffd;
      crank_run_rearm();
    }
    uVar5 = immo_notauth_lamp_flag;
    if ((uVar5 & 0x2000) == 0) {
      sVar2 = crank_run_state;
      if (sVar2 == 0x30) {
        uVar5 = ssc_state_flags;
        if ((uVar5 & 0x4000) == 0) {
          bVar9 = out_enable_nibble;
          out_enable_nibble = bVar9 & 0xf;
        }
      }
      else {
        uVar5 = ssc_state_flags;
        if ((uVar5 & 0x4000) != 0) {
          bVar9 = out_enable_nibble;
          out_enable_nibble = bVar9 | 0xf0;
        }
      }
    }
    else {
      uVar5 = ssc_state_flags;
      if ((uVar5 & 0x4000) == 0) {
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
        uVar5 = sys_mode_fd1e;
        sys_mode_fd1e = uVar5 & 0xfff7;
      }
      uVar5 = sys_mode_fd1e;
      sys_mode_fd1e = uVar5 & 0xfffb;
      load_adapt_state = 0;
    }
    else if (sVar2 == 0x10) {
      uVar5 = ff_capture_flags;
      ff_capture_flags = uVar5 & 0xffbf;
      uVar5 = sys_mode_fd1e;
      sys_mode_fd1e = uVar5 | 4;
      load_adapt_state = crank_state_timer_init;
      uVar5 = DAT_00fd22;
      if ((uVar5 & 0x800) != 0) {
        uVar5 = sys_mode_fd1e;
        sys_mode_fd1e = uVar5 & 0xfff7;
      }
      bVar9 = eng_speed_rpm32;
      if (crank_run_rpm_thr <= bVar9) {
        uVar5 = ff_capture_flags;
        ff_capture_flags = uVar5 & 0xfeff;
        uVar5 = ff_capture_flags;
        ff_capture_flags = uVar5 & 0xff7f;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xfffe;
        uVar5 = sys_mode_fd1e;
        sys_mode_fd1e = uVar5 & 0xdfff;
      }
    }
    else if (sVar2 == 0x30) {
      uVar5 = DAT_00fd22;
      if ((uVar5 & 0x800) != 0) {
        uVar5 = sys_mode_fd1e;
        sys_mode_fd1e = uVar5 & 0xfff7;
      }
      bVar9 = eng_speed_rpm32;
      if (bVar9 < crank_run_rpm_thr) {
        uVar5 = eng_throttle_flags;
        if ((uVar5 & 0x80) == 0) {
          uVar5 = sys_mode_fd1e;
          sys_mode_fd1e = uVar5 | 0x2000;
        }
      }
      else {
        uVar5 = ff_capture_flags;
        ff_capture_flags = uVar5 & 0xfeff;
        uVar5 = ff_capture_flags;
        ff_capture_flags = uVar5 & 0xff7f;
        uVar5 = fuel_cut_flags;
        fuel_cut_flags = uVar5 & 0xfffe;
        uVar5 = sys_mode_fd1e;
        sys_mode_fd1e = uVar5 & 0xdfff;
      }
      uVar5 = sys_mode_fd1e;
      sys_mode_fd1e = uVar5 | 4;
      load_adapt_state = crank_state_timer_init;
    }
    else if (sVar2 == 0x20) {
      crank_restart_permit();
    }
    uVar5 = DAT_00fd30;
    if (((uVar5 & 0x8000) == 0) && ((uVar1 != 0 || (uVar1 = DAT_00fd32, (uVar1 & 1) != 0)))) {
      crank_init();
    }
  }
  if (bVar7) {
    uVar1 = DAT_00fd30;
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 & 0xfffe | uVar1 >> 0xf;
  }
  else {
    uVar1 = DAT_00fd30;
    if (((uVar1 & 0x8000) == 0) || (uVar1 = sync_status, (uVar1 & 0x80) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar5 = PSW;
    uVar1 = DAT_00fd32;
    DAT_00fd32 = uVar1 & 0xfffe | (uVar5 & 0x40) >> 6;
  }
  if ((immo_option_byte & 0x20) == 0) {
    uVar1 = eng_throttle_flags;
    if (((uVar1 & 0x80) != 0) && (bVar7)) {
      uVar1 = ff_capture_flags;
      ff_capture_flags = uVar1 | 0x200;
    }
    uVar1 = DAT_00fd14;
    if ((uVar1 & 0x100) != 0) {
      uVar1 = ff_capture_flags;
      ff_capture_flags = uVar1 & 0xfdff;
    }
  }
  bVar9 = ign_fixed_adv_override_opt & 1;
  if ((ign_fixed_adv_override_opt & 1) != 0) {
    uVar1 = boot_mode_bits;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = sys_mode_fd1e;
      sys_mode_fd1e = uVar1 & 0xff7f;
    }
    else {
      uVar1 = sys_mode_fd1e;
      sys_mode_fd1e = uVar1 | 0x80;
    }
    bVar9 = ign_fixed_adv_override_opt & 4;
    if ((ign_fixed_adv_override_opt & 4) != 0) {
      uVar1 = sync_status;
      if ((uVar1 & 0x1000) != 0) {
        uVar1 = sys_mode_fd1e;
        sys_mode_fd1e = uVar1 | 0x400;
      }
      uVar1 = sys_mode_fd1e;
      if ((uVar1 & 0x400) != 0) {
        uVar1 = DAT_00fd5c;
        DAT_00fd5c = uVar1 | 1;
        uVar1 = DAT_00fd5a;
        if ((uVar1 & 0x8000) == 0) {
          uVar1 = out_diag_state_a;
          out_diag_state_a = uVar1 | 0x100;
        }
      }
      uVar1 = sys_mode_fd1e;
      if ((uVar1 & 0x80) != 0) {
        uVar1 = DAT_00fd5a;
        DAT_00fd5a = uVar1 | 0x4000;
        uVar1 = DAT_00fd5a;
        if ((uVar1 & 0x2000) == 0) {
          uVar1 = out_diag_state_a;
          out_diag_state_a = uVar1 | 0x200;
        }
      }
    }
  }
  return bVar9;
}



//////// ign_firstsync_crank_adv_latch @ 129608  size 36
// callers: 139148

/* [med/b22] [med/ignition] latch crank advance E00B at first sync, set FD1E.12, copy cyl index */

void ign_firstsync_crank_adv_latch(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = sync_status;
  if ((uVar1 & 0x800) != 0) {
    uVar2 = sens_coolant;
    uVar2 = lib_interp1d_u8_equidistant(0x92e,0x5dac,uVar2);
    ign_firstsync_crank_timer = uVar2;
  }
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 | 0x8000;
  uVar2 = crank_cyl_seg;
  ign_cyl_idx = uVar2;
  return;
}



//////// fuel_cut_logic @ 12962c  size 804
// callers: 13932a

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
  uVar9 = fuel_cut_flags;
  if (((uVar9 & 2) != 0) &&
     (((uVar9 = immo_comm_flags, (uVar9 & 0x8000) != 0 &&
       (cVar7 = ign_firstsync_crank_timer, cVar7 == '\0')) ||
      (bVar1 = eng_speed_rpm32, fuel_crank_exit_rpm32 < bVar1)))) {
    uVar9 = fuel_cut_flags;
    fuel_cut_flags = uVar9 & 0xfffd;
    uVar8 = sens_coolant;
    uVar8 = lib_interp1d_u8_equidistant(0x938,0x5dac,uVar8);
    fuel_cut_inhibit_timer = uVar8;
    fuel_fullload_crank_inhibit = fuel_fullload_crank_inhibit_init;
  }
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 4) == 0) {
    uVar9 = eng_throttle_flags;
    if (((uVar9 & 0x20) == 0) && (uVar9 = DAT_00fd4a, (uVar9 & 2) != 0)) {
      uVar9 = sys_mode_fd1e;
      sys_mode_fd1e = uVar9 | 0x10;
    }
    cVar7 = fuel_cut_closed_throttle(0);
    if ((cVar7 != '\0') && (cVar7 = fuel_cut_inhibit_timer, cVar7 == '\0')) {
      uVar9 = DAT_00fd8c;
      if (((uVar9 & 0x80) != 0) || (uVar9 = DAT_00fd8c, (uVar9 & 0x1000) != 0)) {
        bVar1 = idle_target_rpm32;
        bVar2 = eng_speed_rpm32;
        if ((ushort)bVar2 <= (ushort)bVar1 + (ushort)fuel_cut_min_rpm32_margin) goto LAB_129830;
      }
      uVar9 = DAT_00fd48;
      if ((((uVar9 & 1) != 0) && (uVar9 = DAT_00fd1e, (uVar9 & 0x8000) == 0)) &&
         (uVar9 = DAT_00fd1e, (uVar9 & 0x4000) == 0)) {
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
          uVar9 = fuel_cut_flags;
          fuel_cut_flags = uVar9 | 4;
          uVar9 = sys_mode_fd1e;
          sys_mode_fd1e = uVar9 & 0xffdf | (unaff_r9 & 1) << 5;
        }
      }
    }
  }
  else {
    cVar7 = fuel_cut_gear_invalid();
    if (((cVar7 == '\0') && (uVar9 = sys_mode_fd1e, (uVar9 & 0x20) == 0)) ||
       (uVar9 = DAT_00fd1e, (uVar9 & 0x8000) != 0)) {
      fuel_cut_exit();
    }
    else {
      cVar7 = fuel_cut_closed_throttle(1);
      if (cVar7 == '\0') {
        uVar9 = fuel_cut_flags;
        if ((uVar9 & 8) != 0) {
          uVar9 = fuel_cut_flags;
          fuel_cut_flags = uVar9 | 0x100;
          uVar9 = fuel_cut_flags;
          fuel_cut_flags = uVar9 | 0x200;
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
            (cVar7 = idle_rpm_error, (short)cVar7 <= (short)(ushort)fuel_cut_exit_e16c_thr)) &&
           ((uVar9 = DAT_00fd1e, (uVar9 & 0x8000) == 0 &&
            (uVar9 = DAT_00fd1e, (uVar9 & 0x4000) == 0)))) {
          uVar9 = sys_mode_fd1e;
          if ((uVar9 & 0x20) == 0) {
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
            uVar9 = sys_mode_fd1e;
            if ((uVar9 & 0x40) == 0) {
              bVar1 = sens_map;
              if (bVar1 < fuel_cut_map_max) {
                uVar9 = sys_mode_fd1e;
                sys_mode_fd1e = uVar9 | 0x40;
                uVar9 = DAT_00fd8c;
                if (((uVar9 & 0x1000) == 0) && (uVar9 = DAT_00fd8c, (uVar9 & 0x80) == 0)) {
                  fuel_cut_entry_delay = fuel_cut_entry_delay;
                }
                else {
                  fuel_cut_entry_delay = fuel_cut_entry_delay_alt;
                }
              }
            }
            else {
              uVar9 = fuel_cut_flags;
              if (((uVar9 & 8) == 0) && (cVar7 = fuel_cut_entry_delay, cVar7 == '\0')) {
                uVar9 = fuel_cut_flags;
                fuel_cut_flags = uVar9 | 8;
                uVar9 = sys_mode_fd1e;
                sys_mode_fd1e = uVar9 & 0xffef;
              }
            }
          }
          else {
            uVar9 = fuel_cut_flags;
            if ((uVar9 & 8) != 0) {
              uVar9 = fuel_cut_flags;
              fuel_cut_flags = uVar9 | 0x80;
              uVar9 = fuel_cut_flags;
              fuel_cut_flags = uVar9 | 0x40;
            }
            fuel_cut_exit();
          }
        }
        else {
          uVar9 = fuel_cut_flags;
          if ((uVar9 & 8) != 0) {
            uVar9 = fuel_cut_flags;
            fuel_cut_flags = uVar9 | 0x20;
            uVar9 = fuel_cut_flags;
            fuel_cut_flags = uVar9 | 0x10;
          }
          fuel_cut_exit();
        }
      }
    }
  }
LAB_129830:
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 4) == 0) {
    fuel_cut_state = 0;
  }
  else {
    uVar9 = sys_mode_fd1e;
    if ((uVar9 & 0x40) == 0) {
      fuel_cut_state = 0x10;
    }
    else {
      uVar9 = fuel_cut_flags;
      if ((uVar9 & 8) == 0) {
        fuel_cut_state = 0x20;
      }
      else {
        fuel_cut_state = 0x30;
      }
    }
  }
  uVar9 = fuel_cut_flags;
  if (((uVar9 & 0x2000) == 0) && (uVar9 = fuel_cut_flags, (uVar9 & 0x4000) == 0)) {
    bVar1 = sens_coolant;
    if ((fuel_coldstart_clt_thr < bVar1) && (cVar7 = fuel_coldstart_timer, cVar7 == '\0')) {
      uVar9 = can_status_flags;
      can_status_flags = uVar9 | 0x10;
      uVar9 = sys_mode_fd1e;
      sys_mode_fd1e = uVar9 | 0x200;
    }
  }
  else {
    uVar9 = can_status_flags;
    can_status_flags = uVar9 & 0xffef;
    uVar9 = sys_mode_fd1e;
    sys_mode_fd1e = uVar9 & 0xfdff;
    uVar8 = sens_coolant_at_start;
    uVar8 = lib_interp1d_u8_equidistant(0x959,0x5dac,uVar8);
    fuel_coldstart_timer = uVar8;
  }
  uVar9 = sys_mode_fd1e;
  if ((uVar9 & 0x200) == 0) {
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
  uVar4 = DAT_00fd4a;
  if ((uVar4 & 0x1000) == 0) {
    uVar4 = fuel_cut_flags;
    if ((uVar4 & 0x400) == 0) {
      uVar4 = crank_rpm_word;
      if (uVar9 < uVar4) {
        uVar4 = fuel_cut_flags;
        fuel_cut_flags = uVar4 | 0x400;
      }
    }
    else {
      uVar4 = crank_rpm_word;
      uVar5 = crank_rpm_word;
      if (uVar9 - fuel_revlim_hyst != uVar5 && uVar4 <= uVar9 - fuel_revlim_hyst) {
        uVar4 = fuel_cut_flags;
        fuel_cut_flags = uVar4 & 0xfbff;
      }
    }
  }
  else {
    uVar4 = crank_rpm_word;
    if (fuel_revlim_alt < uVar4) {
      uVar4 = fuel_cut_flags;
      fuel_cut_flags = uVar4 | 0x400;
    }
    else {
      uVar4 = crank_rpm_word;
      uVar5 = crank_rpm_word;
      if (fuel_revlim_alt - fuel_revlim_hyst != uVar5 && uVar4 <= fuel_revlim_alt - fuel_revlim_hyst
         ) {
        uVar4 = fuel_cut_flags;
        fuel_cut_flags = uVar4 & 0xfbff;
      }
    }
  }
  uVar4 = crank_rpm_word;
  if (uVar9 - fuel_revlim_warn < uVar4) {
    uVar9 = sys_mode_fd1e;
    sys_mode_fd1e = uVar9 | 0x1000;
  }
  else {
    uVar9 = sys_mode_fd1e;
    sys_mode_fd1e = uVar9 & 0xefff;
  }
  uVar9 = DAT_00fd8c;
  if ((uVar9 & 0x1000) == 0) {
    uVar9 = fuel_cut_flags;
    if ((((uVar9 & 2) == 0) || (bVar1 = sens_coolant, fuel_flood_clt_thr <= bVar1)) ||
       (uVar9 = eng_throttle_flags, (uVar9 & 0x40) == 0)) {
      uVar9 = fuel_cut_flags;
      fuel_cut_flags = uVar9 & 0xf7ff;
    }
    else {
      uVar9 = fuel_cut_flags;
      fuel_cut_flags = uVar9 | 0x800;
    }
  }
  else {
    uVar9 = fuel_cut_flags;
    fuel_cut_flags = uVar9 & 0xf7ff;
  }
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 0x1000) == 0) {
    cVar7 = fuel_fullload_detect(fuel_fullload_hyst);
    if (cVar7 != '\0') {
      uVar9 = fuel_cut_flags;
      fuel_cut_flags = uVar9 | 0x1000;
    }
  }
  else {
    cVar7 = fuel_fullload_detect(0);
    if (cVar7 == '\0') {
      uVar9 = fuel_cut_flags;
      fuel_cut_flags = uVar9 & 0xefff;
    }
  }
  return;
}



//////// out_p85_disable_logic @ 129950  size 56
// callers: 1393f4

/* [med/b22] [med/out] drive aux output P8.5 low near rev limit (FD22.9)/E00C; counterpart of
   out_p85_enable_on */

ushort out_p85_disable_logic(void)

{
  byte bVar1;
  ushort uVar2;
  ushort in_r4;
  
  uVar2 = DAT_00fd32;
  if ((uVar2 & 0x800) == 0) {
    in_r4 = out_p85_option & 0x20;
    if ((out_p85_option & 0x20) == 0) {
      uVar2 = DAT_00fd6e;
      DAT_00fd6e = uVar2 & 0xfffd;
    }
    else {
      uVar2 = eng_throttle_flags;
      if ((uVar2 & 0x80) != 0) {
        bVar1 = crank_e00c_flag;
        if ((bVar1 != 0) || (uVar2 = sys_mode_fd1e, in_r4 = 0, (uVar2 & 0x1000) != 0)) {
          uVar2 = DAT_00fd6e;
          DAT_00fd6e = uVar2 | 2;
          uVar2 = DAT_00fd58;
          DAT_00fd58 = uVar2 & 0xfbff;
          uVar2 = DAT_00fd58;
          if ((uVar2 & 0x200) == 0) {
            uVar2 = P8;
            P8 = uVar2 & 0xffdf;
            return (ushort)bVar1;
          }
          return (ushort)bVar1;
        }
      }
      uVar2 = DAT_00fd6e;
      DAT_00fd6e = uVar2 & 0xfffd;
      uVar2 = DAT_00fd58;
      DAT_00fd58 = uVar2 | 0x400;
      uVar2 = DAT_00fd58;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = P8;
        P8 = uVar2 | 0x20;
        return in_r4;
      }
    }
  }
  return in_r4;
}



//////// crank_run_rearm @ 129988  size 28
// callers: 129302

/* [med/b22] [med/crank_isr] on run-confirmed: clear immo/FD1E bits and re-run module reset list */

void crank_run_rearm(void)

{
  ushort uVar1;
  
  uVar1 = immo_status_word;
  immo_status_word = uVar1 & 0x7fff;
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0x7fff;
  out_ign_knock_off();
  uVar1 = eng_throttle_flags;
  if ((char)((uVar1 & 0x80) >> 7) == '\x01') {
    os_wrap_128ada_1377ac();
  }
  init_modules_list2();
  return;
}



//////// fuel_cut_gear_invalid @ 1299a4  size 34
// callers: 12962c

/* [med/b22] [med/fuel] returns 1 when gear not plausible (vss_nv_ratio out of band or FD90.7) */

undefined1 fuel_cut_gear_invalid(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  bVar1 = vss_nv_ratio;
  if (((fuel_cut_vss_ratio_max < bVar1) || (bVar1 = vss_nv_ratio, bVar1 < fuel_cut_vss_ratio_min))
     || (uVar2 = DAT_00fd8c, (uVar2 & 0x80) != 0)) {
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}



//////// fuel_cut_closed_throttle @ 1299c6  size 108
// callers: 12962c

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
      uVar4 = DAT_00fd8c;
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
    goto LAB_129a2a;
  }
  uVar4 = eng_throttle_flags;
  if ((uVar4 & 0x20) == 0) {
    uVar4 = DAT_00fd8c;
    if ((uVar4 & 0x1000) != 0) {
      bVar1 = sens_map;
      bVar2 = sens_map;
      if (bVar5 != bVar2 && bVar1 <= bVar5) goto LAB_1299fa;
    }
    unaff_r6 = 0;
  }
  else {
LAB_1299fa:
    unaff_r6 = 1;
  }
LAB_129a2a:
  return unaff_r6 & 0xff;
}



//////// fuel_cut_entry_check @ 129a32  size 56
// callers: 12962c

/* [med/fuel] coolant and RPM-above-idle entry test */

ushort fuel_cut_entry_check(ushort param_1,ushort param_2,ushort param_3)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = sens_coolant;
  if ((byte)param_1 < bVar1) {
    uVar2 = sys_mode_fd1e;
    if ((uVar2 & 0x10) == 0) {
LAB_129a50:
      bVar1 = idle_target_rpm32;
      param_1 = (ushort)bVar1 + (param_3 & 0xff);
      bVar1 = eng_speed_rpm32;
      if (bVar1 <= param_1) goto LAB_129a66;
    }
    else {
      bVar1 = idle_target_rpm32;
      param_1 = (ushort)bVar1 + (param_2 & 0xff);
      bVar1 = eng_speed_rpm32;
      if (bVar1 <= param_1) goto LAB_129a50;
    }
    param_1 = CONCAT11((char)(param_1 >> 8),1);
  }
  else {
LAB_129a66:
    param_1 = param_1 & 0xff00;
  }
  return param_1;
}



//////// fuel_cut_exit @ 129a6a  size 14
// callers: 12962c 1292ca 1292b0

/* [high/fuel] leave overrun cut */

void fuel_cut_exit(void)

{
  ushort uVar1;
  
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xfffb;
  uVar1 = sys_mode_fd1e;
  sys_mode_fd1e = uVar1 & 0xffbf;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xfff7;
  fuel_cut_state = 0;
  uVar1 = sys_mode_fd1e;
  sys_mode_fd1e = uVar1 & 0xffdf;
  return;
}



//////// fuel_cut_substate_clear @ 129a78  size 18
// callers: 1292ca 1292b0

/* [high/b22] [high/fuel] clear fuel-cut substep bits in FD20/FD22 */

void fuel_cut_substate_clear(void)

{
  ushort uVar1;
  
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xffef;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xffdf;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xffbf;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xff7f;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xfeff;
  uVar1 = fuel_cut_flags;
  fuel_cut_flags = uVar1 & 0xfdff;
  uVar1 = sys_mode_fd1e;
  sys_mode_fd1e = uVar1 & 0xffef;
  uVar1 = sys_mode_fd1e;
  sys_mode_fd1e = uVar1 & 0xffdf;
  return;
}



//////// fuel_fullload_detect @ 129a8a  size 218
// callers: 12962c

/* [med/fuel] full-load threshold E0CE (curves 0x0B7A/0x0B8E/0x0B66) vs E164 */

ushort fuel_fullload_detect(byte param_1)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  undefined1 uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar5 = DAT_00fd8c;
  if ((uVar5 & 0x200) == 0) {
    uVar4 = knk_retard_limp;
  }
  else {
    uVar4 = knk_fallback_retard;
  }
  cVar3 = ign_iat_corr;
  cVar3 = lib_sub_s8_offset_sat((short)cVar3,uVar4);
  lib_axis_save_x();
  uVar5 = lib_interp1d_u8(0x963);
  sVar6 = (((short)(cVar3 * 6 & 8U) >> 3) + (cVar3 * 6 >> 4)) * (uVar5 & 0xff);
  if (sVar6 < 0x80) {
    if (sVar6 < -0x80) {
      sVar6 = -0x80;
    }
  }
  else {
    sVar6 = 0x7f;
  }
  uVar5 = DAT_00fd4a;
  if ((uVar5 & 0x1000) == 0) {
    uVar4 = lib_interp1d_u8(0x977);
    uVar5 = lib_add_u8_s8_sat(uVar4,(short)(char)sVar6);
    fuel_fullload_thresh = (char)uVar5;
  }
  else {
    uVar4 = lib_interp1d_u8(0x98b);
    uVar5 = lib_add_u8_s8_sat(uVar4,(short)(char)sVar6);
    fuel_fullload_thresh = (char)uVar5;
  }
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x40) == 0) {
    bVar1 = fuel_fullload_thresh;
    uVar5 = (ushort)bVar1 + (ushort)param_1;
    bVar1 = load_map_pred;
    if (bVar1 <= uVar5) goto LAB_129b56;
  }
  cVar3 = fuel_fullload_crank_inhibit;
  uVar2 = uVar5 >> 8;
  uVar5 = uVar5 & 0xff00;
  if (cVar3 != '\0') {
    bVar1 = eng_speed_rpm32;
    uVar5 = CONCAT11((char)uVar2,bVar1);
    if (bVar1 < fuel_fullload_min_rpm) goto LAB_129b56;
  }
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x20) == 0) {
    return CONCAT11((char)(uVar5 >> 8),1);
  }
LAB_129b56:
  return uVar5 & 0xff00;
}



//////// crank_restart_permit @ 129b64  size 32
// callers: 129302

/* [med/b22] [med/crank_isr] set FD22.0 hot-restart permit when coolant in band and throttle closed
    */

void crank_restart_permit(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = sens_coolant;
  if ((((crank_restart_clt_lo < bVar1) && (bVar1 < crank_restart_clt_hi)) &&
      (uVar2 = DAT_00fd8c, (uVar2 & 0x800) == 0)) &&
     (uVar2 = eng_throttle_flags, (uVar2 & 0x20) != 0)) {
    uVar2 = sys_mode_fd1e;
    sys_mode_fd1e = uVar2 | 8;
    return;
  }
  uVar2 = sys_mode_fd1e;
  sys_mode_fd1e = uVar2 & 0xfff7;
  return;
}



//////// crank_run_inhibit_code @ 129b84  size 74
// callers: 12962c 1292b0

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



//////// dtc_clear_adapt_on_fault @ 129bce  size 152
// callers: 138da6 12c6ca

/* [high/g_prog12] clears adaptive block 0xE651 entries for faults set in 0xFDDA, via parallel
   tables 0x1120F6/0x112132/0x11216E */

void dtc_clear_adapt_on_fault(short param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  if (param_1 == 2) {
    for (uVar3 = 0; uVar3 < 0x3c; uVar3 = uVar3 + 1) {
      if ((*(byte *)((uint3)uVar3 + 0x1123e0) != 0xff) &&
         (((&diag_fault_flags)[*(byte *)((uint3)uVar3 + 0x11241c)] &
          *(ushort *)((uint3)(uVar3 << 1) + 0x112458)) != 0)) {
        (&dtc2_fault_counter)[(ushort)*(byte *)((uint3)uVar3 + 0x1123e0)] = 0;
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



//////// dtc2_cycle_maturation @ 129c66  size 290
// callers: 12c3ca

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
  
  uVar6 = DAT_00fd92;
  bVar5 = (uVar6 & 1) != 0;
  uVar6 = DAT_00fd92;
  if ((uVar6 & 2) != 0) {
    bVar5 = bVar5 | 2;
  }
  uVar6 = DAT_00fd92;
  if ((uVar6 & 4) != 0) {
    bVar5 = bVar5 | 4;
  }
  dtc2_selftest_timer_a = 0;
  dtc2_selftest_timer_b = 0;
  uVar6 = sys_mode_fd1e;
  sys_mode_fd1e = uVar6 & 0x7fff;
  uVar6 = DAT_00fd1e;
  DAT_00fd1e = uVar6 & 0xfffe;
  cks_memcheck_flags = 0x1000;
  uVar6 = DAT_00fd1e;
  DAT_00fd1e = uVar6 | 2;
  uVar6 = DAT_00fd1e;
  DAT_00fd1e = uVar6 & 0xfffb;
  uVar6 = DAT_00fd1e;
  DAT_00fd1e = uVar6 & 0xfff7;
  uVar6 = DAT_00fd1e;
  DAT_00fd1e = uVar6 & 0xffef;
  for (uVar6 = 0; uVar6 < 5; uVar6 = uVar6 + 1) {
    *(undefined2 *)((int3)&DAT_00fd8c + (uint3)(uVar6 << 1)) = 0;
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
      uVar2 = (ushort)*(byte *)((uint3)uVar7 + 0x1123e0);
      if ((uVar2 != 0xff) && (uVar1 = uVar2 * 2 + 0x9aa, *(char *)((uint3)uVar1 + 0x108000) != 'U'))
      {
        bVar5 = dtc2_warmup_counter;
        uVar6 = (ushort)bVar5 & *(byte *)((uint3)uVar1 + 0x108000) - 1;
        if (uVar6 == 0) {
          sVar4 = (ushort)*(byte *)((uint3)(uVar2 + 0xe6c5 & 0x3fff) + 0x108000) -
                  (ushort)*(byte *)((uint3)*(byte *)((uint3)uVar7 + 0x1123e0) * 2 + 0x1089a9);
          if (sVar4 < 1) {
            sVar4 = 0;
          }
          if ((byte)sVar4 < 0x80) {
            uVar6 = ~*(ushort *)((uint3)(uVar7 << 1) + 0x112458);
            uVar1 = (ushort)*(byte *)((uint3)uVar7 + 0x11241c) * 2 - 0x226;
            *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
                 *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) & uVar6;
          }
          *(byte *)((uint3)(uVar2 + 0xe6c5 & 0x3fff) + 0x108000) = (byte)sVar4;
        }
      }
    }
    uVar7 = ff_capture_flags;
    ff_capture_flags = uVar7 & 0xfbff;
    uVar7 = DAT_00fd74;
    DAT_00fd74 = uVar7 & 0xff7f;
    uVar7 = DAT_00fd74;
    DAT_00fd74 = uVar7 & 0xffdf;
    uVar7 = DAT_00fd74;
    DAT_00fd74 = uVar7 & 0xffbf;
    uVar7 = DAT_00fd74;
    DAT_00fd74 = uVar7 & 0xffef;
  }
  return uVar6;
}



//////// knk_window_cal_load @ 129d88  size 34
// callers: 12c516

/* [low/b22] [low/knk] copy 4 cal words 0x2758.. into RAM F918/F91A/F91C/F91E */

void knk_window_cal_load(void)

{
  ign_coil_diag_thresh = ign_coil_diag_thresh_cal;
  DAT_00f936 = DAT_10ac78;
  DAT_00f938 = DAT_10ac7a;
  DAT_00f93a = DAT_10ac7c;
  return;
}



//////// dtc2_set_clear_fault @ 129daa  size 202
// callers: 132638 13143a 1397d2 13198a 13d000 12b048 1396f0 13bffa 11ee2c 12a44e 128d58 13b9a8 12afe2 13c884 1283c4 13cb04 12a98c 13c1a8 12a8be 13bad2 13c744 12f470 128b9c 13bca6

/* [med/b22] [med/dtc] generic set/clear fault in E651 engine: counter, latch, freeze-frame capture
    */

void dtc2_set_clear_fault(short param_1,ushort param_2,undefined2 param_3)

{
  ushort *puVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  if (param_1 == 0) {
    uVar3 = (ushort)*(byte *)((uint3)param_2 + 0x11241c) * 2 - 0x274;
    *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
         *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) &
         ~*(ushort *)((uint3)(param_2 << 1) + 0x112458);
  }
  else {
    puVar1 = (ushort *)(param_2 * 2 + 0x6458);
    uVar3 = (ushort)*(byte *)((uint3)(param_2 + 0x641c & 0x3fff) + 0x108000) * 2 - 0x274;
    *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
         *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) | *puVar1;
    uVar3 = (ushort)*(byte *)((uint3)param_2 + 0x1123e0);
    uVar4 = eng_throttle_flags;
    if (((uVar4 & 0x80) != 0) && (uVar3 != 0xff)) {
      uVar4 = (ushort)*(byte *)((uint3)(uVar3 + 0xe6c5 & 0x3fff) + 0x108000) +
              (ushort)*(byte *)((uint3)*(byte *)((uint3)param_2 + 0x1123e0) * 2 + 0x1089a9);
      if (0xfe < uVar4) {
        uVar4 = 0xff;
        uVar2 = (ushort)*(byte *)((uint3)(param_2 + 0x641c & 0x3fff) + 0x108000) * 2 - 0x226;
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



//////// immo_fault_flag_set @ 129e74  size 32
// callers: 121294 1217d0 121666

/* [med/b22] [med/immo] set/clear FD90.3 immo-comm fault and capture freeze frame */

void immo_fault_flag_set(short param_1)

{
  ushort uVar1;
  
  if (param_1 == 0) {
    uVar1 = DAT_00fd8c;
    DAT_00fd8c = uVar1 & 0xfff7;
  }
  else {
    uVar1 = DAT_00fd8c;
    DAT_00fd8c = uVar1 | 8;
    uVar1 = diag_fault_flags;
    diag_fault_flags = uVar1 | 8;
    dtc_freeze_frame_capture(DAT_111148,param_1);
  }
  return;
}



//////// dtc2_counter_e653_inc @ 129e94  size 80
// callers: 13bca6

/* [med/b22] [med/dtc] increment fault counter E653, latch FDDA.13 and capture at saturation */

void dtc2_counter_e653_inc(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd8c;
  DAT_00fd8c = uVar3 | 0x2000;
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
    dtc_report_fault(1,DAT_111102,DAT_108a07);
  }
  return;
}



//////// dtc2_set_clear_fault_simple @ 129ee4  size 158
// callers: 129c66 12a1c8 129fea 1389f6 128700 12f470 1387c6

/* [med/b22] [med/dtc] set/clear a fault pending+latch bit, freeze-frame except self-test ids */

void dtc2_set_clear_fault_simple(short param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  uVar1 = *(ushort *)((uint3)(param_2 << 1) + 0x112458);
  if (param_1 == 0) {
    uVar2 = (ushort)*(byte *)((uint3)param_2 + 0x11241c) * 2 - 0x274;
    *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
         *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~uVar1;
  }
  else {
    sVar3 = (ushort)*(byte *)((uint3)param_2 + 0x11241c) * 2;
    uVar2 = sVar3 - 0x274;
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



//////// dtc2_counter_e654_inc @ 129f82  size 48
// callers: 13bffa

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



//////// dtc2_fault_e66a_set @ 129fb2  size 28
// callers: 1283c4

/* [med/b22] [med/dtc] on FD62.8 force E66A=0xff, set FD92.3/FDDC.3, capture */

void dtc2_fault_e66a_set(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd5c;
  if ((uVar1 & 0x2000) != 0) {
    DAT_00e6de = 0xff;
    uVar1 = DAT_00fd8e;
    DAT_00fd8e = uVar1 | 8;
    uVar1 = DAT_00fddc;
    DAT_00fddc = uVar1 | 8;
    dtc_freeze_frame_capture(DAT_111157);
  }
  return;
}



//////// dtc2_fault_e66b_set @ 129fce  size 28
// callers: 1283c4

/* [med/b22] [med/dtc] on FD62.9 force E66B=0xff, set FD92.2/FDDC.2, capture */

void dtc2_fault_e66b_set(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd5c;
  if ((uVar1 & 0x4000) != 0) {
    DAT_00e6df = 0xff;
    uVar1 = DAT_00fd8e;
    DAT_00fd8e = uVar1 | 4;
    uVar1 = DAT_00fddc;
    DAT_00fddc = uVar1 | 4;
    dtc_freeze_frame_capture(DAT_111158);
  }
  return;
}



//////// dtc2_status_rollup @ 129fea  size 354
// callers: 13951c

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
    uVar8 = uVar8 | *(ushort *)((int3)&DAT_00fd8c + (uint3)uVar1) &
                    *(ushort *)((int3)&diag_fault_flags + (uint3)uVar1) &
                    *(ushort *)((uint3)uVar1 + 0x10ac6c);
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
  uVar9 = sys_mode_fd1e;
  sys_mode_fd1e = uVar9 & 0xbfff | ((uVar8 & 0x40) >> 6 ^ 1) << 0xe;
  bVar2 = eng_speed_rpm32;
  if ((0x19 < bVar2) && (uVar9 = ff_capture_flags, (uVar9 & 0x400) == 0)) {
    uVar9 = ff_capture_flags;
    ff_capture_flags = uVar9 | 0x400;
    cVar3 = dtc2_warmup_counter;
    dtc2_warmup_counter = cVar3 + '\x01';
  }
  cVar5 = DAT_00fd8c._1_1_;
  cVar3 = DAT_00fd8c._0_1_;
  cVar6 = DAT_00fd8e._1_1_;
  if ((cVar5 == '\0' && cVar3 == '\0') && cVar6 == '\0') {
    uVar9 = DAT_00fd74;
    DAT_00fd74 = uVar9 & 0xff7f;
  }
  else {
    uVar9 = DAT_00fd74;
    DAT_00fd74 = uVar9 | 0x80;
  }
  cVar5 = diag_fault_flags._1_1_;
  cVar3 = diag_fault_flags._0_1_;
  cVar6 = DAT_00fddc._1_1_;
  if ((cVar5 == '\0' && cVar3 == '\0') && cVar6 == '\0') {
    uVar9 = DAT_00fd74;
    DAT_00fd74 = uVar9 & 0xffdf;
  }
  else {
    uVar9 = DAT_00fd74;
    DAT_00fd74 = uVar9 | 0x20;
  }
  cVar3 = DAT_00fd8e._0_1_;
  cVar6 = DAT_00fd90._1_1_;
  cVar5 = DAT_00fd90._0_1_;
  cVar7 = DAT_00fd92._1_1_;
  if (((cVar3 == '\0' && cVar6 == '\0') && cVar5 == '\0') && cVar7 == '\0') {
    uVar9 = DAT_00fd74;
    DAT_00fd74 = uVar9 & 0xffbf;
  }
  else {
    uVar9 = DAT_00fd74;
    DAT_00fd74 = uVar9 | 0x40;
  }
  cVar3 = DAT_00fddc._0_1_;
  cVar6 = DAT_00fdde._1_1_;
  cVar5 = DAT_00fdde._0_1_;
  cVar7 = DAT_00fde1;
  if (((cVar3 == '\0' && cVar6 == '\0') && cVar5 == '\0') && cVar7 == '\0') {
    uVar9 = DAT_00fd74;
    DAT_00fd74 = uVar9 & 0xffef;
  }
  else {
    uVar9 = DAT_00fd74;
    DAT_00fd74 = uVar9 | 0x10;
  }
  uVar9 = DAT_00fd94;
  if ((((((uVar9 & 1) == 0) && (uVar9 = DAT_00fd94, (uVar9 & 2) == 0)) &&
       (uVar9 = DAT_00fd94, (uVar9 & 4) == 0)) &&
      ((uVar9 = DAT_00fd94, (uVar9 & 8) == 0 && (uVar9 = DAT_00fd94, (uVar9 & 0x10) == 0)))) &&
     ((uVar9 = DAT_00fd92, (uVar9 & 1) == 0 &&
      ((uVar9 = DAT_00fd92, (uVar9 & 2) == 0 && (uVar9 = DAT_00fd92, (uVar9 & 4) == 0)))))) {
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
  uVar9 = out_dash_flags;
  if ((uVar9 & 0x40) == 0) {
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



//////// dtc2_selftest_timer @ 12a14c  size 124
// callers: 139148

/* [med/b22] [med/dtc] per-segment debounce timers E35E/E360 -> FD22.12/.13 self-test result */

void dtc2_selftest_timer(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  cVar2 = crank_cyl_seg;
  if ((cVar2 == '\0') || (cVar2 == '\x02')) {
    uVar3 = DAT_00fd8e;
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
      uVar3 = sys_mode_fd1e;
      sys_mode_fd1e = uVar3 | 0x8000;
    }
  }
  cVar2 = crank_cyl_seg;
  if ((cVar2 == '\x01') || (cVar2 == '\x03')) {
    uVar3 = DAT_00fd8e;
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
      uVar3 = DAT_00fd1e;
      DAT_00fd1e = uVar3 | 1;
    }
  }
  return;
}



//////// cks_report_callback @ 12a1c8  size 156
// callers: 

/* [final/zz_resolved] boot CRC checker report call-back: boot/program/calibration CRC faults
   0x38/0x37/0x36 via 0xFC78 state; FD56.2 forces 0x36 passed */

void cks_report_callback(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd1e;
  if ((uVar1 & 2) != 0) {
    uVar1 = cks_memcheck_flags;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = cks_memcheck_flags;
      if ((uVar1 & 0x100) != 0) {
        uVar1 = cks_memcheck_flags;
        if ((uVar1 & 0x20) == 0) {
          uVar1 = DAT_00fd1e;
          DAT_00fd1e = uVar1 | 8;
          dtc2_set_clear_fault_simple(1,0x37);
        }
        else {
          uVar1 = DAT_00fd1e;
          DAT_00fd1e = uVar1 & 0xfff7;
          dtc2_set_clear_fault_simple(0,0x37);
        }
        cks_memcheck_flags = 4;
        return;
      }
      uVar1 = ssc_state_flags;
      if (((uVar1 & 4) == 0) && (uVar1 = cks_memcheck_flags, (uVar1 & 1) == 0)) {
        uVar1 = DAT_00fd1e;
        DAT_00fd1e = uVar1 | 0x10;
        dtc2_set_clear_fault_simple(1,0x36);
      }
      else {
        uVar1 = DAT_00fd1e;
        DAT_00fd1e = uVar1 & 0xffef;
        dtc2_set_clear_fault_simple(0,0x36);
      }
      uVar1 = DAT_00fd1e;
      DAT_00fd1e = uVar1 & 0xfffd;
      return;
    }
    uVar1 = cks_memcheck_flags;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = DAT_00fd1e;
      DAT_00fd1e = uVar1 | 4;
      dtc2_set_clear_fault_simple(1,0x38);
    }
    else {
      uVar1 = DAT_00fd1e;
      DAT_00fd1e = uVar1 & 0xfffb;
      dtc2_set_clear_fault_simple(0,0x38);
    }
    cks_memcheck_flags = 0x80;
  }
  return;
}



//////// extmod_config_load @ 12a264  size 254
// callers: 12c516

/* [low/b22] [low/out] serial external-module init: load 24-byte config E0D1.. from cal 0xc0f */

void extmod_config_load(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = can_status_flags;
  can_status_flags = uVar3 | 8;
  DAT_00e0ea = DAT_108a0c;
  kwp_status_defaults = DAT_108a0d;
  DAT_00e0ec = DAT_108a0e;
  DAT_00e0ed = DAT_108a0f;
  DAT_00e0ee = DAT_108a10;
  DAT_00e0ef = DAT_108a11;
  DAT_00e0f0 = DAT_108a12;
  DAT_00e0f1 = DAT_108a13;
  DAT_00e0f2 = DAT_108a14;
  DAT_00e0f3 = DAT_108a15;
  DAT_00e0f4 = DAT_108a16;
  DAT_00e0f5 = DAT_108a17;
  DAT_00e0f6 = DAT_108a18;
  DAT_00e0f7 = DAT_108a19;
  DAT_00e0f8 = DAT_108a1a;
  DAT_00e0f9 = DAT_108a1b;
  DAT_00e0fa = DAT_108a1c;
  DAT_00e0fb = DAT_108a1d;
  DAT_00e0fc = DAT_108a1e;
  DAT_00e0fd = DAT_108a1f;
  DAT_00e0fe = DAT_108a20;
  DAT_00e0ff = DAT_108a21;
  DAT_00e100 = DAT_108a22;
  DAT_00e101 = DAT_108a23;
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



//////// extmod_enable @ 12a362  size 90
// callers: 12c3ca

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
  bVar1 = extmod_status_flags;
  extmod_status_flags = bVar1 & 0xbf;
  uVar3 = PSW;
  uVar4 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  uVar3 = can_status_flags;
  uVar5 = PSW;
  uVar4 = can_status_flags;
  can_status_flags = uVar4 & 0xfffb | ((uVar5 & 0x40) >> 6) << 2;
  DAT_00f689 = 0xff;
  out_fuel_count2 = 0;
  uVar4 = can_status_flags;
  can_status_flags = uVar4 & 0xffdf;
  ign_altmode_state = 0;
  uVar4 = can_status_flags;
  can_status_flags = uVar4 & 0xffef;
  can_app_cmd_dispatch(1);
  cVar2 = extmod_present_state;
  if (cVar2 == -0x10) {
    eng_off_delay_cnt = extmod_e362_init;
  }
  return;
}



//////// extmod_activate @ 12a3bc  size 56
// callers: 12c4ac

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
  uVar3 = DAT_00fd1e;
  DAT_00fd1e = uVar3 & 0xbfff;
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



//////// extmod_timer_preset @ 12a3f4  size 18
// callers: 12c5e8

/* [low/b22] [low/out] preset E0EC/F689 to 0x32 on reset */

void extmod_timer_preset(void)

{
  extmod_duty2 = 0x32;
  DAT_00f689 = 0x32;
  return;
}



//////// extmod_reset_variant @ 12a406  size 72
// callers: 138da6 12c6ca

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
    can_net_req_bits1 = 0;
    can_net_req_bits2 = 0;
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



//////// extmod_frame_decode_a @ 12a44e  size 494
// callers: 13932a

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
  if ((DAT_108a08 < bVar4) && (uVar8 = can_status_flags, (uVar8 & 2) == 0)) {
    can_app_cmd_dispatch(0);
  }
  uVar8 = cfg_opt_013b & 8;
  if ((cfg_opt_013b & 8) != 0) {
    cVar1 = DAT_00e00e;
    if (cVar1 == '\0') {
      uVar8 = eng_throttle_flags;
      eng_throttle_flags = uVar8 & 0xfbff;
    }
    cVar1 = DAT_00f6ab;
    if (((cVar1 == 'i') || (cVar1 == 'j')) && (bVar4 = DAT_00f6a6, DAT_108a09 <= bVar4)) {
      uVar8 = DAT_00fd20;
      DAT_00fd20 = uVar8 | 0x20;
      dtc2_set_clear_fault(1,0xe,0);
      dtc2_set_clear_fault(1,0x30,0);
      uVar8 = eng_throttle_flags;
      eng_throttle_flags = uVar8 & 0xf7ff;
      uVar8 = DAT_00fd1e;
      DAT_00fd1e = uVar8 & 0xffbf;
      uVar6 = eng_throttle_flags;
      unaff_r9 = ((byte)((ushort)uVar6 >> 8) & 2) >> 1;
      uVar8 = eng_throttle_flags;
      eng_throttle_flags = uVar8 & 0xfdff;
      uVar8 = DAT_00fd20;
      DAT_00fd20 = uVar8 | 2;
      uVar8 = DAT_00fd1e;
      DAT_00fd1e = uVar8 & 0xfbff;
      uVar8 = DAT_00fd1e;
      DAT_00fd1e = uVar8 | 0x800;
      uVar8 = DAT_00fd1e;
      DAT_00fd1e = uVar8 & 0xfdff;
      DAT_00e106 = 0;
      uVar8 = DAT_00fd20;
      DAT_00fd20 = uVar8 | 4;
      uVar8 = DAT_00fd1e;
      DAT_00fd1e = uVar8 | 0x2000;
      uVar8 = DAT_00fd1e;
      DAT_00fd1e = uVar8 & 0xefff;
      uVar8 = DAT_00fd1e;
      DAT_00fd1e = uVar8 & 0xbfff;
    }
    else {
      uVar8 = DAT_00fd20;
      if (((uVar8 & 0x20) != 0) || (cVar1 = DAT_00f6ab, cVar1 == 'h')) {
        dtc2_set_clear_fault(0,0xe,0);
        dtc2_set_clear_fault(0,0x30,0);
        uVar8 = DAT_00fd20;
        DAT_00fd20 = uVar8 | 0x20;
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
          uVar8 = DAT_00fd1e;
          if ((uVar8 & 0x40) == 0) {
            uVar8 = DAT_00fd1e;
            DAT_00fd1e = uVar8 | 0x40;
            uVar8 = eng_throttle_flags;
            eng_throttle_flags = uVar8 | 0x400;
            DAT_00e00e = 0x18;
          }
          if (bVar4 == 8) {
            uVar8 = DAT_00fd1e;
            DAT_00fd1e = uVar8 & 0xfeff;
          }
          else {
            uVar8 = DAT_00fd1e;
            DAT_00fd1e = uVar8 | 0x100;
          }
        }
        else {
          uVar8 = DAT_00fd1e;
          DAT_00fd1e = uVar8 & 0xffbf;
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
        DAT_00e108 = bVar5;
        bVar4 = bVar5 & 0xc;
        if (bVar4 == 0xc) {
          uVar8 = DAT_00fd20;
          DAT_00fd20 = uVar8 | 2;
        }
        else {
          uVar8 = DAT_00fd20;
          DAT_00fd20 = uVar8 & 0xfffd;
        }
        bVar2 = DAT_00e106;
        if ((bVar2 & 0xc) != bVar4) {
          if (bVar4 == 0xc) {
            DAT_00e107 = 0;
            uVar8 = DAT_00fd1e;
            DAT_00fd1e = uVar8 & 0xfdff;
            uVar8 = DAT_00fd1e;
            DAT_00fd1e = uVar8 & 0xfbff;
            uVar8 = DAT_00fd1e;
            DAT_00fd1e = uVar8 | 0x800;
          }
          else if (((bVar2 & 0xc) != 0xc) || (bVar2 = DAT_00e107, (bVar2 & 0xc) != bVar4)) {
            DAT_00e046 = extmod_e046_init;
            uVar8 = DAT_00fd1e;
            DAT_00fd1e = uVar8 | 0x200;
            if (bVar4 == 8) {
              uVar8 = DAT_00fd1e;
              DAT_00fd1e = uVar8 | 0x400;
              uVar8 = DAT_00fd1e;
              DAT_00fd1e = uVar8 & 0xf7ff;
            }
            else if ((bVar5 & 0xc) == 0) {
              uVar8 = DAT_00fd1e;
              DAT_00fd1e = uVar8 & 0xfbff;
              uVar8 = DAT_00fd1e;
              DAT_00fd1e = uVar8 | 0x800;
            }
            else {
              uVar8 = DAT_00fd1e;
              DAT_00fd1e = uVar8 & 0xfbff;
              uVar8 = DAT_00fd1e;
              DAT_00fd1e = uVar8 & 0xf7ff;
            }
          }
          uVar3 = DAT_00e108;
          DAT_00e106 = uVar3;
        }
        cVar1 = DAT_00e046;
        if (cVar1 == '\0') {
          uVar8 = DAT_00fd1e;
          DAT_00fd1e = uVar8 & 0xfdff;
        }
        bVar4 = DAT_00f698;
        if ((bVar4 & 1) == 0) {
          uVar8 = DAT_00fd1e;
          DAT_00fd1e = uVar8 & 0xefff;
        }
        else {
          uVar8 = DAT_00fd1e;
          DAT_00fd1e = uVar8 | 0x1000;
        }
        bVar4 = DAT_00f698;
        if ((bVar4 & 0x80) == 0) {
          uVar8 = DAT_00fd1e;
          DAT_00fd1e = uVar8 & 0xbfff;
          uVar8 = DAT_00fd20;
          DAT_00fd20 = uVar8 & 0xfff7;
        }
        else {
          uVar8 = DAT_00fd1e;
          DAT_00fd1e = uVar8 | 0x4000;
          uVar8 = DAT_00fd20;
          DAT_00fd20 = uVar8 | 8;
        }
        bVar4 = DAT_00f699;
        DAT_00e109 = bVar4;
        if ((bVar4 & 0xf0) == 0xf0) {
          uVar8 = DAT_00fd20;
          DAT_00fd20 = uVar8 | 4;
          uVar8 = DAT_00fd1e;
          DAT_00fd1e = uVar8 | 0x2000;
        }
        else {
          uVar8 = DAT_00fd20;
          DAT_00fd20 = uVar8 & 0xfffb;
          uVar8 = DAT_00fd1e;
          DAT_00fd1e = uVar8 & 0xdfff;
        }
      }
    }
    uVar6 = eng_throttle_flags;
    if ((bool)(((byte)((ushort)uVar6 >> 8) & 2) >> 1 ^ unaff_r9 & 1)) {
      dtc_update_mil();
    }
    uVar6 = DAT_00fd1e;
    uVar7 = eng_throttle_flags;
    uVar8 = DAT_00fd1e;
    DAT_00fd1e = uVar8 & 0xffdf | ((uVar7 & 0x800) >> 0xb ^ 1) << 5;
    uVar8 = cond_fd24_4_eval();
  }
  return uVar8;
}



//////// extmod_fault_mask_lookup @ 12a63c  size 30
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



//////// extmod_duty_calc @ 12a65a  size 290
// callers: 139484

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
  lib_axis_search_u8_y(0x5dc5,uVar3);
  lib_interp2d_u8(0xa2b);
  uVar3 = fuel_density_corr;
  lib_mul32();
  uVar5 = fuel_corr_e352;
  uVar4 = lib_interp1d_u8(0xaf3);
  bVar1 = load_baro_inv;
  sVar6 = (short)((uint)((uVar5 >> 7) + 0x100) * (uint)CONCAT11(extraout_RL5,extraout_RH4) >> 8) +
          ((uVar4 & 0xff) * (ushort)bVar1 >> 8);
  uVar5 = fuel_cut_flags;
  if ((uVar5 & 8) == 0) {
    uVar5 = DAT_00fd2a;
    if ((uVar5 & 0x40) != 0) {
      sVar6 = sVar6 + (ushort)bRam108b09;
    }
    uVar3 = lib_limit_u8(sVar6);
    extmod_duty = uVar3;
  }
  else {
    extmod_duty = 0;
  }
  uVar5 = DAT_00fd8c;
  if ((((uVar5 & 0x2000) == 0) && (uVar5 = DAT_00fd8c, (uVar5 & 0x20) == 0)) &&
     (uVar5 = DAT_00fd8c, (uVar5 & 0x400) == 0)) {
    uVar5 = sys_mode_fd1e;
    if ((uVar5 & 1) == 0) {
      extmod_duty2 = 0x32;
    }
    else {
      bVar1 = extmod_duty;
      uVar5 = lib_interp1d_u8(0xadf);
      bVar2 = load_map_rel;
      uVar5 = lib_sub_u16_floor0(bVar1 + 100,
                                 ((0xff - (ushort)bVar2) * (ushort)bRam108b07 >> 8) + (uVar5 & 0xff)
                                );
      uVar4 = DAT_00fd6e;
      if ((uVar4 & 0x400) != 0) {
        bVar1 = ac_torque;
        uVar4 = crank_rpm_word;
        uVar5 = lib_sub_u16_floor0(uVar5,((ushort)bVar1 * (ushort)bRam108b08) / uVar4);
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



//////// extmod_fault_debounce @ 12a77c  size 306
// callers: 1394fc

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
    bVar1 = extmod_status_flags;
    extmod_status_flags = bVar1 & 0xbf;
    uVar5 = (undefined1)(in_r4 >> 8);
    tmr_e0f4 = extmod_e0f4_default;
  }
  else {
    cVar2 = tmr_e0f4;
    uVar5 = (undefined1)(in_r4 >> 8);
    if (cVar2 == '\0') {
      bVar1 = extmod_status_flags;
      extmod_status_flags = bVar1 | 0x40;
    }
  }
  bVar1 = can_net_req_bits1;
  if ((bVar1 & 2) == 0) {
    bVar1 = kwp_status_defaults;
    if (bVar1 == 0) {
      bVar1 = can_net_req_bits1;
      can_net_req_bits1 = bVar1 | 2;
    }
    else if (((bVar1 < 0xf8) && (bVar1 = extmod_status_flags, (bVar1 & 0x40) != 0)) &&
            (cVar2 = DAT_00f6ac, cVar2 == 'h')) {
      bVar1 = can_net_req_bits1;
      can_net_req_bits1 = bVar1 | 2;
    }
  }
  bVar1 = can_net_req_bits1;
  if ((bVar1 & 4) == 0) {
    bVar1 = DAT_00e0ec;
    if (bVar1 == 0) {
      bVar1 = can_net_req_bits1;
      can_net_req_bits1 = bVar1 | 4;
    }
    else if (((bVar1 < 0xf8) && (bVar1 = extmod_status_flags, (bVar1 & 0x40) != 0)) &&
            (cVar2 = DAT_00f6af, cVar2 == 'h')) {
      bVar1 = can_net_req_bits1;
      can_net_req_bits1 = bVar1 | 4;
    }
  }
  bVar1 = can_net_req_bits1;
  if ((bVar1 & 8) == 0) {
    bVar1 = DAT_00e0ed;
    if (bVar1 == 0) {
      bVar1 = can_net_req_bits1;
      can_net_req_bits1 = bVar1 | 8;
    }
    else if (((bVar1 < 0xf8) && (bVar1 = extmod_status_flags, (bVar1 & 0x40) != 0)) &&
            (cVar2 = DAT_00f6ad, cVar2 == 'h')) {
      bVar1 = can_net_req_bits1;
      can_net_req_bits1 = bVar1 | 8;
    }
  }
  bVar1 = can_net_req_bits2;
  uVar4 = CONCAT11(uVar5,bVar1) & 0xff01;
  if ((bVar1 & 1) == 0) {
    bVar1 = DAT_00e0f2;
    uVar5 = (undefined1)(uVar4 >> 8);
    uVar4 = CONCAT11(uVar5,bVar1);
    if (bVar1 == 0) {
      bVar1 = can_net_req_bits2;
      can_net_req_bits2 = bVar1 | 1;
      uVar3 = can_net_req_bits2;
      uVar4 = CONCAT11(uVar5,uVar3);
    }
    else if (((bVar1 < 0xf8) && (bVar1 = extmod_status_flags, (bVar1 & 0x40) != 0)) &&
            (cVar2 = DAT_00f6ab, cVar2 == 'h')) {
      bVar1 = can_net_req_bits2;
      can_net_req_bits2 = bVar1 | 1;
      uVar5 = can_net_req_bits2;
      return uVar4;
    }
  }
  return uVar4;
}



//////// extmod_timer_decrement @ 12a8ae  size 16
// callers: 139276

/* [high/b22] [high/out] decrement module timer E0E9 toward 0 */

void extmod_timer_decrement(void)

{
  undefined1 uVar1;
  
  uVar1 = extmod_timer;
  uVar1 = lib_sub_u8_floor0(uVar1,1);
  extmod_timer = uVar1;
  return;
}



//////// net_immo_presence_eval @ 12a8be  size 124
// callers: 13932a

/* [low/b23] process network/immo presence char F6AC ('i'/'j'/'h'/'2'), set FD26.3 and DTC 0x0F,
   write E0F1/E0F2 */

ushort net_immo_presence_eval(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = out_p85_option & 0x40;
  if ((out_p85_option & 0x40) != 0) {
    cVar2 = DAT_00f6ac;
    if (((cVar2 == 'i') || (cVar2 == 'j')) && (bVar1 = DAT_00f6a7, net_immo_count_thr1 <= bVar1)) {
      uVar4 = DAT_00fd20;
      DAT_00fd20 = uVar4 | 0x40;
      uVar3 = dtc2_set_clear_fault(1,0xf,0);
      net_immo_byte2 = 0xff;
      uVar4 = DAT_00fd20;
      DAT_00fd20 = uVar4 & 0xffef;
      return uVar3;
    }
    uVar4 = DAT_00fd20;
    if ((uVar4 & 0x40) == 0) {
      bVar1 = DAT_00f6ac;
      if (bVar1 != 0x68) {
        return (ushort)bVar1;
      }
    }
    dtc2_set_clear_fault(0,0xf,0);
    uVar4 = DAT_00fd20;
    DAT_00fd20 = uVar4 | 0x40;
    bVar1 = DAT_00f69a;
    net_immo_byte1 = bVar1;
    cVar2 = DAT_00f69b;
    net_immo_byte2 = cVar2;
    uVar4 = bVar1 & 7;
    if ((uVar4 == 6) && (cVar2 == '2')) {
      uVar4 = DAT_00fd20;
      DAT_00fd20 = uVar4 | 0x10;
      return 6;
    }
    uVar3 = DAT_00fd20;
    DAT_00fd20 = uVar3 & 0xffef;
  }
  return uVar4;
}



//////// cond_speed_rpm_window @ 12a93a  size 44
// callers: 1393f4

/* [low/b23] set FD24.12 when FD26.1 and idle FD6C.5 and vss_speed>=cal0x0D0D and E169>=cal0x0D0E
   and not FD90 blocked */

void cond_speed_rpm_window(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd20;
  if (((((uVar2 & 0x10) == 0) || (uVar2 = eng_throttle_flags, (uVar2 & 0x20) == 0)) ||
      (uVar2 = DAT_00fd8c, (uVar2 & 0x1000) != 0)) ||
     (((bVar1 = vss_speed, bVar1 < cond_vss_thr2 || (uVar2 = DAT_00fd8c, (uVar2 & 0x80) != 0)) ||
      (bVar1 = eng_speed_rpm32, bVar1 < cond_rpm32_thr)))) {
    uVar2 = DAT_00fd1e;
    DAT_00fd1e = uVar2 & 0x7fff;
    return;
  }
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 | 0x8000;
  return;
}



//////// immo_input_status_update @ 12a966  size 38
// callers: 1394fc

/* [low/b23] call 0x13D618 (immo) then set E0D0.1 from F6A1.1 (immo line status) */

undefined1 immo_input_status_update(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  immo_alt_rx_unpack();
  bVar1 = DAT_00f6a1;
  if ((bVar1 & 2) == 0) {
    bVar1 = extmod_status_flags;
    extmod_status_flags = bVar1 & 0xfd;
    uVar2 = extmod_status_flags;
    return uVar2;
  }
  bVar1 = extmod_status_flags;
  extmod_status_flags = bVar1 | 2;
  uVar2 = extmod_status_flags;
  return uVar2;
}



//////// vss_network_speed @ 12a98c  size 224
// callers: 1394ba

/* [low/b23] E281/vss_speed from network message F7A2/100 (reused existing name) */

ushort vss_network_speed(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  
  uVar4 = immo_option_byte & 0x40;
  if ((immo_option_byte & 0x40) != 0) {
    cVar2 = DAT_00f6af;
    if (((cVar2 == 'i') || (cVar2 == 'j')) && (bVar1 = DAT_00f6aa, DAT_108a0b <= bVar1)) {
      uVar4 = DAT_00fd20;
      DAT_00fd20 = uVar4 | 0x80;
      bVar1 = extmod_status_flags;
      extmod_status_flags = bVar1 | 0x20;
    }
    else {
      uVar4 = DAT_00fd20;
      if (((uVar4 & 0x80) != 0) || (cVar2 = DAT_00f6af, cVar2 == 'h')) {
        uVar4 = DAT_00fd20;
        DAT_00fd20 = uVar4 | 0x80;
        bVar1 = extmod_status_flags;
        extmod_status_flags = bVar1 & 0xdf;
        uVar4 = ff_capture_flags;
        ff_capture_flags = uVar4 | 0x1000;
      }
    }
    bVar1 = extmod_status_flags;
    if (((bVar1 & 0x20) == 0) &&
       (((sVar3 = vss_can_speed_raw, sVar3 != -1 || (cVar2 = DAT_00f6af, cVar2 != 'h')) ||
        (bVar1 = extmod_status_flags, (bVar1 & 0x40) == 0)))) {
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
    uVar4 = vss_nv_ratio();
  }
  return uVar4;
}



//////// diag_ecu_reset_service @ 12aa6c  size 282
// callers: 11b6a6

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
    nvm_write_snapshot(0x6238);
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



//////// diag_comm_mode_select @ 12ab86  size 36
// callers: 11b9ca

/* [low/b23] set F68B comm state to 3/0/1 from cal0x033F.4 and FD52.15 */

byte diag_comm_mode_select(void)

{
  ushort uVar1;
  
  if ((out_p85_option & 0x10) == 0) {
    diag_comm_mode = 3;
    return 3;
  }
  uVar1 = DAT_00fd4c;
  if ((uVar1 & 0x1000) == 0) {
    diag_comm_mode = 0;
    return out_p85_option & 0x10;
  }
  diag_comm_mode = 1;
  return 1;
}



//////// inst_signals_update @ 12abaa  size 76
// callers: 11ba26

/* [med/b23] instrument/network periodic: fuel-count (0x12B380), 0x126288, 0x12FE00; set engine-run
   state F68F from E438(rpm) vs cal0x2768(500) */

ushort inst_signals_update(void)

{
  char cVar1;
  undefined1 uVar3;
  ushort uVar2;
  
  out_fuel_count_update();
  lamp_coolant_can_flag();
  mil_lamp_state_calc();
  cVar1 = inst_engine_run_state;
  if (cVar1 == '\0') {
    uVar2 = crank_rpm_word;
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
    uVar2 = crank_rpm_word;
    if (uVar2 < inst_rpm_run_thr) {
      inst_engine_run_state = 0;
      return uVar2;
    }
    uVar2 = CONCAT11((char)(uVar2 >> 8),2);
    inst_engine_run_state = 2;
  }
  return uVar2;
}



//////// diag_tick_wrap_13d7e8 @ 12abf6  size 6
// callers: 11bae2

/* [low/b23] thin wrapper calling 0x13D7E8 */

void diag_tick_wrap_13d7e8(void)

{
  immo_alt_build_tx();
  return;
}



//////// immo_auth_complete_query @ 12abfc  size 18
// callers: 13e5a2 129b84 128b4e

/* [low/b23] return 1 if E0F3==0x0F (authorization/handshake complete marker) */

undefined1 immo_auth_complete_query(void)

{
  char cVar1;
  
  cVar1 = immo_auth_marker;
  if (cVar1 == '\x0f') {
    return 1;
  }
  return 0;
}



//////// tmr_e0f4_dec @ 12ac0e  size 16
// callers: 1394fc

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



//////// os_shutdown_sequencer @ 12ac1e  size 82
// callers: 13959a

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



//////// net_diag_state_reset @ 12ac70  size 152
// callers: 12a264 12a362

/* [med/b23] reset network/diagnostic state: clear many FD24/FD26/FD6C bits and E0xx vars at init */

void net_diag_state_reset(void)

{
  byte bVar1;
  ushort uVar2;
  
  DAT_00f697 = 0;
  DAT_00f698 = 0;
  DAT_00f699 = 0;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xffdf;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xfffe;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xfeff;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xffdf;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xffbf;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xff7f;
  uVar2 = eng_throttle_flags;
  eng_throttle_flags = uVar2 & 0xfbff;
  uVar2 = eng_throttle_flags;
  eng_throttle_flags = uVar2 | 0x800;
  uVar2 = eng_throttle_flags;
  eng_throttle_flags = uVar2 & 0xfdff;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xfbff;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xf7ff;
  DAT_00e046 = 0;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xfffd;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xfdff;
  DAT_00e106 = 0xc;
  DAT_00e107 = 0xc;
  DAT_00e108 = 0xc;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xefff;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xfff7;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xbfff;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xfffb;
  uVar2 = DAT_00fd1e;
  DAT_00fd1e = uVar2 & 0xdfff;
  DAT_00e109 = 0;
  DAT_00f69a = 0;
  DAT_00f69b = 0;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xffbf;
  net_immo_byte2 = 0xff;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xffef;
  net_immo_byte1 = 0;
  bVar1 = extmod_status_flags;
  extmod_status_flags = bVar1 | 2;
  bVar1 = extmod_status_flags;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xff7f;
  vss_can_speed_raw = 0;
  if ((immo_option_byte & 0x40) != 0) {
    extmod_status_flags = bVar1 & 0xdf;
    vss_speed = 0;
  }
  ign_altmode_state = 0;
  uVar2 = can_status_flags;
  can_status_flags = uVar2 & 0xffdf;
  out_fuel_count2 = 0;
  uVar2 = can_status_flags;
  can_status_flags = uVar2 & 0xffef;
  diag_comm_mode = 3;
  return;
}



//////// cond_fd24_4_eval @ 12ad08  size 60
// callers: 12a44e

/* [low/b23] set/clear FD24.4 from FD28.5, FD24.3, idle FD6C.5, vss_speed vs cal0x0C2C, E00D; write
   E00D=cal0x0C2D */

byte cond_fd24_4_eval(void)

{
  ushort uVar1;
  byte in_RL4;
  
  uVar1 = DAT_00fd22;
  if ((uVar1 & 0x100) != 0) {
    cond_e00d_state = cond_e00d_val;
    uVar1 = DAT_00fd1e;
    DAT_00fd1e = uVar1 & 0xff7f;
    return cond_e00d_val;
  }
  uVar1 = DAT_00fd1e;
  if ((((((uVar1 & 0x40) == 0) || (uVar1 = eng_throttle_flags, (uVar1 & 0x20) != 0)) ||
       ((in_RL4 = vss_speed, in_RL4 < cond_vss_thr && (uVar1 = DAT_00fd8c, (uVar1 & 0x80) == 0))))
      || (in_RL4 = cond_e00d_state, in_RL4 != 0)) ||
     ((uVar1 = DAT_00fd8c, (uVar1 & 2) != 0 && (uVar1 = diag_fault_flags, (uVar1 & 2) != 0)))) {
    uVar1 = DAT_00fd1e;
    DAT_00fd1e = uVar1 & 0xff7f;
    return in_RL4;
  }
  uVar1 = DAT_00fd1e;
  DAT_00fd1e = uVar1 | 0x80;
  return 0;
}



//////// adc_convert_desc @ 12ad44  size 272
// callers: 11ee2c 13143a 1397d2 13198a 13b8c4 13c272 13bad2 13bca6 1396f0 13bffa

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



//////// out_fuel_consumption_pulse_32ms @ 12ae54  size 78
// callers: 139484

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



//////// inst_fuel_rate_calc @ 12aea2  size 168
// callers: 13951c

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
  uVar9 = crank_rpm_word;
  uVar1 = (uint)uVar6 * (uint)uVar9 >> 8;
  uVar10 = lib_mul_u32_u16_sat((short)uVar1,(short)(uVar1 >> 0x10),inst_fuelrate_mul);
  uVar8 = lib_shr_u32_sat16((short)uVar10,(short)((uint)uVar10 >> 0x10),0xc);
  inst_fuel_rate = uVar8;
  uVar9 = fuel_film_flags;
  if ((uVar9 & 0x2000) == 0) {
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
    uVar9 = out_dash_pulse_ctr;
    inst_dist_prev = uVar9;
    inst_dist_hold = 0;
  }
  else {
    bVar2 = inst_dist_hold;
    if (bVar2 < 2) {
      sVar7 = out_dash_pulse_ctr;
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



//////// fuel_consumption_accumulate @ 12af4a  size 64
// callers: 139148

/* [med/b23] per-180deg add inj_pw_max into 32-bit accumulators E36A/E36C and E372/E374 when
   injectors active and not overrun */

void fuel_consumption_accumulate(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fdbc;
  if (((((((uVar1 & 1) == 0) || (uVar1 = DAT_00fdbc, (uVar1 & 2) == 0)) ||
        (uVar1 = DAT_00fdbc, (uVar1 & 4) == 0)) || (uVar1 = DAT_00fdbc, (uVar1 & 8) == 0)) &&
      (((uVar1 = DAT_00fdbe, (uVar1 & 1) == 0 || (uVar1 = DAT_00fdbe, (uVar1 & 2) == 0)) ||
       ((uVar1 = DAT_00fdbe, (uVar1 & 4) == 0 || (uVar1 = DAT_00fdbe, (uVar1 & 8) == 0)))))) &&
     ((uVar1 = fuel_film_flags, (uVar1 & 0x2000) == 0 &&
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



//////// out_fuel_count_update @ 12af8a  size 78
// callers: 12abaa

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



//////// ign_altin_apply_118bae @ 12afd8  size 10
// callers: 12c516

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



//////// ign_altmap_input_reset @ 12afe2  size 86
// callers: 12c3ca

/* [med/b23] reset alt-map A/D ch12 input state: debounce E05D/E05E/E05C, clear FD26/FD28 bits,
   clear DTC 0x16 */

byte ign_altmap_input_reset(void)

{
  ushort uVar1;
  ushort uVar2;
  
  ign_altin_debounce_a = ign_altin_debounce_a_init;
  ign_altin_debounce_b = 0;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0x7fff;
  dtc2_set_clear_fault(0,0x16,0);
  ign_altin_debounce_c = ign_altin_e05c_init;
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0xfffe;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xfffb;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xffef;
  ign_altin_edge_b = 0;
  ign_altin_edge_a = 0;
  uVar2 = ff_capture_flags;
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xfffe | (uVar2 & 0x2000) >> 0xd;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xffbf;
  if ((ign_knk_opts & 4) != 0) {
    uVar1 = DAT_00fd22;
    DAT_00fd22 = uVar1 & 0xffdf;
    uVar1 = DAT_00fd20;
    DAT_00fd20 = uVar1 & 0xf7ff;
  }
  return ign_knk_opts & 4;
}



//////// ign_altmap_latch_clear @ 12b038  size 6
// callers: 138da6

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



//////// ign_altin_apply_13dba6 @ 12b03e  size 10
// callers: 12c4ac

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



//////// adc_ch12_threshold_input @ 12b048  size 628
// callers: 139276

/* [med/q_io] option-gated (cal 0x338.2) thresholded analog input on ADC ch12 (0xF980), 2.25V
   hysteresis, on/off durations; sets FD26.6/.9 to select alternate spark map */

undefined2 adc_ch12_threshold_input(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  char cVar6;
  byte bVar7;
  ushort uVar8;
  undefined1 extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 extraout_RH4_01;
  undefined2 uVar9;
  
  uVar8 = 0;
  if ((ign_knk_opts & 4) == 0) {
    uVar8 = adc_ch12_thresh_in;
    uVar9 = DAT_00fd5c;
    lib_hysteresis_u16(uVar8 & 0x3ff,0x1cd,0x1cd,(byte)((ushort)uVar9 >> 8) & 1);
    uVar2 = PSW;
    uVar8 = DAT_00fd5c;
    DAT_00fd5c = uVar8 & 0xfeff | ((uVar2 & 0x40) >> 6) << 8;
    uVar2 = DAT_00fd5c;
    uVar8 = DAT_00fd20;
    DAT_00fd20 = uVar8 & 0xefff | ((uVar2 & 0x100) >> 8 ^ 1) << 0xc;
    uVar8 = DAT_00fd20;
    DAT_00fd20 = uVar8 & 0xdfff;
    ign_altin_cnt_lo = 0;
    ign_altin_cnt_hi = 0;
    uVar5 = extraout_RH4_01;
    goto LAB_12b246;
  }
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xefff;
  uVar2 = eng_throttle_flags;
  if (((uVar2 & 0x80) == 0) || (uVar8 = adc_batt_filt, uVar8 < ign_altin_batt_thr)) {
    uVar5 = (undefined1)(uVar8 >> 8);
    ign_altin_debounce_a = ign_altin_debounce_a_init;
    uVar8 = DAT_00fd20;
    DAT_00fd20 = uVar8 & 0xbfff;
    goto LAB_12b246;
  }
  cVar6 = ign_altin_debounce_a;
  uVar5 = (undefined1)(uVar8 >> 8);
  if (cVar6 != '\0') goto LAB_12b246;
  uVar8 = DAT_00fd20;
  DAT_00fd20 = uVar8 | 0x4000;
  uVar9 = DAT_00fd22;
  uVar8 = DAT_00fd22;
  uVar2 = DAT_00fd22;
  DAT_00fd22 = uVar2 & 0xfffe | (uVar8 & 2) >> 1;
  uVar8 = adc_ch12_thresh_in;
  uVar9 = DAT_00fd5c;
  uVar8 = lib_hysteresis_u16(uVar8 & 0x3ff,0x1cd,0x1cd,(byte)((ushort)uVar9 >> 8) & 1);
  uVar4 = PSW;
  uVar2 = DAT_00fd5c;
  DAT_00fd5c = uVar2 & 0xfeff | ((uVar4 & 0x40) >> 6) << 8;
  uVar4 = DAT_00fd5c;
  uVar2 = DAT_00fd22;
  DAT_00fd22 = uVar2 & 0xfffd | ((uVar4 & 0x100) >> 8 ^ 1) << 1;
  uVar9 = DAT_00fd22;
  uVar2 = DAT_00fd22;
  if ((bool)((byte)uVar9 & 1 ^ (byte)((uVar2 & 2) >> 1))) {
    uVar2 = DAT_00fd22;
    if ((uVar2 & 2) == 0) {
      uVar2 = DAT_00fd22;
      DAT_00fd22 = uVar2 | 4;
      uVar2 = DAT_00fd22;
      DAT_00fd22 = uVar2 & 0xfff7;
      uVar2 = DAT_00fd22;
      if ((uVar2 & 0x10) == 0) {
        uVar2 = DAT_00fd22;
        DAT_00fd22 = uVar2 | 0x10;
        ign_altin_edge_b = 0;
        ign_altin_edge_a = 0;
      }
      else {
        uVar5 = ign_altin_edge_b;
        uVar8 = lib_add_u8_sat(uVar5,1);
        ign_altin_cnt_hi = (char)uVar8;
        ign_altin_edge_b = 0;
        ign_altin_edge_a = 0;
      }
    }
    else {
      uVar2 = DAT_00fd22;
      DAT_00fd22 = uVar2 | 8;
      uVar2 = DAT_00fd22;
      DAT_00fd22 = uVar2 & 0xfffb;
      uVar2 = DAT_00fd22;
      if ((uVar2 & 0x10) == 0) {
        ign_altin_edge_b = 0;
        ign_altin_edge_a = 0;
      }
      else {
        uVar5 = ign_altin_edge_a;
        uVar5 = lib_add_u8_sat(uVar5,1);
        ign_altin_cnt_lo = uVar5;
        uVar5 = ign_altin_edge_b;
        uVar8 = lib_add_u8_sat(uVar5,1);
        ign_altin_edge_b = (char)uVar8;
      }
    }
  }
  else {
    uVar8 = DAT_00fd22;
    if ((char)((uVar8 & 4) >> 2) == '\x01') {
      uVar5 = ign_altin_edge_a;
      uVar5 = lib_add_u8_sat(uVar5,1);
      ign_altin_edge_a = uVar5;
      uVar5 = ign_altin_edge_b;
      cVar6 = lib_add_u8_sat(uVar5,1);
      ign_altin_edge_b = cVar6;
      if (cVar6 != -1) {
        bVar7 = ign_altin_edge_a;
        uVar8 = (ushort)bVar7;
        if (uVar8 != 0xff) goto LAB_12b196;
      }
      uVar5 = ign_altin_edge_b;
      uVar8 = 0;
      ign_altin_cnt_hi = uVar5;
      uVar5 = ign_altin_edge_a;
      ign_altin_cnt_lo = uVar5;
    }
    else {
      uVar8 = DAT_00fd22;
      if ((uVar8 & 8) == 0) {
        uVar5 = ign_altin_edge_b;
        bVar7 = lib_add_u8_sat(uVar5,1);
        ign_altin_edge_b = bVar7;
        uVar8 = (ushort)bVar7;
        if (uVar8 == 0xff) {
          uVar5 = ign_altin_edge_b;
          uVar8 = 0;
          ign_altin_cnt_hi = uVar5;
        }
      }
      else {
        uVar5 = ign_altin_edge_b;
        bVar7 = lib_add_u8_sat(uVar5,1);
        ign_altin_edge_b = bVar7;
        uVar8 = (ushort)bVar7;
        if (uVar8 == 0xff) {
          uVar5 = ign_altin_edge_b;
          uVar8 = 0;
          ign_altin_cnt_hi = uVar5;
        }
      }
    }
  }
LAB_12b196:
  uVar5 = (undefined1)(uVar8 >> 8);
  bVar7 = ign_altin_cnt_hi;
  bVar1 = ign_altin_cnt_hi;
  if ((ign_altin_hi_lo == bVar1 || ign_altin_hi_lo < bVar7) &&
     (bVar7 = ign_altin_cnt_hi, bVar7 <= ign_altin_hi_hi)) {
    bVar7 = ign_altin_cnt_lo;
    bVar1 = ign_altin_cnt_lo;
    if ((ign_altin_lo_lo == bVar1 || ign_altin_lo_lo < bVar7) &&
       (bVar7 = ign_altin_cnt_lo, bVar7 <= ign_altin_lo_hi)) {
      uVar8 = DAT_00fd20;
      DAT_00fd20 = uVar8 & 0xdfff;
      uVar8 = DAT_00fd20;
      DAT_00fd20 = uVar8 & 0x7fff;
    }
    else {
      bVar7 = ign_altin_cnt_lo;
      bVar1 = ign_altin_cnt_lo;
      if ((ign_altin_lo2_lo == bVar1 || ign_altin_lo2_lo < bVar7) &&
         (bVar7 = ign_altin_cnt_lo, bVar7 <= ign_altin_lo2_hi)) {
        uVar8 = DAT_00fd20;
        DAT_00fd20 = uVar8 | 0x2000;
        uVar8 = DAT_00fd20;
        DAT_00fd20 = uVar8 & 0x7fff;
      }
      else {
        uVar8 = DAT_00fd20;
        DAT_00fd20 = uVar8 | 0x8000;
      }
    }
  }
  else {
    uVar8 = DAT_00fd20;
    DAT_00fd20 = uVar8 | 0x8000;
  }
  uVar8 = ff_capture_flags;
  if ((uVar8 & 0x2000) != 0) {
    uVar8 = DAT_00fd20;
    if ((uVar8 & 0x8000) == 0) {
      dtc2_set_clear_fault(0,0x16,0);
      ign_altin_debounce_b = ign_altin_debounce_b_init;
      uVar5 = extraout_RH4_00;
    }
    else {
      dtc2_set_clear_fault(1,0x16,0);
      cVar6 = ign_altin_debounce_b;
      uVar5 = extraout_RH4;
      if (cVar6 == '\0') {
        uVar8 = DAT_00fd20;
        DAT_00fd20 = uVar8 & 0xdfff;
      }
    }
  }
LAB_12b246:
  if ((ign_knk_opts & 4) == 0) {
    uVar8 = DAT_00fd20;
    uVar2 = eng_throttle_flags;
    eng_throttle_flags = uVar2 & 0xfffe | (uVar8 & 0x1000) >> 0xc;
  }
  else {
    uVar8 = DAT_00fd20;
    uVar2 = eng_throttle_flags;
    eng_throttle_flags = uVar2 & 0xfffe | (uVar8 & 0x2000) >> 0xd;
  }
  uVar8 = eng_throttle_flags;
  if ((uVar8 & 1) == 0) {
    cVar6 = ign_altin_e00f;
    if (cVar6 == '\0') {
      uVar8 = DAT_00fd20;
      DAT_00fd20 = uVar8 & 0xfbff;
    }
  }
  else {
    uVar8 = DAT_00fd20;
    DAT_00fd20 = uVar8 | 0x400;
    ign_altin_e00f = ign_altin_e00f_init;
  }
  if ((ign_knk_opts & 4) == 0) {
    uVar8 = eng_throttle_flags;
    if ((uVar8 & 1) == 0) {
      uVar9 = CONCAT11(uVar5,ign_altin_e05c_init);
      ign_altin_debounce_c = ign_altin_e05c_init;
    }
    else {
      cVar6 = ign_altin_debounce_c;
      uVar9 = CONCAT11(uVar5,cVar6);
      if (cVar6 == '\0') {
        uVar8 = ff_capture_flags;
        ff_capture_flags = uVar8 | 0x2000;
        uVar8 = status_fd7a;
        status_fd7a = uVar8 | 1;
      }
    }
  }
  else {
    uVar8 = DAT_00fd20;
    if (((uVar8 & 0x4000) == 0) || (uVar8 = DAT_00fd20, (uVar8 & 0x8000) != 0)) {
      uVar9 = CONCAT11(uVar5,ign_altin_e05c_init);
      ign_altin_debounce_c = ign_altin_e05c_init;
    }
    else {
      cVar6 = ign_altin_debounce_c;
      uVar9 = CONCAT11(uVar5,cVar6);
      if (cVar6 == '\0') {
        uVar8 = ff_capture_flags;
        ff_capture_flags = uVar8 | 0x2000;
        uVar8 = status_fd7a;
        status_fd7a = uVar8 | 1;
      }
    }
  }
  uVar3 = DAT_00fd20;
  uVar2 = eng_throttle_flags;
  uVar8 = DAT_00fd20;
  DAT_00fd20 = uVar8 & 0xfdff | (uVar2 & 1) << 9;
  uVar8 = DAT_00fd20;
  if (((uVar8 & 0x100) == 0) && (uVar8 = eng_throttle_flags, (uVar8 & 1) != 0)) {
    uVar8 = DAT_00fd20;
    DAT_00fd20 = uVar8 | 0x100;
  }
  return uVar9;
}



//////// out_dash_gauge_pwm_update @ 12b2bc  size 400
// callers: 13932a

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
    uVar7 = DAT_00fd22;
    uVar5 = DAT_00fd6e;
    if ((bool)((byte)((uVar7 & 0x40) >> 6) ^ ((byte)((ushort)uVar5 >> 8) & 8) >> 3)) {
      uVar7 = DAT_00fd22;
      DAT_00fd22 = uVar7 | 0x80;
      uVar7 = DAT_00fd6e;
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
    uVar7 = DAT_00fd22;
    if ((uVar7 & 0x80) == 0) {
      uVar7 = DAT_00fd20;
      if ((uVar7 & 0x200) == 0) {
        out_dash_pwm_period = 0x1194;
      }
      else {
        uVar7 = fuel_cut_flags;
        if ((uVar7 & 4) == 0) {
          uVar7 = DAT_00fd2a;
          if ((uVar7 & 0x40) == 0) {
            uVar7 = DAT_00fd6e;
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
        uVar7 = DAT_00fd22;
        DAT_00fd22 = uVar7 & 0xff7f;
        uVar7 = DAT_00fd20;
        if ((uVar7 & 0x200) == 0) {
          out_dash_pwm_period = 0x1194;
        }
        else {
          uVar7 = fuel_cut_flags;
          if ((uVar7 & 4) == 0) {
            uVar7 = DAT_00fd2a;
            if ((uVar7 & 0x40) == 0) {
              uVar7 = DAT_00fd6e;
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
    uVar7 = load_map_ref;
    bVar6 = lib_absdiff_u8(uVar1,uVar7 >> 8);
    if (((out_dash_load_change_thr < bVar6) || (bVar8)) &&
       ((uVar7 = fuel_cut_flags, (uVar7 & 0x8000) != 0 || (uVar7 = sys_mode_fd1e, (uVar7 & 1) != 0))
       )) {
      uVar7 = DAT_00fd20;
      DAT_00fd20 = uVar7 | 0x800;
    }
    else {
      uVar7 = DAT_00fd20;
      DAT_00fd20 = uVar7 & 0xf7ff;
    }
    uVar7 = DAT_00fd6e;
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
  uVar4 = DAT_00fd6e;
  uVar7 = DAT_00fd22;
  DAT_00fd22 = uVar7 & 0xffbf | ((uVar4 & 0x800) >> 0xb) << 6;
  uVar7 = ign_knk_opts & 4;
  if ((((ign_knk_opts & 4) != 0) && (uVar4 = DAT_00fd22, (uVar4 & 0x20) == 0)) &&
     (uVar4 = ff_capture_flags, (uVar4 & 0x2000) != 0)) {
    hw_cc28_int_disable();
    uVar7 = hw_init_cc28_dash_pwm();
    uVar4 = DAT_00fd22;
    DAT_00fd22 = uVar4 | 0x20;
  }
  return uVar7;
}



//////// ign_crank_mode_init @ 12b44c  size 100
// callers: 12c5e8

/* [med/b23] crank-mode ignition init: ign_mode=0, compute crank advance, fill ign_adv_cyl[4],
   ign_adv_next=0x3F, out_ign_load_isr_vars, dwell_calc, clear history */

void ign_crank_mode_init(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  ign_mode = 0;
  ign_state_e2a7 = 0;
  uVar3 = DAT_00fd22;
  DAT_00fd22 = uVar3 | 0x100;
  uVar3 = DAT_00fd22;
  DAT_00fd22 = uVar3 & 0xfbff;
  uVar3 = DAT_00fd22;
  DAT_00fd22 = uVar3 & 0xfdff;
  uVar3 = DAT_00fd22;
  DAT_00fd22 = uVar3 & 0xf7ff;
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
  DAT_00e11e = 0;
  DAT_00e11c = 0;
  ign_adv_delta_hist = 0;
  DAT_00e11f = 0;
  DAT_00e11d = 0;
  DAT_00e11b = 0;
  DAT_00e118 = 0x3f;
  ign_blend_e108 = 0;
  return;
}



//////// ign_blend_state_reset @ 12b4b0  size 14
// callers: 12c3ca

/* [low/b23] reset ignition transition blend state E0FF=0x3F, E108=0 */

void ign_blend_state_reset(void)

{
  DAT_00e118 = 0x3f;
  ign_blend_e108 = 0;
  return;
}



//////// ign_final_advance @ 12b4be  size 422
// callers: 139148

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
  if ((((ign_final_mode_opts & 0x10) == 0) || (uVar8 = fuel_cut_flags, (uVar8 & 2) != 0)) ||
     (bVar1 = eng_speed_rpm32, bVar1 < DAT_108b1a)) {
    uVar5 = ign_mode_advance_sum();
    ign_adv_sum = uVar5;
    cVar9 = '\x01';
  }
  else if ((ign_final_mode_opts & 8) == 0) {
    if ((ign_final_mode_opts & 4) == 0) {
      sVar7 = ign_mode_advance_sum();
      ign_adv_sum = sVar7 + (ushort)DAT_108b1b;
      cVar9 = '\x01';
    }
    else {
      bVar1 = ign_base_adv;
      ign_adv_sum = (ushort)bVar1 + (ushort)DAT_108b1b;
    }
  }
  else {
    cVar9 = '\0';
    if ((ign_final_mode_opts & 4) != 0) {
      cVar9 = '\x02';
    }
    ign_adv_sum = (ushort)ign_fixed_adv;
  }
  uVar8 = 0;
  do {
    uVar6 = ign_adv_sum;
    if (cVar9 == '\x02') {
      uVar6 = uVar6 + *(byte *)((uint3)uVar8 + 0x108b1c);
    }
    else if ((cVar9 == '\x01') && (sVar7 = ign_mode, sVar7 == 1)) {
      uVar6 = uVar6 - (byte)(&knk_retard_applied)[uVar8];
    }
    if (((ign_fixed_adv_override_opt & 1) != 0) && ((ign_fixed_adv_override_opt & 2) != 0)) {
      bVar1 = sens_map_obd;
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
  uVar4 = DAT_00e11c;
  ign_adv_delta_hist = uVar4;
  uVar4 = DAT_00e11d;
  DAT_00e11b = uVar4;
  uVar4 = DAT_00e11e;
  DAT_00e11c = uVar4;
  uVar4 = DAT_00e11f;
  DAT_00e11d = uVar4;
  uVar8 = DAT_00fd22;
  if ((uVar8 & 0x200) == 0) {
    DAT_00e11f = 0;
    uVar8 = DAT_00fd22;
    if ((uVar8 & 0x400) == 0) {
      DAT_00e11e = 0;
    }
    else {
      uVar8 = sys_mode_fd1e;
      if ((uVar8 & 8) == 0) {
        uVar3 = ign_idle_adv;
        uVar4 = ign_adv_next;
        uVar4 = lib_sub_u8_to_s8_sat(uVar3,uVar4);
        DAT_00e11e = uVar4;
      }
      else {
        DAT_00e11e = 0;
        DAT_00e11f = 0;
      }
    }
  }
  else {
    uVar8 = DAT_00fd1e;
    if (((uVar8 & 0x80) == 0) && (cVar9 = ign_blend_e108, cVar9 == '\0')) {
      DAT_00e11e = 0;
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
      DAT_00e11f = (char)sVar7;
    }
    else {
      DAT_00e11f = 0;
      DAT_00e11d = 0;
      DAT_00e11b = 0;
      DAT_00e11e = 0;
    }
  }
  out_ign_load_isr_vars();
  return;
}



//////// ign_crank_adv_refresh @ 12b664  size 36
// callers: 13956a

/* [med/b23] when not FD1E.12: recompute crank advance and refill ign_adv_cyl[4],
   out_ign_load_isr_vars (256 ms) */

void ign_crank_adv_refresh(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = immo_comm_flags;
  if ((uVar3 & 0x8000) == 0) {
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



//////// lib_mask_select_fdfb @ 12b688  size 34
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



//////// ign_mode_advance_sum @ 12b6aa  size 776
// callers: 12b4be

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
    if ((short)(uVar15 - bRam108b22) < (short)(ushort)bVar13) {
      uVar15 = DAT_00fd22;
      DAT_00fd22 = uVar15 & 0xfeff;
      uVar15 = eng_throttle_flags;
      if (((uVar15 & 0x20) == 0) &&
         ((uVar15 = DAT_00fd8c, (uVar15 & 0x1000) == 0 ||
          (uVar15 = diag_fault_flags, (uVar15 & 0x1000) == 0)))) {
        ign_mode = 1;
        uVar15 = DAT_00fd22;
        DAT_00fd22 = uVar15 | 0x800;
      }
      else {
        ign_mode = 2;
      }
    }
    goto LAB_12b7fe;
  }
  if (sVar12 != 1) {
    if (sVar12 != 2) {
      uVar15 = DAT_00fd22;
      DAT_00fd22 = uVar15 & 0xfbff;
      uVar15 = DAT_00fd22;
      DAT_00fd22 = uVar15 & 0xfeff;
      ign_mode = 1;
      uVar15 = DAT_00fd22;
      DAT_00fd22 = uVar15 | 0x800;
      sVar12 = err_bad_param_cnt;
      err_bad_param_cnt = sVar12 + 1;
      goto LAB_12b7fe;
    }
    if (ign_mode_thresholds <= bVar13) {
      uVar15 = (ushort)ign_mode_thresholds;
    }
    bVar13 = eng_speed_rpm32;
    if ((short)(ushort)bVar13 < (short)(uVar15 - bRam108b23)) {
      uVar15 = DAT_00fd22;
      DAT_00fd22 = uVar15 & 0xfbff;
      ign_mode = 0;
      goto LAB_12b7fe;
    }
    uVar15 = eng_throttle_flags;
    if (((uVar15 & 0x20) != 0) ||
       ((uVar15 = DAT_00fd8c, (uVar15 & 0x1000) != 0 &&
        (uVar15 = diag_fault_flags, (uVar15 & 0x1000) != 0)))) {
      uVar15 = DAT_00fd4a;
      if ((uVar15 & 0x800) != 0) {
        bVar13 = idle_target_rpm32;
        bVar3 = eng_speed_rpm32;
        if ((ushort)bVar13 + (ushort)bRam108b28 < (ushort)bVar3) goto LAB_12b7de;
      }
      uVar15 = DAT_00fd4a;
      if ((uVar15 & 0x800) != 0) goto LAB_12b7fe;
      bVar13 = idle_target_rpm32;
      bVar3 = eng_speed_rpm32;
      if ((ushort)bVar3 <= (ushort)bVar13 + (ushort)bRam108b27) goto LAB_12b7fe;
    }
LAB_12b7de:
    uVar15 = DAT_00fd22;
    DAT_00fd22 = uVar15 & 0xfbff;
    ign_mode = 1;
    ign_antijerk_filt_reset();
    uVar15 = DAT_00fd22;
    DAT_00fd22 = uVar15 | 0x800;
    goto LAB_12b7fe;
  }
  bVar3 = eng_speed_rpm32;
  if (bRam108b24 <= bVar3) goto LAB_12b7fe;
  if (ign_mode_thresholds <= bVar13) {
    uVar15 = (ushort)ign_mode_thresholds;
  }
  bVar13 = eng_speed_rpm32;
  if ((short)(ushort)bVar13 < (short)(uVar15 - bRam108b23)) {
    uVar15 = DAT_00fd22;
    DAT_00fd22 = uVar15 & 0xfdff;
    ign_mode = 0;
    goto LAB_12b7fe;
  }
  uVar15 = eng_throttle_flags;
  if (((uVar15 & 0x20) == 0) &&
     ((uVar15 = DAT_00fd8c, (uVar15 & 0x1000) == 0 ||
      (uVar15 = diag_fault_flags, (uVar15 & 0x1000) == 0)))) goto LAB_12b7fe;
  uVar15 = DAT_00fd4a;
  if ((uVar15 & 0x800) == 0) {
LAB_12b75e:
    uVar15 = DAT_00fd4a;
    if ((uVar15 & 0x800) != 0) goto LAB_12b7fe;
    bVar13 = idle_target_rpm32;
    bVar3 = eng_speed_rpm32;
    if ((ushort)bVar13 + (ushort)bRam108b25 < (ushort)bVar3) goto LAB_12b7fe;
  }
  else {
    bVar13 = idle_target_rpm32;
    bVar3 = eng_speed_rpm32;
    if ((ushort)bVar13 + (ushort)ign_idle_spark_band < (ushort)bVar3) goto LAB_12b75e;
  }
  uVar15 = DAT_00fd22;
  DAT_00fd22 = uVar15 & 0xfdff;
  ign_mode = 2;
  ign_antijerk_filt_reset();
LAB_12b7fe:
  sVar12 = ign_mode;
  if (sVar12 == 0) {
    uVar15 = DAT_00fd22;
    DAT_00fd22 = uVar15 | 0x100;
    ign_state_e2a7 = 0;
    ign_antijerk_idle_corr(0);
    ign_crank_advance_calc();
    bVar13 = ign_crank_adv;
    uVar15 = (ushort)bVar13;
  }
  else if (sVar12 == 2) {
    uVar15 = DAT_00fd22;
    DAT_00fd22 = uVar15 | 0x400;
    ign_state_e2a7 = 0x20;
    ign_idle_advance_calc();
    ign_antijerk_idle_corr(1);
    uVar15 = sys_mode_fd1e;
    if ((uVar15 & 8) == 0) {
      bVar3 = ign_idle_adv;
      cVar2 = ign_idle_speed_corr;
      cVar9 = ign_cyl_trim;
      bVar13 = ign_retard_evt_fd20_4;
      uVar15 = ((ushort)bVar3 + (short)cVar2 + (short)cVar9) - (ushort)bVar13;
    }
    else {
      uVar15 = DAT_00fd22;
      if ((uVar15 & 0x8000) == 0) {
        bVar13 = ign_crank_adv;
        uVar15 = (ushort)bVar13;
        ign_state_e107 = bRam108b2a;
      }
      else {
        uVar14 = ign_state_e107;
        bVar13 = lib_add_u8_sat(uVar14,1);
        ign_state_e107 = bVar13;
        if (bVar13 < bRam108b2a) {
          uVar15 = ign_adv_sum;
        }
        else {
          sVar12 = ign_adv_sum;
          uVar15 = (ushort)bRam108b29 + sVar12;
          ign_state_e107 = 0;
        }
        bVar13 = ign_idle_adv;
        uVar1 = (ushort)bVar13;
        if ((short)uVar1 <= (short)uVar15) {
          uVar15 = uVar1;
        }
        if ((short)uVar1 <= (short)uVar15) {
          uVar1 = DAT_00fd22;
          DAT_00fd22 = uVar1 | 0x800;
          ign_state_e107 = 0;
        }
      }
    }
  }
  else {
    uVar15 = DAT_00fd22;
    DAT_00fd22 = uVar15 | 0x200;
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
    uVar1 = DAT_00fd1e;
    if ((uVar1 & 0x80) == 0) {
      cVar2 = ign_blend_e108;
      if (cVar2 == '\0') {
        DAT_00e118 = 0x3f;
      }
      else {
        uVar14 = lib_sub_u8_floor0(cVar2,uRam108b2b);
        ign_blend_e108 = uVar14;
        lib_axis_save_x();
        uVar14 = sens_map;
        lib_axis_search_u8_y(0x5dc5,uVar14);
        uVar14 = lib_interp2d_u8(0xbe0);
        DAT_00e118 = uVar14;
        uVar14 = ign_blend_e108;
        lib_mul32(uVar15);
        uVar15 = lib_add_s16_sat(CONCAT11(extraout_RL5,extraout_RH4));
      }
    }
    else {
      lib_axis_save_x();
      uVar14 = sens_map;
      lib_axis_search_u8_y(0x5dc5,uVar14);
      uVar15 = DAT_00fd1e;
      if ((uVar15 & 0x100) == 0) {
        uVar14 = lib_interp2d_u8(0xb2c);
        DAT_00e118 = uVar14;
        ign_blend_e108 = 0;
      }
      else {
        uVar14 = lib_interp2d_u8(0xbe0);
        DAT_00e118 = uVar14;
        ign_blend_e108 = 0xff;
      }
      bVar13 = DAT_00e118;
      uVar15 = (ushort)bVar13;
    }
  }
  return uVar15;
}



//////// out_ign_load_isr_vars @ 12b9b2  size 76
// callers: 12b4be 12b44c 12b664

/* [high/b23] F756..F759 = 0xFF - per-cyl advance E0FB..E0FE (reused existing name) */

void out_ign_load_isr_vars(void)

{
  char cVar1;
  ushort uVar2;
  
  ign_coil_a_test_off = 0;
  ign_coil_a_test_on = 0;
  uVar2 = DAT_00fd5c;
  DAT_00fd5c = uVar2 & 0xf7ff;
  cVar1 = ign_adv_cyl;
  ign_adv_isr_k0 = -1 - cVar1;
  cVar1 = DAT_00e115;
  ign_adv_isr_k1 = -1 - cVar1;
  cVar1 = DAT_00e116;
  ign_adv_isr_k2 = -1 - cVar1;
  cVar1 = DAT_00e117;
  ign_adv_isr_k3 = -1 - cVar1;
  DAT_00f755 = ign_out_f755;
  return;
}



//////// dwell_calc @ 12b9fe  size 324
// callers: 12b44c 1393f4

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
  
  if ((sens_opt_byte_13d & 4) == 0) {
    uVar5 = adc_ubatt;
    lib_axis_search_u16_x(0x2c98,uVar5);
    bVar4 = lib_interp1d_u8(0xc99);
    uVar5 = crank_rpm_word;
    lib_axis_search_u16_x(0x2c8e,uVar5);
    uVar6 = lib_interp1d_u8(0xc95);
    sVar7 = ((ushort)bVar4 * (uVar6 & 0xff) >> 7) + (short)DAT_11212a;
    if (sVar7 < 0) {
      sVar7 = 0;
    }
    ign_dwell_time = sVar7 << 4;
    ign_evt_timer = 0;
    uVar6 = DAT_00fd22;
    DAT_00fd22 = uVar6 & 0xefff;
    return;
  }
  uVar5 = adc_ubatt;
  uVar6 = lib_sub_u16_floor0(uVar5,0x3000);
  uVar3 = lib_limit_u8(uVar6 >> 7);
  DAT_00e2d8 = uVar3;
  uVar6 = fuel_cut_flags;
  if ((((uVar6 & 0x2000) == 0) && (uVar6 = fuel_cut_flags, (uVar6 & 0x4000) == 0)) &&
     (uVar6 = fuel_cut_flags, (uVar6 & 0x8000) == 0)) {
    uVar5 = DAT_00e3b4;
    bVar4 = sens_tps;
    uVar5 = lib_lerp_u16(uVar5,(ushort)bVar4 << 8,(ushort)(byte)PTR_DAT_108d45 << 8);
    DAT_00e3b4 = uVar5;
  }
  else {
    bVar4 = sens_tps;
    DAT_00e3b4 = (ushort)bVar4 << 8;
  }
  uVar6 = DAT_00e3b4;
  bVar4 = sens_tps;
  if (uVar6 >> 8 < (ushort)bVar4) {
    uVar2 = sens_tps;
    uVar6 = DAT_00e3b4;
    if (uVar6 >> 8 < 0x100) {
      uVar6 = DAT_00e3b4;
      uVar6 = uVar6 >> 8;
    }
    else {
      uVar6 = 0xff;
    }
    bVar4 = lib_sub_u8_floor0(uVar2,uVar6);
    if (DAT_108d43 < bVar4) {
      ign_evt_timer = DAT_108d44;
      uVar6 = DAT_00fd22;
      DAT_00fd22 = uVar6 | 0x1000;
      goto LAB_12baa4;
    }
  }
  cVar1 = ign_evt_timer;
  if (cVar1 == '\0') {
    uVar6 = DAT_00fd22;
    DAT_00fd22 = uVar6 & 0xefff;
  }
LAB_12baa4:
  uVar6 = DAT_00fd22;
  if (((uVar6 & 0x1000) == 0) && (uVar6 = DAT_00fd22, (uVar6 & 0x100) == 0)) {
    uVar2 = eng_speed_rpm32;
    uVar6 = lib_interp2d_u8_equidistant(0xca1,0x5db1,uVar3,uVar2);
    ign_dwell_time = (uVar6 & 0xff) << 4;
  }
  else {
    uVar2 = eng_speed_rpm32;
    uVar6 = lib_interp2d_u8_equidistant(0xcf2,0x5db1,uVar3,uVar2);
    ign_dwell_time = (uVar6 & 0xff) << 4;
  }
  return;
}



//////// ign_evt_timer_dec @ 12bb42  size 14
// callers: 139148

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



//////// ign_idlecorr_reset_b @ 12bb50  size 6
// callers: 12c5e8

/* [low/b23] module-reset entry: wrapper calling ign_idlecorr_state_reset (0x12BF52) */

void ign_idlecorr_reset_b(void)

{
  ign_idlecorr_state_reset();
  return;
}



//////// ign_idlecorr_reset_a @ 12bb56  size 6
// callers: 12c3ca

/* [low/b23] module-init entry: wrapper calling ign_idlecorr_state_reset (0x12BF52) */

void ign_idlecorr_reset_a(void)

{
  ign_idlecorr_state_reset();
  return;
}



//////// ign_idlecorr_state_reset @ 12bb5c  size 8
// callers: 12bb56 12bb50

/* [low/b23] clear E109 and FD28.9 (idle-correction/load-step state) */

void ign_idlecorr_state_reset(void)

{
  ushort uVar1;
  
  ign_evt_timer = 0;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xefff;
  return;
}



//////// ign_antijerk_flags_reset @ 12bb64  size 14
// callers: 12c5e8

/* [low/b23] clear FD28 bits 10,11,12,13,14,15 (anti-jerk/idle-corr edge latches) */

void ign_antijerk_flags_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0x7fff;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xfffe;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xfffd;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd22;
  DAT_00fd22 = uVar1 & 0xbfff;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xfffb;
  return;
}



//////// ign_antijerk_idle_corr @ 12bb72  size 1218
// callers: 12b6aa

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
  
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 2) == 0) {
    uVar9 = idle_stepper_flags;
    if ((uVar9 & 2) == 0) {
      bVar8 = idle_target_rpm32;
      bVar6 = eng_speed_rpm32;
      if ((short)((ushort)bVar8 + (short)ign_antijerk_rpm_off) < (short)(ushort)bVar6) {
        uVar9 = idle_stepper_flags;
        idle_stepper_flags = uVar9 | 2;
      }
    }
    uVar9 = out_dash_src_flag;
    if ((uVar9 & 0x200) == 0) {
      uVar9 = idle_stepper_flags;
      if ((uVar9 & 1) == 0) {
        uVar9 = ign_antijerk_rpm_filt;
        uVar13 = crank_rpm_x8;
        uVar4 = crank_rpm_x8;
        if (uVar9 != uVar4 && uVar13 <= uVar9) {
          uVar9 = idle_stepper_flags;
          idle_stepper_flags = uVar9 | 1;
        }
      }
    }
    else {
      uVar9 = idle_stepper_flags;
      idle_stepper_flags = uVar9 & 0xfffe;
    }
    uVar9 = idle_stepper_flags;
    if ((uVar9 & 4) == 0) {
      sVar3 = ign_antijerk_rpm_dev_slow;
      sVar11 = ign_antijerk_rpm_dev;
      sVar2 = ign_antijerk_rpm_dev;
      if (sVar3 != sVar2 && sVar3 - sVar2 < 0 == SBORROW2(sVar3,sVar11)) {
        uVar9 = idle_stepper_flags;
        idle_stepper_flags = uVar9 | 4;
      }
    }
  }
  uVar9 = idle_stepper_flags;
  if (((uVar9 & 2) == 0) ||
     ((uVar9 = DAT_00fd22, (uVar9 & 0x400) != 0 && (cVar12 = ign_retard_evt_fd20_4, cVar12 != '\0'))
     )) {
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
      uVar9 = DAT_00fd22;
      if ((uVar9 & 0x4000) == 0) {
        uVar9 = DAT_00fd22;
        if ((uVar9 & 0x8000) == 0) {
          bVar8 = trans_gear_index;
          uVar7 = *(undefined1 *)((uint3)bVar8 + 0x108d54);
        }
        else {
          uVar7 = DAT_108d53;
        }
      }
      else {
        uVar7 = DAT_108d5b;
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
      uVar13 = DAT_00fd22;
      if ((uVar13 & 0x2000) == 0) {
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
    uVar13 = DAT_00fd22;
    if ((uVar13 & 0x8000) != 0) {
      uVar9 = ign_antijerk_rpm_filt;
      uVar13 = crank_rpm_x8;
      uVar4 = crank_rpm_x8;
      if (uVar9 == uVar4 || uVar9 < uVar13) {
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
        uVar13 = DAT_00fd1e;
        if ((uVar13 & 0x20) == 0) {
          uVar13 = DAT_00fd40;
          if ((uVar13 & 0x8000) == 0) {
            uVar13 = fuel_start_flags;
            if ((uVar13 & 1) == 0) {
              uVar13 = DAT_00fd40;
              if ((uVar13 & 0x2000) == 0) {
                uVar13 = DAT_00fd40;
                if ((uVar13 & 0x4000) == 0) {
                  bVar8 = lib_interp1d_u8_equidistant(0xdbf,0x5dac,cVar1);
                }
                else {
                  bVar8 = lib_interp1d_u8_equidistant(0xdb6,0x5dac,cVar1);
                }
              }
              else {
                bVar8 = lib_interp1d_u8_equidistant(0xdad,0x5dac,cVar1);
              }
            }
            else {
              bVar8 = lib_interp1d_u8_equidistant(0xda4,0x5dac,cVar1);
            }
          }
          else {
            bVar8 = lib_interp1d_u8_equidistant(0xd9b,0x5dac,cVar1);
          }
        }
        else {
          uVar13 = DAT_00fd40;
          if ((uVar13 & 0x8000) == 0) {
            uVar13 = fuel_start_flags;
            if ((uVar13 & 1) == 0) {
              uVar13 = DAT_00fd40;
              if ((uVar13 & 0x2000) == 0) {
                uVar13 = DAT_00fd40;
                if ((uVar13 & 0x4000) == 0) {
                  bVar8 = lib_interp1d_u8_equidistant(0xd92,0x5dac,cVar1);
                }
                else {
                  bVar8 = lib_interp1d_u8_equidistant(0xd89,0x5dac,cVar1);
                }
              }
              else {
                bVar8 = lib_interp1d_u8_equidistant(0xd80,0x5dac,cVar1);
              }
            }
            else {
              bVar8 = lib_interp1d_u8_equidistant(0xd77,0x5dac,cVar1);
            }
          }
          else {
            bVar8 = lib_interp1d_u8_equidistant(0xd6e,0x5dac,cVar1);
          }
        }
        uVar13 = DAT_00fd4a;
        if ((uVar13 & 0x800) == 0) {
          uVar13 = DAT_00fd40;
          if ((uVar13 & 0x8000) == 0) {
            uVar13 = fuel_start_flags;
            if ((uVar13 & 1) == 0) {
              uVar13 = DAT_00fd40;
              if ((uVar13 & 0x2000) == 0) {
                uVar13 = DAT_00fd40;
                if ((uVar13 & 0x4000) == 0) {
                  uVar13 = (ushort)DAT_108d68;
                }
                else {
                  uVar13 = (ushort)DAT_108d67;
                }
              }
              else {
                uVar13 = (ushort)DAT_108d66;
              }
            }
            else {
              uVar13 = (ushort)DAT_108d65;
            }
          }
          else {
            uVar13 = (ushort)DAT_108d64;
          }
          local_c = (ushort)DAT_108d5e;
        }
        else {
          uVar13 = DAT_00fd40;
          if ((uVar13 & 0x8000) == 0) {
            uVar13 = fuel_start_flags;
            if ((uVar13 & 1) == 0) {
              uVar13 = DAT_00fd40;
              if ((uVar13 & 0x2000) == 0) {
                uVar13 = DAT_00fd40;
                if ((uVar13 & 0x4000) == 0) {
                  uVar13 = (ushort)DAT_108d63;
                }
                else {
                  uVar13 = (ushort)DAT_108d62;
                }
              }
              else {
                uVar13 = (ushort)DAT_108d61;
              }
            }
            else {
              uVar13 = (ushort)DAT_108d60;
            }
          }
          else {
            uVar13 = (ushort)DAT_108d5f;
          }
          if (DAT_108d5c < bVar8) {
            bVar8 = DAT_108d5c;
          }
          local_c = (ushort)DAT_108d5d;
        }
      }
      else {
        uVar13 = DAT_00fd4a;
        if ((uVar13 & 0x800) == 0) {
          uVar13 = (ushort)DAT_108d69;
          local_c = (ushort)DAT_108d5e;
          bVar8 = DAT_108d6b;
        }
        else {
          uVar13 = (ushort)DAT_108d6a;
          local_c = (ushort)DAT_108d5d;
          bVar8 = DAT_108d6c;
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
    goto LAB_12c026;
  }
  ign_idle_speed_corr = 0;
  if (param_1 != 2) {
    ign_antijerk_corr = 0;
    goto LAB_12c026;
  }
  bVar8 = eng_speed_rpm32;
  param_1 = (ushort)bVar8;
  if (((bVar8 <= DAT_108dc8) && (uVar9 = DAT_00fd22, (uVar9 & 0x2000) != 0)) &&
     (uVar9 = idle_stepper_flags, (uVar9 & 4) != 0)) {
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
    param_1 = lib_interp1d_u8_equidistant(0xdd3,0x5dac,uVar7);
    param_1 = param_1 & 0xff;
    if (param_1 < uVar9) {
      uVar13 = DAT_00fd22;
      if ((uVar13 & 0x4000) == 0) {
        local_c = 0;
        lib_axis_save_x();
        uVar7 = sens_map;
        lib_axis_search_u8_y(0x5dc5,uVar7);
        bVar6 = lib_interp2d_u8(0xde3);
        bVar8 = trans_gear_index;
        uVar7 = lib_limit_u8((short)((ushort)*(byte *)((uint3)bVar8 + 0x108ddc) * (ushort)bVar6) >>
                             6);
      }
      else {
        local_c = (ushort)DAT_108dca;
        uVar7 = DAT_108dc9;
      }
      sVar11 = lib_mul_u16_q8_sat16(uVar9,uVar7);
      local_c = sVar11 + local_c;
      uVar9 = DAT_00fd40;
      param_1 = local_c;
      if ((uVar9 & 0x8000) == 0) {
LAB_12bf94:
        uVar9 = fuel_start_flags;
        if (((uVar9 & 1) == 0) ||
           (param_1 = CONCAT11((char)(param_1 >> 8),ign_mode2_opt_byte) & 0xff08,
           (ign_mode2_opt_byte & 8) == 0)) {
          uVar9 = DAT_00fd40;
          if (((uVar9 & 0x2000) == 0) ||
             (param_1 = CONCAT11((char)(param_1 >> 8),ign_mode2_opt_byte) & 0xff08,
             (ign_mode2_opt_byte & 8) == 0)) {
            uVar7 = load_map_rel;
            bVar8 = lib_interp1d_u8_equidistant(0xea0,0x5dac,uVar7);
            bVar6 = sens_coolant;
            if ((bVar6 <= DAT_108dcb) && ((byte)s_880_8DDDDF_FC____108dd2[0] < bVar8)) {
              bVar8 = s_880_8DDDDF_FC____108dd2[0];
            }
            uVar7 = load_map_rel;
            param_1 = lib_interp1d_u8_equidistant(0xe97,0x5dac,uVar7);
            uVar9 = param_1 & 0xff;
          }
          else {
            uVar9 = (ushort)DAT_108dd0;
            bVar8 = DAT_108dd1;
          }
        }
        else {
          uVar9 = (ushort)DAT_108dce;
          bVar8 = DAT_108dcf;
        }
      }
      else {
        param_1 = CONCAT11((char)(local_c >> 8),ign_mode2_opt_byte) & 0xff08;
        if ((ign_mode2_opt_byte & 8) == 0) goto LAB_12bf94;
        uVar9 = (ushort)DAT_108dcc;
        bVar8 = DAT_108dcd;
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
LAB_12c026:
  return param_1;
}


