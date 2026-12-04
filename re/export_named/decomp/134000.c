
//////// diag_o2_down_filt1 @ 134096  size 46
// callers: 138802

/* [high/b29] fast low-pass of lam_o2_down -> E486 (8ms) */

void diag_o2_down_filt1(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = fuel_cut_flags;
  if (((uVar2 & 0x4000) == 0) || (uVar2 = fuel_cut_flags, (uVar2 & 0x1000) != 0)) {
    bVar1 = lam_o2_down;
    diag_o2_down_filt1 = (ushort)bVar1 << 8;
    return;
  }
  uVar3 = diag_o2_down_filt1;
  bVar1 = lam_o2_down;
  uVar3 = lib_lerp_u16(uVar3,(ushort)bVar1 << 8,(ushort)diag_o2_down_filt1_k << 8);
  diag_o2_down_filt1 = uVar3;
  return;
}



//////// diag_o2_down_filt2 @ 1340c4  size 46
// callers: 138992

/* [high/b29] slow low-pass of lam_o2_down -> E488 (32ms) */

void diag_o2_down_filt2(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = fuel_cut_flags;
  if (((uVar2 & 0x4000) == 0) || (uVar2 = fuel_cut_flags, (uVar2 & 0x1000) != 0)) {
    bVar1 = lam_o2_down;
    diag_o2_down_filt2 = (ushort)bVar1 << 8;
    return;
  }
  uVar3 = diag_o2_down_filt2;
  bVar1 = lam_o2_down;
  uVar3 = lib_lerp_u16(uVar3,(ushort)bVar1 << 8,(ushort)diag_o2_down_filt2_k << 8);
  diag_o2_down_filt2 = uVar3;
  return;
}



//////// diag_lambda_dev_filt @ 1340f2  size 58
// callers: 138802

/* [med/b29] filters lambda deviation (lam_factor-E3DC) -> E48A */

void diag_lambda_dev_filt(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar2 = DAT_00fd2e;
  if ((((uVar2 & 0x8000) == 0) || (uVar2 = DAT_00fd3a, (uVar2 & 0x4000) != 0)) ||
     (uVar2 = DAT_00fd2e, (uVar2 & 0x4000) != 0)) {
    uVar4 = lam_factor_mean;
    diag_lambda_dev_filt = uVar4;
    return;
  }
  uVar4 = lam_factor;
  sVar1 = lam_step_last;
  uVar3 = lib_add_u16_s16_sat(uVar4,-sVar1);
  uVar4 = diag_lambda_dev_filt;
  uVar4 = lib_lerp_u16(uVar4,uVar3,(ushort)diag_lambda_dev_filt_k << 8);
  diag_lambda_dev_filt = uVar4;
  return;
}



//////// diag_map_filt @ 13412c  size 42
// callers: 138802

/* [high/b29] low-pass of sens_map -> E48C */

void diag_map_filt(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = flags_fd1e;
  if ((uVar2 & 0x4000) == 0) {
    uVar3 = diag_map_filt;
    bVar1 = sens_map;
    uVar3 = lib_lerp_u16(uVar3,(ushort)bVar1 << 8,(ushort)diag_map_filt_k << 8);
    diag_map_filt = uVar3;
    return;
  }
  bVar1 = sens_map;
  diag_map_filt = (ushort)bVar1 << 8;
  return;
}



//////// diag_sensor_fault_debounce @ 134156  size 448
// callers: 138780

/* [high/b29] debounces 6 sensor faults into E191-E196, publishes FD3C.8-13 (4ms) */

undefined2 diag_sensor_fault_debounce(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined1 extraout_RH4;
  undefined2 uVar5;
  
  uVar5 = DAT_00fd92;
  uVar5 = DAT_00fd92;
  uVar5 = PSW;
  uVar5 = DAT_00fd92;
  uVar5 = PSW;
  uVar5 = DAT_00fd92;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfffd | ((uVar4 & 4) >> 2) << 1;
  uVar5 = DAT_00fd92;
  uVar5 = DAT_00fd92;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfffb | uVar4 & 4;
  uVar5 = DAT_00fd90;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xffef | ((uVar4 & 4) >> 2) << 4;
  uVar5 = DAT_00fd92;
  uVar5 = DAT_00fd94;
  uVar5 = PSW;
  uVar5 = DAT_00fd94;
  uVar5 = diag_status_word2;
  uVar4 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xffbf | ((uVar4 & 4) >> 2) << 6;
  diag_sample_bits();
  uVar5 = diag_status_word2;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd94;
  uVar5 = PSW;
  uVar5 = DAT_00fd94;
  uVar5 = PSW;
  uVar5 = DAT_00fd94;
  uVar5 = PSW;
  uVar2 = diag_status_word2;
  diag_debounce_counter((uVar2 & 0x10) >> 4,0xe195,diag_sensor_debounce_reload5);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word1;
  uVar4 = PSW;
  uVar2 = diag_status_word1;
  diag_status_word1 = uVar2 & 0xefff | ((uVar4 & 0x40) >> 6) << 0xc;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffe | (uVar4 & 4) >> 2;
  uVar2 = DAT_00fd10;
  diag_debounce_counter(uVar2 & 1,0xe192,diag_sensor_debounce_reload2);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word1;
  uVar4 = PSW;
  uVar2 = diag_status_word1;
  diag_status_word1 = uVar2 & 0xfdff | ((uVar4 & 0x40) >> 6) << 9;
  uVar5 = diag_status_word2;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffe | (uVar4 & 4) >> 2;
  uVar2 = DAT_00fd10;
  diag_debounce_counter(uVar2 & 1,0xe196,diag_sensor_debounce_reload6);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word1;
  uVar4 = PSW;
  uVar2 = diag_status_word1;
  diag_status_word1 = uVar2 & 0xdfff | ((uVar4 & 0x40) >> 6) << 0xd;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd92;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffe | (uVar4 & 4) >> 2;
  uVar2 = DAT_00fd10;
  diag_debounce_counter(uVar2 & 1,0xe193,diag_sensor_debounce_reload3);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word1;
  uVar4 = PSW;
  uVar2 = diag_status_word1;
  diag_status_word1 = uVar2 & 0xfbff | ((uVar4 & 0x40) >> 6) << 10;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd90;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffe | (uVar4 & 4) >> 2;
  uVar2 = DAT_00fd10;
  diag_debounce_counter(uVar2 & 1,0xe191,diag_sensor_debounce_reload1);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word1;
  uVar4 = PSW;
  uVar2 = diag_status_word1;
  diag_status_word1 = uVar2 & 0xfeff | ((uVar4 & 0x40) >> 6) << 8;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = PSW;
  uVar5 = DAT_00fd78;
  uVar5 = DAT_00fd10;
  uVar4 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffe | (uVar4 & 4) >> 2;
  uVar2 = DAT_00fd10;
  diag_debounce_counter(uVar2 & 1,0xe194,diag_sensor_debounce_reload4);
  uVar5 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = diag_status_word1;
  uVar4 = PSW;
  uVar2 = diag_status_word1;
  diag_status_word1 = uVar2 & 0xf7ff | ((uVar4 & 0x40) >> 6) << 0xb;
  diag_dualrate_latch(0xa5);
  uVar2 = diag_status_word2;
  if ((uVar2 & 0x80) == 0) {
    cVar1 = DAT_00e071;
    uVar5 = CONCAT11(extraout_RH4,cVar1);
    if (cVar1 == '\0') {
      uVar3 = diag_status_word1;
      uVar4 = diag_status_word2;
      uVar2 = diag_status_word1;
      diag_status_word1 = uVar2 & 0xbfff | ((uVar4 & 0x80) >> 7) << 0xe;
    }
  }
  else {
    uVar2 = diag_status_word2;
    if ((uVar2 & 0x80) == 0) {
      uVar5 = CONCAT11(extraout_RH4,diag_e071_value_a);
      DAT_00e071 = diag_e071_value_a;
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 | 0x80;
    }
    else {
      uVar5 = CONCAT11(extraout_RH4,diag_e071_value_b);
      DAT_00e071 = diag_e071_value_b;
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 & 0xff7f;
    }
  }
  uVar2 = diag_flags_fd74;
  if ((uVar2 & 8) != 0) {
    uVar2 = diag_status_word1;
    diag_status_word1 = uVar2 & 0xbfff;
  }
  uVar2 = diag_status_word1;
  diag_status_word1 = uVar2 & 0xbfff;
  return uVar5;
}



//////// diag_fast_latch_update @ 134316  size 14
// callers: 13870c

/* [high/b29] 180-deg companion: sample bits + dual-rate latch (0x5A) */

void diag_fast_latch_update(void)

{
  diag_sample_bits();
  diag_dualrate_latch(0x5a);
  return;
}



//////// diag_conditions_ok @ 134324  size 32
// callers: 135bea 13540a 136a32 133cd6

/* [med/b29] returns 1 when generic diagnostic preconditions hold */

undefined1 diag_conditions_ok(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd42;
  if ((((uVar1 & 4) == 0) &&
      (((uVar1 = flags_fd16, (uVar1 & 0x400) == 0 || (uVar1 = diag_flags_fd74, (uVar1 & 8) != 0)) &&
       (uVar1 = flags_fd16, (uVar1 & 0x2000) == 0)))) &&
     ((uVar1 = fuel_start_flags, (uVar1 & 1) == 0 &&
      (uVar1 = diag_status_word1, (uVar1 & 0x4000) == 0)))) {
    return 1;
  }
  return 0;
}



//////// diag_monitor_counters_reset @ 134344  size 62
// callers: 133e14

/* [high/b29] clears FD3E/FD3C monitor bits and counters E191-E198 */

void diag_monitor_counters_reset(void)

{
  ushort uVar1;
  
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfffb;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfffd;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfff7;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xffef;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xffdf;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xffbf;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xfeff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xfdff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xfbff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xf7ff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xefff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0xdfff;
  uVar1 = diag_status_word1;
  diag_status_word1 = uVar1 & 0x7fff;
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfffe;
  diag_sensor_debounce_ctr1 = 0;
  diag_sensor_debounce_ctr2 = 0;
  diag_sensor_debounce_ctr3 = 0;
  diag_sensor_debounce_ctr4 = 0;
  diag_sensor_debounce_ctr5 = 0;
  diag_sensor_debounce_ctr6 = 0;
  diag_latch_ctr_fast = 0;
  diag_latch_ctr_slow = 0;
  return;
}



//////// diag_dualrate_latch @ 134382  size 140
// callers: 134316 134156

/* [med/b29] dual-rate latch for FD3E.0/FD3C.15 via counters E197/E198 */

void diag_dualrate_latch(char param_1)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = PSW;
  uVar2 = DAT_00fd10;
  DAT_00fd10 = uVar2 & 0xfffd | ((uVar3 & 4) >> 2) << 1;
  uVar2 = DAT_00fd10;
  cVar4 = (char)((uVar2 & 2) >> 1);
  if (cVar4 == '\0') {
    if (((param_1 == -0x5b) && (cVar1 = diag_latch_ctr_slow, cVar1 != '\0')) &&
       (diag_latch_ctr_slow = cVar1 + -1, (char)(cVar1 + -1) == '\0')) {
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 & 0xfffe;
    }
  }
  else {
    uVar2 = diag_status_word2;
    diag_status_word2 = uVar2 | 1;
    diag_latch_ctr_slow = diag_latch_reload_slow;
  }
  if ((cVar4 == '\0') && (uVar2 = DAT_00fd94, (uVar2 & 0x4000) == 0)) {
    if ((param_1 == -0x5b) &&
       ((cVar4 = diag_latch_ctr_fast, cVar4 != '\0' &&
        (diag_latch_ctr_fast = cVar4 + -1, (char)(cVar4 + -1) == '\0')))) {
      uVar2 = diag_status_word1;
      diag_status_word1 = uVar2 & 0x7fff;
    }
  }
  else {
    uVar2 = diag_status_word1;
    diag_status_word1 = uVar2 | 0x8000;
    diag_latch_ctr_fast = diag_latch_reload_fast;
  }
  return;
}



//////// diag_sample_bits @ 13440e  size 22
// callers: 134316 134156

/* [high/b29] samples two condition bits into FD3E.3/.5 */

void diag_sample_bits(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd94;
  uVar1 = DAT_00fd94;
  uVar1 = diag_status_word2;
  uVar3 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfff7 | ((uVar3 & 4) >> 2) << 3;
  uVar1 = DAT_00fd92;
  uVar1 = DAT_00fd94;
  uVar1 = PSW;
  uVar1 = DAT_00fd94;
  uVar1 = diag_status_word2;
  uVar3 = PSW;
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xffdf | ((uVar3 & 4) >> 2) << 5;
  return;
}



//////// diag_debounce_counter @ 134424  size 40
// callers: 134156

/* [high/b29] generic set-immediate/clear-after-N debounce counter helper */

undefined2 diag_debounce_counter(char param_1,ushort param_2,undefined1 param_3)

{
  if (param_1 != '\0') {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0x108000) = param_3;
    return 1;
  }
  if (*(char *)((uint3)(param_2 & 0x3fff) + 0x108000) == '\0') {
    return 0;
  }
  *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) =
       *(char *)((uint3)(param_2 & 0x3fff) + 0x108000) + -1;
  if (*(char *)((uint3)(param_2 & 0x3fff) + 0x108000) == '\0') {
    return 0;
  }
  return 1;
}



//////// dtc_build_active_list @ 13444c  size 114
// callers: 1381e0 12cab4

/* [high/b29] init/reset DTC machinery: active list, status arrays, FF, MIL counters */

void dtc_build_active_list(short param_1)

{
  ushort uVar1;
  
  if (((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) {
    uVar1 = 0;
    do {
      (&dtc_confirm_ctr)[uVar1] = 0;
      (&dtc_heal_ctr)[uVar1] = 0;
      (&dtc_active_code)[uVar1] = 0;
      (&dtc_active_list)[uVar1] = 0xff;
      uVar1 = uVar1 + 1;
    } while (uVar1 < 10);
    for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1) {
      *(undefined2 *)((int3)&dtc_status_confirmed + (uint3)(uVar1 << 2)) = 0;
      *(undefined2 *)((int3)&dtc_status_pending + (uint3)(uVar1 << 2)) = 0;
    }
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 & 0xfeff;
    uVar1 = dtc_control_word;
    dtc_control_word = uVar1 & 0xfffb;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xffef;
    Ram00e70c = 0;
    dtc_mil_distance_accum = 0;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xfffe;
    dtc_freeze_frame_reset();
  }
  else if (param_1 == 2) {
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xfffe;
  }
  return;
}



//////// diag_set_warmup_init @ 1344be  size 10
// callers: 12c90c

/* [med/b29] writes cal 0x1977 into warm-up latch E054 */

void diag_set_warmup_init(void)

{
  diag_warmup_latch = diag_warmup_latch_init;
  return;
}



//////// dtc_set_status @ 1344c8  size 60
// callers: 12c7c0

/* [high/b29] clearDiagnosticInformation: clears FD9C status array + E199 counters, recomputes MIL
    */

void dtc_set_status(void)

{
  ushort uVar1;
  
  for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1) {
    *(undefined2 *)((int3)&dtc_status_array_2 + (uint3)(uVar1 << 1)) = 0;
  }
  for (uVar1 = 0; uVar1 < 0x1e; uVar1 = uVar1 + 1) {
    (&dtc_occurrence_ctr)[uVar1] = 0;
  }
  dtc_update_mil();
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 & 0xfdff;
  uVar1 = dtc_control_word;
  dtc_control_word = uVar1 & 0xfffe;
  uVar1 = dtc_control_word;
  dtc_control_word = uVar1 & 0xfffd;
  return;
}



//////// dtc_monitor @ 134504  size 242
// callers: 12c8a2

/* [high/b29] fault/DTC debounce engine over 10-slot active list */

ushort dtc_monitor(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  bool bVar8;
  
  uVar7 = 0;
  do {
    uVar3 = (ushort)(byte)(&dtc_active_list)[uVar7];
    if (uVar3 != 0xff) {
      bVar1 = *(byte *)((uint3)uVar3 + 0x111178);
      uVar6 = *(ushort *)((uint3)(byte)(&dtc_active_list)[uVar7] * 2 + 0x1121e6);
      bVar8 = false;
      bVar2 = *(byte *)((uint3)uVar3 + 0x1111c2) & 0xfe;
      if (bVar2 == 0x80) {
        if ((((&dtc_status_array_2)[bVar1] & uVar6) == 0) &&
           (uVar4 = dtc_control_word, (uVar4 & 2) != 0)) {
          dtc_confirm(uVar3,bVar1,uVar6,uVar7);
        }
        bVar8 = true;
      }
      else if (bVar2 == 0x40) {
        bVar8 = true;
      }
      if (bVar8) {
        dtc_update_status(uVar3,bVar1,uVar6,uVar7);
      }
    }
    bVar1 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar1;
  } while (bVar1 < 10);
  dtc_debounce();
  uVar7 = 0;
  do {
    uVar3 = (ushort)(byte)(&dtc_active_list)[uVar7];
    uVar6 = uVar7;
    if ((uVar3 != 0xff) &&
       (uVar6 = *(byte *)((uint3)uVar3 + 0x1111c2) & 0xff20,
       (*(byte *)((uint3)uVar3 + 0x1111c2) & 0x20) != 0)) {
      bVar1 = *(byte *)((uint3)uVar3 + 0x111178);
      uVar6 = *(ushort *)((uint3)(byte)(&dtc_active_list)[uVar7] * 2 + 0x1121e6);
      if ((((&dtc_status_array_2)[bVar1] & uVar6) == 0) &&
         ((uVar4 = dtc_control_word, (uVar4 & 2) != 0 &&
          (cVar5 = dtc_check_enable_cond(uVar3,0x20), cVar5 != '\0')))) {
        dtc_confirm(uVar3,bVar1,uVar6,uVar7);
      }
      uVar6 = dtc_update_status(uVar3,bVar1,uVar6,uVar7);
    }
    bVar1 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar1;
  } while (bVar1 < 10);
  return uVar6;
}



//////// diag_warmup_latch @ 1345f6  size 56
// callers: 1389e6

/* [med/b29] warm-up/drive-cycle gate, manages E054 latch, sets FD40.0/.1 (128ms) */

char diag_warmup_latch(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  char cVar5;
  
  uVar1 = sens_coolant_at_start;
  bVar4 = lib_add_u8_sat(uVar1,diag_warmup_coolant_delta);
  bVar2 = sens_coolant;
  if ((bVar4 < bVar2) && (bVar2 = sens_coolant, diag_warmup_coolant_min < bVar2)) {
    uVar3 = dtc_control_word;
    dtc_control_word = uVar3 | 1;
  }
  uVar3 = fuel_cut_flags;
  if ((uVar3 & 0x2000) == 0) {
    diag_warmup_latch = diag_warmup_latch_init;
    cVar5 = diag_warmup_latch_init;
  }
  else {
    cVar5 = diag_warmup_latch;
    if (cVar5 == '\0') {
      uVar3 = dtc_control_word;
      dtc_control_word = uVar3 | 2;
      uVar3 = dtc_ff_control_word;
      dtc_ff_control_word = uVar3 | 1;
      return '\0';
    }
  }
  return cVar5;
}



//////// dtc_report_fault @ 13462e  size 498
// callers: 12a1a4 135188 135c52 1333d2 1354f6 136492 12a28e 13573a 1367da

/* [high/b29] central fault report/set entry (present flag, fault id, counter step) */

ushort dtc_report_fault(ushort param_1,ushort param_2,undefined2 param_3)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  bool bVar6;
  bool bVar7;
  char cVar8;
  undefined1 uVar9;
  ushort uVar10;
  ushort unaff_r6;
  ushort uVar11;
  byte local_12;
  byte local_4;
  
  uVar11 = 0;
  uVar1 = *(ushort *)((uint3)(param_2 << 1) + 0x1121e6);
  bVar3 = *(byte *)((uint3)param_2 + 0x111178);
  uVar10 = CONCAT11((char)((param_2 << 1) >> 8),*(undefined1 *)((uint3)param_2 + 0x1111c2)) & 0xfffe
  ;
  cVar8 = (char)uVar10;
  if (cVar8 == '@') {
    dtc_debounce();
    uVar10 = dtc_check_enable_cond(param_2,0x40);
    uVar11 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
    uVar11 = PSW;
    uVar11 = (uVar11 & 0x40) >> 6;
  }
  else if (cVar8 == ' ') {
    if ((param_2 == 0x23) && (uVar10 = out_dash_src_flag, (uVar10 & 0x20) == 0)) {
      if ((ac_option_bits & 0x40) == 0) {
        uVar10 = diag_status_word2;
        diag_status_word2 = uVar10 & 0xfdff;
      }
      else {
        uVar10 = DAT_00fd78;
        if ((uVar10 & 0x200) == 0) {
          uVar10 = diag_status_word2;
          diag_status_word2 = uVar10 & 0xfdff;
        }
        else {
          uVar10 = diag_status_word2;
          diag_status_word2 = uVar10 | 0x200;
        }
      }
    }
    uVar10 = param_1;
    if ((param_1 != 0) && (((&dtc_status_array_2)[bVar3] & uVar1) == 0)) {
      dtc_debounce();
      uVar10 = dtc_check_enable_cond(param_2,0x20);
      uVar11 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar11 & 8) >> 3 ^ 1) << 6;
      uVar11 = PSW;
      uVar11 = (uVar11 & 0x40) >> 6;
    }
  }
  else if (cVar8 == -0x80) {
    if (param_1 != 0) {
      uVar9 = lib_add_u8_sat(*(undefined1 *)((uint3)(param_2 + 0xe199 & 0x3fff) + 0x108000),
                             *(undefined1 *)((uint3)(param_2 * 3) + 0x109907));
      uVar9 = lib_add_u8_sat(uVar9,param_3);
      *(undefined1 *)((uint3)(param_2 + 0xe199 & 0x3fff) + 0x108000) = uVar9;
      if (((param_2 == 0x11) && (uVar10 = ign_coil_a_flags, (uVar10 & 0x100) != 0)) ||
         ((param_2 == 0x12 && (uVar10 = ign_coil_a_flags, (uVar10 & 0x200) != 0)))) {
        (&dtc_occurrence_ctr)[param_2] = 0xff;
      }
    }
    uVar10 = (ushort)bVar3 << 1;
    if (((((&dtc_status_array_2)[bVar3] & uVar1) == 0) &&
        (uVar5 = fuel_cut_flags, (uVar5 & 0x2000) != 0)) &&
       (uVar10 = param_2, (&dtc_occurrence_ctr)[param_2] == -1)) {
      uVar11 = 1;
    }
  }
  if (uVar11 != 0) {
    if (param_1 == 0) {
      uVar10 = (ushort)bVar3 * 2 - 0x264;
      *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x108000) & ~uVar1;
      uVar10 = ~uVar1;
    }
    else {
      uVar10 = (ushort)bVar3 * 2 - 0x264;
      *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x108000) | uVar1;
      uVar10 = param_1;
    }
    bVar7 = false;
    bVar6 = false;
    uVar11 = out_dash_src_flag;
    if ((uVar11 & 0x20) == 0) {
      unaff_r6 = 0;
      do {
        bVar2 = *(byte *)((uint3)(unaff_r6 + 0xe6b0 & 0x3fff) + 0x108000);
        local_4 = (byte)param_2;
        if (bVar2 == local_4) {
          bVar7 = true;
          break;
        }
        bVar2 = *(byte *)((uint3)(unaff_r6 + 0xe6b0 & 0x3fff) + 0x108000);
        if ((bVar2 == 0xff) && (!bVar6)) {
          bVar6 = true;
          local_12 = (byte)unaff_r6;
        }
        bVar4 = (byte)unaff_r6 + 1;
        unaff_r6 = (ushort)bVar4;
      } while (bVar4 < 10);
      uVar10 = (ushort)bVar2;
      if (((bVar6) && (!bVar7)) && (uVar10 = param_1, param_1 != 0)) {
        bVar7 = true;
        unaff_r6 = (ushort)local_12;
        (&dtc_active_list)[unaff_r6] = local_4;
        (&dtc_active_code)[unaff_r6] = *(undefined1 *)((uint3)param_2 + 0x11119d);
        (&dtc_confirm_ctr)[unaff_r6] = 0;
        (&dtc_heal_ctr)[unaff_r6] = 0;
        uVar10 = param_2 & 0xff00;
      }
    }
    if (bVar7) {
      uVar10 = dtc_confirm(param_2,bVar3,uVar1,unaff_r6 & 0xff);
    }
  }
  return uVar10;
}



//////// dtc_update_mil @ 134820  size 62
// callers: 1344c8 134d60 12a844

/* [med/b29] recompute MIL request from latched faults vs mask table 0x10A95C */

ushort dtc_update_mil(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = diag_status_word2;
  diag_status_word2 = uVar2 & 0xfeff;
  uVar2 = dtc_control_word;
  dtc_control_word = uVar2 & 0xfffb;
  uVar2 = 0;
  do {
    uVar1 = 0;
    if (3 < uVar2) {
LAB_13484c:
      if (((ac_option_bits & 0x20) != 0) && (uVar2 = eng_throttle_flags, (uVar2 & 0x200) != 0)) {
        uVar2 = diag_status_word2;
        diag_status_word2 = uVar2 | 0x100;
      }
      return CONCAT11((char)(uVar1 >> 8),ac_option_bits) & 0xff20;
    }
    uVar1 = uVar2 << 1;
    if ((*(ushort *)((int3)&dtc_status_pending + (uint3)(uVar2 << 2)) &
        *(ushort *)((uint3)uVar1 + 0x10a95c)) != 0) {
      uVar2 = diag_status_word2;
      diag_status_word2 = uVar2 | 0x100;
      uVar2 = dtc_control_word;
      dtc_control_word = uVar2 | 4;
      goto LAB_13484c;
    }
    uVar2 = uVar2 + 1;
  } while( true );
}



//////// dtc_count_stored @ 13485e  size 204
// callers: 124564

/* [med/b29] count distinct stored DTCs (KWP readNumberOfDTC) */

byte dtc_count_stored(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  byte bVar5;
  ushort uVar6;
  bool bVar7;
  
  bVar5 = 0;
  dtc_readout_count = 0;
  uVar6 = 0;
  do {
    *(undefined2 *)((int3)&dtc_readout_buf + (uint3)(uVar6 << 1)) = 0;
    bVar1 = (char)uVar6 + 1;
    uVar6 = (ushort)bVar1;
  } while (bVar1 < 10);
  dtc_readout_index = 0;
  while( true ) {
    uVar6 = dtc_readout_index;
    sVar4 = dtc_readout_index;
    if ((sVar4 == 0x25 || 0x25 < uVar6) || (bVar1 = dtc_readout_count, 9 < bVar1)) break;
    uVar6 = dtc_readout_index;
    if (((&dtc_status_confirmed)[(uint3)*(byte *)((uint3)uVar6 + 0x111178) * 2] &
        *(ushort *)((uint3)(uVar6 << 1) + 0x1121e6)) != 0) {
      bVar7 = false;
      uVar6 = 0;
      uVar3 = dtc_readout_index;
      uVar3 = dtc_get_code(uVar3);
      bVar1 = dtc_readout_count;
      (&dtc_readout_buf)[bVar1] = uVar3;
      uVar2 = dtc_readout_count;
      uVar2 = lib_add_u8_sat(uVar2,1);
      dtc_readout_count = uVar2;
      while ((bVar1 = dtc_readout_count, (short)uVar6 < (short)(bVar1 - 1) && (!bVar7))) {
        uVar3 = dtc_readout_index;
        sVar4 = dtc_get_code(uVar3);
        if (*(short *)((int3)&dtc_readout_buf + (uint3)(uVar6 << 1)) == sVar4) {
          bVar7 = true;
        }
        uVar6 = (ushort)(byte)((char)uVar6 + 1);
      }
      if (!bVar7) {
        bVar5 = bVar5 + 1;
      }
    }
    sVar4 = dtc_readout_index;
    dtc_readout_index = sVar4 + 1;
  }
  if (0x7f < bVar5) {
    bVar5 = 0x7f;
  }
  return bVar5;
}



