
//////// ign_antijerk_filt_reset @ 12c42a  size 10
// callers: 12baa0

/* [med/b23] reset anti-jerk RPM filter E386 = E43E */

void ign_antijerk_filt_reset(void)

{
  undefined2 uVar1;
  
  uVar1 = crank_rpm_x8;
  ign_antijerk_rpm_filt = uVar1;
  return;
}



//////// os_overrun_dashpot_eval @ 12c434  size 168
// callers: 1388cc

/* [med/b24] [med/os] 16ms: maintains FD28 overrun/dashpot-enable flags from RPM/MAP/coolant and MAP
   prediction */

byte os_overrun_dashpot_eval(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  byte in_RL5;
  byte extraout_RL5;
  
  uVar3 = DAT_00fd28;
  DAT_00fd28 = uVar3 & 0xefff;
  uVar3 = DAT_00fd28;
  if ((uVar3 & 0x80) == 0) {
    uVar3 = DAT_00fd28;
    DAT_00fd28 = uVar3 & 0xefff;
    DAT_00e05f = DAT_108f70;
  }
  else {
    uVar3 = DAT_00fd28;
    if (((uVar3 & 0x2000) == 0) ||
       ((uVar3 = flags_fd16, (uVar3 & 0x400) != 0 && ((cfg_opt_0339 & 0x20) != 0)))) {
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 & 0xefff;
    }
    else {
      uVar3 = DAT_00fd22;
      if ((uVar3 & 1) == 0) {
        uVar3 = DAT_00fd28;
        DAT_00fd28 = uVar3 | 0x1000;
      }
      else {
        cVar1 = DAT_00e05f;
        if (cVar1 == '\0') {
          uVar3 = DAT_00fd28;
          DAT_00fd28 = uVar3 | 0x1000;
        }
      }
    }
  }
  uVar3 = DAT_00fd28;
  if ((uVar3 & 0x40) != 0) {
    bVar4 = trans_gear_index;
    in_RL5 = *(byte *)((uint3)bVar4 + 0x108f49);
    bVar4 = eng_speed_rpm32;
    if ((((in_RL5 < bVar4) && (bVar4 = sens_coolant, DAT_108f50 < bVar4)) &&
        ((uVar3 = flags_fd16, (uVar3 & 0x400) == 0 || (in_RL5 = cfg_opt_0339 & 0x20, in_RL5 == 0))))
       && (uVar3 = DAT_00fd24, (uVar3 & 0x100) == 0)) {
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 | 0x400;
      uVar3 = eng_throttle_flags;
      if (((((uVar3 & 0x20) == 0) && (bVar4 = sens_map, DAT_108f51 < bVar4)) && (bVar4 < DAT_108f52)
          ) && (uVar3 = crank_rpm, uVar3 < DAT_10a78c)) {
        uVar2 = load_map_pred;
        uVar3 = load_pred_filt_fast;
        bVar4 = lib_absdiff_u8(uVar2,uVar3 >> 8);
        in_RL5 = extraout_RL5;
        if (bVar4 < DAT_108f53) {
          uVar3 = DAT_00fd28;
          DAT_00fd28 = uVar3 | 0x800;
          return extraout_RL5;
        }
      }
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 & 0xf7ff;
      return in_RL5;
    }
  }
  uVar3 = DAT_00fd28;
  DAT_00fd28 = uVar3 & 0xfbff;
  uVar3 = DAT_00fd28;
  DAT_00fd28 = uVar3 & 0xf7ff;
  return in_RL5;
}



//////// ign_retard_evt_reset @ 12c4dc  size 16
// callers: 12c9d6

/* [high/b24] [high/ignition] resets event-retard outputs E114/E115 and FD2A bit0 */

void ign_retard_evt_reset(void)

{
  ushort uVar1;
  
  ign_retard_evt_fd20_4 = 0;
  DAT_00e115 = 0;
  DAT_00e114 = 0;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xfffe;
  return;
}



//////// ign_retard_terms_calc @ 12c4ec  size 724
// callers: 13866a

/* [med/ignition] event/closed-throttle retards E10D,E10E,E10F,E110,E111 */

void ign_retard_terms_calc(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  byte bVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar6 = flags_fd1e;
  if ((((uVar6 & 0x8000) == 0) || (bVar4 = eng_speed_rpm32, DAT_1090b6 <= bVar4)) ||
     (bVar4 = sens_map, DAT_1090b5 <= bVar4)) {
    uVar6 = DAT_00fd2a;
    DAT_00fd2a = uVar6 & 0xfffe;
    ign_retard_evt_fd1e_f = 0;
  }
  else {
    uVar6 = DAT_00fd2a;
    if ((uVar6 & 1) == 0) {
      uVar6 = lib_interp1d_u8_equidistant(0x10ac,0x5ac2,bVar4);
      uVar6 = uVar6 & 0xff;
      uVar5 = DAT_00fd72;
      if ((uVar5 & 0x400) != 0) {
        uVar6 = uVar6 - DAT_1090b7;
      }
      if ((short)uVar6 < 0x100) {
        if ((short)uVar6 < 0) {
          uVar6 = 0;
        }
      }
      else {
        uVar6 = 0xff;
      }
      DAT_00e112 = (char)uVar6;
      uVar6 = DAT_00fd2a;
      DAT_00fd2a = uVar6 | 1;
      DAT_00e113 = 0xff;
    }
    else {
      uVar2 = DAT_00e113;
      uVar2 = lib_sub_u8_floor0(uVar2,DAT_1090b8);
      DAT_00e113 = uVar2;
    }
    bVar4 = DAT_00e112;
    bVar1 = DAT_00e113;
    ign_retard_evt_fd1e_f = (char)((ushort)bVar4 * (ushort)bVar1 >> 8);
  }
  uVar6 = eng_throttle_flags;
  if ((((uVar6 & 0x20) == 0) || (bVar4 = vss_nv_ratio, DAT_1090d0 < bVar4)) ||
     ((bVar4 = sens_map, DAT_1090cd <= bVar4 && (uVar6 = DAT_00fd28, (uVar6 & 0x40) != 0)))) {
    uVar2 = DAT_00e114;
    uVar2 = lib_sub_u8_floor0(uVar2,DAT_1090cf);
    DAT_00e114 = uVar2;
  }
  else {
    uVar2 = DAT_00e114;
    uVar2 = lib_add_u8_sat(uVar2,DAT_1090ce);
    DAT_00e114 = uVar2;
  }
  ign_retard_closed_throttle = 0;
  cVar3 = DAT_00e114;
  if (cVar3 != '\0') {
    lib_axis_save_x();
    uVar6 = lib_interp1d_u8(0x10b9);
    uVar2 = load_map_rel;
    uVar5 = lib_interp1d_u8_equidistant(0x10d1,0x5ac2,uVar2);
    bVar4 = DAT_00e114;
    ign_retard_closed_throttle =
         (char)((ushort)bVar4 * ((short)((uVar5 & 0xff) * (uVar6 & 0xff)) >> 8 & 0xffU) >> 8);
  }
  bVar4 = DAT_00e115;
  uVar6 = (ushort)bVar4;
  uVar5 = fuel_cut_flags;
  if (((uVar5 & 0x40) == 0) || (bVar4 = eng_speed_rpm32, DAT_1090f0 <= bVar4)) {
    if (uVar6 != 0) {
      uVar2 = DAT_00e116;
      cVar3 = lib_sub_u8_floor0(uVar2,1);
      DAT_00e116 = cVar3;
      if (cVar3 == '\0') {
        DAT_00e116 = DAT_1090ef;
        uVar6 = uVar6 - DAT_1090ee;
      }
    }
  }
  else {
    uVar2 = lib_add_u8_sat(bVar4,bVar4);
    DAT_00e2ab = uVar2;
    uVar6 = eng_throttle_flags;
    if ((uVar6 & 1) == 0) {
      DAT_00e116 = DAT_1090ec;
      uVar6 = lib_interp1d_u8_equidistant(0x10da,0x5ac2,uVar2);
      uVar6 = uVar6 & 0xff;
    }
    else {
      DAT_00e116 = DAT_1090ed;
      uVar6 = lib_interp1d_u8_equidistant(0x10e3,0x5ac2,uVar2);
      uVar6 = uVar6 & 0xff;
    }
  }
  if ((short)uVar6 < 1) {
    ign_retard_evt_fd20_6 = 0;
    uVar6 = 0;
  }
  else {
    uVar2 = load_map_rel;
    uVar5 = lib_interp1d_u8_equidistant(0x10d1,0x5ac2,uVar2);
    ign_retard_evt_fd20_6 = (char)((uVar5 & 0xff) * uVar6 >> 8);
  }
  DAT_00e115 = (char)uVar6;
  uVar6 = fuel_cut_flags;
  fuel_cut_flags = uVar6 & 0xffbf;
  bVar4 = ign_retard_evt_fd20_4;
  uVar6 = (ushort)bVar4;
  bVar4 = idle_target_rpm32;
  bVar1 = eng_speed_rpm32;
  if ((short)(ushort)bVar1 < (short)((ushort)bVar4 + (short)DAT_1090f5)) {
    DAT_00e117 = 0;
    uVar6 = 0;
  }
  else {
    uVar5 = eng_throttle_flags;
    if ((uVar5 & 1) == 0) {
      uVar5 = fuel_cut_flags;
      if ((uVar5 & 0x10) == 0) {
        if (uVar6 != 0) {
          uVar2 = DAT_00e117;
          cVar3 = lib_sub_u8_floor0(uVar2,1);
          DAT_00e117 = cVar3;
          if (cVar3 == '\0') {
            DAT_00e117 = DAT_1090f3;
            uVar6 = uVar6 - DAT_1090f2;
            if ((short)uVar6 < 0) {
              uVar6 = 0;
            }
          }
        }
      }
      else {
        DAT_00e117 = DAT_1090f1;
        uVar6 = (ushort)DAT_1090f4;
      }
    }
  }
  ign_retard_evt_fd20_4 = (char)uVar6;
  uVar6 = fuel_cut_flags;
  fuel_cut_flags = uVar6 & 0xffef;
  bVar4 = vss_nv_ratio;
  if (((DAT_1090f6 < bVar4) && (bVar4 < DAT_1090f7)) && (bVar4 = sens_coolant, DAT_1090f8 < bVar4))
  {
    lib_axis_save_x();
    uVar2 = load_map_pred;
    uVar6 = load_map_pred_filt;
    uVar2 = lib_sub_u8_floor0(uVar2,uVar6 >> 8);
    DAT_00e2aa = uVar2;
    bVar4 = lib_interp1d_u8(0x110d);
    uVar6 = lib_interp1d_u8(0x10f9);
    uVar5 = lib_interp1d_u8_equidistant(0x1121,0x5ac3,uVar2);
    if ((byte)((uVar6 & 0xff) * (uVar5 & 0xff) >> 8) < bVar4) {
      uVar6 = lib_interp1d_u8(0x10f9);
      uVar5 = lib_interp1d_u8_equidistant(0x1121,0x5ac3,uVar2,uVar6 & 0xff);
      uVar2 = (undefined1)((uVar6 & 0xff) * (uVar5 & 0xff) >> 8);
    }
    else {
      uVar2 = lib_interp1d_u8(0x110d);
    }
    ign_retard_e282 = uVar2;
  }
  else {
    ign_retard_e282 = 0;
  }
  return;
}



//////// os_worker_list_a @ 12c7c0  size 226
// callers: 128baa

/* [high/b24] [high/os] fixed-order dispatcher calling ~56 subsystem workers */

void os_worker_list_a(void)

{
  dtc2_cycle_maturation();
  out_stage_diag_init();
  dtc_set_status();
  cool_sm_init_a();
  idle_aux_load_clear_a();
  ign_altmap_input_reset();
  ac_module_reset();
  lam_adapt_reset();
  lam_purge_keyon();
  crank_phase_test_keyon();
  ign_transient_reset_wrap1();
  immo_init_reset();
  immo_challenge_gen();
  immo_alt_init_lock();
  extmod_enable();
  pump_keyon_prime();
  crank_run_reinit();
  ign_blend_state_reset();
  idle_target_rpm_call();
  idle_wrap_12de1c_a();
  idle_disable();
  idle_worker_a();
  crank_sync_reset_thunk1();
  inj_output_test_apply();
  lam_reset_wrap_13001a();
  lam_poweron_reset_flags();
  load_model_reset_thunk2();
  crank_sync_reset_thunk1();
  aux_mode_init_a();
  crank_sync_flags_reset();
  load_baro_reset();
  batt_adapt_out_recalc2();
  lam_cl_reset();
  vss_state_reset();
  vss_aux_chan_enable();
  start_feature_gate_e009();
  crank_accel_b_reset_hook1();
  kwp_comm_control_reset();
  diag_clear_sensor_window();
  dtc_monitor_init_entry();
  diag_mon_e_reset_alias2();
  diag_catmon_reset_entry_b();
  diag_mon_d_reset_alias2();
  lam_adapt_reset_alias2();
  diag_mon_c_reset_alias2();
  diag_mon_a_reset_alias2();
  crank_accel_a_reset_hook1();
  lamp_coolant_keyon();
  dtc_status_array_clear();
  ign_altmode_arm();
  ign_altmode_reset_trampoline2();
  ign_idlecorr_reset_a();
  fuel_wallfilm_poweron();
  inj_prime_fire_poweron();
  knk_adapt_store_wrap2();
  out_pwm3_gauge_reset1();
  return;
}



//////// os_worker_list_b @ 12c8a2  size 106
// callers: 128baa

/* [high/b24] [high/os] second worker dispatcher (~26 functions incl dtc_monitor) */

void os_worker_list_b(void)

{
  diag_act_check_abort();
  restart_counter_init();
  fuel_enrich_release_vote();
  lam_purge_keyoff();
  pump_handler_powerdown2();
  cool_sm_init_b();
  idle_aux_load_clear_b();
  stub_empty_128f72();
  idle_wrap_12de1c_b();
  idle_worker_b();
  inj_force_off_wrap();
  lam_reset_wrap_130020();
  crank_sync_reset_thunk2();
  fan_keyoff_hold();
  immo_comm_request();
  immo_alt_init_wait();
  vss_clear_fd50_6();
  inj_clear_common_pulse();
  dtc_monitor();
  diag_set_mode_fd48_200();
  dtc_clear_fd74_bit3();
  inj_seq_init_c();
  diag_clear_fd16_b3();
  extmod_activate();
  ign_altin_apply_13dba6();
  out_p85_enable_on();
  return;
}



//////// init_modules_list1 @ 12c90c  size 186
// callers: 128ae4

/* [med/os] calls ~42 module init functions */

void init_modules_list1(void)

{
  immo_key_on_manager();
  immo_auth_task();
  ign_run_state_reset();
  ac_module_init();
  pwr_relay_mode_init();
  pump_handler_powerdown();
  batt_adapt_out_recalc1();
  sens_temp_reset_pair();
  out_pwm3_gauge_init();
  load_map_init();
  os_nop_stub_13c65c();
  restart_coolant_capture_deferred();
  fan_init();
  extmod_config_load();
  lam_adapt_init_nop();
  os_init_stub_12638e();
  idle_init_12de1c();
  idle_disable_2();
  idle_init();
  ign_base_advance_init();
  stub_ret_130000();
  lam_init_stub1();
  lam_init_stub2();
  load_init_capture_state();
  ign_altin_apply_118bae();
  crank_sync_reset_thunk3();
  cool_sm_init_c();
  aux_mode_init_stub();
  os_stub_ret_1392d8();
  fuel_inj_nop1();
  fuel_warmup_alt_reset();
  vss_network_init();
  load_lowflag_init();
  os_init_stub_nop2();
  lam_rear_reset();
  dtc_clear_heal_timer();
  fuel_inj_nop2();
  out_stage_fault_publish();
  knk_window_cal_load();
  os_init_stub_nop();
  inj_seq_init_a();
  vss_aux_init();
  diag_set_warmup_init();
  ign_altmode_reset_trampoline1();
  diag_poweron_count_inc();
  knk_adapt_store_wrap();
  return;
}



//////// os_wrap_128eac @ 12c9c6  size 6
// callers: 1296fc

/* [high/b24] [high/os] thin wrapper calling FUN_128EAC */

void os_wrap_128eac(void)

{
  pump_handler_run();
  return;
}



//////// os_wrap_128ada_1377ac @ 12c9cc  size 10
// callers: 129d82

/* [high/b24] [high/os] wrapper calling FUN_128ADA then FUN_1377AC */

void os_wrap_128ada_1377ac(void)

{
  pwr_hook_12ff0e();
  restart_mode_select();
  return;
}



//////// init_modules_list2 @ 12c9d6  size 174
// callers: 129d82 128ae4

/* [med/os] calls ~42 module reset functions (also from 0x129D82) */

void init_modules_list2(void)

{
  crank_stop_handler();
  fuel_inj_reset_tail();
  cool_sm_init_d();
  idle_aux_load_clear_c();
  ac_module_reset2();
  lam_adapt_reset2();
  crank_phase_test_init();
  lam_purge_init();
  ign_transient_reset_wrap2();
  crank_run_reinit_outputs();
  extmod_timer_preset();
  fuel_start_reset();
  ign_crank_mode_init();
  idle_target_rpm_call2();
  idle_reset_12de1c();
  ign_antijerk_flags_reset();
  ign_retard_evt_reset();
  inj_clear_pulses();
  lam_reset_with_timer();
  lam_heater_reset_both();
  load_model_reset_thunk1();
  idle_decel_reset_entry();
  restart_factor_arm();
  aux_mode_init_b();
  crank_stall_timeout_init();
  fuel_inj_reset_pw();
  inj_prime_reset_and_fire();
  knk_full_reset();
  vss_gear_reset();
  crank_accel_b_reset_hook2();
  diag_mon_e_reset_alias1();
  diag_catmon_reset_entry_a();
  diag_mon_d_reset_alias1();
  lam_adapt_reset_alias1();
  diag_mon_c_reset_alias1();
  diag_mon_a_reset_alias1();
  fuel_wallfilm_init();
  crank_accel_a_reset_hook2();
  inj_seq_init_b();
  ign_altmode_reset_trampoline3();
  ign_idlecorr_reset_b();
  batt_adapt_out_recalc3();
  out_pwm3_gauge_reset2();
  return;
}



//////// os_wrap_128ed2 @ 12ca84  size 12
// callers: 138272 138100 137ce8

/* [high/b24] [high/os] thin wrapper forwarding arg to FUN_128ED2 */

void os_wrap_128ed2(undefined2 param_1)

{
  pump_prime_req_latch(param_1);
  return;
}



//////// os_dispatch_group_a @ 12ca90  size 36
// callers: 138272 13829c 138100

/* [high/b24] [high/os] dispatcher calling 6 handlers (event/mode id) */

void os_dispatch_group_a(undefined2 param_1)

{
  idle_batt_adapt_reset();
  dtc_env_clear(param_1);
  crank_phase_stats_clear(param_1);
  immo_seed_init();
  immo_secret_shadow_init();
  immo_auth_count_reset();
  return;
}



//////// os_dispatch_group_b @ 12cab4  size 72
// callers: 138138 138272 13829c 138100

/* [high/b24] [high/os] dispatcher calling 11 handlers, ends dtc_build_active_list */

void os_dispatch_group_b(undefined2 param_1)

{
  reset_counters_clear();
  immo_clear_penalty(param_1);
  antijerk_fault_cnt_clear(param_1);
  dtc_clear_adapt_on_fault(param_1);
  diag_counters_reset(param_1);
  extmod_reset_variant(param_1);
  dtc_catmon_clear_result(param_1);
  diag_clr_fdd4_b6_on_event(param_1);
  diag_clr_fdd4_mon_d_on_event(param_1);
  diag_clr_fdd4_b5_on_event(param_1);
  dtc_build_active_list(param_1);
  return;
}



//////// os_wrap_12204a @ 12cafc  size 6
// callers: 122656 128baa 1296fc

/* [high/b24] [high/os] thin wrapper calling FUN_12204A */

void os_wrap_12204a(void)

{
  immo_force_authorized();
  return;
}



//////// idle_worker_a @ 12cb02  size 38
// callers: 12c7c0

/* [med/b24] [med/sensors_idle_ac] idle worker: reset-common, E118 from cal 0x913B, phase set(3) */

void idle_worker_a(void)

{
  ushort uVar1;
  
  idle_step_reset_common();
  idle_step_home_cnt = idle_step_home_steps;
  uVar1 = flags_fd56;
  flags_fd56 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xefff;
  idle_step_var23 = idle_var23_init;
  uVar1 = DAT_00fd2a;
  if ((uVar1 & 0x40) != 0) {
    diag_event_counter_bump(3);
    uVar1 = DAT_00fd2a;
    DAT_00fd2a = uVar1 & 0xffbf;
  }
  return;
}



//////// idle_worker_b @ 12cb28  size 10
// callers: 12c8a2

/* [med/b24] [med/sensors_idle_ac] idle worker: phase set(2), FD2A bit6 */

void idle_worker_b(void)

{
  ushort uVar1;
  
  diag_event_counter_bump(2);
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 | 0x40;
  return;
}



//////// idle_init @ 12cb32  size 38
// callers: 12c90c

/* [med/b24] [med/sensors_idle_ac] idle-air init: clears flags, E38E=3, NV restore, one actuator cmd
    */

void idle_init(void)

{
  ushort uVar1;
  
  idle_step_reset_common();
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xffdf;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xffef;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xffbf;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xfeff;
  uVar1 = flags_fd56;
  flags_fd56 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xefff;
  idle_step_state = 3;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 | 0x400;
  idle_disable();
  idle_step_diag = 0;
  idle_actuator_cmd();
  return;
}



//////// idle_step_cnt_reset @ 12cb58  size 38
// callers: 138186

/* [high/b24] [high/sensors_idle_ac] event hook: clears stepper counters E682/E683/E684 (id 0/5) */

void idle_step_cnt_reset(short param_1)

{
  if ((param_1 == 0) || (param_1 == 5)) {
    idle_step_cnt_a = 0;
    idle_step_cnt_b = 0;
    idle_step_total = 0;
  }
  else if (param_1 == 4) {
    idle_stepper_reset_params(4);
  }
  return;
}



//////// idle_step_state_machine @ 12cb7e  size 858
// callers: 1388cc

/* [med/b24] [med/sensors_idle_ac] stepper startup/homing/run state machine (E38E states 0..4) */

