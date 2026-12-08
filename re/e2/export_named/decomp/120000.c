
//////// init_clear_flags_fd6c @ 120000  size 62
// callers: 128ae4

/* [med/b14] [med/os] clears flag bytes 0xFD6C..0xFD7B (reused) */

void init_clear_flags_fd6c(void)

{
  eng_throttle_flags._0_1_ = 0;
  eng_throttle_flags._1_1_ = 0;
  immo_status_word._0_1_ = 0;
  immo_status_word._1_1_ = 0;
  diag_lamp_status._0_1_ = 0;
  diag_lamp_status._1_1_ = 0;
  DAT_00fd72._0_1_ = 0;
  DAT_00fd72._1_1_ = 0;
  DAT_00fd78._0_1_ = 0;
  DAT_00fd78._1_1_ = 0;
  diag_flags_fd74._0_1_ = 0;
  diag_flags_fd74._1_1_ = 0;
  DAT_00fd76._0_1_ = 0;
  DAT_00fd76._1_1_ = 0;
  status_fd7a._1_1_ = 0;
  return;
}



//////// ac_module_init @ 12003e  size 22
// callers: 12c90c

/* [med/b14] [med/sensors_idle_ac] A/C power-on init: clear FD6C.15, E030=cal 0x28f, clear FD12.15,
   reset clutch/flag state */

void ac_module_init(void)

{
  ushort uVar1;
  
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0x7fff;
  ac_init_byte = ac_init_e030;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0x7fff;
  ac_clutch_state_reset();
  ac_flags_reset();
  return;
}



//////// ac_module_reset @ 120054  size 30
// callers: 12c7c0

/* [med/b14] [med/sensors_idle_ac] A/C module reset (list2 path): as ac_module_init plus clears fan
   stage/timer */

void ac_module_reset(void)

{
  ushort uVar1;
  
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0x7fff;
  ac_init_byte = ac_init_e030;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0x7fff;
  ac_clutch_state_reset();
  ac_flags_reset();
  ac_fan_stage = 0;
  ac_fan_timer = 0;
  return;
}



//////// ac_module_reset2 @ 120072  size 48
// callers: 12c9d6

/* [med/b14] [med/sensors_idle_ac] full A/C reset: clears FD12/FD14 bits, E07B, torque, fan state,
   resets clutch state and output */

void ac_module_reset2(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xefff;
  DAT_00e07b = 0;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfffd;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfffe;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xbfff;
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0x7fff;
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0xdfff;
  ac_torque = 0;
  ac_fan_stage = 0;
  ac_fan_timer = 0;
  ac_clutch_state_reset();
  ac_flags_reset();
  ac_clutch_output();
  return;
}



//////// ac_reset_flags @ 1200a2  size 6
// callers: 1382c8

/* [med/b14] [med/sensors_idle_ac] clears FDD2.0/.1 at init (reused) */

void ac_reset_flags(void)

{
  ushort uVar1;
  
  uVar1 = ff_capture_flags;
  ff_capture_flags = uVar1 & 0xfffd;
  uVar1 = ff_capture_flags;
  ff_capture_flags = uVar1 & 0xfffe;
  return;
}



//////// ac_fan_task @ 1200a8  size 448
// callers: 1388cc

/* WARNING: Removing unreachable block (ram,0x1200c2) */
/* [high/b14] [high/sensors_idle_ac] A/C main 16 ms: pressure read, request, fan stage, cut-offs,
   clutch (reused) */

void ac_fan_task(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  uVar3 = DAT_00fd10;
  DAT_00fd10 = uVar3 & 0xff7f;
  uVar3 = DAT_00fd10;
  DAT_00fd10 = uVar3 & 0xfeff;
  ac_pressure_read();
  ac_request();
  if (((cfg_opt_0340 & 0x20) != 0) || ((ac_option_bits & 2) == 0)) {
    if ((ac_option_bits & 0x80) == 0) {
      if ((cfg_opt_0340 & 0x20) == 0) {
        uVar3 = DAT_00fd10;
        DAT_00fd10 = uVar3 & 0xfff7;
        uVar3 = DAT_00fd10;
        DAT_00fd10 = uVar3 & 0xffef;
      }
      else {
        uVar5 = DAT_00fd10;
        uVar4 = DAT_00fd12;
        uVar3 = DAT_00fd10;
        DAT_00fd10 = uVar3 & 0xfff7 | ((uVar4 & 0x2000) >> 0xd) << 3;
        uVar5 = DAT_00fd10;
        uVar4 = DAT_00fd12;
        uVar3 = DAT_00fd10;
        DAT_00fd10 = uVar3 & 0xffef | ((uVar4 & 0x4000) >> 0xe) << 4;
      }
    }
    else {
      uVar5 = DAT_00fd10;
      uVar4 = DAT_00fd72;
      uVar3 = DAT_00fd10;
      DAT_00fd10 = uVar3 & 0xfff7 | ((uVar4 & 0x400) >> 10) << 3;
      uVar3 = DAT_00fd10;
      DAT_00fd10 = uVar3 & 0xffef;
    }
    goto LAB_120258;
  }
  uVar3 = ac_pressure;
  if (DAT_10a516 < uVar3) {
    ac_fan_stage = 3;
  }
  else {
    uVar3 = ac_pressure;
    if (DAT_10a514 < uVar3) {
      uVar3 = eng_throttle_flags;
      if ((uVar3 & 0x8000) != 0) {
        uVar6 = lib_sub_u16_floor0(DAT_10a516,DAT_10a518);
        uVar3 = ac_pressure;
        uVar4 = ac_pressure;
        if (uVar6 == uVar4 || uVar6 < uVar3) goto LAB_12017a;
      }
      ac_fan_stage = 2;
    }
    else {
      uVar3 = ac_pressure;
      if (ac_fan_press_thr < uVar3) {
        uVar3 = eng_throttle_flags;
        if ((uVar3 & 0x8000) != 0) {
          uVar6 = lib_sub_u16_floor0(DAT_10a514,DAT_10a518);
          uVar3 = ac_pressure;
          uVar4 = ac_pressure;
          if (uVar6 == uVar4 || uVar6 < uVar3) goto LAB_12017a;
        }
        ac_fan_stage = 1;
      }
      else {
        uVar3 = eng_throttle_flags;
        if ((uVar3 & 0x8000) != 0) {
          uVar6 = lib_sub_u16_floor0(ac_fan_press_thr,DAT_10a518);
          uVar3 = ac_pressure;
          uVar4 = ac_pressure;
          if (uVar6 == uVar4 || uVar6 < uVar3) goto LAB_12017a;
        }
        ac_fan_stage = 0;
      }
    }
  }
LAB_12017a:
  uVar3 = eng_throttle_flags;
  if (((uVar3 & 0x8000) == 0) && (uVar3 = eng_throttle_flags, (uVar3 & 0x2000) == 0)) {
    uVar3 = DAT_00fd10;
    DAT_00fd10 = uVar3 & 0xfff7;
    uVar3 = DAT_00fd10;
    DAT_00fd10 = uVar3 & 0xffef;
    ac_fan_timer = 0;
  }
  else {
    cVar1 = ac_fan_stage;
    if (((cVar1 == '\x03') || ((cVar1 == '\x02' && (bVar2 = vss_speed, bVar2 < DAT_108298)))) &&
       ((uVar3 = DAT_00fd10, (uVar3 & 8) == 0 || (uVar3 = DAT_00fd10, (uVar3 & 0x10) == 0)))) {
      uVar3 = DAT_00fd10;
      DAT_00fd10 = uVar3 | 8;
      uVar3 = DAT_00fd10;
      DAT_00fd10 = uVar3 | 0x10;
      ac_fan_timer = ac_fan_hold_time;
    }
    else {
      cVar1 = ac_fan_stage;
      if ((((((cVar1 == '\x02') && (bVar2 = vss_speed, DAT_108298 <= bVar2)) && (bVar2 < DAT_108299)
            ) || ((cVar1 = ac_fan_stage, cVar1 == '\x01' && (bVar2 = vss_speed, bVar2 < DAT_108297))
                 )) ||
          (((cVar1 = ac_fan_stage, cVar1 == '\0' && (bVar2 = vss_speed, bVar2 < ac_fan_speed_thr))
           && ((uVar3 = DAT_00fd92, (uVar3 & 0x1000) == 0 ||
               (uVar3 = Ram00fddc, (uVar3 & 0x1000) == 0)))))) &&
         ((uVar3 = DAT_00fd10, (uVar3 & 8) == 0 || (uVar3 = DAT_00fd10, (uVar3 & 0x10) != 0)))) {
        cVar1 = ac_fan_timer;
        if (cVar1 == '\0') {
          uVar3 = DAT_00fd10;
          DAT_00fd10 = uVar3 | 8;
          uVar3 = DAT_00fd10;
          DAT_00fd10 = uVar3 & 0xffef;
          ac_fan_timer = ac_fan_hold_time;
        }
      }
      else {
        cVar1 = ac_fan_stage;
        if (((((cVar1 == '\x02') && (bVar2 = vss_speed, DAT_108299 <= bVar2)) ||
             ((cVar1 = ac_fan_stage, cVar1 == '\x01' && (bVar2 = vss_speed, DAT_108297 <= bVar2))))
            || ((cVar1 = ac_fan_stage, cVar1 == '\0' &&
                (bVar2 = vss_speed, ac_fan_speed_thr <= bVar2)))) &&
           (cVar1 = ac_fan_timer, cVar1 == '\0')) {
          uVar3 = DAT_00fd10;
          DAT_00fd10 = uVar3 & 0xfff7;
          uVar3 = DAT_00fd10;
          DAT_00fd10 = uVar3 & 0xffef;
        }
      }
    }
  }
LAB_120258:
  ac_cutoff_conditions();
  ac_clutch_state();
  ac_clutch_output();
  return;
}



//////// ac_dead_mask_lookup @ 120268  size 40
// callers: 

/* [low/b14] [low/sensors_idle_ac] dead code (no callers): returns 0xFD for arg 0..2 else 0xFB
   (output-driver mask constant) */

undefined2 ac_dead_mask_lookup(char param_1)

{
  if (param_1 == '\0') {
    return 0xfd;
  }
  if (param_1 == '\x01') {
    return 0xfd;
  }
  if (param_1 == '\x02') {
    return 0xfd;
  }
  return 0xfb;
}



//////// ac_request @ 120290  size 846
// callers: 1200a8

/* WARNING: Removing unreachable block (ram,0x1204f4) */
/* [high/b14] [high/sensors_idle_ac] A/C request P2.3 -> FD6C.15 with delay; FD6C.13; sets FDD2.0;
   E078 (reused) */

ushort ac_request(void)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar8;
  short sVar6;
  ushort uVar7;
  byte extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 uVar9;
  
  uVar7 = DAT_00fd10;
  DAT_00fd10 = uVar7 & 0xffdf;
  bVar8 = 0;
  if ((cfg_opt_0340 & 0x20) == 0) {
    uVar4 = io_p2_debounced;
    uVar7 = DAT_00fd12;
    DAT_00fd12 = uVar7 & 0xfdff | ((uVar4 & 8) >> 3) << 9;
    uVar7 = eng_throttle_flags;
    if (((((uVar7 & 0x80) == 0) || (uVar7 = DAT_00fd2c, (uVar7 & 0x40) != 0)) ||
        (uVar7 = fuel_cut_flags, (uVar7 & 0x400) != 0)) ||
       ((uVar7 = fuel_cut_flags, (uVar7 & 0x800) != 0 ||
        (uVar7 = fuel_cut_flags, (uVar7 & 0x1000) != 0)))) {
      uVar7 = DAT_00fd12;
      DAT_00fd12 = uVar7 & 0xfbff;
    }
    else {
      uVar7 = DAT_00fd12;
      uVar4 = DAT_00fd12;
      DAT_00fd12 = uVar4 & 0xfbff | ((uVar7 & 0x200) >> 9) << 10;
    }
    if (((ac_option_bits & 2) == 0) ||
       (((ac_option_bits & 2) != 0 && (uVar7 = DAT_00fd24, (uVar7 & 0x200) == 0)))) {
      uVar7 = DAT_00fd12;
      if ((uVar7 & 0x400) == 0) {
        uVar7 = eng_throttle_flags;
        eng_throttle_flags = uVar7 & 0x7fff;
        bVar8 = 0;
        ac_request_delay = ac_request_delay;
      }
      else {
        cVar2 = ac_request_delay;
        bVar8 = 0;
        if (cVar2 == '\0') {
          uVar7 = eng_throttle_flags;
          if ((uVar7 & 0x8000) == 0) {
            uVar7 = DAT_00fd10;
            DAT_00fd10 = uVar7 | 0x20;
          }
          uVar7 = eng_throttle_flags;
          eng_throttle_flags = uVar7 | 0x8000;
        }
      }
    }
  }
  else {
    uVar3 = adc_batt_filt;
    sVar6 = 0;
    if ((((byte)((ushort)uVar3 >> 8) < DAT_108290) ||
        (uVar7 = fuel_cut_flags, (uVar7 & 0x1000) != 0)) || (sVar6 = immo_comm_state, sVar6 == 2)) {
      bVar8 = (byte)((ushort)sVar6 >> 8);
      ac_init_byte = ac_init_e030;
      uVar7 = DAT_00fd12;
      DAT_00fd12 = uVar7 & 0x7fff;
    }
    else {
      cVar2 = ac_init_byte;
      bVar8 = (byte)((ushort)sVar6 >> 8);
      if (cVar2 == '\0') {
        uVar7 = DAT_00fd12;
        DAT_00fd12 = uVar7 | 0x8000;
      }
      else {
        uVar7 = DAT_00fd12;
        DAT_00fd12 = uVar7 & 0x7fff;
      }
    }
    uVar7 = DAT_00fd12;
    if ((uVar7 & 0x8000) == 0) {
      uVar7 = DAT_00fd12;
      DAT_00fd12 = uVar7 & 0xefff;
      uVar7 = DAT_00fd12;
      DAT_00fd12 = uVar7 & 0xf7ff;
      uVar7 = DAT_00fd12;
      DAT_00fd12 = uVar7 & 0xdfff;
      uVar7 = DAT_00fd12;
      DAT_00fd12 = uVar7 & 0xbfff;
      uVar7 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar7 & 0xfffd;
      uVar7 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar7 & 0xfffe;
      uVar7 = DAT_00fd90;
      DAT_00fd90 = uVar7 & 0xfffb;
      DAT_00e07b = 0;
      DAT_00e031 = DAT_108291;
    }
    else {
      uVar7 = cc7_low_time;
      uVar4 = cc7_low_time;
      if ((DAT_10a4f0 - 0x20U == uVar4 || DAT_10a4f0 - 0x20U < uVar7) &&
         (uVar7 = cc7_low_time, uVar7 <= DAT_10a4f0 + 0x1010U)) {
        uVar3 = cc7_low_time;
        uVar7 = lib_sub_u16_floor0(uVar3,DAT_10a4f0);
        uVar7 = uVar7 >> 4;
        if (0xff < uVar7) {
          uVar7 = 0xff;
        }
        DAT_00e07b = (char)uVar7;
        uVar4 = immo_notauth_lamp_flag;
        immo_notauth_lamp_flag = uVar4 & 0xfffd;
      }
      else {
        uVar7 = cc7_low_time;
        uVar4 = cc7_low_time;
        if ((DAT_10a502 == uVar4 || DAT_10a502 < uVar7) &&
           (uVar7 = cc7_low_time, uVar7 <= DAT_10a504)) {
          uVar7 = DAT_00fd12;
          DAT_00fd12 = uVar7 & 0xdfff;
          uVar7 = DAT_00fd12;
          DAT_00fd12 = uVar7 & 0xbfff;
          uVar7 = immo_notauth_lamp_flag;
          immo_notauth_lamp_flag = uVar7 & 0xfffd;
          uVar7 = DAT_10a502;
        }
        else {
          uVar7 = cc7_low_time;
          uVar4 = cc7_low_time;
          if ((DAT_10a506 == uVar4 || DAT_10a506 < uVar7) &&
             (uVar7 = cc7_low_time, uVar7 <= DAT_10a508)) {
            uVar7 = DAT_00fd12;
            DAT_00fd12 = uVar7 | 0x2000;
            uVar7 = DAT_00fd12;
            DAT_00fd12 = uVar7 & 0xbfff;
            uVar7 = immo_notauth_lamp_flag;
            immo_notauth_lamp_flag = uVar7 & 0xfffd;
            uVar7 = DAT_10a506;
          }
          else {
            uVar7 = cc7_low_time;
            uVar4 = cc7_low_time;
            if ((DAT_10a50a == uVar4 || DAT_10a50a < uVar7) &&
               (uVar7 = cc7_low_time, uVar7 <= DAT_10a50c)) {
              uVar7 = DAT_00fd12;
              DAT_00fd12 = uVar7 & 0xdfff;
              uVar7 = DAT_00fd12;
              DAT_00fd12 = uVar7 | 0x4000;
              uVar7 = immo_notauth_lamp_flag;
              immo_notauth_lamp_flag = uVar7 & 0xfffd;
              uVar7 = DAT_10a50a;
            }
            else {
              uVar4 = cc7_low_time;
              uVar5 = cc7_low_time;
              uVar7 = DAT_10a50e;
              if ((DAT_10a50e == uVar5 || DAT_10a50e < uVar4) &&
                 (uVar4 = cc7_low_time, uVar4 <= DAT_10a510)) {
                uVar4 = DAT_00fd12;
                DAT_00fd12 = uVar4 | 0x2000;
                uVar4 = DAT_00fd12;
                DAT_00fd12 = uVar4 | 0x4000;
                uVar4 = immo_notauth_lamp_flag;
                immo_notauth_lamp_flag = uVar4 & 0xfffd;
              }
              else {
                uVar4 = immo_notauth_lamp_flag;
                immo_notauth_lamp_flag = uVar4 | 2;
              }
            }
          }
        }
      }
      uVar4 = eep_status_flags;
      if ((uVar4 & 0x8000) == 0) {
        cVar2 = DAT_00e07c;
        DAT_00e07c = cVar2 + '\x01';
        bVar1 = DAT_00e07c;
        bVar8 = (byte)(uVar7 >> 8);
        if (2 < bVar1) {
          hw_init_cc7_capture();
          uVar7 = immo_notauth_lamp_flag;
          immo_notauth_lamp_flag = uVar7 | 1;
          DAT_00e07c = 0;
          bVar8 = extraout_RH4;
        }
      }
      else {
        uVar7 = cc7_high_time;
        uVar4 = cc7_high_time;
        if ((DAT_10a4f2 == uVar4 || DAT_10a4f2 < uVar7) &&
           (uVar7 = cc7_high_time, uVar7 <= DAT_10a4f4)) {
          uVar7 = DAT_00fd12;
          DAT_00fd12 = uVar7 | 0x1000;
          uVar7 = DAT_00fd12;
          DAT_00fd12 = uVar7 | 0x800;
          uVar7 = immo_notauth_lamp_flag;
          immo_notauth_lamp_flag = uVar7 & 0xfffe;
          uVar7 = DAT_10a4f2;
        }
        else {
          uVar7 = cc7_high_time;
          uVar4 = cc7_high_time;
          if ((DAT_10a4f6 == uVar4 || DAT_10a4f6 < uVar7) &&
             (uVar7 = cc7_high_time, uVar7 <= DAT_10a4f8)) {
            uVar7 = DAT_00fd12;
            DAT_00fd12 = uVar7 & 0xefff;
            uVar7 = DAT_00fd12;
            DAT_00fd12 = uVar7 | 0x800;
            uVar7 = immo_notauth_lamp_flag;
            immo_notauth_lamp_flag = uVar7 & 0xfffe;
            uVar7 = DAT_10a4f6;
          }
          else {
            uVar7 = cc7_high_time;
            uVar4 = cc7_high_time;
            if ((DAT_10a4fa == uVar4 || DAT_10a4fa < uVar7) &&
               (uVar7 = cc7_high_time, uVar7 <= DAT_10a4fc)) {
              uVar7 = DAT_00fd12;
              DAT_00fd12 = uVar7 & 0xefff;
              uVar7 = DAT_00fd12;
              DAT_00fd12 = uVar7 & 0xf7ff;
              uVar7 = immo_notauth_lamp_flag;
              immo_notauth_lamp_flag = uVar7 & 0xfffe;
              uVar7 = DAT_10a4fa;
            }
            else {
              uVar4 = cc7_high_time;
              uVar5 = cc7_high_time;
              uVar7 = DAT_10a4fe;
              if ((DAT_10a4fe == uVar5 || DAT_10a4fe < uVar4) &&
                 (uVar4 = cc7_high_time, uVar4 <= DAT_10a500)) {
                uVar4 = DAT_00fd12;
                DAT_00fd12 = uVar4 | 0x1000;
                uVar4 = DAT_00fd12;
                DAT_00fd12 = uVar4 & 0xf7ff;
                uVar4 = immo_notauth_lamp_flag;
                immo_notauth_lamp_flag = uVar4 & 0xfffe;
              }
              else {
                uVar4 = immo_notauth_lamp_flag;
                immo_notauth_lamp_flag = uVar4 | 1;
              }
            }
          }
        }
        bVar8 = (byte)(uVar7 >> 8);
        DAT_00e07c = 0;
        uVar7 = eep_status_flags;
        eep_status_flags = uVar7 & 0x7fff;
      }
      uVar7 = ff_capture_flags;
      if ((uVar7 & 2) == 0) {
        uVar7 = immo_notauth_lamp_flag;
        if (((uVar7 & 1) == 0) && (uVar7 = immo_notauth_lamp_flag, (uVar7 & 2) == 0)) {
          uVar7 = ff_capture_flags;
          ff_capture_flags = uVar7 | 2;
        }
      }
      else {
        uVar7 = immo_notauth_lamp_flag;
        if (((uVar7 & 1) == 0) && (uVar7 = immo_notauth_lamp_flag, (uVar7 & 2) == 0)) {
          uVar7 = DAT_00fd90;
          DAT_00fd90 = uVar7 & 0xfffb;
          uVar7 = immo_notauth_lamp_flag;
          immo_notauth_lamp_flag = uVar7 & 0xfffb;
          DAT_00e031 = DAT_108291;
        }
        else {
          uVar7 = DAT_00fd90;
          DAT_00fd90 = uVar7 | 4;
          cVar2 = DAT_00e031;
          if (cVar2 == '\0') {
            uVar7 = diag_fault_flags;
            diag_fault_flags = uVar7 | 4;
            uVar7 = immo_notauth_lamp_flag;
            immo_notauth_lamp_flag = uVar7 | 4;
          }
        }
        uVar7 = immo_notauth_lamp_flag;
        if (((uVar7 & 4) != 0) || (uVar7 = fuel_cut_flags, (uVar7 & 0x4000) == 0)) {
          uVar7 = DAT_00fd12;
          DAT_00fd12 = uVar7 & 0xefff;
          uVar7 = DAT_00fd12;
          DAT_00fd12 = uVar7 & 0xf7ff;
          uVar7 = DAT_00fd12;
          DAT_00fd12 = uVar7 & 0xdfff;
          uVar7 = DAT_00fd12;
          DAT_00fd12 = uVar7 & 0xbfff;
          uVar7 = DAT_00fd90;
          DAT_00fd90 = uVar7 & 0xfffb;
          DAT_00e07b = 0;
        }
      }
    }
    uVar7 = eng_throttle_flags;
    if (((uVar7 & 0x8000) == 0) && (uVar7 = DAT_00fd12, (uVar7 & 0x800) != 0)) {
      uVar7 = DAT_00fd10;
      DAT_00fd10 = uVar7 | 0x20;
    }
    uVar7 = DAT_00fd12;
    uVar4 = eng_throttle_flags;
    eng_throttle_flags = uVar4 & 0x7fff | ((uVar7 & 0x800) >> 0xb) << 0xf;
  }
  bVar1 = cfg_opt_0340 & 0x20;
  if ((bVar1 == 0) && ((ac_option_bits & 2) != 0)) {
    uVar7 = eng_throttle_flags;
    if ((uVar7 & 0x8000) == 0) {
      cVar2 = DAT_00e03e;
      uVar7 = (ushort)bVar8 << 8;
      if (cVar2 == '\0') {
        uVar4 = eng_throttle_flags;
        eng_throttle_flags = uVar4 & 0xdfff;
      }
    }
    else {
      DAT_00e03e = DAT_108292;
      uVar7 = ac_pressure;
      if (ac_high_load_thr < uVar7) {
        uVar4 = eng_throttle_flags;
        eng_throttle_flags = uVar4 | 0x2000;
      }
      else {
        uVar7 = ac_pressure;
        if (uVar7 < DAT_10a51c) {
          uVar4 = eng_throttle_flags;
          eng_throttle_flags = uVar4 & 0xdfff;
        }
      }
    }
  }
  else {
    uVar7 = DAT_00fd12;
    if ((((uVar7 & 0x1000) == 0) || (bVar1 == 0)) &&
       ((uVar7 = eng_throttle_flags, (uVar7 & 0x8000) == 0 || (bVar1 != 0)))) {
      cVar2 = DAT_00e03e;
      uVar7 = (ushort)bVar8 << 8;
      if (cVar2 == '\0') {
        uVar4 = eng_throttle_flags;
        eng_throttle_flags = uVar4 & 0xdfff;
      }
    }
    else {
      uVar7 = eng_throttle_flags;
      eng_throttle_flags = uVar7 | 0x2000;
      uVar7 = CONCAT11(bVar8,DAT_108292);
      DAT_00e03e = DAT_108292;
    }
  }
  if ((bVar1 == 0) && ((ac_option_bits & 2) != 0)) {
    ac_torque_estimate();
    bVar8 = ac_torque;
    uVar7 = CONCAT11(extraout_RH4_00,bVar8);
    if (bVar8 < ac_torque_min) {
      ac_torque = ac_torque_min;
    }
    else {
      bVar8 = ac_torque;
      uVar7 = CONCAT11(extraout_RH4_00,bVar8);
      if (DAT_10829d < bVar8) {
        ac_torque = DAT_10829d;
      }
    }
  }
  else {
    uVar7 = CONCAT11((char)(uVar7 >> 8),cfg_opt_0340) & 0xff20;
    if (((cfg_opt_0340 & 0x20) == 0) ||
       (uVar7 = CONCAT11((char)(uVar7 >> 8),cfg_opt_0340) & 0xff10, (cfg_opt_0340 & 0x10) != 0)) {
      uVar4 = eng_throttle_flags;
      if ((uVar4 & 0x8000) == 0) {
        ac_torque = 0;
      }
      else {
        uVar4 = eng_throttle_flags;
        uVar9 = (undefined1)(uVar7 >> 8);
        if ((uVar4 & 0x2000) == 0) {
          uVar7 = CONCAT11(uVar9,DAT_108293);
          ac_torque = DAT_108293;
        }
        else {
          uVar7 = CONCAT11(uVar9,DAT_108294);
          ac_torque = DAT_108294;
        }
      }
    }
    else {
      uVar9 = DAT_00e07b;
      uVar7 = CONCAT11((char)(uVar7 >> 8),uVar9);
      ac_torque = uVar9;
    }
  }
  uVar4 = eng_throttle_flags;
  if (((uVar4 & 0x8000) != 0) || (uVar4 = ff_capture_flags, (uVar4 & 2) != 0)) {
    uVar4 = ff_capture_flags;
    ff_capture_flags = uVar4 | 1;
  }
  uVar3 = status_fd7a;
  uVar5 = ff_capture_flags;
  uVar4 = status_fd7a;
  status_fd7a = uVar4 & 0xffef | (uVar5 & 1) << 4;
  return uVar7;
}



