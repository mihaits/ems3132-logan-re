
//////// ign_altmode_reset_trampoline1 @ 13c02c  size 6
// callers: 12c90c

/* [high/b35] trampoline -> ign_altmode_reset (reset list 12c90c) */

void ign_altmode_reset_trampoline1(void)

{
  ign_altmode_reset();
  return;
}



//////// ign_altmode_reset_trampoline2 @ 13c032  size 6
// callers: 12c7c0

/* [high/b35] trampoline -> ign_altmode_reset (reset list 12c7c0) */

void ign_altmode_reset_trampoline2(void)

{
  ign_altmode_reset();
  return;
}



//////// ign_altmode_reset_trampoline3 @ 13c038  size 6
// callers: 12c9d6

/* [high/b35] trampoline -> ign_altmode_reset (reset list 12c9d6) */

void ign_altmode_reset_trampoline3(void)

{
  ign_altmode_reset();
  return;
}



//////// ign_altmode_switch @ 13c03e  size 288
// callers: 13895c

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
  
  if ((ign_altmode_enable & 1) == 0) {
    uVar3 = DAT_00fd50;
    DAT_00fd50 = uVar3 & 0xf7ff;
    ign_altmode_timer = 0;
    uVar3 = DAT_00fd72;
    DAT_00fd72 = uVar3 & 0xf7ff;
    uVar3 = DAT_00fd50;
    DAT_00fd50 = uVar3 & 0xfdff;
    uVar3 = DAT_00fd50;
    DAT_00fd50 = uVar3 & 0xfeff;
    uVar3 = DAT_00fd50;
    DAT_00fd50 = uVar3 & 0xfbff;
  }
  else {
    uVar5 = load_baro_inv;
    uVar4 = lib_sub_u8_floor0(0xff,uVar5);
    uVar5 = sens_map;
    uVar5 = lib_div_u16_q8(uVar5,uVar4);
    ign_altmode_load = uVar5;
    lib_axis_search_u8_y(0x5adb,uVar5);
    uVar2 = crank_rpm_x8;
    lib_axis_search_u16_x((short)&ign_altmode_rpm_axis,uVar2);
    bVar6 = lib_interp2d_u8((short)&ign_altmode_enable_map);
    uVar3 = DAT_00fd50;
    if ((uVar3 & 0x800) == 0) {
      uVar3 = fuel_cut_flags;
      if (((((uVar3 & 0x2000) != 0) && (bVar1 = sens_coolant, ign_altmode_params < bVar1)) &&
          (uVar3 = DAT_00fd50, (uVar3 & 1) == 0)) &&
         ((uVar3 = adc_batt_filt, ign_altmode_batt_min < uVar3 && (DAT_10a2f7 < bVar6)))) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x800;
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x400;
        ign_altmode_timer = 0;
      }
    }
    else {
      bVar1 = sens_coolant;
      if (((bVar1 < ign_altmode_params) || (uVar3 = adc_batt_filt, uVar3 < ign_altmode_batt_min)) ||
         ((uVar3 = DAT_00fd50, (uVar3 & 1) != 0 || (bVar6 < DAT_10a2f8)))) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xf7ff;
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x400;
        ign_altmode_timer = 0;
      }
    }
    uVar3 = DAT_00fd50;
    if ((uVar3 & 0x800) == 0) {
      bVar6 = ign_altmode_timer;
      if (DAT_10a2f1 < bVar6) {
        uVar3 = DAT_00fd72;
        DAT_00fd72 = uVar3 & 0xf7ff;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a2f2 < bVar6) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xfeff;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a2f3 < bVar6) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xfdff;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a2f9 < bVar6) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xfbff;
      }
    }
    else {
      bVar6 = ign_altmode_timer;
      if (DAT_10a2f4 < bVar6) {
        uVar3 = DAT_00fd72;
        DAT_00fd72 = uVar3 | 0x800;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a2f5 < bVar6) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x100;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a2f6 < bVar6) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x200;
      }
      bVar6 = ign_altmode_timer;
      if (DAT_10a2fa < bVar6) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xfbff;
      }
    }
  }
  out_altmode_p73();
  return;
}



//////// ign_altmode_timer_tick @ 13c15e  size 16
// callers: 13866a

/* [high/b35] E290 += 1 (saturating) */

void ign_altmode_timer_tick(void)

{
  undefined1 uVar1;
  
  uVar1 = ign_altmode_timer;
  uVar1 = lib_add_u8_sat(uVar1,1);
  ign_altmode_timer = uVar1;
  return;
}



//////// ign_altmode_reset @ 13c16e  size 20
// callers: 13c02c 13c032 13c038

/* [high/ignition] clears FD50.8/9/A/B, FD72.B, E290 */

void ign_altmode_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xfbff;
  ign_altmode_timer = 0;
  out_altmode_p73();
  return;
}



//////// vss_aux_chan_enable @ 13c182  size 74
// callers: 12c7c0

/* [med/b36] enable aux-speed capture channel (CC4/20/30) at power-on, gated by ac_option_bits.0 */

byte vss_aux_chan_enable(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  
  if (((ac_option_bits & 1) == 0) || (uVar2 = lib_axis_clip_flags, (uVar2 & 4) != 0)) {
    uVar2 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar2 & 0xfffd;
    bVar4 = ac_option_bits & 1;
    if (bVar4 == 0) {
      uVar2 = DAT_00fdd6;
      DAT_00fdd6 = uVar2 & 0xfff7;
      freqcap_cc20_stop();
      uVar2 = DAT_00fdd6;
      DAT_00fdd6 = uVar2 & 0xffef;
      freqcap_cc4_stop();
      uVar2 = DAT_00fdd6;
      DAT_00fdd6 = uVar2 & 0xfffb;
      bVar4 = freqcap_cc30_stop();
      uVar2 = lib_axis_clip_flags;
      lib_axis_clip_flags = uVar2 & 0xfffb;
    }
  }
  else {
    vss_aux_detect_reset();
    freqcap_cc20_stop();
    freqcap_cc4_stop();
    bVar4 = freqcap_cc30_stop();
  }
  uVar1 = DAT_00fd50;
  uVar3 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0xbfff | ((uVar3 & 8) >> 3) << 0xe;
  uVar1 = DAT_00fd50;
  uVar3 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0x7fff | ((uVar3 & 0x10) >> 4) << 0xf;
  uVar1 = DAT_00fd50;
  uVar3 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0xdfff | ((uVar3 & 4) >> 2) << 0xd;
  return bVar4;
}



//////// vss_aux_init @ 13c1cc  size 144
// callers: 12c90c

/* [med/b36] init aux-speed detection state and select active capture channel from FDD6 bits */

void vss_aux_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  
  uVar1 = crank_freq_ring_idx;
  vss_aux_ring_rd_idx = uVar1;
  vss_aux_period_prev = 0xffff;
  vss_aux_period = 0xffff;
  vss_aux_period_var = 0;
  vss_aux_var_filt = 0;
  vss_aux_sample_timer = 0;
  vss_aux_var_fault_timer = 0;
  uVar2 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar2 & 0xffef;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0xefff;
  uVar2 = DAT_00fdd6;
  uVar4 = DAT_00fdd6;
  uVar5 = DAT_00fdd6;
  bVar6 = (byte)(((uVar2 & 8) >> 3) << 2) | (byte)(((uVar4 & 0x10) >> 4) << 1) |
          (byte)((uVar5 & 4) >> 2);
  freqcap_cc4_stop();
  freqcap_cc20_stop();
  freqcap_cc30_stop();
  if (bVar6 == 1) {
    freqcap_cc30_start();
  }
  else if (bVar6 == 2) {
    freqcap_cc4_start();
  }
  else if (bVar6 == 4) {
    freqcap_cc20_start();
  }
  else {
    bVar6 = 0;
    uVar2 = DAT_00fdd6;
    DAT_00fdd6 = uVar2 & 0xfff7;
    uVar2 = DAT_00fdd6;
    DAT_00fdd6 = uVar2 & 0xffef;
    uVar2 = DAT_00fdd6;
    DAT_00fdd6 = uVar2 & 0xfffb;
  }
  if (bVar6 == 0) {
    uVar2 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar2 & 0xfffb;
  }
  else {
    uVar2 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar2 | 4;
  }
  uVar3 = DAT_00fd50;
  uVar4 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0xbfff | ((uVar4 & 8) >> 3) << 0xe;
  uVar3 = DAT_00fd50;
  uVar4 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0x7fff | ((uVar4 & 0x10) >> 4) << 0xf;
  uVar3 = DAT_00fd50;
  uVar4 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0xdfff | ((uVar4 & 4) >> 2) << 0xd;
  return;
}



//////// vss_aux_disable @ 13c25c  size 50
// callers: 1382c8

/* [med/b36] disable all three aux-speed capture channels (shutdown list) */

ushort vss_aux_disable(undefined2 param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = DAT_00fdd6;
  DAT_00fdd6 = uVar4 & 0xfffb;
  uVar4 = DAT_00fdd6;
  DAT_00fdd6 = uVar4 & 0xffef;
  uVar4 = DAT_00fdd6;
  DAT_00fdd6 = uVar4 & 0xfff7;
  uVar4 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar4 & 0xfffb;
  freqcap_cc4_stop(param_1);
  freqcap_cc20_stop();
  freqcap_cc30_stop();
  uVar4 = ac_option_bits & 1;
  if ((ac_option_bits & 1) != 0) {
    uVar4 = vss_aux_detect_reset();
  }
  uVar1 = DAT_00fd50;
  uVar3 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0xbfff | ((uVar3 & 8) >> 3) << 0xe;
  uVar1 = DAT_00fd50;
  uVar3 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0x7fff | ((uVar3 & 0x10) >> 4) << 0xf;
  uVar1 = DAT_00fd50;
  uVar3 = DAT_00fdd6;
  uVar2 = DAT_00fd50;
  DAT_00fd50 = uVar2 & 0xdfff | ((uVar3 & 4) >> 2) << 0xd;
  return uVar4;
}



