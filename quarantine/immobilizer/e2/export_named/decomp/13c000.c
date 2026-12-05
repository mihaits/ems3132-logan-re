//////// immo_seed_init @ 13c794  size 30
// callers: 12ca90

/* [med/b36] initialise immobilizer challenge seed E79E (immo crypto path) */

ushort immo_seed_init(void)

{
  undefined2 in_r4;
  ushort uVar1;
  
  uVar1 = eep_status_flags;
  if (((uVar1 & 0x2000) != 0) ||
     ((uVar1 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20,
      (immo_option_byte & 0x20) != 0 && (uVar1 = immo_seed, uVar1 == 0)))) {
    uVar1 = immo_seed_const();
    immo_seed = uVar1;
  }
  return uVar1;
}



//////// immo_challenge_gen @ 13c7b2  size 30
// callers: 12c7c0

/* [med/b36] seed and build immobilizer challenge buffer E5E2.. (immo crypto path) */

ushort immo_challenge_gen(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar3 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    sVar1 = immo_seed;
    if (sVar1 == 0) {
      uVar2 = immo_seed_const();
      immo_seed = uVar2;
    }
    uVar3 = immo_challenge_build();
  }
  return uVar3;
}



//////// immo_response_check @ 13c7d0  size 20
// callers: 13d0e4

/* [med/b36] compare received key words (args) against computed response E5F0/E5F2 */

undefined1 immo_response_check(short param_1,short param_2)

{
  short sVar1;
  
  sVar1 = immo_response_hi;
  if ((param_2 == sVar1) && (sVar1 = immo_response, param_1 == sVar1)) {
    return 1;
  }
  return 0;
}



//////// immo_response_compute @ 13c7e4  size 850
// callers: 13d0e4

/* [med/b36] compute expected immobilizer response words E5F0/E5F2/E5EE (crypto, documented at
   purpose level only) */

void immo_response_compute(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  byte bVar6;
  byte bVar7;
  undefined1 uVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  char cVar15;
  char cVar16;
  ushort uVar17;
  ushort uVar18;
  ushort uVar19;
  ushort uVar20;
  ushort uVar21;
  ushort uVar22;
  ushort local_1e [4];
  ushort local_16;
  ushort local_14;
  short local_e;
  
  bVar6 = immo_integrity_flags;
  if ((bVar6 & 1) == 0) {
    local_e = -0x19f4;
  }
  else {
    local_e = -0x19e0;
  }
  uVar22 = 0;
  do {
    *(ushort *)((uint3)((ushort)(local_1e + uVar22) & 0x3fff) + 0x108000) =
         (ushort)*(byte *)((uint3)(local_e + uVar22 & 0x3fff) + 0x108000);
    bVar6 = (char)uVar22 + 1;
    uVar22 = (ushort)bVar6;
  } while (bVar6 < 6);
  uVar22 = 0;
  do {
    uVar19 = local_16 & 0xaa;
    uVar21 = uVar19 >> 1;
    uVar20 = local_16 ^ local_14 & 0xaa ^ uVar21;
    uVar17 = local_1e[3] ^ uVar19 ^ uVar21;
    local_1e[3] = local_1e[2];
    uVar18 = local_1e[1] ^ uVar21;
    local_1e[1] = local_1e[0];
    uVar19 = uVar21 ^ uVar19 ^ (local_14 & 0x55) << 1;
    bVar6 = immo_gf_mul(*(undefined1 *)((uint3)(uVar19 & 0xf) + 0x1120d6),uVar17);
    bVar7 = immo_gf_mul(*(undefined1 *)((uint3)(uVar19 >> 4) + 0x1120e6),uVar20);
    (&immo_keyblock)[uVar22] = bVar6 ^ bVar7;
    bVar6 = (char)uVar22 + 1;
    uVar22 = (ushort)bVar6;
    local_1e[0] = uVar19;
    local_1e[2] = uVar18;
    local_16 = uVar17;
    local_14 = uVar20;
  } while (bVar6 < 0x17);
  uVar5 = DAT_00e5e6;
  uVar4 = DAT_00e5e5;
  uVar3 = DAT_00e5e4;
  uVar2 = DAT_00e5e3;
  uVar1 = immo_challenge_buf;
  uVar8 = DAT_00e5f8;
  uVar8 = immo_mod256(uVar8,uVar5,uVar5);
  uVar5 = DAT_00e5f7;
  bVar6 = immo_byte_add(uVar5,uVar4);
  uVar4 = DAT_00e5f6;
  bVar7 = immo_byte_add(uVar4,uVar3);
  uVar3 = DAT_00e5f5;
  bVar9 = immo_byte_add(uVar3,uVar2);
  uVar2 = immo_keyblock;
  bVar10 = immo_byte_add(uVar2,uVar1);
  uVar1 = DAT_00e5f9;
  bVar11 = immo_byte_add(uVar8,uVar1);
  uVar1 = DAT_00e5fa;
  bVar12 = immo_mod256(bVar6 ^ bVar11,uVar1);
  uVar1 = DAT_00e5fb;
  bVar13 = immo_mod256(bVar12 ^ bVar7,uVar1);
  uVar1 = DAT_00e5fc;
  bVar14 = immo_mod256(bVar13 ^ bVar9,uVar1);
  uVar1 = DAT_00e600;
  bVar6 = immo_byte_add(uVar1,bVar6 ^ bVar11);
  uVar1 = DAT_00e5ff;
  bVar7 = immo_byte_add(uVar1,bVar12 ^ bVar7);
  uVar1 = DAT_00e5fe;
  bVar9 = immo_mod256(uVar1,bVar13 ^ bVar9);
  uVar1 = DAT_00e5fd;
  bVar10 = immo_mod256(uVar1,bVar14 ^ bVar10);
  uVar1 = DAT_00e601;
  bVar11 = immo_byte_add(bVar10 ^ bVar9,uVar1);
  uVar1 = DAT_00e602;
  bVar12 = immo_mod256(uVar1,bVar9 ^ bVar11);
  uVar1 = DAT_00e603;
  bVar13 = immo_mod256(uVar1,bVar7 ^ bVar12);
  uVar1 = DAT_00e604;
  uVar17 = immo_mod256(bVar10 ^ bVar11,uVar1);
  uVar1 = DAT_00e605;
  uVar18 = immo_byte_add(bVar9 ^ bVar11,uVar1);
  uVar1 = DAT_00e606;
  uVar19 = immo_byte_add(bVar7 ^ bVar12,uVar1);
  uVar1 = DAT_00e607;
  uVar20 = immo_mod256(bVar6 ^ bVar13,uVar1);
  uVar20 = uVar20 & 0xff;
  bVar6 = DAT_00e608;
  bVar7 = DAT_00e608;
  uVar1 = DAT_00e609;
  cVar15 = immo_mod256(uVar1,uVar17 & 0xff ^ uVar19 & 0xff ^ (ushort)bVar6,uVar20);
  uVar1 = DAT_00e60a;
  cVar16 = immo_mod256(uVar1,uVar18 & 0xff ^ uVar20 ^ (ushort)bVar7);
  uVar21 = immo_byte_add(cVar15,cVar16);
  uVar22 = (ushort)(byte)(cVar16 * '\x02' - cVar15);
  uVar19 = uVar19 & 0xff ^ uVar21 & 0xff;
  immo_response = uVar17 & 0xff ^ uVar21 & 0xff | (uVar18 & 0xff ^ uVar22) << 8;
  immo_response_hi = uVar19 & 0xf;
  immo_response_c = uVar19 >> 4 | (uVar20 ^ uVar22) << 4;
  return;
}



