
//////// stub_ret_130000 @ 130000  size 2
// callers: 12c90c

/* [high/b26] empty function (single RET), module-init table slot */

void stub_ret_130000(void)

{
  return;
}



//////// lam_reset_with_timer @ 130002  size 24
// callers: 12c9d6

/* [med/b26] lam_reset then seed closed-loop timer E3F0 (cal 0x2810 if FD90.11 else 0) */

void lam_reset_with_timer(void)

{
  ushort uVar1;
  
  lam_reset();
  uVar1 = DAT_00fd90;
  if ((uVar1 & 0x800) == 0) {
    lam_cl_timer = 0;
    return;
  }
  lam_cl_timer = lam_cl_timer_max;
  return;
}



//////// lam_reset_wrap_13001a @ 13001a  size 6
// callers: 12c7c0

/* [high/b26] wrapper calling lam_reset */

void lam_reset_wrap_13001a(void)

{
  lam_reset();
  return;
}



//////// lam_reset_wrap_130020 @ 130020  size 6
// callers: 12c8a2

/* [high/b26] wrapper calling lam_reset */

void lam_reset_wrap_130020(void)

{
  lam_reset();
  return;
}



//////// lam_state_machine @ 130026  size 702
// callers: 13895c

/* [high/b26] closed-loop enable + state machine E3E0, open-loop full-load ramp */

void lam_state_machine(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  byte bVar6;
  ushort uVar7;
  undefined2 uVar8;
  undefined1 uVar9;
  
  lam_calc_ol_target();
  lam_fullload_delay();
  lam_overrun_check();
  sVar4 = lam_state;
  if (sVar4 != 0) {
    sVar4 = lam_cl_wait;
    if (sVar4 == 0) {
LAB_130056:
      uVar3 = DAT_00fd2e;
      DAT_00fd2e = uVar3 | 0x2000;
    }
    else {
      uVar3 = DAT_00fd32;
      if ((uVar3 & 1) != 0) {
        uVar8 = lam_cl_wait_init;
        uVar7 = lib_mul_u16_q8_sat16(DAT_109554,uVar8);
        uVar3 = lam_cl_wait;
        uVar5 = lam_cl_wait;
        if (uVar7 != uVar5 && uVar3 <= uVar7) goto LAB_130056;
      }
    }
  }
  uVar3 = fuel_enrich_flags;
  if (((uVar3 & 0x8000) == 0) && (uVar3 = DAT_00fd90, (uVar3 & 0x80) == 0)) {
    uVar9 = DAT_10955c;
  }
  else {
    uVar9 = DAT_10955b;
  }
  bVar2 = eng_speed_rpm32;
  if (((((bVar2 < lam_cl_max_rpm32) && (uVar3 = DAT_00fd2e, (uVar3 & 0x2000) != 0)) &&
       (uVar3 = fuel_cut_flags, (uVar3 & 1) == 0)) &&
      ((uVar3 = eng_throttle_flags, (uVar3 & 0x20) == 0 ||
       (bVar2 = sens_coolant, DAT_10955a < bVar2)))) && (uVar3 = inj_eff_pw, lam_cl_min_pw < uVar3))
  {
    bVar2 = load_baro_inv;
    bVar6 = lib_sub_u8_floor0(uVar9,(ushort)bVar2 * (ushort)DAT_10955d >> 8);
    bVar2 = sens_map;
    if (((bVar6 < bVar2) &&
        ((uVar3 = Ram00fddc, (uVar3 & 0x8000) == 0 ||
         (((uVar3 = DAT_00fd92, (uVar3 & 0x8000) == 0 ||
           ((uVar3 = DAT_00fd9e, (uVar3 & 0x8000) == 0 &&
            (uVar3 = DAT_00fde8, (uVar3 & 0x8000) == 0)))) && ((ign_altmode_enable & 4) != 0))))))
       && ((((bVar2 = sens_coolant, lam_cl_min_clt < bVar2 &&
             (uVar3 = DAT_00fd1a, (uVar3 & 0x1000) == 0)) &&
            (uVar3 = fuel_start_flags, (uVar3 & 0x4000) != 0)) &&
           (((uVar3 = eng_throttle_flags, (uVar3 & 1) == 0 &&
             (uVar3 = DAT_00fd22, (uVar3 & 0x1000) == 0)) &&
            ((uVar3 = DAT_00fd22, (uVar3 & 0x2000) == 0 &&
             (uVar3 = diag_status_word2, (uVar3 & 2) == 0)))))))) {
      uVar3 = DAT_00fd30;
      DAT_00fd30 = uVar3 | 0x10;
      goto LAB_1300f4;
    }
  }
  uVar3 = DAT_00fd30;
  DAT_00fd30 = uVar3 & 0xffef;
LAB_1300f4:
  uVar8 = lam_state;
  switch(uVar8) {
  case 0:
    uVar3 = flags_fd1e;
    if ((uVar3 & 0x4000) == 0) {
      uVar9 = sens_coolant;
      lib_axis_search_u8_x(0x5adb,uVar9);
      uVar8 = lib_interp1d_u16((short)&lam_cl_delay_clt);
      lam_cl_wait = uVar8;
      lam_cl_wait_init = uVar8;
      lam_state = 1;
    }
    break;
  case 1:
    uVar3 = DAT_00fd30;
    if ((uVar3 & 1) == 0) {
      uVar3 = DAT_00fd30;
      if (((uVar3 & 0x800) == 0) || (uVar3 = DAT_00fd92, (uVar3 & 0x800) != 0)) {
        uVar3 = DAT_00fd30;
        if ((uVar3 & 0x10) != 0) {
          lam_cl_delay = lam_cl_delay_a;
          lam_state = 3;
        }
      }
      else {
        uVar3 = DAT_00fd30;
        DAT_00fd30 = uVar3 & 0xf7ff;
        uVar3 = DAT_00fd2e;
        DAT_00fd2e = uVar3 & 0xdfff;
        lam_overrun_lean_cnt = 0;
        lam_state = 0;
      }
    }
    else {
      lam_factor = (ushort)lam_ol_default << 8;
      lam_state = 2;
    }
    break;
  case 2:
    uVar3 = DAT_00fd30;
    if ((uVar3 & 1) == 0) {
      lam_factor = 0x8000;
      lam_factor_mean = 0x8000;
      uVar3 = DAT_00fd2e;
      DAT_00fd2e = uVar3 & 0xefff;
      uVar3 = DAT_00fd2e;
      DAT_00fd2e = uVar3 & 0xf7ff;
      uVar3 = DAT_00fd30;
      if ((uVar3 & 0x10) == 0) {
        lam_state = 1;
      }
      else {
        lam_cl_delay = lam_cl_delay_b;
        lam_state = 3;
      }
    }
    break;
  case 3:
    uVar3 = DAT_00fd30;
    if ((uVar3 & 1) == 0) {
      uVar3 = DAT_00fd30;
      if ((uVar3 & 0x10) == 0) {
        lam_factor_mean = 0x8000;
        lam_factor = 0x8000;
        lam_state = 1;
      }
      else {
        cVar1 = lam_cl_delay;
        if (cVar1 == '\0') {
          lam_cl_start();
          uVar3 = DAT_00fd2e;
          DAT_00fd2e = uVar3 | 0x8000;
          lam_state = 4;
        }
      }
    }
    else {
      lam_factor_mean = (ushort)lam_ol_default << 8;
      lam_factor = (ushort)lam_ol_default << 8;
      lam_state = 2;
    }
    break;
  case 4:
    uVar3 = DAT_00fd30;
    if ((uVar3 & 1) == 0) {
      uVar3 = DAT_00fd30;
      if ((uVar3 & 0x10) == 0) {
        lam_factor_mean = 0x8000;
        lam_factor = 0x8000;
        lam_factor_dev = 0;
        uVar3 = immo_status_word;
        immo_status_word = uVar3 & 0xff7f;
        uVar3 = DAT_00fd30;
        DAT_00fd30 = uVar3 & 0xfff7;
        lam_state = 1;
        uVar3 = DAT_00fd2e;
        DAT_00fd2e = uVar3 & 0x7fff;
        uVar3 = DAT_00fd2e;
        DAT_00fd2e = uVar3 & 0xbfff;
        uVar3 = DAT_00fd30;
        DAT_00fd30 = uVar3 & 0xfeff;
      }
    }
    else {
      lam_factor_mean = (ushort)lam_ol_default << 8;
      lam_factor = (ushort)lam_ol_default << 8;
      lam_factor_dev = 0;
      uVar3 = immo_status_word;
      immo_status_word = uVar3 & 0xff7f;
      uVar3 = DAT_00fd30;
      DAT_00fd30 = uVar3 & 0xfff7;
      lam_state = 2;
      uVar3 = DAT_00fd2e;
      DAT_00fd2e = uVar3 & 0x7fff;
      uVar3 = DAT_00fd2e;
      DAT_00fd2e = uVar3 & 0xbfff;
      uVar3 = DAT_00fd30;
      DAT_00fd30 = uVar3 & 0xfeff;
    }
    break;
  default:
    lam_state = 0;
    lam_factor_mean = 0x8000;
    lam_factor = 0x8000;
    lam_factor_dev = 0;
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 & 0xfff7;
    uVar3 = immo_status_word;
    immo_status_word = uVar3 & 0xff7f;
    uVar3 = DAT_00fd2e;
    DAT_00fd2e = uVar3 & 0xefff;
    uVar3 = DAT_00fd2e;
    DAT_00fd2e = uVar3 & 0x7fff;
    uVar3 = DAT_00fd2e;
    DAT_00fd2e = uVar3 & 0xf7ff;
  }
  uVar8 = lam_state;
  switch(uVar8) {
  case 0:
    lam_state_disp = 0;
    break;
  case 1:
    uVar3 = DAT_00fd1a;
    DAT_00fd1a = uVar3 & 0xefff;
    lam_state_disp = 0x10;
    break;
  case 2:
    uVar3 = DAT_00fd2e;
    DAT_00fd2e = uVar3 | 0x1000;
    uVar8 = lam_factor;
    uVar8 = lib_add_u16_sat(uVar8,lam_ol_ramp);
    bVar2 = lam_ol_target;
    uVar8 = lib_clamp_u16(uVar8,0,(ushort)bVar2 << 8);
    lam_factor = uVar8;
    lam_factor_mean = uVar8;
    uVar3 = eng_throttle_flags;
    if (((uVar3 & 0x40) == 0) || (uVar3 = lam_factor, uVar3 >> 8 < (ushort)DAT_109558)) {
      uVar3 = DAT_00fd2e;
      DAT_00fd2e = uVar3 & 0xf7ff;
    }
    else {
      uVar3 = DAT_00fd2e;
      DAT_00fd2e = uVar3 | 0x800;
    }
    lam_state_disp = 0x30;
    break;
  case 3:
    lam_state_disp = 0x20;
    break;
  case 4:
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 | 8;
  }
  return;
}



//////// lam_controller @ 1302e4  size 458
// callers: 138802

/* [high/b26] PI controller dispatcher (jump/integrate/excursion/limp), display codes */

void lam_controller(void)

{
  char cVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  lam_test_enable();
  uVar4 = DAT_00fd30;
  if ((uVar4 & 8) == 0) {
    lam_ctrl_disp = 0;
    lam_forced_dir = 0;
    uVar4 = DAT_00fd30;
    DAT_00fd30 = uVar4 & 0xfffd;
  }
  else {
    bVar2 = sens_coolant;
    if ((((DAT_10955f < bVar2) && (uVar4 = DAT_00fd2c, (uVar4 & 0x10) != 0)) &&
        (uVar4 = DAT_00fd90, (uVar4 & 0x800) == 0)) &&
       ((uVar4 = DAT_00fd2e, (uVar4 & 0x4000) == 0 && (uVar4 = DAT_00fd3a, (uVar4 & 0x4000) == 0))))
    {
      uVar4 = DAT_00fd30;
      DAT_00fd30 = uVar4 | 0x200;
    }
    else {
      uVar4 = DAT_00fd30;
      DAT_00fd30 = uVar4 & 0xfdff;
      cksum_req_sig = lam_cl_guard_cal;
    }
    uVar4 = immo_status_word;
    if ((uVar4 & 0x80) == 0) {
      uVar4 = DAT_00fd30;
      if (((uVar4 & 0x200) == 0) || (cVar1 = lam_cl_armed_flag, cVar1 == '\0')) {
        lam_cl_start();
      }
    }
    else {
      uVar4 = DAT_00fd30;
      if (((uVar4 & 0x200) != 0) && (cVar1 = cksum_req_sig, cVar1 == '\0')) {
        uVar3 = lam_factor_mean;
        lam_factor = uVar3;
        lam_factor_dev = 0;
        lam_cl_armed_flag = DAT_109561;
        uVar4 = immo_status_word;
        immo_status_word = uVar4 & 0xff7f;
      }
    }
    uVar4 = immo_status_word;
    if ((uVar4 & 0x80) == 0) {
      lam_state_disp = 0x44;
      lam_ctrl_disp = 0;
      lam_forced_dir = 0;
      uVar4 = DAT_00fd30;
      DAT_00fd30 = uVar4 & 0xfffd;
      uVar4 = DAT_00fd2e;
      DAT_00fd2e = uVar4 & 0x7fff;
    }
    else {
      uVar4 = DAT_00fd3a;
      if ((uVar4 & 0x4000) == 0) {
        uVar4 = DAT_00fd2e;
        if ((uVar4 & 0x4000) == 0) {
          uVar4 = DAT_00fd30;
          if ((uVar4 & 0x20) == 0) {
            uVar4 = DAT_00fd30;
            if ((uVar4 & 2) == 0) {
              uVar4 = DAT_00fd30;
              if ((((uVar4 & 0x1000) == 0) || (uVar4 = DAT_00fd30, (uVar4 & 0x8000) == 0)) ||
                 (((uVar4 = DAT_00fd30, (uVar4 & 0x4000) != 0 ||
                   (bVar2 = lam_o2_down, bVar2 <= lam_o2_down_lo)) &&
                  ((uVar4 = DAT_00fd30, (uVar4 & 0x4000) == 0 ||
                   (bVar2 = lam_o2_down, lam_o2_down_hi <= bVar2)))))) {
                uVar4 = DAT_00fd30;
                if ((uVar4 & 0x8000) == 0) {
                  lam_integrate();
                }
                else {
                  lam_on_switch();
                }
              }
              else {
                lam_on_switch_avg();
              }
            }
            else {
              uVar4 = DAT_00fd30;
              if ((((uVar4 & 0x1000) == 0) ||
                  ((cVar1 = lam_forced_dir, cVar1 == ' ' &&
                   (bVar2 = lam_o2_down, bVar2 < lam_o2_down_lo2)))) ||
                 ((cVar1 = lam_forced_dir, cVar1 == '\x10' &&
                  (bVar2 = lam_o2_down, lam_o2_down_hi2 < bVar2)))) {
                lam_forced_excursion_end();
              }
              else {
                lam_forced_excursion();
              }
            }
          }
          else {
            lam_on_switch_simple();
          }
          uVar4 = DAT_00fd30;
          if ((uVar4 & 2) == 0) {
            uVar4 = DAT_00fd30;
            if ((uVar4 & 0x4000) == 0) {
              uVar4 = DAT_00fd2e;
              if ((uVar4 & 0x400) == 0) {
                lam_ctrl_disp = 0x30;
              }
              else {
                lam_ctrl_disp = 0x40;
              }
            }
            else {
              uVar4 = DAT_00fd2e;
              if ((uVar4 & 0x400) == 0) {
                lam_ctrl_disp = 0x10;
              }
              else {
                lam_ctrl_disp = 0x20;
              }
            }
          }
          else {
            cVar1 = lam_forced_dir;
            if (cVar1 == ' ') {
              lam_ctrl_disp = 0x60;
            }
            else {
              lam_ctrl_disp = 0x50;
            }
          }
        }
        else {
          uVar3 = diag_catmon_lambda_ref;
          lam_factor = uVar3;
          uVar4 = DAT_00fd30;
          DAT_00fd30 = uVar4 & 0xfffd;
          uVar4 = DAT_00fd3a;
          if ((uVar4 & 0x2000) != 0) {
            uVar4 = DAT_00fd2e;
            DAT_00fd2e = uVar4 & 0xbfff;
            uVar4 = DAT_00fd30;
            DAT_00fd30 = uVar4 | 0x100;
            lam_on_switch_simple();
          }
        }
      }
      else {
        uVar3 = diag_catmon_lambda_ref;
        lam_factor = uVar3;
        uVar4 = DAT_00fd2e;
        DAT_00fd2e = uVar4 | 0x4000;
        uVar4 = DAT_00fd30;
        DAT_00fd30 = uVar4 & 0xfffd;
      }
      uVar4 = DAT_00fd30;
      if ((uVar4 & 0x200) == 0) {
        lam_state_disp = 0x40;
        uVar4 = DAT_00fd2e;
        DAT_00fd2e = uVar4 | 0x8000;
      }
      else {
        lam_state_disp = 0x48;
        uVar4 = DAT_00fd2e;
        DAT_00fd2e = uVar4 & 0x7fff;
      }
    }
  }
  uVar4 = DAT_00fd30;
  if (((uVar4 & 2) == 0) || (cVar1 = lam_forced_dir, cVar1 != '\x10')) {
    uVar4 = DAT_00fd30;
    DAT_00fd30 = uVar4 & 0xfffb;
    return;
  }
  uVar4 = DAT_00fd30;
  DAT_00fd30 = uVar4 | 4;
  return;
}



//////// lam_mean_update @ 1304ae  size 290
// callers: 13866a

/* [med/b26] update mean lambda factor E3D8 (filtered/open/limp) and CL delay/timer counters */

void lam_mean_update(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 extraout_RH4;
  short sVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  int iVar7;
  
  uVar3 = DAT_00fd30;
  if ((uVar3 & 0x100) == 0) {
    uVar3 = DAT_00fd2e;
    if (((uVar3 & 0x4000) == 0) && (uVar3 = DAT_00fd3a, (uVar3 & 0x4000) == 0)) {
      uVar3 = dtc_control_word;
      if (((uVar3 & 0x20) == 0) || (uVar3 = immo_status_word, (uVar3 & 0x80) == 0)) {
        uVar3 = immo_status_word;
        if ((uVar3 & 0x80) != 0) {
          uVar2 = lam_mean_rate;
          uVar5 = lam_factor;
          sVar4 = lam_step_last;
          uVar6 = lib_add_s32_sat(uVar5,0,-((sVar4 >> 0xf) + (ushort)(sVar4 != 0)));
          sVar4 = lam_excursion_accum;
          uVar6 = lib_add_s32_sat((short)uVar6,(short)((uint)uVar6 >> 0x10),
                                  -((sVar4 >> 0xf) + (ushort)(sVar4 != 0)));
          sVar4 = lam_factor_mean;
          lib_add_s32_sat((short)uVar6,(short)((uint)uVar6 >> 0x10),-(ushort)(sVar4 != 0));
          sVar4 = lib_mul32();
          uVar5 = lam_factor_mean;
          iVar7 = lib_add_s32_sat(uVar5,0,CONCAT11((char)sVar4,extraout_RH4),sVar4 >> 8);
          uVar5 = (undefined2)iVar7;
          if ((iVar7 < 0x10000) && (iVar7 < 0)) {
            uVar5 = 0;
          }
          else if ((-1 < iVar7) && (0xffff < iVar7)) {
            uVar5 = 0xffff;
          }
          lam_factor_mean = uVar5;
        }
      }
      else {
        uVar5 = lam_factor_switch_mean;
        lam_factor_mean = uVar5;
      }
    }
  }
  else {
    uVar5 = diag_catmon_lam_mean_snap;
    lam_factor_mean = uVar5;
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 & 0xfeff;
  }
  cVar1 = lam_bias_hold_timer;
  if (cVar1 != '\0') {
    lam_bias_hold_timer = cVar1 + -1;
  }
  cVar1 = lam_cl_delay;
  if (cVar1 != '\0') {
    lam_cl_delay = cVar1 + -1;
  }
  uVar3 = lam_cl_timer;
  if (uVar3 < lam_cl_timer_max) {
    lam_cl_timer = uVar3 + 1;
  }
  return;
}



//////// lam_cl_wait_dec @ 1305d0  size 28
// callers: 138a42

/* [med/b26] decrement closed-loop wait counter E3E4 (floor 0) */

ushort lam_cl_wait_dec(void)

{
  undefined2 uVar1;
  undefined2 in_r4;
  ushort uVar2;
  
  uVar2 = eng_throttle_flags;
  if (((uVar2 & 0x20) == 0) ||
     (uVar2 = CONCAT11((char)((ushort)in_r4 >> 8),ign_mode2_opt_byte) & 0xff02,
     (ign_mode2_opt_byte & 2) != 0)) {
    uVar1 = lam_cl_wait;
    uVar2 = lib_sub_u16_floor0(uVar1,1);
    lam_cl_wait = uVar2;
  }
  return uVar2;
}



//////// lam_reset @ 1305ec  size 62
// callers: 130002 130020 13001a

/* [high/b26] reset primary closed-loop lambda to open-loop neutral (0x8000) and clear flags */

void lam_reset(void)

{
  ushort uVar1;
  
  lam_overrun_lean_cnt = 0;
  lam_state = 0;
  lam_factor_mean = 0x8000;
  lam_factor = 0x8000;
  lam_factor_next = 0x8000;
  lam_factor_dev = 0;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xdfff;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xbfff;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0xfff7;
  uVar1 = immo_status_word;
  immo_status_word = uVar1 & 0xff7f;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xefff;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xf7ff;
  lam_state_disp = 0;
  lam_ctrl_disp = 0;
  lam_forced_dir = 0;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0xfffb;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0x7fff;
  return;
}



//////// lam_calc_ol_target @ 13062a  size 238
// callers: 130026

/* [med/b26] open-loop/full-load lambda target E156 (curves 0x15AE/0x15C2 + component protection) */

void lam_calc_ol_target(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  ushort uVar5;
  byte bVar6;
  short sVar7;
  ushort uVar8;
  
  uVar8 = DAT_00fd50;
  lib_axis_save_x();
  bVar6 = lib_interp1d_u8(*(undefined2 *)((uint3)((uVar8 & 1) != 0) * 2 + 0x111e44));
  bVar4 = sens_map;
  bVar1 = fuel_fullload_thresh;
  bVar2 = fuel_fullload_thresh;
  if ((bVar4 == bVar2 || bVar4 < bVar1) || (bVar6 <= lam_ol_default)) {
    uVar8 = (ushort)lam_ol_default;
  }
  else {
    bVar4 = sens_map;
    bVar1 = fuel_fullload_thresh;
    bVar2 = fuel_fullload_thresh;
    uVar8 = (((ushort)bVar4 - (ushort)bVar1) * ((ushort)bVar6 - (ushort)lam_ol_default)) /
            (0xff - bVar2) + (ushort)lam_ol_default;
  }
  uVar5 = eng_throttle_flags;
  if (((uVar5 & 0x40) != 0) && (uVar8 < DAT_109558)) {
    uVar8 = (ushort)DAT_109558;
  }
  bVar1 = eng_speed_rpm32;
  if (DAT_1095d7 < bVar1) {
    uVar5 = DAT_00fd90;
    if ((uVar5 & 0x200) == 0) {
      bVar1 = knk_retard_adapt_max;
      sVar7 = (ushort)DAT_1095d6 * (ushort)bVar1;
    }
    else {
      sVar7 = (ushort)knk_fallback_retard * (ushort)DAT_1095d6;
    }
    cVar3 = ign_iat_corr;
    if ((cVar3 < '\0') && (uVar5 = DAT_00fd90, (uVar5 & 0x400) == 0)) {
      sVar7 = lib_add_u16_sat(sVar7,-(short)cVar3 * (ushort)DAT_1095d8);
    }
    sVar7 = lib_mul_u16_q14_sat(sVar7,uVar8 << 1);
    uVar8 = uVar8 + sVar7;
  }
  if (0xff < uVar8) {
    uVar8 = 0xff;
  }
  lam_ol_target = (char)uVar8;
  return;
}



//////// lam_cl_start @ 130718  size 68
// callers: 130026 1302e4

/* [med/b26] initialise closed-loop controller (set immo.7, seed mean/counters) */

void lam_cl_start(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = immo_status_word;
  immo_status_word = uVar2 | 0x80;
  uVar2 = DAT_00fd2e;
  DAT_00fd2e = uVar2 & 0xfbff;
  uVar1 = lam_factor;
  lam_factor_mean = uVar1;
  uVar1 = lam_factor;
  lam_factor_switch_mean = uVar1;
  lam_noswitch_accum = 0;
  lam_factor_dev = 0;
  lam_bias_hold_timer = 0;
  lam_mean_rate = lam_mean_rate_cal;
  uVar2 = DAT_00fd30;
  DAT_00fd30 = uVar2 | 0x20;
  cksum_req_sig = lam_cl_guard_cal;
  lam_excursion_accum = 0;
  lam_test_step = 0;
  lam_forced_dir = 0;
  uVar2 = DAT_00fd30;
  DAT_00fd30 = uVar2 & 0xfffd;
  uVar2 = DAT_00fd30;
  DAT_00fd30 = uVar2 & 0xfffb;
  return;
}



//////// lam_calc_pjump @ 13075c  size 182
// callers: 130ca6 13094c 130d80 1308c2

/* [high/b26] proportional jump E158 at sensor switch (curves 0x158F/0x159A/0x15A3) */

void lam_calc_pjump(undefined1 param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  bool bVar3;
  
  uVar2 = DAT_00fd2c;
  if ((uVar2 & 0x10) == 0) {
    bVar1 = sens_map;
    if (DAT_10958e < bVar1) {
      bVar3 = false;
      uVar2 = DAT_00fd30;
      if ((uVar2 & 0x400) == 0) {
        unaff_RL6 = lib_interp1d_u8_equidistant((short)&lam_pjump_rpm,0x5ac2,param_1);
      }
      else {
        uVar2 = load_pred_filt_slow;
        bVar1 = load_map_pred;
        if ((short)((ushort)bVar1 - (uVar2 >> 8)) < (short)(ushort)lam_int_map_dev_pos) {
          uVar2 = load_pred_filt_slow;
          bVar1 = load_map_pred;
          if ((short)-(ushort)lam_int_map_dev_neg < (short)((ushort)bVar1 - (uVar2 >> 8))) {
            bVar3 = true;
          }
          else {
            unaff_RL6 = lib_interp1d_u8_equidistant((short)&lam_pjump_trans_a,0x5ac2,param_1);
          }
        }
        else {
          unaff_RL6 = lib_interp1d_u8_equidistant((short)&lam_pjump_trans_b,0x5ac2,param_1);
        }
      }
      if (!bVar3) {
        uVar2 = fuel_start_flags;
        if ((uVar2 & 1) != 0) {
          unaff_RL6 = lib_add_u8_s8_sat(unaff_RL6,(short)DAT_109576);
        }
        lam_pjump = unaff_RL6;
      }
    }
    else {
      lam_pjump = DAT_10958d;
    }
  }
  else {
    lam_pjump = DAT_10958d;
  }
  return;
}



