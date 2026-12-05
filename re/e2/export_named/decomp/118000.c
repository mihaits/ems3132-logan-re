
//////// hw_init_ssc @ 11803a  size 30
// callers: 118576

/* [high/os] SSC (SPI) master init SSCCON=0x4610, P3.13/P3.9 outputs, SSC int levels */

void hw_init_ssc(void)

{
  ushort uVar1;
  
  SSCTIC = 0x26;
  SSCRIC = 0x65;
  SSCEIC = 100;
  SSCCON = 0x4610;
  uVar1 = P3;
  P3 = uVar1 | 0x2000;
  uVar1 = DP3;
  DP3 = uVar1 | 0x2000;
  uVar1 = P3;
  P3 = uVar1 | 0x200;
  uVar1 = DP3;
  DP3 = uVar1 | 0x200;
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 & 0xbfff;
  return;
}



//////// hw_init_capcom_timers @ 118058  size 38
// callers: 118576

/* [high/os] T1/T8 reset+start, TxI=3 (4us), T1IC/T8IC ILVL13; T1=system time base */

void hw_init_capcom_timers(void)

{
  ushort uVar1;
  
  uVar1 = T01CON;
  T01CON = uVar1 & 0xb0ff;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xb0ff;
  T1 = 0;
  T8 = 0;
  T1IC = 0x74;
  T8IC = 0x75;
  uVar1 = T01CON;
  T01CON = uVar1 & 0xb0ff | 0x4300;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xb0ff | 0x4300;
  return;
}



//////// os_tick_wdt @ 11807e  size 18
// callers: 11829c

/* [high/os] WDTCON=0xF101 (30.7 ms), srvwdt, activate task bit 9 */

void os_tick_wdt(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  WDTCON = 0xf101;
  __service_watchdog();
  uVar3 = os_task_overrun;
  uVar1 = os_task_pending;
  uVar4 = os_task_overrun;
  os_task_overrun = uVar4 & 0xfdff | uVar3 & 0x200 | uVar1 & 0x200;
  uVar2 = os_task_pending;
  uVar3 = os_task_enable;
  uVar1 = os_task_pending;
  os_task_pending = uVar1 & 0xfdff | uVar3 & 0x200;
  return;
}



//////// os_alarm_100ms @ 118090  size 18
// callers: 

/* [high/os] alarm 0: activate task bit1, reload 25 ticks (100 ms) */

void os_alarm_100ms(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = os_task_enable;
  os_task_enable = uVar1 | 2;
  uVar2 = os_task_overrun;
  uVar1 = os_task_pending;
  uVar3 = os_task_overrun;
  os_task_overrun = uVar3 & 0xfffd | uVar2 & 2 | uVar1 & 2;
  uVar1 = os_task_pending;
  os_task_pending = uVar1 | 2;
  os_alarm_100ms_cnt = 0x19;
  return;
}



//////// os_presc_8ms @ 1180a2  size 10
// callers: 1182a8

/* [high/os] activate task bit7 every 8 ms */

void os_presc_8ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = os_task_overrun;
  uVar1 = os_task_pending;
  uVar4 = os_task_overrun;
  os_task_overrun = uVar4 & 0xff7f | uVar3 & 0x80 | uVar1 & 0x80;
  uVar2 = os_task_pending;
  uVar3 = os_task_enable;
  uVar1 = os_task_pending;
  os_task_pending = uVar1 & 0xff7f | uVar3 & 0x80;
  return;
}



//////// os_alarm_16ms @ 1180ac  size 16
// callers: 

/* [high/os] activate task bit6, reload 2 (16 ms) */

void os_alarm_16ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = os_task_overrun;
  uVar1 = os_task_pending;
  uVar4 = os_task_overrun;
  os_task_overrun = uVar4 & 0xffbf | uVar3 & 0x40 | uVar1 & 0x40;
  uVar2 = os_task_pending;
  uVar3 = os_task_enable;
  uVar1 = os_task_pending;
  os_task_pending = uVar1 & 0xffbf | uVar3 & 0x40;
  os_alarm_l1_cnt = 2;
  return;
}



//////// os_alarm_32ms @ 1180bc  size 66
// callers: 

/* [high/os] activate bits 5,4 + post job0 (queue B), 32 ms */

void os_alarm_32ms(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar5 = os_task_overrun;
  uVar4 = os_task_pending;
  uVar6 = os_task_overrun;
  os_task_overrun = uVar6 & 0xffdf | uVar5 & 0x20 | uVar4 & 0x20;
  uVar5 = os_task_enable;
  uVar4 = os_task_pending;
  os_task_pending = uVar4 & 0xffdf | uVar5 & 0x20;
  uVar5 = os_task_overrun;
  uVar4 = os_task_pending;
  uVar6 = os_task_overrun;
  os_task_overrun = uVar6 & 0xffef | uVar5 & 0x10 | uVar4 & 0x10;
  uVar5 = os_task_enable;
  uVar4 = os_task_pending;
  os_task_pending = uVar4 & 0xffef | uVar5 & 0x10;
  bVar1 = os_qb_wr;
  (&os_qb_buf)[bVar1] = 0;
  cVar3 = os_qb_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qb_wr = bVar1;
  bVar2 = os_qb_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x400;
    cVar3 = os_qb_rd;
    os_qb_rd = cVar3 + 1U & 7;
  }
  DAT_00f6ff = 4;
  return;
}



//////// os_alarm_64ms @ 1180fe  size 58
// callers: 

/* [high/os] activate bit3 + post job1 (queue B), 64 ms */

void os_alarm_64ms(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar5 = os_task_overrun;
  uVar4 = os_task_pending;
  uVar6 = os_task_overrun;
  os_task_overrun = uVar6 & 0xfff7 | uVar5 & 8 | uVar4 & 8;
  uVar5 = os_task_enable;
  uVar4 = os_task_pending;
  os_task_pending = uVar4 & 0xfff7 | uVar5 & 8;
  bVar1 = os_qb_wr;
  (&os_qb_buf)[bVar1] = 1;
  cVar3 = os_qb_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qb_wr = bVar1;
  bVar2 = os_qb_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x400;
    cVar3 = os_qb_rd;
    os_qb_rd = cVar3 + 1U & 7;
  }
  DAT_00f700 = 8;
  return;
}



//////// os_presc_128ms @ 118138  size 44
// callers: 1182a8

/* [high/os] post job2 (queue B) every 128 ms */

void os_presc_128ms(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  bVar1 = os_qb_wr;
  (&os_qb_buf)[bVar1] = 2;
  cVar3 = os_qb_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qb_wr = bVar1;
  bVar2 = os_qb_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x400;
    cVar3 = os_qb_rd;
    os_qb_rd = cVar3 + 1U & 7;
  }
  return;
}



//////// os_alarm_256ms @ 118164  size 92
// callers: 

/* [high/os] post job3 (B) + job5 (C) every 256 ms */

void os_alarm_256ms(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  bVar1 = os_qb_wr;
  (&os_qb_buf)[bVar1] = 3;
  cVar3 = os_qb_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qb_wr = bVar1;
  bVar2 = os_qb_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x400;
    cVar3 = os_qb_rd;
    os_qb_rd = cVar3 + 1U & 7;
  }
  bVar1 = os_qc_wr;
  (&os_qc_buf)[bVar1] = 5;
  cVar3 = os_qc_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qc_wr = bVar1;
  bVar2 = os_qc_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x800;
    cVar3 = os_qc_rd;
    os_qc_rd = cVar3 + 1U & 7;
  }
  os_alarm_l2_cnt = 2;
  return;
}



//////// os_alarm_512ms @ 1181c0  size 50
// callers: 

/* [high/os] post job6 (C) every 512 ms */

void os_alarm_512ms(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  bVar1 = os_qc_wr;
  (&os_qc_buf)[bVar1] = 6;
  cVar3 = os_qc_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qc_wr = bVar1;
  bVar2 = os_qc_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x800;
    cVar3 = os_qc_rd;
    os_qc_rd = cVar3 + 1U & 7;
  }
  DAT_00f703 = 4;
  return;
}



//////// os_presc_1s @ 1181f2  size 44
// callers: 1182a8

/* [high/os] post job7 (C) every 1 s */

void os_presc_1s(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  bVar1 = os_qc_wr;
  (&os_qc_buf)[bVar1] = 7;
  cVar3 = os_qc_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qc_wr = bVar1;
  bVar2 = os_qc_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x800;
    cVar3 = os_qc_rd;
    os_qc_rd = cVar3 + 1U & 7;
  }
  return;
}



//////// os_alarm_4s @ 11821e  size 50
// callers: 

/* [high/os] post job8 (C) every 4 s */

void os_alarm_4s(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  bVar1 = os_qc_wr;
  (&os_qc_buf)[bVar1] = 8;
  cVar3 = os_qc_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qc_wr = bVar1;
  bVar2 = os_qc_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x800;
    cVar3 = os_qc_rd;
    os_qc_rd = cVar3 + 1U & 7;
  }
  os_alarm_l3_cnt = 4;
  return;
}



//////// os_init_alarms @ 118250  size 48
// callers: 128ae4

/* [high/os] enable all tasks (FD02=0xFFFF), initial alarm counters (load spreading) */

void os_init_alarms(void)

{
  os_task_enable = 0xffff;
  os_alarm_100ms_cnt = 0xd;
  os_alarm_l1_cnt = 2;
  DAT_00f6ff = 3;
  DAT_00f700 = 5;
  os_alarm_l2_cnt = 2;
  DAT_00f703 = 3;
  os_alarm_l3_cnt = 3;
  return;
}



//////// os_stub2 @ 118280  size 2
// callers: 

/* [high/os] empty */

void os_stub2(void)

{
  return;
}



//////// os_idle_hook @ 118282  size 2
// callers: 11846e

/* [high/os] empty idle hook */

void os_idle_hook(void)

{
  return;
}



//////// os_init_prescalers @ 118284  size 24
// callers: 118576

/* [high/os] tick prescalers 0xF706=2, 0xF707=33, 0xF708=250 */

void os_init_prescalers(void)

{
  os_presc_8ms = 2;
  os_presc_128ms = 0x21;
  os_presc_1s = 0xfa;
  return;
}



//////// os_tick @ 11829c  size 12
// callers: 11846e 11845e

/* [high/os] 4 ms tick: WDT service, task bit9, alarm/prescaler processing */

ushort os_tick(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  uVar2 = os_tick_wdt();
  for (uVar4 = 0; (byte)uVar4 < DAT_1106ea; uVar4 = (ushort)(byte)((byte)uVar4 + 1)) {
    uVar2 = uVar4 - 0x903;
    cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000);
    if (cVar1 != '\0') {
      cVar1 = cVar1 + -1;
      if (cVar1 == '\0') {
        (&os_alarm_100ms_cnt)[uVar4] = 0;
        uVar2 = os_far_call();
      }
      else {
        (&os_alarm_100ms_cnt)[uVar4] = cVar1;
        uVar2 = uVar4;
      }
    }
  }
  cVar1 = os_presc_8ms;
  os_presc_8ms = cVar1 + -1;
  cVar1 = os_presc_8ms;
  uVar3 = (undefined1)(uVar2 >> 8);
  if (cVar1 == '\0') {
    os_presc_8ms = 2;
    uVar2 = os_presc_8ms();
    uVar4 = 0;
    while( true ) {
      uVar3 = (undefined1)(uVar2 >> 8);
      if (DAT_1106fc <= (byte)uVar4) break;
      uVar2 = uVar4 - 0x902;
      cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000);
      if (cVar1 != '\0') {
        cVar1 = cVar1 + -1;
        if (cVar1 == '\0') {
          (&os_alarm_l1_cnt)[uVar4] = 0;
          uVar2 = os_far_call();
        }
        else {
          (&os_alarm_l1_cnt)[uVar4] = cVar1;
          uVar2 = uVar4;
        }
      }
      uVar4 = (ushort)(byte)((byte)uVar4 + 1);
    }
  }
  cVar1 = os_presc_128ms;
  os_presc_128ms = cVar1 + -1;
  cVar1 = os_presc_128ms;
  if (cVar1 == '\0') {
    os_presc_128ms = 0x20;
    uVar2 = os_presc_128ms();
    uVar4 = 0;
    while( true ) {
      uVar3 = (undefined1)(uVar2 >> 8);
      if (DAT_110706 <= (byte)uVar4) break;
      uVar2 = uVar4 - 0x8fe;
      cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000);
      if (cVar1 != '\0') {
        cVar1 = cVar1 + -1;
        if (cVar1 == '\0') {
          (&os_alarm_l2_cnt)[uVar4] = 0;
          uVar2 = os_far_call();
        }
        else {
          (&os_alarm_l2_cnt)[uVar4] = cVar1;
          uVar2 = uVar4;
        }
      }
      uVar4 = (ushort)(byte)((byte)uVar4 + 1);
    }
  }
  cVar1 = os_presc_1s;
  os_presc_1s = cVar1 + -1;
  cVar1 = os_presc_1s;
  uVar2 = CONCAT11(uVar3,cVar1);
  if (cVar1 == '\0') {
    os_presc_1s = 0xfa;
    uVar2 = os_presc_1s();
    for (uVar4 = 0; (byte)uVar4 < DAT_11070c; uVar4 = (ushort)(byte)((byte)uVar4 + 1)) {
      uVar2 = uVar4 - 0x8fc;
      cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000);
      if (cVar1 != '\0') {
        cVar1 = cVar1 + -1;
        if (cVar1 == '\0') {
          (&os_alarm_l3_cnt)[uVar4] = 0;
          uVar2 = os_far_call();
        }
        else {
          (&os_alarm_l3_cnt)[uVar4] = cVar1;
          uVar2 = uVar4;
        }
      }
    }
  }
  return uVar2;
}



//////// os_tick_alarms @ 1182a8  size 306
// callers: 

/* [high/os] alarm counter levels 0..3 (body of os_tick) */

ushort os_tick_alarms(void)

{
  char cVar1;
  undefined1 uVar3;
  ushort uVar2;
  byte unaff_RL7;
  ushort uVar4;
  
  do {
    uVar2 = unaff_RL7 - 0x903;
    cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000);
    if (cVar1 != '\0') {
      cVar1 = cVar1 + -1;
      if (cVar1 == '\0') {
        (&os_alarm_100ms_cnt)[unaff_RL7] = 0;
        uVar2 = os_far_call();
      }
      else {
        uVar2 = (ushort)unaff_RL7;
        (&os_alarm_100ms_cnt)[uVar2] = cVar1;
      }
    }
    unaff_RL7 = unaff_RL7 + 1;
  } while (unaff_RL7 < DAT_1106ea);
  cVar1 = os_presc_8ms;
  os_presc_8ms = cVar1 + -1;
  cVar1 = os_presc_8ms;
  uVar3 = (undefined1)(uVar2 >> 8);
  if (cVar1 == '\0') {
    os_presc_8ms = 2;
    uVar2 = os_presc_8ms();
    uVar4 = 0;
    while( true ) {
      uVar3 = (undefined1)(uVar2 >> 8);
      if (DAT_1106fc <= (byte)uVar4) break;
      uVar2 = uVar4 - 0x902;
      cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000);
      if (cVar1 != '\0') {
        cVar1 = cVar1 + -1;
        if (cVar1 == '\0') {
          (&os_alarm_l1_cnt)[uVar4] = 0;
          uVar2 = os_far_call();
        }
        else {
          (&os_alarm_l1_cnt)[uVar4] = cVar1;
          uVar2 = uVar4;
        }
      }
      uVar4 = (ushort)(byte)((byte)uVar4 + 1);
    }
  }
  cVar1 = os_presc_128ms;
  os_presc_128ms = cVar1 + -1;
  cVar1 = os_presc_128ms;
  if (cVar1 == '\0') {
    os_presc_128ms = 0x20;
    uVar2 = os_presc_128ms();
    uVar4 = 0;
    while( true ) {
      uVar3 = (undefined1)(uVar2 >> 8);
      if (DAT_110706 <= (byte)uVar4) break;
      uVar2 = uVar4 - 0x8fe;
      cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000);
      if (cVar1 != '\0') {
        cVar1 = cVar1 + -1;
        if (cVar1 == '\0') {
          (&os_alarm_l2_cnt)[uVar4] = 0;
          uVar2 = os_far_call();
        }
        else {
          (&os_alarm_l2_cnt)[uVar4] = cVar1;
          uVar2 = uVar4;
        }
      }
      uVar4 = (ushort)(byte)((byte)uVar4 + 1);
    }
  }
  cVar1 = os_presc_1s;
  os_presc_1s = cVar1 + -1;
  cVar1 = os_presc_1s;
  uVar2 = CONCAT11(uVar3,cVar1);
  if (cVar1 == '\0') {
    os_presc_1s = 0xfa;
    uVar2 = os_presc_1s();
    for (uVar4 = 0; (byte)uVar4 < DAT_11070c; uVar4 = (ushort)(byte)((byte)uVar4 + 1)) {
      uVar2 = uVar4 - 0x8fc;
      cVar1 = *(char *)((uint3)(uVar2 & 0x3fff) + 0x108000);
      if (cVar1 != '\0') {
        cVar1 = cVar1 + -1;
        if (cVar1 == '\0') {
          (&os_alarm_l3_cnt)[uVar4] = 0;
          uVar2 = os_far_call();
        }
        else {
          (&os_alarm_l3_cnt)[uVar4] = cVar1;
          uVar2 = uVar4;
        }
      }
    }
  }
  return uVar2;
}



//////// os_post_job_a @ 1183da  size 44
// callers: 

/* [high/os] post job id r12 to queue A (1 slot) */

void os_post_job_a(undefined1 param_1)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar2 = os_qa_wr;
  (&os_qa_buf)[bVar2] = param_1;
  os_qa_wr = 0;
  cVar1 = os_qa_rd;
  if (cVar1 == '\0') {
    uVar3 = os_flags;
    os_flags = uVar3 | 0x200;
    os_qa_rd = 0;
  }
  return;
}



//////// os_post_job_b @ 118406  size 44
// callers: 

/* [high/os] post job id r12 to queue B (8 slots) */

void os_post_job_b(undefined1 param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  bVar1 = os_qb_wr;
  (&os_qb_buf)[bVar1] = param_1;
  cVar3 = os_qb_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qb_wr = bVar1;
  bVar2 = os_qb_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x400;
    cVar3 = os_qb_rd;
    os_qb_rd = cVar3 + 1U & 7;
  }
  return;
}



//////// os_post_job_c @ 118432  size 44
// callers: 

/* [high/os] post job id r12 to queue C (8 slots) */

void os_post_job_c(undefined1 param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  
  bVar1 = os_qc_wr;
  (&os_qc_buf)[bVar1] = param_1;
  cVar3 = os_qc_wr;
  bVar1 = cVar3 + 1U & 7;
  os_qc_wr = bVar1;
  bVar2 = os_qc_rd;
  if (bVar1 == bVar2) {
    uVar4 = os_flags;
    os_flags = uVar4 | 0x800;
    cVar3 = os_qc_rd;
    os_qc_rd = cVar3 + 1U & 7;
  }
  return;
}



//////// os_scheduler_loop @ 11845e  size 16
// callers: 118576

/* [high/os] idle loop: tick -> priority tasks (PRIOR on FD00) -> job queues A/B/C -> boot bg
   service */

void os_scheduler_loop(void)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  
  do {
    do {
      uVar3 = os_flags;
      if ((uVar3 & 0x100) != 0) {
        uVar3 = os_flags;
        os_flags = uVar3 & 0xfeff;
        os_tick();
      }
      while (sVar4 = os_task_pending, sVar4 != 0) {
        sVar5 = 0;
        if (sVar4 != 0) {
          sVar5 = LZCOUNT(sVar4);
        }
        uVar3 = os_task_pending;
        os_task_pending = uVar3 & *(ushort *)((uint3)(ushort)(sVar5 << 1) + 0x11074e);
        os_far_call();
        uVar3 = os_flags;
        if ((uVar3 & 0x100) != 0) {
          uVar3 = os_flags;
          os_flags = uVar3 & 0xfeff;
          os_tick();
        }
      }
      cVar1 = os_qa_rd;
      cVar2 = os_qa_wr;
      if (cVar1 == cVar2) {
        cVar1 = os_qb_rd;
        cVar2 = os_qb_wr;
        if (cVar1 == cVar2) {
          cVar1 = os_qc_rd;
          cVar2 = os_qc_wr;
          if (cVar1 == cVar2) {
            os_idle_hook();
          }
          else {
            os_qc_rd = cVar1 + 1U & 7;
            os_far_call();
          }
        }
        else {
          os_qb_rd = cVar1 + 1U & 7;
          os_far_call();
        }
      }
      else {
        os_qa_rd = 0;
        os_far_call();
      }
      sVar4 = os_task_pending;
    } while ((sVar4 != 0) || (uVar3 = os_flags, (uVar3 & 0x100) != 0));
    cVar1 = os_qa_rd;
    cVar2 = os_qa_wr;
    if (cVar1 == cVar2) {
      cVar1 = os_qb_rd;
      cVar2 = os_qb_wr;
      if (cVar1 == cVar2) {
        cVar1 = os_qc_rd;
        cVar2 = os_qc_wr;
        if (cVar1 == cVar2) {
          os_far_call();
        }
      }
    }
  } while( true );
}



//////// os_dispatch @ 11846e  size 242
// callers: 

/* [high/os] dispatch part of scheduler loop (continuation of 0x11845E) */

