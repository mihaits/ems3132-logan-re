
//////// ign_antijerk_filt_reset @ 12c034  size 10
// callers: 12b6aa

/* [med/b23] reset anti-jerk RPM filter E386 = E43E */

void ign_antijerk_filt_reset(void)

{
  undefined2 uVar1;
  
  uVar1 = crank_rpm_x8;
  ign_antijerk_rpm_filt = uVar1;
  return;
}



//////// os_overrun_dashpot_eval @ 12c03e  size 168
// callers: 1393f4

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
  
  uVar3 = DAT_00fd22;
  DAT_00fd22 = uVar3 & 0x7fff;
  uVar3 = DAT_00fd22;
  if ((uVar3 & 0x400) == 0) {
    uVar3 = DAT_00fd22;
    DAT_00fd22 = uVar3 & 0x7fff;
    DAT_00e05f = DAT_108d6d;
  }
  else {
    uVar3 = idle_stepper_flags;
    if (((uVar3 & 1) == 0) ||
       ((uVar3 = DAT_00fd14, (uVar3 & 8) != 0 && ((crank_phase_opts & 0x20) != 0)))) {
      uVar3 = DAT_00fd22;
      DAT_00fd22 = uVar3 & 0x7fff;
    }
    else {
      uVar3 = sys_mode_fd1e;
      if ((uVar3 & 8) == 0) {
        uVar3 = DAT_00fd22;
        DAT_00fd22 = uVar3 | 0x8000;
      }
      else {
        cVar1 = DAT_00e05f;
        if (cVar1 == '\0') {
          uVar3 = DAT_00fd22;
          DAT_00fd22 = uVar3 | 0x8000;
        }
      }
    }
  }
  uVar3 = DAT_00fd22;
  if ((uVar3 & 0x200) != 0) {
    bVar4 = trans_gear_index;
    in_RL5 = *(byte *)((uint3)bVar4 + 0x108d46);
    bVar4 = eng_speed_rpm32;
    if ((((in_RL5 < bVar4) && (bVar4 = sens_coolant, DAT_108d4d < bVar4)) &&
        ((uVar3 = DAT_00fd14, (uVar3 & 8) == 0 || (in_RL5 = crank_phase_opts & 0x20, in_RL5 == 0))))
       && (uVar3 = DAT_00fd1e, (uVar3 & 0x800) == 0)) {
      uVar3 = DAT_00fd22;
      DAT_00fd22 = uVar3 | 0x2000;
      uVar3 = eng_throttle_flags;
      if (((((uVar3 & 0x20) == 0) && (bVar4 = sens_map, DAT_108d4e < bVar4)) && (bVar4 < DAT_108d4f)
          ) && (uVar3 = crank_rpm_word, uVar3 < DAT_10acaa)) {
        uVar2 = load_map_pred;
        uVar3 = load_map_ref;
        bVar4 = lib_absdiff_u8(uVar2,uVar3 >> 8);
        in_RL5 = extraout_RL5;
        if (bVar4 < DAT_108d50) {
          uVar3 = DAT_00fd22;
          DAT_00fd22 = uVar3 | 0x4000;
          return extraout_RL5;
        }
      }
      uVar3 = DAT_00fd22;
      DAT_00fd22 = uVar3 & 0xbfff;
      return in_RL5;
    }
  }
  uVar3 = DAT_00fd22;
  DAT_00fd22 = uVar3 & 0xdfff;
  uVar3 = DAT_00fd22;
  DAT_00fd22 = uVar3 & 0xbfff;
  return in_RL5;
}



//////// ign_retard_evt_reset @ 12c0e6  size 16
// callers: 12c5e8

/* [high/b24] [high/ignition] resets event-retard outputs E114/E115 and FD2A bit0 */

void ign_retard_evt_reset(void)

{
  ushort uVar1;
  
  ign_retard_evt_fd20_4 = 0;
  DAT_00e12e = 0;
  DAT_00e12d = 0;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xfff7;
  return;
}



//////// ign_retard_terms_calc @ 12c0f6  size 724
// callers: 139148

/* [med/ignition] event/closed-throttle retards E10D,E10E,E10F,E110,E111 */

void ign_retard_terms_calc(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  byte bVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar6 = fuel_cut_flags;
  if ((((uVar6 & 4) == 0) || (bVar4 = eng_speed_rpm32, DAT_108eb3 <= bVar4)) ||
     (bVar4 = sens_map, DAT_108eb2 <= bVar4)) {
    uVar6 = idle_stepper_flags;
    idle_stepper_flags = uVar6 & 0xfff7;
    ign_retard_evt_fd1e_f = 0;
  }
  else {
    uVar6 = idle_stepper_flags;
    if ((uVar6 & 8) == 0) {
      uVar6 = lib_interp1d_u8_equidistant(0xea9,0x5dac,bVar4);
      uVar6 = uVar6 & 0xff;
      uVar5 = DAT_00fd6e;
      if ((uVar5 & 0x400) != 0) {
        uVar6 = uVar6 - DAT_108eb4;
      }
      if ((short)uVar6 < 0x100) {
        if ((short)uVar6 < 0) {
          uVar6 = 0;
        }
      }
      else {
        uVar6 = 0xff;
      }
      DAT_00e12b = (char)uVar6;
      uVar6 = idle_stepper_flags;
      idle_stepper_flags = uVar6 | 8;
      DAT_00e12c = 0xff;
    }
    else {
      uVar2 = DAT_00e12c;
      uVar2 = lib_sub_u8_floor0(uVar2,DAT_108eb5);
      DAT_00e12c = uVar2;
    }
    bVar4 = DAT_00e12b;
    bVar1 = DAT_00e12c;
    ign_retard_evt_fd1e_f = (char)((ushort)bVar4 * (ushort)bVar1 >> 8);
  }
  uVar6 = eng_throttle_flags;
  if ((((uVar6 & 0x20) == 0) || (bVar4 = vss_nv_ratio, DAT_108ecd < bVar4)) ||
     ((bVar4 = sens_map, DAT_108eca <= bVar4 && (uVar6 = DAT_00fd22, (uVar6 & 0x200) != 0)))) {
    uVar2 = DAT_00e12d;
    uVar2 = lib_sub_u8_floor0(uVar2,DAT_108ecc);
    DAT_00e12d = uVar2;
  }
  else {
    uVar2 = DAT_00e12d;
    uVar2 = lib_add_u8_sat(uVar2,DAT_108ecb);
    DAT_00e12d = uVar2;
  }
  ign_retard_closed_throttle = 0;
  cVar3 = DAT_00e12d;
  if (cVar3 != '\0') {
    lib_axis_save_x();
    uVar6 = lib_interp1d_u8(0xeb6);
    uVar2 = load_map_rel;
    uVar5 = lib_interp1d_u8_equidistant(0xece,0x5dac,uVar2);
    bVar4 = DAT_00e12d;
    ign_retard_closed_throttle =
         (char)((ushort)bVar4 * ((short)((uVar5 & 0xff) * (uVar6 & 0xff)) >> 8 & 0xffU) >> 8);
  }
  bVar4 = DAT_00e12e;
  uVar6 = (ushort)bVar4;
  uVar5 = fuel_cut_flags;
  if (((uVar5 & 0x200) == 0) || (bVar4 = eng_speed_rpm32, DAT_108eed <= bVar4)) {
    if (uVar6 != 0) {
      uVar2 = DAT_00e12f;
      cVar3 = lib_sub_u8_floor0(uVar2,1);
      DAT_00e12f = cVar3;
      if (cVar3 == '\0') {
        DAT_00e12f = DAT_108eec;
        uVar6 = uVar6 - DAT_108eeb;
      }
    }
  }
  else {
    uVar2 = lib_add_u8_sat(bVar4,bVar4);
    DAT_00e2db = uVar2;
    uVar6 = eng_throttle_flags;
    if ((uVar6 & 1) == 0) {
      DAT_00e12f = DAT_108ee9;
      uVar6 = lib_interp1d_u8_equidistant(0xed7,0x5dac,uVar2);
      uVar6 = uVar6 & 0xff;
    }
    else {
      DAT_00e12f = DAT_108eea;
      uVar6 = lib_interp1d_u8_equidistant(0xee0,0x5dac,uVar2);
      uVar6 = uVar6 & 0xff;
    }
  }
  if ((short)uVar6 < 1) {
    ign_retard_evt_fd20_6 = 0;
    uVar6 = 0;
  }
  else {
    uVar2 = load_map_rel;
    uVar5 = lib_interp1d_u8_equidistant(0xece,0x5dac,uVar2);
    ign_retard_evt_fd20_6 = (char)((uVar5 & 0xff) * uVar6 >> 8);
  }
  DAT_00e12e = (char)uVar6;
  uVar6 = fuel_cut_flags;
  fuel_cut_flags = uVar6 & 0xfdff;
  bVar4 = ign_retard_evt_fd20_4;
  uVar6 = (ushort)bVar4;
  bVar4 = idle_target_rpm32;
  bVar1 = eng_speed_rpm32;
  if ((short)(ushort)bVar1 < (short)((ushort)bVar4 + (short)DAT_108ef2)) {
    DAT_00e130 = 0;
    uVar6 = 0;
  }
  else {
    uVar5 = eng_throttle_flags;
    if ((uVar5 & 1) == 0) {
      uVar5 = fuel_cut_flags;
      if ((uVar5 & 0x80) == 0) {
        if (uVar6 != 0) {
          uVar2 = DAT_00e130;
          cVar3 = lib_sub_u8_floor0(uVar2,1);
          DAT_00e130 = cVar3;
          if (cVar3 == '\0') {
            DAT_00e130 = DAT_108ef0;
            uVar6 = uVar6 - DAT_108eef;
            if ((short)uVar6 < 0) {
              uVar6 = 0;
            }
          }
        }
      }
      else {
        DAT_00e130 = DAT_108eee;
        uVar6 = (ushort)DAT_108ef1;
      }
    }
  }
  ign_retard_evt_fd20_4 = (char)uVar6;
  uVar6 = fuel_cut_flags;
  fuel_cut_flags = uVar6 & 0xff7f;
  bVar4 = vss_nv_ratio;
  if (((DAT_108ef3 < bVar4) && (bVar4 < DAT_108ef4)) && (bVar4 = sens_coolant, DAT_108ef5 < bVar4))
  {
    lib_axis_save_x();
    uVar2 = load_map_pred;
    uVar6 = load_map_pred_filt;
    uVar2 = lib_sub_u8_floor0(uVar2,uVar6 >> 8);
    DAT_00e2da = uVar2;
    bVar4 = lib_interp1d_u8(0xf0a);
    uVar6 = lib_interp1d_u8(0xef6);
    uVar5 = lib_interp1d_u8_equidistant(0xf1e,0x5dad,uVar2);
    if ((byte)((uVar6 & 0xff) * (uVar5 & 0xff) >> 8) < bVar4) {
      uVar6 = lib_interp1d_u8(0xef6);
      uVar5 = lib_interp1d_u8_equidistant(0xf1e,0x5dad,uVar2,uVar6 & 0xff);
      uVar2 = (undefined1)((uVar6 & 0xff) * (uVar5 & 0xff) >> 8);
    }
    else {
      uVar2 = lib_interp1d_u8(0xf0a);
    }
    ign_retard_e282 = uVar2;
  }
  else {
    ign_retard_e282 = 0;
  }
  return;
}



//////// os_worker_list_a @ 12c3ca  size 226
// callers: 1287de

/* [high/b24] [high/os] fixed-order dispatcher calling ~56 subsystem workers */

void os_worker_list_a(void)

{
  dtc2_cycle_maturation();
  dtc_scan_init();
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
  mil_lamp_timer_arm();
  ign_altmode_reset_trampoline2();
  ign_idlecorr_reset_a();
  fuel_wallfilm_poweron();
  inj_prime_fire_poweron();
  knk_adapt_store_wrap2();
  out_pwm3_gauge_reset1();
  return;
}



//////// os_worker_list_b @ 12c4ac  size 106
// callers: 1287de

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
  vss_clear_fd4c_2();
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



//////// init_modules_list1 @ 12c516  size 194
// callers: 128700

/* [med/os] calls ~42 module init functions */

void init_modules_list1(void)

{
  immo_key_on_manager();
  immo_auth_task();
  ign_run_state_reset();
  knk_oct_adapt_init();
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
  dtc_scan_publish();
  knk_window_cal_load();
  os_init_stub_nop();
  inj_seq_init_a();
  vss_aux_init();
  diag_set_warmup_init();
  ign_altmode_reset_trampoline1();
  diag_poweron_count_inc();
  knk_adapt_store_wrap();
  ccp_resume_startup();
  return;
}



//////// os_wrap_128eac @ 12c5d8  size 6
// callers: 129302

/* [high/b24] [high/os] thin wrapper calling FUN_128EAC */

void os_wrap_128eac(void)

{
  pump_handler_run();
  return;
}



//////// os_wrap_128ada_1377ac @ 12c5de  size 10
// callers: 129988

/* [high/b24] [high/os] wrapper calling FUN_128ADA then FUN_1377AC */

void os_wrap_128ada_1377ac(void)

{
  pwr_hook_12ff0e();
  restart_mode_select();
  return;
}



//////// init_modules_list2 @ 12c5e8  size 178
// callers: 129988 128700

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
  knk_oct_adapt_reset();
  return;
}



//////// os_wrap_128ed2 @ 12c69a  size 12
// callers: 1387c6 138bde 138d50

/* [high/b24] [high/os] thin wrapper forwarding arg to FUN_128ED2 */

void os_wrap_128ed2(undefined2 param_1)

{
  pump_prime_req_latch(param_1);
  return;
}



//////// os_dispatch_group_a @ 12c6a6  size 36
// callers: 138d7a 138bde 138d50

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



//////// os_dispatch_group_b @ 12c6ca  size 72
// callers: 138d7a 138c16 138bde 138d50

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



//////// os_wrap_12204a @ 12c712  size 10
// callers: 1287de 129302 121e5a

/* [high/b24] [high/os] thin wrapper calling FUN_12204A */

void os_wrap_12204a(void)

{
  knk_oct_adapt_keyon();
  immo_force_authorized();
  return;
}



//////// idle_worker_a @ 12c71c  size 38
// callers: 12c3ca

/* [med/b24] [med/sensors_idle_ac] idle worker: reset-common, E118 from cal 0x913B, phase set(3) */

void idle_worker_a(void)

{
  ushort uVar1;
  
  idle_step_reset_common();
  idle_step_home_cnt = idle_step_home_steps;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xdfff;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0x7fff;
  idle_step_var23 = idle_var23_init;
  uVar1 = idle_stepper_flags;
  if ((uVar1 & 0x200) != 0) {
    diag_event_counter_bump(3);
    uVar1 = idle_stepper_flags;
    idle_stepper_flags = uVar1 & 0xfdff;
  }
  return;
}



//////// idle_worker_b @ 12c742  size 10
// callers: 12c4ac

/* [med/b24] [med/sensors_idle_ac] idle worker: phase set(2), FD2A bit6 */

void idle_worker_b(void)

{
  ushort uVar1;
  
  diag_event_counter_bump(2);
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 | 0x200;
  return;
}



//////// idle_init @ 12c74c  size 38
// callers: 12c516

/* [med/b24] [med/sensors_idle_ac] idle-air init: clears flags, E38E=3, NV restore, one actuator cmd
    */

void idle_init(void)

{
  ushort uVar1;
  
  idle_step_reset_common();
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xfeff;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xff7f;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xfdff;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xdfff;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0x7fff;
  idle_step_state = 3;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 | 0x2000;
  idle_disable();
  idle_step_diag = 0;
  idle_actuator_cmd();
  return;
}



//////// idle_step_cnt_reset @ 12c772  size 38
// callers: 138c64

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