//////// vss_aux_scan_task @ 13c28e  size 154
// callers: 1389b0

/* [med/b36] 100 ms driver that steps the aux-speed channel-detection state machine */

void vss_aux_scan_task(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = lib_axis_clip_flags;
  if ((uVar3 & 2) != 0) {
    uVar3 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar3 & 0xfffe;
    uVar3 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar3 & 0xfff7;
    cVar1 = vss_aux_chan_idx;
    if (cVar1 == '\0') {
      cVar1 = vss_aux_chan_active;
      if (cVar1 != '\0') {
        freqcap_cc30_start();
        vss_aux_chan_active = 0;
      }
      vss_aux_plausibility();
      uVar2 = DAT_00fdd6;
      uVar3 = lib_axis_clip_flags;
      uVar4 = DAT_00fdd6;
      DAT_00fdd6 = uVar4 & 0xfffb | (uVar3 & 1) << 2;
      uVar3 = lib_axis_clip_flags;
      if ((uVar3 & 8) != 0) {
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
      uVar2 = DAT_00fdd6;
      uVar3 = lib_axis_clip_flags;
      uVar4 = DAT_00fdd6;
      DAT_00fdd6 = uVar4 & 0xfff7 | (uVar3 & 1) << 3;
      uVar3 = lib_axis_clip_flags;
      if ((uVar3 & 8) != 0) {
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
      uVar2 = DAT_00fdd6;
      uVar3 = lib_axis_clip_flags;
      uVar4 = DAT_00fdd6;
      DAT_00fdd6 = uVar4 & 0xffef | (uVar3 & 1) << 4;
      uVar3 = lib_axis_clip_flags;
      if ((uVar3 & 8) != 0) {
        freqcap_cc4_stop();
      }
    }
    else {
      vss_aux_chan_idx = 0;
      vss_aux_settle_cnt = 0;
      vss_aux_chan_active = 0xff;
    }
  }
  uVar2 = DAT_00fd50;
  uVar4 = DAT_00fdd6;
  uVar3 = DAT_00fd50;
  DAT_00fd50 = uVar3 & 0xbfff | ((uVar4 & 8) >> 3) << 0xe;
  uVar2 = DAT_00fd50;
  uVar4 = DAT_00fdd6;
  uVar3 = DAT_00fd50;
  DAT_00fd50 = uVar3 & 0x7fff | ((uVar4 & 0x10) >> 4) << 0xf;
  uVar2 = DAT_00fd50;
  uVar4 = DAT_00fdd6;
  uVar3 = DAT_00fd50;
  DAT_00fd50 = uVar3 & 0xdfff | ((uVar4 & 4) >> 2) << 0xd;
  return;
}



//////// vss_aux_signal_monitor @ 13c328  size 520
// callers: 138802

/* [med/b36] 8 ms: process captured aux-speed periods, compute variation, set/clear DTC 0xB */

void vss_aux_signal_monitor(void)

{
  char cVar1;
  byte bVar2;
  char cVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined4 uVar8;
  
  uVar6 = lib_axis_clip_flags;
  if ((uVar6 & 4) != 0) {
    while( true ) {
      cVar1 = vss_aux_ring_rd_idx;
      cVar3 = crank_freq_ring_idx;
      if (cVar1 == cVar3) break;
      cVar1 = vss_aux_sample_timer;
      if (cVar1 == '\0') {
        vss_aux_period = 0xffff;
        cVar1 = vss_aux_ring_rd_idx;
        vss_aux_ring_rd_idx = cVar1 + '\x01';
        vss_aux_var_filt = 0;
        vss_aux_timer1 = vss_aux_timer1_reload;
      }
      else {
        uVar5 = vss_aux_period;
        vss_aux_period_prev = uVar5;
        bVar2 = vss_aux_ring_rd_idx;
        cVar1 = vss_aux_ring_rd_idx;
        vss_aux_ring_rd_idx = cVar1 + '\x01';
        vss_aux_period = *(undefined2 *)(&crank_freq_ring + (uint3)bVar2 * 2);
      }
      bVar2 = vss_aux_ring_rd_idx;
      vss_aux_ring_rd_idx = bVar2 & 7;
      vss_aux_sample_timer = 0x1f;
      uVar6 = DAT_00fd90;
      if (((uVar6 & 0x80) == 0) && (bVar2 = vss_speed, vss_aux_speed_enable < bVar2)) {
        cVar1 = vss_aux_timer1;
        if (cVar1 == '\0') {
          uVar6 = vss_aux_period;
          if ((ushort)vss_aux_period_max < uVar6) {
            cVar1 = vss_aux_timer2;
            if (cVar1 == '\0') {
              uVar6 = lib_axis_clip_flags;
              lib_axis_clip_flags = uVar6 | 0x10;
              dtc2_set_clear_fault(1,0xb,0);
              vss_aux_period = 0xffff;
              vss_aux_timer2 = vss_aux_timer2_reload;
            }
          }
          else {
            uVar6 = lib_axis_clip_flags;
            lib_axis_clip_flags = uVar6 & 0xffef;
            dtc2_set_clear_fault(0,0xb,0);
            vss_aux_timer2 = vss_aux_timer2_reload;
          }
        }
        else {
          vss_aux_timer2 = vss_aux_timer2_reload;
        }
      }
      else {
        uVar6 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar6 & 0xffef;
        dtc2_set_clear_fault(0,0xb,0);
        vss_aux_timer1 = vss_aux_timer1_reload;
        vss_aux_timer2 = vss_aux_timer2_reload;
      }
      uVar6 = DAT_00fd90;
      if ((uVar6 & 0x10) == 0) {
        uVar6 = vss_aux_period_prev;
        if ((uVar6 < vss_aux_var_enable) && (uVar7 = vss_aux_period, uVar7 < vss_aux_var_enable)) {
          lib_absdiff_u16(uVar7,uVar6);
          uVar8 = lib_mul32();
          uVar5 = vss_aux_period_prev;
          uVar4 = lib_div_u32_u16_sat((short)uVar8,(short)((uint)uVar8 >> 0x10),uVar5);
          vss_aux_period_var = uVar4;
          uVar5 = vss_aux_var_filt;
          uVar5 = lib_lerp_u16(uVar5,uVar4,(ushort)vss_aux_var_filter_k << 8);
          vss_aux_var_filt = uVar5;
        }
        else {
          vss_aux_var_filt = 0;
          uVar6 = DAT_00fd50;
          DAT_00fd50 = uVar6 & 0xefff;
        }
        bVar2 = vss_speed;
        uVar6 = (ushort)bVar2 * 3 - 0x1e;
        if ((short)uVar6 < 0x100) {
          if ((short)uVar6 < 0) {
            uVar6 = 0;
          }
        }
        else {
          uVar6 = 0xff;
        }
        vss_aux_speed_index = (char)uVar6;
        lib_axis_search_u8_x(0x5ae5,uVar6 & 0xff);
        bVar2 = vss_speed;
        if (vss_aux_var_speed_min < bVar2) {
          uVar7 = lib_interp1d_u16(0x2f40);
          uVar6 = vss_aux_var_filt;
          if (uVar6 <= uVar7) goto LAB_13c4aa;
          uVar6 = DAT_00fd50;
          DAT_00fd50 = uVar6 | 0x1000;
          vss_aux_var_fault_timer = vss_aux_var_fault_reload;
        }
        else {
LAB_13c4aa:
          cVar1 = vss_aux_var_fault_timer;
          if (cVar1 == '\0') {
            uVar6 = DAT_00fd50;
            DAT_00fd50 = uVar6 & 0xefff;
          }
        }
      }
      else {
        vss_aux_var_filt = 0;
        uVar6 = DAT_00fd50;
        DAT_00fd50 = uVar6 & 0xefff;
      }
    }
    cVar1 = vss_aux_sample_timer;
    if (cVar1 == '\0') {
      vss_aux_period = 0xffff;
      uVar6 = DAT_00fd50;
      DAT_00fd50 = uVar6 & 0xefff;
      uVar6 = DAT_00fd90;
      if (((uVar6 & 0x80) == 0) && (bVar2 = vss_speed, vss_aux_speed_enable < bVar2)) {
        cVar1 = vss_aux_timer1;
        if (cVar1 == '\0') {
          cVar1 = vss_aux_timer2;
          if (cVar1 == '\0') {
            uVar6 = lib_axis_clip_flags;
            lib_axis_clip_flags = uVar6 | 0x10;
            dtc2_set_clear_fault(1,0xb,0);
            vss_aux_timer2 = vss_aux_timer2_reload;
          }
        }
        else {
          vss_aux_timer2 = vss_aux_timer2_reload;
        }
      }
      else {
        uVar6 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar6 & 0xffef;
        dtc2_set_clear_fault(0,0xb,0);
        vss_aux_timer1 = vss_aux_timer1_reload;
        vss_aux_timer2 = vss_aux_timer2_reload;
      }
    }
  }
  return;
}



//////// vss_aux_plausibility @ 13c530  size 260
// callers: 13c28e

/* [med/b36] correlate aux-input period against CC6 vehicle-speed period to lock a channel */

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
  if ((((bVar4 < 5) || (uVar3 = DAT_00fd90, (uVar3 & 0x80) != 0)) ||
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
          uVar3 = lib_axis_clip_flags;
          lib_axis_clip_flags = uVar3 | 4;
          uVar3 = lib_axis_clip_flags;
          lib_axis_clip_flags = uVar3 | 1;
          uVar3 = lib_axis_clip_flags;
          lib_axis_clip_flags = uVar3 & 0xfffd;
        }
      }
    }
    else {
      uVar5 = vss_aux_chan_idx;
      uVar5 = lib_add_u8_sat(uVar5,1);
      vss_aux_chan_idx = uVar5;
      vss_aux_settle_cnt = 0;
      vss_aux_match_cnt = 0;
      uVar3 = lib_axis_clip_flags;
      lib_axis_clip_flags = uVar3 | 8;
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



//////// vss_aux_detect_reset @ 13c634  size 28
// callers: 13c25c 13c182

/* [high/b36] reset aux-speed detection min/max and sample counters */

void vss_aux_detect_reset(void)

{
  ushort uVar1;
  
  uVar1 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar1 | 2;
  vss_aux_chan_idx = 0;
  vss_aux_settle_cnt = 0;
  vss_aux_match_cnt = 0;
  vss_aux_ratio_min = 0xff;
  vss_aux_ratio_max = 0;
  vss_aux_chan_active = 0xff;
  return;
}



//////// idle_aux_load_clear_a @ 13c650  size 6
// callers: 12c7c0

/* [high/b36] wrapper: clear idle aux-load air (E588) */

void idle_aux_load_clear_a(void)

{
  idle_aux_load_clear();
  return;
}



//////// idle_aux_load_clear_b @ 13c656  size 6
// callers: 12c8a2

/* [high/b36] wrapper: clear idle aux-load air (E588) */

void idle_aux_load_clear_b(void)

{
  idle_aux_load_clear();
  return;
}



//////// os_nop_stub_13c65c @ 13c65c  size 2
// callers: 12c90c

/* [high/b36] empty stub (single RET), placeholder in init list */

void os_nop_stub_13c65c(void)

{
  return;
}



//////// idle_aux_load_clear_c @ 13c65e  size 6
// callers: 12c9d6

/* [high/b36] wrapper: clear idle aux-load air (E588) */

void idle_aux_load_clear_c(void)

{
  idle_aux_load_clear();
  return;
}



//////// idle_aux_load_reset @ 13c664  size 4
// callers: 1382c8

/* [med/b36] clear FDD6.5 (idle aux-load request flag) */

void idle_aux_load_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdd6;
  DAT_00fdd6 = uVar1 & 0xffdf;
  return;
}



//////// idle_aux_load_input @ 13c668  size 50
// callers: 1388cc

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
    uVar1 = DAT_00fd24;
    if ((uVar1 & 4) == 0) {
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
    DAT_00fdd6 = uVar1 | 0x20;
  }
  uVar3 = status_fd7a;
  uVar2 = DAT_00fdd6;
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xffbf | ((uVar2 & 0x20) >> 5) << 6;
  return;
}