void os_dispatch(void)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  short unaff_r9;
  
  do {
    sVar4 = 0;
    if (unaff_r9 != 0) {
      sVar4 = LZCOUNT(unaff_r9);
    }
    uVar3 = os_task_pending;
    os_task_pending = uVar3 & *(ushort *)((uint3)(ushort)(sVar4 << 1) + 0x11074e);
    os_far_call();
    uVar3 = os_flags;
    if ((uVar3 & 0x100) != 0) {
      uVar3 = os_flags;
      os_flags = uVar3 & 0xfeff;
      os_tick();
    }
    while (unaff_r9 = os_task_pending, unaff_r9 == 0) {
      cVar1 = os_qa_rd;
      cVar2 = os_qa_wr;
      if (cVar1 == cVar2) {
        cVar1 = os_qb_rd;
        cVar2 = os_qb_wr;
        if (cVar1 == cVar2) {
          cVar1 = os_qc_rd;
          cVar2 = os_qc_wr;
          if (cVar1 == cVar2) {
            os_idle_hook();
          }
          else {
            os_qc_rd = cVar1 + 1U & 7;
            os_far_call();
          }
        }
        else {
          os_qb_rd = cVar1 + 1U & 7;
          os_far_call();
        }
      }
      else {
        os_qa_rd = 0;
        os_far_call();
      }
      sVar4 = os_task_pending;
      if ((sVar4 == 0) && (uVar3 = os_flags, (uVar3 & 0x100) == 0)) {
        cVar1 = os_qa_rd;
        cVar2 = os_qa_wr;
        if (cVar1 == cVar2) {
          cVar1 = os_qb_rd;
          cVar2 = os_qb_wr;
          if (cVar1 == cVar2) {
            cVar1 = os_qc_rd;
            cVar2 = os_qc_wr;
            if (cVar1 == cVar2) {
              os_far_call();
            }
          }
        }
      }
      uVar3 = os_flags;
      if ((uVar3 & 0x100) != 0) {
        uVar3 = os_flags;
        os_flags = uVar3 & 0xfeff;
        os_tick();
      }
    }
  } while( true );
}



//////// os_idle_boot_tp_poll @ 118560  size 20
// callers: 

/* [high/q_os_rest] [high/os] idle-loop tail: with no task/tick pending and queues A/B/C empty,
   far-calls page-0 service [0x206]=tp_state_machine 0x2810 (deep-idle K-line/transport-protocol
   poll) */

void os_idle_boot_tp_poll(void)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  
  do {
    os_far_call();
    do {
      do {
        do {
          do {
            uVar3 = os_flags;
            if ((uVar3 & 0x100) != 0) {
              uVar3 = os_flags;
              os_flags = uVar3 & 0xfeff;
              os_tick();
            }
            while (sVar4 = os_task_pending, sVar4 != 0) {
              sVar5 = 0;
              if (sVar4 != 0) {
                sVar5 = LZCOUNT(sVar4);
              }
              uVar3 = os_task_pending;
              os_task_pending = uVar3 & *(ushort *)((uint3)(ushort)(sVar5 << 1) + 0x11074e);
              os_far_call();
              uVar3 = os_flags;
              if ((uVar3 & 0x100) != 0) {
                uVar3 = os_flags;
                os_flags = uVar3 & 0xfeff;
                os_tick();
              }
            }
            cVar1 = os_qa_rd;
            cVar2 = os_qa_wr;
            if (cVar1 == cVar2) {
              cVar1 = os_qb_rd;
              cVar2 = os_qb_wr;
              if (cVar1 == cVar2) {
                cVar1 = os_qc_rd;
                cVar2 = os_qc_wr;
                if (cVar1 == cVar2) {
                  os_idle_hook();
                }
                else {
                  os_qc_rd = cVar1 + 1U & 7;
                  os_far_call();
                }
              }
              else {
                os_qb_rd = cVar1 + 1U & 7;
                os_far_call();
              }
            }
            else {
              os_qa_rd = 0;
              os_far_call();
            }
            sVar4 = os_task_pending;
          } while ((sVar4 != 0) || (uVar3 = os_flags, (uVar3 & 0x100) != 0));
          cVar1 = os_qa_rd;
          cVar2 = os_qa_wr;
        } while (cVar1 != cVar2);
        cVar1 = os_qb_rd;
        cVar2 = os_qb_wr;
      } while (cVar1 != cVar2);
      cVar1 = os_qc_rd;
      cVar2 = os_qc_wr;
    } while (cVar1 != cVar2);
  } while( true );
}



//////// os_stub_ret2 @ 118574  size 2
// callers: 

/* [high/b11] [high/os] empty return stub (no callers) */

void os_stub_ret2(void)

{
  return;
}



//////// init_main @ 118576  size 174
// callers: 

/* [high/os] application init: HW drivers, NV restore, alarms, then scheduler loop */

void init_main(void)

{
  ushort uVar1;
  
  uVar1 = os_flags;
  os_flags = uVar1 | 0x1000;
  hw_init_capcom_timers();
  hw_init_os_tick_cc26();
  hw_init_adc_pec();
  hw_init_ssc();
  hw_init_ssc_cs();
  uVar1 = PSW;
  PSW = uVar1 | 0x800;
  hw_init_ports();
  init_wait_supply();
  hw_outputs_off_cc11_14();
  can_init();
  init_supply_debounce();
  init_adc_minmax();
  os_stub();
  hw_init_cc27_sampler();
  io_debounce_p2_inputs();
  init_probe_cc15_input();
  os_far_call();
  if (os_cal_programmed_word == -1) {
    uVar1 = os_flags;
    os_flags = uVar1 & 0xdfff;
  }
  else {
    uVar1 = os_flags;
    os_flags = uVar1 | 0x2000;
  }
  init_engine_sw();
  os_reset_reason_update();
  hw_ign_outputs_off(0x80);
  hw_init_cc0_output();
  sync_phase_tooth_threshold = os_cal_025e_copy;
  crank_init();
  hw_init_cc6_capture();
  hw_init_cc7_capture();
  hw_init_pwm0();
  hw_init_cc28_output();
  hw_init_spi_inputs();
  init_vbat_params();
  os_init_prescalers();
  uVar1 = os_flags;
  os_flags = uVar1 | 0x4000;
  uVar1 = os_flags;
  os_flags = uVar1 & 0xfeff;
  do {
    uVar1 = os_flags;
  } while ((uVar1 & 0x100) == 0);
  os_scheduler_loop();
  return;
}



//////// hw_outputs_safe_state @ 118624  size 116
// callers: 

/* [med/os] all outputs off/safe (called by boot before reprogramming, table 0x110472) */

void hw_outputs_safe_state(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  short sVar4;
  
  hw_outputs_off_cc11_14();
  hw_ign_outputs_init();
  crank_stop();
  hw_pwm0_off();
  hw_cc0_output_off();
  hw_cc19_int_disable();
  hw_cc28_irq_disable();
  sVar3 = T1;
  do {
    sVar4 = T1;
  } while ((ushort)(sVar4 - sVar3) < 0x177);
  hw_init_ports();
  sVar3 = T1;
  do {
    uVar1 = ssc_req_mask;
    if ((uVar1 & 0x1000) == 0) break;
    sVar4 = T1;
  } while ((ushort)(sVar4 - sVar3) < 0x177);
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xdfff;
  uVar1 = out_diag_state_b;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = out_driver_image;
    out_driver_image = uVar1 & 0xf7ff;
  }
  uVar2 = out_driver_image;
  hw_spi_out_build(uVar2);
  sVar3 = T1;
  do {
    uVar1 = ssc_req_mask;
    if ((uVar1 & 0x1000) == 0) break;
    sVar4 = T1;
  } while ((ushort)(sVar4 - sVar3) < 0x177);
  uVar1 = PSW;
  PSW = uVar1 & 0xf7ff;
  nv_clear_e780();
  return;
}



//////// hw_outputs_off_powerdown @ 118698  size 118
// callers: 12ae62

/* [med/os] outputs off with WDT 82 ms (power down) */

void hw_outputs_off_powerdown(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  short sVar4;
  
  WDTCON = 0xd801;
  __service_watchdog();
  hw_outputs_off_cc11_14();
  hw_ign_outputs_init();
  crank_stop();
  hw_pwm0_off();
  hw_cc0_output_off();
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xdfff;
  uVar1 = out_diag_state_b;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = out_driver_image;
    out_driver_image = uVar1 & 0xf7ff;
  }
  uVar1 = out_diag_state_b;
  out_diag_state_b = uVar1 & 0xf7ff;
  uVar1 = out_diag_state_b;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = out_driver_image;
    out_driver_image = uVar1 & 0xefff;
  }
  sVar3 = T1;
  do {
    sVar4 = T1;
    if (0x176 < (ushort)(sVar4 - sVar3)) break;
    uVar1 = ssc_req_mask;
  } while ((uVar1 & 0x1000) != 0);
  uVar2 = out_driver_image;
  hw_spi_out_refresh(uVar2);
  sVar3 = T1;
  do {
    sVar4 = T1;
    if (0x176 < (ushort)(sVar4 - sVar3)) {
      return;
    }
    uVar1 = ssc_req_mask;
  } while ((uVar1 & 0x1000) != 0);
  return;
}



//////// out_driver_reinit_request @ 11870e  size 8
// callers: 13d980

/* [med/b11] [med/out] re-init ignition outputs (117d78) and set out_driver_flags.0 = SPI driver
   re-init pending */

void out_driver_reinit_request(void)

{
  ushort uVar1;
  
  hw_ign_outputs_init();
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 | 1;
  return;
}



//////// out_driver_reinit_sync @ 118716  size 14
// callers: 13d980

/* [med/b11] [med/out] when out_driver_flags.0 set and crank synced (sync_status.9), set os_flags.15
   and clear out_driver_flags.0 */

void out_driver_reinit_sync(void)

{
  ushort uVar1;
  
  uVar1 = ssc_state_flags;
  if (((uVar1 & 1) != 0) && (uVar1 = sync_status, (uVar1 & 0x200) != 0)) {
    uVar1 = os_flags;
    os_flags = uVar1 | 0x8000;
    uVar1 = ssc_state_flags;
    ssc_state_flags = uVar1 & 0xfffe;
  }
  return;
}



//////// out_spi_refresh_4ms @ 118724  size 84
// callers: 13dc66

/* [med/b11] [med/out] 4 ms SPI low-side driver refresh: build status (11878c), build command/fault
   image (11883e), send out_driver_image (117b32), trap 0x62; manages out_driver_flags and refresh
   counter 0xF752 */

void out_spi_refresh_4ms(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  out_diag_build_cmd();
  cVar1 = out_spi_refresh_cnt;
  if (((cVar1 == '\0') || (uVar2 = ssc_state_flags, (uVar2 & 0x1000) != 0)) ||
     (uVar2 = ssc_state_flags, (uVar2 & 0x80) != 0)) {
    uVar2 = ssc_state_flags;
    if ((uVar2 & 0x1000) == 0) {
      uVar2 = ssc_state_flags;
      if ((uVar2 & 0x80) == 0) {
        uVar2 = ssc_state_flags;
        ssc_state_flags = uVar2 | 0x1000;
        uVar2 = ssc_state_flags;
        ssc_state_flags = uVar2 | 0x2000;
      }
      else {
        uVar2 = ssc_state_flags;
        ssc_state_flags = uVar2 & 0xdfff;
      }
    }
    else {
      uVar2 = ssc_state_flags;
      if ((uVar2 & 0x80) == 0) {
        uVar2 = ssc_state_flags;
        ssc_state_flags = uVar2 | 0x2000;
      }
    }
    __atomic(1);
    uVar2 = S0TIC;
    S0TIC = uVar2 & 0xff3f | 0xc0;
    cVar1 = out_spi_refresh_cnt;
    if (cVar1 == '\0') {
      out_spi_refresh_cnt = 0x21;
    }
  }
  cVar1 = out_spi_refresh_cnt;
  out_spi_refresh_cnt = cVar1 + -1;
  out_diag_fault_debounce();
  uVar3 = out_driver_image;
  hw_spi_out_refresh(uVar3);
  isr_vec62_trap_spi_diag_debounce();
  return;
}



//////// hw_init_spi_inputs @ 118778  size 20
// callers: 118576

/* [low/os] SPI diag state init, trap 0x60 (CC22 sequencer) */

void hw_init_spi_inputs(void)

{
  ushort uVar1;
  
  hw_spi_diag_reset();
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 & 0xefff;
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 & 0xdfff;
  out_spi_refresh_cnt = 0x21;
  isr_vec60_trap_cc22_seq_start();
  return;
}



//////// out_diag_build_cmd @ 11878c  size 178
// callers: 118724

/* [med/b12] build SPI output-driver diagnostic/enable word 0xF8EA from channel readback status
   F8F6/F8FA/F8FE/F902 and flags FD5C */

short out_diag_build_cmd(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  
  uVar1 = key_volt_hist_hi;
  if ((uVar1 & 0xff) == 0xff) {
    uVar1 = DAT_00f8fa;
    if ((uVar1 & 0xff) == 0xff) {
      uVar1 = out_diag_enable_mask;
      out_diag_enable_mask = uVar1 | 0x2ea;
    }
    else {
      uVar1 = out_diag_enable_mask;
      out_diag_enable_mask = uVar1 & 0xff95 | 0x280;
    }
  }
  else {
    uVar1 = out_diag_enable_mask;
    out_diag_enable_mask = uVar1 & 0xfd15;
  }
  uVar1 = DAT_00f8fe;
  sVar4 = -(ushort)((uVar1 & 0xff) < 0xff);
  if (sVar4 == 0 && (uVar1 & 0xff) == 0xff) {
    uVar1 = DAT_00f902;
    sVar4 = -(ushort)((uVar1 & 0xff) < 0xff);
    if (sVar4 == 0 && (uVar1 & 0xff) == 0xff) {
      uVar1 = out_diag_enable_mask;
      out_diag_enable_mask = uVar1 | 0x7d55;
    }
    else {
      uVar1 = out_diag_enable_mask;
      out_diag_enable_mask = uVar1 & 0xd7aa | 0x5500;
      uVar2 = ssc_state_flags;
      if ((uVar2 & 0x200) != 0) {
        out_diag_enable_mask = uVar1 & 0x82aa;
      }
    }
  }
  else {
    uVar1 = out_diag_enable_mask;
    out_diag_enable_mask = uVar1 & 0x82aa;
  }
  uVar3 = ssc_state_flags;
  uVar1 = ssc_state_flags;
  uVar2 = ssc_state_flags;
  ssc_state_flags = uVar2 & 0xfdff | ((uVar1 & 0x800) >> 0xb) << 9;
  return sVar4;
}



//////// out_diag_fault_debounce @ 11883e  size 718
// callers: 118724

/* [med/b12] debounce SPI output-driver fault bits (readback F734-F737) and update fault latches
   F8DE/F8E0/F8EC via per-bit counters */

void out_diag_fault_debounce(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  char cVar11;
  byte bVar12;
  undefined1 uVar13;
  undefined1 uVar14;
  undefined1 uVar15;
  undefined1 uVar16;
  ushort uVar17;
  
  uVar1 = ssc_req_mask;
  if ((((uVar1 & 0x10) == 0) && (uVar1 = ssc_req_mask, (uVar1 & 0x1000) == 0)) &&
     (cVar11 = ssc_p62_state, cVar11 == -1)) {
    uVar1 = flags_fd6a;
    if ((uVar1 & 0x8000) == 0) {
      cVar11 = spi_diag_cnt1;
      if ((cVar11 == '\0') && (bVar12 = DAT_00f739, (bVar12 & 0xf0) != 0xf0)) {
        uVar1 = ssc_state_flags;
        ssc_state_flags = uVar1 | 4;
      }
    }
    else {
      bVar12 = DAT_00f738;
      if ((bVar12 & 0x20) == 0) {
        uVar1 = ssc_state_flags;
        ssc_state_flags = uVar1 | 8;
      }
    }
    uVar1 = ssc_state_flags;
    if ((uVar1 & 0x10) == 0) {
      uVar1 = ssc_state_flags;
      ssc_state_flags = uVar1 | 0x10;
    }
    else {
      uVar14 = DAT_00f735;
      uVar13 = DAT_00f734;
      uVar16 = DAT_00f737;
      uVar15 = DAT_00f736;
      uVar5 = (CONCAT11(uVar14,uVar13) & 0xaaaa) >> 1;
      uVar1 = CONCAT11(uVar14,uVar13) & 0x5555;
      uVar6 = (CONCAT11(uVar16,uVar15) & 0xaaaa) >> 1;
      uVar2 = CONCAT11(uVar16,uVar15) & 0x5555;
      uVar7 = ~uVar5;
      uVar8 = ~uVar1;
      uVar9 = ~uVar6;
      uVar10 = ~uVar2;
      uVar3 = uVar7 & uVar8 & 0x5555;
      uVar4 = (uVar9 & uVar10 & 0x5555) << 1;
      uVar17 = uVar3 | uVar4;
      if ((uVar4 & 0x200) == 0) {
        out_diag_debounce_cnt = 0;
      }
      else {
        bVar12 = out_diag_debounce_cnt;
        if (bVar12 < 2) {
          uVar17 = uVar3 | uVar4 & 0xfdff;
          out_diag_debounce_cnt = bVar12 + 1;
        }
      }
      uVar3 = DAT_00f8dc;
      uVar4 = out_diag_enable_mask;
      DAT_00f8dc = (uVar3 | uVar17) & uVar4;
      uVar3 = DAT_00f8da;
      DAT_00f8da = uVar3 | uVar5 & uVar8 | (uVar6 & uVar10) << 1;
      uVar4 = DAT_00f8e6;
      uVar5 = out_diag_enable_mask;
      uVar3 = DAT_00f8da;
      uVar17 = DAT_00f8dc;
      uVar1 = (uVar7 & uVar1 | uVar4 | (uVar9 & uVar2) << 1) & uVar5 & ~(uVar3 | uVar17);
      DAT_00f8e6 = uVar1;
      cVar11 = spi_out_f72c;
      if (cVar11 != '\0') {
        spi_out_f72c = cVar11 + -1;
        DAT_00f8e6 = uVar1 & 0xff7f;
      }
      cVar11 = spi_out_f72d;
      if (cVar11 != '\0') {
        spi_out_f72d = cVar11 + -1;
        uVar1 = DAT_00f8e6;
        DAT_00f8e6 = uVar1 & 0xfdff;
      }
      uVar1 = DAT_00f8e6;
      if ((uVar1 & 0x200) == 0) {
        DAT_00f72e = 0;
      }
      else {
        bVar12 = DAT_00f72e;
        if (bVar12 < 2) {
          uVar1 = DAT_00f8e6;
          DAT_00f8e6 = uVar1 & 0xfdff;
          cVar11 = DAT_00f72e;
          DAT_00f72e = cVar11 + '\x01';
        }
      }
      uVar1 = DAT_00f8e6;
      uVar2 = spi_driver_status;
      if ((uVar1 & uVar2 & 0x400) == 0) {
        uVar1 = DAT_00f8e6;
        if ((uVar1 & 0x400) == 0) {
          DAT_00f751 = 0;
        }
        cVar11 = DAT_00f751;
        if (cVar11 == '\0') {
          uVar1 = spi_driver_status;
          spi_driver_status = uVar1 | 0x400;
        }
        else {
          cVar11 = DAT_00f751;
          DAT_00f751 = cVar11 + -1;
        }
      }
      else {
        DAT_00f751 = 0x7e;
        uVar1 = spi_driver_status;
        spi_driver_status = uVar1 & 0xfbff;
      }
      uVar1 = DAT_00f8e6;
      uVar2 = spi_driver_status;
      if ((uVar1 & uVar2 & 0x4000) == 0) {
        uVar1 = DAT_00f8e6;
        if ((uVar1 & 0x4000) == 0) {
          DAT_00f750 = 0;
        }
        cVar11 = DAT_00f750;
        if (cVar11 == '\0') {
          uVar1 = spi_driver_status;
          spi_driver_status = uVar1 | 0x4000;
        }
        else {
          cVar11 = DAT_00f750;
          DAT_00f750 = cVar11 + -1;
        }
      }
      else {
        DAT_00f750 = 0x7e;
        uVar1 = spi_driver_status;
        spi_driver_status = uVar1 & 0xbfff;
      }
      uVar1 = DAT_00f8e6;
      uVar2 = spi_driver_status;
      if ((uVar1 & uVar2 & 0x1000) == 0) {
        uVar1 = DAT_00f8e6;
        if ((uVar1 & 0x1000) == 0) {
          DAT_00f74f = 0;
        }
        cVar11 = DAT_00f74f;
        if (cVar11 == '\0') {
          uVar1 = spi_driver_status;
          spi_driver_status = uVar1 | 0x1000;
        }
        else {
          cVar11 = DAT_00f74f;
          DAT_00f74f = cVar11 + -1;
        }
      }
      else {
        DAT_00f74f = 0x7e;
        uVar1 = spi_driver_status;
        spi_driver_status = uVar1 & 0xefff;
      }
      uVar1 = DAT_00f8e6;
      uVar2 = spi_driver_status;
      if ((uVar1 & uVar2 & 0x100) == 0) {
        uVar1 = DAT_00f8e6;
        if ((uVar1 & 0x100) == 0) {
          DAT_00f74e = 0;
        }
        cVar11 = DAT_00f74e;
        if (cVar11 == '\0') {
          uVar1 = spi_driver_status;
          spi_driver_status = uVar1 | 0x100;
        }
        else {
          cVar11 = DAT_00f74e;
          DAT_00f74e = cVar11 + -1;
        }
      }
      else {
        DAT_00f74e = 0x7e;
        uVar1 = spi_driver_status;
        spi_driver_status = uVar1 & 0xfeff;
      }
      uVar2 = DAT_00f8e6;
      uVar4 = spi_driver_status;
      uVar1 = DAT_00f8de;
      DAT_00f8de = uVar1 | uVar2 & uVar4;
      uVar2 = spi_driver_status;
      uVar1 = DAT_00f8e6;
      DAT_00f8e6 = uVar1 & ~uVar2;
      uVar1 = spi_driver_status;
      spi_driver_status = uVar1 & 0xffaa;
      uVar1 = DAT_00f8da;
      uVar2 = out_diag_active;
      out_diag_active = uVar2 | uVar1;
      uVar1 = DAT_00f8de;
      out_driver_status_raw = uVar1 | uVar3 | uVar17;
    }
  }
  else {
    uVar1 = ssc_state_flags;
    ssc_state_flags = uVar1 & 0xffef;
    uVar1 = ssc_state_flags;
    ssc_state_flags = uVar1 | 4;
    uVar1 = ssc_req_mask;
    ssc_req_mask = uVar1 & 0xffef;
  }
  return;
}



//////// hw_spi_diag_reset @ 118b0c  size 64
// callers: 118778

/* [low/b12] clear SPI driver diagnostic RAM 0xF8DA..0xF8EC and resend output image */

