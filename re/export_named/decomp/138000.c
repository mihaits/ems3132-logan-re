
//////// nvm_mark_save_pending @ 1380dc  size 36
// callers: 1381b0 13814a 137f18 137ce8 1381e0 138186 13829c 138100 138174 138272 1389e6 1382c8 138138 1381ce

/* [high/b32] arm FD70.7 NV-write-pending + reload delay 0xE1FD from cal 0x1CFD; param0 counts down
   and clears flag */

void nvm_mark_save_pending(char param_1)

{
  char cVar1;
  ushort uVar2;
  
  if (param_1 != '\0') {
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 | 0x80;
    nvm_save_pending_delay = nvm_save_pending_delay_init;
    return;
  }
  cVar1 = nvm_save_pending_delay;
  if (cVar1 == '\0') {
    uVar2 = diag_lamp_status;
    diag_lamp_status = uVar2 & 0xff7f;
    return;
  }
  nvm_save_pending_delay = cVar1 + -1;
  return;
}



//////// nvm_clear_group_a_full @ 138100  size 56
// callers: 123c66 137f18

/* [med/b32] clear/re-init full adaptive group then nv_checksum_update */

void nvm_clear_group_a_full(undefined2 param_1)

{
  os_reinit_idle_crank_wdt();
  os_clear_diag_counters();
  os_dispatch_group_a(param_1);
  dtc_clear_and_rebuild(param_1);
  os_wrap_128ed2(param_1);
  os_dispatch_group_b(3);
  nvm_clear_sensor_lambda_block(param_1);
  nvm_mark_save_pending(1);
  nv_checksum_update();
  return;
}



//////// nvm_clear_group_misc @ 138138  size 18
// callers: 137f18 1235a8

/* [med/b32] clear sub-block 0x12CAB4 then mark save pending */

void nvm_clear_group_misc(undefined2 param_1)