ushort idle_step_state_machine(void)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  byte bVar6;
  char cVar7;
  ushort uVar8;
  undefined1 uVar10;
  ushort uVar9;
  
  bVar1 = load_map_rel;
  if ((ushort)idle_step_pos_lo + (ushort)idle_step_pos_hi < (ushort)bVar1) {
    uVar9 = flags_fd56;
    flags_fd56 = uVar9 & 0xfeff;
  }
  else {
    bVar1 = load_map_rel;
    if (bVar1 <= idle_step_pos_lo) {
      uVar9 = flags_fd56;
      flags_fd56 = uVar9 | 0x100;
    }
  }
  bVar1 = idle_step_cnt_a;
  if (((idle_step_cnt_thr <= bVar1) || (bVar1 = idle_step_cnt_b, idle_step_cnt_thr <= bVar1)) &&
     (bVar1 = sens_coolant, idle_coolant_thr2 < bVar1)) {
    uVar9 = DAT_00fd2a;
    DAT_00fd2a = uVar9 | 4;
  }
  uVar9 = eng_throttle_flags;
  if (((uVar9 & 0x80) == 0) && (uVar9 = flags_fd1e, (uVar9 & 0x1000) == 0)) {
    cVar7 = idle_step_timer;
    if (cVar7 == '\0') {
      idle_step_timer = 0x3e;
      cVar7 = idle_step_home_cnt;
      if (cVar7 != '\0') {
        idle_step_home_cnt = cVar7 + -1;
      }
    }
    else {
      idle_step_timer = cVar7 + -1;
    }
  }
  uVar9 = DAT_00fd96;
  if (((uVar9 & 0x8000) != 0) && (uVar9 = DAT_00fd2a, (uVar9 & 0x10) == 0)) {
    uVar9 = DAT_00fd2a;
    DAT_00fd2a = uVar9 | 0x10;
  }
  uVar9 = fuel_enrich_flags;
  if ((((((uVar9 & 0x8000) == 0) && (uVar9 = DAT_00fd90, (uVar9 & 0x80) == 0)) &&
       (uVar9 = eng_throttle_flags, (uVar9 & 0x20) != 0)) &&
      ((uVar9 = DAT_00fd90, (uVar9 & 0x1000) == 0 && (sVar3 = idle_step_state, sVar3 == 3)))) &&
     ((uVar9 = DAT_00fd2c, (uVar9 & 0x40) == 0 && (uVar9 = immo_status_word, (uVar9 & 0x40) == 0))))
  {
    cVar7 = idle_step_var23;
    if (cVar7 == '\0') {
      uVar9 = DAT_00fd2a;
      DAT_00fd2a = uVar9 | 0x1000;
    }
  }
  else {
    idle_step_var23 = idle_var23_init;
  }
  uVar9 = idle_step_state;
  if (4 < uVar9) goto LAB_12cece;
  uVar8 = *(ushort *)(uVar9 * 2 + 0x530a & 0x3fff);
  uVar10 = (undefined1)(uVar8 >> 8);
  switch(uVar9) {
  case 0:
    uVar9 = eng_throttle_flags;
    if ((uVar9 & 0x80) == 0) {
      uVar9 = flags_fd56;
      if ((uVar9 & 0x80) != 0) {
        cVar7 = idle_step_home_cnt;
        uVar9 = CONCAT11(uVar10,cVar7);
        if (cVar7 != '\0') goto LAB_12cc66;
      }
      idle_step_state = 2;
      uVar9 = idle_diag_set_50();
    }
    else {
      uVar9 = flags_fd56;
      if (((uVar9 & 0x80) == 0) || (uVar5 = DAT_00fd96, uVar9 = uVar8, (uVar5 & 0x8000) != 0)) {
        idle_step_state = 3;
        uVar9 = idle_actuator_cmd();
      }
    }
LAB_12cc66:
    uVar8 = flags_fd56;
    if ((uVar8 & 0x80) == 0) {
      uVar8 = DAT_00fd2a;
      DAT_00fd2a = uVar8 & 0xfffb;
    }
    break;
  case 1:
    uVar9 = eng_throttle_flags;
    if ((uVar9 & 0x80) == 0) {
      bVar6 = lib_sub_u8_floor0(idle_step_home_steps,idle_step_home_margin);
      bVar1 = idle_step_home_cnt;
      bVar2 = idle_step_home_cnt;
      if (bVar6 == bVar2 || bVar6 < bVar1) {
        uVar9 = idle_diag_set_70();
      }
      else {
        idle_step_state = 0;
        uVar9 = idle_diag_set_20();
      }
    }
    else {
      idle_step_state = 3;
      uVar9 = idle_actuator_cmd();
    }
    break;
  case 2:
    uVar9 = eng_throttle_flags;
    if ((uVar9 & 0x80) == 0) {
      uVar9 = DAT_00fd2a;
      if ((uVar9 & 0x200) == 0) {
        uVar5 = flags_fd56;
        uVar9 = uVar8;
        if ((uVar5 & 0x40) != 0) {
          cVar7 = idle_step_var22;
          uVar9 = CONCAT11(uVar10,cVar7);
          if (cVar7 != '\0') break;
        }
        uVar8 = DAT_00fd2a;
        if ((uVar8 & 8) == 0) {
          uVar9 = DAT_00fd2a;
          DAT_00fd2a = uVar9 | 8;
          uVar9 = DAT_00fd2a;
          DAT_00fd2a = uVar9 & 0xffbf;
          uVar9 = diag_event_counter_bump(3);
        }
      }
      else {
        cVar7 = idle_step_home_cnt;
        if (cVar7 == '\0') {
          uVar9 = DAT_00fd2a;
          DAT_00fd2a = uVar9 & 0xfdff;
          uVar9 = flags_fd56;
          flags_fd56 = uVar9 | 0x40;
          idle_step_var22 = idle_var22_init;
          uVar9 = DAT_00fd2a;
          DAT_00fd2a = uVar9 & 0xfff7;
          uVar9 = (ushort)idle_step_init_cmd << 8;
          idle_step_cmd = uVar9;
          idle_actuator_cmd = uVar9;
        }
        else {
          idle_air_default_calc();
          uVar9 = idle_air_cmd;
          idle_step_cmd = uVar9;
          idle_actuator_cmd = uVar9;
        }
      }
    }
    else {
      uVar9 = flags_fd56;
      flags_fd56 = uVar9 & 0xffbf;
      uVar9 = DAT_00fd2a;
      DAT_00fd2a = uVar9 & 0xfff7;
      idle_step_state = 3;
      uVar9 = idle_actuator_cmd();
    }
    break;
  case 3:
    uVar9 = DAT_00fd2a;
    uVar5 = DAT_00fd36;
    uVar8 = DAT_00fd2a;
    DAT_00fd2a = uVar8 & 0xff7f | ((uVar5 & 0x800) >> 0xb) << 7;
    if (((uVar9 & 0x80) == 0x80) || (uVar9 = DAT_00fd2a, (uVar9 & 0x100) == 0)) {
      uVar9 = DAT_00fd2a;
      if ((uVar9 & 0x400) == 0) {
        uVar9 = DAT_00fd2a;
        if ((uVar9 & 0x800) == 0) {
          uVar9 = eng_throttle_flags;
          if ((uVar9 & 0x80) == 0) {
            uVar9 = DAT_00fd2a;
            if ((((uVar9 & 4) == 0) && (uVar9 = DAT_00fd2a, (uVar9 & 0x10) == 0)) ||
               ((cVar7 = idle_step_home_cnt, cVar7 == '\0' ||
                ((uVar9 = DAT_00fd96, (uVar9 & 0x8000) != 0 ||
                 (bVar1 = sens_coolant, bVar1 <= idle_coolant_thr2)))))) {
              idle_step_state = 2;
              uVar9 = idle_diag_set_50();
            }
            else {
              idle_step_state = 1;
              uVar9 = idle_diag_set_70();
            }
          }
          else {
            uVar9 = fuel_cut_flags;
            if ((uVar9 & 0x800) == 0) {
              bVar1 = vss_speed;
              if (((((idle_vss_thr_lo < bVar1) && (bVar1 = vss_nv_ratio, bVar1 < idle_vss_ratio_thr)
                    ) && (bVar1 = sens_map, idle_map_thr < bVar1)) &&
                  (((cVar7 = idle_step_cnt_a, cVar7 == idle_step_cnt_target ||
                    (cVar7 = idle_step_cnt_b, cVar7 == idle_step_cnt_target)) ||
                   ((uVar9 = DAT_00fd2a, (uVar9 & 0x10) != 0 ||
                    (uVar9 = DAT_00fd2a, (uVar9 & 0x1000) != 0)))))) &&
                 (uVar9 = DAT_00fd96, (uVar9 & 0x8000) == 0)) {
                idle_step_state = 4;
                idle_step_var22 = idle_var22_init;
                uVar9 = idle_diag_set_60();
              }
              else {
                uVar9 = idle_actuator_cmd();
              }
            }
            else {
              uVar9 = idle_actuator_cmd();
            }
          }
        }
        else {
          uVar9 = eng_throttle_flags;
          if ((uVar9 & 0x80) == 0) {
            uVar9 = DAT_00fd2a;
            if ((((uVar9 & 4) == 0) && (uVar9 = DAT_00fd2a, (uVar9 & 0x10) == 0)) ||
               ((cVar7 = idle_step_home_cnt, cVar7 == '\0' ||
                ((uVar9 = DAT_00fd96, (uVar9 & 0x8000) != 0 ||
                 (bVar1 = sens_coolant, bVar1 <= idle_coolant_thr2)))))) {
              idle_step_state = 2;
              uVar9 = idle_diag_set_50();
            }
            else {
              idle_step_state = 1;
              uVar9 = idle_diag_set_70();
            }
          }
          else {
            uVar9 = fuel_cut_flags;
            if (((uVar9 & 0x800) != 0) &&
               ((((immo_option_byte & 0x20) != 0 || (cVar7 = immo_is_passed(), cVar7 == '\0')) &&
                (bVar1 = sens_coolant, idle_coolant_thr2 < bVar1)))) {
              uVar9 = DAT_00fd2a;
              DAT_00fd2a = uVar9 | 4;
            }
            uVar9 = idle_actuator_cmd();
          }
        }
      }
      else {
        uVar9 = eng_throttle_flags;
        if ((uVar9 & 0x80) == 0) {
          uVar9 = DAT_00fd2a;
          if ((((((uVar9 & 0x20) == 0) && (uVar9 = fuel_cut_flags, (uVar9 & 0x400) == 0)) ||
               (uVar9 = DAT_00fd2a, (uVar9 & 0x10) != 0)) &&
              ((bVar1 = sens_coolant, idle_coolant_thr2 < bVar1 &&
               (uVar9 = DAT_00fd90, (uVar9 & 0x800) == 0)))) &&
             ((uVar9 = DAT_00fd96, (uVar9 & 0x8000) == 0 &&
              (((immo_option_byte & 0x20) != 0 || (cVar7 = immo_is_passed(), cVar7 == '\0')))))) {
            idle_step_state = 0;
            uVar9 = idle_diag_set_20();
          }
          else {
            uVar9 = DAT_00fd2a;
            if (((uVar9 & 4) == 0) || (uVar9 = DAT_00fd96, (uVar9 & 0x8000) != 0)) {
              idle_step_state = 2;
              uVar9 = idle_diag_set_50();
            }
            else {
              idle_step_state = 1;
              uVar9 = idle_diag_set_70();
            }
          }
        }
        else {
          uVar9 = idle_actuator_cmd();
        }
      }
    }
    else {
      uVar9 = DAT_00fd2a;
      DAT_00fd2a = uVar9 & 0xfeff;
      idle_step_state = 0;
      uVar9 = idle_diag_set_20();
    }
    break;
  case 4:
    uVar9 = flags_fd56;
    if (((uVar9 & 0x80) == 0) || (uVar9 = DAT_00fd96, (uVar9 & 0x8000) != 0)) {
LAB_12cebc:
      idle_step_state = 3;
      uVar9 = idle_actuator_cmd();
    }
    else {
      cVar7 = idle_step_var22;
      uVar9 = CONCAT11(uVar10,cVar7);
      if (cVar7 == '\0') goto LAB_12cebc;
    }
    uVar8 = flags_fd56;
    if ((uVar8 & 0x80) == 0) {
      uVar8 = DAT_00fd2a;
      DAT_00fd2a = uVar8 & 0xfffb;
      uVar8 = DAT_00fd2a;
      DAT_00fd2a = uVar8 & 0xefff;
    }
  }
LAB_12cece:
  uVar4 = DAT_00fd2a;
  uVar5 = DAT_00fd2c;
  uVar8 = DAT_00fd2a;
  DAT_00fd2a = uVar8 & 0xfbff | ((uVar5 & 0x40) >> 6) << 10;
  uVar4 = DAT_00fd2a;
  uVar5 = immo_status_word;
  uVar8 = DAT_00fd2a;
  DAT_00fd2a = uVar8 & 0xf7ff | ((uVar5 & 0x40) >> 6) << 0xb;
  return uVar9;
}



//////// idle_actuator_cmd @ 12ced8  size 466
// callers: 12cb7e 12cb32

/* [med/sensors_idle_ac] E38C/F874 actuator command, stepper diag, test modes */

void idle_actuator_cmd(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  bool bVar8;
  
  uVar3 = DAT_00fd2c;
  if ((uVar3 & 0x40) == 0) {
    uVar3 = immo_status_word;
    if ((uVar3 & 0x40) == 0) {
      idle_step_diag = 0x30;
    }
    else {
      uVar3 = DAT_00fd2c;
      if ((uVar3 & 0x10) == 0) {
        idle_step_diag = 0x40;
      }
      else {
        uVar3 = DAT_00fd2c;
        if ((uVar3 & 0x20) == 0) {
          idle_step_diag = 0x42;
        }
        else {
          idle_step_diag = 0x41;
        }
      }
    }
  }
  else {
    idle_step_diag = 0;
  }
  uVar3 = DAT_00fd2a;
  if ((uVar3 & 0x80) == 0) {
    if ((cfg_opt_0350 & 0x20) == 0) {
      uVar7 = idle_air_cmd;
      idle_step_cmd = uVar7;
      uVar3 = DAT_00fd2c;
      if (((((((uVar3 & 0x10) == 0) || (uVar3 = DAT_00fd2c, (uVar3 & 0x20) == 0)) ||
            (bVar2 = sens_coolant, bVar2 <= idle_coolant_thr)) ||
           ((uVar3 = eng_throttle_flags, (uVar3 & 4) != 0 ||
            (cVar1 = idle_up_p28_input, cVar1 != '\0')))) ||
          (((cVar1 = idle_p28_load_comp, cVar1 != '\0' ||
            ((uVar3 = fuel_start_flags, (uVar3 & 0x80) != 0 ||
             (uVar3 = DAT_00fd96, (uVar3 & 0x8000) != 0)))) ||
           (uVar3 = DAT_00fd2c, (uVar3 & 1) == 0)))) ||
         (((bVar2 = idle_step_cnt_b, idle_step_cnt_target <= bVar2 ||
           (bVar2 = idle_step_cnt_a, idle_step_cnt_target <= bVar2)) ||
          (((ac_option_bits & 4) != 0 && (uVar3 = DAT_00fd10, (uVar3 & 0x200) == 0)))))) {
        uVar3 = DAT_00fd2a;
        DAT_00fd2a = uVar3 & 0xfffd;
        idle_step_delay = idle_step_delay_reload;
      }
      else {
        cVar1 = idle_step_delay;
        if (cVar1 == '\0') {
          uVar6 = idle_step_total;
          uVar6 = lib_add_u8_sat(uVar6,1);
          idle_step_total = uVar6;
          uVar3 = DAT_00fd2c;
          if ((uVar3 & 2) == 0) {
            cVar1 = idle_step_cnt_b;
            idle_step_cnt_b = cVar1 + '\x01';
            uVar3 = flags_fd56;
            flags_fd56 = uVar3 | 0x200;
          }
          else {
            cVar1 = idle_step_cnt_a;
            idle_step_cnt_a = cVar1 + '\x01';
            uVar3 = flags_fd56;
            flags_fd56 = uVar3 | 0x400;
          }
          uVar3 = DAT_00fd2a;
          DAT_00fd2a = uVar3 | 2;
          idle_step_delay = idle_step_delay_reload;
        }
        else {
          cVar1 = idle_step_delay;
          idle_step_delay = cVar1 + -1;
        }
      }
    }
    else {
      if ((DAT_108352 & 0x20) == 0) {
        if ((DAT_108352 & 0x10) == 0) {
          DAT_00fd9a = 4;
          uVar3 = DAT_00fd2a;
          DAT_00fd2a = uVar3 & 0x7fff;
        }
        else {
          sVar4 = DAT_00fd9a;
          if (sVar4 == 4) {
            uVar3 = DAT_00fd2a;
            DAT_00fd2a = uVar3 & 0x7fff;
          }
          else {
            uVar3 = DAT_00fd2a;
            DAT_00fd2a = uVar3 | 0x8000;
          }
          uVar3 = DAT_00fd9a;
          bVar8 = (uVar3 & 0x10) != 0;
          uVar3 = DAT_00fd9a;
          if ((uVar3 & 8) != 0) {
            bVar8 = !bVar8;
          }
          uVar3 = DAT_00fd9a;
          if ((uVar3 & 4) != 0) {
            bVar8 = (bool)(bVar8 ^ 1);
          }
          uVar3 = DAT_00fd9a;
          if ((uVar3 & 1) != 0) {
            bVar8 = (bool)(bVar8 ^ 1);
          }
          sVar4 = DAT_00fd9a;
          DAT_00fd9a = sVar4 >> 1;
          if (bVar8) {
            uVar3 = DAT_00fd9a;
            DAT_00fd9a = uVar3 | 0x80;
            uVar7 = lib_add_u16_sat(idle_step_cmd_base,idle_step_cmd_delta);
            idle_step_cmd = uVar7;
          }
          else {
            uVar7 = lib_sub_u16_floor0(idle_step_cmd_base,idle_step_cmd_delta);
            idle_step_cmd = uVar7;
          }
        }
      }
      else {
        idle_step_cmd = idle_step_cmd_base;
      }
      if (((DAT_108352 & 0x80) != 0) && (uVar3 = DAT_00fd2a, (uVar3 & 0x2000) == 0)) {
        uVar3 = flags_fd56;
        flags_fd56 = uVar3 | 0x80;
      }
      if (((DAT_108352 & 0x80) == 0) && (uVar3 = DAT_00fd2a, (uVar3 & 0x2000) != 0)) {
        uVar3 = flags_fd56;
        flags_fd56 = uVar3 & 0xff7f;
      }
      if (((DAT_108352 & 0x40) != 0) && (uVar3 = DAT_00fd2a, (uVar3 & 0x4000) == 0)) {
        uVar3 = flags_fd56;
        flags_fd56 = uVar3 | 0x40;
      }
      if (((DAT_108352 & 0x40) == 0) && (uVar3 = DAT_00fd2a, (uVar3 & 0x4000) != 0)) {
        uVar3 = flags_fd56;
        flags_fd56 = uVar3 & 0xffbf;
      }
      uVar7 = PSW;
      uVar3 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar7 = DAT_00fd2a;
      uVar5 = PSW;
      uVar3 = DAT_00fd2a;
      DAT_00fd2a = uVar3 & 0xdfff | ((uVar5 & 0x40) >> 6) << 0xd;
      uVar7 = PSW;
      uVar3 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar7 = DAT_00fd2a;
      uVar5 = PSW;
      uVar3 = DAT_00fd2a;
      DAT_00fd2a = uVar3 & 0xbfff | ((uVar5 & 0x40) >> 6) << 0xe;
    }
  }
  else {
    uVar3 = DAT_00fd2a;
    DAT_00fd2a = uVar3 | 0x100;
    uVar7 = diag_act_value;
    idle_step_cmd = uVar7;
  }
  uVar7 = idle_step_cmd;
  idle_actuator_cmd = uVar7;
  return;
}



//////// idle_diag_set_50 @ 12d0aa  size 12
// callers: 12cb7e

/* [high/b24] [high/sensors_idle_ac] sets stepper diag E2AC=0x50, FD2A bit9 */

void idle_diag_set_50(void)

{
  ushort uVar1;
  
  idle_step_diag = 0x50;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 | 0x200;
  return;
}



//////// idle_diag_set_20 @ 12d0b6  size 26
// callers: 12cb7e

/* [high/b24] [high/sensors_idle_ac] diag E2AC=0x20, clears step counters, flags */

void idle_diag_set_20(void)

{
  ushort uVar1;
  
  idle_step_diag = 0x20;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xffef;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 | 0x20;
  idle_step_cnt_a = 0;
  idle_step_cnt_b = 0;
  uVar1 = flags_fd56;
  flags_fd56 = uVar1 | 0x80;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xfffb;
  return;
}



//////// idle_diag_set_60 @ 12d0d0  size 26
// callers: 12cb7e

/* [high/b24] [high/sensors_idle_ac] diag E2AC=0x60, clears step counters, flags */

void idle_diag_set_60(void)

{
  ushort uVar1;
  
  idle_step_diag = 0x60;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xffef;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 | 0x20;
  idle_step_cnt_a = 0;
  idle_step_cnt_b = 0;
  uVar1 = flags_fd56;
  flags_fd56 = uVar1 | 0x80;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xfffb;
  return;
}



//////// idle_diag_set_70 @ 12d0ea  size 10
// callers: 12cb7e

/* [high/b24] [high/sensors_idle_ac] sets stepper diag E2AC=0x70 */

void idle_diag_set_70(void)

{
  idle_step_diag = 0x70;
  return;
}



//////// idle_step_reset_common @ 12d0f4  size 12
// callers: 12cb02 12cb32

/* [high/b24] [high/sensors_idle_ac] clears FD2A bit1, loads E119 step delay from cal 0x9139 */

void idle_step_reset_common(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xfffd;
  idle_step_delay = idle_step_delay_reload;
  return;
}



//////// idle_wrap_12de1c_a @ 12d100  size 6
// callers: 12c7c0

/* [high/b24] [high/sensors_idle_ac] thin wrapper calling FUN_12DE1C */

void idle_wrap_12de1c_a(void)

{
  idle_pi_terms_reset();
  return;
}



//////// idle_wrap_12de1c_b @ 12d106  size 6
// callers: 12c8a2

/* [high/b24] [high/sensors_idle_ac] thin wrapper calling FUN_12DE1C */

void idle_wrap_12de1c_b(void)

{
  idle_pi_terms_reset();
  return;
}



//////// idle_init_12de1c @ 12d10c  size 14
// callers: 12c90c

/* [high/b24] [high/sensors_idle_ac] init: clears E398 and FD2C bits2/3, calls FUN_12DE1C */

void idle_init_12de1c(void)

{
  ushort uVar1;
  
  idle_air_offidle = 0;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xfffb;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xfff7;
  idle_pi_terms_reset();
  return;
}



//////// idle_reset_12de1c @ 12d11a  size 6
// callers: 12c9d6

/* [high/b24] [high/sensors_idle_ac] thin reset wrapper calling FUN_12DE1C */

void idle_reset_12de1c(void)

{
  idle_pi_terms_reset();
  return;
}



//////// idle_adapt_nv_save @ 12d120  size 64
// callers: 138186

/* [med/b24] [med/sensors_idle_ac] writes learned idle-air adapt E7CE to EEPROM on event */

void idle_adapt_nv_save(short param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar2 = idle_adapt;
  nvm_reset_req_word = DAT_10ae16;
  if (param_1 == 0) {
    uVar2 = 0;
  }
  else if (param_1 == 1) {
    uVar2 = idle_adapt_default;
  }
  else {
    uVar1 = nvm_reset_req_word;
    if (((uVar1 & 1) != 0) && (uVar1 = DAT_00fda8, (uVar1 & 1) == 0)) {
      uVar2 = idle_adapt_default;
    }
  }
  nv_write_u16_cs(0xe7ce,uVar2);
  return;
}



//////// idle_air_closed_loop @ 12d160  size 1044
// callers: 12e26c 12de7a 12e2aa 12e15e 12e294

/* [med/b24] [med/sensors_idle_ac] closed-loop idle-air integrator E390 (RPM error, gains
   0x91D9/0x91DA) */

void idle_air_closed_loop(undefined2 param_1)