//////// ac_cutoff_conditions @ 1205de  size 840
// callers: 1200a8

/* [med/b14] [med/sensors_idle_ac] compressor cut flags FD10/FD12 (rpm, speed, pressure, coolant,
   accel) (reused) */

byte ac_cutoff_conditions(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  undefined1 uVar8;
  
  bVar3 = sens_coolant;
  if (((DAT_10826c < bVar3) && (bVar3 = eng_speed_rpm32, DAT_108271 < bVar3)) &&
     (bVar3 = sens_map, DAT_108270 < bVar3)) {
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 | 0x800;
    boot_ramcode_entry = DAT_10826f;
  }
  uVar1 = DAT_00fd1a;
  if ((uVar1 & 8) == 0) {
    if (boot_ramcode_entry == (code)0x0) {
      uVar1 = DAT_00fd10;
      DAT_00fd10 = uVar1 & 0xf7ff;
    }
  }
  else {
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 | 0x800;
  }
  uVar1 = flags_fd1e;
  if ((uVar1 & 0x4000) == 0) {
    cVar2 = DAT_00e001;
    if (cVar2 == '\0') {
      uVar1 = DAT_00fd10;
      DAT_00fd10 = uVar1 & 0xbfff;
    }
  }
  else {
    DAT_00e001 = DAT_10826e;
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 | 0x4000;
  }
  bVar4 = lib_add_u8_sat(DAT_108263,DAT_108264);
  bVar3 = eng_speed_rpm32;
  bVar5 = eng_speed_rpm32;
  if (bVar4 == bVar5 || bVar4 < bVar3) {
LAB_120656:
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  else {
    bVar5 = lib_add_u8_sat(DAT_108265,DAT_108266);
    bVar3 = vss_speed;
    if (bVar5 < bVar3) goto LAB_120656;
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  bVar3 = ac_torque;
  if ((DAT_108262 < bVar3) && ((uVar6 = eng_throttle_flags, (uVar6 & 0x40) == 0 || (uVar1 != 0)))) {
    DAT_00e002 = DAT_108267;
  }
  cVar2 = DAT_00e002;
  if ((cVar2 == '\0') || (uVar6 = eng_throttle_flags, (uVar6 & 0x40) == 0)) {
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 & 0xdfff;
  }
  else {
    bVar3 = eng_speed_rpm32;
    if ((bVar3 < DAT_108263) &&
       ((bVar3 = vss_speed, bVar3 <= DAT_108265 && (bVar3 = vss_nv_ratio, bVar3 <= DAT_108268)))) {
      uVar1 = DAT_00fd10;
      DAT_00fd10 = uVar1 | 0x2000;
    }
    else if (uVar1 != 0) {
      uVar1 = DAT_00fd10;
      DAT_00fd10 = uVar1 & 0xdfff;
    }
  }
  bVar3 = eng_speed_rpm32;
  if (DAT_10826d < bVar3) {
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 | 0x1000;
  }
  else {
    bVar4 = lib_sub_u8_floor0(DAT_10826d,DAT_108272);
    bVar3 = eng_speed_rpm32;
    bVar5 = eng_speed_rpm32;
    if (bVar4 != bVar5 && bVar3 <= bVar4) {
      uVar1 = DAT_00fd10;
      DAT_00fd10 = uVar1 & 0xefff;
    }
  }
  bVar3 = eng_speed_rpm32;
  if (DAT_108275 < bVar3) {
    cVar2 = DAT_00e003;
    if (cVar2 == '\0') {
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 | 4;
    }
  }
  else {
    DAT_00e003 = DAT_108277;
    bVar4 = lib_sub_u8_floor0(DAT_108275,DAT_108276);
    bVar3 = eng_speed_rpm32;
    bVar5 = eng_speed_rpm32;
    if (bVar4 != bVar5 && bVar3 <= bVar4) {
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 & 0xfffb;
    }
  }
  uVar1 = DAT_00fd72;
  if ((((uVar1 & 0x400) == 0) && (bVar3 = eng_speed_rpm32, DAT_108274 < bVar3)) &&
     (bVar3 = vss_speed, bVar3 < DAT_108273)) {
    uVar1 = DAT_00fd12;
    DAT_00fd12 = uVar1 | 2;
  }
  else {
    uVar1 = DAT_00fd12;
    DAT_00fd12 = uVar1 & 0xfffd;
  }
  if ((ac_option_bits & 2) != 0) {
    uVar1 = ac_pressure;
    if (uVar1 < ac_low_press_cut) {
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 | 0x10;
    }
    else {
      uVar6 = lib_add_u16_sat(ac_low_press_cut,DAT_10a4e8);
      uVar1 = ac_pressure;
      if (uVar6 < uVar1) {
        uVar1 = DAT_00fd12;
        DAT_00fd12 = uVar1 & 0xffef;
      }
    }
    uVar1 = ac_pressure;
    if (ac_high_press_cut < uVar1) {
      cVar2 = DAT_00e01d;
      if (cVar2 == '\0') {
        uVar1 = DAT_00fd12;
        DAT_00fd12 = uVar1 | 0x20;
      }
    }
    else {
      DAT_00e01d = DAT_108269;
      uVar7 = lib_sub_u16_floor0(ac_high_press_cut,DAT_10a4ec);
      uVar1 = ac_pressure;
      uVar6 = ac_pressure;
      if (uVar7 != uVar6 && uVar1 <= uVar7) {
        uVar1 = DAT_00fd12;
        DAT_00fd12 = uVar1 & 0xffdf;
      }
    }
  }
  uVar1 = DAT_00fd90;
  if ((((uVar1 & 0x80) == 0) && (uVar1 = DAT_00fd90, (uVar1 & 0x1000) == 0)) &&
     (bVar3 = vss_nv_ratio, DAT_108279 < bVar3)) {
    bVar3 = vss_speed;
    if ((bVar3 < DAT_108278) && (bVar3 = eng_speed_rpm32, bVar3 < DAT_10827a)) {
      bVar3 = sens_tps_rel;
      if ((DAT_10827c < bVar3) && (bVar3 = ac_torque, DAT_10827d < bVar3)) {
        uVar1 = DAT_00fd12;
        DAT_00fd12 = uVar1 | 8;
      }
      else {
        bVar3 = sens_tps_rel;
        if (bVar3 < DAT_10827b) {
          uVar1 = DAT_00fd12;
          DAT_00fd12 = uVar1 & 0xfff7;
        }
      }
    }
    else {
      bVar5 = lib_add_u8_sat(DAT_108278,DAT_10827e);
      bVar3 = vss_speed;
      if (bVar3 <= bVar5) {
        bVar5 = lib_add_u8_sat(DAT_10827a,DAT_10827f);
        bVar3 = eng_speed_rpm32;
        if (bVar3 <= bVar5) goto LAB_1207f0;
      }
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 & 0xfff7;
    }
  }
  else {
    uVar1 = DAT_00fd12;
    DAT_00fd12 = uVar1 & 0xfff7;
  }
LAB_1207f0:
  cVar2 = DAT_00e005;
  if (((cVar2 == '\0') || (bVar3 = vss_speed, DAT_108283 <= bVar3)) ||
     (bVar3 = vss_nv_ratio, bVar3 <= DAT_108285)) {
    cVar2 = DAT_00e005;
    if (cVar2 != '\0') {
      bVar4 = lib_add_u8_sat(DAT_108283,DAT_108284);
      bVar3 = vss_speed;
      bVar5 = vss_speed;
      if (bVar4 != bVar5 && bVar3 <= bVar4) {
        bVar5 = lib_sub_u8_floor0(DAT_108285,DAT_108286);
        bVar3 = vss_nv_ratio;
        if (bVar5 < bVar3) goto LAB_120856;
      }
    }
    uVar1 = DAT_00fd12;
    DAT_00fd12 = uVar1 & 0xff7f;
  }
  else {
    bVar3 = eng_speed_rpm32;
    if (((DAT_108282 < bVar3) && (bVar3 = sens_tps_rel, DAT_108287 < bVar3)) &&
       ((uVar1 = DAT_00fd90, (uVar1 & 0x1000) == 0 && (uVar1 = DAT_00fd90, (uVar1 & 0x80) == 0)))) {
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 | 0x80;
    }
  }
LAB_120856:
  uVar1 = DAT_00fd12;
  if ((uVar1 & 0x80) == 0) {
    DAT_00e005 = DAT_108281;
  }
  bVar3 = eng_speed_rpm32;
  if (bVar3 < DAT_108288) {
    uVar1 = DAT_00fd12;
    DAT_00fd12 = uVar1 | 0x100;
  }
  else {
    uVar1 = eng_throttle_flags;
    if (((uVar1 & 0x20) == 0) && (uVar1 = DAT_00fd90, (uVar1 & 0x1000) == 0)) {
      uVar8 = DAT_10828a;
    }
    else {
      uVar8 = DAT_108289;
    }
    bVar4 = lib_add_u8_sat(DAT_108288,uVar8);
    bVar3 = eng_speed_rpm32;
    bVar5 = eng_speed_rpm32;
    if (bVar4 == bVar5 || bVar4 < bVar3) {
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 & 0xfeff;
    }
  }
  if ((ac_option_bits & 4) != 0) {
    uVar1 = eng_throttle_flags;
    if ((uVar1 & 0x2000) == 0) {
      cksum_req_start = DAT_108280;
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 | 0x40;
    }
    else {
      cVar2 = cksum_req_start;
      if (cVar2 == '\0') {
        uVar1 = DAT_00fd12;
        DAT_00fd12 = uVar1 & 0xffbf;
      }
    }
  }
  uVar1 = DAT_00fd12;
  if ((uVar1 & 8) == 0) {
    DAT_00e01e = DAT_10826a;
  }
  uVar1 = DAT_00fd12;
  if ((uVar1 & 0x100) == 0) {
    DAT_00e01f = DAT_10826b;
  }
  uVar1 = DAT_00fd10;
  if (((((((uVar1 & 0x1000) == 0) && (uVar1 = DAT_00fd12, (uVar1 & 4) == 0)) &&
        (uVar1 = DAT_00fd10, (uVar1 & 0x2000) == 0)) &&
       ((uVar1 = DAT_00fd12, (uVar1 & 8) == 0 || (cVar2 = DAT_00e01e, cVar2 == '\0')))) &&
      ((uVar1 = DAT_00fd12, (uVar1 & 0x100) == 0 || (cVar2 = DAT_00e01f, cVar2 == '\0')))) &&
     (((uVar1 = DAT_00fd12, (uVar1 & 0x10) == 0 && (uVar1 = DAT_00fd12, (uVar1 & 0x20) == 0)) &&
      (uVar1 = DAT_00fd24, (uVar1 & 0x1000) == 0)))) {
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 & 0x7fff;
  }
  else {
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 | 0x8000;
  }
  if (((ac_option_bits & 2) == 0) || (uVar1 = DAT_00fd24, (uVar1 & 0x200) == 0)) {
    uVar1 = DAT_00fd10;
    if (((uVar1 & 0x800) == 0) &&
       (((uVar1 = DAT_00fd10, (uVar1 & 0x4000) == 0 && (uVar1 = DAT_00fd12, (uVar1 & 0x80) == 0)) &&
        (uVar1 = DAT_00fd12, (uVar1 & 0x40) == 0)))) {
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 & 0xfffe;
    }
    else {
      uVar1 = DAT_00fd12;
      DAT_00fd12 = uVar1 | 1;
    }
  }
  return ac_option_bits & 2;
}



//////// ac_clutch_state @ 120926  size 462
// callers: 1200a8

/* [med/b14] [med/sensors_idle_ac] compressor clutch state machine E07A, idle-up pre-engage, FD72.10
   (reused) */

ushort ac_clutch_state(void)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 extraout_RL4;
  undefined1 extraout_RL4_00;
  undefined2 in_r4;
  undefined1 uVar6;
  undefined1 extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 extraout_RH4_01;
  ushort uVar5;
  
  cVar1 = ac_clutch_state;
  uVar6 = (undefined1)((ushort)in_r4 >> 8);
  if (cVar1 == '\0') {
    uVar5 = eng_throttle_flags;
    if (((((uVar5 & 0x8000) == 0) || (uVar5 = DAT_00fd10, (uVar5 & 0x8000) != 0)) ||
        (uVar5 = DAT_00fd12, (uVar5 & 1) != 0)) || (uVar5 = DAT_00fd12, (uVar5 & 2) != 0)) {
      ac_clutch_state = 0;
    }
    else {
      ac_clutch_timer = DAT_10828d;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x400;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 & 0xfdff;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x80;
      ac_clutch_state = 1;
    }
  }
  else if (cVar1 == '\x02') {
    uVar5 = DAT_00fd10;
    if ((uVar5 & 0x8000) == 0) {
      uVar5 = eng_throttle_flags;
      if (((uVar5 & 0x8000) == 0) || (uVar5 = DAT_00fd12, (uVar5 & 1) != 0)) {
        uVar5 = DAT_00fd10;
        DAT_00fd10 = uVar5 & 0xfbff;
        uVar5 = DAT_00fd10;
        DAT_00fd10 = uVar5 | 0x100;
        ac_clutch_state = 3;
      }
      else {
        ac_clutch_state = 2;
      }
    }
    else {
      uVar5 = DAT_00fd72;
      DAT_00fd72 = uVar5 & 0xfbff;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 & 0xfbff;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x200;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x100;
      if ((ac_option_bits & 4) == 0) {
        uVar5 = DAT_00fd10;
        DAT_00fd10 = uVar5 & 0xffbf;
      }
      else {
        uVar5 = DAT_00fd28;
        if ((uVar5 & 0x1000) != 0) {
          uVar5 = DAT_00fd10;
          DAT_00fd10 = uVar5 | 0x40;
          DAT_00e006 = DAT_10828e;
        }
      }
      uVar6 = 0;
      ac_clutch_state = 0;
    }
  }
  else if (cVar1 == '\x03') {
    uVar5 = eng_throttle_flags;
    if ((((uVar5 & 0x8000) == 0) || (uVar5 = DAT_00fd12, (uVar5 & 1) != 0)) ||
       (uVar5 = DAT_00fd10, (uVar5 & 0x8000) != 0)) {
      cVar1 = ac_clutch_timer;
      if ((cVar1 == '\0') || (uVar5 = DAT_00fd10, (uVar5 & 0x8000) != 0)) {
        uVar5 = DAT_00fd72;
        DAT_00fd72 = uVar5 & 0xfbff;
        ac_clutch_timer = 0;
        uVar5 = DAT_00fd10;
        DAT_00fd10 = uVar5 | 0x200;
        if ((ac_option_bits & 4) == 0) {
          uVar5 = DAT_00fd10;
          DAT_00fd10 = uVar5 & 0xffbf;
        }
        else {
          uVar5 = DAT_00fd28;
          if ((uVar5 & 0x1000) != 0) {
            uVar5 = DAT_00fd10;
            DAT_00fd10 = uVar5 | 0x40;
            DAT_00e006 = DAT_10828e;
          }
        }
        uVar6 = 0;
        ac_clutch_state = 0;
      }
      else {
        ac_clutch_state = 3;
      }
    }
    else {
      ac_clutch_timer = 0;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x400;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x80;
      ac_clutch_state = 2;
    }
  }
  else if (cVar1 == '\x01') {
    uVar5 = eng_throttle_flags;
    if (((((uVar5 & 0x8000) == 0) || (uVar5 = DAT_00fd10, (uVar5 & 0x8000) != 0)) ||
        (uVar5 = DAT_00fd12, (uVar5 & 1) != 0)) || (uVar5 = DAT_00fd12, (uVar5 & 2) != 0)) {
      ac_clutch_timer = 0;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 & 0xfbff;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x200;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x100;
      ac_clutch_state = 0;
    }
    else {
      cVar1 = ac_clutch_timer;
      if (cVar1 == '\0') {
        uVar5 = DAT_00fd72;
        DAT_00fd72 = uVar5 | 0x400;
        if ((ac_option_bits & 4) == 0) {
          uVar5 = DAT_00fd10;
          DAT_00fd10 = uVar5 & 0xffbf;
        }
        else {
          uVar5 = DAT_00fd28;
          if ((uVar5 & 0x1000) != 0) {
            uVar5 = DAT_00fd10;
            DAT_00fd10 = uVar5 | 0x40;
            DAT_00e006 = DAT_10828e;
          }
        }
        uVar6 = 0;
        ac_clutch_state = 2;
      }
      else {
        ac_clutch_state = 1;
      }
    }
  }
  else {
    ac_clutch_state_reset();
    uVar6 = extraout_RH4;
  }
  cVar1 = ac_clutch_state;
  if (cVar1 == '\0') {
    ac_clutch_state_diag = 0;
  }
  else if (cVar1 == '\x02') {
    uVar5 = eng_throttle_flags;
    if ((uVar5 & 0x2000) == 0) {
      ac_clutch_timer = DAT_10828c;
    }
    else {
      ac_clutch_timer = DAT_10828b;
    }
    ac_clutch_state_diag = 0x20;
  }
  else if (cVar1 == '\x03') {
    uVar6 = ac_clutch_timer;
    lib_sub_u8_floor0(uVar6,1);
    ac_clutch_timer = extraout_RL4;
    ac_clutch_state_diag = 0x30;
    uVar6 = extraout_RH4_00;
  }
  else if (cVar1 == '\x01') {
    uVar6 = ac_clutch_timer;
    lib_sub_u8_floor0(uVar6,1);
    ac_clutch_timer = extraout_RL4_00;
    ac_clutch_state_diag = 0x10;
    uVar6 = extraout_RH4_01;
  }
  uVar5 = CONCAT11(uVar6,ac_option_bits) & 0xff04;
  if ((ac_option_bits & 4) == 0) {
    return uVar5;
  }
  cVar1 = DAT_00e006;
  uVar5 = CONCAT11((char)(uVar5 >> 8),cVar1);
  if (cVar1 == '\0') {
    uVar2 = idle_target_rpm;
    uVar3 = crank_rpm;
    uVar5 = lib_absdiff_u16(uVar2,uVar3);
    if (uVar5 <= DAT_10a4ee) goto LAB_120af0;
  }
  uVar4 = DAT_00fd28;
  if ((uVar4 & 0x1000) != 0) {
    return uVar5;
  }
LAB_120af0:
  uVar4 = DAT_00fd10;
  DAT_00fd10 = uVar4 & 0xffbf;
  return uVar5;
}



//////// ac_clutch_state_reset @ 120af4  size 34
// callers: 120072 12003e 120054 120926

/* [med/b14] [med/sensors_idle_ac] reset clutch state machine: E07A=0, E29C=0, clear FD72.10/FD10
   bits, set FD10.9, clear clutch timer/E006 */

void ac_clutch_state_reset(void)

{
  ushort uVar1;
  
  ac_clutch_state = 0;
  ac_clutch_state_diag = 0;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xffbf;
  ac_clutch_timer = 0;
  DAT_00e006 = 0;
  ac_clutch_state = 0;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 | 0x200;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xfbff;
  return;
}



//////// ac_flags_reset @ 120b16  size 74
// callers: 120072 12003e 120054

/* [med/b14] [med/sensors_idle_ac] clear A/C feature flags FD10/FD12 + E001..E01F block; set/clear
   FD12.5 per option cal (ac_option_bits bit1) */

byte ac_flags_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xefff;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xfffb;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 & 0xffef;
  boot_ramcode_entry = (code)0x0;
  DAT_00e002 = 0;
  DAT_00e001 = 0;
  DAT_00e003 = 0;
  cksum_req_start = 0;
  DAT_00e005 = 0;
  DAT_00e01d = 0;
  DAT_00e01e = 0;
  DAT_00e01f = 0;
  if ((ac_option_bits & 2) == 0) {
    uVar1 = DAT_00fd12;
    DAT_00fd12 = uVar1 & 0xffdf;
    return ac_option_bits & 2;
  }
  uVar1 = DAT_00fd12;
  DAT_00fd12 = uVar1 | 0x20;
  return ac_option_bits & 2;
}



//////// ac_torque_estimate @ 120b60  size 362
// callers: 120290

/* [med/b14] [med/sensors_idle_ac] compressor torque E078 from pressure and RPM (reused) */

void ac_torque_estimate(void)

{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  ushort uVar4;
  undefined1 uVar5;
  ushort uVar6;
  undefined4 local_10;
  undefined2 local_c;
  undefined2 local_a;
  
  uVar2 = ac_pressure;
  uVar6 = (ushort)((uint)DAT_10a522 * (uint)uVar2);
  uVar6 = ((uVar6 & 0x80) >> 7) +
          (uVar6 >> 8 | (short)((uint)DAT_10a522 * (uint)uVar2 >> 0x10) << 8);
  bVar1 = DAT_10a520 < uVar6;
  if (bVar1) {
    uVar6 = lib_sub_u16_floor0(uVar6,DAT_10a520);
  }
  else {
    uVar6 = lib_sub_u16_floor0(DAT_10a520,uVar6);
  }
  uVar4 = crank_rpm;
  uVar2 = (ushort)((uint)uVar4 * (uint)DAT_10829b);
  iVar3 = (uint)(((uVar2 & 0x80) >> 7) +
                (uVar2 >> 8 | (short)((uint)uVar4 * (uint)DAT_10829b >> 0x10) << 8)) * (uint)uVar6;
  uVar6 = ac_pressure;
  local_10 = (uint)DAT_10a51e * (uint)uVar6;
  if (bVar1) {
    local_c = (undefined2)local_10;
    local_a = (undefined2)((uint)local_10 >> 0x10);
    local_10 = lib_add_s32_sat(local_c,local_a,(short)iVar3,(short)((uint)iVar3 >> 0x10));
  }
  else {
    local_10 = local_10 - iVar3;
    if (local_10 < 0) {
      local_10 = 0;
    }
  }
  uVar6 = -((short)local_10 >> 0xf) + local_10._2_2_;
  uVar2 = ((short)local_10._2_2_ >> 0xf) + (ushort)CARRY2(-((short)local_10 >> 0xf),local_10._2_2_);
  if (!(uVar2 == (uVar6 != 0xffff) && uVar6 == 0xffff ||
       (short)uVar2 < (short)(ushort)(uVar6 != 0xffff))) {
    uVar6 = 0xffff;
  }
  if (uVar6 < 0x100) {
    uVar5 = (undefined1)uVar6;
  }
  else {
    uVar5 = 0xff;
  }
  ac_torque = uVar5;
  return;
}



//////// ac_pressure_read @ 120cca  size 160
// callers: 1200a8

/* [high/b14] [high/sensors_idle_ac] ch10 (pin18) -> E2CC, only if cal 0x342.1 & FDD2.0; DTC 0x13
   (reused) */

void ac_pressure_read(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  if (((ac_option_bits & 2) == 0) || (uVar3 = ff_capture_flags, (uVar3 & 1) == 0)) {
    ac_pressure = 0;
    dtc2_set_clear_fault(0,0x13,0);
    ac_pressure_half = 0;
  }
  else {
    uVar3 = adc_ch10_ac_pressure;
    cVar1 = adc_convert_desc(0x53ce,uVar3 & 0x3ff,0xe364);
    uVar2 = adc_conv_scratch;
    DAT_00e2d0 = uVar2;
    uVar2 = adc_conv_result;
    ac_pressure_raw64 = uVar2;
    if (cVar1 == '\0') {
      dtc2_set_clear_fault(0,0x13,0);
      uVar2 = ac_pressure_raw64;
      uVar2 = lib_sub_u16_floor0(uVar2,0x937);
      ac_pressure = uVar2;
      uVar3 = lib_div_u32_u16_sat(uVar2,0,0xac);
      ac_pressure = uVar3;
      ac_pressure_half = uVar3 >> 1;
    }
    else {
      dtc2_set_clear_fault(1,0x13,0);
      uVar3 = Ram00fddc;
      if ((uVar3 & 0x1000) != 0) {
        ac_pressure = 0;
        ac_pressure_half = 0;
      }
    }
  }
  return;
}