//////// idle_step_state_machine @ 12c798  size 188
// callers: 1393f4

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
    uVar9 = DAT_00fd50;
    DAT_00fd50 = uVar9 & 0xdfff;
  }
  else {
    bVar1 = load_map_rel;
    if (bVar1 <= idle_step_pos_lo) {
      uVar9 = DAT_00fd50;
      DAT_00fd50 = uVar9 | 0x2000;
    }
  }
  bVar1 = idle_step_cnt_a;
  if (((idle_step_cnt_thr <= bVar1) || (bVar1 = idle_step_cnt_b, idle_step_cnt_thr <= bVar1)) &&
     (bVar1 = sens_coolant, idle_coolant_thr2 < bVar1)) {
    uVar9 = idle_stepper_flags;
    idle_stepper_flags = uVar9 | 0x20;
  }
  uVar9 = eng_throttle_flags;
  if (((uVar9 & 0x80) == 0) && (uVar9 = immo_comm_flags, (uVar9 & 0x8000) == 0)) {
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
  uVar9 = DAT_00fd92;
  if (((uVar9 & 0x8000) != 0) && (uVar9 = idle_stepper_flags, (uVar9 & 0x80) == 0)) {
    uVar9 = idle_stepper_flags;
    idle_stepper_flags = uVar9 | 0x80;
  }
  uVar9 = DAT_00fd4a;
  if ((((((uVar9 & 0x800) == 0) && (uVar9 = DAT_00fd8c, (uVar9 & 0x80) == 0)) &&
       (uVar9 = eng_throttle_flags, (uVar9 & 0x20) != 0)) &&
      ((uVar9 = DAT_00fd8c, (uVar9 & 0x1000) == 0 && (sVar3 = idle_step_state, sVar3 == 3)))) &&
     ((uVar9 = out_dash_src_flag, (uVar9 & 0x200) == 0 &&
      (uVar9 = immo_status_word, (uVar9 & 0x40) == 0)))) {
    cVar7 = idle_step_var23;
    if (cVar7 == '\0') {
      uVar9 = idle_stepper_flags;
      idle_stepper_flags = uVar9 | 0x8000;
    }
  }
  else {
    idle_step_var23 = idle_var23_init;
  }
  uVar9 = idle_step_state;
  if (4 < uVar9) goto LAB_12cae8;
  uVar8 = *(ushort *)(uVar9 * 2 + 0x55ec & 0x3fff);
  uVar10 = (undefined1)(uVar8 >> 8);
  switch(uVar9) {
  case 0:
    uVar9 = eng_throttle_flags;
    if ((uVar9 & 0x80) == 0) {
      uVar9 = DAT_00fd50;
      if ((uVar9 & 0x1000) != 0) {
        cVar7 = idle_step_home_cnt;
        uVar9 = CONCAT11(uVar10,cVar7);
        if (cVar7 != '\0') goto LAB_12c880;
      }
      idle_step_state = 2;
      uVar9 = idle_diag_set_50();
    }
    else {
      uVar9 = DAT_00fd50;
      if (((uVar9 & 0x1000) == 0) || (uVar5 = DAT_00fd92, uVar9 = uVar8, (uVar5 & 0x8000) != 0)) {
        idle_step_state = 3;
        uVar9 = idle_actuator_cmd();
      }
    }
LAB_12c880:
    uVar8 = DAT_00fd50;
    if ((uVar8 & 0x1000) == 0) {
      uVar8 = idle_stepper_flags;
      idle_stepper_flags = uVar8 & 0xffdf;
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
      uVar9 = idle_stepper_flags;
      if ((uVar9 & 0x1000) == 0) {
        uVar5 = DAT_00fd50;
        uVar9 = uVar8;
        if ((uVar5 & 0x800) != 0) {
          cVar7 = idle_step_var22;
          uVar9 = CONCAT11(uVar10,cVar7);
          if (cVar7 != '\0') break;
        }
        uVar8 = idle_stepper_flags;
        if ((uVar8 & 0x40) == 0) {
          uVar9 = idle_stepper_flags;
          idle_stepper_flags = uVar9 | 0x40;
          uVar9 = idle_stepper_flags;
          idle_stepper_flags = uVar9 & 0xfdff;
          uVar9 = diag_event_counter_bump(3);
        }
      }
      else {
        cVar7 = idle_step_home_cnt;
        if (cVar7 == '\0') {
          uVar9 = idle_stepper_flags;
          idle_stepper_flags = uVar9 & 0xefff;
          uVar9 = DAT_00fd50;
          DAT_00fd50 = uVar9 | 0x800;
          idle_step_var22 = idle_var22_init;
          uVar9 = idle_stepper_flags;
          idle_stepper_flags = uVar9 & 0xffbf;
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
      uVar9 = DAT_00fd50;
      DAT_00fd50 = uVar9 & 0xf7ff;
      uVar9 = idle_stepper_flags;
      idle_stepper_flags = uVar9 & 0xffbf;
      idle_step_state = 3;
      uVar9 = idle_actuator_cmd();
    }
    break;
  case 3:
    uVar9 = idle_stepper_flags;
    uVar5 = DAT_00fd32;
    uVar8 = idle_stepper_flags;
    idle_stepper_flags = uVar8 & 0xfbff | ((uVar5 & 2) >> 1) << 10;
    if (((uVar9 & 0x400) == 0x400) || (uVar9 = idle_stepper_flags, (uVar9 & 0x800) == 0)) {
      uVar9 = idle_stepper_flags;
      if ((uVar9 & 0x2000) == 0) {
        uVar9 = idle_stepper_flags;
        if ((uVar9 & 0x4000) == 0) {
          uVar9 = eng_throttle_flags;
          if ((uVar9 & 0x80) == 0) {
            uVar9 = idle_stepper_flags;
            if ((((uVar9 & 0x20) == 0) && (uVar9 = idle_stepper_flags, (uVar9 & 0x80) == 0)) ||
               ((cVar7 = idle_step_home_cnt, cVar7 == '\0' ||
                ((uVar9 = DAT_00fd92, (uVar9 & 0x8000) != 0 ||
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
            if ((uVar9 & 0x4000) == 0) {
              bVar1 = vss_speed;
              if (((((idle_vss_thr_lo < bVar1) && (bVar1 = vss_nv_ratio, bVar1 < idle_vss_ratio_thr)
                    ) && (bVar1 = sens_map, idle_map_thr < bVar1)) &&
                  (((cVar7 = idle_step_cnt_a, cVar7 == idle_step_cnt_target ||
                    (cVar7 = idle_step_cnt_b, cVar7 == idle_step_cnt_target)) ||
                   ((uVar9 = idle_stepper_flags, (uVar9 & 0x80) != 0 ||
                    (uVar9 = idle_stepper_flags, (uVar9 & 0x8000) != 0)))))) &&
                 (uVar9 = DAT_00fd92, (uVar9 & 0x8000) == 0)) {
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
            uVar9 = idle_stepper_flags;
            if ((((uVar9 & 0x20) == 0) && (uVar9 = idle_stepper_flags, (uVar9 & 0x80) == 0)) ||
               ((cVar7 = idle_step_home_cnt, cVar7 == '\0' ||
                ((uVar9 = DAT_00fd92, (uVar9 & 0x8000) != 0 ||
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
            if (((uVar9 & 0x4000) != 0) &&
               ((((immo_option_byte & 0x20) != 0 || (cVar7 = immo_is_passed(), cVar7 == '\0')) &&
                (bVar1 = sens_coolant, idle_coolant_thr2 < bVar1)))) {
              uVar9 = idle_stepper_flags;
              idle_stepper_flags = uVar9 | 0x20;
            }
            uVar9 = idle_actuator_cmd();
          }
        }
      }
      else {
        uVar9 = eng_throttle_flags;
        if ((uVar9 & 0x80) == 0) {
          uVar9 = idle_stepper_flags;
          if ((((((uVar9 & 0x100) == 0) && (uVar9 = fuel_cut_flags, (uVar9 & 0x2000) == 0)) ||
               (uVar9 = idle_stepper_flags, (uVar9 & 0x80) != 0)) &&
              ((bVar1 = sens_coolant, idle_coolant_thr2 < bVar1 &&
               (uVar9 = DAT_00fd8c, (uVar9 & 0x800) == 0)))) &&
             ((uVar9 = DAT_00fd92, (uVar9 & 0x8000) == 0 &&
              (((immo_option_byte & 0x20) != 0 || (cVar7 = immo_is_passed(), cVar7 == '\0')))))) {
            idle_step_state = 0;
            uVar9 = idle_diag_set_20();
          }
          else {
            uVar9 = idle_stepper_flags;
            if (((uVar9 & 0x20) == 0) || (uVar9 = DAT_00fd92, (uVar9 & 0x8000) != 0)) {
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
      uVar9 = idle_stepper_flags;
      idle_stepper_flags = uVar9 & 0xf7ff;
      idle_step_state = 0;
      uVar9 = idle_diag_set_20();
    }
    break;
  case 4:
    uVar9 = DAT_00fd50;
    if (((uVar9 & 0x1000) == 0) || (uVar9 = DAT_00fd92, (uVar9 & 0x8000) != 0)) {
LAB_12cad6:
      idle_step_state = 3;
      uVar9 = idle_actuator_cmd();
    }
    else {
      cVar7 = idle_step_var22;
      uVar9 = CONCAT11(uVar10,cVar7);
      if (cVar7 == '\0') goto LAB_12cad6;
    }
    uVar8 = DAT_00fd50;
    if ((uVar8 & 0x1000) == 0) {
      uVar8 = idle_stepper_flags;
      idle_stepper_flags = uVar8 & 0xffdf;
      uVar8 = idle_stepper_flags;
      idle_stepper_flags = uVar8 & 0x7fff;
    }
  }
LAB_12cae8:
  uVar4 = idle_stepper_flags;
  uVar5 = out_dash_src_flag;
  uVar8 = idle_stepper_flags;
  idle_stepper_flags = uVar8 & 0xdfff | ((uVar5 & 0x200) >> 9) << 0xd;
  uVar4 = idle_stepper_flags;
  uVar5 = immo_status_word;
  uVar8 = idle_stepper_flags;
  idle_stepper_flags = uVar8 & 0xbfff | ((uVar5 & 0x40) >> 6) << 0xe;
  return uVar9;
}



//////// caseD_0 @ 12c854  size 58
// callers: 

void switchD_12c852::caseD_0(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = DAT_00fd50;
    if (((uVar2 & 0x1000) == 0) || (cVar1 = idle_step_home_cnt, cVar1 == '\0')) {
      idle_step_state = 2;
      idle_diag_set_50();
    }
  }
  else {
    uVar2 = DAT_00fd50;
    if (((uVar2 & 0x1000) == 0) || (uVar2 = DAT_00fd92, (uVar2 & 0x8000) != 0)) {
      idle_step_state = 3;
      idle_actuator_cmd();
    }
  }
  uVar2 = DAT_00fd50;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = idle_stepper_flags;
    idle_stepper_flags = uVar2 & 0xffdf;
  }
  uVar3 = idle_stepper_flags;
  uVar4 = out_dash_src_flag;
  uVar2 = idle_stepper_flags;
  idle_stepper_flags = uVar2 & 0xdfff | ((uVar4 & 0x200) >> 9) << 0xd;
  uVar3 = idle_stepper_flags;
  uVar4 = immo_status_word;
  uVar2 = idle_stepper_flags;
  idle_stepper_flags = uVar2 & 0xbfff | ((uVar4 & 0x40) >> 6) << 0xe;
  return;
}



//////// caseD_1 @ 12c88e  size 56
// callers: 

void switchD_12c852::caseD_1(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  
  uVar4 = eng_throttle_flags;
  if ((uVar4 & 0x80) == 0) {
    bVar6 = lib_sub_u8_floor0(idle_step_home_steps,idle_step_home_margin);
    bVar1 = idle_step_home_cnt;
    bVar2 = idle_step_home_cnt;
    if (bVar6 == bVar2 || bVar6 < bVar1) {
      idle_diag_set_70();
    }
    else {
      idle_step_state = 0;
      idle_diag_set_20();
    }
  }
  else {
    idle_step_state = 3;
    idle_actuator_cmd();
  }
  uVar3 = idle_stepper_flags;
  uVar5 = out_dash_src_flag;
  uVar4 = idle_stepper_flags;
  idle_stepper_flags = uVar4 & 0xdfff | ((uVar5 & 0x200) >> 9) << 0xd;
  uVar3 = idle_stepper_flags;
  uVar5 = immo_status_word;
  uVar4 = idle_stepper_flags;
  idle_stepper_flags = uVar4 & 0xbfff | ((uVar5 & 0x40) >> 6) << 0xe;
  return;
}



//////// caseD_2 @ 12c8c6  size 118
// callers: 

void switchD_12c852::caseD_2(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = eng_throttle_flags;
  if ((uVar3 & 0x80) == 0) {
    uVar3 = idle_stepper_flags;
    if ((uVar3 & 0x1000) == 0) {
      uVar3 = DAT_00fd50;
      if ((((uVar3 & 0x800) == 0) || (cVar1 = idle_step_var22, cVar1 == '\0')) &&
         (uVar3 = idle_stepper_flags, (uVar3 & 0x40) == 0)) {
        uVar3 = idle_stepper_flags;
        idle_stepper_flags = uVar3 | 0x40;
        uVar3 = idle_stepper_flags;
        idle_stepper_flags = uVar3 & 0xfdff;
        diag_event_counter_bump(3);
      }
    }
    else {
      cVar1 = idle_step_home_cnt;
      if (cVar1 == '\0') {
        uVar3 = idle_stepper_flags;
        idle_stepper_flags = uVar3 & 0xefff;
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x800;
        idle_step_var22 = idle_var22_init;
        uVar3 = idle_stepper_flags;
        idle_stepper_flags = uVar3 & 0xffbf;
        idle_step_cmd = (ushort)idle_step_init_cmd << 8;
        idle_actuator_cmd = (ushort)idle_step_init_cmd << 8;
      }
      else {
        idle_air_default_calc();
        uVar2 = idle_air_cmd;
        idle_step_cmd = uVar2;
        idle_actuator_cmd = uVar2;
      }
    }
  }
  else {
    uVar3 = DAT_00fd50;
    DAT_00fd50 = uVar3 & 0xf7ff;
    uVar3 = idle_stepper_flags;
    idle_stepper_flags = uVar3 & 0xffbf;
    idle_step_state = 3;
    idle_actuator_cmd();
  }
  uVar2 = idle_stepper_flags;
  uVar4 = out_dash_src_flag;
  uVar3 = idle_stepper_flags;
  idle_stepper_flags = uVar3 & 0xdfff | ((uVar4 & 0x200) >> 9) << 0xd;
  uVar2 = idle_stepper_flags;
  uVar4 = immo_status_word;
  uVar3 = idle_stepper_flags;
  idle_stepper_flags = uVar3 & 0xbfff | ((uVar4 & 0x40) >> 6) << 0xe;
  return;
}



//////// caseD_3 @ 12c93c  size 396
// callers: 

void switchD_12c852::caseD_3(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  char cVar6;
  
  uVar2 = idle_stepper_flags;
  uVar5 = DAT_00fd32;
  uVar3 = idle_stepper_flags;
  idle_stepper_flags = uVar3 & 0xfbff | ((uVar5 & 2) >> 1) << 10;
  if (((uVar2 & 0x400) == 0x400) || (uVar2 = idle_stepper_flags, (uVar2 & 0x800) == 0)) {
    uVar2 = idle_stepper_flags;
    if ((uVar2 & 0x2000) == 0) {
      uVar2 = idle_stepper_flags;
      if ((uVar2 & 0x4000) == 0) {
        uVar2 = eng_throttle_flags;
        if ((uVar2 & 0x80) == 0) {
          uVar2 = idle_stepper_flags;
          if ((((uVar2 & 0x20) == 0) && (uVar2 = idle_stepper_flags, (uVar2 & 0x80) == 0)) ||
             ((cVar6 = idle_step_home_cnt, cVar6 == '\0' ||
              ((uVar2 = DAT_00fd92, (uVar2 & 0x8000) != 0 ||
               (bVar1 = sens_coolant, bVar1 <= idle_coolant_thr2)))))) {
            idle_step_state = 2;
            idle_diag_set_50();
          }
          else {
            idle_step_state = 1;
            idle_diag_set_70();
          }
        }
        else {
          uVar2 = fuel_cut_flags;
          if ((uVar2 & 0x4000) == 0) {
            bVar1 = vss_speed;
            if (((((idle_vss_thr_lo < bVar1) && (bVar1 = vss_nv_ratio, bVar1 < idle_vss_ratio_thr))
                 && (bVar1 = sens_map, idle_map_thr < bVar1)) &&
                (((cVar6 = idle_step_cnt_a, cVar6 == idle_step_cnt_target ||
                  (cVar6 = idle_step_cnt_b, cVar6 == idle_step_cnt_target)) ||
                 ((uVar2 = idle_stepper_flags, (uVar2 & 0x80) != 0 ||
                  (uVar2 = idle_stepper_flags, (uVar2 & 0x8000) != 0)))))) &&
               (uVar2 = DAT_00fd92, (uVar2 & 0x8000) == 0)) {
              idle_step_state = 4;
              idle_step_var22 = idle_var22_init;
              idle_diag_set_60();
            }
            else {
              idle_actuator_cmd();
            }
          }
          else {
            idle_actuator_cmd();
          }
        }
      }
      else {
        uVar2 = eng_throttle_flags;
        if ((uVar2 & 0x80) == 0) {
          uVar2 = idle_stepper_flags;
          if ((((uVar2 & 0x20) == 0) && (uVar2 = idle_stepper_flags, (uVar2 & 0x80) == 0)) ||
             ((cVar6 = idle_step_home_cnt, cVar6 == '\0' ||
              ((uVar2 = DAT_00fd92, (uVar2 & 0x8000) != 0 ||
               (bVar1 = sens_coolant, bVar1 <= idle_coolant_thr2)))))) {
            idle_step_state = 2;
            idle_diag_set_50();
          }
          else {
            idle_step_state = 1;
            idle_diag_set_70();
          }
        }
        else {
          uVar2 = fuel_cut_flags;
          if (((uVar2 & 0x4000) != 0) &&
             ((((immo_option_byte & 0x20) != 0 || (cVar6 = immo_is_passed(), cVar6 == '\0')) &&
              (bVar1 = sens_coolant, idle_coolant_thr2 < bVar1)))) {
            uVar2 = idle_stepper_flags;
            idle_stepper_flags = uVar2 | 0x20;
          }
          idle_actuator_cmd();
        }
      }
    }
    else {
      uVar2 = eng_throttle_flags;
      if ((uVar2 & 0x80) == 0) {
        uVar2 = idle_stepper_flags;
        if ((((((uVar2 & 0x100) == 0) && (uVar2 = fuel_cut_flags, (uVar2 & 0x2000) == 0)) ||
             (uVar2 = idle_stepper_flags, (uVar2 & 0x80) != 0)) &&
            ((bVar1 = sens_coolant, idle_coolant_thr2 < bVar1 &&
             (uVar2 = DAT_00fd8c, (uVar2 & 0x800) == 0)))) &&
           ((uVar2 = DAT_00fd92, (uVar2 & 0x8000) == 0 &&
            (((immo_option_byte & 0x20) != 0 || (cVar6 = immo_is_passed(), cVar6 == '\0')))))) {
          idle_step_state = 0;
          idle_diag_set_20();
        }
        else {
          uVar2 = idle_stepper_flags;
          if (((uVar2 & 0x20) == 0) || (uVar2 = DAT_00fd92, (uVar2 & 0x8000) != 0)) {
            idle_step_state = 2;
            idle_diag_set_50();
          }
          else {
            idle_step_state = 1;
            idle_diag_set_70();
          }
        }
      }
      else {
        idle_actuator_cmd();
      }
    }
  }
  else {
    uVar2 = idle_stepper_flags;
    idle_stepper_flags = uVar2 & 0xf7ff;
    idle_step_state = 0;
    idle_diag_set_20();
  }
  uVar4 = idle_stepper_flags;
  uVar3 = out_dash_src_flag;
  uVar2 = idle_stepper_flags;
  idle_stepper_flags = uVar2 & 0xdfff | ((uVar3 & 0x200) >> 9) << 0xd;
  uVar4 = idle_stepper_flags;
  uVar3 = immo_status_word;
  uVar2 = idle_stepper_flags;
  idle_stepper_flags = uVar2 & 0xbfff | ((uVar3 & 0x40) >> 6) << 0xe;
  return;
}



//////// caseD_4 @ 12cac8  size 42
// callers: 

char switchD_12c852::caseD_4(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  char cVar4;
  
  uVar1 = DAT_00fd50;
  if ((((uVar1 & 0x1000) == 0) || (uVar1 = DAT_00fd92, (uVar1 & 0x8000) != 0)) ||
     (cVar4 = idle_step_var22, cVar4 == '\0')) {
    idle_step_state = 3;
    cVar4 = idle_actuator_cmd();
  }
  uVar1 = DAT_00fd50;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = idle_stepper_flags;
    idle_stepper_flags = uVar1 & 0xffdf;
    uVar1 = idle_stepper_flags;
    idle_stepper_flags = uVar1 & 0x7fff;
  }
  uVar2 = idle_stepper_flags;
  uVar3 = out_dash_src_flag;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xdfff | ((uVar3 & 0x200) >> 9) << 0xd;
  uVar2 = idle_stepper_flags;
  uVar3 = immo_status_word;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xbfff | ((uVar3 & 0x40) >> 6) << 0xe;
  return cVar4;
}



//////// idle_actuator_cmd @ 12caf2  size 466
// callers: 12c854 12cac8 12c8c6 12c74c 12c93c 12c88e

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
  
  uVar3 = out_dash_src_flag;
  if ((uVar3 & 0x200) == 0) {
    uVar3 = immo_status_word;
    if ((uVar3 & 0x40) == 0) {
      idle_step_diag = 0x30;
    }
    else {
      uVar3 = out_dash_src_flag;
      if ((uVar3 & 0x80) == 0) {
        idle_step_diag = 0x40;
      }
      else {
        uVar3 = out_dash_src_flag;
        if ((uVar3 & 0x100) == 0) {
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
  uVar3 = idle_stepper_flags;
  if ((uVar3 & 0x400) == 0) {
    if ((ign_final_mode_opts & 0x20) == 0) {
      uVar7 = idle_air_cmd;
      idle_step_cmd = uVar7;
      uVar3 = out_dash_src_flag;
      if (((((((uVar3 & 0x80) == 0) || (uVar3 = out_dash_src_flag, (uVar3 & 0x100) == 0)) ||
            (bVar2 = sens_coolant, bVar2 <= idle_coolant_thr)) ||
           ((uVar3 = eng_throttle_flags, (uVar3 & 4) != 0 || (cVar1 = idle_up_e1f1, cVar1 != '\0')))
           ) || (((cVar1 = ign_idle_adv_sub, cVar1 != '\0' ||
                  ((uVar3 = fuel_start_flags, (uVar3 & 8) != 0 ||
                   (uVar3 = DAT_00fd92, (uVar3 & 0x8000) != 0)))) ||
                 (uVar3 = out_dash_src_flag, (uVar3 & 8) == 0)))) ||
         (((bVar2 = idle_step_cnt_b, idle_step_cnt_target <= bVar2 ||
           (bVar2 = idle_step_cnt_a, idle_step_cnt_target <= bVar2)) ||
          (((ac_option_bits & 4) != 0 && (uVar3 = DAT_00fd10, (uVar3 & 0x200) == 0)))))) {
        uVar3 = idle_stepper_flags;
        idle_stepper_flags = uVar3 & 0xffef;
        idle_step_delay = idle_step_delay_reload;
      }
      else {
        cVar1 = idle_step_delay;
        if (cVar1 == '\0') {
          uVar6 = idle_step_total;
          uVar6 = lib_add_u8_sat(uVar6,1);
          idle_step_total = uVar6;
          uVar3 = out_dash_src_flag;
          if ((uVar3 & 0x10) == 0) {
            cVar1 = idle_step_cnt_b;
            idle_step_cnt_b = cVar1 + '\x01';
            uVar3 = DAT_00fd50;
            DAT_00fd50 = uVar3 | 0x4000;
          }
          else {
            cVar1 = idle_step_cnt_a;
            idle_step_cnt_a = cVar1 + '\x01';
            uVar3 = DAT_00fd50;
            DAT_00fd50 = uVar3 | 0x8000;
          }
          uVar3 = idle_stepper_flags;
          idle_stepper_flags = uVar3 | 0x10;
          idle_step_delay = idle_step_delay_reload;
        }
        else {
          cVar1 = idle_step_delay;
          idle_step_delay = cVar1 + -1;
        }
      }
    }
    else {
      if ((DAT_10814f & 0x20) == 0) {
        if ((DAT_10814f & 0x10) == 0) {
          DAT_00fd96 = 4;
          uVar3 = out_dash_src_flag;
          out_dash_src_flag = uVar3 & 0xfffb;
        }
        else {
          sVar4 = DAT_00fd96;
          if (sVar4 == 4) {
            uVar3 = out_dash_src_flag;
            out_dash_src_flag = uVar3 & 0xfffb;
          }
          else {
            uVar3 = out_dash_src_flag;
            out_dash_src_flag = uVar3 | 4;
          }
          uVar3 = DAT_00fd96;
          bVar8 = (uVar3 & 0x10) != 0;
          uVar3 = DAT_00fd96;
          if ((uVar3 & 8) != 0) {
            bVar8 = !bVar8;
          }
          uVar3 = DAT_00fd96;
          if ((uVar3 & 4) != 0) {
            bVar8 = (bool)(bVar8 ^ 1);
          }
          uVar3 = DAT_00fd96;
          if ((uVar3 & 1) != 0) {
            bVar8 = (bool)(bVar8 ^ 1);
          }
          sVar4 = DAT_00fd96;
          DAT_00fd96 = sVar4 >> 1;
          if (bVar8) {
            uVar3 = DAT_00fd96;
            DAT_00fd96 = uVar3 | 0x80;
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
      if (((DAT_10814f & 0x80) != 0) && (uVar3 = out_dash_src_flag, (uVar3 & 1) == 0)) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x1000;
      }
      if (((DAT_10814f & 0x80) == 0) && (uVar3 = out_dash_src_flag, (uVar3 & 1) != 0)) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xefff;
      }
      if (((DAT_10814f & 0x40) != 0) && (uVar3 = out_dash_src_flag, (uVar3 & 2) == 0)) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x800;
      }
      if (((DAT_10814f & 0x40) == 0) && (uVar3 = out_dash_src_flag, (uVar3 & 2) != 0)) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xf7ff;
      }
      uVar7 = PSW;
      uVar3 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar7 = out_dash_src_flag;
      uVar5 = PSW;
      uVar3 = out_dash_src_flag;
      out_dash_src_flag = uVar3 & 0xfffe | (uVar5 & 0x40) >> 6;
      uVar7 = PSW;
      uVar3 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
      uVar7 = out_dash_src_flag;
      uVar5 = PSW;
      uVar3 = out_dash_src_flag;
      out_dash_src_flag = uVar3 & 0xfffd | ((uVar5 & 0x40) >> 6) << 1;
    }
  }
  else {
    uVar3 = idle_stepper_flags;
    idle_stepper_flags = uVar3 | 0x800;
    uVar7 = diag_act_value;
    idle_step_cmd = uVar7;
  }
  uVar7 = idle_step_cmd;
  idle_actuator_cmd = uVar7;
  return;
}



//////// idle_diag_set_50 @ 12ccc4  size 12
// callers: 12c854 12c93c

/* [high/b24] [high/sensors_idle_ac] sets stepper diag E2AC=0x50, FD2A bit9 */

void idle_diag_set_50(void)

{
  ushort uVar1;
  
  idle_step_diag = 0x50;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 | 0x1000;
  return;
}



//////// idle_diag_set_20 @ 12ccd0  size 26
// callers: 12c93c 12c88e

/* [high/b24] [high/sensors_idle_ac] diag E2AC=0x20, clears step counters, flags */

void idle_diag_set_20(void)

{
  ushort uVar1;
  
  idle_step_diag = 0x20;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xff7f;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 | 0x100;
  idle_step_cnt_a = 0;
  idle_step_cnt_b = 0;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 | 0x1000;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xffdf;
  return;
}



//////// idle_diag_set_60 @ 12ccea  size 26
// callers: 12c93c

/* [high/b24] [high/sensors_idle_ac] diag E2AC=0x60, clears step counters, flags */

void idle_diag_set_60(void)

{
  ushort uVar1;
  
  idle_step_diag = 0x60;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xff7f;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 | 0x100;
  idle_step_cnt_a = 0;
  idle_step_cnt_b = 0;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 | 0x1000;
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xffdf;
  return;
}



//////// idle_diag_set_70 @ 12cd04  size 10
// callers: 12c93c 12c88e

/* [high/b24] [high/sensors_idle_ac] sets stepper diag E2AC=0x70 */

void idle_diag_set_70(void)

{
  idle_step_diag = 0x70;
  return;
}



//////// idle_step_reset_common @ 12cd0e  size 12
// callers: 12c71c 12c74c

/* [high/b24] [high/sensors_idle_ac] clears FD2A bit1, loads E119 step delay from cal 0x9139 */

void idle_step_reset_common(void)

{
  ushort uVar1;
  
  uVar1 = idle_stepper_flags;
  idle_stepper_flags = uVar1 & 0xffef;
  idle_step_delay = idle_step_delay_reload;
  return;
}



//////// idle_wrap_12de1c_a @ 12cd1a  size 6
// callers: 12c3ca

/* [high/b24] [high/sensors_idle_ac] thin wrapper calling FUN_12DE1C */

void idle_wrap_12de1c_a(void)

{
  idle_pi_terms_reset();
  return;
}



//////// idle_wrap_12de1c_b @ 12cd20  size 6
// callers: 12c4ac

/* [high/b24] [high/sensors_idle_ac] thin wrapper calling FUN_12DE1C */

void idle_wrap_12de1c_b(void)

{
  idle_pi_terms_reset();
  return;
}



//////// idle_init_12de1c @ 12cd26  size 14
// callers: 12c516

/* [high/b24] [high/sensors_idle_ac] init: clears E398 and FD2C bits2/3, calls FUN_12DE1C */

void idle_init_12de1c(void)

{
  ushort uVar1;
  
  idle_air_offidle = 0;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xffdf;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xffbf;
  idle_pi_terms_reset();
  return;
}



//////// idle_reset_12de1c @ 12cd34  size 6
// callers: 12c5e8

/* [high/b24] [high/sensors_idle_ac] thin reset wrapper calling FUN_12DE1C */

void idle_reset_12de1c(void)

{
  idle_pi_terms_reset();
  return;
}



//////// idle_adapt_nv_save @ 12cd3a  size 64
// callers: 138c64

/* [med/b24] [med/sensors_idle_ac] writes learned idle-air adapt E7CE to EEPROM on event */

void idle_adapt_nv_save(short param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar2 = idle_adapt;
  nvm_reset_req_word = DAT_10b380;
  if (param_1 == 0) {
    uVar2 = 0;
  }
  else if (param_1 == 1) {
    uVar2 = idle_adapt_default;
  }
  else {
    uVar1 = nvm_reset_req_word;
    if (((uVar1 & 1) != 0) && (uVar1 = DAT_00fda4, (uVar1 & 1) == 0)) {
      uVar2 = idle_adapt_default;
    }
  }
  nv_write_u16_cs(0xe7ce,uVar2);
  return;
}



//////// idle_air_closed_loop @ 12cd7a  size 46
// callers: 12da94 12deae 12dd78 12de86 12dec4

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
  
  uVar12 = DAT_00fd4a;
  if ((uVar12 & 0x800) == 0) {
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
    uVar10 = crank_rpm_word;
    uVar6 = crank_rpm_word;
    if (uVar12 == uVar6 || uVar12 < uVar10) {
      uVar12 = DAT_00fd4a;
      if ((uVar12 & 0x800) != 0) {
        bVar9 = lib_interp1d_u8_equidistant(0xfed,0x5dac,cVar8);
        bVar3 = sens_map;
        bVar4 = sens_map;
        if (bVar9 != bVar4 && bVar3 <= bVar9) goto LAB_12ce3c;
      }
      uVar14 = idle_air_integrator;
      sVar11 = crank_rpm_word;
      sVar13 = idle_target_rpm;
      iVar1 = (uint)(ushort)(sVar11 - sVar13) * (uint)idle_cl_gain_dn;
      uVar14 = lib_sub_u16_floor0(uVar14,(ushort)iVar1 >> 9 | (short)((uint)iVar1 >> 0x10) << 7);
      idle_air_integrator = uVar14;
    }
    else {
      uVar14 = idle_air_integrator;
      sVar13 = crank_rpm_word;
      iVar1 = (uint)(uVar12 - sVar13) * (uint)idle_cl_gain_up;
      uVar14 = lib_add_u16_sat(uVar14,(ushort)iVar1 >> 9 | (short)((uint)iVar1 >> 0x10) << 7);
      idle_air_integrator = uVar14;
    }
LAB_12ce3c:
    uVar12 = DAT_00fd10;
    if (((uVar12 & 0x200) == 0) && ((ac_option_bits & 4) != 0)) {
      sVar13 = lib_interp1d_u8_equidistant(0xfe4,0x5dac,cVar8);
      uVar12 = sVar13 << 8;
    }
    else {
      uVar12 = 0;
    }
    uVar10 = out_dash_src_flag;
    if (((uVar10 & 0x100) == 0) &&
       ((uVar10 = out_dash_src_flag, (uVar10 & 0x800) == 0 ||
        (uVar10 = DAT_00fd4a, (uVar10 & 0x800) != 0)))) {
      uVar10 = idle_air_setpoint;
      sVar13 = uVar10 + idle_setpoint_offset + uVar12;
      cVar8 = CARRY2(uVar10,idle_setpoint_offset) + CARRY2(uVar10 + idle_setpoint_offset,uVar12);
      if ((bool)cVar8 == (sVar13 != -1) && sVar13 == -1 || cVar8 == '\0' && sVar13 != -1) {
        DAT_00e3d0 = sVar13;
      }
      else {
        DAT_00e3d0 = 0xffff;
      }
      uVar12 = out_dash_src_flag;
      if (((uVar12 & 0x800) == 0) || (uVar12 = DAT_00fd4a, (uVar12 & 0x800) == 0)) {
        if (((ac_option_bits & 4) == 0) || (uVar12 = DAT_00fd10, (uVar12 & 0x200) != 0)) {
          uVar14 = idle_air_setpoint;
          uVar12 = lib_add_u16_s16_sat(uVar14,DAT_10acb6);
          if (uVar12 <= idle_integ_marker) {
            uVar12 = idle_integ_marker;
          }
          idle_air_integ_hold = uVar12;
        }
        else {
          uVar14 = idle_air_integ_hold;
          uVar14 = lib_lerp_u16(uVar14,DAT_10acbe,(ushort)DAT_108fd8 << 4,sVar13,cVar8);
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
      uVar14 = lib_add_u16_sat(DAT_10acb4,(ushort)idle_baro_add_gain * (ushort)bVar3);
      uVar2 = sens_coolant;
      sVar13 = lib_interp1d_u8_equidistant(0xfdb,0x5dac,uVar2);
      uVar14 = lib_add_u16_sat(sVar13 << 8,uVar14);
      uVar14 = lib_add_u16_sat(uVar14,uVar12);
      DAT_00e3d0 = uVar14;
    }
    uVar12 = out_dash_src_flag;
    if ((uVar12 & 0x100) == 0) {
      uVar14 = idle_air_integrator;
      uVar5 = idle_air_integ_hold;
      uVar7 = DAT_00e3d0;
      uVar14 = lib_clamp_u16(uVar14,uVar5,uVar7);
      idle_air_integrator = uVar14;
      uVar12 = out_dash_src_flag;
      out_dash_src_flag = uVar12 & 0xffef;
      uVar12 = out_dash_src_flag;
      out_dash_src_flag = uVar12 & 0xfff7;
    }
    else {
      uVar12 = idle_air_integrator;
      uVar10 = idle_air_integ_hold;
      uVar6 = idle_air_integ_hold;
      if (uVar12 == uVar6 || uVar12 < uVar10) {
        sVar13 = idle_adapt;
        if (sVar13 == idle_adapt_clamp_lo) {
          uVar12 = out_dash_src_flag;
          out_dash_src_flag = uVar12 & 0xffef;
          uVar12 = out_dash_src_flag;
          out_dash_src_flag = uVar12 | 8;
        }
        else {
          uVar12 = out_dash_src_flag;
          out_dash_src_flag = uVar12 & 0xffef;
          uVar12 = out_dash_src_flag;
          out_dash_src_flag = uVar12 & 0xfff7;
        }
        uVar14 = idle_air_integ_hold;
        idle_air_integrator = uVar14;
      }
      else {
        uVar12 = idle_air_integrator;
        uVar10 = DAT_00e3d0;
        if (uVar12 < uVar10) {
          uVar12 = out_dash_src_flag;
          out_dash_src_flag = uVar12 & 0xffef;
          uVar12 = out_dash_src_flag;
          out_dash_src_flag = uVar12 & 0xfff7;
        }
        else {
          sVar13 = idle_adapt;
          if (sVar13 == idle_adapt_clamp_hi) {
            uVar12 = out_dash_src_flag;
            out_dash_src_flag = uVar12 | 8;
            uVar12 = out_dash_src_flag;
            out_dash_src_flag = uVar12 | 0x10;
          }
          else {
            uVar12 = out_dash_src_flag;
            out_dash_src_flag = uVar12 & 0xfff7;
            uVar12 = out_dash_src_flag;
            out_dash_src_flag = uVar12 & 0xffef;
          }
          uVar14 = DAT_00e3d0;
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
      cVar8 = idle_rpm_error;
      if ((short)(ushort)DAT_108fda < (short)cVar8) {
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
      cVar8 = idle_rpm_error;
      if ((short)(ushort)DAT_108fd9 < (short)cVar8) {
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
    uVar12 = out_dash_src_flag;
    if ((uVar12 & 0x80) != 0) {
      sVar11 = lib_interp1d_u8_equidistant(0xfe4,0x5dac,sVar13);
      uVar14 = idle_air_integrator;
      uVar14 = lib_add_u16_sat(uVar14,sVar11 << 8);
      idle_air_integrator = uVar14;
    }
    uVar12 = out_dash_src_flag;
    if (((uVar12 & 0x100) != 0) && (cVar8 = idle_dashpot_timer, cVar8 == '\0')) {
      uVar5 = crank_rpm_word;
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
        sVar13 = lib_interp1d_u8_equidistant(0x1005,0x5dac,sVar13);
        idle_air_setpoint = sVar13 << 8;
      }
      else {
        uVar14 = idle_air_ac_ref;
        idle_air_setpoint = uVar14;
      }
    }
    break;
  case 4:
    uVar12 = out_dash_src_flag;
    if ((uVar12 & 0x80) != 0) {
      idle_air_integrator = DAT_10acc0;
    }
    uVar12 = out_dash_src_flag;
    if (((uVar12 & 0x100) != 0) && (cVar8 = idle_dashpot_timer, cVar8 == '\0')) {
      uVar5 = crank_rpm_word;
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
      sVar13 = lib_interp1d_u8_equidistant(0x1005,0x5dac,sVar13);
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



//////// caseD_0 @ 12cda8  size 524
// callers: 

short switchD_12cda6::caseD_0(void)

{
  short sVar1;
  int iVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  char cVar10;
  byte bVar11;
  undefined2 uVar12;
  short sVar13;
  short sVar14;
  ushort uVar15;
  undefined4 uVar16;
  
  bVar4 = load_baro_inv;
  if (bVar4 < 0x80) {
    cVar10 = load_baro_inv;
    cVar10 = cVar10 << 1;
  }
  else {
    cVar10 = -1;
  }
  uVar15 = idle_target_rpm;
  uVar6 = crank_rpm_word;
  uVar7 = crank_rpm_word;
  if (uVar15 == uVar7 || uVar15 < uVar6) {
    uVar15 = DAT_00fd4a;
    if ((uVar15 & 0x800) != 0) {
      bVar11 = lib_interp1d_u8_equidistant(0xfed,0x5dac,cVar10);
      bVar4 = sens_map;
      bVar5 = sens_map;
      if (bVar11 != bVar5 && bVar4 <= bVar11) goto LAB_12ce3c;
    }
    uVar12 = idle_air_integrator;
    sVar1 = crank_rpm_word;
    sVar13 = idle_target_rpm;
    iVar2 = (uint)(ushort)(sVar1 - sVar13) * (uint)idle_cl_gain_dn;
    uVar12 = lib_sub_u16_floor0(uVar12,(ushort)iVar2 >> 9 | (short)((uint)iVar2 >> 0x10) << 7);
    idle_air_integrator = uVar12;
  }
  else {
    uVar12 = idle_air_integrator;
    sVar13 = crank_rpm_word;
    iVar2 = (uint)(uVar15 - sVar13) * (uint)idle_cl_gain_up;
    uVar12 = lib_add_u16_sat(uVar12,(ushort)iVar2 >> 9 | (short)((uint)iVar2 >> 0x10) << 7);
    idle_air_integrator = uVar12;
  }
LAB_12ce3c:
  uVar15 = DAT_00fd10;
  if (((uVar15 & 0x200) == 0) && ((ac_option_bits & 4) != 0)) {
    sVar13 = lib_interp1d_u8_equidistant(0xfe4,0x5dac,cVar10);
    uVar15 = sVar13 << 8;
  }
  else {
    uVar15 = 0;
  }
  uVar6 = out_dash_src_flag;
  if (((uVar6 & 0x100) == 0) &&
     ((uVar6 = out_dash_src_flag, (uVar6 & 0x800) == 0 || (uVar6 = DAT_00fd4a, (uVar6 & 0x800) != 0)
      ))) {
    uVar6 = idle_air_setpoint;
    sVar13 = uVar6 + idle_setpoint_offset + uVar15;
    sVar1 = (ushort)CARRY2(uVar6,idle_setpoint_offset) +
            (ushort)CARRY2(uVar6 + idle_setpoint_offset,uVar15);
    sVar14 = sVar1 - (ushort)(sVar13 != -1);
    if (sVar14 == 0 && sVar13 == -1 || sVar1 == 0 && sVar13 != -1) {
      DAT_00e3d0 = sVar13;
    }
    else {
      DAT_00e3d0 = 0xffff;
    }
    uVar15 = out_dash_src_flag;
    if (((uVar15 & 0x800) == 0) || (uVar15 = DAT_00fd4a, (uVar15 & 0x800) == 0)) {
      if (((ac_option_bits & 4) == 0) || (uVar15 = DAT_00fd10, (uVar15 & 0x200) != 0)) {
        uVar12 = idle_air_setpoint;
        uVar16 = lib_add_u16_s16_sat(uVar12,DAT_10acb6);
        sVar14 = (short)((uint)uVar16 >> 0x10);
        uVar15 = (ushort)uVar16;
        if (uVar15 <= idle_integ_marker) {
          uVar15 = idle_integ_marker;
        }
        idle_air_integ_hold = uVar15;
      }
      else {
        uVar12 = idle_air_integ_hold;
        uVar16 = lib_lerp_u16(uVar12,DAT_10acbe,(ushort)DAT_108fd8 << 4);
        sVar14 = (short)((uint)uVar16 >> 0x10);
        idle_air_integ_hold = (short)uVar16;
      }
    }
    else {
      uVar12 = idle_air_setpoint;
      idle_air_integ_hold = uVar12;
    }
  }
  else {
    idle_air_integ_hold = idle_integ_marker;
    bVar4 = load_baro_inv;
    uVar12 = lib_add_u16_sat(DAT_10acb4,(ushort)idle_baro_add_gain * (ushort)bVar4);
    uVar3 = sens_coolant;
    sVar13 = lib_interp1d_u8_equidistant(0xfdb,0x5dac,uVar3);
    uVar12 = lib_add_u16_sat(sVar13 << 8,uVar12);
    uVar16 = lib_add_u16_sat(uVar12,uVar15);
    sVar14 = (short)((uint)uVar16 >> 0x10);
    DAT_00e3d0 = (short)uVar16;
  }
  uVar15 = out_dash_src_flag;
  if ((uVar15 & 0x100) == 0) {
    uVar12 = idle_air_integrator;
    uVar8 = idle_air_integ_hold;
    uVar9 = DAT_00e3d0;
    uVar16 = lib_clamp_u16(uVar12,uVar8,uVar9);
    sVar14 = (short)((uint)uVar16 >> 0x10);
    idle_air_integrator = (short)uVar16;
    uVar15 = out_dash_src_flag;
    out_dash_src_flag = uVar15 & 0xffef;
    uVar15 = out_dash_src_flag;
    out_dash_src_flag = uVar15 & 0xfff7;
  }
  else {
    uVar15 = idle_air_integrator;
    uVar6 = idle_air_integ_hold;
    uVar7 = idle_air_integ_hold;
    if (uVar15 == uVar7 || uVar15 < uVar6) {
      sVar14 = idle_adapt;
      if (sVar14 == idle_adapt_clamp_lo) {
        uVar15 = out_dash_src_flag;
        out_dash_src_flag = uVar15 & 0xffef;
        uVar15 = out_dash_src_flag;
        out_dash_src_flag = uVar15 | 8;
      }
      else {
        uVar15 = out_dash_src_flag;
        out_dash_src_flag = uVar15 & 0xffef;
        uVar15 = out_dash_src_flag;
        out_dash_src_flag = uVar15 & 0xfff7;
      }
      uVar12 = idle_air_integ_hold;
      idle_air_integrator = uVar12;
    }
    else {
      uVar15 = idle_air_integrator;
      uVar6 = DAT_00e3d0;
      if (uVar15 < uVar6) {
        uVar15 = out_dash_src_flag;
        out_dash_src_flag = uVar15 & 0xffef;
        uVar15 = out_dash_src_flag;
        out_dash_src_flag = uVar15 & 0xfff7;
      }
      else {
        sVar14 = idle_adapt;
        if (sVar14 == idle_adapt_clamp_hi) {
          uVar15 = out_dash_src_flag;
          out_dash_src_flag = uVar15 | 8;
          uVar15 = out_dash_src_flag;
          out_dash_src_flag = uVar15 | 0x10;
        }
        else {
          uVar15 = out_dash_src_flag;
          out_dash_src_flag = uVar15 & 0xfff7;
          uVar15 = out_dash_src_flag;
          out_dash_src_flag = uVar15 & 0xffef;
        }
        uVar12 = DAT_00e3d0;
        idle_air_integrator = uVar12;
      }
    }
  }
  return sVar14;
}



//////// caseD_1 @ 12cfb4  size 18
// callers: 

void switchD_12cda6::caseD_1(void)

{
  undefined2 uVar1;
  
  uVar1 = idle_air_setpoint;
  uVar1 = lib_add_u16_sat(uVar1);
  idle_air_integrator = uVar1;
  return;
}



//////// caseD_2 @ 12cfc6  size 104
// callers: 

void switchD_12cda6::caseD_2(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = DAT_00fd10;
  if ((uVar2 & 0x200) == 0) {
    cVar1 = idle_rpm_error;
    if ((short)(ushort)DAT_108fda < (short)cVar1) {
      uVar4 = idle_air_setpoint;
      uVar3 = lib_add_u16_sat(uVar4);
      uVar2 = idle_air_integrator;
      if (uVar2 <= uVar3) {
        uVar4 = idle_air_setpoint;
        uVar4 = lib_add_u16_sat(uVar4);
        idle_air_integrator = uVar4;
      }
    }
  }
  else {
    cVar1 = idle_rpm_error;
    if ((short)(ushort)DAT_108fd9 < (short)cVar1) {
      uVar4 = idle_air_setpoint;
      uVar3 = lib_add_u16_sat(uVar4);
      uVar2 = idle_air_integrator;
      if (uVar2 <= uVar3) {
        uVar4 = idle_air_setpoint;
        uVar4 = lib_add_u16_sat(uVar4);
        idle_air_integrator = uVar4;
      }
    }
  }
  return;
}



//////// caseD_3 @ 12d02e  size 190
// callers: 

byte switchD_12cda6::caseD_3(void)

{
  char cVar1;
  undefined2 uVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  byte extraout_RL5;
  byte extraout_RL5_00;
  byte extraout_RL5_01;
  byte bVar7;
  
  bVar7 = load_baro_inv;
  if (bVar7 < 0x80) {
    sVar6 = (bVar7 & 0x7f) << 1;
  }
  else {
    sVar6 = 0xff;
  }
  uVar5 = out_dash_src_flag;
  if ((uVar5 & 0x80) != 0) {
    sVar3 = lib_interp1d_u8_equidistant(0xfe4,0x5dac,sVar6);
    uVar4 = idle_air_integrator;
    uVar4 = lib_add_u16_sat(uVar4,sVar3 << 8);
    idle_air_integrator = uVar4;
  }
  uVar5 = out_dash_src_flag;
  if (((uVar5 & 0x100) != 0) && (cVar1 = idle_dashpot_timer, cVar1 == '\0')) {
    uVar2 = crank_rpm_word;
    uVar4 = idle_target_rpm;
    uVar5 = lib_absdiff_u16(uVar2,uVar4);
    if ((uVar5 < idle_rpm_deadband) || (sVar3 = idle_air_integrator, sVar3 == idle_integ_marker)) {
      uVar4 = idle_air_integrator;
      idle_air_setpoint = uVar4;
      return extraout_RL5;
    }
  }
  idle_ac_flag_clear();
  uVar5 = immo_status_word;
  bVar7 = extraout_RL5_00;
  if ((uVar5 & 0x40) == 0) {
    cVar1 = idle_flag_e051;
    if ((cVar1 == '\0') || (bVar7 = fuel_options & 0x20, bVar7 != 0)) {
      idle_air_setpoint = idle_ac_setpoint;
    }
    else {
      uVar4 = idle_air_ac_ref;
      idle_air_setpoint = uVar4;
    }
  }
  else {
    cVar1 = idle_flag_e051;
    if (cVar1 == '\0') {
      sVar6 = lib_interp1d_u8_equidistant(0x1005,0x5dac,sVar6);
      idle_air_setpoint = sVar6 << 8;
      bVar7 = extraout_RL5_01;
    }
    else {
      uVar4 = idle_air_ac_ref;
      idle_air_setpoint = uVar4;
    }
  }
  return bVar7;
}



//////// caseD_4 @ 12d0ec  size 74
// callers: 

void switchD_12cda6::caseD_4(void)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar5 = out_dash_src_flag;
  if ((uVar5 & 0x80) != 0) {
    idle_air_integrator = DAT_10acc0;
  }
  uVar5 = out_dash_src_flag;
  if (((uVar5 & 0x100) != 0) && (cVar1 = idle_dashpot_timer, cVar1 == '\0')) {
    uVar4 = crank_rpm_word;
    uVar3 = idle_target_rpm;
    uVar5 = lib_absdiff_u16(uVar4,uVar3);
    if ((uVar5 < idle_rpm_deadband) || (sVar2 = idle_air_integrator, sVar2 == idle_integ_marker)) {
      uVar3 = idle_air_integrator;
      idle_air_setpoint = uVar3;
      return;
    }
  }
  idle_ac_flag_clear();
  idle_air_setpoint = idle_setpoint_base;
  return;
}



//////// caseD_5 @ 12d136  size 88
// callers: 

void switchD_12cda6::caseD_5(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  undefined2 uVar4;
  
  cVar1 = idle_flag_e051;
  if (cVar1 == '\0') {
    bVar2 = load_baro_inv;
    if (bVar2 < 0x80) {
      sVar3 = (bVar2 & 0x7f) << 1;
    }
    else {
      sVar3 = 0xff;
    }
    sVar3 = lib_interp1d_u8_equidistant(0x1005,0x5dac,sVar3);
    idle_air_setpoint = sVar3 << 8;
  }
  else {
    uVar4 = idle_air_ac_ref;
    idle_air_setpoint = uVar4;
  }
  uVar4 = idle_air_setpoint;
  uVar4 = lib_add_u16_sat(uVar4);
  idle_air_integrator = uVar4;
  return;
}



//////// idle_air_feedforward @ 12d18e  size 558
// callers: 12da94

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
  lib_axis_search_u8_x(0x5db9,uVar3);
  uVar8 = DAT_00fd1e;
  if ((uVar8 & 0x20) == 0) {
    uVar3 = idle_target;
    uVar4 = idle_target_base;
    sVar6 = lib_sub_u8_floor0(uVar3,uVar4);
    uVar7 = lib_mul_u16_q8_sat16(sVar6 << 8,(ushort)idle_ff_tgt_gain << 2);
    sVar6 = lib_interp1d_u8(0xf42);
    uVar7 = lib_add_u16_sat(sVar6 << 8,uVar7);
    uVar11 = 0xf75;
    local_c = 0xf7e;
  }
  else {
    uVar3 = idle_target;
    uVar4 = idle_target_base;
    sVar6 = lib_sub_u8_floor0(uVar3,uVar4);
    uVar7 = lib_mul_u16_q8_sat16(sVar6 << 8,(ushort)idle_ff_tgt_gain_alt << 2);
    sVar6 = lib_interp1d_u8(0xf4d);
    uVar7 = lib_add_u16_sat(sVar6 << 8,uVar7);
    uVar11 = 0xf87;
    local_c = 0xf90;
  }
  uVar3 = sens_iat;
  uVar8 = lib_interp1d_u8_equidistant(0xf63,0x5dac,uVar3);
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
    uVar3 = lib_interp1d_u8_equidistant(0xf6c,0x5dac,uVar3);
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
      uVar4 = lib_interp1d_u8_equidistant(local_c,0x5dac,uVar4);
      idle_ac_air_add = uVar4;
      cVar1 = idle_ac_air_cnt;
      idle_ac_air_cnt = cVar1 + -1;
      idle_ac_air_cnt2 = idle_ac_air_reload;
    }
    uVar4 = ac_torque;
    uVar5 = lib_interp1d_u8_equidistant(uVar11,0x5dac,uVar4);
    uVar4 = idle_ac_air_add;
    uVar8 = lib_add_u8_sat(uVar5,uVar4);
    uVar10 = lib_interp1d_u8_equidistant(0xf99,0x5dac,uVar3);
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
  lib_axis_search_u8_x(0x5db9,uVar3);
  uVar8 = lib_interp1d_u8(0xf58);
  bVar2 = load_baro_inv;
  sVar6 = ((uVar8 & 0xff) * (ushort)bVar2 >> 5) + 0x100;
  uVar7 = idle_air_ff;
  uVar7 = lib_mul_u16_q8_sat16(uVar7,sVar6,sVar6);
  idle_air_ff = uVar7;
  return;
}



//////// idle_air_dashpot @ 12d3bc  size 216
// callers: 12deae 12dd78 12de86 12dec4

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
     ((uVar4 = DAT_00fd8c, (uVar4 & 0x1000) != 0 &&
      (uVar4 = diag_fault_flags, (uVar4 & 0x1000) != 0)))) {
    uVar6 = idle_target_rpm;
    uVar1 = crank_rpm_word;
    uVar4 = lib_absdiff_u16(uVar6,uVar1);
    if (uVar4 < 0x100) {
      uVar6 = idle_target_rpm;
      uVar1 = crank_rpm_word;
      bVar3 = lib_absdiff_u16(uVar6,uVar1);
    }
    else {
      bVar3 = 0xff;
    }
    if (idle_dashpot_rpm_thr < bVar3) {
      uVar2 = crank_rpm_word;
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
      uVar1 = crank_rpm_word;
      uVar6 = lib_sub_u16_to_s16_sat(uVar6,uVar1);
      sVar5 = lib_add_s16_sat(uVar6,uVar4);
      sVar5 = lib_mul_s16_u16_sat(sVar5 >> 2,uVar8);
      idle_air_dashpot = sVar5 >> 1;
      goto LAB_12d476;
    }
  }
  idle_air_dashpot = 0;
LAB_12d476:
  uVar6 = idle_air_dashpot;
  uVar6 = lib_clamp_s16(uVar6,idle_dashpot_clamp_lo,idle_dashpot_clamp_hi);
  idle_air_dashpot = uVar6;
  return;
}



//////// idle_air_start @ 12d494  size 146
// callers: 12dd78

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
  if ((uVar6 & 8) == 0) {
    uVar5 = lib_interp1d_u8_equidistant(0xfab,0x5dad,uVar3);
    uVar6 = load_map_ref;
    uVar6 = lib_interp1d_u8_equidistant(0xfcd,0x5dac,uVar6 >> 8);
    sVar7 = (uVar5 & 0xff) * (uVar6 & 0xff);
  }
  else {
    sVar7 = lib_interp1d_u8_equidistant(0xfbc,0x5dad,uVar3);
    sVar7 = sVar7 << 8;
  }
  uVar3 = sens_coolant;
  bVar4 = lib_interp1d_u8_equidistant(0xfa2,0x5dac,uVar3);
  uVar8 = lib_mul_u16_q8_sat16((ushort)bVar4 << 1,sVar7);
  idle_air_start = uVar8;
  return;
}



//////// idle_air_offidle @ 12d526  size 512
// callers: 139484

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
  
  uVar9 = sys_mode_fd1e;
  if ((uVar9 & 1) == 0) {
    idle_air_offidle = 0;
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 & 0xffdf;
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 & 0xffbf;
    return;
  }
  bVar7 = sens_tps_rel;
  if (idle_offidle_tps_thr < bVar7) {
    uVar3 = idle_target_rpm32;
    bVar5 = lib_add_u8_sat(uVar3,idle_offidle_rpm_off1);
    bVar7 = eng_speed_rpm32;
    if ((((bVar5 < bVar7) && (bVar7 = vss_nv_ratio, idle_offidle_vss_ratio_thr < bVar7)) &&
        (bVar7 = vss_speed, idle_offidle_vss_thr < bVar7)) &&
       (((cfg_opt_013b & 8) == 0 || ((fuel_options & 0x40) == 0)))) {
      uVar6 = idle_rpm_over_target_x2();
      idle_offidle_idx = uVar6;
      uVar3 = sens_coolant;
      lib_axis_search_u8_x(0x5db9,uVar3);
      bVar7 = lib_interp1d_u8(0x1029);
      uVar9 = load_map_ref;
      uVar11 = lib_interp1d_u8_equidistant(0x1034,0x5dac,uVar9 >> 8);
      uVar9 = lib_interp1d_u8_equidistant(0x1018,0x5dad,uVar6,(short)((uint)uVar11 >> 0x10));
      iVar1 = (uint)((ushort)uVar11 & 0xff) * (uint)((uVar9 & 0xff) * (ushort)bVar7);
      uVar9 = (ushort)iVar1 >> 8 | (short)((uint)iVar1 >> 0x10) << 8;
      idle_air_offidle_tgt = uVar9;
      if (uVar9 == 0) {
        idle_air_offidle = 0;
        uVar9 = out_dash_src_flag;
        out_dash_src_flag = uVar9 & 0xffdf;
        uVar9 = out_dash_src_flag;
        out_dash_src_flag = uVar9 & 0xffbf;
      }
      else {
        uVar9 = out_dash_src_flag;
        if ((uVar9 & 0x20) == 0) {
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
        uVar9 = out_dash_src_flag;
        out_dash_src_flag = uVar9 | 0x20;
        uVar9 = out_dash_src_flag;
        out_dash_src_flag = uVar9 & 0xffbf;
      }
    }
  }
  uVar9 = eng_throttle_flags;
  if ((uVar9 & 0x20) == 0) {
    uVar3 = idle_target_rpm32;
    bVar8 = lib_add_u8_sat(uVar3,idle_offidle_rpm_off2);
    bVar7 = eng_speed_rpm32;
    bVar5 = eng_speed_rpm32;
    if (bVar8 == bVar5 || bVar8 < bVar7) goto LAB_12d6d6;
  }
  uVar9 = out_dash_src_flag;
  if ((uVar9 & 0x40) == 0) {
    uVar9 = out_dash_src_flag;
    out_dash_src_flag = uVar9 & 0xffdf;
    sVar4 = idle_air_offidle_tgt;
    if (sVar4 == 0) {
      idle_air_offidle = 0;
    }
    else {
      uVar9 = out_dash_src_flag;
      out_dash_src_flag = uVar9 | 0x40;
      DAT_00e136 = idle_offidle_decay_init;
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
LAB_12d6d6:
  uVar9 = out_dash_src_flag;
  if ((uVar9 & 0x40) != 0) {
    cVar2 = DAT_00e136;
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
      cVar2 = DAT_00e136;
      DAT_00e136 = cVar2 + -1;
    }
  }
  return;
}



//////// idle_air_ac_ramp @ 12d726  size 346
// callers: 139578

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
  
  uVar7 = out_dash_src_flag;
  if ((((uVar7 & 0x80) != 0) && (uVar7 = out_dash_src_flag, (uVar7 & 0x100) != 0)) &&
     (cVar1 = idle_dashpot_timer, cVar1 == '\0')) {
    uVar3 = crank_rpm_word;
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
    sVar5 = lib_interp1d_u8_equidistant(0x1005,0x5dac,sVar5);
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
    if (((uVar7 & 0x40) == 0) && (uVar7 = out_dash_src_flag, (uVar7 & 0x200) == 0)) {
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



//////// idle_adaptation @ 12d880  size 296
// callers: 1395d6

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
  
  uVar4 = out_dash_src_flag;
  if (((((uVar4 & 0x80) != 0) && (uVar4 = out_dash_src_flag, (uVar4 & 0x100) != 0)) &&
      (bVar1 = sens_coolant, idle_adapt_coolant_thr < bVar1)) &&
     ((cVar2 = idle_hold_cnt, cVar2 == '\0' && (cVar2 = idle_dashpot_timer, cVar2 == '\0')))) {
    uVar5 = idle_target_rpm;
    uVar3 = crank_rpm_word;
    uVar4 = lib_absdiff_u16(uVar5,uVar3);
    if ((((((uVar4 < idle_rpm_deadband) || (sVar6 = idle_air_integrator, sVar6 == idle_integ_marker)
           ) && (((sVar6 = idle_air_ff, sVar6 != 0 &&
                  (uVar4 = idle_stepper_flags, (uVar4 & 0x10) == 0)) &&
                 (cVar2 = idle_up_e1f1, cVar2 == '\0')))) &&
         (((cVar2 = ign_idle_adv_sub, cVar2 == '\0' && (uVar4 = DAT_00fd14, (uVar4 & 0x1000) != 0))
          && (uVar4 = eng_throttle_flags, (uVar4 & 4) == 0)))) &&
        (((uVar4 = fuel_start_flags, (uVar4 & 8) == 0 && (uVar4 = DAT_00fd8c, (uVar4 & 2) == 0)) &&
         ((uVar4 = DAT_00fd8c, (uVar4 & 0x800) == 0 &&
          ((uVar4 = DAT_00fd8c, (uVar4 & 0x400) == 0 && (uVar4 = DAT_00fd8c, (uVar4 & 0x2000) == 0))
          )))))) && ((uVar4 = DAT_00fd10, (uVar4 & 0x200) != 0 || ((ac_option_bits & 4) == 0)))) {
      uVar4 = DAT_00fd1e;
      if ((uVar4 & 0x20) == 0) {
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
      uVar3 = DAT_00e3d0;
      uVar5 = lib_clamp_u16(uVar7,uVar5,uVar3);
      idle_air_integrator = uVar5;
    }
  }
  return;
}



//////// idle_air_stall_reset @ 12d9a8  size 80
// callers: 12da94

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
  sVar4 = lib_interp1d_u8_equidistant(0xfdb,0x5dac,uVar2);
  uVar5 = lib_add_u16_sat(sVar4 << 8,uVar1 * bVar3);
  idle_air_integrator = uVar5;
  uVar2 = sens_coolant;
  sVar4 = lib_interp1d_u8_equidistant(0xffc,0x5dac,uVar2);
  uVar5 = lib_add_u16_sat(sVar4 << 8,uVar1 * bVar3);
  idle_air_setpoint = uVar5;
  return;
}



//////// idle_air_start_clear @ 12d9f8  size 6
// callers: 12da94

/* [high/b24] [high/sensors_idle_ac] clears start-air term E396=0 */

void idle_air_start_clear(void)

{
  idle_air_start = 0;
  return;
}



//////// idle_ac_flag_clear @ 12d9fe  size 10
// callers: 12da94 12d0ec 12d02e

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



//////// idle_in_band_query @ 12da08  size 46
// callers: 12da94

/* [high/b24] [high/sensors_idle_ac] returns 1 if idle active and rpm within deadband */

undefined2 idle_in_band_query(void)

{
  char cVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar5 = out_dash_src_flag;
  if ((uVar5 & 0x100) != 0) {
    cVar1 = idle_dashpot_timer;
    if (cVar1 == '\0') {
      uVar4 = crank_rpm_word;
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



//////// idle_pi_terms_reset @ 12da36  size 34
// callers: 12cd26 12cd20 12cd1a 12cd34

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
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xffef;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xfff7;
  idle_flag_e051 = 0;
  idle_air_ac_ref = 0;
  return;
}



//////// idle_rpm_over_target_x2 @ 12da58  size 32
// callers: 12d526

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



//////// idle_disable @ 12da78  size 14
// callers: 12c74c 12c3ca

/* [high/b25] idle off: idle_pi_disable, idle_state=0, idle_air_default_calc */

void idle_disable(void)

{
  idle_pi_disable();
  idle_state = 0;
  idle_air_default_calc();
  return;
}



//////// idle_disable_2 @ 12da86  size 14
// callers: 12c516

/* [high/b25] duplicate of idle_disable, second entry (caller 0x12C90C) */

void idle_disable_2(void)

{
  idle_pi_disable();
  idle_state = 0;
  idle_air_default_calc();
  return;
}



//////// idle_control @ 12da94  size 522
// callers: 1393f4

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
      uVar3 = out_dash_src_flag;
      out_dash_src_flag = uVar3 & 0xfdff;
      idle_dashpot_timer = idle_dashpot_t_start;
      uVar3 = immo_status_word;
      immo_status_word = uVar3 | 0x40;
      uVar3 = out_dash_src_flag;
      out_dash_src_flag = uVar3 | 0x800;
      idle_hold_cnt = idle_hold_e024_init;
      idle_hold_timer = idle_hold_e048_init;
      idle_cl_air_pos = 0xff;
      idle_state = 1;
      DAT_00e3da = 0;
      idle_air_stall_reset();
      idle_clear_decel_airboost();
      idle_air_start_clear();
      idle_air_command();
    }
    else {
      idle_air_default_calc();
    }
    goto LAB_12dc88;
  }
  if (sVar4 != 1) {
    if (sVar4 == 2) {
      idle_ac_flag_clear();
      uVar3 = eng_throttle_flags;
      if (((uVar3 & 0x80) == 0) || (uVar3 = fuel_cut_flags, (uVar3 & 0x4000) == 0)) {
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
        uVar3 = DAT_00fd92;
        if (((uVar3 & 0x8000) == 0) &&
           ((uVar3 = eng_throttle_flags, (uVar3 & 0x20) != 0 ||
            ((uVar3 = DAT_00fd8c, (uVar3 & 0x1000) != 0 &&
             (uVar3 = diag_fault_flags, (uVar3 & 0x1000) != 0)))))) {
          uVar1 = idle_target_rpm32;
          bVar5 = lib_add_u8_sat(uVar1,uVar8);
          bVar2 = eng_speed_rpm32;
          if (((bVar2 <= bVar5) || (uVar3 = DAT_00fd1e, (uVar3 & 0x4000) != 0)) &&
             ((uVar3 = fuel_cut_flags, (uVar3 & 8) == 0 &&
              (uVar3 = DAT_00fd1e, (uVar3 & 0x8000) == 0)))) {
            idle_dashpot_timer = uVar9;
            idle_cl_air_pos = 0xff;
            idle_air_start_clear();
            uVar3 = immo_status_word;
            immo_status_word = uVar3 | 0x40;
            uVar3 = out_dash_src_flag;
            out_dash_src_flag = uVar3 | 0x800;
            idle_state = 1;
            DAT_00e3da = 0;
            uVar3 = DAT_00fd10;
            if ((((uVar3 & 0x200) == 0) || (uVar3 = DAT_00fd10, (uVar3 & 0x400) != 0)) &&
               ((ac_option_bits & 4) != 0)) {
              idle_air_closed_loop(5);
            }
            idle_cl_enter_outputs();
            goto LAB_12dc88;
          }
        }
        idle_offidle_outputs();
      }
      else {
        uVar3 = out_dash_src_flag;
        out_dash_src_flag = uVar3 | 0x200;
        uVar3 = immo_status_word;
        immo_status_word = uVar3 & 0xffbf;
        uVar3 = out_dash_src_flag;
        out_dash_src_flag = uVar3 & 0xfeff;
        uVar3 = out_dash_src_flag;
        out_dash_src_flag = uVar3 & 0xff7f;
        idle_state = 0;
        idle_air_default_calc();
      }
    }
    goto LAB_12dc88;
  }
  uVar3 = eng_throttle_flags;
  if (((uVar3 & 0x80) != 0) && (uVar3 = fuel_cut_flags, (uVar3 & 0x4000) != 0)) {
    uVar3 = out_dash_src_flag;
    out_dash_src_flag = uVar3 | 0x200;
    uVar3 = immo_status_word;
    immo_status_word = uVar3 & 0xffbf;
    uVar3 = out_dash_src_flag;
    out_dash_src_flag = uVar3 & 0xfeff;
    uVar3 = out_dash_src_flag;
    out_dash_src_flag = uVar3 & 0xff7f;
    uVar3 = out_dash_src_flag;
    out_dash_src_flag = uVar3 & 0xf7ff;
    idle_state = 0;
    idle_air_default_calc();
    idle_ac_flag_clear();
    goto LAB_12dc88;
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
  uVar3 = DAT_00fd92;
  if (((uVar3 & 0x8000) == 0) &&
     (((uVar3 = eng_throttle_flags, (uVar3 & 0x20) != 0 ||
       ((uVar3 = DAT_00fd8c, (uVar3 & 0x1000) != 0 &&
        (uVar3 = diag_fault_flags, (uVar3 & 0x1000) != 0)))) &&
      (uVar3 = fuel_cut_flags, (uVar3 & 8) == 0)))) {
    uVar9 = idle_target_rpm32;
    bVar5 = lib_add_u8_sat(uVar9,uVar8);
    bVar2 = eng_speed_rpm32;
    if (bVar5 < bVar2) {
      uVar8 = idle_target_rpm32;
      bVar7 = lib_add_u8_sat(uVar8,idle_cl_offidle_band2);
      bVar2 = eng_speed_rpm32;
      bVar5 = eng_speed_rpm32;
      if (((bVar7 == bVar5 || bVar7 < bVar2) || (cVar6 = idle_hold_timer, cVar6 == '\0')) &&
         (uVar3 = DAT_00fd1e, (uVar3 & 0x4000) == 0)) goto LAB_12dbb2;
    }
    uVar3 = DAT_00fd1e;
    if ((uVar3 & 0x8000) == 0) {
      idle_closed_loop_state();
      goto LAB_12dc88;
    }
  }
LAB_12dbb2:
  uVar3 = immo_status_word;
  immo_status_word = uVar3 & 0xffbf;
  uVar3 = out_dash_src_flag;
  out_dash_src_flag = uVar3 & 0xfeff;
  uVar3 = out_dash_src_flag;
  out_dash_src_flag = uVar3 & 0xff7f;
  uVar3 = out_dash_src_flag;
  out_dash_src_flag = uVar3 & 0xf7ff;
  idle_state = 2;
  idle_offidle_outputs();
LAB_12dc88:
  uVar3 = idle_air_cmd;
  if (uVar3 < idle_cmd_min_thr) {
    uVar3 = out_dash_src_flag;
    out_dash_src_flag = uVar3 | 0x400;
  }
  else {
    uVar3 = out_dash_src_flag;
    out_dash_src_flag = uVar3 & 0xfbff;
  }
  return;
}



//////// idle_fast_governor @ 12dc9e  size 94
// callers: 1394ba

/* [med/b25] fast proportional correction to idle air pos E121 from signed rpm error E16C (deadband
   0x126F, gain 0x1270) */

void idle_fast_governor(void)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  
  cVar1 = idle_rpm_error;
  if (cVar1 < '\0') {
    cVar1 = idle_rpm_error;
    cVar1 = -cVar1;
  }
  else {
    cVar1 = idle_rpm_error;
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



//////// idle_air_default_calc @ 12dcfc  size 88
// callers: 12da94 12da78 12da86 12c8c6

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
  lib_axis_search_u8_x(0x5dcf,uVar1);
  uVar3 = lib_interp1d_u8((short)&idle_air_init_ect_curve);
  uVar4 = lib_interp1d_u8_equidistant((short)&idle_air_init_load_curve,0x5dac,uVar2);
  uVar5 = lib_mul_u16_q8_sat16((uVar3 & 0xff) * (uVar4 & 0xff),0x800);
  idle_air_cmd = uVar5;
  return;
}



//////// idle_pi_disable @ 12dd54  size 36
// callers: 12da78 12da86

/* [high/b25] disable idle PI loop, clear FD2C.4/.5/.6/.8 FD6E.6 and E3A4/E047/E048/E121/E024/E3A6
    */

void idle_pi_disable(void)

{
  ushort uVar1;
  
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 | 0x200;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xff7f;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xfeff;
  uVar1 = immo_status_word;
  immo_status_word = uVar1 & 0xffbf;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xf7ff;
  idle_air_cmd = 0;
  idle_dashpot_timer = 0;
  idle_hold_timer = 0;
  idle_cl_air_pos = 0;
  idle_hold_cnt = 0;
  DAT_00e3d6 = 0;
  return;
}



//////// idle_offidle_outputs @ 12dd78  size 26
// callers: 12da94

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



//////// idle_closed_loop_state @ 12dd92  size 244
// callers: 12da94

/* [med/b25] closed-loop sub-state machine E3AA, gates off-idle vs closed-loop by E121 vs cal
   0x1253/0x1254 */

void idle_closed_loop_state(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  
  sVar4 = DAT_00e3da;
  if (sVar4 != 0) {
    if (sVar4 != 1) {
      if (sVar4 == 2) {
        bVar2 = idle_cl_air_pos;
        if ((idle_cl_exit_thr < bVar2) &&
           ((uVar5 = DAT_00fd10, (uVar5 & 0x200) != 0 || ((ac_option_bits & 4) == 0)))) {
          uVar5 = out_dash_src_flag;
          out_dash_src_flag = uVar5 & 0xff7f;
          uVar5 = out_dash_src_flag;
          out_dash_src_flag = uVar5 | 0x800;
          DAT_00e3da = 0;
          idle_cl_enter_outputs();
          return;
        }
        uVar5 = DAT_00fd4a;
        if ((((uVar5 & 0x800) == 0) && (uVar5 = DAT_00fd8c, (uVar5 & 0x80) == 0)) &&
           ((uVar5 = DAT_00fd8c, (uVar5 & 0x1000) == 0 ||
            (uVar5 = diag_fault_flags, (uVar5 & 0x1000) == 0)))) {
          uVar5 = out_dash_src_flag;
          out_dash_src_flag = uVar5 | 0x100;
          DAT_00e3da = 1;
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
      uVar5 = out_dash_src_flag;
      out_dash_src_flag = uVar5 & 0xff7f;
      uVar5 = out_dash_src_flag;
      out_dash_src_flag = uVar5 & 0xfeff;
      uVar5 = out_dash_src_flag;
      out_dash_src_flag = uVar5 | 0x800;
      DAT_00e3da = 0;
      idle_cl_enter_outputs();
      return;
    }
    uVar5 = DAT_00fd4a;
    if ((((uVar5 & 0x800) == 0) && (uVar5 = DAT_00fd8c, (uVar5 & 0x80) == 0)) &&
       ((uVar5 = DAT_00fd8c, (uVar5 & 0x1000) == 0 ||
        (uVar5 = diag_fault_flags, (uVar5 & 0x1000) == 0)))) {
      idle_cl_outputs_b();
      return;
    }
    uVar5 = out_dash_src_flag;
    out_dash_src_flag = uVar5 & 0xfeff;
    DAT_00e3da = 2;
    idle_cl_outputs_a();
    return;
  }
  bVar2 = idle_cl_air_pos;
  if (idle_cl_enter_thr <= bVar2) {
LAB_12ddee:
    idle_cl_enter_outputs();
    return;
  }
  cVar1 = idle_dashpot_timer;
  if (cVar1 != '\0') {
    bVar3 = eng_speed_rpm32;
    bVar2 = idle_target_rpm32;
    if (bVar2 <= bVar3) goto LAB_12ddee;
  }
  uVar5 = out_dash_src_flag;
  out_dash_src_flag = uVar5 | 0x80;
  uVar5 = DAT_00fd4a;
  if ((((uVar5 & 0x800) == 0) && (uVar5 = DAT_00fd8c, (uVar5 & 0x80) == 0)) &&
     ((uVar5 = DAT_00fd8c, (uVar5 & 0x1000) == 0 ||
      (uVar5 = diag_fault_flags, (uVar5 & 0x1000) == 0)))) {
    uVar5 = out_dash_src_flag;
    out_dash_src_flag = uVar5 & 0xf7ff;
    uVar5 = out_dash_src_flag;
    out_dash_src_flag = uVar5 | 0x100;
    DAT_00e3da = 1;
    idle_cl_outputs_b();
    return;
  }
  uVar5 = out_dash_src_flag;
  out_dash_src_flag = uVar5 & 0xf7ff;
  DAT_00e3da = 2;
  idle_cl_outputs_a();
  return;
}



//////// idle_cl_enter_outputs @ 12de86  size 40
// callers: 12da94 12dd92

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



//////// idle_cl_outputs_a @ 12deae  size 22
// callers: 12dd92

/* [high/b25] closed-loop output helper (12D160(0),132414,12D7A2(0),air_command) */

void idle_cl_outputs_a(void)

{
  idle_air_closed_loop(0);
  idle_calc_decel_airboost();
  idle_air_dashpot(0);
  idle_air_command();
  return;
}



//////// idle_cl_outputs_b @ 12dec4  size 22
// callers: 12dd92

/* [high/b25] duplicate of idle_cl_outputs_a, second entry */

void idle_cl_outputs_b(void)

{
  idle_air_closed_loop(0);
  idle_calc_decel_airboost();
  idle_air_dashpot(0);
  idle_air_command();
  return;
}



//////// idle_air_command @ 12deda  size 128
// callers: 12da94 12dd78 12de86 12dec4 12deae

/* [med/b25] assemble idle air cmd E3A4 = ff+terms+PI (E3A6=E390+E44A+E394); fallback curve 0x27B8
   when FD24.12 */

void idle_air_command(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar3 = DAT_00fd1e;
  if ((uVar3 & 0x8000) == 0) {
    uVar2 = idle_p_error;
    uVar4 = idle_air_dashpot;
    uVar2 = lib_add_s16_sat(uVar2,uVar4);
    uVar4 = idle_air_integrator;
    uVar2 = lib_add_u16_s16_sat(uVar4,uVar2);
    DAT_00e3d6 = uVar2;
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
    lib_axis_search_u8_x(0x5dc5,uVar3 & 0xff);
    uVar4 = lib_interp1d_u16((short)&idle_ff_fallback_curve);
    idle_air_cmd = uVar4;
  }
  return;
}



//////// idle_target_rpm_call @ 12df5a  size 6
// callers: 12c3ca

/* [high/b25] wrapper tail-calling idle_target_rpm (caller 0x12C7C0) */

void idle_target_rpm_call(void)

{
  idle_target_rpm();
  return;
}



//////// idle_target_rpm_call2 @ 12df60  size 6
// callers: 12c5e8

/* [high/b25] wrapper tail-calling idle_target_rpm (caller 0x12C9D6) */

void idle_target_rpm_call2(void)

{
  idle_target_rpm();
  return;
}



//////// idle_batt_adapt_reset @ 12df66  size 14
// callers: 138c64 12c6a6

/* [med/b25] reset idle-up adaptation counter E685=0 on mode 0 or 5 */

void idle_batt_adapt_reset(short param_1)

{
  if ((param_1 == 0) || (param_1 == 5)) {
    idle_batt_adapt = 0;
  }
  return;
}



//////// idle_target_rpm @ 12df74  size 642
// callers: 13951c 12df5a 12df60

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
  
  uVar1 = DAT_00fd1e;
  if ((uVar1 & 0x20) == 0) {
    uVar5 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant((short)&idle_target_curve,0x5dad,uVar5);
    idle_target_base = uVar5;
    bVar10 = 0;
    bVar11 = idle_target_ac;
  }
  else {
    uVar5 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant((short)&idle_target_curve_alt,0x5dad,uVar5);
    idle_target_base = uVar5;
    bVar10 = 2;
    bVar11 = idle_target_ac_alt;
  }
  uVar6 = fuel_afterstart_idle_term();
  idle_target_decay = uVar6;
  uVar5 = idle_target_base;
  bVar7 = lib_add_u8_sat(uVar5,uVar6);
  uVar1 = eng_throttle_flags;
  if (((uVar1 & 0x2000) == 0) || (uVar1 = out_dash_src_flag, (uVar1 & 0x1000) != 0)) {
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
  uVar1 = out_dash_src_flag;
  if (((uVar1 & 0x2000) == 0) && (uVar1 = DAT_00fd1e, (uVar1 & 0x4000) != 0)) {
    uVar5 = idle_target;
    idle_up_decel = uVar5;
    idle_decel_ramp_timer = 0;
  }
  else {
    cVar2 = idle_decel_ramp_timer;
    if (((cVar2 == '\0') &&
        ((cVar2 = idle_up_decel, cVar2 != idle_decel_ramp_target ||
         (uVar1 = DAT_00fd1e, (uVar1 & 0x4000) == 0)))) &&
       ((cVar2 = idle_up_decel, cVar2 != '\0' || (uVar1 = DAT_00fd1e, (uVar1 & 0x4000) != 0)))) {
      uVar1 = DAT_00fd1e;
      if ((uVar1 & 0x4000) == 0) {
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
  uVar1 = DAT_00fd1e;
  uVar3 = out_dash_src_flag;
  out_dash_src_flag = uVar3 & 0xdfff | ((uVar1 & 0x4000) >> 0xe) << 0xd;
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
  uVar1 = DAT_00fd8c;
  if (((uVar1 & 0x2000) == 0) || (uVar1 = diag_fault_flags, (uVar1 & 0x2000) == 0)) {
    bVar9 = 0;
  }
  else {
    bVar9 = DAT_109076;
  }
  if (bVar9 < bVar10) {
    bVar9 = bVar10;
  }
  bVar8 = idle_up_e1f1;
  if (bVar9 < bVar8) {
    bVar9 = idle_up_e1f1;
  }
  bVar8 = idle_up_e27f;
  if (bVar9 < bVar8) {
    bVar9 = idle_up_e27f;
  }
  if (bVar9 < bVar11) {
    bVar9 = bVar11;
  }
  bVar8 = idle_up_decel;
  if (bVar9 < bVar8) {
    bVar9 = idle_up_decel;
  }
  bVar8 = idle_up_e22e;
  if (bVar9 < bVar8) {
    bVar9 = idle_up_e22e;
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
  uVar4 = out_dash_src_flag;
  uVar3 = eng_throttle_flags;
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xefff | ((uVar3 & 0x2000) >> 0xd) << 0xc;
  return;
}



//////// ign_idle_advance_calc @ 12e1f6  size 214
// callers: 12b6aa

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
  lib_axis_search_u8_x(0x5db9,uVar1);
  uVar5 = lib_interp1d_u8((short)&ign_idle_adv_ect);
  sVar6 = uVar4 + (uVar5 & 0xff);
  uVar4 = DAT_00fd1e;
  if ((uVar4 & 0x20) != 0) {
    uVar1 = sens_coolant;
    lib_axis_search_u8_x(0x5db9,uVar1);
    uVar4 = lib_interp1d_u8((short)&ign_idle_adv_ect_alt);
    sVar6 = sVar6 + (uVar4 & 0xff);
  }
  uVar4 = DAT_00fd6e;
  if ((uVar4 & 0x400) != 0) {
    uVar4 = DAT_00fd1e;
    if ((uVar4 & 0x20) == 0) {
      uVar1 = ac_torque;
      uVar4 = lib_interp1d_u8_equidistant(0x10b0,0x5dac,uVar1);
      sVar6 = sVar6 + (uVar4 & 0xff);
    }
    else {
      uVar1 = ac_torque;
      uVar4 = lib_interp1d_u8_equidistant(0x10b9,0x5dac,uVar1);
      sVar6 = sVar6 + (uVar4 & 0xff);
    }
  }
  bVar3 = ign_idle_adv_sub;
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



//////// idle_batt_adapt_step @ 12e2cc  size 124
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



//////// idle_batt_adapt_clamp @ 12e348  size 24
// callers: 13959a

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



//////// inj_prime_publish @ 12e360  size 48
// callers: 13a2aa 13a20c 13a2d6

/* [med/b25] publish hand priming pulse E234->F960, copy FD4A.7-.10 enable bits to FDB8.0-.3 */

void inj_prime_publish(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar4 = DAT_00fdba;
  uVar3 = fuel_film_flags;
  uVar5 = DAT_00fdba;
  DAT_00fdba = uVar5 & 0xfffe | (uVar3 & 8) >> 3;
  uVar4 = DAT_00fdba;
  uVar3 = fuel_film_flags;
  uVar5 = DAT_00fdba;
  DAT_00fdba = uVar5 & 0xfffd | ((uVar3 & 0x10) >> 4) << 1;
  uVar4 = DAT_00fdba;
  uVar3 = fuel_film_flags;
  uVar5 = DAT_00fdba;
  DAT_00fdba = uVar5 & 0xfffb | ((uVar3 & 0x20) >> 5) << 2;
  uVar4 = DAT_00fdba;
  uVar3 = fuel_film_flags;
  uVar5 = DAT_00fdba;
  DAT_00fdba = uVar5 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  uVar3 = fuel_film_flags;
  if ((uVar3 & 0x4000) == 0) {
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



//////// inj_load_isr_vars @ 12e390  size 200
// callers: 13a41c 13a2d6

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
  if ((uVar5 & 0x2000) == 0) {
    uVar2 = PSW;
    uVar5 = DAT_00fdbe;
    DAT_00fdbe = uVar5 & 0xfffe | (uVar2 & 4) >> 2;
    uVar2 = PSW;
    uVar5 = DAT_00fdbe;
    DAT_00fdbe = uVar5 & 0xfffd | ((uVar2 & 4) >> 2) << 1;
    uVar2 = PSW;
    uVar5 = DAT_00fdbe;
    DAT_00fdbe = uVar5 & 0xfffb | uVar2 & 4;
    uVar2 = PSW;
    uVar5 = DAT_00fdbe;
    DAT_00fdbe = uVar5 & 0xfff7 | ((uVar2 & 4) >> 2) << 3;
    uVar5 = DAT_00fd48;
    if ((((uVar5 & 1) != 0) && (uVar5 = DAT_00fd14, (uVar5 & 8) == 0)) &&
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
    uVar5 = DAT_00fdbe;
    DAT_00fdbe = uVar5 | 1;
    uVar5 = DAT_00fdbe;
    DAT_00fdbe = uVar5 | 2;
    uVar5 = DAT_00fdbe;
    DAT_00fdbe = uVar5 | 4;
    uVar5 = DAT_00fdbe;
    DAT_00fdbe = uVar5 | 8;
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
  uVar3 = DAT_00fdba;
  uVar5 = fuel_film_flags;
  uVar2 = DAT_00fdba;
  DAT_00fdba = uVar2 & 0xfffe | (uVar5 & 8) >> 3;
  uVar3 = DAT_00fdba;
  uVar5 = fuel_film_flags;
  uVar2 = DAT_00fdba;
  DAT_00fdba = uVar2 & 0xfffd | ((uVar5 & 0x10) >> 4) << 1;
  uVar3 = DAT_00fdba;
  uVar5 = fuel_film_flags;
  uVar2 = DAT_00fdba;
  DAT_00fdba = uVar2 & 0xfffb | ((uVar5 & 0x20) >> 5) << 2;
  uVar3 = DAT_00fdba;
  uVar5 = fuel_film_flags;
  uVar2 = DAT_00fdba;
  DAT_00fdba = uVar2 & 0xfff7 | ((uVar5 & 0x40) >> 6) << 3;
  __atomic(1);
  uVar5 = CC15IC;
  CC15IC = uVar5 & 0xff3f | 0xc0;
  return;
}



//////// inj_clear_pulses @ 12e458  size 54
// callers: 12c5e8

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



//////// inj_output_test_apply @ 12e48e  size 26
// callers: 12c3ca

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
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 | 0x4000;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 1;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 2;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 4;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 8;
  return;
}



//////// inj_force_off_wrap @ 12e4a8  size 6
// callers: 12c4ac

/* [high/b25] wrapper tail-calling inj_outputs_force_off (caller 0x12C8A2) */

void inj_force_off_wrap(void)

{
  inj_outputs_force_off();
  return;
}



//////// inj_fire_async_pulse @ 12e4ae  size 72
// callers: 13a648

/* [med/b25] fire extra async injection pulse on cyl param_1 width param_2 (FDBE mask, XP2) */

void inj_fire_async_pulse(short param_1,undefined2 param_2)

{
  ushort uVar1;
  
  inj_pw_delta = 0;
  inj_extra_pulse_2 = param_2;
  uVar1 = DAT_00fdc0;
  DAT_00fdc0 = uVar1 | 1;
  uVar1 = DAT_00fdc0;
  DAT_00fdc0 = uVar1 | 2;
  uVar1 = DAT_00fdc0;
  DAT_00fdc0 = uVar1 | 4;
  uVar1 = DAT_00fdc0;
  DAT_00fdc0 = uVar1 | 8;
  if (param_1 == 0) {
    uVar1 = DAT_00fdc0;
    DAT_00fdc0 = uVar1 & 0xfffe;
  }
  else if (param_1 == 1) {
    uVar1 = DAT_00fdc0;
    DAT_00fdc0 = uVar1 & 0xfffd;
  }
  else if (param_1 == 2) {
    uVar1 = DAT_00fdc0;
    DAT_00fdc0 = uVar1 & 0xfffb;
  }
  else if (param_1 == 3) {
    uVar1 = DAT_00fdc0;
    DAT_00fdc0 = uVar1 & 0xfff7;
  }
  __atomic(1);
  uVar1 = CC15IC;
  CC15IC = uVar1 & 0xff3f | 0xc0;
  inj_extra_pulse_2 = 0;
  uVar1 = DAT_00fdc0;
  DAT_00fdc0 = uVar1 & 0xfffe;
  uVar1 = DAT_00fdc0;
  DAT_00fdc0 = uVar1 & 0xfffd;
  uVar1 = DAT_00fdc0;
  DAT_00fdc0 = uVar1 & 0xfffb;
  uVar1 = DAT_00fdc0;
  DAT_00fdc0 = uVar1 & 0xfff7;
  return;
}



//////// inj_force_off_wrap2 @ 12e4f6  size 6
// callers: 13dbe6 13e5a2

/* [high/b25] wrapper tail-calling inj_outputs_force_off (caller 0x13D980) */

void inj_force_off_wrap2(void)

{
  inj_outputs_force_off();
  return;
}



//////// inj_release_wrap @ 12e4fc  size 6
// callers: 13dbe6 13e5a2

/* [high/b25] wrapper tail-calling inj_outputs_release (caller 0x13D980) */

void inj_release_wrap(void)

{
  inj_outputs_release();
  return;
}



//////// inj_outputs_force_off @ 12e502  size 24
// callers: 12e4a8 12e4f6

/* [high/b25] force injector outputs off: set FD2C.11, mask FDBC.0-.3 and FDBA.0-.3, refresh
   (117F3A) */

void inj_outputs_force_off(void)

{
  ushort uVar1;
  
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 | 0x4000;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 | 1;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 | 2;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 | 4;
  uVar1 = DAT_00fdbe;
  DAT_00fdbe = uVar1 | 8;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 1;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 2;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 4;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 | 8;
  inj_pins_set_high();
  return;
}



//////// inj_outputs_release @ 12e51a  size 12
// callers: 12e4fc 12e48e

/* [high/b25] release injector outputs: clear FD2C.11 and FDBA.0-.3 */

void inj_outputs_release(void)

{
  ushort uVar1;
  
  uVar1 = out_dash_src_flag;
  out_dash_src_flag = uVar1 & 0xbfff;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 & 0xfffe;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 & 0xfffd;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 & 0xfffb;
  uVar1 = DAT_00fdbc;
  DAT_00fdbc = uVar1 & 0xfff7;
  return;
}



//////// knk_eval_cylinder @ 12e526  size 1132
// callers: 1391ee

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
  uVar9 = load_map_ref;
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
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 2) == 0) {
    uVar6 = knk_integrator_adc;
    uVar6 = lib_mul_u16_q8_sat16((ushort)DAT_11212b << 8,uVar6);
    uVar6 = lib_sub_u16_floor0(uVar6,DAT_11212c);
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
      if (uVar9 / *(byte *)((uint3)(bVar1 + 0xe6fb & 0x3fff) + 0x108000) < 0x100) {
        uVar9 = knk_signal_scaled;
        uVar4 = (undefined1)(uVar9 / *(byte *)((uint3)(bVar1 + 0xe6fb & 0x3fff) + 0x108000));
      }
      else {
        uVar4 = 0xff;
      }
      bVar1 = knk_cyl;
      (&knk_signal)[bVar1] = uVar4;
    }
    bVar2 = tbl_saved_rpm_row;
    bVar1 = load_map_rel;
    if (*(byte *)((uint3)bVar2 + 0x109203) < bVar1) {
      uVar9 = DAT_00fd28;
      DAT_00fd28 = uVar9 | 0x10;
    }
    else {
      uVar9 = DAT_00fd28;
      DAT_00fd28 = uVar9 & 0xffef;
    }
    cVar5 = knk_settle_count;
    if (cVar5 == '\0') {
      uVar9 = DAT_00fd8c;
      if ((uVar9 & 0x200) == 0) {
        bVar1 = knk_cyl;
        uVar6 = lib_add_u16_sat((&knk_background)[bVar1],knk_ratio_bg_add);
        bVar1 = knk_cyl;
        bVar2 = tbl_saved_rpm_row;
        sVar7 = lib_sub_u16_floor0((&knk_signal)[bVar1],*(undefined1 *)((uint3)bVar2 + 0x1090d7));
        bVar1 = tbl_saved_rpm_row;
        uVar6 = lib_muldiv_u16_sat(sVar7 * (ushort)*(byte *)((uint3)bVar1 + 0x1090eb),0x4000,uVar6);
        bVar1 = knk_cyl;
        uVar9 = (ushort)bVar1 * 2 + 0xe3ea;
        *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0x108000) = uVar6;
        bVar2 = sens_coolant;
        if ((((knk_ect_min < bVar2) && (bVar2 = eng_speed_rpm32, bVar2 < knk_rpm_max)) &&
            (uVar8 = eng_throttle_flags, (uVar8 & 0x20) == 0)) &&
           ((uVar8 = DAT_00fd28, (uVar8 & 0x40) == 0 && (uVar8 = DAT_00fd28, (uVar8 & 8) == 0)))) {
          uVar8 = DAT_00fd28;
          DAT_00fd28 = uVar8 | 2;
        }
        else {
          uVar8 = DAT_00fd28;
          DAT_00fd28 = uVar8 & 0xfffd;
        }
        uVar8 = eng_throttle_flags;
        if ((uVar8 & 0x40) == 0) {
          local_e = *(ushort *)((uint3)bVar1 * 2 + 0x10acf2);
        }
        else {
          local_e = *(ushort *)((uint3)bVar1 * 2 + 0x10acea);
        }
        uVar8 = DAT_00fd28;
        if (((uVar8 & 2) == 0) || (*(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) <= local_e)) {
          uVar9 = DAT_00fd28;
          DAT_00fd28 = uVar9 & 0xfffb;
          cVar5 = knk_detect_count;
          if (cVar5 != -1) {
            cVar5 = knk_detect_count;
            knk_detect_count = cVar5 + '\x01';
          }
        }
        else {
          uVar9 = DAT_00fd28;
          DAT_00fd28 = uVar9 | 4;
          knk_detect_count = 0;
        }
        uVar9 = (&knk_background)[bVar1];
        bVar1 = knk_cyl;
        bVar2 = knk_cyl;
        if (*(char *)((uint3)(bVar1 + 0xe6fb & 0x3fff) + 0x108000) != *(char *)(bVar2 + 0xe159)) {
          bVar3 = knk_cyl;
          uVar9 = (ushort)(byte)(&knk_signal)[bVar3] << 8;
          *(undefined1 *)((uint3)(bVar2 + 0xe159 & 0x3fff) + 0x108000) =
               *(undefined1 *)((uint3)(bVar1 + 0xe6fb & 0x3fff) + 0x108000);
        }
        uVar8 = lib_add_u16_sat(uVar9 >> 8,knk_bg_hyst);
        bVar1 = knk_cyl;
        bVar2 = knk_bg_rate_up;
        if ((byte)(&knk_signal)[bVar1] <= uVar8) {
          bVar2 = knk_bg_rate_down;
        }
        local_a = (ushort)bVar2;
        uVar8 = DAT_00fd28;
        if ((uVar8 & 4) == 0) {
          bVar1 = knk_cyl;
          uVar6 = lib_lerp_u16(uVar9,(ushort)(byte)(&knk_signal)[bVar1] << 8,local_a << 8);
        }
        else {
          uVar6 = lib_add_u16_sat(uVar9,knk_bg_step_on_knock);
        }
        bVar1 = knk_cyl;
        *(undefined2 *)((uint3)((ushort)bVar1 * 2 + 0xe3e2 & 0x3fff) + 0x108000) = uVar6;
        uVar9 = DAT_00fd28;
        DAT_00fd28 = uVar9 & 0xfff7;
        uVar9 = eng_throttle_flags;
        if (((((((uVar9 & 0x20) == 0) && (bVar1 = eng_speed_rpm32, bVar1 <= knk_adapt_rpm_max)) &&
              (knk_adapt_rpm_min <= bVar1)) &&
             (((bVar1 = load_map_rel, knk_step_load_thr < bVar1 &&
               (bVar1 = knk_load_transient, bVar1 < knk_adapt_loadtrans_max)) &&
              ((bVar1 = sens_coolant, knk_count_ect_min <= bVar1 &&
               ((bVar1 = knk_detect_count, knk_detect_count_min <= bVar1 &&
                (uVar9 = DAT_00fd28, (uVar9 & 4) == 0)))))))) &&
            (uVar9 = DAT_00fd28, (uVar9 & 0x40) == 0)) &&
           ((uVar9 = DAT_00fd28, (uVar9 & 0x4000) == 0 &&
            (uVar9 = immo_status_word, (uVar9 & 1) != 0)))) {
          bVar1 = knk_cyl;
          if (*(char *)((uint3)(bVar1 + 0xe155 & 0x3fff) + 0x108000) == '\0') {
            uVar9 = DAT_00fd28;
            DAT_00fd28 = uVar9 | 8;
            bVar2 = knk_cyl;
            uVar4 = (&knk_cyl_gain)[bVar2];
            bVar2 = knk_cyl;
            (&knk_gain_snapshot)[bVar2] = uVar4;
            *(undefined1 *)((uint3)(bVar1 + 0xe155 & 0x3fff) + 0x108000) = knk_rearm_delay_reload;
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
            *(char *)((uint3)(bVar1 + 0xe155 & 0x3fff) + 0x108000) =
                 *(char *)((uint3)(bVar1 + 0xe155 & 0x3fff) + 0x108000) + -1;
          }
        }
        else {
          bVar1 = knk_cyl;
          (&DAT_00e155)[bVar1] = knk_rearm_delay_reload;
        }
      }
      else {
        uVar9 = 0;
        do {
          *(undefined1 *)((uint3)(uVar9 + 0xe150 & 0x3fff) + 0x108000) = knk_signal_fault_default;
          *(ushort *)((int3)&knk_background + (uint3)(uVar9 << 1)) =
               (ushort)*(byte *)((uint3)(uVar9 + 0xe150 & 0x3fff) + 0x108000) << 8;
          uVar9 = uVar9 + 1;
        } while (uVar9 < 4);
        uVar9 = DAT_00fd28;
        DAT_00fd28 = uVar9 & 0xfffd;
        uVar9 = DAT_00fd28;
        DAT_00fd28 = uVar9 & 0xfffb;
        uVar9 = DAT_00fd28;
        DAT_00fd28 = uVar9 & 0xfff7;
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
    bVar1 = tbl_saved_rpm_row;
    unaff_RL6 = *(undefined1 *)((uint3)bVar1 + 0x109227);
  }
  else if (bVar1 == 1) {
    bVar1 = tbl_saved_rpm_row;
    unaff_RL6 = *(undefined1 *)((uint3)bVar1 + 0x10923b);
  }
  else if (bVar1 == 2) {
    bVar1 = tbl_saved_rpm_row;
    unaff_RL6 = *(undefined1 *)((uint3)bVar1 + 0x10924f);
  }
  else if (bVar1 == 3) {
    bVar1 = tbl_saved_rpm_row;
    unaff_RL6 = *(undefined1 *)((uint3)bVar1 + 0x109263);
  }
  uVar4 = load_map_rel;
  uVar4 = lib_interp1d_u8_equidistant((short)&knk_window_start_load,0x5dac,uVar4);
  uVar4 = lib_add_u8_sat(unaff_RL6,uVar4);
  bVar1 = tbl_saved_rpm_row;
  knk_window_start = uVar4;
  knk_window_len = *(undefined1 *)((uint3)bVar1 + 0x109280);
  knk_window_to_ticks(uVar4,*(undefined1 *)((uint3)bVar1 + 0x109280));
  knk_chip_param_calc();
  return;
}



//////// knk_adapt_store_wrap @ 12e992  size 20
// callers: 12c516

/* [med/b25] wrapper tail-calling 0x12F962 (knock adaptive NVM store), caller 0x12C90C */

ushort knk_adapt_store_wrap(void)

{
  ushort uVar1;
  
  lam_rear_adapt_save();
  uVar1 = knk_oct_options & 0x20;
  if ((knk_oct_options & 0x20) != 0) {
    uVar1 = knk_oct_adapt_init();
  }
  return uVar1;
}



//////// knk_adapt_store_wrap2 @ 12e9a6  size 6
// callers: 12c3ca

/* [high/b25] wrapper tail-calling 0x12F962 (knock adaptive NVM store), caller 0x12C7C0 */

void knk_adapt_store_wrap2(void)

{
  lam_rear_adapt_save();
  return;
}



//////// knk_full_reset @ 12e9ac  size 274
// callers: 12c5e8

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
  uVar5 = DAT_00fd28;
  DAT_00fd28 = uVar5 & 0xffef;
  uVar5 = DAT_00fd28;
  DAT_00fd28 = uVar5 & 0xfffd;
  uVar5 = DAT_00fd28;
  DAT_00fd28 = uVar5 & 0xfffb;
  knk_adapt_hold_cnt = 0;
  if ((knk_oct_options & 0x20) == 0) {
    uVar5 = DAT_00fd28;
    DAT_00fd28 = uVar5 & 0xffdf;
    knk_adapt_multicyl_flag(1);
  }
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
  knk_retard_limp = bVar3;
  knk_signal_avg = 0;
  knk_signal_avg_state = 0;
  uVar5 = DAT_00fd28;
  DAT_00fd28 = uVar5 & 0xfdff;
  knk_noise_ref = 0;
  uVar5 = DAT_00fd28;
  DAT_00fd28 = uVar5 & 0xfbff;
  uVar5 = DAT_00fd28;
  DAT_00fd28 = uVar5 & 0xf7ff;
  uVar5 = DAT_00fd28;
  DAT_00fd28 = uVar5 & 0xefff;
  uVar5 = DAT_00fd28;
  DAT_00fd28 = uVar5 & 0xdfff;
  knk_diag_dbnc_d = knk_diag_acc_init;
  knk_diag_dbnc_e = knk_diag_acc_init;
  DAT_00e06c = knk_diag_acc_init;
  knk_diag_acc = knk_diag_acc_init;
  knk_reset();
  return;
}



//////// knk_adapt_reset @ 12eabe  size 92
// callers: 138cac

/* [med/b25] reset knock adaptives: zero E7F4..7 (unless mode 5), gains=cal 0x12CE, E12B=0, calls
   knk_reset */

undefined1 knk_adapt_reset(short param_1)

{
  undefined1 uVar1;
  ushort uVar2;
  
  if (param_1 != 5) {
    uVar2 = 0;
    do {
      nv_write_u8_cs(uVar2 + 0xe7f4,0);
      uVar2 = uVar2 + 1;
    } while (uVar2 < 4);
  }
  uVar2 = 0;
  do {
    (&knk_cyl_gain)[uVar2] = knk_signal_divisor;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  uVar2 = DAT_00fd28;
  DAT_00fd28 = uVar2 & 0xffdf;
  knk_retard_limp = 0;
  if ((param_1 == 0) || (param_1 == 5)) {
    knk_diag_e686 = 0;
  }
  uVar2 = fuel_start_flags;
  if ((uVar2 & 0x4000) == 0) {
    knk_reset();
  }
  if ((knk_oct_options & 0x20) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = knk_oct_adapt_clear();
  }
  return uVar1;
}



//////// knk_adapt_clamp_store @ 12eb1a  size 90
// callers: 139578

/* [high/b25] clamp fast retard E140[] to 0x141A and adaptive E7F4[] to cal 0x1424/0x1426, NVM store
    */

void knk_adapt_clamp_store(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    if (knk_retard_max < *(byte *)((uint3)(uVar2 + 0xe15d & 0x3fff) + 0x108000)) {
      *(byte *)((uint3)(uVar2 + 0xe15d & 0x3fff) + 0x108000) = knk_retard_max;
    }
    uVar1 = DAT_00fd28;
    if ((uVar1 & 0x20) == 0) {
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



//////// knk_chip_param_calc @ 12eb74  size 248
// callers: 12e526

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
    uVar8 = lib_interp1d_u8_equidistant((short)&knk_freq_curve,0x5dac,uVar8);
  }
  else {
    bVar10 = load_map_rel;
    if (bVar10 < knk_freq_load_thr2) {
      uVar8 = eng_speed_rpm32;
      uVar8 = lib_interp1d_u8_equidistant((short)&knk_freq_curve_mid,0x5dac,uVar8);
    }
    else {
      uVar8 = eng_speed_rpm32;
      uVar8 = lib_interp1d_u8_equidistant((short)&knk_freq_curve_high,0x5dac,uVar8);
    }
  }
  bVar10 = knk_cyl;
  uVar8 = lib_add_u8_s8_sat(uVar8,(short)*(char *)((uint3)bVar10 + 0x1092b1));
  bVar10 = knk_cyl;
  if (bVar10 == knk_freq_search_params) {
    cVar2 = knk_fs_dwell_timer;
    if (cVar2 != '\0') {
      knk_fs_dwell_timer = cVar2 + -1;
    }
    uVar5 = DAT_00fd8c;
    if (((((((uVar5 & 0x200) == 0) && (uVar5 = DAT_00fd28, (uVar5 & 0x100) == 0)) &&
          (bVar10 = knk_detect_count, knk_fs_detcount_min <= bVar10)) &&
         ((bVar10 = eng_speed_rpm32, knk_fs_rpm_min < bVar10 &&
          (bVar10 = eng_speed_rpm32, bVar10 < knk_fs_rpm_max)))) &&
        ((bVar10 = load_map_rel, knk_fs_load_min < bVar10 &&
         ((bVar10 = load_map_rel, bVar10 < knk_fs_load_max &&
          (bVar10 = knk_load_transient, bVar10 < knk_fs_loadtrans_max)))))) &&
       ((bVar10 = sens_coolant, knk_fs_ect_min < bVar10 &&
        ((bVar10 = sens_iat, knk_fs_iat_min < bVar10 && (uVar5 = DAT_00fd28, (uVar5 & 0x4000) == 0))
        )))) {
      uVar5 = DAT_00fd28;
      DAT_00fd28 = uVar5 | 0x80;
    }
    else {
      knk_fs_state = 0;
      uVar5 = DAT_00fd28;
      DAT_00fd28 = uVar5 & 0xff7f;
      uVar5 = DAT_00fd28;
      DAT_00fd28 = uVar5 & 0xffbf;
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
      uVar5 = DAT_00fd28;
      if (((uVar5 & 0x80) == 0) ||
         ((ushort)knk_fs_code_max < (ushort)knk_fs_code_start + (ushort)knk_fs_code_step * 2)) {
        uVar5 = DAT_00fd28;
        DAT_00fd28 = uVar5 & 0xffbf;
      }
      else {
        uVar5 = DAT_00fd28;
        DAT_00fd28 = uVar5 | 0x40;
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
        uVar5 = DAT_00fd28;
        DAT_00fd28 = uVar5 & 0xffbf;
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
  uVar5 = DAT_00fd28;
  if ((uVar5 & 0x40) == 0) {
    cVar2 = knk_freq_trim;
    bVar10 = lib_add_u8_s8_sat(uVar8,(short)cVar2);
    if (0x3f < bVar10) {
      bVar10 = 0x3f;
    }
    bVar1 = knk_chip_freq;
    if (bVar10 == bVar1) {
      uVar5 = DAT_00fd28;
      DAT_00fd28 = uVar5 & 0xfeff;
    }
    else {
      uVar5 = DAT_00fd28;
      DAT_00fd28 = uVar5 | 0x100;
      knk_chip_freq = bVar10;
    }
  }
  else {
    uVar8 = knk_fs_code;
    knk_chip_freq = uVar8;
  }
  lib_axis_save_x();
  uVar8 = load_map_rel;
  lib_axis_search_u8_y(0x5de1,uVar8);
  uVar8 = lib_interp2d_u8((short)&knk_gain_map);
  bVar10 = knk_cyl;
  bVar10 = lib_add_u8_s8_sat(uVar8,(short)*(char *)((uint3)bVar10 + 0x1092b5));
  if (0x3f < bVar10) {
    bVar10 = 0x3f;
  }
  bVar1 = knk_cyl;
  (&knk_gain_cyl)[bVar1] = bVar10;
  knk_chip_gain = bVar10;
  bVar10 = tbl_saved_rpm_row;
  knk_chip_int_tc = *(undefined1 *)((uint3)bVar10 + 0x10931d);
  knk_chip_channel = knk_chip_channel;
  uVar8 = knk_chip_freq;
  knk_chip_freq_dbg = uVar8;
  knk_chip_channel_dbg = knk_chip_channel;
  uVar8 = knk_chip_gain;
  knk_chip_gain_dbg = uVar8;
  knk_chip_int_tc_dbg = *(undefined1 *)((uint3)bVar10 + 0x10931d);
  return;
}



//////// caseD_0 @ 12ec6c  size 82
// callers: 

void switchD_12ec6a::caseD_0(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined1 unaff_RL6;
  
  knk_fs_code = knk_fs_code_start;
  knk_fs_code_best = 0;
  knk_fs_dwell_timer = knk_fs_dwell;
  knk_fs_acc0 = 0;
  knk_fs_acc1 = 0;
  knk_fs_acc2 = 0;
  knk_fs_score_best = 0;
  knk_fs_score = 0;
  uVar3 = DAT_00fd28;
  if (((uVar3 & 0x80) == 0) ||
     ((ushort)knk_fs_code_max < (ushort)knk_fs_code_start + (ushort)knk_fs_code_step * 2)) {
    uVar3 = DAT_00fd28;
    DAT_00fd28 = uVar3 & 0xffbf;
  }
  else {
    uVar3 = DAT_00fd28;
    DAT_00fd28 = uVar3 | 0x40;
    knk_fs_state = 1;
  }
  uVar3 = DAT_00fd28;
  if ((uVar3 & 0x40) == 0) {
    cVar2 = knk_freq_trim;
    bVar5 = lib_add_u8_s8_sat(unaff_RL6,(short)cVar2);
    if (0x3f < bVar5) {
      bVar5 = 0x3f;
    }
    bVar1 = knk_chip_freq;
    if (bVar5 == bVar1) {
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 & 0xfeff;
    }
    else {
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 | 0x100;
      knk_chip_freq = bVar5;
    }
  }
  else {
    uVar4 = knk_fs_code;
    knk_chip_freq = uVar4;
  }
  lib_axis_save_x();
  uVar4 = load_map_rel;
  lib_axis_search_u8_y(0x5de1,uVar4);
  uVar4 = lib_interp2d_u8((short)&knk_gain_map);
  bVar5 = knk_cyl;
  bVar5 = lib_add_u8_s8_sat(uVar4,(short)*(char *)((uint3)bVar5 + 0x1092b5));
  if (0x3f < bVar5) {
    bVar5 = 0x3f;
  }
  bVar1 = knk_cyl;
  (&knk_gain_cyl)[bVar1] = bVar5;
  knk_chip_gain = bVar5;
  bVar5 = tbl_saved_rpm_row;
  knk_chip_int_tc = *(undefined1 *)((uint3)bVar5 + 0x10931d);
  knk_chip_channel = knk_chip_channel;
  uVar4 = knk_chip_freq;
  knk_chip_freq_dbg = uVar4;
  knk_chip_channel_dbg = knk_chip_channel;
  uVar4 = knk_chip_gain;
  knk_chip_gain_dbg = uVar4;
  knk_chip_int_tc_dbg = *(undefined1 *)((uint3)bVar5 + 0x10931d);
  return;
}



//////// caseD_1 @ 12ecbe  size 48
// callers: 

void switchD_12ec6a::caseD_1(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined1 unaff_RL6;
  
  cVar2 = knk_fs_dwell_timer;
  if (cVar2 == '\0') {
    cVar2 = knk_fs_code;
    knk_fs_code = cVar2 + knk_fs_code_step;
    knk_fs_dwell_timer = knk_fs_dwell;
    knk_fs_state = 2;
  }
  else {
    sVar3 = knk_fs_acc0;
    knk_fs_acc0 = sVar3 + (ushort)(byte)(&knk_signal)[knk_freq_search_params];
  }
  uVar4 = DAT_00fd28;
  if ((uVar4 & 0x40) == 0) {
    cVar2 = knk_freq_trim;
    bVar6 = lib_add_u8_s8_sat(unaff_RL6,(short)cVar2);
    if (0x3f < bVar6) {
      bVar6 = 0x3f;
    }
    bVar1 = knk_chip_freq;
    if (bVar6 == bVar1) {
      uVar4 = DAT_00fd28;
      DAT_00fd28 = uVar4 & 0xfeff;
    }
    else {
      uVar4 = DAT_00fd28;
      DAT_00fd28 = uVar4 | 0x100;
      knk_chip_freq = bVar6;
    }
  }
  else {
    uVar5 = knk_fs_code;
    knk_chip_freq = uVar5;
  }
  lib_axis_save_x();
  uVar5 = load_map_rel;
  lib_axis_search_u8_y(0x5de1,uVar5);
  uVar5 = lib_interp2d_u8((short)&knk_gain_map);
  bVar6 = knk_cyl;
  bVar6 = lib_add_u8_s8_sat(uVar5,(short)*(char *)((uint3)bVar6 + 0x1092b5));
  if (0x3f < bVar6) {
    bVar6 = 0x3f;
  }
  bVar1 = knk_cyl;
  (&knk_gain_cyl)[bVar1] = bVar6;
  knk_chip_gain = bVar6;
  bVar6 = tbl_saved_rpm_row;
  knk_chip_int_tc = *(undefined1 *)((uint3)bVar6 + 0x10931d);
  knk_chip_channel = knk_chip_channel;
  uVar5 = knk_chip_freq;
  knk_chip_freq_dbg = uVar5;
  knk_chip_channel_dbg = knk_chip_channel;
  uVar5 = knk_chip_gain;
  knk_chip_gain_dbg = uVar5;
  knk_chip_int_tc_dbg = *(undefined1 *)((uint3)bVar6 + 0x10931d);
  return;
}



//////// caseD_2 @ 12ecee  size 46
// callers: 

void switchD_12ec6a::caseD_2(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined1 unaff_RL6;
  
  cVar2 = knk_fs_dwell_timer;
  if (cVar2 == '\0') {
    cVar2 = knk_fs_code;
    knk_fs_code = cVar2 + knk_fs_code_step;
    knk_fs_dwell_timer = knk_fs_dwell;
    knk_fs_state = 3;
  }
  else {
    sVar3 = knk_fs_acc1;
    knk_fs_acc1 = sVar3 + (ushort)(byte)(&knk_signal)[knk_freq_search_params];
  }
  uVar4 = DAT_00fd28;
  if ((uVar4 & 0x40) == 0) {
    cVar2 = knk_freq_trim;
    bVar6 = lib_add_u8_s8_sat(unaff_RL6,(short)cVar2);
    if (0x3f < bVar6) {
      bVar6 = 0x3f;
    }
    bVar1 = knk_chip_freq;
    if (bVar6 == bVar1) {
      uVar4 = DAT_00fd28;
      DAT_00fd28 = uVar4 & 0xfeff;
    }
    else {
      uVar4 = DAT_00fd28;
      DAT_00fd28 = uVar4 | 0x100;
      knk_chip_freq = bVar6;
    }
  }
  else {
    uVar5 = knk_fs_code;
    knk_chip_freq = uVar5;
  }
  lib_axis_save_x();
  uVar5 = load_map_rel;
  lib_axis_search_u8_y(0x5de1,uVar5);
  uVar5 = lib_interp2d_u8((short)&knk_gain_map);
  bVar6 = knk_cyl;
  bVar6 = lib_add_u8_s8_sat(uVar5,(short)*(char *)((uint3)bVar6 + 0x1092b5));
  if (0x3f < bVar6) {
    bVar6 = 0x3f;
  }
  bVar1 = knk_cyl;
  (&knk_gain_cyl)[bVar1] = bVar6;
  knk_chip_gain = bVar6;
  bVar6 = tbl_saved_rpm_row;
  knk_chip_int_tc = *(undefined1 *)((uint3)bVar6 + 0x10931d);
  knk_chip_channel = knk_chip_channel;
  uVar5 = knk_chip_freq;
  knk_chip_freq_dbg = uVar5;
  knk_chip_channel_dbg = knk_chip_channel;
  uVar5 = knk_chip_gain;
  knk_chip_gain_dbg = uVar5;
  knk_chip_int_tc_dbg = *(undefined1 *)((uint3)bVar6 + 0x10931d);
  return;
}



//////// caseD_3 @ 12ed1c  size 30
// callers: 

void switchD_12ec6a::caseD_3(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined1 unaff_RL6;
  
  cVar2 = knk_fs_dwell_timer;
  if (cVar2 == '\0') {
    knk_fs_state = 4;
  }
  else {
    sVar3 = knk_fs_acc2;
    knk_fs_acc2 = sVar3 + (ushort)(byte)(&knk_signal)[knk_freq_search_params];
  }
  uVar4 = DAT_00fd28;
  if ((uVar4 & 0x40) == 0) {
    cVar2 = knk_freq_trim;
    bVar6 = lib_add_u8_s8_sat(unaff_RL6,(short)cVar2);
    if (0x3f < bVar6) {
      bVar6 = 0x3f;
    }
    bVar1 = knk_chip_freq;
    if (bVar6 == bVar1) {
      uVar4 = DAT_00fd28;
      DAT_00fd28 = uVar4 & 0xfeff;
    }
    else {
      uVar4 = DAT_00fd28;
      DAT_00fd28 = uVar4 | 0x100;
      knk_chip_freq = bVar6;
    }
  }
  else {
    uVar5 = knk_fs_code;
    knk_chip_freq = uVar5;
  }
  lib_axis_save_x();
  uVar5 = load_map_rel;
  lib_axis_search_u8_y(0x5de1,uVar5);
  uVar5 = lib_interp2d_u8((short)&knk_gain_map);
  bVar6 = knk_cyl;
  bVar6 = lib_add_u8_s8_sat(uVar5,(short)*(char *)((uint3)bVar6 + 0x1092b5));
  if (0x3f < bVar6) {
    bVar6 = 0x3f;
  }
  bVar1 = knk_cyl;
  (&knk_gain_cyl)[bVar1] = bVar6;
  knk_chip_gain = bVar6;
  bVar6 = tbl_saved_rpm_row;
  knk_chip_int_tc = *(undefined1 *)((uint3)bVar6 + 0x10931d);
  knk_chip_channel = knk_chip_channel;
  uVar5 = knk_chip_freq;
  knk_chip_freq_dbg = uVar5;
  knk_chip_channel_dbg = knk_chip_channel;
  uVar5 = knk_chip_gain;
  knk_chip_gain_dbg = uVar5;
  knk_chip_int_tc_dbg = *(undefined1 *)((uint3)bVar6 + 0x10931d);
  return;
}



//////// caseD_4 @ 12ed3a  size 310
// callers: 

void switchD_12ec6a::caseD_4(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  undefined1 uVar7;
  byte bVar8;
  ushort uVar9;
  undefined1 unaff_RL6;
  
  uVar9 = knk_fs_acc1;
  uVar3 = knk_fs_acc0;
  uVar4 = knk_fs_acc0;
  if (uVar9 != uVar4 && uVar3 <= uVar9) {
    uVar3 = knk_fs_acc2;
    uVar4 = knk_fs_acc2;
    if (uVar9 != uVar4 && uVar3 <= uVar9) {
      sVar5 = knk_fs_acc0;
      sVar6 = knk_fs_acc2;
      uVar9 = lib_add_u16_sat(uVar9 - sVar5,uVar9 - sVar6);
      knk_fs_score = uVar9;
      uVar3 = knk_fs_score_best;
      uVar4 = knk_fs_score_best;
      if (uVar9 != uVar4 && uVar3 <= uVar9) {
        knk_fs_score_best = uVar9;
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
  bVar8 = knk_fs_code;
  if (knk_fs_code_max < bVar8) {
    knk_fs_state = 5;
    uVar3 = DAT_00fd28;
    DAT_00fd28 = uVar3 & 0xffbf;
    cVar2 = knk_fs_code_best;
    if (cVar2 != '\0') {
      uVar7 = lib_sub_u8_to_s8_sat(cVar2,unaff_RL6);
      knk_freq_trim = uVar7;
    }
  }
  else {
    knk_fs_state = 1;
    cVar2 = knk_fs_code;
    knk_fs_code = cVar2 + knk_fs_code_step * -2;
  }
  uVar3 = DAT_00fd28;
  if ((uVar3 & 0x40) == 0) {
    cVar2 = knk_freq_trim;
    bVar8 = lib_add_u8_s8_sat(unaff_RL6,(short)cVar2);
    if (0x3f < bVar8) {
      bVar8 = 0x3f;
    }
    bVar1 = knk_chip_freq;
    if (bVar8 == bVar1) {
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 & 0xfeff;
    }
    else {
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 | 0x100;
      knk_chip_freq = bVar8;
    }
  }
  else {
    uVar7 = knk_fs_code;
    knk_chip_freq = uVar7;
  }
  lib_axis_save_x();
  uVar7 = load_map_rel;
  lib_axis_search_u8_y(0x5de1,uVar7);
  uVar7 = lib_interp2d_u8((short)&knk_gain_map);
  bVar8 = knk_cyl;
  bVar8 = lib_add_u8_s8_sat(uVar7,(short)*(char *)((uint3)bVar8 + 0x1092b5));
  if (0x3f < bVar8) {
    bVar8 = 0x3f;
  }
  bVar1 = knk_cyl;
  (&knk_gain_cyl)[bVar1] = bVar8;
  knk_chip_gain = bVar8;
  bVar8 = tbl_saved_rpm_row;
  knk_chip_int_tc = *(undefined1 *)((uint3)bVar8 + 0x10931d);
  knk_chip_channel = knk_chip_channel;
  uVar7 = knk_chip_freq;
  knk_chip_freq_dbg = uVar7;
  knk_chip_channel_dbg = knk_chip_channel;
  uVar7 = knk_chip_gain;
  knk_chip_gain_dbg = uVar7;
  knk_chip_int_tc_dbg = *(undefined1 *)((uint3)bVar8 + 0x10931d);
  return;
}



//////// knk_reset @ 12ee72  size 52
// callers: 12e9ac 12eabe

/* [high/b25] reset dynamic knock retard state: E140/E144/E12C=0, E138=cal 0x12D4, clear E148 lock
   mask */

void knk_reset(void)

{
  ushort uVar1;
  
  knk_freq_trim = 0;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xffbf;
  knk_fs_state = 0;
  uVar1 = DAT_00fd28;
  DAT_00fd28 = uVar1 & 0xfff7;
  knk_detect_count = 0;
  knk_limit_mask = 0;
  uVar1 = 0;
  do {
    (&DAT_00e155)[uVar1] = knk_rearm_delay_reload;
    (&knk_retard_fast)[uVar1] = 0;
    (&knk_count)[uVar1] = 0;
    (&knk_retard_applied)[uVar1] = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  return;
}



//////// knk_recovery_delay_set @ 12eea6  size 44
// callers: 12eed2

/* [med/b25] set per-cyl recovery delay E060[] from cal 0x141C[count] or cal 0x1421 (load transient)
    */

void knk_recovery_delay_set(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  bVar1 = knk_load_transient;
  if (bVar1 < knk_loadtrans_thr) {
    bVar1 = knk_cyl;
    uVar2 = *(undefined1 *)((uint3)(byte)(&knk_count)[bVar1] + 0x109219);
  }
  else {
    uVar2 = knk_recovery_delay_trans;
  }
  bVar1 = knk_cyl;
  (&knk_recovery_delay)[bVar1] = uVar2;
  return;
}



//////// knk_retard_control @ 12eed2  size 1394
// callers: 12e526

/* [med/b26] per-cylinder knock retard scheduler (fast E140, adaptive E7F4, applied, limit/fallback)
    */

void knk_retard_control(undefined2 param_1)

{
  byte *pbVar1;
  ushort uVar2;
  short sVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  undefined1 uVar8;
  char cVar9;
  ushort unaff_r6;
  ushort uVar10;
  ushort uVar11;
  undefined1 local_10 [6];
  
  bVar7 = knk_cyl;
  uVar10 = (ushort)(byte)(&knk_retard_fast)[bVar7];
  bVar7 = knk_cyl;
  uVar11 = (ushort)*(byte *)((uint3)(bVar7 + 0xe7f4 & 0x3fff) + 0x108000);
  uVar2 = immo_status_word;
  if ((uVar2 & 1) == 0) {
    bVar7 = knk_cyl;
    if (bVar7 < 2) {
      unaff_r6 = (ushort)(byte)(bVar7 + 2);
    }
    else {
      cVar9 = knk_cyl;
      unaff_r6 = (ushort)(byte)(cVar9 - 2);
    }
  }
  uVar2 = DAT_00fd28;
  if (((uVar2 & 0x10) == 0) || (bVar7 = sens_coolant, bVar7 <= knk_apply_ect_min)) {
    knk_limit_mask = 0;
  }
  else if ((knk_limit_thr <= uVar10) && (uVar2 = DAT_00fd28, (uVar2 & 4) != 0)) {
    bVar7 = knk_cyl;
    bVar6 = knk_limit_mask;
    knk_limit_mask = bVar6 | (byte)(1 << (ushort)bVar7);
    uVar11 = 0;
    bVar7 = knk_cyl;
    nv_write_u8_cs(bVar7 + 0xe7f4,0);
    knk_adapt_multicyl_flag(0);
  }
  bVar7 = knk_cyl;
  bVar6 = knk_limit_mask;
  if ((((byte)(1 << (ushort)bVar7) & bVar6) == 0) && (uVar2 = DAT_00fd8c, (uVar2 & 0x200) == 0)) {
    uVar2 = DAT_00fd28;
    if ((uVar2 & 4) == 0) {
      if ((uVar10 != 0) && (bVar7 = knk_cyl, (&knk_recovery_delay)[bVar7] == '\0')) {
        if (knk_recovery_step < uVar10) {
          uVar10 = uVar10 - knk_recovery_step;
          knk_recovery_delay_set();
        }
        else {
          uVar10 = 0;
          bVar7 = knk_cyl;
          (&knk_count)[bVar7] = 0;
        }
      }
    }
    else {
      uVar8 = (undefined1)((ushort)param_1 >> 8);
      knk_load_at_event = uVar8;
      bVar7 = load_map_rel;
      if (bVar7 < knk_step_load_thr) {
        lib_axis_search_u8_x((short)&knk_intensity_axis,uVar8);
        uVar8 = eng_speed_rpm32;
        lib_axis_search_u8_y(0x5dc5,uVar8);
        local_10[3] = lib_interp2d_u8((short)&knk_step_map_lo);
      }
      else {
        bVar7 = load_map_rel;
        if (bVar7 < DAT_109105) {
          lib_axis_search_u8_x((short)&knk_intensity_axis,uVar8);
          uVar8 = eng_speed_rpm32;
          lib_axis_search_u8_y(0x5dc5,uVar8);
          local_10[3] = lib_interp2d_u8((short)&knk_step_map_mid);
        }
        else {
          lib_axis_search_u8_x((short)&knk_intensity_axis,uVar8);
          uVar8 = eng_speed_rpm32;
          lib_axis_search_u8_y(0x5dc5,uVar8);
          local_10[3] = lib_interp2d_u8((short)&knk_step_map_hi);
        }
      }
      uVar10 = lib_add_u16_sat(uVar10,local_10[3]);
      if (knk_retard_max < uVar10) {
        uVar10 = (ushort)knk_retard_max;
      }
      bVar7 = knk_cyl;
      uVar2 = bVar7 + 0xe161;
      if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) < 4) {
        *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
             *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) + '\x01';
      }
      knk_recovery_delay_set();
    }
    bVar7 = knk_load_transient;
    if (bVar7 < DAT_109226) {
      sVar3 = knk_adapt_hold_cnt;
      if (sVar3 != 0) {
        knk_adapt_hold_cnt = sVar3 + -1;
      }
    }
    else {
      knk_adapt_hold_cnt = DAT_10acfc;
    }
    if ((knk_oct_options & 0x20) == 0) {
      knk_oct_global_factor = 0x80;
      uVar2 = DAT_00fd28;
      if (((uVar2 & 0x10) != 0) && (uVar2 = DAT_00fd28, (uVar2 & 2) != 0)) {
        uVar2 = DAT_00fd28;
        if ((uVar2 & 4) == 0) {
          bVar7 = knk_load_transient;
          if ((bVar7 < DAT_10921f) && (uVar11 != 0)) {
            bVar7 = knk_cyl;
            if (*(char *)((uint3)(bVar7 + 0xe034 & 0x3fff) + 0x108000) == '\0') {
              if (knk_adapt_decay_step < uVar11) {
                uVar11 = uVar11 - knk_adapt_decay_step;
                *(undefined1 *)((uint3)(bVar7 + 0xe034 & 0x3fff) + 0x108000) = knk_adapt_params;
              }
              else {
                uVar11 = 0;
                bVar7 = knk_cyl;
                nv_write_u8_cs(bVar7 + 0xe7f4,0);
                knk_adapt_multicyl_flag(0);
              }
            }
          }
        }
        else {
          sVar3 = knk_adapt_hold_cnt;
          if ((sVar3 == 0) && (uVar2 = DAT_00fd4c, (uVar2 & 0x40) == 0)) {
            if ((ign_knk_opts & 1) == 0) {
              if (uVar11 <= uVar10) {
                uVar11 = uVar10;
              }
              uVar2 = immo_status_word;
              if ((uVar2 & 1) == 0) {
                pbVar1 = (byte *)((unaff_r6 & 0xff) + 0xe15d);
                if ((&knk_retard_adapt)[unaff_r6 & 0xff] == *pbVar1 ||
                    (byte)(&knk_retard_adapt)[unaff_r6 & 0xff] < *pbVar1) {
                  uVar8 = (&knk_retard_fast)[unaff_r6 & 0xff];
                }
                else {
                  uVar8 = (&knk_retard_adapt)[unaff_r6 & 0xff];
                }
                nv_write_u8_cs((unaff_r6 & 0xff) + 0xe7f4,uVar8);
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
            bVar7 = knk_cyl;
            (&knk_adapt_delay)[bVar7] = knk_adapt_params;
            uVar2 = immo_status_word;
            if ((uVar2 & 1) == 0) {
              (&knk_adapt_delay)[unaff_r6 & 0xff] = knk_adapt_params;
            }
            bVar7 = knk_cyl;
            nv_write_u8_cs(bVar7 + 0xe7f4,uVar11 & 0xff);
            knk_adapt_multicyl_flag(1);
            uVar2 = DAT_00fd28;
            if ((uVar2 & 0x20) == 0) {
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
      uVar8 = lib_sub_u8_floor0(0x80,uVar10 & 0xff);
      bVar7 = knk_cyl;
      (&knk_oct_fast_factor)[bVar7] = uVar8;
      uVar11 = DAT_00fd28;
      if ((((char)((uVar11 & 0x10) >> 4) == '\x01') && (sVar3 = knk_adapt_hold_cnt, sVar3 == 0)) &&
         (uVar11 = DAT_00fd8c, (uVar11 & 0x200) == 0)) {
        uVar11 = DAT_00fd28;
        DAT_00fd28 = uVar11 | 1;
        bVar7 = knk_oct_map_lookup();
        if (bVar7 < knk_cyl_zone_thr) {
          uVar11 = out_dash_src_flag;
          out_dash_src_flag = uVar11 | 0x8000;
        }
        else {
          uVar11 = out_dash_src_flag;
          out_dash_src_flag = uVar11 & 0x7fff;
        }
      }
      else {
        uVar11 = out_dash_src_flag;
        out_dash_src_flag = uVar11 & 0x7fff;
        uVar11 = DAT_00fd28;
        DAT_00fd28 = uVar11 & 0xfffe;
      }
      uVar8 = knk_cyl;
      knk_oct_adapt_update(uVar8);
      bVar7 = knk_cyl;
      bVar6 = knk_oct_global_factor;
      if (0x100 - ((ushort)bVar6 + (ushort)*(byte *)((uint3)(bVar7 + 0xe170 & 0x3fff) + 0x108000)) <
          0x100) {
        bVar6 = knk_oct_global_factor;
        uVar11 = 0x100 - ((ushort)bVar6 +
                         (ushort)*(byte *)((uint3)(bVar7 + 0xe170 & 0x3fff) + 0x108000));
      }
      else {
        uVar11 = 0xff;
      }
      uVar11 = uVar11 & 0xff;
    }
  }
  else {
    uVar10 = 0;
    uVar11 = 0;
  }
  bVar7 = knk_cyl;
  (&knk_retard_fast)[bVar7] = (char)uVar10;
  bVar7 = knk_cyl;
  nv_write_u8_cs(bVar7 + 0xe7f4,uVar11 & 0xff);
  bVar7 = knk_retard_adapt;
  bVar6 = DAT_00e7f6;
  bVar4 = DAT_00e7f6;
  if (bVar7 == bVar4 || bVar7 < bVar6) {
    bVar7 = DAT_00e7f6;
  }
  else {
    bVar7 = knk_retard_adapt;
  }
  bVar6 = DAT_00e7f5;
  bVar4 = DAT_00e7f7;
  bVar5 = DAT_00e7f7;
  if (bVar6 == bVar5 || bVar6 < bVar4) {
    bVar6 = DAT_00e7f7;
  }
  else {
    bVar6 = DAT_00e7f5;
  }
  if (bVar7 <= bVar6) {
    bVar7 = bVar6;
  }
  knk_retard_limp = bVar7;
  uVar11 = 0;
  do {
    bVar7 = knk_limit_mask;
    if ((((byte)(1 << uVar11) & bVar7) == 0) && (uVar10 = DAT_00fd8c, (uVar10 & 0x200) == 0)) {
      if (((knk_oct_options & 0x20) == 0) && (uVar10 = DAT_00fd28, (uVar10 & 0x20) != 0)) {
        uVar8 = knk_retard_limp;
        bVar7 = lib_sub_u8_floor0(uVar8,DAT_109222);
        if (*(byte *)((uint3)(uVar11 + 0xe7f4 & 0x3fff) + 0x108000) < bVar7) {
          nv_write_u8_cs(uVar11 + 0xe7f4,bVar7);
          if (*(byte *)((uint3)((ushort)(local_10 + (uVar11 & 1)) & 0x3fff) + 0x108000) < bVar7) {
            *(byte *)((uint3)((ushort)(local_10 + (uVar11 & 1)) & 0x3fff) + 0x108000) = bVar7;
          }
        }
      }
      *(undefined1 *)((uint3)(uVar11 + 0xe145 & 0x3fff) + 0x108000) = 0;
      uVar10 = immo_status_word;
      if ((uVar10 & 1) == 0) {
        uVar8 = *(undefined1 *)((uint3)((ushort)(local_10 + (uVar11 & 1)) & 0x3fff) + 0x108000);
      }
      else {
        uVar8 = (&knk_retard_adapt)[uVar11];
      }
      bVar7 = sens_coolant;
      if (knk_apply_ect_min < bVar7) {
        (&knk_retard_applied)[uVar11] = (&knk_retard_fast)[uVar11];
        uVar10 = DAT_00fd28;
        if ((uVar10 & 0x10) == 0) {
          cVar9 = knk_oct_global_factor;
          uVar8 = lib_add_u8_sat((&knk_retard_applied)[uVar11],-0x80 - cVar9);
          (&knk_retard_applied)[uVar11] = uVar8;
        }
        else {
          uVar8 = lib_add_u8_sat((&knk_retard_applied)[uVar11],uVar8);
          (&knk_retard_applied)[uVar11] = uVar8;
        }
      }
      else {
        cVar9 = knk_oct_global_factor;
        (&knk_retard_applied)[uVar11] = -0x80 - cVar9;
      }
    }
    else {
      bVar7 = sens_coolant;
      if ((knk_apply_ect_min < bVar7) && (uVar10 = DAT_00fd28, (uVar10 & 0x10) != 0)) {
        cVar9 = knk_oct_map_lookup();
        uVar8 = lib_add_u8_sat(knk_fallback_retard,-0x80 - cVar9);
        (&knk_retard_applied)[uVar11] = uVar8;
      }
      else {
        cVar9 = knk_oct_map_lookup();
        (&knk_retard_applied)[uVar11] = -0x80 - cVar9;
      }
    }
    uVar11 = uVar11 + 1;
  } while (uVar11 < 4);
  uVar11 = DAT_00fd8c;
  if ((uVar11 & 0x200) != 0) {
    uVar11 = out_dash_src_flag;
    out_dash_src_flag = uVar11 & 0x7fff;
    uVar11 = DAT_00fd28;
    DAT_00fd28 = uVar11 & 0xfffe;
  }
  return;
}



//////// knk_adapt_multicyl_flag @ 12f444  size 44
// callers: 12e9ac 12eed2

/* [med/b26] FD2E.0 = >=2 cylinders with non-zero adaptive knock retard */

char knk_adapt_multicyl_flag(char param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = 0;
  uVar2 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = PSW;
  uVar2 = DAT_00fd28;
  if ((bool)((byte)((uVar1 & 0x40) >> 6) ^ (byte)((uVar2 & 0x20) >> 5))) {
    uVar2 = 0;
    do {
      param_1 = (&knk_retard_adapt)[uVar2];
      if (param_1 != '\0') {
        uVar3 = uVar3 + 1;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 4);
    if (1 < uVar3) {
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 | 0x20;
      return param_1;
    }
    uVar3 = DAT_00fd28;
    DAT_00fd28 = uVar3 & 0xffdf;
  }
  return param_1;
}



//////// knk_sensor_diag @ 12f470  size 554
// callers: 12e526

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
  
  uVar8 = DAT_00fd28;
  DAT_00fd28 = uVar8 & 0xfdff;
  uVar8 = fuel_cut_flags;
  if ((uVar8 & 2) == 0) {
    bVar2 = knk_cyl;
    if (bVar2 == DAT_109345) {
      uVar5 = knk_noise_filt;
      sVar9 = knk_integrator_adc;
      uVar8 = lib_lerp_u16(uVar5,sVar9 << 6,(ushort)DAT_109343 << 8);
      knk_noise_filt = uVar8;
      sVar9 = knk_integrator_adc;
      sVar9 = sVar9 - (uVar8 >> 6);
      if (sVar9 < 0) {
        sVar9 = -sVar9;
      }
      knk_noise_dev = sVar9;
      uVar7 = eng_speed_rpm32;
      uVar7 = lib_interp1d_u8_equidistant(0x1347,0x5dac,uVar7);
      uVar7 = lib_add_u8_s8_sat(uVar7,(short)(char)(((ushort)knk_signal_divisor -
                                                    (ushort)(byte)(&knk_cyl_gain)[DAT_109345]) *
                                                    (short)DAT_109350 >> 8));
      knk_noise_ref = uVar7;
      bVar2 = sens_coolant;
      if ((DAT_109340 < bVar2) && (bVar2 = load_map_rel, DAT_109342 < bVar2)) {
        uVar8 = DAT_00fd28;
        DAT_00fd28 = uVar8 | 0x200;
        bVar2 = eng_speed_rpm32;
        if (DAT_109341 < bVar2) {
          uVar8 = knk_integrator_adc;
          if (uVar8 < knk_diag_open_thr) {
            uVar8 = DAT_00fd28;
            DAT_00fd28 = uVar8 | 0x400;
          }
          else {
            uVar8 = DAT_00fd28;
            DAT_00fd28 = uVar8 & 0xfbff;
            knk_diag_dbnc_d = knk_diag_acc_init;
          }
        }
        else {
          knk_diag_dbnc_d = knk_diag_acc_init;
          knk_diag_acc = knk_diag_acc_init;
        }
        uVar7 = eng_speed_rpm32;
        lib_axis_search_u8_x(0x5dc5,uVar7);
        uVar10 = lib_interp1d_u16((short)&knk_diag_noise_curve);
        uVar8 = knk_noise_dev;
        uVar6 = knk_noise_dev;
        if (uVar10 == uVar6 || uVar10 < uVar8) {
          uVar8 = DAT_00fd28;
          DAT_00fd28 = uVar8 & 0xf7ff;
          knk_diag_dbnc_e = knk_diag_acc_init;
          cVar1 = knk_diag_ok_cnt;
          if (cVar1 != -1) {
            cVar1 = knk_diag_ok_cnt;
            knk_diag_ok_cnt = cVar1 + '\x01';
          }
        }
        else {
          uVar8 = DAT_00fd28;
          DAT_00fd28 = uVar8 | 0x800;
        }
        uVar8 = DAT_00fd28;
        if ((uVar8 & 0x1000) == 0) {
          knk_diag_acc = knk_diag_acc_init;
          cVar1 = knk_diag_dbnc_d;
          if (((cVar1 == '\0') && (bVar2 = eng_speed_rpm32, DAT_109341 < bVar2)) ||
             (cVar1 = knk_diag_dbnc_e, cVar1 == '\0')) {
            uVar8 = DAT_00fd28;
            DAT_00fd28 = uVar8 | 0x1000;
            uVar8 = DAT_00fd28;
            if ((uVar8 & 0x800) != 0) {
              knk_diag_ok_cnt = 0;
            }
          }
        }
        else {
          uVar8 = DAT_00fd28;
          if (((uVar8 & 0x400) == 0) && (bVar2 = knk_diag_ok_cnt, bVar2 != 0)) {
            cVar1 = knk_diag_acc;
            if (cVar1 == '\0') {
              bVar3 = knk_noise_ref;
              bVar4 = knk_noise_ref;
              if (bVar2 != bVar4 && bVar3 <= bVar2) {
                uVar8 = DAT_00fd28;
                DAT_00fd28 = uVar8 & 0xefff;
              }
              knk_diag_acc = knk_diag_acc_init;
              knk_diag_ok_cnt = 0;
            }
          }
          else {
            knk_diag_acc = knk_diag_acc_init;
            knk_diag_ok_cnt = 0;
          }
        }
      }
      else {
        knk_diag_dbnc_d = knk_diag_acc_init;
        knk_diag_dbnc_e = knk_diag_acc_init;
        knk_diag_acc = knk_diag_acc_init;
      }
    }
  }
  else {
    sVar9 = knk_integrator_adc;
    knk_noise_filt = sVar9 << 6;
    knk_diag_dbnc_d = knk_diag_acc_init;
    knk_diag_dbnc_e = knk_diag_acc_init;
    knk_diag_acc = knk_diag_acc_init;
  }
  uVar8 = ssc_req_mask;
  if ((uVar8 & 0x20) != 0) {
    uVar7 = knk_diag_e686;
    uVar7 = lib_add_u8_sat(uVar7,1);
    knk_diag_e686 = uVar7;
    uVar8 = ssc_req_mask;
    ssc_req_mask = uVar8 & 0xffdf;
  }
  uVar8 = DAT_00fd54;
  uVar5 = DAT_00fd28;
  if ((bool)((byte)((uVar8 & 0x80) >> 7) ^ ((byte)((ushort)uVar5 >> 8) & 0x20) >> 5)) {
    cVar1 = DAT_00e06c;
    if (cVar1 == '\0') {
      uVar5 = DAT_00fd28;
      uVar6 = DAT_00fd54;
      uVar8 = DAT_00fd28;
      DAT_00fd28 = uVar8 & 0xdfff | ((uVar6 & 0x80) >> 7) << 0xd;
      DAT_00e06c = knk_diag_acc_init;
    }
  }
  else {
    DAT_00e06c = knk_diag_acc_init;
  }
  uVar8 = DAT_00fd28;
  if ((uVar8 & 0x2000) == 0) {
    dtc2_set_clear_fault_simple(0,0x34);
  }
  else {
    dtc2_set_clear_fault_simple(1,0x34);
  }
  uVar8 = DAT_00fd28;
  if (((uVar8 & 0x400) == 0) && (uVar8 = DAT_00fd54, (uVar8 & 0x80) == 0)) {
    uVar8 = DAT_00fd28;
    DAT_00fd28 = uVar8 & 0xbfff;
  }
  else {
    uVar8 = DAT_00fd28;
    DAT_00fd28 = uVar8 | 0x4000;
  }
  uVar8 = DAT_00fd28;
  if (((uVar8 & 0x1000) == 0) && (uVar8 = DAT_00fd28, (uVar8 & 0x2000) == 0)) {
    uVar8 = DAT_00fd8c;
    if ((uVar8 & 0x200) != 0) {
      dtc2_set_clear_fault(0,6,0);
    }
  }
  else {
    dtc2_set_clear_fault(1,6,0);
  }
  return;
}



//////// lam_rear_adapt_save @ 12f69a  size 90
// callers: 12e992 12e9a6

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



//////// knk_oct_adapt_update @ 12f6f4  size 176
// callers: 12eed2

/* [med/e3_f] new E3 knock adaptation: per-cylinder step (cell select, restore/recover/learn
   E170[cyl], store E6FF cell, global factor E686/E174); called from knk_retard_control when cal
   0x0137.5 */

void knk_oct_adapt_update(byte param_1)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  knk_oct_cell_select(param_1);
  uVar3 = DAT_00fd28;
  if (((uVar3 & 1) == 0) ||
     (bVar2 = knk_oct_cell_changed, ((byte)(1 << (ushort)param_1) & bVar2) != 0)) {
    knk_oct_cyl_restore(param_1);
    *(undefined2 *)(&knk_oct_learn_timer + (uint3)param_1 * 2) = 0;
  }
  else {
    if (knk_cyl_hi_thr < (byte)(&knk_oct_fast_factor)[param_1]) {
      knk_oct_cyl_recover(param_1);
      *(undefined2 *)(&knk_oct_learn_timer + (uint3)param_1 * 2) = 0;
    }
    else {
      knk_oct_cyl_learn(param_1);
    }
    bVar2 = knk_oct_cell;
    (&knk_oct_cell_store)[(ushort)bVar2 + (ushort)param_1 * 4] = (&knk_oct_cyl_factor)[param_1];
  }
  uVar3 = out_dash_src_flag;
  if ((uVar3 & 0x8000) == 0) {
    uVar3 = DAT_00fd28;
    if ((uVar3 & 0x8000) == 0) {
      uVar1 = eng_speed_rpm32;
      lib_axis_search_u8_x((short)&knk_cyl_rpm_axis4,uVar1);
      uVar4 = lib_interp1d_u16((short)&knk_cyl_f798_reload);
      knk_oct_down_timer = uVar4;
      uVar4 = lib_interp1d_u16((short)&knk_cyl_f796_reload);
      knk_oct_up_timer = uVar4;
      uVar3 = DAT_00fd28;
      DAT_00fd28 = uVar3 | 0x8000;
    }
  }
  else {
    uVar3 = DAT_00fd28;
    DAT_00fd28 = uVar3 & 0x7fff;
    knk_oct_global_steps();
    knk_oct_global_update(param_1);
    knk_oct_global_limit();
  }
  knk_oct_global_factor();
  knk_oct_mean_calc();
  return;
}



//////// knk_oct_adapt_publish @ 12f7a4  size 22
// callers: 12f940 12f8e6 1391ee 12f7ba 12f828

/* [med/e3_f] F78E = E686 high byte, 0xFF if FD8C.9 (KWP LID 0xAA byte 12) */

void knk_oct_adapt_publish(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd8c;
  if ((uVar2 & 0x200) == 0) {
    uVar1 = knk_oct_global;
    kwp_lid_aa_byte12 = (char)((ushort)uVar1 >> 8);
    return;
  }
  kwp_lid_aa_byte12 = 0xff;
  return;
}



//////// knk_oct_adapt_reset @ 12f7ba  size 110
// callers: 12c5e8

/* [high/e3_f] knock adaptation module reset (init_modules_list2): E170[]=0x80, E174/E175=0x80,
   timers; E686=cal 0x2D52 if cal 0x0137.6 */

void knk_oct_adapt_reset(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  knk_oct_cell_changed = 0;
  knk_oct_cyl_mean = 0x80;
  knk_oct_global_factor = 0x80;
  uVar2 = eng_speed_rpm32;
  lib_axis_search_u8_x((short)&knk_cyl_rpm_axis4,uVar2);
  uVar3 = lib_interp1d_u16((short)&knk_cyl_f796_reload);
  knk_oct_up_timer = uVar3;
  uVar3 = lib_interp1d_u16((short)&knk_cyl_f798_reload);
  knk_oct_down_timer = uVar3;
  if ((knk_oct_options & 0x40) != 0) {
    knk_oct_global = knk_oct_global_default;
    knk_oct_adapt_publish();
  }
  uVar4 = 0;
  do {
    (&knk_oct_cyl_factor)[uVar4] = 0x80;
    (&knk_oct_cyl_state)[uVar4] = 0;
    bVar1 = (char)uVar4 + 1;
    uVar4 = (ushort)bVar1;
  } while (bVar1 < 4);
  return;
}



//////// knk_oct_adapt_keyon @ 12f828  size 190
// callers: 12c712

/* [med/e3_f] key-on: relax cells E6FF[16] toward 0x80 by cal 0x1479 (or reset if cal 0x0137.6),
   coolant scaling of E686 (cal 0x1476/0x1477/0x1482/0x1483) */

void knk_oct_adapt_keyon(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  if ((knk_oct_options & 0x40) == 0) {
    uVar6 = 0;
    do {
      uVar5 = 0;
      do {
        uVar2 = uVar5 + uVar6 * 4 + 0xe6ff;
        uVar3 = lib_add_u8_sat(DAT_109479,*(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x108000));
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x108000) = uVar3;
        if (0x80 < *(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000)) {
          *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x108000) = 0x80;
        }
        bVar1 = (char)uVar5 + 1;
        uVar5 = (ushort)bVar1;
      } while (bVar1 < 4);
      bVar1 = (char)uVar6 + 1;
      uVar6 = (ushort)bVar1;
    } while (bVar1 < 4);
  }
  else {
    uVar6 = 0;
    do {
      uVar5 = 0;
      do {
        (&knk_oct_cell_store)[uVar5 + uVar6 * 4] = 0x80;
        bVar1 = (char)uVar5 + 1;
        uVar5 = (ushort)bVar1;
      } while (bVar1 < 4);
      bVar1 = (char)uVar6 + 1;
      uVar6 = (ushort)bVar1;
    } while (bVar1 < 4);
  }
  bVar1 = sens_coolant;
  if (bVar1 < DAT_109483) {
    uVar4 = knk_oct_global;
    uVar4 = lib_mul_u16_q8_sat_b(uVar4,(ushort)DAT_109476 << 1);
    knk_oct_global = uVar4;
    knk_oct_adapt_publish();
  }
  else {
    bVar1 = sens_coolant;
    if (DAT_109482 < bVar1) {
      uVar4 = knk_oct_global;
      uVar4 = lib_mul_u16_q8_sat_b(uVar4,(ushort)DAT_109477 << 1);
      knk_oct_global = uVar4;
      knk_oct_adapt_publish();
    }
  }
  return;
}



//////// knk_oct_adapt_init @ 12f8e6  size 90
// callers: 12c516 12e992

/* [high/e3_f] knock adaptation module init (init_modules_list1, knk_adapt_store_wrap); replaces
   wrong port name obd_m01_pid20_case */

void knk_oct_adapt_init(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  knk_oct_cell = 0;
  knk_oct_cell_changed = 0;
  knk_oct_cyl_mean = 0x80;
  uVar4 = 0;
  do {
    (&knk_oct_cyl_factor)[uVar4] = 0x80;
    (&knk_oct_cyl_state)[uVar4] = 0;
    bVar1 = (char)uVar4 + 1;
    uVar4 = (ushort)bVar1;
  } while (bVar1 < 4);
  uVar4 = DAT_00fd28;
  DAT_00fd28 = uVar4 & 0x7fff;
  uVar2 = eng_speed_rpm32;
  lib_axis_search_u8_x((short)&knk_cyl_rpm_axis4,uVar2);
  uVar3 = lib_interp1d_u16((short)&knk_cyl_f796_reload);
  knk_oct_up_timer = uVar3;
  uVar3 = lib_interp1d_u16((short)&knk_cyl_f798_reload);
  knk_oct_down_timer = uVar3;
  knk_oct_adapt_publish();
  return;
}



//////// knk_oct_adapt_clear @ 12f940  size 54
// callers: 12eabe

/* [high/e3_f] clear learned values: E686=cal 0x2D52, E6FF[16]=0x80 (from knk_adapt_reset when cal
   0x0137.5) */

void knk_oct_adapt_clear(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  knk_oct_global = knk_oct_global_default;
  knk_oct_adapt_publish();
  uVar2 = 0;
  do {
    uVar3 = 0;
    do {
      (&knk_oct_cell_store)[uVar3 + uVar2 * 4] = 0x80;
      bVar1 = (char)uVar3 + 1;
      uVar3 = (ushort)bVar1;
    } while (bVar1 < 4);
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 4);
  return;
}



//////// knk_oct_map_lookup @ 12f976  size 26
// callers: 12fdcc 12eed2

/* [high/e3_f] 2-D map cal 0x13B1 over saved rpm axis x MAP (prog axis 0x5DC5); replaces wrong port
   name out_main_relay_hold */

void knk_oct_map_lookup(void)

{
  undefined1 uVar1;
  
  lib_axis_save_x();
  uVar1 = sens_map;
  lib_axis_search_u8_y(0x5dc5,uVar1);
  lib_interp2d_u8((short)&knk_oct_weight_map);
  return;
}



//////// knk_oct_cell_select @ 12f990  size 76
// callers: 12f6f4

/* [med/e3_f] cell F78F = idx(rpm, axis 0x1360)*2 + idx(MAP, axis 0x1363); marks cell change in F790
   bit cyl, last cell E17A[cyl] */

void knk_oct_cell_select(ushort param_1)

{
  ushort uVar1;
  undefined1 uVar2;
  char cVar3;
  char cVar4;
  byte bVar5;
  
  uVar2 = eng_speed_rpm32;
  lib_axis_search_u8_noint((short)&knk_cyl_zone_rpm_axis,uVar2);
  uVar2 = sens_map;
  lib_axis_search_u8_noint_y((short)&knk_cyl_zone_map_axis,uVar2);
  cVar4 = lib_axis_idx_x;
  cVar3 = lib_axis_idx_y;
  knk_oct_cell = cVar4 * '\x02' + cVar3;
  uVar1 = (param_1 & 0xff) + 0xe17a;
  cVar3 = knk_oct_cell;
  if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x108000) != cVar3) {
    bVar5 = knk_oct_cell_changed;
    knk_oct_cell_changed = bVar5 | (byte)(1 << (param_1 & 0xff));
    uVar2 = knk_oct_cell;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = uVar2;
  }
  return;
}



//////// knk_oct_cyl_recover @ 12f9dc  size 128
// callers: 12f6f4

/* [med/e3_f] low-retard cylinder: after timer F7A2[cyl] reaches curve 0x2D12, E170[cyl] += curve
   0x1379 (cap 0x80) */

void knk_oct_cyl_recover(ushort param_1)

{
  ushort uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar1 = (param_1 & 0xff) * 2 - 0x85e;
  *(short *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
       *(short *)((uint3)(uVar1 & 0x3fff) + 0x108000) + 1;
  uVar2 = eng_speed_rpm32;
  lib_axis_search_u8_x((short)&knk_cyl_rpm_axis8,uVar2);
  (&knk_oct_cyl_state)[param_1 & 0xff] = 3;
  uVar3 = lib_interp1d_u16((short)&knk_cyl_inc_cnt_thr);
  if (uVar3 <= *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000)) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
    uVar2 = lib_interp1d_u8((short)&knk_cyl_inc_curve);
    uVar2 = lib_add_u8_sat(uVar2,*(undefined1 *)
                                  ((uint3)((param_1 & 0xff) + 0xe170 & 0x3fff) + 0x108000));
    *(undefined1 *)((uint3)((param_1 & 0xff) + 0xe170 & 0x3fff) + 0x108000) = uVar2;
    if (0x80 < (byte)(&knk_oct_cyl_factor)[param_1 & 0xff]) {
      (&knk_oct_cyl_factor)[param_1 & 0xff] = 0x80;
    }
  }
  return;
}



//////// knk_oct_cyl_learn @ 12fa5c  size 310
// callers: 12f6f4

/* [med/e3_f] knocking cylinder: E170[cyl] -= curve 0x1381/0x1389 vs threshold map 0x1391, floor cal
   0x147C, timer F79A[cyl] vs curve 0x2D22 */

void knk_oct_cyl_learn(ushort param_1)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  
  uVar1 = (param_1 & 0xff) * 2;
  *(undefined2 *)(&knk_oct_recover_timer + uVar1) = 0;
  uVar3 = eng_speed_rpm32;
  lib_axis_search_u8_x((short)&knk_cyl_rpm_axis8,uVar3);
  uVar3 = sens_map;
  lib_axis_search_u8_y((short)&knk_cyl_thr_map_axis,uVar3);
  cVar2 = lib_sub_u8_to_s8_sat(knk_cyl_thr_offset,0x80);
  uVar3 = lib_interp2d_u8((short)&knk_oct_learn_thr_map);
  bVar4 = lib_add_u8_s8_sat(uVar3,(short)cVar2);
  if ((*(byte *)((uint3)((param_1 & 0xff) + 0xe149 & 0x3fff) + 0x108000) < bVar4) &&
     (bVar4 < knk_cyl_hi_thr)) {
    cVar2 = lib_sub_u8_to_s8_sat(bVar4,0x80);
    bVar4 = lib_add_u8_s8_sat(DAT_10947e,(short)cVar2);
    if (0x80 < bVar4) {
      bVar4 = 0x80;
    }
    uVar3 = eng_speed_rpm32;
    lib_axis_search_u8_x((short)&knk_cyl_rpm_axis8,uVar3);
    if ((byte)(&knk_oct_fast_factor)[param_1 & 0xff] < bVar4) {
      uVar3 = lib_interp1d_u8((short)&knk_cyl_dec_curve_a);
      (&knk_oct_cyl_state)[param_1 & 0xff] = 2;
    }
    else {
      uVar3 = lib_interp1d_u8((short)&knk_cyl_dec_curve_b);
      (&knk_oct_cyl_state)[param_1 & 0xff] = 1;
    }
    bVar4 = lib_sub_u8_floor0(*(undefined1 *)
                               ((uint3)((param_1 & 0xff) + 0xe170 & 0x3fff) + 0x108000),uVar3);
    if (bVar4 < knk_cyl_floor) {
      (&knk_oct_cyl_factor)[param_1 & 0xff] = knk_cyl_floor;
    }
    else {
      uVar5 = lib_interp1d_u16((short)&knk_cyl_dec_cnt_thr);
      uVar1 = uVar1 - 0x866;
      if (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) < uVar5) {
        *(short *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(short *)((uint3)(uVar1 & 0x3fff) + 0x108000) + 1;
      }
      else {
        uVar3 = lib_sub_u8_floor0((&knk_oct_cyl_factor)[param_1 & 0xff],uVar3);
        (&knk_oct_cyl_factor)[param_1 & 0xff] = uVar3;
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
      }
    }
  }
  else {
    (&knk_oct_cyl_state)[param_1 & 0xff] = 4;
    *(undefined2 *)(&knk_oct_learn_timer + uVar1) = 0;
  }
  return;
}



//////// knk_oct_cyl_restore @ 12fb92  size 318
// callers: 12f6f4

/* [med/e3_f] blend E170[cyl] with stored cell E6FF[F78F+cyl*4] (cal 0x1478/0x147A/0x147B),
   write-back to cell */

void knk_oct_cyl_restore(ushort param_1)

{
  byte *pbVar1;
  byte bVar2;
  ushort uVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  
  (&knk_oct_cyl_state)[param_1 & 0xff] = 0;
  bVar6 = eng_speed_rpm32;
  if ((bVar6 < DAT_109361) || (bVar6 = sens_map, bVar6 < DAT_109364)) {
    bVar6 = 0x80;
  }
  else {
    bVar6 = knk_oct_cell;
    bVar6 = (&knk_oct_cell_store)[(ushort)bVar6 + (param_1 & 0xff) * 4];
  }
  pbVar1 = (byte *)((param_1 & 0xff) + 0xe170);
  if (bVar6 == *pbVar1 || bVar6 < *pbVar1) {
    cVar4 = lib_sub_u8_to_s8_sat((&knk_oct_cyl_factor)[param_1 & 0xff],0x80);
    bVar5 = lib_add_u8_s8_sat(DAT_109478,(short)cVar4);
    if (0x80 < bVar5) {
      bVar5 = 0x80;
    }
    uVar3 = DAT_00fd28;
    if ((((uVar3 & 1) != 0) && (bVar6 < bVar5)) &&
       (bVar2 = knk_oct_cell_changed, ((byte)(1 << (param_1 & 0xff)) & bVar2) != 0)) {
      bVar2 = knk_oct_cell;
      (&knk_oct_cell_store)[(ushort)bVar2 + (param_1 & 0xff) * 4] = bVar5;
    }
    cVar4 = lib_sub_u8_to_s8_sat((&knk_oct_cyl_factor)[param_1 & 0xff],0x80);
    bVar5 = lib_add_u8_s8_sat(DAT_10947a,(short)cVar4);
    if (0x80 < bVar5) {
      bVar5 = 0x80;
    }
    if (bVar5 < bVar6) {
      (&knk_oct_cyl_factor)[param_1 & 0xff] = bVar6;
      bVar6 = knk_oct_cell_changed;
      knk_oct_cell_changed = bVar6 & ~(byte)(1 << (param_1 & 0xff));
    }
    else {
      (&knk_oct_cyl_factor)[param_1 & 0xff] = bVar5;
    }
  }
  else {
    cVar4 = lib_sub_u8_to_s8_sat((&knk_oct_cyl_factor)[param_1 & 0xff],DAT_10947b);
    bVar5 = lib_add_u8_s8_sat(0x80,(short)cVar4);
    if (0x80 < bVar5) {
      bVar5 = 0x80;
    }
    if (bVar5 < bVar6) {
      (&knk_oct_cyl_factor)[param_1 & 0xff] = bVar5;
    }
    else {
      (&knk_oct_cyl_factor)[param_1 & 0xff] = bVar6;
      bVar6 = knk_oct_cell_changed;
      knk_oct_cell_changed = bVar6 & ~(byte)(1 << (param_1 & 0xff));
    }
  }
  return;
}



//////// knk_oct_global_steps @ 12fcd0  size 84
// callers: 12f6f4

/* [high/e3_f] global step sizes F794/F792 = curves 0x2D3A/0x2D32 (rpm) / cal 0x1475 */

ushort knk_oct_global_steps(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  if (knk_cyl_step_div == 0) {
    knk_oct_step_down = 0xffff;
    knk_oct_step_up = 0xffff;
    return 0;
  }
  uVar1 = eng_speed_rpm32;
  lib_axis_search_u8_x((short)&knk_cyl_rpm_axis4,uVar1);
  uVar2 = lib_interp1d_u16((short)&knk_cyl_e686_inc_step);
  knk_oct_step_up = uVar2 / knk_cyl_step_div;
  uVar2 = lib_interp1d_u16((short)&knk_cyl_e686_dec_step);
  knk_oct_step_down = uVar2 / knk_cyl_step_div;
  return uVar2 / knk_cyl_step_div;
}



//////// knk_oct_global_update @ 12fd24  size 168
// callers: 12f6f4

/* [med/e3_f] E686 up by F794 when mean E175 < cal 0x1480, down by F792 when > cal 0x1481, paced by
   F796/F798 */

short knk_oct_global_update(char param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  undefined2 uVar5;
  short sVar6;
  
  uVar2 = eng_speed_rpm32;
  lib_axis_search_u8_x((short)&knk_cyl_rpm_axis4,uVar2);
  bVar1 = knk_oct_cyl_mean;
  if (bVar1 < DAT_109480) {
    sVar6 = knk_oct_up_timer;
    if (sVar6 == 0) {
      uVar5 = knk_oct_global;
      uVar3 = knk_oct_step_up;
      uVar5 = lib_add_u16_sat(uVar5,uVar3);
      knk_oct_global = uVar5;
      uVar5 = lib_interp1d_u16((short)&knk_cyl_f796_reload);
      knk_oct_up_timer = uVar5;
    }
    else if (param_1 == '\0') {
      sVar6 = knk_oct_up_timer;
      knk_oct_up_timer = sVar6 + -1;
    }
    sVar6 = lib_interp1d_u16((short)&knk_cyl_f798_reload);
    knk_oct_down_timer = sVar6;
  }
  else {
    uVar5 = lib_interp1d_u16((short)&knk_cyl_f796_reload);
    knk_oct_up_timer = uVar5;
    bVar1 = knk_oct_cyl_mean;
    if (DAT_109481 < bVar1) {
      sVar6 = knk_oct_down_timer;
      if (sVar6 == 0) {
        uVar5 = knk_oct_global;
        uVar3 = knk_oct_step_down;
        uVar5 = lib_sub_u16_floor0(uVar5,uVar3);
        knk_oct_global = uVar5;
        sVar6 = lib_interp1d_u16((short)&knk_cyl_f798_reload);
        knk_oct_down_timer = sVar6;
      }
      else if (param_1 == '\0') {
        sVar4 = knk_oct_down_timer;
        knk_oct_down_timer = sVar4 + -1;
      }
    }
    else {
      sVar6 = lib_interp1d_u16((short)&knk_cyl_f798_reload);
      knk_oct_down_timer = sVar6;
    }
  }
  return sVar6;
}



//////// knk_oct_global_factor @ 12fdcc  size 98
// callers: 12f6f4

/* [med/e3_f] E174 = min(0x80, 0x80 + (map 0x13B1 - 0x80)*E686/0x10000) */

void knk_oct_global_factor(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined2 uVar3;
  
  uVar1 = knk_oct_map_lookup();
  lib_sub_u16_to_s16_sat(uVar1,0x80);
  uVar3 = knk_oct_global;
  lib_mul32();
  uVar3 = lib_div_s32();
  bVar2 = lib_add_u16_s16_sat(0x80,uVar3);
  if (bVar2 < 0x81) {
    knk_oct_global_factor = bVar2;
  }
  else {
    knk_oct_global_factor = 0x80;
  }
  return;
}



//////// knk_oct_global_limit @ 12fe2e  size 52
// callers: 12f6f4

/* [high/e3_f] E686 <= map 0x1465(coolant, fuel_charge_temp)*256 */

void knk_oct_global_limit(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  
  uVar1 = sens_coolant;
  lib_axis_search_u8_x((short)&knk_cyl_lim_clt_axis,uVar1);
  uVar1 = fuel_charge_temp;
  lib_axis_search_u8_y((short)&knk_cyl_lim_tchg_axis,uVar1);
  bVar3 = lib_interp2d_u8((short)&knk_oct_global_limit_map);
  uVar2 = knk_oct_global;
  if ((ushort)bVar3 * 0x100 < uVar2) {
    knk_oct_global = (ushort)bVar3 * 0x100;
  }
  return;
}



//////// knk_oct_mean_calc @ 12fe62  size 44
// callers: 12f6f4

/* [high/e3_f] E175 = mean of E170[0..3] */

void knk_oct_mean_calc(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = 0;
  uVar2 = 0;
  do {
    uVar3 = lib_add_u16_sat(uVar3,(&knk_oct_cyl_factor)[uVar2]);
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 4);
  knk_oct_cyl_mean = (char)(uVar3 >> 2);
  return;
}



//////// mil_lamp_timer_arm @ 12fe8e  size 18
// callers: 12c3ca

/* [final/zz_resolved] load lamp request counters E015/E016 from cal 0x1732 (MIL/lamp state logic;
   formerly read as alt-ignition mode) */

void mil_lamp_timer_arm(void)

{
  mil_lamp_cnt_a = ign_altmode_arm_count;
  mil_lamp_cnt_b = ign_altmode_arm_count;
  return;
}



//////// mil_lamp_output_gate @ 12fea0  size 18
// callers: 13951c

/* [final/zz_resolved] if cal 0x0150 bit 0 clear run mil_lamp_output, else set FD36.2 */

byte mil_lamp_output_gate(void)

{
  ushort uVar1;
  byte bVar2;
  
  if ((ign_fixed_adv_override_opt & 1) == 0) {
    bVar2 = mil_lamp_output();
    return bVar2;
  }
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 | 0x100;
  return ign_fixed_adv_override_opt & 1;
}



//////// mil_lamp_state_calc @ 12feb2  size 74
// callers: 12abaa

/* [final/zz_resolved] lamp state F68E (0 off / 1 steady / 2 flashing) from E015/E016/E438/FD3E;
   FDB6.9 / FD6C.10 most likely the MIL */

ushort mil_lamp_state_calc(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 in_r4;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar3 = CONCAT11((char)((ushort)in_r4 >> 8),cfg_opt_013b) & 0xff40;
  if ((cfg_opt_013b & 0x40) == 0) {
    ign_altmode_state = 0;
    return uVar3;
  }
  cVar1 = mil_lamp_cnt_b;
  uVar3 = CONCAT11((char)(uVar3 >> 8),cVar1);
  if ((cVar1 != '\0') && (uVar3 = crank_rpm_word, uVar3 < ign_altmode_time_thresh)) {
    ign_altmode_state = 1;
    return CONCAT11((char)(uVar3 >> 8),1);
  }
  mil_lamp_cnt_b = 0;
  uVar2 = DAT_00fd3a;
  uVar4 = (undefined1)(uVar3 >> 8);
  if ((uVar2 & 1) != 0) {
    ign_altmode_state = 2;
    return CONCAT11(uVar4,2);
  }
  uVar2 = diag_status_word2;
  if ((uVar2 & 0x8000) == 0) {
    ign_altmode_state = 0;
    return uVar3;
  }
  ign_altmode_state = 1;
  return CONCAT11(uVar4,1);
}



//////// mil_lamp_output @ 12fefc  size 170
// callers: 12fea0

/* [final/zz_resolved] on/off driver for out_driver_image bit 9 (FDB6.9), likely the MIL; enabled in
   E3 by cal 0x013B bit 6 */

void mil_lamp_output(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 & 0xfbff;
  }
  else if ((cfg_opt_013b & 0x40) == 0) {
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 & 0xfbff;
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 | 0x100;
  }
  else {
    cVar1 = mil_lamp_cnt_a;
    if ((cVar1 == '\0') || (uVar2 = crank_rpm_word, ign_altmode_time_thresh <= uVar2)) {
      uVar2 = diag_lamp_status;
      diag_lamp_status = uVar2 & 0xfbff;
      uVar2 = DAT_00fd3a;
      if ((uVar2 & 1) == 0) {
        uVar2 = DAT_00fd30;
        DAT_00fd30 = uVar2 | 0x100;
        uVar2 = diag_status_word2;
        if ((uVar2 & 0x8000) == 0) {
          uVar2 = diag_lamp_status;
          diag_lamp_status = uVar2 & 0xfbff;
        }
        else {
          uVar2 = diag_lamp_status;
          diag_lamp_status = uVar2 | 0x400;
        }
      }
      else {
        uVar2 = DAT_00fd30;
        if ((uVar2 & 0x100) == 0) {
          uVar2 = DAT_00fd30;
          if ((uVar2 & 0x200) == 0) {
            cVar1 = ign_altmode_dbnc;
            if (cVar1 == '\0') {
              ign_altmode_dbnc = 3;
              uVar2 = DAT_00fd30;
              DAT_00fd30 = uVar2 | 0x200;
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
              uVar2 = DAT_00fd30;
              DAT_00fd30 = uVar2 & 0xfdff;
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
          uVar2 = DAT_00fd30;
          DAT_00fd30 = uVar2 & 0xfeff;
          ign_altmode_dbnc = 3;
          uVar2 = DAT_00fd30;
          DAT_00fd30 = uVar2 | 0x200;
          uVar2 = diag_lamp_status;
          diag_lamp_status = uVar2 | 0x400;
        }
      }
    }
    else {
      uVar2 = diag_lamp_status;
      diag_lamp_status = uVar2 | 0x400;
      uVar2 = DAT_00fd30;
      DAT_00fd30 = uVar2 | 0x100;
    }
  }
  uVar2 = DAT_00fd32;
  if ((uVar2 & 0x200) == 0) {
    uVar2 = diag_lamp_status;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = DAT_00fd5a;
      DAT_00fd5a = uVar2 & 0xfeff;
      uVar2 = DAT_00fd5a;
      if ((uVar2 & 0x80) == 0) {
        uVar2 = out_diag_state_a;
        out_diag_state_a = uVar2 & 0xfdff;
      }
    }
    else {
      uVar2 = DAT_00fd5a;
      DAT_00fd5a = uVar2 | 0x100;
      uVar2 = DAT_00fd5a;
      if ((uVar2 & 0x80) == 0) {
        uVar2 = out_diag_state_a;
        out_diag_state_a = uVar2 | 0x200;
        return;
      }
    }
  }
  return;
}



//////// out_stage_fdb0_3 @ 12ffa6  size 28
// callers: 138526 1387ac

/* [low/b26] generic output stage to FDB0.3, request FD70.11, gate FD36.14, shadow FD60 */

void out_stage_fdb0_3(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  if ((uVar1 & 0x10) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x800) == 0) {
      uVar1 = DAT_00fd5c;
      DAT_00fd5c = uVar1 & 0xfffb;
      uVar1 = DAT_00fd5c;
      if ((uVar1 & 2) == 0) {
        uVar1 = DAT_00fdb2;
        DAT_00fdb2 = uVar1 & 0xfff7;
      }
    }
    else {
      uVar1 = DAT_00fd5c;
      DAT_00fd5c = uVar1 | 4;
      uVar1 = DAT_00fd5c;
      if ((uVar1 & 2) == 0) {
        uVar1 = DAT_00fdb2;
        DAT_00fdb2 = uVar1 | 8;
        return;
      }
    }
  }
  return;
}



//////// out_stage_fdb0_2 @ 12ffc2  size 28
// callers: 13c35a 13c390

/* [low/b26] generic output stage to FDB0.2, request FD72.13, gate FD38.6, shadow FD60 */

void out_stage_fdb0_2(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = DAT_00fd6e;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = DAT_00fd5c;
      DAT_00fd5c = uVar1 & 0xffef;
      uVar1 = DAT_00fd5c;
      if ((uVar1 & 8) == 0) {
        uVar1 = DAT_00fdb2;
        DAT_00fdb2 = uVar1 & 0xfffb;
      }
    }
    else {
      uVar1 = DAT_00fd5c;
      DAT_00fd5c = uVar1 | 0x10;
      uVar1 = DAT_00fd5c;
      if ((uVar1 & 8) == 0) {
        uVar1 = DAT_00fdb2;
        DAT_00fdb2 = uVar1 | 4;
        return;
      }
    }
  }
  return;
}



//////// hw_init_os_tick_cc26 @ 12ffde  size 24
// callers: 11858e

/* [high/e3_f] OS tick compare setup (E2 0x13DCEA, byte-identical, moved), called from init_main at
   0x1185AC */

void hw_init_os_tick_cc26(void)

{
  short sVar1;
  ushort uVar2;
  
  CC26IC = 0x5b;
  uVar2 = CCM6;
  CCM6 = uVar2 & 0xf0ff | 0xd00;
  sVar1 = T1;
  CC26 = sVar1 + 0xfa;
  return;
}



//////// os_stub_ret_a @ 12fff6  size 2
// callers: 

/* [high/b38] empty stub (RET), function-pointer-table placeholder */

void os_stub_ret_a(void)

{
  return;
}



//////// stub_ret0_12fff8 @ 12fff8  size 4
// callers: 

/* [high/e3_f] unreferenced movb RL4,#0; rets; replaces wrong port name pwr_relay_mode_set */

undefined1 stub_ret0_12fff8(void)

{
  return 0;
}