{
  int iVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined2 uVar7;
  char cVar8;
  byte bVar9;
  ushort uVar10;
  short sVar11;
  ushort uVar12;
  short sVar13;
  undefined2 uVar14;
  
  uVar12 = fuel_enrich_flags;
  if ((uVar12 & 0x8000) == 0) {
    uVar14 = idle_cl_gain_sel_b;
  }
  else {
    uVar14 = idle_cl_gain_sel_a;
  }
  switch(param_1) {
  case 0:
    bVar3 = load_baro_inv;
    if (bVar3 < 0x80) {
      cVar8 = load_baro_inv;
      cVar8 = cVar8 << 1;
    }
    else {
      cVar8 = -1;
    }
    uVar12 = idle_target_rpm;
    uVar10 = crank_rpm;
    uVar6 = crank_rpm;
    if (uVar12 == uVar6 || uVar12 < uVar10) {
      uVar12 = fuel_enrich_flags;
      if ((uVar12 & 0x8000) != 0) {
        bVar9 = lib_interp1d_u8_equidistant(0x11f0,0x5ac2,cVar8);
        bVar3 = sens_map;
        bVar4 = sens_map;
        if (bVar9 != bVar4 && bVar3 <= bVar9) goto LAB_12d222;
      }
      uVar14 = idle_air_integrator;
      sVar11 = crank_rpm;
      sVar13 = idle_target_rpm;
      iVar1 = (uint)(ushort)(sVar11 - sVar13) * (uint)idle_cl_gain_dn;
      uVar14 = lib_sub_u16_floor0(uVar14,(ushort)iVar1 >> 9 | (short)((uint)iVar1 >> 0x10) << 7);
      idle_air_integrator = uVar14;
    }
    else {
      uVar14 = idle_air_integrator;
      sVar13 = crank_rpm;
      iVar1 = (uint)(uVar12 - sVar13) * (uint)idle_cl_gain_up;
      uVar14 = lib_add_u16_sat(uVar14,(ushort)iVar1 >> 9 | (short)((uint)iVar1 >> 0x10) << 7);
      idle_air_integrator = uVar14;
    }
LAB_12d222:
    uVar12 = DAT_00fd10;
    if (((uVar12 & 0x200) == 0) && ((ac_option_bits & 4) != 0)) {
      sVar13 = lib_interp1d_u8_equidistant(0x11e7,0x5ac2,cVar8);
      uVar12 = sVar13 << 8;
    }
    else {
      uVar12 = 0;
    }
    uVar10 = DAT_00fd2c;
    if (((uVar10 & 0x20) == 0) &&
       ((uVar10 = DAT_00fd2c, (uVar10 & 0x100) == 0 ||
        (uVar10 = fuel_enrich_flags, (uVar10 & 0x8000) != 0)))) {
      uVar10 = idle_air_setpoint;
      sVar13 = uVar10 + idle_setpoint_offset + uVar12;
      cVar8 = CARRY2(uVar10,idle_setpoint_offset) + CARRY2(uVar10 + idle_setpoint_offset,uVar12);
      if ((bool)cVar8 == (sVar13 != -1) && sVar13 == -1 || cVar8 == '\0' && sVar13 != -1) {
        DAT_00e3a0 = sVar13;
      }
      else {
        DAT_00e3a0 = 0xffff;
      }
      uVar12 = DAT_00fd2c;
      if (((uVar12 & 0x100) == 0) || (uVar12 = fuel_enrich_flags, (uVar12 & 0x8000) == 0)) {
        if (((ac_option_bits & 4) == 0) || (uVar12 = DAT_00fd10, (uVar12 & 0x200) != 0)) {
          uVar14 = idle_air_setpoint;
          uVar12 = lib_add_u16_s16_sat(uVar14,DAT_10a798);
          if (uVar12 <= idle_integ_marker) {
            uVar12 = idle_integ_marker;
          }
          idle_air_integ_hold = uVar12;
        }
        else {
          uVar14 = idle_air_integ_hold;
          uVar14 = lib_lerp_u16(uVar14,DAT_10a7a0,(ushort)DAT_1091db << 4,sVar13,cVar8);
          idle_air_integ_hold = uVar14;
        }
      }
      else {
        uVar14 = idle_air_setpoint;
        idle_air_integ_hold = uVar14;
      }
    }
    else {
      idle_air_integ_hold = idle_integ_marker;
      bVar3 = load_baro_inv;
      uVar14 = lib_add_u16_sat(DAT_10a796,(ushort)idle_baro_add_gain * (ushort)bVar3);
      uVar2 = sens_coolant;
      sVar13 = lib_interp1d_u8_equidistant(0x11de,0x5ac2,uVar2);
      uVar14 = lib_add_u16_sat(sVar13 << 8,uVar14);
      uVar14 = lib_add_u16_sat(uVar14,uVar12);
      DAT_00e3a0 = uVar14;
    }
    uVar12 = DAT_00fd2c;
    if ((uVar12 & 0x20) == 0) {
      uVar14 = idle_air_integrator;
      uVar5 = idle_air_integ_hold;
      uVar7 = DAT_00e3a0;
      uVar14 = lib_clamp_u16(uVar14,uVar5,uVar7);
      idle_air_integrator = uVar14;
      uVar12 = DAT_00fd2c;
      DAT_00fd2c = uVar12 & 0xfffd;
      uVar12 = DAT_00fd2c;
      DAT_00fd2c = uVar12 & 0xfffe;
    }
    else {
      uVar12 = idle_air_integrator;
      uVar10 = idle_air_integ_hold;
      uVar6 = idle_air_integ_hold;
      if (uVar12 == uVar6 || uVar12 < uVar10) {
        sVar13 = idle_adapt;
        if (sVar13 == idle_adapt_clamp_lo) {
          uVar12 = DAT_00fd2c;
          DAT_00fd2c = uVar12 & 0xfffd;
          uVar12 = DAT_00fd2c;
          DAT_00fd2c = uVar12 | 1;
        }
        else {
          uVar12 = DAT_00fd2c;
          DAT_00fd2c = uVar12 & 0xfffd;
          uVar12 = DAT_00fd2c;
          DAT_00fd2c = uVar12 & 0xfffe;
        }
        uVar14 = idle_air_integ_hold;
        idle_air_integrator = uVar14;
      }
      else {
        uVar12 = idle_air_integrator;
        uVar10 = DAT_00e3a0;
        if (uVar12 < uVar10) {
          uVar12 = DAT_00fd2c;
          DAT_00fd2c = uVar12 & 0xfffd;
          uVar12 = DAT_00fd2c;
          DAT_00fd2c = uVar12 & 0xfffe;
        }
        else {
          sVar13 = idle_adapt;
          if (sVar13 == idle_adapt_clamp_hi) {
            uVar12 = DAT_00fd2c;
            DAT_00fd2c = uVar12 | 1;
            uVar12 = DAT_00fd2c;
            DAT_00fd2c = uVar12 | 2;
          }
          else {
            uVar12 = DAT_00fd2c;
            DAT_00fd2c = uVar12 & 0xfffe;
            uVar12 = DAT_00fd2c;
            DAT_00fd2c = uVar12 & 0xfffd;
          }
          uVar14 = DAT_00e3a0;
          idle_air_integrator = uVar14;
        }
      }
    }
    break;
  case 1:
    uVar5 = idle_air_setpoint;
    uVar14 = lib_add_u16_sat(uVar5,uVar14);
    idle_air_integrator = uVar14;
    break;
  case 2:
    uVar12 = DAT_00fd10;
    if ((uVar12 & 0x200) == 0) {
      cVar8 = crank_accel;
      if ((short)(ushort)DAT_1091dd < (short)cVar8) {
        uVar5 = idle_air_setpoint;
        uVar10 = lib_add_u16_sat(uVar5,uVar14);
        uVar12 = idle_air_integrator;
        if (uVar12 <= uVar10) {
          uVar5 = idle_air_setpoint;
          uVar14 = lib_add_u16_sat(uVar5,uVar14);
          idle_air_integrator = uVar14;
        }
      }
    }
    else {
      cVar8 = crank_accel;
      if ((short)(ushort)DAT_1091dc < (short)cVar8) {
        uVar5 = idle_air_setpoint;
        uVar10 = lib_add_u16_sat(uVar5,uVar14);
        uVar12 = idle_air_integrator;
        if (uVar12 <= uVar10) {
          uVar5 = idle_air_setpoint;
          uVar14 = lib_add_u16_sat(uVar5,uVar14);
          idle_air_integrator = uVar14;
        }
      }
    }
    break;
  case 3:
    bVar3 = load_baro_inv;
    if (bVar3 < 0x80) {
      sVar13 = (bVar3 & 0x7f) << 1;
    }
    else {
      sVar13 = 0xff;
    }
    uVar12 = DAT_00fd2c;
    if ((uVar12 & 0x10) != 0) {
      sVar11 = lib_interp1d_u8_equidistant(0x11e7,0x5ac2,sVar13);
      uVar14 = idle_air_integrator;
      uVar14 = lib_add_u16_sat(uVar14,sVar11 << 8);
      idle_air_integrator = uVar14;
    }
    uVar12 = DAT_00fd2c;
    if (((uVar12 & 0x20) != 0) && (cVar8 = idle_dashpot_timer, cVar8 == '\0')) {
      uVar5 = crank_rpm;
      uVar14 = idle_target_rpm;
      uVar12 = lib_absdiff_u16(uVar5,uVar14);
      if ((uVar12 < idle_rpm_deadband) ||
         (uVar12 = idle_air_integrator, uVar12 == idle_integ_marker)) {
        uVar14 = idle_air_integrator;
        idle_air_setpoint = uVar14;
        return;
      }
    }
    idle_ac_flag_clear();
    uVar12 = immo_status_word;
    if ((uVar12 & 0x40) == 0) {
      cVar8 = idle_flag_e051;
      if ((cVar8 == '\0') || ((fuel_options & 0x20) != 0)) {
        idle_air_setpoint = idle_ac_setpoint;
      }
      else {
        uVar14 = idle_air_ac_ref;
        idle_air_setpoint = uVar14;
      }
    }
    else {
      cVar8 = idle_flag_e051;
      if (cVar8 == '\0') {
        sVar13 = lib_interp1d_u8_equidistant(0x1208,0x5ac2,sVar13);
        idle_air_setpoint = sVar13 << 8;
      }
      else {
        uVar14 = idle_air_ac_ref;
        idle_air_setpoint = uVar14;
      }
    }
    break;
  case 4:
    uVar12 = DAT_00fd2c;
    if ((uVar12 & 0x10) != 0) {
      idle_air_integrator = DAT_10a7a2;
    }
    uVar12 = DAT_00fd2c;
    if (((uVar12 & 0x20) != 0) && (cVar8 = idle_dashpot_timer, cVar8 == '\0')) {
      uVar5 = crank_rpm;
      uVar14 = idle_target_rpm;
      uVar12 = lib_absdiff_u16(uVar5,uVar14);
      if ((uVar12 < idle_rpm_deadband) ||
         (uVar12 = idle_air_integrator, uVar12 == idle_integ_marker)) {
        uVar14 = idle_air_integrator;
        idle_air_setpoint = uVar14;
        return;
      }
    }
    idle_ac_flag_clear();
    idle_air_setpoint = idle_setpoint_base;
    break;
  case 5:
    cVar8 = idle_flag_e051;
    if (cVar8 == '\0') {
      bVar3 = load_baro_inv;
      if (bVar3 < 0x80) {
        sVar13 = (bVar3 & 0x7f) << 1;
      }
      else {
        sVar13 = 0xff;
      }
      sVar13 = lib_interp1d_u8_equidistant(0x1208,0x5ac2,sVar13);
      idle_air_setpoint = sVar13 << 8;
    }
    else {
      uVar5 = idle_air_ac_ref;
      idle_air_setpoint = uVar5;
    }
    uVar5 = idle_air_setpoint;
    uVar14 = lib_add_u16_sat(uVar5,uVar14);
    idle_air_integrator = uVar14;
  }
  return;
}



//////// idle_air_feedforward @ 12d574  size 558
// callers: 12de7a

/* [med/sensors_idle_ac] feed-forward air E392 incl. A/C E078, fan E314, adaptation E7CE */

void idle_air_feedforward(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  short sVar6;
  undefined2 uVar7;
  ushort uVar8;
  undefined2 uVar9;
  ushort uVar10;
  undefined2 uVar11;
  undefined2 local_c;
  
  uVar3 = sens_coolant;
  lib_axis_search_u8_x(0x5acf,uVar3);
  uVar8 = DAT_00fd24;
  if ((uVar8 & 4) == 0) {
    uVar3 = idle_target;
    uVar4 = idle_target_base;
    sVar6 = lib_sub_u8_floor0(uVar3,uVar4);
    uVar7 = lib_mul_u16_q8_sat16(sVar6 << 8,(ushort)idle_ff_tgt_gain << 2);
    sVar6 = lib_interp1d_u8(0x1145);
    uVar7 = lib_add_u16_sat(sVar6 << 8,uVar7);
    uVar11 = 0x1178;
    local_c = 0x1181;
  }
  else {
    uVar3 = idle_target;
    uVar4 = idle_target_base;
    sVar6 = lib_sub_u8_floor0(uVar3,uVar4);
    uVar7 = lib_mul_u16_q8_sat16(sVar6 << 8,(ushort)idle_ff_tgt_gain_alt << 2);
    sVar6 = lib_interp1d_u8(0x1150);
    uVar7 = lib_add_u16_sat(sVar6 << 8,uVar7);
    uVar11 = 0x118a;
    local_c = 0x1193;
  }
  uVar3 = sens_iat;
  uVar8 = lib_interp1d_u8_equidistant(0x1166,0x5ac2,uVar3);
  uVar7 = lib_add_u16_sat(uVar7,(uVar8 & 0xff) << 4);
  uVar9 = fuel_afterstart_idle_air();
  uVar7 = lib_add_u16_sat(uVar7,uVar9);
  bVar2 = eng_speed_rpm32;
  uVar8 = lib_sub_u16_floor0((ushort)bVar2 * 3,0x5a);
  if (uVar8 < 0x100) {
    bVar2 = eng_speed_rpm32;
    uVar3 = lib_sub_u16_floor0((ushort)bVar2 * 3,0x5a);
  }
  else {
    uVar3 = 0xff;
  }
  idle_rpm_hi_idx = uVar3;
  uVar8 = DAT_00fd10;
  if ((uVar8 & 0x400) == 0) {
    idle_ac_air_add = 0;
    sVar6 = 0;
    uVar3 = ac_torque;
    uVar3 = lib_interp1d_u8_equidistant(0x116f,0x5ac2,uVar3);
    idle_ac_air_cnt = uVar3;
  }
  else {
    cVar1 = idle_ac_air_cnt;
    if (cVar1 == '\0') {
      cVar1 = idle_ac_air_add;
      if (cVar1 != '\0') {
        cVar1 = idle_ac_air_cnt2;
        if (cVar1 == '\0') {
          uVar4 = idle_ac_air_add;
          uVar4 = lib_sub_u8_floor0(uVar4,idle_ac_air_decay);
          idle_ac_air_add = uVar4;
          uVar4 = lib_sub_u8_floor0(idle_ac_air_reload,1);
          idle_ac_air_cnt2 = uVar4;
        }
        else {
          idle_ac_air_cnt2 = cVar1 + -1;
        }
      }
    }
    else {
      uVar4 = ac_torque;
      uVar4 = lib_interp1d_u8_equidistant(local_c,0x5ac2,uVar4);
      idle_ac_air_add = uVar4;
      cVar1 = idle_ac_air_cnt;
      idle_ac_air_cnt = cVar1 + -1;
      idle_ac_air_cnt2 = idle_ac_air_reload;
    }
    uVar4 = ac_torque;
    uVar5 = lib_interp1d_u8_equidistant(uVar11,0x5ac2,uVar4);
    uVar4 = idle_ac_air_add;
    uVar8 = lib_add_u8_sat(uVar5,uVar4);
    uVar10 = lib_interp1d_u8_equidistant(0x119c,0x5ac2,uVar3);
    sVar6 = (uVar8 & 0xff) * (uVar10 & 0xff);
  }
  uVar11 = lib_add_u16_sat(sVar6,uVar7);
  uVar7 = idle_aux_load_air;
  uVar11 = lib_add_u16_sat(uVar11,uVar7);
  uVar7 = aux_mode_duty;
  uVar11 = lib_add_u16_sat(uVar11,uVar7);
  uVar7 = cool_out_duty;
  uVar11 = lib_add_u16_sat(uVar11,uVar7);
  uVar7 = fan_idle_load;
  uVar11 = lib_add_u16_sat(uVar11,uVar7);
  uVar7 = gauge_model_out;
  uVar11 = lib_add_u16_sat(uVar11,uVar7);
  uVar7 = idle_adapt;
  uVar11 = lib_add_u16_s16_sat(uVar11,uVar7);
  uVar7 = lam_purge_idle_air;
  uVar7 = lib_sub_u16_floor0(uVar11,uVar7);
  idle_air_ff = uVar7;
  uVar3 = sens_coolant;
  lib_axis_search_u8_x(0x5acf,uVar3);
  uVar8 = lib_interp1d_u8(0x115b);
  bVar2 = load_baro_inv;
  sVar6 = ((uVar8 & 0xff) * (ushort)bVar2 >> 5) + 0x100;
  uVar7 = idle_air_ff;
  uVar7 = lib_mul_u16_q8_sat16(uVar7,sVar6,sVar6);
  idle_air_ff = uVar7;
  return;
}



//////// idle_air_dashpot @ 12d7a2  size 216
// callers: 12e26c 12e2aa 12e15e 12e294

/* [med/b24] [med/sensors_idle_ac] dashpot/rpm-error air term E394 (cal 0x9213-0x9217, clamp
   0xA7AC/AE) */

void idle_air_dashpot(short param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  char cVar7;
  undefined1 uVar8;
  
  uVar8 = 0;
  uVar4 = eng_throttle_flags;
  if (((uVar4 & 0x20) != 0) ||
     ((uVar4 = DAT_00fd90, (uVar4 & 0x1000) != 0 &&
      (uVar4 = diag_fault_flags, (uVar4 & 0x1000) != 0)))) {
    uVar6 = idle_target_rpm;
    uVar1 = crank_rpm;
    uVar4 = lib_absdiff_u16(uVar6,uVar1);
    if (uVar4 < 0x100) {
      uVar6 = idle_target_rpm;
      uVar1 = crank_rpm;
      bVar3 = lib_absdiff_u16(uVar6,uVar1);
    }
    else {
      bVar3 = 0xff;
    }
    if (idle_dashpot_rpm_thr < bVar3) {
      uVar2 = crank_rpm;
      uVar4 = idle_target_rpm;
      if (uVar2 < uVar4) {
        cVar7 = '\x01';
        uVar4 = -(ushort)idle_dashpot_rpm_thr;
      }
      else {
        cVar7 = '\x02';
        uVar4 = (ushort)idle_dashpot_rpm_thr;
      }
      if (param_1 == 0) {
        if (cVar7 == '\x01') {
          uVar8 = idle_dashpot_dn_m0;
        }
        else if (cVar7 == '\x02') {
          uVar8 = idle_dashpot_up_m0;
        }
      }
      else if (param_1 == 1) {
        if (cVar7 == '\x01') {
          uVar8 = idle_dashpot_dn_m1;
        }
        else if (cVar7 == '\x02') {
          uVar8 = idle_dashpot_up_m1;
        }
      }
      uVar6 = idle_target_rpm;
      uVar1 = crank_rpm;
      uVar6 = lib_sub_u16_to_s16_sat(uVar6,uVar1);
      sVar5 = lib_add_s16_sat(uVar6,uVar4);
      sVar5 = lib_mul_s16_u16_sat(sVar5 >> 2,uVar8);
      idle_air_dashpot = sVar5 >> 1;
      goto LAB_12d85c;
    }
  }
  idle_air_dashpot = 0;
LAB_12d85c:
  uVar6 = idle_air_dashpot;
  uVar6 = lib_clamp_s16(uVar6,idle_dashpot_clamp_lo,idle_dashpot_clamp_hi);
  idle_air_dashpot = uVar6;
  return;
}



//////// idle_air_start @ 12d87a  size 146
// callers: 12e15e

/* [med/b24] [med/sensors_idle_ac] start/warm-up idle-air term E396 from rpm error and coolant */

void idle_air_start(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  
  uVar1 = eng_speed_rpm32;
  uVar3 = idle_target_rpm32;
  cVar2 = lib_sub_u8_to_s8_sat(uVar1,uVar3);
  uVar3 = lib_add_u8_s8_sat(8,(short)cVar2);
  uVar3 = lib_add_u8_sat(uVar3,uVar3);
  idle_rpm_err_idx = uVar3;
  uVar6 = fuel_cut_flags;
  if ((uVar6 & 1) == 0) {
    uVar5 = lib_interp1d_u8_equidistant(0x11ae,0x5ac3,uVar3);
    uVar6 = load_pred_filt_fast;
    uVar6 = lib_interp1d_u8_equidistant(0x11d0,0x5ac2,uVar6 >> 8);
    sVar7 = (uVar5 & 0xff) * (uVar6 & 0xff);
  }
  else {
    sVar7 = lib_interp1d_u8_equidistant(0x11bf,0x5ac3,uVar3);
    sVar7 = sVar7 << 8;
  }
  uVar3 = sens_coolant;
  bVar4 = lib_interp1d_u8_equidistant(0x11a5,0x5ac2,uVar3);
  uVar8 = lib_mul_u16_q8_sat16((ushort)bVar4 << 1,sVar7);
  idle_air_start = uVar8;
  return;
}



//////// idle_air_offidle @ 12d90c  size 512
// callers: 13895c

/* [med/b24] [med/sensors_idle_ac] off-idle/anti-stall transient air E398 (32ms task) */

void idle_air_offidle(void)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  short sVar4;
  byte bVar5;
  undefined1 uVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  undefined2 uVar10;
  undefined4 uVar11;
  
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 0x2000) == 0) {
    idle_air_offidle = 0;
    uVar9 = DAT_00fd2c;
    DAT_00fd2c = uVar9 & 0xfffb;
    uVar9 = DAT_00fd2c;
    DAT_00fd2c = uVar9 & 0xfff7;
    return;
  }
  bVar7 = sens_tps_rel;
  if (idle_offidle_tps_thr < bVar7) {
    uVar3 = idle_target_rpm32;
    bVar5 = lib_add_u8_sat(uVar3,idle_offidle_rpm_off1);
    bVar7 = eng_speed_rpm32;
    if ((((bVar5 < bVar7) && (bVar7 = vss_nv_ratio, idle_offidle_vss_ratio_thr < bVar7)) &&
        (bVar7 = vss_speed, idle_offidle_vss_thr < bVar7)) &&
       (((ign_altmode_enable & 8) == 0 || ((fuel_options & 0x40) == 0)))) {
      uVar6 = idle_rpm_over_target_x2();
      idle_offidle_idx = uVar6;
      uVar3 = sens_coolant;
      lib_axis_search_u8_x(0x5acf,uVar3);
      bVar7 = lib_interp1d_u8(0x122c);
      uVar9 = load_pred_filt_fast;
      uVar11 = lib_interp1d_u8_equidistant(0x1237,0x5ac2,uVar9 >> 8);
      uVar9 = lib_interp1d_u8_equidistant(0x121b,0x5ac3,uVar6,(short)((uint)uVar11 >> 0x10));
      iVar1 = (uint)((ushort)uVar11 & 0xff) * (uint)((uVar9 & 0xff) * (ushort)bVar7);
      uVar9 = (ushort)iVar1 >> 8 | (short)((uint)iVar1 >> 0x10) << 8;
      idle_air_offidle_tgt = uVar9;
      if (uVar9 == 0) {
        idle_air_offidle = 0;
        uVar9 = DAT_00fd2c;
        DAT_00fd2c = uVar9 & 0xfffb;
        uVar9 = DAT_00fd2c;
        DAT_00fd2c = uVar9 & 0xfff7;
      }
      else {
        uVar9 = DAT_00fd2c;
        if ((uVar9 & 4) == 0) {
          if (idle_offidle_ramp_steps == 0) {
            idle_offidle_ramp_cnt = 0;
          }
          else {
            uVar9 = idle_air_offidle;
            uVar10 = idle_air_offidle_tgt;
            uVar9 = lib_div_u32_u16_sat((short)((uint)uVar9 * (uint)idle_offidle_ramp_steps),
                                        (short)((uint)uVar9 * (uint)idle_offidle_ramp_steps >> 0x10)
                                        ,uVar10);
            if (0xff < uVar9) {
              uVar9 = 0xff;
            }
            idle_offidle_ramp_cnt = (char)uVar9;
          }
        }
        bVar7 = idle_offidle_ramp_cnt;
        if (bVar7 < idle_offidle_ramp_steps) {
          idle_offidle_ramp_cnt = bVar7 + 1;
          uVar9 = idle_air_offidle_tgt;
          iVar1 = (uint)uVar9 * (uint)(byte)(bVar7 + 1);
          uVar10 = lib_div_u32_u16_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),
                                       idle_offidle_ramp_steps);
          idle_air_offidle = uVar10;
        }
        else {
          uVar10 = idle_air_offidle_tgt;
          idle_air_offidle = uVar10;
        }
        uVar9 = DAT_00fd2c;
        DAT_00fd2c = uVar9 | 4;
        uVar9 = DAT_00fd2c;
        DAT_00fd2c = uVar9 & 0xfff7;
      }
    }
  }
  uVar9 = eng_throttle_flags;
  if ((uVar9 & 0x20) == 0) {
    uVar3 = idle_target_rpm32;
    bVar8 = lib_add_u8_sat(uVar3,idle_offidle_rpm_off2);
    bVar7 = eng_speed_rpm32;
    bVar5 = eng_speed_rpm32;
    if (bVar8 == bVar5 || bVar8 < bVar7) goto LAB_12dabc;
  }
  uVar9 = DAT_00fd2c;
  if ((uVar9 & 8) == 0) {
    uVar9 = DAT_00fd2c;
    DAT_00fd2c = uVar9 & 0xfffb;
    sVar4 = idle_air_offidle_tgt;
    if (sVar4 == 0) {
      idle_air_offidle = 0;
    }
    else {
      uVar9 = DAT_00fd2c;
      DAT_00fd2c = uVar9 | 8;
      DAT_00e11d = idle_offidle_decay_init;
      uVar9 = idle_air_offidle;
      uVar10 = idle_air_offidle_tgt;
      uVar9 = lib_div_u32_u16_sat((short)((uint)uVar9 * (uint)idle_offidle_ramp_div),
                                  (short)((uint)uVar9 * (uint)idle_offidle_ramp_div >> 0x10),uVar10)
      ;
      if (0xff < uVar9) {
        uVar9 = 0xff;
      }
      idle_offidle_ramp_cnt = (char)uVar9;
    }
  }
LAB_12dabc:
  uVar9 = DAT_00fd2c;
  if ((uVar9 & 8) != 0) {
    cVar2 = DAT_00e11d;
    if (cVar2 == '\0') {
      cVar2 = idle_offidle_ramp_cnt;
      if (cVar2 == '\0') {
        idle_air_offidle = 0;
      }
      else {
        cVar2 = idle_offidle_ramp_cnt;
        idle_offidle_ramp_cnt = cVar2 + -1;
        uVar9 = idle_air_offidle_tgt;
        bVar7 = idle_offidle_ramp_cnt;
        uVar10 = lib_div_u32_u16_sat((short)((uint)uVar9 * (uint)bVar7),
                                     (short)((uint)uVar9 * (uint)bVar7 >> 0x10),
                                     idle_offidle_ramp_div);
        idle_air_offidle = uVar10;
      }
    }
    else {
      cVar2 = DAT_00e11d;
      DAT_00e11d = cVar2 + -1;
    }
  }
  return;
}



//////// idle_air_ac_ramp @ 12db0c  size 346
// callers: 138a42

/* [med/b24] [med/sensors_idle_ac] A/C-compressor idle setpoint/pre-load ramp E39A/E3A2 */