//////// immo_seed_const @ 13cb36  size 74
// callers: 13c794 13c7b2

/* WARNING: Removing unreachable block (ram,0x13cb3e) */
/* WARNING: Removing unreachable block (ram,0x13cb5c) */
/* WARNING: Removing unreachable block (ram,0x13cb5a) */
/* WARNING: Removing unreachable block (ram,0x13cb72) */
/* WARNING: Removing unreachable block (ram,0x13cb74) */
/* [med/b36] returns a fixed 16-bit initialisation constant for the challenge seed */

undefined2 immo_seed_const(void)

{
  return 0x3135;
}



//////// immo_challenge_build @ 13cb80  size 154
// callers: 13c7b2

/* [med/b36] build challenge bytes E5E2-E5E8 from seed (LCG), T1 timer, IAT and battery */

void immo_challenge_build(void)

{
  byte bVar1;
  uint uVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  
  uVar3 = immo_seed;
  lib_srand(uVar3);
  sVar6 = lib_rand();
  uVar7 = sVar6 * 2 + 1;
  immo_seed = uVar7;
  uVar2 = (uint)uVar7 * (uint)uVar7;
  uVar4 = T1._0_1_;
  immo_challenge_buf = uVar4;
  uVar7 = 1;
  do {
    (&immo_challenge_buf)[uVar7] = (char)uVar2;
    bVar1 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar1;
    uVar2 = uVar2 >> 8;
  } while (bVar1 < 5);
  bVar1 = DAT_00e5e6;
  DAT_00e5e6 = bVar1 & 0xf;
  uVar3 = adc_ch11_iat;
  immo_alt_resp_alt = (char)uVar3;
  uVar3 = adc_ch8_battery;
  DAT_00e5e8 = (char)uVar3;
  uVar7 = T1;
  uVar5 = T1;
  uVar2 = (uint)uVar7 * (uint)uVar5;
  uVar7 = 2;
  do {
    (&immo_alt_resp_alt)[uVar7] = (char)uVar2;
    bVar1 = (char)uVar7 + 1;
    uVar7 = (ushort)bVar1;
    uVar2 = uVar2 >> 8;
  } while (bVar1 < 6);
  return;
}



//////// immo_byte_add @ 13cc1a  size 16
// callers: 13c7e4

/* [high/b36] non-saturating 8-bit add helper used by immo response computation */

char immo_byte_add(char param_1,char param_2)

{
  return param_1 + param_2;
}



//////// immo_mod256 @ 13cc2a  size 52
// callers: 13c7e4

/* [high/b36] modular-reduce helper (treats 0 as 256) used by immo response computation */

short immo_mod256(short param_1,short param_2)

{
  short sVar1;
  
  if (param_1 == 0) {
    param_1 = 0x100;
  }
  if (param_2 == 0) {
    param_2 = 0x100;
  }
  sVar1 = lib_mod_u32(param_1,param_2);
  if (sVar1 == 0x100) {
    sVar1 = 0;
  }
  return sVar1;
}



//////// immo_gf_mul @ 13cc5e  size 62
// callers: 13c7e4

/* [high/b36] GF(256) multiply primitive (reduction poly 0x69) used by immo response computation */

