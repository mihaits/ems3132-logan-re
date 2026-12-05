
//////// diag_monitor_master_gate @ 1340ba  size 86
// callers: 133eca 133fa4

/* [med/b29] global monitor precondition gate, sets FD3C.6 */

void diag_monitor_master_gate(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = DAT_00fd36;
  if ((((((((uVar3 & 4) == 0) && (uVar3 = diag_monitor_enable_flags, (uVar3 & 0x20) != 0)) &&
         (sVar2 = lam_rear_delay, sVar2 == 0)) &&
        ((sVar2 = dtc_debounce_1, sVar2 == 0 && (cVar4 = diag_conditions_ok(), cVar4 != '\0')))) &&
       ((uVar3 = diag_status_word2, (uVar3 & 1) == 0 &&
        ((uVar3 = DAT_00fd2a, (uVar3 & 0x20) != 0 && (uVar3 = DAT_00fd36, (uVar3 & 0x4000) != 0)))))
       ) && ((uVar3 = DAT_00fd36, (uVar3 & 0x40) == 0 ||
             (((diag_obd_feature_word & 8) != 0 && ((diag_obd_feature_word & 0x20) != 0)))))) &&
     ((bVar1 = diag_catmon_entry_count, bVar1 <= diag_ss_counter_limit &&
      (uVar3 = DAT_00fd2a, (uVar3 & 0x80) == 0)))) {
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 | 0x1000;
    return;
  }
  uVar3 = DAT_00fd36;
  DAT_00fd36 = uVar3 & 0xefff;
  return;
}



//////// diag_slew_value_track @ 134110  size 68
// callers: 1337b4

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



//////// diag_slew_target_update @ 134154  size 78
// callers: 1337b4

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



//////// diag_slew_lambda_sync @ 1341a2  size 106
// callers: 1337b4

/* [low/b29] syncs E474 to limit E476 on lambda condition, sets FD3A.12/.13/FDD2.14 */

void diag_slew_lambda_sync(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  byte bVar5;
  
  uVar1 = DAT_00fd2a;
  if ((uVar1 & 0x10) != 0) {
    uVar1 = lam_factor;
    uVar2 = lam_factor_mean_limp;
    uVar3 = lam_factor_mean_limp;
    if ((uVar1 == uVar3 || uVar1 < uVar2) || (uVar1 = DAT_00fd2c, (uVar1 & 0x10) == 0)) {
      uVar1 = lam_factor;
      uVar2 = lam_factor_mean_limp;
      if (uVar2 <= uVar1) {
        return;
      }
      uVar1 = DAT_00fd2c;
      if ((uVar1 & 0x10) != 0) {
        return;
      }
    }
    uVar4 = lam_factor_mean_limp;
    diag_catmon_lambda_ref = uVar4;
    uVar1 = DAT_00fd36;
    DAT_00fd36 = uVar1 | 8;
    uVar1 = DAT_00fd36;
    DAT_00fd36 = uVar1 | 4;
    uVar1 = ff_capture_flags;
    if (((uVar1 & 0x4000) == 0) && (uVar1 = DAT_00fd36, (uVar1 & 0x2000) == 0)) {
      uVar1 = DAT_00fd74;
      if ((uVar1 & 0x2000) == 0) {
        uVar1 = ff_capture_flags;
        ff_capture_flags = uVar1 | 0x4000;
      }
      else {
        bVar5 = diag_catmon_ready_cnt;
        if ((ushort)bVar5 + (ushort)DAT_1098a3 < 0xff) {
          diag_catmon_ready_cnt = (char)((ushort)bVar5 + (ushort)DAT_1098a3);
        }
        else {
          uVar1 = ff_capture_flags;
          ff_capture_flags = uVar1 | 0x4000;
          diag_catmon_ready_cnt = 0xff;
        }
      }
    }
    uVar1 = DAT_00fd36;
    DAT_00fd36 = uVar1 | 0x2000;
  }
  return;
}



//////// diag_scale_helper @ 13420c  size 36
// callers: 134110 1337b4 134154

/* [high/b29] rate*(1+x/256)/1.5 scaling helper (muldiv by 0x180) */

void diag_scale_helper(undefined2 param_1,ushort param_2)

{
  lib_muldiv_u16_sat(param_1,(param_2 >> 8) + 0x100,0x180);
  return;
}



//////// diag_nop_stub @ 134230  size 2
// callers: 

/* [high/b29] empty stub (single RET) */

void diag_nop_stub(void)

{
  return;
}



//////// diag_clear_sensor_window @ 134232  size 10
// callers: 12c3ca

/* [high/b29] clears FD3E.7/FD3C.14 then runs monitor-counter reset */

void diag_clear_sensor_window(void)

{
  ushort uVar1;
  
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xbfff;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xffdf;
  diag_monitor_counters_reset();
  return;
}



//////// diag_model_load @ 13423c  size 402
// callers: 1393f4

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
  if (((bRam109750 < bVar4) || (uVar5 = sys_mode_fd1e, (uVar5 & 2) == 0)) ||
     (uVar5 = fuel_cut_flags, (uVar5 & 0x8000) != 0)) {
    Ram00e4be = 0;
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
    Ram00e4be = uVar5 + (uVar1 >> 6 & 1) + (uVar1 >> 7 | (short)((uint)iVar2 >> 0x10) << 9);
    uVar5 = Ram00e4be;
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



//////// diag_model_exh_temp @ 1343ce  size 230
// callers: 13959a

/* [med/b29] modeled exhaust-temp-like signal E490 with window flag FD3C.7 (1s) */

void diag_model_exh_temp(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  uVar3 = sys_mode_fd1e;
  if (((uVar3 & 2) == 0) || (uVar3 = fuel_cut_flags, (uVar3 & 0x8000) != 0)) {
    bVar1 = sens_iat;
    diag_model_exh_delta = (char)((ushort)bVar1 * 5 >> 5);
    bVar1 = sens_iat;
    diag_model_exh_temp = (ushort)bVar1 * 0x28;
  }
  else {
    uVar4 = vss_speed;
    uVar4 = lib_interp1d_u8_equidistant(0x1807,0x5dac,uVar4);
    diag_model_exh_base = uVar4;
    lib_axis_save_x();
    uVar4 = sens_map;
    lib_axis_search_u8_y(0x5dc5,uVar4);
    uVar5 = lib_interp2d_u8(0x1753);
    uVar4 = diag_model_exh_base;
    uVar4 = lib_sub_u8_floor0(uVar5,uVar4);
    diag_model_exh_delta = uVar4;
    uVar3 = diag_model_exh_temp;
    bVar1 = diag_model_exh_delta;
    if (uVar3 >> 8 < (ushort)bVar1) {
      uVar4 = diag_model_load;
      uVar4 = lib_interp1d_u8_equidistant(0x1810,0x5dad,uVar4);
      diag_model_exh_corr = uVar4;
    }
    else {
      uVar3 = fuel_cut_flags;
      if ((uVar3 & 4) == 0) {
        uVar4 = diag_model_load;
        uVar4 = lib_interp1d_u8_equidistant(0x1821,0x5dad,uVar4);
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
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 | 0x4000;
  }
  else {
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 & 0xbfff;
  }
  return;
}



//////// diag_o2_down_filt1 @ 1344b4  size 46
// callers: 13932a

/* [high/b29] fast low-pass of lam_o2_down -> E486 (8ms) */

void diag_o2_down_filt1(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = sys_mode_fd1e;
  if (((uVar2 & 2) == 0) || (uVar2 = fuel_cut_flags, (uVar2 & 0x8000) != 0)) {
    bVar1 = lam_o2_down;
    diag_o2_down_filt1 = (ushort)bVar1 << 8;
    return;
  }
  uVar3 = diag_o2_down_filt1;
  bVar1 = lam_o2_down;
  uVar3 = lib_lerp_u16(uVar3,(ushort)bVar1 << 8,(ushort)diag_o2_down_filt1_k << 8);
  diag_o2_down_filt1 = uVar3;
  return;
}



//////// diag_o2_down_filt2 @ 1344e2  size 46
// callers: 1394ba

/* [high/b29] slow low-pass of lam_o2_down -> E488 (32ms) */

void diag_o2_down_filt2(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = sys_mode_fd1e;
  if (((uVar2 & 2) == 0) || (uVar2 = fuel_cut_flags, (uVar2 & 0x8000) != 0)) {
    bVar1 = lam_o2_down;
    diag_o2_down_filt2 = (ushort)bVar1 << 8;
    return;
  }
  uVar3 = diag_o2_down_filt2;
  bVar1 = lam_o2_down;
  uVar3 = lib_lerp_u16(uVar3,(ushort)bVar1 << 8,(ushort)diag_o2_down_filt2_k << 8);
  diag_o2_down_filt2 = uVar3;
  return;
}



//////// diag_lambda_dev_filt @ 134510  size 58
// callers: 13932a

/* [med/b29] filters lambda deviation (lam_factor-E3DC) -> E48A */

void diag_lambda_dev_filt(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar2 = DAT_00fd2a;
  if ((((uVar2 & 0x20) == 0) || (uVar2 = DAT_00fd36, (uVar2 & 0x10) != 0)) ||
     (uVar2 = DAT_00fd2a, (uVar2 & 0x10) != 0)) {
    uVar4 = lam_factor_mean;
    diag_lambda_dev_filt = uVar4;
    return;
  }
  uVar4 = lam_factor;
  sVar1 = lam_step_last;
  uVar3 = lib_add_u16_s16_sat(uVar4,-sVar1);
  uVar4 = diag_lambda_dev_filt;
  uVar4 = lib_lerp_u16(uVar4,uVar3,(ushort)diag_lambda_dev_filt_k << 8);
  diag_lambda_dev_filt = uVar4;
  return;
}



//////// diag_map_filt @ 13454a  size 42
// callers: 13932a

/* [high/b29] low-pass of sens_map -> E48C */

void diag_map_filt(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = fuel_cut_flags;
  if ((uVar2 & 2) == 0) {
    uVar3 = diag_map_filt;
    bVar1 = sens_map;
    uVar3 = lib_lerp_u16(uVar3,(ushort)bVar1 << 8,(ushort)diag_map_filt_k << 8);
    diag_map_filt = uVar3;
    return;
  }
  bVar1 = sens_map;
  diag_map_filt = (ushort)bVar1 << 8;
  return;
}



//////// diag_sensor_fault_debounce @ 134574  size 448
// callers: 139276

/* [high/b29] debounces 6 sensor faults into E191-E196, publishes FD3C.8-13 (4ms) */

undefined2 diag_sensor_fault_debounce(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 extraout_RH4;
  undefined2 uVar5;
  
  uVar5 = DAT_00fd8e;
  uVar5 = DAT_00fd8e;
  uVar5 = PSW;
  uVar5 = DAT_00fd8e;
  uVar5 = PSW;
  uVar5 = DAT_00fd8e;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfeff | ((uVar4 & 4) >> 2) << 8;
  uVar5 = DAT_00fd8e;
  uVar5 = DAT_00fd8e;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfdff | ((uVar4 & 4) >> 2) << 9;
  uVar5 = DAT_00fd8c;
  uVar5 = DAT_00fd8c;
  uVar5 = PSW;
  uVar5 = DAT_00fd8c;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xf7ff | ((uVar4 & 4) >> 2) << 0xb;
  uVar5 = DAT_00fd8e;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xdfff | ((uVar4 & 4) >> 2) << 0xd;
  diag_sample_bits();
  uVar5 = diag_status_word2;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = DAT_00fd8c;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar2 = diag_status_word2;
  diag_debounce_counter((uVar2 & 0x800) >> 0xb,0xe1c0,diag_sensor_debounce_reload5);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfff7 | ((uVar4 & 0x40) >> 6) << 3;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = DAT_00fd8c;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffd | ((uVar4 & 4) >> 2) << 1;
  uVar2 = DAT_00fd10;
  diag_debounce_counter((uVar2 & 2) >> 1,0xe1bd,diag_sensor_debounce_reload2);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfffe | (uVar4 & 0x40) >> 6;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = DAT_00fd8c;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffd | ((uVar4 & 4) >> 2) << 1;
  uVar2 = DAT_00fd10;
  diag_debounce_counter((uVar2 & 2) >> 1,0xe1c1,diag_sensor_debounce_reload6);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xffef | ((uVar4 & 0x40) >> 6) << 4;
  uVar5 = DAT_00fd8c;
  uVar5 = PSW;
  uVar5 = DAT_00fd8c;
  uVar5 = PSW;
  uVar5 = DAT_00fd8e;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffd | ((uVar4 & 4) >> 2) << 1;
  uVar2 = DAT_00fd10;
  diag_debounce_counter((uVar2 & 2) >> 1,0xe1be,diag_sensor_debounce_reload3);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
  uVar5 = DAT_00fd8c;
  uVar5 = PSW;
  uVar5 = DAT_00fd8c;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffd | ((uVar4 & 4) >> 2) << 1;
  uVar2 = DAT_00fd10;
  diag_debounce_counter((uVar2 & 2) >> 1,0xe1bc,diag_sensor_debounce_reload1);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = DAT_00fd36;
  uVar4 = PSW;
  uVar2 = DAT_00fd36;
  DAT_00fd36 = uVar2 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = PSW;
  uVar5 = DAT_00fd74;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffd | ((uVar4 & 4) >> 2) << 1;
  uVar2 = DAT_00fd10;
  diag_debounce_counter((uVar2 & 2) >> 1,0xe1bf,diag_sensor_debounce_reload4);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfffb | ((uVar4 & 0x40) >> 6) << 2;
  diag_dualrate_latch(0xa5);
  uVar2 = diag_status_word2;
  if ((uVar2 & 0x4000) == 0) {
    cVar1 = DAT_00e071;
    uVar5 = CONCAT11(extraout_RH4,cVar1);
    if (cVar1 == '\0') {
      uVar3 = diag_status_word2;
      uVar2 = diag_status_word2;
      uVar4 = diag_status_word2;
      diag_status_word2 = uVar4 & 0xffdf | ((uVar2 & 0x4000) >> 0xe) << 5;
    }
  }
  else {
    uVar2 = diag_status_word2;
    if ((uVar2 & 0x4000) == 0) {
      uVar5 = CONCAT11(extraout_RH4,diag_e071_value_a);
      DAT_00e071 = diag_e071_value_a;
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 | 0x4000;
    }
    else {
      uVar5 = CONCAT11(extraout_RH4,diag_e071_value_b);
      DAT_00e071 = diag_e071_value_b;
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 & 0xbfff;
    }
  }
  uVar2 = diag_monitor_enable_flags;
  if ((uVar2 & 8) != 0) {
    uVar2 = diag_status_word2;
    diag_status_word2 = uVar2 & 0xffdf;
  }
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xffdf;
  return uVar5;
}



//////// diag_fast_latch_update @ 134734  size 14
// callers: 1391f8

/* [high/b29] 180-deg companion: sample bits + dual-rate latch (0x5A) */

void diag_fast_latch_update(void)

{
  diag_sample_bits();
  diag_dualrate_latch(0x5a);
  return;
}



//////// diag_conditions_ok @ 134742  size 32
// callers: 1340ba 1373f4 135c16 1364fa

/* [med/b29] returns 1 when generic diagnostic preconditions hold */

undefined1 diag_conditions_ok(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd3c;
  if ((((uVar1 & 0x1000) == 0) &&
      (((uVar1 = DAT_00fd14, (uVar1 & 8) == 0 ||
        (uVar1 = diag_monitor_enable_flags, (uVar1 & 8) != 0)) &&
       (uVar1 = DAT_00fd14, (uVar1 & 0x40) == 0)))) &&
     ((uVar1 = DAT_00fd40, (uVar1 & 0x1000) == 0 && (uVar1 = diag_status_word2, (uVar1 & 0x20) == 0)
      ))) {
    return 1;
  }
  return 0;
}



//////// diag_monitor_counters_reset @ 134762  size 62
// callers: 134232

/* [high/b29] clears FD3E/FD3C monitor bits and counters E191-E198 */

void diag_monitor_counters_reset(void)

{
  ushort uVar1;
  
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfdff;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfeff;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfbff;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xf7ff;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xefff;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 & 0x7fff;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfffe;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfffd;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfffb;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfff7;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xffef;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xffbf;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xff7f;
  diag_sensor_debounce_ctr1 = 0;
  diag_sensor_debounce_ctr2 = 0;
  diag_sensor_debounce_ctr3 = 0;
  diag_sensor_debounce_ctr4 = 0;
  diag_sensor_debounce_ctr5 = 0;
  diag_sensor_debounce_ctr6 = 0;
  diag_latch_ctr_fast = 0;
  diag_latch_ctr_slow = 0;
  return;
}



//////// diag_dualrate_latch @ 1347a0  size 140
// callers: 134734 134574

/* [med/b29] dual-rate latch for FD3E.0/FD3C.15 via counters E197/E198 */

void diag_dualrate_latch(char param_1)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffb | uVar3 & 4;
  uVar2 = DAT_00fd10;
  cVar4 = (char)((uVar2 & 4) >> 2);
  if (cVar4 == '\0') {
    if (((param_1 == -0x5b) && (cVar1 = diag_latch_ctr_slow, cVar1 != '\0')) &&
       (diag_latch_ctr_slow = cVar1 + -1, (char)(cVar1 + -1) == '\0')) {
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 & 0xff7f;
    }
  }
  else {
    uVar2 = diag_status_word2;
    diag_status_word2 = uVar2 | 0x80;
    diag_latch_ctr_slow = diag_latch_reload_slow;
  }
  if ((cVar4 == '\0') && (uVar2 = DAT_00fd90, (uVar2 & 0x4000) == 0)) {
    if ((param_1 == -0x5b) &&
       ((cVar4 = diag_latch_ctr_fast, cVar4 != '\0' &&
        (diag_latch_ctr_fast = cVar4 + -1, (char)(cVar4 + -1) == '\0')))) {
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 & 0xffbf;
    }
  }
  else {
    uVar2 = diag_status_word2;
    diag_status_word2 = uVar2 | 0x40;
    diag_latch_ctr_fast = diag_latch_reload_fast;
  }
  return;
}



//////// diag_sample_bits @ 13482c  size 22
// callers: 134734 134574

/* [high/b29] samples two condition bits into FD3E.3/.5 */

void diag_sample_bits(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd90;
  uVar1 = DAT_00fd90;
  uVar1 = diag_status_word2;
  uVar3 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfbff | ((uVar3 & 4) >> 2) << 10;
  uVar1 = DAT_00fd8e;
  uVar1 = DAT_00fd90;
  uVar1 = PSW;
  uVar1 = DAT_00fd90;
  uVar1 = diag_status_word2;
  uVar3 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xefff | ((uVar3 & 4) >> 2) << 0xc;
  return;
}



//////// diag_debounce_counter @ 134842  size 40
// callers: 134574

/* [high/b29] generic set-immediate/clear-after-N debounce counter helper */

undefined2 diag_debounce_counter(char param_1,ushort param_2,undefined1 param_3)

{
  if (param_1 != '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_3;
    return 1;
  }
  if (*(char *)((uint3)(param_2 & 0x3fff) + 0x108000) == '\0') {
    return 0;
  }
  *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) =
       *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) + -1;
  if (*(char *)((uint3)(param_2 & 0x3fff) + 0x108000) == '\0') {
    return 0;
  }
  return 1;
}



//////// dtc_build_active_list @ 13486a  size 176
// callers: 12c6ca 138cbe

/* [high/b29] init/reset DTC machinery: active list, status arrays, FF, MIL counters */

void dtc_build_active_list(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  if ((((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) || (param_1 == 2)) {
    uVar2 = 0;
    do {
      (&dtc_confirm_ctr)[uVar2] = 0;
      (&dtc_heal_ctr)[uVar2] = 0;
      (&dtc_active_code)[uVar2] = 0;
      (&dtc_active_list)[uVar2] = 0xff;
      uVar2 = uVar2 + 1;
    } while (uVar2 < 10);
    for (uVar2 = 0; uVar2 < 4; uVar2 = uVar2 + 1) {
      *(undefined2 *)((int3)&dtc_status_confirmed + (uint3)(uVar2 << 2)) = 0;
      *(undefined2 *)((int3)&dtc_status_pending + (uint3)(uVar2 << 2)) = 0;
    }
    uVar2 = diag_status_word2;
    diag_status_word2 = uVar2 & 0x7fff;
    uVar2 = DAT_00fd3a;
    DAT_00fd3a = uVar2 & 0xfdff;
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 & 0xffef;
    obd_mil_distance = 0;
    dtc_mil_distance_accum = 0;
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 & 0xfffe;
    obd_readiness_force_cnt = 0;
    obd_warmups_since_clear = 0;
    obd_dist_since_clear = 0;
    dtc_pending_count = 0;
    uVar2 = 0;
    do {
      *(undefined2 *)((int3)&dtc_pending_codes + (uint3)(uVar2 << 1)) = 0;
      uVar1 = 0;
      do {
        (&dtc_pending_ids)[uVar1 * 10 + uVar2] = 0xff;
        uVar1 = uVar1 + 1;
      } while (uVar1 < 3);
      uVar2 = uVar2 + 1;
    } while (uVar2 < 10);
    dtc_freeze_frame_reset();
  }
  return;
}



//////// diag_set_warmup_init @ 13491a  size 14
// callers: 12c516

/* [low/b29] writes cal 0x1977 into warm-up latch E054 */

void diag_set_warmup_init(void)

{
  diag_warmup_latch = diag_warmup_latch_init;
  obd_distance_since_clear_accum = 0;
  return;
}



//////// dtc_set_status @ 134928  size 60
// callers: 12c3ca

/* [high/b29] clearDiagnosticInformation: clears FD9C status array + E199 counters, recomputes MIL
    */

void dtc_set_status(void)

{
  ushort uVar1;
  
  for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1) {
    *(undefined2 *)((int3)&dtc_status_array_2 + (uint3)(uVar1 << 1)) = 0;
  }
  for (uVar1 = 0; uVar1 < 0x1e; uVar1 = uVar1 + 1) {
    (&dtc_occurrence_ctr)[uVar1] = 0;
  }
  dtc_update_mil();
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfffe;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xff7f;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xfeff;
  return;
}



//////// dtc_monitor @ 134964  size 348
// callers: 12c4ac

/* [high/b29] fault/DTC debounce engine over 10-slot active list */

void dtc_monitor(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  char cVar6;
  ushort uVar7;
  bool bVar8;
  undefined1 local_a;
  
  uVar7 = 0;
  do {
    uVar4 = (ushort)(byte)(&dtc_active_list)[uVar7];
    if (uVar4 != 0xff) {
      bVar2 = *(byte *)((uint3)uVar4 + 0x111178);
      uVar1 = *(ushort *)((uint3)(byte)(&dtc_active_list)[uVar7] * 2 + 0x1124d0);
      bVar8 = false;
      bVar3 = *(byte *)((uint3)uVar4 + 0x1111c2) & 0xfe;
      if (bVar3 == 0x80) {
        if ((((&dtc_status_array_2)[bVar2] & uVar1) == 0) &&
           (uVar5 = DAT_00fd3a, (uVar5 & 0x100) != 0)) {
          dtc_confirm(uVar4,bVar2,uVar1,uVar7);
        }
        bVar8 = true;
      }
      else if (bVar3 == 0x40) {
        bVar8 = true;
      }
      if (bVar8) {
        dtc_update_status(uVar4,bVar2,uVar1,uVar7);
      }
    }
    bVar2 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar2;
  } while (bVar2 < 10);
  dtc_debounce();
  uVar7 = 0;
  do {
    uVar4 = (ushort)(byte)(&dtc_active_list)[uVar7];
    if ((uVar4 != 0xff) && ((*(byte *)((uint3)uVar4 + 0x1111c2) & 0x20) != 0)) {
      bVar2 = *(byte *)((uint3)uVar4 + 0x111178);
      uVar1 = *(ushort *)((uint3)(byte)(&dtc_active_list)[uVar7] * 2 + 0x1124d0);
      if ((((&dtc_status_array_2)[bVar2] & uVar1) == 0) &&
         ((uVar5 = DAT_00fd3a, (uVar5 & 0x100) != 0 &&
          (cVar6 = dtc_check_enable_cond(uVar4,0x20), cVar6 != '\0')))) {
        dtc_confirm(uVar4,bVar2,uVar1,uVar7);
      }
      dtc_update_status(uVar4,bVar2,uVar1,uVar7);
    }
    bVar2 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar2;
  } while (bVar2 < 10);
  dtc_pending_prune();
  uVar7 = DAT_00fd3a;
  if (((uVar7 & 0x80) != 0) && (cVar6 = obd_warmups_since_clear, cVar6 != -1)) {
    cVar6 = obd_warmups_since_clear;
    obd_warmups_since_clear = cVar6 + '\x01';
  }
  uVar7 = dtc_ff_control_word;
  if (((((uVar7 & 0x800) == 0) || (uVar7 = dtc_ff_control_word, (uVar7 & 1) == 0)) ||
      (uVar7 = dtc_ff_control_word, (uVar7 & 0x20) == 0)) ||
     ((uVar7 = ff_capture_flags, (uVar7 & 0x4000) == 0 ||
      (uVar7 = dtc_ff_control_word, (uVar7 & 0x40) == 0)))) {
    uVar7 = DAT_00fd34;
    if ((uVar7 & 0x8000) == 0) {
      bVar2 = obd_readiness_force_cnt;
      if ((ushort)bVar2 + (ushort)obd_readiness_force_step < 0xff) {
        local_a = (undefined1)((ushort)bVar2 + (ushort)obd_readiness_force_step);
        obd_readiness_force_cnt = local_a;
      }
      else {
        obd_readiness_force_cnt = 0xff;
      }
    }
    cVar6 = obd_readiness_force_cnt;
    if (cVar6 == -1) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x800;
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 1;
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x20;
      uVar7 = ff_capture_flags;
      ff_capture_flags = uVar7 | 0x4000;
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x40;
    }
  }
  else {
    obd_readiness_force_cnt = 0;
  }
  return;
}



//////// diag_warmup_latch @ 134ac0  size 60
// callers: 13951c

/* [med/b29] warm-up/drive-cycle gate, manages E054 latch, sets FD40.0/.1 (128ms) */