//////// ac_clutch_output @ 120d6a  size 28
// callers: 120072 1200a8

/* [high/b14] [high/sensors_idle_ac] FD72.10 -> output driver FDB4.10 (reused) */

void ac_clutch_output(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd38;
  if ((uVar1 & 4) == 0) {
    uVar1 = DAT_00fd72;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 & 0xff7f;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 0x40) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 & 0xfbff;
      }
    }
    else {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 | 0x80;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 0x40) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 | 0x400;
        return;
      }
    }
  }
  return;
}



//////// lam_cl_reset @ 120d86  size 26
// callers: 12c7c0

/* [low/b14] [low/fuel] reset lambda closed-loop status: clear FD14 condition bits and timers
   E042/E043 */

void lam_cl_reset(void)

{
  ushort uVar1;
  
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfff7;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xffef;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfdff;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xffdf;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfbff;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xffbf;
  lam_cl_hold_timer_a = 0;
  lam_cl_hold_timer_b = 0;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xff7f;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfeff;
  return;
}



//////// lam_cl_status_8ms @ 120da0  size 290
// callers: 138802

/* [med/b14] [med/fuel] task7 (8 ms) lambda closed-loop condition evaluator: derives FD14
   enable/status bits from FD1A/FD1E/FD3A, hold timers E042/E043 and lam_factor_mean vs cal
   0x2528/0x252a */

void lam_cl_status_8ms(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar1 = DAT_00fd1a;
  if ((uVar1 & 0x800) == 0) {
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 0x200) != 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 & 0xfdff;
      bVar2 = lam_cl_hold_timer_b;
      if (bVar2 <= lam_cl_hold_reload_a1) {
        lam_cl_hold_timer_b = lam_cl_hold_reload_a1;
      }
    }
  }
  else {
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 0x200) == 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 | 0x200;
      bVar2 = lam_cl_hold_timer_a;
      if (bVar2 <= lam_cl_hold_reload_b1) {
        lam_cl_hold_timer_a = lam_cl_hold_reload_b1;
      }
    }
  }
  uVar1 = flags_fd1e;
  if ((uVar1 & 0x200) == 0) {
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 0x400) != 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 & 0xfbff;
      bVar2 = lam_cl_hold_timer_b;
      if (bVar2 <= lam_cl_hold_reload_a0) {
        lam_cl_hold_timer_b = lam_cl_hold_reload_a0;
      }
    }
  }
  else {
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 | 0x400;
      bVar2 = lam_cl_hold_timer_a;
      if (bVar2 <= lam_cl_hold_reload_b0) {
        lam_cl_hold_timer_a = lam_cl_hold_reload_b0;
      }
    }
  }
  uVar1 = flags_fd1e;
  if (((uVar1 & 0x100) == 0) || (uVar1 = DAT_00fd3a, (uVar1 & 4) != 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar4 = PSW;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xffdf | ((uVar4 & 0x40) >> 6) << 5;
  uVar1 = DAT_00fd3a;
  if ((uVar1 & 8) == 0) {
    uVar1 = lam_factor_mean;
    uVar4 = lam_factor_mean;
    if ((lam_mean_valid_lo == uVar4 || lam_mean_valid_lo < uVar1) &&
       (uVar1 = lam_factor_mean, uVar1 <= lam_mean_valid_hi)) {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
      goto LAB_120e4a;
    }
  }
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
LAB_120e4a:
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  uVar4 = DAT_00fd1a;
  if (((uVar4 & 0x200) == 0) || (uVar1 == 0)) {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  else {
    uVar4 = PSW;
    PSW = uVar4 | 0x40;
  }
  uVar5 = PSW;
  uVar4 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar4 & 0xfff7 | ((uVar5 & 0x40) >> 6) << 3;
  uVar4 = immo_notauth_lamp_flag;
  if ((uVar4 & 0x2000) == 0) {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 & 0xffef;
  }
  else {
    uVar4 = DAT_00fd1a;
    if (((uVar4 & 0x100) == 0) || (uVar1 == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar4 = PSW;
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 & 0xffef | ((uVar4 & 0x40) >> 6) << 4;
  }
  uVar1 = immo_notauth_lamp_flag;
  if (((((uVar1 & 0x1000) == 0) || (uVar1 = DAT_00fd1a, (uVar1 & 0x400) != 0)) ||
      (cVar3 = lam_cl_hold_timer_a, cVar3 != '\0')) ||
     ((cVar3 = lam_cl_hold_timer_b, cVar3 != '\0' || (uVar1 = DAT_00fd3a, (uVar1 & 0x10) != 0)))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar4 = PSW;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xffbf | uVar4 & 0x40;
  uVar1 = DAT_00fd1a;
  if ((uVar1 & 0x800) == 0) {
    cVar3 = lam_cl_hold_timer_b;
    if (cVar3 == '\0') {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 & 0xff7f;
    }
  }
  else {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 | 0x80;
  }
  uVar1 = flags_fd1e;
  if ((uVar1 & 0x200) == 0) {
    cVar3 = lam_cl_hold_timer_b;
    if (cVar3 == '\0') {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 & 0xfeff;
    }
  }
  else {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 | 0x100;
  }
  return;
}



//////// lam_adapt_init_nop @ 120ec2  size 2
// callers: 12c90c

/* [low/b14] [low/fuel] empty stub in module-init list (adaptation init done only on reset) */

void lam_adapt_init_nop(void)

{
  return;
}



//////// lam_adapt_reset @ 120ec4  size 12
// callers: 12c7c0

/* [med/b14] [med/fuel] reset list1 wrapper: lam_adapt_init(); E04B=0; clear FD14.14 */

void lam_adapt_reset(void)

{
  ushort uVar1;
  
  lam_adapt_init();
  lam_adapt_enable_dly = 0;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xbfff;
  return;
}



//////// lam_adapt_reset2 @ 120ed0  size 6
// callers: 12c9d6

/* [med/b14] [med/fuel] reset list2 wrapper: calls lam_adapt_init() */

void lam_adapt_reset2(void)

{
  lam_adapt_init();
  return;
}



//////// lam_adapt_nv_restore @ 120ed6  size 1006
// callers: 138174

/* [med/b14] [med/fuel] lambda adaptive NVM init/validate dispatcher (mode 0=clear-to-neutral,1=load
   cal defaults,3=validate band cells vs FDA4/FDA6,4=validate trims vs FDA4/FDA8) */

void lam_adapt_nv_restore(short param_1)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  bool bVar6;
  ushort unaff_r9;
  
  bVar6 = false;
  if (param_1 == 0) {
    uVar5 = 0;
    do {
      nv_write_u8_cs(uVar5 + 0xe7e7,0x80);
      nv_write_u8_cs(uVar5 + 0xe7ec,0x80);
      nv_write_u8_cs(uVar5 + 0xe7e2,0);
      uVar5 = uVar5 + 1;
    } while (uVar5 < 5);
    nv_write_u16_cs(0xe7c0,0);
    nv_write_u8_cs(0xe7e0,0x80);
    nv_write_u8_cs(0xe7e1,0x80);
  }
  else if (param_1 == 1) {
    uVar4 = PSW;
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    nv_write_u8_cs(0xe7e2,(uVar5 & 0x40) >> 6);
    uVar4 = PSW;
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    nv_write_u8_cs(0xe7e3,(uVar5 & 0x40) >> 6);
    uVar4 = PSW;
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    nv_write_u8_cs(0xe7e4,(uVar5 & 0x40) >> 6);
    uVar4 = PSW;
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    nv_write_u8_cs(0xe7e5,(uVar5 & 0x40) >> 6);
    uVar4 = PSW;
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    bVar6 = false;
    nv_write_u8_cs(0xe7e6,(uVar5 & 0x40) >> 6);
    uVar5 = 0;
    do {
      nv_write_u8_cs(uVar5 + 0xe7e7,*(undefined1 *)((uint3)uVar5 + 0x1082ca));
      DAT_00e29e = (char)uVar5;
      nv_write_u8_cs(uVar5 + 0xe7ec,*(undefined1 *)((uint3)uVar5 + 0x1082cf));
      DAT_00e29d = (char)uVar5;
      uVar5 = uVar5 + 1;
    } while (uVar5 < 5);
    nv_write_u16_cs(0xe7c0,lam_adapt_cycle_cnt_default);
    nv_write_u8_cs(0xe7e0,lam_adapt_add_default2);
    nv_write_u8_cs(0xe7e1,lam_adapt_mul_default2);
  }
  else if (param_1 == 3) {
    cVar1 = DAT_00e7e2;
    if (cVar1 == '\0') {
      uVar5 = 0;
    }
    else {
      uVar5 = unaff_r9 & 0xfffe | 2;
    }
    uVar2 = nvm_reset_req_word;
    if (((uVar2 & 1) != 0) && (uVar2 = nvm_reset_req_snapshot, (uVar2 & 1) == 0)) {
      uVar4 = PSW;
      uVar5 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
      uVar5 = PSW;
      uVar5 = ((uVar5 & 0x40) >> 6) << 1;
    }
    nv_write_u8_cs(0xe7e2,(uVar5 & 2) >> 1);
    cVar1 = DAT_00e7e3;
    if (cVar1 == '\0') {
      uVar5 = 0;
    }
    else {
      uVar5 = uVar5 | 2;
    }
    uVar2 = nvm_reset_req_word;
    if (((uVar2 & 2) != 0) && (uVar2 = nvm_reset_req_snapshot, (uVar2 & 2) == 0)) {
      uVar4 = PSW;
      uVar5 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
      uVar5 = PSW;
      uVar5 = ((uVar5 & 0x40) >> 6) << 1;
    }
    nv_write_u8_cs(0xe7e3,(uVar5 & 2) >> 1);
    cVar1 = DAT_00e7e4;
    if (cVar1 == '\0') {
      uVar5 = 0;
    }
    else {
      uVar5 = uVar5 | 2;
    }
    uVar2 = nvm_reset_req_word;
    if (((uVar2 & 4) != 0) && (uVar2 = nvm_reset_req_snapshot, (uVar2 & 4) == 0)) {
      uVar4 = PSW;
      uVar5 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
      uVar5 = PSW;
      uVar5 = ((uVar5 & 0x40) >> 6) << 1;
    }
    nv_write_u8_cs(0xe7e4,(uVar5 & 2) >> 1);
    cVar1 = DAT_00e7e5;
    if (cVar1 == '\0') {
      uVar5 = 0;
    }
    else {
      uVar5 = uVar5 | 2;
    }
    uVar2 = nvm_reset_req_word;
    if (((uVar2 & 8) != 0) && (uVar2 = nvm_reset_req_snapshot, (uVar2 & 8) == 0)) {
      uVar4 = PSW;
      uVar5 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
      uVar5 = PSW;
      uVar5 = ((uVar5 & 0x40) >> 6) << 1;
    }
    nv_write_u8_cs(0xe7e5,(uVar5 & 2) >> 1);
    cVar1 = DAT_00e7e6;
    if (cVar1 == '\0') {
      uVar5 = 0;
    }
    else {
      uVar5 = uVar5 | 2;
    }
    uVar2 = nvm_reset_req_word;
    if (((uVar2 & 0x10) != 0) && (uVar2 = nvm_reset_req_snapshot, (uVar2 & 0x10) == 0)) {
      uVar4 = PSW;
      uVar5 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
      uVar5 = PSW;
      uVar5 = ((uVar5 & 0x40) >> 6) << 1;
    }
    nv_write_u8_cs(0xe7e6,(uVar5 & 2) >> 1);
    uVar3 = lam_adapt_band_lo;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x400) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x400) == 0)) {
      uVar3 = lam_adapt_band_lo_default;
    }
    nv_write_u8_cs(0xe7ec,uVar3);
    uVar3 = DAT_00e7ed;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x800) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x800) == 0)) {
      uVar3 = DAT_1082d0;
    }
    nv_write_u8_cs(0xe7ed,uVar3);
    uVar3 = DAT_00e7ee;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x1000) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x1000) == 0)) {
      uVar3 = DAT_1082d1;
    }
    nv_write_u8_cs(0xe7ee,uVar3);
    uVar3 = DAT_00e7ef;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x2000) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x2000) == 0)) {
      uVar3 = DAT_1082d2;
    }
    nv_write_u8_cs(0xe7ef,uVar3);
    uVar3 = DAT_00e7f0;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x4000) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x4000) == 0)) {
      uVar3 = DAT_1082d3;
    }
    nv_write_u8_cs(0xe7f0,uVar3);
    uVar3 = lam_adapt_band_hi;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x20) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x20) == 0)) {
      uVar3 = lam_adapt_band_hi_default;
    }
    nv_write_u8_cs(0xe7e7,uVar3);
    uVar3 = DAT_00e7e8;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x40) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x40) == 0)) {
      uVar3 = DAT_1082cb;
    }
    nv_write_u8_cs(0xe7e8,uVar3);
    uVar3 = DAT_00e7e9;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x80) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x80) == 0)) {
      uVar3 = DAT_1082cc;
    }
    nv_write_u8_cs(0xe7e9,uVar3);
    uVar3 = DAT_00e7ea;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x100) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x100) == 0)) {
      uVar3 = DAT_1082cd;
    }
    nv_write_u8_cs(0xe7ea,uVar3);
    uVar3 = DAT_00e7eb;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x200) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x200) == 0)) {
      uVar3 = DAT_1082ce;
    }
    nv_write_u8_cs(0xe7eb,uVar3);
    bVar6 = true;
  }
  else if (param_1 == 4) {
    uVar3 = lam_adapt_add_nv;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x100) != 0) && (uVar5 = DAT_00fda8, (uVar5 & 0x100) == 0)) {
      uVar3 = lam_adapt_add_default2;
    }
    nv_write_u8_cs(0xe7e0,uVar3);
    uVar3 = lam_adapt_mul_nv;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x200) != 0) && (uVar5 = DAT_00fda8, (uVar5 & 0x200) == 0)) {
      uVar3 = lam_adapt_mul_default2;
    }
    nv_write_u8_cs(0xe7e1,uVar3);
    uVar4 = nvm_sensor_adapt_block;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x400) != 0) && (uVar5 = DAT_00fda8, (uVar5 & 0x400) == 0)) {
      uVar4 = lam_adapt_cycle_cnt_default;
    }
    nv_write_u16_cs(0xe7c0,uVar4);
    bVar6 = true;
  }
  if ((param_1 == 0) || (param_1 == 1)) {
    lam_adapt_init();
  }
  else {
    lam_adapt_cells_ready();
    if (bVar6) {
      lam_adapt_calc_band_center();
    }
  }
  return;
}



//////// lam_adapt @ 1212c4  size 844
// callers: 138802

/* [med/b14] [med/fuel] lambda adaptation state machine E2D4; gates learning and selects E07E/E07F
   (reused) */

void lam_adapt(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  undefined2 uVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  undefined1 uVar9;
  short sVar10;
  ushort uVar11;
  ushort local_10;
  
  uVar5 = load_pred_filt_fast;
  bVar7 = (byte)((ushort)uVar5 >> 8);
  uVar11 = DAT_00fd2c;
  if ((((uVar11 & 0x10) == 0) || (bVar8 = sens_coolant, bVar8 <= lam_adapt_coolant_min2)) ||
     (uVar11 = immo_status_word, (uVar11 & 0x80) == 0)) {
    lam_adapt_enable_dly = lam_adapt_enable_dly_reload;
    uVar11 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar11 & 0xbfff;
  }
  else {
    cVar4 = lam_adapt_enable_dly;
    if (cVar4 == '\0') {
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 | 0x4000;
    }
    else {
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 & 0xbfff;
    }
  }
  uVar11 = immo_status_word;
  if (((((uVar11 & 0x80) == 0) || (uVar11 = DAT_00fd2e, (uVar11 & 0x400) != 0)) ||
      ((bVar8 = sens_coolant, bVar8 < lam_adapt_coolant_min ||
       ((uVar11 = DAT_00fd92, (uVar11 & 0x8000) != 0 || (uVar11 = DAT_00fd90, (uVar11 & 0x800) != 0)
        ))))) || (uVar11 = immo_notauth_lamp_flag, (uVar11 & 0x4000) != 0)) {
    uVar11 = PSW;
    PSW = uVar11 | 0x40;
  }
  else {
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf;
  }
  uVar11 = PSW;
  uVar11 = (uVar11 & 0x40) >> 6 ^ 1;
  bVar8 = eng_speed_rpm32;
  if (((bVar8 < lam_adapt_rpm32_max) && (lam_adapt_band_start < bVar7)) &&
     (bVar7 < lam_adapt_band_hi_limit)) {
    uVar9 = load_map_pred;
    bVar8 = lib_absdiff_u8(uVar9,bVar7);
    if ((bVar8 < lam_adapt_load_stab) && (sVar10 = lam_noswitch_accum, sVar10 == 0)) {
      uVar2 = PSW;
      PSW = uVar2 | 0x40;
      goto LAB_12136e;
    }
  }
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf;
LAB_12136e:
  uVar2 = PSW;
  uVar2 = (uVar2 & 0x40) >> 6;
  uVar3 = Ram00fddc;
  if (((uVar3 & 0x8000) == 0) || ((ign_altmode_enable & 4) != 0)) {
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf;
  }
  else {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
  }
  uVar3 = PSW;
  uVar3 = (uVar3 & 0x40) >> 6;
  sVar10 = lam_adapt_state_2;
  if (sVar10 == 0) {
    if ((uVar11 != 0) && (uVar3 == 0)) {
      lam_adapt_settle_cnt = lam_adapt_settle_reload;
      lam_adapt_state_2 = 1;
    }
  }
  else if (sVar10 == 1) {
    if ((uVar11 == 0) || (uVar3 != 0)) {
      lam_adapt_state_2 = 0;
    }
    else if (uVar2 != 0) {
      lam_adapt_settle_cnt = lam_adapt_settle_reload;
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 | 0x1000;
      lam_adapt_state_2 = 2;
    }
  }
  else if (sVar10 == 2) {
    if ((uVar11 == 0) || (uVar3 != 0)) {
      lam_adapt_state_2 = 0;
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 & 0xefff;
    }
    else if ((uVar11 == 0) || (uVar2 != 0)) {
      uVar1 = immo_notauth_lamp_flag;
      if (((((uVar1 & 0x40) != 0) && (uVar11 != 0)) && (uVar2 != 0)) &&
         (cVar4 = lam_adapt_settle_cnt, cVar4 == '\0')) {
        lam_adapt_state_2 = 3;
        uVar11 = immo_notauth_lamp_flag;
        immo_notauth_lamp_flag = uVar11 | 0x800;
        uVar11 = nvm_sensor_adapt_block;
        if (uVar11 >> 8 < (ushort)lam_adapt_cycle_max) {
          sVar10 = nvm_sensor_adapt_block;
          nv_write_u16_cs(0xe7c0,sVar10 + 1);
        }
        else {
          nv_write_u16_cs(0xe7c0,0);
        }
        sVar10 = nvm_sensor_adapt_block;
        if (sVar10 == 0) {
          uVar11 = 0;
          do {
            sVar10 = (short)((ushort)*(byte *)((uint3)(uVar11 + 0xe7e7 & 0x3fff) + 0x108000) -
                            (ushort)*(byte *)((uint3)(uVar11 + 0xe7ec & 0x3fff) + 0x108000)) >> 1;
            uVar2 = (ushort)*(byte *)((uint3)uVar11 + 0x1082b6);
            if ((short)uVar2 < sVar10) {
              if ((short)(lam_adapt_cycle_step + uVar2) < sVar10) {
                nv_write_u8_cs(uVar11 + 0xe7e7,(&lam_adapt_band_hi)[uVar11] - lam_adapt_cycle_step);
                nv_write_u8_cs(uVar11 + 0xe7ec,(&lam_adapt_band_lo)[uVar11] + lam_adapt_cycle_step);
              }
              else {
                uVar1 = (ushort)(byte)(&lam_adapt_band_hi)[uVar11] +
                        (ushort)(byte)(&lam_adapt_band_lo)[uVar11] >> 1;
                uVar9 = lib_add_u8_sat(uVar1,uVar2);
                nv_write_u8_cs(uVar11 + 0xe7e7,uVar9);
                uVar9 = lib_sub_u8_floor0(uVar1,uVar2);
                nv_write_u8_cs(uVar11 + 0xe7ec,uVar9);
              }
            }
            uVar11 = uVar11 + 1;
          } while (uVar11 < 5);
        }
        bVar8 = os_qb_wr;
        (&os_qb_buf)[bVar8] = 4;
        cVar4 = os_qb_wr;
        bVar8 = cVar4 + 1U & 7;
        os_qb_wr = bVar8;
        bVar6 = os_qb_rd;
        if (bVar8 == bVar6) {
          uVar11 = os_flags;
          os_flags = uVar11 | 0x400;
          cVar4 = os_qb_rd;
          os_qb_rd = cVar4 + 1U & 7;
        }
      }
    }
    else {
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 & 0xefff;
      lam_adapt_state_2 = 1;
    }
  }
  else if (sVar10 != 3) {
    lam_adapt_init();
  }
  sVar10 = lam_adapt_state_2;
  if (sVar10 == 0) {
    if (uVar3 != 0) {
      nv_write_u8_cs(0xe7e0,lam_adapt_add_default);
      nv_write_u8_cs(0xe7e1,lam_adapt_mul_default);
      lam_adapt_add_fast = lam_adapt_add_default;
      lam_adapt_mul_fast = lam_adapt_mul_default;
    }
  }
  else if (sVar10 == 2) {
    uVar11 = immo_notauth_lamp_flag;
    if ((uVar11 & 0x40) == 0) {
      lam_adapt_settle_cnt = lam_adapt_settle_reload;
    }
    else {
      local_10 = 0;
      for (sVar10 = (ushort)lam_adapt_band_start + (ushort)lam_adapt_band_start_ofs;
          sVar10 < (short)(ushort)bVar7; sVar10 = sVar10 + (ushort)lam_adapt_band_width) {
        local_10 = local_10 + 1;
      }
      if (4 < local_10) {
        local_10 = 4;
      }
      bVar7 = lam_adapt_band_idx;
      if (local_10 == bVar7) {
        uVar11 = DAT_00fd30;
        if (((uVar11 & 0x8000) != 0) && (cVar4 = lam_adapt_settle_cnt, cVar4 != '\0')) {
          lam_adapt_settle_cnt = cVar4 + -1;
        }
      }
      else {
        lam_adapt_band_idx = (undefined1)local_10;
        lam_adapt_settle_cnt = lam_adapt_settle_reload;
      }
    }
  }
  uVar11 = fuel_cut_flags;
  if ((uVar11 & 0x200) == 0) {
    uVar9 = lam_adapt_add_fast;
    lam_adapt_add = uVar9;
    uVar9 = lam_adapt_mul_fast;
    lam_adapt_mul = uVar9;
  }
  else {
    uVar9 = lam_adapt_add_nv;
    lam_adapt_add = uVar9;
    uVar9 = lam_adapt_mul_nv;
    lam_adapt_mul = uVar9;
  }
  return;
}



//////// lam_adapt_learn @ 121610  size 820
// callers: 

/* [med/b14] [med/fuel] background job 4: per-band learning of E7E7/E7EC cells and LS fit to
   E080/E081 and stored E7E0/E7E1 (reused) */

