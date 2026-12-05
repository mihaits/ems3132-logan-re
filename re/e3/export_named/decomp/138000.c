
//////// lib_cyl_portmask_const @ 1381b8  size 30
// callers: 

/* [low/b31] [low/lib] returns 0xFD (idx 0/1) or 0xFB (else); unreferenced dead code */

undefined2 lib_cyl_portmask_const(char param_1)

{
  if (param_1 == '\0') {
    return 0xfd;
  }
  if (param_1 == '\x01') {
    return 0xfd;
  }
  return 0xfb;
}



//////// cool_sm_reset @ 1381d6  size 22
// callers: 137ee8 137eee 137ee2 137ef4

/* [high/b31] [high/out] reset cool_output_ramp_sm (E1F1,E4E4,E1F2,E4E8,FD46.7/.8) */

void cool_sm_reset(void)

{
  ushort uVar1;
  
  idle_up_e1f1 = 0;
  cool_out_duty = 0;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfff7;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xffef;
  ign_idle_adv_sub = 0;
  cool_ramp_state = 0;
  return;
}



//////// pwr_relay_mode_init @ 1381ec  size 12
// callers: 12c516

/* [high/e3_f] E059=0, out_main_relay_hold(1) (E2 0x12FEF4, byte compare); replaces wrong port name
   restart_coolant_capture_deferred */

void pwr_relay_mode_init(void)

{
  pwr_shutdown_hold = 0;
  out_main_relay_hold(1);
  return;
}



//////// out_main_relay_hold @ 1381f8  size 14
// callers: 1287de 1381ec

/* [high/e3_f] forwards to out_main_relay_hold_drive 0x11FFD8 (E2 0x12FF00); replaces wrong port
   name restart_counter_init */

void out_main_relay_hold(undefined1 param_1)

{
  out_main_relay_hold_drive(param_1);
  return;
}



//////// pwr_relay_mode_set @ 138206  size 8
// callers: 1287de 1286f6

/* [med/e3_f] E059 = param (E2 0x12FF0E); replaces wrong port name restart_mode_select */

void pwr_relay_mode_set(undefined1 param_1)

{
  pwr_shutdown_hold = param_1;
  return;
}



//////// diag_event_counter_bump @ 13820e  size 92
// callers: 121fce 12c742 13833a 12c71c 13dd06 121fd8 125954 121834 13827a 12c8c6 13dbe6 1211c4 13b534 121fe2 132b66 12a3bc 125942 13b542 13dcca 12ac1e 132c12

/* [med/b26] inc/dec saturating diag counters E1F7/E1F8 by param; else bump bad-param sentinel E58A
    */

void diag_event_counter_bump(short param_1)

{
  short sVar1;
  undefined1 uVar2;
  
  if (param_1 == 0) {
    uVar2 = pwr_cycle_counter;
    uVar2 = lib_add_u8_sat(uVar2,1);
    pwr_cycle_counter = uVar2;
  }
  else if (param_1 == 1) {
    uVar2 = pwr_cycle_counter;
    uVar2 = lib_sub_u8_floor0(uVar2,1,1);
    pwr_cycle_counter = uVar2;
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



//////// restart_coolant_capture_deferred @ 13826a  size 16
// callers: 12c516

/* [high/e3_f] if FD42.8: E768 = coolant E253, clear FD42.8 (E2 0x13778C); replaces wrong port name
   crank_phase_state_reset */

void restart_coolant_capture_deferred(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = fuel_start_flags;
  if ((uVar2 & 0x100) != 0) {
    uVar1 = sens_coolant;
    sens_coolant_at_restart = uVar1;
    uVar2 = fuel_start_flags;
    fuel_start_flags = uVar2 & 0xfeff;
  }
  return;
}



//////// restart_counter_init @ 13827a  size 16
// callers: 12c4ac

/* [high/e3_f] E2 0x13779C, called by os_worker_list_b */

void restart_counter_init(void)

{
  ushort uVar1;
  
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfdff;
  uVar1 = fuel_start_flags;
  if ((uVar1 & 0x80) == 0) {
    diag_event_counter_bump(0);
    uVar1 = fuel_start_flags;
    fuel_start_flags = uVar1 | 0x80;
  }
  return;
}



//////// restart_mode_select @ 13828a  size 12
// callers: 12c5de

/* [high/e3_f] E2 0x1377AC, called by os_wrap_128ada_1377ac */

void restart_mode_select(void)

{
  ushort uVar1;
  
  uVar1 = fuel_start_flags;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 | 0x4000;
    return;
  }
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 | 0x200;
  return;
}



//////// restart_factor_arm @ 138296  size 20
// callers: 12c5e8

/* [med/b31] [med/fuel] arm restart factor; clear FD46.10, run fuel_restart_factor, E1FA=cal 0x1CC4
    */

void restart_factor_arm(void)

{
  ushort uVar1;
  
  uVar1 = fuel_start_flags;
  if ((uVar1 & 0x200) == 0) {
    uVar1 = fuel_start_flags;
    fuel_start_flags = uVar1 & 0xffbf;
    fuel_restart_factor();
  }
  restart_fuel_tick = restart_tick_reload_dflt;
  return;
}



//////// restart_state_reset @ 1382aa  size 34
// callers: 138da6

/* [high/b31] [high/fuel] reset restart state; E6BF/E6C0=0xFF, capture E6BE or request deferred */

void restart_state_reset(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = dtc_ff_control_word;
  dtc_ff_control_word = uVar2 & 0xbfff;
  uVar2 = dtc_ff_control_word;
  dtc_ff_control_word = uVar2 & 0xdfff;
  restart_fuel_counter = 0xff;
  restart_fuel_base = 0xff;
  uVar2 = fuel_start_flags;
  if (((uVar2 & 0x4000) == 0) && (uVar2 = DAT_00fd54, (uVar2 & 4) == 0)) {
    uVar1 = sens_coolant;
    sens_coolant_at_restart = uVar1;
    return;
  }
  uVar2 = fuel_start_flags;
  fuel_start_flags = uVar2 | 0x100;
  return;
}



//////// restart_fuel_decay_tdc @ 1382cc  size 110
// callers: 139148

/* [med/b31] [med/fuel] per-TDC restart-fuel E1FB decay via curve 0x1CC6 */

void restart_fuel_decay_tdc(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  short sVar4;
  
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x80) != 0) {
    uVar2 = fuel_cut_flags;
    if ((uVar2 & 2) == 0) {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 & 0xbfff;
      bVar1 = restart_fuel_counter;
      if (bVar1 < 0x81) {
        uVar3 = restart_tick_reload_lo;
      }
      else {
        uVar3 = restart_tick_reload_hi;
      }
      restart_counter_tick(uVar3);
      uVar2 = dtc_ff_control_word;
      if ((((uVar2 & 0x2000) == 0) || (uVar2 = DAT_00fd8c, (uVar2 & 0x800) != 0)) ||
         (bVar1 = sens_coolant, restart_coolant_limit < bVar1)) {
        restart_fuel_value = 0xff;
        uVar2 = dtc_ff_control_word;
        dtc_ff_control_word = uVar2 & 0xdfff;
        return;
      }
      uVar3 = restart_fuel_counter;
      sVar4 = lib_interp1d_u8_equidistant((short)&fuel_restart_factor_curve,0x5dac,uVar3);
      uVar3 = restart_fuel_base;
      uVar3 = lib_lerp_u16(uVar3,0xff,sVar4 << 8);
      restart_fuel_value = uVar3;
      return;
    }
    restart_fuel_tick = restart_tick_reload_lo;
  }
  return;
}



//////// restart_fuel_manage_slow @ 13833a  size 70
// callers: 13956a

/* [med/b31] [med/fuel] 256ms restart-fuel manager, immo gated */

void restart_fuel_manage_slow(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = immo_status_word;
  if ((uVar3 & 0x8000) == 0) {
    uVar3 = fuel_start_flags;
    if ((uVar3 & 0x200) == 0) {
      fuel_restart_factor();
    }
    else {
      restart_counter_tick(restart_tick_reload_dflt);
    }
    uVar3 = eng_throttle_flags;
    if (((uVar3 & 0x80) == 0) &&
       (((bVar2 = restart_fuel_counter, restart_counter_end < bVar2 ||
         (uVar3 = dtc_ff_control_word, (uVar3 & 0x2000) == 0)) &&
        (uVar3 = fuel_start_flags, (uVar3 & 0x80) != 0)))) {
      diag_event_counter_bump(1);
      uVar3 = fuel_start_flags;
      fuel_start_flags = uVar3 & 0xff7f;
      return;
    }
  }
  else {
    uVar3 = fuel_start_flags;
    fuel_start_flags = uVar3 & 0xfdff;
    uVar3 = fuel_start_flags;
    if ((uVar3 & 0x40) == 0) {
      uVar1 = sens_coolant;
      sens_coolant_at_restart = uVar1;
    }
  }
  return;
}



//////// restart_fuel_update_4ms @ 138380  size 212
// callers: 139276

/* [med/b31] [med/fuel] 4ms restart enrichment E1FB from coolant curve 0x1CD4 + lerp */

void restart_fuel_update_4ms(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  uVar4 = fuel_cut_flags;
  if ((uVar4 & 2) == 0) {
    uVar4 = fuel_start_flags;
    fuel_start_flags = uVar4 & 0xffbf;
  }
  else {
    uVar4 = immo_status_word;
    if (((uVar4 & 0x8000) == 0) || (uVar4 = inj_prime_flags, (uVar4 & 0x400) == 0)) {
      uVar4 = fuel_start_flags;
      if ((((uVar4 & 0x200) != 0) && (uVar4 = inj_prime_flags, (uVar4 & 0x400) != 0)) &&
         ((uVar4 = DAT_00fd8c, (uVar4 & 0x800) != 0 ||
          (bVar2 = sens_coolant, restart_coolant_limit < bVar2)))) {
        uVar4 = dtc_ff_control_word;
        dtc_ff_control_word = uVar4 & 0xdfff;
        restart_fuel_value = 0xff;
      }
    }
    else {
      uVar4 = fuel_start_flags;
      if ((uVar4 & 0x40) == 0) {
        uVar3 = sens_coolant;
        uVar4 = lib_sub_u8_floor0(uVar3,0x20);
        uVar4 = (uVar4 & 0xff) * 2;
        if (0xff < uVar4) {
          uVar4 = 0xff;
        }
        uVar3 = lib_interp1d_u8_equidistant(0x1c18,0x5dac,uVar4 & 0xff);
        uVar4 = dtc_ff_control_word;
        if ((uVar4 & 0x2000) == 0) {
          uVar3 = lib_lerp_u16(0xff,uVar3,(ushort)restart_lerp_f1 << 8);
          restart_fuel_value = uVar3;
        }
        else {
          uVar1 = restart_fuel_value;
          uVar3 = lib_lerp_u16(uVar1,uVar3,(ushort)restart_lerp_f2 << 8);
          restart_fuel_value = uVar3;
        }
        uVar4 = DAT_00fd8c;
        if ((uVar4 & 0x800) == 0) {
          uVar4 = dtc_ff_control_word;
          dtc_ff_control_word = uVar4 | 0x2000;
        }
        else {
          uVar4 = dtc_ff_control_word;
          dtc_ff_control_word = uVar4 & 0xdfff;
          restart_fuel_value = 0xff;
        }
        uVar3 = restart_fuel_value;
        restart_fuel_base = uVar3;
        restart_fuel_counter = 0;
        uVar4 = ff_capture_flags;
        if ((uVar4 & 0x100) == 0) {
          uVar4 = dtc_ff_control_word;
          dtc_ff_control_word = uVar4 & 0xbfff;
        }
        uVar4 = fuel_start_flags;
        fuel_start_flags = uVar4 | 0x40;
      }
      else {
        uVar4 = DAT_00fd8c;
        if (((uVar4 & 0x800) != 0) || (bVar2 = sens_coolant, restart_coolant_limit < bVar2)) {
          uVar4 = dtc_ff_control_word;
          dtc_ff_control_word = uVar4 & 0xdfff;
          restart_fuel_value = 0xff;
        }
      }
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 & 0xfdff;
    }
  }
  return;
}



//////// restart_counter_tick @ 138454  size 38
// callers: 1382cc 13833a 13847a

/* [high/b31] [high/fuel] tick: reload E1FA and bump E6BF by 1+param, else decrement */

char restart_counter_tick(undefined2 param_1)

{
  char cVar1;
  undefined1 uVar2;
  char cVar3;
  
  cVar3 = restart_fuel_tick;
  if (cVar3 == '\0') {
    restart_fuel_tick = (char)param_1;
    uVar2 = restart_fuel_counter;
    cVar3 = lib_add_u8_sat(uVar2,1,param_1);
    restart_fuel_counter = cVar3;
  }
  else {
    cVar1 = restart_fuel_tick;
    restart_fuel_tick = cVar1 + -1;
  }
  return cVar3;
}



//////// fuel_restart_factor @ 13847a  size 158
// callers: 138296 13833a

/* [low/fuel] hot-restart start fuel factor E1F9 (curve 0x1CC6) */

void fuel_restart_factor(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  short sVar5;
  
  bVar2 = sens_coolant_at_restart;
  bVar1 = sens_coolant;
  if ((short)((ushort)bVar2 - (ushort)restart_coolant_win_lo) <= (short)(ushort)bVar1) {
    bVar2 = sens_coolant_at_restart;
    bVar1 = sens_coolant;
    if ((ushort)bVar1 <= (ushort)bVar2 + (ushort)restart_coolant_win_hi) {
      uVar3 = fuel_start_flags;
      fuel_start_flags = uVar3 | 0x20;
      goto LAB_1384a4;
    }
  }
  uVar3 = fuel_start_flags;
  fuel_start_flags = uVar3 & 0xffdf;
LAB_1384a4:
  restart_counter_tick(restart_tick_reload_dflt);
  uVar3 = DAT_00fd8c;
  if ((((uVar3 & 0x800) != 0) || (uVar3 = fuel_start_flags, (uVar3 & 0x20) == 0)) ||
     (bVar1 = sens_coolant, restart_coolant_limit < bVar1)) {
    uVar3 = dtc_ff_control_word;
    dtc_ff_control_word = uVar3 & 0xdfff;
    uVar3 = dtc_ff_control_word;
    dtc_ff_control_word = uVar3 & 0xbfff;
  }
  uVar3 = dtc_ff_control_word;
  if ((uVar3 & 0x2000) == 0) {
    restart_fuel_value = 0xff;
  }
  else {
    uVar4 = restart_fuel_counter;
    sVar5 = lib_interp1d_u8_equidistant((short)&fuel_restart_factor_curve,0x5dac,uVar4);
    uVar4 = restart_fuel_base;
    uVar4 = lib_lerp_u16(uVar4,0xff,sVar5 << 8);
    restart_fuel_value = uVar4;
  }
  uVar3 = dtc_ff_control_word;
  if (((uVar3 & 0x4000) == 0) || (uVar3 = ff_capture_flags, (uVar3 & 0x40) != 0)) {
    uVar4 = restart_fuel_value;
    fuel_restart_factor_out = uVar4;
    return;
  }
  bVar1 = restart_fuel_value;
  fuel_restart_factor_out = (char)((ushort)bVar1 * (ushort)restart_factor_scale >> 8);
  return;
}



//////// aux_mode_init_stub @ 138518  size 2
// callers: 12c516

/* [high/b31] [high/os] empty init stub (no-op) */

void aux_mode_init_stub(void)

{
  return;
}



//////// aux_mode_init_a @ 13851a  size 6
// callers: 12c3ca

/* [high/b31] [high/out] init wrapper -> aux_mode_reset (0x137cce) */

void aux_mode_init_a(void)

{
  aux_mode_reset();
  return;
}



//////// aux_mode_init_b @ 138520  size 6
// callers: 12c5e8

/* [high/b31] [high/out] init wrapper -> aux_mode_reset (0x137cce) */

void aux_mode_init_b(void)

{
  aux_mode_reset();
  return;
}



//////// aux_mode_state_machine @ 138526  size 614
// callers: 13951c

/* [low/b31] [low/out] coolant/MAP/speed gated aux mode SM (state E4EC); FD70.11, out FDB0.3
   (EGR/cat-heat?) */

void aux_mode_state_machine(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  
  bVar2 = sens_map;
  if (aux_mode_map_hyst_on < bVar2) {
    uVar4 = fuel_start_flags;
    fuel_start_flags = uVar4 | 0x2000;
  }
  else {
    bVar2 = sens_map;
    if ((short)(ushort)bVar2 < (short)((ushort)aux_mode_map_hyst_on - (ushort)DAT_109c26)) {
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 & 0xdfff;
    }
  }
  sVar3 = aux_mode_state;
  if (sVar3 == 0) {
    if (((((cfg_opt_013b & 0x10) == 0) || (bVar2 = sens_coolant, bVar2 < aux_mode_coolant_lo)) ||
        (aux_mode_coolant_hi < bVar2)) ||
       ((uVar4 = DAT_00fd7e, (uVar4 & 0x2000) != 0 || (uVar4 = DAT_00fd7c, (uVar4 & 0x2000) != 0))))
    {
      aux_mode_state = 0x20;
    }
    else {
      uVar4 = DAT_00fd22;
      if ((uVar4 & 0x100) == 0) {
        aux_mode_timer = DAT_109c27;
        aux_mode_state = 0x10;
      }
    }
  }
  else if (((sVar3 == 0x10) || (sVar3 == 0x11)) || ((sVar3 == 0x12 || (sVar3 == 0x13)))) {
    bVar2 = vss_speed;
    if (((aux_mode_vss_thr < bVar2) || (uVar4 = DAT_00fd7e, (uVar4 & 0x2000) != 0)) ||
       (uVar4 = DAT_00fd7c, (uVar4 & 0x2000) != 0)) {
      aux_mode_timer = DAT_109c31;
      aux_mode_flag = 0;
      aux_mode_duty = 0;
      uVar4 = diag_lamp_status;
      diag_lamp_status = uVar4 & 0xf7ff;
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 & 0xf7ff;
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 & 0xefff;
      aux_mode_state = 0x20;
    }
    else {
      sVar3 = aux_mode_state;
      if (sVar3 == 0x10) {
        cVar1 = aux_mode_timer;
        if ((cVar1 == '\0') && (uVar4 = fuel_start_flags, (uVar4 & 0x2000) == 0)) {
          uVar5 = sens_coolant;
          uVar5 = lib_interp1d_u8_equidistant(0x1c28,0x5dac,uVar5);
          aux_mode_timer = uVar5;
          aux_mode_flag = DAT_109c32;
          aux_mode_duty = (ushort)DAT_109c36 << 6;
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 | 0x800;
          aux_mode_state = 0x11;
        }
      }
      else if (sVar3 == 0x11) {
        uVar4 = diag_lamp_status;
        if ((((uVar4 & 0x800) == 0) || (uVar4 = fuel_start_flags, (uVar4 & 0x2000) != 0)) ||
           (cVar1 = aux_mode_flag, cVar1 != '\0')) {
          cVar1 = aux_mode_timer;
          if ((cVar1 == '\0') ||
             ((uVar4 = diag_lamp_status, (uVar4 & 0x800) != 0 &&
              (uVar4 = fuel_start_flags, (uVar4 & 0x2000) != 0)))) {
            aux_mode_flag = DAT_109c33;
            aux_mode_duty = 0;
            uVar4 = fuel_start_flags;
            fuel_start_flags = uVar4 & 0xf7ff;
            uVar4 = fuel_start_flags;
            fuel_start_flags = uVar4 & 0xefff;
            aux_mode_state = 0x13;
          }
        }
        else {
          aux_mode_duty = (ushort)DAT_109c37 << 6;
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 & 0xf7ff;
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 | 0x1000;
          aux_mode_state = 0x12;
        }
      }
      else if (sVar3 == 0x12) {
        cVar1 = aux_mode_timer;
        if ((cVar1 == '\0') || (uVar4 = fuel_start_flags, (uVar4 & 0x2000) != 0)) {
          aux_mode_flag = DAT_109c33;
          aux_mode_duty = 0;
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 & 0xefff;
          aux_mode_state = 0x13;
        }
      }
      else if (sVar3 == 0x13) {
        cVar1 = aux_mode_timer;
        if (((cVar1 == '\0') || (uVar4 = fuel_start_flags, (uVar4 & 0x2000) != 0)) ||
           (uVar4 = diag_lamp_status, (uVar4 & 0x800) != 0)) {
          cVar1 = aux_mode_timer;
          if ((cVar1 == '\0') && (uVar4 = diag_lamp_status, (uVar4 & 0x800) == 0)) {
            aux_mode_timer = DAT_109c31;
            aux_mode_state = 0x20;
          }
          else {
            cVar1 = aux_mode_timer;
            if (((cVar1 != '\0') && (uVar4 = fuel_start_flags, (uVar4 & 0x2000) == 0)) &&
               (uVar4 = diag_lamp_status, (uVar4 & 0x800) != 0)) {
              aux_mode_duty = (ushort)DAT_109c37 << 6;
              uVar4 = fuel_start_flags;
              fuel_start_flags = uVar4 | 0x1000;
              aux_mode_state = 0x12;
            }
          }
        }
        else {
          aux_mode_flag = DAT_109c32;
          aux_mode_duty = (ushort)DAT_109c36 << 6;
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 | 0x800;
          aux_mode_state = 0x11;
        }
      }
    }
  }
  sVar3 = aux_mode_state;
  if (sVar3 == 0x11) {
    cVar1 = aux_mode_flag;
    if ((cVar1 == '\0') && (uVar4 = diag_lamp_status, (uVar4 & 0x800) == 0)) {
      uVar4 = diag_lamp_status;
      diag_lamp_status = uVar4 | 0x800;
      aux_mode_flag = DAT_109c34;
    }
  }
  else if (sVar3 == 0x13) {
    cVar1 = aux_mode_flag;
    if ((cVar1 == '\0') && (uVar4 = diag_lamp_status, (uVar4 & 0x800) != 0)) {
      uVar4 = diag_lamp_status;
      diag_lamp_status = uVar4 & 0xf7ff;
    }
  }
  else if ((sVar3 == 0x20) && (cVar1 = aux_mode_timer, cVar1 == '\0')) {
    uVar4 = DAT_00fd7e;
    if (((uVar4 & 0x2000) == 0) || (uVar4 = DAT_00fdde, (uVar4 & 0x2000) == 0)) {
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 | 0x400;
    }
    else {
      aux_mode_timer = DAT_109c35;
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 & 0xfbff;
    }
  }
  out_stage_fdb0_3();
  uVar5 = aux_mode_state._0_1_;
  aux_mode_code = uVar5;
  return;
}



//////// ign_retard_fd70_calc @ 13878c  size 32
// callers: 13951c

/* [low/ignition] E1FC = 0x1CF4(load) when FD70.B */

void ign_retard_fd70_calc(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = diag_lamp_status;
  if ((uVar1 & 0x800) == 0) {
    ign_retard_fd70 = 0;
    return;
  }
  uVar2 = sens_map;
  uVar2 = lib_interp1d_u8_equidistant(0x1c38,0x5dac,uVar2);
  ign_retard_fd70 = uVar2;
  return;
}



//////// aux_mode_reset @ 1387ac  size 26
// callers: 138520 13851a

/* [high/b31] [high/out] reset aux_mode_state_machine; clears E4EC/E2C0/FD70.11, runs 0x12FF98 */

void aux_mode_reset(void)

{
  ushort uVar1;
  
  aux_mode_state = 0;
  aux_mode_code = 0;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xf7ff;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfbff;
  aux_mode_duty = 0;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xf7ff;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xefff;
  out_stage_fdb0_3();
  return;
}



//////// nvm_startup_load @ 1387c6  size 560
// callers: 128700

/* [med/e3_k] start-up NVM load: nv_checksum_check, then nvm_read_snapshot with group B (0x11225C)
   or group A (0x112238), failure handling (clear E61E block, clear bank). Replaces ported name
   nvm_powerdown_save; no direct caller (task/init table) */