ushort idle_air_ac_ramp(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  byte bVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort unaff_r9;
  
  uVar7 = DAT_00fd2c;
  if ((((uVar7 & 0x10) != 0) && (uVar7 = DAT_00fd2c, (uVar7 & 0x20) != 0)) &&
     (cVar1 = idle_dashpot_timer, cVar1 == '\0')) {
    uVar3 = crank_rpm;
    uVar6 = idle_target_rpm;
    uVar7 = lib_absdiff_u16(uVar3,uVar6);
    if ((uVar7 < idle_rpm_deadband) || (sVar5 = idle_air_integrator, sVar5 == idle_integ_marker)) {
      uVar7 = idle_air_integrator;
      uVar2 = idle_air_setpoint;
      if (uVar7 < uVar2) {
        uVar7 = DAT_00fd10;
        if ((uVar7 & 0x200) == 0) {
          uVar7 = (ushort)idle_ac_lerp_d;
        }
        else {
          uVar7 = (ushort)idle_ac_lerp_b;
        }
      }
      else {
        uVar7 = DAT_00fd10;
        if ((uVar7 & 0x200) == 0) {
          uVar7 = (ushort)idle_ac_lerp_c;
        }
        else {
          uVar7 = (ushort)idle_ac_lerp_a;
        }
      }
      uVar3 = idle_air_setpoint;
      uVar6 = idle_air_integrator;
      uVar6 = lib_lerp_u16(uVar3,uVar6,uVar7 << 8);
      idle_air_setpoint = uVar6;
      idle_air_ac_ref = uVar6;
      idle_flag_e051 = idle_ac_latch_val;
      return (ushort)idle_ac_latch_val;
    }
  }
  if ((ac_option_bits & 4) != 0) {
    bVar4 = load_baro_inv;
    if (bVar4 < 0x80) {
      sVar5 = (bVar4 & 0x7f) << 1;
    }
    else {
      sVar5 = 0xff;
    }
    sVar5 = lib_interp1d_u8_equidistant(0x1208,0x5ac2,sVar5);
    unaff_r9 = sVar5 * 0x100;
    uVar7 = idle_air_ac_ref;
    if (unaff_r9 != uVar7) {
      uVar7 = idle_air_ac_ref;
      uVar2 = idle_air_ac_ref;
      if (unaff_r9 == uVar2 || unaff_r9 < uVar7) {
        uVar6 = idle_air_ac_ref;
        uVar6 = lib_sub_u16_floor0(uVar6,idle_ac_ref_rate);
        idle_air_ac_ref = uVar6;
        uVar7 = idle_air_ac_ref;
        uVar2 = idle_air_ac_ref;
        if (unaff_r9 != uVar2 && uVar7 <= unaff_r9) {
          idle_air_ac_ref = unaff_r9;
        }
      }
      else {
        uVar6 = idle_air_ac_ref;
        uVar6 = lib_add_u16_sat(uVar6,idle_ac_ref_rate);
        idle_air_ac_ref = uVar6;
        uVar7 = idle_air_ac_ref;
        if (unaff_r9 < uVar7) {
          idle_air_ac_ref = unaff_r9;
        }
      }
    }
  }
  if (((ac_option_bits & 4) == 0) || (uVar7 = DAT_00fd10, (uVar7 & 0x400) == 0)) {
    uVar6 = idle_air_setpoint;
    uVar7 = lib_lerp_u16(uVar6,idle_setpoint_base,(ushort)idle_setpoint_lerp << 8);
    idle_air_setpoint = uVar7;
  }
  else {
    uVar7 = immo_status_word;
    if (((uVar7 & 0x40) == 0) && (uVar7 = DAT_00fd2c, (uVar7 & 0x40) == 0)) {
      cVar1 = idle_flag_e051;
      if ((cVar1 == '\0') || ((fuel_options & 0x20) != 0)) {
        idle_air_setpoint = idle_ac_setpoint;
        uVar7 = idle_ac_setpoint;
      }
      else {
        uVar7 = idle_air_ac_ref;
        idle_air_setpoint = uVar7;
      }
    }
    else {
      cVar1 = idle_flag_e051;
      if (cVar1 == '\0') {
        idle_air_setpoint = unaff_r9;
        uVar7 = 0;
      }
      else {
        uVar7 = idle_air_ac_ref;
        idle_air_setpoint = uVar7;
      }
    }
  }
  return uVar7;
}



//////// idle_adaptation @ 12dc66  size 296
// callers: 138aa0

/* [med/sensors_idle_ac] learns E7CE when warm idling */

void idle_adaptation(void)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  short sVar6;
  undefined2 uVar7;
  
  uVar4 = DAT_00fd2c;
  if (((((uVar4 & 0x10) != 0) && (uVar4 = DAT_00fd2c, (uVar4 & 0x20) != 0)) &&
      (bVar1 = sens_coolant, idle_adapt_coolant_thr < bVar1)) &&
     ((cVar2 = idle_hold_cnt, cVar2 == '\0' && (cVar2 = idle_dashpot_timer, cVar2 == '\0')))) {
    uVar5 = idle_target_rpm;
    uVar3 = crank_rpm;
    uVar4 = lib_absdiff_u16(uVar5,uVar3);
    if ((((((uVar4 < idle_rpm_deadband) || (sVar6 = idle_air_integrator, sVar6 == idle_integ_marker)
           ) && (((sVar6 = idle_air_ff, sVar6 != 0 && (uVar4 = DAT_00fd2a, (uVar4 & 2) == 0)) &&
                 (cVar2 = idle_up_p28_input, cVar2 == '\0')))) &&
         (((cVar2 = idle_p28_load_comp, cVar2 == '\0' && (uVar4 = DAT_00fd1a, (uVar4 & 4) != 0)) &&
          (uVar4 = eng_throttle_flags, (uVar4 & 4) == 0)))) &&
        (((uVar4 = fuel_start_flags, (uVar4 & 0x80) == 0 && (uVar4 = DAT_00fd90, (uVar4 & 2) == 0))
         && ((uVar4 = DAT_00fd90, (uVar4 & 0x800) == 0 &&
             ((uVar4 = DAT_00fd90, (uVar4 & 0x400) == 0 &&
              (uVar4 = DAT_00fd90, (uVar4 & 0x2000) == 0)))))))) &&
       ((uVar4 = DAT_00fd10, (uVar4 & 0x200) != 0 || ((ac_option_bits & 4) == 0)))) {
      uVar4 = DAT_00fd24;
      if ((uVar4 & 4) == 0) {
        bVar1 = idle_adapt_gain;
      }
      else {
        bVar1 = idle_adapt_gain_alt;
      }
      sVar6 = idle_adapt;
      uVar5 = idle_air_setpoint;
      uVar5 = lib_sub_u16_to_s16_sat(uVar5,idle_setpoint_base);
      uVar5 = lib_mul_s16_u16_hi(uVar5,(ushort)bVar1 << 8);
      uVar5 = lib_add_s16_sat(sVar6,uVar5);
      uVar5 = lib_clamp_s16(uVar5,idle_adapt_clamp_lo,idle_adapt_clamp_hi);
      nv_write_u16_cs(0xe7ce,uVar5);
      uVar5 = idle_adapt;
      sVar6 = lib_add_s16_sat(uVar5,-sVar6);
      uVar5 = idle_air_setpoint;
      uVar5 = lib_add_u16_s16_sat(uVar5,-sVar6);
      idle_air_setpoint = uVar5;
      uVar5 = idle_air_integrator;
      uVar7 = lib_add_u16_s16_sat(uVar5,-sVar6);
      idle_air_integrator = uVar7;
      uVar5 = idle_air_integ_hold;
      uVar3 = DAT_00e3a0;
      uVar5 = lib_clamp_u16(uVar7,uVar5,uVar3);
      idle_air_integrator = uVar5;
    }
  }
  return;
}



//////// idle_air_stall_reset @ 12dd8e  size 80
// callers: 12de7a

/* [med/b24] [med/sensors_idle_ac] re-seeds E390/E39A from coolant tables + baro term */

void idle_air_stall_reset(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  short sVar4;
  undefined2 uVar5;
  
  uVar1 = (ushort)idle_baro_add_gain;
  bVar3 = load_baro_inv;
  uVar2 = sens_coolant;
  sVar4 = lib_interp1d_u8_equidistant(0x11de,0x5ac2,uVar2);
  uVar5 = lib_add_u16_sat(sVar4 << 8,uVar1 * bVar3);
  idle_air_integrator = uVar5;
  uVar2 = sens_coolant;
  sVar4 = lib_interp1d_u8_equidistant(0x11ff,0x5ac2,uVar2);
  uVar5 = lib_add_u16_sat(sVar4 << 8,uVar1 * bVar3);
  idle_air_setpoint = uVar5;
  return;
}



//////// idle_air_start_clear @ 12ddde  size 6
// callers: 12de7a

/* [high/b24] [high/sensors_idle_ac] clears start-air term E396=0 */

void idle_air_start_clear(void)

{
  idle_air_start = 0;
  return;
}



//////// idle_ac_flag_clear @ 12dde4  size 10
// callers: 12de7a 12d160

/* [high/b24] [high/sensors_idle_ac] clears A/C latch E051 when FD10 bit5 set */

void idle_ac_flag_clear(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd10;
  if ((uVar1 & 0x20) != 0) {
    idle_flag_e051 = 0;
  }
  return;
}



//////// idle_in_band_query @ 12ddee  size 46
// callers: 12de7a

/* [high/b24] [high/sensors_idle_ac] returns 1 if idle active and rpm within deadband */

undefined2 idle_in_band_query(void)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar5 = DAT_00fd2c;
  if ((uVar5 & 0x20) != 0) {
    cVar1 = idle_dashpot_timer;
    if (cVar1 == '\0') {
      uVar4 = crank_rpm;
      uVar3 = idle_target_rpm;
      uVar5 = lib_absdiff_u16(uVar4,uVar3);
      if ((uVar5 < idle_rpm_deadband) || (sVar2 = idle_air_integrator, sVar2 == idle_integ_marker))
      {
        return 1;
      }
    }
  }
  return 0;
}



//////// idle_pi_terms_reset @ 12de1c  size 34
// callers: 12d106 12d11a 12d10c 12d100

/* [high/b25] zero idle air PI accumulator/correction terms (E392/E390/E39A/E394/E396) and FD2C.0/.1
    */

void idle_pi_terms_reset(void)

{
  ushort uVar1;
  
  idle_air_ff = 0;
  idle_air_integrator = 0;
  idle_air_setpoint = 0;
  idle_air_dashpot = 0;
  idle_air_start = 0;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xfffd;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xfffe;
  idle_flag_e051 = 0;
  idle_air_ac_ref = 0;
  return;
}



//////// idle_rpm_over_target_x2 @ 12de3e  size 32
// callers: 12d90c

/* [med/b25] return 2*floor0(E169 - idle_target_rpm32), saturated (rpm above idle target, rpm/32) */

undefined1 idle_rpm_over_target_x2(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar1 = eng_speed_rpm32;
  uVar2 = idle_target_rpm32;
  uVar2 = lib_sub_u8_floor0(uVar1,uVar2);
  uVar2 = lib_add_u8_sat(uVar2,uVar2);
  return uVar2;
}



//////// idle_disable @ 12de5e  size 14
// callers: 12c7c0 12cb32

/* [high/b25] idle off: idle_pi_disable, idle_state=0, idle_air_default_calc */

void idle_disable(void)

{
  idle_pi_disable();
  idle_state = 0;
  idle_air_default_calc();
  return;
}



//////// idle_disable_2 @ 12de6c  size 14
// callers: 12c90c

/* [high/b25] duplicate of idle_disable, second entry (caller 0x12C90C) */

void idle_disable_2(void)

{
  idle_pi_disable();
  idle_state = 0;
  idle_air_default_calc();
  return;
}



//////// idle_control @ 12de7a  size 522
// callers: 1388cc

/* [med/b25] top idle governor state machine E3A8 (start/closed-loop/off-idle), task bit6 16ms */

void idle_control(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  byte bVar5;
  char cVar6;
  byte bVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  
  idle_air_feedforward();
  sVar4 = idle_state;
  if (sVar4 == 0) {
    idle_ac_flag_clear();
    uVar8 = idle_target_rpm32;
    bVar5 = lib_add_u8_s8_sat(uVar8,(short)idle_start_exit_band);
    bVar2 = eng_speed_rpm32;
    if ((bVar5 < bVar2) && (uVar3 = eng_throttle_flags, (uVar3 & 0x80) != 0)) {
      uVar3 = DAT_00fd2c;
      DAT_00fd2c = uVar3 & 0xffbf;
      idle_dashpot_timer = idle_dashpot_t_start;
      uVar3 = immo_status_word;
      immo_status_word = uVar3 | 0x40;
      uVar3 = DAT_00fd2c;
      DAT_00fd2c = uVar3 | 0x100;
      idle_hold_cnt = idle_hold_e024_init;
      idle_hold_timer = idle_hold_e048_init;
      idle_cl_air_pos = 0xff;
      idle_state = 1;
      DAT_00e3aa = 0;
      idle_air_stall_reset();
      idle_clear_decel_airboost();
      idle_air_start_clear();
      idle_air_command();
    }
    else {
      idle_air_default_calc();
    }
    goto LAB_12e06e;
  }
  if (sVar4 != 1) {
    if (sVar4 == 2) {
      idle_ac_flag_clear();
      uVar3 = eng_throttle_flags;
      if (((uVar3 & 0x80) == 0) || (uVar3 = fuel_cut_flags, (uVar3 & 0x800) == 0)) {
        if ((ac_option_bits & 4) != 0) {
          uVar3 = DAT_00fd10;
          if ((uVar3 & 0x80) == 0) {
            uVar3 = DAT_00fd10;
            if ((uVar3 & 0x100) != 0) {
              idle_air_closed_loop(4);
            }
          }
          else {
            idle_air_closed_loop(3);
          }
        }
        uVar3 = DAT_00fd10;
        if ((uVar3 & 0x200) == 0) {
          uVar8 = idle_e047_reinit_noac;
          uVar9 = idle_dashpot_t_noac;
        }
        else {
          uVar8 = idle_e047_reinit_ac;
          uVar9 = idle_dashpot_t_ac;
        }
        uVar3 = DAT_00fd96;
        if (((uVar3 & 0x8000) == 0) &&
           ((uVar3 = eng_throttle_flags, (uVar3 & 0x20) != 0 ||
            ((uVar3 = DAT_00fd90, (uVar3 & 0x1000) != 0 &&
             (uVar3 = diag_fault_flags, (uVar3 & 0x1000) != 0)))))) {
          uVar1 = idle_target_rpm32;
          bVar5 = lib_add_u8_sat(uVar1,uVar8);
          bVar2 = eng_speed_rpm32;
          if (((bVar2 <= bVar5) || (uVar3 = DAT_00fd24, (uVar3 & 0x800) != 0)) &&
             ((uVar3 = fuel_cut_flags, (uVar3 & 1) == 0 &&
              (uVar3 = DAT_00fd24, (uVar3 & 0x1000) == 0)))) {
            idle_dashpot_timer = uVar9;
            idle_cl_air_pos = 0xff;
            idle_air_start_clear();
            uVar3 = immo_status_word;
            immo_status_word = uVar3 | 0x40;
            uVar3 = DAT_00fd2c;
            DAT_00fd2c = uVar3 | 0x100;
            idle_state = 1;
            DAT_00e3aa = 0;
            uVar3 = DAT_00fd10;
            if ((((uVar3 & 0x200) == 0) || (uVar3 = DAT_00fd10, (uVar3 & 0x400) != 0)) &&
               ((ac_option_bits & 4) != 0)) {
              idle_air_closed_loop(5);
            }
            idle_cl_enter_outputs();
            goto LAB_12e06e;
          }
        }
        idle_offidle_outputs();
      }
      else {
        uVar3 = DAT_00fd2c;
        DAT_00fd2c = uVar3 | 0x40;
        uVar3 = immo_status_word;
        immo_status_word = uVar3 & 0xffbf;
        uVar3 = DAT_00fd2c;
        DAT_00fd2c = uVar3 & 0xffdf;
        uVar3 = DAT_00fd2c;
        DAT_00fd2c = uVar3 & 0xffef;
        idle_state = 0;
        idle_air_default_calc();
      }
    }
    goto LAB_12e06e;
  }
  uVar3 = eng_throttle_flags;
  if (((uVar3 & 0x80) != 0) && (uVar3 = fuel_cut_flags, (uVar3 & 0x800) != 0)) {
    uVar3 = DAT_00fd2c;
    DAT_00fd2c = uVar3 | 0x40;
    uVar3 = immo_status_word;
    immo_status_word = uVar3 & 0xffbf;
    uVar3 = DAT_00fd2c;
    DAT_00fd2c = uVar3 & 0xffdf;
    uVar3 = DAT_00fd2c;
    DAT_00fd2c = uVar3 & 0xffef;
    uVar3 = DAT_00fd2c;
    DAT_00fd2c = uVar3 & 0xfeff;
    idle_state = 0;
    idle_air_default_calc();
    idle_ac_flag_clear();
    goto LAB_12e06e;
  }
  if ((ac_option_bits & 4) != 0) {
    uVar3 = DAT_00fd10;
    if ((uVar3 & 0x80) == 0) {
      uVar3 = DAT_00fd10;
      if ((uVar3 & 0x100) == 0) {
        cVar6 = idle_in_band_query();
        if (cVar6 == '\0') {
          idle_ac_flag_clear();
        }
      }
      else {
        idle_air_closed_loop(4);
      }
    }
    else {
      idle_air_closed_loop(3);
    }
  }
  uVar3 = DAT_00fd10;
  if ((uVar3 & 0x200) == 0) {
    uVar8 = idle_cl_offidle_band_noac;
  }
  else {
    uVar8 = idle_cl_offidle_band_ac;
  }
  uVar3 = DAT_00fd96;
  if (((uVar3 & 0x8000) == 0) &&
     (((uVar3 = eng_throttle_flags, (uVar3 & 0x20) != 0 ||
       ((uVar3 = DAT_00fd90, (uVar3 & 0x1000) != 0 &&
        (uVar3 = diag_fault_flags, (uVar3 & 0x1000) != 0)))) &&
      (uVar3 = fuel_cut_flags, (uVar3 & 1) == 0)))) {
    uVar9 = idle_target_rpm32;
    bVar5 = lib_add_u8_sat(uVar9,uVar8);
    bVar2 = eng_speed_rpm32;
    if (bVar5 < bVar2) {
      uVar8 = idle_target_rpm32;
      bVar7 = lib_add_u8_sat(uVar8,idle_cl_offidle_band2);
      bVar2 = eng_speed_rpm32;
      bVar5 = eng_speed_rpm32;
      if (((bVar7 == bVar5 || bVar7 < bVar2) || (cVar6 = idle_hold_timer, cVar6 == '\0')) &&
         (uVar3 = DAT_00fd24, (uVar3 & 0x800) == 0)) goto LAB_12df98;
    }
    uVar3 = DAT_00fd24;
    if ((uVar3 & 0x1000) == 0) {
      idle_closed_loop_state();
      goto LAB_12e06e;
    }
  }
LAB_12df98:
  uVar3 = immo_status_word;
  immo_status_word = uVar3 & 0xffbf;
  uVar3 = DAT_00fd2c;
  DAT_00fd2c = uVar3 & 0xffdf;
  uVar3 = DAT_00fd2c;
  DAT_00fd2c = uVar3 & 0xffef;
  uVar3 = DAT_00fd2c;
  DAT_00fd2c = uVar3 & 0xfeff;
  idle_state = 2;
  idle_offidle_outputs();
LAB_12e06e:
  uVar3 = idle_air_cmd;
  if (uVar3 < idle_cmd_min_thr) {
    uVar3 = DAT_00fd2c;
    DAT_00fd2c = uVar3 | 0x80;
  }
  else {
    uVar3 = DAT_00fd2c;
    DAT_00fd2c = uVar3 & 0xff7f;
  }
  return;
}



//////// idle_fast_governor @ 12e084  size 94
// callers: 138992

/* [med/b25] fast proportional correction to idle air pos E121 from signed rpm error E16C (deadband
   0x126F, gain 0x1270) */

void idle_fast_governor(void)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  
  cVar1 = crank_accel;
  if (cVar1 < '\0') {
    cVar1 = crank_accel;
    cVar1 = -cVar1;
  }
  else {
    cVar1 = crank_accel;
  }
  cVar1 = lib_sub_u8_to_s8_sat(cVar1,idle_fast_deadband);
  sVar3 = (short)((short)cVar1 * (ushort)idle_fast_gain) >> 6;
  uVar2 = idle_cl_air_pos;
  if (sVar3 < 0x80) {
    if (sVar3 < -0x80) {
      sVar3 = -0x80;
    }
  }
  else {
    sVar3 = 0x7f;
  }
  uVar2 = lib_add_u8_s8_sat(uVar2,(short)(char)sVar3);
  idle_cl_air_pos = uVar2;
  return;
}



//////// idle_air_default_calc @ 12e0e2  size 88
// callers: 12de6c 12de7a 12de5e 12cb7e

/* [med/b25] default idle air command when PI inactive = curve0x1255(ect)*curve0x1266(load) Q8 */

void idle_air_default_calc(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  uVar1 = load_baro_inv;
  uVar2 = load_baro_inv;
  uVar2 = lib_add_u8_sat(uVar1,uVar2);
  idle_air_default_load = uVar2;
  uVar1 = sens_coolant;
  lib_axis_search_u8_x(0x5ae5,uVar1);
  uVar3 = lib_interp1d_u8((short)&idle_air_init_ect_curve);
  uVar4 = lib_interp1d_u8_equidistant((short)&idle_air_init_load_curve,0x5ac2,uVar2);
  uVar5 = lib_mul_u16_q8_sat16((uVar3 & 0xff) * (uVar4 & 0xff),0x800);
  idle_air_cmd = uVar5;
  return;
}



//////// idle_pi_disable @ 12e13a  size 36
// callers: 12de6c 12de5e

/* [high/b25] disable idle PI loop, clear FD2C.4/.5/.6/.8 FD6E.6 and E3A4/E047/E048/E121/E024/E3A6
    */

void idle_pi_disable(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 | 0x40;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xffef;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xffdf;
  uVar1 = immo_status_word;
  immo_status_word = uVar1 & 0xffbf;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xfeff;
  idle_air_cmd = 0;
  idle_dashpot_timer = 0;
  idle_hold_timer = 0;
  idle_cl_air_pos = 0;
  idle_hold_cnt = 0;
  DAT_00e3a6 = 0;
  return;
}



//////// idle_offidle_outputs @ 12e15e  size 26
// callers: 12de7a

/* [med/b25] off-idle output helper: 12D160(1),132414,12D7A2(1),12D87A,idle_air_command */

void idle_offidle_outputs(void)

{
  idle_air_closed_loop(1);
  idle_calc_decel_airboost();
  idle_air_dashpot(1);
  idle_air_start();
  idle_air_command();
  return;
}



//////// idle_closed_loop_state @ 12e178  size 244
// callers: 12de7a

/* [med/b25] closed-loop sub-state machine E3AA, gates off-idle vs closed-loop by E121 vs cal
   0x1253/0x1254 */

void idle_closed_loop_state(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  
  sVar4 = DAT_00e3aa;
  if (sVar4 != 0) {
    if (sVar4 != 1) {
      if (sVar4 == 2) {
        bVar2 = idle_cl_air_pos;
        if ((idle_cl_exit_thr < bVar2) &&
           ((uVar5 = DAT_00fd10, (uVar5 & 0x200) != 0 || ((ac_option_bits & 4) == 0)))) {
          uVar5 = DAT_00fd2c;
          DAT_00fd2c = uVar5 & 0xffef;
          uVar5 = DAT_00fd2c;
          DAT_00fd2c = uVar5 | 0x100;
          DAT_00e3aa = 0;
          idle_cl_enter_outputs();
          return;
        }
        uVar5 = fuel_enrich_flags;
        if ((((uVar5 & 0x8000) == 0) && (uVar5 = DAT_00fd90, (uVar5 & 0x80) == 0)) &&
           ((uVar5 = DAT_00fd90, (uVar5 & 0x1000) == 0 ||
            (uVar5 = diag_fault_flags, (uVar5 & 0x1000) == 0)))) {
          uVar5 = DAT_00fd2c;
          DAT_00fd2c = uVar5 | 0x20;
          DAT_00e3aa = 1;
          idle_cl_outputs_b();
          return;
        }
        idle_cl_outputs_a();
      }
      return;
    }
    bVar2 = idle_cl_air_pos;
    if ((idle_cl_exit_thr < bVar2) &&
       ((uVar5 = DAT_00fd10, (uVar5 & 0x200) != 0 || ((ac_option_bits & 4) == 0)))) {
      uVar5 = DAT_00fd2c;
      DAT_00fd2c = uVar5 & 0xffef;
      uVar5 = DAT_00fd2c;
      DAT_00fd2c = uVar5 & 0xffdf;
      uVar5 = DAT_00fd2c;
      DAT_00fd2c = uVar5 | 0x100;
      DAT_00e3aa = 0;
      idle_cl_enter_outputs();
      return;
    }
    uVar5 = fuel_enrich_flags;
    if ((((uVar5 & 0x8000) == 0) && (uVar5 = DAT_00fd90, (uVar5 & 0x80) == 0)) &&
       ((uVar5 = DAT_00fd90, (uVar5 & 0x1000) == 0 ||
        (uVar5 = diag_fault_flags, (uVar5 & 0x1000) == 0)))) {
      idle_cl_outputs_b();
      return;
    }
    uVar5 = DAT_00fd2c;
    DAT_00fd2c = uVar5 & 0xffdf;
    DAT_00e3aa = 2;
    idle_cl_outputs_a();
    return;
  }
  bVar2 = idle_cl_air_pos;
  if (idle_cl_enter_thr <= bVar2) {
LAB_12e1d4:
    idle_cl_enter_outputs();
    return;
  }
  cVar1 = idle_dashpot_timer;
  if (cVar1 != '\0') {
    bVar3 = eng_speed_rpm32;
    bVar2 = idle_target_rpm32;
    if (bVar2 <= bVar3) goto LAB_12e1d4;
  }
  uVar5 = DAT_00fd2c;
  DAT_00fd2c = uVar5 | 0x10;
  uVar5 = fuel_enrich_flags;
  if ((((uVar5 & 0x8000) == 0) && (uVar5 = DAT_00fd90, (uVar5 & 0x80) == 0)) &&
     ((uVar5 = DAT_00fd90, (uVar5 & 0x1000) == 0 ||
      (uVar5 = diag_fault_flags, (uVar5 & 0x1000) == 0)))) {
    uVar5 = DAT_00fd2c;
    DAT_00fd2c = uVar5 & 0xfeff;
    uVar5 = DAT_00fd2c;
    DAT_00fd2c = uVar5 | 0x20;
    DAT_00e3aa = 1;
    idle_cl_outputs_b();
    return;
  }
  uVar5 = DAT_00fd2c;
  DAT_00fd2c = uVar5 & 0xfeff;
  DAT_00e3aa = 2;
  idle_cl_outputs_a();
  return;
}