//////// lam_fullload_delay @ 130812  size 176
// callers: 130026

/* [med/b27] full-load open-loop request FD30.0 with delay curve 0x15DE */

void lam_fullload_delay(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar3 = fuel_cut_flags;
  if ((uVar3 & 0x200) == 0) {
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 & 0xff7f;
    lam_fullload_delay_timer = 0;
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 & 0xfffe;
  }
  uVar3 = DAT_00fd90;
  if ((((((((uVar3 & 0x400) == 0) && (uVar3 = DAT_00fd90, (uVar3 & 0x800) == 0)) &&
         (uVar3 = DAT_00fd90, (uVar3 & 0x2000) == 0)) &&
        ((uVar3 = DAT_00fd90, (uVar3 & 0x1000) == 0 &&
         (bVar2 = load_baro_inv, bVar2 < fuel_fullload_baro_thr)))) &&
       ((bVar2 = knk_retard_adapt_max, bVar2 < fuel_fullload_e12b_thr &&
        ((bVar2 = sens_coolant, bVar2 < fuel_fullload_ect_thr &&
         (bVar2 = eng_speed_rpm32, fuel_fullload_rpm_lo < bVar2)))))) &&
      (bVar2 = eng_speed_rpm32, bVar2 <= fuel_fullload_rpm_hi)) &&
     ((((fuel_options & 0x10) == 0 || (uVar3 = eng_throttle_flags, (uVar3 & 0x40) == 0)) &&
      (uVar3 = DAT_00fd50, (uVar3 & 1) == 0)))) {
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 | 0x40;
  }
  else {
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 & 0xffbf;
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 & 0xff7f;
    lam_fullload_delay_timer = 0;
  }
  uVar3 = fuel_cut_flags;
  if ((((uVar3 & 0x200) != 0) && (uVar3 = DAT_00fd30, (uVar3 & 0x40) != 0)) &&
     ((cVar1 = lam_fullload_delay_timer, cVar1 == '\0' &&
      ((uVar3 = DAT_00fd30, (uVar3 & 1) == 0 && (uVar3 = DAT_00fd30, (uVar3 & 0x80) == 0)))))) {
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 | 0x80;
    uVar4 = crank_rpm_axis;
    uVar4 = lib_interp1d_u8_equidistant((short)&lam_fullload_delay,0x5ac2,uVar4);
    lam_fullload_delay_timer = uVar4;
  }
  uVar3 = fuel_cut_flags;
  if ((uVar3 & 0x200) != 0) {
    uVar3 = DAT_00fd30;
    if ((uVar3 & 0x40) == 0) {
      uVar3 = DAT_00fd30;
      DAT_00fd30 = uVar3 | 1;
      return;
    }
    cVar1 = lam_fullload_delay_timer;
    if (cVar1 == '\0') {
      uVar3 = DAT_00fd30;
      DAT_00fd30 = uVar3 | 1;
      uVar3 = DAT_00fd30;
      DAT_00fd30 = uVar3 & 0xff7f;
    }
  }
  return;
}



//////// lam_on_switch_simple @ 1308c2  size 72
// callers: 1302e4

/* [med/b27] O2-switch P jump without load/speed bias */

void lam_on_switch_simple(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  short sVar5;
  
  uVar3 = DAT_00fd30;
  DAT_00fd30 = uVar3 & 0xffdf;
  uVar2 = crank_rpm_axis;
  lam_calc_pjump(uVar2);
  bVar1 = lam_pjump;
  sVar5 = (ushort)bVar1 * 0x80;
  uVar3 = DAT_00fd30;
  if ((uVar3 & 0x4000) != 0) {
    sVar5 = (ushort)bVar1 * -0x80;
  }
  lam_step_last = sVar5;
  uVar4 = lam_factor;
  uVar4 = lib_add_u16_s16_sat(uVar4,sVar5);
  lam_factor_next = uVar4;
  uVar4 = lam_clamp();
  lam_factor = uVar4;
  lam_factor_hi_prev = (char)((ushort)uVar4 >> 8);
  bVar1 = lam_pjump;
  lam_pjump_prev = (ushort)bVar1;
  return;
}



//////// lam_overrun_check @ 13090a  size 66
// callers: 130026

/* [low/b27] O2 lean debounce during overrun cut -> FD30.11 */

byte lam_overrun_check(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  
  if (((ign_mode2_opt_byte & 2) != 0) || (uVar2 = fuel_cut_flags, (uVar2 & 1) == 0)) {
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 & 0xf7ff;
    lam_overrun_lean_cnt = 0;
    return ign_mode2_opt_byte & 2;
  }
  bVar3 = lam_o2_up;
  if (bVar3 <= lam_overrun_o2_lean_thr) {
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 & 0xf7ff;
    lam_overrun_lean_cnt = 0;
    return bVar3;
  }
  uVar1 = lam_overrun_lean_cnt;
  bVar3 = lib_add_u8_sat(uVar1,1);
  lam_overrun_lean_cnt = bVar3;
  if (lam_overrun_lean_cnt_max < bVar3) {
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 | 0x800;
    return bVar3;
  }
  uVar2 = DAT_00fd30;
  DAT_00fd30 = uVar2 & 0xf7ff;
  return bVar3;
}



//////// lam_on_switch @ 13094c  size 450
// callers: 1302e4

/* [high/b27] apply P jump and load/speed bias on O2 switch */

void lam_on_switch(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined2 uVar8;
  short sVar9;
  
  uVar6 = DAT_00fd2e;
  DAT_00fd2e = uVar6 & 0xfbff;
  cVar2 = lam_mean_rate;
  if (cVar2 != '\0') {
    lam_mean_rate = cVar2 + -1;
  }
  uVar5 = lam_factor;
  bVar1 = lam_factor_hi_prev;
  uVar5 = lib_absdiff_u16(uVar5,(ushort)bVar1 << 8);
  lam_factor_dev = uVar5;
  uVar3 = crank_rpm_axis;
  lam_calc_pjump(uVar3);
  uVar6 = lam_noswitch_accum;
  bVar1 = lam_pjump;
  uVar6 = lib_add_u16_sat(uVar6 >> 1,(ushort)bVar1 << 7);
  if (0x7fff < uVar6) {
    uVar6 = 0x7fff;
  }
  uVar5 = lam_noswitch_accum;
  bVar1 = lam_pjump;
  uVar5 = lib_add_s16_sat_pos(uVar5,(ushort)bVar1 << 7);
  sVar9 = lam_pjump_prev;
  uVar5 = lib_add_s16_sat_pos(sVar9 << 7,uVar5);
  if ((inj_start_opts & 0x80) == 0) {
    uVar7 = DAT_00fd2c;
    if ((uVar7 & 0x10) == 0) {
      bVar1 = vss_speed;
      if (bVar1 < DAT_109563) {
        uVar3 = load_map_rel;
        uVar7 = lib_interp1d_u8_equidistant((short)&lam_bias_load,0x5ac2,uVar3);
        lam_bias = uVar7 & 0xff;
      }
      else {
        uVar3 = load_map_rel;
        uVar7 = lib_interp1d_u8_equidistant((short)&lam_bias_load_hot,0x5ac2,uVar3);
        lam_bias = uVar7 & 0xff;
      }
      sVar9 = lam_bias;
      lam_bias = sVar9 + -0x80;
      sVar9 = lam_bias;
      lam_bias = sVar9 << 4;
      uVar8 = lam_rear_trim;
      uVar8 = lib_add_s16_sat(sVar9 << 4,uVar8);
      lam_bias = uVar8;
      uVar7 = fuel_start_flags;
      if ((uVar7 & 1) != 0) {
        uVar8 = lib_add_s16_sat(uVar8,DAT_10a80a);
        lam_bias = uVar8;
      }
    }
    else {
      uVar7 = fuel_start_flags;
      if ((uVar7 & 1) == 0) {
        uVar8 = lam_rear_trim;
        lam_bias = uVar8;
      }
      else {
        lam_bias = DAT_10a80c;
      }
    }
  }
  else {
    lam_bias = DAT_10a856;
  }
  cVar2 = lam_bias_hold_timer;
  if (cVar2 == '\0') {
    sVar9 = lam_bias;
    sVar9 = sVar9 >> 1;
  }
  else {
    sVar9 = 0;
  }
  uVar7 = DAT_00fd30;
  if ((uVar7 & 0x4000) == 0) {
    uVar8 = lam_factor;
    lam_factor_at_lean = uVar8;
    uVar8 = lib_add_s16_sat(uVar5,-sVar9);
    uVar5 = lam_factor;
    uVar5 = lib_add_u16_s16_sat(uVar5,uVar8);
    lam_factor_next = uVar5;
  }
  else {
    uVar8 = lam_factor;
    lam_factor_at_rich = uVar8;
    sVar9 = lib_add_s16_sat(uVar5,sVar9);
    uVar5 = lam_factor;
    uVar5 = lib_add_u16_s16_sat(uVar5,-sVar9);
    lam_factor_next = uVar5;
  }
  uVar5 = lam_clamp();
  lam_factor = uVar5;
  uVar7 = lam_factor_at_lean;
  uVar4 = lam_factor_at_rich;
  lam_factor_switch_mean = uVar7 + uVar4 >> 1 | (ushort)CARRY2(uVar7,uVar4) << 0xf;
  uVar7 = DAT_00fd30;
  if ((uVar7 & 0x4000) != 0) {
    uVar6 = -uVar6;
  }
  lam_step_last = uVar6;
  bVar1 = lam_pjump;
  lam_pjump_prev = (ushort)bVar1;
  uVar5 = lam_factor;
  lam_factor_hi_prev = (char)((ushort)uVar5 >> 8);
  uVar6 = lam_noswitch_accum;
  lam_noswitch_accum = uVar6 >> 1;
  lam_bias_hold_timer = lam_bias_halve_cal;
  return;
}



//////// lam_integrate @ 130b0e  size 182
// callers: 1302e4

/* [high/b27] lambda integrator ramp between switches */

void lam_integrate(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  ushort unaff_r9;
  ushort local_4;
  
  uVar5 = DAT_00fd2e;
  if ((uVar5 & 0x400) == 0) {
    uVar5 = lam_factor;
    uVar1 = lam_factor_hi_prev;
    bVar2 = lib_absdiff_u8(uVar5 >> 8,uVar1);
    if (lam_switch_detect_thr <= bVar2) {
      uVar5 = DAT_00fd2e;
      DAT_00fd2e = uVar5 | 0x400;
      lam_mean_rate = lam_mean_rate_cal;
    }
  }
  uVar5 = DAT_00fd2e;
  if ((uVar5 & 0x400) == 0) {
    lam_calc_int_step(&local_4);
  }
  else {
    bVar2 = eng_speed_rpm32;
    unaff_r9 = (ushort)bVar2 * (ushort)lam_ramp_rpm_gain >> 4;
    if (0xff < unaff_r9) {
      unaff_r9 = 0xff;
    }
    lam_int_step = (char)unaff_r9;
    uVar5 = DAT_00fd30;
    local_4 = unaff_r9;
    if ((uVar5 & 0x4000) != 0) {
      local_4 = -unaff_r9;
    }
  }
  uVar3 = lam_factor;
  uVar3 = lib_add_u16_s16_sat(uVar3,local_4);
  lam_factor_next = uVar3;
  sVar4 = lam_clamp();
  lam_factor = sVar4;
  uVar5 = DAT_00fd2e;
  if (((uVar5 & 0x400) != 0) &&
     (((uVar5 = DAT_00fd30, (uVar5 & 0x4000) != 0 && (sVar4 != 0)) ||
      ((uVar5 = DAT_00fd30, (uVar5 & 0x4000) == 0 && (sVar4 = lam_factor, sVar4 != -1)))))) {
    uVar3 = lam_noswitch_accum;
    uVar5 = lib_add_u16_sat(uVar3,unaff_r9);
    if (DAT_10a80e <= uVar5) {
      uVar5 = DAT_10a80e;
    }
    lam_noswitch_accum = uVar5;
  }
  return;
}



//////// lam_forced_excursion @ 130bc4  size 226
// callers: 1302e4

/* [low/b27] forced rich/lean step (cat/2nd-O2 test), maps 0x15EA/0x15F3 */

void lam_forced_excursion(void)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  cVar1 = lam_forced_dir;
  if (cVar1 == '\x10') {
    sVar3 = lam_excursion_accum;
    if (sVar3 >> 8 < (short)lam_excursion_lim_hi) {
      uVar2 = crank_rpm_axis;
      uVar4 = lib_interp1d_u8_equidistant((short)&lam_test_step_rpm,0x5ac2,uVar2);
      uVar2 = load_map_rel;
      uVar5 = lib_interp1d_u8_equidistant((short)&lam_test_step_load,0x5ac2,uVar2);
      uVar5 = (uVar4 & 0xff) * (uVar5 & 0xff);
      uVar4 = uVar5 >> 8;
      lam_test_step = (char)(uVar5 >> 8);
    }
    else {
      lam_test_step = 0;
      uVar4 = 0;
    }
    uVar6 = lam_factor;
    uVar6 = lib_add_u16_sat(uVar6,uVar4);
    lam_factor_next = uVar6;
  }
  else {
    sVar3 = lam_excursion_accum;
    if (sVar3 >> 8 < (short)lam_excursion_lim_lo) {
      lam_test_step = 0;
      uVar4 = 0;
      uVar5 = 0;
    }
    else {
      uVar2 = crank_rpm_axis;
      uVar4 = lib_interp1d_u8_equidistant((short)&lam_test_step_rpm,0x5ac2,uVar2);
      uVar2 = load_map_rel;
      uVar5 = lib_interp1d_u8_equidistant((short)&lam_test_step_load,0x5ac2,uVar2);
      uVar4 = (uVar4 & 0xff) * (uVar5 & 0xff);
      uVar5 = uVar4 >> 8;
      lam_test_step = (char)(uVar4 >> 8);
      uVar4 = -uVar5;
    }
    uVar6 = lam_factor;
    uVar6 = lib_sub_u16_floor0(uVar6,uVar5);
    lam_factor_next = uVar6;
  }
  uVar6 = lam_clamp();
  lam_factor = uVar6;
  uVar6 = lam_excursion_accum;
  uVar6 = lib_add_s16_sat(uVar6,uVar4);
  lam_excursion_accum = uVar6;
  return;
}



//////// lam_on_switch_avg @ 130ca6  size 218
// callers: 1302e4

/* [med/b27] symmetric O2-switch P jump with running switch mean E3DE (no bias map) */

void lam_on_switch_avg(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined2 uVar7;
  short sVar8;
  
  uVar7 = lam_factor;
  bVar1 = lam_factor_hi_prev;
  uVar7 = lib_absdiff_u16(uVar7,(ushort)bVar1 << 8);
  lam_factor_dev = uVar7;
  uVar3 = crank_rpm_axis;
  lam_calc_pjump(uVar3);
  uVar4 = lam_noswitch_accum;
  bVar1 = lam_pjump;
  sVar8 = lib_add_s16_sat(uVar4 >> 1,(ushort)bVar1 * -0x80);
  uVar4 = DAT_00fd30;
  if ((uVar4 & 0x4000) == 0) {
    uVar7 = lam_factor;
    lam_factor_at_lean = uVar7;
    uVar7 = lam_factor;
    uVar5 = lam_noswitch_accum;
    uVar7 = lib_add_u16_sat(uVar7,uVar5);
    lam_factor_next = uVar7;
  }
  else {
    uVar7 = lam_factor;
    lam_factor_at_rich = uVar7;
    uVar7 = lam_factor;
    uVar5 = lam_noswitch_accum;
    uVar7 = lib_sub_u16_floor0(uVar7,uVar5);
    lam_factor_next = uVar7;
  }
  uVar7 = lam_clamp();
  lam_factor = uVar7;
  uVar4 = lam_factor_at_lean;
  uVar6 = lam_factor_at_rich;
  lam_factor_switch_mean = uVar4 + uVar6 >> 1 | (ushort)CARRY2(uVar4,uVar6) << 0xf;
  uVar4 = DAT_00fd30;
  if ((uVar4 & 0x4000) == 0) {
    lam_forced_dir = 0x20;
  }
  else {
    sVar8 = -sVar8;
    lam_forced_dir = 0x10;
  }
  lam_step_last = sVar8;
  uVar7 = lam_factor;
  lam_factor_hi_prev = (char)((ushort)uVar7 >> 8);
  uVar4 = lam_noswitch_accum;
  lam_noswitch_accum = uVar4 >> 1;
  lam_bias_hold_timer = lam_bias_halve_cal;
  uVar4 = DAT_00fd30;
  DAT_00fd30 = uVar4 | 2;
  cVar2 = lam_mean_rate;
  if (cVar2 != '\0') {
    lam_mean_rate = cVar2 + -1;
  }
  return;
}



//////// lam_forced_excursion_end @ 130d80  size 228
// callers: 1302e4

/* [low/b27] end forced excursion, fold accumulator back into lam_factor */

void lam_forced_excursion_end(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  short sVar8;
  short sVar9;
  
  uVar4 = crank_rpm_axis;
  lam_calc_pjump(uVar4);
  bVar2 = lam_pjump;
  uVar5 = lam_pjump_prev;
  uVar1 = (ushort)bVar2 * 0x80 + uVar5 * 0x80;
  sVar9 = (uVar5 >> 9) + (ushort)CARRY2((ushort)bVar2 * 0x80,uVar5 * 0x80);
  bVar2 = lam_pjump;
  uVar6 = lam_noswitch_accum;
  uVar5 = lib_add_u16_sat((ushort)bVar2 << 7,uVar6);
  if (0x7fff < uVar5) {
    uVar5 = 0x7fff;
  }
  cVar3 = lam_forced_dir;
  if (cVar3 == '\x10') {
    sVar8 = lam_excursion_accum;
    uVar7 = -sVar8 - uVar1;
    sVar9 = (-sVar9 - ((sVar8 >> 0xf) + (ushort)(sVar8 != 0))) - (ushort)((ushort)-sVar8 < uVar1);
    lam_step_last = -uVar5;
  }
  else {
    sVar8 = lam_excursion_accum;
    uVar7 = uVar1 + -sVar8;
    sVar9 = (sVar9 - ((sVar8 >> 0xf) + (ushort)(sVar8 != 0))) + (ushort)CARRY2(uVar1,-sVar8);
    lam_step_last = uVar5;
  }
  uVar1 = lam_factor;
  sVar8 = uVar7 + uVar1;
  sVar9 = sVar9 + (ushort)CARRY2(uVar7,uVar1);
  if ((sVar9 < 1) && (sVar9 < 0)) {
    sVar8 = 0;
  }
  else if ((-1 < sVar9) && (0 < sVar9)) {
    sVar8 = -1;
  }
  lam_factor_next = sVar8;
  uVar6 = lam_clamp();
  lam_factor = uVar6;
  bVar2 = lam_pjump;
  lam_pjump_prev = (ushort)bVar2;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xfbff;
  lam_excursion_accum = 0;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0xfffd;
  lam_forced_dir = 0;
  return;
}



//////// lam_calc_int_step @ 130e64  size 282
// callers: 130b0e

/* [high/b27] integrator step E2B9 from RPMxload maps 0x157B/0x1584, windowed; also purge learn */

void lam_calc_int_step(ushort param_1)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  lam_purge_learn();
  uVar4 = DAT_00fd1a;
  if ((uVar4 & 0x2000) == 0) {
    uVar4 = DAT_00fd30;
    DAT_00fd30 = uVar4 & 0xfbff;
    uVar4 = DAT_00fd2c;
    if ((uVar4 & 0x10) == 0) {
      uVar3 = crank_rpm_axis;
      uVar4 = lib_interp1d_u8_equidistant((short)&lam_int_rpm,0x5ac2,uVar3);
      uVar3 = load_map_rel;
      uVar5 = lib_interp1d_u8_equidistant((short)&lam_int_load,0x5ac2,uVar3);
      uVar4 = (uVar4 & 0xff) * (uVar5 & 0xff) >> 8;
      uVar3 = sens_coolant_at_start;
      lib_axis_search_u8_noint(0x5ae5,uVar3);
      uVar6 = lib_table_u16_at_index((short)&lam_int_window_lo);
      uVar3 = sens_coolant_at_start;
      lib_axis_search_u8_noint(0x5ae5,uVar3);
      uVar7 = lib_table_u16_at_index((short)&lam_int_window_hi);
      uVar5 = lam_cl_timer;
      if (((uVar6 < uVar5) && (uVar5 = lam_cl_timer, uVar5 <= uVar7)) &&
         (uVar5 = lam_cl_timer, uVar5 < lam_cl_timer_max)) {
        uVar5 = load_pred_filt_slow;
        bVar2 = load_map_pred;
        sVar1 = (ushort)bVar2 - (uVar5 >> 8);
        if (sVar1 < (short)(ushort)lam_int_map_dev_pos) {
          if (sVar1 <= (short)-(ushort)lam_int_map_dev_neg) {
            uVar4 = uVar4 + (lam_int_boost_in * uVar4 >> 5);
            if (0xff < uVar4) {
              uVar4 = 0xff;
            }
            uVar4 = uVar4 & 0xff;
            uVar5 = DAT_00fd30;
            DAT_00fd30 = uVar5 | 0x400;
          }
        }
        else {
          uVar4 = uVar4 + (lam_int_boost_out * uVar4 >> 5);
          if (0xff < uVar4) {
            uVar4 = 0xff;
          }
          uVar4 = uVar4 & 0xff;
          uVar5 = DAT_00fd30;
          DAT_00fd30 = uVar5 | 0x400;
        }
      }
    }
    else {
      uVar4 = (ushort)lam_int_step_fixed;
    }
    lam_int_step = (char)uVar4;
  }
  else {
    bVar2 = lam_purge_learn_remainder;
    uVar4 = (ushort)bVar2;
  }
  uVar5 = DAT_00fd30;
  if ((uVar5 & 0x4000) == 0) {
    *(ushort *)((uint3)(param_1 & 0x3fff) + 0x108000) = uVar4;
  }
  else {
    *(ushort *)((uint3)(param_1 & 0x3fff) + 0x108000) = -uVar4;
  }
  return;
}



//////// lam_test_enable @ 130f7e  size 132
// callers: 1302e4

/* [low/b27] enable conditions for forced excursion FD30.12 */

ushort lam_test_enable(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = (ushort)lam_test_rpm_lo;
  bVar1 = eng_speed_rpm32;
  if ((((((lam_test_rpm_lo < bVar1) && (bVar1 = eng_speed_rpm32, bVar1 < lam_test_rpm_hi)) &&
        (bVar1 = load_map_pred, lam_test_load_lo < bVar1)) &&
       (((bVar1 = load_map_pred, bVar1 < lam_test_load_hi &&
         (bVar1 = sens_coolant, lam_test_ect_min < bVar1)) &&
        ((uVar2 = immo_status_word, (uVar2 & 0x80) != 0 &&
         ((uVar2 = DAT_00fd92, (uVar2 & 0x8000) == 0 && (uVar2 = Ram00fddc, (uVar2 & 0x8000) == 0)))
         ))))) &&
      ((uVar2 = DAT_00fd94, (uVar2 & 0x10) == 0 &&
       ((((((uVar2 = Ram00fdde, (uVar2 & 0x10) == 0 && (uVar2 = DAT_00fd94, (uVar2 & 8) == 0)) &&
           (uVar2 = Ram00fdde, (uVar2 & 8) == 0)) &&
          ((uVar2 = DAT_00fd92, (uVar2 & 0x4000) == 0 && (uVar2 = Ram00fddc, (uVar2 & 0x4000) == 0))
          )) && ((uVar2 = DAT_00fd94, (uVar2 & 4) == 0 &&
                 ((uVar2 = Ram00fdde, (uVar2 & 4) == 0 && (uVar2 = DAT_00fd94, (uVar2 & 2) == 0)))))
         ) && (uVar2 = Ram00fdde, (uVar2 & 2) == 0)))))) &&
     ((((uVar3 = lam_rear_delay, uVar3 == 0 && (uVar2 = DAT_00fd38, (uVar2 & 0x4000) == 0)) &&
       (uVar2 = DAT_00fd2e, (uVar2 & 0x4000) == 0)) &&
      ((uVar2 = DAT_00fd38, (uVar2 & 0x2000) == 0 && (uVar2 = DAT_00fd72, (uVar2 & 0x10) != 0))))))
  {
    uVar3 = DAT_00fd30;
    DAT_00fd30 = uVar3 | 0x1000;
    return 0;
  }
  uVar2 = DAT_00fd30;
  DAT_00fd30 = uVar2 & 0xefff;
  return uVar3;
}



//////// lam_clamp @ 131002  size 52
// callers: 130ca6 13094c 130b0e 130bc4 130d80 1308c2

/* [med/b27] clamp lam_factor_next to +/-cal 0x1607/0x1608 authority */

ushort lam_clamp(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = lam_factor_next;
  uVar1 = DAT_00fd92;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = (ushort)lam_authority_hi * 0x80 + 0x8000;
    uVar2 = lam_factor_next;
    if (uVar1 < uVar2) {
      uVar4 = uVar1;
    }
    else {
      uVar1 = (ushort)lam_authority_lo * -0x80 + 0x8000;
      uVar2 = lam_factor_next;
      uVar3 = lam_factor_next;
      if (uVar1 != uVar3 && uVar2 <= uVar1) {
        uVar4 = uVar1;
      }
    }
  }
  return uVar4;
}



//////// lam_init_stub1 @ 131036  size 2
// callers: 12c90c

/* [high/b27] empty init stub (init_modules_list1 slot) */

void lam_init_stub1(void)

{
  return;
}



//////// lam_poweron_reset_flags @ 131038  size 36
// callers: 12c7c0

/* [high/b27] power-on clear of lambda status bits in FD30/FD32/FD34 */

void lam_poweron_reset_flags(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xfffb;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xffef;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xfffb;
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 & 0xff7f;
  return;
}



//////// lam_read_sensors @ 13105c  size 1226
// callers: 138802

/* [high/b27] read both O2 ADCs, rich/lean flag FD30.14, range diag DTC 0x10/0x11/0x14 */

