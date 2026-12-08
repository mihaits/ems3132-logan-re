
//////// can2_hw_enable @ 11c0d2  size 16
// callers: 11c470

/* [high/e3_c] [high/e3_c] configure CAN2, clear FD66.2, XP1IC=0x16 + IE */

void can2_hw_enable(void)

{
  ushort uVar1;
  
  can2_hw_config();
  uVar1 = flags_fd66;
  flags_fd66 = uVar1 & 0xfffb;
  XP1IC = 0x16;
  uVar1 = XP1IC;
  XP1IC = uVar1 | 0x40;
  return;
}



//////// can2_hw_config @ 11c0e2  size 288
// callers: 11c470 11c0d2

/* [high/e3_c] [high/e3_c] program CAN2 0xEE00: CSR 0x74B, BTR 0x4900, masks, objects 1..15 from
   descriptors 0x110902 */

void can2_hw_config(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  DAT_10ae00 = 0x74b;
  DAT_10ae02 = 0;
  DAT_10ae04 = 0x4900;
  DAT_10ae06 = 0xffff;
  DAT_10ae08 = 0xffff;
  DAT_10ae0a = 0xffff;
  DAT_10ae0c = 0xffff;
  DAT_10ae0e = 0xffff;
  uVar6 = 0xee10;
  for (uVar5 = 0; (byte)uVar5 < 0xf; uVar5 = (ushort)(byte)((byte)uVar5 + 1)) {
    uVar1 = can2_obj_cfg_mask;
    if ((1 << uVar5 & uVar1) == 0) {
      *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0x108000) = 0x5555;
      *(undefined2 *)((uint3)(uVar6 + 2 & 0x3fff) + 0x108000) = 0xffff;
      *(undefined2 *)((uint3)(uVar6 + 4 & 0x3fff) + 0x108000) = 0xffff;
      *(undefined1 *)((uint3)(uVar6 + 6 & 0x3fff) + 0x108000) = 0;
      thunk_can2_memcpy_b(uVar6 + 7,0x4970,8);
    }
    else {
      uVar1 = *(ushort *)((int3)&can2_obj_desc + (uint3)(uVar5 << 1));
      sVar2 = *(short *)((uint3)(uVar1 + 6 & 0x3fff) + 0x108000);
      uVar3 = sVar2 + 1;
      if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) >> 1 == 0) {
        uVar4 = 0x5599;
      }
      else {
        uVar4 = 0x55a5;
      }
      *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0x108000) = uVar4;
      *(undefined2 *)((uint3)(uVar6 + 2 & 0x3fff) + 0x108000) =
           *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000);
      *(ushort *)((uint3)(uVar6 + 4 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar1 + 2 & 0x3fff) + 0x108000) & 0xf8ff;
      *(char *)((uint3)(uVar6 + 6 & 0x3fff) + 0x108000) =
           (char)(((ushort)*(byte *)((uint3)(sVar2 + 3U & 0x3fff) + 0x108000) << 2 |
                   (ushort)(*(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) >> 1) << 1 |
                  (*(ushort *)((uint3)(uVar1 + 2 & 0x3fff) + 0x108000) & 0x100) >> 6) << 2);
      thunk_can2_memcpy_b(uVar6 + 7,0x4970,8);
      *(undefined2 *)((int3)&can2_txq_head + (uint3)(uVar5 << 1)) = 0;
    }
    uVar6 = uVar6 + 0x10;
  }
  DAT_10ae00 = DAT_10ae00 & 0xfffe;
  return;
}



//////// can2_hw_disable @ 11c202  size 18
// callers: 11c470

/* [high/e3_c] [high/e3_c] CAN2 INIT bit set (close) */

void can2_hw_disable(short param_1)

{
  DAT_10ae00 = DAT_10ae00 | 1;
  *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) = 0;
  return;
}



//////// can2_msgobj_transmit @ 11c214  size 48
// callers: 11c470

/* [high/e3_c] [high/e3_c] single-frame transmit on a CAN2 message object */

undefined2 can2_msgobj_transmit(short param_1)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)
           ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) + 4U & 0x3fff) + 0x108000)
  ;
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0xfaff;
  thunk_can2_memcpy_b(uVar1 + 7,param_1 + 5,8);
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0xe7ff;
  return 0xe700;
}



//////// can2_tx_queue_frames @ 11c244  size 142
// callers: 11c470

/* [high/e3_c] [high/e3_c] queue linked frame elements on a CAN2 object (start TX or append) */

ushort can2_tx_queue_frames(short param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = XP1IC;
  XP1IC = uVar3 & 0xffbf;
  uVar3 = *(ushort *)
           ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) + 8U & 0x3fff) + 0x108000)
  ;
  if (*(short *)((uint3)(uVar3 & 0x3fff) + 0x108000) == 0) {
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
         *(undefined2 *)((uint3)(param_1 + 6U & 0x3fff) + 0x108000);
    uVar3 = XP1IC;
    XP1IC = uVar3 | 0x40;
    uVar3 = *(ushort *)
             ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) + 4U & 0x3fff) +
             0x108000);
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x108000) = 0xfaff;
    sVar1 = *(short *)((uint3)(param_1 + 6U & 0x3fff) + 0x108000);
    thunk_can2_memcpy_b(uVar3 + 7,sVar1 + 3,8);
    if (*(char *)((uint3)(sVar1 + 2U & 0x3fff) + 0x108000) == '\x01') {
      *(undefined2 *)((uint3)(uVar3 + 2 & 0x3fff) + 0x108000) =
           *(undefined2 *)((uint3)(sVar1 + 0xcU & 0x3fff) + 0x108000);
      *(undefined2 *)((uint3)(uVar3 + 4 & 0x3fff) + 0x108000) =
           *(undefined2 *)((uint3)(sVar1 + 0xeU & 0x3fff) + 0x108000);
    }
    uVar2 = 0xe7ff;
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x108000) = 0xe7ff;
  }
  else {
    while ((*(short *)((uint3)(uVar3 & 0x3fff) + 0x108000) != 0 &&
           (*(short *)((uint3)(uVar3 & 0x3fff) + 0x108000) !=
            *(short *)((uint3)(param_1 + 6U & 0x3fff) + 0x108000)))) {
      uVar3 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000);
    }
    uVar2 = *(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0x108000);
    *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) = uVar2;
    uVar3 = XP1IC;
    XP1IC = uVar3 | 0x40;
  }
  return uVar2 & 0xff00;
}



//////// can2_busoff_query @ 11c2d2  size 30
// callers: 11c470

/* [high/e3_c] [high/e3_c] status 3 if CAN2 CSR.BOFF else 0 */

ushort can2_busoff_query(short param_1)

{
  ushort uVar1;
  
  uVar1 = DAT_10ae00 & 0x8000;
  if (uVar1 == 0) {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) = 0;
  }
  else {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) = 3;
  }
  return uVar1;
}



//////// can2_pop_highest_bit @ 11c2f0  size 36
// callers: 11c314 11c368

/* [high/e3_c] [high/e3_c] pop highest pending object bit, mask table 0x1108E2 */

undefined2 can2_pop_highest_bit(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0x108000);
  bVar4 = 0;
  if (sVar1 != 0) {
    bVar4 = (byte)LZCOUNT(sVar1);
  }
  uVar2 = XP1IC;
  XP1IC = uVar2 & 0xffbf;
  uVar2 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x108000) &
          *(ushort *)((uint3)bVar4 * 2 + 0x1108e2);
  *(ushort *)((uint3)(param_1 & 0x3fff) + 0x108000) = uVar2;
  uVar3 = XP1IC;
  XP1IC = uVar3 | 0x40;
  return CONCAT11((char)(uVar2 >> 8),bVar4);
}



//////// can2_tx_done_poll @ 11c314  size 84
// callers: 11c470

/* [high/e3_c] [high/e3_c] TX-done mask 0xC01E -> indication 0x10 */

ushort can2_tx_done_poll(short param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  
  DAT_00c024 = 0x10;
  bVar2 = can2_pop_highest_bit(param_1 + 4);
  DAT_00c026 = (&can2_obj_desc)[bVar2];
  DAT_00c028 = 3;
  can2_if_handler(0xc024);
  uVar3 = XP1IC;
  XP1IC = uVar3 & 0xffbf;
  uVar3 = *(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0x108000);
  if (uVar3 == 0) {
    uVar3 = param_1 + 2;
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) & 0xfe;
  }
  uVar1 = XP1IC;
  XP1IC = uVar1 | 0x40;
  return uVar3 & 0xff00;
}



//////// can2_rx_poll @ 11c368  size 170
// callers: 11c470

/* [high/e3_c] [high/e3_c] RX mask 0xC020 -> indication 0x0F with DLC+8 data; first-frame notice
   0x0E (FD66.2) */

ushort can2_rx_poll(short param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = flags_fd66;
  if ((uVar3 & 4) == 0) {
    uVar3 = flags_fd66;
    flags_fd66 = uVar3 | 4;
    DAT_00c032 = 0xe;
    can2_svc_dispatch(0xc032);
  }
  bVar2 = can2_pop_highest_bit(param_1 + 6);
  DAT_00c024 = 0xf;
  uVar3 = *(ushort *)((uint3)((&can2_obj_desc)[bVar2] + 4 & 0x3fff) + 0x108000);
  DAT_00c026 = (&can2_obj_desc)[bVar2];
  DAT_00c028 = *(byte *)((uint3)(uVar3 + 6 & 0x3fff) + 0x108000) >> 4;
  thunk_can2_memcpy_b(0xc029,uVar3 + 7,8);
  if (bVar2 == 0xe) {
    can2_obj15_arb = *(undefined2 *)((uint3)(uVar3 + 2 & 0x3fff) + 0x108000);
    can2_if_handler(0xc024);
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x108000) = 0x55df;
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x108000) = 0xfffd;
  }
  else {
    can2_if_handler(0xc024);
  }
  uVar3 = XP1IC;
  XP1IC = uVar3 & 0xffbf;
  uVar3 = *(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0x108000);
  if (uVar3 == 0) {
    uVar3 = param_1 + 2;
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) & 0xfd;
  }
  uVar1 = XP1IC;
  XP1IC = uVar1 | 0x40;
  return uVar3 & 0xff00;
}



//////// can2_status_change @ 11c412  size 94
// callers: 11c470

/* [high/e3_c] [high/e3_c] bus-off (flag 4) / bus-off left (flag 8) -> service 0x11 status 3/0 */

short can2_status_change(short param_1)

{
  ushort uVar1;
  char cVar2;
  byte extraout_RH4;
  
  DAT_00c032 = 0x11;
  uVar1 = XP1IC;
  XP1IC = uVar1 & 0xffbf;
  uVar1 = param_1 + 2;
  if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 4) == 0) {
    if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 8) == 0) {
      cVar2 = can2_drv_err_cnt;
      can2_drv_err_cnt = cVar2 + '\x01';
    }
    else {
      DAT_00c034 = 0;
      *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
           *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 0xf7;
    }
  }
  else {
    DAT_00c034 = 3;
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 0xfb;
  }
  uVar1 = XP1IC;
  XP1IC = uVar1 | 0x40;
  can2_svc_dispatch(0xc032);
  return (ushort)extraout_RH4 << 8;
}



//////// can2_drv_dispatch @ 11c470  size 422
// callers: 11bdbe 11bdb4 11be96

/* [high/e3_c] [high/e3_c] CAN2 driver state machine (0xC036 0/0x20/0x30); re-activates task FDAA.15
    */

undefined1 can2_drv_dispatch(ushort param_1)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 unaff_RL6;
  char cVar7;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
  cVar7 = cVar1;
  if (cVar1 == '\0') {
    uVar2 = param_1 + 2;
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 4) != 0) {
      cVar7 = '\f';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 2) != 0) {
      cVar7 = '\n';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 1) != 0) {
      cVar7 = '\v';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 8) != 0) {
      cVar7 = '\r';
    }
  }
  sVar3 = can2_drv_state;
  if (sVar3 == 0) {
    if (cVar7 == '\x1a') {
      can2_drv_state = 0x20;
      can2_hw_enable();
    }
    else {
      cVar7 = can2_drv_err_cnt;
      can2_drv_err_cnt = cVar7 + '\x01';
    }
  }
  else if (sVar3 == 0x20) {
    if (cVar7 == '\x1b') {
      can2_drv_state = 0;
      can2_hw_disable(param_1);
    }
    else if (cVar7 == '\x12') {
      unaff_RL6 = can2_msgobj_transmit(param_1);
    }
    else if (cVar7 == '\x13') {
      unaff_RL6 = can2_tx_queue_frames(param_1);
    }
    else if (cVar7 == '\x1c') {
      unaff_RL6 = can2_busoff_query(param_1);
    }
    else if (cVar7 == '\v') {
      unaff_RL6 = can2_tx_done_poll(param_1);
    }
    else if (cVar7 == '\n') {
      unaff_RL6 = can2_rx_poll(param_1);
    }
    else if (cVar7 == '\f') {
      can2_drv_state = 0x30;
      unaff_RL6 = can2_status_change(param_1);
    }
    else if (cVar7 == '\r') {
      uVar2 = XP1IC;
      XP1IC = uVar2 & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) & 0xf7;
      uVar2 = XP1IC;
      XP1IC = uVar2 | 0x40;
    }
    else {
      cVar7 = can2_drv_err_cnt;
      can2_drv_err_cnt = cVar7 + '\x01';
    }
  }
  else if (sVar3 == 0x30) {
    if (cVar7 == '\x1b') {
      can2_drv_state = 0;
      can2_hw_disable(param_1);
    }
    else if (cVar7 == '\x19') {
      can2_hw_config();
    }
    else if (cVar7 == '\x1c') {
      unaff_RL6 = can2_busoff_query(param_1);
    }
    else if (cVar7 == '\r') {
      can2_drv_state = 0x20;
      unaff_RL6 = can2_status_change(param_1);
    }
    else if (cVar7 == '\f') {
      uVar2 = XP1IC;
      XP1IC = uVar2 & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) & 0xfb;
      uVar2 = XP1IC;
      XP1IC = uVar2 | 0x40;
    }
    else {
      cVar7 = can2_drv_err_cnt;
      can2_drv_err_cnt = cVar7 + '\x01';
    }
  }
  else {
    cVar7 = can2_drv_err_cnt;
    can2_drv_err_cnt = cVar7 + '\x01';
  }
  if ((cVar1 == '\0') && (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) != '\0')) {
    uVar5 = os_task_overrun_hi;
    uVar2 = os_task_pending_hi;
    uVar6 = os_task_overrun_hi;
    os_task_overrun_hi = uVar6 & 0x7fff | (uVar5 | uVar2) & 0x8000;
    uVar4 = os_task_pending_hi;
    uVar5 = os_task_enable_hi;
    uVar2 = os_task_pending_hi;
    os_task_pending_hi = uVar2 & 0x7fff | uVar5 & 0x8000;
  }
  return unaff_RL6;
}



//////// can2_desc_init @ 11c616  size 78
// callers: 11bda6

/* [high/e3_c] [high/e3_c] clear TX queue heads 0xC03A, build object->descriptor table 0xC058 and
   mask 0xC038 from 0x110902 */

void can2_desc_init(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  uVar2 = 0;
  do {
    *(undefined2 *)((int3)&can2_txq_head + (uint3)(uVar2 << 1)) = 0;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0xf);
  sVar3 = 0x4902;
  uVar4 = 0;
  uVar2 = 0;
  do {
    uVar1 = (*(short *)((uint3)(sVar3 + 4U & 0x3fff) + 0x108000) + 0x11f0U & 0xf0) >> 4;
    *(short *)((int3)&can2_obj_desc + (uint3)(uVar1 << 1)) = sVar3;
    sVar3 = sVar3 + 10;
    uVar4 = uVar4 | 1 << uVar1;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 5);
  can2_obj_cfg_mask = uVar4;
  can2_drv_state = 0;
  return;
}



//////// can2_if_reset @ 11c664  size 26
// callers: 11bda6 11be96

/* [high/e3_c] [high/e3_c] clear object status 0xC003..7 and interface state 0xC088 */

void can2_if_reset(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    (&can2_obj_status)[uVar2] = 0;
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 5);
  can2_if_state = 0;
  return;
}



//////// thunk_can2_memcpy_b @ 11c67e  size 2
// callers: 11c244 11c0e2 11c214 11c368 11be96

/* [high/e3_c] [high/e3_c] thunk to 0x11C684 */

void thunk_can2_memcpy_b(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    uVar2 = param_2 & 0x3fff;
    param_2 = param_2 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000) = *(undefined1 *)((uint3)uVar2 + 0x108000)
    ;
    param_1 = param_1 + 1;
  }
  return;
}



//////// can2_memcpy_b @ 11c684  size 10
// callers: 