ushort immo_gf_mul(ushort param_1,ushort param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = 0;
  param_2 = param_2 & 0xff;
  uVar2 = 0;
  do {
    if ((param_1 >> uVar2 & 1) != 0) {
      uVar1 = uVar1 ^ param_2;
    }
    param_2 = param_2 << 1;
    if ((param_2 & 0x100) != 0) {
      param_2 = (param_2 ^ 0x69) & 0xff;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 8);
  return uVar1;
}



//////// immo_auth_task @ 13cc9c  size 358
// callers: 12c90c

/* [med/b36] driving-authorization / learn state machine with EEPROM-emulation counter writes */

ushort immo_auth_task(void)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 extraout_RH4;
  short sVar4;
  
  uVar3 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    uVar3 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar3 | 0x40;
    immo_alt_check_stored();
    uVar3 = immo_eep_record_valid();
    if ((char)uVar3 != '\0') {
      bVar2 = immo_disabled_authorize;
      if (((((bVar2 & 1) == 0) || (bVar2 = immo_alt_flags_b, (bVar2 & 1) != 0)) ||
          (bVar2 = immo_integrity_flags, (bVar2 & 2) != 0)) ||
         (bVar2 = immo_auth_counter, immo_auth_count_max <= bVar2)) {
        bVar2 = immo_disabled_authorize;
        uVar3 = CONCAT11((char)(uVar3 >> 8),bVar2) & 0xff01;
        if (((bVar2 & 1) == 0) && (uVar1 = engine_authorize_flags, (uVar1 & 4) != 0)) {
          sVar4 = eep_active_data_ptr;
          uVar3 = sVar4 + 4;
          uVar1 = *(ushort *)(uint3)uVar3;
          if ((uVar1 != 0) && (uVar1 != 0xffff)) {
            sVar4 = 0;
            if (~uVar1 != 0) {
              sVar4 = LZCOUNT(~uVar1);
            }
            uVar3 = (ushort)immo_auth_count_max;
            if (uVar3 <= 0x11U - sVar4) {
              uVar3 = immo_auth_grant();
            }
          }
        }
      }
      else {
        sVar4 = eep_active_data_ptr;
        uVar3 = sVar4 + 4;
        uVar1 = *(ushort *)(uint3)uVar3;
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
            uVar3 = CONCAT11(extraout_RH4,1);
            immo_auth_counter = 1;
          }
          else {
            eep_write_word(uVar1 << 1,2);
            flash_unlock_key = 0x65;
            flash_unlock_key_1 = 0xac;
            flash_write_key_hi = 0xf0;
            flash_write_key_lo = 0x5a;
            eep_write_word(uVar1 << 1,4);
            uVar3 = 0;
            if (~uVar1 != 0) {
              uVar3 = LZCOUNT(~uVar1);
            }
            immo_auth_counter = '\x11' - (char)uVar3;
          }
        }
      }
    }
    uVar1 = engine_authorize_flags;
    if ((uVar1 & 4) != 0) {
      sVar4 = nvm_adapt_block;
      if (sVar4 == -1) {
        sVar4 = -1;
      }
      else {
        sVar4 = sVar4 + 1;
        nvm_adapt_block = sVar4;
      }
      uVar3 = engine_authorize_flags;
      engine_authorize_flags = uVar3 & 0xfffb;
      uVar3 = CONCAT11((char)((ushort)sVar4 >> 8),1);
      immo_authorize_coded_a4 = 1;
      immo_authorize_coded_a5 = 2;
    }
  }
  return uVar3;
}



//////// immo_auth_count_reset @ 13ce02  size 14
// callers: 12ca90

/* [high/b36] zero auth counter E797 and adapt-block index on EEPROM init */

void immo_auth_count_reset(void)

{
  ushort uVar1;
  
  uVar1 = eep_status_flags;
  if ((uVar1 & 0x2000) != 0) {
    immo_auth_counter = 0;
    nvm_adapt_block = 0;
  }
  return;
}



//////// immo_auth_flag_clear @ 13ce10  size 16
// callers: 137ce8

/* [med/b36] clear engine_authorize_flags.2, set handshake bytes E7A4=1/E7A5=2 */

void immo_auth_flag_clear(void)

{
  ushort uVar1;
  
  uVar1 = engine_authorize_flags;
  engine_authorize_flags = uVar1 & 0xfffb;
  immo_authorize_coded_a4 = 1;
  immo_authorize_coded_a5 = 2;
  return;
}



//////// immo_auth_count_inc @ 13ce20  size 64
// callers: 13d0e4

/* [med/b36] increment auth attempt counter E797 (bounded by cal 0x300d) */

void immo_auth_count_inc(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  undefined1 uVar4;
  
  uVar2 = lib_axis_clip_flags;
  if ((uVar2 & 0x40) == 0) {
    cVar3 = immo_eep_record_valid();
    if ((((cVar3 != '\0') && (bVar1 = immo_disabled_authorize, (bVar1 & 1) != 0)) &&
        (bVar1 = immo_alt_flags_b, (bVar1 & 1) == 0)) &&
       ((bVar1 = immo_integrity_flags, (bVar1 & 2) == 0 &&
        (bVar1 = immo_auth_counter, bVar1 < immo_auth_count_max)))) {
      uVar4 = lib_add_u8_sat(bVar1,1);
      immo_auth_counter = uVar4;
      return;
    }
  }
  else {
    uVar2 = lib_axis_clip_flags;
    lib_axis_clip_flags = uVar2 & 0xffbf;
  }
  return;
}



//////// immo_auth_level_eval @ 13ce60  size 70
// callers: 13d0e4

/* [med/b36] derive authorization level from EEPROM record, set FD52.5 if >= cal 0x300d */

ushort immo_auth_level_eval(void)

{
  ushort uVar1;
  char extraout_RL4;
  short sVar2;
  ushort uVar3;
  
  immo_auth_counter = 0;
  uVar3 = immo_eep_record_valid();
  if (extraout_RL4 != '\0') {
    uVar1 = eep_active_data_ptr;
    sVar2 = eep_active_data_ptr_hi;
    uVar3 = sVar2 + (ushort)(0xfffb < uVar1);
    uVar1 = *(ushort *)(uint3)(uVar1 + 4);
    if ((uVar1 != 0xffff) && (uVar1 != 0)) {
      sVar2 = 0;
      if (~uVar1 != 0) {
        sVar2 = LZCOUNT(~uVar1);
      }
      uVar3 = 0x11 - sVar2;
      if (immo_auth_count_max <= uVar3) {
        uVar1 = lib_axis_clip_flags;
        lib_axis_clip_flags = uVar1 | 0x20;
      }
    }
  }
  return uVar3;
}



//////// immo_auth_count_dec @ 13cea6  size 26
// callers: 13d0e4

/* [high/b36] decrement auth counter E797 by cal 0x300e (recovery), clamp at 0 */

void immo_auth_count_dec(void)

{
  byte bVar1;
  
  bVar1 = immo_auth_counter;
  if (immo_auth_count_dec < bVar1) {
    immo_auth_counter = bVar1 - immo_auth_count_dec;
    return;
  }
  immo_auth_counter = 0;
  return;
}



