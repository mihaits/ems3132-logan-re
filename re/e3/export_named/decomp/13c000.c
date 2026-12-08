
//////// sens_tps_relative @ 13c0a2  size 180
// callers: 13b8c4 13bca6

/* [med/b35] E26E relative throttle, WOT FD6C.6, full-load FD4E.12 */

void sens_tps_relative(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  
  bVar3 = 0;
  uVar4 = DAT_00fd8c;
  if (((uVar4 & 0x1000) == 0) || (uVar4 = diag_fault_flags, (uVar4 & 0x1000) == 0)) {
    uVar4 = eng_throttle_flags;
    if ((uVar4 & 0x20) == 0) {
      uVar1 = sens_tps;
      uVar2 = sens_tps_closed_learn;
      bVar3 = lib_sub_u8_floor0(uVar1,uVar2);
    }
  }
  else {
    uVar4 = DAT_00fd8c;
    if (((uVar4 & 0x2000) != 0) && (uVar4 = diag_fault_flags, (uVar4 & 0x2000) != 0)) {
      uVar1 = eng_speed_rpm32;
      bVar3 = lib_interp1d_u8_equidistant((short)&sens_tps_subst_curve,0x5dac,uVar1);
    }
  }
  sens_tps_rel = bVar3;
  if (sens_tps_wot_thr < bVar3) {
    bVar3 = sens_tps_rel;
    if ((ushort)sens_tps_wot_thr + (ushort)sens_tps_rel_hyst <= (ushort)bVar3) {
      uVar4 = eng_throttle_flags;
      eng_throttle_flags = uVar4 | 0x40;
    }
  }
  else {
    uVar4 = eng_throttle_flags;
    eng_throttle_flags = uVar4 & 0xffbf;
  }
  bVar3 = eng_speed_rpm32;
  if (bVar3 < 0x29) {
    uVar4 = 0;
  }
  else {
    bVar3 = eng_speed_rpm32;
    uVar4 = (ushort)bVar3 * 4 - 0xa0;
    if (0xff < uVar4) {
      uVar4 = 0xff;
    }
  }
  uVar4 = lib_interp1d_u8_equidistant((short)&sens_tps_fullload_curve,0x5dac,uVar4 & 0xff);
  bVar3 = sens_tps_rel;
  if ((uVar4 & 0xff) < (ushort)bVar3) {
    if ((ushort)sens_tps_rel_hyst + (uVar4 & 0xff) <= (ushort)bVar3) {
      uVar4 = DAT_00fd4a;
      DAT_00fd4a = uVar4 | 0x100;
    }
  }
  else {
    uVar4 = DAT_00fd4a;
    DAT_00fd4a = uVar4 & 0xfeff;
  }
  return;
}



//////// load_baro_state_reset @ 13c156  size 22
// callers: 13b96c 13b966

/* [med/b35] reset E274, baro-learn arm FD4E.4, E278=cal 0x2270, fuel_alt_offset=0 */

void load_baro_state_reset(void)

{
  ushort uVar1;
  
  tps_map_diff_cnt = 0;
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0xfffe;
  baro_learn_delay = load_baro_learn_delay;
  fuel_alt_offset = 0;
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0xfff7;
  return;
}



//////// batt_adapt_out_recalc1 @ 13c16c  size 6
// callers: 12c516

/* [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c90c) */

void batt_adapt_out_recalc1(void)

{
  batt_adapt_out_calc();
  return;
}



//////// batt_adapt_out_recalc2 @ 13c172  size 6
// callers: 12c3ca

/* [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c7c0) */

void batt_adapt_out_recalc2(void)

{
  batt_adapt_out_calc();
  return;
}



//////// batt_adapt_out_recalc3 @ 13c178  size 6
// callers: 12c5e8

/* [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c9d6) */

void batt_adapt_out_recalc3(void)

{
  batt_adapt_out_calc();
  return;
}



//////// batt_adapt_reset @ 13c17e  size 14
// callers: 138da6

/* [high/b35] E6C2=0xff then recompute batt_adapt_out (shutdown list 1382c8) */

void batt_adapt_reset(undefined2 param_1)

{
  batt_adapt_state = 0xff;
  batt_adapt_out_calc(param_1);
  return;
}



//////// inj_calc_deadtime @ 13c18c  size 28
// callers: 139276

/* [high/b35] dead time E27E = curve 0x2297(battery) after adc_battery_filter */

void inj_calc_deadtime(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  adc_battery_filter();
  uVar1 = adc_batt_filt;
  uVar2 = lib_interp1d_u8_equidistant((short)&inj_deadtime_batt,0x5dac,uVar1 >> 8);
  inj_deadtime_batt = uVar2;
  return;
}



//////// dtc_nvm_fault_check @ 13c1a8  size 50
// callers: 13951c

/* [med/b35] latch/clear DTC 1 from NVM/EEPROM status FD56.2/.3 and nvm_block_dtc.0 */

void dtc_nvm_fault_check(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd50;
  if ((((uVar1 & 0x80) != 0) || (uVar1 = DAT_00fd50, (uVar1 & 0x100) != 0)) ||
     (uVar1 = nvm_block_dtc, (uVar1 & 1) != 0)) {
    dtc2_set_clear_fault(1,1,0);
    uVar1 = nvm_block_dtc;
    nvm_block_dtc = uVar1 & 0xfffe;
    uVar1 = DAT_00fd50;
    DAT_00fd50 = uVar1 & 0xfeff;
    uVar1 = DAT_00fd50;
    DAT_00fd50 = uVar1 & 0xff7f;
    return;
  }
  uVar1 = DAT_00fd50;
  if ((uVar1 & 0x20) == 0) {
    dtc2_set_clear_fault(0,1,0);
  }
  return;
}



//////// batt_slow_filter @ 13c1da  size 52
// callers: 1394ee

/* [med/b35] E56A slow-filtered battery (lerp coeff 0x2289), init mode E01C from cal 0x228A */

void batt_slow_filter(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar3 = fuel_cut_flags;
  if ((uVar3 & 2) != 0) {
    batt_filt_init_mode = batt_filt_init_mode;
  }
  cVar1 = batt_filt_init_mode;
  if (cVar1 == '\0') {
    uVar2 = batt_volt_slow;
    uVar4 = adc_batt_filt;
    uVar4 = lib_lerp_u16(uVar2,uVar4,(ushort)batt_slow_filt_coeff << 8);
    batt_volt_slow = uVar4;
    return;
  }
  uVar4 = adc_batt_filt;
  batt_volt_slow = uVar4;
  return;
}



//////// batt_adapt_update @ 13c20e  size 100
// callers: 13959a

/* [med/b35] adapt E6C2 up/down vs E56A threshold 0x228B (rates 0x228C/0x228D) then recalc E27F */

void batt_adapt_update(void)

{
  char cVar1;
  undefined2 uVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  
  uVar2 = batt_volt_slow;
  bVar3 = (byte)((ushort)uVar2 >> 8);
  cVar1 = batt_filt_init_mode;
  if (cVar1 == '\0') {
    if (bVar3 < batt_adapt_thr) {
      uVar4 = lib_mul_u8_q8(batt_adapt_rate_dn,batt_adapt_thr - bVar3);
      uVar5 = batt_adapt_state;
      uVar5 = lib_sub_u8_floor0(uVar5,uVar4);
      batt_adapt_state = uVar5;
    }
    else {
      uVar4 = lib_mul_u8_q8(batt_adapt_rate_up,bVar3 - batt_adapt_thr);
      uVar5 = batt_adapt_state;
      uVar5 = lib_add_u8_sat(uVar5,uVar4);
      batt_adapt_state = uVar5;
    }
  }
  batt_adapt_out_calc();
  return;
}



//////// adc_battery_filter @ 13c272  size 210
// callers: 13c18c

/* [med/b35] battery ch8/key ch13 conversion -> E56C/E568/E566/E564/E280/E27D */

void adc_battery_filter(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined1 extraout_RH4;
  ushort uVar5;
  
  uVar3 = adc_batt_avg;
  adc_convert_desc(0x639c,uVar3,0xe394);
  uVar3 = adc_conv_result;
  sens_batt_volt = uVar3;
  uVar3 = lib_sub_u16_floor0(uVar3,0x4000);
  uVar4 = lib_mul_u16_q12_sat(uVar3,0x4000);
  batt_volt_norm = (char)((ushort)uVar4 >> 8);
  uVar3 = sens_batt_volt;
  uVar3 = lib_sub_u16_floor0(uVar3,DAT_1123bc);
  lib_mul_u16_q12_sat(uVar3,0x4000);
  fuel_batt_corr = extraout_RH4;
  uVar3 = adc_ch13_key_avg4;
  adc_convert_desc(0x63ac,uVar3,0xe394);
  uVar3 = adc_conv_result;
  sens_key_volt = uVar3;
  uVar5 = sens_key_volt;
  uVar1 = sens_key_volt;
  if (DAT_1123be == uVar1 || DAT_1123be < uVar5) {
    sVar2 = sens_key_volt;
    uVar5 = sVar2 - DAT_1123be;
    uVar1 = sens_batt_volt;
    if (uVar5 < uVar1) {
      uVar5 = sens_batt_volt;
    }
  }
  else {
    uVar5 = sens_batt_volt;
  }
  adc_ubatt = uVar5;
  uVar5 = DAT_00fd8c;
  if (((uVar5 & 0x4000) != 0) && (uVar5 = diag_fault_flags, (uVar5 & 0x4000) != 0)) {
    adc_batt_filt = (ushort)batt_filt_init << 8;
  }
  uVar5 = DAT_00fd8c;
  if ((uVar5 & 0x4000) == 0) {
    uVar5 = fuel_cut_flags;
    if ((uVar5 & 2) == 0) {
      uVar3 = adc_batt_filt;
      uVar3 = lib_lerp_u16(uVar3,uVar4,(ushort)batt_filt_coeff << 8);
      adc_batt_filt = uVar3;
    }
    else {
      adc_batt_filt = uVar4;
    }
  }
  uVar5 = DAT_00fd4a;
  DAT_00fd4a = uVar5 | 0x400;
  return;
}



//////// batt_adapt_out_calc @ 13c344  size 22
// callers: 13c16c 13c172 13c178 13c17e 13c20e

/* [high/b35] E27F = curve 0x228E(E6C2) */

void batt_adapt_out_calc(void)

{
  undefined1 uVar1;
  
  uVar1 = batt_adapt_state;
  uVar1 = lib_interp1d_u8_equidistant((short)&batt_adapt_out_curve,0x5dac,uVar1);
  idle_up_e27f = uVar1;
  return;
}



//////// load_lowflag_init @ 13c35a  size 54
// callers: 12c516

/* [med/b35] init low-load flag FD72.11 vs curve 0x22A0 (no hysteresis), drive via 12ffb4 */

void load_lowflag_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  
  uVar1 = sens_map;
  bVar3 = load_baro_inv;
  bVar3 = lib_div_u16_q8(uVar1,0xff - (ushort)bVar3);
  uVar1 = eng_speed_rpm32;
  bVar4 = lib_interp1d_u8_equidistant((short)&load_lowflag_thr_hi_curve,0x5dad,uVar1);
  if (bVar4 < bVar3) {
    uVar2 = DAT_00fd6e;
    DAT_00fd6e = uVar2 & 0xdfff;
  }
  else {
    uVar2 = DAT_00fd6e;
    DAT_00fd6e = uVar2 | 0x2000;
  }
  out_stage_fdb0_2();
  return;
}



//////// load_lowflag_update @ 13c390  size 76
// callers: 1393f4

/* [med/b35] 16ms low-load flag FD72.11 hysteresis curves 0x22A0/0x22B1, drive via 12ffb4 */

void load_lowflag_update(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  
  uVar1 = sens_map;
  bVar3 = load_baro_inv;
  bVar3 = lib_div_u16_q8(uVar1,0xff - (ushort)bVar3);
  uVar1 = eng_speed_rpm32;
  bVar4 = lib_interp1d_u8_equidistant((short)&load_lowflag_thr_hi_curve,0x5dad,uVar1);
  if (bVar4 < bVar3) {
    uVar2 = DAT_00fd6e;
    DAT_00fd6e = uVar2 & 0xdfff;
  }
  else {
    uVar1 = eng_speed_rpm32;
    bVar4 = lib_interp1d_u8_equidistant((short)&load_lowflag_thr_lo_curve,0x5dad,uVar1);
    if (bVar3 < bVar4) {
      uVar2 = DAT_00fd6e;
      DAT_00fd6e = uVar2 | 0x2000;
    }
  }
  out_stage_fdb0_2();
  return;
}



//////// vss_network_init @ 13c3dc  size 28
// callers: 12c516

/* [med/b35] init network-speed/gear path: E282/E289=0xff, FDD6.1->FD7A.1, opt bit6 calls 119214 */

ushort vss_network_init(void)

{
  ushort uVar1;
  ushort uVar2;
  
  vss_nv_ratio = 0xff;
  vss_nv_ratio_held = 0xff;
  uVar1 = DAT_00fdd6;
  uVar2 = status_fd7a;
  status_fd7a = uVar2 & 0xfffd | uVar1 & 2;
  uVar2 = immo_option_byte & 0x40;
  if ((immo_option_byte & 0x40) != 0) {
    uVar2 = hw_cc6_int_disable();
  }
  return uVar2;
}



//////// vss_gear_reset @ 13c3f8  size 68
// callers: 12c5e8

/* [med/b35] reset gear detect: E283=0, E28A=cal 0x22D7, FD50.5/.6, network vars if opt bit6 */

ushort vss_gear_reset(void)

{
  ushort uVar1;
  
  trans_gear_index = 0;
  vss_gear_debounce = vss_gear_debounce_init;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xfffb;
  vss_edge_cnt = 0;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xfffd;
  uVar1 = immo_option_byte & 0x40;
  if ((immo_option_byte & 0x40) != 0) {
    vss_nv_ratio_inst = 0xff;
    vss_nv_ratio_z1 = 0xff;
    vss_nv_ratio_z2 = 0xff;
    uVar1 = 0xff00;
    vss_nv_ratio_filt = 0xff00;
    vss_nv_ratio_filt_z1 = 0xff00;
    vss_nv_ratio_filt_z2 = 0xff00;
  }
  return uVar1;
}



//////// vss_state_reset @ 13c43c  size 86
// callers: 12c3ca

/* [med/b35] full VSS reset: FD50 bits, E285/E286/E287/E288/E28B, F6F8, network vars */

ushort vss_state_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0xdfff;
  vss_plaus_cnt_a = 0;
  vss_timeout_cnt = 0;
  vss_plaus_cnt_b = 0;
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0x7fff;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xfffe;
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0xbfff;
  vss_sample_cnt = 0;
  vss_edge_cnt = 0;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xfffd;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xfffb;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xfff7;
  vss_edge_count = 0;
  uVar1 = immo_option_byte & 0x40;
  if ((immo_option_byte & 0x40) != 0) {
    vss_nv_ratio_inst = 0xff;
    vss_nv_ratio_z1 = 0xff;
    vss_nv_ratio_z2 = 0xff;
    uVar1 = 0xff00;
    vss_nv_ratio_filt = 0xff00;
    vss_nv_ratio_filt_z1 = 0xff00;
    vss_nv_ratio_filt_z2 = 0xff00;
  }
  return uVar1;
}



//////// vss_clear_fd4c_2 @ 13c492  size 4
// callers: 12c4ac

/* [high/e3_i] clear VSS pulse-established flag FD4C.2 (E2 vss_clear_fd50_6 @0x13b950; ported name
   file put that name on 0x13e998) */

void vss_clear_fd4c_2(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xfffb;
  return;
}



//////// vss_speed_flags_reset @ 13c496  size 8
// callers: 138da6

/* [med/b35] clear inter-module speed-valid flags FDD6.0, FDD6.1, FD7A.1 */

void vss_speed_flags_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdd6;
  DAT_00fdd6 = uVar1 & 0xfffe;
  uVar1 = DAT_00fdd6;
  DAT_00fdd6 = uVar1 & 0xfffd;
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xfffd;
  return;
}



//////// vss_pulse_monitor @ 13c49e  size 248
// callers: 139276

/* [med/b35] P2.6/CC6 edge monitoring; FD50.0 gear-map flag from E282 (option 0x33A.7) */

byte vss_pulse_monitor(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  
  if ((immo_option_byte & 0x40) == 0) {
    bVar2 = DAT_00f6f9;
    bVar6 = vss_pulse_prev;
    if (bVar2 == bVar6) {
      uVar3 = DAT_00fd4c;
      if ((uVar3 & 2) == 0) {
        vss_edge_cnt = 0;
      }
      else {
        uVar3 = P2;
        if ((uVar3 & 0x40) == 0) {
          uVar3 = DAT_00fd4c;
          DAT_00fd4c = uVar3 & 0xfffd;
          vss_edge_cnt = 0;
        }
        else {
          cVar1 = vss_edge_cnt;
          vss_edge_cnt = cVar1 + '\x01';
          cVar1 = vss_edge_cnt;
          if (cVar1 == '\x02') {
            uVar3 = DAT_00fd4c;
            DAT_00fd4c = uVar3 & 0xfffd;
            vss_edge_cnt = 0;
            uVar3 = DAT_00fd4c;
            if ((uVar3 & 4) == 0) {
              uVar3 = DAT_00fd4c;
              DAT_00fd4c = uVar3 | 4;
            }
            else {
              uVar3 = DAT_00fd8c;
              if ((uVar3 & 0x80) == 0) {
                uVar3 = DAT_00fd4a;
                DAT_00fd4a = uVar3 | 0x800;
                vss_present_timer = vss_present_hold_reload;
                vss_edge_count = 0;
                uVar3 = DAT_00fd4c;
                DAT_00fd4c = uVar3 | 8;
              }
            }
          }
        }
      }
    }
    else {
      uVar3 = DAT_00fd4c;
      DAT_00fd4c = uVar3 & 0xfffd;
      vss_edge_cnt = 0;
      uVar3 = DAT_00fd4a;
      if ((((uVar3 & 0x800) == 0) && (uVar3 = DAT_00fd8c, (uVar3 & 0x80) == 0)) &&
         (uVar3 = boot_mode_bits, (uVar3 & 0x400) == 0)) {
        vss_speed_raw = 0;
        vss_edge_count = 0;
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 & 0xfff7;
        bVar6 = vss_pulse_prev;
        if ((((ushort)bVar2 - (ushort)bVar6 == 1) ||
            ((bVar2 == 0 && (cVar1 = vss_pulse_prev, cVar1 == -1)))) &&
           (uVar3 = P2, (uVar3 & 0x40) != 0)) {
          vss_edge_cnt = 1;
          uVar3 = DAT_00fd4c;
          DAT_00fd4c = uVar3 | 2;
        }
      }
      else {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 | 4;
        vss_present_timer = vss_present_hold_reload;
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 | 8;
        uVar3 = DAT_00fd8c;
        if ((uVar3 & 0x80) == 0) {
          uVar3 = DAT_00fd4a;
          DAT_00fd4a = uVar3 | 0x800;
        }
      }
    }
    vss_pulse_prev = bVar2;
  }
  bVar6 = knk_oct_options & 0x80;
  if ((knk_oct_options & 0x80) == 0) {
    uVar3 = DAT_00fd4a;
    DAT_00fd4a = uVar3 & 0xefff;
  }
  else {
    uVar3 = eng_throttle_flags;
    uVar5 = io_p2_debounced;
    uVar4 = eng_throttle_flags;
    eng_throttle_flags = uVar4 & 0xfffd | ((uVar5 & 0x20) >> 5) << 1;
    if (((uVar3 & 2) == 2) &&
       ((bVar6 = vss_nv_ratio, vss_nv_gear_thr < bVar6 || (uVar3 = DAT_00fd8c, (uVar3 & 0x80) != 0))
       )) {
      uVar3 = DAT_00fd4a;
      DAT_00fd4a = uVar3 | 0x1000;
      uVar3 = DAT_00fdd6;
      DAT_00fdd6 = uVar3 | 2;
      uVar3 = status_fd7a;
      status_fd7a = uVar3 | 2;
    }
    else {
      uVar3 = eng_throttle_flags;
      if ((uVar3 & 2) == 0) {
        uVar3 = DAT_00fd4a;
        DAT_00fd4a = uVar3 & 0xefff;
      }
      else {
        bVar6 = vss_nv_ratio;
        if (bVar6 <= vss_nv_gear_off_thr) {
          uVar3 = DAT_00fd4a;
          DAT_00fd4a = uVar3 & 0xefff;
        }
      }
    }
  }
  return bVar6;
}



//////// vss_gear_task @ 13c596  size 20
// callers: 1394d8

/* [high/b35] 100ms VSS task: vss_speed_calc (wired, !opt bit6) then vss_gear_detect */

void vss_gear_task(void)

{
  if ((immo_option_byte & 0x40) == 0) {
    vss_speed_calc();
  }
  vss_gear_detect();
  return;
}



//////// vss_nv_ratio @ 13c5aa  size 410
// callers: 12a98c

/* WARNING: Removing unreachable block (ram,0x13c6fa) */
/* [med/b35] E282 = filtered RPM/speed ratio (network speed path, dormant unless opt bit6) */

void vss_nv_ratio(void)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  short sVar9;
  uint uVar10;
  ushort uVar11;
  int iVar12;
  
  cVar2 = vss_speed;
  if (cVar2 == '\0') {
    uVar11 = DAT_00fd4a;
    DAT_00fd4a = uVar11 & 0xf7ff;
  }
  else {
    uVar11 = DAT_00fd4a;
    DAT_00fd4a = uVar11 | 0x800;
  }
  uVar11 = DAT_00fd8c;
  if (((uVar11 & 0x80) == 0) && (uVar11 = DAT_00fd4a, (uVar11 & 0x800) != 0)) {
    uVar11 = crank_rpm_word;
    uVar1 = vss_can_speed_raw;
    if ((short)((uint)uVar11 * (uint)vss_nv_ratio_scale >> 0x10) == 0 &&
        (ushort)((uint)uVar11 * (uint)vss_nv_ratio_scale) < uVar1) {
      vss_nv_ratio_inst = 0;
    }
    else {
      uVar11 = crank_rpm_word;
      uVar5 = vss_can_speed_raw;
      uVar11 = lib_div_u32_u16_sat((short)((uint)uVar11 * (uint)vss_nv_ratio_scale),
                                   (short)((uint)uVar11 * (uint)vss_nv_ratio_scale >> 0x10),uVar5);
      if (uVar11 < 0x100) {
        vss_nv_ratio_inst = (char)uVar11;
      }
      else {
        vss_nv_ratio_inst = 0xff;
      }
    }
    uVar5 = vss_nv_ratio_filt_z1;
    vss_nv_ratio_filt_z2 = uVar5;
    uVar5 = vss_nv_ratio_filt;
    vss_nv_ratio_filt_z1 = uVar5;
    bVar4 = vss_nv_ratio_z2;
    vss_nv_filt_acc0 = (short)((uint)vss_nv_filt_c0 * (uint)bVar4);
    DAT_00e5a8 = (short)((uint)vss_nv_filt_c0 * (uint)bVar4 >> 0x10);
    uVar1 = vss_nv_ratio_filt_z1;
    uVar11 = (ushort)((uint)vss_nv_filt_c1 * (uint)uVar1);
    uVar1 = (ushort)((uint)vss_nv_filt_c1 * (uint)uVar1 >> 0x10);
    vss_nv_filt_acc1 = uVar11;
    DAT_00e5ac = uVar1;
    uVar6 = vss_nv_ratio_filt_z2;
    uVar10 = (uint)vss_nv_filt_c2 * (uint)uVar6 >> 1;
    vss_nv_filt_acc2 = (short)uVar10;
    DAT_00e5b0 = (short)(uVar10 >> 0x10);
    uVar6 = vss_nv_filt_acc2;
    uVar8 = DAT_00e5b0;
    if (uVar1 < uVar8 || uVar1 == uVar8 && uVar11 < uVar6) {
      uVar5 = vss_nv_filt_acc2;
      uVar5 = DAT_00e5b0;
      uVar5 = vss_nv_filt_acc1;
      uVar5 = DAT_00e5ac;
      uVar5 = vss_nv_filt_acc0;
      uVar5 = DAT_00e5a8;
      iVar12 = lib_div_s32();
    }
    else {
      uVar1 = vss_nv_filt_acc1;
      sVar7 = DAT_00e5ac;
      uVar6 = vss_nv_filt_acc2;
      sVar9 = DAT_00e5b0;
      uVar11 = (sVar7 - sVar9) - (ushort)(uVar1 < uVar6);
      uVar1 = uVar1 - uVar6 >> 7 | uVar11 * 0x200;
      uVar6 = vss_nv_filt_acc0;
      sVar7 = DAT_00e5a8;
      uVar11 = (uVar11 >> 7) + sVar7 + (ushort)CARRY2(uVar1,uVar6);
      iVar12 = CONCAT22(uVar11 >> 8,uVar1 + uVar6 >> 8 | uVar11 * 0x100);
    }
    if (iVar12 < 1) {
      vss_nv_ratio_filt = 0;
    }
    else if ((iVar12 < 0) || (iVar12 < 0x10000)) {
      vss_nv_ratio_filt = (short)iVar12;
    }
    else {
      vss_nv_ratio_filt = 0xffff;
    }
    uVar5 = vss_nv_ratio_filt;
    vss_nv_ratio = (char)((ushort)uVar5 >> 8);
    uVar3 = vss_nv_ratio_z1;
    vss_nv_ratio_z2 = uVar3;
    uVar3 = vss_nv_ratio_inst;
    vss_nv_ratio_z1 = uVar3;
  }
  else {
    vss_nv_ratio = 0xff;
  }
  return;
}