/* [high/e3_c] [high/e3_c] byte copy (dest r12, src r13, n r14); duplicate of lib_memcpy_b */

void can2_memcpy_b(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    uVar2 = param_2 & 0x3fff;
    param_2 = param_2 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000) = *(undefined1 *)((uint3)uVar2 + 0x108000)
    ;
    param_1 = param_1 + 1;
  }
  return;
}



//////// ccp_session_reset @ 11c68a  size 32
// callers: 11bda6

/* [high/e3_c] [high/e3_c] clear CCP states 0xC20E/0xC210/0xC212, FD66.5, error counters; reset TX
   pools */

void ccp_session_reset(void)

{
  ushort uVar1;
  
  ccp_mirror_state = 0;
  ccp_session_state = 0;
  ccp_net_state = 0;
  uVar1 = flags_fd66;
  flags_fd66 = uVar1 & 0xffdf;
  ccp_session_err_cnt = 0;
  ccp_mirror_err_cnt = 0;
  ccp_net_err_cnt = 0;
  ccp_txpool_reset_wrap();
  return;
}



//////// ccp_net_cmd @ 11c6aa  size 50
// callers: 11858e

/* [high/e3_c] [high/e3_c] network command 0=start (0x2C) 1=stop (0x2D); init_main calls (0) if
   FD56.2 */

void ccp_net_cmd(short param_1)

{
  if (param_1 == 0) {
    DAT_00c22c = 0x2c;
    ccp_net_sm(0xc22c,0);
  }
  else if (param_1 == 1) {
    DAT_00c22c = 0x2d;
    ccp_net_sm(0xc22c,1);
  }
  return;
}



//////// ccp_net_sm @ 11c6dc  size 230
// callers: 11c6aa 11bdbe

/* WARNING: Removing unreachable block (ram,0x11c72c) */
/* [high/e3_c] [high/e3_c] CCP network state machine 0xC212 (stopped/running/bus-off) */

ushort ccp_net_sm(ushort param_1)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = ccp_net_state;
  if (uVar3 == 0) {
    bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000);
    uVar3 = (ushort)bVar1;
    if (bVar1 == 0x2c) {
      DAT_00c20a = 0x1d;
      can2_svc_dispatch(0xc20a);
      ccp_net_notify(0x6f);
      can2_busoff_cnt = 0;
      DAT_00c00e = 0;
      DAT_00c00f = 0;
      ccp_net_clr_c00c();
      uVar3 = flags_fd66;
      flags_fd66 = uVar3 & 0xffbf;
      uVar3 = 0x20;
      ccp_net_state = 0x20;
    }
    else {
      cVar2 = ccp_net_err_cnt;
      ccp_net_err_cnt = cVar2 + '\x01';
    }
  }
  else if (uVar3 == 0x20) {
    bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000);
    uVar3 = (ushort)bVar1;
    if (bVar1 == 0x16) {
      bVar1 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      uVar3 = (ushort)bVar1;
      if (bVar1 == 3) {
        uVar3 = ccp_net_busoff();
      }
      else if (bVar1 != 0x50) {
        cVar2 = ccp_net_err_cnt;
        ccp_net_err_cnt = cVar2 + '\x01';
      }
    }
    else if (bVar1 == 0x2d) {
      uVar3 = ccp_net_stop();
    }
    else {
      cVar2 = ccp_net_err_cnt;
      ccp_net_err_cnt = cVar2 + '\x01';
    }
  }
  else if (uVar3 == 0x30) {
    bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000);
    uVar3 = (ushort)bVar1;
    if (bVar1 == 0x16) {
      bVar1 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      uVar3 = (ushort)bVar1;
      if (bVar1 == 0) {
        ccp_net_notify(0x6f);
        uVar3 = 0x20;
        ccp_net_state = 0x20;
      }
      else {
        cVar2 = ccp_net_err_cnt;
        ccp_net_err_cnt = cVar2 + '\x01';
      }
    }
    else if (bVar1 == 0x2d) {
      uVar3 = flags_fd66;
      flags_fd66 = uVar3 & 0xffbf;
      uVar3 = ccp_net_stop();
    }
    else {
      cVar2 = ccp_net_err_cnt;
      ccp_net_err_cnt = cVar2 + '\x01';
    }
  }
  else {
    cVar2 = ccp_net_err_cnt;
    ccp_net_err_cnt = cVar2 + '\x01';
  }
  return uVar3;
}



//////// ccp_net_mirror @ 11c7c2  size 104
// callers: 11c962 11ca1e

/* [med/e3_c] [med/e3_c] second listener of network notifications, state 0xC20E, error count only */

void ccp_net_mirror(ushort param_1)

{
  char cVar1;
  short sVar2;
  
  sVar2 = ccp_mirror_state;
  if (sVar2 == 0) {
    if ((*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) == '\"') &&
       (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'o')) {
      ccp_mirror_state = 0x20;
      return;
    }
    cVar1 = ccp_mirror_err_cnt;
    ccp_mirror_err_cnt = cVar1 + '\x01';
    return;
  }
  if (sVar2 == 0x20) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) != '\"') {
      cVar1 = ccp_mirror_err_cnt;
      ccp_mirror_err_cnt = cVar1 + '\x01';
      return;
    }
    cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
    if (cVar1 == 'n') {
      ccp_mirror_state = 0;
      return;
    }
    if ((cVar1 != 'p') && (cVar1 != 'o')) {
      cVar1 = ccp_mirror_err_cnt;
      ccp_mirror_err_cnt = cVar1 + '\x01';
      return;
    }
  }
  else {
    cVar1 = ccp_mirror_err_cnt;
    ccp_mirror_err_cnt = cVar1 + '\x01';
  }
  return;
}



//////// ccp_session_sm @ 11c82a  size 312
// callers: 11c962 11cab0 11be96

/* [high/e3_c] [high/e3_c] CCP session layer 0xC210 (off/on/suspended), FD66.5, object callbacks via
   os_far_call, CRM send */

void ccp_session_sm(ushort param_1)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = ccp_session_state;
  if (sVar2 == 0) {
    if ((*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) == '\"') &&
       (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'o')) {
      uVar3 = flags_fd66;
      flags_fd66 = uVar3 | 0x20;
      ccp_session_state = 0x20;
    }
    else {
      cVar1 = ccp_session_err_cnt;
      ccp_session_err_cnt = cVar1 + '\x01';
    }
  }
  else if (sVar2 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
    if (cVar1 == '\"') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'n') {
        uVar3 = flags_fd66;
        flags_fd66 = uVar3 & 0xffdf;
        ccp_session_state = 0;
      }
      else if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'p') {
        uVar3 = flags_fd66;
        flags_fd66 = uVar3 & 0xffdf;
        ccp_session_state = 0x30;
      }
      else {
        cVar1 = ccp_session_err_cnt;
        ccp_session_err_cnt = cVar1 + '\x01';
      }
    }
    else if (cVar1 == '\x15') {
      os_far_call();
    }
    else if (cVar1 == '\x14') {
      os_far_call();
    }
    else if (cVar1 == '0') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == -0x74) {
        ccp_build_crm_frame();
        can2_if_handler(0xc1fe);
      }
      else {
        cVar1 = ccp_session_err_cnt;
        ccp_session_err_cnt = cVar1 + '\x01';
      }
    }
    else {
      cVar1 = ccp_session_err_cnt;
      ccp_session_err_cnt = cVar1 + '\x01';
    }
  }
  else if (sVar2 == 0x30) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) == '\"') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'n') {
        ccp_session_state = 0;
      }
      else if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'o') {
        uVar3 = flags_fd66;
        flags_fd66 = uVar3 | 0x20;
        ccp_txpool_reset();
        ccp_session_state = 0x20;
      }
      else {
        cVar1 = ccp_session_err_cnt;
        ccp_session_err_cnt = cVar1 + '\x01';
      }
    }
    else {
      cVar1 = ccp_session_err_cnt;
      ccp_session_err_cnt = cVar1 + '\x01';
    }
  }
  else {
    cVar1 = ccp_session_err_cnt;
    ccp_session_err_cnt = cVar1 + '\x01';
  }
  return;
}



//////// ccp_net_notify @ 11c962  size 48
// callers: 11c9d6 11c6dc 11c9aa

/* [high/e3_c] [high/e3_c] send notification 0x22 'o'/'n'/'p' to session SM and mirror */

void ccp_net_notify(undefined1 param_1)

{
  DAT_00c228 = 0x22;
  DAT_00c22a = param_1;
  ccp_session_sm(0xc228);
  DAT_00c21c = 0x22;
  DAT_00c21e = param_1;
  ccp_net_mirror(0xc21c);
  return;
}



//////// ccp_net_clr_c00c @ 11c992  size 24
// callers: 11c6dc 11c9aa

/* [low/e3_c] [low/e3_c] fill 0xC00C/0xC00D with 0xFF (no reader found) */

void ccp_net_clr_c00c(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    (&DAT_00c00c)[uVar2] = 0xff;
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 2);
  return;
}



//////// ccp_net_busoff @ 11c9aa  size 44
// callers: 11c6dc

/* [high/e3_c] [high/e3_c] bus-off: reconfigure CAN2, notify 'p', FD66.6 set, state 0x30 */

void ccp_net_busoff(void)

{
  ushort uVar1;
  
  DAT_00c20a = 0x1f;
  can2_svc_dispatch(0xc20a);
  ccp_net_notify(0x70);
  ccp_net_clr_c00c();
  uVar1 = flags_fd66;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = flags_fd66;
    flags_fd66 = uVar1 | 0x40;
  }
  ccp_net_state = 0x30;
  return;
}



//////// ccp_net_stop @ 11c9d6  size 44
// callers: 11c6dc

/* [high/e3_c] [high/e3_c] stop: close CAN2, notify 'n', count bus-off in 0xC010 */

void ccp_net_stop(void)

{
  ushort uVar1;
  
  DAT_00c20a = 0x1e;
  can2_svc_dispatch(0xc20a);
  ccp_net_notify(0x6e);
  uVar1 = flags_fd66;
  if ((uVar1 & 0x40) != 0) {
    ccp_busoff_count_inc(0xc010);
    uVar1 = flags_fd66;
    flags_fd66 = uVar1 & 0xffbf;
  }
  ccp_net_state = 0;
  return;
}



//////// ccp_busoff_count_inc @ 11ca02  size 28
// callers: 11c9d6 11ca1e

/* [high/e3_c] [high/e3_c] saturating byte increment, step/limit program 0x110979/0x11097A */

void ccp_busoff_count_inc(ushort param_1)

{
  if ((short)(ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) <=
      (short)((ushort)DAT_11097a - (ushort)DAT_110979)) {
    *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) =
         *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + DAT_110979;
  }
  return;
}



//////// ccp_net_abort @ 11ca1e  size 28
// callers: 

/* [high/e3_c] [high/e3_c] dead code (no callers): count bus-off, clear FD66.6, notify mirror 0x23
    */

void ccp_net_abort(void)

{
  ushort uVar1;
  
  ccp_busoff_count_inc(0xc010);
  uVar1 = flags_fd66;
  flags_fd66 = uVar1 & 0xffbf;
  DAT_00c21c = 0x23;
  ccp_net_mirror(0xc21c);
  return;
}



//////// ccp_txpool_reset_wrap @ 11ca3a  size 6
// callers: 11c68a

/* [high/e3_c] [high/e3_c] calls ccp_txpool_reset. Replaces wrong ported name hw_init_cc7_capture */

void ccp_txpool_reset_wrap(void)

{
  ccp_txpool_reset();
  return;
}



//////// ccp_cro_rx_callback @ 11ca40  size 100
// callers: 

/* [high/e3_c] [high/e3_c] CAN2 object-1 callback (ptr @0x110938): fetch CRO into 0xC09E..0xC0A6,
   FD66.3, call ccp_task 0x120ED2; not a Ghidra function */

void ccp_cro_rx_callback(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  DAT_00c1fe = 0x28;
  DAT_00c200 = 0;
  can2_if_handler(0xc1fe);
  uVar1 = UNK_00c201;
  ccp_cro_len = uVar1;
  uVar1 = DAT_00c202._0_1_;
  ccp_cro_cmd = uVar1;
  uVar1 = DAT_00c202._1_1_;
  DAT_00c09f = uVar1;
  uVar1 = UNK_00c204;
  DAT_00c0a0 = uVar1;
  uVar1 = UNK_00c205;
  DAT_00c0a1 = uVar1;
  uVar1 = UNK_00c206;
  DAT_00c0a2 = uVar1;
  uVar1 = UNK_00c207;
  DAT_00c0a3 = uVar1;
  uVar1 = UNK_00c208;
  DAT_00c0a4 = uVar1;
  uVar1 = UNK_00c209;
  DAT_00c0a5 = uVar1;
  uVar2 = flags_fd66;
  flags_fd66 = uVar2 | 8;
  ccp_task();
  return;
}



//////// ccp_dto_tx_callback @ 11caa4  size 12
// callers: 

/* [high/e3_c] [high/e3_c] CAN2 TX-object callback: FD66.4, activate task FDAA.14; not a Ghidra
   function */

void ccp_dto_tx_callback(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = flags_fd66;
  flags_fd66 = uVar1 | 0x10;
  uVar3 = os_task_overrun_hi;
  uVar1 = os_task_pending_hi;
  uVar4 = os_task_overrun_hi;
  os_task_overrun_hi = uVar4 & 0xbfff | uVar3 & 0x4000 | uVar1 & 0x4000;
  uVar2 = os_task_pending_hi;
  uVar3 = os_task_enable_hi;
  uVar1 = os_task_pending_hi;
  os_task_pending_hi = uVar1 & 0xbfff | uVar3 & 0x4000;
  return;
}



//////// ccp_send_crm @ 11cab0  size 26
// callers: 120d5a 120000

/* [high/e3_c] [high/e3_c] send prepared CCP reply (primitive 0x30/0x8C) */

void ccp_send_crm(void)

{
  DAT_00c224 = 0x30;
  DAT_00c226 = 0x8c;
  ccp_session_sm(0xc224);
  return;
}



//////// ccp_daq_send_odts @ 11caca  size 402
// callers: 120ee8 120fbe

/* [high/e3_c] [high/e3_c] transmit one CCP DAQ list (ODT = PID + 7 sampled bytes), DAQ descriptors
   0x11097C, overload event FE 01 .. 'DEAD' */

ushort ccp_daq_send_odts(short param_1,short param_2,ushort param_3)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  ushort local_10;
  short local_6;
  ushort local_2;
  
  uVar1 = flags_fd66;
  local_2 = param_3;
  if ((uVar1 & 0x20) != 0) {
    uVar1 = param_2 * 6;
    local_10 = *(ushort *)((uint3)uVar1 + 0x11097c);
    for (cVar2 = *(char *)((uint3)uVar1 + 0x11097e); uVar3 = 0, cVar2 != '\0'; cVar2 = cVar2 + -1) {
      if (*(char *)((uint3)(local_10 + 0xb & 0x3fff) + 0x108000) == '\x03') {
        uVar3 = local_10;
        break;
      }
      local_10 = local_10 + 0xc;
    }
    local_6 = param_1;
    if (cVar2 == '\0') {
      cVar2 = '\0';
    }
    else {
      DAT_00c1fe = 0x26;
      DAT_00c200 = *(undefined1 *)((uint3)uVar1 + 0x11097f);
      DAT_00c202 = local_10;
      while ((cVar2 != '\0' && (local_2 != 0))) {
        if (*(char *)((uint3)(uVar3 + 0xb & 0x3fff) + 0x108000) == '\x03') {
          *(undefined1 *)((uint3)(uVar3 + 2 & 0x3fff) + 0x108000) = 0;
          *(undefined1 *)((uint3)(uVar3 + 0xb & 0x3fff) + 0x108000) = 5;
          *(undefined1 *)((uint3)(uVar3 + 3 & 0x3fff) + 0x108000) =
               *(undefined1 *)((uint3)(local_6 + 1U & 0x3fff) + 0x108000);
          *(undefined1 *)((uint3)(uVar3 + 4 & 0x3fff) + 0x108000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 2U & 0x3fff) + 0x108000) & 0x3fff) + 0x108000
                );
          *(undefined1 *)((uint3)(uVar3 + 5 & 0x3fff) + 0x108000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 4U & 0x3fff) + 0x108000) & 0x3fff) + 0x108000
                );
          *(undefined1 *)((uint3)(uVar3 + 6 & 0x3fff) + 0x108000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 6U & 0x3fff) + 0x108000) & 0x3fff) + 0x108000
                );
          *(undefined1 *)((uint3)(uVar3 + 7 & 0x3fff) + 0x108000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 8U & 0x3fff) + 0x108000) & 0x3fff) + 0x108000
                );
          *(undefined1 *)((uint3)(uVar3 + 8 & 0x3fff) + 0x108000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 10U & 0x3fff) + 0x108000) & 0x3fff) +
                0x108000);
          *(undefined1 *)((uint3)(uVar3 + 9 & 0x3fff) + 0x108000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 0xcU & 0x3fff) + 0x108000) & 0x3fff) +
                0x108000);
          *(undefined1 *)((uint3)(uVar3 + 10 & 0x3fff) + 0x108000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(local_6 + 0xeU & 0x3fff) + 0x108000) & 0x3fff) +
                0x108000);
          *(ushort *)((uint3)(local_10 & 0x3fff) + 0x108000) = uVar3;
          local_6 = local_6 + 0x10;
          local_2 = local_2 - 1;
          local_10 = uVar3;
        }
        uVar3 = uVar3 + 0xc;
        cVar2 = cVar2 + -1;
      }
      *(undefined2 *)((uint3)(local_10 & 0x3fff) + 0x108000) = 0;
      cVar2 = *(char *)((uint3)uVar1 + 0x110980);
      if ((local_2 != 0) && (cVar2 != '\0')) {
        *(byte *)((uint3)(local_10 + 2 & 0x3fff) + 0x108000) =
             *(byte *)((uint3)(local_10 + 2 & 0x3fff) + 0x108000) | 0x80;
      }
      can2_if_handler(0xc1fe,param_2);
    }
    if ((local_2 != 0) && (cVar2 == '\0')) {
      ccp_event_elem = 0;
      DAT_00c0c4 = 1;
      DAT_00c0c5 = 0xfe;
      DAT_00c0c6 = 1;
      DAT_00c0c7 = 0;
      DAT_00c0c8 = *(undefined1 *)((uint3)(local_6 + 1U & 0x3fff) + 0x108000);
      DAT_00c0c9 = 0x44;
      DAT_00c0ca = 0x45;
      DAT_00c0cb = 0x41;
      DAT_00c0cc = 0x44;
      DAT_00c0cd = 5;
      DAT_00c1fe = 0x26;
      DAT_00c200 = 1;
      DAT_00c202 = 0xc0c2;
      can2_if_handler(0xc1fe,param_2);
    }
  }
  return local_2 & 0xff;
}