char diag_warmup_latch(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  char cVar5;
  
  uVar1 = sens_coolant_at_start;
  bVar4 = lib_add_u8_sat(uVar1,diag_warmup_coolant_delta);
  bVar2 = sens_coolant;
  if ((bVar4 < bVar2) && (bVar2 = sens_coolant, diag_warmup_coolant_min < bVar2)) {
    uVar3 = DAT_00fd3a;
    DAT_00fd3a = uVar3 | 0x80;
  }
  uVar3 = sys_mode_fd1e;
  if ((uVar3 & 1) == 0) {
    diag_warmup_latch = diag_warmup_latch_init;
    cVar5 = diag_warmup_latch_init;
  }
  else {
    cVar5 = diag_warmup_latch;
    if (cVar5 == '\0') {
      uVar3 = DAT_00fd3a;
      DAT_00fd3a = uVar3 | 0x100;
      uVar3 = dtc_ff_control_word;
      if ((uVar3 & 1) == 0) {
        uVar3 = dtc_ff_control_word;
        dtc_ff_control_word = uVar3 | 1;
        return '\0';
      }
    }
  }
  return cVar5;
}



//////// dtc_report_fault @ 134afc  size 580
// callers: 135994 135d16 129e94 136006 13656a 136e3a 129daa 1337b4 13719c

/* [high/b29] central fault report/set entry (present flag, fault id, counter step) */

ushort dtc_report_fault(ushort param_1,ushort param_2,undefined2 param_3)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  ushort *puVar4;
  byte bVar5;
  ushort uVar6;
  bool bVar7;
  bool bVar8;
  undefined1 uVar9;
  ushort uVar10;
  ushort unaff_r6;
  ushort uVar11;
  ushort local_14;
  byte local_11;
  byte local_4;
  
  bVar5 = *(byte *)((uint3)param_2 + 0x1111c2) & 0xfe;
  uVar11 = 0;
  puVar4 = (ushort *)(param_2 * 2 + 0x64d0);
  uVar1 = *(ushort *)((uint3)((ushort)puVar4 & 0x3fff) + 0x108000);
  bVar2 = *(byte *)((uint3)(param_2 + 0x5178 & 0x3fff) + 0x108000);
  uVar10 = param_1;
  if (bVar5 == 0x40) {
    dtc_debounce();
    uVar10 = dtc_check_enable_cond(param_2,0x40);
    uVar11 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
    uVar11 = PSW;
    uVar11 = (uVar11 & 0x40) >> 6;
    local_14 = param_1;
  }
  else if (bVar5 == 0x20) {
    if ((param_2 == 0x23) && (uVar6 = DAT_00fd20, (uVar6 & 0x100) == 0)) {
      if ((ac_option_bits & 0x40) == 0) {
        uVar6 = DAT_00fd3a;
        DAT_00fd3a = uVar6 & 0xfffe;
      }
      else {
        uVar6 = DAT_00fd74;
        if ((uVar6 & 0x200) == 0) {
          uVar6 = DAT_00fd3a;
          DAT_00fd3a = uVar6 & 0xfffe;
        }
        else {
          uVar6 = DAT_00fd3a;
          DAT_00fd3a = uVar6 | 1;
        }
      }
    }
    local_14 = param_1;
    if ((param_1 != 0) && (local_14 = param_1, ((&dtc_status_array_2)[bVar2] & uVar1) == 0)) {
      dtc_debounce();
      uVar10 = dtc_check_enable_cond(param_2,0x20);
      uVar11 = PSW;
      uVar6 = PSW;
      PSW = uVar6 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
      uVar11 = PSW;
      uVar11 = (uVar11 & 0x40) >> 6;
      local_14 = param_1;
    }
  }
  else {
    uVar10 = CONCAT11((char)((ushort)puVar4 >> 8),*(byte *)((uint3)param_2 + 0x1111c2)) & 0xfffe;
    local_14 = param_1;
    if (bVar5 == 0x80) {
      if (param_1 != 0) {
        uVar9 = lib_add_u8_sat(*(undefined1 *)((uint3)(param_2 + 0xe1c4 & 0x3fff) + 0x108000),
                               *(undefined1 *)((uint3)(param_2 * 3) + 0x109845));
        uVar9 = lib_add_u8_sat(uVar9,param_3);
        *(undefined1 *)((uint3)(param_2 + 0xe1c4 & 0x3fff) + 0x108000) = uVar9;
        if (((param_2 == 0x11) && (uVar10 = DAT_00fd5c, (uVar10 & 0x2000) != 0)) ||
           ((param_2 == 0x12 && (uVar10 = DAT_00fd5c, (uVar10 & 0x4000) != 0)))) {
          (&dtc_occurrence_ctr)[param_2] = 0xff;
        }
      }
      if (((((&dtc_status_array_2)[bVar2] & uVar1) == 0) &&
          (uVar10 = sys_mode_fd1e, (uVar10 & 1) != 0)) && ((&dtc_occurrence_ctr)[param_2] == -1)) {
        uVar10 = 1;
      }
      else {
        uVar10 = 0;
      }
      local_14 = uVar10;
      if (uVar10 != 0) {
        uVar11 = 1;
      }
    }
  }
  if (uVar11 != 0) {
    if (local_14 == 0) {
      if (bVar5 == 0x80) {
        uVar10 = 0x80;
      }
      else {
        uVar10 = ~uVar1;
        uVar11 = (ushort)bVar2 * 2 - 0x268;
        *(ushort *)((uint3)(uVar11 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar11 & 0x3fff) + 0x108000) & uVar10;
      }
    }
    else {
      if (((&dtc_status_array_2)[*(byte *)((uint3)param_2 + 0x111178)] & *puVar4) == 0) {
        dtc_pending_add(param_2);
      }
      uVar10 = (ushort)bVar2 * 2 - 0x268;
      *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x108000) | uVar1;
    }
    bVar8 = false;
    bVar7 = false;
    uVar11 = DAT_00fd20;
    if ((uVar11 & 0x100) == 0) {
      unaff_r6 = 0;
      do {
        bVar5 = *(byte *)((uint3)(unaff_r6 + 0xe736 & 0x3fff) + 0x108000);
        local_4 = (byte)param_2;
        if (bVar5 == local_4) {
          bVar8 = true;
          break;
        }
        bVar5 = *(byte *)((uint3)(unaff_r6 + 0xe736 & 0x3fff) + 0x108000);
        if ((bVar5 == 0xff) && (!bVar7)) {
          bVar7 = true;
          local_11 = (byte)unaff_r6;
        }
        bVar3 = (byte)unaff_r6 + 1;
        unaff_r6 = (ushort)bVar3;
      } while (bVar3 < 10);
      uVar10 = (ushort)bVar5;
      if (((bVar7) && (!bVar8)) && (uVar10 = param_1, param_1 != 0)) {
        bVar8 = true;
        unaff_r6 = (ushort)local_11;
        (&dtc_active_list)[unaff_r6] = local_4;
        (&dtc_active_code)[unaff_r6] = *(undefined1 *)((uint3)param_2 + 0x11119d);
        (&dtc_confirm_ctr)[unaff_r6] = 0;
        (&dtc_heal_ctr)[unaff_r6] = 0;
        uVar10 = param_2 & 0xff00;
      }
    }
    if (bVar8) {
      uVar10 = dtc_confirm(param_2,bVar2,uVar1,unaff_r6 & 0xff);
    }
  }
  return uVar10;
}



//////// dtc_update_mil @ 134d40  size 62
// callers: 134928 12a44e 13533c

/* [med/b29] recompute MIL request from latched faults vs mask table 0x10A95C */

ushort dtc_update_mil(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0x7fff;
  uVar2 = DAT_00fd3a;
  DAT_00fd3a = uVar2 & 0xfdff;
  uVar2 = 0;
  do {
    uVar1 = 0;
    if (3 < uVar2) {
LAB_134d6c:
      if (((ac_option_bits & 0x20) != 0) && (uVar2 = eng_throttle_flags, (uVar2 & 0x200) != 0)) {
        uVar2 = diag_status_word2;
        diag_status_word2 = uVar2 | 0x8000;
      }
      return CONCAT11((char)(uVar1 >> 8),ac_option_bits) & 0xff20;
    }
    uVar1 = uVar2 << 1;
    if ((*(ushort *)((int3)&dtc_status_pending + (uint3)(uVar2 << 2)) &
        *(ushort *)((uint3)uVar1 + 0x10aec4)) != 0) {
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 | 0x8000;
      uVar2 = DAT_00fd3a;
      DAT_00fd3a = uVar2 | 0x200;
      goto LAB_134d6c;
    }
    uVar2 = uVar2 + 1;
  } while( true );
}



//////// dtc_count_stored @ 134d7e  size 204
// callers: 123a52

/* [med/b29] count distinct stored DTCs (KWP readNumberOfDTC) */

byte dtc_count_stored(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  byte bVar5;
  ushort uVar6;
  bool bVar7;
  
  bVar5 = 0;
  dtc_readout_count = 0;
  uVar6 = 0;
  do {
    *(undefined2 *)((int3)&dtc_readout_buf + (uint3)(uVar6 << 1)) = 0;
    bVar1 = (char)uVar6 + 1;
    uVar6 = (ushort)bVar1;
  } while (bVar1 < 10);
  dtc_readout_index = 0;
  while( true ) {
    uVar6 = dtc_readout_index;
    sVar4 = dtc_readout_index;
    if ((sVar4 == 0x25 || 0x25 < uVar6) || (bVar1 = dtc_readout_count, 9 < bVar1)) break;
    uVar6 = dtc_readout_index;
    if (((&dtc_status_confirmed)[(uint3)*(byte *)((uint3)uVar6 + 0x111178) * 2] &
        *(ushort *)((uint3)(uVar6 << 1) + 0x1124d0)) != 0) {
      bVar7 = false;
      uVar6 = 0;
      uVar3 = dtc_readout_index;
      uVar3 = dtc_get_code(uVar3);
      bVar1 = dtc_readout_count;
      (&dtc_readout_buf)[bVar1] = uVar3;
      uVar2 = dtc_readout_count;
      uVar2 = lib_add_u8_sat(uVar2,1);
      dtc_readout_count = uVar2;
      while ((bVar1 = dtc_readout_count, (short)uVar6 < (short)(bVar1 - 1) && (!bVar7))) {
        uVar3 = dtc_readout_index;
        sVar4 = dtc_get_code(uVar3);
        if (*(short *)((int3)&dtc_readout_buf + (uint3)(uVar6 << 1)) == sVar4) {
          bVar7 = true;
        }
        uVar6 = (ushort)(byte)((char)uVar6 + 1);
      }
      if (!bVar7) {
        bVar5 = bVar5 + 1;
      }
    }
    sVar4 = dtc_readout_index;
    dtc_readout_index = sVar4 + 1;
  }
  if (0x7f < bVar5) {
    bVar5 = 0x7f;
  }
  return bVar5;
}



//////// dtc_read_stored_list @ 134e4a  size 302
// callers: 123f08

/* [med/b29] page stored DTC codes into caller buffer (KWP readDTC) */

bool dtc_read_stored_list(undefined2 param_1,short param_2)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  short sVar5;
  byte bVar6;
  ushort uVar7;
  bool bVar8;
  
  if ((char)param_1 != '\0') {
    dtc_readout_index = 0;
    dtc_readout_count = 0;
    uVar7 = 0;
    do {
      *(undefined2 *)((int3)&dtc_readout_buf + (uint3)(uVar7 << 1)) = 0;
      bVar6 = (char)uVar7 + 1;
      uVar7 = (ushort)bVar6;
    } while (bVar6 < 10);
  }
  uVar7 = 0;
  do {
    *(undefined1 *)((uint3)(param_2 + uVar7 * 2 & 0x3fff) + 0x108000) = 0;
    *(undefined1 *)((uint3)(param_2 + 1 + uVar7 * 2 & 0x3fff) + 0x108000) = 0;
    bVar6 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar6;
  } while (bVar6 < 3);
  bVar6 = 0;
  while( true ) {
    uVar7 = dtc_readout_index;
    sVar5 = dtc_readout_index;
    if (((sVar5 == 0x25 || 0x25 < uVar7) || (3 < bVar6)) || (bVar1 = dtc_readout_count, 9 < bVar1))
    break;
    uVar7 = dtc_readout_index;
    if (((&dtc_status_confirmed)[(uint3)*(byte *)((uint3)uVar7 + 0x111178) * 2] &
        *(ushort *)((uint3)(uVar7 << 1) + 0x1124d0)) != 0) {
      bVar8 = false;
      uVar7 = 0;
      uVar4 = dtc_readout_index;
      uVar4 = dtc_get_code(uVar4,param_1);
      bVar1 = dtc_readout_count;
      (&dtc_readout_buf)[bVar1] = uVar4;
      uVar3 = dtc_readout_count;
      uVar3 = lib_add_u8_sat(uVar3,1);
      dtc_readout_count = uVar3;
      while( true ) {
        bVar1 = dtc_readout_count;
        if (((short)(bVar1 - 1) <= (short)uVar7) || (bVar8)) break;
        uVar4 = dtc_readout_index;
        sVar5 = dtc_get_code(uVar4,param_1);
        if (*(short *)((int3)&dtc_readout_buf + (uint3)(uVar7 << 1)) == sVar5) {
          bVar8 = true;
        }
        uVar7 = (ushort)(byte)((char)uVar7 + 1);
      }
      if ((bVar6 < 3) && (!bVar8)) {
        uVar4 = dtc_readout_index;
        uVar4 = dtc_get_code(uVar4,param_1);
        *(char *)((uint3)(param_2 + (ushort)bVar6 * 2 & 0x3fff) + 0x108000) =
             (char)((ushort)uVar4 >> 8);
        *(char *)((uint3)(param_2 + 1 + (ushort)bVar6 * 2 & 0x3fff) + 0x108000) = (char)uVar4;
      }
      if (!bVar8) {
        bVar6 = bVar6 + 1;
      }
    }
    sVar5 = dtc_readout_index;
    dtc_readout_index = sVar5 + 1;
  }
  if (3 < bVar6) {
    sVar5 = dtc_readout_index;
    dtc_readout_index = sVar5 + -1;
    cVar2 = dtc_readout_count;
    dtc_readout_count = cVar2 + -1;
  }
  else {
    dtc_readout_index = 0;
    dtc_readout_count = 0;
  }
  return 3 < bVar6;
}



//////// dtc_pending_read_list @ 134f78  size 144
// callers: 124158

/* [high/e3_g] E3 new: pages pending-DTC codes 0xE69A[] (count 0xE742) 3 per call into OBD mode-07
   response buffer; returns more-flag */

short dtc_pending_read_list(ushort param_1,short param_2)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  ushort uVar7;
  byte bVar10;
  ushort uVar8;
  short sVar9;
  ushort uVar11;
  
  if ((char)param_1 != '\0') {
    uVar6 = dtc_pending_count;
    param_1 = CONCAT11((char)(param_1 >> 8),uVar6);
    dtc_pending_read_cnt = uVar6;
    dtc_pending_read_idx = 0;
  }
  uVar8 = 0;
  do {
    uVar1 = param_1 >> 8;
    uVar7 = param_1 >> 8;
    param_1 = uVar1 << 8;
    *(undefined1 *)((uint3)(param_2 + uVar8 * 2 & 0x3fff) + 0x108000) = 0;
    *(undefined1 *)((uint3)(param_2 + 1 + uVar8 * 2 & 0x3fff) + 0x108000) = 0;
    bVar10 = (char)uVar8 + 1;
    uVar8 = (ushort)bVar10;
  } while (bVar10 < 3);
  uVar11 = 0;
  cVar2 = dtc_pending_read_cnt;
  uVar8 = CONCAT11((char)uVar7,cVar2);
  if (cVar2 == '\0') {
    sVar9 = uVar1 << 8;
  }
  else {
    while( true ) {
      bVar10 = (byte)(uVar8 >> 8);
      if (2 < (byte)uVar11) break;
      bVar5 = dtc_pending_read_cnt;
      bVar3 = dtc_pending_read_idx;
      bVar4 = dtc_pending_read_idx;
      if (bVar5 == bVar4 || bVar5 < bVar3) break;
      bVar10 = dtc_pending_read_idx;
      *(char *)((uint3)(param_2 + uVar11 * 2 & 0x3fff) + 0x108000) =
           (char)((ushort)(&dtc_pending_codes)[bVar10] >> 8);
      bVar10 = dtc_pending_read_idx;
      uVar8 = param_2 + 1 + uVar11 * 2;
      *(char *)((uint3)(uVar8 & 0x3fff) + 0x108000) = (char)(&dtc_pending_codes)[bVar10];
      uVar11 = (ushort)(byte)((byte)uVar11 + 1);
      cVar2 = dtc_pending_read_idx;
      dtc_pending_read_idx = cVar2 + '\x01';
    }
    bVar3 = dtc_pending_read_idx;
    bVar4 = dtc_pending_read_cnt;
    if (bVar3 < bVar4) {
      sVar9 = CONCAT11(bVar10,1);
    }
    else {
      sVar9 = (ushort)bVar10 << 8;
    }
  }
  return sVar9;
}



//////// dtc_mil_distance_counter @ 135008  size 170
// callers: 13959a

/* [low/b29] accumulates distance while MIL on -> E714/E70C (1s) */

void dtc_mil_distance_counter(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  bool bVar4;
  ushort uVar5;
  
  bVar4 = false;
  uVar5 = dtc_ff_control_word;
  if (((uVar5 & 0x10) == 0) && (uVar5 = DAT_00fd3a, (uVar5 & 0x200) != 0)) {
    dtc_mil_distance_accum = 0;
    obd_mil_distance = 0;
  }
  else {
    for (uVar5 = 0; uVar5 < 4; uVar5 = uVar5 + 1) {
      if ((*(ushort *)((int3)&dtc_status_confirmed + (uint3)(uVar5 << 2)) &
          *(ushort *)((uint3)(uVar5 << 1) + 0x10aec4)) != 0) {
        bVar4 = true;
        break;
      }
    }
    if (!bVar4) {
      dtc_mil_distance_accum = 0;
      obd_mil_distance = 0;
    }
  }
  uVar5 = DAT_00fd3a;
  if ((uVar5 & 0x200) != 0) {
    bVar1 = vss_speed;
    sVar2 = dtc_mil_distance_accum;
    dtc_mil_distance_accum = sVar2 + (ushort)bVar1;
    uVar5 = dtc_mil_distance_accum;
    if (0xe10 < uVar5) {
      sVar2 = obd_mil_distance;
      if (sVar2 != -1) {
        obd_mil_distance = sVar2 + 1;
      }
      sVar2 = dtc_mil_distance_accum;
      dtc_mil_distance_accum = sVar2 + -0xe10;
    }
  }
  uVar5 = DAT_00fd3a;
  uVar3 = dtc_ff_control_word;
  dtc_ff_control_word = uVar3 & 0xffef | ((uVar5 & 0x200) >> 9) << 4;
  uVar5 = obd_distance_since_clear_accum;
  if (uVar5 < 0xe10) {
    bVar1 = vss_speed;
    sVar2 = obd_distance_since_clear_accum;
    obd_distance_since_clear_accum = sVar2 + (ushort)bVar1;
  }
  else {
    sVar2 = obd_dist_since_clear;
    if (sVar2 != -1) {
      obd_dist_since_clear = sVar2 + 1;
      obd_distance_since_clear_accum = uVar5 - 0xe10;
    }
  }
  return;
}



//////// dtc_debounce @ 1350b2  size 174
// callers: 134964 134afc

/* [med/b29] consolidate fault bits into grouped summaries FD3E.10-15 */

void dtc_debounce(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd9a;
  if (((((uVar1 & 0x80) == 0) && (uVar1 = DAT_00fde8, (uVar1 & 0x80) == 0)) &&
      (uVar1 = DAT_00fd9a, (uVar1 & 0x20) == 0)) &&
     (((uVar1 = DAT_00fde8, (uVar1 & 0x20) == 0 && (uVar1 = DAT_00fd9a, (uVar1 & 0x10) == 0)) &&
      ((uVar1 = DAT_00fde8, (uVar1 & 0x10) == 0 &&
       ((uVar1 = DAT_00fd9a, (uVar1 & 0x40) == 0 && (uVar1 = DAT_00fde8, (uVar1 & 0x40) == 0))))))))
  {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xfffd;
  }
  else {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 2;
  }
  uVar1 = DAT_00fd9a;
  if (((((uVar1 & 8) == 0) && (uVar1 = DAT_00fde8, (uVar1 & 8) == 0)) &&
      (uVar1 = DAT_00fd9a, (uVar1 & 4) == 0)) && (uVar1 = DAT_00fde8, (uVar1 & 4) == 0)) {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xfffb;
  }
  else {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 4;
  }
  uVar1 = DAT_00fd9c;
  if ((((uVar1 & 0x80) == 0) && (uVar1 = DAT_00fdec, (uVar1 & 0x80) == 0)) &&
     ((uVar1 = DAT_00fd9c, (uVar1 & 0x40) == 0 && (uVar1 = DAT_00fdec, (uVar1 & 0x40) == 0)))) {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xfff7;
  }
  else {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 8;
  }
  uVar1 = dtc_status_array_2;
  if ((((uVar1 & 0x2000) == 0) && (uVar1 = dtc_status_confirmed, (uVar1 & 0x2000) == 0)) &&
     ((uVar1 = dtc_status_array_2, (uVar1 & 0x400) == 0 &&
      (((uVar1 = dtc_status_confirmed, (uVar1 & 0x400) == 0 &&
        (uVar1 = dtc_status_array_2, (uVar1 & 0x800) == 0)) &&
       (uVar1 = dtc_status_confirmed, (uVar1 & 0x800) == 0)))))) {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xffef;
  }
  else {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 0x10;
  }
  uVar1 = DAT_00fd9a;
  if ((((uVar1 & 0x8000) == 0) && (uVar1 = DAT_00fde8, (uVar1 & 0x8000) == 0)) &&
     (((uVar1 = DAT_00fd9c, (uVar1 & 0x10) == 0 &&
       ((uVar1 = DAT_00fdec, (uVar1 & 0x10) == 0 && (uVar1 = DAT_00fd9c, (uVar1 & 8) == 0)))) &&
      (uVar1 = DAT_00fdec, (uVar1 & 8) == 0)))) {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xffdf;
  }
  else {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 | 0x20;
  }
  uVar1 = DAT_00fd9a;
  if (((((uVar1 & 0x4000) == 0) && (uVar1 = DAT_00fde8, (uVar1 & 0x4000) == 0)) &&
      (uVar1 = DAT_00fd9c, (uVar1 & 4) == 0)) &&
     (((uVar1 = DAT_00fdec, (uVar1 & 4) == 0 && (uVar1 = DAT_00fd9c, (uVar1 & 2) == 0)) &&
      (uVar1 = DAT_00fdec, (uVar1 & 2) == 0)))) {
    uVar1 = DAT_00fd3a;
    DAT_00fd3a = uVar1 & 0xffbf;
    return;
  }
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 | 0x40;
  return;
}



//////// dtc_check_enable_cond @ 135160  size 476
// callers: 134964 134afc

/* [med/b29] map enable-condition ids 0x1E-0x24 to status-bit tests, return PSW.C */

ushort dtc_check_enable_cond(short param_1,ushort param_2)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  if ((char)param_2 == '@') {
    if (param_1 == 0x20) {
      uVar1 = PSW;
      uVar1 = PSW;
      uVar1 = DAT_00fd3a;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    if (param_1 == 0x1e) {
      uVar1 = PSW;
      uVar1 = PSW;
      uVar1 = DAT_00fd3a;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    if (param_1 == 0x21) {
      uVar1 = PSW;
      uVar1 = PSW;
      uVar1 = dtc_status_array_2;
      uVar1 = PSW;
      uVar1 = dtc_status_confirmed;
      uVar1 = PSW;
      uVar1 = DAT_00fd9a;
      uVar1 = PSW;
      uVar1 = DAT_00fde8;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    param_2 = 0;
    if (param_1 == 0x1f) {
      uVar1 = PSW;
      uVar1 = PSW;
      uVar1 = dtc_status_array_2;
      uVar1 = PSW;
      uVar1 = dtc_status_confirmed;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
  }
  else if ((char)param_2 == ' ') {
    if (param_1 == 0x24) {
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    if (param_1 == 0x22) {
      uVar1 = PSW;
      uVar1 = DAT_00fd9c;
      uVar1 = PSW;
      uVar1 = DAT_00fdec;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    param_2 = 0;
    if (param_1 == 0x23) {
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
  }
  return param_2 & 0xff00;
}



//////// dtc_confirm @ 13533c  size 412
// callers: 134964 134afc

/* [high/b29] confirm/age one fault slot; set confirmed bit, MIL, freeze frame */

void dtc_confirm(ushort param_1,ushort param_2,ushort param_3,byte param_4)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar2 = DAT_00fd20;
  if ((uVar2 & 0x100) == 0) {
    uVar6 = (ushort)*(byte *)((uint3)(param_4 + 0xe718 & 0x3fff) + 0x108000);
    uVar2 = (short)&dtc_debounce_cfg + param_1 * 3;
    if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) == '\0') {
      uVar2 = (param_2 & 0xff) * 4 - 0x21a;
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~param_3;
      dtc_update_mil();
      uVar2 = (param_2 & 0xff) * 4 - 0x21c;
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~param_3;
      uVar7 = 0;
      (&dtc_active_code)[param_4] = 0;
      (&dtc_heal_ctr)[param_4] = 0;
      (&dtc_active_list)[param_4] = 0xff;
    }
    else {
      uVar4 = (param_2 & 0xff) << 1;
      if ((*(ushort *)((int3)&dtc_status_array_2 + (uint3)uVar4) & param_3) == 0) {
        uVar2 = (param_2 & 0xff) * 4 - 0x21a;
        if ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & param_3) == 0) {
          uVar7 = 0;
          if (((*(ushort *)((int3)&dtc_status_confirmed + (uint3)((param_2 & 0xff) << 2)) & param_3)
               == 0) && ((&dtc_heal_ctr)[param_4] == '\0')) {
            (&dtc_active_code)[param_4] = 0;
            (&dtc_active_list)[param_4] = 0xff;
          }
        }
        else {
          uVar7 = uVar6 - 1;
          if (uVar6 < 2) {
            uVar7 = 0;
            *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
                 *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~param_3;
            dtc_update_mil();
          }
        }
      }
      else {
        sVar5 = (param_2 & 0xff) * 4;
        uVar3 = sVar5 - 0x21a;
        if ((*(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) & param_3) == 0) {
          uVar7 = uVar6 + 1;
          if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) <= uVar7) {
            *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
                 *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) | param_3;
            bVar1 = (*(ushort *)((uint3)uVar4 + 0x10aec4) & param_3) != 0;
            if (bVar1) {
              uVar2 = diag_status_word2;
              diag_status_word2 = uVar2 | 0x8000;
              uVar2 = DAT_00fd3a;
              DAT_00fd3a = uVar2 | 0x200;
            }
            uVar7 = (ushort)*(byte *)((uint3)(param_1 * 3) + 0x109844);
            uVar2 = sVar5 - 0x21c;
            *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
                 *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) | param_3;
            dtc_freeze_frame_capture_2
                      (param_1,(*(byte *)((uint3)param_1 + 0x1111c2) & 1) != 0,bVar1);
            dtc_freeze_frame_capture(*(undefined1 *)((uint3)param_1 + 0x11119d));
          }
        }
        else {
          uVar7 = (ushort)*(byte *)((uint3)(param_1 * 3) + 0x109844);
        }
      }
    }
    (&dtc_confirm_ctr)[param_4] = (char)uVar7;
  }
  return;
}