//////// vss_plausibility @ 13c744  size 320
// callers: 13951c

/* [med/b35] VSS plausibility vs RPM/load, counters E287/E288, DTC 8 */

ushort vss_plausibility(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte extraout_RL4;
  char extraout_RL4_00;
  byte bVar5;
  byte extraout_RL4_01;
  char extraout_RL4_02;
  undefined2 in_r4;
  ushort uVar6;
  undefined1 uVar7;
  undefined1 extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 extraout_RH4_01;
  undefined1 extraout_RH4_02;
  undefined1 extraout_RH4_03;
  bool bVar8;
  
  uVar6 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff40;
  if ((immo_option_byte & 0x40) != 0) {
    return uVar6;
  }
  bVar8 = false;
  uVar7 = (undefined1)(uVar6 >> 8);
  bVar5 = eng_speed_rpm32;
  if (((vss_plaus_rpm32_lo < bVar5) && (bVar5 = eng_speed_rpm32, bVar5 < vss_plaus_rpm32_hi)) &&
     (bVar5 = sens_map, vss_plaus_map_min < bVar5)) {
    uVar6 = load_map_ref;
    lib_absdiff_u8(bVar5,uVar6 >> 8);
    uVar7 = extraout_RH4;
    if (((vss_plaus_rpm_diff <= extraout_RL4) || (uVar6 = DAT_00fd8c, (uVar6 & 0x2000) != 0)) ||
       (uVar6 = DAT_00fd8c, (uVar6 & 0x1000) != 0)) goto LAB_13c7ae;
    bVar5 = vss_speed_raw;
    if (bVar5 < vss_plaus_speed_min) {
      vss_plaus_counter_inc(0xe2b5,vss_plaus_cnt_a_lim);
      uVar7 = extraout_RH4_00;
      if (extraout_RL4_00 != '\0') {
        uVar6 = DAT_00fd4a;
        DAT_00fd4a = uVar6 | 0x8000;
      }
    }
    else {
      bVar8 = true;
    }
  }
  else {
LAB_13c7ae:
    vss_plaus_cnt_a = 0;
  }
  uVar6 = DAT_00fd8c;
  if ((((uVar6 & 0x1000) == 0) && (uVar6 = eng_throttle_flags, (uVar6 & 0x20) != 0)) &&
     ((uVar6 = DAT_00fd8c, (uVar6 & 0x2000) == 0 && (uVar6 = eng_throttle_flags, (uVar6 & 1) == 0)))
     ) {
    uVar7 = sens_map_obd;
    uVar2 = load_baro_inv;
    bVar5 = lib_add_u8_sat(uVar7,uVar2);
    uVar7 = eng_speed_rpm32;
    lib_interp1d_u8_equidistant((short)&vss_plaus_load_curve,0x5dac,uVar7);
    uVar7 = extraout_RH4_01;
    if (bVar5 < extraout_RL4_01) {
      cVar1 = vss_speed_raw;
      if (cVar1 == '\0') {
        cVar1 = sens_map_obd;
        if ((cVar1 != '\0') &&
           (vss_plaus_counter_inc(0xe2b6,vss_plaus_cnt_b_lim), uVar7 = extraout_RH4_02,
           extraout_RL4_02 != '\0')) {
          uVar6 = DAT_00fd4c;
          DAT_00fd4c = uVar6 | 1;
        }
      }
      else {
        bVar8 = true;
      }
      goto LAB_13c810;
    }
  }
  vss_plaus_cnt_b = 0;
LAB_13c810:
  if (bVar8) {
    uVar6 = DAT_00fd4a;
    if ((uVar6 & 0x4000) != 0) {
      uVar6 = DAT_00fd4a;
      DAT_00fd4a = uVar6 & 0xbfff;
      uVar6 = DAT_00fd4a;
      DAT_00fd4a = uVar6 & 0xdfff;
      dtc2_set_clear_fault(0,8,0);
      uVar6 = DAT_00fd4a;
      DAT_00fd4a = uVar6 | 0x800;
      uVar7 = vss_speed_raw;
      vss_speed = uVar7;
      uVar6 = DAT_00fd4a;
      DAT_00fd4a = uVar6 & 0x7fff;
      uVar6 = DAT_00fd4c;
      DAT_00fd4c = uVar6 & 0xfffe;
      uVar7 = extraout_RH4_03;
    }
    vss_plaus_cnt_a = 0;
    vss_plaus_cnt_b = 0;
  }
  cVar1 = vss_present_timer;
  if (cVar1 == '\0') {
    vss_speed_raw = 0;
    vss_speed = 0;
    vss_nv_ratio = 0xff;
    uVar6 = DAT_00fd4a;
    DAT_00fd4a = uVar6 & 0xf7ff;
    vss_edge_count = 0;
    DAT_00f6f9 = 0;
    vss_pulse_prev = 0;
    uVar6 = DAT_00fd4c;
    DAT_00fd4c = uVar6 & 0xfff7;
  }
  else {
    uVar6 = DAT_00fd8c;
    if ((uVar6 & 0x80) != 0) {
      vss_speed = 0;
      vss_nv_ratio = 0xff;
      uVar6 = DAT_00fd4a;
      DAT_00fd4a = uVar6 & 0xf7ff;
    }
  }
  bVar5 = vss_speed;
  if (vss_speed_valid_thr < bVar5) {
    uVar6 = DAT_00fdd6;
    DAT_00fdd6 = uVar6 | 1;
  }
  uVar3 = status_fd7a;
  uVar4 = DAT_00fdd6;
  uVar6 = status_fd7a;
  status_fd7a = uVar6 & 0xff7f | (uVar4 & 1) << 7;
  return CONCAT11(uVar7,bVar5);
}



//////// vss_speed_calc @ 13c884  size 386
// callers: 13c596

/* [med/b35] vehicle speed E284/E281 and N/V ratio E282 from wired VSS (CC6 period) */

ushort vss_speed_calc(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort extraout_r2;
  ushort extraout_r2_00;
  byte bVar8;
  byte bVar9;
  ushort uVar10;
  bool bVar11;
  uint uVar12;
  
  bVar8 = vss_fault_hold;
  uVar10 = (ushort)bVar8;
  if (bVar8 == 0) {
    hw_cc6_int_enable();
    bVar8 = vss_edge_count;
    uVar10 = (ushort)bVar8;
    if ((8 < bVar8) && (uVar7 = DAT_00fd4c, (uVar7 & 8) != 0)) {
      uVar10 = crank_cc6_period;
      if (uVar10 < vss_cc6_period_min) {
        bVar8 = vss_timeout_cnt;
        uVar10 = (ushort)bVar8;
        if (bVar8 < vss_timeout_limit) {
          cVar5 = vss_timeout_cnt;
          vss_timeout_cnt = cVar5 + '\x01';
        }
        else {
          hw_cc6_int_disable();
          uVar10 = DAT_00fd8c;
          if ((uVar10 & 0x80) == 0) {
            vss_speed_raw = 0;
          }
          dtc2_set_clear_fault(1,8,0);
          uVar10 = (ushort)vss_fault_hold_reload;
          vss_fault_hold = vss_fault_hold_reload;
          uVar7 = DAT_00fd4a;
          DAT_00fd4a = uVar7 | 0x2000;
          uVar7 = DAT_00fd4a;
          DAT_00fd4a = uVar7 & 0xbfff;
          vss_speed = 0;
          uVar7 = DAT_00fd4a;
          DAT_00fd4a = uVar7 & 0xf7ff;
          vss_nv_ratio = 0xff;
          uVar7 = DAT_00fd4c;
          DAT_00fd4c = uVar7 & 0xfff7;
        }
      }
      else {
        bVar11 = false;
        uVar7 = DAT_00fd8c;
        if ((((uVar7 & 0x80) == 0) && (uVar7 = DAT_00fd4a, (uVar7 & 0x2000) == 0)) ||
           (uVar7 = DAT_00fd4a, (uVar7 & 0x4000) != 0)) {
          vss_sample_cnt = 0;
          bVar11 = true;
        }
        else {
          cVar5 = vss_sample_cnt;
          vss_sample_cnt = cVar5 + '\x01';
          bVar8 = vss_sample_cnt;
          uVar10 = (ushort)bVar8;
          if (bVar8 == 2) {
            vss_sample_cnt = 0;
            uVar7 = DAT_00fd4a;
            DAT_00fd4a = uVar7 | 0x4000;
            bVar11 = true;
          }
        }
        if (bVar11) {
          uVar6 = crank_cc6_period;
          uVar12 = lib_mul32();
          uVar10 = (ushort)uVar12;
          vss_speed_raw = (char)(uVar12 / extraout_r2 >> 8);
          uVar7 = DAT_00fd8c;
          if ((uVar7 & 0x80) == 0) {
            uVar6 = crank_cc6_period;
            uVar6 = crank_cc6_eng_ref;
            uVar12 = lib_mul32();
            uVar10 = (ushort)uVar12;
            vss_nv_ratio = (char)(uVar12 / extraout_r2_00 >> 8);
          }
        }
        else {
          vss_speed_raw = 0;
        }
      }
      vss_edge_count = 0;
    }
  }
  uVar7 = DAT_00fd8c;
  if ((uVar7 & 0x80) == 0) {
    uVar1 = vss_speed;
    bVar8 = lib_interp1d_u8_equidistant((short)&vss_speed_ratelimit_curve,0x5dac,uVar1);
    uVar1 = vss_speed;
    uVar3 = vss_speed_raw;
    bVar9 = lib_absdiff_u8(uVar1,uVar3);
    if (bVar8 < bVar9) {
      bVar4 = vss_speed_raw;
      bVar9 = vss_speed;
      bVar2 = vss_speed;
      if (bVar4 == bVar2 || bVar4 < bVar9) {
        uVar1 = vss_speed;
        uVar10 = lib_sub_u8_floor0(uVar1,bVar8);
        vss_speed = (char)uVar10;
      }
      else {
        uVar1 = vss_speed;
        uVar10 = lib_add_u8_sat(uVar1,bVar8);
        vss_speed = (char)uVar10;
      }
    }
    else {
      bVar8 = vss_speed_raw;
      uVar10 = (ushort)bVar8;
      vss_speed = bVar8;
    }
  }
  else {
    vss_speed = 0;
  }
  return uVar10;
}



//////// vss_gear_detect @ 13ca06  size 254
// callers: 13c596

/* [med/b35] gear index E2C9 from N/V ratio via 6-entry table 0x22DE (table empty in this cal) */

ushort vss_gear_detect(void)

{
  byte *pbVar1;
  byte bVar2;
  byte *pbVar3;
  byte bVar4;
  char cVar5;
  undefined1 uVar6;
  byte extraout_RL4;
  byte bVar7;
  ushort uVar8;
  byte bVar9;
  undefined1 uVar10;
  ushort uVar11;
  
  bVar9 = vss_nv_ratio;
  if (vss_gear_band_sel < bVar9) {
    bVar9 = vss_gear_band_hi2;
    uVar10 = vss_gear_band_lo2;
  }
  else {
    bVar9 = vss_gear_band_hi1;
    uVar10 = vss_gear_band_lo1;
  }
  cVar5 = vss_nv_ratio;
  if (cVar5 != -1) {
    uVar6 = vss_nv_ratio_held;
    lib_absdiff_u8(uVar6,cVar5);
    if (extraout_RL4 <= bVar9) {
      bVar9 = trans_gear_index;
      if (bVar9 != 0) {
        return (ushort)bVar9;
      }
      bVar9 = idle_target_rpm32;
      bVar4 = eng_speed_rpm32;
      if ((ushort)bVar4 <= (ushort)bVar9 + (ushort)vss_gear_idle_margin) {
        bVar9 = vss_nv_ratio;
        vss_nv_ratio_held = bVar9;
        vss_gear_debounce = vss_gear_debounce_init;
        return (ushort)bVar9;
      }
      cVar5 = vss_gear_debounce;
      if (cVar5 != '\0') {
        vss_gear_debounce = cVar5 - 1U;
        return (ushort)(byte)(cVar5 - 1U);
      }
      bVar9 = 0;
      uVar11 = 0;
      uVar6 = vss_nv_ratio;
      bVar7 = lib_add_u8_sat(uVar6,uVar10);
      uVar6 = vss_nv_ratio;
      uVar8 = lib_sub_u8_floor0(uVar6,uVar10);
      bVar4 = (byte)uVar8;
      while ((bVar9 < 6 && (uVar8 = uVar11, (char)uVar11 == '\0'))) {
        vss_gear_idx = bVar9;
        uVar8 = (ushort)bVar9;
        pbVar3 = (byte *)((short)&vss_gear_table + uVar8);
        pbVar1 = pbVar3;
        if ((bVar4 == *pbVar1 || bVar4 < *pbVar1) &&
           (bVar2 = *(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x108000), uVar8 = (ushort)bVar2,
           bVar2 <= bVar7)) {
          bVar2 = vss_nv_ratio;
          uVar8 = (ushort)bVar2;
          vss_nv_ratio_held = bVar2;
          uVar11 = 1;
          if (bVar9 == 0) {
            trans_gear_index = 6;
          }
          else {
            trans_gear_index = bVar9;
          }
        }
        else {
          bVar9 = bVar9 + 1;
        }
      }
      if (bVar9 == 6) {
        vss_gear_debounce = vss_gear_debounce_init;
        return (ushort)vss_gear_debounce_init;
      }
      return uVar8;
    }
  }
  bVar9 = vss_nv_ratio;
  vss_nv_ratio_held = bVar9;
  vss_gear_debounce = vss_gear_debounce_init;
  trans_gear_index = 0;
  return (ushort)bVar9;
}



//////// vss_plaus_counter_inc @ 13cb04  size 56
// callers: 13c744

/* [med/b35] increment RAM counter at arg (E287/E288), trip DTC 8 at limit; decompiler flash addr is
   DPP artifact */

undefined1 vss_plaus_counter_inc(ushort param_1,undefined2 param_2)

{
  ushort uVar1;
  undefined1 uVar2;
  
  *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) =
       *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + '\x01';
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) < (byte)param_2) {
    uVar2 = 0;
  }
  else {
    uVar1 = DAT_00fd8c;
    if ((uVar1 & 0x80) == 0) {
      vss_speed_raw = 0;
    }
    dtc2_set_clear_fault(1,8,0,param_2);
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000) = 0;
    uVar2 = 1;
  }
  return uVar2;
}



//////// out_altmode_p73 @ 13cb3c  size 50
// callers: 13ccb0 13cb80

/* [low/b35] drive P7.3 output from FD72.11 (gated FD38.7/FD60.4/.5); opt bit7 uses F8E4.6/FD8E.8 */

ushort out_altmode_p73(void)

{
  ushort uVar1;
  undefined2 in_r4;
  ushort uVar2;
  
  uVar2 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff80;
  if ((immo_option_byte & 0x80) == 0) {
    uVar1 = DAT_00fd32;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = DAT_00fd6e;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = DAT_00fd5a;
        DAT_00fd5a = uVar1 | 0x400;
        uVar1 = DAT_00fd5a;
        if ((uVar1 & 0x200) == 0) {
          uVar1 = P7;
          P7 = uVar1 | 8;
          return uVar2;
        }
      }
      else {
        uVar1 = DAT_00fd5a;
        DAT_00fd5a = uVar1 & 0xfbff;
        uVar1 = DAT_00fd5a;
        if ((uVar1 & 0x200) == 0) {
          uVar1 = P7;
          P7 = uVar1 & 0xfff7;
          return uVar2;
        }
      }
    }
  }
  else {
    uVar2 = 0x40;
    uVar1 = out_driver_fault;
    out_driver_fault = uVar1 | 0x40;
    uVar1 = DAT_00fd8a;
    DAT_00fd8a = uVar1 | 0x100;
  }
  return uVar2;
}



//////// ign_altmode_reset_trampoline1 @ 13cb6e  size 6
// callers: 12c516

/* [high/b35] trampoline -> ign_altmode_reset (reset list 12c90c) */

void ign_altmode_reset_trampoline1(void)

{
  ign_altmode_reset();
  return;
}



//////// ign_altmode_reset_trampoline2 @ 13cb74  size 6
// callers: 12c3ca

/* [high/b35] trampoline -> ign_altmode_reset (reset list 12c7c0) */

void ign_altmode_reset_trampoline2(void)

{
  ign_altmode_reset();
  return;
}



//////// ign_altmode_reset_trampoline3 @ 13cb7a  size 6
// callers: 12c5e8

/* [high/b35] trampoline -> ign_altmode_reset (reset list 12c9d6) */

void ign_altmode_reset_trampoline3(void)

{
  ign_altmode_reset();
  return;
}



//////// ign_altmode_switch @ 13cb80  size 288
// callers: 139484

/* [med/b35] dormant (cal 0x33E.0=0) staged switch to alt spark/fuel maps FD50.8/9 via timer E290;
   not knock */

void ign_altmode_switch(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  byte bVar6;
  
  if ((cfg_opt_013b & 1) == 0) {
    uVar3 = DAT_00fd4c;
    DAT_00fd4c = uVar3 & 0xff7f;
    ign_altmode_timer = 0;
    uVar3 = DAT_00fd6e;
    DAT_00fd6e = uVar3 & 0xf7ff;
    uVar3 = DAT_00fd4c;
    DAT_00fd4c = uVar3 & 0xffdf;
    uVar3 = DAT_00fd4c;
    DAT_00fd4c = uVar3 & 0xffef;
    uVar3 = DAT_00fd4c;
    DAT_00fd4c = uVar3 & 0xffbf;
  }
  else {
    uVar5 = load_baro_inv;
    uVar4 = lib_sub_u8_floor0(0xff,uVar5);
    uVar5 = sens_map;
    uVar5 = lib_div_u16_q8(uVar5,uVar4);
    ign_altmode_load = uVar5;
    lib_axis_search_u8_y(0x5dc5,uVar5);
    uVar2 = crank_rpm_x8;
    lib_axis_search_u16_x((short)&ign_altmode_rpm_axis,uVar2);
    bVar6 = lib_interp2d_u8((short)&ign_altmode_enable_map);
    uVar3 = DAT_00fd4c;
    if ((uVar3 & 0x80) == 0) {
      uVar3 = sys_mode_fd1e;
      if (((((uVar3 & 1) != 0) && (bVar1 = sens_coolant, ign_altmode_params < bVar1)) &&
          (uVar3 = DAT_00fd4a, (uVar3 & 0x1000) == 0)) &&
         ((uVar3 = adc_batt_filt, ign_altmode_batt_min < uVar3 && (DAT_10a23d < bVar6)))) {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 | 0x80;
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 | 0x40;
        ign_altmode_timer = 0;
      }
    }
    else {
      bVar1 = sens_coolant;
      if (((bVar1 < ign_altmode_params) || (uVar3 = adc_batt_filt, uVar3 < ign_altmode_batt_min)) ||
         ((uVar3 = DAT_00fd4a, (uVar3 & 0x1000) != 0 || (bVar6 < DAT_10a23e)))) {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 & 0xff7f;
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 | 0x40;
        ign_altmode_timer = 0;
      }
    }
    uVar3 = DAT_00fd4c;
    if ((uVar3 & 0x80) == 0) {
      bVar6 = ign_altmode_timer;
      if (DAT_10a237 < bVar6) {
        uVar3 = DAT_00fd6e;
        DAT_00fd6e = uVar3 & 0xf7ff;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a238 < bVar6) {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 & 0xffef;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a239 < bVar6) {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 & 0xffdf;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a23f < bVar6) {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 & 0xffbf;
      }
    }
    else {
      bVar6 = ign_altmode_timer;
      if (DAT_10a23a < bVar6) {
        uVar3 = DAT_00fd6e;
        DAT_00fd6e = uVar3 | 0x800;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a23b < bVar6) {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 | 0x10;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a23c < bVar6) {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 | 0x20;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a240 < bVar6) {
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 & 0xffbf;
      }
    }
  }
  out_altmode_p73();
  return;
}



//////// ign_altmode_timer_tick @ 13cca0  size 16
// callers: 139148

/* [high/b35] E290 += 1 (saturating) */

void ign_altmode_timer_tick(void)

{
  undefined1 uVar1;
  
  uVar1 = ign_altmode_timer;
  uVar1 = lib_add_u8_sat(uVar1,1);
  ign_altmode_timer = uVar1;
  return;
}



//////// ign_altmode_reset @ 13ccb0  size 20
// callers: 13cb7a 13cb6e 13cb74

/* [high/ignition] clears FD50.8/9/A/B, FD72.B, E290 */

void ign_altmode_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xff7f;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xffef;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xffdf;
  uVar1 = DAT_00fd6e;
  DAT_00fd6e = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xffbf;
  ign_altmode_timer = 0;
  out_altmode_p73();
  return;
}



//////// vss_aux_chan_enable @ 13ccc4  size 164
// callers: 12c3ca

/* [low/b36] enable aux-speed capture channel (CC4/20/30) at power-on, gated by ac_option_bits.0 */

byte vss_aux_chan_enable(void)

{
  byte bVar1;
  ushort uVar2;
  byte extraout_RL5;
  byte extraout_RL5_00;
  byte bVar3;
  
  if (((ac_option_bits & 1) == 0) || (bVar3 = vss_aux_flags, (bVar3 & 2) != 0)) {
    bVar3 = vss_aux_flags;
    vss_aux_flags = bVar3 & 0xfb;
    bVar1 = vss_aux_flags;
    bVar3 = ac_option_bits & 1;
    if (bVar3 == 0) {
      vss_aux_flags = bVar1 & 0xbf;
      freqcap_cc20_stop();
      uVar2 = DAT_00fdd6;
      DAT_00fdd6 = uVar2 & 0xfff7;
      freqcap_cc4_stop();
      uVar2 = DAT_00fdd6;
      DAT_00fdd6 = uVar2 & 0xfffb;
      freqcap_cc30_stop();
      bVar3 = vss_aux_flags;
      vss_aux_flags = bVar3 & 0xfd;
      bVar3 = extraout_RL5_00;
    }
  }
  else {
    vss_aux_detect_reset();
    freqcap_cc20_stop();
    freqcap_cc4_stop();
    freqcap_cc30_stop();
    bVar3 = extraout_RL5;
  }
  bVar1 = vss_aux_flags;
  if ((bVar1 & 0x40) == 0) {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 & 0xdf;
  }
  else {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 | 0x20;
  }
  uVar2 = DAT_00fdd6;
  if ((uVar2 & 8) == 0) {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 & 0xef;
  }
  else {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 | 0x10;
  }
  uVar2 = DAT_00fdd6;
  if ((uVar2 & 4) == 0) {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 & 0x7f;
  }
  else {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 | 0x80;
  }
  return bVar3;
}



//////// vss_aux_init @ 13cd68  size 244
// callers: 12c516

/* [low/b36] init aux-speed detection state and select active capture channel from FDD6 bits */

void vss_aux_init(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  byte bVar7;
  
  uVar2 = crank_freq_ring_idx;
  vss_aux_ring_rd_idx = uVar2;
  vss_aux_period_prev = 0xffff;
  vss_aux_period = 0xffff;
  vss_aux_period_var = 0;
  vss_aux_var_filt = 0;
  vss_aux_sample_timer = 0;
  vss_aux_var_fault_timer = 0;
  uVar3 = DAT_00fd4c;
  DAT_00fd4c = uVar3 & 0xfdff;
  uVar3 = DAT_00fd4c;
  DAT_00fd4c = uVar3 & 0xfeff;
  uVar5 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar6 = PSW;
  uVar3 = DAT_00fdd6;
  uVar4 = DAT_00fdd6;
  bVar7 = (byte)(((uVar6 & 0x40) >> 6) << 2) | (byte)(((uVar3 & 8) >> 3) << 1) |
          (byte)((uVar4 & 4) >> 2);
  freqcap_cc4_stop();
  freqcap_cc20_stop();
  freqcap_cc30_stop();
  if (bVar7 == 1) {
    freqcap_cc30_start();
  }
  else if (bVar7 == 2) {
    freqcap_cc4_start();
  }
  else if (bVar7 == 4) {
    freqcap_cc20_start();
  }
  else {
    bVar7 = 0;
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 & 0xbf;
    uVar3 = DAT_00fdd6;
    DAT_00fdd6 = uVar3 & 0xfff7;
    uVar3 = DAT_00fdd6;
    DAT_00fdd6 = uVar3 & 0xfffb;
  }
  if (bVar7 == 0) {
    bVar7 = vss_aux_flags;
    vss_aux_flags = bVar7 & 0xfd;
  }
  else {
    bVar7 = vss_aux_flags;
    vss_aux_flags = bVar7 | 2;
  }
  bVar7 = vss_aux_flags;
  if ((bVar7 & 0x40) == 0) {
    bVar7 = vss_aux_flags;
    vss_aux_flags = bVar7 & 0xdf;
  }
  else {
    bVar7 = vss_aux_flags;
    vss_aux_flags = bVar7 | 0x20;
  }
  uVar3 = DAT_00fdd6;
  if ((uVar3 & 8) == 0) {
    bVar7 = vss_aux_flags;
    vss_aux_flags = bVar7 & 0xef;
  }
  else {
    bVar7 = vss_aux_flags;
    vss_aux_flags = bVar7 | 0x10;
  }
  uVar3 = DAT_00fdd6;
  if ((uVar3 & 4) == 0) {
    bVar7 = vss_aux_flags;
    vss_aux_flags = bVar7 & 0x7f;
  }
  else {
    bVar7 = vss_aux_flags;
    vss_aux_flags = bVar7 | 0x80;
  }
  return;
}