//////// ccp_txpool_reset @ 11cc5c  size 68
// callers: 11c82a 11ca3a

/* [high/e3_c] [high/e3_c] mark TX element pools 0xC0D2/0xC192/0xC1F2 free (if FD56.2) */

void ccp_txpool_reset(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  
  uVar1 = ssc_state_flags;
  if ((uVar1 & 4) != 0) {
    sVar3 = -0x3f2e;
    sVar2 = 0x10;
    do {
      *(undefined1 *)((uint3)(sVar3 + 0xbU & 0x3fff) + 0x108000) = 3;
      sVar3 = sVar3 + 0xc;
      sVar2 = sVar2 + -1;
    } while (sVar2 != 0);
    sVar3 = -0x3e6e;
    sVar2 = 8;
    do {
      *(undefined1 *)((uint3)(sVar3 + 0xbU & 0x3fff) + 0x108000) = 3;
      sVar3 = sVar3 + 0xc;
      sVar2 = sVar2 + -1;
    } while (sVar2 != 0);
    sVar3 = -0x3e0e;
    sVar2 = 1;
    do {
      *(undefined1 *)((uint3)(sVar3 + 0xbU & 0x3fff) + 0x108000) = 3;
      sVar3 = sVar3 + 0xc;
      sVar2 = sVar2 + -1;
    } while (sVar2 != 0);
  }
  return;
}



//////// ccp_build_crm_frame @ 11cca0  size 106
// callers: 11c82a

/* [high/e3_c] [high/e3_c] build CRM TX element 0xC0B2 from 0xC0A8..0xC0AF */

void ccp_build_crm_frame(void)

{
  undefined1 uVar1;
  
  DAT_00c1fe = 0x26;
  DAT_00c200 = 1;
  DAT_00c202 = 0xc0b2;
  ccp_crm_elem = 0;
  DAT_00c0b4 = 1;
  uVar1 = ccp_crm_buf;
  DAT_00c0b5 = uVar1;
  uVar1 = DAT_00c0a9;
  DAT_00c0b6 = uVar1;
  uVar1 = DAT_00c0aa;
  DAT_00c0b7 = uVar1;
  uVar1 = DAT_00c0ab;
  DAT_00c0b8 = uVar1;
  uVar1 = DAT_00c0ac;
  DAT_00c0b9 = uVar1;
  uVar1 = DAT_00c0ad;
  DAT_00c0ba = uVar1;
  uVar1 = DAT_00c0ae;
  DAT_00c0bb = uVar1;
  uVar1 = DAT_00c0af;
  DAT_00c0bc = uVar1;
  DAT_00c0bd = 5;
  return;
}



//////// calram_clear_ccp_area @ 11cd0a  size 38
// callers: 11858e

/* [high/e3_c] [high/e3_c] zero RAM 0x10F800..0x10FFEE (CCP work area); init_main, FD56.2 only */

undefined4 calram_clear_ccp_area(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = 0x10;
  uVar3 = 0xf800;
  do {
    *(undefined2 *)((uint3)uVar3 + 0x100000) = 0;
    uVar1 = uVar3 + 2;
    uVar4 = uVar4 + (0xfffd < uVar3);
    sVar2 = uVar3 + 0x13;
    uVar3 = uVar1;
  } while (uVar4 < 0x10 || uVar4 == 0x10 && uVar1 < 0xffef);
  return CONCAT22((uVar4 - 0x10) - (ushort)(uVar1 < 0xffef),sVar2);
}



//////// calram_copy_flash_to_ram @ 11cd30  size 74
// callers: 11858e 11cdcc

/* [high/e3_c] [high/e3_c] copy cal flash 0x108000..0x10F7FF to CS2 RAM (ADDRSEL2 0x883 -> 0x1083
   overlay) */

undefined4 calram_copy_flash_to_ram(void)

{
  bool bVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar2 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xf7ff;
  __atomic(2);
  ADDRSEL2 = 0x883;
  uVar3 = 0x8000;
  uVar4 = 0x10;
  uVar5 = 0x8000;
  while( true ) {
    if (0xf < uVar4 && (uVar4 != 0x10 || uVar3 >= 0xf7ff)) break;
    *(undefined2 *)((uint3)uVar5 + 0x80000) = *(undefined2 *)((uint3)uVar3 + 0x100000);
    uVar5 = uVar5 + 2;
    bVar1 = 0xfffd < uVar3;
    uVar3 = uVar3 + 2;
    uVar4 = uVar4 + bVar1;
  }
  __atomic(2);
  ADDRSEL2 = 0x1083;
  PSW = uVar2;
  uVar2 = PSW;
  uVar2 = PSW;
  uVar2 = PSW;
  return CONCAT22((uVar4 - 0x10) - (ushort)(uVar3 < 0xf7ff),uVar3 + 0x801);
}



//////// calram_copy_tail @ 11cd7a  size 72
// callers: 11858e

/* [high/e3_c] [high/e3_c] copy flash 0x10FFF0..0x10FFFF to CS2 RAM */

undefined4 calram_copy_tail(void)

{
  bool bVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar2 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xf7ff;
  __atomic(2);
  ADDRSEL2 = 0x883;
  uVar3 = 0xfff0;
  uVar5 = 0xfff0;
  for (uVar4 = 0x10; uVar4 < 0x11; uVar4 = uVar4 + bVar1) {
    *(undefined2 *)((uint3)uVar5 + 0x80000) = *(undefined2 *)((uint3)uVar3 + 0x100000);
    uVar5 = uVar5 + 2;
    bVar1 = 0xfffd < uVar3;
    uVar3 = uVar3 + 2;
  }
  __atomic(2);
  ADDRSEL2 = 0x1083;
  PSW = uVar2;
  uVar2 = PSW;
  uVar2 = PSW;
  uVar2 = PSW;
  return CONCAT22(uVar4 - 0x11,uVar3);
}



//////// ccp_resume_restore_if_req @ 11cdc2  size 10
// callers: 11ef6c 11cdcc

/* [high/e3_c] [high/e3_c] if FD66.9 call ccp_resume_restore */

void ccp_resume_restore_if_req(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd66;
  if ((uVar1 & 0x200) != 0) {
    ccp_resume_restore();
  }
  return;
}



//////// calram_store_at_powerdown @ 11cdcc  size 244
// callers: 1287de

/* [high/e3_c] [high/e3_c] power-down CCP STORE/RESUME: ID check, erase cal sector, program RAM page
   and/or RESUME block */

void calram_store_at_powerdown(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar5 = flags_fd66;
  if ((uVar5 & 0x80) != 0) {
    uVar4 = 0xff00;
    uVar5 = 0;
    do {
      sVar3 = (short)uVar4 >> 0xf;
      uVar4 = uVar4 << 1 | -sVar3;
      if ((-sVar3 != 0) &&
         (((*(char *)((uint3)(uVar5 + 0x1e & 0x3fff) + 0x108000) !=
            *(char *)((uint3)uVar5 + 0x11004c) ||
           (*(char *)((uint3)(uVar5 + 0x2e & 0x3fff) + 0x108000) !=
            *(char *)((uint3)uVar5 + 0x110058))) ||
          (*(char *)((uint3)(uVar5 + 0x3e & 0x3fff) + 0x108000) !=
           *(char *)((uint3)uVar5 + 0x110064))))) {
        uVar5 = flags_fd66;
        flags_fd66 = uVar5 & 0xff7f;
        break;
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 < 0xc);
  }
  uVar5 = flags_fd66;
  if (((uVar5 & 0x80) != 0) || (uVar5 = flags_fd66, (uVar5 & 0x100) != 0)) {
    __atomic(4);
    uVar2 = PSW;
    uVar1 = PSW;
    uVar1 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xf7ff;
    uVar5 = flags_fd66;
    if (((uVar5 & 0x100) == 0) || (uVar5 = flags_fd66, (uVar5 & 0x80) != 0)) {
      uVar5 = flags_fd66;
      if (((uVar5 & 0x80) != 0) && (uVar5 = flags_fd66, (uVar5 & 0x100) == 0)) {
        ccp_resume_restore_if_req();
        uVar1 = flags_fd66;
        uVar5 = flags_fd66;
        uVar4 = flags_fd66;
        flags_fd66 = uVar4 & 0xfeff | ((uVar5 & 0x200) >> 9) << 8;
      }
    }
    else {
      calram_copy_flash_to_ram(uVar2);
      uVar5 = flags_fd66;
      flags_fd66 = uVar5 | 0x80;
    }
    flash_unlock_key = 0x65;
    flash_unlock_key_1 = 0xac;
    flash_write_key_hi = 0xf0;
    flash_write_key_lo = 0x5a;
    __atomic(2);
    ADDRSEL2 = 0x883;
    flash_op_addr = 0x8000;
    DAT_00fc8e = 0x10;
    DAT_00c000 = 0x20;
    os_far_call();
    uVar5 = boot_mode_bits;
    if ((uVar5 & 2) != 0) {
      uVar5 = flags_fd66;
      if ((uVar5 & 0x80) != 0) {
        calram_program_flash();
        uVar5 = flags_fd66;
        flags_fd66 = uVar5 & 0xff7f;
      }
      uVar5 = flags_fd66;
      if ((uVar5 & 0x100) != 0) {
        ccp_resume_save();
        uVar5 = flags_fd66;
        flags_fd66 = uVar5 & 0xfeff;
      }
    }
    __atomic(2);
    PSW = uVar2;
    uVar2 = PSW;
    uVar2 = PSW;
    uVar2 = PSW;
  }
  return;
}



//////// calram_select_ram_page @ 11cec0  size 14
// callers: 11eee2 11cece 11d0d4

/* [high/e3_c] [high/e3_c] ADDRSEL2=0x1083, DPP2=0x43 (RAM overlays cal space) */

void calram_select_ram_page(void)

{
  __atomic(3);
  ADDRSEL2 = 0x1083;
  DPP2 = 0x43;
  return;
}



//////// ccp_resume_restore @ 11cece  size 186
// callers: 11cdc2

/* [high/e3_c] [high/e3_c] restore RESUME data from flash 0x10F804 (header 0x10F800/2) to list
   0x1114D4 */

undefined2 ccp_resume_restore(void)

{
  bool bVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  ushort local_c;
  
  sVar5 = 0;
  __atomic(3);
  ADDRSEL2 = 0x883;
  DPP2 = 0x423;
  if (DAT_10f800 != -1) {
    uVar4 = 0x54d4;
    while (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) != 0) {
      sVar5 = sVar5 + *(short *)((uint3)(uVar4 + 2 & 0x3fff) + 0x108000);
      uVar4 = uVar4 + 4;
    }
    if (sVar5 == DAT_10f800) {
      if (-DAT_10f802 != sVar5) {
        sVar5 = 0;
      }
    }
    else {
      sVar5 = 0;
    }
  }
  uVar2 = 0x10;
  if (sVar5 != 0) {
    local_c = (ushort)&DAT_10f804;
    sVar5 = 0x10;
    uVar4 = 0x54d4;
    while (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) != 0) {
      uVar3 = *(ushort *)((uint3)(uVar4 & 0x3fff) + 0x108000);
      for (sVar6 = *(short *)((uint3)(uVar4 + 2 & 0x3fff) + 0x108000); sVar6 != 0;
          sVar6 = sVar6 + -1) {
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x108000) = *(undefined1 *)(uint3)local_c;
        uVar3 = uVar3 + 1;
        bVar1 = 0xfffe < local_c;
        local_c = local_c + 1;
        sVar5 = sVar5 + (ushort)bVar1;
      }
      uVar4 = uVar4 + 4;
    }
    uVar2 = calram_select_ram_page(sVar5);
  }
  return uVar2;
}



//////// calram_program_flash @ 11cf88  size 332
// callers: 11cdcc

/* [high/e3_c] [high/e3_c] program CS2 RAM page into cal flash 0x108000.. via boot flash service */

short calram_program_flash(void)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort local_a;
  short sVar6;
  
  uVar3 = 0x8000;
  uVar4 = 8;
  local_a = 0x8000;
  sVar6 = 0x10;
  flash_unlock_key = 0x53;
  flash_unlock_key_1 = 0xac;
  flash_write_key_hi = 0xf0;
  flash_write_key_lo = 0x5a;
  __atomic(2);
  ADDRSEL2 = 0x883;
  uVar5 = boot_mode_bits;
  boot_mode_bits = uVar5 | 1;
  while ((sVar2 = uVar3 + 0x801, uVar4 < 8 || uVar4 == 8 && uVar3 < 0xf7ff &&
         (uVar5 = boot_mode_bits, (uVar5 & 1) != 0))) {
    uVar5 = 0;
    while ((uVar5 < 0x3f && (uVar4 < 8 || uVar4 == 8 && uVar3 < 0xf7ff))) {
      (&kwp_resp_sid)[uVar5] = *(undefined1 *)((uint3)uVar3 + 0x80000);
      uVar4 = uVar4 + (0xfffe < uVar3);
      uVar3 = uVar3 + 1;
      uVar5 = uVar5 + 1;
    }
    flash_op_addr = local_a;
    DAT_00fc8e = sVar6;
    flash_op_len = uVar5;
    flash_op_src = 0xfc1d;
    DAT_00c000 = 0x20;
    os_far_call(sVar6);
    bVar1 = CARRY2(local_a,uVar5);
    local_a = local_a + uVar5;
    sVar6 = sVar6 + (ushort)bVar1;
  }
  uVar4 = boot_mode_bits;
  if ((uVar4 & 1) != 0) {
    uVar4 = 0;
    do {
      (&kwp_resp_sid)[uVar4] = *(undefined1 *)(uint3)(uVar4 - 0x10);
      uVar4 = uVar4 + 1;
    } while (uVar4 < 0x10);
    flash_op_len = 0x10;
    flash_op_addr = 0xfff0;
    DAT_00fc8e = 0x10;
    flash_op_src = 0xfc1d;
    DAT_00c000 = 0x20;
    sVar2 = os_far_call(sVar6);
  }
  flash_write_key_lo = 0;
  flash_write_key_hi = 0;
  flash_unlock_key_1 = 0;
  flash_unlock_key = 0;
  __atomic(2);
  ADDRSEL2 = 0x1083;
  return sVar2;
}



//////// ccp_resume_save @ 11d0d4  size 320
// callers: 11cdcc

/* [high/e3_c] [high/e3_c] program RESUME data (list 0x1114D4) to flash 0x10F804.. + header */