//////// immo_auth_count_clear @ 13cec0  size 6
// callers: 13d0e4

/* [high/b36] set auth counter E797 = 0 */

void immo_auth_count_clear(void)

{
  immo_auth_counter = 0;
  return;
}



//////// immo_auth_state_check @ 13cec6  size 54
// callers: 138210 137ce8

/* [med/b36] plausibility check of handshake bytes E7A4/E7A5 against authorize flag */

ushort immo_auth_state_check(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  bVar1 = immo_authorize_coded_a4;
  uVar3 = bVar1 - 1;
  uVar2 = engine_authorize_flags;
  if (uVar3 == (uVar2 & 4) >> 2) {
    bVar1 = immo_authorize_coded_a4;
    uVar3 = bVar1 + 1;
    bVar1 = immo_authorize_coded_a5;
    if (uVar3 == bVar1) {
      bVar1 = immo_authorize_coded_a5;
      uVar3 = bVar1 - 2;
      uVar2 = engine_authorize_flags;
      if (uVar3 == (uVar2 & 4) >> 2) {
        return uVar3 & 0xff00;
      }
    }
  }
  return CONCAT11((char)(uVar3 >> 8),1);
}



//////// immo_auth_grant @ 13cefc  size 86
// callers: 13cc9c 13d0e4

/* [med/b36] write authorization record to EEPROM emulation and set granted state */

void immo_auth_grant(void)

{
  flash_unlock_key = 0x65;
  flash_unlock_key_1 = 0xac;
  flash_write_key_hi = 0xf0;
  flash_write_key_lo = 0x5a;
  eep_write_word(0,2);
  flash_unlock_key = 0x65;
  flash_unlock_key_1 = 0xac;
  flash_write_key_hi = 0xf0;
  flash_write_key_lo = 0x5a;
  eep_write_word(0,4);
  immo_auth_set_granted();
  return;
}



//////// immo_eep_record_valid @ 13cf52  size 60
// callers: 13ce20 13ce60 13cc9c

/* [med/b36] check active EEPROM-emulation record word at +4 matches the +8 copy */

int immo_eep_record_valid(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined1 uVar4;
  ushort in_r5;
  
  sVar1 = eep_active_data_ptr;
  sVar2 = eep_active_data_ptr_hi;
  if (sVar1 == 0 && sVar2 == 0) {
    return (uint)in_r5 << 0x10;
  }
  sVar2 = eep_active_data_ptr;
  uVar3 = eep_active_data_ptr;
  sVar1 = eep_active_data_ptr_hi;
  sVar1 = sVar1 + (ushort)(0xfff7 < uVar3);
  uVar4 = (undefined1)(uVar3 + 8 >> 8);
  if (*(short *)(uint3)(sVar2 + 4) == *(short *)(uint3)(uVar3 + 8)) {
    return CONCAT22(sVar1,CONCAT11(uVar4,1));
  }
  return (uint)CONCAT21(sVar1,uVar4) << 8;
}



//////// immo_auth_set_granted @ 13cf8e  size 20
// callers: 13cefc

/* [med/b36] set engine_authorize_flags.2, handshake E7A4=2/E7A5=3, call os_reset_clean */

void immo_auth_set_granted(void)

{
  ushort uVar1;
  
  uVar1 = engine_authorize_flags;
  engine_authorize_flags = uVar1 | 4;
  immo_authorize_coded_a4 = 2;
  immo_authorize_coded_a5 = 3;
  os_reset_clean();
  return;
}



//////// immo_secret_shadow_init @ 13cfa2  size 50
// callers: 12ca90

/* [med/b36] on EEPROM init zero E620-E625 and store complement E626-E62B, set
   immo_disabled_authorize.0 */

void immo_secret_shadow_init(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  uVar3 = eep_status_flags;
  if ((uVar3 & 0x2000) != 0) {
    uVar3 = 0;
    do {
      *(undefined1 *)((uint3)(uVar3 + 0xe620 & 0x3fff) + 0x108000) = 0;
      (&immo_secret_shadow_cpl)[uVar3] = ~*(byte *)((uint3)(uVar3 + 0xe620 & 0x3fff) + 0x108000);
      bVar1 = (char)uVar3 + 1;
      uVar3 = (ushort)bVar1;
    } while (bVar1 < 6);
    bVar1 = immo_disabled_authorize;
    immo_disabled_authorize = bVar1 | 1;
    uVar2 = immo_disabled_authorize;
  }
  return;
}



//////// immo_alt_init_lock @ 13cfd4  size 212
// callers: 12c7c0

/* [med/b37] [med/immo] alt-immo key-on init: clear flags/rx buf, E614=0, E5D0 coded authorize, run
   state machine (gated cal 0x341 bit5) */

ushort immo_alt_init_lock(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 extraout_RH4;
  ushort uVar4;
  
  uVar4 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    immo_alt_timer_d = 0;
    bVar1 = immo_alt_flags_a;
    immo_alt_flags_a = bVar1 & 0xfb;
    bVar2 = immo_alt_flags_a;
    bVar1 = immo_alt_flags_b;
    immo_alt_flags_b = bVar1 & 0xef;
    bVar1 = immo_alt_flags_b;
    immo_alt_flags_a = bVar2 & 0xfd;
    immo_alt_flags_a = bVar2 & 0xf5;
    immo_alt_flags_b = bVar1 & 0xdf;
    immo_alt_flags_b = bVar1 & 0x5f;
    immo_alt_flags_b = bVar1 & 0x1f;
    immo_alt_flags_a = bVar2 & 0xf4;
    immo_alt_challenge_lo = 0;
    immo_alt_challenge_hi = 0;
    uVar4 = 0;
    do {
      (&immo_alt_rx_code)[uVar4] = 0;
      bVar1 = (char)uVar4 + 1;
      uVar4 = (ushort)bVar1;
    } while (bVar1 < 6);
    immo_alt_authorize_prev = 0xf0;
    bVar1 = immo_disabled_authorize;
    if ((bVar1 & 1) == 0) {
      immo_alt_authorize_code = 0xf0;
    }
    else {
      immo_alt_authorize_code = 0xf;
    }
    bVar1 = immo_alt_flags_a;
    immo_alt_flags_a = bVar1 & 0xbf;
    bVar1 = immo_alt_flags_a;
    immo_alt_flags_a = bVar1 & 0xdf;
    immo_alt_flags_a = bVar1 & 0x5f;
    immo_alt_state = 0;
    immo_alt_state_machine();
    bVar1 = immo_alt_flags_a;
    uVar4 = bVar1 & 0x10;
    if ((bVar1 & 0x10) != 0) {
      diag_event_counter_bump(3);
      bVar1 = immo_alt_flags_a;
      immo_alt_flags_a = bVar1 & 0xef;
      uVar3 = immo_alt_flags_a;
      uVar4 = CONCAT11(extraout_RH4,uVar3);
    }
  }
  return uVar4;
}