//////// vss_aux_disable @ 13ce5c  size 126
// callers: 138da6

/* [low/b36] disable all three aux-speed capture channels (shutdown list) */

void vss_aux_disable(undefined2 param_1)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fdd6;
  DAT_00fdd6 = uVar2 & 0xfffb;
  uVar2 = DAT_00fdd6;
  DAT_00fdd6 = uVar2 & 0xfff7;
  bVar1 = vss_aux_flags;
  vss_aux_flags = bVar1 & 0xbf;
  bVar1 = vss_aux_flags;
  vss_aux_flags = bVar1 & 0xfd;
  freqcap_cc4_stop(param_1);
  freqcap_cc20_stop();
  freqcap_cc30_stop();
  if ((ac_option_bits & 1) != 0) {
    vss_aux_detect_reset();
  }
  bVar1 = vss_aux_flags;
  if ((bVar1 & 0x40) == 0) {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 & 0xdf;
  }
  else {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 | 0x20;
  }
  uVar2 = DAT_00fdd6;
  if ((uVar2 & 8) == 0) {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 & 0xef;
  }
  else {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 | 0x10;
  }
  uVar2 = DAT_00fdd6;
  if ((uVar2 & 4) == 0) {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 & 0x7f;
  }
  else {
    bVar1 = vss_aux_flags;
    vss_aux_flags = bVar1 | 0x80;
  }
  return;
}



//////// vss_aux_scan_task @ 13ceda  size 294
// callers: 1394d8

/* [med/b36] 100 ms driver that steps the aux-speed channel-detection state machine */

void vss_aux_scan_task(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  bVar2 = vss_aux_flags;
  if ((bVar2 & 4) != 0) {
    bVar2 = vss_aux_flags;
    vss_aux_flags = bVar2 & 0xf7;
    bVar2 = vss_aux_flags;
    vss_aux_flags = bVar2 & 0xfe;
    cVar1 = vss_aux_chan_idx;
    if (cVar1 == '\0') {
      cVar1 = vss_aux_chan_active;
      if (cVar1 != '\0') {
        freqcap_cc30_start();
        vss_aux_chan_active = 0;
      }
      vss_aux_plausibility();
      uVar3 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar4 = PSW;
      uVar3 = DAT_00fdd6;
      DAT_00fdd6 = uVar3 & 0xfffb | ((uVar4 & 0x40) >> 6) << 2;
      bVar2 = vss_aux_flags;
      if ((bVar2 & 1) != 0) {
        freqcap_cc30_stop();
      }
    }
    else if (cVar1 == '\x01') {
      cVar1 = vss_aux_chan_active;
      if (cVar1 != '\x01') {
        freqcap_cc20_start();
        vss_aux_chan_active = 1;
      }
      vss_aux_plausibility();
      bVar2 = vss_aux_flags;
      if ((bVar2 & 8) == 0) {
        bVar2 = vss_aux_flags;
        vss_aux_flags = bVar2 & 0xbf;
      }
      else {
        bVar2 = vss_aux_flags;
        vss_aux_flags = bVar2 | 0x40;
      }
      bVar2 = vss_aux_flags;
      if ((bVar2 & 1) != 0) {
        freqcap_cc20_stop();
      }
    }
    else if (cVar1 == '\x02') {
      cVar1 = vss_aux_chan_active;
      if (cVar1 != '\x02') {
        freqcap_cc4_start();
        vss_aux_chan_active = 2;
      }
      vss_aux_plausibility();
      uVar3 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar4 = PSW;
      uVar3 = DAT_00fdd6;
      DAT_00fdd6 = uVar3 & 0xfff7 | ((uVar4 & 0x40) >> 6) << 3;
      bVar2 = vss_aux_flags;
      if ((bVar2 & 1) != 0) {
        freqcap_cc4_stop();
      }
    }
    else {
      vss_aux_chan_idx = 0;
      vss_aux_settle_cnt = 0;
      vss_aux_chan_active = 0xff;
    }
  }
  bVar2 = vss_aux_flags;
  if ((bVar2 & 0x40) == 0) {
    bVar2 = vss_aux_flags;
    vss_aux_flags = bVar2 & 0xdf;
  }
  else {
    bVar2 = vss_aux_flags;
    vss_aux_flags = bVar2 | 0x20;
  }
  uVar3 = DAT_00fdd6;
  if ((uVar3 & 8) == 0) {
    bVar2 = vss_aux_flags;
    vss_aux_flags = bVar2 & 0xef;
  }
  else {
    bVar2 = vss_aux_flags;
    vss_aux_flags = bVar2 | 0x10;
  }
  uVar3 = DAT_00fdd6;
  if ((uVar3 & 4) == 0) {
    bVar2 = vss_aux_flags;
    vss_aux_flags = bVar2 & 0x7f;
  }
  else {
    bVar2 = vss_aux_flags;
    vss_aux_flags = bVar2 | 0x80;
  }
  return;
}



//////// vss_aux_signal_monitor @ 13d000  size 522
// callers: 13932a

/* [med/b36] 8 ms: process captured aux-speed periods, compute variation, set/clear DTC 0xB */

ushort vss_aux_signal_monitor(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  char cVar4;
  undefined1 extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 extraout_RH4_01;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined1 extraout_RH4_02;
  ushort uVar7;
  undefined1 uVar8;
  undefined1 extraout_RH4_03;
  undefined1 extraout_RH4_04;
  undefined4 uVar9;
  
  bVar2 = vss_aux_flags;
  uVar7 = bVar2 & 2;
  if ((bVar2 & 2) != 0) {
    while( true ) {
      cVar1 = vss_aux_ring_rd_idx;
      uVar8 = (undefined1)(uVar7 >> 8);
      uVar7 = CONCAT11(uVar8,cVar1);
      cVar4 = crank_freq_ring_idx;
      if (cVar1 == cVar4) break;
      cVar1 = vss_aux_sample_timer;
      if (cVar1 == '\0') {
        vss_aux_period = 0xffff;
        cVar1 = vss_aux_ring_rd_idx;
        vss_aux_ring_rd_idx = cVar1 + '\x01';
        vss_aux_var_filt = 0;
        vss_aux_timer1 = vss_aux_timer1_reload;
      }
      else {
        uVar6 = vss_aux_period;
        vss_aux_period_prev = uVar6;
        bVar2 = vss_aux_ring_rd_idx;
        cVar1 = vss_aux_ring_rd_idx;
        vss_aux_ring_rd_idx = cVar1 + '\x01';
        uVar8 = (undefined1)(((ushort)bVar2 << 1) >> 8);
        vss_aux_period = *(undefined2 *)(&crank_freq_ring + (uint3)bVar2 * 2);
      }
      bVar2 = vss_aux_ring_rd_idx;
      vss_aux_ring_rd_idx = bVar2 & 7;
      vss_aux_sample_timer = 0x1f;
      uVar7 = DAT_00fd8c;
      if (((uVar7 & 0x80) == 0) && (bVar2 = vss_speed, vss_aux_speed_enable < bVar2)) {
        cVar1 = vss_aux_timer1;
        if (cVar1 == '\0') {
          uVar7 = vss_aux_period;
          if ((ushort)vss_aux_period_max < uVar7) {
            cVar1 = vss_aux_timer2;
            uVar7 = uVar7 & 0xff00;
            if (cVar1 == '\0') {
              uVar7 = DAT_00fd4c;
              DAT_00fd4c = uVar7 | 0x200;
              dtc2_set_clear_fault(1,0xb,0);
              vss_aux_period = 0xffff;
              uVar7 = CONCAT11(extraout_RH4_01,vss_aux_timer2_reload);
              vss_aux_timer2 = vss_aux_timer2_reload;
            }
          }
          else {
            uVar7 = DAT_00fd4c;
            DAT_00fd4c = uVar7 & 0xfdff;
            dtc2_set_clear_fault(0,0xb,0);
            uVar7 = CONCAT11(extraout_RH4_00,vss_aux_timer2_reload);
            vss_aux_timer2 = vss_aux_timer2_reload;
          }
        }
        else {
          uVar7 = CONCAT11(uVar8,vss_aux_timer2_reload);
          vss_aux_timer2 = vss_aux_timer2_reload;
        }
      }
      else {
        uVar7 = DAT_00fd4c;
        DAT_00fd4c = uVar7 & 0xfdff;
        dtc2_set_clear_fault(0,0xb,0);
        uVar7 = CONCAT11(extraout_RH4,vss_aux_timer1_reload);
        vss_aux_timer1 = vss_aux_timer1_reload;
        vss_aux_timer2 = vss_aux_timer2_reload;
      }
      uVar3 = DAT_00fd8c;
      if ((uVar3 & 0x10) == 0) {
        uVar7 = vss_aux_period_prev;
        if ((uVar7 < vss_aux_var_enable) && (uVar3 = vss_aux_period, uVar3 < vss_aux_var_enable)) {
          lib_absdiff_u16(uVar3,uVar7);
          uVar9 = lib_mul32();
          uVar6 = vss_aux_period_prev;
          uVar5 = lib_div_u32_u16_sat((short)uVar9,(short)((uint)uVar9 >> 0x10),uVar6);
          vss_aux_period_var = uVar5;
          uVar6 = vss_aux_var_filt;
          uVar6 = lib_lerp_u16(uVar6,uVar5,(ushort)vss_aux_var_filter_k << 8);
          vss_aux_var_filt = uVar6;
        }
        else {
          vss_aux_var_filt = 0;
          uVar7 = DAT_00fd4c;
          DAT_00fd4c = uVar7 & 0xfeff;
        }
        bVar2 = vss_speed;
        uVar7 = (ushort)bVar2 * 3 - 0x1e;
        if ((short)uVar7 < 0x100) {
          if ((short)uVar7 < 0) {
            uVar7 = 0;
          }
        }
        else {
          uVar7 = 0xff;
        }
        vss_aux_speed_index = (char)uVar7;
        lib_axis_search_u8_x(0x5dcf,uVar7 & 0xff);
        bVar2 = vss_speed;
        uVar7 = CONCAT11(extraout_RH4_02,bVar2);
        if (vss_aux_var_speed_min < bVar2) {
          uVar7 = lib_interp1d_u16(0x34aa);
          uVar3 = vss_aux_var_filt;
          if (uVar3 <= uVar7) goto LAB_13d184;
          uVar3 = DAT_00fd4c;
          DAT_00fd4c = uVar3 | 0x100;
          uVar7 = CONCAT11((char)(uVar7 >> 8),vss_aux_var_fault_reload);
          vss_aux_var_fault_timer = vss_aux_var_fault_reload;
        }
        else {
LAB_13d184:
          cVar1 = vss_aux_var_fault_timer;
          uVar7 = uVar7 & 0xff00;
          if (cVar1 == '\0') {
            uVar3 = DAT_00fd4c;
            DAT_00fd4c = uVar3 & 0xfeff;
          }
        }
      }
      else {
        vss_aux_var_filt = 0;
        uVar3 = DAT_00fd4c;
        DAT_00fd4c = uVar3 & 0xfeff;
      }
    }
    cVar1 = vss_aux_sample_timer;
    if (cVar1 == '\0') {
      vss_aux_period = 0xffff;
      uVar7 = DAT_00fd4c;
      DAT_00fd4c = uVar7 & 0xfeff;
      uVar7 = DAT_00fd8c;
      if (((uVar7 & 0x80) == 0) && (bVar2 = vss_speed, vss_aux_speed_enable < bVar2)) {
        cVar1 = vss_aux_timer1;
        uVar7 = CONCAT11(uVar8,cVar1);
        if (cVar1 == '\0') {
          cVar1 = vss_aux_timer2;
          if (cVar1 == '\0') {
            uVar7 = DAT_00fd4c;
            DAT_00fd4c = uVar7 | 0x200;
            dtc2_set_clear_fault(1,0xb,0);
            uVar7 = CONCAT11(extraout_RH4_04,vss_aux_timer2_reload);
            vss_aux_timer2 = vss_aux_timer2_reload;
          }
        }
        else {
          uVar7 = CONCAT11(uVar8,vss_aux_timer2_reload);
          vss_aux_timer2 = vss_aux_timer2_reload;
        }
      }
      else {
        uVar7 = DAT_00fd4c;
        DAT_00fd4c = uVar7 & 0xfdff;
        dtc2_set_clear_fault(0,0xb,0);
        uVar7 = CONCAT11(extraout_RH4_03,vss_aux_timer1_reload);
        vss_aux_timer1 = vss_aux_timer1_reload;
        vss_aux_timer2 = vss_aux_timer2_reload;
      }
    }
  }
  return uVar7;
}



//////// vss_aux_plausibility @ 13d20a  size 296
// callers: 13ceda

/* [low/b36] correlate aux-input period against CC6 vehicle-speed period to lock a channel */

void vss_aux_plausibility(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  byte bVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined2 uVar7;
  
  uVar5 = vss_aux_settle_cnt;
  bVar4 = lib_add_u8_sat(uVar5,1);
  vss_aux_settle_cnt = bVar4;
  if ((((bVar4 < 5) || (uVar3 = DAT_00fd8c, (uVar3 & 0x80) != 0)) ||
      (bVar4 = vss_speed, bVar4 <= vss_aux_speed_lo_invalid)) ||
     ((bVar4 = vss_speed, vss_aux_speed_hi_invalid <= bVar4 ||
      (bVar4 = vss_nv_ratio, vss_aux_nvratio_max <= bVar4)))) {
    vss_aux_match_cnt = 0;
    vss_aux_ratio_min = 0xff;
    vss_aux_ratio_max = 0;
  }
  else {
    uVar5 = vss_aux_match_cnt;
    uVar5 = lib_add_u8_sat(uVar5,1);
    vss_aux_match_cnt = uVar5;
    uVar7 = crank_freq_in_period;
    uVar2 = crank_cc6_period;
    uVar7 = lib_muldiv_u16_sat(uVar7,vss_aux_ratio_mul,uVar2);
    uVar5 = lib_limit_u8(uVar7);
    vss_aux_ratio = uVar5;
    bVar4 = vss_speed;
    bVar6 = vss_aux_ratio_min;
    if (bVar4 < bVar6) {
      vss_aux_ratio_min = bVar4;
      bVar4 = vss_speed;
      bVar6 = vss_aux_ratio_max;
      bVar1 = vss_aux_ratio_max;
      if (bVar4 != bVar1 && bVar6 <= bVar4) {
        vss_aux_ratio_max = bVar4;
      }
    }
    else {
      bVar4 = vss_speed;
      bVar6 = vss_aux_ratio_max;
      bVar1 = vss_aux_ratio_max;
      if (bVar4 != bVar1 && bVar6 <= bVar4) {
        vss_aux_ratio_max = bVar4;
      }
    }
    bVar4 = vss_aux_ratio;
    if ((vss_aux_ratio_win_lo < bVar4) && (bVar4 = vss_aux_ratio, bVar4 < vss_aux_ratio_win_hi)) {
      bVar4 = vss_aux_match_cnt;
      if (vss_aux_min_samples <= bVar4) {
        bVar4 = vss_aux_ratio_min;
        bVar6 = lib_limit_u8((short)((ushort)vss_aux_min_factor * (ushort)bVar4) >> 4);
        bVar4 = vss_aux_ratio_max;
        if (bVar6 < bVar4) {
          bVar4 = vss_aux_flags;
          vss_aux_flags = bVar4 | 2;
          bVar4 = vss_aux_flags;
          vss_aux_flags = bVar4 | 8;
          vss_aux_flags = bVar4 & 0xfb | 8;
        }
      }
    }
    else {
      uVar5 = vss_aux_chan_idx;
      uVar5 = lib_add_u8_sat(uVar5,1);
      vss_aux_chan_idx = uVar5;
      vss_aux_settle_cnt = 0;
      vss_aux_match_cnt = 0;
      bVar4 = vss_aux_flags;
      vss_aux_flags = bVar4 | 1;
      vss_aux_ratio_min = 0xff;
      vss_aux_ratio_max = 0;
    }
  }
  bVar4 = vss_aux_chan_idx;
  if (2 < bVar4) {
    vss_aux_chan_idx = 0;
  }
  return;
}



//////// vss_aux_detect_reset @ 13d332  size 36
// callers: 13ccc4 13ce5c

/* [med/b36] reset aux-speed detection min/max and sample counters */

undefined1 vss_aux_detect_reset(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  bVar1 = vss_aux_flags;
  vss_aux_flags = bVar1 | 4;
  uVar2 = vss_aux_flags;
  vss_aux_chan_idx = 0;
  vss_aux_settle_cnt = 0;
  vss_aux_match_cnt = 0;
  vss_aux_ratio_min = 0xff;
  vss_aux_ratio_max = 0;
  vss_aux_chan_active = 0xff;
  return uVar2;
}



//////// idle_aux_load_clear_a @ 13d356  size 6
// callers: 12c3ca

/* [high/b36] wrapper: clear idle aux-load air (E588) */

void idle_aux_load_clear_a(void)

{
  idle_aux_load_clear();
  return;
}



//////// idle_aux_load_clear_b @ 13d35c  size 6
// callers: 12c4ac

/* [high/b36] wrapper: clear idle aux-load air (E588) */

void idle_aux_load_clear_b(void)

{
  idle_aux_load_clear();
  return;
}



//////// os_nop_stub_13c65c @ 13d362  size 2
// callers: 12c516

/* [high/b36] empty stub (single RET), placeholder in init list */

void os_nop_stub_13c65c(void)

{
  return;
}



//////// idle_aux_load_clear_c @ 13d364  size 6
// callers: 12c5e8

/* [high/b36] wrapper: clear idle aux-load air (E588) */

void idle_aux_load_clear_c(void)

{
  idle_aux_load_clear();
  return;
}



//////// idle_aux_load_reset @ 13d36a  size 4
// callers: 138da6

/* [med/b36] clear FDD6.5 (idle aux-load request flag) */

void idle_aux_load_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdd6;
  DAT_00fdd6 = uVar1 & 0xffef;
  return;
}



//////// idle_aux_load_input @ 13d36e  size 50
// callers: 1393f4

/* [med/b36] P2.9 accessory input -> idle-air feedforward term E588 */

void idle_aux_load_input(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = eng_throttle_flags;
  uVar4 = io_p2_debounced;
  uVar2 = eng_throttle_flags;
  eng_throttle_flags = uVar2 & 0xfffb | ((uVar4 & 0x200) >> 9) << 2;
  if ((uVar1 & 4) == 4) {
    uVar1 = DAT_00fd1e;
    if ((uVar1 & 0x20) == 0) {
      idle_aux_load_air = (ushort)idle_aux_load_air_a << 6;
    }
    else {
      idle_aux_load_air = (ushort)(byte)idle_aux_load_air_b << 6;
    }
  }
  else {
    idle_aux_load_air = 0;
  }
  uVar1 = eng_throttle_flags;
  if ((uVar1 & 4) != 0) {
    uVar1 = DAT_00fdd6;
    DAT_00fdd6 = uVar1 | 0x10;
  }
  uVar3 = status_fd7a;
  uVar2 = DAT_00fdd6;
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xffbf | ((uVar2 & 0x10) >> 4) << 6;
  return;
}



//////// idle_aux_load_clear @ 13d3a0  size 6
// callers: 13d364 13d356 13d35c

/* [high/b36] set idle aux-load air term E588 = 0 */

void idle_aux_load_clear(void)

{
  idle_aux_load_air = 0;
  return;
}



//////// immo_seed_init @ 13d3a6  size 30
// callers: 12c6a6

/* [med/e3_i] immobilizer (quarantined body); E3 location of E2 0x13c794 */

ushort immo_seed_init(void)

{
  undefined2 in_r4;
  ushort uVar1;
  
  uVar1 = DAT_00fd54;
  if (((uVar1 & 4) != 0) ||
     ((uVar1 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20,
      (immo_option_byte & 0x20) != 0 && (uVar1 = immo_seed, uVar1 == 0)))) {
    uVar1 = immo_seed_const();
    immo_seed = uVar1;
  }
  return uVar1;
}



//////// immo_challenge_gen @ 13d3c4  size 30
// callers: 12c3ca

/* [med/e3_i] immobilizer (quarantined body); E3 location of E2 0x13c7b2 */

ushort immo_challenge_gen(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar3 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    sVar1 = immo_seed;
    if (sVar1 == 0) {
      uVar2 = immo_seed_const();
      immo_seed = uVar2;
    }
    uVar3 = immo_challenge_build();
  }
  return uVar3;
}



//////// immo_response_check @ 13d3e2  size 20
// callers: 13dd06

/* [low/b36] compare received key words (args) against computed response E5F0/E5F2 */

undefined1 immo_response_check(short param_1,short param_2)

{
  short sVar1;
  
  sVar1 = immo_response_hi;
  if ((param_2 == sVar1) && (sVar1 = immo_response, param_1 == sVar1)) {
    return 1;
  }
  return 0;
}



//////// immo_response_compute @ 13d3f6  size 850
// callers: 13dd06

/* [med/b36] compute expected immobilizer response words E5F0/E5F2/E5EE (crypto, documented at
   purpose level only) */