void lam_adapt_learn(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined1 uVar6;
  short sVar7;
  ushort uVar8;
  ushort uVar9;
  byte bVar10;
  short local_16;
  ushort local_14;
  short local_12;
  short local_10;
  short local_e;
  short local_c;
  
  bVar10 = lam_adapt_add_fast;
  bVar4 = lam_adapt_band_idx;
  local_16 = lib_mul_s16_u16_hi((ushort)bVar10 * 2 + -0x100,
                                (ushort)*(byte *)((uint3)bVar4 + 0x1082aa) << 8);
  uVar5 = lam_factor_mean;
  bVar10 = lam_adapt_mul_fast;
  sVar7 = lib_mul_u16_hi(uVar5,bVar10 + 0x100);
  bVar10 = lam_adapt_mul_fast;
  sVar7 = lib_mul_s16_u16_hi(sVar7 + (ushort)bVar10 + -0x80,0xab00);
  local_16 = local_16 + sVar7;
  if (local_16 < 0) {
    local_16 = 0;
  }
  if (0xff < local_16) {
    local_16 = 0xff;
  }
  bVar10 = lam_adapt_band_idx;
  nv_write_u8_cs(bVar10 + 0xe7e2,1);
  bVar10 = lam_adapt_add_fast;
  if ((((lam_adapt_add_gate_lo < bVar10) && (bVar10 < lam_adapt_add_gate_hi)) &&
      (bVar10 = lam_adapt_mul_fast, lam_adapt_mul_gate_lo < bVar10)) &&
     (bVar10 < lam_adapt_mul_gate_hi)) {
    bVar10 = lam_adapt_band_idx;
    uVar9 = (ushort)*(byte *)((uint3)(bVar10 + 0xe7ec & 0x3fff) + 0x108000);
    bVar10 = lam_adapt_band_idx;
    uVar8 = (ushort)*(byte *)((uint3)(bVar10 + 0xe7e7 & 0x3fff) + 0x108000);
    bVar4 = lam_adapt_band_idx;
    sVar7 = (ushort)*(byte *)((uint3)(bVar10 + 0xe7e7 & 0x3fff) + 0x108000) -
            (ushort)(byte)(&lam_adapt_band_lo)[bVar4];
    bVar10 = lam_adapt_band_idx;
    sVar1 = (ushort)*(byte *)((uint3)bVar10 + 0x1082b1) * 2;
    if ((short)(ushort)lam_adapt_learn_deadband < (short)(local_16 - uVar8)) {
      uVar8 = uVar8 + 1;
      if (sVar1 < sVar7) {
        uVar9 = uVar8 + (ushort)*(byte *)((uint3)bVar10 + 0x1082b1) * -2;
      }
    }
    else if (((short)(ushort)lam_adapt_learn_deadband < (short)(uVar9 - local_16)) &&
            (uVar9 = uVar9 - 1, sVar1 < sVar7)) {
      uVar8 = uVar9 + sVar1;
    }
    bVar10 = lam_adapt_band_idx;
    nv_write_u8_cs(bVar10 + 0xe7ec,uVar9 & 0xff);
    bVar10 = lam_adapt_band_idx;
    nv_write_u8_cs(bVar10 + 0xe7e7,uVar8 & 0xff);
  }
  bVar4 = lam_adapt_band_idx;
  bVar10 = *(byte *)((uint3)(bVar4 + 0xe083 & 0x3fff) + 0x108000);
  if ((short)(ushort)lam_adapt_learn_deadband < (short)(local_16 - (ushort)bVar10)) {
    bVar10 = bVar10 + 1;
  }
  else if ((short)(ushort)lam_adapt_learn_deadband < (short)((ushort)bVar10 - local_16)) {
    bVar10 = bVar10 - 1;
  }
  *(byte *)((uint3)(bVar4 + 0xe083 & 0x3fff) + 0x108000) = bVar10;
  lam_adapt_cells_ready();
  uVar8 = immo_notauth_lamp_flag;
  if ((uVar8 & 0x2000) != 0) {
    local_e = 0;
    local_12 = 0;
    local_10 = 0;
    local_c = 0;
    local_14 = 0;
    do {
      uVar8 = *(ushort *)((uint3)(local_14 << 1) + 0x10a52c);
      uVar9 = *(ushort *)((uint3)(local_14 << 1) + 0x10a536);
      uVar3 = (ushort)(byte)(&lam_adapt_band_hi)[local_14] +
              (ushort)(byte)(&lam_adapt_band_lo)[local_14] >> 1;
      if ((uVar8 & 0xff00) == 0) {
        uVar8 = uVar8 & 0xff;
      }
      else {
        uVar8 = -(uVar8 & 0xff);
      }
      if ((uVar9 & 0xff00) == 0) {
        uVar9 = uVar9 & 0xff;
      }
      else {
        uVar9 = -(uVar9 & 0xff);
      }
      local_e = local_e + ((short)(uVar8 * (byte)(&lam_adapt_band_center)[local_14]) >> 3);
      local_c = local_c + ((short)(uVar8 * uVar3) >> 3);
      local_12 = local_12 + ((short)(uVar9 * (byte)(&lam_adapt_band_center)[local_14]) >> 3);
      local_10 = local_10 + ((short)(uVar9 * uVar3) >> 3);
      local_14 = local_14 + 1;
    } while (local_14 < 5);
    sVar7 = (local_12 >> 2) + 0x80;
    sVar1 = (local_10 >> 2) + 0x80;
    bVar10 = lam_adapt_add_fast;
    sVar2 = (ushort)bVar10 - sVar7;
    if (((short)(ushort)lam_adapt_add_change_thr < sVar2) ||
       (sVar2 < (short)-(ushort)lam_adapt_add_change_thr)) {
      uVar6 = lib_clamp_s16(sVar7,lam_adapt_add_fast_lo,lam_adapt_add_fast_hi);
      lam_adapt_add_fast = uVar6;
    }
    bVar10 = lam_adapt_add_nv;
    sVar7 = (ushort)bVar10 - sVar1;
    if (((short)(ushort)lam_adapt_add_change_thr < sVar7) ||
       (sVar7 < (short)-(ushort)lam_adapt_add_change_thr)) {
      uVar6 = lib_clamp_s16(sVar1,lam_adapt_add_lo,lam_adapt_add_hi);
      nv_write_u8_cs(0xe7e0,uVar6,uVar6);
    }
    bVar10 = lam_adapt_mul_fast;
    sVar7 = (ushort)bVar10 - (local_e >> 4);
    if (((short)(ushort)lam_adapt_mul_change_thr < sVar7) ||
       (sVar7 < (short)-(ushort)lam_adapt_mul_change_thr)) {
      uVar6 = lib_clamp_s16(local_e >> 4,lam_adapt_mul_fast_lo,lam_adapt_mul_fast_hi);
      lam_adapt_mul_fast = uVar6;
    }
    bVar10 = lam_adapt_mul_nv;
    sVar7 = (ushort)bVar10 - (local_c >> 4);
    if (((short)(ushort)lam_adapt_mul_change_thr < sVar7) ||
       (sVar7 < (short)-(ushort)lam_adapt_mul_change_thr)) {
      uVar6 = lib_clamp_s16(local_c >> 4,lam_adapt_mul_lo,lam_adapt_mul_hi);
      nv_write_u8_cs(0xe7e1,uVar6,uVar6);
    }
  }
  lam_adapt_state_2 = 1;
  uVar8 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar8 & 0xf7ff;
  return;
}



//////// lam_adapt_init @ 121944  size 54
// callers: 120ed0 1212c4 120ec4 120ed6

/* [med/b14] [med/fuel] load adaptives from NVM mirror into working copies; recompute band
   centers/readiness (reused) */

void lam_adapt_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  lam_adapt_band_idx = 0xff;
  uVar1 = lam_adapt_add_nv;
  lam_adapt_add = uVar1;
  uVar1 = lam_adapt_add_nv;
  lam_adapt_add_fast = uVar1;
  uVar1 = lam_adapt_mul_nv;
  lam_adapt_mul = uVar1;
  uVar1 = lam_adapt_mul_nv;
  lam_adapt_mul_fast = uVar1;
  lam_adapt_calc_band_center();
  lam_adapt_cells_ready();
  lam_adapt_state_2 = 0;
  uVar2 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar2 & 0xf7ff;
  uVar2 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar2 & 0xefff;
  return;
}



//////// lam_adapt_cells_ready @ 12197a  size 40
// callers: 121944 120ed6 121610

/* [med/b14] [med/fuel] FD14.13 = (sum of per-band learned counters E7E2..E7E6 >= 4): enough cells
   to run the LS fit */

void lam_adapt_cells_ready(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  
  bVar1 = DAT_00e7e2;
  bVar2 = DAT_00e7e3;
  bVar3 = DAT_00e7e4;
  bVar4 = DAT_00e7e5;
  bVar5 = DAT_00e7e6;
  if ((ushort)bVar1 + (ushort)bVar2 + (ushort)bVar3 + (ushort)bVar4 + (ushort)bVar5 < 4) {
    uVar6 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar6 & 0xdfff;
    return;
  }
  uVar6 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar6 | 0x2000;
  return;
}



//////// lam_adapt_calc_band_center @ 1219a2  size 30
// callers: 121944 120ed6

/* [med/b14] [med/fuel] E083[0..4] = (lam_adapt_band_hi[i] + lam_adapt_band_lo[i]) / 2: per-band
   learned center */

void lam_adapt_calc_band_center(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    (&lam_adapt_band_center)[uVar1] =
         (char)((ushort)(byte)(&lam_adapt_band_hi)[uVar1] +
                (ushort)(byte)(&lam_adapt_band_lo)[uVar1] >> 1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 5);
  return;
}



//////// immo_state_machine @ 1219c0  size 208
// callers: 1389e6

/* [high/b15] periodic immo comm/compare state machine (state e34c, flags fd0e) */

ushort immo_state_machine(void)

{
  char cVar1;
  short sVar2;
  short sVar3;
  undefined2 in_r4;
  ushort uVar4;
  
  uVar4 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20;
  if ((immo_option_byte & 0x20) == 0) {
    cVar1 = immo_timeout;
    if (cVar1 != '\0') {
      immo_timeout = cVar1 + -1;
    }
    sVar2 = immo_comm_state;
    if (sVar2 == 1) {
      uVar4 = immo_flags;
      if ((uVar4 & 0x800) == 0) {
        immo_compare_dispatch();
      }
    }
    else {
      sVar2 = immo_comm_state;
      if (sVar2 == 2) {
        uVar4 = immo_flags;
        if ((uVar4 & 0x100) == 0) {
          immo_compare_dispatch();
        }
        else {
          uVar4 = immo_flags;
          if ((uVar4 & 0x2000) != 0) {
            uVar4 = immo_flags;
            immo_flags = uVar4 & 0xdfff;
            immo_ref_runtime = immo_ref_const;
            uVar4 = immo_flags;
            immo_flags = uVar4 & 0xefff;
            uVar4 = immo_flags;
            immo_flags = uVar4 & 0xfbff;
            immo_frame_restart();
          }
          uVar4 = engine_authorize_flags;
          if ((uVar4 & 1) == 0) {
            uVar4 = immo_flags;
            if ((uVar4 & 0x200) == 0) {
              uVar4 = immo_flags;
              if (((((uVar4 & 4) == 0) || (uVar4 = immo_flags, (uVar4 & 2) != 0)) ||
                  (sVar2 = immo_rx_code, sVar2 != immo_sentinel_virgin)) &&
                 (cVar1 = immo_ref_runtime, cVar1 != '\0')) {
                uVar4 = immo_flags;
                if (((uVar4 & 4) == 0) ||
                   ((sVar2 = immo_rx_code, sVar2 != immo_sentinel_reject &&
                    ((uVar4 = immo_flags, (uVar4 & 2) != 0 ||
                     (sVar3 = immo_code_stored, sVar2 != sVar3)))))) {
                  uVar4 = immo_flags;
                  immo_flags = uVar4 | 0x1000;
                }
                else {
                  uVar4 = immo_flags;
                  immo_flags = uVar4 & 0xefff;
                }
                immo_frame_restart();
              }
              else {
                uVar4 = engine_authorize_flags;
                engine_authorize_flags = uVar4 | 1;
                immo_authorize_coded_a0 = 2;
                immo_authorize_coded_a1 = 3;
                uVar4 = immo_status_word;
                immo_status_word = uVar4 | 0x400;
                uVar4 = immo_flags;
                immo_flags = uVar4 | 0x1000;
              }
            }
          }
          else {
            uVar4 = immo_flags;
            immo_flags = uVar4 | 0x1000;
          }
          uVar4 = immo_flags;
          if ((uVar4 & 0x1000) == 0) {
            uVar4 = flags_fd16;
            if ((uVar4 & 2) == 0) {
              uVar4 = flags_fd16;
              flags_fd16 = uVar4 | 2;
              diag_event_counter_bump(2);
            }
          }
          else {
            uVar4 = flags_fd16;
            if ((uVar4 & 2) != 0) {
              uVar4 = flags_fd16;
              flags_fd16 = uVar4 & 0xfffd;
              diag_event_counter_bump(3);
            }
          }
        }
      }
    }
    uVar4 = immo_propagate_runflag();
  }
  return uVar4;
}



//////// immo_plausibility_task @ 121a90  size 268
// callers: 138a64

/* [med/b15] 1 s immo plausibility/fault-penalty task (e796 penalty, telltale fd70/fdf8) */

ushort immo_plausibility_task(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  undefined2 in_r4;
  
  if ((immo_option_byte & 0x20) != 0) {
    return CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20;
  }
  uVar5 = immo_flags;
  if ((uVar5 & 0x400) == 0) goto LAB_121b8a;
  sVar1 = immo_code_stored;
  sVar4 = immo_code_stored_inv;
  if (sVar1 + sVar4 != -1) {
    uVar5 = diag_lamp_status;
    diag_lamp_status = uVar5 | 0x10;
    uVar5 = immo_status2_flags;
    immo_status2_flags = uVar5 | 1;
  }
  uVar5 = immo_flags;
  if ((uVar5 & 0x200) == 0) {
    uVar5 = immo_line_flags;
    if ((uVar5 & 0x40) == 0) {
      uVar5 = immo_line_flags;
      immo_line_flags = uVar5 | 0x40;
    }
    else {
      uVar5 = immo_line_flags;
      if ((uVar5 & 0x80) == 0) {
        uVar5 = immo_line_flags;
        immo_line_flags = uVar5 | 0x80;
      }
      else {
        sVar1 = immo_code_stored;
        if ((sVar1 == 0) && (uVar5 = immo_status2_flags, (uVar5 & 2) == 0)) {
          uVar5 = immo_flags;
          if (((uVar5 & 0x20) == 0) && (uVar5 = immo_flags, (uVar5 & 4) == 0)) {
            uVar7 = immo_fault_penalty;
            uVar7 = lib_add_u8_sat(uVar7,immo_penalty_inc_a);
            immo_fault_penalty = uVar7;
          }
        }
        else {
          uVar5 = immo_flags;
          if (((uVar5 & 0x20) == 0) && (uVar5 = immo_flags, (uVar5 & 4) != 0)) {
            uVar5 = diag_lamp_status;
            if ((uVar5 & 0x10) == 0) {
              uVar5 = immo_flags;
              if ((uVar5 & 2) == 0) {
                sVar1 = immo_rx_code;
                sVar4 = immo_code_stored;
                if (sVar1 == sVar4) {
                  uVar7 = immo_fault_penalty;
                  uVar7 = lib_sub_u8_floor0(uVar7,immo_penalty_dec);
                  immo_fault_penalty = uVar7;
                  goto LAB_121b4e;
                }
              }
              uVar5 = immo_flags;
              if (((uVar5 & 2) != 0) || (sVar1 = immo_rx_code, sVar1 != immo_sentinel_reject)) {
                uVar7 = immo_fault_penalty;
                uVar7 = lib_add_u8_sat(uVar7,immo_penalty_inc_b);
                immo_fault_penalty = uVar7;
              }
            }
          }
          else {
            uVar7 = immo_fault_penalty;
            uVar7 = lib_add_u8_sat(uVar7,immo_penalty_inc_a);
            immo_fault_penalty = uVar7;
          }
        }
LAB_121b4e:
        cVar2 = immo_fault_penalty;
        if (cVar2 == -1) {
          immo_fault_flag_set(1);
          uVar5 = immo_status2_flags;
          immo_status2_flags = uVar5 | 2;
        }
        else {
          bVar3 = immo_fault_penalty;
          if (bVar3 < 0x80) {
            immo_fault_flag_set(0);
            uVar5 = immo_status2_flags;
            immo_status2_flags = uVar5 & 0xfffd;
          }
        }
      }
      immo_frame_restart();
    }
  }
  uVar5 = diag_lamp_status;
  if (((uVar5 & 0x10) == 0) && (uVar5 = immo_status2_flags, (uVar5 & 2) == 0)) {
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xfffe;
  }
  else {
    uVar5 = immo_flags;
    immo_flags = uVar5 | 1;
  }
  immo_propagate_runflag();
LAB_121b8a:
  uVar5 = immo_code_stored;
  if ((uVar5 == 0) || (uVar6 = diag_lamp_status, (uVar6 & 0x10) != 0)) {
    uVar6 = immo_status_word;
    immo_status_word = uVar6 & 0xf7ff;
    return uVar5;
  }
  uVar6 = immo_status_word;
  immo_status_word = uVar6 | 0x800;
  return uVar5;
}



//////// immo_is_passed @ 121b9c  size 8
// callers: 12cb7e 128658 1296fc 129f7e 13af90

/* [high/b15] getter: returns immo_flags(fd0e) bit4 (immo passed) */

ushort immo_is_passed(void)

{
  ushort uVar1;
  ushort in_r4;
  
  uVar1 = immo_flags;
  return in_r4 & 0xff00 | (uVar1 & 0x10) >> 4;
}



//////// immo_frame_decode @ 121ba4  size 568
// callers: 138732

/* [high/b15] decode immo bit frame from f89c; detect 0x1ff sync; assemble rx code into e5d4 */

ushort immo_frame_decode(void)

{
  ushort uVar1;
  undefined2 uVar2;
  byte bVar3;
  char cVar4;
  undefined2 in_r4;
  short sVar5;
  ushort uVar6;
  
  uVar6 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20;
  if ((immo_option_byte & 0x20) == 0) {
    uVar6 = immo_line_sample_reg;
    immo_shift_reg = uVar6;
    uVar1 = immo_flags;
    if ((uVar1 & 0x200) != 0) {
      uVar1 = os_task_overrun;
      if ((uVar1 & 0x400) == 0) {
        bVar3 = immo_bit_count;
        uVar1 = immo_shift_reg_save;
        immo_shift_reg_save =
             uVar1 & (-0x3fff << 2 - (ushort)bVar3 | 0xc001U >> 0x10 - (2 - (ushort)bVar3));
        bVar3 = immo_bit_count;
        uVar6 = uVar6 << 8 - (ushort)bVar3;
        immo_shift_reg = uVar6;
        uVar1 = immo_shift_reg_save;
        immo_shift_reg = uVar6 | uVar1;
        cVar4 = immo_bit_count;
        immo_bit_count = cVar4 + '\b';
        uVar6 = immo_line_flags;
        if ((uVar6 & 1) == 0) {
          do {
            while( true ) {
              uVar6 = immo_flags;
              if (((uVar6 & 0x200) == 0) || (cVar4 = immo_bit_count, cVar4 == '\0'))
              goto switchD_121c6a_default;
              cVar4 = immo_bit_timer;
              if (cVar4 == '\0') {
                uVar6 = immo_flags;
                immo_flags = uVar6 | 0x20;
                uVar6 = immo_flags;
                immo_flags = uVar6 & 0xfffb;
                uVar6 = immo_flags;
                immo_flags = uVar6 & 0xfdff;
                goto switchD_121c6a_default;
              }
              immo_bit_timer = cVar4 + -1;
              cVar4 = immo_bit_count;
              immo_bit_count = cVar4 + -1;
              uVar6 = immo_shift_reg;
              immo_shift_reg = uVar6 << 1 | uVar6 >> 0xf;
              uVar1 = PSW;
              if ((uVar1 & 2) != 0) break;
              uVar6 = immo_line_flags;
              immo_line_flags = uVar6 & 0xfffd;
            }
            uVar1 = immo_line_flags;
          } while ((uVar1 & 2) != 0);
          cVar4 = immo_bit_count;
          immo_bit_count = cVar4 + '\x01';
          immo_shift_reg = uVar6 & 0x7fff | (uVar6 >> 0xf) << 0xf;
          uVar6 = immo_line_flags;
          immo_line_flags = uVar6 | 1;
          immo_bit_timer = 0x65;
        }
switchD_121c6a_default:
        while ((uVar6 = immo_flags, (uVar6 & 0x200) != 0 && (bVar3 = immo_bit_count, 2 < bVar3))) {
          uVar2 = immo_bit_state;
          switch(uVar2) {
          case 0:
            uVar6 = immo_get_bit();
            sVar5 = immo_rx_code;
            uVar6 = sVar5 << 1 | uVar6;
            immo_rx_code = uVar6;
            if ((uVar6 & 0x1ff) == 0x1ff) {
              immo_bit_timer = 0xe;
              immo_bit_state = 1;
            }
            else {
              bVar3 = immo_bit_timer;
              if (bVar3 < 3) {
                immo_bit_timer = 0;
                immo_bit_state = 7;
              }
              else {
                immo_bit_timer = bVar3 - 3;
              }
            }
            break;
          case 1:
            uVar6 = immo_shift_reg;
            immo_shift_reg = uVar6 << 1 | uVar6 >> 0xf;
            uVar1 = PSW;
            if ((uVar1 & 2) == 0) {
              immo_shift_reg = uVar6 & 0x7fff | (uVar6 >> 0xf) << 0xf;
              immo_bit_state = 2;
            }
            else {
              cVar4 = immo_bit_count;
              immo_bit_count = cVar4 + -1;
              cVar4 = immo_bit_timer;
              if (cVar4 == '\0') {
                immo_bit_state = 7;
              }
              else {
                immo_bit_timer = cVar4 + -1;
              }
            }
            break;
          case 2:
            sVar5 = immo_get_bit();
            if (sVar5 == 0) {
              immo_rx_byte_count = 0;
              immo_rx_bit_count = 0;
              immo_bit_state = 3;
            }
            else {
              immo_bit_state = 7;
            }
            break;
          case 3:
            uVar6 = immo_get_bit();
            sVar5 = immo_rx_code;
            immo_rx_code = sVar5 << 1 | uVar6;
            cVar4 = immo_rx_bit_count;
            immo_rx_bit_count = cVar4 + '\x01';
            bVar3 = immo_rx_bit_count;
            if (3 < bVar3) {
              cVar4 = immo_rx_byte_count;
              immo_rx_byte_count = cVar4 + '\x01';
              immo_bit_timer = 0xe;
              immo_bit_state = 4;
            }
            break;
          case 4:
            immo_decode_edge();
            uVar6 = immo_line_flags;
            if ((uVar6 & 0x20) == 0) {
              cVar4 = immo_bit_timer;
              if (cVar4 == '\0') {
                immo_bit_state = 7;
              }
            }
            else {
              uVar6 = immo_line_flags;
              if ((uVar6 & 0x10) == 0) {
                immo_bit_state = 7;
              }
              else {
                bVar3 = immo_rx_byte_count;
                if (bVar3 < 4) {
                  uVar6 = immo_line_flags;
                  immo_line_flags = uVar6 & 0xffef;
                  uVar6 = immo_line_flags;
                  immo_line_flags = uVar6 & 0xffdf;
                  immo_rx_bit_count = 0;
                  immo_bit_state = 3;
                }
                else {
                  immo_bit_state = 5;
                }
              }
            }
            break;
          case 5:
            sVar5 = immo_get_bit();
            if (sVar5 == 0) {
              immo_bit_state = 6;
            }
            else {
              immo_bit_state = 7;
            }
            break;
          case 6:
            uVar6 = immo_rx_code;
            if ((uVar6 & 0x8000) != 0) {
              uVar6 = immo_rx_code;
              immo_rx_code = uVar6 & 0x7fff;
              uVar6 = immo_flags;
              immo_flags = uVar6 | 2;
            }
            uVar6 = immo_flags;
            immo_flags = uVar6 | 4;
            uVar6 = immo_flags;
            immo_flags = uVar6 & 0xfdff;
            immo_bit_count = 0;
            break;
          case 7:
            uVar6 = immo_flags;
            immo_flags = uVar6 & 0xfffb;
            uVar6 = immo_flags;
            immo_flags = uVar6 & 0xfdff;
            immo_bit_count = 0;
          }
        }
        uVar6 = immo_shift_reg;
        immo_shift_reg_save = uVar6;
        return uVar6;
      }
      uVar6 = immo_frame_restart();
    }
  }
  return uVar6;
}



//////// immo_authorize_integrity_check @ 121ddc  size 134
// callers: 138210 137ce8

/* [high/b15] anti-tamper: verify coded authorize flags e7a0-e7a3 vs fdfc */