void ccp_resume_save(void)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  short local_c;
  undefined1 auStack_a [2];
  
  local_c = 0;
  __atomic(3);
  ADDRSEL2 = 0x883;
  DPP2 = 0x423;
  uVar4 = 0x54d4;
  while (*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) != 0) {
    local_c = local_c + *(short *)((uint3)(uVar4 + 2 & 0x3fff) + 0x108000);
    uVar4 = uVar4 + 4;
  }
  if (local_c + 4U < 0x7f1) {
    flash_unlock_key = 0x53;
    flash_unlock_key_1 = 0xac;
    flash_write_key_hi = 0xf0;
    flash_write_key_lo = 0x5a;
    uVar5 = 0x54d4;
    uVar4 = (ushort)&DAT_10f804;
    sVar3 = 0x10;
    while (*(short *)((uint3)(uVar5 & 0x3fff) + 0x108000) != 0) {
      flash_op_addr = uVar4;
      DAT_00fc8e = sVar3;
      flash_op_len = *(undefined2 *)((uint3)(uVar5 + 2 & 0x3fff) + 0x108000);
      flash_op_src = *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x108000);
      DAT_00c000 = 0x20;
      os_far_call();
      uVar2 = boot_mode_bits;
      if ((uVar2 & 1) == 0) break;
      uVar2 = *(ushort *)((uint3)(uVar5 + 2 & 0x3fff) + 0x108000);
      bVar1 = CARRY2(uVar4,uVar2);
      uVar4 = uVar4 + uVar2;
      sVar3 = sVar3 + (ushort)bVar1;
      uVar5 = uVar5 + 4;
    }
    uVar4 = boot_mode_bits;
    if ((uVar4 & 1) != 0) {
      flash_op_addr = 0xf800;
      DAT_00fc8e = 0x10;
      flash_op_len = 2;
      flash_op_src = &local_c;
      DAT_00c000 = 0x20;
      os_far_call();
      flash_op_addr = 0xf802;
      DAT_00fc8e = 0x10;
      flash_op_len = 2;
      flash_op_src = auStack_a;
      DAT_00c000 = 0x20;
      os_far_call();
    }
    flash_write_key_lo = 0;
    flash_write_key_hi = 0;
    flash_unlock_key_1 = 0;
    flash_unlock_key = 0;
  }
  calram_select_ram_page();
  return;
}



//////// isr_trap64_fatal_reset @ 11d214  size 24
// callers: 

/* [high/b14] [high/crank_isr] store error 0xE631, software reset (reused) */

void isr_trap64_fatal_reset(void)

{
  os_fatal_reason_ptr = 0xe631;
  os_fatal_reason_chk = 0x829e;
  do {
    __software_reset();
  } while( true );
}



//////// isr_pad_ret_1 @ 11d22c  size 2
// callers: 

/* [low/b14] [low/os] 2-byte RET pad between trap handlers (alignment) */

void isr_pad_ret_1(void)

{
  return;
}



//////// isr_trap65_fatal_reset @ 11d22e  size 24
// callers: 

/* [high/b14] [high/crank_isr] store error 0xE62E, software reset (reused) */

void isr_trap65_fatal_reset(void)

{
  os_fatal_reason_ptr = 0xe62e;
  os_fatal_reason_chk = 0x829b;
  do {
    __software_reset();
  } while( true );
}



//////// isr_pad_ret_2 @ 11d246  size 2
// callers: 

/* [med/zz_e2_extra] [low/os] 2-byte RET pad between trap handlers (alignment) */

void isr_pad_ret_2(void)

{
  return;
}



//////// isr_trap66_fatal_reset @ 11d248  size 24
// callers: 

/* [high/b14] [high/crank_isr] store error 0xE62F, software reset (reused) */

void isr_trap66_fatal_reset(void)

{
  os_fatal_reason_ptr = 0xe62f;
  os_fatal_reason_chk = 0x829c;
  do {
    __software_reset();
  } while( true );
}



//////// isr_pad_ret_3 @ 11d260  size 2
// callers: 

/* [high/e3_c] [high/e3_c] reti pad after trap 66 (not in export) */

void isr_pad_ret_3(void)

{
  return;
}



//////// isr_xp1_can2 @ 11d262  size 256
// callers: 

/* [high/e3_c] [high/e3_c] CAN2 interrupt (XP1 vector -> 0x110314), bank 0xFB2E; status/RX/TX-done,
   sends next queued frame, activates task FDAA.15 */

void isr_xp1_can2(void)

{
  short *psVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  ushort uVar6;
  undefined2 uVar7;
  bool bVar8;
  short sVar9;
  short sVar10;
  ushort unaff_r6;
  ushort uVar11;
  
  uVar11 = unaff_r6 & 0xfffd;
  bVar8 = false;
  while( true ) {
    bVar5 = C2IR;
    uVar4 = (ushort)bVar5;
    if (uVar4 == 0) break;
    if (uVar4 == 1) {
      uVar4 = C2CSR;
      uVar7 = PSW;
      if ((bool)((byte)uVar11 & 1 ^ (byte)uVar7 & 1)) {
        can2_task_buf = 0;
        uVar3 = uVar11 & 1;
        uVar11 = uVar4 >> 0xf;
        bVar8 = true;
        if (uVar3 == 1) {
          bVar5 = DAT_00c01c;
          DAT_00c01c = bVar5 | 4;
        }
        else {
          bVar5 = DAT_00c01c;
          DAT_00c01c = bVar5 | 8;
        }
      }
    }
    else {
      can2_task_buf = 0;
      sVar9 = uVar4 - 3;
      if (sVar9 < 0) {
        sVar9 = 0xe;
      }
      uVar3 = 0x8000 >> sVar9;
      sVar2 = sVar9 * 0x10;
      uVar4 = sVar2 + 0xee10;
      *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x108000) = 0xfffd;
      if ((*(byte *)((uint3)(sVar2 + 0xee16U & 0x3fff) + 0x108000) & 8) == 0) {
        bVar5 = DAT_00c01c;
        DAT_00c01c = bVar5 | 2;
        uVar4 = can2_rx_mask;
        can2_rx_mask = uVar4 | uVar3;
        bVar8 = true;
      }
      else {
        psVar1 = *(short **)(sVar9 * 2 + -0x3fc6);
        if (psVar1 == (short *)0x0) {
          bVar5 = DAT_00c01c;
          DAT_00c01c = bVar5 | 1;
          uVar4 = can2_txdone_mask;
          can2_txdone_mask = uVar4 | uVar3;
          bVar8 = true;
        }
        else {
          *(undefined1 *)((uint3)((short)psVar1 + 0xbU & 0x3fff) + 0x108000) = 3;
          if ((*(byte *)((uint3)((ushort)(psVar1 + 1) & 0x3fff) + 0x108000) & 0x80) != 0) {
            bVar5 = DAT_00c01c;
            DAT_00c01c = bVar5 | 1;
            uVar6 = can2_txdone_mask;
            can2_txdone_mask = uVar6 | uVar3;
            bVar8 = true;
          }
          sVar10 = *psVar1;
          *(short *)(sVar9 * 2 + -0x3fc6) = sVar10;
          if (sVar10 != 0) {
            *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x108000) = 0xfaff;
            *(undefined1 *)((uint3)(sVar10 + 0xbU & 0x3fff) + 0x108000) = 4;
            *(undefined1 *)((uint3)(sVar2 + 0xee17U & 0x3fff) + 0x108000) =
                 *(undefined1 *)(sVar10 + 3);
            *(undefined2 *)((uint3)(sVar2 + 0xee18U & 0x3fff) + 0x108000) =
                 *(undefined2 *)(sVar10 + 4);
            *(undefined2 *)((uint3)(sVar2 + 0xee1aU & 0x3fff) + 0x108000) =
                 *(undefined2 *)(sVar10 + 6);
            *(undefined2 *)((uint3)(sVar2 + 0xee1cU & 0x3fff) + 0x108000) =
                 *(undefined2 *)(sVar10 + 8);
            *(undefined1 *)((uint3)(sVar2 + 0xee1eU & 0x3fff) + 0x108000) =
                 *(undefined1 *)(sVar10 + 10);
            if ((*(byte *)((uint3)(sVar10 + 2U & 0x3fff) + 0x108000) & 1) != 0) {
              *(undefined2 *)((uint3)(sVar2 + 0xee12U & 0x3fff) + 0x108000) =
                   *(undefined2 *)(sVar10 + 0xc);
              *(undefined2 *)((uint3)(sVar2 + 0xee14U & 0x3fff) + 0x108000) =
                   *(undefined2 *)(sVar10 + 0xe);
            }
            *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x108000) = 0xe7ff;
          }
        }
      }
    }
  }
  if (bVar8) {
    uVar4 = os_task_overrun_hi;
    uVar11 = os_task_pending_hi;
    uVar3 = os_task_overrun_hi;
    os_task_overrun_hi = uVar3 & 0x7fff | (uVar4 | uVar11) & 0x8000;
    uVar7 = os_task_pending_hi;
    uVar4 = os_task_enable_hi;
    uVar11 = os_task_pending_hi;
    os_task_pending_hi = uVar11 & 0x7fff | uVar4 & 0x8000;
  }
  return;
}



//////// init_clear_flags_fd68 @ 11e000  size 62
// callers: 128700

/* [med/e3_c] [med/e3_c] zero flag bytes 0xFD68..0xFD77 at start (E2 name init_clear_flags_fd6c) */

void init_clear_flags_fd68(void)

{
  eng_throttle_flags._0_1_ = 0;
  eng_throttle_flags._1_1_ = 0;
  immo_status_word._0_1_ = 0;
  immo_status_word._1_1_ = 0;
  diag_lamp_status._0_1_ = 0;
  diag_lamp_status._1_1_ = 0;
  DAT_00fd6e._0_1_ = 0;
  DAT_00fd6e._1_1_ = 0;
  DAT_00fd74._0_1_ = 0;
  DAT_00fd74._1_1_ = 0;
  diag_monitor_enable_flags._0_1_ = 0;
  diag_monitor_enable_flags._1_1_ = 0;
  DAT_00fd72._0_1_ = 0;
  DAT_00fd72._1_1_ = 0;
  status_fd7a._1_1_ = 0;
  return;
}



//////// ac_module_init @ 11e03e  size 24
// callers: 12c516

/* [low/b14] [med/sensors_idle_ac] A/C power-on init: clear FD6C.15, E030=cal 0x28f, clear FD12.15,
   reset clutch/flag state */

void ac_module_init(void)

{
  ushort uVar1;
  
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0x7fff;
  ac_init_byte = ac_init_e030;
  ac_flag_e08d = 0;
  ac_clutch_state_reset();
  ac_flags_reset();
  return;
}



//////// ac_module_reset @ 11e056  size 32
// callers: 12c3ca

/* [med/b14] [med/sensors_idle_ac] A/C module reset (list2 path): as ac_module_init plus clears fan
   stage/timer */

void ac_module_reset(void)

{
  ushort uVar1;
  
  uVar1 = eng_throttle_flags;
  eng_throttle_flags = uVar1 & 0x7fff;
  ac_init_byte = ac_init_e030;
  ac_flag_e08d = 0;
  ac_clutch_state_reset();
  ac_flags_reset();
  ac_fan_stage = 0;
  ac_fan_timer = 0;
  return;
}



//////// ac_module_reset2 @ 11e076  size 62
// callers: 12c5e8

/* [low/b14] [med/sensors_idle_ac] full A/C reset: clears FD12/FD14 bits, E07B, torque, fan state,
   resets clutch state and output */

void ac_module_reset2(void)

{
  ushort uVar1;
  
  ac_req_input = 0;
  ac_on_flag = 0;
  ac_flag_e08a = 0;
  DAT_00e090 = 0;
  ac_flag_e08f = 0;
  ac_flag_e08e = 0;
  ac_fan_low_req = 0;
  ac_fan_high_req = 0;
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



//////// ac_reset_flags @ 11e0b4  size 6
// callers: 138da6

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



//////// ac_fan_task @ 11e0ba  size 456
// callers: 1393f4

/* WARNING: Removing unreachable block (ram,0x11e0d4) */
/* [high/b14] [high/sensors_idle_ac] A/C main 16 ms: pressure read, request, fan stage, cut-offs,
   clutch (reused) */

void ac_fan_task(void)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  uVar4 = DAT_00fd10;
  DAT_00fd10 = uVar4 & 0xff7f;
  uVar4 = DAT_00fd10;
  DAT_00fd10 = uVar4 & 0xfeff;
  ac_pressure_read();
  ac_request();
  if (((sens_opt_byte_13d & 0x20) != 0) || ((ac_option_bits & 2) == 0)) {
    if ((ac_option_bits & 0x80) == 0) {
      if ((sens_opt_byte_13d & 0x20) == 0) {
        uVar4 = DAT_00fd10;
        DAT_00fd10 = uVar4 & 0xfff7;
        uVar4 = DAT_00fd10;
        DAT_00fd10 = uVar4 & 0xffef;
      }
      else {
        uVar2 = ac_fan_low_req;
        uVar6 = DAT_00fd10;
        uVar5 = PSW;
        uVar4 = DAT_00fd10;
        DAT_00fd10 = uVar4 & 0xfff7 | ((uVar5 & 8) >> 3 ^ 1) << 3;
        uVar2 = ac_fan_high_req;
        uVar6 = DAT_00fd10;
        uVar5 = PSW;
        uVar4 = DAT_00fd10;
        DAT_00fd10 = uVar4 & 0xffef | ((uVar5 & 8) >> 3 ^ 1) << 4;
      }
    }
    else {
      uVar6 = DAT_00fd10;
      uVar5 = DAT_00fd6e;
      uVar4 = DAT_00fd10;
      DAT_00fd10 = uVar4 & 0xfff7 | ((uVar5 & 0x400) >> 10) << 3;
      uVar4 = DAT_00fd10;
      DAT_00fd10 = uVar4 & 0xffef;
    }
    goto LAB_11e272;
  }
  uVar4 = ac_pressure;
  if (DAT_10aa34 < uVar4) {
    ac_fan_stage = 3;
  }
  else {
    uVar4 = ac_pressure;
    if (DAT_10aa32 < uVar4) {
      uVar4 = eng_throttle_flags;
      if ((uVar4 & 0x8000) != 0) {
        uVar7 = lib_sub_u16_floor0(DAT_10aa34,DAT_10aa36);
        uVar4 = ac_pressure;
        uVar5 = ac_pressure;
        if (uVar7 == uVar5 || uVar7 < uVar4) goto LAB_11e194;
      }
      ac_fan_stage = 2;
    }
    else {
      uVar4 = ac_pressure;
      if (ac_fan_press_thr < uVar4) {
        uVar4 = eng_throttle_flags;
        if ((uVar4 & 0x8000) != 0) {
          uVar7 = lib_sub_u16_floor0(DAT_10aa32,DAT_10aa36);
          uVar4 = ac_pressure;
          uVar5 = ac_pressure;
          if (uVar7 == uVar5 || uVar7 < uVar4) goto LAB_11e194;
        }
        ac_fan_stage = 1;
      }
      else {
        uVar4 = eng_throttle_flags;
        if ((uVar4 & 0x8000) != 0) {
          uVar7 = lib_sub_u16_floor0(ac_fan_press_thr,DAT_10aa36);
          uVar4 = ac_pressure;
          uVar5 = ac_pressure;
          if (uVar7 == uVar5 || uVar7 < uVar4) goto LAB_11e194;
        }
        ac_fan_stage = 0;
      }
    }
  }
LAB_11e194:
  uVar4 = eng_throttle_flags;
  if (((uVar4 & 0x8000) == 0) && (uVar4 = eng_throttle_flags, (uVar4 & 0x2000) == 0)) {
    uVar4 = DAT_00fd10;
    DAT_00fd10 = uVar4 & 0xfff7;
    uVar4 = DAT_00fd10;
    DAT_00fd10 = uVar4 & 0xffef;
    ac_fan_timer = 0;
  }
  else {
    cVar1 = ac_fan_stage;
    if (((cVar1 == '\x03') || ((cVar1 == '\x02' && (bVar3 = vss_speed, bVar3 < DAT_108098)))) &&
       ((uVar4 = DAT_00fd10, (uVar4 & 8) == 0 || (uVar4 = DAT_00fd10, (uVar4 & 0x10) == 0)))) {
      uVar4 = DAT_00fd10;
      DAT_00fd10 = uVar4 | 8;
      uVar4 = DAT_00fd10;
      DAT_00fd10 = uVar4 | 0x10;
      ac_fan_timer = ac_fan_hold_time;
    }
    else {
      cVar1 = ac_fan_stage;
      if ((((((cVar1 == '\x02') && (bVar3 = vss_speed, DAT_108098 <= bVar3)) && (bVar3 < DAT_108099)
            ) || ((cVar1 = ac_fan_stage, cVar1 == '\x01' && (bVar3 = vss_speed, bVar3 < DAT_108097))
                 )) ||
          (((cVar1 = ac_fan_stage, cVar1 == '\0' && (bVar3 = vss_speed, bVar3 < ac_fan_speed_thr))
           && ((uVar4 = DAT_00fd8e, (uVar4 & 0x1000) == 0 ||
               (uVar4 = DAT_00fddc, (uVar4 & 0x1000) == 0)))))) &&
         ((uVar4 = DAT_00fd10, (uVar4 & 8) == 0 || (uVar4 = DAT_00fd10, (uVar4 & 0x10) != 0)))) {
        cVar1 = ac_fan_timer;
        if (cVar1 == '\0') {
          uVar4 = DAT_00fd10;
          DAT_00fd10 = uVar4 | 8;
          uVar4 = DAT_00fd10;
          DAT_00fd10 = uVar4 & 0xffef;
          ac_fan_timer = ac_fan_hold_time;
        }
      }
      else {
        cVar1 = ac_fan_stage;
        if (((((cVar1 == '\x02') && (bVar3 = vss_speed, DAT_108099 <= bVar3)) ||
             ((cVar1 = ac_fan_stage, cVar1 == '\x01' && (bVar3 = vss_speed, DAT_108097 <= bVar3))))
            || ((cVar1 = ac_fan_stage, cVar1 == '\0' &&
                (bVar3 = vss_speed, ac_fan_speed_thr <= bVar3)))) &&
           (cVar1 = ac_fan_timer, cVar1 == '\0')) {
          uVar4 = DAT_00fd10;
          DAT_00fd10 = uVar4 & 0xfff7;
          uVar4 = DAT_00fd10;
          DAT_00fd10 = uVar4 & 0xffef;
        }
      }
    }
  }
LAB_11e272:
  ac_cutoff_conditions();
  ac_clutch_state();
  ac_clutch_output();
  return;
}