//////// idle_aux_load_clear @ 13c69a  size 6
// callers: 13c656 13c650 13c65e

/* [high/b36] set idle aux-load air term E588 = 0 */

void idle_aux_load_clear(void)

{
  idle_aux_load_air = 0;
  return;
}



//////// diag_capture_180deg @ 13c6a0  size 72
// callers: 13870c 13866a

/* [med/b36] per-cylinder calibratable RAM-capture driver (180 deg task); dormant, cal lists empty
    */

ushort diag_capture_180deg(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar5 = cfg_opt_033d & 1;
  if ((cfg_opt_033d & 1) == 0) {
    bVar2 = crank_cyl_seg;
    uVar3 = crank_cyl_seg;
    uVar5 = diag_capture_walk((ushort)bVar2 * 0x52 + 0x5e,uVar3);
  }
  else {
    uVar4 = inj_seq_flags;
    if (((uVar4 & 0x800) != 0) && (uVar4 = inj_seq_flags, (uVar4 & 0x1000) == 0)) {
      diag_capture_walk(0x1a6,0x10);
      sVar1 = diag_capture_countdown;
      if (sVar1 != 0) {
        diag_capture_countdown = sVar1 - 1U;
        return sVar1 - 1U;
      }
      uVar5 = 0;
    }
  }
  return uVar5;
}



//////// diag_capture_4ms @ 13c6e8  size 108
// callers: 138780

/* [med/b36] 4 ms calibratable RAM-capture driver; writes status byte 0xC000 when all lists empty */

short diag_capture_4ms(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  if ((cfg_opt_033d & 1) == 0) {
    diag_capture_walk(0x1a6,0x10);
  }
  else {
    uVar1 = DAT_00fd10;
    uVar2 = DAT_00fd10;
    DAT_00fd10 = uVar2 & 0xfffb | ((uVar1 & 4) >> 2 ^ 1) << 2;
    uVar1 = inj_seq_flags;
    if ((((uVar1 & 0x800) == 0) && (uVar1 = DAT_00fd10, (uVar1 & 4) != 0)) &&
       (uVar1 = inj_seq_flags, (uVar1 & 0x1000) == 0)) {
      diag_capture_walk(0x1a6,0x10);
      sVar3 = diag_capture_countdown;
      if (sVar3 != 0) {
        diag_capture_countdown = sVar3 + -1;
      }
    }
  }
  sVar3 = cal_override_list_0;
  if ((((cal_override_list_0 == 0) && (cal_override_list_1 == 0)) &&
      ((cal_override_list_2 == 0 && ((cal_override_list_3 == 0 && (cal_override_list_4 == 0)))))) &&
     (cal_override_list_5 == 0)) {
    diag_capture_status = 0x10;
    sVar3 = 0x10;
  }
  return sVar3;
}



//////// diag_capture_block6 @ 13c754  size 14
// callers: 

/* [high/b36] dead code (no callers): walks capture descriptor list at cal 0x1f8 */

void diag_capture_block6(void)

{
  diag_capture_walk(0x1f8,0x20);
  return;
}



//////// diag_capture_walk @ 13c762  size 50
// callers: 13c6e8 13c6a0 13c754

/* [med/b36] walk a cal descriptor list, copy each referenced RAM byte into the cal mirror, set
   status */

void diag_capture_walk(ushort param_1,undefined1 param_2)

{
  ushort uVar1;
  short sVar2;
  
  sVar2 = *(short *)((uint3)(param_1 & 0x3fff) + 0x108000);
  if (sVar2 != 0) {
    for (; param_1 = param_1 + 2, sVar2 != 0; sVar2 = sVar2 + -1) {
      uVar1 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x108000);
      if (0xdfff < uVar1) {
        *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000);
      }
    }
    diag_capture_status = param_2;
  }
  return;
}



//////// immo_seed_init @ 13c794  size 30
// callers: 12ca90

/* [med/b36] initialise immobilizer challenge seed E79E (immo crypto path) */

ushort immo_seed_init(void)

{
  undefined2 in_r4;
  ushort uVar1;
  
  uVar1 = eep_status_flags;
  if (((uVar1 & 0x2000) != 0) ||
     ((uVar1 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20,
      (immo_option_byte & 0x20) != 0 && (uVar1 = immo_seed, uVar1 == 0)))) {
    uVar1 = immo_seed_const();
    immo_seed = uVar1;
  }
  return uVar1;
}



//////// immo_challenge_gen @ 13c7b2  size 30
// callers: 12c7c0

/* [med/b36] seed and build immobilizer challenge buffer E5E2.. (immo crypto path) */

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



//////// immo_response_check @ 13c7d0  size 20
// callers: 13d0e4

/* [med/b36] compare received key words (args) against computed response E5F0/E5F2 */

undefined1 immo_response_check(short param_1,short param_2)

{
  short sVar1;
  
  sVar1 = immo_response_hi;
  if ((param_2 == sVar1) && (sVar1 = immo_response, param_1 == sVar1)) {
    return 1;
  }
  return 0;
}



//////// immo_response_compute @ 13c7e4  size 850
// callers: 13d0e4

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
    bVar6 = immo_gf_mul(*(undefined1 *)((uint3)(uVar19 & 0xf) + 0x1120d6),uVar17);
    bVar7 = immo_gf_mul(*(undefined1 *)((uint3)(uVar19 >> 4) + 0x1120e6),uVar20);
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
  cVar15 = immo_mod256(uVar1,uVar17 & 0xff ^ uVar19 & 0xff ^ (ushort)bVar6,uVar20);
  uVar1 = DAT_00e60a;
  cVar16 = immo_mod256(uVar1,uVar18 & 0xff ^ uVar20 ^ (ushort)bVar7);
  uVar21 = immo_byte_add(cVar15,cVar16);
  uVar22 = (ushort)(byte)(cVar16 * '\x02' - cVar15);
  uVar19 = uVar19 & 0xff ^ uVar21 & 0xff;
  immo_response = uVar17 & 0xff ^ uVar21 & 0xff | (uVar18 & 0xff ^ uVar22) << 8;
  immo_response_hi = uVar19 & 0xf;
  immo_response_c = uVar19 >> 4 | (uVar20 ^ uVar22) << 4;
  return;
}



