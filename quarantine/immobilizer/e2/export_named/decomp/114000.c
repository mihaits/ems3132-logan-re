//////// immo_line_sample_isr @ 116d18  size 42
// callers: 

/* [high/b08] CC27 ISR: sample immo line P2.10 into shift register 0xF89C, self-reload, activate
   task bit10 (keep) */

void immo_line_sample_isr(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short in_r1;
  undefined1 auStack_82 [128];
  
  sVar5 = CC27;
  CC27 = sVar5 + 0x401;
  uVar1 = P2;
  if (7 < in_r1 + 1U) {
    immo_line_sample_reg = (short)(auStack_82 + 0x80) * 2 | (uVar1 & 0x400) >> 10;
    uVar3 = os_task_overrun;
    uVar1 = os_task_pending;
    uVar4 = os_task_overrun;
    os_task_overrun = uVar4 & 0xfbff | uVar3 & 0x400 | uVar1 & 0x400;
    uVar2 = os_task_pending;
    uVar3 = os_task_enable;
    uVar1 = os_task_pending;
    os_task_pending = uVar1 & 0xfbff | uVar3 & 0x400;
  }
  return;
}