//////// dtc_update_status @ 1354d8  size 196
// callers: 134964

/* [med/b29] per-fault heal/aging on pending path; frees slot when healed */

void dtc_update_status(short param_1,ushort param_2,ushort param_3,ushort param_4)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  
  bVar1 = *(byte *)((uint3)((param_4 & 0xff) + 0xe722 & 0x3fff) + 0x108000);
  uVar3 = (param_2 & 0xff) * 4;
  uVar2 = uVar3 - 0x21c;
  bVar5 = bVar1;
  if ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & param_3) != 0) {
    if ((*(ushort *)((int3)&dtc_status_array_2 + (uint3)((param_2 & 0xff) << 1)) & param_3) == 0) {
      uVar4 = DAT_00fd3a;
      if (((((uVar4 & 0x80) != 0) &&
           ((*(ushort *)((int3)&dtc_status_pending + (uint3)uVar3) & param_3) == 0)) &&
          (uVar3 = DAT_00fd20, (uVar3 & 0x100) == 0)) && (bVar5 = bVar1 - 1, bVar1 < 2)) {
        bVar5 = 0;
        *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~param_3;
        dtc_freeze_frame_clear_if_match(param_1);
        if (((param_1 == 0x22) && (uVar2 = DAT_00fdf0, (uVar2 & 0x200) == 0)) ||
           ((param_1 == 0x23 && (uVar2 = DAT_00fdf0, (uVar2 & 0x400) == 0)))) {
          uVar2 = dtc_ff_control_word;
          dtc_ff_control_word = uVar2 & 0xff7f;
          uVar2 = dtc_ff_control_word;
          dtc_ff_control_word = uVar2 & 0xfeff;
          uVar2 = dtc_ff_control_word;
          dtc_ff_control_word = uVar2 & 0xfdff;
          uVar2 = dtc_ff_control_word;
          dtc_ff_control_word = uVar2 & 0xfbff;
          uVar2 = diag_monitor_enable_flags;
          diag_monitor_enable_flags = uVar2 & 0x7fff;
          uVar2 = diag_monitor_enable_flags;
          diag_monitor_enable_flags = uVar2 & 0xbfff;
          uVar2 = diag_monitor_enable_flags;
          diag_monitor_enable_flags = uVar2 & 0xdfff;
          uVar2 = diag_monitor_enable_flags;
          diag_monitor_enable_flags = uVar2 & 0xefff;
        }
        if ((&dtc_confirm_ctr)[param_4 & 0xff] == '\0') {
          (&dtc_active_code)[param_4 & 0xff] = 0;
          (&dtc_active_list)[param_4 & 0xff] = 0xff;
        }
      }
    }
    else {
      bVar5 = dtc_heal_reload;
    }
  }
  (&dtc_heal_ctr)[param_4 & 0xff] = bVar5;
  return;
}



//////// dtc_freeze_frame_capture_2 @ 13559c  size 192
// callers: 13533c

/* [med/e3_g] [b29/e3] captures a freeze-frame snapshot when a fault confirms (with a priority
   arbitration on FDD4 bits so a higher-priority freeze frame is not overwritten) */

void dtc_freeze_frame_capture_2(undefined2 param_1,char param_2,char param_3)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  bool bVar5;
  
  bVar5 = false;
  uVar2 = dtc_ff_control_word;
  if ((uVar2 & 8) == 0) {
    if ((param_2 == '\x01') && (uVar2 = dtc_ff_control_word, (uVar2 & 2) == 0)) {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 | 2;
      bVar5 = true;
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 & 0xfffb;
    }
    else if ((((param_2 != '\x01') && (uVar2 = dtc_ff_control_word, (uVar2 & 4) == 0)) &&
             (uVar2 = dtc_ff_control_word, (uVar2 & 2) == 0)) && (param_3 != '\0')) {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 | 4;
      bVar5 = true;
    }
  }
  else if (param_2 == '\x01') {
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 | 2;
    bVar5 = true;
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 & 0xfffb;
  }
  else {
    if ((param_3 == '\0') || (uVar2 = dtc_ff_control_word, (uVar2 & 4) != 0)) {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 & 0xfffb;
    }
    else {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 | 4;
    }
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 & 0xfffd;
    bVar5 = true;
  }
  if (bVar5) {
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 & 0xfff7;
    diag_ff_owner = param_1;
    obd_calc_pid04_load();
    uVar1 = obd_pid04_load;
    obd_ff_load = uVar1;
    uVar4 = crank_rpm_word;
    diag_ff_rpm = uVar4;
    uVar4 = lam_factor;
    diag_ff_stft = (char)((ushort)uVar4 >> 8);
    uVar1 = lam_adapt_add_nv;
    dtc_ff_lam_add = uVar1;
    uVar1 = lam_adapt_mul_nv;
    diag_ff_ltft = uVar1;
    uVar1 = vss_speed;
    diag_ff_speed = uVar1;
    uVar1 = sens_coolant_raw_conv;
    diag_ff_temp = uVar1;
    uVar1 = sens_map_obd;
    diag_ff_map = uVar1;
    uVar4 = ff_capture_flags;
    uVar2 = immo_status_word;
    uVar3 = ff_capture_flags;
    ff_capture_flags = uVar3 & 0x7fff | ((uVar2 & 0x80) >> 7) << 0xf;
    uVar4 = dtc_get_code(param_1);
    diag_ff_dtc = uVar4;
  }
  return;
}



//////// dtc_freeze_frame_clear_if_match @ 13565c  size 16
// callers: 1354d8

/* [high/b29] clear freeze frame if healed fault id == stored E712 */

void dtc_freeze_frame_clear_if_match(short param_1)

{
  short sVar1;
  
  sVar1 = diag_ff_owner;
  if (param_1 == sVar1) {
    dtc_freeze_frame_reset(param_1);
  }
  return;
}



//////// dtc_freeze_frame_reset @ 13566c  size 62
// callers: 13486a 13565c

/* [high/b29] reset freeze-frame block to defaults (adaptives=0x80) */

void dtc_freeze_frame_reset(void)

{
  ushort uVar1;
  
  diag_ff_owner = 0;
  obd_ff_load = 0;
  diag_ff_rpm = 0;
  diag_ff_stft = 0x80;
  dtc_ff_lam_add = 0x80;
  diag_ff_ltft = 0x80;
  diag_ff_speed = 0;
  diag_ff_temp = 0;
  diag_ff_map = 0;
  uVar1 = ff_capture_flags;
  ff_capture_flags = uVar1 & 0x7fff;
  diag_ff_dtc = 0;
  uVar1 = dtc_ff_control_word;
  dtc_ff_control_word = uVar1 & 0xfffd;
  uVar1 = dtc_ff_control_word;
  dtc_ff_control_word = uVar1 & 0xfffb;
  uVar1 = dtc_ff_control_word;
  dtc_ff_control_word = uVar1 | 8;
  return;
}



//////// dtc_get_code @ 1356aa  size 148
// callers: 134e4a 13573e 13559c 134d7e

/* [med/b29] map internal fault id -> stored DTC code word (table 0x10A912; O2 special) */

undefined2 dtc_get_code(short param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  if ((param_1 == 0x22) || (param_1 == 0x23)) {
    uVar5 = dtc_ff_control_word;
    uVar2 = dtc_ff_control_word;
    uVar3 = dtc_ff_control_word;
    uVar4 = dtc_ff_control_word;
    bVar1 = (byte)((uVar2 & 0x80) >> 7) | (((byte)((ushort)uVar5 >> 8) & 1) == 1) << 1 |
            (((byte)((ushort)uVar3 >> 8) & 2) == 2) << 2 |
            (((byte)((ushort)uVar4 >> 8) & 4) == 4) << 3;
    if (bVar1 == 1) {
      uVar5 = dtc_code_misfire_cyl1;
    }
    else if (bVar1 == 2) {
      uVar5 = dtc_code_misfire_cyl2;
    }
    else if (bVar1 == 4) {
      uVar5 = dtc_code_misfire_cyl3;
    }
    else if (bVar1 == 8) {
      uVar5 = dtc_code_misfire_cyl4;
    }
    else {
      uVar5 = dtc_code_misfire_multi;
    }
  }
  else {
    uVar5 = *(undefined2 *)((uint3)(ushort)(param_1 << 1) + 0x10ae7a);
  }
  return uVar5;
}



//////// dtc_pending_add @ 13573e  size 186
// callers: 134afc

/* [high/e3_g] E3 new: add newly set fault (if cal 0x1843[id*3]!=0) to pending-DTC list
   0xE69A/0xE743, count 0xE742 (max 10) */

void dtc_pending_add(ushort param_1)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  short sVar4;
  undefined2 uVar5;
  ushort unaff_r7;
  ushort uVar6;
  bool bVar7;
  
  if (*(char *)((uint3)(param_1 * 3) + 0x109843) != '\0') {
    bVar7 = false;
    uVar6 = 0;
    while (bVar2 = dtc_pending_count, uVar6 < bVar2) {
      sVar4 = dtc_get_code(param_1);
      if (*(short *)((int3)&dtc_pending_codes + (uint3)(uVar6 << 1)) == sVar4) {
        bVar7 = true;
        unaff_r7 = uVar6;
        uVar6 = 10;
      }
      else {
        uVar6 = uVar6 + 1;
      }
    }
    if (bVar7) {
      uVar6 = 0;
      do {
        uVar1 = uVar6 * 10 + unaff_r7 + 0xe743;
        if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x108000) == -1) {
          (&dtc_pending_ids)[uVar6 * 10 + unaff_r7] = (char)param_1;
          uVar6 = 3;
        }
        else if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) == param_1) {
          uVar6 = 3;
        }
        else {
          uVar6 = uVar6 + 1;
        }
      } while (uVar6 < 3);
    }
    else {
      bVar2 = dtc_pending_count;
      if (bVar2 < 10) {
        uVar5 = dtc_get_code(param_1);
        bVar2 = dtc_pending_count;
        (&dtc_pending_codes)[bVar2] = uVar5;
        bVar2 = dtc_pending_count;
        (&dtc_pending_ids)[bVar2] = (char)param_1;
        cVar3 = dtc_pending_count;
        dtc_pending_count = cVar3 + '\x01';
      }
    }
  }
  return;
}



//////// dtc_pending_prune @ 1357f8  size 176
// callers: 134964

/* [high/e3_g] E3 new: remove pending-DTC entries whose fault ids all pass
   dtc_pending_monitor_passed; called from dtc_monitor */

void dtc_pending_prune(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  ushort unaff_r9;
  
  uVar5 = 0;
  while (bVar2 = dtc_pending_count, uVar5 < bVar2) {
    unaff_r9 = unaff_r9 | 1;
    uVar4 = 0;
    while ((uVar4 < 3 && ((&dtc_pending_ids)[uVar4 * 10 + uVar5] != -1))) {
      cVar3 = dtc_pending_monitor_passed((&dtc_pending_ids)[uVar4 * 10 + uVar5]);
      if (cVar3 == '\0') {
        unaff_r9 = 0;
        uVar4 = 3;
      }
      else {
        uVar4 = uVar4 + 1;
      }
    }
    if ((unaff_r9 & 1) == 0) {
      uVar5 = uVar5 + 1;
    }
    else {
      bVar2 = dtc_pending_count;
      uVar4 = (ushort)bVar2 * 2 + 0xe698;
      *(undefined2 *)((int3)&dtc_pending_codes + (uint3)(uVar5 << 1)) =
           *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x108000);
      *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x108000) = 0;
      uVar4 = 0;
      do {
        bVar2 = dtc_pending_count;
        uVar1 = (ushort)bVar2 + uVar4 * 10 + 0xe742;
        (&dtc_pending_ids)[uVar5 + uVar4 * 10] = *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000)
        ;
        *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0xff;
        uVar4 = uVar4 + 1;
      } while (uVar4 < 3);
      cVar3 = dtc_pending_count;
      dtc_pending_count = cVar3 + -1;
    }
  }
  return;
}



//////// dtc_pending_monitor_passed @ 1358a8  size 198
// callers: 1357f8

/* [high/e3_g] E3 new: 1 if fault id absent and its monitor completed (0x20:FD36.2, 0x1E:FD3C.4,
   0x24:FD3C.1, 0x22/23:FD3C.15, else FD3A.8) */

undefined4 dtc_pending_monitor_passed(ushort param_1)

{
  ushort uVar1;
  ushort unaff_r9;
  ushort uVar2;
  
  uVar1 = (&dtc_status_array_2)[*(byte *)((uint3)param_1 + 0x111178)] &
          *(ushort *)((uint3)(param_1 << 1) + 0x1124d0);
  if (uVar1 == 0) {
    if (param_1 == 0x20) {
      uVar2 = DAT_00fd36;
      if ((uVar2 & 4) == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = unaff_r9 | 1;
      }
    }
    else if (param_1 == 0x1e) {
      uVar2 = DAT_00fd3c;
      if ((uVar2 & 0x10) == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = unaff_r9 | 1;
      }
    }
    else if (param_1 == 0x24) {
      uVar2 = DAT_00fd3c;
      if ((uVar2 & 2) == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = unaff_r9 | 1;
      }
    }
    else if ((param_1 == 0x23) || (uVar1 = 0x22, param_1 == 0x22)) {
      uVar1 = 0x46;
      if (((((&dtc_status_array_2)[DAT_11119b] & DAT_112516) == 0) &&
          (uVar1 = 0x22, ((&dtc_status_array_2)[DAT_11119a] & DAT_112514) == 0)) &&
         (uVar2 = DAT_00fd3c, (uVar2 & 0x8000) != 0)) {
        uVar2 = unaff_r9 | 1;
      }
      else {
        uVar2 = 0;
      }
    }
    else {
      uVar2 = DAT_00fd3a;
      if ((uVar2 & 0x100) == 0) {
        uVar2 = 0;
      }
      else {
        uVar2 = unaff_r9 | 1;
      }
    }
    uVar2 = uVar2 & 1;
  }
  else {
    uVar2 = ((param_1 & 0x7fff) >> 7) << 8;
  }
  return CONCAT22(uVar1,uVar2);
}



//////// diag_nop_135162 @ 13596e  size 2
// callers: 

/* [high/b30] empty stub (single RET) */

void diag_nop_135162(void)

{
  return;
}



//////// diag_mon_a_reset_alias1 @ 135970  size 6
// callers: 12c5e8

/* [high/b30] tail-call to diag_mon_a_reset (135170), init path 12c9d6 */

void diag_mon_a_reset_alias1(void)

{
  diag_mon_a_reset();
  return;
}



//////// diag_mon_a_reset_alias2 @ 135976  size 6
// callers: 12c3ca

/* [high/b30] tail-call to diag_mon_a_reset (135170), init path 12c7c0 */

void diag_mon_a_reset_alias2(void)

{
  diag_mon_a_reset();
  return;
}



//////// diag_mon_a_reset @ 13597c  size 24
// callers: 135994 135976 135970

/* [high/b30] clears monitor-A counters/state (e4aa,e4a8,e1bc) and its FD40/FD76/FD78 enable bits */

void diag_mon_a_reset(void)

{
  ushort uVar1;
  
  Ram00e4dc = 0;
  Ram00e4da = 0;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xffef;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xfffe;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xefff;
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 & 0xefff;
  uVar1 = DAT_00fd3a;
  DAT_00fd3a = uVar1 & 0xefff;
  Ram00e1ea = 0;
  return;
}



//////// diag_mon_a_run @ 135994  size 622
// callers: 139484

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [med/b30] monitor-A state machine (state e1bc 0/0x10/0x20), gated by steady-state + enable, 32 ms
   task 13895c */

void diag_mon_a_run(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  short sVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  short sVar9;
  byte bVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  
  sVar4 = Ram00e1ea;
  if (sVar4 == 0) {
    Ram00e1ea = 0x10;
  }
  else if (sVar4 == 0x10) {
    diag_steady_state_detect();
    diag_mon_a_enable_cond();
    uVar11 = DAT_00fd34;
    if (((uVar11 & 0x20) != 0) && (uVar11 = DAT_00fd72, (uVar11 & 0x10) != 0)) {
      Ram00e1ea = 0x20;
      diag_mon_a_timer = diag_mon_a_timer_init;
      Ram00e4dc = 0;
      Ram00e4da = 0;
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 | 0x800;
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 | 0x4000;
      uVar11 = DAT_00fd3c;
      DAT_00fd3c = uVar11 | 1;
    }
  }
  else if (sVar4 == 0x20) {
    diag_steady_state_detect();
    diag_mon_a_enable_cond();
    uVar11 = DAT_00fd34;
    if ((((uVar11 & 0x20) == 0) || (uVar11 = DAT_00fd72, (uVar11 & 0x10) == 0)) ||
       (uVar11 = DAT_00fd3c, (uVar11 & 1) == 0)) {
      Ram00e1ea = 0x10;
      diag_mon_a_timer = 0;
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 & 0xf7ff;
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 & 0xbfff;
    }
    else {
      uVar11 = DAT_00fd3c;
      if (((((uVar11 & 1) != 0) && (cVar1 = diag_mon_a_timer, cVar1 == '\0')) &&
          (uVar11 = DAT_00fd34, (uVar11 & 0x20) != 0)) &&
         (uVar11 = DAT_00fd72, (uVar11 & 0x10) != 0)) {
        Ram00e1ea = 0x30;
        diag_mon_a_timer = diag_mon_a_timer2_init;
        uVar5 = lam_factor_mean;
        Ram00e4da = uVar5;
        uVar11 = DAT_00fd3a;
        DAT_00fd3a = uVar11 & 0xf7ff;
        uVar11 = DAT_00fd3a;
        DAT_00fd3a = uVar11 | 0x400;
        uVar11 = DAT_00fd3c;
        DAT_00fd3c = uVar11 | 1;
      }
    }
  }
  else if (sVar4 == 0x30) {
    diag_steady_state_detect();
    diag_mon_a_enable_cond();
    uVar11 = DAT_00fd34;
    if ((((uVar11 & 0x20) == 0) || (uVar11 = DAT_00fd72, (uVar11 & 0x10) == 0)) ||
       (uVar11 = DAT_00fd3c, (uVar11 & 1) == 0)) {
      Ram00e1ea = 0x10;
      diag_mon_a_timer = 0;
      Ram00e4da = 0;
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 & 0xfbff;
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 & 0xbfff;
    }
    else {
      uVar11 = DAT_00fd3c;
      if ((((uVar11 & 1) != 0) && (cVar1 = diag_mon_a_timer, cVar1 == '\0')) &&
         ((uVar11 = DAT_00fd34, (uVar11 & 0x20) != 0 && (uVar11 = DAT_00fd72, (uVar11 & 0x10) != 0))
         )) {
        Ram00e1ea = 0x40;
        uVar5 = lam_factor_mean;
        Ram00e4dc = uVar5;
        uVar11 = DAT_00fd3a;
        DAT_00fd3a = uVar11 & 0xfbff;
        uVar11 = DAT_00fd3a;
        DAT_00fd3a = uVar11 & 0xbfff;
      }
    }
  }
  else if (sVar4 == 0x40) {
    diag_steady_state_detect();
    diag_mon_a_enable_cond();
    uVar11 = DAT_00fd72;
    if ((uVar11 & 0x1000) != 0) {
      Ram00e1ea = 0x50;
    }
  }
  else if (sVar4 != 0x50) {
    Ram00e1ea = 0;
  }
  sVar4 = Ram00e1ea;
  if (sVar4 == 0) {
    diag_mon_a_reset();
    goto LAB_135bd6;
  }
  if (sVar4 == 0x10) {
    uVar11 = DAT_00fd3a;
    DAT_00fd3a = uVar11 & 0xefff;
    goto LAB_135bd6;
  }
  if (sVar4 == 0x20) {
    bVar10 = lib_sub_u8_floor0(diag_mon_a_timer_init,uRam1098c3);
    bVar2 = diag_mon_a_timer;
    if (bVar10 < bVar2) {
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 | 0x1000;
    }
    else {
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 & 0xefff;
    }
    uVar5 = lam_factor_mean;
    uVar6 = lam_factor_mean_hold;
    uVar11 = lib_absdiff_u16(uVar5,uVar6);
    if (_diag_mon_a_lam_dev_max < uVar11) {
      uVar11 = DAT_00fd3c;
      DAT_00fd3c = uVar11 & 0xfffe;
    }
    goto LAB_135bd6;
  }
  if (sVar4 == 0x30) {
    bVar10 = lib_sub_u8_floor0(diag_mon_a_timer2_init,uRam1098c3);
    bVar2 = diag_mon_a_timer;
    if (bVar10 < bVar2) {
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 | 0x1000;
    }
    else {
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 & 0xefff;
    }
    uVar5 = lam_factor_mean;
    uVar6 = lam_factor_mean_hold;
    uVar11 = lib_absdiff_u16(uVar5,uVar6);
    if (_diag_mon_a_lam_dev_max < uVar11) {
      uVar11 = DAT_00fd3c;
      DAT_00fd3c = uVar11 & 0xfffe;
    }
    goto LAB_135bd6;
  }
  if (sVar4 != 0x40) {
    if (sVar4 == 0x50) {
      uVar11 = DAT_00fd3a;
      DAT_00fd3a = uVar11 & 0xefff;
    }
    goto LAB_135bd6;
  }
  uVar3 = diag_mon_a_last_aircharge;
  lib_axis_search_u8_x(0x5dcf,uVar3);
  uVar12 = lib_interp1d_u16((short)&diag_mon_a_shift_max_pos);
  uVar3 = diag_mon_a_last_aircharge;
  lib_axis_search_u8_x(0x5dcf,uVar3);
  uVar13 = lib_interp1d_u16((short)&diag_mon_a_shift_max_neg);
  uVar11 = Ram00e4da;
  uVar7 = Ram00e4dc;
  uVar8 = Ram00e4dc;
  if ((uVar11 == uVar8 || uVar11 < uVar7) || (sVar4 = Ram00e4dc, uVar11 - sVar4 <= uVar12)) {
    uVar11 = Ram00e4da;
    uVar7 = Ram00e4dc;
    if (uVar11 < uVar7) {
      sVar9 = Ram00e4dc;
      sVar4 = Ram00e4da;
      if (uVar13 < (ushort)(sVar9 - sVar4)) goto LAB_135bb2;
    }
    uVar11 = DAT_00fd74;
    DAT_00fd74 = uVar11 & 0xefff;
    dtc_report_fault(0,0x21,0);
  }
  else {
LAB_135bb2:
    uVar11 = DAT_00fd74;
    DAT_00fd74 = uVar11 | 0x1000;
    dtc_report_fault(1,0x21,0);
  }
  uVar11 = DAT_00fd72;
  DAT_00fd72 = uVar11 | 0x1000;
LAB_135bd6:
  if (((diag_obd_feature_word & 8) == 0) || ((diag_obd_feature_word & 0x10) == 0)) {
    ign_altmode_load_mult = 0x80;
  }
  else {
    ign_altmode_load_mult = diag_mon_a_altmode_mult;
  }
  return;
}



//////// diag_mon_a_timer_dec @ 135c02  size 20
// callers: 13932a

/* [med/b30] on FD30.15 set, floor-decrements monitor-A timer e1b9 */

void diag_mon_a_timer_dec(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00fd2c;
  if ((uVar1 & 0x20) != 0) {
    uVar2 = diag_mon_a_timer;
    uVar2 = lib_sub_u8_floor0(uVar2,1);
    diag_mon_a_timer = uVar2;
  }
  return;
}



//////// diag_mon_a_enable_cond @ 135c16  size 72
// callers: 135994

/* [med/b30] evaluates monitor-A enable conditions -> FD76.4 (immo/coolant/iat/baro/run-ok gated) */

void diag_mon_a_enable_cond(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = DAT_00fd3a;
  if (((((((uVar3 & 0x2000) == 0) || (uVar3 = immo_status_word, (uVar3 & 0x80) == 0)) ||
        (uVar3 = DAT_00fd72, (uVar3 & 0x1000) != 0)) ||
       ((uVar3 = diag_monitor_enable_flags, (uVar3 & 0x10) == 0 ||
        (uVar3 = diag_status_word2, (uVar3 & 2) != 0)))) ||
      ((cVar4 = diag_conditions_ok(), cVar4 == '\0' ||
       ((sVar2 = dtc_debounce_3, sVar2 != 0 ||
        (bVar1 = sens_coolant, bVar1 <= diag_mon_a_coolant_min)))))) ||
     ((bVar1 = sens_iat, bVar1 <= diag_mon_a_iat_min ||
      (bVar1 = load_baro_inv, diag_mon_a_baro_inv_max <= bVar1)))) {
    uVar3 = DAT_00fd72;
    DAT_00fd72 = uVar3 & 0xffef;
    return;
  }
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 | 0x10;
  return;
}



//////// diag_steady_state_detect @ 135c5e  size 130
// callers: 135994