void hw_spi_diag_reset(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = ssc_state_flags;
  ssc_state_flags = uVar1 & 0xffef;
  DAT_00f8dc = 0;
  DAT_00f8da = 0;
  DAT_00f8de = 0;
  DAT_00f8e6 = 0;
  out_diag_active = 0;
  out_driver_status_raw = 0;
  out_driver_status_deb = 0;
  out_diag_enable_mask = 0;
  spi_driver_status = 0xffaa;
  DAT_00f72e = 0;
  out_diag_debounce_cnt = 0;
  ssc_p62_state = 0xff;
  uVar2 = out_driver_image;
  hw_spi_out_refresh(uVar2);
  return;
}



//////// hw_init_pwm0 @ 118b4c  size 36
// callers: 13dc1e 118576

/* [med/b12] PWM channel 0 on P7.0 init */

void hw_init_pwm0(void)

{
  ushort uVar1;
  
  uVar1 = P7;
  P7 = uVar1 | 1;
  uVar1 = ODP7;
  ODP7 = uVar1 & 0xfffe;
  uVar1 = DP7;
  DP7 = uVar1 | 1;
  PW0 = 0xffff;
  PT0 = 0;
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 | 0x11;
  uVar1 = PWMCON1;
  PWMCON1 = uVar1 | 1;
  PWMIC = 0xce;
  return;
}



//////// hw_pwm0_off @ 118b70  size 18
// callers: 13dc50 118624 118698

/* [med/b12] stop PWM0, P7.0 high, PWMIC IE off */

void hw_pwm0_off(void)

{
  ushort uVar1;
  
  uVar1 = PWMCON0;
  PWMCON0 = uVar1 & 0xeefe;
  uVar1 = PWMCON1;
  PWMCON1 = uVar1 & 0xffee;
  uVar1 = P7;
  P7 = uVar1 | 1;
  uVar1 = PWMIC;
  PWMIC = uVar1 & 0xffbf;
  return;
}



//////// hw_init_cc28_output @ 118b82  size 44
// callers: 118576

/* [med/b12] P7.4 CC28 compare mode 2 on T8, CC28IC IE */

void hw_init_cc28_output(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = P7;
  P7 = uVar2 & 0xffef;
  uVar2 = ODP7;
  ODP7 = uVar2 & 0xffef;
  uVar2 = DP7;
  DP7 = uVar2 | 0x10;
  uVar2 = flags_fd6a;
  flags_fd6a = uVar2 | 0x800;
  __atomic(1);
  uVar2 = CCM7;
  CCM7 = uVar2 & 0xfff0;
  sVar1 = T8;
  CC28 = sVar1 + 0xfa;
  CC28IC = 4;
  uVar2 = CCM7;
  CCM7 = uVar2 & 0xfff0 | 0xe;
  uVar2 = CC28IC;
  CC28IC = uVar2 | 0x40;
  return;
}



//////// hw_cc28_int_disable @ 118bae  size 6
// callers: 12b3ce 12b6b2

/* [high/b12] clear CC28IC interrupt-enable (bit 0x40) */

void hw_cc28_int_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC28IC;
  CC28IC = uVar1 & 0xffbf;
  return;
}



//////// hw_init_cc0_output @ 118bb4  size 22
// callers: 118576

/* [med/b12] P2.0 CC0 output init (IE off) */

void hw_init_cc0_output(void)

{
  ushort uVar1;
  
  uVar1 = P2;
  P2 = uVar1 & 0xfffe;
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xfffe;
  uVar1 = DP2;
  DP2 = uVar1 | 1;
  CC0IC = 0x19;
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xffbf;
  uVar1 = CCM0;
  CCM0 = uVar1 & 0xfff0;
  uVar1 = P2;
  P2 = uVar1 & 0xfffe;
  return;
}



//////// hw_cc0_output_off @ 118bca  size 10
// callers: 13dc08 118624 118698 13dd22

/* [med/b12] CC0 int off, mode 0, P2.0 low */

void hw_cc0_output_off(void)

{
  ushort uVar1;
  
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xffbf;
  uVar1 = CCM0;
  CCM0 = uVar1 & 0xfff0;
  uVar1 = P2;
  P2 = uVar1 & 0xfffe;
  return;
}



//////// knk_window_to_ticks @ 118bd4  size 48
// callers: 12e90c 12ed84

/* [high/b12] F8B6/F8B8 = deg*16/6 knock window start/end in ticks */

ushort knk_window_to_ticks(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  knk_window_start_ticks = ((param_1 & 0xff) << 4) / 6;
  uVar1 = (((param_1 & 0xff) + (param_2 & 0xff)) * 0x10) / 6;
  knk_window_end_ticks = uVar1;
  return uVar1;
}



//////// init_probe_cc15_input @ 118c04  size 208
// callers: 118576

/* [low/b12] measure CC15/P2.15 edge period at start, sets FD06.10 */

void init_probe_cc15_input(void)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  uVar2 = CCM3;
  CCM3 = uVar2 & 0xfff | 0x9000;
  sVar3 = T1;
  do {
    sVar4 = T1;
    if (0x5dc < (ushort)(sVar4 - sVar3)) break;
    uVar2 = CC15IC;
  } while ((uVar2 & 0x80) == 0);
  uVar2 = CC15IC;
  if ((uVar2 & 0x80) != 0) {
    sVar4 = CC15;
    uVar2 = CC15IC;
    CC15IC = uVar2 & 0xff7f;
    sVar3 = T1;
    do {
      sVar5 = T1;
      if (0x5dc < (ushort)(sVar5 - sVar3)) break;
      uVar2 = CC15IC;
    } while ((uVar2 & 0x80) == 0);
    uVar2 = CC15IC;
    if ((uVar2 & 0x80) != 0) {
      sVar3 = CC15;
      bVar1 = 499 < (ushort)(sVar4 - sVar3);
      sVar3 = CC15;
      uVar2 = CC15IC;
      CC15IC = uVar2 & 0xff7f;
      if (bVar1) {
        sVar4 = T1;
        do {
          sVar5 = T1;
          if (500 < (ushort)(sVar5 - sVar4)) break;
          uVar2 = CC15IC;
        } while ((uVar2 & 0x80) == 0);
      }
      else {
        sVar4 = T1;
        do {
          sVar5 = T1;
          if (0x5dc < (ushort)(sVar5 - sVar4)) break;
          uVar2 = CC15IC;
        } while ((uVar2 & 0x80) == 0);
      }
      uVar2 = CC15IC;
      if ((uVar2 & 0x80) != 0) {
        sVar4 = CC15;
        uVar2 = CC15IC;
        CC15IC = uVar2 & 0xff7f;
        if (499 < (ushort)(sVar3 - sVar4) || bVar1) {
          sVar3 = T1;
          do {
            sVar4 = T1;
            if (500 < (ushort)(sVar4 - sVar3)) break;
            uVar2 = CC15IC;
          } while ((uVar2 & 0x80) == 0);
        }
        else {
          sVar3 = T1;
          do {
            sVar4 = T1;
            if (0x5dc < (ushort)(sVar4 - sVar3)) break;
            uVar2 = CC15IC;
          } while ((uVar2 & 0x80) == 0);
        }
        uVar2 = CC15IC;
        if ((uVar2 & 0x80) != 0) {
          uVar2 = boot_mode_bits;
          boot_mode_bits = uVar2 | 0x400;
        }
      }
    }
  }
  return;
}



//////// hw_init_ssc_cs @ 118cd4  size 30
// callers: 118576

/* [med/b12] P6.5 SPI chip-select output, kicks SSC TX interrupt */

void hw_init_ssc_cs(void)

{
  ushort uVar1;
  
  uVar1 = P6;
  P6 = uVar1 | 0x20;
  uVar1 = DP6;
  DP6 = uVar1 | 0x20;
  uVar1 = ODP6;
  ODP6 = uVar1 & 0xffdf;
  ssc_p65_tx = 0;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 & 0xffdf;
  uVar1 = ssc_req_mask;
  ssc_req_mask = uVar1 | 0x2000;
  uVar1 = ssc_state_flags;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  return;
}



//////// idle_stepper_reset_params @ 118cf2  size 128
// callers: 13dbda 12cb58

/* [med/b12] reset idle stepper to 0xCC (204) and reload step current/period cal params (0x2F6E..) +
   filtered Vbat; critical section FD56.15 */

void idle_stepper_reset_params(void)

{
  undefined1 uVar1;
  short sVar2;
  ushort uVar3;
  
  uVar3 = flags_fd56;
  flags_fd56 = uVar3 | 0x800;
  uVar3 = flags_fd56;
  flags_fd56 = uVar3 | 0x80;
  idle_stepper_pos = 0xcc;
  lib_store_triple_b(0xe786,0xe787,0xe788,0xcc);
  idle_stepper_aux = DAT_10af8d;
  uVar1 = idle_stepper_pos;
  idle_stepper_target = uVar1;
  uVar1 = idle_stepper_pos;
  DAT_00f6e1 = uVar1;
  DAT_00f882 = DAT_10af74;
  DAT_00f884 = DAT_10af76;
  DAT_00f886 = DAT_10af7c;
  DAT_00f87c = DAT_10af6e;
  DAT_00f87e = DAT_10af70;
  idle_stepper_step_interval = DAT_10af72;
  DAT_00f876 = 1;
  DAT_00f878 = 0;
  uVar3 = flags_fd56;
  flags_fd56 = uVar3 & 0x7fff;
  sVar2 = adc_batt_avg;
  DAT_00f87a = sVar2 << 6;
  return;
}



//////// nvm_check_restored_consistency @ 118d72  size 142
// callers: 13dbc6

/* [med/b12] validate triple-redundant stored blocks (E786/E78B/E78E) and NVM key-counter pair
   E789/E78A vs nvm_status_word; return !=0 and set USR0 if inconsistent */

ushort nvm_check_restored_consistency(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  lib_check_triple_b(0xe786,0xe787,0xe788);
  uVar3 = lib_axis_clip_flags;
  uVar5 = PSW;
  uVar4 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar4 & 0xf7ff | ((uVar5 & 0x40) >> 6) << 0xb;
  lib_check_triple_b(0xe78b,0xe78c,0xe78d);
  uVar3 = lib_axis_clip_flags;
  uVar3 = PSW;
  uVar3 = lib_axis_clip_flags;
  uVar5 = PSW;
  uVar4 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar4 & 0xf7ff | ((uVar5 & 4) >> 2) << 0xb;
  lib_check_triple_b(0xe78e,0xe78f,0xe790);
  uVar5 = PSW;
  uVar4 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar4 & 0xf7ff | ((uVar5 & 4) >> 2) << 0xb;
  uVar4 = lib_axis_clip_flags;
  bVar1 = DAT_00e789;
  uVar5 = nvm_status_word;
  if (bVar1 - 1 == (uVar5 & 1)) {
    bVar1 = DAT_00e789;
    bVar2 = DAT_00e78a;
    if (bVar1 + 1 == (ushort)bVar2) {
      bVar1 = DAT_00e78a;
      uVar5 = nvm_status_word;
      if (bVar1 - 2 == (uVar5 & 1)) {
        uVar5 = 0;
        goto LAB_118df2;
      }
    }
  }
  uVar5 = 1;
LAB_118df2:
  uVar5 = (uVar4 & 0x800) >> 0xb | uVar5;
  if (uVar5 == 0) {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
    return uVar5;
  }
  uVar4 = PSW;
  PSW = uVar4 | 0x40;
  return uVar5;
}



//////// hw_cc19_int_disable @ 118e00  size 6
// callers: 118624

/* [high/b12] clear CC19IC interrupt-enable (idle stepper step ISR) */

void hw_cc19_int_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC19IC;
  CC19IC = uVar1 & 0xffbf;
  return;
}



//////// init_vbat_params @ 118e06  size 178
// callers: 118576

/* [low/b12] copy idle-stepper/Vbat cal params 0x2F6E..0x2F8E, seed filtered supply 0xF87A, trap
   0x48 */

void init_vbat_params(void)

{
  undefined1 uVar1;
  short sVar2;
  ushort uVar3;
  
  uVar3 = flags_fd56;
  if ((uVar3 & 0x800) == 0) {
    idle_stepper_aux = DAT_10af8c;
  }
  else {
    uVar3 = flags_fd56;
    flags_fd56 = uVar3 | 0x80;
    idle_stepper_pos = 0xcc;
    idle_stepper_aux = DAT_10af8d;
  }
  uVar1 = idle_stepper_pos;
  idle_stepper_target = uVar1;
  uVar1 = idle_stepper_pos;
  DAT_00f6e1 = uVar1;
  DAT_00f882 = DAT_10af74;
  DAT_00f884 = DAT_10af76;
  DAT_00f886 = DAT_10af7c;
  DAT_00f888 = DAT_10af84;
  DAT_00f6db = DAT_10af8e;
  DAT_00f87c = DAT_10af6e;
  DAT_00f87e = DAT_10af70;
  idle_stepper_step_interval = DAT_10af72;
  DAT_00f876 = 1;
  DAT_00f878 = 0;
  uVar3 = flags_fd56;
  flags_fd56 = uVar3 & 0x7fff;
  sVar2 = adc_batt_avg;
  DAT_00f87a = sVar2 << 6;
  DAT_00f6df = 0;
  DAT_00f6de = 0;
  uVar1 = idle_stepper_ph1_idx;
  DAT_00f6dd = uVar1;
  uVar1 = idle_stepper_ph1_idx;
  DAT_00f6dc = uVar1;
  ssc_p65_rx = 0xf;
  uVar1 = ssc_p65_tx;
  idle_stepper_ph2_idx = uVar1;
  uVar3 = eep_status_flags;
  eep_status_flags = uVar3 | 0x40;
  isr_vec48_trap_cc19_init();
  return;
}



//////// idle_stepper_clr_refstate @ 118eb8  size 4
// callers: 13dc1e

/* [low/b12] clear FD56.13 (stepper reference/park state) at power-on */

void idle_stepper_clr_refstate(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd56;
  flags_fd56 = uVar1 & 0xdfff;
  return;
}



//////// lib_dec_byte_if_nonzero @ 118ebc  size 12
// callers: 13dcd6

/* [high/b12] generic saturating byte down-counter: if [r12]!=0 decrement, return new value */

char lib_dec_byte_if_nonzero(ushort param_1)

{
  char cVar1;
  
  if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) == '\0') {
    cVar1 = '\0';
  }
  else {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + -1;
    *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) = cVar1;
  }
  return cVar1;
}



//////// vbat_params_4ms @ 118ec8  size 364
// callers: 13dc66

/* [low/b12] 4 ms: IIR-filter supply voltage 0xF87A from adc_batt_avg, select stepper
   drive-current/period cal params into F882..F888 by voltage band */