void nvm_startup_load(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  short sVar6;
  
  nv_checksum_check();
  uVar3 = eep_flags_fd48;
  uVar4 = PSW;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
  nv_check_eep_wrap();
  uVar3 = eep_flags_fd48;
  uVar4 = PSW;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xfffe | (uVar4 & 0x40) >> 6;
  uVar1 = eep_flags_fd48;
  if (((uVar1 & 2) == 0) && (uVar1 = eep_flags_fd48, (uVar1 & 1) == 0)) {
    uVar1 = fuel_start_flags;
    fuel_start_flags = uVar1 | 0x8000;
    nvm_read_snapshot(0x625c);
    uVar1 = DAT_00fd54;
    if ((uVar1 & 4) == 0) {
      uVar1 = DAT_00fd54;
      if ((uVar1 & 8) == 0) {
        uVar1 = DAT_00fd54;
        if ((uVar1 & 2) == 0) {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 & 0xfffb;
          uVar1 = fuel_start_flags;
          fuel_start_flags = uVar1 | 0x4000;
          nvm_clear_bank_b();
        }
        else {
          uVar1 = fuel_start_flags;
          fuel_start_flags = uVar1 & 0xbfff;
        }
      }
      else {
        uVar1 = fuel_start_flags;
        fuel_start_flags = uVar1 | 0x4000;
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 & 0xfffb;
        nv_clear_e61e();
        nvm_clear_bank_b();
      }
    }
    else {
      uVar1 = fuel_start_flags;
      fuel_start_flags = uVar1 & 0xbfff;
      uVar1 = eep_flags_fd48;
      eep_flags_fd48 = uVar1 & 0xfffb;
      nv_clear_e61e();
      nvm_clear_bank_b();
    }
  }
  else {
    uVar1 = fuel_start_flags;
    fuel_start_flags = uVar1 & 0x7fff;
    nvm_read_snapshot(0x6238);
    uVar1 = DAT_00fd54;
    if ((uVar1 & 4) == 0) {
      uVar1 = DAT_00fd54;
      if ((uVar1 & 8) == 0) {
        uVar1 = eep_active_data_ptr;
        if (*(short *)(uint3)uVar1 == -0xff1) {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 | 4;
        }
        else {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 & 0xfffb;
        }
        nv_checksum_check();
        uVar3 = eep_flags_fd48;
        uVar4 = PSW;
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
        nv_check_eep_wrap();
        uVar4 = PSW;
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 & 0xfffe | (uVar4 & 0x40) >> 6;
        uVar1 = DAT_00fd54;
        if ((((uVar1 & 2) == 0) || (uVar1 = eep_flags_fd48, (uVar1 & 2) != 0)) ||
           (uVar1 = eep_flags_fd48, (uVar1 & 1) != 0)) {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 & 0xfffb;
          uVar1 = fuel_start_flags;
          fuel_start_flags = uVar1 | 0x4000;
          os_wrap_128ed2(3);
          nvm_clear_bank_a();
        }
        else {
          uVar1 = fuel_start_flags;
          fuel_start_flags = uVar1 & 0xbfff;
          uVar1 = eep_flags_fd48;
          if ((uVar1 & 4) == 0) {
            nvm_clear_lambda_trim(4);
            nvm_mark_save_pending(1);
          }
        }
        uVar1 = eep_active_data_ptr;
        if (*(short *)(uint3)uVar1 != -0xff1) {
          sVar6 = eep_active_data_ptr;
          sVar2 = eep_active_data_ptr_hi;
          if (sVar6 != 0 || sVar2 != 0) {
            sVar6 = *(short *)(uint3)(uVar1 + 10);
            sVar2 = eep_active_data_ptr;
            if (*(short *)(uint3)(sVar2 + 0xc) != sVar6) {
              dtc2_set_clear_fault_simple(1,0x3a);
            }
            if (sVar6 == 0) {
              dtc2_set_clear_fault_simple(1,0x3b);
              sVar6 = 0;
            }
            else {
              sVar6 = sVar6 << 1;
            }
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            eep_write_word(sVar6,5);
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            eep_write_word(sVar6,6);
          }
        }
        sVar6 = eep_active_data_ptr;
        sVar2 = eep_active_data_ptr_hi;
        if (sVar6 != 0 || sVar2 != 0) {
          flash_unlock_key = 0x65;
          flash_unlock_key_1 = 0xac;
          flash_write_key_hi = 0xf0;
          flash_write_key_lo = 0x5a;
          eep_write_word(0,0);
          uVar1 = eep_status_flags;
          dtc2_set_clear_fault_simple(uVar1 >> 0xf,0x3a);
        }
      }
      else {
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 & 0xfffb;
        uVar1 = fuel_start_flags;
        fuel_start_flags = uVar1 | 0x4000;
        nv_clear_e61e();
        nv_clear_e780();
        nv_clear_e7c0();
        os_wrap_128ed2(3);
        nvm_clear_bank_a();
      }
    }
    else {
      uVar1 = fuel_start_flags;
      fuel_start_flags = uVar1 & 0xbfff;
      uVar1 = eep_flags_fd48;
      eep_flags_fd48 = uVar1 & 0xfffb;
      nv_clear_e61e();
      nv_clear_e780();
      nv_clear_e7c0();
      os_wrap_128ed2(0);
      nvm_clear_bank_a();
    }
  }
  lib_memcpy_w(0xfda2,(short)&DAT_10b37e,4);
  lib_clr_usr0();
  uVar1 = PSW;
  if ((((uVar1 & 0x40) != 0) || (cVar5 = immo_authorize_integrity_check(), cVar5 != '\0')) ||
     ((cVar5 = nvm_write_guard_check(), cVar5 != '\0' ||
      (cVar5 = immo_auth_state_check(), cVar5 != '\0')))) {
    kwp_clear_proto_flags();
    immo_authorize_set_both();
    immo_auth_flag_clear();
    nvm_write_guard_clear();
  }
  return;
}



//////// nvm_reset_request_dispatch @ 1389f6  size 452
// callers: 13959a

/* [med/b32] 1s job: edge-scan app table 0x10AE14 reset-request masks vs prev, fire matching NV
   group-clear helpers */

void nvm_reset_request_dispatch(void)

{
  ushort uVar1;
  undefined2 uVar2;
  char cVar3;
  ushort uVar4;
  
  uVar2 = diag_lamp_status;
  uVar4 = fuel_start_flags;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xffbf | ((uVar4 & 0x4000) >> 0xe) << 6;
  uVar4 = fuel_start_flags;
  if ((uVar4 & 0x4000) == 0) {
    dtc2_set_clear_fault_simple(0,0x35);
  }
  else {
    dtc2_set_clear_fault_simple(1,0x35);
  }
  uVar4 = 0;
  do {
    uVar1 = uVar4 * 2 - 0x25e;
    cVar3 = (char)uVar4;
    if ((*(ushort *)((uint3)(uVar4 << 1) + 0x10b37e) &
        (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) ^
        *(ushort *)((short)&DAT_10b37e + uVar4 * 2))) != 0) {
      if (cVar3 == '\0') {
        nvm_reset_req_word = DAT_10b37e;
        nvm_clear_sub_120ed6(3);
      }
      else if (cVar3 == '\x01') {
        nvm_reset_req_word = DAT_10b380;
        if ((*(ushort *)((uint3)(uVar4 << 1) + 0x10b37e) &
            (ushort)((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) ^
                     *(ushort *)((uint3)(uVar4 << 1) + 0x10b37e)) < 0x100)) == 0) {
          nvm_clear_sub_120ed6(4);
        }
        else {
          nvm_clear_lambda_trim(3);
        }
      }
      else if (cVar3 == '\x02') {
        nvm_reset_req_word = crank_accel_adapt_block_default_sel;
        nvm_clear_block_127(3);
      }
      else if (cVar3 == '\x03') {
        nvm_reset_req_word = DAT_10b384;
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 1) == 0) || (uVar4 = DAT_00fda8, (uVar4 & 1) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 4) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 4) == 0)) {
            uVar4 = eep_flags_fd48;
            eep_flags_fd48 = uVar4 | 8;
            nvm_clear_sensor_lambda_block(0);
          }
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 8) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 8) == 0)) {
            nvm_clear_sensor_lambda_block(1);
          }
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 2) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 2) == 0)) {
            nvm_clear_group_misc(2);
          }
        }
        else {
          nvm_clear_group_a_full(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x80) == 0) || (uVar4 = DAT_00fda8, (uVar4 & 0x80) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 0x100) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 0x100) == 0)) {
            nvm_clear_sub_120ed6(1);
          }
        }
        else {
          nvm_clear_sub_120ed6(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x200) == 0) || (uVar4 = DAT_00fda8, (uVar4 & 0x200) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 0x400) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 0x400) == 0)) {
            nvm_clear_lambda_trim(1);
          }
        }
        else {
          uVar4 = eep_flags_fd48;
          eep_flags_fd48 = uVar4 | 8;
          nvm_clear_lambda_trim(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x20) == 0) || (uVar4 = DAT_00fda8, (uVar4 & 0x20) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 0x40) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 0x40) == 0)) {
            nvm_clear_block_127(1);
          }
        }
        else {
          nvm_clear_block_127(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x800) == 0) || (uVar4 = DAT_00fda8, (uVar4 & 0x800) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 0x1000) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 0x1000) == 0)) {
            nvm_clear_sub_12ee8c(1);
          }
        }
        else {
          nvm_clear_sub_12ee8c(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x2000) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 0x2000) == 0)) {
          dtc_clear_and_rebuild(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x10) != 0) && (uVar4 = DAT_00fda8, (uVar4 & 0x10) == 0)) {
          crank_phase_stats_clear(0);
          nvm_fdd2_clear_variant(3);
          nvm_mark_save_pending(1);
        }
      }
    }
    uVar4 = (ushort)(byte)(cVar3 + 1U);
  } while ((byte)(cVar3 + 1U) < 4);
  lib_memcpy_w(0xfda2,(short)&DAT_10b37e,4);
  return;
}



//////// nvm_mark_save_pending @ 138bba  size 36
// callers: 138cbe 1389f6 138c52 138da6 138cac 138c8e 13951c 138c28 138bde 1387c6 138c64 138d50 138c16 138d7a

/* [high/b32] arm FD70.7 NV-write-pending + reload delay 0xE1FD from cal 0x1CFD; param0 counts down
   and clears flag */

void nvm_mark_save_pending(char param_1)

{
  char cVar1;
  ushort uVar2;
  
  if (param_1 != '\0') {
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 | 0x80;
    nvm_save_pending_delay = nvm_save_pending_delay_init;
    return;
  }
  cVar1 = nvm_save_pending_delay;
  if (cVar1 == '\0') {
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 & 0xff7f;
    return;
  }
  nvm_save_pending_delay = cVar1 + -1;
  return;
}



//////// nvm_clear_group_a_full @ 138bde  size 56
// callers: 1389f6 12336c

/* [med/b32] clear/re-init full adaptive group then nv_checksum_update */

void nvm_clear_group_a_full(undefined2 param_1)

{
  os_reinit_idle_crank_wdt();
  os_clear_diag_counters();
  os_dispatch_group_a(param_1);
  dtc_clear_and_rebuild(param_1);
  os_wrap_128ed2(param_1);
  os_dispatch_group_b(3);
  nvm_clear_sensor_lambda_block(param_1);
  nvm_mark_save_pending(1);
  nv_checksum_update();
  return;
}



//////// nvm_clear_group_misc @ 138c16  size 18
// callers: 1389f6 122cae

/* [med/b32] clear sub-block 0x12CAB4 then mark save pending */

void nvm_clear_group_misc(undefined2 param_1)