/* [med/b30] detects stable operating point (MAP/RPM32/air-charge within cal tolerances) ->
   FD40.6/.8, latches e1ba/e1bb */

void diag_steady_state_detect(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = immo_comm_flags;
  if ((uVar3 & 0x1000) == 0) {
    uVar3 = DAT_00fd3a;
    DAT_00fd3a = uVar3 & 0xdfff;
    goto LAB_135cca;
  }
  uVar1 = sens_map;
  uVar3 = lib_absdiff_u16(uVar1,diag_steady_map_ref);
  if (diag_steady_map_tol < uVar3) {
LAB_135c8a:
    uVar3 = DAT_00fd3a;
    if ((uVar3 & 0x8000) == 0) {
      uVar3 = DAT_00fd3a;
      DAT_00fd3a = uVar3 & 0x7fff;
      uVar3 = DAT_00fd3a;
      DAT_00fd3a = uVar3 & 0xdfff;
      goto LAB_135cca;
    }
  }
  else {
    uVar1 = eng_speed_rpm32;
    uVar3 = lib_absdiff_u16(uVar1,diag_steady_rpm_ref);
    if (diag_steady_rpm_tol2 < uVar3) goto LAB_135c8a;
  }
  uVar3 = DAT_00fd3a;
  DAT_00fd3a = uVar3 | 0x8000;
  uVar1 = load_air_charge;
  uVar2 = diag_mon_a_last_aircharge;
  uVar3 = lib_absdiff_u16(uVar1,uVar2);
  if (uVar3 <= diag_steady_aircharge_tol) {
    uVar1 = eng_speed_rpm32;
    uVar2 = diag_mon_a_last_rpm32;
    uVar3 = lib_absdiff_u16(uVar1,uVar2);
    if (uVar3 <= diag_steady_rpm_tol) {
      uVar3 = DAT_00fd3a;
      DAT_00fd3a = uVar3 | 0x2000;
      goto LAB_135cca;
    }
  }
  uVar3 = DAT_00fd3a;
  DAT_00fd3a = uVar3 & 0xdfff;
  uVar3 = DAT_00fd3a;
  DAT_00fd3a = uVar3 & 0x7fff;
LAB_135cca:
  uVar3 = DAT_00fd3a;
  if ((uVar3 & 0x2000) == 0) {
    uVar1 = load_air_charge;
    diag_mon_a_last_aircharge = uVar1;
    uVar1 = eng_speed_rpm32;
    diag_mon_a_last_rpm32 = uVar1;
  }
  return;
}



//////// diag_clr_fdd4_b5_on_event @ 135ce0  size 40
// callers: 12c6ca 138cbe

/* [med/b30] on engine event code 0/2/3/5 clears readiness bit FDD4.5 */

void diag_clr_fdd4_b5_on_event(short param_1)