void vbat_params_4ms(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar1 = crank_rpm;
  if (vbat_filter_rpm_thr < uVar1) {
    uVar3 = adc_batt_avg;
    uVar1 = DAT_00f87a;
    sVar2 = DAT_00f87a;
    DAT_00f87a = sVar2 + ((uVar3 >> 2) - (uVar1 >> 8)) * (ushort)vbat_filter_coef;
  }
  else {
    sVar2 = adc_batt_avg;
    DAT_00f87a = sVar2 << 6;
  }
  uVar1 = DAT_00f87a;
  if (uVar1 < DAT_10af6a) {
    DAT_00f882 = DAT_10af74;
    DAT_00f884 = DAT_10af76;
    uVar1 = flags_fd56;
    if ((uVar1 & 0x100) == 0) {
      DAT_00f886 = DAT_10af7e;
    }
    else {
      DAT_00f886 = DAT_10af7c;
    }
  }
  else if ((DAT_10af6a <= DAT_10af6a + DAT_10af6c) &&
          (uVar1 = DAT_00f87a, DAT_10af6a + DAT_10af6c < uVar1)) {
    DAT_00f882 = DAT_10af78;
    DAT_00f884 = DAT_10af7a;
    uVar1 = flags_fd56;
    if ((uVar1 & 0x100) == 0) {
      DAT_00f886 = DAT_10af82;
    }
    else {
      DAT_00f886 = DAT_10af80;
    }
  }
  DAT_00f888 = DAT_10af84;
  DAT_00f6db = DAT_10af8e;
  DAT_00f87c = DAT_10af6e;
  DAT_00f87e = DAT_10af70;
  idle_stepper_step_interval = DAT_10af72;
  sVar2 = DAT_00f876;
  if (sVar2 == 1) {
    uVar1 = DAT_00f87a;
    if (uVar1 < DAT_10af68) {
      DAT_00f876 = 0;
      uVar1 = flags_fd56;
      flags_fd56 = uVar1 | 0x1000;
    }
  }
  else if (sVar2 == 0) {
    if (DAT_10af68 + DAT_10af6c < DAT_10af68) {
      DAT_00f876 = 0;
      uVar1 = flags_fd56;
      flags_fd56 = uVar1 | 0x1000;
    }
    else {
      uVar1 = DAT_00f87a;
      if (DAT_10af68 + DAT_10af6c < uVar1) {
        DAT_00f876 = 1;
        uVar1 = flags_fd56;
        flags_fd56 = uVar1 & 0xefff;
      }
      else {
        DAT_00f876 = 0;
        uVar1 = flags_fd56;
        flags_fd56 = uVar1 | 0x1000;
      }
    }
  }
  else {
    DAT_00f876 = 1;
    uVar1 = flags_fd56;
    flags_fd56 = uVar1 & 0xefff;
  }
  uVar1 = DAT_00f882;
  if ((uVar1 < 65000) && (uVar1 = flags_fd56, (uVar1 & 0x1000) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar3 = PSW;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xfffb | ((uVar3 & 0x40) >> 6) << 2;
  uVar1 = DAT_00f884;
  if ((uVar1 < 65000) && (uVar1 = flags_fd56, (uVar1 & 0x1000) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar3 = PSW;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  uVar1 = DAT_00f886;
  if ((uVar1 < 65000) && (uVar1 = flags_fd56, (uVar1 & 0x1000) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar4 = eep_status_flags;
  uVar3 = PSW;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xffef | ((uVar3 & 0x40) >> 6) << 4;
  return;
}



//////// idle_stepper_position @ 119034  size 454
// callers: 13dc96

/* [med/b12] stepper target F6D8/reference & park state machine (F878), scaling idle_actuator_cmd */

ushort idle_stepper_position(void)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar6 = DAT_00f878;
  if (uVar6 == 0) {
    uVar6 = flags_fd56;
    if ((uVar6 & 0x80) != 0) {
      DAT_00f878 = 3;
      uVar6 = eep_status_flags;
      eep_status_flags = uVar6 | 1;
      uVar6 = nvm_status_word;
      nvm_status_word = uVar6 | 1;
      DAT_00e789 = 2;
      DAT_00e78a = 3;
      idle_park_timer_1s = idle_park_timer_reload;
      idle_stepper_target = 0;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 | 0x4000;
      return 2;
    }
    uVar6 = flags_fd56;
    if ((uVar6 & 0x40) == 0) {
      uVar6 = nvm_status_word;
      if ((uVar6 & 1) == 0) {
        uVar5 = idle_actuator_cmd;
        uVar6 = lib_div_u32();
        idle_stepper_target = (char)uVar6;
        return uVar6;
      }
      DAT_00f878 = 3;
      uVar6 = eep_status_flags;
      eep_status_flags = uVar6 | 1;
      idle_park_timer_1s = idle_park_timer_reload;
      idle_stepper_target = 0;
      return (ushort)idle_park_timer_reload;
    }
    uVar6 = flags_fd56;
    flags_fd56 = uVar6 | 0x2000;
    uVar6 = nvm_status_word;
    if ((uVar6 & 1) == 0) {
      DAT_00f878 = 1;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 | 0x2000;
      idle_park_timer_1s = DAT_10af88;
      uVar5 = idle_actuator_cmd;
      uVar6 = lib_div_u32();
      idle_stepper_target = (char)uVar6;
      return uVar6;
    }
    DAT_00f878 = 2;
    uVar6 = flags_fd56;
    flags_fd56 = uVar6 & 0xffbf;
    uVar6 = flags_fd56;
    flags_fd56 = uVar6 | 0x8000;
    return 2;
  }
  if (uVar6 == 3) {
    cVar1 = idle_stepper_pos;
    if ((cVar1 == '\0') && (uVar6 = flags_fd56, (uVar6 & 0x4000) == 0)) {
      DAT_00f878 = 0;
      uVar6 = eep_status_flags;
      eep_status_flags = uVar6 & 0xfffe;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 & 0xff7f;
      uVar6 = nvm_status_word;
      nvm_status_word = uVar6 & 0xfffe;
      DAT_00e789 = 1;
      DAT_00e78a = 2;
      uVar5 = idle_actuator_cmd;
      uVar6 = lib_div_u32();
      idle_stepper_target = (char)uVar6;
      idle_stepper_aux = DAT_10af8c;
      return uVar6;
    }
    bVar3 = idle_park_timer_1s;
    uVar6 = (ushort)bVar3;
    if (bVar3 == 0) {
      DAT_00f878 = 0;
      uVar6 = eep_status_flags;
      eep_status_flags = uVar6 & 0xfffe;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 & 0xff7f;
      uVar2 = idle_stepper_pos;
      idle_stepper_target = uVar2;
      idle_stepper_aux = DAT_10af8c;
      return 0;
    }
  }
  else if (uVar6 == 1) {
    uVar6 = flags_fd56;
    if (((uVar6 & 0x2000) == 0) || (uVar6 = flags_fd56, (uVar6 & 0x40) == 0)) {
      DAT_00f878 = 0;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 & 0xffbf;
      uVar5 = idle_actuator_cmd;
      uVar6 = lib_div_u32();
      idle_stepper_target = (char)uVar6;
      return uVar6;
    }
    bVar3 = idle_stepper_pos;
    uVar6 = (ushort)bVar3;
    bVar4 = idle_stepper_target;
    if ((bVar3 == bVar4) || (cVar1 = idle_park_timer_1s, cVar1 == '\0')) {
      DAT_00f878 = 2;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 & 0xffbf;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 | 0x8000;
      return 2;
    }
  }
  else if (uVar6 == 2) {
    uVar7 = flags_fd56;
    if ((uVar7 & 0x2000) == 0) {
      DAT_00f878 = 0;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 & 0xffbf;
      uVar5 = idle_actuator_cmd;
      uVar7 = lib_div_u32();
      idle_stepper_target = (char)uVar7;
      uVar6 = flags_fd56;
      flags_fd56 = uVar6 & 0x7fff;
      return uVar7;
    }
  }
  else {
    DAT_00f878 = 0;
  }
  return uVar6;
}



//////// hw_init_cc6_capture @ 1191fa  size 16
// callers: 118576

/* [high/b12] P2.6 (VSS) capture rising edge on T1, CC6IC=0x54 */

void hw_init_cc6_capture(void)

{
  ushort uVar1;
  
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xffbf;
  uVar1 = DP2;
  DP2 = uVar1 & 0xffbf;
  uVar1 = CCM1;
  CCM1 = uVar1 & 0xf0ff | 0x900;
  CC6IC = 0x54;
  return;
}



//////// hw_cc6_int_disable_unused @ 11920a  size 4
// callers: 

/* [low/b12] clear CC6IC IE (bit 0x40); no callers (dead code) */

void hw_cc6_int_disable_unused(void)

{
  ushort uVar1;
  
  uVar1 = CC6IC;
  CC6IC = uVar1 & 0xffbf;
  return;
}



//////// hw_cc6_int_enable @ 11920e  size 6
// callers: 13bd42

/* [high/b12] clear CC6IC request (0x80) and set IE (0x40) */

void hw_cc6_int_enable(void)

{
  ushort uVar1;
  
  uVar1 = CC6IC;
  CC6IC = uVar1 & 0xff7f;
  uVar1 = CC6IC;
  CC6IC = uVar1 | 0x40;
  return;
}



//////// hw_cc6_int_disable @ 119214  size 4
// callers: 13bd42 13b89a

/* [high/b12] clear CC6IC IE (bit 0x40) */

void hw_cc6_int_disable(void)

{
  ushort uVar1;
  
  uVar1 = CC6IC;
  CC6IC = uVar1 & 0xffbf;
  return;
}



//////// freqcap_cc4_start @ 119218  size 40
// callers: 13c1cc 13c28e

/* [med/b12] configure CC4/P2.4 period capture (CCM1 mode 9, CC4IC=0x7D, PEC5=4) and reset
   crank_freq_in_period */

void freqcap_cc4_start(void)

{
  ushort uVar1;
  
  crank_freq_in_period = 0;
  uVar1 = ODP2;
  ODP2 = uVar1 & 0xffef;
  uVar1 = DP2;
  DP2 = uVar1 & 0xffef;
  uVar1 = CCM1;
  CCM1 = uVar1 & 0xfff0 | 9;
  CC4IC = 0x7d;
  DAT_00fcf6 = 0xff1c;
  DAT_00fcf4 = 0xff1c;
  PECC5 = 4;
  return;
}



//////// freqcap_cc4_stop @ 119240  size 8
// callers: 13c25c 13c1cc 13c28e 13c182

/* [med/b12] disable CC4 capture (CC4IC IE off, PEC5=0) */

void freqcap_cc4_stop(void)

{
  ushort uVar1;
  
  uVar1 = CC4IC;
  CC4IC = uVar1 & 0xffbf;
  PECC5 = 0;
  return;
}



//////// freqcap_cc20_start @ 119248  size 42
// callers: 13c1cc 13c28e

/* [med/b12] configure CC20/P8.x period capture (CC20IC=0x7B, PEC3=4) and reset crank_freq_in_period
    */

void freqcap_cc20_start(void)

{
  ushort uVar1;
  
  crank_freq_in_period = 0;
  uVar1 = ODP8;
  ODP8 = uVar1 & 0xffef;
  uVar1 = DP8;
  DP8 = uVar1 & 0xffef;
  uVar1 = CCM5;
  CCM5 = uVar1 & 0xfff0;
  CC20IC = 0x7b;
  DAT_00fcee = 0xff1c;
  DAT_00fcec = 0xff1c;
  PECC3 = 4;
  return;
}



//////// freqcap_cc20_stop @ 119272  size 10
// callers: 13c25c 13c1cc 13c28e 13c182

/* [med/b12] disable CC20 capture (CC20IC IE off, PEC3=0) */

void freqcap_cc20_stop(void)

{
  ushort uVar1;
  
  uVar1 = CC20IC;
  CC20IC = uVar1 & 0xffbf;
  PECC3 = 0;
  return;
}



//////// freqcap_cc30_start @ 11927c  size 42
// callers: 13c1cc 13c28e

/* [med/b12] configure CC30/P7.6 period capture (CCM7 mode 9, CC30IC=0x7C, PEC4=4) and reset
   crank_freq_in_period */

void freqcap_cc30_start(void)

{
  ushort uVar1;
  
  crank_freq_in_period = 0;
  uVar1 = ODP7;
  ODP7 = uVar1 & 0xffbf;
  uVar1 = DP7;
  DP7 = uVar1 & 0xffbf;
  uVar1 = CCM7;
  CCM7 = uVar1 & 0xf0ff | 0x900;
  CC30IC = 0x7c;
  DAT_00fcf2 = 0xff1c;
  DAT_00fcf0 = 0xff1c;
  PECC4 = 4;
  return;
}



//////// freqcap_cc30_stop @ 1192a6  size 10
// callers: 13c25c 13c1cc 13c28e 13c182

/* [med/b12] disable CC30 capture (CC30IC IE off, PEC4=0) */

void freqcap_cc30_stop(void)

{
  ushort uVar1;
  
  uVar1 = CC30IC;
  CC30IC = uVar1 & 0xffbf;
  PECC4 = 0;
  return;
}



//////// nvm_restore_all @ 1192b0  size 1328
// callers: 128baa 12ae62

/* [high/b12] read newest EEPROM snapshot, verify footer/CRC, copy descriptor blocks back to RAM */

void nvm_restore_all(undefined2 param_1)

{
  bool bVar1;
  ushort uVar2;
  char cVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort extraout_r2;
  short extraout_r3;
  short sVar7;
  ushort unaff_r6;
  short unaff_r7;
  ushort uVar8;
  ushort unaff_r9;
  ushort uVar9;
  ushort extraout_r10;
  short extraout_r11;
  int iVar10;
  undefined1 local_16 [2];
  short local_14;
  ushort local_10;
  ushort local_e;
  char local_c;
  
  __service_watchdog();
  local_c = '\x10';
  do {
    eep_write_counter = 0;
    DAT_00f88c = 0;
    uVar9 = unaff_r9 & 0xfffc;
    uVar8 = eep_status_flags;
    eep_status_flags = uVar8 & 0xfbff;
    iVar10 = eep_scan_pages();
    eep_write_counter = (short)(iVar10 + 1);
    DAT_00f88c = (short)((uint)(iVar10 + 1) >> 0x10);
    __service_watchdog();
    cVar3 = eep_bankA_subpage_status;
    if (cVar3 == -1) {
      cVar3 = eep_bankB_subpage_status;
      if (cVar3 == -1) {
        unaff_r6 = 0x4000;
        unaff_r7 = 0;
        unaff_r9 = uVar9 | 4;
      }
      else {
        sVar7 = eep_find_newest(0xf6ec,8);
        if (sVar7 == -1) {
          unaff_r6 = 0x4000;
        }
        else {
          unaff_r6 = sVar7 * 0x400 + 0x6000;
          cVar3 = DAT_00f6ef;
          if (cVar3 == '\0') {
            uVar8 = 0;
            do {
              if ((&eep_bankA_subpage_status)[uVar8] == '\0') {
                uVar9 = uVar9 | 1;
              }
              uVar8 = uVar8 + 1;
            } while (uVar8 < 8);
          }
        }
        unaff_r7 = 0;
        unaff_r9 = uVar9 | 4;
      }
    }
    else {
      sVar7 = eep_find_newest(0xf6e4,8);
      if (sVar7 == -1) {
        sVar7 = eep_find_newest(0xf6ec,8);
        if (sVar7 == -1) {
          unaff_r9 = 0;
        }
        else {
          unaff_r6 = sVar7 * 0x400 + 0x6000;
          unaff_r7 = 0;
          unaff_r9 = uVar9 | 4;
          cVar3 = DAT_00f6ef;
          if (cVar3 == '\0') {
            uVar8 = 0;
            do {
              if ((&eep_bankA_subpage_status)[uVar8] == '\0') {
                unaff_r9 = unaff_r9 | 1;
              }
              uVar8 = uVar8 + 1;
            } while (uVar8 < 8);
          }
        }
      }
      else {
        unaff_r6 = sVar7 * 0x400 + 0x4000;
        unaff_r7 = 0;
        unaff_r9 = uVar9 | 4;
        cVar3 = DAT_00f6e7;
        if (cVar3 == '\0') {
          uVar8 = 0;
          do {
            if ((&eep_bankB_subpage_status)[uVar8] == '\0') {
              unaff_r9 = unaff_r9 | 2;
            }
            uVar8 = uVar8 + 1;
          } while (uVar8 < 8);
        }
      }
    }
    sVar7 = eep_write_counter;
    sVar4 = DAT_00f88c;
    if (sVar4 + 1U == (ushort)(sVar7 != -1) && sVar7 == -1) {
      eep_write_counter = 0xfffe;
      DAT_00f88c = 0xffff;
    }
    if ((char)((unaff_r9 & 4) >> 2) == '\x01') {
      flash_program_copy(unaff_r6,unaff_r7,0xf88a,4);
      uVar8 = eep_write_counter;
      sVar7 = DAT_00f88c;
      eep_counter_complement = (short)&fuel_revlim_b - uVar8;
      DAT_00f890 = (0x5cb4 - sVar7) - (ushort)((ushort)&fuel_revlim_b < uVar8);
      flash_program_copy(unaff_r6 + 0x3fc,unaff_r7 + (ushort)(0xfc03 < unaff_r6),0xf88e,4);
      sVar7 = 0;
      local_10 = unaff_r6 + 4;
      local_e = unaff_r7 + (ushort)(0xfffb < unaff_r6);
      eep_desc_cursor = param_1;
      while (uVar8 = eep_desc_cursor, *(short *)((uint3)(uVar8 & 0x3fff) + 0x108000) != 0) {
        uVar8 = eep_desc_cursor;
        flash_program_copy(local_10,local_e,*(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x108000),
                           *(undefined2 *)((uint3)(uVar8 + 4 & 0x3fff) + 0x108000));
        sVar4 = eep_desc_cursor;
        sVar7 = sVar7 + *(short *)(sVar4 + 4);
        uVar8 = *(ushort *)((uint3)((ushort)(sVar4 + 4) & 0x3fff) + 0x108000);
        bVar1 = CARRY2(local_10,uVar8);
        local_10 = local_10 + uVar8;
        local_e = local_e + bVar1;
        sVar4 = eep_desc_cursor;
        eep_desc_cursor = sVar4 + 6;
      }
      uVar8 = sVar7 + 4;
      sVar7 = os_far_call(0,unaff_r6,unaff_r7,uVar8);
      local_14 = os_far_call(0,0xf88a,0,4);
      eep_desc_cursor = param_1;
      while (uVar9 = eep_desc_cursor, *(short *)((uint3)(uVar9 & 0x3fff) + 0x108000) != 0) {
        uVar5 = eep_desc_cursor;
        uVar9 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0x108000);
        uVar2 = *(ushort *)((uint3)((uVar9 >> 0xe) << 1) + 0xfe00);
        local_14 = os_far_call(local_14,uVar9 & 0x3fff | (uVar2 & 1) << 0xe |
                                        ((uVar2 & 2) >> 1) << 0xf,uVar2 >> 2,
                               *(undefined2 *)((uint3)(uVar5 + 4 & 0x3fff) + 0x108000));
        sVar4 = eep_desc_cursor;
        eep_desc_cursor = sVar4 + 6;
      }
      if (sVar7 == local_14) {
        uVar9 = eep_status_flags;
        eep_status_flags = uVar9 | 0x1000;
        eep_active_data_ptr = unaff_r6 + 2 + uVar8;
        eep_active_data_ptr_hi =
             unaff_r7 + (ushort)(0xfffd < unaff_r6) + (ushort)CARRY2(unaff_r6 + 2,uVar8);
      }
      else {
        uVar9 = eep_status_flags;
        eep_status_flags = uVar9 & 0xefff;
        eep_active_data_ptr = 0;
        eep_active_data_ptr_hi = 0;
      }
      flash_program_copy(unaff_r6 + uVar8,unaff_r7 + (ushort)CARRY2(unaff_r6,uVar8),local_16,2);
      if ((char)((unaff_r9 & 2) >> 1) == '\x01') {
        flash_erase_page(0x6000,0);
      }
      else if (((byte)unaff_r9 & 1) == 1) {
        flash_erase_page(0x4000,0);
      }
    }
    else {
      sVar7 = eep_write_counter;
      sVar4 = DAT_00f88c;
      if (sVar4 + 1U == (ushort)(sVar7 != -1) && sVar7 == -1) {
        eep_write_counter = 0xfffe;
        DAT_00f88c = 0xffff;
      }
      lib_read_far_u32();
      DPP0 = 0x42;
      lib_read_far_u32();
      DPP0 = 0x42;
      if (extraout_r11 - extraout_r3 == (ushort)(extraout_r10 < extraout_r2) &&
          extraout_r10 == extraout_r2) {
        unaff_r6 = 0x6000;
      }
      else {
        unaff_r6 = 0x4000;
      }
      unaff_r7 = 0;
      flash_erase_page(unaff_r6,0);
      flash_program_copy(unaff_r6,0,0xf88a,4);
      uVar8 = eep_write_counter;
      sVar7 = DAT_00f88c;
      eep_counter_complement = (short)&fuel_revlim_b - uVar8;
      DAT_00f890 = (0x5cb4 - sVar7) - (ushort)((ushort)&fuel_revlim_b < uVar8);
      flash_program_copy(unaff_r6 + 0x3fc,0xfc03 < unaff_r6,0xf88e,4);
      sVar7 = 0;
      local_10 = unaff_r6 + 4;
      local_e = (ushort)(0xfffb < unaff_r6);
      eep_desc_cursor = param_1;
      while (uVar8 = eep_desc_cursor, *(short *)((uint3)(uVar8 & 0x3fff) + 0x108000) != 0) {
        uVar8 = eep_desc_cursor;
        flash_program_copy(local_10,local_e,*(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x108000),
                           *(undefined2 *)((uint3)(uVar8 + 4 & 0x3fff) + 0x108000));
        sVar4 = eep_desc_cursor;
        sVar7 = sVar7 + *(short *)(sVar4 + 4);
        uVar8 = *(ushort *)((uint3)((ushort)(sVar4 + 4) & 0x3fff) + 0x108000);
        bVar1 = CARRY2(local_10,uVar8);
        local_10 = local_10 + uVar8;
        local_e = local_e + bVar1;
        sVar4 = eep_desc_cursor;
        eep_desc_cursor = sVar4 + 6;
      }
      uVar8 = sVar7 + 4;
      sVar7 = os_far_call(0,unaff_r6,0,uVar8);
      local_14 = os_far_call(0,0xf88a,0,4);
      eep_desc_cursor = param_1;
      while (uVar9 = eep_desc_cursor, *(short *)((uint3)(uVar9 & 0x3fff) + 0x108000) != 0) {
        uVar5 = eep_desc_cursor;
        uVar9 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0x108000);
        uVar2 = *(ushort *)((uint3)((uVar9 >> 0xe) << 1) + 0xfe00);
        local_14 = os_far_call(local_14,uVar9 & 0x3fff | (uVar2 & 1) << 0xe |
                                        ((uVar2 & 2) >> 1) << 0xf,uVar2 >> 2,
                               *(undefined2 *)((uint3)(uVar5 + 4 & 0x3fff) + 0x108000));
        sVar4 = eep_desc_cursor;
        eep_desc_cursor = sVar4 + 6;
      }
      if (sVar7 == local_14) {
        uVar9 = eep_status_flags;
        eep_status_flags = uVar9 | 0x1000;
        eep_active_data_ptr = unaff_r6 + 2 + uVar8;
        eep_active_data_ptr_hi = (ushort)(0xfffd < unaff_r6) + (ushort)CARRY2(unaff_r6 + 2,uVar8);
      }
      else {
        uVar9 = eep_status_flags;
        eep_status_flags = uVar9 & 0xefff;
        eep_active_data_ptr = 0;
        eep_active_data_ptr_hi = 0;
      }
      flash_program_copy(unaff_r6 + uVar8,CARRY2(unaff_r6,uVar8),local_16,2);
    }
    uVar8 = eep_status_flags;
  } while (((uVar8 & 0x400) != 0) && (local_c = local_c + -1, local_c != '\0'));
  uVar6 = eep_status_flags;
  uVar8 = eep_status_flags;
  uVar9 = eep_status_flags;
  eep_status_flags = uVar9 & 0xfdff | ((uVar8 & 0x400) >> 10 ^ 1) << 9;
  flash_unlock_key = 0;
  flash_unlock_key_1 = 0;
  flash_write_key_hi = 0;
  flash_write_key_lo = 0;
  return;
}



//////// nvm_save_all @ 1197e0  size 972
// callers: 137ce8

/* [high/b12] build a new snapshot (counter+blocks+complement footer) and program it to next blank
   sub-page */

short nvm_save_all(undefined2 param_1)

{
  ushort uVar1;
  char cVar2;
  ushort extraout_r2;
  ushort extraout_r2_00;
  ushort extraout_r2_01;
  ushort extraout_r2_02;
  ushort extraout_r2_03;
  ushort extraout_r2_04;
  short extraout_r3;
  short extraout_r3_00;
  short extraout_r3_01;
  short extraout_r3_02;
  ushort extraout_r3_03;
  short extraout_r3_04;
  short sVar3;
  ushort unaff_r6;
  short unaff_r7;
  short extraout_r10;
  ushort extraout_r10_00;
  short extraout_r10_01;
  ushort extraout_r10_02;
  ushort extraout_r10_03;
  ushort extraout_r10_04;
  ushort extraout_r10_05;
  ushort extraout_r10_06;
  short extraout_r11;
  short extraout_r11_00;
  short extraout_r11_01;
  short extraout_r11_02;
  short extraout_r11_03;
  short extraout_r11_04;
  ushort extraout_r11_05;
  short extraout_r11_06;
  undefined4 uVar4;
  ushort local_1e;
  short local_1c;
  ushort local_1a;
  ushort local_18;
  ushort local_14;
  ushort local_12;
  short local_10;
  ushort local_e;
  short local_c;
  
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xff7f;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xfeff;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xdfff;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xefff;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xbfff;
  eep_active_data_ptr = 0;
  eep_active_data_ptr_hi = 0;
  eep_write_counter = 0;
  DAT_00f88c = 0;
  uVar4 = eep_scan_pages(param_1);
  eep_write_counter = (short)uVar4;
  DAT_00f88c = (short)((uint)uVar4 >> 0x10);
  __service_watchdog();
  cVar2 = eep_bankA_subpage_status;
  if ((cVar2 == -1) && (cVar2 = eep_bankB_subpage_status, cVar2 == -1)) {
    uVar1 = eep_status_flags;
    eep_status_flags = uVar1 | 0x4000;
    uVar1 = eep_status_flags;
    eep_status_flags = uVar1 | 0x2000;
    return 0xff;
  }
  local_1a = 0;
  do {
    if ((&eep_bankA_subpage_status)[local_1a] == '\0') {
      local_1e = local_1a * 0x400 + 0x4000;
      local_1c = 0;
    }
    else {
      cVar2 = eep_bankA_subpage_status;
      if (cVar2 == -1) {
        local_1e = 0x4000;
        local_1c = 0;
      }
    }
    local_1a = local_1a + 1;
  } while (local_1a < 8);
  local_1a = 0;
  do {
    if ((&eep_bankB_subpage_status)[local_1a] == '\0') {
      unaff_r6 = local_1a * 0x400 + 0x6000;
      unaff_r7 = 0;
    }
    else {
      cVar2 = eep_bankB_subpage_status;
      if (cVar2 == -1) {
        unaff_r6 = 0x6000;
        unaff_r7 = 0;
      }
    }
    local_1a = local_1a + 1;
  } while (local_1a < 8);
  lib_read_far_u32();
  DPP0 = 0x42;
  local_12 = unaff_r6;
  local_10 = unaff_r7;
  if (extraout_r11 + 1U == (ushort)(extraout_r10 != -1) && extraout_r10 == -1) {
    lib_read_far_u32();
    DPP0 = 0x42;
    sVar3 = lib_read_far_u32();
    DPP0 = 0x42;
    if (extraout_r11_00 - extraout_r3 != (ushort)(extraout_r10_00 < extraout_r2) ||
        extraout_r10_00 != extraout_r2) {
      uVar1 = eep_status_flags;
      eep_status_flags = uVar1 | 0x4000;
      return sVar3;
    }
  }
  else {
    lib_read_far_u32();
    DPP0 = 0x42;
    if (extraout_r11_01 + 1U == (ushort)(extraout_r10_01 != -1) && extraout_r10_01 == -1) {
      lib_read_far_u32();
      DPP0 = 0x42;
      lib_read_far_u32();
      DPP0 = 0x42;
      uVar1 = (short)&fuel_revlim_b - extraout_r10_02;
      sVar3 = (0x5cb4 - extraout_r11_02) - (ushort)((ushort)&fuel_revlim_b < extraout_r10_02);
      if (extraout_r3_00 - sVar3 != (ushort)(extraout_r2_00 < uVar1) || extraout_r2_00 != uVar1) {
        uVar1 = eep_status_flags;
        eep_status_flags = uVar1 | 0x4000;
        return sVar3;
      }
      local_12 = local_1e;
      local_10 = local_1c;
    }
    else {
      lib_read_far_u32();
      DPP0 = 0x42;
      lib_read_far_u32();
      DPP0 = 0x42;
      uVar1 = (short)&fuel_revlim_b - extraout_r10_03;
      if (extraout_r3_01 -
          ((0x5cb4 - extraout_r11_03) - (ushort)((ushort)&fuel_revlim_b < extraout_r10_03)) ==
          (ushort)(extraout_r2_01 < uVar1) && extraout_r2_01 == uVar1) {
        lib_read_far_u32();
        DPP0 = 0x42;
        lib_read_far_u32();
        DPP0 = 0x42;
        if (extraout_r11_04 - extraout_r3_02 == (ushort)(extraout_r10_04 < extraout_r2_02) &&
            extraout_r10_04 == extraout_r2_02) {
          lib_read_far_u32();
          DPP0 = 0x42;
          lib_read_far_u32();
          DPP0 = 0x42;
          if (extraout_r11_05 < extraout_r3_03 ||
              extraout_r11_05 == extraout_r3_03 && extraout_r10_05 < extraout_r2_03) {
            local_12 = local_1e;
            local_10 = local_1c;
          }
        }
        else {
          local_12 = local_1e;
          local_10 = local_1c;
        }
      }
      else {
        lib_read_far_u32();
        DPP0 = 0x42;
        sVar3 = lib_read_far_u32();
        DPP0 = 0x42;
        if (extraout_r11_06 - extraout_r3_04 != (ushort)(extraout_r10_06 < extraout_r2_04) ||
            extraout_r10_06 != extraout_r2_04) {
          uVar1 = eep_status_flags;
          eep_status_flags = uVar1 | 0x4000;
          return sVar3;
        }
      }
    }
  }
  __service_watchdog();
  sVar3 = os_far_call(0,local_12,local_10,0x1f0,local_10);
  if (sVar3 == *(short *)(uint3)(local_12 + 0x1f0)) {
    uVar1 = eep_status_flags;
    eep_status_flags = uVar1 | 0x80;
    uVar1 = eep_status_flags;
    eep_status_flags = uVar1 | 0x1000;
    eep_active_data_ptr = local_12 + 0x1f2;
    eep_active_data_ptr_hi =
         local_10 + (ushort)(0xfffd < local_12) + (ushort)(0xfe0f < local_12 + 2);
  }
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xfeff;
  eep_desc_cursor = param_1;
  local_18 = local_12 + 4;
  local_c = 0;
  do {
    uVar1 = eep_desc_cursor;
    if (*(short *)((uint3)(uVar1 & 0x3fff) + 0x108000) == 0) {
      local_c = -1;
      sVar3 = 0;
    }
    else {
      local_e = *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000);
      __service_watchdog();
      uVar1 = *(ushort *)((uint3)(uVar1 + 4 & 0x3fff) + 0x108000);
      for (local_14 = 0; local_14 < uVar1; local_14 = local_14 + 1) {
        *(undefined1 *)((uint3)(local_e & 0x3fff) + 0x108000) = *(undefined1 *)(uint3)local_18;
        local_e = local_e + 1;
        local_18 = local_18 + 1;
      }
      sVar3 = eep_desc_cursor;
      sVar3 = sVar3 + 6;
      eep_desc_cursor = sVar3;
    }
  } while (local_c != -1);
  flash_unlock_key = 0;
  flash_unlock_key_1 = 0;
  flash_write_key_hi = 0;
  flash_write_key_lo = 0;
  return sVar3;
}



//////// eep_write_word @ 119bac  size 124
// callers: 137ce8 128baa 13cefc 1296fc 122656 122066 13cc9c 12ae62

/* [med/b12] write one 16-bit record into active snapshot (bounds-checked); needs 0x65ACF05A unlock
    */

short eep_write_word(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined1 auStack_2 [2];
  
  uVar3 = (param_1 & 0xff) * 2;
  uVar4 = eep_active_data_ptr;
  sVar2 = eep_active_data_ptr_hi;
  uVar1 = uVar4 + uVar3;
  sVar2 = sVar2 + (ushort)CARRY2(uVar4,uVar3);
  sVar5 = 0x4000 - uVar1;
  if (-(ushort)(0x4000 < uVar1) == sVar2 && sVar5 == 0 ||
      (sVar2 != 0 || sVar2 == 0 && 0x4000 < uVar1)) {
    uVar3 = (param_1 & 0xff) * 2;
    uVar4 = eep_active_data_ptr;
    sVar2 = eep_active_data_ptr_hi;
    uVar1 = uVar4 + uVar3;
    uVar3 = sVar2 + (ushort)CARRY2(uVar4,uVar3);
    sVar5 = 0x7fff;
    if (uVar3 == uVar1 < 0x7fff && uVar1 == 0x7fff || uVar3 == 0 && uVar1 < 0x7fff) {
      uVar1 = eep_status_flags;
      eep_status_flags = uVar1 & 0xf7ff;
      uVar1 = (param_1 & 0xff) * 2;
      uVar3 = eep_active_data_ptr;
      sVar2 = eep_active_data_ptr_hi;
      sVar5 = flash_program_copy(uVar3 + uVar1,sVar2 + (ushort)CARRY2(uVar3,uVar1),auStack_2,2);
      goto LAB_119c12;
    }
  }
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 | 0x800;
  uVar1 = eep_status_flags;
  eep_status_flags = uVar1 & 0xfbff;
LAB_119c12:
  flash_unlock_key = 0;
  flash_unlock_key_1 = 0;
  flash_write_key_hi = 0;
  flash_write_key_lo = 0;
  return sVar5;
}



//////// eep_find_newest @ 119c28  size 58
// callers: 1192b0

/* [med/b12] index of newest written sub-page in a bank */

ushort eep_find_newest(short param_1,byte param_2)

{
  ushort uVar1;
  bool bVar2;
  
  uVar1 = 0;
  bVar2 = false;
  while ((!bVar2 && ((byte)uVar1 < param_2))) {
    if (*(char *)((uint3)(param_1 + uVar1 & 0x3fff) + 0x108000) == -1) {
      bVar2 = true;
    }
    else {
      uVar1 = (ushort)(byte)((byte)uVar1 + 1);
    }
  }
  if (!bVar2) {
    uVar1 = 0xffff;
  }
  return uVar1;
}



//////// eep_page_is_blank @ 119c62  size 74
// callers: 119cac

/* [high/b12] returns 1 if a flash region is all 0xFF (erased) */

ushort eep_page_is_blank(ushort param_1,ushort param_2)

{
  ushort uVar1;
  char *pcVar2;
  ushort uVar3;
  
  uVar1 = 0;
  do {
    uVar3 = uVar1;
    if (param_2 <= uVar3) break;
    uVar1 = param_1 + 1;
    pcVar2 = (char *)(uint3)param_1;
    param_1 = uVar1;
    uVar1 = uVar3 + 1;
  } while (*pcVar2 == -1);
  if ((uVar3 == param_2) && (uVar3 = param_1 - 1, *(char *)(uint3)uVar3 == -1)) {
    uVar3 = CONCAT11((char)(uVar3 >> 8),1);
  }
  else {
    uVar3 = uVar3 & 0xff00;
  }
  return uVar3;
}



//////// eep_scan_pages @ 119cac  size 484
// callers: 1192b0 1197e0

/* [high/b12] fill bank sub-page blank-status arrays f6e4/f6ec, find newest valid snapshot */

undefined4 eep_scan_pages(void)

{
  bool bVar1;
  ushort extraout_r2;
  ushort extraout_r2_00;
  ushort extraout_r2_01;
  ushort extraout_r2_02;
  short extraout_r3;
  ushort extraout_r3_00;
  short extraout_r3_01;
  ushort extraout_r3_02;
  char cVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  bool bVar6;
  ushort extraout_r10;
  ushort extraout_r10_00;
  ushort extraout_r10_01;
  ushort extraout_r10_02;
  ushort extraout_r10_03;
  ushort extraout_r10_04;
  short extraout_r11;
  ushort extraout_r11_00;
  ushort extraout_r11_01;
  short extraout_r11_02;
  ushort extraout_r11_03;
  ushort extraout_r11_04;
  ushort local_10;
  ushort local_e;
  ushort local_c;
  ushort local_a;
  
  local_10 = 0;
  local_e = 0;
  bVar6 = true;
  uVar3 = 0x4000;
  sVar4 = 0;
  uVar5 = 0;
  do {
    cVar2 = eep_page_is_blank(uVar3,sVar4,0x400);
    if (cVar2 == '\0') {
      if (bVar6) {
        (&eep_bankA_subpage_status)[uVar5] = 0;
        lib_read_far_u32();
        DPP0 = 0x42;
        lib_read_far_u32();
        DPP0 = 0x42;
        if (extraout_r11 - extraout_r3 == (ushort)(extraout_r10 < extraout_r2) &&
            extraout_r10 == extraout_r2) {
          lib_read_far_u32();
          DPP0 = 0x42;
          if ((extraout_r11_00 - extraout_r3_00 != (ushort)(extraout_r10_00 < extraout_r2_00) ||
              extraout_r10_00 != extraout_r2_00) &&
              (extraout_r3_00 <= extraout_r11_00 &&
              (extraout_r11_00 != extraout_r3_00 || extraout_r10_00 >= extraout_r2_00))) {
            lib_read_far_u32();
            DPP0 = 0x42;
            local_10 = extraout_r10_01;
            local_e = extraout_r11_01;
          }
        }
      }
      else {
        uVar5 = 0;
        do {
          (&eep_bankA_subpage_status)[uVar5] = 0;
          uVar5 = uVar5 + 1;
        } while (uVar5 < 8);
        local_10 = 0;
        local_e = 0;
      }
    }
    else {
      (&eep_bankA_subpage_status)[uVar5] = 0xff;
      bVar6 = false;
    }
    bVar1 = 0xfbff < uVar3;
    uVar3 = uVar3 + 0x400;
    sVar4 = sVar4 + (ushort)bVar1;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 8);
  local_c = 0;
  local_a = 0;
  bVar6 = true;
  uVar3 = 0x6000;
  sVar4 = 0;
  uVar5 = 0;
  do {
    cVar2 = eep_page_is_blank(uVar3,sVar4,0x400);
    if (cVar2 == '\0') {
      if (bVar6) {
        (&eep_bankB_subpage_status)[uVar5] = 0;
        lib_read_far_u32();
        DPP0 = 0x42;
        lib_read_far_u32();
        DPP0 = 0x42;
        if (extraout_r11_02 - extraout_r3_01 == (ushort)(extraout_r10_02 < extraout_r2_01) &&
            extraout_r10_02 == extraout_r2_01) {
          lib_read_far_u32();
          DPP0 = 0x42;
          if ((extraout_r11_03 - extraout_r3_02 != (ushort)(extraout_r10_03 < extraout_r2_02) ||
              extraout_r10_03 != extraout_r2_02) &&
              (extraout_r3_02 <= extraout_r11_03 &&
              (extraout_r11_03 != extraout_r3_02 || extraout_r10_03 >= extraout_r2_02))) {
            lib_read_far_u32();
            DPP0 = 0x42;
            local_c = extraout_r10_04;
            local_a = extraout_r11_04;
          }
        }
      }
      else {
        uVar5 = 0;
        do {
          (&eep_bankB_subpage_status)[uVar5] = 0;
          uVar5 = uVar5 + 1;
        } while (uVar5 < 8);
        local_c = 0;
        local_a = 0;
      }
    }
    else {
      (&eep_bankB_subpage_status)[uVar5] = 0xff;
      bVar6 = false;
    }
    bVar1 = 0xfbff < uVar3;
    uVar3 = uVar3 + 0x400;
    sVar4 = sVar4 + (ushort)bVar1;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 8);
  if (!(local_e - local_a == (ushort)(local_10 < local_c) && local_10 == local_c ||
       (local_e < local_a || local_e == local_a && local_10 < local_c))) {
    local_c = local_10;
    local_a = local_e;
  }
  return CONCAT22(local_a,local_c);
}



//////// idle_stepper_initial_phase @ 119e90  size 12
// callers: 11692a

/* [low/b12] stub returning constant 3 (initial stepper phase index for trap-48 CC19 arm) */

undefined1 idle_stepper_initial_phase(void)

{
  return 3;
}



//////// idle_stepper_step @ 119e9c  size 366
// callers: 11698c

/* [med/b12] phase/direction/period selection for one stepper step (decomp empty; see asm) */

void idle_stepper_step(void)

{
  return;
}



//////// pwr_main_relay_selftest @ 11a00a  size 148
// callers: 128baa 1296fc 122656

/* [low/b12] drop main-relay image bit (out_driver_image.11) via SPI, kick watchdog, delay, and if
   battery avg F768 stays above cal 0x2F92 set nvm_block_dtc.0 (relay/supply fault) */

void pwr_main_relay_selftest(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  short sVar5;
  short sVar6;
  
  uVar3 = ign_coil_a_flags;
  uVar2 = flags_fd56;
  flags_fd56 = uVar2 & 0xffdf | ((uVar3 & 0x10) >> 4) << 5;
  WDTCON = 0xd801;
  __service_watchdog();
  sVar5 = T1;
  do {
    uVar2 = ssc_req_mask;
    if ((uVar2 & 0x1000) == 0) break;
    sVar6 = T1;
  } while ((ushort)(sVar6 - sVar5) < 0x177);
  uVar2 = out_diag_state_b;
  out_diag_state_b = uVar2 & 0xdfff;
  uVar2 = out_diag_state_b;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = out_driver_image;
    out_driver_image = uVar2 & 0xf7ff;
  }
  uVar4 = out_driver_image;
  hw_spi_out_refresh(uVar4);
  sVar5 = T1;
  do {
    sVar6 = T1;
  } while ((ushort)(sVar6 - sVar5) < 15000);
  bVar1 = pwr_vbat_avg;
  if (pwr_vbat_relay_thr < bVar1) {
    WDTCON = 0x6d01;
    __service_watchdog();
    sVar5 = T1;
    while ((sVar6 = T1, (ushort)(sVar6 - sVar5) < 50000 && (uVar2 = flags_fd56, (uVar2 & 0x20) != 0)
           )) {
      uVar3 = ign_coil_a_flags;
      uVar2 = flags_fd56;
      flags_fd56 = uVar2 & 0xffdf | ((uVar3 & 0x10) >> 4) << 5;
    }
    uVar2 = flags_fd56;
    if (((uVar2 & 0x20) != 0) && (bVar1 = pwr_vbat_avg, pwr_vbat_relay_thr < bVar1)) {
      uVar2 = nvm_block_dtc;
      nvm_block_dtc = uVar2 | 1;
    }
  }
  return;
}



//////// pwr_supply_monitor_32ms @ 11a09e  size 122
// callers: 13dca4

/* [low/b12] 32 ms monitor of battery F768 and second voltage F769 against cal windows while main
   relay on; arms the relay self-test via FD56 bits and countdown F6D6/F6D7 */

void pwr_supply_monitor_32ms(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  cVar1 = pwr_mon_delay;
  if (cVar1 == '\0') {
    uVar3 = flags_fd56;
    flags_fd56 = uVar3 & 0xfffe;
    uVar3 = flags_fd56;
    flags_fd56 = uVar3 & 0xfffd;
  }
  else {
    pwr_mon_delay = cVar1 + -1;
    uVar3 = flags_fd56;
    if ((uVar3 & 4) == 0) {
      uVar3 = flags_fd56;
      flags_fd56 = uVar3 | 1;
    }
    else {
      uVar3 = flags_fd56;
      flags_fd56 = uVar3 & 0xfffe;
    }
  }
  uVar4 = out_driver_image;
  if (((((byte)((ushort)uVar4 >> 8) & 8) == 8) && (bVar2 = pwr_volt2_avg, pwr_volt2_lo < bVar2)) &&
     (bVar2 = pwr_volt2_avg, bVar2 < pwr_volt2_hi)) {
    uVar3 = flags_fd56;
    flags_fd56 = uVar3 | 0x10;
    cVar1 = pwr_mon_state;
    if (cVar1 != '\x04') {
      cVar1 = pwr_mon_state;
      pwr_mon_state = cVar1 + '\x01';
      return;
    }
    bVar2 = pwr_vbat_avg;
    if ((bVar2 < pwr_vbat_lo) || (pwr_vbat_hi < bVar2)) {
      pwr_mon_delay = pwr_mon_delay_reload;
      uVar3 = flags_fd56;
      if ((uVar3 & 2) == 0) {
        uVar3 = flags_fd56;
        flags_fd56 = uVar3 | 2;
        return;
      }
      uVar3 = flags_fd56;
      flags_fd56 = uVar3 | 4;
      uVar3 = flags_fd56;
      flags_fd56 = uVar3 | 8;
      return;
    }
  }
  else {
    pwr_mon_state = 0;
    uVar3 = flags_fd56;
    flags_fd56 = uVar3 & 0xfffd;
    uVar3 = flags_fd56;
    flags_fd56 = uVar3 & 0xffef;
  }
  return;
}



//////// dtc_clear_block_bit0 @ 11a118  size 4
// callers: 13dbf2

/* [low/b13] clears bit0 of nvm_block_dtc (0xFDD0) during a reset/counter-clear path */

void dtc_clear_block_bit0(void)

{
  ushort uVar1;
  
  uVar1 = nvm_block_dtc;
  nvm_block_dtc = uVar1 & 0xfffe;
  return;
}



//////// can_init @ 11a11c  size 14
// callers: 118576

/* [med/os] CAN driver state init (0xF6CB.., 0xF81A) */

void can_init(void)

{
  can_obj_state_reset();
  can_drv_state = 0;
  can_app_reset();
  return;
}



//////// os_task2_can @ 11a12a  size 10
// callers: 

/* [high/os] task bit2, CAN event (XP0) */

void os_task2_can(void)

{
  can_drv_dispatch(0xf7ee);
  return;
}



//////// can_svc_dispatch @ 11a134  size 184
// callers: 11bc4e 11aaaa 11bbcc 11a7d4

/* [med/b13] routes a service primitive (buffer[0]=0x10/0x1b/0x1c/0x1d/0x1e) to the
   NM/interface/driver layers */

void can_svc_dispatch(ushort param_1)

{
  char cVar1;
  undefined1 uVar2;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
  if (cVar1 == '\x10') {
    DAT_00f7f6 = 0x14;
    DAT_00f7f8 = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
    can_nm_handler(0xf7f6);
  }
  else if (cVar1 == '\x1b') {
    DAT_00f86c = 0x15;
    can_if_handler(0xf86c);
    DAT_00f868 = 0x18;
    can_drv_dispatch(0xf868);
  }
  else if (cVar1 == '\x1c') {
    DAT_00f86c = 0x16;
    can_if_handler(0xf86c);
    DAT_00f868 = 0x19;
    can_drv_dispatch(0xf868);
  }
  else if (cVar1 == '\x1d') {
    DAT_00f868 = 0x17;
    can_drv_dispatch(0xf868);
  }
  else if (cVar1 == '\x1e') {
    DAT_00f868 = 0x1a;
    can_drv_dispatch(0xf868);
    uVar2 = DAT_00f86a;
    *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) = uVar2;
  }
  else {
    cVar1 = can_demux_err_cnt;
    can_demux_err_cnt = cVar1 + '\x01';
  }
  return;
}



