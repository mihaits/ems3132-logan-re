
//////// ccp_cold_start_event @ 120000  size 122
// callers: 11ef6c

/* [high/e3_d] CCP init at start-up: resource availability 0xB804 (3 if FD56.2 else 2), resume DAQ
   restart, sends CCP event message FE 20 (cold-start request); replaces wrong port name
   obd_m02_sub00_case */

undefined2 ccp_cold_start_event(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar4 = ssc_state_flags;
  if ((uVar4 & 4) == 0) {
    DAT_10f804 = 2;
  }
  else {
    DAT_10f804 = 3;
  }
  cVar2 = ccp_resume_req;
  if (cVar2 == '\0') {
    uVar3 = 0;
  }
  else {
    DAT_10f807 = 4;
    uVar4 = 0;
    do {
      uVar1 = (short)&DAT_10bef4 + uVar4 * 8;
      if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x108000) == '\x03') {
        *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 1;
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < 6);
    ccp_dto_len = 3;
    ccp_crm_buf = 0xfe;
    DAT_00c0a9 = 0x20;
    DAT_00c0aa = 0;
    DAT_00c0af = 0x55;
    DAT_00c0ae = 0x55;
    DAT_00c0ad = 0x55;
    DAT_00c0ac = 0x55;
    DAT_00c0ab = 0x55;
    uVar3 = ccp_send_crm();
  }
  return uVar3;
}



//////// ccp_cro_process @ 12007a  size 164
// callers: 120ed2
// DECOMPILE FAILED: Low-level Error: Bad instruction count exceeded:
    ...
    No pcode could be generated at address: r0x12fddb

//////// ccp_cmd_connect @ 12011e  size 44
// callers: 

/* [high/e3_d] CCP 0x01 CONNECT (connected state): station address 0x0001 -> ack, other address ->
   disconnect (0xC018=0) */