{
  ushort uVar1;
  
  if ((((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) || (param_1 == 2)) {
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xffdf;
    diag_rdy_failcnt_fuelsys = 0;
    diag_m06_fuelsys_value = 0x8000;
    diag_m06_fuelsys_min = 0;
    diag_m06_fuelsys_max = 0xffff;
  }
  return;
}



//////// diag_nop_1354e8 @ 135d08  size 2
// callers: 

/* [high/b30] empty stub (single RET) */

void diag_nop_1354e8(void)

{
  return;
}



//////// lam_adapt_reset_alias1 @ 135d0a  size 6
// callers: 12c5e8

/* [high/b30] tail-call to lam_adapt_reset (1356c0), init path 12c9d6 */

void lam_adapt_reset_alias1(void)

{
  lam_adapt_reset_2();
  return;
}



//////// lam_adapt_reset_alias2 @ 135d10  size 6
// callers: 12c3ca

/* [high/b30] tail-call to lam_adapt_reset (1356c0), init path 12c7c0 */

void lam_adapt_reset_alias2(void)

{
  lam_adapt_reset_2();
  return;
}



//////// lam_adapt_run @ 135d16  size 624
// callers: 13932a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [med/b30] lambda/mixture adaptation monitor state machine (state e1c0); learns add/mul trims from
   e080/e081 vs cal, reports DTC 0x24 when a cell flag stays 0 */

void lam_adapt_run(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  short sVar5;
  ushort uVar6;
  undefined2 uVar7;
  undefined1 uVar8;
  ushort unaff_r9;
  
  sVar5 = lam_adapt_state;
  if (sVar5 == 0) {
    lam_adapt_state = 0x10;
  }
  else if (sVar5 == 0x10) {
    lam_adapt_enable_cond();
    uVar1 = DAT_00fd34;
    if (((uVar1 & 0x80) != 0) && (uVar1 = DAT_00fd72, (uVar1 & 1) != 0)) {
      lam_adapt_state = 0x40;
      lam_adapt_cond_timer0 = lam_adapt_timer_init;
      lam_adapt_cond_timer1 = lam_adapt_cell_init1;
      lam_adapt_cond_timer2 = lam_adapt_cell_init2;
      lam_adapt_eval_timer = lam_adapt_timer_init;
    }
  }
  else if (sVar5 == 0x40) {
    lam_adapt_enable_cond();
    uVar1 = DAT_00fd34;
    if (((uVar1 & 0x80) == 0) || (uVar1 = DAT_00fd72, (uVar1 & 1) == 0)) {
      lam_adapt_state = 0x10;
    }
  }
  else {
    lam_adapt_state = 0;
  }
  sVar5 = lam_adapt_state;
  if (sVar5 == 0) {
    lam_adapt_reset_2();
    return;
  }
  if (sVar5 == 0x10) {
    uVar1 = sys_mode_fd1e;
    if (((uVar1 & 2) == 0) || (uVar1 = fuel_cut_flags, (uVar1 & 0x8000) != 0)) {
      uVar8 = lam_adapt_add_nv;
      lam_adapt_add_work = uVar8;
      uVar8 = lam_adapt_mul_nv;
      lam_adapt_mul_work = uVar8;
      return;
    }
    return;
  }
  if (sVar5 != 0x40) {
    return;
  }
  bVar3 = lam_adapt_add_fast;
  if (((((bVar3 <= lam_adapt_in_add_lo) || (lam_adapt_in_add_hi <= bVar3)) ||
       (bVar3 = lam_adapt_mul_fast, bVar3 <= lam_adapt_in_mul_lo)) || (lam_adapt_in_mul_hi <= bVar3)
      ) || ((uVar1 = lam_factor_mean, _lam_adapt_mean_lo <= uVar1 && (uVar1 <= _lam_adapt_mean_hi)))
     ) {
    lam_adapt_cond_timer0 = lam_adapt_timer_init;
  }
  bVar4 = lam_adapt_add_work;
  bVar3 = lam_adapt_add_fast;
  if ((short)(ushort)lam_adapt_add_delta0 <= (short)((ushort)bVar4 - (ushort)bVar3)) {
    bVar3 = lam_adapt_mul_fast;
    bVar4 = lam_adapt_mul_work;
    if (((short)(ushort)lam_adapt_mul_delta0 <= (short)((ushort)bVar3 - (ushort)bVar4)) &&
       (uVar1 = lam_factor_mean, uVar1 < uRam10af1c)) goto LAB_135e62;
  }
  bVar3 = lam_adapt_add_fast;
  bVar4 = lam_adapt_add_work;
  if ((short)(ushort)lam_adapt_add_delta1 <= (short)((ushort)bVar3 - (ushort)bVar4)) {
    bVar4 = lam_adapt_mul_work;
    bVar3 = lam_adapt_mul_fast;
    if (((short)(ushort)bRam1098ce <= (short)((ushort)bVar4 - (ushort)bVar3)) &&
       (uVar1 = lam_factor_mean, _DAT_10af1e < uVar1)) goto LAB_135e62;
  }
  lam_adapt_cond_timer1 = lam_adapt_cell_init1;
LAB_135e62:
  cVar2 = lam_adapt_add_fast;
  if ((((cVar2 != lam_adapt_add_fast_lo) || (uVar1 = lam_factor_mean, uRam10af20 <= uVar1)) &&
      ((cVar2 = lam_adapt_mul_fast, cVar2 != lam_adapt_mul_fast_lo ||
       (uVar1 = lam_factor_mean, uRam10af24 <= uVar1)))) &&
     (((cVar2 = lam_adapt_add_fast, cVar2 != lam_adapt_add_fast_hi ||
       (uVar1 = lam_factor_mean, uVar1 <= uRam10af22)) &&
      ((cVar2 = lam_adapt_mul_fast, cVar2 != lam_adapt_mul_fast_hi ||
       (uVar1 = lam_factor_mean, uVar1 <= uRam10af26)))))) {
    lam_adapt_cond_timer2 = lam_adapt_cell_init2;
  }
  cVar2 = lam_adapt_cond_timer0;
  if (((cVar2 == '\0') || (cVar2 = lam_adapt_cond_timer1, cVar2 == '\0')) ||
     (cVar2 = lam_adapt_cond_timer2, cVar2 == '\0')) {
    uVar1 = DAT_00fd74;
    DAT_00fd74 = uVar1 | 0x100;
    uVar1 = DAT_00fd3c;
    DAT_00fd3c = uVar1 | 2;
    dtc_report_fault(1,0x24,0);
  }
  cVar2 = lam_adapt_eval_timer;
  if (cVar2 == '\0') {
    uVar1 = DAT_00fd3c;
    DAT_00fd3c = uVar1 | 2;
  }
  uVar1 = dtc_ff_control_word;
  if ((((uVar1 & 0x20) == 0) && (uVar1 = DAT_00fd3c, (uVar1 & 4) == 0)) &&
     (uVar1 = DAT_00fd3c, (uVar1 & 2) != 0)) {
    uVar1 = DAT_00fd74;
    if ((uVar1 & 0x100) == 0) {
      uVar1 = dtc_ff_control_word;
      dtc_ff_control_word = uVar1 | 0x20;
    }
    else {
      bVar3 = diag_rdy_failcnt_fuelsys;
      if ((ushort)bVar3 + (ushort)bRam1098af < 0xff) {
        diag_rdy_failcnt_fuelsys = (char)((ushort)bVar3 + (ushort)bRam1098af);
      }
      else {
        uVar1 = dtc_ff_control_word;
        dtc_ff_control_word = uVar1 | 0x20;
        diag_rdy_failcnt_fuelsys = 0xff;
      }
    }
  }
  uVar1 = DAT_00fd3c;
  uVar6 = DAT_00fd3c;
  DAT_00fd3c = uVar6 & 0xfffb | ((uVar1 & 2) >> 1) << 2;
  uVar1 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  if (((((unaff_r9 & 1) != 1) && (uVar6 = lam_factor_mean, _lam_adapt_mean_lo <= uVar6)) &&
      (uVar6 <= _lam_adapt_mean_hi)) || ((uVar1 != 0 && (uVar6 = DAT_00fd3c, (uVar6 & 8) == 0)))) {
    uVar7 = lam_factor_mean;
    diag_m06_fuelsys_value = uVar7;
    diag_m06_fuelsys_min = _lam_adapt_mean_lo;
    diag_m06_fuelsys_max = _lam_adapt_mean_hi;
  }
  uVar7 = DAT_00fd3c;
  uVar6 = DAT_00fd3c;
  DAT_00fd3c = uVar6 & 0xfff7 | uVar1 << 3;
  return;
}



//////// lam_adapt_reset_2 @ 135f86  size 30
// callers: 135d16 135d0a 135d10

/* [med/e3_g] [b30/e3] Resets the fuel-system monitor: clears FD74.8 and FD72.0, reloads E1EC/E1ED
   from `lam_adapt_add_nv` 0xE7E0 / `lam_adapt_mul_nv` 0xE7E1, state E1EE = 0, clears FD3C.1 and
   FD3C.2 */

void lam_adapt_reset_2(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd74;
  DAT_00fd74 = uVar2 & 0xfeff;
  uVar2 = DAT_00fd72;
  DAT_00fd72 = uVar2 & 0xfffe;
  uVar1 = lam_adapt_add_nv;
  lam_adapt_add_work = uVar1;
  uVar1 = lam_adapt_mul_nv;
  lam_adapt_mul_work = uVar1;
  lam_adapt_state = 0;
  uVar2 = DAT_00fd3c;
  DAT_00fd3c = uVar2 & 0xfffd;
  uVar2 = DAT_00fd3c;
  DAT_00fd3c = uVar2 & 0xfffb;
  return;
}



//////// lam_adapt_enable_cond @ 135fa4  size 50
// callers: 135d16

/* [med/b30] evaluates lambda-adapt enable conditions -> FD76.0 (immo/fault-word gated, e462==0) */

short lam_adapt_enable_cond(void)

{
  ushort uVar1;
  short in_r4;
  
  uVar1 = DAT_00fd74;
  if (((((((uVar1 & 0x100) == 0) && (uVar1 = immo_status_word, (uVar1 & 0x80) != 0)) &&
        (uVar1 = DAT_00fd3c, (uVar1 & 0x1000) == 0)) &&
       ((uVar1 = DAT_00fd14, (uVar1 & 8) == 0 && (uVar1 = DAT_00fd14, (uVar1 & 0x40) == 0)))) &&
      ((uVar1 = DAT_00fd40, (uVar1 & 0x1000) == 0 &&
       ((uVar1 = diag_status_word2, (uVar1 & 0x20) == 0 &&
        (uVar1 = diag_status_word2, (uVar1 & 4) == 0)))))) &&
     ((uVar1 = diag_monitor_enable_flags, (uVar1 & 1) != 0 && (in_r4 = dtc_debounce_5, in_r4 == 0)))
     ) {
    uVar1 = DAT_00fd72;
    DAT_00fd72 = uVar1 | 1;
    return 0;
  }
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xfffe;
  return in_r4;
}



//////// diag_clr_fdd4_b6_on_event @ 135fd6  size 36
// callers: 12c6ca 138cbe

/* [med/b30] on engine event code 0/2/3/5 clears FDD4.6 and monitor vars e6bc/e6bb/e70a */

void diag_clr_fdd4_b6_on_event(short param_1)

{
  ushort uVar1;
  
  if ((((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) || (param_1 == 2)) {
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xffbf;
    diag_rdy_failcnt_o2 = 0;
    diag_m06_o2_period_limit = 0;
    diag_m06_o2_period = 0;
    diag_mon_c_load_at_end = 0;
  }
  return;
}



//////// diag_mon_c_reset_alias1 @ 135ffa  size 6
// callers: 12c5e8

/* [high/b30] tail-call to diag_mon_c_reset (135948), init path 12c9d6 */

void diag_mon_c_reset_alias1(void)

{
  diag_mon_c_reset();
  return;
}



//////// diag_mon_c_reset_alias2 @ 136000  size 6
// callers: 12c3ca

/* [high/b30] tail-call to diag_mon_c_reset (135948), init path 12c7c0 */

void diag_mon_c_reset_alias2(void)

{
  diag_mon_c_reset();
  return;
}



//////// diag_mon_c_run @ 136006  size 592
// callers: 13932a

/* [med/b30] monitor-C state machine (state e1cc), cruise-window based accumulation + DTC report, 8
   ms task 138802 */

void diag_mon_c_run(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  byte bVar9;
  char cVar10;
  undefined1 uVar11;
  byte bVar12;
  
  sVar5 = diag_mon_c_state;
  if (sVar5 == 0) {
    diag_mon_c_state = 0x10;
  }
  else if (sVar5 == 0x10) {
    diag_mon_c_enable_cond();
    uVar7 = DAT_00fd34;
    if (((uVar7 & 8) != 0) && (uVar7 = DAT_00fd72, (uVar7 & 0x80) != 0)) {
      diag_mon_c_state = 0x20;
      diag_mon_c_timer = 0;
      diag_mon_c_period = 0;
      diag_mon_c_accum = 0;
      uVar7 = DAT_00fd3c;
      DAT_00fd3c = uVar7 & 0xff7f;
      diag_mon_c_sample_count = 0;
      diag_mon_c_ctr0 = 0;
      diag_m06_val_a = 0;
      uVar7 = DAT_00fd3c;
      DAT_00fd3c = uVar7 & 0xfeff;
      diag_mon_c_ctr1 = 0;
      uVar7 = DAT_00fd3c;
      DAT_00fd3c = uVar7 & 0xffbf;
      uVar7 = DAT_00fd3c;
      DAT_00fd3c = uVar7 & 0xfdff;
      uVar7 = diag_monitor_enable_flags;
      if ((uVar7 & 8) == 0) {
        uVar11 = diag_mon_c_opt0_a;
      }
      else {
        uVar11 = diag_mon_c_opt0_b;
      }
      diag_mon_c_opt0 = uVar11;
      uVar7 = diag_monitor_enable_flags;
      if ((uVar7 & 8) == 0) {
        uVar11 = diag_mon_c_opt1_a;
      }
      else {
        uVar11 = diag_mon_c_opt1_b;
      }
      diag_mon_c_opt1 = uVar11;
      uVar11 = diag_mon_c_activation_count;
      uVar11 = lib_add_u8_sat(uVar11,1);
      diag_mon_c_activation_count = uVar11;
    }
  }
  else if (sVar5 == 0x20) {
    diag_mon_c_enable_cond();
    uVar7 = DAT_00fd72;
    if (((uVar7 & 0x80) == 0) || (uVar7 = DAT_00fd34, (uVar7 & 8) == 0)) {
      diag_mon_c_state = 0x10;
    }
    else {
      cVar10 = diag_mon_c_opt1;
      if (cVar10 == '\0') {
        uVar11 = diag_model_load;
        diag_mon_c_latch = uVar11;
        diag_mon_c_state = 0x30;
        uVar7 = DAT_00fd3c;
        DAT_00fd3c = uVar7 | 0x20;
      }
    }
  }
  else if (sVar5 == 0x30) {
    diag_mon_c_enable_cond();
    uVar7 = diag_monitor_enable_flags;
    if ((uVar7 & 8) == 0) {
      bVar12 = DAT_109908;
    }
    else {
      bVar12 = DAT_109909;
    }
    uVar7 = DAT_00fd72;
    if (((uVar7 & 0x80) != 0) && (uVar7 = DAT_00fd34, (uVar7 & 8) != 0)) {
      uVar11 = diag_model_load;
      uVar4 = diag_mon_c_latch;
      bVar9 = lib_absdiff_u8(uVar11,uVar4);
      if (bVar9 <= bVar12) {
        uVar7 = DAT_00fd3c;
        if ((uVar7 & 0x200) != 0) {
          diag_mon_c_state = 0x40;
          uVar7 = DAT_00fd3c;
          DAT_00fd3c = uVar7 & 0xffdf;
        }
        goto LAB_13615c;
      }
    }
    diag_mon_c_state = 0x10;
    uVar7 = DAT_00fd3c;
    DAT_00fd3c = uVar7 & 0xffdf;
  }
  else if (sVar5 == 0x40) {
    diag_mon_c_enable_cond();
    uVar7 = DAT_00fd3c;
    if ((uVar7 & 0x10) != 0) {
      uVar11 = diag_mon_c_period_limit;
      diag_m06_o2_period_limit = uVar11;
      uVar11 = diag_mon_c_period;
      diag_m06_o2_period = uVar11;
      uVar6 = diag_model_load_filt;
      diag_mon_c_load_at_end = uVar6;
      diag_mon_c_state = 0x50;
    }
  }
  else if (sVar5 != 0x50) {
    diag_mon_c_state = 0;
  }
LAB_13615c:
  sVar5 = diag_mon_c_state;
  if (sVar5 == 0) {
    diag_mon_c_reset();
    return;
  }
  if (sVar5 == 0x30) {
    diag_mon_c_accumulate();
    return;
  }
  if (sVar5 != 0x40) {
    return;
  }
  uVar11 = diag_mon_c_period;
  cVar10 = lib_interp1d_u8_equidistant(0x18d8,0x5dac,uVar11);
  diag_m06_val_min = cVar10 + -0x80;
  uVar11 = diag_mon_c_period;
  cVar10 = lib_interp1d_u8_equidistant(0x18e1,0x5dac,uVar11);
  diag_m06_val_max = cVar10 + -0x80;
  uVar7 = diag_model_load_filt;
  uVar8 = diag_model_load_filt;
  uVar11 = lib_add_u8_sat(uVar7 >> 8,uVar8 >> 8);
  diag_mon_c_load_idx = uVar11;
  uVar11 = lib_interp1d_u8_equidistant(0x18ea,0x5dad,uVar11);
  diag_mon_c_period_limit = uVar11;
  cVar10 = diag_m06_val_a;
  cVar1 = diag_m06_val_min;
  cVar2 = diag_m06_val_min;
  if (cVar10 == cVar2 || (char)(cVar10 - cVar2) < '\0' != SBORROW1(cVar10,cVar1)) {
    cVar1 = diag_m06_val_max;
    cVar2 = diag_m06_val_max;
    if ((char)(cVar10 - cVar2) < '\0' == SBORROW1(cVar10,cVar1)) {
      bVar12 = diag_mon_c_period;
      bVar9 = diag_mon_c_period_limit;
      bVar3 = diag_mon_c_period_limit;
      if (bVar12 == bVar3 || bVar12 < bVar9) {
        uVar7 = DAT_00fd74;
        DAT_00fd74 = uVar7 & 0x7fff;
        dtc_report_fault(0,0x1e,0);
        goto LAB_13620a;
      }
    }
  }
  uVar7 = DAT_00fd74;
  DAT_00fd74 = uVar7 | 0x8000;
  dtc_report_fault(1,0x1e,0);
LAB_13620a:
  uVar7 = DAT_00fd3c;
  DAT_00fd3c = uVar7 | 0x10;
  uVar7 = dtc_ff_control_word;
  if (((uVar7 & 0x40) == 0) && (uVar7 = DAT_00fd3c, (uVar7 & 0x800) == 0)) {
    uVar7 = DAT_00fd74;
    if ((uVar7 & 0x8000) == 0) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x40;
    }
    else {
      bVar12 = diag_rdy_failcnt_o2;
      if ((ushort)bVar12 + (ushort)DAT_10989d < 0xff) {
        diag_rdy_failcnt_o2 = (char)((ushort)bVar12 + (ushort)DAT_10989d);
      }
      else {
        uVar7 = dtc_ff_control_word;
        dtc_ff_control_word = uVar7 | 0x40;
        diag_rdy_failcnt_o2 = 0xff;
      }
    }
  }
  uVar7 = DAT_00fd3c;
  DAT_00fd3c = uVar7 | 0x800;
  return;
}



//////// diag_mon_c_reset @ 136256  size 54
// callers: 136000 136006 135ffa

/* [high/b30] clears monitor-C counters/state (e4ac,e4ae,e1c2..e1ca,e1cc) and its
   FD40/FD42/FD76/FD78 bits */

void diag_mon_c_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xff7f;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xfeff;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xffef;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xfdff;
  diag_mon_c_accum = 0;
  diag_mon_c_sample_count = 0;
  diag_mon_c_ctr0 = 0;
  diag_m06_val_a = 0;
  diag_m06_val_min = 0;
  diag_m06_val_max = 0;
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 & 0x7fff;
  diag_mon_c_state = 0;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xffdf;
  diag_mon_c_activation_count = 0;
  diag_mon_c_latch = 0;
  return;
}



//////// diag_mon_c_enable_cond @ 13628c  size 372
// callers: 136006

/* [med/b30] checks cruise window (vss/map/rpm32/coolant within cal band, with hysteresis) -> FD76.7
    */

void diag_mon_c_enable_cond(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte local_c;
  byte local_b;
  byte local_a;
  byte local_9;
  
  bVar8 = DAT_1098fe;
  bVar9 = DAT_1098fd;
  uVar4 = diag_monitor_enable_flags;
  if ((uVar4 & 8) == 0) {
    uVar3 = crank_rpm_x8;
    lib_axis_search_u16_x(0x2f28,uVar3);
    bVar5 = lib_interp1d_u8(0x190f);
    local_c = DAT_1098fb;
    local_b = DAT_1098fc;
    local_a = DAT_1098ff;
    local_9 = DAT_10990a;
    bVar10 = DAT_109901;
  }
  else {
    local_c = DAT_109902;
    local_b = DAT_109903;
    local_a = DAT_109900;
    local_9 = DAT_10990b;
    bVar9 = DAT_109906;
    bVar8 = DAT_109907;
    bVar10 = DAT_109905;
    bVar5 = DAT_109904;
  }
  diag_mon_c_precond();
  uVar4 = DAT_00fd72;
  if ((uVar4 & 0x80) == 0) {
    uVar4 = DAT_00fd3c;
    if ((uVar4 & 0x400) != 0) {
      bVar2 = vss_speed;
      bVar7 = vss_speed;
      if (((local_c == bVar7 || local_c < bVar2) && (bVar2 = vss_speed, bVar2 <= local_b)) &&
         (bVar2 = sens_map, bVar5 < bVar2)) {
        bVar5 = sens_map;
        bVar2 = sens_map;
        if ((bVar10 != bVar2 && bVar5 <= bVar10) && (bVar10 = eng_speed_rpm32, bVar9 < bVar10)) {
          bVar9 = eng_speed_rpm32;
          bVar10 = eng_speed_rpm32;
          if ((bVar8 != bVar10 && bVar9 <= bVar8) && (bVar9 = sens_coolant, local_a < bVar9)) {
            uVar1 = diag_model_load;
            uVar4 = diag_model_load_filt;
            bVar9 = lib_absdiff_u8(uVar1,uVar4 >> 8);
            if (bVar9 < local_9) {
              uVar4 = DAT_00fd72;
              DAT_00fd72 = uVar4 | 0x80;
            }
          }
        }
      }
    }
  }
  else {
    uVar4 = DAT_00fd3c;
    if ((uVar4 & 0x400) != 0) {
      bVar6 = lib_sub_u8_floor0(local_c,DAT_10990d);
      bVar2 = vss_speed;
      bVar7 = vss_speed;
      if (bVar6 == bVar7 || bVar6 < bVar2) {
        bVar7 = lib_add_u8_sat(local_b,DAT_10990d);
        bVar2 = vss_speed;
        if (bVar2 <= bVar7) {
          bVar7 = lib_sub_u8_floor0(bVar5,DAT_10990c);
          bVar5 = sens_map;
          bVar2 = sens_map;
          if ((bVar7 == bVar2 || bVar7 < bVar5) && (bVar5 = sens_map, bVar5 <= bVar10)) {
            bVar5 = lib_sub_u8_floor0(bVar9,DAT_10990e);
            bVar9 = eng_speed_rpm32;
            bVar10 = eng_speed_rpm32;
            if (bVar5 == bVar10 || bVar5 < bVar9) {
              bVar8 = lib_add_u8_sat(bVar8,DAT_10990e);
              bVar9 = eng_speed_rpm32;
              if (bVar9 <= bVar8) {
                bVar9 = sens_coolant;
                bVar8 = sens_coolant;
                if (local_a == bVar8 || local_a < bVar9) {
                  uVar1 = diag_model_load;
                  uVar4 = diag_model_load_filt;
                  bVar9 = lib_absdiff_u8(uVar1,uVar4 >> 8);
                  if (bVar9 <= local_9) {
                    return;
                  }
                }
              }
            }
          }
        }
      }
    }
    uVar4 = DAT_00fd72;
    DAT_00fd72 = uVar4 & 0xff7f;
  }
  return;
}



//////// diag_mon_c_accumulate @ 136400  size 250
// callers: 136006

/* [low/b30] accumulates sample/time counters e4ac/e4ae/e4b0, derives ratio e1c5, trips FD40.13/.14
    */

ushort diag_mon_c_accumulate(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  byte bVar8;
  
  uVar7 = DAT_00fd3c;
  if ((uVar7 & 0x80) == 0) {
    sVar3 = diag_mon_c_timer;
    if (sVar3 != -1) {
      diag_mon_c_timer = sVar3 + 1;
    }
    uVar7 = DAT_00fd2c;
    if ((uVar7 & 0x80) != 0) {
      uVar7 = diag_monitor_enable_flags;
      if ((uVar7 & 8) == 0) {
        bVar8 = diag_mon_c_count_limit_a;
      }
      else {
        bVar8 = diag_mon_c_count_limit_b;
      }
      bVar2 = diag_mon_c_ctr1;
      if (bVar8 < bVar2) {
        uVar7 = DAT_00fd3c;
        DAT_00fd3c = uVar7 | 0x40;
        uVar7 = DAT_00fd2c;
        if ((uVar7 & 0x100) == 0) {
          uVar6 = diag_mon_c_accum;
          uVar4 = diag_mon_c_timer;
          uVar6 = lib_add_u16_sat(uVar6,uVar4);
          diag_mon_c_accum = uVar6;
          sVar3 = diag_mon_c_sample_count;
          if (sVar3 != -1) {
            diag_mon_c_sample_count = sVar3 + 1;
          }
          uVar6 = diag_mon_c_accum;
          uVar4 = diag_mon_c_sample_count;
          uVar7 = lib_div_u32_u16_sat(uVar6,0,uVar4);
          uVar7 = uVar7 >> 1;
          if (0xff < uVar7) {
            uVar7 = 0xff;
          }
          diag_mon_c_period = (char)uVar7;
        }
        else {
          cVar1 = diag_mon_c_ctr0;
          if (cVar1 != -1) {
            diag_mon_c_ctr0 = cVar1 + '\x01';
          }
        }
      }
      else {
        uVar7 = DAT_00fd3c;
        DAT_00fd3c = uVar7 & 0xffbf;
        cVar1 = diag_mon_c_ctr1;
        if (cVar1 != -1) {
          diag_mon_c_ctr1 = cVar1 + '\x01';
        }
      }
      diag_mon_c_timer = 0;
    }
  }
  uVar7 = diag_monitor_enable_flags;
  if ((uVar7 & 8) == 0) {
    bVar8 = diag_mon_c_accum_limit_a;
  }
  else {
    bVar8 = diag_mon_c_accum_limit_b;
  }
  uVar7 = diag_mon_c_accum;
  if ((ushort)bVar8 * 0x100 < uVar7) {
    uVar7 = DAT_00fd3c;
    DAT_00fd3c = uVar7 | 0x80;
  }
  cVar1 = diag_mon_c_opt0;
  uVar7 = CONCAT11(bVar8,cVar1);
  if (cVar1 == '\0') {
    sVar3 = lam_rear_offset;
    if (sVar3 < 1) {
      sVar3 = lam_rear_offset;
      bVar8 = -(char)((ushort)-sVar3 >> 8);
      uVar7 = (ushort)bVar8;
      diag_m06_val_a = bVar8;
    }
    else {
      uVar7 = sVar3 >> 8;
      diag_m06_val_a = (char)((ushort)sVar3 >> 8);
    }
    uVar5 = DAT_00fd3c;
    DAT_00fd3c = uVar5 | 0x100;
  }
  uVar5 = DAT_00fd3c;
  if (((uVar5 & 0x100) != 0) && (uVar5 = DAT_00fd3c, (uVar5 & 0x80) != 0)) {
    uVar5 = DAT_00fd3c;
    DAT_00fd3c = uVar5 | 0x200;
  }
  return uVar7;
}



//////// diag_mon_c_precond @ 1364fa  size 48
// callers: 13628c

/* [med/b30] secondary precondition (FD3c/immo/e45a/activation-count) -> FD42.1 */

void diag_mon_c_precond(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = diag_status_word2;
  if (((((uVar3 & 0x10) == 0) && (cVar4 = diag_conditions_ok(), cVar4 != '\0')) &&
      (uVar3 = immo_status_word, (uVar3 & 0x20) != 0)) &&
     (((sVar2 = dtc_debounce_0, sVar2 == 0 &&
       (uVar3 = diag_monitor_enable_flags, (uVar3 & 0x80) != 0)) &&
      ((uVar3 = DAT_00fd3c, (uVar3 & 0x10) == 0 &&
       (bVar1 = diag_mon_c_activation_count, bVar1 <= diag_mon_c_activation_max)))))) {
    uVar3 = DAT_00fd3c;
    DAT_00fd3c = uVar3 | 0x400;
    return;
  }
  uVar3 = DAT_00fd3c;
  DAT_00fd3c = uVar3 & 0xfbff;
  return;
}



//////// diag_clr_fdd4_mon_d_on_event @ 13652a  size 44
// callers: 138cbe 12c6ca

/* [med/b30] on engine event code clears monitor-D readiness bits FDD4.7..11 (and e6bd) */

void diag_clr_fdd4_mon_d_on_event(short param_1)

{
  ushort uVar1;
  
  if ((((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) || (param_1 == 2)) {
    diag_misfire_fault_cnt = 0;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xff7f;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xfeff;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xfdff;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xfbff;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xf7ff;
    diag_rdy_failcnt_misfire_23 = 0;
    diag_rdy_failcnt_misfire_22 = 0;
    diag_m06_misfire_count = 0;
  }
  return;
}



//////// diag_mon_d_reset_alias1 @ 136556  size 10
// callers: 12c5e8

/* [high/b30] resets monitor-D: calls 1365a4 then 136492, init path 12c9d6 */

void diag_mon_d_reset_alias1(void)

{
  diag_mon_d_reset_history();
  diag_mon_d_reset();
  return;
}



//////// diag_mon_d_reset_alias2 @ 136560  size 10
// callers: 12c3ca

/* [high/b30] resets monitor-D: calls 1365a4 then 136492, init path 12c7c0 */

void diag_mon_d_reset_alias2(void)

{
  diag_mon_d_reset_history();
  diag_mon_d_reset();
  return;
}



//////// diag_mon_d_run @ 13656a  size 2046
// callers: 1391f8

/* [med/b30] misfire-type monitor state machine (state e1d0); derives rpm-derived index e1ce/e1cf,
   runs per-cylinder counters, reports via 13462e */

ushort diag_mon_d_run(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined1 uVar8;
  byte bVar9;
  byte bVar10;
  ushort uVar11;
  short sVar12;
  short sVar13;
  short sVar14;
  ushort uVar15;
  undefined2 uVar16;
  ushort uVar17;
  char cVar18;
  ushort uVar19;
  
  uVar16 = crank_rpm_hist1;
  uVar11 = lib_sub_u16_floor0(uVar16,600);
  sVar12 = uVar11 * 0x10;
  uVar11 = uVar11 >> 0xc;
  if (!(uVar11 == (sVar12 != -1) && sVar12 == -1 || uVar11 == 0 && sVar12 != -1)) {
    sVar12 = -1;
  }
  diag_mon_d_idx_hi = (char)((ushort)sVar12 >> 8);
  uVar16 = crank_rpm_hist1;
  uVar8 = lib_div_u16_q8(uVar16,0x2000,uVar11,sVar12);
  diag_mon_d_idx_q8 = uVar8;
  diag_mon_d_compute();
  diag_misfire_m06_count_reset();
  sVar13 = diag_mon_d_state;
  if (sVar13 == 0) {
    diag_mon_d_state = 0x10;
  }
  else if (sVar13 == 0x10) {
    diag_mon_d_enable_cond();
    uVar17 = DAT_00fd34;
    if (((uVar17 & 0x40) != 0) && (uVar17 = DAT_00fd72, (uVar17 & 2) != 0)) {
      diag_mon_d_enable_flag = diag_mon_d_start_delay;
      uVar17 = DAT_00fd14;
      uVar15 = DAT_00fd3e;
      DAT_00fd3e = uVar15 & 0xfffe | (uVar17 & 0x40) >> 6;
      diag_mon_d_state = 0x20;
    }
  }
  else if (sVar13 == 0x20) {
    diag_mon_d_enable_cond();
    uVar17 = DAT_00fd34;
    if (((uVar17 & 0x40) == 0) || (uVar17 = DAT_00fd72, (uVar17 & 2) == 0)) {
      diag_mon_d_state = 0x10;
    }
    else {
      cVar18 = diag_mon_d_enable_flag;
      if (cVar18 == '\0') {
        diag_mon_d_state = 0x40;
      }
    }
  }
  else if (sVar13 == 0x40) {
    diag_mon_d_enable_cond();
    uVar17 = DAT_00fd34;
    if (((uVar17 & 0x40) == 0) || (uVar17 = DAT_00fd72, (uVar17 & 2) == 0)) {
      diag_mon_d_state = 0x10;
      bVar9 = diag_mon_d_decrement;
      if (bVar9 != 0) {
        uVar17 = diag_mon_d_ctr_ba;
        uVar15 = diag_mon_d_ctr_ba;
        if (bVar9 == uVar15 || bVar9 < uVar17) {
          sVar13 = diag_mon_d_ctr_ba;
          bVar9 = diag_mon_d_decrement;
          sVar13 = sVar13 - (ushort)bVar9;
        }
        else {
          sVar13 = 0;
        }
        diag_mon_d_ctr_ba = sVar13;
        uVar17 = diag_mon_d_ctr_b8;
        if (uVar17 < 0x10) {
          sVar13 = 0;
        }
        else {
          sVar13 = diag_mon_d_ctr_b8;
          sVar13 = sVar13 + -0x10;
        }
        diag_mon_d_ctr_b8 = sVar13;
        diag_mon_d_decrement = 0;
        DAT_00e506 = 0;
        uVar17 = DAT_00fd40;
        DAT_00fd40 = uVar17 & 0xfffe;
        uVar17 = DAT_00fd3e;
        DAT_00fd3e = uVar17 & 0x7fff;
      }
    }
  }
  else {
    diag_mon_d_state = 0;
  }
  uVar17 = diag_mon_d_state;
  if (uVar17 == 0) {
    uVar11 = diag_mon_d_reset();
    return uVar11;
  }
  if (uVar17 == 0x10) {
    uVar11 = diag_monitor_enable_flags;
    if ((uVar11 & 2) == 0) {
      uVar11 = DAT_00fd3c;
      DAT_00fd3c = uVar11 & 0xefff;
    }
    else {
      uVar11 = DAT_00fd3c;
      DAT_00fd3c = uVar11 | 0x1000;
    }
    uVar11 = obd_iso_tx_enable & 4;
    if ((obd_iso_tx_enable & 4) == 0) {
      uVar11 = obd_iso_tx_enable & 8;
      if ((obd_iso_tx_enable & 8) != 0) {
        sVar12 = DAT_00e4e4;
        if (sVar12 != -1) {
          DAT_00e4e4 = sVar12 + 1;
        }
        sVar12 = diag_mon_d_ctr_b8;
        if (sVar12 == -1) {
          uVar11 = 0xffff;
        }
        else {
          uVar11 = sVar12 + 1;
          diag_mon_d_ctr_b8 = uVar11;
        }
      }
    }
    else {
      DAT_00e4e4 = 0;
      DAT_00e4e8 = 0;
      diag_mon_d_ctr_b8 = 0;
      diag_mon_d_ctr_ba = 0;
    }
    uVar17 = DAT_00fd14;
    if (((uVar17 & 0x40) != 0) && (uVar17 = DAT_00fd3e, (uVar17 & 1) == 0)) {
      uVar8 = diag_misfire_count_cyl1;
      bVar9 = diag_misfire_count_cyl4;
      uVar11 = (ushort)bVar9;
      diag_misfire_count_cyl1 = bVar9;
      diag_misfire_count_cyl4 = uVar8;
      uVar4 = diag_misfire_count_cyl3;
      uVar8 = diag_misfire_count_cyl2;
      diag_misfire_count_cyl3 = uVar8;
      diag_misfire_count_cyl2 = uVar4;
    }
    DAT_00e202 = 0;
    DAT_00e203 = 0;
    uVar17 = DAT_00fd3e;
    DAT_00fd3e = uVar17 & 0xfffd;
    uVar17 = DAT_00fd3e;
    DAT_00fd3e = uVar17 & 0xfffb;
    uVar17 = DAT_00fd3c;
    DAT_00fd3c = uVar17 & 0xdfff;
    uVar16 = DAT_00fd3e;
    uVar17 = DAT_00fd14;
    uVar15 = DAT_00fd3e;
    DAT_00fd3e = uVar15 & 0xfffe | (uVar17 & 0x40) >> 6;
    return uVar11;
  }
  if (uVar17 == 0x20) {
    cVar18 = diag_mon_d_enable_flag;
    if (cVar18 != '\0') {
      diag_mon_d_enable_flag = cVar18 + -1;
    }
    if ((obd_iso_tx_enable & 4) != 0) {
      return obd_iso_tx_enable & 0xff04;
    }
    if ((obd_iso_tx_enable & 8) == 0) {
      return obd_iso_tx_enable & 0xff08;
    }
    sVar12 = DAT_00e4e4;
    if (sVar12 != -1) {
      DAT_00e4e4 = sVar12 + 1;
    }
    sVar12 = diag_mon_d_ctr_b8;
    if (sVar12 == -1) {
      return 0xffff;
    }
    diag_mon_d_ctr_b8 = sVar12 + 1U;
    return sVar12 + 1U;
  }
  if (uVar17 != 0x40) {
    return uVar17;
  }
  uVar17 = DAT_00fd3e;
  DAT_00fd3e = uVar17 & 0xfffd;
  uVar17 = DAT_00fd3e;
  DAT_00fd3e = uVar17 & 0xfffb;
  uVar17 = DAT_00fd40;
  DAT_00fd40 = uVar17 & 0xfffe;
  uVar17 = DAT_00fd3e;
  DAT_00fd3e = uVar17 & 0x7fff;
  uVar8 = sens_coolant;
  lib_axis_search_u8_x(0x5db9,uVar8);
  bVar9 = lib_interp1d_u8(0x1936);
  lib_axis_save_x();
  uVar8 = map_div4_2;
  lib_axis_search_u8_y(0x5dc5,uVar8);
  bVar10 = lib_interp2d_u8(0x1941);
  uVar8 = diag_mon_d_idx_q8;
  uVar4 = map_div4_2;
  uVar8 = lib_interp2d_u8_equidistant(0x19f5,0x5db7,uVar8,uVar4);
  uVar15 = diag_mon_d_hist1;
  uVar6 = diag_mon_d_hist3;
  sVar13 = ((short)uVar15 >> 0xf) + ((short)uVar6 >> 0xf) + (ushort)CARRY2(uVar15,uVar6);
  uVar17 = diag_mon_d_hist0;
  uVar19 = diag_mon_d_hist2;
  sVar1 = ((short)uVar17 >> 0xf) + ((short)uVar19 >> 0xf) + (ushort)CARRY2(uVar17,uVar19);
  cVar18 = ign_adv_delta_hist;
  if (cVar18 < '\0') {
    cVar18 = ign_adv_delta_hist;
    sVar14 = -(short)cVar18;
  }
  else {
    cVar18 = ign_adv_delta_hist;
    sVar14 = (short)cVar18;
  }
  if (sVar14 <= (short)(ushort)bVar9) {
    cVar18 = DAT_00e11b;
    if (cVar18 < '\0') {
      cVar18 = DAT_00e11b;
      sVar14 = -(short)cVar18;
    }
    else {
      cVar18 = DAT_00e11b;
      sVar14 = (short)cVar18;
    }
    if (sVar14 <= (short)(ushort)bVar10) {
      uVar7 = diag_mon_d_hist0;
      uVar3 = crank_accel_a;
      uVar2 = uVar7 - uVar3;
      uVar3 = (((short)uVar7 >> 0xf) - ((short)uVar3 >> 0xf)) - (ushort)(uVar7 < uVar3);
      uVar7 = diag_mon_d_threshold;
      uVar7 = (ushort)((uint)uVar7 * (uint)DAT_109a26 >> 8);
      if ((uVar3 != uVar2 < uVar7 || uVar2 != uVar7) &&
          (short)(ushort)(uVar2 < uVar7) <= (short)uVar3) {
        uVar2 = DAT_00fd3e;
        DAT_00fd3e = uVar2 | 2;
      }
      uVar2 = crank_rpm_hist1;
      if (uVar2 < DAT_10af42) {
        uVar7 = diag_mon_d_hist2;
        uVar3 = diag_mon_d_hist0;
        uVar2 = uVar7 - uVar3;
        uVar3 = (((short)uVar7 >> 0xf) - ((short)uVar3 >> 0xf)) - (ushort)(uVar7 < uVar3);
        uVar7 = diag_mon_d_threshold;
        uVar7 = (ushort)((uint)uVar7 * (uint)DAT_109a27 >> 8);
        if (((uVar3 != uVar2 < uVar7 || uVar2 != uVar7) &&
             (short)(ushort)(uVar2 < uVar7) <= (short)uVar3) ||
           (uVar15 = uVar15 + uVar6 >> 1 | sVar13 * -0x8000,
           uVar19 = uVar17 + uVar19 >> 1 | sVar1 * -0x8000, uVar17 = uVar15 - uVar19,
           uVar15 = ((sVar13 >> 1) - (sVar1 >> 1)) - (ushort)(uVar15 < uVar19),
           uVar19 = diag_mon_d_threshold, uVar19 = (ushort)((uint)uVar19 * (uint)DAT_109a28 >> 8),
           (uVar15 != uVar17 < uVar19 || uVar17 != uVar19) &&
           (short)(ushort)(uVar17 < uVar19) <= (short)uVar15)) {
          uVar17 = DAT_00fd3e;
          DAT_00fd3e = uVar17 | 4;
        }
      }
      uVar17 = DAT_00fd3e;
      if (((uVar17 & 2) == 0) && (uVar17 = DAT_00fd3e, (uVar17 & 4) == 0)) {
        uVar17 = DAT_00fd3c;
        DAT_00fd3c = uVar17 & 0xdfff;
      }
      else {
        uVar17 = DAT_00fd3c;
        DAT_00fd3c = uVar17 | 0x2000;
        uVar16 = DAT_00e4e8;
        uVar16 = lib_add_u16_sat(uVar16,uVar8);
        DAT_00e4e8 = uVar16;
        cVar18 = DAT_00e203;
        if (cVar18 != -1) {
          DAT_00e203 = cVar18 + '\x01';
        }
        uVar17 = diag_status_word2;
        if (((uVar17 & 0x20) == 0) && (uVar17 = diag_status_word2, (uVar17 & 0x40) == 0)) {
          sVar13 = diag_mon_d_ctr_ba;
          if (sVar13 == -1) {
            uVar17 = DAT_00fd3e;
            DAT_00fd3e = uVar17 | 0x8000;
          }
          else {
            diag_mon_d_ctr_ba = sVar13 + 1;
            uVar17 = DAT_00fd3e;
            DAT_00fd3e = uVar17 | 0x8000;
          }
        }
        else {
          uVar17 = DAT_00fd3e;
          DAT_00fd3e = uVar17 & 0x7fff;
        }
        sVar13 = DAT_00e4f0;
        if (sVar13 != -1) {
          DAT_00e4f0 = sVar13 + 1;
        }
      }
      sVar13 = DAT_00e4e4;
      if (sVar13 != -1) {
        DAT_00e4e4 = sVar13 + 1;
      }
      sVar13 = diag_mon_d_ctr_b8;
      if (sVar13 != -1) {
        diag_mon_d_ctr_b8 = sVar13 + 1;
        uVar17 = DAT_00fd40;
        DAT_00fd40 = uVar17 | 1;
      }
      sVar13 = DAT_00e4ee;
      if (sVar13 == -1) {
        uVar17 = DAT_00e4ee;
        DAT_00e4ee = uVar17 >> 1;
        uVar17 = DAT_00e4f0;
        DAT_00e4f0 = uVar17 >> 1;
      }
      else {
        DAT_00e4ee = sVar13 + 1;
      }
      uVar17 = crank_rpm_hist1;
      if (uVar17 < DAT_10af42) {
        sVar13 = DAT_00e4e6;
        if (sVar13 != -1) {
          DAT_00e4e6 = sVar13 + 1;
        }
      }
      else {
        DAT_00e4e6 = 0;
      }
      cVar18 = DAT_00e202;
      if ((cVar18 != '\0') && (cVar18 != -1)) {
        DAT_00e202 = cVar18 + '\x01';
      }
      goto LAB_136a70;
    }
  }
  uVar17 = DAT_00fd3c;
  DAT_00fd3c = uVar17 & 0xdfff;
  if ((diag_obd_feature_word & 2) != 0) {
    sVar13 = DAT_00e4e4;
    if (sVar13 != -1) {
      DAT_00e4e4 = sVar13 + 1;
    }
    sVar13 = diag_mon_d_ctr_b8;
    if (sVar13 != -1) {
      diag_mon_d_ctr_b8 = sVar13 + 1;
      uVar17 = DAT_00fd40;
      DAT_00fd40 = uVar17 | 1;
    }
    sVar13 = DAT_00e4ee;
    if (sVar13 == -1) {
      uVar17 = DAT_00e4ee;
      DAT_00e4ee = uVar17 >> 1;
      uVar17 = DAT_00e4f0;
      DAT_00e4f0 = uVar17 >> 1;
    }
    else {
      DAT_00e4ee = sVar13 + 1;
    }
    uVar17 = crank_rpm_hist1;
    if (uVar17 < DAT_10af42) {
      sVar13 = DAT_00e4e6;
      if (sVar13 != -1) {
        DAT_00e4e6 = sVar13 + 1;
      }
    }
    else {
      DAT_00e4e6 = 0;
    }
    cVar18 = DAT_00e202;
    if ((cVar18 != '\0') && (cVar18 != -1)) {
      DAT_00e202 = cVar18 + '\x01';
    }
  }
LAB_136a70:
  uVar17 = DAT_00fd40;
  if ((uVar17 & 1) != 0) {
    uVar17 = DAT_00fd3e;
    if ((uVar17 & 0x8000) == 0) {
      sVar13 = DAT_00e506;
      DAT_00e506 = sVar13 << 1;
    }
    else {
      sVar13 = DAT_00e506;
      DAT_00e506 = sVar13 * 2 + 1;
    }
    uVar17 = DAT_00e506;
    cVar18 = '\0';
    for (; uVar17 != 0; uVar17 = uVar17 >> 1) {
      if ((uVar17 & 1) != 0) {
        cVar18 = cVar18 + '\x01';
      }
    }
    diag_mon_d_decrement = cVar18;
  }
  uVar17 = DAT_00fd3c;
  if ((uVar17 & 0x2000) != 0) {
    cVar18 = ign_cyl_idx;
    if (cVar18 == '\0') {
      cVar18 = diag_misfire_count_cyl4;
      if (cVar18 == -1) {
        bVar9 = diag_misfire_count_cyl4;
        diag_misfire_count_cyl4 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl1;
        diag_misfire_count_cyl1 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl2;
        diag_misfire_count_cyl2 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl3;
        diag_misfire_count_cyl3 = bVar9 >> 1;
      }
      else {
        diag_misfire_count_cyl4 = cVar18 + '\x01';
      }
    }
    cVar18 = ign_cyl_idx;
    if (cVar18 == '\x01') {
      cVar18 = diag_misfire_count_cyl2;
      if (cVar18 == -1) {
        bVar9 = diag_misfire_count_cyl2;
        diag_misfire_count_cyl2 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl1;
        diag_misfire_count_cyl1 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl3;
        diag_misfire_count_cyl3 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl4;
        diag_misfire_count_cyl4 = bVar9 >> 1;
      }
      else {
        diag_misfire_count_cyl2 = cVar18 + '\x01';
      }
    }
    cVar18 = ign_cyl_idx;
    if (cVar18 == '\x02') {
      cVar18 = diag_misfire_count_cyl1;
      if (cVar18 == -1) {
        bVar9 = diag_misfire_count_cyl1;
        diag_misfire_count_cyl1 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl2;
        diag_misfire_count_cyl2 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl3;
        diag_misfire_count_cyl3 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl4;
        diag_misfire_count_cyl4 = bVar9 >> 1;
      }
      else {
        diag_misfire_count_cyl1 = cVar18 + '\x01';
      }
    }
    cVar18 = ign_cyl_idx;
    if (cVar18 == '\x03') {
      cVar18 = diag_misfire_count_cyl3;
      if (cVar18 == -1) {
        bVar9 = diag_misfire_count_cyl3;
        diag_misfire_count_cyl3 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl1;
        diag_misfire_count_cyl1 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl2;
        diag_misfire_count_cyl2 = bVar9 >> 1;
        bVar9 = diag_misfire_count_cyl4;
        diag_misfire_count_cyl4 = bVar9 >> 1;
      }
      else {
        diag_misfire_count_cyl3 = cVar18 + '\x01';
      }
    }
  }
  uVar17 = DAT_00fd3c;
  if (((uVar17 & 0x2000) != 0) && (cVar18 = DAT_00e202, cVar18 == '\0')) {
    DAT_00e202 = 1;
  }
  uVar17 = DAT_00e4e4;
  if (diag_misfire_win_a_len <= uVar17) {
    uVar17 = DAT_00e4e8;
    if (uVar17 < diag_misfire_win_a_thr) {
      uVar17 = DAT_00e4e6;
      if (diag_misfire_win_a_len <= uVar17) {
        uVar17 = DAT_00fd74;
        DAT_00fd74 = uVar17 & 0xfdff;
        dtc_report_fault(0,0x23,0);
      }
    }
    else {
      diag_misfire_percyl_ratio();
      uVar17 = DAT_00fd74;
      DAT_00fd74 = uVar17 | 0x200;
      dtc_report_fault(1,0x23,0);
      uVar17 = diag_status_word2;
      if (((uVar17 & 0x20) != 0) && (cVar18 = diag_misfire_fault_cnt, cVar18 != -1)) {
        diag_misfire_fault_cnt = cVar18 + '\x01';
      }
    }
    DAT_00e4e4 = 0;
    DAT_00e4e6 = 0;
    DAT_00e4e8 = 0;
  }
  uVar17 = diag_mon_d_ctr_b8;
  if (diag_misfire_win_b_len <= uVar17) {
    uVar17 = diag_mon_d_ctr_ba;
    if (uVar17 < diag_misfire_win_b_thr) {
      DAT_00e201 = 0;
    }
    else {
      cVar18 = DAT_00e201;
      if (cVar18 != -1) {
        DAT_00e201 = cVar18 + '\x01';
      }
      bVar9 = DAT_00e201;
      if (diag_misfire_win_b_repeat <= bVar9) {
        diag_misfire_percyl_ratio();
        uVar17 = DAT_00fd74;
        DAT_00fd74 = uVar17 | 0x400;
        dtc_report_fault(1,0x22,0);
      }
    }
    uVar17 = DAT_00fd3c;
    DAT_00fd3c = uVar17 | 0x8000;
    uVar17 = dtc_ff_control_word;
    if (((uVar17 & 0x800) == 0) && (uVar17 = DAT_00fd40, (uVar17 & 2) == 0)) {
      uVar17 = DAT_00fd74;
      if (((uVar17 & 0x200) == 0) && (uVar17 = DAT_00fd74, (uVar17 & 0x400) == 0)) {
        uVar17 = dtc_ff_control_word;
        dtc_ff_control_word = uVar17 | 0x800;
      }
      else {
        uVar17 = DAT_00fd74;
        if ((uVar17 & 0x200) != 0) {
          bVar9 = diag_rdy_failcnt_misfire_23;
          if ((ushort)bVar9 + (ushort)DAT_1098ac < 0xff) {
            diag_rdy_failcnt_misfire_23 = (char)((ushort)bVar9 + (ushort)DAT_1098ac);
          }
          else {
            uVar17 = dtc_ff_control_word;
            dtc_ff_control_word = uVar17 | 0x800;
            diag_rdy_failcnt_misfire_23 = 0xff;
          }
        }
        uVar17 = DAT_00fd74;
        if ((uVar17 & 0x400) != 0) {
          bVar9 = diag_rdy_failcnt_misfire_22;
          if ((ushort)bVar9 + (ushort)DAT_1098a9 < 0xff) {
            diag_rdy_failcnt_misfire_22 = (char)((ushort)bVar9 + (ushort)DAT_1098a9);
          }
          else {
            uVar17 = dtc_ff_control_word;
            dtc_ff_control_word = uVar17 | 0x800;
            diag_rdy_failcnt_misfire_22 = 0xff;
          }
        }
      }
    }
    uVar17 = DAT_00fd40;
    DAT_00fd40 = uVar17 | 2;
    diag_mon_d_ctr_b8 = 0;
    diag_mon_d_ctr_ba = 0;
    diag_mon_d_decrement = 0;
    DAT_00e506 = 0;
    uVar17 = DAT_00fd40;
    DAT_00fd40 = uVar17 & 0xfffe;
    uVar17 = DAT_00fd3e;
    DAT_00fd3e = uVar17 & 0x7fff;
  }
  uVar17 = DAT_00fd3c;
  DAT_00fd3c = uVar17 & 0xbfff;
  bVar9 = DAT_00e202;
  if (DAT_109a24 <= bVar9) {
    bVar9 = DAT_00e203;
    if (DAT_109a25 <= bVar9) {
      uVar17 = DAT_00fd3c;
      DAT_00fd3c = uVar17 | 0x4000;
      DAT_00e068 = DAT_109a22;
    }
    DAT_00e202 = 0;
    DAT_00e203 = 0;
  }
  uVar17 = DAT_00fd3c;
  if ((uVar17 & 0x2000) != 0) {
    sVar13 = diag_m06_misfire_count;
    if (sVar13 == -1) {
      diag_m06_misfire_count = 0xffff;
    }
    else {
      sVar13 = diag_m06_misfire_count;
      diag_m06_misfire_count = sVar13 + 1;
    }
  }
  uVar5 = DAT_00e4f0;
  uVar16 = DAT_00e4ee;
  uVar17 = lib_div_u16_q8(uVar5,uVar16,uVar11,sVar12);
  DAT_00e209 = (char)uVar17;
  uVar11 = DAT_00fd74;
  if (((uVar11 & 0x200) == 0) && (uVar11 = DAT_00fd3c, (uVar11 & 0x4000) == 0)) {
    bVar9 = DAT_00e068;
    uVar17 = (ushort)bVar9;
    if (bVar9 == 0) {
      uVar11 = DAT_00fd3c;
      DAT_00fd3c = uVar11 & 0xefff;
    }
  }
  else {
    uVar11 = DAT_00fd3c;
    DAT_00fd3c = uVar11 | 0x1000;
  }
  return uVar17;
}



//////// diag_copy_fdd4_fdd2_to_fd76 @ 136d68  size 22
// callers: 1394fc

/* [med/b30] mirrors readiness bits from FDD4(.11/.6/.5/.0) and FDD2.14 into FD76 bits */

void diag_copy_fdd4_fdd2_to_fd76(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd72;
  uVar3 = dtc_ff_control_word;
  uVar2 = DAT_00fd72;
  DAT_00fd72 = uVar2 & 0xf7ff | uVar3 & 0x800;
  uVar1 = DAT_00fd72;
  uVar3 = dtc_ff_control_word;
  uVar2 = DAT_00fd72;
  DAT_00fd72 = uVar2 & 0x7fff | ((uVar3 & 0x40) >> 6) << 0xf;
  uVar1 = DAT_00fd72;
  uVar3 = dtc_ff_control_word;
  uVar2 = DAT_00fd72;
  DAT_00fd72 = uVar2 & 0xfbff | ((uVar3 & 0x20) >> 5) << 10;
  uVar1 = DAT_00fd72;
  uVar3 = dtc_ff_control_word;
  uVar2 = DAT_00fd72;
  DAT_00fd72 = uVar2 & 0xfdff | (uVar3 & 1) << 9;
  uVar1 = DAT_00fd72;
  uVar3 = ff_capture_flags;
  uVar2 = DAT_00fd72;
  DAT_00fd72 = uVar2 & 0xdfff | ((uVar3 & 0x4000) >> 0xe) << 0xd;
  return;
}



//////// diag_mon_d_enable_cond @ 136d7e  size 188
// callers: 13656a

/* [med/b30] evaluates monitor-D enable (coolant/rpm-window/knock/fault gated) -> FD76.1 */

ushort diag_mon_d_enable_cond(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  ushort uVar6;
  byte bVar7;
  
  uVar5 = sens_coolant;
  uVar4 = lib_interp1d_u8_equidistant(0x191c,0x5dac,uVar5);
  uVar5 = diag_mon_d_idx_hi;
  uVar5 = lib_interp1d_u8_equidistant(0x1925,0x5dad,uVar5);
  uVar6 = lib_add_u8_sat(uVar5,uVar4);
  bVar7 = (byte)uVar6;
  uVar1 = DAT_00fd1e;
  if ((uVar1 & 0x20) != 0) {
    uVar6 = lib_add_u8_sat(uVar6 & 0xff,DAT_109919);
    bVar7 = (byte)uVar6;
  }
  uVar1 = diag_monitor_enable_flags;
  if (((((uVar1 & 2) != 0) && (uVar6 = dtc_debounce_4, uVar6 == 0)) &&
      (uVar1 = crank_rpm_word, diag_mon_d_rpm_min <= uVar1)) &&
     ((uVar1 <= diag_mon_d_rpm_max && (bVar3 = map_div4_2, bVar7 < bVar3)))) {
    bVar7 = sens_coolant;
    uVar6 = (ushort)bVar7;
    if ((((DAT_10991b < bVar7) || (uVar1 = diag_monitor_enable_flags, (uVar1 & 8) != 0)) &&
        (((uVar1 = eng_throttle_flags, (uVar1 & 0x80) != 0 &&
          (uVar1 = DAT_00fd4c, (uVar1 & 0x40) == 0)) && (uVar1 = DAT_00fd3e, (uVar1 & 0x100) == 0)))
        ) && (uVar1 = DAT_00fd16, (uVar1 & 0x200) == 0)) {
      bVar7 = crank_accel_adapt_ab_learned;
      uVar6 = (ushort)bVar7;
      if (((((bVar7 != 0) && (cVar2 = crank_accel_adapt_c_learned, cVar2 != '\0')) &&
           (uVar1 = DAT_00fd14, (uVar1 & 8) == 0)) &&
          ((uVar1 = DAT_00fd14, (uVar1 & 0x40) == 0 && (uVar1 = DAT_00fd40, (uVar1 & 0x1000) == 0)))
          ) && ((((uVar1 = fuel_cut_flags, (uVar1 & 4) == 0 &&
                  ((uVar1 = diag_status_word2, (uVar1 & 0x80) == 0 &&
                   (uVar1 = DAT_00fd4c, (uVar1 & 0x100) == 0)))) &&
                 (uVar1 = DAT_00fd1e, (uVar1 & 0x200) == 0)) &&
                (((uVar1 = DAT_00fd1e, (uVar1 & 0x1000) == 0 &&
                  (uVar1 = DAT_00fd1e, (uVar1 & 0x2000) == 0)) &&
                 (uVar1 = DAT_00fd4a, (uVar1 & 0x1000) == 0)))))) {
        uVar1 = DAT_00fd72;
        DAT_00fd72 = uVar1 | 2;
        return uVar6;
      }
    }
  }
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xfffd;
  return uVar6;
}



//////// diag_mon_d_reset @ 136e3a  size 136
// callers: 136560 136556 13656a

/* [med/b30] clears monitor-D state/counters (e1d0,e4b2..e4d4,e1d2..e1db), reports/updates DTC 0x23,
   copies FDD4 option bits into FD74 */

void diag_mon_d_reset(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 | 0x1000;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xdfff;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xfffd;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xfffb;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 & 0xfdff;
  dtc_report_fault(0,0x23,0);
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0xbfff;
  DAT_00e068 = 0;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xfffe;
  diag_mon_d_enable_flag = 0;
  DAT_00e202 = 0;
  DAT_00e4e4 = 0;
  diag_mon_d_ctr_b8 = 0;
  DAT_00e4e6 = 0;
  DAT_00e4ee = 0;
  DAT_00e203 = 0;
  DAT_00e4e8 = 0;
  diag_mon_d_ctr_ba = 0;
  diag_mon_d_decrement = 0;
  DAT_00e506 = 0;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0x7fff;
  DAT_00e4f0 = 0;
  DAT_00e201 = 0;
  diag_misfire_count_cyl1 = 0;
  diag_misfire_count_cyl2 = 0;
  diag_misfire_count_cyl3 = 0;
  diag_misfire_count_cyl4 = 0;
  DAT_00e209 = 0;
  uVar2 = diag_monitor_enable_flags;
  uVar3 = dtc_ff_control_word;
  uVar1 = diag_monitor_enable_flags;
  diag_monitor_enable_flags = uVar1 & 0x7fff | ((uVar3 & 0x80) >> 7) << 0xf;
  uVar2 = diag_monitor_enable_flags;
  uVar3 = dtc_ff_control_word;
  uVar1 = diag_monitor_enable_flags;
  diag_monitor_enable_flags = uVar1 & 0xbfff | ((uVar3 & 0x100) >> 8) << 0xe;
  uVar2 = diag_monitor_enable_flags;
  uVar3 = dtc_ff_control_word;
  uVar1 = diag_monitor_enable_flags;
  diag_monitor_enable_flags = uVar1 & 0xdfff | ((uVar3 & 0x200) >> 9) << 0xd;
  uVar2 = diag_monitor_enable_flags;
  uVar3 = dtc_ff_control_word;
  uVar1 = diag_monitor_enable_flags;
  diag_monitor_enable_flags = uVar1 & 0xefff | ((uVar3 & 0x400) >> 10) << 0xc;
  diag_mon_d_state = 0;
  uVar1 = DAT_00fd3c;
  DAT_00fd3c = uVar1 & 0x7fff;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xfffd;
  return;
}



//////// diag_misfire_percyl_ratio @ 136ec2  size 140
// callers: 13656a

/* [med/b30] for 4 cylinders computes count/total ratio (e1d7..e1da) vs cal 109aea, sets per-cyl
   flags FDD4.7..10, mirrors to FD74.15..12 */

void diag_misfire_percyl_ratio(void)

{
  short sVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  byte bVar9;
  
  uVar7 = DAT_00fdf0;
  if (((uVar7 & 0x400) == 0) && (uVar7 = DAT_00fdf0, (uVar7 & 0x200) == 0)) {
    bVar9 = diag_misfire_count_cyl1;
    bVar3 = diag_misfire_count_cyl2;
    bVar4 = diag_misfire_count_cyl3;
    bVar5 = diag_misfire_count_cyl4;
    sVar1 = (ushort)bVar9 + (ushort)bVar3 + (ushort)bVar4 + (ushort)bVar5;
    uVar2 = diag_misfire_count_cyl1;
    bVar9 = lib_div_u16_q8(uVar2,sVar1);
    if (diag_misfire_ratio_threshold < bVar9) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x80;
    }
    else {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 & 0xff7f;
    }
    uVar2 = diag_misfire_count_cyl2;
    bVar9 = lib_div_u16_q8(uVar2,sVar1);
    if (diag_misfire_ratio_threshold < bVar9) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x100;
    }
    else {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 & 0xfeff;
    }
    uVar2 = diag_misfire_count_cyl3;
    bVar9 = lib_div_u16_q8(uVar2,sVar1);
    if (diag_misfire_ratio_threshold < bVar9) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x200;
    }
    else {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 & 0xfdff;
    }
    uVar2 = diag_misfire_count_cyl4;
    bVar9 = lib_div_u16_q8(uVar2,sVar1);
    if (diag_misfire_ratio_threshold < bVar9) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x400;
    }
    else {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 & 0xfbff;
    }
    uVar6 = diag_monitor_enable_flags;
    uVar8 = dtc_ff_control_word;
    uVar7 = diag_monitor_enable_flags;
    diag_monitor_enable_flags = uVar7 & 0x7fff | ((uVar8 & 0x80) >> 7) << 0xf;
    uVar6 = diag_monitor_enable_flags;
    uVar8 = dtc_ff_control_word;
    uVar7 = diag_monitor_enable_flags;
    diag_monitor_enable_flags = uVar7 & 0xbfff | ((uVar8 & 0x100) >> 8) << 0xe;
    uVar6 = diag_monitor_enable_flags;
    uVar8 = dtc_ff_control_word;
    uVar7 = diag_monitor_enable_flags;
    diag_monitor_enable_flags = uVar7 & 0xdfff | ((uVar8 & 0x200) >> 9) << 0xd;
    uVar6 = diag_monitor_enable_flags;
    uVar8 = dtc_ff_control_word;
    uVar7 = diag_monitor_enable_flags;
    diag_monitor_enable_flags = uVar7 & 0xefff | ((uVar8 & 0x400) >> 10) << 0xc;
  }
  return;
}