byte lam_read_sensors(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  char cVar4;
  ushort uVar5;
  short sVar6;
  byte bVar7;
  undefined1 unaff_RL6;
  short sVar8;
  bool bVar9;
  undefined4 uVar10;
  byte local_a;
  
  uVar5 = adc_ch7_o2_up;
  adc_convert_desc((short)&adc_desc_o2_up,uVar5 & 0x3ff,0xe364);
  uVar2 = adc_conv_result;
  lam_o2_up_raw_w = uVar2;
  uVar2 = adc_conv_scratch;
  lam_o2b_raw = uVar2;
  if ((cfg_opt_0340 & 1) == 0) {
    uVar5 = adc_ch5_o2_down;
    adc_convert_desc((short)&adc_desc_o2_down,uVar5 & 0x3ff,0xe364);
    uVar2 = adc_conv_scratch;
    lam_o2_down_val0 = uVar2;
    uVar2 = adc_conv_result;
    lam_o2_down_val1 = uVar2;
    lam_o2_down_val2 = 0;
    lam_o2_down_val3 = 0;
    lam_o2_down = (char)((ushort)uVar2 >> 8);
  }
  else {
    uVar5 = adc_ch5_o2_down;
    cVar4 = adc_convert_desc(0x5e6e,uVar5 & 0x3ff,0xe364);
    uVar2 = adc_conv_scratch;
    lam_o2_down_val2 = uVar2;
    uVar2 = adc_conv_result;
    lam_o2_down_val3 = uVar2;
    if (cVar4 == '\0') {
      dtc2_set_clear_fault(0,0x14,0);
    }
    else {
      dtc2_set_clear_fault(1,0x14,0);
      lam_o2_down_val3 = DAT_10a88a;
    }
    lam_o2_down_val0 = 0;
    lam_o2_down_val1 = 0;
    lam_o2_down = 0;
  }
  bVar9 = false;
  bVar7 = lam_o2_down;
  if (DAT_109672 < bVar7) {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 | 0x100;
    lam_o2_down_diag = DAT_109673;
    bVar9 = true;
    unaff_RL6 = DAT_109685;
  }
  else {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 & 0xfeff;
    uVar5 = immo_status_word;
    if (((uVar5 & 0x20) == 0) && (uVar5 = DAT_00fd30, (uVar5 & 4) == 0)) {
      lam_o2_down_diag = DAT_109673;
    }
    else {
      bVar7 = lam_o2_down;
      if ((bVar7 < DAT_109674) &&
         (((uVar5 = DAT_00fd90, (uVar5 & 0x2000) == 0 || (uVar5 = DAT_00fd90, (uVar5 & 0x1000) == 0)
           ) && (uVar5 = DAT_00fd90, (uVar5 & 0x800) == 0)))) {
        cVar4 = lam_o2_down_diag;
        if (cVar4 == '\0') {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 | 0x200;
          lam_o2_down_diag = DAT_109673;
          bVar9 = true;
          unaff_RL6 = DAT_109684;
        }
      }
      else {
        lam_o2_down_diag = DAT_109673;
        uVar5 = DAT_00fd32;
        DAT_00fd32 = uVar5 & 0xfdff;
      }
    }
  }
  if (!bVar9) {
    uVar5 = DAT_00fd32;
    if ((uVar5 & 0x80) == 0) {
      uVar5 = diag_flags_fd74;
      if ((uVar5 & 8) == 0) {
        bVar7 = lam_heater_time;
        if (DAT_109679 < bVar7) {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 | 0x80;
        }
      }
      else {
        bVar7 = lam_heater_time;
        if (DAT_10967a < bVar7) {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 | 0x80;
        }
      }
    }
    uVar5 = fuel_cut_flags;
    if ((uVar5 & 1) == 0) {
      lam_rich_integral = 0;
    }
    else {
      uVar2 = lam_rich_integral;
      bVar7 = diag_model_load;
      uVar5 = lib_add_u16_sat(uVar2,(ushort)DAT_109678 * (ushort)bVar7);
      lam_rich_integral = uVar5;
      sVar6 = lam_rear_delay;
      if ((((sVar6 == 0) && (uVar3 = DAT_00fd72, (uVar3 & 0x10) != 0)) &&
          ((uVar3 = DAT_00fd32, (uVar3 & 0x80) != 0 &&
           ((uVar3 = DAT_00fd94, (uVar3 & 4) == 0 && (uVar3 = DAT_00fd94, (uVar3 & 2) == 0)))))) &&
         (DAT_10a87a < uVar5)) {
        uVar5 = diag_flags_fd74;
        if ((uVar5 & 8) == 0) {
          local_a = DAT_109675;
        }
        else {
          local_a = DAT_109676;
        }
        bVar7 = lam_o2_down;
        if (local_a < bVar7) {
          uVar5 = DAT_00fd90;
          if (((uVar5 & 0x2000) == 0) && (uVar5 = diag_fault_flags, (uVar5 & 0x2000) == 0)) {
            uVar5 = DAT_00fd32;
            DAT_00fd32 = uVar5 | 0x400;
            bVar9 = true;
            unaff_RL6 = DAT_109686;
          }
        }
        else {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 & 0xfbff;
        }
      }
    }
  }
  uVar5 = DAT_00fd32;
  if ((((uVar5 & 0x100) == 0) && (uVar5 = DAT_00fd32, (uVar5 & 0x200) == 0)) &&
     (uVar5 = DAT_00fd32, (uVar5 & 0x400) == 0)) {
    dtc2_set_clear_fault(0,0x11,unaff_RL6);
  }
  else if (bVar9) {
    dtc2_set_clear_fault(1,0x11,unaff_RL6);
  }
  if ((cfg_opt_0340 & 1) == 0) {
    uVar2 = lam_o2_up_raw_w;
    lam_o2_up_val = uVar2;
  }
  else {
    uVar5 = lam_o2_up_raw_w;
    if (uVar5 < DAT_10a880) {
      lam_o2_up_val = uVar5;
    }
    else {
      uVar5 = lam_o2_up_raw_w;
      bVar9 = CARRY2(uVar5,DAT_111e80);
      uVar5 = uVar5 + DAT_111e80;
      uVar2 = lam_o2_down_val3;
      uVar10 = lib_div_s32();
      sVar6 = uVar5 - (ushort)uVar10;
      sVar8 = ((ushort)bVar9 - (short)((uint)uVar10 >> 0x10)) - (ushort)(uVar5 < (ushort)uVar10);
      if ((sVar8 < 1) && (sVar8 < 0)) {
        sVar6 = 0;
        sVar8 = 0;
      }
      if ((-1 < sVar8) && (0 < sVar8)) {
        sVar6 = -1;
      }
      lam_o2_up_val = sVar6;
    }
  }
  uVar2 = lam_o2_up_val;
  lam_o2_up = (char)((ushort)uVar2 >> 8);
  uVar2 = lam_o2_up_raw_w;
  bVar7 = (byte)((ushort)uVar2 >> 8);
  lam_o2_up_raw = bVar7;
  bVar9 = false;
  if (DAT_10966a < bVar7) {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 | 0x10;
    lam_o2_up_diag_hi = DAT_10966b;
    lam_o2_up_diag_lo = DAT_10966c;
    bVar9 = true;
    unaff_RL6 = DAT_109682;
    bVar7 = DAT_10966b;
  }
  else {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 & 0xffef;
    uVar5 = immo_status_word;
    if ((uVar5 & 0x80) == 0) {
      lam_o2_up_diag_hi = DAT_10966b;
      lam_o2_up_diag_lo = DAT_10966c;
      bVar7 = DAT_10966c;
    }
    else {
      bVar7 = lam_o2_up_raw;
      if ((bVar7 < DAT_10966d) &&
         (((uVar5 = DAT_00fd90, (uVar5 & 0x2000) == 0 || (uVar5 = DAT_00fd90, (uVar5 & 0x1000) == 0)
           ) && (uVar5 = DAT_00fd90, (uVar5 & 0x800) == 0)))) {
        lam_o2_up_diag_lo = DAT_10966c;
        bVar7 = lam_o2_up_diag_hi;
        if (bVar7 == 0) {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 | 0x20;
          lam_o2_up_diag_hi = DAT_10966b;
          bVar9 = true;
          unaff_RL6 = DAT_109681;
        }
      }
      else {
        lam_o2_up_diag_hi = DAT_10966b;
        uVar5 = DAT_00fd32;
        DAT_00fd32 = uVar5 & 0xffdf;
        bVar7 = lam_o2_up_raw;
        if ((DAT_10966f < bVar7) && (bVar7 = lam_o2_up_raw, bVar7 < DAT_10966e)) {
          if ((cfg_opt_0340 & 1) == 0) {
            uVar5 = DAT_00fd30;
            uVar5 = uVar5 >> 0xf;
          }
          else {
            uVar5 = DAT_00fd32;
            uVar5 = (uVar5 & 0x2000) >> 0xd;
          }
          bVar9 = false;
          bVar7 = DAT_10966f;
          if (uVar5 == 0) {
            cVar4 = lam_o2_up_diag_lo;
            if (cVar4 == '\0') {
              lam_o2_up_diag_lo = DAT_10966c;
              uVar5 = DAT_00fd32;
              DAT_00fd32 = uVar5 | 0x40;
              bVar9 = true;
              unaff_RL6 = DAT_109683;
              bVar7 = DAT_10966c;
            }
          }
          else {
            lam_o2_up_diag_lo = DAT_10966c;
          }
        }
        else {
          lam_o2_up_diag_lo = DAT_10966c;
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 & 0xffbf;
          bVar7 = DAT_10966f;
        }
      }
    }
  }
  uVar5 = DAT_00fd32;
  if ((((uVar5 & 0x10) == 0) && (uVar5 = DAT_00fd32, (uVar5 & 0x20) == 0)) &&
     (uVar5 = DAT_00fd32, (uVar5 & 0x40) == 0)) {
    bVar7 = dtc2_set_clear_fault(0,0x10,unaff_RL6);
  }
  else if (bVar9) {
    bVar7 = dtc2_set_clear_fault(1,0x10,unaff_RL6);
  }
  if (((diag_obd_feature_word & 8) == 0) || ((diag_obd_feature_word & 0x80) == 0)) {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 & 0xf7ff;
    DAT_00e066 = 0;
    bVar1 = lam_o2_up;
    if (bVar1 < lam_o2_threshold) {
      uVar5 = DAT_00fd30;
      uVar3 = DAT_00fd30;
      DAT_00fd30 = uVar3 & 0x7fff | ((uVar5 & 0x4000) >> 0xe) << 0xf;
      uVar5 = DAT_00fd30;
      DAT_00fd30 = uVar5 & 0xbfff;
    }
    else {
      uVar5 = DAT_00fd30;
      uVar3 = DAT_00fd30;
      DAT_00fd30 = uVar3 & 0x7fff | ((uVar5 & 0x4000) >> 0xe ^ 1) << 0xf;
      uVar5 = DAT_00fd30;
      DAT_00fd30 = uVar5 | 0x4000;
    }
  }
  else {
    uVar5 = DAT_00fd32;
    uVar3 = DAT_00fd32;
    DAT_00fd32 = uVar3 & 0xefff | ((uVar5 & 0x800) >> 0xb) << 0xc;
    bVar1 = lam_o2_up;
    if (bVar1 < lam_o2_threshold) {
      uVar5 = DAT_00fd32;
      DAT_00fd32 = uVar5 & 0xf7ff;
      uVar5 = DAT_00fd32;
      if ((uVar5 & 0x1000) != 0) {
        DAT_00e066 = DAT_10967c;
        uVar5 = DAT_00fd30;
        DAT_00fd30 = uVar5 & 0x7fff;
      }
      cVar4 = DAT_00e066;
      if (cVar4 == '\0') {
        uVar5 = DAT_00fd30;
        uVar3 = DAT_00fd30;
        DAT_00fd30 = uVar3 & 0x7fff | ((uVar5 & 0x4000) >> 0xe) << 0xf;
        uVar5 = DAT_00fd30;
        DAT_00fd30 = uVar5 & 0xbfff;
      }
    }
    else {
      uVar5 = DAT_00fd32;
      DAT_00fd32 = uVar5 | 0x800;
      uVar5 = DAT_00fd32;
      if ((uVar5 & 0x1000) == 0) {
        DAT_00e066 = DAT_10967b;
        uVar5 = DAT_00fd30;
        DAT_00fd30 = uVar5 & 0x7fff;
        bVar7 = DAT_10967b;
      }
      cVar4 = DAT_00e066;
      if (cVar4 == '\0') {
        uVar5 = DAT_00fd30;
        uVar3 = DAT_00fd30;
        DAT_00fd30 = uVar3 & 0x7fff | ((uVar5 & 0x4000) >> 0xe ^ 1) << 0xf;
        uVar5 = DAT_00fd30;
        DAT_00fd30 = uVar5 | 0x4000;
      }
    }
  }
  if ((cfg_opt_0340 & 1) != 0) {
    bVar1 = lam_o2_up_raw;
    if (bVar1 < lam_o2_threshold) {
      uVar5 = DAT_00fd32;
      uVar3 = DAT_00fd32;
      DAT_00fd32 = uVar3 & 0xdfff | ((uVar5 & 0x4000) >> 0xe) << 0xd;
      uVar5 = DAT_00fd32;
      DAT_00fd32 = uVar5 & 0xbfff;
    }
    else {
      uVar5 = DAT_00fd32;
      uVar3 = DAT_00fd32;
      DAT_00fd32 = uVar3 & 0xdfff | ((uVar5 & 0x4000) >> 0xe ^ 1) << 0xd;
      uVar5 = DAT_00fd32;
      DAT_00fd32 = uVar5 | 0x4000;
    }
  }
  bVar1 = lam_o2_up;
  if ((DAT_109670 < bVar1) || (bVar1 < DAT_109671)) {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 | 1;
  }
  else {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 & 0xfffe;
  }
  sVar6 = DAT_00fd34;
  uVar5 = DAT_00fd32;
  DAT_00fd32 = uVar5 & 0x7fff | sVar6 << 0xf;
  bVar1 = lam_o2_up;
  if (bVar1 < lam_o2_threshold) {
    uVar5 = DAT_00fd34;
    DAT_00fd34 = uVar5 & 0xfffe;
    bVar1 = lam_o2_up;
    if (bVar1 < DAT_10967e) {
      uVar5 = DAT_00fd34;
      DAT_00fd34 = uVar5 | 4;
    }
    bVar1 = lam_o2_up;
    if (bVar1 < DAT_10967f) {
      uVar5 = DAT_00fd34;
      DAT_00fd34 = uVar5 | 8;
    }
  }
  else {
    uVar5 = DAT_00fd34;
    DAT_00fd34 = uVar5 | 1;
    if (DAT_10967d < bVar1) {
      uVar5 = DAT_00fd34;
      DAT_00fd34 = uVar5 | 2;
    }
    bVar1 = lam_o2_up;
    if (DAT_109680 < bVar1) {
      uVar5 = DAT_00fd34;
      DAT_00fd34 = uVar5 | 0x10;
    }
  }
  uVar5 = DAT_00fd34;
  if (((uVar5 & 2) != 0) && (uVar5 = DAT_00fd34, (uVar5 & 4) != 0)) {
    uVar5 = DAT_00fd34;
    DAT_00fd34 = uVar5 | 0x20;
  }
  uVar5 = DAT_00fd34;
  if (((uVar5 & 0x10) != 0) && (uVar5 = DAT_00fd34, (uVar5 & 8) != 0)) {
    uVar5 = DAT_00fd34;
    DAT_00fd34 = uVar5 | 0x40;
  }
  uVar5 = DAT_00fd34;
  if ((uVar5 & 1) == 0) {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 & 0xfffd;
  }
  else {
    uVar5 = DAT_00fd32;
    if ((uVar5 & 0x8000) == 0) {
      uVar5 = DAT_00fd32;
      DAT_00fd32 = uVar5 | 2;
      uVar5 = DAT_00fd34;
      if ((uVar5 & 0x20) != 0) {
        uVar5 = DAT_00fd34;
        if (((uVar5 & 2) == 0) || (uVar5 = DAT_00fd34, (uVar5 & 4) == 0)) {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 | 4;
        }
        else {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 & 0xfffb;
        }
        uVar5 = DAT_00fd34;
        DAT_00fd34 = uVar5 & 0xfffd;
        uVar5 = DAT_00fd34;
        DAT_00fd34 = uVar5 & 0xfffb;
      }
      uVar5 = DAT_00fd34;
      if ((uVar5 & 0x40) != 0) {
        uVar5 = DAT_00fd34;
        if (((uVar5 & 0x10) == 0) || (uVar5 = DAT_00fd34, (uVar5 & 8) == 0)) {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 | 8;
        }
        else {
          uVar5 = DAT_00fd32;
          DAT_00fd32 = uVar5 & 0xfff7;
        }
        uVar5 = DAT_00fd34;
        DAT_00fd34 = uVar5 & 0xffef;
        uVar5 = DAT_00fd34;
        DAT_00fd34 = uVar5 & 0xfff7;
      }
    }
    else {
      uVar5 = DAT_00fd32;
      DAT_00fd32 = uVar5 & 0xfffd;
    }
  }
  uVar5 = DAT_00fd34;
  if (((uVar5 & 0x10) != 0) || (uVar5 = DAT_00fd34, (uVar5 & 8) != 0)) {
    uVar5 = DAT_00fd32;
    DAT_00fd32 = uVar5 & 0xfff7;
  }
  return bVar7;
}



//////// lam_o2_down_slew_filt @ 131526  size 66
// callers: 138992

/* [med/b27] slew-limited filter of downstream O2 into E3FE (FD20.13 gate) */

void lam_o2_down_slew_filt(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar2 = fuel_cut_flags;
  if ((uVar2 & 0x2000) == 0) {
    bVar1 = lam_o2_down;
    lam_o2_down_filt = (ushort)bVar1 << 8;
  }
  else {
    bVar1 = lam_o2_down;
    uVar3 = lam_o2_down_filt;
    uVar3 = lib_sub_u16_to_s16_sat((ushort)bVar1 << 8,uVar3);
    uVar4 = lib_mul_s16_u16_hi(uVar3,(ushort)lam_o2_down_filt_coeff << 8);
    uVar3 = lam_o2_down_filt;
    uVar3 = lib_add_u16_s16_sat(uVar3,uVar4);
    lam_o2_down_filt = uVar3;
  }
  return;
}



//////// lam_init_stub2 @ 131568  size 2
// callers: 12c90c

/* [high/b27] empty init stub (init_modules_list1 slot) */

void lam_init_stub2(void)

{
  return;
}



//////// lam_heater_reset_both @ 13156a  size 66
// callers: 12c9d6

/* [med/b27] reset both O2-heater controllers to off/preset */

void lam_heater_reset_both(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xfff7;
  lam_heater1_timer = 0;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 | 0x100;
  if ((ign_mode2_opt_byte & 1) == 0) {
    lam_heater1_duty_cnt = lam_heater1_duty_preset;
  }
  else {
    uVar1 = out_driver_fault;
    out_driver_fault = uVar1 & 0xfffe;
  }
  lam_heater2_reset();
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xfbff;
  lam_heater1_drive();
  if ((cfg_opt_033f & 0x20) != 0) {
    uVar1 = DAT_00fd72;
    DAT_00fd72 = uVar1 & 0xffef;
  }
  lam_heater2_drive();
  return;
}



//////// lam_heater_control @ 1315ac  size 916
// callers: 138780

/* [med/b27] O2 heater 1/2 manager + heater-resistance diag DTC 0x29/0x2B (4 ms) */

ushort lam_heater_control(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined1 uVar5;
  byte bVar6;
  byte bVar7;
  short sVar8;
  undefined2 uVar9;
  undefined1 extraout_RH4;
  ushort uVar10;
  undefined4 uVar11;
  
  uVar10 = DAT_00fd72;
  if ((uVar10 & 8) != 0) {
    uVar10 = ign_coil_a_flags;
    ign_coil_a_flags = uVar10 | 4;
    uVar4 = adc_batt_snap;
    uVar9 = adc_ch0_snap;
    uVar10 = ign_coil_a_flags;
    ign_coil_a_flags = uVar10 & 0xfffb;
    adc_convert_desc(0x5e88,uVar9,0xe364);
    uVar9 = adc_conv_result;
    lam_heater1_res_adc = uVar9;
    adc_convert_desc(0x5eb4,uVar4,0xe364);
    uVar9 = adc_conv_result;
    lam_heater1_res_adc2 = uVar9;
    sVar8 = lam_heater1_res_adc;
    if (sVar8 == 0) {
      lam_heater_res = 0xffff;
    }
    else {
      uVar9 = lam_heater1_res_adc2;
      uVar9 = lam_heater1_res_adc;
      uVar11 = lib_div_u32();
      sVar8 = (short)uVar11;
      if ((short)((uint)uVar11 >> 0x10) == 0) {
        uVar10 = (ushort)(sVar8 != -1) << 1 | (ushort)(sVar8 == -1) << 3;
      }
      else {
        uVar10 = 0;
      }
      if ((bool)((byte)(uVar10 >> 3) | (byte)(uVar10 >> 1) & 1)) {
        lam_heater_res = sVar8;
      }
      else {
        lam_heater_res = 0xffff;
      }
    }
  }
  if ((ign_mode2_opt_byte & 1) == 0) {
    uVar10 = DAT_00fd72;
    if (((uVar10 & 8) == 0) || (uVar10 = DAT_00fd94, (uVar10 & 0x10) != 0)) {
      lam_heater1_diag_cnt = DAT_1096aa;
      dtc2_set_clear_fault(0,0x29,0);
    }
    else {
      uVar10 = lam_heater_res;
      if (uVar10 < DAT_10a8a6) {
        dtc2_set_clear_fault(0,0x29,0);
        lam_heater1_diag_cnt = DAT_1096aa;
      }
      else {
        uVar10 = lam_heater_res;
        if ((DAT_10a8a6 < uVar10) && (cVar1 = lam_heater1_diag_cnt, cVar1 == '\0')) {
          dtc2_set_clear_fault(1,0x29,0);
        }
      }
    }
  }
  else {
    uVar10 = lam_heater_res;
    uVar3 = lam_heater1_res_filt;
    if (uVar10 < uVar3) {
      uVar4 = lam_heater1_res_filt;
      uVar9 = lam_heater_res;
      uVar9 = lib_lerp_u16(uVar4,uVar9,(ushort)lam_heater_res_filt_dn << 8);
      lam_heater1_res_filt = uVar9;
    }
    else {
      uVar9 = lam_heater1_res_filt;
      uVar9 = lib_lerp_u16(uVar9,uVar10,(ushort)lam_heater_res_filt_up << 8);
      lam_heater1_res_filt = uVar9;
    }
    uVar10 = DAT_00fd94;
    if ((uVar10 & 0x10) == 0) {
      uVar10 = lam_heater1_res_filt;
      if (uVar10 < DAT_10a8a8) {
        lam_heater1_diag_cnt = DAT_10a8aa;
        dtc2_set_clear_fault(0,0x29,0);
      }
      else {
        uVar10 = lam_heater1_res_filt;
        if ((DAT_10a8a8 < uVar10) && (cVar1 = lam_heater1_diag_cnt, cVar1 == '\0')) {
          dtc2_set_clear_fault(1,0x29,0);
        }
      }
    }
    else {
      lam_heater1_diag_cnt = DAT_10a8aa;
      dtc2_set_clear_fault(0,0x29,0);
    }
  }
  uVar10 = fuel_cut_flags;
  if ((uVar10 & 0x2000) == 0) {
    lam_heater1_reset();
    lam_heater2_reset();
    lam_heater_time = 0;
    uVar10 = fuel_cut_flags;
    if ((uVar10 & 0x400) != 0) {
      uVar5 = sens_coolant;
      lib_axis_search_u8_x(0x5adb,uVar5);
      uVar9 = lib_interp1d_u16((short)&lam_heater2_delay);
      lam_heater2_delay_timer = uVar9;
    }
    goto LAB_131848;
  }
  cVar1 = lam_heater_time_inc_flag;
  if ((cVar1 == '\0') && (sVar8 = lam_heater2_active, sVar8 != 0)) {
    uVar5 = lam_heater_time;
    uVar5 = lib_add_u8_sat(uVar5,1);
    lam_heater_time = uVar5;
    lam_heater_time_inc_flag = 1;
  }
  uVar5 = eng_speed_rpm32;
  bVar6 = lib_interp1d_u8_equidistant((short)&lam_heater1_map_limit,0x5ac2,uVar5);
  bVar2 = sens_map;
  if ((bVar6 < bVar2) || (bVar2 = vss_speed, DAT_109691 < bVar2)) {
    lam_heater1_reset();
  }
  else {
    bVar7 = lib_sub_u8_floor0(bVar6,DAT_109690);
    bVar2 = sens_map;
    bVar6 = sens_map;
    if (bVar7 != bVar6 && bVar2 <= bVar7) {
      bVar7 = lib_sub_u8_floor0(DAT_109691,DAT_109692);
      bVar2 = vss_speed;
      bVar6 = vss_speed;
      if (bVar7 != bVar6 && bVar2 <= bVar7) {
        lam_heater1();
        uVar10 = DAT_00fd34;
        DAT_00fd34 = uVar10 | 0x200;
        goto LAB_1317a6;
      }
    }
    uVar10 = DAT_00fd34;
    if ((uVar10 & 0x200) != 0) {
      lam_heater1();
    }
  }
LAB_1317a6:
  sVar8 = lam_heater2_delay_timer;
  if (((sVar8 == 0) || (uVar10 = diag_flags_fd74, (uVar10 & 8) != 0)) &&
     ((ign_altmode_enable & 2) != 0)) {
    uVar5 = eng_speed_rpm32;
    bVar6 = lib_interp1d_u8_equidistant((short)&lam_heater2_map_limit,0x5ac2,uVar5);
    bVar2 = sens_map;
    if ((bVar6 < bVar2) || (bVar2 = vss_speed, DAT_10969d < bVar2)) {
      lam_heater2_reset();
    }
    else {
      bVar7 = lib_sub_u8_floor0(bVar6,DAT_10969c);
      bVar2 = sens_map;
      bVar6 = sens_map;
      if (bVar7 != bVar6 && bVar2 <= bVar7) {
        bVar7 = lib_sub_u8_floor0(DAT_10969d,DAT_10969e);
        bVar2 = vss_speed;
        bVar6 = vss_speed;
        if (bVar7 != bVar6 && bVar2 <= bVar7) {
          lam_heater2_active = 1;
          lam_heater2();
          uVar10 = DAT_00fd34;
          DAT_00fd34 = uVar10 | 0x1000;
          goto LAB_131848;
        }
      }
      uVar10 = DAT_00fd34;
      if ((uVar10 & 0x1000) != 0) {
        lam_heater2();
      }
    }
  }
  else {
    lam_heater2_reset();
  }
LAB_131848:
  lam_heater1_drive();
  if ((cfg_opt_033f & 0x20) != 0) {
    uVar10 = DAT_00fd72;
    DAT_00fd72 = uVar10 & 0xffef;
  }
  lam_heater2_drive();
  uVar10 = DAT_00fd72;
  if (((uVar10 & 0x10) == 0) || (uVar10 = DAT_00fd94, (uVar10 & 4) != 0)) {
    lam_heater2_diag_delay = DAT_1096a9;
    uVar10 = dtc2_set_clear_fault(0,0x2b,0);
  }
  else {
    uVar10 = ign_coil_a_flags;
    ign_coil_a_flags = uVar10 | 4;
    uVar4 = adc_batt_snap;
    uVar9 = adc_ch1_snap;
    uVar10 = ign_coil_a_flags;
    ign_coil_a_flags = uVar10 & 0xfffb;
    adc_convert_desc(0x5e9e,uVar9,0xe364,uVar9);
    uVar9 = adc_conv_result;
    lam_heater2_res_adc = uVar9;
    adc_convert_desc(0x5eb4,uVar4,0xe364);
    uVar9 = adc_conv_result;
    lam_heater2_res_adc2 = uVar9;
    sVar8 = lam_heater2_res_adc;
    if (sVar8 == 0) {
      lam_heater2_res_filt = 0xffff;
    }
    else {
      uVar9 = lam_heater2_res_adc2;
      uVar9 = lam_heater2_res_adc;
      uVar11 = lib_div_u32();
      sVar8 = (short)uVar11;
      if ((short)((uint)uVar11 >> 0x10) == 0) {
        uVar10 = (ushort)(sVar8 != -1) << 1 | (ushort)(sVar8 == -1) << 3;
      }
      else {
        uVar10 = 0;
      }
      if ((bool)((byte)(uVar10 >> 3) | (byte)(uVar10 >> 1) & 1)) {
        lam_heater2_res_filt = sVar8;
      }
      else {
        lam_heater2_res_filt = 0xffff;
      }
    }
    uVar10 = lam_heater2_res_filt;
    if (uVar10 < DAT_10a8a4) {
      dtc2_set_clear_fault(0,0x2b,0);
      uVar10 = CONCAT11(extraout_RH4,DAT_1096a9);
      lam_heater2_diag_delay = DAT_1096a9;
    }
    else {
      uVar10 = lam_heater2_res_filt;
      if (DAT_10a8a4 < uVar10) {
        cVar1 = lam_heater2_diag_delay;
        uVar10 = CONCAT11((char)(uVar10 >> 8),cVar1);
        if (cVar1 == '\0') {
          uVar10 = dtc2_set_clear_fault(1,0x2b,0);
        }
      }
    }
  }
  return uVar10;
}