void immo_response_compute(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  byte bVar6;
  byte bVar7;
  undefined1 uVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  char cVar15;
  char cVar16;
  ushort uVar17;
  ushort uVar18;
  ushort uVar19;
  ushort uVar20;
  ushort uVar21;
  ushort uVar22;
  ushort local_1e [4];
  ushort local_16;
  ushort local_14;
  short local_e;
  
  bVar6 = immo_integrity_flags;
  if ((bVar6 & 1) == 0) {
    local_e = -0x19f4;
  }
  else {
    local_e = -0x19e0;
  }
  uVar22 = 0;
  do {
    *(ushort *)((uint3)((ushort)(local_1e + uVar22) & 0x3fff) + 0x108000) =
         (ushort)*(byte *)((uint3)(local_e + uVar22 & 0x3fff) + 0x108000);
    bVar6 = (char)uVar22 + 1;
    uVar22 = (ushort)bVar6;
  } while (bVar6 < 6);
  uVar22 = 0;
  do {
    uVar19 = local_16 & 0xaa;
    uVar21 = uVar19 >> 1;
    uVar20 = local_16 ^ local_14 & 0xaa ^ uVar21;
    uVar17 = local_1e[3] ^ uVar19 ^ uVar21;
    local_1e[3] = local_1e[2];
    uVar18 = local_1e[1] ^ uVar21;
    local_1e[1] = local_1e[0];
    uVar19 = uVar21 ^ uVar19 ^ (local_14 & 0x55) << 1;
    bVar6 = immo_gf_mul(*(undefined1 *)((uint3)(uVar19 & 0xf) + 0x1123c0),uVar17);
    bVar7 = immo_gf_mul(*(undefined1 *)((uint3)(uVar19 >> 4) + 0x1123d0),uVar20);
    (&immo_keyblock)[uVar22] = bVar6 ^ bVar7;
    bVar6 = (char)uVar22 + 1;
    uVar22 = (ushort)bVar6;
    local_1e[0] = uVar19;
    local_1e[2] = uVar18;
    local_16 = uVar17;
    local_14 = uVar20;
  } while (bVar6 < 0x17);
  uVar5 = DAT_00e5e6;
  uVar4 = DAT_00e5e5;
  uVar3 = DAT_00e5e4;
  uVar2 = DAT_00e5e3;
  uVar1 = immo_challenge_buf;
  uVar8 = DAT_00e5f8;
  uVar8 = immo_mod256(uVar8,uVar5,uVar5);
  uVar5 = DAT_00e5f7;
  bVar6 = immo_byte_add(uVar5,uVar4);
  uVar4 = DAT_00e5f6;
  bVar7 = immo_byte_add(uVar4,uVar3);
  uVar3 = DAT_00e5f5;
  bVar9 = immo_byte_add(uVar3,uVar2);
  uVar2 = immo_keyblock;
  bVar10 = immo_byte_add(uVar2,uVar1);
  uVar1 = DAT_00e5f9;
  bVar11 = immo_byte_add(uVar8,uVar1);
  uVar1 = DAT_00e5fa;
  bVar12 = immo_mod256(bVar6 ^ bVar11,uVar1);
  uVar1 = DAT_00e5fb;
  bVar13 = immo_mod256(bVar12 ^ bVar7,uVar1);
  uVar1 = DAT_00e5fc;
  bVar14 = immo_mod256(bVar13 ^ bVar9,uVar1);
  uVar1 = DAT_00e600;
  bVar6 = immo_byte_add(uVar1,bVar6 ^ bVar11);
  uVar1 = DAT_00e5ff;
  bVar7 = immo_byte_add(uVar1,bVar12 ^ bVar7);
  uVar1 = DAT_00e5fe;
  bVar9 = immo_mod256(uVar1,bVar13 ^ bVar9);
  uVar1 = DAT_00e5fd;
  bVar10 = immo_mod256(uVar1,bVar14 ^ bVar10);
  uVar1 = DAT_00e601;
  bVar11 = immo_byte_add(bVar10 ^ bVar9,uVar1);
  uVar1 = DAT_00e602;
  bVar12 = immo_mod256(uVar1,bVar9 ^ bVar11);
  uVar1 = DAT_00e603;
  bVar13 = immo_mod256(uVar1,bVar7 ^ bVar12);
  uVar1 = DAT_00e604;
  uVar17 = immo_mod256(bVar10 ^ bVar11,uVar1);
  uVar1 = DAT_00e605;
  uVar18 = immo_byte_add(bVar9 ^ bVar11,uVar1);
  uVar1 = DAT_00e606;
  uVar19 = immo_byte_add(bVar7 ^ bVar12,uVar1);
  uVar1 = DAT_00e607;
  uVar20 = immo_mod256(bVar6 ^ bVar13,uVar1);
  uVar20 = uVar20 & 0xff;
  bVar6 = DAT_00e608;
  bVar7 = DAT_00e608;
  uVar1 = DAT_00e609;
  cVar15 = immo_mod256(uVar1,uVar17 & 0xff ^ uVar19 & 0xff ^ (ushort)bVar6);
  uVar1 = DAT_00e60a;
  cVar16 = immo_mod256(uVar1,uVar18 & 0xff ^ uVar20 ^ (ushort)bVar7);
  uVar21 = immo_byte_add(cVar15,cVar16,uVar20);
  uVar22 = (ushort)(byte)(cVar16 * '\x02' - cVar15);
  uVar19 = uVar19 & 0xff ^ uVar21 & 0xff;
  immo_response = uVar17 & 0xff ^ uVar21 & 0xff | (uVar18 & 0xff ^ uVar22) << 8;
  immo_response_hi = uVar19 & 0xf;
  immo_response_c = uVar19 >> 4 | (uVar20 ^ uVar22) << 4;
  return;
}



//////// immo_seed_const @ 13d748  size 74
// callers: 13d3a6 13d3c4

/* WARNING: Removing unreachable block (ram,0x13d750) */
/* WARNING: Removing unreachable block (ram,0x13d76e) */
/* WARNING: Removing unreachable block (ram,0x13d76c) */
/* WARNING: Removing unreachable block (ram,0x13d784) */
/* WARNING: Removing unreachable block (ram,0x13d786) */
/* [med/e3_i] immobilizer (quarantined body); E3 location of E2 0x13cb36 */

undefined2 immo_seed_const(void)

{
  return 0x3731;
}



//////// immo_challenge_build @ 13d792  size 154
// callers: 13d3c4

/* [med/e3_i] immobilizer (quarantined body); E3 location of E2 0x13cb80 */

void immo_challenge_build(void)

{
  byte bVar1;
  uint uVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  
  uVar3 = immo_seed;
  lib_srand(uVar3);
  sVar6 = lib_rand();
  uVar7 = sVar6 * 2 + 1;
  immo_seed = uVar7;
  uVar2 = (uint)uVar7 * (uint)uVar7;
  uVar4 = T1._0_1_;
  immo_challenge_buf = uVar4;
  uVar7 = 1;
  do {
    (&immo_challenge_buf)[uVar7] = (char)uVar2;
    bVar1 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar1;
    uVar2 = uVar2 >> 8;
  } while (bVar1 < 5);
  bVar1 = DAT_00e5e6;
  DAT_00e5e6 = bVar1 & 0xf;
  uVar3 = adc_ch11_iat;
  immo_alt_resp_alt = (char)uVar3;
  uVar3 = adc_ch8_battery;
  DAT_00e5e8 = (char)uVar3;
  uVar7 = T1;
  uVar5 = T1;
  uVar2 = (uint)uVar7 * (uint)uVar5;
  uVar7 = 2;
  do {
    (&immo_alt_resp_alt)[uVar7] = (char)uVar2;
    bVar1 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar1;
    uVar2 = uVar2 >> 8;
  } while (bVar1 < 6);
  return;
}



//////// immo_byte_add @ 13d82c  size 16
// callers: 13d3f6

/* [high/b36] non-saturating 8-bit add helper used by immo response computation */

char immo_byte_add(char param_1,char param_2)

{
  return param_1 + param_2;
}



//////// immo_mod256 @ 13d83c  size 52
// callers: 13d3f6

/* [high/b36] modular-reduce helper (treats 0 as 256) used by immo response computation */

short immo_mod256(short param_1,short param_2)

{
  short sVar1;
  
  if (param_1 == 0) {
    param_1 = 0x100;
  }
  if (param_2 == 0) {
    param_2 = 0x100;
  }
  sVar1 = lib_mod_u32(param_1,param_2);
  if (sVar1 == 0x100) {
    sVar1 = 0;
  }
  return sVar1;
}



//////// immo_gf_mul @ 13d870  size 62
// callers: 13d3f6

/* [high/b36] GF(256) multiply primitive (reduction poly 0x69) used by immo response computation */

ushort immo_gf_mul(ushort param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  param_2 = param_2 & 0xff;
  uVar2 = 0;
  do {
    if ((param_1 >> uVar2 & 1) != 0) {
      uVar1 = uVar1 ^ param_2;
    }
    param_2 = param_2 << 1;
    if ((param_2 & 0x100) != 0) {
      param_2 = (param_2 ^ 0x69) & 0xff;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  return uVar1;
}



//////// immo_auth_task @ 13d8ae  size 358
// callers: 12c516

/* [med/b36] driving-authorization / learn state machine with EEPROM-emulation counter writes */

ushort immo_auth_task(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 extraout_RH4;
  short sVar4;
  
  uVar3 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    uVar3 = DAT_00fd4c;
    DAT_00fd4c = uVar3 | 0x800;
    immo_alt_check_stored();
    uVar3 = immo_eep_record_valid();
    if ((char)uVar3 != '\0') {
      bVar2 = immo_disabled_authorize;
      if (((((bVar2 & 1) == 0) || (bVar2 = immo_alt_flags_b, (bVar2 & 1) != 0)) ||
          (bVar2 = immo_integrity_flags, (bVar2 & 2) != 0)) ||
         (bVar2 = immo_auth_counter, immo_auth_count_max <= bVar2)) {
        bVar2 = immo_disabled_authorize;
        uVar3 = CONCAT11((char)(uVar3 >> 8),bVar2) & 0xff01;
        if (((bVar2 & 1) == 0) && (uVar1 = engine_authorize_flags, (uVar1 & 4) != 0)) {
          sVar4 = eep_active_data_ptr;
          uVar3 = sVar4 + 4;
          uVar1 = *(ushort *)(uint3)uVar3;
          if ((uVar1 != 0) && (uVar1 != 0xffff)) {
            sVar4 = 0;
            if (~uVar1 != 0) {
              sVar4 = LZCOUNT(~uVar1);
            }
            uVar3 = (ushort)immo_auth_count_max;
            if (uVar3 <= 0x11U - sVar4) {
              uVar3 = immo_auth_grant();
            }
          }
        }
      }
      else {
        sVar4 = eep_active_data_ptr;
        uVar3 = sVar4 + 4;
        uVar1 = *(ushort *)(uint3)uVar3;
        if (uVar1 != 0) {
          flash_unlock_key = 0x65;
          flash_unlock_key_1 = 0xac;
          flash_write_key_hi = 0xf0;
          flash_write_key_lo = 0x5a;
          if (uVar1 == 0xffff) {
            eep_write_word(0xfffe,2);
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            eep_write_word(0xfffe,4);
            uVar3 = CONCAT11(extraout_RH4,1);
            immo_auth_counter = 1;
          }
          else {
            eep_write_word(uVar1 << 1,2);
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            eep_write_word(uVar1 << 1,4);
            uVar3 = 0;
            if (~uVar1 != 0) {
              uVar3 = LZCOUNT(~uVar1);
            }
            immo_auth_counter = '\x11' - (char)uVar3;
          }
        }
      }
    }
    uVar1 = engine_authorize_flags;
    if ((uVar1 & 4) != 0) {
      sVar4 = nvm_adapt_block;
      if (sVar4 == -1) {
        sVar4 = -1;
      }
      else {
        sVar4 = sVar4 + 1;
        nvm_adapt_block = sVar4;
      }
      uVar3 = engine_authorize_flags;
      engine_authorize_flags = uVar3 & 0xfffb;
      uVar3 = CONCAT11((char)((ushort)sVar4 >> 8),1);
      immo_authorize_coded_a4 = 1;
      immo_authorize_coded_a5 = 2;
    }
  }
  return uVar3;
}



//////// immo_auth_count_reset @ 13da14  size 14
// callers: 12c6a6

/* [high/b36] zero auth counter E797 and adapt-block index on EEPROM init */

void immo_auth_count_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd54;
  if ((uVar1 & 4) != 0) {
    immo_auth_counter = 0;
    nvm_adapt_block = 0;
  }
  return;
}



//////// immo_auth_flag_clear @ 13da22  size 16
// callers: 1387c6

/* [med/b36] clear engine_authorize_flags.2, set handshake bytes E7A4=1/E7A5=2 */

void immo_auth_flag_clear(void)

{
  ushort uVar1;
  
  uVar1 = engine_authorize_flags;
  engine_authorize_flags = uVar1 & 0xfffb;
  immo_authorize_coded_a4 = 1;
  immo_authorize_coded_a5 = 2;
  return;
}



//////// immo_auth_count_inc @ 13da32  size 64
// callers: 13dd06

/* [med/b36] increment auth attempt counter E797 (bounded by cal 0x300d) */

void immo_auth_count_inc(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  undefined1 uVar4;
  
  uVar2 = DAT_00fd4c;
  if ((uVar2 & 0x800) == 0) {
    cVar3 = immo_eep_record_valid();
    if ((((cVar3 != '\0') && (bVar1 = immo_disabled_authorize, (bVar1 & 1) != 0)) &&
        (bVar1 = immo_alt_flags_b, (bVar1 & 1) == 0)) &&
       ((bVar1 = immo_integrity_flags, (bVar1 & 2) == 0 &&
        (bVar1 = immo_auth_counter, bVar1 < immo_auth_count_max)))) {
      uVar4 = lib_add_u8_sat(bVar1,1);
      immo_auth_counter = uVar4;
      return;
    }
  }
  else {
    uVar2 = DAT_00fd4c;
    DAT_00fd4c = uVar2 & 0xf7ff;
  }
  return;
}



//////// immo_auth_level_eval @ 13da72  size 70
// callers: 13dd06

/* [med/b36] derive authorization level from EEPROM record, set FD52.5 if >= cal 0x300d */

ushort immo_auth_level_eval(void)

{
  ushort uVar1;
  char extraout_RL4;
  short sVar2;
  ushort uVar3;
  
  immo_auth_counter = 0;
  uVar3 = immo_eep_record_valid();
  if (extraout_RL4 != '\0') {
    uVar1 = eep_active_data_ptr;
    sVar2 = eep_active_data_ptr_hi;
    uVar3 = sVar2 + (ushort)(0xfffb < uVar1);
    uVar1 = *(ushort *)(uint3)(uVar1 + 4);
    if ((uVar1 != 0xffff) && (uVar1 != 0)) {
      sVar2 = 0;
      if (~uVar1 != 0) {
        sVar2 = LZCOUNT(~uVar1);
      }
      uVar3 = 0x11 - sVar2;
      if (immo_auth_count_max <= uVar3) {
        uVar1 = DAT_00fd4c;
        DAT_00fd4c = uVar1 | 0x400;
      }
    }
  }
  return uVar3;
}



//////// immo_auth_count_dec @ 13dab8  size 26
// callers: 13dd06

/* [high/b36] decrement auth counter E797 by cal 0x300e (recovery), clamp at 0 */

void immo_auth_count_dec(void)

{
  byte bVar1;
  
  bVar1 = immo_auth_counter;
  if (immo_auth_count_dec < bVar1) {
    immo_auth_counter = bVar1 - immo_auth_count_dec;
    return;
  }
  immo_auth_counter = 0;
  return;
}



//////// immo_auth_count_clear @ 13dad2  size 6
// callers: 13dd06

/* [high/b36] set auth counter E797 = 0 */

void immo_auth_count_clear(void)

{
  immo_auth_counter = 0;
  return;
}



//////// immo_auth_state_check @ 13dad8  size 54
// callers: 1387c6 138cee

/* [med/b36] plausibility check of handshake bytes E7A4/E7A5 against authorize flag */

ushort immo_auth_state_check(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  bVar1 = immo_authorize_coded_a4;
  uVar3 = bVar1 - 1;
  uVar2 = engine_authorize_flags;
  if (uVar3 == (uVar2 & 4) >> 2) {
    bVar1 = immo_authorize_coded_a4;
    uVar3 = bVar1 + 1;
    bVar1 = immo_authorize_coded_a5;
    if (uVar3 == bVar1) {
      bVar1 = immo_authorize_coded_a5;
      uVar3 = bVar1 - 2;
      uVar2 = engine_authorize_flags;
      if (uVar3 == (uVar2 & 4) >> 2) {
        return uVar3 & 0xff00;
      }
    }
  }
  return CONCAT11((char)(uVar3 >> 8),1);
}



//////// immo_auth_grant @ 13db0e  size 86
// callers: 13d8ae 13dd06

/* [med/b36] write authorization record to EEPROM emulation and set granted state */

void immo_auth_grant(void)

{
  flash_unlock_key = 0x65;
  flash_unlock_key_1 = 0xac;
  flash_write_key_hi = 0xf0;
  flash_write_key_lo = 0x5a;
  eep_write_word(0,2);
  flash_unlock_key = 0x65;
  flash_unlock_key_1 = 0xac;
  flash_write_key_hi = 0xf0;
  flash_write_key_lo = 0x5a;
  eep_write_word(0,4);
  immo_auth_set_granted();
  return;
}



//////// immo_eep_record_valid @ 13db64  size 60
// callers: 13d8ae 13da72 13da32

/* [med/b36] check active EEPROM-emulation record word at +4 matches the +8 copy */

int immo_eep_record_valid(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined1 uVar4;
  ushort in_r5;
  
  sVar1 = eep_active_data_ptr;
  sVar2 = eep_active_data_ptr_hi;
  if (sVar1 == 0 && sVar2 == 0) {
    return (uint)in_r5 << 0x10;
  }
  sVar2 = eep_active_data_ptr;
  uVar3 = eep_active_data_ptr;
  sVar1 = eep_active_data_ptr_hi;
  sVar1 = sVar1 + (ushort)(0xfff7 < uVar3);
  uVar4 = (undefined1)(uVar3 + 8 >> 8);
  if (*(short *)(uint3)(sVar2 + 4) == *(short *)(uint3)(uVar3 + 8)) {
    return CONCAT22(sVar1,CONCAT11(uVar4,1));
  }
  return (uint)CONCAT21(sVar1,uVar4) << 8;
}



//////// immo_auth_set_granted @ 13dba0  size 20
// callers: 13db0e

/* [med/b36] set engine_authorize_flags.2, handshake E7A4=2/E7A5=3, call os_reset_clean */

void immo_auth_set_granted(void)

{
  ushort uVar1;
  
  uVar1 = engine_authorize_flags;
  engine_authorize_flags = uVar1 | 4;
  immo_authorize_coded_a4 = 2;
  immo_authorize_coded_a5 = 3;
  os_reset_clean();
  return;
}



//////// immo_secret_shadow_init @ 13dbb4  size 50
// callers: 12c6a6

/* [med/b36] on EEPROM init zero E620-E625 and store complement E626-E62B, set
   immo_disabled_authorize.0 */

void immo_secret_shadow_init(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd54;
  if ((uVar3 & 4) != 0) {
    uVar3 = 0;
    do {
      *(undefined1 *)((uint3)(uVar3 + 0xe620 & 0x3fff) + 0x108000) = 0;
      (&immo_secret_shadow_cpl)[uVar3] = ~*(byte *)((uint3)(uVar3 + 0xe620 & 0x3fff) + 0x108000);
      bVar1 = (char)uVar3 + 1;
      uVar3 = (ushort)bVar1;
    } while (bVar1 < 6);
    bVar1 = immo_disabled_authorize;
    immo_disabled_authorize = bVar1 | 1;
    uVar2 = immo_disabled_authorize;
  }
  return;
}



//////// immo_alt_init_lock @ 13dbe6  size 228
// callers: 12c3ca

/* [med/b37] [med/immo] alt-immo key-on init: clear flags/rx buf, E614=0, E5D0 coded authorize, run
   state machine (gated cal 0x341 bit5) */

ushort immo_alt_init_lock(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 extraout_RH4;
  ushort uVar4;
  
  uVar4 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    immo_alt_timer_d = 0;
    bVar1 = immo_alt_flags_a;
    immo_alt_flags_a = bVar1 & 0xfb;
    bVar2 = immo_alt_flags_a;
    bVar1 = immo_alt_flags_b;
    immo_alt_flags_b = bVar1 & 0xef;
    bVar1 = immo_alt_flags_b;
    immo_alt_flags_a = bVar2 & 0xfd;
    immo_alt_flags_a = bVar2 & 0xf5;
    immo_alt_flags_b = bVar1 & 0xdf;
    immo_alt_flags_b = bVar1 & 0x5f;
    immo_alt_flags_b = bVar1 & 0x1f;
    immo_alt_flags_a = bVar2 & 0xf4;
    immo_alt_challenge_lo = 0;
    immo_alt_challenge_hi = 0;
    uVar4 = 0;
    do {
      (&immo_alt_rx_code)[uVar4] = 0;
      bVar1 = (char)uVar4 + 1;
      uVar4 = (ushort)bVar1;
    } while (bVar1 < 6);
    bVar1 = immo_disabled_authorize;
    if ((bVar1 & 1) == 0) {
      immo_alt_authorize_prev = 0xf0;
      DAT_00e5d0 = 0xf0;
      out_driver_reinit_sync();
      inj_release_wrap();
    }
    else {
      immo_alt_authorize_prev = 0xf;
      DAT_00e5d0 = 0xf;
      inj_force_off_wrap2();
      out_driver_reinit_request();
    }
    bVar1 = immo_alt_flags_a;
    immo_alt_flags_a = bVar1 & 0xbf;
    bVar1 = immo_alt_flags_a;
    immo_alt_flags_a = bVar1 & 0xdf;
    immo_alt_flags_a = bVar1 & 0x5f;
    immo_alt_state = 0;
    immo_alt_state_machine();
    bVar1 = immo_alt_flags_a;
    uVar4 = bVar1 & 0x10;
    if ((bVar1 & 0x10) != 0) {
      diag_event_counter_bump(3);
      bVar1 = immo_alt_flags_a;
      immo_alt_flags_a = bVar1 & 0xef;
      uVar3 = immo_alt_flags_a;
      uVar4 = CONCAT11(extraout_RH4,uVar3);
    }
  }
  return uVar4;
}



//////// immo_alt_init_wait @ 13dcca  size 60
// callers: 12c4ac

/* [med/b37] [med/immo] alt-immo key-on init to state 0x50 (timed self-authorize), E61D from cal
   0x3010 */

ushort immo_alt_init_wait(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 extraout_RH4;
  
  uVar3 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    immo_alt_timer_b = 0;
    uVar3 = (ushort)immo_alt_timer_d_reload;
    immo_alt_timer_d = immo_alt_timer_d_reload;
    immo_alt_state = 0x50;
    bVar1 = immo_alt_flags_a;
    if ((bVar1 & 0x10) == 0) {
      diag_event_counter_bump(2);
      bVar1 = immo_alt_flags_a;
      immo_alt_flags_a = bVar1 | 0x10;
      uVar2 = immo_alt_flags_a;
      uVar3 = CONCAT11(extraout_RH4,uVar2);
    }
  }
  return uVar3;
}



//////// immo_alt_state_machine @ 13dd06  size 1332
// callers: 1393ea 13dbe6

/* WARNING: Removing unreachable block (ram,0x13e06e) */
/* [med/b37] [med/immo] alt-immo 10ms state machine (E614 0..0x50):
   challenge/response/compare/learn, timers, authorize */