//////// can_if_handler @ 11a1ec  size 552
// callers: 11b618 11a6c8 11b4d4 11b1c2 11a71a 11b54a 11b5ca 11b686 11a134 11b43e

/* [med/b13] CAN interface/transport layer state machine (DAT_00f82a): configure/read/query message
   objects, forward RX indications to app */

undefined1 can_if_handler(ushort param_1)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 0;
  sVar1 = can_if_state;
  if (sVar1 == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) == '\x15') {
      can_if_state = 0x20;
    }
    else {
      cVar2 = can_if_err_cnt;
      can_if_err_cnt = cVar2 + '\x01';
    }
  }
  else if (sVar1 == 0x20) {
    cVar2 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
    if (cVar2 == '\x16') {
      can_obj_state_reset();
    }
    else if (cVar2 == '$') {
      (&can_obj_state)[*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000)] = 4;
      DAT_00f81c = 0x11;
      DAT_00f81e = *(undefined2 *)
                    ((uint3)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) * 0x10 + 0x1107b8);
      DAT_00f820 = *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x108000);
      lib_memcpy_b(0xf821,param_1 + 4,*(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x108000));
      uVar4 = can_drv_dispatch(0xf81c);
    }
    else if (cVar2 == '%') {
      if ((&can_obj_state)[*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000)] == '\0') {
        cVar2 = can_if_err_cnt;
        can_if_err_cnt = cVar2 + '\x01';
      }
      else {
        (&can_obj_state)[*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000)] = 2;
        *(undefined *)((uint3)(param_1 + 3 & 0x3fff) + 0x108000) =
             (&can_obj_dlc_tbl)[(ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) * 10];
        lib_memcpy_b(param_1 + 4,
                     (ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) * 10 + -0x7d3,
                     (&can_obj_dlc_tbl)
                     [(ushort)*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) * 10]);
      }
    }
    else if (cVar2 == '&') {
      *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x108000) =
           (&can_obj_state)[*(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000)];
    }
    else if (cVar2 == '\x0f') {
      uVar3 = param_1 + 2;
      (&can_obj_state)
      [*(byte *)((uint3)(*(ushort *)
                          ((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0x108000) + 4U & 0x3fff) +
                          0x108000) & 0x3fff) + 0x108000)] =
           *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x108000);
      sVar1 = *(short *)((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0x108000) + 4U & 0x3fff) +
                        0x108000);
      if (*(short *)((uint3)(sVar1 + 8U & 0x3fff) + 0x108000) != 0 ||
          *(short *)((uint3)(sVar1 + 10U & 0x3fff) + 0x108000) != 0) {
        DAT_00f7fa = 0x13;
        DAT_00f7fc = *(undefined1 *)
                      ((uint3)(*(ushort *)
                                ((uint3)(*(short *)((uint3)(uVar3 & 0x3fff) + 0x108000) + 4U &
                                        0x3fff) + 0x108000) & 0x3fff) + 0x108000);
        can_app_sm_c(0xf7fa);
      }
    }
    else if (cVar2 == '\x0e') {
      (&can_obj_dlc_tbl)
      [(ushort)*(byte *)((uint3)(*(ushort *)
                                  ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) + 4U
                                          & 0x3fff) + 0x108000) & 0x3fff) + 0x108000) * 10] =
           *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x108000);
      lib_memcpy_b((ushort)*(byte *)((uint3)(*(ushort *)
                                              ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) +
                                                                 0x108000) + 4U & 0x3fff) + 0x108000
                                              ) & 0x3fff) + 0x108000) * 10 + -0x7d3,param_1 + 5,
                   (&can_obj_dlc_tbl)
                   [(ushort)*(byte *)((uint3)(*(ushort *)
                                               ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) +
                                                                  0x108000) + 4U & 0x3fff) +
                                               0x108000) & 0x3fff) + 0x108000) * 10]);
      (&can_obj_state)
      [*(byte *)((uint3)(*(ushort *)
                          ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) + 4U &
                                  0x3fff) + 0x108000) & 0x3fff) + 0x108000)] = 1;
      sVar1 = *(short *)((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) + 4U & 0x3fff)
                        + 0x108000);
      if (*(short *)((uint3)(sVar1 + 4U & 0x3fff) + 0x108000) != 0 ||
          *(short *)((uint3)(sVar1 + 6U & 0x3fff) + 0x108000) != 0) {
        DAT_00f7fa = 0x12;
        DAT_00f7fc = *(undefined1 *)
                      ((uint3)(*(ushort *)
                                ((uint3)(*(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) + 4U &
                                        0x3fff) + 0x108000) & 0x3fff) + 0x108000);
        can_app_sm_c(0xf7fa);
      }
    }
    else {
      cVar2 = can_if_err_cnt;
      can_if_err_cnt = cVar2 + '\x01';
    }
  }
  else {
    cVar2 = can_if_err_cnt;
    can_if_err_cnt = cVar2 + '\x01';
  }
  return uVar4;
}