//////// lam_heater2_delay_tick @ 131940  size 22
// callers: 13866a

/* [high/b27] decrement downstream-heater startup delay E410 per 180deg */

void lam_heater2_delay_tick(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = lam_heater2_delay_timer;
  if (((sVar1 != 0) && (uVar2 = eng_throttle_flags, (uVar2 & 0x20) == 0)) &&
     (uVar2 = fuel_cut_flags, (uVar2 & 0x2000) != 0)) {
    lam_heater2_delay_timer = sVar1 + -1;
  }
  return;
}



//////// lam_heater1_reset @ 131956  size 56
// callers: 1315ac

/* [med/b27] reset upstream heater state/timer to off/preset */

void lam_heater1_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xfff7;
  lam_heater1_timer = 0;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xfdff;
  if ((ign_mode2_opt_byte & 1) == 0) {
    lam_heater1_duty_cnt = lam_heater1_duty_preset;
    uVar1 = DAT_00fd34;
    DAT_00fd34 = uVar1 | 0x100;
  }
  else {
    lam_heater1_duty_cnt = 0;
    if (lam_heater_duty_bot < lam_heater_duty_top) {
      uVar1 = DAT_00fd34;
      DAT_00fd34 = uVar1 & 0xff7f;
      uVar1 = DAT_00fd34;
      if ((uVar1 & 0x100) == 0) {
        uVar1 = out_driver_fault;
        out_driver_fault = uVar1 | 1;
        return;
      }
    }
  }
  return;
}



//////// lam_heater2_reset @ 13198e  size 20
// callers: 1315ac 13156a

/* [high/b27] reset downstream heater state/timer to off/preset */

void lam_heater2_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xffef;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 | 0x800;
  lam_heater2_timer = 0;
  lam_heater2_duty_cnt = lam_heater2_duty_preset;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0xefff;
  return;
}



//////// lam_heater1 @ 1319a2  size 334
// callers: 1315ac

/* [med/b27] upstream O2 heater soft-start/PWM driver -> FD72.3 */

ushort lam_heater1(void)

{
  char cVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 uVar6;
  byte bVar7;
  ushort uVar8;
  
  if ((ign_mode2_opt_byte & 1) == 0) {
    uVar8 = DAT_00fd34;
    if ((uVar8 & 0x80) != 0) {
      uVar8 = DAT_00fd72;
      DAT_00fd72 = uVar8 | 8;
      return ign_mode2_opt_byte & 1;
    }
    uVar8 = DAT_00fd34;
    if ((uVar8 & 0x100) == 0) {
      uVar2 = lam_heater1_timer;
      uVar8 = lib_add_u16_sat(uVar2,1);
      lam_heater1_timer = uVar8;
      if (DAT_10a89e <= uVar8) {
        uVar6 = lam_heater1_duty_cnt;
        uVar8 = lib_add_u8_sat(uVar6,lam_heater1_step_up);
        bVar7 = (byte)uVar8;
        lam_heater1_duty_cnt = bVar7;
        if (bVar7 == 0) {
          uVar4 = DAT_00fd72;
          DAT_00fd72 = uVar4 & 0xfff7;
          return uVar8;
        }
        if (bVar7 < lam_heater1_period) {
          lam_heater1_timer = 0;
        }
        else {
          uVar4 = DAT_00fd34;
          DAT_00fd34 = uVar4 | 0x80;
        }
        uVar4 = DAT_00fd72;
        DAT_00fd72 = uVar4 | 8;
        return uVar8;
      }
      cVar1 = lam_heater1_duty_cnt;
      if (cVar1 == '\0') {
        uVar8 = DAT_00fd72;
        DAT_00fd72 = uVar8 & 0xfff7;
        return 0;
      }
      uVar8 = lam_heater1_timer;
      if (uVar8 % (ushort)lam_heater1_period == 0) {
        uVar8 = DAT_00fd72;
        DAT_00fd72 = uVar8 | 8;
        return 0;
      }
      sVar3 = lam_heater1_timer;
      bVar7 = lam_heater1_duty_cnt;
      uVar8 = (sVar3 - (ushort)bVar7) % (ushort)lam_heater1_period;
      if (uVar8 == 0) {
        bVar7 = lam_heater1_duty_cnt;
        uVar4 = lam_heater1_timer;
        uVar5 = lam_heater1_timer;
        if (bVar7 == uVar5 || bVar7 < uVar4) {
          uVar8 = DAT_00fd72;
          DAT_00fd72 = uVar8 & 0xfff7;
          return 0;
        }
      }
    }
    else {
      uVar8 = (ushort)lam_heater1_duty_preset;
      if (lam_heater1_duty_preset == 0) {
        uVar4 = DAT_00fd72;
        DAT_00fd72 = uVar4 & 0xfff7;
      }
      else {
        uVar4 = DAT_00fd72;
        DAT_00fd72 = uVar4 | 8;
        if ((lam_heater1_period <= lam_heater1_duty_preset) || (DAT_10a89e <= uVar8)) {
          uVar4 = DAT_00fd34;
          DAT_00fd34 = uVar4 | 0x80;
        }
      }
      uVar4 = DAT_00fd34;
      DAT_00fd34 = uVar4 & 0xfeff;
    }
  }
  else {
    uVar8 = DAT_00fd34;
    if ((uVar8 & 0x80) == 0) {
      uVar8 = DAT_00fd34;
      if ((uVar8 & 0x100) == 0) {
        uVar6 = lam_heater1_duty_cnt;
        uVar8 = lib_sub_u8_floor0(uVar6,1);
        lam_heater1_duty_cnt = (char)uVar8;
        if ((char)uVar8 == '\0') {
          uVar8 = DAT_00fd72;
          if ((uVar8 & 8) == 0) {
            uVar8 = DAT_00fd72;
            DAT_00fd72 = uVar8 | 8;
            lam_heater1_duty_cnt = lam_heater_duty_bot;
            return (ushort)lam_heater_duty_bot;
          }
          uVar8 = DAT_00fd72;
          DAT_00fd72 = uVar8 & 0xfff7;
          uVar8 = lib_sub_u8_floor0(lam_heater_duty_top,lam_heater_duty_bot);
          lam_heater1_duty_cnt = (char)uVar8;
          return uVar8;
        }
      }
      else {
        uVar8 = DAT_00fd72;
        DAT_00fd72 = uVar8 | 8;
        uVar8 = DAT_00fd34;
        DAT_00fd34 = uVar8 | 0x80;
        uVar8 = DAT_00fd34;
        DAT_00fd34 = uVar8 & 0xfeff;
        uVar8 = lam_heater1_timer;
        if (uVar8 < DAT_10a8a2) {
          lam_heater1_timer = uVar8 + 1;
          return uVar8 + 1;
        }
      }
    }
    else {
      uVar8 = lam_heater1_timer;
      if (uVar8 < DAT_10a8a2) {
        lam_heater1_timer = uVar8 + 1;
        uVar4 = DAT_00fd72;
        DAT_00fd72 = uVar4 | 8;
        return uVar8 + 1;
      }
      uVar8 = (ushort)lam_heater_duty_bot;
      if (lam_heater_duty_bot < lam_heater_duty_top) {
        uVar8 = DAT_00fd34;
        DAT_00fd34 = uVar8 & 0xff7f;
        uVar8 = DAT_00fd72;
        DAT_00fd72 = uVar8 & 0xfff7;
        uVar6 = lib_sub_u8_floor0(lam_heater_duty_top,lam_heater_duty_bot);
        lam_heater1_duty_cnt = uVar6;
        uVar8 = out_driver_fault;
        out_driver_fault = uVar8 | 1;
        return 1;
      }
    }
  }
  return uVar8;
}



//////// lam_heater2 @ 131af0  size 180
// callers: 1315ac

/* [low/b27] downstream O2 heater soft-start/PWM driver -> FD72.4 */

ushort lam_heater2(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  byte bVar7;
  ushort in_r4;
  ushort uVar8;
  
  uVar8 = DAT_00fd34;
  if ((uVar8 & 0x400) != 0) {
    uVar8 = DAT_00fd72;
    DAT_00fd72 = uVar8 | 0x10;
    return in_r4;
  }
  uVar8 = DAT_00fd34;
  if ((uVar8 & 0x800) == 0) {
    uVar3 = lam_heater2_timer;
    uVar8 = lib_add_u16_sat(uVar3,1);
    lam_heater2_timer = uVar8;
    if (DAT_10a8a0 <= uVar8) {
      uVar2 = lam_heater2_duty_cnt;
      uVar8 = lib_add_u8_sat(uVar2,lam_heater2_step_up);
      bVar7 = (byte)uVar8;
      lam_heater2_duty_cnt = bVar7;
      if (bVar7 == 0) {
        uVar5 = DAT_00fd72;
        DAT_00fd72 = uVar5 & 0xffef;
        return uVar8;
      }
      if (bVar7 < DAT_1096a2) {
        lam_heater2_timer = 0;
      }
      else {
        uVar5 = DAT_00fd34;
        DAT_00fd34 = uVar5 | 0x400;
      }
      uVar5 = DAT_00fd72;
      DAT_00fd72 = uVar5 | 0x10;
      return uVar8;
    }
    cVar1 = lam_heater2_duty_cnt;
    if (cVar1 == '\0') {
      uVar8 = DAT_00fd72;
      DAT_00fd72 = uVar8 & 0xffef;
      return 0;
    }
    uVar8 = lam_heater2_timer;
    if (uVar8 % (ushort)DAT_1096a2 == 0) {
      uVar8 = DAT_00fd72;
      DAT_00fd72 = uVar8 | 0x10;
      return 0;
    }
    sVar4 = lam_heater2_timer;
    bVar7 = lam_heater2_duty_cnt;
    uVar8 = (sVar4 - (ushort)bVar7) % (ushort)DAT_1096a2;
    if (uVar8 == 0) {
      bVar7 = lam_heater2_duty_cnt;
      uVar5 = lam_heater2_timer;
      uVar6 = lam_heater2_timer;
      if (bVar7 == uVar6 || bVar7 < uVar5) {
        uVar8 = DAT_00fd72;
        DAT_00fd72 = uVar8 & 0xffef;
        return 0;
      }
    }
  }
  else {
    if (lam_heater2_duty_preset == 0) {
      uVar8 = DAT_00fd72;
      DAT_00fd72 = uVar8 & 0xffef;
    }
    else {
      uVar8 = DAT_00fd72;
      DAT_00fd72 = uVar8 | 0x10;
      if ((DAT_1096a2 <= lam_heater2_duty_preset) || (DAT_10a8a0 <= lam_heater2_duty_preset)) {
        uVar8 = DAT_00fd34;
        DAT_00fd34 = uVar8 | 0x400;
      }
    }
    uVar8 = (ushort)lam_heater2_duty_preset;
    uVar5 = DAT_00fd34;
    DAT_00fd34 = uVar5 & 0xf7ff;
  }
  return uVar8;
}



//////// load_init_capture_state @ 131ba4  size 6
// callers: 12c90c

/* [med/b27] load-model init: seed FD36.0 from capture flag FDDA.12 */

void load_init_capture_state(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd36;
  uVar3 = diag_fault_flags;
  uVar2 = DAT_00fd36;
  DAT_00fd36 = uVar2 & 0xfffe | (uVar3 & 0x1000) >> 0xc;
  return;
}



//////// load_model_reset_thunk1 @ 131baa  size 6
// callers: 12c9d6

/* [high/b27] tail-call load_model_reset (init_modules_list2) */

void load_model_reset_thunk1(void)

{
  load_model_reset();
  return;
}



//////// load_model_reset_thunk2 @ 131bb0  size 6
// callers: 12c7c0

/* [high/b27] tail-call load_model_reset (power-on list) */

void load_model_reset_thunk2(void)

{
  load_model_reset();
  return;
}



//////// load_transient_model @ 131bb6  size 744
// callers: 138802

/* [med/b27] throttle/IAC air model: area E436, air mass E434, pred MAP E164, lead E426, tip-in
   E165, vacuum corr E166 */

ushort load_transient_model(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  short sVar9;
  short sVar10;
  ushort uVar11;
  char cVar12;
  ushort uVar13;
  
  uVar6 = sens_tps_rel;
  lib_axis_search_u8_x(0x5ae5,uVar6);
  uVar7 = lib_interp1d_u16(0x28b6);
  uVar8 = idle_step_cmd;
  lib_axis_search_u8_x(0x5adb,uVar8 >> 8);
  uVar8 = lib_interp1d_u16((short)&load_iac_area);
  uVar7 = lib_add_u16_sat(uVar7,uVar8 >> 4);
  load_flow_area = uVar7;
  bVar5 = sens_coolant;
  if ((DAT_10972e < bVar5) &&
     (((DAT_10972f < bVar5 || (uVar8 = fuel_enrich_flags, (uVar8 & 1) != 0)) &&
      (uVar8 = immo_status_word, (uVar8 & 0x40) != 0)))) {
    uVar13 = load_map_pred_hi;
    uVar8 = load_map_pred_lo;
    if (uVar8 <= uVar13) {
      uVar8 = DAT_00fd34;
      DAT_00fd34 = uVar8 | 0x8000;
    }
  }
  uVar8 = immo_status_word;
  if (((uVar8 & 0x40) == 0) ||
     ((uVar8 = eng_throttle_flags, (uVar8 & 0x20) == 0 &&
      ((uVar8 = DAT_00fd90, (uVar8 & 0x1000) == 0 ||
       (uVar8 = diag_fault_flags, (uVar8 & 0x1000) == 0)))))) {
    uVar8 = DAT_00fd34;
    DAT_00fd34 = uVar8 & 0x7fff;
  }
  uVar8 = DAT_00fd34;
  DAT_00fd34 = uVar8 & 0xdfff;
  uVar2 = crank_t180;
  uVar7 = load_flow_area;
  sVar9 = lib_mul_u16_q12_sat(uVar2,uVar7);
  if (sVar9 == -1) {
    uVar8 = DAT_00fd34;
    DAT_00fd34 = uVar8 | 0x2000;
  }
  uVar8 = DAT_00fd72;
  if ((uVar8 & 0x2000) == 0) {
    uVar6 = crank_rpm_axis;
    sVar10 = lib_interp1d_u8_equidistant((short)&load_flow_gain_rpm,0x5ac2,uVar6);
    uVar8 = lib_mul_u16_hi(sVar9,sVar10 << 8);
  }
  else {
    uVar6 = crank_rpm_axis;
    sVar10 = lib_interp1d_u8_equidistant((short)&load_flow_gain_rpm_alt,0x5ac2,uVar6);
    uVar8 = lib_mul_u16_hi(sVar9,sVar10 << 8);
  }
  if (DAT_10a8ac <= uVar8) {
    uVar8 = DAT_10a8ac;
  }
  load_air_mass = uVar8;
  uVar8 = uVar8 / load_air_charge_div;
  if (0xff < uVar8) {
    uVar8 = 0xff;
  }
  load_air_charge = (char)uVar8;
  load_pred_map();
  uVar8 = flags_fd1e;
  if (((uVar8 & 0x4000) == 0) &&
     ((uVar8 = DAT_00fd90, (uVar8 & 0x1000) == 0 || (uVar8 = DAT_00fd90, (uVar8 & 0x2000) == 0)))) {
    uVar8 = DAT_00fd34;
    if ((uVar8 & 0x4000) == 0) {
      uVar13 = load_map_pred_hi;
      uVar8 = load_map_pred_lo;
      if (uVar13 < uVar8) goto LAB_131cd6;
    }
    uVar13 = load_map_pred_hi;
    uVar8 = load_map_pred_lo;
    if (uVar13 < uVar8) {
      sVar9 = load_map_pred_lo;
      sVar10 = load_map_pred_hi;
      uVar8 = sVar9 - sVar10;
      cVar12 = -1;
      uVar13 = DAT_00fd34;
      if ((uVar13 & 0x8000) == 0) {
        uVar6 = crank_rpm_axis;
        bVar5 = lib_interp1d_u8_equidistant((short)&load_lead_gain_accel,0x5ac2,uVar6);
        uVar13 = DAT_10a8b0;
      }
      else {
        uVar13 = DAT_10a8ae;
        bVar5 = DAT_1096ad;
      }
    }
    else {
      sVar10 = load_map_pred_hi;
      sVar9 = load_map_pred_lo;
      uVar8 = sVar10 - sVar9;
      cVar12 = '\x01';
      uVar13 = DAT_00fd34;
      if ((uVar13 & 0x8000) == 0) {
        uVar6 = crank_rpm_axis;
        bVar5 = lib_interp1d_u8_equidistant((short)&load_lead_gain_decel,0x5ac2,uVar6);
        uVar13 = DAT_10a8b0;
      }
      else {
        uVar13 = DAT_10a8ae;
        bVar5 = DAT_1096ac;
      }
    }
    if (uVar13 < uVar8) {
      uVar6 = load_map_rel;
      uVar11 = lib_interp1d_u8_equidistant((short)&load_lead_gain_load,0x5ac2,uVar6);
      bVar4 = load_baro_inv;
      bVar4 = (byte)((uVar11 & 0xff) * (ushort)(byte)~bVar4 >> 8);
      uVar8 = lib_mul_u16_q8_sat16((short)((ushort)bVar4 * (ushort)bVar5) >> 8,uVar8 - uVar13,bVar4)
      ;
      load_map_lead = (uVar8 >> 1) * (short)cVar12;
      bVar5 = load_baro_inv;
      bVar5 = ~bVar5;
      bVar4 = sens_map;
      if (bVar5 < bVar4) {
        bVar5 = sens_map;
      }
      uVar6 = sens_map;
      sVar9 = load_map_lead;
      uVar8 = lib_add_u16_s16_sat(uVar6,sVar9 / 8);
      if (bVar5 < uVar8) {
        uVar8 = (ushort)bVar5;
      }
      load_map_pred = (char)uVar8;
    }
    else {
      load_map_lead = 0;
      uVar6 = sens_map;
      load_map_pred = uVar6;
    }
  }
  else {
LAB_131cd6:
    load_map_lead = 0;
    uVar6 = sens_map;
    load_map_pred = uVar6;
  }
  uVar6 = load_map_pred;
  uVar1 = sens_map;
  bVar5 = lib_sub_u8_floor0(uVar6,uVar1);
  if ((bVar5 != 0) && (DAT_1096f0 < bVar5)) {
    bVar3 = fuel_warmup_map_sel;
    bVar4 = load_map_pred;
    if (*(byte *)((uint3)bVar3 + 0x10971a) < bVar4) {
      bVar3 = fuel_warmup_map_sel;
      bVar4 = sens_map;
      if ((*(byte *)((uint3)bVar3 + 0x109706) < bVar4) && (bVar4 = sens_coolant, DAT_1096f1 < bVar4)
         ) {
        bVar4 = fuel_warmup_map_sel;
        uVar6 = (undefined1)((ushort)*(byte *)((uint3)bVar4 + 0x1096f2) * (ushort)bVar5 >> 8);
        goto LAB_131e38;
      }
    }
  }
  uVar6 = 0;
LAB_131e38:
  ign_tipin_retard = uVar6;
  uVar8 = ign_knk_opts & 0x80;
  if ((ign_knk_opts & 0x80) == 0) {
    fuel_vacuum_corr = 0;
  }
  else {
    bVar5 = load_baro_inv;
    uVar6 = load_map_pred;
    uVar8 = lib_sub_u8_floor0(~bVar5,uVar6);
    uVar13 = (uVar8 & 0xff) * (ushort)fuel_vacuum_corr_gain;
    uVar8 = uVar13 >> 8;
    fuel_vacuum_corr = (char)(uVar13 >> 8);
  }
  bVar5 = load_map_pred;
  uVar13 = flags_fd1e;
  if ((uVar13 & 0x4000) == 0) {
    uVar7 = load_map_pred_filt;
    uVar8 = lib_lerp_u16(uVar7,(ushort)bVar5 << 8,(ushort)load_map_pred_filt_coef << 8);
    load_map_pred_filt = uVar8;
  }
  else {
    load_map_pred_filt = (ushort)bVar5 << 8;
  }
  return uVar8;
}



//////// load_pred_filt @ 131e9e  size 214
// callers: 13866a

/* [med/b27] filter predicted load E428/E42A, pred-curve out E167, vacuum E2BC (per 180deg) */

void load_pred_filt(void)

{
  short sVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  bVar2 = load_map_pred;
  sVar1 = (ushort)bVar2 << 8;
  uVar7 = flags_fd1e;
  if ((uVar7 & 0x4000) == 0) {
    uVar6 = load_pred_filt_fast;
    uVar6 = lib_lerp_u16(uVar6,sVar1,(ushort)load_pred_filt_coef_fast << 8);
    load_pred_filt_fast = uVar6;
    uVar6 = load_pred_filt_slow;
    uVar6 = lib_lerp_u16(uVar6,sVar1,DAT_10a8b2);
    load_pred_filt_slow = uVar6;
  }
  else {
    load_pred_filt_slow = sVar1;
    load_pred_filt_fast = sVar1;
  }
  uVar7 = DAT_00fd90;
  if ((((((uVar7 & 0x1000) == 0) || (uVar7 = DAT_00fd36, (uVar7 & 2) != 0)) &&
       ((uVar7 = DAT_00fd90, (uVar7 & 0x1000) != 0 || (uVar7 = DAT_00fd36, (uVar7 & 2) == 0)))) &&
      ((uVar7 = diag_fault_flags, (uVar7 & 0x1000) == 0 || (uVar7 = DAT_00fd36, (uVar7 & 1) != 0))))
     && ((uVar7 = diag_fault_flags, (uVar7 & 0x1000) != 0 || (uVar7 = DAT_00fd36, (uVar7 & 1) == 0))
        )) {
    load_pred_map();
    uVar6 = load_map_pred_lo;
    uVar3 = load_map_pred_hi;
    uVar7 = lib_lerp_u16(uVar6,uVar3,(ushort)load_pred_blend_coef << 8);
  }
  else {
    uVar4 = DAT_00fd90;
    uVar7 = DAT_00fd36;
    DAT_00fd36 = uVar7 & 0xfffd | ((uVar4 & 0x1000) >> 0xc) << 1;
    uVar4 = diag_fault_flags;
    uVar7 = DAT_00fd36;
    DAT_00fd36 = uVar7 & 0xfffe | (uVar4 & 0x1000) >> 0xc;
    uVar7 = load_map_pred_hi;
  }
  if ((ushort)PTR_DAT_10a8b4 < uVar7) {
    uVar7 = (ushort)PTR_DAT_10a8b4;
  }
  load_vacuum_amt = (ushort)PTR_DAT_10a8b4 - uVar7;
  load_map_pred_lo = uVar7;
  uVar7 = ((ushort)PTR_DAT_10a8b4 - uVar7) / (ushort)load_vacuum_div;
  if (0xff < uVar7) {
    uVar7 = 0xff;
  }
  uVar5 = lib_interp1d_u8_equidistant((short)&load_pred_curve,0x5ac2,uVar7 & 0xff);
  load_pred_curve_out = uVar5;
  load_vacuum = (char)uVar7;
  return;
}



//////// load_pred_map_cmp @ 131f74  size 22
// callers: 13895c

/* [med/b27] set/clear pred-MAP rising latch FD34.14 from E42E vs E430 */

void load_pred_map_cmp(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = DAT_00fd2c;
  if ((uVar1 & 0x40) != 0) {
    uVar1 = DAT_00fd34;
    DAT_00fd34 = uVar1 & 0xbfff;
    return;
  }
  uVar2 = load_map_pred_hi;
  uVar1 = load_map_pred_lo;
  if (uVar1 <= uVar2) {
    uVar1 = DAT_00fd34;
    DAT_00fd34 = uVar1 | 0x4000;
  }
  return;
}



//////// load_pred_map @ 131f8a  size 60
// callers: 131e9e 131bb6

