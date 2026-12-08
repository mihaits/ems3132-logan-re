
//////// kwp_check_mem_access @ 124138  size 78
// callers: 123324 122fa8

/* [med/b16] validate [addr,len] against read-window (mode1) and/or write-window (mode0) cal tables;
   return 1 if allowed */

undefined2
kwp_check_mem_access
          (undefined2 param_1,undefined2 param_2,undefined1 param_3,undefined2 param_4,
          char unaff_00000000)

{
  char cVar1;
  undefined2 uVar2;
  
  if (((char)param_4 == '\0') ||
     (cVar1 = diag_mem_range_check(param_1,param_2,param_3,0,param_4), cVar1 == '\0')) {
    if ((unaff_00000000 == '\0') ||
       (cVar1 = diag_mem_range_check(param_1,param_2,param_3,1,param_4), cVar1 == '\0')) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



//////// diag_immo_status_bits @ 124186  size 58
// callers: 123c66 124208 123a9c 1235a8 123e70 123634 123b4e 124946 123dc2 123bc6 123d04 124250 123406

/* [med/b16] pack immobilizer gate status (immo_comm_state e34c, immo_status_word fd6e) into bits
   for diagnostic access checks */

undefined2 diag_immo_status_bits(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  sVar1 = immo_comm_state;
  uVar3 = immo_status_word;
  sVar2 = immo_comm_state;
  uVar4 = immo_status_word;
  return CONCAT11((char)((ushort)sVar1 >> 8),
                  (byte)((ushort)uVar3 >> 0xf) | (1 < sVar1) << 1 | (sVar2 < 2) << 2 |
                  ((uVar4 & 0x8000) == 0) << 3);
}



//////// kwp_immo_access_check @ 1241c0  size 62
// callers: 123c66 124208 122abc 123a9c 123e70 1238d0 123634 122fa8 123b4e 123324 123dc2 123bc6 123d04 124250 1241fe 123406 124268

/* [med/b16] evaluate record access byte (bit6/bit5) against immo authorization (immo_is_authorized,
   fd6c.7); return 1 if denied-ok/allowed */

undefined2 kwp_immo_access_check(ushort param_1)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  
  if ((param_1 & 0x40) == 0) {
    if ((param_1 & 0x20) == 0) {
      uVar3 = 1;
    }
    else {
      uVar1 = eng_throttle_flags;
      if (((uVar1 & 0x80) == 0) || (cVar2 = immo_is_authorized(), cVar2 == '\0')) {
        uVar3 = 1;
      }
      else {
        uVar3 = 0;
      }
    }
  }
  else {
    cVar2 = immo_is_authorized();
    if (cVar2 == '\0') {
      uVar3 = 1;
    }
    else {
      uVar3 = 0;
    }
  }
  return uVar3;
}



//////// kwp_immo_access_check_40 @ 1241fe  size 10
// callers: 

/* [med/b16] wrapper: kwp_immo_access_check(0x40) (immo-authorized gate) */

void kwp_immo_access_check_40(void)

{
  kwp_immo_access_check(0x40);
  return;
}



//////// kwp_immo_access_gate @ 124208  size 24
// callers: 

/* [med/b16] return allowed only if immo gate bits (124186)&3==0 and immo-authorized (1241c0(0x40))
    */

undefined2 kwp_immo_access_gate(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = diag_immo_status_bits();
  if ((uVar1 & 3) == 0) {
    uVar2 = kwp_immo_access_check(0x40);
    return uVar2;
  }
  return 0;
}



//////// obd_cond_engine_run_keyon_noimmo @ 124220  size 28
// callers: 

/* [med/b17] predicate: 1 when (fd20.10|fd20.11) and key-on (fd6c.7) and immo not authorized */

undefined1 obd_cond_engine_run_keyon_noimmo(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = fuel_cut_flags;
  if (((((uVar1 & 0x400) == 0) && (uVar1 = fuel_cut_flags, (uVar1 & 0x800) == 0)) ||
      (uVar1 = eng_throttle_flags, (uVar1 & 0x80) == 0)) ||
     (cVar2 = immo_is_authorized(), cVar2 != '\0')) {
    return 0;
  }
  return 1;
}



//////// obd_cond_engine_run_keyon @ 12423c  size 20
// callers: 

/* [med/b17] predicate: 1 when (fd20.10|fd20.11) and key-on (fd6c.7) */

undefined1 obd_cond_engine_run_keyon(void)

{
  ushort uVar1;
  
  uVar1 = fuel_cut_flags;
  if ((((uVar1 & 0x400) == 0) && (uVar1 = fuel_cut_flags, (uVar1 & 0x800) == 0)) ||
     (uVar1 = eng_throttle_flags, (uVar1 & 0x80) == 0)) {
    return 0;
  }
  return 1;
}



//////// obd_cond_immo_gate_a @ 124250  size 24
// callers: 

/* [med/b17] predicate: if immo_comm_state ok (124186&3==0) apply flag-0x40 immo gate (1241c0) */

undefined2 obd_cond_immo_gate_a(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = diag_immo_status_bits();
  if ((uVar1 & 3) == 0) {
    uVar2 = kwp_immo_access_check(0x40);
    return uVar2;
  }
  return 0;
}



//////// obd_cond_immo_gate_b @ 124268  size 10
// callers: 

/* [med/b17] predicate: apply flag-0x40 immo gate (1241c0), discards result */

void obd_cond_immo_gate_b(void)

{
  kwp_immo_access_check(0x40);
  return;
}



//////// diag_mem_range_check @ 124272  size 148
// callers: 124138

/* [high/b17] checks a (addr32,len) request against the Read (cal 0x5a28,9 ent) or Write (cal
   0x5a70,4 ent) address whitelist */

ushort diag_mem_range_check(ushort param_1,ushort param_2,ushort param_3,short param_4)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort in_r4;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  
  if (param_4 == 1) {
    uVar6 = (ushort)&kwp_rd_addr_windows;
    bVar5 = 4;
  }
  else {
    uVar6 = (ushort)&kwp_wr_addr_windows;
    bVar5 = 9;
  }
  bVar4 = 0;
  while( true ) {
    if (bVar5 <= bVar4) {
      return in_r4 & 0xff00;
    }
    in_r4 = *(ushort *)((uint3)(uVar6 & 0x3fff) + 0x108000);
    uVar2 = *(ushort *)((uint3)(uVar6 + 2 & 0x3fff) + 0x108000);
    uVar3 = *(ushort *)((uint3)(uVar6 + 4 & 0x3fff) + 0x108000);
    if ((uVar2 <= param_2 && (param_2 != uVar2 || in_r4 <= param_1)) &&
       (bVar1 = CARRY2(in_r4,uVar3), in_r4 = in_r4 + uVar3,
       uVar2 = uVar2 + *(short *)((uint3)(uVar6 + 6 & 0x3fff) + 0x108000) + (ushort)bVar1,
       uVar3 = (param_2 - (param_1 == 0)) + (ushort)CARRY2(param_1 - 1,param_3 & 0xff),
       uVar3 < uVar2 || uVar3 == uVar2 && (param_1 - 1) + (param_3 & 0xff) < in_r4)) break;
    uVar6 = uVar6 + 8;
    bVar4 = bVar4 + 1;
  }
  return CONCAT11((char)(in_r4 >> 8),1);
}



//////// immo_is_authorized @ 124306  size 26
// callers: 1241c0 124220

/* [high/b17] getter: fdfc.0 when immo enabled else e798.0; feeds KWP immo status and engine-enable
    */

ushort immo_is_authorized(void)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort in_r4;
  
  if ((immo_option_byte & 0x20) == 0) {
    uVar2 = engine_authorize_flags;
    return in_r4 & 0xff00 | uVar2 & 1;
  }
  uVar1 = immo_disabled_authorize;
  return CONCAT11((char)(in_r4 >> 8),uVar1) & 0xff01;
}



//////// obd_svc_session_abort @ 124320  size 34
// callers: 

/* [med/b17] resets OBD/KWP service state (clears fd06.7/.6, e0a0, fd16.9, fc6a=0x7a) and, if cal
   0x33c.0, queues msg via 11a9d2(3) */

ushort obd_svc_session_abort(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  diag_resp_cont_state = 0;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xffbf;
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xfdff;
  kwp_obd_src_addr = 0x7a;
  uVar1 = obd_iso_tx_enable & 1;
  if ((obd_iso_tx_enable & 1) != 0) {
    uVar1 = can_app_cmd_dispatch(3);
  }
  return uVar1;
}



//////// obd_service_dispatch @ 124342  size 194
// callers: 

/* [high/b17] OBD-II/ISO service dispatcher: matches request SID (fc1d) in 8-entry table 0x111a90,
   checks length, far-calls handler */

byte obd_service_dispatch(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  byte bVar7;
  ushort uVar8;
  bool bVar9;
  
  uVar8 = 0x5a90;
  bVar9 = false;
  bVar7 = 0;
  kwp_obd_src_addr = 0x7a;
  uVar6 = boot_mode_bits;
  boot_mode_bits = uVar6 & 0xff7f;
  diag_resp_cont_state = 0;
  cVar2 = kwp_resp_ready;
  if ((cVar2 == '\0') || (bVar4 = kwp_resp_ready, 7 < bVar4)) {
    bVar4 = kwp_neg_resp(0x12);
  }
  else {
    bVar4 = obd_iso_tx_enable & 1;
    if ((obd_iso_tx_enable & 1) != 0) {
      uVar3 = kwp_resp_ready;
      obd_saved_resp_len = uVar3;
      uVar6 = 1;
      while( true ) {
        bVar4 = kwp_resp_ready;
        bVar5 = (byte)uVar6;
        bVar1 = kwp_resp_ready;
        if (bVar5 != bVar1 && bVar4 <= bVar5) break;
        (&obd_saved_resp_len)[uVar6] = (&UNK_00fc1c)[uVar6];
        uVar6 = (ushort)(byte)(bVar5 + 1);
      }
      bVar4 = can_app_cmd_dispatch(4);
    }
    while ((bVar7 < 8 && (!bVar9))) {
      bVar4 = *(byte *)((uint3)(uVar8 & 0x3fff) + 0x108000);
      bVar1 = kwp_resp_sid;
      if (bVar4 == bVar1) {
        bVar9 = true;
        cVar2 = kwp_resp_ready;
        if (*(char *)((uint3)(uVar8 + 1 & 0x3fff) + 0x108000) == cVar2) {
          cVar2 = kwp_resp_sid;
          if (cVar2 == -0x7e) {
            uVar6 = flags_fd16;
            flags_fd16 = uVar6 | 0x200;
          }
          bVar4 = os_far_call();
        }
        else {
          bVar4 = kwp_neg_resp(0x12);
        }
      }
      else {
        bVar7 = bVar7 + 1;
        uVar8 = uVar8 + 6;
      }
    }
    if (!bVar9) {
      bVar4 = kwp_neg_resp(0x11);
    }
  }
  return bVar4;
}



//////// obd_resp_continue @ 124404  size 24
// callers: 

/* [med/b17] multi-frame OBD response continuation: switch on e0a0 page-state, calls mode 03/06/09
   paged handlers else finishes TX */

ushort obd_resp_continue(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  ushort uVar6;
  byte bVar7;
  
  uVar1 = diag_resp_cont_state;
  switch(uVar1) {
  case 1:
    uVar6 = diag_mode03_read_dtc();
    break;
  case 2:
  case 3:
    uVar6 = diag_mode06_test_results();
    break;
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
    uVar6 = diag_mode09_vehicle_info();
    break;
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
    uVar6 = diag_mode09_vehicle_info();
    break;
  default:
    uVar6 = obd_iso_tx_enable & 1;
    if ((obd_iso_tx_enable & 1) != 0) {
      uVar2 = obd_saved_resp_len;
      kwp_resp_ready = uVar2;
      uVar2 = obd_saved_resp_buf;
      kwp_obd_src_addr = uVar2;
      uVar6 = 1;
      while( true ) {
        bVar3 = kwp_resp_ready;
        bVar7 = (byte)uVar6;
        bVar4 = kwp_resp_ready;
        if (bVar7 != bVar4 && bVar3 <= bVar7) break;
        (&UNK_00fc1c)[uVar6] = (&obd_saved_resp_buf)[uVar6];
        uVar6 = (ushort)(byte)(bVar7 + 1);
      }
      uVar6 = can_app_cmd_dispatch(5);
      uVar5 = boot_mode_bits;
      boot_mode_bits = uVar5 & 0xff7f;
      uVar5 = flags_fd16;
      if ((uVar5 & 0x200) != 0) {
        uVar5 = boot_mode_bits;
        boot_mode_bits = uVar5 | 0x40;
      }
    }
  }
  return uVar6;
}



//////// obd_resp_continue_case1 @ 12441c  size 6
// callers: 

/* [high/b17] jump-table case (e0a0==1) of obd_resp_continue: calls mode03 handler 0x124900 */

void switchD_12441a::obd_resp_continue_case1(void)

{
  diag_mode03_read_dtc();
  return;
}



//////// obd_resp_continue_case2 @ 124422  size 6
// callers: 

/* [high/b17] jump-table case (e0a0==2/3) of obd_resp_continue: calls mode06 handler 0x124972 */

void switchD_12441a::obd_resp_continue_case2(void)

{
  diag_mode06_test_results();
  return;
}



//////// obd_resp_continue_case4 @ 124428  size 6
// callers: 

/* [high/b17] jump-table case (e0a0 4..8) of obd_resp_continue: calls mode09 handler 0x124a82 */

void switchD_12441a::obd_resp_continue_case4(void)

{
  diag_mode09_vehicle_info();
  return;
}



//////// obd_resp_continue_case9 @ 12442e  size 6
// callers: 

/* [high/b17] jump-table case (e0a0 9..0x10) of obd_resp_continue: calls mode09 handler 0x124a82 */

void switchD_12441a::obd_resp_continue_case9(void)

{
  diag_mode09_vehicle_info();
  return;
}



//////// obd_resp_finish_tx @ 124434  size 66
// callers: 

/* [med/b17] finalizes a queued OBD response: restores saved len/fc6a from f6b1/f6b2, 11a9d2(5),
   clears fd06.7, sets fd06.6 if StopComm pending */

ushort obd_resp_finish_tx(void)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  
  uVar5 = obd_iso_tx_enable & 1;
  if ((obd_iso_tx_enable & 1) != 0) {
    uVar1 = obd_saved_resp_len;
    kwp_resp_ready = uVar1;
    uVar1 = obd_saved_resp_buf;
    kwp_obd_src_addr = uVar1;
    uVar5 = 1;
    while( true ) {
      bVar2 = kwp_resp_ready;
      bVar6 = (byte)uVar5;
      bVar3 = kwp_resp_ready;
      if (bVar6 != bVar3 && bVar2 <= bVar6) break;
      (&UNK_00fc1c)[uVar5] = (&obd_saved_resp_buf)[uVar5];
      uVar5 = (ushort)(byte)(bVar6 + 1);
    }
    uVar5 = can_app_cmd_dispatch(5);
    uVar4 = boot_mode_bits;
    boot_mode_bits = uVar4 & 0xff7f;
    uVar4 = flags_fd16;
    if ((uVar4 & 0x200) != 0) {
      uVar4 = boot_mode_bits;
      boot_mode_bits = uVar4 | 0x40;
    }
  }
  return uVar5;
}



//////// obd_svc_stopcomm_clear @ 124476  size 18
// callers: 

/* [med/b17] clears StopCommunication-pending flag fd16.9 and, if cal 0x33c.0, queues msg via
   11a9d2(6) */

ushort obd_svc_stopcomm_clear(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xfdff;
  uVar1 = obd_iso_tx_enable & 1;
  if ((obd_iso_tx_enable & 1) != 0) {
    uVar1 = can_app_cmd_dispatch(6);
  }
  return uVar1;
}



//////// obd_calc_pid04_load @ 124488  size 148
// callers: 134fc0 12466c

/* [med/b17] computes OBD PID 0x04 calculated engine load byte into e09e from baro curve, e484 and
   divisor curve */

void obd_calc_pid04_load(void)

{
  uint uVar1;
  int iVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  bVar3 = load_baro_inv;
  obd_pid04_baro_arg = ~bVar3;
  uVar5 = lib_interp1d_u8_equidistant(0x2ee,0x5ac2,~bVar3);
  uVar6 = diag_model_load_filt;
  uVar1 = (uint)(uVar5 & 0xff) * (uint)uVar6;
  iVar2 = (uVar1 >> 7) + (uint)(((ushort)uVar1 & 0x40) >> 6);
  lib_axis_save_x();
  uVar4 = lib_interp1d_u8(0x2f7);
  uVar6 = lib_div_u32_u16_sat((short)iVar2,(short)((uint)iVar2 >> 0x10),uVar4,uVar4);
  if (0xff < uVar6) {
    uVar6 = 0xff;
  }
  obd_pid04_load = (char)uVar6;
  return;
}



//////// obd_mode01_read_current_data @ 12451c  size 30
// callers: 

/* [high/b17] OBD-II Mode 01 (service 0x01) ShowCurrentData handler; switch on PID (fc1e), fills
   fc1f.. response, resp SID 0x41 */

void obd_mode01_read_current_data(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  byte abStack_6 [2];
  undefined1 uStack_4;
  undefined1 uStack_3;
  
  uVar7 = 0;
  uVar6 = kwp_req_subfn;
  switch(uVar6) {
  case 0:
    kwp_resp_byte0 = obd_m01_pid00_support;
    kwp_resp_byte1 = DAT_1082d7;
    kwp_resp_byte2 = DAT_1082d8;
    kwp_resp_byte3 = DAT_1082d9;
    kwp_resp_ready = 6;
    break;
  case 1:
    uVar6 = dtc_count_stored();
    kwp_resp_byte0 = uVar6;
    uVar2 = diag_lamp_status;
    if ((uVar2 & 0x400) != 0) {
      bVar1 = kwp_resp_byte0;
      kwp_resp_byte0 = bVar1 | 0x80;
    }
    abStack_6[0] = obd_m01_pid01_monitor_cfg & 7;
    uVar2 = dtc_ff_control_word;
    if (((uVar2 & 0x800) == 0) && ((obd_m01_pid01_monitor_cfg & 1) != 0)) {
      abStack_6[0] = abStack_6[0] | 0x10;
    }
    uVar2 = dtc_ff_control_word;
    if (((uVar2 & 0x20) == 0) && ((obd_m01_pid01_monitor_cfg & 2) != 0)) {
      abStack_6[0] = abStack_6[0] | 0x20;
    }
    uVar2 = dtc_ff_control_word;
    if (((uVar2 & 1) == 0) && ((obd_m01_pid01_monitor_cfg & 4) != 0)) {
      abStack_6[0] = abStack_6[0] | 0x40;
    }
    kwp_resp_byte1 = abStack_6[0];
    kwp_resp_byte2 = obd_m01_pid01_readiness_cfg;
    uVar3 = DAT_00fd76;
    uVar4 = DAT_00fd76;
    bVar1 = ~((((byte)((ushort)uVar3 >> 8) & 0x10) == 0x10) << 7 |
             (((byte)((ushort)uVar4 >> 8) & 0x40) == 0x40) << 3) & obd_m01_pid01_readiness_cfg;
    obd_pid01_mil_status = bVar1;
    uVar2 = ff_capture_flags;
    if (((uVar2 & 0x4000) == 0) && ((obd_m01_pid01_readiness_cfg & 1) != 0)) {
      obd_pid01_mil_status = bVar1 | 1;
    }
    else {
      bVar1 = obd_pid01_mil_status;
      obd_pid01_mil_status = bVar1 & 0xfe;
    }
    uVar2 = dtc_ff_control_word;
    if (((uVar2 & 0x40) == 0) && ((obd_m01_pid01_readiness_cfg & 0x20) != 0)) {
      bVar1 = obd_pid01_mil_status;
      obd_pid01_mil_status = bVar1 | 0x20;
    }
    else {
      bVar1 = obd_pid01_mil_status;
      obd_pid01_mil_status = bVar1 & 0xdf;
    }
    uVar6 = obd_pid01_mil_status;
    kwp_resp_byte3 = uVar6;
    kwp_resp_ready = 6;
    break;
  default:
    uVar7 = 2;
    break;
  case 3:
    uVar3 = PSW;
    uVar2 = immo_status_word;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar2 & 0x80) >> 7 ^ 1) << 6;
    uVar5 = PSW;
    uVar2 = immo_status_word;
    kwp_resp_byte0 = (byte)((uVar5 & 0x40) >> 6) | (byte)(((uVar2 & 0x80) >> 7) << 1);
    kwp_resp_byte1 = 0;
    kwp_resp_ready = 4;
    break;
  case 4:
    obd_calc_pid04_load();
    uVar6 = obd_pid04_load;
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
    break;
  case 5:
    uVar6 = diag_pid_temp_conv(0);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
    break;
  case 6:
    uVar6 = lam_factor._1_1_;
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
    break;
  case 7:
    uVar6 = lam_adapt_mul;
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
    break;
  case 0xb:
    uVar6 = diag_pid_load_conv(0);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
    break;
  case 0xc:
    diag_pid0c_rpm_conv(0,&uStack_4);
    kwp_resp_byte0 = uStack_3;
    kwp_resp_byte1 = uStack_4;
    kwp_resp_ready = 4;
    break;
  case 0xd:
    uVar6 = diag_pid_byte_select(1);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
    break;
  case 0xe:
    ign_obd_pid0e_convert(abStack_6);
    kwp_resp_byte0 = abStack_6[0];
    kwp_resp_ready = 3;
    break;
  case 0xf:
    uVar6 = diag_pid_temp_conv(1);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
    break;
  case 0x11:
    uVar6 = diag_pid_byte_select(0);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
    break;
  case 0x13:
    kwp_resp_byte0 = obd_m01_pid13_o2_present;
    kwp_resp_ready = 3;
    break;
  case 0x14:
    diag_pid_o2_conv(1,abStack_6);
    kwp_resp_byte0 = abStack_6[0];
    uVar6 = lam_factor._1_1_;
    kwp_resp_byte1 = uVar6;
    kwp_resp_ready = 4;
    break;
  case 0x15:
    diag_pid_o2_conv(0,abStack_6);
    kwp_resp_byte0 = abStack_6[0];
    kwp_resp_byte1 = 0;
    kwp_resp_ready = 4;
    break;
  case 0x1c:
    kwp_resp_byte0 = obd_m01_pid1c_obd_standard;
    kwp_resp_ready = 3;
    break;
  case 0x20:
    kwp_resp_byte0 = obd_m01_pid20_support;
    kwp_resp_byte1 = DAT_1082db;
    kwp_resp_byte2 = DAT_1082dc;
    kwp_resp_byte3 = DAT_1082dd;
    kwp_resp_ready = 6;
    break;
  case 0x21:
    uVar6 = obd_mil_distance_hi;
    kwp_resp_byte0 = uVar6;
    uVar6 = obd_mil_distance_lo;
    kwp_resp_byte1 = uVar6;
    kwp_resp_ready = 4;
  }
  kwp_send_response(uVar7,0x41);
  return;
}



//////// obd_m01_pid00_case @ 12453a  size 42
// callers: 

/* [high/b17] Mode01 PID 0x00 case: supported-PIDs 01-20 bitmask from cal 0x2d6-0x2d9 */

void switchD_124538::obd_m01_pid00_case(void)