//////// can_hw_enable @ 11a414  size 14
// callers: 11a832

/* [high/b13] reconfigures CAN controller then enables XP0 interrupt (XP0IC) */

void can_hw_enable(void)

{
  ushort uVar1;
  
  can_init_2();
  XP0IC = 7;
  uVar1 = XP0IC;
  XP0IC = uVar1 | 0x40;
  return;
}



//////// can_init_2 @ 11a422  size 502
// callers: 11a414 11a832

/* [high/q_io] C167 CAN (0xEF00) init: CR=0x74B, BTR=0x2B01 (~250kbit/s), global masks; configures
   10 message objects (mask 0x639F) from descriptor tables prog 0x110848/0x11076E; IDs in cal
   0x2F96+ */

void can_init_2(void)

{
  short sVar1;
  bool bVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined1 *puVar7;
  byte bVar8;
  ushort uVar9;
  undefined1 auStack_14 [12];
  
  uVar4 = 0x4888;
  uVar9 = 8;
  puVar7 = auStack_14;
  do {
    uVar3 = uVar4 & 0x3fff;
    uVar4 = uVar4 + 1;
    *(undefined1 *)((uint3)((ushort)puVar7 & 0x3fff) + 0x108000) =
         *(undefined1 *)((uint3)uVar3 + 0x108000);
    puVar7 = puVar7 + 1;
    bVar2 = 1 < uVar9;
    uVar9 = uVar9 - 1;
  } while (bVar2);
  DAT_10af00 = 0x74b;
  DAT_10af04 = 0x2b01;
  DAT_10af06 = 0xffff;
  DAT_10af08 = 0xffff;
  DAT_10af0a = 0xffff;
  DAT_10af0c = 0xe0;
  DAT_10af0e = 0;
  uVar9 = 0xef10;
  for (bVar8 = 1; bVar8 < 0x10; bVar8 = bVar8 + 1) {
    if ((0x639fU >> (ushort)(byte)(bVar8 - 1) & 1) == 0) {
      *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0x108000) = 0x5555;
      *(undefined2 *)((uint3)(uVar9 + 2 & 0x3fff) + 0x108000) = 0xffff;
      *(undefined2 *)((uint3)(uVar9 + 4 & 0x3fff) + 0x108000) = 0xffff;
      *(undefined1 *)((uint3)(uVar9 + 6 & 0x3fff) + 0x108000) = 0;
      lib_memcpy_b(uVar9 + 7,auStack_14,8);
    }
    else {
      uVar4 = *(ushort *)((uint3)bVar8 * 2 + 0x110848);
      sVar1 = *(short *)((uint3)(uVar4 + 4 & 0x3fff) + 0x108000);
      uVar3 = sVar1 + 1;
      if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) >> 1 == 0) {
        uVar5 = 0x5599;
      }
      else {
        uVar5 = 0x55a5;
      }
      *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0x108000) = uVar5;
      if ((*(ushort *)
            ((uint3)(*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) + 2U & 0x3fff) + 0x108000) &
          0x8000) == 0) {
        uVar6 = *(ushort *)((uint3)(uVar4 & 0x3fff) + 0x108000);
        uVar6 = *(short *)((uint3)(*(ushort *)((uint3)(uVar4 & 0x3fff) + 0x108000) & 0x3fff) +
                          0x108000) << 0xd |
                *(ushort *)((uint3)(uVar6 & 0x3fff) + 0x108000) >> 3 |
                *(short *)((uint3)(uVar6 + 2 & 0x3fff) + 0x108000) << 0xd;
      }
      else {
        uVar6 = (*(ushort *)
                  ((uint3)(*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) + 2U & 0x3fff) + 0x108000)
                & 0x1fff) >> 5 |
                *(short *)((uint3)(*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) + 2U & 0x3fff) +
                          0x108000) << 0xb |
                (*(ushort *)
                  ((uint3)(*(ushort *)((uint3)(uVar4 & 0x3fff) + 0x108000) & 0x3fff) + 0x108000) &
                0xe000) >> 5;
      }
      *(ushort *)((uint3)(uVar9 + 2 & 0x3fff) + 0x108000) = uVar6;
      if ((*(ushort *)
            ((uint3)(*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) + 2U & 0x3fff) + 0x108000) &
          0x8000) == 0) {
        uVar6 = 0;
      }
      else {
        uVar6 = *(short *)((uint3)(*(ushort *)((uint3)(uVar4 & 0x3fff) + 0x108000) & 0x3fff) +
                          0x108000) << 0xb |
                (*(ushort *)
                  ((uint3)(*(ushort *)((uint3)(uVar4 & 0x3fff) + 0x108000) & 0x3fff) + 0x108000) &
                0x1fff) >> 5;
      }
      *(ushort *)((uint3)(uVar9 + 4 & 0x3fff) + 0x108000) = uVar6;
      *(byte *)((uint3)(uVar9 + 6 & 0x3fff) + 0x108000) =
           (*(char *)((uint3)(sVar1 + 3U & 0x3fff) + 0x108000) << 2 |
            *(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) & 0xfe |
           (byte)((ushort)*(undefined2 *)
                           ((uint3)(*(short *)((uint3)(uVar4 & 0x3fff) + 0x108000) + 2U & 0x3fff) +
                           0x108000) >> 0xf)) * '\x04';
      lib_memcpy_b(uVar9 + 7,auStack_14,8);
    }
    uVar9 = uVar9 + 0x10;
  }
  DAT_10af00 = DAT_10af00 & 0xfffe;
  return;
}



//////// can_hw_disable @ 11a618  size 20
// callers: 11a832

/* [high/b13] disables XP0 interrupt and sets CAN control INIT bit (0xEF00|1) */

void can_hw_disable(void)

{
  ushort uVar1;
  
  uVar1 = XP0IC;
  XP0IC = uVar1 & 0xffbf;
  DAT_10af00 = DAT_10af00 | 1;
  DAT_00f7f0 = 0;
  return;
}



//////// can_msgobj_transmit @ 11a62c  size 90
// callers: 11a832

/* [med/b13] loads a message object's data bytes + DLC and issues the transmit request (0xEFFF) */

undefined2 can_msgobj_transmit(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)
           ((uint3)(*(short *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) + 2U & 0x3fff) + 0x108000)
  ;
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0xfeff;
  lib_memcpy_b(uVar1 + 7,param_1 + 5,*(undefined1 *)((uint3)(param_1 + 4U & 0x3fff) + 0x108000));
  uVar2 = uVar1 + 6;
  *(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
       *(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 0xf;
  *(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
       *(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) |
       *(char *)((uint3)(param_1 + 4U & 0x3fff) + 0x108000) << 4;
  *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) = 0xefff;
  return 0xef00;
}



//////// can_tx_status @ 11a686  size 30
// callers: 11a832

/* [med/b13] reports whether message object 0 transmit is still busy (bit15 of control) */

ushort can_tx_status(short param_1)

{
  ushort uVar1;
  
  uVar1 = DAT_10af00 & 0x8000;
  if (uVar1 == 0) {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) = 0;
  }
  else {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x108000) = 3;
  }
  return uVar1;
}



//////// can_pop_highest_bit @ 11a6a4  size 36
// callers: 11a6c8 11a71a

/* [high/b13] finds the highest set bit of a pending-object mask via LZCOUNT and clears it
   (XP0-guarded) */

undefined2 can_pop_highest_bit(ushort param_1)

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
  uVar2 = XP0IC;
  XP0IC = uVar2 & 0xffbf;
  uVar2 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0x108000) &
          *(ushort *)((uint3)bVar4 * 2 + 0x110868);
  *(ushort *)((uint3)(param_1 & 0x3fff) + 0x108000) = uVar2;
  uVar3 = XP0IC;
  XP0IC = uVar3 | 0x40;
  return CONCAT11((char)(uVar2 >> 8),bVar4);
}



//////// can_rx_poll_obj @ 11a6c8  size 82
// callers: 11a832

/* [med/b13] poll one received message object: pop pending bit, fetch descriptor, hand data to
   interface layer */

ushort can_rx_poll_obj(short param_1)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  
  can_buf_rx = 0xf;
  bVar2 = can_pop_highest_bit(param_1 + 4);
  DAT_00f80a = *(undefined2 *)((uint3)bVar2 * 2 + 0x11084a);
  DAT_00f80c = 3;
  can_if_handler(0xf808);
  uVar3 = XP0IC;
  XP0IC = uVar3 & 0xffbf;
  uVar3 = *(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0x108000);
  if (uVar3 == 0) {
    uVar3 = param_1 + 2;
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar3 & 0x3fff) + 0x108000) & 0xfe;
  }
  uVar1 = XP0IC;
  XP0IC = uVar1 | 0x40;
  return uVar3 & 0xff00;
}



//////// can_rx_poll_fifo @ 11a71a  size 186
// callers: 11a832

/* [med/b13] poll received message object(s), copy new data while NEWDAT set, forward to interface
   layer */

uint can_rx_poll_fifo(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  undefined1 uVar3;
  bool bVar4;
  byte bVar5;
  ushort uVar6;
  
  can_buf_rx = 0xe;
  bVar5 = can_pop_highest_bit(param_1 + 6);
  sVar1 = *(short *)((uint3)bVar5 * 2 + 0x11084a);
  DAT_00f80a = sVar1;
  bVar4 = false;
  if (bVar5 == 0xe) {
    bVar4 = true;
    uVar3 = can_rx_dlc._0_1_;
    DAT_00f80c = uVar3;
    lib_memcpy_b(0xf80d,0xf7fe,uVar3);
  }
  else {
    uVar6 = *(ushort *)((uint3)(sVar1 + 2U & 0x3fff) + 0x108000);
    DAT_00f80c = (char)((short)(*(byte *)((uint3)(uVar6 + 6 & 0x3fff) + 0x108000) & 0xf0) >> 4);
    while ((*(ushort *)((uint3)(uVar6 & 0x3fff) + 0x108000) | 0xfcff) == 0xfeff) {
      bVar4 = true;
      *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0x108000) = 0xfdff;
      uVar3 = DAT_00f80c;
      lib_memcpy_b(0xf80d,uVar6 + 7,uVar3);
    }
  }
  if (bVar4) {
    can_if_handler(0xf808);
  }
  uVar6 = XP0IC;
  XP0IC = uVar6 & 0xffbf;
  uVar6 = *(ushort *)((uint3)(param_1 + 6 & 0x3fff) + 0x108000);
  if (uVar6 == 0) {
    param_1 = param_1 + 2;
    uVar6 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) & 0xfffd;
    *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) = (char)uVar6;
  }
  uVar2 = XP0IC;
  XP0IC = uVar2 | 0x40;
  return CONCAT22(uVar6,param_1) & 0xffffff00;
}



//////// can_rx_check_obj @ 11a7d4  size 94
// callers: 11a832

/* [med/b13] checks a message object's RXOK/MSGLST flags (bits 2/3) and builds a service primitive
    */

short can_rx_check_obj(short param_1)

{
  ushort uVar1;
  char cVar2;
  byte extraout_RH4;
  
  DAT_00f816 = 0x10;
  uVar1 = XP0IC;
  XP0IC = uVar1 & 0xffbf;
  uVar1 = param_1 + 2;
  if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 4) == 0) {
    if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 8) == 0) {
      cVar2 = can_drv_err_cnt;
      can_drv_err_cnt = cVar2 + '\x01';
    }
    else {
      can_rx_check_state = 0;
      *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
           *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 0xf7;
    }
  }
  else {
    can_rx_check_state = 3;
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x108000) & 0xfb;
  }
  uVar1 = XP0IC;
  XP0IC = uVar1 | 0x40;
  can_svc_dispatch(0xf816);
  return (ushort)extraout_RH4 << 8;
}



//////// can_drv_dispatch @ 11a832  size 276
// callers: 11a1ec 11a12a 11a134

/* [med/b13] CAN hardware-driver command state machine (DAT_00f81a):
   open/close/reconfig/tx/status/rx, re-activates OS task 2 */

undefined1 can_drv_dispatch(ushort param_1)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  char cVar7;
  undefined1 unaff_RL7;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
  cVar7 = cVar1;
  if (cVar1 == '\0') {
    uVar2 = param_1 + 2;
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 2) != 0) {
      cVar7 = '\n';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 1) != 0) {
      cVar7 = '\v';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 4) != 0) {
      cVar7 = '\f';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) & 8) != 0) {
      cVar7 = '\r';
    }
  }
  sVar3 = can_drv_state;
  if (sVar3 == 0) {
    if (cVar7 == '\x18') {
      can_drv_state = 0x20;
      can_hw_enable();
    }
    else {
      cVar7 = can_drv_err_cnt;
      can_drv_err_cnt = cVar7 + '\x01';
    }
  }
  else if (sVar3 == 0x20) {
    if (cVar7 == '\x19') {
      can_drv_state = 0;
      can_hw_disable();
    }
    else if (cVar7 == '\x17') {
      can_init_2();
    }
    else if (cVar7 == '\x11') {
      unaff_RL7 = can_msgobj_transmit(param_1);
    }
    else if (cVar7 == '\x1a') {
      unaff_RL7 = can_tx_status(param_1);
    }
    else if (cVar7 == '\v') {
      unaff_RL7 = can_rx_poll_obj(param_1);
    }
    else if (cVar7 == '\n') {
      unaff_RL7 = can_rx_poll_fifo(param_1);
    }
    else if (cVar7 == '\f') {
      unaff_RL7 = can_rx_check_obj(param_1);
    }
    else if (cVar7 == '\r') {
      unaff_RL7 = can_rx_check_obj(param_1);
    }
    else {
      cVar7 = can_drv_err_cnt;
      can_drv_err_cnt = cVar7 + '\x01';
    }
  }
  else {
    cVar7 = can_drv_err_cnt;
    can_drv_err_cnt = cVar7 + '\x01';
  }
  if ((cVar1 == '\0') && (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) != '\0')) {
    uVar5 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar6 = os_task_overrun;
    os_task_overrun = uVar6 & 0xfffb | uVar5 & 4 | uVar2 & 4;
    uVar4 = os_task_pending;
    uVar5 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xfffb | uVar5 & 4;
  }
  return unaff_RL7;
}



//////// can_obj_state_reset @ 11a946  size 28
// callers: 11a1ec 11a11c

/* [high/b13] clears the 10-entry per-object state array (0xF6CB) and interface state (0xF82A) */

void can_obj_state_reset(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    (&can_obj_state)[uVar2] = 0;
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 10);
  can_if_state = 0;
  return;
}



//////// can_app_reset @ 11a962  size 112
// callers: 11a11c

/* [med/b13] resets CAN application state: layer states, flag words 0xFD52/0xFD54, lamp/network RAM
    */

void can_app_reset(void)

{
  ushort uVar1;
  
  can_smb_state = 0;
  can_smc_state = 0;
  can_nm_state = 0;
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xffdf;
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xffbf;
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xff7f;
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xfeff;
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xfdff;
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xfbff;
  can_tps_timer = can_cal_tps_timer;
  can_tps_out_word = 0xffff;
  DAT_00f689 = 0xff;
  DAT_00f68a = 0xff;
  DAT_00f68c = 0xff;
  out_fuel_count2 = 0;
  uVar1 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar1 & 0xefff;
  inst_engine_run_state = 0;
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xfffe;
  can_tx_state_f68e = 0;
  uVar1 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar1 & 0x7fff;
  uVar1 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar1 & 0xdfff;
  immo_alt_tx_status = 0xff;
  immo_alt_tx_buf = 0xff;
  DAT_00f692 = 0xff;
  DAT_00f693 = 0xff;
  DAT_00f694 = 0xff;
  DAT_00f695 = 0xff;
  DAT_00f696 = 0xff;
  can_nm_err_cnt = 0;
  can_smb_err_cnt = 0;
  can_smc_err_cnt = 0;
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xffef;
  return;
}



//////// can_app_cmd_dispatch @ 11a9d2  size 216
// callers: 12a7fc 124476 12a844 124320 124434 12a7b2 124342 12a758

/* [high/g_prog10] CAN app-command dispatcher: idx 0..7 -> jmpi via 8-entry jump table at 0x110892
   (handlers 0x11A9E6..0x11AA8C) */

void can_app_cmd_dispatch(undefined2 param_1)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  switch(param_1) {
  case 0:
    DAT_00f7c0 = 0x2b;
    DAT_00f7c2 = 0x78;
    can_app_sm_b(0xf7c0);
    break;
  case 1:
    DAT_00f7dc = 0x29;
    can_nm_handler(0xf7dc);
    break;
  case 2:
    DAT_00f7dc = 0x2a;
    can_nm_handler(0xf7dc);
    break;
  case 3:
    can_nm_seq = 1;
    uVar3 = can_status_flags;
    can_status_flags = uVar3 & 0xffef;
    DAT_00f7d8 = 0x2b;
    DAT_00f7da = 0x79;
    can_app_sm_c(0xf7d8,param_1);
    break;
  case 4:
    uVar3 = can_status_flags;
    can_status_flags = uVar3 & 0xffef;
    DAT_00f7d8 = 0x2b;
    DAT_00f7da = 0x7a;
    can_app_sm_c(0xf7d8,param_1);
    cVar2 = can_nm_seq;
    can_nm_seq = cVar2 + '\x02';
    break;
  case 5:
    DAT_00f7d8 = 0x2b;
    DAT_00f7da = 0x7b;
    can_app_sm_c(0xf7d8,param_1);
    cVar2 = can_nm_seq;
    can_nm_seq = cVar2 + '\x02';
    break;
  case 6:
    uVar3 = can_status_flags;
    can_status_flags = uVar3 & 0xffef;
    break;
  case 7:
    can_fault_age_bus = 0;
    can_lamp_latch_b = 0;
    uVar3 = 0;
    do {
      (&can_lamp_latch_arr)[uVar3] = 0;
      bVar1 = (char)uVar3 + 1;
      uVar3 = (ushort)bVar1;
    } while (bVar1 < 5);
  }
  return;
}



//////// can_nm_handler @ 11aaaa  size 1142
// callers: 11b664 11b1c2 11af20 11a134 11a9d2

/* [med/b13] application network-management / message state machine (DAT_00f7be): start/stop, lamp
   and counter frames */

void can_nm_handler(ushort param_1)