/* [low/b27] predicted MAP E430 = air mass * pred curve, limited by map 0x16C0 */

void load_pred_map(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar2 = crank_rpm_axis;
  sVar4 = lib_interp1d_u8_equidistant((short)&load_pred_map_max,0x5ac2,uVar2);
  uVar6 = sVar4 * 0x100;
  bVar1 = load_pred_curve_out;
  uVar3 = load_air_mass;
  uVar5 = lib_mul_u16_q15_sat((ushort)bVar1 << 8,uVar3);
  if (uVar5 <= uVar6) {
    uVar6 = uVar5;
  }
  load_map_pred_hi = uVar6;
  return;
}



//////// load_model_reset @ 131fc6  size 42
// callers: 131baa 131bb0

/* [high/b27] reset air/load model to baro full-scale refs, clear lead/vacuum/latches */

void load_model_reset(void)

{
  ushort uVar1;
  
  load_air_mass = DAT_10a8ac;
  load_map_pred_lo = PTR_DAT_10a8b4._0_2_;
  load_map_pred_hi = PTR_DAT_10a8b4._0_2_;
  load_vacuum_amt = 0;
  load_pred_curve_out = load_pred_curve;
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 & 0xfffd;
  load_map_lead = 0;
  uVar1 = DAT_00fd34;
  DAT_00fd34 = uVar1 & 0x7fff;
  return;
}



//////// crank_stop_handler @ 131ff0  size 82
// callers: 12c9d6

/* [med/b27] engine-stop: mark stopped, invalidate T180, substitute coolant RPM, reload filter coef
    */

void crank_stop_handler(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  
  bVar1 = eng_speed_rpm32;
  if (bVar1 < crank_running_rpm_thr) {
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 | 0x20;
  }
  else {
    uVar2 = flags_fd6a;
    if (((uVar2 & 4) == 0) && (uVar2 = sync_status, (uVar2 & 0x1000) == 0)) {
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf;
    }
    else {
      uVar2 = PSW;
      PSW = uVar2 | 0x40;
    }
    uVar3 = flags_fd6a;
    uVar4 = PSW;
    uVar2 = flags_fd6a;
    flags_fd6a = uVar2 & 0xfffb | ((uVar4 & 0x40) >> 6) << 2;
    uVar2 = DAT_00fd36;
    if ((uVar2 & 0x20) == 0) {
      crank_stall_update();
      uVar2 = DAT_00fd36;
      DAT_00fd36 = uVar2 | 0x20;
    }
  }
  crank_rpm_filt = 0;
  crank_t180 = 0xffff;
  crank_t180_prev = 0xffff;
  crank_rpm_substitute();
  uVar5 = eng_speed_rpm32;
  uVar5 = lib_interp1d_u8_equidistant((short)&crank_map_filt_coef,0x5ac2,uVar5);
  crank_map_filter_coef = uVar5;
  return;
}



//////// crank_calc_rpm @ 132042  size 284
// callers: 13866a

/* [high/b27] RPMx8 E43E=0x3938000/T180, RPM E438, axis E16A, RPM history, decel flag FD36.6 */

void crank_calc_rpm(void)

{
  ushort uVar1;
  uint uVar2;
  byte bVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  
  uVar4 = crank_t180;
  crank_t180_prev = uVar4;
  uVar4 = crank_rpm_hist4;
  crank_rpm_hist2 = uVar4;
  uVar4 = crank_rpm_hist1;
  crank_rpm_hist4 = uVar4;
  uVar4 = crank_rpm_hist3;
  crank_rpm_hist1 = uVar4;
  uVar4 = crank_rpm;
  crank_rpm_hist3 = uVar4;
  sVar7 = crank_t180_lo;
  uVar1 = crank_t180_hi;
  if (uVar1 == (sVar7 != -1) && sVar7 == -1 || uVar1 == 0 && sVar7 != -1) {
    uVar1 = crank_t180_lo;
    crank_t180 = uVar1;
    uVar1 = (ushort)(0x3938000 / (uint)uVar1);
    crank_rpm_x8 = uVar1;
    crank_rpm = uVar1 >> 3;
    uVar4 = crank_rpm_x8;
    uVar1 = crank_rpm_x8;
    eng_speed_rpm32 = (char)((ushort)uVar4 >> 8) + (char)((uVar1 & 0x80) >> 7);
  }
  else {
    crank_t180 = 0xffff;
    uVar1 = crank_t180_lo;
    sVar7 = crank_t180_hi;
    uVar2 = 0x3938000 / (uint)(uVar1 >> 4 & 0xfff0 | sVar7 << 0xc);
    uVar1 = (ushort)uVar2;
    crank_rpm = uVar1 >> 7;
    crank_rpm_x8 = uVar1 >> 4;
    eng_speed_rpm32 = ((byte)(uVar2 >> 8) >> 4) + (char)((uVar1 >> 8 & 0xf) >> 3);
  }
  uVar1 = flags_fd1e;
  if (((uVar1 & 0x4000) == 0) &&
     (uVar4 = crank_t180, (byte)((ushort)uVar4 >> 8) < crank_rpm_drop_thr)) {
    uVar4 = crank_t180;
    uVar5 = crank_t180_prev;
    uVar6 = lib_absdiff_u16(uVar4,uVar5);
    uVar1 = crank_t180_prev;
    if (uVar1 >> 1 < uVar6) {
      uVar1 = DAT_00fd36;
      DAT_00fd36 = uVar1 | 0x40;
    }
  }
  uVar1 = can_status_flags;
  can_status_flags = uVar1 | 2;
  uVar4 = crank_rpm_x8;
  can_tps_tx_word = uVar4;
  bVar3 = eng_speed_rpm32;
  sVar7 = (ushort)bVar3 * 2 + -0x32;
  if (sVar7 < 0x100) {
    if (sVar7 < 0) {
      sVar7 = 0;
    }
  }
  else {
    sVar7 = 0xff;
  }
  crank_rpm_axis = (char)sVar7;
  return;
}



//////// crank_rpm_filt @ 13215e  size 72
// callers: 138992

/* [med/b27] reload RPM map-filter coef F76A, blend filtered RPM E444 toward E438 */

void crank_rpm_filt(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  
  uVar4 = eng_speed_rpm32;
  uVar4 = lib_interp1d_u8_equidistant((short)&crank_map_filt_coef,0x5ac2,uVar4);
  crank_map_filter_coef = uVar4;
  uVar5 = 0;
  uVar3 = flags_fd1e;
  if ((uVar3 & 0x1000) != 0) {
    bVar1 = eng_speed_rpm32;
    if (bVar1 < crank_rpm_blend_thr) {
      uVar2 = crank_rpm_filt;
      uVar5 = crank_rpm;
      uVar5 = lib_lerp_u16(uVar2,uVar5,(ushort)crank_rpm_blend_coef << 8);
    }
    else {
      uVar5 = crank_rpm;
    }
  }
  crank_rpm_filt = uVar5;
  return;
}



//////// ign_crank_advance_calc @ 1321a6  size 102
// callers: 12baa0 12b842 12ba5a

/* [high/b27] cranking advance E16B from warm/cold curves 0x173F/0x1748 over RPM */

void ign_crank_advance_calc(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  uVar4 = DAT_00fd22;
  if ((uVar4 & 1) == 0) {
    uVar4 = 0;
    uVar2 = crank_rpm;
    if ((0x40 < uVar2) && (uVar4 = uVar2 - 0x40 >> 2, 0xff < uVar4)) {
      uVar4 = 0xff;
    }
    bVar1 = sens_coolant;
    if (ign_crank_ect_thr < bVar1) {
      uVar3 = lib_interp1d_u8_equidistant((short)&ign_crank_adv_warm,0x5ac2,uVar4 & 0xff);
      ign_crank_adv = uVar3;
    }
    else {
      uVar3 = lib_interp1d_u8_equidistant((short)&ign_crank_adv_cold,0x5ac2,uVar4 & 0xff);
      ign_crank_adv = uVar3;
    }
  }
  else {
    ign_crank_adv = ign_crank_adv_fixed;
  }
  return;
}



//////// crank_rpm_substitute @ 13220c  size 78
// callers: 131ff0 138a34

/* [med/b27] engine not running: RPM vars = 2*table(cal 0x1733, coolant) */

void crank_rpm_substitute(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar4 = flags_fd1e;
  if ((uVar4 & 0x1000) == 0) {
    uVar2 = sens_coolant;
    uVar4 = lib_interp1d_u8_equidistant((short)&crank_crank_rpm_vs_clt,0x5ac2,uVar2);
    sVar1 = (uVar4 & 0xff) << 1;
    crank_rpm = sVar1;
    crank_rpm_hist3 = sVar1;
    uVar3 = crank_rpm;
    crank_rpm_hist1 = uVar3;
    uVar3 = crank_rpm;
    crank_rpm_hist4 = uVar3;
    uVar3 = crank_rpm;
    crank_rpm_hist2 = uVar3;
    uVar4 = crank_rpm;
    crank_rpm_x8 = uVar4 << 3;
    eng_speed_rpm32 = (char)((uVar4 & 0x1fff) >> 5);
    crank_rpm_axis = 0;
  }
  return;
}



//////// crank_stall_update @ 13225a  size 118
// callers: 131ff0 1389c6

/* [med/b27] stall/resync hysteresis on FD36.5, report running status code 0x0A */

void crank_stall_update(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar2 = DAT_00fd36;
  if ((uVar2 & 0x20) == 0) {
    bVar1 = eng_speed_rpm32;
    if (bVar1 < crank_running_rpm_thr) {
      uVar2 = DAT_00fd36;
      DAT_00fd36 = uVar2 | 0x20;
    }
  }
  else {
    bVar1 = eng_speed_rpm32;
    if (crank_running_rpm_thr <= bVar1) {
      uVar2 = DAT_00fd36;
      DAT_00fd36 = uVar2 & 0xffdf;
    }
  }
  uVar2 = DAT_00fd36;
  if ((uVar2 & 0x20) == 0) {
    uVar3 = DAT_00fd36;
    uVar4 = flags_fd6a;
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 & 0xffef | ((uVar4 & 4) >> 2) << 4;
  }
  else {
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 & 0xffef;
  }
  uVar2 = flags_fd6a;
  flags_fd6a = uVar2 & 0xfffb;
  uVar2 = flags_fd1e;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = DAT_00fd36;
    if ((uVar2 & 0x10) == 0) {
      dtc2_set_clear_fault(0,10,0);
      return;
    }
    dtc2_set_clear_fault(1,10,0);
    return;
  }
  uVar2 = DAT_00fd36;
  if (((uVar2 & 0x40) == 0) && (uVar2 = DAT_00fd36, (uVar2 & 0x10) == 0)) {
    dtc2_set_clear_fault(0,10,0);
    return;
  }
  dtc2_set_clear_fault(1,10,0);
  uVar2 = DAT_00fd36;
  DAT_00fd36 = uVar2 & 0xffbf;
  return;
}



//////// crank_sync_reset_thunk1 @ 1322d0  size 6
// callers: 12c7c0

/* [high/b27] tail-call crank_sync_reset (power-on list) */

void crank_sync_reset_thunk1(void)

{
  idle_decel_reset();
  return;
}



//////// crank_sync_reset_thunk2 @ 1322d6  size 6
// callers: 12c8a2

/* [high/b27] tail-call crank_sync_reset (periodic list) */

void crank_sync_reset_thunk2(void)

{
  idle_decel_reset();
  return;
}



//////// crank_sync_reset_thunk3 @ 1322dc  size 6
// callers: 12c90c

/* [high/b27] tail-call crank_sync_reset (init_modules_list1) */

void crank_sync_reset_thunk3(void)

{
  idle_decel_reset();
  return;
}



//////// idle_decel_reset_entry @ 1322e2  size 6
// callers: 12c9d6

/* [high/b28] wrapper: reset idle decel crank-accel state via 0x132594 */

void idle_decel_reset_entry(void)

{
  idle_decel_reset();
  return;
}



//////// idle_calc_crank_accel @ 1322e8  size 300
// callers: 13866a

/* [med/b28] compute crank angular acceleration (e16c) and decel-detect flags from t180 derivative
    */

void idle_calc_crank_accel(void)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  short sVar7;
  short sVar8;
  ushort uVar9;
  
  bVar1 = eng_speed_rpm32;
  if (bVar1 < 0x6e) {
    uVar6 = crank_t180;
    uVar3 = crank_t180_prev;
    uVar6 = lib_sub_u16_to_s16_sat(uVar6,uVar3);
    sVar7 = lib_mul_s16_u16_sat(uVar6,(ushort)bVar1 << 1);
    crank_accel_raw = sVar7;
    sVar8 = crank_accel_filt;
    sVar8 = lib_lerp_u16(sVar8 + -0x8000,sVar7 + -0x8000,(ushort)idle_crank_accel_filt_coeff << 8);
    sVar8 = sVar8 + -0x8000;
    crank_accel_filt = sVar8;
    if (sVar8 < 0) {
      sVar8 = crank_accel_filt;
      uVar9 = lib_mul_u16_q8_sat16(-sVar8 >> 8,(ushort)bVar1 * (ushort)bVar1);
      uVar9 = uVar9 >> 2;
      if (0x7fff < uVar9) {
        uVar9 = 0x7fff;
      }
      uVar9 = -uVar9;
    }
    else {
      uVar9 = lib_mul_u16_q8_sat16(sVar8 >> 8,(ushort)bVar1 * (ushort)bVar1);
      uVar9 = uVar9 >> 2;
      if (0x7fff < uVar9) {
        uVar9 = 0x7fff;
      }
    }
    if ((short)uVar9 < 0x80) {
      if ((short)uVar9 < -0x80) {
        uVar9 = 0xff80;
      }
    }
    else {
      uVar9 = 0x7f;
    }
    crank_accel = (char)uVar9;
    uVar4 = DAT_00fd36;
    if ((uVar4 & 0x100) == 0) {
      if (idle_decel_enter_thr < (char)uVar9) {
        uVar9 = DAT_00fd36;
        DAT_00fd36 = uVar9 | 0x100;
        uVar5 = idle_decel_persist;
        uVar5 = lib_add_u8_sat(uVar5,idle_decel_persist_step);
        idle_decel_persist = uVar5;
      }
    }
    else {
      cVar2 = crank_accel;
      if (cVar2 < idle_decel_exit_thr) {
        uVar9 = DAT_00fd36;
        DAT_00fd36 = uVar9 & 0xfeff;
        uVar5 = idle_decel_persist;
        uVar5 = lib_add_u8_sat(uVar5,idle_decel_persist_step);
        idle_decel_persist = uVar5;
      }
    }
  }
  else {
    crank_accel_raw = 0;
    crank_accel_filt = 0;
    crank_accel = 0;
    idle_decel_persist = 0xff;
  }
  uVar9 = DAT_00fd36;
  if ((((uVar9 & 0x80) == 0) && (uVar9 = DAT_00fd2c, (uVar9 & 0x40) == 0)) &&
     (sVar8 = crank_accel_filt, 0 < sVar8)) {
    uVar9 = DAT_00fd36;
    DAT_00fd36 = uVar9 | 0x80;
  }
  return;
}



//////// idle_calc_decel_airboost @ 132414  size 216
// callers: 12e15e 12e294 12e26c 12e2aa

/* [med/b28] compute idle-air decel dashpot term e44a from accel/coolant/persistence tables */

void idle_calc_decel_airboost(void)

{
  byte bVar1;
  undefined1 uVar2;
  short sVar3;
  char cVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined2 uVar8;
  
  cVar4 = crank_accel;
  if (cVar4 < '\0') {
    cVar4 = crank_accel;
    bVar1 = -cVar4;
  }
  else {
    bVar1 = crank_accel;
  }
  uVar5 = DAT_00fd36;
  if (((uVar5 & 0x80) == 0) || (bVar1 < idle_decel_accel_min)) {
    idle_decel_airboost = 0;
  }
  else {
    cVar4 = crank_accel;
    if (cVar4 * 2 < 0x80) {
      if (cVar4 * 2 < -0x80) {
        cVar4 = -0x80;
      }
      else {
        cVar4 = crank_accel;
        cVar4 = cVar4 << 1;
      }
    }
    else {
      cVar4 = '\x7f';
    }
    uVar5 = lib_interp1d_u8_equidistant((short)&idle_decel_accel_tbl,0x5ac2,cVar4 + -0x80);
    uVar2 = sens_coolant;
    uVar6 = lib_interp1d_u8_equidistant((short)&idle_decel_coolant_tbl,0x5ac2,uVar2);
    uVar2 = idle_decel_persist;
    uVar7 = lib_interp1d_u8_equidistant((short)&idle_decel_persist_tbl,0x5ac2,uVar2);
    sVar3 = crank_accel_filt;
    uVar8 = lib_mul_s16_u16_sat(sVar3 >> 8,
                                (short)((uVar7 & 0xff) *
                                       ((short)((uVar6 & 0xff) * (uVar5 & 0xff)) >> 8 & 0xffU)) >> 8
                               );
    idle_decel_airboost = uVar8;
  }
  sVar3 = idle_decel_airboost;
  if (sVar3 <= idle_decel_airboost_min) {
    idle_decel_airboost = idle_decel_airboost_min;
  }
  return;
}



//////// idle_update_decel_counter @ 1324ec  size 162
// callers: 138992

/* [med/b28] update decel persistence counter e16d from RPM table minus |accel| */

void idle_update_decel_counter(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  char cVar4;
  ushort uVar5;
  short sVar6;
  
  bVar1 = eng_speed_rpm32;
  if (bVar1 < 0x6e) {
    uVar5 = lib_add_u8_s8_sat(bVar1,0xfff1);
    if ((uVar5 & 0xff) * 4 < 0x100) {
      uVar3 = eng_speed_rpm32;
      cVar2 = lib_add_u8_s8_sat(uVar3,0xfff1);
      cVar2 = cVar2 << 2;
    }
    else {
      cVar2 = -1;
    }
    uVar3 = lib_interp1d_u8_equidistant((short)&idle_decel_persist_rpm_tbl,0x5ac2,cVar2);
    cVar4 = lib_sub_u8_to_s8_sat(uVar3,0x80);
    cVar2 = crank_accel;
    if (cVar2 < '\0') {
      cVar2 = crank_accel;
      sVar6 = -(short)cVar2;
    }
    else {
      cVar2 = crank_accel;
      sVar6 = (short)cVar2;
    }
    cVar2 = lib_sub_s8_offset_sat((short)cVar4,sVar6 * (ushort)idle_decel_persist_gain >> 8);
    uVar3 = idle_decel_persist;
    uVar3 = lib_add_u8_s8_sat(uVar3,(short)cVar2);
    idle_decel_persist = uVar3;
  }
  else {
    idle_decel_persist = 0xff;
  }
  return;
}



//////// idle_clear_decel_airboost @ 13258e  size 6
// callers: 12de7a

/* [high/b28] e44a = 0 */

void idle_clear_decel_airboost(void)

{
  idle_decel_airboost = 0;
  return;
}



//////// idle_decel_reset @ 132594  size 22
// callers: 1322d0 1322e2 1322d6 1322dc

/* [high/b28] reset idle decel accel state (e44a/e44e/e16c/e16d, FD36 bits) */

void idle_decel_reset(void)

{
  ushort uVar1;
  
  idle_decel_airboost = 0;
  crank_accel_filt = 0;
  crank_accel = 0;
  idle_decel_persist = 0;
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 & 0xfeff;
  return;
}



//////// diag_act_check_abort @ 1325aa  size 20
// callers: 12c8a2

/* [med/b28] abort running actuator test if descriptor precondition bit0 clears */

void diag_act_check_abort(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd36;
  if (((uVar1 & 0x200) != 0) &&
     (uVar1 = diag_act_descriptor_ptr, (*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 1) == 0)) {
    diag_act_stop();
  }
  return;
}



//////// diag_act_runner @ 1325be  size 458
// callers: 138802

/* [med/b28] cyclic actuator-test state machine: toggle forced output per class/channel for on/off
   time and cycles */

void diag_act_runner(void)

{
  byte bVar1;
  undefined1 uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  char cVar6;
  
  uVar4 = DAT_00fd36;
  if ((uVar4 & 0x200) != 0) {
    cVar6 = diag_act_timer;
    diag_act_timer = cVar6 + -1;
    cVar6 = diag_act_timer;
    if ((((cVar6 == '\0') &&
         ((bVar1 = diag_act_cycles, bVar1 < 2 || (uVar4 = DAT_00fd38, (uVar4 & 0x200) == 0)))) ||
        (uVar4 = immo_status_word, (uVar4 & 0x8000) != 0)) ||
       (cVar6 = crank_cc15_capture_ready(), cVar6 != '\0')) {
      diag_act_stop();
    }
    else {
      uVar4 = DAT_00fd38;
      if ((uVar4 & 0x200) == 0) {
        uVar4 = DAT_00fd36;
        if ((uVar4 & 0x400) != 0) {
          sVar3 = diag_act_descriptor_ptr;
          bVar1 = diag_act_cycles;
          if (*(byte *)((uint3)(sVar3 + 3U & 0x3fff) + 0x108000) < bVar1) {
            diag_act_cycles = *(undefined1 *)((uint3)(sVar3 + 3U & 0x3fff) + 0x108000);
          }
          bVar1 = diag_act_class;
          if (bVar1 < 5) {
            sVar3 = diag_act_descriptor_ptr;
            diag_act_timer = *(undefined1 *)((uint3)(sVar3 + 1U & 0x3fff) + 0x108000);
            cVar6 = diag_act_cycles;
            diag_act_cycles = cVar6 << 1;
            uVar4 = DAT_00fd38;
            DAT_00fd38 = uVar4 | 0x800;
          }
          else {
            sVar3 = diag_act_descriptor_ptr;
            diag_act_timer = *(undefined1 *)((uint3)(sVar3 + 2U & 0x3fff) + 0x108000);
          }
          cVar6 = diag_act_class;
          if (cVar6 == '\x01') {
            diag_act_save_state();
            diag_act_force_on();
          }
          else if (cVar6 == '\x02') {
            diag_act_start_class2();
            diag_act_off_class2();
          }
          else if (cVar6 == '\x04') {
            diag_act_value = diag_act_value_a;
            uVar4 = DAT_00fd36;
            DAT_00fd36 = uVar4 | 0x800;
          }
          else if (cVar6 == '\b') {
            uVar2 = diag_act_channel;
            sVar3 = diag_act_descriptor_ptr;
            stub_ret_12ffd0(uVar2,(ushort)*(byte *)((uint3)(sVar3 + 1U & 0x3fff) + 0x108000) << 2);
          }
          else if (cVar6 == '\x10') {
            uVar2 = diag_act_channel;
            sVar3 = diag_act_descriptor_ptr;
            stub_ret_12ffdc(uVar2,(ushort)*(byte *)((uint3)(sVar3 + 1U & 0x3fff) + 0x108000) << 2);
          }
          uVar4 = DAT_00fd38;
          DAT_00fd38 = uVar4 | 0x200;
        }
      }
      else {
        cVar6 = diag_act_timer;
        if (cVar6 == '\0') {
          cVar6 = diag_act_cycles;
          diag_act_cycles = cVar6 + -1;
          bVar1 = diag_act_class;
          if (bVar1 < 5) {
            uVar4 = DAT_00fd38;
            uVar5 = DAT_00fd38;
            DAT_00fd38 = uVar5 & 0xf7ff | ((uVar4 & 0x800) >> 0xb ^ 1) << 0xb;
            if ((bool)((byte)((uVar4 & 0x800) >> 0xb) ^ 1)) {
              sVar3 = diag_act_descriptor_ptr;
              diag_act_timer = *(undefined1 *)((uint3)(sVar3 + 1U & 0x3fff) + 0x108000);
              cVar6 = diag_act_class;
              if (cVar6 == '\x01') {
                diag_act_force_on();
              }
              else if (cVar6 == '\x02') {
                diag_act_off_class2();
              }
              else if (cVar6 == '\x04') {
                diag_act_value = diag_act_value_a;
              }
            }
            else {
              sVar3 = diag_act_descriptor_ptr;
              diag_act_timer = *(undefined1 *)((uint3)(sVar3 + 2U & 0x3fff) + 0x108000);
              cVar6 = diag_act_class;
              if (cVar6 == '\x01') {
                diag_act_force_off();
              }
              else if (cVar6 == '\x02') {
                diag_act_on_class2();
              }
              else if (cVar6 == '\x04') {
                diag_act_value = diag_act_value_b;
              }
            }
          }
          else {
            sVar3 = diag_act_descriptor_ptr;
            diag_act_timer = *(undefined1 *)((uint3)(sVar3 + 2U & 0x3fff) + 0x108000);
            if (bVar1 == 8) {
              uVar2 = diag_act_channel;
              sVar3 = diag_act_descriptor_ptr;
              stub_ret_12ffd0(uVar2,(ushort)*(byte *)((uint3)(sVar3 + 1U & 0x3fff) + 0x108000) << 2)
              ;
            }
            else if (bVar1 == 0x10) {
              uVar2 = diag_act_channel;
              sVar3 = diag_act_descriptor_ptr;
              stub_ret_12ffdc(uVar2,(ushort)*(byte *)((uint3)(sVar3 + 1U & 0x3fff) + 0x108000) << 2)
              ;
            }
          }
        }
      }
    }
  }
  return;
}



//////// diag_act_stop @ 132788  size 86
// callers: 1325aa 1325be 1228b0 1328a6

/* [med/b28] stop/teardown actuator test and restore forced output per class */

void diag_act_stop(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd36;
  DAT_00fd36 = uVar3 & 0xfdff;
  diag_event_counter_bump(3);
  uVar3 = DAT_00fd38;
  if ((uVar3 & 0x200) != 0) {
    uVar3 = DAT_00fd38;
    DAT_00fd38 = uVar3 & 0xfdff;
    cVar1 = diag_act_class;
    if (cVar1 == '\x01') {
      diag_act_restore();
      return;
    }
    if (cVar1 == '\x02') {
      sVar2 = immo_comm_state;
      if (sVar2 < 2) {
        diag_act_restore_class2_a();
        return;
      }
      diag_act_restore_class2_b();
      return;
    }
    if (cVar1 == '\x04') {
      uVar3 = DAT_00fd36;
      DAT_00fd36 = uVar3 & 0xf7ff;
      return;
    }
    if (cVar1 == '\x10') {
      stub_ret_12ffe2();
      return;
    }
    if (cVar1 == '\b') {
      stub_ret_12ffd6();
    }
  }
  return;
}



//////// diag_act_get_active @ 1327de  size 8
// callers: 1228b0

/* [high/b28] return actuator-test-active flag FD36.9 in low byte */