//////// idle_cl_enter_outputs @ 12e26c  size 40
// callers: 12de7a 12e178

/* [med/b25] closed-loop entry output helper (12D160(2),132414,12D7A2(1),air_command) */

void idle_cl_enter_outputs(void)

{
  ushort uVar1;
  
  if (((ac_option_bits & 4) != 0) && (uVar1 = DAT_00fd10, (uVar1 & 0x200) == 0)) {
    idle_air_closed_loop(0);
  }
  idle_air_closed_loop(2);
  idle_calc_decel_airboost();
  idle_air_dashpot(1);
  idle_air_command();
  return;
}



//////// idle_cl_outputs_a @ 12e294  size 22
// callers: 12e178

/* [high/b25] closed-loop output helper (12D160(0),132414,12D7A2(0),air_command) */

void idle_cl_outputs_a(void)

{
  idle_air_closed_loop(0);
  idle_calc_decel_airboost();
  idle_air_dashpot(0);
  idle_air_command();
  return;
}



//////// idle_cl_outputs_b @ 12e2aa  size 22
// callers: 12e178

/* [high/b25] duplicate of idle_cl_outputs_a, second entry */

void idle_cl_outputs_b(void)

{
  idle_air_closed_loop(0);
  idle_calc_decel_airboost();
  idle_air_dashpot(0);
  idle_air_command();
  return;
}



//////// idle_air_command @ 12e2c0  size 128
// callers: 12e26c 12de7a 12e2aa 12e15e 12e294

/* [med/b25] assemble idle air cmd E3A4 = ff+terms+PI (E3A6=E390+E44A+E394); fallback curve 0x27B8
   when FD24.12 */

void idle_air_command(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar3 = DAT_00fd24;
  if ((uVar3 & 0x1000) == 0) {
    uVar2 = idle_decel_airboost;
    uVar4 = idle_air_dashpot;
    uVar2 = lib_add_s16_sat(uVar2,uVar4);
    uVar4 = idle_air_integrator;
    uVar2 = lib_add_u16_s16_sat(uVar4,uVar2);
    DAT_00e3a6 = uVar2;
    uVar4 = idle_air_start;
    uVar2 = lib_add_u16_sat(uVar4,uVar2);
    uVar4 = idle_air_offidle;
    uVar2 = lib_add_u16_sat(uVar4,uVar2);
    uVar4 = idle_air_ff;
    uVar4 = lib_add_u16_sat(uVar4,uVar2);
    idle_air_cmd = uVar4;
  }
  else {
    uVar1 = eng_speed_rpm32;
    uVar3 = lib_sub_u8_floor0(uVar1,0x32);
    uVar3 = (uVar3 & 0xff) * 2;
    if (0xff < uVar3) {
      uVar3 = 0xff;
    }
    idle_cmd_fallback_idx = (char)uVar3;
    lib_axis_search_u8_x(0x5adb,uVar3 & 0xff);
    uVar4 = lib_interp1d_u16((short)&idle_ff_fallback_curve);
    idle_air_cmd = uVar4;
  }
  return;
}



//////// idle_target_rpm_call @ 12e340  size 6
// callers: 12c7c0

/* [high/b25] wrapper tail-calling idle_target_rpm (caller 0x12C7C0) */

void idle_target_rpm_call(void)

{
  idle_target_rpm();
  return;
}



//////// idle_target_rpm_call2 @ 12e346  size 6
// callers: 12c9d6

/* [high/b25] wrapper tail-calling idle_target_rpm (caller 0x12C9D6) */

void idle_target_rpm_call2(void)

{
  idle_target_rpm();
  return;
}



//////// idle_batt_adapt_reset @ 12e34c  size 14
// callers: 12ca90 138186

/* [med/b25] reset idle-up adaptation counter E685=0 on mode 0 or 5 */

void idle_batt_adapt_reset(short param_1)

{
  if ((param_1 == 0) || (param_1 == 5)) {
    idle_batt_adapt = 0;
  }
  return;
}



//////// idle_target_rpm @ 12e35a  size 642
// callers: 12e340 12e346 1389e6

/* [high/b25] idle target E124 (rpm/16) from coolant curve 0x127B plus A/C/decel/battery/floor
   idle-ups */

void idle_target_rpm(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  
  uVar1 = DAT_00fd24;
  if ((uVar1 & 4) == 0) {
    uVar5 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant((short)&idle_target_curve,0x5ac3,uVar5);
    idle_target_base = uVar5;
    bVar10 = 0;
    bVar11 = idle_target_ac;
  }
  else {
    uVar5 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant((short)&idle_target_curve_alt,0x5ac3,uVar5);
    idle_target_base = uVar5;
    bVar10 = 2;
    bVar11 = idle_target_ac_alt;
  }
  uVar6 = fuel_afterstart_idle_term();
  idle_target_decay = uVar6;
  uVar5 = idle_target_base;
  bVar7 = lib_add_u8_sat(uVar5,uVar6);
  uVar1 = eng_throttle_flags;
  if (((uVar1 & 0x2000) == 0) || (uVar1 = DAT_00fd2c, (uVar1 & 0x200) != 0)) {
    cVar2 = idle_ac_ramp_timer;
    if (cVar2 == '\0') {
      uVar1 = eng_throttle_flags;
      if ((uVar1 & 0x2000) == 0) {
        uVar5 = idle_up_ac;
        uVar5 = lib_sub_u8_floor0(uVar5,idle_ac_ramp_step);
        idle_up_ac = uVar5;
      }
      else {
        bVar9 = idle_up_ac;
        if (bVar11 != bVar9) {
          bVar9 = idle_up_ac;
          bVar8 = idle_up_ac;
          if (bVar11 == bVar8 || bVar11 < bVar9) {
            uVar5 = idle_up_ac;
            uVar5 = lib_sub_u8_floor0(uVar5,idle_ac_ramp_step);
            idle_up_ac = uVar5;
            bVar9 = idle_up_ac;
            bVar8 = idle_up_ac;
            if (bVar11 != bVar8 && bVar9 <= bVar11) {
              idle_up_ac = bVar11;
            }
          }
          else {
            uVar5 = idle_up_ac;
            uVar5 = lib_add_u8_sat(uVar5,idle_ac_ramp_step);
            idle_up_ac = uVar5;
            bVar9 = idle_up_ac;
            if (bVar11 < bVar9) {
              idle_up_ac = bVar11;
            }
          }
        }
      }
      idle_ac_ramp_timer = idle_ac_ramp_interval;
    }
  }
  else {
    uVar5 = idle_target;
    idle_up_ac = uVar5;
  }
  uVar1 = DAT_00fd2c;
  if (((uVar1 & 0x400) == 0) && (uVar1 = DAT_00fd24, (uVar1 & 0x800) != 0)) {
    uVar5 = idle_target;
    idle_up_decel = uVar5;
    idle_decel_ramp_timer = 0;
  }
  else {
    cVar2 = idle_decel_ramp_timer;
    if (((cVar2 == '\0') &&
        ((cVar2 = idle_up_decel, cVar2 != idle_decel_ramp_target ||
         (uVar1 = DAT_00fd24, (uVar1 & 0x800) == 0)))) &&
       ((cVar2 = idle_up_decel, cVar2 != '\0' || (uVar1 = DAT_00fd24, (uVar1 & 0x800) != 0)))) {
      uVar1 = DAT_00fd24;
      if ((uVar1 & 0x800) == 0) {
        uVar5 = idle_up_decel;
        uVar5 = lib_sub_u8_floor0(uVar5,idle_decel_ramp_step);
        idle_up_decel = uVar5;
      }
      else {
        bVar8 = lib_sub_u8_floor0(idle_decel_ramp_target,idle_decel_ramp_step);
        bVar11 = idle_up_decel;
        bVar9 = idle_up_decel;
        if (bVar8 == bVar9 || bVar8 < bVar11) {
          bVar9 = lib_add_u8_sat(idle_decel_ramp_target,idle_decel_ramp_step);
          bVar11 = idle_up_decel;
          if (bVar9 < bVar11) {
            uVar5 = idle_up_decel;
            uVar5 = lib_sub_u8_floor0(uVar5,idle_decel_ramp_step);
            idle_up_decel = uVar5;
          }
          else {
            idle_up_decel = idle_decel_ramp_target;
          }
        }
        else {
          uVar5 = idle_up_decel;
          uVar5 = lib_add_u8_sat(uVar5,idle_decel_ramp_step);
          idle_up_decel = uVar5;
        }
      }
      idle_decel_ramp_timer = idle_decel_ramp_interval;
    }
  }
  uVar1 = DAT_00fd24;
  uVar3 = DAT_00fd2c;
  DAT_00fd2c = uVar3 & 0xfbff | ((uVar1 & 0x800) >> 0xb) << 10;
  uVar1 = eng_throttle_flags;
  if (((uVar1 & 4) == 0) || (bVar11 = sens_coolant, idle_min_ect_thr < bVar11)) {
    uVar1 = eng_throttle_flags;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = (short)&idle_target_min + (ushort)bVar10;
      bVar11 = idle_up_ac;
      if (*(byte *)((uint3)uVar1 + 0x108000) < bVar11) {
        bVar11 = idle_up_ac;
      }
      else {
        bVar11 = *(byte *)((uint3)uVar1 + 0x108000);
      }
    }
    else {
      bVar11 = idle_up_ac;
    }
  }
  else {
    uVar1 = (short)&idle_target_min + (ushort)(byte)(bVar10 + 1);
    bVar11 = idle_up_ac;
    if (*(byte *)((uint3)uVar1 + 0x108000) < bVar11) {
      bVar11 = idle_up_ac;
    }
    else {
      bVar11 = *(byte *)((uint3)uVar1 + 0x108000);
    }
  }
  uVar5 = idle_batt_adapt;
  bVar10 = lib_add_u8_sat(idle_batt_up_base,uVar5);
  uVar1 = DAT_00fd90;
  if (((uVar1 & 0x2000) == 0) || (uVar1 = diag_fault_flags, (uVar1 & 0x2000) == 0)) {
    bVar9 = 0;
  }
  else {
    bVar9 = DAT_109279;
  }
  if (bVar9 < bVar10) {
    bVar9 = bVar10;
  }
  bVar8 = idle_up_p28_input;
  if (bVar9 < bVar8) {
    bVar9 = idle_up_p28_input;
  }
  bVar8 = idle_up_batt;
  if (bVar9 < bVar8) {
    bVar9 = idle_up_batt;
  }
  if (bVar9 < bVar11) {
    bVar9 = bVar11;
  }
  bVar8 = idle_up_decel;
  if (bVar9 < bVar8) {
    bVar9 = idle_up_decel;
  }
  bVar8 = idle_up_thermal;
  if (bVar9 < bVar8) {
    bVar9 = idle_up_thermal;
  }
  if (bVar7 <= bVar9) {
    bVar7 = bVar9;
  }
  idle_target = bVar7;
  idle_target_rpm32 = bVar7 >> 1;
  bVar7 = idle_target;
  idle_target_rpm = (ushort)bVar7 << 4;
  idle_target_batt_dbg = bVar10;
  idle_target_floor_dbg = bVar11;
  uVar4 = DAT_00fd2c;
  uVar3 = eng_throttle_flags;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xfdff | ((uVar3 & 0x2000) >> 0xd) << 9;
  return;
}



//////// ign_idle_advance_calc @ 12e5dc  size 214
// callers: 12baa0

/* [med/b25] closed-throttle ignition advance E127 (target-rise term + ect curve 0x129D + A/C -
   subs) */

void ign_idle_advance_calc(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
  uVar1 = idle_target;
  uVar2 = idle_target_base;
  uVar4 = lib_sub_u8_floor0(uVar1,uVar2);
  if (ign_idle_adv_tgt_max < (byte)((uVar4 & 0xff) * (ushort)ign_idle_adv_tgt_gain >> 8)) {
    uVar4 = (ushort)ign_idle_adv_tgt_max;
  }
  else {
    uVar1 = idle_target;
    uVar2 = idle_target_base;
    uVar4 = lib_sub_u8_floor0(uVar1,uVar2);
    uVar4 = (short)((uVar4 & 0xff) * (ushort)ign_idle_adv_tgt_gain) >> 8 & 0xff;
  }
  uVar1 = sens_coolant;
  lib_axis_search_u8_x(0x5acf,uVar1);
  uVar5 = lib_interp1d_u8((short)&ign_idle_adv_ect);
  sVar6 = uVar4 + (uVar5 & 0xff);
  uVar4 = DAT_00fd24;
  if ((uVar4 & 4) != 0) {
    uVar1 = sens_coolant;
    lib_axis_search_u8_x(0x5acf,uVar1);
    uVar4 = lib_interp1d_u8((short)&ign_idle_adv_ect_alt);
    sVar6 = sVar6 + (uVar4 & 0xff);
  }
  uVar4 = DAT_00fd72;
  if ((uVar4 & 0x400) != 0) {
    uVar4 = DAT_00fd24;
    if ((uVar4 & 4) == 0) {
      uVar1 = ac_torque;
      uVar4 = lib_interp1d_u8_equidistant(0x12b3,0x5ac2,uVar1);
      sVar6 = sVar6 + (uVar4 & 0xff);
    }
    else {
      uVar1 = ac_torque;
      uVar4 = lib_interp1d_u8_equidistant(0x12bc,0x5ac2,uVar1);
      sVar6 = sVar6 + (uVar4 & 0xff);
    }
  }
  bVar3 = idle_p28_load_comp;
  uVar4 = fuel_afterstart_idle_spark();
  sVar6 = (sVar6 - (ushort)bVar3) - (uVar4 & 0xff);
  if (sVar6 < 0x100) {
    if (sVar6 < 0) {
      sVar6 = 0;
    }
  }
  else {
    sVar6 = 0xff;
  }
  ign_idle_adv = (char)sVar6;
  return;
}



//////// idle_batt_adapt_step @ 12e6b2  size 124
// callers: 

/* [med/b25] step idle-up adapt counter E685 within cal 0x12C7..0x12C8 by state (0x10 up/0x20 down);
   DEAD CODE (no callers) */

undefined1 idle_batt_adapt_step(char param_1,char param_2)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  undefined1 uVar5;
  
  bVar4 = lib_sub_u8_floor0(idle_batt_up_max,idle_batt_up_base);
  if (bVar4 == 0) {
    uVar5 = 0xfd;
  }
  else if (param_1 == '\x10') {
    bVar1 = idle_batt_adapt;
    bVar2 = idle_batt_adapt;
    if (bVar4 == bVar2 || bVar4 < bVar1) {
      uVar5 = 0xfe;
    }
    else if (param_2 == '\0') {
      cVar3 = idle_batt_adapt;
      idle_batt_adapt = cVar3 + '\x01';
      uVar5 = 0xff;
    }
    else {
      uVar5 = 0xfc;
    }
  }
  else if (param_1 == ' ') {
    cVar3 = idle_batt_adapt;
    if (cVar3 == '\0') {
      uVar5 = 0xfe;
    }
    else if (param_2 == '\0') {
      cVar3 = idle_batt_adapt;
      idle_batt_adapt = cVar3 + -1;
      uVar5 = 0xff;
    }
    else {
      uVar5 = 0xfc;
    }
  }
  else {
    uVar5 = 0xfb;
  }
  return uVar5;
}



//////// idle_batt_adapt_clamp @ 12e72e  size 24
// callers: 138a64

/* [med/b25] reset E685=0 if it exceeds band (cal 0x12C8 - cal 0x12C7) */

void idle_batt_adapt_clamp(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = lib_sub_u8_floor0(idle_batt_up_max,idle_batt_up_base);
  bVar1 = idle_batt_adapt;
  if (bVar2 < bVar1) {
    idle_batt_adapt = 0;
  }
  return;
}



//////// inj_prime_publish @ 12e746  size 48
// callers: 1397b8 1397e4 13971a

/* [med/b25] publish hand priming pulse E234->F960, copy FD4A.7-.10 enable bits to FDB8.0-.3 */

void inj_prime_publish(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar4 = DAT_00fdb8;
  uVar3 = inj_cyl_flags_a;
  uVar5 = DAT_00fdb8;
  DAT_00fdb8 = uVar5 & 0xfffe | (uVar3 & 0x80) >> 7;
  uVar4 = DAT_00fdb8;
  uVar3 = inj_cyl_flags_a;
  uVar5 = DAT_00fdb8;
  DAT_00fdb8 = uVar5 & 0xfffd | ((uVar3 & 0x100) >> 8) << 1;
  uVar4 = DAT_00fdb8;
  uVar3 = inj_cyl_flags_a;
  uVar5 = DAT_00fdb8;
  DAT_00fdb8 = uVar5 & 0xfffb | ((uVar3 & 0x200) >> 9) << 2;
  uVar4 = DAT_00fdb8;
  uVar3 = inj_cyl_flags_a;
  uVar5 = DAT_00fdb8;
  DAT_00fdb8 = uVar5 & 0xfff7 | ((uVar3 & 0x400) >> 10) << 3;
  uVar3 = fuel_film_flags;
  if ((uVar3 & 4) == 0) {
    bVar1 = inj_prime_pw;
    inj_prime_pw_2 = (ushort)bVar1;
    uVar2 = inj_prime_const_1d4c;
    DAT_00f75f = uVar2;
    return;
  }
  inj_prime_pw_2 = 0;
  inj_pins_set_high();
  return;
}



//////// inj_load_isr_vars @ 12e776  size 200
// callers: 1397e4 13992a

/* [high/b25] load PW E522/E524->F96A/F972, start offsets E238/E239->F962/F966, raise XP2 (CC15IC)
    */

void inj_load_isr_vars(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  
  inj_pw_delta = 0;
  uVar5 = fuel_film_flags;
  if ((uVar5 & 2) == 0) {
    uVar2 = PSW;
    uVar5 = DAT_00fdbc;
    DAT_00fdbc = uVar5 & 0xfffe | (uVar2 & 4) >> 2;
    uVar2 = PSW;
    uVar5 = DAT_00fdbc;
    DAT_00fdbc = uVar5 & 0xfffd | ((uVar2 & 4) >> 2) << 1;
    uVar2 = PSW;
    uVar5 = DAT_00fdbc;
    DAT_00fdbc = uVar5 & 0xfffb | uVar2 & 4;
    uVar2 = PSW;
    uVar5 = DAT_00fdbc;
    DAT_00fdbc = uVar5 & 0xfff7 | ((uVar2 & 4) >> 2) << 3;
    uVar5 = fuel_film_flags;
    if ((((uVar5 & 0x10) != 0) && (uVar5 = flags_fd16, (uVar5 & 0x400) == 0)) &&
       (sVar1 = inj_pw_b, sVar1 != 0)) {
      sVar1 = inj_pw_slot0;
      sVar4 = inj_pw_b;
      sVar1 = sVar1 - sVar4;
      if (sVar1 < 0) {
        sVar4 = -sVar1;
      }
      else {
        sVar4 = sVar1;
      }
      if (0x32 < sVar4) {
        inj_pw_delta = sVar1;
      }
    }
  }
  else {
    uVar5 = DAT_00fdbc;
    DAT_00fdbc = uVar5 | 1;
    uVar5 = DAT_00fdbc;
    DAT_00fdbc = uVar5 | 2;
    uVar5 = DAT_00fdbc;
    DAT_00fdbc = uVar5 | 4;
    uVar5 = DAT_00fdbc;
    DAT_00fdbc = uVar5 | 8;
  }
  uVar5 = 0;
  do {
    uVar2 = uVar5 << 1;
    *(undefined2 *)((int3)&inj_pw_a + (uint3)uVar2) =
         *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)(uVar5 << 2));
    *(undefined2 *)((int3)&inj_pw_b + (uint3)uVar2) =
         *(undefined2 *)((int3)&inj_pw_slot0 + (uint3)(uVar5 << 2));
    (&inj_start_ofs_a)[uVar5] = (byte)(&inj_angle_early0)[uVar2] >> 1;
    (&inj_start_ofs_b)[uVar5] = (byte)(&inj_angle_start0)[uVar2] >> 1;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 4);
  inj_start_window = 0x78;
  uVar3 = DAT_00fdb8;
  uVar5 = inj_cyl_flags_a;
  uVar2 = DAT_00fdb8;
  DAT_00fdb8 = uVar2 & 0xfffe | (uVar5 & 0x80) >> 7;
  uVar3 = DAT_00fdb8;
  uVar5 = inj_cyl_flags_a;
  uVar2 = DAT_00fdb8;
  DAT_00fdb8 = uVar2 & 0xfffd | ((uVar5 & 0x100) >> 8) << 1;
  uVar3 = DAT_00fdb8;
  uVar5 = inj_cyl_flags_a;
  uVar2 = DAT_00fdb8;
  DAT_00fdb8 = uVar2 & 0xfffb | ((uVar5 & 0x200) >> 9) << 2;
  uVar3 = DAT_00fdb8;
  uVar5 = inj_cyl_flags_a;
  uVar2 = DAT_00fdb8;
  DAT_00fdb8 = uVar2 & 0xfff7 | ((uVar5 & 0x400) >> 10) << 3;
  __atomic(1);
  uVar5 = CC15IC;
  CC15IC = uVar5 & 0xff3f | 0xc0;
  return;
}



//////// inj_clear_pulses @ 12e83e  size 54
// callers: 12c9d6

/* [high/b25] zero ISR injection buffers and drop injector pins (hw_outputs_off_cc11_14) */

void inj_clear_pulses(void)