short immo_authorize_integrity_check(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar6;
  short sVar5;
  
  bVar6 = immo_authorize_coded_a0;
  uVar4 = engine_authorize_flags;
  if (bVar6 - 1 == (uVar4 & 1)) {
    bVar6 = immo_authorize_coded_a0;
    bVar1 = immo_authorize_coded_a1;
    if (bVar6 + 1 != (ushort)bVar1) goto LAB_121e0c;
    bVar6 = immo_authorize_coded_a1;
    uVar4 = engine_authorize_flags;
    if (bVar6 - 2 != (uVar4 & 1)) goto LAB_121e0c;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  else {
LAB_121e0c:
    uVar4 = PSW;
    PSW = uVar4 | 0x40;
  }
  uVar3 = PSW;
  bVar6 = immo_authorize_coded_a2;
  uVar4 = bVar6 - 1;
  uVar2 = engine_authorize_flags;
  if (uVar4 == (uVar2 & 2) >> 1) {
    bVar6 = immo_authorize_coded_a2;
    uVar4 = bVar6 + 1;
    bVar6 = immo_authorize_coded_a3;
    if (uVar4 == bVar6) {
      bVar6 = immo_authorize_coded_a3;
      uVar4 = bVar6 - 2;
      uVar2 = engine_authorize_flags;
      if (uVar4 == (uVar2 & 2) >> 1) {
        uVar2 = PSW;
        PSW = uVar2 & 0xffbf;
        goto LAB_121e4a;
      }
    }
  }
  uVar2 = PSW;
  PSW = uVar2 | 0x40;
LAB_121e4a:
  uVar2 = PSW;
  bVar6 = (byte)(uVar4 >> 8);
  if (((uVar3 & 0x40) == 0) && ((uVar2 & 0x40) == 0)) {
    sVar5 = (ushort)bVar6 << 8;
  }
  else {
    sVar5 = CONCAT11(bVar6,1);
  }
  return sVar5;
}



//////// immo_init_reset @ 121e62  size 362
// callers: 12c7c0

/* [med/b15] immo key-on init/reset; select compare mode e5d2; virgin/relearn handling */

ushort immo_init_reset(void)

{
  short sVar1;
  byte bVar2;
  short sVar3;
  undefined1 uVar4;
  undefined2 in_r4;
  ushort uVar5;
  
  uVar5 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20;
  if ((immo_option_byte & 0x20) == 0) {
    uVar5 = immo_status_word;
    immo_status_word = uVar5 & 0xf7ff;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xffef;
    bVar2 = immo_key_count;
    if (immo_min_code_bits < bVar2) {
      uVar5 = immo_flags;
      immo_flags = uVar5 | 0x10;
    }
    uVar5 = immo_status2_flags;
    if ((uVar5 & 2) != 0) {
      immo_fault_flag_set(1);
    }
    uVar5 = diag_lamp_status;
    diag_lamp_status = uVar5 & 0xffef;
    uVar5 = flags_fd16;
    flags_fd16 = uVar5 & 0xfffe;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xfffe;
    immo_compare_mode = 0;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xffbf;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xf7ff;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xff7f;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xfbff;
    uVar5 = immo_line_flags;
    immo_line_flags = uVar5 & 0xffbf;
    uVar5 = immo_line_flags;
    immo_line_flags = uVar5 & 0xff7f;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xefff;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xfdff;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xdfff;
    uVar5 = immo_flags;
    immo_flags = uVar5 & 0xfeff;
    uVar5 = os_flags;
    if (((uVar5 & 0x2000) == 0) || ((cfg_opt_0339 & 1) == 0)) {
      sVar1 = immo_code_stored;
      sVar3 = immo_code_stored_inv;
      if (sVar1 + sVar3 != -1) {
        uVar5 = diag_lamp_status;
        diag_lamp_status = uVar5 | 0x10;
        uVar5 = immo_status2_flags;
        immo_status2_flags = uVar5 | 1;
        uVar5 = immo_flags;
        immo_flags = uVar5 | 1;
      }
      uVar5 = boot_mode_bits;
      if (((uVar5 & 0x400) == 0) && (uVar5 = flags_fd1e, (uVar5 & 0x1000) == 0)) {
        uVar5 = flags_fd16;
        flags_fd16 = uVar5 | 1;
        uVar5 = immo_status2_flags;
        if ((((uVar5 & 2) == 0) || ((immo_option2 & 2) == 0)) &&
           (uVar5 = diag_lamp_status, (uVar5 & 0x10) == 0)) {
          sVar1 = immo_code_stored;
          if (sVar1 == 0) {
            immo_compare_mode = 1;
          }
          else {
            uVar5 = engine_authorize_flags;
            if ((uVar5 & 1) == 0) {
              uVar5 = immo_flags;
              immo_flags = uVar5 | 0x400;
            }
            else {
              uVar5 = flags_fd16;
              if ((uVar5 & 4) == 0) {
                uVar4 = immo_key_count;
                uVar4 = lib_add_u8_sat(uVar4,1);
                immo_key_count = uVar4;
              }
              else {
                uVar5 = flags_fd16;
                flags_fd16 = uVar5 & 0xfffb;
              }
              immo_compare_mode = 2;
            }
          }
        }
        else {
          uVar5 = engine_authorize_flags;
          engine_authorize_flags = uVar5 & 0xfffe;
          immo_authorize_coded_a0 = 1;
          immo_authorize_coded_a1 = 2;
          uVar5 = immo_status_word;
          immo_status_word = uVar5 & 0xfbff;
          uVar5 = immo_flags;
          immo_flags = uVar5 & 0xffef;
          immo_key_count = 0;
          immo_code_stored = 0;
          immo_code_stored_inv = 0xffff;
          uVar5 = diag_lamp_status;
          diag_lamp_status = uVar5 & 0xffef;
          uVar5 = immo_flags;
          immo_flags = uVar5 | 0x400;
        }
      }
      else {
        uVar5 = immo_status2_flags;
        if (((uVar5 & 2) == 0) && (uVar5 = diag_lamp_status, (uVar5 & 0x10) == 0)) {
          sVar1 = immo_code_stored;
          if (sVar1 != 0) {
            uVar5 = engine_authorize_flags;
            if ((uVar5 & 1) == 0) {
              uVar5 = immo_flags;
              immo_flags = uVar5 | 0x400;
            }
            else {
              uVar5 = flags_fd16;
              if ((uVar5 & 4) == 0) {
                uVar4 = immo_key_count;
                uVar4 = lib_add_u8_sat(uVar4,1);
                immo_key_count = uVar4;
              }
              else {
                uVar5 = flags_fd16;
                flags_fd16 = uVar5 & 0xfffb;
              }
              immo_compare_mode = 2;
            }
          }
        }
        else {
          uVar5 = immo_flags;
          immo_flags = uVar5 | 0x400;
        }
      }
    }
    else {
      sVar1 = immo_code_stored;
      if (sVar1 != 0) {
        immo_code_stored = 0;
        immo_code_stored_inv = 0xffff;
        uVar5 = diag_lamp_status;
        diag_lamp_status = uVar5 & 0xffef;
      }
      uVar5 = engine_authorize_flags;
      engine_authorize_flags = uVar5 & 0xfffe;
      immo_authorize_coded_a0 = 1;
      immo_authorize_coded_a1 = 2;
      uVar5 = immo_status_word;
      immo_status_word = uVar5 & 0xfbff;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xffef;
      immo_key_count = 0;
      uVar5 = flags_fd16;
      flags_fd16 = uVar5 | 1;
    }
    sVar1 = immo_compare_mode;
    if (sVar1 == 0) {
      uVar5 = immo_flags;
      immo_flags = uVar5 | 0x100;
      uVar5 = immo_flags;
      immo_flags = uVar5 | 0x800;
      uVar5 = immo_flags;
      if ((uVar5 & 0x400) == 0) {
        if (((immo_option2 & 4) != 0) && (sVar1 = immo_code_stored, sVar1 == 0)) {
          immo_set_authorized();
        }
      }
      else {
        immo_frame_restart();
      }
    }
    else {
      immo_frame_restart();
    }
    uVar5 = immo_propagate_runflag();
  }
  return uVar5;
}



//////// immo_clear_penalty @ 121fcc  size 70
// callers: 12cab4

/* [med/b15] clear immo penalty/fault state by reset reason (fdf8, e796, timeout, key counts) */

byte immo_clear_penalty(short param_1)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = immo_option_byte & 0x20;
  if (bVar2 == 0) {
    uVar1 = immo_status2_flags;
    immo_status2_flags = uVar1 & 0xfffe;
    uVar1 = immo_status2_flags;
    immo_status2_flags = uVar1 & 0xfffd;
    bVar2 = immo_fault_flag_set(0);
    if ((param_1 == 3) || (param_1 == 2)) {
      uVar1 = diag_fault_flags;
      if ((uVar1 & 8) != 0) {
        immo_fault_penalty = 0;
      }
    }
    else {
      immo_fault_penalty = 0;
      immo_timeout = 0;
      immo_key_count = 0;
    }
    if ((param_1 == 0) || (param_1 == 5)) {
      immo_key_count_eep = 0;
    }
  }
  return bVar2;
}



//////// immo_authorize_set_both @ 122012  size 30
// callers: 137ce8

/* [high/b15] seed consistent coded authorize pattern at shutdown (e7a0=2/e7a1=3, e7a2=1/e7a3=2) */

void immo_authorize_set_both(void)

{
  ushort uVar1;
  
  uVar1 = engine_authorize_flags;
  engine_authorize_flags = uVar1 | 1;
  immo_authorize_coded_a0 = 2;
  immo_authorize_coded_a1 = 3;
  uVar1 = engine_authorize_flags;
  engine_authorize_flags = uVar1 & 0xfffd;
  immo_authorize_coded_a2 = 1;
  immo_authorize_coded_a3 = 2;
  return;
}



//////// immo_comm_request @ 122030  size 26
// callers: 12c8a2

/* [med/b15] request immo comm phase (immo_flags 0x2000, fd16.1, FUN_12ff16(2)) */

byte immo_comm_request(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = immo_option_byte & 0x20;
  if (bVar2 == 0) {
    uVar1 = immo_flags;
    immo_flags = uVar1 | 0x2000;
    uVar1 = flags_fd16;
    if ((uVar1 & 2) == 0) {
      uVar1 = flags_fd16;
      flags_fd16 = uVar1 | 2;
      bVar2 = diag_event_counter_bump(2);
    }
  }
  return bVar2;
}



//////// immo_force_authorized @ 12204a  size 28
// callers: 12cafc

/* [med/b15] force authorized state (fdfc|1, e7a0=2/e7a1=3, fd6e|0x400); return 2 */

byte immo_force_authorized(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = immo_option_byte & 0x20;
  if (bVar2 == 0) {
    uVar1 = engine_authorize_flags;
    engine_authorize_flags = uVar1 | 1;
    bVar2 = 2;
    immo_authorize_coded_a0 = 2;
    immo_authorize_coded_a1 = 3;
    uVar1 = immo_status_word;
    immo_status_word = uVar1 | 0x400;
  }
  return bVar2;
}



//////// immo_key_on_manager @ 122066  size 490
// callers: 12c90c

/* [high/b15] key-on immo manager: virgin/relearn, key count e795/e642, EEPROM persist */

ushort immo_key_on_manager(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  bool bVar4;
  bool bVar5;
  char cVar6;
  undefined2 in_r4;
  ushort uVar7;
  undefined1 extraout_RH4;
  short sVar8;
  
  if ((immo_option_byte & 0x20) != 0) {
    return CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20;
  }
  bVar4 = false;
  uVar3 = immo_status_word;
  uVar1 = engine_authorize_flags;
  uVar7 = immo_status_word;
  immo_status_word = uVar7 & 0xfbff | (uVar1 & 1) << 10;
  uVar7 = eep_status_flags;
  if ((uVar7 & 0x2000) == 0) {
    uVar7 = eep_status_flags;
    if (((uVar7 & 0x4000) != 0) && (uVar7 = eep_flags_fd48, (uVar7 & 8) == 0)) {
      uVar7 = diag_lamp_status;
      diag_lamp_status = uVar7 | 0x10;
      uVar7 = immo_status2_flags;
      immo_status2_flags = uVar7 | 1;
      uVar7 = immo_flags;
      immo_flags = uVar7 | 1;
      immo_code_stored = 0;
      immo_code_stored_inv = 0xffff;
    }
  }
  else {
    immo_code_stored = 0;
    immo_code_stored_inv = 0xffff;
  }
  cVar6 = eep_record_present(1);
  if (cVar6 != '\0') {
    uVar7 = engine_authorize_flags;
    if (((uVar7 & 1) == 0) && (uVar7 = engine_authorize_flags, (uVar7 & 2) != 0)) {
      sVar8 = eep_active_data_ptr;
      if (*(ushort *)(uint3)(sVar8 + 2) == (ushort)immo_eep_record_id) {
        bVar4 = true;
      }
      else {
        bVar4 = false;
      }
    }
    else {
      sVar8 = eep_active_data_ptr;
      if (*(ushort *)(uint3)(sVar8 + 2) == (ushort)immo_eep_record_id) {
        immo_timeout = immo_eep_record_id;
      }
    }
  }
  bVar5 = false;
  uVar7 = eep_record_present(2);
  if ((char)uVar7 != '\0') {
    uVar1 = engine_authorize_flags;
    if ((uVar1 & 1) != 0) {
      sVar8 = immo_code_stored;
      if (sVar8 != 0) {
        uVar7 = flags_fd16;
        flags_fd16 = uVar7 | 4;
        sVar8 = eep_active_data_ptr;
        uVar7 = sVar8 + 4;
        uVar1 = *(ushort *)(uint3)uVar7;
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
            uVar7 = CONCAT11(extraout_RH4,1);
            immo_key_count = 1;
          }
          else {
            eep_write_word(uVar1 << 1,2);
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            eep_write_word(uVar1 << 1,4);
            uVar7 = 0;
            if (~uVar1 != 0) {
              uVar7 = LZCOUNT(~uVar1);
            }
            immo_key_count = '\x11' - (char)uVar7;
          }
        }
        goto LAB_12220a;
      }
      uVar7 = 0;
    }
    uVar1 = engine_authorize_flags;
    if (((uVar1 & 1) == 0) && (uVar1 = engine_authorize_flags, (uVar1 & 2) != 0)) {
      sVar8 = eep_active_data_ptr;
      uVar7 = sVar8 + 4;
      uVar1 = *(ushort *)(uint3)uVar7;
      if ((uVar1 != 0) && (uVar1 != 0xffff)) {
        sVar8 = 0;
        if (~uVar1 != 0) {
          sVar8 = LZCOUNT(~uVar1);
        }
        uVar7 = (ushort)immo_min_code_bits;
        if (uVar7 < 0x11U - sVar8) {
          bVar5 = true;
        }
      }
    }
  }
LAB_12220a:
  if ((bVar4) || (bVar5)) {
    uVar7 = immo_eep_wipe_records(bVar4,bVar5);
  }
  uVar1 = engine_authorize_flags;
  if ((uVar1 & 2) != 0) {
    uVar2 = immo_key_count_eep;
    uVar7 = lib_add_u8_sat(uVar2,1);
    immo_key_count_eep = (char)uVar7;
    uVar1 = engine_authorize_flags;
    engine_authorize_flags = uVar1 & 0xfffd;
    immo_authorize_coded_a2 = 1;
    immo_authorize_coded_a3 = 2;
  }
  return uVar7;
}



//////// immo_set_learn_pending @ 122250  size 30
// callers: 122656 1296fc

/* [med/b15] set learn-pending authorize (fdfc|2, e7a2=2/e7a3=3), then os_reset_clean */

byte immo_set_learn_pending(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = immo_option_byte & 0x20;
  if (bVar2 == 0) {
    uVar1 = engine_authorize_flags;
    engine_authorize_flags = uVar1 | 2;
    immo_authorize_coded_a2 = 2;
    immo_authorize_coded_a3 = 3;
    bVar2 = os_reset_clean();
  }
  return bVar2;
}



//////// immo_compare_dispatch @ 12226e  size 36
// callers: 1219c0

/* [high/b15] dispatch compare sub-handler by immo_compare_mode e5d2 (1/2/3) */

void immo_compare_dispatch(void)

{
  short sVar1;
  
  sVar1 = immo_compare_mode;
  if (sVar1 == 1) {
    immo_learn_compare();
    return;
  }
  if (sVar1 == 2) {
    immo_compare_step();
    return;
  }
  if (sVar1 == 3) {
    immo_relearn_step();
  }
  return;
}



//////// immo_learn_compare @ 122292  size 150
// callers: 12226e

/* [high/b15] learn mode: double-read, reject sentinels, store code e79a/~e79c, set fd0e.0x400 */

void immo_learn_compare(void)

{
  undefined2 uVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  
  uVar3 = immo_flags;
  if ((uVar3 & 0x200) == 0) {
    uVar3 = immo_flags;
    if ((uVar3 & 0x40) == 0) {
      uVar1 = immo_rx_code;
      immo_rx_code_prev = uVar1;
      uVar3 = immo_flags;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfff7 | ((uVar3 & 4) >> 2) << 3;
      uVar3 = immo_flags;
      if ((((uVar3 & 4) != 0) && (uVar3 = immo_flags, (uVar3 & 2) == 0)) &&
         (sVar2 = immo_rx_code, sVar2 != immo_sentinel_reject)) {
        uVar3 = immo_flags;
        immo_flags = uVar3 | 0x80;
        immo_set_locked();
      }
      uVar3 = immo_flags;
      immo_flags = uVar3 | 0x40;
      immo_frame_restart();
      return;
    }
    uVar3 = immo_flags;
    if ((uVar3 & 0x80) == 0) {
      uVar3 = immo_flags;
      if (((((uVar3 & 4) == 0) || (uVar3 = immo_flags, (uVar3 & 2) != 0)) ||
          (sVar2 = immo_rx_code, sVar2 == immo_sentinel_reject)) &&
         ((uVar3 = immo_flags, (uVar3 & 4) != 0 || (uVar3 = immo_flags, (uVar3 & 8) != 0)))) {
        immo_set_authorized();
      }
      else {
        immo_set_locked();
      }
    }
    else {
      uVar3 = immo_flags;
      if (((uVar3 & 4) != 0) && (uVar3 = immo_flags, (uVar3 & 2) == 0)) {
        sVar2 = immo_rx_code;
        sVar4 = immo_rx_code_prev;
        if (((sVar2 == sVar4) && ((sVar2 != immo_sentinel_virgin && (sVar2 != 0x7ff0)))) &&
           (sVar2 != 0)) {
          immo_code_stored = sVar2;
          uVar3 = immo_rx_code;
          immo_code_stored_inv = ~uVar3;
          uVar3 = immo_flags;
          immo_flags = uVar3 | 0x400;
        }
      }
    }
    immo_finalize();
  }
  return;
}



//////// immo_compare_step @ 122328  size 192
// callers: 12226e

/* [high/b15] normal compare step (mode 2): match->lock, mismatch->authorize, schedule relearn */

undefined2 immo_compare_step(void)

{
  short sVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  cVar2 = immo_timeout;
  if (cVar2 == '\0') {
    uVar4 = immo_flags;
    if ((uVar4 & 0x200) == 0) {
      uVar4 = immo_flags;
      if ((uVar4 & 0x40) == 0) {
        uVar4 = immo_flags;
        if ((uVar4 & 4) != 0) {
          sVar1 = immo_rx_code;
          sVar3 = immo_code_stored;
          if (sVar1 == sVar3) {
            uVar4 = immo_flags;
            if ((uVar4 & 2) != 0) {
              immo_code_stored = 0;
              immo_code_stored_inv = 0xffff;
            }
            immo_set_locked();
            uVar4 = immo_flags;
            immo_flags = uVar4 | 0x400;
            uVar6 = immo_finalize();
            return uVar6;
          }
        }
        uVar6 = immo_rx_code;
        immo_rx_code_prev = uVar6;
        uVar6 = immo_flags;
        uVar4 = immo_flags;
        uVar5 = immo_flags;
        immo_flags = uVar5 & 0xfff7 | ((uVar4 & 4) >> 2) << 3;
        uVar4 = immo_flags;
        immo_flags = uVar4 | 0x40;
        uVar6 = immo_frame_restart();
        return uVar6;
      }
      uVar4 = immo_flags;
      if ((uVar4 & 4) != 0) {
        sVar1 = immo_rx_code;
        sVar3 = immo_code_stored;
        if (sVar1 == sVar3) {
          uVar4 = immo_flags;
          if ((uVar4 & 2) != 0) {
            immo_code_stored = 0;
            immo_code_stored_inv = 0xffff;
          }
          immo_set_locked();
          uVar4 = immo_flags;
          immo_flags = uVar4 | 0x400;
          uVar6 = immo_finalize();
          return uVar6;
        }
      }
      immo_set_authorized();
      uVar4 = immo_flags;
      if ((((uVar4 & 4) != 0) && (sVar1 = immo_rx_code, sVar1 == immo_sentinel_reject)) ||
         ((uVar4 = immo_flags, (uVar4 & 8) != 0 &&
          (sVar1 = immo_rx_code_prev, sVar1 == immo_sentinel_reject)))) {
        uVar4 = immo_flags;
        immo_flags = uVar4 & 0xfffe;
        uVar4 = immo_flags;
        immo_flags = uVar4 | 0x100;
        immo_compare_mode = 3;
        uVar4 = immo_flags;
        immo_flags = uVar4 & 0xffbf;
        uVar6 = immo_frame_restart();
        return uVar6;
      }
      uVar4 = immo_flags;
      if (((uVar4 & 4) != 0) || (uVar4 = immo_flags, (uVar4 & 8) != 0)) {
        immo_timeout = immo_eep_record_id;
      }
      uVar6 = immo_finalize();
      return uVar6;
    }
    uVar6 = 0;
  }
  else {
    immo_set_authorized();
    uVar6 = immo_finalize();
  }
  return uVar6;
}



//////// immo_relearn_step @ 1223e8  size 102
// callers: 12226e

/* [med/b15] relearn/3rd-pass compare handler (mode 3) */

void immo_relearn_step(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  
  uVar3 = immo_flags;
  if ((uVar3 & 0x200) == 0) {
    uVar3 = immo_flags;
    if ((uVar3 & 4) == 0) {
      uVar3 = immo_flags;
      if ((uVar3 & 0x40) == 0) {
        uVar3 = immo_flags;
        immo_flags = uVar3 | 0x40;
        immo_frame_restart();
        return;
      }
      immo_set_authorized();
      immo_finalize();
      return;
    }
    sVar1 = immo_rx_code;
    if (sVar1 == immo_sentinel_reject) {
      uVar3 = immo_flags;
      immo_flags = uVar3 & 0xffbf;
      immo_frame_restart();
      return;
    }
    sVar1 = immo_rx_code;
    sVar2 = immo_code_stored;
    if (sVar1 == sVar2) {
      uVar3 = immo_flags;
      if ((uVar3 & 2) != 0) {
        immo_code_stored = 0;
        immo_code_stored_inv = 0xffff;
        uVar3 = diag_lamp_status;
        diag_lamp_status = uVar3 & 0xffef;
      }
      immo_set_locked();
      uVar3 = immo_flags;
      immo_flags = uVar3 | 0x400;
    }
    else {
      uVar3 = immo_flags;
      if ((uVar3 & 2) == 0) {
        immo_timeout = immo_eep_record_id;
      }
      immo_set_authorized();
    }
    immo_finalize();
  }
  return;
}



//////// immo_finalize @ 12244e  size 34
// callers: 122292 122328 1223e8

/* [med/b15] finalize compare pass; fd0e|0x100|0x800; cal 0x337 bit2 / e79a==0 authorize */

ushort immo_finalize(void)

{
  undefined2 in_r4;
  ushort uVar1;
  
  uVar1 = immo_flags;
  immo_flags = uVar1 | 0x100;
  uVar1 = immo_flags;
  immo_flags = uVar1 | 0x800;
  uVar1 = immo_flags;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option2) & 0xff04;
    if (((immo_option2 & 4) != 0) && (uVar1 = immo_code_stored, uVar1 == 0)) {
      uVar1 = immo_set_authorized();
      return uVar1;
    }
  }
  else {
    uVar1 = immo_frame_restart();
  }
  return uVar1;
}



//////// immo_propagate_runflag @ 122470  size 12
// callers: 1219c0 121a90 121e62

/* [high/immo_full] immo_flags.0 -> fd14.0x8000 (immo-not-authorized flag for lamp driver) */

void immo_propagate_runflag(void)

{
  ushort uVar1;
  
  uVar1 = immo_flags;
  if ((uVar1 & 1) == 0) {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 & 0x7fff;
    return;
  }
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 | 0x8000;
  return;
}



//////// immo_set_authorized @ 12247c  size 22
// callers: 122292 122328 12244e 121e62 1223e8

/* [high/b15] set authorized (fdfc|1, fd6e|0x400, e7a0=2/e7a1=3) */

void immo_set_authorized(void)

{
  ushort uVar1;
  
  uVar1 = immo_flags;
  immo_flags = uVar1 | 0x10;
  uVar1 = engine_authorize_flags;
  engine_authorize_flags = uVar1 | 1;
  immo_authorize_coded_a0 = 2;
  immo_authorize_coded_a1 = 3;
  uVar1 = immo_status_word;
  immo_status_word = uVar1 | 0x400;
  uVar1 = immo_flags;
  immo_flags = uVar1 | 1;
  return;
}



//////// immo_set_locked @ 122492  size 174
// callers: 122292 122328 1223e8

/* [high/b15] set locked/not-authorized (clear authorize, e7a0=1/e7a1=2); wipe+relearn if needed */

short immo_set_locked(void)

{
  ushort uVar1;
  bool bVar2;
  bool bVar3;
  char cVar4;
  char extraout_RL4;
  short sVar5;
  
  bVar2 = false;
  uVar1 = immo_flags;
  immo_flags = uVar1 & 0xffef;
  uVar1 = engine_authorize_flags;
  engine_authorize_flags = uVar1 & 0xfffe;
  immo_authorize_coded_a0 = 1;
  immo_authorize_coded_a1 = 2;
  uVar1 = immo_status_word;
  immo_status_word = uVar1 & 0xfbff;
  uVar1 = immo_flags;
  immo_flags = uVar1 & 0xfffe;
  immo_key_count = 0;
  cVar4 = eep_record_present(2);
  if (cVar4 != '\0') {
    sVar5 = eep_active_data_ptr;
    uVar1 = *(ushort *)(uint3)(sVar5 + 4);
    if ((uVar1 != 0xffff) && (uVar1 != 0)) {
      sVar5 = 0;
      if (~uVar1 != 0) {
        sVar5 = LZCOUNT(~uVar1);
      }
      if (0x10U - sVar5 < (ushort)immo_min_code_bits) {
        bVar2 = false;
      }
      else {
        bVar2 = true;
      }
    }
  }
  bVar3 = false;
  sVar5 = eep_record_present(1);
  if (extraout_RL4 != '\0') {
    uVar1 = eep_active_data_ptr;
    sVar5 = eep_active_data_ptr_hi;
    sVar5 = sVar5 + (ushort)(0xfffd < uVar1);
    if (*(ushort *)(uint3)(uVar1 + 2) == (ushort)immo_eep_record_id) {
      bVar3 = true;
    }
  }
  if ((bVar2) || (bVar3)) {
    sVar5 = immo_eep_wipe_records(bVar3,bVar2);
  }
  return sVar5;
}



//////// immo_frame_restart @ 122540  size 48
// callers: 1219c0 122292 122328 121a90 12244e 121ba4 121e62 1223e8

/* [high/b15] reset bit engine, clear e5d4, arm reception (fd0e|0x200), timer=0x65 */

void immo_frame_restart(void)

{
  ushort uVar1;
  
  uVar1 = immo_flags;
  immo_flags = uVar1 & 0xfffb;
  uVar1 = immo_flags;
  immo_flags = uVar1 & 0xfffd;
  uVar1 = immo_flags;
  immo_flags = uVar1 & 0xffdf;
  immo_rx_code = 0;
  uVar1 = immo_flags;
  immo_flags = uVar1 | 0x200;
  immo_bit_state = 0;
  immo_shift_reg_save = 0;
  immo_bit_count = 0;
  uVar1 = immo_line_flags;
  immo_line_flags = uVar1 | 2;
  uVar1 = immo_line_flags;
  immo_line_flags = uVar1 & 0xfffe;
  uVar1 = immo_line_flags;
  immo_line_flags = uVar1 & 0xfffb;
  uVar1 = immo_line_flags;
  immo_line_flags = uVar1 & 0xfff7;
  uVar1 = immo_line_flags;
  immo_line_flags = uVar1 & 0xffdf;
  uVar1 = immo_line_flags;
  immo_line_flags = uVar1 & 0xffef;
  uVar1 = os_task_overrun;
  os_task_overrun = uVar1 & 0xfbff;
  immo_bit_timer = 0x65;
  return;
}