byte immo_alt_state_machine(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  
  bVar6 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    cVar5 = immo_alt_timer_c;
    if (cVar5 != '\0') {
      immo_alt_timer_c = cVar5 + -1;
    }
    cVar5 = immo_alt_timer_a;
    if (cVar5 != '\0') {
      immo_alt_timer_a = cVar5 + -1;
    }
    bVar6 = immo_alt_tick_prescale;
    if (bVar6 < 10) {
      immo_alt_tick_prescale = bVar6 + 1;
    }
    else {
      cVar5 = immo_alt_timer_b;
      if (cVar5 != '\0') {
        immo_alt_timer_b = cVar5 + -1;
      }
      cVar5 = immo_alt_timer_d;
      if (cVar5 != '\0') {
        immo_alt_timer_d = cVar5 + -1;
      }
      immo_alt_tick_prescale = 0;
    }
    bVar6 = immo_alt_state;
    if (bVar6 == 0) {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 & 0xfb;
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 & 0xf7;
      immo_alt_check_stored();
      uVar7 = ssc_state_flags;
      if (((uVar7 & 4) != 0) && ((immo_alt_option & 2) != 0)) {
        bVar6 = immo_disabled_authorize;
        immo_disabled_authorize = bVar6 & 0xfe;
      }
      immo_auth_count_inc();
      bVar6 = immo_auth_counter;
      if (bVar6 < immo_auth_count_max) {
        uVar7 = boot_mode_bits;
        if (((uVar7 & 0x400) == 0) &&
           ((bVar6 = immo_integrity_flags, (bVar6 & 2) != 0 ||
            (bVar6 = immo_alt_flags_b, (bVar6 & 1) != 0)))) {
          immo_alt_timer_c = immo_alt_timer_c_reload2;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 | 8;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xfb;
          immo_alt_flags_b = bVar6 & 0x7b;
          immo_alt_flags_b = bVar6 & 0x3b;
          bVar1 = immo_alt_flags_a;
          immo_alt_flags_a = bVar1 & 0xfe;
          if (((immo_alt_option & 4) == 0) ||
             (((bVar6 & 1) != 0 ||
              ((uVar7 = ssc_state_flags, (uVar7 & 4) != 0 && ((immo_alt_option & 2) != 0)))))) {
            if (((immo_alt_option & 4) == 0) && (bVar6 = immo_alt_flags_b, (bVar6 & 1) != 0)) {
              bVar6 = immo_disabled_authorize;
              immo_disabled_authorize = bVar6 & 0xfe;
            }
          }
          else {
            bVar6 = immo_disabled_authorize;
            immo_disabled_authorize = bVar6 | 1;
          }
          immo_alt_apply_authorize();
          bVar6 = 0x10;
          immo_alt_state = 0x10;
        }
        else {
          bVar6 = immo_alt_flags_b;
          if (((bVar6 & 1) == 0) && (bVar6 = immo_disabled_authorize, (bVar6 & 1) != 0)) {
            immo_alt_timer_c = immo_alt_timer_c_reload1;
            bVar6 = immo_alt_flags_b;
            immo_alt_flags_b = bVar6 & 0xf7;
            bVar6 = immo_alt_flags_b;
            immo_alt_flags_b = bVar6 | 4;
            immo_response_compute();
            bVar6 = 0x20;
            immo_alt_state = 0x20;
          }
          else {
            bVar6 = immo_disabled_authorize;
            if ((bVar6 & 1) == 0) {
              immo_auth_count_clear();
              immo_alt_timer_c = immo_alt_timer_c_reload3;
              bVar6 = immo_alt_flags_b;
              immo_alt_flags_b = bVar6 & 0xf7;
              bVar6 = immo_alt_flags_b;
              immo_alt_flags_b = bVar6 & 0xfb;
              DAT_00e611 = 0;
              DAT_00e610 = 0;
              DAT_00e60f = 0;
              DAT_00e60e = 0;
              DAT_00e60d = 0;
              immo_alt_rx_code = 0;
              immo_alt_apply_authorize();
              bVar6 = 0x30;
              immo_alt_state = 0x30;
            }
            else {
              bVar6 = immo_alt_flags_b;
              immo_alt_flags_b = bVar6 & 0xf7;
              bVar6 = immo_alt_flags_b;
              immo_alt_flags_b = bVar6 & 0xfb;
              if (((immo_alt_option & 4) == 0) && ((bVar6 & 1) != 0)) {
                bVar6 = immo_disabled_authorize;
                immo_disabled_authorize = bVar6 & 0xfe;
              }
              else {
                bVar6 = immo_disabled_authorize;
                immo_disabled_authorize = bVar6 | 1;
              }
              immo_alt_apply_authorize();
              bVar6 = 0x40;
              immo_alt_state = 0x40;
            }
          }
        }
      }
      else {
        immo_alt_timer_b = immo_alt_timer_b_reload;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xf7;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xfb;
        immo_alt_apply_authorize();
        bVar6 = 0x40;
        immo_alt_state = 0x40;
      }
    }
    else if (bVar6 == 0x10) {
      bVar6 = immo_alt_flags_a;
      if ((bVar6 & 1) == 0) {
        bVar6 = immo_alt_timer_c;
        if (bVar6 == 0) {
          bVar6 = immo_alt_flags_a;
          immo_alt_flags_a = bVar6 & 0xfe;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xf7;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xfb;
          immo_alt_apply_authorize();
          bVar6 = 0x40;
          immo_alt_state = 0x40;
        }
      }
      else {
        immo_alt_timer_c = immo_alt_timer_c_reload1;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xf7;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 | 4;
        immo_response_compute();
        bVar6 = 0x20;
        immo_alt_state = 0x20;
      }
    }
    else if (bVar6 == 0x20) {
      bVar6 = immo_alt_flags_b;
      if (((bVar6 & 0x10) != 0) &&
         ((bVar6 = immo_alt_flags_a, (bVar6 & 0x40) == 0 ||
          (bVar6 = immo_alt_flags_a, (bVar6 & 0x20) == 0)))) {
        immo_alt_timer_a = immo_alt_timer_a_reload;
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 | 0x40;
        uVar2 = immo_alt_flags_a;
        immo_alt_apply_authorize();
      }
      bVar6 = immo_alt_flags_b;
      if ((bVar6 & 0x10) == 0) {
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 & 0xdf;
      }
      else {
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 | 0x20;
      }
      cVar5 = immo_alt_timer_a;
      if (cVar5 == '\0') {
        immo_alt_apply_authorize();
      }
      uVar3 = immo_alt_challenge_lo;
      uVar4 = immo_alt_challenge_hi;
      cVar5 = immo_response_check(uVar3,uVar4);
      if (cVar5 == '\0') {
        bVar6 = immo_alt_timer_c;
        if (bVar6 == 0) {
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xf7;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xfb;
          immo_alt_timer_a = 0;
          immo_alt_apply_authorize();
          bVar6 = 0x40;
          immo_alt_state = 0x40;
        }
      }
      else {
        immo_alt_timer_c = immo_alt_timer_c_reload3;
        bVar6 = immo_disabled_authorize;
        immo_disabled_authorize = bVar6 & 0xfe;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xf7;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xfb;
        bVar1 = immo_alt_flags_a;
        if (((bVar1 & 1) != 0) &&
           (((bVar6 & 1) != 0 || (bVar6 = immo_integrity_flags, (bVar6 & 2) != 0)))) {
          uVar7 = 0;
          do {
            *(undefined1 *)((uint3)(uVar7 + 0xe620 & 0x3fff) + 0x108000) =
                 *(undefined1 *)((uint3)(uVar7 + 0xe60c & 0x3fff) + 0x108000);
            (&immo_secret_shadow_cpl)[uVar7] =
                 ~*(byte *)((uint3)(uVar7 + 0xe620 & 0x3fff) + 0x108000);
            *(undefined1 *)((uint3)(uVar7 + 0xe60c & 0x3fff) + 0x108000) = 0;
            bVar6 = (char)uVar7 + 1;
            uVar7 = (ushort)bVar6;
          } while (bVar6 < 6);
          immo_alt_check_stored();
        }
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0x7f;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xbf;
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 & 0xfe;
        immo_alt_apply_authorize();
        immo_alt_state = 0x30;
        bVar6 = immo_auth_level_eval();
      }
    }
    else if (bVar6 == 0x30) {
      cVar5 = '\0';
      for (uVar7 = 0; (byte)uVar7 < 6; uVar7 = (ushort)(byte)((byte)uVar7 + 1)) {
        if ((&immo_alt_rx_code)[uVar7] == (&immo_secret_shadow)[uVar7]) {
          cVar5 = cVar5 + '\x01';
        }
      }
      if (((cVar5 == '\x06') && (bVar6 = immo_alt_flags_b, (bVar6 & 0x20) != 0)) &&
         (bVar6 = immo_alt_flags_a, (bVar6 & 1) != 0)) {
        uVar7 = 0;
        do {
          (&immo_alt_rx_code)[uVar7] = 0;
          *(undefined1 *)((uint3)(uVar7 + 0xe620 & 0x3fff) + 0x108000) = 0;
          (&immo_secret_shadow_cpl)[uVar7] = ~*(byte *)((uint3)(uVar7 + 0xe620 & 0x3fff) + 0x108000)
          ;
          bVar6 = (char)uVar7 + 1;
          uVar7 = (ushort)bVar6;
        } while (bVar6 < 6);
        immo_alt_check_stored();
        bVar6 = immo_disabled_authorize;
        immo_disabled_authorize = bVar6 | 1;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xf7;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xfb;
        immo_alt_flags_b = bVar6 & 0x7b;
        immo_alt_flags_b = bVar6 & 0x3b;
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 & 0xfe;
        bVar6 = 0x40;
        immo_alt_state = 0x40;
      }
      else {
        bVar6 = immo_alt_timer_c;
        if (bVar6 == 0) {
          bVar1 = immo_alt_flags_b;
          immo_alt_flags_b = bVar1 & 0xf7;
          bVar1 = immo_alt_flags_b;
          immo_alt_flags_b = bVar1 & 0xfb;
          immo_alt_state = 0x40;
        }
      }
    }
    else if (bVar6 == 0x40) {
      bVar6 = immo_alt_timer_b;
      if (((bVar6 == 0) && (bVar1 = immo_auth_counter, immo_auth_count_max <= bVar1)) &&
         (bVar1 = immo_alt_flags_a, (bVar1 & 0x80) == 0)) {
        immo_auth_count_dec();
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 | 0x80;
        bVar6 = immo_alt_flags_a;
      }
    }
    else if (bVar6 == 0x50) {
      bVar6 = immo_alt_timer_d;
      if (bVar6 == 0) {
        bVar6 = immo_disabled_authorize;
        immo_disabled_authorize = bVar6 | 1;
        bVar1 = immo_alt_flags_a;
        bVar6 = bVar1 & 0x10;
        if ((bVar1 & 0x10) != 0) {
          diag_event_counter_bump(3);
          bVar6 = immo_alt_flags_a;
          immo_alt_flags_a = bVar6 & 0xef;
          bVar6 = immo_alt_flags_a;
        }
      }
    }
    uVar7 = DAT_00fd4c;
    if ((uVar7 & 0x400) != 0) {
      bVar6 = immo_auth_grant();
    }
  }
  return bVar6;
}



//////// immo_alt_rx_unpack @ 13e23a  size 464
// callers: 12a966

/* [med/b37] [med/immo] unpack immo line samples F69D-F6A0 into flags E60B/E612, rx code E60C,
   challenge E616/E618 (100ms) */

byte immo_alt_rx_unpack(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  
  bVar6 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 & 0xfb;
    }
    else {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 | 4;
    }
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 & 0xef;
    }
    else {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 | 0x10;
    }
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 & 0xfd;
    }
    else {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 | 2;
    }
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 & 0xf7;
    }
    else {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 | 8;
    }
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 & 0xdf;
    }
    else {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 | 0x20;
    }
    bVar1 = immo_alt_flags_a;
    bVar6 = bVar1 & 2;
    if ((bVar1 & 2) != 0) {
      bVar6 = immo_alt_flags_a;
      if ((((bVar6 & 1) == 0) && (bVar6 = immo_alt_flags_a, (bVar6 & 8) != 0)) &&
         (bVar6 = immo_alt_flags_b, (bVar6 & 0x10) != 0)) {
        bVar6 = immo_alt_flags_a;
        if ((bVar6 & 4) == 0) {
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 | 0x40;
          uVar2 = DAT_00f6a0;
          immo_alt_rx_code = uVar2;
          uVar2 = DAT_00f69f;
          DAT_00e60d = uVar2;
          uVar2 = DAT_00f69e;
          DAT_00e60e = uVar2;
          uVar2 = immo_alt_line_buf;
          DAT_00e60f = uVar2;
        }
        else {
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 | 0x80;
          uVar2 = DAT_00f6a0;
          DAT_00e610 = uVar2;
          uVar2 = DAT_00f69f;
          DAT_00e611 = uVar2;
        }
      }
      bVar6 = immo_alt_flags_b;
      if (((bVar6 & 0x80) != 0) && (bVar6 = immo_alt_flags_b, (bVar6 & 0x40) != 0)) {
        bVar6 = 0;
        for (uVar5 = 0; (byte)uVar5 < 6; uVar5 = (ushort)(byte)((byte)uVar5 + 1)) {
          bVar6 = bVar6 | (&immo_alt_rx_code)[uVar5];
        }
        if (bVar6 == 0) {
          bVar6 = immo_alt_flags_a;
          immo_alt_flags_a = bVar6 & 0xfe;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0x7f;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xbf;
        }
        else {
          bVar6 = immo_alt_flags_a;
          immo_alt_flags_a = bVar6 | 1;
        }
      }
      bVar1 = immo_alt_flags_a;
      bVar6 = bVar1 & 8;
      if ((bVar1 & 8) == 0) {
        bVar1 = immo_alt_flags_b;
        bVar6 = bVar1 & 0x20;
        if ((bVar1 & 0x20) == 0) {
          bVar1 = immo_alt_flags_a;
          bVar6 = bVar1 & 4;
          if ((bVar1 & 4) == 0) {
            uVar2 = DAT_00f69f;
            uVar3 = DAT_00f6a0;
            bVar1 = DAT_00f69e;
            bVar6 = 0;
            immo_alt_challenge_lo = CONCAT11(uVar2,uVar3);
            immo_alt_challenge_hi = bVar1 & 0xf;
          }
        }
      }
    }
  }
  return bVar6;
}



//////// immo_alt_build_tx @ 13e40a  size 230
// callers: 12abf6

/* [med/b37] [med/immo] build immo response buffer F690-F696 from status bits and E5E2-E5EC */

ushort immo_alt_build_tx(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  
  uVar9 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    uVar9 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    uVar6 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar7 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    immo_alt_tx_status =
         (byte)((uVar9 & 0x40) >> 6) | (byte)(((uVar6 & 0x40) >> 6) << 1) |
         (byte)(((uVar7 & 0x40) >> 6) << 2);
    bVar1 = immo_alt_flags_b;
    if ((bVar1 & 4) != 0) {
      cVar3 = DAT_00e5e6;
      bVar1 = DAT_00e5e5;
      immo_alt_tx_buf = cVar3 << 4 | bVar1 >> 4;
      cVar3 = DAT_00e5e5;
      bVar1 = DAT_00e5e4;
      DAT_00f692 = cVar3 << 4 | bVar1 >> 4;
      cVar3 = DAT_00e5e4;
      bVar1 = DAT_00e5e3;
      DAT_00f693 = cVar3 << 4 | bVar1 >> 4;
      cVar3 = DAT_00e5e3;
      bVar1 = immo_challenge_buf;
      DAT_00f694 = cVar3 << 4 | bVar1 >> 4;
      bVar2 = immo_challenge_buf;
      uVar5 = immo_response_c;
      bVar1 = (byte)((ushort)bVar2 << 4) | (byte)((ushort)uVar5 >> 8);
      DAT_00f695 = bVar1;
      uVar4 = immo_response_c._0_1_;
      DAT_00f696 = uVar4;
      return CONCAT11((char)(((ushort)bVar2 << 4) >> 8),bVar1);
    }
    uVar4 = immo_alt_resp_alt;
    immo_alt_tx_buf = uVar4;
    uVar4 = DAT_00e5e8;
    DAT_00f692 = uVar4;
    uVar4 = DAT_00e5e9;
    DAT_00f693 = uVar4;
    uVar4 = DAT_00e5ea;
    DAT_00f694 = uVar4;
    uVar4 = DAT_00e5eb;
    DAT_00f695 = uVar4;
    bVar1 = DAT_00e5ec;
    uVar9 = (ushort)bVar1;
    DAT_00f696 = bVar1;
  }
  return uVar9;
}



//////// immo_alt_check_stored @ 13e4f0  size 146
// callers: 13d8ae 13959a 13dd06

/* [med/b37] [med/immo] verify stored code E620-E625 vs complement E626-E62B, set E299 bits and
   E60B.0 */

byte immo_alt_check_stored(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  bool bVar5;
  
  bVar2 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    bVar5 = false;
    bVar4 = 0;
    for (uVar3 = 0; (byte)uVar3 < 6; uVar3 = (ushort)(byte)((byte)uVar3 + 1)) {
      bVar4 = bVar4 | *(byte *)(uVar3 + 0xe620);
      if ((&immo_secret_shadow_cpl)[uVar3] !=
          (byte)~*(byte *)((uint3)(uVar3 + 0xe620 & 0x3fff) + 0x108000)) {
        bVar5 = true;
      }
    }
    if (bVar5) {
      bVar2 = immo_integrity_flags;
      immo_integrity_flags = bVar2 | 2;
      bVar2 = immo_integrity_flags;
      bVar2 = bVar2 & 0xfe;
      immo_integrity_flags = bVar2;
    }
    else {
      bVar2 = immo_integrity_flags;
      immo_integrity_flags = bVar2 & 0xfd;
      bVar2 = immo_integrity_flags;
      if (bVar4 == 0) {
        bVar2 = immo_integrity_flags;
        immo_integrity_flags = bVar2 & 0xfe;
        bVar2 = immo_integrity_flags;
        bVar4 = immo_alt_flags_b;
        immo_alt_flags_b = bVar4 | 1;
        uVar1 = immo_alt_flags_b;
      }
      else {
        bVar2 = bVar2 | 1;
        immo_integrity_flags = bVar2;
        bVar4 = immo_alt_flags_b;
        immo_alt_flags_b = bVar4 & 0xfe;
        uVar1 = immo_alt_flags_b;
      }
    }
  }
  return bVar2;
}



//////// immo_alt_is_authorized @ 13e582  size 32
// callers: 129b84 128ab4 128af0 12e48e 13bad2 129302

/* [high/b37] [high/immo] returns 1 if coded authorize byte E5D0==0x0F, else 0 (0xF0=locked) */

undefined1 immo_alt_is_authorized(void)

{
  char cVar1;
  
  cVar1 = DAT_00e5d0;
  if (cVar1 == -0x10) {
    return 0;
  }
  cVar1 = DAT_00e5d0;
  if (cVar1 == '\x0f') {
    return 1;
  }
  return 0;
}



//////// immo_alt_apply_authorize @ 13e5a2  size 92
// callers: 13dd06

/* [low/b37] [med/immo] set E5D0 authorized(0x0F)/locked(0xF0) by timer E61A +
   immo_disabled_authorize, notify enable/telltale hooks */

void immo_alt_apply_authorize(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  char cVar4;
  
  cVar4 = immo_alt_timer_a;
  if ((cVar4 == '\0') && (bVar3 = immo_disabled_authorize, (bVar3 & 1) != 0)) {
    DAT_00e5d0 = 0xf;
    cVar4 = immo_auth_complete_query();
    if (cVar4 == '\0') {
      cVar2 = immo_alt_authorize_prev;
      cVar4 = DAT_00e5d0;
      if (cVar2 != cVar4) {
        inj_force_off_wrap2();
        out_driver_reinit_request();
      }
    }
  }
  else {
    DAT_00e5d0 = 0xf0;
    cVar4 = immo_auth_complete_query();
    if (cVar4 == '\0') {
      cVar2 = immo_alt_authorize_prev;
      cVar4 = DAT_00e5d0;
      if (cVar2 != cVar4) {
        out_driver_reinit_sync();
        inj_release_wrap();
      }
    }
  }
  uVar1 = DAT_00e5d0;
  immo_alt_authorize_prev = uVar1;
  return;
}



//////// in_clear_debounce @ 13e5fe  size 10
// callers: 

/* [med/b37] [med/sens] clear input debounce state FD6C.8, FD52.7, counter E29B (no callers) */

void in_clear_debounce(void)

{
  ushort uVar1;
  
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0xfeff;
  uVar1 = DAT_00fd4c;
  DAT_00fd4c = uVar1 & 0xefff;
  in_debounce_cnt = 0;
  return;
}



//////// out_clear_fd76_2_fdd6_5 @ 13e608  size 6
// callers: 138da6

/* [high/e3_i] clear output-image bits FD76.2 and FDD6.5 set by in_debounce_p29 (E2
   out_clear_fd7a2_fdd66) */

void out_clear_fd76_2_fdd6_5(void)

{
  ushort uVar1;
  
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xfffb;
  uVar1 = DAT_00fdd6;
  DAT_00fdd6 = uVar1 & 0xffdf;
  return;
}



//////// in_debounce_p29 @ 13e60e  size 76
// callers: 139276

/* [med/b37] [med/sens] 4ms 3-count debounce of io_p2_debounced bit9 (P2.9) -> FD52.7 + output bits
   FD7A.2/FDD6.6 */

void in_debounce_p29(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = eng_throttle_flags;
  uVar4 = io_p2_debounced;
  uVar3 = eng_throttle_flags;
  eng_throttle_flags = uVar3 & 0xfeff | ((uVar4 & 0x200) >> 9 ^ 1) << 8;
  if (((uVar2 & 0x100) != 0x100) && (uVar2 = DAT_00fd4c, (uVar2 & 0x1000) == 0)) {
    bVar1 = in_debounce_cnt;
    if (bVar1 < 3) {
      in_debounce_cnt = bVar1 + 1;
      return;
    }
    uVar2 = DAT_00fd4c;
    DAT_00fd4c = uVar2 | 0x1000;
    in_debounce_cnt = 0;
    uVar2 = status_fd7a;
    status_fd7a = uVar2 | 4;
    uVar2 = DAT_00fdd6;
    DAT_00fdd6 = uVar2 | 0x20;
    return;
  }
  uVar2 = eng_throttle_flags;
  if (((uVar2 & 0x100) != 0) || (uVar2 = DAT_00fd4c, (uVar2 & 0x1000) == 0)) {
    in_debounce_cnt = 0;
    return;
  }
  bVar1 = in_debounce_cnt;
  if (bVar1 < 3) {
    in_debounce_cnt = bVar1 + 1;
    return;
  }
  uVar2 = DAT_00fd4c;
  DAT_00fd4c = uVar2 & 0xefff;
  in_debounce_cnt = 0;
  return;
}



//////// lib_interp1d_u8_equidistant @ 13e65a  size 64
// callers: 12dcfc 1343ce 1327f2 13962e 131f94 13a41c 13c0a2 130bc4 12d02e 12690e 13a692 13bca6 139dea 13a0de 12c0f6 132368 13198a 130e64 12e526 130812 137efe 12d9a8 13878c 13c18c 139eda 12d136 129196 138380 1323ce 136d7e 12d526 132584 13b0c8 13c344 129608 12df74 12f470 1239be 13075c 12d494 13e69a 1328ca 138526 13c884 13a018 139a56 13c390 137dea 13b542 129108 12962c 128d58 13c744 129020 13c35a 137422 13253c 13b9a8 13847a 13094c 13adfa 137b70 128b9c 13227c 12eb74 12e1f6 1337b4 136006 12d18e 1382cc 12555a 13a2d6 12d726 12cda8 1325ea 137d40 12bb72

/* [high/os] 1D byte table, equidistant axis */

short lib_interp1d_u8_equidistant(short param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = (ushort)*(byte *)((uint3)(param_2 & 0x3fff) + 0x108000);
  uVar1 = param_1 + (param_3 & 0xff) / uVar2;
  return (ushort)*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) +
         (short)(((ushort)*(byte *)((uint3)(uVar1 + 1 & 0x3fff) + 0x108000) -
                 (ushort)*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000)) * ((param_3 & 0xff) % uVar2)
                ) / (short)(ushort)*(byte *)((uint3)(param_2 & 0x3fff) + 0x108000);
}



//////// lib_interp2d_u8_equidistant @ 13e69a  size 172
// callers: 13a692 12b9fe 126b92 13656a 128d58 131052 129020

/* [high/os] 2D byte map, equidistant axes */

short lib_interp2d_u8_equidistant(short param_1,ushort param_2,ushort param_3,undefined1 param_4)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = (ushort)*(byte *)((uint3)(param_2 & 0x3fff) + 0x108000);
  sVar1 = 0x100 / *(byte *)((uint3)(param_2 + 1 & 0x3fff) + 0x108000) + 1;
  param_1 = param_1 + ((param_3 & 0xff) / uVar2) * sVar1;
  uVar3 = lib_interp1d_u8_equidistant(param_1,param_2 + 1,param_4,param_3);
  param_1 = param_1 + sVar1;
  uVar4 = lib_interp1d_u8_equidistant(param_1,param_2 + 1,param_4,param_1);
  return (short)(((uVar4 & 0xff) - (uVar3 & 0xff)) * ((param_3 & 0xff) % uVar2)) /
         (short)(ushort)*(byte *)((uint3)(param_2 & 0x3fff) + 0x108000) + (uVar3 & 0xff);
}



//////// lib_axis_save_x @ 13e746  size 30
// callers: 126b92 13062a 1343ce 129a8a 13a08c 12ed3a 13b542 12a65a 13656a 12c0f6 12f976 12b6aa 125dbe 1239be 12bb72

/* [high/os] save X search state */

void lib_axis_save_x(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00f7b2;
  lib_frac_x_den = uVar1;
  uVar1 = DAT_00f7b4;
  lib_frac_x_num = uVar1;
  uVar2 = tbl_saved_rpm_row;
  lib_axis_idx_x = uVar2;
  uVar1 = DAT_00fd4c;
  uVar3 = DAT_00fd4c;
  uVar4 = DAT_00fd4c;
  DAT_00fd4c = uVar4 & 0xdfff | (uVar3 >> 0xf) << 0xd;
  return;
}



//////// lib_axis_restore_x @ 13e764  size 30
// callers: 126d16

/* [high/os] restore X search state */

void lib_axis_restore_x(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = lib_frac_x_den;
  DAT_00f7b2 = uVar2;
  uVar2 = lib_frac_x_num;
  DAT_00f7b4 = uVar2;
  uVar1 = lib_axis_idx_x;
  tbl_saved_rpm_row = uVar1;
  uVar2 = DAT_00fd4c;
  uVar3 = DAT_00fd4c;
  uVar4 = DAT_00fd4c;
  DAT_00fd4c = uVar4 & 0x7fff | ((uVar3 & 0x2000) >> 0xd) << 0xf;
  return;
}



//////// hw_init_cc28_dash_pwm @ 13e782  size 70
// callers: 12b2bc

/* [med/b37] [med/out] init CC28 compare PWM on P7.4 (dash/tacho) from out_dash_pwm_high/period on
   T8 */

void hw_init_cc28_dash_pwm(void)

{
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  
  uVar3 = P7;
  P7 = uVar3 | 0x10;
  uVar3 = ODP7;
  ODP7 = uVar3 & 0xffef;
  uVar3 = DP7;
  DP7 = uVar3 | 0x10;
  uVar3 = out_dash_flags;
  out_dash_flags = uVar3 & 0xbfff;
  uVar3 = flags_fd66;
  flags_fd66 = uVar3 | 1;
  uVar3 = flags_fd66;
  flags_fd66 = uVar3 & 0xfffd;
  uVar1 = out_dash_pwm_high;
  out_dash_cc28_high = uVar1;
  uVar1 = out_dash_pwm_period;
  out_dash_cc28_period = uVar1;
  uVar1 = os_ms_counter;
  out_dash_cc28_update_ms = uVar1;
  uVar3 = CCM7;
  CCM7 = uVar3 & 0xfff0;
  sVar2 = T8;
  sVar4 = out_dash_cc28_high;
  CC28 = sVar2 + sVar4;
  CC28IC = 0x10;
  uVar3 = CCM7;
  CCM7 = uVar3 & 0xfff0 | 0xe;
  uVar3 = CC28IC;
  CC28IC = uVar3 | 0x40;
  return;
}



//////// hw_cc28_irq_disable @ 13e7c8  size 6
// callers: 12b03e 118650

/* [high/b37] [high/out] clear CC28IC bit6 (disable CC28 compare interrupt / dash PWM) */

void hw_cc28_irq_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC28IC;
  CC28IC = uVar1 & 0xffbf;
  return;
}