{
  byte *pbVar1;
  char cVar2;
  byte bVar3;
  char *pcVar4;
  short sVar5;
  ushort uVar6;
  byte bVar7;
  byte local_c;
  
  sVar5 = can_nm_state;
  if (sVar5 == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) == ')') {
      DAT_00f7b6 = 0x1b;
      can_svc_dispatch(0xf7b6);
      can_send_status_frame(0x6f);
      can_lamp_init_all();
      uVar6 = can_status_flags;
      can_status_flags = uVar6 | 0x40;
      uVar6 = can_status_flags;
      can_status_flags = uVar6 | 0x80;
      uVar6 = can_status_flags;
      can_status_flags = uVar6 | 0x100;
      uVar6 = can_status_flags;
      can_status_flags = uVar6 | 0x200;
      uVar6 = can_status_flags;
      can_status_flags = uVar6 & 0xefff;
      uVar6 = can_status_flags;
      can_status_flags = uVar6 & 0xf7ff;
      uVar6 = 0;
      do {
        (&can_lamp_active_arr)[uVar6] = 0;
        bVar7 = (char)uVar6 + 1;
        uVar6 = (ushort)bVar7;
      } while (bVar7 < 5);
      uVar6 = lib_axis_clip_flags;
      lib_axis_clip_flags = uVar6 & 0xefff;
      can_nm_state = 0x10;
      uVar6 = can_status_flags;
      can_status_flags = uVar6 | 0x2000;
    }
    else {
      cVar2 = can_nm_err_cnt;
      can_nm_err_cnt = cVar2 + '\n';
    }
  }
  else if (sVar5 == 0x10) {
    cVar2 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
    if (cVar2 == '\'') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == DAT_110890) {
        if (*(char *)((uint3)(param_1 + 3 & 0x3fff) + 0x108000) == 'd') {
          cVar2 = DAT_00f6b0;
          if (cVar2 == 'e') {
            DAT_00f6b0 = 100;
            can_lamp_update(DAT_110890,100);
          }
          can_lamp_decay();
        }
      }
      else {
        cVar2 = *(char *)((uint3)(param_1 + 3 & 0x3fff) + 0x108000);
        if (cVar2 == 'h') {
          bVar7 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
          uVar6 = bVar7 - 0x955;
          if (*(char *)((uint3)(uVar6 & 0x3fff) + 0x108000) == 'i') {
            *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x108000) = 0x68;
            can_lamp_update(bVar7,0x68);
          }
          can_lamp_decay();
        }
        else if (cVar2 != 'i') {
          cVar2 = can_nm_err_cnt;
          can_nm_err_cnt = cVar2 + '\x1e';
        }
      }
    }
    else if (cVar2 == '\x14') {
      cVar2 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      if (cVar2 == '\x03') {
        diag_seq_level_ramp();
      }
      else if (cVar2 == '\0') {
        DAT_00f7d4 = 0x20;
        DAT_00f7d6 = 0x70;
        can_app_sm_c(0xf7d4);
      }
      else {
        cVar2 = can_nm_err_cnt;
        can_nm_err_cnt = cVar2 + '(';
      }
    }
    else if (cVar2 == '*') {
      diag_seq_event_1c();
    }
    else if (cVar2 == '#') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'k') {
        can_lamp_latch_group();
        can_nm_state = 0x20;
        uVar6 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar6 | 0x1000;
      }
      else {
        cVar2 = can_nm_err_cnt;
        can_nm_err_cnt = cVar2 + '2';
      }
    }
    else {
      cVar2 = can_nm_err_cnt;
      can_nm_err_cnt = cVar2 + '\x14';
    }
  }
  else if (sVar5 == 0x20) {
    cVar2 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
    if (cVar2 == '\x14') {
      cVar2 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      if (cVar2 == '\x03') {
        diag_seq_level_ramp();
      }
      else if (cVar2 == '\0') {
        DAT_00f7d4 = 0x20;
        DAT_00f7d6 = 0x70;
        can_app_sm_c(0xf7d4);
      }
      else {
        cVar2 = can_nm_err_cnt;
        can_nm_err_cnt = cVar2 + 'F';
      }
    }
    else if (cVar2 == '*') {
      diag_seq_event_1c();
    }
    else if (cVar2 == '\'') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == DAT_110890) {
        cVar2 = *(char *)((uint3)(param_1 + 3 & 0x3fff) + 0x108000);
        if (cVar2 == 'd') {
          can_lamp_decay();
          can_nm_sub_cnt = 0;
          bVar7 = DAT_00f6a5;
          if (can_cal_lamp_down < bVar7) {
            DAT_00f6a5 = bVar7 - can_cal_lamp_down;
          }
          else {
            DAT_00f6a5 = 0;
          }
          cVar2 = DAT_00f6b0;
          if ((cVar2 == 'e') || (cVar2 == 'f')) {
            DAT_00f6b0 = 100;
            can_lamp_update(5,100);
          }
        }
        else if (cVar2 == 'e') {
          cVar2 = can_nm_sub_cnt;
          can_nm_sub_cnt = cVar2 + '\x01';
          bVar7 = can_nm_sub_cnt;
          if (can_cal_lamp_cnt <= bVar7) {
            can_nm_sub_cnt = 0;
            if (can_cal_lamp_up < DAT_110891) {
              bVar7 = DAT_110891 - can_cal_lamp_up;
            }
            else {
              bVar7 = 0;
            }
            bVar3 = DAT_00f6a5;
            if (bVar7 < bVar3) {
              DAT_00f6a5 = 0xff;
            }
            else {
              cVar2 = DAT_00f6a5;
              DAT_00f6a5 = cVar2 + can_cal_lamp_up;
            }
            bVar7 = DAT_00f6a5;
            if (bVar7 == DAT_110891) {
              cVar2 = DAT_00f6b0;
              if (cVar2 != 'f') {
                DAT_00f6b0 = 0x66;
                can_lamp_update(5,0x66);
              }
            }
            else {
              cVar2 = DAT_00f6b0;
              if (cVar2 == 'd') {
                DAT_00f6b0 = 0x65;
                can_lamp_update(5,0x65);
              }
            }
          }
        }
        else {
          cVar2 = can_nm_err_cnt;
          can_nm_err_cnt = cVar2 + 'P';
        }
      }
      else {
        bVar7 = *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
        cVar2 = *(char *)((uint3)(param_1 + 3 & 0x3fff) + 0x108000);
        if (cVar2 == 'h') {
          can_lamp_decay();
          uVar6 = bVar7 - 0x95a;
          bVar3 = *(byte *)((uint3)(uVar6 & 0x3fff) + 0x108000);
          pbVar1 = (byte *)(bVar7 + 0x2fcf);
          if (bVar3 == *pbVar1 || bVar3 < *pbVar1) {
            *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x108000) = 0;
          }
          else {
            *(byte *)((uint3)(uVar6 & 0x3fff) + 0x108000) =
                 *(char *)((uint3)(uVar6 & 0x3fff) + 0x108000) - *(byte *)(bVar7 + 0x2fcf);
          }
          if (*(char *)((uint3)(bVar7 - 0x955 & 0x3fff) + 0x108000) != 'h') {
            *(undefined1 *)((uint3)(bVar7 - 0x955 & 0x3fff) + 0x108000) = 0x68;
            can_lamp_update(bVar7,0x68);
          }
        }
        else if (cVar2 == 'i') {
          pcVar4 = (char *)(bVar7 + 0x2fd4);
          if (*(byte *)((uint3)((ushort)pcVar4 & 0x3fff) + 0x108000) < DAT_110891) {
            local_c = DAT_110891 - *pcVar4;
          }
          else {
            local_c = 0;
          }
          uVar6 = bVar7 - 0x95a;
          if (local_c < *(byte *)((uint3)(uVar6 & 0x3fff) + 0x108000)) {
            *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x108000) = 0xff;
          }
          else {
            *(char *)((uint3)(uVar6 & 0x3fff) + 0x108000) =
                 *(char *)((uint3)(uVar6 & 0x3fff) + 0x108000) + *pcVar4;
          }
          if (*(byte *)((uint3)(uVar6 & 0x3fff) + 0x108000) == DAT_110891) {
            if (*(char *)((uint3)(bVar7 - 0x955 & 0x3fff) + 0x108000) != 'j') {
              *(undefined1 *)((uint3)(bVar7 - 0x955 & 0x3fff) + 0x108000) = 0x6a;
              can_lamp_update(bVar7,0x6a);
            }
          }
          else if (*(char *)((uint3)(bVar7 - 0x955 & 0x3fff) + 0x108000) == 'h') {
            *(undefined1 *)((uint3)(bVar7 - 0x955 & 0x3fff) + 0x108000) = 0x69;
            can_lamp_update(bVar7,0x69);
          }
        }
        else {
          cVar2 = can_nm_err_cnt;
          can_nm_err_cnt = cVar2 + 'Z';
        }
      }
    }
    else if (cVar2 == '#') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'l') {
        can_lamp_init_all();
        can_nm_state = 0x10;
        uVar6 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar6 & 0xefff;
      }
      else {
        cVar2 = can_nm_err_cnt;
        can_nm_err_cnt = cVar2 + 'd';
      }
    }
    else {
      cVar2 = can_nm_err_cnt;
      can_nm_err_cnt = cVar2 + '<';
    }
  }
  else {
    cVar2 = can_nm_err_cnt;
    can_nm_err_cnt = cVar2 + '\x01';
  }
  return;
}



//////// can_app_sm_b @ 11af20  size 674
// callers: 11b618 11b4d4 11b6ce 11ba62 11b7a4 11b43e 11b54a 11b76c 11a9d2

/* [med/b13] application-layer state machine B (DAT_00f7ba): on/off handshake, config + request
   frames */

void can_app_sm_b(ushort param_1)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = can_smb_state;
  if (sVar2 == 0) {
    if ((*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) == ' ') &&
       (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'o')) {
      can_smb_state = 0x20;
    }
    else {
      cVar1 = can_smb_err_cnt;
      can_smb_err_cnt = cVar1 + '\n';
    }
  }
  else if (sVar2 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
    if (cVar1 == ' ') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'n') {
        uVar3 = can_status_flags;
        can_status_flags = uVar3 & 0xffdf;
        uVar3 = can_status_flags;
        can_status_flags = uVar3 & 0xffbf;
        uVar3 = can_status_flags;
        can_status_flags = uVar3 & 0xff7f;
        uVar3 = can_status_flags;
        can_status_flags = uVar3 & 0xfeff;
        uVar3 = can_status_flags;
        can_status_flags = uVar3 & 0xfdff;
        can_smb_state = 0;
        uVar3 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar3 & 0xefff;
      }
      else {
        cVar1 = can_smb_err_cnt;
        can_smb_err_cnt = cVar1 + '\x1e';
      }
    }
    else if (cVar1 == '+') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'x') {
        uVar3 = can_status_flags;
        if ((uVar3 & 0x20) == 0) {
          can_req_timer_x = can_cal_req_reload_x;
          uVar3 = can_status_flags;
          can_status_flags = uVar3 | 0x20;
        }
      }
      else {
        cVar1 = can_smb_err_cnt;
        can_smb_err_cnt = cVar1 + '(';
      }
    }
    else if (cVar1 == ',') {
      cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      if (cVar1 == -0x7d) {
        can_req_timer_0 = can_cal_req_reload_0;
        DAT_00f7e4 = 0x27;
        DAT_00f7e6 = 0;
        DAT_00f7e7 = 0x69;
        can_nm_handler(0xf7e4);
      }
      else if (cVar1 == -0x79) {
        can_req_timer_1 = can_cal_req_reload_1;
        DAT_00f7e4 = 0x27;
        DAT_00f7e6 = 1;
        DAT_00f7e7 = 0x69;
        can_nm_handler(0xf7e4);
      }
      else if (cVar1 == -0x78) {
        can_req_timer_2 = can_cal_req_reload_2;
        DAT_00f7e4 = 0x27;
        DAT_00f7e6 = 2;
        DAT_00f7e7 = 0x69;
        can_nm_handler(0xf7e4);
      }
      else if (cVar1 == -0x73) {
        can_req_timer_4 = can_cal_req_reload_4;
        DAT_00f7e4 = 0x27;
        DAT_00f7e6 = 4;
        DAT_00f7e7 = 0x69;
        can_nm_handler(0xf7e4);
      }
      else if (cVar1 == -0x7e) {
        can_req_timer_0 = can_cal_req_reload_0;
        can_req_timer_1 = can_cal_req_reload_1;
        can_req_timer_2 = can_cal_req_reload_2;
        can_req_timer_4 = can_cal_req_reload_4;
        DAT_00f7e4 = 0x23;
        DAT_00f7e6 = 0x6b;
        can_nm_handler(0xf7e4);
      }
      else {
        cVar1 = can_smb_err_cnt;
        can_smb_err_cnt = cVar1 + '2';
      }
    }
    else if (cVar1 == '(') {
      cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      if (cVar1 == '\0') {
        uVar3 = lib_axis_clip_flags;
        if ((uVar3 & 0x1000) != 0) {
          can_req_timer_0 = can_cal_req_reload_0;
        }
        DAT_00f7e4 = 0x27;
        DAT_00f7e6 = 0;
        DAT_00f7e7 = 0x68;
        can_nm_handler(0xf7e4);
      }
      else if (cVar1 == '\x01') {
        uVar3 = lib_axis_clip_flags;
        if ((uVar3 & 0x1000) != 0) {
          can_req_timer_1 = can_cal_req_reload_1;
        }
        DAT_00f7e4 = 0x27;
        DAT_00f7e6 = 1;
        DAT_00f7e7 = 0x68;
        can_nm_handler(0xf7e4);
      }
      else if (cVar1 == '\x02') {
        uVar3 = lib_axis_clip_flags;
        if ((uVar3 & 0x1000) != 0) {
          can_req_timer_2 = can_cal_req_reload_2;
        }
        DAT_00f7e4 = 0x27;
        DAT_00f7e6 = 2;
        DAT_00f7e7 = 0x68;
        can_nm_handler(0xf7e4);
      }
      else if (cVar1 == '\x04') {
        uVar3 = lib_axis_clip_flags;
        if ((uVar3 & 0x1000) != 0) {
          can_req_timer_4 = can_cal_req_reload_4;
        }
        DAT_00f7e4 = 0x27;
        DAT_00f7e6 = 4;
        DAT_00f7e7 = 0x68;
        can_nm_handler(0xf7e4);
      }
      else {
        cVar1 = can_smb_err_cnt;
        can_smb_err_cnt = cVar1 + '<';
      }
    }
    else {
      cVar1 = can_smb_err_cnt;
      can_smb_err_cnt = cVar1 + '\x14';
    }
  }
  else {
    cVar1 = can_smb_err_cnt;
    can_smb_err_cnt = cVar1 + '\x01';
  }
  return;
}



//////// can_app_sm_c @ 11b1c2  size 636
// callers: 11a1ec 11ba62 11aaaa 11b7d4 11a9d2

/* [med/b13] application-layer state machine C (DAT_00f7bc): on/off, builds and dispatches the
   periodic TX frames 6/7/8 */

void can_app_sm_c(ushort param_1)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  short sVar4;
  ushort uVar5;
  
  sVar4 = can_smc_state;
  if (sVar4 == 0) {
    if ((*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) == ' ') &&
       (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'o')) {
      uVar5 = can_status_flags;
      can_status_flags = uVar5 & 0x7fff;
      uVar5 = can_status_flags;
      can_status_flags = uVar5 | 0x400;
      can_tx_fill_frame7();
      can_if_handler(0xf7aa);
      can_tx_fill_frame6(0);
      can_if_handler(0xf7aa);
      can_tx_fill_frame8();
      can_if_handler(0xf7aa);
      can_smc_state = 0x20;
    }
    else {
      cVar1 = can_smc_err_cnt;
      can_smc_err_cnt = cVar1 + '\n';
    }
  }
  else if (sVar4 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x108000);
    if (cVar1 == ' ') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'n') {
        uVar5 = can_status_flags;
        can_status_flags = uVar5 & 0xfbff;
        can_tx_timer_7 = 0;
        can_tx_timer_6 = 0;
        can_tx_timer_8 = 0;
        can_smc_state = 0;
      }
      else if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000) == 'p') {
        uVar5 = can_status_flags;
        can_status_flags = uVar5 & 0x7fff;
        uVar5 = can_status_flags;
        can_status_flags = uVar5 | 0x400;
        can_tx_fill_frame7();
        can_if_handler(0xf7aa);
        can_tx_fill_frame6(1);
        can_if_handler(0xf7aa);
        can_tx_fill_frame8();
        can_if_handler(0xf7aa);
        can_smc_state = 0x20;
      }
      else {
        cVar1 = can_smc_err_cnt;
        can_smc_err_cnt = cVar1 + '\x1e';
      }
    }
    else if (cVar1 == '\x13') {
      os_far_call();
    }
    else if (cVar1 == '\x12') {
      os_far_call();
    }
    else if (cVar1 == ',') {
      cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      if (cVar1 == -0x7a) {
        can_tx_fill_frame7();
        can_if_handler(0xf7aa);
      }
      else if (cVar1 == -0x7b) {
        uVar5 = can_status_flags;
        if ((uVar5 & 0x8000) == 0) {
          DAT_00f7e0 = 0x27;
          DAT_00f7e2 = 5;
          DAT_00f7e3 = 0x65;
          can_nm_handler(0xf7e0);
        }
        else {
          uVar5 = can_status_flags;
          can_status_flags = uVar5 & 0x7fff;
        }
        can_tx_fill_frame6(0);
        can_if_handler(0xf7aa);
      }
      else if (cVar1 == -0x76) {
        can_tx_fill_frame8();
        can_if_handler(0xf7aa);
      }
      else {
        cVar1 = can_smc_err_cnt;
        can_smc_err_cnt = cVar1 + '(';
      }
    }
    else if (cVar1 == '+') {
      cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x108000);
      if (cVar1 == 'y') {
        can_buf_cfg = 0x24;
        DAT_00f7ac = 9;
        DAT_00f7ad = 2;
        DAT_00f7ae = 0;
        DAT_00f7af = 0;
        can_if_handler(0xf7aa);
      }
      else if (cVar1 == 'z') {
        bVar2 = obd_saved_resp_len;
        can_buf_cfg = 0x24;
        DAT_00f7ac = 9;
        DAT_00f7ad = bVar2 + 1;
        for (uVar5 = 1; (byte)uVar5 <= bVar2; uVar5 = (ushort)(byte)((byte)uVar5 + 1)) {
          (&DAT_00f7ad)[uVar5] = (&obd_saved_resp_len)[uVar5];
        }
        uVar3 = can_nm_seq;
        (&DAT_00f7ad)[uVar5] = uVar3;
        can_if_handler(0xf7aa);
      }
      else if (cVar1 == '{') {
        can_buf_cfg = 0x24;
        DAT_00f7ac = 9;
        DAT_00f7ad = 3;
        uVar3 = can_nm_seq;
        DAT_00f7ae = uVar3;
        uVar3 = obd_saved_resp_buf;
        DAT_00f7af = uVar3;
        DAT_00f7b0 = 0;
        can_if_handler(0xf7aa);
      }
      else {
        cVar1 = can_smc_err_cnt;
        can_smc_err_cnt = cVar1 + '2';
      }
    }
    else {
      cVar1 = can_smc_err_cnt;
      can_smc_err_cnt = cVar1 + '\x14';
    }
  }
  else {
    cVar1 = can_smc_err_cnt;
    can_smc_err_cnt = cVar1 + '\x01';
  }
  return;
}



//////// can_rx_frame0 @ 11b43e  size 150
// callers: 

/* [med/b13] decode received config frame object 0 into 0xF697..0xF699 */

void can_rx_frame0(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  can_buf_cfg = 0x25;
  DAT_00f7ac = 0;
  can_if_handler(0xf7aa);
  bVar1 = DAT_00f7ad;
  if (bVar1 < 7) {
    DAT_00f697 = 0xf;
    DAT_00f698 = 0xc;
    DAT_00f699 = 0xf0;
    bVar1 = DAT_00f7ad;
    if (bVar1 != 0) {
      uVar2 = DAT_00f7ae;
      DAT_00f697 = uVar2;
      if ((1 < bVar1) && (2 < bVar1)) {
        uVar2 = DAT_00f7b0;
        DAT_00f698 = uVar2;
        if (3 < bVar1) {
          uVar2 = DAT_00f7b1;
          DAT_00f699 = uVar2;
        }
      }
    }
  }
  else {
    uVar2 = DAT_00f7ae;
    DAT_00f697 = uVar2;
    uVar2 = DAT_00f7b0;
    DAT_00f698 = uVar2;
    uVar2 = DAT_00f7b1;
    DAT_00f699 = uVar2;
  }
  DAT_00f7cc = 0x28;
  DAT_00f7ce = 0;
  can_app_sm_b(0xf7cc);
  return;
}



//////// can_rx_frame1 @ 11b4d4  size 118
// callers: 

/* [med/b13] decode received config frame object 1 into 0xF69A/0xF69B */

void can_rx_frame1(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  can_buf_cfg = 0x25;
  DAT_00f7ac = 1;
  can_if_handler(0xf7aa);
  bVar1 = DAT_00f7ad;
  if (bVar1 < 8) {
    DAT_00f69a = 0;
    DAT_00f69b = 0xff;
    bVar1 = DAT_00f7ad;
    if (bVar1 != 0) {
      uVar2 = DAT_00f7ae;
      DAT_00f69a = uVar2;
      if (((1 < bVar1) && (2 < bVar1)) && (3 < bVar1)) {
        uVar2 = DAT_00f7b1;
        DAT_00f69b = uVar2;
      }
    }
  }
  else {
    uVar2 = DAT_00f7ae;
    DAT_00f69a = uVar2;
    uVar2 = DAT_00f7b1;
    DAT_00f69b = uVar2;
  }
  DAT_00f7cc = 0x28;
  DAT_00f7ce = 1;
  can_app_sm_b(0xf7cc);
  return;
}



//////// can_rx_frame2 @ 11b54a  size 128
// callers: 

/* WARNING: Removing unreachable block (ram,0x11b5a6) */
/* [med/b13] decode received config frame object 2 into 0xF69C..0xF6A1 */

void can_rx_frame2(void)

{
  undefined1 uVar1;
  byte bVar2;
  
  can_buf_cfg = 0x25;
  DAT_00f7ac = 2;
  can_if_handler(0xf7aa);
  bVar2 = DAT_00f7ad;
  if (bVar2 < 6) {
    uVar1 = DAT_00f6a1;
    DAT_00f6a1 = 1;
  }
  else {
    uVar1 = DAT_00f7ae;
    DAT_00f69c = uVar1;
    uVar1 = DAT_00f7af;
    immo_alt_line_buf = uVar1;
    uVar1 = DAT_00f7b0;
    DAT_00f69e = uVar1;
    uVar1 = DAT_00f7b1;
    DAT_00f69f = uVar1;
    uVar1 = DAT_00f7b2;
    DAT_00f6a0 = uVar1;
    uVar1 = DAT_00f7b3;
    DAT_00f6a1 = uVar1;
  }
  DAT_00f7cc = 0x28;
  DAT_00f7ce = 2;
  can_app_sm_b(0xf7cc);
  return;
}



//////// can_rx_frame3 @ 11b5ca  size 78
// callers: 

/* [med/b13] decode received config frame object 3 into 0xF6A2/0xF6A3, then call 0x12AE62 */

void can_rx_frame3(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  
  can_buf_cfg = 0x25;
  DAT_00f7ac = 3;
  can_if_handler(0xf7aa);
  bVar1 = DAT_00f7ad;
  if (bVar1 < 2) {
    diag_reset_cmd_byte1 = 0xff;
    diag_reset_cmd_byte2 = 0xff;
    cVar2 = DAT_00f7ad;
    if (cVar2 != '\0') {
      uVar3 = DAT_00f7ae;
      diag_reset_cmd_byte1 = uVar3;
    }
  }
  else {
    uVar3 = DAT_00f7ae;
    diag_reset_cmd_byte1 = uVar3;
    uVar3 = DAT_00f7af;
    diag_reset_cmd_byte2 = uVar3;
  }
  diag_ecu_reset_service();
  return;
}



//////// can_rx_vehicle_speed @ 11b618  size 76
// callers: 

/* [med/q_io] CAN message object 4 (ID 0x77A) receive -> vehicle speed 0xF7A2; used only when cal
   0x341.6=1 (inactive here, wired VSS used) */

void can_rx_vehicle_speed(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  
  can_buf_cfg = 0x25;
  DAT_00f7ac = 4;
  can_if_handler(0xf7aa);
  bVar1 = DAT_00f7ad;
  if (bVar1 < 2) {
    vss_can_speed_raw = 0xffff;
  }
  else {
    uVar2 = DAT_00f7ae;
    uVar3 = DAT_00f7af;
    vss_can_speed_raw = CONCAT11(uVar2,uVar3);
  }
  DAT_00f7cc = 0x28;
  DAT_00f7ce = 4;
  can_app_sm_b(0xf7cc);
  return;
}