//////// dtc_read_stored_list @ 13492a  size 302
// callers: 124900

/* [med/b29] page stored DTC codes into caller buffer (KWP readDTC) */

bool dtc_read_stored_list(undefined2 param_1,short param_2)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  short sVar5;
  byte bVar6;
  ushort uVar7;
  bool bVar8;
  
  if ((char)param_1 != '\0') {
    dtc_readout_index = 0;
    dtc_readout_count = 0;
    uVar7 = 0;
    do {
      *(undefined2 *)((int3)&dtc_readout_buf + (uint3)(uVar7 << 1)) = 0;
      bVar6 = (char)uVar7 + 1;
      uVar7 = (ushort)bVar6;
    } while (bVar6 < 10);
  }
  uVar7 = 0;
  do {
    *(undefined1 *)((uint3)(param_2 + uVar7 * 2 & 0x3fff) + 0x108000) = 0;
    *(undefined1 *)((uint3)(param_2 + 1 + uVar7 * 2 & 0x3fff) + 0x108000) = 0;
    bVar6 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar6;
  } while (bVar6 < 3);
  bVar6 = 0;
  while( true ) {
    uVar7 = dtc_readout_index;
    sVar5 = dtc_readout_index;
    if (((sVar5 == 0x25 || 0x25 < uVar7) || (3 < bVar6)) || (bVar1 = dtc_readout_count, 9 < bVar1))
    break;
    uVar7 = dtc_readout_index;
    if (((&dtc_status_confirmed)[(uint3)*(byte *)((uint3)uVar7 + 0x111178) * 2] &
        *(ushort *)((uint3)(uVar7 << 1) + 0x1121e6)) != 0) {
      bVar8 = false;
      uVar7 = 0;
      uVar4 = dtc_readout_index;
      uVar4 = dtc_get_code(uVar4,param_1);
      bVar1 = dtc_readout_count;
      (&dtc_readout_buf)[bVar1] = uVar4;
      uVar3 = dtc_readout_count;
      uVar3 = lib_add_u8_sat(uVar3,1);
      dtc_readout_count = uVar3;
      while( true ) {
        bVar1 = dtc_readout_count;
        if (((short)(bVar1 - 1) <= (short)uVar7) || (bVar8)) break;
        uVar4 = dtc_readout_index;
        sVar5 = dtc_get_code(uVar4,param_1);
        if (*(short *)((int3)&dtc_readout_buf + (uint3)(uVar7 << 1)) == sVar5) {
          bVar8 = true;
        }
        uVar7 = (ushort)(byte)((char)uVar7 + 1);
      }
      if ((bVar6 < 3) && (!bVar8)) {
        uVar4 = dtc_readout_index;
        uVar4 = dtc_get_code(uVar4,param_1);
        *(char *)((uint3)(param_2 + (ushort)bVar6 * 2 & 0x3fff) + 0x108000) =
             (char)((ushort)uVar4 >> 8);
        *(char *)((uint3)(param_2 + 1 + (ushort)bVar6 * 2 & 0x3fff) + 0x108000) = (char)uVar4;
      }
      if (!bVar8) {
        bVar6 = bVar6 + 1;
      }
    }
    sVar5 = dtc_readout_index;
    dtc_readout_index = sVar5 + 1;
  }
  if (3 < bVar6) {
    sVar5 = dtc_readout_index;
    dtc_readout_index = sVar5 + -1;
    cVar2 = dtc_readout_count;
    dtc_readout_count = cVar2 + -1;
  }
  else {
    dtc_readout_index = 0;
    dtc_readout_count = 0;
  }
  return 3 < bVar6;
}



//////// dtc_mil_distance_counter @ 134a58  size 126
// callers: 138a64

/* [med/b29] accumulates distance while MIL on -> E714/E70C (1s) */

void dtc_mil_distance_counter(void)

{
  byte bVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  bool bVar5;
  ushort uVar6;
  
  bVar5 = false;
  uVar6 = dtc_ff_control_word;
  if (((uVar6 & 0x10) == 0) && (uVar6 = dtc_control_word, (uVar6 & 4) != 0)) {
    dtc_mil_distance_accum = 0;
    Ram00e70c = 0;
  }
  else {
    for (uVar6 = 0; uVar6 < 4; uVar6 = uVar6 + 1) {
      if ((*(ushort *)((int3)&dtc_status_confirmed + (uint3)(uVar6 << 2)) &
          *(ushort *)((uint3)(uVar6 << 1) + 0x10a95c)) != 0) {
        bVar5 = true;
        break;
      }
    }
    if (!bVar5) {
      dtc_mil_distance_accum = 0;
      Ram00e70c = 0;
    }
  }
  uVar6 = dtc_control_word;
  if ((uVar6 & 4) != 0) {
    bVar1 = vss_speed;
    sVar2 = dtc_mil_distance_accum;
    dtc_mil_distance_accum = sVar2 + (ushort)bVar1;
    uVar6 = dtc_mil_distance_accum;
    if (0xe10 < uVar6) {
      sVar2 = Ram00e70c;
      if (sVar2 != -1) {
        Ram00e70c = sVar2 + 1;
      }
      sVar2 = dtc_mil_distance_accum;
      dtc_mil_distance_accum = sVar2 + -0xe10;
    }
  }
  uVar3 = dtc_ff_control_word;
  uVar6 = dtc_control_word;
  uVar4 = dtc_ff_control_word;
  dtc_ff_control_word = uVar4 & 0xffef | ((uVar6 & 4) >> 2) << 4;
  return;
}



//////// dtc_debounce @ 134ad6  size 174
// callers: 134504 13462e

/* [med/b29] consolidate fault bits into grouped summaries FD3E.10-15 */

void dtc_debounce(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd9e;
  if (((((uVar1 & 0x80) == 0) && (uVar1 = DAT_00fde8, (uVar1 & 0x80) == 0)) &&
      (uVar1 = DAT_00fd9e, (uVar1 & 0x20) == 0)) &&
     (((uVar1 = DAT_00fde8, (uVar1 & 0x20) == 0 && (uVar1 = DAT_00fd9e, (uVar1 & 0x10) == 0)) &&
      ((uVar1 = DAT_00fde8, (uVar1 & 0x10) == 0 &&
       ((uVar1 = DAT_00fd9e, (uVar1 & 0x40) == 0 && (uVar1 = DAT_00fde8, (uVar1 & 0x40) == 0))))))))
  {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 & 0xfbff;
  }
  else {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 | 0x400;
  }
  uVar1 = DAT_00fd9e;
  if (((((uVar1 & 8) == 0) && (uVar1 = DAT_00fde8, (uVar1 & 8) == 0)) &&
      (uVar1 = DAT_00fd9e, (uVar1 & 4) == 0)) && (uVar1 = DAT_00fde8, (uVar1 & 4) == 0)) {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 & 0xf7ff;
  }
  else {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 | 0x800;
  }
  uVar1 = DAT_00fda0;
  if ((((uVar1 & 0x80) == 0) && (uVar1 = DAT_00fdec, (uVar1 & 0x80) == 0)) &&
     ((uVar1 = DAT_00fda0, (uVar1 & 0x40) == 0 && (uVar1 = DAT_00fdec, (uVar1 & 0x40) == 0)))) {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 & 0xefff;
  }
  else {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 | 0x1000;
  }
  uVar1 = dtc_status_array_2;
  if ((((uVar1 & 0x2000) == 0) && (uVar1 = dtc_status_confirmed, (uVar1 & 0x2000) == 0)) &&
     ((uVar1 = dtc_status_array_2, (uVar1 & 0x400) == 0 &&
      (((uVar1 = dtc_status_confirmed, (uVar1 & 0x400) == 0 &&
        (uVar1 = dtc_status_array_2, (uVar1 & 0x800) == 0)) &&
       (uVar1 = dtc_status_confirmed, (uVar1 & 0x800) == 0)))))) {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 & 0xdfff;
  }
  else {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 | 0x2000;
  }
  uVar1 = DAT_00fd9e;
  if ((((uVar1 & 0x8000) == 0) && (uVar1 = DAT_00fde8, (uVar1 & 0x8000) == 0)) &&
     (((uVar1 = DAT_00fda0, (uVar1 & 0x10) == 0 &&
       ((uVar1 = DAT_00fdec, (uVar1 & 0x10) == 0 && (uVar1 = DAT_00fda0, (uVar1 & 8) == 0)))) &&
      (uVar1 = DAT_00fdec, (uVar1 & 8) == 0)))) {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 & 0xbfff;
  }
  else {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 | 0x4000;
  }
  uVar1 = DAT_00fd9e;
  if (((((uVar1 & 0x4000) == 0) && (uVar1 = DAT_00fde8, (uVar1 & 0x4000) == 0)) &&
      (uVar1 = DAT_00fda0, (uVar1 & 4) == 0)) &&
     (((uVar1 = DAT_00fdec, (uVar1 & 4) == 0 && (uVar1 = DAT_00fda0, (uVar1 & 2) == 0)) &&
      (uVar1 = DAT_00fdec, (uVar1 & 2) == 0)))) {
    uVar1 = diag_status_word2;
    diag_status_word2 = uVar1 & 0x7fff;
    return;
  }
  uVar1 = diag_status_word2;
  diag_status_word2 = uVar1 | 0x8000;
  return;
}



//////// dtc_check_enable_cond @ 134b84  size 476
// callers: 134504 13462e

/* [med/b29] map enable-condition ids 0x1E-0x24 to status-bit tests, return PSW.C */

ushort dtc_check_enable_cond(short param_1,ushort param_2)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  if ((char)param_2 == '@') {
    if (param_1 == 0x20) {
      uVar1 = PSW;
      uVar1 = PSW;
      uVar1 = diag_status_word2;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    if (param_1 == 0x1e) {
      uVar1 = PSW;
      uVar1 = PSW;
      uVar1 = diag_status_word2;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    if (param_1 == 0x21) {
      uVar1 = PSW;
      uVar1 = PSW;
      uVar1 = dtc_status_array_2;
      uVar1 = PSW;
      uVar1 = dtc_status_confirmed;
      uVar1 = PSW;
      uVar1 = DAT_00fd9e;
      uVar1 = PSW;
      uVar1 = DAT_00fde8;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    param_2 = 0;
    if (param_1 == 0x1f) {
      uVar1 = PSW;
      uVar1 = PSW;
      uVar1 = dtc_status_array_2;
      uVar1 = PSW;
      uVar1 = dtc_status_confirmed;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
  }
  else if ((char)param_2 == ' ') {
    if (param_1 == 0x24) {
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar1 = DAT_00fda2;
      uVar1 = PSW;
      uVar1 = DAT_00fdf0;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    if (param_1 == 0x22) {
      uVar1 = PSW;
      uVar1 = DAT_00fda0;
      uVar1 = PSW;
      uVar1 = DAT_00fdec;
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
    param_2 = 0;
    if (param_1 == 0x23) {
      uVar1 = PSW;
      uVar2 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar2 & 4) >> 2 ^ 1) << 6;
      uVar2 = PSW;
      return (uVar2 & 0x40) >> 6;
    }
  }
  return param_2 & 0xff00;
}



//////// dtc_confirm @ 134d60  size 412
// callers: 134504 13462e

/* [high/b29] confirm/age one fault slot; set confirmed bit, MIL, freeze frame */

void dtc_confirm(ushort param_1,ushort param_2,ushort param_3,byte param_4)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar2 = out_dash_src_flag;
  if ((uVar2 & 0x20) == 0) {
    uVar6 = (ushort)*(byte *)((uint3)(param_4 + 0xe692 & 0x3fff) + 0x108000);
    uVar2 = (short)&dtc_debounce_cfg + param_1 * 3;
    if (*(char *)((uint3)(uVar2 & 0x3fff) + 0x108000) == '\0') {
      uVar2 = (param_2 & 0xff) * 4 - 0x21a;
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~param_3;
      dtc_update_mil();
      uVar2 = (param_2 & 0xff) * 4 - 0x21c;
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~param_3;
      uVar7 = 0;
      (&dtc_active_code)[param_4] = 0;
      (&dtc_heal_ctr)[param_4] = 0;
      (&dtc_active_list)[param_4] = 0xff;
    }
    else {
      uVar4 = (param_2 & 0xff) << 1;
      if ((*(ushort *)((int3)&dtc_status_array_2 + (uint3)uVar4) & param_3) == 0) {
        uVar2 = (param_2 & 0xff) * 4 - 0x21a;
        if ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & param_3) == 0) {
          uVar7 = 0;
          if (((*(ushort *)((int3)&dtc_status_confirmed + (uint3)((param_2 & 0xff) << 2)) & param_3)
               == 0) && ((&dtc_heal_ctr)[param_4] == '\0')) {
            (&dtc_active_code)[param_4] = 0;
            (&dtc_active_list)[param_4] = 0xff;
          }
        }
        else {
          uVar7 = uVar6 - 1;
          if (uVar6 < 2) {
            uVar7 = 0;
            *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
                 *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~param_3;
            dtc_update_mil();
          }
        }
      }
      else {
        sVar5 = (param_2 & 0xff) * 4;
        uVar3 = sVar5 - 0x21a;
        if ((*(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) & param_3) == 0) {
          uVar7 = uVar6 + 1;
          if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x108000) <= uVar7) {
            *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) =
                 *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x108000) | param_3;
            bVar1 = (*(ushort *)((uint3)uVar4 + 0x10a95c) & param_3) != 0;
            if (bVar1) {
              uVar2 = diag_status_word2;
              diag_status_word2 = uVar2 | 0x100;
              uVar2 = dtc_control_word;
              dtc_control_word = uVar2 | 4;
            }
            uVar7 = (ushort)*(byte *)((uint3)(param_1 * 3) + 0x109906);
            uVar2 = sVar5 - 0x21c;
            *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
                 *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) | param_3;
            dtc_freeze_frame_capture_2
                      (param_1,(*(byte *)((uint3)param_1 + 0x1111c2) & 1) != 0,bVar1);
            dtc_freeze_frame_capture(*(undefined1 *)((uint3)param_1 + 0x11119d));
          }
        }
        else {
          uVar7 = (ushort)*(byte *)((uint3)(param_1 * 3) + 0x109906);
        }
      }
    }
    (&dtc_confirm_ctr)[param_4] = (char)uVar7;
  }
  return;
}



//////// dtc_update_status @ 134efc  size 196
// callers: 134504

/* [med/b29] per-fault heal/aging on pending path; frees slot when healed */

void dtc_update_status(short param_1,ushort param_2,ushort param_3,ushort param_4)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  
  bVar1 = *(byte *)((uint3)((param_4 & 0xff) + 0xe69c & 0x3fff) + 0x108000);
  uVar3 = (param_2 & 0xff) * 4;
  uVar2 = uVar3 - 0x21c;
  bVar5 = bVar1;
  if ((*(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & param_3) != 0) {
    if ((*(ushort *)((int3)&dtc_status_array_2 + (uint3)((param_2 & 0xff) << 1)) & param_3) == 0) {
      uVar4 = dtc_control_word;
      if (((((uVar4 & 1) != 0) &&
           ((*(ushort *)((int3)&dtc_status_pending + (uint3)uVar3) & param_3) == 0)) &&
          (uVar3 = out_dash_src_flag, (uVar3 & 0x20) == 0)) && (bVar5 = bVar1 - 1, bVar1 < 2)) {
        bVar5 = 0;
        *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) =
             *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x108000) & ~param_3;
        dtc_freeze_frame_clear_if_match(param_1);
        if (((param_1 == 0x22) && (uVar2 = DAT_00fdf0, (uVar2 & 0x200) == 0)) ||
           ((param_1 == 0x23 && (uVar2 = DAT_00fdf0, (uVar2 & 0x400) == 0)))) {
          uVar2 = dtc_ff_control_word;
          dtc_ff_control_word = uVar2 & 0xff7f;
          uVar2 = dtc_ff_control_word;
          dtc_ff_control_word = uVar2 & 0xfeff;
          uVar2 = dtc_ff_control_word;
          dtc_ff_control_word = uVar2 & 0xfdff;
          uVar2 = dtc_ff_control_word;
          dtc_ff_control_word = uVar2 & 0xfbff;
          uVar2 = diag_flags_fd74;
          diag_flags_fd74 = uVar2 & 0x7fff;
          uVar2 = diag_flags_fd74;
          diag_flags_fd74 = uVar2 & 0xbfff;
          uVar2 = diag_flags_fd74;
          diag_flags_fd74 = uVar2 & 0xdfff;
          uVar2 = diag_flags_fd74;
          diag_flags_fd74 = uVar2 & 0xefff;
        }
        if ((&dtc_confirm_ctr)[param_4 & 0xff] == '\0') {
          (&dtc_active_code)[param_4 & 0xff] = 0;
          (&dtc_active_list)[param_4 & 0xff] = 0xff;
        }
      }
    }
    else {
      bVar5 = dtc_heal_reload;
    }
  }
  (&dtc_heal_ctr)[param_4 & 0xff] = bVar5;
  return;
}



//////// dtc_freeze_frame_capture_2 @ 134fc0  size 192
// callers: 134d60

/* [med/b29] capture freeze-frame snapshot into E68C block on confirm */

void dtc_freeze_frame_capture_2(undefined2 param_1,char param_2,char param_3)

{
  undefined1 uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  bool bVar5;
  
  bVar5 = false;
  uVar2 = dtc_ff_control_word;
  if ((uVar2 & 8) == 0) {
    if ((param_2 == '\x01') && (uVar2 = dtc_ff_control_word, (uVar2 & 2) == 0)) {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 | 2;
      bVar5 = true;
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 & 0xfffb;
    }
    else if ((((param_2 != '\x01') && (uVar2 = dtc_ff_control_word, (uVar2 & 4) == 0)) &&
             (uVar2 = dtc_ff_control_word, (uVar2 & 2) == 0)) && (param_3 != '\0')) {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 | 4;
      bVar5 = true;
    }
  }
  else if (param_2 == '\x01') {
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 | 2;
    bVar5 = true;
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 & 0xfffb;
  }
  else {
    if ((param_3 == '\0') || (uVar2 = dtc_ff_control_word, (uVar2 & 4) != 0)) {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 & 0xfffb;
    }
    else {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 | 4;
    }
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 & 0xfffd;
    bVar5 = true;
  }
  if (bVar5) {
    uVar2 = dtc_ff_control_word;
    dtc_ff_control_word = uVar2 & 0xfff7;
    dtc_ff_fault_id = param_1;
    obd_calc_pid04_load();
    uVar1 = obd_pid04_load;
    obd_ff_load = uVar1;
    uVar4 = crank_rpm;
    diag_ff_rpm = uVar4;
    uVar4 = lam_factor;
    diag_ff_stft = (char)((ushort)uVar4 >> 8);
    uVar1 = lam_adapt_add_nv;
    dtc_ff_lam_add = uVar1;
    uVar1 = lam_adapt_mul_nv;
    diag_ff_ltft = uVar1;
    uVar1 = vss_speed;
    diag_ff_speed = uVar1;
    uVar1 = sens_coolant_raw_conv;
    diag_ff_temp = uVar1;
    uVar1 = sens_map_raw;
    diag_ff_map = uVar1;
    uVar4 = ff_capture_flags;
    uVar2 = immo_status_word;
    uVar3 = ff_capture_flags;
    ff_capture_flags = uVar3 & 0x7fff | ((uVar2 & 0x80) >> 7) << 0xf;
    uVar4 = dtc_get_code(param_1);
    obd_ff_dtc = uVar4;
  }
  return;
}



//////// dtc_freeze_frame_clear_if_match @ 135080  size 16
// callers: 134efc

/* [high/b29] clear freeze frame if healed fault id == stored E712 */

void dtc_freeze_frame_clear_if_match(short param_1)

{
  short sVar1;
  
  sVar1 = dtc_ff_fault_id;
  if (param_1 == sVar1) {
    dtc_freeze_frame_reset(param_1);
  }
  return;
}



//////// dtc_freeze_frame_reset @ 135090  size 62
// callers: 13444c 135080

/* [high/b29] reset freeze-frame block to defaults (adaptives=0x80) */

void dtc_freeze_frame_reset(void)

{
  ushort uVar1;
  
  dtc_ff_fault_id = 0;
  obd_ff_load = 0;
  diag_ff_rpm = 0;
  diag_ff_stft = 0x80;
  dtc_ff_lam_add = 0x80;
  diag_ff_ltft = 0x80;
  diag_ff_speed = 0;
  diag_ff_temp = 0;
  diag_ff_map = 0;
  uVar1 = ff_capture_flags;
  ff_capture_flags = uVar1 & 0x7fff;
  obd_ff_dtc = 0;
  uVar1 = dtc_ff_control_word;
  dtc_ff_control_word = uVar1 & 0xfffd;
  uVar1 = dtc_ff_control_word;
  dtc_ff_control_word = uVar1 & 0xfffb;
  uVar1 = dtc_ff_control_word;
  dtc_ff_control_word = uVar1 | 8;
  return;
}



//////// dtc_get_code @ 1350ce  size 148
// callers: 134fc0 13485e 13492a

/* [med/b29] map internal fault id -> stored DTC code word (table 0x10A912; O2 special) */

undefined2 dtc_get_code(short param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  if ((param_1 == 0x22) || (param_1 == 0x23)) {
    uVar5 = dtc_ff_control_word;
    uVar2 = dtc_ff_control_word;
    uVar3 = dtc_ff_control_word;
    uVar4 = dtc_ff_control_word;
    bVar1 = (byte)((uVar2 & 0x80) >> 7) | (((byte)((ushort)uVar5 >> 8) & 1) == 1) << 1 |
            (((byte)((ushort)uVar3 >> 8) & 2) == 2) << 2 |
            (((byte)((ushort)uVar4 >> 8) & 4) == 4) << 3;
    if (bVar1 == 1) {
      uVar5 = dtc_code_o2_1;
    }
    else if (bVar1 == 2) {
      uVar5 = dtc_code_o2_2;
    }
    else if (bVar1 == 4) {
      uVar5 = dtc_code_o2_3;
    }
    else if (bVar1 == 8) {
      uVar5 = dtc_code_o2_4;
    }
    else {
      uVar5 = dtc_code_o2_default;
    }
  }
  else {
    uVar5 = *(undefined2 *)((uint3)(ushort)(param_1 << 1) + 0x10a912);
  }
  return uVar5;
}



//////// diag_nop_135162 @ 135162  size 2
// callers: 

/* [high/b30] empty stub (single RET) */

void diag_nop_135162(void)

{
  return;
}



//////// diag_mon_a_reset_alias1 @ 135164  size 6
// callers: 12c9d6

/* [high/b30] tail-call to diag_mon_a_reset (135170), init path 12c9d6 */

void diag_mon_a_reset_alias1(void)

{
  diag_mon_a_reset();
  return;
}



//////// diag_mon_a_reset_alias2 @ 13516a  size 6
// callers: 12c7c0

/* [high/b30] tail-call to diag_mon_a_reset (135170), init path 12c7c0 */

void diag_mon_a_reset_alias2(void)

{
  diag_mon_a_reset();
  return;
}



//////// diag_mon_a_reset @ 135170  size 24
// callers: 135188 13516a 135164

/* [high/b30] clears monitor-A counters/state (e4aa,e4a8,e1bc) and its FD40/FD76/FD78 enable bits */

void diag_mon_a_reset(void)

{
  ushort uVar1;
  
  diag_mon_a_ctr1 = 0;
  diag_mon_a_ctr0 = 0;
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xffef;
  uVar1 = dtc_control_word;
  dtc_control_word = uVar1 & 0xfdff;
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xefff;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xefff;
  uVar1 = dtc_control_word;
  dtc_control_word = uVar1 & 0xffdf;
  diag_mon_a_state = 0;
  return;
}



//////// diag_mon_a_run @ 135188  size 622
// callers: 13895c

/* [med/b30] monitor-A state machine (state e1bc 0/0x10/0x20), gated by steady-state + enable, 32 ms
   task 13895c */

