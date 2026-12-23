/* FIS CPU V3.14, NP board U20 + U21. C-like text made by Ghidra 12.2, with names from ../tools/names.txt.
   A reading aid only: not compilable. The listing (.asm) is the reference.
   Names: F_<linear address>_<name>. DAT_0000_5086 is offset 4C86 in the data segment (0040).
   "BRANCH LOST" marks routines where Ghidra drops one branch, because the compiler jumps into the
   middle of an instruction there. Read those places in the listing. */

/* ==== F_F0000 f000:0000 */

undefined2 * __cdecl16far F_F0000(void)

{
  return (undefined2 *)&DAT_0000_1f16;
}


/* ==== F_F0011_set_required_nodes f000:0011 */

void __cdecl16near F_F0011_set_required_nodes(void)

{
  int iVar1;
  
  iVar1 = F_F011E_is_5900_family();
  DAT_0000_5406 = 0x20;
  DAT_0000_5407 = 0x21;
  if (iVar1 != 1) {
    DAT_0000_5408 = 0x22;
    DAT_0000_5409 = 0x24;
    DAT_0000_540a = 0x25;
  }
  return;
}


/* ==== F_F003F_read_model_switch f000:003f */

void __cdecl16far F_F003F_read_model_switch(void)

{
  byte bVar1;
  
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 0) {
    DAT_0000_2006 = (char *)0x1388;
    DAT_0000_2008 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 1) {
    DAT_0000_2006 = (char *)0x157c;
    DAT_0000_2008 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 2) {
    DAT_0000_2006 = (char *)0x15e0;
    DAT_0000_2008 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 3) {
    DAT_0000_2006 = (char *)s_Warning__memory_at_addr_0_modifi_0000_1af4 + 0x18;
    DAT_0000_2008 = 1;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 4) {
    DAT_0000_2006 = (char *)s_Warning__memory_at_addr_0_modifi_0000_1af4 + 0x19;
    DAT_0000_2008 = 1;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 5) {
    DAT_0000_2006 = (char *)s_CNT__________________0000_19aa + 4;
    DAT_0000_2008 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 6) {
    DAT_0000_2006 = (char *)s_PANEL_0000_1a10 + 2;
    DAT_0000_2008 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 7) {
    DAT_0000_2006 = (char *)0x173e;
    DAT_0000_2008 = 1;
  }
  return;
}


/* ==== F_F010F f000:010f */

undefined2 __cdecl16far F_F010F(void)

{
  return DAT_0000_2006;
}


/* ==== F_F011E_is_5900_family f000:011e */

undefined2 __cdecl16far F_F011E_is_5900_family(void)

{
  return DAT_0000_2008;
}


/* ==== F_F012D f000:012d */

void __cdecl16far F_F012D(void)

{
  F_FB440_strncpy((char *)&DAT_0000_1f16,(char *)0x40000c,8);
  F_FB440_strncpy((char *)0x401b1e,(char *)0x400015,8);
  F_FB440_strncpy((char *)0x401b26,(char *)0x40001e,8);
  return;
}


/* ==== F_F0175_main f000:0175 */

void __cdecl16near F_F0175_main(void)

{
  int iVar1;
  
  F_F02ED_cpu_init();
  F_F217D_scsi_init();
  F_F07AE_link_init();
  F_F0BD7_debug_puts(s_Initialize_0000_0427);
  F_F0B8C_debug_putc(0xd);
  F_F012D();
  F_F336F_set_first_poll(1);
  F_F003F_read_model_switch();
  F_F5BC1_init_image_board();
  F_F5DB8_photo_text(0,0,(undefined1 *)0x0,0);
  F_F917B_enable_tick();
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_F0AF1();
  }
  F_F0011_set_required_nodes();
  F_FAEA8_bus_init(' ');
  F_F4CB7_palette_init();
  F_F8C43_init_register_numbers();
  do {
    F_F86D4_bus_message();
    F_F223D_scsi_serve();
    F_F3B66_photo_status_check();
    F_F8F5E_timed_jobs();
    F_F56F7();
    F_F096C_link_poll();
  } while( true );
}


/* ==== F_F021B_serial_init f021:000b */

undefined2 __cdecl16far F_F021B_serial_init(void)

{
  out(0xffe9,0x40);
  out(0xf816,3);
  out(0xf814,0x4e);
  out(0xf812,0x10);
  return 0x10;
}


/* ==== F_F0243_interrupt_controller_init f021:0033 */

undefined4 __cdecl16near F_F0243_interrupt_controller_init(void)

{
  out(0xf800,0x13);
  out(0xf802,0xf8);
  out(0xf802,1);
  out(0xf802,0xff);
  return 0xf80200ff;
}


/* ==== F_F026B f021:005b */

undefined1 __cdecl16far F_F026B(void)

{
  out(0xf80e,0x36);
  out(0xf808,0);
  out(0xf808,0x60);
  return 0x60;
}


/* ==== F_F0295 f021:0085 */

undefined2 __cdecl16far F_F0295(void)

{
  out(0xf80e,0x76);
  out(0xf80a,0x20);
  out(0xf80a,0);
  return 0;
}


/* ==== F_F02B5 f021:00a5 */

undefined2 __cdecl16far F_F02B5(void)

{
  out(0xf80e,0xb6);
  out(0xf80c,0x20);
  out(0xf80c,0);
  return 0;
}


/* ==== F_F02D5_timers_init f021:00c5 */

void __cdecl16far F_F02D5_timers_init(void)

{
  F_F026B();
  F_F0295();
  F_F02B5();
  return;
}


/* ==== F_F02ED_cpu_init f021:00dd */

undefined2 __cdecl16far F_F02ED_cpu_init(void)

{
  undefined4 uVar1;
  
  out(0xfff2,0x92);
  out(0xfff4,0x73);
  out(0xffed,0);
  out(0xfff5,0x44);
  out(0xfff6,4);
  out(0xfffe,7);
  out(0xfff7,0x10);
  out(0xfffc,0xf8);
  out(0xfffb,0x20);
  out(0xfffa,0);
  out(0xfff8,0x10);
  out(0xfff9,8);
  out(0xfffd,0xf);
  out(0xfff0,0);
  F_F021B_serial_init();
  uVar1 = F_F0243_interrupt_controller_init();
  return (int)uVar1;
}


/* ==== F_F0360 f036:0000 */

undefined2 __cdecl16far F_F0360(void)

{
  out(0x160,1);
  out(0x160,0);
  return 0;
}


/* ==== F_F0371_delay f036:0011 */

void __cdecl16far F_F0371_delay(int param_1)

{
  do {
    F_F0393();
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return;
}


/* ==== F_F0380 f036:0020 */

void __cdecl16far F_F0380(int param_1)

{
  do {
    F_F0503();
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return;
}


/* ==== F_F0393 f036:0033 */

void __cdecl16near F_F0393(void)

{
  return;
}


/* ==== F_F0503 f036:01a3 */

void __cdecl16near F_F0503(void)

{
  return;
}


/* ==== F_F0513_isr_F8_tick f036:01b3 */

undefined4 __cdecl16near F_F0513_isr_F8_tick(void)

{
  undefined2 in_AX;
  undefined2 in_DX;
  
  F_F905A_tick_5ms();
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F0535 f036:01d5 */

undefined4 __cdecl16near F_F0535(void)

{
  undefined2 in_AX;
  undefined2 in_DX;
  
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F054C_isr_FA_link f036:01ec */

undefined4 __cdecl16near F_F054C_isr_FA_link(void)

{
  undefined2 in_AX;
  undefined2 in_DX;
  
  F_F08EB();
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F056E f036:020e */

undefined4 __cdecl16near F_F056E(void)

{
  byte bVar1;
  undefined2 in_AX;
  undefined2 in_DX;
  
  bVar1 = in(0xf802);
  out(0xf802,bVar1 | 8);
  out(0xf800,0x20);
  bVar1 = in(0xf802);
  out(0xf802,bVar1 | 8);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F0599 f036:0239 */

undefined4 __cdecl16near F_F0599(void)

{
  undefined2 in_AX;
  undefined2 in_DX;
  
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F05B0_isr_FD_scsi f036:0250 */

undefined4 __cdecl16near F_F05B0_isr_FD_scsi(void)

{
  undefined2 in_AX;
  undefined2 in_DX;
  
  F_F22D7_scsi_interrupt();
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F05D2 f036:0272 */

undefined4 __cdecl16near F_F05D2(void)

{
  undefined2 in_AX;
  undefined2 in_DX;
  
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F05E9_isr_FF_frame_end f036:0289 */

undefined4 __cdecl16near F_F05E9_isr_FF_frame_end(void)

{
  undefined1 uVar1;
  undefined2 in_AX;
  int iVar2;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  undefined2 in_DX;
  
  iVar2 = F_FA221();
  if (((iVar2 == 0) && (iVar2 = F_FA242(), iVar2 == 0)) && (iVar2 = F_FA1DF(), iVar2 == 0)) {
    F_F571A(1);
    goto LAB_f000_071e;
  }
  iVar2 = F_FA1DF();
  if (iVar2 == 1) {
    DAT_0000_0432 = DAT_0000_0432 + 1;
    uVar1 = F_FA200();
    if (CONCAT11(extraout_AH,uVar1) != (uint)DAT_0000_0432) goto LAB_f000_071e;
    F_FA1CD(0);
    F_F56AA_frame_interrupt_off();
    F_F57B6_port218_bit0_off();
    F_F51AF_set_memory_mode(1);
    F_F571A(1);
    F_F579E_port218_bit0_on();
  }
  else {
    iVar2 = F_FA221();
    if (iVar2 != 1) {
      iVar2 = F_FA242();
      if (iVar2 == 1) {
        DAT_0000_0433 = DAT_0000_0433 + 1;
        uVar1 = F_FA284();
        if (CONCAT11(extraout_AH_02,uVar1) == (uint)DAT_0000_0433) {
          F_FA230(0);
          F_F56AA_frame_interrupt_off();
          F_F57B6_port218_bit0_off();
          F_F502B_lut_wide();
          F_F571A(1);
          F_F579E_port218_bit0_on();
          DAT_0000_0433 = 0;
        }
        else if (DAT_0000_0433 == 1) {
          F_F51AF_set_memory_mode(0);
        }
      }
      goto LAB_f000_071e;
    }
    DAT_0000_0432 = DAT_0000_0432 + 1;
    uVar1 = F_FA263();
    if (CONCAT11(extraout_AH_00,uVar1) != (uint)DAT_0000_0432) {
      uVar1 = F_FA263();
      if (CONCAT11(extraout_AH_01,uVar1) - 1U == (uint)DAT_0000_0432) {
        F_F0360();
      }
      goto LAB_f000_071e;
    }
    F_FA20F(0);
    F_FA230(1);
    F_F57CE_port218_bit1_off();
  }
  DAT_0000_0432 = 0;
LAB_f000_071e:
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F072D f036:03cd */

undefined2 __cdecl16near F_F072D(void)

{
  undefined2 in_AX;
  
  return in_AX;
}


/* ==== F_F073B f036:03db */

undefined2 __cdecl16near F_F073B(void)

{
  undefined2 in_AX;
  
  return in_AX;
}


/* ==== F_F0749 f036:03e9 */

/* WARNING: Instruction at (ram,0x000f0787) overlaps instruction at (ram,0x000f0786)
    */

void __cdecl16far F_F0749(byte param_1)

{
  byte bVar1;
  
  bVar1 = param_1 >> 4;
  if (9 < bVar1) {
    bVar1 = bVar1 + 0x37;
  }
  F_F0B8C_debug_putc(bVar1 + 0x30);
  bVar1 = param_1 & 0xf;
  if (9 < bVar1) {
    bVar1 = bVar1 + 0x37;
  }
  F_F0B8C_debug_putc(bVar1 + 0x30);
  F_F0B8C_debug_putc(0xd);
  return;
}


/* ==== F_F079E_read_S1 f074:005e */

undefined1 __cdecl16far F_F079E_read_S1(void)

{
  undefined1 uVar1;
  
  uVar1 = in(0x302);
  return uVar1;
}


/* ==== F_F07AE_link_init f074:006e */

undefined2 __cdecl16far F_F07AE_link_init(void)

{
  byte bVar1;
  
  DAT_0000_280a = 0;
  DAT_0000_280c = 0;
  DAT_0000_280e = 0;
  uRam000003e8 = 0x3c;
  uRam000003ea = 0xf051;
  out(0x306,0xc3);
  out(0x306,9);
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0xfb);
  out(0x142,0);
  out(0x142,0);
  out(0x142,0);
  out(0x142,0x40);
  out(0x142,0x4e);
  out(0x142,0x37);
  return 0x37;
}


/* ==== F_F081D f074:00dd */

undefined2 __cdecl16far F_F081D(void)

{
  return DAT_0000_280e;
}


/* ==== F_F082C f074:00ec */

undefined2 __cdecl16far F_F082C(undefined1 *param_1)

{
  undefined2 uVar1;
  
  if (DAT_0000_280e == 0) {
    uVar1 = 0;
  }
  else {
    *param_1 = *(undefined1 *)(DAT_0000_280a + 0x200a);
    DAT_0000_280e = DAT_0000_280e + -1;
    DAT_0000_280a = DAT_0000_280a + 1;
    if (DAT_0000_280a == 0x400) {
      DAT_0000_280a = 0;
    }
    uVar1 = 1;
  }
  return uVar1;
}


/* ==== F_F086A f074:012a */

undefined2 __cdecl16far F_F086A(undefined1 param_1)

{
  byte bVar1;
  undefined2 uVar2;
  int local_4;
  
  bVar1 = in(0x304);
  if ((bVar1 & 1) == 0) {
    for (local_4 = 0; local_4 < 0x7fff; local_4 = local_4 + 1) {
      bVar1 = in(0x304);
      if ((bVar1 & 1) != 0) goto LAB_f000_087d;
    }
    uVar2 = 0;
  }
  else {
LAB_f000_087d:
    out(0x300,param_1);
    uVar2 = 1;
  }
  return uVar2;
}


/* ==== F_F08A9_link_send f074:0169 */

undefined2 __cdecl16far F_F08A9_link_send(undefined4 param_1,uint param_2)

{
  undefined2 uVar1;
  uint local_4;
  
  local_4 = 0;
  while( true ) {
    if (param_2 <= local_4) {
      return 1;
    }
    uVar1 = F_F086A((char)*(undefined2 *)((int)param_1 + local_4));
    if ((char)uVar1 == '\0') break;
    local_4 = local_4 + 1;
  }
  return 0;
}


/* ==== F_F08EB f074:01ab */

void __cdecl16far F_F08EB(void)

{
  undefined1 uVar1;
  int iVar2;
  uint local_6;
  
  uVar1 = in(0x300);
  if (DAT_0000_280c == 0x3ff) {
    local_6 = 0;
  }
  else {
    local_6 = DAT_0000_280c + 1;
  }
  if (DAT_0000_280a == local_6) {
    iVar2 = *(byte *)(DAT_0000_280a + 0x200d) + 5;
    DAT_0000_280a = DAT_0000_280a + iVar2;
    DAT_0000_280e = DAT_0000_280e - iVar2;
    if (0x3ff < DAT_0000_280a) {
      DAT_0000_280a = DAT_0000_280a - 0x400;
    }
  }
  *(undefined1 *)(DAT_0000_280c + 0x200a) = uVar1;
  DAT_0000_280c = DAT_0000_280c + 1;
  if (DAT_0000_280c == 0x400) {
    DAT_0000_280c = 0;
  }
  DAT_0000_280e = DAT_0000_280e + 1;
  return;
}


/* ==== F_F096C_link_poll f074:022c */

void __cdecl16far F_F096C_link_poll(void)

{
  uint uVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  uint local_6;
  char local_3;
  
  uVar1 = F_F081D();
  if (uVar1 != 0) {
    for (local_6 = 0; local_6 < uVar1; local_6 = local_6 + 1) {
      uVar2 = F_F082C((char *)CONCAT22(unaff_SS,&local_3));
      if ((char)uVar2 == '\x01') {
        if (DAT_0000_0434 == 0) {
          if (local_3 == '@') goto LAB_f000_0a1d;
        }
        else {
          if (DAT_0000_0434 == 4) {
            DAT_0000_200e = local_3;
            DAT_0000_0436 = CONCAT11(local_3,DAT_0000_200d);
          }
          else {
            if (4 < DAT_0000_0434) {
              if (DAT_0000_0436 == 0) {
                DAT_0000_0434 = 0;
              }
              else {
                DAT_0000_0436 = DAT_0000_0436 + -1;
                if (DAT_0000_0436 != 0) goto LAB_f000_0a1d;
                ((undefined *)&DAT_0000_200a)[DAT_0000_0434] = local_3;
                DAT_0000_0434 = 0;
                DAT_0000_0436 = 0;
                F_F1B9A_link_message((undefined2 *)&DAT_0000_200a);
              }
              goto LAB_f000_0a2c;
            }
LAB_f000_0a1d:
            ((undefined *)&DAT_0000_200a)[DAT_0000_0434] = local_3;
          }
          DAT_0000_0434 = DAT_0000_0434 + 1;
        }
      }
LAB_f000_0a2c:
    }
  }
  return;
}


/* ==== F_F0A3F f074:02ff */

undefined2 __cdecl16far F_F0A3F(void)

{
  bool bVar1;
  byte bVar2;
  int local_6;
  int local_4;
  
  out(0x306,0xd);
  local_4 = 0;
  do {
    if (5 < local_4) {
      out(0x306,0xc);
      F_F08A9_link_send(0x400038,6);
      return 1;
    }
    F_F0BD7_debug_puts(s_Write_0000_043f);
    F_F0B8C_debug_putc(0xd);
    out(0x300,0);
    bVar2 = in(0x304);
    if ((bVar2 & 8) == 0) {
      bVar1 = false;
      for (local_6 = 0; local_6 < 5000; local_6 = local_6 + 1) {
        F_F0371_delay(10);
        bVar2 = in(0x304);
        if ((bVar2 & 8) != 0) {
          bVar1 = true;
          break;
        }
      }
      if (!bVar1) {
        out(0x306,0xc);
        return 0;
      }
    }
    local_4 = local_4 + 1;
  } while( true );
}


/* ==== F_F0AF1 f074:03b1 */

undefined2 __cdecl16far F_F0AF1(void)

{
  undefined2 uVar1;
  int local_4;
  
  F_F0371_delay(10000);
  F_F0371_delay(10000);
  F_F0371_delay(10000);
  F_F0371_delay(10000);
  F_F0371_delay(10000);
  F_F0371_delay(10000);
  local_4 = 0;
  while( true ) {
    if (0xf < local_4) {
      F_F0BD7_debug_puts(0x400048);
      F_F0B8C_debug_putc(0xd);
      return 0;
    }
    uVar1 = F_F0A3F();
    if ((char)uVar1 == '\x01') break;
    F_F0371_delay(10000);
    local_4 = local_4 + 1;
  }
  F_F0BD7_debug_puts(0x400045);
  F_F0B8C_debug_putc(0xd);
  return 1;
}


/* ==== F_F0B8C_debug_putc f074:044c */

undefined2 __cdecl16far F_F0B8C_debug_putc(undefined1 param_1)

{
  byte bVar1;
  int local_4;
  
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0x80) == 0x80) {
    bVar1 = in(0x142);
    if ((bVar1 & 1) != 0) {
LAB_f000_0bab:
      out(0x140,param_1);
      return 1;
    }
    for (local_4 = 0; local_4 < 0x7fff; local_4 = local_4 + 1) {
      bVar1 = in(0x142);
      if ((bVar1 & 1) != 0) goto LAB_f000_0bab;
    }
  }
  return 0;
}


/* ==== F_F0BD7_debug_puts f074:0497 */

undefined2 __cdecl16far F_F0BD7_debug_puts(undefined4 param_1)

{
  undefined2 uVar1;
  int local_4;
  
  local_4 = 0;
  while( true ) {
    uVar1 = (undefined2)((ulong)param_1 >> 0x10);
    if (*(char *)((int)param_1 + local_4) == '\0') {
      return 1;
    }
    uVar1 = F_F0B8C_debug_putc((char)*(undefined2 *)((int)param_1 + local_4));
    if ((char)uVar1 == '\0') break;
    local_4 = local_4 + 1;
  }
  return 0;
}


/* ==== F_F0C23 f074:04e3 */

void __cdecl16far F_F0C23(undefined2 param_1)

{
  DAT_0000_2810 = param_1;
  return;
}


/* ==== F_F0C35 f074:04f5 */

undefined2 __cdecl16far F_F0C35(void)

{
  return DAT_0000_2810;
}


/* ==== F_F0C44 f0c4:0004 */

void __cdecl16far F_F0C44(undefined4 param_1)

{
  uint uVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  F_F9FB0(*(byte *)((int)param_1 + 5) & 1);
  if ((*(byte *)((int)param_1 + 5) & 0x40) == 0) {
    uVar1 = F_F9899();
    uVar1 = uVar1 & 0xfb;
  }
  else {
    uVar1 = F_F9899();
    uVar1 = uVar1 | 4;
  }
  F_F987D(uVar1);
  return;
}


/* ==== F_F0C84 f0c4:0044 */

void __cdecl16far F_F0C84(undefined4 param_1)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  char cVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  undefined2 in_DX;
  undefined2 *puVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 unaff_SS;
  undefined2 local_3a [24];
  undefined2 *local_a;
  undefined2 uStack_8;
  int local_6;
  int local_4;
  
  puVar7 = (undefined2 *)&DAT_0000_1b38;
  puVar4 = local_3a;
  for (iVar6 = 0x18; iVar6 != 0; iVar6 = iVar6 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar7;
    puVar7 = puVar7 + 1;
    *puVar2 = *puVar1;
  }
  puVar4 = F_F0000();
  _local_a = (undefined2 *)CONCAT22(in_DX,puVar4);
  uVar8 = (undefined2)((ulong)param_1 >> 0x10);
  iVar6 = (int)param_1;
  cVar3 = *(char *)(iVar6 + 5);
  if (cVar3 == '\x01') {
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar4 + 0x18),(undefined2 *)0x400082,8);
    local_4 = 2;
  }
  else if (cVar3 == '\x02') {
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar4 + 0xc),(undefined2 *)0x40008b,8);
    local_4 = 1;
  }
  else if (cVar3 == '\x10') {
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar4 + 0x3c),(undefined2 *)0x400094,8);
    local_4 = 5;
  }
  else if (cVar3 == '\x11') {
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar4 + 0x60),(undefined2 *)s_3rd_ST_0000_049d,8);
    local_4 = 8;
  }
  else {
    if (cVar3 != '\x12') {
      return;
    }
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar4 + 0x30),(undefined2 *)0x4000a6,8);
    local_4 = 4;
  }
  uVar9 = (undefined2)((ulong)_local_a >> 0x10);
  puVar4 = (undefined2 *)_local_a;
  *(undefined1 *)(puVar4 + local_4 * 0xc + 4) = 0x56;
  *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 9) = 0x65;
  *(undefined1 *)(puVar4 + local_4 * 0xc + 5) = 0x72;
  *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 0xb) = *(undefined1 *)(iVar6 + 0xb);
  *(undefined1 *)(puVar4 + local_4 * 0xc + 6) = 0x2e;
  *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 0xd) = *(undefined1 *)(iVar6 + 0xd);
  *(undefined1 *)(puVar4 + local_4 * 0xc + 7) = *(undefined1 *)(iVar6 + 0xe);
  *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 0xf) = 0x20;
  *(undefined1 *)(puVar4 + local_4 * 0xc + 8) = *(undefined1 *)(iVar6 + 0x2a);
  *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 0x11) = *(undefined1 *)(iVar6 + 0x2b);
  *(undefined1 *)(puVar4 + local_4 * 0xc + 9) = 0x2f;
  *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 0x15) = 0x2f;
  *(undefined1 *)(puVar4 + local_4 * 0xc + 0xb) = *(undefined1 *)(iVar6 + 0x18);
  *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 0x17) = *(undefined1 *)(iVar6 + 0x19);
  local_6 = 0;
  while ((local_6 < 0xc &&
         (iVar5 = F_FB284((char *)CONCAT22(uVar8,(char *)(iVar6 + 0x14)),
                          (char *)CONCAT22(local_3a[local_6 * 2 + 1],(char *)local_3a[local_6 * 2]),
                          3), iVar5 != 0))) {
    local_6 = local_6 + 1;
  }
  local_6 = local_6 + 1;
  uVar8 = (undefined2)((ulong)_local_a >> 0x10);
  puVar4 = (undefined2 *)_local_a;
  *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 0x13) = 0x30;
  *(undefined1 *)(puVar4 + local_4 * 0xc + 10) = 0x20;
  if (local_6 < 10) {
    local_6._0_1_ = (char)local_6 + '0';
  }
  else {
    *(undefined1 *)((int)puVar4 + local_4 * 0x18 + 0x13) = 0x31;
    local_6._0_1_ = (char)local_6 + '&';
  }
  *(char *)(puVar4 + local_4 * 0xc + 10) = (char)local_6;
  return;
}


/* ==== F_F0F3A f0c4:02fa */

void __cdecl16far F_F0F3A(undefined4 param_1)

{
  char *pcVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  bool bVar6;
  
  bVar6 = true;
  pcVar5 = (char *)0x322;
  iVar4 = 10;
  do {
    if (iVar4 == 0) break;
    iVar4 = iVar4 + -1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
    bVar6 = *(char *)((int)param_1 + 5) == *pcVar1;
  } while (!bVar6);
  if (!bVar6) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(pcVar5 + (0x12 - iVar4))) {
  case 0xf0f80:
    iVar4 = 0;
    goto LAB_f000_0f82;
  case 0xf0f8b:
    iVar4 = 1;
LAB_f000_0f82:
    F_F97F4(iVar4);
    return;
  case 0xf0f90:
    if (DAT_0000_044e != 1) {
      return;
    }
    uVar2 = 4;
    goto LAB_f000_0f9d;
  case 0xf0fad:
    if (DAT_0000_044e != 1) {
      return;
    }
    uVar2 = 2;
LAB_f000_0f9d:
    F_FAE6B_bus_send_4(4,uVar2);
    return;
  case 0xf0fbc:
    F_F9757(0);
    uVar3 = F_F9899();
    F_F987D(uVar3 & 0xfe);
    F_F1106(1);
    DAT_0000_044e = 0;
    return;
  case 0xf0fe6:
    F_F9757(1);
    uVar3 = F_F9899();
    F_F987D(uVar3 | 1);
    F_F1106(1);
    DAT_0000_044e = 1;
    return;
  case 0xf100f:
    F_F98A8(0);
    iVar4 = F_F9769();
    if (iVar4 != 1) {
      return;
    }
    uVar2 = 0x22;
    break;
  case 0xf1028:
    F_F98A8(1);
    iVar4 = F_F9769();
    if (iVar4 != 1) {
      return;
    }
    uVar2 = 0x24;
    break;
  case 0xf1042:
    iVar4 = F_F9769();
    if (iVar4 != 1) {
      return;
    }
    uVar2 = 0x11;
    break;
  case 0xf1051:
    iVar4 = F_F9769();
    if (iVar4 != 1) {
      return;
    }
    uVar2 = 0x10;
  }
  F_FAE3A_bus_send_2(uVar2);
  return;
}


/* ==== F_F106A f0c4:042a */

void __cdecl16far F_F106A(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = CONCAT11(*(undefined1 *)((int)param_1 + 6),*(undefined1 *)((int)param_1 + 5));
  if (iVar1 == 0x404) {
    uVar2 = 0;
  }
  else {
    if (iVar1 != 0x505) {
      if (iVar1 == 0x606) {
        F_FA1B1(0);
        return;
      }
      if (iVar1 == 0x1010) {
        uVar2 = 9;
      }
      else {
        if (iVar1 != 0x1111) {
          return;
        }
        uVar2 = 10;
      }
      F_F9861(uVar2);
      return;
    }
    uVar2 = 1;
  }
  F_FA109(uVar2);
  return;
}


/* ==== F_F10D7 f0c4:0497 */

void __cdecl16far F_F10D7(undefined4 param_1)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  if (*(char *)((int)param_1 + 5) == '<') {
    uVar1 = 0;
  }
  else {
    if (*(char *)((int)param_1 + 5) != '=') {
      return;
    }
    uVar1 = 1;
  }
  F_FA0D1(uVar1);
  return;
}


/* ==== F_F1106 f0c4:04c6 */

void __cdecl16far F_F1106(undefined2 param_1)

{
  DAT_0000_0450 = param_1;
  return;
}


/* ==== F_F1118 f0c4:04d8 */

undefined2 __cdecl16far F_F1118(void)

{
  return DAT_0000_0450;
}


/* ==== F_F1127 f0c4:04e7 */

int __cdecl16far F_F1127(undefined2 *param_1)

{
  undefined2 *puVar1;
  uint uVar2;
  undefined2 uVar3;
  undefined2 *puVar4;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  puVar1 = (undefined2 *)param_1;
  uVar2 = *(byte *)((int)puVar1 + 5) - 0x10;
  if (uVar2 < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x50c)) {
    case 0xf1156:
      DAT_0000_2df4 = 1;
      DAT_0000_2df5 = 0xe0;
      puVar4 = (undefined2 *)CONCAT22(uVar3,puVar1 + 3);
      puVar1 = (undefined2 *)0x29f6;
      break;
    case 0xf1174:
      DAT_0000_2dfa = 1;
      DAT_0000_2dfb = 0xe1;
      puVar4 = (undefined2 *)CONCAT22(uVar3,puVar1 + 3);
      puVar1 = (undefined2 *)0x29fc;
      break;
    case 0xf1192:
      DAT_0000_2e00 = 1;
      DAT_0000_2e01 = 0xe2;
      puVar4 = (undefined2 *)CONCAT22(uVar3,puVar1 + 3);
      puVar1 = (undefined2 *)0x2a02;
      break;
    case 0xf11b0:
      DAT_0000_2e06 = 1;
      DAT_0000_2e07 = 0xe3;
      puVar4 = (undefined2 *)CONCAT22(uVar3,puVar1 + 3);
      puVar1 = (undefined2 *)0x2a08;
      break;
    case 0xf11ce:
      DAT_0000_2e0c = 1;
      DAT_0000_2e0d = 0xe4;
      puVar4 = (undefined2 *)CONCAT22(uVar3,puVar1 + 3);
      puVar1 = (undefined2 *)0x2a0e;
    }
    puVar1 = F_FB2B2_memcpy((undefined2 *)CONCAT22(0x40,puVar1),puVar4,4);
  }
  return (int)puVar1;
}


/* ==== F_F11F7 f0c4:05b7 */

void __cdecl16far F_F11F7(undefined4 param_1)

{
  byte bVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  bVar1 = *(byte *)(iVar2 + 6);
  if ((*(byte *)(iVar2 + 6) & 0xf0) == 0xf0) {
    if ((bVar1 & 0xf0) == 0xf0) {
      if ((*(char *)(iVar2 + 7) == '\x1d') || (*(char *)(iVar2 + 7) == '\x1f')) {
        uVar3 = 0;
      }
      else {
        if (*(char *)(iVar2 + 7) != '\x1e') {
          return;
        }
        uVar3 = 1;
      }
      F_F99B5(uVar3);
    }
  }
  else if (bVar1 < 7) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)bVar1 * 2 + 0x5e5)) {
    case 0xf1233:
      iVar2 = 1;
      break;
    case 0xf123e:
      iVar2 = 2;
      break;
    case 0xf1243:
      iVar2 = 3;
      break;
    case 0xf1248:
      iVar2 = 4;
      break;
    case 0xf124d:
      iVar2 = 5;
      break;
    case 0xf1252:
      iVar2 = 0;
      break;
    case 0xf1256:
      iVar2 = 6;
    }
    F_F9778(iVar2);
  }
  return;
}


/* ==== F_F1290 f0c4:0650 */

uint __cdecl16far F_F1290(undefined4 param_1)

{
  byte *pbVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  undefined2 uVar6;
  bool bVar7;
  
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  iVar4 = (int)param_1;
  if (*(char *)(iVar4 + 6) == '\x01') {
    bVar7 = true;
    pbVar5 = (byte *)0x67f;
    iVar3 = 0xc;
    do {
      if (iVar3 == 0) break;
      iVar3 = iVar3 + -1;
      pbVar1 = pbVar5;
      pbVar5 = pbVar5 + 1;
      bVar7 = *(byte *)(iVar4 + 5) == *pbVar1;
    } while (!bVar7);
    if (!bVar7) {
      return (uint)*(byte *)(iVar4 + 5);
    }
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(pbVar5 + (0x16 - iVar3))) {
    case 0xf12e3:
      uVar6 = 1;
      break;
    case 0xf12e8:
      uVar6 = 3;
      break;
    case 0xf12ed:
      uVar6 = 5;
      break;
    case 0xf12f2:
      uVar6 = 4;
      break;
    case 0xf12f7:
      uVar6 = 2;
      break;
    case 0xf12fc:
      uVar6 = 7;
      break;
    case 0xf1301:
      uVar6 = 8;
      break;
    case 0xf1306:
      uVar6 = 0x80;
      break;
    case 0xf130b:
      uVar6 = 0;
    }
  }
  else {
    if (*(char *)(iVar4 + 5) != '\a') {
      return 0x40;
    }
    if (*(byte *)(iVar4 + 6) != 6) {
      return (uint)*(byte *)(iVar4 + 6);
    }
    uVar6 = 0xa6;
  }
  uVar2 = F_F9861(uVar6);
  return uVar2;
}


/* ==== F_F1332 f0c4:06f2 */
/* BRANCH LOST at F0C4:0750 (other way: sub ax, ax) */

void __cdecl16far F_F1332(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  if (*(char *)(iVar2 + 5) == '\x01') {
    if (*(char *)(iVar2 + 6) == '\0') {
      uVar1 = F_F9899();
      uVar1 = uVar1 & 0xfd;
    }
    else {
      uVar1 = F_F9899();
      uVar1 = uVar1 | 2;
    }
    F_F987D(uVar1);
  }
  else if (*(char *)(iVar2 + 5) == '\x02') {
    if (*(char *)(iVar2 + 6) == '\0') {
      uVar3 = 1;
    }
    else if (*(char *)(iVar2 + 6) == '\x01') {
      uVar3 = 2;
    }
    else {
      uVar3 = 0;
    }
    F_F97D8(uVar3);
  }
  return;
}


/* ==== F_F139E f0c4:075e */

void __cdecl16far F_F139E(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  cVar1 = *(char *)((int)param_1 + 6);
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else if (cVar1 == '\x01') {
    uVar2 = 2;
  }
  else {
    if (cVar1 != '\x02') {
      return;
    }
    uVar2 = 1;
  }
  F_F9F40(uVar2);
  return;
}


/* ==== F_F13D5 f0c4:0795 */
/* BRANCH LOST at F0C4:07B4 (other way: sub ax, ax) */

void __cdecl16far F_F13D5(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  cVar1 = *(char *)((int)param_1 + 6);
  if (cVar1 == '\0') {
    uVar2 = 1;
  }
  else {
    if (cVar1 != '\x01') {
      return;
    }
    uVar2 = 0;
  }
  F_F9715(uVar2);
  return;
}


/* ==== F_F1402 f0c4:07c2 */

void __cdecl16far F_F1402(undefined4 param_1)

{
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  uint *puVar4;
  uint *puVar5;
  undefined2 uVar6;
  undefined2 unaff_SS;
  uint local_28a [320];
  char local_9;
  uint local_8;
  uint local_6;
  uint local_4;
  
  puVar4 = (uint *)&DAT_0000_1b68;
  puVar5 = local_28a;
  for (iVar3 = 0x140; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar2 = puVar5;
    puVar5 = puVar5 + 1;
    puVar1 = puVar4;
    puVar4 = puVar4 + 1;
    *puVar2 = *puVar1;
  }
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  local_8 = CONCAT11(*(undefined1 *)(iVar3 + 6),*(undefined1 *)(iVar3 + 5)) & 0xfff;
  local_6 = 0;
  local_9 = (char)((int)(*(byte *)(iVar3 + 6) & 0xf0) >> 4);
  if (((local_9 == '\0') || (local_9 == '\b')) || (local_9 == '\x04')) {
    F_FB01B();
  }
  if ((SBORROW2(4,local_6) != SBORROW2(4 - local_6,(uint)(0x93e0 < local_8))) !=
      (int)((4 - local_6) - (uint)(0x93e0 < local_8)) < 0) {
    local_8 = 0x93e0;
    local_6 = 4;
  }
  local_4 = 0;
  while (((int)local_4 < 0xa0 &&
         ((local_28a[local_4 * 2 + 1] != local_6 || (local_28a[local_4 * 2] != local_8))))) {
    local_4 = local_4 + 1;
  }
  F_F9C99(local_4);
  return;
}


/* ==== F_F14CE f0c4:088e */

void __cdecl16far F_F14CE(undefined4 param_1)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  uint *puVar7;
  undefined2 uVar8;
  undefined2 unaff_SS;
  uint local_e4 [110];
  uint local_8;
  undefined2 local_6;
  uint local_4;
  
  puVar6 = (uint *)&DAT_0000_1de8;
  puVar7 = local_e4;
  for (iVar4 = 0x6e; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar2 = puVar7;
    puVar7 = puVar7 + 1;
    puVar1 = puVar6;
    puVar6 = puVar6 + 1;
    *puVar2 = *puVar1;
  }
  uVar8 = (undefined2)((ulong)param_1 >> 0x10);
  local_8 = (CONCAT11(*(undefined1 *)((int)param_1 + 6),*(undefined1 *)((int)param_1 + 5)) & 0xfff)
            * 100;
  local_6 = 0;
  if (local_8 < 300) {
    local_8 = 300;
    local_6 = 0;
  }
  local_6 = 0;
  local_4 = 0;
  while( true ) {
    iVar5 = (int)local_e4[local_4 * 2] >> 0xf;
    uVar3 = (uint)(local_8 < local_e4[local_4 * 2]);
    iVar4 = -iVar5;
    if ((SBORROW2(0,iVar5) != SBORROW2(iVar4,uVar3)) == (int)(iVar4 - uVar3) < 0) break;
    local_4 = local_4 + 1;
  }
  F_F98FC(local_4);
  return;
}


/* ==== F_F1562 f0c4:0922 */

void __cdecl16far F_F1562(undefined4 param_1)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined2 uVar4;
  char local_4;
  char local_3;
  
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  bVar1 = *(byte *)((int)param_1 + 6);
  bVar2 = *(byte *)((int)param_1 + 7);
  if ((bVar1 < 0x6b) || (0x75 < bVar1)) {
    if (bVar1 < 0x76) {
      local_3 = -((char)((int)(0x6b - (uint)bVar1) / 0xc) + '\x01');
      if (local_3 < -8) {
        local_3 = -8;
      }
    }
    else {
      local_3 = (char)((int)(bVar1 - 0x75) / 0xc) + '\x01';
      if ('\b' < local_3) {
        local_3 = '\b';
      }
    }
  }
  else {
    local_3 = '\0';
  }
  if ((bVar2 < 0x6b) || (0x75 < bVar2)) {
    if (bVar2 < 0x76) {
      local_4 = -((char)((int)(0x6b - (uint)bVar2) / 0xc) + '\x01');
      if (local_4 < -8) {
        local_4 = -8;
      }
    }
    else {
      local_4 = (char)((int)(bVar2 - 0x75) / 0xc) + '\x01';
      if ('\b' < local_4) {
        local_4 = '\b';
      }
    }
  }
  else {
    local_4 = '\0';
  }
  iVar3 = F_F6ED6();
  if (iVar3 != 0) {
    F_F6F4C_msg_61_meter_bars(local_3,local_4);
  }
  return;
}


/* ==== F_F1649 f0c4:0a09 */

void __cdecl16far F_F1649(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  if (*(char *)(iVar2 + 5) == '$') {
    uVar1 = 0x13;
  }
  else if (*(char *)(iVar2 + 5) == '%') {
    uVar1 = 0x14;
  }
  else if (*(char *)(iVar2 + 5) == '&') {
    uVar1 = 0x15;
  }
  else if (*(char *)(iVar2 + 5) == '\x13') {
    uVar1 = 0x16;
  }
  else {
    uVar1 = (uint)*(byte *)(iVar2 + 5);
  }
  F_FA074(uVar1);
  uVar1 = F_FA090();
  if (uVar1 < 0xe) {
    iVar2 = F_FA090();
    F_FA074(iVar2 + -1);
  }
  return;
}


/* ==== F_F16BA f0c4:0a7a */

undefined2 __cdecl16far F_F16BA(undefined4 param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar1 = 0x40;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  if (*(char *)(iVar2 + 5) == '\x01') {
    uVar1 = F_F9F78((uint)*(byte *)(iVar2 + 6));
  }
  else if (*(char *)(iVar2 + 5) == '\x02') {
    uVar1 = F_F9F94((uint)*(byte *)(iVar2 + 6));
  }
  else if ((*(char *)(iVar2 + 5) == '\x03') && (*(char *)(iVar2 + 6) == '\x01')) {
    uVar1 = F_F9861(6);
  }
  return uVar1;
}


/* ==== F_F1715 f0c4:0ad5 */

void __cdecl16far F_F1715(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 5) == '\x01') {
    F_F9FB0((uint)*(byte *)(iVar1 + 6));
  }
  else if (*(char *)(iVar1 + 5) == '\x02') {
    F_F9FCC((uint)*(byte *)(iVar1 + 6));
    F_F0BD7_debug_puts(s_ESITF_EXT_0000_04af);
    F_F0B8C_debug_putc(*(char *)(iVar1 + 6) + '0');
    F_F0B8C_debug_putc(0xd);
    F_FAE3A_bus_send_2(*(char *)(iVar1 + 6) != '\0');
  }
  else if (*(char *)(iVar1 + 5) == '\x03') {
    F_F9FE8((*(byte *)(iVar1 + 6) & 7) - 1);
    F_FA004((int)(uint)*(byte *)(iVar1 + 6) >> 4);
  }
  return;
}


/* ==== F_F17C4 f0c4:0b84 */

void __cdecl16far F_F17C4(undefined4 param_1)

{
  uint uVar1;
  
  uVar1 = (uint)*(byte *)((int)param_1 + 5);
  if (uVar1 < 0x10) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar1 * 2 + 0xba3)) {
    case 0xf1803:
      uVar1 = 0;
      break;
    case 0xf1807:
      uVar1 = 3;
      break;
    case 0xf180c:
      uVar1 = 2;
      break;
    case 0xf1811:
      uVar1 = 5;
      break;
    case 0xf1816:
      uVar1 = 6;
      break;
    case 0xf181b:
      uVar1 = 7;
      break;
    case 0xf1820:
      uVar1 = 9;
      break;
    case 0xf1825:
      uVar1 = 8;
      break;
    case 0xf182a:
      uVar1 = 10;
      break;
    case 0xf182f:
      uVar1 = 1;
      break;
    case 0xf1834:
      uVar1 = 4;
      break;
    case 0xf1839:
      uVar1 = 0x10;
      break;
    case 0xf183e:
      uVar1 = 0x11;
      break;
    case 0xf1843:
      uVar1 = 0x12;
      break;
    case 0xf1848:
      uVar1 = 0x17;
    }
    F_F9BFA_set_image_source(uVar1);
  }
  return;
}


/* ==== F_F1856 f0c4:0c16 */

undefined2 __cdecl16far F_F1856(undefined4 param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar1 = 0x40;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  if (*(char *)(iVar2 + 5) == '\x01') {
    if (*(char *)(iVar2 + 6) == '.') {
      uVar1 = F_F18A7();
    }
    else if (*(char *)(iVar2 + 6) == ' ') {
      uVar1 = F_F18D7();
    }
    else if (*(char *)(iVar2 + 6) == '!') {
      uVar1 = F_F1907();
    }
    else if (*(char *)(iVar2 + 6) == 'E') {
      uVar1 = F_F1937();
    }
  }
  return uVar1;
}


/* ==== F_F18A7 f0c4:0c67 */

void __cdecl16far F_F18A7(void)

{
  F_F5B52_port320_bit7(1);
  F_F915A(0xd5);
  F_FAE3A_bus_send_2(1);
  DAT_0000_2812 = 1;
  return;
}


/* ==== F_F18D7 f0c4:0c97 */

void __cdecl16far F_F18D7(void)

{
  F_F5B52_port320_bit7(1);
  F_F915A(0xd5);
  F_FAE3A_bus_send_2(1);
  DAT_0000_2812 = 2;
  return;
}


/* ==== F_F1907 f0c4:0cc7 */

void __cdecl16far F_F1907(void)

{
  F_F5B52_port320_bit7(1);
  F_F915A(0xb1);
  F_FAE3A_bus_send_2(1);
  DAT_0000_2812 = 3;
  return;
}


/* ==== F_F1937 f0c4:0cf7 */

void __cdecl16far F_F1937(void)

{
  F_F5B52_port320_bit7(1);
  F_F915A(0xb1);
  F_FAE3A_bus_send_2(1);
  DAT_0000_2812 = 4;
  return;
}


/* ==== F_F1967 f0c4:0d27 */

void __cdecl16far F_F1967(void)

{
  if ((((DAT_0000_2812 == 1) || (DAT_0000_2812 == 2)) || (DAT_0000_2812 == 3)) ||
     (DAT_0000_2812 == 4)) {
    F_FAE3A_bus_send_2(0);
  }
  F_F5B52_port320_bit7(0);
  return;
}


/* ==== F_F19B3 f0c4:0d73 */

void __cdecl16far F_F19B3(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  bool bVar4;
  
  bVar4 = true;
  pcVar3 = (char *)0xd9b;
  iVar2 = 0xe;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
    bVar4 = *(char *)((int)param_1 + 6) == *pcVar1;
  } while (!bVar4);
  if (!bVar4) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(pcVar3 + (0x1a - iVar2))) {
  case 0xf1a05:
    iVar2 = F_F9748();
    if (iVar2 == 0) {
      return;
    }
    iVar2 = F_F9748();
    if (iVar2 == 1) {
      F_F9E19(1);
      return;
    }
    iVar2 = F_F9748();
    if (iVar2 == 2) {
      F_F9E35(1);
      return;
    }
    iVar2 = F_F9748();
    if (iVar2 == 3) {
      F_F9E51(1);
      return;
    }
    iVar2 = F_F9748();
    if (iVar2 == 4) {
      F_F9E6D(1);
      return;
    }
    iVar2 = F_F9748();
    if (iVar2 == 5) {
      F_F9EC1(1);
      return;
    }
    iVar2 = F_F9748();
    if (iVar2 == 6) {
      F_F9EA5(1);
      return;
    }
    iVar2 = F_F9748();
    if (iVar2 == 7) {
      F_F9E89(1);
      return;
    }
    return;
  case 0xf1aab:
    iVar2 = F_F0C35();
    if (iVar2 == 1) {
      F_F0C23(0);
      F_F9048_report_timer_stop();
      F_F2291_scsi_finish();
      F_F0BD7_debug_puts(s_reply_ppi_0000_04ba);
      F_F0B8C_debug_putc(0xd);
      return;
    }
    return;
  case 0xf1aee:
override_jmp_f000_19d7_case_3:
    F_F9E35(0);
    break;
  case 0xf1af9:
override_jmp_f000_19d7_case_4:
    F_F9E51(0);
    break;
  case 0xf1b04:
override_jmp_f000_19d7_case_5:
    F_F9E6D(0);
    break;
  case 0xf1b0e:
override_jmp_f000_19d7_case_6:
    F_F9EA5(0);
    break;
  case 0xf1b18:
override_jmp_f000_19d7_case_7:
    F_F9EC1(0);
    break;
  case 0xf1b22:
    F_F9EDD(1);
    return;
  case 0xf1b2e:
    F_F9EDD(0);
    break;
  case 0xf1b38:
    iVar2 = F_F9748();
    if (iVar2 != 1) {
      iVar2 = F_F9748();
      if (iVar2 != 2) {
        iVar2 = F_F9748();
        if (iVar2 != 3) {
          iVar2 = F_F9748();
          if (iVar2 != 4) {
            iVar2 = F_F9748();
            if (iVar2 == 5) goto override_jmp_f000_19d7_case_7;
            iVar2 = F_F9748();
            if (iVar2 != 6) {
              iVar2 = F_F9748();
              if (iVar2 != 7) break;
              goto override_jmp_f000_19d7_case_11;
            }
            goto override_jmp_f000_19d7_case_6;
          }
          goto override_jmp_f000_19d7_case_5;
        }
        goto override_jmp_f000_19d7_case_4;
      }
      goto override_jmp_f000_19d7_case_3;
    }
  case 0xf1ae3:
    F_F9E19(0);
    break;
  case 0xf1b7e:
override_jmp_f000_19d7_case_11:
    F_F9E89(0);
  }
  F_F9736(0);
  F_F1967();
  return;
}


/* ==== F_F1B9A_link_message f0c4:0f5a */

void __cdecl16far F_F1B9A_link_message(undefined2 *param_1)

{
  char *pcVar1;
  int *piVar2;
  undefined1 uVar3;
  int iVar4;
  undefined1 uVar5;
  int iVar6;
  undefined2 *puVar7;
  int *piVar8;
  char *pcVar9;
  undefined2 uVar10;
  bool bVar11;
  
  uVar10 = (undefined2)((ulong)param_1 >> 0x10);
  puVar7 = (undefined2 *)param_1;
  iVar4 = CONCAT11(*(undefined1 *)(puVar7 + 1),*(undefined1 *)((int)puVar7 + 1));
  bVar11 = iVar4 == 0;
  piVar8 = (int *)0xf92;
  iVar6 = 0x2d;
  do {
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    piVar2 = piVar8;
    piVar8 = piVar8 + 1;
    bVar11 = iVar4 == *piVar2;
  } while (!bVar11);
  if (!bVar11) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)piVar8[0x2c]) {
  case 0xf1c86:
    bVar11 = true;
    pcVar9 = (char *)0x1064;
    iVar4 = 0xb;
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      pcVar1 = pcVar9;
      pcVar9 = pcVar9 + 1;
      bVar11 = *(char *)((int)puVar7 + 5) == *pcVar1;
    } while (!bVar11);
    if (bVar11) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)(pcVar9 + (0x14 - iVar4))) {
      case 0xf1cc5:
        F_F11F7(param_1);
        break;
      case 0xf1cd5:
        F_F9CF5();
        break;
      case 0xf1ce7:
        F_F9B6E((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1cf9:
        F_F139E(param_1);
        break;
      case 0xf1d05:
        F_F13D5(param_1);
        break;
      case 0xf1d11:
        F_F19B3(param_1);
        break;
      case 0xf1d1d:
        F_F9A41((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1d2f:
        F_F9B52((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1d41:
        F_F9B8A((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1d53:
        F_F9A5D((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1d65:
        F_F98C4((uint)(*(char *)(puVar7 + 3) != '\x1c'));
      }
    }
    break;
  case 0xf1d7f:
    F_F1402(param_1);
    break;
  case 0xf1d8c:
    F_F14CE(param_1);
    break;
  case 0xf1d99:
    F_F1127(param_1);
    break;
  case 0xf1da6:
    F_F17C4(param_1);
    break;
  case 0xf1db3:
    F_F1290(param_1);
    break;
  case 0xf1dc0:
    uVar10 = 0;
    goto LAB_f000_1dc2;
  case 0xf1dcb:
    F_F1562(param_1);
    break;
  case 0xf1dd8:
    F_F0C84(param_1);
    break;
  case 0xf1de5:
    if (*(char *)((int)puVar7 + 5) != '\x01') {
      return;
    }
    uVar10 = 1;
LAB_f000_1dc2:
    F_FA03C(uVar10);
    break;
  case 0xf1df7:
    F_F9393(param_1);
    break;
  case 0xf1e05:
    F_F0F3A(param_1);
    break;
  case 0xf1e12:
    F_F1649(param_1);
    break;
  case 0xf1e1f:
    F_F106A(param_1);
    break;
  case 0xf1e2c:
    F_F10D7(param_1);
    break;
  case 0xf1e39:
    F_F9316_msg_88_spot_size(param_1);
    break;
  case 0xf1e47:
    F_F94D8(param_1);
    break;
  case 0xf1e55:
    F_F1856(param_1);
    break;
  case 0xf1e62:
    F_F1332(param_1);
    break;
  case 0xf1e6f:
    if ((*(char *)((int)puVar7 + 5) == '\x03') && (*(char *)(puVar7 + 3) == '\x01')) {
      F_F99B5(0xff);
    }
    else if (*(char *)((int)puVar7 + 5) == '\x04') {
      F_F9961((uint)*(byte *)(puVar7 + 3));
    }
    break;
  case 0xf1ea8:
    if (*(char *)((int)puVar7 + 5) == '\x01') {
      F_FA058((uint)*(byte *)(puVar7 + 3));
    }
    break;
  case 0xf1ec4:
    F_F9F24(*(byte *)((int)puVar7 + 5) & 0xf);
    break;
  case 0xf1ed7:
    F_F16BA(param_1);
    break;
  case 0xf1ee4:
    F_F1715(param_1);
    break;
  case 0xf1ef1:
    F_F0C44(param_1);
    break;
  case 0xf1efe:
    if (*(char *)((int)puVar7 + 5) == '\x06') {
      F_F997D((uint)*(byte *)((int)puVar7 + 7));
      F_F9999((uint)*(byte *)(puVar7 + 3));
    }
    break;
  case 0xf1f2b:
    F_F9D71((uint)*(byte *)((int)puVar7 + 5));
    break;
  case 0xf1f3d:
    F_F98E0((uint)*(byte *)((int)puVar7 + 5));
    break;
  case 0xf1f4f:
    F_F9AD2(CONCAT11(*(undefined1 *)(puVar7 + 3),*(undefined1 *)((int)puVar7 + 5)));
    F_F9AEE(CONCAT11(*(undefined1 *)(puVar7 + 4),*(undefined1 *)((int)puVar7 + 7)));
    uVar3 = *(undefined1 *)(puVar7 + 5);
    uVar5 = *(undefined1 *)((int)puVar7 + 9);
    goto LAB_f000_1f9c;
  case 0xf1fa9:
    F_F9BA6(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf1fc8:
    uVar3 = *(undefined1 *)(puVar7 + 3);
    uVar5 = *(undefined1 *)((int)puVar7 + 5);
LAB_f000_1f9c:
    F_F9B0A(CONCAT11(uVar3,uVar5));
    break;
  case 0xf1fdc:
    F_F9BC2(CONCAT11(*(undefined1 *)(puVar7 + 3),*(undefined1 *)((int)puVar7 + 5)));
    F_F9BDE(CONCAT11(*(undefined1 *)(puVar7 + 4),*(undefined1 *)((int)puVar7 + 7)));
    break;
  case 0xf2019:
    F_F9D8D(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf2038:
    F_F9DA9(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf2057:
    F_F9D01(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf2076:
    F_F99D1((uint)*(byte *)((int)puVar7 + 7));
    F_F99ED((uint)*(byte *)((int)puVar7 + 5));
    F_F9A09((uint)*(byte *)(puVar7 + 4));
    F_F9A25((uint)*(byte *)(puVar7 + 3));
    break;
  case 0xf20b8:
    F_F9945((uint)*(byte *)((int)puVar7 + 5));
    break;
  case 0xf20ca:
    F_F9D39(CONCAT11(*(undefined1 *)(puVar7 + 3),*(undefined1 *)((int)puVar7 + 5)) + 0x28f);
    F_F9D55(CONCAT11(*(undefined1 *)(puVar7 + 4),*(undefined1 *)((int)puVar7 + 7)) + 0x28f);
    break;
  case 0xf210c:
    F_F9DFD((uint)*(byte *)(puVar7 + 3));
    break;
  case 0xf211d:
    F_F9A88(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf213b:
    F_F9D1D(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf2159:
    F_F9DC5(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
  }
  return;
}


/* ==== F_F217D_scsi_init f217:000d */

byte __cdecl16far F_F217D_scsi_init(void)

{
  byte bVar1;
  
  uRam000003f4 = 0xa0;
  uRam000003f6 = 0xf051;
  out(0xf820,3);
  out(0xf828,1);
  in(0x127);
  out(0x123,0x10);
  out(0x124,0);
  out(0x123,0x16);
  out(0x124,2);
  out(0x123,0x20);
  out(0x124,0);
  out(0x123,0x21);
  out(0x124,0);
  out(0x123,0x22);
  out(0x124,0);
  out(0x123,0x24);
  out(0x124,0xe1);
  out(0x123,0x25);
  bVar1 = in(0x200);
  out(0x124,~bVar1 | 0x80);
  out(0x123,0x23);
  out(0x124,0xa6);
  do {
    bVar1 = in(0x122);
  } while ((bVar1 & 0x80) != 0);
  out(0x126,0);
  out(0x127,0x30);
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0xdf);
  return bVar1 & 0xdf;
}


/* ==== F_F223D_scsi_serve f217:00cd */

void __cdecl16far F_F223D_scsi_serve(void)

{
  char cVar1;
  int iVar2;
  uint local_c;
  uint uStack_a;
  uint uStack_8;
  undefined2 uStack_6;
  undefined2 uStack_4;
  
  cVar1 = F_F22C8_scsi_is_selected();
  if (cVar1 != '\0') {
    F_F2397_scsi_get_command(&local_c,0x40);
    iVar2 = F_F26B1_scsi_dispatch(local_c,uStack_a,uStack_8,uStack_6,uStack_4);
    if (iVar2 == 1) {
      F_F22B7_scsi_clear_selected();
      F_F25FC_scsi_send_message();
    }
    else {
      F_F22B7_scsi_clear_selected();
    }
  }
  return;
}


/* ==== F_F2291_scsi_finish f217:0121 */

void __cdecl16far F_F2291_scsi_finish(void)

{
  F_F22B7_scsi_clear_selected();
  F_F25FC_scsi_send_message();
  return;
}


/* ==== F_F22A5 f217:0135 */

void __cdecl16far F_F22A5(undefined1 param_1)

{
  DAT_0000_04c6 = param_1;
  return;
}


/* ==== F_F22B7_scsi_clear_selected f217:0147 */

void __cdecl16far F_F22B7_scsi_clear_selected(void)

{
  DAT_0000_04c6 = 0;
  return;
}


/* ==== F_F22C8_scsi_is_selected f217:0158 */

undefined1 __cdecl16far F_F22C8_scsi_is_selected(void)

{
  return DAT_0000_04c6;
}


/* ==== F_F22D7_scsi_interrupt f217:0167 */

uint __cdecl16far F_F22D7_scsi_interrupt(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  uint uVar4;
  
  cVar1 = in(0x127);
  cVar2 = in(0x128);
  bVar3 = in(0x126);
  uVar4 = (uint)bVar3;
  if ((((cVar1 == '\0') || (cVar1 == '\b')) && ((bVar3 == 0x73 || (bVar3 == 0x77)))) &&
     (cVar2 == '\0')) {
    uVar4 = F_F22A5(1);
  }
  else if ((((cVar1 == -0x80) || (cVar1 == -0x7f)) || (cVar1 == -0x70)) ||
          (((cVar1 == '\0' || (cVar1 == '\b')) && ((bVar3 == 0xa3 && (cVar2 == '\0')))))) {
    out(0x127,0x30);
    out(0x123,0x24);
    uVar4 = 0xe0;
    out(0x124,0xe0);
  }
  else if ((((cVar1 == '\0') || (cVar1 == '\b')) && (bVar3 == 0x72)) && (cVar2 == '\0')) {
    do {
      bVar3 = in(0x122);
    } while ((bVar3 & 0x80) != 0);
    out(0x127,2);
    do {
      bVar3 = in(0x122);
      uVar4 = (uint)bVar3;
    } while ((bVar3 & 0x80) != 0);
  }
  return uVar4;
}


/* ==== F_F2397_scsi_get_command f217:0227 */

void __cdecl16far F_F2397_scsi_get_command(undefined2 *param_1,undefined2 param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  undefined2 local_6;
  undefined2 local_4;
  
  out(0x123,4);
  uVar1 = in(0x124);
  out(0x123,5);
  uVar2 = in(0x124);
  local_c = CONCAT11(uVar2,uVar1);
  out(0x123,6);
  uVar1 = in(0x124);
  out(0x123,7);
  uVar2 = in(0x124);
  local_a = CONCAT11(uVar2,uVar1);
  out(0x123,8);
  uVar1 = in(0x124);
  out(0x123,9);
  uVar2 = in(0x124);
  local_8 = CONCAT11(uVar2,uVar1);
  out(0x123,10);
  uVar1 = in(0x124);
  out(0x123,0xb);
  uVar2 = in(0x124);
  local_6 = CONCAT11(uVar2,uVar1);
  out(0x123,0xc);
  uVar1 = in(0x124);
  out(0x123,0xd);
  uVar2 = in(0x124);
  local_4 = CONCAT11(uVar2,uVar1);
  *param_1 = local_c;
  param_1[1] = local_a;
  param_1[2] = local_8;
  param_1[3] = local_6;
  param_1[4] = local_4;
  return;
}


/* ==== F_F244A_scsi_set_status f217:02da */

void __cdecl16far F_F244A_scsi_set_status(undefined1 param_1)

{
  DAT_0000_04c7 = param_1;
  return;
}


/* ==== F_F245C_dma_setup f217:02ec */

undefined2 __cdecl16far F_F245C_dma_setup(int param_1,uint param_2,uint param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  byte bVar3;
  bool bVar4;
  
  out(0xf821,0);
  if (param_1 == 0) {
    uVar1 = 9;
  }
  else {
    uVar1 = 5;
  }
  out(0xf82a,uVar1);
  bVar3 = 0;
  iVar2 = 4;
  do {
    bVar4 = (int)param_3 < 0;
    param_3 = param_3 * 2;
    bVar3 = bVar3 << 1 | bVar4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  out(0xf824,param_3 + param_2);
  out(0xf826,bVar3 + CARRY2(param_3,param_2));
  out(0xf822,param_4 + -1);
  out(0xf82f,0xe);
  return 0xe;
}


/* ==== F_F24D9_dma_setup_2 f217:0369 */

undefined2 __cdecl16far F_F24D9_dma_setup_2(int param_1,uint param_2,uint param_3,int param_4)

{
  undefined1 uVar1;
  int iVar2;
  byte bVar3;
  bool bVar4;
  
  out(0xf821,0);
  if (param_1 == 0) {
    uVar1 = 9;
  }
  else {
    uVar1 = 5;
  }
  out(0xf82a,uVar1);
  bVar3 = 0;
  iVar2 = 4;
  do {
    bVar4 = (int)param_3 < 0;
    param_3 = param_3 * 2;
    bVar3 = bVar3 << 1 | bVar4;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  out(0xf824,param_3 + param_2);
  out(0xf826,bVar3 + CARRY2(param_3,param_2));
  out(0xf822,param_4 + -1);
  out(0xf82f,0xe);
  return 0xe;
}


/* ==== F_F2556_scsi_data_phase f217:03e6 */

undefined1 __cdecl16far F_F2556_scsi_data_phase(undefined2 param_1,undefined2 param_2)

{
  DAT_0000_04c8 = param_1;
  out(0x123,0x13);
  out(0x124,0);
  out(0x123,0x12);
  out(0x124,param_2._1_1_);
  out(0x123,0x11);
  out(0x124,(undefined1)param_2);
  return (undefined1)param_2;
}


/* ==== F_F2591_scsi_data_phase_long f217:0421 */

undefined1 __cdecl16far F_F2591_scsi_data_phase_long(undefined2 param_1,undefined2 param_2,undefined1 param_3)

{
  DAT_0000_04c8 = param_1;
  out(0x123,0x13);
  out(0x124,param_3);
  out(0x123,0x12);
  out(0x124,param_2._1_1_);
  out(0x123,0x11);
  out(0x124,(undefined1)param_2);
  return (undefined1)param_2;
}


/* ==== F_F25CD_scsi_run_transfer f217:045d */

void __cdecl16far F_F25CD_scsi_run_transfer(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  do {
    bVar1 = in(0x122);
  } while ((bVar1 & 0x80) != 0);
  if (DAT_0000_04c8 == 0) {
    uVar2 = 0x29;
  }
  else {
    uVar2 = 0x28;
  }
  out(0x127,uVar2);
  do {
    bVar1 = in(0x122);
  } while ((bVar1 & 0x80) != 0);
  return;
}


/* ==== F_F25FC_scsi_send_message f217:048c */

void __cdecl16far F_F25FC_scsi_send_message(void)

{
  byte bVar1;
  
  do {
    bVar1 = in(0x122);
  } while ((bVar1 & 0x80) != 0);
  out(0x123,0x24);
  out(0x124,0xe0);
  out(0x123,0);
  out(0x124,DAT_0000_04c7);
  out(0x123,3);
  out(0x124,0);
  out(0x127,0x31);
  do {
    bVar1 = in(0x122);
  } while ((bVar1 & 0x80) != 0);
  return;
}


/* ==== F_F2647_set_awaited_report f264:0007 */

void __cdecl16far F_F2647_set_awaited_report(undefined1 param_1)

{
  DAT_0000_04d2 = param_1;
  return;
}


/* ==== F_F2659_get_awaited_report f264:0019 */

undefined1 __cdecl16far F_F2659_get_awaited_report(void)

{
  return DAT_0000_04d2;
}


/* ==== F_F2668 f264:0028 */

void __cdecl16far F_F2668(undefined2 param_1)

{
  DAT_0000_04d4 = param_1;
  return;
}


/* ==== F_F267A f264:003a */

undefined2 __cdecl16far F_F267A(void)

{
  return DAT_0000_04d4;
}


/* ==== F_F2689_report_timeout f264:0049 */

void __cdecl16far F_F2689_report_timeout(void)

{
  DAT_0000_04cc = 9;
  DAT_0000_04ce = 0x82;
  F_F244A_scsi_set_status(2);
  F_F2291_scsi_finish();
  return;
}


/* ==== F_F26B1_scsi_dispatch f264:0071 */

undefined2 __cdecl16far
F_F26B1_scsi_dispatch(uint param_1,uint param_2,uint param_3,undefined2 param_4,undefined2 param_5)

{
  char *pcVar1;
  undefined2 uVar2;
  int iVar3;
  char *pcVar4;
  bool bVar5;
  undefined1 uVar6;
  
  bVar5 = true;
  pcVar4 = (char *)0x96;
  iVar3 = 0x20;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    bVar5 = (char)param_1 == *pcVar1;
  } while (!bVar5);
  if (bVar5) {
                    /* WARNING: Switch is manually overridden */
    uVar6 = (undefined1)param_5;
    switch((undefined4)*(undefined2 *)(pcVar4 + (0x3e - iVar3))) {
    case 0xf2736:
      F_F3335();
      break;
    case 0xf273c:
      F_F3390_cdb_02_anything_new();
      F_F70C0(1);
      break;
    case 0xf274b:
      F_F33E7_cdb_03_request_sense((byte)param_3);
      break;
    case 0xf2754:
      F_F343C_cdb_12_inquiry(param_1,param_2,(byte)param_3);
      break;
    case 0xf276e:
      if ((byte)param_3 == 3) {
        F_F3487_cdb_C0_bus_send_2_body(3);
      }
      else if ((byte)param_3 == 5) {
        F_F3580_cdb_C0_bus_send_4(5);
      }
      else if ((byte)param_3 == 9) {
        F_F3601_cdb_C0_bus_send_8(9);
      }
      else {
        F_F36AF_cdb_C0_bus_send_n((byte)param_3);
      }
      break;
    case 0xf27a1:
      F_FA2A4_cdb_C1_photo((byte)param_3);
      break;
    case 0xf27af:
      F_F3712_cdb_C2_scan_mode(param_1,param_2,(byte)param_3);
      break;
    case 0xf27c5:
      F_F38A1_cdb_C3_image_setting((byte)param_3);
      break;
    case 0xf27cf:
      F_F428E_cdb_C4_read_vacuum(param_1,param_2,(byte)param_3);
      break;
    case 0xf27e6:
      F_F4376_cdb_C5_read_lv(param_1,param_2,(byte)param_3);
      break;
    case 0xf27fe:
      F_F4097_cdb_C6_read_gun(param_1,param_2,(byte)param_3);
      break;
    case 0xf2816:
      F_F41D0_cdb_C7_read_lab6(param_1,param_2,(byte)param_3);
      break;
    case 0xf282e:
      F_F3C5C_cdb_C8_read_optics(param_1,param_2,(byte)param_3);
      break;
    case 0xf2846:
      F_F44F0_cdb_CA_read_auto(param_1,param_2,(byte)param_3);
      break;
    case 0xf285e:
      F_F46DF_cdb_CB_read_stage(param_1,param_2,(byte)param_3);
      break;
    case 0xf2876:
      F_F476B_cdb_CC_read_system(param_1,param_2,(byte)param_3);
      break;
    case 0xf288e:
      F_F482A_cdb_CE_read_options(param_1,param_2,param_3,param_4,param_5);
      break;
    case 0xf28a6:
      F_F3B9D_cdb_D0_read_all_registers((byte)param_3);
      break;
    case 0xf28af:
      F_F3C0A_cdb_D1_read_events();
      break;
    case 0xf28b5:
      F_F52A2_cdb_D2_test_pattern((uint)param_1._1_1_);
      break;
    case 0xf28c9:
      F_F51EE_cdb_D3_fill_bank((uint)param_1._1_1_,(char)param_2);
      break;
    case 0xf28dc:
      F_F323B_cdb_DC_read_port(param_1,param_2,(byte)param_3);
      break;
    case 0xf28f3:
      F_F32AB_cdb_DD_write_port(param_1,param_2,(byte)param_3);
      break;
    case 0xf290a:
      F_F2E8C_cdb_E0_write_lut(param_1,(char)param_2,param_3,param_4,uVar6);
      break;
    case 0xf2922:
      F_F2F53_cdb_E8_read_image(param_1,param_2,param_3,param_4,uVar6);
      break;
    case 0xf293a:
      F_F30C7_cdb_EA_write_image(param_1,param_2,param_3,param_4,uVar6);
      break;
    case 0xf2952:
      F_F92C9_cdb_EC_read_line_profile();
      break;
    case 0xf296b:
      F_F4A2D_cdb_D4_D5_read_lv_table(param_1,param_2,param_3,param_4,param_5);
      break;
    case 0xf2983:
      F_F4AC2_cdb_DE_read_version(param_1,param_2,(byte)param_3);
      break;
    case 0xf299b:
      uVar2 = F_F29C7_cdb_FA_bus_send_wait();
      return uVar2;
    }
  }
  else {
    F_F244A_scsi_set_status(0);
  }
  return 1;
}


/* ==== F_F29C7_cdb_FA_bus_send_wait f264:0387 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16far F_F29C7_cdb_FA_bus_send_wait(void)

{
  undefined1 uVar1;
  bool bVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar6;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined2 in_DX;
  undefined1 in_stack_0000000b;
  undefined1 in_stack_0000000c;
  
  F_F245C_dma_setup(1,0x251e,0x40,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F2556_scsi_data_phase(1,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F25CD_scsi_run_transfer();
  bVar3 = DAT_0000_2921;
  uVar1 = DAT_0000_2920;
  if (DAT_0000_291e == '\0') {
LAB_f000_2c01:
    if (DAT_0000_291f == '\0') goto LAB_f000_2ab2;
    bVar3 = DAT_0000_2922;
    if ((((DAT_0000_2922 == 99) || (DAT_0000_2922 == 100)) ||
        ((DAT_0000_2922 == 0x65 || ((DAT_0000_2922 == 0x69 || (DAT_0000_2922 == 0x71)))))) ||
       ((DAT_0000_2922 == 0x73 ||
        ((DAT_0000_2922 == 0x79 ||
         ((DAT_0000_2922 == 0x1e && (bVar3 = DAT_0000_2923, 0xf < DAT_0000_2923)))))))) {
LAB_f000_2ca6:
      F_F2647_set_awaited_report(bVar3);
LAB_f000_2caa:
      F_F244A_scsi_set_status(0);
    }
    else {
      if ((DAT_0000_2922 == 0x1e) && (DAT_0000_2923 < 0x10)) {
        bVar3 = DAT_0000_2923;
LAB_f000_2c67:
        bVar3 = bVar3 + 0x80;
LAB_f000_2c69:
        goto LAB_f000_2ca6;
      }
      bVar3 = DAT_0000_2922;
      if (DAT_0000_2922 == 0x1f) goto LAB_f000_2ca6;
      if (DAT_0000_2922 < 0x20) {
        goto LAB_f000_2c67;
      }
      if ((0x1f < DAT_0000_2922) && (DAT_0000_2922 < 0x40)) {
        bVar3 = DAT_0000_2922 + 0x60;
        goto LAB_f000_2c69;
      }
      if ((0x3f < DAT_0000_2922) && (DAT_0000_2922 < 0x60)) goto LAB_f000_2ca6;
    }
    F_F9030_report_timer_start();
    uVar6 = 0;
  }
  else {
    iVar4 = CONCAT11(DAT_0000_2920,DAT_0000_2921);
    iVar5 = F_F011E_is_5900_family();
    if ((iVar5 == 1) &&
       (((((DAT_0000_291e == '\x01' || (DAT_0000_291e == '\x02')) || (DAT_0000_291e == '\x03')) ||
         ((DAT_0000_291e == '\x04' || (DAT_0000_291e == '\b')))) ||
        ((DAT_0000_291e == '\t' || (DAT_0000_291e == '\a')))))) {
      if ((DAT_0000_291e != '\x04') ||
         (((DAT_0000_2922 != 'S' && (DAT_0000_2922 != 'T')) &&
          ((DAT_0000_2922 != 'R' &&
           (((DAT_0000_2922 != 'a' && (DAT_0000_2922 != '^')) && (DAT_0000_2922 != 'j')))))))) {
        F_F08A9_link_send(&DAT_0000_2922,CONCAT11(uVar1,bVar3));
        iVar4 = (int)((uint3)_DAT_0000_2922 >> 8);
        if (iVar4 == 0xa06) {
          DAT_0000_52be = 1;
          _DAT_0000_52c0 = 1;
          F_F4BFC_mark_something_new();
        }
        else if (iVar4 == 0x21) {
          DAT_0000_04d6 = DAT_0000_292d;
          DAT_0000_04d7 = DAT_0000_2930;
        }
        if (DAT_0000_291f == '\0') goto LAB_f000_2ab2;
        F_F0C23(1);
        goto LAB_f000_2caa;
      }
      if (DAT_0000_2922 != 'j') {
        uVar6 = F_F2CC1_link_auto_function(DAT_0000_2922,DAT_0000_2923);
        return uVar6;
      }
      F_F9EF9((uint)DAT_0000_2923);
LAB_f000_2ab2:
      uVar1 = 0;
    }
    else {
      if (iVar4 == 2) {
        uVar6 = F_F5C7D_read_word_argument();
        bVar2 = F_F350F_queue_message_2(uVar6);
        iVar4 = CONCAT11(extraout_AH,bVar2);
LAB_f000_2b56:
        if (iVar4 != 0) goto LAB_f000_2c01;
      }
      else {
        if (iVar4 == 4) {
          iVar4 = F_F5CB8_read_long_argument(&DAT_0000_2922);
          uVar6 = F_F5C5A(iVar4,in_DX);
          bVar2 = F_F3530_queue_message_4(uVar6,in_DX);
          iVar4 = CONCAT11(extraout_AH_00,bVar2);
          goto LAB_f000_2b56;
        }
        if (iVar4 == 8) {
          bVar2 = F_F3555_queue_message_8(CONCAT11(DAT_0000_2922,DAT_0000_2923),
                          CONCAT11(DAT_0000_2924,DAT_0000_2925),
                          CONCAT11(DAT_0000_2926,DAT_0000_2927),
                          CONCAT11(DAT_0000_2928,DAT_0000_2929));
          iVar4 = CONCAT11(extraout_AH_01,bVar2);
          goto LAB_f000_2b56;
        }
        uVar6 = F_FAD3E_bus_queue(bVar3,&DAT_0000_2922);
        if ((char)uVar6 == '\0') goto LAB_f000_2c01;
      }
      DAT_0000_04cc = 9;
      DAT_0000_04ce = 0x81;
      uVar1 = 2;
    }
    F_F244A_scsi_set_status(uVar1);
    uVar6 = 1;
  }
  return uVar6;
}


/* ==== F_F2CC1_link_auto_function f264:0681 */

undefined2 __cdecl16far F_F2CC1_link_auto_function(char param_1,char param_2)

{
  int iVar1;
  undefined2 *puVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  uint uVar4;
  undefined2 local_4c;
  undefined2 uStack_4a;
  undefined2 uStack_48;
  undefined1 uStack_46;
  undefined2 local_44;
  undefined2 uStack_42;
  undefined2 uStack_40;
  undefined2 local_3e;
  undefined2 uStack_3c;
  undefined2 uStack_3a;
  undefined2 local_38;
  undefined2 uStack_36;
  undefined2 uStack_34;
  undefined2 local_32;
  undefined2 uStack_30;
  undefined2 uStack_2e;
  undefined2 local_2c;
  undefined2 uStack_2a;
  undefined2 uStack_28;
  undefined1 uStack_26;
  undefined2 local_24;
  undefined2 uStack_22;
  undefined2 uStack_20;
  undefined2 local_1e;
  undefined2 uStack_1c;
  undefined2 uStack_1a;
  undefined1 uStack_18;
  undefined2 local_16;
  undefined2 uStack_14;
  undefined2 uStack_12;
  undefined2 local_10;
  undefined2 uStack_e;
  undefined2 uStack_c;
  undefined1 uStack_a;
  undefined2 local_8;
  undefined2 uStack_6;
  undefined2 uStack_4;
  
  local_8 = DAT_0000_1ec4;
  uStack_6 = DAT_0000_1ec6;
  uStack_4 = DAT_0000_1ec8;
  local_10 = DAT_0000_1eca;
  uStack_e = DAT_0000_1ecc;
  uStack_c = DAT_0000_1ece;
  uStack_a = DAT_0000_1ed0;
  local_16 = DAT_0000_1ed1;
  uStack_14 = DAT_0000_1ed3;
  uStack_12 = DAT_0000_1ed5;
  local_1e = DAT_0000_1ed7;
  uStack_1c = DAT_0000_1ed9;
  uStack_1a = DAT_0000_1edb;
  uStack_18 = DAT_0000_1edd;
  local_24 = DAT_0000_1ede;
  uStack_22 = DAT_0000_1ee0;
  uStack_20 = DAT_0000_1ee2;
  local_2c = DAT_0000_1ee4;
  uStack_2a = DAT_0000_1ee6;
  uStack_28 = DAT_0000_1ee8;
  uStack_26 = DAT_0000_1eea;
  local_32 = DAT_0000_1eeb;
  uStack_30 = DAT_0000_1eed;
  uStack_2e = DAT_0000_1eef;
  local_38 = DAT_0000_1ef1;
  uStack_36 = DAT_0000_1ef3;
  uStack_34 = DAT_0000_1ef5;
  local_3e = DAT_0000_1ef7;
  uStack_3c = DAT_0000_1ef9;
  uStack_3a = DAT_0000_1efb;
  local_44 = DAT_0000_1efd;
  uStack_42 = DAT_0000_1eff;
  uStack_40 = DAT_0000_1f01;
  local_4c = DAT_0000_1f03;
  uStack_4a = DAT_0000_1f05;
  uStack_48 = DAT_0000_1f07;
  uStack_46 = DAT_0000_1f09;
  if (param_1 == 'S') {
    if ((DAT_0000_04d6 & 8) == 0) {
      F_F18A7();
      uVar4 = 6;
      puVar2 = &local_8;
    }
    else {
      uVar4 = 7;
      puVar2 = &local_10;
    }
    F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,puVar2),uVar4);
    uVar3 = 1;
  }
  else if (param_1 == 'T') {
    if (((DAT_0000_04d7 & 0x10) == 0) && ((DAT_0000_04d7 & 8) == 0)) {
      F_F18D7();
      uVar4 = 6;
      puVar2 = &local_16;
    }
    else {
      uVar4 = 7;
      puVar2 = &local_1e;
    }
    F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,puVar2),uVar4);
    uVar3 = 2;
  }
  else if (param_1 == 'R') {
    F_F1907();
    F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_24),6);
    uVar3 = 3;
  }
  else if (param_1 == 'a') {
    if (param_2 == -0x80) {
      F_F1937();
      iVar1 = F_F9F15();
      if (iVar1 == 0) {
        puVar2 = &local_32;
      }
      else {
        puVar2 = &local_38;
      }
      F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,puVar2),6);
      uVar3 = 4;
    }
    else if (param_2 == -0x50) {
      F_F1937();
      F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_3e),6);
      uVar3 = 6;
    }
    else {
      if (param_2 != -0x60) goto LAB_f000_2e78;
      F_F1937();
      F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_44),6);
      uVar3 = 7;
    }
  }
  else {
    if (param_1 != '^') goto LAB_f000_2e78;
    F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_4c),7);
    uVar3 = 5;
  }
  F_F9736(uVar3);
LAB_f000_2e78:
  F_F244A_scsi_set_status(0);
  return 1;
}


/* ==== F_F2E8C_cdb_E0_write_lut f264:084c */

void __cdecl16far
F_F2E8C_cdb_E0_write_lut(undefined2 param_1,char param_2,uint param_3,undefined2 param_4,undefined1 param_5)

{
  int iVar1;
  undefined1 uVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  bool bVar7;
  int local_c;
  
  iVar1 = CONCAT11(param_4._1_1_,param_5);
  iVar4 = -0x8000;
  uVar6 = 0;
  iVar5 = 0x10;
  do {
    bVar7 = iVar4 < 0;
    iVar4 = 0;
    uVar6 = uVar6 << 1 | (uint)bVar7;
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  if (iVar1 != 0) {
    local_c = iVar1;
  }
  else {
    local_c = 0;
  }
  if (param_2 == '\0') {
    uVar2 = 0x1e;
  }
  else {
    uVar2 = 0x1f;
  }
  F_F572C_select_bank(uVar2);
  do {
    bVar3 = in(0x150);
  } while ((bVar3 & 0x80) == 0);
  F_F245C_dma_setup(1,param_3 * 0x100 + (param_3 >> 8),uVar6,iVar1);
  F_F2591_scsi_data_phase_long(1,local_c,iVar1 == 0);
  F_F25CD_scsi_run_transfer();
  F_F572C_select_bank(0x80);
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F2F53_cdb_E8_read_image f264:0913 */

void __cdecl16far
F_F2F53_cdb_E8_read_image(undefined2 param_1,undefined2 param_2,uint param_3,undefined2 param_4,undefined1 param_5)

{
  uint uVar1;
  uint uVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  undefined1 uVar9;
  uint uStack_10;
  
  bVar3 = param_2._1_1_ >> 2;
  if (3 < param_2._1_1_) {
    param_2._1_1_ = param_2._1_1_ & 3;
  }
  uVar1 = CONCAT11(param_4._1_1_,param_5);
  uVar5 = (uint)param_2._1_1_ * 0x1000 + 0x8000;
  uVar2 = param_3 * 0x100 + (param_3 >> 8);
  uVar7 = 0;
  iVar6 = 0x10;
  do {
    bVar8 = (int)uVar5 < 0;
    uVar5 = uVar5 * 2;
    uVar7 = uVar7 << 1 | (uint)bVar8;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  uVar7 = uVar7 + CARRY2(uVar5,uVar2);
  if (uVar1 != 0) {
    uStack_10 = uVar1;
  }
  else {
    uStack_10 = 0;
  }
  bVar8 = uVar1 == 0;
  F_F57FE_port218_bit3_on();
  F_F572C_select_bank(bVar3);
  do {
    bVar4 = in(0x150);
  } while ((bVar4 & 0x80) == 0);
  if (param_2._1_1_ == 3) {
    bVar4 = bVar8 + CARRY2(uVar2,uStack_10);
    if ((1 < bVar4) || ((bVar4 == 1 && (uVar2 + uStack_10 != 0)))) {
      uVar9 = 0;
      F_F245C_dma_setup(0,uVar5 + uVar2,uVar7,-uVar2);
      F_F2591_scsi_data_phase_long(0,-uVar2,uVar9);
      F_F25CD_scsi_run_transfer();
      F_F572C_select_bank(bVar3 + 1);
      uVar9 = 0;
      F_F245C_dma_setup(0,0,0x8000,uVar1 + uVar2);
      F_F2591_scsi_data_phase_long(0,uVar1 + uVar2,uVar9);
      goto LAB_f000_309e;
    }
  }
  F_F245C_dma_setup(0,uVar5 + uVar2,uVar7,uVar1);
  F_F2591_scsi_data_phase_long(0,uStack_10,bVar8);
LAB_f000_309e:
  F_F25CD_scsi_run_transfer();
  F_F572C_select_bank(0x80);
  iVar6 = F_F51DF_get_memory_mode();
  F_F51AF_set_memory_mode(iVar6);
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F30C7_cdb_EA_write_image f264:0a87 */

void __cdecl16far
F_F30C7_cdb_EA_write_image(undefined2 param_1,undefined2 param_2,uint param_3,undefined2 param_4,undefined1 param_5)

{
  uint uVar1;
  uint uVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  undefined1 uVar9;
  uint uStack_10;
  
  bVar3 = param_2._1_1_ >> 2;
  if (3 < param_2._1_1_) {
    param_2._1_1_ = param_2._1_1_ & 3;
  }
  uVar1 = CONCAT11(param_4._1_1_,param_5);
  uVar5 = (uint)param_2._1_1_ * 0x1000 + 0x8000;
  uVar2 = param_3 * 0x100 + (param_3 >> 8);
  uVar7 = 0;
  iVar6 = 0x10;
  do {
    bVar8 = (int)uVar5 < 0;
    uVar5 = uVar5 * 2;
    uVar7 = uVar7 << 1 | (uint)bVar8;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  uVar7 = uVar7 + CARRY2(uVar5,uVar2);
  if (uVar1 != 0) {
    uStack_10 = uVar1;
  }
  else {
    uStack_10 = 0;
  }
  bVar8 = uVar1 == 0;
  F_F51AF_set_memory_mode(1);
  F_F572C_select_bank(bVar3);
  do {
    bVar4 = in(0x150);
  } while ((bVar4 & 0x80) == 0);
  if (param_2._1_1_ == 3) {
    bVar4 = bVar8 + CARRY2(uVar2,uStack_10);
    if ((1 < bVar4) || ((bVar4 == 1 && (uVar2 + uStack_10 != 0)))) {
      uVar9 = 1;
      F_F245C_dma_setup(1,uVar5 + uVar2,uVar7,-uVar2);
      F_F2591_scsi_data_phase_long(1,-uVar2,uVar9);
      F_F25CD_scsi_run_transfer();
      F_F572C_select_bank(bVar3 + 1);
      uVar9 = 1;
      F_F245C_dma_setup(1,0,0x8000,uVar1 + uVar2);
      F_F2591_scsi_data_phase_long(1,uVar1 + uVar2,uVar9);
      goto LAB_f000_321d;
    }
  }
  F_F245C_dma_setup(1,uVar5 + uVar2,uVar7,uVar1);
  F_F2591_scsi_data_phase_long(1,uStack_10,bVar8);
LAB_f000_321d:
  F_F25CD_scsi_run_transfer();
  F_F572C_select_bank(0x80);
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F323B_cdb_DC_read_port f264:0bfb */

void __cdecl16near F_F323B_cdb_DC_read_port(undefined2 param_1,uint param_2,byte param_3)

{
  int iVar1;
  char cVar2;
  
  iVar1 = param_2 * 0x100 + (param_2 >> 8);
  if (param_1._1_1_ == '\0') {
    cVar2 = in(iVar1);
    DAT_0000_2d1e = (int)cVar2;
  }
  else if (param_1._1_1_ == '\x01') {
    DAT_0000_2d1e = in(iVar1);
  }
  F_F245C_dma_setup(0,0x291e,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F32AB_cdb_DD_write_port f264:0c6b */

void __cdecl16near F_F32AB_cdb_DD_write_port(undefined2 param_1,uint param_2,byte param_3)

{
  int iVar1;
  
  F_F245C_dma_setup(1,0x2920,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(1,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  iVar1 = param_2 * 0x100 + (param_2 >> 8);
  if (param_1._1_1_ == '\0') {
    out(iVar1,DAT_0000_2d20);
  }
  else if (param_1._1_1_ == '\x01') {
    out(iVar1,CONCAT11(DAT_0000_2d21,DAT_0000_2d20));
  }
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F3335 f264:0cf5 */
/* BRANCH LOST at F264:0D21 (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f3362) overlaps instruction at (ram,0x000f3361)
    */

void __cdecl16near F_F3335(void)

{
  int iVar1;
  
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_F1118();
  }
  DAT_0000_04cc = 2;
  DAT_0000_04ce = 4;
  F_F244A_scsi_set_status(2);
  return;
}


/* ==== F_F336F_set_first_poll f264:0d2f */

void __cdecl16far F_F336F_set_first_poll(undefined2 param_1)

{
  DAT_0000_04d0 = param_1;
  return;
}


/* ==== F_F3381_is_first_poll f264:0d41 */

undefined2 __cdecl16far F_F3381_is_first_poll(void)

{
  return DAT_0000_04d0;
}


/* ==== F_F3390_cdb_02_anything_new f264:0d50 */
/* BRANCH LOST at F264:0D99 (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f33da) overlaps instruction at (ram,0x000f33d9)
    */

void __cdecl16near F_F3390_cdb_02_anything_new(void)

{
  int iVar1;
  
  iVar1 = F_F3381_is_first_poll();
  if (iVar1 == 1) {
    DAT_0000_04cc = 6;
    DAT_0000_04ce = 0x29;
    F_F244A_scsi_set_status(2);
    F_F336F_set_first_poll(0);
  }
  else {
    F_F4C0D_is_something_new();
    DAT_0000_04cc = 9;
    DAT_0000_04ce = 0x80;
    F_F244A_scsi_set_status(2);
  }
  return;
}


/* ==== F_F33E7_cdb_03_request_sense f264:0da7 */

void __cdecl16near F_F33E7_cdb_03_request_sense(byte param_1)

{
  DAT_0000_04da = (undefined1)DAT_0000_04cc;
  DAT_0000_04e4 = (undefined1)DAT_0000_04ce;
  F_F245C_dma_setup(0,0xd8,0x40,(uint)param_1);
  F_F2556_scsi_data_phase(0,(uint)param_1);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  DAT_0000_04cc = 0;
  DAT_0000_04ce = 0;
  return;
}


/* ==== F_F343C_cdb_12_inquiry f264:0dfc */

void __cdecl16near F_F343C_cdb_12_inquiry(uint param_1,undefined2 param_2,byte param_3)

{
  uint uVar1;
  
  if ((param_1 & 0xe000) == 0) {
    uVar1 = 0xea;
  }
  else {
    uVar1 = 0x10e;
  }
  F_F245C_dma_setup(0,uVar1,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F3487_cdb_C0_bus_send_2_body f264:0e47 */
/* BRANCH LOST at F264:0EBB (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f34fc) overlaps instruction at (ram,0x000f34fb)
    */

int __cdecl16near F_F3487_cdb_C0_bus_send_2_body(byte param_1)

{
  int iVar1;
  
  F_F245C_dma_setup(1,0x2922,0x40,(uint)param_1);
  F_F2556_scsi_data_phase(1,(uint)param_1);
  F_F25CD_scsi_run_transfer();
  iVar1 = F_F5C7D_read_word_argument();
  if (iVar1 == 0x77e0) {
    F_F8FFC_panel_watchdog_start();
  }
  else if (iVar1 == 0x77e1) {
    F_F901E_panel_watchdog_stop();
  }
  F_F350F_queue_message_2(iVar1);
  DAT_0000_04cc = 9;
  DAT_0000_04ce = 0x81;
  F_F244A_scsi_set_status(2);
  return iVar1;
}


/* ==== F_F350F_queue_message_2 f264:0ecf */

bool __cdecl16far F_F350F_queue_message_2(undefined2 param_1)

{
  char cVar1;
  
  cVar1 = F_FAE3A_bus_send_2((undefined1)param_1);
  return cVar1 == '\0';
}


/* ==== F_F3530_queue_message_4 f264:0ef0 */

bool __cdecl16far F_F3530_queue_message_4(undefined2 param_1,undefined2 param_2)

{
  char cVar1;
  
  cVar1 = F_FAE6B_bus_send_4((undefined1)param_1,(undefined1)param_2);
  return cVar1 == '\0';
}


/* ==== F_F3555_queue_message_8 f264:0f15 */

bool __cdecl16far
F_F3555_queue_message_8(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)

{
  char cVar1;
  
  cVar1 = F_FACE9_bus_send_8((undefined1)param_1,(undefined1)param_2,(undefined1)param_3,(undefined1)param_4);
  return cVar1 == '\0';
}


/* ==== F_F3580_cdb_C0_bus_send_4 f264:0f40 */
/* BRANCH LOST at F264:0FAA (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f35eb) overlaps instruction at (ram,0x000f35ea)
    */

undefined4 __cdecl16near F_F3580_cdb_C0_bus_send_4(byte param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 in_DX;
  undefined2 uVar3;
  
  F_F245C_dma_setup(1,0x2928,0x40,(uint)param_1);
  F_F2556_scsi_data_phase(1,(uint)param_1);
  F_F25CD_scsi_run_transfer();
  iVar1 = F_F5CB8_read_long_argument((byte *)0x402928);
  uVar3 = in_DX;
  uVar2 = F_F5C5A(iVar1,in_DX);
  F_F3530_queue_message_4(uVar2,uVar3);
  DAT_0000_04cc = 9;
  DAT_0000_04ce = 0x81;
  F_F244A_scsi_set_status(2);
  return CONCAT22(in_DX,iVar1);
}


/* ==== F_F3601_cdb_C0_bus_send_8 f264:0fc1 */
/* BRANCH LOST at F264:105E (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f369f) overlaps instruction at (ram,0x000f369e)
    */

void __cdecl16near F_F3601_cdb_C0_bus_send_8(byte param_1)

{
  F_F245C_dma_setup(1,0x2932,0x40,(uint)param_1);
  F_F2556_scsi_data_phase(1,(uint)param_1);
  F_F25CD_scsi_run_transfer();
  F_F3555_queue_message_8(CONCAT11(DAT_0000_2d32,DAT_0000_2d33),CONCAT11(DAT_0000_2d34,DAT_0000_2d35),
          CONCAT11(DAT_0000_2d36,DAT_0000_2d37),CONCAT11(DAT_0000_2d38,DAT_0000_2d39));
  DAT_0000_04cc = 9;
  DAT_0000_04ce = 0x81;
  F_F244A_scsi_set_status(2);
  return;
}


/* ==== F_F36AF_cdb_C0_bus_send_n f264:106f */
/* BRANCH LOST at F264:10C3 (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f3704) overlaps instruction at (ram,0x000f3703)
    */

void __cdecl16near F_F36AF_cdb_C0_bus_send_n(byte param_1)

{
  F_F245C_dma_setup(1,0x293c,0x40,(uint)param_1);
  F_F2556_scsi_data_phase(1,(uint)param_1);
  F_F25CD_scsi_run_transfer();
  F_FAD3E_bus_queue(param_1 - 1,0x40293c);
  DAT_0000_04cc = 9;
  DAT_0000_04ce = 0x81;
  F_F244A_scsi_set_status(2);
  return;
}


/* ==== F_F3712_cdb_C2_scan_mode f264:10d2 */

void __cdecl16near F_F3712_cdb_C2_scan_mode(undefined2 param_1,undefined2 param_2,char param_3)

{
  byte bVar1;
  char *pcVar2;
  int iVar3;
  
  if (param_1._1_1_ == '\0') {
    F_F583D_set_scan_mode((uint)(byte)param_3);
    if ((param_3 == '\0') || (param_3 == '\x0f')) {
      iVar3 = F_F011E_is_5900_family();
      if ((iVar3 == 1) &&
         (pcVar2 = (char *)F_F010F(),
         pcVar2 == (char *)s_Warning__memory_at_addr_0_modifi_0000_1af4 + 0x18)) {
        F_F5B77_port320_bits1_2(1);
      }
      F_F6F2B(1);
      iVar3 = F_F6ED6();
      if ((iVar3 == 0) && (iVar3 = F_F6F1C(), iVar3 == 1)) {
        F_F6E76_meter_show();
      }
    }
    else {
      iVar3 = F_F011E_is_5900_family();
      if ((iVar3 == 1) &&
         (pcVar2 = (char *)F_F010F(),
         pcVar2 == (char *)s_Warning__memory_at_addr_0_modifi_0000_1af4 + 0x18)) {
        F_F5B77_port320_bits1_2(0);
      }
      F_F6F2B(0);
      iVar3 = F_F6ED6();
      if (iVar3 == 1) {
        F_F6EC0_meter_hide();
      }
    }
    if ((((param_3 == '\0') || (param_3 == '\x0f')) || (param_3 == '\x01')) ||
       ((param_3 == '\x02' || (param_3 == '\x10')))) {
      iVar3 = 2;
    }
    else if (((param_3 == '\x03') || (param_3 == '\x04')) || (param_3 == '\x0e')) {
      iVar3 = 5;
    }
    else {
      if (param_3 != '\x05') {
        if ((param_3 == '\f') || (param_3 == '\r')) {
          F_F91FC_line_profile_clear();
        }
        goto LAB_f000_381d;
      }
      iVar3 = 0x13;
    }
    F_F5A72_clear_banks(iVar3,0);
    goto LAB_f000_381d;
  }
  if (param_1._1_1_ != '\x01') {
    if (param_1._1_1_ == '\x02') {
      F_F6EE5((uint)(byte)param_3);
    }
    else if (param_1._1_1_ != '\x03') {
      if (param_1._1_1_ == '\x10') {
        F_F5B1E_set_mains_frequency((uint)(byte)param_3);
        return;
      }
      return;
    }
    goto LAB_f000_381d;
  }
  if (param_3 == '\0') {
    iVar3 = F_F51DF_get_memory_mode();
    if (iVar3 != 0) {
      bVar1 = 0x12;
      goto LAB_f000_385a;
    }
  }
  else {
    iVar3 = F_F51DF_get_memory_mode();
    if (iVar3 != 1) {
      bVar1 = 0x13;
LAB_f000_385a:
      F_F5DB8_photo_text(bVar1,0,(undefined1 *)0x0,0);
    }
  }
  F_F51AF_set_memory_mode((uint)(byte)param_3);
LAB_f000_381d:
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F38A1_cdb_C3_image_setting f264:1261 */

undefined2 __cdecl16far F_F38A1_cdb_C3_image_setting(byte param_1)

{
  byte bVar1;
  uint unaff_SS;
  uint uVar2;
  undefined4 *puVar3;
  char local_44;
  byte local_43;
  undefined4 local_42;
  undefined2 local_4;
  
  F_F245C_dma_setup(1,(uint)&local_44,unaff_SS,(uint)param_1);
  F_F2556_scsi_data_phase(1,(uint)param_1);
  F_F25CD_scsi_run_transfer();
  local_4 = F_F5C7D_read_word_argument();
  if (local_44 == '\b') {
    if (local_43 == 0) {
      F_F56AA_frame_interrupt_off();
    }
    F_F56E5_set_freeze_pending((uint)(local_43 != 0));
  }
  else if (local_44 == '\a') {
    if (local_43 == 0) {
      F_F57B6_port218_bit0_off();
    }
    else {
      F_F579E_port218_bit0_on();
    }
  }
  else if (local_44 == '\x06') {
    if (local_43 == 0) {
      F_F57E6_port218_bit1_on();
    }
    else {
      F_F57CE_port218_bit1_off();
    }
  }
  else if (local_44 == '\x05') {
    if (local_43 < 5) {
                    /* WARNING: Switch is manually overridden */
      switch((undefined4)*(undefined2 *)((uint)local_43 * 2 + 0x131a)) {
      case 0xf3964:
        F_F573F_out_21A((undefined1)local_42);
        break;
      case 0xf396e:
        F_F5752_out_21E(CONCAT11((undefined1)local_42,local_42._1_1_));
        break;
      case 0xf3985:
        F_F5765_out_21C(CONCAT11((undefined1)local_42,local_42._1_1_));
        break;
      case 0xf399c:
        F_F5778_out_214(local_42._1_1_);
        break;
      case 0xf39a7:
        F_F578B_out_212(local_42._1_1_);
      }
    }
  }
  else if (local_44 == '\x04') {
    F_F562A_clear_text_area();
  }
  else if (local_44 == '\x03') {
    F_F545B_put_char((undefined1)local_42,local_42._1_1_,(byte)(local_42 >> 0x10));
  }
  else if (local_44 == '\x02') {
    F_F3B53_photo_start();
  }
  else if (local_44 == '\x01') {
    if (local_43 == 0) {
      F_F5DB8_photo_text(0xc,(uint)((local_42 & 0x10) != 0),(undefined1 *)0x0,0);
      F_F5DB8_photo_text(0xd,(uint)((local_42 & 8) != 0),(undefined1 *)0x0,0);
      F_F5DB8_photo_text(0xe,(uint)((local_42 & 4) != 0),(undefined1 *)0x0,0);
      F_F5DB8_photo_text(0xf,(uint)((local_42 & 2) != 0),(undefined1 *)0x0,0);
      F_F5DB8_photo_text(0x11,local_42._1_1_ & 3,(undefined1 *)0x0,0);
      F_F5DB8_photo_text(0x10,(uint)((local_42 & 1) != 0),(undefined1 *)0x0,0);
      unaff_SS = 0;
      puVar3 = (undefined4 *)0x0;
      uVar2 = (uint)((local_42 & 0x8000) != 0);
      bVar1 = 0xb;
    }
    else if (local_43 == 1) {
      puVar3 = &local_42;
      uVar2 = 0;
      bVar1 = 7;
    }
    else if (local_43 == 2) {
      puVar3 = &local_42;
      uVar2 = 0;
      bVar1 = 6;
    }
    else if (local_43 == 3) {
      puVar3 = &local_42;
      uVar2 = 0;
      bVar1 = 8;
    }
    else if (local_43 == 4) {
      unaff_SS = 0;
      puVar3 = (undefined4 *)0x0;
      uVar2 = 0;
      bVar1 = 0x16;
    }
    else if (local_43 == 5) {
      puVar3 = &local_42;
      uVar2 = 0;
      bVar1 = 0x17;
    }
    else {
      if (local_43 != 6) goto LAB_f000_3b41;
      unaff_SS = 0;
      puVar3 = (undefined4 *)0x0;
      uVar2 = CONCAT11((undefined1)local_42,local_42._1_1_);
      bVar1 = 0x18;
    }
    F_F5DB8_photo_text(bVar1,uVar2,(undefined1 *)puVar3,unaff_SS);
  }
LAB_f000_3b41:
  F_F244A_scsi_set_status(0);
  return local_4;
}


/* ==== F_F3B53_photo_start f264:1513 */

undefined2 __cdecl16far F_F3B53_photo_start(void)

{
  out(0x160,1);
  return 1;
}


/* ==== F_F3B66_photo_status_check f264:1526 */

undefined2 __cdecl16far F_F3B66_photo_status_check(void)

{
  byte bVar1;
  int iVar2;
  undefined2 uVar3;
  
  bVar1 = in(0x150);
  iVar2 = F_F70E1((uint)(bVar1 & 1));
  uVar3 = 0;
  if (iVar2 != 0) {
    uVar3 = F_F4BFC_mark_something_new();
    if ((bVar1 & 1) == 0) {
      uVar3 = 0;
      out(0x160,0);
    }
  }
  return uVar3;
}


/* ==== F_F3B9D_cdb_D0_read_all_registers f264:155d */

void __cdecl16near F_F3B9D_cdb_D0_read_all_registers(byte param_1)

{
  F_F24D9_dma_setup_2(0,0x4c86,0x40,(uint)param_1 << 2);
  F_F2556_scsi_data_phase(0,(uint)param_1 * 4);
  F_F25CD_scsi_run_transfer();
  F_F4C1E_clear_new_marks();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F3BE6 f264:15a6 */

void __cdecl16near F_F3BE6(void)

{
  F_F0371_delay(20000);
  F_F4C1E_clear_new_marks();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F3C0A_cdb_D1_read_events f264:15ca */

void __cdecl16near F_F3C0A_cdb_D1_read_events(void)

{
  F_F24D9_dma_setup_2(0,0x29f4,0x40,0x1e);
  F_F2556_scsi_data_phase(0,0x1e);
  F_F25CD_scsi_run_transfer();
  DAT_0000_2df4 = 0;
  DAT_0000_2dfa = 0;
  DAT_0000_2e00 = 0;
  DAT_0000_2e06 = 0;
  DAT_0000_2e0c = 0;
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F3C5C_cdb_C8_read_optics f264:161c */

void __cdecl16far F_F3C5C_cdb_C8_read_optics(undefined2 param_1,undefined2 param_2,byte param_3)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  bool bVar4;
  
  bVar4 = true;
  pcVar3 = (char *)s_OPTION_0000_1a3d + 3;
  iVar2 = 0x25;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
    bVar4 = param_1._1_1_ == *pcVar1;
  } while (!bVar4);
  if (bVar4) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(pcVar3 + (0x48 - iVar2))) {
    case 0xf3cef:
      DAT_0000_2dbe = DAT_0000_50d6;
      DAT_0000_2dbf = DAT_0000_50d7;
      DAT_0000_2dc0 = DAT_0000_50d8._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50d8;
      break;
    case 0xf3d07:
      DAT_0000_2dbe = DAT_0000_50da;
      DAT_0000_2dbf = DAT_0000_50db;
      DAT_0000_2dc0 = DAT_0000_50dc._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50dc;
      break;
    case 0xf3d1f:
      DAT_0000_2dbe = DAT_0000_50de;
      DAT_0000_2dbf = DAT_0000_50df;
      DAT_0000_2dc0 = DAT_0000_50e0._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50e0;
      break;
    case 0xf3d37:
      DAT_0000_2dbe = DAT_0000_50e2;
      DAT_0000_2dbf = DAT_0000_50e3;
      DAT_0000_2dc0 = DAT_0000_50e4._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50e4;
      break;
    case 0xf3d4f:
      DAT_0000_2dbe = DAT_0000_50e6;
      DAT_0000_2dbf = DAT_0000_50e7;
      DAT_0000_2dc0 = DAT_0000_50e8._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50e8;
      break;
    case 0xf3d67:
      DAT_0000_2dbe = DAT_0000_52b2;
      DAT_0000_2dbf = DAT_0000_52b3;
      DAT_0000_2dc0 = DAT_0000_52b4._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_52b4;
      break;
    case 0xf3d7f:
      DAT_0000_2dbe = DAT_0000_50ea;
      DAT_0000_2dbf = DAT_0000_50eb;
      DAT_0000_2dc0 = DAT_0000_50ec._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50ec;
      break;
    case 0xf3d97:
      DAT_0000_2dbe = DAT_0000_50ee;
      DAT_0000_2dbf = DAT_0000_50ef;
      DAT_0000_2dc0 = DAT_0000_50f0._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50f0;
      break;
    case 0xf3daf:
      DAT_0000_2dbe = DAT_0000_50f2;
      DAT_0000_2dbf = DAT_0000_50f3;
      DAT_0000_2dc0 = DAT_0000_50f4._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50f4;
      break;
    case 0xf3dc7:
      DAT_0000_2dbe = DAT_0000_50f6;
      DAT_0000_2dbf = DAT_0000_50f7;
      DAT_0000_2dc0 = DAT_0000_50f8._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50f8;
      break;
    case 0xf3ddf:
      DAT_0000_2dbe = DAT_0000_50fa;
      DAT_0000_2dbf = DAT_0000_50fb;
      DAT_0000_2dc0 = DAT_0000_50fc._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50fc;
      break;
    case 0xf3df7:
      DAT_0000_2dbe = DAT_0000_50fe;
      DAT_0000_2dbf = DAT_0000_50ff;
      DAT_0000_2dc0 = DAT_0000_5100._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5100;
      break;
    case 0xf3e0f:
      DAT_0000_2dbe = DAT_0000_5102;
      DAT_0000_2dbf = DAT_0000_5103;
      DAT_0000_2dc0 = DAT_0000_5104._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5104;
      break;
    case 0xf3e27:
      DAT_0000_2dbe = DAT_0000_5106;
      DAT_0000_2dbf = DAT_0000_5107;
      DAT_0000_2dc0 = DAT_0000_5108._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5108;
      break;
    case 0xf3e3f:
      DAT_0000_2dbe = DAT_0000_510a;
      DAT_0000_2dbf = DAT_0000_510b;
      DAT_0000_2dc0 = DAT_0000_510c._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_510c;
      break;
    case 0xf3e57:
      DAT_0000_2dbe = DAT_0000_510e;
      DAT_0000_2dbf = DAT_0000_510f;
      DAT_0000_2dc0 = DAT_0000_5110._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5110;
      break;
    case 0xf3e6f:
      DAT_0000_2dbe = DAT_0000_5112;
      DAT_0000_2dbf = DAT_0000_5113;
      DAT_0000_2dc0 = DAT_0000_5114._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5114;
      break;
    case 0xf3e87:
      DAT_0000_2dbe = DAT_0000_5116;
      DAT_0000_2dbf = DAT_0000_5117;
      DAT_0000_2dc0 = DAT_0000_5118._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5118;
      break;
    case 0xf3e9f:
      DAT_0000_2dbe = DAT_0000_511a;
      DAT_0000_2dbf = DAT_0000_511b;
      DAT_0000_2dc0 = DAT_0000_511c._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_511c;
      break;
    case 0xf3eb7:
      DAT_0000_2dbe = DAT_0000_511e;
      DAT_0000_2dbf = DAT_0000_511f;
      DAT_0000_2dc0 = DAT_0000_5121;
      DAT_0000_2dc1 = DAT_0000_5120;
      break;
    case 0xf3ecf:
      DAT_0000_2dbe = DAT_0000_5122;
      DAT_0000_2dbf = DAT_0000_5123;
      DAT_0000_2dc0 = DAT_0000_5124._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5124;
      break;
    case 0xf3ee7:
      DAT_0000_2dbe = DAT_0000_5126;
      DAT_0000_2dbf = DAT_0000_5127;
      DAT_0000_2dc0 = DAT_0000_5128._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5128;
      break;
    case 0xf3eff:
      DAT_0000_2dbe = DAT_0000_512a;
      DAT_0000_2dbf = DAT_0000_512b;
      DAT_0000_2dc0 = DAT_0000_512c._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_512c;
      break;
    case 0xf3f17:
      DAT_0000_2dbe = DAT_0000_512e;
      DAT_0000_2dbf = DAT_0000_512f;
      DAT_0000_2dc0 = DAT_0000_5130._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5130;
      break;
    case 0xf3f2f:
      DAT_0000_2dbe = DAT_0000_5132;
      DAT_0000_2dbf = DAT_0000_5133;
      DAT_0000_2dc0 = DAT_0000_5134._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5134;
      break;
    case 0xf3f47:
      DAT_0000_2dbe = DAT_0000_5136;
      DAT_0000_2dbf = DAT_0000_5137;
      DAT_0000_2dc0 = DAT_0000_5138._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5138;
      break;
    case 0xf3f5f:
      DAT_0000_2dbe = DAT_0000_513a;
      DAT_0000_2dbf = DAT_0000_513b;
      DAT_0000_2dc0 = DAT_0000_513c._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_513c;
      break;
    case 0xf3f77:
      DAT_0000_2dbe = DAT_0000_513e;
      DAT_0000_2dbf = DAT_0000_513f;
      DAT_0000_2dc0 = DAT_0000_5140._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5140;
      break;
    case 0xf3f8f:
      DAT_0000_2dbe = DAT_0000_5142;
      DAT_0000_2dbf = DAT_0000_5143;
      DAT_0000_2dc0 = DAT_0000_5144._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5144;
      break;
    case 0xf3fa7:
      DAT_0000_2dbe = DAT_0000_5146;
      DAT_0000_2dbf = DAT_0000_5147;
      DAT_0000_2dc0 = DAT_0000_5148._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5148;
      break;
    case 0xf3fbf:
      DAT_0000_2dbe = DAT_0000_514a;
      DAT_0000_2dbf = DAT_0000_514b;
      DAT_0000_2dc0 = DAT_0000_514c._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_514c;
      break;
    case 0xf3fd7:
      DAT_0000_2dbe = DAT_0000_514e;
      DAT_0000_2dbf = DAT_0000_514f;
      DAT_0000_2dc0 = DAT_0000_5150._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5150;
      break;
    case 0xf3fee:
      DAT_0000_2dbe = DAT_0000_5152;
      DAT_0000_2dbf = DAT_0000_5153;
      DAT_0000_2dc0 = DAT_0000_5154._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5154;
      break;
    case 0xf4005:
      DAT_0000_2dbe = DAT_0000_5156;
      DAT_0000_2dbf = DAT_0000_5157;
      DAT_0000_2dc0 = DAT_0000_5158._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5158;
      break;
    case 0xf401c:
      DAT_0000_2dbe = DAT_0000_515a;
      DAT_0000_2dbf = DAT_0000_515b;
      DAT_0000_2dc0 = DAT_0000_515c._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_515c;
      break;
    case 0xf4033:
      DAT_0000_2dbe = DAT_0000_515e;
      DAT_0000_2dbf = DAT_0000_515f;
      DAT_0000_2dc0 = DAT_0000_5160._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5160;
      break;
    case 0xf404a:
      DAT_0000_2dbe = DAT_0000_52ca;
      DAT_0000_2dbf = DAT_0000_52cb;
      DAT_0000_2dc0 = DAT_0000_52cc._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_52cc;
    }
  }
  F_F245C_dma_setup(0,0x29be,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F4097_cdb_C6_read_gun f264:1a57 */

void __cdecl16far F_F4097_cdb_C6_read_gun(uint param_1,undefined2 param_2,byte param_3)

{
  uint uVar1;
  
  uVar1 = (param_1 >> 8) - 0x10;
  if (uVar1 < 9) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar1 * 2 + 0x1a77)) {
    case 0xf40c9:
      DAT_0000_2dc2 = DAT_0000_50be;
      DAT_0000_2dc3 = DAT_0000_50bf;
      DAT_0000_2dc4 = DAT_0000_50c0._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50c0;
      break;
    case 0xf40e1:
      DAT_0000_2dc2 = DAT_0000_50c2;
      DAT_0000_2dc3 = DAT_0000_50c3;
      DAT_0000_2dc4 = DAT_0000_50c4._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50c4;
      break;
    case 0xf40f9:
      DAT_0000_2dc2 = DAT_0000_50c6;
      DAT_0000_2dc3 = DAT_0000_50c7;
      DAT_0000_2dc4 = DAT_0000_50c8._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50c8;
      break;
    case 0xf4111:
      DAT_0000_2dc2 = DAT_0000_50ca;
      DAT_0000_2dc3 = DAT_0000_50cb;
      DAT_0000_2dc4 = DAT_0000_50cc._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50cc;
      break;
    case 0xf4128:
      DAT_0000_2dc2 = DAT_0000_50ce;
      DAT_0000_2dc3 = DAT_0000_50cf;
      DAT_0000_2dc4 = DAT_0000_50d0._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50d0;
      break;
    case 0xf413f:
      DAT_0000_2dc2 = DAT_0000_50d2;
      DAT_0000_2dc3 = DAT_0000_50d3;
      DAT_0000_2dc4 = DAT_0000_50d4._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50d4;
      break;
    case 0xf4156:
      DAT_0000_2dc2 = DAT_0000_523e;
      DAT_0000_2dc3 = DAT_0000_523f;
      DAT_0000_2dc4 = DAT_0000_5240._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_5240;
      break;
    case 0xf416d:
      DAT_0000_2dc2 = DAT_0000_52b6;
      DAT_0000_2dc3 = DAT_0000_52b7;
      DAT_0000_2dc4 = DAT_0000_52b8._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_52b8;
      break;
    case 0xf4184:
      DAT_0000_2dc2 = DAT_0000_52de;
      DAT_0000_2dc3 = DAT_0000_52df;
      DAT_0000_2dc4 = DAT_0000_52e0._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_52e0;
    }
  }
  F_F245C_dma_setup(0,0x29c2,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F41D0_cdb_C7_read_lab6 f264:1b90 */

void __cdecl16far F_F41D0_cdb_C7_read_lab6(undefined2 param_1,undefined2 param_2,byte param_3)

{
  if (param_1._1_1_ == '\0') {
    DAT_0000_2dc6 = 0;
    DAT_0000_2dc7 = (DAT_0000_5094 & 4) != 0;
    DAT_0000_2dc8 = DAT_0000_5245;
    DAT_0000_2dc9 = DAT_0000_5244;
    DAT_0000_2dca = DAT_0000_5249;
    DAT_0000_2dcb = DAT_0000_5248;
    DAT_0000_2dcc = DAT_0000_524d;
    DAT_0000_2dcd = DAT_0000_524c;
    DAT_0000_2dce = DAT_0000_5251;
    DAT_0000_2dcf = DAT_0000_5250;
    DAT_0000_2dd0 = DAT_0000_5255;
    DAT_0000_2dd1 = DAT_0000_5254;
    DAT_0000_2dd2 = DAT_0000_5259;
    DAT_0000_2dd3 = DAT_0000_5258;
    DAT_0000_2dd4 = DAT_0000_525d;
    DAT_0000_2dd5 = DAT_0000_525c;
    DAT_0000_2dd6 = DAT_0000_5261;
    DAT_0000_2dd7 = DAT_0000_5260;
  }
  F_F245C_dma_setup(0,0x29c6,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F428E_cdb_C4_read_vacuum f264:1c4e */

void __cdecl16far F_F428E_cdb_C4_read_vacuum(uint param_1,undefined2 param_2,byte param_3)

{
  if (param_1 >> 8 < 6) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((param_1 >> 8) * 2 + 0x1c6b)) {
    case 0xf42b7:
      DAT_0000_2dd8 = DAT_0000_5086;
      DAT_0000_2dd9 = DAT_0000_5087;
      DAT_0000_2dda = DAT_0000_5088._1_1_;
      DAT_0000_2ddb = (undefined1)DAT_0000_5088;
      break;
    case 0xf42ce:
      DAT_0000_2dd8 = DAT_0000_508a;
      DAT_0000_2dd9 = DAT_0000_508b;
      DAT_0000_2dda = DAT_0000_508c._1_1_;
      DAT_0000_2ddb = (undefined1)DAT_0000_508c;
      break;
    case 0xf42e5:
      DAT_0000_2dd8 = DAT_0000_508e;
      DAT_0000_2dd9 = DAT_0000_508f;
      DAT_0000_2dda = DAT_0000_5091;
      DAT_0000_2ddb = DAT_0000_5090;
      break;
    case 0xf42fc:
      DAT_0000_2dd8 = DAT_0000_5092;
      DAT_0000_2dd9 = DAT_0000_5093;
      DAT_0000_2dda = DAT_0000_5095;
      DAT_0000_2ddb = DAT_0000_5094;
      break;
    case 0xf4313:
      DAT_0000_2dd8 = DAT_0000_50ba;
      DAT_0000_2dd9 = DAT_0000_50bb;
      DAT_0000_2dda = DAT_0000_50bc._1_1_;
      DAT_0000_2ddb = (undefined1)DAT_0000_50bc;
      break;
    case 0xf432a:
      DAT_0000_2dd8 = DAT_0000_52da;
      DAT_0000_2dd9 = DAT_0000_52db;
      DAT_0000_2dda = DAT_0000_52dd;
      DAT_0000_2ddb = DAT_0000_52dc;
    }
  }
  F_F245C_dma_setup(0,0x29d8,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F4376_cdb_C5_read_lv f264:1d36 */

void __cdecl16far F_F4376_cdb_C5_read_lv(uint param_1,undefined2 param_2,byte param_3)

{
  uint in_DX;
  uint uVar1;
  int iVar2;
  
  uVar1 = (param_1 >> 8) - 4;
  if (uVar1 < 0xe) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar1 * 2 + 0x1d56)) {
    case 0xf43b2:
      DAT_0000_2ddc = DAT_0000_5096;
      DAT_0000_2ddd = DAT_0000_5097;
      DAT_0000_2dde = DAT_0000_5099;
      DAT_0000_2ddf = DAT_0000_5098;
      break;
    case 0xf43ca:
      DAT_0000_2ddc = DAT_0000_509a;
      DAT_0000_2ddd = DAT_0000_509b;
      DAT_0000_2dde = DAT_0000_509d;
      DAT_0000_2ddf = DAT_0000_509c;
      break;
    case 0xf43e2:
      DAT_0000_2ddc = DAT_0000_509e;
      DAT_0000_2ddd = DAT_0000_509f;
      DAT_0000_2dde = DAT_0000_50a1;
      DAT_0000_2ddf = DAT_0000_50a0;
      break;
    case 0xf43fa:
      DAT_0000_2ddc = DAT_0000_50a2;
      DAT_0000_2ddd = DAT_0000_50a3;
      DAT_0000_2dde = DAT_0000_50a4._1_1_;
      DAT_0000_2ddf = (undefined1)DAT_0000_50a4;
      break;
    case 0xf4412:
      DAT_0000_2ddc = DAT_0000_50a6;
      DAT_0000_2ddd = DAT_0000_50a7;
      DAT_0000_2dde = DAT_0000_50a9;
      DAT_0000_2ddf = DAT_0000_50a8;
      break;
    case 0xf442a:
      DAT_0000_2ddc = DAT_0000_50aa;
      DAT_0000_2ddd = DAT_0000_50ab;
      DAT_0000_2dde = DAT_0000_50ad;
      DAT_0000_2ddf = DAT_0000_50ac;
      break;
    case 0xf4441:
      DAT_0000_2ddc = DAT_0000_50ae;
      DAT_0000_2ddd = DAT_0000_50af;
      DAT_0000_2dde = DAT_0000_50b1;
      DAT_0000_2ddf = DAT_0000_50b0;
      break;
    case 0xf4458:
      DAT_0000_2ddc = DAT_0000_50b2;
      DAT_0000_2ddd = DAT_0000_50b3;
      DAT_0000_2dde = DAT_0000_50b5;
      DAT_0000_2ddf = DAT_0000_50b4;
      break;
    case 0xf446f:
      iVar2 = 100;
      uVar1 = F_F91EB();
      F_F245C_dma_setup(0,uVar1,in_DX,iVar2);
      F_F2556_scsi_data_phase(0,100);
      F_F25CD_scsi_run_transfer();
      F_F244A_scsi_set_status(0);
      F_F4B6B();
      return;
    case 0xf44a4:
      DAT_0000_2ddc = DAT_0000_52ae;
      DAT_0000_2ddd = DAT_0000_52af;
      DAT_0000_2dde = DAT_0000_52b0._1_1_;
      DAT_0000_2ddf = (undefined1)DAT_0000_52b0;
    }
  }
  F_F245C_dma_setup(0,0x29dc,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F44F0_cdb_CA_read_auto f264:1eb0 */

void __cdecl16far F_F44F0_cdb_CA_read_auto(uint param_1,undefined2 param_2,byte param_3)

{
  undefined2 uVar1;
  uint uVar2;
  
  uVar2 = (param_1 >> 8) - 0x90;
  if (uVar2 < 0x10) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x1ed1)) {
    case 0xf4531:
      DAT_0000_2de0 = DAT_0000_5162;
      DAT_0000_2de1 = DAT_0000_5163;
      DAT_0000_2de2 = DAT_0000_5164._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_5164;
      break;
    case 0xf4549:
      DAT_0000_2de0 = DAT_0000_5166;
      DAT_0000_2de1 = DAT_0000_5167;
      DAT_0000_2de2 = DAT_0000_5168._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_5168;
      break;
    case 0xf4561:
      DAT_0000_2de0 = DAT_0000_516a;
      DAT_0000_2de1 = DAT_0000_516b;
      DAT_0000_2de2 = DAT_0000_516c._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_516c;
      break;
    case 0xf4579:
      DAT_0000_2de0 = DAT_0000_51b6;
      DAT_0000_2de1 = DAT_0000_51b7;
      DAT_0000_2de2 = DAT_0000_51b8._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_51b8;
      break;
    case 0xf4591:
      DAT_0000_2de0 = DAT_0000_51ce;
      DAT_0000_2de1 = DAT_0000_51cf;
      DAT_0000_2de2 = DAT_0000_51d0._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_51d0;
      break;
    case 0xf45a9:
      DAT_0000_2de0 = DAT_0000_5236;
      DAT_0000_2de1 = DAT_0000_5237;
      DAT_0000_2de2 = DAT_0000_5238._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_5238;
      break;
    case 0xf45c1:
      DAT_0000_2de0 = DAT_0000_528a;
      DAT_0000_2de1 = DAT_0000_528b;
      DAT_0000_2de2 = DAT_0000_528d;
      DAT_0000_2de3 = DAT_0000_528c;
      break;
    case 0xf45d9:
      DAT_0000_2de0 = DAT_0000_528e;
      DAT_0000_2de1 = DAT_0000_528f;
      DAT_0000_2de2 = DAT_0000_5291;
      DAT_0000_2de3 = DAT_0000_5290;
      break;
    case 0xf45f1:
      DAT_0000_2de0 = DAT_0000_5292;
      DAT_0000_2de1 = DAT_0000_5293;
      DAT_0000_2de2 = DAT_0000_5295;
      DAT_0000_2de3 = DAT_0000_5294;
      break;
    case 0xf4609:
      DAT_0000_2de0 = DAT_0000_5296;
      DAT_0000_2de1 = DAT_0000_5297;
      DAT_0000_2de2 = DAT_0000_5299;
      DAT_0000_2de3 = DAT_0000_5298;
      break;
    case 0xf4621:
      DAT_0000_2de0 = DAT_0000_529a;
      DAT_0000_2de1 = DAT_0000_529b;
      DAT_0000_2de2 = DAT_0000_529d;
      DAT_0000_2de3 = DAT_0000_529c;
      break;
    case 0xf4638:
      DAT_0000_2de0 = DAT_0000_529e;
      DAT_0000_2de1 = DAT_0000_529f;
      DAT_0000_2de2 = DAT_0000_52a1;
      DAT_0000_2de3 = DAT_0000_52a0;
      break;
    case 0xf464f:
      DAT_0000_2de0 = 0;
      DAT_0000_2de1 = 0;
      DAT_0000_2de2 = 0;
      uVar1 = F_F9727();
      DAT_0000_2de3 = (undefined1)uVar1;
      break;
    case 0xf4665:
      DAT_0000_2de0 = DAT_0000_52ce;
      DAT_0000_2de1 = DAT_0000_52cf;
      DAT_0000_2de2 = DAT_0000_52d0._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_52d0;
      break;
    case 0xf467c:
      DAT_0000_2de0 = DAT_0000_52d2;
      DAT_0000_2de1 = DAT_0000_52d3;
      DAT_0000_2de2 = DAT_0000_52d4._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_52d4;
      break;
    case 0xf4693:
      DAT_0000_2de0 = DAT_0000_52d6;
      DAT_0000_2de1 = DAT_0000_52d7;
      DAT_0000_2de2 = DAT_0000_52d8._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_52d8;
    }
  }
  F_F245C_dma_setup(0,0x29e0,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F46DF_cdb_CB_read_stage f264:209f */

void __cdecl16far F_F46DF_cdb_CB_read_stage(undefined2 param_1,undefined2 param_2,byte param_3)

{
  undefined1 *puVar1;
  
  if (param_1._1_1_ == -0x1b) {
    DAT_0000_2de4 = DAT_0000_52be;
    DAT_0000_2de5 = DAT_0000_52bf;
    DAT_0000_2de6 = DAT_0000_52c1;
    DAT_0000_2de7 = DAT_0000_52c0;
  }
  else if (param_1._1_1_ == -0x19) {
    DAT_0000_2de4 = DAT_0000_52c6;
    DAT_0000_2de5 = DAT_0000_52c7;
    DAT_0000_2de6 = DAT_0000_52c9;
    DAT_0000_2de7 = DAT_0000_52c8;
  }
  else if (param_1._1_1_ == -0x1a) {
    puVar1 = (undefined1 *)&DAT_0000_2df4;
    goto LAB_f000_4740;
  }
  puVar1 = (undefined1 *)&DAT_0000_2de4;
LAB_f000_4740:
  F_F245C_dma_setup(0,(uint)puVar1,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F476B_cdb_CC_read_system f264:212b */

void __cdecl16far F_F476B_cdb_CC_read_system(undefined2 param_1,undefined2 param_2,byte param_3)

{
  undefined2 uVar1;
  
  if (param_1._1_1_ == '\x02') {
    DAT_0000_2de8 = 0;
    DAT_0000_2de9 = 2;
    uVar1 = F_F6F1C();
    DAT_0000_2dea = (undefined1)((uint)uVar1 >> 8);
    uVar1 = F_F6F1C();
    DAT_0000_2deb = (undefined1)uVar1;
  }
  else if (param_1._1_1_ == -0x80) {
    DAT_0000_2de8 = 2;
    DAT_0000_2de9 = 0x60;
    DAT_0000_2dea = 0;
    DAT_0000_2deb = 0x98;
  }
  else if (param_1._1_1_ == -0x7f) {
    DAT_0000_2de8 = 0;
    DAT_0000_2de9 = 0;
    uVar1 = F_F010F();
    DAT_0000_2dea = (undefined1)((uint)uVar1 >> 8);
    uVar1 = F_F010F();
    DAT_0000_2deb = (undefined1)uVar1;
  }
  else {
    DAT_0000_2de8 = 0;
    DAT_0000_2de9 = 0;
    DAT_0000_2dea = 0;
    DAT_0000_2deb = 0;
  }
  F_F245C_dma_setup(0,0x29e8,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F482A_cdb_CE_read_options f264:21ea */

void __cdecl16far
F_F482A_cdb_CE_read_options(undefined2 param_1,undefined2 param_2,uint param_3,undefined2 param_4,undefined2 param_5)

{
  char *pcVar1;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined2 uVar2;
  int iVar3;
  char *pcVar4;
  bool bVar5;
  
  bVar5 = true;
  pcVar4 = (char *)0x220f;
  iVar3 = 0xf;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    bVar5 = param_1._1_1_ == *pcVar1;
  } while (!bVar5);
  if (bVar5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(pcVar4 + (0x1c - iVar3))) {
    case 0xf487c:
      DAT_0000_2dec = DAT_0000_51de;
      DAT_0000_2ded = DAT_0000_51df;
      DAT_0000_2dee = DAT_0000_51e0._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51e0;
      break;
    case 0xf4894:
      DAT_0000_2dec = DAT_0000_51e2;
      DAT_0000_2ded = DAT_0000_51e3;
      DAT_0000_2dee = DAT_0000_51e4._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51e4;
      break;
    case 0xf48ac:
      DAT_0000_2dec = DAT_0000_51e6;
      DAT_0000_2ded = DAT_0000_51e7;
      DAT_0000_2dee = DAT_0000_51e8._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51e8;
      break;
    case 0xf48c4:
      DAT_0000_2dec = DAT_0000_51ea;
      DAT_0000_2ded = DAT_0000_51eb;
      DAT_0000_2dee = DAT_0000_51ec._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51ec;
      break;
    case 0xf48dc:
      DAT_0000_2dec = DAT_0000_51ee;
      DAT_0000_2ded = DAT_0000_51ef;
      DAT_0000_2dee = DAT_0000_51f0._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51f0;
      break;
    case 0xf48f4:
      DAT_0000_2dec = DAT_0000_51f2;
      DAT_0000_2ded = DAT_0000_51f3;
      DAT_0000_2dee = DAT_0000_51f5;
      DAT_0000_2def = DAT_0000_51f4;
      break;
    case 0xf490c:
      DAT_0000_2dec = DAT_0000_51fa;
      DAT_0000_2ded = DAT_0000_51fb;
      DAT_0000_2dee = DAT_0000_51fc._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51fc;
      break;
    case 0xf4924:
      DAT_0000_2dec = DAT_0000_51fe;
      DAT_0000_2ded = DAT_0000_51ff;
      DAT_0000_2dee = DAT_0000_5200._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_5200;
      break;
    case 0xf493c:
      DAT_0000_2dec = DAT_0000_5202;
      DAT_0000_2ded = DAT_0000_5203;
      DAT_0000_2dee = DAT_0000_5204._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_5204;
      break;
    case 0xf4954:
      DAT_0000_2dec = DAT_0000_5206;
      DAT_0000_2ded = DAT_0000_5207;
      DAT_0000_2dee = DAT_0000_5208._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_5208;
      break;
    case 0xf496c:
      DAT_0000_2dec = DAT_0000_52e2;
      DAT_0000_2ded = DAT_0000_52e3;
      DAT_0000_2dee = DAT_0000_52e4._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_52e4;
      break;
    case 0xf4983:
      F_F9356_cdb_D4_read_lv_table_head(param_1,param_2,(byte)param_3);
      return;
    case 0xf499f:
      DAT_0000_2dec = 0;
      DAT_0000_2ded = 0;
      F_F94C7();
      DAT_0000_2dee = extraout_AH;
      DAT_0000_2def = F_F94C7();
      break;
    case 0xf49bc:
      DAT_0000_2dec = 0;
      DAT_0000_2ded = 0;
      F_F9648();
      DAT_0000_2dee = extraout_AH_00;
      DAT_0000_2def = F_F9648();
      break;
    case 0xf49d9:
      DAT_0000_2dec = 0;
      DAT_0000_2ded = 0;
      uVar2 = F_F96C1();
      DAT_0000_2dee = (undefined1)((uint)uVar2 >> 8);
      uVar2 = F_F96C1();
      DAT_0000_2def = (undefined1)uVar2;
    }
  }
  F_F245C_dma_setup(0,0x29ec,0x40,param_3 & 0xff);
  F_F2556_scsi_data_phase(0,param_3 & 0xff);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F4A2D_cdb_D4_D5_read_lv_table f264:23ed */

void __cdecl16far
F_F4A2D_cdb_D4_D5_read_lv_table(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
       undefined2 param_5)

{
  if (param_1._1_1_ == -0x7e) {
    F_F945F();
  }
  else if (param_1._1_1_ == -0x7c) {
    F_F9659();
  }
  else {
    F_F245C_dma_setup(0,0x29f0,0x40,CONCAT11(param_4._1_1_,(undefined1)param_5));
    F_F2556_scsi_data_phase(0,CONCAT11(param_4._1_1_,(undefined1)param_5));
    F_F25CD_scsi_run_transfer();
    F_F244A_scsi_set_status(0);
  }
  return;
}


/* ==== F_F4AC2_cdb_DE_read_version f264:2482 */

void __cdecl16far F_F4AC2_cdb_DE_read_version(uint param_1,undefined2 param_2,byte param_3)

{
  undefined2 *puVar1;
  uint in_DX;
  
  puVar1 = F_F0000();
  F_F245C_dma_setup(0,(uint)(puVar1 + (param_1 >> 8) * 0xc),in_DX,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F4B1C_set_FB_evac_request f264:24dc */

undefined2 __cdecl16far F_F4B1C_set_FB_evac_request(void)

{
  DAT_0000_5282 = 1;
  DAT_0000_5283 = 0xfb;
  DAT_0000_5284 = 0;
  return 1;
}


/* ==== F_F4B3B f264:24fb */

void __cdecl16far F_F4B3B(undefined2 param_1)

{
  DAT_0000_50a4 = param_1;
  return;
}


/* ==== F_F4B4D f264:250d */

undefined2 __cdecl16far F_F4B4D(void)

{
  return DAT_0000_50a4;
}


/* ==== F_F4B5C f264:251c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16far F_F4B5C(void)

{
  return _DAT_0000_50b4;
}


/* ==== F_F4B6B f264:252b */

undefined2 __cdecl16far F_F4B6B(void)

{
  DAT_0000_52ae = 1;
  DAT_0000_52af = 0x4b;
  DAT_0000_52b0 = 0;
  return 1;
}


/* ==== F_F4B8A f264:254a */
/* BRANCH LOST at F264:256F (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f4bb0) overlaps instruction at (ram,0x000f4baf)
    */

undefined2 __cdecl16far F_F4B8A(undefined2 param_1)

{
  DAT_0000_5132 = 1;
  DAT_0000_5133 = 100;
  DAT_0000_5134 = param_1;
  return 1;
}


/* ==== F_F4BB5 f264:2575 */
/* BRANCH LOST at F264:259A (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f4bdb) overlaps instruction at (ram,0x000f4bda)
    */

undefined2 __cdecl16far F_F4BB5(undefined2 param_1)

{
  DAT_0000_5136 = 1;
  DAT_0000_5137 = 0x65;
  DAT_0000_5138 = param_1;
  return 1;
}


/* ==== F_F4BE0 f264:25a0 */

void __cdecl16far F_F4BE0(void)

{
  DAT_0000_51ca = 1;
  DAT_0000_51cb = 0xd0;
  DAT_0000_51cc = 1;
  return;
}


/* ==== F_F4BFC_mark_something_new f264:25bc */

void __cdecl16far F_F4BFC_mark_something_new(void)

{
  DAT_0000_04ca = 1;
  return;
}


/* ==== F_F4C0D_is_something_new f264:25cd */

undefined1 __cdecl16far F_F4C0D_is_something_new(void)

{
  return DAT_0000_04ca;
}


/* ==== F_F4C1E_clear_new_marks f264:25de */

void __cdecl16far F_F4C1E_clear_new_marks(void)

{
  undefined1 *local_a;
  int local_4;
  
  local_a = &DAT_0000_5086;
  for (local_4 = 0; local_4 < 0x98; local_4 = local_4 + 1) {
    *local_a = 0;
    local_a = (undefined1 *)CONCAT22(local_a._2_2_,(undefined1 *)local_a + 4);
  }
  DAT_0000_04ca = 0;
  return;
}


/* ==== F_F4C5E_answer_evac_request f264:261e */

void __cdecl16far F_F4C5E_answer_evac_request(void)

{
  int iVar1;
  
  iVar1 = F_F70D2();
  if (iVar1 == 1) {
    F_F4B1C_set_FB_evac_request();
    F_F4BFC_mark_something_new();
  }
  else {
    F_F350F_queue_message_2(0x4201);
  }
  return;
}


/* ==== F_F4C88_pc_watchdog_check f264:2648 */

void __cdecl16far F_F4C88_pc_watchdog_check(void)

{
  int iVar1;
  
  iVar1 = F_F70D2();
  if (iVar1 == 1) {
    F_F70C0(0);
  }
  else {
    F_F901E_panel_watchdog_stop();
    F_F350F_queue_message_2(0x77e1);
  }
  return;
}


/* ==== F_F4CB7_palette_init f4cb:0007 */

uint __cdecl16far F_F4CB7_palette_init(void)

{
  char cVar1;
  uint uVar2;
  byte local_5;
  uint local_4;
  
  out(0x224,0xff);
  out(0x220,0);
  for (local_4 = 0; local_4 < 0x100; local_4 = local_4 + 1) {
    cVar1 = in(0x220);
    if ((int)cVar1 != (local_4 & 0xff)) {
      out(0x220,(undefined1)local_4);
    }
    for (local_5 = 0; local_5 < 3; local_5 = local_5 + 1) {
      out(0x222,(undefined1)local_4);
      F_F0371_delay(10);
    }
  }
  uVar2 = 0;
  out(0x228,0);
  for (local_4 = 0; local_4 < 0x10; local_4 = local_4 + 1) {
    cVar1 = in(0x228);
    uVar2 = (uint)cVar1;
    if (uVar2 != (local_4 & 0xff)) {
      uVar2 = CONCAT11(cVar1 >> 7,(undefined1)local_4);
      out(0x228,(undefined1)local_4);
    }
    for (local_5 = 0; local_5 < 3; local_5 = local_5 + 1) {
      out(0x22a,*(undefined1 *)(local_4 + 0x132));
      uVar2 = F_F0371_delay(10);
    }
  }
  return uVar2;
}


/* ==== F_F4D6C_average_lut_build f4cb:00bc */

void __cdecl16far F_F4D6C_average_lut_build(int param_1)

{
  uint3 uVar1;
  ulong uVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  undefined1 local_10;
  undefined1 *local_8;
  int local_6;
  uint local_4;
  
  local_8 = (undefined1 *)0x0;
  F_F5816_port218_bit3_off();
  F_F572C_select_bank(0x1e);
  do {
    bVar3 = in(0x150);
  } while ((bVar3 & 0x80) == 0);
  iVar6 = 0;
  uVar4 = F_FB041_ldiv(param_1,param_1 >> 0xf);
  for (local_4 = 0; (int)local_4 < 0x80; local_4 = local_4 + 1) {
    for (local_6 = 0; local_6 < 0x100; local_6 = local_6 + 1) {
      lVar7 = F_FAFFB_lmul(local_4,(int)local_4 >> 0xf);
      lVar8 = F_FAFFB_lmul(uVar4,iVar6);
      uVar2 = lVar8 + lVar7;
      iVar5 = 10;
      do {
        uVar1 = CONCAT12((uVar2 & 0x10000) != 0,(int)uVar2) >> 1;
        uVar2 = CONCAT22((int)((long)uVar2 >> 0x11),(int)uVar1);
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      local_10 = (undefined1)uVar1;
      *local_8 = local_10;
      local_8[1] = local_10;
      local_8 = local_8 + 2;
    }
  }
  F_F572C_select_bank(0x1f);
  local_8 = (undefined1 *)0x0;
  for (local_4 = 0x80; (int)local_4 < 0x100; local_4 = local_4 + 1) {
    for (local_6 = 0; local_6 < 0x100; local_6 = local_6 + 1) {
      lVar7 = F_FAFFB_lmul(local_4,(int)local_4 >> 0xf);
      lVar8 = F_FAFFB_lmul(uVar4,iVar6);
      uVar2 = lVar8 + lVar7;
      iVar5 = 10;
      do {
        uVar1 = CONCAT12((uVar2 & 0x10000) != 0,(int)uVar2) >> 1;
        uVar2 = CONCAT22((int)((long)uVar2 >> 0x11),(int)uVar1);
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      local_10 = (undefined1)uVar1;
      *local_8 = local_10;
      local_8[1] = local_10;
      local_8 = local_8 + 2;
    }
  }
  F_F572C_select_bank(0x80);
  iVar6 = F_F51DF_get_memory_mode();
  F_F51AF_set_memory_mode(iVar6);
  return;
}


/* ==== F_F4F02_lut_identity f4cb:0252 */

void __cdecl16far F_F4F02_lut_identity(void)

{
  byte bVar1;
  char *local_8;
  uint local_6;
  char local_3;
  
  F_F5816_port218_bit3_off();
  F_F572C_select_bank(0x1e);
  do {
    bVar1 = in(0x150);
  } while ((bVar1 & 0x80) == 0);
  local_8 = (char *)0x0;
  local_3 = '\0';
  for (local_6 = 0; local_6 < 0x8000; local_6 = local_6 + 1) {
    *local_8 = local_3;
    local_8[1] = local_3;
    local_8 = local_8 + 2;
    local_3 = local_3 + '\x01';
  }
  F_F572C_select_bank(0x1f);
  do {
    bVar1 = in(0x150);
  } while ((bVar1 & 0x80) == 0);
  local_8 = (char *)0x0;
  local_3 = '\0';
  for (local_6 = 0; local_6 < 0x8000; local_6 = local_6 + 1) {
    *local_8 = local_3;
    local_8[1] = local_3;
    local_8 = local_8 + 2;
    local_3 = local_3 + '\x01';
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F4FD8_char_ram_clear f4cb:0328 */

void __cdecl16far F_F4FD8_char_ram_clear(void)

{
  undefined1 *local_4;
  
  F_F572C_select_bank(0x9d);
  for (local_4 = (undefined1 *)0x0; local_4 < (undefined1 *)0x8000; local_4 = local_4 + 1) {
    *local_4 = 0x20;
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F502B_lut_wide f4cb:037b */

void __cdecl16far F_F502B_lut_wide(void)

{
  byte bVar1;
  char *local_8;
  uint local_6;
  char local_3;
  
  F_F57FE_port218_bit3_on();
  F_F572C_select_bank(0x1e);
  do {
    bVar1 = in(0x150);
  } while ((bVar1 & 0x80) == 0);
  local_8 = (char *)0x0;
  local_3 = '\0';
  for (local_6 = 0; local_6 < 0x8000; local_6 = local_6 + 1) {
    *local_8 = local_3;
    local_8[1] = local_3;
    if (((uint)local_8 & 0x1fe) == 0x1fe) {
      local_3 = local_3 + '\x01';
    }
    local_8 = local_8 + 2;
  }
  F_F572C_select_bank(0x1f);
  local_8 = (char *)0x0;
  local_3 = -0x80;
  for (local_6 = 0; local_6 < 0x8000; local_6 = local_6 + 1) {
    *local_8 = local_3;
    local_8[1] = local_3;
    if (((uint)local_8 & 0x1fe) == 0x1fe) {
      local_3 = local_3 + '\x01';
    }
    local_8 = local_8 + 2;
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F510F_test_ramp f4cb:045f */

void __cdecl16far F_F510F_test_ramp(void)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  int local_c;
  uint local_a;
  int local_8;
  uint local_6;
  int local_4;
  
  local_c = 0;
  F_F572C_select_bank(0);
  local_a = 0x8000;
  for (local_8 = 0; local_8 < (int)(uint)(local_a < 0xc000); local_8 = local_8 + (uint)bVar3) {
    local_6 = 0;
    for (local_4 = 0; local_4 < 1; local_4 = local_4 + (uint)bVar3) {
      iVar2 = 0x10;
      uVar1 = local_a;
      do {
        uVar1 = uVar1 << 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      *(int *)(uVar1 | local_6) = local_c;
      if (local_c == -1) {
        local_c = 0;
      }
      else {
        local_c = local_c + 0x101;
      }
      bVar3 = 0xfffd < local_6;
      local_6 = local_6 + 2;
    }
    bVar3 = 0xefff < local_a;
    local_a = local_a + 0x1000;
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F51AF_set_memory_mode f4cb:04ff */

void __cdecl16far F_F51AF_set_memory_mode(int param_1)

{
  if (param_1 == 0) {
    F_F5816_port218_bit3_off();
    DAT_0000_2e12 = 0;
  }
  else if (param_1 == 1) {
    F_F57FE_port218_bit3_on();
    DAT_0000_2e12 = 1;
  }
  return;
}


/* ==== F_F51DF_get_memory_mode f4cb:052f */

undefined2 __cdecl16far F_F51DF_get_memory_mode(void)

{
  return DAT_0000_2e12;
}


/* ==== F_F51EE_cdb_D3_fill_bank f4cb:053e */

void __cdecl16far F_F51EE_cdb_D3_fill_bank(undefined2 param_1,undefined1 param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  int local_8;
  int local_6;
  int local_4;
  
  local_8 = -0x8000;
  F_F51AF_set_memory_mode(1);
  F_F572C_select_bank((undefined1)param_1);
  do {
    bVar1 = in(0x150);
  } while ((bVar1 & 0x80) == 0);
  for (local_4 = 0; local_4 < 4; local_4 = local_4 + 1) {
    uVar4 = 0;
    iVar3 = 0x10;
    iVar2 = local_8;
    do {
      bVar5 = iVar2 < 0;
      iVar2 = iVar2 * 2;
      uVar4 = uVar4 << 1 | (uint)bVar5;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    for (local_6 = 0; -1 < local_6; local_6 = local_6 + 1) {
      *(undefined1 *)(iVar2 + local_6) = param_2;
    }
    local_8 = local_8 + 0x1000;
  }
  F_F572C_select_bank(0x80);
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F52A2_cdb_D2_test_pattern f4cb:05f2 */

void __cdecl16far F_F52A2_cdb_D2_test_pattern(int param_1)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined2 unaff_SS;
  bool bVar7;
  undefined2 *local_a18;
  int local_a16;
  undefined2 local_a14 [1280];
  undefined2 local_14;
  undefined2 local_12;
  uint local_10;
  uint local_e;
  uint local_c;
  uint local_a;
  uint local_8;
  uint local_6;
  uint local_4;
  
  local_e = 0x8000;
  local_10 = 0;
  local_12 = 0;
  local_14 = local_14 & 0xff00;
  local_a18 = (undefined2 *)0x0;
  local_a16 = -0x8000;
  F_F51AF_set_memory_mode(1);
  F_F572C_select_bank((char)local_14);
  do {
    bVar2 = in(0x150);
  } while ((bVar2 & 0x80) == 0);
  if (param_1 == 0) {
    local_a = 0x280;
    local_c = 0x1e0;
  }
  else if (param_1 == 1) {
    local_a = 0x500;
    local_c = 0x3c0;
  }
  else if (param_1 == 2) {
    local_a = 0xa00;
    local_c = 0x780;
  }
  local_14 = local_14 & 0xff;
  for (local_4 = 0; local_4 < local_a; local_4 = local_4 + 1) {
    *(undefined1 *)((int)local_a14 + local_4) = local_14._1_1_;
    local_14 = CONCAT11(local_14._1_1_ + '\x01',(char)local_14);
  }
  for (local_4 = 0; local_4 < local_c; local_4 = local_4 + 1) {
    if ((local_a >> 4) + local_e < 0xc000) {
      F_FB2B2_memcpy((undefined2 *)CONCAT22(local_a16,local_a18),(undefined2 *)CONCAT22(unaff_SS,local_a14)
              ,local_a);
      local_e = local_e + (local_a >> 4);
      local_10 = 0;
      uVar6 = 0;
      iVar5 = 0x10;
      uVar3 = local_e;
      do {
        bVar7 = (int)uVar3 < 0;
        uVar3 = uVar3 << 1;
        uVar6 = uVar6 << 1 | (uint)bVar7;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    else {
      local_8 = ((local_a >> 4) + local_e) * 0x10 + 1;
      local_6 = local_a - local_8;
      F_FB2B2_memcpy((undefined2 *)CONCAT22(local_a16,local_a18),(undefined2 *)CONCAT22(unaff_SS,local_a14)
              ,local_6);
      cVar1 = (char)local_14 + '\x01';
      local_14 = CONCAT11(local_14._1_1_,cVar1);
      F_F572C_select_bank(cVar1);
      local_e = -0x8000;
      local_10 = 0;
      iVar5 = -0x8000;
      uVar3 = 0;
      iVar4 = 0x10;
      do {
        bVar7 = iVar5 < 0;
        iVar5 = 0;
        uVar3 = uVar3 << 1 | (uint)bVar7;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
      F_FB2B2_memcpy((undefined2 *)((ulong)uVar3 << 0x10),
              (undefined2 *)CONCAT22(0x40,(undefined2 *)((int)local_a14 + local_6)),local_8);
      local_e = local_e + (local_8 >> 4);
      uVar6 = 0;
      iVar5 = 0x10;
      uVar3 = local_e;
      do {
        bVar7 = (int)uVar3 < 0;
        uVar3 = uVar3 << 1;
        uVar6 = uVar6 << 1 | (uint)bVar7;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    local_a18 = (undefined2 *)(uVar3 + local_10);
    local_a16 = uVar6 + CARRY2(uVar3,local_10);
  }
  F_F572C_select_bank(0x80);
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F545B_put_char f4cb:07ab */

void __cdecl16far F_F545B_put_char(undefined1 param_1,byte param_2,byte param_3)

{
  F_F572C_select_bank(0x9d);
  *(undefined1 *)((uint)param_3 * 0x40 + (uint)param_2) = param_1;
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F54A4_put_char_attr f4cb:07f4 */

void __cdecl16far F_F54A4_put_char_attr(byte param_1,byte param_2,byte param_3)

{
  F_F572C_select_bank(0x9d);
  if (DAT_0000_0542 != 0) {
    param_1 = param_1 | 0x80;
  }
  *(byte *)((uint)param_3 * 0x40 + (uint)param_2) = param_1;
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F54F8_put_string f4cb:0848 */

void __cdecl16far F_F54F8_put_string(char *param_1,byte param_2,byte param_3)

{
  int iVar1;
  byte local_9;
  byte *local_8;
  int local_4;
  
  F_F572C_select_bank(0x9d);
  local_8 = (byte *)((uint)param_3 * 0x40 + (uint)param_2);
  iVar1 = F_FB26F_strlen(param_1);
  for (local_4 = 0; local_4 < iVar1; local_4 = local_4 + 1) {
    local_9 = ((char *)param_1)[local_4];
    if (DAT_0000_0542 != 0) {
      local_9 = local_9 | 0x80;
    }
    *local_8 = local_9;
    local_8 = local_8 + 1;
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F558B_put_chars f4cb:08db */

void __cdecl16far F_F558B_put_chars(byte param_1,undefined4 param_2,byte param_3,byte param_4)

{
  byte local_9;
  byte *local_8;
  int local_4;
  
  F_F572C_select_bank(0x9d);
  local_8 = (byte *)((uint)param_4 * 0x40 + (uint)param_3);
  for (local_4 = 0; local_4 < (int)(uint)param_1; local_4 = local_4 + 1) {
    local_9 = *(byte *)((int)param_2 + local_4);
    if (DAT_0000_0542 != 0) {
      local_9 = local_9 | 0x80;
    }
    *local_8 = local_9;
    local_8 = local_8 + 1;
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F5618_set_text_attribute f4cb:0968 */

void __cdecl16far F_F5618_set_text_attribute(undefined2 param_1)

{
  DAT_0000_0542 = param_1;
  return;
}


/* ==== F_F562A_clear_text_area f4cb:097a */

void __cdecl16far F_F562A_clear_text_area(void)

{
  int local_8;
  int local_6;
  int local_4;
  
  F_F572C_select_bank(0x9d);
  local_8 = 0x82;
  for (local_4 = 0; local_4 < 0x18; local_4 = local_4 + 1) {
    for (local_6 = 0; local_6 < 0x24; local_6 = local_6 + 1) {
      *(undefined1 *)(local_8 + local_6) = 0x20;
    }
    local_8 = local_8 + 0x40;
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F5694_frame_interrupt_on f4cb:09e4 */

byte __cdecl16far F_F5694_frame_interrupt_on(void)

{
  byte bVar1;
  
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0x7f);
  return bVar1 & 0x7f;
}


/* ==== F_F56AA_frame_interrupt_off f4cb:09fa */

byte __cdecl16far F_F56AA_frame_interrupt_off(void)

{
  byte bVar1;
  
  bVar1 = in(0xf802);
  out(0xf802,bVar1 | 0x80);
  return bVar1 | 0x80;
}


/* ==== F_F56C0_freeze_pending_check f4cb:0a10 */

void __cdecl16far F_F56C0_freeze_pending_check(void)

{
  byte bVar1;
  
  if ((DAT_0000_2e1a == 1) && (bVar1 = in(0xf800), (bVar1 & 0x80) == 0)) {
    F_F5694_frame_interrupt_on();
    DAT_0000_2e1a = 0;
  }
  return;
}


/* ==== F_F56E5_set_freeze_pending f4cb:0a35 */

void __cdecl16far F_F56E5_set_freeze_pending(undefined2 param_1)

{
  DAT_0000_2e1a = param_1;
  return;
}


/* ==== F_F56F7 f4cb:0a47 */

void __cdecl16far F_F56F7(void)

{
  if (DAT_0000_2e1c == 1) {
    F_F4BE0();
    F_F4BFC_mark_something_new();
    DAT_0000_2e1c = 0;
  }
  return;
}


/* ==== F_F571A f4cb:0a6a */

void __cdecl16far F_F571A(undefined2 param_1)

{
  DAT_0000_2e1c = param_1;
  return;
}


/* ==== F_F572C_select_bank f4cb:0a7c */

undefined1 __cdecl16far F_F572C_select_bank(undefined1 param_1)

{
  out(0x100,param_1);
  return param_1;
}


/* ==== F_F573F_out_21A f4cb:0a8f */

undefined1 __cdecl16far F_F573F_out_21A(undefined1 param_1)

{
  out(0x21a,param_1);
  return param_1;
}


/* ==== F_F5752_out_21E f4cb:0aa2 */

undefined2 __cdecl16far F_F5752_out_21E(undefined2 param_1)

{
  out(0x21e,(char)param_1);
  return param_1;
}


/* ==== F_F5765_out_21C f4cb:0ab5 */

undefined2 __cdecl16far F_F5765_out_21C(undefined2 param_1)

{
  out(0x21c,(char)param_1);
  return param_1;
}


/* ==== F_F5778_out_214 f4cb:0ac8 */

undefined1 __cdecl16far F_F5778_out_214(undefined1 param_1)

{
  out(0x214,param_1);
  return param_1;
}


/* ==== F_F578B_out_212 f4cb:0adb */

undefined1 __cdecl16far F_F578B_out_212(undefined1 param_1)

{
  out(0x212,param_1);
  return param_1;
}


/* ==== F_F579E_port218_bit0_on f4cb:0aee */

byte __cdecl16far F_F579E_port218_bit0_on(void)

{
  DAT_0000_2e16 = DAT_0000_2e16 | 1;
  out(0x218,DAT_0000_2e16);
  return DAT_0000_2e16;
}


/* ==== F_F57B6_port218_bit0_off f4cb:0b06 */

byte __cdecl16far F_F57B6_port218_bit0_off(void)

{
  DAT_0000_2e16 = DAT_0000_2e16 & 0xfe;
  out(0x218,DAT_0000_2e16);
  return DAT_0000_2e16;
}


/* ==== F_F57CE_port218_bit1_off f4cb:0b1e */

byte __cdecl16far F_F57CE_port218_bit1_off(void)

{
  DAT_0000_2e16 = DAT_0000_2e16 & 0xfd;
  out(0x218,DAT_0000_2e16);
  return DAT_0000_2e16;
}


/* ==== F_F57E6_port218_bit1_on f4cb:0b36 */

byte __cdecl16far F_F57E6_port218_bit1_on(void)

{
  DAT_0000_2e16 = DAT_0000_2e16 | 2;
  out(0x218,DAT_0000_2e16);
  return DAT_0000_2e16;
}


/* ==== F_F57FE_port218_bit3_on f4cb:0b4e */

byte __cdecl16far F_F57FE_port218_bit3_on(void)

{
  DAT_0000_2e16 = DAT_0000_2e16 | 8;
  out(0x218,DAT_0000_2e16);
  return DAT_0000_2e16;
}


/* ==== F_F5816_port218_bit3_off f4cb:0b66 */

byte __cdecl16far F_F5816_port218_bit3_off(void)

{
  DAT_0000_2e16 = DAT_0000_2e16 & 0xf7;
  out(0x218,DAT_0000_2e16);
  return DAT_0000_2e16;
}


/* ==== F_F582E f4cb:0b7e */

undefined2 __cdecl16far F_F582E(void)

{
  return DAT_0000_2e14;
}


/* ==== F_F583D_set_scan_mode f4cb:0b8d */

uint __cdecl16far F_F583D_set_scan_mode(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  DAT_0000_2e14 = param_1;
  if (0x10 < param_1) {
    return param_1;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(param_1 * 2 + 0xbae)) {
  case 0xf5880:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0xe0;
    out(0x218,DAT_0000_2e16);
    F_F5B30_is_mains_60Hz();
    iVar1 = F_F9A79_get_emp_mode();
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 0x30;
    }
    break;
  case 0xf58ab:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f;
    out(0x218,DAT_0000_2e16);
    F_F5B30_is_mains_60Hz();
    iVar1 = F_F9A79_get_emp_mode();
    if (iVar1 == 0) {
      uVar2 = 0xc;
      break;
    }
    goto LAB_f000_5a22;
  case 0xf58cf:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f;
    out(0x218,DAT_0000_2e16);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0x51;
    }
    else {
      uVar2 = 0x55;
    }
    break;
  case 0xf58ef:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0x20;
    goto LAB_f000_58f9;
  case 0xf5914:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0x20;
    out(0x218,DAT_0000_2e16);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0xe2;
    }
    else {
      uVar2 = 0xe6;
    }
    break;
  case 0xf5939:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0x60;
    out(0x218,DAT_0000_2e16);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0xeb;
    }
    else {
      uVar2 = 0xef;
    }
    break;
  case 0xf595e:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0x80;
LAB_f000_58f9:
    out(0x218,DAT_0000_2e16);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0x9a;
    }
    else {
      uVar2 = 0x9e;
    }
    break;
  case 0xf596a:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f;
    out(0x218,DAT_0000_2e16);
    F_F5B30_is_mains_60Hz();
    uVar2 = 0xc;
    break;
  case 0xf598a:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0x20;
    out(0x218,DAT_0000_2e16);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 10;
    }
    else {
      uVar2 = 0xe;
    }
    break;
  case 0xf59ad:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0x60;
    out(0x218,DAT_0000_2e16);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0xb;
    }
    else {
      uVar2 = 0xf;
    }
    break;
  case 0xf59d0:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0x20;
    out(0x218,DAT_0000_2e16);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0x52;
    }
    else {
      uVar2 = 0x56;
    }
    break;
  case 0xf59f3:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f | 0xe0;
    out(0x218,DAT_0000_2e16);
    F_F5B30_is_mains_60Hz();
    uVar2 = 0x30;
    break;
  case 0xf5a10:
    DAT_0000_2e16 = DAT_0000_2e16 & 0x1f;
    out(0x218,DAT_0000_2e16);
    F_F5B30_is_mains_60Hz();
LAB_f000_5a22:
    uVar2 = 0x3c;
  }
  out(0x216,(char)uVar2);
  return uVar2;
}


/* ==== F_F5A2C_port210_low_bits f4cb:0d7c */

byte __cdecl16far F_F5A2C_port210_low_bits(byte param_1)

{
  DAT_0000_2e17 = DAT_0000_2e17 & 0xf0 | param_1 & 0xf;
  out(0x210,DAT_0000_2e17);
  return DAT_0000_2e17;
}


/* ==== F_F5A4D_port210_bit7 f4cb:0d9d */

byte __cdecl16far F_F5A4D_port210_bit7(char param_1)

{
  if (param_1 == '\0') {
    DAT_0000_2e17 = DAT_0000_2e17 & 0x7f;
  }
  else {
    DAT_0000_2e17 = DAT_0000_2e17 | 0x80;
  }
  out(0x210,DAT_0000_2e17);
  return DAT_0000_2e17;
}


/* ==== F_F5A72_clear_banks f4cb:0dc2 */

void __cdecl16far F_F5A72_clear_banks(int param_1,undefined1 param_2)

{
  undefined2 *puVar1;
  byte bVar2;
  int iVar3;
  undefined2 *puVar4;
  int local_4;
  
  if ((0 < param_1) && (param_1 < 0x15)) {
    F_F572C_select_bank(0);
    do {
      bVar2 = in(0x150);
    } while ((bVar2 & 0x80) == 0);
    for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
      F_F572C_select_bank((char)local_4);
      puVar4 = (undefined2 *)0x0;
      for (iVar3 = -0x8000; iVar3 != 0; iVar3 = iVar3 + -1) {
        puVar1 = puVar4;
        puVar4 = puVar4 + 1;
        *puVar1 = CONCAT11(param_2,param_2);
      }
      puVar4 = (undefined2 *)0x0;
      for (iVar3 = -0x8000; iVar3 != 0; iVar3 = iVar3 + -1) {
        puVar1 = puVar4;
        puVar4 = puVar4 + 1;
        *puVar1 = CONCAT11(param_2,param_2);
      }
      puVar4 = (undefined2 *)0x0;
      for (iVar3 = -0x8000; iVar3 != 0; iVar3 = iVar3 + -1) {
        puVar1 = puVar4;
        puVar4 = puVar4 + 1;
        *puVar1 = CONCAT11(param_2,param_2);
      }
      puVar4 = (undefined2 *)0x0;
      for (iVar3 = -0x8000; iVar3 != 0; iVar3 = iVar3 + -1) {
        puVar1 = puVar4;
        puVar4 = puVar4 + 1;
        *puVar1 = CONCAT11(param_2,param_2);
      }
    }
    F_F572C_select_bank(0x80);
  }
  return;
}


/* ==== F_F5B1E_set_mains_frequency f4cb:0e6e */

void __cdecl16far F_F5B1E_set_mains_frequency(undefined2 param_1)

{
  DAT_0000_2e1e = param_1;
  return;
}


/* ==== F_F5B30_is_mains_60Hz f4cb:0e80 */

undefined2 __cdecl16far F_F5B30_is_mains_60Hz(void)

{
  return DAT_0000_2e1e;
}


/* ==== F_F5B3F_out_170_mag_code f4cb:0e8f */

undefined1 __cdecl16far F_F5B3F_out_170_mag_code(undefined1 param_1)

{
  out(0x170,param_1);
  return param_1;
}


/* ==== F_F5B52_port320_bit7 f4cb:0ea2 */

byte __cdecl16far F_F5B52_port320_bit7(int param_1)

{
  if (param_1 == 0) {
    DAT_0000_2e18 = DAT_0000_2e18 | 0x80;
  }
  else {
    DAT_0000_2e18 = DAT_0000_2e18 & 0x7f;
  }
  out(800,DAT_0000_2e18);
  return DAT_0000_2e18;
}


/* ==== F_F5B77_port320_bits1_2 f4cb:0ec7 */

byte __cdecl16far F_F5B77_port320_bits1_2(int param_1)

{
  if (param_1 == 0) {
    DAT_0000_2e18 = DAT_0000_2e18 & 0xf9;
  }
  else {
    DAT_0000_2e18 = DAT_0000_2e18 | 6;
  }
  out(800,DAT_0000_2e18);
  return DAT_0000_2e18;
}


/* ==== F_F5B9C_port330_bit0 f4cb:0eec */

byte __cdecl16far F_F5B9C_port330_bit0(int param_1)

{
  if (param_1 == 0) {
    DAT_0000_2e19 = DAT_0000_2e19 & 0xfe;
  }
  else {
    DAT_0000_2e19 = DAT_0000_2e19 | 1;
  }
  out(0x330,DAT_0000_2e19);
  return DAT_0000_2e19;
}


/* ==== F_F5BC1_init_image_board f4cb:0f11 */

void __cdecl16far F_F5BC1_init_image_board(void)

{
  uRam000003fc = 0xd9;
  uRam000003fe = 0xf051;
  F_F583D_set_scan_mode(1);
  F_F502B_lut_wide();
  F_F4F02_lut_identity();
  F_F4FD8_char_ram_clear();
  F_F5A72_clear_banks(0x14,0x80);
  F_F573F_out_21A(0);
  F_F5752_out_21E(0);
  F_F5765_out_21C(0);
  F_F5778_out_214(0);
  F_F578B_out_212(0);
  F_F5A2C_port210_low_bits(0);
  F_F5A4D_port210_bit7('\0');
  F_F5B52_port320_bit7(0);
  F_F5B77_port320_bits1_2(0);
  F_F5B9C_port330_bit0(0);
  F_F57B6_port218_bit0_off();
  F_F57CE_port218_bit1_off();
  F_F51AF_set_memory_mode(0);
  F_F579E_port218_bit0_on();
  return;
}


/* ==== F_F5C5A f5c5:000a */

undefined2 __cdecl16far F_F5C5A(undefined2 param_1,undefined2 param_2)

{
  return param_2;
}


/* ==== F_F5C7D_read_word_argument f5c5:002d */

void __cdecl16far F_F5C7D_read_word_argument(void)

{
  return;
}


/* ==== F_F5CB8_read_long_argument f5c5:0068 */

int __cdecl16far F_F5CB8_read_long_argument(byte *param_1)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  
  pbVar2 = param_1;
  pbVar1 = (byte *)param_1;
  param_1 = (byte *)CONCAT22(param_1._2_2_,(byte *)param_1 + 1);
  pbVar3 = param_1;
  uVar4 = (uint)*pbVar2;
  iVar7 = 0x18;
  do {
    uVar4 = uVar4 * 2;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  param_1 = (byte *)CONCAT22(param_1._2_2_,pbVar1 + 2);
  pbVar2 = param_1;
  uVar5 = (uint)*pbVar3;
  iVar7 = 0x10;
  do {
    uVar5 = uVar5 * 2;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  param_1 = (byte *)CONCAT22(param_1._2_2_,pbVar1 + 3);
  uVar6 = (uint)*pbVar2;
  iVar7 = 8;
  do {
    uVar6 = uVar6 * 2;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  return uVar4 + uVar5 + uVar6 + (uint)*param_1;
}


/* ==== F_F5D78 f5c5:0128 */

void __cdecl16far F_F5D78(undefined4 param_1,undefined4 param_2,int param_3)

{
  int local_4;
  
  for (local_4 = 0; local_4 < param_3; local_4 = local_4 + 1) {
    *(undefined1 *)((int)param_2 + local_4) = *(undefined1 *)((int)param_1 + local_4);
  }
  return;
}


/* ==== F_F5DB8_photo_text f5db:0008 */

undefined2 __cdecl16far F_F5DB8_photo_text(byte param_1,uint param_2,undefined1 *param_3,undefined2 param_4)

{
  undefined2 uVar1;
  char cVar2;
  
  uVar1 = 0x40;
  if (param_1 < 0x1a) {
                    /* WARNING: Switch is manually overridden */
    cVar2 = (char)param_2;
    switch((undefined4)*(undefined2 *)((uint)param_1 * 2 + 0x25)) {
    case 0xf5e09:
      uVar1 = F_F5F0B(param_2);
      break;
    case 0xf5e13:
      uVar1 = F_F5F1D_photo_text_draw();
      break;
    case 0xf5e1a:
      uVar1 = F_F5F58_photo_text_refresh();
      break;
    case 0xf5e21:
      uVar1 = F_F60EB(param_2);
      break;
    case 0xf5e2b:
      uVar1 = F_F615F();
      break;
    case 0xf5e32:
      uVar1 = F_F6245();
      break;
    case 0xf5e39:
      uVar1 = F_F637A(cVar2);
      break;
    case 0xf5e43:
      uVar1 = F_F6450(cVar2);
      break;
    case 0xf5e4d:
      uVar1 = F_F6949(param_2);
      break;
    case 0xf5e57:
      uVar1 = F_F6A70(param_2);
      break;
    case 0xf5e61:
      uVar1 = F_F6798(param_3,param_4);
      break;
    case 0xf5e71:
      uVar1 = F_F6653(param_3,param_4);
      break;
    case 0xf5e7d:
      uVar1 = F_F6832(param_3,param_4);
      break;
    case 0xf5e89:
      uVar1 = F_F6B98(cVar2);
      break;
    case 0xf5e92:
      uVar1 = F_F6BBC(cVar2);
      break;
    case 0xf5e9b:
      uVar1 = F_F6CB6(param_2);
      break;
    case 0xf5ea4:
      uVar1 = F_F6351(param_2);
      break;
    case 0xf5ead:
      uVar1 = F_F6427(param_2);
      break;
    case 0xf5eb6:
      F_F6509(param_2);
      uVar1 = F_F65A6(param_2);
      break;
    case 0xf5ec8:
      uVar1 = F_F662A(param_2);
      break;
    case 0xf5ed1:
      uVar1 = F_F6715(param_2);
      break;
    case 0xf5eda:
      uVar1 = F_F673E(cVar2);
      break;
    case 0xf5ee3:
      uVar1 = F_F6B1F(cVar2);
      break;
    case 0xf5eec:
      uVar1 = F_F6087();
      break;
    case 0xf5ef2:
      uVar1 = F_F6CFA((undefined1 *)CONCAT22(param_4,param_3));
      break;
    case 0xf5eff:
      uVar1 = F_F6E0C(param_2);
    }
  }
  return uVar1;
}


/* ==== F_F5F0B f5db:015b */

void __cdecl16far F_F5F0B(undefined2 param_1)

{
  DAT_0000_12d6 = param_1;
  return;
}


/* ==== F_F5F1D_photo_text_draw f5db:016d */
/* BRANCH LOST at F5DB:0197 (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f5f48) overlaps instruction at (ram,0x000f5f47)
    */

void __cdecl16far F_F5F1D_photo_text_draw(void)

{
  char *pcVar1;
  
  pcVar1 = (char *)F_F010F();
  if ((pcVar1 != (char *)s_CNT__________________0000_19aa + 4) &&
     (pcVar1 = (char *)F_F010F(), pcVar1 != (char *)s_PANEL_0000_1a10 + 2)) {
    F_F010F();
  }
  F_F5F0B(1);
  F_F62A2();
  return;
}


/* ==== F_F5F58_photo_text_refresh f5db:01a8 */

void __cdecl16far F_F5F58_photo_text_refresh(void)

{
  if (DAT_0000_0552 != 0) {
    if (DAT_0000_0550 != 0) {
      F_F62E9();
    }
    DAT_0000_0552 = 0;
  }
  if (DAT_0000_0796 != 0) {
    if (DAT_0000_0794 != 0) {
      F_F63BE();
    }
    if (DAT_0000_10fc != 0) {
      F_F6494();
      F_F6532();
    }
    DAT_0000_0796 = 0;
  }
  if (DAT_0000_11fc != 0) {
    if (DAT_0000_11fa != 0) {
      F_F65CF();
    }
    DAT_0000_11fc = 0;
  }
  if (DAT_0000_1222 != 0) {
    if ((DAT_0000_121c == '\0') && (DAT_0000_120a != 0)) {
      F_F66EB();
      F_F6767();
    }
    DAT_0000_1222 = 0;
  }
  if (DAT_0000_1240 != 0) {
    if ((DAT_0000_121c == '\x01') && (DAT_0000_120a != 0)) {
      F_F6801();
    }
    DAT_0000_1240 = 0;
  }
  if (DAT_0000_12c2 != 0) {
    if ((DAT_0000_121c == '\x02') && (DAT_0000_120a != 0)) {
      F_F68B3();
    }
    DAT_0000_12c2 = 0;
  }
  if (DAT_0000_12ce != 0) {
    if ((DAT_0000_121c == '\x02') && (DAT_0000_120a != 0)) {
      F_F698D();
    }
    DAT_0000_12ce = 0;
  }
  if (DAT_0000_1600 != 0) {
    if (((DAT_0000_121c == '\x02') && (DAT_0000_15fa == '\0')) && (DAT_0000_120a != 0)) {
      F_F6B4E();
    }
    DAT_0000_1600 = 0;
  }
  if (DAT_0000_16cc != 0) {
    if (((DAT_0000_121c == '\x02') && (DAT_0000_15fa == '\x01')) && (DAT_0000_120a != 0)) {
      F_F6BEE();
    }
    DAT_0000_16cc = 0;
  }
  return;
}


/* ==== F_F6087 f5db:02d7 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6087(void)

{
  F_F5618_set_text_attribute(0);
  F_F54F8_put_string((char *)0x4012d4,(byte)DAT_0000_054a,(byte)_DAT_0000_054c);
  F_F54F8_put_string((char *)0x4012fd,(byte)DAT_0000_054a,DAT_0000_054c + 1);
  F_F54F8_put_string((char *)0x401326,(byte)DAT_0000_054a,DAT_0000_054c + 2);
  F_F54F8_put_string((char *)0x40134f,(byte)DAT_0000_054a,DAT_0000_054c + 3);
  return;
}


/* ==== F_F60EB f5db:033b */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F60EB(int param_1)

{
  if (DAT_0000_0546 != param_1) {
    DAT_0000_0546 = param_1;
    F_F5618_set_text_attribute(param_1);
    F_F54F8_put_string((char *)0x401378,(byte)DAT_0000_054a,(byte)_DAT_0000_054c);
    F_F54F8_put_string((char *)0x4013a1,(byte)DAT_0000_054a,DAT_0000_054c + 1);
    F_F54F8_put_string((char *)0x4013ca,(byte)DAT_0000_054a,DAT_0000_054c + 2);
    F_F54F8_put_string((char *)0x4013f3,(byte)DAT_0000_054a,DAT_0000_054c + 3);
    F_F62A2();
  }
  return;
}


/* ==== F_F615F f5db:03af */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F615F(void)

{
  DAT_0000_0548 = 0;
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x40141c,(byte)DAT_0000_054a,(byte)_DAT_0000_054c);
  F_F54F8_put_string((char *)0x401445,(byte)DAT_0000_054a,DAT_0000_054c + 1);
  F_F54F8_put_string((char *)0x40146e,(byte)DAT_0000_054a,DAT_0000_054c + 2);
  F_F54F8_put_string((char *)0x401497,(byte)DAT_0000_054a,DAT_0000_054c + 3);
  F_F639E(0);
  F_F6474(0);
  F_F668E(0);
  F_F67D3(0);
  F_F686D(0);
  F_F696D(0);
  F_F6A94(0);
  F_F6BCE(0);
  F_F6CDA(0);
  DAT_0000_054e = 1;
  DAT_0000_0792 = 1;
  DAT_0000_11f8 = 1;
  DAT_0000_121e = 1;
  _DAT_0000_123c = 1;
  DAT_0000_12be = 1;
  DAT_0000_12ca = 1;
  DAT_0000_15fc = 1;
  DAT_0000_16c8 = 1;
  F_F62A2();
  return;
}


/* ==== F_F6245 f5db:0495 */

void __cdecl16far F_F6245(void)

{
  DAT_0000_0548 = 1;
  F_F639E(1);
  F_F6474(1);
  F_F668E(1);
  F_F67D3(1);
  F_F686D(1);
  F_F696D(1);
  F_F6A94(1);
  F_F6BCE(1);
  F_F6CDA(1);
  return;
}


/* ==== F_F62A2 f5db:04f2 */

void __cdecl16far F_F62A2(void)

{
  if (DAT_0000_0550 != 0) {
    F_F62E9();
  }
  if (DAT_0000_0794 != 0) {
    F_F63BE();
  }
  if (DAT_0000_10fc != 0) {
    F_F6494();
    F_F6532();
  }
  if (DAT_0000_11fa != 0) {
    F_F65CF();
  }
  if (DAT_0000_120a != 0) {
    F_F66BC();
  }
  return;
}


/* ==== F_F62E9 f5db:0539 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F62E9(void)

{
  if (DAT_0000_054e != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_0554 * 4 + 0x15a),
                             (char *)*(undefined2 *)((uint)DAT_0000_0554 * 4 + 0x158)),
            (byte)_DAT_0000_0556,(byte)((uint3)_DAT_0000_0556 >> 8));
  }
  return;
}


/* ==== F_F6327 f5db:0577 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6327(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x4014c0,(byte)_DAT_0000_0556,(byte)((uint3)_DAT_0000_0556 >> 8));
  return;
}


/* ==== F_F6351 f5db:05a1 */

void __cdecl16far F_F6351(int param_1)

{
  if (DAT_0000_0550 != param_1) {
    DAT_0000_0550 = param_1;
    if (param_1 == 0) {
      F_F6327();
    }
    else {
      F_F62E9();
    }
  }
  return;
}


/* ==== F_F637A f5db:05ca */

void __cdecl16far F_F637A(undefined1 param_1)

{
  if (DAT_0000_0548 == 0) {
    DAT_0000_0554 = param_1;
    DAT_0000_0552 = 1;
  }
  else {
    DAT_0000_0555 = param_1;
  }
  return;
}


/* ==== F_F639E f5db:05ee */

void __cdecl16far F_F639E(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_0555 = DAT_0000_0554;
  }
  DAT_0000_0554 = DAT_0000_0555;
  return;
}


/* ==== F_F63BE f5db:060e */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F63BE(void)

{
  if (DAT_0000_0792 != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_0798 * 6 + 0x39e),
                             (char *)*(undefined2 *)((uint)DAT_0000_0798 * 6 + 0x39c)),
            (byte)_DAT_0000_079a,(byte)((uint3)_DAT_0000_079a >> 8));
  }
  return;
}


/* ==== F_F63FD f5db:064d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F63FD(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x4014c6,(byte)_DAT_0000_079a,(byte)((uint3)_DAT_0000_079a >> 8));
  return;
}


/* ==== F_F6427 f5db:0677 */

void __cdecl16far F_F6427(int param_1)

{
  if (DAT_0000_0794 != param_1) {
    DAT_0000_0794 = param_1;
    if (param_1 == 0) {
      F_F63FD();
    }
    else {
      F_F63BE();
    }
  }
  return;
}


/* ==== F_F6450 f5db:06a0 */

void __cdecl16far F_F6450(undefined1 param_1)

{
  if (DAT_0000_0548 == 0) {
    DAT_0000_0798 = param_1;
    DAT_0000_0796 = 1;
  }
  else {
    DAT_0000_0799 = param_1;
  }
  return;
}


/* ==== F_F6474 f5db:06c4 */

void __cdecl16far F_F6474(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_0799 = DAT_0000_0798;
  }
  DAT_0000_0798 = DAT_0000_0799;
  return;
}


/* ==== F_F6494 f5db:06e4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6494(void)

{
  if (DAT_0000_0792 != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F558B_put_chars(5,CONCAT22(0x40,(uint)*(byte *)((uint)DAT_0000_0798 * 6 + 0x3a0) * 5 + 0xd04),
            (byte)_DAT_0000_1101,(byte)((uint3)_DAT_0000_1101 >> 8));
  }
  return;
}


/* ==== F_F64DF f5db:072f */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F64DF(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x4014cf,(byte)_DAT_0000_1101,(byte)((uint3)_DAT_0000_1101 >> 8));
  return;
}


/* ==== F_F6509 f5db:0759 */

void __cdecl16far F_F6509(int param_1)

{
  if (DAT_0000_10fc != param_1) {
    DAT_0000_10fc = param_1;
    if (param_1 == 0) {
      F_F64DF();
    }
    else {
      F_F6494();
    }
  }
  return;
}


/* ==== F_F6532 f5db:0782 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6532(void)

{
  if (DAT_0000_0792 != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F558B_put_chars(8,CONCAT22(0x40,(uint)*(byte *)((uint)DAT_0000_0798 * 6 + 0x3a1) * 8 + 0xd58),
            (byte)_DAT_0000_1155,(byte)((uint3)_DAT_0000_1155 >> 8));
  }
  return;
}


/* ==== F_F657C f5db:07cc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F657C(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x4014d5,(byte)_DAT_0000_1155,(byte)((uint3)_DAT_0000_1155 >> 8));
  return;
}


/* ==== F_F65A6 f5db:07f6 */

void __cdecl16far F_F65A6(int param_1)

{
  if (DAT_0000_1150 != param_1) {
    DAT_0000_1150 = param_1;
    if (param_1 == 0) {
      F_F657C();
    }
    else {
      F_F6532();
    }
  }
  return;
}


/* ==== F_F65CF f5db:081f */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F65CF(void)

{
  if (DAT_0000_11f8 != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)0x400dfe,(byte)_DAT_0000_1208,(byte)((uint3)_DAT_0000_1208 >> 8));
  }
  return;
}


/* ==== F_F6600 f5db:0850 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6600(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x4014de,(byte)_DAT_0000_1208,(byte)((uint3)_DAT_0000_1208 >> 8));
  return;
}


/* ==== F_F662A f5db:087a */

void __cdecl16far F_F662A(int param_1)

{
  if (DAT_0000_11fa != param_1) {
    DAT_0000_11fa = param_1;
    if (param_1 == 0) {
      F_F6600();
    }
    else {
      F_F65CF();
    }
  }
  return;
}


/* ==== F_F6653 f5db:08a3 */

void __cdecl16far F_F6653(char *param_1,undefined2 param_2)

{
  if (DAT_0000_0548 == 0) {
    F_FAFCF_strcpy((char *)0x400dfe,(char *)CONCAT22(param_2,param_1));
    DAT_0000_11fc = 1;
  }
  else {
    F_FAFCF_strcpy((char *)0x400e03,(char *)CONCAT22(param_2,param_1));
  }
  return;
}


/* ==== F_F668E f5db:08de */

void __cdecl16far F_F668E(int param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (param_1 == 0) {
    pcVar2 = (char *)0x400e03;
    pcVar1 = (char *)0xdfe;
  }
  else {
    pcVar2 = (char *)0x400dfe;
    pcVar1 = (char *)0xe03;
  }
  F_FAFCF_strcpy((char *)CONCAT22(0x40,pcVar1),pcVar2);
  return;
}


/* ==== F_F66BC f5db:090c */

void __cdecl16far F_F66BC(void)

{
  if (DAT_0000_121c == '\0') {
    F_F6767();
  }
  else if (DAT_0000_121c == '\x01') {
    F_F6801();
  }
  else if (DAT_0000_121c == '\x02') {
    F_F689B();
  }
  return;
}


/* ==== F_F66EB f5db:093b */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F66EB(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x400e0e,(byte)_DAT_0000_121a,(byte)((uint3)_DAT_0000_121a >> 8));
  return;
}


/* ==== F_F6715 f5db:0965 */

void __cdecl16far F_F6715(int param_1)

{
  if (DAT_0000_120a != param_1) {
    DAT_0000_120a = param_1;
    if (param_1 == 0) {
      F_F66EB();
    }
    else {
      F_F66BC();
    }
  }
  return;
}


/* ==== F_F673E f5db:098e */

void __cdecl16far F_F673E(char param_1)

{
  if (DAT_0000_121c != param_1) {
    DAT_0000_121c = param_1;
    F_F66EB();
    if (DAT_0000_120a != 0) {
      F_F66BC();
    }
  }
  return;
}


/* ==== F_F6767 f5db:09b7 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6767(void)

{
  if (DAT_0000_121e != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)0x400e24,(byte)_DAT_0000_123a,(byte)((uint3)_DAT_0000_123a >> 8));
  }
  return;
}


/* ==== F_F6798 f5db:09e8 */

void __cdecl16far F_F6798(char *param_1,undefined2 param_2)

{
  if (DAT_0000_0548 == 0) {
    F_FAFCF_strcpy((char *)0x400e24,(char *)CONCAT22(param_2,param_1));
    DAT_0000_1222 = 1;
  }
  else {
    F_FAFCF_strcpy((char *)0x400e2f,(char *)CONCAT22(param_2,param_1));
  }
  return;
}


/* ==== F_F67D3 f5db:0a23 */

void __cdecl16far F_F67D3(int param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (param_1 == 0) {
    pcVar2 = (char *)0x400e2f;
    pcVar1 = (char *)0xe24;
  }
  else {
    pcVar2 = (char *)0x400e24;
    pcVar1 = (char *)0xe2f;
  }
  F_FAFCF_strcpy((char *)CONCAT22(0x40,pcVar1),pcVar2);
  return;
}


/* ==== F_F6801 f5db:0a51 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6801(void)

{
  if (_DAT_0000_123c != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)0x400e42,(byte)_DAT_0000_1256,(byte)((uint3)_DAT_0000_1256 >> 8));
  }
  return;
}


/* ==== F_F6832 f5db:0a82 */

void __cdecl16far F_F6832(char *param_1,undefined2 param_2)

{
  if (DAT_0000_0548 == 0) {
    F_FAFCF_strcpy((char *)0x400e42,(char *)CONCAT22(param_2,param_1));
    DAT_0000_1240 = 1;
  }
  else {
    F_FAFCF_strcpy((char *)0x400e4c,(char *)CONCAT22(param_2,param_1));
  }
  return;
}


/* ==== F_F686D f5db:0abd */

void __cdecl16far F_F686D(int param_1)

{
  char *pcVar1;
  char *pcVar2;
  
  if (param_1 == 0) {
    pcVar2 = (char *)0x400e4c;
    pcVar1 = (char *)0xe42;
  }
  else {
    pcVar2 = (char *)0x400e42;
    pcVar1 = (char *)0xe4c;
  }
  F_FAFCF_strcpy((char *)CONCAT22(0x40,pcVar1),pcVar2);
  return;
}


/* ==== F_F689B f5db:0aeb */

void __cdecl16far F_F689B(void)

{
  F_F68B3();
  F_F698D();
  F_F6AB4();
  return;
}


/* ==== F_F68B3 f5db:0b03 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F68B3(void)

{
  uint uVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined1 uVar3;
  char local_1a;
  char local_19;
  char local_16 [20];
  
  if (DAT_0000_12be != 0) {
    uVar1 = DAT_0000_12c4 + 5;
    uVar3 = (undefined1)((uint)unaff_SS >> 8);
    F_FAFCF_strcpy((char *)CONCAT13(uVar3,CONCAT12((char)unaff_SS,&local_1a)),(char *)0x4014e3);
    F_FAF94_itoa(uVar1 / 10,(char *)CONCAT22(unaff_SS,local_16));
    iVar2 = F_FB26F_strlen((char *)CONCAT22(unaff_SS,local_16));
    if (iVar2 == 2) {
      F_FAFCF_strcpy((char *)CONCAT13(uVar3,CONCAT12((char)unaff_SS,&local_1a)),
              (char *)CONCAT22(unaff_SS,local_16));
    }
    else {
      local_19 = local_16[0];
    }
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_12c8,
            (byte)((uint3)_DAT_0000_12c8 >> 8));
  }
  return;
}


/* ==== F_F6949 f5db:0b99 */

void __cdecl16far F_F6949(undefined2 param_1)

{
  if (DAT_0000_0548 == 0) {
    DAT_0000_12c4 = param_1;
    DAT_0000_12c2 = 1;
  }
  else {
    DAT_0000_12c6 = param_1;
  }
  return;
}


/* ==== F_F696D f5db:0bbd */

void __cdecl16far F_F696D(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_12c6 = DAT_0000_12c4;
  }
  DAT_0000_12c4 = DAT_0000_12c6;
  return;
}


/* ==== F_F698D f5db:0bdd */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F698D(void)

{
  uint uVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined1 uVar3;
  uint local_1c;
  char local_1a;
  char local_19;
  char local_16 [20];
  
  if (DAT_0000_12ca != 0) {
    for (local_1c = 0; (int)local_1c < 100; local_1c = local_1c + 1) {
      if (DAT_0000_12d6 == 1) {
        if (DAT_0000_12d0 <= *(uint *)(local_1c * 4 + 0x1068)) {
          uVar1 = *(uint *)(local_1c * 4 + 0x106a);
joined_r0x000f69f2:
          if (uVar1 <= DAT_0000_12d0) break;
        }
      }
      else if (DAT_0000_12d0 <= *(uint *)(local_1c * 4 + 0xed8)) {
        uVar1 = *(uint *)(local_1c * 4 + 0xeda);
        goto joined_r0x000f69f2;
      }
    }
    uVar3 = (undefined1)((uint)unaff_SS >> 8);
    F_FAFCF_strcpy((char *)CONCAT13(uVar3,CONCAT12((char)unaff_SS,&local_1a)),(char *)0x4014e6);
    F_FAF94_itoa(local_1c,(char *)CONCAT22(unaff_SS,local_16));
    iVar2 = F_FB26F_strlen((char *)CONCAT22(unaff_SS,local_16));
    if (iVar2 == 2) {
      F_FAFCF_strcpy((char *)CONCAT13(uVar3,CONCAT12((char)unaff_SS,&local_1a)),
              (char *)CONCAT22(unaff_SS,local_16));
    }
    else {
      local_19 = local_16[0];
    }
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_12d4,
            (byte)((ulong)_DAT_0000_12d4 >> 8));
  }
  return;
}


/* ==== F_F6A70 f5db:0cc0 */

void __cdecl16far F_F6A70(undefined2 param_1)

{
  if (DAT_0000_0548 == 0) {
    DAT_0000_12d0 = param_1;
    DAT_0000_12ce = 1;
  }
  else {
    DAT_0000_12d2 = param_1;
  }
  return;
}


/* ==== F_F6A94 f5db:0ce4 */

void __cdecl16far F_F6A94(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_12d2 = DAT_0000_12d0;
  }
  DAT_0000_12d0 = DAT_0000_12d2;
  return;
}


/* ==== F_F6AB4 f5db:0d04 */

void __cdecl16far F_F6AB4(void)

{
  if ((DAT_0000_15fc == 1) && (DAT_0000_16c8 == 1)) {
    if (DAT_0000_15fa == '\0') {
LAB_f000_6ada:
      F_F6B4E();
      return;
    }
    if (DAT_0000_15fa != '\x01') {
      return;
    }
  }
  else {
    if (DAT_0000_15fc != 0) goto LAB_f000_6ada;
    if (DAT_0000_16c8 == 0) {
      return;
    }
  }
  F_F6BEE();
  return;
}


/* ==== F_F6AF5 f5db:0d45 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6AF5(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x4014e9,(byte)_DAT_0000_15f8,(byte)((uint3)_DAT_0000_15f8 >> 8));
  return;
}


/* ==== F_F6B1F f5db:0d6f */

void __cdecl16far F_F6B1F(undefined1 param_1)

{
  DAT_0000_15fa = param_1;
  if (((DAT_0000_121c == '\x02') && (DAT_0000_0548 == 0)) && (DAT_0000_120a == 1)) {
    F_F6AF5();
    F_F6AB4();
  }
  return;
}


/* ==== F_F6B4E f5db:0d9e */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6B4E(void)

{
  if (DAT_0000_15fc != 0) {
    if (0x17 < DAT_0000_1602) {
      DAT_0000_1602 = 0x17;
    }
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_1602 * 4 + 0x120a),
                             (char *)*(undefined2 *)((uint)DAT_0000_1602 * 4 + 0x1208)),
            (byte)_DAT_0000_1604,(byte)((uint3)_DAT_0000_1604 >> 8));
  }
  return;
}


/* ==== F_F6B98 f5db:0de8 */

void __cdecl16far F_F6B98(undefined1 param_1)

{
  if (DAT_0000_0548 == 0) {
    DAT_0000_1602 = param_1;
    DAT_0000_1600 = 1;
  }
  else {
    DAT_0000_1603 = param_1;
  }
  return;
}


/* ==== F_F6BBC f5db:0e0c */

void __cdecl16far F_F6BBC(undefined1 param_1)

{
  DAT_0000_1606 = param_1;
  return;
}


/* ==== F_F6BCE f5db:0e1e */

void __cdecl16far F_F6BCE(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_1603 = DAT_0000_1602;
  }
  DAT_0000_1602 = DAT_0000_1603;
  return;
}


/* ==== F_F6BEE f5db:0e3e */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6BEE(void)

{
  int iVar1;
  char *pcVar2;
  undefined2 unaff_SS;
  char *pcVar3;
  undefined1 uVar4;
  char local_1a;
  char local_19;
  char local_18 [2];
  char local_16 [20];
  
  if (DAT_0000_16c8 != 0) {
    if (999 < DAT_0000_16ce) {
      DAT_0000_16ce = 999;
    }
    uVar4 = (undefined1)((uint)unaff_SS >> 8);
    F_FAFCF_strcpy((char *)CONCAT13(uVar4,CONCAT12((char)unaff_SS,&local_1a)),(char *)0x4014ef);
    if (DAT_0000_16ce != 0) {
      F_FAF94_itoa(DAT_0000_16ce,(char *)CONCAT13(uVar4,CONCAT12((char)unaff_SS,local_16)));
      iVar1 = F_FB26F_strlen((char *)CONCAT22(unaff_SS,local_16));
      if (iVar1 == 1) {
        pcVar3 = (char *)CONCAT22(unaff_SS,local_16);
        pcVar2 = local_18;
      }
      else {
        pcVar3 = (char *)CONCAT22(unaff_SS,local_16);
        if (iVar1 == 2) {
          pcVar2 = &local_19;
        }
        else {
          pcVar2 = &local_1a;
        }
      }
      F_FAFCF_strcpy((char *)CONCAT22(unaff_SS,pcVar2),pcVar3);
    }
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54F8_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_16d2,
            (byte)((uint3)_DAT_0000_16d2 >> 8));
    F_F5618_set_text_attribute(DAT_0000_0546);
    F_F54A4_put_char_attr(0x1a,DAT_0000_16d2 + 3,(byte)((uint3)_DAT_0000_16d2 >> 8));
  }
  return;
}


/* ==== F_F6CB6 f5db:0f06 */

void __cdecl16far F_F6CB6(undefined2 param_1)

{
  if (DAT_0000_0548 == 0) {
    DAT_0000_16ce = param_1;
    DAT_0000_16cc = 1;
  }
  else {
    DAT_0000_16d0 = param_1;
  }
  return;
}


/* ==== F_F6CDA f5db:0f2a */

void __cdecl16far F_F6CDA(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_16d0 = DAT_0000_16ce;
  }
  DAT_0000_16ce = DAT_0000_16d0;
  return;
}


/* ==== F_F6CFA f5db:0f4a */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6CFA(undefined1 *param_1)

{
  undefined1 *puVar1;
  undefined2 uVar2;
  
  DAT_0000_0554 = *param_1;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  puVar1 = (undefined1 *)param_1;
  DAT_0000_0798 = puVar1[1];
  F_FAFCF_strcpy((char *)0x400dfe,(char *)CONCAT22(uVar2,puVar1 + 2));
  F_FAFCF_strcpy((char *)0x400e24,(char *)CONCAT22(uVar2,puVar1 + 7));
  F_FAFCF_strcpy((char *)0x400e42,(char *)CONCAT22(uVar2,puVar1 + 0x12));
  DAT_0000_12c4 = CONCAT11(puVar1[0x1c],puVar1[0x1d]);
  DAT_0000_12d0 = CONCAT11(puVar1[0x1e],puVar1[0x1f]);
  DAT_0000_1602 = puVar1[0x20];
  DAT_0000_16ce = CONCAT11(puVar1[0x21],puVar1[0x22]);
  F_F5618_set_text_attribute(DAT_0000_0546);
  F_F54F8_put_string((char *)0x4014f3,(byte)DAT_0000_054a,(byte)_DAT_0000_054c);
  F_F54F8_put_string((char *)0x40151c,(byte)DAT_0000_054a,DAT_0000_054c + 1);
  F_F54F8_put_string((char *)0x401545,(byte)DAT_0000_054a,DAT_0000_054c + 2);
  F_F54F8_put_string((char *)0x40156e,(byte)DAT_0000_054a,DAT_0000_054c + 3);
  F_F62A2();
  return;
}


/* ==== F_F6E0C f5db:105c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6E0C(uint param_1)

{
  DAT_0000_054e = param_1 & 0x8000;
  DAT_0000_0792 = param_1 & 0x4000;
  DAT_0000_11f8 = param_1 & 0x2000;
  DAT_0000_121e = param_1 & 0x1000;
  _DAT_0000_123c = param_1 & 0x800;
  DAT_0000_12be = param_1 & 0x400;
  DAT_0000_12ca = param_1 & 0x200;
  DAT_0000_15fc = param_1 & 0x100;
  DAT_0000_16c8 = param_1 & 0x80;
  if ((param_1 & 0x80) == 1) {
    DAT_0000_15fc = 0;
  }
  return;
}


/* ==== F_F6E76_meter_show f6e7:0006 */

void __cdecl16far F_F6E76_meter_show(void)

{
  F_F7012_meter_save_text();
  DAT_0000_199a = 1;
  F_F5618_set_text_attribute(1);
  F_F54F8_put_string((char *)CONCAT22(DAT_0000_19a4,DAT_0000_19a2),10,0x16);
  F_F54F8_put_string((char *)CONCAT22(DAT_0000_19a8,DAT_0000_19a6),10,0x17);
  return;
}


/* ==== F_F6EC0_meter_hide f6e7:0050 */

void __cdecl16far F_F6EC0_meter_hide(void)

{
  F_F7069_meter_restore_text();
  DAT_0000_199a = 0;
  return;
}


/* ==== F_F6ED6 f6e7:0066 */

undefined2 __cdecl16far F_F6ED6(void)

{
  return DAT_0000_199a;
}


/* ==== F_F6EE5 f6e7:0075 */

void __cdecl16far F_F6EE5(int param_1)

{
  DAT_0000_1998 = param_1;
  if (param_1 == 1) {
    if ((DAT_0000_199a == 0) && (DAT_0000_199c == 1)) {
      F_F6E76_meter_show();
    }
  }
  else if (DAT_0000_199a == 1) {
    F_F6EC0_meter_hide();
  }
  return;
}


/* ==== F_F6F1C f6e7:00ac */

undefined2 __cdecl16far F_F6F1C(void)

{
  return DAT_0000_1998;
}


/* ==== F_F6F2B f6e7:00bb */

void __cdecl16far F_F6F2B(undefined2 param_1)

{
  DAT_0000_199c = param_1;
  return;
}


/* ==== F_F6F3D f6e7:00cd */

undefined2 __cdecl16far F_F6F3D(void)

{
  return DAT_0000_199c;
}


/* ==== F_F6F4C_msg_61_meter_bars f6e7:00dc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6F4C_msg_61_meter_bars(char param_1,char param_2)

{
  byte local_3;
  
  if ((((-9 < param_1) && (param_1 < '\t')) && (-9 < param_2)) && (param_2 < '\t')) {
    F_F5618_set_text_attribute(1);
    DAT_0000_199e = param_1;
    DAT_0000_199f = param_2;
    if ((byte)DAT_0000_19a0 == 0x15) {
      local_3 = 0x2b;
    }
    else {
      local_3 = 0x2d;
    }
    F_F54A4_put_char_attr(local_3,(byte)DAT_0000_19a0,0x16);
    if (DAT_0000_19a0._1_1_ == 0x15) {
      local_3 = 0x2b;
    }
    else {
      local_3 = 0x2d;
    }
    F_F54A4_put_char_attr(local_3,DAT_0000_19a0._1_1_,0x17);
    _DAT_0000_19a0 = CONCAT21(ram0x000019a1,DAT_0000_199e + 0x15U);
    F_F54A4_put_char_attr(0x1b,DAT_0000_199e + 0x15U,0x16);
    DAT_0000_19a0 = CONCAT11(DAT_0000_199f + 0x15U,(byte)DAT_0000_19a0);
    F_F54A4_put_char_attr(0x1b,DAT_0000_199f + 0x15U,0x17);
  }
  return;
}


/* ==== F_F7012_meter_save_text f6e7:01a2 */

void __cdecl16far F_F7012_meter_save_text(void)

{
  undefined1 *local_4;
  
  F_F572C_select_bank(0x9d);
  for (local_4 = (undefined1 *)0x0; (int)local_4 < 0x680; local_4 = local_4 + 1) {
    local_4[0x2a20] = *local_4;
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F7069_meter_restore_text f6e7:01f9 */

void __cdecl16far F_F7069_meter_restore_text(void)

{
  undefined1 *local_4;
  
  F_F572C_select_bank(0x9d);
  for (local_4 = (undefined1 *)0x0; (int)local_4 < 0x680; local_4 = local_4 + 1) {
    *local_4 = local_4[0x2a20];
  }
  F_F572C_select_bank(0x80);
  return;
}


/* ==== F_F70C0 f70c:0000 */

void __cdecl16far F_F70C0(undefined2 param_1)

{
  DAT_0000_34a0 = param_1;
  return;
}


/* ==== F_F70D2 f70c:0012 */

undefined2 __cdecl16far F_F70D2(void)

{
  return DAT_0000_34a0;
}


/* ==== F_F70E1 f70c:0021 */
/* BRANCH LOST at F70C:0041 (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f7102) overlaps instruction at (ram,0x000f7101)
    */

undefined2 __cdecl16far F_F70E1(undefined2 param_1)

{
  DAT_0000_51c6 = 1;
  DAT_0000_51c8 = param_1;
  return 1;
}


/* ==== F_F7107 f70c:0047 */

int __cdecl16far F_F7107(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x66)) {
    case 0xf7132:
      iVar1 = F_F98C4((int)(uint)*(byte *)(iVar1 + 1) >> 2);
    }
  }
  return iVar1;
}


/* ==== F_F714A f70c:008a */

void __cdecl16far F_F714A(undefined4 param_1)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  undefined2 uVar6;
  bool bVar7;
  
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  iVar4 = (int)param_1;
  bVar7 = true;
  pcVar5 = (char *)s_ESITF_EXT_0000_04af + 3;
  iVar3 = 10;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
    bVar7 = *(char *)(iVar4 + 1) == *pcVar1;
  } while (!bVar7);
  if (!bVar7) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(pcVar5 + (0x12 - iVar3))) {
  case 0xf7192:
    iVar3 = F_F011E_is_5900_family();
    if (iVar3 != 0) {
      return;
    }
    uVar2 = (uint)*(byte *)(iVar4 + 1);
    goto LAB_f000_71a4;
  case 0xf71b0:
    iVar3 = F_F011E_is_5900_family();
    if (iVar3 != 0) {
      return;
    }
    uVar2 = *(byte *)(iVar4 + 1) & 0xf;
LAB_f000_71a4:
    F_F9E6D((int)uVar2 >> 2);
    break;
  case 0xf71c5:
    iVar3 = F_F011E_is_5900_family();
    if (iVar3 == 0) {
      F_F9E89((int)(*(byte *)(iVar4 + 1) & 0xf) >> 2);
    }
    break;
  case 0xf71e4:
    iVar3 = F_F011E_is_5900_family();
    if (iVar3 == 0) {
      F_F9EA5((int)(*(byte *)(iVar4 + 1) & 0xf) >> 2);
    }
  }
  return;
}


/* ==== F_F7207_msg_42_evac_request f70c:0147 */

void __cdecl16far F_F7207_msg_42_evac_request(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    DAT_0000_526e = 1;
    DAT_0000_5270 = (int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2;
    F_F4BFC_mark_something_new();
  }
  else if (cVar1 == -0x80) {
    F_F8F3D(1);
    F_F70C0(0);
  }
  return;
}


/* ==== F_F725A f70c:019a */

void __cdecl16far F_F725A(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  cVar1 = *(char *)(iVar2 + 1);
  if ((cVar1 == '\"') || (cVar1 == '$')) {
    F_F98A8((int)(*(byte *)(iVar2 + 1) & 0xf) >> 2);
  }
  else if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    DAT_0000_5272 = 1;
    DAT_0000_5274 = (int)(*(byte *)(iVar2 + 1) & 0xf) >> 2;
    F_F4BFC_mark_something_new();
  }
  else {
    if (cVar1 == '\x12') {
      iVar2 = F_F011E_is_5900_family();
      if (iVar2 != 1) {
        return;
      }
      uVar3 = 0x15da;
    }
    else {
      if (cVar1 != '\x14') {
        return;
      }
      iVar2 = F_F011E_is_5900_family();
      if (iVar2 != 1) {
        return;
      }
      uVar3 = 0x15d4;
    }
    F_F08A9_link_send(CONCAT22(0x40,uVar3),6);
  }
  return;
}


/* ==== F_F72EC_msg_44_vacuum_mode f70c:022c */

void __cdecl16far F_F72EC_msg_44_vacuum_mode(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  cVar1 = *(char *)(iVar2 + 1);
  if ((cVar1 != '\0') && (cVar1 != '\x01')) {
    if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
      F_F97F4((int)(uint)*(byte *)(iVar2 + 1) >> 2);
    }
    else if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
      DAT_0000_5276 = 1;
      DAT_0000_5278 = (int)(*(byte *)(iVar2 + 1) & 0xf) >> 2;
      F_F4BFC_mark_something_new();
    }
  }
  return;
}


/* ==== F_F734D f70c:028d */

void __cdecl16far F_F734D(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    DAT_0000_527a = 1;
    DAT_0000_527c = (int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2;
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F7385 f70c:02c5 */

void __cdecl16far F_F7385(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    DAT_0000_527e = 1;
    DAT_0000_5280 = (int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2;
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F73BD f70c:02fd */

int __cdecl16far F_F73BD(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x31c)) {
    case 0xf73e8:
      iVar1 = F_F9A41((int)(uint)*(byte *)(iVar1 + 1) >> 2);
    }
  }
  return iVar1;
}


/* ==== F_F7400 f70c:0340 */

void __cdecl16far F_F7400(undefined4 param_1)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined2 uVar4;
  
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  cVar1 = *(char *)(iVar3 + 1);
  if ((cVar1 != '\0') && (cVar1 != '\x01')) {
    if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
      uVar2 = (uint)*(byte *)(iVar3 + 1);
    }
    else {
      if ((cVar1 != '\x12') && (cVar1 != '\x14')) {
        return;
      }
      uVar2 = *(byte *)(iVar3 + 1) & 0xf;
    }
    F_F9B52((int)uVar2 >> 2);
  }
  return;
}


/* ==== F_F7450 f70c:0390 */

int __cdecl16far F_F7450(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x3af)) {
    case 0xf747b:
      iVar1 = F_F9B6E((int)(uint)*(byte *)(iVar1 + 1) >> 2);
    }
  }
  return iVar1;
}


/* ==== F_F7493 f70c:03d3 */

int __cdecl16far F_F7493(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x3f2)) {
    case 0xf74be:
      iVar1 = F_F9B8A((int)(uint)*(byte *)(iVar1 + 1) >> 2);
    }
  }
  return iVar1;
}


/* ==== F_F74D6 f70c:0416 */

void __cdecl16far F_F74D6(undefined4 param_1)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  if ((*(byte *)((int)param_1 + 1) & 0xf0) == 0x80) {
    DAT_0000_5116 = 1;
    DAT_0000_5118 = *(byte *)((int)param_1 + 1) & 0xf;
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F7512 f70c:0452 */

int __cdecl16far F_F7512(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x471)) {
    case 0xf753d:
      DAT_0000_513e = 1;
      DAT_0000_5140 = (int)(uint)*(byte *)(iVar1 + 1) >> 2;
      iVar1 = F_F4BFC_mark_something_new();
    }
  }
  return iVar1;
}


/* ==== F_F755A f70c:049a */

int __cdecl16far F_F755A(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x4b9)) {
    case 0xf7585:
      iVar1 = F_F9CF5();
    }
  }
  return iVar1;
}


/* ==== F_F759D f70c:04dd */

void __cdecl16far F_F759D(undefined4 param_1)

{
  F_F9BFA_set_image_source(*(byte *)((int)param_1 + 1) & 0x1f);
  return;
}


/* ==== F_F75BB f70c:04fb */

int __cdecl16far F_F75BB(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x51a)) {
    case 0xf75e6:
      DAT_0000_514e = 1;
      DAT_0000_5150 = (int)(uint)*(byte *)(iVar1 + 1) >> 2;
      F_F4BFC_mark_something_new();
      iVar1 = F_F5DB8_photo_text(0x15,(int)(uint)*(byte *)(iVar1 + 1) >> 2,(undefined1 *)0x0,0);
    }
  }
  return iVar1;
}


/* ==== F_F7621 f70c:0561 */

int __cdecl16far F_F7621(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  iVar1 = iVar2;
  if (*(byte *)(iVar2 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar2 + 1) * 2 + 0x580)) {
    case 0xf764c:
      iVar1 = F_F011E_is_5900_family();
      if (iVar1 == 0) {
        iVar1 = F_F9E51((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F766D f70c:05ad */

int __cdecl16far F_F766D(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  iVar1 = iVar2;
  if (*(byte *)(iVar2 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar2 + 1) * 2 + 0x5cc)) {
    case 0xf7698:
      iVar1 = F_F011E_is_5900_family();
      if (iVar1 == 0) {
        iVar1 = F_F9E19((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F76B9 f70c:05f9 */

int __cdecl16far F_F76B9(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  iVar1 = iVar2;
  if (*(byte *)(iVar2 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar2 + 1) * 2 + 0x618)) {
    case 0xf76e4:
      iVar1 = F_F011E_is_5900_family();
      if (iVar1 == 0) {
        iVar1 = F_F9E35((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F7705 f70c:0645 */

void __cdecl16far F_F7705(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    DAT_0000_521e = 1;
    DAT_0000_5220 = (int)(uint)*(byte *)((int)param_1 + 1) >> 2;
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F773C f70c:067c */

int __cdecl16far F_F773C(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x69b)) {
    case 0xf7767:
      DAT_0000_5156 = 1;
      DAT_0000_5158 = (int)(uint)*(byte *)(iVar1 + 1) >> 2;
      iVar1 = F_F4BFC_mark_something_new();
    }
  }
  return iVar1;
}


/* ==== F_F7784 f70c:06c4 */

int __cdecl16far F_F7784(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  iVar1 = iVar2;
  if (*(byte *)(iVar2 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar2 + 1) * 2 + 0x6e3)) {
    case 0xf77af:
      iVar1 = F_F011E_is_5900_family();
      if (iVar1 == 0) {
        iVar1 = F_F9EC1((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F77D0 f70c:0710 */

int __cdecl16far F_F77D0(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  iVar1 = iVar2;
  if (*(byte *)(iVar2 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar2 + 1) * 2 + 0x72f)) {
    case 0xf77fb:
      iVar1 = F_F011E_is_5900_family();
      if (iVar1 == 0) {
        iVar1 = F_F9EDD((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F781C f70c:075c */

int __cdecl16far F_F781C(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  undefined2 uVar4;
  undefined1 uVar5;
  
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  uVar3 = *(byte *)(iVar2 + 1) - 8;
  if (uVar3 < 0xb) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(uVar3 * 2 + 0x781)) {
    case 0xf7857:
      iVar1 = *(int *)(iVar2 + 0x42);
      if (iVar1 != 4) {
        if (iVar1 == 2) {
          F_F96E2((char)*(undefined2 *)(iVar2 + 0x42));
          iVar2 = F_F9636(1);
          return iVar2;
        }
        return iVar1;
      }
      F_F9636(0);
      F_F96AF(0);
      F_F96D0(0);
      uVar5 = 1;
      break;
    case 0xf78a4:
      F_F96E2((char)*(undefined2 *)(iVar2 + 0x42));
      F_F96E2((char)*(undefined2 *)(iVar2 + 0x44));
      uVar5 = (undefined1)*(undefined2 *)(iVar2 + 0x46);
      break;
    case 0xf78c8:
      uVar5 = (undefined1)*(undefined2 *)(iVar2 + 0x42);
      break;
    case 0xf78d6:
      goto override_jmp_f000_783c_case_3;
    }
    iVar2 = F_F96E2(uVar5);
  }
override_jmp_f000_783c_case_3:
  return iVar2;
}


/* ==== F_F78D9 f70c:0819 */

int __cdecl16far F_F78D9(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x838)) {
    case 0xf7904:
      DAT_0000_51c2 = 1;
      DAT_0000_51c4 = (int)(uint)*(byte *)(iVar1 + 1) >> 2;
      iVar1 = F_F4BFC_mark_something_new();
    }
  }
  return iVar1;
}


/* ==== F_F7921 f70c:0861 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F7921(undefined4 param_1)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  undefined2 uVar6;
  bool bVar7;
  undefined1 *puVar8;
  undefined2 uVar9;
  
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  iVar4 = (int)param_1;
  bVar7 = true;
  pcVar5 = (char *)0x889;
  iVar3 = 0xf;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
    bVar7 = *(char *)(iVar4 + 1) == *pcVar1;
  } while (!bVar7);
  if (!bVar7) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(pcVar5 + (0x1c - iVar3))) {
  case 0xf7976:
    if (*(char *)(iVar4 + 3) == '\x02') {
      uVar9 = 0;
      puVar8 = (undefined1 *)0x0;
      uVar2 = F_F4B4D();
      F_F5DB8_photo_text(10,uVar2,puVar8,uVar9);
    }
    else if (*(char *)(iVar4 + 3) != '\x04') {
      return;
    }
    DAT_0000_5096 = 1;
    _DAT_0000_5098 = *(uint *)(iVar4 + 0x42) >> 2;
    break;
  case 0xf79b6:
    if ((*(char *)(iVar4 + 3) != '\x02') && (*(char *)(iVar4 + 3) != '\x04')) {
      return;
    }
    DAT_0000_50ae = 1;
    _DAT_0000_50b0 = *(uint *)(iVar4 + 0x42) >> 2;
    break;
  case 0xf79e0:
    if ((*(char *)(iVar4 + 3) != '\x02') && (*(char *)(iVar4 + 3) != '\x04')) {
      return;
    }
    DAT_0000_509a = 1;
    _DAT_0000_509c = *(uint *)(iVar4 + 0x42) >> 2;
    break;
  case 0xf7a0a:
    iVar3 = F_F011E_is_5900_family();
    if (iVar3 != 1) {
      return;
    }
    if (*(char *)(iVar4 + 3) == '\0') {
      uVar6 = 0x15e6;
    }
    else {
      if (*(char *)(iVar4 + 3) != '\x01') {
        return;
      }
      uVar6 = 0x15e0;
    }
    F_F08A9_link_send(CONCAT22(0x40,uVar6),6);
    return;
  case 0xf7a48:
    DAT_0000_50b2 = 1;
    _DAT_0000_50b4 = *(undefined2 *)(iVar4 + 0x42);
    break;
  case 0xf7a5a:
    DAT_0000_50aa = 1;
    _DAT_0000_50ac = *(uint *)(iVar4 + 0x42) & 0xff;
    break;
  case 0xf7a6e:
    DAT_0000_50a2 = 1;
    DAT_0000_50a4 = *(undefined2 *)(iVar4 + 0x42);
    F_F4BFC_mark_something_new();
    F_F5DB8_photo_text(10,*(uint *)(iVar4 + 0x42),(undefined1 *)0x0,0);
    return;
  case 0xf7a9c:
    DAT_0000_509e = 1;
    _DAT_0000_50a0 = *(undefined2 *)(iVar4 + 0x42);
    break;
  case 0xf7aae:
    DAT_0000_50a6 = 1;
    _DAT_0000_50a8 = *(uint *)(iVar4 + 0x42) & 0xf;
    break;
  case 0xf7ac3:
    DAT_0000_50b6 = 1;
    DAT_0000_50b8 = 0;
    break;
  case 0xf7ad1:
    DAT_0000_52a2 = 1;
    DAT_0000_52a4 = *(undefined2 *)(iVar4 + 0x42);
    break;
  case 0xf7ae3:
    if ((*(char *)(iVar4 + 2) != '\x02') && (*(char *)(iVar4 + 2) != '\x04')) {
      return;
    }
    DAT_0000_52a6 = 1;
    DAT_0000_52a8 = (uint)(*(byte *)(iVar4 + 2) >> 2);
    break;
  case 0xf7b0b:
    if ((*(char *)(iVar4 + 2) != '\x02') && (*(char *)(iVar4 + 2) != '\x04')) {
      return;
    }
    DAT_0000_52aa = 1;
    DAT_0000_52ac = (uint)(*(byte *)(iVar4 + 2) >> 2);
    break;
  case 0xf7b33:
    F_F91C3_set_lv_table_entry(*(byte *)(iVar4 + 2),*(undefined1 *)(iVar4 + 4),*(undefined1 *)(iVar4 + 3));
    return;
  case 0xf7b59:
    DAT_0000_52ae = 1;
    DAT_0000_52b0 = 1;
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F7B6D_msg_72_scan f70c:0aad */

void __cdecl16far F_F7B6D_msg_72_scan(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined2 uVar5;
  bool bVar6;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  bVar6 = true;
  pcVar4 = (char *)0xad5;
  iVar2 = 10;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    bVar6 = *(char *)(iVar3 + 1) == *pcVar1;
  } while (!bVar6);
  if (bVar6) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(pcVar4 + (0x12 - iVar2))) {
    case 0xf7bb3:
      DAT_0000_520a = 1;
      DAT_0000_520c = *(uint *)(iVar3 + 0x42) >> 2;
      break;
    case 0xf7bc9:
      DAT_0000_520e = 1;
      DAT_0000_5210 = *(byte *)(iVar3 + 3) & 0xf;
      break;
    case 0xf7bde:
      DAT_0000_5212 = 1;
      DAT_0000_5214 = *(uint *)(iVar3 + 0x42) >> 2;
      break;
    case 0xf7bf3:
      DAT_0000_5216 = 1;
      DAT_0000_5218 = *(uint *)(iVar3 + 0x42) & 0xf;
      break;
    case 0xf7c07:
      DAT_0000_521a = 1;
      DAT_0000_521c = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf7c18:
      DAT_0000_5206 = 1;
      DAT_0000_5208 = 1;
      break;
    case 0xf7c25:
      DAT_0000_522e = 1;
      DAT_0000_5230 = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf7c36:
      DAT_0000_5232 = 1;
      DAT_0000_5234 = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf7c47:
      DAT_0000_5226 = 1;
      DAT_0000_5228 = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf7c58:
      DAT_0000_522a = 1;
      DAT_0000_522c = *(undefined2 *)(iVar3 + 0x42);
    }
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F7C70 f70c:0bb0 */

void __cdecl16far F_F7C70(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  cVar1 = *(char *)((int)param_1 + 1);
  if (cVar1 == '\x02') {
    uVar2 = 0;
  }
  else if (cVar1 == '\x04') {
    uVar2 = 1;
  }
  else {
    if (cVar1 != '\x14') {
      if (cVar1 == -1) {
        F_F9F24(1);
        return;
      }
      if (cVar1 == -0x11) {
        F_F9F5C(1);
        return;
      }
      return;
    }
    uVar2 = 2;
  }
  F_F9F40(uVar2);
  return;
}


/* ==== F_F7CC5 f70c:0c05 */

void __cdecl16far F_F7CC5(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  cVar1 = *(char *)((int)param_1 + 1);
  if (cVar1 == '\x02') {
    uVar2 = 0;
  }
  else {
    if (cVar1 != '\x04') {
      if (cVar1 == -1) {
        F_F9F78(1);
        return;
      }
      return;
    }
    uVar2 = 1;
  }
  F_F9F94(uVar2);
  return;
}


/* ==== F_F7D02_msg_75 f70c:0c42 */

void __cdecl16far F_F7D02_msg_75(undefined4 param_1)

{
  char *pcVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  char *pcVar5;
  undefined2 uVar6;
  bool bVar7;
  
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  iVar4 = (int)param_1;
  bVar7 = true;
  pcVar5 = (char *)0xc67;
  iVar3 = 7;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
    bVar7 = *(char *)(iVar4 + 1) == *pcVar1;
  } while (!bVar7);
  if (!bVar7) goto LAB_f000_7d75;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(pcVar5 + (0xc - iVar3))) {
  case 0xf7d3c:
    uVar2 = 0;
    goto LAB_f000_7d3e;
  case 0xf7d46:
    uVar2 = 1;
LAB_f000_7d3e:
    F_F9FCC(uVar2);
    goto LAB_f000_7d75;
  case 0xf7d4b:
    uVar2 = 0;
    break;
  case 0xf7d55:
    uVar2 = 1;
    break;
  case 0xf7d5a:
    uVar2 = 2;
    break;
  case 0xf7d5f:
    F_FA020(1);
    goto LAB_f000_7d75;
  case 0xf7d6a:
    F_F9FB0(1);
    goto LAB_f000_7d75;
  }
  F_F9FE8(uVar2);
LAB_f000_7d75:
  if ((*(byte *)(iVar4 + 1) & 0xf0) == 0x20) {
    F_FA004(*(byte *)(iVar4 + 1) & 0xf);
  }
  return;
}


/* ==== F_F7D9A_msg_77 f70c:0cda */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F7D9A_msg_77(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined2 uVar5;
  bool bVar6;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  bVar6 = true;
  pcVar4 = (char *)((int)(undefined2 *)&DAT_0000_1101 + 1);
  iVar2 = 0x15;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    bVar6 = *(char *)(iVar3 + 1) == *pcVar1;
  } while (!bVar6);
  if (bVar6) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(pcVar4 + (0x28 - iVar2))) {
    case 0xf7e01:
      F_FA0D1((int)(uint)*(byte *)(iVar3 + 1) >> 2);
      break;
    case 0xf7e17:
      F_FA0ED(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e2a:
      F_FA109(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e3d:
      F_FA125(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e50:
      F_FA141(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e63:
      F_FA15D(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e75:
      F_FA179(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e87:
      F_FA195(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e99:
      F_FAE3A_bus_send_2(_DAT_0000_5244 != 0);
      break;
    case 0xf7eb0:
      F_F9A5D((int)(*(byte *)(iVar3 + 1) & 0xf) >> 2);
      break;
    case 0xf7ec6:
      if (*(char *)(iVar3 + 2) == '\x02') {
        F_F9945((uint)*(byte *)(iVar3 + 3));
      }
      else {
        F_F9961((uint)*(byte *)(iVar3 + 3));
      }
    }
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F7EF4 f70c:0e34 */

void __cdecl16far F_F7EF4(undefined4 param_1)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((((cVar1 == -0x80) || (cVar1 == -0x7f)) || (cVar1 == -0x7e)) || (cVar1 == -0x7d)) {
    DAT_0000_5286 = 1;
    DAT_0000_5288 = *(byte *)((int)param_1 + 1) & 0xf;
  }
  else if (cVar1 == -1) {
    if (DAT_0000_5288 == 0) {
      uVar2 = 0;
    }
    else if (DAT_0000_5288 == 1) {
      uVar2 = 1;
    }
    else if (DAT_0000_5288 == 2) {
      uVar2 = 2;
    }
    else {
      if (DAT_0000_5288 != 3) goto LAB_f000_7f66;
      uVar2 = 3;
    }
    F_FAE3A_bus_send_2(uVar2);
  }
LAB_f000_7f66:
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F7F6E_msg_EF_version f70c:0eae */

void __cdecl16far F_F7F6E_msg_EF_version(undefined4 param_1)

{
  undefined2 *puVar1;
  int iVar2;
  char *pcVar3;
  undefined2 in_DX;
  int iVar4;
  uint uVar5;
  undefined2 uVar6;
  int local_4;
  
  puVar1 = F_F0000();
  uVar6 = (undefined2)((ulong)param_1 >> 0x10);
  iVar4 = (int)param_1;
  uVar5 = *(byte *)(iVar4 + 1) - 0x20;
  if (0x13 < uVar5) goto override_jmp_f000_7f9c_case_10;
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(uVar5 * 2 + 0xee1)) {
  case 0xf7fc9:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1),(undefined2 *)0x4015ec,8);
    local_4 = 0;
    break;
  case 0xf7fe8:
    iVar2 = F_F011E_is_5900_family();
    if (iVar2 != 1) {
      F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0xc),(undefined2 *)0x4015fe,8);
      local_4 = 1;
      break;
    }
    pcVar3 = (char *)0x15f5;
    goto LAB_f000_7ff9;
  case 0xf8036:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0x18),(undefined2 *)0x401607,8);
    local_4 = 2;
    break;
  case 0xf805a:
    pcVar3 = (char *)s_PANEL_0000_1a10;
LAB_f000_7ff9:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0x24),(undefined2 *)CONCAT22(0x40,pcVar3),8);
    local_4 = 3;
    break;
  case 0xf8063:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0x30),(undefined2 *)0x401619,8);
    local_4 = 4;
    break;
  case 0xf8087:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0x3c),(undefined2 *)0x401622,8);
    local_4 = 5;
    break;
  case 0xf80ab:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0x48),(undefined2 *)0x40162b,8);
    local_4 = 6;
    break;
  case 0xf80ce:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0x54),(undefined2 *)0x401634,8);
    local_4 = 7;
    break;
  case 0xf80f1:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0x60),(undefined2 *)s_OPTION_0000_1a3d,8);
    local_4 = 8;
    break;
  case 0xf8114:
    F_FB2B2_memcpy((undefined2 *)CONCAT22(in_DX,puVar1 + 0x6c),(undefined2 *)0x401646,8);
    local_4 = 9;
  }
override_jmp_f000_7f9c_case_10:
  *(undefined1 *)(puVar1 + local_4 * 0xc + 4) = 0x56;
  *(undefined1 *)((int)puVar1 + local_4 * 0x18 + 9) = 0x65;
  *(undefined1 *)(puVar1 + local_4 * 0xc + 5) = 0x72;
  *(char *)((int)puVar1 + local_4 * 0x18 + 0xb) = *(char *)(iVar4 + 2) + '0';
  *(undefined1 *)(puVar1 + local_4 * 0xc + 6) = 0x2e;
  *(char *)((int)puVar1 + local_4 * 0x18 + 0xd) = *(char *)(iVar4 + 3) + '0';
  *(char *)(puVar1 + local_4 * 0xc + 7) = *(char *)(iVar4 + 4) + '0';
  *(undefined1 *)((int)puVar1 + local_4 * 0x18 + 0xf) = 0x20;
  *(char *)(puVar1 + local_4 * 0xc + 8) = (char)((int)(uint)*(byte *)(iVar4 + 5) >> 4) + '0';
  *(char *)((int)puVar1 + local_4 * 0x18 + 0x11) = (*(byte *)(iVar4 + 5) & 0xf) + 0x30;
  *(undefined1 *)(puVar1 + local_4 * 0xc + 9) = 0x2f;
  *(char *)((int)puVar1 + local_4 * 0x18 + 0x13) =
       (char)((int)(uint)*(byte *)(iVar4 + 6) >> 4) + '0';
  *(byte *)(puVar1 + local_4 * 0xc + 10) = (*(byte *)(iVar4 + 6) & 0xf) + 0x30;
  *(undefined1 *)((int)puVar1 + local_4 * 0x18 + 0x15) = 0x2f;
  *(char *)(puVar1 + local_4 * 0xc + 0xb) = (char)((int)(uint)*(byte *)(iVar4 + 7) >> 4) + '0';
  *(char *)((int)puVar1 + local_4 * 0x18 + 0x17) = (*(byte *)(iVar4 + 7) & 0xf) + 0x30;
  return;
}


/* ==== F_F82BE f70c:11fe */

void __cdecl16far F_F82BE(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 1) == '\0') {
    F_F9AD2(*(undefined2 *)(iVar1 + 0x42));
  }
  else {
    if (*(char *)(iVar1 + 1) != '\x01') {
      return;
    }
    F_F9AEE(*(undefined2 *)(iVar1 + 0x42));
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F82FE f70c:123e */

void __cdecl16far F_F82FE(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  cVar1 = *(char *)(iVar2 + 1);
  if (cVar1 == '\0') {
    F_F9B0A(*(uint *)(iVar2 + 0x42));
  }
  else if (cVar1 == '\x01') {
    DAT_0000_5172 = 1;
    DAT_0000_5174 = (uint)*(byte *)(iVar2 + 5);
    DAT_0000_5176 = 1;
    DAT_0000_5178 = (uint)*(byte *)(iVar2 + 7);
    DAT_0000_516e = 1;
    DAT_0000_5170 = (uint)*(byte *)(iVar2 + 3);
  }
  else if (cVar1 == '\x03') {
    DAT_0000_518a = 1;
    DAT_0000_518c = (uint)*(byte *)(iVar2 + 5);
    DAT_0000_518e = 1;
    DAT_0000_5190 = (uint)*(byte *)(iVar2 + 7);
    DAT_0000_5186 = 1;
    DAT_0000_5188 =
         (uint)(byte)((*(byte *)(iVar2 + 3) & 0xf) * '\x03' +
                     (char)((int)(uint)*(byte *)(iVar2 + 3) >> 4));
  }
  else if (cVar1 == '\x06') {
    DAT_0000_517e = 1;
    DAT_0000_5180 = *(undefined2 *)(iVar2 + 0x44);
    DAT_0000_5182 = 1;
    DAT_0000_5184 = *(undefined2 *)(iVar2 + 0x46);
    DAT_0000_517a = 1;
    DAT_0000_517c =
         (uint)(byte)((*(byte *)(iVar2 + 3) & 0xf) * '\b' +
                     (char)((int)(uint)*(byte *)(iVar2 + 3) >> 4));
  }
  else {
    if (cVar1 != '\n') {
      return;
    }
    DAT_0000_5266 = 1;
    DAT_0000_5268 = (uint)*(byte *)(iVar2 + 5);
    DAT_0000_526a = 1;
    DAT_0000_526c = (uint)*(byte *)(iVar2 + 7);
    DAT_0000_5262 = 1;
    DAT_0000_5264 = (uint)*(byte *)(iVar2 + 3);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F8469 f70c:13a9 */

void __cdecl16far F_F8469(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_FA09F((int)(uint)*(byte *)((int)param_1 + 1) >> 2);
  }
  return;
}


/* ==== F_F849B f70c:13db */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F849B(undefined4 param_1)

{
  char *pcVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  undefined2 uVar5;
  bool bVar6;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  bVar6 = true;
  pcVar4 = (char *)0x1403;
  iVar2 = 0x10;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    bVar6 = *(char *)(iVar3 + 1) == *pcVar1;
  } while (!bVar6);
  if (bVar6) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)(pcVar4 + (0x1e - iVar2))) {
    case 0xf84f3:
      DAT_0000_528a = 1;
      _DAT_0000_528c = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf850b:
      DAT_0000_528e = 1;
      _DAT_0000_5290 = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf8523:
      DAT_0000_5292 = 1;
      _DAT_0000_5294 = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf853b:
      DAT_0000_5296 = 1;
      _DAT_0000_5298 = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf8553:
      DAT_0000_529a = 1;
      _DAT_0000_529c = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf856b:
      DAT_0000_529e = 1;
      _DAT_0000_52a0 = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf8583:
      DAT_0000_5192 = 1;
      DAT_0000_5194 = CONCAT11(*(undefined1 *)(iVar3 + 2),*(undefined1 *)(iVar3 + 3));
      break;
    case 0xf85a4:
      DAT_0000_5196 = 1;
      DAT_0000_5198 = CONCAT11(*(undefined1 *)(iVar3 + 2),*(undefined1 *)(iVar3 + 3));
      break;
    case 0xf85c5:
      DAT_0000_519a = 1;
      DAT_0000_519c = CONCAT11(*(undefined1 *)(iVar3 + 2),*(undefined1 *)(iVar3 + 3));
      break;
    case 0xf85e6:
      DAT_0000_519e = 1;
      DAT_0000_51a0 = CONCAT11(*(undefined1 *)(iVar3 + 2),*(undefined1 *)(iVar3 + 3));
      break;
    case 0xf8607:
      DAT_0000_51a2 = 1;
      DAT_0000_51a4 = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf8619:
      if (*(char *)(iVar3 + 2) == '\0') {
        DAT_0000_51a6 = 1;
        DAT_0000_51a8 = (uint)*(byte *)(iVar3 + 3);
      }
      else {
        DAT_0000_51aa = 1;
        DAT_0000_51ac = (uint)*(byte *)(iVar3 + 3);
      }
      break;
    case 0xf864b:
      if (*(char *)(iVar3 + 2) == '\0') {
        DAT_0000_51ae = 1;
        DAT_0000_51b0 = (uint)*(byte *)(iVar3 + 3);
      }
      else {
        DAT_0000_51b2 = 1;
        DAT_0000_51b4 = (uint)*(byte *)(iVar3 + 3);
      }
      break;
    case 0xf867b:
      if (*(char *)(iVar3 + 2) == '\0') {
        DAT_0000_51ba = 1;
        DAT_0000_51bc = (uint)*(byte *)(iVar3 + 3);
      }
      else {
        DAT_0000_51be = 1;
        DAT_0000_51c0 = (uint)*(byte *)(iVar3 + 3);
      }
      break;
    case 0xf86ab:
      DAT_0000_51d6 = 1;
      DAT_0000_51d8 = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf86bc:
      DAT_0000_51da = 1;
      DAT_0000_51dc = *(undefined2 *)(iVar3 + 0x42);
    }
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F86D4_bus_message f70c:1614 */

void __cdecl16far F_F86D4_bus_message(void)

{
  byte *pbVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 extraout_AH;
  uint uVar4;
  undefined1 extraout_AH_00;
  byte bVar5;
  int iVar6;
  byte *pbVar7;
  undefined2 uVar8;
  bool bVar9;
  
  cVar2 = F_FACC5_bus_is_empty();
  if (cVar2 != '\0') {
    return;
  }
  F_FA377_bus_get_message(&DAT_0000_34a2);
  if (DAT_0000_34a2 == 0x1e) {
    uVar3 = F_F2659_get_awaited_report();
    uVar4 = CONCAT11(extraout_AH,uVar3);
    bVar5 = DAT_0000_34a3;
  }
  else {
    uVar3 = F_F2659_get_awaited_report();
    uVar4 = CONCAT11(extraout_AH_00,uVar3);
    bVar5 = DAT_0000_34a2;
  }
  uVar8 = 0xf264;
  if (uVar4 == bVar5) {
    F_F9048_report_timer_stop();
    F_F2647_set_awaited_report(0xff);
    uVar8 = 0xf217;
    F_F2291_scsi_finish();
  }
  bVar9 = true;
  pbVar7 = (byte *)((char *)s_auto_data_end_0000_1a7f + 9);
  iVar6 = 0x4c;
  do {
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pbVar1 = pbVar7;
    pbVar7 = pbVar7 + 1;
    bVar9 = DAT_0000_34a2 == *pbVar1;
  } while (!bVar9);
  if (!bVar9) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(pbVar7 + (0x96 - iVar6))) {
  case 0xf882c:
    F_F849B(&DAT_0000_34a2);
    break;
  case 0xf883b:
    F_F82FE(&DAT_0000_34a2);
    break;
  case 0xf8846:
    DAT_0000_5136 = 1;
    if (DAT_0000_34a3 == 0xff) {
      DAT_0000_5138 = 0;
    }
    else {
      DAT_0000_5138 = 1;
    }
    goto LAB_f000_8c3a;
  case 0xf8864:
    DAT_0000_5236 = 1;
    DAT_0000_5238 = (uint)DAT_0000_34a3;
    goto LAB_f000_8c3a;
  case 0xf8874:
    F_F7107(&DAT_0000_34a2);
    break;
  case 0xf887f:
    F_F714A(&DAT_0000_34a2);
    break;
  case 0xf888a:
    F_F7207_msg_42_evac_request(&DAT_0000_34a2);
    break;
  case 0xf8895:
    F_F725A(&DAT_0000_34a2);
    break;
  case 0xf88a0:
    F_F72EC_msg_44_vacuum_mode(&DAT_0000_34a2);
    break;
  case 0xf88ab:
    F_F734D(&DAT_0000_34a2);
    break;
  case 0xf88b7:
    F_F7385(&DAT_0000_34a2);
    break;
  case 0xf88c3:
    F_F73BD(&DAT_0000_34a2);
    break;
  case 0xf88cf:
    F_F7400(&DAT_0000_34a2);
    break;
  case 0xf88db:
    F_F7450(&DAT_0000_34a2);
    break;
  case 0xf88e7:
    F_F7493(&DAT_0000_34a2);
    break;
  case 0xf88f3:
    F_F74D6(&DAT_0000_34a2);
    break;
  case 0xf88ff:
    F_F7512(&DAT_0000_34a2);
    break;
  case 0xf890b:
    F_F755A(&DAT_0000_34a2);
    break;
  case 0xf8917:
    F_F759D(&DAT_0000_34a2);
    break;
  case 0xf8923:
    F_F75BB(&DAT_0000_34a2);
    break;
  case 0xf892f:
    DAT_0000_515e = 1;
    DAT_0000_5160 = DAT_0000_34a3 & 0xf;
    goto LAB_f000_8c3a;
  case 0xf8940:
    F_F7621(&DAT_0000_34a2);
    break;
  case 0xf894c:
    F_F766D(&DAT_0000_34a2);
    break;
  case 0xf8958:
    F_F76B9(&DAT_0000_34a2);
    break;
  case 0xf8964:
    if (DAT_0000_34a3 == 2) {
      uVar8 = 0;
    }
    else {
      if (DAT_0000_34a3 != 4) {
        return;
      }
      uVar8 = 1;
    }
    F_F5B1E_set_mains_frequency(uVar8);
    break;
  case 0xf8986:
    F_F7705(&DAT_0000_34a2);
    break;
  case 0xf8992:
    F_F773C(&DAT_0000_34a2);
    break;
  case 0xf899e:
    F_F7784(&DAT_0000_34a2);
    break;
  case 0xf89aa:
    F_F77D0(&DAT_0000_34a2);
    break;
  case 0xf89b6:
    F_F99B5((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf89c6:
    F_F98E0((uint)DAT_0000_34a3);
    break;
  case 0xf89d3:
    F_F9778((uint)DAT_0000_34a3);
    break;
  case 0xf89e0:
    F_F9861((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf89ed:
    F_F987D((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf89fa:
    iVar6 = F_F6ED6();
    if (iVar6 != 0) {
      F_F6F4C_msg_61_meter_bars(DAT_0000_34a3,DAT_0000_34a4);
    }
    break;
  case 0xf8a18:
    F_F97D8((uint)DAT_0000_34a3);
    break;
  case 0xf8a26:
    DAT_0000_52ba = 1;
    DAT_0000_52bc = DAT_0000_34e4;
    goto LAB_f000_8c3a;
  case 0xf8a34:
    F_F9D71((int)(uint)DAT_0000_34a3 >> 2);
    goto LAB_f000_8c3a;
  case 0xf8a46:
    F_F9EF9(DAT_0000_34a3 & 0xf);
    goto LAB_f000_8c3a;
  case 0xf8a55:
    F_F921C_msg_6B_line_profile(&DAT_0000_34a2);
    DAT_0000_5222 = 1;
    DAT_0000_5224 = CONCAT11(DAT_0000_34a3,DAT_0000_34a4);
    goto LAB_f000_8c3a;
  case 0xf8a7c:
    F_F781C(&DAT_0000_34a2);
    break;
  case 0xf8a88:
    F_F78D9(&DAT_0000_34a2);
    break;
  case 0xf8a94:
    F_F7921(&DAT_0000_34a2);
    break;
  case 0xf8aa0:
    F_F7B6D_msg_72_scan(&DAT_0000_34a2);
    break;
  case 0xf8aac:
    F_F7C70(&DAT_0000_34a2);
    break;
  case 0xf8ab8:
    F_F7CC5(&DAT_0000_34a2);
    break;
  case 0xf8ac4:
    F_F7D02_msg_75(&DAT_0000_34a2);
    break;
  case 0xf8ad0:
    F_F7D9A_msg_77(&DAT_0000_34a2);
    break;
  case 0xf8adc:
    F_F7EF4(&DAT_0000_34a2);
    break;
  case 0xf8ae8:
    F_F8469(&DAT_0000_34a2);
    break;
  case 0xf8af4:
    F_F98FC((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b02:
    F_F9945((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b10:
    F_F997D((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b1e:
    F_F9999((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b2c:
    F_F99D1((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b3a:
    F_F99ED((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b48:
    F_F9A09((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b56:
    F_F9A25((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b64:
    F_F9A88(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8b70:
    F_F82BE(&DAT_0000_34a2);
    break;
  case 0xf8b7c:
    F_F9BC2(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8b88:
    F_F9BDE(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8b94:
    F_F9BA6((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8ba2:
    F_F9C99((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8bb0:
    F_F9D39(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8bbc:
    F_F9D55(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8bc8:
    F_F9D1D(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8bd4:
    DAT_0000_512a = 1;
    DAT_0000_512c = (uint)DAT_0000_34a3;
    goto LAB_f000_8c3a;
  case 0xf8be3:
    DAT_0000_512e = 1;
    DAT_0000_5130 = (uint)DAT_0000_34a3;
    goto LAB_f000_8c3a;
  case 0xf8bf2:
    F_F9D01(DAT_0000_34ea);
    goto LAB_f000_8c3a;
  case 0xf8bfe:
    F_F9D8D(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8c0a:
    F_F9DA9(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8c16:
    F_F9DFD(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8c22:
    F_F9DE1(DAT_0000_34e4);
LAB_f000_8c3a:
    F_F4BFC_mark_something_new();
    break;
  case 0xf8c2e:
    F_F7F6E_msg_EF_version(&DAT_0000_34a2);
  }
  return;
}


/* ==== F_F8C43_init_register_numbers f70c:1b83 */

void __cdecl16far F_F8C43_init_register_numbers(void)

{
  DAT_0000_5087 = 0;
  DAT_0000_508b = 1;
  DAT_0000_508f = 2;
  DAT_0000_5093 = 3;
  DAT_0000_5097 = 4;
  DAT_0000_509b = 5;
  DAT_0000_509f = 6;
  DAT_0000_50a3 = 7;
  DAT_0000_50a7 = 8;
  DAT_0000_50ab = 9;
  DAT_0000_50af = 10;
  DAT_0000_50b3 = 0xb;
  DAT_0000_50b7 = 0xc;
  DAT_0000_52db = 0xe;
  DAT_0000_50bb = 0xf;
  DAT_0000_50bf = 0x10;
  DAT_0000_50c3 = 0x11;
  DAT_0000_50c7 = 0x12;
  DAT_0000_50cb = 0x13;
  DAT_0000_50cf = 0x14;
  DAT_0000_50d3 = 0x15;
  DAT_0000_523f = 0x16;
  DAT_0000_5243 = 0x19;
  DAT_0000_52b7 = 0x1a;
  DAT_0000_52df = 0x1b;
  DAT_0000_50d7 = 0x20;
  DAT_0000_50db = 0x21;
  DAT_0000_50df = 0x22;
  DAT_0000_50e3 = 0x23;
  DAT_0000_50e7 = 0x24;
  DAT_0000_52b3 = 0x25;
  DAT_0000_50eb = 0x30;
  DAT_0000_50ef = 0x32;
  DAT_0000_50f3 = 0x33;
  DAT_0000_50f7 = 0x34;
  DAT_0000_50fb = 0x35;
  DAT_0000_50ff = 0x36;
  DAT_0000_5103 = 0x37;
  DAT_0000_5107 = 0x38;
  DAT_0000_510b = 0x40;
  DAT_0000_510f = 0x41;
  DAT_0000_52a3 = 0x48;
  DAT_0000_52a7 = 0x49;
  DAT_0000_52ab = 0x4a;
  DAT_0000_52af = 0x4b;
  DAT_0000_5113 = 0x50;
  DAT_0000_5117 = 0x51;
  DAT_0000_511b = 0x52;
  DAT_0000_511f = 0x53;
  DAT_0000_52bb = 0x5e;
  DAT_0000_5123 = 0x60;
  DAT_0000_5127 = 0x61;
  DAT_0000_512b = 0x62;
  DAT_0000_512f = 99;
  DAT_0000_5133 = 100;
  DAT_0000_5137 = 0x65;
  DAT_0000_513b = 0x70;
  DAT_0000_513f = 0x71;
  DAT_0000_5143 = 0x80;
  DAT_0000_5147 = 0x81;
  DAT_0000_514b = 0x82;
  DAT_0000_514f = 0x83;
  DAT_0000_5153 = 0x84;
  DAT_0000_5157 = 0x85;
  DAT_0000_515b = 0x86;
  DAT_0000_515f = 0x87;
  DAT_0000_52cb = 0x8c;
  DAT_0000_5163 = 0x90;
  DAT_0000_5167 = 0x91;
  DAT_0000_516b = 0x92;
  DAT_0000_51b7 = 0x93;
  DAT_0000_51cf = 0x94;
  DAT_0000_523b = 0x95;
  DAT_0000_52cf = 0x96;
  DAT_0000_52d3 = 0x97;
  DAT_0000_52d7 = 0x98;
  DAT_0000_516f = 0xa0;
  DAT_0000_5173 = 0xa2;
  DAT_0000_5177 = 0xa3;
  DAT_0000_517b = 0xa4;
  DAT_0000_517f = 0xa6;
  DAT_0000_5183 = 0xa7;
  DAT_0000_5187 = 0xa8;
  DAT_0000_518b = 0xaa;
  DAT_0000_518f = 0xab;
  DAT_0000_5263 = 0xac;
  DAT_0000_5267 = 0xae;
  DAT_0000_526b = 0xaf;
  DAT_0000_5193 = 0xb0;
  DAT_0000_5197 = 0xb1;
  DAT_0000_519b = 0xb2;
  DAT_0000_519f = 0xb3;
  DAT_0000_51a3 = 0xb4;
  DAT_0000_51a7 = 0xb5;
  DAT_0000_51ab = 0xb6;
  DAT_0000_51af = 0xb7;
  DAT_0000_51b3 = 0xb8;
  DAT_0000_51bb = 0xb9;
  DAT_0000_51bf = 0xba;
  DAT_0000_51d7 = 0xbb;
  DAT_0000_51db = 0xbc;
  DAT_0000_5237 = 0xbd;
  DAT_0000_52e3 = 0xbe;
  DAT_0000_51c3 = 0xc0;
  DAT_0000_51c7 = 0xc1;
  DAT_0000_51e7 = 0xc2;
  DAT_0000_51eb = 0xc3;
  DAT_0000_51ef = 0xc4;
  DAT_0000_51f3 = 0xc5;
  DAT_0000_51f7 = 0xc6;
  DAT_0000_528b = 199;
  DAT_0000_528f = 200;
  DAT_0000_5293 = 0xc9;
  DAT_0000_5297 = 0xca;
  DAT_0000_529b = 0xcb;
  DAT_0000_529f = 0xcc;
  DAT_0000_51d3 = 0xd1;
  DAT_0000_521f = 0xd2;
  DAT_0000_5207 = 0xd3;
  DAT_0000_520b = 0xd4;
  DAT_0000_520f = 0xd5;
  DAT_0000_5213 = 0xd6;
  DAT_0000_5217 = 0xd7;
  DAT_0000_521b = 0xd8;
  DAT_0000_5223 = 0xd9;
  DAT_0000_522f = 0xda;
  DAT_0000_5233 = 0xdb;
  DAT_0000_5227 = 0xdc;
  DAT_0000_522b = 0xdd;
  DAT_0000_52bf = 0xe5;
  DAT_0000_52c3 = 0xe6;
  DAT_0000_52c7 = 0xe7;
  DAT_0000_5247 = 0xe9;
  DAT_0000_524b = 0xea;
  DAT_0000_524f = 0xeb;
  DAT_0000_5253 = 0xec;
  DAT_0000_5257 = 0xed;
  DAT_0000_525b = 0xee;
  DAT_0000_525f = 0xef;
  DAT_0000_51df = 0xf0;
  DAT_0000_51e3 = 0xf1;
  DAT_0000_51ff = 0xf2;
  DAT_0000_51fb = 0xf3;
  DAT_0000_5203 = 0xf4;
  DAT_0000_526f = 0xf6;
  DAT_0000_5273 = 0xf7;
  DAT_0000_5277 = 0xf8;
  DAT_0000_527b = 0xf9;
  DAT_0000_527f = 0xfa;
  DAT_0000_5287 = 0xfc;
  return;
}


/* ==== F_F8F3D f8f3:000d */

void __cdecl16far F_F8F3D(undefined2 param_1)

{
  DAT_0000_352e = param_1;
  return;
}


/* ==== F_F8F4F f8f3:001f */

undefined2 __cdecl16far F_F8F4F(void)

{
  return DAT_0000_352e;
}


/* ==== F_F8F5E_timed_jobs f8f3:002e */

void __cdecl16far F_F8F5E_timed_jobs(void)

{
  if (DAT_0000_3522 == 1) {
    DAT_0000_3522 = 0;
  }
  if (DAT_0000_3524 == 1) {
    F_F56C0_freeze_pending_check();
    DAT_0000_3524 = 0;
  }
  if (DAT_0000_3526 == 1) {
    F_F5DB8_photo_text(1,0,(undefined1 *)0x0,0);
    DAT_0000_3526 = 0;
  }
  if (DAT_0000_3528 == 1) {
    F_F4C5E_answer_evac_request();
    DAT_0000_3528 = 0;
  }
  if (DAT_0000_352a == 1) {
    F_F4C88_pc_watchdog_check();
    DAT_0000_352a = 0;
  }
  if (DAT_0000_352c == 1) {
    F_F2647_set_awaited_report(0xff);
    F_F2689_report_timeout();
    DAT_0000_352c = 0;
    F_F0BD7_debug_puts(s_timer6_timeout_0000_1a50);
    F_F0B8C_debug_putc(0xd);
  }
  return;
}


/* ==== F_F8FFC_panel_watchdog_start f8f3:00cc */

void __cdecl16far F_F8FFC_panel_watchdog_start(void)

{
  DAT_0000_3534 = 0;
  DAT_0000_3530 = 1;
  F_F70C0(0);
  return;
}


/* ==== F_F901E_panel_watchdog_stop f8f3:00ee */

void __cdecl16far F_F901E_panel_watchdog_stop(void)

{
  DAT_0000_3530 = 0;
  return;
}


/* ==== F_F9030_report_timer_start f8f3:0100 */

void __cdecl16far F_F9030_report_timer_start(void)

{
  DAT_0000_3536 = 0;
  DAT_0000_3532 = 1;
  return;
}


/* ==== F_F9048_report_timer_stop f8f3:0118 */

void __cdecl16far F_F9048_report_timer_stop(void)

{
  DAT_0000_3532 = 0;
  return;
}


/* ==== F_F905A_tick_5ms f8f3:012a */

void __cdecl16far F_F905A_tick_5ms(void)

{
  int iVar1;
  
  DAT_0000_3538 = DAT_0000_3538 + 1;
  if (DAT_0000_3538 == 1) {
    DAT_0000_3538 = 0;
    DAT_0000_3522 = 1;
  }
  DAT_0000_353a = DAT_0000_353a + 1;
  if (DAT_0000_353a == 0x32) {
    DAT_0000_353a = 0;
    DAT_0000_3524 = 1;
  }
  DAT_0000_353c = DAT_0000_353c + 1;
  if (DAT_0000_353c == 10) {
    DAT_0000_353c = 0;
    DAT_0000_3526 = 1;
  }
  iVar1 = F_F8F4F();
  if ((iVar1 == 1) && (DAT_0000_353e = DAT_0000_353e + 1, DAT_0000_353e == 100)) {
    DAT_0000_353e = 0;
    DAT_0000_3528 = 1;
    F_F8F3D(0);
  }
  if ((DAT_0000_3530 == 1) && (DAT_0000_3534 = DAT_0000_3534 + 1, DAT_0000_3534 == 500)) {
    DAT_0000_3534 = 0;
    DAT_0000_352a = 1;
  }
  if ((DAT_0000_3532 == 1) && (DAT_0000_3536 = DAT_0000_3536 + 1, DAT_0000_3536 == 200)) {
    DAT_0000_3536 = 0;
    DAT_0000_352c = 1;
    DAT_0000_3532 = 0;
  }
  return;
}


/* ==== F_F9118 f8f3:01e8 */

undefined1 __cdecl16far F_F9118(undefined2 param_1)

{
  out(0x316,0x36);
  out(0x310,(undefined1)param_1);
  out(0x310,param_1._1_1_);
  return param_1._1_1_;
}


/* ==== F_F9139 f8f3:0209 */

undefined1 __cdecl16far F_F9139(undefined2 param_1)

{
  out(0x316,0x76);
  out(0x312,(undefined1)param_1);
  out(0x312,param_1._1_1_);
  return param_1._1_1_;
}


/* ==== F_F915A f8f3:022a */

undefined1 __cdecl16far F_F915A(undefined2 param_1)

{
  out(0x316,0xb4);
  out(0x314,(undefined1)param_1);
  out(0x314,param_1._1_1_);
  return param_1._1_1_;
}


/* ==== F_F917B_enable_tick f8f3:024b */

void __cdecl16far F_F917B_enable_tick(void)

{
  byte bVar1;
  
  F_F02D5_timers_init();
  uRam000003e0 = 3;
  uRam000003e2 = 0xf051;
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0xfe);
  F_F9118(0xd5);
  F_F9139(0xd5);
  F_F915A(0xd5);
  return;
}


/* ==== F_F91C3_set_lv_table_entry f91c:0003 */

void __cdecl16far F_F91C3_set_lv_table_entry(byte param_1,undefined1 param_2,undefined1 param_3)

{
  *(undefined1 *)((uint)param_1 * 2 + 0x3140) = param_3;
  *(undefined1 *)((uint)param_1 * 2 + 0x3141) = param_2;
  return;
}


/* ==== F_F91EB f91c:002b */

undefined2 __cdecl16far F_F91EB(void)

{
  return 0x3140;
}


/* ==== F_F91FC_line_profile_clear f91f:000c */

void __cdecl16far F_F91FC_line_profile_clear(void)

{
  F_FAF75_memset((undefined2 *)0x4031a4,0,0x280);
  return;
}


/* ==== F_F921C_msg_6B_line_profile f91f:002c */

void __cdecl16far F_F921C_msg_6B_line_profile(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  int local_4;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if ((*(char *)(iVar1 + 1) == '\0') && (*(char *)(iVar1 + 2) == '\0')) {
    F_F91FC_line_profile_clear();
  }
  if (*(char *)(iVar1 + 1) == '\0') {
    F_FB2B2_memcpy((undefined2 *)CONCAT22(0x40,(undefined2 *)((uint)*(byte *)(iVar1 + 2) * 0x10 + 0x31a4)),
            (undefined2 *)CONCAT22(uVar2,(undefined2 *)(iVar1 + 3)),0x10);
  }
  else {
    for (local_4 = 0; local_4 < 0x10; local_4 = local_4 + 1) {
      *(undefined1 *)((uint)*(byte *)(iVar1 + 2) * 0x10 + local_4 + 0x31a4) =
           (char)((int)((uint)*(byte *)((uint)*(byte *)(iVar1 + 2) * 0x10 + local_4 + 0x31a4) +
                       (uint)*(byte *)(iVar1 + local_4 + 3)) >> 1);
    }
  }
  return;
}


/* ==== F_F92C9_cdb_EC_read_line_profile f91f:00d9 */

void __cdecl16far F_F92C9_cdb_EC_read_line_profile(void)

{
  undefined1 in_stack_0000000b;
  undefined1 in_stack_0000000c;
  
  F_F245C_dma_setup(0,0x31a4,0x40,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F2556_scsi_data_phase(0,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F9316_msg_88_spot_size f931:0006 */

void __cdecl16far F_F9316_msg_88_spot_size(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 5) < 4) {
    F_FB440_strncpy((char *)CONCAT22(0x40,(char *)((uint)*(byte *)(iVar1 + 5) * 0x14 + 0x342c)),
            (char *)CONCAT22(uVar2,(char *)(iVar1 + 6)),0x14);
  }
  return;
}


/* ==== F_F9356_cdb_D4_read_lv_table_head f931:0046 */

void __cdecl16far F_F9356_cdb_D4_read_lv_table_head(undefined2 param_1,undefined2 param_2,byte param_3)

{
  F_F245C_dma_setup(0,0x342c,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F9393 f931:0083 */

void __cdecl16far F_F9393(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined2 local_8;
  undefined2 uStack_6;
  undefined2 uStack_4;
  
  local_8 = DAT_0000_1f0a;
  uStack_6 = DAT_0000_1f0c;
  uStack_4 = DAT_0000_1f0e;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 5) == '\x02') {
    DAT_0000_3824 = CONCAT11(*(undefined1 *)(iVar1 + 7),*(undefined1 *)(iVar1 + 6));
    F_F0371_delay(1000);
    DAT_0000_3828 = 0;
    DAT_0000_3826 = 0;
  }
  else {
    if (*(char *)(iVar1 + 5) != '\x04') {
      return;
    }
    F_FB2B2_memcpy((undefined2 *)CONCAT22(0x40,(undefined2 *)(DAT_0000_3828 + 0x347c)),
            (undefined2 *)CONCAT22(uVar2,(undefined2 *)(iVar1 + 6)),0x283);
    DAT_0000_3828 = DAT_0000_3828 + 0x283;
    DAT_0000_3826 = DAT_0000_3826 + 1;
    if (DAT_0000_3826 == DAT_0000_3824) {
      F_F94B5(1);
      return;
    }
    F_F0371_delay(1000);
  }
  F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_8),6);
  F_F086A(DAT_0000_3826);
  return;
}


/* ==== F_F945F f931:014f */

void __cdecl16far F_F945F(void)

{
  undefined1 in_stack_0000000b;
  undefined1 in_stack_0000000c;
  
  F_F245C_dma_setup(0,0x347c,0x40,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F2556_scsi_data_phase(0,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  F_F94B5(0);
  return;
}


/* ==== F_F94B5 f931:01a5 */

void __cdecl16far F_F94B5(undefined1 param_1)

{
  DAT_0000_507c = param_1;
  return;
}


/* ==== F_F94C7 f931:01b7 */

undefined1 __cdecl16far F_F94C7(void)

{
  return DAT_0000_507c;
}


/* ==== F_F94D8 f931:01c8 */

void __cdecl16far F_F94D8(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  char local_14 [8];
  undefined2 local_c;
  undefined2 uStack_a;
  undefined2 uStack_8;
  uint local_6;
  byte local_4;
  byte local_3;
  
  local_c = DAT_0000_1f10;
  uStack_a = DAT_0000_1f12;
  uStack_8 = DAT_0000_1f14;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 6) == '\0') {
    F_F9636(0);
    DAT_0000_382a = 0;
    F_F96AF(0);
  }
  local_3 = *(byte *)(iVar1 + 5);
  local_4 = *(byte *)(iVar1 + 6);
  local_6 = CONCAT11(*(undefined1 *)(iVar1 + 4),*(undefined1 *)(iVar1 + 3)) - 2;
  F_F0BD7_debug_puts(s_autodata_size__0000_1a60);
  F_FAF94_itoa(local_6,(char *)CONCAT22(unaff_SS,local_14));
  F_F0BD7_debug_puts((char *)CONCAT22(unaff_SS,local_14));
  F_F0BD7_debug_puts(0x401670);
  F_FAF94_itoa((uint)local_3,(char *)CONCAT22(unaff_SS,local_14));
  F_F0BD7_debug_puts((char *)CONCAT22(unaff_SS,local_14));
  F_F0BD7_debug_puts(0x401679);
  F_FAF94_itoa((uint)local_4,(char *)CONCAT22(unaff_SS,local_14));
  F_F0BD7_debug_puts((char *)CONCAT22(unaff_SS,local_14));
  F_F0B8C_debug_putc(0xd);
  F_FB2B2_memcpy((undefined2 *)(ulong)CONCAT12(0x40,DAT_0000_382a + 0x347c),
          (undefined2 *)CONCAT22(uVar2,(undefined2 *)(iVar1 + 7)),local_6);
  DAT_0000_382a = DAT_0000_382a + local_6;
  F_F96AF(DAT_0000_382a);
  if ((uint)local_3 == local_4 + 1) {
    F_F9636(1);
    F_F0BD7_debug_puts(s_auto_data_end_0000_1a7f);
    F_F0B8C_debug_putc(0xd);
  }
  else {
    F_F0371_delay(1000);
    F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_c),6);
  }
  return;
}


/* ==== F_F9636 f931:0326 */

void __cdecl16far F_F9636(undefined1 param_1)

{
  DAT_0000_507d = param_1;
  return;
}


/* ==== F_F9648 f931:0338 */

undefined1 __cdecl16far F_F9648(void)

{
  return DAT_0000_507d;
}


/* ==== F_F9659 f931:0349 */

void __cdecl16far F_F9659(void)

{
  undefined1 in_stack_0000000b;
  undefined1 in_stack_0000000c;
  
  F_F245C_dma_setup(0,0x347c,0x40,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F2556_scsi_data_phase(0,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  F_F9636(0);
  return;
}


/* ==== F_F96AF f931:039f */

void __cdecl16far F_F96AF(undefined2 param_1)

{
  DAT_0000_507e = param_1;
  return;
}


/* ==== F_F96C1 f931:03b1 */

undefined2 __cdecl16far F_F96C1(void)

{
  return DAT_0000_507e;
}


/* ==== F_F96D0 f931:03c0 */

void __cdecl16far F_F96D0(undefined2 param_1)

{
  DAT_0000_5080 = param_1;
  return;
}


/* ==== F_F96E2 f931:03d2 */

void __cdecl16far F_F96E2(undefined1 param_1)

{
  undefined2 unaff_SS;
  
  F_FB2B2_memcpy((undefined2 *)CONCAT22(0x40,(undefined2 *)(DAT_0000_5080 + 0x347c)),
          (undefined2 *)CONCAT22(unaff_SS,&param_1),2);
  DAT_0000_5080 = DAT_0000_5080 + 2;
  F_F96AF(DAT_0000_5080);
  return;
}


/* ==== F_F9715 f971:0005 */

void __cdecl16far F_F9715(undefined2 param_1)

{
  DAT_0000_5082 = param_1;
  return;
}


/* ==== F_F9727 f971:0017 */

undefined2 __cdecl16far F_F9727(void)

{
  return DAT_0000_5082;
}


/* ==== F_F9736 f971:0026 */

void __cdecl16far F_F9736(undefined2 param_1)

{
  DAT_0000_5084 = param_1;
  return;
}


/* ==== F_F9748 f971:0038 */

undefined2 __cdecl16far F_F9748(void)

{
  return DAT_0000_5084;
}


/* ==== F_F9757 f975:0007 */

void __cdecl16far F_F9757(undefined2 param_1)

{
  DAT_0000_1a8e = param_1;
  return;
}


/* ==== F_F9769 f975:0019 */

undefined2 __cdecl16far F_F9769(void)

{
  return DAT_0000_1a8e;
}


/* ==== F_F9778 f975:0028 */

void __cdecl16far F_F9778(int param_1)

{
  int iVar1;
  
  DAT_0000_508a = 1;
  DAT_0000_508c = param_1;
  if (param_1 == 5) {
    F_F5DB8_photo_text(10,0,(undefined1 *)0x0,0);
    F_F4B3B(0);
  }
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    iVar1 = F_F9769();
    if (iVar1 == 1) {
      F_FAE3A_bus_send_2((char)DAT_0000_508c);
    }
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F97D8 f975:0088 */

void __cdecl16far F_F97D8(undefined2 param_1)

{
  DAT_0000_50ba = 1;
  DAT_0000_50bc = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F97F4 f975:00a4 */

void __cdecl16far F_F97F4(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  DAT_0000_5086 = 1;
  DAT_0000_5088 = param_1;
  DAT_0000_50a4 = 0;
  F_F5DB8_photo_text(10,0,(undefined1 *)0x0,0);
  F_F5DB8_photo_text(0x14,param_1,(undefined1 *)0x0,0);
  iVar2 = F_F011E_is_5900_family();
  if (iVar2 == 1) {
    iVar2 = F_F9769();
    if (iVar2 == 1) {
      if (param_1 == 0) {
        uVar1 = 2;
      }
      else {
        uVar1 = 4;
      }
      F_FAE3A_bus_send_2(uVar1);
    }
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9861 f975:0111 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F9861(undefined2 param_1)

{
  DAT_0000_508e = 1;
  _DAT_0000_5090 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F987D f975:012d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F987D(undefined2 param_1)

{
  DAT_0000_5092 = 1;
  _DAT_0000_5094 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9899 f975:0149 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16far F_F9899(void)

{
  return _DAT_0000_5094;
}


/* ==== F_F98A8 f975:0158 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F98A8(undefined2 param_1)

{
  DAT_0000_52da = 1;
  _DAT_0000_52dc = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F98C4 f975:0174 */

void __cdecl16far F_F98C4(undefined2 param_1)

{
  DAT_0000_50be = 1;
  DAT_0000_50c0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F98E0 f975:0190 */

void __cdecl16far F_F98E0(undefined2 param_1)

{
  DAT_0000_50d2 = 1;
  DAT_0000_50d4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F98FC f975:01ac */

void __cdecl16far F_F98FC(uint param_1)

{
  int iVar1;
  
  DAT_0000_50c2 = 1;
  DAT_0000_50c4 = param_1;
  F_F5DB8_photo_text(2,param_1,(undefined1 *)0x0,0);
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_FAE3A_bus_send_2((char)param_1);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9945 f975:01f5 */

void __cdecl16far F_F9945(undefined2 param_1)

{
  DAT_0000_50c6 = 1;
  DAT_0000_50c8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9961 f975:0211 */

void __cdecl16far F_F9961(undefined2 param_1)

{
  DAT_0000_52b6 = 1;
  DAT_0000_52b8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F997D f975:022d */

void __cdecl16far F_F997D(undefined2 param_1)

{
  DAT_0000_50ca = 1;
  DAT_0000_50cc = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9999 f975:0249 */

void __cdecl16far F_F9999(undefined2 param_1)

{
  DAT_0000_50ce = 1;
  DAT_0000_50d0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F99B5 f975:0265 */

void __cdecl16far F_F99B5(undefined2 param_1)

{
  DAT_0000_523e = 1;
  DAT_0000_5240 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F99D1 f975:0281 */

void __cdecl16far F_F99D1(undefined2 param_1)

{
  DAT_0000_50d6 = 1;
  DAT_0000_50d8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F99ED f975:029d */

void __cdecl16far F_F99ED(undefined2 param_1)

{
  DAT_0000_50de = 1;
  DAT_0000_50e0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A09 f975:02b9 */

void __cdecl16far F_F9A09(undefined2 param_1)

{
  DAT_0000_50da = 1;
  DAT_0000_50dc = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A25 f975:02d5 */

void __cdecl16far F_F9A25(undefined2 param_1)

{
  DAT_0000_50e2 = 1;
  DAT_0000_50e4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A41 f975:02f1 */

void __cdecl16far F_F9A41(undefined2 param_1)

{
  DAT_0000_50e6 = 1;
  DAT_0000_50e8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A5D f975:030d */

void __cdecl16far F_F9A5D(undefined2 param_1)

{
  DAT_0000_52b2 = 1;
  DAT_0000_52b4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A79_get_emp_mode f975:0329 */

undefined2 __cdecl16far F_F9A79_get_emp_mode(void)

{
  return DAT_0000_52b4;
}


/* ==== F_F9A88 f975:0338 */

void __cdecl16far F_F9A88(uint param_1)

{
  int iVar1;
  
  DAT_0000_50ea = 1;
  DAT_0000_50ec = param_1;
  F_F5DB8_photo_text(5,param_1,(undefined1 *)0x0,0);
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_FAE6B_bus_send_4(0,(char)DAT_0000_50ec);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9AD2 f975:0382 */

void __cdecl16far F_F9AD2(undefined2 param_1)

{
  DAT_0000_50ee = 1;
  DAT_0000_50f0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9AEE f975:039e */

void __cdecl16far F_F9AEE(undefined2 param_1)

{
  DAT_0000_50f2 = 1;
  DAT_0000_50f4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9B0A f975:03ba */

void __cdecl16far F_F9B0A(uint param_1)

{
  int iVar1;
  
  DAT_0000_5106 = 1;
  DAT_0000_5108 = param_1;
  F_F5DB8_photo_text(4,param_1,(undefined1 *)0x0,0);
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_FAE6B_bus_send_4(0,(char)param_1);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9B52 f975:0402 */

void __cdecl16far F_F9B52(undefined2 param_1)

{
  DAT_0000_50f6 = 1;
  DAT_0000_50f8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9B6E f975:041e */

void __cdecl16far F_F9B6E(undefined2 param_1)

{
  DAT_0000_5102 = 1;
  DAT_0000_5104 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9B8A f975:043a */

void __cdecl16far F_F9B8A(undefined2 param_1)

{
  DAT_0000_50fe = 1;
  DAT_0000_5100 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9BA6 f975:0456 */

void __cdecl16far F_F9BA6(undefined2 param_1)

{
  DAT_0000_50fa = 1;
  DAT_0000_50fc = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9BC2 f975:0472 */

void __cdecl16far F_F9BC2(undefined2 param_1)

{
  DAT_0000_510a = 1;
  DAT_0000_510c = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9BDE f975:048e */

void __cdecl16far F_F9BDE(undefined2 param_1)

{
  DAT_0000_510e = 1;
  DAT_0000_5110 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9BFA_set_image_source f975:04aa */

void __cdecl16far F_F9BFA_set_image_source(uint param_1)

{
  int iVar1;
  
  DAT_0000_514a = 1;
  DAT_0000_514c = param_1;
  if ((param_1 == 5) || (param_1 == 6)) {
    F_F5A4D_port210_bit7('\x01');
    iVar1 = F_F011E_is_5900_family();
    if (iVar1 == 1) {
      F_FAE6B_bus_send_4(2,param_1 != 5);
    }
  }
  else {
    F_F5A4D_port210_bit7('\0');
  }
  F_F5DB8_photo_text(9,param_1,(undefined1 *)0x0,0);
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_FAE3A_bus_send_2((char)param_1 + -0x80);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9C8A f975:053a */

undefined2 __cdecl16far F_F9C8A(void)

{
  return DAT_0000_514c;
}


/* ==== F_F9C99 f975:0549 */

void __cdecl16far F_F9C99(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  DAT_0000_5112 = 1;
  DAT_0000_5114 = param_1;
  if ((byte)param_1 < 0x88) {
    uVar2 = param_1;
  }
  else {
    uVar2 = 0;
  }
  F_F5B3F_out_170_mag_code((char)uVar2);
  F_F5DB8_photo_text(3,param_1,(undefined1 *)0x0,0);
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_FAE3A_bus_send_2((byte)param_1);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9CF5 f975:05a5 */

undefined2 __cdecl16far F_F9CF5(void)

{
  return 0x40;
}


/* ==== F_F9D01 f975:05b1 */

void __cdecl16far F_F9D01(undefined2 param_1)

{
  DAT_0000_511a = 1;
  DAT_0000_511c = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D1D f975:05cd */

void __cdecl16far F_F9D1D(undefined2 param_1)

{
  DAT_0000_513a = 1;
  DAT_0000_513c = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D39 f975:05e9 */

void __cdecl16far F_F9D39(undefined2 param_1)

{
  DAT_0000_5122 = 1;
  DAT_0000_5124 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D55 f975:0605 */

void __cdecl16far F_F9D55(undefined2 param_1)

{
  DAT_0000_5126 = 1;
  DAT_0000_5128 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D71 f975:0621 */

void __cdecl16far F_F9D71(undefined2 param_1)

{
  DAT_0000_52de = 1;
  DAT_0000_52e0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D8D f975:063d */

void __cdecl16far F_F9D8D(undefined2 param_1)

{
  DAT_0000_5142 = 1;
  DAT_0000_5144 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9DA9 f975:0659 */

void __cdecl16far F_F9DA9(undefined2 param_1)

{
  DAT_0000_5146 = 1;
  DAT_0000_5148 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9DC5 f975:0675 */

void __cdecl16far F_F9DC5(undefined2 param_1)

{
  DAT_0000_52ca = 1;
  DAT_0000_52cc = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9DE1 f975:0691 */

void __cdecl16far F_F9DE1(undefined2 param_1)

{
  DAT_0000_515a = 1;
  DAT_0000_515c = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9DFD f975:06ad */

void __cdecl16far F_F9DFD(undefined2 param_1)

{
  DAT_0000_5152 = 1;
  DAT_0000_5154 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E19 f975:06c9 */

void __cdecl16far F_F9E19(undefined2 param_1)

{
  DAT_0000_516a = 1;
  DAT_0000_516c = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E35 f975:06e5 */

void __cdecl16far F_F9E35(undefined2 param_1)

{
  DAT_0000_5166 = 1;
  DAT_0000_5168 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E51 f975:0701 */

void __cdecl16far F_F9E51(undefined2 param_1)

{
  DAT_0000_5162 = 1;
  DAT_0000_5164 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E6D f975:071d */

void __cdecl16far F_F9E6D(undefined2 param_1)

{
  DAT_0000_51b6 = 1;
  DAT_0000_51b8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E89 f975:0739 */

void __cdecl16far F_F9E89(undefined2 param_1)

{
  DAT_0000_52d2 = 1;
  DAT_0000_52d4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9EA5 f975:0755 */

void __cdecl16far F_F9EA5(undefined2 param_1)

{
  DAT_0000_52d6 = 1;
  DAT_0000_52d8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9EC1 f975:0771 */

void __cdecl16far F_F9EC1(undefined2 param_1)

{
  DAT_0000_51ce = 1;
  DAT_0000_51d0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9EDD f975:078d */

void __cdecl16far F_F9EDD(undefined2 param_1)

{
  DAT_0000_523a = 1;
  DAT_0000_523c = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9EF9 f975:07a9 */

void __cdecl16far F_F9EF9(undefined2 param_1)

{
  DAT_0000_52ce = 1;
  DAT_0000_52d0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F15 f975:07c5 */

undefined2 __cdecl16far F_F9F15(void)

{
  return DAT_0000_52d0;
}


/* ==== F_F9F24 f975:07d4 */

void __cdecl16far F_F9F24(undefined2 param_1)

{
  DAT_0000_51fa = 1;
  DAT_0000_51fc = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F40 f975:07f0 */

void __cdecl16far F_F9F40(undefined2 param_1)

{
  DAT_0000_51fe = 1;
  DAT_0000_5200 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F5C f975:080c */

void __cdecl16far F_F9F5C(undefined2 param_1)

{
  DAT_0000_5202 = 1;
  DAT_0000_5204 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F78 f975:0828 */

void __cdecl16far F_F9F78(undefined2 param_1)

{
  DAT_0000_51de = 1;
  DAT_0000_51e0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F94 f975:0844 */

void __cdecl16far F_F9F94(undefined2 param_1)

{
  DAT_0000_51e2 = 1;
  DAT_0000_51e4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9FB0 f975:0860 */

void __cdecl16far F_F9FB0(undefined2 param_1)

{
  DAT_0000_51e6 = 1;
  DAT_0000_51e8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9FCC f975:087c */

void __cdecl16far F_F9FCC(undefined2 param_1)

{
  DAT_0000_51ea = 1;
  DAT_0000_51ec = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9FE8 f975:0898 */

void __cdecl16far F_F9FE8(undefined2 param_1)

{
  DAT_0000_51ee = 1;
  DAT_0000_51f0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA004 f975:08b4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA004(undefined2 param_1)

{
  DAT_0000_51f2 = 1;
  _DAT_0000_51f4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA020 f975:08d0 */

void __cdecl16far F_FA020(undefined2 param_1)

{
  DAT_0000_51f6 = 1;
  DAT_0000_51f8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA03C f975:08ec */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA03C(undefined2 param_1)

{
  DAT_0000_52be = 1;
  _DAT_0000_52c0 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA058 f975:0908 */

void __cdecl16far F_FA058(undefined2 param_1)

{
  DAT_0000_52c2 = 1;
  DAT_0000_52c4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA074 f975:0924 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA074(undefined2 param_1)

{
  DAT_0000_52c6 = 1;
  _DAT_0000_52c8 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA090 f975:0940 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16far F_FA090(void)

{
  return _DAT_0000_52c8;
}


/* ==== F_FA09F f975:094f */

void __cdecl16far F_FA09F(int param_1)

{
  undefined2 uVar1;
  
  if (param_1 == 0) {
    uVar1 = DAT_0000_5114;
  }
  else {
    uVar1 = 0;
  }
  F_F5B3F_out_170_mag_code((char)uVar1);
  DAT_0000_52e2 = 1;
  DAT_0000_52e4 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA0D1 f975:0981 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA0D1(undefined2 param_1)

{
  DAT_0000_5242 = 1;
  _DAT_0000_5244 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA0ED f975:099d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA0ED(undefined2 param_1)

{
  DAT_0000_5246 = 1;
  _DAT_0000_5248 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA109 f975:09b9 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA109(undefined2 param_1)

{
  DAT_0000_524a = 1;
  _DAT_0000_524c = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA125 f975:09d5 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA125(undefined2 param_1)

{
  DAT_0000_524e = 1;
  _DAT_0000_5250 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA141 f975:09f1 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA141(undefined2 param_1)

{
  DAT_0000_5252 = 1;
  _DAT_0000_5254 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA15D f975:0a0d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA15D(undefined2 param_1)

{
  DAT_0000_5256 = 1;
  _DAT_0000_5258 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA179 f975:0a29 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA179(undefined2 param_1)

{
  DAT_0000_525a = 1;
  _DAT_0000_525c = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA195 f975:0a45 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA195(undefined2 param_1)

{
  DAT_0000_525e = 1;
  _DAT_0000_5260 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA1B1 f975:0a61 */

void __cdecl16far F_FA1B1(undefined2 param_1)

{
  DAT_0000_526e = 1;
  DAT_0000_5270 = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA1CD fa1c:000d */

void __cdecl16far F_FA1CD(undefined2 param_1)

{
  DAT_0000_52ee = param_1;
  return;
}


/* ==== F_FA1DF fa1c:001f */

undefined2 __cdecl16far F_FA1DF(void)

{
  return DAT_0000_52ee;
}


/* ==== F_FA1EE fa1c:002e */

void __cdecl16far F_FA1EE(undefined1 param_1)

{
  DAT_0000_52f0 = param_1;
  return;
}


/* ==== F_FA200 fa1c:0040 */

undefined1 __cdecl16far F_FA200(void)

{
  return DAT_0000_52f0;
}


/* ==== F_FA20F fa1c:004f */

void __cdecl16far F_FA20F(undefined2 param_1)

{
  DAT_0000_52e6 = param_1;
  return;
}


/* ==== F_FA221 fa1c:0061 */

undefined2 __cdecl16far F_FA221(void)

{
  return DAT_0000_52e6;
}


/* ==== F_FA230 fa1c:0070 */

void __cdecl16far F_FA230(undefined2 param_1)

{
  DAT_0000_52e8 = param_1;
  return;
}


/* ==== F_FA242 fa1c:0082 */

undefined2 __cdecl16far F_FA242(void)

{
  return DAT_0000_52e8;
}


/* ==== F_FA251 fa1c:0091 */

void __cdecl16far F_FA251(undefined1 param_1)

{
  DAT_0000_52ea = param_1;
  return;
}


/* ==== F_FA263 fa1c:00a3 */

undefined1 __cdecl16far F_FA263(void)

{
  return DAT_0000_52ea;
}


/* ==== F_FA272 fa1c:00b2 */

void __cdecl16far F_FA272(undefined1 param_1)

{
  DAT_0000_52eb = param_1;
  return;
}


/* ==== F_FA284 fa1c:00c4 */

undefined1 __cdecl16far F_FA284(void)

{
  return DAT_0000_52eb;
}


/* ==== F_FA293 fa1c:00d3 */

void __cdecl16far F_FA293(void)

{
  F_F579E_port218_bit0_on();
  return;
}


/* ==== F_FA2A4_cdb_C1_photo fa1c:00e4 */

undefined2 __cdecl16far F_FA2A4_cdb_C1_photo(byte param_1)

{
  int iVar1;
  uint unaff_SS;
  char local_44;
  char local_43;
  undefined3 local_40;
  undefined2 local_4;
  
  F_F245C_dma_setup(1,(uint)&local_44,unaff_SS,(uint)param_1);
  F_F2556_scsi_data_phase(1,(uint)param_1);
  F_F25CD_scsi_run_transfer();
  local_4 = F_F5C7D_read_word_argument();
  if ((local_44 == '\0') && (local_43 == '\x01')) {
    F_FA251((char)local_40);
    F_FA272((char)((uint3)local_40 >> 8));
    goto LAB_f000_a365;
  }
  if (local_44 == '\0' && local_43 == '\0') {
    F_FA293();
    F_FA20F(1);
  }
  else {
    if ((local_44 != '\x01') || (local_43 != '\0')) goto LAB_f000_a365;
    F_FA1EE((char)local_40);
    F_FA293();
    F_FA1CD(1);
    iVar1 = F_F582E();
    if (1 < iVar1) {
      F_F56E5_set_freeze_pending(1);
      goto LAB_f000_a365;
    }
    F_F0371_delay(100);
  }
  F_F5694_frame_interrupt_on();
LAB_f000_a365:
  F_F244A_scsi_set_status(0);
  return local_4;
}


/* ==== F_FA377_bus_get_message fa37:0007 */

undefined2 __cdecl16far F_FA377_bus_get_message(undefined4 param_1)

{
  byte extraout_AH;
  int iVar1;
  undefined1 uVar3;
  uint uVar2;
  int iVar4;
  undefined2 uVar5;
  byte local_5;
  byte local_4;
  byte local_3;
  
  local_3 = 0;
  local_4 = F_FACC5_bus_is_empty();
  uVar2 = CONCAT11(extraout_AH,local_4);
  iVar4 = (int)param_1;
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  if (local_4 == 0) {
    local_4 = ((undefined1 *)&DAT_0000_52f6)[DAT_0000_537d];
    while ((local_3 < local_4 && (DAT_0000_537d != DAT_0000_537e))) {
      DAT_0000_537d = DAT_0000_537d + 1;
      if (DAT_0000_537d == 0x80) {
        DAT_0000_537d = 0;
      }
      *(undefined1 *)(iVar4 + (uint)local_3) = ((undefined1 *)&DAT_0000_52f6)[DAT_0000_537d];
      local_3 = local_3 + 1;
    }
    iVar1 = (uint)extraout_AH << 8;
    DAT_0000_537d = DAT_0000_537d + 1;
    if (DAT_0000_537d == 0x80) {
      DAT_0000_537d = 0;
    }
    local_5 = 0;
    for (local_3 = 1; uVar3 = (undefined1)((uint)iVar1 >> 8), local_3 <= local_4;
        local_3 = local_3 + 2) {
      iVar1 = CONCAT11(*(undefined1 *)(iVar4 + (uint)local_3 + -1),
                       *(undefined1 *)(iVar4 + (uint)local_3));
      *(int *)(iVar4 + (uint)local_5 * 2 + 0x40) = iVar1;
      local_5 = local_5 + 1;
    }
  }
  else {
    for (local_3 = 0; local_3 < 0x41; local_3 = local_3 + 1) {
      uVar2 = (uint)local_3;
      *(undefined1 *)(iVar4 + uVar2) = 0;
    }
    for (local_3 = 0; uVar3 = (undefined1)(uVar2 >> 8), local_3 < 0x21; local_3 = local_3 + 1) {
      uVar2 = (uint)local_3 * 2;
      *(undefined2 *)(iVar4 + uVar2 + 0x40) = 0;
    }
  }
  return CONCAT11(uVar3,local_4);
}


/* ==== F_FA488_isr_FE_bus_receive fa37:0118 */

undefined4 __cdecl16near F_FA488_isr_FE_bus_receive(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  undefined2 in_AX;
  undefined2 in_DX;
  
  uVar1 = in(0xf810);
  ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] = uVar1;
  bVar2 = in(0xf812);
  if ((bVar2 & 0x38) != 0) {
    out(0xf812,0x35);
    DAT_0000_5376 = DAT_0000_537e;
    ((undefined1 *)&DAT_0000_52f6)[DAT_0000_537e] = 0;
  }
  out(0xf800,0x26);
  DAT_0000_5378 = DAT_0000_5378 + ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376];
  if (DAT_0000_5400 != '\0') {
    DAT_0000_537b = DAT_0000_537b + '\x01';
  }
  if (((DAT_0000_5376 == DAT_0000_537e) && (DAT_0000_52f5 == 0xff)) &&
     (((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] != '\0')) {
    DAT_0000_5378 = '\0';
    DAT_0000_537b = '3';
    DAT_0000_5400 = '\x01';
    if ((((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == -6) && (DAT_0000_537c != -0xc)) {
      DAT_0000_5379 = 0;
      DAT_0000_5402 = 0;
      DAT_0000_5403 = '\0';
      if (DAT_0000_537a == ' ') {
        DAT_0000_537c = -6;
LAB_f000_a54f:
        DAT_0000_5400 = '\0';
        DAT_0000_537b = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      else if (DAT_0000_537f == '\0') {
        DAT_0000_537c = -0xb;
      }
      else {
        DAT_0000_537c = -3;
      }
    }
    else if (DAT_0000_537c == -0xd) {
      if (((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == DAT_0000_537a) {
        if (DAT_0000_5401 == DAT_0000_5404) {
          DAT_0000_537c = -4;
        }
        else {
          DAT_0000_537c = -0xf;
        }
        DAT_0000_537b = '\0';
        DAT_0000_5400 = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      else if (((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == -0xf) {
        DAT_0000_537c = -0xc;
      }
LAB_f000_a5d3:
      DAT_0000_537f = '\x01';
    }
    else if (DAT_0000_537c == -3) {
      if (((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == DAT_0000_537a) {
        if (DAT_0000_5403 != DAT_0000_537a) {
          DAT_0000_5403 = DAT_0000_537a;
          goto LAB_f000_a54f;
        }
      }
      else if (((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == -2) {
LAB_f000_a61e:
        DAT_0000_537c = -0xd;
      }
      else if (DAT_0000_5403 != DAT_0000_537a) {
        DAT_0000_5379 = ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376];
      }
    }
    else if (DAT_0000_537c == -0xb) {
      if ((((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == -5) && (DAT_0000_5402 != 0xfd)) {
        DAT_0000_5402 = 0xfb;
      }
      else if ((DAT_0000_5402 == 0xfb) &&
              (DAT_0000_5402 = 0, ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == DAT_0000_537a)) {
        DAT_0000_537b = '\0';
        DAT_0000_5400 = '\0';
        DAT_0000_5402 = 0xfd;
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      if (((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == -3) {
        DAT_0000_537c = -3;
        goto LAB_f000_a5d3;
      }
    }
    else if (DAT_0000_537c == -5) {
      if (DAT_0000_5379 == 0) {
        if (((undefined1 *)&DAT_0000_5405)[DAT_0000_5402] !=
            ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376]) {
          DAT_0000_5402 = DAT_0000_5402 - 1;
        }
      }
      else if ((uint)(byte)((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == DAT_0000_5379 + 0x20) {
        ((undefined1 *)&DAT_0000_5406)[DAT_0000_5402] =
             ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376];
        DAT_0000_5402 = DAT_0000_5402 + 1;
        ((undefined1 *)&DAT_0000_5406)[DAT_0000_5402] = 0;
      }
      DAT_0000_537b = '\0';
      DAT_0000_5400 = '\0';
    }
    else {
      if (DAT_0000_537c == -0x10) {
LAB_f000_a72d:
        DAT_0000_537c = -4;
        goto LAB_f000_a54f;
      }
      if (DAT_0000_537c == -0xc) {
        DAT_0000_52f3 = ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] + '\x01';
        DAT_0000_52f5 = ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376];
        DAT_0000_5378 = ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376];
      }
      else if (DAT_0000_537c == -0xe) {
        if ((((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] == -0xf) && (DAT_0000_5405 != -0xc)) {
          DAT_0000_5405 = -0xf;
        }
        else if (DAT_0000_5405 == -0xf) {
          DAT_0000_5405 = -0xc;
          DAT_0000_52f3 = ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] + '\x01';
        }
        else {
          if (DAT_0000_5405 != -0xc) {
            if (((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] != DAT_0000_537a) goto LAB_f000_a61e;
            if (DAT_0000_5401 != DAT_0000_5404) {
              DAT_0000_537c = -0xf;
              goto LAB_f000_a54f;
            }
            goto LAB_f000_a72d;
          }
          if (DAT_0000_52f3 == '\0') {
            DAT_0000_52f5 = 0xff;
            DAT_0000_5376 = DAT_0000_537e;
            DAT_0000_5378 = '\0';
            ((undefined1 *)&DAT_0000_52f6)[DAT_0000_537e] = 0;
            DAT_0000_5405 = '\0';
          }
          DAT_0000_52f3 = DAT_0000_52f3 + -1;
        }
      }
      else if (DAT_0000_537c == -2) {
        DAT_0000_537b = '\0';
        DAT_0000_5400 = '\0';
        DAT_0000_5379 = ((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376];
        if (((undefined1 *)&DAT_0000_52f6)[DAT_0000_5376] !=
            ((undefined1 *)&DAT_0000_5406)[DAT_0000_5402]) {
          DAT_0000_537c = -6;
          DAT_0000_5379 = 0;
          DAT_0000_5403 = '\0';
        }
      }
    }
  }
  if (DAT_0000_52f5 < 0x41) {
    if (DAT_0000_52f3 == '\0') {
      if (((DAT_0000_5378 == '\0') && (3 < DAT_0000_52f2)) && (DAT_0000_52f4 == '\0')) {
        DAT_0000_537e = DAT_0000_5376;
        DAT_0000_537c = -0xe;
      }
      else {
        DAT_0000_537b = '\0';
        DAT_0000_537c = -7;
        DAT_0000_5400 = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
        DAT_0000_52f4 = '\0';
      }
      DAT_0000_52f5 = 0xff;
      DAT_0000_5376 = DAT_0000_537e;
      DAT_0000_5378 = '\0';
      ((undefined1 *)&DAT_0000_52f6)[DAT_0000_537e] = 0;
    }
  }
  else {
    if (DAT_0000_52f5 == 0xff) goto LAB_f000_a8f9;
    if (DAT_0000_52f3 == '\0') {
      DAT_0000_52f5 = 0xff;
      DAT_0000_5376 = DAT_0000_537e;
      DAT_0000_5378 = '\0';
      ((undefined1 *)&DAT_0000_52f6)[DAT_0000_537e] = 0;
      DAT_0000_537c = -0xe;
    }
  }
  DAT_0000_52f3 = DAT_0000_52f3 + -1;
LAB_f000_a8f9:
  if (DAT_0000_52f5 < 0x41) {
    if (DAT_0000_5376 < DAT_0000_537d) {
      cVar3 = -DAT_0000_5376;
    }
    else {
      cVar3 = -0x80 - DAT_0000_5376;
    }
    DAT_0000_52f2 = DAT_0000_537d + cVar3;
    if (DAT_0000_52f2 == 0) {
      DAT_0000_52f2 = 0x7f;
    }
    if (DAT_0000_52f2 < 3) {
      DAT_0000_52f4 = '\x01';
    }
    else {
      DAT_0000_5376 = DAT_0000_5376 + 1;
      if (DAT_0000_5376 == 0x80) {
        DAT_0000_5376 = 0;
      }
    }
  }
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_FA94E_isr_F9_bus_send fa37:05de */

undefined4 __cdecl16near F_FA94E_isr_F9_bus_send(void)

{
  byte bVar1;
  undefined2 in_AX;
  undefined2 in_DX;
  undefined2 uVar2;
  byte local_3;
  
  local_3 = 0;
  bVar1 = in(0xf816);
  out(0xf816,bVar1 | 2);
  if (DAT_0000_5400 != '\0') {
    out(0x202,0);
    out(0xf812,0x35);
    DAT_0000_537b = DAT_0000_537b - 1;
    if (DAT_0000_537b == 0) {
      DAT_0000_5400 = '\0';
      if (DAT_0000_537c == -0x10) {
        DAT_0000_5401 = DAT_0000_5403;
LAB_f000_a9a1:
        DAT_0000_537c = -4;
      }
      else if (DAT_0000_537c == -2) {
        DAT_0000_537c = -6;
      }
      else if (DAT_0000_537c == -0xd) {
        DAT_0000_537f = DAT_0000_537f + 1;
        if (DAT_0000_537f < 0xb) goto LAB_f000_a9a1;
        DAT_0000_537c = -6;
        DAT_0000_537f = 1;
      }
      else if (DAT_0000_537c == -5) {
        if (DAT_0000_5379 < 0x60) {
          if (DAT_0000_5379 == 0) goto LAB_f000_a9ff;
        }
        else {
          DAT_0000_537c = -2;
          DAT_0000_5379 = 0;
          DAT_0000_537f = 1;
          DAT_0000_5402 = 0;
        }
      }
      else {
LAB_f000_a9ff:
        DAT_0000_5377 = 0xff;
        DAT_0000_537c = -6;
        DAT_0000_5379 = 0;
        DAT_0000_5402 = 0;
        DAT_0000_5403 = 0;
      }
      DAT_0000_52f5 = 0xff;
      DAT_0000_5376 = DAT_0000_537e;
      DAT_0000_5378 = '\0';
    }
LAB_f000_aca3:
    out(0xf810,local_3);
    bVar1 = in(0xf816);
    bVar1 = bVar1 & 0xfd;
    uVar2 = 0xf816;
    goto LAB_f000_acb3;
  }
  if (DAT_0000_537b == 0) {
    out(0xf812,0x31);
    DAT_0000_5405 = '\0';
    goto LAB_f000_aa3e;
  }
  if ((1 < DAT_0000_537b) && (DAT_0000_537b < 3)) {
    out(0x202,1);
    if (DAT_0000_537c == -2) {
      local_3 = ((undefined1 *)&DAT_0000_5406)[DAT_0000_5402];
      DAT_0000_5377 = ((undefined1 *)&DAT_0000_5406)[DAT_0000_5402];
      if (((undefined1 *)&DAT_0000_5406)[DAT_0000_5402] != '\0') {
        if (DAT_0000_5405 == '\0') {
          DAT_0000_537b = DAT_0000_537b - 1;
LAB_f000_aaae:
          DAT_0000_5402 = DAT_0000_5402 + 1;
        }
        goto LAB_f000_aab2;
      }
      local_3 = 0xfe;
      DAT_0000_537c = -4;
      DAT_0000_537b = 0;
      DAT_0000_537f = 1;
    }
    else if (DAT_0000_537c == -5) {
      if (DAT_0000_5405 == '\0') {
        DAT_0000_537b = DAT_0000_537b - 1;
        local_3 = 0xfb;
      }
      else {
        if (((undefined1 *)&DAT_0000_5406)[DAT_0000_5402] != '\0') {
          local_3 = ((undefined1 *)&DAT_0000_5406)[DAT_0000_5402];
          goto LAB_f000_aaae;
        }
        local_3 = DAT_0000_5379 + 0x21;
        DAT_0000_5379 = DAT_0000_5379 + 1;
        if (0x5f < DAT_0000_5379) {
          local_3 = 0xfd;
        }
      }
LAB_f000_aab2:
      DAT_0000_5405 = DAT_0000_5405 + '\x01';
    }
    else if ((DAT_0000_537c == -3) || (DAT_0000_537c == -0xb)) {
      local_3 = DAT_0000_537a;
    }
    else if (DAT_0000_537c == -6) {
      local_3 = 0xfa;
    }
    else if (DAT_0000_537c == -4) {
      local_3 = DAT_0000_5379;
    }
    else if (DAT_0000_537c == -0xf) {
      bVar1 = DAT_0000_537b - 1;
      if (DAT_0000_5405 == '\0') {
        local_3 = 0xf1;
        DAT_0000_5402 = *(char *)(DAT_0000_5401 + 0x4f80) + 2;
        DAT_0000_5403 = DAT_0000_5401;
        DAT_0000_5378 = '\0';
        DAT_0000_537b = bVar1;
      }
      else if (DAT_0000_5402 == 0) {
        local_3 = -DAT_0000_5378;
      }
      else {
        DAT_0000_5378 = DAT_0000_5378 + *(char *)(DAT_0000_5403 + 0x4f80);
        local_3 = *(byte *)(DAT_0000_5403 + 0x4f80);
        DAT_0000_5403 = DAT_0000_5403 + 1;
        DAT_0000_537b = bVar1;
        if (0x7f < DAT_0000_5403) {
          DAT_0000_5403 = 0;
        }
      }
      DAT_0000_5405 = DAT_0000_5405 + '\x01';
      DAT_0000_5402 = DAT_0000_5402 - 1;
    }
    else if (DAT_0000_537c == -7) {
      local_3 = 0xf9;
    }
LAB_f000_aa3e:
    DAT_0000_537b = DAT_0000_537b + 1;
    goto LAB_f000_aca3;
  }
  DAT_0000_537b = DAT_0000_537b + 1;
  if (DAT_0000_537b < 5) goto LAB_f000_aca3;
  out(0x202,0);
  if (DAT_0000_537c == -6) {
    if (DAT_0000_537a == 0x20) {
      DAT_0000_537b = 0;
      DAT_0000_5400 = '\0';
      if (DAT_0000_537f == 0) {
        DAT_0000_537c = -5;
        DAT_0000_5402 = 1;
      }
      else {
        DAT_0000_537f = DAT_0000_537f + 1;
        if (DAT_0000_537f < 0xb) {
          DAT_0000_537c = -2;
          DAT_0000_5402 = 0;
        }
        else {
          DAT_0000_537f = 0;
        }
      }
    }
    else {
      DAT_0000_5400 = '\x01';
      DAT_0000_537b = 0x65;
    }
    DAT_0000_5379 = 0;
LAB_f000_ac31:
    bVar1 = in(0xf816);
    bVar1 = bVar1 & 0xfd;
    uVar2 = 0xf816;
  }
  else {
    if (DAT_0000_537c == -5) {
      DAT_0000_537b = 0xb;
LAB_f000_ac48:
      DAT_0000_5400 = '\x01';
      goto LAB_f000_ac31;
    }
    if (DAT_0000_537c == -2) {
      DAT_0000_537b = 0x33;
      goto LAB_f000_ac48;
    }
    if (DAT_0000_537c == -4) {
      DAT_0000_537c = -0xd;
      DAT_0000_5400 = '\x01';
      DAT_0000_537b = 0xb;
      goto LAB_f000_ac31;
    }
    if (DAT_0000_537c == -0xf) {
      DAT_0000_537b = 0xb;
      DAT_0000_537c = -0x10;
      goto LAB_f000_ac48;
    }
    if (DAT_0000_537c == -7) {
      DAT_0000_537c = -0xd;
    }
    bVar1 = 0x35;
    uVar2 = 0xf812;
  }
  out(uVar2,bVar1);
  bVar1 = 0;
  uVar2 = 0xf810;
LAB_f000_acb3:
  out(uVar2,bVar1);
  out(0xf800,0x26);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_FACC5_bus_is_empty facc:0005 */

undefined1 __cdecl16far F_FACC5_bus_is_empty(void)

{
  undefined1 local_3;
  
  local_3 = 0xff;
  if (DAT_0000_537d != DAT_0000_537e) {
    local_3 = 0;
  }
  return local_3;
}


/* ==== F_FACE9_bus_send_8 face:0009 */

void __cdecl16far
F_FACE9_bus_send_8(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  undefined2 unaff_SS;
  undefined1 local_a;
  undefined1 local_9;
  undefined1 local_7;
  undefined1 local_5;
  undefined1 local_3;
  
  local_9 = param_1;
  local_7 = param_2;
  local_5 = param_3;
  local_3 = param_4;
  F_FAD3E_bus_queue(8,(undefined1 *)CONCAT22(unaff_SS,&local_a));
  return;
}


/* ==== F_FAD3E_bus_queue fad3:000e */

undefined2 __cdecl16far F_FAD3E_bus_queue(byte param_1,undefined4 param_2)

{
  char cVar1;
  byte bVar2;
  undefined1 extraout_AH;
  undefined1 uVar3;
  byte local_5;
  byte local_4;
  undefined1 local_3;
  
  local_3 = 0xff;
  if (DAT_0000_537e < DAT_0000_537d) {
    cVar1 = -DAT_0000_537e;
  }
  else {
    cVar1 = -0x80 - DAT_0000_537e;
  }
  local_4 = DAT_0000_537d + cVar1;
  uVar3 = 0;
  if (local_4 == 0) {
    local_4 = 0x7f;
  }
  if (local_4 < 3) {
    local_3 = 0x80;
  }
  else {
    bVar2 = F_FADF1_bus_queue_room();
    uVar3 = extraout_AH;
    if (param_1 <= bVar2) {
      local_4 = DAT_0000_5404;
      *(byte *)(DAT_0000_5404 + 0x4f80) = param_1;
      for (local_5 = 0; local_5 < param_1; local_5 = local_5 + 1) {
        local_4 = local_4 + 1;
        if (local_4 == 0x80) {
          local_4 = 0;
        }
        uVar3 = 0;
        *(undefined1 *)(local_4 + 0x4f80) = *(undefined1 *)((int)param_2 + (uint)local_5);
      }
      local_4 = local_4 + 1;
      if (local_4 == 0x80) {
        local_4 = 0;
      }
      local_3 = 0;
      DAT_0000_5404 = local_4;
    }
  }
  return CONCAT11(uVar3,local_3);
}


/* ==== F_FADF1_bus_queue_room fadf:0001 */

char __cdecl16far F_FADF1_bus_queue_room(void)

{
  char cVar1;
  byte local_3;
  
  if (DAT_0000_5404 < DAT_0000_5401) {
    cVar1 = -DAT_0000_5404;
  }
  else {
    cVar1 = -0x80 - DAT_0000_5404;
  }
  local_3 = DAT_0000_5401 + cVar1;
  if (local_3 == 0) {
    local_3 = 0x80;
  }
  if (local_3 < 2) {
    local_3 = '\0';
  }
  else {
    local_3 = local_3 - 2;
  }
  return local_3;
}


/* ==== F_FAE3A_bus_send_2 fae3:000a */

void __cdecl16far F_FAE3A_bus_send_2(undefined1 param_1)

{
  undefined2 unaff_SS;
  undefined1 local_6;
  undefined1 local_5;
  
  local_5 = param_1;
  F_FAD3E_bus_queue(2,(undefined1 *)CONCAT22(unaff_SS,&local_6));
  return;
}


/* ==== F_FAE6B_bus_send_4 fae6:000b */

void __cdecl16far F_FAE6B_bus_send_4(undefined1 param_1,undefined1 param_2)

{
  undefined2 unaff_SS;
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_5;
  
  local_7 = param_1;
  local_5 = param_2;
  F_FAD3E_bus_queue(4,(undefined1 *)CONCAT22(unaff_SS,&local_8));
  return;
}


/* ==== F_FAEA8_bus_init faea:0008 */

byte __cdecl16far F_FAEA8_bus_init(char param_1)

{
  byte bVar1;
  
  DAT_0000_537a = param_1;
  DAT_0000_5379 = 1;
  out(0xffe9,0x40);
  DAT_0000_5376 = 0;
  DAT_0000_5403 = 0;
  DAT_0000_537d = 0;
  DAT_0000_537e = 0;
  DAT_0000_5401 = 0;
  DAT_0000_5404 = 0;
  DAT_0000_52f5 = 0xff;
  in(0xf810);
  DAT_0000_537c = 0xfa;
  DAT_0000_5400 = param_1 != ' ';
  if (DAT_0000_5400) {
    out(0x202,0);
  }
  else {
    out(0x202,1);
  }
  DAT_0000_537b = DAT_0000_5400;
  out(0xf814,0x4e);
  out(0xf812,0x35);
  uRam000003e4 = 0xe;
  uRam000003e6 = 0xfa94;
  uRam000003f8 = 8;
  uRam000003fa = 0xfa48;
  bVar1 = in(0xf816);
  out(0xf816,bVar1 & 0xfd);
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0xbf);
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0xfd);
  return bVar1 & 0xfd;
}


/* ==== F_FAF75_memset faf7:0005 */

undefined2 * __cdecl16far F_FAF75_memset(undefined2 *param_1,undefined1 param_2,uint param_3)

{
  undefined2 *puVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined2 uVar4;
  
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  puVar3 = (undefined2 *)param_1;
  for (uVar2 = param_3 >> 1; uVar2 != 0; uVar2 = uVar2 - 1) {
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar1 = CONCAT11(param_2,param_2);
  }
  if ((param_3 & 1) != 0) {
    *(undefined1 *)puVar3 = param_2;
  }
  return (undefined2 *)param_1;
}


/* ==== F_FAF94_itoa faf7:0024 */

char * __cdecl16far F_FAF94_itoa(uint param_1,char *param_2)

{
  int iVar1;
  uint unaff_DI;
  char *pcVar2;
  char *pcVar3;
  undefined2 uVar4;
  
  uVar4 = (undefined2)((ulong)param_2 >> 0x10);
  pcVar2 = (char *)param_2;
  iVar1 = 1;
  pcVar3 = pcVar2;
  if (param_1 != 0) {
    if ((int)param_1 < 0) {
      param_1 = -param_1;
      *param_2 = '-';
      pcVar3 = pcVar2 + 1;
    }
    for (; 9 < param_1; param_1 = param_1 / 10) {
      unaff_DI = param_1 % 10;
      iVar1 = iVar1 + 1;
    }
  }
  while( true ) {
    *pcVar3 = (char)param_1 + '0';
    iVar1 = iVar1 + -1;
    if (iVar1 == 0) break;
    param_1 = unaff_DI;
    pcVar3 = pcVar3 + 1;
  }
  pcVar3[1] = '\0';
  return pcVar3 + (1 - (int)pcVar2);
}


/* ==== F_FAFCF_strcpy faf7:005f */

char * __cdecl16far F_FAFCF_strcpy(char *param_1,char *param_2)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  uint uVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  
  uVar8 = (undefined2)((ulong)param_2 >> 0x10);
  pcVar6 = (char *)param_2;
  uVar4 = 0xffff;
  pcVar7 = pcVar6;
  do {
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    pcVar1 = pcVar7;
    pcVar7 = pcVar7 + 1;
  } while (*pcVar1 != '\0');
  uVar9 = (undefined2)((ulong)param_1 >> 0x10);
  pcVar7 = (char *)param_1;
  pcVar3 = pcVar7;
  for (uVar5 = ~uVar4 >> 1; uVar5 != 0; uVar5 = uVar5 - 1) {
    pcVar2 = pcVar7;
    pcVar7 = pcVar7 + 2;
    pcVar1 = pcVar6;
    pcVar6 = pcVar6 + 2;
    *(undefined2 *)pcVar2 = *(undefined2 *)pcVar1;
  }
  if ((~uVar4 & 1) != 0) {
    *pcVar7 = *pcVar6;
  }
  return pcVar3;
}


/* ==== F_FAFFB_lmul faf7:008b */

undefined4 __stdcall16far F_FAFFB_lmul(uint param_1,int param_2)

{
  uint in_AX;
  int in_DX;
  
  return CONCAT22((int)((ulong)in_AX * (ulong)param_1 >> 0x10) + in_DX * param_1 + in_AX * param_2,
                  (int)((ulong)in_AX * (ulong)param_1));
}


/* ==== F_FB01B faf7:00ab */

void __cdecl16far F_FB01B(void)

{
  uint uVar1;
  uint in_AX;
  int in_DX;
  uint *in_BX;
  undefined2 unaff_SS;
  
  uVar1 = *in_BX;
  in_BX[1] = (int)((ulong)in_AX * (ulong)uVar1 >> 0x10) + in_DX * *in_BX + in_AX * in_BX[1];
  *in_BX = (uint)((ulong)in_AX * (ulong)uVar1);
  return;
}


/* ==== F_FB041_ldiv faf7:00d1 */

uint __stdcall16far F_FB041_ldiv(uint param_1,int param_2)

{
  uint in_AX;
  uint uVar1;
  int in_DX;
  uint uVar2;
  bool bVar3;
  bool bVar4;
  ulong uVar5;
  
  bVar4 = in_DX < 0;
  if (bVar4) {
    bVar3 = in_AX != 0;
    in_AX = -in_AX;
    in_DX = -(uint)bVar3 - in_DX;
  }
  uVar2 = (uint)bVar4;
  if (param_2 < 0) {
    bVar4 = param_1 != 0;
    param_1 = -param_1;
    param_2 = -(uint)bVar4 - param_2;
    uVar2 = uVar2 - 1;
  }
  if (in_DX == 0) {
    if (param_2 == 0) {
      uVar1 = in_AX / param_1;
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar5 = F_FB23B();
    uVar1 = (uint)uVar5;
  }
  if (uVar2 != 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}


/* ==== F_FB08B faf7:011b */

void __stdcall16far F_FB08B(void)

{
  int in_AX;
  int in_DX;
  
  if (in_DX < 0) {
    in_DX = -(uint)(in_AX != 0) - in_DX;
  }
  if (in_DX != 0) {
    F_FB23B();
  }
  return;
}


/* ==== F_FB0D6 faf7:0166 */

uint __stdcall16far F_FB0D6(uint param_1,int param_2)

{
  uint in_AX;
  uint uVar1;
  int in_DX;
  ulong uVar2;
  
  if (in_DX == 0) {
    if (param_2 == 0) {
      uVar1 = in_AX / param_1;
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar2 = F_FB23B();
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}


/* ==== F_FB0FC faf7:018c */

void __stdcall16far F_FB0FC(undefined2 param_1,int param_2)

{
  int in_DX;
  
  if ((in_DX != 0) || (param_2 == 0)) {
    F_FB23B();
  }
  return;
}


/* ==== F_FB23B faf7:02cb */

ulong __cdecl16near F_FB23B(void)

{
  uint uVar1;
  ulong uVar2;
  uint in_AX;
  int iVar3;
  uint in_CX;
  int iVar4;
  uint in_DX;
  int iVar5;
  uint uVar6;
  uint unaff_DI;
  uint uVar7;
  bool bVar8;
  
  iVar5 = 0;
  if (unaff_DI == 0) {
    return CONCAT22(in_DX / in_CX,
                    (int)(((ulong)in_DX % (ulong)in_CX << 0x10 | (ulong)in_AX) / (ulong)in_CX));
  }
  iVar4 = 0x10;
  do {
    iVar3 = in_AX * 2;
    uVar2 = (ulong)CONCAT12((int)in_AX < 0,in_DX) << 1;
    uVar7 = (uint)uVar2 | (uint)((int)in_AX < 0);
    uVar6 = iVar5 << 1 | (uint)((uVar2 & 0x10000) != 0);
    in_DX = uVar7 - in_CX;
    uVar7 = (uint)(uVar7 < in_CX);
    uVar1 = uVar6 - unaff_DI;
    iVar5 = uVar1 - uVar7;
    if (uVar6 < unaff_DI || uVar1 < uVar7) {
      bVar8 = CARRY2(in_DX,in_CX);
      in_DX = in_DX + in_CX;
      iVar5 = iVar5 + unaff_DI + (uint)bVar8;
      iVar3 = iVar3 + -1;
    }
    in_AX = iVar3 + 1;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  return (ulong)in_AX;
}


/* ==== F_FB26F_strlen faf7:02ff */

int __cdecl16far F_FB26F_strlen(char *param_1)

{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  
  pcVar3 = (char *)param_1;
  iVar2 = -1;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (*pcVar1 != '\0');
  return -2 - iVar2;
}


/* ==== F_FB284 faf7:0314 */

undefined2 __cdecl16far F_FB284(char *param_1,char *param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char cVar4;
  undefined2 uVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  undefined2 uVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  
  uVar9 = (undefined2)((ulong)param_2 >> 0x10);
  pcVar8 = (char *)param_2;
  uVar5 = 0;
  iVar6 = param_3;
  pcVar7 = pcVar8;
  do {
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar2 = pcVar7;
    pcVar7 = pcVar7 + 1;
  } while (*pcVar2 != '\0');
  bVar12 = SBORROW2(param_3,iVar6);
  iVar6 = param_3 - iVar6;
  bVar11 = iVar6 < 0;
  bVar10 = iVar6 == 0;
  pcVar7 = (char *)param_1;
  do {
    if (iVar6 == 0) break;
    iVar6 = iVar6 + -1;
    pcVar3 = pcVar8;
    pcVar8 = pcVar8 + 1;
    pcVar2 = pcVar7;
    pcVar7 = pcVar7 + 1;
    cVar4 = *pcVar3;
    cVar1 = *pcVar2;
    bVar12 = SBORROW1(cVar1,cVar4);
    bVar11 = (char)(cVar1 - cVar4) < '\0';
    bVar10 = cVar1 == cVar4;
  } while (bVar10);
  if (!bVar10) {
    if (bVar12 == bVar11) {
      return 1;
    }
    uVar5 = 0xffff;
  }
  return uVar5;
}


/* ==== F_FB2B2_memcpy faf7:0342 */

undefined2 * __cdecl16far F_FB2B2_memcpy(undefined2 *param_1,undefined2 *param_2,uint param_3)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  uint uVar4;
  undefined2 *puVar5;
  undefined2 *puVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  
  uVar7 = (undefined2)((ulong)param_1 >> 0x10);
  puVar6 = (undefined2 *)param_1;
  puVar3 = puVar6;
  uVar8 = (undefined2)((ulong)param_2 >> 0x10);
  puVar5 = (undefined2 *)param_2;
  for (uVar4 = param_3 >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
    puVar2 = puVar6;
    puVar6 = puVar6 + 1;
    puVar1 = puVar5;
    puVar5 = puVar5 + 1;
    *puVar2 = *puVar1;
  }
  if ((param_3 & 1) != 0) {
    *(undefined1 *)puVar6 = *(undefined1 *)puVar5;
  }
  return puVar3;
}


/* ==== F_FB2D1 faf7:0361 */

void __cdecl16near F_FB2D1(void)

{
  F_FB3E4();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* ==== F_FB2DC_start faf7:036c */

/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */
/* WARNING: This function may have set the stack pointer */

void __cdecl16far F_FB2DC_start(void)

{
  undefined2 *puVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined2 uVar4;
  char *pcVar5;
  uint uVar6;
  undefined1 *puVar7;
  undefined2 *puVar8;
  undefined2 uVar9;
  
  DAT_0000_661e = 0xfaf7;
  uVar9 = 0xfbd1;
  DAT_0000_661c = 0xb2ee;
  F_FBD1A_copy_initial_data();
  DAT_0000_1a94 = 0;
  DAT_0000_1aa6 = (undefined1 *)0x5220;
  DAT_0000_1aa4 = 0x1000;
  puVar8 = (undefined2 *)0x6;
  for (iVar3 = 0x1b81; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar1 = puVar8;
    puVar8 = puVar8 + 1;
    *puVar1 = 0;
  }
  DAT_0000_661e = 0xb31f;
  F_FB3A5();
  if ((DAT_0000_1aa4 & 0xfffe) < 0x40) {
    pcVar5 = (char *)s_Invalid_stack_size_0000_1aae;
    uVar4 = 0x15;
    puVar8 = (undefined2 *)(undefined1 *)0x6220;
  }
  else {
    puVar8 = (undefined2 *)&DAT_0000_661e;
    DAT_0000_661e = 0;
    DAT_0000_1a98 = 0x662;
    DAT_0000_1a96 = 0;
    uVar6 = DAT_0000_1aac - 0x661;
    if (DAT_0000_1aac + 1U < 0x662 || uVar6 == 0) {
      pcVar5 = (char *)s_Insufficient_memory_0000_1ac3;
      uVar4 = 0x16;
    }
    else {
      uVar4 = 4;
      DAT_0000_1a9a = uVar6 * 0x10;
      DAT_0000_1a9c = uVar6 >> 0xc;
      pcVar5 = (char *)0x0;
      DAT_0000_661e = 0xfbd1;
      DAT_0000_661c = 0xb378;
      DAT_0000_661e = F_FB4F4_call_main();
      DAT_0000_661c = 0xfb4f;
      uVar9 = 0xfb57;
      DAT_0000_661a = 0xb37e;
      F_FB574();
      puVar8 = (undefined2 *)&DAT_0000_661e;
    }
  }
  while( true ) {
    *(undefined2 *)((int)puVar8 + -2) = 1;
    *(undefined2 *)((int)puVar8 + -4) = uVar4;
    *(undefined2 *)((int)puVar8 + -6) = 0x40;
    *(undefined2 *)((int)puVar8 + -8) = pcVar5;
    *(undefined2 *)((int)puVar8 + -10) = uVar9;
    uVar9 = 0xfc28;
    *(undefined2 *)((int)puVar8 + -0xc) = 0xb38a;
    puVar2 = (undefined1 *)
             F_FC282((undefined1 *)*(undefined2 *)((int)puVar8 + -8),
                     *(undefined2 *)((int)puVar8 + -6),*(int *)((int)puVar8 + -4),
                     *(int *)((int)puVar8 + -2));
    uVar4 = *(undefined2 *)((int)puVar8 + -8);
    puVar7 = (undefined1 *)((int)puVar8 + (-4 - (int)puVar2));
    if ((puVar2 <= (undefined1 *)((int)puVar8 + -4)) && (DAT_0000_1aa6 <= puVar7)) break;
    pcVar5 = (char *)s_____STACK_OVERFLOW_____0000_1ad9;
    uVar4 = 0x19;
    puVar8 = (undefined2 *)((int)puVar8 + -4);
  }
  *(undefined2 *)(puVar7 + -2) = *(undefined2 *)((int)puVar8 + -6);
  *(undefined2 *)(puVar7 + -4) = uVar4;
  return;
}


/* ==== F_FB3A5 faf7:0435 */

/* WARNING: Removing unreachable block (ram,0x000fb3af) */
/* WARNING: Removing unreachable block (ram,0x000fb3b5) */
/* WARNING: Removing unreachable block (ram,0x000fb3c4) */
/* WARNING: Removing unreachable block (ram,0x000fb3bb) */
/* WARNING: Removing unreachable block (ram,0x000fb3ce) */
/* WARNING: Removing unreachable block (ram,0x000fb3d0) */
/* WARNING: Removing unreachable block (ram,0x000fb3d2) */
/* WARNING: Removing unreachable block (ram,0x000fb3d7) */

void __cdecl16near F_FB3A5(void)

{
  return;
}


/* ==== F_FB3E4 faf7:0474 */

void __cdecl16far F_FB3E4(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  bool bVar4;
  
  iVar2 = 4;
  bVar4 = true;
  piVar3 = (int *)0x0;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    piVar1 = piVar3;
    piVar3 = piVar3 + 1;
    bVar4 = *piVar1 == 0;
  } while (bVar4);
  if (!bVar4) {
    F_FC282((char *)s_Warning__memory_at_addr_0_modifi_0000_1af4,0x40,0x43,0);
  }
  return;
}


/* ==== F_FB406 faf7:0496 */

void __cdecl16far
F_FB406(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 *param_4,uint param_5)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  uint uVar3;
  
  for (uVar3 = param_5 >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
    puVar2 = param_4;
    param_4 = param_4 + 1;
    puVar1 = param_2;
    param_2 = param_2 + 1;
    *puVar2 = *puVar1;
  }
  if ((param_5 & 1) != 0) {
    *(undefined1 *)param_4 = *(undefined1 *)param_2;
  }
  return;
}


/* ==== F_FB427 faf7:04b7 */

undefined2 __cdecl16far F_FB427(void)

{
  return 3;
}


/* ==== F_FB42F faf7:04bf */

undefined2 __cdecl16far F_FB42F(void)

{
  return 0;
}


/* ==== F_FB43A faf7:04ca */

void __cdecl16near F_FB43A(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* ==== F_FB440_strncpy faf7:04d0 */

char * __cdecl16far F_FB440_strncpy(char *param_1,char *param_2,uint param_3)

{
  char *pcVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  
  uVar7 = (undefined2)((ulong)param_2 >> 0x10);
  pcVar5 = (char *)param_2;
  uVar3 = param_3;
  pcVar6 = pcVar5;
  do {
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    pcVar1 = pcVar6;
    pcVar6 = pcVar6 + 1;
  } while (*pcVar1 != '\0');
  uVar8 = (undefined2)((ulong)param_1 >> 0x10);
  pcVar6 = (char *)param_1;
  for (uVar4 = param_3 - uVar3 >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
    pcVar2 = pcVar6;
    pcVar6 = pcVar6 + 2;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 2;
    *(undefined2 *)pcVar2 = *(undefined2 *)pcVar1;
  }
  if ((param_3 - uVar3 & 1) != 0) {
    pcVar1 = pcVar6;
    pcVar6 = pcVar6 + 1;
    *pcVar1 = *pcVar5;
  }
  for (uVar4 = uVar3 >> 1; uVar4 != 0; uVar4 = uVar4 - 1) {
    pcVar1 = pcVar6;
    pcVar6 = pcVar6 + 2;
    pcVar1[0] = '\0';
    pcVar1[1] = '\0';
  }
  if ((uVar3 & 1) != 0) {
    *pcVar6 = '\0';
  }
  return (char *)param_1;
}


/* ==== F_FB49B faf7:052b */

void __cdecl16far F_FB49B(void)

{
  F_FC282((undefined1 *)0x8,0xfaf7,0x22,1);
  F_FB4DB();
  return;
}


/* ==== F_FB4DB fb4b:002b */

void __cdecl16far F_FB4DB(void)

{
  F_FC282((undefined1 *)0x8,0xfb4b,0x22,1);
  return;
}


/* ==== F_FB4F4_call_main fb4f:0004 */

void __cdecl16far F_FB4F4_call_main(void)

{
  DAT_0000_55c0 = 1;
  DAT_0000_55c2 = 0;
  DAT_0000_55f0 = (undefined2 *)&DAT_0000_55f0;
  DAT_0000_55f2 = 0x40;
  DAT_0000_55f6 = (undefined2 *)&DAT_0000_55f0;
  DAT_0000_55f8 = 0x40;
  DAT_0000_54d5 = 0;
  DAT_0000_54d4 = 5;
  DAT_0000_54e1 = 1;
  DAT_0000_54e0 = 6;
  DAT_0000_54ed = 2;
  DAT_0000_54ec = 6;
  DAT_0000_54f9 = 3;
  DAT_0000_54f8 = 7;
  DAT_0000_5505 = 4;
  DAT_0000_5504 = 6;
  DAT_0000_5428 = 0;
  DAT_0000_542a = 0;
  F_F0175_main();
  F_FB574();
  return;
}


/* ==== F_FB574 fb57:0004 */

void __cdecl16far F_FB574(void)

{
  int iVar1;
  undefined2 *puVar2;
  
  F_FBCFB();
  iVar1 = 0;
  puVar2 = (undefined2 *)0x50ca;
  do {
    if ((*(byte *)(puVar2 + 5) & 3) != 0) {
      F_FB5AC((undefined2 *)CONCAT22(0x40,puVar2));
    }
    puVar2 = puVar2 + 6;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x14);
  F_FB2D1();
  return;
}


/* ==== F_FB5AC fb5a:000c */

undefined2 __cdecl16far F_FB5AC(undefined2 *param_1)

{
  int iVar1;
  undefined2 *puVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  uVar3 = 0;
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  puVar2 = (undefined2 *)param_1;
  if ((*(byte *)(puVar2 + 5) & 3) == 0) {
    uVar3 = 0xffff;
  }
  else {
    if ((*(byte *)(puVar2 + 5) & 2) != 0) {
      uVar3 = F_FBC24(param_1);
    }
    if ((*(byte *)(puVar2 + 5) & 8) != 0) {
      F_FB82D(puVar2[3],puVar2[4]);
      *(byte *)(puVar2 + 5) = *(byte *)(puVar2 + 5) & 0xf7;
    }
    iVar1 = F_FB646();
    if (iVar1 == -1) {
      uVar3 = 0xffff;
    }
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[2] = 0;
    *param_1 = 0;
    puVar2[1] = 0;
    *(undefined1 *)(puVar2 + 5) = 0;
  }
  return uVar3;
}


/* ==== F_FB646 fb64:0006 */

undefined2 __cdecl16far F_FB646(void)

{
  return 0;
}


/* ==== F_FB64A fb64:000a */

int __cdecl16far F_FB64A(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = 0xc;
  uVar2 = param_1;
  do {
    uVar1 = param_2 & 1;
    param_2 = param_2 >> 1;
    uVar2 = (uint)(CONCAT12(uVar1 != 0,uVar2) >> 1);
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return (uVar2 & 0xfff0) + param_1;
}


/* ==== F_FB66A fb64:002a */

uint __cdecl16far F_FB66A(uint param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_1 & 0xfff0;
  iVar2 = 0xc;
  do {
    uVar1 = uVar1 << 1;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  return uVar1 | param_1 & 0xf;
}


/* ==== F_FB694 fb64:0054 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __cdecl16far F_FB694(uint param_1)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  undefined2 uVar11;
  long lVar12;
  uint *local_a;
  undefined4 local_6;
  
  if ((param_1 != 0) && (param_1 < 0xffea)) {
    uVar3 = (param_1 + 5) / 6;
    uVar4 = uVar3 + 1;
    uVar11 = (undefined2)((ulong)_DAT_0000_55f6 >> 0x10);
    puVar10 = (uint *)_DAT_0000_55f6;
    local_a = _DAT_0000_55f6;
    if (DAT_0000_55fa == '\0') {
      do {
        puVar1 = (uint *)*puVar10;
        uVar8 = puVar10[1];
        local_6 = (uint *)CONCAT22(uVar8,puVar1);
        if (uVar4 <= puVar1[2]) {
          uVar11 = (undefined2)((ulong)local_a >> 0x10);
          if (uVar3 + 3 < puVar1[2]) {
            lVar12 = (ulong)uVar4 * 6;
            uVar3 = F_FB64A((uint)puVar1,uVar8);
            uVar3 = F_FB66A(uVar3);
            *local_a = uVar3 + (int)lVar12;
            ((uint *)local_a)[1] = (uint)((ulong)lVar12 >> 0x10);
            *(int *)((int)*(undefined4 *)local_a + 4) = puVar1[2] - uVar4;
            uVar3 = puVar1[1];
            puVar2 = *(uint **)local_a;
            *puVar2 = *local_6;
            ((uint *)puVar2)[1] = uVar3;
            puVar1[2] = uVar4;
          }
          else {
            uVar3 = puVar1[1];
            *local_a = *local_6;
            ((uint *)local_a)[1] = uVar3;
          }
          _DAT_0000_55f6 = local_a;
          uVar3 = F_FB64A((uint)puVar1,uVar8);
          uVar3 = F_FB66A(uVar3);
          return uVar3 + 6;
        }
        iVar5 = F_FB64A((uint)puVar1,uVar8);
        uVar7 = uVar8;
        iVar6 = F_FB64A((uint)DAT_0000_55f6,DAT_0000_55f8);
        if ((uVar7 == uVar8) && (iVar5 == iVar6)) {
          uVar8 = 0x80;
          if (0x7f < uVar4) {
            uVar8 = uVar4;
          }
          uVar9 = (uint)((ulong)uVar8 * 6 >> 0x10);
          uVar7 = F_FBBA4((uint)((ulong)uVar8 * 6));
          if ((uVar9 == 0xffff) && (uVar7 == 0xffff)) {
            return 0;
          }
          *(uint *)(uVar7 + 4) = uVar8;
          uVar8 = F_FB64A(uVar7,uVar9);
          uVar8 = F_FB66A(uVar8);
          F_FB82D(uVar8 + 6,uVar9);
          local_6 = _DAT_0000_55f6;
        }
        uVar11 = (undefined2)((ulong)local_6 >> 0x10);
        local_a = local_6;
        puVar10 = (uint *)local_6;
      } while( true );
    }
  }
  return 0;
}


/* ==== F_FB82D fb64:01ed */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FB82D(uint param_1,uint param_2)

{
  uint uVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int in_DX;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint *puVar12;
  uint uVar13;
  long lVar14;
  undefined4 local_a;
  undefined4 local_6;
  
  if (param_2 == 0 && param_1 == 0) {
    return;
  }
  uVar1 = F_FB64A(param_1,param_2);
  uVar9 = in_DX - (uint)(uVar1 < 6);
  puVar2 = (uint *)F_FB66A(uVar1 - 6);
  local_6 = (uint *)CONCAT22(uVar9,puVar2);
  local_a = _DAT_0000_55f6;
  uVar1 = uVar9;
  do {
    uVar3 = F_FB64A((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar4 = F_FB64A((uint)(uint *)local_a,local_a._2_2_);
    if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
      uVar3 = F_FB64A((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_FB64A(*local_a,((uint *)local_a)[1]);
      if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_b963;
    }
    uVar3 = F_FB64A((uint)(uint *)local_a,local_a._2_2_);
    uVar13 = uVar1;
    uVar4 = F_FB64A(*local_a,((uint *)local_a)[1]);
    if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
      uVar3 = F_FB64A((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_FB64A((uint)(uint *)local_a,local_a._2_2_);
      if ((uVar1 < uVar13) || ((uVar13 == uVar1 && (uVar4 <= uVar3)))) {
LAB_f000_b963:
        lVar14 = (ulong)puVar2[2] * 6;
        uVar1 = F_FB64A((uint)puVar2,uVar9);
        uVar3 = F_FB66A(uVar1);
        uVar10 = (uint)((ulong)lVar14 >> 0x10);
        uVar3 = uVar3 + (int)lVar14;
        lVar14 = (ulong)((uint *)local_a)[2] * 6;
        uVar1 = F_FB64A((uint)(uint *)local_a,local_a._2_2_);
        uVar4 = F_FB66A(uVar1);
        uVar11 = (uint)((ulong)lVar14 >> 0x10);
        uVar4 = uVar4 + (int)lVar14;
        uVar1 = uVar11;
        uVar5 = F_FB64A((uint)puVar2,uVar9);
        uVar13 = uVar1;
        uVar6 = F_FB64A(uVar4,uVar11);
        if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
          uVar5 = F_FB64A(uVar3,uVar10);
          uVar13 = uVar1;
          uVar6 = F_FB64A(uVar4,uVar11);
          if (uVar1 < uVar13) {
            DAT_0000_55fa = 1;
            return;
          }
          if ((uVar13 == uVar1) && (uVar6 < uVar5)) {
            DAT_0000_55fa = 1;
            return;
          }
        }
        uVar5 = F_FB64A((uint)puVar2,uVar9);
        uVar13 = uVar1;
        uVar6 = F_FB64A(*local_a,((uint *)local_a)[1]);
        if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
          uVar5 = F_FB64A(uVar3,uVar10);
          uVar13 = uVar1;
          uVar6 = F_FB64A(*local_a,((uint *)local_a)[1]);
          if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 < uVar5)))) {
            DAT_0000_55fa = 1;
            return;
          }
        }
        iVar7 = F_FB64A((uint)puVar2,uVar9);
        uVar13 = uVar1;
        iVar8 = F_FB64A(*local_a,((uint *)local_a)[1]);
        if ((uVar13 != uVar1) || (iVar7 != iVar8)) {
          uVar5 = F_FB64A((uint)puVar2,uVar9);
          uVar13 = uVar1;
          uVar6 = F_FB64A((uint)(uint *)local_a,local_a._2_2_);
          if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 <= uVar5)))) {
            uVar5 = F_FB64A(uVar3,uVar10);
            uVar13 = uVar1;
            uVar6 = F_FB64A(uVar4,uVar11);
            if (uVar13 <= uVar1) {
              if (uVar13 != uVar1) {
                _DAT_0000_55f6 = local_a;
                return;
              }
              if (uVar5 <= uVar6) {
                _DAT_0000_55f6 = local_a;
                return;
              }
            }
          }
          iVar7 = F_FB64A(uVar3,uVar10);
          uVar3 = uVar1;
          iVar8 = F_FB64A(*local_a,((uint *)local_a)[1]);
          puVar12 = (uint *)local_a;
          uVar13 = local_a._2_2_;
          if ((uVar3 == uVar1) && (iVar7 == iVar8)) {
            puVar2[2] = puVar2[2] + *(int *)((int)*(undefined4 *)local_a + 4);
            puVar12 = (uint *)*(uint **)local_a;
            uVar13 = (uint)((ulong)*(uint **)local_a >> 0x10);
          }
          uVar1 = puVar12[1];
          *local_6 = *puVar12;
          puVar2[1] = uVar1;
          iVar7 = F_FB64A(uVar4,uVar11);
          uVar13 = uVar1;
          iVar8 = F_FB64A((uint)puVar2,uVar9);
          if ((uVar13 == uVar1) && (iVar7 == iVar8)) {
            ((uint *)local_a)[2] = ((uint *)local_a)[2] + puVar2[2];
            uVar9 = puVar2[1];
            puVar2 = (uint *)*local_6;
          }
          *local_a = (uint)puVar2;
          ((uint *)local_a)[1] = uVar9;
        }
        _DAT_0000_55f6 = local_a;
        return;
      }
      uVar3 = F_FB64A((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_FB64A(*local_a,((uint *)local_a)[1]);
      if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_b963;
    }
    uVar1 = ((uint *)local_a)[1];
    local_a = (uint *)CONCAT22(uVar1,(uint *)*local_a);
  } while( true );
}


/* ==== F_FBBA4 fbba:0004 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __cdecl16far F_FBBA4(uint param_1)

{
  uint uVar1;
  bool bVar2;
  
  uVar1 = DAT_0000_1a96;
  if (param_1 != 0) {
    if ((DAT_0000_1a9c == 0) && (DAT_0000_1a9a < param_1)) {
      DAT_0000_55ba = 0xc;
      uVar1 = 0xffff;
    }
    else {
      bVar2 = DAT_0000_1a9a < param_1;
      DAT_0000_1a9a = DAT_0000_1a9a - param_1;
      DAT_0000_1a9c = DAT_0000_1a9c - (uint)bVar2;
      if (DAT_0000_1a96 + param_1 < DAT_0000_1a96) {
        DAT_0000_1a98 = DAT_0000_1a98 + 0x1000;
      }
      _DAT_0000_1a96 = CONCAT22(DAT_0000_1a98,DAT_0000_1a96 + param_1);
    }
  }
  return uVar1;
}


/* ==== F_FBC24 fbc2:0004 */
/* BRANCH LOST at FBC2:007E (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000fbc9f) overlaps instruction at (ram,0x000fbc9e)
    */

undefined2 __cdecl16far F_FBC24(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined2 uVar5;
  
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  piVar4 = (int *)param_1;
  if ((((*(byte *)(piVar4 + 5) & 6) == 2) && (piVar4[3] != 0 || piVar4[4] != 0)) &&
     (iVar1 = *param_1, iVar2 = piVar4[3], 0 < iVar1 - iVar2)) {
    piVar4[2] = 0x200;
    iVar3 = piVar4[4];
    *param_1 = piVar4[3];
    piVar4[1] = iVar3;
    F_FBCA4((int)*(char *)((int)piVar4 + 0xb),
            (undefined1 *)CONCAT22(piVar4[4],(undefined1 *)piVar4[3]),iVar1 - iVar2);
  }
  *(byte *)(piVar4 + 5) = *(byte *)(piVar4 + 5) | 0x20;
  return 0xffff;
}


/* ==== F_FBCA4 fbca:0004 */

int __cdecl16far F_FBCA4(undefined2 param_1,undefined1 *param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  
  for (iVar2 = param_3; puVar1 = param_2, iVar2 != 0; iVar2 = iVar2 + -1) {
    param_2 = (undefined1 *)CONCAT22(param_2._2_2_,(undefined1 *)param_2 + 1);
    DAT_0000_040a = *puVar1;
  }
  return param_3;
}


/* ==== F_FBCCE fbca:002e */

undefined2 __cdecl16far F_FBCCE(undefined2 param_1,undefined2 param_2)

{
  int iVar1;
  
  if (DAT_0000_54ac == 0x20) {
    return 1;
  }
  iVar1 = DAT_0000_54ac * 4;
  DAT_0000_54ac = DAT_0000_54ac + 1;
  *(undefined2 *)(iVar1 + 0x502c) = param_1;
  *(undefined2 *)(iVar1 + 0x502e) = param_2;
  return 0;
}


/* ==== F_FBCFB fbcc:003b */

void __cdecl16far F_FBCFB(void)

{
  undefined2 *puVar1;
  
  while (0 < DAT_0000_54ac) {
    DAT_0000_54ac = DAT_0000_54ac + -1;
    puVar1 = (undefined2 *)(DAT_0000_54ac * 4 + 0x502c);
    (*(code *)*puVar1)(0xfbcc);
  }
  return;
}


/* ==== F_FBD1A_copy_initial_data fbd1:000a */

void __cdecl16far F_FBD1A_copy_initial_data(void)

{
  bool bVar1;
  char *pcVar2;
  undefined2 in_DX;
  undefined2 unaff_SS;
  undefined4 local_12;
  byte *local_e;
  undefined2 local_c;
  int local_a;
  char *local_8;
  char local_3;
  
  pcVar2 = (char *)F_FB42F();
  local_12 = (char *)CONCAT22(in_DX,pcVar2);
  if (*local_12 != -1) {
    bVar1 = true;
    while (bVar1) {
      local_8 = local_12;
      local_12 = F_FC0AE(local_12,(int *)CONCAT22(unaff_SS,&local_e),
                         (char *)CONCAT22(unaff_SS,&local_3),(int *)CONCAT22(unaff_SS,&local_a));
      local_8 = local_12;
      if (local_3 == -0x7c) {
        F_FBDC4((byte *)CONCAT22(local_c,local_e));
        local_12 = local_8;
      }
      else if (local_3 == -0x7a) {
        F_FBE11((byte *)CONCAT22(local_c,local_e));
        local_12 = local_8;
      }
      else if (local_3 == -1) {
        bVar1 = false;
      }
      else {
        F_FB2D1();
        local_12 = local_8;
      }
    }
  }
  return;
}


/* ==== F_FBDC4 fbd1:00b4 */

void __cdecl16near F_FBDC4(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  int in_stack_00000006;
  uint local_4;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  pbVar2 = (byte *)param_1;
  bVar1 = *param_1;
  param_1 = (byte *)CONCAT22(uVar3,pbVar2 + 2);
  local_4 = (uint)*param_1;
  F_FC063(pbVar2 + 3,uVar3,CONCAT11(pbVar2[1],bVar1),(int *)CONCAT22(unaff_SS,&local_4),
          in_stack_00000006 - 3);
  return;
}


/* ==== F_FBE11 fbd1:0101 */

void __cdecl16near F_FBE11(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  char *in_stack_00000008;
  undefined2 in_stack_0000000a;
  uint local_4;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  pbVar2 = (byte *)param_1;
  bVar1 = *param_1;
  param_1 = (byte *)CONCAT22(uVar3,pbVar2 + 2);
  local_4 = (uint)*param_1;
  F_FBF04((char *)CONCAT22(uVar3,pbVar2 + 3),CONCAT11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
          (char *)CONCAT22(in_stack_0000000a,in_stack_00000008));
  return;
}


/* ==== F_FBE64 fbd1:0154 */

undefined1 * __cdecl16near F_FBE64(undefined1 *param_1)

{
  undefined1 *puVar1;
  int iVar2;
  uint uVar3;
  undefined2 unaff_SS;
  bool bVar4;
  uint local_a;
  uint local_8;
  uint local_6;
  uint local_4;
  
  iVar2 = F_FB427();
  if (iVar2 != 3) {
    F_FB2D1();
  }
  puVar1 = (undefined1 *)param_1;
  param_1 = (undefined1 *)CONCAT22(param_1._2_2_,(undefined1 *)param_1 + 1);
  uVar3 = CONCAT11(puVar1[2],*param_1);
  puVar1 = puVar1 + 3;
  param_1 = (undefined1 *)CONCAT22(param_1._2_2_,puVar1);
  F_FC1C7(puVar1,param_1._2_2_,(uint *)CONCAT22(unaff_SS,&local_4),
          (uint *)CONCAT22(unaff_SS,&local_6),1);
  F_FC1EB(local_4,local_6,(int *)CONCAT22(unaff_SS,&local_a));
  bVar4 = CARRY2(local_a,uVar3);
  local_a = local_a + uVar3;
  local_8 = local_8 + bVar4;
  F_FC213(local_a,local_8,(uint *)CONCAT22(unaff_SS,&local_4),(uint *)CONCAT22(unaff_SS,&local_6),1)
  ;
  F_FC178(local_4,local_6,(uint *)CONCAT22(unaff_SS,&param_1),1);
  return param_1;
}


/* ==== F_FBF04 fbd1:01f4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * __cdecl16near
F_FBF04(char *param_1,undefined2 param_2,int *param_3,undefined2 param_4,char *param_5)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  undefined2 uVar7;
  int iVar8;
  int local_8;
  char *local_6;
  undefined2 local_4;
  
  pcVar5 = param_1;
  if (*param_5 != '\0') {
    DAT_0000_55fc = 0;
    _DAT_0000_5612 = &DAT_0000_55fe;
    *param_5 = '\0';
  }
  pcVar4 = (char *)param_1;
  uVar7 = param_1._2_2_;
  param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
  pcVar3 = param_1;
  param_1 = (char *)CONCAT22(param_1._2_2_,pcVar4 + 2);
  pcVar6 = param_1;
  param_1 = (char *)CONCAT22(param_1._2_2_,pcVar4 + 3);
  cVar1 = *pcVar6;
  cVar2 = *param_1;
  param_1 = (char *)CONCAT22(local_4,local_6);
  for (local_8 = CONCAT11(*pcVar3,*pcVar5); 0 < local_8; local_8 = local_8 + -1) {
    param_1 = (char *)CONCAT22(uVar7,pcVar4 + 4);
    pcVar5 = param_1;
    if (CONCAT11(cVar2,cVar1) == 0) {
      param_1 = (char *)CONCAT22(uVar7,pcVar4 + 5);
      iVar8 = (int)*pcVar5;
      while( true ) {
        pcVar5 = param_1;
        if (iVar8 < 1) break;
        if (DAT_0000_55fc == 0x14) {
          F_FC063((undefined1 *)&DAT_0000_55fe,0x40,param_2,(int *)CONCAT22(param_4,param_3),0x14);
          DAT_0000_55fc = 0;
          _DAT_0000_5612 = &DAT_0000_55fe;
        }
        pcVar3 = _DAT_0000_5612;
        param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
        _DAT_0000_5612 = (char *)CONCAT22(_DAT_0000_5614,DAT_0000_5612 + 1);
        *pcVar3 = *pcVar5;
        DAT_0000_55fc = DAT_0000_55fc + 1;
        iVar8 = iVar8 + -1;
      }
    }
    else {
      param_1 = (char *)CONCAT22(uVar7,pcVar4 + 4);
      for (iVar8 = 1; iVar8 <= CONCAT11(cVar2,cVar1); iVar8 = iVar8 + 1) {
        param_1 = F_FBF04(param_1,param_2,param_3,param_4,param_5);
      }
    }
  }
  if (0 < (int)DAT_0000_55fc) {
    F_FC063((undefined1 *)&DAT_0000_55fe,0x40,param_2,(int *)CONCAT22(param_4,param_3),DAT_0000_55fc
           );
    DAT_0000_55fc = 0;
    _DAT_0000_5612 = &DAT_0000_55fe;
  }
  return param_1;
}


/* ==== F_FC063 fbd1:0353 */

void __cdecl16near
F_FC063(undefined2 param_1,undefined2 param_2,undefined2 param_3,int *param_4,uint param_5)

{
  undefined2 *puVar1;
  undefined2 unaff_SS;
  undefined2 *local_6;
  undefined2 local_4;
  
  puVar1 = (undefined2 *)*param_4;
  F_FC1C7(param_1,param_2,(undefined2 *)CONCAT22(unaff_SS,&local_4),
          (undefined2 **)CONCAT22(unaff_SS,&local_6),1);
  F_FB406(local_4,local_6,param_3,puVar1,param_5);
  *param_4 = (int)puVar1 + param_5;
  return;
}


/* ==== F_FC0AE fbd1:039e */

char * __cdecl16near F_FC0AE(char *param_1,int *param_2,char *param_3,int *param_4)

{
  char *pcVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  
  if (*param_1 == -1) {
    *param_3 = -1;
  }
  else {
    if (*param_1 != -0x76) {
      if (*param_1 == -2) {
        param_1 = F_FBE64(param_1);
      }
      *param_3 = *param_1;
      pcVar1 = (char *)param_1;
      param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
      cVar2 = *param_1;
      param_1 = (char *)CONCAT22(param_1._2_2_,pcVar1 + 2);
      cVar3 = *param_1;
      pcVar1 = pcVar1 + 3;
      param_1 = (char *)CONCAT22(param_1._2_2_,pcVar1);
      *param_2 = (int)pcVar1;
      ((int *)param_2)[1] = param_1._2_2_;
      for (iVar4 = 0; iVar4 < CONCAT11(cVar3,cVar2); iVar4 = iVar4 + 1) {
        param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
      }
      *param_4 = CONCAT11(cVar3,cVar2);
      return param_1;
    }
    *param_3 = -0x76;
  }
  *param_4 = 0;
  return param_1;
}


/* ==== F_FC178 fbd1:0468 */

void __cdecl16near F_FC178(uint param_1,uint param_2,uint *param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  
  if (param_4 == 0) {
    if (param_1 != 0x40) {
      F_FB2D1();
      return;
    }
    uVar3 = 0;
  }
  else {
    uVar2 = (int)param_2 >> 0xf;
    uVar3 = (int)param_1 >> 0xf;
    iVar1 = 0x10;
    do {
      bVar4 = (int)param_1 < 0;
      param_1 = param_1 << 1;
      uVar3 = uVar3 << 1 | (uint)bVar4;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    param_2 = param_1 | param_2;
    uVar3 = uVar3 | uVar2;
  }
  *param_3 = param_2;
  ((uint *)param_3)[1] = uVar3;
  return;
}


/* ==== F_FC1C7 fbd1:04b7 */

void __cdecl16near
F_FC1C7(undefined2 param_1,undefined2 param_2,undefined2 *param_3,undefined2 *param_4,int param_5)

{
  if (param_5 == 0) {
    param_2 = 0x40;
  }
  *param_3 = param_2;
  *param_4 = param_1;
  return;
}


/* ==== F_FC1EB fbd1:04db */

void __cdecl16near F_FC1EB(uint param_1,uint param_2,int *param_3)

{
  int iVar1;
  uint uVar2;
  bool bVar3;
  
  uVar2 = (int)param_1 >> 0xf;
  iVar1 = 4;
  do {
    bVar3 = (int)param_1 < 0;
    param_1 = param_1 * 2;
    uVar2 = uVar2 << 1 | (uint)bVar3;
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  *param_3 = param_1 + param_2;
  ((int *)param_3)[1] = uVar2 + ((int)param_2 >> 0xf) + (uint)CARRY2(param_1,param_2);
  return;
}


/* ==== F_FC213 fbd1:0503 */

void __cdecl16near F_FC213(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if (param_5 == 0) {
    *param_3 = 0x40;
    *param_4 = param_1 + *param_3 * -0x10;
    return;
  }
  iVar3 = 4;
  uVar2 = param_1;
  do {
    uVar1 = param_2 & 1;
    param_2 = param_2 >> 1;
    uVar2 = (uint)(CONCAT12(uVar1 != 0,uVar2) >> 1);
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  *param_3 = uVar2;
  *param_4 = param_1 & 0xf;
  return;
}


/* ==== F_FC25E fbd1:054e */
/* BRANCH LOST at FBD1:056B (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000fc27c) overlaps instruction at (ram,0x000fc27b)
    */

undefined2 __cdecl16near F_FC25E(void)

{
  F_FB427();
  return 1;
}


/* ==== F_FC282 fc28:0002 */

void __cdecl16far F_FC282(undefined1 *param_1,undefined2 param_2,int param_3,int param_4)

{
  F_FBCA4(2,(undefined1 *)CONCAT22(param_2,param_1),param_3);
  if (param_4 != 0) {
    F_FB2D1();
  }
  return;
}