//////// immo_seed_const @ 13cb36  size 74
// callers: 13c794 13c7b2

/* WARNING: Removing unreachable block (ram,0x13cb3e) */
/* WARNING: Removing unreachable block (ram,0x13cb5c) */
/* WARNING: Removing unreachable block (ram,0x13cb5a) */
/* WARNING: Removing unreachable block (ram,0x13cb72) */
/* WARNING: Removing unreachable block (ram,0x13cb74) */
/* [med/b36] returns a fixed 16-bit initialisation constant for the challenge seed */

undefined2 immo_seed_const(void)

{
  return 0x3135;
}



//////// immo_challenge_build @ 13cb80  size 154
// callers: 13c7b2

/* [med/b36] build challenge bytes E5E2-E5E8 from seed (LCG), T1 timer, IAT and battery */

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



//////// immo_byte_add @ 13cc1a  size 16
// callers: 13c7e4

/* [high/b36] non-saturating 8-bit add helper used by immo response computation */

char immo_byte_add(char param_1,char param_2)

{
  return param_1 + param_2;
}



//////// immo_mod256 @ 13cc2a  size 52
// callers: 13c7e4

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



//////// immo_gf_mul @ 13cc5e  size 62
// callers: 13c7e4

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



//////// immo_auth_task @ 13cc9c  size 358
// callers: 12c90c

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
    uVar3 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar3 | 0x40;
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



//////// immo_auth_count_reset @ 13ce02  size 14
// callers: 12ca90

/* [high/b36] zero auth counter E797 and adapt-block index on EEPROM init */

void immo_auth_count_reset(void)

{
  ushort uVar1;
  
  uVar1 = eep_status_flags;
  if ((uVar1 & 0x2000) != 0) {
    immo_auth_counter = 0;
    nvm_adapt_block = 0;
  }
  return;
}



//////// immo_auth_flag_clear @ 13ce10  size 16
// callers: 137ce8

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



//////// immo_auth_count_inc @ 13ce20  size 64
// callers: 13d0e4

/* [med/b36] increment auth attempt counter E797 (bounded by cal 0x300d) */

void immo_auth_count_inc(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  undefined1 uVar4;
  
  uVar2 = lib_axis_clip_flags;
  if ((uVar2 & 0x40) == 0) {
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
    uVar2 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar2 & 0xffbf;
  }
  return;
}



//////// immo_auth_level_eval @ 13ce60  size 70
// callers: 13d0e4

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
        uVar1 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar1 | 0x20;
      }
    }
  }
  return uVar3;
}



//////// immo_auth_count_dec @ 13cea6  size 26
// callers: 13d0e4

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



//////// immo_auth_count_clear @ 13cec0  size 6
// callers: 13d0e4

/* [high/b36] set auth counter E797 = 0 */

void immo_auth_count_clear(void)

{
  immo_auth_counter = 0;
  return;
}



//////// immo_auth_state_check @ 13cec6  size 54
// callers: 138210 137ce8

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



//////// immo_auth_grant @ 13cefc  size 86
// callers: 13cc9c 13d0e4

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



//////// immo_eep_record_valid @ 13cf52  size 60
// callers: 13ce20 13ce60 13cc9c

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



//////// immo_auth_set_granted @ 13cf8e  size 20
// callers: 13cefc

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



//////// immo_secret_shadow_init @ 13cfa2  size 50
// callers: 12ca90

/* [med/b36] on EEPROM init zero E620-E625 and store complement E626-E62B, set
   immo_disabled_authorize.0 */

void immo_secret_shadow_init(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = eep_status_flags;
  if ((uVar3 & 0x2000) != 0) {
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



//////// immo_alt_init_lock @ 13cfd4  size 212
// callers: 12c7c0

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
    immo_alt_authorize_prev = 0xf0;
    bVar1 = immo_disabled_authorize;
    if ((bVar1 & 1) == 0) {
      immo_alt_authorize_code = 0xf0;
    }
    else {
      immo_alt_authorize_code = 0xf;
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



//////// immo_alt_init_wait @ 13d0a8  size 60
// callers: 12c8a2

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



//////// immo_alt_state_machine @ 13d0e4  size 1332
// callers: 1388c2 13cfd4

/* WARNING: Removing unreachable block (ram,0x13d44c) */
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
      uVar7 = os_flags;
      if (((uVar7 & 0x2000) != 0) && ((immo_alt_option & 2) != 0)) {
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
              ((uVar7 = os_flags, (uVar7 & 0x2000) != 0 && ((immo_alt_option & 2) != 0)))))) {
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
    uVar7 = lib_axis_clip_flags;
    if ((uVar7 & 0x20) != 0) {
      bVar6 = immo_auth_grant();
    }
  }
  return bVar6;
}



//////// immo_alt_rx_unpack @ 13d618  size 464
// callers: 12ad5c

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



//////// immo_alt_build_tx @ 13d7e8  size 230
// callers: 12afec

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



//////// immo_alt_check_stored @ 13d8ce  size 146
// callers: 13cc9c 13d0e4 138a64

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



//////// immo_alt_is_authorized @ 13d960  size 32
// callers: 129f7e 1296fc 12e874 128eac 13af90 128ee8

/* [high/b37] [high/immo] returns 1 if coded authorize byte E5D0==0x0F, else 0 (0xF0=locked) */

undefined1 immo_alt_is_authorized(void)

{
  char cVar1;
  
  cVar1 = immo_alt_authorize_code;
  if (cVar1 == -0x10) {
    return 0;
  }
  cVar1 = immo_alt_authorize_code;
  if (cVar1 == '\x0f') {
    return 1;
  }
  return 0;
}



//////// immo_alt_apply_authorize @ 13d980  size 92
// callers: 13d0e4

/* [med/b37] [med/immo] set E5D0 authorized(0x0F)/locked(0xF0) by timer E61A +
   immo_disabled_authorize, notify enable/telltale hooks */

void immo_alt_apply_authorize(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  char cVar4;
  
  uVar1 = immo_alt_authorize_code;
  immo_alt_authorize_prev = uVar1;
  cVar4 = immo_alt_timer_a;
  if ((cVar4 == '\0') && (bVar3 = immo_disabled_authorize, (bVar3 & 1) != 0)) {
    immo_alt_authorize_code = 0xf;
    cVar4 = immo_auth_complete_query();
    if (cVar4 == '\0') {
      cVar2 = immo_alt_authorize_prev;
      cVar4 = immo_alt_authorize_code;
      if (cVar2 != cVar4) {
        inj_force_off_wrap2();
        out_driver_reinit_request();
      }
    }
  }
  else {
    immo_alt_authorize_code = 0xf0;
    cVar4 = immo_auth_complete_query();
    if (cVar4 == '\0') {
      cVar2 = immo_alt_authorize_prev;
      cVar4 = immo_alt_authorize_code;
      if (cVar2 != cVar4) {
        out_driver_reinit_sync();
        inj_release_wrap();
        return;
      }
    }
  }
  return;
}



//////// in_clear_debounce @ 13d9dc  size 10
// callers: 

/* [med/b37] [med/sens] clear input debounce state FD6C.8, FD52.7, counter E29B (no callers) */

void in_clear_debounce(void)

{
  ushort uVar1;
  
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0xfeff;
  uVar1 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar1 & 0xff7f;
  in_debounce_cnt = 0;
  return;
}



//////// out_clear_fd7a2_fdd66 @ 13d9e6  size 6
// callers: 1382c8

/* [med/b37] [med/out] clear output-image bits FD7A.2 and FDD6.6 (off-path mirror of
   in_debounce_p29) */

void out_clear_fd7a2_fdd66(void)

{
  ushort uVar1;
  
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xfffb;
  uVar1 = DAT_00fdd6;
  DAT_00fdd6 = uVar1 & 0xffbf;
  return;
}



//////// in_debounce_p29 @ 13d9ec  size 76
// callers: 138780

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
  if (((uVar2 & 0x100) != 0x100) && (uVar2 = lib_axis_clip_flags, (uVar2 & 0x80) == 0)) {
    bVar1 = in_debounce_cnt;
    if (bVar1 < 3) {
      in_debounce_cnt = bVar1 + 1;
      return;
    }
    uVar2 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar2 | 0x80;
    in_debounce_cnt = 0;
    uVar2 = status_fd7a;
    status_fd7a = uVar2 | 4;
    uVar2 = DAT_00fdd6;
    DAT_00fdd6 = uVar2 | 0x40;
    return;
  }
  uVar2 = eng_throttle_flags;
  if (((uVar2 & 0x100) != 0) || (uVar2 = lib_axis_clip_flags, (uVar2 & 0x80) == 0)) {
    in_debounce_cnt = 0;
    return;
  }
  bVar1 = in_debounce_cnt;
  if (bVar1 < 3) {
    in_debounce_cnt = bVar1 + 1;
    return;
  }
  uVar2 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar2 & 0xff7f;
  in_debounce_cnt = 0;
  return;
}