ushort diag_act_get_active(void)

{
  ushort uVar1;
  ushort in_r4;
  
  uVar1 = DAT_00fd36;
  return in_r4 & 0xff00 | (uVar1 & 0x200) >> 9;
}



//////// diag_act_validate_descriptor @ 1327e6  size 78
// callers: 1238d0

/* [med/b28] validate/filter actuator descriptor by id, immo-option gated; returns flags byte or 0
    */

ushort diag_act_validate_descriptor(ushort param_1)

{
  char cVar1;
  undefined2 in_r4;
  ushort uVar2;
  
  cVar1 = *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0x108000);
  uVar2 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
  if (((cVar1 == '\x02') &&
      (uVar2 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) & 0x1f, uVar2 == 2)) &&
     (uVar2 = 0, (immo_option_byte & 0x80) == 0)) {
    return 0;
  }
  cVar1 = *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0x108000);
  uVar2 = CONCAT11((char)(uVar2 >> 8),cVar1);
  if (((cVar1 == '\v') &&
      (uVar2 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) & 0x1f, uVar2 == 1)) &&
     (uVar2 = 0, (immo_option_byte & 0x80) != 0)) {
    return 0;
  }
  return CONCAT11((char)(uVar2 >> 8),*(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000)) & 0xff80
  ;
}



//////// diag_act_start @ 132834  size 114
// callers: 1238d0

/* [med/b28] start actuator test (latch channel/class/descriptor, init timer/cycles); ret 1 ok/0
   reject/2 busy */

undefined2 diag_act_start(ushort param_1,char param_2)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  undefined2 uVar4;
  
  uVar2 = DAT_00fd36;
  if ((uVar2 & 0x200) == 0) {
    uVar2 = immo_status_word;
    if ((((uVar2 & 0x8000) == 0) && (cVar3 = crank_cc15_capture_ready(), cVar3 == '\0')) &&
       ((sVar1 = immo_comm_state, sVar1 < 2 ||
        ((*(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) & 0x3fff) +
                   0x108000) & 1) != 0)))) {
      uVar2 = DAT_00fd36;
      DAT_00fd36 = uVar2 | 0x200;
      diag_event_counter_bump(2);
      diag_act_descriptor_ptr = *(undefined2 *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      diag_act_channel = *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x108000);
      diag_act_class = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) & 0x1f;
      if (param_2 == '\0') {
        diag_act_cycles = 1;
      }
      else {
        diag_act_cycles = param_2;
      }
      diag_act_timer = 4;
      uVar4 = 1;
    }
    else {
      uVar4 = 0;
    }
  }
  else {
    uVar4 = 2;
  }
  return uVar4;
}



//////// diag_act_stop_byid @ 1328a6  size 30
// callers: 1238d0

/* [med/b28] stop actuator test if request id matches active descriptor */

undefined2 diag_act_stop_byid(short param_1)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = DAT_00fd36;
  if (((uVar2 & 0x200) == 0) ||
     (sVar1 = diag_act_descriptor_ptr,
     *(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) != sVar1)) {
    uVar3 = 3;
  }
  else {
    diag_act_stop(param_1);
    uVar3 = 1;
  }
  return uVar3;
}



//////// diag_act_query @ 1328c4  size 22
// callers: 1238d0

/* [med/b28] query actuator test status by id; ret 5 active / 4 not */

undefined2 diag_act_query(short param_1)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd36;
  if (((uVar2 & 0x200) == 0) ||
     (sVar1 = diag_act_descriptor_ptr,
     *(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) != sVar1)) {
    return 4;
  }
  return 5;
}



//////// diag_act_force_on @ 1328da  size 142
// callers: 1325be

/* [med/b28] force selected output (e16f 0..0x0B) to active level via driver image/ports */

void diag_act_force_on(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = diag_act_channel;
  switch(uVar1) {
  case 0:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 | 0x800;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 | 0x1000;
      return;
    }
    break;
  case 1:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 | 0x8000;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x4000) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 | 0x2000;
      return;
    }
    break;
  case 2:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 | 0x2000;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x1000) == 0) {
      uVar2 = DAT_00fdb0;
      DAT_00fdb0 = uVar2 | 8;
      return;
    }
    break;
  case 3:
    uVar2 = ign_coil_a_flags;
    ign_coil_a_flags = uVar2 | 2;
    uVar2 = ign_coil_a_flags;
    if ((uVar2 & 1) == 0) {
      uVar2 = DAT_00fdb0;
      DAT_00fdb0 = uVar2 | 2;
      return;
    }
    break;
  case 4:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 | 0x80;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 | 0x100;
      return;
    }
    break;
  case 5:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 | 2;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 1) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 | 0x4000;
      return;
    }
    break;
  case 6:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 | 0x80;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 | 0x400;
      return;
    }
    break;
  case 7:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 | 8;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 4) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 | 0x200;
      return;
    }
    break;
  case 8:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xfffd;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 1) == 0) {
      uVar2 = P8;
      P8 = uVar2 & 0xfffe;
      return;
    }
    break;
  case 9:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xfff7;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 4) == 0) {
      uVar2 = P8;
      P8 = uVar2 & 0xffdf;
      return;
    }
    break;
  case 10:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 | 0x8000;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x4000) == 0) {
      uVar2 = DAT_00fdb0;
      DAT_00fdb0 = uVar2 | 4;
      return;
    }
    break;
  case 0xb:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xffdf;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = P7;
      P7 = uVar2 & 0xfff7;
    }
  }
  return;
}



//////// diag_act_force_off @ 132968  size 142
// callers: 1325be

/* [med/b28] drive selected output to inactive level (off half-cycle) */

void diag_act_force_off(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = diag_act_channel;
  switch(uVar1) {
  case 0:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xf7ff;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 & 0xefff;
      return;
    }
    break;
  case 1:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0x7fff;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x4000) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 & 0xdfff;
      return;
    }
    break;
  case 2:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xdfff;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x1000) == 0) {
      uVar2 = DAT_00fdb0;
      DAT_00fdb0 = uVar2 & 0xfff7;
      return;
    }
    break;
  case 3:
    uVar2 = ign_coil_a_flags;
    ign_coil_a_flags = uVar2 & 0xfffd;
    uVar2 = ign_coil_a_flags;
    if ((uVar2 & 1) == 0) {
      uVar2 = DAT_00fdb0;
      DAT_00fdb0 = uVar2 & 0xfffd;
      return;
    }
    break;
  case 4:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xff7f;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 & 0xfeff;
      return;
    }
    break;
  case 5:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xfffd;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 1) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 & 0xbfff;
      return;
    }
    break;
  case 6:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xff7f;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x40) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 & 0xfbff;
      return;
    }
    break;
  case 7:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xfff7;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 4) == 0) {
      uVar2 = out_driver_image;
      out_driver_image = uVar2 & 0xfdff;
      return;
    }
    break;
  case 8:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 | 2;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 1) == 0) {
      uVar2 = P8;
      P8 = uVar2 | 1;
      return;
    }
    break;
  case 9:
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 | 8;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 4) == 0) {
      uVar2 = P8;
      P8 = uVar2 | 0x20;
      return;
    }
    break;
  case 10:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0x7fff;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x4000) == 0) {
      uVar2 = DAT_00fdb0;
      DAT_00fdb0 = uVar2 & 0xfffb;
      return;
    }
    break;
  case 0xb:
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 | 0x20;
    uVar2 = out_diag_state_a;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = P7;
      P7 = uVar2 | 8;
    }
  }
  return;
}



//////// diag_act_save_state @ 1329f6  size 130
// callers: 1325be

/* [med/b28] capture pre-test output level and mark channel under-test in FD36/FD38 */

void diag_act_save_state(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = diag_act_channel;
  switch(uVar1) {
  case 0:
    uVar3 = DAT_00fd38;
    uVar4 = out_driver_image;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 0x1000) >> 0xc) << 10;
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 | 0x1000;
    return;
  case 1:
    uVar3 = DAT_00fd38;
    uVar4 = out_driver_image;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 0x2000) >> 0xd) << 10;
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 | 0x2000;
    return;
  case 2:
    uVar3 = DAT_00fd38;
    uVar4 = DAT_00fdb0;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 8) >> 3) << 10;
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 | 0x4000;
    return;
  case 3:
    uVar3 = DAT_00fd38;
    uVar4 = DAT_00fdb0;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 2) >> 1) << 10;
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 | 0x8000;
    return;
  case 4:
    uVar3 = DAT_00fd38;
    uVar4 = out_driver_image;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 0x100) >> 8) << 10;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 1;
    return;
  case 5:
    uVar3 = DAT_00fd38;
    uVar4 = out_driver_image;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 0x4000) >> 0xe) << 10;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 2;
    return;
  case 6:
    uVar3 = DAT_00fd38;
    uVar4 = out_driver_image;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | uVar4 & 0x400;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 4;
    return;
  case 7:
    uVar3 = DAT_00fd38;
    uVar4 = out_driver_image;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 0x200) >> 9) << 10;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 8;
    return;
  case 8:
    uVar3 = PSW;
    uVar4 = P8;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | (uVar4 & 1 ^ 1) << 6;
    uVar3 = DAT_00fd38;
    uVar4 = PSW;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 0x40) >> 6) << 10;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 0x10;
    return;
  case 9:
    uVar3 = PSW;
    uVar4 = P8;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar4 & 0x20) >> 5 ^ 1) << 6;
    uVar3 = DAT_00fd38;
    uVar4 = PSW;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 0x40) >> 6) << 10;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 0x20;
    return;
  case 10:
    uVar3 = DAT_00fd38;
    uVar4 = DAT_00fdb0;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 4) >> 2) << 10;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 0x40;
    return;
  case 0xb:
    uVar3 = PSW;
    uVar4 = P7;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar3 = DAT_00fd38;
    uVar4 = PSW;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfbff | ((uVar4 & 0x40) >> 6) << 10;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 0x80;
  }
  return;
}



//////// diag_act_restore @ 132a78  size 336
// callers: 132788

/* [med/b28] restore class-1 output to saved pre-test level, clear under-test bit */

void diag_act_restore(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = diag_act_channel;
  switch(uVar1) {
  case 0:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 & 0xf7ff;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 0x400) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 & 0xefff;
      }
    }
    else {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 | 0x800;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 0x400) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 | 0x1000;
      }
    }
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 & 0xefff;
    return;
  case 1:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 & 0x7fff;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 0x4000) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 & 0xdfff;
      }
    }
    else {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 | 0x8000;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 0x4000) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 | 0x2000;
      }
    }
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 & 0xdfff;
    return;
  case 2:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 & 0xdfff;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 0x1000) == 0) {
        uVar2 = DAT_00fdb0;
        DAT_00fdb0 = uVar2 & 0xfff7;
      }
    }
    else {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 | 0x2000;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 0x1000) == 0) {
        uVar2 = DAT_00fdb0;
        DAT_00fdb0 = uVar2 | 8;
      }
    }
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 & 0xbfff;
    return;
  case 3:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = ign_coil_a_flags;
      ign_coil_a_flags = uVar2 & 0xfffd;
      uVar2 = ign_coil_a_flags;
      if ((uVar2 & 1) == 0) {
        uVar2 = DAT_00fdb0;
        DAT_00fdb0 = uVar2 & 0xfffd;
      }
    }
    else {
      uVar2 = ign_coil_a_flags;
      ign_coil_a_flags = uVar2 | 2;
      uVar2 = ign_coil_a_flags;
      if ((uVar2 & 1) == 0) {
        uVar2 = DAT_00fdb0;
        DAT_00fdb0 = uVar2 | 2;
      }
    }
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 & 0x7fff;
    return;
  case 4:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 & 0xff7f;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 0x40) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 & 0xfeff;
      }
    }
    else {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 | 0x80;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 0x40) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 | 0x100;
      }
    }
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfffe;
    return;
  case 5:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 & 0xfffd;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 1) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 & 0xbfff;
      }
    }
    else {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 | 2;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 1) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 | 0x4000;
      }
    }
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfffd;
    return;
  case 6:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 & 0xff7f;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 0x40) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 & 0xfbff;
      }
    }
    else {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 | 0x80;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 0x40) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 | 0x400;
      }
    }
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfffb;
    return;
  case 7:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 & 0xfff7;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 4) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 & 0xfdff;
      }
    }
    else {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 | 8;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 4) == 0) {
        uVar2 = out_driver_image;
        out_driver_image = uVar2 | 0x200;
      }
    }
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfff7;
    return;
  case 8:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 | 2;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 1) == 0) {
        uVar2 = P8;
        P8 = uVar2 | 1;
      }
    }
    else {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 & 0xfffd;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 1) == 0) {
        uVar2 = P8;
        P8 = uVar2 & 0xfffe;
      }
    }
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xffef;
    return;
  case 9:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 | 8;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 4) == 0) {
        uVar2 = P8;
        P8 = uVar2 | 0x20;
      }
    }
    else {
      uVar2 = out_diag_state_b;
      out_diag_state_b = uVar2 & 0xfff7;
      uVar2 = out_diag_state_b;
      if ((uVar2 & 4) == 0) {
        uVar2 = P8;
        P8 = uVar2 & 0xffdf;
      }
    }
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xffdf;
    return;
  case 10:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 & 0x7fff;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 0x4000) == 0) {
        uVar2 = DAT_00fdb0;
        DAT_00fdb0 = uVar2 & 0xfffb;
      }
    }
    else {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 | 0x8000;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 0x4000) == 0) {
        uVar2 = DAT_00fdb0;
        DAT_00fdb0 = uVar2 | 4;
      }
    }
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xffbf;
    return;
  case 0xb:
    uVar2 = DAT_00fd38;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 | 0x20;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 0x10) == 0) {
        uVar2 = P7;
        P7 = uVar2 | 8;
      }
    }
    else {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 & 0xffdf;
      uVar2 = out_diag_state_a;
      if ((uVar2 & 0x10) == 0) {
        uVar2 = P7;
        P7 = uVar2 & 0xfff7;
      }
    }
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xff7f;
  }
  return;
}



//////// diag_act_off_class2 @ 132bc8  size 18
// callers: 1325be

/* [high/b28] class-2 output off: FDB0.0 / P7.0 clear */

void diag_act_off_class2(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = diag_act_channel;
  if (cVar1 == '\0') {
    uVar2 = DAT_00fdb0;
    DAT_00fdb0 = uVar2 & 0xfffe;
  }
  else if (cVar1 == '\x01') {
    uVar2 = P7;
    P7 = uVar2 & 0xfffe;
    return;
  }
  return;
}



//////// diag_act_on_class2 @ 132bda  size 18
// callers: 1325be

/* [high/b28] class-2 output on: FDB0.0 / P7.0 set */

void diag_act_on_class2(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = diag_act_channel;
  if (cVar1 == '\0') {
    uVar2 = DAT_00fdb0;
    DAT_00fdb0 = uVar2 | 1;
  }
  else if (cVar1 == '\x01') {
    uVar2 = P7;
    P7 = uVar2 | 1;
    return;
  }
  return;
}



//////// diag_act_start_class2 @ 132bec  size 106
// callers: 1325be

/* [med/b28] start class-2 actuator; channel 2 reconfigures PWM3 on P7.3 from cal */

void diag_act_start_class2(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  cVar1 = diag_act_channel;
  if (cVar1 == '\0') {
    return;
  }
  if (cVar1 == '\x01') {
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0xeefe;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 & 0xffee;
    uVar2 = P7;
    P7 = uVar2 | 1;
    return;
  }
  if (cVar1 == '\x02') {
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0x77f7;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 & 0xff77;
    uVar2 = P7;
    P7 = uVar2 & 0xfff7;
    uVar2 = P7;
    P7 = uVar2 & 0xfff7;
    uVar2 = ODP7;
    ODP7 = uVar2 & 0xfff7;
    uVar2 = DP7;
    DP7 = uVar2 | 8;
    PW3 = 0;
    PT3 = 0;
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 | 0x88;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 | 8;
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 | 0x100;
    uVar3 = lib_add_u16_sat(diag_act_pwm_period_cal,diag_act_pwm_duty_cal);
    diag_act_pwm_period = uVar3;
    diag_act_pwm_duty = diag_act_pwm_duty_cal;
    out_pwm3_gauge_drive();
  }
  return;
}



//////// diag_act_restore_class2_a @ 132c56  size 84
// callers: 132788

/* [med/b28] restore class-2 PWM output (immo_comm_state<2 variant) */

void diag_act_restore_class2_a(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = diag_act_channel;
  if (cVar1 == '\0') {
    return;
  }
  if (cVar1 == '\x01') {
    uVar2 = P7;
    P7 = uVar2 | 1;
    uVar2 = ODP7;
    ODP7 = uVar2 & 0xfffe;
    uVar2 = DP7;
    DP7 = uVar2 | 1;
    PW0 = 0xffff;
    PT0 = 0;
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 | 0x11;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 | 1;
    return;
  }
  if (cVar1 == '\x02') {
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfeff;
    uVar2 = P7;
    P7 = uVar2 & 0xfff7;
    uVar2 = ODP7;
    ODP7 = uVar2 & 0xfff7;
    uVar2 = DP7;
    DP7 = uVar2 | 8;
    PW3 = 0;
    PT3 = 0;
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 | 0x88;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 | 8;
  }
  return;
}



//////// diag_act_restore_class2_b @ 132caa  size 78
// callers: 132788

/* [med/b28] restore class-2 PWM output (immo_comm_state>=2 variant) */

void diag_act_restore_class2_b(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = diag_act_channel;
  if (cVar1 == '\0') {
    return;
  }
  if (cVar1 == '\x01') {
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0xeefe;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 & 0xffee;
    uVar2 = P7;
    P7 = uVar2 | 1;
    return;
  }
  if (cVar1 == '\x02') {
    uVar2 = DAT_00fd38;
    DAT_00fd38 = uVar2 & 0xfeff;
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0x77f7;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 & 0xff77;
    uVar2 = P7;
    P7 = uVar2 & 0xfff7;
    uVar2 = P7;
    P7 = uVar2 & 0xfff7;
    uVar2 = ODP7;
    ODP7 = uVar2 & 0xfff7;
    uVar2 = DP7;
    DP7 = uVar2 | 8;
    PW3 = 0;
    PT3 = 0;
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 | 0x88;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 | 8;
  }
  return;
}



//////// dtc_clear_heal_timer @ 132cf8  size 6
// callers: 12c90c

/* [high/b28] e017 = 0 (clear fault-heal delay timer) */

void dtc_clear_heal_timer(void)

{
  dtc_heal_timer = 0;
  return;
}



//////// dtc_monitor_init_entry @ 132cfe  size 6
// callers: 12c7c0

/* [high/b28] wrapper: init fault-monitor framework via 0x1332f4 */

void dtc_monitor_init_entry(void)

{
  dtc_monitor_init();
  return;
}



//////// dtc_clear_fd74_bit3 @ 132d04  size 4
// callers: 12c8a2

/* [med/b28] clear FD74 bit3 monitor latch */

void dtc_clear_fd74_bit3(void)

{
  ushort uVar1;
  
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xfff7;
  return;
}



//////// dtc_sensor_monitor_task @ 132d08  size 950
// callers: 138802

/* [med/b28] generic 4-slot sensor/rationality fault monitor: enable cond, build fault bytes,
   confirm/heal */