//////// stub_ret_12ffd0 @ 13e7ce  size 6
// callers: 13299c

/* [high/b26] empty function (single RET), module-table slot */

void stub_ret_12ffd0(void)

{
  return;
}



//////// stub_ret_12ffd6 @ 13e7d4  size 6
// callers: 132b66

/* [high/b26] empty function (single RET), no-op hook */

void stub_ret_12ffd6(void)

{
  return;
}



//////// stub_ret_12ffdc @ 13e7da  size 6
// callers: 13299c

/* [high/b26] empty function (single RET), no-op hook */

void stub_ret_12ffdc(void)

{
  return;
}



//////// stub_ret_12ffe2 @ 13e7e0  size 6
// callers: 132b66

/* [high/b26] empty function (single RET), no-op hook */

void stub_ret_12ffe2(void)

{
  return;
}



//////// crank_cc15_capture_ready @ 13e7e6  size 24
// callers: 13299c 132c12

/* [med/b26] arm CC15 capture latch; return 1 when a crank edge captured and not yet synced */

undefined1 crank_cc15_capture_ready(void)

{
  ushort uVar1;
  
  uVar1 = out_dash_flags;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = CC15IC;
    CC15IC = uVar1 & 0xff7f;
    uVar1 = out_dash_flags;
    out_dash_flags = uVar1 | 0x1000;
  }
  uVar1 = CC15IC;
  if (((uVar1 & 0x80) == 0) || (uVar1 = sync_status, (uVar1 & 0x100) != 0)) {
    return 0;
  }
  return 1;
}



//////// os_reset_clean @ 13e7fe  size 10
// callers: 121a54 13dba0 12aa6c

/* [high/os] clear run marker and SRST */

void os_reset_clean(void)

{
  os_run_marker_clear();
  do {
    __software_reset();
  } while( true );
}



//////// os_nop_stub @ 13e808  size 2
// callers: 

/* [high/b37] [high/os] empty function (return only), no callers */

void os_nop_stub(void)

{
  return;
}



//////// os_run_marker_clear @ 13e80a  size 14
// callers: 13e7fe

/* [high/os] 0xE7B0/0xE7B2 = 0 */

void os_run_marker_clear(void)

{
  Ram00e7b0 = 0;
  Ram00e7b2 = 0;
  return;
}



//////// nv_check_eep_wrap @ 13e818  size 16
// callers: 1387c6

/* [med/os] calls 0x118D72, returns USR0 */

void nv_check_eep_wrap(void)

{
  ushort uVar1;
  
  nvm_check_restored_consistency();
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}



//////// lib_clr_usr0 @ 13e828  size 4
// callers: 1387c6 138cee

/* [high/os] clear PSW.USR0 */

void lib_clr_usr0(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}



//////// os_reinit_idle_crank_wdt @ 13e82c  size 14
// callers: 138d7a 138bde

/* [med/b37] [med/os] soft re-init: reload idle stepper (118cf2), clear crank_phase_saved+nvm bit1,
   clear wdt reset count */

void os_reinit_idle_crank_wdt(void)

{
  idle_stepper_reset_params();
  crank_phase_state_reset();
  os_wdt_reset_cnt_clear();
  return;
}



//////// kwp_clear_proto_flags @ 13e83a  size 10
// callers: 1387c6

/* [med/b37] [med/kwp] wrapper clearing kline_proto_flags bits 0-3 via 11bcba */

void kwp_clear_proto_flags(void)

{
  kline_proto_flags_clear();
  return;
}



//////// os_clear_diag_counters @ 13e844  size 22
// callers: 138d7a 138d50 138bde

/* [med/b37] [med/os] clear diag/reset counters: E720/E722, E62E-E633, E63E-E641, nvm_block_dtc.0 */

void os_clear_diag_counters(void)

{
  crank_phase_cnt_clear();
  os_reset_counters_clear();
  hw_driver_err_clear();
  dtc_clear_block_bit0();
  return;
}



//////// out_ign_knock_off @ 13e85a  size 22
// callers: 129988

/* [med/b37] [med/out] disable ignition/knock outputs: P8.7=0, hw_ign_outputs_off(0x80),
   boot_mode_bits&=~0x400, cc0 off */

void out_ign_knock_off(void)

{
  ushort uVar1;
  
  uVar1 = P8;
  P8 = uVar1 & 0xff7f;
  hw_ign_outputs_off(0x80);
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xfbff;
  hw_cc0_output_off();
  return;
}



//////// os_hook_power_on @ 13e870  size 50
// callers: 1287de

/* [med/os] power-state hook: PWM0 init, boot svc [0x21E], CC outputs enable (DP2) */

void os_hook_power_on(void)

{
  ushort uVar1;
  
  uVar1 = ssc_state_flags;
  if ((uVar1 & 2) == 0) {
    hw_init_pwm0();
    idle_stepper_clr_refstate();
    os_far_call();
    uVar1 = DP2;
    DP2 = uVar1 | 2;
    uVar1 = DP2;
    DP2 = uVar1 | 4;
    uVar1 = DP2;
    DP2 = uVar1 | 0x2000;
    uVar1 = DP2;
    DP2 = uVar1 | 0x4000;
    uVar1 = DP2;
    DP2 = uVar1 | 0x800;
    uVar1 = DP2;
    DP2 = uVar1 | 0x1000;
  }
  else {
    uVar1 = ssc_state_flags;
    ssc_state_flags = uVar1 & 0xfffd;
  }
  return;
}



//////// os_hook_power_down @ 13e8a2  size 22
// callers: 1287de

/* [med/os] PWM0 off, DP2 outputs to input */

void os_hook_power_down(void)

{
  ushort uVar1;
  
  hw_pwm0_off();
  uVar1 = DP2;
  DP2 = uVar1 & 0xdfff;
  uVar1 = DP2;
  DP2 = uVar1 & 0xbfff;
  uVar1 = DP2;
  DP2 = uVar1 & 0xf7ff;
  uVar1 = DP2;
  DP2 = uVar1 & 0xefff;
  uVar1 = DP2;
  DP2 = uVar1 & 0xfffd;
  uVar1 = DP2;
  DP2 = uVar1 & 0xfffb;
  return;
}



//////// os_hook_task9_ph0 @ 13e8b8  size 22
// callers: 139276

/* [med/os] 4 ms hook: boot svc 0x216, P2 debounce, SPI refresh, vbat params */

void os_hook_task9_ph0(void)

{
  os_boot_svc_216();
  io_debounce_p2_inputs();
  out_spi_refresh_4ms();
  vbat_params_4ms();
  return;
}



//////// os_hook_task7 @ 13e8ce  size 26
// callers: 13932a

/* [med/os] 8 ms hook: boot svc [0x222], 0x11B6CE */

void os_hook_task7(void)

{
  os_far_call();
  can_timeout_8ms();
  return;
}



//////// os_hook_task6 @ 13e8e8  size 14
// callers: 1393f4

/* [med/os] 16 ms hook: 0x117DDC, 0x119034 */

void os_hook_task6(void)

{
  pwr_supply_sync_ok_flag();
  idle_stepper_position();
  return;
}



//////// os_hook_task4 @ 13e8f6  size 14
// callers: 139484

/* [med/os] 32 ms hook: 0x11A09E, 0x11B76C */

void os_hook_task4(void)

{
  pwr_supply_monitor_32ms();
  can_timeout_32ms();
  return;
}



//////// os_hook_task3 @ 13e904  size 14
// callers: 1394d8

/* [med/os] 64 ms hook: 0xF772 <- cal 0x25E */

void os_hook_task3(void)

{
  sync_phase_tooth_threshold = DAT_10805e;
  return;
}



//////// os_hook_job2 @ 13e912  size 10
// callers: 13951c

/* [med/os] 128 ms hook: 0x11B7A4 */

void os_hook_job2(void)

{
  can_timeout_128ms();
  return;
}



//////// os_nop_stub2 @ 13e91c  size 6
// callers: 

/* [high/b37] [high/os] empty function (return only), no callers */

void os_nop_stub2(void)

{
  return;
}



//////// os_hook_job6 @ 13e922  size 6
// callers: 139578

/* [high/os] empty hook */

void os_hook_job6(void)

{
  return;
}



//////// os_hook_job7 @ 13e928  size 14
// callers: 13959a

/* [med/os] 1 s hook: decrement 0xF6D9 */

void os_hook_job7(void)

{
  lib_dec_byte_if_nonzero(0xf6d9);
  return;
}



//////// os_hook_job8 @ 13e936  size 6
// callers: 1395d6

/* [high/os] empty hook */

void os_hook_job8(void)

{
  return;
}



//////// hw_init_cc27_sampler @ 13e93c  size 26
// callers: 11858e

/* [high/e3_i] init CC27 as 4.1 ms P2.10 sampler (E2 0x13dd02); port map wrongly named it
   hw_init_os_tick_cc26 */

void hw_init_cc27_sampler(void)

{
  short sVar1;
  ushort uVar2;
  
  Ram00f176 = 0x55;
  uVar2 = CCM6;
  CCM6 = uVar2 & 0xfff | 0xd000;
  sVar1 = T1;
  CC27 = sVar1 + 0x401;
  uVar2 = DP2;
  DP2 = uVar2 & 0xfbff;
  return;
}



//////// hw_cc24_26_mode_off @ 13e956  size 6
// callers: 

/* [high/e3_i] CCM6 &= 0x0FFF: disable CC24..CC26 modes (E2 0x13dd1c; no Ghidra entry in E3) */

void hw_cc24_26_mode_off(void)

{
  ushort uVar1;
  
  uVar1 = CCM6;
  CCM6 = uVar1 & 0xfff;
  return;
}



//////// hw_engine_outputs_off @ 13e95c  size 22
// callers: 

/* [high/e3_i] outputs-off marker 0xF6F6=0xA5 then injector/coil/knock outputs off (E2 0x13dd22; no
   Ghidra entry) */

void hw_engine_outputs_off(void)

{
  os_poweroff_flag = 0xa5;
  hw_outputs_off_cc11_14();
  hw_ign_outputs_init();
  hw_cc0_output_off();
  return;
}



//////// os_srst_loop @ 13e972  size 6
// callers: 

/* [high/e3_i] SRST in an endless loop (E2 0x13dd38; no Ghidra entry) */

void os_srst_loop(void)

{
  do {
    __software_reset();
  } while( true );
}



//////// os_stub_ret_a_2 @ 13e978  size 2
// callers: 

/* [high/e3_i] single RETS after os_srst_loop (E2 0x13dd3e; no Ghidra entry) */

void os_stub_ret_a_2(void)

{
  return;
}



//////// hw_init_cc7_capture @ 13e97a  size 30
// callers: 11e2aa 11858e

/* [high/e3_i] CC7/P2.7 falling-edge capture init; clears FD54.5, sets FD54.6, clears FD54.4, zeroes
   0xF8B4/0xF8B6 (E2 0x13dd40) */

void hw_init_cc7_capture(void)

{
  ushort uVar1;
  
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xff7f;
  uVar1 = DP2;
  DP2 = uVar1 & 0xff7f;
  uVar1 = CCM1;
  CCM1 = uVar1 & 0xfff | 0xa000;
  CC7IC = 0x4f;
  uVar1 = DAT_00fd54;
  DAT_00fd54 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd54;
  DAT_00fd54 = uVar1 | 0x40;
  uVar1 = DAT_00fd54;
  DAT_00fd54 = uVar1 & 0xffef;
  cc7_high_time = 0;
  cc7_low_time = 0;
  return;
}



//////// hw_cc7_int_disable @ 13e998  size 4
// callers: 

/* [high/e3_i] CC7IC &= ~0x40 (E2 0x13dd5e) */

void hw_cc7_int_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC7IC;
  CC7IC = uVar1 & 0xffbf;
  return;
}



//////// os_power_off @ 13e99c  size 50
// callers: 128a48 1287de

/* [high/e3_i] controlled shutdown: IEN off, ADC single channel, clear run markers, release P6.6,
   wait for supply decay, SRST (E2 0x13dd62) */

void os_power_off(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xf7ff;
  ADCON = 0xd;
  uVar1 = ADCON;
  ADCON = uVar1 & 0xff7f;
  uVar1 = ADCON;
  ADCON = uVar1 | 0x80;
  Ram00e7b0 = 0;
  Ram00e7b2 = 0;
  uVar1 = P6;
  P6 = uVar1 & 0xffbf;
  while (cVar2 = os_power_off_voltage_low(), cVar2 != '\0') {
    WDTCON = 0xf101;
    __service_watchdog();
  }
  do {
    __software_reset();
  } while( true );
}



//////// os_stub_ret_b @ 13e9ce  size 2
// callers: 

/* [high/e3_i] single RETS after os_power_off (E2 0x13dd94; no Ghidra entry) */

void os_stub_ret_b(void)

{
  return;
}



//////// os_power_off_voltage_low @ 13e9d0  size 52
// callers: 13e99c

/* [high/e3_i] average 8 ADC samples, return avg>>3 < 0x8E (E2 0x13dd96) */

bool os_power_off_voltage_low(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  
  cVar2 = '\b';
  uVar3 = 0;
  while (cVar2 != '\0') {
    uVar1 = ADCON;
    if ((uVar1 & 0x100) == 0) {
      uVar1 = ADDAT;
      uVar3 = uVar3 + (uVar1 & 0x3ff);
      cVar2 = cVar2 + -1;
      uVar1 = ADCON;
      ADCON = uVar1 & 0xff7f;
      uVar1 = ADCON;
      ADCON = uVar1 | 0x80;
    }
  }
  return uVar3 >> 3 < 0x8e;
}



//////// crank_phase_bit_set @ 13ea04  size 4
// callers: 

/* [high/e3_i] nvm_status_word (0xFDFA) |= 2 (E2 0x13ddca) */

void crank_phase_bit_set(void)

{
  ushort uVar1;
  
  uVar1 = nvm_status_word;
  nvm_status_word = uVar1 | 2;
  return;
}



//////// crank_phase_bit_clear @ 13ea08  size 4
// callers: 1253ee

/* [high/b38] clear nvm_status_word.1 (crank half/phase select bit) */

void crank_phase_bit_clear(void)

{
  ushort uVar1;
  
  uVar1 = nvm_status_word;
  nvm_status_word = uVar1 & 0xfffd;
  return;
}



//////// crank_phase_cnt_clear @ 13ea0c  size 10
// callers: 1253ee 13e844

/* [high/e3_i] 0xE778 = 0xE77A = 0 (E2 0x13ddd2, counters were 0xE720/0xE722) */

void crank_phase_cnt_clear(void)

{
  crank_phase_agree_cnt_a = 0;
  crank_phase_agree_cnt_b = 0;
  return;
}



//////// crank_phase_state_reset @ 13ea16  size 8
// callers: 13e82c

/* [high/e3_i] crank_phase_saved 0xE791 = 0, clear FDFA.1 (E2 0x13dddc) */

void crank_phase_state_reset(void)

{
  ushort uVar1;
  
  crank_phase_saved = 0;
  uVar1 = nvm_status_word;
  nvm_status_word = uVar1 & 0xfffd;
  return;
}



//////// flash_program_copy @ 13ea1e  size 52
// callers: 119c7c 119368 122104

/* [high/e3_i] stage 4 args at 0xFC8C..0xFC92, far-call flash program routine, set FD52.15 unless
   boot (E2 0x13dde4) */

void flash_program_copy(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  ushort uVar1;
  
  flash_op_addr = param_1;
  DAT_00fc8e = param_2;
  flash_op_src = param_3;
  flash_op_len = param_4;
  os_far_call(param_1,param_2,param_3,param_4);
  uVar1 = boot_mode_bits;
  if ((uVar1 & 1) == 0) {
    uVar1 = eep_status_flags;
    eep_status_flags = uVar1 | 0x8000;
  }
  return;
}



//////// flash_erase_page @ 13ea52  size 32
// callers: 119368

/* [med/nvm] erase an EEPROM sub-page/bank */

void flash_erase_page(undefined2 param_1,undefined2 param_2)

{
  flash_op_addr = param_1;
  DAT_00fc8e = param_2;
  os_far_call(param_1,param_2);
  return;
}



//////// nv_write_u8_cs @ 13ea72  size 24
// callers: 1272f0 127790 11f11e 12806e 127492 13bad2 127a98 12786c 12f69a 12eabe 13b98c 11f858 12eb1a 12eed2 11f50c 13b9a8

/* [high/e3_i] write byte into NVM RAM and keep 0xE780 checksum consistent (E2 0x13de40) */

void nv_write_u8_cs(ushort param_1,byte param_2)

{
  short sVar1;
  
  sVar1 = nvm_shared_block;
  nvm_shared_block =
       ((ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) + sVar1) - (ushort)param_2;
  *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_2;
  return;
}



//////// nv_write_u16_cs @ 13ea8a  size 40
// callers: 12d880 1272f0 127790 12786c 12cd3a 11f11e 12806e 127492 11fc2a 11fc08 11f50c 127a98

/* [high/e3_i] write word into NVM RAM and keep 0xE780 checksum consistent (E2 0x13de58) */