{
  ushort uVar1;
  
  inj_start_window = 0x78;
  uVar1 = 0;
  do {
    *(undefined2 *)((int3)&inj_pw_a + (uint3)(uVar1 << 1)) = 0;
    *(undefined2 *)((int3)&inj_pw_b + (uint3)(uVar1 << 1)) = 0;
    (&inj_start_ofs_a)[uVar1] = 0;
    (&inj_start_ofs_b)[uVar1] = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  hw_outputs_off_cc11_14();
  return;
}



//////// inj_output_test_apply @ 12e874  size 26
// callers: 12c7c0

/* [med/b25] injector actuator-test/cut: force off (FD2C.11,FDBA) when 13D960 true else release */

void inj_output_test_apply(void)

{
  ushort uVar1;
  char cVar2;
  
  cVar2 = immo_alt_is_authorized();
  if (cVar2 == '\0') {
    inj_outputs_release();
    return;
  }
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 | 0x800;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 | 1;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 | 2;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 | 4;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 | 8;
  return;
}



//////// inj_force_off_wrap @ 12e88e  size 6
// callers: 12c8a2

/* [high/b25] wrapper tail-calling inj_outputs_force_off (caller 0x12C8A2) */

void inj_force_off_wrap(void)

{
  inj_outputs_force_off();
  return;
}



//////// inj_fire_async_pulse @ 12e894  size 72
// callers: 139b56

/* [med/b25] fire extra async injection pulse on cyl param_1 width param_2 (FDBE mask, XP2) */

void inj_fire_async_pulse(short param_1,undefined2 param_2)

{
  ushort uVar1;
  
  inj_pw_delta = 0;
  inj_extra_pulse_2 = param_2;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 | 1;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 | 2;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 | 4;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 | 8;
  if (param_1 == 0) {
    uVar1 = DAT_00fdbe;
    DAT_00fdbe = uVar1 & 0xfffe;
  }
  else if (param_1 == 1) {
    uVar1 = DAT_00fdbe;
    DAT_00fdbe = uVar1 & 0xfffd;
  }
  else if (param_1 == 2) {
    uVar1 = DAT_00fdbe;
    DAT_00fdbe = uVar1 & 0xfffb;
  }
  else if (param_1 == 3) {
    uVar1 = DAT_00fdbe;
    DAT_00fdbe = uVar1 & 0xfff7;
  }
  __atomic(1);
  uVar1 = CC15IC;
  CC15IC = uVar1 & 0xff3f | 0xc0;
  inj_extra_pulse_2 = 0;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 & 0xfffe;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 & 0xfffd;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 & 0xfffb;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 & 0xfff7;
  return;
}



//////// inj_force_off_wrap2 @ 12e8dc  size 6
// callers: 13d980

/* [high/b25] wrapper tail-calling inj_outputs_force_off (caller 0x13D980) */

void inj_force_off_wrap2(void)

{
  inj_outputs_force_off();
  return;
}



//////// inj_release_wrap @ 12e8e2  size 6
// callers: 13d980

/* [high/b25] wrapper tail-calling inj_outputs_release (caller 0x13D980) */

void inj_release_wrap(void)

{
  inj_outputs_release();
  return;
}



//////// inj_outputs_force_off @ 12e8e8  size 24
// callers: 12e8dc 12e88e

/* [high/b25] force injector outputs off: set FD2C.11, mask FDBC.0-.3 and FDBA.0-.3, refresh
   (117F3A) */

void inj_outputs_force_off(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 | 0x800;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 1;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 2;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 4;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 8;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 | 1;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 | 2;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 | 4;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 | 8;
  inj_pins_set_high();
  return;
}



//////// inj_outputs_release @ 12e900  size 12
// callers: 12e874 12e8e2

/* [high/b25] release injector outputs: clear FD2C.11 and FDBA.0-.3 */

void inj_outputs_release(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xf7ff;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 & 0xfffe;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 & 0xfffd;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 & 0xfffb;
  uVar1 = DAT_00fdba;
  DAT_00fdba = uVar1 & 0xfff7;
  return;
}



//////// knk_eval_cylinder @ 12e90c  size 1132
// callers: 138706

/* [high/b25] per-segment knock normalise/background/ratio/detect FD2C.13 + next window setup + chip
   param calc */

void knk_eval_cylinder(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  char cVar5;
  undefined2 uVar6;
  short sVar7;
  ushort uVar8;
  undefined1 unaff_RL6;
  ushort uVar9;
  ushort local_e;
  ushort local_a;
  
  uVar4 = load_map_pred;
  uVar9 = load_pred_filt_fast;
  uVar4 = lib_absdiff_u8(uVar4,uVar9 >> 8);
  knk_load_transient = uVar4;
  cVar5 = knock_win_cyl;
  knk_cyl = cVar5;
  if (cVar5 == '\0') {
    knk_cyl = 4;
  }
  cVar5 = knk_cyl;
  knk_cyl = cVar5 + -1;
  knk_sensor_diag();
  uVar9 = flags_fd1e;
  if ((uVar9 & 0x4000) == 0) {
    uVar6 = knk_integrator_adc;
    uVar6 = lib_mul_u16_q8_sat16((ushort)DAT_111e41 << 8,uVar6);
    uVar6 = lib_sub_u16_floor0(uVar6,DAT_111e42);
    knk_signal_scaled = uVar6;
    uVar9 = immo_status_word;
    if ((uVar9 & 1) == 0) {
      uVar9 = knk_signal_scaled;
      uVar9 = uVar9 / knk_signal_divisor;
      if (0xff < uVar9) {
        uVar9 = 0xff;
      }
      bVar1 = knk_cyl;
      (&knk_signal)[bVar1] = (char)uVar9;
    }
    else {
      bVar1 = knk_cyl;
      uVar9 = knk_signal_scaled;
      if (uVar9 / *(byte *)((uint3)(bVar1 + 0xe687 & 0x3fff) + 0x108000) < 0x100) {
        uVar9 = knk_signal_scaled;
        uVar4 = (undefined1)(uVar9 / *(byte *)((uint3)(bVar1 + 0xe687 & 0x3fff) + 0x108000));
      }
      else {
        uVar4 = 0xff;
      }
      bVar1 = knk_cyl;
      (&knk_signal)[bVar1] = uVar4;
    }
    bVar2 = fuel_warmup_map_sel;
    bVar1 = load_map_rel;
    if (*(byte *)((uint3)bVar2 + 0x109406) < bVar1) {
      uVar9 = DAT_00fd2c;
      DAT_00fd2c = uVar9 | 0x8000;
    }
    else {
      uVar9 = DAT_00fd2c;
      DAT_00fd2c = uVar9 & 0x7fff;
    }
    cVar5 = knk_settle_count;
    if (cVar5 == '\0') {
      uVar9 = DAT_00fd90;
      if ((uVar9 & 0x200) == 0) {
        bVar1 = knk_cyl;
        uVar6 = lib_add_u16_sat((&knk_background)[bVar1],knk_ratio_bg_add);
        bVar1 = knk_cyl;
        bVar2 = fuel_warmup_map_sel;
        sVar7 = lib_sub_u16_floor0((&knk_signal)[bVar1],*(undefined1 *)((uint3)bVar2 + 0x1092da));
        bVar1 = fuel_warmup_map_sel;
        uVar6 = lib_muldiv_u16_sat(sVar7 * (ushort)*(byte *)((uint3)bVar1 + 0x1092ee),0x4000,uVar6);
        bVar1 = knk_cyl;
        uVar9 = (ushort)bVar1 * 2 + 0xe3ba;
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0x108000) = uVar6;
        bVar2 = sens_coolant;
        if ((((knk_ect_min < bVar2) && (bVar2 = eng_speed_rpm32, bVar2 < knk_rpm_max)) &&
            (uVar8 = eng_throttle_flags, (uVar8 & 0x20) == 0)) &&
           ((uVar8 = DAT_00fd2e, (uVar8 & 2) == 0 && (uVar8 = DAT_00fd2c, (uVar8 & 0x4000) == 0))))
        {
          uVar8 = DAT_00fd2c;
          DAT_00fd2c = uVar8 | 0x1000;
        }
        else {
          uVar8 = DAT_00fd2c;
          DAT_00fd2c = uVar8 & 0xefff;
        }
        uVar8 = eng_throttle_flags;
        if ((uVar8 & 0x40) == 0) {
          local_e = *(ushort *)((uint3)bVar1 * 2 + 0x10a7d4);
        }
        else {
          local_e = *(ushort *)((uint3)bVar1 * 2 + 0x10a7cc);
        }
        uVar8 = DAT_00fd2c;
        if (((uVar8 & 0x1000) == 0) || (*(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) <= local_e))
        {
          uVar9 = DAT_00fd2c;
          DAT_00fd2c = uVar9 & 0xdfff;
          cVar5 = knk_detect_count;
          if (cVar5 != -1) {
            cVar5 = knk_detect_count;
            knk_detect_count = cVar5 + '\x01';
          }
        }
        else {
          uVar9 = DAT_00fd2c;
          DAT_00fd2c = uVar9 | 0x2000;
          knk_detect_count = 0;
        }
        uVar9 = (&knk_background)[bVar1];
        bVar1 = knk_cyl;
        bVar2 = knk_cyl;
        if (*(char *)((uint3)(bVar1 + 0xe687 & 0x3fff) + 0x108000) != *(char *)(bVar2 + 0xe13c)) {
          bVar3 = knk_cyl;
          uVar9 = (ushort)(byte)(&knk_signal)[bVar3] << 8;
          *(undefined1 *)((uint3)(bVar2 + 0xe13c & 0x3fff) + 0x108000) =
               *(undefined1 *)((uint3)(bVar1 + 0xe687 & 0x3fff) + 0x108000);
        }
        uVar8 = lib_add_u16_sat(uVar9 >> 8,knk_bg_hyst);
        bVar1 = knk_cyl;
        bVar2 = knk_bg_rate_up;
        if ((byte)(&knk_signal)[bVar1] <= uVar8) {
          bVar2 = knk_bg_rate_down;
        }
        local_a = (ushort)bVar2;
        uVar8 = DAT_00fd2c;
        if ((uVar8 & 0x2000) == 0) {
          bVar1 = knk_cyl;
          uVar6 = lib_lerp_u16(uVar9,(ushort)(byte)(&knk_signal)[bVar1] << 8,local_a << 8);
        }
        else {
          uVar6 = lib_add_u16_sat(uVar9,knk_bg_step_on_knock);
        }
        bVar1 = knk_cyl;
        *(undefined2 *)((uint3)((ushort)bVar1 * 2 + 0xe3b2 & 0x3fff) + 0x108000) = uVar6;
        uVar9 = DAT_00fd2c;
        DAT_00fd2c = uVar9 & 0xbfff;
        uVar9 = eng_throttle_flags;
        if (((((((uVar9 & 0x20) == 0) && (bVar1 = eng_speed_rpm32, bVar1 <= knk_adapt_rpm_max)) &&
              (knk_adapt_rpm_min <= bVar1)) &&
             (((bVar1 = load_map_rel, knk_step_load_thr < bVar1 &&
               (bVar1 = knk_load_transient, bVar1 < knk_adapt_loadtrans_max)) &&
              ((bVar1 = sens_coolant, knk_count_ect_min <= bVar1 &&
               ((bVar1 = knk_detect_count, knk_detect_count_min <= bVar1 &&
                (uVar9 = DAT_00fd2c, (uVar9 & 0x2000) == 0)))))))) &&
            (uVar9 = DAT_00fd2e, (uVar9 & 2) == 0)) &&
           ((uVar9 = DAT_00fd2e, (uVar9 & 0x200) == 0 &&
            (uVar9 = immo_status_word, (uVar9 & 1) != 0)))) {
          bVar1 = knk_cyl;
          if (*(char *)((uint3)(bVar1 + 0xe138 & 0x3fff) + 0x108000) == '\0') {
            uVar9 = DAT_00fd2c;
            DAT_00fd2c = uVar9 | 0x4000;
            bVar2 = knk_cyl;
            uVar4 = (&knk_cyl_gain)[bVar2];
            bVar2 = knk_cyl;
            (&knk_gain_snapshot)[bVar2] = uVar4;
            *(undefined1 *)((uint3)(bVar1 + 0xe138 & 0x3fff) + 0x108000) = knk_rearm_delay_reload;
            bVar1 = knk_cyl;
            uVar6 = lib_sub_u16_to_s16_sat((&knk_background)[bVar1],knk_gain_bg_offset);
            sVar7 = lib_mul_s16_u16_sat(uVar6,knk_gain_adapt_slope);
            if (sVar7 >> 0xc < 0x80) {
              if (sVar7 >> 0xc < -0x80) {
                cVar5 = -0x80;
              }
              else {
                cVar5 = (char)(sVar7 >> 0xc);
              }
            }
            else {
              cVar5 = '\x7f';
            }
            uVar4 = lib_add_u8_s8_sat(uVar4,(short)cVar5);
            uVar4 = lib_clamp_u8(uVar4,knk_gain_min,knk_gain_max,uVar4);
            bVar1 = knk_cyl;
            (&knk_cyl_gain)[bVar1] = uVar4;
          }
          else {
            bVar1 = knk_cyl;
            *(char *)((uint3)(bVar1 + 0xe138 & 0x3fff) + 0x108000) =
                 *(char *)((uint3)(bVar1 + 0xe138 & 0x3fff) + 0x108000) + -1;
          }
        }
        else {
          bVar1 = knk_cyl;
          (&knk_rearm_delay)[bVar1] = knk_rearm_delay_reload;
        }
      }
      else {
        uVar9 = 0;
        do {
          *(undefined1 *)((uint3)(uVar9 + 0xe133 & 0x3fff) + 0x108000) = knk_signal_fault_default;
          *(ushort *)((int3)&knk_background + (uint3)(uVar9 << 1)) =
               (ushort)*(byte *)((uint3)(uVar9 + 0xe133 & 0x3fff) + 0x108000) << 8;
          uVar9 = uVar9 + 1;
        } while (uVar9 < 4);
        uVar9 = DAT_00fd2c;
        DAT_00fd2c = uVar9 & 0xefff;
        uVar9 = DAT_00fd2c;
        DAT_00fd2c = uVar9 & 0xdfff;
        uVar9 = DAT_00fd2c;
        DAT_00fd2c = uVar9 & 0xbfff;
      }
      bVar1 = knk_cyl;
      knk_retard_control((&knk_ratio)[bVar1]);
    }
    else {
      cVar5 = knk_settle_count;
      knk_settle_count = cVar5 + -1;
      bVar1 = knk_cyl;
      bVar2 = knk_cyl;
      (&knk_background)[bVar2] = (ushort)(byte)(&knk_signal)[bVar1] << 8;
      (&knk_ratio)[bVar2] = 0;
    }
    cVar5 = knk_cyl;
    if (cVar5 == '\0') {
      uVar6 = knk_signal_avg_state;
      bVar1 = knk_signal;
      uVar6 = lib_lerp_u16(uVar6,(ushort)bVar1 << 8,(ushort)knk_signal_avg_coef << 8);
      knk_signal_avg = uVar6;
      knk_signal_avg_state = uVar6;
    }
  }
  else {
    knk_settle_count = 4;
  }
  cVar5 = knk_cyl;
  knk_cyl = cVar5 + '\x02';
  while (bVar1 = knk_cyl, 3 < bVar1) {
    cVar5 = knk_cyl;
    knk_cyl = cVar5 + -4;
  }
  if (bVar1 == 0) {
    bVar1 = fuel_warmup_map_sel;
    unaff_RL6 = *(undefined1 *)((uint3)bVar1 + 0x10942a);
  }
  else if (bVar1 == 1) {
    bVar1 = fuel_warmup_map_sel;
    unaff_RL6 = *(undefined1 *)((uint3)bVar1 + 0x10943e);
  }
  else if (bVar1 == 2) {
    bVar1 = fuel_warmup_map_sel;
    unaff_RL6 = *(undefined1 *)((uint3)bVar1 + 0x109452);
  }
  else if (bVar1 == 3) {
    bVar1 = fuel_warmup_map_sel;
    unaff_RL6 = *(undefined1 *)((uint3)bVar1 + 0x109466);
  }
  uVar4 = load_map_rel;
  uVar4 = lib_interp1d_u8_equidistant((short)&knk_window_start_load,0x5ac2,uVar4);
  uVar4 = lib_add_u8_sat(unaff_RL6,uVar4);
  bVar1 = fuel_warmup_map_sel;
  knk_window_start = uVar4;
  knk_window_len = *(undefined1 *)((uint3)bVar1 + 0x109483);
  knk_window_to_ticks(uVar4,*(undefined1 *)((uint3)bVar1 + 0x109483));
  knk_chip_param_calc();
  return;
}



//////// knk_adapt_store_wrap @ 12ed78  size 6
// callers: 12c90c

/* [high/b25] wrapper tail-calling 0x12F962 (knock adaptive NVM store), caller 0x12C90C */

void knk_adapt_store_wrap(void)

{
  lam_rear_adapt_save();
  return;
}



//////// knk_adapt_store_wrap2 @ 12ed7e  size 6
// callers: 12c7c0

/* [high/b25] wrapper tail-calling 0x12F962 (knock adaptive NVM store), caller 0x12C7C0 */

void knk_adapt_store_wrap2(void)

{
  lam_rear_adapt_save();
  return;
}



//////// knk_full_reset @ 12ed84  size 264
// callers: 12c9d6

/* [high/b25] full knock subsystem re-init: window, chip params+shadows, signals/ratio/background,
   E12B limp max, flags */

void knk_full_reset(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  
  knk_window_start = 0xc;
  knk_window_len = 0xc;
  knk_window_to_ticks(0xc,0xc);
  knk_chip_freq = 0;
  knk_chip_freq_dbg = 0;
  knk_chip_channel = knk_chip_channel;
  knk_chip_channel_dbg = knk_chip_channel;
  knk_chip_gain = 0;
  knk_chip_gain_dbg = 0;
  knk_chip_int_tc = 0;
  knk_chip_int_tc_dbg = 0;
  uVar5 = 0;
  do {
    (&knk_signal)[uVar5] = 0;
    *(undefined2 *)((int3)&knk_ratio + (uint3)(uVar5 << 1)) = 0;
    (&knk_gain_snapshot)[uVar5] = (&knk_cyl_gain)[uVar5];
    *(undefined2 *)((int3)&knk_background + (uint3)(uVar5 << 1)) = 0;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 4);
  knk_settle_count = 4;
  knk_signal_scaled = 0;
  uVar5 = DAT_00fd2c;
  DAT_00fd2c = uVar5 & 0x7fff;
  uVar5 = DAT_00fd2c;
  DAT_00fd2c = uVar5 & 0xefff;
  uVar5 = DAT_00fd2c;
  DAT_00fd2c = uVar5 & 0xdfff;
  knk_adapt_hold_cnt = 0;
  uVar5 = DAT_00fd2e;
  DAT_00fd2e = uVar5 & 0xfffe;
  knk_adapt_multicyl_flag(1);
  bVar3 = knk_retard_adapt;
  bVar4 = DAT_00e7f6;
  bVar1 = DAT_00e7f6;
  if (bVar3 == bVar1 || bVar3 < bVar4) {
    bVar3 = DAT_00e7f6;
  }
  else {
    bVar3 = knk_retard_adapt;
  }
  bVar4 = DAT_00e7f5;
  bVar1 = DAT_00e7f7;
  bVar2 = DAT_00e7f7;
  if (bVar4 == bVar2 || bVar4 < bVar1) {
    bVar4 = DAT_00e7f7;
  }
  else {
    bVar4 = DAT_00e7f5;
  }
  if (bVar3 <= bVar4) {
    bVar3 = bVar4;
  }
  knk_retard_adapt_max = bVar3;
  knk_signal_avg = 0;
  knk_signal_avg_state = 0;
  uVar5 = DAT_00fd2e;
  DAT_00fd2e = uVar5 & 0xffef;
  knk_diag_cnt_thresh = 0;
  uVar5 = DAT_00fd2e;
  DAT_00fd2e = uVar5 & 0xffdf;
  uVar5 = DAT_00fd2e;
  DAT_00fd2e = uVar5 & 0xffbf;
  uVar5 = DAT_00fd2e;
  DAT_00fd2e = uVar5 & 0xff7f;
  uVar5 = DAT_00fd2e;
  DAT_00fd2e = uVar5 & 0xfeff;
  knk_diag_dbnc_d = knk_diag_acc_init;
  knk_diag_dbnc_e = knk_diag_acc_init;
  DAT_00e06c = knk_diag_acc_init;
  knk_diag_timer0 = knk_diag_acc_init;
  knk_reset();
  return;
}



//////// knk_adapt_reset @ 12ee8c  size 78
// callers: 1381ce

/* [med/b25] reset knock adaptives: zero E7F4..7 (unless mode 5), gains=cal 0x12CE, E12B=0, calls
   knk_reset */

void knk_adapt_reset(short param_1)