{
  kwp_resp_byte0 = obd_m01_pid00_support;
  kwp_resp_byte1 = DAT_1082d7;
  kwp_resp_byte2 = DAT_1082d8;
  kwp_resp_byte3 = DAT_1082d9;
  kwp_resp_ready = 6;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid01_case @ 124564  size 226
// callers: 

/* [high/b17] Mode01 PID 0x01 case: monitor status since DTC cleared (MIL + readiness), builds e0a2
    */

void switchD_124538::obd_m01_pid01_case(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined1 uVar5;
  byte bStack0000;
  
  uVar5 = dtc_count_stored();
  kwp_resp_byte0 = uVar5;
  uVar2 = diag_lamp_status;
  if ((uVar2 & 0x400) != 0) {
    bVar1 = kwp_resp_byte0;
    kwp_resp_byte0 = bVar1 | 0x80;
  }
  bStack0000 = obd_m01_pid01_monitor_cfg & 7;
  uVar2 = dtc_ff_control_word;
  if (((uVar2 & 0x800) == 0) && ((obd_m01_pid01_monitor_cfg & 1) != 0)) {
    bStack0000 = bStack0000 | 0x10;
  }
  uVar2 = dtc_ff_control_word;
  if (((uVar2 & 0x20) == 0) && ((obd_m01_pid01_monitor_cfg & 2) != 0)) {
    bStack0000 = bStack0000 | 0x20;
  }
  uVar2 = dtc_ff_control_word;
  if (((uVar2 & 1) == 0) && ((obd_m01_pid01_monitor_cfg & 4) != 0)) {
    bStack0000 = bStack0000 | 0x40;
  }
  kwp_resp_byte1 = bStack0000;
  kwp_resp_byte2 = obd_m01_pid01_readiness_cfg;
  uVar3 = DAT_00fd76;
  uVar4 = DAT_00fd76;
  bVar1 = ~((((byte)((ushort)uVar3 >> 8) & 0x10) == 0x10) << 7 |
           (((byte)((ushort)uVar4 >> 8) & 0x40) == 0x40) << 3) & obd_m01_pid01_readiness_cfg;
  obd_pid01_mil_status = bVar1;
  uVar2 = ff_capture_flags;
  if (((uVar2 & 0x4000) == 0) && ((obd_m01_pid01_readiness_cfg & 1) != 0)) {
    obd_pid01_mil_status = bVar1 | 1;
  }
  else {
    bVar1 = obd_pid01_mil_status;
    obd_pid01_mil_status = bVar1 & 0xfe;
  }
  uVar2 = dtc_ff_control_word;
  if (((uVar2 & 0x40) == 0) && ((obd_m01_pid01_readiness_cfg & 0x20) != 0)) {
    bVar1 = obd_pid01_mil_status;
    obd_pid01_mil_status = bVar1 | 0x20;
  }
  else {
    bVar1 = obd_pid01_mil_status;
    obd_pid01_mil_status = bVar1 & 0xdf;
  }
  uVar5 = obd_pid01_mil_status;
  kwp_resp_byte3 = uVar5;
  kwp_resp_ready = 6;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid03_case @ 124646  size 38
// callers: 

/* [med/b17] Mode01 PID 0x03 case: fuel-system status derived from immo_status_word/PSW */

void switchD_124538::obd_m01_pid03_case(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = PSW;
  uVar1 = immo_status_word;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 0x80) >> 7 ^ 1) << 6;
  uVar3 = PSW;
  uVar1 = immo_status_word;
  kwp_resp_byte0 = (byte)((uVar3 & 0x40) >> 6) | (byte)(((uVar1 & 0x80) >> 7) << 1);
  kwp_resp_byte1 = 0;
  kwp_resp_ready = 4;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid04_case @ 12466c  size 22
// callers: 

/* [high/b17] Mode01 PID 0x04 case: calculated engine load (calls obd_calc_pid04_load, returns e09e)
    */

void switchD_124538::obd_m01_pid04_case(void)

{
  undefined1 uVar1;
  
  obd_calc_pid04_load();
  uVar1 = obd_pid04_load;
  kwp_resp_byte0 = uVar1;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid05_case @ 124682  size 20
// callers: 

/* [high/b17] Mode01 PID 0x05 case: engine coolant temp (124f5e(0)) */

void switchD_124538::obd_m01_pid05_case(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_pid_temp_conv(0);
  kwp_resp_byte0 = uVar1;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid06_case @ 124696  size 18
// callers: 

/* [high/b17] Mode01 PID 0x06 case: short-term fuel trim bank1 (lam_factor hi byte) */

void switchD_124538::obd_m01_pid06_case(void)

{
  undefined1 uVar1;
  
  uVar1 = lam_factor._1_1_;
  kwp_resp_byte0 = uVar1;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid07_case @ 1246a8  size 18
// callers: 

/* [high/b17] Mode01 PID 0x07 case: long-term fuel trim bank1 (lam_adapt_mul) */

void switchD_124538::obd_m01_pid07_case(void)

{
  undefined1 uVar1;
  
  uVar1 = lam_adapt_mul;
  kwp_resp_byte0 = uVar1;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid0b_case @ 1246ba  size 20
// callers: 

/* [high/b17] Mode01 PID 0x0B case: intake manifold absolute pressure (124fa8(0)) */

void switchD_124538::obd_m01_pid0b_case(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_pid_load_conv(0);
  kwp_resp_byte0 = uVar1;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid0c_case @ 1246ce  size 34
// callers: 

/* [high/b17] Mode01 PID 0x0C case: engine RPM (124ff0(0)) */

void switchD_124538::obd_m01_pid0c_case(undefined2 param_1)

{
  diag_pid0c_rpm_conv(0,&param_1);
  kwp_resp_byte0 = param_1._1_1_;
  kwp_resp_byte1 = (undefined1)param_1;
  kwp_resp_ready = 4;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid0d_case @ 1246f0  size 18
// callers: 

/* [high/b17] Mode01 PID 0x0D case: vehicle speed (12507e(1)) */

void switchD_124538::obd_m01_pid0d_case(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_pid_byte_select(1);
  kwp_resp_byte0 = uVar1;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid0e_case @ 124702  size 18
// callers: 

/* [high/b17] Mode01 PID 0x0E case: timing advance (ign_obd_pid0e_convert) */

void switchD_124538::obd_m01_pid0e_case(undefined1 unaff_00000000)

{
  ign_obd_pid0e_convert();
  kwp_resp_byte0 = unaff_00000000;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid0f_case @ 124714  size 18
// callers: 

/* [high/b17] Mode01 PID 0x0F case: intake air temperature (124f5e(1)) */

void switchD_124538::obd_m01_pid0f_case(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_pid_temp_conv(1);
  kwp_resp_byte0 = uVar1;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid11_case @ 124726  size 18
// callers: 

/* [high/b17] Mode01 PID 0x11 case: throttle position (12507e(0)) */

void switchD_124538::obd_m01_pid11_case(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_pid_byte_select(0);
  kwp_resp_byte0 = uVar1;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid13_case @ 124738  size 16
// callers: 

/* [high/b17] Mode01 PID 0x13 case: O2 sensors present (cal 0x2e1) */

void switchD_124538::obd_m01_pid13_case(void)

{
  kwp_resp_byte0 = obd_m01_pid13_o2_present;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid14_case @ 124748  size 28
// callers: 

/* [high/b17] Mode01 PID 0x14 case: O2 sensor B1S1 voltage + STFT (12503c(1), lam_factor) */

void switchD_124538::obd_m01_pid14_case(undefined1 unaff_00000000)

{
  undefined1 uVar1;
  
  diag_pid_o2_conv(1);
  kwp_resp_byte0 = unaff_00000000;
  uVar1 = lam_factor._1_1_;
  kwp_resp_byte1 = uVar1;
  kwp_resp_ready = 4;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid15_case @ 124764  size 24
// callers: 

/* [high/b17] Mode01 PID 0x15 case: O2 sensor B1S2 voltage (12503c(0)) */

void switchD_124538::obd_m01_pid15_case(undefined1 unaff_00000000)

{
  diag_pid_o2_conv(0);
  kwp_resp_byte0 = unaff_00000000;
  kwp_resp_byte1 = 0;
  kwp_resp_ready = 4;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid1c_case @ 12477c  size 16
// callers: 

/* [high/b17] Mode01 PID 0x1C case: OBD standard this vehicle conforms to (cal 0x2e0) */

void switchD_124538::obd_m01_pid1c_case(void)

{
  kwp_resp_byte0 = obd_m01_pid1c_obd_standard;
  kwp_resp_ready = 3;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid20_case @ 12478c  size 40
// callers: 

/* [high/b17] Mode01 PID 0x20 case: supported-PIDs 21-40 bitmask (cal 0x2da-0x2dd) */

void switchD_124538::obd_m01_pid20_case(void)

{
  kwp_resp_byte0 = obd_m01_pid20_support;
  kwp_resp_byte1 = DAT_1082db;
  kwp_resp_byte2 = DAT_1082dc;
  kwp_resp_byte3 = DAT_1082dd;
  kwp_resp_ready = 6;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid21_case @ 1247b4  size 24
// callers: 

/* [high/b17] Mode01 PID 0x21 case: distance traveled with MIL on (e70d:e70c) */

void switchD_124538::obd_m01_pid21_case(void)

{
  undefined1 uVar1;
  
  uVar1 = obd_mil_distance_hi;
  kwp_resp_byte0 = uVar1;
  uVar1 = obd_mil_distance_lo;
  kwp_resp_byte1 = uVar1;
  kwp_resp_ready = 4;
  kwp_send_response(0x41);
  return;
}



//////// obd_m01_pid_unsupported_case @ 1247cc  size 18
// callers: 

/* [high/b17] Mode01 default/unsupported-PID case: negative response code 2 via 124f18(2,0x41) */

void switchD_124538::obd_m01_pid_unsupported_case(void)

{
  kwp_send_response(2,0x41);
  return;
}



//////// obd_mode02_read_freeze_frame @ 1247de  size 38
// callers: 

/* [high/b17] OBD-II Mode 02 (service 0x02) ReadFreezeFrameData handler; frame# must be 0, switch on
   PID (fc1e), resp SID 0x42 */

void obd_mode02_read_freeze_frame(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  undefined1 uStack_4;
  undefined1 uStack_3;
  
  uVar6 = 0;
  cVar1 = kwp_resp_byte0;
  if (cVar1 == '\0') {
    uVar5 = kwp_req_subfn;
    switch(uVar5) {
    case 0:
      kwp_resp_byte1 = obd_m02_pid00_support;
      kwp_resp_byte2 = DAT_1082e3;
      kwp_resp_byte3 = DAT_1082e4;
      kwp_resp_byte4 = DAT_1082e5;
      kwp_resp_ready = 7;
      break;
    default:
      uVar6 = 2;
      break;
    case 2:
      uVar5 = obd_ff_dtc._1_1_;
      kwp_resp_byte1 = uVar5;
      uVar5 = obd_ff_dtc._0_1_;
      kwp_resp_byte2 = uVar5;
      kwp_resp_ready = 5;
      break;
    case 3:
      uVar3 = PSW;
      uVar2 = ff_capture_flags;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | (uVar2 >> 0xf ^ 1) << 6;
      uVar4 = PSW;
      uVar2 = ff_capture_flags;
      kwp_resp_byte1 = (byte)((uVar4 & 0x40) >> 6) | (byte)((uVar2 >> 0xf) << 1);
      kwp_resp_byte2 = 0;
      kwp_resp_ready = 5;
      break;
    case 4:
      uVar5 = obd_ff_load;
      kwp_resp_byte1 = uVar5;
      kwp_resp_ready = 4;
      break;
    case 5:
      uVar5 = diag_pid_temp_conv(2);
      kwp_resp_byte1 = uVar5;
      kwp_resp_ready = 4;
      break;
    case 6:
      uVar5 = diag_ff_stft;
      kwp_resp_byte1 = uVar5;
      kwp_resp_ready = 4;
      break;
    case 7:
      uVar5 = diag_ff_ltft;
      kwp_resp_byte1 = uVar5;
      kwp_resp_ready = 4;
      break;
    case 0xb:
      uVar5 = diag_pid_load_conv(1);
      kwp_resp_byte1 = uVar5;
      kwp_resp_ready = 4;
      break;
    case 0xc:
      diag_pid0c_rpm_conv(1,&uStack_4);
      kwp_resp_byte1 = uStack_3;
      kwp_resp_byte2 = uStack_4;
      kwp_resp_ready = 5;
      break;
    case 0xd:
      uVar5 = diag_pid_byte_select(2);
      kwp_resp_byte1 = uVar5;
      kwp_resp_ready = 4;
    }
  }
  else {
    uVar6 = 2;
  }
  kwp_send_response(uVar6,0x42);
  return;
}



//////// obd_m02_sub00_case @ 124804  size 40
// callers: 

/* [high/b17] Mode02 PID 0x00 case: supported-PIDs bitmask from cal 0x2e2-0x2e5 */

void switchD_124802::obd_m02_sub00_case(void)

{
  kwp_resp_byte1 = obd_m02_pid00_support;
  kwp_resp_byte2 = DAT_1082e3;
  kwp_resp_byte3 = DAT_1082e4;
  kwp_resp_byte4 = DAT_1082e5;
  kwp_resp_ready = 7;
  kwp_send_response(0x42);
  return;
}



//////// obd_m02_sub02_case @ 12482c  size 24
// callers: 

/* [high/b17] Mode02 PID 0x02 case: DTC that caused the stored freeze frame (e710) */

void switchD_124802::obd_m02_sub02_case(void)

{
  undefined1 uVar1;
  
  uVar1 = obd_ff_dtc._1_1_;
  kwp_resp_byte1 = uVar1;
  uVar1 = obd_ff_dtc._0_1_;
  kwp_resp_byte2 = uVar1;
  kwp_resp_ready = 5;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid03_fuelsys @ 124844  size 36
// callers: 

/* [med/b18] Mode02 PID0x03 freeze-frame fuel-system status from FDD2.15 flag (2 bytes) */

void switchD_124802::diag_m02_pid03_fuelsys(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = PSW;
  uVar1 = ff_capture_flags;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | (uVar1 >> 0xf ^ 1) << 6;
  uVar3 = PSW;
  uVar1 = ff_capture_flags;
  kwp_resp_byte1 = (byte)((uVar3 & 0x40) >> 6) | (byte)((uVar1 >> 0xf) << 1);
  kwp_resp_byte2 = 0;
  kwp_resp_ready = 5;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid04_load @ 124868  size 16
// callers: 

/* [high/b18] Mode02 PID0x04 freeze-frame calculated load = diag_ff_load (e68c) */

void switchD_124802::diag_m02_pid04_load(void)

{
  undefined1 uVar1;
  
  uVar1 = obd_ff_load;
  kwp_resp_byte1 = uVar1;
  kwp_resp_ready = 4;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid05_coolant @ 124878  size 18
// callers: 

/* [high/b18] Mode02 PID0x05 freeze-frame coolant temp via diag_pid_temp_conv(2) */

void switchD_124802::diag_m02_pid05_coolant(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_pid_temp_conv(2);
  kwp_resp_byte1 = uVar1;
  kwp_resp_ready = 4;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid06_stft @ 12488a  size 16
// callers: 

/* [high/b18] Mode02 PID0x06 freeze-frame short fuel trim = diag_ff_stft (e68d) */

void switchD_124802::diag_m02_pid06_stft(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_ff_stft;
  kwp_resp_byte1 = uVar1;
  kwp_resp_ready = 4;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid07_ltft @ 12489a  size 16
// callers: 

/* [high/b18] Mode02 PID0x07 freeze-frame long fuel trim = diag_ff_ltft (e68e) */

void switchD_124802::diag_m02_pid07_ltft(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_ff_ltft;
  kwp_resp_byte1 = uVar1;
  kwp_resp_ready = 4;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid0b_map @ 1248aa  size 18
// callers: 

/* [high/b18] Mode02 PID0x0B freeze-frame intake MAP via diag_pid_load_conv(1) */

void switchD_124802::diag_m02_pid0b_map(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_pid_load_conv(1);
  kwp_resp_byte1 = uVar1;
  kwp_resp_ready = 4;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid0c_rpm @ 1248bc  size 28
// callers: 

/* [high/b18] Mode02 PID0x0C freeze-frame RPM via diag_pid0c_rpm_conv(1), 2 bytes */

void switchD_124802::diag_m02_pid0c_rpm(undefined2 unaff_00000000)

{
  diag_pid0c_rpm_conv(1);
  kwp_resp_byte1 = unaff_00000000._1_1_;
  kwp_resp_byte2 = (undefined1)unaff_00000000;
  kwp_resp_ready = 5;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid0d_speed @ 1248d8  size 18
// callers: 

/* [high/b18] Mode02 PID0x0D freeze-frame vehicle speed via diag_pid_byte_select(2) */

void switchD_124802::diag_m02_pid0d_speed(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_pid_byte_select(2);
  kwp_resp_byte1 = uVar1;
  kwp_resp_ready = 4;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid_unsupported_a @ 1248ea  size 4
// callers: 

/* [med/b18] Mode02 unsupported-PID stub: negative response 0x12 (jump-table filler) */

void switchD_124802::diag_m02_pid_unsupported_a(void)

{
  kwp_send_response(2,0x42);
  return;
}



//////// diag_m02_pid_unsupported_b @ 1248ee  size 18
// callers: 

/* [med/b18] Mode02 unsupported-PID stub: negative response 0x12 */

void diag_m02_pid_unsupported_b(void)

{
  kwp_send_response(2,0x42);
  return;
}



//////// diag_mode03_read_dtc @ 124900  size 70
// callers: 12441c

/* [high/b18] OBD Mode0x03 read stored DTCs (resp SID 0x43), multi-frame via diag_resp_cont_state */

void diag_mode03_read_dtc(void)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  undefined1 unaff_RL6;
  
  sVar1 = diag_resp_cont_state;
  if (sVar1 == 0) {
    unaff_RL6 = 1;
  }
  else if (sVar1 == 1) {
    unaff_RL6 = 0;
  }
  cVar3 = dtc_read_stored_list(unaff_RL6,0xfc1e);
  if (cVar3 == '\0') {
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 & 0xff7f;
    diag_resp_cont_state = 0;
  }
  else {
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 | 0x80;
    diag_resp_cont_state = 1;
  }
  kwp_resp_ready = 7;
  kwp_send_response(0,0x43);
  return;
}



//////// diag_mode04_clear_dtc @ 124946  size 44
// callers: 

/* [high/b18] OBD Mode0x04 clear DTCs (resp SID 0x44); calls clear-DTC fn when not inhibited */

void diag_mode04_clear_dtc(void)

{
  bool bVar1;
  ushort uVar2;
  
  uVar2 = diag_immo_status_bits();
  bVar1 = (uVar2 & 3) != 0;
  if (!bVar1) {
    dtc_clear_and_rebuild(0);
    kwp_resp_ready = 1;
  }
  kwp_send_response(bVar1,0x44);
  return;
}



//////// diag_mode06_test_results @ 124972  size 272
// callers: 124422

/* [high/b18] OBD Mode0x06 on-board monitor test results (resp SID 0x46) */

void diag_mode06_test_results(void)

{
  short sVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  uVar6 = 0;
  cVar2 = kwp_req_subfn;
  if (cVar2 == '\0') {
    kwp_resp_byte0 = 0xff;
    kwp_resp_byte1 = diag_m06_pid00_support;
    kwp_resp_byte2 = DAT_1082e7;
    kwp_resp_byte3 = DAT_1082e8;
    kwp_resp_byte4 = DAT_1082e9;
  }
  else if (cVar2 == '\x01') {
    sVar1 = diag_resp_cont_state;
    if (sVar1 == 0) {
      kwp_resp_byte0 = 0;
      kwp_resp_byte1 = 0;
      uVar3 = diag_m06_result_lo;
      kwp_resp_byte2 = uVar3;
      kwp_resp_byte3 = 0;
      uVar3 = diag_m06_result_hi;
      kwp_resp_byte4 = uVar3;
      uVar5 = boot_mode_bits;
      boot_mode_bits = uVar5 | 0x80;
      diag_resp_cont_state = 2;
    }
    else if (sVar1 == 2) {
      kwp_resp_byte0 = 0x81;
      kwp_resp_byte1 = 0;
      cVar2 = diag_m06_val_a;
      kwp_resp_byte2 = cVar2 + -0x80;
      kwp_resp_byte3 = 0;
      cVar2 = diag_m06_val_max;
      kwp_resp_byte4 = cVar2 + -0x80;
      uVar5 = boot_mode_bits;
      boot_mode_bits = uVar5 | 0x80;
      diag_resp_cont_state = 3;
    }
    else if (sVar1 == 3) {
      kwp_resp_byte0 = 1;
      kwp_resp_byte1 = 0;
      cVar2 = diag_m06_val_a;
      kwp_resp_byte2 = cVar2 + -0x80;
      kwp_resp_byte3 = 0;
      cVar2 = diag_m06_val_min;
      kwp_resp_byte4 = cVar2 + -0x80;
      uVar5 = boot_mode_bits;
      boot_mode_bits = uVar5 & 0xff7f;
      diag_resp_cont_state = 0;
    }
    else {
      uVar5 = boot_mode_bits;
      boot_mode_bits = uVar5 & 0xff7f;
      diag_resp_cont_state = 0;
    }
  }
  else if (cVar2 == '\x02') {
    kwp_resp_byte0 = 0;
    kwp_resp_byte1 = 0;
    uVar4 = diag_catmon_result_integ;
    kwp_resp_byte2 = (char)((ushort)uVar4 >> 8);
    kwp_resp_byte3 = 0;
    uVar3 = diag_catmon_result_status;
    kwp_resp_byte4 = uVar3;
  }
  else {
    uVar6 = 2;
  }
  kwp_resp_ready = 7;
  kwp_send_response(uVar6,0x46);
  return;
}



//////// diag_mode09_vehicle_info @ 124a82  size 112
// callers: 124428 12442e

/* [high/b18] OBD Mode0x09 vehicle information dispatcher (resp SID 0x49), INFOTYPE sub-handler */

void diag_mode09_vehicle_info(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar4 = 0;
  uVar2 = kwp_req_subfn;
  switch(uVar2) {
  case 0:
    kwp_resp_byte0 = 1;
    kwp_resp_byte1 = diag_m09_infotype00_support;
    kwp_resp_byte2 = DAT_1082eb;
    kwp_resp_byte3 = DAT_1082ec;
    kwp_resp_byte4 = DAT_1082ed;
    kwp_resp_ready = 7;
    break;
  case 1:
    kwp_resp_byte0 = 5;
    kwp_resp_ready = 3;
    break;
  case 2:
    uVar1 = diag_resp_cont_state;
    if (uVar1 < 8) {
                    /* WARNING: Could not recover jumptable at 0x124aee. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)(uVar1 * 2 + 0x52cc & 0x3fff) | 0x120000))();
      return;
    }
    uVar1 = boot_mode_bits;
    boot_mode_bits = uVar1 & 0xff7f;
    diag_resp_cont_state = 0;
    kwp_resp_ready = 7;
    break;
  case 3:
    kwp_resp_byte0 = 8;
    kwp_resp_ready = 3;
    break;
  case 4:
    uVar1 = diag_resp_cont_state;
    if (uVar1 < 0x10) {
                    /* WARNING: Could not recover jumptable at 0x124c06. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)(uVar1 * 2 + 0x52dc & 0x3fff) | 0x120000))();
      return;
    }
    uVar1 = boot_mode_bits;
    boot_mode_bits = uVar1 & 0xff7f;
    diag_resp_cont_state = 0;
    kwp_resp_ready = 7;
    break;
  case 5:
    kwp_resp_byte0 = 1;
    kwp_resp_byte1 = 1;
    kwp_resp_ready = 4;
    break;
  case 6:
    uVar1 = flags_fd1e;
    if ((uVar1 & 0x1000) == 0) {
      uVar1 = cks_memcheck_flags;
      if ((uVar1 & 8) == 0) {
        uVar4 = 3;
      }
      else {
        diag_perf_state = 0;
        uVar3 = cks_cal_crc;
        Ram00e30c = uVar3;
        kwp_resp_byte0 = 1;
        kwp_resp_byte1 = 0;
        kwp_resp_byte2 = 0;
        uVar2 = diag_perf_counter_hi;
        kwp_resp_byte3 = uVar2;
        uVar2 = diag_perf_counter;
        kwp_resp_byte4 = uVar2;
        kwp_resp_ready = 7;
      }
    }
    else {
      uVar4 = 1;
    }
    break;
  default:
    uVar4 = 2;
  }
  kwp_send_response(uVar4,0x49);
  return;
}



//////// diag_m09_vin_msg1 @ 124af0  size 36
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 1 (3 pad + VIN[0]=diag_vin 0x110110) */

void diag_m09_vin_msg1(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 1;
  kwp_resp_byte1 = 0;
  kwp_resp_byte2 = 0;
  kwp_resp_byte3 = 0;
  kwp_resp_byte4 = DAT_110110;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 4;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_vin_msg2 @ 124b14  size 48
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 2 (diag_vin 0x110111..114) */

void diag_m09_vin_msg2(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 2;
  kwp_resp_byte1 = DAT_110111;
  kwp_resp_byte2 = DAT_110112;
  kwp_resp_byte3 = DAT_110113;
  kwp_resp_byte4 = DAT_110114;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 5;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_vin_msg3 @ 124b44  size 48
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 3 (diag_vin 0x110115..118) */

void diag_m09_vin_msg3(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 3;
  kwp_resp_byte1 = DAT_110115;
  kwp_resp_byte2 = DAT_110116;
  kwp_resp_byte3 = DAT_110117;
  kwp_resp_byte4 = DAT_110118;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 6;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_vin_msg4 @ 124b74  size 48
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 4 (diag_vin 0x110119..11c) */

void diag_m09_vin_msg4(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 4;
  kwp_resp_byte1 = DAT_110119;
  kwp_resp_byte2 = DAT_11011a;
  kwp_resp_byte3 = DAT_11011b;
  kwp_resp_byte4 = DAT_11011c;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 7;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_vin_msg5 @ 124ba4  size 46
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 5 (diag_vin 0x11011d..120), ends sequence */

void diag_m09_vin_msg5(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 5;
  kwp_resp_byte1 = DAT_11011d;
  kwp_resp_byte2 = DAT_11011e;
  kwp_resp_byte3 = DAT_11011f;
  kwp_resp_byte4 = DAT_110120;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  diag_resp_cont_state = 0;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_seq_reset @ 124bd2  size 16
// callers: 

/* [high/b18] Mode09 sequence terminator: clears cont-state/boot bit7 (VIN table entry) */

void diag_m09_seq_reset(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  diag_resp_cont_state = 0;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_infotype03_count @ 124be2  size 16
// callers: 

/* [med/b18] Mode09 INFOTYPE03 CALID message count = 8 */

void switchD_124a9c::diag_m09_infotype03_count(void)

{
  kwp_resp_byte0 = 8;
  kwp_resp_ready = 3;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_cvn_frame @ 124bf2  size 22
// callers: 

/* [med/b18] Mode09 CVN frame builder: bytes from diag_calid_cvn_data rendered ASCII-hex */

void switchD_124a9c::diag_m09_cvn_frame(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  char cVar4;
  
  uVar2 = diag_resp_cont_state;
  switch(uVar2) {
  case 0:
    kwp_resp_byte0 = 1;
    bVar1 = diag_calid_cvn_data >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte1 = cVar4;
    if ((diag_calid_cvn_data & 0xf) < 10) {
      cVar4 = (diag_calid_cvn_data & 0xf) + 0x30;
    }
    else {
      cVar4 = (diag_calid_cvn_data & 0xf) + 0x37;
    }
    kwp_resp_byte2 = cVar4;
    bVar1 = DAT_10a373 >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte3 = cVar4;
    if ((DAT_10a373 & 0xf) < 10) {
      cVar4 = (DAT_10a373 & 0xf) + 0x30;
    }
    else {
      cVar4 = (DAT_10a373 & 0xf) + 0x37;
    }
    kwp_resp_byte4 = cVar4;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 9;
    break;
  default:
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 & 0xff7f;
    diag_resp_cont_state = 0;
    break;
  case 9:
    kwp_resp_byte0 = 2;
    bVar1 = DAT_10a374 >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte1 = cVar4;
    if ((DAT_10a374 & 0xf) < 10) {
      cVar4 = (DAT_10a374 & 0xf) + 0x30;
    }
    else {
      cVar4 = (DAT_10a374 & 0xf) + 0x37;
    }
    kwp_resp_byte2 = cVar4;
    bVar1 = DAT_10a375 >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte3 = cVar4;
    if ((DAT_10a375 & 0xf) < 10) {
      cVar4 = (DAT_10a375 & 0xf) + 0x30;
    }
    else {
      cVar4 = (DAT_10a375 & 0xf) + 0x37;
    }
    kwp_resp_byte4 = cVar4;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 10;
    break;
  case 10:
    kwp_resp_byte0 = 3;
    bVar1 = (byte)PTR_DAT_10a376 >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte1 = cVar4;
    if (((byte)PTR_DAT_10a376 & 0xf) < 10) {
      cVar4 = ((byte)PTR_DAT_10a376 & 0xf) + 0x30;
    }
    else {
      cVar4 = ((byte)PTR_DAT_10a376 & 0xf) + 0x37;
    }
    kwp_resp_byte2 = cVar4;
    kwp_resp_byte3 = 0;
    kwp_resp_byte4 = 0;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 0xb;
    break;
  case 0xb:
    kwp_resp_byte0 = 4;
    kwp_resp_byte1 = 0;
    kwp_resp_byte2 = 0;
    kwp_resp_byte3 = 0;
    kwp_resp_byte4 = 0;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 0xc;
    break;
  case 0xc:
    kwp_resp_byte0 = 5;
    kwp_resp_byte1 = DAT_10a37c;
    kwp_resp_byte2 = DAT_10a37d;
    kwp_resp_byte3 = DAT_10a37e;
    kwp_resp_byte4 = DAT_10a37f;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 0xd;
    break;
  case 0xd:
    kwp_resp_byte0 = 6;
    kwp_resp_byte1 = DAT_10a380;
    kwp_resp_byte2 = DAT_10a381;
    kwp_resp_byte3 = DAT_10a382;
    kwp_resp_byte4 = DAT_10a383;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 0xe;
    break;
  case 0xe:
    kwp_resp_byte0 = 7;
    kwp_resp_byte1 = DAT_10a384;
    kwp_resp_byte2 = DAT_10a385;
    kwp_resp_byte3 = DAT_10a386;
    kwp_resp_byte4 = DAT_10a387;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 0xf;
    break;
  case 0xf:
    kwp_resp_byte0 = 8;
    kwp_resp_byte1 = DAT_10a388;
    kwp_resp_byte2 = DAT_10a389;
    kwp_resp_byte3 = DAT_10a38a;
    kwp_resp_byte4 = DAT_10a38b;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 & 0xff7f;
    diag_resp_cont_state = 0;
  }
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_cvn_msg1 @ 124c08  size 170
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CVN message 1: ASCII-hex of cvn bytes 0x2372/0x2373 */

void switchD_124c06::diag_m09_cvn_msg1(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  kwp_resp_byte0 = 1;
  bVar1 = diag_calid_cvn_data >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte1 = cVar3;
  if ((diag_calid_cvn_data & 0xf) < 10) {
    cVar3 = (diag_calid_cvn_data & 0xf) + 0x30;
  }
  else {
    cVar3 = (diag_calid_cvn_data & 0xf) + 0x37;
  }
  kwp_resp_byte2 = cVar3;
  bVar1 = DAT_10a373 >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte3 = cVar3;
  if ((DAT_10a373 & 0xf) < 10) {
    cVar3 = (DAT_10a373 & 0xf) + 0x30;
  }
  else {
    cVar3 = (DAT_10a373 & 0xf) + 0x37;
  }
  kwp_resp_byte4 = cVar3;
  uVar2 = boot_mode_bits;
  boot_mode_bits = uVar2 | 0x80;
  diag_resp_cont_state = 9;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_cvn_msg2 @ 124cb2  size 170
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CVN message 2: ASCII-hex of cvn bytes 0x2374/0x2375 */

void switchD_124c06::diag_m09_cvn_msg2(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  kwp_resp_byte0 = 2;
  bVar1 = DAT_10a374 >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte1 = cVar3;
  if ((DAT_10a374 & 0xf) < 10) {
    cVar3 = (DAT_10a374 & 0xf) + 0x30;
  }
  else {
    cVar3 = (DAT_10a374 & 0xf) + 0x37;
  }
  kwp_resp_byte2 = cVar3;
  bVar1 = DAT_10a375 >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte3 = cVar3;
  if ((DAT_10a375 & 0xf) < 10) {
    cVar3 = (DAT_10a375 & 0xf) + 0x30;
  }
  else {
    cVar3 = (DAT_10a375 & 0xf) + 0x37;
  }
  kwp_resp_byte4 = cVar3;
  uVar2 = boot_mode_bits;
  boot_mode_bits = uVar2 | 0x80;
  diag_resp_cont_state = 10;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg3 @ 124d5c  size 100
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 3: ASCII-hex of cal 0x2376 */

void switchD_124c06::diag_m09_calid_msg3(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  kwp_resp_byte0 = 3;
  bVar1 = (byte)PTR_DAT_10a376 >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte1 = cVar3;
  if (((byte)PTR_DAT_10a376 & 0xf) < 10) {
    cVar3 = ((byte)PTR_DAT_10a376 & 0xf) + 0x30;
  }
  else {
    cVar3 = ((byte)PTR_DAT_10a376 & 0xf) + 0x37;
  }
  kwp_resp_byte2 = cVar3;
  kwp_resp_byte3 = 0;
  kwp_resp_byte4 = 0;
  uVar2 = boot_mode_bits;
  boot_mode_bits = uVar2 | 0x80;
  diag_resp_cont_state = 0xb;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg4 @ 124dc0  size 32
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 4 (all zero) */

void switchD_124c06::diag_m09_calid_msg4(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 4;
  kwp_resp_byte1 = 0;
  kwp_resp_byte2 = 0;
  kwp_resp_byte3 = 0;
  kwp_resp_byte4 = 0;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 0xc;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg5 @ 124de0  size 48
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 5 (cal 0x237c..237f) */

void switchD_124c06::diag_m09_calid_msg5(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 5;
  kwp_resp_byte1 = DAT_10a37c;
  kwp_resp_byte2 = DAT_10a37d;
  kwp_resp_byte3 = DAT_10a37e;
  kwp_resp_byte4 = DAT_10a37f;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 0xd;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg6 @ 124e10  size 48
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 6 (cal 0x2380..2383) */

void switchD_124c06::diag_m09_calid_msg6(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 6;
  kwp_resp_byte1 = DAT_10a380;
  kwp_resp_byte2 = DAT_10a381;
  kwp_resp_byte3 = DAT_10a382;
  kwp_resp_byte4 = DAT_10a383;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 0xe;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg7 @ 124e40  size 48
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 7 (cal 0x2384..2387) */

void switchD_124c06::diag_m09_calid_msg7(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 7;
  kwp_resp_byte1 = DAT_10a384;
  kwp_resp_byte2 = DAT_10a385;
  kwp_resp_byte3 = DAT_10a386;
  kwp_resp_byte4 = DAT_10a387;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 0xf;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg8 @ 124e70  size 46
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 8 (cal 0x2388..238b), ends sequence */

void switchD_124c06::diag_m09_calid_msg8(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 8;
  kwp_resp_byte1 = DAT_10a388;
  kwp_resp_byte2 = DAT_10a389;
  kwp_resp_byte3 = DAT_10a38a;
  kwp_resp_byte4 = DAT_10a38b;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  diag_resp_cont_state = 0;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_seq_reset @ 124e9e  size 14
// callers: 

/* [high/b18] Mode09 CALID sequence terminator (clears cont-state/boot bit7) */

void switchD_124c06::diag_m09_calid_seq_reset(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  diag_resp_cont_state = 0;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_infotype05_count @ 124eac  size 18
// callers: 

/* [med/b18] Mode09 INFOTYPE05 CVN message count = 1 */

void switchD_124a9c::diag_m09_infotype05_count(void)

{
  kwp_resp_byte0 = 1;
  kwp_resp_byte1 = 1;
  kwp_resp_ready = 4;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_infotype06_perf @ 124ebe  size 88
// callers: 

/* [med/b18] Mode09 INFOTYPE06 in-use performance data, gated by FD1E.12 and tp_state_flags.3 */

void switchD_124a9c::diag_m09_infotype06_perf(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 unaff_r9;
  
  uVar2 = flags_fd1e;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = cks_memcheck_flags;
    if ((uVar2 & 8) == 0) {
      unaff_r9 = 3;
    }
    else {
      diag_perf_state = 0;
      uVar3 = cks_cal_crc;
      Ram00e30c = uVar3;
      kwp_resp_byte0 = 1;
      kwp_resp_byte1 = 0;
      kwp_resp_byte2 = 0;
      uVar1 = diag_perf_counter_hi;
      kwp_resp_byte3 = uVar1;
      uVar1 = diag_perf_counter;
      kwp_resp_byte4 = uVar1;
      kwp_resp_ready = 7;
    }
  }
  else {
    unaff_r9 = 1;
  }
  kwp_send_response(unaff_r9,0x49);
  return;
}



//////// kwp_send_response @ 124f18  size 70
// callers: 124972 124946 124900 124ebe 1247cc 1248ee

/* [high/b18] Finalize diag response: status 0=positive(SID), 1/2/3=negative 0x22/0x12/0x78 */

void kwp_send_response(short param_1,undefined2 param_2)

{
  ushort uVar1;
  
  uVar1 = can_status_flags;
  if ((uVar1 & 0x10) != 0) {
    uVar1 = boot_mode_bits;
    boot_mode_bits = uVar1 | 0x80;
  }
  if (param_1 == 0) {
    kwp_resp_sid = (char)param_2;
  }
  else if (param_1 == 1) {
    kwp_neg_resp(0x22,param_2);
  }
  else if (param_1 == 2) {
    kwp_neg_resp(0x12,param_2);
  }
  else if (param_1 == 3) {
    kwp_neg_resp(0x78,param_2);
  }
  return;
}



//////// diag_pid_temp_conv @ 124f5e  size 74
// callers: 124682 124714 124878

/* [high/b18] Temperature PID byte = min(round(raw*0.625),255); src 0 coolant,1 e227,2 diag_ff_temp
    */

undefined2 diag_pid_temp_conv(undefined2 param_1)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  ushort unaff_r9;
  
  cVar2 = (char)param_1;
  if (cVar2 == '\0') {
    bVar1 = sens_coolant_raw_conv;
    unaff_r9 = (ushort)bVar1;
  }
  else if (cVar2 == '\x01') {
    bVar1 = sens_iat_conv;
    unaff_r9 = (ushort)bVar1;
  }
  else if (cVar2 == '\x02') {
    bVar1 = diag_ff_temp;
    unaff_r9 = (ushort)bVar1;
  }
  uVar3 = lib_limit_u8(((unaff_r9 * 5 & 4) >> 2) + (unaff_r9 * 5 >> 3),param_1);
  return uVar3;
}



//////// diag_pid_load_conv @ 124fa8  size 72
// callers: 1248aa 1246ba

/* [med/b18] Load/MAP PID byte = min(round(raw*0.359)+10,255); src 0 e26f,1 diag_ff_map */

undefined2 diag_pid_load_conv(undefined2 param_1)

{
  byte bVar1;
  undefined2 uVar2;
  ushort unaff_r9;
  
  if ((char)param_1 == '\0') {
    bVar1 = sens_map_raw;
    unaff_r9 = (ushort)bVar1;
  }
  else if ((char)param_1 == '\x01') {
    bVar1 = diag_ff_map;
    unaff_r9 = (ushort)bVar1;
  }
  uVar2 = lib_limit_u8(((unaff_r9 * 0x5c & 0x80) >> 7) + (unaff_r9 * 0x5c >> 8) + 10,param_1);
  return uVar2;
}



//////// diag_pid0c_rpm_conv @ 124ff0  size 30
// callers: 1248bc 1246ce

/* [high/b18] RPM PID word = raw<<2 to resp buffer; src 0 live e438, 1 diag_ff_rpm */

void diag_pid0c_rpm_conv(char param_1,ushort param_2,short param_3)

{
  if (param_1 == '\0') {
    param_3 = crank_rpm;
  }
  else if (param_1 == '\x01') {
    param_3 = diag_ff_rpm;
  }
  *(short *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_3 << 2;
  return;
}



//////// ign_obd_pid0e_convert @ 12500e  size 46
// callers: 124702

/* [high/b18] OBD PID 0x0E timing advance: round(0.75*ign_adv_next)+82 */

void ign_obd_pid0e_convert(ushort param_1)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = ign_adv_next;
  uVar2 = (((ushort)bVar1 * 3 & 2) >> 1) + ((ushort)bVar1 * 3 >> 2) + 0x52;
  if (0xff < uVar2) {
    uVar2 = 0xff;
  }
  *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) = (char)uVar2;
  return;
}



//////// diag_pid_o2_conv @ 12503c  size 66
// callers: 124748 124764

/* [med/b18] O2 voltage PID byte = min(round(raw*1.953),255); src 1 lam_o2_up, 0 lam_o2_down */

void diag_pid_o2_conv(char param_1,ushort param_2,ushort param_3)

{
  byte bVar1;
  ushort uVar2;
  
  if (param_1 == '\x01') {
    bVar1 = lam_o2_up;
    param_3 = (ushort)bVar1;
  }
  else if (param_1 == '\0') {
    bVar1 = lam_o2_down;
    param_3 = (ushort)bVar1;
  }
  uVar2 = ((param_3 * 0x7d & 0x20) >> 5) + (param_3 * 0x7d >> 6);
  if (0xff < uVar2) {
    uVar2 = 0xff;
  }
  *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) = (char)uVar2;
  return;
}



//////// diag_pid_byte_select @ 12507e  size 40
// callers: 1248d8 1246f0 124726

/* [high/b18] Return raw PID byte: src 0 sens_tps_raw4, 1 vss_speed, 2 diag_ff_speed(e68f) */

undefined1 diag_pid_byte_select(char param_1)

{
  undefined1 unaff_RL6;
  
  if (param_1 == '\0') {
    unaff_RL6 = sens_tps_raw4;
  }
  else if (param_1 == '\x01') {
    unaff_RL6 = vss_speed;
  }
  else if (param_1 == '\x02') {
    unaff_RL6 = diag_ff_speed;
  }
  return unaff_RL6;
}



//////// crank_phase_test @ 1250a6  size 2548
// callers: 13866a

/* [high/b19] no-cam 720-deg phase verification state machine, per-180deg */

ushort crank_phase_test(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  char cVar5;
  undefined1 uVar6;
  ushort uVar7;
  short sVar8;
  undefined2 uVar9;
  ushort uVar10;
  
  uVar10 = nvm_status_word;
  uVar7 = immo_status_word;
  immo_status_word = uVar7 & 0xfffd | uVar10 & 2;
  bVar1 = crank_cyl_seg;
  crank_phase_cyl_adv = (&ign_adv_cyl)[bVar1];
  sVar8 = crank_phase_test_state;
  if (sVar8 == 0x10) {
    crank_phase_test_conditions();
    uVar7 = DAT_00fd18;
    if ((uVar7 & 0x40) == 0) {
      uVar6 = sens_map;
      crank_phase_ref_map = uVar6;
      uVar6 = eng_speed_rpm32;
      crank_phase_ref_rpm32 = uVar6;
      uVar6 = crank_phase_cyl_adv;
      crank_phase_ref_adv = uVar6;
      uVar9 = inj_eff_pw;
      crank_phase_ref_pw = (char)((ushort)uVar9 >> 8);
      uVar9 = crank_accel_180;
      crank_phase_acc_ref = uVar9;
      uVar10 = DAT_00fd72;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xff7f | ((uVar10 & 0x2000) >> 0xd) << 7;
      uVar10 = eng_throttle_flags;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfeff | (uVar10 >> 0xf) << 8;
      uVar10 = DAT_00fd72;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfdff | ((uVar10 & 0x400) >> 10) << 9;
      uVar10 = diag_lamp_status;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfbff | ((uVar10 & 0x2000) >> 0xd) << 10;
      uVar10 = diag_lamp_status;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xf7ff | ((uVar10 & 0x1000) >> 0xc) << 0xb;
      uVar7 = DAT_00fd18;
      uVar10 = DAT_00fd18;
      DAT_00fd18 = uVar10 & 0xdfff | ((uVar7 & 0x10) >> 4) << 0xd;
      uVar10 = immo_status_word;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xefff | ((uVar10 & 0x80) >> 7) << 0xc;
      uVar7 = DAT_00fd18;
      if ((uVar7 & 8) != 0) {
        uVar7 = DAT_00fd18;
        if ((uVar7 & 0x10) == 0) {
          crank_phase_event_cnt = crank_phase_settle_b_idle;
        }
        else {
          crank_phase_event_cnt = crank_phase_settle_b_pl;
        }
        uVar7 = DAT_00fd18;
        DAT_00fd18 = uVar7 | 0x40;
      }
    }
    else {
      uVar7 = DAT_00fd18;
      if ((uVar7 & 8) == 0) {
        uVar7 = DAT_00fd18;
        DAT_00fd18 = uVar7 & 0xffbf;
        crank_phase_event_cnt = 0;
      }
    }
  }
  else if (sVar8 == 0x20) {
    crank_phase_test_conditions();
  }
  else if (sVar8 == 0x30) {
    crank_phase_test_conditions();
    if ((cfg_opt_0339 & 8) == 0) {
LAB_1251dc:
      bVar1 = crank_cyl_seg;
      if (bVar1 < 2) {
        uVar9 = crank_accel_180;
        crank_phase_acc_add(uVar9);
      }
      else {
        uVar9 = crank_accel_180;
        crank_phase_acc_sub(uVar9);
      }
    }
    else {
      uVar7 = DAT_00fd18;
      if ((uVar7 & 0x8000) != 0) {
        bVar4 = lib_sub_u8_floor0((ushort)crank_phase_meas_events_pl << 2,2);
        bVar1 = crank_phase_event_cnt;
        bVar2 = crank_phase_event_cnt;
        if ((bVar4 != bVar2 && bVar1 <= bVar4) && (bVar1 = crank_phase_event_cnt, 1 < bVar1))
        goto LAB_1251dc;
      }
      uVar7 = DAT_00fd1a;
      if ((uVar7 & 1) != 0) {
        bVar4 = lib_sub_u8_floor0((ushort)crank_phase_meas_events_idle << 2,2);
        bVar1 = crank_phase_event_cnt;
        bVar2 = crank_phase_event_cnt;
        if ((bVar4 != bVar2 && bVar1 <= bVar4) && (bVar1 = crank_phase_event_cnt, 1 < bVar1))
        goto LAB_1251dc;
      }
      bVar1 = crank_cyl_seg;
      if (bVar1 < 2) {
        sVar8 = crank_accel_180;
        crank_phase_acc_add(sVar8 >> 1);
      }
      else {
        sVar8 = crank_accel_180;
        crank_phase_acc_sub(sVar8 >> 1);
      }
    }
  }
  else if (sVar8 == 0x40) {
    crank_phase_test_conditions();
  }
  else if (sVar8 == 0x50) {
    crank_phase_test_conditions();
    if ((cfg_opt_0339 & 8) == 0) {
LAB_125276:
      bVar1 = crank_cyl_seg;
      if (bVar1 < 2) {
        uVar9 = crank_accel_180;
        crank_phase_acc_sub(uVar9);
      }
      else {
        uVar9 = crank_accel_180;
        crank_phase_acc_add(uVar9);
      }
    }
    else {
      uVar7 = DAT_00fd18;
      if ((uVar7 & 0x8000) != 0) {
        bVar4 = lib_sub_u8_floor0((ushort)crank_phase_meas_events_pl << 2,2);
        bVar1 = crank_phase_event_cnt;
        bVar2 = crank_phase_event_cnt;
        if ((bVar4 != bVar2 && bVar1 <= bVar4) && (bVar1 = crank_phase_event_cnt, 1 < bVar1))
        goto LAB_125276;
      }
      uVar7 = DAT_00fd1a;
      if ((uVar7 & 1) != 0) {
        bVar4 = lib_sub_u8_floor0((ushort)crank_phase_meas_events_idle << 2,2);
        bVar1 = crank_phase_event_cnt;
        bVar2 = crank_phase_event_cnt;
        if ((bVar4 != bVar2 && bVar1 <= bVar4) && (bVar1 = crank_phase_event_cnt, 1 < bVar1))
        goto LAB_125276;
      }
      bVar1 = crank_cyl_seg;
      if (bVar1 < 2) {
        sVar8 = crank_accel_180;
        crank_phase_acc_sub(sVar8 >> 1);
      }
      else {
        sVar8 = crank_accel_180;
        crank_phase_acc_add(sVar8 >> 1);
      }
    }
  }
  else if (sVar8 != 0x60) {
    if (sVar8 == 0x70) {
      bVar1 = crank_phase_inj_ramp;
      if (0x3b < bVar1) {
        uVar7 = flags_fd16;
        flags_fd16 = uVar7 & 0xdfff;
      }
      uVar7 = flags_fd16;
      if (((uVar7 & 0x2000) != 0) && (cVar5 = crank_cyl_seg, cVar5 == '\0')) {
        uVar7 = DAT_00fd18;
        if ((uVar7 & 0x8000) == 0) {
          uVar6 = crank_phase_inj_ramp;
          uVar6 = lib_add_u8_sat(uVar6,crank_phase_ramp_step_den);
          crank_phase_inj_ramp = uVar6;
        }
        else {
          uVar6 = crank_phase_inj_ramp;
          uVar6 = lib_add_u8_sat(uVar6,crank_phase_ramp_step_num);
          crank_phase_inj_ramp = uVar6;
        }
        bVar1 = crank_phase_inj_ramp;
        if (0x3c < bVar1) {
          crank_phase_inj_ramp = 0x3c;
        }
        cVar3 = crank_phase_inj_ramp;
        cVar5 = crank_phase_inj_base;
        inj_phase_teeth = cVar3 + cVar5;
      }
    }
    else if ((sVar8 == 0x80) || (sVar8 == 0x90)) {
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xffdf;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfffe;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xffef;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfff7;
    }
    else {
      crank_phase_test_reset();
    }
  }
  uVar7 = crank_phase_test_state;
  if (uVar7 == 0x10) {
    if ((ac_option_bits & 0x10) == 0) {
      uVar7 = immo_status_word;
      immo_status_word = uVar7 | 1;
      crank_phase_test_state = 0x80;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 | 0x8000;
      return 0x80;
    }
    cVar5 = crank_cyl_seg;
    uVar9 = 0;
    if (cVar5 != '\x03') goto LAB_12548a;
    cVar5 = crank_phase_event_cnt;
    if ((((cVar5 != '\0') || ((cfg_opt_0339 & 2) != 0)) ||
        (((uVar7 = DAT_00fd18, (uVar7 & 1) == 0 ||
          (((uVar7 = immo_status_word, (uVar7 & 1) != 0 ||
            (bVar1 = crank_phase_retry_idle, crank_phase_max_retry_idle <= bVar1)) &&
           ((cfg_opt_0339 & 4) == 0)))) &&
         ((uVar7 = DAT_00fd18, (uVar7 & 0x10) == 0 ||
          ((bVar1 = crank_phase_retry_pl, crank_phase_max_retry_pl <= bVar1 &&
           ((cfg_opt_0339 & 4) == 0)))))))) &&
       (((cfg_opt_0339 & 0x40) == 0 || ((cfg_opt_0339 & 2) == 0)))) {
      uVar9 = 0;
      uVar7 = flags_fd16;
      if ((((uVar7 & 0x4000) == 0) || (uVar7 = fuel_film_flags, (uVar7 & 0x10) == 0)) ||
         (uVar7 = immo_status_word, (uVar7 & 0x80) == 0)) goto LAB_12548a;
      bVar1 = sens_coolant;
      uVar9 = 0;
      if ((bVar1 <= crank_phase_tester_min_coolant) || (uVar7 = DAT_00fd2c, (uVar7 & 0x10) == 0))
      goto LAB_12548a;
    }
    uVar7 = flags_fd16;
    flags_fd16 = uVar7 | 0x400;
    uVar7 = flags_fd16;
    flags_fd16 = uVar7 | 0x800;
    crank_phase_sum = 0;
    uVar7 = DAT_00fd18;
    if (((uVar7 & 0x10) == 0) &&
       ((((cfg_opt_0339 & 2) == 0 && ((cfg_opt_0339 & 4) == 0)) ||
        (uVar7 = DAT_00fd2c, (uVar7 & 0x10) != 0)))) {
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0x7fff;
      uVar7 = DAT_00fd1a;
      DAT_00fd1a = uVar7 | 1;
    }
    else {
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 | 0x8000;
      uVar7 = DAT_00fd1a;
      DAT_00fd1a = uVar7 & 0xfffe;
    }
    uVar7 = DAT_00fd1a;
    if (((uVar7 & 1) == 0) || (bVar1 = sens_coolant, crank_phase_idle_cold_temp <= bVar1)) {
      if (crank_phase_settle_events_pl < 0x40) {
        cVar5 = crank_phase_settle_events_pl << 2;
      }
      else {
        cVar5 = -4;
      }
      crank_phase_event_cnt = cVar5;
    }
    else {
      if (crank_phase_settle_events_idle < 0x40) {
        cVar5 = crank_phase_settle_events_idle << 2;
      }
      else {
        cVar5 = -4;
      }
      crank_phase_event_cnt = cVar5;
    }
    crank_phase_test_state = 0x20;
    uVar6 = sens_map;
    crank_phase_ref_map = uVar6;
    uVar6 = eng_speed_rpm32;
    crank_phase_ref_rpm32 = uVar6;
    uVar6 = crank_phase_cyl_adv;
    crank_phase_ref_adv = uVar6;
    uVar9 = inj_eff_pw;
    crank_phase_ref_pw = (char)((ushort)uVar9 >> 8);
    uVar9 = crank_accel_180;
    crank_phase_acc_ref = uVar9;
LAB_12548a:
    uVar7 = CONCAT11((char)((ushort)uVar9 >> 8),cfg_opt_0339) & 0xff02;
    if ((cfg_opt_0339 & 2) != 0) {
      return uVar7;
    }
    bVar1 = crank_phase_retry_pl;
    uVar7 = CONCAT11((char)(uVar7 >> 8),bVar1);
    if (bVar1 < crank_phase_max_retry_pl) {
      return uVar7;
    }
    if ((cfg_opt_0339 & 4) == 0) {
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfff7;
      crank_phase_event_cnt = 0;
      crank_phase_sum = 0;
      crank_phase_test_state = 0x90;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 | 4;
      return 0x90;
    }
    return uVar7;
  }
  if (uVar7 == 0x20) {
    uVar7 = DAT_00fd18;
    if ((((uVar7 & 8) == 0) && ((cfg_opt_0339 & 2) == 0)) &&
       (uVar7 = flags_fd16, (uVar7 & 0x4000) == 0)) {
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xfbff;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xf7ff;
      crank_phase_event_cnt = 0;
      crank_phase_test_state = 0x10;
      uVar7 = DAT_00fd18;
      if ((uVar7 & 0x8000) == 0) {
        uVar6 = crank_phase_retry_idle;
        uVar7 = lib_add_u8_sat(uVar6,1);
        crank_phase_retry_idle = (char)uVar7;
        return uVar7;
      }
      uVar6 = crank_phase_retry_pl;
      uVar7 = lib_add_u8_sat(uVar6,1);
      crank_phase_retry_pl = (char)uVar7;
      return uVar7;
    }
    bVar1 = crank_phase_event_cnt;
    if (bVar1 != 0) {
      return (ushort)bVar1;
    }
    uVar7 = DAT_00fd18;
    if ((uVar7 & 0x8000) == 0) {
      if (crank_phase_meas_events_idle < 0x40) {
        cVar5 = crank_phase_meas_events_idle << 2;
      }
      else {
        cVar5 = -4;
      }
      crank_phase_event_cnt = cVar5;
    }
    else {
      if (crank_phase_meas_events_pl < 0x40) {
        cVar5 = crank_phase_meas_events_pl << 2;
      }
      else {
        cVar5 = -4;
      }
      crank_phase_event_cnt = cVar5;
    }
    crank_phase_test_state = 0x30;
    return 0x30;
  }
  if (uVar7 == 0x30) {
    uVar7 = DAT_00fd18;
    if ((((uVar7 & 8) == 0) && ((cfg_opt_0339 & 2) == 0)) &&
       (uVar7 = flags_fd16, (uVar7 & 0x4000) == 0)) {
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xfbff;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xf7ff;
      crank_phase_sum = 0;
      crank_phase_event_cnt = 0;
      crank_phase_test_state = 0x10;
      uVar7 = DAT_00fd18;
      if ((uVar7 & 0x8000) == 0) {
        uVar6 = crank_phase_retry_idle;
        uVar7 = lib_add_u8_sat(uVar6,1);
        crank_phase_retry_idle = (char)uVar7;
        return uVar7;
      }
      uVar6 = crank_phase_retry_pl;
      uVar7 = lib_add_u8_sat(uVar6,1);
      crank_phase_retry_pl = (char)uVar7;
      return uVar7;
    }
    bVar1 = crank_phase_event_cnt;
    if (bVar1 != 0) {
      return (ushort)bVar1;
    }
    uVar7 = flags_fd16;
    flags_fd16 = uVar7 & 0xf7ff;
    uVar7 = flags_fd16;
    flags_fd16 = uVar7 | 0x1000;
    crank_phase_test_state = 0x40;
    uVar7 = DAT_00fd1a;
    if (((uVar7 & 1) == 0) || (bVar1 = sens_coolant, crank_phase_idle_cold_temp <= bVar1)) {
      if (crank_phase_settle_events_pl < 0x40) {
        uVar7 = (ushort)crank_phase_settle_events_pl << 2;
      }
      else {
        uVar7 = 0xfc;
      }
      crank_phase_event_cnt = (char)uVar7;
      return uVar7;
    }
    if (crank_phase_settle_events_idle < 0x40) {
      uVar7 = (ushort)crank_phase_settle_events_idle << 2;
    }
    else {
      uVar7 = 0xfc;
    }
    crank_phase_event_cnt = (char)uVar7;
    return uVar7;
  }
  if (uVar7 == 0x40) {
    uVar7 = DAT_00fd18;
    if ((((uVar7 & 8) == 0) && ((cfg_opt_0339 & 2) == 0)) &&
       (uVar7 = flags_fd16, (uVar7 & 0x4000) == 0)) {
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xfbff;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xefff;
      crank_phase_sum = 0;
      crank_phase_event_cnt = 0;
      crank_phase_test_state = 0x10;
      uVar7 = DAT_00fd18;
      if ((uVar7 & 0x8000) == 0) {
        uVar6 = crank_phase_retry_idle;
        uVar7 = lib_add_u8_sat(uVar6,1);
        crank_phase_retry_idle = (char)uVar7;
        return uVar7;
      }
      uVar6 = crank_phase_retry_pl;
      uVar7 = lib_add_u8_sat(uVar6,1);
      crank_phase_retry_pl = (char)uVar7;
      return uVar7;
    }
    bVar1 = crank_phase_event_cnt;
    if (bVar1 != 0) {
      return (ushort)bVar1;
    }
    crank_phase_test_state = 0x50;
    uVar7 = DAT_00fd18;
    if ((uVar7 & 0x8000) == 0) {
      if (crank_phase_meas_events_idle < 0x40) {
        uVar7 = (ushort)crank_phase_meas_events_idle << 2;
      }
      else {
        uVar7 = 0xfc;
      }
      crank_phase_event_cnt = (char)uVar7;
      return uVar7;
    }
    if (crank_phase_meas_events_pl < 0x40) {
      uVar7 = (ushort)crank_phase_meas_events_pl << 2;
    }
    else {
      uVar7 = 0xfc;
    }
    crank_phase_event_cnt = (char)uVar7;
    return uVar7;
  }
  if (uVar7 == 0x50) {
    uVar7 = DAT_00fd18;
    if ((((uVar7 & 8) == 0) && ((cfg_opt_0339 & 2) == 0)) &&
       (uVar7 = flags_fd16, (uVar7 & 0x4000) == 0)) {
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xfbff;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xefff;
      crank_phase_sum = 0;
      crank_phase_event_cnt = 0;
      crank_phase_test_state = 0x10;
      uVar7 = DAT_00fd18;
      if ((uVar7 & 0x8000) == 0) {
        uVar6 = crank_phase_retry_idle;
        uVar7 = lib_add_u8_sat(uVar6,1);
        crank_phase_retry_idle = (char)uVar7;
        return uVar7;
      }
      uVar6 = crank_phase_retry_pl;
      uVar7 = lib_add_u8_sat(uVar6,1);
      crank_phase_retry_pl = (char)uVar7;
      return uVar7;
    }
    bVar1 = crank_phase_event_cnt;
    if (bVar1 == 0) {
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xfbff;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xefff;
      crank_phase_test_state = 0x60;
      return 0x60;
    }
    return (ushort)bVar1;
  }
  if (uVar7 != 0x60) {
    if (uVar7 == 0x70) {
      uVar7 = flags_fd16;
      if ((uVar7 & 0x2000) != 0) {
        return 0x70;
      }
      if (((cfg_opt_0339 & 0x10) != 0) && (sync_phase_source != '\0')) {
        uVar7 = DAT_00fd68;
        DAT_00fd68 = uVar7 | 0x400;
        uVar7 = DAT_00fd68;
        DAT_00fd68 = uVar7 | 0x800;
        uVar7 = os_flags;
        os_flags = uVar7 | 8;
        crank_phase_inj_ramp = 0;
        bVar1 = inj_phase_teeth;
        if (bVar1 < 0x78) {
          uVar6 = inj_phase_teeth;
          crank_phase_inj_base = uVar6;
        }
        else {
          inj_phase_teeth = 0;
          crank_phase_inj_base = 0;
        }
      }
      uVar7 = immo_status_word;
      immo_status_word = uVar7 | 1;
      crank_phase_test_state = 0x80;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 | 0x8000;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 & 0xbfff;
      return 0x80;
    }
    if (uVar7 != 0x80) {
      if (uVar7 != 0x90) {
        return uVar7;
      }
      uVar7 = 0x90;
      if (((((cfg_opt_0339 & 2) == 0) || (uVar7 = cfg_opt_0339 & 0xff40, (cfg_opt_0339 & 0x40) != 0)
           ) && (((cfg_opt_0339 & 2) != 0 ||
                 (uVar7 = cfg_opt_0339 & 0xff04, (cfg_opt_0339 & 4) == 0)))) &&
         (uVar10 = flags_fd16, (uVar10 & 0x4000) == 0)) {
        uVar10 = DAT_00fd1a;
        if ((uVar10 & 1) == 0) {
          return uVar7;
        }
        if ((cfg_opt_0339 & 0x40) != 0) {
          return cfg_opt_0339 & 0xff40;
        }
      }
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfff7;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xffbf;
      crank_phase_retry_pl = 0;
      crank_phase_retry_idle = 0;
      crank_phase_test_state = 0x10;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfffb;
      uVar7 = DAT_00fd1a;
      if ((uVar7 & 1) == 0) {
        uVar7 = immo_status_word;
        immo_status_word = uVar7 & 0xfffe;
        return 0x10;
      }
      return 0x10;
    }
    uVar7 = ac_option_bits & 0xff10;
    if ((ac_option_bits & 0x10) == 0) {
      return uVar7;
    }
    if ((((cfg_opt_0339 & 2) == 0) || (uVar7 = cfg_opt_0339 & 0xff40, (cfg_opt_0339 & 0x40) != 0))
       && ((((cfg_opt_0339 & 2) != 0 || (uVar7 = cfg_opt_0339 & 0xff04, (cfg_opt_0339 & 4) == 0)) &&
           (uVar10 = flags_fd16, (uVar10 & 0x4000) == 0)))) {
      uVar10 = DAT_00fd1a;
      if ((uVar10 & 1) == 0) {
        return uVar7;
      }
      if ((cfg_opt_0339 & 0x40) != 0) {
        return cfg_opt_0339 & 0xff40;
      }
    }
    uVar7 = DAT_00fd1a;
    if ((uVar7 & 1) == 0) {
      uVar7 = immo_status_word;
      immo_status_word = uVar7 & 0xfffe;
    }
    crank_phase_test_state = 0x10;
    uVar7 = flags_fd16;
    flags_fd16 = uVar7 & 0x7fff;
    uVar7 = DAT_00fd18;
    DAT_00fd18 = uVar7 & 0xfff7;
    uVar7 = DAT_00fd18;
    DAT_00fd18 = uVar7 & 0xffbf;
    crank_phase_retry_pl = 0;
    crank_phase_retry_idle = 0;
    return 0x10;
  }
  uVar7 = DAT_00fd18;
  if ((((uVar7 & 0x8000) == 0) || (sVar8 = crank_phase_sum, crank_phase_wrong_thr_pl <= sVar8)) &&
     ((uVar7 = DAT_00fd1a, (uVar7 & 1) == 0 ||
      (sVar8 = crank_phase_sum, crank_phase_wrong_thr_idle <= sVar8)))) {
    uVar7 = DAT_00fd18;
    if ((((uVar7 & 0x8000) == 0) || (sVar8 = crank_phase_sum, crank_phase_confirm_thr_pl < sVar8))
       && ((uVar7 = DAT_00fd1a, (uVar7 & 1) == 0 ||
           (sVar8 = crank_phase_sum, crank_phase_confirm_thr_idle < sVar8)))) {
      uVar7 = immo_status_word;
      immo_status_word = uVar7 | 1;
      crank_phase_test_state = 0x80;
      uVar7 = flags_fd16;
      flags_fd16 = uVar7 | 0x8000;
      uVar7 = DAT_00fd18;
      if ((uVar7 & 0x8000) == 0) {
        if ((cfg_opt_0339 & 0x80) == 0) {
          uVar9 = DAT_00fd68;
          uVar9 = DAT_00fd68;
          uVar9 = PSW;
          uVar7 = PSW;
          uVar10 = PSW;
          PSW = uVar10 & 0xffbf | (uVar7 & 1 ^ 1) << 6;
          uVar7 = PSW;
          if ((uVar7 & 0x40) == 0) {
            uVar9 = crank_phase_cnt_idle_wrong;
            uVar10 = lib_add_u16_sat(uVar9,1);
            crank_phase_cnt_idle_wrong = uVar10;
          }
          else {
            uVar9 = crank_phase_cnt_idle_ok;
            uVar10 = lib_add_u16_sat(uVar9,1);
            crank_phase_cnt_idle_ok = uVar10;
          }
        }
        else {
          uVar7 = DAT_00fd1a;
          DAT_00fd1a = uVar7 | 2;
          uVar9 = crank_phase_cnt_idle_ok;
          uVar10 = lib_add_u16_sat(uVar9,1);
          crank_phase_cnt_idle_ok = uVar10;
        }
      }
      else if ((cfg_opt_0339 & 0x80) == 0) {
        uVar9 = DAT_00fd68;
        uVar9 = DAT_00fd68;
        uVar9 = PSW;
        uVar7 = PSW;
        uVar10 = PSW;
        PSW = uVar10 & 0xffbf | (uVar7 & 1 ^ 1) << 6;
        uVar7 = PSW;
        if ((uVar7 & 0x40) == 0) {
          uVar9 = crank_phase_cnt_pl_wrong;
          uVar10 = lib_add_u16_sat(uVar9,1);
          crank_phase_cnt_pl_wrong = uVar10;
        }
        else {
          uVar9 = crank_phase_cnt_pl_ok;
          uVar10 = lib_add_u16_sat(uVar9,1);
          crank_phase_cnt_pl_ok = uVar10;
        }
      }
      else {
        uVar7 = DAT_00fd18;
        if ((uVar7 & 2) == 0) {
          uVar9 = crank_phase_cnt_pl_ok;
          uVar10 = lib_add_u16_sat(uVar9,1);
          crank_phase_cnt_pl_ok = uVar10;
        }
        else {
          uVar7 = DAT_00fd1a;
          if ((uVar7 & 2) == 0) {
            uVar9 = crank_phase_cnt_event_pl1;
            uVar10 = lib_add_u16_sat(uVar9,1);
            crank_phase_cnt_event_pl1 = uVar10;
          }
          else {
            uVar9 = crank_phase_cnt_event_idle0;
            uVar10 = lib_add_u16_sat(uVar9,1);
            crank_phase_cnt_event_idle0 = uVar10;
          }
        }
      }
    }
    else {
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xfff7;
      uVar7 = DAT_00fd18;
      DAT_00fd18 = uVar7 & 0xffbf;
      uVar7 = DAT_00fd18;
      if ((uVar7 & 0x8000) == 0) {
        uVar6 = crank_phase_retry_idle;
        uVar6 = lib_add_u8_sat(uVar6,1);
        crank_phase_retry_idle = uVar6;
        uVar9 = crank_phase_cnt_inconcl_idle;
        uVar9 = lib_add_u16_sat(uVar9,1);
        crank_phase_cnt_inconcl_idle = uVar9;
      }
      else {
        uVar6 = crank_phase_retry_pl;
        uVar6 = lib_add_u8_sat(uVar6,1);
        crank_phase_retry_pl = uVar6;
        uVar9 = crank_phase_cnt_inconcl_pl;
        uVar9 = lib_add_u16_sat(uVar9,1);
        crank_phase_cnt_inconcl_pl = uVar9;
      }
      uVar7 = flags_fd16;
      if (((uVar7 & 0x4000) == 0) && ((cfg_opt_0339 & 2) == 0)) {
        uVar10 = 0x10;
        crank_phase_test_state = 0x10;
      }
      else {
        uVar10 = 0x90;
        crank_phase_test_state = 0x90;
        uVar7 = DAT_00fd18;
        DAT_00fd18 = uVar7 | 4;
      }
    }
    uVar7 = flags_fd16;
    flags_fd16 = uVar7 & 0xbfff;
    return uVar10;
  }
  bVar1 = eng_speed_rpm32;
  uVar7 = CONCAT11((char)((ushort)sVar8 >> 8),bVar1);
  if (((crank_phase_min_rpm32 < bVar1) || (bVar1 = sens_map, crank_phase_min_map < bVar1)) ||
     (uVar10 = DAT_00fd1a, (uVar10 & 1) != 0)) {
    uVar7 = inj_eff_pw;
    uVar10 = crank_t180;
    if ((uVar7 < uVar10) &&
       ((uVar10 = diag_flags_fd74, (uVar10 & 8) == 0 ||
        ((uVar10 = DAT_00fd38, (uVar10 & 0x4000) == 0 &&
         (uVar10 = DAT_00fd38, (uVar10 & 0x2000) == 0)))))) goto LAB_125780;
  }
  uVar10 = flags_fd16;
  if (((uVar10 & 0x4000) == 0) &&
     ((((cfg_opt_0339 & 2) == 0 && ((cfg_opt_0339 & 0x10) != 0)) && (sync_phase_source != '\0')))) {
    return CONCAT11((char)(uVar7 >> 8),sync_phase_source);
  }
LAB_125780:
  crank_phase_test_state = 0x70;
  uVar7 = DAT_00fd18;
  if ((uVar7 & 0x8000) == 0) {
    if ((cfg_opt_0339 & 0x80) == 0) {
      uVar9 = DAT_00fd68;
      uVar9 = DAT_00fd68;
      uVar9 = PSW;
      uVar7 = PSW;
      uVar10 = PSW;
      PSW = uVar10 & 0xffbf | (uVar7 & 1 ^ 1) << 6;
      uVar7 = PSW;
      if ((uVar7 & 0x40) == 0) {
        uVar9 = crank_phase_cnt_idle_ok;
        uVar9 = lib_add_u16_sat(uVar9,1);
        crank_phase_cnt_idle_ok = uVar9;
      }
      else {
        uVar9 = crank_phase_cnt_idle_wrong;
        uVar9 = lib_add_u16_sat(uVar9,1);
        crank_phase_cnt_idle_wrong = uVar9;
      }
    }
    else {
      uVar7 = DAT_00fd1a;
      DAT_00fd1a = uVar7 | 2;
      uVar9 = crank_phase_cnt_idle_wrong;
      uVar9 = lib_add_u16_sat(uVar9,1);
      crank_phase_cnt_idle_wrong = uVar9;
    }
  }
  else if ((cfg_opt_0339 & 0x80) == 0) {
    uVar9 = DAT_00fd68;
    uVar9 = DAT_00fd68;
    uVar9 = PSW;
    uVar7 = PSW;
    uVar10 = PSW;
    PSW = uVar10 & 0xffbf | (uVar7 & 1 ^ 1) << 6;
    uVar7 = PSW;
    if ((uVar7 & 0x40) == 0) {
      uVar9 = crank_phase_cnt_pl_ok;
      uVar9 = lib_add_u16_sat(uVar9,1);
      crank_phase_cnt_pl_ok = uVar9;
    }
    else {
      uVar9 = crank_phase_cnt_pl_wrong;
      uVar9 = lib_add_u16_sat(uVar9,1);
      crank_phase_cnt_pl_wrong = uVar9;
    }
  }
  else {
    uVar7 = DAT_00fd18;
    if ((uVar7 & 2) == 0) {
      uVar9 = crank_phase_cnt_pl_wrong;
      uVar9 = lib_add_u16_sat(uVar9,1);
      crank_phase_cnt_pl_wrong = uVar9;
    }
    else {
      uVar7 = DAT_00fd1a;
      if ((uVar7 & 2) == 0) {
        uVar9 = crank_phase_cnt_event_pl0;
        uVar9 = lib_add_u16_sat(uVar9,1);
        crank_phase_cnt_event_pl0 = uVar9;
      }
      else {
        uVar9 = crank_phase_cnt_event_idle1;
        uVar9 = lib_add_u16_sat(uVar9,1);
        crank_phase_cnt_event_idle1 = uVar9;
      }
    }
  }
  uVar7 = CONCAT11((char)((ushort)uVar9 >> 8),cfg_opt_0339) & 0xff10;
  if (((cfg_opt_0339 & 0x10) != 0) &&
     (uVar7 = CONCAT11((char)(uVar7 >> 8),sync_phase_source), sync_phase_source != '\0')) {
    uVar10 = flags_fd16;
    flags_fd16 = uVar10 | 0x2000;
  }
  return uVar7;
}



//////// crank_phase_test_init @ 125a9a  size 48
// callers: 12c9d6

/* [high/b19] init-list2 hook: reset test, count phase-in-doubt start E6F0 */

void crank_phase_test_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  crank_phase_test_reset();
  uVar2 = ff_capture_flags;
  if (((((uVar2 & 0x100) == 0) && (uVar2 = flags_fd1e, (uVar2 & 0x2000) == 0)) &&
      (uVar2 = ff_capture_flags, (uVar2 & 0x200) == 0)) &&
     (uVar2 = ff_capture_flags, (uVar2 & 0x40) == 0)) {
    uVar2 = ff_capture_flags;
    ff_capture_flags = uVar2 & 0xfff7;
  }
  else {
    uVar2 = ff_capture_flags;
    if ((uVar2 & 8) == 0) {
      uVar1 = crank_phase_cnt_doubt;
      uVar2 = lib_add_u8_sat(uVar1,1);
      crank_phase_cnt_doubt = uVar2 & 0xff;
      uVar2 = ff_capture_flags;
      ff_capture_flags = uVar2 | 8;
      return;
    }
  }
  return;
}



//////// crank_phase_test_keyon @ 125aca  size 10
// callers: 12c7c0

/* [high/b19] key-on hook: reset test + refresh option mirrors */

void crank_phase_test_keyon(void)

{
  crank_phase_test_reset();
  diag_option_mirror_update();
  return;
}



//////// crank_phase_stats_clear @ 125ad4  size 64
// callers: 137f18 12ca90

/* [high/b19] clear phase stat counters E6E4..E6F8, sync counters E720/E722 */

void crank_phase_stats_clear(undefined2 param_1)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  crank_phase_cnt_pl_ok = 0;
  crank_phase_cnt_idle_ok = 0;
  crank_phase_cnt_pl_wrong = 0;
  crank_phase_cnt_idle_wrong = 0;
  crank_phase_cnt_inconcl_pl = 0;
  crank_phase_cnt_inconcl_idle = 0;
  crank_phase_cnt_doubt = 0;
  crank_phase_cnt_event_pl1 = 0;
  crank_phase_cnt_event_pl0 = 0;
  crank_phase_cnt_event_idle0 = 0;
  crank_phase_cnt_event_idle1 = 0;
  uVar2 = ff_capture_flags;
  ff_capture_flags = uVar2 & 0xfff7;
  crank_phase_bit_clear(param_1);
  uVar1 = immo_status_word;
  uVar3 = nvm_status_word;
  uVar2 = immo_status_word;
  immo_status_word = uVar2 & 0xfffd | uVar3 & 2;
  crank_phase_cnt_clear();
  return;
}



//////// diag_option_mirror_update @ 125b14  size 58
// callers: 125aca 138a64

/* [high/b19] build diag option-status bytes E0A3/E0A4 from cal */

byte diag_option_mirror_update(void)

{
  if (sync_phase_source == '\0') {
    diag_option_status0 = cfg_opt_0340;
  }
  else {
    diag_option_status0 = cfg_opt_0340 | 0x40;
  }
  if (sync_nocam_phase_enable == 0) {
    diag_option_status1 = ac_option_bits;
    return ac_option_bits;
  }
  diag_option_status1 = ac_option_bits | 8;
  return sync_nocam_phase_enable;
}



//////// crank_phase_test_reset @ 125b4e  size 130
// callers: 125aca 1250a6 125a9a

/* [high/b19] put phase test back to initial state (state 0x10) */

void crank_phase_test_reset(void)

{
  ushort uVar1;
  
  crank_phase_ref_map = 0;
  crank_phase_ref_adv = 0;
  crank_phase_ref_rpm32 = 0;
  crank_phase_ref_pw = 0;
  crank_phase_acc_ref = 0;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xefff;
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xfbff;
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xf7ff;
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xefff;
  uVar1 = immo_status_word;
  immo_status_word = uVar1 & 0xfffe;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xffef;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd1a;
  DAT_00fd1a = uVar1 & 0xfffe;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xffbf;
  crank_phase_test_state = 0x10;
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 & 0xfffb;
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xbfff;
  crank_phase_sum = 0;
  crank_phase_event_cnt = 0;
  crank_phase_retry_pl = 0;
  crank_phase_retry_idle = 0;
  uVar1 = flags_fd16;
  flags_fd16 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd1a;
  DAT_00fd1a = uVar1 & 0xfffd;
  crank_phase_inj_base = 0;
  crank_phase_inj_ramp = 0;
  inj_phase_teeth = 0;
  uVar1 = ff_capture_flags;
  if (((((uVar1 & 0x100) == 0) && (uVar1 = flags_fd1e, (uVar1 & 0x2000) == 0)) &&
      (uVar1 = ff_capture_flags, (uVar1 & 0x200) == 0)) &&
     (uVar1 = ff_capture_flags, (uVar1 & 0x40) == 0)) {
    uVar1 = DAT_00fd18;
    DAT_00fd18 = uVar1 & 0xbfff;
    uVar1 = DAT_00fd18;
    DAT_00fd18 = uVar1 & 0xfffd;
    return;
  }
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 | 0x4000;
  uVar1 = DAT_00fd18;
  DAT_00fd18 = uVar1 | 2;
  return;
}



//////// crank_phase_test_conditions @ 125bd0  size 680
// callers: 1250a6

/* [high/b19] per-event: compute enable/part-load/idle steady flags FD18 */

ushort crank_phase_test_conditions(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 uVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  ushort uVar10;
  short sVar11;
  ushort uVar12;
  
  uVar6 = crank_phase_event_cnt;
  uVar6 = lib_sub_u8_floor0(uVar6,1);
  crank_phase_event_cnt = uVar6;
  uVar2 = lam_factor_mean;
  bVar7 = (byte)((ushort)uVar2 >> 8);
  uVar4 = inj_eff_pw;
  uVar6 = crank_phase_ref_pw;
  uVar9 = lib_mul_u8_q8(uVar6,crank_phase_dpw_frac);
  uVar6 = sens_map;
  bVar8 = load_baro_inv;
  uVar10 = lib_add_u8_sat(uVar6,(ushort)bVar8 * (ushort)crank_phase_map_comp_gain >> 8);
  crank_phase_map_comp = (char)uVar10;
  uVar12 = fuel_start_flags;
  if ((((((uVar12 & 1) == 0) && (uVar12 = fuel_start_flags, (uVar12 & 2) == 0)) &&
       ((uVar12 = diag_flags_fd74, (uVar12 & 8) == 0 ||
        ((uVar12 = DAT_00fd38, (uVar12 & 0x4000) == 0 &&
         (uVar12 = DAT_00fd38, (uVar12 & 0x2000) == 0)))))) &&
      ((uVar12 = fuel_film_flags, (uVar12 & 0x10) != 0 &&
       ((((uVar12 = DAT_00fd1c, (uVar12 & 0x800) == 0 &&
          (uVar12 = DAT_00fd1c, (uVar12 & 0x1000) != 0)) && (uVar12 = DAT_00fd24, (uVar12 & 8) == 0)
         ) && ((uVar12 = DAT_00fd30, (uVar12 & 1) == 0 && (uVar12 = DAT_00fd22, (uVar12 & 1) == 0)))
        ))))) && (uVar12 = flags_fd16, (uVar12 & 0x4000) == 0)) {
    uVar2 = DAT_00fd72;
    uVar12 = DAT_00fd18;
    if ((bool)(((byte)((ushort)uVar2 >> 8) & 0x20) >> 5 ^ (byte)((uVar12 & 0x80) >> 7)))
    goto LAB_125ca2;
    uVar3 = eng_throttle_flags;
    uVar2 = DAT_00fd18;
    if ((bool)((byte)((ushort)uVar3 >> 0xf) ^ (byte)((ushort)uVar2 >> 8) & 1)) goto LAB_125ca2;
    uVar3 = DAT_00fd72;
    uVar2 = DAT_00fd18;
    if ((bool)(((byte)((ushort)uVar3 >> 8) & 4) >> 2 ^ ((byte)((ushort)uVar2 >> 8) & 2) >> 1))
    goto LAB_125ca2;
    uVar3 = diag_lamp_status;
    uVar2 = DAT_00fd18;
    if ((bool)(((byte)((ushort)uVar3 >> 8) & 0x20) >> 5 ^ ((byte)((ushort)uVar2 >> 8) & 4) >> 2))
    goto LAB_125ca2;
    uVar3 = diag_lamp_status;
    uVar2 = DAT_00fd18;
    if ((((bool)(((byte)((ushort)uVar3 >> 8) & 0x10) >> 4 ^ ((byte)((ushort)uVar2 >> 8) & 8) >> 3))
        || (uVar12 = DAT_00fd50, (uVar12 & 0x400) != 0)) ||
       ((uVar12 = DAT_00fd92, (uVar12 & 0x80) != 0 ||
        (((((uVar12 = DAT_00fd92, (uVar12 & 0x20) != 0 ||
            (uVar12 = DAT_00fd92, (uVar12 & 0x10) != 0)) ||
           (uVar12 = DAT_00fd92, (uVar12 & 0x40) != 0)) ||
          ((uVar12 = DAT_00fd92, (uVar12 & 8) != 0 || (uVar12 = DAT_00fd92, (uVar12 & 4) != 0)))) ||
         (uVar12 = DAT_00fd42, (uVar12 & 8) != 0)))))) goto LAB_125ca2;
    uVar12 = immo_status_word;
    uVar2 = DAT_00fd18;
    if ((bool)((byte)((uVar12 & 0x80) >> 7) ^ ((byte)((ushort)uVar2 >> 8) & 0x10) >> 4))
    goto LAB_125ca2;
    uVar12 = DAT_00fd18;
    uVar2 = DAT_00fd18;
    if (((bool)((byte)((uVar12 & 0x10) >> 4) ^ ((byte)((ushort)uVar2 >> 8) & 0x20) >> 5)) ||
       (uVar12 = out_dash_src_flag, (uVar12 & 0x80) != 0)) goto LAB_125ca2;
    uVar12 = DAT_00fd18;
    DAT_00fd18 = uVar12 | 0x20;
  }
  else {
LAB_125ca2:
    uVar12 = DAT_00fd18;
    DAT_00fd18 = uVar12 & 0xffdf;
    uVar12 = DAT_00fd18;
    DAT_00fd18 = uVar12 & 0xffef;
    uVar12 = DAT_00fd18;
    DAT_00fd18 = uVar12 & 0xfffe;
    uVar12 = DAT_00fd18;
    DAT_00fd18 = uVar12 & 0xfff7;
  }
  uVar5 = DAT_00fd18;
  uVar12 = uVar10;
  if (((uVar5 & 0x20) == 0) ||
     ((uVar12 = immo_status_word, (uVar12 & 0x80) == 0 &&
      (uVar12 = ign_knk_opts & 0xff10, (ign_knk_opts & 0x10) == 0)))) {
LAB_125dd6:
    uVar4 = DAT_00fd18;
    DAT_00fd18 = uVar4 & 0xffef;
  }
  else {
    bVar8 = sens_coolant;
    uVar12 = (ushort)bVar8;
    if (bVar8 < crank_phase_cond_min_coolant) goto LAB_125dd6;
    uVar6 = sens_map;
    bVar8 = load_baro_inv;
    uVar12 = lib_add_u8_sat(uVar6,(ushort)bVar8 * (ushort)crank_phase_baro_num >> 8);
    if ((byte)uVar12 < crank_phase_map_lo) goto LAB_125dd6;
    uVar6 = sens_map;
    bVar8 = load_baro_inv;
    uVar12 = lib_add_u8_sat(uVar6,(ushort)bVar8 * (ushort)crank_phase_baro_den >> 8);
    if (crank_phase_map_hi < (byte)uVar12) goto LAB_125dd6;
    bVar8 = eng_speed_rpm32;
    uVar12 = (ushort)bVar8;
    if ((((bVar8 < crank_phase_rpm32_lo) || (crank_phase_rpm32_hi < bVar8)) ||
        ((bVar8 = vss_nv_ratio, crank_phase_vss_max < bVar8 &&
         (uVar5 = diag_fault_flags, (uVar5 & 0x80) == 0)))) ||
       ((bVar7 < crank_phase_lam_lo || (crank_phase_lam_hi < bVar7)))) goto LAB_125dd6;
    uVar12 = lam_factor;
    uVar12 = uVar12 >> 8;
    if (uVar12 < crank_phase_lam_min) goto LAB_125dd6;
    uVar6 = crank_phase_ref_map;
    uVar1 = sens_map;
    bVar8 = lib_absdiff_u8(uVar6,uVar1);
    uVar12 = lib_interp1d_u8_equidistant(0x32b,0x5ac2,uVar10 & 0xff);
    if ((byte)uVar12 < bVar8) goto LAB_125dd6;
    uVar6 = crank_phase_ref_rpm32;
    uVar1 = eng_speed_rpm32;
    uVar12 = lib_absdiff_u8(uVar6,uVar1);
    if (crank_phase_drpm_max < (byte)uVar12) goto LAB_125dd6;
    uVar6 = crank_phase_ref_pw;
    uVar12 = lib_absdiff_u8(uVar4 >> 8,uVar6);
    uVar12 = uVar12 & 0xff;
    if ((uVar9 & 0xff) < uVar12) goto LAB_125dd6;
    uVar1 = crank_phase_cyl_adv;
    uVar6 = crank_phase_ref_adv;
    uVar12 = lib_absdiff_u8(uVar1,uVar6);
    if (crank_phase_dadv_max < (byte)uVar12) goto LAB_125dd6;
    uVar3 = crank_accel_180;
    uVar2 = crank_phase_acc_ref;
    sVar11 = lib_sub_s16_sat(uVar3,uVar2);
    if (sVar11 < 0) {
      uVar3 = crank_accel_180;
      uVar2 = crank_phase_acc_ref;
      sVar11 = lib_sub_s16_sat(uVar3,uVar2);
      uVar12 = -sVar11;
    }
    else {
      uVar3 = crank_accel_180;
      uVar2 = crank_phase_acc_ref;
      uVar12 = lib_sub_s16_sat(uVar3,uVar2);
    }
    if (crank_phase_dacc_max < uVar12) goto LAB_125dd6;
    uVar4 = DAT_00fd18;
    DAT_00fd18 = uVar4 | 0x10;
    uVar4 = DAT_00fd18;
    DAT_00fd18 = uVar4 & 0xfffe;
  }
  uVar4 = DAT_00fd18;
  if ((((uVar4 & 0x20) != 0) && (uVar4 = fuel_start_flags, (uVar4 & 0x10) == 0)) &&
     ((((uVar4 = DAT_00fd18, (uVar4 & 0x4000) != 0 ||
        (uVar12 = ign_knk_opts & 0xff20, (ign_knk_opts & 0x20) != 0)) ||
       (((uVar4 = DAT_00fd92, (uVar4 & 0x8000) != 0 || (uVar4 = Ram00fddc, (uVar4 & 0x8000) != 0))
        && (uVar12 = ign_knk_opts & 0xff08, (ign_knk_opts & 8) != 0)))) &&
      (uVar12 = fuel_afterstart, uVar12 <= crank_phase_afterstart_max)))) {
    bVar8 = sens_coolant;
    uVar12 = (ushort)bVar8;
    if ((crank_phase_idle_coolant_lo < bVar8) && (bVar8 <= crank_phase_idle_coolant_hi)) {
      uVar6 = idle_target_rpm32;
      uVar12 = lib_add_u8_sat(uVar6,crank_phase_idle_rpm_tol);
      bVar8 = eng_speed_rpm32;
      bVar7 = eng_speed_rpm32;
      if ((byte)uVar12 != bVar7 && bVar8 <= (byte)uVar12) {
        uVar6 = idle_target_rpm32;
        uVar12 = lib_sub_u8_floor0(uVar6,crank_phase_idle_rpm_tol);
        bVar8 = eng_speed_rpm32;
        if ((((byte)uVar12 < bVar8) && (uVar4 = fuel_enrich_flags, (uVar4 & 0x8000) == 0)) &&
           ((uVar4 = DAT_00fd90, (uVar4 & 0x80) == 0 &&
            (((uVar4 = DAT_00fd24, (uVar4 & 4) == 0 &&
              (uVar4 = ff_capture_flags, (uVar4 & 0x2000) == 0)) &&
             (uVar4 = DAT_00fd2c, (uVar4 & 0x10) != 0)))))) {
          uVar4 = DAT_00fd18;
          DAT_00fd18 = uVar4 | 1;
          uVar4 = DAT_00fd18;
          DAT_00fd18 = uVar4 & 0xffef;
          goto LAB_125e60;
        }
      }
    }
  }
  uVar4 = DAT_00fd18;
  DAT_00fd18 = uVar4 & 0xfffe;
LAB_125e60:
  uVar4 = DAT_00fd18;
  if (((uVar4 & 1) == 0) && (uVar4 = DAT_00fd18, (uVar4 & 0x10) == 0)) {
    uVar4 = DAT_00fd18;
    DAT_00fd18 = uVar4 & 0xfff7;
  }
  else {
    uVar4 = DAT_00fd18;
    DAT_00fd18 = uVar4 | 8;
  }
  return uVar12;
}



//////// crank_phase_acc_add @ 125e78  size 20
// callers: 1250a6

/* [high/b19] E310 = sat16(E310 + r12) signed */

void crank_phase_acc_add(undefined2 param_1)

{
  undefined2 uVar1;
  
  uVar1 = crank_phase_sum;
  uVar1 = lib_add_s16_sat(uVar1,param_1);
  crank_phase_sum = uVar1;
  return;
}



//////// crank_phase_acc_sub @ 125e8c  size 20
// callers: 1250a6

/* [high/b19] E310 = sat16(E310 - r12) signed */

void crank_phase_acc_sub(undefined2 param_1)

{
  undefined2 uVar1;
  
  uVar1 = crank_phase_sum;
  uVar1 = lib_sub_s16_sat(uVar1,param_1);
  crank_phase_sum = uVar1;
  return;
}



//////// fan_init @ 125ea0  size 6
// callers: 12c90c

/* [high/b19] init-list1 hook: calls fan_reset */

void fan_init(void)

{
  fan_reset();
  return;
}



//////// lamp_coolant_keyon @ 125ea6  size 42
// callers: 12c7c0

/* [high/b19] key-on bulb check of coolant over-temp warning lamp */

void lamp_coolant_keyon(void)

{
  ushort uVar1;
  
  if ((ign_altmode_enable & 0x80) == 0) {
    cksum_req_end = 0;
    uVar1 = diag_lamp_status;
    diag_lamp_status = uVar1 & 0xfdff;
  }
  else {
    cksum_req_end = lamp_coolant_bulbcheck_time;
    if (lamp_coolant_bulbcheck_time == '\0') {
      uVar1 = diag_lamp_status;
      diag_lamp_status = uVar1 & 0xfdff;
    }
    else {
      uVar1 = diag_lamp_status;
      diag_lamp_status = uVar1 | 0x200;
    }
  }
  fan_output();
  return;
}



//////// fan_keyoff_hold @ 125ed0  size 14
// callers: 12c8a2

/* [high/b19] key-off: request ECU power hold for fan after-run */

void fan_keyoff_hold(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd1a;
  if ((uVar1 & 0x40) == 0) {
    diag_event_counter_bump(2);
    uVar1 = DAT_00fd1a;
    DAT_00fd1a = uVar1 | 0x40;
  }
  return;
}



//////// fan_afterrun_flag_clear @ 125ede  size 4
// callers: 1382c8

/* [high/b19] clear FDD2.4 fan-after-run-started flag */

void fan_afterrun_flag_clear(void)

{
  ushort uVar1;
  
  uVar1 = ff_capture_flags;
  ff_capture_flags = uVar1 & 0xffef;
  return;
}



//////// fan_control @ 125ee2  size 814
// callers: 138a2a

/* [high/b19] cooling-fan state machine E0B0 incl after-run + fan idle-up E314 */

void fan_control(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  byte bVar6;
  byte bVar7;
  ushort uVar8;
  
  sVar3 = fan_state;
  if (sVar3 == 0x10) {
    uVar8 = flags_fd1e;
    if ((((uVar8 & 0x1000) == 0) &&
        ((bVar1 = sens_coolant, DAT_10835b <= bVar1 || (uVar8 = DAT_00fd90, (uVar8 & 0x800) != 0))))
       && (cVar2 = fan_afterrun_window, cVar2 != '\0')) {
      bVar1 = sens_coolant;
      if ((fan_afterrun_on <= bVar1) || (uVar8 = DAT_00fd90, (uVar8 & 0x800) != 0)) {
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 | 0x2000;
        fan_afterrun_timer = fan_afterrun_max_time;
        uVar8 = ff_capture_flags;
        ff_capture_flags = uVar8 | 0x10;
        fan_state = 0x40;
      }
    }
    else {
      fan_state = 0x20;
    }
  }
  else if (sVar3 == 0x20) {
    uVar8 = fuel_cut_flags;
    if ((uVar8 & 0x2000) == 0) {
      uVar8 = flags_fd1e;
      if (((uVar8 & 0x1000) == 0) && (uVar8 = DAT_00fd1a, (uVar8 & 0x80) != 0)) {
        bVar6 = lib_sub_u8_floor0(fan_afterrun_on,fan_afterrun_hyst);
        bVar1 = sens_coolant;
        bVar7 = sens_coolant;
        if ((bVar6 == bVar7 || bVar6 < bVar1) || (uVar8 = DAT_00fd90, (uVar8 & 0x800) != 0)) {
          uVar8 = diag_lamp_status;
          diag_lamp_status = uVar8 | 0x2000;
          fan_state = 0x40;
        }
        else {
          fan_state = 0x10;
        }
      }
    }
    else if (((ign_altmode_enable & 0x80) == 0) ||
            (((bVar1 = sens_coolant, bVar1 < fan_coolant_on &&
              (uVar8 = DAT_00fd90, (uVar8 & 0x800) == 0)) && (uVar8 = DAT_00fd10, (uVar8 & 8) == 0))
            )) {
      uVar8 = DAT_00fd1a;
      DAT_00fd1a = uVar8 & 0xfff7;
      fan_state = 0x30;
    }
    else {
      fan_on_delay_timer = fan_low_on_delay;
      uVar8 = DAT_00fd1a;
      DAT_00fd1a = uVar8 | 0x10;
      fan_switchon_startup_timer = DAT_10836b;
      fan_state = 0x60;
    }
  }
  else if (sVar3 == 0x30) {
    uVar8 = flags_fd1e;
    if ((uVar8 & 0x1000) == 0) {
      fan_afterrun_start();
    }
    else {
      bVar1 = sens_coolant;
      if ((((fan_coolant_on <= bVar1) || (uVar8 = DAT_00fd90, (uVar8 & 0x800) != 0)) ||
          (uVar8 = DAT_00fd10, (uVar8 & 8) != 0)) && ((ign_altmode_enable & 0x80) != 0)) {
        fan_on_delay_timer = fan_low_on_delay;
        uVar8 = DAT_00fd1a;
        DAT_00fd1a = uVar8 | 0x10;
        fan_switchon_startup_timer = DAT_10836b;
        fan_state = 0x60;
      }
    }
  }
  else if (sVar3 == 0x50) {
    uVar8 = flags_fd1e;
    if ((uVar8 & 0x1000) == 0) {
      fan_afterrun_start();
      uVar8 = DAT_00fd1a;
      DAT_00fd1a = uVar8 & 0xffdf;
      uVar8 = DAT_00fd1a;
      DAT_00fd1a = uVar8 & 0xffef;
    }
    else {
      bVar6 = lib_sub_u8_floor0(fan_coolant_on,DAT_108358);
      bVar1 = sens_coolant;
      bVar7 = sens_coolant;
      if (((bVar6 != bVar7 && bVar1 <= bVar6) && (uVar8 = DAT_00fd90, (uVar8 & 0x800) == 0)) &&
         (uVar8 = DAT_00fd10, (uVar8 & 8) == 0)) {
        fan_on_delay_timer = fan_low_off_delay;
        fan_state = 0x70;
        uVar8 = DAT_00fd1a;
        DAT_00fd1a = uVar8 & 0xffdf;
        uVar8 = DAT_00fd1a;
        DAT_00fd1a = uVar8 & 0xffef;
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 & 0xefff;
      }
    }
  }
  else if (sVar3 == 0x40) {
    uVar8 = flags_fd1e;
    if (((uVar8 & 0x1000) != 0) ||
       (((bVar1 = sens_coolant, bVar1 < fan_coolant_off &&
         (uVar8 = DAT_00fd90, (uVar8 & 0x800) == 0)) || (cVar2 = fan_afterrun_timer, cVar2 == '\0'))
       )) {
      uVar8 = diag_lamp_status;
      diag_lamp_status = uVar8 & 0xdfff;
      fan_state = 0x20;
    }
  }
  else if (sVar3 == 0x60) {
    uVar8 = flags_fd1e;
    if ((uVar8 & 0x1000) == 0) {
      fan_afterrun_start();
      uVar8 = DAT_00fd1a;
      DAT_00fd1a = uVar8 & 0xffef;
    }
    else {
      cVar2 = fan_on_delay_timer;
      if (cVar2 == '\0') {
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 | 0x2000;
        fan_state = 0x50;
      }
    }
  }
  else if (sVar3 == 0x70) {
    uVar8 = flags_fd1e;
    if ((uVar8 & 0x1000) == 0) {
      fan_afterrun_start();
    }
    else {
      cVar2 = fan_on_delay_timer;
      if (cVar2 == '\0') {
        fan_state = 0x30;
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 & 0xdfff;
      }
    }
  }
  else if (sVar3 == 0) {
    fan_state = 0x10;
  }
  else {
    fan_reset();
  }
  sVar3 = fan_state;
  if (sVar3 != 0x10) {
    if (sVar3 == 0x20) {
      uVar8 = DAT_00fd1a;
      if ((uVar8 & 0x40) != 0) {
        diag_event_counter_bump(3);
        uVar8 = DAT_00fd1a;
        DAT_00fd1a = uVar8 & 0xffbf;
      }
    }
    else if (sVar3 == 0x30) {
      uVar8 = eng_throttle_flags;
      if (((uVar8 & 0x80) != 0) && (uVar8 = flags_fd1e, (uVar8 & 0x4000) == 0)) {
        uVar8 = ff_capture_flags;
        ff_capture_flags = uVar8 & 0xffef;
      }
    }
    else if (sVar3 == 0x50) {
      uVar8 = eng_throttle_flags;
      if (((uVar8 & 0x80) != 0) && (uVar8 = flags_fd1e, (uVar8 & 0x4000) == 0)) {
        uVar8 = ff_capture_flags;
        ff_capture_flags = uVar8 & 0xffef;
      }
      bVar7 = lib_add_u8_sat(fan_coolant_on,DAT_108360);
      bVar1 = sens_coolant;
      if ((bVar7 < bVar1) || (uVar8 = DAT_00fd10, (uVar8 & 0x10) != 0)) {
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 | 0x1000;
        uVar8 = DAT_00fd1a;
        DAT_00fd1a = uVar8 | 0x20;
      }
      bVar7 = lib_add_u8_sat(fan_coolant_on,DAT_108361);
      bVar1 = sens_coolant;
      if ((bVar1 <= bVar7) && (uVar8 = DAT_00fd10, (uVar8 & 0x10) == 0)) {
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 & 0xefff;
        uVar8 = DAT_00fd1a;
        DAT_00fd1a = uVar8 & 0xffdf;
      }
      bVar7 = lib_add_u8_sat(fan_coolant_on,DAT_108362);
      bVar1 = sens_coolant;
      if (bVar7 < bVar1) {
        uVar8 = DAT_00fd1a;
        DAT_00fd1a = uVar8 | 8;
      }
      bVar7 = lib_add_u8_sat(fan_coolant_on,DAT_108363);
      bVar1 = sens_coolant;
      if (bVar1 <= bVar7) {
        uVar8 = DAT_00fd1a;
        DAT_00fd1a = uVar8 & 0xfff7;
      }
    }
    else if (((sVar3 != 0x40) && (sVar3 != 0x60)) && (sVar3 != 0x70)) {
      if (sVar3 == 0) {
        fan_reset();
      }
      else {
        fan_reset();
      }
    }
  }
  uVar8 = DAT_00fd1a;
  if ((uVar8 & 0x10) == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = DAT_00fd1a;
    if ((uVar8 & 0x20) == 0) {
      uVar8 = ff_capture_flags;
      if ((uVar8 & 1) == 0) {
        bVar1 = DAT_108368;
      }
      else {
        bVar1 = fan_idle_load_vals;
      }
      uVar8 = (ushort)bVar1;
      cVar2 = fan_switchon_startup_timer;
      if (cVar2 != '\0') {
        uVar8 = uVar8 + DAT_10836a;
      }
    }
    else {
      uVar8 = ff_capture_flags;
      if ((uVar8 & 1) == 0) {
        uVar8 = (ushort)DAT_108369;
      }
      else {
        uVar8 = (ushort)DAT_108367;
      }
    }
  }
  fan_idle_load = uVar8 << 6;
  sVar3 = fan_state;
  if (sVar3 == 0x30) {
    uVar8 = DAT_00fd1a;
    DAT_00fd1a = uVar8 | 4;
  }
  else {
    uVar8 = DAT_00fd1a;
    DAT_00fd1a = uVar8 & 0xfffb;
  }
  uVar4 = DAT_00fd1a;
  uVar5 = flags_fd1e;
  uVar8 = DAT_00fd1a;
  DAT_00fd1a = uVar8 & 0xff7f | ((uVar5 & 0x1000) >> 0xc) << 7;
  fan_output();
  return;
}



//////// lamp_coolant_logic @ 126210  size 120
// callers: 1388cc

/* [high/b19] coolant over-temp warning lamp request FD70.9 */

void lamp_coolant_logic(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  byte bVar6;
  
  uVar4 = diag_lamp_status;
  bVar6 = lib_add_u8_sat(fan_coolant_on,lamp_coolant_on_offset);
  bVar2 = sens_coolant;
  if ((bVar6 < bVar2) && ((ign_altmode_enable & 0x80) != 0)) {
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 | 0x200;
  }
  bVar6 = lib_add_u8_sat(fan_coolant_on,lamp_coolant_off_offset);
  bVar2 = sens_coolant;
  if ((bVar2 <= bVar6) && (cVar1 = cksum_req_end, cVar1 == '\0')) {
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 & 0xfdff;
  }
  if ((((ign_altmode_enable & 0x80) != 0) &&
      (((uVar3 = DAT_00fd82, (uVar3 & 0x100) != 0 || (uVar3 = DAT_00fd82, (uVar3 & 1) != 0)) ||
       (uVar3 = flags_fd1e, (uVar3 & 1) != 0)))) && (uVar3 = Ram00fdde, (uVar3 & 0x100) == 0)) {
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 | 0x200;
  }
  uVar5 = diag_lamp_status;
  if ((bool)(((byte)((ushort)uVar5 >> 8) & 2 ^ (byte)((ushort)uVar4 >> 8) & 2) >> 1)) {
    fan_output();
  }
  bVar2 = eng_speed_rpm32;
  if (bVar2 < lamp_coolant_rpm_thr) {
    uVar3 = DAT_00fd84;
    DAT_00fd84 = uVar3 | 0x100;
  }
  else {
    uVar3 = DAT_00fd84;
    DAT_00fd84 = uVar3 & 0xfeff;
  }
  return;
}



//////// lamp_coolant_can_flag @ 126288  size 52
// callers: 12afa0

/* [high/b19] coolant over-temp hysteresis -> FD54.0 for CAN message */

void lamp_coolant_can_flag(void)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  
  bVar3 = lib_add_u8_sat(fan_coolant_on,lamp_coolant_on_offset);
  bVar1 = sens_coolant;
  if ((bVar3 < bVar1) && ((ign_altmode_enable & 0x80) != 0)) {
    uVar2 = can_status_flags;
    can_status_flags = uVar2 | 1;
  }
  bVar3 = lib_add_u8_sat(fan_coolant_on,lamp_coolant_off_offset);
  bVar1 = sens_coolant;
  if (bVar1 <= bVar3) {
    uVar2 = can_status_flags;
    can_status_flags = uVar2 & 0xfffe;
  }
  return;
}



//////// fan_afterrun_start @ 1262bc  size 82
// callers: 125ee2

/* [high/b19] decide/start fan after-run when engine stopped */

void fan_afterrun_start(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  
  bVar4 = lib_sub_u8_floor0(fan_afterrun_on,fan_afterrun_hyst);
  bVar1 = sens_coolant;
  bVar2 = sens_coolant;
  if ((bVar4 != bVar2 && bVar1 <= bVar4) && (uVar3 = DAT_00fd90, (uVar3 & 0x800) == 0)) {
    fan_state = 0x10;
    fan_afterrun_window = fan_afterrun_monitor_time;
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 & 0xdfff;
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 & 0xefff;
    return;
  }
  uVar3 = DAT_00fd90;
  if ((uVar3 & 0x800) == 0) {
    fan_afterrun_timer = fan_afterrun_max_time;
    uVar3 = ff_capture_flags;
    ff_capture_flags = uVar3 | 0x10;
  }
  else {
    fan_afterrun_timer = fan_afterrun_fault_time;
  }
  uVar3 = diag_lamp_status;
  diag_lamp_status = uVar3 | 0x2000;
  uVar3 = diag_lamp_status;
  diag_lamp_status = uVar3 & 0xefff;
  fan_state = 0x40;
  return;
}



//////// fan_reset @ 12630e  size 34
// callers: 125ea0 125ee2

/* [high/b19] fan module reset: clear timers/state/requests */

void fan_reset(void)

{
  ushort uVar1;
  
  fan_afterrun_window = 0;
  fan_afterrun_timer = 0;
  fan_on_delay_timer = 0;
  uVar1 = DAT_00fd1a;
  DAT_00fd1a = uVar1 & 0xffbf;
  uVar1 = DAT_00fd1a;
  DAT_00fd1a = uVar1 & 0xffef;
  uVar1 = DAT_00fd1a;
  DAT_00fd1a = uVar1 & 0xffdf;
  uVar1 = DAT_00fd1a;
  DAT_00fd1a = uVar1 & 0xfffb;
  fan_state = 0;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xdfff;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xefff;
  fan_output();
  return;
}



//////// fan_output @ 126330  size 66
// callers: 12630e 125ea6 126210 125ee2

/* [high/b19] copy logical fan requests to SPI output image FDB4 */

byte fan_output(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = ign_fixed_adv_override_opt & 1;
  if (bVar2 == 0) {
    bVar2 = lamp_coolant_output();
  }
  uVar1 = DAT_00fd36;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 & 0x7fff;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 0x4000) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 & 0xdfff;
      }
    }
    else {
      uVar1 = out_diag_state_b;
      out_diag_state_b = uVar1 | 0x8000;
      uVar1 = out_diag_state_b;
      if ((uVar1 & 0x4000) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 | 0x2000;
      }
    }
  }
  uVar1 = DAT_00fd38;
  if ((uVar1 & 2) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x1000) == 0) {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 & 0xfffd;
      uVar1 = out_diag_state_a;
      if ((uVar1 & 1) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 & 0xbfff;
      }
    }
    else {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 | 2;
      uVar1 = out_diag_state_a;
      if ((uVar1 & 1) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 | 0x4000;
        return bVar2;
      }
    }
  }
  return bVar2;
}



//////// lamp_coolant_output @ 126372  size 28
// callers: 126330

/* [high/b19] coolant-lamp request -> FDB4.8 output image */

void lamp_coolant_output(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd38;
  if ((uVar1 & 1) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x200) == 0) {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 & 0xff7f;
      uVar1 = out_diag_state_a;
      if ((uVar1 & 0x40) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 & 0xfeff;
      }
    }
    else {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 | 0x80;
      uVar1 = out_diag_state_a;
      if ((uVar1 & 0x40) == 0) {
        uVar1 = out_driver_image;
        out_driver_image = uVar1 | 0x100;
        return;
      }
    }
  }
  return;
}



//////// os_init_stub_12638e @ 12638e  size 2
// callers: 12c90c

/* [high/b19] empty init hook (single rets) */

void os_init_stub_12638e(void)

{
  return;
}



//////// lam_purge_keyon @ 126390  size 14
// callers: 12c7c0

/* [high/b19] purge key-on: reset + arm PWM0 interrupt */

void lam_purge_keyon(void)

{
  ushort uVar1;
  
  lam_purge_reset();
  __atomic(3);
  uVar1 = os_flags;
  os_flags = uVar1 | 0x80;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 & 0xefff;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 | 0x100;
  return;
}



//////// lam_purge_keyoff @ 12639e  size 6
// callers: 12c8a2

/* [high/b19] purge key-off: lam_purge_reset */

void lam_purge_keyoff(void)

{
  lam_purge_reset();
  return;
}



//////// lam_purge_init @ 1263a4  size 6
// callers: 12c9d6

/* [high/b19] purge init-list2 hook: lam_purge_reset */

void lam_purge_init(void)

{
  lam_purge_reset();
  return;
}



//////// lam_purge_control @ 1263aa  size 1388
// callers: 1389b0

/* [high/b19] canister-purge controller: mode/state/flow/duty */

void lam_purge_control(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  undefined2 uVar5;
  undefined1 uVar6;
  ushort uVar7;
  undefined1 uVar8;
  ushort uVar9;
  undefined2 uVar10;
  
  uVar9 = DAT_00fd1c;
  if ((uVar9 & 0x10) == 0) {
    uVar9 = lib_add_u16_sat(lam_purge_run_rpm32,lam_purge_run_rpm32_hyst);
    bVar3 = eng_speed_rpm32;
    if (uVar9 < bVar3) {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x10;
    }
  }
  else {
    bVar3 = eng_speed_rpm32;
    if (bVar3 < lam_purge_run_rpm32) {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 & 0xffef;
    }
  }
  uVar9 = DAT_00fd1c;
  if ((uVar9 & 0x10) == 0) {
    lam_purge_pwm_freq = lam_purge_pwm_freq_idle;
    lam_purge_pwm_scale = lam_purge_pwm_scale_off;
  }
  else {
    lam_purge_pwm_freq = lam_purge_pwm_freq_run;
    lam_purge_pwm_scale = lam_purge_pwm_scale_run;
  }
  if ((cfg_opt_0350 & 1) != 0) {
    lam_purge_duty = lam_purge_fixed_duty;
    goto LAB_1268e8;
  }
  uVar9 = DAT_00fd1c;
  if ((((uVar9 & 4) != 0) || (uVar9 = DAT_00fd1a, (uVar9 & 0x400) == 0)) ||
     (sVar4 = lam_purge_conc, sVar4 == 0)) {
    uVar8 = lam_purge_timer_copy0;
    lam_purge_learn_min_timer = uVar8;
  }
  uVar9 = DAT_00fd1a;
  if ((uVar9 & 0x400) == 0) {
    uVar8 = lam_purge_timer_copy1;
    lam_purge_learn_max_timer = uVar8;
  }
  uVar9 = DAT_00fd72;
  if ((uVar9 & 0x40) == 0) {
    cVar1 = lam_purge_holdoff_timer;
    cVar2 = lam_purge_timer_copy2;
    if (cVar1 != cVar2) {
      lam_purge_holdoff_timer = cVar1 + '\x01';
      uVar8 = lib_sub_u8_floor0(cVar1 + '\x01',lam_purge_relearn_decr);
      lam_purge_holdoff_timer = uVar8;
    }
  }
  uVar9 = immo_notauth_lamp_flag;
  if (((uVar9 & 0x10) == 0) ||
     ((uVar9 = DAT_00fd1a, (uVar9 & 0x8000) == 0 && (uVar9 = DAT_00fd1c, (uVar9 & 2) == 0)))) {
    lam_purge_open_delay = lam_purge_open_delay_time;
  }
  else {
    cVar1 = lam_purge_open_delay;
    if (cVar1 != '\0') {
      lam_purge_open_delay = cVar1 + -1;
    }
  }
  uVar9 = DAT_00fd88;
  if ((((uVar9 & 0x20) == 0) && (uVar9 = DAT_00fd86, (uVar9 & 0x20) == 0)) &&
     ((bVar3 = sens_coolant, lam_purge_min_coolant < bVar3 &&
      (bVar3 = sens_iat, lam_purge_min_iat < bVar3)))) {
    uVar9 = eng_throttle_flags;
    if ((((uVar9 & 0x20) == 0) && (uVar9 = DAT_00fd90, (uVar9 & 0x1000) == 0)) ||
       ((uVar9 = DAT_00fd90, (uVar9 & 0x1000) != 0 && (bVar3 = eng_speed_rpm32, DAT_108373 < bVar3))
       )) {
      uVar9 = immo_status_word;
      if ((uVar9 & 0x80) != 0) {
        uVar8 = load_map_pred;
        uVar6 = load_baro_inv;
        uVar9 = lib_add_u16_sat(uVar8,uVar6);
        if ((uVar9 <= lam_purge_partload_load_max) && (uVar9 = DAT_00fd92, (uVar9 & 0x8000) == 0)) {
          uVar9 = DAT_00fd1a;
          DAT_00fd1a = uVar9 | 0x8000;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 & 0xfffe;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 & 0xfffd;
          goto LAB_12656c;
        }
      }
      bVar3 = sens_coolant;
      if ((((bVar3 < DAT_108376) || (uVar9 = eng_throttle_flags, (uVar9 & 1) != 0)) ||
          (uVar9 = DAT_00fd92, (uVar9 & 0x8000) != 0)) ||
         (((ign_altmode_enable & 4) == 0 || (uVar9 = DAT_00fd2e, (uVar9 & 0x1000) != 0)))) {
LAB_12650e:
        uVar9 = fuel_film_flags;
        if (((((uVar9 & 1) != 0) || (uVar9 = eng_throttle_flags, (uVar9 & 1) != 0)) &&
            (uVar9 = fuel_cut_flags, (uVar9 & 1) == 0)) &&
           (((uVar9 = flags_fd1e, (uVar9 & 0x4000) == 0 &&
             (uVar9 = DAT_00fd22, (uVar9 & 0x1000) == 0)) &&
            (uVar9 = DAT_00fd22, (uVar9 & 0x2000) == 0)))) {
          uVar9 = DAT_00fd1a;
          DAT_00fd1a = uVar9 & 0x7fff;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 | 1;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 & 0xfffd;
          goto LAB_12656c;
        }
      }
      else {
        uVar8 = load_map_pred;
        uVar6 = load_baro_inv;
        uVar9 = lib_add_u16_sat(uVar8,uVar6);
        if ((lam_purge_partload_load_max < uVar9) && (uVar9 = immo_status_word, (uVar9 & 0x80) != 0)
           ) goto LAB_12650e;
      }
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 & 0x7fff;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 & 0xfffe;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 & 0xfffd;
    }
    else {
      bVar3 = sens_coolant;
      if (((lam_purge_idle_coolant_thr < bVar3) &&
          (bVar3 = sens_iat, lam_purge_idle_iat_thr < bVar3)) &&
         ((uVar9 = immo_status_word, (uVar9 & 0x80) != 0 &&
          ((uVar9 = immo_notauth_lamp_flag, (uVar9 & 0x2000) != 0 &&
           (uVar9 = DAT_00fd92, (uVar9 & 0x8000) == 0)))))) {
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 2;
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0x7fff;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfffe;
      }
      else {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0x7fff;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfffe;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfffd;
      }
    }
  }
  else {
    uVar9 = DAT_00fd1a;
    DAT_00fd1a = uVar9 & 0x7fff;
    uVar9 = DAT_00fd1c;
    DAT_00fd1c = uVar9 & 0xfffe;
    uVar9 = DAT_00fd1c;
    DAT_00fd1c = uVar9 & 0xfffd;
  }
LAB_12656c:
  uVar9 = fuel_film_flags;
  if (((uVar9 & 0x20) == 0) && (uVar9 = DAT_00fd2c, (uVar9 & 0x80) == 0)) {
    uVar9 = DAT_00fd1a;
    DAT_00fd1a = uVar9 | 0x4000;
  }
  else {
    uVar9 = DAT_00fd1a;
    DAT_00fd1a = uVar9 & 0xbfff;
  }
  uVar9 = DAT_00fd1a;
  if ((uVar9 & 0x400) == 0) {
    uVar10 = lam_factor_mean;
    lam_purge_lam_ref = uVar10;
  }
  sVar4 = lam_purge_state;
  if (sVar4 == 0) {
    lam_purge_state = 0x10;
  }
  else if (sVar4 == 0x10) {
    uVar9 = DAT_00fd2e;
    if (((uVar9 & 0x400) == 0) && (sVar4 = lam_noswitch_accum, sVar4 == 0)) {
      uVar9 = PSW;
      PSW = uVar9 | 0x40;
    }
    else {
      uVar9 = PSW;
      PSW = uVar9 & 0xffbf;
    }
    uVar9 = PSW;
    uVar9 = (uVar9 & 0x40) >> 6;
    uVar7 = immo_notauth_lamp_flag;
    if (((uVar7 & 0x10) == 0) ||
       ((((uVar7 = DAT_00fd1a, (uVar7 & 0x8000) == 0 && (uVar7 = DAT_00fd1c, (uVar7 & 2) == 0)) ||
         (cVar1 = lam_purge_holdoff_timer, cVar1 != '\0')) ||
        ((uVar9 == 0 || (cVar1 = lam_purge_open_delay, cVar1 != '\0')))))) {
      uVar7 = immo_notauth_lamp_flag;
      if (((((uVar7 & 8) == 0) ||
           ((uVar7 = DAT_00fd1a, (uVar7 & 0x8000) == 0 && (uVar7 = DAT_00fd1c, (uVar7 & 2) == 0))))
          || (uVar9 == 0)) || (uVar9 = DAT_00fd1a, (uVar9 & 0x100) != 0)) {
        uVar9 = DAT_00fd1c;
        if (((uVar9 & 1) != 0) && (uVar9 = immo_notauth_lamp_flag, (uVar9 & 8) != 0)) {
          uVar9 = DAT_00fd1a;
          DAT_00fd1a = uVar9 & 0xfeff;
          uVar9 = DAT_00fd1a;
          DAT_00fd1a = uVar9 | 0x800;
          uVar9 = DAT_00fd72;
          DAT_00fd72 = uVar9 | 0x40;
          lam_purge_ramp = 0;
          lam_purge_factor_raw = 0xff;
          lam_purge_factor = 0xff;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 | 8;
          lam_purge_state = 0x40;
        }
      }
      else {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0xfeff;
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 | 0x800;
        uVar9 = DAT_00fd72;
        DAT_00fd72 = uVar9 | 0x40;
        lam_purge_state = 0x30;
      }
    }
    else {
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 | 0x400;
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 | 0x800;
      uVar9 = DAT_00fd72;
      DAT_00fd72 = uVar9 | 0x40;
      lam_purge_ramp = 0;
      lam_purge_factor_raw = 0xff;
      lam_purge_state = 0x20;
      cVar1 = lam_purge_relearn_timer;
      if (cVar1 == '\0') {
        lam_purge_conc = 0xffff;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfffb;
        lam_purge_learn_min_timer = lam_purge_learn_min_time;
        lam_purge_learn_max_timer = lam_purge_learn_max_time;
      }
    }
  }
  else if (sVar4 == 0x20) {
    uVar9 = DAT_00fd1c;
    if (((uVar9 & 1) == 0) || (uVar9 = immo_notauth_lamp_flag, (uVar9 & 8) == 0)) {
      uVar9 = DAT_00fd1a;
      if (((((uVar9 & 0x8000) == 0) && (uVar9 = DAT_00fd1c, (uVar9 & 2) == 0)) ||
          (uVar9 = immo_notauth_lamp_flag, (uVar9 & 8) == 0)) ||
         ((uVar9 = immo_notauth_lamp_flag, (uVar9 & 0x10) != 0 &&
          (((uVar9 = lam_purge_conc, uVar9 <= (ushort)DAT_10837a * 0x100 ||
            (cVar1 = lam_purge_learn_min_timer, cVar1 != '\0')) ||
           (bVar3 = sens_coolant, bVar3 <= DAT_108379)))))) {
        uVar9 = immo_notauth_lamp_flag;
        if (((((uVar9 & 0x10) == 0) && (uVar9 = immo_notauth_lamp_flag, (uVar9 & 8) == 0)) &&
            (sVar4 = lam_purge_ramp, sVar4 == 0)) ||
           (((uVar9 = DAT_00fd1a, (uVar9 & 0x8000) == 0 && (uVar9 = DAT_00fd1c, (uVar9 & 1) == 0))
            && (uVar9 = DAT_00fd1c, (uVar9 & 2) == 0)))) {
          uVar9 = DAT_00fd1a;
          DAT_00fd1a = uVar9 & 0xfbff;
          uVar9 = DAT_00fd1a;
          DAT_00fd1a = uVar9 & 0xf7ff;
          uVar9 = DAT_00fd1a;
          DAT_00fd1a = uVar9 & 0xfeff;
          uVar9 = DAT_00fd1a;
          DAT_00fd1a = uVar9 & 0xfdff;
          uVar9 = DAT_00fd72;
          DAT_00fd72 = uVar9 & 0xffbf;
          lam_purge_flow = 0;
          lam_purge_ramp = 0;
          lam_purge_flow_scaled = 0;
          lam_purge_factor_raw = 0xff;
          lam_purge_open_delay = lam_purge_open_delay_time;
          lam_purge_state = 0x10;
          cVar1 = lam_purge_learn_max_timer;
          if (cVar1 == '\0') {
            lam_purge_relearn_timer = 0;
          }
          else {
            lam_purge_relearn_timer = lam_purge_relearn_time;
          }
          cVar1 = lam_purge_learn_min_timer;
          if ((cVar1 != '\0') &&
             ((uVar9 = immo_notauth_lamp_flag, (uVar9 & 0x10) != 0 ||
              (uVar9 = immo_notauth_lamp_flag, (uVar9 & 8) != 0)))) {
            uVar9 = DAT_00fd1a;
            DAT_00fd1a = uVar9 | 0x1000;
          }
        }
      }
      else {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0xfbff;
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0xfeff;
        lam_purge_holdoff_timer = lam_purge_holdoff_time;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 4;
        lam_purge_state = 0x30;
      }
    }
    else {
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 & 0xfbff;
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 & 0xfeff;
      lam_purge_factor_raw = 0xff;
      lam_purge_factor = 0xff;
      lam_purge_relearn_timer = lam_purge_relearn_time;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 8;
      lam_purge_state = 0x40;
    }
  }
  else if (sVar4 == 0x30) {
    uVar9 = immo_notauth_lamp_flag;
    if ((((uVar9 & 8) == 0) && (sVar4 = lam_purge_ramp, sVar4 == 0)) ||
       ((uVar9 = DAT_00fd1a, (uVar9 & 0x8000) == 0 &&
        ((uVar9 = DAT_00fd1c, (uVar9 & 1) == 0 && (uVar9 = DAT_00fd1c, (uVar9 & 2) == 0)))))) {
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 & 0xf7ff;
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 & 0xfdff;
      uVar9 = DAT_00fd72;
      DAT_00fd72 = uVar9 & 0xffbf;
      lam_purge_flow = 0;
      lam_purge_ramp = 0;
      lam_purge_flow_scaled = 0;
      lam_purge_factor_raw = 0xff;
      lam_purge_open_delay = lam_purge_open_delay_time;
      lam_purge_state = 0x10;
    }
    else {
      uVar9 = DAT_00fd1c;
      if (((uVar9 & 1) != 0) && (uVar9 = immo_notauth_lamp_flag, (uVar9 & 8) != 0)) {
        lam_purge_factor_raw = 0xff;
        lam_purge_factor = 0xff;
        lam_purge_state = 0x40;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 8;
      }
    }
  }
  else if (sVar4 == 0x40) {
    uVar9 = DAT_00fd1c;
    if (((uVar9 & 1) == 0) ||
       ((uVar9 = immo_notauth_lamp_flag, (uVar9 & 8) == 0 && (sVar4 = lam_purge_ramp, sVar4 == 0))))
    {
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 & 0xf7ff;
      uVar9 = DAT_00fd1a;
      DAT_00fd1a = uVar9 & 0xfdff;
      lam_purge_flow = 0;
      lam_purge_ramp = 0;
      lam_purge_flow_scaled = 0;
      lam_purge_factor_raw = 0xff;
      uVar9 = DAT_00fd72;
      DAT_00fd72 = uVar9 & 0xffbf;
      lam_purge_open_delay = lam_purge_open_delay_time;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 & 0xfff7;
      lam_purge_state = 0x10;
    }
  }
  else {
    lam_purge_reset();
  }
  uVar9 = DAT_00fd72;
  if ((uVar9 & 0x40) != 0) {
    lib_axis_save_x();
    uVar8 = sens_map;
    lib_axis_search_u8_y(0x5adb,uVar8);
    uVar10 = lib_interp2d_u16((short)&lam_purge_flow_map);
    lam_purge_flow_req = uVar10;
    lam_purge_duty_schedule();
  }
  lam_purge_factor();
  sVar4 = lam_purge_state;
  if (sVar4 != 0) {
    if (sVar4 == 0x10) {
      uVar9 = DAT_00fd1a;
      if ((((uVar9 & 0x8000) == 0) && (uVar9 = DAT_00fd1c, (uVar9 & 2) == 0)) &&
         (uVar9 = DAT_00fd1c, (uVar9 & 1) == 0)) {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0xfdff;
      }
      else {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 | 0x200;
      }
      cVar1 = lam_purge_holdoff_timer;
      if (((cVar1 == '\0') && (uVar9 = immo_notauth_lamp_flag, (uVar9 & 0x2000) != 0)) &&
         ((uVar9 = DAT_00fd1a, (uVar9 & 0x8000) != 0 || (uVar9 = DAT_00fd1c, (uVar9 & 2) != 0)))) {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 | 0x100;
      }
      else {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0xfeff;
      }
    }
    else if (sVar4 == 0x20) {
      cVar1 = lam_purge_learn_min_timer;
      if (cVar1 == '\0') {
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 4;
      }
      else {
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfffb;
      }
      cVar1 = lam_purge_learn_max_timer;
      if (cVar1 == '\0') {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0xfdff;
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0xfeff;
      }
    }
    else if (sVar4 == 0x30) {
      cVar1 = lam_purge_holdoff_timer;
      if ((cVar1 == '\0') && (uVar9 = immo_notauth_lamp_flag, (uVar9 & 0x2000) != 0)) {
        uVar9 = DAT_00fd1a;
        DAT_00fd1a = uVar9 & 0xfdff;
      }
    }
    else if (sVar4 != 0x40) {
      lam_purge_reset();
    }
  }
  uVar8 = lam_purge_state._0_1_;
  lam_purge_state_lo = uVar8;
  uVar9 = DAT_00fd72;
  if ((uVar9 & 0x40) == 0) {
    uVar9 = DAT_00fd1c;
    if ((uVar9 & 0x10) == 0) {
      uVar10 = lam_purge_closed_duty_idle;
    }
    else {
      uVar10 = lam_purge_closed_duty_run;
    }
  }
  else {
    uVar10 = lam_purge_flow;
    uVar5 = lam_purge_pwm_scale;
    uVar10 = lib_add_u16_sat(uVar10,uVar5);
    uVar10 = lib_muldiv_u16_sat(uVar10,0xa4,0x40);
  }
  lam_purge_duty = uVar10;
  uVar8 = lam_purge_learn_min_timer;
  lam_purge_timer_copy0 = uVar8;
  uVar8 = lam_purge_learn_max_timer;
  lam_purge_timer_copy1 = uVar8;
  uVar8 = lam_purge_holdoff_timer;
  lam_purge_timer_copy2 = uVar8;
LAB_1268e8:
  uVar9 = lam_purge_flow;
  lam_purge_idle_air = (short)((uint)uVar9 * (uint)lam_purge_idle_air_gain >> 8);
  uVar8 = lam_purge_pwm_freq;
  uVar10 = lam_purge_duty;
  out_pwm0_set_freq_duty(uVar8,uVar10);
  return;
}



//////// lam_purge_adapt_fast @ 126916  size 50
// callers: 138802

/* [high/b19] 32ms purge adaptation step (concentration + valve ramp) */

void lam_purge_adapt_fast(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = immo_status_word;
  if ((((uVar2 & 0x80) != 0) && (uVar2 = DAT_00fd30, (uVar2 & 0x4000) != 0)) &&
     (uVar2 = DAT_00fd30, (uVar2 & 0x8000) != 0)) {
    uVar2 = DAT_00fd2e;
    if ((((uVar2 & 0x400) == 0) && (sVar1 = lam_factor, sVar1 != 0)) && (sVar1 != -1)) {
      lam_purge_conc_adapt();
    }
    uVar2 = DAT_00fd1a;
    if ((((uVar2 & 0x800) != 0) && (uVar2 = DAT_00fd1c, (uVar2 & 8) == 0)) &&
       (uVar2 = DAT_00fd32, (uVar2 & 8) == 0)) {
      lam_purge_duty_ramp();
    }
  }
  return;
}



//////// lam_purge_adapt_slow @ 126948  size 64
// callers: 138a42

/* [high/b19] 512ms purge adaptation step (complement of fast) */

void lam_purge_adapt_slow(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = DAT_00fd1c;
  if ((uVar2 & 8) == 0) {
    uVar2 = immo_status_word;
    if (((((uVar2 & 0x80) != 0) && (uVar2 = DAT_00fd2e, (uVar2 & 0x400) != 0)) ||
        (sVar1 = lam_factor, sVar1 == 0)) || (sVar1 == -1)) {
      lam_purge_conc_adapt();
    }
  }
  else {
    uVar3 = lam_purge_conc;
    uVar3 = lib_add_u16_sat(uVar3,lam_purge_fixed_step);
    lam_purge_conc = uVar3;
  }
  uVar2 = DAT_00fd32;
  if ((((uVar2 & 8) != 0) && (uVar2 = DAT_00fd1a, (uVar2 & 0x800) != 0)) ||
     (uVar2 = DAT_00fd1c, (uVar2 & 8) != 0)) {
    lam_purge_duty_ramp();
  }
  return;
}



//////// lam_purge_learn @ 126988  size 278
// callers: 130e64

/* [high/b19] fast vapour-concentration learning at a lambda event */

void lam_purge_learn(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  byte bVar7;
  undefined1 uVar8;
  ushort uVar9;
  undefined2 uVar10;
  
  uVar9 = DAT_00fd1a;
  DAT_00fd1a = uVar9 & 0xdfff;
  uVar9 = DAT_00fd1c;
  if ((uVar9 & 4) != 0) {
    return;
  }
  uVar9 = DAT_00fd1a;
  if ((uVar9 & 0x400) == 0) {
    return;
  }
  cVar1 = lam_purge_flow_scaled;
  if (cVar1 == '\0') {
    return;
  }
  uVar8 = lam_factor_hi_prev;
  uVar9 = lam_factor;
  bVar7 = lib_absdiff_u8(uVar8,uVar9 >> 8);
  if (bVar7 < lam_purge_learn_lam_thr) {
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf;
  }
  else {
    uVar9 = PSW;
    PSW = uVar9 | 0x40;
  }
  uVar9 = PSW;
  uVar9 = (uVar9 & 0x40) >> 6;
  uVar5 = DAT_00fd30;
  if ((uVar5 & 0x4000) != 0) {
    sVar3 = lam_purge_conc;
    if (sVar3 == 0) goto LAB_126a2e;
    if (uVar9 == 0) {
LAB_1269e4:
      uVar10 = lam_purge_lam_ref;
      uVar4 = lam_factor;
      uVar9 = lib_sub_u16_floor0(uVar10,uVar4);
      if (uVar9 <= (ushort)lam_purge_learn_lam_thr2 * 0x100) goto LAB_126a2e;
    }
    else {
      uVar5 = lam_factor;
      uVar9 = lam_purge_lam_ref;
      if (uVar9 <= uVar5) goto LAB_1269e4;
    }
    uVar9 = DAT_00fd1a;
    DAT_00fd1a = uVar9 | 0x2000;
    goto LAB_126a2e;
  }
  sVar3 = lam_purge_conc;
  if (sVar3 == -1) goto LAB_126a2e;
  if (uVar9 == 0) {
LAB_126a16:
    uVar4 = lam_factor;
    uVar10 = lam_purge_lam_ref;
    uVar9 = lib_sub_u16_floor0(uVar4,uVar10);
    if (uVar9 <= (ushort)lam_purge_learn_lam_thr2 * 0x100) goto LAB_126a2e;
  }
  else {
    uVar6 = lam_factor;
    uVar9 = lam_purge_lam_ref;
    uVar5 = lam_purge_lam_ref;
    if (uVar6 == uVar5 || uVar6 < uVar9) goto LAB_126a16;
  }
  uVar9 = DAT_00fd1a;
  DAT_00fd1a = uVar9 | 0x2000;
LAB_126a2e:
  uVar9 = DAT_00fd1a;
  if ((uVar9 & 0x2000) != 0) {
    bVar2 = eng_speed_rpm32;
    bVar7 = lam_purge_flow_scaled;
    uVar8 = lib_limit_u8(((ushort)lam_purge_learn_step_gain * (ushort)bVar2) / (ushort)bVar7);
    lam_purge_learn_remainder = uVar8;
    uVar10 = lib_clamp_u16(uVar8,0,lam_purge_learn_step_max);
    uVar9 = DAT_00fd30;
    if ((uVar9 & 0x4000) == 0) {
      uVar4 = lam_purge_conc;
      uVar10 = lib_add_u16_sat(uVar4,uVar10);
      lam_purge_conc = uVar10;
    }
    else {
      uVar4 = lam_purge_conc;
      uVar10 = lib_sub_u16_floor0(uVar4,uVar10);
      lam_purge_conc = uVar10;
    }
    uVar8 = lam_purge_learn_remainder;
    uVar8 = lib_sub_u8_floor0(uVar8,lam_purge_learn_step_max);
    lam_purge_learn_remainder = uVar8;
  }
  return;
}



//////// lam_purge_reset @ 126a9e  size 124
// callers: 12639e 1263a4 1263aa 126390

/* [high/b19] full purge reset (flows/state/factors/flags/PWM) */

void lam_purge_reset(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  lam_purge_flow = 0;
  lam_purge_ramp = 0;
  lam_purge_flow_scaled = 0;
  lam_purge_factor_raw = 0xff;
  lam_purge_factor = 0xff;
  lam_purge_conc = 0xffff;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xdfff;
  lam_purge_relearn_timer = 0;
  lam_purge_timer_copy0 = 0;
  lam_purge_learn_min_timer = 0;
  lam_purge_timer_copy1 = 0;
  lam_purge_learn_max_timer = 0;
  lam_purge_timer_copy2 = 0;
  lam_purge_holdoff_timer = 0;
  lam_purge_open_delay = lam_purge_open_delay_time;
  uVar2 = DAT_00fd1c;
  DAT_00fd1c = uVar2 & 0xfffe;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0x7fff;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xbfff;
  uVar2 = DAT_00fd1c;
  DAT_00fd1c = uVar2 & 0xfffd;
  uVar2 = DAT_00fd72;
  DAT_00fd72 = uVar2 & 0xffbf;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xefff;
  uVar2 = DAT_00fd1c;
  DAT_00fd1c = uVar2 & 0xfffb;
  lam_purge_state = 0;
  lam_purge_state_lo = 0;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xf7ff;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xfbff;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xfdff;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xfeff;
  uVar2 = DAT_00fd1c;
  DAT_00fd1c = uVar2 & 0xfff7;
  lam_purge_duty = lam_purge_closed_duty_idle;
  uVar2 = DAT_00fd1c;
  DAT_00fd1c = uVar2 & 0xffef;
  lam_purge_pwm_freq = lam_purge_pwm_freq_idle;
  uVar1 = lam_purge_duty;
  out_pwm0_set_freq_duty(lam_purge_pwm_freq_idle,uVar1);
  return;
}



//////// lam_purge_duty_schedule @ 126b1a  size 282
// callers: 1263aa

/* [med/b20] select purge duty/flow limit from run/transient flags, write E0BA/E322/E31C */

void lam_purge_duty_schedule(void)

{
  byte bVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  undefined2 uVar5;
  byte unaff_RL6;
  ushort uVar6;
  
  uVar6 = eng_throttle_flags;
  if ((uVar6 & 1) == 0) {
    uVar6 = immo_notauth_lamp_flag;
    if ((((uVar6 & 8) == 0) && (uVar6 = immo_notauth_lamp_flag, (uVar6 & 0x10) == 0)) ||
       (uVar6 = DAT_00fd1a, (uVar6 & 0x4000) == 0)) {
      unaff_RL6 = 0;
      uVar6 = (ushort)DAT_108395;
    }
    else {
      uVar6 = DAT_00fd1a;
      if (((uVar6 & 0x800) == 0) || (uVar6 = DAT_00fd1a, (uVar6 & 0x400) != 0)) {
        uVar6 = DAT_00fd1a;
        if ((uVar6 & 0x400) != 0) {
          uVar6 = DAT_00fd1c;
          if ((uVar6 & 2) == 0) {
            unaff_RL6 = DAT_108389;
          }
          else {
            unaff_RL6 = DAT_10838b;
          }
        }
      }
      else {
        uVar6 = DAT_00fd1c;
        if ((uVar6 & 2) == 0) {
          unaff_RL6 = lam_purge_duty_tab;
        }
        else {
          unaff_RL6 = DAT_10838a;
        }
      }
      uVar6 = DAT_00fd1c;
      if ((uVar6 & 4) == 0) {
        uVar6 = DAT_00fd1c;
        if ((uVar6 & 2) == 0) {
          uVar6 = (ushort)DAT_108391;
        }
        else {
          uVar6 = (ushort)DAT_108393;
        }
      }
      else {
        uVar6 = DAT_00fd1c;
        if ((uVar6 & 2) == 0) {
          uVar6 = (ushort)DAT_108392;
        }
        else {
          uVar6 = (ushort)DAT_108394;
        }
      }
    }
    uVar4 = DAT_00fd1c;
    if ((uVar4 & 4) == 0) {
      uVar4 = DAT_00fd1c;
      if ((uVar4 & 2) == 0) {
        uVar5 = lam_purge_word_tab;
      }
      else {
        uVar5 = DAT_10a6ee;
      }
    }
    else {
      uVar4 = DAT_00fd1c;
      if ((uVar4 & 2) == 0) {
        uVar5 = DAT_10a6ec;
      }
      else {
        uVar5 = DAT_10a6f0;
      }
    }
  }
  else {
    uVar6 = (ushort)DAT_108396;
    uVar5 = DAT_10a6f2;
    unaff_RL6 = DAT_10838c;
  }
  sVar3 = lam_purge_conc;
  uVar4 = lib_muldiv_u16_sat(0x100,uVar5,-1 - sVar3);
  if (0xff < uVar4) {
    uVar4 = 0xff;
  }
  lam_purge_ramp_target = (char)uVar4;
  lam_purge_ramp_step = (uVar4 << 8) / uVar6;
  bVar1 = lam_purge_ramp_target;
  if (unaff_RL6 < bVar1) {
    lam_purge_ramp_target = unaff_RL6;
  }
  uVar5 = lam_purge_flow_req;
  uVar2 = lam_purge_ramp;
  uVar5 = lib_muldiv_u16_sat(uVar5,uVar2,(ushort)lam_purge_flow_scale << 8);
  lam_purge_flow = uVar5;
  uVar5 = lam_purge_pwm_scale;
  uVar4 = lib_sub_u16_floor0(lam_purge_flow_limit,uVar5);
  uVar6 = lam_purge_flow;
  if (uVar4 < uVar6) {
    lam_purge_flow = uVar4;
  }
  return;
}



//////// lam_purge_conc_adapt @ 126c34  size 76
// callers: 126948 126916

/* [med/b20] while purging (FD1A.10) nudge vapour conc E320 toward lambda mean by rate cal 0x37B */

void lam_purge_conc_adapt(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = DAT_00fd1a;
  if ((uVar2 & 0x400) != 0) {
    uVar1 = lam_factor_mean;
    uVar4 = lam_purge_lam_ref;
    uVar4 = lib_absdiff_u16(uVar1,uVar4);
    uVar4 = lib_mul_u16_q12_sat(lam_purge_adapt_gain,uVar4);
    uVar3 = lam_factor_mean;
    uVar2 = lam_purge_lam_ref;
    if (uVar3 < uVar2) {
      uVar1 = lam_purge_conc;
      uVar4 = lib_sub_u16_floor0(uVar1,uVar4);
      lam_purge_conc = uVar4;
    }
    else {
      uVar1 = lam_purge_conc;
      uVar4 = lib_add_u16_sat(uVar1,uVar4);
      lam_purge_conc = uVar4;
    }
  }
  return;
}



//////// lam_purge_duty_ramp @ 126c80  size 90
// callers: 126948 126916

/* [med/b20] ramp purge duty E31E toward E0BA*256 in steps of E322 */

void lam_purge_duty_ramp(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  bVar1 = lam_purge_ramp_target;
  uVar2 = lam_purge_ramp;
  uVar3 = lam_purge_ramp;
  if ((ushort)bVar1 * 0x100 == uVar3 || (ushort)bVar1 * 0x100 < uVar2) {
    uVar5 = lam_purge_ramp;
    uVar4 = lam_purge_ramp_step;
    uVar5 = lib_sub_u16_floor0(uVar5,uVar4);
    lam_purge_ramp = uVar5;
    bVar1 = lam_purge_ramp_target;
    uVar2 = lam_purge_ramp;
    uVar3 = lam_purge_ramp;
    if ((ushort)bVar1 * 0x100 != uVar3 && uVar2 <= (ushort)bVar1 * 0x100) {
      bVar1 = lam_purge_ramp_target;
      lam_purge_ramp = (ushort)bVar1 << 8;
    }
  }
  else {
    uVar5 = lam_purge_ramp;
    uVar4 = lam_purge_ramp_step;
    uVar5 = lib_add_u16_sat(uVar5,uVar4);
    lam_purge_ramp = uVar5;
    bVar1 = lam_purge_ramp_target;
    uVar2 = lam_purge_ramp;
    if ((ushort)bVar1 * 0x100 < uVar2) {
      lam_purge_ramp = (ushort)bVar1 * 0x100;
    }
  }
  return;
}



//////// lam_purge_pair_split_calc @ 126cda  size 28
// callers: 126cf6

/* [med/b20] E0B3 = 65536/(E0B2+256), per-pair purge fuel split */

void lam_purge_pair_split_calc(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  bVar1 = lam_purge_factor;
  uVar3 = lib_div_u32_u16_sat(0,1,bVar1 + 0x100);
  uVar2 = lib_limit_u8(uVar3);
  lam_purge_pair_split = uVar2;
  return;
}



//////// lam_purge_factor @ 126cf6  size 222
// callers: 1263aa

/* [med/b20] purge fuel factor E0B2/E0B8 ramp (curve 0x037F) or direct from duty */

void lam_purge_factor(void)

{
  char cVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined2 uVar6;
  short sVar7;
  byte bVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  ushort uVar11;
  
  uVar11 = DAT_00fd72;
  if ((uVar11 & 0x40) == 0) {
    cVar3 = lam_purge_factor_raw;
    cVar1 = lam_purge_factor;
    if (cVar3 != cVar1) {
      uVar9 = crank_rpm_axis;
      bVar8 = lib_interp1d_u8_equidistant(0x37f,0x5ac2,uVar9);
      uVar4 = lam_purge_factor_raw;
      uVar9 = lam_purge_factor;
      uVar11 = lib_absdiff_u8(uVar4,uVar9);
      if ((uVar11 & 0xff) * (ushort)bVar8 < 0x100) {
        bVar5 = lam_purge_factor_raw;
        bVar8 = lam_purge_factor;
        bVar2 = lam_purge_factor;
        if (bVar5 == bVar2 || bVar5 < bVar8) {
          uVar9 = lam_purge_factor;
          uVar9 = lib_sub_u8_floor0(uVar9,1);
          lam_purge_factor = uVar9;
        }
        else {
          uVar9 = lam_purge_factor;
          uVar9 = lib_add_u8_sat(uVar9,1);
          lam_purge_factor = uVar9;
        }
      }
      else {
        uVar9 = lam_purge_factor;
        uVar4 = lam_purge_factor_raw;
        uVar9 = lib_lerp_u16(uVar9,uVar4,(ushort)bVar8 << 8);
        lam_purge_factor = uVar9;
      }
    }
  }
  else {
    uVar11 = DAT_00fd1c;
    if ((uVar11 & 8) == 0) {
      uVar6 = lam_purge_flow;
      uVar10 = lam_purge_flow_req;
      uVar11 = lib_muldiv_u16_sat(lam_purge_flow_scale,uVar6,uVar10);
      if (0xff < uVar11) {
        uVar11 = 0xff;
      }
      lam_purge_flow_scaled = (char)uVar11;
      sVar7 = lam_purge_conc;
      uVar10 = lib_muldiv_u16_sat(-1 - sVar7,uVar11 & 0xff,(ushort)lam_purge_conc_scale << 8);
      uVar9 = lib_sub_u16_floor0(0xff,uVar10);
      lam_purge_factor_raw = uVar9;
      lam_purge_factor = uVar9;
    }
  }
  lam_purge_pair_split_calc();
  return;
}



//////// out_pwm0_set_freq_duty @ 126dd4  size 408
// callers: 1263aa 126a9e

/* [med/b20] set CAPCOM PWM channel 0 (PT0/PW0) frequency+duty, purge valve */

short out_pwm0_set_freq_duty(ushort param_1,ushort param_2)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  
  pwm0_freq_lo = param_1 & 0xff;
  pwm0_freq_hi = 0;
  uVar1 = DAT_00fd88;
  if (((uVar1 & 0x20) != 0) && (cVar2 = pwm0_settle_cnt, cVar2 == '\0')) {
    pwm0_settle_cnt = 4;
  }
  uVar1 = DAT_00fd88;
  if (((uVar1 & 0x20) == 0) && (cVar2 = pwm0_settle_cnt, cVar2 == '\0')) {
    uVar1 = pwm0_freq_lo;
    sVar6 = pwm0_freq_hi;
    uVar4 = pwm0_freq_prev_lo;
    sVar5 = pwm0_freq_prev_hi;
    if (sVar6 - sVar5 == (ushort)(uVar1 < uVar4) && uVar1 == uVar4) {
      uVar1 = pwm0_period;
      sVar6 = (short)((uint)uVar1 * (uint)param_2 >> 0x10);
      pwm0_width_delta = sVar6;
      uVar1 = PWMCON0;
      if ((uVar1 & 0x100) == 0) {
        sVar5 = pwm0_period;
        PW0 = sVar5 - sVar6;
      }
    }
    else {
      uVar1 = pwm0_freq_lo;
      uVar4 = pwm0_freq_hi;
      if ((uVar4 - 0xf4 != (ushort)(uVar1 < 0x2400) || uVar1 != 0x2400) &&
          (0xf3 < uVar4 && (uVar4 != 0xf4 || uVar1 >= 0x2400))) {
        pwm0_freq_lo = 0x2400;
        pwm0_freq_hi = 0xf4;
      }
      uVar1 = pwm0_freq_lo;
      sVar6 = pwm0_freq_hi;
      if (sVar6 == 0 && uVar1 < 4) {
        pwm0_freq_lo = 4;
        pwm0_freq_hi = 0;
      }
      uVar1 = pwm0_freq_lo;
      uVar1 = (short)(250000 / (uint)uVar1) - 1;
      pwm0_period = uVar1;
      pwm0_width_delta = (short)((uint)uVar1 * (uint)param_2 >> 0x10);
      __atomic(1);
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 & 0xeeff | 0x100;
      uVar3 = pwm0_freq_lo;
      sVar6 = pwm0_freq_hi;
      pwm0_freq_prev_lo = uVar3;
      pwm0_freq_prev_hi = sVar6;
    }
  }
  else {
    uVar1 = pwm0_freq_lo;
    sVar6 = pwm0_freq_hi;
    uVar4 = pwm0_freq_prev_lo;
    sVar5 = pwm0_freq_prev_hi;
    if (sVar6 - sVar5 == (ushort)(uVar1 < uVar4) && uVar1 == uVar4) {
      uVar1 = pwm0_period;
      sVar6 = (short)((uint)uVar1 * (uint)lam_purge_pwm_default_duty >> 0x10);
      pwm0_width_delta = sVar6;
      uVar1 = PWMCON0;
      if ((uVar1 & 0x100) == 0) {
        sVar5 = pwm0_period;
        PW0 = sVar5 - sVar6;
      }
    }
    else {
      uVar1 = pwm0_freq_lo;
      uVar4 = pwm0_freq_hi;
      if ((uVar4 - 0xf4 != (ushort)(uVar1 < 0x2400) || uVar1 != 0x2400) &&
          (0xf3 < uVar4 && (uVar4 != 0xf4 || uVar1 >= 0x2400))) {
        pwm0_freq_lo = 0x2400;
        pwm0_freq_hi = 0xf4;
      }
      uVar1 = pwm0_freq_lo;
      sVar6 = pwm0_freq_hi;
      if (sVar6 == 0 && uVar1 < 4) {
        pwm0_freq_lo = 4;
        pwm0_freq_hi = 0;
      }
      uVar1 = pwm0_freq_lo;
      uVar1 = (short)(250000 / (uint)uVar1) - 1;
      pwm0_period = uVar1;
      pwm0_width_delta = (short)((uint)uVar1 * (uint)lam_purge_pwm_default_duty >> 0x10);
      __atomic(1);
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 & 0xeeff | 0x100;
      uVar3 = pwm0_freq_lo;
      sVar6 = pwm0_freq_hi;
      pwm0_freq_prev_lo = uVar3;
      pwm0_freq_prev_hi = sVar6;
    }
  }
  cVar2 = pwm0_settle_cnt;
  if (cVar2 != '\0') {
    pwm0_settle_cnt = cVar2 + -1;
  }
  return sVar6;
}



//////// ign_base_advance_init @ 126f6c  size 10
// callers: 12c90c

/* [med/b20] E0BF = 0x3F (about TDC) */

void ign_base_advance_init(void)

{
  ign_base_adv = 0x3f;
  return;
}



//////// ign_base_advance_calc @ 126f76  size 388
// callers: 1388cc

/* [high/b20] base spark map select + after-start/coolant blend -> E0BF; fuel VE map -> E0BE */

void ign_base_advance_calc(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  short sVar8;
  char local_a;
  
  lib_axis_save_x();
  uVar3 = sens_map;
  lib_axis_search_u8_y(0x5adb,uVar3);
  uVar6 = DAT_00fd50;
  if ((uVar6 & 0x200) == 0) {
    uVar3 = lib_interp2d_u8(0x86f);
    fuel_ve = uVar3;
  }
  else {
    uVar3 = lib_interp2d_u8(0x923);
    fuel_ve = uVar3;
  }
  uVar3 = crank_rpm_axis;
  uVar4 = crank_rpm_axis;
  uVar3 = lib_add_u8_sat(uVar3,uVar4);
  ign_rpm_zoom_axis = uVar3;
  cVar5 = sens_map;
  if (cVar5 == '\0') {
    uVar4 = 0;
  }
  else {
    uVar4 = sens_map;
    bVar1 = load_baro_inv;
    uVar4 = lib_div_u16_q8(uVar4,0xff - (ushort)bVar1);
  }
  ign_load_norm_axis = uVar4;
  uVar6 = DAT_00fd50;
  if ((uVar6 & 1) == 0) {
    uVar6 = DAT_00fd50;
    if ((uVar6 & 0x100) == 0) {
      uVar6 = out_dash_src_flag;
      if ((uVar6 & 0x40) == 0) {
        uVar6 = lib_interp2d_u8(0x39c);
        uVar6 = uVar6 & 0xff;
      }
      else {
        uVar6 = lib_interp2d_u8(0x504);
        uVar6 = uVar6 & 0xff;
      }
    }
    else {
      uVar6 = out_dash_src_flag;
      if ((uVar6 & 0x40) == 0) {
        uVar6 = lib_interp2d_u8(0x450);
        uVar6 = uVar6 & 0xff;
      }
      else {
        uVar6 = lib_interp2d_u8(0x5b8);
        uVar6 = uVar6 & 0xff;
      }
    }
  }
  else {
    uVar6 = lib_interp2d_u8(0x7bb);
    uVar6 = uVar6 & 0xff;
  }
  uVar7 = eng_throttle_flags;
  if ((((uVar7 & 0x40) != 0) && (uVar7 = DAT_00fd2e, (uVar7 & 0x800) != 0)) &&
     (uVar7 = DAT_00fd50, (uVar7 & 1) == 0)) {
    uVar7 = lib_interp1d_u8(0x66c);
    uVar6 = uVar6 + (uVar7 & 0xff);
  }
  bVar1 = sens_coolant_at_start;
  if (ign_afterstart_ect_thr < bVar1) {
    cVar5 = lib_interp2d_u8_equidistant(0x680,0x5ac7,uVar3,uVar4);
  }
  else {
    cVar5 = lib_interp2d_u8_equidistant(0x6d1,0x5ac7,uVar3,uVar4);
  }
  uVar7 = DAT_00fd50;
  if ((uVar7 & 1) == 0) {
    uVar3 = sens_coolant;
    uVar4 = sens_map;
    local_a = lib_interp2d_u8_equidistant(0x722,0x5acb,uVar3,uVar4);
    local_a = local_a + -0x80;
  }
  else {
    local_a = '\0';
  }
  bVar1 = ign_afterstart_weight;
  bVar2 = ign_afterstart_weight;
  sVar8 = uVar6 + (short)((ushort)bVar2 * (short)(char)(cVar5 + -0x80) +
                         (0xff - (ushort)bVar1) * (short)local_a) / 0xff;
  if (sVar8 < 0x100) {
    if (sVar8 < 0) {
      sVar8 = 0;
    }
  }
  else {
    sVar8 = 0xff;
  }
  ign_base_adv = (char)sVar8;
  return;
}



//////// ign_rpm_axis_search @ 1270fa  size 18
// callers: 138802

/* [med/b20] search ignition RPM axis cal 0x2550 with RPMx8 E43E, save/restore axis ctx */

void ign_rpm_axis_search(void)

{
  undefined2 uVar1;
  
  uVar1 = crank_rpm_x8;
  lib_axis_search_u16_x(0x2550,uVar1);
  lib_axis_restore_x();
  return;
}



//////// os_init_stub_nop @ 12710c  size 2
// callers: 12c90c

/* [high/b20] empty init-list1 stub */

void os_init_stub_nop(void)

{
  return;
}



//////// crank_accel_a_reset_hook1 @ 12710e  size 18
// callers: 12c7c0

/* [med/b20] init-list1 hook: reset channel-A accel state + clear E334/E336/E338 */

void crank_accel_a_reset_hook1(void)

{
  crank_accel_a_state_reset();
  crank_accel_a_scaled1 = 0;
  crank_accel_a_scaled2 = 0;
  crank_accel_a_pairdiff = 0;
  return;
}



//////// crank_accel_a_reset_hook2 @ 127120  size 18
// callers: 12c9d6

/* [med/b20] init-list2 hook: reset channel-A accel state + clear E334/E336/E338 */

void crank_accel_a_reset_hook2(void)

{
  crank_accel_a_state_reset();
  crank_accel_a_scaled1 = 0;
  crank_accel_a_scaled2 = 0;
  crank_accel_a_pairdiff = 0;
  return;
}



//////// crank_accel_a_calc_e32c @ 127132  size 708
// callers: 13870c

/* [low/b20] channel-A crank accel at teeth 20/50/80/110 from seg30 hist, minus adaptive E7C4/E7C6
   -> E32C */

void crank_accel_a_calc_e32c(void)

{
  bool bVar1;
  int iVar2;
  char cVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined2 uVar8;
  ushort uVar9;
  ushort local_e;
  short local_c;
  ushort local_a;
  
  uVar9 = DAT_00fd68;
  if ((((uVar9 & 0x40) != 0) && (uVar9 = crank_rpm, crank_accel_a_rpm_min < uVar9)) &&
     (uVar9 < crank_accel_a_rpm_max)) {
    uVar9 = DAT_00fd1c;
    DAT_00fd1c = uVar9 & 0xffdf;
    uVar9 = DAT_00fd68;
    if (((uVar9 & 0x20) != 0) || (uVar9 = DAT_00fd68, (uVar9 & 0x10) != 0)) {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x20;
    }
    uVar9 = crank_seg30_hist;
    uVar5 = DAT_00f9b8;
    uVar7 = DAT_00f9c0;
    uVar6 = DAT_00f9ba;
    iVar2 = (uint)uVar7 * 3 +
            CONCAT22(((ushort)CARRY2(uVar9,uVar9) - (ushort)CARRY2(uVar5,uVar5)) -
                     (ushort)(uVar9 * 2 < uVar5 * 2),uVar9 * 2 + uVar5 * -2) + (uint)uVar6 * -3;
    iVar2 = (iVar2 >> 1) + (uint)((ushort)iVar2 & 1);
    if (iVar2 < 0) {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x200;
      iVar2 = CONCAT22(-((short)((uint)iVar2 >> 0x10) + (ushort)((short)iVar2 != 0)),-(short)iVar2);
    }
    else {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 & 0xfdff;
    }
    local_c = (short)((uint)iVar2 >> 0x10);
    local_e = (ushort)iVar2;
    if (local_c != 0) {
      local_e = 0xffff;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x20;
    }
    uVar9 = crank_rpm_x8;
    iVar2 = ((uint)uVar9 * (uint)local_e >> 0xc) +
            (uint)((ushort)((uint)uVar9 * (uint)local_e >> 0xb) & 1);
    uVar9 = (ushort)iVar2;
    if ((short)((uint)iVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar5 = DAT_00fd1c;
      DAT_00fd1c = uVar5 | 0x20;
    }
    cVar3 = ign_cyl_idx;
    if ((cVar3 == '\0') || (cVar3 == '\x02')) {
      local_a = crank_accel_adapt_b;
    }
    else {
      local_a = crank_accel_adapt_a;
    }
    bVar1 = (short)local_a < 0;
    if (bVar1) {
      local_a = -local_a;
    }
    uVar8 = DAT_00fd1c;
    if ((bool)(((byte)((ushort)uVar8 >> 8) & 2) >> 1 ^ bVar1)) {
      if (uVar9 < local_a) {
        uVar8 = lib_sub_u16_floor0(local_a,uVar9,iVar2);
        crank_accel_a_t20 = uVar8;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfdff | (ushort)bVar1 << 9;
      }
      else {
        uVar8 = lib_sub_u16_floor0(uVar9,local_a,iVar2);
        crank_accel_a_t20 = uVar8;
      }
    }
    else {
      uVar5 = PSW;
      if ((uVar5 & 2) == 0) {
        crank_accel_a_t20 = uVar9 + local_a;
      }
      else {
        crank_accel_a_t20 = 0xffff;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 0x20;
      }
    }
    uVar9 = crank_accel_a_t20;
    uVar5 = crank_rpm_x8;
    iVar2 = ((uint)uVar9 * (uint)uVar5 >> 0xe) +
            (uint)((ushort)((uint)uVar9 * (uint)uVar5 >> 0xd) & 1);
    uVar9 = (ushort)iVar2;
    if ((short)((uint)iVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar5 = DAT_00fd1c;
      DAT_00fd1c = uVar5 | 0x20;
    }
    uVar5 = crank_rpm_x8;
    iVar2 = ((uint)uVar5 * (uint)uVar9 >> 0xe) +
            (uint)((ushort)((uint)uVar5 * (uint)uVar9 >> 0xd) & 1);
    uVar9 = (ushort)iVar2;
    if ((short)((uint)iVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar5 = DAT_00fd1c;
      DAT_00fd1c = uVar5 | 0x20;
    }
    uVar9 = (short)((uint)crank_accel_a_gain * (uint)uVar9 >> 0x10) -
            ((short)((uint)crank_accel_a_gain * (uint)uVar9) >> 0xf);
    uVar5 = DAT_00fd1c;
    if ((uVar5 & 0x200) == 0) {
      if (uVar9 < 0x8000) {
        crank_accel_a_tmp1 = uVar9;
      }
      else {
        crank_accel_a_tmp1 = 0x7fff;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 0x20;
      }
    }
    else if (uVar9 < 0x8001) {
      crank_accel_a_tmp1 = -uVar9;
    }
    else {
      crank_accel_a_tmp1 = 0x8000;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x20;
    }
    uVar9 = DAT_00fd1c;
    DAT_00fd1c = uVar9 | 0x100;
    uVar9 = crank_rpm;
    if (uVar9 < crank_accel_a_rpm_sub) {
      uVar8 = crank_accel_a;
      uVar4 = crank_accel_a_tmp1;
      uVar8 = lib_sub_s16_sat(uVar8,uVar4);
      crank_accel_a_tmp2 = uVar8;
    }
    else {
      crank_accel_a_tmp2 = 0;
      uVar8 = crank_accel_a_tmp1;
      crank_accel_a = uVar8;
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x80;
      uVar8 = DAT_00fd1c;
      uVar9 = DAT_00fd1c;
      uVar5 = DAT_00fd1c;
      DAT_00fd1c = uVar5 & 0xffbf | ((uVar9 & 0x20) >> 5) << 6;
    }
  }
  return;
}



//////// crank_accel_a_calc_e32a @ 1273f6  size 734
// callers: 13866a

/* [low/b20] channel-A crank accel at teeth 15/45/75/105 -> E32E, filtered signed accel E32A (gain
   cal 0x26FC) */

void crank_accel_a_calc_e32a(void)

{
  bool bVar1;
  int iVar2;
  char cVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  ushort uVar9;
  ushort local_e;
  short local_c;
  ushort local_a;
  
  uVar9 = DAT_00fd68;
  if ((((uVar9 & 0x40) == 0) || (uVar9 = crank_rpm, uVar9 <= crank_accel_a_rpm_min)) ||
     (crank_accel_a_rpm_max <= uVar9)) {
    uVar9 = DAT_00fd1c;
    if ((uVar9 & 0x80) != 0) {
      crank_accel_a_state_reset();
    }
  }
  else {
    uVar4 = DAT_00fd1c;
    DAT_00fd1c = uVar4 & 0xff7f;
    uVar4 = DAT_00fd1c;
    DAT_00fd1c = uVar4 & 0xfeff;
    if ((uVar9 < crank_accel_a_rpm_sub) && (sVar7 = DAT_00f9be, sVar7 != 0)) {
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 & 0xffbf;
      uVar9 = DAT_00fd68;
      if (((uVar9 & 0x10) != 0) || (uVar9 = DAT_00fd68, (uVar9 & 0x20) != 0)) {
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 0x40;
      }
      uVar4 = DAT_00f9bc;
      uVar6 = DAT_00f9be;
      uVar9 = DAT_00f9ba;
      iVar2 = (uint)uVar4 * 3 + (uint)uVar6 * -3 + (uint)uVar9 * -3;
      uVar9 = (ushort)iVar2;
      uVar6 = DAT_00f9b8;
      uVar4 = crank_seg30_hist;
      iVar2 = (uint)uVar4 * 5 +
              CONCAT22(((short)((uint)iVar2 >> 0x10) - (ushort)CARRY2(uVar6,uVar6)) -
                       (ushort)(uVar9 < uVar6 * 2),uVar9 + uVar6 * -2);
      iVar2 = (iVar2 >> 1) + (uint)((ushort)iVar2 & 1);
      if (iVar2 < 0) {
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 0x400;
        iVar2 = CONCAT22(-((short)((uint)iVar2 >> 0x10) + (ushort)((short)iVar2 != 0)),-(short)iVar2
                        );
      }
      else {
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 & 0xfbff;
      }
      local_c = (short)((uint)iVar2 >> 0x10);
      local_e = (ushort)iVar2;
      if (local_c != 0) {
        local_e = 0xffff;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 0x40;
      }
      uVar9 = crank_rpm_x8;
      iVar2 = ((uint)uVar9 * (uint)local_e >> 0xc) +
              (uint)((ushort)((uint)uVar9 * (uint)local_e >> 0xb) & 1);
      uVar9 = (ushort)iVar2;
      if ((short)((uint)iVar2 >> 0x10) != 0) {
        uVar9 = 0xffff;
        uVar4 = DAT_00fd1c;
        DAT_00fd1c = uVar4 | 0x40;
      }
      cVar3 = ign_cyl_idx;
      if ((cVar3 == '\0') || (cVar3 == '\x02')) {
        uVar8 = crank_accel_adapt_b;
        uVar5 = crank_accel_adapt_c;
        local_a = lib_add_s16_sat(uVar8,uVar5);
      }
      else {
        uVar8 = crank_accel_adapt_a;
        uVar5 = crank_accel_adapt_c;
        local_a = lib_sub_s16_sat(uVar8,uVar5,iVar2);
      }
      bVar1 = (short)local_a < 0;
      if (bVar1) {
        local_a = -local_a;
      }
      uVar8 = DAT_00fd1c;
      if ((bool)(((byte)((ushort)uVar8 >> 8) & 4) >> 2 ^ bVar1)) {
        if (uVar9 < local_a) {
          uVar8 = lib_sub_u16_floor0(local_a,uVar9);
          crank_accel_a_t15 = uVar8;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 & 0xfbff | (ushort)bVar1 << 10;
        }
        else {
          uVar8 = lib_sub_u16_floor0(uVar9,local_a);
          crank_accel_a_t15 = uVar8;
        }
      }
      else {
        uVar4 = PSW;
        if ((uVar4 & 2) == 0) {
          crank_accel_a_t15 = uVar9 + local_a;
        }
        else {
          crank_accel_a_t15 = 0xffff;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 | 0x40;
        }
      }
      uVar9 = crank_accel_a_t15;
      uVar4 = crank_rpm_x8;
      iVar2 = ((uint)uVar9 * (uint)uVar4 >> 0xe) +
              (uint)((ushort)((uint)uVar9 * (uint)uVar4 >> 0xd) & 1);
      uVar9 = (ushort)iVar2;
      if ((short)((uint)iVar2 >> 0x10) != 0) {
        uVar9 = 0xffff;
        uVar4 = DAT_00fd1c;
        DAT_00fd1c = uVar4 | 0x40;
      }
      uVar4 = crank_rpm_x8;
      iVar2 = ((uint)uVar4 * (uint)uVar9 >> 0xe) +
              (uint)((ushort)((uint)uVar4 * (uint)uVar9 >> 0xd) & 1);
      uVar9 = (ushort)iVar2;
      if ((short)((uint)iVar2 >> 0x10) != 0) {
        uVar9 = 0xffff;
        uVar4 = DAT_00fd1c;
        DAT_00fd1c = uVar4 | 0x40;
      }
      uVar9 = (short)((uint)crank_accel_a_gain * (uint)uVar9 >> 0x10) -
              ((short)((uint)crank_accel_a_gain * (uint)uVar9) >> 0xf);
      uVar4 = DAT_00fd1c;
      if ((uVar4 & 0x400) == 0) {
        if (uVar9 < 0x8000) {
          crank_accel_a = uVar9;
        }
        else {
          crank_accel_a = 0x7fff;
          uVar9 = DAT_00fd1c;
          DAT_00fd1c = uVar9 | 0x40;
        }
      }
      else if (uVar9 < 0x8001) {
        crank_accel_a = -uVar9;
      }
      else {
        crank_accel_a = 0x8000;
        uVar9 = DAT_00fd1c;
        DAT_00fd1c = uVar9 | 0x40;
      }
      uVar9 = DAT_00fd1c;
      DAT_00fd1c = uVar9 | 0x80;
    }
  }
  return;
}



//////// crank_accel_adapt_ab_nvm_init @ 1276d4  size 418
// callers: 1381b0

/* WARNING: Removing unreachable block (ram,0x127780) */
/* WARNING: Removing unreachable block (ram,0x12778a) */
/* WARNING: Removing unreachable block (ram,0x127796) */
/* WARNING: Removing unreachable block (ram,0x12779a) */
/* WARNING: Removing unreachable block (ram,0x127792) */
/* WARNING: Removing unreachable block (ram,0x127756) */
/* WARNING: Removing unreachable block (ram,0x127760) */
/* WARNING: Removing unreachable block (ram,0x12776c) */
/* WARNING: Removing unreachable block (ram,0x127770) */
/* WARNING: Removing unreachable block (ram,0x127768) */
/* WARNING: Removing unreachable block (ram,0x12772e) */
/* WARNING: Removing unreachable block (ram,0x127738) */
/* WARNING: Removing unreachable block (ram,0x127748) */
/* WARNING: Removing unreachable block (ram,0x12774c) */
/* WARNING: Removing unreachable block (ram,0x127744) */
/* WARNING: Removing unreachable block (ram,0x127706) */
/* WARNING: Removing unreachable block (ram,0x127710) */
/* WARNING: Removing unreachable block (ram,0x127720) */
/* WARNING: Removing unreachable block (ram,0x127724) */
/* WARNING: Removing unreachable block (ram,0x12771c) */
/* WARNING: Removing unreachable block (ram,0x127712) */
/* WARNING: Removing unreachable block (ram,0x12773a) */
/* WARNING: Removing unreachable block (ram,0x127762) */
/* WARNING: Removing unreachable block (ram,0x12778c) */
/* [med/b20] NVM default/restore of accel adaptives E7C4/E7C6 and learn flag E7F1 (mode param) */

void crank_accel_adapt_ab_nvm_init(short param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  uVar3 = crank_accel_adapt_a;
  uVar2 = crank_accel_adapt_b;
  nvm_reset_req_word = crank_accel_adapt_block_default_sel;
  if (param_1 == 0) {
    crank_accel_adapt_a_cnt = 0;
    crank_accel_adapt_b_cnt = 0;
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xffdf;
    crank_accel_adapt_a_hold = 0;
    crank_accel_adapt_b_hold = 0;
    nv_write_u16_cs(0xe7c4,crank_accel_adapt_ab_default);
    nv_write_u16_cs(0xe7c6,crank_accel_adapt_ab_default);
    nv_write_u8_cs(0xe7f1,0);
  }
  else if (param_1 == 5) {
    crank_accel_adapt_a_cnt = 0;
    crank_accel_adapt_b_cnt = 0;
    uVar1 = ff_capture_flags;
    ff_capture_flags = uVar1 & 0xffdf;
    crank_accel_adapt_a_hold = 0;
    crank_accel_adapt_b_hold = 0;
  }
  else {
    if (param_1 == 0) {
      crank_accel_adapt_a_hold = 0;
    }
    else if (param_1 == 1) {
      crank_accel_adapt_a_hold = crank_accel_adapt_a_hold_val;
    }
    else {
      uVar1 = nvm_reset_req_word;
      if (((uVar1 & 0x10) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x10) == 0)) {
        crank_accel_adapt_a_hold = crank_accel_adapt_a_hold_val;
      }
    }
    if (param_1 == 0) {
      crank_accel_adapt_b_hold = 0;
    }
    else if (param_1 == 1) {
      crank_accel_adapt_b_hold = crank_accel_adapt_b_hold_val;
    }
    else {
      uVar1 = nvm_reset_req_word;
      if (((uVar1 & 8) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 8) == 0)) {
        crank_accel_adapt_b_hold = crank_accel_adapt_b_hold_val;
      }
    }
    if (param_1 == 0) {
      uVar3 = crank_accel_adapt_ab_default;
    }
    else if (param_1 == 1) {
      uVar3 = crank_accel_adapt_a_restore;
    }
    else {
      uVar1 = nvm_reset_req_word;
      if (((uVar1 & 0x40) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x40) == 0)) {
        uVar3 = crank_accel_adapt_a_restore;
      }
    }
    nv_write_u16_cs(0xe7c4,uVar3);
    if (param_1 == 0) {
      uVar2 = crank_accel_adapt_ab_default;
    }
    else if (param_1 == 1) {
      uVar2 = crank_accel_adapt_b_restore;
    }
    else {
      uVar1 = nvm_reset_req_word;
      if (((uVar1 & 0x20) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x20) == 0)) {
        uVar2 = crank_accel_adapt_b_restore;
      }
    }
    nv_write_u16_cs(0xe7c6,uVar2);
  }
  return;
}



//////// crank_accel_a_calc_e334 @ 127876  size 766
// callers: 13870c

/* [low/b20] channel-A accel scaled by crank_t180^2*(MAP+28)*cal 0x1D8 -> E334/E336 (gain 0 here:
   dormant) */

ushort crank_accel_a_calc_e334(void)

{
  short sVar1;
  int iVar2;
  char cVar3;
  byte bVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined1 local_1c;
  ushort local_16;
  ushort local_12;
  
  bVar4 = trans_gear_index;
  uVar6 = (ushort)(DAT_1089d7 >> (ushort)bVar4 & 1);
  uVar7 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar5 = PSW;
  uVar7 = fuel_film_flags;
  if ((((((uVar7 & 8) == 0) || (uVar7 = DAT_00fd1c, (uVar7 & 0x20) != 0)) ||
       (uVar6 = crank_rpm, uVar6 <= crank_accel_b_rpm_min)) ||
      ((crank_accel_b_rpm_max <= uVar6 || ((uVar5 & 0x40) == 0)))) ||
     (((uVar7 = DAT_00fd24, (uVar7 & 0x80) == 0 || (uVar7 = DAT_00fd24, (uVar7 & 0x40) != 0)) &&
      (uVar6 = CONCAT11((char)(uVar6 >> 8),ign_altmode_enable) & 0xff08,
      (ign_altmode_enable & 8) != 0)))) {
    crank_accel_a_scaled1 = 0;
    crank_accel_a_scaled2 = 0;
  }
  else {
    uVar9 = crank_t180;
    uVar8 = crank_t180;
    uVar6 = lib_mul_u16_q12_sat(uVar9,uVar8);
    bVar4 = sens_map;
    local_16 = bVar4 + 0x1c;
    if (0xff < local_16) {
      local_16 = 0xff;
    }
    uVar7 = (ushort)((uint)DAT_1089d8 * ((uint)local_16 * (uint)uVar6 >> 8 & 0xffff) >> 8);
    uVar6 = DAT_00fd1c;
    if ((uVar6 & 0x200) == 0) {
      uVar9 = crank_accel_a_t20;
      uVar6 = lib_sub_u16_to_s16_sat(uVar7,uVar9);
    }
    else {
      uVar5 = crank_accel_a_t20;
      uVar6 = uVar7 + uVar5;
      if ((CARRY2(uVar7,uVar5) != uVar6 < 0x7fff || uVar6 != 0x7fff) &&
          (CARRY2(uVar7,uVar5) || uVar6 >= 0x7fff)) {
        uVar6 = 0x7fff;
      }
    }
    cVar3 = ign_cyl_idx;
    if ((cVar3 == '\0') || (cVar3 == '\x02')) {
      crank_accel_a_scaled2 = uVar6;
      uVar9 = crank_accel_adapt_b_hold;
      local_12 = crank_accel_adapt_b_cnt;
      sVar1 = crank_accel_adapt_b_cnt;
      if (sVar1 != -1) {
        crank_accel_adapt_b_cnt = sVar1 + 1;
      }
    }
    else {
      crank_accel_a_scaled1 = uVar6;
      uVar9 = crank_accel_adapt_a_hold;
      local_12 = crank_accel_adapt_a_cnt;
      sVar1 = crank_accel_adapt_a_cnt;
      if (sVar1 != -1) {
        crank_accel_adapt_a_cnt = sVar1 + 1;
      }
    }
    uVar7 = ff_capture_flags;
    if ((uVar7 & 0x20) == 0) {
      if (local_12 < DAT_10a70e) {
        if ((short)uVar6 < 0) {
          uVar7 = -uVar6;
        }
        else {
          uVar7 = uVar6;
        }
        iVar2 = (uint)uVar7 * 8;
        uVar8 = lib_div_u32_u16_sat((short)iVar2,(short)((uint)iVar2 >> 0x10),DAT_10a70e,iVar2);
        if ((short)uVar6 < 1) {
          uVar9 = lib_sub_offset16_sat(uVar9,uVar8);
        }
        else {
          uVar9 = lib_add_s16_sat_pos(uVar8,uVar9);
        }
      }
      cVar3 = ign_cyl_idx;
      if ((cVar3 == '\0') || (cVar3 == '\x02')) {
        crank_accel_adapt_b_hold = uVar9;
      }
      else {
        crank_accel_adapt_a_hold = uVar9;
      }
      uVar6 = crank_accel_adapt_a_cnt;
      if ((DAT_10a70e <= uVar6) && (uVar7 = crank_accel_adapt_b_cnt, DAT_10a70e <= uVar7)) {
        uVar6 = ff_capture_flags;
        ff_capture_flags = uVar6 | 0x20;
        uVar8 = lib_shl3_s16_sat(crank_accel_adapt_ab_default);
        uVar9 = crank_accel_adapt_a_hold;
        uVar9 = lib_add_s16_sat(uVar9,uVar8);
        crank_accel_adapt_a_hold = uVar9;
        uVar9 = crank_accel_adapt_b_hold;
        uVar9 = lib_add_s16_sat(uVar9,uVar8);
        crank_accel_adapt_b_hold = uVar9;
        uVar6 = crank_accel_adapt_a_hold;
        sVar1 = crank_accel_adapt_a_hold;
        sVar1 = ((short)(uVar6 & 4) >> 2) + (sVar1 >> 3);
        nv_write_u16_cs(0xe7c4,sVar1,sVar1);
        uVar6 = crank_accel_adapt_b_hold;
        sVar1 = crank_accel_adapt_b_hold;
        sVar1 = ((short)(uVar6 & 4) >> 2) + (sVar1 >> 3);
        nv_write_u16_cs(0xe7c6,sVar1,sVar1);
        sVar1 = crank_accel_adapt_a;
        if ((sVar1 < DAT_10a708) &&
           (((DAT_10a706 < sVar1 && (sVar1 = crank_accel_adapt_b, sVar1 < DAT_10a708)) &&
            (DAT_10a706 < sVar1)))) {
          local_1c = 1;
        }
        else {
          local_1c = 0;
        }
        uVar6 = nv_write_u8_cs(0xe7f1,local_1c);
      }
    }
    else {
      uVar8 = lib_mul_s16_u16_hi(uVar6,(ushort)DAT_1089d9 << 8);
      uVar6 = lib_add_s16_sat(uVar8,uVar9,uVar8);
      sVar1 = ((short)(uVar6 & 4) >> 2) + ((short)uVar6 >> 3);
      cVar3 = ign_cyl_idx;
      if ((cVar3 == '\0') || (cVar3 == '\x02')) {
        crank_accel_adapt_b_hold = uVar6;
        nv_write_u16_cs(0xe7c6,sVar1);
      }
      else {
        crank_accel_adapt_a_hold = uVar6;
        nv_write_u16_cs(0xe7c4,sVar1);
      }
      sVar1 = crank_accel_adapt_a;
      if (((sVar1 < DAT_10a708) && (DAT_10a706 < sVar1)) &&
         ((sVar1 = crank_accel_adapt_b, sVar1 < DAT_10a708 && (DAT_10a706 < sVar1)))) {
        local_1c = 1;
      }
      else {
        local_1c = 0;
      }
      uVar6 = nv_write_u8_cs(0xe7f1,local_1c);
    }
  }
  return uVar6;
}



//////// crank_accel_adapt_c_nvm_init @ 127b74  size 220
// callers: 1381b0

/* WARNING: Removing unreachable block (ram,0x127bbe) */
/* WARNING: Removing unreachable block (ram,0x127bc6) */
/* WARNING: Removing unreachable block (ram,0x127bd2) */
/* WARNING: Removing unreachable block (ram,0x127bd6) */
/* WARNING: Removing unreachable block (ram,0x127bce) */
/* WARNING: Removing unreachable block (ram,0x127b96) */
/* WARNING: Removing unreachable block (ram,0x127ba0) */
/* WARNING: Removing unreachable block (ram,0x127bb0) */
/* WARNING: Removing unreachable block (ram,0x127bb4) */
/* WARNING: Removing unreachable block (ram,0x127bac) */
/* WARNING: Removing unreachable block (ram,0x127ba2) */
/* WARNING: Removing unreachable block (ram,0x127bc8) */
/* [med/b20] NVM default/restore of accel adaptive E7C8 and learn flag E7F2 (mode param) */

void crank_accel_adapt_c_nvm_init(short param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar2 = crank_accel_adapt_c;
  nvm_reset_req_word = crank_accel_adapt_block_default_sel;
  if (param_1 == 0) {
    crank_accel_adapt_c_cnt = 0;
    crank_accel_adapt_c_work = 0;
    nv_write_u16_cs(0xe7c8,0);
    nv_write_u8_cs(0xe7f2,0);
  }
  else if (param_1 == 5) {
    crank_accel_adapt_c_cnt = 0;
    crank_accel_adapt_c_work = 0;
  }
  else {
    if (param_1 == 0) {
      crank_accel_adapt_c_work = 0;
    }
    else if (param_1 == 1) {
      crank_accel_adapt_c_work = crank_accel_adapt_c_hold_val;
    }
    else {
      uVar1 = nvm_reset_req_word;
      if (((uVar1 & 0x80) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x80) == 0)) {
        crank_accel_adapt_c_work = crank_accel_adapt_c_hold_val;
      }
    }
    if (param_1 == 0) {
      uVar2 = 0;
    }
    else if (param_1 == 1) {
      uVar2 = crank_accel_adapt_c_restore;
    }
    else {
      uVar1 = nvm_reset_req_word;
      if (((uVar1 & 0x100) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x100) == 0)) {
        uVar2 = crank_accel_adapt_c_restore;
      }
    }
    nv_write_u16_cs(0xe7c8,uVar2);
  }
  return;
}



//////// crank_accel_adapt_e7c8 @ 127c50  size 512
// callers: 13870c

/* [low/b20] learn adaptive E7C8 from channel-A pair difference E338 (gain cal 0x1DA = 0: dormant)
    */

void crank_accel_adapt_e7c8(void)

{
  int iVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  short sVar6;
  ushort local_16;
  short local_14;
  ushort local_12;
  short local_10;
  
  uVar4 = fuel_film_flags;
  if ((((((uVar4 & 8) == 0) || (uVar4 = DAT_00fd1c, (uVar4 & 0x20) != 0)) ||
       (uVar4 = DAT_00fd1c, (uVar4 & 0x40) != 0)) ||
      ((uVar4 = crank_rpm, uVar4 <= crank_accel_c_rpm_min || (crank_accel_c_rpm_max <= uVar4)))) ||
     ((((uVar4 = DAT_00fd24, (uVar4 & 0x80) == 0 || (uVar4 = DAT_00fd24, (uVar4 & 0x40) != 0)) &&
       ((ign_altmode_enable & 8) != 0)) || (cVar2 = crank_accel_adapt_ab_learned, cVar2 == '\0'))))
  {
    crank_accel_a_pairdiff = 0;
  }
  else {
    uVar4 = DAT_00fd1c;
    if ((uVar4 & 0x400) == 0) {
      local_16 = crank_accel_a_t15;
      local_14 = 0;
    }
    else {
      sVar6 = crank_accel_a_t15;
      local_16 = -sVar6;
      local_14 = -(ushort)(sVar6 != 0);
    }
    uVar4 = DAT_00fd1c;
    if ((uVar4 & 0x200) == 0) {
      local_12 = crank_accel_a_t20;
      local_10 = 0;
    }
    else {
      sVar6 = crank_accel_a_t20;
      local_12 = -sVar6;
      local_10 = -(ushort)(sVar6 != 0);
    }
    cVar2 = ign_cyl_idx;
    if ((cVar2 == '\0') || (cVar2 == '\x02')) {
      uVar4 = local_12 - local_16;
      sVar6 = (local_10 - local_14) - (ushort)(local_12 < local_16);
    }
    else {
      uVar4 = local_16 - local_12;
      sVar6 = (local_14 - local_10) - (ushort)(local_16 < local_12);
    }
    if ((sVar6 < 1) && (sVar6 < 0)) {
      if ((sVar6 < 0) && ((sVar6 < -1 || (uVar4 < 0x8000)))) {
        crank_accel_a_pairdiff = 0x8000;
      }
      else {
        crank_accel_a_pairdiff = uVar4;
      }
    }
    else if ((sVar6 < 0) || ((sVar6 < 1 && (uVar4 < 0x8000)))) {
      crank_accel_a_pairdiff = uVar4;
    }
    else {
      crank_accel_a_pairdiff = 0x7fff;
    }
    sVar6 = crank_accel_adapt_c_cnt;
    if (sVar6 != -1) {
      crank_accel_adapt_c_cnt = sVar6 + 1;
    }
    cVar2 = crank_accel_adapt_c_learned;
    if (cVar2 == '\0') {
      sVar6 = crank_accel_a_pairdiff;
      if (sVar6 < 0) {
        sVar6 = crank_accel_a_pairdiff;
        uVar4 = -sVar6;
      }
      else {
        uVar4 = crank_accel_a_pairdiff;
      }
      iVar1 = (uint)uVar4 * 8;
      uVar5 = lib_div_u32_u16_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),crank_accel_c_count_thr,
                                  iVar1);
      sVar6 = crank_accel_a_pairdiff;
      if (sVar6 < 1) {
        uVar3 = crank_accel_adapt_c_work;
        uVar5 = lib_sub_offset16_sat(uVar3,uVar5);
        crank_accel_adapt_c_work = uVar5;
      }
      else {
        uVar3 = crank_accel_adapt_c_work;
        uVar5 = lib_add_s16_sat_pos(uVar5,uVar3);
        crank_accel_adapt_c_work = uVar5;
      }
      uVar4 = crank_accel_adapt_c_cnt;
      if (crank_accel_c_count_thr <= uVar4) {
        nv_write_u8_cs(0xe7f2,1);
        uVar4 = crank_accel_adapt_c_work;
        sVar6 = crank_accel_adapt_c_work;
        nv_write_u16_cs(0xe7c8,((short)(uVar4 & 4) >> 2) + (sVar6 >> 3));
      }
    }
    else {
      uVar5 = crank_accel_a_pairdiff;
      uVar3 = lib_mul_s16_u16_hi(uVar5,(ushort)DAT_1089da << 8);
      uVar5 = crank_accel_adapt_c_work;
      uVar4 = lib_add_s16_sat(uVar3,uVar5,uVar3);
      crank_accel_adapt_c_work = uVar4;
      nv_write_u16_cs(0xe7c8,((short)(uVar4 & 4) >> 2) + ((short)uVar4 >> 3));
    }
  }
  return;
}



//////// crank_accel_a_state_reset @ 127e50  size 30
// callers: 127120 1273f6 12710e

/* [med/b20] clear E32A/E32C/E32E/E330/E332 and FD1C.5/.6 (set .5/.6 invalid) */

void crank_accel_a_state_reset(void)

{
  ushort uVar1;
  
  crank_accel_a = 0;
  crank_accel_a_t20 = 0;
  crank_accel_a_t15 = 0;
  crank_accel_a_tmp1 = 0;
  crank_accel_a_tmp2 = 0;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 & 0xff7f;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 & 0xfeff;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 | 0x20;
  uVar1 = DAT_00fd1c;
  DAT_00fd1c = uVar1 | 0x40;
  return;
}



//////// os_init_stub_nop2 @ 127e6e  size 2
// callers: 12c90c

/* [high/b20] empty init-list1 stub */

void os_init_stub_nop2(void)

{
  return;
}



//////// crank_accel_b_reset_hook1 @ 127e70  size 6
// callers: 12c7c0

/* [med/b20] init-list1 hook: reset channel-B accel state (calls 128608) */

void crank_accel_b_reset_hook1(void)

{
  crank_accel_b_state_reset();
  return;
}



//////// crank_accel_b_reset_hook2 @ 127e76  size 6
// callers: 12c9d6

/* [med/b20] init-list2 hook: reset channel-B accel state (calls 128608) */

void crank_accel_b_reset_hook2(void)

{
  crank_accel_b_state_reset();
  return;
}



//////// crank_accel_adapt_de_nvm_init @ 127e7c  size 638
// callers: 1381b0

/* WARNING: Removing unreachable block (ram,0x127f92) */
/* WARNING: Removing unreachable block (ram,0x127f9c) */
/* WARNING: Removing unreachable block (ram,0x127fa8) */
/* WARNING: Removing unreachable block (ram,0x127fac) */
/* WARNING: Removing unreachable block (ram,0x127fa4) */
/* WARNING: Removing unreachable block (ram,0x127f68) */
/* WARNING: Removing unreachable block (ram,0x127f72) */
/* WARNING: Removing unreachable block (ram,0x127f7e) */
/* WARNING: Removing unreachable block (ram,0x127f82) */
/* WARNING: Removing unreachable block (ram,0x127f7a) */
/* WARNING: Removing unreachable block (ram,0x127ede) */
/* WARNING: Removing unreachable block (ram,0x127eee) */
/* WARNING: Removing unreachable block (ram,0x127efe) */
/* WARNING: Removing unreachable block (ram,0x127f02) */
/* WARNING: Removing unreachable block (ram,0x127efa) */
/* WARNING: Removing unreachable block (ram,0x127eb4) */
/* WARNING: Removing unreachable block (ram,0x127ec0) */
/* WARNING: Removing unreachable block (ram,0x127ed0) */
/* WARNING: Removing unreachable block (ram,0x127ed4) */
/* WARNING: Removing unreachable block (ram,0x127ecc) */
/* WARNING: Removing unreachable block (ram,0x127f1a) */
/* WARNING: Removing unreachable block (ram,0x127f0e) */
/* WARNING: Removing unreachable block (ram,0x127f18) */
/* WARNING: Removing unreachable block (ram,0x127f28) */
/* WARNING: Removing unreachable block (ram,0x127f2c) */
/* WARNING: Removing unreachable block (ram,0x127f24) */
/* WARNING: Removing unreachable block (ram,0x127f36) */
/* WARNING: Removing unreachable block (ram,0x127f42) */
/* WARNING: Removing unreachable block (ram,0x127f40) */
/* WARNING: Removing unreachable block (ram,0x127f50) */
/* WARNING: Removing unreachable block (ram,0x127f54) */
/* WARNING: Removing unreachable block (ram,0x127f4c) */
/* WARNING: Removing unreachable block (ram,0x127ec2) */
/* WARNING: Removing unreachable block (ram,0x127ef0) */
/* WARNING: Removing unreachable block (ram,0x127f74) */
/* WARNING: Removing unreachable block (ram,0x127f9e) */
/* [med/b20] NVM default/restore of accel adaptives E7CA/E7CC and learn flag E7F3 (mode param) */

void crank_accel_adapt_de_nvm_init(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  nvm_reset_req_word = crank_accel_adapt_block_default_sel;
  uVar3 = crank_accel_adapt_d;
  uVar2 = crank_accel_adapt_e;
  if (param_1 == 0) {
    crank_accel_adapt_de_cnt = 0;
    if (crank_accel_adapt_de_default < 0x1000) {
      crank_accel_adapt_d_work = crank_accel_adapt_de_default << 4;
      crank_accel_adapt_e_work = crank_accel_adapt_de_default << 4;
    }
    else {
      crank_accel_adapt_d_work = 0xffff;
      crank_accel_adapt_e_work = 0xffff;
    }
    nv_write_u8_cs(0xe7f3,0);
    nv_write_u16_cs(0xe7ca,crank_accel_adapt_de_default);
    nv_write_u16_cs(0xe7cc,crank_accel_adapt_de_default);
  }
  else if (param_1 == 5) {
    crank_accel_adapt_de_cnt = 0;
    if (crank_accel_adapt_de_default < 0x1000) {
      crank_accel_adapt_d_work = crank_accel_adapt_de_default << 4;
      crank_accel_adapt_e_work = crank_accel_adapt_de_default << 4;
    }
    else {
      crank_accel_adapt_d_work = 0xffff;
      crank_accel_adapt_e_work = 0xffff;
    }
  }
  else {
    if (crank_accel_adapt_de_default < 0x1000) {
      if (param_1 == 0) {
        crank_accel_adapt_d_work = crank_accel_adapt_de_default << 4;
      }
      else if (param_1 == 1) {
        crank_accel_adapt_d_work = DAT_10a736;
      }
      else {
        uVar1 = nvm_reset_req_word;
        if (((uVar1 & 0x2000) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x2000) == 0)) {
          crank_accel_adapt_d_work = DAT_10a736;
        }
      }
      if (param_1 == 0) {
        crank_accel_adapt_e_work = crank_accel_adapt_de_default << 4;
      }
      else if (param_1 == 1) {
        crank_accel_adapt_e_work = DAT_10a738;
      }
      else {
        uVar1 = nvm_reset_req_word;
        if (((uVar1 & 0x1000) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) == 0)) {
          crank_accel_adapt_e_work = DAT_10a738;
        }
      }
    }
    else {
      if (param_1 == 0) {
        crank_accel_adapt_d_work = 0xffff;
      }
      else if (param_1 == 1) {
        crank_accel_adapt_d_work = DAT_10a736;
      }
      else {
        uVar1 = nvm_reset_req_word;
        if (((uVar1 & 0x2000) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x2000) == 0)) {
          crank_accel_adapt_d_work = DAT_10a736;
        }
      }
      if (param_1 == 0) {
        crank_accel_adapt_e_work = 0xffff;
      }
      else if (param_1 == 1) {
        crank_accel_adapt_e_work = DAT_10a738;
      }
      else {
        uVar1 = nvm_reset_req_word;
        if (((uVar1 & 0x1000) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) == 0)) {
          crank_accel_adapt_e_work = DAT_10a738;
        }
      }
    }
    if (param_1 == 0) {
      uVar3 = crank_accel_adapt_de_default;
    }
    else if (param_1 == 1) {
      uVar3 = DAT_10a732;
    }
    else {
      uVar1 = nvm_reset_req_word;
      if (((uVar1 & 0x8000) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x8000) == 0)) {
        uVar3 = DAT_10a732;
      }
    }
    nv_write_u16_cs(0xe7ca,uVar3);
    if (param_1 == 0) {
      uVar2 = crank_accel_adapt_de_default;
    }
    else if (param_1 == 1) {
      uVar2 = DAT_10a734;
    }
    else {
      uVar3 = nvm_reset_req_word;
      if (((uVar3 & 0x4000) != 0) && (uVar3 = DAT_00fdaa, (uVar3 & 0x4000) == 0)) {
        uVar2 = DAT_10a734;
      }
    }
    nv_write_u16_cs(0xe7cc,uVar2);
  }
  return;
}