//////// lib_interp1d_u8_equidistant @ 13da38  size 64
// callers: 13ae66 13b164 131f8a 1363d6 13da78 1321a6 12dd8e 130e64 136a60 12e5dc 12d90c 12d87a 129150 13a2b8 12bf68 131ff0 13b84e 129a02 1377ee 129500 12d574 13b560 1333d2 12c4ec 133fb0 13220c 13bc02 13b818 139ba0 12ef34 139526 128f94 129a26 129418 131bb6 137a48 13992a 13749e 125bd0 130bc4 13aa00 1393e8 130812 13075c 1315ac 13a586 1378a2 13738a 137cae 138b18 12958e 1392ee 13b802 12e90c 12e0e2 13094c 13799c 12e35a 13bd42 132414 13215e 137110 138f5a 12d160 131e9e 12db0c 1324ec 12f738 13b64a 126cf6 13573a 1395ec 124488 1397e4 1372e0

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



//////// lib_interp2d_u8_equidistant @ 13da78  size 172
// callers: 129418 129150 135c52 12f9d8 126f76 12bdf4 139ba0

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



//////// lib_axis_save_x @ 13db24  size 30
// callers: 129e84 12c4ec 133fb0 12baa0 13aa00 126f76 12ef34 13062a 1263aa 135c52 12bf68 124488 12aa50 13959a

/* [high/os] save X search state */

void lib_axis_save_x(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00f796;
  lib_frac_x_den = uVar1;
  uVar1 = DAT_00f798;
  lib_frac_x_num = uVar1;
  uVar2 = fuel_warmup_map_sel;
  lib_axis_idx_x = uVar2;
  uVar1 = lib_axis_clip_flags;
  uVar3 = lib_axis_clip_flags;
  uVar4 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar4 & 0xfeff | ((uVar3 & 0x400) >> 10) << 8;
  return;
}



//////// lib_axis_restore_x @ 13db42  size 30
// callers: 1270fa

/* [high/os] restore X search state */

void lib_axis_restore_x(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar2 = lib_frac_x_den;
  DAT_00f796 = uVar2;
  uVar2 = lib_frac_x_num;
  DAT_00f798 = uVar2;
  uVar1 = lib_axis_idx_x;
  fuel_warmup_map_sel = uVar1;
  uVar2 = lib_axis_clip_flags;
  uVar3 = lib_axis_clip_flags;
  uVar4 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar4 & 0xfbff | ((uVar3 & 0x100) >> 8) << 10;
  return;
}



//////// hw_init_cc28_dash_pwm @ 13db60  size 70
// callers: 12b6b2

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
  uVar3 = flags_fd6a;
  flags_fd6a = uVar3 & 0xf7ff;
  uVar3 = flags_fd6a;
  flags_fd6a = uVar3 | 0x2000;
  uVar3 = flags_fd6a;
  flags_fd6a = uVar3 & 0xbfff;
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



//////// hw_cc28_irq_disable @ 13dba6  size 6
// callers: 12b434 118624

/* [high/b37] [high/out] clear CC28IC bit6 (disable CC28 compare interrupt / dash PWM) */

void hw_cc28_irq_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC28IC;
  CC28IC = uVar1 & 0xffbf;
  return;
}



//////// os_reset_clean @ 13dbac  size 10
// callers: 122250 12ae62 13cf8e

/* [high/os] clear run marker and SRST */

void os_reset_clean(void)

{
  os_run_marker_clear();
  do {
    __software_reset();
  } while( true );
}



//////// os_nop_stub @ 13dbb6  size 2
// callers: 

/* [high/b37] [high/os] empty function (return only), no callers */

void os_nop_stub(void)

{
  return;
}



//////// os_run_marker_clear @ 13dbb8  size 14
// callers: 13dbac

/* [high/os] 0xE7B0/0xE7B2 = 0 */

void os_run_marker_clear(void)

{
  os_run_marker = 0;
  os_run_marker_chk = 0;
  return;
}



//////// nv_check_eep_wrap @ 13dbc6  size 16
// callers: 137ce8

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



//////// lib_clr_usr0 @ 13dbd6  size 4
// callers: 138210 137ce8

/* [high/os] clear PSW.USR0 */

void lib_clr_usr0(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}



//////// os_reinit_idle_crank_wdt @ 13dbda  size 14
// callers: 138100 13829c

/* [med/b37] [med/os] soft re-init: reload idle stepper (118cf2), clear crank_phase_saved+nvm bit1,
   clear wdt reset count */

void os_reinit_idle_crank_wdt(void)

{
  idle_stepper_reset_params();
  crank_phase_state_reset();
  os_wdt_reset_cnt_clear();
  return;
}



//////// kwp_clear_proto_flags @ 13dbe8  size 10
// callers: 137ce8

/* [med/b37] [med/kwp] wrapper clearing kline_proto_flags bits 0-3 via 11bcba */

void kwp_clear_proto_flags(void)

{
  kline_proto_flags_clear();
  return;
}



//////// os_clear_diag_counters @ 13dbf2  size 22
// callers: 138272 138100 13829c

/* [med/b37] [med/os] clear diag/reset counters: E720/E722, E62E-E633, E63E-E641, nvm_block_dtc.0 */

void os_clear_diag_counters(void)

{
  crank_phase_cnt_clear();
  os_reset_counters_clear();
  hw_driver_err_clear();
  dtc_clear_block_bit0();
  return;
}



//////// out_ign_knock_off @ 13dc08  size 22
// callers: 129d82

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



//////// os_hook_power_on @ 13dc1e  size 50
// callers: 128baa

/* [med/os] power-state hook: PWM0 init, boot svc [0x21E], CC outputs enable (DP2) */

void os_hook_power_on(void)

{
  ushort uVar1;
  
  uVar1 = os_flags;
  if ((uVar1 & 0x1000) == 0) {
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
    uVar1 = os_flags;
    os_flags = uVar1 & 0xefff;
  }
  return;
}



//////// os_hook_power_down @ 13dc50  size 22
// callers: 128baa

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



//////// os_hook_task9_ph0 @ 13dc66  size 22
// callers: 138780

/* [med/os] 4 ms hook: boot svc 0x216, P2 debounce, SPI refresh, vbat params */

void os_hook_task9_ph0(void)

{
  os_boot_svc_216();
  io_debounce_p2_inputs();
  out_spi_refresh_4ms();
  vbat_params_4ms();
  return;
}



//////// os_hook_task7 @ 13dc7c  size 26
// callers: 138802

/* [med/os] 8 ms hook: boot svc [0x222], 0x11B6CE */

void os_hook_task7(void)

{
  os_far_call();
  can_timeout_8ms();
  return;
}



//////// os_hook_task6 @ 13dc96  size 14
// callers: 1388cc

/* [med/os] 16 ms hook: 0x117DDC, 0x119034 */

void os_hook_task6(void)

{
  ign_diag_supply_ok_update();
  idle_stepper_position();
  return;
}



//////// os_hook_task4 @ 13dca4  size 14
// callers: 13895c

/* [med/os] 32 ms hook: 0x11A09E, 0x11B76C */

void os_hook_task4(void)

{
  pwr_supply_monitor_32ms();
  can_timeout_32ms();
  return;
}



//////// os_hook_task3 @ 13dcb2  size 14
// callers: 1389b0

/* [med/os] 64 ms hook: 0xF772 <- cal 0x25E */

void os_hook_task3(void)

{
  sync_phase_tooth_threshold = os_cal_025e_copy;
  return;
}



//////// os_hook_job2 @ 13dcc0  size 10
// callers: 1389e6

/* [med/os] 128 ms hook: 0x11B7A4 */

void os_hook_job2(void)

{
  can_timeout_128ms();
  return;
}



//////// os_nop_stub2 @ 13dcca  size 6
// callers: 

/* [high/b37] [high/os] empty function (return only), no callers */

void os_nop_stub2(void)

{
  return;
}



//////// os_hook_job6 @ 13dcd0  size 6
// callers: 138a42

/* [high/os] empty hook */

void os_hook_job6(void)

{
  return;
}



//////// os_hook_job7 @ 13dcd6  size 14
// callers: 138a64

/* [med/os] 1 s hook: decrement 0xF6D9 */

void os_hook_job7(void)

{
  lib_dec_byte_if_nonzero(0xf6d9);
  return;
}



//////// os_hook_job8 @ 13dce4  size 6
// callers: 138aa0

/* [high/os] empty hook */

void os_hook_job8(void)

{
  return;
}



//////// hw_init_os_tick_cc26 @ 13dcea  size 24
// callers: 118576

/* [high/os] CC26 compare mode1 on T8, CC26=T1+250 -> 1 ms system interrupt */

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



//////// hw_init_cc27_sampler @ 13dd02  size 26
// callers: 118576

/* [high/os] CC27 compare every 0x401 ticks (4.1 ms) sampling P2.10 */

void hw_init_cc27_sampler(void)

{
  short sVar1;
  ushort uVar2;
  
  CC27IC = 0x55;
  uVar2 = CCM6;
  CCM6 = uVar2 & 0xfff | 0xd000;
  sVar1 = T1;
  CC27 = sVar1 + 0x401;
  uVar2 = DP2;
  DP2 = uVar2 & 0xfbff;
  return;
}



//////// hw_cc24_26_mode_off @ 13dd1c  size 6
// callers: 

/* [high/b38] clear CCM6 low 12 bits: disable CC24/CC25/CC26 modes (crank-sync + 1ms scheduler),
   keep CC27 */

void hw_cc24_26_mode_off(void)

{
  ushort uVar1;
  
  uVar1 = CCM6;
  CCM6 = uVar1 & 0xfff;
  return;
}



//////// hw_engine_outputs_off @ 13dd22  size 22
// callers: 

/* [high/b38] set outputs-off marker 0xA5 then force injectors, ignition coils and knock window
   inactive */