void diag_mon_a_run(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  short sVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  short sVar9;
  byte bVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  
  sVar4 = diag_mon_a_state;
  if (sVar4 == 0) {
    diag_mon_a_state = 0x10;
  }
  else if (sVar4 == 0x10) {
    diag_steady_state_detect();
    diag_mon_a_enable_cond();
    uVar11 = DAT_00fd38;
    if (((uVar11 & 0x8000) != 0) && (uVar11 = DAT_00fd76, (uVar11 & 0x10) != 0)) {
      diag_mon_a_state = 0x20;
      diag_mon_a_timer = diag_mon_a_timer_init;
      diag_mon_a_ctr1 = 0;
      diag_mon_a_ctr0 = 0;
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 | 0x10;
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 | 0x80;
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 | 0x200;
    }
  }
  else if (sVar4 == 0x20) {
    diag_steady_state_detect();
    diag_mon_a_enable_cond();
    uVar11 = DAT_00fd38;
    if ((((uVar11 & 0x8000) == 0) || (uVar11 = DAT_00fd76, (uVar11 & 0x10) == 0)) ||
       (uVar11 = dtc_control_word, (uVar11 & 0x200) == 0)) {
      diag_mon_a_state = 0x10;
      diag_mon_a_timer = 0;
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xffef;
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xff7f;
    }
    else {
      uVar11 = dtc_control_word;
      if (((((uVar11 & 0x200) != 0) && (cVar1 = diag_mon_a_timer, cVar1 == '\0')) &&
          (uVar11 = DAT_00fd38, (uVar11 & 0x8000) != 0)) &&
         (uVar11 = DAT_00fd76, (uVar11 & 0x10) != 0)) {
        diag_mon_a_state = 0x30;
        diag_mon_a_timer = DAT_109983;
        uVar5 = lam_factor_mean;
        diag_mon_a_ctr0 = uVar5;
        uVar11 = dtc_control_word;
        dtc_control_word = uVar11 & 0xffef;
        uVar11 = dtc_control_word;
        dtc_control_word = uVar11 | 8;
        uVar11 = dtc_control_word;
        dtc_control_word = uVar11 | 0x200;
      }
    }
  }
  else if (sVar4 == 0x30) {
    diag_steady_state_detect();
    diag_mon_a_enable_cond();
    uVar11 = DAT_00fd38;
    if ((((uVar11 & 0x8000) == 0) || (uVar11 = DAT_00fd76, (uVar11 & 0x10) == 0)) ||
       (uVar11 = dtc_control_word, (uVar11 & 0x200) == 0)) {
      diag_mon_a_state = 0x10;
      diag_mon_a_timer = 0;
      diag_mon_a_ctr0 = 0;
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xfff7;
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xff7f;
    }
    else {
      uVar11 = dtc_control_word;
      if ((((uVar11 & 0x200) != 0) && (cVar1 = diag_mon_a_timer, cVar1 == '\0')) &&
         ((uVar11 = DAT_00fd38, (uVar11 & 0x8000) != 0 &&
          (uVar11 = DAT_00fd76, (uVar11 & 0x10) != 0)))) {
        diag_mon_a_state = 0x40;
        uVar5 = lam_factor_mean;
        diag_mon_a_ctr1 = uVar5;
        uVar11 = dtc_control_word;
        dtc_control_word = uVar11 & 0xfff7;
        uVar11 = dtc_control_word;
        dtc_control_word = uVar11 & 0xff7f;
      }
    }
  }
  else if (sVar4 == 0x40) {
    diag_steady_state_detect();
    diag_mon_a_enable_cond();
    uVar11 = DAT_00fd76;
    if ((uVar11 & 0x1000) != 0) {
      diag_mon_a_state = 0x50;
    }
  }
  else if (sVar4 != 0x50) {
    diag_mon_a_state = 0;
  }
  sVar4 = diag_mon_a_state;
  if (sVar4 == 0) {
    diag_mon_a_reset();
    goto LAB_1353ca;
  }
  if (sVar4 == 0x10) {
    uVar11 = dtc_control_word;
    dtc_control_word = uVar11 & 0xffdf;
    goto LAB_1353ca;
  }
  if (sVar4 == 0x20) {
    bVar10 = lib_sub_u8_floor0(diag_mon_a_timer_init,DAT_109984);
    bVar2 = diag_mon_a_timer;
    if (bVar10 < bVar2) {
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 | 0x20;
    }
    else {
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xffdf;
    }
    uVar5 = lam_factor_mean;
    uVar6 = lam_factor_switch_mean;
    uVar11 = lib_absdiff_u16(uVar5,uVar6);
    if (DAT_10a96a < uVar11) {
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xfdff;
    }
    goto LAB_1353ca;
  }
  if (sVar4 == 0x30) {
    bVar10 = lib_sub_u8_floor0(DAT_109983,DAT_109984);
    bVar2 = diag_mon_a_timer;
    if (bVar10 < bVar2) {
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 | 0x20;
    }
    else {
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xffdf;
    }
    uVar5 = lam_factor_mean;
    uVar6 = lam_factor_switch_mean;
    uVar11 = lib_absdiff_u16(uVar5,uVar6);
    if (DAT_10a96a < uVar11) {
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xfdff;
    }
    goto LAB_1353ca;
  }
  if (sVar4 != 0x40) {
    if (sVar4 == 0x50) {
      uVar11 = dtc_control_word;
      dtc_control_word = uVar11 & 0xffdf;
    }
    goto LAB_1353ca;
  }
  uVar3 = diag_mon_a_last_aircharge;
  lib_axis_search_u8_x(0x5ae5,uVar3);
  uVar12 = lib_interp1d_u16(0x296c);
  uVar3 = diag_mon_a_last_aircharge;
  lib_axis_search_u8_x(0x5ae5,uVar3);
  uVar13 = lib_interp1d_u16(0x298e);
  uVar11 = diag_mon_a_ctr0;
  uVar7 = diag_mon_a_ctr1;
  uVar8 = diag_mon_a_ctr1;
  if ((uVar11 == uVar8 || uVar11 < uVar7) || (sVar4 = diag_mon_a_ctr1, uVar11 - sVar4 <= uVar12)) {
    uVar11 = diag_mon_a_ctr0;
    uVar7 = diag_mon_a_ctr1;
    if (uVar11 < uVar7) {
      sVar9 = diag_mon_a_ctr1;
      sVar4 = diag_mon_a_ctr0;
      if (uVar13 < (ushort)(sVar9 - sVar4)) goto LAB_1353a6;
    }
    uVar11 = DAT_00fd78;
    DAT_00fd78 = uVar11 & 0xefff;
    dtc_report_fault(0,0x21,0);
  }
  else {
LAB_1353a6:
    uVar11 = DAT_00fd78;
    DAT_00fd78 = uVar11 | 0x1000;
    dtc_report_fault(1,0x21,0);
  }
  uVar11 = DAT_00fd76;
  DAT_00fd76 = uVar11 | 0x1000;
LAB_1353ca:
  if (((diag_obd_feature_word & 8) == 0) || ((diag_obd_feature_word & 0x10) == 0)) {
    ign_altmode_load_mult = 0x80;
  }
  else {
    ign_altmode_load_mult = DAT_109981;
  }
  return;
}



//////// diag_mon_a_timer_dec @ 1353f6  size 20
// callers: 138802

/* [med/b30] on FD30.15 set, floor-decrements monitor-A timer e1b9 */

void diag_mon_a_timer_dec(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) != 0) {
    uVar2 = diag_mon_a_timer;
    uVar2 = lib_sub_u8_floor0(uVar2,1);
    diag_mon_a_timer = uVar2;
  }
  return;
}



//////// diag_mon_a_enable_cond @ 13540a  size 72
// callers: 135188

/* [med/b30] evaluates monitor-A enable conditions -> FD76.4 (immo/coolant/iat/baro/run-ok gated) */

void diag_mon_a_enable_cond(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = dtc_control_word;
  if (((((((uVar3 & 0x40) == 0) || (uVar3 = immo_status_word, (uVar3 & 0x80) == 0)) ||
        (uVar3 = DAT_00fd76, (uVar3 & 0x1000) != 0)) ||
       ((uVar3 = diag_flags_fd74, (uVar3 & 0x10) == 0 ||
        (uVar3 = diag_status_word1, (uVar3 & 0x400) != 0)))) ||
      ((cVar4 = diag_conditions_ok(), cVar4 == '\0' ||
       ((sVar2 = dtc_debounce_3, sVar2 != 0 ||
        (bVar1 = sens_coolant, bVar1 <= diag_mon_a_coolant_min)))))) ||
     ((bVar1 = sens_iat, bVar1 <= diag_mon_a_iat_min ||
      (bVar1 = load_baro_inv, diag_mon_a_baro_inv_max <= bVar1)))) {
    uVar3 = DAT_00fd76;
    DAT_00fd76 = uVar3 & 0xffef;
    return;
  }
  uVar3 = DAT_00fd76;
  DAT_00fd76 = uVar3 | 0x10;
  return;
}



//////// diag_steady_state_detect @ 135452  size 130
// callers: 135188

/* [med/b30] detects stable operating point (MAP/RPM32/air-charge within cal tolerances) ->
   FD40.6/.8, latches e1ba/e1bb */

void diag_steady_state_detect(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = flags_fd1e;
  if ((uVar3 & 0x200) == 0) {
    uVar3 = dtc_control_word;
    dtc_control_word = uVar3 & 0xffbf;
    goto LAB_1354be;
  }
  uVar1 = sens_map;
  uVar3 = lib_absdiff_u16(uVar1,diag_steady_map_ref);
  if (diag_steady_map_tol < uVar3) {
LAB_13547e:
    uVar3 = dtc_control_word;
    if ((uVar3 & 0x100) == 0) {
      uVar3 = dtc_control_word;
      dtc_control_word = uVar3 & 0xfeff;
      uVar3 = dtc_control_word;
      dtc_control_word = uVar3 & 0xffbf;
      goto LAB_1354be;
    }
  }
  else {
    uVar1 = eng_speed_rpm32;
    uVar3 = lib_absdiff_u16(uVar1,diag_steady_rpm_ref);
    if (diag_steady_rpm_tol2 < uVar3) goto LAB_13547e;
  }
  uVar3 = dtc_control_word;
  dtc_control_word = uVar3 | 0x100;
  uVar1 = load_air_charge;
  uVar2 = diag_mon_a_last_aircharge;
  uVar3 = lib_absdiff_u16(uVar1,uVar2);
  if (uVar3 <= diag_steady_aircharge_tol) {
    uVar1 = eng_speed_rpm32;
    uVar2 = diag_mon_a_last_rpm32;
    uVar3 = lib_absdiff_u16(uVar1,uVar2);
    if (uVar3 <= diag_steady_rpm_tol) {
      uVar3 = dtc_control_word;
      dtc_control_word = uVar3 | 0x40;
      goto LAB_1354be;
    }
  }
  uVar3 = dtc_control_word;
  dtc_control_word = uVar3 & 0xffbf;
  uVar3 = dtc_control_word;
  dtc_control_word = uVar3 & 0xfeff;
LAB_1354be:
  uVar3 = dtc_control_word;
  if ((uVar3 & 0x40) == 0) {
    uVar1 = load_air_charge;
    diag_mon_a_last_aircharge = uVar1;
    uVar1 = eng_speed_rpm32;
    diag_mon_a_last_rpm32 = uVar1;
  }
  return;
}



//////// diag_clr_fdd4_b5_on_event @ 1354d4  size 20
// callers: 1381e0 12cab4

/* [med/b30] on engine event code 0/2/3/5 clears readiness bit FDD4.5 */

void diag_clr_fdd4_b5_on_event(short param_1)

