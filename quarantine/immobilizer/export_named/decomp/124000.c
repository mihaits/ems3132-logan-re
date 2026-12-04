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