//////// diag_mon_d_reset_history @ 136f4e  size 66
// callers: 136560 136556

/* [high/b30] clears monitor-D history shift-register e4c0..e4d2 and FD42/FD44 result bits */

void diag_mon_d_reset_history(void)

{
  ushort uVar1;
  
  diag_mon_d_hist0 = 0;
  diag_mon_d_hist1 = 0;
  diag_mon_d_hist2 = 0;
  diag_mon_d_hist3 = 0;
  diag_mon_d_hist4 = 0;
  DAT_00e4fc = 0;
  DAT_00e4fe = 0;
  DAT_00e500 = 0;
  DAT_00e502 = 0;
  diag_mon_d_threshold = 0;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xfff7;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xffef;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xffdf;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xffbf;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xff7f;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xfeff;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xfdff;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xfbff;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xefff;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xdfff;
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 & 0xbfff;
  return;
}



//////// diag_mon_d_compute @ 136f90  size 488
// callers: 13656a

/* [low/b30] computes monitor-D thresholds via 2D maps (0x29e6/0x2ba0) -> e4d2, shifts history
   e4c0->e4c8, updates FD42/FD44 flags */

short diag_mon_d_compute(void)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  undefined1 uVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  undefined2 uVar10;
  ushort uVar11;
  undefined2 uVar12;
  short sVar13;
  undefined4 uVar14;
  
  uVar10 = DAT_00fd3e;
  uVar9 = DAT_00fd3e;
  uVar4 = DAT_00fd3e;
  DAT_00fd3e = uVar4 & 0xbfff | ((uVar9 & 0x2000) >> 0xd) << 0xe;
  uVar10 = DAT_00fd3e;
  uVar9 = DAT_00fd3e;
  uVar4 = DAT_00fd3e;
  DAT_00fd3e = uVar4 & 0xdfff | ((uVar9 & 0x1000) >> 0xc) << 0xd;
  uVar2 = map_div4_2;
  lib_axis_search_u8_x(0x1a2a,uVar2);
  bVar7 = lib_interp1d_u8(0x1a46);
  uVar2 = crank_map_hist;
  uVar6 = map_div4_4;
  bVar8 = lib_absdiff_u8(uVar2,uVar6);
  if (bVar7 < bVar8) {
    uVar9 = DAT_00fd3e;
    DAT_00fd3e = uVar9 | 0x1000;
  }
  else {
    uVar9 = DAT_00fd3e;
    DAT_00fd3e = uVar9 & 0xefff;
  }
  uVar10 = DAT_00fd3e;
  uVar9 = DAT_00fd3e;
  uVar4 = DAT_00fd3e;
  DAT_00fd3e = uVar4 & 0xf7ff | ((uVar9 & 0x400) >> 10) << 0xb;
  uVar10 = DAT_00fd3e;
  uVar9 = DAT_00fd3e;
  uVar4 = DAT_00fd3e;
  DAT_00fd3e = uVar4 & 0xfbff | ((uVar9 & 0x200) >> 9) << 10;
  uVar10 = crank_rpm_word;
  uVar12 = crank_rpm_hist2;
  uVar9 = lib_absdiff_u16(uVar10,uVar12);
  if (diag_mon_d_rpm_delta_max < uVar9) {
    uVar9 = DAT_00fd3e;
    DAT_00fd3e = uVar9 | 0x200;
  }
  else {
    uVar9 = DAT_00fd3e;
    DAT_00fd3e = uVar9 & 0xfdff;
  }
  if (((cfg_opt_013b & 8) == 0) || (uVar9 = DAT_00fd1e, (uVar9 & 0x400) != 0)) {
    uVar2 = diag_mon_d_idx_hi;
    lib_axis_search_u8_x(0x5dcf,uVar2);
    uVar2 = map_div4_2;
    lib_axis_search_u8_y(0x1a2a,uVar2);
    uVar10 = lib_interp2d_u16(0x2f4e);
    diag_mon_d_threshold = uVar10;
  }
  else {
    uVar2 = diag_mon_d_idx_hi;
    lib_axis_search_u8_x(0x5dcf,uVar2);
    uVar2 = map_div4_2;
    lib_axis_search_u8_y(0x1a38,uVar2);
    uVar10 = lib_interp2d_u16(0x3108);
    diag_mon_d_threshold = uVar10;
  }
  uVar10 = diag_mon_d_hist3;
  diag_mon_d_hist4 = uVar10;
  uVar10 = diag_mon_d_hist2;
  diag_mon_d_hist3 = uVar10;
  uVar10 = diag_mon_d_hist1;
  diag_mon_d_hist2 = uVar10;
  uVar10 = diag_mon_d_hist0;
  diag_mon_d_hist1 = uVar10;
  uVar9 = DAT_00fd3e;
  uVar4 = DAT_00fd3e;
  DAT_00fd3e = uVar4 & 0xff7f | ((uVar9 & 0x40) >> 6) << 7;
  uVar9 = DAT_00fd3e;
  uVar4 = DAT_00fd3e;
  DAT_00fd3e = uVar4 & 0xffbf | ((uVar9 & 0x20) >> 5) << 6;
  uVar9 = DAT_00fd3e;
  uVar4 = DAT_00fd3e;
  DAT_00fd3e = uVar4 & 0xffdf | ((uVar9 & 0x10) >> 4) << 5;
  uVar9 = DAT_00fd3e;
  uVar4 = DAT_00fd3e;
  DAT_00fd3e = uVar4 & 0xffef | ((uVar9 & 8) >> 3) << 4;
  uVar9 = DAT_00fd3e;
  DAT_00fd3e = uVar9 & 0xfeff;
  uVar9 = DAT_00fd3e;
  DAT_00fd3e = uVar9 & 0xfff7;
  uVar9 = diag_mon_d_threshold;
  uVar11 = (ushort)((uint)uVar9 * (uint)DAT_109a53 >> 8);
  uVar4 = diag_mon_d_hist4;
  uVar9 = crank_accel_a;
  sVar13 = (((short)uVar4 >> 0xf) - ((short)uVar9 >> 0xf)) - (ushort)(uVar4 < uVar9);
  if (sVar13 < 0) {
    sVar5 = diag_mon_d_hist4;
    sVar3 = crank_accel_a;
    uVar9 = -(sVar5 - sVar3);
  }
  else {
    sVar5 = diag_mon_d_hist4;
    sVar3 = crank_accel_a;
    uVar9 = sVar5 - sVar3;
  }
  uVar4 = DAT_00fd16;
  if ((uVar4 & 0x200) == 0) {
    uVar4 = DAT_00fd3e;
    if ((((uVar4 & 0x800) == 0) && (uVar4 = DAT_00fd3e, (uVar4 & 0x4000) == 0)) &&
       ((uVar9 <= uVar11 || (uVar4 = DAT_00fd3e, (uVar4 & 0x80) == 0)))) {
      if (uVar11 < uVar9) {
        uVar10 = diag_mon_d_hist4;
        diag_mon_d_hist0 = uVar10;
        uVar9 = DAT_00fd3e;
        DAT_00fd3e = uVar9 | 8;
      }
      else {
        uVar2 = map_div4_2;
        lib_axis_search_u8_x(0x1a2a,uVar2);
        bVar7 = lib_interp1d_u8(0x1a54);
        uVar10 = crank_accel_a;
        uVar12 = diag_mon_d_hist4;
        uVar10 = lib_sub_s16_sat(uVar10,uVar12);
        uVar12 = lib_mul_s16_u16_hi(uVar10,(ushort)bVar7 << 8);
        uVar10 = diag_mon_d_hist4;
        uVar14 = lib_add_s16_sat(uVar10,uVar12);
        sVar13 = (short)((uint)uVar14 >> 0x10);
        diag_mon_d_hist0 = (short)uVar14;
      }
    }
    else {
      uVar10 = crank_accel_a;
      diag_mon_d_hist0 = uVar10;
      uVar9 = DAT_00fd3e;
      DAT_00fd3e = uVar9 | 0x100;
    }
  }
  else {
    diag_mon_d_hist0 = 0;
    uVar9 = DAT_00fd3e;
    DAT_00fd3e = uVar9 | 0x100;
  }
  cVar1 = ign_cyl_idx;
  if (cVar1 == '\0') {
    uVar10 = diag_mon_d_hist0;
    DAT_00e502 = uVar10;
  }
  cVar1 = ign_cyl_idx;
  if (cVar1 == '\x01') {
    uVar10 = diag_mon_d_hist0;
    DAT_00e4fe = uVar10;
  }
  cVar1 = ign_cyl_idx;
  if (cVar1 == '\x02') {
    uVar10 = diag_mon_d_hist0;
    DAT_00e4fc = uVar10;
  }
  cVar1 = ign_cyl_idx;
  if (cVar1 == '\x03') {
    uVar10 = diag_mon_d_hist0;
    DAT_00e500 = uVar10;
  }
  return sVar13;
}



//////// diag_misfire_m06_count_reset @ 137178  size 24
// callers: 13656a

/* [med/e3_g] (new E3) clears Mode06 misfire count E6B4 when FD1C.0 and stored FD40.2 set; FD40.2 =
   FD1A.15 */

void diag_misfire_m06_count_reset(void)

{
  ushort uVar1;
  
  uVar1 = sys_mode_fd1e;
  if (((uVar1 & 1) != 0) && (uVar1 = DAT_00fd40, (uVar1 & 4) != 0)) {
    diag_m06_misfire_count = 0;
  }
  uVar1 = fuel_cut_flags;
  if ((uVar1 & 0x8000) == 0) {
    uVar1 = DAT_00fd40;
    DAT_00fd40 = uVar1 & 0xfffb;
    return;
  }
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 | 4;
  return;
}



//////// diag_mon_e_reset_alias1 @ 137190  size 6
// callers: 12c5e8

/* [high/b30] tail-call to diag_mon_e_reset (1368f2), init path 12c9d6 */

void diag_mon_e_reset_alias1(void)

{
  diag_mon_e_reset();
  return;
}



//////// diag_mon_e_reset_alias2 @ 137196  size 6
// callers: 12c3ca

/* [high/b30] tail-call to diag_mon_e_reset (1368f2), init path 12c7c0 */

void diag_mon_e_reset_alias2(void)

{
  diag_mon_e_reset();
  return;
}



//////// diag_mon_e_run @ 13719c  size 280
// callers: 13932a

/* [med/b30] monitor-E state machine (state e1de 0x10..0x50) with counter e4d6 vs cal 10ad5a,
   reports DTC 0x1f, 8 ms task 138802 */