void hw_engine_outputs_off(void)

{
  os_poweroff_flag = 0xa5;
  hw_outputs_off_cc11_14();
  hw_ign_outputs_init();
  hw_cc0_output_off();
  return;
}



//////// os_srst_loop @ 13dd38  size 6
// callers: 

/* [high/os] software reset loop */

void os_srst_loop(void)

{
  do {
    __software_reset();
  } while( true );
}



//////// os_stub_ret_a @ 13dd3e  size 2
// callers: 

/* [high/b38] empty stub (RET), function-pointer-table placeholder */

void os_stub_ret_a(void)

{
  return;
}



//////// hw_init_cc7_capture @ 13dd40  size 30
// callers: 120290 118576

/* [high/os] P2.7 capture falling edge (T1), CC7IC=0x4F */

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
  uVar1 = os_flags;
  os_flags = uVar1 & 0xfffe;
  uVar1 = os_flags;
  os_flags = uVar1 | 2;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0x7fff;
  cc7_high_time = 0;
  cc7_low_time = 0;
  return;
}



//////// hw_cc7_int_disable @ 13dd5e  size 4
// callers: 

/* [high/b38] clear CC7IC interrupt-enable bit (pairs with hw_init_cc7_capture) */

void hw_cc7_int_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC7IC;
  CC7IC = uVar1 & 0xffbf;
  return;
}



//////// os_power_off @ 13dd62  size 50
// callers: 128df8 128baa

/* [med/os] controlled shutdown: IRQ off, clear run marker, release P6.6 (main relay), wait low
   voltage, SRST */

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
  os_run_marker = 0;
  os_run_marker_chk = 0;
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



//////// os_stub_ret_b @ 13dd94  size 2
// callers: 

/* [high/b38] empty stub (RET), function-pointer-table placeholder */

void os_stub_ret_b(void)

{
  return;
}



//////// os_power_off_voltage_low @ 13dd96  size 52
// callers: 13dd62

/* [med/os] 8-sample ADC average < 0x8E ? */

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



//////// crank_phase_bit_set @ 13ddca  size 4
// callers: 

/* [high/b38] set nvm_status_word.1 (crank half/phase select bit) */

void crank_phase_bit_set(void)

{
  ushort uVar1;
  
  uVar1 = nvm_status_word;
  nvm_status_word = uVar1 | 2;
  return;
}



//////// crank_phase_bit_clear @ 13ddce  size 4
// callers: 125ad4

/* [high/b38] clear nvm_status_word.1 (crank half/phase select bit) */

void crank_phase_bit_clear(void)

{
  ushort uVar1;
  
  uVar1 = nvm_status_word;
  nvm_status_word = uVar1 & 0xfffd;
  return;
}



//////// crank_phase_cnt_clear @ 13ddd2  size 10
// callers: 13dbf2 125ad4

/* [high/b38] clear phase-detection counters 0xe720/0xe722 */

void crank_phase_cnt_clear(void)

{
  crank_phase_agree_cnt_a = 0;
  crank_phase_agree_cnt_b = 0;
  return;
}



//////// crank_phase_state_reset @ 13dddc  size 8
// callers: 13dbda

/* [high/b38] clear crank_phase_saved and nvm_status_word.1 */

void crank_phase_state_reset(void)

{
  ushort uVar1;
  
  crank_phase_saved = 0;
  uVar1 = nvm_status_word;
  nvm_status_word = uVar1 & 0xfffd;
  return;
}



//////// flash_program_copy @ 13dde4  size 52
// callers: 1192b0 1229fe 119bac

/* [med/nvm] program len bytes from src into flash dst */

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
    eep_status_flags = uVar1 | 0x400;
  }
  return;
}



//////// flash_erase_page @ 13de18  size 32
// callers: 1192b0

/* [med/nvm] erase an EEPROM sub-page/bank */

void flash_erase_page(undefined2 param_1,undefined2 param_2)

{
  flash_op_addr = param_1;
  DAT_00fc8e = param_2;
  os_far_call(param_1,param_2);
  return;
}



//////// os_stub_ret_c @ 13de38  size 2
// callers: 

/* [high/b38] empty stub (RET), function-pointer-table placeholder */

void os_stub_ret_c(void)

{
  return;
}



//////// os_stub_ret0 @ 13de3a  size 4
// callers: 

/* [high/b38] stub returning 0, function-pointer-table placeholder */

undefined1 os_stub_ret0(void)

{
  return 0;
}



//////// os_isr_dummy_reti @ 13de3e  size 2
// callers: 

/* [high/os] vector 0 entry: reti */

void os_isr_dummy_reti(void)

{
  return;
}



//////// nv_write_u8_cs @ 13de40  size 24
// callers: 128452 13ae66 12ee8c 127b74 121610 13ae4a 13af90 120ed6 1276d4 127e7c 127876 1212c4 127c50 12f962 12eeda 12f292

/* [high/os] write byte, update checksum 0xE780 */

void nv_write_u8_cs(ushort param_1,byte param_2)

{
  short sVar1;
  
  sVar1 = nvm_shared_block;
  nvm_shared_block =
       ((ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) + sVar1) - (ushort)param_2;
  *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_2;
  return;
}



//////// nv_write_u16_cs @ 13de58  size 40
// callers: 128452 12dc66 120ed6 1276d4 127e7c 127876 127b74 122714 1212c4 12d120 127c50 122736

/* [high/os] write word, update checksum 0xE780 */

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



//////// lib_store_triple_w @ 13de80  size 16
// callers: 

/* [high/os] store v,v+1,v+2 */

void lib_store_triple_w(ushort param_1,ushort param_2,ushort param_3,short param_4)

{
  *(short *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_4;
  *(short *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_4 + 1;
  *(short *)((uint3)(param_3 & 0x3fff) + 0x108000) = param_4 + 2;
  return;
}



//////// lib_store_pair_6393 @ 13de90  size 12
// callers: 13dffe

/* [high/os] store v, v-0x6393 */

void lib_store_pair_6393(ushort param_1,ushort param_2,short param_3)

{
  *(short *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_3;
  *(short *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_3 + -0x6393;
  return;
}



//////// lib_check_triple_w @ 13de9c  size 28
// callers: 

/* [high/os] check triple (USR0) */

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



//////// lib_check_pair_6393 @ 13deb8  size 20
// callers: 13dffe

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



//////// lib_store_triple_b @ 13decc  size 18
// callers: 118cf2

/* [high/os] store v,v+1,v+2 bytes */

void lib_store_triple_b(ushort param_1,ushort param_2,ushort param_3,char param_4)

{
  *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_4;
  *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_4 + '\x01';
  *(char *)((uint3)(param_3 & 0x3fff) + 0x108000) = param_4 + '\x02';
  return;
}



//////// lib_store_pair_93_b @ 13dede  size 14
// callers: 128dd4 128baa

/* [high/os] store byte v, v-0x93 */

void lib_store_pair_93_b(ushort param_1,ushort param_2,char param_3)

{
  *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) = param_3;
  *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_3 + 'm';
  return;
}



//////// lib_check_triple_b @ 13deec  size 28
// callers: 118d72

/* [high/os] check byte triple (USR0) */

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



//////// lib_check_pair_93_b @ 13df08  size 20
// callers: 128de4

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



//////// nv_checksum_check @ 13df1c  size 22
// callers: 138210 137ce8 128baa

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



//////// nv_checksum_update @ 13df32  size 16
// callers: 138100 13829c

/* [high/os] recompute 0xE780 */

void nv_checksum_update(void)

{
  short sVar1;
  
  sVar1 = nv_checksum_sum();
  nvm_shared_block = 0x539c - sVar1;
  return;
}



//////// nv_clear_e7c0 @ 13df42  size 26
// callers: 137ce8 128baa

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



//////// nv_clear_e780 @ 13df5c  size 42
// callers: 137ce8 118624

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



//////// nv_clear_e7a0 @ 13df86  size 42
// callers: 128baa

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



//////// nv_clear_e61e @ 13dfb0  size 42
// callers: 137ce8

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



//////// os_fatal_64_a @ 13dfda  size 4
// callers: 138210

/* [high/os] trap 0x64 wrapper */

void os_fatal_64_a(void)

{
  isr_vec64_trap_fatal_reset();
  return;
}



//////// os_fatal_64_b @ 13dfde  size 4
// callers: 

/* [high/os] trap 0x64 wrapper */

void os_fatal_64_b(void)

{
  isr_vec64_trap_fatal_reset();
  return;
}



//////// os_fatal_64_c @ 13dfe2  size 4
// callers: 138210

/* [high/os] trap 0x64 wrapper */

void os_fatal_64_c(void)

{
  isr_vec64_trap_fatal_reset();
  return;
}



//////// nv_checksum_sum @ 13dfe6  size 24
// callers: 13df32 13df1c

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



//////// os_reset_reason_update @ 13dffe  size 138
// callers: 118576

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
    uVar2 = boot_reset_status;
    if ((uVar2 & 1) == 0) {
      lib_check_pair_6393(0xe7b0,0xe7b2);
      uVar2 = PSW;
      if ((((uVar2 & 0x40) != 0) || (uVar2 = os_run_marker, uVar2 < 0xe62e)) || (0xe632 < uVar2))
      goto LAB_13e06a;
    }
    uVar2 = os_run_marker;
    if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) != -1) {
      cVar1 = os_reset_cnt_unexpected;
      os_reset_cnt_unexpected = cVar1 + '\x01';
    }
  }
