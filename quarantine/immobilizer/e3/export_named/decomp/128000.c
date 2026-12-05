//////// immo_lamp_driver @ 128274  size 154
// callers: 139276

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
       ((cVar2 = cksum_req_end._1_1_, cVar2 == '\0' || ((immo_option2 & 1) == 0)))))) &&
     (uVar3 = immo_notauth_lamp_flag, (uVar3 & 0x100) != 0)) {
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
    uVar3 = sys_mode_fd1e;
    if (((uVar3 & 0x4000) == 0) &&
       ((bVar4 = cksum_req_end._1_1_, bVar4 == 0 || ((immo_option2 & 1) == 0)))) {
      uVar3 = diag_lamp_status;
      diag_lamp_status = uVar3 & 0xfeff;
    }
    else {
      uVar3 = diag_lamp_status;
      diag_lamp_status = uVar3 | 0x100;
    }
    immo_lamp_blink_timer = 0;
  }
  uVar3 = DAT_00fd32;
  if ((uVar3 & 0x20) == 0) {
    uVar3 = diag_lamp_status;
    if ((uVar3 & 0x100) == 0) {
      uVar3 = DAT_00fd5c;
      DAT_00fd5c = uVar3 & 0xffbf;
      uVar3 = DAT_00fd5c;
      if ((uVar3 & 0x20) == 0) {
        uVar3 = DAT_00fdb2;
        DAT_00fdb2 = uVar3 & 0xfffd;
      }
    }
    else {
      uVar3 = DAT_00fd5c;
      DAT_00fd5c = uVar3 | 0x40;
      uVar3 = DAT_00fd5c;
      if ((uVar3 & 0x20) == 0) {
        uVar3 = DAT_00fdb2;
        DAT_00fdb2 = uVar3 | 2;
      }
    }
  }
  return bVar4;
}



//////// immo_fault_flag_set @ 129e74  size 32
// callers: 121294 1217d0 121666

/* [med/b22] [med/immo] set/clear FD90.3 immo-comm fault and capture freeze frame */

void immo_fault_flag_set(short param_1)

{
  ushort uVar1;
  
  if (param_1 == 0) {
    uVar1 = DAT_00fd8c;
    DAT_00fd8c = uVar1 & 0xfff7;
  }
  else {
    uVar1 = DAT_00fd8c;
    DAT_00fd8c = uVar1 | 8;
    uVar1 = diag_fault_flags;
    diag_fault_flags = uVar1 | 8;
    dtc_freeze_frame_capture(DAT_111148,param_1);
  }
  return;
}



//////// net_immo_presence_eval @ 12a8be  size 124
// callers: 13932a

/* [low/b23] process network/immo presence char F6AC ('i'/'j'/'h'/'2'), set FD26.3 and DTC 0x0F,
   write E0F1/E0F2 */

ushort net_immo_presence_eval(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = out_p85_option & 0x40;
  if ((out_p85_option & 0x40) != 0) {
    cVar2 = DAT_00f6ac;
    if (((cVar2 == 'i') || (cVar2 == 'j')) && (bVar1 = DAT_00f6a7, net_immo_count_thr1 <= bVar1)) {
      uVar4 = DAT_00fd20;
      DAT_00fd20 = uVar4 | 0x40;
      uVar3 = dtc2_set_clear_fault(1,0xf,0);
      net_immo_byte2 = 0xff;
      uVar4 = DAT_00fd20;
      DAT_00fd20 = uVar4 & 0xffef;
      return uVar3;
    }
    uVar4 = DAT_00fd20;
    if ((uVar4 & 0x40) == 0) {
      bVar1 = DAT_00f6ac;
      if (bVar1 != 0x68) {
        return (ushort)bVar1;
      }
    }
    dtc2_set_clear_fault(0,0xf,0);
    uVar4 = DAT_00fd20;
    DAT_00fd20 = uVar4 | 0x40;
    bVar1 = DAT_00f69a;
    net_immo_byte1 = bVar1;
    cVar2 = DAT_00f69b;
    net_immo_byte2 = cVar2;
    uVar4 = bVar1 & 7;
    if ((uVar4 == 6) && (cVar2 == '2')) {
      uVar4 = DAT_00fd20;
      DAT_00fd20 = uVar4 | 0x10;
      return 6;
    }
    uVar3 = DAT_00fd20;
    DAT_00fd20 = uVar3 & 0xffef;
  }
  return uVar4;
}



//////// immo_input_status_update @ 12a966  size 38
// callers: 1394fc

/* [low/b23] call 0x13D618 (immo) then set E0D0.1 from F6A1.1 (immo line status) */

undefined1 immo_input_status_update(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  immo_alt_rx_unpack();
  bVar1 = DAT_00f6a1;
  if ((bVar1 & 2) == 0) {
    bVar1 = extmod_status_flags;
    extmod_status_flags = bVar1 & 0xfd;
    uVar2 = extmod_status_flags;
    return uVar2;
  }
  bVar1 = extmod_status_flags;
  extmod_status_flags = bVar1 | 2;
  uVar2 = extmod_status_flags;
  return uVar2;
}



//////// immo_auth_complete_query @ 12abfc  size 18
// callers: 13e5a2 129b84 128b4e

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