void nv_write_u16_cs(ushort param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = nvm_shared_block;
  nvm_shared_block =
       (((ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) + sVar1 +
        (ushort)*(byte *)((uint3)(param_1 + 1 & 0x3fff) + 0x108000)) - (param_2 & 0xff)) -
       (param_2 >> 8);
  *(ushort *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_2;
  return;
}



//////// lib_store_triple_w @ 13eab2  size 16
// callers: 

/* [high/e3_i] store v, v+1, v+2 words to three addresses (E2 0x13de80); not
   obd_m01_pid_unsupported_case */

void lib_store_triple_w(ushort param_1,ushort param_2,ushort param_3,short param_4)

{
  *(short *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_4;
  *(short *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_4 + 1;
  *(short *)((uint3)(param_3 & 0x3fff) + 0x108000) = param_4 + 2;
  return;
}



//////// lib_store_pair_6393 @ 13eac2  size 12
// callers: 13ec30

/* [high/e3_i] store v and v-0x6393 (E2 0x13de90) */

void lib_store_pair_6393(ushort param_1,ushort param_2,short param_3)

{
  *(short *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_3;
  *(short *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_3 + -0x6393;
  return;
}



//////// lib_check_triple_w @ 13eace  size 28
// callers: 

/* [high/e3_i] check word triple, PSW.USR0 = bad (E2 0x13de9c; no Ghidra entry) */

void lib_check_triple_w(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  
  if ((*(short *)((uint3)(param_2 & 0x3fff) + 0x108000) ==
       *(short *)((uint3)(param_1 & 0x3fff) + 0x108000) + 1) &&
     (*(short *)((uint3)(param_3 & 0x3fff) + 0x108000) ==
      *(short *)((uint3)(param_1 & 0x3fff) + 0x108000) + 2)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}



//////// lib_check_pair_6393 @ 13eaea  size 20
// callers: 13ec30

/* [high/os] check [a]==[b]+0x6393 (USR0=bad) */

void lib_check_pair_6393(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if (*(short *)((uint3)(param_1 & 0x3fff) + 0x108000) ==
      *(short *)((uint3)(param_2 & 0x3fff) + 0x108000) + 0x6393) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}



//////// lib_store_triple_b @ 13eafe  size 18
// callers: 118daa

/* [high/e3_i] store v, v+1, v+2 bytes (E2 0x13decc) */

void lib_store_triple_b(ushort param_1,ushort param_2,ushort param_3,char param_4)

{
  *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_4;
  *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_4 + '\x01';
  *(char *)((uint3)(param_3 & 0x3fff) + 0x108000) = param_4 + '\x02';
  return;
}



//////// lib_store_pair_93_b @ 13eb10  size 14
// callers: 128a24 1287de

/* [high/e3_i] store byte v and v-0x93 (E2 0x13dede) */

void lib_store_pair_93_b(ushort param_1,ushort param_2,char param_3)

{
  *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_3;
  *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_3 + 'm';
  return;
}



//////// lib_check_triple_b @ 13eb1e  size 28
// callers: 118e2a

/* [med/os] check byte triple (USR0) */

void lib_check_triple_b(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  
  if ((*(char *)((uint3)(param_2 & 0x3fff) + 0x108000) ==
       (char)(*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + '\x01')) &&
     (*(char *)((uint3)(param_3 & 0x3fff) + 0x108000) ==
      (char)(*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + '\x02'))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}



//////// lib_check_pair_93_b @ 13eb3a  size 20
// callers: 128a34

/* [high/os] byte pair check */

void lib_check_pair_93_b(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) ==
      (char)(*(char *)((uint3)(param_2 & 0x3fff) + 0x108000) + -0x6d)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}



//////// nv_checksum_check @ 13eb4e  size 22
// callers: 1387c6 138cee 1287de

/* [high/os] verify 0xE780 + sum(0xE7C0..0xE7FF) == 0x539C (PSW.USR0=bad) */

void nv_checksum_check(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  
  sVar3 = nv_checksum_sum();
  sVar1 = nvm_shared_block;
  if (sVar3 + sVar1 == 0x539c) {
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf;
    return;
  }
  uVar2 = PSW;
  PSW = uVar2 | 0x40;
  return;
}



//////// nv_checksum_update @ 13eb64  size 16
// callers: 138d7a 138bde

/* [high/os] recompute 0xE780 */

void nv_checksum_update(void)

{
  short sVar1;
  
  sVar1 = nv_checksum_sum();
  nvm_shared_block = 0x539c - sVar1;
  return;
}



//////// nv_clear_e7c0 @ 13eb74  size 26
// callers: 1387c6 1287de

/* [high/os] clear 0xE7C0..0xE7FF, cs=0xFFFF */

void nv_clear_e7c0(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xe7c0; uVar1 < 0xe7ff; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  nvm_shared_block = 0xffff;
  return;
}



//////// nv_clear_e780 @ 13eb8e  size 42
// callers: 1387c6 118650

/* [high/os] clear 0xE780..0xE79F and 0xFDFA */

void nv_clear_e780(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xe780; uVar1 < 0xe79f; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  for (uVar1 = 0xfdfa; uVar1 < 0xfdfb; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  return;
}



//////// nv_clear_e7a0 @ 13ebb8  size 42
// callers: 1287de

/* [high/os] clear 0xE7A0..0xE7BF and 0xFDFC.. */

void nv_clear_e7a0(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xe7a0; uVar1 < 0xe7bf; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  for (uVar1 = 0xfdfc; uVar1 < 0xfdff; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  return;
}



//////// nv_clear_e61e @ 13ebe2  size 42
// callers: 1387c6

/* [high/os] clear 0xE61E..0xE77D and 0xFDD0..0xFDF9 */

void nv_clear_e61e(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xe61e; uVar1 < 0xe77d; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  for (uVar1 = 0xfdd0; uVar1 < 0xfdf9; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  return;
}



//////// os_fatal_64_a @ 13ec0c  size 4
// callers: 138cee

/* [high/os] trap 0x64 wrapper */

void os_fatal_64_a(void)

{
  isr_vec64_trap_fatal_reset();
  return;
}



//////// os_fatal_64_b @ 13ec10  size 4
// callers: 

/* [high/os] trap 0x64 wrapper */

void os_fatal_64_b(void)

{
  isr_vec64_trap_fatal_reset();
  return;
}



//////// os_fatal_64_c @ 13ec14  size 4
// callers: 138cee

/* [high/os] trap 0x64 wrapper */

void os_fatal_64_c(void)

{
  isr_vec64_trap_fatal_reset();
  return;
}



//////// nv_checksum_sum @ 13ec18  size 24
// callers: 13eb4e 13eb64

/* [high/os] byte sum 0xE7C0..0xE7FF */

short nv_checksum_sum(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = 0;
  for (uVar2 = 0xe7c0; uVar2 < 0xe800; uVar2 = uVar2 + 1) {
    sVar1 = sVar1 + (ushort)*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000);
  }
  return sVar1;
}



//////// os_reset_reason_update @ 13ec30  size 138
// callers: 11858e

/* [high/os] updates reset-reason counters 0xE62E..0xE632 from 0xE7AC pair / run marker 0xE7B0 */

void os_reset_reason_update(void)

{
  char cVar1;
  ushort uVar2;
  
  lib_check_pair_6393(0xe7ac,0xe7ae);
  uVar2 = PSW;
  if ((((uVar2 & 0x40) == 0) && (uVar2 = os_fatal_reason_ptr, 0xe62d < uVar2)) && (uVar2 < 0xe633))
  {
    if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) != -1) {
      *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) + '\x01';
    }
  }
  else {
    uVar2 = boot_reset_selftest_status;
    if ((uVar2 & 1) == 0) {
      lib_check_pair_6393(0xe7b0,0xe7b2);
      uVar2 = PSW;
      if ((((uVar2 & 0x40) != 0) || (uVar2 = Ram00e7b0, uVar2 < 0xe62e)) || (0xe632 < uVar2))
      goto LAB_13ec9c;
    }
    uVar2 = Ram00e7b0;
    if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) != -1) {
      cVar1 = os_reset_cnt_unexpected;
      os_reset_cnt_unexpected = cVar1 + '\x01';
    }
  }
LAB_13ec9c:
  os_fatal_reason_ptr = 0;
  os_fatal_reason_chk = 0;
  lib_store_pair_6393(0xe7b0,0xe7b2,0xe630);
  return;
}



//////// os_reset_counters_clear @ 13ecba  size 22
// callers: 13e844

/* [high/os] clear 0xE62E..0xE633 */

void os_reset_counters_clear(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xe62e; uVar1 < 0xe633; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  return;
}



//////// lib_memcpy_b @ 13ecd0  size 36
// callers: 11a7f6 11a2bc 11a4f2 11a708

/* [high/b39] [os] copy r14 bytes from r13 to r12 in 0x108000 window */

ushort lib_memcpy_b(ushort param_1,ushort param_2,short param_3)

{
  ushort uVar1;
  
  uVar1 = param_1;
  for (; param_3 != 0; param_3 = param_3 + -1) {
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000);
    param_2 = param_2 + 1;
    uVar1 = uVar1 + 1;
  }
  return param_1;
}



//////// lib_rand @ 13ecf4  size 78
// callers: 13d792

/* [high/b39] [os] LCG rand, mult 0x41C64E6D inc 0x3039, state 0xF79C/0xF79E */

void lib_rand(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  uVar2 = lib_rand_seed;
  sVar3 = lib_rand_seed_hi;
  if (sVar3 == 0) {
    sVar3 = 0;
  }
  else {
    sVar3 = sVar3 * 0x4e6d;
  }
  uVar1 = (ushort)((uint)uVar2 * 0x4e6d);
  lib_rand_seed = uVar1 + 0x3039;
  lib_rand_seed_hi =
       sVar3 + uVar2 * 0x41c6 + (short)((uint)uVar2 * 0x4e6d >> 0x10) + (ushort)(0xcfc6 < uVar1);
  lib_div_u32();
  lib_mod_s32();
  return;
}



//////// lib_srand @ 13ed42  size 14
// callers: 13d792

/* [high/b39] [os] seed LCG: 0xF79C=r12, 0xF79E=0 */

void lib_srand(undefined2 param_1)

{
  lib_rand_seed = param_1;
  lib_rand_seed_hi = 0;
  return;
}



//////// lib_memcpy_w @ 13ed50  size 16
// callers: 1389f6 1387c6

/* [high/b39] [os] copy r14 words from r13 to r12 in 0x108000 window */

void lib_memcpy_w(ushort param_1,ushort param_2,ushort param_3)

{
  bool bVar1;
  ushort uVar2;
  
  do {
    uVar2 = param_2 & 0x3fff;
    param_2 = param_2 + 2;
    *(undefined2 *)((uint3)(param_1 & 0x3fff) + 0x108000) = *(undefined2 *)((uint3)uVar2 + 0x108000)
    ;
    param_1 = param_1 + 2;
    bVar1 = 1 < param_3;
    param_3 = param_3 - 1;
  } while (bVar1);
  return;
}



//////// os_far_call @ 13ed60  size 6
// callers: 11bd84 122d3a 122b0c 121f6e 137494 11cdcc 11858e 13e870 118438 11bd72 13ea1e 13e8ce 11d0d4 11c82a 122f1c 119368 118272 118578 13ea52 123860 1335d0 11cf88 11b29e 119898 122e0c

/* [high/b39] [os] far indirect call to r5:r4 (push r5; push r4; rets) */

void os_far_call(void)

{
  return;
}



//////// lib_read_far_u32 @ 13ed66  size 14
// callers: 128700 119368 119898 119d7c

/* [high/b39] [os] r11:r10 = *(u32 far*)r5:r4 */

short lib_read_far_u32(void)

{
  ushort in_r4;
  short in_r5;
  
  return in_r5 + (ushort)(0xfffd < in_r4);
}



//////// lib_mul32 @ 13ed74  size 32
// callers: 12a65a 1304ae 13c884 13d000 131052 12fdcc 13b0c8 12b6aa 13b36e

/* [high/b39] [os] 32x32 -> low 32 multiply */

undefined4 lib_mul32(void)

{
  ushort in_r4;
  short in_r5;
  short sVar1;
  ushort in_r10;
  short in_r11;
  
  if (in_r5 == 0) {
    sVar1 = 0;
  }
  else {
    sVar1 = in_r5 * in_r10;
  }
  if (in_r11 != 0) {
    sVar1 = sVar1 + in_r11 * in_r4;
  }
  return CONCAT22(sVar1 + (short)((uint)in_r4 * (uint)in_r10 >> 0x10),
                  (short)((uint)in_r4 * (uint)in_r10));
}



//////// lib_div_s32 @ 13ed94  size 102
// callers: 13c5aa 12fdcc 13143a 13b0c8 13b36e

/* [high/b39] [os] signed 32/32 divide quotient */

short lib_div_s32(void)

{
  bool bVar1;
  bool bVar2;
  short in_r4;
  ushort in_r5;
  short sVar3;
  ushort in_r10;
  short in_r11;
  undefined4 uVar4;
  
  bVar1 = (short)in_r5 < 0;
  if (bVar1) {
    bVar2 = in_r4 != 0;
    in_r4 = -in_r4;
    in_r5 = -(ushort)bVar2 - in_r5;
  }
  if (in_r11 < 0) {
    bVar2 = in_r10 != 0;
    in_r10 = -in_r10;
    in_r11 = -(ushort)bVar2 - in_r11;
    bVar1 = !bVar1;
  }
  if (in_r11 == 0) {
    uVar4 = CONCAT22(in_r5 / in_r10,(short)(CONCAT22(in_r5 % in_r10,in_r4) / (uint)in_r10));
  }
  else {
    uVar4 = lib_div_u32_long();
  }
  sVar3 = (short)((uint)uVar4 >> 0x10);
  if (bVar1) {
    sVar3 = -(ushort)((short)uVar4 != 0) - sVar3;
  }
  return sVar3;
}



//////// lib_div_u32 @ 13edfa  size 26
// callers: 13ecf4 1190ec 13198a

/* [high/b39] [os] unsigned 32/32 divide quotient */

uint lib_div_u32(void)

{
  uint uVar1;
  int iVar2;
  ushort in_r4;
  ushort uVar3;
  ushort uVar4;
  ushort in_r5;
  ushort in_r10;
  ushort uVar5;
  ushort in_r11;
  ushort uVar6;
  
  uVar3 = in_r4;
  uVar4 = in_r5;
  uVar5 = in_r10;
  uVar6 = in_r11;
  if (in_r11 == 0) {
    return CONCAT22(in_r5 / in_r10,(short)(CONCAT22(in_r5 % in_r10,in_r4) / (uint)in_r10));
  }
  do {
    uVar5 = uVar5 >> 1 | uVar6 << 0xf;
    uVar6 = uVar6 >> 1;
    uVar3 = uVar3 >> 1 | uVar4 << 0xf;
    uVar4 = uVar4 >> 1;
  } while (uVar6 != 0);
  uVar1 = CONCAT22(uVar4,uVar3) / (uint)uVar5;
  uVar4 = (ushort)uVar1;
  iVar2 = (uVar1 & 0xffff) * (uint)in_r10;
  uVar3 = (ushort)((uint)iVar2 >> 0x10);
  uVar6 = uVar4 * in_r11 + uVar3;
  if (((CARRY2(uVar4 * in_r11,uVar3)) || (in_r5 < uVar6)) ||
     ((in_r5 <= uVar6 && (in_r4 < (ushort)iVar2)))) {
    uVar4 = uVar4 - 1;
  }
  return (uint)uVar4;
}



//////// lib_div_u32_long @ 13ee14  size 88
// callers: 13ed94

/* [high/b39] [os] 32/32 divide normalise/estimate helper */

short lib_div_u32_long(void)

{
  uint uVar1;
  int iVar2;
  ushort in_r4;
  ushort uVar3;
  short sVar4;
  ushort in_r5;
  ushort uVar5;
  ushort in_r10;
  ushort uVar6;
  ushort in_r11;
  ushort uVar7;
  
  uVar3 = in_r4;
  uVar5 = in_r5;
  uVar6 = in_r10;
  uVar7 = in_r11;
  do {
    uVar6 = uVar6 >> 1 | uVar7 << 0xf;
    uVar7 = uVar7 >> 1;
    uVar3 = uVar3 >> 1 | uVar5 << 0xf;
    uVar5 = uVar5 >> 1;
  } while (uVar7 != 0);
  uVar1 = CONCAT22(uVar5,uVar3) / (uint)uVar6;
  sVar4 = (short)uVar1;
  iVar2 = (uVar1 & 0xffff) * (uint)in_r10;
  uVar5 = (ushort)((uint)iVar2 >> 0x10);
  uVar7 = sVar4 * in_r11 + uVar5;
  if (((CARRY2(sVar4 * in_r11,uVar5)) || (in_r5 < uVar7)) ||
     ((in_r5 <= uVar7 && (in_r4 < (ushort)iVar2)))) {
    sVar4 = sVar4 + -1;
  }
  return sVar4;
}



//////// lib_mod_s32 @ 13ee6c  size 184
// callers: 13ecf4

/* [high/b39] [os] signed 32-bit remainder */

short lib_mod_s32(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  ushort in_r4;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  ushort in_r5;
  short sVar7;
  ushort uVar8;
  ushort in_r10;
  ushort uVar9;
  ushort in_r11;
  ushort local_2;
  
  local_2 = 0;
  if ((short)in_r5 < 0) {
    bVar1 = in_r4 != 0;
    in_r4 = -in_r4;
    in_r5 = -(ushort)bVar1 - in_r5;
    local_2 = 0xffff;
  }
  if ((short)in_r11 < 0) {
    bVar1 = in_r10 != 0;
    in_r10 = -in_r10;
    in_r11 = -(ushort)bVar1 - in_r11;
  }
  uVar4 = in_r4;
  uVar5 = in_r5;
  uVar9 = in_r10;
  uVar8 = in_r11;
  if (in_r11 == 0) {
    sVar6 = (short)(CONCAT22(in_r5 % in_r10,in_r4) % (uint)in_r10);
    sVar7 = 0;
  }
  else {
    do {
      uVar9 = uVar9 >> 1 | uVar8 << 0xf;
      uVar8 = uVar8 >> 1;
      uVar4 = uVar4 >> 1 | uVar5 << 0xf;
      uVar5 = uVar5 >> 1;
    } while (uVar8 != 0);
    uVar2 = CONCAT22(uVar5,uVar4) / (uint)uVar9;
    uVar4 = (short)uVar2 * in_r11;
    iVar3 = (uVar2 & 0xffff) * (uint)in_r10;
    uVar5 = (ushort)iVar3;
    uVar9 = (ushort)((uint)iVar3 >> 0x10);
    uVar8 = uVar4 + uVar9;
    if (((CARRY2(uVar4,uVar9)) || (in_r5 < uVar8)) || ((in_r5 <= uVar8 && (in_r4 < uVar5)))) {
      bVar1 = uVar5 < in_r11;
      uVar5 = uVar5 - in_r11;
      uVar8 = (uVar8 - in_r4) - (ushort)bVar1;
    }
    sVar6 = -(uVar5 - in_r5);
    sVar7 = -(ushort)(uVar5 - in_r5 != 0) - ((uVar8 - local_2) - (ushort)(uVar5 < in_r5));
  }
  if ((local_2 & 1) != 0) {
    sVar7 = -(ushort)(sVar6 != 0) - sVar7;
  }
  return sVar7;
}



//////// lib_mod_u32 @ 13ef24  size 128
// callers: 13d83c

/* [high/b39] [os] unsigned 32-bit remainder */

uint lib_mod_u32(short unaff_00000000)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  ushort in_r4;
  ushort uVar4;
  ushort uVar5;
  ushort in_r5;
  ushort uVar6;
  ushort in_r10;
  ushort uVar7;
  ushort in_r11;
  
  uVar4 = in_r4;
  uVar5 = in_r5;
  uVar7 = in_r10;
  uVar6 = in_r11;
  if (in_r11 == 0) {
    return CONCAT22(in_r5 % in_r10,in_r4) % (uint)in_r10;
  }
  do {
    uVar7 = uVar7 >> 1 | uVar6 << 0xf;
    uVar6 = uVar6 >> 1;
    uVar4 = uVar4 >> 1 | uVar5 << 0xf;
    uVar5 = uVar5 >> 1;
  } while (uVar6 != 0);
  uVar2 = CONCAT22(uVar5,uVar4) / (uint)uVar7;
  uVar4 = (short)uVar2 * in_r11;
  iVar3 = (uVar2 & 0xffff) * (uint)in_r10;
  uVar5 = (ushort)iVar3;
  uVar7 = (ushort)((uint)iVar3 >> 0x10);
  uVar6 = uVar4 + uVar7;
  if (((CARRY2(uVar4,uVar7)) || (in_r5 < uVar6)) || ((in_r5 <= uVar6 && (in_r4 < uVar5)))) {
    bVar1 = uVar5 < in_r11;
    uVar5 = uVar5 - in_r11;
    uVar6 = (uVar6 - in_r4) - (ushort)bVar1;
  }
  return CONCAT22(-(ushort)(uVar5 - in_r5 != 0) -
                  ((uVar6 - unaff_00000000) - (ushort)(uVar5 < in_r5)),-(uVar5 - in_r5));
}



//////// lib_axis_search_u8_x @ 13efa4  size 80
// callers: 12dcfc 12f8e6 135994 12f7ba 12f6f4 13d000 13b86c 131f94 12fd24 130108 13b542 139dea 12fcd0 13198a 12eed2 12deda 139eda 13adfa 12f9dc 12e1f6 12d526 12d18e 1313d4 13656a 12fa5c 13b0c8 12f470 12fe2e 136f90

/* [high/b39] [os] byte X axis search -> idx 0xF687, frac 0xF792/0xF794, clip FD52.8 */

void lib_axis_search_u8_x(ushort param_1,byte param_2)

{
  byte bVar1;
  char cVar2;
  byte *pbVar3;
  char cVar4;
  char cVar5;
  ushort uVar6;
  byte *pbVar7;
  
  uVar6 = DAT_00fd4c;
  DAT_00fd4c = uVar6 & 0xdfff;
  bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000);
  uVar6 = (ushort)bVar1;
  lib_axis_idx_x = bVar1;
  lib_frac_x_num = (ushort)param_2;
  lib_frac_x_den._1_1_ = 0;
  pbVar7 = (byte *)(param_1 + 1 + uVar6);
  do {
    pbVar3 = pbVar7 + -1;
    cVar5 = (char)uVar6;
    if (*pbVar3 <= param_2) {
      cVar2 = lib_axis_idx_x;
      if (cVar5 == cVar2) {
        uVar6 = DAT_00fd4c;
        DAT_00fd4c = uVar6 | 0x2000;
        lib_axis_idx_x = cVar5 + -1;
        return;
      }
      cVar2 = *(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x108000);
      cVar4 = lib_frac_x_num._0_1_;
      lib_frac_x_num._0_1_ = cVar4 - cVar2;
      lib_frac_x_den._0_1_ = *(undefined1 *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000);
      cVar4 = lib_frac_x_den._0_1_;
      lib_frac_x_den._0_1_ = cVar4 - cVar2;
      lib_axis_idx_x = cVar5 + -1;
      return;
    }
    uVar6 = (ushort)(byte)(cVar5 - 1U);
    pbVar7 = pbVar3;
  } while ((byte)(cVar5 - 1U) != 0);
  lib_axis_idx_x = 0;
  uVar6 = DAT_00fd4c;
  DAT_00fd4c = uVar6 | 0x2000;
  return;
}



//////// lib_axis_search_u8_y @ 13eff4  size 84
// callers: 126b92 1343ce 13adfa 12ed3a 13b542 12a65a 13656a 12fa5c 12eed2 12f976 12b6aa 12fe2e 125dbe 13cb80 12bb72 136f90

/* [high/b39] [os] byte Y axis search -> idx 0xF686, cols 0xF688, frac 0xF78E/0xF790, clip FD52.9 */

void lib_axis_search_u8_y(ushort param_1,byte param_2)

{
  byte bVar1;
  char cVar2;
  byte *pbVar3;
  char cVar4;
  char cVar5;
  ushort uVar6;
  byte *pbVar7;
  
  uVar6 = DAT_00fd4c;
  DAT_00fd4c = uVar6 & 0xbfff;
  bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000);
  uVar6 = (ushort)bVar1;
  lib_axis_idx_y = bVar1;
  lib_map_cols = bVar1;
  lib_frac_y_num = (ushort)param_2;
  lib_frac_y_den._1_1_ = 0;
  pbVar7 = (byte *)(param_1 + 1 + uVar6);
  do {
    pbVar3 = pbVar7 + -1;
    cVar5 = (char)uVar6;
    if (*pbVar3 <= param_2) {
      cVar2 = lib_axis_idx_y;
      if (cVar5 == cVar2) {
        uVar6 = DAT_00fd4c;
        DAT_00fd4c = uVar6 | 0x4000;
        lib_axis_idx_y = cVar5 + -1;
        return;
      }
      cVar2 = *(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x108000);
      cVar4 = lib_frac_y_num._0_1_;
      lib_frac_y_num._0_1_ = cVar4 - cVar2;
      lib_frac_y_den._0_1_ = *(undefined1 *)((uint3)((ushort)pbVar7 & 0x3fff) + 0x108000);
      cVar4 = lib_frac_y_den._0_1_;
      lib_frac_y_den._0_1_ = cVar4 - cVar2;
      lib_axis_idx_y = cVar5 + -1;
      return;
    }
    uVar6 = (ushort)(byte)(cVar5 - 1U);
    pbVar7 = pbVar3;
  } while ((byte)(cVar5 - 1U) != 0);
  lib_axis_idx_y = 0;
  uVar6 = DAT_00fd4c;
  DAT_00fd4c = uVar6 | 0x4000;
  return;
}



//////// lib_axis_search_u16_x @ 13f048  size 78
// callers: 12b9fe 13adfa 126d16 13628c 12ad44 13cb80

/* [high/b39] [os] word X axis search */

void lib_axis_search_u16_x(ushort param_1,ushort param_2)

{
  short sVar1;
  ushort *puVar2;
  char cVar3;
  short sVar4;
  ushort uVar5;
  char cVar6;
  ushort *puVar7;
  
  uVar5 = DAT_00fd4c;
  DAT_00fd4c = uVar5 & 0xdfff;
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0x108000);
  cVar6 = (char)sVar1;
  lib_axis_idx_x = cVar6;
  lib_frac_x_num = param_2;
  puVar7 = (ushort *)(param_1 + 2 + sVar1 * 2);
  while (puVar2 = puVar7 + -1, param_2 < *puVar2) {
    cVar6 = cVar6 + -1;
    puVar7 = puVar2;
    if (cVar6 == '\0') {
      lib_axis_idx_x = 0;
      uVar5 = DAT_00fd4c;
      DAT_00fd4c = uVar5 | 0x2000;
      return;
    }
  }
  cVar3 = lib_axis_idx_x;
  if (cVar6 == cVar3) {
    uVar5 = DAT_00fd4c;
    DAT_00fd4c = uVar5 | 0x2000;
    lib_axis_idx_x = cVar6 + -1;
    return;
  }
  sVar1 = *(short *)((uint3)((ushort)puVar2 & 0x3fff) + 0x108000);
  sVar4 = lib_frac_x_num;
  lib_frac_x_num = sVar4 - sVar1;
  lib_frac_x_den = *(undefined2 *)((uint3)((ushort)puVar7 & 0x3fff) + 0x108000);
  sVar4 = lib_frac_x_den;
  lib_frac_x_den = sVar4 - sVar1;
  lib_axis_idx_x = cVar6 + -1;
  return;
}



//////// lib_interp1d_u8 @ 13f096  size 28
// callers: 12dcfc 139eda 126b92 13062a 13b86c 129a8a 12f9dc 12e1f6 12d526 12d18e 13a08c 13b542 12b9fe 139dea 12a65a 13656a 12c0f6 12fa5c 13628c 13b0c8 1239be 136f90

/* [high/b39] [os] 1D byte table lookup with X interpolation */

undefined1 lib_interp1d_u8(short param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  bVar1 = lib_axis_idx_x;
  uVar2 = DAT_00fd4c;
  if ((uVar2 & 0x2000) == 0) {
    uVar3 = lib_interp_x();
    return uVar3;
  }
  return *(undefined1 *)((uint3)((ushort)bVar1 + param_1 & 0x3fff) + 0x108000);
}



//////// lib_interp1d_u16 @ 13f0b2  size 26
// callers: 12f8e6 135994 12f7ba 13adfa 12f6f4 13d000 12f9dc 12ad44 131f94 12fd24 130108 1313d4 12fcd0 12fa5c 13198a 13b0c8 12f470 12deda

/* [high/b39] [os] 1D word table lookup with X interpolation */

undefined2 lib_interp1d_u16(short param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  bVar1 = lib_axis_idx_x;
  uVar2 = DAT_00fd4c;
  if ((uVar2 & 0x2000) == 0) {
    uVar3 = lib_interp_x();
    return uVar3;
  }
  return *(undefined2 *)((uint3)((ushort)bVar1 * 2 + param_1 & 0x3fff) + 0x108000);
}



//////// lib_interp2d_u8 @ 13f0cc  size 78
// callers: 126b92 1343ce 13adfa 12ed3a 13b542 12a65a 13656a 12fa5c 12eed2 12f976 12b6aa 12fe2e 13cb80 12bb72

/* [high/b39] [os] 2D byte map bilinear interpolation */

void lib_interp2d_u8(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = lib_map_cols;
  uVar1 = lib_axis_idx_x;
  uVar1 = lib_axis_idx_y;
  uVar2 = DAT_00fd4c;
  if ((uVar2 & 0x4000) == 0) {
    lib_interp_y();
  }
  uVar2 = DAT_00fd4c;
  if ((uVar2 & 0x2000) == 0) {
    uVar1 = lib_map_cols;
    uVar2 = DAT_00fd4c;
    if ((uVar2 & 0x4000) == 0) {
      lib_interp_y();
    }
    lib_interp_x();
  }
  return;
}



//////// lib_interp2d_u16 @ 13f11a  size 74
// callers: 125dbe 136f90

/* [high/b39] [os] 2D word map bilinear interpolation */

undefined2 lib_interp2d_u16(short param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  bVar3 = lib_map_cols;
  bVar2 = lib_axis_idx_x;
  bVar1 = lib_axis_idx_y;
  uVar6 = *(undefined2 *)
           ((uint3)(((ushort)bVar1 + (ushort)bVar3 * (ushort)bVar2) * 2 + param_1 & 0x3fff) +
           0x108000);
  uVar5 = DAT_00fd4c;
  if ((uVar5 & 0x4000) == 0) {
    uVar6 = lib_interp_y();
  }
  uVar5 = DAT_00fd4c;
  if ((uVar5 & 0x2000) == 0) {
    uVar4 = lib_map_cols;
    uVar5 = DAT_00fd4c;
    if ((uVar5 & 0x4000) == 0) {
      lib_interp_y();
    }
    uVar6 = lib_interp_x();
  }
  return uVar6;
}



//////// lib_interp_x @ 13f164  size 34
// callers: 13f0b2 13f0cc 13f096 13f11a

/* [high/b39] [os] a+(b-a)*fracX using 0xF792/0xF794 */

short lib_interp_x(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort in_r2;
  ushort in_r4;
  
  uVar1 = lib_frac_x_num;
  uVar2 = lib_frac_x_den;
  if (in_r2 < in_r4) {
    return in_r4 - (short)(((uint)-(in_r2 - in_r4) * (uint)uVar1) / (uint)uVar2);
  }
  return in_r4 + (short)(((uint)(in_r2 - in_r4) * (uint)uVar1) / (uint)uVar2);
}



//////// lib_interp_y @ 13f186  size 34
// callers: 13f0cc 13f11a

/* [high/b39] [os] a+(b-a)*fracY using 0xF78E/0xF790 */

short lib_interp_y(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort in_r2;
  ushort in_r4;
  
  uVar1 = lib_frac_y_num;
  uVar2 = lib_frac_y_den;
  if (in_r2 < in_r4) {
    return in_r4 - (short)(((uint)-(in_r2 - in_r4) * (uint)uVar1) / (uint)uVar2);
  }
  return in_r4 + (short)(((uint)(in_r2 - in_r4) * (uint)uVar1) / (uint)uVar2);
}



//////// lib_axis_search_u8_noint @ 13f1a8  size 38
// callers: 137982 12f990 130e64

/* [high/b39] [os] byte axis search, index only (no frac/clip) */

void lib_axis_search_u8_noint(ushort param_1,byte param_2)

{
  byte bVar1;
  ushort uVar2;
  byte *pbVar3;
  
  bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000);
  uVar2 = (ushort)bVar1;
  pbVar3 = (byte *)(param_1 + 1 + uVar2);
  lib_axis_idx_x = bVar1;
  do {
    pbVar3 = pbVar3 + -1;
    if (*pbVar3 <= param_2) {
      lib_axis_idx_x = (char)uVar2 + -1;
      return;
    }
    bVar1 = (char)uVar2 - 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 != 0);
  lib_axis_idx_x = 0;
  return;
}