//////// immo_alt_init_wait @ 13d0a8  size 60
// callers: 12c8a2

/* [med/b37] [med/immo] alt-immo key-on init to state 0x50 (timed self-authorize), E61D from cal
   0x3010 */

ushort immo_alt_init_wait(void)

{
  byte bVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 extraout_RH4;
  
  uVar3 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    immo_alt_timer_b = 0;
    uVar3 = (ushort)immo_alt_timer_d_reload;
    immo_alt_timer_d = immo_alt_timer_d_reload;
    immo_alt_state = 0x50;
    bVar1 = immo_alt_flags_a;
    if ((bVar1 & 0x10) == 0) {
      diag_event_counter_bump(2);
      bVar1 = immo_alt_flags_a;
      immo_alt_flags_a = bVar1 | 0x10;
      uVar2 = immo_alt_flags_a;
      uVar3 = CONCAT11(extraout_RH4,uVar2);
    }
  }
  return uVar3;
}



//////// immo_alt_state_machine @ 13d0e4  size 1332
// callers: 1388c2 13cfd4

/* WARNING: Removing unreachable block (ram,0x13d44c) */
/* [med/b37] [med/immo] alt-immo 10ms state machine (E614 0..0x50):
   challenge/response/compare/learn, timers, authorize */

byte immo_alt_state_machine(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  
  bVar6 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    cVar5 = immo_alt_timer_c;
    if (cVar5 != '\0') {
      immo_alt_timer_c = cVar5 + -1;
    }
    cVar5 = immo_alt_timer_a;
    if (cVar5 != '\0') {
      immo_alt_timer_a = cVar5 + -1;
    }
    bVar6 = immo_alt_tick_prescale;
    if (bVar6 < 10) {
      immo_alt_tick_prescale = bVar6 + 1;
    }
    else {
      cVar5 = immo_alt_timer_b;
      if (cVar5 != '\0') {
        immo_alt_timer_b = cVar5 + -1;
      }
      cVar5 = immo_alt_timer_d;
      if (cVar5 != '\0') {
        immo_alt_timer_d = cVar5 + -1;
      }
      immo_alt_tick_prescale = 0;
    }
    bVar6 = immo_alt_state;
    if (bVar6 == 0) {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 & 0xfb;
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 & 0xf7;
      immo_alt_check_stored();
      uVar7 = os_flags;
      if (((uVar7 & 0x2000) != 0) && ((immo_alt_option & 2) != 0)) {
        bVar6 = immo_disabled_authorize;
        immo_disabled_authorize = bVar6 & 0xfe;
      }
      immo_auth_count_inc();
      bVar6 = immo_auth_counter;
      if (bVar6 < immo_auth_count_max) {
        uVar7 = boot_mode_bits;
        if (((uVar7 & 0x400) == 0) &&
           ((bVar6 = immo_integrity_flags, (bVar6 & 2) != 0 ||
            (bVar6 = immo_alt_flags_b, (bVar6 & 1) != 0)))) {
          immo_alt_timer_c = immo_alt_timer_c_reload2;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 | 8;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xfb;
          immo_alt_flags_b = bVar6 & 0x7b;
          immo_alt_flags_b = bVar6 & 0x3b;
          bVar1 = immo_alt_flags_a;
          immo_alt_flags_a = bVar1 & 0xfe;
          if (((immo_alt_option & 4) == 0) ||
             (((bVar6 & 1) != 0 ||
              ((uVar7 = os_flags, (uVar7 & 0x2000) != 0 && ((immo_alt_option & 2) != 0)))))) {
            if (((immo_alt_option & 4) == 0) && (bVar6 = immo_alt_flags_b, (bVar6 & 1) != 0)) {
              bVar6 = immo_disabled_authorize;
              immo_disabled_authorize = bVar6 & 0xfe;
            }
          }
          else {
            bVar6 = immo_disabled_authorize;
            immo_disabled_authorize = bVar6 | 1;
          }
          immo_alt_apply_authorize();
          bVar6 = 0x10;
          immo_alt_state = 0x10;
        }
        else {
          bVar6 = immo_alt_flags_b;
          if (((bVar6 & 1) == 0) && (bVar6 = immo_disabled_authorize, (bVar6 & 1) != 0)) {
            immo_alt_timer_c = immo_alt_timer_c_reload1;
            bVar6 = immo_alt_flags_b;
            immo_alt_flags_b = bVar6 & 0xf7;
            bVar6 = immo_alt_flags_b;
            immo_alt_flags_b = bVar6 | 4;
            immo_response_compute();
            bVar6 = 0x20;
            immo_alt_state = 0x20;
          }
          else {
            bVar6 = immo_disabled_authorize;
            if ((bVar6 & 1) == 0) {
              immo_auth_count_clear();
              immo_alt_timer_c = immo_alt_timer_c_reload3;
              bVar6 = immo_alt_flags_b;
              immo_alt_flags_b = bVar6 & 0xf7;
              bVar6 = immo_alt_flags_b;
              immo_alt_flags_b = bVar6 & 0xfb;
              DAT_00e611 = 0;
              DAT_00e610 = 0;
              DAT_00e60f = 0;
              DAT_00e60e = 0;
              DAT_00e60d = 0;
              immo_alt_rx_code = 0;
              immo_alt_apply_authorize();
              bVar6 = 0x30;
              immo_alt_state = 0x30;
            }
            else {
              bVar6 = immo_alt_flags_b;
              immo_alt_flags_b = bVar6 & 0xf7;
              bVar6 = immo_alt_flags_b;
              immo_alt_flags_b = bVar6 & 0xfb;
              if (((immo_alt_option & 4) == 0) && ((bVar6 & 1) != 0)) {
                bVar6 = immo_disabled_authorize;
                immo_disabled_authorize = bVar6 & 0xfe;
              }
              else {
                bVar6 = immo_disabled_authorize;
                immo_disabled_authorize = bVar6 | 1;
              }
              immo_alt_apply_authorize();
              bVar6 = 0x40;
              immo_alt_state = 0x40;
            }
          }
        }
      }
      else {
        immo_alt_timer_b = immo_alt_timer_b_reload;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xf7;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xfb;
        immo_alt_apply_authorize();
        bVar6 = 0x40;
        immo_alt_state = 0x40;
      }
    }
    else if (bVar6 == 0x10) {
      bVar6 = immo_alt_flags_a;
      if ((bVar6 & 1) == 0) {
        bVar6 = immo_alt_timer_c;
        if (bVar6 == 0) {
          bVar6 = immo_alt_flags_a;
          immo_alt_flags_a = bVar6 & 0xfe;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xf7;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xfb;
          immo_alt_apply_authorize();
          bVar6 = 0x40;
          immo_alt_state = 0x40;
        }
      }
      else {
        immo_alt_timer_c = immo_alt_timer_c_reload1;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xf7;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 | 4;
        immo_response_compute();
        bVar6 = 0x20;
        immo_alt_state = 0x20;
      }
    }
    else if (bVar6 == 0x20) {
      bVar6 = immo_alt_flags_b;
      if (((bVar6 & 0x10) != 0) &&
         ((bVar6 = immo_alt_flags_a, (bVar6 & 0x40) == 0 ||
          (bVar6 = immo_alt_flags_a, (bVar6 & 0x20) == 0)))) {
        immo_alt_timer_a = immo_alt_timer_a_reload;
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 | 0x40;
        uVar2 = immo_alt_flags_a;
        immo_alt_apply_authorize();
      }
      bVar6 = immo_alt_flags_b;
      if ((bVar6 & 0x10) == 0) {
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 & 0xdf;
      }
      else {
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 | 0x20;
      }
      cVar5 = immo_alt_timer_a;
      if (cVar5 == '\0') {
        immo_alt_apply_authorize();
      }
      uVar3 = immo_alt_challenge_lo;
      uVar4 = immo_alt_challenge_hi;
      cVar5 = immo_response_check(uVar3,uVar4);
      if (cVar5 == '\0') {
        bVar6 = immo_alt_timer_c;
        if (bVar6 == 0) {
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xf7;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xfb;
          immo_alt_timer_a = 0;
          immo_alt_apply_authorize();
          bVar6 = 0x40;
          immo_alt_state = 0x40;
        }
      }
      else {
        immo_alt_timer_c = immo_alt_timer_c_reload3;
        bVar6 = immo_disabled_authorize;
        immo_disabled_authorize = bVar6 & 0xfe;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xf7;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xfb;
        bVar1 = immo_alt_flags_a;
        if (((bVar1 & 1) != 0) &&
           (((bVar6 & 1) != 0 || (bVar6 = immo_integrity_flags, (bVar6 & 2) != 0)))) {
          uVar7 = 0;
          do {
            *(undefined1 *)((uint3)(uVar7 + 0xe620 & 0x3fff) + 0x108000) =
                 *(undefined1 *)((uint3)(uVar7 + 0xe60c & 0x3fff) + 0x108000);
            (&immo_secret_shadow_cpl)[uVar7] =
                 ~*(byte *)((uint3)(uVar7 + 0xe620 & 0x3fff) + 0x108000);
            *(undefined1 *)((uint3)(uVar7 + 0xe60c & 0x3fff) + 0x108000) = 0;
            bVar6 = (char)uVar7 + 1;
            uVar7 = (ushort)bVar6;
          } while (bVar6 < 6);
          immo_alt_check_stored();
        }
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0x7f;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xbf;
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 & 0xfe;
        immo_alt_apply_authorize();
        immo_alt_state = 0x30;
        bVar6 = immo_auth_level_eval();
      }
    }
    else if (bVar6 == 0x30) {
      cVar5 = '\0';
      for (uVar7 = 0; (byte)uVar7 < 6; uVar7 = (ushort)(byte)((byte)uVar7 + 1)) {
        if ((&immo_alt_rx_code)[uVar7] == (&immo_secret_shadow)[uVar7]) {
          cVar5 = cVar5 + '\x01';
        }
      }
      if (((cVar5 == '\x06') && (bVar6 = immo_alt_flags_b, (bVar6 & 0x20) != 0)) &&
         (bVar6 = immo_alt_flags_a, (bVar6 & 1) != 0)) {
        uVar7 = 0;
        do {
          (&immo_alt_rx_code)[uVar7] = 0;
          *(undefined1 *)((uint3)(uVar7 + 0xe620 & 0x3fff) + 0x108000) = 0;
          (&immo_secret_shadow_cpl)[uVar7] = ~*(byte *)((uint3)(uVar7 + 0xe620 & 0x3fff) + 0x108000)
          ;
          bVar6 = (char)uVar7 + 1;
          uVar7 = (ushort)bVar6;
        } while (bVar6 < 6);
        immo_alt_check_stored();
        bVar6 = immo_disabled_authorize;
        immo_disabled_authorize = bVar6 | 1;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xf7;
        bVar6 = immo_alt_flags_b;
        immo_alt_flags_b = bVar6 & 0xfb;
        immo_alt_flags_b = bVar6 & 0x7b;
        immo_alt_flags_b = bVar6 & 0x3b;
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 & 0xfe;
        bVar6 = 0x40;
        immo_alt_state = 0x40;
      }
      else {
        bVar6 = immo_alt_timer_c;
        if (bVar6 == 0) {
          bVar1 = immo_alt_flags_b;
          immo_alt_flags_b = bVar1 & 0xf7;
          bVar1 = immo_alt_flags_b;
          immo_alt_flags_b = bVar1 & 0xfb;
          immo_alt_state = 0x40;
        }
      }
    }
    else if (bVar6 == 0x40) {
      bVar6 = immo_alt_timer_b;
      if (((bVar6 == 0) && (bVar1 = immo_auth_counter, immo_auth_count_max <= bVar1)) &&
         (bVar1 = immo_alt_flags_a, (bVar1 & 0x80) == 0)) {
        immo_auth_count_dec();
        bVar6 = immo_alt_flags_a;
        immo_alt_flags_a = bVar6 | 0x80;
        bVar6 = immo_alt_flags_a;
      }
    }
    else if (bVar6 == 0x50) {
      bVar6 = immo_alt_timer_d;
      if (bVar6 == 0) {
        bVar6 = immo_disabled_authorize;
        immo_disabled_authorize = bVar6 | 1;
        bVar1 = immo_alt_flags_a;
        bVar6 = bVar1 & 0x10;
        if ((bVar1 & 0x10) != 0) {
          diag_event_counter_bump(3);
          bVar6 = immo_alt_flags_a;
          immo_alt_flags_a = bVar6 & 0xef;
          bVar6 = immo_alt_flags_a;
        }
      }
    }
    uVar7 = lib_axis_clip_flags;
    if ((uVar7 & 0x20) != 0) {
      bVar6 = immo_auth_grant();
    }
  }
  return bVar6;
}