//////// ac_dead_mask_lookup @ 11e282  size 40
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



//////// ac_request @ 11e2aa  size 1002
// callers: 11e0ba

/* WARNING: Removing unreachable block (ram,0x11e59c) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [med/b14] [high/sensors_idle_ac] A/C request P2.3 -> FD6C.15 with delay; FD6C.13; sets FDD2.0;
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
  undefined1 uVar9;
  byte extraout_RH4;
  byte extraout_RH4_00;
  
  uVar7 = DAT_00fd10;
  DAT_00fd10 = uVar7 & 0xffdf;
  if ((sens_opt_byte_13d & 0x20) == 0) {
    uVar7 = io_p2_debounced;
    ac_req_input = (char)((uVar7 & 8) >> 3);
    uVar7 = eng_throttle_flags;
    if (((((uVar7 & 0x80) == 0) || (uVar7 = out_dash_src_flag, (uVar7 & 0x200) != 0)) ||
        (uVar7 = fuel_cut_flags, (uVar7 & 0x2000) != 0)) ||
       ((uVar7 = fuel_cut_flags, (uVar7 & 0x4000) != 0 ||
        (uVar7 = fuel_cut_flags, (uVar7 & 0x8000) != 0)))) {
      ac_req_permitted = 0;
    }
    else {
      uVar9 = ac_req_input;
      ac_req_permitted = uVar9;
    }
    bVar8 = 0;
    if (((ac_option_bits & 2) == 0) ||
       (((ac_option_bits & 2) != 0 && (uVar7 = DAT_00fd1e, (uVar7 & 0x1000) == 0)))) {
      cVar2 = ac_req_permitted;
      if (cVar2 == '\0') {
        uVar7 = eng_throttle_flags;
        eng_throttle_flags = uVar7 & 0x7fff;
        ac_request_delay = ac_request_delay;
      }
      else {
        cVar2 = ac_request_delay;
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
    if ((((byte)((ushort)uVar3 >> 8) < bRam108090) ||
        (uVar7 = fuel_cut_flags, (uVar7 & 0x8000) != 0)) || (sVar6 = immo_comm_state, sVar6 == 2)) {
      bVar8 = (byte)((ushort)sVar6 >> 8);
      ac_init_byte = ac_init_e030;
      ac_flag_e08d = 0;
    }
    else {
      cVar2 = ac_init_byte;
      bVar8 = (byte)((ushort)sVar6 >> 8);
      if (cVar2 == '\0') {
        ac_flag_e08d = 1;
      }
      else {
        ac_flag_e08d = 0;
      }
    }
    cVar2 = ac_flag_e08d;
    if (cVar2 == '\0') {
      ac_flag_e08a = 0;
      ac_on_flag = 0;
      ac_fan_low_req = 0;
      ac_fan_high_req = 0;
      ac_flag_e08f = 0;
      ac_flag_e08e = 0;
      uVar7 = DAT_00fd8c;
      DAT_00fd8c = uVar7 & 0xfffb;
      DAT_00e090 = 0;
      UNK_00e031 = uRam108091;
    }
    else {
      uVar7 = cc7_low_time;
      uVar4 = cc7_low_time;
      if ((sRam10aa0e - 0x20U == uVar4 || sRam10aa0e - 0x20U < uVar7) &&
         (uVar7 = cc7_low_time, uVar7 <= (ushort)((short)&idle_dashpot_dn_m0 + sRam10aa0e))) {
        uVar3 = cc7_low_time;
        uVar7 = lib_sub_u16_floor0(uVar3,sRam10aa0e);
        uVar7 = uVar7 >> 4;
        if (0xff < uVar7) {
          uVar7 = 0xff;
        }
        DAT_00e090 = (char)uVar7;
        ac_flag_e08f = 0;
      }
      else {
        uVar7 = cc7_low_time;
        uVar4 = cc7_low_time;
        if ((uRam10aa20 == uVar4 || uRam10aa20 < uVar7) &&
           (uVar7 = cc7_low_time, uVar7 <= uRam10aa22)) {
          ac_fan_low_req = 0;
          ac_fan_high_req = 0;
          ac_flag_e08f = 0;
          uVar7 = uRam10aa20;
        }
        else {
          uVar7 = cc7_low_time;
          uVar4 = cc7_low_time;
          if ((uRam10aa24 == uVar4 || uRam10aa24 < uVar7) &&
             (uVar7 = cc7_low_time, uVar7 <= _DAT_10aa26)) {
            ac_fan_low_req = 1;
            ac_fan_high_req = 0;
            ac_flag_e08f = 0;
            uVar7 = CONCAT11((char)(uRam10aa24 >> 8),1);
          }
          else {
            uVar7 = cc7_low_time;
            uVar4 = cc7_low_time;
            if ((uRam10aa28 == uVar4 || uRam10aa28 < uVar7) &&
               (uVar7 = cc7_low_time, uVar7 <= uRam10aa2a)) {
              ac_fan_low_req = 0;
              ac_fan_high_req = 1;
              ac_flag_e08f = 0;
              uVar7 = CONCAT11((char)(uRam10aa28 >> 8),1);
            }
            else {
              uVar7 = cc7_low_time;
              uVar4 = cc7_low_time;
              uVar9 = (undefined1)(uRam10aa2c >> 8);
              if ((uRam10aa2c == uVar4 || uRam10aa2c < uVar7) &&
                 (uVar7 = cc7_low_time, uVar7 <= uRam10aa2e)) {
                ac_fan_low_req = 1;
                ac_fan_high_req = 1;
                ac_flag_e08f = 0;
                uVar7 = CONCAT11(uVar9,1);
              }
              else {
                ac_flag_e08f = 1;
                uVar7 = CONCAT11(uVar9,1);
              }
            }
          }
        }
      }
      uVar4 = DAT_00fd54;
      if ((uVar4 & 0x10) == 0) {
        cVar2 = UNK_00e091;
        UNK_00e091 = cVar2 + '\x01';
        bVar1 = UNK_00e091;
        bVar8 = (byte)(uVar7 >> 8);
        if (2 < bVar1) {
          hw_init_cc7_capture();
          ac_flag_e08e = 1;
          UNK_00e091 = 0;
          bVar8 = extraout_RH4;
        }
      }
      else {
        uVar7 = cc7_high_time;
        uVar4 = cc7_high_time;
        if ((uRam10aa10 == uVar4 || uRam10aa10 < uVar7) &&
           (uVar7 = cc7_high_time, uVar7 <= uRam10aa12)) {
          uVar7 = CONCAT11((char)(uRam10aa10 >> 8),1);
          ac_flag_e08a = 1;
          ac_on_flag = 1;
          ac_flag_e08e = 0;
        }
        else {
          uVar7 = cc7_high_time;
          uVar4 = cc7_high_time;
          if ((uRam10aa14 == uVar4 || uRam10aa14 < uVar7) &&
             (uVar7 = cc7_high_time, uVar7 <= uRam10aa16)) {
            ac_flag_e08a = 0;
            uVar7 = CONCAT11((char)(uRam10aa14 >> 8),1);
            ac_on_flag = 1;
            ac_flag_e08e = 0;
          }
          else {
            uVar7 = cc7_high_time;
            uVar4 = cc7_high_time;
            if ((uRam10aa18 == uVar4 || uRam10aa18 < uVar7) &&
               (uVar7 = cc7_high_time, uVar7 <= uRam10aa1a)) {
              ac_flag_e08a = 0;
              ac_on_flag = 0;
              ac_flag_e08e = 0;
              uVar7 = uRam10aa18;
            }
            else {
              uVar7 = cc7_high_time;
              uVar4 = cc7_high_time;
              uVar9 = (undefined1)(uRam10aa1c >> 8);
              if ((uRam10aa1c == uVar4 || uRam10aa1c < uVar7) &&
                 (uVar7 = cc7_high_time, uVar7 <= uRam10aa1e)) {
                ac_flag_e08a = 1;
                ac_on_flag = 0;
                ac_flag_e08e = 0;
                uVar7 = CONCAT11(uVar9,1);
              }
              else {
                ac_flag_e08e = 1;
                uVar7 = CONCAT11(uVar9,1);
              }
            }
          }
        }
        bVar8 = (byte)(uVar7 >> 8);
        UNK_00e091 = 0;
        uVar7 = DAT_00fd54;
        DAT_00fd54 = uVar7 & 0xffef;
      }
      uVar7 = ff_capture_flags;
      if ((uVar7 & 2) == 0) {
        cVar2 = ac_flag_e08e;
        if ((cVar2 == '\0') && (cVar2 = ac_flag_e08f, cVar2 == '\0')) {
          uVar7 = ff_capture_flags;
          ff_capture_flags = uVar7 | 2;
        }
      }
      else {
        cVar2 = ac_flag_e08e;
        if ((cVar2 == '\0') && (cVar2 = ac_flag_e08f, cVar2 == '\0')) {
          uVar7 = DAT_00fd8c;
          DAT_00fd8c = uVar7 & 0xfffb;
          ac_flag_e092 = 0;
          UNK_00e031 = uRam108091;
        }
        else {
          uVar7 = DAT_00fd8c;
          DAT_00fd8c = uVar7 | 4;
          cVar2 = UNK_00e031;
          if (cVar2 == '\0') {
            uVar7 = diag_fault_flags;
            diag_fault_flags = uVar7 | 4;
            ac_flag_e092 = 1;
          }
        }
        cVar2 = ac_flag_e092;
        if ((cVar2 != '\0') || (uVar7 = sys_mode_fd1e, (uVar7 & 2) == 0)) {
          ac_flag_e08a = 0;
          ac_on_flag = 0;
          ac_fan_low_req = 0;
          ac_fan_high_req = 0;
          uVar7 = DAT_00fd8c;
          DAT_00fd8c = uVar7 & 0xfffb;
          DAT_00e090 = 0;
        }
      }
    }
    uVar7 = eng_throttle_flags;
    if (((uVar7 & 0x8000) == 0) && (cVar2 = ac_on_flag, cVar2 != '\0')) {
      uVar7 = DAT_00fd10;
      DAT_00fd10 = uVar7 | 0x20;
    }
    uVar4 = PSW;
    uVar7 = eng_throttle_flags;
    eng_throttle_flags = uVar7 & 0x7fff | ((uVar4 & 8) >> 3 ^ 1) << 0xf;
  }
  bVar1 = sens_opt_byte_13d & 0x20;
  if ((bVar1 == 0) && ((ac_option_bits & 2) != 0)) {
    uVar7 = eng_throttle_flags;
    if ((uVar7 & 0x8000) == 0) {
      cVar2 = UNK_00e03e;
      uVar7 = (ushort)bVar8 << 8;
      if (cVar2 == '\0') {
        uVar4 = eng_throttle_flags;
        eng_throttle_flags = uVar4 & 0xdfff;
      }
    }
    else {
      UNK_00e03e = uRam108092;
      uVar7 = ac_pressure;
      if (_ac_high_load_thr < uVar7) {
        uVar4 = eng_throttle_flags;
        eng_throttle_flags = uVar4 | 0x2000;
      }
      else {
        uVar7 = ac_pressure;
        if (uVar7 < uRam10aa3a) {
          uVar4 = eng_throttle_flags;
          eng_throttle_flags = uVar4 & 0xdfff;
        }
      }
    }
  }
  else {
    cVar2 = ac_flag_e08a;
    if (((cVar2 == '\0') || (bVar1 == 0)) &&
       ((uVar7 = eng_throttle_flags, (uVar7 & 0x8000) == 0 || (bVar1 != 0)))) {
      cVar2 = UNK_00e03e;
      uVar7 = (ushort)bVar8 << 8;
      if (cVar2 == '\0') {
        uVar4 = eng_throttle_flags;
        eng_throttle_flags = uVar4 & 0xdfff;
      }
    }
    else {
      uVar7 = eng_throttle_flags;
      eng_throttle_flags = uVar7 | 0x2000;
      uVar7 = CONCAT11(bVar8,uRam108092);
      UNK_00e03e = uRam108092;
    }
  }
  bVar8 = (byte)(uVar7 >> 8);
  if ((bVar1 == 0) && ((ac_option_bits & 2) != 0)) {
    ac_torque_estimate();
    bVar1 = ac_torque;
    bVar8 = extraout_RH4_00;
    if (bVar1 < ac_torque_min) {
      ac_torque = ac_torque_min;
    }
    else {
      bVar1 = ac_torque;
      if (bRam10809d < bVar1) {
        ac_torque = bRam10809d;
      }
    }
  }
  else if (((sens_opt_byte_13d & 0x20) == 0) || ((sens_opt_byte_13d & 0x10) != 0)) {
    uVar7 = eng_throttle_flags;
    if ((uVar7 & 0x8000) == 0) {
      ac_torque = 0;
    }
    else {
      uVar7 = eng_throttle_flags;
      if ((uVar7 & 0x2000) == 0) {
        ac_torque = uRam108093;
      }
      else {
        ac_torque = uRam108094;
      }
    }
  }
  else {
    uVar9 = DAT_00e090;
    ac_torque = uVar9;
  }
  uVar7 = eng_throttle_flags;
  if (((uVar7 & 0x8000) != 0) || (uVar7 = ff_capture_flags, (uVar7 & 2) != 0)) {
    uVar7 = ff_capture_flags;
    ff_capture_flags = uVar7 | 1;
  }
  uVar4 = ff_capture_flags;
  uVar3 = PSW;
  uVar7 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar3 = status_fd7a;
  uVar5 = PSW;
  uVar7 = status_fd7a;
  status_fd7a = uVar7 & 0xffef | ((uVar5 & 0x40) >> 6) << 4;
  return (ushort)bVar8 << 8 | uVar4 & 1;
}



//////// ac_cutoff_conditions @ 11e694  size 962
// callers: 11e0ba

/* [low/b14] [med/sensors_idle_ac] compressor cut flags FD10/FD12 (rpm, speed, pressure, coolant,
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
  
  bVar5 = sens_coolant;
  if (((DAT_10806c < bVar5) && (bVar5 = eng_speed_rpm32, DAT_108071 < bVar5)) &&
     (bVar5 = sens_map, DAT_108070 < bVar5)) {
    ac_cut_block_cool = 1;
    cksum_req_crc = DAT_10806f;
  }
  uVar1 = DAT_00fd14;
  if ((uVar1 & 0x2000) == 0) {
    cVar2 = cksum_req_crc;
    if (cVar2 == '\0') {
      ac_cut_block_cool = 0;
    }
  }
  else {
    ac_cut_block_cool = 1;
  }
  uVar1 = fuel_cut_flags;
  if ((uVar1 & 2) == 0) {
    cVar2 = DAT_00e001;
    if (cVar2 == '\0') {
      ac_cut_e07a = 0;
    }
  }
  else {
    DAT_00e001 = DAT_10806e;
    ac_cut_e07a = 1;
  }
  bVar3 = lib_add_u8_sat(DAT_108063,DAT_108064);
  bVar5 = eng_speed_rpm32;
  bVar4 = eng_speed_rpm32;
  if (bVar3 == bVar4 || bVar3 < bVar5) {
LAB_11e71c:
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  else {
    bVar4 = lib_add_u8_sat(DAT_108065,DAT_108066);
    bVar5 = vss_speed;
    if (bVar4 < bVar5) goto LAB_11e71c;
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  bVar5 = ac_torque;
  if ((DAT_108062 < bVar5) && ((uVar6 = eng_throttle_flags, (uVar6 & 0x40) == 0 || (uVar1 != 0)))) {
    DAT_00e002 = DAT_108067;
  }
  cVar2 = DAT_00e002;
  if ((cVar2 == '\0') || (uVar6 = eng_throttle_flags, (uVar6 & 0x40) == 0)) {
    ac_cut_torque_hi = 0;
  }
  else {
    bVar5 = eng_speed_rpm32;
    if ((bVar5 < DAT_108063) &&
       ((bVar5 = vss_speed, bVar5 <= DAT_108065 && (bVar5 = vss_nv_ratio, bVar5 <= DAT_108068)))) {
      ac_cut_torque_hi = 1;
    }
    else if (uVar1 != 0) {
      ac_cut_torque_hi = 0;
    }
  }
  bVar5 = eng_speed_rpm32;
  if (DAT_10806d < bVar5) {
    ac_cut_rpm_hi = 1;
  }
  else {
    bVar3 = lib_sub_u8_floor0(DAT_10806d,DAT_108072);
    bVar5 = eng_speed_rpm32;
    bVar4 = eng_speed_rpm32;
    if (bVar3 != bVar4 && bVar5 <= bVar3) {
      ac_cut_rpm_hi = 0;
    }
  }
  bVar5 = eng_speed_rpm32;
  if (DAT_108075 < bVar5) {
    cVar2 = DAT_00e003;
    if (cVar2 == '\0') {
      ac_cut_rpm_delay = 1;
    }
  }
  else {
    DAT_00e003 = DAT_108077;
    bVar3 = lib_sub_u8_floor0(DAT_108075,DAT_108076);
    bVar5 = eng_speed_rpm32;
    bVar4 = eng_speed_rpm32;
    if (bVar3 != bVar4 && bVar5 <= bVar3) {
      ac_cut_rpm_delay = 0;
    }
  }
  uVar1 = DAT_00fd6e;
  if ((((uVar1 & 0x400) == 0) && (bVar5 = eng_speed_rpm32, DAT_108074 < bVar5)) &&
     (bVar5 = vss_speed, bVar5 < DAT_108073)) {
    ac_cut_noengage_rpm = 1;
  }
  else {
    ac_cut_noengage_rpm = 0;
  }
  if ((ac_option_bits & 2) != 0) {
    uVar1 = ac_pressure;
    if (uVar1 < ac_low_press_cut) {
      ac_cut_press_lo = 1;
    }
    else {
      uVar6 = lib_add_u16_sat(ac_low_press_cut,DAT_10aa06);
      uVar1 = ac_pressure;
      if (uVar6 < uVar1) {
        ac_cut_press_lo = 0;
      }
    }
    uVar1 = ac_pressure;
    if (ac_high_press_cut < uVar1) {
      cVar2 = DAT_00e01d;
      if (cVar2 == '\0') {
        ac_cut_press_hi = 1;
      }
    }
    else {
      DAT_00e01d = DAT_108069;
      uVar7 = lib_sub_u16_floor0(ac_high_press_cut,DAT_10aa0a);
      uVar1 = ac_pressure;
      uVar6 = ac_pressure;
      if (uVar7 != uVar6 && uVar1 <= uVar7) {
        ac_cut_press_hi = 0;
      }
    }
  }
  uVar1 = DAT_00fd8c;
  if ((((uVar1 & 0x80) == 0) && (uVar1 = DAT_00fd8c, (uVar1 & 0x1000) == 0)) &&
     (bVar5 = vss_nv_ratio, DAT_108079 < bVar5)) {
    bVar5 = vss_speed;
    if ((bVar5 < DAT_108078) && (bVar5 = eng_speed_rpm32, bVar5 < DAT_10807a)) {
      bVar5 = sens_tps_rel;
      if ((DAT_10807c < bVar5) && (bVar5 = ac_torque, DAT_10807d < bVar5)) {
        ac_cut_accel = 1;
      }
      else {
        bVar5 = sens_tps_rel;
        if (bVar5 < DAT_10807b) {
          ac_cut_accel = 0;
        }
      }
    }
    else {
      bVar4 = lib_add_u8_sat(DAT_108078,DAT_10807e);
      bVar5 = vss_speed;
      if (bVar5 <= bVar4) {
        bVar4 = lib_add_u8_sat(DAT_10807a,DAT_10807f);
        bVar5 = eng_speed_rpm32;
        if (bVar5 <= bVar4) goto LAB_11e8e6;
      }
      ac_cut_accel = 0;
    }
  }
  else {
    ac_cut_accel = 0;
  }
LAB_11e8e6:
  cVar2 = DAT_00e005;
  if (((cVar2 == '\0') || (bVar5 = vss_speed, DAT_108083 <= bVar5)) ||
     (bVar5 = vss_nv_ratio, bVar5 <= DAT_108085)) {
    cVar2 = DAT_00e005;
    if (cVar2 != '\0') {
      bVar3 = lib_add_u8_sat(DAT_108083,DAT_108084);
      bVar5 = vss_speed;
      bVar4 = vss_speed;
      if (bVar3 != bVar4 && bVar5 <= bVar3) {
        bVar4 = lib_sub_u8_floor0(DAT_108085,DAT_108086);
        bVar5 = vss_nv_ratio;
        if (bVar4 < bVar5) goto LAB_11e952;
      }
    }
    ac_cut_e083 = 0;
  }
  else {
    bVar5 = eng_speed_rpm32;
    if (((DAT_108082 < bVar5) && (bVar5 = sens_tps_rel, DAT_108087 < bVar5)) &&
       ((uVar1 = DAT_00fd8c, (uVar1 & 0x1000) == 0 && (uVar1 = DAT_00fd8c, (uVar1 & 0x80) == 0)))) {
      ac_cut_e083 = 1;
    }
  }
LAB_11e952:
  cVar2 = ac_cut_e083;
  if (cVar2 == '\0') {
    DAT_00e005 = DAT_108081;
  }
  bVar5 = eng_speed_rpm32;
  if (bVar5 < DAT_108088) {
    ac_cut_rpm_lo = 1;
  }
  else {
    uVar1 = eng_throttle_flags;
    if (((uVar1 & 0x20) == 0) && (uVar1 = DAT_00fd8c, (uVar1 & 0x1000) == 0)) {
      uVar8 = DAT_10808a;
    }
    else {
      uVar8 = DAT_108089;
    }
    bVar3 = lib_add_u8_sat(DAT_108088,uVar8);
    bVar5 = eng_speed_rpm32;
    bVar4 = eng_speed_rpm32;
    if (bVar3 == bVar4 || bVar3 < bVar5) {
      ac_cut_rpm_lo = 0;
    }
  }
  if ((ac_option_bits & 4) != 0) {
    uVar1 = eng_throttle_flags;
    if ((uVar1 & 0x2000) == 0) {
      cksum_req_start = DAT_108080;
      ac_cut_e082 = 1;
    }
    else {
      cVar2 = cksum_req_start;
      if (cVar2 == '\0') {
        ac_cut_e082 = 0;
      }
    }
  }
  cVar2 = ac_cut_accel;
  if (cVar2 == '\0') {
    DAT_00e01e = DAT_10806a;
  }
  cVar2 = ac_cut_rpm_lo;
  if (cVar2 == '\0') {
    DAT_00e01f = DAT_10806b;
  }
  cVar2 = ac_cut_rpm_hi;
  if ((((((cVar2 == '\0') && (cVar2 = ac_cut_rpm_delay, cVar2 == '\0')) &&
        (cVar2 = ac_cut_torque_hi, cVar2 == '\0')) &&
       ((cVar2 = ac_cut_accel, cVar2 == '\0' || (cVar2 = DAT_00e01e, cVar2 == '\0')))) &&
      ((cVar2 = ac_cut_rpm_lo, cVar2 == '\0' || (cVar2 = DAT_00e01f, cVar2 == '\0')))) &&
     (((cVar2 = ac_cut_press_lo, cVar2 == '\0' && (cVar2 = ac_cut_press_hi, cVar2 == '\0')) &&
      (uVar1 = DAT_00fd1e, (uVar1 & 0x8000) == 0)))) {
    ac_cut_any = 0;
  }
  else {
    ac_cut_any = 1;
  }
  bVar5 = ac_option_bits & 2;
  if (((ac_option_bits & 2) == 0) || (uVar1 = DAT_00fd1e, (uVar1 & 0x1000) == 0)) {
    cVar2 = ac_cut_block_cool;
    if ((cVar2 == '\0') &&
       (((cVar2 = ac_cut_e07a, cVar2 == '\0' && (cVar2 = ac_cut_e083, cVar2 == '\0')) &&
        (cVar2 = ac_cut_e082, cVar2 == '\0')))) {
      ac_cut_noengage_blk = 0;
      bVar5 = 0;
    }
    else {
      bVar5 = 1;
      ac_cut_noengage_blk = 1;
    }
  }
  return bVar5;
}



//////// ac_clutch_state @ 11ea56  size 484
// callers: 11e0ba

/* [low/b14] [med/sensors_idle_ac] compressor clutch state machine E07A, idle-up pre-engage, FD72.10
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
  
  cVar1 = ac_clutch_state_e3;
  uVar6 = (undefined1)((ushort)in_r4 >> 8);
  if (cVar1 == '\0') {
    uVar5 = eng_throttle_flags;
    if (((((uVar5 & 0x8000) == 0) || (cVar1 = ac_cut_any, cVar1 != '\0')) ||
        (cVar1 = ac_cut_noengage_blk, cVar1 != '\0')) ||
       (cVar1 = ac_cut_noengage_rpm, cVar1 != '\0')) {
      ac_clutch_state_e3 = 0;
    }
    else {
      ac_clutch_delay = DAT_10808d;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x400;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 & 0xfdff;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x80;
      ac_clutch_state_e3 = 1;
    }
  }
  else if (cVar1 == '\x02') {
    cVar1 = ac_cut_any;
    if (cVar1 == '\0') {
      uVar5 = eng_throttle_flags;
      if (((uVar5 & 0x8000) == 0) || (cVar1 = ac_cut_noengage_blk, cVar1 != '\0')) {
        uVar5 = DAT_00fd10;
        DAT_00fd10 = uVar5 & 0xfbff;
        uVar5 = DAT_00fd10;
        DAT_00fd10 = uVar5 | 0x100;
        ac_clutch_state_e3 = 3;
      }
      else {
        ac_clutch_state_e3 = 2;
      }
    }
    else {
      uVar5 = DAT_00fd6e;
      DAT_00fd6e = uVar5 & 0xfbff;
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
        uVar5 = DAT_00fd22;
        if ((uVar5 & 0x8000) != 0) {
          uVar5 = DAT_00fd10;
          DAT_00fd10 = uVar5 | 0x40;
          DAT_00e006 = DAT_10808e;
        }
      }
      uVar6 = 0;
      ac_clutch_state_e3 = 0;
    }
  }
  else if (cVar1 == '\x03') {
    uVar5 = eng_throttle_flags;
    if ((((uVar5 & 0x8000) == 0) || (cVar1 = ac_cut_noengage_blk, cVar1 != '\0')) ||
       (cVar1 = ac_cut_any, cVar1 != '\0')) {
      cVar1 = ac_clutch_delay;
      if ((cVar1 == '\0') || (cVar1 = ac_cut_any, cVar1 != '\0')) {
        uVar5 = DAT_00fd6e;
        DAT_00fd6e = uVar5 & 0xfbff;
        ac_clutch_delay = 0;
        uVar5 = DAT_00fd10;
        DAT_00fd10 = uVar5 | 0x200;
        if ((ac_option_bits & 4) == 0) {
          uVar5 = DAT_00fd10;
          DAT_00fd10 = uVar5 & 0xffbf;
        }
        else {
          uVar5 = DAT_00fd22;
          if ((uVar5 & 0x8000) != 0) {
            uVar5 = DAT_00fd10;
            DAT_00fd10 = uVar5 | 0x40;
            DAT_00e006 = DAT_10808e;
          }
        }
        uVar6 = 0;
        ac_clutch_state_e3 = 0;
      }
      else {
        ac_clutch_state_e3 = 3;
      }
    }
    else {
      ac_clutch_delay = 0;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x400;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x80;
      ac_clutch_state_e3 = 2;
    }
  }
  else if (cVar1 == '\x01') {
    uVar5 = eng_throttle_flags;
    if (((((uVar5 & 0x8000) == 0) || (cVar1 = ac_cut_any, cVar1 != '\0')) ||
        (cVar1 = ac_cut_noengage_blk, cVar1 != '\0')) ||
       (cVar1 = ac_cut_noengage_rpm, cVar1 != '\0')) {
      ac_clutch_delay = 0;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 & 0xfbff;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x200;
      uVar5 = DAT_00fd10;
      DAT_00fd10 = uVar5 | 0x100;
      ac_clutch_state_e3 = 0;
    }
    else {
      cVar1 = ac_clutch_delay;
      if (cVar1 == '\0') {
        uVar5 = DAT_00fd6e;
        DAT_00fd6e = uVar5 | 0x400;
        if ((ac_option_bits & 4) == 0) {
          uVar5 = DAT_00fd10;
          DAT_00fd10 = uVar5 & 0xffbf;
        }
        else {
          uVar5 = DAT_00fd22;
          if ((uVar5 & 0x8000) != 0) {
            uVar5 = DAT_00fd10;
            DAT_00fd10 = uVar5 | 0x40;
            DAT_00e006 = DAT_10808e;
          }
        }
        uVar6 = 0;
        ac_clutch_state_e3 = 2;
      }
      else {
        ac_clutch_state_e3 = 1;
      }
    }
  }
  else {
    ac_clutch_state_reset();
    uVar6 = extraout_RH4;
  }
  cVar1 = ac_clutch_state_e3;
  if (cVar1 == '\0') {
    ac_clutch_state_diag = 0;
  }
  else if (cVar1 == '\x02') {
    uVar5 = eng_throttle_flags;
    if ((uVar5 & 0x2000) == 0) {
      ac_clutch_delay = DAT_10808c;
    }
    else {
      ac_clutch_delay = DAT_10808b;
    }
    ac_clutch_state_diag = 0x20;
  }
  else if (cVar1 == '\x03') {
    uVar6 = ac_clutch_delay;
    lib_sub_u8_floor0(uVar6,1);
    ac_clutch_delay = extraout_RL4;
    ac_clutch_state_diag = 0x30;
    uVar6 = extraout_RH4_00;
  }
  else if (cVar1 == '\x01') {
    uVar6 = ac_clutch_delay;
    lib_sub_u8_floor0(uVar6,1);
    ac_clutch_delay = extraout_RL4_00;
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
    uVar3 = crank_rpm_word;
    uVar5 = lib_absdiff_u16(uVar2,uVar3);
    if (uVar5 <= DAT_10aa0c) goto LAB_11ec36;
  }
  uVar4 = DAT_00fd22;
  if ((uVar4 & 0x8000) != 0) {
    return uVar5;
  }
LAB_11ec36:
  uVar4 = DAT_00fd10;
  DAT_00fd10 = uVar4 & 0xffbf;
  return uVar5;
}



//////// ac_clutch_state_reset @ 11ec3a  size 34
// callers: 11ea56 11e03e 11e056 11e076

/* [med/b14] [med/sensors_idle_ac] reset clutch state machine: E07A=0, E29C=0, clear FD72.10/FD10
   bits, set FD10.9, clear clutch timer/E006 */