{
  ushort uVar1;
  
  if (param_1 != 5) {
    uVar1 = 0;
    do {
      nv_write_u8_cs(uVar1 + 0xe7f4,0);
      uVar1 = uVar1 + 1;
    } while (uVar1 < 4);
  }
  uVar1 = 0;
  do {
    (&knk_cyl_gain)[uVar1] = knk_signal_divisor;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xfffe;
  knk_retard_adapt_max = 0;
  if ((param_1 == 0) || (param_1 == 5)) {
    knk_diag_e686 = 0;
  }
  uVar1 = eep_flags_fd48;
  if ((uVar1 & 4) == 0) {
    knk_reset();
  }
  return;
}



//////// knk_adapt_clamp_store @ 12eeda  size 90
// callers: 138a42

/* [high/b25] clamp fast retard E140[] to 0x141A and adaptive E7F4[] to cal 0x1424/0x1426, NVM store
    */

void knk_adapt_clamp_store(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    if (knk_retard_max < *(byte *)((uint3)(uVar2 + 0xe140 & 0x3fff) + 0x108000)) {
      *(byte *)((uint3)(uVar2 + 0xe140 & 0x3fff) + 0x108000) = knk_retard_max;
    }
    uVar1 = DAT_00fd2e;
    if ((uVar1 & 1) == 0) {
      if (knk_adapt_cap_single < *(byte *)((uint3)(uVar2 + 0xe7f4 & 0x3fff) + 0x108000)) {
        nv_write_u8_cs(uVar2 + 0xe7f4,knk_adapt_cap_single);
      }
    }
    else if (knk_adapt_cap_multi < *(byte *)((uint3)(uVar2 + 0xe7f4 & 0x3fff) + 0x108000)) {
      nv_write_u8_cs(uVar2 + 0xe7f4,knk_adapt_cap_multi);
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  return;
}



//////// knk_chip_param_calc @ 12ef34  size 766
// callers: 12e90c

/* [high/b25] compute chip band-pass F724, gain F725, integrator TC F726, channel F723; freq
   self-search (disabled) */

void knk_chip_param_calc(void)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  byte bVar10;
  ushort uVar11;
  
  bVar10 = load_map_rel;
  if (bVar10 < knk_freq_load_thr1) {
    uVar8 = eng_speed_rpm32;
    uVar8 = lib_interp1d_u8_equidistant((short)&knk_freq_curve,0x5ac2,uVar8);
  }
  else {
    bVar10 = load_map_rel;
    if (bVar10 < knk_freq_load_thr2) {
      uVar8 = eng_speed_rpm32;
      uVar8 = lib_interp1d_u8_equidistant((short)&knk_freq_curve_mid,0x5ac2,uVar8);
    }
    else {
      uVar8 = eng_speed_rpm32;
      uVar8 = lib_interp1d_u8_equidistant((short)&knk_freq_curve_high,0x5ac2,uVar8);
    }
  }
  bVar10 = knk_cyl;
  uVar8 = lib_add_u8_s8_sat(uVar8,(short)*(char *)((uint3)bVar10 + 0x1094b4));
  bVar10 = knk_cyl;
  if (bVar10 == knk_freq_search_params) {
    cVar2 = knk_fs_dwell_timer;
    if (cVar2 != '\0') {
      knk_fs_dwell_timer = cVar2 + -1;
    }
    uVar5 = DAT_00fd90;
    if (((((((uVar5 & 0x200) == 0) && (uVar5 = DAT_00fd2e, (uVar5 & 8) == 0)) &&
          (bVar10 = knk_detect_count, knk_fs_detcount_min <= bVar10)) &&
         ((bVar10 = eng_speed_rpm32, knk_fs_rpm_min < bVar10 &&
          (bVar10 = eng_speed_rpm32, bVar10 < knk_fs_rpm_max)))) &&
        ((bVar10 = load_map_rel, knk_fs_load_min < bVar10 &&
         ((bVar10 = load_map_rel, bVar10 < knk_fs_load_max &&
          (bVar10 = knk_load_transient, bVar10 < knk_fs_loadtrans_max)))))) &&
       ((bVar10 = sens_coolant, knk_fs_ect_min < bVar10 &&
        ((bVar10 = sens_iat, knk_fs_iat_min < bVar10 && (uVar5 = DAT_00fd2e, (uVar5 & 0x200) == 0)))
        ))) {
      uVar5 = DAT_00fd2e;
      DAT_00fd2e = uVar5 | 4;
    }
    else {
      knk_fs_state = 0;
      uVar5 = DAT_00fd2e;
      DAT_00fd2e = uVar5 & 0xfffb;
      uVar5 = DAT_00fd2e;
      DAT_00fd2e = uVar5 & 0xfffd;
    }
    uVar3 = knk_fs_state;
    switch(uVar3) {
    case 0:
      knk_fs_code = knk_fs_code_start;
      knk_fs_code_best = 0;
      knk_fs_dwell_timer = knk_fs_dwell;
      knk_fs_acc0 = 0;
      knk_fs_acc1 = 0;
      knk_fs_acc2 = 0;
      knk_fs_score_best = 0;
      knk_fs_score = 0;
      uVar5 = DAT_00fd2e;
      if (((uVar5 & 4) == 0) ||
         ((ushort)knk_fs_code_max < (ushort)knk_fs_code_start + (ushort)knk_fs_code_step * 2)) {
        uVar5 = DAT_00fd2e;
        DAT_00fd2e = uVar5 & 0xfffd;
      }
      else {
        uVar5 = DAT_00fd2e;
        DAT_00fd2e = uVar5 | 2;
        knk_fs_state = 1;
      }
      break;
    case 1:
      cVar2 = knk_fs_dwell_timer;
      if (cVar2 == '\0') {
        cVar2 = knk_fs_code;
        knk_fs_code = cVar2 + knk_fs_code_step;
        knk_fs_dwell_timer = knk_fs_dwell;
        knk_fs_state = 2;
      }
      else {
        sVar4 = knk_fs_acc0;
        knk_fs_acc0 = sVar4 + (ushort)(byte)(&knk_signal)[knk_freq_search_params];
      }
      break;
    case 2:
      cVar2 = knk_fs_dwell_timer;
      if (cVar2 == '\0') {
        cVar2 = knk_fs_code;
        knk_fs_code = cVar2 + knk_fs_code_step;
        knk_fs_dwell_timer = knk_fs_dwell;
        knk_fs_state = 3;
      }
      else {
        sVar4 = knk_fs_acc1;
        knk_fs_acc1 = sVar4 + (ushort)(byte)(&knk_signal)[knk_freq_search_params];
      }
      break;
    case 3:
      cVar2 = knk_fs_dwell_timer;
      if (cVar2 == '\0') {
        knk_fs_state = 4;
      }
      else {
        sVar4 = knk_fs_acc2;
        knk_fs_acc2 = sVar4 + (ushort)(byte)(&knk_signal)[knk_freq_search_params];
      }
      break;
    case 4:
      uVar11 = knk_fs_acc1;
      uVar5 = knk_fs_acc0;
      uVar6 = knk_fs_acc0;
      if (uVar11 != uVar6 && uVar5 <= uVar11) {
        uVar5 = knk_fs_acc2;
        uVar6 = knk_fs_acc2;
        if (uVar11 != uVar6 && uVar5 <= uVar11) {
          sVar4 = knk_fs_acc0;
          sVar7 = knk_fs_acc2;
          uVar11 = lib_add_u16_sat(uVar11 - sVar4,uVar11 - sVar7);
          knk_fs_score = uVar11;
          uVar5 = knk_fs_score_best;
          uVar6 = knk_fs_score_best;
          if (uVar11 != uVar6 && uVar5 <= uVar11) {
            knk_fs_score_best = uVar11;
            cVar2 = knk_fs_code;
            knk_fs_code_best = cVar2 - knk_fs_code_step;
          }
        }
      }
      knk_fs_dwell_timer = knk_fs_dwell;
      knk_fs_acc0 = 0;
      knk_fs_acc1 = 0;
      knk_fs_acc2 = 0;
      cVar2 = knk_fs_code;
      knk_fs_code = cVar2 + knk_fs_code_final_step;
      bVar10 = knk_fs_code;
      if (knk_fs_code_max < bVar10) {
        knk_fs_state = 5;
        uVar5 = DAT_00fd2e;
        DAT_00fd2e = uVar5 & 0xfffd;
        cVar2 = knk_fs_code_best;
        if (cVar2 != '\0') {
          uVar9 = lib_sub_u8_to_s8_sat(cVar2,uVar8);
          knk_freq_trim = uVar9;
        }
      }
      else {
        knk_fs_state = 1;
        cVar2 = knk_fs_code;
        knk_fs_code = cVar2 + knk_fs_code_step * -2;
      }
    }
  }
  uVar5 = DAT_00fd2e;
  if ((uVar5 & 2) == 0) {
    cVar2 = knk_freq_trim;
    bVar10 = lib_add_u8_s8_sat(uVar8,(short)cVar2);
    if (0x3f < bVar10) {
      bVar10 = 0x3f;
    }
    bVar1 = knk_chip_freq;
    if (bVar10 == bVar1) {
      uVar5 = DAT_00fd2e;
      DAT_00fd2e = uVar5 & 0xfff7;
    }
    else {
      uVar5 = DAT_00fd2e;
      DAT_00fd2e = uVar5 | 8;
      knk_chip_freq = bVar10;
    }
  }
  else {
    uVar8 = knk_fs_code;
    knk_chip_freq = uVar8;
  }
  lib_axis_save_x();
  uVar8 = load_map_rel;
  lib_axis_search_u8_y(0x5af7,uVar8);
  uVar8 = lib_interp2d_u8((short)&knk_gain_map);
  bVar10 = knk_cyl;
  bVar10 = lib_add_u8_s8_sat(uVar8,(short)*(char *)((uint3)bVar10 + 0x1094b8));
  if (0x3f < bVar10) {
    bVar10 = 0x3f;
  }
  bVar1 = knk_cyl;
  (&knk_gain_cyl)[bVar1] = bVar10;
  knk_chip_gain = bVar10;
  bVar10 = fuel_warmup_map_sel;
  knk_chip_int_tc = *(undefined1 *)((uint3)bVar10 + 0x109520);
  knk_chip_channel = knk_chip_channel;
  uVar8 = knk_chip_freq;
  knk_chip_freq_dbg = uVar8;
  knk_chip_channel_dbg = knk_chip_channel;
  uVar8 = knk_chip_gain;
  knk_chip_gain_dbg = uVar8;
  knk_chip_int_tc_dbg = *(undefined1 *)((uint3)bVar10 + 0x109520);
  return;
}



//////// knk_reset @ 12f232  size 52
// callers: 12ee8c 12ed84

/* [high/b25] reset dynamic knock retard state: E140/E144/E12C=0, E138=cal 0x12D4, clear E148 lock
   mask */

void knk_reset(void)

{
  ushort uVar1;
  
  knk_freq_trim = 0;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xfffd;
  knk_fs_state = 0;
  uVar1 = DAT_00fd2c;
  DAT_00fd2c = uVar1 & 0xbfff;
  knk_detect_count = 0;
  knk_limit_mask = 0;
  uVar1 = 0;
  do {
    (&knk_rearm_delay)[uVar1] = knk_rearm_delay_reload;
    (&knk_retard_fast)[uVar1] = 0;
    (&knk_count)[uVar1] = 0;
    (&knk_retard_applied)[uVar1] = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  return;
}



//////// knk_recovery_delay_set @ 12f266  size 44
// callers: 12f292

/* [med/b25] set per-cyl recovery delay E060[] from cal 0x141C[count] or cal 0x1421 (load transient)
    */

void knk_recovery_delay_set(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  bVar1 = knk_load_transient;
  if (bVar1 < knk_loadtrans_thr) {
    bVar1 = knk_cyl;
    uVar2 = *(undefined1 *)((uint3)(byte)(&knk_count)[bVar1] + 0x10941c);
  }
  else {
    uVar2 = knk_recovery_delay_trans;
  }
  bVar1 = knk_cyl;
  (&knk_recovery_delay)[bVar1] = uVar2;
  return;
}



//////// knk_retard_control @ 12f292  size 1146
// callers: 12e90c

/* [high/b26] per-cylinder knock retard scheduler (fast E140, adaptive E7F4, applied,
   limit/fallback) */

void knk_retard_control(undefined2 param_1)

{
  byte *pbVar1;
  ushort uVar2;
  char cVar3;
  short sVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined1 uVar9;
  ushort unaff_r6;
  ushort uVar10;
  ushort uVar11;
  undefined1 local_10 [6];
  
  bVar8 = knk_cyl;
  uVar10 = (ushort)(byte)(&knk_retard_fast)[bVar8];
  bVar8 = knk_cyl;
  uVar11 = (ushort)*(byte *)((uint3)(bVar8 + 0xe7f4 & 0x3fff) + 0x108000);
  uVar2 = immo_status_word;
  if ((uVar2 & 1) == 0) {
    bVar8 = knk_cyl;
    if (bVar8 < 2) {
      unaff_r6 = (ushort)(byte)(bVar8 + 2);
    }
    else {
      cVar3 = knk_cyl;
      unaff_r6 = (ushort)(byte)(cVar3 - 2);
    }
  }
  uVar2 = DAT_00fd2c;
  if (((uVar2 & 0x8000) == 0) || (bVar8 = sens_coolant, bVar8 <= knk_apply_ect_min)) {
    knk_limit_mask = 0;
  }
  else if ((knk_limit_thr <= uVar10) && (uVar2 = DAT_00fd2c, (uVar2 & 0x2000) != 0)) {
    bVar8 = knk_cyl;
    bVar7 = knk_limit_mask;
    knk_limit_mask = bVar7 | (byte)(1 << (ushort)bVar8);
    uVar11 = 0;
    bVar8 = knk_cyl;
    nv_write_u8_cs(bVar8 + 0xe7f4,0);
    knk_adapt_multicyl_flag(0);
  }
  bVar8 = knk_cyl;
  bVar7 = knk_limit_mask;
  if ((((byte)(1 << (ushort)bVar8) & bVar7) == 0) && (uVar2 = DAT_00fd90, (uVar2 & 0x200) == 0)) {
    uVar2 = DAT_00fd2c;
    if ((uVar2 & 0x2000) == 0) {
      if ((uVar10 != 0) && (bVar8 = knk_cyl, (&knk_recovery_delay)[bVar8] == '\0')) {
        if (knk_recovery_step < uVar10) {
          uVar10 = uVar10 - knk_recovery_step;
          knk_recovery_delay_set();
        }
        else {
          uVar10 = 0;
          bVar8 = knk_cyl;
          (&knk_count)[bVar8] = 0;
        }
      }
    }
    else {
      uVar9 = (undefined1)((ushort)param_1 >> 8);
      knk_load_at_event = uVar9;
      bVar8 = load_map_rel;
      if (bVar8 < knk_step_load_thr) {
        lib_axis_search_u8_x((short)&knk_intensity_axis,uVar9);
        uVar9 = eng_speed_rpm32;
        lib_axis_search_u8_y(0x5adb,uVar9);
        local_10[3] = lib_interp2d_u8((short)&knk_step_map_lo);
      }
      else {
        bVar8 = load_map_rel;
        if (bVar8 < DAT_109308) {
          lib_axis_search_u8_x((short)&knk_intensity_axis,uVar9);
          uVar9 = eng_speed_rpm32;
          lib_axis_search_u8_y(0x5adb,uVar9);
          local_10[3] = lib_interp2d_u8((short)&knk_step_map_mid);
        }
        else {
          lib_axis_search_u8_x((short)&knk_intensity_axis,uVar9);
          uVar9 = eng_speed_rpm32;
          lib_axis_search_u8_y(0x5adb,uVar9);
          local_10[3] = lib_interp2d_u8((short)&knk_step_map_hi);
        }
      }
      uVar10 = lib_add_u16_sat(uVar10,local_10[3]);
      if (knk_retard_max < uVar10) {
        uVar10 = (ushort)knk_retard_max;
      }
      bVar8 = knk_cyl;
      uVar2 = bVar8 + 0xe144;
      if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) < 4) {
        *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
             *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) + '\x01';
      }
      knk_recovery_delay_set();
    }
    bVar8 = knk_load_transient;
    if (bVar8 < DAT_109429) {
      sVar4 = knk_adapt_hold_cnt;
      if (sVar4 != 0) {
        knk_adapt_hold_cnt = sVar4 + -1;
      }
    }
    else {
      knk_adapt_hold_cnt = DAT_10a7de;
    }
    uVar2 = DAT_00fd2c;
    if (((uVar2 & 0x8000) != 0) && (uVar2 = DAT_00fd2c, (uVar2 & 0x1000) != 0)) {
      uVar2 = DAT_00fd2c;
      if ((uVar2 & 0x2000) == 0) {
        bVar8 = knk_load_transient;
        if ((bVar8 < DAT_109422) && (uVar11 != 0)) {
          bVar8 = knk_cyl;
          if (*(char *)((uint3)(bVar8 + 0xe034 & 0x3fff) + 0x108000) == '\0') {
            if (knk_adapt_decay_step < uVar11) {
              uVar11 = uVar11 - knk_adapt_decay_step;
              *(undefined1 *)((uint3)(bVar8 + 0xe034 & 0x3fff) + 0x108000) = knk_adapt_params;
            }
            else {
              uVar11 = 0;
              bVar8 = knk_cyl;
              nv_write_u8_cs(bVar8 + 0xe7f4,0);
              knk_adapt_multicyl_flag(0);
            }
          }
        }
      }
      else {
        sVar4 = knk_adapt_hold_cnt;
        if ((sVar4 == 0) && (uVar2 = DAT_00fd50, (uVar2 & 0x400) == 0)) {
          if ((ign_knk_opts & 1) == 0) {
            if (uVar11 <= uVar10) {
              uVar11 = uVar10;
            }
            uVar2 = immo_status_word;
            if ((uVar2 & 1) == 0) {
              pbVar1 = (byte *)((unaff_r6 & 0xff) + 0xe140);
              if ((&knk_retard_adapt)[unaff_r6 & 0xff] == *pbVar1 ||
                  (byte)(&knk_retard_adapt)[unaff_r6 & 0xff] < *pbVar1) {
                uVar9 = (&knk_retard_fast)[unaff_r6 & 0xff];
              }
              else {
                uVar9 = (&knk_retard_adapt)[unaff_r6 & 0xff];
              }
              nv_write_u8_cs((unaff_r6 & 0xff) + 0xe7f4,uVar9);
            }
          }
          else {
            if (uVar11 < 0xfc) {
              uVar11 = uVar11 + 3;
            }
            else {
              uVar11 = 0xff;
            }
            uVar2 = immo_status_word;
            if ((uVar2 & 1) == 0) {
              if (*(byte *)((uint3)((unaff_r6 & 0xff) + 0xe7f4 & 0x3fff) + 0x108000) < 0xfc) {
                nv_write_u8_cs((unaff_r6 & 0xff) + 0xe7f4,
                               (&knk_retard_adapt)[unaff_r6 & 0xff] + '\x03');
              }
              else {
                nv_write_u8_cs((unaff_r6 & 0xff) + 0xe7f4,0xff);
              }
            }
          }
          bVar8 = knk_cyl;
          (&knk_adapt_delay)[bVar8] = knk_adapt_params;
          uVar2 = immo_status_word;
          if ((uVar2 & 1) == 0) {
            (&knk_adapt_delay)[unaff_r6 & 0xff] = knk_adapt_params;
          }
          bVar8 = knk_cyl;
          nv_write_u8_cs(bVar8 + 0xe7f4,uVar11 & 0xff);
          knk_adapt_multicyl_flag(1);
          uVar2 = DAT_00fd2e;
          if ((uVar2 & 1) == 0) {
            if (knk_adapt_cap_single < uVar11) {
              uVar11 = (ushort)knk_adapt_cap_single;
            }
            uVar2 = immo_status_word;
            if (((uVar2 & 1) == 0) &&
               (knk_adapt_cap_single <
                *(byte *)((uint3)((unaff_r6 & 0xff) + 0xe7f4 & 0x3fff) + 0x108000))) {
              nv_write_u8_cs((unaff_r6 & 0xff) + 0xe7f4,knk_adapt_cap_single);
            }
          }
          else {
            if (knk_adapt_cap_multi < uVar11) {
              uVar11 = (ushort)knk_adapt_cap_multi;
            }
            uVar2 = immo_status_word;
            if (((uVar2 & 1) == 0) &&
               (knk_adapt_cap_multi <
                *(byte *)((uint3)((unaff_r6 & 0xff) + 0xe7f4 & 0x3fff) + 0x108000))) {
              nv_write_u8_cs((unaff_r6 & 0xff) + 0xe7f4,knk_adapt_cap_multi);
            }
          }
        }
      }
    }
  }
  else {
    uVar10 = 0;
    uVar11 = 0;
  }
  bVar8 = knk_cyl;
  (&knk_retard_fast)[bVar8] = (char)uVar10;
  bVar8 = knk_cyl;
  nv_write_u8_cs(bVar8 + 0xe7f4,uVar11 & 0xff);
  bVar8 = knk_retard_adapt;
  bVar7 = DAT_00e7f6;
  bVar5 = DAT_00e7f6;
  if (bVar8 == bVar5 || bVar8 < bVar7) {
    bVar8 = DAT_00e7f6;
  }
  else {
    bVar8 = knk_retard_adapt;
  }
  bVar7 = DAT_00e7f5;
  bVar5 = DAT_00e7f7;
  bVar6 = DAT_00e7f7;
  if (bVar7 == bVar6 || bVar7 < bVar5) {
    bVar7 = DAT_00e7f7;
  }
  else {
    bVar7 = DAT_00e7f5;
  }
  if (bVar8 <= bVar7) {
    bVar8 = bVar7;
  }
  knk_retard_adapt_max = bVar8;
  uVar11 = 0;
  do {
    bVar8 = knk_limit_mask;
    if ((((byte)(1 << uVar11) & bVar8) == 0) && (uVar10 = DAT_00fd90, (uVar10 & 0x200) == 0)) {
      uVar10 = DAT_00fd2e;
      if ((uVar10 & 1) != 0) {
        uVar9 = knk_retard_adapt_max;
        bVar8 = lib_sub_u8_floor0(uVar9,DAT_109425);
        if (*(byte *)((uint3)(uVar11 + 0xe7f4 & 0x3fff) + 0x108000) < bVar8) {
          nv_write_u8_cs(uVar11 + 0xe7f4,bVar8);
          if (*(byte *)((uint3)((ushort)(local_10 + (uVar11 & 1)) & 0x3fff) + 0x108000) < bVar8) {
            *(byte *)((uint3)((ushort)(local_10 + (uVar11 & 1)) & 0x3fff) + 0x108000) = bVar8;
          }
        }
      }
      *(undefined1 *)((uint3)(uVar11 + 0xe12c & 0x3fff) + 0x108000) = 0;
      uVar10 = immo_status_word;
      if ((uVar10 & 1) == 0) {
        uVar9 = *(undefined1 *)((uint3)((ushort)(local_10 + (uVar11 & 1)) & 0x3fff) + 0x108000);
      }
      else {
        uVar9 = (&knk_retard_adapt)[uVar11];
      }
      bVar8 = sens_coolant;
      if (knk_apply_ect_min < bVar8) {
        (&knk_retard_applied)[uVar11] = (&knk_retard_fast)[uVar11];
        uVar10 = DAT_00fd2c;
        if ((uVar10 & 0x8000) != 0) {
          uVar9 = lib_add_u8_sat((&knk_retard_applied)[uVar11],uVar9);
          (&knk_retard_applied)[uVar11] = uVar9;
        }
      }
    }
    else {
      bVar8 = sens_coolant;
      if ((knk_apply_ect_min < bVar8) && (uVar10 = DAT_00fd2c, (uVar10 & 0x8000) != 0)) {
        (&knk_retard_applied)[uVar11] = knk_fallback_retard;
      }
      else {
        (&knk_retard_applied)[uVar11] = 0;
      }
    }
    uVar11 = uVar11 + 1;
  } while (uVar11 < 4);
  return;
}



//////// knk_adapt_multicyl_flag @ 12f70c  size 44
// callers: 12ed84 12f292

/* [med/b26] FD2E.0 = >=2 cylinders with non-zero adaptive knock retard */