short diag_mon_e_run(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  
  inj_seq_enr_monitor();
  sVar3 = diag_mon_e_state;
  if (sVar3 == 0) {
    diag_mon_e_state = 0x10;
  }
  else if (sVar3 == 0x10) {
    diag_mon_e_enable_cond_strict();
    uVar2 = DAT_00fd34;
    if (((uVar2 & 4) != 0) && (uVar2 = DAT_00fd72, (uVar2 & 0x40) != 0)) {
      diag_mon_e_flag0 = diag_mon_e_flag0_init;
      uVar2 = DAT_00fd40;
      DAT_00fd40 = uVar2 | 8;
      uVar2 = DAT_00fd40;
      DAT_00fd40 = uVar2 & 0xffbf;
      diag_mon_e_state = 0x20;
    }
  }
  else if (sVar3 == 0x20) {
    diag_mon_e_enable_cond();
    uVar2 = DAT_00fd72;
    if (((uVar2 & 0x40) == 0) || (uVar2 = DAT_00fd34, (uVar2 & 4) == 0)) {
      diag_mon_e_restart();
    }
    else {
      cVar1 = diag_mon_e_flag0;
      if (cVar1 == '\0') {
        diag_mon_e_flag1 = diag_mon_e_flag1_init;
        diag_mon_e_state = 0x30;
      }
    }
  }
  else if (sVar3 == 0x30) {
    diag_mon_e_enable_cond();
    uVar2 = DAT_00fd72;
    if (((uVar2 & 0x40) == 0) || (uVar2 = DAT_00fd34, (uVar2 & 4) == 0)) {
      diag_mon_e_restart();
      diag_mon_e_counter = 0;
    }
    else {
      uVar2 = DAT_00fd40;
      if ((uVar2 & 0x40) != 0) {
        uVar2 = DAT_00fd40;
        DAT_00fd40 = uVar2 & 0xfff7;
        diag_mon_e_state = 0x40;
      }
    }
  }
  else if (sVar3 == 0x40) {
    diag_mon_e_enable_cond();
    uVar2 = DAT_00fd72;
    if ((uVar2 & 0x4000) != 0) {
      diag_mon_e_state = 0x50;
    }
  }
  else if (sVar3 != 0x50) {
    diag_mon_e_reset();
  }
  sVar3 = diag_mon_e_state;
  if (sVar3 == 0x30) {
    uVar2 = DAT_00fd2c;
    if ((uVar2 & 0x10) == 0) {
      sVar3 = diag_mon_e_counter;
      diag_mon_e_counter = sVar3 + 1;
    }
    cVar1 = diag_mon_e_flag1;
    if (cVar1 == '\0') {
      sVar3 = 0;
    }
    else {
      sVar3 = diag_mon_e_counter;
      if (sVar3 != diag_mon_e_count_target) {
        return sVar3;
      }
    }
    uVar2 = DAT_00fd40;
    DAT_00fd40 = uVar2 | 0x40;
  }
  else if (sVar3 == 0x40) {
    sVar3 = diag_mon_e_counter;
    if (sVar3 == diag_mon_e_count_target) {
      uVar2 = DAT_00fd74;
      DAT_00fd74 = uVar2 & 0xbfff;
      sVar3 = dtc_report_fault(0,0x1f,0);
    }
    else {
      uVar2 = DAT_00fd74;
      DAT_00fd74 = uVar2 | 0x4000;
      sVar3 = dtc_report_fault(1,0x1f,0);
    }
    uVar2 = DAT_00fd72;
    DAT_00fd72 = uVar2 | 0x4000;
    return sVar3;
  }
  return sVar3;
}



//////// diag_mon_e_reset @ 1372b4  size 28
// callers: 137190 137196 13719c

/* [high/b30] clears monitor-E state/counters (e1de,e03c,e4d6) and its FD44/FD76/FD78 bits */

void diag_mon_e_reset(void)

{
  ushort uVar1;
  
  diag_mon_e_state = 0;
  diag_mon_e_flag0 = 0;
  diag_mon_e_counter = 0;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xffef;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xffdf;
  return;
}



//////// diag_mon_e_restart @ 1372d0  size 12
// callers: 13719c

/* [high/b30] re-arms monitor-E to state 0x10 and clears FD44.7 */

void diag_mon_e_restart(void)

{
  ushort uVar1;
  
  diag_mon_e_state = 0x10;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xfff7;
  return;
}



//////// diag_mon_e_enable_cond_strict @ 1372dc  size 144
// callers: 13719c

/* [med/b30] strict (<) enable-window check (coolant/rpm/map-vs-baro/throttle) -> FD76.6 */

void diag_mon_e_enable_cond_strict(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  
  uVar2 = DAT_00fd40;
  if ((uVar2 & 0x20) == 0) {
    uVar2 = DAT_00fd72;
    DAT_00fd72 = uVar2 & 0xffbf;
  }
  else {
    inj_seq_gate_fd44_8();
    uVar2 = DAT_00fd40;
    if (((((uVar2 & 0x10) != 0) && (bVar4 = sens_coolant, diag_mon_e_coolant_min < bVar4)) &&
        (uVar2 = crank_rpm_word, diag_mon_e_rpm_min < uVar2)) &&
       (uVar2 = crank_rpm_word, uVar2 < diag_mon_e_rpm_max)) {
      bVar3 = load_baro_inv;
      bVar4 = sens_map;
      if (((short)((ushort)diag_mon_e_map_lo_off - (ushort)bVar3) < (short)(ushort)bVar4) &&
         (bVar3 = load_baro_inv,
         (short)(ushort)bVar4 < (short)((ushort)diag_mon_e_map_hi_off - (ushort)bVar3))) {
        uVar1 = sens_map;
        uVar2 = diag_map_filt;
        bVar4 = lib_absdiff_u8(uVar1,uVar2 >> 8);
        if (((bVar4 < diag_mon_e_map_dev_max) &&
            ((bVar4 = diag_model_load, diag_mon_e_throttle_lo < bVar4 &&
             (bVar4 = diag_model_load, bVar4 < diag_mon_e_throttle_hi)))) &&
           (uVar2 = batt_volt_slow, (ushort)diag_mon_e_e56a_min < uVar2 >> 8)) {
          uVar2 = DAT_00fd72;
          DAT_00fd72 = uVar2 | 0x40;
          return;
        }
      }
    }
    uVar2 = DAT_00fd72;
    DAT_00fd72 = uVar2 & 0xffbf;
  }
  return;
}



//////// diag_mon_e_enable_cond @ 13736c  size 136
// callers: 13719c

/* [med/b30] enable-window check (<=) (coolant/rpm/map-vs-baro/throttle) -> FD76.6 */

void diag_mon_e_enable_cond(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  
  inj_seq_gate_fd44_8();
  uVar3 = DAT_00fd40;
  if (((uVar3 & 0x10) != 0) && (bVar5 = sens_coolant, diag_mon_e_coolant_min <= bVar5)) {
    uVar3 = crank_rpm_word;
    uVar4 = crank_rpm_word;
    if ((diag_mon_e_rpm_min == uVar4 || diag_mon_e_rpm_min < uVar3) &&
       (uVar3 = crank_rpm_word, uVar3 <= diag_mon_e_rpm_max)) {
      bVar1 = load_baro_inv;
      bVar5 = sens_map;
      if (((short)((ushort)diag_mon_e_map_lo_off - (ushort)bVar1) <= (short)(ushort)bVar5) &&
         (bVar1 = load_baro_inv,
         (short)(ushort)bVar5 <= (short)((ushort)diag_mon_e_map_hi_off - (ushort)bVar1))) {
        uVar2 = sens_map;
        uVar3 = diag_map_filt;
        bVar5 = lib_absdiff_u8(uVar2,uVar3 >> 8);
        if (bVar5 <= diag_mon_e_map_dev_max) {
          bVar5 = diag_model_load;
          bVar1 = diag_model_load;
          if (((diag_mon_e_throttle_lo == bVar1 || diag_mon_e_throttle_lo < bVar5) &&
              (bVar5 = diag_model_load, bVar5 <= diag_mon_e_throttle_hi)) &&
             (uVar3 = batt_volt_slow, (ushort)diag_mon_e_e56a_min <= uVar3 >> 8)) {
            uVar3 = DAT_00fd72;
            DAT_00fd72 = uVar3 | 0x40;
            return;
          }
        }
      }
    }
  }
  uVar3 = DAT_00fd72;
  DAT_00fd72 = uVar3 & 0xffbf;
  return;
}



//////// inj_seq_gate_fd44_8 @ 1373f4  size 46
// callers: 1372dc 13736c

/* [low/b31] [low/inj] condition gate; sets/clears FD44.8 from enable/inhibit flags */

short inj_seq_gate_fd44_8(void)

{
  ushort uVar1;
  short in_r4;
  
  uVar1 = diag_monitor_enable_flags;
  if ((((((uVar1 & 0x40) == 0) || (uVar1 = DAT_00fd72, (uVar1 & 0x4000) != 0)) ||
       (uVar1 = diag_lamp_status, (uVar1 & 0x800) == 0)) ||
      ((uVar1 = DAT_00fd36, (uVar1 & 0x8000) != 0 ||
       (uVar1 = fuel_start_flags, (uVar1 & 0x1000) == 0)))) ||
     ((uVar1 = DAT_00fd2a, (uVar1 & 8) == 0 ||
      ((in_r4 = diag_conditions_ok(), (char)in_r4 == '\0' || (in_r4 = dtc_debounce_2, in_r4 != 0))))
     )) {
    uVar1 = DAT_00fd40;
    DAT_00fd40 = uVar1 & 0xffef;
    return in_r4;
  }
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 | 0x10;
  return 0;
}



//////// inj_seq_enr_monitor @ 137422  size 114
// callers: 13719c

/* [low/b31] [low/fuel] enrichment-monitor threshold E1DC/E1DD, sets FD44.9 when enrich below it */

void inj_seq_enr_monitor(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar5 = diag_model_load_filt;
  uVar4 = lib_add_u16_s16_sat((uVar5 >> 8) * (ushort)diag_mon_e_e484_scale >> 7,
                              (short)diag_mon_e_threshold_off);
  uVar3 = lib_limit_u8(uVar4);
  diag_mon_e_index = uVar3;
  uVar3 = lib_interp1d_u8_equidistant(0x1a6c,0x5dad,uVar3);
  fuel_corr_e352_hold = uVar3;
  bVar1 = fuel_enrich;
  bVar2 = fuel_enrich;
  uVar5 = lib_add_u16_sat((ushort)fuel_corr_e352_default * (ushort)bVar1,
                          (ushort)fuel_corr_e352_default * 0x20 + (ushort)bVar2 * 0x80);
  bVar1 = fuel_corr_e352_hold;
  if (uVar5 < (ushort)bVar1 * 0x40 + 0x1000) {
    uVar5 = DAT_00fd40;
    DAT_00fd40 = uVar5 | 0x20;
  }
  else {
    uVar5 = DAT_00fd40;
    DAT_00fd40 = uVar5 & 0xffdf;
  }
  return;
}



//////// inj_seq_phase_task7 @ 137494  size 204
// callers: 13932a

/* [low/b31] [low/inj] per-cylinder sequencing phase (task7 8ms); E1E1 counter, E4Dx words, FD44
   bits */

ushort inj_seq_phase_task7(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  bVar1 = inj_seq_cyl_ctr;
  uVar4 = (bVar1 + 1) % 6;
  inj_seq_cyl_ctr = (char)uVar4;
  if (((inj_seq_opts & 1) == 0) || ((inj_seq_opts & 2) != 0)) {
    if ((inj_seq_opts & 1) != 0) {
      return uVar4;
    }
    if ((inj_seq_opts & 2) == 0) {
      return inj_seq_opts & 0xff02;
    }
    bVar1 = inj_seq_cyl_ctr;
    if (bVar1 != 0) {
      return (ushort)bVar1;
    }
  }
  uVar4 = DAT_00fd40;
  DAT_00fd40 = uVar4 & 0xfeff;
  if ((inj_seq_opts & 1) == 0) {
    inj_seq_w_e4de = DAT_10b2ce;
    inj_seq_w_e4e0 = DAT_10b2cc;
    inj_seq_param = inj_seq_param_a;
  }
  else {
    inj_seq_w_e4de = DAT_10b2ca;
    inj_seq_w_e4e0 = DAT_10b2c8;
    inj_seq_param = inj_seq_param_b;
  }
  uVar4 = DAT_00fd40;
  if ((uVar4 & 0x80) != 0) {
    os_far_call();
  }
  os_far_call();
  inj_seq_substep1();
  uVar4 = inj_seq_substep2();
  uVar2 = DAT_00fd40;
  if ((uVar2 & 0x100) != 0) {
    uVar4 = DAT_00fd40;
    if ((uVar4 & 0x80) == 0) {
      uVar4 = inj_seq_w_e4de;
      inj_seq_w_e4dc = uVar4;
    }
    else {
      uVar4 = inj_seq_w_e4e0;
      inj_seq_w_e4dc = uVar4;
    }
    uVar2 = DAT_00fd40;
    uVar3 = DAT_00fd40;
    DAT_00fd40 = uVar3 & 0xff7f | ((uVar2 & 0x80) >> 7 ^ 1) << 7;
  }
  return uVar4;
}



//////// inj_seq_init_a @ 137560  size 30
// callers: 12c516

/* [med/b31] [med/inj] init: set FD44.11, preload E4DC from cal 0x2D62/0x2D66 */

void inj_seq_init_a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 | 0x80;
  if ((inj_seq_opts & 2) == 0) {
    inj_seq_w_e4dc = DAT_10b2ca;
    return;
  }
  inj_seq_w_e4dc = DAT_10b2ce;
  return;
}



//////// inj_seq_init_b @ 13757e  size 6
// callers: 12c5e8

/* [high/b31] [high/inj] init wrapper -> inj_seq_clear_e4d8 (0x136c94) */

void inj_seq_init_b(void)

{
  inj_seq_clear_e4d8();
  return;
}



//////// inj_seq_init_c @ 137584  size 6
// callers: 12c4ac

/* [high/b31] [high/inj] init wrapper -> inj_seq_clear_e4d8 (0x136c94) */

void inj_seq_init_c(void)

{
  inj_seq_clear_e4d8();
  return;
}



//////// inj_seq_substep1 @ 13758a  size 88
// callers: 137494

/* [low/b31] [low/inj] E4DA nibble counter/compare vs E1FE/E1FF, FD44.14/.15 */

void inj_seq_substep1(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  
  uVar5 = DAT_00fd40;
  DAT_00fd40 = uVar5 & 0xfbff;
  uVar5 = inj_seq_w_e4da;
  uVar5 = uVar5 & 0xf;
  if (0xff < uVar5) {
    uVar5 = 0xff;
  }
  uVar3 = DAT_00fd40;
  if (((uVar3 & 0x200) == 0) && (cVar1 = lamp_fault_active_code, (char)uVar5 == cVar1)) {
    uVar3 = DAT_00fd40;
    DAT_00fd40 = uVar3 | 0x400;
    uVar3 = inj_seq_w_e4da;
    inj_seq_w_e4da = uVar3 | 1 << uVar5 + 4;
  }
  uVar3 = DAT_00fd40;
  if ((uVar3 & 0x400) == 0) {
    cVar1 = lamp_fault_scan_idx;
    if ((char)uVar5 == cVar1) {
      uVar5 = DAT_00fd40;
      DAT_00fd40 = uVar5 & 0xf7ff;
    }
    else {
      uVar5 = inj_seq_w_e4da;
      inj_seq_w_e4da = uVar5 & 0xfff0;
      bVar2 = lamp_fault_scan_idx;
      sVar4 = inj_seq_w_e4da;
      inj_seq_w_e4da = sVar4 + (ushort)bVar2;
      uVar5 = DAT_00fd40;
      DAT_00fd40 = uVar5 | 0x800;
    }
  }
  return;
}



//////// inj_seq_substep2 @ 1375e2  size 116
// callers: 137494

/* [low/b31] [low/inj] E1E0 sub-state machine; E4D8/E03F, FD44.12/.13 */

ushort inj_seq_substep2(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  bVar1 = inj_seq_substate;
  uVar3 = (ushort)bVar1;
  if (bVar1 == 0) {
    uVar2 = DAT_00fd40;
    if ((uVar2 & 0x400) != 0) {
      inj_seq_substate = 1;
      uVar3 = inj_seq_w_e4dc;
      kwp_resp_pending = uVar3;
      uVar2 = DAT_00fd40;
      DAT_00fd40 = uVar2 | 0x200;
      return uVar3;
    }
    uVar2 = DAT_00fd40;
    if ((uVar2 & 0x800) != 0) {
      inj_seq_substate = 2;
      return 2;
    }
  }
  else if (bVar1 == 1) {
    uVar3 = kwp_resp_pending;
    if (uVar3 == 0) {
      inj_seq_substate = 2;
      uVar3 = inj_seq_w_e4da;
      inj_seq_w_e4da = uVar3 & 0xf;
      bVar1 = inj_seq_param;
      inj_seq_phase = bVar1;
      return (ushort)bVar1;
    }
  }
  else if (bVar1 == 2) {
    bVar1 = inj_seq_phase;
    uVar3 = (ushort)bVar1;
    if (bVar1 == 0) {
      uVar3 = inj_seq_w_e4da;
      uVar3 = uVar3 & 0xf;
      if (uVar3 == 0) {
        uVar2 = DAT_00fd40;
        if ((uVar2 & 0x80) == 0) {
          uVar2 = DAT_00fd40;
          DAT_00fd40 = uVar2 | 0x100;
        }
      }
      else {
        uVar2 = DAT_00fd40;
        if ((uVar2 & 0x80) != 0) {
          uVar2 = DAT_00fd40;
          DAT_00fd40 = uVar2 | 0x100;
        }
      }
      uVar2 = DAT_00fd40;
      DAT_00fd40 = uVar2 & 0xfdff;
      inj_seq_substate = 0;
    }
  }
  return uVar3;
}



//////// inj_seq_clear_e4d8 @ 137656  size 18
// callers: 137584 13757e

/* [high/b31] [high/inj] clear E4D8 when cal 0x33D.0 and FD44.11 set */

byte inj_seq_clear_e4d8(void)

{
  ushort uVar1;
  
  if (((inj_seq_opts & 1) != 0) && (uVar1 = DAT_00fd40, (uVar1 & 0x80) != 0)) {
    kwp_resp_pending = 0;
  }
  return inj_seq_opts & 1;
}



//////// fuel_start_reset @ 137668  size 58
// callers: 12c5e8

/* [high/b31] [high/fuel] reset start/after-start block (E4E2,E1EA/EB,E1E3,E1E8,E1E5,E1E6,E1F0) */

void fuel_start_reset(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  fuel_start_time_ctr = 0;
  fuel_start_time_div16 = 0;
  fuel_start_time_div32 = 0;
  fuel_start_flags_clear();
  uVar1 = sens_coolant;
  sens_coolant_at_start = uVar1;
  fuel_start_class = 0;
  uVar2 = fuel_start_flags;
  fuel_start_flags = uVar2 & 0xfffb;
  uVar2 = fuel_start_flags;
  fuel_start_flags = uVar2 & 0xfffd;
  ign_afterstart_weight = 0xff;
  fuel_afterstart_w_subctr = 0;
  fuel_fullload_blend = 0;
  fuel_fullload_blend_up_ctr = 0;
  fuel_fullload_blend_dn_ctr = 0;
  fuel_afterstart_idle_air_wt = 0;
  return;
}



//////// ign_afterstart_weight_update @ 1376a2  size 736
// callers: 139148

/* [med/ignition] after-start blend weight E1E5, per-cyl trim E1E4, start timers */

byte ign_afterstart_weight_update(void)

{
  undefined2 uVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  
  uVar5 = sys_mode_fd1e;
  if ((uVar5 & 1) != 0) {
    uVar1 = fuel_start_time_ctr;
    uVar5 = lib_add_u16_sat(uVar1,1);
    fuel_start_time_ctr = uVar5;
    uVar5 = uVar5 >> 4;
    if (0xff < uVar5) {
      uVar5 = 0xff;
    }
    fuel_start_time_div16 = (char)uVar5;
    uVar5 = fuel_start_time_ctr;
    uVar5 = uVar5 >> 5;
    if (0xff < uVar5) {
      uVar5 = 0xff;
    }
    fuel_start_time_div32 = (char)uVar5;
  }
  uVar5 = DAT_00fd40;
  if (((uVar5 & 0x1000) == 0) || ((ign_knk_opts & 0x40) != 0)) {
    ign_cyl_trim = 0;
  }
  else {
    uVar5 = out_dash_src_flag;
    if ((uVar5 & 0x80) == 0) {
      cVar2 = ign_cyl_idx;
      if (cVar2 == '\0') {
        ign_cyl_trim = ign_cyl_trim_ol;
      }
      else if (cVar2 == '\x01') {
        ign_cyl_trim = DAT_109a87;
      }
      else if (cVar2 == '\x02') {
        ign_cyl_trim = DAT_109a89;
      }
      else {
        ign_cyl_trim = DAT_109a85;
      }
    }
    else {
      cVar2 = ign_cyl_idx;
      if (cVar2 == '\0') {
        ign_cyl_trim = ign_cyl_trim;
      }
      else if (cVar2 == '\x01') {
        ign_cyl_trim = DAT_109a88;
      }
      else if (cVar2 == '\x02') {
        ign_cyl_trim = DAT_109a8a;
      }
      else {
        ign_cyl_trim = DAT_109a86;
      }
    }
  }
  uVar5 = fuel_cut_flags;
  if ((uVar5 & 2) == 0) {
    bVar4 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar4) {
      uVar5 = DAT_00fd40;
      if (((((uVar5 & 0x8000) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 1) == 0)) &&
          (uVar5 = DAT_00fd40, (uVar5 & 0x2000) == 0)) &&
         (uVar5 = fuel_start_flags, (uVar5 & 4) == 0)) {
        cVar2 = fuel_afterstart_w_subctr;
        fuel_afterstart_w_subctr = cVar2 + '\x01';
        cVar2 = fuel_afterstart_w_subctr;
        if (cVar2 == '\x04') {
          fuel_afterstart_w_subctr = 0;
          uVar3 = ign_afterstart_weight;
          uVar3 = lib_sub_u8_floor0(uVar3,ign_afterstart_decay);
          ign_afterstart_weight = uVar3;
        }
      }
      else {
        ign_afterstart_weight = 0xff;
        fuel_afterstart_w_subctr = 0;
      }
    }
    else {
      uVar5 = fuel_start_flags;
      if ((uVar5 & 2) == 0) {
        cVar2 = crank_cyl_seg;
        if (cVar2 == '\0') {
          uVar5 = DAT_00fd40;
          if ((((uVar5 & 0x8000) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 1) == 0)) &&
             (uVar5 = DAT_00fd40, (uVar5 & 0x2000) == 0)) {
            bVar4 = ign_afterstart_weight;
            if (bVar4 < ign_afterstart_decay) {
              cVar2 = '\0';
            }
            else {
              cVar2 = ign_afterstart_weight;
              cVar2 = cVar2 - ign_afterstart_decay;
            }
            ign_afterstart_weight = cVar2;
          }
          else {
            bVar4 = ign_afterstart_weight;
            uVar5 = (ushort)bVar4 + (ushort)ign_afterstart_recover_step;
            if (0xff < uVar5) {
              uVar5 = 0xff;
            }
            ign_afterstart_weight = (char)uVar5;
          }
        }
      }
      else {
        ign_afterstart_weight = 0;
      }
    }
  }
  else {
    bVar4 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar4) {
      ign_afterstart_weight = 0xff;
      fuel_afterstart_w_subctr = 0;
    }
    else {
      ign_afterstart_weight = 0;
      fuel_afterstart_w_subctr = 0;
    }
  }
  uVar5 = fuel_cut_flags;
  if (((uVar5 & 0x2000) == 0) && (uVar5 = fuel_cut_flags, (uVar5 & 0x4000) == 0)) {
    uVar5 = fuel_start_flags;
    if ((uVar5 & 1) == 0) {
      fuel_fullload_blend_up_ctr = 0;
      cVar2 = fuel_fullload_blend_dn_ctr;
      fuel_fullload_blend_dn_ctr = cVar2 + '\x01';
      cVar2 = fuel_fullload_blend_dn_ctr;
      if (cVar2 == '\x04') {
        uVar3 = fuel_fullload_blend;
        uVar3 = lib_sub_u8_floor0(uVar3,fuel_fullload_blend_step);
        fuel_fullload_blend = uVar3;
        fuel_fullload_blend_dn_ctr = 0;
      }
    }
    else {
      fuel_fullload_blend_dn_ctr = 0;
      cVar2 = fuel_fullload_blend_up_ctr;
      fuel_fullload_blend_up_ctr = cVar2 + '\x01';
      cVar2 = fuel_fullload_blend_up_ctr;
      if (cVar2 == '\x04') {
        uVar3 = fuel_fullload_blend;
        uVar3 = lib_add_u8_sat(uVar3,fuel_fullload_blend_step);
        fuel_fullload_blend = uVar3;
        fuel_fullload_blend_up_ctr = 0;
      }
    }
  }
  else {
    fuel_fullload_blend = 0;
    fuel_fullload_blend_up_ctr = 0;
    fuel_fullload_blend_dn_ctr = 0;
  }
  uVar5 = sys_mode_fd1e;
  if ((uVar5 & 1) == 0) {
    fuel_afterstart_idle_spark_wt = 0;
  }
  else {
    uVar5 = fuel_start_flags;
    if ((uVar5 & 2) == 0) {
      cVar2 = crank_cyl_seg;
      if (cVar2 == '\0') {
        uVar5 = DAT_00fd40;
        if ((((uVar5 & 0x8000) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 1) == 0)) &&
           (uVar5 = DAT_00fd40, (uVar5 & 0x2000) == 0)) {
          bVar4 = fuel_afterstart_idle_spark_wt;
          if (bVar4 < fuel_afterstart_spark_step) {
            cVar2 = '\0';
          }
          else {
            cVar2 = fuel_afterstart_idle_spark_wt;
            cVar2 = cVar2 - fuel_afterstart_spark_step;
          }
          fuel_afterstart_idle_spark_wt = cVar2;
        }
        else {
          bVar4 = fuel_afterstart_idle_spark_wt;
          uVar5 = (ushort)bVar4 + (ushort)fuel_afterstart_spark_step;
          if (0xff < uVar5) {
            uVar5 = 0xff;
          }
          fuel_afterstart_idle_spark_wt = (char)uVar5;
        }
      }
    }
    else {
      fuel_afterstart_idle_spark_wt = 0;
    }
  }
  uVar5 = fuel_cut_flags;
  if ((uVar5 & 2) == 0) {
    bVar4 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar4) {
      uVar5 = DAT_00fd40;
      if ((((uVar5 & 0x8000) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 1) == 0)) &&
         (uVar5 = DAT_00fd40, (uVar5 & 0x2000) == 0)) {
        bVar4 = crank_cyl_seg;
        if (bVar4 == 0) {
          uVar3 = fuel_afterstart_idle_air_wt;
          bVar4 = lib_sub_u8_floor0(uVar3,fuel_afterstart_air_dn_step);
          fuel_afterstart_idle_air_wt = bVar4;
        }
      }
      else {
        fuel_afterstart_idle_air_wt = 0xff;
      }
    }
    else {
      uVar5 = fuel_start_flags;
      if ((uVar5 & 2) == 0) {
        uVar5 = DAT_00fd40;
        if ((((uVar5 & 0x8000) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 1) == 0)) &&
           (uVar5 = DAT_00fd40, (uVar5 & 0x2000) == 0)) {
          bVar4 = crank_cyl_seg;
          if (bVar4 == 0) {
            uVar3 = fuel_afterstart_idle_air_wt;
            bVar4 = lib_sub_u8_floor0(uVar3,fuel_afterstart_air_dn_step);
            fuel_afterstart_idle_air_wt = bVar4;
          }
        }
        else {
          bVar4 = crank_cyl_seg;
          if (bVar4 == 0) {
            uVar3 = fuel_afterstart_idle_air_wt;
            bVar4 = lib_add_u8_sat(uVar3,fuel_afterstart_air_up_step);
            fuel_afterstart_idle_air_wt = bVar4;
          }
        }
      }
      else {
        fuel_afterstart_idle_air_wt = 0;
      }
    }
  }
  else {
    bVar4 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar4) {
      fuel_afterstart_idle_air_wt = 0xff;
    }
    else {
      fuel_afterstart_idle_air_wt = 0;
    }
  }
  return bVar4;
}