void ac_clutch_state_reset(void)

{
  ushort uVar1;
  
  ac_clutch_state_e3 = 0;
  ac_clutch_state_diag = 0;
  uVar1 = DAT_00fd6e;
  DAT_00fd6e = uVar1 & 0xfbff;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xffbf;
  ac_clutch_delay = 0;
  DAT_00e006 = 0;
  ac_clutch_state_e3 = 0;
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



//////// ac_flags_reset @ 11ec5c  size 102
// callers: 11e03e 11e056 11e076

/* [low/b14] [med/sensors_idle_ac] clear A/C feature flags FD10/FD12 + E001..E01F block; set/clear
   FD12.5 per option cal (ac_option_bits bit1) */

byte ac_flags_reset(void)

{
  ac_cut_block_cool = 0;
  ac_cut_torque_hi = 0;
  ac_cut_e07a = 0;
  ac_cut_rpm_hi = 0;
  ac_cut_rpm_delay = 0;
  ac_cut_noengage_rpm = 0;
  ac_cut_e082 = 0;
  ac_cut_accel = 0;
  ac_cut_e083 = 0;
  ac_cut_rpm_lo = 0;
  ac_cut_press_lo = 0;
  cksum_req_crc = 0;
  DAT_00e002 = 0;
  DAT_00e001 = 0;
  DAT_00e003 = 0;
  cksum_req_start = 0;
  DAT_00e005 = 0;
  DAT_00e01d = 0;
  DAT_00e01e = 0;
  DAT_00e01f = 0;
  if ((ac_option_bits & 2) == 0) {
    ac_cut_press_hi = 0;
    return ac_option_bits & 2;
  }
  ac_cut_press_hi = 1;
  return 1;
}



//////// ac_torque_estimate @ 11ecc2  size 362
// callers: 11e2aa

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
  uVar6 = (ushort)((uint)DAT_10aa40 * (uint)uVar2);
  uVar6 = ((uVar6 & 0x80) >> 7) +
          (uVar6 >> 8 | (short)((uint)DAT_10aa40 * (uint)uVar2 >> 0x10) << 8);
  bVar1 = DAT_10aa3e < uVar6;
  if (bVar1) {
    uVar6 = lib_sub_u16_floor0(uVar6,DAT_10aa3e);
  }
  else {
    uVar6 = lib_sub_u16_floor0(DAT_10aa3e,uVar6);
  }
  uVar4 = crank_rpm_word;
  uVar2 = (ushort)((uint)uVar4 * (uint)DAT_10809b);
  iVar3 = (uint)(((uVar2 & 0x80) >> 7) +
                (uVar2 >> 8 | (short)((uint)uVar4 * (uint)DAT_10809b >> 0x10) << 8)) * (uint)uVar6;
  uVar6 = ac_pressure;
  local_10 = (uint)DAT_10aa3c * (uint)uVar6;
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



//////// ac_pressure_read @ 11ee2c  size 160
// callers: 11e0ba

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
    cVar1 = adc_convert_desc(0x56b0,uVar3 & 0x3ff,0xe394);
    uVar2 = adc_conv_scratch;
    DAT_00e300 = uVar2;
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
      uVar3 = DAT_00fddc;
      if ((uVar3 & 0x1000) != 0) {
        ac_pressure = 0;
        ac_pressure_half = 0;
      }
    }
  }
  return;
}