//////// immo_alt_rx_unpack @ 13d618  size 464
// callers: 12ad5c

/* [med/b37] [med/immo] unpack immo line samples F69D-F6A0 into flags E60B/E612, rx code E60C,
   challenge E616/E618 (100ms) */

byte immo_alt_rx_unpack(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  
  bVar6 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 & 0xfb;
    }
    else {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 | 4;
    }
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 & 0xef;
    }
    else {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 | 0x10;
    }
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 & 0xfd;
    }
    else {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 | 2;
    }
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 & 0xf7;
    }
    else {
      bVar6 = immo_alt_flags_a;
      immo_alt_flags_a = bVar6 | 8;
    }
    uVar5 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar5 = PSW;
    if ((uVar5 & 0x40) == 0) {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 & 0xdf;
    }
    else {
      bVar6 = immo_alt_flags_b;
      immo_alt_flags_b = bVar6 | 0x20;
    }
    bVar1 = immo_alt_flags_a;
    bVar6 = bVar1 & 2;
    if ((bVar1 & 2) != 0) {
      bVar6 = immo_alt_flags_a;
      if ((((bVar6 & 1) == 0) && (bVar6 = immo_alt_flags_a, (bVar6 & 8) != 0)) &&
         (bVar6 = immo_alt_flags_b, (bVar6 & 0x10) != 0)) {
        bVar6 = immo_alt_flags_a;
        if ((bVar6 & 4) == 0) {
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 | 0x40;
          uVar2 = DAT_00f6a0;
          immo_alt_rx_code = uVar2;
          uVar2 = DAT_00f69f;
          DAT_00e60d = uVar2;
          uVar2 = DAT_00f69e;
          DAT_00e60e = uVar2;
          uVar2 = immo_alt_line_buf;
          DAT_00e60f = uVar2;
        }
        else {
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 | 0x80;
          uVar2 = DAT_00f6a0;
          DAT_00e610 = uVar2;
          uVar2 = DAT_00f69f;
          DAT_00e611 = uVar2;
        }
      }
      bVar6 = immo_alt_flags_b;
      if (((bVar6 & 0x80) != 0) && (bVar6 = immo_alt_flags_b, (bVar6 & 0x40) != 0)) {
        bVar6 = 0;
        for (uVar5 = 0; (byte)uVar5 < 6; uVar5 = (ushort)(byte)((byte)uVar5 + 1)) {
          bVar6 = bVar6 | (&immo_alt_rx_code)[uVar5];
        }
        if (bVar6 == 0) {
          bVar6 = immo_alt_flags_a;
          immo_alt_flags_a = bVar6 & 0xfe;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0x7f;
          bVar6 = immo_alt_flags_b;
          immo_alt_flags_b = bVar6 & 0xbf;
        }
        else {
          bVar6 = immo_alt_flags_a;
          immo_alt_flags_a = bVar6 | 1;
        }
      }
      bVar1 = immo_alt_flags_a;
      bVar6 = bVar1 & 8;
      if ((bVar1 & 8) == 0) {
        bVar1 = immo_alt_flags_b;
        bVar6 = bVar1 & 0x20;
        if ((bVar1 & 0x20) == 0) {
          bVar1 = immo_alt_flags_a;
          bVar6 = bVar1 & 4;
          if ((bVar1 & 4) == 0) {
            uVar2 = DAT_00f69f;
            uVar3 = DAT_00f6a0;
            bVar1 = DAT_00f69e;
            bVar6 = 0;
            immo_alt_challenge_lo = CONCAT11(uVar2,uVar3);
            immo_alt_challenge_hi = bVar1 & 0xf;
          }
        }
      }
    }
  }
  return bVar6;
}