void dtc_sensor_monitor_task(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined1 uVar8;
  
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xffdf;
  uVar1 = flags_fd16;
  if ((uVar1 & 8) != 0) {
    uVar1 = diag_flags_fd74;
    diag_flags_fd74 = uVar1 | 8;
  }
  uVar1 = eep_flags_fd48;
  if ((((uVar1 & 0x1000) != 0) && (uVar1 = eep_flags_fd48, (uVar1 & 0x2000) != 0)) &&
     (uVar1 = fuel_enrich_flags, (uVar1 & 0x40) != 0)) {
    uVar1 = DAT_00fd3a;
    if ((uVar1 & 0x800) == 0) {
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 | 0x800;
      uVar1 = diag_status_word1;
      if ((((uVar1 & 0x1000) == 0) && (bVar4 = sens_coolant, dtc_enable_coolant_hi < bVar4)) &&
         ((bVar4 = sens_iat, dtc_enable_iat_hi < bVar4 &&
          (bVar4 = load_baro_inv, bVar4 < dtc_enable_baro_lo)))) {
        uVar1 = DAT_00fd3a;
        DAT_00fd3a = uVar1 | 0x200;
      }
      else {
        uVar1 = DAT_00fd3a;
        DAT_00fd3a = uVar1 | 0x400;
      }
    }
    else {
      uVar1 = fuel_cut_flags;
      if (((uVar1 & 0x2000) != 0) && (uVar1 = DAT_00fd3a, (uVar1 & 0x400) == 0)) {
        uVar1 = diag_status_word1;
        if (((uVar1 & 0x1000) == 0) &&
           (((bVar4 = sens_coolant, dtc_enable_coolant_hi <= bVar4 &&
             (bVar4 = sens_iat, dtc_enable_iat_hi <= bVar4)) &&
            (bVar4 = load_baro_inv, bVar4 <= dtc_enable_baro_lo)))) {
          uVar1 = DAT_00fd3a;
          DAT_00fd3a = uVar1 | 0x200;
        }
        else {
          uVar1 = DAT_00fd3a;
          if ((uVar1 & 0x200) != 0) {
            uVar1 = DAT_00fd3a;
            DAT_00fd3a = uVar1 | 0x20;
          }
          uVar1 = DAT_00fd3a;
          DAT_00fd3a = uVar1 & 0xfdff;
        }
      }
    }
  }
  bVar4 = sens_coolant;
  if ((bVar4 < dtc_disable_coolant_lo) && (bVar4 = sens_iat, bVar4 < dtc_disable_iat_lo)) {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 0x100;
  }
  else {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xfeff;
  }
  uVar1 = fuel_cut_flags;
  if (((uVar1 & 0x4000) == 0) &&
     ((uVar1 = DAT_00fd3a, (uVar1 & 0x40) != 0 || (uVar1 = DAT_00fd3a, (uVar1 & 0x80) != 0)))) {
    dtc_reload_debounce();
  }
  uVar1 = DAT_00fd3a;
  if ((((uVar1 & 0x200) == 0) || (uVar1 = DAT_00fd3a, (uVar1 & 0x100) == 0)) ||
     (uVar1 = DAT_00fd3a, (uVar1 & 0x40) != 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  uVar2 = diag_flags_fd74;
  if (((uVar2 & 8) == 0) || (uVar2 = DAT_00fd3a, (uVar2 & 0x80) != 0)) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
  }
  else {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
  }
  uVar2 = PSW;
  uVar2 = (uVar2 & 0x40) >> 6;
  if ((uVar1 != 0) || (uVar2 != 0)) {
    if ((diag_obd_feature_word & 8) == 0) {
      uVar5 = PSW;
      uVar6 = PSW;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar5 = diag_flags_fd74;
      uVar7 = PSW;
      uVar6 = diag_flags_fd74;
      diag_flags_fd74 = uVar6 & 0xff7f | ((uVar7 & 0x40) >> 6) << 7;
      uVar5 = PSW;
      uVar6 = PSW;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar5 = diag_flags_fd74;
      uVar7 = PSW;
      uVar6 = diag_flags_fd74;
      diag_flags_fd74 = uVar6 & 0xffbf | uVar7 & 0x40;
      uVar5 = PSW;
      uVar6 = PSW;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar5 = diag_flags_fd74;
      uVar7 = PSW;
      uVar6 = diag_flags_fd74;
      diag_flags_fd74 = uVar6 & 0xffdf | ((uVar7 & 0x40) >> 6) << 5;
      uVar5 = PSW;
      uVar6 = PSW;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar5 = diag_flags_fd74;
      uVar7 = PSW;
      uVar6 = diag_flags_fd74;
      diag_flags_fd74 = uVar6 & 0xffef | ((uVar7 & 0x40) >> 6) << 4;
    }
    else {
      uVar5 = PSW;
      uVar6 = PSW;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar5 = diag_flags_fd74;
      uVar7 = PSW;
      uVar6 = diag_flags_fd74;
      diag_flags_fd74 = uVar6 & 0xff7f | ((uVar7 & 0x40) >> 6) << 7;
      uVar5 = PSW;
      uVar6 = PSW;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar5 = diag_flags_fd74;
      uVar7 = PSW;
      uVar6 = diag_flags_fd74;
      diag_flags_fd74 = uVar6 & 0xffbf | uVar7 & 0x40;
      uVar5 = PSW;
      uVar6 = PSW;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar5 = diag_flags_fd74;
      uVar7 = PSW;
      uVar6 = diag_flags_fd74;
      diag_flags_fd74 = uVar6 & 0xffdf | ((uVar7 & 0x40) >> 6) << 5;
      uVar5 = PSW;
      uVar6 = PSW;
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
      uVar5 = diag_flags_fd74;
      uVar7 = PSW;
      uVar6 = diag_flags_fd74;
      diag_flags_fd74 = uVar6 & 0xffef | ((uVar7 & 0x40) >> 6) << 4;
    }
    uVar5 = PSW;
    uVar6 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
    uVar5 = diag_flags_fd74;
    uVar7 = PSW;
    uVar6 = diag_flags_fd74;
    diag_flags_fd74 = uVar6 & 0xfffd | ((uVar7 & 0x40) >> 6) << 1;
    uVar5 = PSW;
    uVar6 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
    uVar5 = diag_flags_fd74;
    uVar7 = PSW;
    uVar6 = diag_flags_fd74;
    diag_flags_fd74 = uVar6 & 0xfffe | (uVar7 & 0x40) >> 6;
    dtc_reload_debounce();
    if (uVar1 != 0) {
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 | 0x40;
    }
    if (uVar2 != 0) {
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 | 0x80;
    }
  }
  uVar1 = DAT_00fd3a;
  if ((((uVar1 & 0x200) == 0) || (uVar1 = DAT_00fd3a, (uVar1 & 0x100) == 0)) &&
     (uVar1 = diag_flags_fd74, (uVar1 & 8) == 0)) {
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 & 0x7fff;
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 & 0xdfff;
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 & 0xbfff;
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 & 0xefff;
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xfffd;
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xfffe;
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xfffb;
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xfff7;
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xffef;
  }
  else {
    dtc_mon_prio_0 = dtc_mon_prio_cal_0;
    dtc_mon_prio_1 = dtc_mon_prio_cal_1;
    dtc_mon_prio_2 = dtc_mon_prio_cal_2;
    dtc_mon_prio_3 = dtc_mon_prio_cal_3;
    uVar1 = DAT_00fd76;
    uVar2 = DAT_00fd76;
    uVar6 = DAT_00fd76;
    uVar7 = DAT_00fd76;
    dtc_fault_pending =
         (byte)((uVar2 & 0x10) >> 4) | (byte)(((uVar1 & 0x80) >> 7) << 1) |
         (byte)(((uVar6 & 0x20) >> 5) << 2) | (byte)(((uVar7 & 0x40) >> 6) << 3);
    uVar1 = DAT_00fd38;
    uVar5 = DAT_00fd38;
    uVar2 = DAT_00fd38;
    uVar6 = DAT_00fd38;
    dtc_fault_confirmed =
         (byte)((ushort)uVar5 >> 0xf) | (byte)(((uVar1 & 0x2000) >> 0xd) << 1) |
         (byte)(((uVar2 & 0x4000) >> 0xe) << 2) | (byte)(((uVar6 & 0x1000) >> 0xc) << 3);
    uVar2 = dtc_control_word;
    uVar5 = DAT_00fd76;
    uVar1 = DAT_00fd3a;
    uVar6 = DAT_00fd76;
    dtc_fault_aux =
         ((byte)((ushort)uVar5 >> 8) & 0x10) >> 4 | (byte)(((uVar2 & 0x800) >> 0xb) << 1) |
         (byte)(((uVar1 & 0x1000) >> 0xc) << 2) | (byte)(((uVar6 & 0x4000) >> 0xe) << 3);
    uVar1 = diag_flags_fd74;
    uVar2 = diag_flags_fd74;
    uVar6 = diag_flags_fd74;
    uVar7 = diag_flags_fd74;
    dtc_mil_bits = (byte)((uVar2 & 0x10) >> 4) | (byte)(((uVar1 & 0x80) >> 7) << 1) |
                   (byte)(((uVar6 & 0x20) >> 5) << 2) | (byte)(((uVar7 & 0x40) >> 6) << 3);
    dtc_obd_bits = (diag_obd_feature_word & 0x10) != 0 | ((diag_obd_feature_word & 0x80) != 0) << 1
                   | ((diag_obd_feature_word & 0x20) != 0) << 2 |
                   ((diag_obd_feature_word & 0x40) != 0) << 3;
    cVar3 = dtc_fault_confirmed;
    if (cVar3 == '\0') {
      cVar3 = dtc_fault_pending;
      if ((cVar3 == '\0') || (cVar3 = dtc_heal_timer, cVar3 != '\0')) {
        uVar1 = DAT_00fd3a;
        DAT_00fd3a = uVar1 & 0xfffb;
        uVar1 = DAT_00fd3a;
        DAT_00fd3a = uVar1 & 0xfff7;
        uVar1 = DAT_00fd3a;
        DAT_00fd3a = uVar1 & 0xffef;
      }
      else {
        uVar8 = dtc_find_highest_prio();
        dtc_confirm_fault(uVar8);
      }
    }
    else {
      uVar8 = dtc_fault_confirmed;
      uVar8 = dtc_find_first_confirmed(uVar8);
      dtc_clear_fault(uVar8);
    }
    uVar8 = dtc_mon_mask_0;
    uVar8 = dtc_fault_confirmed;
    uVar5 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd38;
    uVar2 = PSW;
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 & 0x7fff | ((uVar2 & 0x40) >> 6) << 0xf;
    uVar8 = dtc_mon_mask_0;
    uVar8 = dtc_mil_bits;
    uVar5 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = diag_flags_fd74;
    uVar2 = PSW;
    uVar1 = diag_flags_fd74;
    diag_flags_fd74 = uVar1 & 0xffef | ((uVar2 & 0x40) >> 6) << 4;
    uVar8 = dtc_mon_mask_1;
    uVar8 = dtc_fault_confirmed;
    uVar5 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd38;
    uVar2 = PSW;
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 & 0xdfff | ((uVar2 & 0x40) >> 6) << 0xd;
    uVar8 = dtc_mon_mask_1;
    uVar8 = dtc_mil_bits;
    uVar5 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = diag_flags_fd74;
    uVar2 = PSW;
    uVar1 = diag_flags_fd74;
    diag_flags_fd74 = uVar1 & 0xff7f | ((uVar2 & 0x40) >> 6) << 7;
    uVar8 = dtc_mon_mask_2;
    uVar8 = dtc_fault_confirmed;
    uVar5 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd38;
    uVar2 = PSW;
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 & 0xbfff | ((uVar2 & 0x40) >> 6) << 0xe;
    uVar8 = dtc_mon_mask_2;
    uVar8 = dtc_mil_bits;
    uVar5 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = diag_flags_fd74;
    uVar2 = PSW;
    uVar1 = diag_flags_fd74;
    diag_flags_fd74 = uVar1 & 0xffdf | ((uVar2 & 0x40) >> 6) << 5;
    uVar8 = dtc_mon_mask_3;
    uVar8 = dtc_fault_confirmed;
    uVar5 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd38;
    uVar2 = PSW;
    uVar1 = DAT_00fd38;
    DAT_00fd38 = uVar1 & 0xefff | ((uVar2 & 0x40) >> 6) << 0xc;
    uVar8 = dtc_mon_mask_3;
    uVar8 = dtc_mil_bits;
    uVar5 = PSW;
    uVar1 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar5 = diag_flags_fd74;
    uVar2 = PSW;
    uVar1 = diag_flags_fd74;
    diag_flags_fd74 = uVar1 & 0xffbf | uVar2 & 0x40;
    uVar1 = DAT_00fd76;
    if ((uVar1 & 2) == 0) {
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 & 0xfffe;
    }
    else {
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 | 1;
    }
    uVar1 = DAT_00fd76;
    if ((uVar1 & 1) == 0) {
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 & 0xfffd;
    }
    else {
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 | 2;
    }
  }
  return;
}



//////// dtc_decrement_debounce @ 1330be  size 90
// callers: 138a42

/* [med/b28] decrement 6 monitor debounce counters (floor 0) while FD20.0x4000 set */

void dtc_decrement_debounce(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = fuel_cut_flags;
  if ((uVar1 & 0x4000) != 0) {
    uVar2 = dtc_debounce_0;
    uVar2 = lib_sub_u16_floor0(uVar2,1);
    dtc_debounce_0 = uVar2;
    uVar2 = dtc_debounce_1;
    uVar2 = lib_sub_u16_floor0(uVar2,1);
    dtc_debounce_1 = uVar2;
    uVar2 = dtc_debounce_2;
    uVar2 = lib_sub_u16_floor0(uVar2,1);
    dtc_debounce_2 = uVar2;
    uVar2 = dtc_debounce_3;
    uVar2 = lib_sub_u16_floor0(uVar2,1);
    dtc_debounce_3 = uVar2;
    uVar2 = dtc_debounce_4;
    uVar2 = lib_sub_u16_floor0(uVar2,1);
    dtc_debounce_4 = uVar2;
    uVar2 = dtc_debounce_5;
    uVar2 = lib_sub_u16_floor0(uVar2,1);
    dtc_debounce_5 = uVar2;
  }
  return;
}



//////// dtc_find_highest_prio @ 133118  size 58
// callers: 132d08

/* [med/b28] return pending monitor slot with highest priority byte */

uint dtc_find_highest_prio(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  ushort unaff_r6;
  ushort uVar5;
  byte bVar6;
  ushort uVar7;
  
  bVar6 = 0;
  uVar7 = 0;
  uVar5 = unaff_r6 & 0xff00;
  do {
    uVar3 = uVar5 & 0xff;
    bVar4 = dtc_fault_pending;
    if (((bVar4 & (&dtc_mon_mask_0)[uVar3]) != 0) &&
       (uVar2 = (uVar5 & 0xff) + 0xe172, bVar6 <= *(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000))) {
      bVar6 = *(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000);
      uVar7 = uVar5;
    }
    bVar1 = (char)uVar5 + 1;
    uVar5 = CONCAT11((char)(uVar5 >> 8),bVar1);
  } while (bVar1 < 4);
  return (uint)CONCAT12(bVar4 & (&dtc_mon_mask_0)[uVar3],uVar7);
}



//////// dtc_confirm_fault @ 133152  size 160
// callers: 132d08

/* [med/b28] confirm fault for slot: set bit in e17c, update FD3A, ret store-flag */

byte dtc_confirm_fault(ushort param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  char cVar6;
  char cVar7;
  
  uVar1 = immo_notauth_lamp_flag;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 0x80) >> 7 ^ 1) << 6;
  uVar3 = PSW;
  uVar1 = immo_notauth_lamp_flag;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar1 & 0x80) >> 7 ^ 1) << 6;
  uVar5 = PSW;
  uVar1 = immo_notauth_lamp_flag;
  if (((uVar1 & 0x100) == 0) && (uVar1 = immo_notauth_lamp_flag, (uVar1 & 0x80) == 0)) {
    cVar6 = '\x01';
  }
  else {
    cVar6 = '\0';
  }
  uVar1 = immo_notauth_lamp_flag;
  if (((uVar1 & 0x100) == 0) && (uVar1 = immo_notauth_lamp_flag, (uVar1 & 0x80) == 0)) {
    cVar7 = '\x01';
  }
  else {
    cVar7 = '\0';
  }
  uVar1 = (param_1 & 0xff) + 0xe176;
  bVar2 = dtc_fault_confirmed;
  dtc_fault_confirmed = bVar2 | *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000);
  bVar2 = dtc_fault_confirmed;
  dtc_fault_confirmed =
       bVar2 & ((byte)((uVar3 & 0x40) >> 6) | (byte)(((uVar5 & 0x40) >> 6) << 1) |
               cVar6 << 2 | cVar7 << 3);
  bVar2 = dtc_fault_pending;
  if ((bVar2 & *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 0xc) == 0) {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
  }
  else {
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf;
  }
  uVar5 = PSW;
  uVar3 = DAT_00fd3a;
  DAT_00fd3a = uVar3 & 0xfffb | ((uVar5 & 0x40) >> 6 ^ 1) << 2;
  bVar2 = dtc_fault_pending;
  bVar2 = bVar2 & *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000);
  if ((bVar2 & 2) == 0) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar4 = DAT_00fd3a;
  uVar3 = PSW;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xffef | ((uVar3 & 0x40) >> 6 ^ 1) << 4;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 | 8;
  return bVar2 & 2;
}



//////// dtc_clear_fault @ 1331f2  size 108
// callers: 132d08

/* [med/b28] clear/heal slot when no pending bits; optional NVM store and heal-timer reload */

ushort dtc_clear_fault(ushort param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar1 = (param_1 & 0xff) + 0xe176;
  bVar2 = dtc_fault_pending;
  uVar3 = (ushort)(bVar2 & *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000));
  if (uVar3 == 0) {
    dtc_fault_confirmed = 0;
    uVar3 = DAT_00fd3a;
    DAT_00fd3a = uVar3 & 0xfffb;
    uVar3 = DAT_00fd3a;
    DAT_00fd3a = uVar3 & 0xfff7;
    uVar3 = DAT_00fd3a;
    DAT_00fd3a = uVar3 & 0xffef;
    bVar2 = dtc_fault_aux;
    if ((bVar2 & *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000)) == 0) {
      uVar3 = 0;
    }
    else {
      bVar2 = dtc_obd_bits;
      uVar3 = (ushort)(bVar2 & *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000));
      if ((uVar3 == 0) || ((diag_obd_feature_word & 8) == 0)) {
        bVar2 = dtc_mil_bits;
        dtc_mil_bits = bVar2 & ~*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000);
      }
      else {
        uVar3 = os_far_call();
      }
      dtc_heal_timer = dtc_heal_timer_reload;
    }
  }
  return uVar3;
}



//////// dtc_find_first_confirmed @ 13325e  size 34
// callers: 132d08

/* [med/b28] return first slot set in confirmed-bits value plus its mask */

undefined4 dtc_find_first_confirmed(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = 0;
  do {
    uVar4 = uVar3;
    uVar2 = param_1 & 0xff & (ushort)(byte)(&dtc_mon_mask_0)[uVar4];
    if (uVar2 != 0) break;
    bVar1 = (char)uVar4 + 1;
    uVar4 = (ushort)(byte)(&dtc_mon_mask_0)[uVar4];
    uVar3 = (ushort)bVar1;
  } while (bVar1 < 4);
  return CONCAT22(uVar2,uVar4);
}



//////// dtc_reload_debounce @ 133280  size 116
// callers: 132d08

/* [med/b28] reload debounce counters from cal per FD74 result bits (hot/cold variant) */

void dtc_reload_debounce(void)

{
  ushort uVar1;
  
  uVar1 = diag_flags_fd74;
  if ((uVar1 & 0x80) != 0) {
    uVar1 = diag_flags_fd74;
    if ((uVar1 & 8) == 0) {
      dtc_debounce_0 = dtc_debounce0_reload_cold;
    }
    else {
      dtc_debounce_0 = dtc_debounce0_reload_hot;
    }
  }
  uVar1 = diag_flags_fd74;
  if ((uVar1 & 0x20) != 0) {
    uVar1 = diag_flags_fd74;
    if ((uVar1 & 8) == 0) {
      dtc_debounce_1 = dtc_debounce1_reload_cold;
    }
    else {
      dtc_debounce_1 = dtc_debounce1_reload_hot;
    }
  }
  uVar1 = diag_flags_fd74;
  if ((uVar1 & 0x40) != 0) {
    dtc_debounce_2 = dtc_debounce2_reload;
  }
  uVar1 = diag_flags_fd74;
  if ((uVar1 & 0x10) != 0) {
    dtc_debounce_3 = dtc_debounce3_reload;
  }
  uVar1 = diag_flags_fd74;
  if ((uVar1 & 2) != 0) {
    uVar1 = diag_flags_fd74;
    if ((uVar1 & 8) == 0) {
      dtc_debounce_4 = dtc_debounce4_reload_cold;
    }
    else {
      dtc_debounce_4 = dtc_debounce4_reload_hot;
    }
  }
  uVar1 = diag_flags_fd74;
  if ((uVar1 & 1) != 0) {
    dtc_debounce_5 = dtc_debounce5_reload;
  }
  return;
}



//////// dtc_monitor_init @ 1332f4  size 178
// callers: 132cfe

/* [high/b28] init fault framework: clear flags, seed slot masks 1/2/4/8, load 4 monitor reset
   far-ptrs into e464..e472 */

void dtc_monitor_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xffbf;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xff7f;
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xefff;
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfffe;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfffd;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xff7f;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xffbf;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xffdf;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xffef;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xfffd;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfffb;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfff7;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xffef;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfdff;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfeff;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfbff;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xf7ff;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xfff7;
  dtc_debounce_0 = 0;
  dtc_debounce_1 = 0;
  dtc_debounce_2 = 0;
  dtc_debounce_3 = 0;
  dtc_debounce_4 = 0;
  dtc_debounce_5 = 0;
  dtc_fault_pending = 0;
  dtc_fault_confirmed = 0;
  dtc_fault_aux = 0;
  dtc_mil_bits = 0;
  dtc_obd_bits = 0;
  dtc_mon_mask_0 = 1;
  dtc_mon_mask_1 = 2;
  dtc_mon_mask_2 = 4;
  dtc_mon_mask_3 = 8;
  dtc_mon_reset_vec_0 = 0x5170;
  DAT_00e466 = 0x13;
  dtc_mon_reset_vec_1 = 0x5948;
  DAT_00e46a = 0x13;
  dtc_mon_reset_vec_2 = 0x3a5c;
  DAT_00e46e = 0x13;
  dtc_mon_reset_vec_3 = 0x68f2;
  DAT_00e472 = 0x13;
  return;
}



//////// dtc_catmon_clear_result @ 1333a6  size 32
// callers: 12cab4 1381e0

/* [med/b28] clear NVM-stored catalyst-monitor result and ready flag on drive-cycle reset */

void dtc_catmon_clear_result(short param_1)

