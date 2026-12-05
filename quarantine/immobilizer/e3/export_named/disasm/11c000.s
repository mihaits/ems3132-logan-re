;;;; diag_immo_status_bits @ 11fd54  callers: 1234c8 11fdd6 122b0c 123254 1232cc 123f4e 12336c 122d3a 1231a2 12340a 122cae 11fe1e 123576
11fd54:  mov r4,0xe37c
11fd58:  cmp r4,#0x2
11fd5a:  jmpr cc_SLT,0x11fd60
11fd5c:  mov r5,#0x1
11fd5e:  jmpr cc_UC,0x11fd62
11fd60:  mov r5,#0x0
11fd62:  shl r5,#0x1
11fd64:  movb RL4,#0x0
11fd66:  bmov r4.0x0,0xfd6a.0xf
11fd6a:  orb RL4,RL5
11fd6c:  mov r5,0xe37c
11fd70:  cmp r5,#0x2
11fd72:  jmpr cc_SGE,0x11fd78
11fd74:  mov r2,#0x1
11fd76:  jmpr cc_UC,0x11fd7a
11fd78:  mov r2,#0x0
11fd7a:  shl r2,#0x2
11fd7c:  orb RL4,RL2
11fd7e:  jb 0xfd6a.0xf,0x11fd86
11fd82:  mov r5,#0x1
11fd84:  jmpr cc_UC,0x11fd88
11fd86:  mov r5,#0x0
11fd88:  shl r5,#0x3
11fd8a:  orb RL4,RL5
11fd8c:  rets

;;;; kwp_immo_access_check @ 11fd8e  callers: 1234c8 11fdd6 122b0c 11fe36 122a2a 123254 1226ae 1232cc 12336c 11fdcc 122d3a 1231a2 122fd6 12340a 11fe1e 1221c2 123576
11fd8e:  mov [-r0],r6
11fd90:  mov r6,r12
11fd92:  movbz r4,RL6
11fd94:  and r4,#0x40
11fd98:  jmpr cc_EQ,0x11fdaa
11fd9a:  calls 0x11fed4
11fd9e:  cmpb RL4,#0x0
11fda0:  jmpr cc_EQ,0x11fda6
11fda2:  movb RL4,#0x0
11fda4:  jmpr cc_UC,0x11fdc8
11fda6:  movb RL4,#0x1
11fda8:  jmpr cc_UC,0x11fdc8
11fdaa:  movbz r4,RL6
11fdac:  and r4,#0x20
11fdb0:  jmpr cc_EQ,0x11fdc6
11fdb2:  jnb 0xfd68.0x7,0x11fdc2
11fdb6:  calls 0x11fed4
11fdba:  cmpb RL4,#0x0
11fdbc:  jmpr cc_EQ,0x11fdc2
11fdbe:  movb RL4,#0x0
11fdc0:  jmpr cc_UC,0x11fdc8
11fdc2:  movb RL4,#0x1
11fdc4:  jmpr cc_UC,0x11fdc8
11fdc6:  movb RL4,#0x1
11fdc8:  mov r6,[r0+]
11fdca:  rets

;;;; kwp_immo_access_check_40 @ 11fdcc  callers: 
11fdcc:  mov r12,#0x40
11fdd0:  calls 0x11fd8e
11fdd4:  rets

;;;; kwp_immo_access_gate @ 11fdd6  callers: 
11fdd6:  calls 0x11fd54
11fdda:  movbz r4,RL4
11fddc:  and r4,#0x3
11fdde:  jmpr cc_EQ,0x11fde4
11fde0:  movb RL4,#0x0
11fde2:  rets
11fde4:  mov r12,#0x40
11fde8:  calls 0x11fd8e
11fdec:  rets

;;;; obd_cond_engine_run_keyon_noimmo @ 11fdee  callers: 
11fdee:  jb 0xfd1a.0xd,0x11fdf6
11fdf2:  jnb 0xfd1a.0xe,0x11fe06
11fdf6:  jnb 0xfd68.0x7,0x11fe06
11fdfa:  calls 0x11fed4
11fdfe:  cmpb RL4,#0x0
11fe00:  jmpr cc_NE,0x11fe06
11fe02:  movb RL4,#0x1
11fe04:  rets
11fe06:  movb RL4,#0x0
11fe08:  rets

;;;; obd_cond_immo_gate_a @ 11fe1e  callers: 
11fe1e:  calls 0x11fd54
11fe22:  movbz r4,RL4
11fe24:  and r4,#0x3
11fe26:  jmpr cc_EQ,0x11fe2c
11fe28:  movb RL4,#0x0
11fe2a:  rets
11fe2c:  mov r12,#0x40
11fe30:  calls 0x11fd8e
11fe34:  rets

;;;; obd_cond_immo_gate_b @ 11fe36  callers: 
11fe36:  mov r12,#0x40
11fe3a:  calls 0x11fd8e
11fe3e:  rets

;;;; immo_is_authorized @ 11fed4  callers: 11fdee 11fd8e
11fed4:  movb RL4,0x13e
11fed8:  andb RL4,#0x20
11fedc:  jmpr cc_NE,0x11fee6
11fede:  movb RL4,#0x0
11fee0:  bmov r4.0x0,0xfdfc.0x0
11fee4:  rets
11fee6:  movb RL4,0xe798
11feea:  andb RL4,#0x1
11feec:  rets