undefined2 ccp_cmd_connect(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  undefined2 uVar5;
  
  bVar3 = ccp_cro_len;
  if (3 < bVar3) {
    uVar2 = DAT_00c0a1;
    uVar1 = DAT_00c0a0;
    if (CONCAT11(uVar2,uVar1) == 1) {
      ccp_dto_len = 3;
    }
    else {
      ccp_connected = 0;
    }
  }
  cVar4 = DAT_00c0a9;
  if (cVar4 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar1 = DAT_00c09f;
  DAT_00c0aa = uVar1;
  cVar4 = ccp_dto_len;
  if (cVar4 == '\0') {
    uVar5 = 0;
  }
  else {
    uVar5 = ccp_send_crm();
  }
  return uVar5;
}



//////// ccp_cmd_set_mta @ 12014a  size 126
// callers: 

/* [high/e3_d] CCP 0x02 SET_MTA: MTA0 (0xBF48/4A) or MTA1 (0xBF4C/4E) = 32-bit address, ext must be
   0 */

undefined2 ccp_cmd_set_mta(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uStack0000;
  undefined2 uStack0002;
  
  bVar2 = ccp_cro_len;
  if (bVar2 < 8) {
    DAT_00c0a9 = 0x31;
  }
  else {
    bVar2 = DAT_00c0a0;
    if ((bVar2 < 2) && (cVar3 = DAT_00c0a1, cVar3 == '\0')) {
      uVar4 = DAT_00c0a5;
      uVar1 = DAT_00c0a4;
      uStack0002 = CONCAT11(uVar4,uVar1);
      uVar4 = DAT_00c0a3;
      uVar1 = DAT_00c0a2;
      uStack0000 = CONCAT11(uVar4,uVar1);
      if (bVar2 == 0) {
        DAT_10ff48 = uStack0000;
        DAT_10ff4a = uStack0002;
      }
      else if (bVar2 == 1) {
        DAT_10ff4c = uStack0000;
        DAT_10ff4e = uStack0002;
      }
      ccp_dto_len = 3;
    }
    else {
      DAT_00c0a9 = 0x32;
    }
  }
  cVar3 = DAT_00c0a9;
  if (cVar3 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar1 = DAT_00c09f;
  DAT_00c0aa = uVar1;
  cVar3 = ccp_dto_len;
  if (cVar3 == '\0') {
    uVar5 = 0;
  }
  else {
    uVar5 = ccp_send_crm();
  }
  return uVar5;
}



//////// ccp_cmd_dnload @ 1201c8  size 388
// callers: 

/* [high/e3_d] CCP 0x03 DNLOAD: write 1-5 bytes at MTA0 after write-permission check, returns new
   MTA0 */

undefined2 ccp_cmd_dnload(void)

{
  bool bVar1;
  ushort uVar2;
  uint3 uVar3;
  short sVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined1 uVar7;
  char cVar8;
  byte bVar9;
  undefined2 uVar10;
  ushort uVar11;
  undefined2 uStack0004;
  undefined2 uStack0006;
  
  bVar6 = DAT_00c0a0;
  if (bVar6 < 6) {
    bVar9 = ccp_cro_len;
    bVar6 = DAT_00c0a0;
    if (bVar6 + 3 <= (ushort)bVar9) {
      bVar6 = DAT_00c0a0;
      uVar2 = (ushort)bVar6;
      if ((uVar2 == 0) ||
         (bVar9 = ccp_mem_access_check(DAT_10ff48,DAT_10ff4a,uVar2,1), (bVar9 & DAT_10f806) != 0)) {
        if (uVar2 != 0) {
          uVar11 = DAT_00fd10;
          if ((uVar11 & 0x800) != 0) {
            uVar11 = ccp_page_ofs_lo;
            sVar4 = ccp_page_ofs_hi;
            bVar1 = CARRY2(DAT_10ff48,uVar11);
            DAT_10ff48 = DAT_10ff48 + uVar11;
            DAT_10ff4a = DAT_10ff4a + sVar4 + (ushort)bVar1;
          }
          if (((DAT_10ff48 & 1) == 0) && ((bVar6 & 1) == 0)) {
            if (uVar2 == 4) {
              uVar7 = DAT_00c0a4;
              uVar5 = DAT_00c0a3;
              uStack0006 = CONCAT11(uVar7,uVar5);
              uVar7 = DAT_00c0a2;
              uVar5 = DAT_00c0a1;
              uStack0004 = CONCAT11(uVar7,uVar5);
              ccp_far_write_dword(DAT_10ff48,DAT_10ff4a,uStack0004,uStack0006);
              bVar1 = 0xfffb < DAT_10ff48;
              DAT_10ff48 = DAT_10ff48 + 4;
              DAT_10ff4a = DAT_10ff4a + (ushort)bVar1;
            }
            else {
              for (uVar11 = 1; uVar11 <= uVar2; uVar11 = uVar11 + 2) {
                uStack0004 = CONCAT11((&DAT_00c0a1)[uVar11],(&DAT_00c0a0)[uVar11]);
                *(undefined2 *)((uint3)DAT_10ff48 - 0x10000) = uStack0004;
                bVar1 = 0xfffd < DAT_10ff48;
                DAT_10ff48 = DAT_10ff48 + 2;
                DAT_10ff4a = DAT_10ff4a + (ushort)bVar1;
              }
            }
          }
          else {
            for (uVar11 = 1; uVar11 <= uVar2; uVar11 = uVar11 + 1) {
              DAT_10ff4a = (DAT_10ff4a + 1) - (ushort)(DAT_10ff48 != 0xffff);
              uVar3 = (uint3)DAT_10ff48;
              DAT_10ff48 = DAT_10ff48 + 1;
              *(undefined1 *)(uVar3 - 0x10000) = (&DAT_00c0a0)[uVar11];
            }
          }
          uVar2 = DAT_00fd10;
          if ((uVar2 & 0x800) != 0) {
            uVar2 = ccp_page_ofs_lo;
            sVar4 = ccp_page_ofs_hi;
            bVar1 = DAT_10ff48 < uVar2;
            DAT_10ff48 = DAT_10ff48 - uVar2;
            DAT_10ff4a = (DAT_10ff4a - sVar4) - (ushort)bVar1;
          }
          DAT_10f808 = DAT_10ff32;
          DAT_10f809 = DAT_10ff33;
          DAT_10f80a = DAT_10ff34;
          DAT_10f80b = DAT_10ff35;
        }
        DAT_00c0ab = 0;
        DAT_00c0af = DAT_10ff4a._1_1_;
        DAT_00c0ae = (undefined1)DAT_10ff4a;
        DAT_00c0ad = DAT_10ff48._1_1_;
        DAT_00c0ac = (undefined1)DAT_10ff48;
        ccp_dto_len = 8;
      }
      else {
        DAT_00c0a9 = 0x33;
      }
      goto LAB_120ea2;
    }
  }
  DAT_00c0a9 = 0x31;
LAB_120ea2:
  cVar8 = DAT_00c0a9;
  if (cVar8 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar5 = DAT_00c09f;
  DAT_00c0aa = uVar5;
  cVar8 = ccp_dto_len;
  if (cVar8 == '\0') {
    uVar10 = 0;
  }
  else {
    uVar10 = ccp_send_crm();
  }
  return uVar10;
}



//////// ccp_cmd_upload @ 12034c  size 172
// callers: 

/* [high/e3_d] CCP 0x04 UPLOAD: read 1-5 bytes from MTA0 after read-permission check */

undefined2 ccp_cmd_upload(void)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  undefined1 uVar4;
  char cVar5;
  byte bVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  bVar6 = ccp_cro_len;
  if (bVar6 < 3) {
    DAT_00c0a9 = 0x31;
  }
  else {
    uVar4 = DAT_00c0a0;
    bVar6 = ccp_mem_access_check(DAT_10ff48,DAT_10ff4a,uVar4,0);
    if ((bVar6 == 0) || ((DAT_10f806 & bVar6) != 0)) {
      bVar6 = DAT_00c0a0;
      uVar2 = (ushort)bVar6;
      if ((uVar2 == 0) || (5 < uVar2)) {
        DAT_00c0a9 = 0x32;
      }
      else {
        uVar8 = DAT_00fd10;
        if ((uVar8 & 0x800) != 0) {
          uVar8 = ccp_page_ofs_lo;
          sVar3 = ccp_page_ofs_hi;
          bVar1 = CARRY2(DAT_10ff48,uVar8);
          DAT_10ff48 = DAT_10ff48 + uVar8;
          DAT_10ff4a = DAT_10ff4a + sVar3 + (ushort)bVar1;
        }
        for (uVar8 = 0; uVar8 < uVar2; uVar8 = uVar8 + 1) {
          (&DAT_00c0ab)[uVar8] = *(undefined1 *)((uint3)DAT_10ff48 - 0x10000);
          bVar1 = DAT_10ff48 != 0xffff;
          DAT_10ff48 = DAT_10ff48 + 1;
          DAT_10ff4a = (DAT_10ff4a + 1) - (ushort)bVar1;
        }
        uVar2 = DAT_00fd10;
        if ((uVar2 & 0x800) != 0) {
          uVar2 = ccp_page_ofs_lo;
          sVar3 = ccp_page_ofs_hi;
          bVar1 = DAT_10ff48 < uVar2;
          DAT_10ff48 = DAT_10ff48 - uVar2;
          DAT_10ff4a = (DAT_10ff4a - sVar3) - (ushort)bVar1;
        }
        cVar5 = DAT_00c0a0;
        ccp_dto_len = cVar5 + '\x03';
      }
    }
    else {
      DAT_00c0a9 = 0x33;
    }
  }
  cVar5 = DAT_00c0a9;
  if (cVar5 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar4 = DAT_00c09f;
  DAT_00c0aa = uVar4;
  cVar5 = ccp_dto_len;
  if (cVar5 == '\0') {
    uVar7 = 0;
  }
  else {
    uVar7 = ccp_send_crm();
  }
  return uVar7;
}



//////// ccp_cmd_test @ 1203f8  size 38
// callers: 

/* [high/e3_d] CCP 0x05 TEST: ack if station address = 0x0001 */

undefined2 ccp_cmd_test(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  undefined2 uVar5;
  
  bVar3 = ccp_cro_len;
  if (3 < bVar3) {
    uVar2 = DAT_00c0a1;
    uVar1 = DAT_00c0a0;
    if (CONCAT11(uVar2,uVar1) == 1) {
      ccp_dto_len = 3;
    }
  }
  cVar4 = DAT_00c0a9;
  if (cVar4 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar1 = DAT_00c09f;
  DAT_00c0aa = uVar1;
  cVar4 = ccp_dto_len;
  if (cVar4 == '\0') {
    uVar5 = 0;
  }
  else {
    uVar5 = ccp_send_crm();
  }
  return uVar5;
}



//////// ccp_cmd_start_stop @ 12041e  size 290
// callers: 

/* [high/e3_d] CCP 0x06 START_STOP: stop/start/prepare one DAQ list (state record 0xBEF4+8n) */

undefined1 ccp_cmd_start_stop(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  char cVar4;
  undefined1 uVar5;
  ushort uVar6;
  undefined1 extraout_RL5;
  undefined1 uVar7;
  
  bVar3 = ccp_cro_len;
  if (bVar3 < 8) {
    DAT_00c0a9 = 0x31;
    goto LAB_120ea2;
  }
  if ((DAT_10f806 & 2) == 0) {
    DAT_00c0a9 = 0x33;
    goto LAB_120ea2;
  }
  uVar7 = DAT_00c0a1;
  uVar6 = ccp_daq_list_index(uVar7);
  uVar6 = uVar6 & 0xff;
  uVar5 = DAT_00c0a5;
  uVar7 = DAT_00c0a4;
  sVar1 = CONCAT11(uVar5,uVar7);
  cVar2 = DAT_00c0a0;
  if (cVar2 == '\0') {
LAB_120478:
    if (uVar6 < 6) {
      if ((1 << uVar6 & DAT_10f80c) == 0) {
        DAT_00c0a9 = 0x22;
      }
      else {
        cVar2 = DAT_00c0a0;
        if (cVar2 == '\0') {
          uVar6 = uVar6 << 3;
          *(undefined1 *)((uint3)uVar6 + 0x10fef4) = 0;
          *(undefined2 *)((uint3)uVar6 + 0x10fefa) = 0;
          *(undefined2 *)((uint3)uVar6 + 0x10fef8) = 0;
          *(undefined1 *)((uint3)uVar6 + 0x10fef6) = 0;
          *(undefined1 *)((uint3)uVar6 + 0x10fef5) = 0;
        }
        else if (cVar2 == '\x01') {
          uVar6 = uVar6 << 3;
          *(undefined1 *)((uint3)uVar6 + 0x10fef4) = 1;
          uVar7 = DAT_00c0a2;
          *(undefined1 *)((uint3)uVar6 + 0x10fef5) = uVar7;
          *(undefined1 *)((uint3)uVar6 + 0x10fef6) = 0;
          *(short *)((uint3)uVar6 + 0x10fef8) = sVar1;
          *(undefined2 *)((uint3)uVar6 + 0x10fefa) = 0;
        }
        else if (cVar2 == '\x02') {
          uVar6 = uVar6 << 3;
          *(undefined1 *)((uint3)uVar6 + 0x10fef4) = 2;
          uVar7 = DAT_00c0a2;
          *(undefined1 *)((uint3)uVar6 + 0x10fef5) = uVar7;
          *(undefined1 *)((uint3)uVar6 + 0x10fef6) = 0;
          *(short *)((uint3)uVar6 + 0x10fef8) = sVar1;
          *(undefined2 *)((uint3)uVar6 + 0x10fefa) = 0;
        }
        ccp_dto_len = 3;
      }
    }
    else {
      DAT_00c0a9 = 0x33;
    }
  }
  else {
    if ((cVar2 == '\x01') || (cVar2 == '\x02')) {
      cVar2 = DAT_00c0a1;
      cVar4 = DAT_00c0a3;
      if ((cVar2 == cVar4) &&
         ((bVar3 = DAT_00c0a2, bVar3 <= *(byte *)((uint3)(uVar6 * 6) + 0x1114b2) && (sVar1 != 0))))
      goto LAB_120478;
    }
    DAT_00c0a9 = 0x32;
  }
LAB_120ea2:
  cVar2 = DAT_00c0a9;
  if (cVar2 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar7 = DAT_00c09f;
  DAT_00c0aa = uVar7;
  cVar2 = ccp_dto_len;
  if (cVar2 == '\0') {
    uVar7 = 0;
  }
  else {
    ccp_send_crm();
    uVar7 = extraout_RL5;
  }
  return uVar7;
}



//////// ccp_cmd_disconnect @ 120540  size 108
// callers: 

/* [high/e3_d] CCP 0x07 DISCONNECT: end-session clears privileges, cal-page offset, DAQ lists (or
   resume-mode keep), 0xC018=0 */

undefined2 ccp_cmd_disconnect(void)

{
  ushort uVar1;
  undefined1 uVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  bVar5 = ccp_cro_len;
  if (bVar5 < 6) {
    DAT_00c0a9 = 0x31;
  }
  else {
    uVar4 = DAT_00c0a3;
    uVar2 = DAT_00c0a2;
    if (CONCAT11(uVar4,uVar2) == 1) {
      cVar3 = DAT_00c0a0;
      if (cVar3 == '\x01') {
        DAT_10f806 = 0;
        uVar7 = DAT_00fd10;
        DAT_00fd10 = uVar7 & 0xf7ff;
        ccp_page_ofs_lo = 0;
        ccp_page_ofs_hi = 0;
        uVar7 = 0;
        do {
          uVar1 = (short)&DAT_10bef4 + uVar7 * 8;
          if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x108000) == '\x01') {
            *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 3;
          }
          else {
            *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0;
          }
          uVar7 = uVar7 + 1;
        } while (uVar7 < 6);
      }
      ccp_connected = 0;
      ccp_dto_len = 3;
    }
  }
  cVar3 = DAT_00c0a9;
  if (cVar3 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar3 = ccp_dto_len;
  if (cVar3 == '\0') {
    uVar6 = 0;
  }
  else {
    uVar6 = ccp_send_crm();
  }
  return uVar6;
}



//////// ccp_cmd_start_stop_all @ 1205ac  size 120
// callers: 

/* [high/e3_d] CCP 0x08 START_STOP_ALL: stop all DAQ lists or start all prepared lists */

undefined2 ccp_cmd_start_stop_all(void)

{
  ushort uVar1;
  undefined1 uVar2;
  char cVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  bVar4 = ccp_cro_len;
  if (bVar4 < 3) {
    DAT_00c0a9 = 0x31;
  }
  else if ((DAT_10f806 & 2) == 0) {
    DAT_00c0a9 = 0x33;
  }
  else {
    cVar3 = DAT_00c0a0;
    if (cVar3 == '\0') {
      uVar6 = 0;
      do {
        *(undefined1 *)((uint3)(uVar6 << 3) + 0x10fef4) = 0;
        uVar6 = uVar6 + 1;
      } while (uVar6 < 6);
    }
    else if (cVar3 == '\x01') {
      uVar6 = 0;
      do {
        uVar1 = (short)&DAT_10bef4 + uVar6 * 8;
        if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x108000) == '\x02') {
          *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 1;
        }
        uVar6 = uVar6 + 1;
      } while (uVar6 < 6);
    }
    else {
      DAT_00c0a9 = 0x32;
    }
    ccp_dto_len = 3;
  }
  cVar3 = DAT_00c0a9;
  if (cVar3 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar3 = ccp_dto_len;
  if (cVar3 == '\0') {
    uVar5 = 0;
  }
  else {
    uVar5 = ccp_send_crm();
  }
  return uVar5;
}



//////// ccp_cmd_get_active_cal_page @ 120624  size 72
// callers: 

/* [high/e3_d] CCP 0x09 GET_ACTIVE_CAL_PAGE via 0x11EF4C; replaces wrong port name
   obd_m01_pid15_case */

undefined2 ccp_cmd_get_active_cal_page(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  undefined1 uStack0000;
  undefined1 uStack0001;
  undefined1 uStack0002;
  undefined1 uStack0003;
  
  bVar2 = ccp_cro_len;
  if (bVar2 < 2) {
    DAT_00c0a9 = 0x31;
  }
  else {
    uVar5 = ccp_get_cal_page();
    DAT_00c0ab = 0;
    uStack0003 = (undefined1)((uint)uVar5 >> 0x18);
    DAT_00c0af = uStack0003;
    uStack0002 = (undefined1)((uint)uVar5 >> 0x10);
    DAT_00c0ae = uStack0002;
    uStack0001 = (undefined1)((uint)uVar5 >> 8);
    DAT_00c0ad = uStack0001;
    uStack0000 = (undefined1)uVar5;
    DAT_00c0ac = uStack0000;
    ccp_dto_len = 8;
  }
  cVar3 = DAT_00c0a9;
  if (cVar3 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar1 = DAT_00c09f;
  DAT_00c0aa = uVar1;
  cVar3 = ccp_dto_len;
  if (cVar3 == '\0') {
    uVar4 = 0;
  }
  else {
    uVar4 = ccp_send_crm();
  }
  return uVar4;
}



//////// ccp_cmd_set_s_status @ 12066c  size 122
// callers: 

/* [high/e3_d] CCP 0x0C SET_S_STATUS: session status 0xB807 (mask 0xC7); STORE -> FD66.7, RESUME ->
   FD66.8/0xC012 */

undefined1 ccp_cmd_set_s_status(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  undefined1 extraout_RL5;
  undefined1 uVar4;
  
  bVar1 = ccp_cro_len;
  if (bVar1 < 3) {
    DAT_00c0a9 = 0x31;
  }
  else {
    bVar1 = DAT_00c0a0;
    if (bVar1 == (bVar1 & 199)) {
      if (((bVar1 & 0x40) == 0) || ((DAT_10f806 & 1) == 0)) {
        uVar3 = flags_fd66;
        flags_fd66 = uVar3 & 0xff7f;
      }
      else {
        uVar3 = flags_fd66;
        flags_fd66 = uVar3 | 0x80;
      }
      if (((bVar1 & 4) == 0) || ((DAT_10f806 & 2) == 0)) {
        uVar3 = flags_fd66;
        flags_fd66 = uVar3 & 0xfeff;
        ccp_resume_tries = 0;
        ccp_resume_req = 0;
      }
      else {
        uVar3 = flags_fd66;
        flags_fd66 = uVar3 | 0x100;
        ccp_resume_req = 1;
        ccp_resume_tries = 0;
      }
      ccp_dto_len = 3;
      DAT_10f807 = bVar1;
    }
    else {
      DAT_00c0a9 = 0x32;
    }
  }
  cVar2 = DAT_00c0a9;
  if (cVar2 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar4 = DAT_00c09f;
  DAT_00c0aa = uVar4;
  cVar2 = ccp_dto_len;
  if (cVar2 == '\0') {
    uVar4 = 0;
  }
  else {
    ccp_send_crm();
    uVar4 = extraout_RL5;
  }
  return uVar4;
}



//////// ccp_cmd_get_s_status @ 1206e6  size 42
// callers: 

/* [high/e3_d] CCP 0x0D GET_S_STATUS: returns 0xB807, no qualifier */

undefined1 ccp_cmd_get_s_status(void)

{
  byte bVar1;
  char cVar2;
  undefined1 extraout_RL5;
  undefined1 uVar3;
  
  bVar1 = ccp_cro_len;
  if (bVar1 < 2) {
    DAT_00c0a9 = 0x31;
  }
  else {
    DAT_00c0ab = DAT_10f807;
    DAT_00c0ac = 0;
    ccp_dto_len = 5;
  }
  cVar2 = DAT_00c0a9;
  if (cVar2 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar3 = DAT_00c09f;
  DAT_00c0aa = uVar3;
  cVar2 = ccp_dto_len;
  if (cVar2 == '\0') {
    uVar3 = 0;
  }
  else {
    ccp_send_crm();
    uVar3 = extraout_RL5;
  }
  return uVar3;
}



//////// ccp_cmd_build_chksum @ 120710  size 208
// callers: 

/* [high/e3_d] CCP 0x0E BUILD_CHKSUM: CRC-16/CCITT over <=0x80 bytes at MTA0 */

undefined2 ccp_cmd_build_chksum(void)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  char cVar6;
  byte bVar7;
  undefined2 uVar8;
  ushort uStack0004;
  ushort uStack0006;
  
  bVar7 = ccp_cro_len;
  if (bVar7 < 6) {
    DAT_00c0a9 = 0x31;
  }
  else {
    uVar5 = DAT_00c0a3;
    uVar4 = DAT_00c0a2;
    uStack0006 = CONCAT11(uVar5,uVar4);
    uVar5 = DAT_00c0a1;
    uVar4 = DAT_00c0a0;
    uStack0004 = CONCAT11(uVar5,uVar4);
    if (uStack0006 == uStack0004 < 0x80 && uStack0004 == 0x80 ||
        uStack0006 == 0 && uStack0004 < 0x80) {
      bVar7 = ccp_mem_access_check(DAT_10ff48,DAT_10ff4a,uStack0004,0);
      if ((DAT_10f806 & bVar7) == 0) {
        DAT_00c0a9 = 0x33;
      }
      else {
        uVar2 = DAT_00fd10;
        if ((uVar2 & 0x800) != 0) {
          uVar2 = ccp_page_ofs_lo;
          sVar3 = ccp_page_ofs_hi;
          bVar1 = CARRY2(DAT_10ff48,uVar2);
          DAT_10ff48 = DAT_10ff48 + uVar2;
          DAT_10ff4a = DAT_10ff4a + sVar3 + (ushort)bVar1;
        }
        uVar8 = ccp_crc16_ccitt(DAT_10ff48,DAT_10ff4a,uStack0004);
        uVar2 = DAT_00fd10;
        if ((uVar2 & 0x800) != 0) {
          uVar2 = ccp_page_ofs_lo;
          sVar3 = ccp_page_ofs_hi;
          bVar1 = DAT_10ff48 < uVar2;
          DAT_10ff48 = DAT_10ff48 - uVar2;
          DAT_10ff4a = (DAT_10ff4a - sVar3) - (ushort)bVar1;
        }
        DAT_00c0ab = 2;
        DAT_00c0ac = (char)uVar8;
        DAT_00c0ad = (char)((ushort)uVar8 >> 8);
        ccp_dto_len = 6;
      }
    }
    else {
      DAT_00c0a9 = 0x32;
    }
  }
  cVar6 = DAT_00c0a9;
  if (cVar6 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar4 = DAT_00c09f;
  DAT_00c0aa = uVar4;
  cVar6 = ccp_dto_len;
  if (cVar6 == '\0') {
    uVar8 = 0;
  }
  else {
    uVar8 = ccp_send_crm();
  }
  return uVar8;
}



//////// ccp_cmd_short_up @ 1207e0  size 196
// callers: 

/* [high/e3_d] CCP 0x0F SHORT_UP: read 1-5 bytes at given address (ext 0) */

undefined2 ccp_cmd_short_up(void)

{
  ushort uVar1;
  short sVar2;
  undefined1 uVar3;
  char cVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined2 uVar7;
  ushort uVar8;
  ushort uStack0000;
  undefined2 uStack0002;
  
  cVar4 = ccp_cro_len;
  if (cVar4 == '\b') {
    uVar5 = DAT_00c0a5;
    uVar3 = DAT_00c0a4;
    uStack0002 = CONCAT11(uVar5,uVar3);
    uVar5 = DAT_00c0a3;
    uVar3 = DAT_00c0a2;
    uStack0000 = CONCAT11(uVar5,uVar3);
    uVar3 = DAT_00c0a0;
    bVar6 = ccp_mem_access_check(uStack0000,uStack0002,uVar3,0);
    if ((bVar6 == 0) || ((DAT_10f806 & bVar6) != 0)) {
      bVar6 = DAT_00c0a0;
      uVar1 = (ushort)bVar6;
      cVar4 = DAT_00c0a1;
      if (((cVar4 == '\0') && (uVar1 < 6)) && (uVar1 != 0)) {
        uVar8 = DAT_00fd10;
        if ((uVar8 & 0x800) != 0) {
          sVar2 = ccp_page_ofs_lo;
          uStack0000 = uStack0000 + sVar2;
          uVar7 = ccp_page_ofs_hi;
        }
        for (uVar8 = 0; uVar8 < uVar1; uVar8 = uVar8 + 1) {
          (&DAT_00c0ab)[uVar8] = *(undefined1 *)(uint3)uStack0000;
          uStack0000 = uStack0000 + 1;
        }
        ccp_dto_len = bVar6 + 3;
      }
      else {
        DAT_00c0a9 = 0x32;
      }
    }
    else {
      DAT_00c0a9 = 0x33;
    }
  }
  else {
    DAT_00c0a9 = 0x31;
  }
  cVar4 = DAT_00c0a9;
  if (cVar4 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar3 = DAT_00c09f;
  DAT_00c0aa = uVar3;
  cVar4 = ccp_dto_len;
  if (cVar4 == '\0') {
    uVar7 = 0;
  }
  else {
    uVar7 = ccp_send_crm();
  }
  return uVar7;
}



//////// ccp_cmd_clear_memory @ 1208a4  size 12
// callers: 

/* [high/e3_d] CCP 0x10 CLEAR_MEMORY: not supported (error 0x36) */

undefined1 ccp_cmd_clear_memory(void)

{
  char cVar1;
  undefined1 extraout_RL5;
  undefined1 uVar2;
  
  DAT_00c0a9 = 0x36;
  cVar1 = DAT_00c0a9;
  if (cVar1 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar1 = ccp_dto_len;
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else {
    ccp_send_crm();
    uVar2 = extraout_RL5;
  }
  return uVar2;
}



//////// ccp_cmd_select_cal_page @ 1208b0  size 66
// callers: 

/* [high/e3_d] CCP 0x11 SELECT_CAL_PAGE (needs CAL privilege) via 0x11EEE2; replaces wrong port name
   obd_m01_pid14_case */

undefined1 ccp_cmd_select_cal_page(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  undefined1 extraout_RL5;
  undefined1 uVar4;
  
  bVar1 = ccp_cro_len;
  if (bVar1 < 2) {
    DAT_00c0a9 = 0x31;
  }
  else if (((DAT_10f806 & 1) == 0) ||
          (sVar3 = ccp_select_cal_page(DAT_10ff48,DAT_10ff4a), sVar3 == 0)) {
    DAT_00c0a9 = 0x33;
  }
  else {
    ccp_dto_len = 3;
  }
  cVar2 = DAT_00c0a9;
  if (cVar2 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar4 = DAT_00c09f;
  DAT_00c0aa = uVar4;
  cVar2 = ccp_dto_len;
  if (cVar2 == '\0') {
    uVar4 = 0;
  }
  else {
    ccp_send_crm();
    uVar4 = extraout_RL5;
  }
  return uVar4;
}



//////// ccp_cmd_get_seed @ 1208f2  size 158
// callers: 

/* [med/e3_d] CCP 0x12 GET_SEED: protection status + seed for requested resource (security access;
   algorithm not documented) */

undefined2 ccp_cmd_get_seed(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  
  uVar7 = CONCAT22(DAT_10f802,DAT_10f800);
  bVar3 = ccp_cro_len;
  if (bVar3 < 2) {
    DAT_00c0a9 = 0x31;
    uVar7 = CONCAT22(DAT_10f802,DAT_10f800);
  }
  else {
    DAT_10f805 = 0;
    bVar3 = DAT_00c0a0;
    uVar1 = (ushort)bVar3;
    sVar5 = 0;
    if (uVar1 != 0) {
      sVar5 = LZCOUNT(uVar1);
    }
    if ((uVar1 << sVar5 & 0x7fff) == 0 && bVar3 >> 0x10 - sVar5 == 0) {
      if ((DAT_10f804 & bVar3) == 0) {
        DAT_00c0a9 = 0x36;
      }
      else {
        if ((DAT_10f806 & bVar3) == 0) {
          DAT_00c0ab = 1;
          uVar7 = ccp_station_id();
        }
        else {
          DAT_00c0ab = 0;
          uVar7 = 0;
        }
        DAT_10f800._0_1_ = (undefined1)uVar7;
        DAT_00c0ac = (undefined1)DAT_10f800;
        DAT_10f800._1_1_ = (undefined1)((uint)uVar7 >> 8);
        DAT_00c0ad = DAT_10f800._1_1_;
        DAT_10f802._0_1_ = (undefined1)((uint)uVar7 >> 0x10);
        DAT_00c0ae = (undefined1)DAT_10f802;
        DAT_10f802._1_1_ = (undefined1)((uint)uVar7 >> 0x18);
        DAT_00c0af = DAT_10f802._1_1_;
        ccp_dto_len = 8;
        DAT_10f805 = bVar3;
      }
    }
    else {
      DAT_00c0a9 = 0x32;
      uVar7 = CONCAT22(DAT_10f802,DAT_10f800);
    }
  }
  DAT_10f802 = (undefined2)((uint)uVar7 >> 0x10);
  DAT_10f800 = (undefined2)uVar7;
  cVar4 = DAT_00c0a9;
  if (cVar4 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar4 = ccp_dto_len;
  if (cVar4 == '\0') {
    uVar6 = 0;
  }
  else {
    uVar6 = ccp_send_crm();
    uVar7 = CONCAT22(DAT_10f802,DAT_10f800);
  }
  DAT_10f802 = (undefined2)((uint)uVar7 >> 0x10);
  DAT_10f800 = (undefined2)uVar7;
  return uVar6;
}



//////// ccp_cmd_unlock @ 120990  size 186
// callers: 

/* [med/e3_d] CCP 0x13 UNLOCK: checks key, grants privileges in 0xB806 (security access; algorithm
   not documented) */

undefined1 ccp_cmd_unlock(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  short sVar4;
  undefined1 extraout_RL5;
  undefined1 uVar5;
  undefined2 uStack0004;
  undefined2 uStack0006;
  
  bVar2 = ccp_cro_len;
  if (bVar2 < 6) {
    DAT_00c0a9 = 0x31;
  }
  else {
    uVar1 = DAT_00c0a3;
    uVar5 = DAT_00c0a2;
    uStack0006 = CONCAT11(uVar1,uVar5);
    uVar1 = DAT_00c0a1;
    uVar5 = DAT_00c0a0;
    uStack0004 = CONCAT11(uVar1,uVar5);
    if (DAT_10f805 == 1) {
      sVar4 = ccp_stub_true_a(DAT_10f800,DAT_10f802,uStack0004,uStack0006);
    }
    else if (DAT_10f805 == 2) {
      sVar4 = ccp_stub_true_b(DAT_10f800,DAT_10f802,uStack0004,uStack0006);
    }
    else if (DAT_10f805 == 0x40) {
      sVar4 = ccp_stub_true_c(DAT_10f800,DAT_10f802,uStack0004,uStack0006);
    }
    else {
      sVar4 = 0;
    }
    if ((sVar4 != 0) && (DAT_10f806 = DAT_10f806 | DAT_10f805, (DAT_10f805 & 1) != 0)) {
      ccp_cal_page_ram();
    }
    DAT_00c0ab = DAT_10f806;
    ccp_dto_len = 4;
  }
  cVar3 = DAT_00c0a9;
  if (cVar3 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar5 = DAT_00c09f;
  DAT_00c0aa = uVar5;
  cVar3 = ccp_dto_len;
  if (cVar3 == '\0') {
    uVar5 = 0;
  }
  else {
    ccp_send_crm();
    uVar5 = extraout_RL5;
  }
  return uVar5;
}



//////// ccp_cmd_get_daq_size @ 120a4a  size 170
// callers: 

/* [high/e3_d] CCP 0x14 GET_DAQ_SIZE: clears DAQ list, inits its ODTs, returns ODT count and first
   PID */

undefined2 ccp_cmd_get_daq_size(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  ushort uVar6;
  undefined2 uVar7;
  
  bVar4 = ccp_cro_len;
  if (bVar4 < 8) {
    DAT_00c0a9 = 0x31;
  }
  else if ((DAT_10f806 & 2) == 0) {
    DAT_00c0a9 = 0x33;
  }
  else {
    uVar3 = DAT_00c0a0;
    uVar6 = ccp_daq_list_index(uVar3);
    uVar6 = uVar6 & 0xff;
    if (uVar6 < 6) {
      *(undefined1 *)((uint3)(uVar6 << 3) + 0x10fef4) = 0;
      uVar1 = uVar6 * 6 + 0x54b2;
      uVar2 = uVar6 * 6 + 0x54b3;
      ccp_daq_odt_init(*(undefined2 *)((uint3)(uVar6 * 6) + 0x1114b0),
                       *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000),
                       *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x108000));
      DAT_10f80c = DAT_10f80c | 1 << uVar6;
      DAT_00c0ab = *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x108000);
      DAT_00c0ac = *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x108000);
    }
    else {
      DAT_00c0ac = 0;
      DAT_00c0ab = 0;
    }
    ccp_dto_len = 5;
  }
  cVar5 = DAT_00c0a9;
  if (cVar5 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar3 = DAT_00c09f;
  DAT_00c0aa = uVar3;
  cVar5 = ccp_dto_len;
  if (cVar5 == '\0') {
    uVar7 = 0;
  }
  else {
    uVar7 = ccp_send_crm();
  }
  return uVar7;
}



//////// ccp_cmd_set_daq_ptr @ 120af4  size 146
// callers: 

/* [high/e3_d] CCP 0x15 SET_DAQ_PTR: list/ODT/element cursor 0xB810-0xB812 */

undefined1 ccp_cmd_set_daq_ptr(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  undefined1 extraout_RL5;
  undefined1 uVar4;
  
  bVar3 = ccp_cro_len;
  if (bVar3 < 5) {
    DAT_00c0a9 = 0x31;
  }
  else if ((DAT_10f806 & 2) == 0) {
    DAT_00c0a9 = 0x33;
  }
  else {
    uVar4 = DAT_00c0a0;
    bVar3 = ccp_daq_list_index(uVar4);
    if (((bVar3 < 6) && (bVar1 = DAT_00c0a2, bVar1 < 7)) &&
       (bVar1 = DAT_00c0a1, bVar1 <= *(byte *)((uint3)((ushort)bVar3 * 6) + 0x1114b2))) {
      if (*(char *)((uint3)bVar3 * 8 + 0x10fef4) == '\0') {
        DAT_10f811 = DAT_00c0a1;
        DAT_10f812 = DAT_00c0a2;
        ccp_dto_len = 3;
        DAT_10f810 = bVar3;
      }
      else {
        DAT_00c0a9 = 0x11;
      }
    }
    else {
      DAT_00c0a9 = 0x32;
    }
  }
  cVar2 = DAT_00c0a9;
  if (cVar2 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar4 = DAT_00c09f;
  DAT_00c0aa = uVar4;
  cVar2 = ccp_dto_len;
  if (cVar2 == '\0') {
    uVar4 = 0;
  }
  else {
    ccp_send_crm();
    uVar4 = extraout_RL5;
  }
  return uVar4;
}



//////// ccp_cmd_write_daq @ 120b86  size 276
// callers: 

/* [high/e3_d] CCP 0x16 WRITE_DAQ: append 1/2/4-byte element (byte pointers) to current ODT */

undefined2 ccp_cmd_write_daq(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  undefined1 uVar6;
  short sVar7;
  undefined2 uVar8;
  ushort uVar9;
  undefined2 uStack0000;
  undefined2 uStack0002;
  
  bVar4 = ccp_cro_len;
  if (bVar4 < 8) {
    DAT_00c0a9 = 0x31;
  }
  else if ((DAT_10f806 & 2) == 0) {
    DAT_00c0a9 = 0x33;
  }
  else {
    uVar6 = DAT_00c0a5;
    uVar3 = DAT_00c0a4;
    uStack0002 = CONCAT11(uVar6,uVar3);
    uVar6 = DAT_00c0a3;
    uVar3 = DAT_00c0a2;
    uStack0000 = CONCAT11(uVar6,uVar3);
    bVar4 = DAT_00c0a0;
    uVar2 = (ushort)bVar4;
    sVar7 = ccp_far_to_near(uStack0000,uStack0002);
    if ((((sVar7 == 0) || (cVar5 = DAT_00c0a1, cVar5 != '\0')) || (6 < DAT_10f812)) ||
       (((uVar2 != 1 && (uVar2 != 2)) && (uVar2 != 4)))) {
      DAT_00c0a9 = 0x32;
    }
    else if (*(char *)((uint3)DAT_10f810 * 8 + 0x10fef4) == '\0') {
      uVar1 = *(short *)((uint3)((ushort)DAT_10f810 * 6) + 0x1114b0) + (ushort)DAT_10f811 * 0x10;
      if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) >> 4 == DAT_10f812) &&
         ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 0xf) + uVar2 < 8)) {
        for (uVar9 = 0; uVar9 < uVar2; uVar9 = uVar9 + 1) {
          *(short *)((uint3)(uVar1 + 2 +
                             ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 0xf) + uVar9) * 2 &
                            0x3fff) + 0x108000) = sVar7;
          sVar7 = sVar7 + 1;
        }
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(char *)((uint3)(uVar1 & 0x3fff) + 0x108000) + bVar4 + 0x10;
        DAT_10f812 = DAT_10f812 + 1;
        ccp_dto_len = 3;
      }
      else {
        DAT_00c0a9 = 0x32;
      }
    }
    else {
      DAT_00c0a9 = 0x11;
    }
  }
  cVar5 = DAT_00c0a9;
  if (cVar5 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar3 = DAT_00c09f;
  DAT_00c0aa = uVar3;
  cVar5 = ccp_dto_len;
  if (cVar5 == '\0') {
    uVar8 = 0;
  }
  else {
    uVar8 = ccp_send_crm();
  }
  return uVar8;
}



//////// ccp_cmd_exchange_id @ 120c9a  size 90
// callers: 

/* [high/e3_d] CCP 0x17 EXCHANGE_ID: builds slave ID at 0xBF24, sets MTA0, returns length, type
   0xD7, availability/protection masks */

undefined2 ccp_cmd_exchange_id(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  
  bVar1 = ccp_cro_len;
  if (bVar1 < 2) {
    DAT_00c0a9 = 0x31;
  }
  else {
    DAT_10ff48 = 0xff24;
    DAT_10ff4a = 0x10;
    uVar3 = ccp_build_slave_id(0xbf24);
    DAT_00c0ab = uVar3;
    DAT_00c0ac = 0xd7;
    DAT_00c0ad = DAT_10f804;
    DAT_00c0ae = DAT_10f806 ^ DAT_10f804;
    ccp_dto_len = 5;
  }
  cVar2 = DAT_00c0a9;
  if (cVar2 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar3 = DAT_00c09f;
  DAT_00c0aa = uVar3;
  cVar2 = ccp_dto_len;
  if (cVar2 == '\0') {
    uVar4 = 0;
  }
  else {
    uVar4 = ccp_send_crm();
  }
  return uVar4;
}



//////// ccp_cmd_program @ 120cf4  size 12
// callers: 

/* [high/e3_d] CCP 0x18 PROGRAM: not supported (0x36) */

undefined1 ccp_cmd_program(void)

{
  char cVar1;
  undefined1 extraout_RL5;
  undefined1 uVar2;
  
  DAT_00c0a9 = 0x36;
  cVar1 = DAT_00c0a9;
  if (cVar1 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar1 = ccp_dto_len;
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else {
    ccp_send_crm();
    uVar2 = extraout_RL5;
  }
  return uVar2;
}



//////// ccp_cmd_move @ 120d00  size 12
// callers: 

/* [high/e3_d] CCP 0x19 MOVE: not supported (0x36) */

undefined1 ccp_cmd_move(void)

{
  char cVar1;
  undefined1 extraout_RL5;
  undefined1 uVar2;
  
  DAT_00c0a9 = 0x36;
  cVar1 = DAT_00c0a9;
  if (cVar1 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar1 = ccp_dto_len;
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else {
    ccp_send_crm();
    uVar2 = extraout_RL5;
  }
  return uVar2;
}



//////// ccp_cmd_get_ccp_version @ 120d0c  size 42
// callers: 

/* [high/e3_d] CCP 0x1B GET_CCP_VERSION: returns 2.1 */

undefined1 ccp_cmd_get_ccp_version(void)

{
  byte bVar1;
  char cVar2;
  undefined1 extraout_RL5;
  undefined1 uVar3;
  
  bVar1 = ccp_cro_len;
  if (bVar1 < 4) {
    DAT_00c0a9 = 0x31;
  }
  else {
    DAT_00c0ab = 2;
    DAT_00c0ac = 1;
    ccp_dto_len = 5;
  }
  cVar2 = DAT_00c0a9;
  if (cVar2 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar3 = DAT_00c09f;
  DAT_00c0aa = uVar3;
  cVar2 = ccp_dto_len;
  if (cVar2 == '\0') {
    uVar3 = 0;
  }
  else {
    ccp_send_crm();
    uVar3 = extraout_RL5;
  }
  return uVar3;
}



//////// ccp_cmd_diag_service @ 120d36  size 12
// callers: 

/* [high/e3_d] CCP 0x20 DIAG_SERVICE: not supported (0x36) */

undefined1 ccp_cmd_diag_service(void)

{
  char cVar1;
  undefined1 extraout_RL5;
  undefined1 uVar2;
  
  DAT_00c0a9 = 0x36;
  cVar1 = DAT_00c0a9;
  if (cVar1 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar1 = ccp_dto_len;
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else {
    ccp_send_crm();
    uVar2 = extraout_RL5;
  }
  return uVar2;
}



//////// ccp_cmd_action_service @ 120d42  size 12
// callers: 

/* [high/e3_d] CCP 0x21 ACTION_SERVICE: not supported (0x36); replaces wrong port name
   obd_m01_pid06_case */

undefined1 ccp_cmd_action_service(void)

{
  char cVar1;
  undefined1 extraout_RL5;
  undefined1 uVar2;
  
  DAT_00c0a9 = 0x36;
  cVar1 = DAT_00c0a9;
  if (cVar1 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar1 = ccp_dto_len;
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else {
    ccp_send_crm();
    uVar2 = extraout_RL5;
  }
  return uVar2;
}



//////// ccp_cmd_program6 @ 120d4e  size 12
// callers: 

/* [high/e3_d] CCP 0x22 PROGRAM_6: not supported (0x36); replaces wrong port name obd_m01_pid07_case
    */

undefined1 ccp_cmd_program6(void)

{
  char cVar1;
  undefined1 extraout_RL5;
  undefined1 uVar2;
  
  DAT_00c0a9 = 0x36;
  cVar1 = DAT_00c0a9;
  if (cVar1 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar2 = DAT_00c09f;
  DAT_00c0aa = uVar2;
  cVar1 = ccp_dto_len;
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else {
    ccp_send_crm();
    uVar2 = extraout_RL5;
  }
  return uVar2;
}



//////// ccp_cmd_dnload6 @ 120d5a  size 368
// callers: 

/* [high/e3_d] CCP 0x23 DNLOAD_6: write 6 bytes at MTA0; common DTO send tail at 0x120EA2 */

undefined2 ccp_cmd_dnload6(void)

{
  bool bVar1;
  uint3 uVar2;
  undefined1 *puVar3;
  ushort uVar4;
  short sVar5;
  undefined1 uVar6;
  char cVar7;
  byte bVar8;
  undefined2 uVar9;
  
  cVar7 = ccp_cro_len;
  if (cVar7 == '\b') {
    bVar8 = ccp_mem_access_check(DAT_10ff48,DAT_10ff4a,6,1);
    if ((DAT_10f806 & bVar8) == 0) {
      DAT_00c0a9 = 0x33;
    }
    else {
      uVar4 = DAT_00fd10;
      if ((uVar4 & 0x800) != 0) {
        uVar4 = ccp_page_ofs_lo;
        sVar5 = ccp_page_ofs_hi;
        bVar1 = CARRY2(DAT_10ff48,uVar4);
        DAT_10ff48 = DAT_10ff48 + uVar4;
        DAT_10ff4a = DAT_10ff4a + sVar5 + (ushort)bVar1;
      }
      uVar6 = DAT_00c0a0;
      DAT_10ff4a = (DAT_10ff4a + 1) - (ushort)(DAT_10ff48 != 0xffff);
      uVar2 = (uint3)DAT_10ff48;
      DAT_10ff48 = DAT_10ff48 + 1;
      *(undefined1 *)(uVar2 - 0x10000) = uVar6;
      uVar6 = DAT_00c0a1;
      DAT_10ff4a = (DAT_10ff4a + 1) - (ushort)(DAT_10ff48 != 0xffff);
      puVar3 = (undefined1 *)(uint3)DAT_10ff48;
      DAT_10ff48 = DAT_10ff48 + 1;
      *puVar3 = uVar6;
      uVar6 = DAT_00c0a2;
      DAT_10ff4a = (DAT_10ff4a + 1) - (ushort)(DAT_10ff48 != 0xffff);
      puVar3 = (undefined1 *)(uint3)DAT_10ff48;
      DAT_10ff48 = DAT_10ff48 + 1;
      *puVar3 = uVar6;
      uVar6 = DAT_00c0a3;
      DAT_10ff4a = (DAT_10ff4a + 1) - (ushort)(DAT_10ff48 != 0xffff);
      puVar3 = (undefined1 *)(uint3)DAT_10ff48;
      DAT_10ff48 = DAT_10ff48 + 1;
      *puVar3 = uVar6;
      uVar6 = DAT_00c0a4;
      DAT_10ff4a = (DAT_10ff4a + 1) - (ushort)(DAT_10ff48 != 0xffff);
      puVar3 = (undefined1 *)(uint3)DAT_10ff48;
      DAT_10ff48 = DAT_10ff48 + 1;
      *puVar3 = uVar6;
      uVar6 = DAT_00c0a5;
      DAT_10ff4a = (DAT_10ff4a + 1) - (ushort)(DAT_10ff48 != 0xffff);
      puVar3 = (undefined1 *)(uint3)DAT_10ff48;
      DAT_10ff48 = DAT_10ff48 + 1;
      *puVar3 = uVar6;
      uVar4 = DAT_00fd10;
      if ((uVar4 & 0x800) != 0) {
        uVar4 = ccp_page_ofs_lo;
        sVar5 = ccp_page_ofs_hi;
        bVar1 = DAT_10ff48 < uVar4;
        DAT_10ff48 = DAT_10ff48 - uVar4;
        DAT_10ff4a = (DAT_10ff4a - sVar5) - (ushort)bVar1;
      }
      DAT_10f808 = DAT_10ff32;
      DAT_10f809 = DAT_10ff33;
      DAT_10f80a = DAT_10ff34;
      DAT_10f80b = DAT_10ff35;
      DAT_00c0ab = 0;
      DAT_00c0af = DAT_10ff4a._1_1_;
      DAT_00c0ae = (undefined1)DAT_10ff4a;
      DAT_00c0ad = DAT_10ff48._1_1_;
      DAT_00c0ac = (undefined1)DAT_10ff48;
      ccp_dto_len = 8;
    }
  }
  else {
    DAT_00c0a9 = 0x31;
  }
  cVar7 = DAT_00c0a9;
  if (cVar7 != '\0') {
    ccp_dto_len = 3;
  }
  ccp_crm_buf = 0xff;
  uVar6 = DAT_00c09f;
  DAT_00c0aa = uVar6;
  cVar7 = ccp_dto_len;
  if (cVar7 == '\0') {
    uVar9 = 0;
  }
  else {
    uVar9 = ccp_send_crm();
  }
  return uVar9;
}



//////// ccp_task @ 120ed2  size 22
// callers: 11ca40

/* [high/e3_d] OS task slot 0x1106EA: FD66.3 -> ccp_cro_process, FD66.4 -> ccp_daq_service_pending
    */

void ccp_task(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd66;
  if ((uVar1 & 8) != 0) {
    uVar1 = flags_fd66;
    flags_fd66 = uVar1 & 0xfff7;
    ccp_cro_process();
  }
  uVar1 = flags_fd66;
  if ((uVar1 & 0x10) != 0) {
    uVar1 = flags_fd66;
    flags_fd66 = uVar1 & 0xffef;
    ccp_daq_service_pending();
  }
  return;
}



//////// ccp_daq_list_send @ 120ee8  size 166
// callers: 12100c 120f8e 120faa 139276

/* [high/e3_d] transmit due ODTs of an active DAQ list (0x11CACA); returns 1 when list complete */

undefined2 ccp_daq_list_send(byte param_1)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  if (param_1 < 6) {
    sVar2 = (ushort)param_1 * 8;
    if (*(char *)((uint3)((short)&DAT_10bef4 + sVar2 & 0x3fff) + 0x108000) == '\x01') {
      sVar1 = ((ushort)*(byte *)((uint3)(sVar2 + 0xbef5U & 0x3fff) + 0x108000) -
              (ushort)*(byte *)((uint3)(sVar2 + 0xbef6U & 0x3fff) + 0x108000)) + 1;
      uVar3 = ccp_daq_send_odts(*(short *)((uint3)((ushort)param_1 * 6) + 0x1114b0) +
                                (ushort)*(byte *)((uint3)(sVar2 + 0xbef6U & 0x3fff) + 0x108000) *
                                0x10,param_1,sVar1);
      sVar1 = sVar1 - (uVar3 & 0xff);
      if ((ushort)*(byte *)((uint3)(sVar2 + 0xbef5U & 0x3fff) + 0x108000) <
          (ushort)*(byte *)((uint3)(sVar2 + 0xbef6U & 0x3fff) + 0x108000) + sVar1) {
        *(undefined1 *)((uint3)(sVar2 + 0xbef6U & 0x3fff) + 0x108000) = 0;
        uVar4 = 1;
      }
      else {
        *(char *)((uint3)(sVar2 + 0xbef6U & 0x3fff) + 0x108000) =
             *(char *)((uint3)(sVar2 + 0xbef6U & 0x3fff) + 0x108000) + (char)sVar1;
        uVar4 = 0;
      }
    }
    else {
      uVar4 = 1;
    }
  }
  else {
    uVar4 = 1;
  }
  return uVar4;
}



//////// ccp_daq_event_e0e6 @ 120f8e  size 28
// callers: 1391f8 139148

/* [high/e3_d] DAQ trigger for list number in 0xE0E6 (called from 0x139148/0x1391F8); sets pending
   bit in 0xB80E if not complete */

void ccp_daq_event_e0e6(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  
  uVar1 = ign_cyl_idx;
  cVar3 = ccp_daq_list_send(uVar1);
  if (cVar3 == '\0') {
    bVar2 = ign_cyl_idx;
    DAT_10f80e = DAT_10f80e | 0x8000U >> (ushort)bVar2;
  }
  return;
}



//////// ccp_daq_event_list4 @ 120faa  size 20
// callers: 139276

/* [high/e3_d] DAQ trigger for list index 4 (from task 0x139276); pending bit 0x0800 in 0xB80E */

void ccp_daq_event_list4(void)

{
  char cVar1;
  
  cVar1 = ccp_daq_list_send(4);
  if (cVar1 == '\0') {
    DAT_10f80e = DAT_10f80e | 0x800;
  }
  return;
}



//////// ccp_daq_list5_step @ 120fbe  size 78
// callers: 1394fc

/* [high/e3_d] sends one ODT of DAQ list 5 (state 0xBF1C) per call (from 0x1394FC) */

void ccp_daq_list5_step(void)

{
  if (DAT_10bf1c == '\x01') {
    ccp_daq_send_odts(DAT_1114ce + (ushort)DAT_10bf1e * 0x10,5,1);
    if ((ushort)DAT_10bf1d < DAT_10bf1e + 1) {
      DAT_10bf1e = 0;
    }
    else {
      DAT_10bf1e = DAT_10bf1e + 1;
    }
  }
  return;
}



//////// ccp_daq_service_pending @ 12100c  size 36
// callers: 120ed2

/* [high/e3_d] sends the highest-priority pending DAQ list from 0xB80E, clears its bit when done */

void ccp_daq_service_pending(void)

{
  char cVar1;
  short sVar2;
  
  if (DAT_10f80e != 0) {
    sVar2 = 0;
    if (DAT_10f80e != 0) {
      sVar2 = LZCOUNT(DAT_10f80e);
    }
    cVar1 = ccp_daq_list_send(sVar2);
    if (cVar1 != '\0') {
      sVar2 = 0;
      if (DAT_10f80e != 0) {
        sVar2 = LZCOUNT(DAT_10f80e);
      }
      DAT_10f80e = DAT_10f80e & ~(0x8000U >> sVar2);
    }
  }
  return;
}



//////// ccp_daq_odt_init @ 121030  size 2
// callers: 120a4a

/* [high/e3_d] init N ODTs (16 B each): ctrl=0, PID=first++, 7 element pointers = 0x5224 (constant
   0x55); replaces wrong port name os_srst_loop */

void ccp_daq_odt_init(ushort param_1,short param_2,char param_3)

{
  while (param_2 != 0) {
    *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0x108000) = param_3;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000) = 0;
    *(undefined2 *)((uint3)(param_1 + 0xe & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 8 & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 4 & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) = 0x5224;
    param_1 = param_1 + 0x10;
    param_2 = param_2 + -1;
    param_3 = param_3 + '\x01';
  }
  return;
}



//////// ccp_daq_odt_init_loop @ 121062  size 58
// callers: 

/* [high/e3_d] Ghidra-split loop test of ccp_daq_odt_init (same function) */

void ccp_daq_odt_init_loop(ushort param_1,short param_2,char param_3)

{
  while (param_2 != 0) {
    *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0x108000) = param_3;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000) = 0;
    *(undefined2 *)((uint3)(param_1 + 0xe & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 8 & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 4 & 0x3fff) + 0x108000) = 0x5224;
    *(undefined2 *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) = 0x5224;
    param_1 = param_1 + 0x10;
    param_2 = param_2 + -1;
    param_3 = param_3 + '\x01';
  }
  return;
}



//////// ccp_build_slave_id @ 12106c  size 46
// callers: 120c9a

/* [high/e3_d] copies {ptr,len} items of 0x111228 into a buffer, returns length */

short ccp_build_slave_id(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  
  uVar3 = 0x5228;
  sVar5 = 0;
  while (*(short *)((uint3)(uVar3 + 2 & 0x3fff) + 0x108000) != 0) {
    uVar2 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000);
    for (sVar4 = *(short *)((uint3)(uVar3 + 2 & 0x3fff) + 0x108000); sVar4 != 0; sVar4 = sVar4 + -1)
    {
      uVar1 = uVar2 & 0x3fff;
      uVar2 = uVar2 + 1;
      *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000) =
           *(undefined1 *)((uint3)uVar1 + 0x108000);
      param_1 = param_1 + 1;
      sVar5 = sVar5 + 1;
    }
    uVar3 = uVar3 + 4;
  }
  return sVar5;
}



//////// ccp_mem_access_check @ 12109a  size 132
// callers: 1201c8 120d5a 120710 1207e0 12034c

/* [high/e3_d] returns privilege mask required for [addr,len] from read table 0x11126A (7) or write
   table 0x11124C (3); sets FD10.11 cal-page redirection flag; 0xBC if outside */

undefined2 ccp_mem_access_check(ushort param_1,ushort param_2,ushort param_3,short param_4)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort in_r4;
  undefined1 uVar5;
  undefined1 uVar6;
  short sVar7;
  ushort uVar8;
  
  if (param_4 == 0) {
    sVar7 = 7;
    uVar8 = 0x526a;
  }
  else {
    sVar7 = 3;
    uVar8 = 0x524c;
  }
  uVar6 = 0xbc;
  do {
    uVar5 = (undefined1)(in_r4 >> 8);
    if (sVar7 == 0) {
LAB_121114:
      return CONCAT11(uVar5,uVar6);
    }
    in_r4 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x108000);
    uVar1 = *(ushort *)((uint3)(uVar8 + 2 & 0x3fff) + 0x108000);
    if (uVar1 <= param_2 && (param_2 != uVar1 || in_r4 <= param_1)) {
      in_r4 = *(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0x108000);
      uVar1 = *(ushort *)((uint3)(uVar8 + 6 & 0x3fff) + 0x108000);
      if (param_2 - uVar1 == (ushort)(param_1 < in_r4) && param_1 == in_r4 ||
          (param_2 < uVar1 || param_2 == uVar1 && param_1 < in_r4)) {
        in_r4 = *(ushort *)((uint3)(uVar8 + 4 & 0x3fff) + 0x108000);
        uVar1 = *(ushort *)((uint3)(uVar8 + 6 & 0x3fff) + 0x108000);
        uVar2 = (param_1 + param_3) - 1;
        uVar3 = (param_2 + CARRY2(param_1,param_3)) - (ushort)(param_1 + param_3 == 0);
        if (uVar3 - uVar1 == (ushort)(uVar2 < in_r4) && uVar2 == in_r4 ||
            (uVar3 < uVar1 || uVar3 == uVar1 && uVar2 < in_r4)) {
          uVar6 = *(undefined1 *)((uint3)(uVar8 + 8 & 0x3fff) + 0x108000);
          uVar5 = (undefined1)(in_r4 >> 8);
          uVar4 = PSW;
          uVar8 = PSW;
          uVar1 = PSW;
          PSW = uVar1 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
          uVar4 = DAT_00fd10;
          uVar1 = PSW;
          uVar8 = DAT_00fd10;
          DAT_00fd10 = uVar8 & 0xf7ff | ((uVar1 & 0x40) >> 6) << 0xb;
          goto LAB_121114;
        }
      }
    }
    uVar8 = uVar8 + 10;
    sVar7 = sVar7 + -1;
  } while( true );
}



//////// ccp_crc16_ccitt @ 12111e  size 48
// callers: 120710

/* [high/e3_d] CRC-16 poly 0x1021 init 0xFFFF over far memory, table 0x1112B0 */

ushort ccp_crc16_ccitt(ushort param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = 0xffff;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    uVar1 = uVar1 << 8 ^
            *(ushort *)((uint3)(byte)((byte)(uVar1 >> 8) ^ *(byte *)(uint3)param_1) * 2 + 0x1112b0);
    param_1 = param_1 + 1;
  }
  return uVar1;
}



//////// ccp_daq_list_index @ 12114e  size 22
// callers: 12041e 120af4 120a4a

/* [high/e3_d] maps CCP DAQ list number to index 0-5 via 0x1114FC {1,2,3,4,0x1E,0x1F}; 6 = invalid;
   replaces wrong port name lib_check_triple_w */

ushort ccp_daq_list_index(char param_1)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    if (*(char *)((uint3)uVar1 + 0x1114fc) == param_1) {
      return uVar1;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 6);
  return uVar1;
}