{
  os_dispatch_group_b(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_sensor_lambda_block @ 13814a  size 42
// callers: 138100 138272 137f18 13829c

/* [med/b32] aggregate clear of sensor/lambda/output sub-blocks (138174/138186/1381b0/1381ce/1382c8)
    */

void nvm_clear_sensor_lambda_block(undefined2 param_1)

{
  nvm_clear_sub_120ed6();
  nvm_clear_lambda_trim(param_1);
  nvm_clear_block_127(param_1);
  nvm_clear_sub_12ee8c(param_1);
  nvm_clear_block_outputs(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_sub_120ed6 @ 138174  size 18
// callers: 13814a 137f18

/* [med/b32] clear sub-block via 0x120ED6 then mark save pending */

void nvm_clear_sub_120ed6(undefined2 param_1)

{
  lam_adapt_nv_restore(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_lambda_trim @ 138186  size 42
// callers: 13814a 137f18 137ce8

/* [med/b32] clear lambda/fuel-trim adaptive block (12d120/12cb58/12e34c), clear FD48.0x80 */

void nvm_clear_lambda_trim(undefined2 param_1)

{
  ushort uVar1;
  
  idle_adapt_nv_save();
  idle_step_cnt_reset(param_1);
  idle_batt_adapt_reset(param_1);
  uVar1 = eep_flags_fd48;
  if ((uVar1 & 0x80) != 0) {
    idle_step_cnt_reset(4);
  }
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xff7f;
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_block_127 @ 1381b0  size 30
// callers: 13814a 137f18

/* [med/b32] clear sub-block 127e7c/1276d4/127b74 then mark save pending */

void nvm_clear_block_127(undefined2 param_1)

{
  crank_accel_adapt_de_nvm_init();
  crank_accel_adapt_ab_nvm_init(param_1);
  crank_accel_adapt_c_nvm_init(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_sub_12ee8c @ 1381ce  size 18
// callers: 13814a 137f18

/* [med/b32] clear sub-block via 0x12EE8C then mark save pending */

void nvm_clear_sub_12ee8c(undefined2 param_1)

{
  knk_adapt_reset(param_1);
  nvm_mark_save_pending(1);
  return;
}



//////// dtc_clear_and_rebuild @ 1381e0  size 48
// callers: 138100 138272 137f18 1235a8 124946 13829c

/* [med/b32] clear+rebuild DTC/active-fault structures (incl dtc_build_active_list) */

void dtc_clear_and_rebuild(undefined2 param_1)

{
  diag_clr_fdd4_mon_d_on_event();
  dtc_build_active_list(param_1);
  nvm_mark_save_pending(1);
  diag_clr_fdd4_b5_on_event(param_1);
  dtc_catmon_clear_result(param_1);
  diag_clr_fdd4_b6_on_event(param_1);
  diag_counters_reset(3);
  return;
}



//////// nvm_integrity_check @ 138210  size 52
// callers: 138a42

/* [med/b32] 512ms job: NV checksum+wrap+immo integrity watchdog, os_fatal on mismatch */

void nvm_integrity_check(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  
  nv_checksum_check();
  uVar1 = eep_flags_fd48;
  uVar3 = PSW;
  uVar2 = eep_flags_fd48;
  eep_flags_fd48 = uVar2 & 0xffdf | ((uVar3 & 0x40) >> 6) << 5;
  if ((uVar1 & 0x20) == 0x20) {
    os_fatal_64_a();
  }
  lib_clr_usr0();
  uVar1 = PSW;
  if (((((uVar1 & 0x40) != 0) || (cVar4 = immo_authorize_integrity_check(), cVar4 != '\0')) ||
      (cVar4 = nvm_write_guard_check(), cVar4 != '\0')) ||
     (cVar4 = immo_auth_state_check(), cVar4 != '\0')) {
    os_fatal_64_c();
  }
  return;
}



//////// cal_bitmask_compare @ 138244  size 46
// callers: 

/* [med/b32] compare two cal word arrays via cal[a]&(cal[b]^ram[a]); return first-mismatch flag */

ushort cal_bitmask_compare(short param_1,short param_2,ushort param_3)

{
  ushort *puVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = 0;
  while( true ) {
    if ((byte)param_3 <= (byte)uVar3) {
      return param_3 & 0xff00;
    }
    puVar1 = (ushort *)(param_1 + uVar3 * 2);
    uVar2 = *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x108000) &
            (*(ushort *)((uint3)(param_2 + uVar3 * 2 & 0x3fff) + 0x108000) ^ *puVar1);
    if (uVar2 != 0) break;
    uVar3 = (ushort)(byte)((byte)uVar3 + 1);
  }
  return CONCAT11((char)(uVar2 >> 8),1);
}



//////// nvm_clear_bank_b @ 138272  size 42
// callers: 137ce8

/* [med/b32] clear/re-init NV bank B (group 5) incl DTC rebuild, then mark save pending */

void nvm_clear_bank_b(void)

{
  os_clear_diag_counters();
  os_dispatch_group_a(5);
  dtc_clear_and_rebuild(5);
  os_wrap_128ed2(5);
  os_dispatch_group_b(5);
  nvm_clear_sensor_lambda_block(5);
  nvm_mark_save_pending(1);
  return;
}



//////// nvm_clear_bank_a @ 13829c  size 44
// callers: 137ce8

/* [med/b32] clear/re-init NV bank A (group 0) incl DTC rebuild, mark save pending,
   nv_checksum_update */

void nvm_clear_bank_a(void)

{
  os_reinit_idle_crank_wdt();
  os_clear_diag_counters();
  os_dispatch_group_a(0);
  dtc_clear_and_rebuild(0);
  os_dispatch_group_b(0);
  nvm_clear_sensor_lambda_block(0);
  nvm_mark_save_pending(1);
  nv_checksum_update();
  return;
}



//////// nvm_clear_block_outputs @ 1382c8  size 96
// callers: 13814a

/* [med/b32] clear output/actuator+aux adaptive blocks (incl ac_reset_flags), then mark save pending
    */

void nvm_clear_block_outputs(undefined2 param_1)

{
  fan_afterrun_flag_clear();
  restart_state_reset(param_1);
  ac_reset_flags(param_1);
  out_clear_fd7a2_fdd66(param_1);
  ign_altmap_latch_clear(param_1);
  cool_sm_clear_fdd4_12(param_1);
  vss_speed_flags_reset(param_1);
  vss_aux_disable(param_1);
  idle_aux_load_reset(param_1);
  load_baro_force_store(param_1);
  batt_adapt_reset(param_1);
  dtc_clear_adapt_on_fault(3);
  nvm_fdd2_clear_variant(param_1);
  extmod_reset_variant(6);
  nvm_mark_save_pending(1);
  return;
}



//////// dtc_status_array_clear @ 138328  size 44
// callers: 12c7c0

/* [high/b32] zero dtc_status_array[30] (E201) and dtc_oneshot_flags[4] (E21F), set FD48.0x100 */

void dtc_status_array_clear(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = eep_flags_fd48;
  eep_flags_fd48 = uVar2 | 0x100;
  uVar2 = eep_flags_fd48;
  eep_flags_fd48 = uVar2 & 0xfdff;
  uVar2 = 0;
  do {
    (&dtc_status_array)[uVar2] = 0;
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 0x1e);
  uVar2 = 0;
  do {
    (&dtc_oneshot_flags)[uVar2] = 0;
    bVar1 = (char)uVar2 + 1;
    uVar2 = (ushort)bVar1;
  } while (bVar1 < 4);
  return;
}



//////// diag_set_mode_fd48_200 @ 138354  size 6
// callers: 12c8a2

/* [high/b32] set FD48.0x200, clear FD48.0x100 (reset-list mode select) */

void diag_set_mode_fd48_200(void)

{
  ushort uVar1;
  
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 | 0x200;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xfeff;
  return;
}



//////// dtc_scan_and_latch @ 13835a  size 266
// callers: 

/* [med/b32] scan 30-entry fault table + one-shots, latch confirmed DTC code into E200 and set
   lamp-latch FD48.0x400 */

undefined4 dtc_scan_and_latch(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 in_r4;
  byte bVar4;
  short sVar3;
  undefined2 in_r5;
  undefined1 uVar6;
  ushort uVar5;
  ushort uVar7;
  
  uVar7 = eep_flags_fd48;
  eep_flags_fd48 = uVar7 & 0xfbff;
  uVar7 = DAT_00fd78;
  uVar6 = (undefined1)((ushort)in_r5 >> 8);
  if ((uVar7 & 0x400) == 0) {
    dtc_oneshot_flags = 0;
  }
  else {
    cVar1 = dtc_oneshot_flags;
    in_r4 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
    if (cVar1 == '\0') {
      uVar7 = eep_flags_fd48;
      eep_flags_fd48 = uVar7 | 0x400;
      dtc_latched_code = *(undefined1 *)((uint3)DAT_111f96 + 0x11119d);
      dtc_oneshot_flags = 1;
      return CONCAT22(CONCAT11(uVar6,*(undefined1 *)((uint3)DAT_111f96 + 0x11119d)),
                      CONCAT11((char)(DAT_111f96 >> 8),1));
    }
  }
  uVar7 = DAT_00fd78;
  if ((uVar7 & 0x200) == 0) {
    DAT_00e220 = 0;
  }
  else {
    cVar1 = DAT_00e220;
    in_r4 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
    if (cVar1 == '\0') {
      uVar7 = eep_flags_fd48;
      eep_flags_fd48 = uVar7 | 0x400;
      dtc_latched_code = *(undefined1 *)((uint3)DAT_111f98 + 0x11119d);
      DAT_00e220 = 1;
      return CONCAT22(CONCAT11(uVar6,*(undefined1 *)((uint3)DAT_111f98 + 0x11119d)),
                      CONCAT11((char)(DAT_111f98 >> 8),1));
    }
  }
  uVar7 = DAT_00fd42;
  if ((uVar7 & 0x10) == 0) {
    DAT_00e222 = 0;
  }
  else {
    cVar1 = DAT_00e222;
    in_r4 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
    if (cVar1 == '\0') {
      uVar7 = eep_flags_fd48;
      eep_flags_fd48 = uVar7 | 0x400;
      dtc_latched_code = 0x1f;
      DAT_00e222 = 1;
      return CONCAT22(CONCAT11(uVar6,0x1f),in_r4);
    }
  }
  uVar7 = DAT_00fd78;
  if ((uVar7 & 0x100) == 0) {
    DAT_00e221 = 0;
  }
  else {
    cVar1 = DAT_00e221;
    in_r4 = CONCAT11((char)((ushort)in_r4 >> 8),cVar1);
    if (cVar1 == '\0') {
      uVar7 = eep_flags_fd48;
      eep_flags_fd48 = uVar7 | 0x400;
      dtc_latched_code = *(undefined1 *)((uint3)DAT_111f9a + 0x11119d);
      DAT_00e221 = 1;
      return CONCAT22(CONCAT11(uVar6,*(undefined1 *)((uint3)DAT_111f9a + 0x11119d)),
                      CONCAT11((char)(DAT_111f9a >> 8),1));
    }
  }
  uVar7 = DAT_00fd3a;
  if ((uVar7 & 0x20) != 0) {
    uVar7 = eep_flags_fd48;
    eep_flags_fd48 = uVar7 | 0x400;
    dtc_latched_code = 0xfe;
    return CONCAT22(in_r5,CONCAT11((char)((ushort)in_r4 >> 8),0xfe));
  }
  uVar7 = DAT_00fd50;
  if ((((uVar7 & 0x1000) != 0) && (uVar7 = DAT_00fd76, (uVar7 & 2) != 0)) &&
     (uVar7 = eng_throttle_flags, (uVar7 & 0x20) == 0)) {
    uVar7 = eep_flags_fd48;
    eep_flags_fd48 = uVar7 | 0x400;
    dtc_latched_code = 0xff;
    return CONCAT22(in_r5,in_r4);
  }
  uVar7 = 0;
  do {
    bVar4 = *(byte *)((uint3)(uVar7 << 1) + 0x1111e8);
    uVar5 = (&DAT_00fd90)[*(byte *)((uint3)(ushort)bVar4 + 0x112132)] &
            *(ushort *)((uint3)bVar4 * 2 + 0x11216e);
    bVar4 = (byte)(((ushort)bVar4 << 1) >> 8);
    if (uVar5 == 0) {
      sVar3 = (ushort)bVar4 << 8;
      (&dtc_status_array)[uVar7] = 0;
    }
    else {
      cVar1 = *(char *)((uint3)(uVar7 + 0xe201 & 0x3fff) + 0x108000);
      sVar3 = CONCAT11(bVar4,cVar1);
      if ((cVar1 == '\0') && (uVar2 = eep_flags_fd48, (uVar2 & 0x400) == 0)) {
        uVar6 = *(undefined1 *)((uint3)*(byte *)((uint3)(uVar7 << 1) + 0x1111e7) + 0x11119d);
        uVar5 = CONCAT11((char)(uVar5 >> 8),uVar6);
        dtc_latched_code = uVar6;
        uVar2 = eep_flags_fd48;
        eep_flags_fd48 = uVar2 | 0x400;
        sVar3 = 1;
        *(undefined1 *)((uint3)(uVar7 + 0xe201 & 0x3fff) + 0x108000) = 1;
      }
    }
    uVar7 = uVar7 + 1;
  } while (uVar7 < 0x1e);
  return CONCAT22(uVar5,sVar3);
}



//////// lamp_fault_priority_a @ 138464  size 40
// callers: 

/* [med/b32] warning-lamp fault-source priority state machine variant A (via table 0x111F46 per cal
   0x33D) */

void lamp_fault_priority_a(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 0xff;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = diag_mon_sched_sel;
    switch(uVar2) {
    case 1:
      uVar3 = DAT_00fd38;
      if (((uVar3 & 0x4000) == 0) && (cVar1 = diag_catmon_delay, cVar1 == '\0')) {
        uVar4 = 1;
      }
      break;
    case 2:
      uVar3 = DAT_00fd38;
      if (((uVar3 & 0x2000) == 0) && (uVar3 = dtc_control_word, (uVar3 & 0x2000) != 0)) {
        uVar4 = 2;
      }
      break;
    case 3:
      uVar3 = DAT_00fd38;
      if (((uVar3 & 0x8000) == 0) && (uVar3 = dtc_control_word, (uVar3 & 8) != 0)) {
        uVar4 = 3;
      }
      break;
    case 4:
      uVar3 = DAT_00fd38;
      if ((uVar3 & 0x1000) == 0) {
        uVar4 = 4;
      }
      break;
    case 5:
      uVar3 = immo_status_word;
      if ((uVar3 & 1) != 0) {
        uVar4 = 5;
      }
      break;
    default:
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x400) != 0) {
        uVar4 = 0;
      }
      break;
    case 10:
      cVar1 = lamp_fault_debounce;
      if ((cVar1 == '\0') && (uVar3 = flags_fd1e, (uVar3 & 0x1000) != 0)) {
        uVar4 = 10;
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 & 0xfeff;
      }
      break;
    case 0xb:
      cVar1 = lamp_fault_debounce;
      if (cVar1 == '\0') {
        uVar4 = 0xb;
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 & 0xfdff;
      }
    }
  }
  diag_mon_sched_done = uVar4;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar3 = eep_flags_fd48;
    if ((uVar3 & 0x100) == 0) {
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x200) == 0) {
        uVar3 = DAT_00fd38;
        if ((uVar3 & 0x4000) == 0) {
          uVar3 = DAT_00fd38;
          if ((uVar3 & 0x2000) == 0) {
            uVar3 = DAT_00fd38;
            if ((uVar3 & 0x8000) == 0) {
              uVar3 = DAT_00fd38;
              if ((uVar3 & 0x1000) == 0) {
                uVar3 = flags_fd16;
                if ((uVar3 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case10 @ 13848c  size 16
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 10) of lamp_fault_priority_a 0x138464 */

void switchD_13848a::lamp_fault_priority_a_case10(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  cVar1 = lamp_fault_debounce;
  if ((cVar1 == '\0') && (uVar2 = flags_fd1e, (uVar2 & 0x1000) != 0)) {
    unaff_RL6 = 10;
    uVar2 = eep_flags_fd48;
    eep_flags_fd48 = uVar2 & 0xfeff;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case11 @ 13849c  size 12
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 11) of lamp_fault_priority_a 0x138464 */

void switchD_13848a::lamp_fault_priority_a_case11(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  cVar1 = lamp_fault_debounce;
  if (cVar1 == '\0') {
    unaff_RL6 = 0xb;
    uVar2 = eep_flags_fd48;
    eep_flags_fd48 = uVar2 & 0xfdff;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case1 @ 1384a8  size 14
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 1) of lamp_fault_priority_a 0x138464 */

void switchD_13848a::lamp_fault_priority_a_case1(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd38;
  if (((uVar2 & 0x4000) == 0) && (cVar1 = diag_catmon_delay, cVar1 == '\0')) {
    unaff_RL6 = 1;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case2 @ 1384b6  size 12
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 2) of lamp_fault_priority_a 0x138464 */

void switchD_13848a::lamp_fault_priority_a_case2(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd38;
  if (((uVar2 & 0x2000) == 0) && (uVar2 = dtc_control_word, (uVar2 & 0x2000) != 0)) {
    unaff_RL6 = 2;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case3 @ 1384c2  size 12
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 3) of lamp_fault_priority_a 0x138464 */

void switchD_13848a::lamp_fault_priority_a_case3(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd38;
  if (((uVar2 & 0x8000) == 0) && (uVar2 = dtc_control_word, (uVar2 & 8) != 0)) {
    unaff_RL6 = 3;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case4 @ 1384ce  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 4) of lamp_fault_priority_a 0x138464 */

void switchD_13848a::lamp_fault_priority_a_case4(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd38;
  if ((uVar2 & 0x1000) == 0) {
    unaff_RL6 = 4;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case5 @ 1384d6  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 5, immo) of lamp_fault_priority_a 0x138464 */

void switchD_13848a::lamp_fault_priority_a_case5(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = immo_status_word;
  if ((uVar2 & 1) != 0) {
    unaff_RL6 = 5;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_a_case0 @ 1384de  size 144
// callers: 

/* [high/b32] Ghidra switch-case fragment (default/case 0) of lamp_fault_priority_a 0x138464 */

void switchD_13848a::lamp_fault_priority_a_case0(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = eep_flags_fd48;
  if ((uVar2 & 0x400) != 0) {
    unaff_RL6 = 0;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b @ 13856e  size 40
// callers: 

/* [med/b32] warning-lamp fault-source priority state machine variant B (via table 0x111F46 per cal
   0x33D) */

void lamp_fault_priority_b(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 0xff;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = diag_mon_sched_sel;
    switch(uVar2) {
    case 1:
      uVar3 = DAT_00fd3a;
      if ((uVar3 & 0x1000) != 0) {
        uVar4 = 1;
      }
      break;
    case 2:
      uVar3 = dtc_control_word;
      if ((uVar3 & 0x800) != 0) {
        uVar4 = 2;
      }
      break;
    case 3:
      uVar3 = DAT_00fd76;
      if ((uVar3 & 0x1000) != 0) {
        uVar4 = 3;
      }
      break;
    case 4:
      uVar3 = DAT_00fd76;
      if ((uVar3 & 0x4000) != 0) {
        uVar4 = 4;
      }
      break;
    case 5:
      uVar3 = immo_status_word;
      if ((uVar3 & 1) != 0) {
        uVar4 = 5;
      }
      break;
    default:
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x400) != 0) {
        uVar4 = 0;
      }
      break;
    case 10:
      cVar1 = lamp_fault_debounce;
      if ((cVar1 == '\0') && (uVar3 = flags_fd1e, (uVar3 & 0x1000) != 0)) {
        uVar4 = 10;
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 & 0xfeff;
      }
      break;
    case 0xb:
      cVar1 = lamp_fault_debounce;
      if (cVar1 == '\0') {
        uVar4 = 0xb;
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 & 0xfdff;
      }
    }
  }
  diag_mon_sched_done = uVar4;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar3 = eep_flags_fd48;
    if ((uVar3 & 0x100) == 0) {
      uVar3 = eep_flags_fd48;
      if ((uVar3 & 0x200) == 0) {
        uVar3 = DAT_00fd38;
        if ((uVar3 & 0x4000) == 0) {
          uVar3 = DAT_00fd38;
          if ((uVar3 & 0x2000) == 0) {
            uVar3 = DAT_00fd38;
            if ((uVar3 & 0x8000) == 0) {
              uVar3 = DAT_00fd38;
              if ((uVar3 & 0x1000) == 0) {
                uVar3 = flags_fd16;
                if ((uVar3 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case10 @ 138596  size 16
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 10) of lamp_fault_priority_b 0x13856E */

void switchD_138594::lamp_fault_priority_b_case10(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  cVar1 = lamp_fault_debounce;
  if ((cVar1 == '\0') && (uVar2 = flags_fd1e, (uVar2 & 0x1000) != 0)) {
    unaff_RL6 = 10;
    uVar2 = eep_flags_fd48;
    eep_flags_fd48 = uVar2 & 0xfeff;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case11 @ 1385a6  size 12
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 11) of lamp_fault_priority_b 0x13856E */

void switchD_138594::lamp_fault_priority_b_case11(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  cVar1 = lamp_fault_debounce;
  if (cVar1 == '\0') {
    unaff_RL6 = 0xb;
    uVar2 = eep_flags_fd48;
    eep_flags_fd48 = uVar2 & 0xfdff;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case1 @ 1385b2  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 1) of lamp_fault_priority_b 0x13856E */

void switchD_138594::lamp_fault_priority_b_case1(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd3a;
  if ((uVar2 & 0x1000) != 0) {
    unaff_RL6 = 1;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case2 @ 1385ba  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 2) of lamp_fault_priority_b 0x13856E */

void switchD_138594::lamp_fault_priority_b_case2(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = dtc_control_word;
  if ((uVar2 & 0x800) != 0) {
    unaff_RL6 = 2;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case3 @ 1385c2  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 3) of lamp_fault_priority_b 0x13856E */

void switchD_138594::lamp_fault_priority_b_case3(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd76;
  if ((uVar2 & 0x1000) != 0) {
    unaff_RL6 = 3;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case4 @ 1385ca  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 4) of lamp_fault_priority_b 0x13856E */

void switchD_138594::lamp_fault_priority_b_case4(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = DAT_00fd76;
  if ((uVar2 & 0x4000) != 0) {
    unaff_RL6 = 4;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case5 @ 1385d2  size 8
// callers: 

/* [high/b32] Ghidra switch-case fragment (case 5, immo) of lamp_fault_priority_b 0x13856E */

void switchD_138594::lamp_fault_priority_b_case5(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = immo_status_word;
  if ((uVar2 & 1) != 0) {
    unaff_RL6 = 5;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// lamp_fault_priority_b_case0 @ 1385da  size 144
// callers: 

/* [high/b32] Ghidra switch-case fragment (default/case 0) of lamp_fault_priority_b 0x13856E */

void switchD_138594::lamp_fault_priority_b_case0(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 unaff_RL6;
  
  uVar2 = eep_flags_fd48;
  if ((uVar2 & 0x400) != 0) {
    unaff_RL6 = 0;
  }
  diag_mon_sched_done = unaff_RL6;
  cVar1 = diag_mon_sched_done;
  if (cVar1 == -1) {
    uVar2 = eep_flags_fd48;
    if ((uVar2 & 0x100) == 0) {
      uVar2 = eep_flags_fd48;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = DAT_00fd38;
        if ((uVar2 & 0x4000) == 0) {
          uVar2 = DAT_00fd38;
          if ((uVar2 & 0x2000) == 0) {
            uVar2 = DAT_00fd38;
            if ((uVar2 & 0x8000) == 0) {
              uVar2 = DAT_00fd38;
              if ((uVar2 & 0x1000) == 0) {
                uVar2 = flags_fd16;
                if ((uVar2 & 0x400) == 0) {
                  diag_mon_sched_sel = 0;
                }
                else {
                  diag_mon_sched_sel = 5;
                }
              }
              else {
                diag_mon_sched_sel = 4;
              }
            }
            else {
              diag_mon_sched_sel = 3;
            }
          }
          else {
            diag_mon_sched_sel = 2;
          }
        }
        else {
          diag_mon_sched_sel = 1;
        }
      }
      else {
        cVar1 = diag_mon_sched_sel;
        if (cVar1 != '\v') {
          diag_mon_sched_sel = 0xb;
          lamp_fault_debounce = 8;
        }
      }
    }
    else {
      cVar1 = diag_mon_sched_sel;
      if (cVar1 != '\n') {
        diag_mon_sched_sel = 10;
        lamp_fault_debounce = 8;
      }
    }
  }
  return;
}



//////// os_task15_tdc @ 13866a  size 156
// callers: 

/* [high/os] task bit15, every 180 deg crank (teeth 15/45/75/105), 2 phases */

ushort os_task15_tdc(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 extraout_RH4;
  ushort uVar4;
  
  uVar4 = os_task15_phase;
  if (uVar4 == 0) {
    ign_firstsync_crank_adv_latch();
    crank_calc_rpm();
    dtc2_selftest_timer();
    load_pred_filt();
    ign_afterstart_weight_update();
    ign_iat_corr_select();
    crank_accel_b_calc_e33a();
    crank_accel_adapt_de();
    crank_accel_a_calc_e32a();
    ign_altmode_timer_tick();
    os_task15_phase = 1;
    uVar2 = os_task_overrun;
    uVar4 = os_task_pending;
    uVar3 = os_task_overrun;
    os_task_overrun = uVar3 & 0x7fff | (uVar2 | uVar4) & 0x8000;
    uVar1 = os_task_pending;
    uVar2 = os_task_enable;
    uVar4 = os_task_pending;
    os_task_pending = uVar4 & 0x7fff | uVar2 & 0x8000;
    return 1;
  }
  if (uVar4 != 1) {
    os_task15_phase = 0;
    return uVar4;
  }
  ign_retard_terms_calc();
  ign_adv_offset_filter();
  ign_final_advance();
  crank_phase_test();
  fuel_wallfilm_update();
  fuel_crank_decay();
  inj_start_sequence();
  fuel_consumption_accumulate();
  lam_mean_update();
  fuel_afterstart_decay();
  idle_calc_crank_accel();
  restart_fuel_decay_tdc();
  sens_tps_map_diff_inc();
  lam_heater2_delay_tick();
  lam_rear_delay_dec();
  ign_evt_timer_dec();
  uVar4 = CONCAT11(extraout_RH4,ign_knk_opts) & 0xff02;
  if ((ign_knk_opts & 2) == 0) {
    uVar4 = diag_capture_180deg();
  }
  os_task15_phase = 0;
  return uVar4;
}



//////// os_task14_cc0 @ 138706  size 6
// callers: 

/* [high/os] task bit14, CC0 event -> 0x12E90C */

void os_task14_cc0(void)

{
  knk_eval_cylinder();
  return;
}



//////// os_task13_tdc @ 13870c  size 38
// callers: 

/* [high/os] task bit13, every 180 deg crank (teeth 20/50/80/110) */

ushort os_task13_tdc(void)

{
  ushort uVar1;
  
  diag_fast_latch_update();
  crank_accel_b_calc_e348();
  crank_accel_a_calc_e32c();
  crank_accel_a_calc_e334();
  crank_accel_adapt_e7c8();
  diag_mon_d_run();
  uVar1 = ign_knk_opts & 2;
  if ((ign_knk_opts & 2) != 0) {
    uVar1 = diag_capture_180deg();
  }
  return uVar1;
}



//////// os_task10_33ms @ 138732  size 6
// callers: 

/* [high/os] task bit10, every 8 CC27 samples (32.8 ms) -> 0x121BA4 */

void os_task10_33ms(void)

{
  immo_frame_decode();
  return;
}



//////// os_task0_cc22 @ 138738  size 72
// callers: 

/* [high/os] task bit0, end of CC22 sequence, 3 phases */

void os_task0_cc22(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = os_task0_phase;
  if (sVar1 == 0) {
    out_stage_diag_scan();
    os_task0_phase = 1;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xfffe | uVar4 & 1 | uVar2 & 1;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xfffe | uVar4 & 1;
    return;
  }
  if (sVar1 == 1) {
    out_stage_diag_scan();
    os_task0_phase = 2;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xfffe | uVar4 & 1 | uVar2 & 1;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xfffe | uVar4 & 1;
    return;
  }
  if (sVar1 == 2) {
    out_stage_diag_scan();
    os_task0_phase = 0;
    return;
  }
  os_task0_phase = 0;
  return;
}



//////// os_task9_4ms @ 138780  size 130
// callers: 

/* [high/os] task bit9, 4 ms tick, 3 phases */

void os_task9_4ms(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = os_task9_phase;
  if (sVar1 == 0) {
    os_hook_task9_ph0();
    pwr_state_machine();
    engine_run_gate();
    pump_relay_logic();
    vss_pulse_monitor();
    extmod_timer_decrement();
    os_task9_phase = 1;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xfdff | uVar4 & 0x200 | uVar2 & 0x200;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xfdff | uVar4 & 0x200;
    return;
  }
  if (sVar1 != 1) {
    if (sVar1 == 2) {
      immo_lamp_driver();
      lam_heater_control();
      diag_sensor_fault_debounce();
      diag_capture_4ms();
      os_task9_phase = 0;
      return;
    }
    os_task9_phase = 0;
    return;
  }
  inj_calc_deadtime();
  restart_fuel_update_4ms();
  adc_ch12_threshold_input();
  crank_stall_timeout_set();
  if ((cfg_opt_033f & 0x10) != 0) {
    in_debounce_p29();
  }
  os_task9_phase = 2;
  uVar4 = os_task_overrun;
  uVar2 = os_task_pending;
  uVar5 = os_task_overrun;
  os_task_overrun = uVar5 & 0xfdff | uVar4 & 0x200 | uVar2 & 0x200;
  uVar3 = os_task_pending;
  uVar4 = os_task_enable;
  uVar2 = os_task_pending;
  os_task_pending = uVar2 & 0xfdff | uVar4 & 0x200;
  return;
}



//////// os_task7_8ms @ 138802  size 192
// callers: 

/* [high/os] task bit7, 8 ms, 4 phases (0xE504) */

void os_task7_8ms(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = os_task7_phase;
  if (sVar1 == 0) {
    diag_debounce_tick_8ms();
    os_hook_task7();
    ign_rpm_axis_search();
    sens_tps_process();
    load_transient_model();
    os_task7_phase = 1;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xff7f | uVar4 & 0x80 | uVar2 & 0x80;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xff7f | uVar4 & 0x80;
    return;
  }
  if (sVar1 == 1) {
    out_dash_gauge_pwm_update();
    fuel_cut_logic();
    lam_read_sensors();
    vss_aux_signal_monitor();
    diag_map_filt();
    diag_lambda_dev_filt();
    diag_o2_down_filt1();
    diag_mon_e_run();
    diag_catmon_task();
    lam_adapt_run();
    diag_mon_c_run();
    dtc_sensor_monitor_task();
    inj_seq_phase_task7();
    os_task7_phase = 2;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xff7f | uVar4 & 0x80 | uVar2 & 0x80;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xff7f | uVar4 & 0x80;
    return;
  }
  if (sVar1 == 2) {
    lam_cl_status_8ms();
    lam_controller();
    lam_purge_adapt_fast();
    lam_adapt();
    diag_mon_a_timer_dec();
    extmod_frame_decode_a();
    net_immo_presence_eval();
    os_task7_phase = 3;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xff7f | uVar4 & 0x80 | uVar2 & 0x80;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xff7f | uVar4 & 0x80;
    return;
  }
  if (sVar1 == 3) {
    ign_antijerk_calc();
    inj_state_machine();
    diag_act_runner();
    os_task7_phase = 0;
    return;
  }
  os_task7_phase = 0;
  return;
}



//////// os_task8_10ms @ 1388c2  size 10
// callers: 

/* [high/os] task bit8, 10 ms from CC26 */

void os_task8_10ms(void)

{
  can_tx_build_10ms();
  immo_alt_state_machine();
  return;
}



//////// os_task6_16ms @ 1388cc  size 138
// callers: 

/* [high/os] task bit6, 16 ms, 3 phases */

void os_task6_16ms(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  sVar1 = os_task6_phase;
  if (sVar1 == 0) {
    os_hook_task6();
    os_overrun_dashpot_eval();
    load_lowflag_update();
    ign_base_advance_calc();
    crank_output_enable_seq();
    out_p85_disable_logic();
    os_task6_phase = 1;
    uVar4 = os_task_overrun;
    uVar2 = os_task_pending;
    uVar5 = os_task_overrun;
    os_task_overrun = uVar5 & 0xffbf | uVar4 & 0x40 | uVar2 & 0x40;
    uVar3 = os_task_pending;
    uVar4 = os_task_enable;
    uVar2 = os_task_pending;
    os_task_pending = uVar2 & 0xffbf | uVar4 & 0x40;
    return;
  }
  if (sVar1 != 1) {
    if (sVar1 == 2) {
      idle_control();
      idle_step_state_machine();
      dwell_calc();
      cond_speed_rpm_window();
      lamp_coolant_logic();
      os_task6_phase = 0;
      return;
    }
    os_task6_phase = 0;
    return;
  }
  fuel_wallfilm_params();
  ac_fan_task();
  diag_model_load();
  fuel_corr_e352();
  cool_output_ramp_sm();
  if ((cfg_opt_033f & 0x10) == 0) {
    idle_aux_load_input();
  }
  os_task6_phase = 2;
  uVar4 = os_task_overrun;
  uVar2 = os_task_pending;
  uVar5 = os_task_overrun;
  os_task_overrun = uVar5 & 0xffbf | uVar4 & 0x40 | uVar2 & 0x40;
  uVar3 = os_task_pending;
  uVar4 = os_task_enable;
  uVar2 = os_task_pending;
  os_task_pending = uVar2 & 0xffbf | uVar4 & 0x40;
  return;
}



//////// os_task5_32ms @ 138956  size 6
// callers: 

/* [high/os] task bit5, 32 ms */

void os_task5_32ms(void)

{
  os_age_counter_blocks_32ms();
  return;
}



//////// os_task4_32ms @ 13895c  size 54
// callers: 

/* [high/os] task bit4, 32 ms */

void os_task4_32ms(void)

{
  os_hook_task4();
  inj_calc_eoi_angle();
  load_pred_map_cmp();
  lam_state_machine();
  fuel_calc_enrich();
  diag_mon_a_run();
  ign_transient_enable_eval();
  out_fuel_consumption_pulse_32ms();
  idle_air_offidle();
  ign_altmode_switch();
  out_pwm3_gauge_drive();
  extmod_duty_calc();
  afterrun_poweroff_check();
  return;
}



//////// os_job0_32ms @ 138992  size 30
// callers: 

/* [high/os] job0, 32 ms queue B */

void os_job0_32ms(void)

{
  idle_update_decel_counter();
  idle_fast_governor();
  crank_rpm_filt();
  fuel_pw_common_filter();
  lam_o2_down_slew_filt();
  diag_o2_down_filt2();
  net_vss_immo_process();
  return;
}



//////// os_task3_64ms @ 1389b0  size 22
// callers: 

/* [high/os] task bit3, 64 ms */

void os_task3_64ms(void)

{
  os_hook_task3();
  lam_purge_control();
  vss_gear_task();
  vss_aux_scan_task();
  lam_rear_control();
  return;
}



//////// os_job1_64ms @ 1389c6  size 14
// callers: 

/* [high/os] job1, 64 ms queue B */

void os_job1_64ms(void)

{
  crank_stall_update();
  load_map_update();
  batt_slow_filter();
  return;
}



//////// os_task1_100ms @ 1389d4  size 18
// callers: 

/* [high/os] task bit1, 100 ms */

void os_task1_100ms(void)

{
  extmod_fault_debounce();
  immo_input_status_update();
  tmr_e0f4_dec();
  diag_copy_fdd4_fdd2_to_fd76();
  return;
}



//////// os_job2_128ms @ 1389e6  size 68
// callers: 

/* [high/os] job2, 128 ms queue B */

void os_job2_128ms(void)

{
  os_hook_job2();
  ign_iat_corr_calc();
  fuel_start_classify();
  load_baro_learn();
  aux_mode_state_machine();
  ign_retard_fd70_calc();
  out_gauge_thermal_model();
  idle_target_rpm();
  vss_plausibility();
  dtc2_status_rollup();
  inst_fuel_rate_calc();
  immo_state_machine();
  nvm_mark_save_pending(0);
  diag_warmup_latch();
  aux_output_fdb4_9_gate();
  dtc_nvm_fault_check();
  return;
}



//////// os_job3_256ms @ 138a2a  size 10
// callers: 

/* [high/os] job3, 256 ms queue B */

void os_job3_256ms(void)

{
  crank_stall_coolant_flags();
  fan_control();
  return;
}



//////// os_job5_256ms @ 138a34  size 14
// callers: 

/* [high/os] job5, 256 ms queue C */

void os_job5_256ms(void)

{
  crank_rpm_substitute();
  ign_crank_adv_refresh();
  restart_fuel_manage_slow();
  return;
}



//////// os_job6_512ms @ 138a42  size 34
// callers: 

/* [high/os] job6, 512 ms queue C */

void os_job6_512ms(void)

{
  os_hook_job6();
  lam_purge_adapt_slow();
  idle_air_ac_ramp();
  dtc_decrement_debounce();
  lam_cl_wait_dec();
  lam_rear_learn();
  knk_adapt_clamp_store();
  nvm_integrity_check();
  return;
}



//////// os_job7_1s @ 138a64  size 60
// callers: 

/* [high/os] job7, 1 s queue C */

void os_job7_1s(void)

{
  ushort uVar1;
  
  os_hook_job7();
  idle_batt_adapt_clamp();
  batt_adapt_update();
  nvm_reset_request_dispatch();
  sens_coolant_warm_flag();
  diag_model_exh_temp();
  diag_runtime_minute_tick();
  os_shutdown_sequencer();
  dtc_mil_distance_counter();
  uVar1 = eep_flags_fd48;
  if ((uVar1 & 0x800) == 0) {
    uVar1 = eep_flags_fd48;
    eep_flags_fd48 = uVar1 | 0x800;
    return;
  }
  immo_plausibility_task();
  diag_option_mirror_update();
  immo_alt_check_stored();
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xf7ff;
  return;
}



//////// os_job8_4s @ 138aa0  size 10
// callers: 

/* [high/os] job8, 4 s queue C */

void os_job8_4s(void)

{
  os_hook_job8();
  idle_adaptation();
  return;
}



//////// os_stub_ret_138aaa @ 138aaa  size 2
// callers: 

/* [high/b33] empty stub (RET only), unused hook slot */

void os_stub_ret_138aaa(void)

{
  return;
}



//////// os_job_dummy @ 138aac  size 2
// callers: 

/* [high/os] jobs 9-15 placeholder */

void os_job_dummy(void)

{
  return;
}



//////// sens_temp_reset_pair @ 138aae  size 10
// callers: 12c90c

/* [high/b33] re-runs IAT then coolant processing (reset path, from init_modules_list1) */

void sens_temp_reset_pair(void)

{
  sens_iat_process();
  sens_coolant_process();
  return;
}



//////// crank_stall_timeout_init @ 138ab8  size 86
// callers: 12c9d6

/* [med/b33] init: set stall tooth timeout 0xF9E8=0x208d and coolant FD6A.3/.4/.7 flags */

void crank_stall_timeout_init(void)

{
  byte bVar1;
  ushort uVar2;
  
  crank_e229_state = 0;
  uVar2 = flags_fd6a;
  flags_fd6a = uVar2 & 0xfff7;
  uVar2 = flags_fd6a;
  flags_fd6a = uVar2 & 0xffef;
  uVar2 = flags_fd6a;
  flags_fd6a = uVar2 & 0xffdf;
  crank_stall_tooth_timeout = 0x208d;
  uVar2 = flags_fd6a;
  flags_fd6a = uVar2 & 0xff7f;
  uVar2 = fuel_cut_flags;
  if ((uVar2 & 0x2000) == 0) {
    bVar1 = sens_coolant;
    if (bVar1 < coolant_thr_fd6a3) {
      uVar2 = flags_fd6a;
      flags_fd6a = uVar2 | 8;
    }
    bVar1 = sens_coolant;
    if (bVar1 < coolant_thr_fd6a4) {
      uVar2 = flags_fd6a;
      flags_fd6a = uVar2 | 0x10;
    }
  }
  else {
    uVar2 = flags_fd6a;
    flags_fd6a = uVar2 | 8;
    uVar2 = flags_fd6a;
    flags_fd6a = uVar2 | 0x10;
  }
  uVar2 = dtc_ff_control_word;
  if ((((uVar2 & 0x2000) == 0) && (bVar1 = sens_coolant, coolant_lo_fd6a7 < bVar1)) &&
     (bVar1 = sens_coolant, bVar1 < coolant_hi_fd6a7)) {
    uVar2 = flags_fd6a;
    flags_fd6a = uVar2 | 0x80;
    return;
  }
  uVar2 = flags_fd6a;
  flags_fd6a = uVar2 & 0xff7f;
  return;
}



//////// crank_sync_flags_reset @ 138b0e  size 10
// callers: 12c7c0

/* [med/b33] clear 0xE229 and FD48.12/.13 sync flags (reset path) */

void crank_sync_flags_reset(void)

{
  ushort uVar1;
  
  crank_e229_state = 0;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xefff;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xdfff;
  return;
}



//////// ign_iat_corr_calc @ 138b18  size 30
// callers: 1389e6

/* [med/ignition] E228 = EQ1D 0x1CFE(IAT)-128 */

void ign_iat_corr_calc(void)

{
  undefined1 uVar1;
  char cVar2;
  
  sens_iat_process();
  uVar1 = sens_iat;
  cVar2 = lib_interp1d_u8_equidistant((short)&ign_iat_corr_curve,0x5ac3,uVar1);
  ign_iat_corr_raw = cVar2 + -0x80;
  return;
}



//////// crank_stall_coolant_flags @ 138b36  size 66
// callers: 138a2a

/* [med/b33] job3 256ms: coolant process + FD6A.3/.4/.7 coolant threshold flags */

void crank_stall_coolant_flags(void)

{
  byte bVar1;
  ushort uVar2;
  
  sens_coolant_process();
  uVar2 = fuel_cut_flags;
  if ((uVar2 & 0x2000) == 0) {
    bVar1 = sens_coolant;
    if (bVar1 < coolant_thr_fd6a3) {
      uVar2 = flags_fd6a;
      flags_fd6a = uVar2 | 8;
    }
    bVar1 = sens_coolant;
    if (bVar1 < coolant_thr_fd6a4) {
      uVar2 = flags_fd6a;
      flags_fd6a = uVar2 | 0x10;
    }
  }
  else {
    uVar2 = flags_fd6a;
    flags_fd6a = uVar2 | 8;
    uVar2 = flags_fd6a;
    flags_fd6a = uVar2 | 0x10;
  }
  uVar2 = dtc_ff_control_word;
  if ((((uVar2 & 0x2000) == 0) && (bVar1 = sens_coolant, coolant_lo_fd6a7 < bVar1)) &&
     (bVar1 = sens_coolant, bVar1 < coolant_hi_fd6a7)) {
    uVar2 = flags_fd6a;
    flags_fd6a = uVar2 | 0x80;
  }
  return;
}



//////// ign_iat_corr_select @ 138b78  size 54
// callers: 13866a

/* [med/ignition] E223 = E228 above load 0x1D0F and not closed throttle */

void ign_iat_corr_select(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  bVar1 = sens_map;
  if ((ign_iat_corr_load_min < bVar1) && (uVar2 = eng_throttle_flags, (uVar2 & 0x20) == 0)) {
    uVar3 = ign_iat_corr_raw;
    ign_iat_corr = uVar3;
  }
  else {
    ign_iat_corr = 0;
  }
  uVar2 = eep_flags_fd48;
  if ((uVar2 & 0x4000) == 0) {
    crank_e229_state = 0;
    return;
  }
  uVar3 = crank_e229_state;
  uVar3 = lib_add_u8_sat(uVar3,1);
  crank_e229_state = uVar3;
  return;
}



//////// crank_stall_timeout_set @ 138bae  size 70
// callers: 138780

/* [med/b33] task9: when running, pick stall tooth timeout 0xF9E8 by coolant/battery (FD6A.5) */

void crank_stall_timeout_set(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = sync_status;
  if ((uVar2 & 0x200) != 0) {
    uVar2 = fuel_cut_flags;
    if ((uVar2 & 0x2000) != 0) {
      uVar2 = flags_fd6a;
      flags_fd6a = uVar2 | 0x20;
      return;
    }
    uVar2 = adc_ubatt;
    if (uVar2 < crank_stall_ubatt_thr) {
      uVar2 = flags_fd6a;
      flags_fd6a = uVar2 | 0x20;
      return;
    }
    bVar1 = sens_coolant;
    if (bVar1 < crank_stall_coolant_thr) {
      uVar2 = flags_fd6a;
      flags_fd6a = uVar2 | 0x20;
      return;
    }
    bVar1 = sens_coolant;
    if (bVar1 < crank_stall_coolant_thr2) {
      crank_stall_tooth_timeout = crank_stall_timeout_a;
      return;
    }
    crank_stall_tooth_timeout = crank_stall_timeout_b;
  }
  return;
}



//////// sens_iat_process @ 138bf4  size 226
// callers: 138aae 138b18

/* [high/sensors_idle_ac] IAT ch11 -> E224, DTC 5, substitutes */

void sens_iat_process(void)

{
  undefined2 uVar1;
  char cVar2;
  ushort uVar3;
  byte bVar4;
  
  if ((cfg_opt_0340 & 2) == 0) {
    uVar3 = adc_ch11_iat;
    cVar2 = adc_convert_desc(0x5fe2,uVar3 & 0x3ff,0xe364);
  }
  else {
    uVar3 = adc_ch11_iat;
    cVar2 = adc_convert_desc(0x6036,uVar3 & 0x3ff,0xe364);
  }
  uVar1 = adc_conv_scratch;
  DAT_00e594 = uVar1;
  DAT_00e2c2 = cVar2;
  uVar1 = adc_conv_result;
  uVar3 = lib_sub_u16_floor0(uVar1,0x12c0);
  uVar3 = uVar3 / 200;
  if (0xff < uVar3) {
    uVar3 = 0xff;
  }
  sens_iat_conv = (char)uVar3;
  if (cVar2 == '\0') {
    dtc2_set_clear_fault(0,5,0);
    uVar3 = eep_flags_fd48;
    eep_flags_fd48 = uVar3 | 0x8000;
    uVar3 = inj_cyl_flags_a;
    inj_cyl_flags_a = uVar3 & 0xfffd;
    bVar4 = sens_iat_conv;
  }
  else {
    dtc2_set_clear_fault(1,5,0);
    bVar4 = sens_coolant;
    uVar3 = eep_flags_fd48;
    if (((uVar3 & 0x8000) == 0) && (uVar3 = inj_cyl_flags_a, (uVar3 & 2) == 0)) {
      uVar3 = inj_cyl_flags_a;
      if ((uVar3 & 1) == 0) {
        bVar4 = sens_iat_default;
      }
      else {
        uVar3 = eep_flags_fd48;
        eep_flags_fd48 = uVar3 | 0x8000;
        if (DAT_109d10 <= bVar4) {
          bVar4 = DAT_109d10;
        }
      }
    }
    else {
      uVar3 = diag_fault_flags;
      if ((uVar3 & 0x400) == 0) {
        bVar4 = sens_iat;
      }
      else if (DAT_109d10 <= bVar4) {
        bVar4 = DAT_109d10;
      }
    }
  }
  sens_iat = bVar4;
  uVar3 = eep_flags_fd48;
  eep_flags_fd48 = uVar3 | 0x2000;
  return;
}



//////// sens_coolant_process @ 138cd6  size 392
// callers: 138aae 138b36

/* [high/sensors_idle_ac] coolant ch6 -> E225 with ramp and limp/warm-up model, DTC 4 */

void sens_coolant_process(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  byte bVar7;
  undefined1 uVar8;
  
  uVar6 = adc_ch6_coolant;
  cVar5 = adc_convert_desc(0x6048,uVar6 & 0x3ff,0xe364);
  uVar3 = adc_conv_scratch;
  DAT_00e596 = uVar3;
  uVar3 = adc_conv_result;
  DAT_00e598 = uVar3;
  DAT_00e2c1 = cVar5;
  uVar3 = adc_conv_result;
  uVar6 = lib_sub_u16_floor0(uVar3,0x12c0);
  uVar6 = uVar6 / 200;
  if (0xff < uVar6) {
    uVar6 = 0xff;
  }
  sens_coolant_raw_conv = (char)uVar6;
  uVar3 = adc_conv_result;
  uVar6 = lib_sub_u16_floor0(uVar3,0x12c0);
  uVar8 = (undefined1)(uVar6 / 0x140);
  if (0xff < uVar6 / 0x140) {
    uVar8 = 0xff;
  }
  DAT_00e22b = uVar8;
  uVar6 = eep_flags_fd48;
  eep_flags_fd48 = uVar6 & 0xbfff;
  if (cVar5 == '\0') {
    uVar8 = DAT_00e22b;
    DAT_00f68c = uVar8;
    dtc2_set_clear_fault(0,4,0);
    uVar6 = inj_cyl_flags_a;
    inj_cyl_flags_a = uVar6 | 1;
    uVar6 = inj_cyl_flags_a;
    inj_cyl_flags_a = uVar6 & 0xfffd;
    uVar6 = flags_fd1e;
    if ((uVar6 & 0x4000) == 0) {
      cVar5 = DAT_00e22a;
      if (cVar5 == '\0') {
        bVar2 = sens_coolant_raw_conv;
        bVar7 = sens_coolant;
        if (bVar2 == bVar7) {
          bVar7 = sens_coolant;
        }
        else {
          bVar7 = sens_coolant;
          bVar1 = sens_coolant;
          if (bVar2 == bVar1 || bVar2 < bVar7) {
            cVar5 = sens_coolant;
            bVar7 = cVar5 - 1;
          }
          else {
            cVar5 = sens_coolant;
            bVar7 = cVar5 + 1;
          }
        }
      }
      else {
        DAT_00e22a = cVar5 + -1;
        if ((char)(cVar5 + -1) == '\0') {
          bVar7 = sens_coolant_raw_conv;
        }
        else {
          bVar7 = sens_coolant;
        }
      }
    }
    else {
      bVar7 = sens_coolant_raw_conv;
      DAT_00e22a = 0;
    }
  }
  else {
    DAT_00f68c = 0xff;
    dtc2_set_clear_fault(1,4,0);
    bVar7 = sens_coolant;
    uVar6 = (ushort)bVar7;
    uVar4 = inj_cyl_flags_a;
    if (((uVar4 & 1) == 0) && (uVar4 = inj_cyl_flags_a, (uVar4 & 2) == 0)) {
      uVar6 = eep_flags_fd48;
      if ((uVar6 & 0x8000) == 0) {
        uVar6 = inj_cyl_flags_a;
        inj_cyl_flags_a = uVar6 | 2;
        bVar7 = sens_coolant_default;
      }
      else {
        uVar6 = inj_cyl_flags_a;
        inj_cyl_flags_a = uVar6 | 1;
        bVar7 = sens_iat;
      }
    }
    else {
      DAT_00e22a = DAT_109d15;
      uVar4 = diag_fault_flags;
      if ((uVar4 & 0x800) != 0) {
        if (bVar7 < DAT_109d12) {
          bVar7 = crank_e229_state;
          if (DAT_109d14 <= bVar7) {
            uVar6 = (ushort)bVar7 / (ushort)DAT_109d14 + uVar6;
            crank_e229_state = 0;
            if (DAT_109d12 <= uVar6) {
              uVar6 = (ushort)DAT_109d12;
            }
          }
          uVar4 = eep_flags_fd48;
          eep_flags_fd48 = uVar4 | 0x4000;
          bVar7 = (byte)uVar6;
        }
        else {
          bVar7 = DAT_109d12;
        }
      }
    }
  }
  sens_coolant = bVar7;
  uVar6 = eep_flags_fd48;
  eep_flags_fd48 = uVar6 | 0x1000;
  return;
}



//////// os_age_counter_blocks_32ms @ 138e5e  size 118
// callers: 138956

/* [high/g_prog12] 32ms task: ages RAM counter blocks via lib_decrement_block using pointer tables
   0x112230/0x112256 */

void os_age_counter_blocks_32ms(void)

{
  short sVar1;
  ushort uVar2;
  
  lib_dec_byte_timers(DAT_112230,DAT_112256 - DAT_112230);
  sVar1 = 1;
  uVar2 = diag_debounce_idx32;
  if (uVar2 != 0) {
    if ((uVar2 & 0xff) == 0) {
      uVar2 = uVar2 >> 8;
      sVar1 = 9;
    }
    if ((uVar2 & 0xf) == 0) {
      uVar2 = uVar2 >> 4;
      sVar1 = sVar1 + 4;
    }
    if ((uVar2 & 3) == 0) {
      uVar2 = uVar2 >> 2;
      sVar1 = sVar1 + 2;
    }
    if ((uVar2 & 1) == 0) {
      sVar1 = sVar1 + 1;
    }
    lib_dec_byte_timers(*(undefined2 *)((uint3)(sVar1 * 2 + 0x6230U & 0x3fff) + 0x108000),
                        *(short *)((uint3)(ushort)(sVar1 << 1) + 0x112256) -
                        *(short *)(sVar1 * 2 + 0x6230));
  }
  sVar1 = diag_debounce_idx32;
  diag_debounce_idx32 = sVar1 + 1;
  return;
}



//////// diag_debounce_tick_8ms @ 138ed4  size 54
// callers: 138802

/* [med/b33] task7 ph0: decrement timer block(s), round-robin idx 0xE22C */

ushort diag_debounce_tick_8ms(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = lib_dec_byte_timers(DAT_112252,DAT_112278 - DAT_112252);
  bVar1 = diag_debounce_idx8;
  if ((bVar1 != 0) && (uVar3 = bVar1 & 1, (bVar1 & 1) != 0)) {
    uVar3 = lib_dec_byte_timers(DAT_112254,DAT_11227a - DAT_112254);
  }
  cVar2 = diag_debounce_idx8;
  diag_debounce_idx8 = cVar2 + '\x01';
  return uVar3;
}



//////// lib_dec_byte_timers @ 138f0a  size 2
// callers: 138ed4 138e5e

/* [high/b33] thunk of 0x138f1a: decrement a block of byte down-counters toward 0 */

void lib_dec_byte_timers(ushort param_1,short param_2)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) != '\0') {
      *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) =
           *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + -1;
    }
    param_1 = param_1 + 1;
  }
  return;
}



//////// lib_dec_byte_timers_impl @ 138f1a  size 20
// callers: 

/* [high/b33] decrement a block of byte down-counters toward 0 (floor at 0) */

void lib_dec_byte_timers_impl(ushort param_1,short param_2)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x108000) != '\0') {
      *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) =
           *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + -1;
    }
    param_1 = param_1 + 1;
  }
  return;
}



//////// out_pwm3_gauge_init @ 138f20  size 46
// callers: 12c90c

/* [med/b33] if cfg 0x341 bit7 set, set up P7.3 PWM3 output; copy IAT to 0xE22F */

byte out_pwm3_gauge_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar1 = sens_iat;
  gauge_iat_peak = uVar1;
  if ((immo_option_byte & 0x80) != 0) {
    uVar2 = P7;
    P7 = uVar2 & 0xfff7;
    uVar2 = ODP7;
    ODP7 = uVar2 & 0xfff7;
    uVar2 = DP7;
    DP7 = uVar2 | 8;
    PW3 = 0;
    PT3 = 0;
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 | 0x88;
    uVar2 = PWMCON1;
    PWMCON1 = uVar2 | 8;
  }
  return immo_option_byte & 0x80;
}



//////// out_pwm3_gauge_reset1 @ 138f4e  size 6
// callers: 12c7c0

/* [high/b33] reset-path wrapper calling gauge-model reset 0x1392bc */

void out_pwm3_gauge_reset1(void)

{
  out_gauge_model_reset();
  return;
}



//////// out_pwm3_gauge_reset2 @ 138f54  size 6
// callers: 12c9d6

/* [high/b33] reset-path wrapper calling gauge-model reset 0x1392bc */

void out_pwm3_gauge_reset2(void)

{
  out_gauge_model_reset();
  return;
}



//////// out_gauge_thermal_model @ 138f5a  size 716
// callers: 1389e6

/* [low/b33] job2 128ms: IAT/coolant/battery thermal-warning model -> level 0xE22D (0..3), out
   0xE50C */

short out_gauge_thermal_model(void)

{
  char cVar1;
  undefined2 uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  undefined1 uVar7;
  ushort uVar8;
  undefined2 uVar9;
  short sVar10;
  
  uVar7 = gauge_iat_peak;
  uVar8 = lib_sub_u8_floor0(uVar7,0x18);
  uVar8 = (uVar8 & 0xff) * 4;
  if (0xff < uVar8) {
    uVar8 = 0xff;
  }
  gauge_iat_index = (char)uVar8;
  bVar5 = eng_speed_rpm32;
  if (bVar5 < 0x15) {
    uVar8 = 0;
  }
  else {
    bVar5 = eng_speed_rpm32;
    uVar8 = (ushort)bVar5 * 3 - 0x3c;
  }
  if (0xff < uVar8) {
    uVar8 = 0xff;
  }
  gauge_rpm_index = (char)uVar8;
  bVar4 = gauge_iat_peak;
  bVar5 = sens_iat;
  if (bVar5 <= bVar4) {
    uVar7 = sens_iat;
    gauge_iat_peak = uVar7;
  }
  if (((cfg_opt_033f & 0x80) == 0) || (uVar8 = fuel_cut_flags, (uVar8 & 0x2000) == 0)) {
    uVar8 = inj_cyl_flags_a;
    inj_cyl_flags_a = uVar8 & 0xfff7;
  }
  else {
    uVar7 = gauge_iat_index;
    uVar7 = lib_interp1d_u8_equidistant(0x1d1c,0x5ac2,uVar7);
    bVar3 = lib_sub_u8_floor0(uVar7,gauge_iat_thr);
    bVar5 = sens_coolant;
    bVar4 = sens_coolant;
    if (bVar3 == bVar4 || bVar3 < bVar5) {
      uVar7 = gauge_iat_index;
      bVar4 = lib_interp1d_u8_equidistant(0x1d1c,0x5ac2,uVar7);
      bVar5 = sens_coolant;
      if (bVar4 < bVar5) {
        uVar8 = inj_cyl_flags_a;
        inj_cyl_flags_a = uVar8 & 0xfff7;
      }
    }
    else {
      uVar8 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar8 | 8;
    }
  }
  uVar8 = fuel_cut_flags;
  if ((uVar8 & 0x2000) == 0) {
    uVar9 = adc_batt_filt;
    gauge_batt_filt = uVar9;
    gauge_batt_init_flag = gauge_batt_init;
  }
  else {
    cVar6 = gauge_batt_init_flag;
    if (cVar6 == '\0') {
      uVar9 = gauge_batt_filt;
      uVar2 = adc_batt_filt;
      uVar9 = lib_lerp_u16(uVar9,uVar2,(ushort)gauge_batt_lerp << 8);
      gauge_batt_filt = uVar9;
    }
    else {
      uVar9 = adc_batt_filt;
      gauge_batt_filt = uVar9;
    }
  }
  cVar6 = gauge_batt_init_flag;
  if (cVar6 == '\0') {
    uVar7 = gauge_rpm_index;
    bVar5 = lib_interp1d_u8_equidistant(0x1d25,0x5ac2,uVar7);
    gauge_threshold = bVar5;
    uVar8 = gauge_batt_filt;
    if (uVar8 >> 8 < (ushort)bVar5) {
      uVar9 = gauge_integ_up;
      uVar8 = gauge_batt_filt;
      bVar5 = gauge_threshold;
      uVar9 = lib_add_u16_sat(uVar9,((ushort)bVar5 - (uVar8 >> 8)) * (ushort)gauge_integ_up_gain);
      gauge_integ_up = uVar9;
      gauge_integ_dn = 0;
    }
    else {
      uVar9 = gauge_integ_dn;
      bVar5 = gauge_threshold;
      uVar9 = lib_add_u16_sat(uVar9,((uVar8 >> 8) - (ushort)bVar5) * (ushort)gauge_integ_dn_gain);
      gauge_integ_dn = uVar9;
      gauge_integ_up = 0;
    }
  }
  else {
    gauge_integ_dn = 0;
    gauge_integ_up = 0;
  }
  uVar8 = fuel_cut_flags;
  if ((uVar8 & 0x2000) == 0) {
    gauge_immo_ok_flag = gauge_immo_ok_init;
  }
  else {
    uVar8 = DAT_00fd18;
    if ((uVar8 & 1) == 0) {
      uVar8 = flags_fd16;
      if ((uVar8 & 0x400) == 0) {
        uVar8 = inj_cyl_flags_a;
        inj_cyl_flags_a = uVar8 | 0x10;
      }
      else {
        uVar8 = inj_cyl_flags_a;
        inj_cyl_flags_a = uVar8 & 0xffef;
      }
    }
    else {
      uVar8 = DAT_00fd18;
      if ((uVar8 & 2) == 0) {
        uVar8 = inj_cyl_flags_a;
        inj_cyl_flags_a = uVar8 | 0x10;
      }
      else {
        uVar8 = immo_status_word;
        if ((((uVar8 & 1) == 0) && (uVar8 = DAT_00fd18, (uVar8 & 4) == 0)) &&
           (cVar6 = gauge_immo_ok_flag, cVar6 != '\0')) {
          uVar8 = inj_cyl_flags_a;
          inj_cyl_flags_a = uVar8 & 0xffef;
        }
        else {
          uVar8 = inj_cyl_flags_a;
          inj_cyl_flags_a = uVar8 | 0x10;
        }
      }
    }
  }
  uVar8 = inj_cyl_flags_a;
  if ((uVar8 & 0x10) == 0) {
    gauge_level_hold_flag = gauge_level_hold_init;
  }
  else {
    uVar8 = inj_cyl_flags_a;
    if ((uVar8 & 8) == 0) {
      cVar6 = gauge_warn_level;
      if ((cVar6 != '\0') && (cVar1 = gauge_level_hold_flag, cVar1 == '\0')) {
        if (cVar6 == '\0') {
          cVar6 = '\0';
        }
        else {
          cVar6 = gauge_warn_level;
          cVar6 = cVar6 + -1;
        }
        gauge_warn_level = cVar6;
        gauge_level_hold_flag = gauge_level_hold_init;
      }
    }
    else {
      gauge_level_hold_flag = gauge_level_hold_init;
      uVar8 = gauge_integ_dn;
      if (gauge_integ_dn_thr < uVar8) {
        bVar5 = gauge_warn_level;
        if (bVar5 < 3) {
          cVar6 = gauge_warn_level;
          cVar6 = cVar6 + '\x01';
        }
        else {
          cVar6 = '\x03';
        }
        gauge_warn_level = cVar6;
        gauge_integ_dn = 0;
      }
      else {
        uVar8 = gauge_integ_up;
        if (gauge_integ_up_thr < uVar8) {
          cVar6 = gauge_warn_level;
          if (cVar6 == '\0') {
            cVar6 = '\0';
          }
          else {
            cVar6 = gauge_warn_level;
            cVar6 = cVar6 + -1;
          }
          gauge_warn_level = cVar6;
          gauge_integ_up = 0;
        }
      }
    }
  }
  uVar8 = inj_cyl_flags_a;
  if ((uVar8 & 8) == 0) {
    cVar6 = gauge_warn_level;
    if ((cVar6 == '\0') && (cVar6 = gauge_level_hold_flag, cVar6 == '\0')) {
      uVar8 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar8 & 0xfffb;
    }
  }
  else {
    uVar8 = inj_cyl_flags_a;
    inj_cyl_flags_a = uVar8 | 4;
  }
  uVar8 = inj_cyl_flags_a;
  if ((uVar8 & 4) == 0) {
    idle_up_thermal = 0;
  }
  else {
    uVar7 = sens_coolant;
    uVar7 = lib_interp1d_u8_equidistant(0x1d41,0x5ac2,uVar7);
    idle_up_thermal = uVar7;
  }
  cVar6 = gauge_warn_level;
  if (cVar6 == '\0') {
    gauge_model_out = 0;
    sVar10 = 0;
  }
  else {
    cVar6 = gauge_warn_level;
    if (cVar6 == '\x01') {
      gauge_level_factor = gauge_level_factor_1;
    }
    else if (cVar6 == '\x02') {
      gauge_level_factor = gauge_level_factor_2;
    }
    else if (cVar6 == '\x03') {
      gauge_level_factor = gauge_level_factor_3;
    }
    else {
      gauge_level_factor = 0;
    }
    uVar7 = gauge_rpm_index;
    uVar8 = lib_interp1d_u8_equidistant(0x1d38,0x5ac2,uVar7);
    bVar5 = gauge_level_factor;
    sVar10 = (uVar8 & 0xff) * (ushort)bVar5;
    gauge_model_out = sVar10;
  }
  return sVar10;
}



//////// out_pwm3_gauge_drive @ 139226  size 150
// callers: 13895c 132bec

/* [med/b33] task4 32ms: drive P7.3 PWM3 period/pulse from gauge level 0xE22D (gated by cfg 0x341
   bit7) */

ushort out_pwm3_gauge_drive(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = immo_option_byte & 0x80;
  if ((immo_option_byte & 0x80) != 0) {
    uVar4 = DAT_00fd38;
    if ((uVar4 & 0x100) == 0) {
      uVar4 = DAT_00fd72;
      if ((uVar4 & 0x800) == 0) {
        pwm3_period = 0x222e;
      }
      else {
        pwm3_period = 10000;
      }
      cVar1 = gauge_warn_level;
      if (cVar1 == '\0') {
        pwm3_pulse = 0x9c4;
      }
      else if (cVar1 == '\x01') {
        pwm3_pulse = 0xea6;
      }
      else if (cVar1 == '\x02') {
        pwm3_pulse = 5000;
      }
      else if (cVar1 == '\x03') {
        pwm3_pulse = 0x186a;
      }
    }
    else {
      uVar2 = diag_act_pwm_duty;
      pwm3_pulse = uVar2;
      uVar2 = diag_act_pwm_period;
      pwm3_period = uVar2;
    }
    uVar4 = pwm3_period;
    uVar3 = DAT_00fa0c;
    if (uVar4 != uVar3) {
      __atomic(3);
      uVar2 = pwm3_pulse;
      PW3 = uVar2;
      PP3 = uVar4 - 1;
      uVar4 = pwm3_period;
      DAT_00fa0c = uVar4;
      return uVar4;
    }
    uVar2 = pwm3_pulse;
    PW3 = uVar2;
  }
  return uVar4;
}



//////// out_gauge_model_reset @ 1392bc  size 28
// callers: 138f54 138f4e

/* [high/b33] reset gauge thermal model state (integrators, level, FD4A bits) */

void out_gauge_model_reset(void)

{
  ushort uVar1;
  
  gauge_integ_up = 0;
  gauge_integ_dn = 0;
  gauge_threshold = 0;
  gauge_warn_level = 0;
  uVar1 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar1 & 0xfff7;
  uVar1 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar1 & 0xfffb;
  idle_up_thermal = 0;
  uVar1 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar1 | 0x10;
  return;
}



//////// os_stub_ret_1392d8 @ 1392d8  size 2
// callers: 12c90c

/* [high/b33] empty stub (RET only), unused init slot */

void os_stub_ret_1392d8(void)

{
  return;
}



//////// fuel_inj_reset_pw @ 1392da  size 20
// callers: 12c9d6

/* [high/b34] zero E518/E51A/E51C/E520 and clear FD4A.5 at reset */

void fuel_inj_reset_pw(void)

{
  ushort uVar1;
  
  inj_eff_pw = 0;
  inj_deadtime = 0;
  inj_pw_max = 0;
  uVar1 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar1 & 0xffdf;
  fuel_eff_pw = 0;
  return;
}



//////// inj_calc_prime @ 1392ee  size 250
// callers: 1397e4 1397b8 13971a

/* [med/b34] priming pulse E234 from curves 0x1D4E/0x1D59 */

ushort inj_calc_prime(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 in_r4;
  undefined1 uVar7;
  undefined2 uVar5;
  ushort uVar6;
  short sVar8;
  
  uVar7 = (undefined1)((ushort)in_r4 >> 8);
  uVar6 = CONCAT11(uVar7,inj_prime_const_1d4c);
  inj_prime_const_1d4c = inj_prime_const_1d4c;
  uVar3 = flags_fd6a;
  if ((uVar3 & 0x80) == 0) {
    uVar3 = inj_cyl_flags_a;
    if (((uVar3 & 0x40) == 0) || (uVar3 = eng_throttle_flags, (uVar3 & 1) != 0)) {
      inj_prime_pw = 0;
    }
    else {
      uVar6 = DAT_00fd90;
      if (((uVar6 & 0x800) == 0) && (uVar6 = DAT_00fd90, (uVar6 & 0x2000) == 0)) {
        uVar7 = sens_coolant;
        lib_axis_search_u8_x(0x5acf,uVar7);
        bVar1 = fuel_restart_factor_out;
        bVar2 = fuel_restart_factor_out;
        sVar8 = ((ushort)bVar2 + ((ushort)inj_prime_restart_gain * (ushort)bVar1 >> 8)) -
                (ushort)inj_prime_restart_gain;
        if (sVar8 < 0) {
          sVar8 = 0;
        }
        uVar6 = lib_interp1d_u8((short)&inj_prime_clt);
        bVar1 = load_baro_inv;
        uVar5 = lib_sub_u16_floor0(0x8000,(ushort)fuel_crank_baro_gain * (ushort)bVar1);
        uVar6 = lib_mul_u16_q15_sat(sVar8 * (uVar6 & 0xff),uVar5);
        uVar6 = uVar6 >> 8;
        uVar3 = PSW;
        if ((uVar3 & 2) != 0) {
          uVar6 = uVar6 + 1;
        }
        if (0xff < uVar6) {
          uVar6 = 0xff;
        }
        inj_prime_pw = (char)uVar6;
      }
      else {
        uVar6 = CONCAT11(uVar7,inj_prime_default);
        inj_prime_pw = inj_prime_default;
      }
    }
  }
  else {
    inj_prime_pw = 0;
  }
  uVar6 = CONCAT11((char)(uVar6 >> 8),cfg_opt_0340) & 0xff80;
  if ((cfg_opt_0340 & 0x80) != 0) {
    bVar1 = sens_coolant;
    uVar6 = CONCAT11((char)(uVar6 >> 8),bVar1);
    if (((bVar1 <= inj_prime_batt_clt_thresh) &&
        (bVar1 = sens_iat, bVar1 <= inj_prime_batt_clt_thresh)) &&
       (uVar3 = DAT_00fd90, (uVar3 & 0x4000) == 0)) {
      uVar7 = fuel_batt_corr;
      uVar4 = lib_interp1d_u8_equidistant((short)&inj_prime_batt,0x5ac2,uVar7);
      uVar7 = inj_prime_pw;
      uVar6 = lib_mul_u8_q7_sat(uVar7,uVar4);
      inj_prime_pw = (char)uVar6;
      uVar3 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar3 | 0x20;
    }
  }
  return uVar6;
}



//////// fuel_calc_pulse @ 1393e8  size 318
// callers: 139ba0

/* [high/b34] cranking fuel E51E / running fuel, vacuum corr, E518, dead time E51A, max E51C */

void fuel_calc_pulse(void)

{
  short sVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  bVar3 = inj_deadtime_batt;
  uVar4 = lib_add_u16_sat(inj_deadtime_base,(ushort)bVar3 << 1);
  inj_deadtime = uVar4;
  uVar6 = flags_fd1e;
  if ((uVar6 & 0x4000) == 0) {
    uVar5 = fuel_apply_corrections();
    uVar6 = fuel_crank;
    if (uVar5 < uVar6) {
      uVar5 = fuel_crank;
    }
  }
  else {
    uVar2 = sens_coolant;
    lib_axis_search_u8_x(0x5ae5,uVar2);
    uVar5 = lib_interp1d_u8((short)&fuel_crank_clt);
    sVar1 = crank_rpm;
    uVar6 = sVar1 + -0x40 >> 2;
    if ((short)uVar6 < 0x100) {
      if ((short)uVar6 < 0) {
        uVar6 = 0;
      }
    }
    else {
      uVar6 = 0xff;
    }
    fuel_dbg_crank_rpm_idx = (char)uVar6;
    uVar6 = lib_interp1d_u8_equidistant((short)&fuel_crank_rpm,0x5ac2,uVar6 & 0xff);
    sVar1 = (uVar5 & 0xff) * (uVar6 & 0xff);
    bVar3 = load_baro_inv;
    uVar4 = lib_mul_u16_q15_sat(sVar1,(ushort)fuel_crank_baro_gain * (ushort)bVar3);
    uVar4 = lib_sub_u16_floor0(sVar1,uVar4);
    bVar3 = fuel_restart_factor_out;
    uVar4 = lib_mul_u16_q8_sat16(uVar4,(ushort)bVar3 << 1);
    fuel_crank = uVar4;
    uVar6 = inj_cyl_flags_a;
    if ((uVar6 & 0x20) != 0) {
      uVar2 = fuel_batt_corr;
      uVar6 = lib_interp1d_u8_equidistant((short)&fuel_crank_batt,0x5ac2,uVar2);
      uVar4 = fuel_crank;
      uVar4 = lib_mul_u16_q8_sat16(uVar4,(uVar6 & 0xff) << 1);
      fuel_crank = uVar4;
    }
    uVar5 = fuel_crank;
  }
  fuel_eff_pw = uVar5;
  bVar3 = fuel_vacuum_corr;
  uVar4 = lib_mul_u16_q8_sat16(uVar5,0x100 - (ushort)bVar3);
  inj_eff_pw = uVar4;
  uVar6 = DAT_00fd1a;
  if ((uVar6 & 0x400) == 0) {
    uVar4 = fuel_eff_pw;
  }
  else {
    uVar2 = lam_purge_pair_split;
    uVar4 = fuel_eff_pw;
    uVar4 = lib_muldiv_u16_sat(uVar2,uVar4,0x80);
  }
  uVar6 = lib_add_u16_s16_sat(uVar4,inj_pw_max_offset);
  uVar4 = crank_t180;
  uVar5 = lib_mul_u16_q8_sat16(0x400,uVar4);
  if (uVar5 < uVar6) {
    uVar6 = uVar5;
  }
  inj_pw_max = uVar6;
  return;
}



//////// fuel_crank_decay @ 139526  size 116
// callers: 13866a

/* [med/b34] decay cranking fuel E51E, EOI blend E237 ramp */

short fuel_crank_decay(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  
  sVar5 = fuel_crank;
  if ((sVar5 != 0) && (uVar4 = flags_fd1e, (uVar4 & 0x4000) == 0)) {
    uVar1 = sens_coolant;
    uVar4 = lib_interp1d_u8_equidistant((short)&fuel_crank_decay,0x5ac3,uVar1);
    uVar3 = fuel_crank;
    sVar5 = lib_sub_u16_floor0(uVar3,(uVar4 & 0xff) << 4);
    fuel_crank = sVar5;
  }
  uVar4 = flags_fd1e;
  if ((uVar4 & 0x4000) == 0) {
    uVar4 = eng_throttle_flags;
    if (((uVar4 & 0x40) == 0) || (bVar2 = sens_coolant, bVar2 <= inj_eoi_blend_clt_thresh)) {
      uVar4 = -(ushort)inj_eoi_blend_dn_rate;
    }
    else {
      uVar4 = (ushort)inj_eoi_blend_up_rate;
    }
    bVar2 = inj_eoi_blend;
    sVar5 = uVar4 + bVar2;
    if (sVar5 < 0x100) {
      if (sVar5 < 0) {
        sVar5 = 0;
      }
    }
    else {
      sVar5 = 0xff;
    }
    inj_eoi_blend = (char)sVar5;
  }
  else {
    inj_eoi_blend = 0;
  }
  return sVar5;
}



//////// inj_calc_eoi_angle @ 13959a  size 82
// callers: 13895c

/* [med/b34] end-of-injection angle E236 blend of curves 0x1D97/0x1DAB */

byte inj_calc_eoi_angle(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  
  lib_axis_save_x();
  uVar3 = lib_interp1d_u8((short)&inj_eoi_angle_b);
  bVar2 = inj_eoi_blend;
  sVar1 = (uVar3 & 0xff) * (ushort)bVar2;
  uVar3 = lib_interp1d_u8((short)&inj_eoi_angle_a,sVar1);
  bVar2 = inj_eoi_blend;
  inj_eoi_angle = (char)(sVar1 + (uVar3 & 0xff) * (0xff - (ushort)bVar2) >> 8);
  if ((cfg_opt_0350 & 0x80) != 0) {
    inj_eoi_angle = inj_eoi_angle_fixed;
  }
  return cfg_opt_0350 & 0x80;
}



//////// inj_calc_extra_pulse @ 1395ec  size 132
// callers: 139b56

/* [med/b34] per-cyl accel tip-in extra injection E59A from predicted-vs-cyl load */

undefined2 inj_calc_extra_pulse(ushort param_1)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  uVar5 = eng_throttle_flags;
  if ((((uVar5 & 0x20) == 0) &&
      (((uVar5 = DAT_00fd90, (uVar5 & 0x1000) == 0 ||
        (uVar5 = diag_fault_flags, (uVar5 & 0x1000) == 0)) &&
       (uVar5 = fuel_film_flags, (uVar5 & 0x10) != 0)))) &&
     (((sVar4 = fuel_crank, sVar4 == 0 &&
       (bVar1 = load_map_pred,
       (short)(ushort)inj_extra_load_diff_thresh < (short)((ushort)bVar1 - (param_1 & 0xff)))) &&
      (bVar1 = load_map_pred, param_1 * 0x100 < (ushort)bVar1 * (ushort)inj_extra_load_ratio)))) {
    uVar2 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant(0x1dc5,0x5ac2,uVar2);
    bVar1 = load_map_pred;
    bVar3 = inj_deadtime_batt;
    uVar6 = lib_add_u16_sat((uVar5 & 0xff) * ((ushort)bVar1 - (param_1 & 0xff)) + (ushort)bVar3 * 2,
                            inj_deadtime_base);
  }
  else {
    uVar6 = 0;
  }
  inj_extra_pulse = uVar6;
  return uVar6;
}



//////// fuel_apply_corrections @ 139670  size 168
// callers: 1393e8

/* [high/b34] base fuel x lambda/purge + wall film x enrichment x adaptives -> E520 */

void fuel_apply_corrections(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar3 = lam_factor;
  bVar1 = lam_purge_factor;
  sVar2 = lib_add_u16_sat(uVar3 >> 6,(ushort)bVar1 * 3);
  uVar4 = fuel_base;
  uVar3 = lib_mul_u16_q8_sat16(uVar4,sVar2 + 0x100);
  uVar4 = fuel_wallfilm;
  uVar4 = lib_add_u16_s16_sat(((uVar3 & 4) >> 2) + (uVar3 >> 3),uVar4);
  if ((fuel_options & 2) != 0) {
    uVar4 = lib_mul_u16_q8_sat16(uVar4,0x200);
  }
  bVar1 = fuel_enrich;
  uVar3 = lib_mul_u16_q8_sat16(uVar4,(ushort)bVar1 * 8 + 0x100);
  bVar1 = lam_adapt_mul;
  uVar3 = lib_mul_u16_q8_sat16((uVar3 & 1) + (uVar3 >> 1),bVar1 + 0x100);
  bVar1 = lam_adapt_add;
  uVar4 = lib_add_u16_s16_sat(uVar3 - (uVar3 >> 2),bVar1 - 0x80);
  lib_mul_u16_q8_sat16(uVar4,0x200);
  return;
}



//////// fuel_inj_nop1 @ 139718  size 2
// callers: 12c90c

/* [high/b34] empty stub (RET) in init_modules_list1 */

void fuel_inj_nop1(void)

{
  return;
}



//////// inj_prime_reset_and_fire @ 13971a  size 158
// callers: 12c9d6

/* [med/b34] reset inj state/arrays and fire priming pulse at key-on restart */

void inj_prime_reset_and_fire(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  inj_state = 0x10;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xffef;
  inj_start_delay_cnt = 0;
  inj_start_event_cnt = 0;
  uVar4 = inj_mode_flags;
  inj_mode_flags = uVar4 | 0x10;
  uVar4 = inj_mode_flags;
  inj_mode_flags = uVar4 | 0x20;
  uVar4 = inj_mode_flags;
  inj_mode_flags = uVar4 | 0x40;
  uVar4 = inj_mode_flags;
  inj_mode_flags = uVar4 | 0x80;
  uVar4 = 0;
  do {
    uVar1 = uVar4 << 2;
    *(undefined2 *)((int3)&inj_src_ptr_early0 + (uint3)uVar1) = 0xe536;
    *(undefined2 *)((int3)&inj_pw_calc_early0 + (uint3)uVar1) = 0;
    *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)uVar1) = 0;
    (&inj_angle_early0)[uVar4 << 1] = 0;
    *(undefined2 *)((int3)&inj_src_ptr_main0 + (uint3)uVar1) = 0xe536;
    *(undefined2 *)((int3)&inj_pw_calc_main0 + (uint3)uVar1) = 0;
    *(undefined2 *)((int3)&inj_pw_slot0 + (uint3)uVar1) = 0;
    (&inj_angle_start0)[uVar4 << 1] = 0;
    uVar4 = uVar4 + 1;
  } while (uVar4 < 4);
  inj_pw_common = 0;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 | 2;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xfeff;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xfff7;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 | 0x80;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 | 0x100;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 | 0x200;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 | 0x400;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 & 0xf7ff;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 & 0xefff;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 & 0xdfff;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 & 0xbfff;
  uVar4 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar4 & 0xffbf;
  inj_calc_prime();
  uVar4 = fuel_cut_flags;
  if (((uVar4 & 0x100) == 0) && (cVar2 = inj_prime_pw, cVar2 != '\0')) {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  else {
    uVar4 = PSW;
    PSW = uVar4 | 0x40;
  }
  uVar3 = fuel_film_flags;
  uVar1 = PSW;
  uVar4 = fuel_film_flags;
  fuel_film_flags = uVar4 & 0xfffb | ((uVar1 & 0x40) >> 6) << 2;
  inj_prime_publish();
  return;
}



//////// inj_prime_fire_poweron @ 1397b8  size 36
// callers: 12c7c0

/* [med/b34] fire priming pulse once at power-on (FD4A.6) */

void inj_prime_fire_poweron(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar2 = inj_cyl_flags_a;
  if ((uVar2 & 0x40) == 0) {
    uVar2 = inj_cyl_flags_a;
    inj_cyl_flags_a = uVar2 | 0x40;
    inj_calc_prime();
    uVar2 = fuel_cut_flags;
    if (((uVar2 & 0x100) == 0) && (cVar1 = inj_prime_pw, cVar1 != '\0')) {
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf;
    }
    else {
      uVar2 = PSW;
      PSW = uVar2 | 0x40;
    }
    uVar3 = fuel_film_flags;
    uVar4 = PSW;
    uVar2 = fuel_film_flags;
    fuel_film_flags = uVar2 & 0xfffb | ((uVar4 & 0x40) >> 6) << 2;
    inj_prime_publish();
  }
  return;
}



//////// inj_clear_common_pulse @ 1397dc  size 8
// callers: 12c8a2

/* [high/b34] zero inj_pw_common E536, set FD4C.1 at power-down */

void inj_clear_common_pulse(void)

{
  ushort uVar1;
  
  inj_pw_common = 0;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 | 2;
  return;
}



//////// inj_state_machine @ 1397e4  size 326
// callers: 138802

/* [med/b34] injection state E534: prime/run/overrun-cut resume */

void inj_state_machine(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  undefined1 uVar6;
  
  sVar1 = inj_state;
  if (sVar1 == 0x10) {
    uVar2 = inj_mode_flags;
    if ((uVar2 & 8) != 0) {
      inj_calc_cyl_pulses();
      uVar2 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar2 & 0xff7f;
      uVar2 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar2 & 0xfeff;
      uVar2 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar2 & 0xfdff;
      uVar2 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar2 & 0xfbff;
      inj_load_isr_vars();
      inj_state = 0x20;
    }
  }
  else if (sVar1 == 0x50) {
    uVar2 = fuel_cut_flags;
    if ((uVar2 & 1) != 0) {
      inj_resume_cyl = 0;
      inj_resume_timer = 0;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xfff7;
      inj_state = 0x60;
    }
  }
  else if (sVar1 == 0x60) {
    uVar2 = fuel_cut_flags;
    if ((uVar2 & 1) == 0) {
      uVar2 = fuel_cut_flags;
      fuel_cut_flags = uVar2 & 0xffdf;
      uVar2 = fuel_cut_flags;
      fuel_cut_flags = uVar2 & 0xfffd;
      uVar2 = fuel_cut_flags;
      fuel_cut_flags = uVar2 & 0xfff7;
      uVar2 = fuel_film_flags;
      fuel_film_flags = uVar2 & 0xfff7;
      uVar2 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar2 & 0xf7ff;
      uVar2 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar2 & 0xefff;
      uVar2 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar2 & 0xdfff;
      uVar2 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar2 & 0xbfff;
      inj_state = 0x50;
    }
  }
  else {
    uVar2 = fuel_film_flags;
    if ((uVar2 & 0x10) != 0) {
      inj_state = 0x50;
    }
  }
  sVar1 = inj_state;
  if (sVar1 == 0x10) {
    inj_calc_prime();
    uVar2 = fuel_cut_flags;
    if (((uVar2 & 0x100) == 0) && (cVar5 = inj_prime_pw, cVar5 != '\0')) {
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf;
    }
    else {
      uVar2 = PSW;
      PSW = uVar2 | 0x40;
    }
    uVar3 = fuel_film_flags;
    uVar4 = PSW;
    uVar2 = fuel_film_flags;
    fuel_film_flags = uVar2 & 0xfffb | ((uVar4 & 0x40) >> 6) << 2;
    inj_prime_publish();
    return;
  }
  if (sVar1 == 0x50) {
    inj_calc_cyl_pulses();
    inj_load_isr_vars();
    inj_capture_cyl_load();
    return;
  }
  if (sVar1 == 0x60) {
    uVar2 = fuel_film_flags;
    if ((uVar2 & 8) == 0) {
      uVar6 = inj_resume_timer;
      cVar5 = lib_sub_u8_floor0(uVar6,1);
      inj_resume_timer = cVar5;
      if (cVar5 == '\0') {
        uVar6 = eng_speed_rpm32;
        uVar6 = lib_interp1d_u8_equidistant((short)&fuel_cut_resume_step,0x5ac2,uVar6);
        inj_resume_timer = uVar6;
        inj_dbg_resume_step = uVar6;
        cVar5 = inj_resume_timer;
        if (cVar5 == '\0') {
          uVar2 = fuel_film_flags;
          fuel_film_flags = uVar2 | 8;
          uVar2 = inj_cyl_flags_a;
          inj_cyl_flags_a = uVar2 | 0x800;
          uVar2 = inj_cyl_flags_a;
          inj_cyl_flags_a = uVar2 | 0x1000;
          uVar2 = inj_cyl_flags_a;
          inj_cyl_flags_a = uVar2 | 0x2000;
          uVar2 = inj_cyl_flags_a;
          inj_cyl_flags_a = uVar2 | 0x4000;
        }
        else {
          cVar5 = inj_resume_cyl;
          if (cVar5 == '\0') {
            uVar2 = inj_cyl_flags_a;
            inj_cyl_flags_a = uVar2 | 0x800;
            cVar5 = inj_resume_cyl;
            inj_resume_cyl = cVar5 + '\x01';
          }
          else if (cVar5 == '\x01') {
            uVar2 = inj_cyl_flags_a;
            inj_cyl_flags_a = uVar2 | 0x1000;
            cVar5 = inj_resume_cyl;
            inj_resume_cyl = cVar5 + '\x01';
          }
          else if (cVar5 == '\x02') {
            uVar2 = inj_cyl_flags_a;
            inj_cyl_flags_a = uVar2 | 0x2000;
            cVar5 = inj_resume_cyl;
            inj_resume_cyl = cVar5 + '\x01';
          }
          else if (cVar5 == '\x03') {
            uVar2 = inj_cyl_flags_a;
            inj_cyl_flags_a = uVar2 | 0x4000;
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 8;
          }
          else {
            uVar2 = fuel_film_flags;
            fuel_film_flags = uVar2 | 8;
            uVar2 = inj_cyl_flags_a;
            inj_cyl_flags_a = uVar2 | 0x800;
            uVar2 = inj_cyl_flags_a;
            inj_cyl_flags_a = uVar2 | 0x1000;
            uVar2 = inj_cyl_flags_a;
            inj_cyl_flags_a = uVar2 | 0x2000;
            uVar2 = inj_cyl_flags_a;
            inj_cyl_flags_a = uVar2 | 0x4000;
          }
        }
      }
    }
    inj_calc_cyl_pulses();
    inj_load_isr_vars();
    inj_capture_cyl_load();
  }
  return;
}



//////// inj_start_sequence @ 13992a  size 532
// callers: 13866a

/* [med/b34] crank-synchronous start-phase per-cylinder enable sequence */

void inj_start_sequence(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  ushort uVar6;
  
  uVar6 = inj_mode_flags;
  if ((uVar6 & 8) == 0) {
    return;
  }
  uVar6 = fuel_film_flags;
  if ((uVar6 & 0x10) != 0) {
    bVar1 = eng_speed_rpm32;
    if (bVar1 < 0x5d) {
      uVar6 = os_task_enable;
      os_task_enable = uVar6 | 0x1000;
      return;
    }
    uVar6 = os_task_enable;
    os_task_enable = uVar6 & 0xefff;
    uVar6 = os_task_pending;
    os_task_pending = uVar6 & 0xefff;
    return;
  }
  uVar6 = fuel_film_flags;
  fuel_film_flags = uVar6 | 0x100;
  cVar2 = inj_start_delay_cnt;
  if (cVar2 != '\0') {
    inj_start_delay_cnt = cVar2 + -1;
  }
  cVar2 = inj_start_event_cnt;
  if (cVar2 != '\0') {
    inj_start_event_cnt = cVar2 + -1;
  }
  bVar1 = crank_cyl_seg;
  uVar6 = (bVar1 + 1) % 4;
  sVar3 = inj_state;
  if (sVar3 == 0x20) {
    uVar4 = flags_fd1e;
    if ((uVar4 & 0x4000) != 0) goto LAB_139af0;
    uVar5 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant(0x1dd8,0x5ac2,uVar5);
    inj_start_event_cnt = uVar5;
    inj_state = 0x30;
    bVar1 = inj_start_event_cnt;
    if (1 < bVar1) goto LAB_139af0;
  }
  else if (sVar3 != 0x30) {
    if (((sVar3 == 0x40) || (sVar3 == 0x42)) || (sVar3 == 0x44)) {
      if (inj_start_cyl_delay == 0) {
        *(undefined2 *)((int3)&inj_src_ptr_early0 + (uint3)(uVar6 << 2)) = 0xe538;
        *(undefined2 *)((int3)&inj_src_ptr_main0 + (uint3)(uVar6 << 2)) = 0xe518;
        sVar3 = inj_state;
        inj_state = sVar3 + 2;
      }
      else {
        if (inj_start_cyl_delay < 0x3f) {
          inj_start_delay_cnt = inj_start_cyl_delay << 2;
        }
        else {
          inj_start_delay_cnt = 0xfc;
        }
        sVar3 = inj_state;
        inj_state = sVar3 + 1;
      }
    }
    else if (((sVar3 == 0x41) || (sVar3 == 0x43)) || (sVar3 == 0x45)) {
      cVar2 = inj_start_delay_cnt;
      if (cVar2 == '\0') {
        *(undefined2 *)((int3)&inj_src_ptr_early0 + (uint3)(uVar6 << 2)) = 0xe538;
        *(undefined2 *)((int3)&inj_src_ptr_main0 + (uint3)(uVar6 << 2)) = 0xe518;
        sVar3 = inj_state;
        inj_state = sVar3 + 1;
      }
      bVar1 = inj_start_delay_cnt;
      if (((ushort)bVar1 == (ushort)inj_start_cyl_delay * 4 - 3) ||
         (cVar2 = inj_start_delay_cnt, cVar2 == -7)) {
        cVar2 = crank_cyl_seg;
        if (cVar2 == '\x03') {
          uVar6 = inj_mode_flags;
          inj_mode_flags = uVar6 & 0xffef;
        }
        else if (cVar2 == '\0') {
          uVar6 = inj_mode_flags;
          inj_mode_flags = uVar6 & 0xffdf;
        }
        else if (cVar2 == '\x01') {
          uVar6 = inj_mode_flags;
          inj_mode_flags = uVar6 & 0xffbf;
        }
      }
    }
    else if (sVar3 == 0x46) {
      inj_state = 0x47;
      inj_start_delay_cnt = 4;
      uVar6 = inj_mode_flags;
      inj_mode_flags = uVar6 & 0xffef;
    }
    else if (sVar3 == 0x47) {
      cVar2 = inj_start_delay_cnt;
      if (cVar2 == '\x03') {
        uVar6 = inj_mode_flags;
        inj_mode_flags = uVar6 & 0xffdf;
      }
      else if (cVar2 == '\x02') {
        uVar6 = inj_mode_flags;
        inj_mode_flags = uVar6 & 0xffbf;
      }
      else if (cVar2 == '\x01') {
        uVar6 = inj_mode_flags;
        inj_mode_flags = uVar6 & 0xff7f;
      }
      else if (cVar2 == '\0') {
        uVar6 = fuel_film_flags;
        fuel_film_flags = uVar6 | 0x10;
      }
    }
    goto LAB_139af0;
  }
  bVar1 = inj_start_event_cnt;
  if (((bVar1 < 2) && (uVar6 == 0)) && ((inj_start_opts & 0x10) == 0)) {
    inj_src_ptr_early0 = 0xe538;
    inj_src_ptr_main0 = 0xe518;
    inj_state = 0x40;
  }
LAB_139af0:
  sVar3 = inj_state;
  if ((sVar3 == 0x30) && (bVar1 = eng_speed_rpm32, bVar1 < inj_start_rpm_thresh)) {
    uVar5 = sens_coolant;
    uVar5 = lib_interp1d_u8_equidistant(0x1dd8,0x5ac2,uVar5);
    inj_start_event_cnt = uVar5;
  }
  inj_calc_cyl_pulses();
  inj_load_isr_vars();
  inj_capture_cyl_load();
  return;
}



//////// fuel_pw_common_filter @ 139b3e  size 24
// callers: 138992

/* [low/b34] first-order filter of inj_pw_common into E54A (cal 0x1EC5) */

void fuel_pw_common_filter(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar1 = fuel_pw_common_filt;
  uVar2 = inj_pw_common;
  uVar2 = lib_lerp_u16(uVar1,uVar2,(ushort)fuel_pw_common_filt_k << 8);
  fuel_pw_common_filt = uVar2;
  return;
}



//////// os_task12_cyl @ 139b56  size 74
// callers: 

/* [high/b34] task bit12, per-cylinder extra-injection every 180 deg */

void os_task12_cyl(void)

{
  char cVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  
  cVar1 = crank_cyl_seg;
  if (cVar1 == '\0') {
    uVar4 = 1;
    uVar3 = inj_load_cap1;
  }
  else if (cVar1 == '\x01') {
    uVar4 = 2;
    uVar3 = inj_load_cap2;
  }
  else if (cVar1 == '\x02') {
    uVar4 = 3;
    uVar3 = inj_load_cap3;
  }
  else {
    if (cVar1 != '\x03') {
      return;
    }
    uVar4 = 0;
    uVar3 = inj_load_cap0;
  }
  uVar2 = inj_calc_extra_pulse(uVar3);
  inj_fire_async_pulse(uVar4,uVar2);
  return;
}



//////// inj_calc_cyl_pulses @ 139ba0  size 1696
// callers: 1397e4 13992a

/* [high/b34] fuel-cut gating, min pulse, per-cyl split, dead time, start/early angles */

void inj_calc_cyl_pulses(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  char cVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  short sVar10;
  ushort uVar11;
  ushort uVar12;
  ushort local_16;
  undefined1 local_12;
  undefined1 local_11;
  ushort local_10;
  
  cVar4 = fuel_calc_base();
  fuel_calc_pulse();
  uVar7 = inj_eff_pw;
  uVar9 = inj_deadtime;
  uVar7 = lib_add_u16_sat(uVar7,uVar9);
  uVar12 = inj_cyl_flags_a;
  inj_cyl_flags_a = uVar12 & 0x7fff;
  uVar12 = fuel_film_flags;
  fuel_film_flags = uVar12 & 0xff7f;
  uVar12 = fuel_film_flags;
  fuel_film_flags = uVar12 | 1;
  uVar12 = inj_eff_pw;
  if (uVar12 < inj_pw_min) {
    if ((fuel_options & 4) == 0) {
      uVar12 = fuel_film_flags;
      fuel_film_flags = uVar12 | 0x80;
      uVar7 = inj_deadtime;
      uVar7 = lib_add_u16_sat(inj_pw_min,uVar7);
    }
    else {
      uVar12 = inj_cyl_flags_a;
      inj_cyl_flags_a = uVar12 | 0x8000;
      uVar7 = 0;
    }
  }
  uVar12 = inj_eff_pw;
  if (uVar12 < inj_pw_small) {
    uVar12 = fuel_film_flags;
    fuel_film_flags = uVar12 | 0x20;
  }
  else {
    uVar12 = fuel_film_flags;
    fuel_film_flags = uVar12 & 0xffdf;
  }
  uVar12 = fuel_cut_flags;
  if (((((uVar12 & 0x80) != 0) || (uVar12 = fuel_cut_flags, (uVar12 & 0x100) != 0)) ||
      (uVar12 = eng_throttle_flags, (uVar12 & 0x80) == 0)) ||
     (((uVar12 = fuel_cut_flags, (uVar12 & 1) != 0 && (uVar12 = fuel_film_flags, (uVar12 & 8) != 0))
      || ((cVar4 != '\0' || (uVar12 = out_dash_src_flag, (uVar12 & 0x40) != 0)))))) {
    uVar12 = fuel_film_flags;
    fuel_film_flags = uVar12 & 0xfffe;
    uVar7 = 0;
  }
  inj_pw_common = uVar7;
  uVar12 = PSW;
  uVar11 = PSW;
  PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
  uVar11 = PSW;
  uVar12 = fuel_film_flags;
  fuel_film_flags = uVar12 & 0xfffd | ((uVar11 & 0x40) >> 6 ^ 1) << 1;
  uVar12 = fuel_film_flags;
  if ((((uVar12 & 1) == 0) || (uVar12 = inj_cyl_flags_a, (uVar12 & 0x8000) != 0)) ||
     (uVar12 = fuel_film_flags, (uVar12 & 0x80) != 0)) {
    uVar12 = PSW;
    PSW = uVar12 | 0x40;
  }
  else {
    uVar12 = PSW;
    PSW = uVar12 & 0xffbf;
  }
  uVar12 = PSW;
  uVar12 = (uVar12 & 0x40) >> 6;
  uVar11 = fuel_film_flags;
  if ((uVar11 & 0x10) == 0) {
    uVar11 = inj_eff_pw;
    inj_pw_ref_half = uVar11 >> 1;
    uVar11 = inj_eff_pw;
    inj_pw_ref_early = (short)((uint)uVar11 * (uint)inj_pw_early_factor >> 8);
    uVar11 = inj_mode_flags;
    local_10 = (ushort)((uVar11 & 0x10) == 0);
    uVar11 = inj_mode_flags;
    if ((uVar11 & 0x20) == 0) {
      local_10 = local_10 + 1;
    }
    uVar11 = inj_mode_flags;
    if ((uVar11 & 0x40) == 0) {
      local_10 = local_10 + 1;
    }
    uVar11 = inj_mode_flags;
    if ((uVar11 & 0x80) == 0) {
      local_10 = local_10 + 1;
    }
    uVar11 = 0;
    do {
      if (uVar11 < local_10) {
        uVar1 = uVar11 << 2;
        *(undefined2 *)((int3)&inj_pw_calc_early0 + (uint3)uVar1) = 0;
        uVar9 = inj_eff_pw;
        *(undefined2 *)((int3)&inj_pw_calc_main0 + (uint3)uVar1) = uVar9;
        *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)uVar1) = 0;
      }
      else {
        uVar1 = uVar11 * 4 + 0xe53a;
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000) =
             *(undefined2 *)
              ((uint3)(*(ushort *)((int3)&inj_src_ptr_early0 + (uint3)(uVar11 << 2)) & 0x3fff) +
              0x108000);
        *(undefined2 *)((int3)&inj_pw_calc_main0 + (uint3)(uVar11 << 2)) =
             *(undefined2 *)
              ((uint3)(*(ushort *)((int3)&inj_src_ptr_main0 + (uint3)(uVar11 << 2)) & 0x3fff) +
              0x108000);
        if (uVar12 == 0) {
          uVar9 = inj_deadtime;
          uVar9 = lib_add_u16_sat(*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x108000),uVar9);
          *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)(uVar11 << 2)) = uVar9;
        }
        else {
          *(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)(uVar11 << 2)) = uVar7;
        }
      }
      uVar11 = uVar11 + 1;
    } while (uVar11 < 4);
  }
  else {
    inj_pw_calc_early0 = 0;
    inj_pw_calc_early1 = 0;
    inj_pw_calc_early2 = 0;
    inj_pw_calc_early3 = 0;
    uVar11 = fuel_start_flags;
    if ((uVar11 & 1) == 0) {
      uVar11 = flags_fd16;
      if ((uVar11 & 0x400) == 0) {
        uVar9 = inj_eff_pw;
        inj_pw_calc_main0 = uVar9;
        uVar9 = inj_eff_pw;
        inj_pw_calc_main1 = uVar9;
        uVar9 = inj_eff_pw;
        inj_pw_calc_main2 = uVar9;
        uVar9 = inj_eff_pw;
        inj_pw_calc_main3 = uVar9;
      }
      else {
        uVar11 = flags_fd16;
        if ((uVar11 & 0x4000) == 0) {
          uVar11 = immo_status_word;
          if (((uVar11 & 0x80) == 0) && (bVar2 = sens_coolant, bVar2 < inj_pair_split_clt_thresh)) {
            uVar6 = fuel_enrich;
            bVar2 = fuel_enrich;
            if (bVar2 < 0x60) {
              cVar4 = fuel_enrich;
              cVar4 = cVar4 * '\x04' + -0x80;
            }
            else {
              cVar4 = -1;
            }
            uVar11 = lib_interp1d_u8_equidistant((short)&inj_pair_split_a_cold,0x5ac2,cVar4);
            uVar11 = uVar11 & 0xff;
            local_16 = lib_interp1d_u8_equidistant((short)&inj_pair_split_b_cold,0x5ac2,cVar4);
            local_16 = local_16 & 0xff;
          }
          else {
            uVar11 = DAT_00fd18;
            if ((uVar11 & 1) == 0) {
              uVar6 = load_baro_inv;
              uVar5 = lib_mul_u8_q8(inj_pair_split_baro_gain,uVar6);
              uVar6 = sens_map;
              uVar5 = lib_add_u8_sat(uVar6,uVar5);
              inj_dbg_pair_split_map = uVar5;
              uVar6 = eng_speed_rpm32;
              local_12 = lib_interp2d_u8_equidistant
                                   ((short)&inj_pair_split_a_map,0x5ac7,uVar5,uVar6);
              uVar6 = eng_speed_rpm32;
              local_11 = lib_interp2d_u8_equidistant
                                   ((short)&inj_pair_split_b_map,0x5ac7,uVar5,uVar6);
            }
            else {
              uVar11 = immo_status_word;
              if ((uVar11 & 0x80) == 0) {
                uVar6 = sens_coolant;
                local_12 = lib_interp1d_u8_equidistant((short)&inj_pair_split_a_clt,0x5ac2,uVar6);
                uVar6 = sens_coolant;
                local_11 = lib_interp1d_u8_equidistant((short)&inj_pair_split_b_clt,0x5ac2,uVar6);
              }
              else {
                uVar6 = sens_coolant;
                local_12 = lib_interp1d_u8_equidistant((short)&inj_pair_split_a_clt2,0x5ac2,uVar6);
                uVar6 = sens_coolant;
                local_11 = lib_interp1d_u8_equidistant((short)&inj_pair_split_b_clt2,0x5ac2,uVar6);
              }
            }
            cVar4 = lib_sub_u8_to_s8_sat(local_11,0x80);
            bVar2 = lam_purge_pair_split;
            sVar10 = lib_mul_s16_q14_sat((short)cVar4,
                                         (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
            if (sVar10 < 0x80) {
              cVar4 = lib_sub_u8_to_s8_sat(local_11,0x80);
              bVar2 = lam_purge_pair_split;
              sVar10 = lib_mul_s16_q14_sat((short)cVar4,
                                           (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
              if (sVar10 < -0x80) {
                cVar4 = -0x80;
              }
              else {
                cVar4 = lib_sub_u8_to_s8_sat(local_11,0x80);
                bVar2 = lam_purge_pair_split;
                cVar4 = lib_mul_s16_q14_sat((short)cVar4,
                                            (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
              }
            }
            else {
              cVar4 = '\x7f';
            }
            uVar11 = lib_add_u8_s8_sat(0x80,(short)cVar4);
            uVar11 = uVar11 & 0xff;
            cVar4 = lib_sub_u8_to_s8_sat(local_12,0x80);
            bVar2 = lam_purge_pair_split;
            sVar10 = lib_mul_s16_q14_sat((short)cVar4,
                                         (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
            if (sVar10 < 0x80) {
              cVar4 = lib_sub_u8_to_s8_sat(local_12,0x80);
              bVar2 = lam_purge_pair_split;
              sVar10 = lib_mul_s16_q14_sat((short)cVar4,
                                           (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
              if (sVar10 < -0x80) {
                cVar4 = -0x80;
              }
              else {
                cVar4 = lib_sub_u8_to_s8_sat(local_12,0x80);
                bVar2 = lam_purge_pair_split;
                cVar4 = lib_mul_s16_q14_sat((short)cVar4,
                                            (ushort)bVar2 * (ushort)inj_pair_split_purge_gain);
              }
            }
            else {
              cVar4 = '\x7f';
            }
            local_16 = lib_add_u8_s8_sat(0x80,(short)cVar4);
            local_16 = local_16 & 0xff;
          }
        }
        else {
          uVar11 = (ushort)inj_pair_split_fixed_a;
          local_16 = (ushort)inj_pair_split_fixed_b;
        }
        uVar9 = inj_eff_pw;
        uVar8 = lib_mul_u16_q8_sat16(uVar11 << 1,uVar9);
        uVar9 = inj_eff_pw;
        uVar9 = lib_mul_u16_q8_sat16(local_16 << 1,uVar9,uVar8);
        uVar11 = flags_fd16;
        if ((uVar11 & 0x800) == 0) {
          inj_pw_calc_main0 = uVar8;
          inj_pw_calc_main1 = uVar8;
          inj_pw_calc_main2 = uVar9;
          inj_pw_calc_main3 = uVar9;
        }
        else {
          inj_pw_calc_main0 = uVar9;
          inj_pw_calc_main1 = uVar9;
          inj_pw_calc_main2 = uVar8;
          inj_pw_calc_main3 = uVar8;
        }
      }
    }
    else {
      uVar9 = inj_eff_pw;
      uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim << 1,uVar9);
      inj_pw_calc_main0 = uVar9;
      uVar9 = inj_eff_pw;
      uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim1 << 1,uVar9);
      inj_pw_calc_main1 = uVar9;
      uVar9 = inj_eff_pw;
      uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim2 << 1,uVar9);
      inj_pw_calc_main2 = uVar9;
      uVar9 = inj_eff_pw;
      uVar9 = lib_mul_u16_q8_sat16((ushort)inj_cyl_trim3 << 1,uVar9);
      inj_pw_calc_main3 = uVar9;
    }
    inj_pw_early_slot0 = 0;
    inj_pw_early_slot1 = 0;
    inj_pw_early_slot2 = 0;
    inj_pw_early_slot3 = 0;
  }
  uVar11 = 0;
  do {
    if (uVar12 == 0) {
      uVar9 = inj_deadtime;
      uVar9 = lib_add_u16_sat(*(undefined2 *)((int3)&inj_pw_calc_main0 + (uint3)(uVar11 << 2)),uVar9
                             );
      *(undefined2 *)((int3)&inj_pw_slot0 + (uint3)(uVar11 << 2)) = uVar9;
    }
    else {
      *(undefined2 *)((int3)&inj_pw_slot0 + (uint3)(uVar11 << 2)) = uVar7;
    }
    uVar11 = uVar11 + 1;
  } while (uVar11 < 4);
  if ((((cfg_opt_0350 & 0x40) != 0) && (bVar2 = eng_speed_rpm32, inj_test_rpm_thresh < bVar2)) &&
     (uVar12 = fuel_film_flags, (uVar12 & 0x10) != 0)) {
    inj_pw_common = inj_pw_test;
    uVar12 = PSW;
    uVar11 = PSW;
    PSW = uVar11 & 0xffbf | ((uVar12 & 8) >> 3 ^ 1) << 6;
    uVar11 = PSW;
    uVar12 = fuel_film_flags;
    fuel_film_flags = uVar12 & 0xfffd | ((uVar11 & 0x40) >> 6 ^ 1) << 1;
    inj_pw_slot0 = inj_pw_test;
    inj_pw_slot1 = inj_pw_test;
    inj_pw_slot2 = inj_pw_test;
    inj_pw_slot3 = inj_pw_test;
  }
  uVar12 = 0;
  do {
    uVar11 = *(ushort *)((int3)&inj_pw_slot0 + (uint3)(uVar12 << 2)) >> 2;
    uVar1 = crank_t180;
    uVar3 = crank_t180;
    if (uVar11 == uVar3 || uVar11 < uVar1) {
      uVar11 = fuel_film_flags;
      fuel_film_flags = uVar11 & 0xffbf;
    }
    else {
      uVar11 = fuel_film_flags;
      fuel_film_flags = uVar11 | 0x40;
    }
    uVar12 = uVar12 + 1;
  } while (uVar12 < 4);
  uVar12 = flags_fd1e;
  if ((uVar12 & 0x4000) == 0) {
    uVar12 = 0;
    do {
      bVar2 = eng_speed_rpm32;
      sVar10 = lib_mul_u16_hi(*(undefined2 *)((int3)&inj_pw_slot0 + (uint3)(uVar12 << 2)),
                              (ushort)bVar2 * 0x11);
      bVar2 = inj_eoi_angle;
      sVar10 = (ushort)bVar2 - sVar10;
      if (sVar10 < 0x100) {
        if (sVar10 < 0) {
          uVar6 = 0;
        }
        else {
          uVar6 = (undefined1)sVar10;
        }
      }
      else {
        uVar6 = 0xff;
      }
      uVar6 = lib_clamp_u8(uVar6,4,0xf0);
      (&inj_angle_start0)[uVar12 << 1] = uVar6;
      (&inj_angle_early0)[uVar12 << 1] = 0;
      uVar12 = uVar12 + 1;
    } while (uVar12 < 4);
    uVar12 = fuel_film_flags;
    if ((uVar12 & 0x10) == 0) {
      uVar12 = 0;
      do {
        uVar11 = uVar12 * 2 + 0xe239;
        uVar6 = lib_clamp_u8(*(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x108000),0x7c,0xf0);
        *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x108000) = uVar6;
        bVar2 = eng_speed_rpm32;
        sVar10 = lib_mul_u16_hi(*(undefined2 *)((int3)&inj_pw_early_slot0 + (uint3)(uVar12 << 2)),
                                (ushort)bVar2 * 0x11);
        bVar2 = inj_eoi_angle;
        sVar10 = (ushort)bVar2 - sVar10;
        if (sVar10 < 0x100) {
          if (sVar10 < 0) {
            uVar6 = 0;
          }
          else {
            uVar6 = (undefined1)sVar10;
          }
        }
        else {
          uVar6 = 0xff;
        }
        cVar4 = lib_clamp_u8(uVar6,0x7c,0xf0);
        (&inj_angle_early0)[uVar12 << 1] = cVar4 + -0x78;
        uVar12 = uVar12 + 1;
      } while (uVar12 < 4);
    }
  }
  else {
    cVar4 = lib_clamp_u8(PTR_DAT_109dd7._0_1_,4,0x78);
    uVar12 = 0;
    do {
      (&inj_angle_start0)[uVar12 << 1] = cVar4 + 'x';
      (&inj_angle_early0)[uVar12 << 1] = cVar4;
      uVar12 = uVar12 + 1;
    } while (uVar12 < 4);
  }
  return;
}



//////// inj_capture_cyl_load @ 13a240  size 50
// callers: 1397e4 13992a

/* [med/b34] snapshot predicted load E164 into per-cyl E242..E245 per FDC2 bits */

void inj_capture_cyl_load(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = crank_intake_flags;
  if ((uVar2 & 1) != 0) {
    uVar1 = load_map_pred;
    inj_load_cap0 = uVar1;
  }
  uVar2 = crank_intake_flags;
  if ((uVar2 & 2) != 0) {
    uVar1 = load_map_pred;
    inj_load_cap1 = uVar1;
  }
  uVar2 = crank_intake_flags;
  if ((uVar2 & 4) != 0) {
    uVar1 = load_map_pred;
    inj_load_cap2 = uVar1;
  }
  uVar2 = crank_intake_flags;
  if ((uVar2 & 8) != 0) {
    uVar1 = load_map_pred;
    inj_load_cap3 = uVar1;
  }
  return;
}



//////// fuel_inj_nop2 @ 13a272  size 2
// callers: 12c90c

/* [high/b34] empty stub (RET) in init_modules_list1 */

void fuel_inj_nop2(void)

{
  return;
}



//////// fuel_wallfilm_init @ 13a274  size 68
// callers: 12c9d6

/* [med/b34] reset wall-film (X-tau) model state at key-on restart */

void fuel_wallfilm_init(void)

{
  ushort uVar1;
  
  fuel_film_mass_factor = 0;
  fuel_film_rate = 0;
  fuel_film_target = 0;
  fuel_film_mass = 0;
  fuel_film_integ = 0;
  fuel_film_gain = 0;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 & 0xbfff;
  fuel_wallfilm = 0;
  fuel_base = 0;
  fuel_film_as_subtimer = fuel_film_as_subtimer_init;
  fuel_film_as_counter = fuel_film_as_count_init;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 & 0xfdff;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 & 0xfbff;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 & 0xf7ff;
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 | 0x1000;
  fuel_trans_progress = 0xff;
  fuel_trans_decay_cnt = 0;
  return;
}



//////// fuel_wallfilm_params @ 13a2b8  size 718
// callers: 1388cc

/* [med/b34] coolant-banded film mass/time-constant maps -> E258/E259/E25A */

void fuel_wallfilm_params(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  ushort uVar9;
  ushort uVar10;
  
  uVar9 = flags_fd1e;
  if ((uVar9 & 0x4000) == 0) {
    cVar2 = fuel_film_rpm_gate_state;
    if ((cVar2 == '\0') && (bVar3 = eng_speed_rpm32, fuel_film_rpm_gate <= bVar3)) {
      bVar3 = eng_speed_rpm32;
      if ((ushort)fuel_film_rpm_gate + (ushort)fuel_film_rpm_gate_hyst < (ushort)bVar3) {
        uVar9 = fuel_film_flags;
        fuel_film_flags = uVar9 | 0x4000;
      }
    }
    else {
      uVar9 = fuel_film_flags;
      fuel_film_flags = uVar9 & 0xbfff;
    }
  }
  else {
    fuel_film_rpm_gate_state = fuel_film_crank_gate_init;
    uVar9 = fuel_film_flags;
    fuel_film_flags = uVar9 & 0xbfff;
  }
  if (((fuel_film_model_opts & 1) == 0) || ((fuel_film_model_opts & 4) == 0)) {
    uVar7 = sens_coolant;
    uVar9 = lib_clamp_u8(uVar7,0x40,0xc1);
    uVar7 = load_map_pred;
    lib_axis_search_u8_y(0x5af7,uVar7);
    uVar5 = crank_rpm_x8;
    lib_axis_search_u16_x(0x2ec0,uVar5);
    uVar9 = ((uVar9 & 0xff) - 1 >> 5) << 1;
    uVar7 = lib_interp2d_u8(*(undefined2 *)((uint3)uVar9 + 0x11205a));
    fuel_film_mass_lo = uVar7;
    uVar7 = lib_interp2d_u8(*(undefined2 *)((uint3)uVar9 + 0x11205c));
    fuel_film_mass_hi = uVar7;
    uVar7 = lib_interp2d_u8(*(undefined2 *)((uint3)uVar9 + 0x112068));
    fuel_film_rate_lo = uVar7;
    uVar7 = lib_interp2d_u8(*(undefined2 *)((uint3)uVar9 + 0x11206a));
    fuel_film_rate_hi = uVar7;
    bVar3 = sens_coolant;
    if (bVar3 < 0x41) {
      fuel_film_mass_hi = 0;
      uVar7 = fuel_film_mass_lo;
      fuel_film_mass_factor = uVar7;
      fuel_film_rate_hi = 0;
      uVar7 = fuel_film_rate_lo;
      fuel_film_rate = uVar7;
    }
    else {
      bVar3 = sens_coolant;
      if (bVar3 < 0xc1) {
        bVar3 = sens_coolant;
        sVar1 = (short)(bVar3 - 1) % 0x20 + 1;
        bVar4 = fuel_film_mass_hi;
        bVar3 = fuel_film_mass_lo;
        uVar7 = fuel_film_mass_lo;
        uVar9 = lib_add_u16_s16_sat(uVar7,(short)(((ushort)bVar4 - (ushort)bVar3) * sVar1) >> 5);
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        fuel_film_mass_factor = (char)uVar9;
        bVar4 = fuel_film_rate_hi;
        bVar3 = fuel_film_rate_lo;
        uVar7 = fuel_film_rate_lo;
        uVar9 = lib_add_u16_s16_sat(uVar7,(short)(((ushort)bVar4 - (ushort)bVar3) * sVar1) >> 5);
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        fuel_film_rate = (char)uVar9;
      }
      else {
        fuel_film_mass_lo = 0;
        uVar7 = fuel_film_mass_hi;
        fuel_film_mass_factor = uVar7;
        fuel_film_rate_lo = 0;
        uVar7 = fuel_film_rate_hi;
        fuel_film_rate = uVar7;
      }
    }
    uVar10 = fuel_film_target;
    uVar9 = fuel_film_mass;
    if (uVar10 < uVar9) {
      uVar7 = sens_coolant;
      uVar7 = lib_interp1d_u8_equidistant((short)&fuel_film_gain_decel,0x5ac3,uVar7);
      fuel_film_gain = uVar7;
      uVar7 = sens_coolant;
      uVar7 = lib_interp1d_u8_equidistant((short)&fuel_film_tau_decel,0x5ac3,uVar7);
      fuel_film_rate = uVar7;
    }
    else {
      uVar9 = fuel_film_flags;
      if ((uVar9 & 0x2000) != 0) {
        uVar9 = fuel_film_flags;
        fuel_film_flags = uVar9 & 0xdfff;
        uVar9 = dtc_ff_control_word;
        if ((uVar9 & 0x2000) == 0) {
          uVar9 = dtc_ff_control_word;
          dtc_ff_control_word = uVar9 & 0x7fff;
        }
        else {
          uVar9 = dtc_ff_control_word;
          dtc_ff_control_word = uVar9 | 0x8000;
        }
      }
      uVar9 = flags_fd1e;
      if ((uVar9 & 0x4000) == 0) {
        uVar9 = dtc_ff_control_word;
        if ((uVar9 & 0x8000) == 0) {
          uVar7 = sens_coolant;
          lib_axis_search_u8_x(0x5adb,uVar7);
          uVar6 = fuel_film_target;
          uVar5 = fuel_film_mass;
          uVar9 = lib_absdiff_u16(uVar6,uVar5);
          uVar10 = lib_interp1d_u16((short)&fuel_film_tipin_thresh_2);
          if ((uVar10 < uVar9) && (bVar3 = fuel_film_tipin_timer, fuel_film_tipin_thresh < bVar3)) {
            uVar9 = fuel_film_flags;
            fuel_film_flags = uVar9 | 0x8000;
            fuel_film_tipin_timer = fuel_film_tipin_thresh;
          }
        }
        else {
          fuel_film_tipin_timer = 0;
        }
      }
      else {
        fuel_film_tipin_timer = fuel_film_tipin_init;
        uVar9 = fuel_film_flags;
        fuel_film_flags = uVar9 & 0x7fff;
        fuel_film_tipin_add = 0;
      }
      uVar9 = fuel_film_flags;
      if ((uVar9 & 0x8000) == 0) {
        fuel_film_tipin_add = 0;
      }
      else {
        bVar3 = fuel_film_tipin_timer;
        if (fuel_film_tipin_thresh < bVar3) {
          uVar7 = sens_coolant;
          uVar7 = lib_interp1d_u8_equidistant((short)&fuel_film_tipin_extra,0x5ac3,uVar7);
          fuel_film_tipin_add = uVar7;
        }
        else {
          if (fuel_film_tipin_thresh == 0) {
            uVar7 = 0;
          }
          else {
            uVar7 = sens_coolant;
            uVar9 = lib_interp1d_u8_equidistant((short)&fuel_film_tipin_extra,0x5ac3,uVar7);
            bVar3 = fuel_film_tipin_timer;
            uVar7 = (undefined1)(((uVar9 & 0xff) * (ushort)bVar3) / (ushort)fuel_film_tipin_thresh);
          }
          fuel_film_tipin_add = uVar7;
        }
      }
      uVar7 = sens_coolant;
      uVar8 = lib_interp1d_u8_equidistant(0x1fc1,0x5ac3,uVar7);
      uVar7 = fuel_film_tipin_add;
      uVar7 = lib_add_u8_sat(uVar8,uVar7);
      fuel_film_gain = uVar7;
    }
  }
  else {
    fuel_film_mass_factor = fuel_film_mass_fixed;
    uVar10 = fuel_film_target;
    uVar9 = fuel_film_mass;
    if (uVar10 < uVar9) {
      fuel_film_gain = fuel_film_gain_fixed_dn;
      fuel_film_rate = fuel_film_rate_fixed_dn;
    }
    else {
      fuel_film_gain = fuel_film_gain_fixed_up;
      fuel_film_rate = fuel_film_rate_fixed_up;
    }
  }
  return;
}



//////// fuel_calc_base @ 13a586  size 678
// callers: 139ba0

/* WARNING: Removing unreachable block (ram,0x13a78e) */
/* WARNING: Removing unreachable block (ram,0x13a7a2) */
/* [high/b34] base fuel E54C from MAP/baro/density/E352/VE; wall-film transient E54E */

ushort fuel_calc_base(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined1 uVar6;
  ushort uVar7;
  undefined2 uVar8;
  ushort uVar9;
  short sVar10;
  int iVar11;
  
  uVar7 = load_map_w;
  uVar8 = load_map_lead;
  uVar7 = lib_add_u16_s16_sat((uVar7 >> 7) << 2,uVar8);
  uVar6 = load_baro_inv;
  uVar8 = lib_sub_u16_floor0(load_map_cap,uVar6);
  uVar9 = lib_mul_u16_q8_sat16(uVar8,0x800);
  if (uVar9 < uVar7) {
    uVar7 = uVar9;
  }
  bVar2 = fuel_alt_offset;
  uVar8 = lib_add_u16_s16_sat(uVar7,((ushort)bVar2 + (short)fuel_base_offset) * 8);
  bVar2 = fuel_density_corr;
  uVar9 = lib_mul_u16_q8_sat16(uVar8,bVar2 + 0x100);
  uVar7 = fuel_corr_e352;
  uVar7 = lib_mul_u16_q8_sat16((uVar9 & 1) + (uVar9 >> 1),(uVar7 >> 7) + 0x100);
  bVar2 = fuel_ve;
  uVar8 = lib_mul_u16_q8_sat16((uVar7 & 1) + (uVar7 >> 1),(ushort)bVar2 * 2 + 0x100);
  fuel_base = uVar8;
  uVar7 = fuel_film_flags;
  if ((uVar7 & 1) == 0) {
    fuel_film_target = 0;
  }
  else {
    bVar2 = fuel_film_mass_factor;
    uVar8 = fuel_base;
    uVar8 = lib_mul_u16_q8_sat16((ushort)bVar2 << 4,uVar8);
    fuel_film_target = uVar8;
  }
  if (((fuel_film_model_opts & 1) == 0) || ((fuel_film_model_opts & 8) == 0)) {
    uVar7 = flags_fd1e;
    if ((uVar7 & 0x4000) != 0) {
      uVar6 = sens_coolant;
      uVar6 = lib_interp1d_u8_equidistant((short)&fuel_film_crank_window,0x5ac2,uVar6);
      fuel_film_crank_window = uVar6;
    }
    cVar1 = fuel_film_crank_window;
    if ((cVar1 == '\0') || (uVar7 = eng_throttle_flags, (uVar7 & 0x20) == 0)) {
      uVar3 = fuel_film_target;
      uVar7 = fuel_film_mass;
      uVar9 = fuel_film_mass;
      if (uVar3 == uVar9 || uVar3 < uVar7) {
        uVar6 = sens_coolant;
        lib_axis_search_u8_x(0x5adb,uVar6);
        uVar8 = lib_interp1d_u16((short)&fuel_film_deadband_down);
        fuel_film_deadband = uVar8;
      }
      else {
        uVar6 = sens_coolant;
        lib_axis_search_u8_x(0x5adb,uVar6);
        uVar8 = lib_interp1d_u16((short)&fuel_film_deadband_up);
        fuel_film_deadband = uVar8;
      }
    }
    else {
      uVar6 = sens_coolant;
      lib_axis_search_u8_x(0x5adb,uVar6);
      uVar8 = lib_interp1d_u16((short)&fuel_film_deadband_crank);
      fuel_film_deadband = uVar8;
    }
    uVar4 = fuel_film_target;
    uVar8 = fuel_film_mass;
    uVar7 = lib_absdiff_u16(uVar4,uVar8);
    uVar9 = fuel_film_deadband;
    if (uVar9 <= uVar7) {
      uVar7 = fuel_film_target;
      uVar9 = fuel_film_mass;
      if (((uVar9 <= uVar7) || (uVar9 = fuel_film_flags, (uVar9 & 0x4000) != 0)) &&
         (uVar9 = flags_fd1e, (uVar9 & 0x4000) == 0)) {
        uVar3 = fuel_film_target;
        uVar7 = fuel_film_mass;
        uVar9 = fuel_film_mass;
        if (uVar3 == uVar9 || uVar3 < uVar7) {
          uVar3 = fuel_film_target;
          uVar9 = fuel_film_mass;
          uVar5 = fuel_film_deadband;
          uVar7 = (uVar3 - uVar9) + uVar5;
          sVar10 = (ushort)CARRY2(uVar3 - uVar9,uVar5) - (ushort)(uVar3 < uVar9);
        }
        else {
          uVar9 = fuel_film_mass;
          uVar5 = fuel_film_deadband;
          uVar7 = (uVar3 - uVar9) - uVar5;
          sVar10 = -(ushort)(uVar3 - uVar9 < uVar5) - (ushort)(uVar3 < uVar9);
        }
        if ((sVar10 < 0) || ((sVar10 < 1 && (uVar7 < 0x8000)))) {
          if ((sVar10 < 0) && ((sVar10 < -1 || (uVar7 < 0x8000)))) {
            uVar7 = 0x8000;
          }
        }
        else {
          uVar7 = 0x7fff;
        }
        uVar6 = fuel_film_gain;
        lib_mul32(uVar7);
        uVar6 = fuel_film_rate;
        lib_mul32();
        iVar11 = lib_div_s32();
        uVar7 = (ushort)iVar11;
        if (iVar11 < 0x8000) {
          if (iVar11 < -0x8000) {
            uVar7 = 0x8000;
          }
        }
        else {
          uVar7 = 0x7fff;
        }
        fuel_wallfilm = uVar7;
        goto LAB_13a804;
      }
    }
    fuel_wallfilm = 0;
  }
  else {
    uVar6 = fuel_trans_progress;
    uVar7 = lib_axis_search_u8_x(0x2017,uVar6);
    uVar9 = fuel_film_flags;
    if ((uVar9 & 0x400) == 0) {
      uVar9 = fuel_film_flags;
      if ((uVar9 & 0x800) == 0) {
        fuel_wallfilm = 0;
      }
      else {
        uVar6 = lib_interp1d_u8((short)&fuel_trans_as_sub);
        sVar10 = lib_mul_u16_q8_sat((ushort)fuel_trans_as_scale << 8,uVar6);
        uVar7 = -sVar10;
        fuel_wallfilm = uVar7;
      }
    }
    else {
      uVar6 = lib_interp1d_u8((short)&fuel_trans_as_add);
      uVar7 = lib_mul_u16_q8_sat((ushort)fuel_trans_as_scale << 8,uVar6);
      fuel_wallfilm = uVar7;
    }
  }
LAB_13a804:
  uVar9 = fuel_film_flags;
  if ((uVar9 & 0x200) == 0) {
    if ((fuel_film_model_opts & 2) == 0) {
      uVar7 = 0;
    }
    else {
      if ((fuel_film_model_opts & 1) != 0) {
        return 1;
      }
      uVar7 = 0;
    }
  }
  return uVar7 & 0xff00;
}



//////// fuel_wallfilm_update @ 13a82c  size 428
// callers: 13866a

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* [med/b34] integrate film state E554/E550, accel/decel flags, progress E260 */

ushort fuel_wallfilm_update(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  byte bVar8;
  short sVar9;
  ushort uVar10;
  
  uVar10 = flags_fd1e;
  if ((uVar10 & 0x4000) == 0) {
    uVar3 = fuel_film_integ;
    fuel_film_mass = uVar3;
    uVar10 = fuel_film_target;
    uVar5 = fuel_film_integ;
    if ((uVar10 < uVar5) && (uVar5 = fuel_film_flags, (uVar5 & 0x4000) == 0)) {
      fuel_film_integ = uVar10;
    }
    else {
      uVar3 = fuel_film_target;
      uVar3 = fuel_film_mass;
      uVar1 = fuel_film_rate;
      lib_mul32();
      uVar3 = fuel_film_target;
      uVar3 = fuel_film_mass;
      uVar3 = fuel_film_mass;
      sVar9 = lib_div_s32();
      sVar6 = fuel_film_mass;
      fuel_film_integ = sVar9 + sVar6;
    }
  }
  else {
    uVar3 = fuel_film_target;
    fuel_film_integ = uVar3;
    fuel_film_mass = uVar3;
    fuel_film_as_subtimer = fuel_film_as_subtimer_init;
    fuel_film_as_counter = fuel_film_as_count_init;
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 & 0xfdff;
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 & 0xfbff;
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 & 0xf7ff;
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 | 0x1000;
    fuel_trans_progress = 0xff;
    fuel_trans_decay_cnt = 0;
  }
  if (((fuel_film_model_opts & 1) == 0) || ((fuel_film_model_opts & 2) == 0)) {
    fuel_film_as_subtimer = fuel_film_as_subtimer_init;
    uVar10 = (ushort)fuel_film_as_count_init;
    fuel_film_as_counter = fuel_film_as_count_init;
    uVar5 = fuel_film_flags;
    fuel_film_flags = uVar5 & 0xfdff;
  }
  else {
    cVar2 = fuel_film_as_counter;
    if (cVar2 == '\0') {
      uVar10 = fuel_film_flags;
      fuel_film_flags = uVar10 | 0x200;
      uVar10 = 0;
    }
    else {
      sVar6 = fuel_film_as_subtimer;
      fuel_film_as_subtimer = sVar6 + -1;
      uVar10 = fuel_film_as_subtimer;
      if (uVar10 == 0) {
        cVar2 = fuel_film_as_counter;
        fuel_film_as_counter = cVar2 + -1;
        fuel_film_as_subtimer = fuel_film_as_subtimer_init;
        uVar5 = fuel_film_flags;
        uVar7 = fuel_film_flags;
        fuel_film_flags = uVar7 & 0xfdff | ((uVar5 & 0x200) >> 9 ^ 1) << 9;
      }
    }
  }
  if ((fuel_film_model_opts & 1) == 0) {
LAB_13a9c2:
    uVar5 = fuel_film_flags;
    fuel_film_flags = uVar5 & 0xfbff;
    uVar5 = fuel_film_flags;
    fuel_film_flags = uVar5 & 0xf7ff;
    uVar5 = fuel_film_flags;
    fuel_film_flags = uVar5 | 0x1000;
    fuel_trans_decay_cnt = 0;
    fuel_trans_progress = 0xff;
    return uVar10;
  }
  if ((fuel_film_model_opts & 8) == 0) {
    uVar10 = 0;
    goto LAB_13a9c2;
  }
  uVar10 = fuel_film_flags;
  if (((uVar10 & 0x400) == 0) && (uVar10 = fuel_film_flags, (uVar10 & 0x1000) != 0)) {
    uVar4 = load_map_pred_hi;
    uVar3 = load_map_pred_lo;
    uVar10 = lib_absdiff_u16(uVar4,uVar3);
    if (uVar10 < _fuel_trans_map_div_thresh) {
LAB_13a946:
      if (((fuel_film_model_opts & 2) == 0) || (uVar10 = fuel_film_flags, (uVar10 & 0x200) == 0))
      goto LAB_13a95c;
    }
    else {
      uVar5 = load_map_pred_hi;
      uVar10 = load_map_pred_lo;
      if (uVar5 < uVar10) goto LAB_13a946;
    }
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 | 0x400;
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 & 0xf7ff;
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 & 0xefff;
    fuel_trans_decay_cnt = 0;
  }
LAB_13a95c:
  uVar10 = fuel_film_flags;
  if (((uVar10 & 0x800) != 0) || (uVar10 = fuel_film_flags, (uVar10 & 0x1000) != 0))
  goto LAB_13a996;
  uVar4 = load_map_pred_hi;
  uVar3 = load_map_pred_lo;
  uVar10 = lib_absdiff_u16(uVar4,uVar3);
  if (uVar10 < _fuel_trans_map_div_thresh) {
LAB_13a980:
    if (((fuel_film_model_opts & 2) == 0) || (uVar10 = fuel_film_flags, (uVar10 & 0x200) != 0))
    goto LAB_13a996;
  }
  else {
    uVar5 = load_map_pred_hi;
    uVar10 = load_map_pred_lo;
    if (uVar10 <= uVar5) goto LAB_13a980;
  }
  uVar10 = fuel_film_flags;
  fuel_film_flags = uVar10 & 0xfbff;
  uVar10 = fuel_film_flags;
  fuel_film_flags = uVar10 | 0x800;
  uVar10 = fuel_film_flags;
  fuel_film_flags = uVar10 & 0xefff;
  fuel_trans_decay_cnt = 0;
LAB_13a996:
  uVar10 = fuel_trans_decay_cnt;
  bVar8 = lib_limit_u8(uVar10 / fuel_trans_progress_div);
  fuel_trans_progress = bVar8;
  sVar6 = fuel_trans_decay_cnt;
  fuel_trans_decay_cnt = sVar6 + 1;
  if (bVar8 == 0xff) {
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 & 0xfbff;
    uVar10 = fuel_film_flags;
    fuel_film_flags = uVar10 & 0xf7ff;
    return 0xff;
  }
  return (ushort)bVar8;
}



//////// fuel_wallfilm_poweron @ 13a9d8  size 4
// callers: 12c7c0

/* [high/b34] set FD4C.13 wall-film power-on flag */

void fuel_wallfilm_poweron(void)

{
  ushort uVar1;
  
  uVar1 = fuel_film_flags;
  fuel_film_flags = uVar1 | 0x2000;
  return;
}



//////// fuel_warmup_alt_reset @ 13a9dc  size 22
// callers: 12c90c

/* [med/b34] reset warm-up alt timers E074/E075, clear FD4E.0/.2 */

void fuel_warmup_alt_reset(void)

{
  ushort uVar1;
  
  uVar1 = fuel_enrich_flags;
  fuel_enrich_flags = uVar1 & 0xfffe;
  uVar1 = fuel_enrich_flags;
  fuel_enrich_flags = uVar1 & 0xfffb;
  fuel_warmup_alt_timer = fuel_warmup_alt_timer_init;
  fuel_warmup_alt_hold = fuel_warmup_alt_hold_init;
  return;
}



//////// fuel_enrich_release_vote @ 13a9f2  size 14
// callers: 12c8a2

/* [med/b34] power-down release of enable vote counter E1F7 (via 0x12FF16) */

void fuel_enrich_release_vote(void)

{
  ushort uVar1;
  
  uVar1 = fuel_enrich_flags;
  if ((uVar1 & 4) == 0) {
    diag_event_counter_bump(0);
    uVar1 = fuel_enrich_flags;
    fuel_enrich_flags = uVar1 | 4;
  }
  return;
}



//////// fuel_calc_enrich @ 13aa00  size 810
// callers: 13895c

/* [med/b34] after-start/warm-up/full-load enrichment E262; charge-temp density E263 */

void fuel_calc_enrich(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  ushort uVar9;
  short sVar10;
  bool bVar11;
  
  bVar1 = pwr_afterrun_timer;
  if ((((short)((ushort)pwr_afterrun_time - (ushort)fuel_enrich_gate_runtime_off) <
        (short)(ushort)bVar1) && (uVar9 = ff_capture_flags, (uVar9 & 0x10) == 0)) &&
     (bVar1 = sens_coolant, fuel_enrich_gate_clt < bVar1)) {
    uVar9 = fuel_enrich_flags;
    fuel_enrich_flags = uVar9 | 8;
    uVar9 = fuel_enrich_flags;
    if ((uVar9 & 4) == 0) {
      diag_event_counter_bump(0);
      uVar9 = fuel_enrich_flags;
      fuel_enrich_flags = uVar9 | 4;
    }
  }
  else {
    uVar9 = fuel_enrich_flags;
    fuel_enrich_flags = uVar9 & 0xfff7;
    uVar9 = fuel_enrich_flags;
    if ((uVar9 & 4) != 0) {
      diag_event_counter_bump(1);
      uVar9 = fuel_enrich_flags;
      fuel_enrich_flags = uVar9 & 0xfffb;
    }
  }
  uVar9 = flags_fd1e;
  if ((uVar9 & 0x4000) != 0) {
    uVar9 = fuel_enrich_flags;
    if (((uVar9 & 8) == 0) &&
       ((((uVar9 = ff_capture_flags, (uVar9 & 0x10) == 0 &&
          (bVar1 = sens_coolant, fuel_as_hot_clt_thr < bVar1)) &&
         (bVar1 = sens_iat, fuel_as_hot_iat_thr < bVar1)) ||
        (((uVar9 = ff_capture_flags, (uVar9 & 0x10) != 0 &&
          (bVar1 = sens_coolant, fuel_as_hot_clt_thr2 < bVar1)) &&
         (bVar1 = sens_iat, fuel_as_hot_iat_thr2 < bVar1)))))) {
      uVar6 = sens_iat;
      sVar10 = lib_interp1d_u8_equidistant((short)&fuel_afterstart_hot_iat,0x5ac3,uVar6);
      fuel_afterstart = sVar10 << 8;
      uVar9 = fuel_enrich_flags;
      fuel_enrich_flags = uVar9 & 0xfffd;
      fuel_afterstart_timer = fuel_afterstart_period_hot;
    }
    else {
      uVar6 = sens_coolant;
      sVar10 = lib_interp1d_u8_equidistant((short)&fuel_afterstart_clt,0x5ac3,uVar6);
      bVar1 = fuel_restart_factor_out;
      bVar3 = fuel_restart_factor_out;
      uVar7 = lib_sub_u16_floor0((ushort)bVar3 + ((ushort)fuel_as_restart_gain * (ushort)bVar1 >> 8)
                                 ,fuel_as_restart_gain);
      uVar7 = lib_mul_u16_q8_sat16(uVar7,sVar10 << 8);
      fuel_afterstart = uVar7;
      uVar9 = fuel_enrich_flags;
      fuel_enrich_flags = uVar9 | 2;
      uVar6 = sens_coolant;
      lib_axis_search_u8_x(0x5acf,uVar6);
      uVar6 = lib_interp1d_u8((short)&fuel_afterstart_decay_period);
      fuel_afterstart_timer = uVar6;
    }
    uVar9 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar8 = PSW;
    uVar9 = fuel_enrich_flags;
    fuel_enrich_flags = uVar9 & 0xfffe | (uVar8 & 0x40) >> 6 ^ 1;
  }
  bVar11 = false;
  uVar9 = diag_lamp_status;
  if ((uVar9 & 0x800) == 0) {
    fuel_warmup_alt_timer = fuel_warmup_alt_timer_init;
    fuel_warmup_alt_hold = fuel_warmup_alt_hold_init;
  }
  else {
    cVar2 = fuel_warmup_alt_timer;
    if (cVar2 == '\0') {
      cVar2 = fuel_warmup_alt_hold;
      if (cVar2 != '\0') {
        bVar11 = true;
      }
    }
    else {
      fuel_warmup_alt_hold = fuel_warmup_alt_hold_init;
    }
  }
  if (bVar11) {
    uVar6 = sens_coolant;
    uVar6 = lib_interp1d_u8_equidistant((short)&fuel_warmup_clt_alt,0x5ac2,uVar6);
    fuel_warmup = uVar6;
  }
  else {
    uVar6 = sens_coolant;
    uVar6 = lib_interp1d_u8_equidistant((short)&fuel_warmup_clt,0x5ac3,uVar6);
    fuel_warmup = uVar6;
  }
  bVar1 = fuel_warmup_map_sel;
  uVar6 = load_map_rel;
  uVar6 = lib_interp1d_u8_equidistant((short)&fuel_warmup_load_map + (ushort)bVar1 * 9,0x5ac2,uVar6)
  ;
  fuel_warmup_load = uVar6;
  uVar6 = sens_coolant;
  uVar6 = lib_interp1d_u8_equidistant((short)&fuel_warmup_load_weight,0x5ac3,uVar6);
  fuel_warmup_load_wt = uVar6;
  uVar9 = fuel_afterstart;
  bVar1 = fuel_warmup;
  bVar3 = fuel_warmup_load;
  bVar4 = fuel_warmup_load_wt;
  sVar10 = (short)((uVar9 >> 8) + (ushort)bVar1 * 2 + ((short)((bVar3 - 0x80) * (ushort)bVar4) >> 7)
                  ) >> 1;
  if (sVar10 < 0x100) {
    if (sVar10 < 0) {
      sVar10 = 0;
    }
  }
  else {
    sVar10 = 0xff;
  }
  fuel_enrich_part = (char)sVar10;
  lib_axis_save_x();
  uVar6 = load_map_rel;
  lib_axis_search_u8_y(0x5adb,uVar6);
  bVar1 = sens_coolant;
  uVar9 = (ushort)bVar1 * 2 - 0x40;
  if ((short)uVar9 < 0x100) {
    if ((short)uVar9 < 0) {
      uVar9 = 0;
    }
  }
  else {
    uVar9 = 0xff;
  }
  fuel_dbg_fullload_clt_idx = (char)uVar9;
  uVar8 = lib_interp2d_u8((short)&fuel_fullload_enrich_map);
  uVar9 = lib_interp1d_u8_equidistant((short)&fuel_fullload_enrich_clt,0x5ac3,uVar9 & 0xff);
  sVar10 = (uVar8 & 0xff) + (uVar9 & 0xff) + -0x80;
  if (sVar10 < 0x100) {
    if (sVar10 < 0) {
      sVar10 = 0;
    }
  }
  else {
    sVar10 = 0xff;
  }
  fuel_enrich_full = (char)sVar10;
  uVar9 = inj_seq_flags;
  if ((uVar9 & 0x80) == 0) {
    bVar1 = fuel_fullload_blend;
    bVar4 = fuel_enrich_part;
    bVar3 = fuel_fullload_blend;
    bVar5 = fuel_enrich_full;
    fuel_enrich = (char)((0x100 - (ushort)bVar1) * (ushort)bVar4 + (bVar3 + 1) * (ushort)bVar5 >> 8)
    ;
  }
  else {
    fuel_enrich = 0x20;
  }
  bVar1 = sens_iat;
  bVar3 = sens_coolant;
  if (bVar1 < bVar3) {
    uVar6 = sens_map;
    uVar9 = lib_interp1d_u8_equidistant((short)&fuel_chargetemp_map,0x5ac2,uVar6);
    bVar1 = sens_map;
    uVar6 = eng_speed_rpm32;
    uVar8 = lib_interp1d_u8_equidistant((short)&fuel_chargetemp_rpm,0x5ac3,uVar6);
    sVar10 = ((uVar8 & 0xff) + (ushort)fuel_chargetemp_offset) -
             ((short)(((uVar9 & 0xff) - 0x80) * (ushort)bVar1) >> 7);
    if (sVar10 < 0) {
      bVar1 = sens_iat;
      uVar9 = (ushort)bVar1;
    }
    else {
      if (0xff < sVar10) {
        sVar10 = 0xff;
      }
      bVar4 = sens_coolant;
      bVar1 = sens_iat;
      bVar3 = sens_iat;
      uVar9 = (ushort)bVar3 + ((short)(((ushort)bVar4 - (ushort)bVar1) * sVar10) >> 8);
    }
  }
  else {
    bVar1 = sens_iat;
    uVar9 = (ushort)bVar1;
  }
  uVar6 = lib_interp1d_u8_equidistant((short)&fuel_density_corr,0x5ac2,uVar9 & 0xff);
  fuel_density_corr = uVar6;
  fuel_charge_temp = (char)uVar9;
  return;
}



//////// fuel_afterstart_decay @ 13ad2a  size 88
// callers: 13866a

/* [med/b34] decay after-start enrichment E55C every E264 ticks */

void fuel_afterstart_decay(void)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  
  uVar2 = fuel_enrich_flags;
  if (((uVar2 & 1) == 0) && (uVar2 = flags_fd1e, (uVar2 & 0x4000) == 0)) {
    cVar1 = fuel_afterstart_timer;
    if (cVar1 == '\0') {
      uVar5 = fuel_afterstart;
      uVar5 = lib_mul_u16_q8_sat16(uVar5,fuel_afterstart_decay);
      fuel_afterstart = uVar5;
      uVar2 = fuel_enrich_flags;
      if ((uVar2 & 2) == 0) {
        fuel_afterstart_timer = fuel_afterstart_period_hot;
      }
      else {
        uVar4 = sens_coolant;
        lib_axis_search_u8_x(0x5acf,uVar4);
        uVar4 = lib_interp1d_u8((short)&fuel_afterstart_decay_period);
        fuel_afterstart_timer = uVar4;
      }
    }
    else {
      cVar1 = fuel_afterstart_timer;
      fuel_afterstart_timer = cVar1 + -1;
    }
    uVar5 = fuel_afterstart;
    uVar5 = PSW;
    uVar2 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar5 = fuel_enrich_flags;
    uVar3 = PSW;
    uVar2 = fuel_enrich_flags;
    fuel_enrich_flags = uVar2 & 0xfffe | (uVar3 & 0x40) >> 6 ^ 1;
  }
  return;
}



//////// load_map_init @ 13ad82  size 162
// callers: 12c90c

/* [med/b34] MAP+TPS read/filter at init -> E55E/E26C/E26B, F990 */

void load_map_init(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  char cVar4;
  undefined2 uVar5;
  
  can_tps_lo_thr = load_map_filt_init_hi >> 6;
  can_tps_hi_thr = load_map_filt_init_lo >> 6;
  uVar5 = adc_read_map_init();
  adc_convert_desc(0x6094,uVar5,0xe364);
  uVar5 = adc_conv_result;
  load_map_w_raw = uVar5;
  sens_map_raw = (char)((ushort)uVar5 >> 8);
  uVar5 = load_map_w_raw;
  load_map_w = uVar5;
  uVar2 = (undefined1)((ushort)uVar5 >> 8);
  sens_map = uVar2;
  uVar3 = load_baro_inv;
  uVar3 = lib_add_u8_sat(uVar2,uVar3);
  load_map_rel = uVar3;
  uVar1 = adc_ch4_tps;
  sens_tps_raw4 = (char)((uVar1 & 0x3ff) >> 2);
  uVar1 = adc_ch4_tps;
  cVar4 = adc_convert_desc((short)&sens_tps_conv_desc,uVar1 & 0x3ff,0xe364);
  uVar5 = adc_conv_scratch;
  sens_tps_adc_w = uVar5;
  if (cVar4 == '\0') {
    uVar5 = adc_conv_result;
    sens_tps = (char)((ushort)uVar5 >> 8);
  }
  else {
    sens_tps = 0x80;
  }
  sens_tps_read();
  sens_tps_relative();
  return;
}



//////// fuel_inj_reset_tail @ 13ae24  size 6
// callers: 12c9d6

/* [high/b34] trampoline to FUN_13B614 fuel sub-init */

void fuel_inj_reset_tail(void)

{
  load_baro_state_reset();
  return;
}



//////// load_baro_reset @ 13ae2a  size 32
// callers: 12c7c0

/* [med/b35] key-on/stop reset of MAP-plausibility & baro-learn state (calls 13b614, clears
   E277/E562/E27C/E279, E27B=0xff) */

void load_baro_reset(void)

{
  ushort uVar1;
  
  load_baro_state_reset();
  uVar1 = fuel_enrich_flags;
  fuel_enrich_flags = uVar1 & 0xfeff;
  tps_init_cnt = 0;
  tps_closed_accum = 0;
  uVar1 = fuel_enrich_flags;
  fuel_enrich_flags = uVar1 & 0xffdf;
  uVar1 = fuel_enrich_flags;
  fuel_enrich_flags = uVar1 & 0xffbf;
  map_plaus_fault_cnt = 0;
  map_plaus_ref = 0;
  map_plaus_ramp_timer = 0xff;
  return;
}



//////// load_baro_force_store @ 13ae4a  size 28
// callers: 1382c8

/* [low/b35] shutdown: force closed TPS to max and store baro into NVM E7F8 unless pass==5 */

void load_baro_force_store(short param_1)

{
  sens_tps_closed_learn = sens_tps_closed_max;
  if (param_1 != 5) {
    nv_write_u8_cs(0xe7f8,0,param_1);
  }
  return;
}



//////// load_baro_learn @ 13ae66  size 298
// callers: 1389e6

/* [med/b35] baro learn at idle (curve 0x2267), altitude offset E26A, MAP plausibility DTC 0x15 */

ushort load_baro_learn(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  ushort uVar4;
  byte bVar5;
  undefined1 uVar6;
  byte bVar7;
  ushort uVar8;
  
  uVar8 = immo_status_word;
  if ((uVar8 & 0x8000) == 0) goto LAB_13af00;
  uVar8 = fuel_enrich_flags;
  if ((uVar8 & 0x1000) == 0) {
    baro_learn_delay = load_baro_learn_delay;
    uVar8 = fuel_enrich_flags;
    fuel_enrich_flags = uVar8 & 0xffef;
  }
  else {
    cVar2 = baro_learn_delay;
    if (cVar2 == '\0') {
      bVar5 = eng_speed_rpm32;
      if (bVar5 < load_baro_rpm32_max) {
        bVar7 = idle_target_rpm32;
        bVar1 = idle_target_rpm32;
        if (bVar5 != bVar1 && bVar7 <= bVar5) {
          uVar8 = fuel_enrich_flags;
          fuel_enrich_flags = uVar8 | 0x10;
          goto LAB_13aea0;
        }
      }
      uVar8 = fuel_enrich_flags;
      fuel_enrich_flags = uVar8 & 0xffef;
    }
    else {
      cVar2 = baro_learn_delay;
      baro_learn_delay = cVar2 + -1;
      uVar8 = fuel_enrich_flags;
      fuel_enrich_flags = uVar8 & 0xffef;
    }
  }
LAB_13aea0:
  bVar5 = load_baro_inv;
  uVar8 = DAT_00fd90;
  if ((uVar8 & 0x2000) == 0) {
    uVar8 = fuel_enrich_flags;
    if ((uVar8 & 0x10) == 0) {
      bVar7 = sens_map;
      if ((byte)~bVar5 < bVar7) {
        bVar5 = sens_map;
        bVar5 = ~bVar5;
      }
    }
    else {
      uVar6 = crank_rpm_axis;
      uVar6 = lib_interp1d_u8_equidistant((short)&load_baro_idle_offset,0x5ac2,uVar6);
      bVar5 = sens_map;
      bVar5 = lib_sub_u8_floor0(~bVar5,uVar6);
    }
  }
  else {
    uVar8 = diag_fault_flags;
    if ((uVar8 & 0x2000) != 0) {
      bVar5 = load_baro_subst;
    }
  }
  nv_write_u8_cs(0xe7f8,bVar5);
  uVar6 = sens_map;
  uVar6 = lib_add_u8_sat(uVar6,bVar5);
  load_map_rel = uVar6;
LAB_13af00:
  bVar5 = load_baro_inv;
  uVar8 = (ushort)fuel_alt_offset_gain * (ushort)bVar5 >> 8;
  fuel_alt_offset = (char)((ushort)fuel_alt_offset_gain * (ushort)bVar5 >> 8);
  uVar4 = fuel_enrich_flags;
  if (((uVar4 & 0x2000) != 0) &&
     ((uVar4 = DAT_00fd90, (uVar4 & 0x2000) == 0 ||
      (uVar4 = diag_fault_flags, (uVar4 & 0x2000) == 0)))) {
    bVar5 = crank_start_timer;
    uVar8 = (ushort)bVar5;
    if (((bVar5 == 0) && (uVar4 = DAT_00fd90, (uVar4 & 0x40) == 0)) ||
       ((uVar4 = fuel_enrich_flags, (uVar4 & 0x10) != 0 &&
        (uVar4 = DAT_00fd90, (uVar4 & 0x1000) == 0)))) {
      uVar3 = map_plaus_ref;
      uVar6 = sens_map_raw;
      uVar6 = lib_sub_u8_floor0(uVar3,uVar6);
      map_plaus_diff = uVar6;
      uVar6 = map_plaus_ramp_timer;
      bVar7 = lib_interp1d_u8_equidistant((short)&load_map_plaus,0x5ac2,uVar6);
      bVar5 = map_plaus_diff;
      if (bVar7 < bVar5) {
        uVar8 = dtc2_set_clear_fault(1,0x15,0);
      }
      else {
        uVar8 = Ram00fddc;
        if ((uVar8 & 0x400) == 0) {
          dtc2_set_clear_fault(0,0x15,0);
        }
        bVar5 = map_plaus_ramp_timer;
        uVar8 = (ushort)bVar5;
        if (map_plaus_ramp_reset <= bVar5) {
          uVar6 = sens_map_raw;
          map_plaus_ref = uVar6;
          map_plaus_ramp_timer = 0;
        }
      }
    }
  }
  return uVar8;
}



//////// load_map_update @ 13af90  size 468
// callers: 1389c6

/* [med/b35] MAP filter E55E/E26C, baro learn at standstill, MAP diag DTC 2/9 */

void load_map_update(void)

{
  bool bVar1;
  undefined1 uVar2;
  ushort uVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  undefined1 uVar7;
  undefined2 uVar8;
  
  if ((((immo_option_byte & 0x20) == 0) && (cVar4 = immo_is_passed(), cVar4 != '\0')) ||
     (((immo_option_byte & 0x20) != 0 && (cVar4 = immo_alt_is_authorized(), cVar4 != '\0')))) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  uVar3 = flags_fd1e;
  if ((uVar3 & 0x1000) != 0) goto LAB_13b078;
  uVar8 = adc_read_map();
  adc_convert_desc(0x6094,uVar8,0xe364);
  uVar8 = adc_conv_result;
  load_map_w_raw = uVar8;
  bVar6 = (byte)((ushort)uVar8 >> 8);
  uVar3 = eng_throttle_flags;
  if (((((uVar3 & 0x80) == 0) || (uVar3 = immo_status_word, (uVar3 & 0x8000) != 0)) ||
      (uVar3 = DAT_00fd90, (uVar3 & 0x40) != 0)) ||
     ((uVar3 = fuel_enrich_flags, (uVar3 & 0x80) == 0 || (load_map_diag_min <= bVar6)))) {
LAB_13b016:
    uVar3 = diag_fault_flags;
    if ((uVar3 & 0x2000) == 0) {
      dtc2_set_clear_fault(0,2,0);
    }
  }
  else {
    uVar7 = sens_map_raw;
    bVar5 = lib_absdiff_u8(bVar6,uVar7);
    if (load_map_diag_maxdiff <= bVar5) goto LAB_13b016;
    dtc2_set_clear_fault(1,2,load_map_diag_debounce);
  }
  uVar3 = fuel_enrich_flags;
  if ((uVar3 & 0x80) != 0) {
    uVar7 = sens_map;
    load_map_cranking_ref = uVar7;
    uVar3 = fuel_enrich_flags;
    fuel_enrich_flags = uVar3 | 0x40;
  }
  sens_map_raw = bVar6;
  uVar3 = DAT_00fd90;
  if ((((uVar3 & 0x2000) == 0) || (uVar3 = diag_fault_flags, (uVar3 & 0x2000) == 0)) &&
     ((uVar3 = DAT_00fd92, (uVar3 & 0x400) == 0 || (uVar3 = Ram00fddc, (uVar3 & 0x400) == 0)))) {
    uVar8 = load_map_w_raw;
    load_map_w = uVar8;
  }
  else {
    bVar6 = load_baro_inv;
    bVar6 = ~bVar6;
    load_map_w = (ushort)bVar6 << 8;
  }
  uVar8 = load_map_w;
  sens_map = (char)((ushort)uVar8 >> 8);
  uVar7 = load_baro_inv;
  uVar7 = lib_add_u8_sat(bVar6,uVar7);
  load_map_rel = uVar7;
LAB_13b078:
  uVar3 = immo_status_word;
  if ((uVar3 & 0x8000) == 0) {
    uVar3 = DAT_00fd90;
    if ((uVar3 & 0x2000) == 0) {
      uVar3 = eng_throttle_flags;
      if ((((uVar3 & 0x80) == 0) || (bVar1)) || (uVar3 = fuel_enrich_flags, (uVar3 & 0x80) == 0)) {
        map_plaus_fault_cnt = 0;
      }
      else {
        bVar6 = load_map_rel;
        bVar5 = load_map_rel;
        if (((byte)~load_map_baro_hi == bVar5 || (byte)~load_map_baro_hi < bVar6) ||
           (bVar6 = load_map_rel, bVar6 <= load_map_baro_lo)) {
          map_plaus_fault_cnt = 0;
        }
        else {
          uVar2 = load_map_cranking_ref;
          uVar7 = sens_map;
          bVar6 = lib_sub_u8_floor0(uVar2,uVar7);
          if ((load_map_baro_diff_lo < bVar6) && (bVar6 < load_map_baro_hi)) {
            bVar6 = map_plaus_fault_cnt;
            if (bVar6 < load_map_baro_cnt) {
              uVar7 = map_plaus_fault_cnt;
              uVar7 = lib_add_u8_sat(uVar7,1);
              map_plaus_fault_cnt = uVar7;
            }
            else {
              dtc2_set_clear_fault(1,9,0);
            }
          }
        }
        uVar2 = load_map_cranking_ref;
        uVar7 = sens_map;
        bVar6 = lib_absdiff_u8(uVar2,uVar7);
        uVar3 = DAT_00fd90;
        if ((((uVar3 & 0x40) == 0) && (uVar3 = diag_lamp_status, (uVar3 & 0x4000) != 0)) &&
           ((bVar6 < load_map_baro_maxdiff &&
            ((((uVar3 = fuel_enrich_flags, (uVar3 & 0x8000) == 0 &&
               (uVar3 = DAT_00fd90, (uVar3 & 0x80) == 0)) &&
              (uVar3 = fuel_cut_flags, (uVar3 & 0x8000) == 0)) &&
             (cVar4 = crank_start_timer, cVar4 == '\0')))))) {
          bVar6 = sens_map;
          nv_write_u8_cs(0xe7f8,~bVar6);
        }
      }
    }
    else {
      map_plaus_fault_cnt = 0;
      uVar3 = diag_fault_flags;
      if ((uVar3 & 0x2000) != 0) {
        nv_write_u8_cs(0xe7f8,load_baro_subst);
      }
    }
    uVar7 = sens_map;
    uVar2 = load_baro_inv;
    uVar7 = lib_add_u8_sat(uVar7,uVar2);
    load_map_rel = uVar7;
  }
  else {
    map_plaus_fault_cnt = 0;
  }
  uVar3 = fuel_enrich_flags;
  fuel_enrich_flags = uVar3 | 0x80;
  return;
}



//////// sens_tps_process @ 13b164  size 786
// callers: 138802

/* [med/b35] TPS closed-position learning E6C1, idle switch FD6C.5, TPS->MAP substitute */

void sens_tps_process(void)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  byte extraout_RH4;
  undefined2 uVar8;
  ushort uVar9;
  
  sens_tps_read();
  uVar9 = eng_throttle_flags;
  if ((((uVar9 & 0x80) == 0) || (bVar5 = tps_init_cnt, 7 < bVar5)) ||
     (uVar9 = fuel_enrich_flags, (uVar9 & 0x100) != 0)) {
    bVar5 = sens_tps;
    uVar7 = sens_tps_closed_learn;
    bVar4 = lib_add_u8_sat(uVar7,sens_tps_closed_jump);
    bVar1 = sens_tps;
    if (bVar4 < bVar1) {
      tps_closed_accum = (ushort)bVar5 << 8;
    }
    else {
      bVar1 = tps_step;
      if (bVar1 <= sens_tps_learn_step_max) {
        uVar8 = tps_closed_accum;
        uVar8 = lib_lerp_u16(uVar8,(ushort)bVar5 << 8,(ushort)sens_tps_closed_lerp << 8);
        tps_closed_accum = uVar8;
        uVar9 = tps_closed_accum;
        if ((ushort)bVar4 * 0x100 < uVar9) {
          tps_closed_accum = (ushort)bVar4 * 0x100;
        }
      }
    }
    uVar8 = tps_closed_accum;
    lib_add_u16_sat(uVar8,0x7f);
    uVar9 = eng_throttle_flags;
    if (((uVar9 & 0x80) != 0) && (uVar9 = DAT_00fd90, (uVar9 & 0x1000) == 0)) {
      if (extraout_RH4 < sens_tps_closed_max) {
        uVar9 = fuel_enrich_flags;
        if (((uVar9 & 0x200) == 0) &&
           (bVar5 = sens_tps_closed_learn,
           (ushort)extraout_RH4 <= (ushort)bVar5 + (ushort)sens_tps_learn_win1)) {
          uVar9 = fuel_enrich_flags;
          fuel_enrich_flags = uVar9 | 0x200;
          cVar2 = tps_learn_cnt1;
          tps_learn_cnt1 = cVar2 + -1;
          tps_learn_cnt2 = sens_tps_learn_cnt2_init;
        }
        uVar9 = fuel_enrich_flags;
        if (((uVar9 & 0x400) == 0) &&
           (bVar5 = sens_tps_closed_learn,
           (ushort)extraout_RH4 <= (ushort)bVar5 + (ushort)sens_tps_learn_win2)) {
          uVar9 = fuel_enrich_flags;
          fuel_enrich_flags = uVar9 | 0x400;
          cVar2 = tps_learn_cnt2;
          tps_learn_cnt2 = cVar2 + -1;
        }
        cVar2 = tps_learn_cnt1;
        if ((cVar2 != '\0') && (cVar2 = tps_learn_cnt2, cVar2 != '\0')) {
          bVar5 = sens_tps_closed_learn;
          bVar1 = sens_tps_closed_learn;
          if (extraout_RH4 != bVar1 && bVar5 <= extraout_RH4) goto LAB_13b2f0;
        }
        sens_tps_closed_learn = extraout_RH4;
        tps_learn_cnt1 = sens_tps_learn_cnt1_init;
        tps_learn_cnt2 = sens_tps_learn_cnt2_init;
      }
      else if (sens_tps_closed_max + 6 <= (ushort)extraout_RH4) {
        uVar9 = fuel_enrich_flags;
        fuel_enrich_flags = uVar9 & 0xfdff;
        uVar9 = fuel_enrich_flags;
        fuel_enrich_flags = uVar9 & 0xfbff;
      }
    }
LAB_13b2f0:
    uVar9 = DAT_00fd90;
    if ((uVar9 & 0x1000) == 0) {
      uVar9 = fuel_enrich_flags;
      fuel_enrich_flags = uVar9 & 0xf7ff;
      bVar5 = sens_tps_closed_learn;
      if ((ushort)bVar5 + (ushort)sens_tps_closed_hyst < (ushort)extraout_RH4) {
        if ((ushort)sens_tps_closed_win + (ushort)bVar5 + (ushort)sens_tps_closed_hyst <
            (ushort)extraout_RH4) {
          uVar9 = eng_throttle_flags;
          eng_throttle_flags = uVar9 & 0xffdf;
        }
      }
      else {
        uVar9 = eng_throttle_flags;
        eng_throttle_flags = uVar9 | 0x20;
      }
    }
    else {
      uVar9 = fuel_enrich_flags;
      if ((uVar9 & 0x800) == 0) {
        uVar7 = sens_tps_closed_learn;
        bVar5 = lib_add_u8_sat(uVar7,sens_tps_closed_fault_off);
        if (sens_tps_closed_max < bVar5) {
          bVar5 = sens_tps_closed_max;
        }
        else {
        }
        sens_tps_closed_learn = bVar5;
        uVar9 = fuel_enrich_flags;
        fuel_enrich_flags = uVar9 | 0x800;
      }
      uVar9 = eng_throttle_flags;
      eng_throttle_flags = uVar9 & 0xffdf;
    }
    uVar9 = fuel_enrich_flags;
    fuel_enrich_flags = uVar9 | 0x20;
  }
  else {
    uVar9 = flags_fd1e;
    if ((uVar9 & 0x4000) == 0) {
      uVar9 = fuel_enrich_flags;
      fuel_enrich_flags = uVar9 | 0x100;
      uVar7 = sens_tps_closed_learn;
      bVar5 = lib_add_u8_sat(uVar7,sens_tps_closed_fault_off);
      if (sens_tps_closed_max < bVar5) {
        bVar5 = sens_tps_closed_max;
      }
      else {
      }
      sens_tps_closed_learn = bVar5;
      tps_closed_accum = (ushort)bVar5 << 8;
    }
    else {
      bVar5 = sens_tps;
      sVar3 = tps_closed_accum;
      tps_closed_accum = sVar3 + (ushort)bVar5;
      cVar2 = tps_init_cnt;
      if (cVar2 == '\a') {
        uVar9 = tps_closed_accum;
        tps_closed_accum = (uVar9 >> 3) << 8;
        bVar5 = (byte)(uVar9 >> 3);
        if (sens_tps_closed_max < bVar5) {
          uVar7 = sens_tps_closed_learn;
          bVar5 = lib_add_u8_sat(uVar7,sens_tps_closed_fault_off);
          if (sens_tps_closed_max < bVar5) {
            bVar5 = sens_tps_closed_max;
          }
          else {
          }
          sens_tps_closed_learn = bVar5;
        }
        else {
          sens_tps_closed_learn = bVar5;
        }
      }
    }
    cVar2 = tps_init_cnt;
    tps_init_cnt = cVar2 + '\x01';
    tps_learn_cnt1 = sens_tps_learn_cnt1_init;
    tps_learn_cnt2 = sens_tps_learn_cnt2_init;
  }
  sens_tps_relative();
  uVar9 = flags_fd1e;
  if ((uVar9 & 0x1000) == 0) {
    return;
  }
  uVar8 = fuel_get_map_x3();
  adc_convert_desc(0x6094,uVar8,0xe364);
  uVar8 = adc_conv_result;
  load_map_w_raw = uVar8;
  sens_map_raw = (char)((ushort)uVar8 >> 8);
  uVar9 = load_vacuum_amt;
  uVar9 = uVar9 / sens_tps_map_div;
  if (0xff < uVar9) {
    uVar9 = 0xff;
  }
  load_tps_map_idx = (char)uVar9;
  uVar9 = lib_interp1d_u8_equidistant(0x223a,0x5ac2,uVar9 & 0xff);
  bVar5 = load_baro_inv;
  uVar7 = (undefined1)((uVar9 & 0xff) * (ushort)(byte)~bVar5 >> 8);
  load_map_from_tps = uVar7;
  uVar9 = eng_throttle_flags;
  if (((((uVar9 & 0x80) != 0) && (uVar9 = DAT_00fd90, (uVar9 & 0x1000) == 0)) &&
      (uVar9 = DAT_00fd2c, (uVar9 & 0x40) == 0)) &&
     ((uVar9 = DAT_00fd96, (uVar9 & 0x8000) == 0 &&
      (bVar5 = eng_speed_rpm32, sens_tps_map_rpm_min < bVar5)))) {
    uVar6 = sens_map_raw;
    bVar5 = lib_absdiff_u8(uVar6,uVar7);
    if (DAT_10a238 < bVar5) {
      bVar5 = tps_map_diff_cnt;
      if ((sens_tps_map_diff_lim <= bVar5) &&
         ((bVar5 = sens_map_raw, bVar5 < sens_tps_map_load_lo ||
          ((sens_tps_map_load_hi < bVar5 && (bVar5 = sens_tps_rel, bVar5 < sens_tps_map_rel_min)))))
         ) {
        dtc2_counter_e653_inc();
        tps_map_diff_cnt = 0;
      }
      goto LAB_13b422;
    }
  }
  tps_map_diff_cnt = 0;
  uVar9 = diag_fault_flags;
  if ((uVar9 & 0x2000) == 0) {
    dtc2_set_clear_fault(0,2,0);
  }
LAB_13b422:
  uVar9 = DAT_00fd90;
  if ((((uVar9 & 0x2000) == 0) || (uVar9 = diag_fault_flags, (uVar9 & 0x2000) == 0)) &&
     ((uVar9 = DAT_00fd92, (uVar9 & 0x400) == 0 || (uVar9 = Ram00fddc, (uVar9 & 0x400) == 0)))) {
    uVar8 = load_map_w_raw;
    load_map_w = uVar8;
  }
  else {
    uVar9 = DAT_00fd2c;
    if ((uVar9 & 0x40) == 0) {
      bVar5 = load_map_from_tps;
    }
    else {
      bVar5 = load_baro_inv;
      bVar5 = ~bVar5;
    }
    load_map_w = (ushort)bVar5 << 8;
  }
  uVar8 = load_map_w;
  uVar6 = (undefined1)((ushort)uVar8 >> 8);
  sens_map = uVar6;
  uVar9 = fuel_enrich_flags;
  fuel_enrich_flags = uVar9 | 0x40;
  uVar7 = load_baro_inv;
  uVar7 = lib_add_u8_sat(uVar6,uVar7);
  load_map_rel = uVar7;
  return;
}



//////// sens_tps_map_diff_inc @ 13b476  size 16
// callers: 13866a

/* [high/b35] E274 += 1 (saturating) TPS-vs-MAP plausibility timer, 180deg task */

void sens_tps_map_diff_inc(void)

{
  undefined1 uVar1;
  
  uVar1 = tps_map_diff_cnt;
  uVar1 = lib_add_u8_sat(uVar1,1);
  tps_map_diff_cnt = uVar1;
  return;
}



//////// sens_coolant_warm_flag @ 13b486  size 50
// callers: 138a64

/* [med/b35] coolant-warm latch FD4E.13 vs cal 0x227B/0x227C; advances E27B (dormant: 0x227B=0xff)
    */

void sens_coolant_warm_flag(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  byte bVar5;
  
  cVar3 = map_plaus_ramp_timer;
  if (cVar3 != -1) {
    cVar3 = map_plaus_ramp_timer;
    map_plaus_ramp_timer = cVar3 + '\x01';
  }
  bVar1 = sens_coolant;
  if (coolant_warm_thr < bVar1) {
    uVar4 = fuel_enrich_flags;
    fuel_enrich_flags = uVar4 | 0x2000;
    return;
  }
  bVar5 = lib_sub_u8_floor0(coolant_warm_thr,coolant_warm_hyst);
  bVar1 = sens_coolant;
  bVar2 = sens_coolant;
  if (bVar5 != bVar2 && bVar1 <= bVar5) {
    uVar4 = fuel_enrich_flags;
    fuel_enrich_flags = uVar4 & 0xdfff;
  }
  return;
}



//////// sens_tps_read @ 13b4b8  size 168
// callers: 13b164 13ad82

/* [high/b35] TPS ch4 conversion desc 0x607C, DTC 3, E26D/E270/E272 */

void sens_tps_read(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  
  uVar3 = adc_ch4_tps;
  sens_tps_raw4 = (char)((uVar3 & 0x3ff) >> 2);
  uVar3 = adc_ch4_tps;
  cVar5 = adc_convert_desc((short)&sens_tps_conv_desc,uVar3 & 0x3ff,0xe364);
  uVar2 = adc_conv_scratch;
  sens_tps_adc_w = uVar2;
  if (cVar5 == '\0') {
    uVar2 = adc_conv_result;
    uVar6 = (undefined1)((ushort)uVar2 >> 8);
    dtc2_set_clear_fault(0,3,0);
    uVar7 = sens_tps;
    uVar7 = lib_absdiff_u8(uVar7,uVar6);
    tps_step = uVar7;
  }
  else {
    uVar6 = 0x80;
    dtc2_set_clear_fault(1,3,0);
  }
  uVar3 = DAT_00fd90;
  if (((uVar3 & 0x1000) == 0) || (uVar3 = diag_fault_flags, (uVar3 & 0x1000) != 0)) {
    sens_tps = uVar6;
  }
  bVar1 = sens_map_raw;
  if ((((sens_tps_map_load_lo < bVar1) && (bVar1 < sens_tps_map_load_hi)) &&
      (uVar3 = DAT_00fd90, (uVar3 & 0x800) == 0)) &&
     (bVar1 = tps_map_diff_cnt, sens_tps_map_diff_lim < bVar1)) {
    tps_map_diff_cnt = 0;
    dtc2_counter_e654_inc();
  }
  uVar2 = can_status_flags;
  uVar4 = DAT_00fd90;
  uVar3 = can_status_flags;
  can_status_flags = uVar3 & 0xfffb | ((uVar4 & 0x1000) >> 0xc) << 2;
  uVar2 = can_status_flags;
  uVar4 = diag_fault_flags;
  uVar3 = can_status_flags;
  can_status_flags = uVar3 & 0xfff7 | ((uVar4 & 0x1000) >> 0xc) << 3;
  return;
}



//////// sens_tps_relative @ 13b560  size 180
// callers: 13b164 13ad82

/* [med/b35] E26E relative throttle, WOT FD6C.6, full-load FD4E.12 */

void sens_tps_relative(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  
  bVar3 = 0;
  uVar4 = DAT_00fd90;
  if (((uVar4 & 0x1000) == 0) || (uVar4 = diag_fault_flags, (uVar4 & 0x1000) == 0)) {
    uVar4 = eng_throttle_flags;
    if ((uVar4 & 0x20) == 0) {
      uVar1 = sens_tps;
      uVar2 = sens_tps_closed_learn;
      bVar3 = lib_sub_u8_floor0(uVar1,uVar2);
    }
  }
  else {
    uVar4 = DAT_00fd90;
    if (((uVar4 & 0x2000) != 0) && (uVar4 = diag_fault_flags, (uVar4 & 0x2000) != 0)) {
      uVar1 = eng_speed_rpm32;
      bVar3 = lib_interp1d_u8_equidistant((short)&sens_tps_subst_curve,0x5ac2,uVar1);
    }
  }
  sens_tps_rel = bVar3;
  if (sens_tps_wot_thr < bVar3) {
    bVar3 = sens_tps_rel;
    if ((ushort)sens_tps_wot_thr + (ushort)sens_tps_rel_hyst <= (ushort)bVar3) {
      uVar4 = eng_throttle_flags;
      eng_throttle_flags = uVar4 | 0x40;
    }
  }
  else {
    uVar4 = eng_throttle_flags;
    eng_throttle_flags = uVar4 & 0xffbf;
  }
  bVar3 = eng_speed_rpm32;
  if (bVar3 < 0x29) {
    uVar4 = 0;
  }
  else {
    bVar3 = eng_speed_rpm32;
    uVar4 = (ushort)bVar3 * 4 - 0xa0;
    if (0xff < uVar4) {
      uVar4 = 0xff;
    }
  }
  uVar4 = lib_interp1d_u8_equidistant((short)&sens_tps_fullload_curve,0x5ac2,uVar4 & 0xff);
  bVar3 = sens_tps_rel;
  if ((uVar4 & 0xff) < (ushort)bVar3) {
    if ((ushort)sens_tps_rel_hyst + (uVar4 & 0xff) <= (ushort)bVar3) {
      uVar4 = fuel_enrich_flags;
      fuel_enrich_flags = uVar4 | 0x1000;
    }
  }
  else {
    uVar4 = fuel_enrich_flags;
    fuel_enrich_flags = uVar4 & 0xefff;
  }
  return;
}



//////// load_baro_state_reset @ 13b614  size 22
// callers: 13ae2a 13ae24

/* [med/b35] reset E274, baro-learn arm FD4E.4, E278=cal 0x2270, fuel_alt_offset=0 */

void load_baro_state_reset(void)

{
  ushort uVar1;
  
  tps_map_diff_cnt = 0;
  uVar1 = fuel_enrich_flags;
  fuel_enrich_flags = uVar1 & 0xffef;
  baro_learn_delay = load_baro_learn_delay;
  fuel_alt_offset = 0;
  uVar1 = fuel_enrich_flags;
  fuel_enrich_flags = uVar1 & 0xff7f;
  return;
}



//////// batt_adapt_out_recalc1 @ 13b62a  size 6
// callers: 12c90c

/* [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c90c) */

void batt_adapt_out_recalc1(void)

{
  batt_adapt_out_calc();
  return;
}



//////// batt_adapt_out_recalc2 @ 13b630  size 6
// callers: 12c7c0

/* [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c7c0) */

void batt_adapt_out_recalc2(void)

{
  batt_adapt_out_calc();
  return;
}



//////// batt_adapt_out_recalc3 @ 13b636  size 6
// callers: 12c9d6

/* [high/b35] trampoline -> batt_adapt_out_calc (reset list 12c9d6) */

void batt_adapt_out_recalc3(void)

{
  batt_adapt_out_calc();
  return;
}



//////// batt_adapt_reset @ 13b63c  size 14
// callers: 1382c8

/* [high/b35] E6C2=0xff then recompute batt_adapt_out (shutdown list 1382c8) */

void batt_adapt_reset(undefined2 param_1)

{
  batt_adapt_state = 0xff;
  batt_adapt_out_calc(param_1);
  return;
}



//////// inj_calc_deadtime @ 13b64a  size 28
// callers: 138780

/* [high/b35] dead time E27E = curve 0x2297(battery) after adc_battery_filter */

void inj_calc_deadtime(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  adc_battery_filter();
  uVar1 = adc_batt_filt;
  uVar2 = lib_interp1d_u8_equidistant((short)&inj_deadtime_batt,0x5ac2,uVar1 >> 8);
  inj_deadtime_batt = uVar2;
  return;
}



//////// dtc_nvm_fault_check @ 13b666  size 50
// callers: 1389e6

/* [med/b35] latch/clear DTC 1 from NVM/EEPROM status FD56.2/.3 and nvm_block_dtc.0 */

void dtc_nvm_fault_check(void)

{
  ushort uVar1;
  
  uVar1 = flags_fd56;
  if ((((uVar1 & 4) != 0) || (uVar1 = flags_fd56, (uVar1 & 8) != 0)) ||
     (uVar1 = nvm_block_dtc, (uVar1 & 1) != 0)) {
    dtc2_set_clear_fault(1,1,0);
    uVar1 = nvm_block_dtc;
    nvm_block_dtc = uVar1 & 0xfffe;
    uVar1 = flags_fd56;
    flags_fd56 = uVar1 & 0xfff7;
    uVar1 = flags_fd56;
    flags_fd56 = uVar1 & 0xfffb;
    return;
  }
  uVar1 = flags_fd56;
  if ((uVar1 & 1) == 0) {
    dtc2_set_clear_fault(0,1,0);
  }
  return;
}



//////// batt_slow_filter @ 13b698  size 52
// callers: 1389c6

/* [med/b35] E56A slow-filtered battery (lerp coeff 0x2289), init mode E01C from cal 0x228A */

void batt_slow_filter(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar3 = flags_fd1e;
  if ((uVar3 & 0x4000) != 0) {
    batt_filt_init_mode = batt_filt_init_mode;
  }
  cVar1 = batt_filt_init_mode;
  if (cVar1 == '\0') {
    uVar2 = batt_volt_slow;
    uVar4 = adc_batt_filt;
    uVar4 = lib_lerp_u16(uVar2,uVar4,(ushort)batt_slow_filt_coeff << 8);
    batt_volt_slow = uVar4;
    return;
  }
  uVar4 = adc_batt_filt;
  batt_volt_slow = uVar4;
  return;
}



//////// batt_adapt_update @ 13b6cc  size 100
// callers: 138a64

/* [med/b35] adapt E6C2 up/down vs E56A threshold 0x228B (rates 0x228C/0x228D) then recalc E27F */

void batt_adapt_update(void)

{
  char cVar1;
  undefined2 uVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  
  uVar2 = batt_volt_slow;
  bVar3 = (byte)((ushort)uVar2 >> 8);
  cVar1 = batt_filt_init_mode;
  if (cVar1 == '\0') {
    if (bVar3 < batt_adapt_thr) {
      uVar4 = lib_mul_u8_q8(batt_adapt_rate_dn,batt_adapt_thr - bVar3);
      uVar5 = batt_adapt_state;
      uVar5 = lib_sub_u8_floor0(uVar5,uVar4);
      batt_adapt_state = uVar5;
    }
    else {
      uVar4 = lib_mul_u8_q8(batt_adapt_rate_up,bVar3 - batt_adapt_thr);
      uVar5 = batt_adapt_state;
      uVar5 = lib_add_u8_sat(uVar5,uVar4);
      batt_adapt_state = uVar5;
    }
  }
  batt_adapt_out_calc();
  return;
}



//////// adc_battery_filter @ 13b730  size 210
// callers: 13b64a

/* [med/b35] battery ch8/key ch13 conversion -> E56C/E568/E566/E564/E280/E27D */

void adc_battery_filter(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined1 extraout_RH4;
  ushort uVar5;
  
  uVar3 = adc_batt_avg;
  adc_convert_desc((short)&adc_batt_conv_desc,uVar3,0xe364);
  uVar3 = adc_conv_result;
  sens_batt_volt = uVar3;
  uVar3 = lib_sub_u16_floor0(uVar3,0x4000);
  uVar4 = lib_mul_u16_q12_sat(uVar3,0x4000);
  batt_volt_norm = (char)((ushort)uVar4 >> 8);
  uVar3 = sens_batt_volt;
  uVar3 = lib_sub_u16_floor0(uVar3,DAT_1120d2);
  lib_mul_u16_q12_sat(uVar3,0x4000);
  fuel_batt_corr = extraout_RH4;
  uVar3 = adc_ch14_avg4;
  adc_convert_desc((short)&adc_key_conv_desc,uVar3,0xe364);
  uVar3 = adc_conv_result;
  sens_key_volt = uVar3;
  uVar5 = sens_key_volt;
  uVar1 = sens_key_volt;
  if (DAT_1120d4 == uVar1 || DAT_1120d4 < uVar5) {
    sVar2 = sens_key_volt;
    uVar5 = sVar2 - DAT_1120d4;
    uVar1 = sens_batt_volt;
    if (uVar5 < uVar1) {
      uVar5 = sens_batt_volt;
    }
  }
  else {
    uVar5 = sens_batt_volt;
  }
  adc_ubatt = uVar5;
  uVar5 = DAT_00fd90;
  if (((uVar5 & 0x4000) != 0) && (uVar5 = diag_fault_flags, (uVar5 & 0x4000) != 0)) {
    adc_batt_filt = (ushort)batt_filt_init << 8;
  }
  uVar5 = DAT_00fd90;
  if ((uVar5 & 0x4000) == 0) {
    uVar5 = flags_fd1e;
    if ((uVar5 & 0x4000) == 0) {
      uVar3 = adc_batt_filt;
      uVar3 = lib_lerp_u16(uVar3,uVar4,(ushort)batt_filt_coeff << 8);
      adc_batt_filt = uVar3;
    }
    else {
      adc_batt_filt = uVar4;
    }
  }
  uVar5 = fuel_enrich_flags;
  fuel_enrich_flags = uVar5 | 0x4000;
  return;
}



//////// batt_adapt_out_calc @ 13b802  size 22
// callers: 13b630 13b636 13b6cc 13b63c 13b62a

/* [high/b35] E27F = curve 0x228E(E6C2) */

void batt_adapt_out_calc(void)

{
  undefined1 uVar1;
  
  uVar1 = batt_adapt_state;
  uVar1 = lib_interp1d_u8_equidistant((short)&batt_adapt_out_curve,0x5ac2,uVar1);
  idle_up_batt = uVar1;
  return;
}



//////// load_lowflag_init @ 13b818  size 54
// callers: 12c90c

/* [med/b35] init low-load flag FD72.11 vs curve 0x22A0 (no hysteresis), drive via 12ffb4 */

void load_lowflag_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  
  uVar1 = sens_map;
  bVar3 = load_baro_inv;
  bVar3 = lib_div_u16_q8(uVar1,0xff - (ushort)bVar3);
  uVar1 = eng_speed_rpm32;
  bVar4 = lib_interp1d_u8_equidistant((short)&load_lowflag_thr_hi_curve,0x5ac3,uVar1);
  if (bVar4 < bVar3) {
    uVar2 = DAT_00fd72;
    DAT_00fd72 = uVar2 & 0xdfff;
  }
  else {
    uVar2 = DAT_00fd72;
    DAT_00fd72 = uVar2 | 0x2000;
  }
  out_stage_fdb0_2();
  return;
}



//////// load_lowflag_update @ 13b84e  size 76
// callers: 1388cc

/* [med/b35] 16ms low-load flag FD72.11 hysteresis curves 0x22A0/0x22B1, drive via 12ffb4 */

void load_lowflag_update(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  
  uVar1 = sens_map;
  bVar3 = load_baro_inv;
  bVar3 = lib_div_u16_q8(uVar1,0xff - (ushort)bVar3);
  uVar1 = eng_speed_rpm32;
  bVar4 = lib_interp1d_u8_equidistant((short)&load_lowflag_thr_hi_curve,0x5ac3,uVar1);
  if (bVar4 < bVar3) {
    uVar2 = DAT_00fd72;
    DAT_00fd72 = uVar2 & 0xdfff;
  }
  else {
    uVar1 = eng_speed_rpm32;
    bVar4 = lib_interp1d_u8_equidistant((short)&load_lowflag_thr_lo_curve,0x5ac3,uVar1);
    if (bVar3 < bVar4) {
      uVar2 = DAT_00fd72;
      DAT_00fd72 = uVar2 | 0x2000;
    }
  }
  out_stage_fdb0_2();
  return;
}



//////// vss_network_init @ 13b89a  size 28
// callers: 12c90c

/* [med/b35] init network-speed/gear path: E282/E289=0xff, FDD6.1->FD7A.1, opt bit6 calls 119214 */

ushort vss_network_init(void)

{
  ushort uVar1;
  ushort uVar2;
  
  vss_nv_ratio = 0xff;
  vss_nv_ratio_held = 0xff;
  uVar1 = DAT_00fdd6;
  uVar2 = status_fd7a;
  status_fd7a = uVar2 & 0xfffd | uVar1 & 2;
  uVar2 = immo_option_byte & 0x40;
  if ((immo_option_byte & 0x40) != 0) {
    uVar2 = hw_cc6_int_disable();
  }
  return uVar2;
}



//////// vss_gear_reset @ 13b8b6  size 68
// callers: 12c9d6

/* [med/b35] reset gear detect: E283=0, E28A=cal 0x22D7, FD50.5/.6, network vars if opt bit6 */

ushort vss_gear_reset(void)

{
  ushort uVar1;
  
  trans_gear_index = 0;
  vss_gear_debounce = vss_gear_debounce_init;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xffbf;
  vss_edge_cnt = 0;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xffdf;
  uVar1 = immo_option_byte & 0x40;
  if ((immo_option_byte & 0x40) != 0) {
    vss_nv_ratio_inst = 0xff;
    vss_nv_ratio_z1 = 0xff;
    vss_nv_ratio_z2 = 0xff;
    uVar1 = 0xff00;
    vss_nv_ratio_filt = 0xff00;
    vss_nv_ratio_filt_z1 = 0xff00;
    vss_nv_ratio_filt_z2 = 0xff00;
  }
  return uVar1;
}



//////// vss_state_reset @ 13b8fa  size 86
// callers: 12c7c0

/* [med/b35] full VSS reset: FD50 bits, E285/E286/E287/E288/E28B, F6F8, network vars */

ushort vss_state_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xfffd;
  vss_plaus_cnt_a = 0;
  vss_timeout_cnt = 0;
  vss_plaus_cnt_b = 0;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xffef;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xfffb;
  vss_sample_cnt = 0;
  vss_edge_cnt = 0;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xffbf;
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xff7f;
  vss_edge_count = 0;
  uVar1 = immo_option_byte & 0x40;
  if ((immo_option_byte & 0x40) != 0) {
    vss_nv_ratio_inst = 0xff;
    vss_nv_ratio_z1 = 0xff;
    vss_nv_ratio_z2 = 0xff;
    uVar1 = 0xff00;
    vss_nv_ratio_filt = 0xff00;
    vss_nv_ratio_filt_z1 = 0xff00;
    vss_nv_ratio_filt_z2 = 0xff00;
  }
  return uVar1;
}



//////// vss_clear_fd50_6 @ 13b950  size 4
// callers: 12c8a2

/* [med/b35] clear FD50.6 (VSS pulse-established flag), reset list 12c8a2 */

void vss_clear_fd50_6(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd50;
  DAT_00fd50 = uVar1 & 0xffbf;
  return;
}



//////// vss_speed_flags_reset @ 13b954  size 8
// callers: 1382c8

/* [med/b35] clear inter-module speed-valid flags FDD6.0, FDD6.1, FD7A.1 */

void vss_speed_flags_reset(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdd6;
  DAT_00fdd6 = uVar1 & 0xfffe;
  uVar1 = DAT_00fdd6;
  DAT_00fdd6 = uVar1 & 0xfffd;
  uVar1 = status_fd7a;
  status_fd7a = uVar1 & 0xfffd;
  return;
}



//////// vss_pulse_monitor @ 13b95c  size 248
// callers: 138780

/* [med/b35] P2.6/CC6 edge monitoring; FD50.0 gear-map flag from E282 (option 0x33A.7) */

byte vss_pulse_monitor(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  
  if ((immo_option_byte & 0x40) == 0) {
    bVar2 = DAT_00f6f9;
    bVar6 = vss_pulse_prev;
    if (bVar2 == bVar6) {
      uVar3 = DAT_00fd50;
      if ((uVar3 & 0x20) == 0) {
        vss_edge_cnt = 0;
      }
      else {
        uVar3 = P2;
        if ((uVar3 & 0x40) == 0) {
          uVar3 = DAT_00fd50;
          DAT_00fd50 = uVar3 & 0xffdf;
          vss_edge_cnt = 0;
        }
        else {
          cVar1 = vss_edge_cnt;
          vss_edge_cnt = cVar1 + '\x01';
          cVar1 = vss_edge_cnt;
          if (cVar1 == '\x02') {
            uVar3 = DAT_00fd50;
            DAT_00fd50 = uVar3 & 0xffdf;
            vss_edge_cnt = 0;
            uVar3 = DAT_00fd50;
            if ((uVar3 & 0x40) == 0) {
              uVar3 = DAT_00fd50;
              DAT_00fd50 = uVar3 | 0x40;
            }
            else {
              uVar3 = DAT_00fd90;
              if ((uVar3 & 0x80) == 0) {
                uVar3 = fuel_enrich_flags;
                fuel_enrich_flags = uVar3 | 0x8000;
                vss_present_timer = vss_present_hold_reload;
                vss_edge_count = 0;
                uVar3 = DAT_00fd50;
                DAT_00fd50 = uVar3 | 0x80;
              }
            }
          }
        }
      }
    }
    else {
      uVar3 = DAT_00fd50;
      DAT_00fd50 = uVar3 & 0xffdf;
      vss_edge_cnt = 0;
      uVar3 = fuel_enrich_flags;
      if ((((uVar3 & 0x8000) == 0) && (uVar3 = DAT_00fd90, (uVar3 & 0x80) == 0)) &&
         (uVar3 = boot_mode_bits, (uVar3 & 0x400) == 0)) {
        vss_speed_raw = 0;
        vss_edge_count = 0;
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xff7f;
        bVar6 = vss_pulse_prev;
        if ((((ushort)bVar2 - (ushort)bVar6 == 1) ||
            ((bVar2 == 0 && (cVar1 = vss_pulse_prev, cVar1 == -1)))) &&
           (uVar3 = P2, (uVar3 & 0x40) != 0)) {
          vss_edge_cnt = 1;
          uVar3 = DAT_00fd50;
          DAT_00fd50 = uVar3 | 0x20;
        }
      }
      else {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x40;
        vss_present_timer = vss_present_hold_reload;
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 | 0x80;
        uVar3 = DAT_00fd90;
        if ((uVar3 & 0x80) == 0) {
          uVar3 = fuel_enrich_flags;
          fuel_enrich_flags = uVar3 | 0x8000;
        }
      }
    }
    vss_pulse_prev = bVar2;
  }
  bVar6 = DAT_10833a & 0x80;
  if ((DAT_10833a & 0x80) == 0) {
    uVar3 = DAT_00fd50;
    DAT_00fd50 = uVar3 & 0xfffe;
  }
  else {
    uVar3 = eng_throttle_flags;
    uVar5 = io_p2_debounced;
    uVar4 = eng_throttle_flags;
    eng_throttle_flags = uVar4 & 0xfffd | ((uVar5 & 0x20) >> 5) << 1;
    if (((uVar3 & 2) == 2) &&
       ((bVar6 = vss_nv_ratio, vss_nv_gear_thr < bVar6 || (uVar3 = DAT_00fd90, (uVar3 & 0x80) != 0))
       )) {
      uVar3 = DAT_00fd50;
      DAT_00fd50 = uVar3 | 1;
      uVar3 = DAT_00fdd6;
      DAT_00fdd6 = uVar3 | 2;
      uVar3 = status_fd7a;
      status_fd7a = uVar3 | 2;
    }
    else {
      uVar3 = eng_throttle_flags;
      if ((uVar3 & 2) == 0) {
        uVar3 = DAT_00fd50;
        DAT_00fd50 = uVar3 & 0xfffe;
      }
      else {
        bVar6 = vss_nv_ratio;
        if (bVar6 <= vss_nv_gear_off_thr) {
          uVar3 = DAT_00fd50;
          DAT_00fd50 = uVar3 & 0xfffe;
        }
      }
    }
  }
  return bVar6;
}



//////// vss_gear_task @ 13ba54  size 20
// callers: 1389b0

/* [high/b35] 100ms VSS task: vss_speed_calc (wired, !opt bit6) then vss_gear_detect */

void vss_gear_task(void)

{
  if ((immo_option_byte & 0x40) == 0) {
    vss_speed_calc();
  }
  vss_gear_detect();
  return;
}



//////// vss_nv_ratio @ 13ba68  size 410
// callers: 12adc0

/* WARNING: Removing unreachable block (ram,0x13bbb8) */
/* [med/b35] E282 = filtered RPM/speed ratio (network speed path, dormant unless opt bit6) */

void vss_nv_ratio(void)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  ushort uVar8;
  short sVar9;
  uint uVar10;
  ushort uVar11;
  int iVar12;
  
  cVar2 = vss_speed;
  if (cVar2 == '\0') {
    uVar11 = fuel_enrich_flags;
    fuel_enrich_flags = uVar11 & 0x7fff;
  }
  else {
    uVar11 = fuel_enrich_flags;
    fuel_enrich_flags = uVar11 | 0x8000;
  }
  uVar11 = DAT_00fd90;
  if (((uVar11 & 0x80) == 0) && (uVar11 = fuel_enrich_flags, (uVar11 & 0x8000) != 0)) {
    uVar11 = crank_rpm;
    uVar1 = vss_can_speed_raw;
    if ((short)((uint)uVar11 * (uint)DAT_10a2ef >> 0x10) == 0 &&
        (ushort)((uint)uVar11 * (uint)DAT_10a2ef) < uVar1) {
      vss_nv_ratio_inst = 0;
    }
    else {
      uVar11 = crank_rpm;
      uVar5 = vss_can_speed_raw;
      uVar11 = lib_div_u32_u16_sat((short)((uint)uVar11 * (uint)DAT_10a2ef),
                                   (short)((uint)uVar11 * (uint)DAT_10a2ef >> 0x10),uVar5);
      if (uVar11 < 0x100) {
        vss_nv_ratio_inst = (char)uVar11;
      }
      else {
        vss_nv_ratio_inst = 0xff;
      }
    }
    uVar5 = vss_nv_ratio_filt_z1;
    vss_nv_ratio_filt_z2 = uVar5;
    uVar5 = vss_nv_ratio_filt;
    vss_nv_ratio_filt_z1 = uVar5;
    bVar4 = vss_nv_ratio_z2;
    vss_nv_filt_acc0 = (short)((uint)vss_nv_filt_c0 * (uint)bVar4);
    DAT_00e576 = (short)((uint)vss_nv_filt_c0 * (uint)bVar4 >> 0x10);
    uVar1 = vss_nv_ratio_filt_z1;
    uVar11 = (ushort)((uint)vss_nv_filt_c1 * (uint)uVar1);
    uVar1 = (ushort)((uint)vss_nv_filt_c1 * (uint)uVar1 >> 0x10);
    vss_nv_filt_acc1 = uVar11;
    DAT_00e57a = uVar1;
    uVar6 = vss_nv_ratio_filt_z2;
    uVar10 = (uint)vss_nv_filt_c2 * (uint)uVar6 >> 1;
    vss_nv_filt_acc2 = (short)uVar10;
    DAT_00e57e = (short)(uVar10 >> 0x10);
    uVar6 = vss_nv_filt_acc2;
    uVar8 = DAT_00e57e;
    if (uVar1 < uVar8 || uVar1 == uVar8 && uVar11 < uVar6) {
      uVar5 = vss_nv_filt_acc2;
      uVar5 = DAT_00e57e;
      uVar5 = vss_nv_filt_acc1;
      uVar5 = DAT_00e57a;
      uVar5 = vss_nv_filt_acc0;
      uVar5 = DAT_00e576;
      iVar12 = lib_div_s32();
    }
    else {
      uVar1 = vss_nv_filt_acc1;
      sVar7 = DAT_00e57a;
      uVar6 = vss_nv_filt_acc2;
      sVar9 = DAT_00e57e;
      uVar11 = (sVar7 - sVar9) - (ushort)(uVar1 < uVar6);
      uVar1 = uVar1 - uVar6 >> 7 | uVar11 * 0x200;
      uVar6 = vss_nv_filt_acc0;
      sVar7 = DAT_00e576;
      uVar11 = (uVar11 >> 7) + sVar7 + (ushort)CARRY2(uVar1,uVar6);
      iVar12 = CONCAT22(uVar11 >> 8,uVar1 + uVar6 >> 8 | uVar11 * 0x100);
    }
    if (iVar12 < 1) {
      vss_nv_ratio_filt = 0;
    }
    else if ((iVar12 < 0) || (iVar12 < 0x10000)) {
      vss_nv_ratio_filt = (short)iVar12;
    }
    else {
      vss_nv_ratio_filt = 0xffff;
    }
    uVar5 = vss_nv_ratio_filt;
    vss_nv_ratio = (char)((ushort)uVar5 >> 8);
    uVar3 = vss_nv_ratio_z1;
    vss_nv_ratio_z2 = uVar3;
    uVar3 = vss_nv_ratio_inst;
    vss_nv_ratio_z1 = uVar3;
  }
  else {
    vss_nv_ratio = 0xff;
  }
  return;
}



//////// vss_plausibility @ 13bc02  size 320
// callers: 1389e6

/* [med/b35] VSS plausibility vs RPM/load, counters E287/E288, DTC 8 */

ushort vss_plausibility(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte extraout_RL4;
  char extraout_RL4_00;
  byte bVar5;
  byte extraout_RL4_01;
  char extraout_RL4_02;
  undefined2 in_r4;
  ushort uVar6;
  undefined1 uVar7;
  undefined1 extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 extraout_RH4_01;
  undefined1 extraout_RH4_02;
  undefined1 extraout_RH4_03;
  bool bVar8;
  
  uVar6 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff40;
  if ((immo_option_byte & 0x40) != 0) {
    return uVar6;
  }
  bVar8 = false;
  uVar7 = (undefined1)(uVar6 >> 8);
  bVar5 = eng_speed_rpm32;
  if (((vss_plaus_rpm32_lo < bVar5) && (bVar5 = eng_speed_rpm32, bVar5 < vss_plaus_rpm32_hi)) &&
     (bVar5 = sens_map, vss_plaus_map_min < bVar5)) {
    uVar6 = load_pred_filt_fast;
    lib_absdiff_u8(bVar5,uVar6 >> 8);
    uVar7 = extraout_RH4;
    if (((vss_plaus_rpm_diff <= extraout_RL4) || (uVar6 = DAT_00fd90, (uVar6 & 0x2000) != 0)) ||
       (uVar6 = DAT_00fd90, (uVar6 & 0x1000) != 0)) goto LAB_13bc6c;
    bVar5 = vss_speed_raw;
    if (bVar5 < vss_plaus_speed_min) {
      vss_plaus_counter_inc(0xe287,vss_plaus_cnt_a_lim);
      uVar7 = extraout_RH4_00;
      if (extraout_RL4_00 != '\0') {
        uVar6 = DAT_00fd50;
        DAT_00fd50 = uVar6 | 8;
      }
    }
    else {
      bVar8 = true;
    }
  }
  else {
LAB_13bc6c:
    vss_plaus_cnt_a = 0;
  }
  uVar6 = DAT_00fd90;
  if ((((uVar6 & 0x1000) == 0) && (uVar6 = eng_throttle_flags, (uVar6 & 0x20) != 0)) &&
     ((uVar6 = DAT_00fd90, (uVar6 & 0x2000) == 0 && (uVar6 = eng_throttle_flags, (uVar6 & 1) == 0)))
     ) {
    uVar7 = sens_map_raw;
    uVar2 = load_baro_inv;
    bVar5 = lib_add_u8_sat(uVar7,uVar2);
    uVar7 = eng_speed_rpm32;
    lib_interp1d_u8_equidistant((short)&vss_plaus_load_curve,0x5ac2,uVar7);
    uVar7 = extraout_RH4_01;
    if (bVar5 < extraout_RL4_01) {
      cVar1 = vss_speed_raw;
      if (cVar1 == '\0') {
        cVar1 = sens_map_raw;
        if ((cVar1 != '\0') &&
           (vss_plaus_counter_inc(0xe288,vss_plaus_cnt_b_lim), uVar7 = extraout_RH4_02,
           extraout_RL4_02 != '\0')) {
          uVar6 = DAT_00fd50;
          DAT_00fd50 = uVar6 | 0x10;
        }
      }
      else {
        bVar8 = true;
      }
      goto LAB_13bcce;
    }
  }
  vss_plaus_cnt_b = 0;
LAB_13bcce:
  if (bVar8) {
    uVar6 = DAT_00fd50;
    if ((uVar6 & 4) != 0) {
      uVar6 = DAT_00fd50;
      DAT_00fd50 = uVar6 & 0xfffb;
      uVar6 = DAT_00fd50;
      DAT_00fd50 = uVar6 & 0xfffd;
      dtc2_set_clear_fault(0,8,0);
      uVar6 = fuel_enrich_flags;
      fuel_enrich_flags = uVar6 | 0x8000;
      uVar7 = vss_speed_raw;
      vss_speed = uVar7;
      uVar6 = DAT_00fd50;
      DAT_00fd50 = uVar6 & 0xfff7;
      uVar6 = DAT_00fd50;
      DAT_00fd50 = uVar6 & 0xffef;
      uVar7 = extraout_RH4_03;
    }
    vss_plaus_cnt_a = 0;
    vss_plaus_cnt_b = 0;
  }
  cVar1 = vss_present_timer;
  if (cVar1 == '\0') {
    vss_speed_raw = 0;
    vss_speed = 0;
    vss_nv_ratio = 0xff;
    uVar6 = fuel_enrich_flags;
    fuel_enrich_flags = uVar6 & 0x7fff;
    vss_edge_count = 0;
    DAT_00f6f9 = 0;
    vss_pulse_prev = 0;
    uVar6 = DAT_00fd50;
    DAT_00fd50 = uVar6 & 0xff7f;
  }
  else {
    uVar6 = DAT_00fd90;
    if ((uVar6 & 0x80) != 0) {
      vss_speed = 0;
      vss_nv_ratio = 0xff;
      uVar6 = fuel_enrich_flags;
      fuel_enrich_flags = uVar6 & 0x7fff;
    }
  }
  bVar5 = vss_speed;
  if (vss_speed_valid_thr < bVar5) {
    uVar6 = DAT_00fdd6;
    DAT_00fdd6 = uVar6 | 1;
  }
  uVar3 = status_fd7a;
  uVar4 = DAT_00fdd6;
  uVar6 = status_fd7a;
  status_fd7a = uVar6 & 0xff7f | (uVar4 & 1) << 7;
  return CONCAT11(uVar7,bVar5);
}



//////// vss_speed_calc @ 13bd42  size 386
// callers: 13ba54

/* [med/b35] vehicle speed E284/E281 and N/V ratio E282 from wired VSS (CC6 period) */

ushort vss_speed_calc(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort extraout_r2;
  ushort extraout_r2_00;
  byte bVar8;
  byte bVar9;
  ushort uVar10;
  bool bVar11;
  uint uVar12;
  
  bVar8 = vss_fault_hold;
  uVar10 = (ushort)bVar8;
  if (bVar8 == 0) {
    hw_cc6_int_enable();
    bVar8 = vss_edge_count;
    uVar10 = (ushort)bVar8;
    if ((8 < bVar8) && (uVar7 = DAT_00fd50, (uVar7 & 0x80) != 0)) {
      uVar10 = crank_cc6_period;
      if (uVar10 < vss_cc6_period_min) {
        bVar8 = vss_timeout_cnt;
        uVar10 = (ushort)bVar8;
        if (bVar8 < vss_timeout_limit) {
          cVar5 = vss_timeout_cnt;
          vss_timeout_cnt = cVar5 + '\x01';
        }
        else {
          hw_cc6_int_disable();
          uVar10 = DAT_00fd90;
          if ((uVar10 & 0x80) == 0) {
            vss_speed_raw = 0;
          }
          dtc2_set_clear_fault(1,8,0);
          uVar10 = (ushort)vss_fault_hold_reload;
          vss_fault_hold = vss_fault_hold_reload;
          uVar7 = DAT_00fd50;
          DAT_00fd50 = uVar7 | 2;
          uVar7 = DAT_00fd50;
          DAT_00fd50 = uVar7 & 0xfffb;
          vss_speed = 0;
          uVar7 = fuel_enrich_flags;
          fuel_enrich_flags = uVar7 & 0x7fff;
          vss_nv_ratio = 0xff;
          uVar7 = DAT_00fd50;
          DAT_00fd50 = uVar7 & 0xff7f;
        }
      }
      else {
        bVar11 = false;
        uVar7 = DAT_00fd90;
        if ((((uVar7 & 0x80) == 0) && (uVar7 = DAT_00fd50, (uVar7 & 2) == 0)) ||
           (uVar7 = DAT_00fd50, (uVar7 & 4) != 0)) {
          vss_sample_cnt = 0;
          bVar11 = true;
        }
        else {
          cVar5 = vss_sample_cnt;
          vss_sample_cnt = cVar5 + '\x01';
          bVar8 = vss_sample_cnt;
          uVar10 = (ushort)bVar8;
          if (bVar8 == 2) {
            vss_sample_cnt = 0;
            uVar7 = DAT_00fd50;
            DAT_00fd50 = uVar7 | 4;
            bVar11 = true;
          }
        }
        if (bVar11) {
          uVar6 = crank_cc6_period;
          uVar12 = lib_mul32();
          uVar10 = (ushort)uVar12;
          vss_speed_raw = (char)(uVar12 / extraout_r2 >> 8);
          uVar7 = DAT_00fd90;
          if ((uVar7 & 0x80) == 0) {
            uVar6 = crank_cc6_period;
            uVar6 = crank_cc6_eng_ref;
            uVar12 = lib_mul32();
            uVar10 = (ushort)uVar12;
            vss_nv_ratio = (char)(uVar12 / extraout_r2_00 >> 8);
          }
        }
        else {
          vss_speed_raw = 0;
        }
      }
      vss_edge_count = 0;
    }
  }
  uVar7 = DAT_00fd90;
  if ((uVar7 & 0x80) == 0) {
    uVar1 = vss_speed;
    bVar8 = lib_interp1d_u8_equidistant((short)&vss_speed_ratelimit_curve,0x5ac2,uVar1);
    uVar1 = vss_speed;
    uVar3 = vss_speed_raw;
    bVar9 = lib_absdiff_u8(uVar1,uVar3);
    if (bVar8 < bVar9) {
      bVar4 = vss_speed_raw;
      bVar9 = vss_speed;
      bVar2 = vss_speed;
      if (bVar4 == bVar2 || bVar4 < bVar9) {
        uVar1 = vss_speed;
        uVar10 = lib_sub_u8_floor0(uVar1,bVar8);
        vss_speed = (char)uVar10;
      }
      else {
        uVar1 = vss_speed;
        uVar10 = lib_add_u8_sat(uVar1,bVar8);
        vss_speed = (char)uVar10;
      }
    }
    else {
      bVar8 = vss_speed_raw;
      uVar10 = (ushort)bVar8;
      vss_speed = bVar8;
    }
  }
  else {
    vss_speed = 0;
  }
  return uVar10;
}



//////// vss_gear_detect @ 13bec4  size 254
// callers: 13ba54

/* [med/b35] gear index E2C9 from N/V ratio via 6-entry table 0x22DE (table empty in this cal) */

ushort vss_gear_detect(void)

{
  byte *pbVar1;
  byte bVar2;
  byte *pbVar3;
  byte bVar4;
  char cVar5;
  undefined1 uVar6;
  byte extraout_RL4;
  byte bVar7;
  ushort uVar8;
  byte bVar9;
  undefined1 uVar10;
  ushort uVar11;
  
  bVar9 = vss_nv_ratio;
  if (vss_gear_band_sel < bVar9) {
    bVar9 = vss_gear_band_hi2;
    uVar10 = vss_gear_band_lo2;
  }
  else {
    bVar9 = vss_gear_band_hi1;
    uVar10 = vss_gear_band_lo1;
  }
  cVar5 = vss_nv_ratio;
  if (cVar5 != -1) {
    uVar6 = vss_nv_ratio_held;
    lib_absdiff_u8(uVar6,cVar5);
    if (extraout_RL4 <= bVar9) {
      bVar9 = trans_gear_index;
      if (bVar9 != 0) {
        return (ushort)bVar9;
      }
      bVar9 = idle_target_rpm32;
      bVar4 = eng_speed_rpm32;
      if ((ushort)bVar4 <= (ushort)bVar9 + (ushort)vss_gear_idle_margin) {
        bVar9 = vss_nv_ratio;
        vss_nv_ratio_held = bVar9;
        vss_gear_debounce = vss_gear_debounce_init;
        return (ushort)bVar9;
      }
      cVar5 = vss_gear_debounce;
      if (cVar5 != '\0') {
        vss_gear_debounce = cVar5 - 1U;
        return (ushort)(byte)(cVar5 - 1U);
      }
      bVar9 = 0;
      uVar11 = 0;
      uVar6 = vss_nv_ratio;
      bVar7 = lib_add_u8_sat(uVar6,uVar10);
      uVar6 = vss_nv_ratio;
      uVar8 = lib_sub_u8_floor0(uVar6,uVar10);
      bVar4 = (byte)uVar8;
      while ((bVar9 < 6 && (uVar8 = uVar11, (char)uVar11 == '\0'))) {
        vss_gear_idx = bVar9;
        uVar8 = (ushort)bVar9;
        pbVar3 = (byte *)((short)&vss_gear_table + uVar8);
        pbVar1 = pbVar3;
        if ((bVar4 == *pbVar1 || bVar4 < *pbVar1) &&
           (bVar2 = *(byte *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x108000), uVar8 = (ushort)bVar2,
           bVar2 <= bVar7)) {
          bVar2 = vss_nv_ratio;
          uVar8 = (ushort)bVar2;
          vss_nv_ratio_held = bVar2;
          uVar11 = 1;
          if (bVar9 == 0) {
            trans_gear_index = 6;
          }
          else {
            trans_gear_index = bVar9;
          }
        }
        else {
          bVar9 = bVar9 + 1;
        }
      }
      if (bVar9 == 6) {
        vss_gear_debounce = vss_gear_debounce_init;
        return (ushort)vss_gear_debounce_init;
      }
      return uVar8;
    }
  }
  bVar9 = vss_nv_ratio;
  vss_nv_ratio_held = bVar9;
  vss_gear_debounce = vss_gear_debounce_init;
  trans_gear_index = 0;
  return (ushort)bVar9;
}



//////// vss_plaus_counter_inc @ 13bfc2  size 56
// callers: 13bc02

/* [med/b35] increment RAM counter at arg (E287/E288), trip DTC 8 at limit; decompiler flash addr is
   DPP artifact */

undefined1 vss_plaus_counter_inc(ushort param_1,undefined2 param_2)

{
  ushort uVar1;
  undefined1 uVar2;
  
  *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) =
       *(char *)((uint3)(param_1 & 0x3fff) + 0x108000) + '\x01';
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0x108000) < (byte)param_2) {
    uVar2 = 0;
  }
  else {
    uVar1 = DAT_00fd90;
    if ((uVar1 & 0x80) == 0) {
      vss_speed_raw = 0;
    }
    dtc2_set_clear_fault(1,8,0,param_2);
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x108000) = 0;
    uVar2 = 1;
  }
  return uVar2;
}



//////// out_altmode_p73 @ 13bffa  size 50
// callers: 13c03e 13c16e

/* [low/b35] drive P7.3 output from FD72.11 (gated FD38.7/FD60.4/.5); opt bit7 uses F8E4.6/FD8E.8 */

ushort out_altmode_p73(void)

{
  ushort uVar1;
  undefined2 in_r4;
  ushort uVar2;
  
  uVar2 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff80;
  if ((immo_option_byte & 0x80) == 0) {
    uVar1 = DAT_00fd38;
    if ((uVar1 & 0x80) == 0) {
      uVar1 = DAT_00fd72;
      if ((uVar1 & 0x800) == 0) {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 | 0x20;
        uVar1 = out_diag_state_a;
        if ((uVar1 & 0x10) == 0) {
          uVar1 = P7;
          P7 = uVar1 | 8;
          return uVar2;
        }
      }
      else {
        uVar1 = out_diag_state_a;
        out_diag_state_a = uVar1 & 0xffdf;
        uVar1 = out_diag_state_a;
        if ((uVar1 & 0x10) == 0) {
          uVar1 = P7;
          P7 = uVar1 & 0xfff7;
          return uVar2;
        }
      }
    }
  }
  else {
    uVar2 = 0x40;
    uVar1 = out_driver_fault;
    out_driver_fault = uVar1 | 0x40;
    uVar1 = DAT_00fd8e;
    DAT_00fd8e = uVar1 | 0x100;
  }
  return uVar2;
}