{
  ushort uVar1;
  
  if ((((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) || (param_1 == 2)) {
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xffdf;
  }
  return;
}



//////// diag_nop_1354e8 @ 1354e8  size 2
// callers: 

/* [high/b30] empty stub (single RET) */

void diag_nop_1354e8(void)

{
  return;
}



//////// lam_adapt_reset_alias1 @ 1354ea  size 6
// callers: 12c9d6

/* [high/b30] tail-call to lam_adapt_reset (1356c0), init path 12c9d6 */

void lam_adapt_reset_alias1(void)

{
  lam_adapt_reset_2();
  return;
}



//////// lam_adapt_reset_alias2 @ 1354f0  size 6
// callers: 12c7c0

/* [high/b30] tail-call to lam_adapt_reset (1356c0), init path 12c7c0 */

void lam_adapt_reset_alias2(void)

{
  lam_adapt_reset_2();
  return;
}



//////// lam_adapt_run @ 1354f6  size 458
// callers: 138802

/* [med/b30] lambda/mixture adaptation monitor state machine (state e1c0); learns add/mul trims from
   e080/e081 vs cal, reports DTC 0x24 when a cell flag stays 0 */

ushort lam_adapt_run(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined1 extraout_RH4;
  
  sVar4 = lam_adapt_state;
  if (sVar4 == 0) {
    lam_adapt_state = 0x10;
  }
  else if (sVar4 == 0x10) {
    lam_adapt_enable_cond();
    uVar5 = DAT_00fd3a;
    if (((uVar5 & 2) != 0) && (uVar5 = DAT_00fd76, (uVar5 & 1) != 0)) {
      lam_adapt_state = 0x40;
      lam_adapt_cell_ok0 = lam_adapt_cell_init0;
      lam_adapt_cell_ok1 = lam_adapt_cell_init1;
      lam_adapt_cell_ok2 = lam_adapt_cell_init2;
      lam_adapt_cell_ok3 = lam_adapt_cell_init0;
    }
  }
  else if (sVar4 == 0x40) {
    lam_adapt_enable_cond();
    uVar5 = DAT_00fd3a;
    if (((uVar5 & 2) == 0) || (uVar5 = DAT_00fd76, (uVar5 & 1) == 0)) {
      lam_adapt_state = 0x10;
    }
  }
  else {
    lam_adapt_state = 0;
  }
  uVar5 = lam_adapt_state;
  if (uVar5 == 0) {
    uVar5 = lam_adapt_reset_2();
    return uVar5;
  }
  if (uVar5 == 0x10) {
    uVar5 = fuel_cut_flags;
    if (((uVar5 & 0x4000) == 0) || (uVar5 = fuel_cut_flags, (uVar5 & 0x1000) != 0)) {
      bVar2 = lam_adapt_add_nv;
      lam_adapt_add_work = bVar2;
      uVar6 = lam_adapt_mul_nv;
      lam_adapt_mul_work = uVar6;
      return (ushort)bVar2;
    }
    return 0x10;
  }
  if (uVar5 != 0x40) {
    return uVar5;
  }
  bVar2 = lam_adapt_add_fast;
  if ((((bVar2 <= lam_adapt_in_add_lo) || (lam_adapt_in_add_hi <= bVar2)) ||
      (bVar2 = lam_adapt_mul_fast, bVar2 <= lam_adapt_in_mul_lo)) ||
     ((lam_adapt_in_mul_hi <= bVar2 ||
      ((uVar5 = lam_factor_mean, DAT_10a9b0 <= uVar5 && (uVar5 <= DAT_10a9b2)))))) {
    lam_adapt_cell_ok0 = lam_adapt_cell_init0;
  }
  bVar3 = lam_adapt_add_work;
  bVar2 = lam_adapt_add_fast;
  if ((short)(ushort)lam_adapt_add_delta0 <= (short)((ushort)bVar3 - (ushort)bVar2)) {
    bVar2 = lam_adapt_mul_fast;
    bVar3 = lam_adapt_mul_work;
    if (((short)(ushort)lam_adapt_mul_delta0 <= (short)((ushort)bVar2 - (ushort)bVar3)) &&
       (uVar5 = lam_factor_mean, uVar5 < DAT_10a9b4)) goto LAB_13563a;
  }
  bVar2 = lam_adapt_add_fast;
  bVar3 = lam_adapt_add_work;
  uVar5 = (ushort)bVar2 - (ushort)bVar3;
  if ((short)(ushort)lam_adapt_add_delta1 <= (short)uVar5) {
    bVar3 = lam_adapt_mul_work;
    bVar2 = lam_adapt_mul_fast;
    uVar5 = (ushort)bVar3 - (ushort)bVar2;
    if (((short)(ushort)DAT_10998f <= (short)uVar5) && (uVar5 = lam_factor_mean, DAT_10a9b6 < uVar5)
       ) goto LAB_13563a;
  }
  uVar5 = CONCAT11((char)(uVar5 >> 8),lam_adapt_cell_init1);
  lam_adapt_cell_ok1 = lam_adapt_cell_init1;
LAB_13563a:
  cVar1 = lam_adapt_add_fast;
  uVar5 = CONCAT11((char)(uVar5 >> 8),cVar1);
  if ((cVar1 != lam_adapt_add_fast_lo) || (uVar5 = lam_factor_mean, DAT_10a9b8 <= uVar5)) {
    cVar1 = lam_adapt_mul_fast;
    uVar5 = CONCAT11((char)(uVar5 >> 8),cVar1);
    if ((cVar1 != lam_adapt_mul_fast_lo) || (uVar5 = lam_factor_mean, DAT_10a9bc <= uVar5)) {
      cVar1 = lam_adapt_add_fast;
      uVar5 = CONCAT11((char)(uVar5 >> 8),cVar1);
      if ((cVar1 != lam_adapt_add_fast_hi) || (uVar5 = lam_factor_mean, uVar5 <= DAT_10a9ba)) {
        cVar1 = lam_adapt_mul_fast;
        uVar5 = CONCAT11((char)(uVar5 >> 8),cVar1);
        if ((cVar1 != lam_adapt_mul_fast_hi) || (uVar5 = lam_factor_mean, uVar5 <= DAT_10a9be)) {
          uVar5 = CONCAT11((char)(uVar5 >> 8),lam_adapt_cell_init2);
          lam_adapt_cell_ok2 = lam_adapt_cell_init2;
        }
      }
    }
  }
  cVar1 = lam_adapt_cell_ok0;
  uVar6 = (undefined1)(uVar5 >> 8);
  if (((cVar1 == '\0') || (cVar1 = lam_adapt_cell_ok1, cVar1 == '\0')) ||
     (cVar1 = lam_adapt_cell_ok2, cVar1 == '\0')) {
    uVar5 = DAT_00fd78;
    DAT_00fd78 = uVar5 | 0x100;
    uVar5 = dtc_control_word;
    dtc_control_word = uVar5 | 0x400;
    uVar5 = dtc_ff_control_word;
    dtc_ff_control_word = uVar5 | 0x20;
    dtc_report_fault(1,0x24,0);
    uVar6 = extraout_RH4;
  }
  cVar1 = lam_adapt_cell_ok3;
  if (cVar1 == '\0') {
    uVar5 = dtc_control_word;
    dtc_control_word = uVar5 | 0x400;
  }
  return CONCAT11(uVar6,cVar1);
}



//////// lam_adapt_reset_2 @ 1356c0  size 28
// callers: 1354ea 1354f0 1354f6

/* [med/b30] resets lambda-adapt working copies e1be/e1bf from NV, clears state e1c0 and
   FD40.10/FD76.0/FD78.8 */

void lam_adapt_reset_2(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd78;
  DAT_00fd78 = uVar2 & 0xfeff;
  uVar2 = DAT_00fd76;
  DAT_00fd76 = uVar2 & 0xfffe;
  uVar1 = lam_adapt_add_nv;
  lam_adapt_add_work = uVar1;
  uVar1 = lam_adapt_mul_nv;
  lam_adapt_mul_work = uVar1;
  lam_adapt_state = 0;
  uVar2 = dtc_control_word;
  dtc_control_word = uVar2 & 0xfbff;
  return;
}



//////// lam_adapt_enable_cond @ 1356dc  size 50
// callers: 1354f6

/* [med/b30] evaluates lambda-adapt enable conditions -> FD76.0 (immo/fault-word gated, e462==0) */

short lam_adapt_enable_cond(void)

{
  ushort uVar1;
  short in_r4;
  
  uVar1 = DAT_00fd78;
  if (((((((uVar1 & 0x100) == 0) && (uVar1 = immo_status_word, (uVar1 & 0x80) != 0)) &&
        (uVar1 = DAT_00fd42, (uVar1 & 4) == 0)) &&
       ((uVar1 = flags_fd16, (uVar1 & 0x400) == 0 && (uVar1 = flags_fd16, (uVar1 & 0x2000) == 0))))
      && ((uVar1 = fuel_start_flags, (uVar1 & 1) == 0 &&
          ((uVar1 = diag_status_word1, (uVar1 & 0x4000) == 0 &&
           (uVar1 = diag_status_word1, (uVar1 & 0x800) == 0)))))) &&
     ((uVar1 = diag_flags_fd74, (uVar1 & 1) != 0 && (in_r4 = dtc_debounce_5, in_r4 == 0)))) {
    uVar1 = DAT_00fd76;
    DAT_00fd76 = uVar1 | 1;
    return 0;
  }
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xfffe;
  return in_r4;
}



//////// diag_clr_fdd4_b6_on_event @ 13570e  size 32
// callers: 1381e0 12cab4

/* [med/b30] on engine event code 0/2/3/5 clears FDD4.6 and monitor vars e6bc/e6bb/e70a */

void diag_clr_fdd4_b6_on_event(short param_1)

{
  ushort uVar1;
  
  if ((((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) || (param_1 == 2)) {
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xffbf;
    diag_m06_result_hi = 0;
    diag_m06_result_lo = 0;
    DAT_00e70a = 0;
  }
  return;
}



//////// diag_mon_c_reset_alias1 @ 13572e  size 6
// callers: 12c9d6

/* [high/b30] tail-call to diag_mon_c_reset (135948), init path 12c9d6 */

void diag_mon_c_reset_alias1(void)

{
  diag_mon_c_reset();
  return;
}



//////// diag_mon_c_reset_alias2 @ 135734  size 6
// callers: 12c7c0

/* [high/b30] tail-call to diag_mon_c_reset (135948), init path 12c7c0 */

void diag_mon_c_reset_alias2(void)

{
  diag_mon_c_reset();
  return;
}



//////// diag_mon_c_run @ 13573a  size 526
// callers: 138802

/* [med/b30] monitor-C state machine (state e1cc), cruise-window based accumulation + DTC report, 8
   ms task 138802 */

void diag_mon_c_run(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  short sVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  byte bVar9;
  char cVar10;
  undefined1 uVar11;
  byte bVar12;
  
  sVar5 = diag_mon_c_state;
  if (sVar5 == 0) {
    diag_mon_c_state = 0x10;
  }
  else if (sVar5 == 0x10) {
    diag_mon_c_enable_cond();
    uVar7 = DAT_00fd38;
    if (((uVar7 & 0x2000) != 0) && (uVar7 = DAT_00fd76, (uVar7 & 0x80) != 0)) {
      diag_mon_c_state = 0x20;
      diag_mon_c_timer = 0;
      diag_mon_c_ratio = 0;
      diag_mon_c_accum = 0;
      uVar7 = dtc_control_word;
      dtc_control_word = uVar7 & 0xbfff;
      diag_mon_c_sample_count = 0;
      diag_mon_c_ctr0 = 0;
      diag_m06_val_a = 0;
      uVar7 = dtc_control_word;
      dtc_control_word = uVar7 & 0x7fff;
      diag_mon_c_ctr1 = 0;
      uVar7 = dtc_control_word;
      dtc_control_word = uVar7 & 0xdfff;
      uVar7 = DAT_00fd42;
      DAT_00fd42 = uVar7 & 0xfffe;
      uVar7 = diag_flags_fd74;
      if ((uVar7 & 8) == 0) {
        uVar11 = diag_mon_c_opt0_a;
      }
      else {
        uVar11 = diag_mon_c_opt0_b;
      }
      diag_mon_c_opt0 = uVar11;
      uVar7 = diag_flags_fd74;
      if ((uVar7 & 8) == 0) {
        uVar11 = diag_mon_c_opt1_a;
      }
      else {
        uVar11 = diag_mon_c_opt1_b;
      }
      diag_mon_c_opt1 = uVar11;
      uVar11 = diag_mon_c_activation_count;
      uVar11 = lib_add_u8_sat(uVar11,1);
      diag_mon_c_activation_count = uVar11;
    }
  }
  else if (sVar5 == 0x20) {
    diag_mon_c_enable_cond();
    uVar7 = DAT_00fd76;
    if (((uVar7 & 0x80) == 0) || (uVar7 = DAT_00fd38, (uVar7 & 0x2000) == 0)) {
      diag_mon_c_state = 0x10;
    }
    else {
      cVar10 = diag_mon_c_opt1;
      if (cVar10 == '\0') {
        uVar11 = diag_model_load;
        diag_mon_c_latch = uVar11;
        diag_mon_c_state = 0x30;
        uVar7 = dtc_control_word;
        dtc_control_word = uVar7 | 0x1000;
      }
    }
  }
  else if (sVar5 == 0x30) {
    diag_mon_c_enable_cond();
    uVar7 = diag_flags_fd74;
    if ((uVar7 & 8) == 0) {
      bVar12 = DAT_1099c9;
    }
    else {
      bVar12 = DAT_1099ca;
    }
    uVar7 = DAT_00fd76;
    if (((uVar7 & 0x80) != 0) && (uVar7 = DAT_00fd38, (uVar7 & 0x2000) != 0)) {
      uVar11 = diag_model_load;
      uVar4 = diag_mon_c_latch;
      bVar9 = lib_absdiff_u8(uVar11,uVar4);
      if (bVar9 <= bVar12) {
        uVar7 = DAT_00fd42;
        if ((uVar7 & 1) != 0) {
          diag_mon_c_state = 0x40;
          uVar7 = dtc_control_word;
          dtc_control_word = uVar7 & 0xefff;
        }
        goto LAB_13588e;
      }
    }
    diag_mon_c_state = 0x10;
    uVar7 = dtc_control_word;
    dtc_control_word = uVar7 & 0xefff;
  }
  else if (sVar5 == 0x40) {
    diag_mon_c_enable_cond();
    uVar7 = dtc_control_word;
    if ((uVar7 & 0x800) != 0) {
      uVar11 = DAT_00e1c6;
      diag_m06_result_hi = uVar11;
      uVar11 = diag_mon_c_ratio;
      diag_m06_result_lo = uVar11;
      uVar6 = diag_model_load_filt;
      DAT_00e70a = uVar6;
      diag_mon_c_state = 0x50;
    }
  }
  else if (sVar5 != 0x50) {
    diag_mon_c_state = 0;
  }
LAB_13588e:
  sVar5 = diag_mon_c_state;
  if (sVar5 == 0) {
    diag_mon_c_reset();
    return;
  }
  if (sVar5 == 0x30) {
    diag_mon_c_accumulate();
    return;
  }
  if (sVar5 != 0x40) {
    return;
  }
  uVar11 = diag_mon_c_ratio;
  cVar10 = lib_interp1d_u8_equidistant(0x1999,0x5ac2,uVar11);
  diag_m06_val_min = cVar10 + -0x80;
  uVar11 = diag_mon_c_ratio;
  cVar10 = lib_interp1d_u8_equidistant(0x19a2,0x5ac2,uVar11);
  diag_m06_val_max = cVar10 + -0x80;
  uVar7 = diag_model_load_filt;
  uVar8 = diag_model_load_filt;
  uVar11 = lib_add_u8_sat(uVar7 >> 8,uVar8 >> 8);
  DAT_00e2be = uVar11;
  uVar11 = lib_interp1d_u8_equidistant(0x19ab,0x5ac3,uVar11);
  DAT_00e1c6 = uVar11;
  cVar10 = diag_m06_val_a;
  cVar1 = diag_m06_val_min;
  cVar2 = diag_m06_val_min;
  if (cVar10 == cVar2 || (char)(cVar10 - cVar2) < '\0' != SBORROW1(cVar10,cVar1)) {
    cVar1 = diag_m06_val_max;
    cVar2 = diag_m06_val_max;
    if ((char)(cVar10 - cVar2) < '\0' == SBORROW1(cVar10,cVar1)) {
      bVar12 = diag_mon_c_ratio;
      bVar9 = DAT_00e1c6;
      bVar3 = DAT_00e1c6;
      if (bVar12 == bVar3 || bVar12 < bVar9) {
        uVar7 = DAT_00fd78;
        DAT_00fd78 = uVar7 & 0x7fff;
        dtc_report_fault(0,0x1e,0);
        goto LAB_135938;
      }
    }
  }
  uVar7 = DAT_00fd78;
  DAT_00fd78 = uVar7 | 0x8000;
  dtc_report_fault(1,0x1e,0);
LAB_135938:
  uVar7 = dtc_control_word;
  dtc_control_word = uVar7 | 0x800;
  uVar7 = dtc_ff_control_word;
  dtc_ff_control_word = uVar7 | 0x40;
  return;
}



//////// diag_mon_c_reset @ 135948  size 52
// callers: 13573a 13572e 135734

/* [high/b30] clears monitor-C counters/state (e4ac,e4ae,e1c2..e1ca,e1cc) and its
   FD40/FD42/FD76/FD78 bits */

void diag_mon_c_reset(void)

{
  ushort uVar1;
  
  uVar1 = dtc_control_word;
  dtc_control_word = uVar1 & 0xbfff;
  uVar1 = dtc_control_word;
  dtc_control_word = uVar1 & 0x7fff;
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xff7f;
  uVar1 = dtc_control_word;
  dtc_control_word = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xfffe;
  diag_mon_c_accum = 0;
  diag_mon_c_sample_count = 0;
  diag_mon_c_ctr0 = 0;
  diag_m06_val_a = 0;
  diag_m06_val_min = 0;
  diag_m06_val_max = 0;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0x7fff;
  diag_mon_c_state = 0;
  uVar1 = dtc_control_word;
  dtc_control_word = uVar1 & 0xefff;
  diag_mon_c_activation_count = 0;
  diag_mon_c_latch = 0;
  return;
}



//////// diag_mon_c_enable_cond @ 13597c  size 372
// callers: 13573a

/* [med/b30] checks cruise window (vss/map/rpm32/coolant within cal band, with hysteresis) -> FD76.7
    */

void diag_mon_c_enable_cond(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte local_c;
  byte local_b;
  byte local_a;
  byte local_9;
  
  bVar8 = DAT_1099bf;
  bVar9 = DAT_1099be;
  uVar4 = diag_flags_fd74;
  if ((uVar4 & 8) == 0) {
    uVar3 = crank_rpm_x8;
    lib_axis_search_u16_x(0x29c0,uVar3);
    bVar5 = lib_interp1d_u8(0x19d0);
    local_c = DAT_1099bc;
    local_b = DAT_1099bd;
    local_a = DAT_1099c0;
    local_9 = DAT_1099cb;
    bVar10 = DAT_1099c2;
  }
  else {
    local_c = DAT_1099c3;
    local_b = DAT_1099c4;
    local_a = DAT_1099c1;
    local_9 = DAT_1099cc;
    bVar9 = DAT_1099c7;
    bVar8 = DAT_1099c8;
    bVar10 = DAT_1099c6;
    bVar5 = DAT_1099c5;
  }
  diag_mon_c_precond();
  uVar4 = DAT_00fd76;
  if ((uVar4 & 0x80) == 0) {
    uVar4 = DAT_00fd42;
    if ((uVar4 & 2) != 0) {
      bVar2 = vss_speed;
      bVar7 = vss_speed;
      if (((local_c == bVar7 || local_c < bVar2) && (bVar2 = vss_speed, bVar2 <= local_b)) &&
         (bVar2 = sens_map, bVar5 < bVar2)) {
        bVar5 = sens_map;
        bVar2 = sens_map;
        if ((bVar10 != bVar2 && bVar5 <= bVar10) && (bVar10 = eng_speed_rpm32, bVar9 < bVar10)) {
          bVar9 = eng_speed_rpm32;
          bVar10 = eng_speed_rpm32;
          if ((bVar8 != bVar10 && bVar9 <= bVar8) && (bVar9 = sens_coolant, local_a < bVar9)) {
            uVar1 = diag_model_load;
            uVar4 = diag_model_load_filt;
            bVar9 = lib_absdiff_u8(uVar1,uVar4 >> 8);
            if (bVar9 < local_9) {
              uVar4 = DAT_00fd76;
              DAT_00fd76 = uVar4 | 0x80;
            }
          }
        }
      }
    }
  }
  else {
    uVar4 = DAT_00fd42;
    if ((uVar4 & 2) != 0) {
      bVar6 = lib_sub_u8_floor0(local_c,DAT_1099ce);
      bVar2 = vss_speed;
      bVar7 = vss_speed;
      if (bVar6 == bVar7 || bVar6 < bVar2) {
        bVar7 = lib_add_u8_sat(local_b,DAT_1099ce);
        bVar2 = vss_speed;
        if (bVar2 <= bVar7) {
          bVar7 = lib_sub_u8_floor0(bVar5,DAT_1099cd);
          bVar5 = sens_map;
          bVar2 = sens_map;
          if ((bVar7 == bVar2 || bVar7 < bVar5) && (bVar5 = sens_map, bVar5 <= bVar10)) {
            bVar5 = lib_sub_u8_floor0(bVar9,DAT_1099cf);
            bVar9 = eng_speed_rpm32;
            bVar10 = eng_speed_rpm32;
            if (bVar5 == bVar10 || bVar5 < bVar9) {
              bVar8 = lib_add_u8_sat(bVar8,DAT_1099cf);
              bVar9 = eng_speed_rpm32;
              if (bVar9 <= bVar8) {
                bVar9 = sens_coolant;
                bVar8 = sens_coolant;
                if (local_a == bVar8 || local_a < bVar9) {
                  uVar1 = diag_model_load;
                  uVar4 = diag_model_load_filt;
                  bVar9 = lib_absdiff_u8(uVar1,uVar4 >> 8);
                  if (bVar9 <= local_9) {
                    return;
                  }
                }
              }
            }
          }
        }
      }
    }
    uVar4 = DAT_00fd76;
    DAT_00fd76 = uVar4 & 0xff7f;
  }
  return;
}



//////// diag_mon_c_accumulate @ 135af0  size 250
// callers: 13573a

/* [low/b30] accumulates sample/time counters e4ac/e4ae/e4b0, derives ratio e1c5, trips FD40.13/.14
    */

ushort diag_mon_c_accumulate(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  byte bVar8;
  
  uVar7 = dtc_control_word;
  if ((uVar7 & 0x4000) == 0) {
    sVar3 = diag_mon_c_timer;
    if (sVar3 != -1) {
      diag_mon_c_timer = sVar3 + 1;
    }
    uVar7 = DAT_00fd32;
    if ((uVar7 & 2) != 0) {
      uVar7 = diag_flags_fd74;
      if ((uVar7 & 8) == 0) {
        bVar8 = diag_mon_c_count_limit_a;
      }
      else {
        bVar8 = diag_mon_c_count_limit_b;
      }
      bVar2 = diag_mon_c_ctr1;
      if (bVar8 < bVar2) {
        uVar7 = dtc_control_word;
        dtc_control_word = uVar7 | 0x2000;
        uVar7 = DAT_00fd32;
        if ((uVar7 & 4) == 0) {
          uVar6 = diag_mon_c_accum;
          uVar4 = diag_mon_c_timer;
          uVar6 = lib_add_u16_sat(uVar6,uVar4);
          diag_mon_c_accum = uVar6;
          sVar3 = diag_mon_c_sample_count;
          if (sVar3 != -1) {
            diag_mon_c_sample_count = sVar3 + 1;
          }
          uVar6 = diag_mon_c_accum;
          uVar4 = diag_mon_c_sample_count;
          uVar7 = lib_div_u32_u16_sat(uVar6,0,uVar4);
          uVar7 = uVar7 >> 1;
          if (0xff < uVar7) {
            uVar7 = 0xff;
          }
          diag_mon_c_ratio = (char)uVar7;
        }
        else {
          cVar1 = diag_mon_c_ctr0;
          if (cVar1 != -1) {
            diag_mon_c_ctr0 = cVar1 + '\x01';
          }
        }
      }
      else {
        uVar7 = dtc_control_word;
        dtc_control_word = uVar7 & 0xdfff;
        cVar1 = diag_mon_c_ctr1;
        if (cVar1 != -1) {
          diag_mon_c_ctr1 = cVar1 + '\x01';
        }
      }
      diag_mon_c_timer = 0;
    }
  }
  uVar7 = diag_flags_fd74;
  if ((uVar7 & 8) == 0) {
    bVar8 = diag_mon_c_accum_limit_a;
  }
  else {
    bVar8 = diag_mon_c_accum_limit_b;
  }
  uVar7 = diag_mon_c_accum;
  if ((ushort)bVar8 * 0x100 < uVar7) {
    uVar7 = dtc_control_word;
    dtc_control_word = uVar7 | 0x4000;
  }
  cVar1 = diag_mon_c_opt0;
  uVar7 = CONCAT11(bVar8,cVar1);
  if (cVar1 == '\0') {
    sVar3 = lam_rear_offset;
    if (sVar3 < 1) {
      sVar3 = lam_rear_offset;
      bVar8 = -(char)((ushort)-sVar3 >> 8);
      uVar7 = (ushort)bVar8;
      diag_m06_val_a = bVar8;
    }
    else {
      uVar7 = sVar3 >> 8;
      diag_m06_val_a = (char)((ushort)sVar3 >> 8);
    }
    uVar5 = dtc_control_word;
    dtc_control_word = uVar5 | 0x8000;
  }
  uVar5 = dtc_control_word;
  if (((uVar5 & 0x8000) != 0) && (uVar5 = dtc_control_word, (uVar5 & 0x4000) != 0)) {
    uVar5 = DAT_00fd42;
    DAT_00fd42 = uVar5 | 1;
  }
  return uVar7;
}



//////// diag_mon_c_precond @ 135bea  size 48
// callers: 13597c

/* [med/b30] secondary precondition (FD3c/immo/e45a/activation-count) -> FD42.1 */

void diag_mon_c_precond(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = diag_status_word1;
  if (((((uVar3 & 0x2000) == 0) && (cVar4 = diag_conditions_ok(), cVar4 != '\0')) &&
      (uVar3 = immo_status_word, (uVar3 & 0x20) != 0)) &&
     (((sVar2 = dtc_debounce_0, sVar2 == 0 && (uVar3 = diag_flags_fd74, (uVar3 & 0x80) != 0)) &&
      ((uVar3 = dtc_control_word, (uVar3 & 0x800) == 0 &&
       (bVar1 = diag_mon_c_activation_count, bVar1 <= diag_mon_c_activation_max)))))) {
    uVar3 = DAT_00fd42;
    DAT_00fd42 = uVar3 | 2;
    return;
  }
  uVar3 = DAT_00fd42;
  DAT_00fd42 = uVar3 & 0xfffd;
  return;
}



//////// diag_clr_fdd4_mon_d_on_event @ 135c1a  size 36
// callers: 1381e0 12cab4

/* [med/b30] on engine event code clears monitor-D readiness bits FDD4.7..11 (and e6bd) */

void diag_clr_fdd4_mon_d_on_event(short param_1)

{
  ushort uVar1;
  
  if (((param_1 == 0) || (param_1 == 3)) || (param_1 == 5)) {
    DAT_00e6bd = 0;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xff7f;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xfeff;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xfdff;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xfbff;
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xf7ff;
    return;
  }
  if (param_1 == 2) {
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 & 0xf7ff;
  }
  return;
}



//////// diag_mon_d_reset_alias1 @ 135c3e  size 10
// callers: 12c9d6

/* [high/b30] resets monitor-D: calls 1365a4 then 136492, init path 12c9d6 */

void diag_mon_d_reset_alias1(void)

{
  diag_mon_d_reset_history();
  diag_mon_d_reset();
  return;
}



//////// diag_mon_d_reset_alias2 @ 135c48  size 10
// callers: 12c7c0

/* [high/b30] resets monitor-D: calls 1365a4 then 136492, init path 12c7c0 */

void diag_mon_d_reset_alias2(void)

{
  diag_mon_d_reset_history();
  diag_mon_d_reset();
  return;
}



//////// diag_mon_d_run @ 135c52  size 1902
// callers: 13870c

/* [med/b30] misfire-type monitor state machine (state e1d0); derives rpm-derived index e1ce/e1cf,
   runs per-cylinder counters, reports via 13462e */

ushort diag_mon_d_run(void)

{
  short sVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  byte bVar8;
  ushort uVar9;
  short sVar10;
  short sVar11;
  ushort uVar12;
  short sVar13;
  ushort uVar14;
  undefined2 uVar15;
  ushort uVar16;
  char cVar17;
  ushort uVar18;
  
  uVar15 = crank_rpm_hist1;
  uVar9 = lib_sub_u16_floor0(uVar15,600);
  sVar10 = uVar9 * 0x10;
  uVar9 = uVar9 >> 0xc;
  if (!(uVar9 == (sVar10 != -1) && sVar10 == -1 || uVar9 == 0 && sVar10 != -1)) {
    sVar10 = -1;
  }
  diag_mon_d_idx_hi = (char)((ushort)sVar10 >> 8);
  uVar15 = crank_rpm_hist1;
  uVar7 = lib_div_u16_q8(uVar15,0x2000,uVar9,sVar10);
  diag_mon_d_idx_q8 = uVar7;
  diag_mon_d_compute();
  sVar11 = diag_mon_d_state;
  if (sVar11 == 0) {
    diag_mon_d_state = 0x10;
  }
  else if (sVar11 == 0x10) {
    diag_mon_d_enable_cond();
    uVar16 = DAT_00fd3a;
    if (((uVar16 & 1) != 0) && (uVar16 = DAT_00fd76, (uVar16 & 2) != 0)) {
      diag_mon_d_enable_flag = DAT_1099db;
      uVar16 = flags_fd16;
      uVar14 = DAT_00fd42;
      DAT_00fd42 = uVar14 & 0xffbf | ((uVar16 & 0x2000) >> 0xd) << 6;
      diag_mon_d_state = 0x20;
    }
  }
  else if (sVar11 == 0x20) {
    diag_mon_d_enable_cond();
    uVar16 = DAT_00fd3a;
    if (((uVar16 & 1) == 0) || (uVar16 = DAT_00fd76, (uVar16 & 2) == 0)) {
      diag_mon_d_state = 0x10;
    }
    else {
      cVar17 = diag_mon_d_enable_flag;
      if (cVar17 == '\0') {
        diag_mon_d_state = 0x40;
      }
    }
  }
  else if (sVar11 == 0x40) {
    diag_mon_d_enable_cond();
    uVar16 = DAT_00fd3a;
    if (((uVar16 & 1) == 0) || (uVar16 = DAT_00fd76, (uVar16 & 2) == 0)) {
      diag_mon_d_state = 0x10;
      bVar8 = diag_mon_d_decrement;
      if (bVar8 != 0) {
        uVar16 = diag_mon_d_ctr_ba;
        uVar14 = diag_mon_d_ctr_ba;
        if (bVar8 == uVar14 || bVar8 < uVar16) {
          sVar11 = diag_mon_d_ctr_ba;
          bVar8 = diag_mon_d_decrement;
          sVar11 = sVar11 - (ushort)bVar8;
        }
        else {
          sVar11 = 0;
        }
        diag_mon_d_ctr_ba = sVar11;
        uVar16 = diag_mon_d_ctr_b8;
        if (uVar16 < 0x10) {
          sVar11 = 0;
        }
        else {
          sVar11 = diag_mon_d_ctr_b8;
          sVar11 = sVar11 + -0x10;
        }
        diag_mon_d_ctr_b8 = sVar11;
        diag_mon_d_decrement = 0;
        DAT_00e4d4 = 0;
        uVar16 = inj_seq_flags;
        inj_seq_flags = uVar16 & 0xffbf;
        uVar16 = inj_seq_flags;
        inj_seq_flags = uVar16 & 0xffdf;
      }
    }
  }
  else {
    diag_mon_d_state = 0;
  }
  uVar16 = diag_mon_d_state;
  if (uVar16 == 0) {
    uVar9 = diag_mon_d_reset();
    return uVar9;
  }
  if (uVar16 == 0x10) {
    uVar9 = diag_flags_fd74;
    if ((uVar9 & 2) == 0) {
      uVar9 = DAT_00fd42;
      DAT_00fd42 = uVar9 & 0xfffb;
    }
    else {
      uVar9 = DAT_00fd42;
      DAT_00fd42 = uVar9 | 4;
    }
    uVar9 = obd_iso_tx_enable & 4;
    if ((obd_iso_tx_enable & 4) == 0) {
      uVar9 = obd_iso_tx_enable & 8;
      if ((obd_iso_tx_enable & 8) != 0) {
        sVar10 = DAT_00e4b2;
        if (sVar10 != -1) {
          DAT_00e4b2 = sVar10 + 1;
        }
        sVar10 = diag_mon_d_ctr_b8;
        if (sVar10 == -1) {
          uVar9 = 0xffff;
        }
        else {
          uVar9 = sVar10 + 1;
          diag_mon_d_ctr_b8 = uVar9;
        }
      }
    }
    else {
      DAT_00e4b2 = 0;
      DAT_00e4b6 = 0;
      diag_mon_d_ctr_b8 = 0;
      diag_mon_d_ctr_ba = 0;
    }
    uVar16 = flags_fd16;
    if (((uVar16 & 0x2000) != 0) && (uVar16 = DAT_00fd42, (uVar16 & 0x40) == 0)) {
      uVar7 = diag_misfire_count_cyl1;
      bVar8 = diag_misfire_count_cyl4;
      uVar9 = (ushort)bVar8;
      diag_misfire_count_cyl1 = bVar8;
      diag_misfire_count_cyl4 = uVar7;
      uVar3 = diag_misfire_count_cyl3;
      uVar7 = diag_misfire_count_cyl2;
      diag_misfire_count_cyl3 = uVar7;
      diag_misfire_count_cyl2 = uVar3;
    }
    DAT_00e1d4 = 0;
    DAT_00e1d5 = 0;
    uVar16 = DAT_00fd42;
    DAT_00fd42 = uVar16 & 0xff7f;
    uVar16 = DAT_00fd42;
    DAT_00fd42 = uVar16 & 0xfeff;
    uVar16 = DAT_00fd42;
    DAT_00fd42 = uVar16 & 0xfff7;
    uVar15 = DAT_00fd42;
    uVar16 = flags_fd16;
    uVar14 = DAT_00fd42;
    DAT_00fd42 = uVar14 & 0xffbf | ((uVar16 & 0x2000) >> 0xd) << 6;
    return uVar9;
  }
  if (uVar16 == 0x20) {
    cVar17 = diag_mon_d_enable_flag;
    if (cVar17 != '\0') {
      diag_mon_d_enable_flag = cVar17 + -1;
    }
    if ((obd_iso_tx_enable & 4) != 0) {
      return obd_iso_tx_enable & 0xff04;
    }
    if ((obd_iso_tx_enable & 8) == 0) {
      return obd_iso_tx_enable & 0xff08;
    }
    sVar10 = DAT_00e4b2;
    if (sVar10 != -1) {
      DAT_00e4b2 = sVar10 + 1;
    }
    sVar10 = diag_mon_d_ctr_b8;
    if (sVar10 == -1) {
      return 0xffff;
    }
    diag_mon_d_ctr_b8 = sVar10 + 1U;
    return sVar10 + 1U;
  }
  if (uVar16 != 0x40) {
    return uVar16;
  }
  uVar16 = DAT_00fd42;
  DAT_00fd42 = uVar16 & 0xff7f;
  uVar16 = DAT_00fd42;
  DAT_00fd42 = uVar16 & 0xfeff;
  uVar16 = inj_seq_flags;
  inj_seq_flags = uVar16 & 0xffbf;
  uVar16 = inj_seq_flags;
  inj_seq_flags = uVar16 & 0xffdf;
  uVar7 = sens_coolant;
  lib_axis_search_u8_x(0x5acf,uVar7);
  uVar12 = lib_interp1d_u8(0x19f7);
  lib_axis_save_x();
  uVar7 = map_div4_2;
  lib_axis_search_u8_y(0x5adb,uVar7);
  bVar8 = lib_interp2d_u8(0x1a02);
  uVar7 = diag_mon_d_idx_q8;
  uVar3 = map_div4_2;
  uVar7 = lib_interp2d_u8_equidistant(0x1ab6,0x5acd,uVar7,uVar3);
  uVar14 = diag_mon_d_hist1;
  uVar5 = diag_mon_d_hist3;
  sVar11 = ((short)uVar14 >> 0xf) + ((short)uVar5 >> 0xf) + (ushort)CARRY2(uVar14,uVar5);
  uVar16 = diag_mon_d_hist0;
  uVar18 = diag_mon_d_hist2;
  sVar1 = ((short)uVar16 >> 0xf) + ((short)uVar18 >> 0xf) + (ushort)CARRY2(uVar16,uVar18);
  cVar17 = ign_adv_delta_hist;
  if (cVar17 < '\0') {
    cVar17 = ign_adv_delta_hist;
    sVar13 = -(short)cVar17;
  }
  else {
    cVar17 = ign_adv_delta_hist;
    sVar13 = (short)cVar17;
  }
  if (sVar13 <= (short)(uVar12 & 0xff)) {
    cVar17 = DAT_00e102;
    if (cVar17 < '\0') {
      cVar17 = DAT_00e102;
      sVar13 = -(short)cVar17;
    }
    else {
      cVar17 = DAT_00e102;
      sVar13 = (short)cVar17;
    }
    if (sVar13 <= (short)(ushort)bVar8) {
      uVar6 = diag_mon_d_hist0;
      uVar2 = crank_accel_a;
      uVar12 = uVar6 - uVar2;
      uVar2 = (((short)uVar6 >> 0xf) - ((short)uVar2 >> 0xf)) - (ushort)(uVar6 < uVar2);
      uVar6 = diag_mon_d_threshold;
      uVar6 = (ushort)((uint)uVar6 * (uint)DAT_109ae7 >> 8);
      if ((uVar2 != uVar12 < uVar6 || uVar12 != uVar6) &&
          (short)(ushort)(uVar12 < uVar6) <= (short)uVar2) {
        uVar12 = DAT_00fd42;
        DAT_00fd42 = uVar12 | 0x80;
      }
      uVar12 = crank_rpm_hist1;
      if (uVar12 < DAT_10a9da) {
        uVar6 = diag_mon_d_hist2;
        uVar2 = diag_mon_d_hist0;
        uVar12 = uVar6 - uVar2;
        uVar2 = (((short)uVar6 >> 0xf) - ((short)uVar2 >> 0xf)) - (ushort)(uVar6 < uVar2);
        uVar6 = diag_mon_d_threshold;
        uVar6 = (ushort)((uint)uVar6 * (uint)DAT_109ae8 >> 8);
        if (((uVar2 != uVar12 < uVar6 || uVar12 != uVar6) &&
             (short)(ushort)(uVar12 < uVar6) <= (short)uVar2) ||
           (uVar14 = uVar14 + uVar5 >> 1 | sVar11 * -0x8000,
           uVar18 = uVar16 + uVar18 >> 1 | sVar1 * -0x8000, uVar16 = uVar14 - uVar18,
           uVar14 = ((sVar11 >> 1) - (sVar1 >> 1)) - (ushort)(uVar14 < uVar18),
           uVar18 = diag_mon_d_threshold, uVar18 = (ushort)((uint)uVar18 * (uint)DAT_109ae9 >> 8),
           (uVar14 != uVar16 < uVar18 || uVar16 != uVar18) &&
           (short)(ushort)(uVar16 < uVar18) <= (short)uVar14)) {
          uVar16 = DAT_00fd42;
          DAT_00fd42 = uVar16 | 0x100;
        }
      }
      uVar16 = DAT_00fd42;
      if (((uVar16 & 0x80) == 0) && (uVar16 = DAT_00fd42, (uVar16 & 0x100) == 0)) {
        uVar16 = DAT_00fd42;
        DAT_00fd42 = uVar16 & 0xfff7;
      }
      else {
        uVar16 = DAT_00fd42;
        DAT_00fd42 = uVar16 | 8;
        uVar15 = DAT_00e4b6;
        uVar15 = lib_add_u16_sat(uVar15,uVar7);
        DAT_00e4b6 = uVar15;
        cVar17 = DAT_00e1d5;
        if (cVar17 != -1) {
          DAT_00e1d5 = cVar17 + '\x01';
        }
        uVar16 = diag_status_word1;
        if (((uVar16 & 0x4000) == 0) && (uVar16 = diag_status_word1, (uVar16 & 0x8000) == 0)) {
          sVar11 = diag_mon_d_ctr_ba;
          if (sVar11 == -1) {
            uVar16 = inj_seq_flags;
            inj_seq_flags = uVar16 | 0x20;
          }
          else {
            diag_mon_d_ctr_ba = sVar11 + 1;
            uVar16 = inj_seq_flags;
            inj_seq_flags = uVar16 | 0x20;
          }
        }
        else {
          uVar16 = inj_seq_flags;
          inj_seq_flags = uVar16 & 0xffdf;
        }
        sVar11 = DAT_00e4be;
        if (sVar11 != -1) {
          DAT_00e4be = sVar11 + 1;
        }
      }
      sVar11 = DAT_00e4b2;
      if (sVar11 != -1) {
        DAT_00e4b2 = sVar11 + 1;
      }
      sVar11 = diag_mon_d_ctr_b8;
      if (sVar11 != -1) {
        diag_mon_d_ctr_b8 = sVar11 + 1;
        uVar16 = inj_seq_flags;
        inj_seq_flags = uVar16 | 0x40;
      }
      sVar11 = DAT_00e4bc;
      if (sVar11 == -1) {
        uVar16 = DAT_00e4bc;
        DAT_00e4bc = uVar16 >> 1;
        uVar16 = DAT_00e4be;
        DAT_00e4be = uVar16 >> 1;
      }
      else {
        DAT_00e4bc = sVar11 + 1;
      }
      uVar16 = crank_rpm_hist1;
      if (uVar16 < DAT_10a9da) {
        sVar11 = DAT_00e4b4;
        if (sVar11 != -1) {
          DAT_00e4b4 = sVar11 + 1;
        }
      }
      else {
        DAT_00e4b4 = 0;
      }
      cVar17 = DAT_00e1d4;
      if ((cVar17 != '\0') && (cVar17 != -1)) {
        DAT_00e1d4 = cVar17 + '\x01';
      }
      goto LAB_136150;
    }
  }
  uVar16 = DAT_00fd42;
  DAT_00fd42 = uVar16 & 0xfff7;
  if ((diag_obd_feature_word & 2) != 0) {
    sVar11 = DAT_00e4b2;
    if (sVar11 != -1) {
      DAT_00e4b2 = sVar11 + 1;
    }
    sVar11 = diag_mon_d_ctr_b8;
    if (sVar11 != -1) {
      diag_mon_d_ctr_b8 = sVar11 + 1;
      uVar16 = inj_seq_flags;
      inj_seq_flags = uVar16 | 0x40;
    }
    sVar11 = DAT_00e4bc;
    if (sVar11 == -1) {
      uVar16 = DAT_00e4bc;
      DAT_00e4bc = uVar16 >> 1;
      uVar16 = DAT_00e4be;
      DAT_00e4be = uVar16 >> 1;
    }
    else {
      DAT_00e4bc = sVar11 + 1;
    }
    uVar16 = crank_rpm_hist1;
    if (uVar16 < DAT_10a9da) {
      sVar11 = DAT_00e4b4;
      if (sVar11 != -1) {
        DAT_00e4b4 = sVar11 + 1;
      }
    }
    else {
      DAT_00e4b4 = 0;
    }
    cVar17 = DAT_00e1d4;
    if ((cVar17 != '\0') && (cVar17 != -1)) {
      DAT_00e1d4 = cVar17 + '\x01';
    }
  }
LAB_136150:
  uVar16 = inj_seq_flags;
  if ((uVar16 & 0x40) != 0) {
    uVar16 = inj_seq_flags;
    if ((uVar16 & 0x20) == 0) {
      sVar11 = DAT_00e4d4;
      DAT_00e4d4 = sVar11 << 1;
    }
    else {
      sVar11 = DAT_00e4d4;
      DAT_00e4d4 = sVar11 * 2 + 1;
    }
    uVar16 = DAT_00e4d4;
    cVar17 = '\0';
    for (; uVar16 != 0; uVar16 = uVar16 >> 1) {
      if ((uVar16 & 1) != 0) {
        cVar17 = cVar17 + '\x01';
      }
    }
    diag_mon_d_decrement = cVar17;
  }
  uVar16 = DAT_00fd42;
  if ((uVar16 & 8) != 0) {
    cVar17 = ign_cyl_idx;
    if (cVar17 == '\0') {
      cVar17 = diag_misfire_count_cyl4;
      if (cVar17 == -1) {
        bVar8 = diag_misfire_count_cyl4;
        diag_misfire_count_cyl4 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl1;
        diag_misfire_count_cyl1 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl2;
        diag_misfire_count_cyl2 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl3;
        diag_misfire_count_cyl3 = bVar8 >> 1;
      }
      else {
        diag_misfire_count_cyl4 = cVar17 + '\x01';
      }
    }
    cVar17 = ign_cyl_idx;
    if (cVar17 == '\x01') {
      cVar17 = diag_misfire_count_cyl2;
      if (cVar17 == -1) {
        bVar8 = diag_misfire_count_cyl2;
        diag_misfire_count_cyl2 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl1;
        diag_misfire_count_cyl1 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl3;
        diag_misfire_count_cyl3 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl4;
        diag_misfire_count_cyl4 = bVar8 >> 1;
      }
      else {
        diag_misfire_count_cyl2 = cVar17 + '\x01';
      }
    }
    cVar17 = ign_cyl_idx;
    if (cVar17 == '\x02') {
      cVar17 = diag_misfire_count_cyl1;
      if (cVar17 == -1) {
        bVar8 = diag_misfire_count_cyl1;
        diag_misfire_count_cyl1 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl2;
        diag_misfire_count_cyl2 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl3;
        diag_misfire_count_cyl3 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl4;
        diag_misfire_count_cyl4 = bVar8 >> 1;
      }
      else {
        diag_misfire_count_cyl1 = cVar17 + '\x01';
      }
    }
    cVar17 = ign_cyl_idx;
    if (cVar17 == '\x03') {
      cVar17 = diag_misfire_count_cyl3;
      if (cVar17 == -1) {
        bVar8 = diag_misfire_count_cyl3;
        diag_misfire_count_cyl3 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl1;
        diag_misfire_count_cyl1 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl2;
        diag_misfire_count_cyl2 = bVar8 >> 1;
        bVar8 = diag_misfire_count_cyl4;
        diag_misfire_count_cyl4 = bVar8 >> 1;
      }
      else {
        diag_misfire_count_cyl3 = cVar17 + '\x01';
      }
    }
  }
  uVar16 = DAT_00fd42;
  if (((uVar16 & 8) != 0) && (cVar17 = DAT_00e1d4, cVar17 == '\0')) {
    DAT_00e1d4 = 1;
  }
  uVar16 = DAT_00e4b2;
  if (DAT_10a9dc <= uVar16) {
    uVar16 = DAT_00e4b6;
    if (uVar16 < DAT_10a9de) {
      uVar16 = DAT_00e4b4;
      if (DAT_10a9dc <= uVar16) {
        uVar16 = DAT_00fd78;
        DAT_00fd78 = uVar16 & 0xfdff;
        dtc_report_fault(0,0x23,0);
      }
    }
    else {
      diag_misfire_percyl_ratio();
      uVar16 = DAT_00fd78;
      DAT_00fd78 = uVar16 | 0x200;
      dtc_report_fault(1,0x23,0);
      uVar16 = diag_status_word1;
      if (((uVar16 & 0x4000) != 0) && (cVar17 = DAT_00e6bd, cVar17 != -1)) {
        DAT_00e6bd = cVar17 + '\x01';
      }
    }
    DAT_00e4b2 = 0;
    DAT_00e4b4 = 0;
    DAT_00e4b6 = 0;
  }
  uVar16 = diag_mon_d_ctr_b8;
  if (DAT_10a9e0 <= uVar16) {
    uVar16 = diag_mon_d_ctr_ba;
    if (uVar16 < DAT_10a9e2) {
      DAT_00e1d3 = 0;
    }
    else {
      cVar17 = DAT_00e1d3;
      if (cVar17 != -1) {
        DAT_00e1d3 = cVar17 + '\x01';
      }
      bVar8 = DAT_00e1d3;
      if (DAT_109ae4 <= bVar8) {
        diag_misfire_percyl_ratio();
        uVar16 = DAT_00fd78;
        DAT_00fd78 = uVar16 | 0x400;
        dtc_report_fault(1,0x22,0);
      }
    }
    uVar16 = DAT_00fd42;
    DAT_00fd42 = uVar16 | 0x20;
    uVar16 = dtc_ff_control_word;
    dtc_ff_control_word = uVar16 | 0x800;
    diag_mon_d_ctr_b8 = 0;
    diag_mon_d_ctr_ba = 0;
    diag_mon_d_decrement = 0;
    DAT_00e4d4 = 0;
    uVar16 = inj_seq_flags;
    inj_seq_flags = uVar16 & 0xffbf;
    uVar16 = inj_seq_flags;
    inj_seq_flags = uVar16 & 0xffdf;
  }
  uVar16 = DAT_00fd42;
  DAT_00fd42 = uVar16 & 0xffef;
  bVar8 = DAT_00e1d4;
  if (DAT_109ae5 <= bVar8) {
    bVar8 = DAT_00e1d5;
    if (DAT_109ae6 <= bVar8) {
      uVar16 = DAT_00fd42;
      DAT_00fd42 = uVar16 | 0x10;
      DAT_00e068 = DAT_109ae3;
    }
    DAT_00e1d4 = 0;
    DAT_00e1d5 = 0;
  }
  uVar4 = DAT_00e4be;
  uVar15 = DAT_00e4bc;
  uVar16 = lib_div_u16_q8(uVar4,uVar15,uVar9,sVar10);
  DAT_00e1db = (char)uVar16;
  uVar9 = DAT_00fd78;
  if (((uVar9 & 0x200) == 0) && (uVar9 = DAT_00fd42, (uVar9 & 0x10) == 0)) {
    bVar8 = DAT_00e068;
    uVar16 = (ushort)bVar8;
    if (bVar8 == 0) {
      uVar9 = DAT_00fd42;
      DAT_00fd42 = uVar9 & 0xfffb;
    }
  }
  else {
    uVar9 = DAT_00fd42;
    DAT_00fd42 = uVar9 | 4;
  }
  return uVar16;
}



//////// diag_copy_fdd4_fdd2_to_fd76 @ 1363c0  size 22
// callers: 1389d4

/* [med/b30] mirrors readiness bits from FDD4(.11/.6/.5/.0) and FDD2.14 into FD76 bits */

void diag_copy_fdd4_fdd2_to_fd76(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd76;
  uVar3 = dtc_ff_control_word;
  uVar2 = DAT_00fd76;
  DAT_00fd76 = uVar2 & 0xf7ff | uVar3 & 0x800;
  uVar1 = DAT_00fd76;
  uVar3 = dtc_ff_control_word;
  uVar2 = DAT_00fd76;
  DAT_00fd76 = uVar2 & 0x7fff | ((uVar3 & 0x40) >> 6) << 0xf;
  uVar1 = DAT_00fd76;
  uVar3 = dtc_ff_control_word;
  uVar2 = DAT_00fd76;
  DAT_00fd76 = uVar2 & 0xfbff | ((uVar3 & 0x20) >> 5) << 10;
  uVar1 = DAT_00fd76;
  uVar3 = dtc_ff_control_word;
  uVar2 = DAT_00fd76;
  DAT_00fd76 = uVar2 & 0xfdff | (uVar3 & 1) << 9;
  uVar1 = DAT_00fd76;
  uVar3 = ff_capture_flags;
  uVar2 = DAT_00fd76;
  DAT_00fd76 = uVar2 & 0xdfff | ((uVar3 & 0x4000) >> 0xe) << 0xd;
  return;
}



//////// diag_mon_d_enable_cond @ 1363d6  size 188
// callers: 135c52

/* [med/b30] evaluates monitor-D enable (coolant/rpm-window/knock/fault gated) -> FD76.1 */

ushort diag_mon_d_enable_cond(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  ushort uVar6;
  byte bVar7;
  
  uVar5 = sens_coolant;
  uVar4 = lib_interp1d_u8_equidistant(0x19dd,0x5ac2,uVar5);
  uVar5 = diag_mon_d_idx_hi;
  uVar5 = lib_interp1d_u8_equidistant(0x19e6,0x5ac3,uVar5);
  uVar6 = lib_add_u8_sat(uVar5,uVar4);
  bVar7 = (byte)uVar6;
  uVar1 = DAT_00fd24;
  if ((uVar1 & 4) != 0) {
    uVar6 = lib_add_u8_sat(uVar6 & 0xff,DAT_1099da);
    bVar7 = (byte)uVar6;
  }
  uVar1 = diag_flags_fd74;
  if (((((uVar1 & 2) != 0) && (uVar6 = dtc_debounce_4, uVar6 == 0)) &&
      (uVar1 = crank_rpm, diag_mon_d_rpm_min <= uVar1)) &&
     ((uVar1 <= diag_mon_d_rpm_max && (bVar3 = map_div4_2, bVar7 < bVar3)))) {
    bVar7 = sens_coolant;
    uVar6 = (ushort)bVar7;
    if ((((DAT_1099dc < bVar7) || (uVar1 = diag_flags_fd74, (uVar1 & 8) != 0)) &&
        (((uVar1 = eng_throttle_flags, (uVar1 & 0x80) != 0 &&
          (uVar1 = DAT_00fd50, (uVar1 & 0x400) == 0)) && (uVar1 = DAT_00fd42, (uVar1 & 0x4000) == 0)
         ))) && (uVar1 = DAT_00fd1c, (uVar1 & 0x40) == 0)) {
      bVar7 = crank_accel_adapt_ab_learned;
      uVar6 = (ushort)bVar7;
      if (((((bVar7 != 0) && (cVar2 = crank_accel_adapt_c_learned, cVar2 != '\0')) &&
           (uVar1 = flags_fd16, (uVar1 & 0x400) == 0)) &&
          ((uVar1 = flags_fd16, (uVar1 & 0x2000) == 0 &&
           (uVar1 = fuel_start_flags, (uVar1 & 1) == 0)))) &&
         ((((uVar1 = flags_fd1e, (uVar1 & 0x8000) == 0 &&
            ((uVar1 = diag_status_word2, (uVar1 & 1) == 0 &&
             (uVar1 = DAT_00fd50, (uVar1 & 0x1000) == 0)))) &&
           (uVar1 = DAT_00fd24, (uVar1 & 0x40) == 0)) &&
          (((uVar1 = DAT_00fd24, (uVar1 & 0x200) == 0 && (uVar1 = DAT_00fd24, (uVar1 & 0x400) == 0))
           && (uVar1 = DAT_00fd50, (uVar1 & 1) == 0)))))) {
        uVar1 = DAT_00fd76;
        DAT_00fd76 = uVar1 | 2;
        return uVar6;
      }
    }
  }
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xfffd;
  return uVar6;
}



//////// diag_mon_d_reset @ 136492  size 134
// callers: 135c52 135c48 135c3e

/* [med/b30] clears monitor-D state/counters (e1d0,e4b2..e4d4,e1d2..e1db), reports/updates DTC 0x23,
   copies FDD4 option bits into FD74 */

void diag_mon_d_reset(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 | 4;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xfff7;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xfdff;
  dtc_report_fault(0,0x23,0);
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xffef;
  DAT_00e068 = 0;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xffbf;
  diag_mon_d_enable_flag = 0;
  DAT_00e1d4 = 0;
  DAT_00e4b2 = 0;
  diag_mon_d_ctr_b8 = 0;
  DAT_00e4b4 = 0;
  DAT_00e4bc = 0;
  DAT_00e1d5 = 0;
  DAT_00e4b6 = 0;
  diag_mon_d_ctr_ba = 0;
  diag_mon_d_decrement = 0;
  DAT_00e4d4 = 0;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xffbf;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xffdf;
  DAT_00e4be = 0;
  DAT_00e1d3 = 0;
  diag_misfire_count_cyl1 = 0;
  diag_misfire_count_cyl2 = 0;
  diag_misfire_count_cyl3 = 0;
  diag_misfire_count_cyl4 = 0;
  DAT_00e1db = 0;
  uVar2 = diag_flags_fd74;
  uVar3 = dtc_ff_control_word;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0x7fff | ((uVar3 & 0x80) >> 7) << 0xf;
  uVar2 = diag_flags_fd74;
  uVar3 = dtc_ff_control_word;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xbfff | ((uVar3 & 0x100) >> 8) << 0xe;
  uVar2 = diag_flags_fd74;
  uVar3 = dtc_ff_control_word;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xdfff | ((uVar3 & 0x200) >> 9) << 0xd;
  uVar2 = diag_flags_fd74;
  uVar3 = dtc_ff_control_word;
  uVar1 = diag_flags_fd74;
  diag_flags_fd74 = uVar1 & 0xefff | ((uVar3 & 0x400) >> 10) << 0xc;
  diag_mon_d_state = 0;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xffdf;
  return;
}



//////// diag_misfire_percyl_ratio @ 136518  size 140
// callers: 135c52

/* [med/b30] for 4 cylinders computes count/total ratio (e1d7..e1da) vs cal 109aea, sets per-cyl
   flags FDD4.7..10, mirrors to FD74.15..12 */

void diag_misfire_percyl_ratio(void)

{
  short sVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  byte bVar9;
  
  uVar7 = DAT_00fdf0;
  if (((uVar7 & 0x400) == 0) && (uVar7 = DAT_00fdf0, (uVar7 & 0x200) == 0)) {
    bVar9 = diag_misfire_count_cyl1;
    bVar3 = diag_misfire_count_cyl2;
    bVar4 = diag_misfire_count_cyl3;
    bVar5 = diag_misfire_count_cyl4;
    sVar1 = (ushort)bVar9 + (ushort)bVar3 + (ushort)bVar4 + (ushort)bVar5;
    uVar2 = diag_misfire_count_cyl1;
    bVar9 = lib_div_u16_q8(uVar2,sVar1);
    if (diag_misfire_ratio_threshold < bVar9) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x80;
    }
    else {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 & 0xff7f;
    }
    uVar2 = diag_misfire_count_cyl2;
    bVar9 = lib_div_u16_q8(uVar2,sVar1);
    if (diag_misfire_ratio_threshold < bVar9) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x100;
    }
    else {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 & 0xfeff;
    }
    uVar2 = diag_misfire_count_cyl3;
    bVar9 = lib_div_u16_q8(uVar2,sVar1);
    if (diag_misfire_ratio_threshold < bVar9) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x200;
    }
    else {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 & 0xfdff;
    }
    uVar2 = diag_misfire_count_cyl4;
    bVar9 = lib_div_u16_q8(uVar2,sVar1);
    if (diag_misfire_ratio_threshold < bVar9) {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 | 0x400;
    }
    else {
      uVar7 = dtc_ff_control_word;
      dtc_ff_control_word = uVar7 & 0xfbff;
    }
    uVar6 = diag_flags_fd74;
    uVar8 = dtc_ff_control_word;
    uVar7 = diag_flags_fd74;
    diag_flags_fd74 = uVar7 & 0x7fff | ((uVar8 & 0x80) >> 7) << 0xf;
    uVar6 = diag_flags_fd74;
    uVar8 = dtc_ff_control_word;
    uVar7 = diag_flags_fd74;
    diag_flags_fd74 = uVar7 & 0xbfff | ((uVar8 & 0x100) >> 8) << 0xe;
    uVar6 = diag_flags_fd74;
    uVar8 = dtc_ff_control_word;
    uVar7 = diag_flags_fd74;
    diag_flags_fd74 = uVar7 & 0xdfff | ((uVar8 & 0x200) >> 9) << 0xd;
    uVar6 = diag_flags_fd74;
    uVar8 = dtc_ff_control_word;
    uVar7 = diag_flags_fd74;
    diag_flags_fd74 = uVar7 & 0xefff | ((uVar8 & 0x400) >> 10) << 0xc;
  }
  return;
}



//////// diag_mon_d_reset_history @ 1365a4  size 66
// callers: 135c48 135c3e

/* [high/b30] clears monitor-D history shift-register e4c0..e4d2 and FD42/FD44 result bits */

void diag_mon_d_reset_history(void)

{
  ushort uVar1;
  
  diag_mon_d_hist0 = 0;
  diag_mon_d_hist1 = 0;
  diag_mon_d_hist2 = 0;
  diag_mon_d_hist3 = 0;
  diag_mon_d_hist4 = 0;
  DAT_00e4ca = 0;
  DAT_00e4cc = 0;
  DAT_00e4ce = 0;
  DAT_00e4d0 = 0;
  diag_mon_d_threshold = 0;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xfdff;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xfbff;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xefff;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xdfff;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd42;
  DAT_00fd42 = uVar1 & 0x7fff;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xfffe;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xfffd;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xfffb;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xfff7;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xffef;
  return;
}



//////// diag_mon_d_compute @ 1365e6  size 488
// callers: 135c52

/* [low/b30] computes monitor-D thresholds via 2D maps (0x29e6/0x2ba0) -> e4d2, shifts history
   e4c0->e4c8, updates FD42/FD44 flags */

short diag_mon_d_compute(void)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  undefined1 uVar6;
  byte bVar7;
  byte bVar8;
  ushort uVar9;
  undefined2 uVar10;
  ushort uVar11;
  undefined2 uVar12;
  short sVar13;
  undefined4 uVar14;
  
  uVar10 = inj_seq_flags;
  uVar9 = inj_seq_flags;
  uVar4 = inj_seq_flags;
  inj_seq_flags = uVar4 & 0xffef | ((uVar9 & 8) >> 3) << 4;
  uVar10 = inj_seq_flags;
  uVar9 = inj_seq_flags;
  uVar4 = inj_seq_flags;
  inj_seq_flags = uVar4 & 0xfff7 | ((uVar9 & 4) >> 2) << 3;
  uVar2 = map_div4_2;
  lib_axis_search_u8_x(0x1aeb,uVar2);
  bVar7 = lib_interp1d_u8(0x1b07);
  uVar2 = crank_map_hist;
  uVar6 = map_div4_4;
  bVar8 = lib_absdiff_u8(uVar2,uVar6);
  if (bVar7 < bVar8) {
    uVar9 = inj_seq_flags;
    inj_seq_flags = uVar9 | 4;
  }
  else {
    uVar9 = inj_seq_flags;
    inj_seq_flags = uVar9 & 0xfffb;
  }
  uVar10 = inj_seq_flags;
  uVar9 = inj_seq_flags;
  uVar4 = inj_seq_flags;
  inj_seq_flags = uVar4 & 0xfffd | (uVar9 & 1) << 1;
  uVar10 = inj_seq_flags;
  uVar9 = DAT_00fd42;
  uVar4 = inj_seq_flags;
  inj_seq_flags = uVar4 & 0xfffe | uVar9 >> 0xf;
  uVar10 = crank_rpm;
  uVar12 = crank_rpm_hist2;
  uVar9 = lib_absdiff_u16(uVar10,uVar12);
  if (diag_mon_d_rpm_delta_max < uVar9) {
    uVar9 = DAT_00fd42;
    DAT_00fd42 = uVar9 | 0x8000;
  }
  else {
    uVar9 = DAT_00fd42;
    DAT_00fd42 = uVar9 & 0x7fff;
  }
  if (((ign_altmode_enable & 8) == 0) || (uVar9 = DAT_00fd24, (uVar9 & 0x80) != 0)) {
    uVar2 = diag_mon_d_idx_hi;
    lib_axis_search_u8_x(0x5ae5,uVar2);
    uVar2 = map_div4_2;
    lib_axis_search_u8_y(0x1aeb,uVar2);
    uVar10 = lib_interp2d_u16(0x29e6);
    diag_mon_d_threshold = uVar10;
  }
  else {
    uVar2 = diag_mon_d_idx_hi;
    lib_axis_search_u8_x(0x5ae5,uVar2);
    uVar2 = map_div4_2;
    lib_axis_search_u8_y(0x1af9,uVar2);
    uVar10 = lib_interp2d_u16(0x2ba0);
    diag_mon_d_threshold = uVar10;
  }
  uVar10 = diag_mon_d_hist3;
  diag_mon_d_hist4 = uVar10;
  uVar10 = diag_mon_d_hist2;
  diag_mon_d_hist3 = uVar10;
  uVar10 = diag_mon_d_hist1;
  diag_mon_d_hist2 = uVar10;
  uVar10 = diag_mon_d_hist0;
  diag_mon_d_hist1 = uVar10;
  uVar9 = DAT_00fd42;
  uVar4 = DAT_00fd42;
  DAT_00fd42 = uVar4 & 0xdfff | ((uVar9 & 0x1000) >> 0xc) << 0xd;
  uVar9 = DAT_00fd42;
  uVar4 = DAT_00fd42;
  DAT_00fd42 = uVar4 & 0xefff | ((uVar9 & 0x800) >> 0xb) << 0xc;
  uVar9 = DAT_00fd42;
  uVar4 = DAT_00fd42;
  DAT_00fd42 = uVar4 & 0xf7ff | ((uVar9 & 0x400) >> 10) << 0xb;
  uVar9 = DAT_00fd42;
  uVar4 = DAT_00fd42;
  DAT_00fd42 = uVar4 & 0xfbff | ((uVar9 & 0x200) >> 9) << 10;
  uVar9 = DAT_00fd42;
  DAT_00fd42 = uVar9 & 0xbfff;
  uVar9 = DAT_00fd42;
  DAT_00fd42 = uVar9 & 0xfdff;
  uVar9 = diag_mon_d_threshold;
  uVar11 = (ushort)((uint)uVar9 * (uint)DAT_109b14 >> 8);
  uVar4 = diag_mon_d_hist4;
  uVar9 = crank_accel_a;
  sVar13 = (((short)uVar4 >> 0xf) - ((short)uVar9 >> 0xf)) - (ushort)(uVar4 < uVar9);
  if (sVar13 < 0) {
    sVar5 = diag_mon_d_hist4;
    sVar3 = crank_accel_a;
    uVar9 = -(sVar5 - sVar3);
  }
  else {
    sVar5 = diag_mon_d_hist4;
    sVar3 = crank_accel_a;
    uVar9 = sVar5 - sVar3;
  }
  uVar4 = DAT_00fd1c;
  if ((uVar4 & 0x40) == 0) {
    uVar4 = inj_seq_flags;
    if ((((uVar4 & 2) == 0) && (uVar4 = inj_seq_flags, (uVar4 & 0x10) == 0)) &&
       ((uVar9 <= uVar11 || (uVar4 = DAT_00fd42, (uVar4 & 0x2000) == 0)))) {
      if (uVar11 < uVar9) {
        uVar10 = diag_mon_d_hist4;
        diag_mon_d_hist0 = uVar10;
        uVar9 = DAT_00fd42;
        DAT_00fd42 = uVar9 | 0x200;
      }
      else {
        uVar2 = map_div4_2;
        lib_axis_search_u8_x(0x1aeb,uVar2);
        bVar7 = lib_interp1d_u8(0x1b15);
        uVar10 = crank_accel_a;
        uVar12 = diag_mon_d_hist4;
        uVar10 = lib_sub_s16_sat(uVar10,uVar12);
        uVar12 = lib_mul_s16_u16_hi(uVar10,(ushort)bVar7 << 8);
        uVar10 = diag_mon_d_hist4;
        uVar14 = lib_add_s16_sat(uVar10,uVar12);
        sVar13 = (short)((uint)uVar14 >> 0x10);
        diag_mon_d_hist0 = (short)uVar14;
      }
    }
    else {
      uVar10 = crank_accel_a;
      diag_mon_d_hist0 = uVar10;
      uVar9 = DAT_00fd42;
      DAT_00fd42 = uVar9 | 0x4000;
    }
  }
  else {
    diag_mon_d_hist0 = 0;
    uVar9 = DAT_00fd42;
    DAT_00fd42 = uVar9 | 0x4000;
  }
  cVar1 = ign_cyl_idx;
  if (cVar1 == '\0') {
    uVar10 = diag_mon_d_hist0;
    DAT_00e4d0 = uVar10;
  }
  cVar1 = ign_cyl_idx;
  if (cVar1 == '\x01') {
    uVar10 = diag_mon_d_hist0;
    DAT_00e4cc = uVar10;
  }
  cVar1 = ign_cyl_idx;
  if (cVar1 == '\x02') {
    uVar10 = diag_mon_d_hist0;
    DAT_00e4ca = uVar10;
  }
  cVar1 = ign_cyl_idx;
  if (cVar1 == '\x03') {
    uVar10 = diag_mon_d_hist0;
    DAT_00e4ce = uVar10;
  }
  return sVar13;
}