{
  os_dispatch_group_b(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_sensor_lambda_block @ 138c28  size 42
// callers: 138bde 138d50 1389f6 138d7a

/* [med/b32] aggregate clear of sensor/lambda/output sub-blocks (138174/138186/1381b0/1381ce/1382c8)
    */

void nvm_clear_sensor_lambda_block(undefined2 param_1)

{
  nvm_clear_sub_120ed6();
  nvm_clear_lambda_trim(param_1);
  nvm_clear_block_127(param_1);
  nvm_clear_sub_12ee8c(param_1);
  nvm_clear_block_outputs(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_sub_120ed6 @ 138c52  size 18
// callers: 138c28 1389f6

/* [med/b32] clear sub-block via 0x120ED6 then mark save pending */

void nvm_clear_sub_120ed6(undefined2 param_1)

{
  lam_adapt_nv_restore(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_lambda_trim @ 138c64  size 42
// callers: 138c28 1387c6 1389f6

/* [med/b32] clear lambda/fuel-trim adaptive block (12d120/12cb58/12e34c), clear FD48.0x80 */

void nvm_clear_lambda_trim(undefined2 param_1)

{
  ushort uVar1;
  
  idle_adapt_nv_save();
  idle_step_cnt_reset(param_1);
  idle_batt_adapt_reset(param_1);
  uVar1 = eep_flags_fd48;
  if ((uVar1 & 8) != 0) {
    idle_step_cnt_reset(4);
  }
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xfff7;
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_block_127 @ 138c8e  size 30
// callers: 138c28 1389f6

/* [med/b32] clear sub-block 127e7c/1276d4/127b74 then mark save pending */

void nvm_clear_block_127(undefined2 param_1)

{
  crank_accel_adapt_de_nvm_init();
  crank_accel_adapt_ab_nvm_init(param_1);
  crank_accel_adapt_c_nvm_init(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_sub_12ee8c @ 138cac  size 18
// callers: 138c28 1389f6

/* [med/b32] clear sub-block via 0x12EE8C then mark save pending */

void nvm_clear_sub_12ee8c(undefined2 param_1)

{
  knk_adapt_reset(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// dtc_clear_and_rebuild @ 138cbe  size 48
// callers: 123f4e 138bde 138d50 1389f6 122cae 138d7a

/* [med/b32] clear+rebuild DTC/active-fault structures (incl dtc_build_active_list) */

void dtc_clear_and_rebuild(undefined2 param_1)

{
  diag_clr_fdd4_mon_d_on_event();
  dtc_build_active_list(param_1);
  nvm_mark_save_pending(1);
  diag_clr_fdd4_b5_on_event(param_1);
  dtc_catmon_clear_result(param_1);
  diag_clr_fdd4_b6_on_event(param_1);
  diag_counters_reset(3);
  return;
}



//////// nvm_integrity_check @ 138cee  size 52
// callers: 139578

/* [med/b32] 512ms job: NV checksum+wrap+immo integrity watchdog, os_fatal on mismatch */

void nvm_integrity_check(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  
  nv_checksum_check();
  uVar1 = eep_flags_fd48;
  uVar3 = PSW;
  uVar2 = eep_flags_fd48;
  eep_flags_fd48 = uVar2 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
  if ((uVar1 & 2) == 2) {
    os_fatal_64_a();
  }
  lib_clr_usr0();
  uVar1 = PSW;
  if (((((uVar1 & 0x40) != 0) || (cVar4 = immo_authorize_integrity_check(), cVar4 != '\0')) ||
      (cVar4 = nvm_write_guard_check(), cVar4 != '\0')) ||
     (cVar4 = immo_auth_state_check(), cVar4 != '\0')) {
    os_fatal_64_c();
  }
  return;
}



//////// cal_bitmask_compare @ 138d22  size 46
// callers: 

/* [med/b32] compare two cal word arrays via cal[a]&(cal[b]^ram[a]); return first-mismatch flag */

ushort cal_bitmask_compare(short param_1,short param_2,ushort param_3)

{
  ushort *puVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = 0;
  while( true ) {
    if ((byte)param_3 <= (byte)uVar3) {
      return param_3 & 0xff00;
    }
    puVar1 = (ushort *)(param_1 + uVar3 * 2);
    uVar2 = *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x108000) &
            (*(ushort *)((uint3)(param_2 + uVar3 * 2 & 0x3fff) + 0x108000) ^ *puVar1);
    if (uVar2 != 0) break;
    uVar3 = (ushort)(byte)((byte)uVar3 + 1);
  }
  return CONCAT11((char)(uVar2 >> 8),1);
}



//////// nvm_clear_bank_b @ 138d50  size 42
// callers: 1387c6

/* [med/b32] clear/re-init NV bank B (group 5) incl DTC rebuild, then mark save pending */

void nvm_clear_bank_b(void)

{
  os_clear_diag_counters();
  os_dispatch_group_a(5);
  dtc_clear_and_rebuild(5);
  os_wrap_128ed2(5);
  os_dispatch_group_b(5);
  nvm_clear_sensor_lambda_block(5);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_bank_a @ 138d7a  size 44
// callers: 1387c6

/* [med/b32] clear/re-init NV bank A (group 0) incl DTC rebuild, mark save pending,
   nv_checksum_update */

void nvm_clear_bank_a(void)

{
  os_reinit_idle_crank_wdt();
  os_clear_diag_counters();
  os_dispatch_group_a(0);
  dtc_clear_and_rebuild(0);
  os_dispatch_group_b(0);
  nvm_clear_sensor_lambda_block(0);
  nvm_mark_save_pending(1);
  nv_checksum_update();
  return;
}



//////// nvm_clear_block_outputs @ 138da6  size 96
// callers: 138c28

/* [med/b32] clear output/actuator+aux adaptive blocks (incl ac_reset_flags), then mark save pending
    */

void nvm_clear_block_outputs(undefined2 param_1)

{
  fan_afterrun_flag_clear();
  restart_state_reset(param_1);
  ac_reset_flags(param_1);
  out_clear_fd76_2_fdd6_5(param_1);
  ign_altmap_latch_clear(param_1);
  cool_sm_clear_fdd4_12(param_1);
  vss_speed_flags_reset(param_1);
  vss_aux_disable(param_1);
  idle_aux_load_reset(param_1);
  load_baro_force_store(param_1);
  batt_adapt_reset(param_1);
  dtc_clear_adapt_on_fault(3);
  nvm_fdd2_clear_variant(param_1);
  extmod_reset_variant(6);
  nvm_mark_save_pending(1);
  return;
}



//////// dtc_status_array_clear @ 138e06  size 44
// callers: 12c3ca

/* [high/b32] zero dtc_status_array[30] (E201) and dtc_oneshot_flags[4] (E21F), set FD48.0x100 */

void dtc_status_array_clear(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = eep_flags_fd48;
  eep_flags_fd48 = uVar2 | 0x10;
  uVar2 = eep_flags_fd48;
  eep_flags_fd48 = uVar2 & 0xffdf;
  uVar2 = 0;
  do {
    (&dtc_status_array)[uVar2] = 0;
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 0x1e);
  uVar2 = 0;
  do {
    (&dtc_oneshot_flags)[uVar2] = 0;
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 4);
  return;
}



//////// diag_set_mode_fd48_200 @ 138e32  size 6
// callers: 12c4ac

/* [high/b32] set FD48.0x200, clear FD48.0x100 (reset-list mode select) */

void diag_set_mode_fd48_200(void)

{
  ushort uVar1;
  
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 | 0x20;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xffef;
  return;
}



//////// dtc_scan_and_latch @ 138e38  size 266
// callers: 

/* [med/b32] scan 30-entry fault table + one-shots, latch confirmed DTC code into E200 and set
   lamp-latch FD48.0x400 */

undefined4 dtc_scan_and_latch(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 in_r4;
  byte bVar4;
  short sVar3;
  undefined2 in_r5;
  undefined1 uVar6;
  ushort uVar5;
  ushort uVar7;
  
  uVar7 = eep_flags_fd48;
  eep_flags_fd48 = uVar7 & 0xffbf;
  uVar7 = DAT_00fd74;
  uVar6 = (undefined1)((ushort)in_r5 >> 8);
  if ((uVar7 & 0x400) == 0) {
    dtc_oneshot_flags = 0;
  }
  else {
    cVar1 = dtc_oneshot_flags;
    in_r4 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
    if (cVar1 == '\0') {
      uVar7 = eep_flags_fd48;
      eep_flags_fd48 = uVar7 | 0x40;
      dtc_latched_code = *(undefined1 *)((uint3)DAT_112280 + 0x11119d);
      dtc_oneshot_flags = 1;
      return CONCAT22(CONCAT11(uVar6,*(undefined1 *)((uint3)DAT_112280 + 0x11119d)),
                      CONCAT11((char)(DAT_112280 >> 8),1));
    }
  }
  uVar7 = DAT_00fd74;
  if ((uVar7 & 0x200) == 0) {
    DAT_00e24e = 0;
  }
  else {
    cVar1 = DAT_00e24e;
    in_r4 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
    if (cVar1 == '\0') {
      uVar7 = eep_flags_fd48;
      eep_flags_fd48 = uVar7 | 0x40;
      dtc_latched_code = *(undefined1 *)((uint3)DAT_112282 + 0x11119d);
      DAT_00e24e = 1;
      return CONCAT22(CONCAT11(uVar6,*(undefined1 *)((uint3)DAT_112282 + 0x11119d)),
                      CONCAT11((char)(DAT_112282 >> 8),1));
    }
  }
  uVar7 = DAT_00fd3c;
  if ((uVar7 & 0x4000) == 0) {
    DAT_00e250 = 0;
  }
  else {
    cVar1 = DAT_00e250;
    in_r4 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
    if (cVar1 == '\0') {
      uVar7 = eep_flags_fd48;
      eep_flags_fd48 = uVar7 | 0x40;
      dtc_latched_code = 0x1f;
      DAT_00e250 = 1;
      return CONCAT22(CONCAT11(uVar6,0x1f),in_r4);
    }
  }
  uVar7 = DAT_00fd74;
  if ((uVar7 & 0x100) == 0) {
    DAT_00e24f = 0;
  }
  else {
    cVar1 = DAT_00e24f;
    in_r4 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
    if (cVar1 == '\0') {
      uVar7 = eep_flags_fd48;
      eep_flags_fd48 = uVar7 | 0x40;
      dtc_latched_code = *(undefined1 *)((uint3)DAT_112284 + 0x11119d);
      DAT_00e24f = 1;
      return CONCAT22(CONCAT11(uVar6,*(undefined1 *)((uint3)DAT_112284 + 0x11119d)),
                      CONCAT11((char)(DAT_112284 >> 8),1));
    }
  }
  uVar7 = DAT_00fd34;
  if ((uVar7 & 0x800) != 0) {
    uVar7 = eep_flags_fd48;
    eep_flags_fd48 = uVar7 | 0x40;
    dtc_latched_code = 0xfe;
    return CONCAT22(in_r5,CONCAT11((char)((ushort)in_r4 >> 8),0xfe));
  }
  uVar7 = DAT_00fd4c;
  if ((((uVar7 & 0x100) != 0) && (uVar7 = DAT_00fd72, (uVar7 & 2) != 0)) &&
     (uVar7 = eng_throttle_flags, (uVar7 & 0x20) == 0)) {
    uVar7 = eep_flags_fd48;
    eep_flags_fd48 = uVar7 | 0x40;
    dtc_latched_code = 0xff;
    return CONCAT22(in_r5,in_r4);
  }
  uVar7 = 0;
  do {
    bVar4 = *(byte *)((uint3)(uVar7 << 1) + 0x1111e8);
    uVar5 = (&DAT_00fd8c)[*(byte *)((uint3)(ushort)bVar4 + 0x11241c)] &
            *(ushort *)((uint3)bVar4 * 2 + 0x112458);
    bVar4 = (byte)(((ushort)bVar4 << 1) >> 8);
    if (uVar5 == 0) {
      sVar3 = (ushort)bVar4 << 8;
      (&dtc_status_array)[uVar7] = 0;
    }
    else {
      cVar1 = *(char *)((uint3)(uVar7 + 0xe22f & 0x3fff) + 0x108000);
      sVar3 = CONCAT11(bVar4,cVar1);
      if ((cVar1 == '\0') && (uVar2 = eep_flags_fd48, (uVar2 & 0x40) == 0)) {
        uVar6 = *(undefined1 *)((uint3)*(byte *)((uint3)(uVar7 << 1) + 0x1111e7) + 0x11119d);
        uVar5 = CONCAT11((char)(uVar5 >> 8),uVar6);
        dtc_latched_code = uVar6;
        uVar2 = eep_flags_fd48;
        eep_flags_fd48 = uVar2 | 0x40;
        sVar3 = 1;
        *(undefined1 *)((uint3)(uVar7 + 0xe22f & 0x3fff) + 0x108000) = 1;
      }
    }
    uVar7 = uVar7 + 1;
  } while (uVar7 < 0x1e);
  return CONCAT22(uVar5,sVar3);
}



//////// lamp_fault_priority_a @ 138f42  size 40
// callers: 

/* [med/b32] warning-lamp fault-source priority state machine variant A (via table 0x111F46 per cal
   0x33D) */

void lamp_fault_priority_a(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 0xff;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = lamp_fault_scan_idx;
    switch(uVar2) {
    case 1:
      uVar3 = DAT_00fd34;
      if (((uVar3 & 0x10) == 0) && (cVar1 = diag_catmon_delay, cVar1 == '\0')) {
        uVar4 = 1;
      }
      break;
    case 2:
      uVar3 = DAT_00fd34;
      if (((uVar3 & 8) == 0) && (uVar3 = DAT_00fd3c, (uVar3 & 0x40) != 0)) {
        uVar4 = 2;
      }
      break;
    case 3:
      uVar3 = DAT_00fd34;
      if (((uVar3 & 0x20) == 0) && (uVar3 = DAT_00fd3a, (uVar3 & 0x400) != 0)) {
        uVar4 = 3;
      }
      break;
    case 4:
      uVar3 = DAT_00fd34;
      if ((uVar3 & 4) == 0) {
        uVar4 = 4;
      }
      break;
    case 5:
      uVar3 = immo_status_word;
      if ((uVar3 & 1) != 0) {
        uVar4 = 5;
      }
      break;
    default:
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x40) != 0) {
        uVar4 = 0;
      }
      break;
    case 10:
      cVar1 = lamp_fault_debounce;
      if ((cVar1 == '\0') && (uVar3 = immo_comm_flags, (uVar3 & 0x8000) != 0)) {
        uVar4 = 10;
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 & 0xffef;
      }
      break;
    case 0xb:
      cVar1 = lamp_fault_debounce;
      if (cVar1 == '\0') {
        uVar4 = 0xb;
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 & 0xffdf;
      }
    }
  }
  lamp_fault_active_code = uVar4;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar3 = eep_flags_fd48;
    if ((uVar3 & 0x10) == 0) {
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x20) == 0) {
        uVar3 = DAT_00fd34;
        if ((uVar3 & 0x10) == 0) {
          uVar3 = DAT_00fd34;
          if ((uVar3 & 8) == 0) {
            uVar3 = DAT_00fd34;
            if ((uVar3 & 0x20) == 0) {
              uVar3 = DAT_00fd34;
              if ((uVar3 & 4) == 0) {
                uVar3 = DAT_00fd14;
                if ((uVar3 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case10 @ 138f6a  size 16
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 10) of lamp_fault_priority_a 0x138464 */

void switchD_138f68::lamp_fault_priority_a_case10(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  cVar1 = lamp_fault_debounce;
  if ((cVar1 == '\0') && (uVar2 = immo_comm_flags, (uVar2 & 0x8000) != 0)) {
    unaff_RL6 = 10;
    uVar2 = eep_flags_fd48;
    eep_flags_fd48 = uVar2 & 0xffef;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case11 @ 138f7a  size 12
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 11) of lamp_fault_priority_a 0x138464 */

void switchD_138f68::lamp_fault_priority_a_case11(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  cVar1 = lamp_fault_debounce;
  if (cVar1 == '\0') {
    unaff_RL6 = 0xb;
    uVar2 = eep_flags_fd48;
    eep_flags_fd48 = uVar2 & 0xffdf;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case1 @ 138f86  size 14
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 1) of lamp_fault_priority_a 0x138464 */

void switchD_138f68::lamp_fault_priority_a_case1(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd34;
  if (((uVar2 & 0x10) == 0) && (cVar1 = diag_catmon_delay, cVar1 == '\0')) {
    unaff_RL6 = 1;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case2 @ 138f94  size 12
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 2) of lamp_fault_priority_a 0x138464 */

void switchD_138f68::lamp_fault_priority_a_case2(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd34;
  if (((uVar2 & 8) == 0) && (uVar2 = DAT_00fd3c, (uVar2 & 0x40) != 0)) {
    unaff_RL6 = 2;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case3 @ 138fa0  size 12
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 3) of lamp_fault_priority_a 0x138464 */

void switchD_138f68::lamp_fault_priority_a_case3(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd34;
  if (((uVar2 & 0x20) == 0) && (uVar2 = DAT_00fd3a, (uVar2 & 0x400) != 0)) {
    unaff_RL6 = 3;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case4 @ 138fac  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 4) of lamp_fault_priority_a 0x138464 */

void switchD_138f68::lamp_fault_priority_a_case4(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd34;
  if ((uVar2 & 4) == 0) {
    unaff_RL6 = 4;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case5 @ 138fb4  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 5, immo) of lamp_fault_priority_a 0x138464 */

void switchD_138f68::lamp_fault_priority_a_case5(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = immo_status_word;
  if ((uVar2 & 1) != 0) {
    unaff_RL6 = 5;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case0 @ 138fbc  size 144
// callers: 

/* [high/b32] Ghidra switch-case fragment (default/case 0) of lamp_fault_priority_a 0x138464 */

void switchD_138f68::lamp_fault_priority_a_case0(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = eep_flags_fd48;
  if ((uVar2 & 0x40) != 0) {
    unaff_RL6 = 0;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b @ 13904c  size 40
// callers: 

/* [med/b32] warning-lamp fault-source priority state machine variant B (via table 0x111F46 per cal
   0x33D) */

void lamp_fault_priority_b(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 0xff;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = lamp_fault_scan_idx;
    switch(uVar2) {
    case 1:
      uVar3 = DAT_00fd36;
      if ((uVar3 & 4) != 0) {
        uVar4 = 1;
      }
      break;
    case 2:
      uVar3 = DAT_00fd3c;
      if ((uVar3 & 0x10) != 0) {
        uVar4 = 2;
      }
      break;
    case 3:
      uVar3 = DAT_00fd72;
      if ((uVar3 & 0x1000) != 0) {
        uVar4 = 3;
      }
      break;
    case 4:
      uVar3 = DAT_00fd72;
      if ((uVar3 & 0x4000) != 0) {
        uVar4 = 4;
      }
      break;
    case 5:
      uVar3 = immo_status_word;
      if ((uVar3 & 1) != 0) {
        uVar4 = 5;
      }
      break;
    default:
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x40) != 0) {
        uVar4 = 0;
      }
      break;
    case 10:
      cVar1 = lamp_fault_debounce;
      if ((cVar1 == '\0') && (uVar3 = immo_comm_flags, (uVar3 & 0x8000) != 0)) {
        uVar4 = 10;
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 & 0xffef;
      }
      break;
    case 0xb:
      cVar1 = lamp_fault_debounce;
      if (cVar1 == '\0') {
        uVar4 = 0xb;
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 & 0xffdf;
      }
    }
  }
  lamp_fault_active_code = uVar4;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar3 = eep_flags_fd48;
    if ((uVar3 & 0x10) == 0) {
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x20) == 0) {
        uVar3 = DAT_00fd34;
        if ((uVar3 & 0x10) == 0) {
          uVar3 = DAT_00fd34;
          if ((uVar3 & 8) == 0) {
            uVar3 = DAT_00fd34;
            if ((uVar3 & 0x20) == 0) {
              uVar3 = DAT_00fd34;
              if ((uVar3 & 4) == 0) {
                uVar3 = DAT_00fd14;
                if ((uVar3 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case10 @ 139074  size 16
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 10) of lamp_fault_priority_b 0x13856E */

void switchD_139072::lamp_fault_priority_b_case10(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  cVar1 = lamp_fault_debounce;
  if ((cVar1 == '\0') && (uVar2 = immo_comm_flags, (uVar2 & 0x8000) != 0)) {
    unaff_RL6 = 10;
    uVar2 = eep_flags_fd48;
    eep_flags_fd48 = uVar2 & 0xffef;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case11 @ 139084  size 12
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 11) of lamp_fault_priority_b 0x13856E */

void switchD_139072::lamp_fault_priority_b_case11(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  cVar1 = lamp_fault_debounce;
  if (cVar1 == '\0') {
    unaff_RL6 = 0xb;
    uVar2 = eep_flags_fd48;
    eep_flags_fd48 = uVar2 & 0xffdf;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case1 @ 139090  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 1) of lamp_fault_priority_b 0x13856E */

void switchD_139072::lamp_fault_priority_b_case1(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd36;
  if ((uVar2 & 4) != 0) {
    unaff_RL6 = 1;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case2 @ 139098  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 2) of lamp_fault_priority_b 0x13856E */

void switchD_139072::lamp_fault_priority_b_case2(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd3c;
  if ((uVar2 & 0x10) != 0) {
    unaff_RL6 = 2;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case3 @ 1390a0  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 3) of lamp_fault_priority_b 0x13856E */

void switchD_139072::lamp_fault_priority_b_case3(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd72;
  if ((uVar2 & 0x1000) != 0) {
    unaff_RL6 = 3;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case4 @ 1390a8  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 4) of lamp_fault_priority_b 0x13856E */

void switchD_139072::lamp_fault_priority_b_case4(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd72;
  if ((uVar2 & 0x4000) != 0) {
    unaff_RL6 = 4;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case5 @ 1390b0  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 5, immo) of lamp_fault_priority_b 0x13856E */

void switchD_139072::lamp_fault_priority_b_case5(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = immo_status_word;
  if ((uVar2 & 1) != 0) {
    unaff_RL6 = 5;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case0 @ 1390b8  size 144
// callers: 

/* [high/b32] Ghidra switch-case fragment (default/case 0) of lamp_fault_priority_b 0x13856E */

void switchD_139072::lamp_fault_priority_b_case0(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = eep_flags_fd48;
  if ((uVar2 & 0x40) != 0) {
    unaff_RL6 = 0;
  }
  lamp_fault_active_code = unaff_RL6;
  cVar1 = lamp_fault_active_code;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x20) == 0) {
        uVar2 = DAT_00fd34;
        if ((uVar2 & 0x10) == 0) {
          uVar2 = DAT_00fd34;
          if ((uVar2 & 8) == 0) {
            uVar2 = DAT_00fd34;
            if ((uVar2 & 0x20) == 0) {
              uVar2 = DAT_00fd34;
              if ((uVar2 & 4) == 0) {
                uVar2 = DAT_00fd14;
                if ((uVar2 & 8) == 0) {
                  lamp_fault_scan_idx = 0;
                }
                else {
                  lamp_fault_scan_idx = 5;
                }
              }
              else {
                lamp_fault_scan_idx = 4;
              }
            }
            else {
              lamp_fault_scan_idx = 3;
            }
          }
          else {
            lamp_fault_scan_idx = 2;
          }
        }
        else {
          lamp_fault_scan_idx = 1;
        }
      }
      else {
        cVar1 = lamp_fault_scan_idx;
        if (cVar1 != '\v') {
          lamp_fault_scan_idx = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = lamp_fault_scan_idx;
      if (cVar1 != '\n') {
        lamp_fault_scan_idx = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// os_task15_tdc @ 139148  size 166
// callers: 

/* [high/os] task bit15, every 180 deg crank (teeth 15/45/75/105), 2 phases */

ushort os_task15_tdc(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  byte extraout_RH4;
  ushort uVar4;
  
  uVar4 = os_task15_phase;
  if (uVar4 == 0) {
    ign_firstsync_crank_adv_latch();
    crank_calc_rpm();
    dtc2_selftest_timer();
    load_pred_filt();
    ign_afterstart_weight_update();
    ign_iat_corr_select();
    crank_accel_b_calc_e33a();
    crank_accel_adapt_de();
    crank_accel_a_calc_e32a();
    ign_altmode_timer_tick();
    os_task15_phase = 1;
    uVar1 = os_task_overrun;
    uVar4 = os_task_pending;
    uVar3 = os_task_overrun;
    os_task_overrun = uVar3 & 0x7fff | (uVar1 | uVar4) & 0x8000;
    uVar2 = os_task_pending;
    uVar1 = os_task_enable;
    uVar4 = os_task_pending;
    os_task_pending = uVar4 & 0x7fff | uVar1 & 0x8000;
    return 1;
  }
  if (uVar4 != 1) {
    os_task15_phase = 0;
    return uVar4;
  }
  ign_retard_terms_calc();
  ign_adv_offset_filter();
  ign_final_advance();
  crank_phase_test();
  fuel_wallfilm_update();
  fuel_crank_decay();
  inj_start_sequence();
  fuel_consumption_accumulate();
  lam_mean_update();
  fuel_afterstart_decay();
  idle_calc_crank_accel();
  restart_fuel_decay_tdc();
  sens_tps_map_diff_inc();
  lam_heater2_delay_tick();
  lam_rear_delay_dec();
  ign_evt_timer_dec();
  uVar4 = CONCAT11(extraout_RH4,ign_knk_opts) & 0xff02;
  if ((ign_knk_opts & 2) == 0) {
    uVar4 = ssc_state_flags;
    uVar1 = (uVar4 & 4) >> 2;
    uVar4 = (ushort)extraout_RH4 << 8 | uVar1;
    if ((char)uVar1 == '\x01') {
      uVar4 = ccp_daq_event_e0e6();
    }
  }
  os_task15_phase = 0;
  return uVar4;
}



//////// os_task14_cc0 @ 1391ee  size 10
// callers: 

/* [med/os] task bit14, CC0 event -> 0x12E90C */

void os_task14_cc0(void)

{
  knk_eval_cylinder();
  knk_oct_adapt_publish();
  return;
}



//////// os_task13_tdc @ 1391f8  size 48
// callers: 

/* [med/os] task bit13, every 180 deg crank (teeth 20/50/80/110) */

ushort os_task13_tdc(void)

{
  ushort uVar1;
  
  diag_fast_latch_update();
  crank_accel_b_calc_e348();
  crank_accel_a_calc_e32c();
  crank_accel_a_calc_e334();
  crank_accel_adapt_e7c8();
  diag_mon_d_run();
  uVar1 = ign_knk_opts & 2;
  if ((ign_knk_opts & 2) != 0) {
    uVar1 = ssc_state_flags;
    uVar1 = (uVar1 & 4) >> 2;
    if ((char)uVar1 == '\x01') {
      uVar1 = ccp_daq_event_e0e6();
    }
  }
  return uVar1;
}



//////// os_task10_33ms @ 139228  size 6
// callers: 

/* [high/os] task bit10, every 8 CC27 samples (32.8 ms) -> 0x121BA4 */

void os_task10_33ms(void)

{
  immo_frame_decode();
  return;
}



//////// os_task0_cc22 @ 13922e  size 72
// callers: 

/* [high/os] task bit0, end of CC22 sequence, 3 phases */

void os_task0_cc22(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = os_task0_phase;
  if (sVar1 == 0) {
    fault_react();
    os_task0_phase = 1;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xfffe | uVar4 & 1 | uVar2 & 1;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xfffe | uVar4 & 1;
    return;
  }
  if (sVar1 == 1) {
    fault_react();
    os_task0_phase = 2;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xfffe | uVar4 & 1 | uVar2 & 1;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xfffe | uVar4 & 1;
    return;
  }
  if (sVar1 == 2) {
    fault_react();
    os_task0_phase = 0;
    return;
  }
  os_task0_phase = 0;
  return;
}



//////// os_task9_4ms @ 139276  size 180
// callers: 

/* [med/os] task bit9, 4 ms tick, 3 phases */

void os_task9_4ms(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = os_task9_phase;
  if (sVar1 == 0) {
    os_hook_task9_ph0();
    pwr_state_machine();
    engine_run_gate();
    pump_relay_logic();
    vss_pulse_monitor();
    extmod_timer_decrement();
    os_task9_phase = 1;
    uVar3 = os_task_overrun;
    uVar5 = os_task_pending;
    uVar4 = os_task_overrun;
    os_task_overrun = uVar4 & 0xfdff | uVar3 & 0x200 | uVar5 & 0x200;
    uVar2 = os_task_pending;
    uVar3 = os_task_enable;
    uVar5 = os_task_pending;
    os_task_pending = uVar5 & 0xfdff | uVar3 & 0x200;
    return;
  }
  if (sVar1 == 1) {
    inj_calc_deadtime();
    restart_fuel_update_4ms();
    adc_ch12_threshold_input();
    crank_stall_timeout_set();
    if ((out_p85_option & 0x10) != 0) {
      in_debounce_p29();
    }
    os_task9_phase = 2;
    uVar3 = os_task_overrun;
    uVar5 = os_task_pending;
    uVar4 = os_task_overrun;
    os_task_overrun = uVar4 & 0xfdff | uVar3 & 0x200 | uVar5 & 0x200;
    uVar2 = os_task_pending;
    uVar3 = os_task_enable;
    uVar5 = os_task_pending;
    os_task_pending = uVar5 & 0xfdff | uVar3 & 0x200;
    return;
  }
  if (sVar1 != 2) {
    os_task9_phase = 0;
    return;
  }
  immo_lamp_driver();
  lam_heater_control();
  diag_sensor_fault_debounce();
  uVar5 = ssc_state_flags;
  if ((char)((uVar5 & 4) >> 2) == '\x01') {
    ccp_daq_event_list4();
    uVar5 = sync_status;
    if (((uVar5 & 0x400) == 0) || (uVar5 = sync_status, (uVar5 & 0x80) != 0)) {
      uVar5 = (ushort)(byte)(DAT_10ffee + 1) % 4;
      DAT_10ffee = (char)uVar5;
      ccp_daq_list_send(uVar5);
    }
  }
  os_task9_phase = 0;
  return;
}



//////// os_task7_8ms @ 13932a  size 192
// callers: 

/* [high/os] task bit7, 8 ms, 4 phases (0xE504) */

void os_task7_8ms(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = os_task7_phase;
  if (sVar1 == 0) {
    diag_debounce_tick_8ms();
    os_hook_task7();
    ign_rpm_axis_search();
    sens_tps_process();
    load_transient_model();
    os_task7_phase = 1;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xff7f | uVar4 & 0x80 | uVar2 & 0x80;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xff7f | uVar4 & 0x80;
    return;
  }
  if (sVar1 == 1) {
    out_dash_gauge_pwm_update();
    fuel_cut_logic();
    lam_read_sensors();
    vss_aux_signal_monitor();
    diag_map_filt();
    diag_lambda_dev_filt();
    diag_o2_down_filt1();
    diag_mon_e_run();
    diag_catmon_task();
    lam_adapt_run();
    diag_mon_c_run();
    dtc_sensor_monitor_task();
    inj_seq_phase_task7();
    os_task7_phase = 2;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xff7f | uVar4 & 0x80 | uVar2 & 0x80;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xff7f | uVar4 & 0x80;
    return;
  }
  if (sVar1 == 2) {
    lam_cl_status_8ms();
    lam_controller();
    lam_purge_adapt_fast();
    lam_adapt();
    diag_mon_a_timer_dec();
    extmod_frame_decode_a();
    net_immo_presence_eval();
    os_task7_phase = 3;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xff7f | uVar4 & 0x80 | uVar2 & 0x80;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xff7f | uVar4 & 0x80;
    return;
  }
  if (sVar1 == 3) {
    ign_antijerk_calc();
    inj_state_machine();
    diag_act_runner();
    os_task7_phase = 0;
    return;
  }
  os_task7_phase = 0;
  return;
}



//////// os_task8_10ms @ 1393ea  size 10
// callers: 

/* [high/os] task bit8, 10 ms from CC26 */

void os_task8_10ms(void)

{
  can_tx_build_10ms();
  immo_alt_state_machine();
  return;
}



//////// os_task6_16ms @ 1393f4  size 138
// callers: 

/* [high/os] task bit6, 16 ms, 3 phases */

void os_task6_16ms(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = os_task6_phase;
  if (sVar1 == 0) {
    os_hook_task6();
    os_overrun_dashpot_eval();
    load_lowflag_update();
    ign_base_advance_calc();
    crank_output_enable_seq();
    out_p85_disable_logic();
    os_task6_phase = 1;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xffbf | uVar4 & 0x40 | uVar2 & 0x40;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xffbf | uVar4 & 0x40;
    return;
  }
  if (sVar1 != 1) {
    if (sVar1 == 2) {
      idle_control();
      idle_step_state_machine();
      dwell_calc();
      cond_speed_rpm_window();
      lamp_coolant_logic();
      os_task6_phase = 0;
      return;
    }
    os_task6_phase = 0;
    return;
  }
  fuel_wallfilm_params();
  ac_fan_task();
  diag_model_load();
  fuel_corr_e352();
  cool_output_ramp_sm();
  if ((out_p85_option & 0x10) == 0) {
    idle_aux_load_input();
  }
  os_task6_phase = 2;
  uVar4 = os_task_overrun;
  uVar2 = os_task_pending;
  uVar5 = os_task_overrun;
  os_task_overrun = uVar5 & 0xffbf | uVar4 & 0x40 | uVar2 & 0x40;
  uVar3 = os_task_pending;
  uVar4 = os_task_enable;
  uVar2 = os_task_pending;
  os_task_pending = uVar2 & 0xffbf | uVar4 & 0x40;
  return;
}



//////// os_task5_32ms @ 13947e  size 6
// callers: 

/* [high/os] task bit5, 32 ms */

void os_task5_32ms(void)

{
  os_age_counter_blocks_32ms();
  return;
}



//////// os_task4_32ms @ 139484  size 54
// callers: 

/* [high/os] task bit4, 32 ms */

void os_task4_32ms(void)

{
  os_hook_task4();
  inj_calc_eoi_angle();
  load_pred_map_cmp();
  lam_state_machine();
  fuel_calc_enrich();
  diag_mon_a_run();
  ign_transient_enable_eval();
  out_fuel_consumption_pulse_32ms();
  idle_air_offidle();
  ign_altmode_switch();
  out_pwm3_gauge_drive();
  extmod_duty_calc();
  afterrun_poweroff_check();
  return;
}



//////// os_job0_32ms @ 1394ba  size 30
// callers: 

/* [high/os] job0, 32 ms queue B */

void os_job0_32ms(void)

{
  idle_update_decel_counter();
  idle_fast_governor();
  crank_rpm_filt();
  fuel_pw_common_filter();
  lam_o2_down_slew_filt();
  diag_o2_down_filt2();
  vss_network_speed();
  return;
}



//////// os_task3_64ms @ 1394d8  size 22
// callers: 

/* [high/os] task bit3, 64 ms */

void os_task3_64ms(void)

{
  os_hook_task3();
  lam_purge_control();
  vss_gear_task();
  vss_aux_scan_task();
  lam_rear_control();
  return;
}



//////// os_job1_64ms @ 1394ee  size 14
// callers: 

/* [high/os] job1, 64 ms queue B */

void os_job1_64ms(void)

{
  crank_stall_update();
  load_map_update();
  batt_slow_filter();
  return;
}



//////// os_task1_100ms @ 1394fc  size 32
// callers: 

/* [med/os] task bit1, 100 ms */

void os_task1_100ms(void)

{
  ushort uVar1;
  
  extmod_fault_debounce();
  immo_input_status_update();
  tmr_e0f4_dec();
  diag_copy_fdd4_fdd2_to_fd76();
  uVar1 = ssc_state_flags;
  if ((char)((uVar1 & 4) >> 2) == '\x01') {
    ccp_daq_list5_step();
  }
  return;
}



//////// os_job2_128ms @ 13951c  size 68
// callers: 

/* [high/os] job2, 128 ms queue B */

void os_job2_128ms(void)

{
  os_hook_job2();
  ign_iat_corr_calc();
  fuel_start_classify();
  load_baro_learn();
  aux_mode_state_machine();
  ign_retard_fd70_calc();
  out_gauge_thermal_model();
  idle_target_rpm();
  vss_plausibility();
  dtc2_status_rollup();
  inst_fuel_rate_calc();
  immo_state_machine();
  nvm_mark_save_pending(0);
  diag_warmup_latch();
  mil_lamp_output_gate();
  dtc_nvm_fault_check();
  return;
}



//////// os_job3_256ms @ 139560  size 10
// callers: 

/* [high/os] job3, 256 ms queue B */

void os_job3_256ms(void)

{
  crank_stall_coolant_flags();
  fan_control();
  return;
}



//////// os_job5_256ms @ 13956a  size 14
// callers: 

/* [high/os] job5, 256 ms queue C */

void os_job5_256ms(void)

{
  crank_rpm_substitute();
  ign_crank_adv_refresh();
  restart_fuel_manage_slow();
  return;
}



//////// os_job6_512ms @ 139578  size 34
// callers: 

/* [high/os] job6, 512 ms queue C */

void os_job6_512ms(void)

{
  os_hook_job6();
  lam_purge_adapt_slow();
  idle_air_ac_ramp();
  dtc_decrement_debounce();
  lam_cl_wait_dec();
  lam_rear_learn();
  knk_adapt_clamp_store();
  nvm_integrity_check();
  return;
}



//////// os_job7_1s @ 13959a  size 60
// callers: 

/* [high/os] job7, 1 s queue C */

void os_job7_1s(void)

{
  ushort uVar1;
  
  os_hook_job7();
  idle_batt_adapt_clamp();
  batt_adapt_update();
  nvm_reset_request_dispatch();
  sens_coolant_warm_flag();
  diag_model_exh_temp();
  diag_runtime_minute_tick();
  os_shutdown_sequencer();
  dtc_mil_distance_counter();
  uVar1 = eep_flags_fd48;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = eep_flags_fd48;
    eep_flags_fd48 = uVar1 | 0x80;
    return;
  }
  immo_plausibility_task();
  diag_option_mirror_update();
  immo_alt_check_stored();
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xff7f;
  return;
}



//////// os_job8_4s @ 1395d6  size 10
// callers: 

/* [high/os] job8, 4 s queue C */

void os_job8_4s(void)

{
  os_hook_job8();
  idle_adaptation();
  return;
}



//////// os_stub_ret_138aaa @ 1395e0  size 2
// callers: 

/* [high/b33] empty stub (RET only), unused hook slot */

void os_stub_ret_138aaa(void)

{
  return;
}



//////// os_job_dummy @ 1395e2  size 2
// callers: 

/* [high/e3_h] [high/e3_h] empty RET for background jobs 9-15 (job table 0x110772); E2 0x138AAC
   (port named os_stub_ret_b) */

void os_job_dummy(void)

{
  return;
}



//////// sens_temp_reset_pair @ 1395e4  size 10
// callers: 12c516

/* [high/e3_f] calls 0x1396F0 and 0x1397D2 (E2 0x138AAE, init_modules_list1 slot) */

void sens_temp_reset_pair(void)

{
  sens_iat_process();
  sens_coolant_process();
  return;
}



//////// crank_stall_timeout_init @ 1395ee  size 54
// callers: 12c5e8

/* [low/b33] init: set stall tooth timeout 0xF9E8=0x208d and coolant FD6A.3/.4/.7 flags */

void crank_stall_timeout_init(void)

{
  byte bVar1;
  ushort uVar2;
  
  crank_e229_state = 0;
  uVar2 = out_dash_flags;
  out_dash_flags = uVar2 & 0xfeff;
  uVar2 = out_dash_flags;
  out_dash_flags = uVar2 & 0xfdff;
  uVar2 = out_dash_flags;
  out_dash_flags = uVar2 & 0xfbff;
  crank_stall_tooth_timeout = 0x208d;
  uVar2 = sys_mode_fd1e;
  if ((uVar2 & 1) != 0) {
    uVar2 = out_dash_flags;
    out_dash_flags = uVar2 | 0x100;
    uVar2 = out_dash_flags;
    out_dash_flags = uVar2 | 0x200;
    return;
  }
  bVar1 = sens_coolant;
  if (bVar1 < coolant_thr_fd6a3) {
    uVar2 = out_dash_flags;
    out_dash_flags = uVar2 | 0x100;
  }
  bVar1 = sens_coolant;
  if (bVar1 < coolant_thr_fd6a4) {
    uVar2 = out_dash_flags;
    out_dash_flags = uVar2 | 0x200;
  }
  return;
}



//////// crank_sync_flags_reset @ 139624  size 10
// callers: 12c3ca

/* [med/b33] clear 0xE229 and FD48.12/.13 sync flags (reset path) */

void crank_sync_flags_reset(void)

{
  ushort uVar1;
  
  crank_e229_state = 0;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xfeff;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xfdff;
  return;
}



//////// ign_iat_corr_calc @ 13962e  size 30
// callers: 13951c

/* [med/ignition] E228 = EQ1D 0x1CFE(IAT)-128 */

void ign_iat_corr_calc(void)

{
  undefined1 uVar1;
  char cVar2;
  
  sens_iat_process();
  uVar1 = sens_iat;
  cVar2 = lib_interp1d_u8_equidistant((short)&ign_iat_corr_curve,0x5dad,uVar1);
  ign_iat_corr_raw = cVar2 + -0x80;
  return;
}



//////// crank_stall_coolant_flags @ 13964c  size 40
// callers: 139560

/* [low/b33] job3 256ms: coolant process + FD6A.3/.4/.7 coolant threshold flags */

void crank_stall_coolant_flags(void)

{
  byte bVar1;
  ushort uVar2;
  
  sens_coolant_process();
  uVar2 = sys_mode_fd1e;
  if ((uVar2 & 1) != 0) {
    uVar2 = out_dash_flags;
    out_dash_flags = uVar2 | 0x100;
    uVar2 = out_dash_flags;
    out_dash_flags = uVar2 | 0x200;
    return;
  }
  bVar1 = sens_coolant;
  if (bVar1 < coolant_thr_fd6a3) {
    uVar2 = out_dash_flags;
    out_dash_flags = uVar2 | 0x100;
  }
  bVar1 = sens_coolant;
  if (bVar1 < coolant_thr_fd6a4) {
    uVar2 = out_dash_flags;
    out_dash_flags = uVar2 | 0x200;
  }
  return;
}



//////// ign_iat_corr_select @ 139674  size 54
// callers: 139148

/* [med/ignition] E223 = E228 above load 0x1D0F and not closed throttle */

void ign_iat_corr_select(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  bVar1 = sens_map;
  if ((ign_iat_corr_load_min < bVar1) && (uVar2 = eng_throttle_flags, (uVar2 & 0x20) == 0)) {
    uVar3 = ign_iat_corr_raw;
    ign_iat_corr = uVar3;
  }
  else {
    ign_iat_corr = 0;
  }
  uVar2 = eep_flags_fd48;
  if ((uVar2 & 0x400) == 0) {
    crank_e229_state = 0;
    return;
  }
  uVar3 = crank_e229_state;
  uVar3 = lib_add_u8_sat(uVar3,1);
  crank_e229_state = uVar3;
  return;
}



//////// crank_stall_timeout_set @ 1396aa  size 70
// callers: 139276

/* [med/b33] task9: when running, pick stall tooth timeout 0xF9E8 by coolant/battery (FD6A.5) */

void crank_stall_timeout_set(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = sync_status;
  if ((uVar2 & 0x200) != 0) {
    uVar2 = sys_mode_fd1e;
    if ((uVar2 & 1) != 0) {
      uVar2 = out_dash_flags;
      out_dash_flags = uVar2 | 0x400;
      return;
    }
    uVar2 = adc_ubatt;
    if (uVar2 < crank_stall_ubatt_thr) {
      uVar2 = out_dash_flags;
      out_dash_flags = uVar2 | 0x400;
      return;
    }
    bVar1 = sens_coolant;
    if (bVar1 < crank_stall_coolant_thr) {
      uVar2 = out_dash_flags;
      out_dash_flags = uVar2 | 0x400;
      return;
    }
    bVar1 = sens_coolant;
    if (bVar1 < crank_stall_coolant_thr2) {
      crank_stall_tooth_timeout = crank_stall_timeout_a;
      return;
    }
    crank_stall_tooth_timeout = crank_stall_timeout_b;
  }
  return;
}



//////// sens_iat_process @ 1396f0  size 226
// callers: 1395e4 13962e

/* [high/sensors_idle_ac] IAT ch11 -> E224, DTC 5, substitutes */

void sens_iat_process(void)

{
  undefined2 uVar1;
  char cVar2;
  ushort uVar3;
  byte bVar4;
  
  if ((sens_opt_byte_13d & 2) == 0) {
    uVar3 = adc_ch11_iat;
    cVar2 = adc_convert_desc(0x62cc,uVar3 & 0x3ff,0xe394);
  }
  else {
    uVar3 = adc_ch11_iat;
    cVar2 = adc_convert_desc(0x6320,uVar3 & 0x3ff,0xe394);
  }
  uVar1 = adc_conv_scratch;
  DAT_00e5c6 = uVar1;
  DAT_00e2f2 = cVar2;
  uVar1 = adc_conv_result;
  uVar3 = lib_sub_u16_floor0(uVar1,0x12c0);
  uVar3 = uVar3 / 200;
  if (0xff < uVar3) {
    uVar3 = 0xff;
  }
  sens_iat_conv = (char)uVar3;
  if (cVar2 == '\0') {
    dtc2_set_clear_fault(0,5,0);
    uVar3 = eep_flags_fd48;
    eep_flags_fd48 = uVar3 | 0x800;
    uVar3 = eep_flags_fd48;
    eep_flags_fd48 = uVar3 & 0xdfff;
    bVar4 = sens_iat_conv;
  }
  else {
    dtc2_set_clear_fault(1,5,0);
    bVar4 = sens_coolant;
    uVar3 = eep_flags_fd48;
    if (((uVar3 & 0x800) == 0) && (uVar3 = eep_flags_fd48, (uVar3 & 0x2000) == 0)) {
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x1000) == 0) {
        bVar4 = sens_iat_default;
      }
      else {
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 | 0x800;
        if (DAT_109c54 <= bVar4) {
          bVar4 = DAT_109c54;
        }
      }
    }
    else {
      uVar3 = diag_fault_flags;
      if ((uVar3 & 0x400) == 0) {
        bVar4 = sens_iat;
      }
      else if (DAT_109c54 <= bVar4) {
        bVar4 = DAT_109c54;
      }
    }
  }
  sens_iat = bVar4;
  uVar3 = eep_flags_fd48;
  eep_flags_fd48 = uVar3 | 0x200;
  return;
}



//////// sens_coolant_process @ 1397d2  size 392
// callers: 13964c 1395e4

/* [high/sensors_idle_ac] coolant ch6 -> E225 with ramp and limp/warm-up model, DTC 4 */

void sens_coolant_process(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  byte bVar7;
  undefined1 uVar8;
  
  uVar6 = adc_ch6_coolant;
  cVar5 = adc_convert_desc(0x6332,uVar6 & 0x3ff,0xe394);
  uVar3 = adc_conv_scratch;
  DAT_00e5c8 = uVar3;
  uVar3 = adc_conv_result;
  DAT_00e5ca = uVar3;
  DAT_00e2f1 = cVar5;
  uVar3 = adc_conv_result;
  uVar6 = lib_sub_u16_floor0(uVar3,0x12c0);
  uVar6 = uVar6 / 200;
  if (0xff < uVar6) {
    uVar6 = 0xff;
  }
  sens_coolant_raw_conv = (char)uVar6;
  uVar3 = adc_conv_result;
  uVar6 = lib_sub_u16_floor0(uVar3,0x12c0);
  uVar8 = (undefined1)(uVar6 / 0x140);
  if (0xff < uVar6 / 0x140) {
    uVar8 = 0xff;
  }
  DAT_00e259 = uVar8;
  uVar6 = eep_flags_fd48;
  eep_flags_fd48 = uVar6 & 0xfbff;
  if (cVar5 == '\0') {
    uVar8 = DAT_00e259;
    DAT_00f68c = uVar8;
    dtc2_set_clear_fault(0,4,0);
    uVar6 = eep_flags_fd48;
    eep_flags_fd48 = uVar6 | 0x1000;
    uVar6 = eep_flags_fd48;
    eep_flags_fd48 = uVar6 & 0xdfff;
    uVar6 = fuel_cut_flags;
    if ((uVar6 & 2) == 0) {
      cVar5 = DAT_00e258;
      if (cVar5 == '\0') {
        bVar2 = sens_coolant_raw_conv;
        bVar7 = sens_coolant;
        if (bVar2 == bVar7) {
          bVar7 = sens_coolant;
        }
        else {
          bVar7 = sens_coolant;
          bVar1 = sens_coolant;
          if (bVar2 == bVar1 || bVar2 < bVar7) {
            cVar5 = sens_coolant;
            bVar7 = cVar5 - 1;
          }
          else {
            cVar5 = sens_coolant;
            bVar7 = cVar5 + 1;
          }
        }
      }
      else {
        DAT_00e258 = cVar5 + -1;
        if ((char)(cVar5 + -1) == '\0') {
          bVar7 = sens_coolant_raw_conv;
        }
        else {
          bVar7 = sens_coolant;
        }
      }
    }
    else {
      bVar7 = sens_coolant_raw_conv;
      DAT_00e258 = 0;
    }
  }
  else {
    DAT_00f68c = 0xff;
    dtc2_set_clear_fault(1,4,0);
    bVar7 = sens_coolant;
    uVar6 = (ushort)bVar7;
    uVar4 = eep_flags_fd48;
    if (((uVar4 & 0x1000) == 0) && (uVar4 = eep_flags_fd48, (uVar4 & 0x2000) == 0)) {
      uVar6 = eep_flags_fd48;
      if ((uVar6 & 0x800) == 0) {
        uVar6 = eep_flags_fd48;
        eep_flags_fd48 = uVar6 | 0x2000;
        bVar7 = sens_coolant_default;
      }
      else {
        uVar6 = eep_flags_fd48;
        eep_flags_fd48 = uVar6 | 0x1000;
        bVar7 = sens_iat;
      }
    }
    else {
      DAT_00e258 = DAT_109c59;
      uVar4 = diag_fault_flags;
      if ((uVar4 & 0x800) != 0) {
        if (bVar7 < DAT_109c56) {
          bVar7 = crank_e229_state;
          if (DAT_109c58 <= bVar7) {
            uVar6 = (ushort)bVar7 / (ushort)DAT_109c58 + uVar6;
            crank_e229_state = 0;
            if (DAT_109c56 <= uVar6) {
              uVar6 = (ushort)DAT_109c56;
            }
          }
          uVar4 = eep_flags_fd48;
          eep_flags_fd48 = uVar4 | 0x400;
          bVar7 = (byte)uVar6;
        }
        else {
          bVar7 = DAT_109c56;
        }
      }
    }
  }
  sens_coolant = bVar7;
  uVar6 = eep_flags_fd48;
  eep_flags_fd48 = uVar6 | 0x100;
  return;
}



//////// os_age_counter_blocks_32ms @ 13995a  size 118
// callers: 13947e

/* [high/g_prog12] 32ms task: ages RAM counter blocks via lib_decrement_block using pointer tables
   0x112230/0x112256 */

void os_age_counter_blocks_32ms(void)

{
  short sVar1;
  ushort uVar2;
  
  lib_dec_byte_timers(DAT_11251a,DAT_112540 - DAT_11251a);
  sVar1 = 1;
  uVar2 = diag_debounce_idx32;
  if (uVar2 != 0) {
    if ((uVar2 & 0xff) == 0) {
      uVar2 = uVar2 >> 8;
      sVar1 = 9;
    }
    if ((uVar2 & 0xf) == 0) {
      uVar2 = uVar2 >> 4;
      sVar1 = sVar1 + 4;
    }
    if ((uVar2 & 3) == 0) {
      uVar2 = uVar2 >> 2;
      sVar1 = sVar1 + 2;
    }
    if ((uVar2 & 1) == 0) {
      sVar1 = sVar1 + 1;
    }
    lib_dec_byte_timers(*(undefined2 *)((uint3)(sVar1 * 2 + 0x651aU & 0x3fff) + 0x108000),
                        *(short *)((uint3)(ushort)(sVar1 << 1) + 0x112540) -
                        *(short *)(sVar1 * 2 + 0x651a));
  }
  sVar1 = diag_debounce_idx32;
  diag_debounce_idx32 = sVar1 + 1;
  return;
}



//////// diag_debounce_tick_8ms @ 1399d0  size 54
// callers: 13932a

/* [med/b33] task7 ph0: decrement timer block(s), round-robin idx 0xE22C */

ushort diag_debounce_tick_8ms(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = lib_dec_byte_timers(DAT_11253c,DAT_112562 - DAT_11253c);
  bVar1 = diag_debounce_idx8;
  if ((bVar1 != 0) && (uVar3 = bVar1 & 1, (bVar1 & 1) != 0)) {
    uVar3 = lib_dec_byte_timers(DAT_11253e,DAT_112564 - DAT_11253e);
  }
  cVar2 = diag_debounce_idx8;
  diag_debounce_idx8 = cVar2 + '\x01';
  return uVar3;
}



//////// lib_dec_byte_timers @ 139a06  size 2
// callers: 13995a 1399d0

/* [high/b33] thunk of 0x138f1a: decrement a block of byte down-counters toward 0 */

void lib_dec_byte_timers(ushort param_1,short param_2)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) != '\0') {
      *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) =
           *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + -1;
    }
    param_1 = param_1 + 1;
  }
  return;
}



//////// lib_dec_byte_timers_impl @ 139a16  size 20
// callers: 

/* [high/b33] decrement a block of byte down-counters toward 0 (floor at 0) */

void lib_dec_byte_timers_impl(ushort param_1,short param_2)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) != '\0') {
      *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) =
           *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + -1;
    }
    param_1 = param_1 + 1;
  }
  return;
}



//////// out_pwm3_gauge_init @ 139a1c  size 46
// callers: 12c516

/* [med/b33] if cfg 0x341 bit7 set, set up P7.3 PWM3 output; copy IAT to 0xE22F */

byte out_pwm3_gauge_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = sens_iat;
  gauge_iat_peak = uVar1;
  if ((immo_option_byte & 0x80) != 0) {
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
  return immo_option_byte & 0x80;
}



//////// out_pwm3_gauge_reset1 @ 139a4a  size 6
// callers: 12c3ca

/* [high/b33] reset-path wrapper calling gauge-model reset 0x1392bc */

void out_pwm3_gauge_reset1(void)

{
  out_gauge_model_reset();
  return;
}



//////// out_pwm3_gauge_reset2 @ 139a50  size 6
// callers: 12c5e8

/* [high/b33] reset-path wrapper calling gauge-model reset 0x1392bc */

void out_pwm3_gauge_reset2(void)

{
  out_gauge_model_reset();
  return;
}



//////// out_gauge_thermal_model @ 139a56  size 716
// callers: 13951c

/* [low/b33] job2 128ms: IAT/coolant/battery thermal-warning model -> level 0xE22D (0..3), out
   0xE50C */

short out_gauge_thermal_model(void)

{
  char cVar1;
  undefined2 uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  undefined1 uVar7;
  ushort uVar8;
  undefined2 uVar9;
  short sVar10;
  
  uVar7 = gauge_iat_peak;
  uVar8 = lib_sub_u8_floor0(uVar7,0x18);
  uVar8 = (uVar8 & 0xff) * 4;
  if (0xff < uVar8) {
    uVar8 = 0xff;
  }
  gauge_iat_index = (char)uVar8;
  bVar5 = eng_speed_rpm32;
  if (bVar5 < 0x15) {
    uVar8 = 0;
  }
  else {
    bVar5 = eng_speed_rpm32;
    uVar8 = (ushort)bVar5 * 3 - 0x3c;
  }
  if (0xff < uVar8) {
    uVar8 = 0xff;
  }
  gauge_rpm_index = (char)uVar8;
  bVar4 = gauge_iat_peak;
  bVar5 = sens_iat;
  if (bVar5 <= bVar4) {
    uVar7 = sens_iat;
    gauge_iat_peak = uVar7;
  }
  if (((out_p85_option & 0x80) == 0) || (uVar8 = sys_mode_fd1e, (uVar8 & 1) == 0)) {
    uVar8 = eep_flags_fd48;
    eep_flags_fd48 = uVar8 & 0x7fff;
  }
  else {
    uVar7 = gauge_iat_index;
    uVar7 = lib_interp1d_u8_equidistant(0x1c5e,0x5dac,uVar7);
    bVar3 = lib_sub_u8_floor0(uVar7,gauge_iat_thr);
    bVar5 = sens_coolant;
    bVar4 = sens_coolant;
    if (bVar3 == bVar4 || bVar3 < bVar5) {
      uVar7 = gauge_iat_index;
      bVar4 = lib_interp1d_u8_equidistant(0x1c5e,0x5dac,uVar7);
      bVar5 = sens_coolant;
      if (bVar4 < bVar5) {
        uVar8 = eep_flags_fd48;
        eep_flags_fd48 = uVar8 & 0x7fff;
      }
    }
    else {
      uVar8 = eep_flags_fd48;
      eep_flags_fd48 = uVar8 | 0x8000;
    }
  }
  uVar8 = sys_mode_fd1e;
  if ((uVar8 & 1) == 0) {
    uVar9 = adc_batt_filt;
    gauge_batt_filt = uVar9;
    gauge_batt_init_flag = gauge_batt_init;
  }
  else {
    cVar6 = gauge_batt_init_flag;
    if (cVar6 == '\0') {
      uVar9 = gauge_batt_filt;
      uVar2 = adc_batt_filt;
      uVar9 = lib_lerp_u16(uVar9,uVar2,(ushort)gauge_batt_lerp << 8);
      gauge_batt_filt = uVar9;
    }
    else {
      uVar9 = adc_batt_filt;
      gauge_batt_filt = uVar9;
    }
  }
  cVar6 = gauge_batt_init_flag;
  if (cVar6 == '\0') {
    uVar7 = gauge_rpm_index;
    bVar5 = lib_interp1d_u8_equidistant(0x1c67,0x5dac,uVar7);
    gauge_threshold = bVar5;
    uVar8 = gauge_batt_filt;
    if (uVar8 >> 8 < (ushort)bVar5) {
      uVar9 = gauge_integ_up;
      uVar8 = gauge_batt_filt;
      bVar5 = gauge_threshold;
      uVar9 = lib_add_u16_sat(uVar9,((ushort)bVar5 - (uVar8 >> 8)) * (ushort)gauge_integ_up_gain);
      gauge_integ_up = uVar9;
      gauge_integ_dn = 0;
    }
    else {
      uVar9 = gauge_integ_dn;
      bVar5 = gauge_threshold;
      uVar9 = lib_add_u16_sat(uVar9,((uVar8 >> 8) - (ushort)bVar5) * (ushort)gauge_integ_dn_gain);
      gauge_integ_dn = uVar9;
      gauge_integ_up = 0;
    }
  }
  else {
    gauge_integ_dn = 0;
    gauge_integ_up = 0;
  }
  uVar8 = sys_mode_fd1e;
  if ((uVar8 & 1) == 0) {
    gauge_immo_ok_flag = gauge_immo_ok_init;
  }
  else {
    uVar8 = DAT_00fd14;
    if ((uVar8 & 0x200) == 0) {
      uVar8 = DAT_00fd14;
      if ((uVar8 & 8) == 0) {
        uVar8 = fuel_film_flags;
        fuel_film_flags = uVar8 | 1;
      }
      else {
        uVar8 = fuel_film_flags;
        fuel_film_flags = uVar8 & 0xfffe;
      }
    }
    else {
      uVar8 = DAT_00fd14;
      if ((uVar8 & 0x400) == 0) {
        uVar8 = fuel_film_flags;
        fuel_film_flags = uVar8 | 1;
      }
      else {
        uVar8 = immo_status_word;
        if ((((uVar8 & 1) == 0) && (uVar8 = DAT_00fd14, (uVar8 & 0x800) == 0)) &&
           (cVar6 = gauge_immo_ok_flag, cVar6 != '\0')) {
          uVar8 = fuel_film_flags;
          fuel_film_flags = uVar8 & 0xfffe;
        }
        else {
          uVar8 = fuel_film_flags;
          fuel_film_flags = uVar8 | 1;
        }
      }
    }
  }
  uVar8 = fuel_film_flags;
  if ((uVar8 & 1) == 0) {
    gauge_level_hold_flag = gauge_level_hold_init;
  }
  else {
    uVar8 = eep_flags_fd48;
    if ((uVar8 & 0x8000) == 0) {
      cVar6 = gauge_warn_level;
      if ((cVar6 != '\0') && (cVar1 = gauge_level_hold_flag, cVar1 == '\0')) {
        if (cVar6 == '\0') {
          cVar6 = '\0';
        }
        else {
          cVar6 = gauge_warn_level;
          cVar6 = cVar6 + -1;
        }
        gauge_warn_level = cVar6;
        gauge_level_hold_flag = gauge_level_hold_init;
      }
    }
    else {
      gauge_level_hold_flag = gauge_level_hold_init;
      uVar8 = gauge_integ_dn;
      if (gauge_integ_dn_thr < uVar8) {
        bVar5 = gauge_warn_level;
        if (bVar5 < 3) {
          cVar6 = gauge_warn_level;
          cVar6 = cVar6 + '\x01';
        }
        else {
          cVar6 = '\x03';
        }
        gauge_warn_level = cVar6;
        gauge_integ_dn = 0;
      }
      else {
        uVar8 = gauge_integ_up;
        if (gauge_integ_up_thr < uVar8) {
          cVar6 = gauge_warn_level;
          if (cVar6 == '\0') {
            cVar6 = '\0';
          }
          else {
            cVar6 = gauge_warn_level;
            cVar6 = cVar6 + -1;
          }
          gauge_warn_level = cVar6;
          gauge_integ_up = 0;
        }
      }
    }
  }
  uVar8 = eep_flags_fd48;
  if ((uVar8 & 0x8000) == 0) {
    cVar6 = gauge_warn_level;
    if ((cVar6 == '\0') && (cVar6 = gauge_level_hold_flag, cVar6 == '\0')) {
      uVar8 = eep_flags_fd48;
      eep_flags_fd48 = uVar8 & 0xbfff;
    }
  }
  else {
    uVar8 = eep_flags_fd48;
    eep_flags_fd48 = uVar8 | 0x4000;
  }
  uVar8 = eep_flags_fd48;
  if ((uVar8 & 0x4000) == 0) {
    idle_up_e22e = 0;
  }
  else {
    uVar7 = sens_coolant;
    uVar7 = lib_interp1d_u8_equidistant(0x1c83,0x5dac,uVar7);
    idle_up_e22e = uVar7;
  }
  cVar6 = gauge_warn_level;
  if (cVar6 == '\0') {
    gauge_model_out = 0;
    sVar10 = 0;
  }
  else {
    cVar6 = gauge_warn_level;
    if (cVar6 == '\x01') {
      gauge_level_factor = gauge_level_factor_1;
    }
    else if (cVar6 == '\x02') {
      gauge_level_factor = gauge_level_factor_2;
    }
    else if (cVar6 == '\x03') {
      gauge_level_factor = gauge_level_factor_3;
    }
    else {
      gauge_level_factor = 0;
    }
    uVar7 = gauge_rpm_index;
    uVar8 = lib_interp1d_u8_equidistant(0x1c7a,0x5dac,uVar7);
    bVar5 = gauge_level_factor;
    sVar10 = (uVar8 & 0xff) * (ushort)bVar5;
    gauge_model_out = sVar10;
  }
  return sVar10;
}



//////// out_pwm3_gauge_drive @ 139d22  size 150
// callers: 132fca 139484

/* [med/b33] task4 32ms: drive P7.3 PWM3 period/pulse from gauge level 0xE22D (gated by cfg 0x341
   bit7) */

ushort out_pwm3_gauge_drive(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = immo_option_byte & 0x80;
  if ((immo_option_byte & 0x80) != 0) {
    uVar4 = DAT_00fd32;
    if ((uVar4 & 0x4000) == 0) {
      uVar4 = DAT_00fd6e;
      if ((uVar4 & 0x800) == 0) {
        pwm3_period = 0x222e;
      }
      else {
        pwm3_period = 10000;
      }
      cVar1 = gauge_warn_level;
      if (cVar1 == '\0') {
        pwm3_pulse = 0x9c4;
      }
      else if (cVar1 == '\x01') {
        pwm3_pulse = 0xea6;
      }
      else if (cVar1 == '\x02') {
        pwm3_pulse = 5000;
      }
      else if (cVar1 == '\x03') {
        pwm3_pulse = 0x186a;
      }
    }
    else {
      uVar2 = diag_act_pwm_duty;
      pwm3_pulse = uVar2;
      uVar2 = diag_act_pwm_period;
      pwm3_period = uVar2;
    }
    uVar4 = pwm3_period;
    uVar3 = DAT_00fa28;
    if (uVar4 != uVar3) {
      __atomic(3);
      uVar2 = pwm3_pulse;
      PW3 = uVar2;
      PP3 = uVar4 - 1;
      uVar4 = pwm3_period;
      DAT_00fa28 = uVar4;
      return uVar4;
    }
    uVar2 = pwm3_pulse;
    PW3 = uVar2;
  }
  return uVar4;
}



//////// out_gauge_model_reset @ 139db8  size 28
// callers: 139a4a 139a50

/* [high/b33] reset gauge thermal model state (integrators, level, FD4A bits) */

void out_gauge_model_reset(void)

{
  ushort uVar1;
  
  gauge_integ_up = 0;
  gauge_integ_dn = 0;
  gauge_threshold = 0;
  gauge_warn_level = 0;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0x7fff;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xbfff;
  idle_up_e22e = 0;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 | 1;
  return;
}



//////// os_stub_ret_1392d8 @ 139dd4  size 2
// callers: 12c516

/* [high/b33] empty stub (RET only), unused init slot */

void os_stub_ret_1392d8(void)

{
  return;
}



//////// fuel_inj_reset_pw @ 139dd6  size 20
// callers: 12c5e8

/* [high/b34] zero E518/E51A/E51C/E520 and clear FD4A.5 at reset */

void fuel_inj_reset_pw(void)

{
  ushort uVar1;
  
  inj_eff_pw = 0;
  inj_deadtime = 0;
  inj_pw_max = 0;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 & 0xfffd;
  fuel_eff_pw = 0;
  return;
}



//////// inj_calc_prime @ 139dea  size 240
// callers: 13a2aa 13a2d6 13a20c

/* [med/b34] priming pulse E234 from curves 0x1D4E/0x1D59 */

ushort inj_calc_prime(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 in_r4;
  undefined1 uVar7;
  undefined2 uVar5;
  ushort uVar6;
  short sVar8;
  
  uVar7 = (undefined1)((ushort)in_r4 >> 8);
  uVar6 = CONCAT11(uVar7,inj_prime_const_1d4c);
  inj_prime_const_1d4c = inj_prime_const_1d4c;
  uVar3 = fuel_film_flags;
  if (((uVar3 & 4) == 0) || (uVar3 = eng_throttle_flags, (uVar3 & 1) != 0)) {
    inj_prime_pw = 0;
  }
  else {
    uVar6 = DAT_00fd8c;
    if (((uVar6 & 0x800) == 0) && (uVar6 = DAT_00fd8c, (uVar6 & 0x2000) == 0)) {
      uVar7 = sens_coolant;
      lib_axis_search_u8_x(0x5db9,uVar7);
      bVar1 = fuel_restart_factor_out;
      bVar2 = fuel_restart_factor_out;
      sVar8 = ((ushort)bVar2 + ((ushort)inj_prime_restart_gain * (ushort)bVar1 >> 8)) -
              (ushort)inj_prime_restart_gain;
      if (sVar8 < 0) {
        sVar8 = 0;
      }
      uVar6 = lib_interp1d_u8((short)&inj_prime_clt);
      bVar1 = load_baro_inv;
      uVar5 = lib_sub_u16_floor0(0x8000,(ushort)fuel_crank_baro_gain * (ushort)bVar1);
      uVar6 = lib_mul_u16_q15_sat(sVar8 * (uVar6 & 0xff),uVar5);
      uVar6 = uVar6 >> 8;
      uVar3 = PSW;
      if ((uVar3 & 2) != 0) {
        uVar6 = uVar6 + 1;
      }
      if (0xff < uVar6) {
        uVar6 = 0xff;
      }
      inj_prime_pw = (char)uVar6;
    }
    else {
      uVar6 = CONCAT11(uVar7,inj_prime_default);
      inj_prime_pw = inj_prime_default;
    }
  }
  uVar6 = CONCAT11((char)(uVar6 >> 8),sens_opt_byte_13d) & 0xff80;
  if ((sens_opt_byte_13d & 0x80) != 0) {
    bVar1 = sens_coolant;
    uVar6 = CONCAT11((char)(uVar6 >> 8),bVar1);
    if (((bVar1 <= inj_prime_batt_clt_thresh) &&
        (bVar1 = sens_iat, bVar1 <= inj_prime_batt_clt_thresh)) &&
       (uVar3 = DAT_00fd8c, (uVar3 & 0x4000) == 0)) {
      uVar7 = fuel_batt_corr;
      uVar4 = lib_interp1d_u8_equidistant((short)&inj_prime_batt,0x5dac,uVar7);
      uVar7 = inj_prime_pw;
      uVar6 = lib_mul_u8_q7_sat(uVar7,uVar4);
      inj_prime_pw = (char)uVar6;
      uVar3 = fuel_film_flags;
      fuel_film_flags = uVar3 | 2;
    }
  }
  return uVar6;
}



//////// fuel_calc_pulse @ 139eda  size 318
// callers: 13a692

/* [high/b34] cranking fuel E51E / running fuel, vacuum corr, E518, dead time E51A, max E51C */

void fuel_calc_pulse(void)

{
  short sVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  bVar3 = inj_deadtime_batt;
  uVar4 = lib_add_u16_sat(inj_deadtime_base,(ushort)bVar3 << 1);
  inj_deadtime = uVar4;
  uVar6 = fuel_cut_flags;
  if ((uVar6 & 2) == 0) {
    uVar5 = fuel_apply_corrections();
    uVar6 = fuel_crank;
    if (uVar5 < uVar6) {
      uVar5 = fuel_crank;
    }
  }
  else {
    uVar2 = sens_coolant;
    lib_axis_search_u8_x(0x5dcf,uVar2);
    uVar5 = lib_interp1d_u8((short)&fuel_crank_clt);
    sVar1 = crank_rpm_word;
    uVar6 = sVar1 + -0x40 >> 2;
    if ((short)uVar6 < 0x100) {
      if ((short)uVar6 < 0) {
        uVar6 = 0;
      }
    }
    else {
      uVar6 = 0xff;
    }
    fuel_dbg_crank_rpm_idx = (char)uVar6;
    uVar6 = lib_interp1d_u8_equidistant((short)&fuel_crank_rpm,0x5dac,uVar6 & 0xff);
    sVar1 = (uVar5 & 0xff) * (uVar6 & 0xff);
    bVar3 = load_baro_inv;
    uVar4 = lib_mul_u16_q15_sat(sVar1,(ushort)fuel_crank_baro_gain * (ushort)bVar3);
    uVar4 = lib_sub_u16_floor0(sVar1,uVar4);
    bVar3 = fuel_restart_factor_out;
    uVar4 = lib_mul_u16_q8_sat16(uVar4,(ushort)bVar3 << 1);
    fuel_crank = uVar4;
    uVar6 = fuel_film_flags;
    if ((uVar6 & 2) != 0) {
      uVar2 = fuel_batt_corr;
      uVar6 = lib_interp1d_u8_equidistant((short)&fuel_crank_batt,0x5dac,uVar2);
      uVar4 = fuel_crank;
      uVar4 = lib_mul_u16_q8_sat16(uVar4,(uVar6 & 0xff) << 1);
      fuel_crank = uVar4;
    }
    uVar5 = fuel_crank;
  }
  fuel_eff_pw = uVar5;
  bVar3 = fuel_vacuum_corr;
  uVar4 = lib_mul_u16_q8_sat16(uVar5,0x100 - (ushort)bVar3);
  inj_eff_pw = uVar4;
  uVar6 = DAT_00fd16;
  if ((uVar6 & 0x10) == 0) {
    uVar4 = fuel_eff_pw;
  }
  else {
    uVar2 = lam_purge_pair_split;
    uVar4 = fuel_eff_pw;
    uVar4 = lib_muldiv_u16_sat(uVar2,uVar4,0x80);
  }
  uVar6 = lib_add_u16_s16_sat(uVar4,inj_pw_max_offset);
  uVar4 = crank_t180;
  uVar5 = lib_mul_u16_q8_sat16(0x400,uVar4);
  if (uVar5 < uVar6) {
    uVar6 = uVar5;
  }
  inj_pw_max = uVar6;
  return;
}



//////// fuel_crank_decay @ 13a018  size 116
// callers: 139148

/* [med/b34] decay cranking fuel E51E, EOI blend E237 ramp */

short fuel_crank_decay(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  
  sVar5 = fuel_crank;
  if ((sVar5 != 0) && (uVar4 = fuel_cut_flags, (uVar4 & 2) == 0)) {
    uVar1 = sens_coolant;
    uVar4 = lib_interp1d_u8_equidistant((short)&fuel_crank_decay,0x5dad,uVar1);
    uVar3 = fuel_crank;
    sVar5 = lib_sub_u16_floor0(uVar3,(uVar4 & 0xff) << 4);
    fuel_crank = sVar5;
  }
  uVar4 = fuel_cut_flags;
  if ((uVar4 & 2) == 0) {
    uVar4 = eng_throttle_flags;
    if (((uVar4 & 0x40) == 0) || (bVar2 = sens_coolant, bVar2 <= inj_eoi_blend_clt_thresh)) {
      uVar4 = -(ushort)inj_eoi_blend_dn_rate;
    }
    else {
      uVar4 = (ushort)inj_eoi_blend_up_rate;
    }
    bVar2 = inj_eoi_blend;
    sVar5 = uVar4 + bVar2;
    if (sVar5 < 0x100) {
      if (sVar5 < 0) {
        sVar5 = 0;
      }
    }
    else {
      sVar5 = 0xff;
    }
    inj_eoi_blend = (char)sVar5;
  }
  else {
    inj_eoi_blend = 0;
  }
  return sVar5;
}



//////// inj_calc_eoi_angle @ 13a08c  size 82
// callers: 139484

/* [med/b34] end-of-injection angle E236 blend of curves 0x1D97/0x1DAB */

byte inj_calc_eoi_angle(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  
  lib_axis_save_x();
  uVar3 = lib_interp1d_u8((short)&inj_eoi_angle_b);
  bVar2 = inj_eoi_blend;
  sVar1 = (uVar3 & 0xff) * (ushort)bVar2;
  uVar3 = lib_interp1d_u8((short)&inj_eoi_angle_a,sVar1);
  bVar2 = inj_eoi_blend;
  inj_eoi_angle = (char)(sVar1 + (uVar3 & 0xff) * (0xff - (ushort)bVar2) >> 8);
  if ((ign_final_mode_opts & 0x80) != 0) {
    inj_eoi_angle = inj_eoi_angle_fixed;
  }
  return ign_final_mode_opts & 0x80;
}



//////// inj_calc_extra_pulse @ 13a0de  size 132
// callers: 13a648

/* [med/b34] per-cyl accel tip-in extra injection E59A from predicted-vs-cyl load */

undefined2 inj_calc_extra_pulse(ushort param_1)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  uVar5 = eng_throttle_flags;
  if ((((uVar5 & 0x20) == 0) &&
      (((uVar5 = DAT_00fd8c, (uVar5 & 0x1000) == 0 ||
        (uVar5 = diag_fault_flags, (uVar5 & 0x1000) == 0)) && (uVar5 = DAT_00fd48, (uVar5 & 1) != 0)
       ))) && (((sVar4 = fuel_crank, sVar4 == 0 &&
                (bVar1 = load_map_pred,
                (short)(ushort)inj_extra_load_diff_thresh <
                (short)((ushort)bVar1 - (param_1 & 0xff)))) &&
               (bVar1 = load_map_pred,
               param_1 * 0x100 < (ushort)bVar1 * (ushort)inj_extra_load_ratio)))) {
    uVar2 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant(0x1d07,0x5dac,uVar2);
    bVar1 = load_map_pred;
    bVar3 = inj_deadtime_batt;
    uVar6 = lib_add_u16_sat((uVar5 & 0xff) * ((ushort)bVar1 - (param_1 & 0xff)) + (ushort)bVar3 * 2,
                            inj_deadtime_base);
  }
  else {
    uVar6 = 0;
  }
  inj_extra_pulse = uVar6;
  return uVar6;
}



//////// fuel_apply_corrections @ 13a162  size 168
// callers: 139eda

/* [high/b34] base fuel x lambda/purge + wall film x enrichment x adaptives -> E520 */

void fuel_apply_corrections(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar3 = lam_factor;
  bVar1 = lam_purge_factor;
  sVar2 = lib_add_u16_sat(uVar3 >> 6,(ushort)bVar1 * 3);
  uVar4 = fuel_base;
  uVar3 = lib_mul_u16_q8_sat16(uVar4,sVar2 + 0x100);
  uVar4 = fuel_wallfilm;
  uVar4 = lib_add_u16_s16_sat(((uVar3 & 4) >> 2) + (uVar3 >> 3),uVar4);
  if ((fuel_options & 2) != 0) {
    uVar4 = lib_mul_u16_q8_sat16(uVar4,0x200);
  }
  bVar1 = fuel_enrich;
  uVar3 = lib_mul_u16_q8_sat16(uVar4,(ushort)bVar1 * 8 + 0x100);
  bVar1 = lam_adapt_mul;
  uVar3 = lib_mul_u16_q8_sat16((uVar3 & 1) + (uVar3 >> 1),bVar1 + 0x100);
  bVar1 = lam_adapt_add;
  uVar4 = lib_add_u16_s16_sat(uVar3 - (uVar3 >> 2),bVar1 - 0x80);
  lib_mul_u16_q8_sat16(uVar4,0x200);
  return;
}



//////// fuel_inj_nop1 @ 13a20a  size 2
// callers: 12c516

/* [high/b34] empty stub (RET) in init_modules_list1 */

void fuel_inj_nop1(void)

{
  return;
}



//////// inj_prime_reset_and_fire @ 13a20c  size 158
// callers: 12c5e8

/* [med/b34] reset inj state/arrays and fire priming pulse at key-on restart */

void inj_prime_reset_and_fire(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  inj_state = 0x10;
  uVar4 = DAT_00fd48;
  DAT_00fd48 = uVar4 & 0xfffe;
  inj_start_delay_cnt = 0;
  inj_start_event_cnt = 0;
  uVar4 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar4 | 0x400;
  uVar4 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar4 | 0x800;
  uVar4 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar4 | 0x1000;
  uVar4 = ign_coil_dwell_flags;
  ign_coil_dwell_flags = uVar4 | 0x2000;
  uVar4 = 0;
  do {
    uVar1 = uVar4 << 2;
    *(undefined2 *)((int3)&inj_src_ptr_early0 + (uint3)uVar1) = 0xe568;
    *(undefined2 *)((int3)&inj_pw_calc_early0 + (uint3)uVar1) = 0;
    *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)uVar1) = 0;
    (&inj_angle_early0)[uVar4 << 1] = 0;
    *(undefined2 *)((int3)&inj_src_ptr_main0 + (uint3)uVar1) = 0xe568;
    *(undefined2 *)((int3)&inj_pw_calc_main0 + (uint3)uVar1) = 0;
    *(undefined2 *)((int3)&inj_pw_slot0 + (uint3)uVar1) = 0;
    (&inj_angle_start0)[uVar4 << 1] = 0;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 4);
  inj_pw_common = 0;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 | 0x2000;
  uVar4 = DAT_00fd48;
  DAT_00fd48 = uVar4 & 0xffef;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0x7fff;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 | 8;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 | 0x10;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 | 0x20;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 | 0x40;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xff7f;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xfeff;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xfdff;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xfbff;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xfffb;
  inj_calc_prime();
  uVar4 = fuel_cut_flags;
  if (((uVar4 & 0x800) == 0) && (cVar2 = inj_prime_pw, cVar2 != '\0')) {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  else {
    uVar4 = PSW;
    PSW = uVar4 | 0x40;
  }
  uVar3 = fuel_film_flags;
  uVar1 = PSW;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xbfff | ((uVar1 & 0x40) >> 6) << 0xe;
  inj_prime_publish();
  return;
}



//////// inj_prime_fire_poweron @ 13a2aa  size 36
// callers: 12c3ca

/* [med/b34] fire priming pulse once at power-on (FD4A.6) */

void inj_prime_fire_poweron(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar2 = fuel_film_flags;
  if ((uVar2 & 4) == 0) {
    uVar2 = fuel_film_flags;
    fuel_film_flags = uVar2 | 4;
    inj_calc_prime();
    uVar2 = fuel_cut_flags;
    if (((uVar2 & 0x800) == 0) && (cVar1 = inj_prime_pw, cVar1 != '\0')) {
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf;
    }
    else {
      uVar2 = PSW;
      PSW = uVar2 | 0x40;
    }
    uVar3 = fuel_film_flags;
    uVar4 = PSW;
    uVar2 = fuel_film_flags;
    fuel_film_flags = uVar2 & 0xbfff | ((uVar4 & 0x40) >> 6) << 0xe;
    inj_prime_publish();
  }
  return;
}



//////// inj_clear_common_pulse @ 13a2ce  size 8
// callers: 12c4ac

/* [high/b34] zero inj_pw_common E536, set FD4C.1 at power-down */

void inj_clear_common_pulse(void)

{
  ushort uVar1;
  
  inj_pw_common = 0;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 | 0x2000;
  return;
}



//////// inj_state_machine @ 13a2d6  size 326
// callers: 13932a

/* [med/b34] injection state E534: prime/run/overrun-cut resume */

void inj_state_machine(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  undefined1 uVar6;
  
  sVar1 = inj_state;
  if (sVar1 == 0x10) {
    uVar2 = ign_coil_dwell_flags;
    if ((uVar2 & 0x200) != 0) {
      inj_calc_cyl_pulses();
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xfff7;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xffef;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xffdf;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xffbf;
      inj_load_isr_vars();
      inj_state = 0x20;
    }
  }
  else if (sVar1 == 0x50) {
    uVar2 = fuel_cut_flags;
    if ((uVar2 & 8) != 0) {
      inj_resume_cyl = 0;
      inj_resume_timer = 0;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0x7fff;
      inj_state = 0x60;
    }
  }
  else if (sVar1 == 0x60) {
    uVar2 = fuel_cut_flags;
    if ((uVar2 & 8) == 0) {
      uVar2 = fuel_cut_flags;
      fuel_cut_flags = uVar2 & 0xfeff;
      uVar2 = fuel_cut_flags;
      fuel_cut_flags = uVar2 & 0xffef;
      uVar2 = fuel_cut_flags;
      fuel_cut_flags = uVar2 & 0xffbf;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0x7fff;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xff7f;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xfeff;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xfdff;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xfbff;
      inj_state = 0x50;
    }
  }
  else {
    uVar2 = DAT_00fd48;
    if ((uVar2 & 1) != 0) {
      inj_state = 0x50;
    }
  }
  sVar1 = inj_state;
  if (sVar1 == 0x10) {
    inj_calc_prime();
    uVar2 = fuel_cut_flags;
    if (((uVar2 & 0x800) == 0) && (cVar5 = inj_prime_pw, cVar5 != '\0')) {
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf;
    }
    else {
      uVar2 = PSW;
      PSW = uVar2 | 0x40;
    }
    uVar3 = fuel_film_flags;
    uVar4 = PSW;
    uVar2 = fuel_film_flags;
    fuel_film_flags = uVar2 & 0xbfff | ((uVar4 & 0x40) >> 6) << 0xe;
    inj_prime_publish();
    return;
  }
  if (sVar1 == 0x50) {
    inj_calc_cyl_pulses();
    inj_load_isr_vars();
    inj_capture_cyl_load();
    return;
  }
  if (sVar1 == 0x60) {
    uVar2 = fuel_film_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar6 = inj_resume_timer;
      cVar5 = lib_sub_u8_floor0(uVar6,1);
      inj_resume_timer = cVar5;
      if (cVar5 == '\0') {
        uVar6 = eng_speed_rpm32;
        uVar6 = lib_interp1d_u8_equidistant((short)&fuel_cut_resume_step,0x5dac,uVar6);
        inj_resume_timer = uVar6;
        inj_dbg_resume_step = uVar6;
        cVar5 = inj_resume_timer;
        if (cVar5 == '\0') {
          uVar2 = fuel_film_flags;
          fuel_film_flags = uVar2 | 0x8000;
          uVar2 = fuel_film_flags;
          fuel_film_flags = uVar2 | 0x80;
          uVar2 = fuel_film_flags;
          fuel_film_flags = uVar2 | 0x100;
          uVar2 = fuel_film_flags;
          fuel_film_flags = uVar2 | 0x200;
          uVar2 = fuel_film_flags;
          fuel_film_flags = uVar2 | 0x400;
        }
        else {
          cVar5 = inj_resume_cyl;
          if (cVar5 == '\0') {
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x80;
            cVar5 = inj_resume_cyl;
            inj_resume_cyl = cVar5 + '\x01';
          }
          else if (cVar5 == '\x01') {
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x100;
            cVar5 = inj_resume_cyl;
            inj_resume_cyl = cVar5 + '\x01';
          }
          else if (cVar5 == '\x02') {
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x200;
            cVar5 = inj_resume_cyl;
            inj_resume_cyl = cVar5 + '\x01';
          }
          else if (cVar5 == '\x03') {
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x400;
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x8000;
          }
          else {
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x8000;
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x80;
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x100;
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x200;
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 0x400;
          }
        }
      }
    }
    inj_calc_cyl_pulses();
    inj_load_isr_vars();
    inj_capture_cyl_load();
  }
  return;
}



//////// inj_start_sequence @ 13a41c  size 532
// callers: 139148

/* [med/b34] crank-synchronous start-phase per-cylinder enable sequence */

void inj_start_sequence(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  ushort uVar6;
  
  uVar6 = ign_coil_dwell_flags;
  if ((uVar6 & 0x200) == 0) {
    return;
  }
  uVar6 = DAT_00fd48;
  if ((uVar6 & 1) != 0) {
    bVar1 = eng_speed_rpm32;
    if (bVar1 < 0x5d) {
      uVar6 = os_task_enable;
      os_task_enable = uVar6 | 0x1000;
      return;
    }
    uVar6 = os_task_enable;
    os_task_enable = uVar6 & 0xefff;
    uVar6 = os_task_pending;
    os_task_pending = uVar6 & 0xefff;
    return;
  }
  uVar6 = DAT_00fd48;
  DAT_00fd48 = uVar6 | 0x10;
  cVar2 = inj_start_delay_cnt;
  if (cVar2 != '\0') {
    inj_start_delay_cnt = cVar2 + -1;
  }
  cVar2 = inj_start_event_cnt;
  if (cVar2 != '\0') {
    inj_start_event_cnt = cVar2 + -1;
  }
  bVar1 = crank_cyl_seg;
  uVar6 = (bVar1 + 1) % 4;
  sVar3 = inj_state;
  if (sVar3 == 0x20) {
    uVar4 = fuel_cut_flags;
    if ((uVar4 & 2) != 0) goto LAB_13a5e2;
    uVar5 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant(0x1d1a,0x5dac,uVar5);
    inj_start_event_cnt = uVar5;
    inj_state = 0x30;
    bVar1 = inj_start_event_cnt;
    if (1 < bVar1) goto LAB_13a5e2;
  }
  else if (sVar3 != 0x30) {
    if (((sVar3 == 0x40) || (sVar3 == 0x42)) || (sVar3 == 0x44)) {
      if (inj_start_cyl_delay == 0) {
        *(undefined2 *)((int3)&inj_src_ptr_early0 + (uint3)(uVar6 << 2)) = 0xe56a;
        *(undefined2 *)((int3)&inj_src_ptr_main0 + (uint3)(uVar6 << 2)) = 0xe54a;
        sVar3 = inj_state;
        inj_state = sVar3 + 2;
      }
      else {
        if (inj_start_cyl_delay < 0x3f) {
          inj_start_delay_cnt = inj_start_cyl_delay << 2;
        }
        else {
          inj_start_delay_cnt = 0xfc;
        }
        sVar3 = inj_state;
        inj_state = sVar3 + 1;
      }
    }
    else if (((sVar3 == 0x41) || (sVar3 == 0x43)) || (sVar3 == 0x45)) {
      cVar2 = inj_start_delay_cnt;
      if (cVar2 == '\0') {
        *(undefined2 *)((int3)&inj_src_ptr_early0 + (uint3)(uVar6 << 2)) = 0xe56a;
        *(undefined2 *)((int3)&inj_src_ptr_main0 + (uint3)(uVar6 << 2)) = 0xe54a;
        sVar3 = inj_state;
        inj_state = sVar3 + 1;
      }
      bVar1 = inj_start_delay_cnt;
      if (((ushort)bVar1 == (ushort)inj_start_cyl_delay * 4 - 3) ||
         (cVar2 = inj_start_delay_cnt, cVar2 == -7)) {
        cVar2 = crank_cyl_seg;
        if (cVar2 == '\x03') {
          uVar6 = ign_coil_dwell_flags;
          ign_coil_dwell_flags = uVar6 & 0xfbff;
        }
        else if (cVar2 == '\0') {
          uVar6 = ign_coil_dwell_flags;
          ign_coil_dwell_flags = uVar6 & 0xf7ff;
        }
        else if (cVar2 == '\x01') {
          uVar6 = ign_coil_dwell_flags;
          ign_coil_dwell_flags = uVar6 & 0xefff;
        }
      }
    }
    else if (sVar3 == 0x46) {
      inj_state = 0x47;
      inj_start_delay_cnt = 4;
      uVar6 = ign_coil_dwell_flags;
      ign_coil_dwell_flags = uVar6 & 0xfbff;
    }
    else if (sVar3 == 0x47) {
      cVar2 = inj_start_delay_cnt;
      if (cVar2 == '\x03') {
        uVar6 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar6 & 0xf7ff;
      }
      else if (cVar2 == '\x02') {
        uVar6 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar6 & 0xefff;
      }
      else if (cVar2 == '\x01') {
        uVar6 = ign_coil_dwell_flags;
        ign_coil_dwell_flags = uVar6 & 0xdfff;
      }
      else if (cVar2 == '\0') {
        uVar6 = DAT_00fd48;
        DAT_00fd48 = uVar6 | 1;
      }
    }
    goto LAB_13a5e2;
  }
  bVar1 = inj_start_event_cnt;
  if (((bVar1 < 2) && (uVar6 == 0)) && ((inj_start_opts & 0x10) == 0)) {
    inj_src_ptr_early0 = 0xe56a;
    inj_src_ptr_main0 = 0xe54a;
    inj_state = 0x40;
  }
LAB_13a5e2:
  sVar3 = inj_state;
  if ((sVar3 == 0x30) && (bVar1 = eng_speed_rpm32, bVar1 < inj_start_rpm_thresh)) {
    uVar5 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant(0x1d1a,0x5dac,uVar5);
    inj_start_event_cnt = uVar5;
  }
  inj_calc_cyl_pulses();
  inj_load_isr_vars();
  inj_capture_cyl_load();
  return;
}



//////// fuel_pw_common_filter @ 13a630  size 24
// callers: 1394ba

/* [low/b34] first-order filter of inj_pw_common into E54A (cal 0x1EC5) */

void fuel_pw_common_filter(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar1 = fuel_pw_common_filt;
  uVar2 = inj_pw_common;
  uVar2 = lib_lerp_u16(uVar1,uVar2,(ushort)fuel_pw_common_filt_k << 8);
  fuel_pw_common_filt = uVar2;
  return;
}



//////// os_task12_cyl @ 13a648  size 74
// callers: 

/* [high/b34] task bit12, per-cylinder extra-injection every 180 deg */

void os_task12_cyl(void)

{
  char cVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  
  cVar1 = crank_cyl_seg;
  if (cVar1 == '\0') {
    uVar4 = 1;
    uVar3 = inj_load_cap1;
  }
  else if (cVar1 == '\x01') {
    uVar4 = 2;
    uVar3 = inj_load_cap2;
  }
  else if (cVar1 == '\x02') {
    uVar4 = 3;
    uVar3 = inj_load_cap3;
  }
  else {
    if (cVar1 != '\x03') {
      return;
    }
    uVar4 = 0;
    uVar3 = inj_load_cap0;
  }
  uVar2 = inj_calc_extra_pulse(uVar3);
  inj_fire_async_pulse(uVar4,uVar2);
  return;
}



//////// inj_calc_cyl_pulses @ 13a692  size 1776
// callers: 13a2d6 13a41c

/* [high/b34] fuel-cut gating, min pulse, per-cyl split, dead time, start/early angles */

void inj_calc_cyl_pulses(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  char cVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  short sVar10;
  ushort uVar11;
  ushort uVar12;
  ushort local_16;
  undefined1 local_12;
  undefined1 local_11;
  ushort local_10;
  
  cVar4 = fuel_calc_base();
  fuel_calc_pulse();
  uVar7 = inj_eff_pw;
  uVar9 = inj_deadtime;
  uVar7 = lib_add_u16_sat(uVar7,uVar9);
  uVar12 = fuel_film_flags;
  fuel_film_flags = uVar12 & 0xf7ff;
  uVar12 = DAT_00fd48;
  DAT_00fd48 = uVar12 & 0xfff7;
  uVar12 = fuel_film_flags;
  fuel_film_flags = uVar12 | 0x1000;
  uVar12 = inj_eff_pw;
  if (uVar12 < inj_pw_min) {
    if ((fuel_options & 4) == 0) {
      uVar12 = DAT_00fd48;
      DAT_00fd48 = uVar12 | 8;
      uVar7 = inj_deadtime;
      uVar7 = lib_add_u16_sat(inj_pw_min,uVar7);
    }
    else {
      uVar12 = fuel_film_flags;
      fuel_film_flags = uVar12 | 0x800;
      uVar7 = 0;
    }
  }
  uVar12 = inj_eff_pw;
  if (uVar12 < inj_pw_small) {
    uVar12 = DAT_00fd48;
    DAT_00fd48 = uVar12 | 2;
  }
  else {
    uVar12 = DAT_00fd48;
    DAT_00fd48 = uVar12 & 0xfffd;
  }
  uVar12 = fuel_cut_flags;
  if (((((uVar12 & 0x400) != 0) || (uVar12 = fuel_cut_flags, (uVar12 & 0x800) != 0)) ||
      (uVar12 = eng_throttle_flags, (uVar12 & 0x80) == 0)) ||
     (((uVar12 = fuel_cut_flags, (uVar12 & 8) != 0 &&
       (uVar12 = fuel_film_flags, (uVar12 & 0x8000) != 0)) ||
      ((cVar4 != '\0' || (uVar12 = DAT_00fd20, (uVar12 & 0x200) != 0)))))) {
    uVar12 = fuel_film_flags;
    fuel_film_flags = uVar12 & 0xefff;
    uVar7 = 0;
  }
  inj_pw_common = uVar7;
  uVar12 = PSW;
  uVar11 = PSW;
  PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
  uVar11 = PSW;
  uVar12 = fuel_film_flags;
  fuel_film_flags = uVar12 & 0xdfff | ((uVar11 & 0x40) >> 6 ^ 1) << 0xd;
  uVar12 = fuel_film_flags;
  if ((((uVar12 & 0x1000) == 0) || (uVar12 = fuel_film_flags, (uVar12 & 0x800) != 0)) ||
     (uVar12 = DAT_00fd48, (uVar12 & 8) != 0)) {
    uVar12 = PSW;
    PSW = uVar12 | 0x40;
  }
  else {
    uVar12 = PSW;
    PSW = uVar12 & 0xffbf;
  }
  uVar12 = PSW;
  uVar12 = (uVar12 & 0x40) >> 6;
  uVar11 = DAT_00fd48;
  if ((uVar11 & 1) == 0) {
    uVar11 = inj_eff_pw;
    inj_pw_ref_half = uVar11 >> 1;
    uVar11 = inj_eff_pw;
    inj_pw_ref_early = (short)((uint)uVar11 * (uint)inj_pw_early_factor >> 8);
    uVar11 = ign_coil_dwell_flags;
    local_10 = (ushort)((uVar11 & 0x400) == 0);
    uVar11 = ign_coil_dwell_flags;
    if ((uVar11 & 0x800) == 0) {
      local_10 = local_10 + 1;
    }
    uVar11 = ign_coil_dwell_flags;
    if ((uVar11 & 0x1000) == 0) {
      local_10 = local_10 + 1;
    }
    uVar11 = ign_coil_dwell_flags;
    if ((uVar11 & 0x2000) == 0) {
      local_10 = local_10 + 1;
    }
    uVar11 = 0;
    do {
      if (uVar11 < local_10) {
        uVar1 = uVar11 << 2;
        *(undefined2 *)((int3)&inj_pw_calc_early0 + (uint3)uVar1) = 0;
        uVar9 = inj_eff_pw;
        *(undefined2 *)((int3)&inj_pw_calc_main0 + (uint3)uVar1) = uVar9;
        *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)uVar1) = 0;
      }
      else {
        uVar1 = uVar11 * 4 + 0xe56c;
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(undefined2 *)
              ((uint3)(*(ushort *)((int3)&inj_src_ptr_early0 + (uint3)(uVar11 << 2)) & 0x3fff) +
              0x108000);
        *(undefined2 *)((int3)&inj_pw_calc_main0 + (uint3)(uVar11 << 2)) =
             *(undefined2 *)
              ((uint3)(*(ushort *)((int3)&inj_src_ptr_main0 + (uint3)(uVar11 << 2)) & 0x3fff) +
              0x108000);
        if (uVar12 == 0) {
          uVar9 = inj_deadtime;
          uVar9 = lib_add_u16_sat(*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000),uVar9);
          *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)(uVar11 << 2)) = uVar9;
        }
        else {
          *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)(uVar11 << 2)) = uVar7;
        }
      }
      uVar11 = uVar11 + 1;
    } while (uVar11 < 4);
  }
  else {
    inj_pw_calc_early0 = 0;
    inj_pw_calc_early1 = 0;
    inj_pw_calc_early2 = 0;
    inj_pw_calc_early3 = 0;
    uVar11 = DAT_00fd40;
    if ((uVar11 & 0x1000) == 0) {
      uVar11 = DAT_00fd14;
      if ((uVar11 & 8) == 0) {
        uVar9 = inj_eff_pw;
        inj_pw_calc_main0 = uVar9;
        uVar9 = inj_eff_pw;
        inj_pw_calc_main1 = uVar9;
        uVar9 = inj_eff_pw;
        inj_pw_calc_main2 = uVar9;
        uVar9 = inj_eff_pw;
        inj_pw_calc_main3 = uVar9;
      }
      else {
        uVar11 = DAT_00fd14;
        if ((uVar11 & 0x80) == 0) {
          uVar11 = immo_status_word;
          if (((uVar11 & 0x80) == 0) && (bVar2 = sens_coolant, bVar2 < inj_pair_split_clt_thresh)) {
            uVar6 = fuel_enrich;
            bVar2 = fuel_enrich;
            if (bVar2 < 0x60) {
              cVar4 = fuel_enrich;
              cVar4 = cVar4 * '\x04' + -0x80;
            }
            else {
              cVar4 = -1;
            }
            uVar11 = lib_interp1d_u8_equidistant((short)&inj_pair_split_a_cold,0x5dac,cVar4);
            uVar11 = uVar11 & 0xff;
            local_16 = lib_interp1d_u8_equidistant((short)&inj_pair_split_b_cold,0x5dac,cVar4);
            local_16 = local_16 & 0xff;
          }
          else {
            uVar11 = DAT_00fd14;
            if ((uVar11 & 0x200) == 0) {
              uVar6 = load_baro_inv;
              uVar5 = lib_mul_u8_q8(inj_pair_split_baro_gain,uVar6);
              uVar6 = sens_map;
              uVar5 = lib_add_u8_sat(uVar6,uVar5);
              inj_dbg_pair_split_map = uVar5;
              uVar6 = eng_speed_rpm32;
              local_12 = lib_interp2d_u8_equidistant
                                   ((short)&inj_pair_split_a_map,0x5db1,uVar5,uVar6);
              uVar6 = eng_speed_rpm32;
              local_11 = lib_interp2d_u8_equidistant
                                   ((short)&inj_pair_split_b_map,0x5db1,uVar5,uVar6);
            }
            else {
              uVar11 = immo_status_word;
              if ((uVar11 & 0x80) == 0) {
                uVar6 = sens_coolant;
                local_12 = lib_interp1d_u8_equidistant((short)&inj_pair_split_a_clt,0x5dac,uVar6);
                uVar6 = sens_coolant;
                local_11 = lib_interp1d_u8_equidistant((short)&inj_pair_split_b_clt,0x5dac,uVar6);
              }
              else {
                uVar6 = sens_coolant;
                local_12 = lib_interp1d_u8_equidistant((short)&inj_pair_split_a_clt2,0x5dac,uVar6);
                uVar6 = sens_coolant;
                local_11 = lib_interp1d_u8_equidistant((short)&inj_pair_split_b_clt2,0x5dac,uVar6);
              }
            }
            cVar4 = lib_sub_u8_to_s8_sat(local_11,0x80);
            bVar2 = lam_purge_pair_split;
            sVar10 = lib_mul_s16_q14_sat((short)cVar4,
                                         (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
            if (sVar10 < 0x80) {
              cVar4 = lib_sub_u8_to_s8_sat(local_11,0x80);
              bVar2 = lam_purge_pair_split;
              sVar10 = lib_mul_s16_q14_sat((short)cVar4,
                                           (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
              if (sVar10 < -0x80) {
                cVar4 = -0x80;
              }
              else {
                cVar4 = lib_sub_u8_to_s8_sat(local_11,0x80);
                bVar2 = lam_purge_pair_split;
                cVar4 = lib_mul_s16_q14_sat((short)cVar4,
                                            (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
              }
            }
            else {
              cVar4 = '\x7f';
            }
            uVar11 = lib_add_u8_s8_sat(0x80,(short)cVar4);
            uVar11 = uVar11 & 0xff;
            cVar4 = lib_sub_u8_to_s8_sat(local_12,0x80);
            bVar2 = lam_purge_pair_split;
            sVar10 = lib_mul_s16_q14_sat((short)cVar4,
                                         (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
            if (sVar10 < 0x80) {
              cVar4 = lib_sub_u8_to_s8_sat(local_12,0x80);
              bVar2 = lam_purge_pair_split;
              sVar10 = lib_mul_s16_q14_sat((short)cVar4,
                                           (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
              if (sVar10 < -0x80) {
                cVar4 = -0x80;
              }
              else {
                cVar4 = lib_sub_u8_to_s8_sat(local_12,0x80);
                bVar2 = lam_purge_pair_split;
                cVar4 = lib_mul_s16_q14_sat((short)cVar4,
                                            (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
              }
            }
            else {
              cVar4 = '\x7f';
            }
            local_16 = lib_add_u8_s8_sat(0x80,(short)cVar4);
            local_16 = local_16 & 0xff;
          }
        }
        else {
          uVar11 = (ushort)inj_pair_split_fixed_a;
          local_16 = (ushort)inj_pair_split_fixed_b;
        }
        uVar9 = inj_eff_pw;
        uVar8 = lib_mul_u16_q8_sat16(uVar11 << 1,uVar9);
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16(local_16 << 1,uVar9,uVar8);
        uVar11 = DAT_00fd14;
        if ((uVar11 & 0x10) == 0) {
          inj_pw_calc_main0 = uVar8;
          inj_pw_calc_main1 = uVar8;
          inj_pw_calc_main2 = uVar9;
          inj_pw_calc_main3 = uVar9;
        }
        else {
          inj_pw_calc_main0 = uVar9;
          inj_pw_calc_main1 = uVar9;
          inj_pw_calc_main2 = uVar8;
          inj_pw_calc_main3 = uVar8;
        }
      }
    }
    else {
      uVar11 = out_dash_src_flag;
      if ((uVar11 & 0x80) == 0) {
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim << 1,uVar9);
        inj_pw_calc_main0 = uVar9;
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim1 << 1,uVar9);
        inj_pw_calc_main1 = uVar9;
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim2 << 1,uVar9);
        inj_pw_calc_main2 = uVar9;
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim3 << 1,uVar9);
        inj_pw_calc_main3 = uVar9;
      }
      else {
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim_cl << 1,uVar9);
        inj_pw_calc_main0 = uVar9;
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16((ushort)DAT_109d2a << 1,uVar9);
        inj_pw_calc_main1 = uVar9;
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16((ushort)DAT_109d2c << 1,uVar9);
        inj_pw_calc_main2 = uVar9;
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16((ushort)DAT_109d2e << 1,uVar9);
        inj_pw_calc_main3 = uVar9;
      }
    }
    inj_pw_early_slot0 = 0;
    inj_pw_early_slot1 = 0;
    inj_pw_early_slot2 = 0;
    inj_pw_early_slot3 = 0;
  }
  uVar11 = 0;
  do {
    if (uVar12 == 0) {
      uVar9 = inj_deadtime;
      uVar9 = lib_add_u16_sat(*(undefined2 *)((int3)&inj_pw_calc_main0 + (uint3)(uVar11 << 2)),uVar9
                             );
      *(undefined2 *)((int3)&inj_pw_slot0 + (uint3)(uVar11 << 2)) = uVar9;
    }
    else {
      *(undefined2 *)((int3)&inj_pw_slot0 + (uint3)(uVar11 << 2)) = uVar7;
    }
    uVar11 = uVar11 + 1;
  } while (uVar11 < 4);
  if ((((ign_final_mode_opts & 0x40) != 0) && (bVar2 = eng_speed_rpm32, inj_test_rpm_thresh < bVar2)
      ) && (uVar12 = DAT_00fd48, (uVar12 & 1) != 0)) {
    inj_pw_common = inj_pw_test;
    uVar12 = PSW;
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
    uVar11 = PSW;
    uVar12 = fuel_film_flags;
    fuel_film_flags = uVar12 & 0xdfff | ((uVar11 & 0x40) >> 6 ^ 1) << 0xd;
    inj_pw_slot0 = inj_pw_test;
    inj_pw_slot1 = inj_pw_test;
    inj_pw_slot2 = inj_pw_test;
    inj_pw_slot3 = inj_pw_test;
  }
  uVar12 = 0;
  do {
    uVar11 = *(ushort *)((int3)&inj_pw_slot0 + (uint3)(uVar12 << 2)) >> 2;
    uVar1 = crank_t180;
    uVar3 = crank_t180;
    if (uVar11 == uVar3 || uVar11 < uVar1) {
      uVar11 = DAT_00fd48;
      DAT_00fd48 = uVar11 & 0xfffb;
    }
    else {
      uVar11 = DAT_00fd48;
      DAT_00fd48 = uVar11 | 4;
    }
    uVar12 = uVar12 + 1;
  } while (uVar12 < 4);
  uVar12 = fuel_cut_flags;
  if ((uVar12 & 2) == 0) {
    uVar12 = 0;
    do {
      bVar2 = eng_speed_rpm32;
      sVar10 = lib_mul_u16_hi(*(undefined2 *)((int3)&inj_pw_slot0 + (uint3)(uVar12 << 2)),
                              (ushort)bVar2 * 0x11);
      bVar2 = inj_eoi_angle;
      sVar10 = (ushort)bVar2 - sVar10;
      if (sVar10 < 0x100) {
        if (sVar10 < 0) {
          uVar6 = 0;
        }
        else {
          uVar6 = (undefined1)sVar10;
        }
      }
      else {
        uVar6 = 0xff;
      }
      uVar6 = lib_clamp_u8(uVar6,4,0xf0);
      (&inj_angle_start0)[uVar12 << 1] = uVar6;
      (&inj_angle_early0)[uVar12 << 1] = 0;
      uVar12 = uVar12 + 1;
    } while (uVar12 < 4);
    uVar12 = DAT_00fd48;
    if ((uVar12 & 1) == 0) {
      uVar12 = 0;
      do {
        uVar11 = uVar12 * 2 + 0xe267;
        uVar6 = lib_clamp_u8(*(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x108000),0x7c,0xf0);
        *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x108000) = uVar6;
        bVar2 = eng_speed_rpm32;
        sVar10 = lib_mul_u16_hi(*(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)(uVar12 << 2)),
                                (ushort)bVar2 * 0x11);
        bVar2 = inj_eoi_angle;
        sVar10 = (ushort)bVar2 - sVar10;
        if (sVar10 < 0x100) {
          if (sVar10 < 0) {
            uVar6 = 0;
          }
          else {
            uVar6 = (undefined1)sVar10;
          }
        }
        else {
          uVar6 = 0xff;
        }
        cVar4 = lib_clamp_u8(uVar6,0x7c,0xf0);
        (&inj_angle_early0)[uVar12 << 1] = cVar4 + -0x78;
        uVar12 = uVar12 + 1;
      } while (uVar12 < 4);
    }
  }
  else {
    cVar4 = lib_clamp_u8(PTR_DAT_109d19._0_1_,4,0x78);
    uVar12 = 0;
    do {
      (&inj_angle_start0)[uVar12 << 1] = cVar4 + 'x';
      (&inj_angle_early0)[uVar12 << 1] = cVar4;
      uVar12 = uVar12 + 1;
    } while (uVar12 < 4);
  }
  return;
}



//////// inj_capture_cyl_load @ 13ad82  size 50
// callers: 13a2d6 13a41c

/* [med/b34] snapshot predicted load E164 into per-cyl E242..E245 per FDC2 bits */

void inj_capture_cyl_load(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = crank_intake_flags;
  if ((uVar2 & 1) != 0) {
    uVar1 = load_map_pred;
    inj_load_cap0 = uVar1;
  }
  uVar2 = crank_intake_flags;
  if ((uVar2 & 2) != 0) {
    uVar1 = load_map_pred;
    inj_load_cap1 = uVar1;
  }
  uVar2 = crank_intake_flags;
  if ((uVar2 & 4) != 0) {
    uVar1 = load_map_pred;
    inj_load_cap2 = uVar1;
  }
  uVar2 = crank_intake_flags;
  if ((uVar2 & 8) != 0) {
    uVar1 = load_map_pred;
    inj_load_cap3 = uVar1;
  }
  return;
}



//////// fuel_inj_nop2 @ 13adb4  size 2
// callers: 12c516

/* [high/b34] empty stub (RET) in init_modules_list1 */

void fuel_inj_nop2(void)

{
  return;
}



//////// fuel_wallfilm_init @ 13adb6  size 68
// callers: 12c5e8

/* [med/b34] reset wall-film (X-tau) model state at key-on restart */

void fuel_wallfilm_init(void)

{
  ushort uVar1;
  
  fuel_film_mass_factor = 0;
  fuel_film_rate = 0;
  fuel_film_target = 0;
  fuel_film_mass = 0;
  fuel_film_integ = 0;
  fuel_film_gain = 0;
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 & 0xfbff;
  fuel_wallfilm = 0;
  fuel_base = 0;
  fuel_film_as_subtimer = fuel_film_as_subtimer_init;
  fuel_film_as_counter = fuel_film_as_count_init;
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 | 0x100;
  fuel_trans_progress = 0xff;
  fuel_trans_decay_cnt = 0;
  return;
}



//////// fuel_wallfilm_params @ 13adfa  size 718
// callers: 1393f4

/* [med/b34] coolant-banded film mass/time-constant maps -> E258/E259/E25A */

void fuel_wallfilm_params(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  ushort uVar9;
  ushort uVar10;
  
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 2) == 0) {
    cVar2 = fuel_film_rpm_gate_state;
    if ((cVar2 == '\0') && (bVar3 = eng_speed_rpm32, fuel_film_rpm_gate <= bVar3)) {
      bVar3 = eng_speed_rpm32;
      if ((ushort)fuel_film_rpm_gate + (ushort)fuel_film_rpm_gate_hyst < (ushort)bVar3) {
        uVar9 = DAT_00fd48;
        DAT_00fd48 = uVar9 | 0x400;
      }
    }
    else {
      uVar9 = DAT_00fd48;
      DAT_00fd48 = uVar9 & 0xfbff;
    }
  }
  else {
    fuel_film_rpm_gate_state = fuel_film_crank_gate_init;
    uVar9 = DAT_00fd48;
    DAT_00fd48 = uVar9 & 0xfbff;
  }
  if (((fuel_film_model_opts & 1) == 0) || ((fuel_film_model_opts & 4) == 0)) {
    uVar7 = sens_coolant;
    uVar9 = lib_clamp_u8(uVar7,0x40,0xc1);
    uVar7 = load_map_pred;
    lib_axis_search_u8_y(0x5de1,uVar7);
    uVar5 = crank_rpm_x8;
    lib_axis_search_u16_x(0x342a,uVar5);
    uVar9 = ((uVar9 & 0xff) - 1 >> 5) << 1;
    uVar7 = lib_interp2d_u8(*(undefined2 *)((uint3)uVar9 + 0x112344));
    fuel_film_mass_lo = uVar7;
    uVar7 = lib_interp2d_u8(*(undefined2 *)((uint3)uVar9 + 0x112346));
    fuel_film_mass_hi = uVar7;
    uVar7 = lib_interp2d_u8(*(undefined2 *)((uint3)uVar9 + 0x112352));
    fuel_film_rate_lo = uVar7;
    uVar7 = lib_interp2d_u8(*(undefined2 *)((uint3)uVar9 + 0x112354));
    fuel_film_rate_hi = uVar7;
    bVar3 = sens_coolant;
    if (bVar3 < 0x41) {
      fuel_film_mass_hi = 0;
      uVar7 = fuel_film_mass_lo;
      fuel_film_mass_factor = uVar7;
      fuel_film_rate_hi = 0;
      uVar7 = fuel_film_rate_lo;
      fuel_film_rate = uVar7;
    }
    else {
      bVar3 = sens_coolant;
      if (bVar3 < 0xc1) {
        bVar3 = sens_coolant;
        sVar1 = (short)(bVar3 - 1) % 0x20 + 1;
        bVar4 = fuel_film_mass_hi;
        bVar3 = fuel_film_mass_lo;
        uVar7 = fuel_film_mass_lo;
        uVar9 = lib_add_u16_s16_sat(uVar7,(short)(((ushort)bVar4 - (ushort)bVar3) * sVar1) >> 5);
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        fuel_film_mass_factor = (char)uVar9;
        bVar4 = fuel_film_rate_hi;
        bVar3 = fuel_film_rate_lo;
        uVar7 = fuel_film_rate_lo;
        uVar9 = lib_add_u16_s16_sat(uVar7,(short)(((ushort)bVar4 - (ushort)bVar3) * sVar1) >> 5);
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        fuel_film_rate = (char)uVar9;
      }
      else {
        fuel_film_mass_lo = 0;
        uVar7 = fuel_film_mass_hi;
        fuel_film_mass_factor = uVar7;
        fuel_film_rate_lo = 0;
        uVar7 = fuel_film_rate_hi;
        fuel_film_rate = uVar7;
      }
    }
    uVar10 = fuel_film_target;
    uVar9 = fuel_film_mass;
    if (uVar10 < uVar9) {
      uVar7 = sens_coolant;
      uVar7 = lib_interp1d_u8_equidistant((short)&fuel_film_gain_decel,0x5dad,uVar7);
      fuel_film_gain = uVar7;
      uVar7 = sens_coolant;
      uVar7 = lib_interp1d_u8_equidistant((short)&fuel_film_tau_decel,0x5dad,uVar7);
      fuel_film_rate = uVar7;
    }
    else {
      uVar9 = DAT_00fd48;
      if ((uVar9 & 0x200) != 0) {
        uVar9 = DAT_00fd48;
        DAT_00fd48 = uVar9 & 0xfdff;
        uVar9 = dtc_ff_control_word;
        if ((uVar9 & 0x2000) == 0) {
          uVar9 = dtc_ff_control_word;
          dtc_ff_control_word = uVar9 & 0x7fff;
        }
        else {
          uVar9 = dtc_ff_control_word;
          dtc_ff_control_word = uVar9 | 0x8000;
        }
      }
      uVar9 = fuel_cut_flags;
      if ((uVar9 & 2) == 0) {
        uVar9 = dtc_ff_control_word;
        if ((uVar9 & 0x8000) == 0) {
          uVar7 = sens_coolant;
          lib_axis_search_u8_x(0x5dc5,uVar7);
          uVar6 = fuel_film_target;
          uVar5 = fuel_film_mass;
          uVar9 = lib_absdiff_u16(uVar6,uVar5);
          uVar10 = lib_interp1d_u16((short)&fuel_film_tipin_thresh_2);
          if ((uVar10 < uVar9) && (bVar3 = fuel_film_tipin_timer, fuel_film_tipin_thresh < bVar3)) {
            uVar9 = DAT_00fd48;
            DAT_00fd48 = uVar9 | 0x800;
            fuel_film_tipin_timer = fuel_film_tipin_thresh;
          }
        }
        else {
          fuel_film_tipin_timer = 0;
        }
      }
      else {
        fuel_film_tipin_timer = fuel_film_tipin_init;
        uVar9 = DAT_00fd48;
        DAT_00fd48 = uVar9 & 0xf7ff;
        fuel_film_tipin_add = 0;
      }
      uVar9 = DAT_00fd48;
      if ((uVar9 & 0x800) == 0) {
        fuel_film_tipin_add = 0;
      }
      else {
        bVar3 = fuel_film_tipin_timer;
        if (fuel_film_tipin_thresh < bVar3) {
          uVar7 = sens_coolant;
          uVar7 = lib_interp1d_u8_equidistant((short)&fuel_film_tipin_extra,0x5dad,uVar7);
          fuel_film_tipin_add = uVar7;
        }
        else {
          if (fuel_film_tipin_thresh == 0) {
            uVar7 = 0;
          }
          else {
            uVar7 = sens_coolant;
            uVar9 = lib_interp1d_u8_equidistant((short)&fuel_film_tipin_extra,0x5dad,uVar7);
            bVar3 = fuel_film_tipin_timer;
            uVar7 = (undefined1)(((uVar9 & 0xff) * (ushort)bVar3) / (ushort)fuel_film_tipin_thresh);
          }
          fuel_film_tipin_add = uVar7;
        }
      }
      uVar7 = sens_coolant;
      uVar8 = lib_interp1d_u8_equidistant(0x1f07,0x5dad,uVar7);
      uVar7 = fuel_film_tipin_add;
      uVar7 = lib_add_u8_sat(uVar8,uVar7);
      fuel_film_gain = uVar7;
    }
  }
  else {
    fuel_film_mass_factor = fuel_film_mass_fixed;
    uVar10 = fuel_film_target;
    uVar9 = fuel_film_mass;
    if (uVar10 < uVar9) {
      fuel_film_gain = fuel_film_gain_fixed_dn;
      fuel_film_rate = fuel_film_rate_fixed_dn;
    }
    else {
      fuel_film_gain = DAT_109f58;
      fuel_film_rate = fuel_film_rate_fixed_up;
    }
  }
  return;
}



//////// fuel_calc_base @ 13b0c8  size 678
// callers: 13a692

/* WARNING: Removing unreachable block (ram,0x13b2d0) */
/* WARNING: Removing unreachable block (ram,0x13b2e4) */
/* [high/b34] base fuel E54C from MAP/baro/density/E352/VE; wall-film transient E54E */

ushort fuel_calc_base(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined1 uVar6;
  ushort uVar7;
  undefined2 uVar8;
  ushort uVar9;
  short sVar10;
  int iVar11;
  
  uVar7 = load_map_w;
  uVar8 = load_map_lead;
  uVar7 = lib_add_u16_s16_sat((uVar7 >> 7) << 2,uVar8);
  uVar6 = load_baro_inv;
  uVar8 = lib_sub_u16_floor0(load_map_cap,uVar6);
  uVar9 = lib_mul_u16_q8_sat16(uVar8,0x800);
  if (uVar9 < uVar7) {
    uVar7 = uVar9;
  }
  bVar2 = fuel_alt_offset;
  uVar8 = lib_add_u16_s16_sat(uVar7,((ushort)bVar2 + (short)fuel_base_offset) * 8);
  bVar2 = fuel_density_corr;
  uVar9 = lib_mul_u16_q8_sat16(uVar8,bVar2 + 0x100);
  uVar7 = fuel_corr_e352;
  uVar7 = lib_mul_u16_q8_sat16((uVar9 & 1) + (uVar9 >> 1),(uVar7 >> 7) + 0x100);
  bVar2 = fuel_ve;
  uVar8 = lib_mul_u16_q8_sat16((uVar7 & 1) + (uVar7 >> 1),(ushort)bVar2 * 2 + 0x100);
  fuel_base = uVar8;
  uVar7 = fuel_film_flags;
  if ((uVar7 & 0x1000) == 0) {
    fuel_film_target = 0;
  }
  else {
    bVar2 = fuel_film_mass_factor;
    uVar8 = fuel_base;
    uVar8 = lib_mul_u16_q8_sat16((ushort)bVar2 << 4,uVar8);
    fuel_film_target = uVar8;
  }
  if (((fuel_film_model_opts & 1) == 0) || ((fuel_film_model_opts & 8) == 0)) {
    uVar7 = fuel_cut_flags;
    if ((uVar7 & 2) != 0) {
      uVar6 = sens_coolant;
      uVar6 = lib_interp1d_u8_equidistant((short)&fuel_film_crank_window,0x5dac,uVar6);
      fuel_film_crank_window = uVar6;
    }
    cVar1 = fuel_film_crank_window;
    if ((cVar1 == '\0') || (uVar7 = eng_throttle_flags, (uVar7 & 0x20) == 0)) {
      uVar3 = fuel_film_target;
      uVar7 = fuel_film_mass;
      uVar9 = fuel_film_mass;
      if (uVar3 == uVar9 || uVar3 < uVar7) {
        uVar6 = sens_coolant;
        lib_axis_search_u8_x(0x5dc5,uVar6);
        uVar8 = lib_interp1d_u16((short)&fuel_film_deadband_down);
        fuel_film_deadband = uVar8;
      }
      else {
        uVar6 = sens_coolant;
        lib_axis_search_u8_x(0x5dc5,uVar6);
        uVar8 = lib_interp1d_u16((short)&fuel_film_deadband_up);
        fuel_film_deadband = uVar8;
      }
    }
    else {
      uVar6 = sens_coolant;
      lib_axis_search_u8_x(0x5dc5,uVar6);
      uVar8 = lib_interp1d_u16((short)&fuel_film_deadband_crank);
      fuel_film_deadband = uVar8;
    }
    uVar4 = fuel_film_target;
    uVar8 = fuel_film_mass;
    uVar7 = lib_absdiff_u16(uVar4,uVar8);
    uVar9 = fuel_film_deadband;
    if (uVar9 <= uVar7) {
      uVar7 = fuel_film_target;
      uVar9 = fuel_film_mass;
      if (((uVar9 <= uVar7) || (uVar9 = DAT_00fd48, (uVar9 & 0x400) != 0)) &&
         (uVar9 = fuel_cut_flags, (uVar9 & 2) == 0)) {
        uVar3 = fuel_film_target;
        uVar7 = fuel_film_mass;
        uVar9 = fuel_film_mass;
        if (uVar3 == uVar9 || uVar3 < uVar7) {
          uVar3 = fuel_film_target;
          uVar9 = fuel_film_mass;
          uVar5 = fuel_film_deadband;
          uVar7 = (uVar3 - uVar9) + uVar5;
          sVar10 = (ushort)CARRY2(uVar3 - uVar9,uVar5) - (ushort)(uVar3 < uVar9);
        }
        else {
          uVar9 = fuel_film_mass;
          uVar5 = fuel_film_deadband;
          uVar7 = (uVar3 - uVar9) - uVar5;
          sVar10 = -(ushort)(uVar3 - uVar9 < uVar5) - (ushort)(uVar3 < uVar9);
        }
        if ((sVar10 < 0) || ((sVar10 < 1 && (uVar7 < 0x8000)))) {
          if ((sVar10 < 0) && ((sVar10 < -1 || (uVar7 < 0x8000)))) {
            uVar7 = 0x8000;
          }
        }
        else {
          uVar7 = 0x7fff;
        }
        uVar6 = fuel_film_gain;
        lib_mul32(uVar7);
        uVar6 = fuel_film_rate;
        lib_mul32();
        iVar11 = lib_div_s32();
        uVar7 = (ushort)iVar11;
        if (iVar11 < 0x8000) {
          if (iVar11 < -0x8000) {
            uVar7 = 0x8000;
          }
        }
        else {
          uVar7 = 0x7fff;
        }
        fuel_wallfilm = uVar7;
        goto LAB_13b346;
      }
    }
    fuel_wallfilm = 0;
  }
  else {
    uVar6 = fuel_trans_progress;
    uVar7 = lib_axis_search_u8_x(0x1f5d,uVar6);
    uVar9 = DAT_00fd48;
    if ((uVar9 & 0x40) == 0) {
      uVar9 = DAT_00fd48;
      if ((uVar9 & 0x80) == 0) {
        fuel_wallfilm = 0;
      }
      else {
        uVar6 = lib_interp1d_u8((short)&fuel_trans_as_sub);
        sVar10 = lib_mul_u16_q8_sat((ushort)fuel_trans_as_scale << 8,uVar6);
        uVar7 = -sVar10;
        fuel_wallfilm = uVar7;
      }
    }
    else {
      uVar6 = lib_interp1d_u8((short)&fuel_trans_as_add);
      uVar7 = lib_mul_u16_q8_sat((ushort)fuel_trans_as_scale << 8,uVar6);
      fuel_wallfilm = uVar7;
    }
  }
LAB_13b346:
  uVar9 = DAT_00fd48;
  if ((uVar9 & 0x20) == 0) {
    if ((fuel_film_model_opts & 2) == 0) {
      uVar7 = 0;
    }
    else {
      if ((fuel_film_model_opts & 1) != 0) {
        return 1;
      }
      uVar7 = 0;
    }
  }
  return uVar7 & 0xff00;
}



//////// fuel_wallfilm_update @ 13b36e  size 428
// callers: 139148

/* [med/b34] integrate film state E554/E550, accel/decel flags, progress E260 */

ushort fuel_wallfilm_update(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  byte bVar8;
  short sVar9;
  ushort uVar10;
  
  uVar10 = fuel_cut_flags;
  if ((uVar10 & 2) == 0) {
    uVar3 = fuel_film_integ;
    fuel_film_mass = uVar3;
    uVar10 = fuel_film_target;
    uVar5 = fuel_film_integ;
    if ((uVar10 < uVar5) && (uVar5 = DAT_00fd48, (uVar5 & 0x400) == 0)) {
      fuel_film_integ = uVar10;
    }
    else {
      uVar3 = fuel_film_target;
      uVar3 = fuel_film_mass;
      uVar1 = fuel_film_rate;
      lib_mul32();
      uVar3 = fuel_film_target;
      uVar3 = fuel_film_mass;
      uVar3 = fuel_film_mass;
      sVar9 = lib_div_s32();
      sVar6 = fuel_film_mass;
      fuel_film_integ = sVar9 + sVar6;
    }
  }
  else {
    uVar3 = fuel_film_target;
    fuel_film_integ = uVar3;
    fuel_film_mass = uVar3;
    fuel_film_as_subtimer = fuel_film_as_subtimer_init;
    fuel_film_as_counter = fuel_film_as_count_init;
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 & 0xffdf;
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 & 0xffbf;
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 & 0xff7f;
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 | 0x100;
    fuel_trans_progress = 0xff;
    fuel_trans_decay_cnt = 0;
  }
  if (((fuel_film_model_opts & 1) == 0) || ((fuel_film_model_opts & 2) == 0)) {
    fuel_film_as_subtimer = fuel_film_as_subtimer_init;
    uVar10 = (ushort)fuel_film_as_count_init;
    fuel_film_as_counter = fuel_film_as_count_init;
    uVar5 = DAT_00fd48;
    DAT_00fd48 = uVar5 & 0xffdf;
  }
  else {
    cVar2 = fuel_film_as_counter;
    if (cVar2 == '\0') {
      uVar10 = DAT_00fd48;
      DAT_00fd48 = uVar10 | 0x20;
      uVar10 = 0;
    }
    else {
      sVar6 = fuel_film_as_subtimer;
      fuel_film_as_subtimer = sVar6 + -1;
      uVar10 = fuel_film_as_subtimer;
      if (uVar10 == 0) {
        cVar2 = fuel_film_as_counter;
        fuel_film_as_counter = cVar2 + -1;
        fuel_film_as_subtimer = fuel_film_as_subtimer_init;
        uVar5 = DAT_00fd48;
        uVar7 = DAT_00fd48;
        DAT_00fd48 = uVar7 & 0xffdf | ((uVar5 & 0x20) >> 5 ^ 1) << 5;
      }
    }
  }
  if ((fuel_film_model_opts & 1) == 0) {
LAB_13b504:
    uVar5 = DAT_00fd48;
    DAT_00fd48 = uVar5 & 0xffbf;
    uVar5 = DAT_00fd48;
    DAT_00fd48 = uVar5 & 0xff7f;
    uVar5 = DAT_00fd48;
    DAT_00fd48 = uVar5 | 0x100;
    fuel_trans_decay_cnt = 0;
    fuel_trans_progress = 0xff;
    return uVar10;
  }
  if ((fuel_film_model_opts & 8) == 0) {
    uVar10 = 0;
    goto LAB_13b504;
  }
  uVar10 = DAT_00fd48;
  if (((uVar10 & 0x40) == 0) && (uVar10 = DAT_00fd48, (uVar10 & 0x100) != 0)) {
    uVar4 = load_map_pred_hi;
    uVar3 = load_map_pred_lo;
    uVar10 = lib_absdiff_u16(uVar4,uVar3);
    if (uVar10 < fuel_trans_map_div_thresh) {
LAB_13b488:
      if (((fuel_film_model_opts & 2) == 0) || (uVar10 = DAT_00fd48, (uVar10 & 0x20) == 0))
      goto LAB_13b49e;
    }
    else {
      uVar5 = load_map_pred_hi;
      uVar10 = load_map_pred_lo;
      if (uVar5 < uVar10) goto LAB_13b488;
    }
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 | 0x40;
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 & 0xff7f;
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 & 0xfeff;
    fuel_trans_decay_cnt = 0;
  }
LAB_13b49e:
  uVar10 = DAT_00fd48;
  if (((uVar10 & 0x80) != 0) || (uVar10 = DAT_00fd48, (uVar10 & 0x100) != 0)) goto LAB_13b4d8;
  uVar4 = load_map_pred_hi;
  uVar3 = load_map_pred_lo;
  uVar10 = lib_absdiff_u16(uVar4,uVar3);
  if (uVar10 < fuel_trans_map_div_thresh) {
LAB_13b4c2:
    if (((fuel_film_model_opts & 2) == 0) || (uVar10 = DAT_00fd48, (uVar10 & 0x20) != 0))
    goto LAB_13b4d8;
  }
  else {
    uVar5 = load_map_pred_hi;
    uVar10 = load_map_pred_lo;
    if (uVar10 <= uVar5) goto LAB_13b4c2;
  }
  uVar10 = DAT_00fd48;
  DAT_00fd48 = uVar10 & 0xffbf;
  uVar10 = DAT_00fd48;
  DAT_00fd48 = uVar10 | 0x80;
  uVar10 = DAT_00fd48;
  DAT_00fd48 = uVar10 & 0xfeff;
  fuel_trans_decay_cnt = 0;
LAB_13b4d8:
  uVar10 = fuel_trans_decay_cnt;
  bVar8 = lib_limit_u8(uVar10 / fuel_trans_progress_div);
  fuel_trans_progress = bVar8;
  sVar6 = fuel_trans_decay_cnt;
  fuel_trans_decay_cnt = sVar6 + 1;
  if (bVar8 == 0xff) {
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 & 0xffbf;
    uVar10 = DAT_00fd48;
    DAT_00fd48 = uVar10 & 0xff7f;
    return 0xff;
  }
  return (ushort)bVar8;
}



//////// fuel_wallfilm_poweron @ 13b51a  size 4
// callers: 12c3ca

/* [high/b34] set FD4C.13 wall-film power-on flag */

void fuel_wallfilm_poweron(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 | 0x200;
  return;
}



//////// fuel_warmup_alt_reset @ 13b51e  size 22
// callers: 12c516

/* [med/b34] reset warm-up alt timers E074/E075, clear FD4E.0/.2 */

void fuel_warmup_alt_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 & 0xefff;
  uVar1 = DAT_00fd48;
  DAT_00fd48 = uVar1 & 0xbfff;
  fuel_warmup_alt_timer = fuel_warmup_alt_timer_init;
  fuel_warmup_alt_hold = fuel_warmup_alt_hold_init;
  return;
}



//////// fuel_enrich_release_vote @ 13b534  size 14
// callers: 12c4ac

/* [med/b34] power-down release of enable vote counter E1F7 (via 0x12FF16) */

void fuel_enrich_release_vote(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd48;
  if ((uVar1 & 0x4000) == 0) {
    diag_event_counter_bump(0);
    uVar1 = DAT_00fd48;
    DAT_00fd48 = uVar1 | 0x4000;
  }
  return;
}



//////// fuel_calc_enrich @ 13b542  size 810
// callers: 139484

/* [med/b34] after-start/warm-up/full-load enrichment E262; charge-temp density E263 */

void fuel_calc_enrich(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  ushort uVar9;
  short sVar10;
  bool bVar11;
  
  bVar1 = pwr_shutdown_hold;
  if ((((short)((ushort)pwr_mod_param_0346 - (ushort)fuel_enrich_gate_runtime_off) <
        (short)(ushort)bVar1) && (uVar9 = ff_capture_flags, (uVar9 & 0x10) == 0)) &&
     (bVar1 = sens_coolant, fuel_enrich_gate_clt < bVar1)) {
    uVar9 = DAT_00fd48;
    DAT_00fd48 = uVar9 | 0x8000;
    uVar9 = DAT_00fd48;
    if ((uVar9 & 0x4000) == 0) {
      diag_event_counter_bump(0);
      uVar9 = DAT_00fd48;
      DAT_00fd48 = uVar9 | 0x4000;
    }
  }
  else {
    uVar9 = DAT_00fd48;
    DAT_00fd48 = uVar9 & 0x7fff;
    uVar9 = DAT_00fd48;
    if ((uVar9 & 0x4000) != 0) {
      diag_event_counter_bump(1);
      uVar9 = DAT_00fd48;
      DAT_00fd48 = uVar9 & 0xbfff;
    }
  }
  uVar9 = fuel_cut_flags;
  if ((uVar9 & 2) != 0) {
    uVar9 = DAT_00fd48;
    if (((uVar9 & 0x8000) == 0) &&
       ((((uVar9 = ff_capture_flags, (uVar9 & 0x10) == 0 &&
          (bVar1 = sens_coolant, fuel_as_hot_clt_thr < bVar1)) &&
         (bVar1 = sens_iat, fuel_as_hot_iat_thr < bVar1)) ||
        (((uVar9 = ff_capture_flags, (uVar9 & 0x10) != 0 &&
          (bVar1 = sens_coolant, fuel_as_hot_clt_thr2 < bVar1)) &&
         (bVar1 = sens_iat, fuel_as_hot_iat_thr2 < bVar1)))))) {
      uVar6 = sens_iat;
      sVar10 = lib_interp1d_u8_equidistant((short)&fuel_afterstart_hot_iat,0x5dad,uVar6);
      fuel_afterstart = sVar10 << 8;
      uVar9 = DAT_00fd48;
      DAT_00fd48 = uVar9 & 0xdfff;
      fuel_afterstart_timer = fuel_afterstart_period_hot;
    }
    else {
      uVar6 = sens_coolant;
      sVar10 = lib_interp1d_u8_equidistant((short)&fuel_afterstart_clt,0x5dad,uVar6);
      bVar1 = fuel_restart_factor_out;
      bVar3 = fuel_restart_factor_out;
      uVar7 = lib_sub_u16_floor0((ushort)bVar3 + ((ushort)fuel_as_restart_gain * (ushort)bVar1 >> 8)
                                 ,fuel_as_restart_gain);
      uVar7 = lib_mul_u16_q8_sat16(uVar7,sVar10 << 8);
      fuel_afterstart = uVar7;
      uVar9 = DAT_00fd48;
      DAT_00fd48 = uVar9 | 0x2000;
      uVar6 = sens_coolant;
      lib_axis_search_u8_x(0x5db9,uVar6);
      uVar6 = lib_interp1d_u8((short)&fuel_afterstart_decay_period);
      fuel_afterstart_timer = uVar6;
    }
    uVar9 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar8 = PSW;
    uVar9 = DAT_00fd48;
    DAT_00fd48 = uVar9 & 0xefff | ((uVar8 & 0x40) >> 6 ^ 1) << 0xc;
  }
  bVar11 = false;
  uVar9 = diag_lamp_status;
  if ((uVar9 & 0x800) == 0) {
    fuel_warmup_alt_timer = fuel_warmup_alt_timer_init;
    fuel_warmup_alt_hold = fuel_warmup_alt_hold_init;
  }
  else {
    cVar2 = fuel_warmup_alt_timer;
    if (cVar2 == '\0') {
      cVar2 = fuel_warmup_alt_hold;
      if (cVar2 != '\0') {
        bVar11 = true;
      }
    }
    else {
      fuel_warmup_alt_hold = fuel_warmup_alt_hold_init;
    }
  }
  if (bVar11) {
    uVar6 = sens_coolant;
    uVar6 = lib_interp1d_u8_equidistant((short)&fuel_warmup_clt_alt,0x5dac,uVar6);
    fuel_warmup = uVar6;
  }
  else {
    uVar6 = sens_coolant;
    uVar6 = lib_interp1d_u8_equidistant((short)&fuel_warmup_clt,0x5dad,uVar6);
    fuel_warmup = uVar6;
  }
  bVar1 = tbl_saved_rpm_row;
  uVar6 = load_map_rel;
  uVar6 = lib_interp1d_u8_equidistant((short)&fuel_warmup_load_map + (ushort)bVar1 * 9,0x5dac,uVar6)
  ;
  fuel_warmup_load = uVar6;
  uVar6 = sens_coolant;
  uVar6 = lib_interp1d_u8_equidistant((short)&fuel_warmup_load_weight,0x5dad,uVar6);
  fuel_warmup_load_wt = uVar6;
  uVar9 = fuel_afterstart;
  bVar1 = fuel_warmup;
  bVar3 = fuel_warmup_load;
  bVar4 = fuel_warmup_load_wt;
  sVar10 = (short)((uVar9 >> 8) + (ushort)bVar1 * 2 + ((short)((bVar3 - 0x80) * (ushort)bVar4) >> 7)
                  ) >> 1;
  if (sVar10 < 0x100) {
    if (sVar10 < 0) {
      sVar10 = 0;
    }
  }
  else {
    sVar10 = 0xff;
  }
  fuel_enrich_part = (char)sVar10;
  lib_axis_save_x();
  uVar6 = load_map_rel;
  lib_axis_search_u8_y(0x5dc5,uVar6);
  bVar1 = sens_coolant;
  uVar9 = (ushort)bVar1 * 2 - 0x40;
  if ((short)uVar9 < 0x100) {
    if ((short)uVar9 < 0) {
      uVar9 = 0;
    }
  }
  else {
    uVar9 = 0xff;
  }
  fuel_dbg_fullload_clt_idx = (char)uVar9;
  uVar8 = lib_interp2d_u8((short)&fuel_fullload_enrich_map);
  uVar9 = lib_interp1d_u8_equidistant((short)&fuel_fullload_enrich_clt,0x5dad,uVar9 & 0xff);
  sVar10 = (uVar8 & 0xff) + (uVar9 & 0xff) + -0x80;
  if (sVar10 < 0x100) {
    if (sVar10 < 0) {
      sVar10 = 0;
    }
  }
  else {
    sVar10 = 0xff;
  }
  fuel_enrich_full = (char)sVar10;
  uVar9 = DAT_00fd40;
  if ((uVar9 & 8) == 0) {
    bVar1 = fuel_fullload_blend;
    bVar4 = fuel_enrich_part;
    bVar3 = fuel_fullload_blend;
    bVar5 = fuel_enrich_full;
    fuel_enrich = (char)((0x100 - (ushort)bVar1) * (ushort)bVar4 + (bVar3 + 1) * (ushort)bVar5 >> 8)
    ;
  }
  else {
    fuel_enrich = 0x20;
  }
  bVar1 = sens_iat;
  bVar3 = sens_coolant;
  if (bVar1 < bVar3) {
    uVar6 = sens_map;
    uVar9 = lib_interp1d_u8_equidistant((short)&fuel_chargetemp_map,0x5dac,uVar6);
    bVar1 = sens_map;
    uVar6 = eng_speed_rpm32;
    uVar8 = lib_interp1d_u8_equidistant((short)&fuel_chargetemp_rpm,0x5dad,uVar6);
    sVar10 = ((uVar8 & 0xff) + (ushort)fuel_chargetemp_offset) -
             ((short)(((uVar9 & 0xff) - 0x80) * (ushort)bVar1) >> 7);
    if (sVar10 < 0) {
      bVar1 = sens_iat;
      uVar9 = (ushort)bVar1;
    }
    else {
      if (0xff < sVar10) {
        sVar10 = 0xff;
      }
      bVar4 = sens_coolant;
      bVar1 = sens_iat;
      bVar3 = sens_iat;
      uVar9 = (ushort)bVar3 + ((short)(((ushort)bVar4 - (ushort)bVar1) * sVar10) >> 8);
    }
  }
  else {
    bVar1 = sens_iat;
    uVar9 = (ushort)bVar1;
  }
  uVar6 = lib_interp1d_u8_equidistant(0x2174,0x5dac,uVar9 & 0xff);
  fuel_density_corr = uVar6;
  fuel_charge_temp = (char)uVar9;
  return;
}



//////// fuel_afterstart_decay @ 13b86c  size 88
// callers: 139148

/* [med/b34] decay after-start enrichment E55C every E264 ticks */

void fuel_afterstart_decay(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  
  uVar2 = DAT_00fd48;
  if (((uVar2 & 0x1000) == 0) && (uVar2 = fuel_cut_flags, (uVar2 & 2) == 0)) {
    cVar1 = fuel_afterstart_timer;
    if (cVar1 == '\0') {
      uVar5 = fuel_afterstart;
      uVar5 = lib_mul_u16_q8_sat16(uVar5,fuel_afterstart_decay);
      fuel_afterstart = uVar5;
      uVar2 = DAT_00fd48;
      if ((uVar2 & 0x2000) == 0) {
        fuel_afterstart_timer = fuel_afterstart_period_hot;
      }
      else {
        uVar4 = sens_coolant;
        lib_axis_search_u8_x(0x5db9,uVar4);
        uVar4 = lib_interp1d_u8((short)&fuel_afterstart_decay_period);
        fuel_afterstart_timer = uVar4;
      }
    }
    else {
      cVar1 = fuel_afterstart_timer;
      fuel_afterstart_timer = cVar1 + -1;
    }
    uVar5 = fuel_afterstart;
    uVar5 = PSW;
    uVar2 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd48;
    uVar3 = PSW;
    uVar2 = DAT_00fd48;
    DAT_00fd48 = uVar2 & 0xefff | ((uVar3 & 0x40) >> 6 ^ 1) << 0xc;
  }
  return;
}



//////// load_map_init @ 13b8c4  size 162
// callers: 12c516

/* [med/b34] MAP+TPS read/filter at init -> E55E/E26C/E26B, F990 */

void load_map_init(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  char cVar4;
  undefined2 uVar5;
  
  can_tps_lo_thr = load_map_filt_init_hi >> 6;
  can_tps_hi_thr = load_map_filt_init_lo >> 6;
  uVar5 = adc_read_map_init();
  adc_convert_desc(0x637e,uVar5,0xe394);
  uVar5 = adc_conv_result;
  load_map_w_raw = uVar5;
  sens_map_obd = (char)((ushort)uVar5 >> 8);
  uVar5 = load_map_w_raw;
  load_map_w = uVar5;
  uVar2 = (undefined1)((ushort)uVar5 >> 8);
  sens_map = uVar2;
  uVar3 = load_baro_inv;
  uVar3 = lib_add_u8_sat(uVar2,uVar3);
  load_map_rel = uVar3;
  uVar1 = adc_ch4_tps;
  sens_tps_raw4 = (char)((uVar1 & 0x3ff) >> 2);
  uVar1 = adc_ch4_tps;
  cVar4 = adc_convert_desc(0x6366,uVar1 & 0x3ff,0xe394);
  uVar5 = adc_conv_scratch;
  sens_tps_adc_w = uVar5;
  if (cVar4 == '\0') {
    uVar5 = adc_conv_result;
    sens_tps = (char)((ushort)uVar5 >> 8);
  }
  else {
    sens_tps = 0x80;
  }
  sens_tps_read();
  sens_tps_relative();
  return;
}



//////// fuel_inj_reset_tail @ 13b966  size 6
// callers: 12c5e8

/* [high/b34] trampoline to FUN_13B614 fuel sub-init */

void fuel_inj_reset_tail(void)

{
  load_baro_state_reset();
  return;
}



//////// load_baro_reset @ 13b96c  size 32
// callers: 12c3ca

/* [med/b35] key-on/stop reset of MAP-plausibility & baro-learn state (calls 13b614, clears
   E277/E562/E27C/E279, E27B=0xff) */

void load_baro_reset(void)

{
  ushort uVar1;
  
  load_baro_state_reset();
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0xffef;
  tps_init_cnt = 0;
  tps_closed_accum = 0;
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0xfffd;
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0xfffb;
  map_plaus_fault_cnt = 0;
  map_plaus_ref = 0;
  map_plaus_ramp_timer = 0xff;
  return;
}



//////// load_baro_force_store @ 13b98c  size 28
// callers: 138da6

/* [low/b35] shutdown: force closed TPS to max and store baro into NVM E7F8 unless pass==5 */

void load_baro_force_store(short param_1)

{
  sens_tps_closed_learn = sens_tps_closed_max;
  if (param_1 != 5) {
    nv_write_u8_cs(0xe7f8,0,param_1);
  }
  return;
}



//////// load_baro_learn @ 13b9a8  size 298
// callers: 13951c

/* [med/b35] baro learn at idle (curve 0x2267), altitude offset E26A, MAP plausibility DTC 0x15 */

ushort load_baro_learn(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  byte bVar5;
  undefined1 uVar6;
  byte bVar7;
  ushort uVar8;
  
  uVar8 = immo_status_word;
  if ((uVar8 & 0x8000) == 0) goto LAB_13ba42;
  uVar8 = DAT_00fd4a;
  if ((uVar8 & 0x100) == 0) {
    baro_learn_delay = load_baro_learn_delay;
    uVar8 = DAT_00fd4a;
    DAT_00fd4a = uVar8 & 0xfffe;
  }
  else {
    cVar2 = baro_learn_delay;
    if (cVar2 == '\0') {
      bVar5 = eng_speed_rpm32;
      if (bVar5 < load_baro_rpm32_max) {
        bVar7 = idle_target_rpm32;
        bVar1 = idle_target_rpm32;
        if (bVar5 != bVar1 && bVar7 <= bVar5) {
          uVar8 = DAT_00fd4a;
          DAT_00fd4a = uVar8 | 1;
          goto LAB_13b9e2;
        }
      }
      uVar8 = DAT_00fd4a;
      DAT_00fd4a = uVar8 & 0xfffe;
    }
    else {
      cVar2 = baro_learn_delay;
      baro_learn_delay = cVar2 + -1;
      uVar8 = DAT_00fd4a;
      DAT_00fd4a = uVar8 & 0xfffe;
    }
  }
LAB_13b9e2:
  bVar5 = load_baro_inv;
  uVar8 = DAT_00fd8c;
  if ((uVar8 & 0x2000) == 0) {
    uVar8 = DAT_00fd4a;
    if ((uVar8 & 1) == 0) {
      bVar7 = sens_map;
      if ((byte)~bVar5 < bVar7) {
        bVar5 = sens_map;
        bVar5 = ~bVar5;
      }
    }
    else {
      uVar6 = crank_rpm_axis;
      uVar6 = lib_interp1d_u8_equidistant((short)&load_baro_idle_offset,0x5dac,uVar6);
      bVar5 = sens_map;
      bVar5 = lib_sub_u8_floor0(~bVar5,uVar6);
    }
  }
  else {
    uVar8 = diag_fault_flags;
    if ((uVar8 & 0x2000) != 0) {
      bVar5 = load_baro_subst;
    }
  }
  nv_write_u8_cs(0xe7f8,bVar5);
  uVar6 = sens_map;
  uVar6 = lib_add_u8_sat(uVar6,bVar5);
  load_map_rel = uVar6;
LAB_13ba42:
  bVar5 = load_baro_inv;
  uVar8 = (ushort)fuel_alt_offset_gain * (ushort)bVar5 >> 8;
  fuel_alt_offset = (char)((ushort)fuel_alt_offset_gain * (ushort)bVar5 >> 8);
  uVar4 = DAT_00fd4a;
  if (((uVar4 & 0x200) != 0) &&
     ((uVar4 = DAT_00fd8c, (uVar4 & 0x2000) == 0 ||
      (uVar4 = diag_fault_flags, (uVar4 & 0x2000) == 0)))) {
    bVar5 = load_adapt_state;
    uVar8 = (ushort)bVar5;
    if (((bVar5 == 0) && (uVar4 = DAT_00fd8c, (uVar4 & 0x40) == 0)) ||
       ((uVar4 = DAT_00fd4a, (uVar4 & 1) != 0 && (uVar4 = DAT_00fd8c, (uVar4 & 0x1000) == 0)))) {
      uVar3 = map_plaus_ref;
      uVar6 = sens_map_obd;
      uVar6 = lib_sub_u8_floor0(uVar3,uVar6);
      map_plaus_diff = uVar6;
      uVar6 = map_plaus_ramp_timer;
      bVar7 = lib_interp1d_u8_equidistant((short)&load_map_plaus,0x5dac,uVar6);
      bVar5 = map_plaus_diff;
      if (bVar7 < bVar5) {
        uVar8 = dtc2_set_clear_fault(1,0x15,0);
      }
      else {
        uVar8 = DAT_00fddc;
        if ((uVar8 & 0x400) == 0) {
          dtc2_set_clear_fault(0,0x15,0);
        }
        bVar5 = map_plaus_ramp_timer;
        uVar8 = (ushort)bVar5;
        if (map_plaus_ramp_reset <= bVar5) {
          uVar6 = sens_map_obd;
          map_plaus_ref = uVar6;
          map_plaus_ramp_timer = 0;
        }
      }
    }
  }
  return uVar8;
}



//////// load_map_update @ 13bad2  size 468
// callers: 1394ee

/* [med/b35] MAP filter E55E/E26C, baro learn at standstill, MAP diag DTC 2/9 */

void load_map_update(void)

{
  bool bVar1;
  undefined1 uVar2;
  ushort uVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  undefined1 uVar7;
  undefined2 uVar8;
  
  if ((((immo_option_byte & 0x20) == 0) && (cVar4 = immo_is_passed(), cVar4 != '\0')) ||
     (((immo_option_byte & 0x20) != 0 && (cVar4 = immo_alt_is_authorized(), cVar4 != '\0')))) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  uVar3 = immo_comm_flags;
  if ((uVar3 & 0x8000) != 0) goto LAB_13bbba;
  uVar8 = adc_read_map();
  adc_convert_desc(0x637e,uVar8,0xe394);
  uVar8 = adc_conv_result;
  load_map_w_raw = uVar8;
  bVar6 = (byte)((ushort)uVar8 >> 8);
  uVar3 = eng_throttle_flags;
  if (((((uVar3 & 0x80) == 0) || (uVar3 = immo_status_word, (uVar3 & 0x8000) != 0)) ||
      (uVar3 = DAT_00fd8c, (uVar3 & 0x40) != 0)) ||
     ((uVar3 = DAT_00fd4a, (uVar3 & 8) == 0 || (load_map_diag_min <= bVar6)))) {
LAB_13bb58:
    uVar3 = diag_fault_flags;
    if ((uVar3 & 0x2000) == 0) {
      dtc2_set_clear_fault(0,2,0);
    }
  }
  else {
    uVar7 = sens_map_obd;
    bVar5 = lib_absdiff_u8(bVar6,uVar7);
    if (load_map_diag_maxdiff <= bVar5) goto LAB_13bb58;
    dtc2_set_clear_fault(1,2,load_map_diag_debounce);
  }
  uVar3 = DAT_00fd4a;
  if ((uVar3 & 8) != 0) {
    uVar7 = sens_map;
    load_map_cranking_ref = uVar7;
    uVar3 = DAT_00fd4a;
    DAT_00fd4a = uVar3 | 4;
  }
  sens_map_obd = bVar6;
  uVar3 = DAT_00fd8c;
  if ((((uVar3 & 0x2000) == 0) || (uVar3 = diag_fault_flags, (uVar3 & 0x2000) == 0)) &&
     ((uVar3 = DAT_00fd8e, (uVar3 & 0x400) == 0 || (uVar3 = DAT_00fddc, (uVar3 & 0x400) == 0)))) {
    uVar8 = load_map_w_raw;
    load_map_w = uVar8;
  }
  else {
    bVar6 = load_baro_inv;
    bVar6 = ~bVar6;
    load_map_w = (ushort)bVar6 << 8;
  }
  uVar8 = load_map_w;
  sens_map = (char)((ushort)uVar8 >> 8);
  uVar7 = load_baro_inv;
  uVar7 = lib_add_u8_sat(bVar6,uVar7);
  load_map_rel = uVar7;
LAB_13bbba:
  uVar3 = immo_status_word;
  if ((uVar3 & 0x8000) == 0) {
    uVar3 = DAT_00fd8c;
    if ((uVar3 & 0x2000) == 0) {
      uVar3 = eng_throttle_flags;
      if ((((uVar3 & 0x80) == 0) || (bVar1)) || (uVar3 = DAT_00fd4a, (uVar3 & 8) == 0)) {
        map_plaus_fault_cnt = 0;
      }
      else {
        bVar6 = load_map_rel;
        bVar5 = load_map_rel;
        if (((byte)~load_map_baro_hi == bVar5 || (byte)~load_map_baro_hi < bVar6) ||
           (bVar6 = load_map_rel, bVar6 <= load_map_baro_lo)) {
          map_plaus_fault_cnt = 0;
        }
        else {
          uVar2 = load_map_cranking_ref;
          uVar7 = sens_map;
          bVar6 = lib_sub_u8_floor0(uVar2,uVar7);
          if ((load_map_baro_diff_lo < bVar6) && (bVar6 < load_map_baro_hi)) {
            bVar6 = map_plaus_fault_cnt;
            if (bVar6 < load_map_baro_cnt) {
              uVar7 = map_plaus_fault_cnt;
              uVar7 = lib_add_u8_sat(uVar7,1);
              map_plaus_fault_cnt = uVar7;
            }
            else {
              dtc2_set_clear_fault(1,9,0);
            }
          }
        }
        uVar2 = load_map_cranking_ref;
        uVar7 = sens_map;
        bVar6 = lib_absdiff_u8(uVar2,uVar7);
        uVar3 = DAT_00fd8c;
        if ((((uVar3 & 0x40) == 0) && (uVar3 = diag_lamp_status, (uVar3 & 0x4000) != 0)) &&
           ((bVar6 < load_map_baro_maxdiff &&
            ((((uVar3 = DAT_00fd4a, (uVar3 & 0x800) == 0 &&
               (uVar3 = DAT_00fd8c, (uVar3 & 0x80) == 0)) &&
              (uVar3 = sys_mode_fd1e, (uVar3 & 4) == 0)) &&
             (cVar4 = load_adapt_state, cVar4 == '\0')))))) {
          bVar6 = sens_map;
          nv_write_u8_cs(0xe7f8,~bVar6);
        }
      }
    }
    else {
      map_plaus_fault_cnt = 0;
      uVar3 = diag_fault_flags;
      if ((uVar3 & 0x2000) != 0) {
        nv_write_u8_cs(0xe7f8,load_baro_subst);
      }
    }
    uVar7 = sens_map;
    uVar2 = load_baro_inv;
    uVar7 = lib_add_u8_sat(uVar7,uVar2);
    load_map_rel = uVar7;
  }
  else {
    map_plaus_fault_cnt = 0;
  }
  uVar3 = DAT_00fd4a;
  DAT_00fd4a = uVar3 | 8;
  return;
}



//////// sens_tps_process @ 13bca6  size 786
// callers: 13932a

/* [med/b35] TPS closed-position learning E6C1, idle switch FD6C.5, TPS->MAP substitute */

void sens_tps_process(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  byte extraout_RH4;
  undefined2 uVar8;
  ushort uVar9;
  
  sens_tps_read();
  uVar9 = eng_throttle_flags;
  if ((((uVar9 & 0x80) == 0) || (bVar5 = tps_init_cnt, 7 < bVar5)) ||
     (uVar9 = DAT_00fd4a, (uVar9 & 0x10) != 0)) {
    bVar5 = sens_tps;
    uVar7 = sens_tps_closed_learn;
    bVar4 = lib_add_u8_sat(uVar7,sens_tps_closed_jump);
    bVar1 = sens_tps;
    if (bVar4 < bVar1) {
      tps_closed_accum = (ushort)bVar5 << 8;
    }
    else {
      bVar1 = tps_step;
      if (bVar1 <= sens_tps_learn_step_max) {
        uVar8 = tps_closed_accum;
        uVar8 = lib_lerp_u16(uVar8,(ushort)bVar5 << 8,(ushort)sens_tps_closed_lerp << 8);
        tps_closed_accum = uVar8;
        uVar9 = tps_closed_accum;
        if ((ushort)bVar4 * 0x100 < uVar9) {
          tps_closed_accum = (ushort)bVar4 * 0x100;
        }
      }
    }
    uVar8 = tps_closed_accum;
    lib_add_u16_sat(uVar8,0x7f);
    uVar9 = eng_throttle_flags;
    if (((uVar9 & 0x80) != 0) && (uVar9 = DAT_00fd8c, (uVar9 & 0x1000) == 0)) {
      if (extraout_RH4 < sens_tps_closed_max) {
        uVar9 = DAT_00fd4a;
        if (((uVar9 & 0x20) == 0) &&
           (bVar5 = sens_tps_closed_learn,
           (ushort)extraout_RH4 <= (ushort)bVar5 + (ushort)sens_tps_learn_win1)) {
          uVar9 = DAT_00fd4a;
          DAT_00fd4a = uVar9 | 0x20;
          cVar2 = tps_learn_cnt1;
          tps_learn_cnt1 = cVar2 + -1;
          tps_learn_cnt2 = sens_tps_learn_cnt2_init;
        }
        uVar9 = DAT_00fd4a;
        if (((uVar9 & 0x40) == 0) &&
           (bVar5 = sens_tps_closed_learn,
           (ushort)extraout_RH4 <= (ushort)bVar5 + (ushort)sens_tps_learn_win2)) {
          uVar9 = DAT_00fd4a;
          DAT_00fd4a = uVar9 | 0x40;
          cVar2 = tps_learn_cnt2;
          tps_learn_cnt2 = cVar2 + -1;
        }
        cVar2 = tps_learn_cnt1;
        if ((cVar2 != '\0') && (cVar2 = tps_learn_cnt2, cVar2 != '\0')) {
          bVar5 = sens_tps_closed_learn;
          bVar1 = sens_tps_closed_learn;
          if (extraout_RH4 != bVar1 && bVar5 <= extraout_RH4) goto LAB_13be32;
        }
        sens_tps_closed_learn = extraout_RH4;
        tps_learn_cnt1 = sens_tps_learn_cnt1_init;
        tps_learn_cnt2 = sens_tps_learn_cnt2_init;
      }
      else if (sens_tps_closed_max + 6 <= (ushort)extraout_RH4) {
        uVar9 = DAT_00fd4a;
        DAT_00fd4a = uVar9 & 0xffdf;
        uVar9 = DAT_00fd4a;
        DAT_00fd4a = uVar9 & 0xffbf;
      }
    }
LAB_13be32:
    uVar9 = DAT_00fd8c;
    if ((uVar9 & 0x1000) == 0) {
      uVar9 = DAT_00fd4a;
      DAT_00fd4a = uVar9 & 0xff7f;
      bVar5 = sens_tps_closed_learn;
      if ((ushort)bVar5 + (ushort)sens_tps_closed_hyst < (ushort)extraout_RH4) {
        if ((ushort)sens_tps_closed_win + (ushort)bVar5 + (ushort)sens_tps_closed_hyst <
            (ushort)extraout_RH4) {
          uVar9 = eng_throttle_flags;
          eng_throttle_flags = uVar9 & 0xffdf;
        }
      }
      else {
        uVar9 = eng_throttle_flags;
        eng_throttle_flags = uVar9 | 0x20;
      }
    }
    else {
      uVar9 = DAT_00fd4a;
      if ((uVar9 & 0x80) == 0) {
        uVar7 = sens_tps_closed_learn;
        bVar5 = lib_add_u8_sat(uVar7,sens_tps_closed_fault_off);
        if (sens_tps_closed_max < bVar5) {
          bVar5 = sens_tps_closed_max;
        }
        else {
        }
        sens_tps_closed_learn = bVar5;
        uVar9 = DAT_00fd4a;
        DAT_00fd4a = uVar9 | 0x80;
      }
      uVar9 = eng_throttle_flags;
      eng_throttle_flags = uVar9 & 0xffdf;
    }
    uVar9 = DAT_00fd4a;
    DAT_00fd4a = uVar9 | 2;
  }
  else {
    uVar9 = fuel_cut_flags;
    if ((uVar9 & 2) == 0) {
      uVar9 = DAT_00fd4a;
      DAT_00fd4a = uVar9 | 0x10;
      uVar7 = sens_tps_closed_learn;
      bVar5 = lib_add_u8_sat(uVar7,sens_tps_closed_fault_off);
      if (sens_tps_closed_max < bVar5) {
        bVar5 = sens_tps_closed_max;
      }
      else {
      }
      sens_tps_closed_learn = bVar5;
      tps_closed_accum = (ushort)bVar5 << 8;
    }
    else {
      bVar5 = sens_tps;
      sVar3 = tps_closed_accum;
      tps_closed_accum = sVar3 + (ushort)bVar5;
      cVar2 = tps_init_cnt;
      if (cVar2 == '\a') {
        uVar9 = tps_closed_accum;
        tps_closed_accum = (uVar9 >> 3) << 8;
        bVar5 = (byte)(uVar9 >> 3);
        if (sens_tps_closed_max < bVar5) {
          uVar7 = sens_tps_closed_learn;
          bVar5 = lib_add_u8_sat(uVar7,sens_tps_closed_fault_off);
          if (sens_tps_closed_max < bVar5) {
            bVar5 = sens_tps_closed_max;
          }
          else {
          }
          sens_tps_closed_learn = bVar5;
        }
        else {
          sens_tps_closed_learn = bVar5;
        }
      }
    }
    cVar2 = tps_init_cnt;
    tps_init_cnt = cVar2 + '\x01';
    tps_learn_cnt1 = sens_tps_learn_cnt1_init;
    tps_learn_cnt2 = sens_tps_learn_cnt2_init;
  }
  sens_tps_relative();
  uVar9 = immo_comm_flags;
  if ((uVar9 & 0x8000) == 0) {
    return;
  }
  uVar8 = fuel_get_map_x3();
  adc_convert_desc(0x637e,uVar8,0xe394);
  uVar8 = adc_conv_result;
  load_map_w_raw = uVar8;
  sens_map_obd = (char)((ushort)uVar8 >> 8);
  uVar9 = load_vacuum_amt;
  uVar9 = uVar9 / sens_tps_map_div;
  if (0xff < uVar9) {
    uVar9 = 0xff;
  }
  load_tps_map_idx = (char)uVar9;
  uVar9 = lib_interp1d_u8_equidistant(0x2180,0x5dac,uVar9 & 0xff);
  bVar5 = load_baro_inv;
  uVar7 = (undefined1)((uVar9 & 0xff) * (ushort)(byte)~bVar5 >> 8);
  load_map_from_tps = uVar7;
  uVar9 = eng_throttle_flags;
  if (((((uVar9 & 0x80) != 0) && (uVar9 = DAT_00fd8c, (uVar9 & 0x1000) == 0)) &&
      (uVar9 = out_dash_src_flag, (uVar9 & 0x200) == 0)) &&
     ((uVar9 = DAT_00fd92, (uVar9 & 0x8000) == 0 &&
      (bVar5 = eng_speed_rpm32, sens_tps_map_rpm_min < bVar5)))) {
    uVar6 = sens_map_obd;
    bVar5 = lib_absdiff_u8(uVar6,uVar7);
    if (DAT_10a17e < bVar5) {
      bVar5 = tps_map_diff_cnt;
      if ((sens_tps_map_diff_lim <= bVar5) &&
         ((bVar5 = sens_map_obd, bVar5 < sens_tps_map_load_lo ||
          ((sens_tps_map_load_hi < bVar5 && (bVar5 = sens_tps_rel, bVar5 < sens_tps_map_rel_min)))))
         ) {
        dtc2_counter_e653_inc();
        tps_map_diff_cnt = 0;
      }
      goto LAB_13bf64;
    }
  }
  tps_map_diff_cnt = 0;
  uVar9 = diag_fault_flags;
  if ((uVar9 & 0x2000) == 0) {
    dtc2_set_clear_fault(0,2,0);
  }
LAB_13bf64:
  uVar9 = DAT_00fd8c;
  if ((((uVar9 & 0x2000) == 0) || (uVar9 = diag_fault_flags, (uVar9 & 0x2000) == 0)) &&
     ((uVar9 = DAT_00fd8e, (uVar9 & 0x400) == 0 || (uVar9 = DAT_00fddc, (uVar9 & 0x400) == 0)))) {
    uVar8 = load_map_w_raw;
    load_map_w = uVar8;
  }
  else {
    uVar9 = out_dash_src_flag;
    if ((uVar9 & 0x200) == 0) {
      bVar5 = load_map_from_tps;
    }
    else {
      bVar5 = load_baro_inv;
      bVar5 = ~bVar5;
    }
    load_map_w = (ushort)bVar5 << 8;
  }
  uVar8 = load_map_w;
  uVar6 = (undefined1)((ushort)uVar8 >> 8);
  sens_map = uVar6;
  uVar9 = DAT_00fd4a;
  DAT_00fd4a = uVar9 | 4;
  uVar7 = load_baro_inv;
  uVar7 = lib_add_u8_sat(uVar6,uVar7);
  load_map_rel = uVar7;
  return;
}



//////// sens_tps_map_diff_inc @ 13bfb8  size 16
// callers: 139148

/* [high/b35] E274 += 1 (saturating) TPS-vs-MAP plausibility timer, 180deg task */

void sens_tps_map_diff_inc(void)

{
  undefined1 uVar1;
  
  uVar1 = tps_map_diff_cnt;
  uVar1 = lib_add_u8_sat(uVar1,1);
  tps_map_diff_cnt = uVar1;
  return;
}



//////// sens_coolant_warm_flag @ 13bfc8  size 50
// callers: 13959a

/* [med/b35] coolant-warm latch FD4E.13 vs cal 0x227B/0x227C; advances E27B (dormant: 0x227B=0xff)
    */

void sens_coolant_warm_flag(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  byte bVar5;
  
  cVar3 = map_plaus_ramp_timer;
  if (cVar3 != -1) {
    cVar3 = map_plaus_ramp_timer;
    map_plaus_ramp_timer = cVar3 + '\x01';
  }
  bVar1 = sens_coolant;
  if (coolant_warm_thr < bVar1) {
    uVar4 = DAT_00fd4a;
    DAT_00fd4a = uVar4 | 0x200;
    return;
  }
  bVar5 = lib_sub_u8_floor0(coolant_warm_thr,coolant_warm_hyst);
  bVar1 = sens_coolant;
  bVar2 = sens_coolant;
  if (bVar5 != bVar2 && bVar1 <= bVar5) {
    uVar4 = DAT_00fd4a;
    DAT_00fd4a = uVar4 & 0xfdff;
  }
  return;
}



//////// sens_tps_read @ 13bffa  size 168
// callers: 13b8c4 13bca6

/* [high/b35] TPS ch4 conversion desc 0x607C, DTC 3, E26D/E270/E272 */

void sens_tps_read(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  
  uVar3 = adc_ch4_tps;
  sens_tps_raw4 = (char)((uVar3 & 0x3ff) >> 2);
  uVar3 = adc_ch4_tps;
  cVar5 = adc_convert_desc(0x6366,uVar3 & 0x3ff,0xe394);
  uVar2 = adc_conv_scratch;
  sens_tps_adc_w = uVar2;
  if (cVar5 == '\0') {
    uVar2 = adc_conv_result;
    uVar6 = (undefined1)((ushort)uVar2 >> 8);
    dtc2_set_clear_fault(0,3,0);
    uVar7 = sens_tps;
    uVar7 = lib_absdiff_u8(uVar7,uVar6);
    tps_step = uVar7;
  }
  else {
    uVar6 = 0x80;
    dtc2_set_clear_fault(1,3,0);
  }
  uVar3 = DAT_00fd8c;
  if (((uVar3 & 0x1000) == 0) || (uVar3 = diag_fault_flags, (uVar3 & 0x1000) != 0)) {
    sens_tps = uVar6;
  }
  bVar1 = sens_map_obd;
  if ((((sens_tps_map_load_lo < bVar1) && (bVar1 < sens_tps_map_load_hi)) &&
      (uVar3 = DAT_00fd8c, (uVar3 & 0x800) == 0)) &&
     (bVar1 = tps_map_diff_cnt, sens_tps_map_diff_lim < bVar1)) {
    tps_map_diff_cnt = 0;
    dtc2_counter_e654_inc();
  }
  uVar2 = can_status_flags;
  uVar4 = DAT_00fd8c;
  uVar3 = can_status_flags;
  can_status_flags = uVar3 & 0xff7f | ((uVar4 & 0x1000) >> 0xc) << 7;
  uVar2 = can_status_flags;
  uVar4 = diag_fault_flags;
  uVar3 = can_status_flags;
  can_status_flags = uVar3 & 0xfeff | ((uVar4 & 0x1000) >> 0xc) << 8;
  return;
}