//////// ccp_station_id @ 11eecc  size 10
// callers: 1208f2

/* [med/e3_c] [med/e3_c] returns 0x54454544; used by CCP handler 0x1208F2. Replaces wrong ported
   name lib_store_pair_6393 */

undefined4 ccp_station_id(void)

{
  return 0x54454544;
}



//////// ccp_stub_true_a @ 11eed6  size 4
// callers: 120990

/* [low/e3_c] [low/e3_c] returns 1; called by CCP handler 0x120990 */

undefined2 ccp_stub_true_a(void)

{
  return 1;
}



//////// ccp_stub_true_b @ 11eeda  size 4
// callers: 120990

/* [low/e3_c] [low/e3_c] returns 1; called by CCP handler 0x120990 */

undefined2 ccp_stub_true_b(void)

{
  return 1;
}



//////// ccp_stub_true_c @ 11eede  size 4
// callers: 120990

/* [low/e3_c] [low/e3_c] returns 1; called by CCP handler 0x120990 */

undefined2 ccp_stub_true_c(void)

{
  return 1;
}



//////// ccp_select_cal_page @ 11eee2  size 92
// callers: 11ef3e 1208b0

/* [high/e3_c] [high/e3_c] page 0x10:8000 -> RAM overlay; 0x00:8000 -> flash visible (ADDRSEL2
   0x883, DPP2 0x423, access offset 0xF80000) */

undefined2 ccp_select_cal_page(short param_1,short param_2)

{
  undefined2 uVar1;
  
  if ((param_2 == 0x10) && (param_1 == -0x8000)) {
    calram_select_ram_page(0x8000,0x10);
    ccp_page_ofs_lo = 0;
    ccp_page_ofs_hi = 0;
    uVar1 = 1;
  }
  else if ((param_2 == 0) && (param_1 == -0x8000)) {
    __atomic(3);
    ADDRSEL2 = 0x883;
    DPP2 = 0x423;
    ccp_page_ofs_lo = 0;
    ccp_page_ofs_hi = 0xf8;
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



//////// ccp_cal_page_ram @ 11ef3e  size 14
// callers: 120990

/* [high/e3_c] [high/e3_c] ccp_select_cal_page(0x8000,0x10). Replaces wrong ported name
   diag_capture_block6 */

void ccp_cal_page_ram(void)

{
  ccp_select_cal_page(0x8000,0x10);
  return;
}



//////// ccp_get_cal_page @ 11ef4c  size 32
// callers: 120624

/* [high/e3_c] [high/e3_c] active page from ADDRSEL2. Replaces wrong ported name diag_capture_walk
    */

undefined4 ccp_get_cal_page(void)

{
  short sVar1;
  undefined2 uVar2;
  
  sVar1 = ADDRSEL2;
  if (sVar1 == 0x883) {
    uVar2 = 0;
  }
  else {
    uVar2 = 0x10;
  }
  return CONCAT22(uVar2,0x8000);
}



//////// ccp_resume_startup @ 11ef6c  size 52
// callers: 12c516

/* [high/e3_c] [high/e3_c] start-up RESUME: 0xE642/0xE643 -> 0xC012/0xC013, FD66.9, restore, call
   0x120000 */

void ccp_resume_startup(void)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  
  cVar1 = ccp_resume_req_nv;
  ccp_resume_req = cVar1;
  cVar2 = ccp_resume_tries_nv;
  ccp_resume_tries = cVar2;
  uVar3 = flags_fd66;
  flags_fd66 = uVar3 & 0xfdff;
  if (cVar1 != '\0') {
    uVar3 = flags_fd66;
    flags_fd66 = uVar3 | 0x200;
    if (cVar2 == '\x03') {
      ccp_resume_req = 0;
      ccp_resume_tries = 0;
    }
    else {
      cVar1 = ccp_resume_tries;
      ccp_resume_tries = cVar1 + '\x01';
    }
  }
  ccp_resume_restore_if_req();
  ccp_cold_start_event();
  return;
}



//////// ccp_resume_flags_save @ 11efa0  size 18
// callers: 1287de

/* [high/e3_c] [high/e3_c] 0xC012/0xC013 -> NV 0xE642/0xE643. Replaces wrong ported name
   obd_m01_pid13_case */

void ccp_resume_flags_save(void)

{
  undefined1 uVar1;
  
  uVar1 = ccp_resume_req;
  ccp_resume_req_nv = uVar1;
  uVar1 = ccp_resume_tries;
  ccp_resume_tries_nv = uVar1;
  return;
}



//////// ac_clutch_output @ 11efb2  size 28
// callers: 11e0ba 11e076

/* [high/b14] [high/sensors_idle_ac] FD72.10 -> output driver FDB4.10 (reused) */

void ac_clutch_output(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  if ((uVar1 & 0x100) == 0) {
    uVar1 = DAT_00fd6e;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = DAT_00fd58;
      DAT_00fd58 = uVar1 & 0xefff;
      uVar1 = DAT_00fd58;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 & 0xfbff;
      }
    }
    else {
      uVar1 = DAT_00fd58;
      DAT_00fd58 = uVar1 | 0x1000;
      uVar1 = DAT_00fd58;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 | 0x400;
        return;
      }
    }
  }
  return;
}



//////// lam_cl_reset @ 11efce  size 26
// callers: 12c3ca

/* [low/b14] [low/fuel] reset lambda closed-loop status: clear FD14 condition bits and timers
   E042/E043 */

void lam_cl_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xefff;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xdfff;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfffb;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xbfff;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfff7;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0x7fff;
  lam_cl_hold_timer_a = 0;
  lam_cl_hold_timer_b = 0;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfffe;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xfffd;
  return;
}



//////// lam_cl_status_8ms @ 11efe8  size 290
// callers: 13932a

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
  
  uVar1 = DAT_00fd16;
  if ((uVar1 & 0x20) == 0) {
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 4) != 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 & 0xfffb;
      bVar2 = lam_cl_hold_timer_b;
      if (bVar2 <= lam_cl_hold_reload_a1) {
        lam_cl_hold_timer_b = lam_cl_hold_reload_a1;
      }
    }
  }
  else {
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 4) == 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 | 4;
      bVar2 = lam_cl_hold_timer_a;
      if (bVar2 <= lam_cl_hold_reload_b1) {
        lam_cl_hold_timer_a = lam_cl_hold_reload_b1;
      }
    }
  }
  uVar1 = immo_comm_flags;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 8) != 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 & 0xfff7;
      bVar2 = lam_cl_hold_timer_b;
      if (bVar2 <= lam_cl_hold_reload_a0) {
        lam_cl_hold_timer_b = lam_cl_hold_reload_a0;
      }
    }
  }
  else {
    uVar1 = immo_notauth_lamp_flag;
    if ((uVar1 & 8) == 0) {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 | 8;
      bVar2 = lam_cl_hold_timer_a;
      if (bVar2 <= lam_cl_hold_reload_b0) {
        lam_cl_hold_timer_a = lam_cl_hold_reload_b0;
      }
    }
  }
  uVar1 = immo_comm_flags;
  if (((uVar1 & 0x800) == 0) || (uVar1 = DAT_00fd34, (uVar1 & 0x100) != 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar4 = PSW;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0xbfff | ((uVar4 & 0x40) >> 6) << 0xe;
  uVar1 = DAT_00fd34;
  if ((uVar1 & 0x200) == 0) {
    uVar1 = lam_factor_mean;
    uVar4 = lam_factor_mean;
    if ((lam_mean_valid_lo == uVar4 || lam_mean_valid_lo < uVar1) &&
       (uVar1 = lam_factor_mean, uVar1 <= lam_mean_valid_hi)) {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
      goto LAB_11f092;
    }
  }
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
LAB_11f092:
  uVar1 = PSW;
  uVar1 = (uVar1 & 0x40) >> 6;
  uVar4 = DAT_00fd16;
  if (((uVar4 & 8) == 0) || (uVar1 == 0)) {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  else {
    uVar4 = PSW;
    PSW = uVar4 | 0x40;
  }
  uVar5 = PSW;
  uVar4 = DAT_00fd10;
  DAT_00fd10 = uVar4 & 0xefff | ((uVar5 & 0x40) >> 6) << 0xc;
  uVar4 = immo_notauth_lamp_flag;
  if ((uVar4 & 0x40) == 0) {
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 & 0xdfff;
  }
  else {
    uVar4 = DAT_00fd16;
    if (((uVar4 & 4) == 0) || (uVar1 == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar4 = PSW;
    uVar1 = DAT_00fd10;
    DAT_00fd10 = uVar1 & 0xdfff | ((uVar4 & 0x40) >> 6) << 0xd;
  }
  uVar1 = immo_notauth_lamp_flag;
  if (((((uVar1 & 0x20) == 0) || (uVar1 = DAT_00fd16, (uVar1 & 0x10) != 0)) ||
      (cVar3 = lam_cl_hold_timer_a, cVar3 != '\0')) ||
     ((cVar3 = lam_cl_hold_timer_b, cVar3 != '\0' || (uVar1 = DAT_00fd34, (uVar1 & 0x400) != 0)))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar4 = PSW;
  uVar1 = DAT_00fd10;
  DAT_00fd10 = uVar1 & 0x7fff | ((uVar4 & 0x40) >> 6) << 0xf;
  uVar1 = DAT_00fd16;
  if ((uVar1 & 0x20) == 0) {
    cVar3 = lam_cl_hold_timer_b;
    if (cVar3 == '\0') {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 & 0xfffe;
    }
  }
  else {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 | 1;
  }
  uVar1 = immo_comm_flags;
  if ((uVar1 & 0x1000) == 0) {
    cVar3 = lam_cl_hold_timer_b;
    if (cVar3 == '\0') {
      uVar1 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar1 & 0xfffd;
    }
  }
  else {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 | 2;
  }
  return;
}



//////// lam_adapt_init_nop @ 11f10a  size 2
// callers: 12c516

/* [low/b14] [low/fuel] empty stub in module-init list (adaptation init done only on reset) */

void lam_adapt_init_nop(void)

{
  return;
}



//////// lam_adapt_reset @ 11f10c  size 12
// callers: 12c3ca

/* [med/b14] [med/fuel] reset list1 wrapper: lam_adapt_init(); E04B=0; clear FD14.14 */

void lam_adapt_reset(void)

{
  ushort uVar1;
  
  lam_adapt_init();
  lam_adapt_enable_dly = 0;
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 & 0xff7f;
  return;
}



//////// lam_adapt_reset2 @ 11f118  size 6
// callers: 12c5e8

/* [med/b14] [med/fuel] reset list2 wrapper: calls lam_adapt_init() */

void lam_adapt_reset2(void)

{
  lam_adapt_init();
  return;
}



//////// lam_adapt_nv_restore @ 11f11e  size 1006
// callers: 138c52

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
      nv_write_u8_cs(uVar5 + 0xe7e7,*(undefined1 *)((uint3)(uVar5 + 0xca & 0x3fff) + 0x108000));
      DAT_00e2ce = (char)uVar5;
      nv_write_u8_cs(uVar5 + 0xe7ec,*(undefined1 *)((uint3)(uVar5 + 0xcf & 0x3fff) + 0x108000));
      DAT_00e2cd = (char)uVar5;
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
      uVar3 = DAT_1080d0;
    }
    nv_write_u8_cs(0xe7ed,uVar3);
    uVar3 = DAT_00e7ee;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x1000) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x1000) == 0)) {
      uVar3 = DAT_1080d1;
    }
    nv_write_u8_cs(0xe7ee,uVar3);
    uVar3 = DAT_00e7ef;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x2000) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x2000) == 0)) {
      uVar3 = DAT_1080d2;
    }
    nv_write_u8_cs(0xe7ef,uVar3);
    uVar3 = DAT_00e7f0;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x4000) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x4000) == 0)) {
      uVar3 = DAT_1080d3;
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
      uVar3 = DAT_1080cb;
    }
    nv_write_u8_cs(0xe7e8,uVar3);
    uVar3 = DAT_00e7e9;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x80) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x80) == 0)) {
      uVar3 = DAT_1080cc;
    }
    nv_write_u8_cs(0xe7e9,uVar3);
    uVar3 = DAT_00e7ea;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x100) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x100) == 0)) {
      uVar3 = DAT_1080cd;
    }
    nv_write_u8_cs(0xe7ea,uVar3);
    uVar3 = DAT_00e7eb;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x200) != 0) && (uVar5 = nvm_reset_req_snapshot, (uVar5 & 0x200) == 0)) {
      uVar3 = DAT_1080ce;
    }
    nv_write_u8_cs(0xe7eb,uVar3);
    bVar6 = true;
  }
  else if (param_1 == 4) {
    uVar3 = lam_adapt_add_nv;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x100) != 0) && (uVar5 = DAT_00fda4, (uVar5 & 0x100) == 0)) {
      uVar3 = lam_adapt_add_default2;
    }
    nv_write_u8_cs(0xe7e0,uVar3);
    uVar3 = lam_adapt_mul_nv;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x200) != 0) && (uVar5 = DAT_00fda4, (uVar5 & 0x200) == 0)) {
      uVar3 = lam_adapt_mul_default2;
    }
    nv_write_u8_cs(0xe7e1,uVar3);
    uVar4 = nvm_sensor_adapt_block;
    uVar5 = nvm_reset_req_word;
    if (((uVar5 & 0x400) != 0) && (uVar5 = DAT_00fda4, (uVar5 & 0x400) == 0)) {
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



//////// lam_adapt @ 11f50c  size 844
// callers: 13932a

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
  
  uVar5 = load_map_ref;
  bVar7 = (byte)((ushort)uVar5 >> 8);
  uVar11 = out_dash_src_flag;
  if ((((uVar11 & 0x80) == 0) || (bVar8 = sens_coolant, bVar8 <= lam_adapt_coolant_min2)) ||
     (uVar11 = immo_status_word, (uVar11 & 0x80) == 0)) {
    lam_adapt_enable_dly = lam_adapt_enable_dly_reload;
    uVar11 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar11 & 0xff7f;
  }
  else {
    cVar4 = lam_adapt_enable_dly;
    if (cVar4 == '\0') {
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 | 0x80;
    }
    else {
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 & 0xff7f;
    }
  }
  uVar11 = immo_status_word;
  if (((((uVar11 & 0x80) == 0) || (uVar11 = DAT_00fd2a, (uVar11 & 1) != 0)) ||
      ((bVar8 = sens_coolant, bVar8 < lam_adapt_coolant_min ||
       ((uVar11 = DAT_00fd8e, (uVar11 & 0x8000) != 0 || (uVar11 = DAT_00fd8c, (uVar11 & 0x800) != 0)
        ))))) || (uVar11 = immo_notauth_lamp_flag, (uVar11 & 0x80) != 0)) {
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
      goto LAB_11f5b6;
    }
  }
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf;
LAB_11f5b6:
  uVar2 = PSW;
  uVar2 = (uVar2 & 0x40) >> 6;
  uVar3 = DAT_00fddc;
  if (((uVar3 & 0x8000) == 0) || ((cfg_opt_013b & 4) != 0)) {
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
      immo_notauth_lamp_flag = uVar11 | 0x20;
      lam_adapt_state_2 = 2;
    }
  }
  else if (sVar10 == 2) {
    if ((uVar11 == 0) || (uVar3 != 0)) {
      lam_adapt_state_2 = 0;
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 & 0xffdf;
    }
    else if ((uVar11 == 0) || (uVar2 != 0)) {
      uVar1 = DAT_00fd10;
      if (((((uVar1 & 0x8000) != 0) && (uVar11 != 0)) && (uVar2 != 0)) &&
         (cVar4 = lam_adapt_settle_cnt, cVar4 == '\0')) {
        lam_adapt_state_2 = 3;
        uVar11 = immo_notauth_lamp_flag;
        immo_notauth_lamp_flag = uVar11 | 0x10;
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
            uVar2 = (ushort)*(byte *)((uint3)(uVar11 + 0xb6 & 0x3fff) + 0x108000);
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
          uVar11 = DAT_00fd54;
          DAT_00fd54 = uVar11 | 0x8000;
          cVar4 = os_qb_rd;
          os_qb_rd = cVar4 + 1U & 7;
        }
      }
    }
    else {
      uVar11 = immo_notauth_lamp_flag;
      immo_notauth_lamp_flag = uVar11 & 0xffdf;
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
    uVar11 = DAT_00fd10;
    if ((uVar11 & 0x8000) == 0) {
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
        uVar11 = DAT_00fd2c;
        if (((uVar11 & 0x20) != 0) && (cVar4 = lam_adapt_settle_cnt, cVar4 != '\0')) {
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
  if ((uVar11 & 0x1000) == 0) {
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



//////// lam_adapt_learn @ 11f858  size 820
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
                                (ushort)*(byte *)((uint3)(bVar4 + 0xaa) + 0x108000) << 8);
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
    uVar3 = (ushort)*(byte *)((uint3)(bVar10 + 0xb1) + 0x108000);
    sVar1 = uVar3 * 2;
    if ((short)(ushort)DAT_1080af < (short)(local_16 - uVar8)) {
      uVar8 = uVar8 + 1;
      if (sVar1 < sVar7) {
        uVar9 = uVar8 + uVar3 * -2;
      }
    }
    else if (((short)(ushort)DAT_1080af < (short)(uVar9 - local_16)) &&
            (uVar9 = uVar9 - 1, sVar1 < sVar7)) {
      uVar8 = uVar9 + sVar1;
    }
    bVar10 = lam_adapt_band_idx;
    nv_write_u8_cs(bVar10 + 0xe7ec,uVar9 & 0xff);
    bVar10 = lam_adapt_band_idx;
    nv_write_u8_cs(bVar10 + 0xe7e7,uVar8 & 0xff);
  }
  bVar4 = lam_adapt_band_idx;
  bVar10 = *(byte *)((uint3)(bVar4 + 0xe099 & 0x3fff) + 0x108000);
  if ((short)(ushort)DAT_1080af < (short)(local_16 - (ushort)bVar10)) {
    bVar10 = bVar10 + 1;
  }
  else if ((short)(ushort)DAT_1080af < (short)((ushort)bVar10 - local_16)) {
    bVar10 = bVar10 - 1;
  }
  *(byte *)((uint3)(bVar4 + 0xe099 & 0x3fff) + 0x108000) = bVar10;
  lam_adapt_cells_ready();
  uVar8 = immo_notauth_lamp_flag;
  if ((uVar8 & 0x40) != 0) {
    local_e = 0;
    local_12 = 0;
    local_10 = 0;
    local_c = 0;
    local_14 = 0;
    do {
      uVar8 = *(ushort *)((uint3)(local_14 << 1) + 0x10aa4a);
      uVar9 = *(ushort *)((uint3)(local_14 << 1) + 0x10aa54);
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
  immo_notauth_lamp_flag = uVar8 & 0xffef;
  return;
}



//////// lam_adapt_init @ 11fb8c  size 54
// callers: 11f11e 11f50c 11f10c 11f118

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
  immo_notauth_lamp_flag = uVar2 & 0xffef;
  uVar2 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar2 & 0xffdf;
  return;
}



//////// lam_adapt_cells_ready @ 11fbc2  size 40
// callers: 11f11e 11f858 11fb8c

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
    immo_notauth_lamp_flag = uVar6 & 0xffbf;
    return;
  }
  uVar6 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar6 | 0x40;
  return;
}