//////// can_nm_wakeup @ 11b664  size 34
// callers: 

/* [med/b13] builds NM frame (code 0x27 object5=100) and sets status flag FD54.15 */

void can_nm_wakeup(void)

{
  ushort uVar1;
  
  DAT_00f7e0 = 0x27;
  DAT_00f7e2 = 5;
  DAT_00f7e3 = 100;
  can_nm_handler(0xf7e0);
  uVar1 = can_status_flags;
  can_status_flags = uVar1 | 0x8000;
  return;
}



//////// can_rx_frame5 @ 11b686  size 72
// callers: 

/* [med/b13] decode received frame object 5 (variable length) into 0xF6B1.., set boot/flags bits */

void can_rx_frame5(void)

{
  byte bVar1;
  ushort uVar2;
  
  can_buf_cfg = 0x25;
  DAT_00f7ac = 5;
  can_if_handler(0xf7aa);
  bVar1 = DAT_00f7ad;
  obd_saved_resp_len = bVar1 - 1;
  for (uVar2 = 1; (byte)uVar2 <= bVar1; uVar2 = (ushort)(byte)((byte)uVar2 + 1)) {
    (&obd_saved_resp_len)[uVar2] = (&DAT_00f7ad)[uVar2];
  }
  uVar2 = can_status_flags;
  can_status_flags = uVar2 | 0x10;
  uVar2 = boot_mode_bits;
  boot_mode_bits = uVar2 | 0x80;
  uVar2 = boot_mode_bits;
  boot_mode_bits = uVar2 & 0xffbf;
  return;
}



//////// can_timeout_8ms @ 11b6ce  size 158
// callers: 13dc7c

/* [med/b13] 8 ms hook: decrement network request watchdog counters, re-send NM frames on timeout */

void can_timeout_8ms(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = lib_axis_clip_flags;
  if ((uVar3 & 0x1000) != 0) {
    uVar3 = can_status_flags;
    if (((uVar3 & 0x80) != 0) && (bVar1 = can_node_lost_bits_a, (bVar1 & 2) != 0)) {
      cVar2 = can_req_timer_1;
      if (cVar2 == '\0') {
        DAT_00f7c4 = 0x2c;
        DAT_00f7c6 = 0x87;
        can_app_sm_b(0xf7c4);
      }
      else {
        can_req_timer_1 = cVar2 + -1;
      }
    }
    uVar3 = can_status_flags;
    if (((uVar3 & 0x100) != 0) && (bVar1 = can_node_lost_bits_a, (bVar1 & 8) != 0)) {
      cVar2 = can_req_timer_2;
      if (cVar2 == '\0') {
        DAT_00f7c4 = 0x2c;
        DAT_00f7c6 = 0x88;
        can_app_sm_b(0xf7c4);
      }
      else {
        can_req_timer_2 = cVar2 + -1;
      }
    }
    uVar3 = can_status_flags;
    if (((uVar3 & 0x200) != 0) && (bVar1 = can_node_lost_bits_a, (bVar1 & 4) != 0)) {
      cVar2 = can_req_timer_4;
      if (cVar2 != '\0') {
        can_req_timer_4 = cVar2 + -1;
        return;
      }
      DAT_00f7c4 = 0x2c;
      DAT_00f7c6 = 0x8d;
      can_app_sm_b(0xf7c4);
    }
  }
  return;
}



//////// can_timeout_32ms @ 11b76c  size 56
// callers: 13dca4

/* [med/b13] 32 ms hook: network request watchdog for one channel, re-send NM frame on timeout */

void can_timeout_32ms(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = can_status_flags;
  if ((((uVar3 & 0x40) != 0) && (uVar3 = lib_axis_clip_flags, (uVar3 & 0x1000) != 0)) &&
     (bVar1 = can_node_lost_bits_b, (bVar1 & 1) != 0)) {
    cVar2 = can_req_timer_0;
    if (cVar2 != '\0') {
      can_req_timer_0 = cVar2 + -1;
      return;
    }
    DAT_00f7c4 = 0x2c;
    DAT_00f7c6 = 0x83;
    can_app_sm_b(0xf7c4);
  }
  return;
}



//////// can_timeout_128ms @ 11b7a4  size 48
// callers: 13dcc0

/* [med/b13] 128 ms hook: network request watchdog, re-send NM frame on timeout */

void can_timeout_128ms(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = can_status_flags;
  if (((uVar2 & 0x20) != 0) && (uVar2 = lib_axis_clip_flags, (uVar2 & 0x1000) == 0)) {
    cVar1 = can_req_timer_x;
    if (cVar1 != '\0') {
      can_req_timer_x = cVar1 + -1;
      return;
    }
    DAT_00f7c4 = 0x2c;
    DAT_00f7c6 = 0x82;
    can_app_sm_b(0xf7c4);
  }
  return;
}



//////// can_tx_build_10ms @ 11b7d4  size 282
// callers: 1388c2

/* [med/b13] 10 ms task (task8): sample TPS, build engine status bytes and schedule periodic TX
   frames */

void can_tx_build_10ms(void)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar1 = can_status_flags;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = can_status_flags;
    can_status_flags = uVar1 | 0x2000;
    goto LAB_11b826;
  }
  uVar1 = adc_ch4_tps;
  uVar1 = uVar1 & 0x3ff;
  can_tps_scaled = (char)(uVar1 >> 2);
  uVar5 = can_tps_lo_thr;
  if (uVar1 < uVar5) {
LAB_11b7f6:
    uVar1 = can_status_flags;
    can_status_flags = uVar1 | 0x4000;
  }
  else {
    uVar5 = can_tps_hi_thr;
    uVar6 = can_tps_hi_thr;
    if (uVar1 != uVar6 && uVar5 <= uVar1) goto LAB_11b7f6;
    uVar1 = can_status_flags;
    can_status_flags = uVar1 & 0xbfff;
  }
  uVar1 = can_status_flags;
  if (((uVar1 & 4) == 0) || (uVar1 = can_status_flags, (uVar1 & 8) == 0)) {
    uVar1 = can_status_flags;
    if ((uVar1 & 0x4000) == 0) {
      uVar3 = can_tps_scaled;
      DAT_00f68a = uVar3;
    }
    else {
      DAT_00f68a = 0xfe;
    }
  }
  else {
    DAT_00f68a = 0xff;
  }
  uVar1 = can_status_flags;
  can_status_flags = uVar1 & 0xdfff;
LAB_11b826:
  uVar1 = sync_status;
  if ((uVar1 & 0x100) == 0) {
    can_tps_out_word = 0;
  }
  else {
    uVar1 = can_status_flags;
    if ((uVar1 & 2) == 0) {
      cVar2 = can_tps_timer;
      if (cVar2 == '\0') {
        can_tps_out_word = 0;
      }
      else {
        cVar2 = can_tps_timer;
        can_tps_timer = cVar2 + -1;
      }
    }
    else {
      uVar1 = can_status_flags;
      can_status_flags = uVar1 & 0xfffd;
      can_tps_timer = can_cal_tps_timer;
      uVar1 = can_tps_tx_word;
      if (can_cal_tps_thr < uVar1) {
        uVar4 = can_tps_tx_word;
        can_tps_out_word = uVar4;
      }
      else {
        can_tps_out_word = 0;
      }
    }
  }
  uVar1 = can_status_flags;
  if ((uVar1 & 0x400) != 0) {
    cVar2 = can_tx_timer_7;
    if (cVar2 != '\0') {
      can_tx_timer_7 = cVar2 + -1;
    }
    cVar2 = can_tx_timer_7;
    if (cVar2 == '\0') {
      DAT_00f7d0 = 0x2c;
      DAT_00f7d2 = 0x86;
      can_app_sm_c(0xf7d0);
    }
    cVar2 = can_tx_timer_6;
    if (cVar2 != '\0') {
      can_tx_timer_6 = cVar2 + -1;
    }
    cVar2 = can_tx_timer_6;
    if (cVar2 == '\0') {
      DAT_00f7d0 = 0x2c;
      DAT_00f7d2 = 0x85;
      can_app_sm_c(0xf7d0);
    }
    cVar2 = can_tx_timer_8;
    if (cVar2 != '\0') {
      can_tx_timer_8 = cVar2 + -1;
    }
    cVar2 = can_tx_timer_8;
    if (cVar2 == '\0') {
      DAT_00f7d0 = 0x2c;
      DAT_00f7d2 = 0x8a;
      can_app_sm_c(0xf7d0);
    }
  }
  return;
}



//////// can_tx_fill_frame7 @ 11b8ee  size 92
// callers: 11b1c2

/* [med/b13] fill TX frame object 7 (engine data: 0xF7EC word, 0xF689/0xF68A/0xF68B) and reload its
   period */

void can_tx_fill_frame7(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 uVar3;
  
  can_tx_timer_7 = DAT_11081c;
  diag_comm_mode_select();
  can_buf_cfg = 0x24;
  DAT_00f7ac = 7;
  DAT_00f7ad = DAT_11081d;
  uVar3 = can_tps_out_word;
  DAT_00f7ae = (char)((ushort)uVar3 >> 8);
  uVar1 = can_tps_out_word._0_1_;
  DAT_00f7af = uVar1;
  uVar1 = DAT_00f689;
  DAT_00f7b0 = uVar1;
  uVar1 = DAT_00f68a;
  DAT_00f7b1 = uVar1;
  cVar2 = diag_comm_mode;
  DAT_00f7b2 = cVar2 << 6;
  DAT_00f7b3 = 0xff;
  DAT_00f7b4 = 0xff;
  return;
}



//////// can_tx_fill_frame6 @ 11b94a  size 188
// callers: 11b1c2

/* [med/b13] fill TX frame object 6 (status/flag byte packing from FD52/FD54, 0xF68C..0xF68F) */

void can_tx_fill_frame6(undefined2 param_1)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  
  if ((char)param_1 == '\0') {
    can_tx_timer_6 = DAT_11080c;
    inst_signals_update(param_1);
  }
  can_buf_cfg = 0x24;
  DAT_00f7ac = 6;
  DAT_00f7ad = DAT_11080d;
  uVar1 = DAT_00f68c;
  DAT_00f7ae = uVar1;
  uVar1 = out_fuel_count2;
  DAT_00f7af = uVar1;
  DAT_00f7b0 = 0xff;
  uVar3 = lib_axis_clip_flags;
  if ((uVar3 & 0x1000) == 0) {
    bVar4 = 0;
  }
  else {
    bVar4 = 0x80;
  }
  bVar2 = can_tx_state_f68e;
  uVar3 = can_status_flags;
  if ((uVar3 & 1) == 0) {
    bVar5 = 0;
  }
  else {
    bVar5 = 8;
  }
  uVar3 = lib_axis_clip_flags;
  DAT_00f7b1 = bVar4 | (bVar2 & 3) << 5 | bVar5 | (uVar3 & 0x2000) != 0;
  bVar4 = inst_engine_run_state;
  DAT_00f7b2 = can_cal_frame6_cfg << 5 | bVar4 & 3;
  DAT_00f7b3 = 0xff;
  uVar3 = lib_axis_clip_flags;
  if ((uVar3 & 0x8000) == 0) {
    bVar4 = 0;
  }
  else {
    bVar4 = 2;
  }
  uVar3 = lib_axis_clip_flags;
  DAT_00f7b4 = bVar4 | (uVar3 & 0x4000) != 0;
  DAT_00f7b5 = 0xff;
  uVar3 = lib_axis_clip_flags;
  lib_axis_clip_flags = uVar3 & 0xbfff;
  return;
}



//////// can_tx_fill_frame8 @ 11ba06  size 92
// callers: 11b1c2

/* [med/b13] fill TX frame object 8 (0xF690..0xF696) and reload its period counter */

void can_tx_fill_frame8(void)

{
  undefined1 uVar1;
  
  can_tx_timer_8 = DAT_11082c;
  diag_tick_wrap_13d7e8();
  can_buf_cfg = 0x24;
  DAT_00f7ac = 8;
  DAT_00f7ad = DAT_11082d;
  uVar1 = immo_alt_tx_status;
  DAT_00f7ae = uVar1;
  uVar1 = immo_alt_tx_buf;
  DAT_00f7af = uVar1;
  uVar1 = DAT_00f692;
  DAT_00f7b0 = uVar1;
  uVar1 = DAT_00f693;
  DAT_00f7b1 = uVar1;
  uVar1 = DAT_00f694;
  DAT_00f7b2 = uVar1;
  uVar1 = DAT_00f695;
  DAT_00f7b3 = uVar1;
  uVar1 = DAT_00f696;
  DAT_00f7b4 = uVar1;
  return;
}



//////// can_send_status_frame @ 11ba62  size 48
// callers: 11aaaa 11bc4e

/* [med/b13] dispatch a status frame (code 0x20) to both app state machines B and C */

void can_send_status_frame(undefined1 param_1)

{
  DAT_00f7d4 = 0x20;
  DAT_00f7d6 = param_1;
  can_app_sm_c(0xf7d4);
  DAT_00f7c8 = 0x20;
  DAT_00f7ca = param_1;
  can_app_sm_b(0xf7c8);
  return;
}



//////// can_lamp_update @ 11ba92  size 146
// callers: 11bbcc 11bb34 11aaaa 11bb62

/* [low/b13] warning-lamp latch manager: apply lamp commands 'd'/'f'/'h'/'j'/' ' into NVM latch RAM
   0xE634.. */

void can_lamp_update(ushort param_1,undefined2 param_2)

{
  ushort uVar1;
  char cVar2;
  
  cVar2 = (char)param_2;
  if (cVar2 == 'd') {
    uVar1 = can_status_flags;
    if ((uVar1 & 0x800) == 0) {
      diag_cnt_decay_floor(0xe635,param_2);
      uVar1 = can_status_flags;
      can_status_flags = uVar1 | 0x800;
    }
    can_lamp_latch_group();
  }
  else if (cVar2 == 'h') {
    if (*(char *)((uint3)((param_1 & 0xff) - 0x5f2 & 0x3fff) + 0x108000) == '\0') {
      diag_cnt_decay_floor((param_1 & 0xff) + 0xe636,param_2);
      (&can_lamp_active_arr)[param_1 & 0xff] = 1;
    }
    can_lamp_latch_group();
  }
  else if (cVar2 == 'f') {
    uVar1 = can_status_flags;
    can_status_flags = uVar1 | 0x800;
    can_lamp_latch_b = can_fault_age_init;
  }
  else if (cVar2 == ' ') {
    uVar1 = can_status_flags;
    can_status_flags = uVar1 | 0x1000;
    can_fault_age_bus = can_fault_age_init;
  }
  else if (cVar2 == 'j') {
    (&can_lamp_active_arr)[param_1 & 0xff] = 1;
    (&can_lamp_latch_arr)[param_1 & 0xff] = can_fault_age_init;
  }
  return;
}



//////// can_lamp_latch_group @ 11bb24  size 16
// callers: 11ba92 11aaaa

/* [low/b13] latch network lamp group once into NVM byte 0xE634 (guarded by FD54.12) */

void can_lamp_latch_group(void)

{
  ushort uVar1;
  
  uVar1 = can_status_flags;
  if ((uVar1 & 0x1000) == 0) {
    diag_cnt_decay_floor(0xe634);
    uVar1 = can_status_flags;
    can_status_flags = uVar1 | 0x1000;
  }
  return;
}



//////// can_lamp_decay @ 11bb34  size 46
// callers: 11aaaa

/* [low/b13] decays a lamp timer (0xF6A4) by cal step and clears a pending lamp flag */

void can_lamp_decay(void)

{
  byte bVar1;
  short sVar2;
  
  sVar2 = can_tx_err_state;
  if (sVar2 != 0) {
    can_tx_err_state = 0;
    can_lamp_update(DAT_110890,0);
  }
  bVar1 = diag_dbnc_blk;
  if (can_tx_err_decay < bVar1) {
    diag_dbnc_blk = bVar1 - can_tx_err_decay;
    return;
  }
  diag_dbnc_blk = 0;
  return;
}



//////// can_lamp_init_all @ 11bb62  size 106
// callers: 11aaaa

/* [low/b13] initialise all warning-lamp state (0xF6A5.., 0xF6AB[5]=0x69) and push initial lamp
   commands */

void can_lamp_init_all(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  can_nm_sub_cnt = 0;
  DAT_00f6a5 = 0;
  diag_dbnc_blk = 0;
  uVar3 = 0;
  do {
    (&DAT_00f6a6)[uVar3] = 0;
    bVar1 = (char)uVar3 + 1;
    uVar3 = (ushort)bVar1;
  } while (bVar1 < 5);
  DAT_00f6a9 = 0xff;
  DAT_00e639 = 0xff;
  can_tx_err_state = 0;
  DAT_00f6b0 = 0x65;
  uVar3 = 0;
  do {
    (&DAT_00f6ab)[uVar3] = 0x69;
    bVar1 = (char)uVar3 + 1;
    uVar3 = (ushort)bVar1;
  } while (bVar1 < 5);
  uVar3 = 0;
  do {
    can_lamp_update(uVar3,(&DAT_00f6ab)[uVar3]);
    bVar1 = (char)uVar3 + 1;
    uVar3 = (ushort)bVar1;
  } while (bVar1 < 5);
  uVar2 = can_tx_err_state;
  can_lamp_update(DAT_110890,uVar2);
  return;
}



//////// diag_seq_level_ramp @ 11bbcc  size 130
// callers: 11aaaa

/* [low/b14] [low/diag] sequence engine: ramp counter 0xF6A4 toward flash target 0x110891 by cal
   0x2fc8, drive 2-stage level 0xF7A8 (0x10->0x20) and run opcode handler 11ba92 */

short diag_seq_level_ramp(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  byte bVar4;
  
  DAT_00f7b6 = 0x1d;
  can_svc_dispatch(0xf7b6);
  if (diag_seq_incr_step < DAT_110891) {
    bVar4 = DAT_110891 - diag_seq_incr_step;
  }
  else {
    bVar4 = 0;
  }
  bVar1 = diag_dbnc_blk;
  if (bVar4 < bVar1) {
    diag_dbnc_blk = 0xff;
  }
  else {
    cVar2 = diag_dbnc_blk;
    diag_dbnc_blk = cVar2 + diag_seq_incr_step;
  }
  bVar4 = diag_dbnc_blk;
  if (bVar4 == DAT_110891) {
    sVar3 = can_tx_err_state;
    if (sVar3 == 0x20) {
      sVar3 = 0x20;
    }
    else {
      can_tx_err_state = 0x20;
      sVar3 = can_lamp_update(DAT_110890,0x20);
    }
  }
  else {
    sVar3 = can_tx_err_state;
    if (sVar3 == 0) {
      can_tx_err_state = 0x10;
      sVar3 = can_lamp_update(DAT_110890,0x10);
    }
  }
  return sVar3;
}



//////// diag_seq_event_1c @ 11bc4e  size 30
// callers: 11aaaa

/* [low/b14] [low/diag] sequence engine exit step: emit event 0x1c via 11a134, call 11ba62(0x6e),
   clear phase 0xF7BE */

void diag_seq_event_1c(void)

{
  DAT_00f7b6 = 0x1c;
  can_svc_dispatch(0xf7b6);
  can_send_status_frame(0x6e);
  can_nm_state = 0;
  return;
}



//////// diag_cnt_decay_floor @ 11bc6c  size 42
// callers: 11ba92 11bb24

/* [low/b14] [low/diag] decay an NVM event counter (RAM 0xE634.. region, mis-resolved as cal) down
   toward floor cal 0x2fcd by step cal 0x2fce */

void diag_cnt_decay_floor(ushort param_1)

{
  if (diag_cnt_floor <= *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000)) {
    if ((ushort)diag_cnt_floor + (ushort)diag_cnt_decay_step <=
        (ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000)) {
      *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) =
           *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) - diag_cnt_decay_step;
      return;
    }
    *(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) = diag_cnt_floor;
  }
  return;
}



//////// os_task11_kline @ 11bc96  size 18
// callers: 

/* [high/b14] [high/os] task bit11: boot K-line protocol service [0x212]=0x1E0C (reused) */

void os_task11_kline(void)

{
  os_far_call();
  return;
}



//////// os_boot_svc_216 @ 11bca8  size 18
// callers: 13dc66

/* [med/b14] [med/os] calls boot service [0x216] 4 ms K-line housekeeping (reused) */

void os_boot_svc_216(void)

{
  os_far_call();
  return;
}



//////// kline_proto_flags_clear @ 11bcba  size 10
// callers: 13dbe8

/* [med/b14] [med/os] clears bits 0..3 of kline_proto_flags; called by 4 ms hook chain 13dbe8 */

void kline_proto_flags_clear(void)

{
  ushort uVar1;
  
  uVar1 = kline_proto_flags;
  kline_proto_flags = uVar1 & 0xfffe;
  uVar1 = kline_proto_flags;
  kline_proto_flags = uVar1 & 0xfffd;
  uVar1 = kline_proto_flags;
  kline_proto_flags = uVar1 & 0xfffb;
  uVar1 = kline_proto_flags;
  kline_proto_flags = uVar1 & 0xfff7;
  return;
}



//////// os_wdt_reset_cnt_clear @ 11bcc4  size 6
// callers: 13dbda

/* [med/b14] [med/os] 0xE630=0 (reused) */

void os_wdt_reset_cnt_clear(void)

{
  os_reset_cnt_unexpected = 0;
  return;
}



//////// isr_trap64_fatal_reset @ 11bcca  size 24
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



//////// isr_pad_ret_1 @ 11bce2  size 2
// callers: 

/* [low/b14] [low/os] 2-byte RET pad between trap handlers (alignment) */

void isr_pad_ret_1(void)

{
  return;
}



//////// isr_trap65_fatal_reset @ 11bce4  size 24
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



//////// isr_pad_ret_2 @ 11bcfc  size 2
// callers: 

/* [low/b14] [low/os] 2-byte RET pad between trap handlers (alignment) */

void isr_pad_ret_2(void)

{
  return;
}



//////// isr_trap66_fatal_reset @ 11bcfe  size 24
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


