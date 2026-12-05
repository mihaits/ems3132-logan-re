//////// immo_state_machine @ 1219c0  size 208
// callers: 1389e6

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
                  (sVar2 = immo_rx_code, sVar2 != immo_sentinel_virgin)) &&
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
            uVar4 = flags_fd16;
            if ((uVar4 & 2) == 0) {
              uVar4 = flags_fd16;
              flags_fd16 = uVar4 | 2;
              diag_event_counter_bump(2);
            }
          }
          else {
            uVar4 = flags_fd16;
            if ((uVar4 & 2) != 0) {
              uVar4 = flags_fd16;
              flags_fd16 = uVar4 & 0xfffd;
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



//////// immo_plausibility_task @ 121a90  size 268
// callers: 138a64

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
  if ((uVar5 & 0x400) == 0) goto LAB_121b8a;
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
                  goto LAB_121b4e;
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
LAB_121b4e:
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
LAB_121b8a:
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



//////// immo_is_passed @ 121b9c  size 8
// callers: 12cb7e 128658 1296fc 129f7e 13af90

/* [high/b15] getter: returns immo_flags(fd0e) bit4 (immo passed) */

ushort immo_is_passed(void)

{
  ushort uVar1;
  ushort in_r4;
  
  uVar1 = immo_flags;
  return in_r4 & 0xff00 | (uVar1 & 0x10) >> 4;
}



//////// immo_frame_decode @ 121ba4  size 568
// callers: 138732

/* [high/b15] decode immo bit frame from f89c; detect 0x1ff sync; assemble rx code into e5d4 */

ushort immo_frame_decode(void)

{
  ushort uVar1;
  undefined2 uVar2;
  byte bVar3;
  char cVar4;
  undefined2 in_r4;
  short sVar5;
  ushort uVar6;
  
  uVar6 = CONCAT11((char)((ushort)in_r4 >> 8),immo_option_byte) & 0xff20;
  if ((immo_option_byte & 0x20) == 0) {
    uVar6 = immo_line_sample_reg;
    immo_shift_reg = uVar6;
    uVar1 = immo_flags;
    if ((uVar1 & 0x200) != 0) {
      uVar1 = os_task_overrun;
      if ((uVar1 & 0x400) == 0) {
        bVar3 = immo_bit_count;
        uVar1 = immo_shift_reg_save;
        immo_shift_reg_save =
             uVar1 & (-0x3fff << 2 - (ushort)bVar3 | 0xc001U >> 0x10 - (2 - (ushort)bVar3));
        bVar3 = immo_bit_count;
        uVar6 = uVar6 << 8 - (ushort)bVar3;
        immo_shift_reg = uVar6;
        uVar1 = immo_shift_reg_save;
        immo_shift_reg = uVar6 | uVar1;
        cVar4 = immo_bit_count;
        immo_bit_count = cVar4 + '\b';
        uVar6 = immo_line_flags;
        if ((uVar6 & 1) == 0) {
          do {
            while( true ) {
              uVar6 = immo_flags;
              if (((uVar6 & 0x200) == 0) || (cVar4 = immo_bit_count, cVar4 == '\0'))
              goto switchD_121c6a_default;
              cVar4 = immo_bit_timer;
              if (cVar4 == '\0') {
                uVar6 = immo_flags;
                immo_flags = uVar6 | 0x20;
                uVar6 = immo_flags;
                immo_flags = uVar6 & 0xfffb;
                uVar6 = immo_flags;
                immo_flags = uVar6 & 0xfdff;
                goto switchD_121c6a_default;
              }
              immo_bit_timer = cVar4 + -1;
              cVar4 = immo_bit_count;
              immo_bit_count = cVar4 + -1;
              uVar6 = immo_shift_reg;
              immo_shift_reg = uVar6 << 1 | uVar6 >> 0xf;
              uVar1 = PSW;
              if ((uVar1 & 2) != 0) break;
              uVar6 = immo_line_flags;
              immo_line_flags = uVar6 & 0xfffd;
            }
            uVar1 = immo_line_flags;
          } while ((uVar1 & 2) != 0);
          cVar4 = immo_bit_count;
          immo_bit_count = cVar4 + '\x01';
          immo_shift_reg = uVar6 & 0x7fff | (uVar6 >> 0xf) << 0xf;
          uVar6 = immo_line_flags;
          immo_line_flags = uVar6 | 1;
          immo_bit_timer = 0x65;
        }
switchD_121c6a_default:
        while ((uVar6 = immo_flags, (uVar6 & 0x200) != 0 && (bVar3 = immo_bit_count, 2 < bVar3))) {
          uVar2 = immo_bit_state;
          switch(uVar2) {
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
            break;
          case 1:
            uVar6 = immo_shift_reg;
            immo_shift_reg = uVar6 << 1 | uVar6 >> 0xf;
            uVar1 = PSW;
            if ((uVar1 & 2) == 0) {
              immo_shift_reg = uVar6 & 0x7fff | (uVar6 >> 0xf) << 0xf;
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
            sVar5 = immo_get_bit();
            if (sVar5 == 0) {
              immo_rx_byte_count = 0;
              immo_rx_bit_count = 0;
              immo_bit_state = 3;
            }
            else {
              immo_bit_state = 7;
            }
            break;
          case 3:
            uVar6 = immo_get_bit();
            sVar5 = immo_rx_code;
            immo_rx_code = sVar5 << 1 | uVar6;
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
            uVar6 = immo_line_flags;
            if ((uVar6 & 0x20) == 0) {
              cVar4 = immo_bit_timer;
              if (cVar4 == '\0') {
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
          }
        }
        uVar6 = immo_shift_reg;
        immo_shift_reg_save = uVar6;
        return uVar6;
      }
      uVar6 = immo_frame_restart();
    }
  }
  return uVar6;
}



//////// immo_authorize_integrity_check @ 121ddc  size 134
// callers: 138210 137ce8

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
    if (bVar6 + 1 != (ushort)bVar1) goto LAB_121e0c;
    bVar6 = immo_authorize_coded_a1;
    uVar4 = engine_authorize_flags;
    if (bVar6 - 2 != (uVar4 & 1)) goto LAB_121e0c;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
  }
  else {
LAB_121e0c:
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
        goto LAB_121e4a;
      }
    }
  }
  uVar2 = PSW;
  PSW = uVar2 | 0x40;
LAB_121e4a:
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



//////// immo_init_reset @ 121e62  size 362
// callers: 12c7c0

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
    uVar5 = flags_fd16;
    flags_fd16 = uVar5 & 0xfffe;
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
    uVar5 = os_flags;
    if (((uVar5 & 0x2000) == 0) || ((cfg_opt_0339 & 1) == 0)) {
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
      if (((uVar5 & 0x400) == 0) && (uVar5 = flags_fd1e, (uVar5 & 0x1000) == 0)) {
        uVar5 = flags_fd16;
        flags_fd16 = uVar5 | 1;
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
              uVar5 = flags_fd16;
              if ((uVar5 & 4) == 0) {
                uVar4 = immo_key_count;
                uVar4 = lib_add_u8_sat(uVar4,1);
                immo_key_count = uVar4;
              }
              else {
                uVar5 = flags_fd16;
                flags_fd16 = uVar5 & 0xfffb;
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
              uVar5 = flags_fd16;
              if ((uVar5 & 4) == 0) {
                uVar4 = immo_key_count;
                uVar4 = lib_add_u8_sat(uVar4,1);
                immo_key_count = uVar4;
              }
              else {
                uVar5 = flags_fd16;
                flags_fd16 = uVar5 & 0xfffb;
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
      uVar5 = flags_fd16;
      flags_fd16 = uVar5 | 1;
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



//////// immo_clear_penalty @ 121fcc  size 70
// callers: 12cab4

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



//////// immo_authorize_set_both @ 122012  size 30
// callers: 137ce8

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



//////// immo_comm_request @ 122030  size 26
// callers: 12c8a2

/* [med/b15] request immo comm phase (immo_flags 0x2000, fd16.1, FUN_12ff16(2)) */

byte immo_comm_request(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = immo_option_byte & 0x20;
  if (bVar2 == 0) {
    uVar1 = immo_flags;
    immo_flags = uVar1 | 0x2000;
    uVar1 = flags_fd16;
    if ((uVar1 & 2) == 0) {
      uVar1 = flags_fd16;
      flags_fd16 = uVar1 | 2;
      bVar2 = diag_event_counter_bump(2);
    }
  }
  return bVar2;
}



//////// immo_force_authorized @ 12204a  size 28
// callers: 12cafc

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



//////// immo_key_on_manager @ 122066  size 490
// callers: 12c90c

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
  uVar7 = eep_status_flags;
  if ((uVar7 & 0x2000) == 0) {
    uVar7 = eep_status_flags;
    if (((uVar7 & 0x4000) != 0) && (uVar7 = eep_flags_fd48, (uVar7 & 8) == 0)) {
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
        uVar7 = flags_fd16;
        flags_fd16 = uVar7 | 4;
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
        goto LAB_12220a;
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
LAB_12220a:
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



//////// immo_set_learn_pending @ 122250  size 30
// callers: 122656 1296fc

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



//////// immo_compare_dispatch @ 12226e  size 36
// callers: 1219c0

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



//////// immo_learn_compare @ 122292  size 150
// callers: 12226e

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
        if (((sVar2 == sVar4) && ((sVar2 != immo_sentinel_virgin && (sVar2 != 0x7ff0)))) &&
           (sVar2 != 0)) {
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



//////// immo_compare_step @ 122328  size 192
// callers: 12226e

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



//////// immo_relearn_step @ 1223e8  size 102
// callers: 12226e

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



//////// immo_finalize @ 12244e  size 34
// callers: 122292 122328 1223e8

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



//////// immo_propagate_runflag @ 122470  size 12
// callers: 1219c0 121a90 121e62

/* [high/immo_full] immo_flags.0 -> fd14.0x8000 (immo-not-authorized flag for lamp driver) */

void immo_propagate_runflag(void)

{
  ushort uVar1;
  
  uVar1 = immo_flags;
  if ((uVar1 & 1) == 0) {
    uVar1 = immo_notauth_lamp_flag;
    immo_notauth_lamp_flag = uVar1 & 0x7fff;
    return;
  }
  uVar1 = immo_notauth_lamp_flag;
  immo_notauth_lamp_flag = uVar1 | 0x8000;
  return;
}



//////// immo_set_authorized @ 12247c  size 22
// callers: 122292 122328 12244e 121e62 1223e8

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



//////// immo_set_locked @ 122492  size 174
// callers: 122292 122328 1223e8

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



//////// immo_frame_restart @ 122540  size 48
// callers: 1219c0 122292 122328 121a90 12244e 121ba4 121e62 1223e8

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



//////// immo_get_bit @ 122570  size 52
// callers: 1225a4 121ba4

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



//////// immo_decode_edge @ 1225a4  size 102
// callers: 121ba4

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



//////// immo_eep_wipe_records @ 122656  size 190
// callers: 122492 122066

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