{
  ushort uVar1;
  
  if ((((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) || (param_1 == 2)) {
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xbfff;
    diag_catmon_result_status = 0;
    diag_catmon_result_level = 0;
    diag_catmon_result_integ = 0;
  }
  return;
}



//////// diag_catmon_reset_entry_a @ 1333c6  size 6
// callers: 12c9d6

/* [high/b28] wrapper: reset lambda/catalyst monitor via 0x133a5c (from 0x12c9d6) */

void diag_catmon_reset_entry_a(void)

{
  diag_catmon_reset();
  return;
}



//////// diag_catmon_reset_entry_b @ 1333cc  size 6
// callers: 12c7c0

/* [high/b28] wrapper: reset lambda/catalyst monitor via 0x133a5c (from 0x12c7c0) */

void diag_catmon_reset_entry_b(void)

{
  diag_catmon_reset();
  return;
}



//////// diag_catmon_task @ 1333d2  size 1674
// callers: 138802

/* [med/b28] lambda-forcing O2/catalyst monitor state machine; integrates downstream O2 response,
   stores result to NVM */

void diag_catmon_task(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  short sVar4;
  byte bVar5;
  byte bVar6;
  char cVar7;
  undefined1 uVar8;
  undefined2 uVar9;
  ushort uVar10;
  undefined2 uVar11;
  
  sVar4 = diag_catmon_state;
  if (sVar4 == 0) {
    diag_catmon_state = 0x10;
  }
  else if (sVar4 == 0x10) {
    diag_steadystate_window_a();
    uVar1 = DAT_00fd38;
    if ((((uVar1 & 0x4000) != 0) && (uVar1 = DAT_00fd76, (uVar1 & 0x20) != 0)) &&
       (uVar1 = DAT_00fd2e, (uVar1 & 0x4000) == 0)) {
      uVar1 = diag_flags_fd74;
      if ((uVar1 & 8) == 0) {
        diag_catmon_delay = DAT_1097e3;
      }
      else {
        diag_catmon_delay = DAT_1097e4;
      }
      uVar1 = diag_status_word1;
      diag_status_word1 = uVar1 & 0xfff7;
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 & 0x7fff;
      uVar1 = DAT_00fd3a;
      DAT_00fd3a = uVar1 & 0xdfff;
      cVar7 = diag_catmon_entry_count;
      if (cVar7 != -1) {
        cVar7 = diag_catmon_entry_count;
        diag_catmon_entry_count = cVar7 + '\x01';
      }
      diag_catmon_state = 0x20;
    }
  }
  else if (sVar4 == 0x20) {
    diag_steadystate_window_b();
    uVar1 = DAT_00fd76;
    if (((uVar1 & 0x20) == 0) || (uVar1 = DAT_00fd38, (uVar1 & 0x4000) == 0)) {
      diag_catmon_state = 0x10;
    }
    else {
      cVar7 = diag_catmon_delay;
      if ((cVar7 == '\0') &&
         ((((uVar1 = DAT_00fd30, (uVar1 & 0x4000) != 0 &&
            (uVar1 = diag_o2_down_filt2, uVar1 >> 8 <= (ushort)diag_catmon_o2_mid_thr)) ||
           ((uVar1 = DAT_00fd30, (uVar1 & 0x4000) == 0 &&
            (uVar1 = diag_o2_down_filt2, (ushort)diag_catmon_o2_mid_thr < uVar1 >> 8)))) &&
          (uVar1 = DAT_00fd30, (uVar1 & 0x8000) != 0)))) {
        uVar1 = DAT_00fd3a;
        DAT_00fd3a = uVar1 | 0x4000;
        diag_catmon_timer = diag_catmon_timer_reload;
        uVar11 = diag_o2_down_filt2;
        diag_slew_input = uVar11;
        uVar11 = diag_lambda_dev_filt;
        diag_catmon_lam_mean_snap = uVar11;
        diag_catmon_cycle = 1;
        uVar8 = diag_model_load;
        diag_catmon_ref_sample = uVar8;
        uVar11 = diag_o2_down_filt2;
        DAT_00e18b = (char)((ushort)uVar11 >> 8);
        if ((((diag_obd_feature_word & 8) == 0) || ((diag_obd_feature_word & 0x20) == 0)) ||
           ((diag_obd_feature_word & 4) == 0)) {
          uVar1 = diag_model_load_filt;
          uVar11 = lib_add_u16_s16_sat((uVar1 >> 8) * (ushort)DAT_1097e9 >> 6,(short)DAT_1097e8);
          uVar8 = lib_limit_u8(uVar11);
          diag_catmon_level = uVar8;
          uVar8 = lib_interp1d_u8_equidistant((short)&diag_catmon_setpoint_tbl,0x5ac3,uVar8);
          diag_catmon_setpoint = uVar8;
        }
        else {
          diag_catmon_setpoint = diag_catmon_setpoint_default;
        }
        uVar8 = diag_catmon_setpoint;
        diag_catmon_inhibit = uVar8;
        uVar1 = diag_slew_input;
        if (uVar1 >> 8 < (ushort)DAT_1097ea) {
          uVar11 = diag_catmon_lam_mean_snap;
          uVar9 = diag_scale_helper(DAT_10a908,uVar11);
          uVar11 = diag_catmon_lam_mean_snap;
          uVar11 = lib_add_u16_sat(uVar11,uVar9);
          diag_catmon_lambda_tmp = uVar11;
        }
        else {
          uVar1 = diag_slew_input;
          if ((ushort)DAT_1097eb < uVar1 >> 8) {
            uVar11 = diag_catmon_lam_mean_snap;
            uVar9 = diag_scale_helper(DAT_10a90a,uVar11);
            uVar11 = diag_catmon_lam_mean_snap;
            uVar11 = lib_sub_u16_floor0(uVar11,uVar9);
            diag_catmon_lambda_tmp = uVar11;
          }
          else {
            uVar11 = diag_catmon_lam_mean_snap;
            diag_catmon_lambda_tmp = uVar11;
          }
        }
        uVar11 = diag_catmon_lambda_tmp;
        uVar11 = diag_scale_helper(diag_slew_rate_track,uVar11);
        uVar1 = diag_o2_down_filt2;
        if ((ushort)diag_catmon_o2_mid_thr < uVar1 >> 8) {
          uVar9 = diag_catmon_lambda_tmp;
          uVar11 = lib_add_u16_sat(uVar9,uVar11);
          diag_catmon_lambda_ref = uVar11;
        }
        else {
          uVar9 = diag_catmon_lambda_tmp;
          uVar11 = lib_sub_u16_floor0(uVar9,uVar11);
          diag_catmon_lambda_ref = uVar11;
        }
        diag_catmon_state = 0x21;
      }
    }
  }
  else if (sVar4 == 0x21) {
    diag_steadystate_window_b();
    uVar1 = diag_flags_fd74;
    if ((uVar1 & 8) == 0) {
      bVar6 = diag_catmon_tol_cold;
    }
    else {
      bVar6 = diag_catmon_tol_hot;
    }
    uVar1 = DAT_00fd76;
    if (((uVar1 & 0x20) != 0) && (uVar1 = DAT_00fd38, (uVar1 & 0x4000) != 0)) {
      uVar3 = diag_model_load;
      uVar8 = diag_catmon_ref_sample;
      bVar5 = lib_absdiff_u8(uVar3,uVar8);
      if ((bVar5 <= bVar6) &&
         ((((uVar1 = DAT_00fd38, (uVar1 & 0x4000) == 0 ||
            (uVar1 = diag_status_word1, (uVar1 & 8) != 0)) ||
           (cVar7 = diag_catmon_timer, cVar7 != '\0')) ||
          (bVar6 = diag_catmon_cycle, bVar6 != diag_catmon_max_cycles)))) {
        uVar1 = diag_status_word1;
        if (((uVar1 & 8) != 0) &&
           (((cVar7 = diag_catmon_cycle, cVar7 == '\x01' &&
             (cVar7 = diag_catmon_timer, cVar7 == '\0')) ||
            ((bVar6 = diag_catmon_cycle, 1 < bVar6 &&
             ((bVar6 = diag_catmon_cycle, bVar6 <= diag_catmon_max_cycles &&
              (cVar7 = diag_catmon_inhibit, cVar7 == '\0')))))))) {
          diag_catmon_timer = diag_catmon_meas_time;
          diag_catmon_integrator = 0;
          diag_slew_value_track();
          diag_catmon_state = 0x30;
          if (((diag_obd_feature_word & 8) != 0) &&
             (((diag_obd_feature_word & 0x20) != 0 && ((diag_obd_feature_word & 4) != 0)))) {
            DAT_00e188 = 0;
            DAT_00e480 = 0;
            DAT_00e18a = 0;
            DAT_00e189 = 0;
            DAT_00e185 = 0;
            DAT_00e47e = 0;
            DAT_00e187 = 0;
            DAT_00e186 = 0;
            uVar1 = diag_status_word1;
            diag_status_word1 = uVar1 & 0xffef;
            uVar1 = DAT_00fd30;
            if ((uVar1 & 0x8000) != 0) {
              uVar1 = diag_status_word1;
              diag_status_word1 = uVar1 | 0x10;
            }
            bVar6 = lam_o2_down;
            if (diag_catmon_o2_mid_thr < bVar6) {
              uVar1 = diag_status_word1;
              diag_status_word1 = uVar1 | 4;
            }
            else {
              uVar1 = diag_status_word1;
              diag_status_word1 = uVar1 & 0xfffb;
            }
          }
        }
        goto LAB_13377c;
      }
    }
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xbfff;
    diag_catmon_timer = 0;
    diag_catmon_capture_lambda_ref();
    diag_catmon_state = 0x10;
    bVar6 = diag_catmon_cycle;
    if (bVar6 == diag_catmon_max_cycles) {
      uVar1 = diag_status_word1;
      diag_status_word1 = uVar1 | 1;
    }
  }
  else if (sVar4 == 0x30) {
    diag_steadystate_window_b();
    uVar1 = diag_flags_fd74;
    if ((uVar1 & 8) == 0) {
      bVar6 = diag_catmon_tol_cold;
    }
    else {
      bVar6 = diag_catmon_tol_hot;
    }
    uVar1 = DAT_00fd38;
    if (((uVar1 & 0x4000) != 0) && (uVar1 = DAT_00fd76, (uVar1 & 0x20) != 0)) {
      uVar3 = diag_model_load;
      uVar8 = diag_catmon_ref_sample;
      bVar5 = lib_absdiff_u8(uVar3,uVar8);
      if (bVar5 <= bVar6) {
        uVar1 = DAT_00fd3a;
        if ((uVar1 & 0x8000) != 0) {
          uVar1 = DAT_00fd3a;
          DAT_00fd3a = uVar1 & 0xbfff;
          diag_catmon_state = 0x40;
        }
        goto LAB_13377c;
      }
    }
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xbfff;
    diag_catmon_timer = 0;
    diag_catmon_state = 0x10;
    diag_catmon_capture_lambda_ref();
  }
  else if (sVar4 == 0x40) {
    diag_steadystate_window_b();
    uVar1 = DAT_00fd3a;
    if ((uVar1 & 0x1000) != 0) {
      uVar11 = diag_catmon_integrator;
      diag_catmon_result_integ = uVar11;
      uVar8 = diag_catmon_threshold;
      diag_catmon_result_status = uVar8;
      bVar6 = diag_catmon_level;
      diag_catmon_result_level = (ushort)bVar6;
      diag_catmon_state = 0x50;
    }
  }
  else if (sVar4 != 0x50) {
    diag_catmon_reset();
  }
LAB_13377c:
  sVar4 = diag_catmon_state;
  if (sVar4 == 0x10) {
    uVar1 = DAT_00fd3a;
    if ((uVar1 & 0x4000) == 0) {
      diag_catmon_capture_lambda_ref();
    }
    goto LAB_133a3a;
  }
  if (sVar4 != 0x21) {
    if (sVar4 == 0x30) {
      if ((((diag_obd_feature_word & 8) == 0) || ((diag_obd_feature_word & 0x20) == 0)) ||
         ((diag_obd_feature_word & 4) == 0)) {
        uVar8 = lam_o2_down;
        uVar1 = diag_o2_down_filt1;
        uVar8 = lib_absdiff_u8(uVar8,uVar1 >> 8);
        uVar11 = diag_catmon_integrator;
        uVar11 = lib_add_u16_sat(uVar11,uVar8);
        diag_catmon_integrator = uVar11;
      }
      else {
        uVar1 = DAT_00fd30;
        if ((uVar1 & 0x8000) != 0) {
          uVar1 = diag_status_word1;
          diag_status_word1 = uVar1 | 0x10;
        }
        uVar1 = diag_status_word1;
        uVar10 = diag_status_word1;
        diag_status_word1 = uVar10 & 0xfffd | ((uVar1 & 4) >> 2) << 1;
        bVar6 = lam_o2_down;
        if (diag_catmon_o2_mid_thr < bVar6) {
          uVar1 = diag_status_word1;
          diag_status_word1 = uVar1 | 4;
        }
        else {
          uVar1 = diag_status_word1;
          diag_status_word1 = uVar1 & 0xfffb;
        }
        uVar1 = diag_status_word1;
        if ((uVar1 & 0x10) != 0) {
          uVar1 = DAT_00fd30;
          if (((uVar1 & 0x4000) == 0) || (uVar1 = diag_status_word1, (uVar1 & 4) != 0)) {
            uVar1 = diag_status_word1;
            if (((uVar1 & 4) != 0) && (uVar1 = diag_status_word1, (uVar1 & 2) == 0)) {
              uVar11 = DAT_00e480;
              uVar8 = DAT_00e188;
              uVar11 = lib_add_u16_sat(uVar11,uVar8);
              DAT_00e480 = uVar11;
              uVar8 = DAT_00e18a;
              uVar8 = lib_add_u8_sat(uVar8,1);
              DAT_00e18a = uVar8;
              DAT_00e188 = 0;
            }
          }
          else {
            uVar8 = DAT_00e188;
            uVar8 = lib_add_u8_sat(uVar8,1);
            DAT_00e188 = uVar8;
          }
          uVar1 = DAT_00fd30;
          if (((uVar1 & 0x4000) == 0) && (uVar1 = diag_status_word1, (uVar1 & 4) != 0)) {
            uVar8 = DAT_00e185;
            uVar8 = lib_add_u8_sat(uVar8,1);
            DAT_00e185 = uVar8;
          }
          else {
            uVar1 = diag_status_word1;
            if (((uVar1 & 4) == 0) && (uVar1 = diag_status_word1, (uVar1 & 2) != 0)) {
              uVar11 = DAT_00e47e;
              uVar8 = DAT_00e185;
              uVar11 = lib_add_u16_sat(uVar11,uVar8);
              DAT_00e47e = uVar11;
              uVar8 = DAT_00e187;
              uVar8 = lib_add_u8_sat(uVar8,1);
              DAT_00e187 = uVar8;
              DAT_00e185 = 0;
            }
          }
        }
      }
      cVar7 = diag_catmon_inhibit;
      if (cVar7 == '\0') {
        uVar8 = diag_catmon_timer;
        cVar7 = lib_sub_u8_floor0(uVar8,1);
        diag_catmon_timer = cVar7;
        if (cVar7 == '\0') {
          uVar1 = DAT_00fd3a;
          DAT_00fd3a = uVar1 | 0x8000;
          if ((((diag_obd_feature_word & 8) == 0) || ((diag_obd_feature_word & 0x20) == 0)) ||
             ((diag_obd_feature_word & 4) == 0)) {
            uVar1 = diag_model_load_filt;
            uVar11 = lib_add_u16_s16_sat((uVar1 >> 8) * (ushort)DAT_1097e9 >> 6,(short)DAT_1097e8);
            uVar8 = lib_limit_u8(uVar11);
            diag_catmon_level = uVar8;
            uVar8 = lib_interp1d_u8_equidistant((short)&diag_catmon_threshold_tbl,0x5ac3,uVar8);
            diag_catmon_threshold = uVar8;
          }
        }
        else {
          diag_slew_value_track();
        }
      }
    }
    else if (sVar4 == 0x40) {
      if ((((diag_obd_feature_word & 8) == 0) || ((diag_obd_feature_word & 0x20) == 0)) ||
         ((diag_obd_feature_word & 4) == 0)) {
        uVar1 = diag_status_word1;
        if ((uVar1 & 0x20) == 0) {
          uVar1 = diag_catmon_integrator;
          bVar6 = diag_catmon_threshold;
          if ((ushort)bVar6 < uVar1 >> 8) {
            uVar1 = DAT_00fd78;
            DAT_00fd78 = uVar1 | 0x2000;
            dtc_report_fault(1,0x20,0);
          }
          else {
            uVar1 = DAT_00fd78;
            DAT_00fd78 = uVar1 & 0xdfff;
            dtc_report_fault(0,0x20,0);
          }
          uVar1 = diag_status_word1;
          diag_status_word1 = uVar1 | 0x20;
        }
      }
      else {
        uVar1 = DAT_00e480;
        bVar6 = DAT_00e18a;
        uVar8 = lib_limit_u8(uVar1 / bVar6);
        DAT_00e189 = uVar8;
        uVar1 = DAT_00e47e;
        bVar6 = DAT_00e187;
        uVar8 = lib_limit_u8(uVar1 / bVar6);
        DAT_00e186 = uVar8;
      }
      diag_slew_lambda_sync();
    }
    goto LAB_133a3a;
  }
  bVar6 = lib_sub_u8_floor0(diag_catmon_o2_mid_thr,DAT_1097e2);
  uVar10 = lib_add_u8_sat(diag_catmon_o2_mid_thr,DAT_1097e2);
  uVar1 = diag_o2_down_filt2;
  uVar1 = uVar1 >> 8;
  if ((uVar10 & 0xff) < uVar1) {
    bVar5 = DAT_00e18b;
    bVar2 = DAT_00e18b;
    if (bVar6 == bVar2 || bVar6 < bVar5) goto LAB_1337da;
LAB_1337f8:
    uVar1 = diag_status_word1;
    diag_status_word1 = uVar1 | 8;
  }
  else {
LAB_1337da:
    if (((uVar1 < bVar6) && (bVar6 = DAT_00e18b, (byte)uVar10 < bVar6)) ||
       ((DAT_1097ea < uVar1 && (uVar1 < DAT_1097eb)))) goto LAB_1337f8;
  }
  cVar7 = diag_catmon_inhibit;
  if (cVar7 == '\0') {
    uVar8 = diag_catmon_timer;
    cVar7 = lib_sub_u8_floor0(uVar8,1);
    diag_catmon_timer = cVar7;
    if (cVar7 == '\0') {
      uVar1 = diag_status_word1;
      if (((uVar1 & 8) == 0) && (bVar6 = diag_catmon_cycle, bVar6 < diag_catmon_max_cycles)) {
        diag_catmon_timer = diag_catmon_timer_reload;
        uVar11 = diag_o2_down_filt2;
        diag_slew_input = uVar11;
        uVar8 = lib_add_u8_sat(bVar6,1);
        diag_catmon_cycle = uVar8;
        diag_slew_target_update();
        diag_slew_value_track();
      }
    }
    else {
      diag_slew_value_track();
    }
  }
LAB_133a3a:
  sVar4 = diag_catmon_state;
  if (sVar4 == 0x21) {
    diag_catmon_state_pub = 0x20;
  }
  else {
    diag_catmon_state_pub = (char)sVar4;
  }
  return;
}



//////// diag_catmon_reset @ 133a5c  size 94
// callers: 1333c6 1333d2 1333cc

/* [high/b28] reset catalyst/O2 monitor state and seed working regs to 0x8000 (slot-2 reset vector)
    */

void diag_catmon_reset(void)

{
  ushort uVar1;
  
  diag_catmon_state = 0;
  diag_catmon_state_pub = 0;
  diag_catmon_delay = 0;
  diag_catmon_timer = 0;
  diag_catmon_cycle = 0;
  diag_slew_input = 0;
  diag_catmon_ref_sample = 0;
  diag_catmon_setpoint = 0;
  diag_catmon_inhibit = 0;
  diag_catmon_integrator = 0;
  diag_catmon_threshold = 0;
  diag_catmon_lambda_ref = 0x8000;
  diag_catmon_lam_mean_snap = 0x8000;
  diag_catmon_lambda_tmp = 0x8000;
  diag_catmon_entry_count = 0;
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xbfff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0x7fff;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xefff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xffdf;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xdfff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xdfff;
  return;
}



//////// diag_catmon_capture_lambda_ref @ 133aba  size 44
// callers: 1333d2

/* [med/b28] capture lambda reference e474 at controller crossing during monitor */

void diag_catmon_capture_lambda_ref(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar1 = DAT_00fd2e;
  if ((uVar1 & 0x4000) != 0) {
    uVar1 = lam_factor;
    uVar2 = diag_catmon_lam_mean_snap;
    uVar3 = diag_catmon_lam_mean_snap;
    if ((uVar1 == uVar3 || uVar1 < uVar2) || (uVar1 = DAT_00fd30, (uVar1 & 0x4000) == 0)) {
      uVar1 = lam_factor;
      uVar2 = diag_catmon_lam_mean_snap;
      if (uVar2 <= uVar1) {
        return;
      }
      uVar1 = DAT_00fd30;
      if ((uVar1 & 0x4000) != 0) {
        return;
      }
    }
    uVar4 = diag_catmon_lam_mean_snap;
    diag_catmon_lambda_ref = uVar4;
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 0x2000;
  }
  return;
}



//////// diag_steadystate_window_a @ 133ae6  size 218
// callers: 1333d2

/* [high/b29] steady-state enable window (no hysteresis), sets FD76.5 */

void diag_steadystate_window_a(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte local_c;
  byte local_b;
  byte local_a;
  byte local_9;
  
  uVar3 = diag_flags_fd74;
  if ((uVar3 & 8) == 0) {
    local_c = diag_ss_vss_min_a;
    local_b = diag_ss_vss_max_a;
    local_a = diag_ss_coolant_min_a;
    local_9 = diag_ss_load_dev_a;
    bVar4 = diag_ss_load_min_a;
    bVar5 = diag_ss_load_max_a;
    bVar6 = diag_ss_rpm_min_a;
    bVar7 = diag_ss_rpm_max_a;
  }
  else {
    local_c = diag_ss_vss_min_b;
    local_b = diag_ss_vss_max_b;
    local_a = diag_ss_coolant_min_b;
    local_9 = diag_ss_load_dev_b;
    bVar4 = diag_ss_load_min_b;
    bVar5 = diag_ss_load_max_b;
    bVar6 = diag_ss_rpm_min_b;
    bVar7 = diag_ss_rpm_max_b;
  }
  diag_monitor_master_gate();
  uVar3 = diag_status_word1;
  if ((((uVar3 & 0x40) != 0) && (bVar1 = sens_coolant, local_a < bVar1)) &&
     (bVar1 = diag_model_load, bVar4 < bVar1)) {
    bVar4 = diag_model_load;
    bVar1 = diag_model_load;
    if ((bVar5 != bVar1 && bVar4 <= bVar5) && (bVar4 = eng_speed_rpm32, bVar6 < bVar4)) {
      bVar4 = eng_speed_rpm32;
      bVar5 = eng_speed_rpm32;
      if (bVar7 != bVar5 && bVar4 <= bVar7) {
        bVar4 = vss_speed;
        bVar5 = vss_speed;
        if ((local_c == bVar5 || local_c < bVar4) && (bVar4 = vss_speed, bVar4 <= local_b)) {
          uVar2 = diag_model_load;
          uVar3 = diag_model_load_filt;
          bVar4 = lib_absdiff_u8(uVar2,uVar3 >> 8);
          if (bVar4 < local_9) {
            uVar3 = DAT_00fd76;
            DAT_00fd76 = uVar3 | 0x20;
            return;
          }
        }
      }
    }
  }
  uVar3 = DAT_00fd76;
  DAT_00fd76 = uVar3 & 0xffdf;
  return;
}



//////// diag_steadystate_window_b @ 133bc0  size 278
// callers: 1333d2

/* [high/b29] steady-state enable window with hysteresis margins, sets FD76.5 */

void diag_steadystate_window_b(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 local_c;
  undefined1 local_b;
  byte local_a;
  byte local_9;
  
  uVar1 = diag_flags_fd74;
  if ((uVar1 & 8) == 0) {
    local_c = diag_ss_vss_min_a;
    local_b = diag_ss_vss_max_a;
    local_a = diag_ss_coolant_min_a;
    local_9 = diag_ss_load_dev_a;
    uVar5 = diag_ss_load_min_a;
    uVar6 = diag_ss_load_max_a;
    uVar7 = diag_ss_rpm_min_a;
    uVar8 = diag_ss_rpm_max_a;
  }
  else {
    local_c = diag_ss_vss_min_b;
    local_b = diag_ss_vss_max_b;
    local_a = diag_ss_coolant_min_b;
    local_9 = diag_ss_load_dev_b;
    uVar5 = diag_ss_load_min_b;
    uVar6 = diag_ss_load_max_b;
    uVar7 = diag_ss_rpm_min_b;
    uVar8 = diag_ss_rpm_max_b;
  }
  diag_monitor_master_gate();
  uVar1 = diag_status_word1;
  if ((uVar1 & 0x40) != 0) {
    bVar4 = sens_coolant;
    bVar3 = sens_coolant;
    if (local_a == bVar3 || local_a < bVar4) {
      bVar2 = lib_sub_u8_floor0(uVar5,diag_ss_load_margin);
      bVar4 = diag_model_load;
      bVar3 = diag_model_load;
      if (bVar2 == bVar3 || bVar2 < bVar4) {
        bVar3 = lib_add_u8_sat(uVar6,diag_ss_load_margin);
        bVar4 = diag_model_load;
        if (bVar4 <= bVar3) {
          bVar2 = lib_sub_u8_floor0(uVar7,diag_ss_rpm_margin);
          bVar4 = eng_speed_rpm32;
          bVar3 = eng_speed_rpm32;
          if (bVar2 == bVar3 || bVar2 < bVar4) {
            bVar3 = lib_add_u8_sat(uVar8,diag_ss_rpm_margin);
            bVar4 = eng_speed_rpm32;
            if (bVar4 <= bVar3) {
              bVar2 = lib_sub_u8_floor0(local_c,diag_ss_vss_margin);
              bVar4 = vss_speed;
              bVar3 = vss_speed;
              if (bVar2 == bVar3 || bVar2 < bVar4) {
                bVar3 = lib_add_u8_sat(local_b,diag_ss_vss_margin);
                bVar4 = vss_speed;
                if (bVar4 <= bVar3) {
                  uVar5 = diag_model_load;
                  uVar1 = diag_model_load_filt;
                  bVar4 = lib_absdiff_u8(uVar5,uVar1 >> 8);
                  if (bVar4 <= local_9) {
                    uVar1 = DAT_00fd76;
                    DAT_00fd76 = uVar1 | 0x20;
                    return;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xffdf;
  return;
}



//////// diag_monitor_master_gate @ 133cd6  size 86
// callers: 133ae6 133bc0

/* [med/b29] global monitor precondition gate, sets FD3C.6 */

void diag_monitor_master_gate(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = DAT_00fd3a;
  if ((((((((uVar3 & 0x1000) == 0) && (uVar3 = diag_flags_fd74, (uVar3 & 0x20) != 0)) &&
         (sVar2 = lam_rear_delay, sVar2 == 0)) &&
        ((sVar2 = dtc_debounce_1, sVar2 == 0 && (cVar4 = diag_conditions_ok(), cVar4 != '\0')))) &&
       ((uVar3 = diag_status_word1, (uVar3 & 0x200) == 0 &&
        ((uVar3 = DAT_00fd2e, (uVar3 & 0x8000) != 0 &&
         (uVar3 = diag_status_word1, (uVar3 & 0x80) != 0)))))) &&
      ((uVar3 = diag_status_word1, (uVar3 & 1) == 0 ||
       (((diag_obd_feature_word & 8) != 0 && ((diag_obd_feature_word & 0x20) != 0)))))) &&
     ((bVar1 = diag_catmon_entry_count, bVar1 <= diag_ss_counter_limit &&
      (uVar3 = DAT_00fd30, (uVar3 & 2) == 0)))) {
    uVar3 = diag_status_word1;
    diag_status_word1 = uVar3 | 0x40;
    return;
  }
  uVar3 = diag_status_word1;
  diag_status_word1 = uVar3 & 0xffbf;
  return;
}



//////// diag_slew_value_track @ 133d2c  size 68
// callers: 1333d2

/* [med/b29] slews E474 toward target E47C by rate cal 0x2910 */

void diag_slew_value_track(void)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  uVar5 = diag_catmon_lambda_tmp;
  uVar5 = diag_scale_helper(diag_slew_rate_track,uVar5);
  uVar2 = diag_catmon_lambda_ref;
  uVar3 = diag_catmon_lambda_tmp;
  if (uVar2 < uVar3) {
    uVar4 = diag_catmon_lambda_tmp;
    uVar5 = lib_add_u16_sat(uVar4,uVar5);
    diag_catmon_lambda_ref = uVar5;
  }
  else {
    uVar4 = diag_catmon_lambda_tmp;
    uVar5 = lib_sub_u16_floor0(uVar4,uVar5);
    diag_catmon_lambda_ref = uVar5;
  }
  uVar1 = diag_catmon_setpoint;
  diag_catmon_inhibit = uVar1;
  return;
}



//////// diag_slew_target_update @ 133d70  size 78
// callers: 1333d2

/* [med/b29] updates slew target E47C up/down vs cal 0x17E1 */

void diag_slew_target_update(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  uVar1 = diag_slew_input;
  if (uVar1 >> 8 < (ushort)diag_catmon_o2_mid_thr) {
    uVar3 = diag_catmon_lambda_tmp;
    uVar2 = diag_scale_helper(diag_slew_rate_up,uVar3);
    uVar3 = diag_catmon_lambda_tmp;
    uVar3 = lib_add_u16_sat(uVar3,uVar2);
    diag_catmon_lambda_tmp = uVar3;
  }
  else {
    uVar3 = diag_catmon_lambda_tmp;
    uVar2 = diag_scale_helper(diag_slew_rate_down,uVar3);
    uVar3 = diag_catmon_lambda_tmp;
    uVar3 = lib_sub_u16_floor0(uVar3,uVar2);
    diag_catmon_lambda_tmp = uVar3;
  }
  return;
}



//////// diag_slew_lambda_sync @ 133dbe  size 48
// callers: 1333d2

/* [med/b29] syncs E474 to limit E476 on lambda condition, sets FD3A.12/.13/FDD2.14 */

void diag_slew_lambda_sync(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar1 = DAT_00fd2e;
  if ((uVar1 & 0x4000) != 0) {
    uVar1 = lam_factor;
    uVar2 = diag_catmon_lam_mean_snap;
    uVar3 = diag_catmon_lam_mean_snap;
    if ((uVar1 == uVar3 || uVar1 < uVar2) || (uVar1 = DAT_00fd30, (uVar1 & 0x4000) == 0)) {
      uVar1 = lam_factor;
      uVar2 = diag_catmon_lam_mean_snap;
      if (uVar2 <= uVar1) {
        return;
      }
      uVar1 = DAT_00fd30;
      if ((uVar1 & 0x4000) != 0) {
        return;
      }
    }
    uVar4 = diag_catmon_lam_mean_snap;
    diag_catmon_lambda_ref = uVar4;
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 0x2000;
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 0x1000;
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 | 0x4000;
  }
  return;
}



//////// diag_scale_helper @ 133dee  size 36
// callers: 1333d2 133d2c 133d70

/* [high/b29] rate*(1+x/256)/1.5 scaling helper (muldiv by 0x180) */

void diag_scale_helper(undefined2 param_1,ushort param_2)

{
  lib_muldiv_u16_sat(param_1,(param_2 >> 8) + 0x100,0x180);
  return;
}



//////// diag_nop_stub @ 133e12  size 2
// callers: 

/* [high/b29] empty stub (single RET) */

void diag_nop_stub(void)

{
  return;
}



//////// diag_clear_sensor_window @ 133e14  size 10
// callers: 12c7c0

/* [high/b29] clears FD3E.7/FD3C.14 then runs monitor-counter reset */

void diag_clear_sensor_window(void)

{
  ushort uVar1;
  
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xff7f;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xbfff;
  diag_monitor_counters_reset();
  return;
}



//////// diag_model_load @ 133e1e  size 402
// callers: 1388cc

/* [med/b29] modeled load/air estimate -> E48E/E18D/E484 (16ms) */

void diag_model_load(void)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  byte bVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  bVar4 = eng_speed_rpm32;
  if (((diag_model_load_rpm_min < bVar4) || (uVar5 = fuel_cut_flags, (uVar5 & 0x4000) == 0)) ||
     (uVar5 = fuel_cut_flags, (uVar5 & 0x1000) != 0)) {
    diag_model_load_raw = 0;
    diag_model_load = 0;
    diag_model_load_filt = 0;
  }
  else {
    uVar5 = load_map_w;
    bVar4 = fuel_alt_offset;
    uVar5 = lib_add_u16_s16_sat(uVar5 >> 8,(ushort)bVar4 + (short)fuel_base_offset);
    bVar4 = fuel_density_corr;
    uVar1 = (ushort)((uint)bVar4 * (uint)uVar5);
    uVar5 = uVar5 + (uVar1 >> 7 & 1) +
                    (uVar1 >> 8 | (short)((uint)bVar4 * (uint)uVar5 >> 0x10) << 8);
    bVar4 = fuel_ve;
    iVar2 = (uint)bVar4 * (uint)uVar5;
    uVar1 = (ushort)iVar2;
    uVar5 = uVar5 + (uVar1 >> 6 & 1) + (uVar1 >> 7 | (short)((uint)iVar2 >> 0x10) << 9);
    iVar2 = (uint)fuel_corr_e352_default * (uint)uVar5;
    uVar1 = (ushort)iVar2;
    diag_model_load_raw =
         uVar5 + (uVar1 >> 6 & 1) + (uVar1 >> 7 | (short)((uint)iVar2 >> 0x10) << 9);
    uVar5 = diag_model_load_raw;
    bVar4 = eng_speed_rpm32;
    uVar3 = (uint)diag_model_load_gain *
            (uint)(((ushort)((uint)uVar5 * (uint)bVar4) >> 7 & 1) +
                  (short)((uint)uVar5 * (uint)bVar4 >> 8));
    iVar2 = (uVar3 >> 7) + (uint)((ushort)(uVar3 >> 6) & 1);
    uVar5 = (ushort)iVar2;
    if (0xff < uVar5) {
      uVar5 = 0xff;
    }
    diag_model_load = (char)uVar5;
    uVar6 = diag_model_load_filt;
    uVar6 = lib_lerp_u16(uVar6,uVar5 << 8,(ushort)diag_model_load_filt_k << 8,iVar2);
    diag_model_load_filt = uVar6;
  }
  return;
}



//////// diag_model_exh_temp @ 133fb0  size 230
// callers: 138a64

/* [med/b29] modeled exhaust-temp-like signal E490 with window flag FD3C.7 (1s) */

void diag_model_exh_temp(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  uVar3 = fuel_cut_flags;
  if (((uVar3 & 0x4000) == 0) || (uVar3 = fuel_cut_flags, (uVar3 & 0x1000) != 0)) {
    bVar1 = sens_iat;
    diag_model_exh_delta = (char)((ushort)bVar1 * 5 >> 5);
    bVar1 = sens_iat;
    diag_model_exh_temp = (ushort)bVar1 * 0x28;
  }
  else {
    uVar4 = vss_speed;
    uVar4 = lib_interp1d_u8_equidistant(0x18c9,0x5ac2,uVar4);
    diag_model_exh_base = uVar4;
    lib_axis_save_x();
    uVar4 = sens_map;
    lib_axis_search_u8_y(0x5adb,uVar4);
    uVar5 = lib_interp2d_u8(0x1815);
    uVar4 = diag_model_exh_base;
    uVar4 = lib_sub_u8_floor0(uVar5,uVar4);
    diag_model_exh_delta = uVar4;
    uVar3 = diag_model_exh_temp;
    bVar1 = diag_model_exh_delta;
    if (uVar3 >> 8 < (ushort)bVar1) {
      uVar4 = diag_model_load;
      uVar4 = lib_interp1d_u8_equidistant(0x18d2,0x5ac3,uVar4);
      diag_model_exh_corr = uVar4;
    }
    else {
      uVar3 = flags_fd1e;
      if ((uVar3 & 0x8000) == 0) {
        uVar4 = diag_model_load;
        uVar4 = lib_interp1d_u8_equidistant(0x18e3,0x5ac3,uVar4);
        diag_model_exh_corr = uVar4;
      }
      else {
        diag_model_exh_corr = diag_model_exh_corr_default;
      }
    }
    uVar6 = diag_model_exh_temp;
    bVar2 = diag_model_exh_delta;
    bVar1 = diag_model_exh_corr;
    uVar6 = lib_lerp_u16(uVar6,(ushort)bVar2 << 8,(ushort)bVar1 << 5);
    diag_model_exh_temp = uVar6;
  }
  uVar3 = diag_model_exh_temp;
  if (((ushort)diag_model_exh_window_lo < uVar3 >> 8) &&
     (uVar3 >> 8 < (ushort)diag_model_exh_window_hi)) {
    uVar3 = diag_status_word1;
    diag_status_word1 = uVar3 | 0x80;
  }
  else {
    uVar3 = diag_status_word1;
    diag_status_word1 = uVar3 & 0xff7f;
  }
  return;
}