//////// diag_mon_e_reset_alias1 @ 1367ce  size 6
// callers: 12c9d6

/* [high/b30] tail-call to diag_mon_e_reset (1368f2), init path 12c9d6 */

void diag_mon_e_reset_alias1(void)

{
  diag_mon_e_reset();
  return;
}



//////// diag_mon_e_reset_alias2 @ 1367d4  size 6
// callers: 12c7c0

/* [high/b30] tail-call to diag_mon_e_reset (1368f2), init path 12c7c0 */

void diag_mon_e_reset_alias2(void)

{
  diag_mon_e_reset();
  return;
}



//////// diag_mon_e_run @ 1367da  size 280
// callers: 138802

/* [med/b30] monitor-E state machine (state e1de 0x10..0x50) with counter e4d6 vs cal 10ad5a,
   reports DTC 0x1f, 8 ms task 138802 */

short diag_mon_e_run(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  
  inj_seq_enr_monitor();
  sVar3 = diag_mon_e_state;
  if (sVar3 == 0) {
    diag_mon_e_state = 0x10;
  }
  else if (sVar3 == 0x10) {
    diag_mon_e_enable_cond_strict();
    uVar2 = DAT_00fd38;
    if (((uVar2 & 0x1000) != 0) && (uVar2 = DAT_00fd76, (uVar2 & 0x40) != 0)) {
      diag_mon_e_flag0 = diag_mon_e_flag0_init;
      uVar2 = inj_seq_flags;
      inj_seq_flags = uVar2 | 0x80;
      uVar2 = inj_seq_flags;
      inj_seq_flags = uVar2 & 0xfbff;
      diag_mon_e_state = 0x20;
    }
  }
  else if (sVar3 == 0x20) {
    diag_mon_e_enable_cond();
    uVar2 = DAT_00fd76;
    if (((uVar2 & 0x40) == 0) || (uVar2 = DAT_00fd38, (uVar2 & 0x1000) == 0)) {
      diag_mon_e_restart();
    }
    else {
      cVar1 = diag_mon_e_flag0;
      if (cVar1 == '\0') {
        diag_mon_e_flag1 = diag_mon_e_flag1_init;
        diag_mon_e_state = 0x30;
      }
    }
  }
  else if (sVar3 == 0x30) {
    diag_mon_e_enable_cond();
    uVar2 = DAT_00fd76;
    if (((uVar2 & 0x40) == 0) || (uVar2 = DAT_00fd38, (uVar2 & 0x1000) == 0)) {
      diag_mon_e_restart();
      diag_mon_e_counter = 0;
    }
    else {
      uVar2 = inj_seq_flags;
      if ((uVar2 & 0x400) != 0) {
        uVar2 = inj_seq_flags;
        inj_seq_flags = uVar2 & 0xff7f;
        diag_mon_e_state = 0x40;
      }
    }
  }
  else if (sVar3 == 0x40) {
    diag_mon_e_enable_cond();
    uVar2 = DAT_00fd76;
    if ((uVar2 & 0x4000) != 0) {
      diag_mon_e_state = 0x50;
    }
  }
  else if (sVar3 != 0x50) {
    diag_mon_e_reset();
  }
  sVar3 = diag_mon_e_state;
  if (sVar3 == 0x30) {
    uVar2 = DAT_00fd30;
    if ((uVar2 & 0x4000) == 0) {
      sVar3 = diag_mon_e_counter;
      diag_mon_e_counter = sVar3 + 1;
    }
    cVar1 = diag_mon_e_flag1;
    if (cVar1 == '\0') {
      sVar3 = 0;
    }
    else {
      sVar3 = diag_mon_e_counter;
      if (sVar3 != diag_mon_e_count_target) {
        return sVar3;
      }
    }
    uVar2 = inj_seq_flags;
    inj_seq_flags = uVar2 | 0x400;
  }
  else if (sVar3 == 0x40) {
    sVar3 = diag_mon_e_counter;
    if (sVar3 == diag_mon_e_count_target) {
      uVar2 = DAT_00fd78;
      DAT_00fd78 = uVar2 & 0xbfff;
      sVar3 = dtc_report_fault(0,0x1f,0);
    }
    else {
      uVar2 = DAT_00fd78;
      DAT_00fd78 = uVar2 | 0x4000;
      sVar3 = dtc_report_fault(1,0x1f,0);
    }
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 | 0x4000;
    return sVar3;
  }
  return sVar3;
}