//////// ccp_far_to_near @ 121164  size 86
// callers: 120b86

/* [high/e3_d] converts 24-bit address to a DPP near pointer (DPP0-3 compare), 0 if not reachable */

ushort ccp_far_to_near(ushort param_1,short param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = param_2 << 2 | param_1 >> 0xe;
  param_1 = param_1 & 0x3fff;
  uVar2 = DPP0;
  if (uVar1 != uVar2) {
    uVar2 = DPP1;
    if (uVar1 == uVar2) {
      param_1 = param_1 | 0x4000;
    }
    else {
      uVar2 = DPP2;
      if (uVar1 == uVar2) {
        param_1 = param_1 | 0x8000;
      }
      else {
        uVar2 = DPP3;
        if (uVar1 == uVar2) {
          param_1 = param_1 | 0xc000;
        }
        else {
          param_1 = 0;
        }
      }
    }
  }
  return param_1;
}



//////// ccp_far_write_dword @ 1211ba  size 10
// callers: 1201c8

/* [high/e3_d] writes two words at far address r13:r12 */

void ccp_far_write_dword(ushort param_1,undefined2 param_2,undefined2 param_3)

{
  *(undefined2 *)(uint3)param_1 = param_2;
  *(undefined2 *)(uint3)(param_1 + 2) = param_3;
  return;
}