//////// immo_get_bit @ 122570  size 52
// callers: 1225a4 121ba4

/* [med/b15] decode a bit from a 3-sample group of the shift register */

undefined2 immo_get_bit(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  cVar3 = immo_bit_count;
  immo_bit_count = cVar3 + -3;
  uVar2 = immo_shift_reg;
  uVar1 = uVar2 >> 0xd;
  immo_shift_reg = uVar2 << 3 | uVar1;
  if ((uVar1 < 5) && (uVar1 != 3)) {
    uVar5 = 0;
  }
  else {
    uVar5 = 1;
  }
  uVar4 = PSW;
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar4 = immo_line_flags;
  uVar2 = PSW;
  uVar1 = immo_line_flags;
  immo_line_flags = uVar1 & 0xfffb | ((uVar2 & 0x40) >> 6) << 2;
  return uVar5;
}



//////// immo_decode_edge @ 1225a4  size 102
// callers: 121ba4

/* [med/b15] edge/transition sub-decoder used in frame-decode state 4 */

void immo_decode_edge(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  
  uVar1 = immo_line_flags;
  if ((uVar1 & 4) == 0) {
    uVar1 = immo_line_flags;
    immo_line_flags = uVar1 & 0xfff7;
    uVar1 = immo_shift_reg;
    uVar1 = uVar1 << 1 | uVar1 >> 0xf;
    immo_shift_reg = uVar1;
    uVar3 = immo_rx_code;
    if (((uVar1 ^ uVar3) & 1) == 0) {
      cVar2 = immo_bit_count;
      immo_bit_count = cVar2 + -1;
      cVar2 = immo_bit_timer;
      if (cVar2 != '\0') {
        immo_bit_timer = cVar2 + -1;
      }
    }
    else {
      uVar1 = immo_shift_reg;
      immo_shift_reg = uVar1 >> 1 | uVar1 << 0xf;
      uVar1 = immo_line_flags;
      immo_line_flags = uVar1 | 0x20;
    }
  }
  else {
    uVar1 = immo_line_flags;
    if ((uVar1 & 8) == 0) {
      uVar1 = immo_line_flags;
      immo_line_flags = uVar1 | 8;
    }
    else {
      uVar1 = immo_line_flags;
      immo_line_flags = uVar1 & 0xfff7;
      uVar1 = immo_shift_reg;
      immo_shift_reg = uVar1 >> 1 | uVar1 << 0xf;
      cVar2 = immo_bit_count;
      immo_bit_count = cVar2 + '\x01';
    }
    uVar1 = immo_line_flags;
    immo_line_flags = uVar1 | 0x20;
  }
  uVar1 = immo_line_flags;
  if ((uVar1 & 0x20) != 0) {
    uVar3 = immo_get_bit();
    uVar1 = immo_rx_code;
    if (((uVar3 ^ uVar1) & 1) != 0) {
      uVar1 = immo_line_flags;
      immo_line_flags = uVar1 | 0x10;
    }
  }
  return;
}



//////// eep_record_present @ 12260a  size 76
// callers: 122492 122066

/* [high/b15] record valid when word equals mirror copy at +4 (active snapshot f892) */

short eep_record_present(ushort param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  
  sVar1 = eep_active_data_ptr;
  sVar2 = eep_active_data_ptr_hi;
  if (sVar1 == 0 && sVar2 == 0) {
    return 0;
  }
  sVar2 = (param_1 & 0xff) * 2;
  sVar1 = eep_active_data_ptr;
  sVar1 = *(short *)(uint3)(ushort)(sVar1 + sVar2);
  sVar3 = eep_active_data_ptr;
  bVar4 = (byte)((ushort)sVar1 >> 8);
  if (sVar1 == *(short *)(uint3)(ushort)(sVar3 + 4 + sVar2)) {
    return CONCAT11(bVar4,1);
  }
  return (ushort)bVar4 << 8;
}



//////// immo_eep_wipe_records @ 122656  size 190
// callers: 122492 122066

/* [high/b15] wipe immo EEPROM records (unlock 65ACF05A) and re-arm relearn */

void immo_eep_wipe_records(char param_1,char param_2)

{
  os_wrap_12204a();
  pwr_main_relay_selftest();
  flash_unlock_key = 0x65;
  flash_unlock_key_1 = 0xac;
  flash_write_key_hi = 0xf0;
  flash_write_key_lo = 0x5a;
  if (param_2 != '\0') {
    eep_write_word(0,2);
    flash_unlock_key = 0x65;
    flash_unlock_key_1 = 0xac;
    flash_write_key_hi = 0xf0;
    flash_write_key_lo = 0x5a;
    eep_write_word(0,4);
  }
  if (param_1 != '\0') {
    flash_unlock_key = 0x65;
    flash_unlock_key_1 = 0xac;
    flash_write_key_hi = 0xf0;
    flash_write_key_lo = 0x5a;
    eep_write_word(0,1);
    flash_unlock_key = 0x65;
    flash_unlock_key_1 = 0xac;
    flash_write_key_hi = 0xf0;
    flash_write_key_lo = 0x5a;
    eep_write_word(0,3);
  }
  immo_set_learn_pending();
  return;
}



//////// diag_poweron_count_inc @ 122714  size 34
// callers: 12c90c

/* [med/b15] increment power-on counter e6c8/e6ca (or NV e7c2 in boot mode) */

void diag_poweron_count_inc(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar3 = boot_mode_bits;
  if ((uVar3 & 0x400) == 0) {
    sVar1 = poweron_count_lo;
    poweron_count_lo = sVar1 + 1;
    sVar2 = poweron_count_hi;
    poweron_count_hi = (sVar2 + 1) - (ushort)(sVar1 != -1);
  }
  else {
    sVar1 = boot_poweron_count_nv;
    nv_write_u16_cs(0xe7c2,sVar1 + 1);
  }
  uVar4 = status_fd7a;
  uVar5 = ff_capture_flags;
  uVar3 = status_fd7a;
  status_fd7a = uVar3 & 0xfeff | ((uVar5 & 4) >> 2) << 8;
  return;
}



//////// diag_counters_reset @ 122736  size 110
// callers: 1381e0 12cab4

/* [med/b15] reset run-time/power-on/DTC-env counters by reset reason */

void diag_counters_reset(short param_1)

{
  bool bVar1;
  ushort uVar2;
  
  if ((param_1 == 0) || (param_1 == 5)) {
    poweron_count_lo = 0;
    poweron_count_hi = 0;
    runtime_minutes_lo = 0;
    runtime_minutes_hi = 0;
    uVar2 = ff_capture_flags;
    ff_capture_flags = uVar2 & 0xfffb;
    uVar2 = status_fd7a;
    status_fd7a = uVar2 & 0xfeff;
    ff_runtime_lo = 0;
    ff_runtime_hi = 0;
    os_reset_cnt_trap64 = 0;
    os_reset_cnt_trap65 = 0;
    os_reset_cnt_trap66 = 0;
    kwp_ddli_e0_def = 0;
    diag_counter_e6d2 = 0;
    uVar2 = 0;
    do {
      (&ff_fault_id)[uVar2] = 0;
      bVar1 = (short)uVar2 < 6;
      uVar2 = uVar2 + 1;
    } while (bVar1);
  }
  else {
    uVar2 = ff_capture_flags;
    ff_capture_flags = uVar2 & 0xfffb;
    uVar2 = status_fd7a;
    status_fd7a = uVar2 & 0xfeff;
    kwp_ddli_e0_def = 0;
    diag_counter_e6d2 = 0;
  }
  if (param_1 == 0) {
    nv_write_u16_cs(0xe7c2,0);
    os_reset_cnt_unexpected = 0;
  }
  return;
}



//////// diag_runtime_minute_tick @ 1227a4  size 28
// callers: 138a64

/* [med/b15] 1 s tick: e2d6 seconds, rollover at 60 -> run-time minutes e6c4/e6c6 */

void diag_runtime_minute_tick(void)

{
  short sVar1;
  short sVar2;
  
  sVar1 = runtime_sec_in_min;
  runtime_sec_in_min = sVar1 + 1;
  sVar1 = runtime_sec_in_min;
  if (sVar1 == 0x3c) {
    runtime_sec_in_min = 0;
    sVar1 = runtime_minutes_lo;
    runtime_minutes_lo = sVar1 + 1;
    sVar2 = runtime_minutes_hi;
    runtime_minutes_hi = (sVar2 + 1) - (ushort)(sVar1 != -1);
  }
  return;
}



//////// dtc_freeze_frame_capture @ 1227c0  size 82
// callers: 12a37c 12a1a4 12a3c8 12a3ac 134d60 12a26e 12a28e 12a2de

/* [med/b15] capture DTC freeze-frame snapshot into e643-e649 (once per event, fdd2.2) */

void dtc_freeze_frame_capture(undefined1 param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar4 = ff_capture_flags;
  if ((uVar4 & 4) == 0) {
    ff_fault_id = param_1;
    uVar1 = eng_speed_rpm32;
    ff_throttle = uVar1;
    uVar1 = sens_map;
    ff_map = uVar1;
    uVar1 = sens_coolant;
    ff_coolant = uVar1;
    uVar2 = adc_batt_filt;
    ff_batt = (char)((ushort)uVar2 >> 8);
    uVar1 = vss_speed;
    ff_speed = uVar1;
    uVar1 = sens_iat;
    ff_iat = uVar1;
    uVar2 = runtime_minutes_lo;
    uVar3 = runtime_minutes_hi;
    ff_runtime_lo = uVar2;
    ff_runtime_hi = uVar3;
    uVar4 = ff_capture_flags;
    ff_capture_flags = uVar4 | 4;
    uVar4 = status_fd7a;
    status_fd7a = uVar4 | 0x100;
  }
  return;
}



//////// dtc_ff_init @ 122812  size 10
// callers: 

/* [low/b15] mark freeze-frame slot ready (e64a=1), clear boot_mode_bits.0x40 */

void dtc_ff_init(void)

{
  ushort uVar1;
  
  kwp_session_mask = 1;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xffbf;
  return;
}



//////// dtc_env_clear @ 12281c  size 76
// callers: 12ca90

/* [med/b15] clear DTC-environment arrays e6d4[]/e6d6[], set e64a=1/e64b=0 */

void dtc_env_clear(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = flags_fd16;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = 0;
    do {
      *(undefined2 *)((int3)&dtc_env_array0 + (uint3)(uVar2 << 2)) = 0;
      *(undefined2 *)((int3)&dtc_env_array1 + (uint3)(uVar2 << 2)) = 0;
      bVar1 = (char)uVar2 + 1;
      uVar2 = (ushort)bVar1;
    } while (bVar1 < 4);
    kwp_session_mask = 1;
    kwp_ddli_e0_mode_mask = 0;
  }
  else {
    uVar2 = flags_fd16;
    flags_fd16 = uVar2 & 0xff7f;
  }
  return;
}



//////// kwp_service_dispatch @ 122868  size 72
// callers: 

/* [med/b15] KWP service-table dispatcher (table 0x1117f8); NRC 0x11 or far-call handler */

void kwp_service_dispatch(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  char cVar4;
  
  cVar4 = kwp_find_service();
  if ((cVar4 == '\0') ||
     ((uVar3 = boot_mode_bits, (uVar3 & 0x20) != 0 &&
      (bVar1 = kwp_tbl_idx, (*(byte *)((uint3)((ushort)bVar1 * 6) + 0x1117f9) & 0x80) == 0)))) {
    kwp_neg_resp(0x11);
    return;
  }
  uVar2 = kwp_tbl_idx;
  os_far_call();
  return;
}



//////// kwp_session_cleanup @ 1228b0  size 24
// callers: 

/* [low/b15] KWP/diag session cleanup; clear boot/fdc6 bits, optional FUN_132788 */

void kwp_session_cleanup(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  cVar2 = diag_act_get_active();
  if (cVar2 != '\0') {
    diag_act_stop();
  }
  uVar1 = inj_diag_cut_mask;
  inj_diag_cut_mask = uVar1 & 0xfffe;
  uVar1 = inj_diag_cut_mask;
  inj_diag_cut_mask = uVar1 & 0xfffd;
  uVar1 = inj_diag_cut_mask;
  inj_diag_cut_mask = uVar1 & 0xfffb;
  uVar1 = inj_diag_cut_mask;
  inj_diag_cut_mask = uVar1 & 0xfff7;
  return;
}



//////// diag_lamp_on_req @ 1228c8  size 10
// callers: 

/* [low/b15] set fd16.6 and raise lamp request FUN_12ff16(2) */

void diag_lamp_on_req(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 | 0x40;
  diag_event_counter_bump(2);
  return;
}



//////// diag_lamp_off_req @ 1228d2  size 10
// callers: 

/* [low/b15] clear fd16.6 and lower lamp request FUN_12ff16(3) */

void diag_lamp_off_req(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xffbf;
  diag_event_counter_bump(3);
  return;
}



//////// kwp_comm_control_reset @ 1228dc  size 18
// callers: 12c7c0

/* [low/b15] clear fd1e.5/fd16 comm-control and lamp state */

void kwp_comm_control_reset(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd1e;
  flags_fd1e = uVar1 & 0xffdf;
  uVar1 = flags_fd16;
  if ((uVar1 & 0x40) != 0) {
    uVar1 = flags_fd16;
    flags_fd16 = uVar1 & 0xffbf;
    diag_event_counter_bump(3);
  }
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xfff7;
  return;
}



//////// diag_clear_fd16_b3 @ 1228ee  size 4
// callers: 12c8a2

/* [med/b15] clear fd16 bit3 */

void diag_clear_fd16_b3(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xfff7;
  return;
}



//////// kwp_read_data_by_lid @ 1228f2  size 150
// callers: 

/* [med/b15] build KWP readDataByLocalId response (items e09b, source-select e308) */

void kwp_read_data_by_lid(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  short sVar4;
  ushort uVar5;
  char cVar6;
  ushort uVar7;
  ushort uVar8;
  
  cVar6 = '\0';
  uVar5 = 0;
  uVar8 = 0xfc1f;
  while( true ) {
    bVar2 = kwp_ddli_e1_count;
    if (bVar2 <= (byte)uVar5) break;
    uVar1 = kwp_ddli_e1_mode_mask;
    if ((1 << uVar5 & uVar1) == 0) {
      uVar7 = uVar8 + 1;
      *(undefined1 *)((uint3)(uVar8 & 0x3fff) + 0x108000) =
           *(undefined1 *)(uint3)*(ushort *)((int3)&kwp_ddli_e1_def + (uint3)(uVar5 << 2));
      cVar6 = cVar6 + '\x01';
    }
    else {
      uVar1 = uVar5 * 4 + 0xe2d8;
      *(undefined1 *)((uint3)(uVar8 & 0x3fff) + 0x108000) =
           *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) + 0x1c0000);
      uVar7 = uVar8 + 2;
      *(undefined1 *)((uint3)(uVar8 + 1 & 0x3fff) + 0x108000) =
           *(undefined1 *)(uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x108000) + 1);
      cVar6 = cVar6 + '\x02';
    }
    uVar5 = (ushort)(byte)((byte)uVar5 + 1);
    uVar8 = uVar7;
  }
  kwp_resp_sid = 0x61;
  uVar3 = kwp_ddli_e1_id;
  kwp_req_subfn = uVar3;
  kwp_resp_ready = cVar6 + '\x02';
  sVar4 = diag_capture_countdown;
  if (sVar4 != 0) {
    diag_capture_countdown = sVar4 + -1;
  }
  return;
}



//////// stub_ret @ 122988  size 2
// callers: 

/* [high/b15] empty stub: single return */

void stub_ret(void)

{
  return;
}



//////// kwp_read_id_block_53e0 @ 12298a  size 16
// callers: 

/* [low/b15] KWP id-block response: copy 24 bytes via cal pointer table 0x53e0 */

void kwp_read_id_block_53e0(void)

{
  kwp_rdli_emit_block(2,(short)&kwp_id_block_ptr_table,0x18);
  return;
}



//////// kwp_neg_resp @ 12299a  size 30
// callers: 124f18 124342 123324 1235a8 123634 1229b8 122fa8 122c96 1238d0 1229dc 122d1e 123706 123816 122868 122cee 122cfa 122c1e 122d12 123406 122d06

/* [high/b16] application KWP: build negative response (save req SID to fc1e, resp_sid=0x7F,
   byte0=NRC, ready=3) */

void kwp_neg_resp(undefined1 param_1)

{
  undefined1 uVar1;
  
  uVar1 = kwp_resp_sid;
  kwp_req_subfn = uVar1;
  kwp_resp_sid = 0x7f;
  kwp_resp_byte0 = param_1;
  kwp_resp_ready = 3;
  return;
}



//////// kwp_svc_stop_comm @ 1229b8  size 36
// callers: 

/* [med/b16] service 0x82 handler: if ready==1 set boot_mode_bits.6, resp 0xC2 (StopCommunication
   pos resp) */

void kwp_svc_stop_comm(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = kwp_resp_ready;
  if (cVar1 == '\x01') {
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 | 0x40;
    kwp_resp_sid = 0xc2;
    kwp_resp_ready = 1;
    return;
  }
  kwp_neg_resp(0x12);
  return;
}



//////// kwp_svc_tester_present @ 1229dc  size 34
// callers: 

/* [high/b16] service 0x3E TesterPresent: if ready==1 resp 0x7E else NRC 0x12 */

void kwp_svc_tester_present(void)

{
  char cVar1;
  
  cVar1 = kwp_resp_ready;
  if (cVar1 == '\x01') {
    kwp_resp_sid = 0x7e;
    kwp_resp_ready = 1;
    return;
  }
  kwp_neg_resp(0x12);
  return;
}



//////// diag_flash_prog_id @ 1229fe  size 70
// callers: 128baa

/* [med/b16] program 20-byte ECU-ID/programming staging buffer 0xF77A into flash (unlock key seq,
   flash_program_copy seg 0x11) */

void diag_flash_prog_id(void)

{
  flash_unlock_key = 0x53;
  flash_unlock_key_1 = 0x96;
  flash_write_key_hi = 0xf0;
  flash_write_key_lo = 0x5a;
  flash_program_copy(0x110,0x11,0xf77a,0x14);
  flash_unlock_key = 0;
  flash_unlock_key_1 = 0;
  flash_write_key_hi = 0;
  flash_write_key_lo = 0;
  return;
}



//////// kwp_find_service @ 122a44  size 48
// callers: 122868

/* [high/b16] look up request SID (fc1d) in 12-entry service table 0x1117F8 (stride 6); leaves index
   in e09a, returns 1 if found */

undefined2 kwp_find_service(void)

{
  byte bVar1;
  char cVar2;
  
  kwp_tbl_idx = 0;
  do {
    bVar1 = kwp_tbl_idx;
    cVar2 = kwp_resp_sid;
    if (*(char *)((uint3)((ushort)bVar1 * 6) + 0x1117f8) == cVar2) {
      return 1;
    }
    cVar2 = kwp_tbl_idx;
    kwp_tbl_idx = cVar2 + '\x01';
    bVar1 = kwp_tbl_idx;
  } while (bVar1 < 0xc);
  return 0;
}



//////// kwp_session_permitted @ 122a74  size 26
// callers: 123706 123324 1235a8 123816 123634 122fa8 122c1e 123406

/* [high/b16] return 1 if current session mask e64a is permitted by arg mask ((e64a & mask)==e64a)
    */

undefined2 kwp_session_permitted(byte param_1)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = kwp_session_mask;
  bVar2 = kwp_session_mask;
  if (bVar2 == (bVar1 & param_1)) {
    return 1;
  }
  return 0;
}



//////// kwp_find_session_subfn @ 122a8e  size 46
// callers: 122c1e

/* [high/g_prog11a] scan the 4 diagnostic-session sub-function codes at 0x1117f4 (C0 B0 A0 80) for
   kwp_req_subfn */

short kwp_find_session_subfn(ushort param_1)

{
  byte bVar1;
  char cVar2;
  ushort in_r4;
  ushort uVar3;
  byte bVar5;
  short sVar4;
  
  uVar3 = in_r4 & 0xff00;
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000) = 0;
  while( true ) {
    bVar5 = (byte)(uVar3 >> 8);
    if (3 < *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000)) {
      bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000);
      sVar4 = CONCAT11(bVar5,bVar1);
      if (3 < bVar1) {
        sVar4 = (ushort)bVar5 << 8;
      }
      return sVar4;
    }
    cVar2 = kwp_req_subfn;
    if (*(char *)((uint3)*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) + 0x1117f4) == cVar2)
    break;
    uVar3 = 0;
    *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) =
         *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + '\x01';
  }
  return 1;
}



//////// kwp_rdbli_find @ 122abc  size 174
// callers: 122c96

/* [high/g_prog11b] readDataByLocalIdentifier: validates localId via range table 0x111a1c then
   searches descriptor table 0x111840 */

undefined2 kwp_rdbli_find(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  char cVar5;
  undefined2 uVar6;
  bool bVar7;
  
  bVar7 = false;
  kwp_tbl_idx = 0;
  while ((bVar1 = kwp_tbl_idx, bVar1 < 6 && (!bVar7))) {
    bVar2 = kwp_tbl_idx;
    bVar1 = *(byte *)((uint3)bVar2 * 2 + 0x111a1c);
    bVar3 = kwp_req_subfn;
    bVar4 = kwp_req_subfn;
    if ((bVar1 == bVar4 || bVar1 < bVar3) &&
       (bVar1 = kwp_req_subfn, bVar1 <= *(byte *)((uint3)bVar2 * 2 + 0x111a1d))) {
      bVar7 = true;
    }
    cVar5 = kwp_tbl_idx;
    kwp_tbl_idx = cVar5 + '\x01';
  }
  if (bVar7) {
    kwp_tbl_idx = 0;
    do {
      bVar1 = kwp_tbl_idx;
      cVar5 = kwp_req_subfn;
      if (*(char *)((uint3)((ushort)bVar1 * 6) + 0x111840) == cVar5) {
        bVar2 = kwp_session_mask;
        bVar3 = kwp_session_mask;
        if (bVar3 != (bVar2 & *(byte *)((uint3)((ushort)bVar1 * 6 + 0x5841 & 0x3fff) + 0x108000))) {
          return 3;
        }
        bVar1 = kwp_tbl_idx;
        cVar5 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x111841));
        if (cVar5 == '\0') {
          return 4;
        }
        return 0;
      }
      cVar5 = kwp_tbl_idx;
      kwp_tbl_idx = cVar5 + '\x01';
      bVar1 = kwp_tbl_idx;
    } while (bVar1 < 0x20);
    uVar6 = 2;
  }
  else {
    uVar6 = 1;
  }
  return uVar6;
}



//////// kwp_wdli_check_mode @ 122b6a  size 106
// callers: 123406

/* [med/b16] WriteDataByLocalId: validate transfer/mode byte (resp_byte0) against record type at
   0x111903, return 0/1/2 */

undefined2 kwp_wdli_check_mode(void)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = kwp_tbl_idx;
  cVar1 = *(char *)((uint3)bVar2 * 8 + 0x111903);
  if (cVar1 == '\0') {
    cVar1 = kwp_resp_byte0;
    if ((cVar1 == '\x10') || (cVar1 = kwp_resp_byte0, cVar1 == ' ')) {
      return 0;
    }
    return 2;
  }
  if (cVar1 == '\x01') {
    cVar1 = kwp_resp_byte0;
    if ((cVar1 == '\0') || (cVar1 = kwp_resp_byte0, cVar1 == '\x01')) {
      return 0;
    }
    return 1;
  }
  if (cVar1 != '\x02') {
    return 2;
  }
  cVar1 = kwp_resp_byte0;
  if (((cVar1 == '\0') || (cVar1 = kwp_resp_byte0, cVar1 == '\x01')) ||
     (cVar1 = kwp_resp_byte0, cVar1 == '\x02')) {
    return 0;
  }
  return 1;
}



//////// kwp_rdli_emit_block @ 122bd4  size 36
// callers: 12298a 122d1e

/* [high/g_prog11a] KWP RDLI(0x21): copies len bytes into response, each from a 16-bit source
   address read out of the pointer pool at ptr (file 0x113e0+) */

void kwp_rdli_emit_block(ushort param_1,ushort param_2,byte param_3)

{
  ushort uVar1;
  
  for (uVar1 = 0; (byte)uVar1 < param_3; uVar1 = (ushort)(byte)((byte)uVar1 + 1)) {
    (&kwp_resp_sid)[uVar1 + (param_1 & 0xff)] =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(param_2 & 0x3fff) + 0x108000) & 0x3fff) + 0x108000);
    param_2 = param_2 + 2;
  }
  return;
}



//////// kwp_copy_resp_to_mem @ 122bf8  size 38
// callers: 123324

/* [med/b16] copy count bytes from response buffer (fc1d+off) to a linear memory address
   (WriteMemoryByAddress payload) */

void kwp_copy_resp_to_mem(ushort param_1,ushort param_2,byte param_3)

{
  ushort uVar1;
  
  for (uVar1 = 0; (byte)uVar1 < param_3; uVar1 = (ushort)(byte)((byte)uVar1 + 1)) {
    *(undefined1 *)(uint3)param_2 = (&kwp_resp_sid)[uVar1 + (param_1 & 0xff)];
    param_2 = param_2 + 1;
  }
  return;
}



//////// kwp_svc_session_control @ 122c1e  size 120
// callers: 