//////// diag_mon_e_reset @ 1368f2  size 28
// callers: 1367da 1367d4 1367ce

/* [high/b30] clears monitor-E state/counters (e1de,e03c,e4d6) and its FD44/FD76/FD78 bits */

void diag_mon_e_reset(void)

{
  ushort uVar1;
  
  diag_mon_e_state = 0;
  diag_mon_e_flag0 = 0;
  diag_mon_e_counter = 0;
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xffbf;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xfbff;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xbfff;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xff7f;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xfeff;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xfdff;
  return;
}



//////// diag_mon_e_restart @ 13690e  size 12
// callers: 1367da

/* [high/b30] re-arms monitor-E to state 0x10 and clears FD44.7 */

void diag_mon_e_restart(void)

{
  ushort uVar1;
  
  diag_mon_e_state = 0x10;
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 & 0xff7f;
  return;
}



//////// diag_mon_e_enable_cond_strict @ 13691a  size 144
// callers: 1367da

/* [med/b30] strict (<) enable-window check (coolant/rpm/map-vs-baro/throttle) -> FD76.6 */

void diag_mon_e_enable_cond_strict(void)

{
  undefined1 uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  
  uVar2 = inj_seq_flags;
  if ((uVar2 & 0x200) == 0) {
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 & 0xffbf;
  }
  else {
    inj_seq_gate_fd44_8();
    uVar2 = inj_seq_flags;
    if (((((uVar2 & 0x100) != 0) && (bVar4 = sens_coolant, diag_mon_e_coolant_min < bVar4)) &&
        (uVar2 = crank_rpm, diag_mon_e_rpm_min < uVar2)) &&
       (uVar2 = crank_rpm, uVar2 < diag_mon_e_rpm_max)) {
      bVar3 = load_baro_inv;
      bVar4 = sens_map;
      if (((short)((ushort)diag_mon_e_map_lo_off - (ushort)bVar3) < (short)(ushort)bVar4) &&
         (bVar3 = load_baro_inv,
         (short)(ushort)bVar4 < (short)((ushort)diag_mon_e_map_hi_off - (ushort)bVar3))) {
        uVar1 = sens_map;
        uVar2 = diag_map_filt;
        bVar4 = lib_absdiff_u8(uVar1,uVar2 >> 8);
        if (((bVar4 < diag_mon_e_map_dev_max) &&
            ((bVar4 = diag_model_load, diag_mon_e_throttle_lo < bVar4 &&
             (bVar4 = diag_model_load, bVar4 < diag_mon_e_throttle_hi)))) &&
           (uVar2 = batt_volt_slow, (ushort)diag_mon_e_e56a_min < uVar2 >> 8)) {
          uVar2 = DAT_00fd76;
          DAT_00fd76 = uVar2 | 0x40;
          return;
        }
      }
    }
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 & 0xffbf;
  }
  return;
}



//////// diag_mon_e_enable_cond @ 1369aa  size 136
// callers: 1367da

/* [med/b30] enable-window check (<=) (coolant/rpm/map-vs-baro/throttle) -> FD76.6 */

void diag_mon_e_enable_cond(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  
  inj_seq_gate_fd44_8();
  uVar3 = inj_seq_flags;
  if (((uVar3 & 0x100) != 0) && (bVar5 = sens_coolant, diag_mon_e_coolant_min <= bVar5)) {
    uVar3 = crank_rpm;
    uVar4 = crank_rpm;
    if ((diag_mon_e_rpm_min == uVar4 || diag_mon_e_rpm_min < uVar3) &&
       (uVar3 = crank_rpm, uVar3 <= diag_mon_e_rpm_max)) {
      bVar1 = load_baro_inv;
      bVar5 = sens_map;
      if (((short)((ushort)diag_mon_e_map_lo_off - (ushort)bVar1) <= (short)(ushort)bVar5) &&
         (bVar1 = load_baro_inv,
         (short)(ushort)bVar5 <= (short)((ushort)diag_mon_e_map_hi_off - (ushort)bVar1))) {
        uVar2 = sens_map;
        uVar3 = diag_map_filt;
        bVar5 = lib_absdiff_u8(uVar2,uVar3 >> 8);
        if (bVar5 <= diag_mon_e_map_dev_max) {
          bVar5 = diag_model_load;
          bVar1 = diag_model_load;
          if (((diag_mon_e_throttle_lo == bVar1 || diag_mon_e_throttle_lo < bVar5) &&
              (bVar5 = diag_model_load, bVar5 <= diag_mon_e_throttle_hi)) &&
             (uVar3 = batt_volt_slow, (ushort)diag_mon_e_e56a_min <= uVar3 >> 8)) {
            uVar3 = DAT_00fd76;
            DAT_00fd76 = uVar3 | 0x40;
            return;
          }
        }
      }
    }
  }
  uVar3 = DAT_00fd76;
  DAT_00fd76 = uVar3 & 0xffbf;
  return;
}



//////// inj_seq_gate_fd44_8 @ 136a32  size 46
// callers: 13691a 1369aa

/* [low/b31] [low/inj] condition gate; sets/clears FD44.8 from enable/inhibit flags */

short inj_seq_gate_fd44_8(void)

{
  ushort uVar1;
  short in_r4;
  
  uVar1 = diag_flags_fd74;
  if ((((((uVar1 & 0x40) == 0) || (uVar1 = DAT_00fd76, (uVar1 & 0x4000) != 0)) ||
       (uVar1 = diag_lamp_status, (uVar1 & 0x800) == 0)) ||
      ((uVar1 = diag_status_word1, (uVar1 & 0x100) != 0 ||
       (uVar1 = eep_flags_fd48, (uVar1 & 1) == 0)))) ||
     ((uVar1 = DAT_00fd2e, (uVar1 & 0x2000) == 0 ||
      ((in_r4 = diag_conditions_ok(), (char)in_r4 == '\0' || (in_r4 = dtc_debounce_2, in_r4 != 0))))
     )) {
    uVar1 = inj_seq_flags;
    inj_seq_flags = uVar1 & 0xfeff;
    return in_r4;
  }
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 | 0x100;
  return 0;
}



//////// inj_seq_enr_monitor @ 136a60  size 114
// callers: 1367da

/* [low/b31] [low/fuel] enrichment-monitor threshold E1DC/E1DD, sets FD44.9 when enrich below it */

void inj_seq_enr_monitor(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar5 = diag_model_load_filt;
  uVar4 = lib_add_u16_s16_sat((uVar5 >> 8) * (ushort)diag_mon_e_e484_scale >> 7,
                              (short)diag_mon_e_threshold_off);
  uVar3 = lib_limit_u8(uVar4);
  diag_mon_e_index = uVar3;
  uVar3 = lib_interp1d_u8_equidistant(0x1b2d,0x5ac3,uVar3);
  diag_mon_e_fuel_target = uVar3;
  bVar1 = fuel_enrich;
  bVar2 = fuel_enrich;
  uVar5 = lib_add_u16_sat((ushort)fuel_corr_e352_default * (ushort)bVar1,
                          (ushort)fuel_corr_e352_default * 0x20 + (ushort)bVar2 * 0x80);
  bVar1 = diag_mon_e_fuel_target;
  if (uVar5 < (ushort)bVar1 * 0x40 + 0x1000) {
    uVar5 = inj_seq_flags;
    inj_seq_flags = uVar5 | 0x200;
  }
  else {
    uVar5 = inj_seq_flags;
    inj_seq_flags = uVar5 & 0xfdff;
  }
  return;
}



//////// inj_seq_phase_task7 @ 136ad2  size 204
// callers: 138802

/* [low/b31] [low/inj] per-cylinder sequencing phase (task7 8ms); E1E1 counter, E4Dx words, FD44
   bits */

ushort inj_seq_phase_task7(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  bVar1 = inj_seq_cyl_ctr;
  uVar4 = (bVar1 + 1) % 6;
  inj_seq_cyl_ctr = (char)uVar4;
  if (((cfg_opt_033d & 1) == 0) || ((cfg_opt_033d & 2) != 0)) {
    if ((cfg_opt_033d & 1) != 0) {
      return uVar4;
    }
    if ((cfg_opt_033d & 2) == 0) {
      return cfg_opt_033d & 0xff02;
    }
    bVar1 = inj_seq_cyl_ctr;
    if (bVar1 != 0) {
      return (ushort)bVar1;
    }
  }
  uVar4 = inj_seq_flags;
  inj_seq_flags = uVar4 & 0xefff;
  if ((cfg_opt_033d & 1) == 0) {
    inj_seq_w_e4de = DAT_10ad66;
    inj_seq_w_e4e0 = DAT_10ad64;
    inj_seq_param = inj_seq_param_a;
  }
  else {
    inj_seq_w_e4de = DAT_10ad62;
    inj_seq_w_e4e0 = DAT_10ad60;
    inj_seq_param = inj_seq_param_b;
  }
  uVar4 = inj_seq_flags;
  if ((uVar4 & 0x800) != 0) {
    os_far_call();
  }
  os_far_call();
  inj_seq_substep1();
  uVar4 = inj_seq_substep2();
  uVar2 = inj_seq_flags;
  if ((uVar2 & 0x1000) != 0) {
    uVar4 = inj_seq_flags;
    if ((uVar4 & 0x800) == 0) {
      uVar4 = inj_seq_w_e4de;
      inj_seq_w_e4dc = uVar4;
    }
    else {
      uVar4 = inj_seq_w_e4e0;
      inj_seq_w_e4dc = uVar4;
    }
    uVar2 = inj_seq_flags;
    uVar3 = inj_seq_flags;
    inj_seq_flags = uVar3 & 0xf7ff | ((uVar2 & 0x800) >> 0xb ^ 1) << 0xb;
  }
  return uVar4;
}



//////// inj_seq_init_a @ 136b9e  size 30
// callers: 12c90c

/* [med/b31] [med/inj] init: set FD44.11, preload E4DC from cal 0x2D62/0x2D66 */

void inj_seq_init_a(void)

{
  ushort uVar1;
  
  uVar1 = inj_seq_flags;
  inj_seq_flags = uVar1 | 0x800;
  if ((cfg_opt_033d & 2) == 0) {
    inj_seq_w_e4dc = DAT_10ad62;
    return;
  }
  inj_seq_w_e4dc = DAT_10ad66;
  return;
}



//////// inj_seq_init_b @ 136bbc  size 6
// callers: 12c9d6

/* [high/b31] [high/inj] init wrapper -> inj_seq_clear_e4d8 (0x136c94) */

void inj_seq_init_b(void)

{
  inj_seq_clear_e4d8();
  return;
}



//////// inj_seq_init_c @ 136bc2  size 6
// callers: 12c8a2

/* [high/b31] [high/inj] init wrapper -> inj_seq_clear_e4d8 (0x136c94) */

void inj_seq_init_c(void)

{
  inj_seq_clear_e4d8();
  return;
}



//////// inj_seq_substep1 @ 136bc8  size 88
// callers: 136ad2

/* [low/b31] [low/inj] E4DA nibble counter/compare vs E1FE/E1FF, FD44.14/.15 */

void inj_seq_substep1(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  
  uVar5 = inj_seq_flags;
  inj_seq_flags = uVar5 & 0xbfff;
  uVar5 = inj_seq_w_e4da;
  uVar5 = uVar5 & 0xf;
  if (0xff < uVar5) {
    uVar5 = 0xff;
  }
  uVar3 = inj_seq_flags;
  if (((uVar3 & 0x2000) == 0) && (cVar1 = diag_mon_sched_done, (char)uVar5 == cVar1)) {
    uVar3 = inj_seq_flags;
    inj_seq_flags = uVar3 | 0x4000;
    uVar3 = inj_seq_w_e4da;
    inj_seq_w_e4da = uVar3 | 1 << uVar5 + 4;
  }
  uVar3 = inj_seq_flags;
  if ((uVar3 & 0x4000) == 0) {
    cVar1 = diag_mon_sched_sel;
    if ((char)uVar5 == cVar1) {
      uVar5 = inj_seq_flags;
      inj_seq_flags = uVar5 & 0x7fff;
    }
    else {
      uVar5 = inj_seq_w_e4da;
      inj_seq_w_e4da = uVar5 & 0xfff0;
      bVar2 = diag_mon_sched_sel;
      sVar4 = inj_seq_w_e4da;
      inj_seq_w_e4da = sVar4 + (ushort)bVar2;
      uVar5 = inj_seq_flags;
      inj_seq_flags = uVar5 | 0x8000;
    }
  }
  return;
}



//////// inj_seq_substep2 @ 136c20  size 116
// callers: 136ad2

/* [low/b31] [low/inj] E1E0 sub-state machine; E4D8/E03F, FD44.12/.13 */

ushort inj_seq_substep2(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  bVar1 = inj_seq_substate;
  uVar3 = (ushort)bVar1;
  if (bVar1 == 0) {
    uVar2 = inj_seq_flags;
    if ((uVar2 & 0x4000) != 0) {
      inj_seq_substate = 1;
      uVar3 = inj_seq_w_e4dc;
      diag_capture_countdown = uVar3;
      uVar2 = inj_seq_flags;
      inj_seq_flags = uVar2 | 0x2000;
      return uVar3;
    }
    uVar2 = inj_seq_flags;
    if ((uVar2 & 0x8000) != 0) {
      inj_seq_substate = 2;
      return 2;
    }
  }
  else if (bVar1 == 1) {
    uVar3 = diag_capture_countdown;
    if (uVar3 == 0) {
      inj_seq_substate = 2;
      uVar3 = inj_seq_w_e4da;
      inj_seq_w_e4da = uVar3 & 0xf;
      bVar1 = inj_seq_param;
      inj_seq_phase = bVar1;
      return (ushort)bVar1;
    }
  }
  else if (bVar1 == 2) {
    bVar1 = inj_seq_phase;
    uVar3 = (ushort)bVar1;
    if (bVar1 == 0) {
      uVar3 = inj_seq_w_e4da;
      uVar3 = uVar3 & 0xf;
      if (uVar3 == 0) {
        uVar2 = inj_seq_flags;
        if ((uVar2 & 0x800) == 0) {
          uVar2 = inj_seq_flags;
          inj_seq_flags = uVar2 | 0x1000;
        }
      }
      else {
        uVar2 = inj_seq_flags;
        if ((uVar2 & 0x800) != 0) {
          uVar2 = inj_seq_flags;
          inj_seq_flags = uVar2 | 0x1000;
        }
      }
      uVar2 = inj_seq_flags;
      inj_seq_flags = uVar2 & 0xdfff;
      inj_seq_substate = 0;
    }
  }
  return uVar3;
}



//////// inj_seq_clear_e4d8 @ 136c94  size 18
// callers: 136bbc 136bc2

/* [high/b31] [high/inj] clear E4D8 when cal 0x33D.0 and FD44.11 set */

byte inj_seq_clear_e4d8(void)

{
  ushort uVar1;
  
  if (((cfg_opt_033d & 1) != 0) && (uVar1 = inj_seq_flags, (uVar1 & 0x800) != 0)) {
    diag_capture_countdown = 0;
  }
  return cfg_opt_033d & 1;
}



//////// fuel_start_reset @ 136ca6  size 58
// callers: 12c9d6

/* [high/b31] [high/fuel] reset start/after-start block (E4E2,E1EA/EB,E1E3,E1E8,E1E5,E1E6,E1F0) */

void fuel_start_reset(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  fuel_start_time_ctr = 0;
  fuel_start_time_div16 = 0;
  fuel_start_time_div32 = 0;
  fuel_start_flags_clear();
  uVar1 = sens_coolant;
  sens_coolant_at_start = uVar1;
  fuel_start_class = 0;
  uVar2 = fuel_start_flags;
  fuel_start_flags = uVar2 & 0xffbf;
  uVar2 = fuel_start_flags;
  fuel_start_flags = uVar2 & 0xffdf;
  ign_afterstart_weight = 0xff;
  fuel_afterstart_w_subctr = 0;
  fuel_fullload_blend = 0;
  fuel_fullload_blend_up_ctr = 0;
  fuel_fullload_blend_dn_ctr = 0;
  fuel_afterstart_idle_air_wt = 0;
  return;
}



//////// ign_afterstart_weight_update @ 136ce0  size 676
// callers: 13866a

/* [med/ignition] after-start blend weight E1E5, per-cyl trim E1E4, start timers */

byte ign_afterstart_weight_update(void)

{
  undefined2 uVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  
  uVar5 = fuel_cut_flags;
  if ((uVar5 & 0x2000) != 0) {
    uVar1 = fuel_start_time_ctr;
    uVar5 = lib_add_u16_sat(uVar1,1);
    fuel_start_time_ctr = uVar5;
    uVar5 = uVar5 >> 4;
    if (0xff < uVar5) {
      uVar5 = 0xff;
    }
    fuel_start_time_div16 = (char)uVar5;
    uVar5 = fuel_start_time_ctr;
    uVar5 = uVar5 >> 5;
    if (0xff < uVar5) {
      uVar5 = 0xff;
    }
    fuel_start_time_div32 = (char)uVar5;
  }
  uVar5 = fuel_start_flags;
  if (((uVar5 & 1) == 0) || ((ign_knk_opts & 0x40) != 0)) {
    ign_cyl_trim = 0;
  }
  else {
    cVar2 = ign_cyl_idx;
    if (cVar2 == '\0') {
      ign_cyl_trim = (undefined1)ign_cyl_trim;
    }
    else if (cVar2 == '\x01') {
      ign_cyl_trim = DAT_109b46;
    }
    else if (cVar2 == '\x02') {
      ign_cyl_trim = DAT_109b47;
    }
    else {
      ign_cyl_trim = ign_cyl_trim._1_1_;
    }
  }
  uVar5 = flags_fd1e;
  if ((uVar5 & 0x4000) == 0) {
    bVar4 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar4) {
      uVar5 = fuel_start_flags;
      if (((((uVar5 & 8) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 0x10) == 0)) &&
          (uVar5 = fuel_start_flags, (uVar5 & 2) == 0)) &&
         (uVar5 = fuel_start_flags, (uVar5 & 0x40) == 0)) {
        cVar2 = fuel_afterstart_w_subctr;
        fuel_afterstart_w_subctr = cVar2 + '\x01';
        cVar2 = fuel_afterstart_w_subctr;
        if (cVar2 == '\x04') {
          fuel_afterstart_w_subctr = 0;
          uVar3 = ign_afterstart_weight;
          uVar3 = lib_sub_u8_floor0(uVar3,ign_afterstart_decay);
          ign_afterstart_weight = uVar3;
        }
      }
      else {
        ign_afterstart_weight = 0xff;
        fuel_afterstart_w_subctr = 0;
      }
    }
    else {
      uVar5 = fuel_start_flags;
      if ((uVar5 & 0x20) == 0) {
        cVar2 = crank_cyl_seg;
        if (cVar2 == '\0') {
          uVar5 = fuel_start_flags;
          if ((((uVar5 & 8) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 0x10) == 0)) &&
             (uVar5 = fuel_start_flags, (uVar5 & 2) == 0)) {
            bVar4 = ign_afterstart_weight;
            if (bVar4 < ign_afterstart_decay) {
              cVar2 = '\0';
            }
            else {
              cVar2 = ign_afterstart_weight;
              cVar2 = cVar2 - ign_afterstart_decay;
            }
            ign_afterstart_weight = cVar2;
          }
          else {
            bVar4 = ign_afterstart_weight;
            uVar5 = (ushort)bVar4 + (ushort)ign_afterstart_recover_step;
            if (0xff < uVar5) {
              uVar5 = 0xff;
            }
            ign_afterstart_weight = (char)uVar5;
          }
        }
      }
      else {
        ign_afterstart_weight = 0;
      }
    }
  }
  else {
    bVar4 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar4) {
      ign_afterstart_weight = 0xff;
      fuel_afterstart_w_subctr = 0;
    }
    else {
      ign_afterstart_weight = 0;
      fuel_afterstart_w_subctr = 0;
    }
  }
  uVar5 = fuel_cut_flags;
  if (((uVar5 & 0x400) == 0) && (uVar5 = fuel_cut_flags, (uVar5 & 0x800) == 0)) {
    uVar5 = fuel_start_flags;
    if ((uVar5 & 0x10) == 0) {
      fuel_fullload_blend_up_ctr = 0;
      cVar2 = fuel_fullload_blend_dn_ctr;
      fuel_fullload_blend_dn_ctr = cVar2 + '\x01';
      cVar2 = fuel_fullload_blend_dn_ctr;
      if (cVar2 == '\x04') {
        uVar3 = fuel_fullload_blend;
        uVar3 = lib_sub_u8_floor0(uVar3,fuel_fullload_blend_step);
        fuel_fullload_blend = uVar3;
        fuel_fullload_blend_dn_ctr = 0;
      }
    }
    else {
      fuel_fullload_blend_dn_ctr = 0;
      cVar2 = fuel_fullload_blend_up_ctr;
      fuel_fullload_blend_up_ctr = cVar2 + '\x01';
      cVar2 = fuel_fullload_blend_up_ctr;
      if (cVar2 == '\x04') {
        uVar3 = fuel_fullload_blend;
        uVar3 = lib_add_u8_sat(uVar3,fuel_fullload_blend_step);
        fuel_fullload_blend = uVar3;
        fuel_fullload_blend_up_ctr = 0;
      }
    }
  }
  else {
    fuel_fullload_blend = 0;
    fuel_fullload_blend_up_ctr = 0;
    fuel_fullload_blend_dn_ctr = 0;
  }
  uVar5 = fuel_cut_flags;
  if ((uVar5 & 0x2000) == 0) {
    fuel_afterstart_idle_spark_wt = 0;
  }
  else {
    uVar5 = fuel_start_flags;
    if ((uVar5 & 0x20) == 0) {
      cVar2 = crank_cyl_seg;
      if (cVar2 == '\0') {
        uVar5 = fuel_start_flags;
        if ((((uVar5 & 8) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 0x10) == 0)) &&
           (uVar5 = fuel_start_flags, (uVar5 & 2) == 0)) {
          bVar4 = fuel_afterstart_idle_spark_wt;
          if (bVar4 < fuel_afterstart_spark_step) {
            cVar2 = '\0';
          }
          else {
            cVar2 = fuel_afterstart_idle_spark_wt;
            cVar2 = cVar2 - fuel_afterstart_spark_step;
          }
          fuel_afterstart_idle_spark_wt = cVar2;
        }
        else {
          bVar4 = fuel_afterstart_idle_spark_wt;
          uVar5 = (ushort)bVar4 + (ushort)fuel_afterstart_spark_step;
          if (0xff < uVar5) {
            uVar5 = 0xff;
          }
          fuel_afterstart_idle_spark_wt = (char)uVar5;
        }
      }
    }
    else {
      fuel_afterstart_idle_spark_wt = 0;
    }
  }
  uVar5 = flags_fd1e;
  if ((uVar5 & 0x4000) == 0) {
    bVar4 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar4) {
      uVar5 = fuel_start_flags;
      if ((((uVar5 & 8) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 0x10) == 0)) &&
         (uVar5 = fuel_start_flags, (uVar5 & 2) == 0)) {
        bVar4 = crank_cyl_seg;
        if (bVar4 == 0) {
          uVar3 = fuel_afterstart_idle_air_wt;
          bVar4 = lib_sub_u8_floor0(uVar3,fuel_afterstart_air_dn_step);
          fuel_afterstart_idle_air_wt = bVar4;
        }
      }
      else {
        fuel_afterstart_idle_air_wt = 0xff;
      }
    }
    else {
      uVar5 = fuel_start_flags;
      if ((uVar5 & 0x20) == 0) {
        uVar5 = fuel_start_flags;
        if ((((uVar5 & 8) == 0) && (uVar5 = fuel_start_flags, (uVar5 & 0x10) == 0)) &&
           (uVar5 = fuel_start_flags, (uVar5 & 2) == 0)) {
          bVar4 = crank_cyl_seg;
          if (bVar4 == 0) {
            uVar3 = fuel_afterstart_idle_air_wt;
            bVar4 = lib_sub_u8_floor0(uVar3,fuel_afterstart_air_dn_step);
            fuel_afterstart_idle_air_wt = bVar4;
          }
        }
        else {
          bVar4 = crank_cyl_seg;
          if (bVar4 == 0) {
            uVar3 = fuel_afterstart_idle_air_wt;
            bVar4 = lib_add_u8_sat(uVar3,fuel_afterstart_air_up_step);
            fuel_afterstart_idle_air_wt = bVar4;
          }
        }
      }
      else {
        fuel_afterstart_idle_air_wt = 0;
      }
    }
  }
  else {
    bVar4 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar4) {
      fuel_afterstart_idle_air_wt = 0xff;
    }
    else {
      fuel_afterstart_idle_air_wt = 0;
    }
  }
  return bVar4;
}



//////// fuel_start_classify @ 136f84  size 396
// callers: 1389e6

/* [med/b31] [med/fuel] classify start into code E1E8 vs coolant-start curves; FD46 class bits */