//////// immo_alt_build_tx @ 13d7e8  size 230
// callers: 12afec

/* [med/b37] [med/immo] build immo response buffer F690-F696 from status bits and E5E2-E5EC */

ushort immo_alt_build_tx(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  
  uVar9 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    uVar9 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    uVar6 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar7 = PSW;
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    immo_alt_tx_status =
         (byte)((uVar9 & 0x40) >> 6) | (byte)(((uVar6 & 0x40) >> 6) << 1) |
         (byte)(((uVar7 & 0x40) >> 6) << 2);
    bVar1 = immo_alt_flags_b;
    if ((bVar1 & 4) != 0) {
      cVar3 = DAT_00e5e6;
      bVar1 = DAT_00e5e5;
      immo_alt_tx_buf = cVar3 << 4 | bVar1 >> 4;
      cVar3 = DAT_00e5e5;
      bVar1 = DAT_00e5e4;
      DAT_00f692 = cVar3 << 4 | bVar1 >> 4;
      cVar3 = DAT_00e5e4;
      bVar1 = DAT_00e5e3;
      DAT_00f693 = cVar3 << 4 | bVar1 >> 4;
      cVar3 = DAT_00e5e3;
      bVar1 = immo_challenge_buf;
      DAT_00f694 = cVar3 << 4 | bVar1 >> 4;
      bVar2 = immo_challenge_buf;
      uVar5 = immo_response_c;
      bVar1 = (byte)((ushort)bVar2 << 4) | (byte)((ushort)uVar5 >> 8);
      DAT_00f695 = bVar1;
      uVar4 = immo_response_c._0_1_;
      DAT_00f696 = uVar4;
      return CONCAT11((char)(((ushort)bVar2 << 4) >> 8),bVar1);
    }
    uVar4 = immo_alt_resp_alt;
    immo_alt_tx_buf = uVar4;
    uVar4 = DAT_00e5e8;
    DAT_00f692 = uVar4;
    uVar4 = DAT_00e5e9;
    DAT_00f693 = uVar4;
    uVar4 = DAT_00e5ea;
    DAT_00f694 = uVar4;
    uVar4 = DAT_00e5eb;
    DAT_00f695 = uVar4;
    bVar1 = DAT_00e5ec;
    uVar9 = (ushort)bVar1;
    DAT_00f696 = bVar1;
  }
  return uVar9;
}