//////// lib_axis_search_u8_noint_y @ 13f1ce  size 42
// callers: 12f990

/* [high/e3_i] new in E3: byte-axis search, index only, Y axis (0xF686 idx, 0xF688 count); called by
   new code 0x12f990 */

void lib_axis_search_u8_noint_y(ushort param_1,byte param_2)

{
  byte bVar1;
  ushort uVar2;
  byte *pbVar3;
  
  bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000);
  uVar2 = (ushort)bVar1;
  pbVar3 = (byte *)(param_1 + 1 + uVar2);
  lib_axis_idx_y = bVar1;
  lib_map_cols = bVar1;
  do {
    pbVar3 = pbVar3 + -1;
    if (*pbVar3 <= param_2) {
      lib_axis_idx_y = (char)uVar2 + -1;
      return;
    }
    bVar1 = (char)uVar2 - 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 != 0);
  lib_axis_idx_y = 0;
  return;
}



//////// lib_table_u16_at_index @ 13f1f8  size 12
// callers: 137982 130e64

/* [high/b39] [os] *(word*)(ptr + idx_x*2) */

undefined2 lib_table_u16_at_index(short param_1)

{
  byte bVar1;
  
  bVar1 = lib_axis_idx_x;
  return *(undefined2 *)((uint3)((ushort)bVar1 * 2 + param_1 & 0x3fff) + 0x108000);
}



//////// lib_add_s16_sat @ 13f204  size 42
// callers: 130ca6 12d3bc 127012 131272 127492 12d880 12deda 130bc4 127eca 12b6aa 13094c 1258ea 12786c 136f90

/* [high/b39] [os] signed 16-bit saturating add */

short lib_add_s16_sat(short param_1,short param_2)

{
  short sVar1;
  
  sVar1 = param_1 + param_2;
  if ((param_1 < 0) && (param_2 < 0)) {
    if (param_2 < sVar1) {
      sVar1 = -0x8000;
    }
  }
  else if (((-1 < param_1) && (-1 < param_2)) && (sVar1 < param_2)) {
    sVar1 = 0x7fff;
  }
  return sVar1;
}



//////// lib_add_s16_sat_pos @ 13f22e  size 16
// callers: 13094c 127492 12786c 129196

/* [high/b39] [os] add clamp up to 0x7FFF */

short lib_add_s16_sat_pos(short param_1,short param_2)

{
  param_1 = param_1 + param_2;
  if (param_1 < param_2) {
    param_1 = 0x7fff;
  }
  return param_1;
}



//////// lib_add_u8_s8_sat @ 13f23e  size 32
// callers: 12e526 12da94 129a8a 12fa5c 13075c 13a692 12dc9e 1328ca 12d494 12ed3a 12fb92 12eb74 12f470

/* [high/b39] [os] u8 + s8 delta clamp 0..255 */

ushort lib_add_u8_s8_sat(short param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = param_1 + param_2;
  if ((param_2 & 0x80) == 0) {
    if ((uVar1 & 0x100) != 0) {
      uVar1 = 0xff;
    }
  }
  else if ((uVar1 & 0x8000) == 0) {
    uVar1 = uVar1 & 0xff;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



//////// lib_add_u8_sat @ 13f25e  size 14
// callers: 13d20a 12e526 133fa4 125c82 1247de 1287de 12eed2 1337b4 11e694 13820e 128b9c 134afc 134ac0 134e4a 13ca06 13c744 1376a2 126b92 13b9a8 13cca0 128700 12df74 13b8c4 12dcfc 13c884 139674 125954 131d80 136006 12b6aa 128d58 12d18e 12d494 121294 13bfb8 13c20e 136d7e 12b048 13adfa 1253b4 12da58 12555a 12c0f6 13da32 13bad2 12caf2 125cfa 11f50c 138454 13a692 12d526 13628c 12f9dc 13090a 12f470 12da94 131ece 12f828 12186a 13198a 13bca6 1326c6 134d7e 12690e 121666

/* [high/b39] [os] u8 + u8 clamp 255 */

ushort lib_add_u8_sat(short param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = param_1 + param_2;
  if ((uVar1 & 0x100) != 0) {
    uVar1 = 0xff;
  }
  return uVar1;
}



//////// lib_add_u16_s16_sat @ 13f26c  size 36
// callers: 13423c 139eda 13adfa 13b0c8 1337b4 130b0e 13a162 12d880 12deda 1308c2 131904 134510 13094c 12cda8 12d18e 137422 12ad44 12fdcc 131f94

/* [high/b39] [os] u16 + s16 clamp 0..0xFFFF */

short lib_add_u16_s16_sat(short param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = PSW;
  if ((uVar1 & 2) != 0) {
    if (param_2 < 0x8000) {
      return -1;
    }
    return param_1 + param_2;
  }
  if (param_2 < 0x8000) {
    return param_1 + param_2;
  }
  return 0;
}



//////// lib_add_u16_sat @ 13f290  size 16
// callers: 13656a 12e526 1247de 126534 12eed2 1337b4 13a0de 11e694 130b0e 134154 130bc4 12cfc6 13028e 139a56 12ed3a 125dbe 137422 1376a2 12d02e 130ca6 126898 12d726 13a162 12fd24 13143a 131d80 12cda8 12d18e 12af8a 12cfb4 12d9a8 13062a 12806e 134110 12caf2 13a692 136400 130d80 12fe62 139eda 1264ec 131ece 12a14c 13bca6 12d136 12deda 132fca 12684c 13094c 131f94

/* [high/b39] [os] u16 + u16 clamp 0xFFFF */

short lib_add_u16_sat(short param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = PSW;
  if ((uVar1 & 2) == 0) {
    return param_1 + param_2;
  }
  return -1;
}



//////// lib_add_s32_sat @ 13f2a0  size 34
// callers: 1304ae 11ecc2

/* [high/b39] [os] signed 32-bit saturating add */

undefined4 lib_add_s32_sat(ushort param_1,short param_2,ushort param_3,short param_4)

{
  short sVar1;
  short sVar2;
  
  sVar1 = param_1 + param_3;
  sVar2 = param_2 + param_4 + (ushort)CARRY2(param_1,param_3);
  if (SCARRY2(param_2,param_4) != SCARRY2(param_2 + param_4,(ushort)CARRY2(param_1,param_3))) {
    if (sVar2 < 0) {
      sVar2 = 0x7fff;
      sVar1 = -1;
    }
    else {
      sVar2 = -0x8000;
      sVar1 = 0;
    }
  }
  return CONCAT22(sVar2,sVar1);
}



//////// lib_sub_s8_offset_sat @ 13f2c2  size 34
// callers: 129a8a 1328ca

/* [high/b39] [os] signed byte subtract clamp -0x80 */

char lib_sub_s8_offset_sat(char param_1,char param_2)

{
  ushort uVar1;
  
  param_1 = param_1 - param_2;
  uVar1 = PSW;
  if ((uVar1 & 2) != 0) {
    param_1 = -0x80;
  }
  return param_1;
}



//////// lib_sub_u8_to_s8_sat @ 13f2e4  size 48
// callers: 12b4be 12fa5c 13a692 12dc9e 1328ca 12d494 12ed3a 12fb92

/* [high/b39] [os] u8-u8 -> s8 saturate */

char lib_sub_u8_to_s8_sat(byte param_1,byte param_2)

{
  char cVar1;
  
  cVar1 = param_1 - param_2;
  if (param_2 < param_1) {
    if (cVar1 < '\x01') {
      return '\x7f';
    }
    return cVar1;
  }
  if (cVar1 < '\x01') {
    return cVar1;
  }
  return -0x80;
}



//////// lib_sub_offset16_sat @ 13f314  size 26
// callers: 127492 12786c 129196

/* [high/b39] [os] signed 16-bit subtract clamp -0x8000 */

short lib_sub_offset16_sat(short param_1,short param_2)

{
  ushort uVar1;
  
  param_1 = param_1 - param_2;
  uVar1 = PSW;
  if ((uVar1 & 2) != 0) {
    param_1 = -0x8000;
  }
  return param_1;
}



//////// lib_sub_u16_to_s16_sat @ 13f32e  size 30
// callers: 12d880 12e526 12d3bc 131904 12bb72 12806e 128b9c 1326c6 127492 12fdcc

/* [high/b39] [os] u16-u16 -> s16 saturate */

short lib_sub_u16_to_s16_sat(ushort param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = param_1 - param_2;
  if (param_1 < param_2) {
    if (0 < sVar1) {
      sVar1 = -0x8000;
    }
  }
  else if (sVar1 < 0) {
    sVar1 = 0x7fff;
  }
  return sVar1;
}



//////// lib_absdiff_u8 @ 13f34c  size 32
// callers: 12e526 133fa4 126534 1337b4 12555a 13c884 130b0e 131272 13bca6 1372dc 13bffa 13ca06 13bad2 12690e 133eca 136006 13c744 12b2bc 11f50c 13628c 13736c 12c03e 136f90

/* [high/b39] [os] |a-b| bytes */

short lib_absdiff_u8(byte param_1,byte param_2)

{
  if (param_2 < param_1) {
    return (ushort)param_1 - (ushort)param_2;
  }
  return (ushort)param_2 - (ushort)param_1;
}



//////// lib_sub_u8_floor0 @ 13f36c  size 24
// callers: 133fa4 1247de 126534 12eed2 1337b4 11e694 13820e 13ca06 12fa5c 139a56 13bfc8 125dbe 1376a2 135c02 13b9a8 12df74 135994 13c884 138380 125954 131d80 12a8ae 12b6aa 128d58 12d18e 11ea56 121294 1343ce 13c20e 137efe 12da58 12555a 12c0f6 13bad2 11f50c 13628c 12e1f6 13a2d6 13c0a2 12e2cc 130026 13198a 12deda 12b9fe 13cb80 12690e 125d2e 12e348 12c88e 131f94

/* [high/b39] [os] max(a-b,0) bytes */

char lib_sub_u8_floor0(byte param_1,byte param_2)

{
  if (param_1 < param_2) {
    return '\0';
  }
  return param_1 - param_2;
}



//////// lib_absdiff_u16 @ 13f384  size 16
// callers: 130ca6 12d3bc 13adfa 13b0c8 12d726 135c5e 135994 13b36e 12d0ec 12d880 12da08 132420 13d000 12684c 13094c 11ea56 12d02e 136f90

/* [high/b39] [os] |a-b| words */

short lib_absdiff_u16(ushort param_1,ushort param_2)

{
  if (param_2 < param_1) {
    return param_1 - param_2;
  }
  return param_2 - param_1;
}



//////// lib_sub_u16_floor0 @ 13f394  size 14
// callers: 13656a 11ecc2 12e526 126d4e 126534 1337b4 13b542 12a65a 1397d2 11e694 12806e 1266f8 134154 13a018 134110 12caf2 130bc4 1396f0 13c272 130ca6 1305d0 139eda 126898 11ee2c 139dea 127012 13b0c8 12d726 12a14c 13349c 11e0ba 12fd24 12b9fe 12690e 11e2aa 12684c 12cda8 12d18e

/* [high/b39] [os] max(a-b,0) words */

short lib_sub_u16_floor0(short param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = PSW;
  if ((uVar1 & 2) == 0) {
    return param_1 - param_2;
  }
  return 0;
}



//////// lib_sub_s16_sat @ 13f3a2  size 28
// callers: 126d4e 127012 12555a 1258fe 136f90

/* [high/b39] [os] signed 16-bit saturating subtract */

short lib_sub_s16_sat(short param_1,short param_2)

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



//////// lib_ret_stub @ 13f3be  size 2
// callers: 

/* [med/b39] [os] lone rets with no callers; dead/alignment padding between lib routines */

void lib_ret_stub(void)

{
  return;
}



//////// lib_mul_s16_u16_sat @ 13f3c0  size 80
// callers: 12e526 12d3bc 129108 131052 1327f2 131272 1326c6

/* [high/os] s16*u16 -> s16 sat */

ushort lib_mul_s16_u16_sat(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if ((short)param_1 < 0) {
    uVar1 = (ushort)((uint)-param_1 * (uint)param_2);
    if ((uVar1 < 0x8001) && ((short)((uint)-param_1 * (uint)param_2 >> 0x10) == 0)) {
      return -uVar1;
    }
    return 0x8000;
  }
  uVar1 = (ushort)((uint)param_2 * (uint)param_1);
  if ((uVar1 < 0x8000) && ((short)((uint)param_2 * (uint)param_1 >> 0x10) == 0)) {
    return uVar1;
  }
  return 0x7fff;
}



//////// lib_mul_s16_u16_hi @ 13f410  size 24
// callers: 12d880 131904 11f858 127492 12786c 136f90

/* [high/os] (s16*u16)>>16 */

short lib_mul_s16_u16_hi(ushort param_1,ushort param_2)

{
  if ((short)param_1 < 0) {
    return -(short)((uint)-param_1 * (uint)param_2 >> 0x10);
  }
  return (short)((uint)param_2 * (uint)param_1 >> 0x10);
}



//////// lib_ret_stub_13e7cc @ 13f428  size 2
// callers: 

/* [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns */

void lib_ret_stub_13e7cc(void)

{
  return;
}



//////// lib_mul_u16_q8_sat @ 13f42a  size 40
// callers: 13b0c8

/* [high/os] (a*b)>>8 clamp 0x7FFF */

short lib_mul_u16_q8_sat(ushort param_1,ushort param_2)

{
  uint uVar1;
  
  uVar1 = (uint)param_1 * (uint)param_2;
  if (uVar1 < 0x800000) {
    return (short)(uVar1 >> 0x10) * 0x100 + ((ushort)uVar1 >> 8);
  }
  return 0x7fff;
}



//////// lib_mul_u8_q8 @ 13f452  size 22
// callers: 13a692 12555a 13c20e

/* [high/os] (a*b)>>8 bytes */

ushort lib_mul_u8_q8(ushort param_1,ushort param_2)

{
  return (param_1 & 0xff) * (param_2 & 0xff) >> 8;
}



//////// lib_mul_u8_q7_sat @ 13f468  size 38
// callers: 139dea 128d58

/* [high/os] (a*b)>>7 clamp 255 */

ushort lib_mul_u8_q7_sat(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = (param_1 & 0xff) * (param_2 & 0xff);
  if (uVar1 < 0x8000) {
    return uVar1 >> 7;
  }
  return CONCAT11((char)(uVar1 >> 8),0xff);
}



//////// lib_mul_u16_hi @ 13f48e  size 8
// callers: 11f858 13a692 131f94

/* [high/os] (a*b)>>16 */

undefined2 lib_mul_u16_hi(ushort param_1,ushort param_2)

{
  return (short)((uint)param_1 * (uint)param_2 >> 0x10);
}



//////// lib_mul_u16_q8_sat_b @ 13f496  size 26
// callers: 12f828

/* [high/e3_i] new in E3: (a*b)>>8 saturated to 0xFFFF without divide unit; called by new code
   0x12f828 */

undefined2 lib_mul_u16_q8_sat_b(ushort param_1,ushort param_2)

{
  if ((char)((uint)param_1 * (uint)param_2 >> 0x18) == '\0') {
    return (short)((uint)param_1 * (uint)param_2 >> 8);
  }
  return 0xffff;
}



//////// lib_ret_stub_13f4b0 @ 13f4b0  size 2
// callers: 

/* [high/e3_i] new in E3: lone RETS filler after lib_mul_u16_q8_sat_b */

void lib_ret_stub_13f4b0(void)

{
  return;
}



//////// lib_mul_u16_q12_sat @ 13f4b2  size 20
// callers: 12684c 12806e 127492 131f94 13c272

/* [high/e3_i] (a*b)/0x1000 saturated (E2 0x13e83a); ported name file put this name on 0x13f496 */

undefined2 lib_mul_u16_q12_sat(ushort param_1,ushort param_2)

{
  uint uVar1;
  undefined2 uVar2;
  
  uVar1 = ((uint)param_1 * (uint)param_2) / 0x1000;
  uVar2 = (undefined2)uVar1;
  if (0xffff < uVar1) {
    uVar2 = 0xffff;
  }
  return uVar2;
}



//////// lib_mul_u16_q15_sat @ 13f4c6  size 40
// callers: 139eda 139dea 132368

/* [high/e3_i] (a*b)>>15 saturated (E2 0x13e84e) */

short lib_mul_u16_q15_sat(ushort param_1,ushort param_2)

{
  uint uVar1;
  
  uVar1 = (uint)param_1 * (uint)param_2;
  if (uVar1 < 0x80000000) {
    return (short)(uVar1 >> 0x10) * 2 - ((short)uVar1 >> 0xf);
  }
  return -1;
}



//////// lib_mul_u16_q8_sat16 @ 13f4ee  size 20
// callers: 139eda 12e526 12bb72 13b0c8 13b542 13b86c 12dcfc 12806e 130026 13a162 1326c6 13a692 12d18e 12d494 131f94

/* [med/os] (a*b)/256 sat */

undefined2 lib_mul_u16_q8_sat16(ushort param_1,ushort param_2)

{
  uint uVar1;
  undefined2 uVar2;
  
  uVar1 = ((uint)param_1 * (uint)param_2) / 0x100;
  uVar2 = (undefined2)uVar1;
  if (0xffff < uVar1) {
    uVar2 = 0xffff;
  }
  return uVar2;
}



//////// lib_mul_u32_u16_sat @ 13f502  size 36
// callers: 12aea2

/* [high/os] u32*u16 sat */

undefined4 lib_mul_u32_u16_sat(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  
  uVar1 = (ushort)((uint)param_2 * (uint)param_3);
  if ((short)((uint)param_2 * (uint)param_3 >> 0x10) == 0) {
    uVar3 = (undefined2)((uint)param_1 * (uint)param_3);
    uVar2 = (ushort)((uint)param_1 * (uint)param_3 >> 0x10);
    sVar4 = uVar1 + uVar2;
    if (!CARRY2(uVar1,uVar2)) goto LAB_13f524;
  }
  sVar4 = -1;
  uVar3 = 0xffff;
LAB_13f524:
  return CONCAT22(sVar4,uVar3);
}



//////// lib_mul_u16_q14_sat @ 13f526  size 40
// callers: 13062a

/* [high/os] (a*b)>>14 sat */

short lib_mul_u16_q14_sat(ushort param_1,ushort param_2)

{
  uint uVar1;
  
  uVar1 = (uint)param_1 * (uint)param_2;
  if (uVar1 < 0x40000000) {
    return (short)(uVar1 >> 0x10) * 4 + ((ushort)uVar1 >> 0xe);
  }
  return -1;
}



//////// lib_mul_s16_q14_sat @ 13f54e  size 64
// callers: 13a692

/* [high/os] (s*u)/0x4000 sat */

ushort lib_mul_s16_q14_sat(ushort param_1,ushort param_2)

{
  ushort uVar1;
  uint uVar2;
  
  if ((short)param_1 < 0) {
    uVar2 = ((uint)-param_1 * (uint)param_2) / 0x4000;
    uVar1 = (ushort)uVar2;
    if ((uVar2 < 0x10000) && (uVar1 < 0x8000)) {
      return -uVar1;
    }
    return 0x8000;
  }
  uVar2 = ((uint)param_2 * (uint)param_1) / 0x4000;
  uVar1 = (ushort)uVar2;
  if ((uVar2 < 0x10000) && (uVar1 < 0x7fff)) {
    return uVar1;
  }
  return 0x7fff;
}



//////// lib_ret_stub_13e916 @ 13f58e  size 2
// callers: 

/* [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns */

void lib_ret_stub_13e916(void)

{
  return;
}



//////// lib_div_u16_q8 @ 13f590  size 24
// callers: 126b92 13656a 13c35a 136ec2 13cb80 13c390

/* [high/os] ((a<<16)/b)>>8 sat */

ushort lib_div_u16_q8(ushort param_1,ushort param_2)

{
  uint uVar1;
  ushort uVar2;
  
  uVar1 = ((uint)param_1 << 0x10) / (uint)param_2;
  uVar2 = (ushort)uVar1;
  if (param_2 == 0 || 0xffff < uVar1) {
    uVar2 = 0xffff;
  }
  return uVar2 >> 8;
}



//////// lib_div_u32_u16_sat @ 13f5a8  size 24
// callers: 13c5aa 11ee2c 13d000 1239be 12d526 136400 1268f2 127492 12786c

/* [high/os] (r13:r12)/r14 sat */

undefined2 lib_div_u32_u16_sat(undefined2 param_1,undefined2 param_2,ushort param_3)

{
  uint uVar1;
  undefined2 uVar2;
  
  uVar1 = CONCAT22(param_2,param_1) / (uint)param_3;
  uVar2 = (undefined2)uVar1;
  if (param_3 == 0 || 0xffff < uVar1) {
    uVar2 = 0xffff;
  }
  return uVar2;
}



//////// lib_muldiv_u16_sat @ 13f5c0  size 18
// callers: 139eda 13d20a 12e526 12690e 1266f8 125dbe 13420c

/* [high/os] a*b/c sat */

undefined2 lib_muldiv_u16_sat(ushort param_1,ushort param_2,ushort param_3)

{
  uint uVar1;
  undefined2 uVar2;
  
  uVar1 = ((uint)param_1 * (uint)param_2) / (uint)param_3;
  uVar2 = (undefined2)uVar1;
  if (param_3 == 0 || 0xffff < uVar1) {
    uVar2 = 0xffff;
  }
  return uVar2;
}



//////// lib_clamp_s16 @ 13f5d2  size 20
// callers: 12d880 12d3bc 12bb72 11f858

/* [high/os] clamp signed (x,lo,hi) */

short lib_clamp_s16(short param_1,short param_2,short param_3)

{
  if (param_3 < param_1) {
    return param_3;
  }
  if (param_1 < param_2) {
    return param_2;
  }
  return param_1;
}



//////// lib_clamp_u8 @ 13f5e6  size 28
// callers: 12e526 13adfa 13a692

/* [high/os] clamp bytes */

undefined2 lib_clamp_u8(undefined2 param_1,undefined2 param_2,undefined2 param_3)

{
  if ((byte)param_3 < (byte)param_1) {
    return param_3;
  }
  if ((byte)param_1 < (byte)param_2) {
    return param_2;
  }
  return param_1;
}



//////// lib_clamp_u16 @ 13f602  size 20
// callers: 12d880 126534 13028e 12cda8

/* [high/os] clamp unsigned words */

ushort lib_clamp_u16(ushort param_1,ushort param_2,ushort param_3)

{
  if (param_3 < param_1) {
    return param_3;
  }
  if (param_1 < param_2) {
    return param_2;
  }
  return param_1;
}



//////// lib_lerp_u16 @ 13f616  size 26
// callers: 12e526 139a56 129020 12f470 1382cc 13c272 13423c 12bb72 13847a 12d726 13c1da 1344e2 13198a 138380 13bca6 1326c6 13a630 12b9fe 12690e 13d000 1344b4 134510 1290a2 13253c 12aea2 12cda8 13454a 13227c 1343ce 131f94

/* [high/os] a+(b-a)*f>>16 */

short lib_lerp_u16(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  
  if (param_2 < param_1) {
    sVar1 = -(short)((uint)param_3 * (uint)-(param_2 - param_1) >> 0x10);
  }
  else {
    sVar1 = (short)((uint)param_3 * (uint)(param_2 - param_1) >> 0x10);
  }
  return param_1 + sVar1;
}



//////// lib_limit_u8 @ 13f630  size 16
// callers: 13d20a 124686 12b9fe 1246d0 12bb72 126534 1337b4 12a65a 13b36e 1268f2 137422

/* [high/os] min(x,255) */

ushort lib_limit_u8(ushort param_1)

{
  if (param_1 < 0x100) {
    return param_1;
  }
  return 0xff;
}



//////// lib_ret_stub_13e9c8 @ 13f640  size 2
// callers: 

/* [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns */

void lib_ret_stub_13e9c8(void)

{
  return;
}



//////// lib_shr_u32_sat16 @ 13f642  size 30
// callers: 12aea2

/* [high/os] u32>>n clamp 0xFFFF */

ushort lib_shr_u32_sat16(ushort param_1,ushort param_2,short param_3)

{
  ushort uVar1;
  
  if (param_2 >> param_3 == 0) {
    uVar1 = param_1 >> param_3 | param_2 << -(param_3 + -0x10);
  }
  else {
    uVar1 = 0xffff;
  }
  return uVar1;
}



//////// lib_shl3_s16_sat @ 13f660  size 30
// callers: 127492

/* [high/os] x*8 clamp +-0x8000 */

short lib_shl3_s16_sat(short param_1)

{
  if (param_1 < -0x1000) {
    return -0x8000;
  }
  if (param_1 < 0x1001) {
    return param_1 << 3;
  }
  return 0x7fff;
}