//////// immo_state_machine @ 1211c4  size 208
// callers: 13951c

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
                  (sVar2 = immo_rx_code, sVar2 != DAT_10bf80)) &&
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
            uVar4 = immo_notauth_lamp_flag;
            if ((uVar4 & 0x400) == 0) {
              uVar4 = immo_notauth_lamp_flag;
              immo_notauth_lamp_flag = uVar4 | 0x400;
              diag_event_counter_bump(2);
            }
          }
          else {
            uVar4 = immo_notauth_lamp_flag;
            if ((uVar4 & 0x400) != 0) {
              uVar4 = immo_notauth_lamp_flag;
              immo_notauth_lamp_flag = uVar4 & 0xfbff;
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



//////// immo_plausibility_task @ 121294  size 268
// callers: 13959a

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
  if ((uVar5 & 0x400) == 0) goto LAB_12138e;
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
                  goto LAB_121352;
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
LAB_121352:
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
LAB_12138e:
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



//////// immo_is_passed @ 1213a0  size 8
// callers: 13bad2 12c93c 129302 129b84 128274

/* [high/b15] getter: returns immo_flags(fd0e) bit4 (immo passed) */

ushort immo_is_passed(void)

{
  ushort uVar1;
  ushort in_r4;
  
  uVar1 = immo_flags;
  return in_r4 & 0xff00 | (uVar1 & 0x10) >> 4;
}



//////// immo_frame_decode @ 1213a8  size 200
// callers: 139228

/* [high/b15] decode immo bit frame from f89c; detect 0x1ff sync; assemble rx code into e5d4 */

ushort immo_frame_decode(void)

{
  ushort uVar1;
  undefined2 uVar2;
  byte bVar3;
  char cVar4;
  undefined2 in_r4;
  ushort uVar5;
  short sVar6;
  
  uVar5 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20;
  if ((immo_option_byte & 0x20) == 0) {
    uVar5 = immo_line_sample_reg;
    immo_shift_reg = uVar5;
    uVar1 = immo_flags;
    if ((uVar1 & 0x200) != 0) {
      uVar1 = os_task_overrun;
      if ((uVar1 & 0x400) != 0) {
        uVar5 = immo_frame_decode_tail();
        return uVar5;
      }
      bVar3 = immo_bit_count;
      uVar1 = immo_shift_reg_save;
      immo_shift_reg_save =
           uVar1 & (-0x3fff << 2 - (ushort)bVar3 | 0xc001U >> 0x10 - (2 - (ushort)bVar3));
      bVar3 = immo_bit_count;
      uVar5 = uVar5 << 8 - (ushort)bVar3;
      immo_shift_reg = uVar5;
      uVar1 = immo_shift_reg_save;
      immo_shift_reg = uVar5 | uVar1;
      cVar4 = immo_bit_count;
      immo_bit_count = cVar4 + '\b';
      uVar5 = immo_line_flags;
      if ((uVar5 & 1) == 0) {
        do {
          while( true ) {
            uVar5 = immo_flags;
            if (((uVar5 & 0x200) == 0) || (cVar4 = immo_bit_count, cVar4 == '\0'))
            goto switchD_12146e_default;
            cVar4 = immo_bit_timer;
            if (cVar4 == '\0') {
              uVar5 = immo_flags;
              immo_flags = uVar5 | 0x20;
              uVar5 = immo_flags;
              immo_flags = uVar5 & 0xfffb;
              uVar5 = immo_flags;
              immo_flags = uVar5 & 0xfdff;
              goto switchD_12146e_default;
            }
            immo_bit_timer = cVar4 + -1;
            cVar4 = immo_bit_count;
            immo_bit_count = cVar4 + -1;
            uVar5 = immo_shift_reg;
            immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
            uVar1 = PSW;
            if ((uVar1 & 2) != 0) break;
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xfffd;
          }
          uVar1 = immo_line_flags;
        } while ((uVar1 & 2) != 0);
        cVar4 = immo_bit_count;
        immo_bit_count = cVar4 + '\x01';
        immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
        uVar5 = immo_line_flags;
        immo_line_flags = uVar5 | 1;
        immo_bit_timer = 0x65;
      }
switchD_12146e_default:
      while ((uVar5 = immo_flags, (uVar5 & 0x200) != 0 && (bVar3 = immo_bit_count, 2 < bVar3))) {
        uVar2 = immo_bit_state;
        switch(uVar2) {
        case 0:
          uVar5 = immo_get_bit();
          sVar6 = immo_rx_code;
          uVar5 = sVar6 << 1 | uVar5;
          immo_rx_code = uVar5;
          if ((uVar5 & 0x1ff) == 0x1ff) {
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
          uVar5 = immo_shift_reg;
          immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
          uVar1 = PSW;
          if ((uVar1 & 2) == 0) {
            immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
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
          sVar6 = immo_get_bit();
          if (sVar6 == 0) {
            immo_rx_byte_count = 0;
            immo_rx_bit_count = 0;
            immo_bit_state = 3;
          }
          else {
            immo_bit_state = 7;
          }
          break;
        case 3:
          uVar5 = immo_get_bit();
          sVar6 = immo_rx_code;
          immo_rx_code = sVar6 << 1 | uVar5;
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
          uVar5 = immo_line_flags;
          if ((uVar5 & 0x20) == 0) {
            cVar4 = immo_bit_timer;
            if (cVar4 == '\0') {
              immo_bit_state = 7;
            }
          }
          else {
            uVar5 = immo_line_flags;
            if ((uVar5 & 0x10) == 0) {
              immo_bit_state = 7;
            }
            else {
              bVar3 = immo_rx_byte_count;
              if (bVar3 < 4) {
                uVar5 = immo_line_flags;
                immo_line_flags = uVar5 & 0xffef;
                uVar5 = immo_line_flags;
                immo_line_flags = uVar5 & 0xffdf;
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
          sVar6 = immo_get_bit();
          if (sVar6 == 0) {
            immo_bit_state = 6;
          }
          else {
            immo_bit_state = 7;
          }
          break;
        case 6:
          uVar5 = immo_rx_code;
          if ((uVar5 & 0x8000) != 0) {
            uVar5 = immo_rx_code;
            immo_rx_code = uVar5 & 0x7fff;
            uVar5 = immo_flags;
            immo_flags = uVar5 | 2;
          }
          uVar5 = immo_flags;
          immo_flags = uVar5 | 4;
          uVar5 = immo_flags;
          immo_flags = uVar5 & 0xfdff;
          immo_bit_count = 0;
          break;
        case 7:
          uVar5 = immo_flags;
          immo_flags = uVar5 & 0xfffb;
          uVar5 = immo_flags;
          immo_flags = uVar5 & 0xfdff;
          immo_bit_count = 0;
        }
      }
      uVar5 = immo_shift_reg;
      immo_shift_reg_save = uVar5;
      return uVar5;
    }
  }
  return uVar5;
}



//////// immo_frame_decode_case0 @ 121470  size 74
// callers: 

/* [med/e3_d] jump-table case body inside immo_frame_decode (quarantined) */

void switchD_12146e::immo_frame_decode_case0(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
code_r0x121470:
  uVar5 = immo_get_bit();
  sVar6 = immo_rx_code;
  uVar5 = sVar6 << 1 | uVar5;
  immo_rx_code = uVar5;
  if ((uVar5 & 0x1ff) == 0x1ff) {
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
  goto switchD_12146e_default;
  do {
    uVar1 = immo_bit_state;
    switch(uVar1) {
    case 0:
      goto code_r0x121470;
    case 1:
      uVar5 = immo_shift_reg;
      immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
      uVar4 = PSW;
      if ((uVar4 & 2) == 0) {
        immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
        immo_bit_state = 2;
      }
      else {
        cVar2 = immo_bit_count;
        immo_bit_count = cVar2 + -1;
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
        else {
          immo_bit_timer = cVar2 + -1;
        }
      }
    default:
switchD_12146e_default:
      uVar5 = immo_flags;
      if (((uVar5 & 0x200) == 0) || (bVar3 = immo_bit_count, bVar3 < 3)) {
        uVar1 = immo_shift_reg;
        immo_shift_reg_save = uVar1;
        return;
      }
      break;
    case 2:
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_rx_byte_count = 0;
        immo_rx_bit_count = 0;
        immo_bit_state = 3;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 3:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      immo_rx_code = sVar6 << 1 | uVar5;
      cVar2 = immo_rx_bit_count;
      immo_rx_bit_count = cVar2 + '\x01';
      bVar3 = immo_rx_bit_count;
      if (3 < bVar3) {
        cVar2 = immo_rx_byte_count;
        immo_rx_byte_count = cVar2 + '\x01';
        immo_bit_timer = 0xe;
        immo_bit_state = 4;
      }
      break;
    case 4:
      immo_decode_edge();
      uVar5 = immo_line_flags;
      if ((uVar5 & 0x20) == 0) {
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
      }
      else {
        uVar5 = immo_line_flags;
        if ((uVar5 & 0x10) == 0) {
          immo_bit_state = 7;
        }
        else {
          bVar3 = immo_rx_byte_count;
          if (bVar3 < 4) {
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffef;
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffdf;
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
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_bit_state = 6;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 6:
      uVar5 = immo_rx_code;
      if ((uVar5 & 0x8000) != 0) {
        uVar5 = immo_rx_code;
        immo_rx_code = uVar5 & 0x7fff;
        uVar5 = immo_flags;
        immo_flags = uVar5 | 2;
      }
      uVar5 = immo_flags;
      immo_flags = uVar5 | 4;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    case 7:
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfffb;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    }
  } while( true );
}



//////// immo_frame_decode_case1 @ 1214ba  size 58
// callers: 

/* [med/e3_d] jump-table case body inside immo_frame_decode (quarantined) */

void switchD_12146e::immo_frame_decode_case1(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
code_r0x1214ba:
  uVar5 = immo_shift_reg;
  immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
  uVar4 = PSW;
  if ((uVar4 & 2) == 0) {
    immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
    immo_bit_state = 2;
  }
  else {
    cVar2 = immo_bit_count;
    immo_bit_count = cVar2 + -1;
    cVar2 = immo_bit_timer;
    if (cVar2 == '\0') {
      immo_bit_state = 7;
    }
    else {
      immo_bit_timer = cVar2 + -1;
    }
  }
  goto switchD_12146e_default;
  do {
    uVar1 = immo_bit_state;
    switch(uVar1) {
    case 0:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      uVar5 = sVar6 << 1 | uVar5;
      immo_rx_code = uVar5;
      if ((uVar5 & 0x1ff) == 0x1ff) {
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
    default:
switchD_12146e_default:
      uVar5 = immo_flags;
      if (((uVar5 & 0x200) == 0) || (bVar3 = immo_bit_count, bVar3 < 3)) {
        uVar1 = immo_shift_reg;
        immo_shift_reg_save = uVar1;
        return;
      }
      break;
    case 1:
      goto code_r0x1214ba;
    case 2:
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_rx_byte_count = 0;
        immo_rx_bit_count = 0;
        immo_bit_state = 3;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 3:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      immo_rx_code = sVar6 << 1 | uVar5;
      cVar2 = immo_rx_bit_count;
      immo_rx_bit_count = cVar2 + '\x01';
      bVar3 = immo_rx_bit_count;
      if (3 < bVar3) {
        cVar2 = immo_rx_byte_count;
        immo_rx_byte_count = cVar2 + '\x01';
        immo_bit_timer = 0xe;
        immo_bit_state = 4;
      }
      break;
    case 4:
      immo_decode_edge();
      uVar5 = immo_line_flags;
      if ((uVar5 & 0x20) == 0) {
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
      }
      else {
        uVar5 = immo_line_flags;
        if ((uVar5 & 0x10) == 0) {
          immo_bit_state = 7;
        }
        else {
          bVar3 = immo_rx_byte_count;
          if (bVar3 < 4) {
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffef;
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffdf;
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
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_bit_state = 6;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 6:
      uVar5 = immo_rx_code;
      if ((uVar5 & 0x8000) != 0) {
        uVar5 = immo_rx_code;
        immo_rx_code = uVar5 & 0x7fff;
        uVar5 = immo_flags;
        immo_flags = uVar5 | 2;
      }
      uVar5 = immo_flags;
      immo_flags = uVar5 | 4;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    case 7:
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfffb;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    }
  } while( true );
}



//////// immo_frame_decode_case2 @ 1214f4  size 32
// callers: 

/* [med/e3_d] jump-table case body inside immo_frame_decode (quarantined) */

void switchD_12146e::immo_frame_decode_case2(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  short sVar5;
  ushort uVar6;
  
code_r0x1214f4:
  sVar5 = immo_get_bit();
  if (sVar5 == 0) {
    immo_rx_byte_count = 0;
    immo_rx_bit_count = 0;
    immo_bit_state = 3;
  }
  else {
    immo_bit_state = 7;
  }
  goto switchD_12146e_default;
  do {
    uVar1 = immo_bit_state;
    switch(uVar1) {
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
    default:
switchD_12146e_default:
      uVar6 = immo_flags;
      if (((uVar6 & 0x200) == 0) || (bVar3 = immo_bit_count, bVar3 < 3)) {
        uVar1 = immo_shift_reg;
        immo_shift_reg_save = uVar1;
        return;
      }
      break;
    case 1:
      uVar6 = immo_shift_reg;
      immo_shift_reg = uVar6 << 1 | uVar6 >> 0xf;
      uVar4 = PSW;
      if ((uVar4 & 2) == 0) {
        immo_shift_reg = uVar6 & 0x7fff | (uVar6 >> 0xf) << 0xf;
        immo_bit_state = 2;
      }
      else {
        cVar2 = immo_bit_count;
        immo_bit_count = cVar2 + -1;
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
        else {
          immo_bit_timer = cVar2 + -1;
        }
      }
      break;
    case 2:
      goto code_r0x1214f4;
    case 3:
      uVar6 = immo_get_bit();
      sVar5 = immo_rx_code;
      immo_rx_code = sVar5 << 1 | uVar6;
      cVar2 = immo_rx_bit_count;
      immo_rx_bit_count = cVar2 + '\x01';
      bVar3 = immo_rx_bit_count;
      if (3 < bVar3) {
        cVar2 = immo_rx_byte_count;
        immo_rx_byte_count = cVar2 + '\x01';
        immo_bit_timer = 0xe;
        immo_bit_state = 4;
      }
      break;
    case 4:
      immo_decode_edge();
      uVar6 = immo_line_flags;
      if ((uVar6 & 0x20) == 0) {
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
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
      break;
    }
  } while( true );
}



//////// immo_frame_decode_case3 @ 121514  size 46
// callers: 

/* [med/e3_d] jump-table case body inside immo_frame_decode (quarantined) */

void switchD_12146e::immo_frame_decode_case3(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
code_r0x121514:
  uVar5 = immo_get_bit();
  sVar6 = immo_rx_code;
  immo_rx_code = sVar6 << 1 | uVar5;
  cVar2 = immo_rx_bit_count;
  immo_rx_bit_count = cVar2 + '\x01';
  bVar3 = immo_rx_bit_count;
  if (3 < bVar3) {
    cVar2 = immo_rx_byte_count;
    immo_rx_byte_count = cVar2 + '\x01';
    immo_bit_timer = 0xe;
    immo_bit_state = 4;
  }
  goto switchD_12146e_default;
  do {
    uVar1 = immo_bit_state;
    switch(uVar1) {
    case 0:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      uVar5 = sVar6 << 1 | uVar5;
      immo_rx_code = uVar5;
      if ((uVar5 & 0x1ff) == 0x1ff) {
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
    default:
switchD_12146e_default:
      uVar5 = immo_flags;
      if (((uVar5 & 0x200) == 0) || (bVar3 = immo_bit_count, bVar3 < 3)) {
        uVar1 = immo_shift_reg;
        immo_shift_reg_save = uVar1;
        return;
      }
      break;
    case 1:
      uVar5 = immo_shift_reg;
      immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
      uVar4 = PSW;
      if ((uVar4 & 2) == 0) {
        immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
        immo_bit_state = 2;
      }
      else {
        cVar2 = immo_bit_count;
        immo_bit_count = cVar2 + -1;
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
        else {
          immo_bit_timer = cVar2 + -1;
        }
      }
      break;
    case 2:
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_rx_byte_count = 0;
        immo_rx_bit_count = 0;
        immo_bit_state = 3;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 3:
      goto code_r0x121514;
    case 4:
      immo_decode_edge();
      uVar5 = immo_line_flags;
      if ((uVar5 & 0x20) == 0) {
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
      }
      else {
        uVar5 = immo_line_flags;
        if ((uVar5 & 0x10) == 0) {
          immo_bit_state = 7;
        }
        else {
          bVar3 = immo_rx_byte_count;
          if (bVar3 < 4) {
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffef;
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffdf;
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
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_bit_state = 6;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 6:
      uVar5 = immo_rx_code;
      if ((uVar5 & 0x8000) != 0) {
        uVar5 = immo_rx_code;
        immo_rx_code = uVar5 & 0x7fff;
        uVar5 = immo_flags;
        immo_flags = uVar5 | 2;
      }
      uVar5 = immo_flags;
      immo_flags = uVar5 | 4;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    case 7:
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfffb;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    }
  } while( true );
}



//////// immo_frame_decode_case4 @ 121542  size 66
// callers: 

/* [med/e3_d] jump-table case body inside immo_frame_decode (quarantined) */

void switchD_12146e::immo_frame_decode_case4(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
code_r0x121542:
  immo_decode_edge();
  uVar5 = immo_line_flags;
  if ((uVar5 & 0x20) == 0) {
    cVar2 = immo_bit_timer;
    if (cVar2 == '\0') {
      immo_bit_state = 7;
    }
  }
  else {
    uVar5 = immo_line_flags;
    if ((uVar5 & 0x10) == 0) {
      immo_bit_state = 7;
    }
    else {
      bVar3 = immo_rx_byte_count;
      if (bVar3 < 4) {
        uVar5 = immo_line_flags;
        immo_line_flags = uVar5 & 0xffef;
        uVar5 = immo_line_flags;
        immo_line_flags = uVar5 & 0xffdf;
        immo_rx_bit_count = 0;
        immo_bit_state = 3;
      }
      else {
        immo_bit_state = 5;
      }
    }
  }
  goto switchD_12146e_default;
  do {
    uVar1 = immo_bit_state;
    switch(uVar1) {
    case 0:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      uVar5 = sVar6 << 1 | uVar5;
      immo_rx_code = uVar5;
      if ((uVar5 & 0x1ff) == 0x1ff) {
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
    default:
switchD_12146e_default:
      uVar5 = immo_flags;
      if (((uVar5 & 0x200) == 0) || (bVar3 = immo_bit_count, bVar3 < 3)) {
        uVar1 = immo_shift_reg;
        immo_shift_reg_save = uVar1;
        return;
      }
      break;
    case 1:
      uVar5 = immo_shift_reg;
      immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
      uVar4 = PSW;
      if ((uVar4 & 2) == 0) {
        immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
        immo_bit_state = 2;
      }
      else {
        cVar2 = immo_bit_count;
        immo_bit_count = cVar2 + -1;
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
        else {
          immo_bit_timer = cVar2 + -1;
        }
      }
      break;
    case 2:
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_rx_byte_count = 0;
        immo_rx_bit_count = 0;
        immo_bit_state = 3;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 3:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      immo_rx_code = sVar6 << 1 | uVar5;
      cVar2 = immo_rx_bit_count;
      immo_rx_bit_count = cVar2 + '\x01';
      bVar3 = immo_rx_bit_count;
      if (3 < bVar3) {
        cVar2 = immo_rx_byte_count;
        immo_rx_byte_count = cVar2 + '\x01';
        immo_bit_timer = 0xe;
        immo_bit_state = 4;
      }
      break;
    case 4:
      goto code_r0x121542;
    case 5:
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_bit_state = 6;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 6:
      uVar5 = immo_rx_code;
      if ((uVar5 & 0x8000) != 0) {
        uVar5 = immo_rx_code;
        immo_rx_code = uVar5 & 0x7fff;
        uVar5 = immo_flags;
        immo_flags = uVar5 | 2;
      }
      uVar5 = immo_flags;
      immo_flags = uVar5 | 4;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    case 7:
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfffb;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    }
  } while( true );
}



//////// immo_frame_decode_case5 @ 121584  size 24
// callers: 

/* [med/e3_d] jump-table case body inside immo_frame_decode (quarantined) */

void switchD_12146e::immo_frame_decode_case5(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
code_r0x121584:
  sVar6 = immo_get_bit();
  if (sVar6 == 0) {
    immo_bit_state = 6;
  }
  else {
    immo_bit_state = 7;
  }
  goto switchD_12146e_default;
  do {
    uVar1 = immo_bit_state;
    switch(uVar1) {
    case 0:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      uVar5 = sVar6 << 1 | uVar5;
      immo_rx_code = uVar5;
      if ((uVar5 & 0x1ff) == 0x1ff) {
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
    default:
switchD_12146e_default:
      uVar5 = immo_flags;
      if (((uVar5 & 0x200) == 0) || (bVar3 = immo_bit_count, bVar3 < 3)) {
        uVar1 = immo_shift_reg;
        immo_shift_reg_save = uVar1;
        return;
      }
      break;
    case 1:
      uVar5 = immo_shift_reg;
      immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
      uVar4 = PSW;
      if ((uVar4 & 2) == 0) {
        immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
        immo_bit_state = 2;
      }
      else {
        cVar2 = immo_bit_count;
        immo_bit_count = cVar2 + -1;
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
        else {
          immo_bit_timer = cVar2 + -1;
        }
      }
      break;
    case 2:
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_rx_byte_count = 0;
        immo_rx_bit_count = 0;
        immo_bit_state = 3;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 3:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      immo_rx_code = sVar6 << 1 | uVar5;
      cVar2 = immo_rx_bit_count;
      immo_rx_bit_count = cVar2 + '\x01';
      bVar3 = immo_rx_bit_count;
      if (3 < bVar3) {
        cVar2 = immo_rx_byte_count;
        immo_rx_byte_count = cVar2 + '\x01';
        immo_bit_timer = 0xe;
        immo_bit_state = 4;
      }
      break;
    case 4:
      immo_decode_edge();
      uVar5 = immo_line_flags;
      if ((uVar5 & 0x20) == 0) {
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
      }
      else {
        uVar5 = immo_line_flags;
        if ((uVar5 & 0x10) == 0) {
          immo_bit_state = 7;
        }
        else {
          bVar3 = immo_rx_byte_count;
          if (bVar3 < 4) {
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffef;
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffdf;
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
      goto code_r0x121584;
    case 6:
      uVar5 = immo_rx_code;
      if ((uVar5 & 0x8000) != 0) {
        uVar5 = immo_rx_code;
        immo_rx_code = uVar5 & 0x7fff;
        uVar5 = immo_flags;
        immo_flags = uVar5 | 2;
      }
      uVar5 = immo_flags;
      immo_flags = uVar5 | 4;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    case 7:
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfffb;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    }
  } while( true );
}



//////// immo_frame_decode_case6 @ 12159c  size 30
// callers: 

/* [med/e3_d] jump-table case body inside immo_frame_decode (quarantined) */

void switchD_12146e::immo_frame_decode_case6(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
code_r0x12159c:
  uVar5 = immo_rx_code;
  if ((uVar5 & 0x8000) != 0) {
    uVar5 = immo_rx_code;
    immo_rx_code = uVar5 & 0x7fff;
    uVar5 = immo_flags;
    immo_flags = uVar5 | 2;
  }
  uVar5 = immo_flags;
  immo_flags = uVar5 | 4;
  uVar5 = immo_flags;
  immo_flags = uVar5 & 0xfdff;
  immo_bit_count = 0;
  goto switchD_12146e_default;
  do {
    uVar1 = immo_bit_state;
    switch(uVar1) {
    case 0:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      uVar5 = sVar6 << 1 | uVar5;
      immo_rx_code = uVar5;
      if ((uVar5 & 0x1ff) == 0x1ff) {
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
    default:
switchD_12146e_default:
      uVar5 = immo_flags;
      if (((uVar5 & 0x200) == 0) || (bVar3 = immo_bit_count, bVar3 < 3)) {
        uVar1 = immo_shift_reg;
        immo_shift_reg_save = uVar1;
        return;
      }
      break;
    case 1:
      uVar5 = immo_shift_reg;
      immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
      uVar4 = PSW;
      if ((uVar4 & 2) == 0) {
        immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
        immo_bit_state = 2;
      }
      else {
        cVar2 = immo_bit_count;
        immo_bit_count = cVar2 + -1;
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
        else {
          immo_bit_timer = cVar2 + -1;
        }
      }
      break;
    case 2:
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_rx_byte_count = 0;
        immo_rx_bit_count = 0;
        immo_bit_state = 3;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 3:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      immo_rx_code = sVar6 << 1 | uVar5;
      cVar2 = immo_rx_bit_count;
      immo_rx_bit_count = cVar2 + '\x01';
      bVar3 = immo_rx_bit_count;
      if (3 < bVar3) {
        cVar2 = immo_rx_byte_count;
        immo_rx_byte_count = cVar2 + '\x01';
        immo_bit_timer = 0xe;
        immo_bit_state = 4;
      }
      break;
    case 4:
      immo_decode_edge();
      uVar5 = immo_line_flags;
      if ((uVar5 & 0x20) == 0) {
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
      }
      else {
        uVar5 = immo_line_flags;
        if ((uVar5 & 0x10) == 0) {
          immo_bit_state = 7;
        }
        else {
          bVar3 = immo_rx_byte_count;
          if (bVar3 < 4) {
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffef;
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffdf;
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
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_bit_state = 6;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 6:
      goto code_r0x12159c;
    case 7:
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfffb;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    }
  } while( true );
}



//////// immo_frame_decode_case7 @ 1215ba  size 32
// callers: 

/* [med/e3_d] jump-table case body inside immo_frame_decode (quarantined) */

void switchD_12146e::immo_frame_decode_case7(void)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  
code_r0x1215ba:
  uVar5 = immo_flags;
  immo_flags = uVar5 & 0xfffb;
  uVar5 = immo_flags;
  immo_flags = uVar5 & 0xfdff;
  immo_bit_count = 0;
  goto switchD_12146e_default;
  do {
    uVar1 = immo_bit_state;
    switch(uVar1) {
    case 0:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      uVar5 = sVar6 << 1 | uVar5;
      immo_rx_code = uVar5;
      if ((uVar5 & 0x1ff) == 0x1ff) {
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
    default:
switchD_12146e_default:
      uVar5 = immo_flags;
      if (((uVar5 & 0x200) == 0) || (bVar3 = immo_bit_count, bVar3 < 3)) {
        uVar1 = immo_shift_reg;
        immo_shift_reg_save = uVar1;
        return;
      }
      break;
    case 1:
      uVar5 = immo_shift_reg;
      immo_shift_reg = uVar5 << 1 | uVar5 >> 0xf;
      uVar4 = PSW;
      if ((uVar4 & 2) == 0) {
        immo_shift_reg = uVar5 & 0x7fff | (uVar5 >> 0xf) << 0xf;
        immo_bit_state = 2;
      }
      else {
        cVar2 = immo_bit_count;
        immo_bit_count = cVar2 + -1;
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
        else {
          immo_bit_timer = cVar2 + -1;
        }
      }
      break;
    case 2:
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_rx_byte_count = 0;
        immo_rx_bit_count = 0;
        immo_bit_state = 3;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 3:
      uVar5 = immo_get_bit();
      sVar6 = immo_rx_code;
      immo_rx_code = sVar6 << 1 | uVar5;
      cVar2 = immo_rx_bit_count;
      immo_rx_bit_count = cVar2 + '\x01';
      bVar3 = immo_rx_bit_count;
      if (3 < bVar3) {
        cVar2 = immo_rx_byte_count;
        immo_rx_byte_count = cVar2 + '\x01';
        immo_bit_timer = 0xe;
        immo_bit_state = 4;
      }
      break;
    case 4:
      immo_decode_edge();
      uVar5 = immo_line_flags;
      if ((uVar5 & 0x20) == 0) {
        cVar2 = immo_bit_timer;
        if (cVar2 == '\0') {
          immo_bit_state = 7;
        }
      }
      else {
        uVar5 = immo_line_flags;
        if ((uVar5 & 0x10) == 0) {
          immo_bit_state = 7;
        }
        else {
          bVar3 = immo_rx_byte_count;
          if (bVar3 < 4) {
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffef;
            uVar5 = immo_line_flags;
            immo_line_flags = uVar5 & 0xffdf;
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
      sVar6 = immo_get_bit();
      if (sVar6 == 0) {
        immo_bit_state = 6;
      }
      else {
        immo_bit_state = 7;
      }
      break;
    case 6:
      uVar5 = immo_rx_code;
      if ((uVar5 & 0x8000) != 0) {
        uVar5 = immo_rx_code;
        immo_rx_code = uVar5 & 0x7fff;
        uVar5 = immo_flags;
        immo_flags = uVar5 | 2;
      }
      uVar5 = immo_flags;
      immo_flags = uVar5 | 4;
      uVar5 = immo_flags;
      immo_flags = uVar5 & 0xfdff;
      immo_bit_count = 0;
      break;
    case 7:
      goto code_r0x1215ba;
    }
  } while( true );
}



//////// immo_frame_decode_tail @ 1215da  size 6
// callers: 1213a8

/* [med/e3_d] tail of immo_frame_decode switch (quarantined) */

void immo_frame_decode_tail(void)

{
  immo_frame_restart();
  return;
}



//////// immo_authorize_integrity_check @ 1215e0  size 134
// callers: 1387c6 138cee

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
    if (bVar6 + 1 != (ushort)bVar1) goto LAB_121610;
    bVar6 = immo_authorize_coded_a1;
    uVar4 = engine_authorize_flags;
    if (bVar6 - 2 != (uVar4 & 1)) goto LAB_121610;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  else {
LAB_121610:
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
        goto LAB_12164e;
      }
    }
  }
  uVar2 = PSW;
  PSW = uVar2 | 0x40;
LAB_12164e:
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



//////// immo_init_reset @ 121666  size 362
// callers: 12c3ca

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
    uVar5 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar5 & 0xfdff;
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
    uVar5 = ssc_state_flags;
    if (((uVar5 & 4) == 0) || ((crank_phase_opts & 1) == 0)) {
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
      if (((uVar5 & 0x400) == 0) && (uVar5 = immo_comm_flags, (uVar5 & 0x8000) == 0)) {
        uVar5 = immo_notauth_lamp_flag;
        immo_notauth_lamp_flag = uVar5 | 0x200;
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
              uVar5 = immo_notauth_lamp_flag;
              if ((uVar5 & 0x800) == 0) {
                uVar4 = immo_key_count;
                uVar4 = lib_add_u8_sat(uVar4,1);
                immo_key_count = uVar4;
              }
              else {
                uVar5 = immo_notauth_lamp_flag;
                immo_notauth_lamp_flag = uVar5 & 0xf7ff;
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
              uVar5 = immo_notauth_lamp_flag;
              if ((uVar5 & 0x800) == 0) {
                uVar4 = immo_key_count;
                uVar4 = lib_add_u8_sat(uVar4,1);
                immo_key_count = uVar4;
              }
              else {
                uVar5 = immo_notauth_lamp_flag;
                immo_notauth_lamp_flag = uVar5 & 0xf7ff;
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
      uVar5 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar5 | 0x200;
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



//////// immo_clear_penalty @ 1217d0  size 70
// callers: 12c6ca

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



//////// immo_authorize_set_both @ 121816  size 30
// callers: 1387c6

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



//////// immo_comm_request @ 121834  size 26
// callers: 12c4ac

/* [med/b15] request immo comm phase (immo_flags 0x2000, fd16.1, FUN_12ff16(2)) */

byte immo_comm_request(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = immo_option_byte & 0x20;
  if (bVar2 == 0) {
    uVar1 = immo_flags;
    immo_flags = uVar1 | 0x2000;
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 | 0x400;
      bVar2 = diag_event_counter_bump(2);
    }
  }
  return bVar2;
}



//////// immo_force_authorized @ 12184e  size 28
// callers: 12c712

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



//////// immo_key_on_manager @ 12186a  size 490
// callers: 12c516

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
  uVar7 = DAT_00fd54;
  if ((uVar7 & 4) == 0) {
    uVar7 = DAT_00fd54;
    if (((uVar7 & 8) != 0) && (uVar7 = fuel_start_flags, (uVar7 & 0x8000) == 0)) {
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
        uVar7 = immo_notauth_lamp_flag;
        immo_notauth_lamp_flag = uVar7 | 0x800;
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
        goto LAB_121a0e;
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
LAB_121a0e:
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



//////// immo_set_learn_pending @ 121a54  size 30
// callers: 121e5a 129302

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



//////// immo_compare_dispatch @ 121a72  size 36
// callers: 1211c4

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



//////// immo_learn_compare @ 121a96  size 150
// callers: 121a72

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
        if (((sVar2 == sVar4) && ((sVar2 != DAT_10bf80 && (sVar2 != 0x7ff0)))) && (sVar2 != 0)) {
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



//////// immo_compare_step @ 121b2c  size 192
// callers: 121a72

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



//////// immo_relearn_step @ 121bec  size 102
// callers: 121a72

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



//////// immo_finalize @ 121c52  size 34
// callers: 121bec 121a96 121b2c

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



//////// immo_propagate_runflag @ 121c74  size 12
// callers: 1211c4 121294 121666

/* [high/immo_full] immo_flags.0 -> fd14.0x8000 (immo-not-authorized flag for lamp driver) */

void immo_propagate_runflag(void)

{
  ushort uVar1;
  
  uVar1 = immo_flags;
  if ((uVar1 & 1) == 0) {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 & 0xfeff;
    return;
  }
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 | 0x100;
  return;
}



//////// immo_set_authorized @ 121c80  size 22
// callers: 121c52 121bec 121a96 121b2c 121666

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



//////// immo_set_locked @ 121c96  size 174
// callers: 121bec 121a96 121b2c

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



//////// immo_frame_restart @ 121d44  size 48
// callers: 1211c4 121c52 121294 121bec 1215da 121a96 121b2c 121666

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



//////// immo_get_bit @ 121d74  size 52
// callers: 121470 1214f4 121514 121da8 121584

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



//////// immo_decode_edge @ 121da8  size 102
// callers: 121542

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



//////// eep_record_present @ 121e0e  size 76
// callers: 121c96 12186a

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



//////// immo_eep_wipe_records @ 121e5a  size 190
// callers: 121c96 12186a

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



//////// dtc_ff_init @ 121f18  size 10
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



//////// dtc_env_clear @ 121f22  size 76
// callers: 12c6a6

/* [med/b15] clear DTC-environment arrays e6d4[]/e6d6[], set e64a=1/e64b=0 */

void dtc_env_clear(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd14;
  if ((uVar2 & 1) == 0) {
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
    uVar2 = DAT_00fd14;
    DAT_00fd14 = uVar2 & 0xfffe;
  }
  return;
}



//////// kwp_service_dispatch @ 121f6e  size 72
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
      (bVar1 = kwp_tbl_idx, (*(byte *)((uint3)((ushort)bVar1 * 6) + 0x111add) & 0x80) == 0)))) {
    kwp_neg_resp(0x11);
    return;
  }
  uVar2 = kwp_tbl_idx;
  os_far_call();
  return;
}



//////// kwp_session_cleanup @ 121fb6  size 24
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
  uVar1 = inj_prime_disable_mask;
  inj_prime_disable_mask = uVar1 & 0xfffe;
  uVar1 = inj_prime_disable_mask;
  inj_prime_disable_mask = uVar1 & 0xfffd;
  uVar1 = inj_prime_disable_mask;
  inj_prime_disable_mask = uVar1 & 0xfffb;
  uVar1 = inj_prime_disable_mask;
  inj_prime_disable_mask = uVar1 & 0xfff7;
  return;
}



//////// diag_lamp_on_req @ 121fce  size 10
// callers: 

/* [low/b15] set fd16.6 and raise lamp request FUN_12ff16(2) */

void diag_lamp_on_req(void)

{
  ushort uVar1;
  
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 | 0x8000;
  diag_event_counter_bump(2);
  return;
}



//////// diag_lamp_off_req @ 121fd8  size 10
// callers: 

/* [low/b15] clear fd16.6 and lower lamp request FUN_12ff16(3) */

void diag_lamp_off_req(void)

{
  ushort uVar1;
  
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0x7fff;
  diag_event_counter_bump(3);
  return;
}



//////// kwp_comm_control_reset @ 121fe2  size 18
// callers: 12c3ca

/* [low/b15] clear fd1e.5/fd16 comm-control and lamp state */

void kwp_comm_control_reset(void)

{
  ushort uVar1;
  
  uVar1 = immo_comm_flags;
  immo_comm_flags = uVar1 & 0xfeff;
  uVar1 = immo_notauth_lamp_flag;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 & 0x7fff;
    diag_event_counter_bump(3);
  }
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xefff;
  return;
}



//////// diag_clear_fd16_b3 @ 121ff4  size 4
// callers: 12c4ac

/* [med/b15] clear fd16 bit3 */

void diag_clear_fd16_b3(void)

{
  ushort uVar1;
  
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xefff;
  return;
}



//////// kwp_read_data_by_lid @ 121ff8  size 150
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
      uVar1 = uVar5 * 4 + 0xe308;
      *(undefined1 *)((uint3)(uVar8 & 0x3fff) + 0x108000) =
           *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) - 0x10000);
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
  sVar4 = kwp_resp_pending;
  if (sVar4 != 0) {
    kwp_resp_pending = sVar4 + -1;
  }
  return;
}



//////// stub_ret @ 12208e  size 2
// callers: 

/* [high/b15] empty stub: single return */

void stub_ret(void)

{
  return;
}



//////// kwp_read_id_block_53e0 @ 122090  size 16
// callers: 

/* [low/b15] KWP id-block response: copy 24 bytes via cal pointer table 0x53e0 */

void kwp_read_id_block_53e0(void)

{
  kwp_rdli_emit_block(2,0x56c2,0x18);
  return;
}



//////// kwp_neg_resp @ 1220a0  size 30
// callers: 124640 12240c 1220be 122324 121f6e 122cae 122f1c 122b0c 1226ae 122d3a 1220e2 122400 122e0c 122418 123860 1223f4 122a2a 122fd6 12239c 122424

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



//////// kwp_svc_stop_comm @ 1220be  size 36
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



//////// kwp_svc_tester_present @ 1220e2  size 34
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



//////// diag_flash_prog_id @ 122104  size 70
// callers: 1287de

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



//////// kwp_find_service @ 12214a  size 48
// callers: 121f6e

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
    if (*(char *)((uint3)((ushort)bVar1 * 6) + 0x111adc) == cVar2) {
      return 1;
    }
    cVar2 = kwp_tbl_idx;
    kwp_tbl_idx = cVar2 + '\x01';
    bVar1 = kwp_tbl_idx;
  } while (bVar1 < 0xc);
  return 0;
}



//////// kwp_session_permitted @ 12217a  size 26
// callers: 122e0c 122324 122cae 122a2a 122f1c 122b0c 1226ae 122d3a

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



//////// kwp_find_session_subfn @ 122194  size 46
// callers: 122324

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
    if (*(char *)((uint3)*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) + 0x111ad8) == cVar2)
    break;
    uVar3 = 0;
    *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) =
         *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + '\x01';
  }
  return 1;
}



//////// kwp_rdbli_find @ 1221c2  size 174
// callers: 12239c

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
    bVar1 = *(byte *)((uint3)bVar2 * 2 + 0x111d00);
    bVar3 = kwp_req_subfn;
    bVar4 = kwp_req_subfn;
    if ((bVar1 == bVar4 || bVar1 < bVar3) &&
       (bVar1 = kwp_req_subfn, bVar1 <= *(byte *)((uint3)bVar2 * 2 + 0x111d01))) {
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
      if (*(char *)((uint3)((ushort)bVar1 * 6) + 0x111b24) == cVar5) {
        bVar2 = kwp_session_mask;
        bVar3 = kwp_session_mask;
        if (bVar3 != (bVar2 & *(byte *)((uint3)((ushort)bVar1 * 6 + 0x5b25 & 0x3fff) + 0x108000))) {
          return 3;
        }
        bVar1 = kwp_tbl_idx;
        cVar5 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x111b25));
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



//////// kwp_wdli_check_mode @ 122270  size 106
// callers: 122b0c

/* [med/b16] WriteDataByLocalId: validate transfer/mode byte (resp_byte0) against record type at
   0x111903, return 0/1/2 */

undefined2 kwp_wdli_check_mode(void)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = kwp_tbl_idx;
  cVar1 = *(char *)((uint3)bVar2 * 8 + 0x111be7);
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



//////// kwp_rdli_emit_block @ 1222da  size 36
// callers: 122090 122424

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



//////// kwp_copy_resp_to_mem @ 1222fe  size 38
// callers: 122a2a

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



//////// kwp_svc_session_control @ 122324  size 120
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
      cVar3 = kwp_session_permitted(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x111add));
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



//////// kwp_svc_read_data_by_lid @ 12239c  size 96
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
            uVar9 = uVar7 * 4 + 0xe654;
            uVar2 = uStack_c + 1;
            *(undefined1 *)((uint3)(uStack_c & 0x3fff) + 0x108000) =
                 *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) - 0x10000);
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
              uVar7 = uVar9 * 4 + 0xe308;
              uVar3 = uStack_a + 1;
              *(undefined1 *)((uint3)(uStack_a & 0x3fff) + 0x108000) =
                   *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar7 & 0x3fff) + 0x108000) - 0x10000)
              ;
              uVar2 = *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x108000);
              uVar7 = *(short *)((uint3)(uVar9 * 4 + 0xe30a & 0x3fff) + 0x108000) +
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
            uVar9 = DAT_00fd14;
            DAT_00fd14 = uVar9 | 2;
          }
        }
        else if (bVar1 == 5) {
          kwp_resp_sid = 0x61;
          kwp_resp_ready = 2;
          uVar9 = boot_mode_bits;
          boot_mode_bits = uVar9 & 0xff7f;
          kwp_ddli_e1_id = 0;
          kwp_resp_pending = 0;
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
        kwp_rdli_emit_block(2,*(undefined2 *)((uint3)((ushort)bVar1 * 6) + 0x111b28),
                            *(undefined1 *)((uint3)((ushort)bVar8 * 6) + 0x111b26));
        kwp_resp_sid = 0x61;
        bVar1 = kwp_tbl_idx;
        uVar7 = (ushort)bVar1 * 6;
        kwp_resp_ready = *(char *)((uint3)uVar7 + 0x111b26) + '\x02';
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



//////// kwp_rdli_case1_nrc12 @ 1223f4  size 12
// callers: 

/* [high/b16] RDLI switch case 1: send NRC 0x12 (subFunctionNotSupported) */

void switchD_1223f2::kwp_rdli_case1_nrc12(void)

{
  kwp_neg_resp(0x12);
  return;
}



//////// kwp_rdli_case2_nrc11 @ 122400  size 12
// callers: 

/* [high/b16] RDLI switch case 2: send NRC 0x11 (serviceNotSupported) */

void switchD_1223f2::kwp_rdli_case2_nrc11(void)

{
  kwp_neg_resp(0x11);
  return;
}



//////// kwp_rdli_case3_nrc22 @ 12240c  size 12
// callers: 

/* [high/b16] RDLI switch case 3: send NRC 0x22 (conditionsNotCorrect) */

void switchD_1223f2::kwp_rdli_case3_nrc22(void)

{
  kwp_neg_resp(0x22);
  return;
}



//////// kwp_rdli_case4_nrc22 @ 122418  size 12
// callers: 

/* [high/b16] RDLI switch case 4: send NRC 0x22 (conditionsNotCorrect) */

void switchD_1223f2::kwp_rdli_case4_nrc22(void)

{
  kwp_neg_resp(0x22);
  return;
}



//////// kwp_rdli_case0_read @ 122424  size 642
// callers: 

/* [high/b16] RDLI switch case 0: LID read body (0x81 ECU-ID / 0xE0 / 0xE1 / default), builds
   response (duplicate of inline body in 122c96) */

ushort switchD_1223f2::kwp_rdli_case0_read(void)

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
        uVar9 = uVar7 * 4 + 0xe654;
        uVar2 = uStack0002 + 1;
        *(undefined1 *)((uint3)(uStack0002 & 0x3fff) + 0x108000) =
             *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar9 & 0x3fff) + 0x108000) - 0x10000);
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
          uVar7 = uVar9 * 4 + 0xe308;
          uVar3 = uStack0004 + 1;
          *(undefined1 *)((uint3)(uStack0004 & 0x3fff) + 0x108000) =
               *(undefined1 *)((uint3)*(ushort *)((uint3)(uVar7 & 0x3fff) + 0x108000) - 0x10000);
          uVar2 = *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x108000);
          uVar7 = *(short *)((uint3)(uVar9 * 4 + 0xe30a & 0x3fff) + 0x108000) +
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
        uVar9 = DAT_00fd14;
        DAT_00fd14 = uVar9 | 2;
      }
    }
    else if (bVar1 == 5) {
      kwp_resp_sid = 0x61;
      kwp_resp_ready = 2;
      uVar9 = boot_mode_bits;
      boot_mode_bits = uVar9 & 0xff7f;
      kwp_ddli_e1_id = 0;
      kwp_resp_pending = 0;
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
    kwp_rdli_emit_block(2,*(undefined2 *)((uint3)((ushort)bVar1 * 6) + 0x111b28),
                        *(undefined1 *)((uint3)((ushort)bVar8 * 6) + 0x111b26));
    kwp_resp_sid = 0x61;
    bVar1 = kwp_tbl_idx;
    uVar7 = (ushort)bVar1 * 6;
    kwp_resp_ready = *(char *)((uint3)uVar7 + 0x111b26) + '\x02';
  }
  return uVar7;
}



//////// kwp_svc_ddli @ 1226ae  size 892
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
          if (*(char *)((uint3)local_10 + 0x111b24) == cVar5) {
            uVar7 = uVar7 * 6 + 0x5b25;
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
         (uVar7 = DAT_00fd14, (uVar7 & 2) == 0)) {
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
          (&DAT_00e30a)[(uint3)bVar2 * 2] = local_10;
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
          uVar7 = DAT_00fd14;
          DAT_00fd14 = uVar7 | 2;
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
        uVar7 = DAT_00fd14;
        DAT_00fd14 = uVar7 & 0xfffd;
        kwp_ddli_e1_count = 0;
        kwp_ddli_e1_mode_mask = 0;
        uVar7 = 0;
        do {
          local_10 = 0;
          *(undefined2 *)((int3)&kwp_ddli_e1_def + (uint3)(uVar7 << 2)) = 0;
          *(undefined2 *)((int3)&DAT_00e30a + (uint3)(uVar7 << 2)) = 0;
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



//////// kwp_svc_write_mem_by_addr @ 122a2a  size 226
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
    cVar6 = kwp_session_permitted(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x111add));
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
          cVar6 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x111add));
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



//////// kwp_svc_write_data_by_lid @ 122b0c  size 418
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
      if (*(char *)((uint3)bVar1 * 8 + 0x111be4) == cVar3) {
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
            uVar6 = immo_notauth_lamp_flag;
            immo_notauth_lamp_flag = uVar6 | 0x4000;
            kwp_resp_sid = 0x7b;
            kwp_resp_ready = 2;
          }
        }
        else {
          sVar5 = kwp_wdli_check_mode();
          if (sVar5 == 0) {
            bVar1 = kwp_tbl_idx;
            cVar3 = kwp_session_permitted(*(undefined1 *)((uint3)bVar1 * 8 + 0x111be5));
            if (cVar3 == '\0') {
              kwp_neg_resp(0x11);
            }
            else {
              bVar4 = diag_immo_status_bits();
              bVar1 = kwp_tbl_idx;
              if ((bVar4 & *(byte *)((uint3)bVar1 * 8 + 0x111be6)) == 0) {
                bVar1 = kwp_tbl_idx;
                cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)bVar1 * 8 + 0x111be5));
                if (cVar3 == '\0') goto LAB_122bf0;
                uVar7 = 0;
              }
              else {
LAB_122bf0:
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



//////// kwp_svc_clear_diag @ 122cae  size 140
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
  cVar2 = kwp_session_permitted(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x111b25));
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



//////// kwp_svc_ecu_reset @ 122d3a  size 210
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
      if (*(char *)((uint3)bVar1 * 8 + 0x111bf4) == cVar2) {
        cVar2 = kwp_session_permitted(*(undefined1 *)((uint3)bVar1 * 8 + 0x111bf5));
        if (cVar2 == '\0') {
          kwp_neg_resp(0x11);
        }
        else {
          bVar1 = kwp_tbl_idx;
          cVar2 = kwp_immo_access_check(*(undefined1 *)((uint3)bVar1 * 8 + 0x111bf5));
          if (cVar2 == '\0') {
            kwp_neg_resp(0x22);
          }
          else {
            bVar3 = diag_immo_status_bits();
            bVar1 = kwp_tbl_idx;
            if ((bVar3 & *(byte *)((uint3)bVar1 * 8 + 0x111bf6)) == 0) {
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



//////// kwp_svc_start_routine @ 122e0c  size 272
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
      if (*(char *)((uint3)((ushort)bVar1 * 10) + 0x111c14) == cVar4) {
        bVar1 = kwp_tbl_idx;
        bVar1 = *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c15);
        bVar3 = kwp_resp_ready;
        if (((bVar3 == (bVar1 & 0x7f)) &&
            ((cVar4 = kwp_resp_byte0, cVar4 == '\0' ||
             (((bVar1 & 0x80) != 0 && (cVar4 = kwp_resp_byte0, cVar4 == '\x01')))))) &&
           ((cVar4 = kwp_req_subfn, cVar4 != -0x5e ||
            ((cVar4 = kwp_resp_byte1, cVar4 == '\0' && (cVar4 = kwp_resp_byte2, cVar4 == '\0'))))))
        {
          bVar1 = kwp_tbl_idx;
          cVar4 = kwp_session_permitted(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111c16));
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



//////// kwp_svc_stop_routine @ 122f1c  size 186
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
      if (*(char *)((uint3)bVar1 * 8 + 0x111c50) == cVar3) {
        cVar3 = kwp_resp_byte0;
        if (cVar3 == '\0') {
          cVar3 = kwp_session_permitted(*(undefined1 *)((uint3)bVar1 * 8 + 0x111c51));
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



//////// kwp_svc_io_control @ 122fd6  size 456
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
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 6) + 0x111add));
  cVar4 = kwp_resp_ready;
  if (((cVar4 == '\x04') && (bVar1 = kwp_req_subfn, 0x7f < bVar1)) &&
     (((cVar4 = kwp_resp_byte0, cVar4 == '\0' ||
       ((cVar4 = kwp_resp_byte0, cVar4 == '\x11' && (cVar4 = kwp_resp_byte1, cVar4 == '\0')))) ||
      ((cVar4 = kwp_resp_byte0, cVar4 == '\x01' && (cVar4 = kwp_resp_byte1, cVar4 == '\0')))))) {
    kwp_tbl_idx = 0;
    do {
      bVar1 = kwp_tbl_idx;
      cVar4 = kwp_req_subfn;
      if (*(char *)((uint3)bVar1 * 4 + 0x111c58) == cVar4) {
        bVar1 = kwp_tbl_idx;
        cVar4 = diag_act_validate_descriptor(*(undefined2 *)((uint3)bVar1 * 4 + 0x111c5a));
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
            sVar5 = diag_act_start(*(undefined2 *)((uint3)bVar1 * 4 + 0x111c5a),uVar2);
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
            sVar5 = diag_act_stop_byid(*(undefined2 *)((uint3)bVar1 * 4 + 0x111c5a));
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
            sVar5 = diag_act_query(*(undefined2 *)((uint3)bVar1 * 4 + 0x111c5a));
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



//////// kwp_routine_wdli81_stub @ 12319e  size 4
// callers: 

/* [med/b16] WriteDataByLocalId LID 0x81 record handler stub, returns 0 (LID 0x81 handled by inline
   ID path in 123406) */

undefined1 kwp_routine_wdli81_stub(void)

{
  return 0;
}



//////// kwp_routine_a0 @ 1231a2  size 178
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
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111c16));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c17)) == 0) {
      uVar2 = inj_prime_disable_mask;
      inj_prime_disable_mask = uVar2 | 1;
      uVar2 = inj_prime_disable_mask;
      inj_prime_disable_mask = uVar2 | 2;
      uVar2 = inj_prime_disable_mask;
      inj_prime_disable_mask = uVar2 | 4;
      uVar2 = inj_prime_disable_mask;
      inj_prime_disable_mask = uVar2 | 8;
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
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c18)) == 0) {
      uVar2 = inj_prime_disable_mask;
      if (((((uVar2 & 1) == 0) || (uVar2 = inj_prime_disable_mask, (uVar2 & 2) == 0)) ||
          (uVar2 = inj_prime_disable_mask, (uVar2 & 4) == 0)) ||
         (uVar2 = inj_prime_disable_mask, (uVar2 & 8) == 0)) {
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



//////// kwp_routine_a0_stop @ 123254  size 120
// callers: 

/* [med/b16] StopRoutine RID 0xA0: clear fdc6 bits 0-3 (end actuator test) */

ushort kwp_routine_a0_stop(ushort param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  
  if ((char)param_1 == '\0') {
    uVar2 = inj_prime_disable_mask;
    if (((((uVar2 & 1) == 0) || (uVar2 = inj_prime_disable_mask, (uVar2 & 2) == 0)) ||
        (uVar2 = inj_prime_disable_mask, (uVar2 & 4) == 0)) ||
       (uVar2 = inj_prime_disable_mask, (uVar2 & 8) == 0)) {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x12;
      param_1 = param_1 & 0xff00;
    }
    else {
      bVar1 = kwp_tbl_idx;
      param_1 = kwp_immo_access_check(*(undefined1 *)((uint3)bVar1 * 8 + 0x111c51),param_1);
      if ((char)param_1 == '\0') {
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
        param_1 = param_1 & 0xff00;
      }
      else {
        bVar3 = diag_immo_status_bits();
        bVar1 = kwp_tbl_idx;
        if ((bVar3 & *(byte *)((uint3)bVar1 * 8 + 0x111c52)) == 0) {
          uVar2 = inj_prime_disable_mask;
          inj_prime_disable_mask = uVar2 & 0xfffe;
          uVar2 = inj_prime_disable_mask;
          inj_prime_disable_mask = uVar2 & 0xfffd;
          uVar2 = inj_prime_disable_mask;
          inj_prime_disable_mask = uVar2 & 0xfffb;
          uVar2 = inj_prime_disable_mask;
          inj_prime_disable_mask = uVar2 & 0xfff7;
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



//////// kwp_routine_a1 @ 1232cc  size 160
// callers: 

/* [med/b16] RoutineControl RID 0xA1 start: set fd1e bit 0x20 actuator, report active via fd1e */

char kwp_routine_a1(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111c16));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c17)) == 0) {
      uVar2 = immo_comm_flags;
      immo_comm_flags = uVar2 | 0x100;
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
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c18)) == 0) {
      uVar2 = immo_comm_flags;
      if ((uVar2 & 0x100) == 0) {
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



//////// kwp_routine_a3 @ 12336c  size 158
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
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111c16));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c17)) == 0) {
      uVar2 = DAT_00fd14;
      DAT_00fd14 = uVar2 | 1;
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
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c18)) == 0) {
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



//////// kwp_routine_a4 @ 12340a  size 190
// callers: 

/* [med/b16] RoutineControl RID 0xA4 start: requires crank sync; set fd16 bit 0x4000 unless 0x400
   busy */

char kwp_routine_a4(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  if (DAT_108060 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x11;
    param_1 = '\0';
  }
  else {
    bVar1 = kwp_tbl_idx;
    cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111c16));
    if (cVar3 == '\0') {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
      param_1 = '\0';
    }
    else if (param_1 == '\0') {
      bVar4 = diag_immo_status_bits();
      bVar1 = kwp_tbl_idx;
      if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c17)) == 0) {
        uVar2 = DAT_00fd14;
        if ((uVar2 & 8) == 0) {
          uVar2 = DAT_00fd14;
          DAT_00fd14 = uVar2 | 0x80;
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
      if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c18)) == 0) {
        uVar2 = DAT_00fd14;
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
  }
  return param_1;
}