void fuel_start_classify(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar4 = DAT_00fd90;
  if ((uVar4 & 0x800) != 0) {
    fuel_start_time_ctr = 0xffff;
    fuel_start_time_div16 = 0xff;
    fuel_start_time_div32 = 0xff;
  }
  uVar4 = diag_flags_fd74;
  if (((uVar4 & 8) == 0) || (uVar4 = fuel_start_time_ctr, uVar4 <= fuel_start_time_limit)) {
    uVar4 = fuel_cut_flags;
    if ((uVar4 & 0x2000) == 0) {
      fuel_start_class = 0;
      fuel_start_time_ctr = 0;
      fuel_start_time_div16 = 0;
      fuel_start_time_div32 = 0;
      uVar2 = sens_coolant;
      sens_coolant_at_start = uVar2;
      fuel_start_flags_clear();
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 | 0x40;
    }
    else {
      bVar1 = sens_coolant_at_start;
      uVar4 = (ushort)bVar1 * 2 - 0x40;
      if ((short)uVar4 < 0x100) {
        if ((short)uVar4 < 0) {
          uVar4 = 0;
        }
      }
      else {
        uVar4 = 0xff;
      }
      coolant_at_start_rescaled = (char)uVar4;
      lib_axis_search_u8_noint(0x5ae5,uVar4 & 0xff);
      uVar5 = lib_table_u16_at_index(0x2df0);
      uVar4 = fuel_start_time_ctr;
      uVar3 = fuel_start_time_ctr;
      if (uVar5 == uVar3 || uVar5 < uVar4) {
        uVar2 = coolant_at_start_rescaled;
        lib_axis_search_u8_noint(0x5ae5,uVar2);
        uVar5 = lib_table_u16_at_index(0x2d68);
        uVar4 = fuel_start_time_ctr;
        uVar3 = fuel_start_time_ctr;
        if (uVar5 == uVar3 || uVar5 < uVar4) {
          uVar2 = coolant_at_start_rescaled;
          lib_axis_search_u8_noint(0x5ae5,uVar2);
          uVar5 = lib_table_u16_at_index(0x2d8a);
          uVar4 = fuel_start_time_ctr;
          uVar3 = fuel_start_time_ctr;
          if (uVar5 == uVar3 || uVar5 < uVar4) {
            uVar2 = coolant_at_start_rescaled;
            lib_axis_search_u8_noint(0x5ae5,uVar2);
            uVar5 = lib_table_u16_at_index(0x2dac);
            uVar4 = fuel_start_time_ctr;
            uVar3 = fuel_start_time_ctr;
            if (uVar5 == uVar3 || uVar5 < uVar4) {
              uVar2 = sens_coolant_at_start;
              lib_axis_search_u8_noint(0x5ae5,uVar2);
              uVar5 = lib_table_u16_at_index(0x2dce);
              uVar4 = fuel_start_time_ctr;
              uVar3 = fuel_start_time_ctr;
              if (uVar5 == uVar3 || uVar5 < uVar4) {
                fuel_start_class = 0x60;
                fuel_start_flags_clear();
              }
              else {
                fuel_start_class = 0x50;
                fuel_start_flags_clear();
                uVar4 = fuel_start_flags;
                fuel_start_flags = uVar4 | 4;
              }
            }
            else {
              uVar4 = immo_status_word;
              if ((uVar4 & 0x80) == 0) {
                uVar4 = fuel_start_flags;
                fuel_start_flags = uVar4 & 0xfffe;
              }
              else {
                fuel_start_class = 0x40;
                fuel_start_flags_clear();
                uVar4 = fuel_start_flags;
                fuel_start_flags = uVar4 | 2;
                bVar1 = eng_speed_rpm32;
                if ((((fuel_start_cond_rpm_lo < bVar1) && (bVar1 < fuel_start_cond_rpm_hi)) &&
                    (bVar1 = sens_map, fuel_start_cond_map_lo < bVar1)) &&
                   (bVar1 = sens_map, bVar1 < fuel_start_cond_map_hi)) {
                  uVar4 = fuel_start_flags;
                  fuel_start_flags = uVar4 | 1;
                }
              }
            }
          }
          else {
            fuel_start_class = 0x30;
            fuel_start_flags_clear();
            uVar4 = fuel_start_flags;
            fuel_start_flags = uVar4 | 0x10;
          }
        }
        else {
          fuel_start_class = 0x20;
          fuel_start_flags_clear();
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 | 8;
        }
      }
      else {
        fuel_start_class = 0x10;
        fuel_start_flags_clear();
        uVar4 = fuel_start_flags;
        fuel_start_flags = uVar4 | 0x20;
      }
    }
  }
  else {
    fuel_start_class = 0x60;
    fuel_start_flags_clear();
  }
  return;
}



//////// fuel_afterstart_idle_air @ 137110  size 464
// callers: 12d574

/* [med/b31] [med/fuel] after-start idle air term = curve[coolant/time] x E1F0 */

