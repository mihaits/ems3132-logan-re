
//////// obd_mode07_read_pending_dtc @ 124158  size 70
// callers: 123946

/* [high/e3_d] OBD Mode 07 (new in E3): pending DTCs, 3 per frame, via 0x134F78 */

void obd_mode07_read_pending_dtc(void)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  undefined1 unaff_RL6;
  
  sVar1 = diag_resp_cont_state;
  if (sVar1 == 0) {
    unaff_RL6 = 1;
  }
  else if (sVar1 == 3) {
    unaff_RL6 = 0;
  }
  cVar3 = dtc_pending_read_list(unaff_RL6,0xfc1e);
  if (cVar3 == '\0') {
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 & 0xff7f;
    diag_resp_cont_state = 0;
  }
  else {
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 | 0x80;
    diag_resp_cont_state = 3;
  }
  kwp_resp_ready = 7;
  kwp_send_response(0,0x47);
  return;
}



//////// diag_mode09_vehicle_info @ 12419e  size 30
// callers: 12394c 123952 123958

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
    kwp_resp_byte1 = obd_m09_infotype00_support;
    kwp_resp_byte2 = DAT_1080e8;
    kwp_resp_byte3 = DAT_1080e9;
    kwp_resp_byte4 = DAT_1080ea;
    kwp_resp_ready = 7;
    break;
  case 1:
    kwp_resp_byte0 = 5;
    kwp_resp_ready = 3;
    break;
  case 2:
    uVar1 = diag_resp_cont_state;
    if (uVar1 < 8) {
                    /* WARNING: Could not recover jumptable at 0x12420a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)(uVar1 * 2 + 0x55ae & 0x3fff) | 0x120000))();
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
                    /* WARNING: Could not recover jumptable at 0x124322. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)(uVar1 * 2 + 0x55be & 0x3fff) | 0x120000))();
      return;
    }
    uVar1 = boot_mode_bits;
    boot_mode_bits = uVar1 & 0xff7f;
    diag_resp_cont_state = 0;
    kwp_resp_ready = 7;
    break;
  case 5:
    kwp_resp_byte0 = 1;
    kwp_resp_ready = 3;
    break;
  case 6:
    uVar1 = immo_comm_flags;
    if ((uVar1 & 0x8000) == 0) {
      uVar1 = cks_memcheck_flags;
      if ((uVar1 & 8) == 0) {
        uVar1 = boot_mode_bits;
        boot_mode_bits = uVar1 | 0x80;
        diag_resp_cont_state = 0x11;
        uVar4 = 3;
      }
      else {
        diag_perf_state = 0;
        uVar3 = cks_cal_crc;
        Ram00e33c = uVar3;
        kwp_resp_byte0 = 1;
        kwp_resp_byte1 = 0;
        kwp_resp_byte2 = 0;
        uVar2 = diag_perf_counter_hi;
        kwp_resp_byte3 = uVar2;
        uVar2 = diag_perf_counter;
        kwp_resp_byte4 = uVar2;
        uVar1 = boot_mode_bits;
        boot_mode_bits = uVar1 & 0xff7f;
        diag_resp_cont_state = 0;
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



//////// diag_m09_infotype00_case @ 1241ba  size 48
// callers: 

/* [high/e3_d] Mode 09 INFOTYPE 00: support mask cal 0x00E7-0x00EA (FC 00 00 00) */

void switchD_1241b8::diag_m09_infotype00_case(void)

{
  kwp_resp_byte0 = 1;
  kwp_resp_byte1 = obd_m09_infotype00_support;
  kwp_resp_byte2 = DAT_1080e8;
  kwp_resp_byte3 = DAT_1080e9;
  kwp_resp_byte4 = DAT_1080ea;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_infotype01_case @ 1241ea  size 16
// callers: 

/* [high/e3_d] Mode 09 INFOTYPE 01: VIN message count 5 */

void switchD_1241b8::diag_m09_infotype01_case(void)

{
  kwp_resp_byte0 = 5;
  kwp_resp_ready = 3;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_infotype02_case @ 1241fa  size 18
// callers: 

/* [high/e3_d] Mode 09 INFOTYPE 02: VIN frame dispatch by 0xE0B6 via table 0x1115AE */

void switchD_1241b8::diag_m09_infotype02_case(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar1 = diag_resp_cont_state;
  switch(uVar1) {
  case 0:
    kwp_resp_byte0 = 1;
    kwp_resp_byte1 = 0;
    kwp_resp_byte2 = 0;
    kwp_resp_byte3 = 0;
    kwp_resp_byte4 = DAT_110110;
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 | 0x80;
    diag_resp_cont_state = 4;
    break;
  default:
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 & 0xff7f;
    diag_resp_cont_state = 0;
    break;
  case 4:
    kwp_resp_byte0 = 2;
    kwp_resp_byte1 = DAT_110111;
    kwp_resp_byte2 = DAT_110112;
    kwp_resp_byte3 = DAT_110113;
    kwp_resp_byte4 = DAT_110114;
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 | 0x80;
    diag_resp_cont_state = 5;
    break;
  case 5:
    kwp_resp_byte0 = 3;
    kwp_resp_byte1 = DAT_110115;
    kwp_resp_byte2 = DAT_110116;
    kwp_resp_byte3 = DAT_110117;
    kwp_resp_byte4 = DAT_110118;
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 | 0x80;
    diag_resp_cont_state = 6;
    break;
  case 6:
    kwp_resp_byte0 = 4;
    kwp_resp_byte1 = DAT_110119;
    kwp_resp_byte2 = DAT_11011a;
    kwp_resp_byte3 = DAT_11011b;
    kwp_resp_byte4 = DAT_11011c;
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 | 0x80;
    diag_resp_cont_state = 7;
    break;
  case 7:
    kwp_resp_byte0 = 5;
    kwp_resp_byte1 = DAT_11011d;
    kwp_resp_byte2 = DAT_11011e;
    kwp_resp_byte3 = DAT_11011f;
    kwp_resp_byte4 = DAT_110120;
    uVar2 = boot_mode_bits;
    boot_mode_bits = uVar2 & 0xff7f;
    diag_resp_cont_state = 0;
  }
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_vin_msg1 @ 12420c  size 36
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 1 (3 pad + VIN[0]=diag_vin 0x110110) */

void switchD_12420a::diag_m09_vin_msg1(void)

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



//////// diag_m09_vin_msg2 @ 124230  size 48
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 2 (diag_vin 0x110111..114) */

void switchD_12420a::diag_m09_vin_msg2(void)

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



//////// diag_m09_vin_msg3 @ 124260  size 48
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 3 (diag_vin 0x110115..118) */

void switchD_12420a::diag_m09_vin_msg3(void)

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



//////// diag_m09_vin_msg4 @ 124290  size 48
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 4 (diag_vin 0x110119..11c) */

void switchD_12420a::diag_m09_vin_msg4(void)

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



//////// diag_m09_vin_msg5 @ 1242c0  size 46
// callers: 

/* [high/b18] Mode09 INFOTYPE02 VIN message 5 (diag_vin 0x11011d..120), ends sequence */

void switchD_12420a::diag_m09_vin_msg5(void)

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



//////// diag_m09_seq_reset @ 1242ee  size 16
// callers: 

/* [high/b18] Mode09 sequence terminator: clears cont-state/boot bit7 (VIN table entry) */

void switchD_12420a::diag_m09_seq_reset(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  diag_resp_cont_state = 0;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_infotype03_count @ 1242fe  size 16
// callers: 

/* [med/b18] Mode09 INFOTYPE03 CALID message count = 8 */

void switchD_1241b8::diag_m09_infotype03_count(void)

{
  kwp_resp_byte0 = 8;
  kwp_resp_ready = 3;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_cvn_frame @ 12430e  size 22
// callers: 

/* [med/b18] Mode09 CVN frame builder: bytes from diag_calid_cvn_data rendered ASCII-hex */

void switchD_1241b8::diag_m09_cvn_frame(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  char cVar4;
  
  uVar2 = diag_resp_cont_state;
  switch(uVar2) {
  case 0:
    kwp_resp_byte0 = 1;
    bVar1 = diag_m09_calid_bcd >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte1 = cVar4;
    if ((diag_m09_calid_bcd & 0xf) < 10) {
      cVar4 = (diag_m09_calid_bcd & 0xf) + 0x30;
    }
    else {
      cVar4 = (diag_m09_calid_bcd & 0xf) + 0x37;
    }
    kwp_resp_byte2 = cVar4;
    bVar1 = DAT_10a2b9 >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte3 = cVar4;
    if ((DAT_10a2b9 & 0xf) < 10) {
      cVar4 = (DAT_10a2b9 & 0xf) + 0x30;
    }
    else {
      cVar4 = (DAT_10a2b9 & 0xf) + 0x37;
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
    bVar1 = DAT_10a2ba >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte1 = cVar4;
    if ((DAT_10a2ba & 0xf) < 10) {
      cVar4 = (DAT_10a2ba & 0xf) + 0x30;
    }
    else {
      cVar4 = (DAT_10a2ba & 0xf) + 0x37;
    }
    kwp_resp_byte2 = cVar4;
    bVar1 = DAT_10a2bb >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte3 = cVar4;
    if ((DAT_10a2bb & 0xf) < 10) {
      cVar4 = (DAT_10a2bb & 0xf) + 0x30;
    }
    else {
      cVar4 = (DAT_10a2bb & 0xf) + 0x37;
    }
    kwp_resp_byte4 = cVar4;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 10;
    break;
  case 10:
    kwp_resp_byte0 = 3;
    bVar1 = (byte)PTR_DAT_10a2bc >> 4;
    if (bVar1 < 10) {
      cVar4 = bVar1 + 0x30;
    }
    else {
      cVar4 = bVar1 + 0x37;
    }
    kwp_resp_byte1 = cVar4;
    if (((byte)PTR_DAT_10a2bc & 0xf) < 10) {
      cVar4 = ((byte)PTR_DAT_10a2bc & 0xf) + 0x30;
    }
    else {
      cVar4 = ((byte)PTR_DAT_10a2bc & 0xf) + 0x37;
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
    kwp_resp_byte1 = DAT_10a2c2;
    kwp_resp_byte2 = DAT_10a2c3;
    kwp_resp_byte3 = DAT_10a2c4;
    kwp_resp_byte4 = DAT_10a2c5;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 0xd;
    break;
  case 0xd:
    kwp_resp_byte0 = 6;
    kwp_resp_byte1 = DAT_10a2c6;
    kwp_resp_byte2 = DAT_10a2c7;
    kwp_resp_byte3 = DAT_10a2c8;
    kwp_resp_byte4 = DAT_10a2c9;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 0xe;
    break;
  case 0xe:
    kwp_resp_byte0 = 7;
    kwp_resp_byte1 = DAT_10a2ca;
    kwp_resp_byte2 = DAT_10a2cb;
    kwp_resp_byte3 = DAT_10a2cc;
    kwp_resp_byte4 = DAT_10a2cd;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 | 0x80;
    diag_resp_cont_state = 0xf;
    break;
  case 0xf:
    kwp_resp_byte0 = 8;
    kwp_resp_byte1 = DAT_10a2ce;
    kwp_resp_byte2 = DAT_10a2cf;
    kwp_resp_byte3 = DAT_10a2d0;
    kwp_resp_byte4 = DAT_10a2d1;
    uVar3 = boot_mode_bits;
    boot_mode_bits = uVar3 & 0xff7f;
    diag_resp_cont_state = 0;
  }
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_cvn_msg1 @ 124324  size 170
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CVN message 1: ASCII-hex of cvn bytes 0x2372/0x2373 */

void switchD_124322::diag_m09_cvn_msg1(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  kwp_resp_byte0 = 1;
  bVar1 = diag_m09_calid_bcd >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte1 = cVar3;
  if ((diag_m09_calid_bcd & 0xf) < 10) {
    cVar3 = (diag_m09_calid_bcd & 0xf) + 0x30;
  }
  else {
    cVar3 = (diag_m09_calid_bcd & 0xf) + 0x37;
  }
  kwp_resp_byte2 = cVar3;
  bVar1 = DAT_10a2b9 >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte3 = cVar3;
  if ((DAT_10a2b9 & 0xf) < 10) {
    cVar3 = (DAT_10a2b9 & 0xf) + 0x30;
  }
  else {
    cVar3 = (DAT_10a2b9 & 0xf) + 0x37;
  }
  kwp_resp_byte4 = cVar3;
  uVar2 = boot_mode_bits;
  boot_mode_bits = uVar2 | 0x80;
  diag_resp_cont_state = 9;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_cvn_msg2 @ 1243ce  size 170
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CVN message 2: ASCII-hex of cvn bytes 0x2374/0x2375 */

void switchD_124322::diag_m09_cvn_msg2(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  kwp_resp_byte0 = 2;
  bVar1 = DAT_10a2ba >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte1 = cVar3;
  if ((DAT_10a2ba & 0xf) < 10) {
    cVar3 = (DAT_10a2ba & 0xf) + 0x30;
  }
  else {
    cVar3 = (DAT_10a2ba & 0xf) + 0x37;
  }
  kwp_resp_byte2 = cVar3;
  bVar1 = DAT_10a2bb >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte3 = cVar3;
  if ((DAT_10a2bb & 0xf) < 10) {
    cVar3 = (DAT_10a2bb & 0xf) + 0x30;
  }
  else {
    cVar3 = (DAT_10a2bb & 0xf) + 0x37;
  }
  kwp_resp_byte4 = cVar3;
  uVar2 = boot_mode_bits;
  boot_mode_bits = uVar2 | 0x80;
  diag_resp_cont_state = 10;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg3 @ 124478  size 100
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 3: ASCII-hex of cal 0x2376 */

void switchD_124322::diag_m09_calid_msg3(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  
  kwp_resp_byte0 = 3;
  bVar1 = (byte)PTR_DAT_10a2bc >> 4;
  if (bVar1 < 10) {
    cVar3 = bVar1 + 0x30;
  }
  else {
    cVar3 = bVar1 + 0x37;
  }
  kwp_resp_byte1 = cVar3;
  if (((byte)PTR_DAT_10a2bc & 0xf) < 10) {
    cVar3 = ((byte)PTR_DAT_10a2bc & 0xf) + 0x30;
  }
  else {
    cVar3 = ((byte)PTR_DAT_10a2bc & 0xf) + 0x37;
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



//////// diag_m09_calid_msg4 @ 1244dc  size 32
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 4 (all zero) */

void switchD_124322::diag_m09_calid_msg4(void)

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



//////// diag_m09_calid_msg5 @ 1244fc  size 48
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 5 (cal 0x237c..237f) */

void switchD_124322::diag_m09_calid_msg5(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 5;
  kwp_resp_byte1 = DAT_10a2c2;
  kwp_resp_byte2 = DAT_10a2c3;
  kwp_resp_byte3 = DAT_10a2c4;
  kwp_resp_byte4 = DAT_10a2c5;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 0xd;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg6 @ 12452c  size 48
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 6 (cal 0x2380..2383) */

void switchD_124322::diag_m09_calid_msg6(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 6;
  kwp_resp_byte1 = DAT_10a2c6;
  kwp_resp_byte2 = DAT_10a2c7;
  kwp_resp_byte3 = DAT_10a2c8;
  kwp_resp_byte4 = DAT_10a2c9;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 0xe;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg7 @ 12455c  size 48
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 7 (cal 0x2384..2387) */

void switchD_124322::diag_m09_calid_msg7(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 7;
  kwp_resp_byte1 = DAT_10a2ca;
  kwp_resp_byte2 = DAT_10a2cb;
  kwp_resp_byte3 = DAT_10a2cc;
  kwp_resp_byte4 = DAT_10a2cd;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 | 0x80;
  diag_resp_cont_state = 0xf;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_msg8 @ 12458c  size 46
// callers: 

/* [med/b18] Mode09 INFOTYPE04 CALID message 8 (cal 0x2388..238b), ends sequence */

void switchD_124322::diag_m09_calid_msg8(void)

{
  ushort uVar1;
  
  kwp_resp_byte0 = 8;
  kwp_resp_byte1 = DAT_10a2ce;
  kwp_resp_byte2 = DAT_10a2cf;
  kwp_resp_byte3 = DAT_10a2d0;
  kwp_resp_byte4 = DAT_10a2d1;
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  diag_resp_cont_state = 0;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_calid_seq_reset @ 1245ba  size 14
// callers: 

/* [high/b18] Mode09 CALID sequence terminator (clears cont-state/boot bit7) */

void switchD_124322::diag_m09_calid_seq_reset(void)

{
  ushort uVar1;
  
  uVar1 = boot_mode_bits;
  boot_mode_bits = uVar1 & 0xff7f;
  diag_resp_cont_state = 0;
  kwp_resp_ready = 7;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_infotype05_count @ 1245c8  size 14
// callers: 

/* [med/b18] Mode09 INFOTYPE05 CVN message count = 1 */

void switchD_1241b8::diag_m09_infotype05_count(void)

{
  kwp_resp_byte0 = 1;
  kwp_resp_ready = 3;
  kwp_send_response(0x49);
  return;
}



//////// diag_m09_infotype06_cvn @ 1245d6  size 104
// callers: 

/* [high/e3_d] Mode 09 INFOTYPE 06 CVN = boot checksum 0xFC7E; pending -> NRC 0x78 + pager state
   0x11 retry (E2 name diag_m09_infotype06_perf was a misreading) */

void switchD_1241b8::diag_m09_infotype06_cvn(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 unaff_r9;
  
  uVar2 = immo_comm_flags;
  if ((uVar2 & 0x8000) == 0) {
    uVar2 = cks_memcheck_flags;
    if ((uVar2 & 8) == 0) {
      uVar2 = boot_mode_bits;
      boot_mode_bits = uVar2 | 0x80;
      diag_resp_cont_state = 0x11;
      unaff_r9 = 3;
    }
    else {
      diag_perf_state = 0;
      uVar3 = cks_cal_crc;
      Ram00e33c = uVar3;
      kwp_resp_byte0 = 1;
      kwp_resp_byte1 = 0;
      kwp_resp_byte2 = 0;
      uVar1 = diag_perf_counter_hi;
      kwp_resp_byte3 = uVar1;
      uVar1 = diag_perf_counter;
      kwp_resp_byte4 = uVar1;
      uVar2 = boot_mode_bits;
      boot_mode_bits = uVar2 & 0xff7f;
      diag_resp_cont_state = 0;
      kwp_resp_ready = 7;
    }
  }
  else {
    unaff_r9 = 1;
  }
  kwp_send_response(unaff_r9,0x49);
  return;
}



//////// kwp_send_response @ 124640  size 70
// callers: 124158 123ef6 123a52 123f4e 123f08 123f7e 1245d6

/* [high/b18] Finalize diag response: status 0=positive(SID), 1/2/3=negative 0x22/0x12/0x78 */

void kwp_send_response(short param_1,undefined2 param_2)

{
  ushort uVar1;
  
  uVar1 = can_status_flags;
  if ((uVar1 & 0x200) != 0) {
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



//////// diag_pid_temp_conv @ 124686  size 74
// callers: 123a52 123e44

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



//////// diag_pid_load_conv @ 1246d0  size 72
// callers: 123e94 123a52

/* [med/b18] Load/MAP PID byte = min(round(raw*0.359)+10,255); src 0 e26f,1 diag_ff_map */

undefined2 diag_pid_load_conv(undefined2 param_1)

{
  byte bVar1;
  undefined2 uVar2;
  ushort unaff_r9;
  
  if ((char)param_1 == '\0') {
    bVar1 = sens_map_obd;
    unaff_r9 = (ushort)bVar1;
  }
  else if ((char)param_1 == '\x01') {
    bVar1 = diag_ff_map;
    unaff_r9 = (ushort)bVar1;
  }
  uVar2 = lib_limit_u8(((unaff_r9 * 0x5c & 0x80) >> 7) + (unaff_r9 * 0x5c >> 8) + 10,param_1);
  return uVar2;
}



//////// diag_pid0c_rpm_conv @ 124718  size 30
// callers: 123eb0 123a52

/* [high/b18] RPM PID word = raw<<2 to resp buffer; src 0 live e438, 1 diag_ff_rpm */

void diag_pid0c_rpm_conv(char param_1,ushort param_2,short param_3)

{
  if (param_1 == '\0') {
    param_3 = crank_rpm_word;
  }
  else if (param_1 == '\x01') {
    param_3 = diag_ff_rpm;
  }
  *(short *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_3 << 2;
  return;
}



//////// ign_obd_pid0e_convert @ 124736  size 46
// callers: 123a52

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



//////// diag_pid_o2_conv @ 124764  size 66
// callers: 123a52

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



//////// diag_pid_byte_select @ 1247a6  size 40
// callers: 123a52 123ed6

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



//////// obd_mode04_mil_off @ 1247ce  size 16
// callers: 123f4e

/* [high/e3_d] after Mode 04: clear MIL status FD6C.10, request FD5A.8, lamp output FDB6.9 unless
   FD5A.7 */

void obd_mode04_mil_off(void)

{
  ushort uVar1;
  
  uVar1 = diag_lamp_status;
  if ((uVar1 & 0x400) != 0) {
    uVar1 = diag_lamp_status;
    diag_lamp_status = uVar1 & 0xfbff;
    uVar1 = DAT_00fd5a;
    DAT_00fd5a = uVar1 & 0xfeff;
    uVar1 = DAT_00fd5a;
    if ((uVar1 & 0x80) == 0) {
      uVar1 = out_diag_state_a;
      out_diag_state_a = uVar1 & 0xfdff;
    }
  }
  return;
}



//////// crank_phase_test @ 1247de  size 3030
// callers: 139148

/* [med/b19] no-cam 720-deg phase verification state machine, per-180deg */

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
    bVar1 = crank_phase_test_flags_a;
    if ((bVar1 & 0x10) == 0) {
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
      uVar7 = DAT_00fd6e;
      if ((uVar7 & 0x2000) == 0) {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 & 0xf7;
      }
      else {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 | 8;
      }
      uVar7 = eng_throttle_flags;
      if ((uVar7 & 0x8000) == 0) {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 & 0xfb;
      }
      else {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 | 4;
      }
      uVar7 = DAT_00fd6e;
      if ((uVar7 & 0x400) == 0) {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 & 0xfd;
      }
      else {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 | 2;
      }
      uVar7 = diag_lamp_status;
      if ((uVar7 & 0x2000) == 0) {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 & 0xfe;
      }
      else {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 | 1;
      }
      uVar7 = diag_lamp_status;
      if ((uVar7 & 0x1000) == 0) {
        bVar1 = crank_phase_test_flags_b;
        crank_phase_test_flags_b = bVar1 & 0x7f;
      }
      else {
        bVar1 = crank_phase_test_flags_b;
        crank_phase_test_flags_b = bVar1 | 0x80;
      }
      bVar1 = crank_phase_test_flags_a;
      if ((bVar1 & 0x40) == 0) {
        bVar1 = crank_phase_test_flags_b;
        crank_phase_test_flags_b = bVar1 & 0xdf;
      }
      else {
        bVar1 = crank_phase_test_flags_b;
        crank_phase_test_flags_b = bVar1 | 0x20;
      }
      uVar7 = immo_status_word;
      if ((uVar7 & 0x80) == 0) {
        bVar1 = crank_phase_test_flags_b;
        crank_phase_test_flags_b = bVar1 & 0xbf;
      }
      else {
        bVar1 = crank_phase_test_flags_b;
        crank_phase_test_flags_b = bVar1 | 0x40;
      }
      bVar1 = crank_phase_test_flags_a;
      if ((bVar1 & 0x80) != 0) {
        bVar1 = crank_phase_test_flags_a;
        if ((bVar1 & 0x40) == 0) {
          crank_phase_event_cnt = crank_phase_settle_b_idle;
        }
        else {
          crank_phase_event_cnt = crank_phase_settle_b_pl;
        }
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 | 0x10;
      }
    }
    else {
      bVar1 = crank_phase_test_flags_a;
      if ((bVar1 & 0x80) == 0) {
        bVar1 = crank_phase_test_flags_a;
        crank_phase_test_flags_a = bVar1 & 0xef;
        crank_phase_event_cnt = 0;
      }
    }
  }
  else if (sVar8 == 0x20) {
    crank_phase_test_conditions();
  }
  else if (sVar8 == 0x30) {
    crank_phase_test_conditions();
    if ((crank_phase_opts & 8) == 0) {
LAB_1249c8:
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
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 8) != 0) {
        bVar4 = lib_sub_u8_floor0((ushort)crank_phase_meas_events_pl << 2,2);
        bVar1 = crank_phase_event_cnt;
        bVar2 = crank_phase_event_cnt;
        if ((bVar4 != bVar2 && bVar1 <= bVar4) && (bVar1 = crank_phase_event_cnt, 1 < bVar1))
        goto LAB_1249c8;
      }
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 4) != 0) {
        bVar4 = lib_sub_u8_floor0((ushort)crank_phase_meas_events_idle << 2,2);
        bVar1 = crank_phase_event_cnt;
        bVar2 = crank_phase_event_cnt;
        if ((bVar4 != bVar2 && bVar1 <= bVar4) && (bVar1 = crank_phase_event_cnt, 1 < bVar1))
        goto LAB_1249c8;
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
    if ((crank_phase_opts & 8) == 0) {
LAB_124a6c:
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
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 8) != 0) {
        bVar4 = lib_sub_u8_floor0((ushort)crank_phase_meas_events_pl << 2,2);
        bVar1 = crank_phase_event_cnt;
        bVar2 = crank_phase_event_cnt;
        if ((bVar4 != bVar2 && bVar1 <= bVar4) && (bVar1 = crank_phase_event_cnt, 1 < bVar1))
        goto LAB_124a6c;
      }
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 4) != 0) {
        bVar4 = lib_sub_u8_floor0((ushort)crank_phase_meas_events_idle << 2,2);
        bVar1 = crank_phase_event_cnt;
        bVar2 = crank_phase_event_cnt;
        if ((bVar4 != bVar2 && bVar1 <= bVar4) && (bVar1 = crank_phase_event_cnt, 1 < bVar1))
        goto LAB_124a6c;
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
        uVar7 = DAT_00fd14;
        DAT_00fd14 = uVar7 & 0xffbf;
      }
      uVar7 = DAT_00fd14;
      if (((uVar7 & 0x40) != 0) && (cVar5 = crank_cyl_seg, cVar5 == '\0')) {
        bVar1 = crank_phase_test_flags_b;
        if ((bVar1 & 8) == 0) {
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
      bVar1 = crank_phase_test_flags_a;
      crank_phase_test_flags_a = bVar1 & 0xdf;
      bVar1 = crank_phase_test_flags_a;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xfdff;
      crank_phase_test_flags_a = bVar1 & 0xbf;
      crank_phase_test_flags_a = bVar1 & 0x3f;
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
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 | 0x100;
      return 0x80;
    }
    cVar5 = crank_cyl_seg;
    uVar9 = 0;
    if (cVar5 != '\x03') goto LAB_124cd4;
    cVar5 = crank_phase_event_cnt;
    if ((((cVar5 != '\0') || ((crank_phase_opts & 2) != 0)) ||
        (((uVar7 = DAT_00fd14, (uVar7 & 0x200) == 0 ||
          (((uVar7 = immo_status_word, (uVar7 & 1) != 0 ||
            (bVar1 = crank_phase_retry_idle, crank_phase_max_retry_idle <= bVar1)) &&
           ((crank_phase_opts & 4) == 0)))) &&
         ((bVar1 = crank_phase_test_flags_a, (bVar1 & 0x40) == 0 ||
          ((bVar1 = crank_phase_retry_pl, crank_phase_max_retry_pl <= bVar1 &&
           ((crank_phase_opts & 4) == 0)))))))) &&
       (((crank_phase_opts & 0x40) == 0 || ((crank_phase_opts & 2) == 0)))) {
      uVar9 = 0;
      uVar7 = DAT_00fd14;
      if ((((uVar7 & 0x80) == 0) || (uVar7 = DAT_00fd48, (uVar7 & 1) == 0)) ||
         (uVar7 = immo_status_word, (uVar7 & 0x80) == 0)) goto LAB_124cd4;
      bVar1 = sens_coolant;
      uVar9 = 0;
      if ((bVar1 <= crank_phase_tester_min_coolant) ||
         (uVar7 = out_dash_src_flag, (uVar7 & 0x80) == 0)) goto LAB_124cd4;
    }
    uVar7 = DAT_00fd14;
    DAT_00fd14 = uVar7 | 8;
    uVar7 = DAT_00fd14;
    DAT_00fd14 = uVar7 | 0x10;
    crank_phase_sum = 0;
    bVar1 = crank_phase_test_flags_a;
    if (((bVar1 & 0x40) == 0) &&
       ((((crank_phase_opts & 2) == 0 && ((crank_phase_opts & 4) == 0)) ||
        (uVar7 = out_dash_src_flag, (uVar7 & 0x80) != 0)))) {
      bVar1 = crank_phase_test_flags_b;
      crank_phase_test_flags_b = bVar1 & 0xf7;
      bVar1 = crank_phase_test_flags_b;
      crank_phase_test_flags_b = bVar1 | 4;
    }
    else {
      bVar1 = crank_phase_test_flags_b;
      crank_phase_test_flags_b = bVar1 | 8;
      bVar1 = crank_phase_test_flags_b;
      crank_phase_test_flags_b = bVar1 & 0xfb;
    }
    bVar1 = crank_phase_test_flags_b;
    if (((bVar1 & 4) == 0) || (bVar1 = sens_coolant, crank_phase_idle_cold_temp <= bVar1)) {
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
LAB_124cd4:
    uVar7 = CONCAT11((char)((ushort)uVar9 >> 8),crank_phase_opts) & 0xff02;
    if ((crank_phase_opts & 2) != 0) {
      return uVar7;
    }
    bVar1 = crank_phase_retry_pl;
    uVar7 = CONCAT11((char)(uVar7 >> 8),bVar1);
    if (bVar1 < crank_phase_max_retry_pl) {
      return uVar7;
    }
    if ((crank_phase_opts & 4) == 0) {
      bVar1 = crank_phase_test_flags_a;
      crank_phase_test_flags_a = bVar1 & 0x7f;
      crank_phase_event_cnt = 0;
      crank_phase_sum = 0;
      crank_phase_test_state = 0x90;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 | 0x800;
      return 0x90;
    }
    return uVar7;
  }
  if (uVar7 == 0x20) {
    bVar1 = crank_phase_test_flags_a;
    if ((((bVar1 & 0x80) == 0) && ((crank_phase_opts & 2) == 0)) &&
       (uVar7 = DAT_00fd14, (uVar7 & 0x80) == 0)) {
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xfff7;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xffef;
      crank_phase_event_cnt = 0;
      crank_phase_test_state = 0x10;
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 8) == 0) {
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
    bVar1 = crank_phase_test_flags_b;
    if ((bVar1 & 8) == 0) {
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
    bVar1 = crank_phase_test_flags_a;
    if ((((bVar1 & 0x80) == 0) && ((crank_phase_opts & 2) == 0)) &&
       (uVar7 = DAT_00fd14, (uVar7 & 0x80) == 0)) {
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xfff7;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xffef;
      crank_phase_sum = 0;
      crank_phase_event_cnt = 0;
      crank_phase_test_state = 0x10;
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 8) == 0) {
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
    uVar7 = DAT_00fd14;
    DAT_00fd14 = uVar7 & 0xffef;
    uVar7 = DAT_00fd14;
    DAT_00fd14 = uVar7 | 0x20;
    crank_phase_test_state = 0x40;
    bVar1 = crank_phase_test_flags_b;
    if (((bVar1 & 4) == 0) || (bVar1 = sens_coolant, crank_phase_idle_cold_temp <= bVar1)) {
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
    bVar1 = crank_phase_test_flags_a;
    if ((((bVar1 & 0x80) == 0) && ((crank_phase_opts & 2) == 0)) &&
       (uVar7 = DAT_00fd14, (uVar7 & 0x80) == 0)) {
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xfff7;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xffdf;
      crank_phase_sum = 0;
      crank_phase_event_cnt = 0;
      crank_phase_test_state = 0x10;
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 8) == 0) {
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
    bVar1 = crank_phase_test_flags_b;
    if ((bVar1 & 8) == 0) {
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
    bVar1 = crank_phase_test_flags_a;
    if ((((bVar1 & 0x80) == 0) && ((crank_phase_opts & 2) == 0)) &&
       (uVar7 = DAT_00fd14, (uVar7 & 0x80) == 0)) {
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xfff7;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xffdf;
      crank_phase_sum = 0;
      crank_phase_event_cnt = 0;
      crank_phase_test_state = 0x10;
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 8) == 0) {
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
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xfff7;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xffdf;
      crank_phase_test_state = 0x60;
      return 0x60;
    }
    return (ushort)bVar1;
  }
  if (uVar7 != 0x60) {
    if (uVar7 == 0x70) {
      uVar7 = DAT_00fd14;
      if ((uVar7 & 0x40) != 0) {
        return 0x70;
      }
      if (((crank_phase_opts & 0x10) != 0) && (DAT_108060 != '\0')) {
        uVar7 = DAT_00fd62;
        DAT_00fd62 = uVar7 | 0x8000;
        uVar7 = out_dash_flags;
        out_dash_flags = uVar7 | 1;
        uVar7 = DAT_00fd54;
        DAT_00fd54 = uVar7 | 0x100;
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
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 | 0x100;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xff7f;
      return 0x80;
    }
    if (uVar7 != 0x80) {
      if (uVar7 != 0x90) {
        return uVar7;
      }
      if (((((crank_phase_opts & 2) == 0) || ((crank_phase_opts & 0x40) != 0)) &&
          (((crank_phase_opts & 2) != 0 || ((crank_phase_opts & 4) == 0)))) &&
         (uVar7 = DAT_00fd14, (uVar7 & 0x80) == 0)) {
        bVar1 = crank_phase_test_flags_b;
        if ((bVar1 & 4) == 0) {
          return bVar1 & 0xff04;
        }
        if ((crank_phase_opts & 0x40) != 0) {
          return crank_phase_opts & 0xff40;
        }
      }
      bVar1 = crank_phase_test_flags_a;
      crank_phase_test_flags_a = bVar1 & 0x7f;
      bVar1 = crank_phase_test_flags_a;
      crank_phase_test_flags_a = bVar1 & 0xef;
      crank_phase_retry_pl = 0;
      crank_phase_retry_idle = 0;
      crank_phase_test_state = 0x10;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 & 0xf7ff;
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 4) == 0) {
        uVar7 = immo_status_word;
        immo_status_word = uVar7 & 0xfffe;
        return 0;
      }
      return (ushort)(bVar1 & 4);
    }
    if ((ac_option_bits & 0x10) == 0) {
      return ac_option_bits & 0xff10;
    }
    if ((((crank_phase_opts & 2) == 0) || ((crank_phase_opts & 0x40) != 0)) &&
       ((((crank_phase_opts & 2) != 0 || ((crank_phase_opts & 4) == 0)) &&
        (uVar7 = DAT_00fd14, (uVar7 & 0x80) == 0)))) {
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 4) == 0) {
        return bVar1 & 0xff04;
      }
      if ((crank_phase_opts & 0x40) != 0) {
        return crank_phase_opts & 0xff40;
      }
    }
    bVar1 = crank_phase_test_flags_b;
    if ((bVar1 & 4) == 0) {
      uVar7 = immo_status_word;
      immo_status_word = uVar7 & 0xfffe;
    }
    crank_phase_test_state = 0x10;
    uVar7 = DAT_00fd14;
    DAT_00fd14 = uVar7 & 0xfeff;
    bVar1 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar1 & 0x7f;
    bVar1 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar1 & 0xef;
    crank_phase_retry_pl = 0;
    crank_phase_retry_idle = 0;
    return (ushort)(bVar1 & 0xef);
  }
  bVar1 = crank_phase_test_flags_b;
  if ((((bVar1 & 8) == 0) || (sVar8 = crank_phase_sum, crank_phase_wrong_thr_pl <= sVar8)) &&
     ((bVar1 = crank_phase_test_flags_b, (bVar1 & 4) == 0 ||
      (sVar8 = crank_phase_sum, crank_phase_wrong_thr_idle <= sVar8)))) {
    bVar1 = crank_phase_test_flags_b;
    if ((((bVar1 & 8) == 0) || (sVar8 = crank_phase_sum, crank_phase_confirm_thr_pl < sVar8)) &&
       ((bVar1 = crank_phase_test_flags_b, (bVar1 & 4) == 0 ||
        (sVar8 = crank_phase_sum, crank_phase_confirm_thr_idle < sVar8)))) {
      uVar7 = immo_status_word;
      immo_status_word = uVar7 | 1;
      crank_phase_test_state = 0x80;
      uVar7 = DAT_00fd14;
      DAT_00fd14 = uVar7 | 0x100;
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 8) == 0) {
        if ((crank_phase_opts & 0x80) == 0) {
          uVar9 = DAT_00fd62;
          uVar9 = DAT_00fd62;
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
          bVar1 = crank_phase_test_flags_b;
          crank_phase_test_flags_b = bVar1 | 1;
          uVar6 = crank_phase_test_flags_b;
          uVar9 = crank_phase_cnt_idle_ok;
          uVar10 = lib_add_u16_sat(uVar9,1);
          crank_phase_cnt_idle_ok = uVar10;
        }
      }
      else if ((crank_phase_opts & 0x80) == 0) {
        uVar9 = DAT_00fd62;
        uVar9 = DAT_00fd62;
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
        uVar7 = DAT_00fd14;
        if ((uVar7 & 0x400) == 0) {
          uVar9 = crank_phase_cnt_pl_ok;
          uVar10 = lib_add_u16_sat(uVar9,1);
          crank_phase_cnt_pl_ok = uVar10;
        }
        else {
          bVar1 = crank_phase_test_flags_b;
          if ((bVar1 & 1) == 0) {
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
      bVar1 = crank_phase_test_flags_a;
      crank_phase_test_flags_a = bVar1 & 0x7f;
      bVar1 = crank_phase_test_flags_a;
      crank_phase_test_flags_a = bVar1 & 0xef;
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 8) == 0) {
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
      uVar7 = DAT_00fd14;
      if (((uVar7 & 0x80) == 0) && ((crank_phase_opts & 2) == 0)) {
        uVar10 = 0x10;
        crank_phase_test_state = 0x10;
      }
      else {
        uVar10 = 0x90;
        crank_phase_test_state = 0x90;
        uVar7 = DAT_00fd14;
        DAT_00fd14 = uVar7 | 0x800;
      }
    }
    uVar7 = DAT_00fd14;
    DAT_00fd14 = uVar7 & 0xff7f;
    return uVar10;
  }
  bVar1 = eng_speed_rpm32;
  uVar7 = CONCAT11((char)((ushort)sVar8 >> 8),bVar1);
  if (((crank_phase_min_rpm32 < bVar1) || (bVar1 = sens_map, crank_phase_min_map < bVar1)) ||
     (bVar1 = crank_phase_test_flags_b, (bVar1 & 4) != 0)) {
    uVar7 = inj_eff_pw;
    uVar10 = crank_t180;
    if ((uVar7 < uVar10) &&
       ((uVar10 = diag_monitor_enable_flags, (uVar10 & 8) == 0 ||
        ((uVar10 = DAT_00fd34, (uVar10 & 0x10) == 0 && (uVar10 = DAT_00fd34, (uVar10 & 8) == 0))))))
    goto LAB_125020;
  }
  uVar10 = DAT_00fd14;
  if (((uVar10 & 0x80) == 0) &&
     ((((crank_phase_opts & 2) == 0 && ((crank_phase_opts & 0x10) != 0)) && (DAT_108060 != '\0'))))
  {
    return CONCAT11((char)(uVar7 >> 8),DAT_108060);
  }
LAB_125020:
  crank_phase_test_state = 0x70;
  bVar1 = crank_phase_test_flags_b;
  if ((bVar1 & 8) == 0) {
    if ((crank_phase_opts & 0x80) == 0) {
      uVar9 = DAT_00fd62;
      uVar9 = DAT_00fd62;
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
      bVar1 = crank_phase_test_flags_b;
      crank_phase_test_flags_b = bVar1 | 1;
      uVar6 = crank_phase_test_flags_b;
      uVar9 = crank_phase_cnt_idle_wrong;
      uVar9 = lib_add_u16_sat(uVar9,1);
      crank_phase_cnt_idle_wrong = uVar9;
    }
  }
  else if ((crank_phase_opts & 0x80) == 0) {
    uVar9 = DAT_00fd62;
    uVar9 = DAT_00fd62;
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
    uVar7 = DAT_00fd14;
    if ((uVar7 & 0x400) == 0) {
      uVar9 = crank_phase_cnt_pl_wrong;
      uVar9 = lib_add_u16_sat(uVar9,1);
      crank_phase_cnt_pl_wrong = uVar9;
    }
    else {
      bVar1 = crank_phase_test_flags_b;
      if ((bVar1 & 1) == 0) {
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
  uVar7 = CONCAT11((char)((ushort)uVar9 >> 8),crank_phase_opts) & 0xff10;
  if (((crank_phase_opts & 0x10) != 0) &&
     (uVar7 = CONCAT11((char)(uVar7 >> 8),DAT_108060), DAT_108060 != '\0')) {
    uVar10 = DAT_00fd14;
    DAT_00fd14 = uVar10 | 0x40;
  }
  return uVar7;
}



//////// crank_phase_test_init @ 1253b4  size 48
// callers: 12c5e8

/* [high/b19] init-list2 hook: reset test, count phase-in-doubt start E6F0 */

void crank_phase_test_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  crank_phase_test_reset();
  uVar2 = ff_capture_flags;
  if (((((uVar2 & 0x100) == 0) && (uVar2 = fuel_cut_flags, (uVar2 & 1) == 0)) &&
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



//////// crank_phase_test_keyon @ 1253e4  size 10
// callers: 12c3ca

/* [high/b19] key-on hook: reset test + refresh option mirrors */

void crank_phase_test_keyon(void)

{
  crank_phase_test_reset();
  diag_option_mirror_update();
  return;
}



//////// crank_phase_stats_clear @ 1253ee  size 64
// callers: 12c6a6 1389f6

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



//////// diag_option_mirror_update @ 12542e  size 58
// callers: 1253e4 13959a

/* [high/b19] build diag option-status bytes E0A3/E0A4 from cal */

byte diag_option_mirror_update(void)

{
  if (DAT_108060 == '\0') {
    diag_option_status0 = sens_opt_byte_13d;
  }
  else {
    diag_option_status0 = sens_opt_byte_13d | 0x40;
  }
  if (sync_nocam_phase_enable == 0) {
    diag_option_status1 = ac_option_bits;
    return ac_option_bits;
  }
  diag_option_status1 = ac_option_bits | 8;
  return sync_nocam_phase_enable;
}



//////// crank_phase_test_reset @ 125468  size 242
// callers: 1247de 1253e4 1253b4

/* [high/b19] put phase test back to initial state (state 0x10) */

undefined1 crank_phase_test_reset(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  crank_phase_ref_map = 0;
  crank_phase_ref_adv = 0;
  crank_phase_ref_rpm32 = 0;
  crank_phase_ref_pw = 0;
  crank_phase_acc_ref = 0;
  bVar1 = crank_phase_test_flags_a;
  crank_phase_test_flags_a = bVar1 & 0xf7;
  bVar1 = crank_phase_test_flags_a;
  crank_phase_test_flags_a = bVar1 & 0xfb;
  crank_phase_test_flags_a = bVar1 & 0xf9;
  crank_phase_test_flags_a = bVar1 & 0xf8;
  bVar2 = crank_phase_test_flags_b;
  crank_phase_test_flags_b = bVar2 & 0x7f;
  bVar2 = crank_phase_test_flags_b;
  crank_phase_test_flags_b = bVar2 & 0xdf;
  crank_phase_test_flags_b = bVar2 & 0x9f;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 & 0xfff7;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 & 0xffef;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 & 0xffdf;
  uVar4 = immo_status_word;
  immo_status_word = uVar4 & 0xfffe;
  crank_phase_test_flags_a = bVar1 & 0x78;
  crank_phase_test_flags_a = bVar1 & 0x58;
  crank_phase_test_flags_a = bVar1 & 0x18;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 & 0xfdff;
  crank_phase_test_flags_b = bVar2 & 0x97;
  crank_phase_test_flags_b = bVar2 & 0x93;
  crank_phase_test_flags_a = bVar1 & 8;
  crank_phase_test_state = 0x10;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 & 0xfeff;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 & 0xf7ff;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 & 0xff7f;
  crank_phase_sum = 0;
  crank_phase_event_cnt = 0;
  crank_phase_retry_pl = 0;
  crank_phase_retry_idle = 0;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 & 0xffbf;
  crank_phase_test_flags_b = bVar2 & 0x92;
  crank_phase_inj_base = 0;
  crank_phase_inj_ramp = 0;
  inj_phase_teeth = 0;
  uVar4 = ff_capture_flags;
  if (((((uVar4 & 0x100) == 0) && (uVar4 = fuel_cut_flags, (uVar4 & 1) == 0)) &&
      (uVar4 = ff_capture_flags, (uVar4 & 0x200) == 0)) &&
     (uVar4 = ff_capture_flags, (uVar4 & 0x40) == 0)) {
    bVar1 = crank_phase_test_flags_b;
    crank_phase_test_flags_b = bVar1 & 0xef;
    uVar3 = crank_phase_test_flags_b;
    uVar4 = DAT_00fd14;
    DAT_00fd14 = uVar4 & 0xfbff;
    return uVar3;
  }
  bVar1 = crank_phase_test_flags_b;
  crank_phase_test_flags_b = bVar1 | 0x10;
  uVar3 = crank_phase_test_flags_b;
  uVar4 = DAT_00fd14;
  DAT_00fd14 = uVar4 | 0x400;
  return uVar3;
}



//////// crank_phase_test_conditions @ 12555a  size 912
// callers: 1247de

/* [med/b19] per-event: compute enable/part-load/idle steady flags FD18 */

undefined2 crank_phase_test_conditions(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined1 uVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  short sVar12;
  ushort uVar13;
  
  uVar6 = crank_phase_event_cnt;
  uVar6 = lib_sub_u8_floor0(uVar6,1);
  crank_phase_event_cnt = uVar6;
  uVar3 = lam_factor_mean;
  bVar7 = (byte)((ushort)uVar3 >> 8);
  uVar2 = inj_eff_pw;
  uVar6 = crank_phase_ref_pw;
  uVar9 = lib_mul_u8_q8(uVar6,crank_phase_dpw_frac);
  uVar6 = sens_map;
  bVar8 = load_baro_inv;
  uVar10 = lib_add_u8_sat(uVar6,(ushort)bVar8 * (ushort)crank_phase_map_comp_gain >> 8);
  crank_phase_map_comp = (char)uVar10;
  uVar13 = DAT_00fd40;
  uVar11 = uVar10;
  if ((((((uVar13 & 0x1000) == 0) && (uVar13 = DAT_00fd40, (uVar13 & 0x2000) == 0)) &&
       ((uVar13 = diag_monitor_enable_flags, (uVar13 & 8) == 0 ||
        ((uVar13 = DAT_00fd34, (uVar13 & 0x10) == 0 && (uVar13 = DAT_00fd34, (uVar13 & 8) == 0))))))
      && ((uVar13 = DAT_00fd48, (uVar13 & 1) != 0 &&
          ((((uVar13 = DAT_00fd16, (uVar13 & 0x4000) == 0 &&
             (uVar13 = DAT_00fd16, (uVar13 & 0x8000) != 0)) &&
            (uVar13 = DAT_00fd1e, (uVar13 & 0x40) == 0)) &&
           ((uVar13 = DAT_00fd2a, (uVar13 & 0x40) == 0 &&
            (uVar13 = sys_mode_fd1e, (uVar13 & 8) == 0)))))))) &&
     (uVar13 = DAT_00fd14, (uVar13 & 0x80) == 0)) {
    uVar11 = 0;
    uVar13 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar3 = DAT_00fd6e;
    uVar13 = PSW;
    if ((bool)(((byte)((ushort)uVar3 >> 8) & 0x20) >> 5 ^ (byte)((uVar13 & 0x40) >> 6)))
    goto LAB_1256ac;
    uVar11 = 0;
    uVar13 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar3 = eng_throttle_flags;
    uVar13 = PSW;
    if ((bool)((byte)((ushort)uVar3 >> 0xf) ^ (byte)((uVar13 & 0x40) >> 6))) goto LAB_1256ac;
    uVar11 = 0;
    uVar13 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar3 = DAT_00fd6e;
    uVar13 = PSW;
    if ((bool)(((byte)((ushort)uVar3 >> 8) & 4) >> 2 ^ (byte)((uVar13 & 0x40) >> 6)))
    goto LAB_1256ac;
    uVar11 = 0;
    uVar13 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar3 = diag_lamp_status;
    uVar13 = PSW;
    if ((bool)(((byte)((ushort)uVar3 >> 8) & 0x20) >> 5 ^ (byte)((uVar13 & 0x40) >> 6)))
    goto LAB_1256ac;
    uVar11 = 0;
    uVar13 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar3 = diag_lamp_status;
    uVar13 = PSW;
    if ((((bool)(((byte)((ushort)uVar3 >> 8) & 0x10) >> 4 ^ (byte)((uVar13 & 0x40) >> 6))) ||
        (uVar13 = DAT_00fd4c, (uVar13 & 0x40) != 0)) ||
       ((uVar13 = DAT_00fd8e, (uVar13 & 0x80) != 0 ||
        (((((uVar13 = DAT_00fd8e, (uVar13 & 0x20) != 0 ||
            (uVar13 = DAT_00fd8e, (uVar13 & 0x10) != 0)) ||
           (uVar13 = DAT_00fd8e, (uVar13 & 0x40) != 0)) ||
          ((uVar13 = DAT_00fd8e, (uVar13 & 8) != 0 || (uVar13 = DAT_00fd8e, (uVar13 & 4) != 0)))) ||
         (uVar13 = DAT_00fd3c, (uVar13 & 0x2000) != 0)))))) goto LAB_1256ac;
    uVar11 = 0;
    uVar13 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar13 = immo_status_word;
    uVar5 = PSW;
    if ((bool)((byte)((uVar13 & 0x80) >> 7) ^ (byte)((uVar5 & 0x40) >> 6))) goto LAB_1256ac;
    uVar13 = PSW;
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar11 = 0;
    uVar5 = PSW;
    uVar13 = DAT_00fd10;
    DAT_00fd10 = uVar13 & 0xfffe | (uVar5 & 0x40) >> 6;
    uVar13 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar13 & 8) >> 3 ^ 1) << 6;
    uVar3 = DAT_00fd10;
    uVar13 = PSW;
    if (((bool)((byte)uVar3 & 1 ^ (byte)((uVar13 & 0x40) >> 6))) ||
       (uVar13 = DAT_00fd20, (uVar13 & 0x400) != 0)) goto LAB_1256ac;
    bVar8 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar8 | 0x20;
    uVar13 = 0;
  }
  else {
LAB_1256ac:
    bVar8 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar8 & 0xdf;
    bVar8 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar8 & 0xbf;
    uVar13 = DAT_00fd14;
    DAT_00fd14 = uVar13 & 0xfdff;
    uVar13 = CONCAT11((char)(uVar11 >> 8),bVar8) & 0xff3f;
    crank_phase_test_flags_a = (char)uVar13;
  }
  bVar8 = crank_phase_test_flags_a;
  uVar11 = (uVar13 >> 8) << 8;
  if (((bVar8 & 0x20) == 0) ||
     ((uVar11 = immo_status_word, (uVar11 & 0x80) == 0 &&
      (uVar11 = (uVar13 >> 8) << 8, (ign_knk_opts & 0x10) == 0)))) {
LAB_125804:
    bVar8 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar8 & 0xbf;
    bVar8 = (byte)(uVar11 >> 8);
  }
  else {
    bVar8 = sens_coolant;
    uVar11 = CONCAT11((char)(uVar13 >> 8),bVar8);
    if (bVar8 < crank_phase_cond_min_coolant) goto LAB_125804;
    uVar6 = sens_map;
    bVar8 = load_baro_inv;
    uVar11 = lib_add_u8_sat(uVar6,(ushort)bVar8 * (ushort)crank_phase_baro_num >> 8);
    if ((byte)uVar11 < crank_phase_map_lo) goto LAB_125804;
    uVar6 = sens_map;
    bVar8 = load_baro_inv;
    uVar11 = lib_add_u8_sat(uVar6,(ushort)bVar8 * (ushort)crank_phase_baro_den >> 8);
    if (crank_phase_map_hi < (byte)uVar11) goto LAB_125804;
    bVar8 = eng_speed_rpm32;
    uVar11 = CONCAT11((char)(uVar11 >> 8),bVar8);
    if ((((bVar8 < crank_phase_rpm32_lo) || (crank_phase_rpm32_hi < bVar8)) ||
        ((bVar8 = vss_nv_ratio, crank_phase_vss_max < bVar8 &&
         (uVar13 = diag_fault_flags, (uVar13 & 0x80) == 0)))) ||
       ((bVar7 < DAT_108115 || (crank_phase_lam_hi < bVar7)))) goto LAB_125804;
    uVar11 = lam_factor;
    uVar11 = uVar11 >> 8;
    if (uVar11 < crank_phase_lam_min) goto LAB_125804;
    uVar6 = crank_phase_ref_map;
    uVar1 = sens_map;
    bVar8 = lib_absdiff_u8(uVar6,uVar1);
    uVar11 = lib_interp1d_u8_equidistant(0x128,0x5dac,uVar10 & 0xff);
    if ((byte)uVar11 < bVar8) goto LAB_125804;
    uVar6 = crank_phase_ref_rpm32;
    uVar1 = eng_speed_rpm32;
    uVar11 = lib_absdiff_u8(uVar6,uVar1);
    if (crank_phase_drpm_max < (byte)uVar11) goto LAB_125804;
    uVar6 = crank_phase_ref_pw;
    uVar11 = lib_absdiff_u8(uVar2 >> 8,uVar6);
    uVar11 = uVar11 & 0xff;
    if ((uVar9 & 0xff) < uVar11) goto LAB_125804;
    uVar1 = crank_phase_cyl_adv;
    uVar6 = crank_phase_ref_adv;
    uVar11 = lib_absdiff_u8(uVar1,uVar6);
    if (crank_phase_dadv_max < (byte)uVar11) goto LAB_125804;
    uVar4 = crank_accel_180;
    uVar3 = crank_phase_acc_ref;
    sVar12 = lib_sub_s16_sat(uVar4,uVar3);
    if (sVar12 < 0) {
      uVar4 = crank_accel_180;
      uVar3 = crank_phase_acc_ref;
      sVar12 = lib_sub_s16_sat(uVar4,uVar3);
      uVar11 = -sVar12;
    }
    else {
      uVar4 = crank_accel_180;
      uVar3 = crank_phase_acc_ref;
      uVar11 = lib_sub_s16_sat(uVar4,uVar3);
    }
    if (crank_phase_dacc_max < uVar11) goto LAB_125804;
    bVar8 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar8 | 0x40;
    bVar8 = (byte)(uVar11 >> 8);
    uVar2 = DAT_00fd14;
    DAT_00fd14 = uVar2 & 0xfdff;
  }
  bVar7 = crank_phase_test_flags_a;
  uVar2 = (ushort)bVar8;
  uVar13 = uVar2 << 8;
  if ((((bVar7 & 0x20) != 0) && (uVar11 = fuel_start_flags, (uVar11 & 1) == 0)) &&
     ((((bVar8 = crank_phase_test_flags_b, (bVar8 & 0x10) != 0 ||
        (uVar13 = uVar2 << 8, (ign_knk_opts & 0x20) != 0)) ||
       (((uVar11 = DAT_00fd8e, (uVar11 & 0x8000) != 0 ||
         (uVar11 = DAT_00fddc, (uVar11 & 0x8000) != 0)) &&
        (uVar13 = uVar2 << 8, (ign_knk_opts & 8) != 0)))) &&
      (uVar13 = fuel_afterstart, uVar13 <= crank_phase_afterstart_max)))) {
    bVar8 = sens_coolant;
    uVar13 = CONCAT11((char)(uVar13 >> 8),bVar8);
    if ((crank_phase_idle_coolant_lo < bVar8) && (bVar8 <= crank_phase_idle_coolant_hi)) {
      uVar6 = idle_target_rpm32;
      uVar13 = lib_add_u8_sat(uVar6,crank_phase_idle_rpm_tol);
      bVar8 = eng_speed_rpm32;
      bVar7 = eng_speed_rpm32;
      if ((byte)uVar13 != bVar7 && bVar8 <= (byte)uVar13) {
        uVar6 = idle_target_rpm32;
        uVar13 = lib_sub_u8_floor0(uVar6,crank_phase_idle_rpm_tol);
        bVar8 = eng_speed_rpm32;
        if ((((byte)uVar13 < bVar8) && (uVar2 = DAT_00fd4a, (uVar2 & 0x800) == 0)) &&
           ((uVar2 = DAT_00fd8c, (uVar2 & 0x80) == 0 &&
            (((uVar2 = DAT_00fd1e, (uVar2 & 0x20) == 0 &&
              (uVar2 = ff_capture_flags, (uVar2 & 0x2000) == 0)) &&
             (uVar2 = out_dash_src_flag, (uVar2 & 0x80) != 0)))))) {
          uVar2 = DAT_00fd14;
          DAT_00fd14 = uVar2 | 0x200;
          bVar8 = crank_phase_test_flags_a;
          crank_phase_test_flags_a = bVar8 & 0xbf;
          uVar6 = (undefined1)(uVar13 >> 8);
          goto LAB_1258b8;
        }
      }
    }
  }
  uVar6 = (undefined1)(uVar13 >> 8);
  uVar2 = DAT_00fd14;
  DAT_00fd14 = uVar2 & 0xfdff;
LAB_1258b8:
  uVar2 = DAT_00fd14;
  if (((uVar2 & 0x200) == 0) && (bVar8 = crank_phase_test_flags_a, (bVar8 & 0x40) == 0)) {
    bVar8 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar8 & 0x7f;
    uVar1 = crank_phase_test_flags_a;
  }
  else {
    bVar8 = crank_phase_test_flags_a;
    crank_phase_test_flags_a = bVar8 | 0x80;
    uVar1 = crank_phase_test_flags_a;
  }
  return CONCAT11(uVar6,uVar1);
}



//////// crank_phase_acc_add @ 1258ea  size 20
// callers: 1247de

/* [high/b19] E310 = sat16(E310 + r12) signed */

void crank_phase_acc_add(undefined2 param_1)

{
  undefined2 uVar1;
  
  uVar1 = crank_phase_sum;
  uVar1 = lib_add_s16_sat(uVar1,param_1);
  crank_phase_sum = uVar1;
  return;
}



//////// crank_phase_acc_sub @ 1258fe  size 20
// callers: 1247de

/* [high/b19] E310 = sat16(E310 - r12) signed */

void crank_phase_acc_sub(undefined2 param_1)

{
  undefined2 uVar1;
  
  uVar1 = crank_phase_sum;
  uVar1 = lib_sub_s16_sat(uVar1,param_1);
  crank_phase_sum = uVar1;
  return;
}



//////// fan_init @ 125912  size 6
// callers: 12c516

/* [high/b19] init-list1 hook: calls fan_reset */

void fan_init(void)

{
  fan_reset();
  return;
}



//////// lamp_coolant_keyon @ 125918  size 42
// callers: 12c3ca

/* [high/b19] key-on bulb check of coolant over-temp warning lamp */

void lamp_coolant_keyon(void)

{
  ushort uVar1;
  
  if ((cfg_opt_013b & 0x80) == 0) {
    cksum_req_end._0_1_ = 0;
    uVar1 = diag_lamp_status;
    diag_lamp_status = uVar1 & 0xfdff;
  }
  else {
    cksum_req_end._0_1_ = lamp_coolant_bulbcheck_time;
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



//////// fan_keyoff_hold @ 125942  size 14
// callers: 12c4ac

/* [high/b19] key-off: request ECU power hold for fan after-run */

void fan_keyoff_hold(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd16;
  if ((uVar1 & 1) == 0) {
    diag_event_counter_bump(2);
    uVar1 = DAT_00fd16;
    DAT_00fd16 = uVar1 | 1;
  }
  return;
}



//////// fan_afterrun_flag_clear @ 125950  size 4
// callers: 138da6

/* [high/b19] clear FDD2.4 fan-after-run-started flag */

void fan_afterrun_flag_clear(void)

{
  ushort uVar1;
  
  uVar1 = ff_capture_flags;
  ff_capture_flags = uVar1 & 0xffef;
  return;
}



//////// fan_control @ 125954  size 814
// callers: 139560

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
    uVar8 = immo_comm_flags;
    if ((((uVar8 & 0x8000) == 0) &&
        ((bVar1 = sens_coolant, DAT_108158 <= bVar1 || (uVar8 = DAT_00fd8c, (uVar8 & 0x800) != 0))))
       && (cVar2 = fan_afterrun_window, cVar2 != '\0')) {
      bVar1 = sens_coolant;
      if ((fan_afterrun_on <= bVar1) || (uVar8 = DAT_00fd8c, (uVar8 & 0x800) != 0)) {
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
    uVar8 = sys_mode_fd1e;
    if ((uVar8 & 1) == 0) {
      uVar8 = immo_comm_flags;
      if (((uVar8 & 0x8000) == 0) && (uVar8 = DAT_00fd16, (uVar8 & 2) != 0)) {
        bVar6 = lib_sub_u8_floor0(fan_afterrun_on,fan_afterrun_hyst);
        bVar1 = sens_coolant;
        bVar7 = sens_coolant;
        if ((bVar6 == bVar7 || bVar6 < bVar1) || (uVar8 = DAT_00fd8c, (uVar8 & 0x800) != 0)) {
          uVar8 = diag_lamp_status;
          diag_lamp_status = uVar8 | 0x2000;
          fan_state = 0x40;
        }
        else {
          fan_state = 0x10;
        }
      }
    }
    else if (((cfg_opt_013b & 0x80) == 0) ||
            (((bVar1 = sens_coolant, bVar1 < fan_coolant_on &&
              (uVar8 = DAT_00fd8c, (uVar8 & 0x800) == 0)) && (uVar8 = DAT_00fd10, (uVar8 & 8) == 0))
            )) {
      uVar8 = DAT_00fd14;
      DAT_00fd14 = uVar8 & 0xdfff;
      fan_state = 0x30;
    }
    else {
      fan_on_delay_timer = fan_low_on_delay;
      uVar8 = DAT_00fd14;
      DAT_00fd14 = uVar8 | 0x4000;
      fan_switchon_startup_timer = DAT_108168;
      fan_state = 0x60;
    }
  }
  else if (sVar3 == 0x30) {
    uVar8 = immo_comm_flags;
    if ((uVar8 & 0x8000) == 0) {
      fan_afterrun_start();
    }
    else {
      bVar1 = sens_coolant;
      if ((((fan_coolant_on <= bVar1) || (uVar8 = DAT_00fd8c, (uVar8 & 0x800) != 0)) ||
          (uVar8 = DAT_00fd10, (uVar8 & 8) != 0)) && ((cfg_opt_013b & 0x80) != 0)) {
        fan_on_delay_timer = fan_low_on_delay;
        uVar8 = DAT_00fd14;
        DAT_00fd14 = uVar8 | 0x4000;
        fan_switchon_startup_timer = DAT_108168;
        fan_state = 0x60;
      }
    }
  }
  else if (sVar3 == 0x50) {
    uVar8 = immo_comm_flags;
    if ((uVar8 & 0x8000) == 0) {
      fan_afterrun_start();
      uVar8 = DAT_00fd14;
      DAT_00fd14 = uVar8 & 0x7fff;
      uVar8 = DAT_00fd14;
      DAT_00fd14 = uVar8 & 0xbfff;
    }
    else {
      bVar6 = lib_sub_u8_floor0(fan_coolant_on,DAT_108155);
      bVar1 = sens_coolant;
      bVar7 = sens_coolant;
      if (((bVar6 != bVar7 && bVar1 <= bVar6) && (uVar8 = DAT_00fd8c, (uVar8 & 0x800) == 0)) &&
         (uVar8 = DAT_00fd10, (uVar8 & 8) == 0)) {
        fan_on_delay_timer = fan_low_off_delay;
        fan_state = 0x70;
        uVar8 = DAT_00fd14;
        DAT_00fd14 = uVar8 & 0x7fff;
        uVar8 = DAT_00fd14;
        DAT_00fd14 = uVar8 & 0xbfff;
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 & 0xefff;
      }
    }
  }
  else if (sVar3 == 0x40) {
    uVar8 = immo_comm_flags;
    if (((uVar8 & 0x8000) != 0) ||
       (((bVar1 = sens_coolant, bVar1 < fan_coolant_off &&
         (uVar8 = DAT_00fd8c, (uVar8 & 0x800) == 0)) || (cVar2 = fan_afterrun_timer, cVar2 == '\0'))
       )) {
      uVar8 = diag_lamp_status;
      diag_lamp_status = uVar8 & 0xdfff;
      fan_state = 0x20;
    }
  }
  else if (sVar3 == 0x60) {
    uVar8 = immo_comm_flags;
    if ((uVar8 & 0x8000) == 0) {
      fan_afterrun_start();
      uVar8 = DAT_00fd14;
      DAT_00fd14 = uVar8 & 0xbfff;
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
    uVar8 = immo_comm_flags;
    if ((uVar8 & 0x8000) == 0) {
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
      uVar8 = DAT_00fd16;
      if ((uVar8 & 1) != 0) {
        diag_event_counter_bump(3);
        uVar8 = DAT_00fd16;
        DAT_00fd16 = uVar8 & 0xfffe;
      }
    }
    else if (sVar3 == 0x30) {
      uVar8 = eng_throttle_flags;
      if (((uVar8 & 0x80) != 0) && (uVar8 = fuel_cut_flags, (uVar8 & 2) == 0)) {
        uVar8 = ff_capture_flags;
        ff_capture_flags = uVar8 & 0xffef;
      }
    }
    else if (sVar3 == 0x50) {
      uVar8 = eng_throttle_flags;
      if (((uVar8 & 0x80) != 0) && (uVar8 = fuel_cut_flags, (uVar8 & 2) == 0)) {
        uVar8 = ff_capture_flags;
        ff_capture_flags = uVar8 & 0xffef;
      }
      bVar7 = lib_add_u8_sat(fan_coolant_on,DAT_10815d);
      bVar1 = sens_coolant;
      if ((bVar7 < bVar1) || (uVar8 = DAT_00fd10, (uVar8 & 0x10) != 0)) {
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 | 0x1000;
        uVar8 = DAT_00fd14;
        DAT_00fd14 = uVar8 | 0x8000;
      }
      bVar7 = lib_add_u8_sat(fan_coolant_on,DAT_10815e);
      bVar1 = sens_coolant;
      if ((bVar1 <= bVar7) && (uVar8 = DAT_00fd10, (uVar8 & 0x10) == 0)) {
        uVar8 = diag_lamp_status;
        diag_lamp_status = uVar8 & 0xefff;
        uVar8 = DAT_00fd14;
        DAT_00fd14 = uVar8 & 0x7fff;
      }
      bVar7 = lib_add_u8_sat(fan_coolant_on,DAT_10815f);
      bVar1 = sens_coolant;
      if (bVar7 < bVar1) {
        uVar8 = DAT_00fd14;
        DAT_00fd14 = uVar8 | 0x2000;
      }
      bVar7 = lib_add_u8_sat(fan_coolant_on,DAT_108160);
      bVar1 = sens_coolant;
      if (bVar1 <= bVar7) {
        uVar8 = DAT_00fd14;
        DAT_00fd14 = uVar8 & 0xdfff;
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
  uVar8 = DAT_00fd14;
  if ((uVar8 & 0x4000) == 0) {
    uVar8 = 0;
  }
  else {
    uVar8 = DAT_00fd14;
    if ((uVar8 & 0x8000) == 0) {
      uVar8 = ff_capture_flags;
      if ((uVar8 & 1) == 0) {
        bVar1 = DAT_108165;
      }
      else {
        bVar1 = fan_idle_load_vals;
      }
      uVar8 = (ushort)bVar1;
      cVar2 = fan_switchon_startup_timer;
      if (cVar2 != '\0') {
        uVar8 = uVar8 + DAT_108167;
      }
    }
    else {
      uVar8 = ff_capture_flags;
      if ((uVar8 & 1) == 0) {
        uVar8 = (ushort)DAT_108166;
      }
      else {
        uVar8 = (ushort)DAT_108164;
      }
    }
  }
  fan_idle_load = uVar8 << 6;
  sVar3 = fan_state;
  if (sVar3 == 0x30) {
    uVar8 = DAT_00fd14;
    DAT_00fd14 = uVar8 | 0x1000;
  }
  else {
    uVar8 = DAT_00fd14;
    DAT_00fd14 = uVar8 & 0xefff;
  }
  uVar4 = DAT_00fd16;
  uVar5 = immo_comm_flags;
  uVar8 = DAT_00fd16;
  DAT_00fd16 = uVar8 & 0xfffd | (uVar5 >> 0xf) << 1;
  fan_output();
  return;
}



//////// lamp_coolant_logic @ 125c82  size 120
// callers: 1393f4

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
  if ((bVar6 < bVar2) && ((cfg_opt_013b & 0x80) != 0)) {
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 | 0x200;
  }
  bVar6 = lib_add_u8_sat(fan_coolant_on,lamp_coolant_off_offset);
  bVar2 = sens_coolant;
  if ((bVar2 <= bVar6) && (cVar1 = cksum_req_end._0_1_, cVar1 == '\0')) {
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 & 0xfdff;
  }
  if ((((cfg_opt_013b & 0x80) != 0) &&
      (((uVar3 = DAT_00fd7e, (uVar3 & 0x100) != 0 || (uVar3 = DAT_00fd7e, (uVar3 & 1) != 0)) ||
       (uVar3 = immo_comm_flags, (uVar3 & 8) != 0)))) && (uVar3 = DAT_00fdde, (uVar3 & 0x100) == 0))
  {
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 | 0x200;
  }
  uVar5 = diag_lamp_status;
  if ((bool)(((byte)((ushort)uVar5 >> 8) & 2 ^ (byte)((ushort)uVar4 >> 8) & 2) >> 1)) {
    fan_output();
  }
  bVar2 = eng_speed_rpm32;
  if (bVar2 < lamp_coolant_rpm_thr) {
    uVar3 = DAT_00fd80;
    DAT_00fd80 = uVar3 | 0x100;
  }
  else {
    uVar3 = DAT_00fd80;
    DAT_00fd80 = uVar3 & 0xfeff;
  }
  return;
}



//////// lamp_coolant_can_flag @ 125cfa  size 52
// callers: 12abaa

/* [high/b19] coolant over-temp hysteresis -> FD54.0 for CAN message */

void lamp_coolant_can_flag(void)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  
  bVar3 = lib_add_u8_sat(fan_coolant_on,lamp_coolant_on_offset);
  bVar1 = sens_coolant;
  if ((bVar3 < bVar1) && ((cfg_opt_013b & 0x80) != 0)) {
    uVar2 = can_status_flags;
    can_status_flags = uVar2 | 0x20;
  }
  bVar3 = lib_add_u8_sat(fan_coolant_on,lamp_coolant_off_offset);
  bVar1 = sens_coolant;
  if (bVar1 <= bVar3) {
    uVar2 = can_status_flags;
    can_status_flags = uVar2 & 0xffdf;
  }
  return;
}



//////// fan_afterrun_start @ 125d2e  size 82
// callers: 125954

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
  if ((bVar4 != bVar2 && bVar1 <= bVar4) && (uVar3 = DAT_00fd8c, (uVar3 & 0x800) == 0)) {
    fan_state = 0x10;
    fan_afterrun_window = fan_afterrun_monitor_time;
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 & 0xdfff;
    uVar3 = diag_lamp_status;
    diag_lamp_status = uVar3 & 0xefff;
    return;
  }
  uVar3 = DAT_00fd8c;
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



//////// fan_reset @ 125d80  size 34
// callers: 125954 125912

/* [high/b19] fan module reset: clear timers/state/requests */

void fan_reset(void)

{
  ushort uVar1;
  
  fan_afterrun_window = 0;
  fan_afterrun_timer = 0;
  fan_on_delay_timer = 0;
  uVar1 = DAT_00fd16;
  DAT_00fd16 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd14;
  DAT_00fd14 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd14;
  DAT_00fd14 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd14;
  DAT_00fd14 = uVar1 & 0xefff;
  fan_state = 0;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xdfff;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xefff;
  fan_output();
  return;
}



//////// os_init_stub_12638e @ 125da2  size 2
// callers: 12c516

/* [high/b19] empty init hook (single rets) */

void os_init_stub_12638e(void)

{
  return;
}



//////// lam_purge_keyon @ 125da4  size 14
// callers: 12c3ca

/* [high/b19] purge key-on: reset + arm PWM0 interrupt */

void lam_purge_keyon(void)

{
  ushort uVar1;
  
  lam_purge_reset();
  __atomic(3);
  uVar1 = DAT_00fd54;
  DAT_00fd54 = uVar1 | 0x1000;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 & 0xefff;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 | 0x100;
  return;
}



//////// lam_purge_keyoff @ 125db2  size 6
// callers: 12c4ac

/* [high/b19] purge key-off: lam_purge_reset */

void lam_purge_keyoff(void)

{
  lam_purge_reset();
  return;
}



//////// lam_purge_init @ 125db8  size 6
// callers: 12c5e8

/* [high/b19] purge init-list2 hook: lam_purge_reset */

void lam_purge_init(void)

{
  lam_purge_reset();
  return;
}



//////// lam_purge_control @ 125dbe  size 1784
// callers: 1394d8

/* [high/b19] canister-purge controller: mode/state/flow/duty */

void lam_purge_control(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  short sVar5;
  undefined2 uVar6;
  undefined1 uVar7;
  ushort uVar8;
  undefined1 uVar9;
  ushort uVar10;
  undefined2 uVar11;
  
  bVar3 = lam_purge_flags;
  if ((bVar3 & 2) == 0) {
    uVar10 = lib_add_u16_sat(lam_purge_run_rpm32,DAT_108197);
    bVar3 = eng_speed_rpm32;
    if (uVar10 < bVar3) {
      bVar3 = lam_purge_flags;
      lam_purge_flags = bVar3 | 2;
    }
  }
  else {
    bVar3 = eng_speed_rpm32;
    if (bVar3 < lam_purge_run_rpm32) {
      bVar3 = lam_purge_flags;
      lam_purge_flags = bVar3 & 0xfd;
    }
  }
  bVar3 = lam_purge_flags;
  if ((bVar3 & 2) == 0) {
    lam_purge_pwm_freq = lam_purge_pwm_freq_idle;
    lam_purge_pwm_scale = lam_purge_pwm_scale_off;
  }
  else {
    lam_purge_pwm_freq = lam_purge_pwm_freq_run;
    lam_purge_pwm_scale = lam_purge_pwm_scale_run;
  }
  if ((ign_final_mode_opts & 1) != 0) {
    lam_purge_duty = lam_purge_fixed_duty;
    goto LAB_126486;
  }
  bVar3 = lam_purge_flags;
  if ((((bVar3 & 8) != 0) || (uVar10 = DAT_00fd16, (uVar10 & 0x10) == 0)) ||
     (sVar5 = lam_purge_conc, sVar5 == 0)) {
    uVar9 = lam_purge_timer_copy0;
    lam_purge_learn_min_timer = uVar9;
  }
  uVar10 = DAT_00fd16;
  if ((uVar10 & 0x10) == 0) {
    uVar9 = lam_purge_timer_copy1;
    lam_purge_learn_max_timer = uVar9;
  }
  uVar10 = DAT_00fd6e;
  if ((uVar10 & 0x40) == 0) {
    cVar1 = lam_purge_holdoff_timer;
    cVar2 = lam_purge_timer_copy2;
    if (cVar1 != cVar2) {
      lam_purge_holdoff_timer = cVar1 + '\x01';
      uVar9 = lib_sub_u8_floor0(cVar1 + '\x01',lam_purge_relearn_decr);
      lam_purge_holdoff_timer = uVar9;
    }
  }
  uVar10 = DAT_00fd10;
  if (((uVar10 & 0x2000) == 0) ||
     ((bVar3 = lam_purge_flags, (bVar3 & 0x40) == 0 &&
      (bVar3 = lam_purge_flags, (bVar3 & 0x10) == 0)))) {
    lam_purge_open_delay = lam_purge_open_delay_time;
  }
  else {
    cVar1 = lam_purge_open_delay;
    if (cVar1 != '\0') {
      lam_purge_open_delay = cVar1 + -1;
    }
  }
  uVar10 = DAT_00fd84;
  if ((((uVar10 & 0x20) == 0) && (uVar10 = DAT_00fd82, (uVar10 & 0x20) == 0)) &&
     ((bVar3 = sens_coolant, lam_purge_min_coolant < bVar3 &&
      (bVar3 = sens_iat, lam_purge_min_iat < bVar3)))) {
    uVar10 = eng_throttle_flags;
    if ((((uVar10 & 0x20) == 0) && (uVar10 = DAT_00fd8c, (uVar10 & 0x1000) == 0)) ||
       ((uVar10 = DAT_00fd8c, (uVar10 & 0x1000) != 0 &&
        (bVar3 = eng_speed_rpm32, DAT_108170 < bVar3)))) {
      uVar10 = immo_status_word;
      if ((uVar10 & 0x80) != 0) {
        uVar9 = load_map_pred;
        uVar7 = load_baro_inv;
        uVar10 = lib_add_u16_sat(uVar9,uVar7);
        if ((uVar10 <= lam_purge_partload_load_max) && (uVar10 = DAT_00fd8e, (uVar10 & 0x8000) == 0)
           ) {
          bVar3 = lam_purge_flags;
          lam_purge_flags = bVar3 | 0x40;
          bVar3 = lam_purge_flags;
          lam_purge_flags = bVar3 & 0xdf;
          lam_purge_flags = bVar3 & 0xcf;
          goto LAB_12603a;
        }
      }
      bVar3 = sens_coolant;
      if ((((bVar3 < DAT_108173) || (uVar10 = eng_throttle_flags, (uVar10 & 1) != 0)) ||
          (uVar10 = DAT_00fd8e, (uVar10 & 0x8000) != 0)) ||
         (((cfg_opt_013b & 4) == 0 || (uVar10 = DAT_00fd2a, (uVar10 & 4) != 0)))) {
LAB_125f6e:
        uVar10 = fuel_film_flags;
        if (((((uVar10 & 0x1000) != 0) || (uVar10 = eng_throttle_flags, (uVar10 & 1) != 0)) &&
            (uVar10 = fuel_cut_flags, (uVar10 & 8) == 0)) &&
           (((uVar10 = fuel_cut_flags, (uVar10 & 2) == 0 &&
             (uVar10 = sys_mode_fd1e, (uVar10 & 0x8000) == 0)) &&
            (uVar10 = DAT_00fd1e, (uVar10 & 1) == 0)))) {
          bVar3 = lam_purge_flags;
          lam_purge_flags = bVar3 & 0xbf;
          bVar3 = lam_purge_flags;
          lam_purge_flags = bVar3 | 0x20;
          lam_purge_flags = bVar3 & 0xef | 0x20;
          goto LAB_12603a;
        }
      }
      else {
        uVar9 = load_map_pred;
        uVar7 = load_baro_inv;
        uVar10 = lib_add_u16_sat(uVar9,uVar7);
        if ((lam_purge_partload_load_max < uVar10) &&
           (uVar10 = immo_status_word, (uVar10 & 0x80) != 0)) goto LAB_125f6e;
      }
      bVar3 = lam_purge_flags;
      lam_purge_flags = bVar3 & 0xbf;
      bVar3 = lam_purge_flags;
      lam_purge_flags = bVar3 & 0xdf;
      lam_purge_flags = bVar3 & 0xcf;
    }
    else {
      bVar3 = sens_coolant;
      if (((lam_purge_idle_coolant_thr < bVar3) &&
          (bVar3 = sens_iat, lam_purge_idle_iat_thr < bVar3)) &&
         ((uVar10 = immo_status_word, (uVar10 & 0x80) != 0 &&
          ((uVar10 = immo_notauth_lamp_flag, (uVar10 & 0x40) != 0 &&
           (uVar10 = DAT_00fd8e, (uVar10 & 0x8000) == 0)))))) {
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 | 0x10;
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 & 0xbf;
        lam_purge_flags = bVar3 & 0x9f;
      }
      else {
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 & 0xbf;
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 & 0xdf;
        lam_purge_flags = bVar3 & 0xcf;
      }
    }
  }
  else {
    bVar3 = lam_purge_flags;
    lam_purge_flags = bVar3 & 0xbf;
    bVar3 = lam_purge_flags;
    lam_purge_flags = bVar3 & 0xdf;
    lam_purge_flags = bVar3 & 0xcf;
  }
LAB_12603a:
  uVar10 = DAT_00fd48;
  if (((uVar10 & 2) == 0) && (uVar10 = out_dash_src_flag, (uVar10 & 0x400) == 0)) {
    bVar3 = lam_purge_flags;
    lam_purge_flags = bVar3 | 0x80;
  }
  else {
    bVar3 = lam_purge_flags;
    lam_purge_flags = bVar3 & 0x7f;
  }
  uVar10 = DAT_00fd16;
  if ((uVar10 & 0x10) == 0) {
    uVar11 = lam_factor_mean;
    lam_purge_lam_ref = uVar11;
  }
  sVar5 = lam_purge_state;
  if (sVar5 == 0) {
    lam_purge_state = 0x10;
  }
  else if (sVar5 == 0x10) {
    uVar10 = DAT_00fd2a;
    if (((uVar10 & 1) == 0) && (sVar5 = lam_noswitch_accum, sVar5 == 0)) {
      uVar10 = PSW;
      PSW = uVar10 | 0x40;
    }
    else {
      uVar10 = PSW;
      PSW = uVar10 & 0xffbf;
    }
    uVar10 = PSW;
    uVar10 = (uVar10 & 0x40) >> 6;
    uVar8 = DAT_00fd10;
    if (((uVar8 & 0x2000) == 0) ||
       ((((bVar3 = lam_purge_flags, (bVar3 & 0x40) == 0 &&
          (bVar3 = lam_purge_flags, (bVar3 & 0x10) == 0)) ||
         (cVar1 = lam_purge_holdoff_timer, cVar1 != '\0')) ||
        ((uVar10 == 0 || (cVar1 = lam_purge_open_delay, cVar1 != '\0')))))) {
      uVar8 = DAT_00fd10;
      if (((((uVar8 & 0x1000) == 0) ||
           ((bVar3 = lam_purge_flags, (bVar3 & 0x40) == 0 &&
            (bVar3 = lam_purge_flags, (bVar3 & 0x10) == 0)))) || (uVar10 == 0)) ||
         (uVar10 = DAT_00fd16, (uVar10 & 4) != 0)) {
        bVar3 = lam_purge_flags;
        if (((bVar3 & 0x20) != 0) && (uVar10 = DAT_00fd10, (uVar10 & 0x1000) != 0)) {
          uVar10 = DAT_00fd16;
          DAT_00fd16 = uVar10 & 0xfffb;
          uVar10 = DAT_00fd16;
          DAT_00fd16 = uVar10 | 0x20;
          uVar10 = DAT_00fd6e;
          DAT_00fd6e = uVar10 | 0x40;
          lam_purge_ramp = 0;
          lam_purge_factor_raw = 0xff;
          lam_purge_factor = 0xff;
          bVar3 = lam_purge_flags;
          lam_purge_flags = bVar3 | 4;
          uVar9 = lam_purge_flags;
          lam_purge_state = 0x40;
        }
      }
      else {
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 & 0xfffb;
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 | 0x20;
        uVar10 = DAT_00fd6e;
        DAT_00fd6e = uVar10 | 0x40;
        lam_purge_state = 0x30;
      }
    }
    else {
      uVar10 = DAT_00fd16;
      DAT_00fd16 = uVar10 | 0x10;
      uVar10 = DAT_00fd16;
      DAT_00fd16 = uVar10 | 0x20;
      uVar10 = DAT_00fd6e;
      DAT_00fd6e = uVar10 | 0x40;
      lam_purge_ramp = 0;
      lam_purge_factor_raw = 0xff;
      lam_purge_state = 0x20;
      cVar1 = lam_purge_relearn_timer;
      if (cVar1 == '\0') {
        lam_purge_conc = 0xffff;
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 & 0xf7;
        lam_purge_learn_min_timer = DAT_10816b;
        lam_purge_learn_max_timer = DAT_10816c;
      }
    }
  }
  else if (sVar5 == 0x20) {
    bVar3 = lam_purge_flags;
    if (((bVar3 & 0x20) == 0) || (uVar10 = DAT_00fd10, (uVar10 & 0x1000) == 0)) {
      bVar3 = lam_purge_flags;
      if (((((bVar3 & 0x40) == 0) && (bVar3 = lam_purge_flags, (bVar3 & 0x10) == 0)) ||
          (uVar10 = DAT_00fd10, (uVar10 & 0x1000) == 0)) ||
         ((uVar10 = DAT_00fd10, (uVar10 & 0x2000) != 0 &&
          (((uVar10 = lam_purge_conc, uVar10 <= (ushort)DAT_108177 * 0x100 ||
            (cVar1 = lam_purge_learn_min_timer, cVar1 != '\0')) ||
           (bVar3 = sens_coolant, bVar3 <= DAT_108176)))))) {
        uVar10 = DAT_00fd10;
        if (((((uVar10 & 0x2000) == 0) && (uVar10 = DAT_00fd10, (uVar10 & 0x1000) == 0)) &&
            (sVar5 = lam_purge_ramp, sVar5 == 0)) ||
           (((bVar3 = lam_purge_flags, (bVar3 & 0x40) == 0 &&
             (bVar3 = lam_purge_flags, (bVar3 & 0x20) == 0)) &&
            (bVar3 = lam_purge_flags, (bVar3 & 0x10) == 0)))) {
          uVar10 = DAT_00fd16;
          DAT_00fd16 = uVar10 & 0xffef;
          uVar10 = DAT_00fd16;
          DAT_00fd16 = uVar10 & 0xffdf;
          uVar10 = DAT_00fd16;
          DAT_00fd16 = uVar10 & 0xfffb;
          uVar10 = DAT_00fd16;
          DAT_00fd16 = uVar10 & 0xfff7;
          uVar10 = DAT_00fd6e;
          DAT_00fd6e = uVar10 & 0xffbf;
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
             ((uVar10 = DAT_00fd10, (uVar10 & 0x2000) != 0 ||
              (uVar10 = DAT_00fd10, (uVar10 & 0x1000) != 0)))) {
            uVar10 = DAT_00fd16;
            DAT_00fd16 = uVar10 | 0x40;
          }
        }
      }
      else {
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 & 0xffef;
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 & 0xfffb;
        lam_purge_holdoff_timer = lam_purge_holdoff_time;
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 | 8;
        uVar9 = lam_purge_flags;
        lam_purge_state = 0x30;
      }
    }
    else {
      uVar10 = DAT_00fd16;
      DAT_00fd16 = uVar10 & 0xffef;
      uVar10 = DAT_00fd16;
      DAT_00fd16 = uVar10 & 0xfffb;
      lam_purge_factor_raw = 0xff;
      lam_purge_factor = 0xff;
      lam_purge_relearn_timer = lam_purge_relearn_time;
      bVar3 = lam_purge_flags;
      lam_purge_flags = bVar3 | 4;
      uVar9 = lam_purge_flags;
      lam_purge_state = 0x40;
    }
  }
  else if (sVar5 == 0x30) {
    uVar10 = DAT_00fd10;
    if ((((uVar10 & 0x1000) == 0) && (sVar5 = lam_purge_ramp, sVar5 == 0)) ||
       ((bVar3 = lam_purge_flags, (bVar3 & 0x40) == 0 &&
        ((bVar3 = lam_purge_flags, (bVar3 & 0x20) == 0 &&
         (bVar3 = lam_purge_flags, (bVar3 & 0x10) == 0)))))) {
      uVar10 = DAT_00fd16;
      DAT_00fd16 = uVar10 & 0xffdf;
      uVar10 = DAT_00fd16;
      DAT_00fd16 = uVar10 & 0xfff7;
      uVar10 = DAT_00fd6e;
      DAT_00fd6e = uVar10 & 0xffbf;
      lam_purge_flow = 0;
      lam_purge_ramp = 0;
      lam_purge_flow_scaled = 0;
      lam_purge_factor_raw = 0xff;
      lam_purge_open_delay = lam_purge_open_delay_time;
      lam_purge_state = 0x10;
    }
    else {
      bVar3 = lam_purge_flags;
      if (((bVar3 & 0x20) != 0) && (uVar10 = DAT_00fd10, (uVar10 & 0x1000) != 0)) {
        lam_purge_factor_raw = 0xff;
        lam_purge_factor = 0xff;
        lam_purge_state = 0x40;
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 | 4;
        uVar9 = lam_purge_flags;
      }
    }
  }
  else if (sVar5 == 0x40) {
    bVar3 = lam_purge_flags;
    if (((bVar3 & 0x20) == 0) ||
       ((uVar10 = DAT_00fd10, (uVar10 & 0x1000) == 0 && (sVar5 = lam_purge_ramp, sVar5 == 0)))) {
      uVar10 = DAT_00fd16;
      DAT_00fd16 = uVar10 & 0xffdf;
      uVar10 = DAT_00fd16;
      DAT_00fd16 = uVar10 & 0xfff7;
      lam_purge_flow = 0;
      lam_purge_ramp = 0;
      lam_purge_flow_scaled = 0;
      lam_purge_factor_raw = 0xff;
      uVar10 = DAT_00fd6e;
      DAT_00fd6e = uVar10 & 0xffbf;
      lam_purge_open_delay = lam_purge_open_delay_time;
      bVar3 = lam_purge_flags;
      lam_purge_flags = bVar3 & 0xfb;
      uVar9 = lam_purge_flags;
      lam_purge_state = 0x10;
    }
  }
  else {
    lam_purge_reset();
  }
  uVar10 = DAT_00fd6e;
  if ((uVar10 & 0x40) != 0) {
    lib_axis_save_x();
    uVar9 = sens_map;
    lib_axis_search_u8_y(0x5dc5,uVar9);
    uVar11 = lib_interp2d_u16((short)&lam_purge_flow_map);
    lam_purge_flow_req = uVar11;
    lam_purge_duty_schedule();
  }
  lam_purge_factor();
  sVar5 = lam_purge_state;
  if (sVar5 != 0) {
    if (sVar5 == 0x10) {
      bVar3 = lam_purge_flags;
      if ((((bVar3 & 0x40) == 0) && (bVar4 = lam_purge_flags, (bVar4 & 0x10) == 0)) &&
         (bVar4 = lam_purge_flags, (bVar4 & 0x20) == 0)) {
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 & 0xfff7;
      }
      else {
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 | 8;
      }
      cVar1 = lam_purge_holdoff_timer;
      if (((cVar1 == '\0') && (uVar10 = immo_notauth_lamp_flag, (uVar10 & 0x40) != 0)) &&
         (((bVar3 & 0x40) != 0 || (bVar3 = lam_purge_flags, (bVar3 & 0x10) != 0)))) {
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 | 4;
      }
      else {
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 & 0xfffb;
      }
    }
    else if (sVar5 == 0x20) {
      cVar1 = lam_purge_learn_min_timer;
      if (cVar1 == '\0') {
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 | 8;
      }
      else {
        bVar3 = lam_purge_flags;
        lam_purge_flags = bVar3 & 0xf7;
      }
      cVar1 = lam_purge_learn_max_timer;
      if (cVar1 == '\0') {
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 & 0xfff7;
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 & 0xfffb;
      }
    }
    else if (sVar5 == 0x30) {
      cVar1 = lam_purge_holdoff_timer;
      if ((cVar1 == '\0') && (uVar10 = immo_notauth_lamp_flag, (uVar10 & 0x40) != 0)) {
        uVar10 = DAT_00fd16;
        DAT_00fd16 = uVar10 & 0xfff7;
      }
    }
    else if (sVar5 != 0x40) {
      lam_purge_reset();
    }
  }
  uVar9 = lam_purge_state._0_1_;
  lam_purge_state_lo = uVar9;
  uVar10 = DAT_00fd6e;
  if ((uVar10 & 0x40) == 0) {
    bVar3 = lam_purge_flags;
    if ((bVar3 & 2) == 0) {
      uVar11 = lam_purge_closed_duty_idle;
    }
    else {
      uVar11 = lam_purge_closed_duty_run;
    }
  }
  else {
    uVar11 = lam_purge_flow;
    uVar6 = lam_purge_pwm_scale;
    uVar11 = lib_add_u16_sat(uVar11,uVar6);
    uVar11 = lib_muldiv_u16_sat(uVar11,0xa4,0x40);
  }
  lam_purge_duty = uVar11;
  uVar9 = lam_purge_learn_min_timer;
  lam_purge_timer_copy0 = uVar9;
  uVar9 = lam_purge_learn_max_timer;
  lam_purge_timer_copy1 = uVar9;
  uVar9 = lam_purge_holdoff_timer;
  lam_purge_timer_copy2 = uVar9;
LAB_126486:
  uVar10 = lam_purge_flow;
  lam_purge_idle_air = (short)((uint)uVar10 * (uint)lam_purge_idle_air_gain >> 8);
  uVar9 = lam_purge_pwm_freq;
  uVar11 = lam_purge_duty;
  out_pwm0_set_freq_duty(uVar9,uVar11);
  return;
}



//////// lam_purge_adapt_fast @ 1264b6  size 54
// callers: 13932a

/* [high/b19] 32ms purge adaptation step (concentration + valve ramp) */

void lam_purge_adapt_fast(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  
  uVar3 = immo_status_word;
  if ((((uVar3 & 0x80) != 0) && (uVar3 = DAT_00fd2c, (uVar3 & 0x10) != 0)) &&
     (uVar3 = DAT_00fd2c, (uVar3 & 0x20) != 0)) {
    uVar3 = DAT_00fd2a;
    if ((((uVar3 & 1) == 0) && (sVar2 = lam_factor, sVar2 != 0)) && (sVar2 != -1)) {
      lam_purge_conc_adapt();
    }
    uVar3 = DAT_00fd16;
    if ((((uVar3 & 0x20) != 0) && (bVar1 = lam_purge_flags, (bVar1 & 4) == 0)) &&
       (uVar3 = DAT_00fd2c, (uVar3 & 0x200) == 0)) {
      lam_purge_duty_ramp();
    }
  }
  return;
}



//////// lam_purge_adapt_slow @ 1264ec  size 72
// callers: 139578

/* [high/b19] 512ms purge adaptation step (complement of fast) */

ushort lam_purge_adapt_slow(void)

{
  byte bVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  
  bVar1 = lam_purge_flags;
  if ((bVar1 & 4) == 0) {
    uVar4 = immo_status_word;
    if (((((uVar4 & 0x80) != 0) && (uVar4 = DAT_00fd2a, (uVar4 & 1) != 0)) ||
        (sVar3 = lam_factor, sVar3 == 0)) || (sVar3 == -1)) {
      sVar3 = lam_purge_conc_adapt();
    }
  }
  else {
    uVar2 = lam_purge_conc;
    sVar3 = lib_add_u16_sat(uVar2,lam_purge_fixed_step);
    lam_purge_conc = sVar3;
  }
  uVar4 = DAT_00fd2c;
  if (((uVar4 & 0x200) == 0) || (uVar4 = DAT_00fd16, (uVar4 & 0x20) == 0)) {
    bVar1 = lam_purge_flags;
    if ((bVar1 & 4) == 0) {
      return CONCAT11((char)((ushort)sVar3 >> 8),bVar1) & 0xff04;
    }
  }
  uVar4 = lam_purge_duty_ramp();
  return uVar4;
}



//////// lam_purge_learn @ 126534  size 282
// callers: 130e64

/* [high/b19] fast vapour-concentration learning at a lambda event */

ushort lam_purge_learn(void)

{
  char cVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  undefined1 uVar7;
  undefined2 in_r4;
  ushort uVar8;
  undefined2 uVar9;
  ushort uVar10;
  
  uVar8 = DAT_00fd16;
  DAT_00fd16 = uVar8 & 0xff7f;
  bVar6 = lam_purge_flags;
  uVar8 = CONCAT11((char)((ushort)in_r4 >> 8),bVar6) & 0xff08;
  if ((bVar6 & 8) != 0) {
    return uVar8;
  }
  uVar10 = DAT_00fd16;
  if ((uVar10 & 0x10) == 0) {
    return uVar8;
  }
  cVar1 = lam_purge_flow_scaled;
  if (cVar1 == '\0') {
    return CONCAT11((char)(uVar8 >> 8),cVar1);
  }
  uVar7 = lam_factor_hi_prev;
  uVar8 = lam_factor;
  bVar6 = lib_absdiff_u8(uVar7,uVar8 >> 8);
  if (bVar6 < lam_purge_learn_lam_thr) {
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf;
  }
  else {
    uVar8 = PSW;
    PSW = uVar8 | 0x40;
  }
  uVar8 = PSW;
  uVar8 = (uVar8 & 0x40) >> 6;
  uVar10 = DAT_00fd2c;
  if ((uVar10 & 0x10) != 0) {
    uVar10 = lam_purge_conc;
    if (uVar10 == 0) goto LAB_1265de;
    if (uVar8 == 0) {
LAB_126594:
      uVar9 = lam_purge_lam_ref;
      uVar3 = lam_factor;
      uVar10 = lib_sub_u16_floor0(uVar9,uVar3);
      if (uVar10 <= (ushort)lam_purge_learn_lam_thr2 * 0x100) goto LAB_1265de;
    }
    else {
      uVar4 = lam_factor;
      uVar8 = lam_purge_lam_ref;
      if (uVar8 <= uVar4) goto LAB_126594;
    }
    uVar8 = DAT_00fd16;
    DAT_00fd16 = uVar8 | 0x80;
    goto LAB_1265de;
  }
  uVar10 = lam_purge_conc;
  if (uVar10 == 0xffff) goto LAB_1265de;
  if (uVar8 == 0) {
LAB_1265c6:
    uVar3 = lam_factor;
    uVar9 = lam_purge_lam_ref;
    uVar10 = lib_sub_u16_floor0(uVar3,uVar9);
    if (uVar10 <= (ushort)lam_purge_learn_lam_thr2 * 0x100) goto LAB_1265de;
  }
  else {
    uVar5 = lam_factor;
    uVar8 = lam_purge_lam_ref;
    uVar4 = lam_purge_lam_ref;
    if (uVar5 == uVar4 || uVar5 < uVar8) goto LAB_1265c6;
  }
  uVar8 = DAT_00fd16;
  DAT_00fd16 = uVar8 | 0x80;
LAB_1265de:
  uVar8 = DAT_00fd16;
  if ((uVar8 & 0x80) != 0) {
    bVar2 = eng_speed_rpm32;
    bVar6 = lam_purge_flow_scaled;
    uVar7 = lib_limit_u8(((ushort)lam_purge_learn_step_gain * (ushort)bVar2) / (ushort)bVar6);
    lam_purge_learn_remainder = uVar7;
    uVar9 = lib_clamp_u16(uVar7,0,lam_purge_learn_step_max);
    uVar8 = DAT_00fd2c;
    if ((uVar8 & 0x10) == 0) {
      uVar3 = lam_purge_conc;
      uVar9 = lib_add_u16_sat(uVar3,uVar9);
      lam_purge_conc = uVar9;
    }
    else {
      uVar3 = lam_purge_conc;
      uVar9 = lib_sub_u16_floor0(uVar3,uVar9);
      lam_purge_conc = uVar9;
    }
    uVar7 = lam_purge_learn_remainder;
    uVar10 = lib_sub_u8_floor0(uVar7,lam_purge_learn_step_max);
    lam_purge_learn_remainder = (char)uVar10;
  }
  return uVar10;
}



//////// lam_purge_reset @ 12664e  size 170
// callers: 125db2 125dbe 125da4 125db8

/* [high/b19] full purge reset (flows/state/factors/flags/PWM) */

void lam_purge_reset(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  lam_purge_flow = 0;
  lam_purge_ramp = 0;
  lam_purge_flow_scaled = 0;
  lam_purge_factor_raw = 0xff;
  lam_purge_factor = 0xff;
  lam_purge_conc = 0xffff;
  uVar3 = DAT_00fd16;
  DAT_00fd16 = uVar3 & 0xff7f;
  lam_purge_relearn_timer = 0;
  lam_purge_timer_copy0 = 0;
  lam_purge_learn_min_timer = 0;
  lam_purge_timer_copy1 = 0;
  lam_purge_learn_max_timer = 0;
  lam_purge_timer_copy2 = 0;
  lam_purge_holdoff_timer = 0;
  lam_purge_open_delay = lam_purge_open_delay_time;
  bVar1 = lam_purge_flags;
  lam_purge_flags = bVar1 & 0xdf;
  bVar1 = lam_purge_flags;
  lam_purge_flags = bVar1 & 0xbf;
  lam_purge_flags = bVar1 & 0x3f;
  lam_purge_flags = bVar1 & 0x2f;
  uVar3 = DAT_00fd6e;
  DAT_00fd6e = uVar3 & 0xffbf;
  uVar3 = DAT_00fd16;
  DAT_00fd16 = uVar3 & 0xffbf;
  lam_purge_flags = bVar1 & 0x27;
  lam_purge_state = 0;
  lam_purge_state_lo = 0;
  uVar3 = DAT_00fd16;
  DAT_00fd16 = uVar3 & 0xffdf;
  uVar3 = DAT_00fd16;
  DAT_00fd16 = uVar3 & 0xffef;
  uVar3 = DAT_00fd16;
  DAT_00fd16 = uVar3 & 0xfff7;
  uVar3 = DAT_00fd16;
  DAT_00fd16 = uVar3 & 0xfffb;
  lam_purge_flags = bVar1 & 0x23;
  lam_purge_duty = lam_purge_closed_duty_idle;
  lam_purge_flags = bVar1 & 0x21;
  lam_purge_pwm_freq = lam_purge_pwm_freq_idle;
  uVar2 = lam_purge_duty;
  out_pwm0_set_freq_duty(lam_purge_pwm_freq_idle,uVar2);
  return;
}



//////// lam_purge_duty_schedule @ 1266f8  size 340
// callers: 125dbe

/* [low/b20] select purge duty/flow limit from run/transient flags, write E0BA/E322/E31C */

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
    uVar6 = DAT_00fd10;
    if ((((uVar6 & 0x1000) == 0) && (uVar6 = DAT_00fd10, (uVar6 & 0x2000) == 0)) ||
       (bVar1 = lam_purge_flags, (bVar1 & 0x80) == 0)) {
      unaff_RL6 = 0;
      uVar6 = (ushort)DAT_108192;
    }
    else {
      uVar6 = DAT_00fd16;
      if (((uVar6 & 0x20) == 0) || (uVar6 = DAT_00fd16, (uVar6 & 0x10) != 0)) {
        uVar6 = DAT_00fd16;
        if ((uVar6 & 0x10) != 0) {
          bVar1 = lam_purge_flags;
          if ((bVar1 & 0x10) == 0) {
            unaff_RL6 = DAT_108186;
          }
          else {
            unaff_RL6 = DAT_108188;
          }
        }
      }
      else {
        bVar1 = lam_purge_flags;
        if ((bVar1 & 0x10) == 0) {
          unaff_RL6 = lam_purge_duty_tab;
        }
        else {
          unaff_RL6 = DAT_108187;
        }
      }
      bVar1 = lam_purge_flags;
      if ((bVar1 & 8) == 0) {
        bVar1 = lam_purge_flags;
        if ((bVar1 & 0x10) == 0) {
          uVar6 = (ushort)DAT_10818e;
        }
        else {
          uVar6 = (ushort)DAT_108190;
        }
      }
      else {
        bVar1 = lam_purge_flags;
        if ((bVar1 & 0x10) == 0) {
          uVar6 = (ushort)DAT_10818f;
        }
        else {
          uVar6 = (ushort)DAT_108191;
        }
      }
    }
    bVar1 = lam_purge_flags;
    if ((bVar1 & 8) == 0) {
      bVar1 = lam_purge_flags;
      if ((bVar1 & 0x10) == 0) {
        uVar5 = lam_purge_word_tab;
      }
      else {
        uVar5 = DAT_10ac0c;
      }
    }
    else {
      bVar1 = lam_purge_flags;
      if ((bVar1 & 0x10) == 0) {
        uVar5 = DAT_10ac0a;
      }
      else {
        uVar5 = DAT_10ac0e;
      }
    }
  }
  else {
    uVar6 = (ushort)DAT_108193;
    uVar5 = DAT_10ac10;
    unaff_RL6 = DAT_108189;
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



//////// lam_purge_conc_adapt @ 12684c  size 76
// callers: 1264b6 1264ec

/* [med/b20] while purging (FD1A.10) nudge vapour conc E320 toward lambda mean by rate cal 0x37B */

void lam_purge_conc_adapt(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar2 = DAT_00fd16;
  if ((uVar2 & 0x10) != 0) {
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



//////// lam_purge_duty_ramp @ 126898  size 90
// callers: 1264b6 1264ec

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



//////// lam_purge_pair_split_calc @ 1268f2  size 28
// callers: 12690e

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



//////// lam_purge_factor @ 12690e  size 226
// callers: 125dbe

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
  
  uVar11 = DAT_00fd6e;
  if ((uVar11 & 0x40) == 0) {
    cVar3 = lam_purge_factor_raw;
    cVar1 = lam_purge_factor;
    if (cVar3 != cVar1) {
      uVar9 = crank_rpm_axis;
      bVar8 = lib_interp1d_u8_equidistant(0x17c,0x5dac,uVar9);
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
    bVar8 = lam_purge_flags;
    if ((bVar8 & 4) == 0) {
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



//////// out_pwm0_set_freq_duty @ 1269f0  size 408
// callers: 125dbe 12664e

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
  uVar1 = DAT_00fd84;
  if (((uVar1 & 0x20) != 0) && (cVar2 = pwm0_settle_cnt, cVar2 == '\0')) {
    pwm0_settle_cnt = 4;
  }
  uVar1 = DAT_00fd84;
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



//////// ign_base_advance_init @ 126b88  size 10
// callers: 12c516

/* [med/b20] E0BF = 0x3F (about TDC) */

void ign_base_advance_init(void)

{
  ign_base_adv = 0x3f;
  return;
}



//////// ign_base_advance_calc @ 126b92  size 388
// callers: 1393f4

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
  lib_axis_search_u8_y(0x5dc5,uVar3);
  uVar6 = DAT_00fd4c;
  if ((uVar6 & 0x20) == 0) {
    uVar3 = lib_interp2d_u8(0x66c);
    fuel_ve = uVar3;
  }
  else {
    uVar3 = lib_interp2d_u8(0x720);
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
  uVar6 = DAT_00fd4a;
  if ((uVar6 & 0x1000) == 0) {
    uVar6 = DAT_00fd4c;
    if ((uVar6 & 0x10) == 0) {
      uVar6 = DAT_00fd20;
      if ((uVar6 & 0x200) == 0) {
        uVar6 = lib_interp2d_u8(0x199);
        uVar6 = uVar6 & 0xff;
      }
      else {
        uVar6 = lib_interp2d_u8(0x301);
        uVar6 = uVar6 & 0xff;
      }
    }
    else {
      uVar6 = DAT_00fd20;
      if ((uVar6 & 0x200) == 0) {
        uVar6 = lib_interp2d_u8(0x24d);
        uVar6 = uVar6 & 0xff;
      }
      else {
        uVar6 = lib_interp2d_u8(0x3b5);
        uVar6 = uVar6 & 0xff;
      }
    }
  }
  else {
    uVar6 = lib_interp2d_u8(0x5b8);
    uVar6 = uVar6 & 0xff;
  }
  uVar7 = eng_throttle_flags;
  if ((((uVar7 & 0x40) != 0) && (uVar7 = DAT_00fd2a, (uVar7 & 2) != 0)) &&
     (uVar7 = DAT_00fd4a, (uVar7 & 0x1000) == 0)) {
    uVar7 = lib_interp1d_u8(0x469);
    uVar6 = uVar6 + (uVar7 & 0xff);
  }
  bVar1 = sens_coolant_at_start;
  if (ign_afterstart_ect_thr < bVar1) {
    cVar5 = lib_interp2d_u8_equidistant(0x47d,0x5db1,uVar3,uVar4);
  }
  else {
    cVar5 = lib_interp2d_u8_equidistant(0x4ce,0x5db1,uVar3,uVar4);
  }
  uVar7 = DAT_00fd4a;
  if ((uVar7 & 0x1000) == 0) {
    uVar3 = sens_coolant;
    uVar4 = sens_map;
    local_a = lib_interp2d_u8_equidistant(0x51f,0x5db5,uVar3,uVar4);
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



//////// ign_rpm_axis_search @ 126d16  size 18
// callers: 13932a

/* [med/b20] search ignition RPM axis cal 0x2550 with RPMx8 E43E, save/restore axis ctx */

void ign_rpm_axis_search(void)

{
  undefined2 uVar1;
  
  uVar1 = crank_rpm_x8;
  lib_axis_search_u16_x(0x2a6e,uVar1);
  lib_axis_restore_x();
  return;
}



//////// os_init_stub_nop @ 126d28  size 2
// callers: 12c516

/* [high/b20] empty init-list1 stub */

void os_init_stub_nop(void)

{
  return;
}



//////// crank_accel_a_reset_hook1 @ 126d2a  size 18
// callers: 12c3ca

/* [med/b20] init-list1 hook: reset channel-A accel state + clear E334/E336/E338 */

void crank_accel_a_reset_hook1(void)

{
  crank_accel_a_state_reset();
  crank_accel_a_scaled1 = 0;
  crank_accel_a_scaled2 = 0;
  crank_accel_a_pairdiff = 0;
  return;
}



//////// crank_accel_a_reset_hook2 @ 126d3c  size 18
// callers: 12c5e8

/* [med/b20] init-list2 hook: reset channel-A accel state + clear E334/E336/E338 */

void crank_accel_a_reset_hook2(void)

{
  crank_accel_a_state_reset();
  crank_accel_a_scaled1 = 0;
  crank_accel_a_scaled2 = 0;
  crank_accel_a_pairdiff = 0;
  return;
}



//////// crank_accel_a_calc_e32c @ 126d4e  size 708
// callers: 1391f8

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
  
  uVar9 = DAT_00fd62;
  if ((((uVar9 & 0x800) != 0) && (uVar9 = crank_rpm_word, crank_accel_a_rpm_min < uVar9)) &&
     (uVar9 < crank_accel_a_rpm_max)) {
    uVar9 = DAT_00fd16;
    DAT_00fd16 = uVar9 & 0xfeff;
    uVar9 = DAT_00fd62;
    if (((uVar9 & 0x400) != 0) || (uVar9 = DAT_00fd62, (uVar9 & 0x200) != 0)) {
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x100;
    }
    uVar9 = crank_seg30_hist;
    uVar5 = DAT_00f9d4;
    uVar7 = DAT_00f9dc;
    uVar6 = DAT_00f9d6;
    iVar2 = (uint)uVar7 * 3 +
            CONCAT22(((ushort)CARRY2(uVar9,uVar9) - (ushort)CARRY2(uVar5,uVar5)) -
                     (ushort)(uVar9 * 2 < uVar5 * 2),uVar9 * 2 + uVar5 * -2) + (uint)uVar6 * -3;
    iVar2 = (iVar2 >> 1) + (uint)((ushort)iVar2 & 1);
    if (iVar2 < 0) {
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x1000;
      iVar2 = CONCAT22(-((short)((uint)iVar2 >> 0x10) + (ushort)((short)iVar2 != 0)),-(short)iVar2);
    }
    else {
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 & 0xefff;
    }
    local_c = (short)((uint)iVar2 >> 0x10);
    local_e = (ushort)iVar2;
    if (local_c != 0) {
      local_e = 0xffff;
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x100;
    }
    uVar9 = crank_rpm_x8;
    iVar2 = ((uint)uVar9 * (uint)local_e >> 0xc) +
            (uint)((ushort)((uint)uVar9 * (uint)local_e >> 0xb) & 1);
    uVar9 = (ushort)iVar2;
    if ((short)((uint)iVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar5 = DAT_00fd16;
      DAT_00fd16 = uVar5 | 0x100;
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
    uVar8 = DAT_00fd16;
    if ((bool)(((byte)((ushort)uVar8 >> 8) & 0x10) >> 4 ^ bVar1)) {
      if (uVar9 < local_a) {
        uVar8 = lib_sub_u16_floor0(local_a,uVar9,iVar2);
        crank_accel_a_t20 = uVar8;
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 & 0xefff | (ushort)bVar1 << 0xc;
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
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 | 0x100;
      }
    }
    uVar9 = crank_accel_a_t20;
    uVar5 = crank_rpm_x8;
    iVar2 = ((uint)uVar9 * (uint)uVar5 >> 0xe) +
            (uint)((ushort)((uint)uVar9 * (uint)uVar5 >> 0xd) & 1);
    uVar9 = (ushort)iVar2;
    if ((short)((uint)iVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar5 = DAT_00fd16;
      DAT_00fd16 = uVar5 | 0x100;
    }
    uVar5 = crank_rpm_x8;
    iVar2 = ((uint)uVar5 * (uint)uVar9 >> 0xe) +
            (uint)((ushort)((uint)uVar5 * (uint)uVar9 >> 0xd) & 1);
    uVar9 = (ushort)iVar2;
    if ((short)((uint)iVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar5 = DAT_00fd16;
      DAT_00fd16 = uVar5 | 0x100;
    }
    uVar9 = (short)((uint)crank_accel_a_gain * (uint)uVar9 >> 0x10) -
            ((short)((uint)crank_accel_a_gain * (uint)uVar9) >> 0xf);
    uVar5 = DAT_00fd16;
    if ((uVar5 & 0x1000) == 0) {
      if (uVar9 < 0x8000) {
        crank_accel_a_tmp1 = uVar9;
      }
      else {
        crank_accel_a_tmp1 = 0x7fff;
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 | 0x100;
      }
    }
    else if (uVar9 < 0x8001) {
      crank_accel_a_tmp1 = -uVar9;
    }
    else {
      crank_accel_a_tmp1 = 0x8000;
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x100;
    }
    uVar9 = DAT_00fd16;
    DAT_00fd16 = uVar9 | 0x800;
    uVar9 = crank_rpm_word;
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
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x400;
      uVar8 = DAT_00fd16;
      uVar9 = DAT_00fd16;
      uVar5 = DAT_00fd16;
      DAT_00fd16 = uVar5 & 0xfdff | ((uVar9 & 0x100) >> 8) << 9;
    }
  }
  return;
}



//////// crank_accel_a_calc_e32a @ 127012  size 734
// callers: 139148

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
  
  uVar9 = DAT_00fd62;
  if ((((uVar9 & 0x800) == 0) || (uVar9 = crank_rpm_word, uVar9 <= crank_accel_a_rpm_min)) ||
     (crank_accel_a_rpm_max <= uVar9)) {
    uVar9 = DAT_00fd16;
    if ((uVar9 & 0x400) != 0) {
      crank_accel_a_state_reset();
    }
  }
  else {
    uVar4 = DAT_00fd16;
    DAT_00fd16 = uVar4 & 0xfbff;
    uVar4 = DAT_00fd16;
    DAT_00fd16 = uVar4 & 0xf7ff;
    if ((uVar9 < crank_accel_a_rpm_sub) && (sVar7 = DAT_00f9da, sVar7 != 0)) {
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 & 0xfdff;
      uVar9 = DAT_00fd62;
      if (((uVar9 & 0x200) != 0) || (uVar9 = DAT_00fd62, (uVar9 & 0x400) != 0)) {
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 | 0x200;
      }
      uVar4 = DAT_00f9d8;
      uVar6 = DAT_00f9da;
      uVar9 = DAT_00f9d6;
      iVar2 = (uint)uVar4 * 3 + (uint)uVar6 * -3 + (uint)uVar9 * -3;
      uVar9 = (ushort)iVar2;
      uVar6 = DAT_00f9d4;
      uVar4 = crank_seg30_hist;
      iVar2 = (uint)uVar4 * 5 +
              CONCAT22(((short)((uint)iVar2 >> 0x10) - (ushort)CARRY2(uVar6,uVar6)) -
                       (ushort)(uVar9 < uVar6 * 2),uVar9 + uVar6 * -2);
      iVar2 = (iVar2 >> 1) + (uint)((ushort)iVar2 & 1);
      if (iVar2 < 0) {
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 | 0x2000;
        iVar2 = CONCAT22(-((short)((uint)iVar2 >> 0x10) + (ushort)((short)iVar2 != 0)),-(short)iVar2
                        );
      }
      else {
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 & 0xdfff;
      }
      local_c = (short)((uint)iVar2 >> 0x10);
      local_e = (ushort)iVar2;
      if (local_c != 0) {
        local_e = 0xffff;
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 | 0x200;
      }
      uVar9 = crank_rpm_x8;
      iVar2 = ((uint)uVar9 * (uint)local_e >> 0xc) +
              (uint)((ushort)((uint)uVar9 * (uint)local_e >> 0xb) & 1);
      uVar9 = (ushort)iVar2;
      if ((short)((uint)iVar2 >> 0x10) != 0) {
        uVar9 = 0xffff;
        uVar4 = DAT_00fd16;
        DAT_00fd16 = uVar4 | 0x200;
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
      uVar8 = DAT_00fd16;
      if ((bool)(((byte)((ushort)uVar8 >> 8) & 0x20) >> 5 ^ bVar1)) {
        if (uVar9 < local_a) {
          uVar8 = lib_sub_u16_floor0(local_a,uVar9);
          crank_accel_a_t15 = uVar8;
          uVar9 = DAT_00fd16;
          DAT_00fd16 = uVar9 & 0xdfff | (ushort)bVar1 << 0xd;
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
          uVar9 = DAT_00fd16;
          DAT_00fd16 = uVar9 | 0x200;
        }
      }
      uVar9 = crank_accel_a_t15;
      uVar4 = crank_rpm_x8;
      iVar2 = ((uint)uVar9 * (uint)uVar4 >> 0xe) +
              (uint)((ushort)((uint)uVar9 * (uint)uVar4 >> 0xd) & 1);
      uVar9 = (ushort)iVar2;
      if ((short)((uint)iVar2 >> 0x10) != 0) {
        uVar9 = 0xffff;
        uVar4 = DAT_00fd16;
        DAT_00fd16 = uVar4 | 0x200;
      }
      uVar4 = crank_rpm_x8;
      iVar2 = ((uint)uVar4 * (uint)uVar9 >> 0xe) +
              (uint)((ushort)((uint)uVar4 * (uint)uVar9 >> 0xd) & 1);
      uVar9 = (ushort)iVar2;
      if ((short)((uint)iVar2 >> 0x10) != 0) {
        uVar9 = 0xffff;
        uVar4 = DAT_00fd16;
        DAT_00fd16 = uVar4 | 0x200;
      }
      uVar9 = (short)((uint)crank_accel_a_gain * (uint)uVar9 >> 0x10) -
              ((short)((uint)crank_accel_a_gain * (uint)uVar9) >> 0xf);
      uVar4 = DAT_00fd16;
      if ((uVar4 & 0x2000) == 0) {
        if (uVar9 < 0x8000) {
          crank_accel_a = uVar9;
        }
        else {
          crank_accel_a = 0x7fff;
          uVar9 = DAT_00fd16;
          DAT_00fd16 = uVar9 | 0x200;
        }
      }
      else if (uVar9 < 0x8001) {
        crank_accel_a = -uVar9;
      }
      else {
        crank_accel_a = 0x8000;
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 | 0x200;
      }
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x400;
    }
  }
  return;
}



//////// crank_accel_adapt_ab_nvm_init @ 1272f0  size 418
// callers: 138c8e

/* WARNING: Removing unreachable block (ram,0x12739c) */
/* WARNING: Removing unreachable block (ram,0x1273a6) */
/* WARNING: Removing unreachable block (ram,0x1273b2) */
/* WARNING: Removing unreachable block (ram,0x1273b6) */
/* WARNING: Removing unreachable block (ram,0x1273ae) */
/* WARNING: Removing unreachable block (ram,0x127372) */
/* WARNING: Removing unreachable block (ram,0x12737c) */
/* WARNING: Removing unreachable block (ram,0x127388) */
/* WARNING: Removing unreachable block (ram,0x12738c) */
/* WARNING: Removing unreachable block (ram,0x127384) */
/* WARNING: Removing unreachable block (ram,0x12734a) */
/* WARNING: Removing unreachable block (ram,0x127354) */
/* WARNING: Removing unreachable block (ram,0x127364) */
/* WARNING: Removing unreachable block (ram,0x127368) */
/* WARNING: Removing unreachable block (ram,0x127360) */
/* WARNING: Removing unreachable block (ram,0x127322) */
/* WARNING: Removing unreachable block (ram,0x12732c) */
/* WARNING: Removing unreachable block (ram,0x12733c) */
/* WARNING: Removing unreachable block (ram,0x127340) */
/* WARNING: Removing unreachable block (ram,0x127338) */
/* WARNING: Removing unreachable block (ram,0x12732e) */
/* WARNING: Removing unreachable block (ram,0x127356) */
/* WARNING: Removing unreachable block (ram,0x12737e) */
/* WARNING: Removing unreachable block (ram,0x1273a8) */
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
      if (((uVar1 & 0x10) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x10) == 0)) {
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
      if (((uVar1 & 8) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 8) == 0)) {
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
      if (((uVar1 & 0x40) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x40) == 0)) {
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
      if (((uVar1 & 0x20) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x20) == 0)) {
        uVar2 = crank_accel_adapt_b_restore;
      }
    }
    nv_write_u16_cs(0xe7c6,uVar2);
  }
  return;
}



//////// crank_accel_a_calc_e334 @ 127492  size 766
// callers: 1391f8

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
  uVar6 = (ushort)(crank_accel_a_gear_mask >> (ushort)bVar4 & 1);
  uVar7 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar5 = PSW;
  uVar7 = fuel_film_flags;
  if ((((((uVar7 & 0x8000) == 0) || (uVar7 = DAT_00fd16, (uVar7 & 0x100) != 0)) ||
       (uVar6 = crank_rpm_word, uVar6 <= crank_accel_b_rpm_min)) ||
      ((crank_accel_b_rpm_max <= uVar6 || ((uVar5 & 0x40) == 0)))) ||
     (((uVar7 = DAT_00fd1e, (uVar7 & 0x400) == 0 || (uVar7 = DAT_00fd1e, (uVar7 & 0x200) != 0)) &&
      (uVar6 = CONCAT11((char)(uVar6 >> 8),cfg_opt_013b) & 0xff08, (cfg_opt_013b & 8) != 0)))) {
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
    uVar7 = (ushort)((uint)crank_accel_a_scale * ((uint)local_16 * (uint)uVar6 >> 8 & 0xffff) >> 8);
    uVar6 = DAT_00fd16;
    if ((uVar6 & 0x1000) == 0) {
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
      if (local_12 < DAT_10ac2c) {
        if ((short)uVar6 < 0) {
          uVar7 = -uVar6;
        }
        else {
          uVar7 = uVar6;
        }
        iVar2 = (uint)uVar7 * 8;
        uVar8 = lib_div_u32_u16_sat((short)iVar2,(short)((uint)iVar2 >> 0x10),DAT_10ac2c,iVar2);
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
      if ((DAT_10ac2c <= uVar6) && (uVar7 = crank_accel_adapt_b_cnt, DAT_10ac2c <= uVar7)) {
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
        if ((sVar1 < DAT_10ac26) &&
           (((DAT_10ac24 < sVar1 && (sVar1 = crank_accel_adapt_b, sVar1 < DAT_10ac26)) &&
            (DAT_10ac24 < sVar1)))) {
          local_1c = 1;
        }
        else {
          local_1c = 0;
        }
        uVar6 = nv_write_u8_cs(0xe7f1,local_1c);
      }
    }
    else {
      uVar8 = lib_mul_s16_u16_hi(uVar6,(ushort)crank_accel_ab_learn_gain << 8);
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
      if (((sVar1 < DAT_10ac26) && (DAT_10ac24 < sVar1)) &&
         ((sVar1 = crank_accel_adapt_b, sVar1 < DAT_10ac26 && (DAT_10ac24 < sVar1)))) {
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



//////// crank_accel_adapt_c_nvm_init @ 127790  size 220
// callers: 138c8e

/* WARNING: Removing unreachable block (ram,0x1277da) */
/* WARNING: Removing unreachable block (ram,0x1277e2) */
/* WARNING: Removing unreachable block (ram,0x1277ee) */
/* WARNING: Removing unreachable block (ram,0x1277f2) */
/* WARNING: Removing unreachable block (ram,0x1277ea) */
/* WARNING: Removing unreachable block (ram,0x1277b2) */
/* WARNING: Removing unreachable block (ram,0x1277bc) */
/* WARNING: Removing unreachable block (ram,0x1277cc) */
/* WARNING: Removing unreachable block (ram,0x1277d0) */
/* WARNING: Removing unreachable block (ram,0x1277c8) */
/* WARNING: Removing unreachable block (ram,0x1277be) */
/* WARNING: Removing unreachable block (ram,0x1277e4) */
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
      if (((uVar1 & 0x80) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x80) == 0)) {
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
      if (((uVar1 & 0x100) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x100) == 0)) {
        uVar2 = crank_accel_adapt_c_restore;
      }
    }
    nv_write_u16_cs(0xe7c8,uVar2);
  }
  return;
}



//////// crank_accel_adapt_e7c8 @ 12786c  size 512
// callers: 1391f8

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
  if ((((((uVar4 & 0x8000) == 0) || (uVar4 = DAT_00fd16, (uVar4 & 0x100) != 0)) ||
       (uVar4 = DAT_00fd16, (uVar4 & 0x200) != 0)) ||
      ((uVar4 = crank_rpm_word, uVar4 <= DAT_10ac2e || (crank_accel_c_rpm_max <= uVar4)))) ||
     ((((uVar4 = DAT_00fd1e, (uVar4 & 0x400) == 0 || (uVar4 = DAT_00fd1e, (uVar4 & 0x200) != 0)) &&
       ((cfg_opt_013b & 8) != 0)) || (cVar2 = crank_accel_adapt_ab_learned, cVar2 == '\0')))) {
    crank_accel_a_pairdiff = 0;
  }
  else {
    uVar4 = DAT_00fd16;
    if ((uVar4 & 0x2000) == 0) {
      local_16 = crank_accel_a_t15;
      local_14 = 0;
    }
    else {
      sVar6 = crank_accel_a_t15;
      local_16 = -sVar6;
      local_14 = -(ushort)(sVar6 != 0);
    }
    uVar4 = DAT_00fd16;
    if ((uVar4 & 0x1000) == 0) {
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
      uVar3 = lib_mul_s16_u16_hi(uVar5,(ushort)crank_accel_c_learn_gain << 8);
      uVar5 = crank_accel_adapt_c_work;
      uVar4 = lib_add_s16_sat(uVar3,uVar5,uVar3);
      crank_accel_adapt_c_work = uVar4;
      nv_write_u16_cs(0xe7c8,((short)(uVar4 & 4) >> 2) + ((short)uVar4 >> 3));
    }
  }
  return;
}



//////// crank_accel_a_state_reset @ 127a6c  size 30
// callers: 126d2a 126d3c 127012

/* [med/b20] clear E32A/E32C/E32E/E330/E332 and FD1C.5/.6 (set .5/.6 invalid) */

void crank_accel_a_state_reset(void)

{
  ushort uVar1;
  
  crank_accel_a = 0;
  crank_accel_a_t20 = 0;
  crank_accel_a_t15 = 0;
  crank_accel_a_tmp1 = 0;
  crank_accel_a_tmp2 = 0;
  uVar1 = DAT_00fd16;
  DAT_00fd16 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd16;
  DAT_00fd16 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd16;
  DAT_00fd16 = uVar1 | 0x100;
  uVar1 = DAT_00fd16;
  DAT_00fd16 = uVar1 | 0x200;
  return;
}



//////// os_init_stub_nop2 @ 127a8a  size 2
// callers: 12c516

/* [high/b20] empty init-list1 stub */

void os_init_stub_nop2(void)

{
  return;
}



//////// crank_accel_b_reset_hook1 @ 127a8c  size 6
// callers: 12c3ca

/* [med/b20] init-list1 hook: reset channel-B accel state (calls 128608) */

void crank_accel_b_reset_hook1(void)

{
  crank_accel_b_state_reset();
  return;
}



//////// crank_accel_b_reset_hook2 @ 127a92  size 6
// callers: 12c5e8

/* [med/b20] init-list2 hook: reset channel-B accel state (calls 128608) */

void crank_accel_b_reset_hook2(void)

{
  crank_accel_b_state_reset();
  return;
}



//////// crank_accel_adapt_de_nvm_init @ 127a98  size 638
// callers: 138c8e

/* WARNING: Removing unreachable block (ram,0x127bae) */
/* WARNING: Removing unreachable block (ram,0x127bb8) */
/* WARNING: Removing unreachable block (ram,0x127bc4) */
/* WARNING: Removing unreachable block (ram,0x127bc8) */
/* WARNING: Removing unreachable block (ram,0x127bc0) */
/* WARNING: Removing unreachable block (ram,0x127b84) */
/* WARNING: Removing unreachable block (ram,0x127b8e) */
/* WARNING: Removing unreachable block (ram,0x127b9a) */
/* WARNING: Removing unreachable block (ram,0x127b9e) */
/* WARNING: Removing unreachable block (ram,0x127b96) */
/* WARNING: Removing unreachable block (ram,0x127afa) */
/* WARNING: Removing unreachable block (ram,0x127b0a) */
/* WARNING: Removing unreachable block (ram,0x127b1a) */
/* WARNING: Removing unreachable block (ram,0x127b1e) */
/* WARNING: Removing unreachable block (ram,0x127b16) */
/* WARNING: Removing unreachable block (ram,0x127ad0) */
/* WARNING: Removing unreachable block (ram,0x127adc) */
/* WARNING: Removing unreachable block (ram,0x127aec) */
/* WARNING: Removing unreachable block (ram,0x127af0) */
/* WARNING: Removing unreachable block (ram,0x127ae8) */
/* WARNING: Removing unreachable block (ram,0x127b36) */
/* WARNING: Removing unreachable block (ram,0x127b2a) */
/* WARNING: Removing unreachable block (ram,0x127b34) */
/* WARNING: Removing unreachable block (ram,0x127b44) */
/* WARNING: Removing unreachable block (ram,0x127b48) */
/* WARNING: Removing unreachable block (ram,0x127b40) */
/* WARNING: Removing unreachable block (ram,0x127b52) */
/* WARNING: Removing unreachable block (ram,0x127b5e) */
/* WARNING: Removing unreachable block (ram,0x127b5c) */
/* WARNING: Removing unreachable block (ram,0x127b6c) */
/* WARNING: Removing unreachable block (ram,0x127b70) */
/* WARNING: Removing unreachable block (ram,0x127b68) */
/* WARNING: Removing unreachable block (ram,0x127ade) */
/* WARNING: Removing unreachable block (ram,0x127b0c) */
/* WARNING: Removing unreachable block (ram,0x127b90) */
/* WARNING: Removing unreachable block (ram,0x127bba) */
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
        crank_accel_adapt_d_work = DAT_10ac54;
      }
      else {
        uVar1 = nvm_reset_req_word;
        if (((uVar1 & 0x2000) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x2000) == 0)) {
          crank_accel_adapt_d_work = DAT_10ac54;
        }
      }
      if (param_1 == 0) {
        crank_accel_adapt_e_work = crank_accel_adapt_de_default << 4;
      }
      else if (param_1 == 1) {
        crank_accel_adapt_e_work = DAT_10ac56;
      }
      else {
        uVar1 = nvm_reset_req_word;
        if (((uVar1 & 0x1000) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x1000) == 0)) {
          crank_accel_adapt_e_work = DAT_10ac56;
        }
      }
    }
    else {
      if (param_1 == 0) {
        crank_accel_adapt_d_work = 0xffff;
      }
      else if (param_1 == 1) {
        crank_accel_adapt_d_work = DAT_10ac54;
      }
      else {
        uVar1 = nvm_reset_req_word;
        if (((uVar1 & 0x2000) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x2000) == 0)) {
          crank_accel_adapt_d_work = DAT_10ac54;
        }
      }
      if (param_1 == 0) {
        crank_accel_adapt_e_work = 0xffff;
      }
      else if (param_1 == 1) {
        crank_accel_adapt_e_work = DAT_10ac56;
      }
      else {
        uVar1 = nvm_reset_req_word;
        if (((uVar1 & 0x1000) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x1000) == 0)) {
          crank_accel_adapt_e_work = DAT_10ac56;
        }
      }
    }
    if (param_1 == 0) {
      uVar3 = crank_accel_adapt_de_default;
    }
    else if (param_1 == 1) {
      uVar3 = DAT_10ac50;
    }
    else {
      uVar1 = nvm_reset_req_word;
      if (((uVar1 & 0x8000) != 0) && (uVar1 = DAT_00fda6, (uVar1 & 0x8000) == 0)) {
        uVar3 = DAT_10ac50;
      }
    }
    nv_write_u16_cs(0xe7ca,uVar3);
    if (param_1 == 0) {
      uVar2 = crank_accel_adapt_de_default;
    }
    else if (param_1 == 1) {
      uVar2 = DAT_10ac52;
    }
    else {
      uVar3 = nvm_reset_req_word;
      if (((uVar3 & 0x4000) != 0) && (uVar3 = DAT_00fda6, (uVar3 & 0x4000) == 0)) {
        uVar2 = DAT_10ac52;
      }
    }
    nv_write_u16_cs(0xe7cc,uVar2);
  }
  return;
}



//////// crank_accel_b_calc_e33a @ 127d16  size 436
// callers: 139148

/* [med/b20] per-180deg crank angular accel E33A from seg30 hist*RPMx8, minus adaptive E7CA/E7CC
   (phase-test input) */

void crank_accel_b_calc_e33a(void)

{
  bool bVar1;
  uint uVar2;
  short sVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  short local_8;
  short local_6;
  
  uVar9 = DAT_00fd62;
  if ((((uVar9 & 0x800) == 0) || (uVar9 = crank_rpm_word, uVar9 <= crank_accel_b2_rpm_min)) ||
     (crank_accel_b2_rpm_max <= uVar9)) {
    uVar9 = DAT_00fd16;
    if ((uVar9 & 0x8000) != 0) {
      crank_accel_b_state_reset();
    }
  }
  else {
    uVar9 = immo_comm_flags;
    immo_comm_flags = uVar9 & 0xfffb;
    uVar9 = DAT_00fd16;
    DAT_00fd16 = uVar9 & 0x7fff;
    uVar9 = DAT_00fd16;
    DAT_00fd16 = uVar9 & 0xbfff;
    uVar9 = DAT_00fd62;
    if ((uVar9 & 0x200) != 0) {
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x4000;
    }
    uVar4 = crank_seg30_hist;
    uVar6 = DAT_00f9d2;
    uVar8 = DAT_00f9d8;
    uVar9 = (uVar4 - uVar6) + uVar8;
    uVar7 = DAT_00f9d4;
    local_8 = uVar9 - uVar7;
    local_6 = ((ushort)CARRY2(uVar4 - uVar6,uVar8) - (ushort)(uVar4 < uVar6)) -
              (ushort)(uVar9 < uVar7);
    uVar9 = PSW;
    if ((uVar9 & 1) == 0) {
      uVar9 = immo_comm_flags;
      immo_comm_flags = uVar9 & 0xfffe;
    }
    else {
      uVar9 = immo_comm_flags;
      immo_comm_flags = uVar9 | 1;
      bVar1 = local_8 != 0;
      local_8 = -local_8;
      local_6 = -(local_6 + (ushort)bVar1);
    }
    if (local_6 == 0) {
      crank_accel_b_seg = local_8;
    }
    else {
      crank_accel_b_seg = 0xffff;
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x4000;
    }
    uVar9 = crank_accel_b_seg;
    uVar4 = crank_rpm_x8;
    uVar2 = (uint)uVar9 * (uint)uVar4 >> 0xc;
    if ((short)(uVar2 >> 0x10) == 0) {
      crank_accel_b_seg = (short)uVar2;
    }
    else {
      crank_accel_b_seg = 0xffff;
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x4000;
    }
    cVar5 = crank_cyl_seg;
    if ((cVar5 == '\0') || (cVar5 == '\x02')) {
      uVar9 = crank_accel_adapt_e;
    }
    else {
      uVar9 = crank_accel_adapt_d;
    }
    uVar4 = immo_comm_flags;
    if ((uVar4 & 1) == 0) {
      sVar3 = crank_accel_b_seg;
      crank_accel_b_seg = sVar3 + uVar9;
      uVar9 = PSW;
      if ((uVar9 & 2) != 0) {
        crank_accel_b_seg = 0xffff;
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 | 0x4000;
      }
    }
    else {
      uVar4 = crank_accel_b_seg;
      if (uVar9 < uVar4) {
        sVar3 = crank_accel_b_seg;
        crank_accel_b_seg = sVar3 - uVar9;
      }
      else {
        sVar3 = crank_accel_b_seg;
        crank_accel_b_seg = uVar9 - sVar3;
        uVar9 = immo_comm_flags;
        immo_comm_flags = uVar9 & 0xfffe;
      }
    }
    uVar9 = crank_accel_b_seg;
    uVar4 = crank_rpm_x8;
    uVar2 = (uint)uVar9 * (uint)uVar4 >> 0xe;
    uVar9 = (ushort)uVar2;
    if ((short)(uVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar4 = DAT_00fd16;
      DAT_00fd16 = uVar4 | 0x4000;
    }
    uVar4 = crank_rpm_x8;
    uVar2 = (uint)uVar4 * (uint)uVar9 >> 0xe;
    uVar9 = (ushort)uVar2;
    if ((short)(uVar2 >> 0x10) != 0) {
      uVar9 = 0xffff;
      uVar4 = DAT_00fd16;
      DAT_00fd16 = uVar4 | 0x4000;
    }
    uVar9 = (ushort)((uint)crank_accel_b_gain * (uint)uVar9 >> 0x10);
    uVar4 = immo_comm_flags;
    if ((uVar4 & 1) == 0) {
      if (uVar9 < 0x8000) {
        crank_accel_180 = uVar9;
      }
      else {
        crank_accel_180 = 0x7fff;
        uVar9 = DAT_00fd16;
        DAT_00fd16 = uVar9 | 0x4000;
      }
    }
    else if (uVar9 < 0x8001) {
      crank_accel_180 = -uVar9;
    }
    else {
      crank_accel_180 = 0x8000;
      uVar9 = DAT_00fd16;
      DAT_00fd16 = uVar9 | 0x4000;
    }
    uVar9 = DAT_00fd16;
    DAT_00fd16 = uVar9 | 0x8000;
  }
  return;
}



//////// crank_accel_b_calc_e348 @ 127eca  size 420
// callers: 1391f8

/* [low/b20] channel-B second term E346 from prior segment accel; E348 = E33A + E346 */

void crank_accel_b_calc_e348(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  uint uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined2 uVar7;
  ushort uVar8;
  ushort uVar9;
  undefined2 uVar10;
  ushort uVar11;
  
  uVar11 = DAT_00fd16;
  if ((uVar11 & 0x8000) != 0) {
    uVar11 = DAT_00fd62;
    if ((uVar11 & 0x800) == 0) {
      crank_accel_b_state_reset();
    }
    else {
      uVar11 = crank_rpm_word;
      if (uVar11 < crank_accel_b2_rpm_thr) {
        sVar2 = crank_accel_b_prev_be;
        if (sVar2 != 0) {
          uVar11 = immo_comm_flags;
          immo_comm_flags = uVar11 & 0xfffd;
          uVar11 = DAT_00fd62;
          if ((uVar11 & 0x400) != 0) {
            uVar11 = immo_comm_flags;
            immo_comm_flags = uVar11 | 2;
          }
          uVar6 = crank_accel_b_prev_c0;
          uVar5 = crank_accel_b_prev_be;
          uVar8 = DAT_00f9da;
          uVar11 = (uVar6 - uVar5) + uVar8;
          uVar9 = DAT_00f9dc;
          uVar1 = uVar11 - uVar9;
          sVar2 = ((ushort)CARRY2(uVar6 - uVar5,uVar8) - (ushort)(uVar6 < uVar5)) -
                  (ushort)(uVar11 < uVar9);
          if ((sVar2 < 0) || ((sVar2 < 1 && (uVar1 < 0x8000)))) {
            if ((sVar2 < 0) && ((sVar2 < -1 || (uVar1 < 0x8000)))) {
              crank_accel_b_term2 = 0x8000;
              uVar11 = immo_comm_flags;
              immo_comm_flags = uVar11 | 2;
            }
            else {
              crank_accel_b_term2 = uVar1;
            }
          }
          else {
            crank_accel_b_term2 = 0x7fff;
            uVar11 = immo_comm_flags;
            immo_comm_flags = uVar11 | 2;
          }
          sVar2 = crank_accel_b_term2;
          if (sVar2 < 0) {
            uVar11 = -sVar2;
          }
          else {
            uVar11 = crank_accel_b_term2;
          }
          uVar1 = crank_rpm_x8;
          uVar4 = (uint)uVar1 * (uint)uVar11 >> 0xc;
          if (((short)(uVar4 >> 0x10) == 0) && ((uVar4 & 0x8000) == 0)) {
            uVar11 = (ushort)uVar4;
          }
          else {
            uVar11 = 0x7fff;
            uVar1 = immo_comm_flags;
            immo_comm_flags = uVar1 | 2;
          }
          uVar1 = crank_rpm_x8;
          uVar4 = (uint)uVar1 * (uint)uVar11 >> 0xe;
          if (((short)(uVar4 >> 0x10) == 0) && ((uVar4 & 0x8000) == 0)) {
            uVar11 = (ushort)uVar4;
          }
          else {
            uVar11 = 0x7fff;
            uVar1 = immo_comm_flags;
            immo_comm_flags = uVar1 | 2;
          }
          uVar1 = crank_rpm_x8;
          uVar4 = (uint)uVar1 * (uint)uVar11 >> 0xe;
          if (((short)(uVar4 >> 0x10) == 0) && ((uVar4 & 0x8000) == 0)) {
            uVar11 = (ushort)uVar4;
          }
          else {
            uVar11 = 0x7fff;
            uVar1 = immo_comm_flags;
            immo_comm_flags = uVar1 | 2;
          }
          sVar3 = (short)((uint)crank_accel_b_gain * (uint)uVar11 >> 0x10);
          if (sVar2 < 0) {
            crank_accel_b_term2 = -sVar3;
          }
          else {
            crank_accel_b_term2 = sVar3;
          }
          uVar10 = crank_accel_180;
          uVar7 = crank_accel_b_term2;
          uVar10 = lib_add_s16_sat(uVar10,uVar7,uVar4);
          crank_accel_b_sum = uVar10;
          uVar11 = immo_comm_flags;
          immo_comm_flags = uVar11 | 4;
        }
      }
      else {
        crank_accel_b_term2 = 0;
        uVar10 = crank_accel_180;
        crank_accel_b_sum = uVar10;
        uVar11 = immo_comm_flags;
        immo_comm_flags = uVar11 | 4;
      }
      uVar10 = DAT_00f9da;
      crank_accel_b_prev_be = uVar10;
      uVar10 = DAT_00f9dc;
      crank_accel_b_prev_c0 = uVar10;
    }
  }
  return;
}