LAB_13e06a:
  os_fatal_reason_ptr = 0;
  os_fatal_reason_chk = 0;
  lib_store_pair_6393(0xe7b0,0xe7b2,0xe630);
  return;
}



//////// os_reset_counters_clear @ 13e088  size 22
// callers: 13dbf2

/* [high/os] clear 0xE62E..0xE633 */

void os_reset_counters_clear(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xe62e; uVar1 < 0xe633; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
  }
  return;
}



//////// lib_memcpy_b @ 13e09e  size 36
// callers: 11a422 11a71a 11a62c 11a1ec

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



//////// lib_rand @ 13e0c2  size 78
// callers: 13cb80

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



//////// lib_srand @ 13e110  size 14
// callers: 13cb80

/* [high/b39] [os] seed LCG: 0xF79C=r12, 0xF79E=0 */

void lib_srand(undefined2 param_1)

{
  lib_rand_seed = param_1;
  lib_rand_seed_hi = 0;
  return;
}



//////// lib_memcpy_w @ 13e11e  size 16
// callers: 137ce8 137f18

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



//////// os_far_call @ 13e12e  size 6
// callers: 13dc7c 123816 1192b0 124342 122868 118576 123706 136ad2 13dde4 11b1c2 1197e0 123406 11bca8 1331f2 11bc96 13de18 11846e 1182a8 123634 118560 13dc1e

/* [high/b39] [os] far indirect call to r5:r4 (push r5; push r4; rets) */

void os_far_call(void)

{
  return;
}



//////// lib_read_far_u32 @ 13e134  size 14
// callers: 1197e0 119cac 128ae4 1192b0

/* [high/b39] [os] r11:r10 = *(u32 far*)r5:r4 */

short lib_read_far_u32(void)

{
  ushort in_r4;
  short in_r5;
  
  return in_r5 + (ushort)(0xfffd < in_r4);
}



//////// lib_mul32 @ 13e142  size 32
// callers: 13a82c 12baa0 12f9d8 13bd42 1304ae 13a586 13c328 12aa50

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



//////// lib_div_s32 @ 13e162  size 102
// callers: 13a82c 13105c 13a586 13ba68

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



//////// lib_div_u32 @ 13e1c8  size 26
// callers: 13e0c2 119034 1315ac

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



//////// lib_div_u32_long @ 13e1e2  size 88
// callers: 13e162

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



//////// lib_mod_s32 @ 13e23a  size 184
// callers: 13e0c2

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



//////// lib_mod_u32 @ 13e2f2  size 128
// callers: 13cc2a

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



//////// lib_axis_search_u8_x @ 13e372  size 80
// callers: 1365e6 13ad2a 13aa00 1393e8 1315ac 13a586 13c328 12e5dc 12d90c 131bb6 12e2c0 135c52 13a2b8 1392ee 12fd5a 12f738 130026 12d574 12e0e2 12f292 135188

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
  
  uVar6 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar6 & 0xfeff;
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
        uVar6 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar6 | 0x100;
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
  uVar6 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar6 | 0x100;
  return;
}



//////// lib_axis_search_u8_y @ 13e3c2  size 84
// callers: 1365e6 133fb0 12baa0 13aa00 13c03e 126f76 12ef34 1263aa 135c52 13a2b8 12bf68 12aa50 12f292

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
  
  uVar6 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar6 & 0xfdff;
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
        uVar6 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar6 | 0x200;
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
  uVar6 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar6 | 0x200;
  return;
}



//////// lib_axis_search_u16_x @ 13e416  size 78
// callers: 13a2b8 13c03e 12bdf4 13597c 1270fa 12b13a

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
  
  uVar5 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar5 & 0xfeff;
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
      uVar5 = lib_axis_clip_flags;
      lib_axis_clip_flags = uVar5 | 0x100;
      return;
    }
  }
  cVar3 = lib_axis_idx_x;
  if (cVar6 == cVar3) {
    uVar5 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar5 | 0x100;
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



//////// lib_interp1d_u8 @ 13e464  size 28
// callers: 129e84 1365e6 12c4ec 13ad2a 13aa00 1393e8 126f76 13a586 12e5dc 13062a 12d90c 135c52 1392ee 12bdf4 13597c 124488 12aa50 12d574 12e0e2 13959a

/* [high/b39] [os] 1D byte table lookup with X interpolation */

undefined1 lib_interp1d_u8(short param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  bVar1 = lib_axis_idx_x;
  uVar2 = lib_axis_clip_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar3 = lib_interp_x();
    return uVar3;
  }
  return *(undefined1 *)((uint3)((ushort)bVar1 + param_1 & 0x3fff) + 0x108000);
}



//////// lib_interp1d_u16 @ 13e480  size 26
// callers: 131bb6 12e2c0 13a2b8 12fd5a 12f738 1315ac 130026 13a586 13c328 12b13a 135188

/* [high/b39] [os] 1D word table lookup with X interpolation */

undefined2 lib_interp1d_u16(short param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  bVar1 = lib_axis_idx_x;
  uVar2 = lib_axis_clip_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar3 = lib_interp_x();
    return uVar3;
  }
  return *(undefined2 *)((uint3)((ushort)bVar1 * 2 + param_1 & 0x3fff) + 0x108000);
}



//////// lib_interp2d_u8 @ 13e49a  size 78
// callers: 133fb0 135c52 13a2b8 12baa0 12bf68 13aa00 13c03e 126f76 12ef34 12aa50 12f292

/* [high/b39] [os] 2D byte map bilinear interpolation */

void lib_interp2d_u8(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = lib_map_cols;
  uVar1 = lib_axis_idx_x;
  uVar1 = lib_axis_idx_y;
  uVar2 = lib_axis_clip_flags;
  if ((uVar2 & 0x200) == 0) {
    lib_interp_y();
  }
  uVar2 = lib_axis_clip_flags;
  if ((uVar2 & 0x100) == 0) {
    uVar1 = lib_map_cols;
    uVar2 = lib_axis_clip_flags;
    if ((uVar2 & 0x200) == 0) {
      lib_interp_y();
    }
    lib_interp_x();
  }
  return;
}



//////// lib_interp2d_u16 @ 13e4e8  size 74
// callers: 1263aa 1365e6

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
  uVar5 = lib_axis_clip_flags;
  if ((uVar5 & 0x200) == 0) {
    uVar6 = lib_interp_y();
  }
  uVar5 = lib_axis_clip_flags;
  if ((uVar5 & 0x100) == 0) {
    uVar4 = lib_map_cols;
    uVar5 = lib_axis_clip_flags;
    if ((uVar5 & 0x200) == 0) {
      lib_interp_y();
    }
    uVar6 = lib_interp_x();
  }
  return uVar6;
}



//////// lib_interp_x @ 13e532  size 34
// callers: 13e4e8 13e464 13e480 13e49a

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



//////// lib_interp_y @ 13e554  size 34
// callers: 13e4e8 13e49a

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



//////// lib_axis_search_u8_noint @ 13e576  size 38
// callers: 136f84 130e64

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



//////// lib_table_u16_at_index @ 13e59c  size 12
// callers: 136f84 130e64

/* [high/b39] [os] *(word*)(ptr + idx_x*2) */

undefined2 lib_table_u16_at_index(short param_1)

{
  byte bVar1;
  
  bVar1 = lib_axis_idx_x;
  return *(undefined2 *)((uint3)((ushort)bVar1 * 2 + param_1 & 0x3fff) + 0x108000);
}



//////// lib_add_s16_sat @ 13e5a8  size 42
// callers: 1365e6 12baa0 130bc4 12d7a2 125e78 1273f6 12dc66 12e2c0 127876 127c50 1282ae 12fbf8 130ca6 13094c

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



//////// lib_add_s16_sat_pos @ 13e5d2  size 16
// callers: 12958e 127876 127c50 13094c

/* [high/b39] [os] add clamp up to 0x7FFF */

short lib_add_s16_sat_pos(short param_1,short param_2)

{
  param_1 = param_1 + param_2;
  if (param_1 < param_2) {
    param_1 = 0x7fff;
  }
  return param_1;
}



//////// lib_add_u8_s8_sat @ 13e5e2  size 32
// callers: 12d87a 129e84 12de7a 1324ec 12e084 13075c 12f738 139ba0 12ef34 12e90c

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



//////// lib_add_u8_sat @ 13e602  size 14
// callers: 1250a6 12de7a 125ee2 12de3e 13ae66 128ae4 136ce0 13b164 1363d6 1205de 12ced8 1319a2 1345f6 12d90c 12d87a 129150 13a2b8 12ff16 13492a 13462e 126210 12d574 1333d2 12c4ec 126288 13ce20 13bc02 13b476 139ba0 128f94 13b6cc 137976 131af0 125bd0 1212c4 138b78 1322e8 12f292 13485e 126f76 121a90 1315ac 13c15e 13090a 121e62 13597c 12e90c 12e0e2 12b43e 13c530 12e35a 12baa0 13bd42 122066 13af90 133bc0 125a9a 12f738 126cf6 128baa 13573a 13ad82 13bec4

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



//////// lib_add_u16_s16_sat @ 13e610  size 36
// callers: 1393e8 139670 13a586 133e1e 12d160 136a60 12b13a 1308c2 131bb6 12dc66 12e2c0 13a2b8 1340f2 130b0e 131526 12d574 13094c 1333d2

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