/* [high/b16] service 0x10 StartDiagnosticSession: match session code, set session mask e64a=1<<idx,
   resp 0x50 */

void kwp_svc_session_control(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte local_2 [2];
  
  cVar3 = kwp_resp_ready;
  if (cVar3 == '\x02') {
    cVar3 = kwp_find_session_subfn(local_2);
    if (cVar3 == '\0') {
      kwp_neg_resp(0x11);
    }
    else {
      bVar1 = kwp_tbl_idx;
      cVar3 = kwp_session_permitted(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x1117f9));
      if ((cVar3 == '\0') ||
         ((cVar3 = kwp_req_subfn, cVar3 == -0x80 && (uVar2 = kline_proto_flags, (uVar2 & 1) == 0))))
      {
        kwp_neg_resp(0x11);
      }
      else {
        kwp_session_mask = (char)(1 << (ushort)local_2[0]);
        kwp_resp_sid = 0x50;
        kwp_resp_ready = 1;
      }
    }
  }
  else {
    kwp_neg_resp(0x12);
  }
  return;
}



//////// kwp_svc_read_data_by_lid @ 122c96  size 96
// callers: 

/* [high/b16] service 0x21 ReadDataByLocalId (resp 0x61): handles LID 0x81 ECU-ID, 0xE0/0xE1 dynamic
   blocks, default measurement block */

ushort kwp_svc_read_data_by_lid(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  ushort uVar7;
  byte bVar8;
  ushort uVar9;
  undefined4 uVar10;
  char cVar11;
  ushort uStack_c;
  ushort uStack_a;
  
  cVar11 = kwp_req_subfn;
  if ((((cVar11 == -0x1f) || (cVar11 = kwp_resp_ready, cVar11 != '\x02')) &&
      ((cVar11 = kwp_req_subfn, cVar11 != -0x1f || (cVar11 = kwp_resp_ready, cVar11 != '\x03')))) &&
     ((cVar11 = kwp_req_subfn, cVar11 != -0x7f || (cVar11 = kwp_resp_ready, cVar11 != '\x02')))) {
    uVar7 = kwp_neg_resp(0x12);
  }
  else {
    uVar10 = kwp_rdbli_find();
    uVar7 = (ushort)((uint)uVar10 >> 0x10);
    switch((short)uVar10) {
    case 0:
      cVar11 = kwp_req_subfn;
      if (cVar11 == -0x7f) {
        if (DAT_110123 == '\\') {
          uVar9 = 0;
          do {
            uVar7 = (ushort)*(byte *)((uint3)uVar9 + 0x110110);
            (&kwp_resp_byte0)[uVar9] = *(byte *)((uint3)uVar9 + 0x110110);
            bVar1 = (char)uVar9 + 1;
            uVar9 = (ushort)bVar1;
          } while (bVar1 < 0x13);
          kwp_resp_sid = 0x61;
          kwp_resp_ready = 0x15;
        }
        else {
          uVar7 = kwp_neg_resp(0x22);
        }
      }
      else if (cVar11 == -0x20) {
        cVar11 = '\0';
        uStack_c = 0xfc20;
        uVar7 = 0;
        do {
          bVar1 = kwp_ddli_e0_mode_mask;
          if (((ushort)bVar1 & 1 << uVar7) == 0) {
            *(undefined1 *)((uint3)(uStack_c & 0x3fff) + 0x108000) =
                 *(undefined1 *)(uint3)*(ushort *)((int3)&dtc_env_array0 + (uint3)(uVar7 << 2));
            cVar11 = cVar11 + '\x01';
            uStack_c = uStack_c + 1;
          }
          else {
            uVar9 = uVar7 * 4 + 0xe6d4;
            uVar2 = uStack_c + 1;
            *(undefined1 *)((uint3)(uStack_c & 0x3fff) + 0x108000) =
                 *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) + 0x5d0000);
            uStack_c = uStack_c + 2;
            *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
                 *(undefined1 *)(uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0x108000) + 1);
            cVar11 = cVar11 + '\x02';
          }
          bVar1 = (char)uVar7 + 1;
          uVar7 = (ushort)bVar1;
        } while (bVar1 < 4);
        kwp_resp_sid = 0x61;
        uVar4 = kwp_ddli_e0_mode_mask;
        kwp_resp_byte0 = uVar4;
        uVar7 = (ushort)(byte)(cVar11 + 3U);
        kwp_resp_ready = cVar11 + 3U;
      }
      else if (cVar11 == -0x1f) {
        cVar11 = '\0';
        bVar1 = kwp_resp_byte0;
        uVar7 = (ushort)bVar1;
        if (bVar1 == 4) {
          uStack_a = 0xfc1f;
          uVar9 = 0;
          while( true ) {
            bVar1 = kwp_ddli_e1_count;
            bVar8 = (byte)uVar9;
            if (bVar1 <= bVar8) break;
            uVar7 = kwp_ddli_e1_mode_mask;
            if ((1 << uVar9 & uVar7) == 0) {
              *(undefined1 *)((uint3)(uStack_a & 0x3fff) + 0x108000) =
                   *(undefined1 *)(uint3)*(ushort *)((int3)&kwp_ddli_e1_def + (uint3)(uVar9 << 2));
              cVar11 = cVar11 + '\x01';
              uVar7 = uStack_a;
              uStack_a = uStack_a + 1;
            }
            else {
              uVar7 = uVar9 * 4 + 0xe2d8;
              uVar3 = uStack_a + 1;
              *(undefined1 *)((uint3)(uStack_a & 0x3fff) + 0x108000) =
                   *(undefined1 *)
                    ((uint3)*(ushort *)((uint3)(uVar7 & 0x3fff) + 0x108000) + 0x1c0000);
              uVar2 = *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x108000);
              uVar7 = *(short *)((uint3)(uVar9 * 4 + 0xe2da & 0x3fff) + 0x108000) +
                      (ushort)(0xfffe < uVar2);
              uStack_a = uStack_a + 2;
              *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
                   *(undefined1 *)(uint3)(uVar2 + 1);
              cVar11 = cVar11 + '\x02';
            }
            uVar9 = (ushort)(byte)(bVar8 + 1);
          }
          kwp_resp_sid = 0x61;
          kwp_resp_ready = cVar11 + '\x02';
          uVar9 = boot_mode_bits;
          boot_mode_bits = uVar9 | 0x80;
          kwp_ddli_e1_id = 0xe1;
          if (bVar8 != 0) {
            uVar9 = flags_fd16;
            flags_fd16 = uVar9 | 0x100;
          }
        }
        else if (bVar1 == 5) {
          kwp_resp_sid = 0x61;
          kwp_resp_ready = 2;
          uVar9 = boot_mode_bits;
          boot_mode_bits = uVar9 & 0xff7f;
          kwp_ddli_e1_id = 0;
          diag_capture_countdown = 0;
        }
        else {
          uVar7 = kwp_neg_resp(0x11,0);
        }
      }
      else {
        kwp_build_status_block();
        uVar4 = immo_integrity_flags;
        uVar5 = PSW;
        uVar7 = PSW;
        uVar9 = PSW;
        PSW = uVar9 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
        uVar7 = PSW;
        uVar4 = immo_disabled_authorize;
        uVar5 = PSW;
        uVar9 = PSW;
        uVar2 = PSW;
        PSW = uVar2 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
        uVar5 = PSW;
        uVar4 = immo_integrity_flags;
        uVar6 = PSW;
        uVar9 = PSW;
        uVar2 = PSW;
        PSW = uVar2 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
        uVar9 = PSW;
        kwp_status_immo_byte =
             (byte)(((uVar7 & 0x40) >> 6) << 7) | (byte)uVar5 & 0x40 |
             (byte)(((uVar9 & 0x40) >> 6) << 5);
        bVar1 = kwp_tbl_idx;
        bVar8 = kwp_tbl_idx;
        kwp_rdli_emit_block(2,*(undefined2 *)((uint3)((ushort)bVar1 * 6) + 0x111844),
                            *(undefined1 *)((uint3)((ushort)bVar8 * 6) + 0x111842));
        kwp_resp_sid = 0x61;
        bVar1 = kwp_tbl_idx;
        uVar7 = (ushort)bVar1 * 6;
        kwp_resp_ready = *(char *)((uint3)uVar7 + 0x111842) + '\x02';
      }
      break;
    case 1:
      uVar7 = kwp_neg_resp(0x12);
      break;
    case 2:
      uVar7 = kwp_neg_resp(0x11);
      break;
    case 3:
      uVar7 = kwp_neg_resp(0x22);
      break;
    case 4:
      uVar7 = kwp_neg_resp(0x22);
    }
  }
  return uVar7;
}



//////// kwp_rdli_case1_nrc12 @ 122cee  size 12
// callers: 

/* [high/b16] RDLI switch case 1: send NRC 0x12 (subFunctionNotSupported) */

void switchD_122cec::kwp_rdli_case1_nrc12(void)

{
  kwp_neg_resp(0x12);
  return;
}



//////// kwp_rdli_case2_nrc11 @ 122cfa  size 12
// callers: 

/* [high/b16] RDLI switch case 2: send NRC 0x11 (serviceNotSupported) */

void switchD_122cec::kwp_rdli_case2_nrc11(void)

{
  kwp_neg_resp(0x11);
  return;
}



//////// kwp_rdli_case3_nrc22 @ 122d06  size 12
// callers: 

/* [high/b16] RDLI switch case 3: send NRC 0x22 (conditionsNotCorrect) */

void switchD_122cec::kwp_rdli_case3_nrc22(void)

{
  kwp_neg_resp(0x22);
  return;
}



//////// kwp_rdli_case4_nrc22 @ 122d12  size 12
// callers: 

/* [high/b16] RDLI switch case 4: send NRC 0x22 (conditionsNotCorrect) */

void switchD_122cec::kwp_rdli_case4_nrc22(void)

{
  kwp_neg_resp(0x22);
  return;
}



//////// kwp_rdli_case0_read @ 122d1e  size 642
// callers: 

/* [high/b16] RDLI switch case 0: LID read body (0x81 ECU-ID / 0xE0 / 0xE1 / default), builds
   response (duplicate of inline body in 122c96) */

ushort switchD_122cec::kwp_rdli_case0_read(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  ushort uVar7;
  byte bVar8;
  ushort uVar9;
  char cVar10;
  char cStack0000;
  ushort uStack0002;
  ushort uStack0004;
  
  cVar10 = kwp_req_subfn;
  if (cVar10 == -0x7f) {
    if (DAT_110123 == '\\') {
      uVar9 = 0;
      do {
        uVar7 = (ushort)*(byte *)((uint3)uVar9 + 0x110110);
        (&kwp_resp_byte0)[uVar9] = *(byte *)((uint3)uVar9 + 0x110110);
        bVar1 = (char)uVar9 + 1;
        uVar9 = (ushort)bVar1;
      } while (bVar1 < 0x13);
      kwp_resp_sid = 0x61;
      kwp_resp_ready = 0x15;
    }
    else {
      uVar7 = kwp_neg_resp(0x22);
    }
  }
  else if (cVar10 == -0x20) {
    cVar10 = '\0';
    uStack0002 = 0xfc20;
    uVar7 = 0;
    do {
      bVar1 = kwp_ddli_e0_mode_mask;
      if (((ushort)bVar1 & 1 << uVar7) == 0) {
        *(undefined1 *)((uint3)(uStack0002 & 0x3fff) + 0x108000) =
             *(undefined1 *)(uint3)*(ushort *)((int3)&dtc_env_array0 + (uint3)(uVar7 << 2));
        cVar10 = cVar10 + '\x01';
        uStack0002 = uStack0002 + 1;
      }
      else {
        uVar9 = uVar7 * 4 + 0xe6d4;
        uVar2 = uStack0002 + 1;
        *(undefined1 *)((uint3)(uStack0002 & 0x3fff) + 0x108000) =
             *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) + 0x5d0000);
        uStack0002 = uStack0002 + 2;
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
             *(undefined1 *)(uint3)(*(short *)((uint3)(uVar9 & 0x3fff) + 0x108000) + 1);
        cVar10 = cVar10 + '\x02';
      }
      bVar1 = (char)uVar7 + 1;
      uVar7 = (ushort)bVar1;
    } while (bVar1 < 4);
    kwp_resp_sid = 0x61;
    uVar4 = kwp_ddli_e0_mode_mask;
    kwp_resp_byte0 = uVar4;
    uVar7 = (ushort)(byte)(cVar10 + 3U);
    kwp_resp_ready = cVar10 + 3U;
  }
  else if (cVar10 == -0x1f) {
    cStack0000 = '\0';
    bVar1 = kwp_resp_byte0;
    uVar7 = (ushort)bVar1;
    if (bVar1 == 4) {
      uStack0004 = 0xfc1f;
      uVar9 = 0;
      while( true ) {
        bVar1 = kwp_ddli_e1_count;
        bVar8 = (byte)uVar9;
        if (bVar1 <= bVar8) break;
        uVar7 = kwp_ddli_e1_mode_mask;
        if ((1 << uVar9 & uVar7) == 0) {
          *(undefined1 *)((uint3)(uStack0004 & 0x3fff) + 0x108000) =
               *(undefined1 *)(uint3)*(ushort *)((int3)&kwp_ddli_e1_def + (uint3)(uVar9 << 2));
          cStack0000 = cStack0000 + '\x01';
          uVar7 = uStack0004;
          uStack0004 = uStack0004 + 1;
        }
        else {
          uVar7 = uVar9 * 4 + 0xe2d8;
          uVar3 = uStack0004 + 1;
          *(undefined1 *)((uint3)(uStack0004 & 0x3fff) + 0x108000) =
               *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar7 & 0x3fff) + 0x108000) + 0x1c0000);
          uVar2 = *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x108000);
          uVar7 = *(short *)((uint3)(uVar9 * 4 + 0xe2da & 0x3fff) + 0x108000) +
                  (ushort)(0xfffe < uVar2);
          uStack0004 = uStack0004 + 2;
          *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x108000) = *(undefined1 *)(uint3)(uVar2 + 1);
          cStack0000 = cStack0000 + '\x02';
        }
        uVar9 = (ushort)(byte)(bVar8 + 1);
      }
      kwp_resp_sid = 0x61;
      kwp_resp_ready = cStack0000 + '\x02';
      uVar9 = boot_mode_bits;
      boot_mode_bits = uVar9 | 0x80;
      kwp_ddli_e1_id = 0xe1;
      if (bVar8 != 0) {
        uVar9 = flags_fd16;
        flags_fd16 = uVar9 | 0x100;
      }
    }
    else if (bVar1 == 5) {
      kwp_resp_sid = 0x61;
      kwp_resp_ready = 2;
      uVar9 = boot_mode_bits;
      boot_mode_bits = uVar9 & 0xff7f;
      kwp_ddli_e1_id = 0;
      diag_capture_countdown = 0;
    }
    else {
      uVar7 = kwp_neg_resp(0x11);
    }
  }
  else {
    kwp_build_status_block();
    uVar4 = immo_integrity_flags;
    uVar5 = PSW;
    uVar7 = PSW;
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    uVar4 = immo_disabled_authorize;
    uVar5 = PSW;
    uVar9 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    uVar4 = immo_integrity_flags;
    uVar6 = PSW;
    uVar9 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    kwp_status_immo_byte =
         (byte)(((uVar7 & 0x40) >> 6) << 7) | (byte)uVar5 & 0x40 |
         (byte)(((uVar9 & 0x40) >> 6) << 5);
    bVar1 = kwp_tbl_idx;
    bVar8 = kwp_tbl_idx;
    kwp_rdli_emit_block(2,*(undefined2 *)((uint3)((ushort)bVar1 * 6) + 0x111844),
                        *(undefined1 *)((uint3)((ushort)bVar8 * 6) + 0x111842));
    kwp_resp_sid = 0x61;
    bVar1 = kwp_tbl_idx;
    uVar7 = (ushort)bVar1 * 6;
    kwp_resp_ready = *(char *)((uint3)uVar7 + 0x111842) + '\x02';
  }
  return uVar7;
}



//////// kwp_svc_ddli @ 122fa8  size 892
// callers: 

/* [high/b16] service 0x2C DynamicallyDefineLocalId (resp 0x6C): define identifier 0xE0 (by record)
   or 0xE1 (by memory list) */

ushort kwp_svc_ddli(void)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  undefined1 uVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  byte bVar8;
  bool bVar9;
  undefined2 local_12;
  ushort local_10;
  
  cVar5 = kwp_req_subfn;
  if (cVar5 == -0x20) {
    cVar5 = kwp_resp_ready;
    if ((cVar5 == '\t') && (cVar5 = kwp_resp_byte0, cVar5 == -0x30)) {
      bVar6 = kwp_resp_byte1;
      if ((((bVar6 < 5) && (cVar5 = kwp_resp_byte1, cVar5 != '\0')) &&
          (cVar5 = kwp_resp_byte2, cVar5 != '\0')) &&
         ((bVar6 = kwp_resp_byte2, bVar6 < 3 && (cVar5 = kwp_resp_byte3, cVar5 == '\0')))) {
        uVar7 = 0;
        do {
          local_10 = uVar7 * 6;
          cVar5 = kwp_req_subfn;
          if (*(char *)((uint3)local_10 + 0x111840) == cVar5) {
            uVar7 = uVar7 * 6 + 0x5841;
            cVar5 = kwp_session_permitted(*(undefined1 *)((uint3)(uVar7 & 0x3fff) + 0x108000));
            if (cVar5 == '\0') {
              uVar7 = kwp_neg_resp(0x11);
              return uVar7;
            }
            bVar6 = kwp_resp_byte4;
            local_10 = (ushort)bVar6;
            uVar4 = kwp_resp_byte5;
            bVar6 = kwp_resp_byte6;
            local_12 = CONCAT11(uVar4,bVar6);
            if (((bVar6 & 1) == 0) || (cVar5 = kwp_resp_byte2, cVar5 != '\x02')) {
              uVar4 = kwp_resp_byte2;
              cVar5 = kwp_check_mem_access(local_12,local_10,uVar4,1,1);
              if (cVar5 == '\0') {
                cVar5 = kwp_immo_access_check(*(undefined1 *)((uint3)(uVar7 & 0x3fff) + 0x108000));
                if (cVar5 == '\0') {
                  uVar7 = kwp_neg_resp(0x22);
                  return uVar7;
                }
                kwp_resp_sid = 0x6c;
                kwp_resp_ready = 2;
                cVar5 = kwp_resp_byte2;
                if (cVar5 == '\x02') {
                  cVar5 = kwp_resp_byte1;
                  bVar6 = kwp_ddli_e0_mode_mask;
                  kwp_ddli_e0_mode_mask = bVar6 | (byte)(1 << (ushort)(byte)(cVar5 - 1));
                }
                else {
                  cVar5 = kwp_resp_byte1;
                  bVar6 = kwp_ddli_e0_mode_mask;
                  kwp_ddli_e0_mode_mask = bVar6 & ~(byte)(1 << (ushort)(byte)(cVar5 - 1));
                }
                bVar6 = kwp_resp_byte1;
                (&kwp_ddli_e0_def)[(uint3)bVar6 * 2] = local_12;
                (&diag_counter_e6d2)[(uint3)bVar6 * 2] = local_10;
                return local_10;
              }
            }
            uVar7 = kwp_neg_resp(0x12);
            return uVar7;
          }
          uVar7 = (ushort)(byte)((char)uVar7 + 1);
        } while (uVar7 < 0x20);
      }
      else {
        local_10 = kwp_neg_resp(0x11);
      }
    }
    else {
      local_10 = kwp_neg_resp(0x12);
    }
  }
  else if (cVar5 == -0x1f) {
    cVar5 = kwp_resp_byte0;
    if (cVar5 == '\x03') {
      cVar5 = kwp_resp_ready;
      bVar6 = (byte)(cVar5 - 2U) / 6;
      if ((((bVar6 < 5) && (bVar6 != 0)) && ((byte)(cVar5 - 2U) % 6 == 0)) &&
         (uVar7 = flags_fd16, (uVar7 & 0x100) == 0)) {
        bVar9 = true;
        local_10 = 0;
        uVar7 = 0;
        while (bVar8 = (byte)uVar7, bVar8 < bVar6) {
          sVar3 = uVar7 * 6;
          cVar5 = kwp_ddli_e1_count;
          bVar2 = cVar5 + bVar8;
          if (((*(char *)((uint3)(sVar3 - 0x3e1U & 0x3fff) + 0x108000) != '\x03') ||
              ((ushort)*(byte *)((uint3)(sVar3 - 0x3e0U & 0x3fff) + 0x108000) != bVar2 + 1)) ||
             ((*(char *)((uint3)(sVar3 - 0x3dfU & 0x3fff) + 0x108000) == '\0' ||
              (2 < *(byte *)((uint3)(sVar3 - 0x3dfU & 0x3fff) + 0x108000))))) {
            local_10 = kwp_neg_resp(0x11);
            bVar9 = false;
            break;
          }
          local_10 = (ushort)*(byte *)((uint3)(sVar3 - 0x3deU & 0x3fff) + 0x108000);
          bVar1 = *(byte *)((uint3)(sVar3 - 0x3dcU & 0x3fff) + 0x108000);
          local_12 = CONCAT11(*(undefined1 *)((uint3)(sVar3 - 0x3ddU & 0x3fff) + 0x108000),bVar1);
          if ((((bVar1 & 1) != 0) &&
              (*(char *)((uint3)(sVar3 - 0x3dfU & 0x3fff) + 0x108000) == '\x02')) ||
             (cVar5 = kwp_check_mem_access
                                (local_12,local_10,
                                 *(undefined1 *)((uint3)(sVar3 - 0x3dfU & 0x3fff) + 0x108000),1,1),
             cVar5 != '\0')) {
            local_10 = kwp_neg_resp(0x12);
            bVar9 = false;
            break;
          }
          if (*(char *)((uint3)(sVar3 - 0x3dfU & 0x3fff) + 0x108000) == '\x02') {
            uVar7 = kwp_ddli_e1_mode_mask;
            kwp_ddli_e1_mode_mask = uVar7 | 1 << (ushort)bVar2;
          }
          else {
            uVar7 = kwp_ddli_e1_mode_mask;
            kwp_ddli_e1_mode_mask = uVar7 & ~(1 << (ushort)bVar2);
          }
          (&kwp_ddli_e1_def)[(uint3)bVar2 * 2] = local_12;
          (&DAT_00e2da)[(uint3)bVar2 * 2] = local_10;
          uVar7 = (ushort)(byte)(bVar8 + 1);
        }
        if (bVar9) {
          kwp_resp_sid = 0x6c;
          kwp_resp_ready = 2;
          cVar5 = kwp_ddli_e1_count;
          kwp_ddli_e1_count = cVar5 + bVar8;
          if (bVar6 == 4) {
            bVar6 = kwp_ddli_e1_count;
            local_10 = (ushort)bVar6;
            if (bVar6 != 0xc) {
              return local_10;
            }
          }
          uVar7 = flags_fd16;
          flags_fd16 = uVar7 | 0x100;
        }
      }
      else {
        local_10 = kwp_neg_resp(0x12);
      }
    }
    else if (cVar5 == '\x04') {
      cVar5 = kwp_resp_ready;
      if (cVar5 == '\x03') {
        kwp_resp_sid = 0x6c;
        kwp_resp_ready = 2;
        uVar7 = flags_fd16;
        flags_fd16 = uVar7 & 0xfeff;
        kwp_ddli_e1_count = 0;
        kwp_ddli_e1_mode_mask = 0;
        uVar7 = 0;
        do {
          local_10 = 0;
          *(undefined2 *)((int3)&kwp_ddli_e1_def + (uint3)(uVar7 << 2)) = 0;
          *(undefined2 *)((int3)&DAT_00e2da + (uint3)(uVar7 << 2)) = 0;
          bVar6 = (char)uVar7 + 1;
          uVar7 = (ushort)bVar6;
        } while (bVar6 < 0xc);
      }
      else {
        local_10 = kwp_neg_resp(0x12);
      }
    }
    else {
      local_10 = kwp_neg_resp(0x11);
    }
  }
  else {
    local_10 = kwp_neg_resp(0x12);
  }
  return local_10;
}



//////// kwp_svc_write_mem_by_addr @ 123324  size 226
// callers: 

/* [high/b16] service 0x3D WriteMemoryByAddress (resp 0x7D): access-check addr range then copy
   payload to memory */

void kwp_svc_write_mem_by_addr(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  byte bVar5;
  char cVar6;
  undefined2 local_4;
  
  cVar6 = kwp_resp_byte3;
  if (((cVar6 == '\0') || (bVar1 = kwp_resp_byte3, 6 < bVar1)) ||
     (cVar6 = kwp_req_subfn, cVar6 != '\0')) {
    kwp_neg_resp(0x12);
  }
  else {
    bVar1 = kwp_tbl_idx;
    cVar6 = kwp_session_permitted(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x1117f9));
    if (cVar6 == '\0') {
      kwp_neg_resp(0x11);
    }
    else {
      bVar1 = kwp_resp_byte3;
      bVar5 = kwp_resp_ready;
      if (bVar5 - 6 == (ushort)bVar1) {
        uVar2 = kwp_resp_byte0;
        uVar3 = kwp_resp_byte1;
        uVar4 = kwp_resp_byte2;
        local_4 = CONCAT11(uVar3,uVar4);
        uVar3 = kwp_resp_byte3;
        cVar6 = kwp_check_mem_access(local_4,uVar2,uVar3,1,0);
        if (cVar6 == '\0') {
          bVar1 = kwp_tbl_idx;
          cVar6 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x1117f9));
          if (cVar6 == '\0') {
            kwp_neg_resp(0x22);
          }
          else {
            uVar3 = kwp_resp_byte3;
            kwp_copy_resp_to_mem(6,local_4,uVar2,uVar3);
            kwp_resp_sid = 0x7d;
            kwp_resp_ready = 1;
          }
        }
        else {
          kwp_neg_resp(0x12);
        }
      }
      else {
        kwp_neg_resp(0x12);
      }
    }
  }
  return;
}