//////// lam_adapt_calc_band_center @ 11fbea  size 30
// callers: 11f11e 11fb8c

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



//////// diag_poweron_count_inc @ 11fc08  size 34
// callers: 12c516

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



//////// diag_counters_reset @ 11fc2a  size 110
// callers: 12c6ca 138cbe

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



//////// diag_runtime_minute_tick @ 11fc98  size 28
// callers: 13959a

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



//////// dtc_freeze_frame_capture @ 11fcb4  size 82
// callers: 129e74 129fce 129daa 129ee4 129e94 129fb2 129f82 13533c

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



//////// kwp_check_mem_access @ 11fd06  size 78
// callers: 122a2a 1226ae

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



//////// diag_immo_status_bits @ 11fd54  size 58
// callers: 1234c8 11fdd6 122b0c 123254 1232cc 123f4e 12336c 122d3a 1231a2 12340a 122cae 11fe1e 123576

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



//////// kwp_immo_access_check @ 11fd8e  size 62
// callers: 1234c8 11fdd6 122b0c 11fe36 122a2a 123254 1226ae 1232cc 12336c 11fdcc 122d3a 1231a2 122fd6 12340a 11fe1e 1221c2 123576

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



//////// kwp_immo_access_check_40 @ 11fdcc  size 10
// callers: 

/* [med/b16] wrapper: kwp_immo_access_check(0x40) (immo-authorized gate) */

void kwp_immo_access_check_40(void)

{
  kwp_immo_access_check(0x40);
  return;
}



//////// kwp_immo_access_gate @ 11fdd6  size 24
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



//////// obd_cond_engine_run_keyon_noimmo @ 11fdee  size 28
// callers: 

/* [med/b17] predicate: 1 when (fd20.10|fd20.11) and key-on (fd6c.7) and immo not authorized */

undefined1 obd_cond_engine_run_keyon_noimmo(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = fuel_cut_flags;
  if (((((uVar1 & 0x2000) == 0) && (uVar1 = fuel_cut_flags, (uVar1 & 0x4000) == 0)) ||
      (uVar1 = eng_throttle_flags, (uVar1 & 0x80) == 0)) ||
     (cVar2 = immo_is_authorized(), cVar2 != '\0')) {
    return 0;
  }
  return 1;
}



//////// obd_cond_engine_run_keyon @ 11fe0a  size 20
// callers: 

/* [med/b17] predicate: 1 when (fd20.10|fd20.11) and key-on (fd6c.7) */

undefined1 obd_cond_engine_run_keyon(void)

{
  ushort uVar1;
  
  uVar1 = fuel_cut_flags;
  if ((((uVar1 & 0x2000) == 0) && (uVar1 = fuel_cut_flags, (uVar1 & 0x4000) == 0)) ||
     (uVar1 = eng_throttle_flags, (uVar1 & 0x80) == 0)) {
    return 0;
  }
  return 1;
}



//////// obd_cond_immo_gate_a @ 11fe1e  size 24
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



//////// obd_cond_immo_gate_b @ 11fe36  size 10
// callers: 

/* [med/b17] predicate: apply flag-0x40 immo gate (1241c0), discards result */

void obd_cond_immo_gate_b(void)

{
  kwp_immo_access_check(0x40);
  return;
}



//////// diag_mem_range_check @ 11fe40  size 148
// callers: 11fd06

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
    uVar6 = 0x5d54;
    bVar5 = 4;
  }
  else {
    uVar6 = 0x5d0c;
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



//////// immo_is_authorized @ 11fed4  size 26
// callers: 11fdee 11fd8e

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



//////// fan_output @ 11feee  size 66
// callers: 125d80 125c82 125954 125918

/* [high/b19] copy logical fan requests to SPI output image FDB4 */

byte fan_output(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = ign_fixed_adv_override_opt & 1;
  if (bVar2 == 0) {
    bVar2 = lamp_coolant_output();
  }
  uVar1 = DAT_00fd32;
  if ((uVar1 & 8) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = DAT_00fd5a;
      DAT_00fd5a = uVar1 & 0xffef;
      uVar1 = DAT_00fd5a;
      if ((uVar1 & 8) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 & 0xdfff;
      }
    }
    else {
      uVar1 = DAT_00fd5a;
      DAT_00fd5a = uVar1 | 0x10;
      uVar1 = DAT_00fd5a;
      if ((uVar1 & 8) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 | 0x2000;
      }
    }
  }
  uVar1 = DAT_00fd32;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x1000) == 0) {
      uVar1 = DAT_00fd5a;
      DAT_00fd5a = uVar1 & 0xffbf;
      uVar1 = DAT_00fd5a;
      if ((uVar1 & 0x20) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 & 0xbfff;
      }
    }
    else {
      uVar1 = DAT_00fd5a;
      DAT_00fd5a = uVar1 | 0x40;
      uVar1 = DAT_00fd5a;
      if ((uVar1 & 0x20) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 | 0x4000;
        return bVar2;
      }
    }
  }
  return bVar2;
}



//////// lamp_coolant_output @ 11ff30  size 28
// callers: 11feee

/* [high/b19] coolant-lamp request -> FDB4.8 output image */

void lamp_coolant_output(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x200) == 0) {
      uVar1 = DAT_00fd5a;
      DAT_00fd5a = uVar1 & 0xefff;
      uVar1 = DAT_00fd5a;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 & 0xfeff;
      }
    }
    else {
      uVar1 = DAT_00fd5a;
      DAT_00fd5a = uVar1 | 0x1000;
      uVar1 = DAT_00fd5a;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 | 0x100;
        return;
      }
    }
  }
  return;
}



//////// pump_relay_output @ 11ff4c  size 28
// callers: 128af0 128ab4 128a6e 128a62 128a88

/* [high/b21] [high/sensors_idle_ac] FD70.14 -> FDB4.12 fuel pump relay */

void pump_relay_output(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  if ((uVar1 & 4) == 0) {
    uVar1 = diag_lamp_status;
    if ((uVar1 & 0x4000) == 0) {
      uVar1 = DAT_00fd5a;
      DAT_00fd5a = uVar1 & 0xfffe;
      uVar1 = DAT_00fd58;
      if ((uVar1 & 0x8000) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 & 0xefff;
      }
    }
    else {
      uVar1 = DAT_00fd5a;
      DAT_00fd5a = uVar1 | 1;
      uVar1 = DAT_00fd58;
      if ((uVar1 & 0x8000) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 | 0x1000;
        return;
      }
    }
  }
  return;
}



//////// main_relay_output @ 11ff68  size 42
// callers: 128b6a 128b62

/* [med/b21] [med/sensors_idle_ac] FD70.15 -> FDB4.11 main relay from command byte */

void main_relay_output(char param_1)

{
  short sVar1;
  ushort uVar2;
  
  if (param_1 == '\x01') {
    uVar2 = DAT_00fd5a;
    DAT_00fd5a = uVar2 | 4;
    uVar2 = DAT_00fd5a;
    if ((uVar2 & 2) == 0) {
      uVar2 = out_diag_state_a;
      out_diag_state_a = uVar2 | 0x800;
    }
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 | 0x8000;
    return;
  }
  if (param_1 != '\0') {
    sVar1 = err_bad_param_cnt;
    err_bad_param_cnt = sVar1 + 1;
    return;
  }
  uVar2 = DAT_00fd5a;
  DAT_00fd5a = uVar2 & 0xfffb;
  uVar2 = DAT_00fd5a;
  if ((uVar2 & 2) == 0) {
    uVar2 = out_diag_state_a;
    out_diag_state_a = uVar2 & 0xf7ff;
  }
  uVar2 = diag_lamp_status;
  diag_lamp_status = uVar2 & 0x7fff;
  return;
}



//////// stub_empty_128e58 @ 11ff92  size 2
// callers: 

/* [high/b21] [high/os] empty RET stub, no callers */

void stub_empty_128e58(void)

{
  return;
}



//////// stub_ret_11ff94 @ 11ff94  size 2
// callers: 1290d6 128b9c

/* [high/e3_d] empty rets hook called by ign_transient_reset/ign_antijerk_calc (E2 stub_ret_129640);
   replaces wrong port name pump_handler_powerdown */

void stub_ret_11ff94(void)

{
  return;
}



//////// lam_heater1_drive @ 11ff96  size 28
// callers: 131948 13198a

/* [high/e3_d] O2 heater 1 output P8.0: request FD6E.3, shadow FD58.6, diag inhibit FD58.5, gate
   FD32.10 (E2 0x12FD9A); replaces wrong port name pump_handler_powerdown2 */

void lam_heater1_drive(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd32;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = DAT_00fd6e;
    if ((uVar1 & 8) == 0) {
      uVar1 = DAT_00fd58;
      DAT_00fd58 = uVar1 | 0x40;
      uVar1 = DAT_00fd58;
      if ((uVar1 & 0x20) == 0) {
        uVar1 = P8;
        P8 = uVar1 | 1;
      }
    }
    else {
      uVar1 = DAT_00fd58;
      DAT_00fd58 = uVar1 & 0xffbf;
      uVar1 = DAT_00fd58;
      if ((uVar1 & 0x20) == 0) {
        uVar1 = P8;
        P8 = uVar1 & 0xfffe;
        return;
      }
    }
  }
  return;
}



//////// lam_heater2_drive @ 11ffb2  size 38
// callers: 131948 13198a

/* [high/e3_d] O2 heater 2 output P8.5: request FD6E.4, shadow FD58.8, diag inhibit FD58.7, gate
   FD32.11 and cal 0x013C bit5 (E2 0x12FDB6) */

byte lam_heater2_drive(void)

{
  ushort uVar1;
  byte in_RL4;
  
  uVar1 = DAT_00fd32;
  if (((uVar1 & 0x800) == 0) && (in_RL4 = out_p85_option & 0x20, in_RL4 == 0)) {
    uVar1 = DAT_00fd6e;
    if ((uVar1 & 0x10) == 0) {
      uVar1 = DAT_00fd58;
      DAT_00fd58 = uVar1 | 0x100;
      uVar1 = DAT_00fd58;
      if ((uVar1 & 0x80) == 0) {
        uVar1 = P8;
        P8 = uVar1 | 0x20;
      }
    }
    else {
      uVar1 = DAT_00fd58;
      DAT_00fd58 = uVar1 & 0xfeff;
      uVar1 = DAT_00fd58;
      if ((uVar1 & 0x80) == 0) {
        uVar1 = P8;
        P8 = uVar1 & 0xffdf;
        return 0;
      }
    }
  }
  return in_RL4;
}



//////// out_main_relay_hold_drive @ 11ffd8  size 38
// callers: 1381f8

/* [med/b26] drive main-relay-hold pin P6.6 (1=hold,0=release) with FD5E shadow */

void out_main_relay_hold_drive(char param_1)

{
  short sVar1;
  ushort uVar2;
  
  if (param_1 == '\x01') {
    uVar2 = DAT_00fd58;
    DAT_00fd58 = uVar2 | 0x4000;
    uVar2 = DAT_00fd58;
    if ((uVar2 & 0x2000) == 0) {
      uVar2 = P6;
      P6 = uVar2 | 0x40;
      return;
    }
  }
  else if (param_1 == '\0') {
    uVar2 = DAT_00fd58;
    DAT_00fd58 = uVar2 & 0xbfff;
    uVar2 = DAT_00fd58;
    if ((uVar2 & 0x2000) == 0) {
      uVar2 = P6;
      P6 = uVar2 & 0xffbf;
      return;
    }
  }
  else {
    sVar1 = err_bad_param_cnt;
    err_bad_param_cnt = sVar1 + 1;
  }
  return;
}



//////// os_isr_dummy_reti @ 11fffe  size 2
// callers: 

/* [high/e3_d] application vector 0 handler (reti), jumped to from vector slot 0x110210 (E2
   0x13DE3E) */

void os_isr_dummy_reti(void)

{
  return;
}