//////// fuel_start_classify @ 137982  size 494
// callers: 13951c

/* [med/b31] [med/fuel] classify start into code E1E8 vs coolant-start curves; FD46 class bits */

ushort fuel_start_classify(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar5 = DAT_00fd8c;
  if ((uVar5 & 0x800) != 0) {
    fuel_start_time_ctr = 0xffff;
    fuel_start_time_div16 = 0xff;
    fuel_start_time_div32 = 0xff;
  }
  uVar5 = diag_monitor_enable_flags;
  if ((((uVar5 & 8) == 0) || (uVar5 = fuel_start_time_ctr, uVar5 <= fuel_start_time_limit)) &&
     ((fuel_start_class_exit_en == '\0' || (uVar5 = DAT_00fd6e, (uVar5 & 0x400) == 0)))) {
    uVar5 = sys_mode_fd1e;
    if ((uVar5 & 1) == 0) {
      fuel_start_class = 0;
      fuel_start_time_ctr = 0;
      fuel_start_time_div16 = 0;
      fuel_start_time_div32 = 0;
      uVar2 = sens_coolant;
      sens_coolant_at_start = uVar2;
      uVar5 = fuel_start_flags_clear();
      uVar6 = fuel_start_flags;
      fuel_start_flags = uVar6 | 4;
    }
    else {
      bVar1 = sens_coolant_at_start;
      uVar5 = (ushort)bVar1 * 2 - 0x40;
      if ((short)uVar5 < 0x100) {
        if ((short)uVar5 < 0) {
          uVar5 = 0;
        }
      }
      else {
        uVar5 = 0xff;
      }
      coolant_at_start_rescaled = (char)uVar5;
      lib_axis_search_u8_noint(0x5dcf,uVar5 & 0xff);
      uVar4 = lib_table_u16_at_index(0x3358);
      uVar5 = fuel_start_time_ctr;
      uVar6 = fuel_start_time_ctr;
      if (uVar4 == uVar6 || uVar4 < uVar5) {
        uVar2 = coolant_at_start_rescaled;
        lib_axis_search_u8_noint(0x5dcf,uVar2);
        uVar4 = lib_table_u16_at_index(0x32d0);
        uVar5 = fuel_start_time_ctr;
        uVar6 = fuel_start_time_ctr;
        if (uVar4 == uVar6 || uVar4 < uVar5) {
          uVar2 = coolant_at_start_rescaled;
          lib_axis_search_u8_noint(0x5dcf,uVar2);
          uVar4 = lib_table_u16_at_index(0x32f2);
          uVar5 = fuel_start_time_ctr;
          uVar6 = fuel_start_time_ctr;
          if (uVar4 == uVar6 || uVar4 < uVar5) {
            uVar2 = coolant_at_start_rescaled;
            lib_axis_search_u8_noint(0x5dcf,uVar2);
            uVar5 = lib_table_u16_at_index(0x3314);
            uVar6 = fuel_start_time_ctr;
            uVar4 = fuel_start_time_ctr;
            if (uVar5 == uVar4 || uVar5 < uVar6) {
              uVar2 = sens_coolant_at_start;
              lib_axis_search_u8_noint(0x5dcf,uVar2);
              uVar4 = lib_table_u16_at_index(0x3336);
              uVar5 = fuel_start_time_ctr;
              uVar6 = fuel_start_time_ctr;
              if (uVar4 == uVar6 || uVar4 < uVar5) {
                fuel_start_class = 0x60;
                uVar5 = fuel_start_flags_clear();
              }
              else {
                fuel_start_class = 0x50;
                uVar5 = fuel_start_flags_clear();
                uVar6 = DAT_00fd40;
                DAT_00fd40 = uVar6 | 0x4000;
              }
            }
            else {
              uVar6 = immo_status_word;
              if ((uVar6 & 0x80) == 0) {
                uVar6 = DAT_00fd40;
                DAT_00fd40 = uVar6 & 0xefff;
              }
              else {
                fuel_start_class = 0x40;
                fuel_start_flags_clear();
                uVar5 = DAT_00fd40;
                DAT_00fd40 = uVar5 | 0x2000;
                uVar6 = lib_table_u16_at_index(0x3314);
                if (fuel_start_cl_time_offs < uVar6) {
                  uVar6 = uVar6 - fuel_start_cl_time_offs;
                }
                else {
                  uVar6 = 0;
                }
                bVar1 = eng_speed_rpm32;
                uVar5 = (ushort)bVar1;
                if (((((fuel_start_cond_rpm_lo < bVar1) && (bVar1 < fuel_start_cond_rpm_hi)) &&
                     (bVar1 = sens_map, fuel_start_cond_map_lo < bVar1)) &&
                    (bVar1 = sens_map, bVar1 < fuel_start_cond_map_hi)) &&
                   (((uVar4 = eng_throttle_flags, (uVar4 & 0x800) == 0 && ((cfg_opt_013b & 8) != 0))
                    || (uVar5 = cfg_opt_013b & 0xff08, (cfg_opt_013b & 8) == 0)))) {
                  bVar1 = crank_phase_test_flags_b;
                  if ((((bVar1 & 0x10) != 0) && (uVar4 = immo_status_word, (uVar4 & 1) != 0)) ||
                     ((bVar1 & 0x10) == 0)) {
                    uVar4 = out_dash_src_flag;
                    if ((uVar4 & 0x80) != 0) {
                      uVar4 = fuel_start_time_ctr;
                      uVar3 = fuel_start_time_ctr;
                      if (uVar6 == uVar3 || uVar6 < uVar4) {
                        return uVar5;
                      }
                    }
                    uVar6 = DAT_00fd40;
                    DAT_00fd40 = uVar6 | 0x1000;
                  }
                }
              }
            }
          }
          else {
            fuel_start_class = 0x30;
            uVar5 = fuel_start_flags_clear();
            uVar6 = fuel_start_flags;
            fuel_start_flags = uVar6 | 1;
          }
        }
        else {
          fuel_start_class = 0x20;
          uVar5 = fuel_start_flags_clear();
          uVar6 = DAT_00fd40;
          DAT_00fd40 = uVar6 | 0x8000;
        }
      }
      else {
        fuel_start_class = 0x10;
        uVar5 = fuel_start_flags_clear();
        uVar6 = fuel_start_flags;
        fuel_start_flags = uVar6 | 2;
      }
    }
  }
  else {
    fuel_start_class = 0x60;
    uVar5 = fuel_start_flags_clear();
  }
  return uVar5;
}



//////// fuel_afterstart_idle_air @ 137b70  size 464
// callers: 12d18e

/* [med/b31] [med/fuel] after-start idle air term = curve[coolant/time] x E1F0 */

short fuel_afterstart_idle_air(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd1e;
  if ((uVar3 & 0x20) == 0) {
    uVar3 = fuel_start_flags;
    if (((uVar3 & 1) != 0) && (uVar3 = immo_status_word, (uVar3 & 0x80) == 0)) {
      if ((fuel_options & 0x80) == 0) {
        uVar2 = sens_coolant;
        uVar3 = lib_interp1d_u8_equidistant(0x1af1,0x5dad,uVar2);
        bVar1 = fuel_afterstart_idle_air_wt;
        return (uVar3 & 0xff) * (ushort)bVar1;
      }
      bVar1 = sens_coolant_at_start;
      if (ign_afterstart_ect_thr < bVar1) {
        uVar2 = fuel_start_time_div16;
        uVar3 = lib_interp1d_u8_equidistant(0x1b02,0x5dad,uVar2);
        bVar1 = fuel_afterstart_idle_air_wt;
        return (uVar3 & 0xff) * (ushort)bVar1;
      }
      uVar2 = fuel_start_time_div32;
      uVar3 = lib_interp1d_u8_equidistant(0x1b13,0x5dad,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    if ((fuel_options & 0x80) == 0) {
      uVar2 = sens_coolant;
      uVar3 = lib_interp1d_u8_equidistant(0x1a8b,0x5dad,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      uVar2 = fuel_start_time_div16;
      uVar3 = lib_interp1d_u8_equidistant((short)&fuel_afterstart_air_curve_a,0x5dad,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    uVar2 = fuel_start_time_div32;
    uVar3 = lib_interp1d_u8_equidistant(0x1aad,0x5dad,uVar2);
    bVar1 = fuel_afterstart_idle_air_wt;
    return (uVar3 & 0xff) * (ushort)bVar1;
  }
  uVar3 = fuel_start_flags;
  if (((uVar3 & 1) != 0) && (uVar3 = immo_status_word, (uVar3 & 0x80) == 0)) {
    if ((fuel_options & 0x80) == 0) {
      uVar2 = sens_coolant;
      uVar3 = lib_interp1d_u8_equidistant(0x1b24,0x5dad,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      uVar2 = fuel_start_time_div16;
      uVar3 = lib_interp1d_u8_equidistant(0x1b35,0x5dad,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    uVar2 = fuel_start_time_div32;
    uVar3 = lib_interp1d_u8_equidistant(0x1b46,0x5dad,uVar2);
    bVar1 = fuel_afterstart_idle_air_wt;
    return (uVar3 & 0xff) * (ushort)bVar1;
  }
  if ((fuel_options & 0x80) == 0) {
    uVar2 = sens_coolant;
    uVar3 = lib_interp1d_u8_equidistant(0x1abe,0x5dad,uVar2);
    bVar1 = fuel_afterstart_idle_air_wt;
    return (uVar3 & 0xff) * (ushort)bVar1;
  }
  bVar1 = sens_coolant_at_start;
  if (ign_afterstart_ect_thr < bVar1) {
    uVar2 = fuel_start_time_div16;
    uVar3 = lib_interp1d_u8_equidistant(0x1acf,0x5dad,uVar2);
    bVar1 = fuel_afterstart_idle_air_wt;
    return (uVar3 & 0xff) * (ushort)bVar1;
  }
  uVar2 = fuel_start_time_div32;
  uVar3 = lib_interp1d_u8_equidistant(0x1ae0,0x5dad,uVar2);
  bVar1 = fuel_afterstart_idle_air_wt;
  return (uVar3 & 0xff) * (ushort)bVar1;
}



//////// fuel_afterstart_idle_spark @ 137d40  size 170
// callers: 12e1f6

/* [med/b31] [med/fuel] after-start idle spark term = curve x (E1EC+1)>>8 */

ushort fuel_afterstart_idle_spark(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  ushort in_r4;
  ushort uVar4;
  
  cVar3 = fuel_afterstart_idle_spark_wt;
  if (cVar3 == '\0') {
    return in_r4 & 0xff00;
  }
  uVar4 = DAT_00fd1e;
  if ((uVar4 & 0x20) == 0) {
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      uVar2 = fuel_start_time_div16;
      uVar4 = lib_interp1d_u8_equidistant((short)&fuel_afterstart_spark_curve_a,0x5dad,uVar2);
      bVar1 = fuel_afterstart_idle_spark_wt;
      return (uVar4 & 0xff) * (bVar1 + 1) >> 8;
    }
    uVar2 = fuel_start_time_div32;
    uVar4 = lib_interp1d_u8_equidistant(0x1bc9,0x5dad,uVar2);
    bVar1 = fuel_afterstart_idle_spark_wt;
    return (uVar4 & 0xff) * (bVar1 + 1) >> 8;
  }
  bVar1 = sens_coolant_at_start;
  if (ign_afterstart_ect_thr < bVar1) {
    uVar2 = fuel_start_time_div16;
    uVar4 = lib_interp1d_u8_equidistant(0x1bb8,0x5dad,uVar2);
    bVar1 = fuel_afterstart_idle_spark_wt;
    return (uVar4 & 0xff) * (bVar1 + 1) >> 8;
  }
  uVar2 = fuel_start_time_div32;
  uVar4 = lib_interp1d_u8_equidistant(0x1bda,0x5dad,uVar2);
  bVar1 = fuel_afterstart_idle_spark_wt;
  return (uVar4 & 0xff) * (bVar1 + 1) >> 8;
}



//////// fuel_afterstart_idle_term @ 137dea  size 232
// callers: 12df74

/* [med/b31] [med/fuel] after-start idle fuel/target term by FD46 class and fuel_options.7 */

undefined1 fuel_afterstart_idle_term(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = DAT_00fd1e;
  if ((uVar2 & 0x20) == 0) {
    uVar2 = fuel_start_flags;
    if ((uVar2 & 2) != 0) {
      return DAT_109ba1;
    }
    uVar2 = DAT_00fd40;
    if ((((uVar2 & 0x8000) == 0) && (uVar2 = fuel_start_flags, (uVar2 & 1) == 0)) &&
       (uVar2 = DAT_00fd40, (uVar2 & 0x2000) == 0)) {
      uVar2 = DAT_00fd40;
      if ((uVar2 & 0x4000) == 0) {
        return 0;
      }
      bVar1 = sens_coolant_at_start;
      if (ign_afterstart_ect_thr < bVar1) {
        return DAT_109b59;
      }
      return DAT_109b7d;
    }
    if ((fuel_options & 0x80) == 0) {
      return DAT_109b57;
    }
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      uVar3 = fuel_start_time_div16;
      uVar3 = lib_interp1d_u8_equidistant(0x1b5b,0x5dad,uVar3);
      return uVar3;
    }
    uVar3 = fuel_start_time_div32;
    uVar3 = lib_interp1d_u8_equidistant(0x1b7f,0x5dad,uVar3);
    return uVar3;
  }
  uVar2 = fuel_start_flags;
  if ((uVar2 & 2) != 0) {
    return DAT_109ba2;
  }
  uVar2 = DAT_00fd40;
  if ((((uVar2 & 0x8000) == 0) && (uVar2 = fuel_start_flags, (uVar2 & 1) == 0)) &&
     (uVar2 = DAT_00fd40, (uVar2 & 0x2000) == 0)) {
    uVar2 = DAT_00fd40;
    if ((uVar2 & 0x4000) == 0) {
      return 0;
    }
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      return DAT_109b5a;
    }
    return DAT_109b7e;
  }
  if ((fuel_options & 0x80) == 0) {
    return DAT_109b58;
  }
  bVar1 = sens_coolant_at_start;
  if (ign_afterstart_ect_thr < bVar1) {
    uVar3 = fuel_start_time_div16;
    uVar3 = lib_interp1d_u8_equidistant(0x1b6c,0x5dad,uVar3);
    return uVar3;
  }
  uVar3 = fuel_start_time_div32;
  uVar3 = lib_interp1d_u8_equidistant(0x1b90,0x5dad,uVar3);
  return uVar3;
}



//////// fuel_start_flags_clear @ 137ed2  size 16
// callers: 137982 137668

/* [high/b31] [high/fuel] clear FD46 start-class bits 0..6 */

void fuel_start_flags_clear(void)

{
  ushort uVar1;
  
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfffb;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0x7fff;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfffe;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xefff;
  uVar1 = DAT_00fd40;
  DAT_00fd40 = uVar1 & 0xbfff;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfffd;
  return;
}



//////// cool_sm_init_a @ 137ee2  size 6
// callers: 12c3ca

/* [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) */

void cool_sm_init_a(void)

{
  cool_sm_reset();
  return;
}



//////// cool_sm_init_b @ 137ee8  size 6
// callers: 12c4ac

/* [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) */

void cool_sm_init_b(void)

{
  cool_sm_reset();
  return;
}



//////// cool_sm_init_c @ 137eee  size 6
// callers: 12c516

/* [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) */

void cool_sm_init_c(void)

{
  cool_sm_reset();
  return;
}



//////// cool_sm_init_d @ 137ef4  size 6
// callers: 12c5e8

/* [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) */

void cool_sm_init_d(void)

{
  cool_sm_reset();
  return;
}



//////// cool_sm_clear_fdd4_12 @ 137efa  size 4
// callers: 138da6

/* [high/b31] [high/out] clear FDD4.12 request bit */

void cool_sm_clear_fdd4_12(void)

{
  ushort uVar1;
  
  uVar1 = dtc_ff_control_word;
  dtc_ff_control_word = uVar1 & 0xefff;
  return;
}



//////// cool_output_ramp_sm @ 137efe  size 698
// callers: 1393f4

/* [med/b31] [med/out] 16ms coolant-input/output-ramp SM; P2.8 debounce, E4E4 duty, E1F2 ramp */

ushort cool_output_ramp_sm(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  undefined1 uVar8;
  ushort uVar9;
  
  uVar5 = io_p2_debounced;
  uVar9 = eng_throttle_flags;
  eng_throttle_flags = uVar9 & 0xfff7 | ((uVar5 & 0x100) >> 8) << 3;
  bVar2 = sens_coolant;
  if (bVar2 < cool_sm_coolant_thr) {
    uVar9 = fuel_start_flags;
    fuel_start_flags = uVar9 & 0xfff7;
  }
  else {
    uVar5 = eng_throttle_flags;
    uVar9 = fuel_start_flags;
    fuel_start_flags = uVar9 & 0xfff7 | uVar5 & 8;
  }
  uVar9 = fuel_start_flags;
  if ((uVar9 & 8) == 0) {
    uVar9 = fuel_start_flags;
    if ((uVar9 & 0x10) == 0) {
      cool_in_code = 3;
    }
    else {
      cool_in_code = 2;
    }
  }
  else {
    uVar9 = fuel_start_flags;
    if ((uVar9 & 0x10) == 0) {
      cool_in_code = 0;
    }
    else {
      cool_in_code = 1;
    }
  }
  uVar9 = fuel_start_flags;
  uVar5 = fuel_start_flags;
  fuel_start_flags = uVar5 & 0xffef | ((uVar9 & 8) >> 3) << 4;
  sVar4 = cool_in_code;
  if (sVar4 == 0) {
    cVar1 = cool_timer3;
    if (cVar1 == '\0') {
      cool_timer2 = DAT_109bf9;
      uVar9 = DAT_00fd4a;
      if ((uVar9 & 0x800) == 0) {
        cool_out_duty = (ushort)DAT_109bf3 << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109bf6 << 6;
      }
    }
    else {
      cool_timer3 = 0;
      uVar9 = DAT_00fd4a;
      if ((uVar9 & 0x800) == 0) {
        cool_out_duty = (ushort)DAT_109bf4 << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109bf7 << 6;
      }
    }
    uVar9 = DAT_00fd1e;
    if ((uVar9 & 0x20) == 0) {
      idle_up_e1f1 = DAT_109bee;
    }
    else {
      idle_up_e1f1 = DAT_109bef;
    }
  }
  else if (sVar4 == 1) {
    cVar1 = cool_timer2;
    if (cVar1 == '\0') {
      uVar9 = DAT_00fd4a;
      if ((uVar9 & 0x800) == 0) {
        cool_out_duty = (ushort)DAT_109bf4 << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109bf7 << 6;
      }
    }
    else {
      uVar9 = DAT_00fd4a;
      if ((uVar9 & 0x800) == 0) {
        cool_out_duty = (ushort)DAT_109bf3 << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109bf6 << 6;
      }
    }
    uVar9 = DAT_00fd1e;
    if ((uVar9 & 0x20) == 0) {
      idle_up_e1f1 = DAT_109bee;
    }
    else {
      idle_up_e1f1 = DAT_109bef;
    }
  }
  else if (sVar4 == 3) {
    cVar1 = cool_timer3;
    if (cVar1 == '\0') {
      cool_out_duty = 0;
    }
    else {
      uVar9 = DAT_00fd4a;
      if ((uVar9 & 0x800) == 0) {
        cool_out_duty = (ushort)DAT_109bf5 << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109bf8 << 6;
      }
    }
    cVar1 = DAT_00e018;
    if ((cVar1 == '\0') && (cVar1 = idle_up_e1f1, cVar1 != '\0')) {
      uVar8 = lib_sub_u8_floor0(cVar1,DAT_109bf0);
      idle_up_e1f1 = uVar8;
      DAT_00e018 = DAT_109bf2;
    }
  }
  else if (sVar4 == 2) {
    cVar1 = cool_timer2;
    if (cVar1 != '\0') {
      cool_timer2 = 0;
    }
    cool_timer3 = DAT_109bfa;
    uVar9 = DAT_00fd4a;
    if ((uVar9 & 0x800) == 0) {
      cool_out_duty = (ushort)DAT_109bf5 << 6;
    }
    else {
      cool_out_duty = (ushort)DAT_109bf8 << 6;
    }
    DAT_00e018 = DAT_109bf1;
  }
  cVar1 = cool_timer3;
  if (cVar1 != '\0') {
    cool_timer3 = cVar1 + -1;
  }
  cVar1 = cool_timer2;
  if (cVar1 != '\0') {
    cool_timer2 = cVar1 + -1;
  }
  cVar1 = idle_up_e1f1;
  if (cVar1 != '\0') {
    uVar8 = sens_coolant;
    uVar8 = lib_interp1d_u8_equidistant(0x1bfc,0x5dac,uVar8);
    cool_target = uVar8;
  }
  sVar4 = cool_ramp_state;
  if (sVar4 == 0) {
    cVar1 = idle_up_e1f1;
    if (cVar1 != '\0') {
      cVar1 = cool_target;
      if (cVar1 == '\0') {
        cool_ramp_state = 2;
      }
      else {
        cool_ramp_state = 1;
        cool_ramp_tick = 0;
      }
    }
  }
  else if (sVar4 == 1) {
    cVar1 = idle_up_e1f1;
    if (cVar1 == '\0') {
      cool_ramp_state = 3;
      cool_ramp_tick = 0;
    }
    else {
      bVar2 = ign_idle_adv_sub;
      bVar3 = cool_target;
      if (bVar3 <= bVar2) {
        cool_ramp_state = 2;
      }
    }
  }
  else if (sVar4 == 2) {
    cVar1 = idle_up_e1f1;
    if (cVar1 == '\0') {
      cVar1 = ign_idle_adv_sub;
      if (cVar1 == '\0') {
        cool_ramp_state = 0;
      }
      else {
        cool_ramp_state = 3;
        cool_ramp_tick = 0;
      }
    }
  }
  else if (sVar4 == 3) {
    cVar1 = idle_up_e1f1;
    if (cVar1 == '\0') {
      cVar1 = ign_idle_adv_sub;
      if (cVar1 == '\0') {
        cool_ramp_state = 0;
      }
    }
    else {
      cool_ramp_state = 1;
      cool_ramp_tick = 0;
    }
  }
  uVar9 = cool_ramp_state;
  if (uVar9 == 1) {
    cVar1 = cool_ramp_tick;
    if (cVar1 != '\0') {
      cool_ramp_tick = cVar1 + -1;
    }
    bVar2 = cool_ramp_tick;
    uVar9 = (ushort)bVar2;
    if (bVar2 == 0) {
      cVar1 = ign_idle_adv_sub;
      ign_idle_adv_sub = cVar1 + '\x01';
      cool_ramp_tick = cool_ramp_tick_reload;
    }
  }
  else if (uVar9 == 2) {
    bVar2 = cool_target;
    uVar9 = (ushort)bVar2;
    ign_idle_adv_sub = bVar2;
  }
  else if (uVar9 == 3) {
    cVar1 = cool_ramp_tick;
    if (cVar1 != '\0') {
      cool_ramp_tick = cVar1 + -1;
    }
    bVar2 = cool_ramp_tick;
    uVar9 = (ushort)bVar2;
    if (bVar2 == 0) {
      cVar1 = ign_idle_adv_sub;
      ign_idle_adv_sub = cVar1 + -1;
      cool_ramp_tick = cool_ramp_tick_reload;
    }
  }
  uVar5 = eng_throttle_flags;
  if ((uVar5 & 8) != 0) {
    uVar5 = dtc_ff_control_word;
    dtc_ff_control_word = uVar5 | 0x1000;
  }
  uVar6 = status_fd7a;
  uVar7 = dtc_ff_control_word;
  uVar5 = status_fd7a;
  status_fd7a = uVar5 & 0xfff7 | ((uVar7 & 0x1000) >> 0xc) << 3;
  return uVar9;
}