//////// kwp_svc_write_data_by_lid @ 123406  size 418
// callers: 

/* [high/b16] service 0x3B WriteDataByLocalId (resp 0x7B): LID 0x81 writes ECU-ID buffer F77A, else
   dispatch write record handler */

void kwp_svc_write_data_by_lid(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  byte bVar4;
  short sVar5;
  ushort uVar6;
  undefined2 uVar7;
  
  cVar3 = kwp_resp_ready;
  if (((cVar3 == '\x03') && (bVar1 = kwp_req_subfn, 0xcf < bVar1)) ||
     ((cVar3 = kwp_req_subfn, cVar3 == -0x7f && (cVar3 = kwp_resp_ready, cVar3 == '\x15')))) {
    kwp_tbl_idx = 0;
    do {
      bVar1 = kwp_tbl_idx;
      cVar3 = kwp_req_subfn;
      if (*(char *)((uint3)bVar1 * 8 + 0x111900) == cVar3) {
        cVar3 = kwp_req_subfn;
        if (cVar3 == -0x7f) {
          if (DAT_110123 == '\\') {
            kwp_neg_resp(0x22);
          }
          else {
            uVar6 = 0;
            do {
              (&diag_prog_id_buf)[uVar6] = (&kwp_resp_byte0)[uVar6];
              bVar1 = (char)uVar6 + 1;
              uVar6 = (ushort)bVar1;
            } while (bVar1 < 0x13);
            diag_prog_id_marker = 0x5c;
            uVar6 = flags_fd16;
            flags_fd16 = uVar6 | 0x20;
            kwp_resp_sid = 0x7b;
            kwp_resp_ready = 2;
          }
        }
        else {
          sVar5 = kwp_wdli_check_mode();
          if (sVar5 == 0) {
            bVar1 = kwp_tbl_idx;
            cVar3 = kwp_session_permitted(*(undefined1 *)((uint3)bVar1 * 8 + 0x111901));
            if (cVar3 == '\0') {
              kwp_neg_resp(0x11);
            }
            else {
              bVar4 = diag_immo_status_bits();
              bVar1 = kwp_tbl_idx;
              if ((bVar4 & *(byte *)((uint3)bVar1 * 8 + 0x111902)) == 0) {
                bVar1 = kwp_tbl_idx;
                cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)bVar1 * 8 + 0x111901));
                if (cVar3 == '\0') goto LAB_1234ea;
                uVar7 = 0;
              }
              else {
LAB_1234ea:
                uVar7 = 1;
              }
              uVar2 = kwp_resp_byte0;
              cVar3 = os_far_call(uVar2,uVar7);
              if (cVar3 == -1) {
                kwp_resp_sid = 0x7b;
                kwp_resp_ready = 2;
              }
              else if (cVar3 == -2) {
                kwp_neg_resp(0x12);
              }
              else if (cVar3 == -3) {
                kwp_neg_resp(0x11);
              }
              else if (cVar3 == -4) {
                kwp_neg_resp(0x22);
              }
              else {
                kwp_neg_resp(0x12);
              }
            }
          }
          else if (sVar5 == 1) {
            kwp_neg_resp(0x11);
          }
          else if (sVar5 == 2) {
            kwp_neg_resp(0x12);
          }
        }
        break;
      }
      cVar3 = kwp_tbl_idx;
      kwp_tbl_idx = cVar3 + '\x01';
      bVar1 = kwp_tbl_idx;
    } while (bVar1 < 2);
    bVar1 = kwp_tbl_idx;
    if (1 < bVar1) {
      kwp_neg_resp(0x11);
    }
  }
  else {
    kwp_neg_resp(0x12);
  }
  return;
}



//////// kwp_svc_clear_diag @ 1235a8  size 140
// callers: 

/* [high/b16] service 0x14 ClearDiagnosticInformation (resp 0x54): clears all (subfn 0xFF) or
   current DTCs via 138138/1381E0 */

void kwp_svc_clear_diag(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  cVar2 = kwp_resp_ready;
  if ((cVar2 != '\x03') ||
     (((cVar2 = kwp_req_subfn, cVar2 != -1 && (cVar2 = kwp_req_subfn, cVar2 != '\0')) ||
      (cVar2 = kwp_resp_byte0, cVar2 != '\0')))) {
    kwp_neg_resp(0x12);
    return;
  }
  bVar1 = kwp_tbl_idx;
  cVar2 = kwp_session_permitted(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x111841));
  if (cVar2 == '\0') {
    kwp_neg_resp(0x11);
    return;
  }
  uVar3 = diag_immo_status_bits();
  if ((uVar3 & 3) != 0) {
    kwp_neg_resp(0x22);
    return;
  }
  cVar2 = kwp_req_subfn;
  if (cVar2 == -1) {
    nvm_clear_group_misc(2);
  }
  else {
    uVar3 = boot_mode_bits;
    if ((uVar3 & 0x20) == 0) {
      dtc_clear_and_rebuild(0);
    }
  }
  kwp_resp_sid = 0x54;
  kwp_resp_ready = 3;
  return;
}



//////// kwp_svc_ecu_reset @ 123634  size 210
// callers: 

/* [high/b16] service 0x11 ECUReset (resp 0x51): dispatch reset record (table 0x111910, RIDs
   FF/80/82/83) via os_far_call */

void kwp_svc_ecu_reset(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  
  cVar2 = kwp_resp_ready;
  if ((cVar2 == '\x02') && (bVar1 = kwp_req_subfn, 0x7f < bVar1)) {
    kwp_tbl_idx = 0;
    do {
      bVar1 = kwp_tbl_idx;
      cVar2 = kwp_req_subfn;
      if (*(char *)((uint3)bVar1 * 8 + 0x111910) == cVar2) {
        cVar2 = kwp_session_permitted(*(undefined1 *)((uint3)bVar1 * 8 + 0x111911));
        if (cVar2 == '\0') {
          kwp_neg_resp(0x11);
        }
        else {
          bVar1 = kwp_tbl_idx;
          cVar2 = kwp_immo_access_check(*(undefined1 *)((uint3)bVar1 * 8 + 0x111911));
          if (cVar2 == '\0') {
            kwp_neg_resp(0x22);
          }
          else {
            bVar3 = diag_immo_status_bits();
            bVar1 = kwp_tbl_idx;
            if ((bVar3 & *(byte *)((uint3)bVar1 * 8 + 0x111912)) == 0) {
              os_far_call(0);
              kwp_resp_sid = 0x51;
              kwp_req_subfn = 0;
              kwp_resp_ready = 2;
            }
            else {
              kwp_neg_resp(0x22);
            }
          }
        }
        break;
      }
      cVar2 = kwp_tbl_idx;
      kwp_tbl_idx = cVar2 + '\x01';
      bVar1 = kwp_tbl_idx;
    } while (bVar1 < 4);
    bVar1 = kwp_tbl_idx;
    if (3 < bVar1) {
      kwp_neg_resp(0x11);
    }
  }
  else {
    kwp_neg_resp(0x12);
  }
  return;
}



//////// kwp_svc_start_routine @ 123706  size 272
// callers: 

/* [high/b16] service 0x31 StartRoutineByLocalId (resp 0x71): dispatch routine (table 0x111930, RIDs
   A0..A6) via os_far_call */

void kwp_svc_start_routine(void)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  undefined1 local_4 [2];
  
  bVar1 = kwp_req_subfn;
  if (bVar1 < 0xa0) {
    kwp_neg_resp(0x12);
  }
  else {
    kwp_tbl_idx = 0;
    do {
      bVar1 = kwp_tbl_idx;
      cVar4 = kwp_req_subfn;
      if (*(char *)((uint3)((ushort)bVar1 * 10) + 0x111930) == cVar4) {
        bVar1 = kwp_tbl_idx;
        bVar1 = *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111931);
        bVar3 = kwp_resp_ready;
        if (((bVar3 == (bVar1 & 0x7f)) &&
            ((cVar4 = kwp_resp_byte0, cVar4 == '\0' ||
             (((bVar1 & 0x80) != 0 && (cVar4 = kwp_resp_byte0, cVar4 == '\x01')))))) &&
           ((cVar4 = kwp_req_subfn, cVar4 != -0x5e ||
            ((cVar4 = kwp_resp_byte1, cVar4 == '\0' && (cVar4 = kwp_resp_byte2, cVar4 == '\0'))))))
        {
          bVar1 = kwp_tbl_idx;
          cVar4 = kwp_session_permitted(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111932));
          if (cVar4 == '\0') {
            kwp_neg_resp(0x11);
          }
          else {
            uVar2 = kwp_resp_byte0;
            cVar4 = os_far_call(uVar2,local_4);
            if (cVar4 == '\0') {
              kwp_neg_resp(local_4[0]);
            }
            else {
              kwp_resp_byte0 = local_4[0];
              kwp_resp_sid = 0x71;
              kwp_resp_ready = 3;
            }
          }
        }
        else {
          kwp_neg_resp(0x12);
        }
        break;
      }
      cVar4 = kwp_tbl_idx;
      kwp_tbl_idx = cVar4 + '\x01';
      bVar1 = kwp_tbl_idx;
    } while (bVar1 < 6);
    bVar1 = kwp_tbl_idx;
    if (5 < bVar1) {
      kwp_neg_resp(0x11);
    }
  }
  return;
}



//////// kwp_svc_stop_routine @ 123816  size 186
// callers: 

/* [high/b16] service 0x32 StopRoutineByLocalId (resp 0x72): dispatch stop-routine (table 0x11196C,
   RID A0) via os_far_call */

void kwp_svc_stop_routine(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  undefined1 local_4 [2];
  
  cVar3 = kwp_resp_ready;
  if ((cVar3 == '\x03') && (bVar1 = kwp_req_subfn, 0x9f < bVar1)) {
    kwp_tbl_idx = 0;
    do {
      bVar1 = kwp_tbl_idx;
      cVar3 = kwp_req_subfn;
      if (*(char *)((uint3)bVar1 * 8 + 0x11196c) == cVar3) {
        cVar3 = kwp_resp_byte0;
        if (cVar3 == '\0') {
          cVar3 = kwp_session_permitted(*(undefined1 *)((uint3)bVar1 * 8 + 0x11196d));
          if (cVar3 == '\0') {
            kwp_neg_resp(0x11);
          }
          else {
            uVar2 = kwp_resp_byte0;
            cVar3 = os_far_call(uVar2,local_4);
            if (cVar3 == '\0') {
              kwp_neg_resp(local_4[0]);
            }
            else {
              kwp_resp_byte0 = local_4[0];
              kwp_resp_sid = 0x72;
              kwp_resp_ready = 3;
            }
          }
        }
        else {
          kwp_neg_resp(0x12);
        }
        break;
      }
      cVar3 = kwp_tbl_idx;
      kwp_tbl_idx = cVar3 + '\x01';
      cVar3 = kwp_tbl_idx;
    } while (cVar3 == '\0');
    cVar3 = kwp_tbl_idx;
    if (cVar3 != '\0') {
      kwp_neg_resp(0x11);
    }
  }
  else {
    kwp_neg_resp(0x12);
  }
  return;
}



//////// kwp_svc_io_control @ 1238d0  size 456
// callers: 

/* [high/b16] service 0x30 InputOutputControlByLocalId (resp 0x70): take/return control of output
   via table 0x111974 (42 LIDs) */

void kwp_svc_io_control(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  char cVar4;
  short sVar5;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x1117f9));
  cVar4 = kwp_resp_ready;
  if (((cVar4 == '\x04') && (bVar1 = kwp_req_subfn, 0x7f < bVar1)) &&
     (((cVar4 = kwp_resp_byte0, cVar4 == '\0' ||
       ((cVar4 = kwp_resp_byte0, cVar4 == '\x11' && (cVar4 = kwp_resp_byte1, cVar4 == '\0')))) ||
      ((cVar4 = kwp_resp_byte0, cVar4 == '\x01' && (cVar4 = kwp_resp_byte1, cVar4 == '\0')))))) {
    kwp_tbl_idx = 0;
    do {
      bVar1 = kwp_tbl_idx;
      cVar4 = kwp_req_subfn;
      if (*(char *)((uint3)bVar1 * 4 + 0x111974) == cVar4) {
        bVar1 = kwp_tbl_idx;
        cVar4 = diag_act_validate_descriptor(*(undefined2 *)((uint3)bVar1 * 4 + 0x111976));
        if (cVar4 == '\0') {
          kwp_neg_resp(0x11);
        }
        else if (cVar3 == '\0') {
          kwp_neg_resp(0x22);
        }
        else {
          cVar4 = kwp_resp_byte0;
          if (cVar4 == '\0') {
            bVar1 = kwp_tbl_idx;
            uVar2 = kwp_resp_byte1;
            sVar5 = diag_act_start(*(undefined2 *)((uint3)bVar1 * 4 + 0x111976),uVar2);
            if (sVar5 == 2) {
              kwp_neg_resp(0x21);
            }
            else if (sVar5 == 1) {
              kwp_resp_sid = 0x70;
              kwp_resp_byte0 = 1;
              kwp_resp_ready = 3;
            }
            else if (sVar5 == 0) {
              kwp_neg_resp(0x22);
            }
            else {
              kwp_neg_resp(0x12);
            }
          }
          else if (cVar4 == '\x11') {
            bVar1 = kwp_tbl_idx;
            sVar5 = diag_act_stop_byid(*(undefined2 *)((uint3)bVar1 * 4 + 0x111976));
            if (sVar5 == 3) {
              kwp_neg_resp(0x12);
            }
            else if (sVar5 == 1) {
              kwp_resp_sid = 0x70;
              kwp_resp_byte0 = 0x11;
              kwp_resp_ready = 3;
            }
            else {
              kwp_neg_resp(0x12);
            }
          }
          else if (cVar4 == '\x01') {
            bVar1 = kwp_tbl_idx;
            sVar5 = diag_act_query(*(undefined2 *)((uint3)bVar1 * 4 + 0x111976));
            if (sVar5 == 5) {
              kwp_resp_sid = 0x70;
              kwp_resp_byte0 = 1;
              kwp_resp_ready = 3;
            }
            else if (sVar5 == 4) {
              kwp_resp_sid = 0x70;
              kwp_resp_byte0 = 2;
              kwp_resp_ready = 3;
            }
            else {
              kwp_neg_resp(0x12);
            }
          }
        }
        break;
      }
      cVar4 = kwp_tbl_idx;
      kwp_tbl_idx = cVar4 + '\x01';
      bVar1 = kwp_tbl_idx;
    } while (bVar1 < 0x2a);
    bVar1 = kwp_tbl_idx;
    if (0x29 < bVar1) {
      kwp_neg_resp(0x11);
    }
  }
  else {
    kwp_neg_resp(0x12);
  }
  return;
}



//////// kwp_routine_wdli81_stub @ 123a98  size 4
// callers: 

/* [med/b16] WriteDataByLocalId LID 0x81 record handler stub, returns 0 (LID 0x81 handled by inline
   ID path in 123406) */

undefined1 kwp_routine_wdli81_stub(void)

{
  return 0;
}



//////// kwp_routine_a0 @ 123a9c  size 178
// callers: 

/* [med/b16] RoutineControl RID 0xA0 start: actuator test, sets fdc6 bits 0-3; subfn 0/1 =
   activate/results */

char kwp_routine_a0(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111932));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111933)) == 0) {
      uVar2 = inj_diag_cut_mask;
      inj_diag_cut_mask = uVar2 | 1;
      uVar2 = inj_diag_cut_mask;
      inj_diag_cut_mask = uVar2 | 2;
      uVar2 = inj_diag_cut_mask;
      inj_diag_cut_mask = uVar2 | 4;
      uVar2 = inj_diag_cut_mask;
      inj_diag_cut_mask = uVar2 | 8;
      param_1 = '\x01';
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  else if (param_1 == '\x01') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111934)) == 0) {
      uVar2 = inj_diag_cut_mask;
      if (((((uVar2 & 1) == 0) || (uVar2 = inj_diag_cut_mask, (uVar2 & 2) == 0)) ||
          (uVar2 = inj_diag_cut_mask, (uVar2 & 4) == 0)) ||
         (uVar2 = inj_diag_cut_mask, (uVar2 & 8) == 0)) {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 2;
      }
      else {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
      }
      param_1 = '\x01';
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  return param_1;
}



//////// kwp_routine_a0_stop @ 123b4e  size 120
// callers: 

/* [med/b16] StopRoutine RID 0xA0: clear fdc6 bits 0-3 (end actuator test) */

ushort kwp_routine_a0_stop(ushort param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  
  if ((char)param_1 == '\0') {
    uVar2 = inj_diag_cut_mask;
    if (((((uVar2 & 1) == 0) || (uVar2 = inj_diag_cut_mask, (uVar2 & 2) == 0)) ||
        (uVar2 = inj_diag_cut_mask, (uVar2 & 4) == 0)) ||
       (uVar2 = inj_diag_cut_mask, (uVar2 & 8) == 0)) {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x12;
      param_1 = param_1 & 0xff00;
    }
    else {
      bVar1 = kwp_tbl_idx;
      param_1 = kwp_immo_access_check(*(undefined1 *)((uint3)bVar1 * 8 + 0x11196d),param_1);
      if ((char)param_1 == '\0') {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
        param_1 = param_1 & 0xff00;
      }
      else {
        bVar3 = diag_immo_status_bits();
        bVar1 = kwp_tbl_idx;
        if ((bVar3 & *(byte *)((uint3)bVar1 * 8 + 0x11196e)) == 0) {
          uVar2 = inj_diag_cut_mask;
          inj_diag_cut_mask = uVar2 & 0xfffe;
          uVar2 = inj_diag_cut_mask;
          inj_diag_cut_mask = uVar2 & 0xfffd;
          uVar2 = inj_diag_cut_mask;
          inj_diag_cut_mask = uVar2 & 0xfffb;
          uVar2 = inj_diag_cut_mask;
          inj_diag_cut_mask = uVar2 & 0xfff7;
          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0;
          param_1 = 1;
        }
        else {
          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
          param_1 = 0;
        }
      }
    }
  }
  return param_1;
}



//////// kwp_routine_a1 @ 123bc6  size 160
// callers: 

/* [med/b16] RoutineControl RID 0xA1 start: set fd1e bit 0x20 actuator, report active via fd1e */

char kwp_routine_a1(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111932));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111933)) == 0) {
      uVar2 = flags_fd1e;
      flags_fd1e = uVar2 | 0x20;
      param_1 = '\x01';
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  else if (param_1 == '\x01') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111934)) == 0) {
      uVar2 = flags_fd1e;
      if ((uVar2 & 0x20) == 0) {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 2;
      }
      else {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
      }
      param_1 = '\x01';
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  return param_1;
}



//////// kwp_routine_a3 @ 123c66  size 158
// callers: 

/* [med/b16] RoutineControl RID 0xA3 start: set fd16 bit 0x80 and call 138100(0) (output/test
   activation) */

char kwp_routine_a3(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111932));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111933)) == 0) {
      uVar2 = flags_fd16;
      flags_fd16 = uVar2 | 0x80;
      nvm_clear_group_a_full(0);
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 2;
      param_1 = '\x01';
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  else if (param_1 == '\x01') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111934)) == 0) {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 2;
      param_1 = '\x01';
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  return param_1;
}



//////// kwp_routine_a4 @ 123d04  size 190
// callers: 

/* [med/b16] RoutineControl RID 0xA4 start: requires crank sync; set fd16 bit 0x4000 unless 0x400
   busy */

char kwp_routine_a4(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  if (sync_phase_source == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x11;
    param_1 = '\0';
  }
  else {
    bVar1 = kwp_tbl_idx;
    cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111932));
    if (cVar3 == '\0') {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
    else if (param_1 == '\0') {
      bVar4 = diag_immo_status_bits();
      bVar1 = kwp_tbl_idx;
      if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111933)) == 0) {
        uVar2 = flags_fd16;
        if ((uVar2 & 0x400) == 0) {
          uVar2 = flags_fd16;
          flags_fd16 = uVar2 | 0x4000;
          param_1 = '\x01';
          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
        }
        else {
          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x21;
          param_1 = '\0';
        }
      }
      else {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
        param_1 = '\0';
      }
    }
    else if (param_1 == '\x01') {
      bVar4 = diag_immo_status_bits();
      bVar1 = kwp_tbl_idx;
      if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111934)) == 0) {
        uVar2 = flags_fd16;
        if ((uVar2 & 0x400) == 0) {
          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 2;
        }
        else {
          *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
        }
        param_1 = '\x01';
      }
      else {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
        param_1 = '\0';
      }
    }
  }
  return param_1;
}



//////// kwp_routine_a2 @ 123dc2  size 174
// callers: 

/* [med/b16] RoutineControl RID 0xA2 start: set fd16 bit 0x8, feedback read from fd74 bit 0x8 */

char kwp_routine_a2(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111932));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111933)) == 0) {
      uVar2 = flags_fd16;
      if ((uVar2 & 8) == 0) {
        uVar2 = flags_fd16;
        flags_fd16 = uVar2 | 8;
        param_1 = '\x01';
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
      }
      else {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x21;
        param_1 = '\0';
      }
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  else if (param_1 == '\x01') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111934)) == 0) {
      uVar2 = diag_flags_fd74;
      if ((uVar2 & 8) == 0) {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 2;
      }
      else {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
      }
      param_1 = '\x01';
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  return param_1;
}



//////// kwp_routine_a6 @ 123e70  size 180
// callers: 

/* [med/b16] RoutineControl RID 0xA6 start: set fd16 bit 0x10, clear high nibble of f730 */

char kwp_routine_a6(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111932));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111933)) == 0) {
      uVar2 = flags_fd16;
      if ((uVar2 & 0x10) == 0) {
        uVar2 = flags_fd16;
        flags_fd16 = uVar2 | 0x10;
        bVar1 = out_enable_nibble;
        out_enable_nibble = bVar1 & 0xf;
        param_1 = '\x01';
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
      }
      else {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x21;
        param_1 = '\0';
      }
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  else if (param_1 == '\x01') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111934)) == 0) {
      uVar2 = flags_fd16;
      if ((uVar2 & 0x10) == 0) {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 2;
      }
      else {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 1;
      }
      param_1 = '\x01';
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
  }
  return param_1;
}



//////// kwp_build_status_block @ 123f24  size 532
// callers: 122d1e

/* [med/b16] assemble 17-byte measurement/fault status block E089..E099 from DTC debounce/fault
   state for RDLI default LID */

void kwp_build_status_block(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  short sVar5;
  
  sVar5 = can_tx_err_state;
  cVar3 = diag_dbnc_blk;
  bVar2 = can_fault_age_bus;
  kwp_status_block = (sVar5 != 0) << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  cVar4 = DAT_00f6b0;
  cVar3 = DAT_00f6a5;
  bVar2 = can_lamp_latch_b;
  DAT_00e08a = (cVar4 != 'd') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  DAT_00e08b = 0;
  bVar2 = can_node_lost_bits_a;
  if ((bVar2 & 2) == 0) {
    uVar1 = kwp_status_defaults;
    DAT_00e08c = uVar1;
  }
  else {
    cVar4 = DAT_00f6ac;
    cVar3 = DAT_00f6a7;
    bVar2 = DAT_00e637;
    DAT_00e08c = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  bVar2 = can_node_lost_bits_a;
  if ((bVar2 & 4) == 0) {
    uVar1 = DAT_00e0d3;
    DAT_00e08d = uVar1;
  }
  else {
    cVar4 = DAT_00f6af;
    cVar3 = DAT_00f6aa;
    bVar2 = DAT_00e63a;
    DAT_00e08d = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  bVar2 = can_node_lost_bits_a;
  if ((bVar2 & 8) == 0) {
    uVar1 = DAT_00e0d4;
    DAT_00e08e = uVar1;
  }
  else {
    cVar4 = DAT_00f6ad;
    cVar3 = DAT_00f6a8;
    bVar2 = DAT_00e638;
    DAT_00e08e = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  bVar2 = can_node_lost_bits_a;
  if ((bVar2 & 0x10) == 0) {
    uVar1 = DAT_00e0d5;
    DAT_00e08f = uVar1;
  }
  else {
    cVar4 = DAT_00f6ae;
    cVar3 = DAT_00f6a9;
    bVar2 = DAT_00e639;
    DAT_00e08f = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  uVar1 = DAT_00e0d6;
  DAT_00e090 = uVar1;
  uVar1 = DAT_00e0d7;
  DAT_00e091 = uVar1;
  uVar1 = DAT_00e0d8;
  DAT_00e092 = uVar1;
  bVar2 = can_node_lost_bits_b;
  if ((bVar2 & 1) == 0) {
    uVar1 = DAT_00e0d9;
    DAT_00e093 = uVar1;
  }
  else {
    cVar4 = DAT_00f6ab;
    cVar3 = DAT_00f6a6;
    bVar2 = can_lamp_latch_arr;
    DAT_00e093 = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  uVar1 = DAT_00e0da;
  DAT_00e094 = uVar1;
  uVar1 = DAT_00e0db;
  DAT_00e095 = uVar1;
  uVar1 = DAT_00e0dc;
  DAT_00e096 = uVar1;
  uVar1 = DAT_00e0dd;
  DAT_00e097 = uVar1;
  uVar1 = DAT_00e0de;
  DAT_00e098 = uVar1;
  uVar1 = DAT_00e0df;
  DAT_00e099 = uVar1;
  return;
}