//////// immo_alt_check_stored @ 13d8ce  size 146
// callers: 13cc9c 13d0e4 138a64

/* [med/b37] [med/immo] verify stored code E620-E625 vs complement E626-E62B, set E299 bits and
   E60B.0 */

byte immo_alt_check_stored(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  byte bVar4;
  bool bVar5;
  
  bVar2 = immo_option_byte & 0x20;
  if ((immo_option_byte & 0x20) != 0) {
    bVar5 = false;
    bVar4 = 0;
    for (uVar3 = 0; (byte)uVar3 < 6; uVar3 = (ushort)(byte)((byte)uVar3 + 1)) {
      bVar4 = bVar4 | *(byte *)(uVar3 + 0xe620);
      if ((&immo_secret_shadow_cpl)[uVar3] !=
          (byte)~*(byte *)((uint3)(uVar3 + 0xe620 & 0x3fff) + 0x108000)) {
        bVar5 = true;
      }
    }
    if (bVar5) {
      bVar2 = immo_integrity_flags;
      immo_integrity_flags = bVar2 | 2;
      bVar2 = immo_integrity_flags;
      bVar2 = bVar2 & 0xfe;
      immo_integrity_flags = bVar2;
    }
    else {
      bVar2 = immo_integrity_flags;
      immo_integrity_flags = bVar2 & 0xfd;
      bVar2 = immo_integrity_flags;
      if (bVar4 == 0) {
        bVar2 = immo_integrity_flags;
        immo_integrity_flags = bVar2 & 0xfe;
        bVar2 = immo_integrity_flags;
        bVar4 = immo_alt_flags_b;
        immo_alt_flags_b = bVar4 | 1;
        uVar1 = immo_alt_flags_b;
      }
      else {
        bVar2 = bVar2 | 1;
        immo_integrity_flags = bVar2;
        bVar4 = immo_alt_flags_b;
        immo_alt_flags_b = bVar4 & 0xfe;
        uVar1 = immo_alt_flags_b;
      }
    }
  }
  return bVar2;
}



//////// immo_alt_is_authorized @ 13d960  size 32
// callers: 129f7e 1296fc 12e874 128eac 13af90 128ee8

/* [high/b37] [high/immo] returns 1 if coded authorize byte E5D0==0x0F, else 0 (0xF0=locked) */

undefined1 immo_alt_is_authorized(void)

{
  char cVar1;
  
  cVar1 = immo_alt_authorize_code;
  if (cVar1 == -0x10) {
    return 0;
  }
  cVar1 = immo_alt_authorize_code;
  if (cVar1 == '\x0f') {
    return 1;
  }
  return 0;
}



//////// immo_alt_apply_authorize @ 13d980  size 92
// callers: 13d0e4

/* [med/b37] [med/immo] set E5D0 authorized(0x0F)/locked(0xF0) by timer E61A +
   immo_disabled_authorize, notify enable/telltale hooks */

void immo_alt_apply_authorize(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  char cVar4;
  
  uVar1 = immo_alt_authorize_code;
  immo_alt_authorize_prev = uVar1;
  cVar4 = immo_alt_timer_a;
  if ((cVar4 == '\0') && (bVar3 = immo_disabled_authorize, (bVar3 & 1) != 0)) {
    immo_alt_authorize_code = 0xf;
    cVar4 = immo_auth_complete_query();
    if (cVar4 == '\0') {
      cVar2 = immo_alt_authorize_prev;
      cVar4 = immo_alt_authorize_code;
      if (cVar2 != cVar4) {
        inj_force_off_wrap2();
        out_driver_reinit_request();
      }
    }
  }
  else {
    immo_alt_authorize_code = 0xf0;
    cVar4 = immo_auth_complete_query();
    if (cVar4 == '\0') {
      cVar2 = immo_alt_authorize_prev;
      cVar4 = immo_alt_authorize_code;
      if (cVar2 != cVar4) {
        out_driver_reinit_sync();
        inj_release_wrap();
        return;
      }
    }
  }
  return;
}