//////// lib_add_u16_sat @ 13e634  size 16
// callers: 1250a6 130bc4 136ce0 13b164 133d70 1393e8 1205de 12ced8 12dd8e 1319a2 136a60 13062a 1263aa 135c52 126c80 130d80 130026 12b380 130ca6 12d574 12e90c 13094c 1333d2 128452 139670 133d2c 138f5a 12d160 139ba0 12ef34 126988 135af0 12db0c 132bec 131bb6 12e2c0 131af0 13105c 126c34 130b0e 1395ec 12a546 126948 12f292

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



//////// lib_add_s32_sat @ 13e644  size 34
// callers: 120b60 1304ae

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



//////// lib_sub_s8_offset_sat @ 13e666  size 34
// callers: 129e84 1324ec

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



//////// lib_sub_u8_to_s8_sat @ 13e688  size 48
// callers: 12d87a 1324ec 12e084 139ba0 12ef34 12b8b4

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



//////// lib_sub_offset16_sat @ 13e6b8  size 26
// callers: 12958e 127876 127c50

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



//////// lib_sub_u16_to_s16_sat @ 13e6d2  size 30
// callers: 128452 12dc66 12bf68 127876 12d7a2 131526 12e90c 1322e8 128f94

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



//////// lib_absdiff_u8 @ 13e6f0  size 32
// callers: 1365e6 13b164 13bd42 13b4b8 13bc02 1369aa 12c434 13af90 126988 12b6b2 133bc0 13691a 125bd0 126cf6 130b0e 13597c 1212c4 133ae6 13573a 12fbf8 12e90c 1333d2 13bec4

/* [high/b39] [os] |a-b| bytes */

short lib_absdiff_u8(byte param_1,byte param_2)

{
  if (param_2 < param_1) {
    return (ushort)param_1 - (ushort)param_2;
  }
  return (ushort)param_2 - (ushort)param_1;
}



//////// lib_sub_u8_floor0 @ 13e710  size 24
// callers: 1250a6 125ee2 12de3e 13ae66 136ce0 1353f6 1205de 1319a2 12e5dc 1263aa 129150 12ff16 12d574 13b560 1333d2 12c4ec 133fb0 13c03e 12cb7e 13b6cc 131bb6 12e2c0 13749e 125bd0 12bdf4 1212c4 12f292 12aca4 121a90 1315ac 1378a2 130026 13597c 12e6b2 1262bc 12e35a 12baa0 13bd42 120926 138f5a 13af90 126988 12e72e 13b486 133bc0 126cf6 1397e4 13bec4 135188

/* [high/b39] [os] max(a-b,0) bytes */

char lib_sub_u8_floor0(byte param_1,byte param_2)

{
  if (param_1 < param_2) {
    return '\0';
  }
  return param_1 - param_2;
}



//////// lib_absdiff_u16 @ 13e728  size 16
// callers: 1365e6 135452 132042 13a586 13c328 120926 12d7a2 12d160 12db0c 12ddee 12dc66 13a82c 13a2b8 126c34 130ca6 13094c 135188

/* [high/b39] [os] |a-b| words */

short lib_absdiff_u16(ushort param_1,ushort param_2)

{
  if (param_2 < param_1) {
    return param_1 - param_2;
  }
  return param_2 - param_1;
}



//////// lib_sub_u16_floor0 @ 13e738  size 14
// callers: 130bc4 13aa00 133d70 1393e8 1200a8 1205de 12ced8 13a586 13b730 127132 120cca 1305d0 135c52 138bf4 126c80 1392ee 120290 130ca6 12aa50 12d574 12e90c 1333d2 120b60 128452 126b1a 133d2c 12d160 139526 126988 12db0c 1273f6 126cf6 138cd6 1330be 126c34 12bdf4 12a546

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



//////// lib_sub_s16_sat @ 13e746  size 28
// callers: 1273f6 1365e6 125e8c 125bd0 127132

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



//////// lib_ret_stub @ 13e762  size 2
// callers: 

/* [med/b39] [os] lone rets with no callers; dead/alignment padding between lib routines */

void lib_ret_stub(void)

{
  return;
}



//////// lib_mul_s16_u16_sat @ 13e764  size 80
// callers: 12f9d8 132414 12d7a2 12fbf8 129500 12e90c 1322e8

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



//////// lib_mul_s16_u16_hi @ 13e7b4  size 24
// callers: 12dc66 1365e6 127876 131526 121610 127c50

/* [high/os] (s16*u16)>>16 */

short lib_mul_s16_u16_hi(ushort param_1,ushort param_2)

{
  if ((short)param_1 < 0) {
    return -(short)((uint)-param_1 * (uint)param_2 >> 0x10);
  }
  return (short)((uint)param_2 * (uint)param_1 >> 0x10);
}



//////// lib_ret_stub_13e7cc @ 13e7cc  size 2
// callers: 

/* [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns */

void lib_ret_stub_13e7cc(void)

{
  return;
}



//////// lib_mul_u16_q8_sat @ 13e7ce  size 40
// callers: 13a586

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



//////// lib_mul_u8_q8 @ 13e7f6  size 22
// callers: 125bd0 139ba0 13b6cc

/* [high/os] (a*b)>>8 bytes */

ushort lib_mul_u8_q8(ushort param_1,ushort param_2)

{
  return (param_1 & 0xff) * (param_2 & 0xff) >> 8;
}



//////// lib_mul_u8_q7_sat @ 13e80c  size 38
// callers: 129150 1392ee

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



//////// lib_mul_u16_hi @ 13e832  size 8
// callers: 131bb6 139ba0 121610

/* [high/os] (a*b)>>16 */

undefined2 lib_mul_u16_hi(ushort param_1,ushort param_2)

{
  return (short)((uint)param_1 * (uint)param_2 >> 0x10);
}



//////// lib_mul_u16_q12_sat @ 13e83a  size 20
// callers: 128452 131bb6 127876 126c34 13b730

/* [high/os] (a*b)/4096 sat */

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



//////// lib_mul_u16_q15_sat @ 13e84e  size 40
// callers: 1392ee 1393e8 131f8a

/* [high/os] (a*b)>>15 sat */

short lib_mul_u16_q15_sat(ushort param_1,ushort param_2)

{
  uint uVar1;
  
  uVar1 = (uint)param_1 * (uint)param_2;
  if (uVar1 < 0x80000000) {
    return (short)(uVar1 >> 0x10) * 2 - ((short)uVar1 >> 0xf);
  }
  return -1;
}



//////// lib_mul_u16_q8_sat16 @ 13e876  size 20
// callers: 128452 13ad2a 13aa00 1393e8 139670 13a586 139ba0 12d87a 131bb6 12bf68 130026 12d574 12e90c 12e0e2 1322e8

/* [high/os] (a*b)/256 sat */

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



//////// lib_mul_u32_u16_sat @ 13e88a  size 36
// callers: 12b298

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
    if (!CARRY2(uVar1,uVar2)) goto LAB_13e8ac;
  }
  sVar4 = -1;
  uVar3 = 0xffff;
LAB_13e8ac:
  return CONCAT22(sVar4,uVar3);
}



//////// lib_mul_u16_q14_sat @ 13e8ae  size 40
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



//////// lib_mul_s16_q14_sat @ 13e8d6  size 64
// callers: 139ba0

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



//////// lib_ret_stub_13e916 @ 13e916  size 2
// callers: 

/* [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns */

void lib_ret_stub_13e916(void)

{
  return;
}



//////// lib_div_u16_q8 @ 13e918  size 24
// callers: 136518 135c52 13b84e 13c03e 126f76 13b818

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



//////// lib_div_u32_u16_sat @ 13e930  size 24
// callers: 126cda 127876 13c328 13ba68 127c50 124488 120cca 135af0 12d90c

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



//////// lib_muldiv_u16_sat @ 13e948  size 18
// callers: 1263aa 13c530 126b1a 133dee 1393e8 126cf6 12e90c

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



//////// lib_clamp_s16 @ 13e95a  size 20
// callers: 12dc66 12bf68 12d7a2 121610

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



//////// lib_clamp_u8 @ 13e96e  size 28
// callers: 13a2b8 139ba0 12e90c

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



//////// lib_clamp_u16 @ 13e98a  size 20
// callers: 12dc66 130026 12d160 126988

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



//////// lib_lerp_u16 @ 13e99e  size 26
// callers: 139b3e 13b164 1315ac 12949a 13c328 13b698 13b730 1378a2 12bf68 1340f2 134096 1377ee 12e90c 13412c 13799c 133fb0 13215e 133e1e 138f5a 12d160 131e9e 12db0c 129418 131bb6 12b298 12f738 126cf6 12bdf4 1322e8 1340c4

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



//////// lib_limit_u8 @ 13e9b8  size 16
// callers: 13c530 13a82c 12bf68 126cda 12bdf4 124f5e 124fa8 136a60 12aa50 126988 1333d2

/* [high/os] min(x,255) */

ushort lib_limit_u8(ushort param_1)

{
  if (param_1 < 0x100) {
    return param_1;
  }
  return 0xff;
}



//////// lib_ret_stub_13e9c8 @ 13e9c8  size 2
// callers: 

/* [high/b40] [os] lone RETS, no callers; padding/dead stub between library fns */

void lib_ret_stub_13e9c8(void)

{
  return;
}



//////// lib_shr_u32_sat16 @ 13e9ca  size 30
// callers: 12b298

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



//////// lib_shl3_s16_sat @ 13e9e8  size 30
// callers: 127876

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