char knk_adapt_multicyl_flag(char param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = 0;
  uVar3 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar3 = PSW;
  uVar1 = DAT_00fd2e;
  if ((bool)((byte)((uVar3 & 0x40) >> 6) ^ (byte)uVar1 & 1)) {
    uVar3 = 0;
    do {
      param_1 = (&knk_retard_adapt)[uVar3];
      if (param_1 != '\0') {
        uVar4 = uVar4 + 1;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < 4);
    if (1 < uVar4) {
      uVar4 = DAT_00fd2e;
      DAT_00fd2e = uVar4 | 1;
      return param_1;
    }
    uVar4 = DAT_00fd2e;
    DAT_00fd2e = uVar4 & 0xfffe;
  }
  return param_1;
}



//////// knk_sensor_diag @ 12f738  size 554
// callers: 12e90c

/* [med/b26] knock sensor noise/open-circuit plausibility and DTC debounce */

void knk_sensor_diag(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined1 uVar7;
  ushort uVar8;
  short sVar9;
  ushort uVar10;
  
  uVar8 = DAT_00fd2e;
  DAT_00fd2e = uVar8 & 0xffef;
  uVar8 = flags_fd1e;
  if ((uVar8 & 0x4000) == 0) {
    bVar2 = knk_cyl;
    if (bVar2 == DAT_109548) {
      uVar5 = knk_noise_filt;
      sVar9 = knk_integrator_adc;
      uVar8 = lib_lerp_u16(uVar5,sVar9 << 6,(ushort)DAT_109546 << 8);
      knk_noise_filt = uVar8;
      sVar9 = knk_integrator_adc;
      sVar9 = sVar9 - (uVar8 >> 6);
      if (sVar9 < 0) {
        sVar9 = -sVar9;
      }
      knk_noise_dev = sVar9;
      uVar7 = eng_speed_rpm32;
      uVar7 = lib_interp1d_u8_equidistant(0x154a,0x5ac2,uVar7);
      uVar7 = lib_add_u8_s8_sat(uVar7,(short)(char)(((ushort)knk_signal_divisor -
                                                    (ushort)(byte)(&knk_cyl_gain)[DAT_109548]) *
                                                    (short)DAT_109553 >> 8));
      knk_diag_cnt_thresh = uVar7;
      bVar2 = sens_coolant;
      if ((DAT_109543 < bVar2) && (bVar2 = load_map_rel, DAT_109545 < bVar2)) {
        uVar8 = DAT_00fd2e;
        DAT_00fd2e = uVar8 | 0x10;
        bVar2 = eng_speed_rpm32;
        if (DAT_109544 < bVar2) {
          uVar8 = knk_integrator_adc;
          if (uVar8 < knk_diag_open_thr) {
            uVar8 = DAT_00fd2e;
            DAT_00fd2e = uVar8 | 0x20;
          }
          else {
            uVar8 = DAT_00fd2e;
            DAT_00fd2e = uVar8 & 0xffdf;
            knk_diag_dbnc_d = knk_diag_acc_init;
          }
        }
        else {
          knk_diag_dbnc_d = knk_diag_acc_init;
          knk_diag_timer0 = knk_diag_acc_init;
        }
        uVar7 = eng_speed_rpm32;
        lib_axis_search_u8_x(0x5adb,uVar7);
        uVar10 = lib_interp1d_u16((short)&knk_diag_noise_curve);
        uVar8 = knk_noise_dev;
        uVar6 = knk_noise_dev;
        if (uVar10 == uVar6 || uVar10 < uVar8) {
          uVar8 = DAT_00fd2e;
          DAT_00fd2e = uVar8 & 0xffbf;
          knk_diag_dbnc_e = knk_diag_acc_init;
          cVar1 = knk_diag_ok_cnt;
          if (cVar1 != -1) {
            cVar1 = knk_diag_ok_cnt;
            knk_diag_ok_cnt = cVar1 + '\x01';
          }
        }
        else {
          uVar8 = DAT_00fd2e;
          DAT_00fd2e = uVar8 | 0x40;
        }
        uVar8 = DAT_00fd2e;
        if ((uVar8 & 0x80) == 0) {
          knk_diag_timer0 = knk_diag_acc_init;
          cVar1 = knk_diag_dbnc_d;
          if (((cVar1 == '\0') && (bVar2 = eng_speed_rpm32, DAT_109544 < bVar2)) ||
             (cVar1 = knk_diag_dbnc_e, cVar1 == '\0')) {
            uVar8 = DAT_00fd2e;
            DAT_00fd2e = uVar8 | 0x80;
            uVar8 = DAT_00fd2e;
            if ((uVar8 & 0x40) != 0) {
              knk_diag_ok_cnt = 0;
            }
          }
        }
        else {
          uVar8 = DAT_00fd2e;
          if (((uVar8 & 0x20) == 0) && (bVar2 = knk_diag_ok_cnt, bVar2 != 0)) {
            cVar1 = knk_diag_timer0;
            if (cVar1 == '\0') {
              bVar3 = knk_diag_cnt_thresh;
              bVar4 = knk_diag_cnt_thresh;
              if (bVar2 != bVar4 && bVar3 <= bVar2) {
                uVar8 = DAT_00fd2e;
                DAT_00fd2e = uVar8 & 0xff7f;
              }
              knk_diag_timer0 = knk_diag_acc_init;
              knk_diag_ok_cnt = 0;
            }
          }
          else {
            knk_diag_timer0 = knk_diag_acc_init;
            knk_diag_ok_cnt = 0;
          }
        }
      }
      else {
        knk_diag_dbnc_d = knk_diag_acc_init;
        knk_diag_dbnc_e = knk_diag_acc_init;
        knk_diag_timer0 = knk_diag_acc_init;
      }
    }
  }
  else {
    sVar9 = knk_integrator_adc;
    knk_noise_filt = sVar9 << 6;
    knk_diag_dbnc_d = knk_diag_acc_init;
    knk_diag_dbnc_e = knk_diag_acc_init;
    knk_diag_timer0 = knk_diag_acc_init;
  }
  uVar8 = ssc_req_mask;
  if ((uVar8 & 0x20) != 0) {
    uVar7 = knk_diag_e686;
    uVar7 = lib_add_u8_sat(uVar7,1);
    knk_diag_e686 = uVar7;
    uVar8 = ssc_req_mask;
    ssc_req_mask = uVar8 & 0xffdf;
  }
  uVar8 = os_flags;
  uVar5 = DAT_00fd2e;
  if ((bool)((byte)((uVar8 & 4) >> 2) ^ (byte)((ushort)uVar5 >> 8) & 1)) {
    cVar1 = DAT_00e06c;
    if (cVar1 == '\0') {
      uVar5 = DAT_00fd2e;
      uVar6 = os_flags;
      uVar8 = DAT_00fd2e;
      DAT_00fd2e = uVar8 & 0xfeff | ((uVar6 & 4) >> 2) << 8;
      DAT_00e06c = knk_diag_acc_init;
    }
  }
  else {
    DAT_00e06c = knk_diag_acc_init;
  }
  uVar8 = DAT_00fd2e;
  if ((uVar8 & 0x100) == 0) {
    dtc2_set_clear_fault_simple(0,0x34);
  }
  else {
    dtc2_set_clear_fault_simple(1,0x34);
  }
  uVar8 = DAT_00fd2e;
  if (((uVar8 & 0x20) == 0) && (uVar8 = os_flags, (uVar8 & 4) == 0)) {
    uVar8 = DAT_00fd2e;
    DAT_00fd2e = uVar8 & 0xfdff;
  }
  else {
    uVar8 = DAT_00fd2e;
    DAT_00fd2e = uVar8 | 0x200;
  }
  uVar8 = DAT_00fd2e;
  if (((uVar8 & 0x80) == 0) && (uVar8 = DAT_00fd2e, (uVar8 & 0x100) == 0)) {
    uVar8 = DAT_00fd90;
    if ((uVar8 & 0x200) != 0) {
      dtc2_set_clear_fault(0,6,0);
    }
  }
  else {
    dtc2_set_clear_fault(1,6,0);
  }
  return;
}



//////// lam_rear_adapt_save @ 12f962  size 90
// callers: 12ed7e 12ed78

/* [med/b26] latch and NVM-backup the downstream-trim adaptive pair E7F4-E7F7 (min-select) */

void lam_rear_adapt_save(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  undefined1 uVar5;
  
  uVar4 = immo_status_word;
  if ((uVar4 & 1) == 0) {
    bVar1 = knk_retard_adapt;
    bVar2 = DAT_00e7f6;
    bVar3 = DAT_00e7f6;
    if (bVar1 == bVar3 || bVar1 < bVar2) {
      uVar5 = DAT_00e7f6;
    }
    else {
      uVar5 = knk_retard_adapt;
    }
    nv_write_u8_cs(0xe7f4,uVar5);
    uVar5 = knk_retard_adapt;
    nv_write_u8_cs(0xe7f6,uVar5);
    bVar1 = DAT_00e7f5;
    bVar2 = DAT_00e7f7;
    bVar3 = DAT_00e7f7;
    if (bVar1 == bVar3 || bVar1 < bVar2) {
      uVar5 = DAT_00e7f7;
    }
    else {
      uVar5 = DAT_00e7f5;
    }
    nv_write_u8_cs(0xe7f5,uVar5);
    uVar5 = DAT_00e7f5;
    nv_write_u8_cs(0xe7f7,uVar5);
  }
  return;
}



//////// lam_rear_reset @ 12f9bc  size 28
// callers: 12c90c

/* [med/b26] reset downstream O2 trim controller (clears E3F4/E3FA/E3FC/E3F6, flags, re-arms delay)
    */

void lam_rear_reset(void)

{
  ushort uVar1;
  
  uVar1 = immo_status_word;
  immo_status_word = uVar1 & 0xffdf;
  lam_rear_integ = 0;
  lam_rear_prop = 0;
  lam_rear_trim = 0;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0xdfff;
  lam_rear_offset = 0;
  lam_rear_delay_set(1);
  return;
}



//////// lam_rear_control @ 12f9d8  size 544
// callers: 1389b0

/* [med/b26] downstream (post-cat) O2 trim PI controller: error E3FE-E15C -> trim E3F4 */

void lam_rear_control(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  undefined1 uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  ushort uVar11;
  ushort uVar12;
  int iVar13;
  
  lam_rear_delay_set(0);
  lam_rear_enable();
  uVar12 = immo_status_word;
  if ((uVar12 & 0x20) == 0) {
    lam_rear_integ = 0;
    lam_rear_prop = 0;
    lam_rear_trim = 0;
  }
  else {
    if ((inj_start_opts & 0x20) == 0) {
      uVar5 = load_map_rel;
      uVar9 = crank_rpm_axis;
      uVar9 = lib_interp2d_u8_equidistant((short)&lam_rear_target_map,0x5ac7,uVar5,uVar9);
      lam_rear_target = uVar9;
    }
    else {
      lam_rear_target = lam_rear_target_default;
    }
    uVar12 = lam_o2_down_filt;
    bVar4 = lam_rear_target;
    sVar2 = (uVar12 >> 8) - (ushort)bVar4;
    uVar10 = lib_mul_s16_u16_sat(sVar2,lam_rear_kp,sVar2);
    lam_rear_prop = uVar10;
    iVar13 = lib_mul32();
    sVar2 = (short)((uint)(iVar13 + 0x80) >> 0x10);
    sVar3 = sVar2 >> 8;
    uVar1 = (ushort)(iVar13 + 0x80) >> 8 | sVar2 * 0x100;
    uVar6 = lam_rear_offset;
    uVar7 = lam_rear_prop;
    uVar8 = lam_rear_integ;
    uVar12 = uVar6 + uVar7 + uVar8;
    uVar11 = uVar12 + uVar1;
    sVar2 = ((short)uVar6 >> 0xf) + ((short)uVar7 >> 0xf) + (ushort)CARRY2(uVar6,uVar7) +
            ((short)uVar8 >> 0xf) + (ushort)CARRY2(uVar6 + uVar7,uVar8) + sVar3 +
            (ushort)CARRY2(uVar12,uVar1);
    if ((sVar2 < 0) || ((sVar2 < 1 && (uVar11 < 0x8000)))) {
      if ((sVar2 < 0) && ((sVar2 < -1 || (uVar11 < 0x8000)))) {
        uVar11 = 0x8000;
      }
    }
    else {
      uVar11 = 0x7fff;
    }
    lam_rear_trim = uVar11;
    uVar12 = dtc_control_word;
    if ((uVar12 & 0x1000) == 0) {
      uVar12 = DAT_00fd2c;
      if ((uVar12 & 0x10) == 0) {
        sVar2 = lam_rear_trim;
        if (lam_rear_trim_lim_hi_a < sVar2) {
          lam_rear_trim = lam_rear_trim_lim_hi_a;
        }
        else {
          sVar2 = lam_rear_trim;
          if (sVar2 < lam_rear_trim_lim_lo_a) {
            lam_rear_trim = lam_rear_trim_lim_lo_a;
          }
          else {
            uVar11 = lam_rear_integ;
            uVar12 = uVar1 + uVar11;
            sVar2 = sVar3 + ((short)uVar11 >> 0xf) + (ushort)CARRY2(uVar1,uVar11);
            if ((sVar2 < 0) || ((sVar2 < 1 && (uVar12 < 0x8000)))) {
              if ((sVar2 < 0) && ((sVar2 < -1 || (uVar12 < 0x8000)))) {
                uVar12 = 0x8000;
              }
            }
            else {
              uVar12 = 0x7fff;
            }
            lam_rear_integ = uVar12;
          }
        }
      }
      else {
        sVar2 = lam_rear_trim;
        if (lam_rear_trim_lim_hi_c < sVar2) {
          lam_rear_trim = lam_rear_trim_lim_hi_c;
        }
        else {
          sVar2 = lam_rear_trim;
          if (sVar2 < lam_rear_trim_lim_lo_c) {
            lam_rear_trim = lam_rear_trim_lim_lo_c;
          }
          else {
            uVar11 = lam_rear_integ;
            uVar12 = uVar1 + uVar11;
            sVar2 = sVar3 + ((short)uVar11 >> 0xf) + (ushort)CARRY2(uVar1,uVar11);
            if ((sVar2 < 0) || ((sVar2 < 1 && (uVar12 < 0x8000)))) {
              if ((sVar2 < 0) && ((sVar2 < -1 || (uVar12 < 0x8000)))) {
                uVar12 = 0x8000;
              }
            }
            else {
              uVar12 = 0x7fff;
            }
            lam_rear_integ = uVar12;
          }
        }
      }
    }
    else if (lam_rear_trim_lim_hi_b < (short)uVar11) {
      lam_rear_trim = lam_rear_trim_lim_hi_b;
    }
    else {
      sVar2 = lam_rear_trim;
      if (sVar2 < lam_rear_trim_lim_lo_b) {
        lam_rear_trim = lam_rear_trim_lim_lo_b;
      }
      else {
        uVar11 = lam_rear_integ;
        uVar12 = uVar1 + uVar11;
        sVar2 = sVar3 + ((short)uVar11 >> 0xf) + (ushort)CARRY2(uVar1,uVar11);
        if ((sVar2 < 0) || ((sVar2 < 1 && (uVar12 < 0x8000)))) {
          if ((sVar2 < 0) && ((sVar2 < -1 || (uVar12 < 0x8000)))) {
            uVar12 = 0x8000;
          }
        }
        else {
          uVar12 = 0x7fff;
        }
        lam_rear_integ = uVar12;
      }
    }
  }
  return;
}



//////// lam_rear_learn @ 12fbf8  size 244
// callers: 138a42

/* [med/b26] transfer rear integral E3FC into learned offset E3F6 when stable / forced at full load
    */

ushort lam_rear_learn(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  byte bVar5;
  short sVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  uVar1 = load_map_pred;
  uVar8 = load_pred_filt_fast;
  bVar5 = lib_absdiff_u8(uVar1,uVar8 >> 8);
  if ((fuel_options & 8) == 0) {
    uVar8 = DAT_00fd30;
    DAT_00fd30 = uVar8 & 0xdfff;
    lam_rear_offset = 0;
    uVar8 = fuel_options & 8;
  }
  else {
    uVar8 = immo_status_word;
    if ((uVar8 & 0x20) == 0) {
      lam_rear_init_flag = lam_rear_init_val;
      uVar8 = DAT_00fd30;
      DAT_00fd30 = uVar8 & 0xdfff;
      uVar8 = (ushort)lam_rear_init_val;
    }
    else {
      uVar8 = dtc_control_word;
      if ((uVar8 & 0x1000) == 0) {
        cVar2 = lam_rear_init_flag;
        if (((((cVar2 == '\0') && (bVar3 = eng_speed_rpm32, DAT_109663 < bVar3)) &&
             (bVar3 = eng_speed_rpm32, bVar3 < DAT_109664)) &&
            ((bVar3 = load_map_pred, DAT_109661 < bVar3 &&
             (bVar3 = load_map_pred, bVar3 < DAT_109662)))) &&
           ((bVar3 = sens_coolant, DAT_10965f < bVar3 &&
            ((bVar3 = sens_coolant, bVar3 < DAT_109660 && (bVar5 < DAT_109665)))))) {
          uVar8 = DAT_00fd30;
          DAT_00fd30 = uVar8 | 0x2000;
          uVar7 = lam_rear_integ;
          sVar6 = lib_mul_s16_u16_sat(uVar7,lam_rear_learn_rate);
          uVar7 = lam_rear_offset;
          uVar7 = lib_add_s16_sat(uVar7,sVar6 >> 8);
          lam_rear_offset = uVar7;
          sVar4 = lam_rear_integ;
          lam_rear_integ = sVar4 - (sVar6 >> 8);
        }
        else {
          uVar8 = DAT_00fd30;
          DAT_00fd30 = uVar8 & 0xdfff;
        }
      }
      else {
        uVar8 = DAT_00fd30;
        DAT_00fd30 = uVar8 | 0x2000;
        uVar7 = lam_rear_integ;
        uVar8 = diag_flags_fd74;
        if ((uVar8 & 8) == 0) {
          uVar1 = DAT_109666;
        }
        else {
          uVar1 = DAT_10960d;
        }
        sVar6 = lib_mul_s16_u16_sat(uVar7,uVar1);
        uVar7 = lam_rear_offset;
        uVar7 = lib_add_s16_sat(uVar7,sVar6 >> 8);
        lam_rear_offset = uVar7;
        sVar4 = lam_rear_integ;
        lam_rear_integ = sVar4 - (sVar6 >> 8);
      }
      uVar8 = inj_start_opts & 0x40;
      if ((inj_start_opts & 0x40) != 0) {
        lam_rear_offset = lam_rear_offset_forced;
        uVar8 = lam_rear_offset_forced;
      }
    }
  }
  return uVar8;
}



//////// lam_rear_delay_dec @ 12fcec  size 22
// callers: 13866a

/* [med/b26] decrement rear-loop startup delay counter E3F8 while running */

void lam_rear_delay_dec(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = lam_rear_delay;
  if (((sVar1 != 0) && (uVar2 = eng_throttle_flags, (uVar2 & 0x20) == 0)) &&
     (uVar2 = fuel_cut_flags, (uVar2 & 0x2000) != 0)) {
    lam_rear_delay = sVar1 + -1;
  }
  return;
}



//////// lam_rear_enable @ 12fd02  size 88
// callers: 12f9d8

/* [med/b26] set immo_status_word.5 (rear trim active) when RPM/load/fault/CL conditions met */

ushort lam_rear_enable(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 in_r4;
  ushort uVar3;
  
  uVar3 = CONCAT11((char)((ushort)in_r4 >> 8),fuel_options) & 0xff08;
  if (((((fuel_options & 8) != 0) &&
       ((((uVar2 = DAT_00fd92, (uVar2 & 0x4000) == 0 || (uVar2 = Ram00fddc, (uVar2 & 0x4000) == 0))
         || ((uVar2 = DAT_00fd9e, (uVar2 & 0x4000) == 0 &&
             (uVar2 = DAT_00fde8, (uVar2 & 0x4000) == 0)))) &&
        ((uVar2 = DAT_00fd94, (uVar2 & 4) == 0 || (uVar2 = Ram00fdde, (uVar2 & 4) == 0)))))) &&
      ((uVar2 = DAT_00fd94, (uVar2 & 2) == 0 || (uVar2 = Ram00fdde, (uVar2 & 2) == 0)))) &&
     ((uVar2 = immo_status_word, (uVar2 & 0x80) != 0 && (uVar3 = lam_rear_delay, uVar3 == 0)))) {
    bVar1 = eng_speed_rpm32;
    uVar3 = (ushort)bVar1;
    if ((DAT_10960b < bVar1) &&
       (((bVar1 = load_map_pred, DAT_10960c < bVar1 && (uVar2 = DAT_00fd2e, (uVar2 & 0x4000) == 0))
        && (uVar2 = DAT_00fd30, (uVar2 & 2) == 0)))) {
      uVar2 = immo_status_word;
      immo_status_word = uVar2 | 0x20;
      return uVar3;
    }
  }
  uVar2 = immo_status_word;
  immo_status_word = uVar2 & 0xffdf;
  return uVar3;
}



//////// lam_rear_delay_set @ 12fd5a  size 64
// callers: 12f9bc 12f9d8

/* [med/b26] load rear delay E3F8 from coolant curve 0x2862, clamp to cal 0x2860 when FD74.3 */

void lam_rear_delay_set(undefined2 param_1)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = lam_rear_delay;
  if (((char)param_1 != '\0') || (uVar2 = fuel_cut_flags, (uVar2 & 0x400) != 0)) {
    uVar1 = sens_coolant;
    lib_axis_search_u8_x(0x5adb,uVar1,param_1);
    uVar3 = lib_interp1d_u16((short)&lam_rear_delay_clt_curve);
  }
  uVar2 = diag_flags_fd74;
  if (((uVar2 & 8) != 0) && (lam_rear_delay_max < uVar3)) {
    uVar3 = lam_rear_delay_max;
  }
  lam_rear_delay = uVar3;
  return;
}



//////// lam_heater1_drive @ 12fd9a  size 28
// callers: 1315ac 13156a

/* [med/b26] O2 heater 1 output stage (pin P8.0), request FD72.3, shadow FD5E, gate FD38.4 */

void lam_heater1_drive(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd38;
  if ((uVar1 & 0x10) == 0) {
    uVar1 = DAT_00fd72;
    if ((uVar1 & 8) == 0) {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 | 2;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 1) == 0) {
        uVar1 = P8;
        P8 = uVar1 | 1;
      }
    }
    else {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 & 0xfffd;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 1) == 0) {
        uVar1 = P8;
        P8 = uVar1 & 0xfffe;
        return;
      }
    }
  }
  return;
}



//////// lam_heater2_drive @ 12fdb6  size 38
// callers: 1315ac 13156a

/* [med/b26] O2 heater 2 output stage (pin P8.5), request FD72.4, gate FD38.5 + cal 0x033F.5 */

byte lam_heater2_drive(void)

{
  ushort uVar1;
  byte in_RL4;
  
  uVar1 = DAT_00fd38;
  if (((uVar1 & 0x20) == 0) && (in_RL4 = cfg_opt_033f & 0x20, in_RL4 == 0)) {
    uVar1 = DAT_00fd72;
    if ((uVar1 & 0x10) == 0) {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 | 8;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 4) == 0) {
        uVar1 = P8;
        P8 = uVar1 | 0x20;
      }
    }
    else {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 & 0xfff7;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 4) == 0) {
        uVar1 = P8;
        P8 = uVar1 & 0xffdf;
        return 0;
      }
    }
  }
  return in_RL4;
}



//////// ign_altmode_arm @ 12fddc  size 18
// callers: 12c7c0

/* [med/b26] load alt-ignition-mode request counters E015/E016 from cal 0x1732 */

void ign_altmode_arm(void)

{
  ign_altmode_req_a = ign_altmode_arm_count;
  ign_altmode_req_b = ign_altmode_arm_count;
  return;
}



//////// aux_output_fdb4_9_gate @ 12fdee  size 18
// callers: 1389e6

/* [high/b26] if cal 0x0353.0 clear run aux_output_fdb4_9 else set FD36.2 */

byte aux_output_fdb4_9_gate(void)

{
  ushort uVar1;
  byte bVar2;
  
  if ((ign_fixed_adv_override_opt & 1) == 0) {
    bVar2 = aux_output_fdb4_9();
    return bVar2;
  }
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 | 4;
  return ign_fixed_adv_override_opt & 1;
}



//////// ign_altmode_state_calc @ 12fe00  size 74
// callers: 12afa0

/* [med/b26] compute alt-ignition-mode state F68E (0/1/2) from E015/E016/E438/FD3E */

ushort ign_altmode_state_calc(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 in_r4;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar3 = CONCAT11((char)((ushort)in_r4 >> 8),ign_altmode_enable) & 0xff40;
  if ((ign_altmode_enable & 0x40) == 0) {
    can_tx_state_f68e = 0;
    return uVar3;
  }
  cVar1 = ign_altmode_req_b;
  uVar3 = CONCAT11((char)(uVar3 >> 8),cVar1);
  if ((cVar1 != '\0') && (uVar3 = crank_rpm, uVar3 < ign_altmode_time_thresh)) {
    can_tx_state_f68e = 1;
    return CONCAT11((char)(uVar3 >> 8),1);
  }
  ign_altmode_req_b = 0;
  uVar2 = diag_status_word2;
  uVar4 = (undefined1)(uVar3 >> 8);
  if ((uVar2 & 0x200) != 0) {
    can_tx_state_f68e = 2;
    return CONCAT11(uVar4,2);
  }
  uVar2 = diag_status_word2;
  if ((uVar2 & 0x100) == 0) {
    can_tx_state_f68e = 0;
    return uVar3;
  }
  can_tx_state_f68e = 1;
  return CONCAT11(uVar4,1);
}



//////// aux_output_fdb4_9 @ 12fe4a  size 170
// callers: 12fdee

/* [low/b26] on/off actuator driver for out_driver_image bit9, sequenced by alt-mode request */

void aux_output_fdb4_9(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 & 0xfbff;
  }
  else if ((ign_altmode_enable & 0x40) == 0) {
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 & 0xfbff;
    uVar2 = DAT_00fd36;
    DAT_00fd36 = uVar2 | 4;
  }
  else {
    cVar1 = ign_altmode_req_a;
    if ((cVar1 == '\0') || (uVar2 = crank_rpm, ign_altmode_time_thresh <= uVar2)) {
      uVar2 = diag_lamp_status;
      diag_lamp_status = uVar2 & 0xfbff;
      uVar2 = diag_status_word2;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd36;
        DAT_00fd36 = uVar2 | 4;
        uVar2 = diag_status_word2;
        if ((uVar2 & 0x100) == 0) {
          uVar2 = diag_lamp_status;
          diag_lamp_status = uVar2 & 0xfbff;
        }
        else {
          uVar2 = diag_lamp_status;
          diag_lamp_status = uVar2 | 0x400;
        }
      }
      else {
        uVar2 = DAT_00fd36;
        if ((uVar2 & 4) == 0) {
          uVar2 = DAT_00fd36;
          if ((uVar2 & 8) == 0) {
            cVar1 = ign_altmode_dbnc;
            if (cVar1 == '\0') {
              ign_altmode_dbnc = 3;
              uVar2 = DAT_00fd36;
              DAT_00fd36 = uVar2 | 8;
              uVar2 = diag_lamp_status;
              diag_lamp_status = uVar2 | 0x400;
            }
            else {
              ign_altmode_dbnc = cVar1 + -1;
              uVar2 = diag_lamp_status;
              diag_lamp_status = uVar2 & 0xfbff;
            }
          }
          else {
            cVar1 = ign_altmode_dbnc;
            if (cVar1 == '\0') {
              ign_altmode_dbnc = 3;
              uVar2 = DAT_00fd36;
              DAT_00fd36 = uVar2 & 0xfff7;
              uVar2 = diag_lamp_status;
              diag_lamp_status = uVar2 & 0xfbff;
            }
            else {
              ign_altmode_dbnc = cVar1 + -1;
              uVar2 = diag_lamp_status;
              diag_lamp_status = uVar2 | 0x400;
            }
          }
        }
        else {
          uVar2 = DAT_00fd36;
          DAT_00fd36 = uVar2 & 0xfffb;
          ign_altmode_dbnc = 3;
          uVar2 = DAT_00fd36;
          DAT_00fd36 = uVar2 | 8;
          uVar2 = diag_lamp_status;
          diag_lamp_status = uVar2 | 0x400;
        }
      }
    }
    else {
      uVar2 = diag_lamp_status;
      diag_lamp_status = uVar2 | 0x400;
      uVar2 = DAT_00fd36;
      DAT_00fd36 = uVar2 | 4;
    }
  }
  uVar2 = DAT_00fd38;
  if ((uVar2 & 8) == 0) {
    uVar2 = diag_lamp_status;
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
        return;
      }
    }
  }
  return;
}



//////// pwr_relay_mode_init @ 12fef4  size 12
// callers: 12c90c

/* [med/b26] module init: clear E059 and hold main relay on via out_main_relay_hold(1) */

void pwr_relay_mode_init(void)

{
  pwr_afterrun_timer = 0;
  out_main_relay_hold(1);
  return;
}



//////// out_main_relay_hold @ 12ff00  size 14
// callers: 12fef4 128baa

/* [high/b26] wrapper forwarding to P6.6 main-relay-hold pin driver */

void out_main_relay_hold(undefined1 param_1)

{
  out_main_relay_hold_drive(param_1);
  return;
}



//////// pwr_relay_mode_set @ 12ff0e  size 8
// callers: 128baa 128ada

/* [low/b26] store power/relay mode byte E059 from argument */

void pwr_relay_mode_set(undefined1 param_1)

{
  pwr_afterrun_timer = param_1;
  return;
}



//////// diag_event_counter_bump @ 12ff16  size 92
// callers: 13d0e4 125ee2 1228dc 12a7b2 1228d2 13aa00 13779c 132788 12b014 1219c0 13d0a8 13cfd4 13a9f2 12cb7e 12cb02 12cb28 122030 1228c8 125ed0 13785c 132834

/* [med/b26] inc/dec saturating diag counters E1F7/E1F8 by param; else bump bad-param sentinel E58A
    */

void diag_event_counter_bump(short param_1)

{
  short sVar1;
  undefined1 uVar2;
  
  if (param_1 == 0) {
    uVar2 = diag_cnt_e1f7;
    uVar2 = lib_add_u8_sat(uVar2,1);
    diag_cnt_e1f7 = uVar2;
  }
  else if (param_1 == 1) {
    uVar2 = diag_cnt_e1f7;
    uVar2 = lib_sub_u8_floor0(uVar2,1,1);
    diag_cnt_e1f7 = uVar2;
  }
  else if (param_1 == 2) {
    uVar2 = pwr_hold_refcount;
    uVar2 = lib_add_u8_sat(uVar2,1);
    pwr_hold_refcount = uVar2;
  }
  else if (param_1 == 3) {
    uVar2 = pwr_hold_refcount;
    uVar2 = lib_sub_u8_floor0(uVar2,1,3);
    pwr_hold_refcount = uVar2;
  }
  else {
    sVar1 = err_bad_param_cnt;
    err_bad_param_cnt = sVar1 + 1;
  }
  return;
}



//////// out_main_relay_hold_drive @ 12ff72  size 38
// callers: 12ff00

/* [med/b26] drive main-relay-hold pin P6.6 (1=hold,0=release) with FD5E shadow */

void out_main_relay_hold_drive(char param_1)

{
  short sVar1;
  ushort uVar2;
  
  if (param_1 == '\x01') {
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 | 0x200;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = P6;
      P6 = uVar2 | 0x40;
      return;
    }
  }
  else if (param_1 == '\0') {
    uVar2 = out_diag_state_b;
    out_diag_state_b = uVar2 & 0xfdff;
    uVar2 = out_diag_state_b;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = P6;
      P6 = uVar2 & 0xffbf;
      return;
    }
  }
  else {
    sVar1 = err_bad_param_cnt;
    err_bad_param_cnt = sVar1 + 1;
  }
  return;
}



//////// out_stage_fdb0_3 @ 12ff98  size 28
// callers: 137cce 137a48

/* [low/b26] generic output stage to FDB0.3, request FD70.11, gate FD36.14, shadow FD60 */

void out_stage_fdb0_3(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd36;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x800) == 0) {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 & 0xdfff;
      uVar1 = out_diag_state_a;
      if ((uVar1 & 0x1000) == 0) {
        uVar1 = DAT_00fdb0;
        DAT_00fdb0 = uVar1 & 0xfff7;
      }
    }
    else {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 | 0x2000;
      uVar1 = out_diag_state_a;
      if ((uVar1 & 0x1000) == 0) {
        uVar1 = DAT_00fdb0;
        DAT_00fdb0 = uVar1 | 8;
        return;
      }
    }
  }
  return;
}



//////// out_stage_fdb0_2 @ 12ffb4  size 28
// callers: 13b84e 13b818

/* [low/b26] generic output stage to FDB0.2, request FD72.13, gate FD38.6, shadow FD60 */

void out_stage_fdb0_2(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd38;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = DAT_00fd72;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 & 0x7fff;
      uVar1 = out_diag_state_a;
      if ((uVar1 & 0x4000) == 0) {
        uVar1 = DAT_00fdb0;
        DAT_00fdb0 = uVar1 & 0xfffb;
      }
    }
    else {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 | 0x8000;
      uVar1 = out_diag_state_a;
      if ((uVar1 & 0x4000) == 0) {
        uVar1 = DAT_00fdb0;
        DAT_00fdb0 = uVar1 | 4;
        return;
      }
    }
  }
  return;
}



//////// stub_ret_12ffd0 @ 12ffd0  size 6
// callers: 1325be

/* [high/b26] empty function (single RET), module-table slot */

void stub_ret_12ffd0(void)

{
  return;
}



//////// stub_ret_12ffd6 @ 12ffd6  size 6
// callers: 132788

/* [high/b26] empty function (single RET), no-op hook */

void stub_ret_12ffd6(void)

{
  return;
}



//////// stub_ret_12ffdc @ 12ffdc  size 6
// callers: 1325be

/* [high/b26] empty function (single RET), no-op hook */

void stub_ret_12ffdc(void)

{
  return;
}



//////// stub_ret_12ffe2 @ 12ffe2  size 6
// callers: 132788

/* [high/b26] empty function (single RET), no-op hook */

void stub_ret_12ffe2(void)

{
  return;
}



//////// crank_cc15_capture_ready @ 12ffe8  size 24
// callers: 1325be 132834

/* [med/b26] arm CC15 capture latch; return 1 when a crank edge captured and not yet synced */

undefined1 crank_cc15_capture_ready(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd6a;
  if ((uVar1 & 0x200) == 0) {
    uVar1 = CC15IC;
    CC15IC = uVar1 & 0xff7f;
    uVar1 = flags_fd6a;
    flags_fd6a = uVar1 | 0x200;
  }
  uVar1 = CC15IC;
  if (((uVar1 & 0x80) == 0) || (uVar1 = sync_status, (uVar1 & 0x100) != 0)) {
    return 0;
  }
  return 1;
}


