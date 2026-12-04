//////// immo_lamp_driver @ 128658  size 154
// callers: 138780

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
       ((cVar2 = start_feature_e009, cVar2 == '\0' || ((immo_option2 & 1) == 0)))))) &&
     (uVar3 = immo_notauth_lamp_flag, (uVar3 & 0x8000) != 0)) {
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
    uVar3 = DAT_00fd22;
    if (((uVar3 & 0x800) == 0) &&
       ((bVar4 = start_feature_e009, bVar4 == 0 || ((immo_option2 & 1) == 0)))) {
      uVar3 = diag_lamp_status;
      diag_lamp_status = uVar3 & 0xfeff;
    }
    else {
      uVar3 = diag_lamp_status;
      diag_lamp_status = uVar3 | 0x100;
    }
    immo_lamp_blink_timer = 0;
  }
  uVar3 = DAT_00fd36;
  if ((uVar3 & 0x8000) == 0) {
    uVar3 = diag_lamp_status;
    if ((uVar3 & 0x100) == 0) {
      uVar3 = ign_coil_a_flags;
      ign_coil_a_flags = uVar3 & 0xfffd;
      uVar3 = ign_coil_a_flags;
      if ((uVar3 & 1) == 0) {
        uVar3 = DAT_00fdb0;
        DAT_00fdb0 = uVar3 & 0xfffd;
      }
    }
    else {
      uVar3 = ign_coil_a_flags;
      ign_coil_a_flags = uVar3 | 2;
      uVar3 = ign_coil_a_flags;
      if ((uVar3 & 1) == 0) {
        uVar3 = DAT_00fdb0;
        DAT_00fdb0 = uVar3 | 2;
      }
    }
  }
  return bVar4;
}



//////// immo_fault_flag_set @ 12a26e  size 32
// callers: 121e62 121fcc 121a90

/* [med/b22] [med/immo] set/clear FD90.3 immo-comm fault and capture freeze frame */

void immo_fault_flag_set(short param_1)

{
  ushort uVar1;
  
  if (param_1 == 0) {
    uVar1 = DAT_00fd90;
    DAT_00fd90 = uVar1 & 0xfff7;
  }
  else {
    uVar1 = DAT_00fd90;
    DAT_00fd90 = uVar1 | 8;
    uVar1 = diag_fault_flags;
    diag_fault_flags = uVar1 | 8;
    dtc_freeze_frame_capture(DAT_111148,param_1);
  }
  return;
}



//////// net_immo_presence_eval @ 12acb4  size 124
// callers: 138802

/* [low/b23] process network/immo presence char F6AC ('i'/'j'/'h'/'2'), set FD26.3 and DTC 0x0F,
   write E0F1/E0F2 */

ushort net_immo_presence_eval(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = cfg_opt_033f & 0x40;
  if ((cfg_opt_033f & 0x40) != 0) {
    cVar2 = DAT_00f6ac;
    if (((cVar2 == 'i') || (cVar2 == 'j')) && (bVar1 = DAT_00f6a7, net_immo_count_thr1 <= bVar1)) {
      uVar4 = out_dash_src_flag;
      out_dash_src_flag = uVar4 | 8;
      uVar3 = dtc2_set_clear_fault(1,0xf,0);
      net_immo_byte2 = 0xff;
      uVar4 = out_dash_src_flag;
      out_dash_src_flag = uVar4 & 0xfffd;
      return uVar3;
    }
    uVar4 = out_dash_src_flag;
    if ((uVar4 & 8) == 0) {
      bVar1 = DAT_00f6ac;
      if (bVar1 != 0x68) {
        return (ushort)bVar1;
      }
    }
    dtc2_set_clear_fault(0,0xf,0);
    uVar4 = out_dash_src_flag;
    out_dash_src_flag = uVar4 | 8;
    bVar1 = DAT_00f69a;
    net_immo_byte1 = bVar1;
    cVar2 = DAT_00f69b;
    net_immo_byte2 = cVar2;
    uVar4 = bVar1 & 7;
    if ((uVar4 == 6) && (cVar2 == '2')) {
      uVar4 = out_dash_src_flag;
      out_dash_src_flag = uVar4 | 2;
      return 6;
    }
    uVar3 = out_dash_src_flag;
    out_dash_src_flag = uVar3 & 0xfffd;
  }
  return uVar4;
}



//////// immo_input_status_update @ 12ad5c  size 38
// callers: 1389d4

/* [low/b23] call 0x13D618 (immo) then set E0D0.1 from F6A1.1 (immo line status) */

undefined1 immo_input_status_update(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  immo_alt_rx_unpack();
  bVar1 = DAT_00f6a1;
  if ((bVar1 & 2) == 0) {
    bVar1 = can_net_status_flags;
    can_net_status_flags = bVar1 & 0xfd;
    uVar2 = can_net_status_flags;
    return uVar2;
  }
  bVar1 = can_net_status_flags;
  can_net_status_flags = bVar1 | 2;
  uVar2 = can_net_status_flags;
  return uVar2;
}



//////// net_vss_immo_process @ 12ad82  size 62
// callers: 138992

/* [low/b23] process network immo presence (F6AF) and vehicle speed, compute vss_speed=F7A2/100,
   update DTC 0x08 */

ushort net_vss_immo_process(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  
  uVar4 = immo_option_byte & 0x40;
  if ((immo_option_byte & 0x40) != 0) {
    cVar2 = DAT_00f6af;
    if (((cVar2 == 'i') || (cVar2 == 'j')) && (bVar1 = DAT_00f6aa, net_immo_count_thr2 <= bVar1)) {
      uVar4 = out_dash_src_flag;
      out_dash_src_flag = uVar4 | 0x10;
      bVar1 = can_net_status_flags;
      can_net_status_flags = bVar1 | 0x20;
    }
    else {
      uVar4 = out_dash_src_flag;
      if (((uVar4 & 0x10) != 0) || (cVar2 = DAT_00f6af, cVar2 == 'h')) {
        uVar4 = out_dash_src_flag;
        out_dash_src_flag = uVar4 | 0x10;
        bVar1 = can_net_status_flags;
        can_net_status_flags = bVar1 & 0xdf;
        uVar4 = ff_capture_flags;
        ff_capture_flags = uVar4 | 0x1000;
      }
    }
    bVar1 = can_net_status_flags;
    if (((bVar1 & 0x20) == 0) &&
       (((sVar3 = vss_can_speed_raw, sVar3 != -1 || (cVar2 = DAT_00f6af, cVar2 != 'h')) ||
        (bVar1 = can_net_status_flags, (bVar1 & 0x40) == 0)))) {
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



//////// immo_auth_complete_query @ 12aff2  size 18
// callers: 128f46 13d980 129f7e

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