//////// kwp_routine_a2 @ 1234c8  size 174
// callers: 

/* [med/b16] RoutineControl RID 0xA2 start: set fd16 bit 0x8, feedback read from fd74 bit 0x8 */

char kwp_routine_a2(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111c16));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c17)) == 0) {
      uVar2 = immo_notauth_lamp_flag;
      if ((uVar2 & 0x1000) == 0) {
        uVar2 = immo_notauth_lamp_flag;
        immo_notauth_lamp_flag = uVar2 | 0x1000;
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
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c18)) == 0) {
      uVar2 = diag_monitor_enable_flags;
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



//////// kwp_routine_a6 @ 123576  size 180
// callers: 

/* [med/b16] RoutineControl RID 0xA6 start: set fd16 bit 0x10, clear high nibble of f730 */

char kwp_routine_a6(char param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  bVar1 = kwp_tbl_idx;
  cVar3 = kwp_immo_access_check(*(undefined1 *)((uint3)((ushort)bVar1 * 10) + 0x111c16));
  if (cVar3 == '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = 0x22;
    param_1 = '\0';
  }
  else if (param_1 == '\0') {
    bVar4 = diag_immo_status_bits();
    bVar1 = kwp_tbl_idx;
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c17)) == 0) {
      uVar2 = immo_notauth_lamp_flag;
      if ((uVar2 & 0x2000) == 0) {
        uVar2 = immo_notauth_lamp_flag;
        immo_notauth_lamp_flag = uVar2 | 0x2000;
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
    if ((bVar4 & *(byte *)((uint3)((ushort)bVar1 * 10) + 0x111c18)) == 0) {
      uVar2 = immo_notauth_lamp_flag;
      if ((uVar2 & 0x2000) == 0) {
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



//////// kwp_build_status_block @ 12362a  size 532
// callers: 122424

/* [med/b16] assemble 17-byte measurement/fault status block E089..E099 from DTC debounce/fault
   state for RDLI default LID */

void kwp_build_status_block(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  short sVar5;
  
  sVar5 = can_lamp_pending;
  cVar3 = diag_dbnc_blk;
  bVar2 = can_lamp_latch_a;
  kwp_status_block = (sVar5 != 0) << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  cVar4 = DAT_00f6b0;
  cVar3 = DAT_00f6a5;
  bVar2 = can_lamp_latch_b;
  DAT_00e0a0 = (cVar4 != 'd') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  DAT_00e0a1 = 0;
  bVar2 = can_net_req_bits1;
  if ((bVar2 & 2) == 0) {
    uVar1 = kwp_status_defaults;
    DAT_00e0a2 = uVar1;
  }
  else {
    cVar4 = DAT_00f6ac;
    cVar3 = DAT_00f6a7;
    bVar2 = DAT_00e637;
    DAT_00e0a2 = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  bVar2 = can_net_req_bits1;
  if ((bVar2 & 4) == 0) {
    uVar1 = DAT_00e0ec;
    DAT_00e0a3 = uVar1;
  }
  else {
    cVar4 = DAT_00f6af;
    cVar3 = DAT_00f6aa;
    bVar2 = DAT_00e63a;
    DAT_00e0a3 = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  bVar2 = can_net_req_bits1;
  if ((bVar2 & 8) == 0) {
    uVar1 = DAT_00e0ed;
    DAT_00e0a4 = uVar1;
  }
  else {
    cVar4 = DAT_00f6ad;
    cVar3 = DAT_00f6a8;
    bVar2 = DAT_00e638;
    DAT_00e0a4 = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  bVar2 = can_net_req_bits1;
  if ((bVar2 & 0x10) == 0) {
    uVar1 = DAT_00e0ee;
    DAT_00e0a5 = uVar1;
  }
  else {
    cVar4 = DAT_00f6ae;
    cVar3 = DAT_00f6a9;
    bVar2 = DAT_00e639;
    DAT_00e0a5 = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  uVar1 = DAT_00e0ef;
  DAT_00e0a6 = uVar1;
  uVar1 = DAT_00e0f0;
  DAT_00e0a7 = uVar1;
  uVar1 = DAT_00e0f1;
  DAT_00e0a8 = uVar1;
  bVar2 = can_net_req_bits2;
  if ((bVar2 & 1) == 0) {
    uVar1 = DAT_00e0f2;
    DAT_00e0a9 = uVar1;
  }
  else {
    cVar4 = DAT_00f6ab;
    cVar3 = DAT_00f6a6;
    bVar2 = can_lamp_latch_arr;
    DAT_00e0a9 = (cVar4 != 'h') << 7 | (cVar3 == -1) << 6 | bVar2 & 0x3f;
  }
  uVar1 = DAT_00e0f3;
  DAT_00e0aa = uVar1;
  uVar1 = DAT_00e0f4;
  DAT_00e0ab = uVar1;
  uVar1 = DAT_00e0f5;
  DAT_00e0ac = uVar1;
  uVar1 = DAT_00e0f6;
  DAT_00e0ad = uVar1;
  uVar1 = DAT_00e0f7;
  DAT_00e0ae = uVar1;
  uVar1 = DAT_00e0f8;
  DAT_00e0af = uVar1;
  return;
}



//////// obd_svc_session_abort @ 12383e  size 34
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
  uVar1 = DAT_00fd14;
  DAT_00fd14 = uVar1 & 0xfffb;
  kwp_obd_src_addr = 0x7a;
  uVar1 = obd_iso_tx_enable & 1;
  if ((obd_iso_tx_enable & 1) != 0) {
    uVar1 = can_app_cmd_dispatch(3);
  }
  return uVar1;
}



//////// obd_service_dispatch @ 123860  size 194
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
  
  uVar8 = 0x5d74;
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
    while ((bVar7 < 9 && (!bVar9))) {
      bVar4 = *(byte *)((uint3)(uVar8 & 0x3fff) + 0x108000);
      bVar1 = kwp_resp_sid;
      if (bVar4 == bVar1) {
        bVar9 = true;
        cVar2 = kwp_resp_ready;
        if (*(char *)((uint3)(uVar8 + 1 & 0x3fff) + 0x108000) == cVar2) {
          cVar2 = kwp_resp_sid;
          if (cVar2 == -0x7e) {
            uVar6 = DAT_00fd14;
            DAT_00fd14 = uVar6 | 4;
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



//////// obd_resp_continue @ 123922  size 24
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
    uVar6 = diag_mode06_test_results();
    break;
  case 3:
    uVar6 = obd_mode07_read_pending_dtc();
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
  case 0x11:
    kwp_resp_sid = 9;
    kwp_req_subfn = 6;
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
      uVar5 = DAT_00fd14;
      if ((uVar5 & 4) != 0) {
        uVar5 = boot_mode_bits;
        boot_mode_bits = uVar5 | 0x40;
      }
    }
  }
  return uVar6;
}



//////// obd_resp_continue_case1 @ 12393a  size 6
// callers: 

/* [high/e3_d] pager state 1 -> Mode 03 */

void switchD_123938::obd_resp_continue_case1(void)

{
  diag_mode03_read_dtc();
  return;
}



//////// obd_resp_continue_case2 @ 123940  size 6
// callers: 

/* [high/e3_d] pager state 2 -> Mode 06 */

void switchD_123938::obd_resp_continue_case2(void)

{
  diag_mode06_test_results();
  return;
}



//////// obd_resp_continue_case3 @ 123946  size 6
// callers: 

/* [high/e3_d] pager state 3 -> Mode 07 (new in E3) */

void switchD_123938::obd_resp_continue_case3(void)

{
  obd_mode07_read_pending_dtc();
  return;
}



//////// obd_resp_continue_case4 @ 12394c  size 6
// callers: 

/* [high/e3_d] pager states 4-8 -> Mode 09; replaces wrong port name os_power_off */

void switchD_123938::obd_resp_continue_case4(void)

{
  diag_mode09_vehicle_info();
  return;
}



//////// obd_resp_continue_case9 @ 123952  size 6
// callers: 

/* [high/e3_d] pager states 9-16 -> Mode 09 */

void switchD_123938::obd_resp_continue_case9(void)

{
  diag_mode09_vehicle_info();
  return;
}



//////// obd_resp_continue_case17 @ 123958  size 18
// callers: 

/* [high/e3_d] pager state 0x11: re-issue Mode 09 INFOTYPE 06 (CVN pending); replaces wrong port
   name obd_m01_pid1c_case */

void switchD_123938::obd_resp_continue_case17(void)

{
  kwp_resp_sid = 9;
  kwp_req_subfn = 6;
  diag_mode09_vehicle_info();
  return;
}



//////// obd_resp_finish_tx @ 12396a  size 66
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
    uVar4 = DAT_00fd14;
    if ((uVar4 & 4) != 0) {
      uVar4 = boot_mode_bits;
      boot_mode_bits = uVar4 | 0x40;
    }
  }
  return uVar5;
}



//////// obd_svc_stopcomm_clear @ 1239ac  size 18
// callers: 

/* [med/b17] clears StopCommunication-pending flag fd16.9 and, if cal 0x33c.0, queues msg via
   11a9d2(6) */

ushort obd_svc_stopcomm_clear(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd14;
  DAT_00fd14 = uVar1 & 0xfffb;
  uVar1 = obd_iso_tx_enable & 1;
  if ((obd_iso_tx_enable & 1) != 0) {
    uVar1 = can_app_cmd_dispatch(6);
  }
  return uVar1;
}



//////// obd_calc_pid04_load @ 1239be  size 148
// callers: 123a52 13559c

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
  uVar5 = lib_interp1d_u8_equidistant(0xeb,0x5dac,~bVar3);
  uVar6 = diag_model_load_filt;
  uVar1 = (uint)(uVar5 & 0xff) * (uint)uVar6;
  iVar2 = (uVar1 >> 7) + (uint)(((ushort)uVar1 & 0x40) >> 6);
  lib_axis_save_x();
  uVar4 = lib_interp1d_u8(0xf4);
  uVar6 = lib_div_u32_u16_sat((short)iVar2,(short)((uint)iVar2 >> 0x10),uVar4,uVar4);
  if (0xff < uVar6) {
    uVar6 = 0xff;
  }
  obd_pid04_load = (char)uVar6;
  return;
}



//////// obd_mode01_read_current_data @ 123a52  size 828
// callers: 

/* [high/e3_d] OBD Mode 01: PID compare chain 00,01,03-07,0B-0F,11,13,14,15,1C,20,21,30,31 */

void obd_mode01_read_current_data(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  byte local_6 [2];
  undefined1 local_4;
  undefined1 local_3;
  
  uVar7 = 0;
  cVar2 = kwp_req_subfn;
  if (cVar2 == '\0') {
    kwp_resp_byte0 = obd_m01_pid00_support;
    kwp_resp_byte1 = DAT_1080d7;
    kwp_resp_byte2 = DAT_1080d8;
    kwp_resp_byte3 = DAT_1080d9;
    kwp_resp_ready = 6;
  }
  else if (cVar2 == '\x01') {
    uVar6 = dtc_count_stored();
    kwp_resp_byte0 = uVar6;
    uVar3 = diag_lamp_status;
    if ((uVar3 & 0x400) != 0) {
      bVar1 = kwp_resp_byte0;
      kwp_resp_byte0 = bVar1 | 0x80;
    }
    local_6[0] = obd_m01_pid01_monitor_support & 7;
    uVar3 = dtc_ff_control_word;
    if (((uVar3 & 0x800) == 0) && ((obd_m01_pid01_monitor_support & 1) != 0)) {
      local_6[0] = local_6[0] | 0x10;
    }
    uVar3 = dtc_ff_control_word;
    if (((uVar3 & 0x20) == 0) && ((obd_m01_pid01_monitor_support & 2) != 0)) {
      local_6[0] = local_6[0] | 0x20;
    }
    uVar3 = dtc_ff_control_word;
    if (((uVar3 & 1) == 0) && ((obd_m01_pid01_monitor_support & 4) != 0)) {
      local_6[0] = local_6[0] | 0x40;
    }
    kwp_resp_byte1 = local_6[0];
    kwp_resp_byte2 = obd_m01_pid01_readiness_support;
    uVar3 = ff_capture_flags;
    if (((uVar3 & 0x4000) == 0) && ((obd_m01_pid01_readiness_support & 1) != 0)) {
      bVar1 = obd_pid01_byte_d;
      obd_pid01_byte_d = bVar1 | 1;
    }
    else {
      bVar1 = obd_pid01_byte_d;
      obd_pid01_byte_d = bVar1 & 0xfe;
    }
    uVar3 = dtc_ff_control_word;
    if (((uVar3 & 0x40) == 0) && ((obd_m01_pid01_readiness_support & 0x20) != 0)) {
      bVar1 = obd_pid01_byte_d;
      obd_pid01_byte_d = bVar1 | 0x20;
    }
    else {
      bVar1 = obd_pid01_byte_d;
      obd_pid01_byte_d = bVar1 & 0xdf;
    }
    uVar6 = obd_pid01_byte_d;
    kwp_resp_byte3 = uVar6;
    kwp_resp_ready = 6;
  }
  else if (cVar2 == '\x03') {
    uVar4 = PSW;
    uVar3 = immo_status_word;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar3 & 0x80) >> 7 ^ 1) << 6;
    uVar5 = PSW;
    uVar3 = immo_status_word;
    kwp_resp_byte0 = (byte)((uVar5 & 0x40) >> 6) | (byte)(((uVar3 & 0x80) >> 7) << 1);
    kwp_resp_byte1 = 0;
    kwp_resp_ready = 4;
  }
  else if (cVar2 == '\x04') {
    obd_calc_pid04_load();
    uVar6 = obd_pid04_load;
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\x05') {
    uVar6 = diag_pid_temp_conv(0);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\x06') {
    uVar6 = lam_factor._1_1_;
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\a') {
    uVar6 = lam_adapt_mul;
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\v') {
    uVar6 = diag_pid_load_conv(0);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\f') {
    diag_pid0c_rpm_conv(0,&local_4);
    kwp_resp_byte0 = local_3;
    kwp_resp_byte1 = local_4;
    kwp_resp_ready = 4;
  }
  else if (cVar2 == '\r') {
    uVar6 = diag_pid_byte_select(1);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\x0e') {
    ign_obd_pid0e_convert(local_6);
    kwp_resp_byte0 = local_6[0];
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\x0f') {
    uVar6 = diag_pid_temp_conv(1);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\x11') {
    uVar6 = diag_pid_byte_select(0);
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\x13') {
    kwp_resp_byte0 = obd_m01_pid13_o2_present;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '\x14') {
    diag_pid_o2_conv(1,local_6);
    kwp_resp_byte0 = local_6[0];
    uVar6 = lam_factor._1_1_;
    kwp_resp_byte1 = uVar6;
    kwp_resp_ready = 4;
  }
  else if (cVar2 == '\x15') {
    diag_pid_o2_conv(0,local_6);
    kwp_resp_byte0 = local_6[0];
    kwp_resp_byte1 = 0;
    kwp_resp_ready = 4;
  }
  else if (cVar2 == '\x1c') {
    kwp_resp_byte0 = obd_m01_pid1c_obd_standard;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == ' ') {
    kwp_resp_byte0 = obd_m01_pid20_support;
    kwp_resp_byte1 = DAT_1080db;
    kwp_resp_byte2 = DAT_1080dc;
    kwp_resp_byte3 = DAT_1080dd;
    kwp_resp_ready = 6;
  }
  else if (cVar2 == '!') {
    uVar6 = obd_mil_distance._1_1_;
    kwp_resp_byte0 = uVar6;
    uVar6 = obd_mil_distance._0_1_;
    kwp_resp_byte1 = uVar6;
    kwp_resp_ready = 4;
  }
  else if (cVar2 == '0') {
    uVar6 = obd_warmups_since_clear;
    kwp_resp_byte0 = uVar6;
    kwp_resp_ready = 3;
  }
  else if (cVar2 == '1') {
    uVar6 = obd_dist_since_clear._1_1_;
    kwp_resp_byte0 = uVar6;
    uVar6 = obd_dist_since_clear._0_1_;
    kwp_resp_byte1 = uVar6;
    kwp_resp_ready = 4;
  }
  else {
    uVar7 = 2;
  }
  kwp_send_response(uVar7,0x41);
  return;
}



//////// obd_mode02_read_freeze_frame @ 123d8e  size 38
// callers: 

/* [high/b17] OBD-II Mode 02 (service 0x02) ReadFreezeFrameData handler; frame# must be 0, switch on
   PID (fc1e), resp SID 0x42 */

void obd_mode02_read_freeze_frame(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  undefined1 uStack_4;
  undefined1 uStack_3;
  
  uVar7 = 0;
  cVar2 = kwp_resp_byte0;
  if (cVar2 == '\0') {
    uVar6 = kwp_req_subfn;
    switch(uVar6) {
    case 0:
      kwp_resp_byte1 = obd_m02_pid00_support;
      kwp_resp_byte2 = DAT_1080e3;
      kwp_resp_byte3 = DAT_1080e4;
      kwp_resp_byte4 = DAT_1080e5;
      kwp_resp_ready = 7;
      break;
    default:
      uVar7 = 2;
      break;
    case 2:
      uVar6 = diag_ff_dtc._1_1_;
      kwp_resp_byte1 = uVar6;
      uVar6 = diag_ff_dtc._0_1_;
      kwp_resp_byte2 = uVar6;
      kwp_resp_ready = 5;
      break;
    case 3:
      sVar1 = diag_ff_owner;
      if (sVar1 == 0) {
        uVar7 = 2;
      }
      else {
        uVar4 = PSW;
        uVar3 = ff_capture_flags;
        uVar5 = PSW;
        PSW = uVar5 & 0xffbf | (uVar3 >> 0xf ^ 1) << 6;
        uVar5 = PSW;
        uVar3 = ff_capture_flags;
        kwp_resp_byte1 = (byte)((uVar5 & 0x40) >> 6) | (byte)((uVar3 >> 0xf) << 1);
        kwp_resp_byte2 = 0;
        kwp_resp_ready = 5;
      }
      break;
    case 4:
      sVar1 = diag_ff_owner;
      if (sVar1 == 0) {
        uVar7 = 2;
      }
      else {
        uVar6 = obd_ff_load;
        kwp_resp_byte1 = uVar6;
        kwp_resp_ready = 4;
      }
      break;
    case 5:
      sVar1 = diag_ff_owner;
      if (sVar1 == 0) {
        uVar7 = 2;
      }
      else {
        uVar6 = diag_pid_temp_conv(2);
        kwp_resp_byte1 = uVar6;
        kwp_resp_ready = 4;
      }
      break;
    case 6:
      sVar1 = diag_ff_owner;
      if (sVar1 == 0) {
        uVar7 = 2;
      }
      else {
        uVar6 = diag_ff_stft;
        kwp_resp_byte1 = uVar6;
        kwp_resp_ready = 4;
      }
      break;
    case 7:
      sVar1 = diag_ff_owner;
      if (sVar1 == 0) {
        uVar7 = 2;
      }
      else {
        uVar6 = diag_ff_ltft;
        kwp_resp_byte1 = uVar6;
        kwp_resp_ready = 4;
      }
      break;
    case 0xb:
      sVar1 = diag_ff_owner;
      if (sVar1 == 0) {
        uVar7 = 2;
      }
      else {
        uVar6 = diag_pid_load_conv(1);
        kwp_resp_byte1 = uVar6;
        kwp_resp_ready = 4;
      }
      break;
    case 0xc:
      sVar1 = diag_ff_owner;
      if (sVar1 == 0) {
        uVar7 = 2;
      }
      else {
        diag_pid0c_rpm_conv(1,&uStack_4);
        kwp_resp_byte1 = uStack_3;
        kwp_resp_byte2 = uStack_4;
        kwp_resp_ready = 5;
      }
      break;
    case 0xd:
      sVar1 = diag_ff_owner;
      if (sVar1 == 0) {
        uVar7 = 2;
      }
      else {
        uVar6 = diag_pid_byte_select(2);
        kwp_resp_byte1 = uVar6;
        kwp_resp_ready = 4;
      }
    }
  }
  else {
    uVar7 = 2;
  }
  kwp_send_response(uVar7,0x42);
  return;
}



//////// obd_m02_pid00_case @ 123db4  size 42
// callers: 

/* [high/e3_d] Mode 02 PID 00: support mask cal 0x00E2-0x00E5; replaces wrong port name
   obd_m01_pid00_case */

void switchD_123db2::obd_m02_pid00_case(void)

{
  kwp_resp_byte1 = obd_m02_pid00_support;
  kwp_resp_byte2 = DAT_1080e3;
  kwp_resp_byte3 = DAT_1080e4;
  kwp_resp_byte4 = DAT_1080e5;
  kwp_resp_ready = 7;
  kwp_send_response(0x42);
  return;
}



//////// obd_m02_sub02_case @ 123dde  size 26
// callers: 

/* [med/b17] Mode02 PID 0x02 case: DTC that caused the stored freeze frame (e710) */

void switchD_123db2::obd_m02_sub02_case(void)

{
  undefined1 uVar1;
  
  uVar1 = diag_ff_dtc._1_1_;
  kwp_resp_byte1 = uVar1;
  uVar1 = diag_ff_dtc._0_1_;
  kwp_resp_byte2 = uVar1;
  kwp_resp_ready = 5;
  kwp_send_response(0x42);
  return;
}



//////// diag_m02_pid03_fuelsys @ 123df8  size 50
// callers: 

/* [low/b18] Mode02 PID0x03 freeze-frame fuel-system status from FDD2.15 flag (2 bytes) */

void switchD_123db2::diag_m02_pid03_fuelsys(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined2 unaff_r9;
  
  sVar1 = diag_ff_owner;
  if (sVar1 == 0) {
    unaff_r9 = 2;
  }
  else {
    uVar3 = PSW;
    uVar2 = ff_capture_flags;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | (uVar2 >> 0xf ^ 1) << 6;
    uVar4 = PSW;
    uVar2 = ff_capture_flags;
    kwp_resp_byte1 = (byte)((uVar4 & 0x40) >> 6) | (byte)((uVar2 >> 0xf) << 1);
    kwp_resp_byte2 = 0;
    kwp_resp_ready = 5;
  }
  kwp_send_response(unaff_r9,0x42);
  return;
}



//////// diag_m02_pid04_load @ 123e2a  size 26
// callers: 

/* [med/b18] Mode02 PID0x04 freeze-frame calculated load = diag_ff_load (e68c) */

void switchD_123db2::diag_m02_pid04_load(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 unaff_r9;
  
  sVar1 = diag_ff_owner;
  if (sVar1 == 0) {
    unaff_r9 = 2;
  }
  else {
    uVar2 = obd_ff_load;
    kwp_resp_byte1 = uVar2;
    kwp_resp_ready = 4;
  }
  kwp_send_response(unaff_r9,0x42);
  return;
}



//////// diag_m02_pid05_coolant @ 123e44  size 28
// callers: 

/* [med/b18] Mode02 PID0x05 freeze-frame coolant temp via diag_pid_temp_conv(2) */

void switchD_123db2::diag_m02_pid05_coolant(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 unaff_r9;
  
  sVar1 = diag_ff_owner;
  if (sVar1 == 0) {
    unaff_r9 = 2;
  }
  else {
    uVar2 = diag_pid_temp_conv(2);
    kwp_resp_byte1 = uVar2;
    kwp_resp_ready = 4;
  }
  kwp_send_response(unaff_r9,0x42);
  return;
}



//////// diag_m02_pid06_stft @ 123e60  size 26
// callers: 

/* [med/b18] Mode02 PID0x06 freeze-frame short fuel trim = diag_ff_stft (e68d) */

void switchD_123db2::diag_m02_pid06_stft(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 unaff_r9;
  
  sVar1 = diag_ff_owner;
  if (sVar1 == 0) {
    unaff_r9 = 2;
  }
  else {
    uVar2 = diag_ff_stft;
    kwp_resp_byte1 = uVar2;
    kwp_resp_ready = 4;
  }
  kwp_send_response(unaff_r9,0x42);
  return;
}



//////// diag_m02_pid07_ltft @ 123e7a  size 26
// callers: 

/* [med/b18] Mode02 PID0x07 freeze-frame long fuel trim = diag_ff_ltft (e68e) */

void switchD_123db2::diag_m02_pid07_ltft(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 unaff_r9;
  
  sVar1 = diag_ff_owner;
  if (sVar1 == 0) {
    unaff_r9 = 2;
  }
  else {
    uVar2 = diag_ff_ltft;
    kwp_resp_byte1 = uVar2;
    kwp_resp_ready = 4;
  }
  kwp_send_response(unaff_r9,0x42);
  return;
}



//////// diag_m02_pid0b_map @ 123e94  size 28
// callers: 

/* [med/b18] Mode02 PID0x0B freeze-frame intake MAP via diag_pid_load_conv(1) */

void switchD_123db2::diag_m02_pid0b_map(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 unaff_r9;
  
  sVar1 = diag_ff_owner;
  if (sVar1 == 0) {
    unaff_r9 = 2;
  }
  else {
    uVar2 = diag_pid_load_conv(1);
    kwp_resp_byte1 = uVar2;
    kwp_resp_ready = 4;
  }
  kwp_send_response(unaff_r9,0x42);
  return;
}



//////// diag_m02_pid0c_rpm @ 123eb0  size 38
// callers: 

/* [med/b18] Mode02 PID0x0C freeze-frame RPM via diag_pid0c_rpm_conv(1), 2 bytes */

void switchD_123db2::diag_m02_pid0c_rpm(undefined2 unaff_00000000)

{
  short sVar1;
  undefined2 unaff_r9;
  
  sVar1 = diag_ff_owner;
  if (sVar1 == 0) {
    unaff_r9 = 2;
  }
  else {
    diag_pid0c_rpm_conv(1);
    kwp_resp_byte1 = unaff_00000000._1_1_;
    kwp_resp_byte2 = (undefined1)unaff_00000000;
    kwp_resp_ready = 5;
  }
  kwp_send_response(unaff_r9,0x42);
  return;
}



//////// diag_m02_pid0d_speed @ 123ed6  size 28
// callers: 

/* [med/b18] Mode02 PID0x0D freeze-frame vehicle speed via diag_pid_byte_select(2) */

void switchD_123db2::diag_m02_pid0d_speed(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 unaff_r9;
  
  sVar1 = diag_ff_owner;
  if (sVar1 == 0) {
    unaff_r9 = 2;
  }
  else {
    uVar2 = diag_pid_byte_select(2);
    kwp_resp_byte1 = uVar2;
    kwp_resp_ready = 4;
  }
  kwp_send_response(unaff_r9,0x42);
  return;
}



//////// diag_m02_pid_unsupported_a @ 123ef2  size 4
// callers: 

/* [med/b18] Mode02 unsupported-PID stub: negative response 0x12 (jump-table filler) */

void switchD_123db2::diag_m02_pid_unsupported_a(void)

{
  kwp_send_response(2,0x42);
  return;
}



//////// diag_m02_pid_unsupported_b @ 123ef6  size 18
// callers: 

/* [med/b18] Mode02 unsupported-PID stub: negative response 0x12 */

void diag_m02_pid_unsupported_b(void)

{
  kwp_send_response(2,0x42);
  return;
}



//////// diag_mode03_read_dtc @ 123f08  size 70
// callers: 12393a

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



//////// diag_mode04_clear_dtc @ 123f4e  size 48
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
    obd_mode04_mil_off();
    kwp_resp_ready = 1;
  }
  kwp_send_response(bVar1,0x44);
  return;
}



//////// diag_mode06_test_results @ 123f7e  size 474
// callers: 123940

/* [med/b18] OBD Mode0x06 on-board monitor test results (resp SID 0x46) */

void diag_mode06_test_results(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  char cVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  uVar6 = 0;
  cVar4 = kwp_req_subfn;
  if (cVar4 == '\0') {
    kwp_resp_byte0 = 0xff;
    kwp_resp_byte1 = 0;
    kwp_resp_byte2 = 0;
    kwp_resp_byte3 = 0;
    kwp_resp_byte4 = 1;
    kwp_resp_ready = 7;
  }
  else if (cVar4 == ' ') {
    kwp_resp_byte0 = 0xff;
    kwp_resp_byte1 = 0;
    kwp_resp_byte2 = 0;
    kwp_resp_byte3 = 0;
    kwp_resp_byte4 = 1;
    kwp_resp_ready = 7;
  }
  else if (cVar4 == '@') {
    kwp_resp_byte0 = 0xff;
    kwp_resp_byte1 = 0;
    kwp_resp_byte2 = 0;
    kwp_resp_byte3 = 0;
    kwp_resp_byte4 = 1;
    kwp_resp_ready = 7;
  }
  else if (cVar4 == '`') {
    kwp_resp_byte0 = 0xff;
    kwp_resp_byte1 = 0;
    kwp_resp_byte2 = 0;
    kwp_resp_byte3 = 0;
    kwp_resp_byte4 = 1;
    kwp_resp_ready = 7;
  }
  else if (cVar4 == -0x80) {
    kwp_resp_byte0 = 0xff;
    kwp_resp_byte1 = obd_m06_tid80_support;
    kwp_resp_byte2 = 0;
    kwp_resp_byte3 = 0;
    kwp_resp_byte4 = 0;
    kwp_resp_ready = 7;
  }
  else if (cVar4 == -0x7f) {
    kwp_resp_byte0 = 0;
    kwp_resp_byte1 = 0;
    uVar3 = diag_m06_o2_period;
    kwp_resp_byte2 = uVar3;
    kwp_resp_byte3 = 0;
    uVar3 = diag_m06_o2_period_limit;
    kwp_resp_byte4 = uVar3;
    kwp_resp_ready = 7;
  }
  else if (cVar4 == -0x7e) {
    kwp_resp_byte0 = 0;
    kwp_resp_byte1 = 0;
    uVar2 = diag_catmon_result_integ;
    kwp_resp_byte2 = (char)((ushort)uVar2 >> 8);
    kwp_resp_byte3 = 0;
    uVar3 = diag_catmon_result;
    kwp_resp_byte4 = uVar3;
    kwp_resp_ready = 7;
  }
  else if (cVar4 == -0x7d) {
    kwp_resp_byte0 = 0;
    uVar3 = diag_m06_misfire_count._1_1_;
    kwp_resp_byte1 = uVar3;
    uVar3 = diag_m06_misfire_count._0_1_;
    kwp_resp_byte2 = uVar3;
    kwp_resp_byte3 = 0xff;
    kwp_resp_byte4 = 0xff;
    kwp_resp_ready = 7;
  }
  else if (cVar4 == -0x7c) {
    sVar1 = diag_resp_cont_state;
    if (sVar1 == 0) {
      kwp_resp_byte0 = 0;
      uVar3 = diag_m06_fuelsys_value._1_1_;
      kwp_resp_byte1 = uVar3;
      uVar3 = diag_m06_fuelsys_value._0_1_;
      kwp_resp_byte2 = uVar3;
      uVar3 = diag_m06_fuelsys_max._1_1_;
      kwp_resp_byte3 = uVar3;
      uVar3 = diag_m06_fuelsys_max._0_1_;
      kwp_resp_byte4 = uVar3;
      uVar5 = boot_mode_bits;
      boot_mode_bits = uVar5 | 0x80;
      diag_resp_cont_state = 2;
    }
    else if (sVar1 == 2) {
      kwp_resp_byte0 = 0x80;
      uVar3 = diag_m06_fuelsys_value._1_1_;
      kwp_resp_byte1 = uVar3;
      uVar3 = diag_m06_fuelsys_value._0_1_;
      kwp_resp_byte2 = uVar3;
      uVar3 = diag_m06_fuelsys_min._1_1_;
      kwp_resp_byte3 = uVar3;
      uVar3 = diag_m06_fuelsys_min._0_1_;
      kwp_resp_byte4 = uVar3;
      uVar5 = boot_mode_bits;
      boot_mode_bits = uVar5 & 0xff7f;
      diag_resp_cont_state = 0;
    }
    else {
      uVar5 = boot_mode_bits;
      boot_mode_bits = uVar5 & 0xff7f;
      diag_resp_cont_state = 0;
    }
    kwp_resp_ready = 7;
  }
  else {
    uVar6 = 2;
  }
  kwp_send_response(uVar6,0x46);
  return;
}