short fuel_afterstart_idle_air(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd24;
  if ((uVar3 & 4) == 0) {
    uVar3 = fuel_start_flags;
    if (((uVar3 & 0x10) != 0) && (uVar3 = immo_status_word, (uVar3 & 0x80) == 0)) {
      if ((fuel_options & 0x80) == 0) {
        uVar2 = sens_coolant;
        uVar3 = lib_interp1d_u8_equidistant(0x1bae,0x5ac3,uVar2);
        bVar1 = fuel_afterstart_idle_air_wt;
        return (uVar3 & 0xff) * (ushort)bVar1;
      }
      bVar1 = sens_coolant_at_start;
      if (ign_afterstart_ect_thr < bVar1) {
        uVar2 = fuel_start_time_div16;
        uVar3 = lib_interp1d_u8_equidistant(0x1bbf,0x5ac3,uVar2);
        bVar1 = fuel_afterstart_idle_air_wt;
        return (uVar3 & 0xff) * (ushort)bVar1;
      }
      uVar2 = fuel_start_time_div32;
      uVar3 = lib_interp1d_u8_equidistant(0x1bd0,0x5ac3,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    if ((fuel_options & 0x80) == 0) {
      uVar2 = sens_coolant;
      uVar3 = lib_interp1d_u8_equidistant(0x1b48,0x5ac3,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      uVar2 = fuel_start_time_div16;
      uVar3 = lib_interp1d_u8_equidistant(0x1b59,0x5ac3,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    uVar2 = fuel_start_time_div32;
    uVar3 = lib_interp1d_u8_equidistant(0x1b6a,0x5ac3,uVar2);
    bVar1 = fuel_afterstart_idle_air_wt;
    return (uVar3 & 0xff) * (ushort)bVar1;
  }
  uVar3 = fuel_start_flags;
  if (((uVar3 & 0x10) != 0) && (uVar3 = immo_status_word, (uVar3 & 0x80) == 0)) {
    if ((fuel_options & 0x80) == 0) {
      uVar2 = sens_coolant;
      uVar3 = lib_interp1d_u8_equidistant(0x1be1,0x5ac3,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      uVar2 = fuel_start_time_div16;
      uVar3 = lib_interp1d_u8_equidistant(0x1bf2,0x5ac3,uVar2);
      bVar1 = fuel_afterstart_idle_air_wt;
      return (uVar3 & 0xff) * (ushort)bVar1;
    }
    uVar2 = fuel_start_time_div32;
    uVar3 = lib_interp1d_u8_equidistant(0x1c03,0x5ac3,uVar2);
    bVar1 = fuel_afterstart_idle_air_wt;
    return (uVar3 & 0xff) * (ushort)bVar1;
  }
  if ((fuel_options & 0x80) == 0) {
    uVar2 = sens_coolant;
    uVar3 = lib_interp1d_u8_equidistant(0x1b7b,0x5ac3,uVar2);
    bVar1 = fuel_afterstart_idle_air_wt;
    return (uVar3 & 0xff) * (ushort)bVar1;
  }
  bVar1 = sens_coolant_at_start;
  if (ign_afterstart_ect_thr < bVar1) {
    uVar2 = fuel_start_time_div16;
    uVar3 = lib_interp1d_u8_equidistant(0x1b8c,0x5ac3,uVar2);
    bVar1 = fuel_afterstart_idle_air_wt;
    return (uVar3 & 0xff) * (ushort)bVar1;
  }
  uVar2 = fuel_start_time_div32;
  uVar3 = lib_interp1d_u8_equidistant(0x1b9d,0x5ac3,uVar2);
  bVar1 = fuel_afterstart_idle_air_wt;
  return (uVar3 & 0xff) * (ushort)bVar1;
}



//////// fuel_afterstart_idle_spark @ 1372e0  size 170
// callers: 12e5dc

/* [med/b31] [med/fuel] after-start idle spark term = curve x (E1EC+1)>>8 */

ushort fuel_afterstart_idle_spark(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  ushort in_r4;
  ushort uVar4;
  
  cVar3 = fuel_afterstart_idle_spark_wt;
  if (cVar3 == '\0') {
    return in_r4 & 0xff00;
  }
  uVar4 = DAT_00fd24;
  if ((uVar4 & 4) == 0) {
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      uVar2 = fuel_start_time_div16;
      uVar4 = lib_interp1d_u8_equidistant(0x1c64,0x5ac3,uVar2);
      bVar1 = fuel_afterstart_idle_spark_wt;
      return (uVar4 & 0xff) * (bVar1 + 1) >> 8;
    }
    uVar2 = fuel_start_time_div32;
    uVar4 = lib_interp1d_u8_equidistant(0x1c86,0x5ac3,uVar2);
    bVar1 = fuel_afterstart_idle_spark_wt;
    return (uVar4 & 0xff) * (bVar1 + 1) >> 8;
  }
  bVar1 = sens_coolant_at_start;
  if (ign_afterstart_ect_thr < bVar1) {
    uVar2 = fuel_start_time_div16;
    uVar4 = lib_interp1d_u8_equidistant(0x1c75,0x5ac3,uVar2);
    bVar1 = fuel_afterstart_idle_spark_wt;
    return (uVar4 & 0xff) * (bVar1 + 1) >> 8;
  }
  uVar2 = fuel_start_time_div32;
  uVar4 = lib_interp1d_u8_equidistant(0x1c97,0x5ac3,uVar2);
  bVar1 = fuel_afterstart_idle_spark_wt;
  return (uVar4 & 0xff) * (bVar1 + 1) >> 8;
}



//////// fuel_afterstart_idle_term @ 13738a  size 232
// callers: 12e35a

/* [med/b31] [med/fuel] after-start idle fuel/target term by FD46 class and fuel_options.7 */

undefined1 fuel_afterstart_idle_term(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = DAT_00fd24;
  if ((uVar2 & 4) == 0) {
    uVar2 = fuel_start_flags;
    if ((uVar2 & 0x20) != 0) {
      return DAT_109c5e;
    }
    uVar2 = fuel_start_flags;
    if ((((uVar2 & 8) == 0) && (uVar2 = fuel_start_flags, (uVar2 & 0x10) == 0)) &&
       (uVar2 = fuel_start_flags, (uVar2 & 2) == 0)) {
      uVar2 = fuel_start_flags;
      if ((uVar2 & 4) == 0) {
        return 0;
      }
      bVar1 = sens_coolant_at_start;
      if (ign_afterstart_ect_thr < bVar1) {
        return DAT_109c16;
      }
      return DAT_109c3a;
    }
    if ((fuel_options & 0x80) == 0) {
      return DAT_109c14;
    }
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      uVar3 = fuel_start_time_div16;
      uVar3 = lib_interp1d_u8_equidistant(0x1c18,0x5ac3,uVar3);
      return uVar3;
    }
    uVar3 = fuel_start_time_div32;
    uVar3 = lib_interp1d_u8_equidistant(0x1c3c,0x5ac3,uVar3);
    return uVar3;
  }
  uVar2 = fuel_start_flags;
  if ((uVar2 & 0x20) != 0) {
    return DAT_109c5f;
  }
  uVar2 = fuel_start_flags;
  if ((((uVar2 & 8) == 0) && (uVar2 = fuel_start_flags, (uVar2 & 0x10) == 0)) &&
     (uVar2 = fuel_start_flags, (uVar2 & 2) == 0)) {
    uVar2 = fuel_start_flags;
    if ((uVar2 & 4) == 0) {
      return 0;
    }
    bVar1 = sens_coolant_at_start;
    if (ign_afterstart_ect_thr < bVar1) {
      return DAT_109c17;
    }
    return DAT_109c3b;
  }
  if ((fuel_options & 0x80) == 0) {
    return DAT_109c15;
  }
  bVar1 = sens_coolant_at_start;
  if (ign_afterstart_ect_thr < bVar1) {
    uVar3 = fuel_start_time_div16;
    uVar3 = lib_interp1d_u8_equidistant(0x1c29,0x5ac3,uVar3);
    return uVar3;
  }
  uVar3 = fuel_start_time_div32;
  uVar3 = lib_interp1d_u8_equidistant(0x1c4d,0x5ac3,uVar3);
  return uVar3;
}



//////// fuel_start_flags_clear @ 137472  size 16
// callers: 136f84 136ca6

/* [high/b31] [high/fuel] clear FD46 start-class bits 0..6 */

void fuel_start_flags_clear(void)

{
  ushort uVar1;
  
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xffbf;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfff7;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xffef;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfffd;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfffe;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfffb;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xffdf;
  return;
}



//////// cool_sm_init_a @ 137482  size 6
// callers: 12c7c0

/* [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) */

void cool_sm_init_a(void)

{
  cool_sm_reset();
  return;
}



//////// cool_sm_init_b @ 137488  size 6
// callers: 12c8a2

/* [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) */

void cool_sm_init_b(void)

{
  cool_sm_reset();
  return;
}



//////// cool_sm_init_c @ 13748e  size 6
// callers: 12c90c

/* [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) */

void cool_sm_init_c(void)

{
  cool_sm_reset();
  return;
}



//////// cool_sm_init_d @ 137494  size 6
// callers: 12c9d6

/* [high/b31] [high/out] init wrapper -> cool_sm_reset (0x137776) */

void cool_sm_init_d(void)

{
  cool_sm_reset();
  return;
}



//////// cool_sm_clear_fdd4_12 @ 13749a  size 4
// callers: 1382c8

/* [high/b31] [high/out] clear FDD4.12 request bit */

void cool_sm_clear_fdd4_12(void)

{
  ushort uVar1;
  
  uVar1 = dtc_ff_control_word;
  dtc_ff_control_word = uVar1 & 0xefff;
  return;
}



//////// cool_output_ramp_sm @ 13749e  size 698
// callers: 1388cc

/* [med/b31] [med/out] 16ms coolant-input/output-ramp SM; P2.8 debounce, E4E4 duty, E1F2 ramp */

ushort cool_output_ramp_sm(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  undefined1 uVar8;
  ushort uVar9;
  
  uVar5 = io_p2_debounced;
  uVar9 = eng_throttle_flags;
  eng_throttle_flags = uVar9 & 0xfff7 | ((uVar5 & 0x100) >> 8) << 3;
  bVar2 = sens_coolant;
  if (bVar2 < cool_sm_coolant_thr) {
    uVar9 = fuel_start_flags;
    fuel_start_flags = uVar9 & 0xff7f;
  }
  else {
    uVar5 = eng_throttle_flags;
    uVar9 = fuel_start_flags;
    fuel_start_flags = uVar9 & 0xff7f | ((uVar5 & 8) >> 3) << 7;
  }
  uVar9 = fuel_start_flags;
  if ((uVar9 & 0x80) == 0) {
    uVar9 = fuel_start_flags;
    if ((uVar9 & 0x100) == 0) {
      cool_in_code = 3;
    }
    else {
      cool_in_code = 2;
    }
  }
  else {
    uVar9 = fuel_start_flags;
    if ((uVar9 & 0x100) == 0) {
      cool_in_code = 0;
    }
    else {
      cool_in_code = 1;
    }
  }
  uVar9 = fuel_start_flags;
  uVar5 = fuel_start_flags;
  fuel_start_flags = uVar5 & 0xfeff | ((uVar9 & 0x80) >> 7) << 8;
  sVar4 = cool_in_code;
  if (sVar4 == 0) {
    cVar1 = cool_timer3;
    if (cVar1 == '\0') {
      cool_timer2 = DAT_109cb5;
      uVar9 = fuel_enrich_flags;
      if ((uVar9 & 0x8000) == 0) {
        cool_out_duty = (ushort)DAT_109caf << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109cb2 << 6;
      }
    }
    else {
      cool_timer3 = 0;
      uVar9 = fuel_enrich_flags;
      if ((uVar9 & 0x8000) == 0) {
        cool_out_duty = (ushort)DAT_109cb0 << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109cb3 << 6;
      }
    }
    uVar9 = DAT_00fd24;
    if ((uVar9 & 4) == 0) {
      idle_up_p28_input = DAT_109caa;
    }
    else {
      idle_up_p28_input = DAT_109cab;
    }
  }
  else if (sVar4 == 1) {
    cVar1 = cool_timer2;
    if (cVar1 == '\0') {
      uVar9 = fuel_enrich_flags;
      if ((uVar9 & 0x8000) == 0) {
        cool_out_duty = (ushort)DAT_109cb0 << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109cb3 << 6;
      }
    }
    else {
      uVar9 = fuel_enrich_flags;
      if ((uVar9 & 0x8000) == 0) {
        cool_out_duty = (ushort)DAT_109caf << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109cb2 << 6;
      }
    }
    uVar9 = DAT_00fd24;
    if ((uVar9 & 4) == 0) {
      idle_up_p28_input = DAT_109caa;
    }
    else {
      idle_up_p28_input = DAT_109cab;
    }
  }
  else if (sVar4 == 3) {
    cVar1 = cool_timer3;
    if (cVar1 == '\0') {
      cool_out_duty = 0;
    }
    else {
      uVar9 = fuel_enrich_flags;
      if ((uVar9 & 0x8000) == 0) {
        cool_out_duty = (ushort)DAT_109cb1 << 6;
      }
      else {
        cool_out_duty = (ushort)DAT_109cb4 << 6;
      }
    }
    cVar1 = DAT_00e018;
    if ((cVar1 == '\0') && (cVar1 = idle_up_p28_input, cVar1 != '\0')) {
      uVar8 = lib_sub_u8_floor0(cVar1,DAT_109cac);
      idle_up_p28_input = uVar8;
      DAT_00e018 = DAT_109cae;
    }
  }
  else if (sVar4 == 2) {
    cVar1 = cool_timer2;
    if (cVar1 != '\0') {
      cool_timer2 = 0;
    }
    cool_timer3 = DAT_109cb6;
    uVar9 = fuel_enrich_flags;
    if ((uVar9 & 0x8000) == 0) {
      cool_out_duty = (ushort)DAT_109cb1 << 6;
    }
    else {
      cool_out_duty = (ushort)DAT_109cb4 << 6;
    }
    DAT_00e018 = DAT_109cad;
  }
  cVar1 = cool_timer3;
  if (cVar1 != '\0') {
    cool_timer3 = cVar1 + -1;
  }
  cVar1 = cool_timer2;
  if (cVar1 != '\0') {
    cool_timer2 = cVar1 + -1;
  }
  cVar1 = idle_up_p28_input;
  if (cVar1 != '\0') {
    uVar8 = sens_coolant;
    uVar8 = lib_interp1d_u8_equidistant(0x1cb8,0x5ac2,uVar8);
    cool_target = uVar8;
  }
  sVar4 = cool_ramp_state;
  if (sVar4 == 0) {
    cVar1 = idle_up_p28_input;
    if (cVar1 != '\0') {
      cVar1 = cool_target;
      if (cVar1 == '\0') {
        cool_ramp_state = 2;
      }
      else {
        cool_ramp_state = 1;
        cool_ramp_tick = 0;
      }
    }
  }
  else if (sVar4 == 1) {
    cVar1 = idle_up_p28_input;
    if (cVar1 == '\0') {
      cool_ramp_state = 3;
      cool_ramp_tick = 0;
    }
    else {
      bVar2 = idle_p28_load_comp;
      bVar3 = cool_target;
      if (bVar3 <= bVar2) {
        cool_ramp_state = 2;
      }
    }
  }
  else if (sVar4 == 2) {
    cVar1 = idle_up_p28_input;
    if (cVar1 == '\0') {
      cVar1 = idle_p28_load_comp;
      if (cVar1 == '\0') {
        cool_ramp_state = 0;
      }
      else {
        cool_ramp_state = 3;
        cool_ramp_tick = 0;
      }
    }
  }
  else if (sVar4 == 3) {
    cVar1 = idle_up_p28_input;
    if (cVar1 == '\0') {
      cVar1 = idle_p28_load_comp;
      if (cVar1 == '\0') {
        cool_ramp_state = 0;
      }
    }
    else {
      cool_ramp_state = 1;
      cool_ramp_tick = 0;
    }
  }
  uVar9 = cool_ramp_state;
  if (uVar9 == 1) {
    cVar1 = cool_ramp_tick;
    if (cVar1 != '\0') {
      cool_ramp_tick = cVar1 + -1;
    }
    bVar2 = cool_ramp_tick;
    uVar9 = (ushort)bVar2;
    if (bVar2 == 0) {
      cVar1 = idle_p28_load_comp;
      idle_p28_load_comp = cVar1 + '\x01';
      cool_ramp_tick = cool_ramp_tick_reload;
    }
  }
  else if (uVar9 == 2) {
    bVar2 = cool_target;
    uVar9 = (ushort)bVar2;
    idle_p28_load_comp = bVar2;
  }
  else if (uVar9 == 3) {
    cVar1 = cool_ramp_tick;
    if (cVar1 != '\0') {
      cool_ramp_tick = cVar1 + -1;
    }
    bVar2 = cool_ramp_tick;
    uVar9 = (ushort)bVar2;
    if (bVar2 == 0) {
      cVar1 = idle_p28_load_comp;
      idle_p28_load_comp = cVar1 + -1;
      cool_ramp_tick = cool_ramp_tick_reload;
    }
  }
  uVar5 = eng_throttle_flags;
  if ((uVar5 & 8) != 0) {
    uVar5 = dtc_ff_control_word;
    dtc_ff_control_word = uVar5 | 0x1000;
  }
  uVar6 = status_fd7a;
  uVar7 = dtc_ff_control_word;
  uVar5 = status_fd7a;
  status_fd7a = uVar5 & 0xfff7 | ((uVar7 & 0x1000) >> 0xc) << 3;
  return uVar9;
}



//////// lib_cyl_portmask_const @ 137758  size 30
// callers: 

/* [low/b31] [low/lib] returns 0xFD (idx 0/1) or 0xFB (else); unreferenced dead code */

undefined2 lib_cyl_portmask_const(char param_1)

{
  if (param_1 == '\0') {
    return 0xfd;
  }
  if (param_1 == '\x01') {
    return 0xfd;
  }
  return 0xfb;
}



//////// cool_sm_reset @ 137776  size 22
// callers: 13748e 137482 137494 137488

/* [high/b31] [high/out] reset cool_output_ramp_sm (E1F1,E4E4,E1F2,E4E8,FD46.7/.8) */

void cool_sm_reset(void)

{
  ushort uVar1;
  
  idle_up_p28_input = 0;
  cool_out_duty = 0;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xff7f;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xfeff;
  idle_p28_load_comp = 0;
  cool_ramp_state = 0;
  return;
}



//////// restart_coolant_capture_deferred @ 13778c  size 16
// callers: 12c90c

/* [high/b31] [high/fuel] deferred restart-coolant capture E6BE when FD46.12 */

void restart_coolant_capture_deferred(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = fuel_start_flags;
  if ((uVar2 & 0x1000) != 0) {
    uVar1 = sens_coolant;
    sens_coolant_at_restart = uVar1;
    uVar2 = fuel_start_flags;
    fuel_start_flags = uVar2 & 0xefff;
  }
  return;
}



//////// restart_counter_init @ 13779c  size 16
// callers: 12c8a2

/* [med/b31] [med/fuel] one-shot power-cycle counter bump; FD46.11/.13 */

void restart_counter_init(void)

{
  ushort uVar1;
  
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xdfff;
  uVar1 = fuel_start_flags;
  if ((uVar1 & 0x800) == 0) {
    diag_event_counter_bump(0);
    uVar1 = fuel_start_flags;
    fuel_start_flags = uVar1 | 0x800;
  }
  return;
}



//////// restart_mode_select @ 1377ac  size 12
// callers: 12c9cc

/* [med/b31] [high/fuel] set FDD4.14 (first start) or FD46.13 (restart) from FD46.10 */

void restart_mode_select(void)

{
  ushort uVar1;
  
  uVar1 = fuel_start_flags;
  if ((uVar1 & 0x400) == 0) {
    uVar1 = dtc_ff_control_word;
    dtc_ff_control_word = uVar1 | 0x4000;
    return;
  }
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 | 0x2000;
  return;
}



//////// restart_factor_arm @ 1377b8  size 20
// callers: 12c9d6

/* [med/b31] [med/fuel] arm restart factor; clear FD46.10, run fuel_restart_factor, E1FA=cal 0x1CC4
    */

void restart_factor_arm(void)

{
  ushort uVar1;
  
  uVar1 = fuel_start_flags;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = fuel_start_flags;
    fuel_start_flags = uVar1 & 0xfbff;
    fuel_restart_factor();
  }
  restart_fuel_tick = restart_tick_reload_dflt;
  return;
}



//////// restart_state_reset @ 1377cc  size 34
// callers: 1382c8

/* [high/b31] [high/fuel] reset restart state; E6BF/E6C0=0xFF, capture E6BE or request deferred */

void restart_state_reset(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = dtc_ff_control_word;
  dtc_ff_control_word = uVar2 & 0xbfff;
  uVar2 = dtc_ff_control_word;
  dtc_ff_control_word = uVar2 & 0xdfff;
  restart_fuel_counter = 0xff;
  restart_fuel_base = 0xff;
  uVar2 = eep_flags_fd48;
  if (((uVar2 & 4) == 0) && (uVar2 = eep_status_flags, (uVar2 & 0x2000) == 0)) {
    uVar1 = sens_coolant;
    sens_coolant_at_restart = uVar1;
    return;
  }
  uVar2 = fuel_start_flags;
  fuel_start_flags = uVar2 | 0x1000;
  return;
}



//////// restart_fuel_decay_tdc @ 1377ee  size 110
// callers: 13866a

/* [med/b31] [med/fuel] per-TDC restart-fuel E1FB decay via curve 0x1CC6 */

void restart_fuel_decay_tdc(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  short sVar4;
  
  uVar2 = eng_throttle_flags;
  if ((uVar2 & 0x80) != 0) {
    uVar2 = flags_fd1e;
    if ((uVar2 & 0x4000) == 0) {
      uVar2 = dtc_ff_control_word;
      dtc_ff_control_word = uVar2 & 0xbfff;
      bVar1 = restart_fuel_counter;
      if (bVar1 < 0x81) {
        uVar3 = restart_tick_reload_lo;
      }
      else {
        uVar3 = restart_tick_reload_hi;
      }
      restart_counter_tick(uVar3);
      uVar2 = dtc_ff_control_word;
      if ((((uVar2 & 0x2000) == 0) || (uVar2 = DAT_00fd90, (uVar2 & 0x800) != 0)) ||
         (bVar1 = sens_coolant, restart_coolant_limit < bVar1)) {
        restart_fuel_value = 0xff;
        uVar2 = dtc_ff_control_word;
        dtc_ff_control_word = uVar2 & 0xdfff;
        return;
      }
      uVar3 = restart_fuel_counter;
      sVar4 = lib_interp1d_u8_equidistant((short)&fuel_restart_factor_curve,0x5ac2,uVar3);
      uVar3 = restart_fuel_base;
      uVar3 = lib_lerp_u16(uVar3,0xff,sVar4 << 8);
      restart_fuel_value = uVar3;
      return;
    }
    restart_fuel_tick = restart_tick_reload_lo;
  }
  return;
}



//////// restart_fuel_manage_slow @ 13785c  size 70
// callers: 138a34

/* [med/b31] [med/fuel] 256ms restart-fuel manager, immo gated */

void restart_fuel_manage_slow(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = immo_status_word;
  if ((uVar3 & 0x8000) == 0) {
    uVar3 = fuel_start_flags;
    if ((uVar3 & 0x2000) == 0) {
      fuel_restart_factor();
    }
    else {
      restart_counter_tick(restart_tick_reload_dflt);
    }
    uVar3 = eng_throttle_flags;
    if (((uVar3 & 0x80) == 0) &&
       (((bVar2 = restart_fuel_counter, restart_counter_end < bVar2 ||
         (uVar3 = dtc_ff_control_word, (uVar3 & 0x2000) == 0)) &&
        (uVar3 = fuel_start_flags, (uVar3 & 0x800) != 0)))) {
      diag_event_counter_bump(1);
      uVar3 = fuel_start_flags;
      fuel_start_flags = uVar3 & 0xf7ff;
      return;
    }
  }
  else {
    uVar3 = fuel_start_flags;
    fuel_start_flags = uVar3 & 0xdfff;
    uVar3 = fuel_start_flags;
    if ((uVar3 & 0x400) == 0) {
      uVar1 = sens_coolant;
      sens_coolant_at_restart = uVar1;
    }
  }
  return;
}



//////// restart_fuel_update_4ms @ 1378a2  size 212
// callers: 138780

/* [med/b31] [med/fuel] 4ms restart enrichment E1FB from coolant curve 0x1CD4 + lerp */

void restart_fuel_update_4ms(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  
  uVar4 = flags_fd1e;
  if ((uVar4 & 0x4000) == 0) {
    uVar4 = fuel_start_flags;
    fuel_start_flags = uVar4 & 0xfbff;
  }
  else {
    uVar4 = immo_status_word;
    if (((uVar4 & 0x8000) == 0) || (uVar4 = inj_prime_flags, (uVar4 & 0x400) == 0)) {
      uVar4 = fuel_start_flags;
      if ((((uVar4 & 0x2000) != 0) && (uVar4 = inj_prime_flags, (uVar4 & 0x400) != 0)) &&
         ((uVar4 = DAT_00fd90, (uVar4 & 0x800) != 0 ||
          (bVar2 = sens_coolant, restart_coolant_limit < bVar2)))) {
        uVar4 = dtc_ff_control_word;
        dtc_ff_control_word = uVar4 & 0xdfff;
        restart_fuel_value = 0xff;
      }
    }
    else {
      uVar4 = fuel_start_flags;
      if ((uVar4 & 0x400) == 0) {
        uVar3 = sens_coolant;
        uVar4 = lib_sub_u8_floor0(uVar3,0x20);
        uVar4 = (uVar4 & 0xff) * 2;
        if (0xff < uVar4) {
          uVar4 = 0xff;
        }
        uVar3 = lib_interp1d_u8_equidistant(0x1cd4,0x5ac2,uVar4 & 0xff);
        uVar4 = dtc_ff_control_word;
        if ((uVar4 & 0x2000) == 0) {
          uVar3 = lib_lerp_u16(0xff,uVar3,(ushort)restart_lerp_f1 << 8);
          restart_fuel_value = uVar3;
        }
        else {
          uVar1 = restart_fuel_value;
          uVar3 = lib_lerp_u16(uVar1,uVar3,(ushort)restart_lerp_f2 << 8);
          restart_fuel_value = uVar3;
        }
        uVar4 = DAT_00fd90;
        if ((uVar4 & 0x800) == 0) {
          uVar4 = dtc_ff_control_word;
          dtc_ff_control_word = uVar4 | 0x2000;
        }
        else {
          uVar4 = dtc_ff_control_word;
          dtc_ff_control_word = uVar4 & 0xdfff;
          restart_fuel_value = 0xff;
        }
        uVar3 = restart_fuel_value;
        restart_fuel_base = uVar3;
        restart_fuel_counter = 0;
        uVar4 = ff_capture_flags;
        if ((uVar4 & 0x100) == 0) {
          uVar4 = dtc_ff_control_word;
          dtc_ff_control_word = uVar4 & 0xbfff;
        }
        uVar4 = fuel_start_flags;
        fuel_start_flags = uVar4 | 0x400;
      }
      else {
        uVar4 = DAT_00fd90;
        if (((uVar4 & 0x800) != 0) || (bVar2 = sens_coolant, restart_coolant_limit < bVar2)) {
          uVar4 = dtc_ff_control_word;
          dtc_ff_control_word = uVar4 & 0xdfff;
          restart_fuel_value = 0xff;
        }
      }
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 & 0xdfff;
    }
  }
  return;
}



//////// restart_counter_tick @ 137976  size 38
// callers: 13799c 1377ee 13785c

/* [high/b31] [high/fuel] tick: reload E1FA and bump E6BF by 1+param, else decrement */

char restart_counter_tick(undefined2 param_1)

{
  char cVar1;
  undefined1 uVar2;
  char cVar3;
  
  cVar3 = restart_fuel_tick;
  if (cVar3 == '\0') {
    restart_fuel_tick = (char)param_1;
    uVar2 = restart_fuel_counter;
    cVar3 = lib_add_u8_sat(uVar2,1,param_1);
    restart_fuel_counter = cVar3;
  }
  else {
    cVar1 = restart_fuel_tick;
    restart_fuel_tick = cVar1 + -1;
  }
  return cVar3;
}



//////// fuel_restart_factor @ 13799c  size 158
// callers: 13785c 1377b8

/* [low/fuel] hot-restart start fuel factor E1F9 (curve 0x1CC6) */

void fuel_restart_factor(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  short sVar5;
  
  bVar2 = sens_coolant_at_restart;
  bVar1 = sens_coolant;
  if ((short)((ushort)bVar2 - (ushort)restart_coolant_win_lo) <= (short)(ushort)bVar1) {
    bVar2 = sens_coolant_at_restart;
    bVar1 = sens_coolant;
    if ((ushort)bVar1 <= (ushort)bVar2 + (ushort)restart_coolant_win_hi) {
      uVar3 = fuel_start_flags;
      fuel_start_flags = uVar3 | 0x200;
      goto LAB_1379c6;
    }
  }
  uVar3 = fuel_start_flags;
  fuel_start_flags = uVar3 & 0xfdff;
LAB_1379c6:
  restart_counter_tick(restart_tick_reload_dflt);
  uVar3 = DAT_00fd90;
  if ((((uVar3 & 0x800) != 0) || (uVar3 = fuel_start_flags, (uVar3 & 0x200) == 0)) ||
     (bVar1 = sens_coolant, restart_coolant_limit < bVar1)) {
    uVar3 = dtc_ff_control_word;
    dtc_ff_control_word = uVar3 & 0xdfff;
    uVar3 = dtc_ff_control_word;
    dtc_ff_control_word = uVar3 & 0xbfff;
  }
  uVar3 = dtc_ff_control_word;
  if ((uVar3 & 0x2000) == 0) {
    restart_fuel_value = 0xff;
  }
  else {
    uVar4 = restart_fuel_counter;
    sVar5 = lib_interp1d_u8_equidistant((short)&fuel_restart_factor_curve,0x5ac2,uVar4);
    uVar4 = restart_fuel_base;
    uVar4 = lib_lerp_u16(uVar4,0xff,sVar5 << 8);
    restart_fuel_value = uVar4;
  }
  uVar3 = dtc_ff_control_word;
  if (((uVar3 & 0x4000) == 0) || (uVar3 = ff_capture_flags, (uVar3 & 0x40) != 0)) {
    uVar4 = restart_fuel_value;
    fuel_restart_factor_out = uVar4;
    return;
  }
  bVar1 = restart_fuel_value;
  fuel_restart_factor_out = (char)((ushort)bVar1 * (ushort)restart_factor_scale >> 8);
  return;
}



//////// aux_mode_init_stub @ 137a3a  size 2
// callers: 12c90c

/* [high/b31] [high/os] empty init stub (no-op) */

void aux_mode_init_stub(void)

{
  return;
}



//////// aux_mode_init_a @ 137a3c  size 6
// callers: 12c7c0

/* [high/b31] [high/out] init wrapper -> aux_mode_reset (0x137cce) */

void aux_mode_init_a(void)

{
  aux_mode_reset();
  return;
}



//////// aux_mode_init_b @ 137a42  size 6
// callers: 12c9d6

/* [high/b31] [high/out] init wrapper -> aux_mode_reset (0x137cce) */

void aux_mode_init_b(void)

{
  aux_mode_reset();
  return;
}



//////// aux_mode_state_machine @ 137a48  size 614
// callers: 1389e6

/* [low/b31] [low/out] coolant/MAP/speed gated aux mode SM (state E4EC); FD70.11, out FDB0.3
   (EGR/cat-heat?) */

void aux_mode_state_machine(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  ushort uVar4;
  undefined1 uVar5;
  
  bVar2 = sens_map;
  if (DAT_109ce1 < bVar2) {
    uVar4 = eep_flags_fd48;
    eep_flags_fd48 = uVar4 | 2;
  }
  else {
    bVar2 = sens_map;
    if ((short)(ushort)bVar2 < (short)((ushort)DAT_109ce1 - (ushort)DAT_109ce2)) {
      uVar4 = eep_flags_fd48;
      eep_flags_fd48 = uVar4 & 0xfffd;
    }
  }
  sVar3 = aux_mode_state;
  if (sVar3 == 0) {
    if (((((ign_altmode_enable & 0x10) == 0) || (bVar2 = sens_coolant, bVar2 < aux_mode_coolant_lo))
        || (aux_mode_coolant_hi < bVar2)) ||
       ((uVar4 = DAT_00fd82, (uVar4 & 0x2000) != 0 || (uVar4 = DAT_00fd80, (uVar4 & 0x2000) != 0))))
    {
      aux_mode_state = 0x20;
    }
    else {
      uVar4 = DAT_00fd28;
      if ((uVar4 & 0x20) == 0) {
        aux_mode_timer = DAT_109ce3;
        aux_mode_state = 0x10;
      }
    }
  }
  else if (((sVar3 == 0x10) || (sVar3 == 0x11)) || ((sVar3 == 0x12 || (sVar3 == 0x13)))) {
    bVar2 = vss_speed;
    if (((aux_mode_vss_thr < bVar2) || (uVar4 = DAT_00fd82, (uVar4 & 0x2000) != 0)) ||
       (uVar4 = DAT_00fd80, (uVar4 & 0x2000) != 0)) {
      aux_mode_timer = DAT_109ced;
      aux_mode_flag = 0;
      aux_mode_duty = 0;
      uVar4 = diag_lamp_status;
      diag_lamp_status = uVar4 & 0xf7ff;
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 & 0x7fff;
      uVar4 = eep_flags_fd48;
      eep_flags_fd48 = uVar4 & 0xfffe;
      aux_mode_state = 0x20;
    }
    else {
      sVar3 = aux_mode_state;
      if (sVar3 == 0x10) {
        cVar1 = aux_mode_timer;
        if ((cVar1 == '\0') && (uVar4 = eep_flags_fd48, (uVar4 & 2) == 0)) {
          uVar5 = sens_coolant;
          uVar5 = lib_interp1d_u8_equidistant(0x1ce4,0x5ac2,uVar5);
          aux_mode_timer = uVar5;
          aux_mode_flag = DAT_109cee;
          aux_mode_duty = (ushort)DAT_109cf2 << 6;
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 | 0x8000;
          aux_mode_state = 0x11;
        }
      }
      else if (sVar3 == 0x11) {
        uVar4 = diag_lamp_status;
        if ((((uVar4 & 0x800) == 0) || (uVar4 = eep_flags_fd48, (uVar4 & 2) != 0)) ||
           (cVar1 = aux_mode_flag, cVar1 != '\0')) {
          cVar1 = aux_mode_timer;
          if ((cVar1 == '\0') ||
             ((uVar4 = diag_lamp_status, (uVar4 & 0x800) != 0 &&
              (uVar4 = eep_flags_fd48, (uVar4 & 2) != 0)))) {
            aux_mode_flag = DAT_109cef;
            aux_mode_duty = 0;
            uVar4 = fuel_start_flags;
            fuel_start_flags = uVar4 & 0x7fff;
            uVar4 = eep_flags_fd48;
            eep_flags_fd48 = uVar4 & 0xfffe;
            aux_mode_state = 0x13;
          }
        }
        else {
          aux_mode_duty = (ushort)DAT_109cf3 << 6;
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 & 0x7fff;
          uVar4 = eep_flags_fd48;
          eep_flags_fd48 = uVar4 | 1;
          aux_mode_state = 0x12;
        }
      }
      else if (sVar3 == 0x12) {
        cVar1 = aux_mode_timer;
        if ((cVar1 == '\0') || (uVar4 = eep_flags_fd48, (uVar4 & 2) != 0)) {
          aux_mode_flag = DAT_109cef;
          aux_mode_duty = 0;
          uVar4 = eep_flags_fd48;
          eep_flags_fd48 = uVar4 & 0xfffe;
          aux_mode_state = 0x13;
        }
      }
      else if (sVar3 == 0x13) {
        cVar1 = aux_mode_timer;
        if (((cVar1 == '\0') || (uVar4 = eep_flags_fd48, (uVar4 & 2) != 0)) ||
           (uVar4 = diag_lamp_status, (uVar4 & 0x800) != 0)) {
          cVar1 = aux_mode_timer;
          if ((cVar1 == '\0') && (uVar4 = diag_lamp_status, (uVar4 & 0x800) == 0)) {
            aux_mode_timer = DAT_109ced;
            aux_mode_state = 0x20;
          }
          else {
            cVar1 = aux_mode_timer;
            if (((cVar1 != '\0') && (uVar4 = eep_flags_fd48, (uVar4 & 2) == 0)) &&
               (uVar4 = diag_lamp_status, (uVar4 & 0x800) != 0)) {
              aux_mode_duty = (ushort)DAT_109cf3 << 6;
              uVar4 = eep_flags_fd48;
              eep_flags_fd48 = uVar4 | 1;
              aux_mode_state = 0x12;
            }
          }
        }
        else {
          aux_mode_flag = DAT_109cee;
          aux_mode_duty = (ushort)DAT_109cf2 << 6;
          uVar4 = fuel_start_flags;
          fuel_start_flags = uVar4 | 0x8000;
          aux_mode_state = 0x11;
        }
      }
    }
  }
  sVar3 = aux_mode_state;
  if (sVar3 == 0x11) {
    cVar1 = aux_mode_flag;
    if ((cVar1 == '\0') && (uVar4 = diag_lamp_status, (uVar4 & 0x800) == 0)) {
      uVar4 = diag_lamp_status;
      diag_lamp_status = uVar4 | 0x800;
      aux_mode_flag = DAT_109cf0;
    }
  }
  else if (sVar3 == 0x13) {
    cVar1 = aux_mode_flag;
    if ((cVar1 == '\0') && (uVar4 = diag_lamp_status, (uVar4 & 0x800) != 0)) {
      uVar4 = diag_lamp_status;
      diag_lamp_status = uVar4 & 0xf7ff;
    }
  }
  else if ((sVar3 == 0x20) && (cVar1 = aux_mode_timer, cVar1 == '\0')) {
    uVar4 = DAT_00fd82;
    if (((uVar4 & 0x2000) == 0) || (uVar4 = Ram00fdde, (uVar4 & 0x2000) == 0)) {
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 | 0x4000;
    }
    else {
      aux_mode_timer = DAT_109cf1;
      uVar4 = fuel_start_flags;
      fuel_start_flags = uVar4 & 0xbfff;
    }
  }
  out_stage_fdb0_3();
  uVar5 = aux_mode_state._0_1_;
  aux_mode_code = uVar5;
  return;
}



//////// ign_retard_fd70_calc @ 137cae  size 32
// callers: 1389e6

/* [low/ignition] E1FC = 0x1CF4(load) when FD70.B */

void ign_retard_fd70_calc(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = diag_lamp_status;
  if ((uVar1 & 0x800) == 0) {
    ign_retard_fd70 = 0;
    return;
  }
  uVar2 = sens_map;
  uVar2 = lib_interp1d_u8_equidistant(0x1cf4,0x5ac2,uVar2);
  ign_retard_fd70 = uVar2;
  return;
}



//////// aux_mode_reset @ 137cce  size 26
// callers: 137a42 137a3c

/* [high/b31] [high/out] reset aux_mode_state_machine; clears E4EC/E2C0/FD70.11, runs 0x12FF98 */

void aux_mode_reset(void)

{
  ushort uVar1;
  
  aux_mode_state = 0;
  aux_mode_code = 0;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xf7ff;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0xbfff;
  aux_mode_duty = 0;
  uVar1 = fuel_start_flags;
  fuel_start_flags = uVar1 & 0x7fff;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xfffe;
  out_stage_fdb0_3();
  return;
}



//////// nvm_powerdown_save @ 137ce8  size 560
// callers: 128ae4

/* [med/nvm_immo] shutdown/background task: save group B then group A, run immo authorize-integrity
   check */

void nvm_powerdown_save(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  short sVar6;
  
  nv_checksum_check();
  uVar3 = eep_flags_fd48;
  uVar4 = PSW;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xffdf | ((uVar4 & 0x40) >> 6) << 5;
  nv_check_eep_wrap();
  uVar3 = eep_flags_fd48;
  uVar4 = PSW;
  uVar1 = eep_flags_fd48;
  eep_flags_fd48 = uVar1 & 0xffef | ((uVar4 & 0x40) >> 6) << 4;
  uVar1 = eep_flags_fd48;
  if (((uVar1 & 0x20) == 0) && (uVar1 = eep_flags_fd48, (uVar1 & 0x10) == 0)) {
    uVar1 = eep_flags_fd48;
    eep_flags_fd48 = uVar1 | 8;
    nvm_save_all(0x5f72);
    uVar1 = eep_status_flags;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = eep_status_flags;
      if ((uVar1 & 0x4000) == 0) {
        uVar1 = eep_status_flags;
        if ((uVar1 & 0x1000) == 0) {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 & 0xffbf;
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 | 4;
          nvm_clear_bank_b();
        }
        else {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 & 0xfffb;
        }
      }
      else {
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 | 4;
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 & 0xffbf;
        nv_clear_e61e();
        nvm_clear_bank_b();
      }
    }
    else {
      uVar1 = eep_flags_fd48;
      eep_flags_fd48 = uVar1 & 0xfffb;
      uVar1 = eep_flags_fd48;
      eep_flags_fd48 = uVar1 & 0xffbf;
      nv_clear_e61e();
      nvm_clear_bank_b();
    }
  }
  else {
    uVar1 = eep_flags_fd48;
    eep_flags_fd48 = uVar1 & 0xfff7;
    nvm_save_all(0x5f4e);
    uVar1 = eep_status_flags;
    if ((uVar1 & 0x2000) == 0) {
      uVar1 = eep_status_flags;
      if ((uVar1 & 0x4000) == 0) {
        uVar1 = eep_active_data_ptr;
        if (*(short *)(uint3)uVar1 == -0xff1) {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 | 0x40;
        }
        else {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 & 0xffbf;
        }
        nv_checksum_check();
        uVar3 = eep_flags_fd48;
        uVar4 = PSW;
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 & 0xffdf | ((uVar4 & 0x40) >> 6) << 5;
        nv_check_eep_wrap();
        uVar4 = PSW;
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 & 0xffef | ((uVar4 & 0x40) >> 6) << 4;
        uVar1 = eep_status_flags;
        if ((((uVar1 & 0x1000) == 0) || (uVar1 = eep_flags_fd48, (uVar1 & 0x20) != 0)) ||
           (uVar1 = eep_flags_fd48, (uVar1 & 0x10) != 0)) {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 & 0xffbf;
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 | 4;
          os_wrap_128ed2(3);
          nvm_clear_bank_a();
        }
        else {
          uVar1 = eep_flags_fd48;
          eep_flags_fd48 = uVar1 & 0xfffb;
          uVar1 = eep_flags_fd48;
          if ((uVar1 & 0x40) == 0) {
            nvm_clear_lambda_trim(4);
            nvm_mark_save_pending(1);
          }
        }
        uVar1 = eep_active_data_ptr;
        if (*(short *)(uint3)uVar1 != -0xff1) {
          sVar6 = eep_active_data_ptr;
          sVar2 = eep_active_data_ptr_hi;
          if (sVar6 != 0 || sVar2 != 0) {
            sVar6 = *(short *)(uint3)(uVar1 + 10);
            sVar2 = eep_active_data_ptr;
            if (*(short *)(uint3)(sVar2 + 0xc) != sVar6) {
              dtc2_set_clear_fault_simple(1,0x3a);
            }
            if (sVar6 == 0) {
              dtc2_set_clear_fault_simple(1,0x3b);
              sVar6 = 0;
            }
            else {
              sVar6 = sVar6 << 1;
            }
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            eep_write_word(sVar6,5);
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            eep_write_word(sVar6,6);
          }
        }
        sVar6 = eep_active_data_ptr;
        sVar2 = eep_active_data_ptr_hi;
        if (sVar6 != 0 || sVar2 != 0) {
          flash_unlock_key = 0x65;
          flash_unlock_key_1 = 0xac;
          flash_write_key_hi = 0xf0;
          flash_write_key_lo = 0x5a;
          eep_write_word(0,0);
          uVar1 = eep_status_flags;
          dtc2_set_clear_fault_simple((uVar1 & 0x400) >> 10,0x3a);
        }
      }
      else {
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 & 0xffbf;
        uVar1 = eep_flags_fd48;
        eep_flags_fd48 = uVar1 | 4;
        nv_clear_e61e();
        nv_clear_e780();
        nv_clear_e7c0();
        os_wrap_128ed2(3);
        nvm_clear_bank_a();
      }
    }
    else {
      uVar1 = eep_flags_fd48;
      eep_flags_fd48 = uVar1 & 0xfffb;
      uVar1 = eep_flags_fd48;
      eep_flags_fd48 = uVar1 & 0xffbf;
      nv_clear_e61e();
      nv_clear_e780();
      nv_clear_e7c0();
      os_wrap_128ed2(0);
      nvm_clear_bank_a();
    }
  }
  lib_memcpy_w(0xfda6,(short)&DAT_10ae14,4);
  lib_clr_usr0();
  uVar1 = PSW;
  if ((((uVar1 & 0x40) != 0) || (cVar5 = immo_authorize_integrity_check(), cVar5 != '\0')) ||
     ((cVar5 = nvm_write_guard_check(), cVar5 != '\0' ||
      (cVar5 = immo_auth_state_check(), cVar5 != '\0')))) {
    kwp_clear_proto_flags();
    immo_authorize_set_both();
    immo_auth_flag_clear();
    nvm_write_guard_clear();
  }
  return;
}



//////// nvm_reset_request_dispatch @ 137f18  size 452
// callers: 138a64

/* [med/b32] 1s job: edge-scan app table 0x10AE14 reset-request masks vs prev, fire matching NV
   group-clear helpers */

void nvm_reset_request_dispatch(void)

{
  ushort uVar1;
  undefined2 uVar2;
  char cVar3;
  ushort uVar4;
  
  uVar2 = diag_lamp_status;
  uVar4 = eep_flags_fd48;
  uVar1 = diag_lamp_status;
  diag_lamp_status = uVar1 & 0xffbf | ((uVar4 & 4) >> 2) << 6;
  uVar4 = eep_flags_fd48;
  if ((uVar4 & 4) == 0) {
    dtc2_set_clear_fault_simple(0,0x35);
  }
  else {
    dtc2_set_clear_fault_simple(1,0x35);
  }
  uVar4 = 0;
  do {
    uVar1 = uVar4 * 2 - 0x25a;
    cVar3 = (char)uVar4;
    if ((*(ushort *)((uint3)(uVar4 << 1) + 0x10ae14) &
        (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) ^
        *(ushort *)((short)&DAT_10ae14 + uVar4 * 2))) != 0) {
      if (cVar3 == '\0') {
        nvm_reset_req_word = DAT_10ae14;
        nvm_clear_sub_120ed6(3);
      }
      else if (cVar3 == '\x01') {
        nvm_reset_req_word = DAT_10ae16;
        if ((*(ushort *)((uint3)(uVar4 << 1) + 0x10ae14) &
            (ushort)((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x108000) ^
                     *(ushort *)((uint3)(uVar4 << 1) + 0x10ae14)) < 0x100)) == 0) {
          nvm_clear_sub_120ed6(4);
        }
        else {
          nvm_clear_lambda_trim(3);
        }
      }
      else if (cVar3 == '\x02') {
        nvm_reset_req_word = crank_accel_adapt_block_default_sel;
        nvm_clear_block_127(3);
      }
      else if (cVar3 == '\x03') {
        nvm_reset_req_word = DAT_10ae1a;
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 1) == 0) || (uVar4 = nvm_reset_req_serviced, (uVar4 & 1) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 4) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 4) == 0)) {
            uVar4 = eep_flags_fd48;
            eep_flags_fd48 = uVar4 | 0x80;
            nvm_clear_sensor_lambda_block(0);
          }
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 8) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 8) == 0)) {
            nvm_clear_sensor_lambda_block(1);
          }
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 2) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 2) == 0)) {
            nvm_clear_group_misc(2);
          }
        }
        else {
          nvm_clear_group_a_full(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x80) == 0) || (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x80) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 0x100) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x100) == 0)) {
            nvm_clear_sub_120ed6(1);
          }
        }
        else {
          nvm_clear_sub_120ed6(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x200) == 0) || (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x200) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 0x400) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x400) == 0)) {
            nvm_clear_lambda_trim(1);
          }
        }
        else {
          uVar4 = eep_flags_fd48;
          eep_flags_fd48 = uVar4 | 0x80;
          nvm_clear_lambda_trim(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x20) == 0) || (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x20) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 0x40) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x40) == 0)) {
            nvm_clear_block_127(1);
          }
        }
        else {
          nvm_clear_block_127(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x800) == 0) || (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x800) != 0)) {
          uVar4 = nvm_reset_req_word;
          if (((uVar4 & 0x1000) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x1000) == 0)) {
            nvm_clear_sub_12ee8c(1);
          }
        }
        else {
          nvm_clear_sub_12ee8c(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x2000) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x2000) == 0)) {
          dtc_clear_and_rebuild(0);
        }
        uVar4 = nvm_reset_req_word;
        if (((uVar4 & 0x10) != 0) && (uVar4 = nvm_reset_req_serviced, (uVar4 & 0x10) == 0)) {
          crank_phase_stats_clear(0);
          nvm_fdd2_clear_variant(3);
          nvm_mark_save_pending(1);
        }
      }
    }
    uVar4 = (ushort)(byte)(cVar3 + 1U);
  } while ((byte)(cVar3 + 1U) < 4);
  lib_memcpy_w(0xfda6,(short)&DAT_10ae14,4);
  return;
}


