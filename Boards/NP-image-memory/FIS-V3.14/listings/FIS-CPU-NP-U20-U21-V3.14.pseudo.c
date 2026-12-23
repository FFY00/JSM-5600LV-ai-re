/* FIS CPU V3.14, NP board U20 + U21. C-like text made by Ghidra 12.2, with names from ../tools/names.txt.
   A reading aid only: not compilable. The listing (.asm) is the reference.
   Names: F_<linear address>_<name>. DAT_0000_5086_reg_00_new is offset 4C86 in the data segment (0040).
   "BRANCH LOST" marks routines where Ghidra drops one branch, because the compiler jumps into the
   middle of an instruction there. Read those places in the listing. */

/* ==== F_F0000_version_table_ptr f000:0000 */

undefined2 * __cdecl16far F_F0000_version_table_ptr(void)

{
  return (undefined2 *)&DAT_0000_1f16_version_table;
}


/* ==== F_F0011_set_required_nodes f000:0011 */

void __cdecl16near F_F0011_set_required_nodes(void)

{
  int iVar1;
  
  iVar1 = F_F011E_is_5900_family();
  DAT_0000_5406_bus_nodes = 0x20;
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
    DAT_0000_2006_model_number = (char *)0x1388;
    DAT_0000_2008_model_is_5900 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 1) {
    DAT_0000_2006_model_number = (char *)0x157c;
    DAT_0000_2008_model_is_5900 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 2) {
    DAT_0000_2006_model_number = (char *)0x15e0;
    DAT_0000_2008_model_is_5900 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 3) {
    DAT_0000_2006_model_number = (char *)s_Warning__memory_at_addr_0_modifi_0000_1af4 + 0x18;
    DAT_0000_2008_model_is_5900 = 1;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 4) {
    DAT_0000_2006_model_number = (char *)s_Warning__memory_at_addr_0_modifi_0000_1af4 + 0x19;
    DAT_0000_2008_model_is_5900 = 1;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 5) {
    DAT_0000_2006_model_number = (char *)s_CNT__________________0000_19aa + 4;
    DAT_0000_2008_model_is_5900 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 6) {
    DAT_0000_2006_model_number = (char *)s_PANEL_0000_1a10 + 2;
    DAT_0000_2008_model_is_5900 = 0;
  }
  bVar1 = F_F079E_read_S1();
  if ((bVar1 & 0xf) == 7) {
    DAT_0000_2006_model_number = (char *)0x173e;
    DAT_0000_2008_model_is_5900 = 1;
  }
  return;
}


/* ==== F_F010F_get_model_number f000:010f */

undefined2 __cdecl16far F_F010F_get_model_number(void)

{
  return DAT_0000_2006_model_number;
}


/* ==== F_F011E_is_5900_family f000:011e */

undefined2 __cdecl16far F_F011E_is_5900_family(void)

{
  return DAT_0000_2008_model_is_5900;
}


/* ==== F_F012D_copy_own_version f000:012d */

void __cdecl16far F_F012D_copy_own_version(void)

{
  F_FB440_strncpy((char *)&DAT_0000_1f16_version_table,(char *)0x40000c,8);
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
  F_F012D_copy_own_version();
  F_F336F_set_first_poll(1);
  F_F003F_read_model_switch();
  F_F5BC1_init_image_board();
  F_F5DB8_photo_text(0,0,(undefined1 *)0x0,0);
  F_F917B_enable_tick();
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_F0AF1_link_connect();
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
    F_F56F7_frame_end_report();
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


/* ==== F_F026B_timer0_init f021:005b */

undefined1 __cdecl16far F_F026B_timer0_init(void)

{
  out(0xf80e,0x36);
  out(0xf808,0);
  out(0xf808,0x60);
  return 0x60;
}


/* ==== F_F0295_timer1_init f021:0085 */

undefined2 __cdecl16far F_F0295_timer1_init(void)

{
  out(0xf80e,0x76);
  out(0xf80a,0x20);
  out(0xf80a,0);
  return 0;
}


/* ==== F_F02B5_timer2_init f021:00a5 */

undefined2 __cdecl16far F_F02B5_timer2_init(void)

{
  out(0xf80e,0xb6);
  out(0xf80c,0x20);
  out(0xf80c,0);
  return 0;
}


/* ==== F_F02D5_timers_init f021:00c5 */

void __cdecl16far F_F02D5_timers_init(void)

{
  F_F026B_timer0_init();
  F_F0295_timer1_init();
  F_F02B5_timer2_init();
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


/* ==== F_F0360_printer_pulse f036:0000 */

undefined2 __cdecl16far F_F0360_printer_pulse(void)

{
  out(0x160,1);
  out(0x160,0);
  return 0;
}


/* ==== F_F0371_delay f036:0011 */

void __cdecl16far F_F0371_delay(int param_1)

{
  do {
    F_F0393_delay_unit();
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return;
}


/* ==== F_F0380_short_delay_unused f036:0020 */

void __cdecl16far F_F0380_short_delay_unused(int param_1)

{
  do {
    F_F0503_short_delay_unit();
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return;
}


/* ==== F_F0393_delay_unit f036:0033 */

void __cdecl16near F_F0393_delay_unit(void)

{
  return;
}


/* ==== F_F0503_short_delay_unit f036:01a3 */

void __cdecl16near F_F0503_short_delay_unit(void)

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


/* ==== F_F0535_isr_unused_1 f036:01d5 */

undefined4 __cdecl16near F_F0535_isr_unused_1(void)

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
  
  F_F08EB_link_receive_byte();
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F056E_isr_mask_int3_unused f036:020e */

undefined4 __cdecl16near F_F056E_isr_mask_int3_unused(void)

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


/* ==== F_F0599_isr_unused_2 f036:0239 */

undefined4 __cdecl16near F_F0599_isr_unused_2(void)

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


/* ==== F_F05D2_isr_unused_3 f036:0272 */

undefined4 __cdecl16near F_F05D2_isr_unused_3(void)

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
  
  iVar2 = F_FA221_get_prescan();
  if (((iVar2 == 0) && (iVar2 = F_FA242_get_acquire(), iVar2 == 0)) && (iVar2 = F_FA1DF_get_single_capture(), iVar2 == 0)) {
    F_F571A_set_frame_end_flag(1);
    goto LAB_f000_071e;
  }
  iVar2 = F_FA1DF_get_single_capture();
  if (iVar2 == 1) {
    DAT_0000_0432_capture_counter = DAT_0000_0432_capture_counter + 1;
    uVar1 = F_FA200_get_single_capture_frames();
    if (CONCAT11(extraout_AH,uVar1) != (uint)DAT_0000_0432_capture_counter) goto LAB_f000_071e;
    F_FA1CD_set_single_capture(0);
    F_F56AA_frame_interrupt_off();
    F_F57B6_port218_bit0_off();
    F_F51AF_set_memory_mode(1);
    F_F571A_set_frame_end_flag(1);
    F_F579E_port218_bit0_on();
  }
  else {
    iVar2 = F_FA221_get_prescan();
    if (iVar2 != 1) {
      iVar2 = F_FA242_get_acquire();
      if (iVar2 == 1) {
        DAT_0000_0433_acquire_counter = DAT_0000_0433_acquire_counter + 1;
        uVar1 = F_FA284_get_acquire_frames();
        if (CONCAT11(extraout_AH_02,uVar1) == (uint)DAT_0000_0433_acquire_counter) {
          F_FA230_set_acquire(0);
          F_F56AA_frame_interrupt_off();
          F_F57B6_port218_bit0_off();
          F_F502B_lut_hold();
          F_F571A_set_frame_end_flag(1);
          F_F579E_port218_bit0_on();
          DAT_0000_0433_acquire_counter = 0;
        }
        else if (DAT_0000_0433_acquire_counter == 1) {
          F_F51AF_set_memory_mode(0);
        }
      }
      goto LAB_f000_071e;
    }
    DAT_0000_0432_capture_counter = DAT_0000_0432_capture_counter + 1;
    uVar1 = F_FA263_get_prescan_frames();
    if (CONCAT11(extraout_AH_00,uVar1) != (uint)DAT_0000_0432_capture_counter) {
      uVar1 = F_FA263_get_prescan_frames();
      if (CONCAT11(extraout_AH_01,uVar1) - 1U == (uint)DAT_0000_0432_capture_counter) {
        F_F0360_printer_pulse();
      }
      goto LAB_f000_071e;
    }
    F_FA20F_set_prescan(0);
    F_FA230_set_acquire(1);
    F_F57CE_port218_bit1_off();
  }
  DAT_0000_0432_capture_counter = 0;
LAB_f000_071e:
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}


/* ==== F_F072D_empty_unused_1 f036:03cd */

undefined2 __cdecl16near F_F072D_empty_unused_1(void)

{
  undefined2 in_AX;
  
  return in_AX;
}


/* ==== F_F073B_empty_unused_2 f036:03db */

undefined2 __cdecl16near F_F073B_empty_unused_2(void)

{
  undefined2 in_AX;
  
  return in_AX;
}


/* ==== F_F0749_debug_put_hex_unused f036:03e9 */

/* WARNING: Instruction at (ram,0x000f0787) overlaps instruction at (ram,0x000f0786)
    */

void __cdecl16far F_F0749_debug_put_hex_unused(byte param_1)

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
  
  DAT_0000_280a_link_ring_read = 0;
  DAT_0000_280c_link_ring_write = 0;
  DAT_0000_280e_link_ring_count = 0;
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


/* ==== F_F081D_link_bytes_waiting f074:00dd */

undefined2 __cdecl16far F_F081D_link_bytes_waiting(void)

{
  return DAT_0000_280e_link_ring_count;
}


/* ==== F_F082C_link_get_byte f074:00ec */

undefined2 __cdecl16far F_F082C_link_get_byte(undefined1 *param_1)

{
  undefined2 uVar1;
  
  if (DAT_0000_280e_link_ring_count == 0) {
    uVar1 = 0;
  }
  else {
    *param_1 = *(undefined1 *)(DAT_0000_280a_link_ring_read + 0x200a);
    DAT_0000_280e_link_ring_count = DAT_0000_280e_link_ring_count + -1;
    DAT_0000_280a_link_ring_read = DAT_0000_280a_link_ring_read + 1;
    if (DAT_0000_280a_link_ring_read == 0x400) {
      DAT_0000_280a_link_ring_read = 0;
    }
    uVar1 = 1;
  }
  return uVar1;
}


/* ==== F_F086A_link_put_byte f074:012a */

undefined2 __cdecl16far F_F086A_link_put_byte(undefined1 param_1)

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
    uVar1 = F_F086A_link_put_byte((char)*(undefined2 *)((int)param_1 + local_4));
    if ((char)uVar1 == '\0') break;
    local_4 = local_4 + 1;
  }
  return 0;
}


/* ==== F_F08EB_link_receive_byte f074:01ab */

void __cdecl16far F_F08EB_link_receive_byte(void)

{
  undefined1 uVar1;
  int iVar2;
  uint local_6;
  
  uVar1 = in(0x300);
  if (DAT_0000_280c_link_ring_write == 0x3ff) {
    local_6 = 0;
  }
  else {
    local_6 = DAT_0000_280c_link_ring_write + 1;
  }
  if (DAT_0000_280a_link_ring_read == local_6) {
    iVar2 = *(byte *)(DAT_0000_280a_link_ring_read + 0x200d) + 5;
    DAT_0000_280a_link_ring_read = DAT_0000_280a_link_ring_read + iVar2;
    DAT_0000_280e_link_ring_count = DAT_0000_280e_link_ring_count - iVar2;
    if (0x3ff < DAT_0000_280a_link_ring_read) {
      DAT_0000_280a_link_ring_read = DAT_0000_280a_link_ring_read - 0x400;
    }
  }
  *(undefined1 *)(DAT_0000_280c_link_ring_write + 0x200a) = uVar1;
  DAT_0000_280c_link_ring_write = DAT_0000_280c_link_ring_write + 1;
  if (DAT_0000_280c_link_ring_write == 0x400) {
    DAT_0000_280c_link_ring_write = 0;
  }
  DAT_0000_280e_link_ring_count = DAT_0000_280e_link_ring_count + 1;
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
  
  uVar1 = F_F081D_link_bytes_waiting();
  if (uVar1 != 0) {
    for (local_6 = 0; local_6 < uVar1; local_6 = local_6 + 1) {
      uVar2 = F_F082C_link_get_byte((char *)CONCAT22(unaff_SS,&local_3));
      if ((char)uVar2 == '\x01') {
        if (DAT_0000_0434_link_state == 0) {
          if (local_3 == '@') goto LAB_f000_0a1d;
        }
        else {
          if (DAT_0000_0434_link_state == 4) {
            DAT_0000_200e = local_3;
            DAT_0000_0436_link_bytes_left = CONCAT11(local_3,DAT_0000_200d);
          }
          else {
            if (4 < DAT_0000_0434_link_state) {
              if (DAT_0000_0436_link_bytes_left == 0) {
                DAT_0000_0434_link_state = 0;
              }
              else {
                DAT_0000_0436_link_bytes_left = DAT_0000_0436_link_bytes_left + -1;
                if (DAT_0000_0436_link_bytes_left != 0) goto LAB_f000_0a1d;
                ((undefined *)&DAT_0000_200a_link_message_buffer)[DAT_0000_0434_link_state] = local_3;
                DAT_0000_0434_link_state = 0;
                DAT_0000_0436_link_bytes_left = 0;
                F_F1B9A_link_message((undefined2 *)&DAT_0000_200a_link_message_buffer);
              }
              goto LAB_f000_0a2c;
            }
LAB_f000_0a1d:
            ((undefined *)&DAT_0000_200a_link_message_buffer)[DAT_0000_0434_link_state] = local_3;
          }
          DAT_0000_0434_link_state = DAT_0000_0434_link_state + 1;
        }
      }
LAB_f000_0a2c:
    }
  }
  return;
}


/* ==== F_F0A3F_link_try_connect f074:02ff */

undefined2 __cdecl16far F_F0A3F_link_try_connect(void)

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


/* ==== F_F0AF1_link_connect f074:03b1 */

undefined2 __cdecl16far F_F0AF1_link_connect(void)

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
    uVar1 = F_F0A3F_link_try_connect();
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


/* ==== F_F0C23_set_link_pending f074:04e3 */

void __cdecl16far F_F0C23_set_link_pending(undefined2 param_1)

{
  DAT_0000_2810_link_pending = param_1;
  return;
}


/* ==== F_F0C35_get_link_pending f074:04f5 */

undefined2 __cdecl16far F_F0C35_get_link_pending(void)

{
  return DAT_0000_2810_link_pending;
}


/* ==== F_F0C44_link_msg_04FE_status f0c4:0004 */

void __cdecl16far F_F0C44_link_msg_04FE_status(undefined4 param_1)

{
  uint uVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  F_F9FB0_set_reg_C2_EsitfStatus(*(byte *)((int)param_1 + 5) & 1);
  if ((*(byte *)((int)param_1 + 5) & 0x40) == 0) {
    uVar1 = F_F9899_get_reg_03_EvacAtt();
    uVar1 = uVar1 & 0xfb;
  }
  else {
    uVar1 = F_F9899_get_reg_03_EvacAtt();
    uVar1 = uVar1 | 4;
  }
  F_F987D_set_reg_03_EvacAtt(uVar1);
  return;
}


/* ==== F_F0C84_link_msg_0F01_version f0c4:0044 */

void __cdecl16far F_F0C84_link_msg_0F01_version(undefined4 param_1)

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
  
  puVar7 = (undefined2 *)&DAT_0000_1b38_month_ptrs;
  puVar4 = local_3a;
  for (iVar6 = 0x18; iVar6 != 0; iVar6 = iVar6 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar7;
    puVar7 = puVar7 + 1;
    *puVar2 = *puVar1;
  }
  puVar4 = F_F0000_version_table_ptr();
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
         (iVar5 = F_FB284_strncmp((char *)CONCAT22(uVar8,(char *)(iVar6 + 0x14)),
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


/* ==== F_F0F3A_link_msg_0444_events f0c4:02fa */

void __cdecl16far F_F0F3A_link_msg_0444_events(undefined4 param_1)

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
    F_F97F4_set_vacuum_mode(iVar4);
    return;
  case 0xf0f90:
    if (DAT_0000_044e_link_operator_flag != 1) {
      return;
    }
    uVar2 = 4;
    goto LAB_f000_0f9d;
  case 0xf0fad:
    if (DAT_0000_044e_link_operator_flag != 1) {
      return;
    }
    uVar2 = 2;
LAB_f000_0f9d:
    F_FAE6B_bus_send_4(4,uVar2);
    return;
  case 0xf0fbc:
    F_F9757_set_link_hv_ready(0);
    uVar3 = F_F9899_get_reg_03_EvacAtt();
    F_F987D_set_reg_03_EvacAtt(uVar3 & 0xfe);
    F_F1106_set_link_up(1);
    DAT_0000_044e_link_operator_flag = 0;
    return;
  case 0xf0fe6:
    F_F9757_set_link_hv_ready(1);
    uVar3 = F_F9899_get_reg_03_EvacAtt();
    F_F987D_set_reg_03_EvacAtt(uVar3 | 1);
    F_F1106_set_link_up(1);
    DAT_0000_044e_link_operator_flag = 1;
    return;
  case 0xf100f:
    F_F98A8_set_reg_0E_VentMode(0);
    iVar4 = F_F9769_get_link_hv_ready();
    if (iVar4 != 1) {
      return;
    }
    uVar2 = 0x22;
    break;
  case 0xf1028:
    F_F98A8_set_reg_0E_VentMode(1);
    iVar4 = F_F9769_get_link_hv_ready();
    if (iVar4 != 1) {
      return;
    }
    uVar2 = 0x24;
    break;
  case 0xf1042:
    iVar4 = F_F9769_get_link_hv_ready();
    if (iVar4 != 1) {
      return;
    }
    uVar2 = 0x11;
    break;
  case 0xf1051:
    iVar4 = F_F9769_get_link_hv_ready();
    if (iVar4 != 1) {
      return;
    }
    uVar2 = 0x10;
  }
  F_FAE3A_bus_send_2(uVar2);
  return;
}


/* ==== F_F106A_link_msg_041A f0c4:042a */

void __cdecl16far F_F106A_link_msg_041A(undefined4 param_1)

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
        F_FA1B1_set_reg_F6_EvacPermission(0);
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
      F_F9861_set_reg_02_EvacErr(uVar2);
      return;
    }
    uVar2 = 1;
  }
  F_FA109_set_reg_EA_VT3(uVar2);
  return;
}


/* ==== F_F10D7_link_msg_2402_vt1 f0c4:0497 */

void __cdecl16far F_F10D7_link_msg_2402_vt1(undefined4 param_1)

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
  F_FA0D1_set_reg_19_FilaMode(uVar1);
  return;
}


/* ==== F_F1106_set_link_up f0c4:04c6 */

void __cdecl16far F_F1106_set_link_up(undefined2 param_1)

{
  DAT_0000_0450_link_is_up = param_1;
  return;
}


/* ==== F_F1118_get_link_up f0c4:04d8 */

undefined2 __cdecl16far F_F1118_get_link_up(void)

{
  return DAT_0000_0450_link_is_up;
}


/* ==== F_F1127_link_msg_000A_events f0c4:04e7 */

int __cdecl16far F_F1127_link_msg_000A_events(undefined2 *param_1)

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
      DAT_0000_2df4_link_events = 1;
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


/* ==== F_F11F7_link_msg_02_vacuum_state f0c4:05b7 */

void __cdecl16far F_F11F7_link_msg_02_vacuum_state(undefined4 param_1)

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
      F_F99B5_set_reg_16_FilaLamp(uVar3);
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
    F_F9778_set_reg_01_EvacSeq(iVar2);
  }
  return;
}


/* ==== F_F1290_link_msg_0E00_vacuum_error f0c4:0650 */

uint __cdecl16far F_F1290_link_msg_0E00_vacuum_error(undefined4 param_1)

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
  uVar2 = F_F9861_set_reg_02_EvacErr(uVar6);
  return uVar2;
}


/* ==== F_F1332_link_msg_0416 f0c4:06f2 */
/* BRANCH LOST at F0C4:0750 (other way: sub ax, ax) */

void __cdecl16far F_F1332_link_msg_0416(undefined4 param_1)

{
  uint uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  if (*(char *)(iVar2 + 5) == '\x01') {
    if (*(char *)(iVar2 + 6) == '\0') {
      uVar1 = F_F9899_get_reg_03_EvacAtt();
      uVar1 = uVar1 & 0xfd;
    }
    else {
      uVar1 = F_F9899_get_reg_03_EvacAtt();
      uVar1 = uVar1 | 2;
    }
    F_F987D_set_reg_03_EvacAtt(uVar1);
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
    F_F97D8_set_reg_0F_AlcSeq(uVar3);
  }
  return;
}


/* ==== F_F139E_link_msg_09_pcd f0c4:075e */

void __cdecl16far F_F139E_link_msg_09_pcd(undefined4 param_1)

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
  F_F9F40_set_reg_F2_PcdMode(uVar2);
  return;
}


/* ==== F_F13D5_link_msg_0A_holder f0c4:0795 */
/* BRANCH LOST at F0C4:07B4 (other way: sub ax, ax) */

void __cdecl16far F_F13D5_link_msg_0A_holder(undefined4 param_1)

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
  F_F9715_set_holder(uVar2);
  return;
}


/* ==== F_F1402_link_msg_0008_magnification f0c4:07c2 */

void __cdecl16far F_F1402_link_msg_0008_magnification(undefined4 param_1)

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
  
  puVar4 = (uint *)&DAT_0000_1b68_mag_values;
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
    F_FB01B_lmul_in_place();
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
  F_F9C99_set_reg_50_Mag(local_4);
  return;
}


/* ==== F_F14CE_link_msg_0009_accv f0c4:088e */

void __cdecl16far F_F14CE_link_msg_0009_accv(undefined4 param_1)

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
  
  puVar6 = (uint *)&DAT_0000_1de8_accv_values;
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
  F_F98FC_set_reg_11_Accv(local_4);
  return;
}


/* ==== F_F1562_link_msg_0803_meter f0c4:0922 */

void __cdecl16far F_F1562_link_msg_0803_meter(undefined4 param_1)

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
  iVar3 = F_F6ED6_is_meter_on();
  if (iVar3 != 0) {
    F_F6F4C_msg_61_meter_bars(local_3,local_4);
  }
  return;
}


/* ==== F_F1649_link_msg_0A40_esitf_error f0c4:0a09 */

void __cdecl16far F_F1649_link_msg_0A40_esitf_error(undefined4 param_1)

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
  F_FA074_set_reg_E7_holder(uVar1);
  uVar1 = F_FA090_get_reg_E7_holder();
  if (uVar1 < 0xe) {
    iVar2 = F_FA090_get_reg_E7_holder();
    F_FA074_set_reg_E7_holder(iVar2 + -1);
  }
  return;
}


/* ==== F_F16BA_link_msg_0462_vent_lock f0c4:0a7a */

undefined2 __cdecl16far F_F16BA_link_msg_0462_vent_lock(undefined4 param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar1 = 0x40;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  if (*(char *)(iVar2 + 5) == '\x01') {
    uVar1 = F_F9F78_set_reg_F0_VsitfStatus((uint)*(byte *)(iVar2 + 6));
  }
  else if (*(char *)(iVar2 + 5) == '\x02') {
    uVar1 = F_F9F94_set_reg_F1_VentLockMode((uint)*(byte *)(iVar2 + 6));
  }
  else if ((*(char *)(iVar2 + 5) == '\x03') && (*(char *)(iVar2 + 6) == '\x01')) {
    uVar1 = F_F9861_set_reg_02_EvacErr(6);
  }
  return uVar1;
}


/* ==== F_F1715_link_msg_0460_esitf f0c4:0ad5 */

void __cdecl16far F_F1715_link_msg_0460_esitf(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 5) == '\x01') {
    F_F9FB0_set_reg_C2_EsitfStatus((uint)*(byte *)(iVar1 + 6));
  }
  else if (*(char *)(iVar1 + 5) == '\x02') {
    F_F9FCC_set_reg_C3_EsitfExt((uint)*(byte *)(iVar1 + 6));
    F_F0BD7_debug_puts(s_ESITF_EXT_0000_04af);
    F_F0B8C_debug_putc(*(char *)(iVar1 + 6) + '0');
    F_F0B8C_debug_putc(0xd);
    F_FAE3A_bus_send_2(*(char *)(iVar1 + 6) != '\0');
  }
  else if (*(char *)(iVar1 + 5) == '\x03') {
    F_F9FE8_set_reg_C4_EsitfCh((*(byte *)(iVar1 + 6) & 7) - 1);
    F_FA004_set_reg_C5_EsitfPort((int)(uint)*(byte *)(iVar1 + 6) >> 4);
  }
  return;
}


/* ==== F_F17C4_link_msg_0022_signal f0c4:0b84 */

void __cdecl16far F_F17C4_link_msg_0022_signal(undefined4 param_1)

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


/* ==== F_F1856_link_msg_0813_auto_key f0c4:0c16 */

undefined2 __cdecl16far F_F1856_link_msg_0813_auto_key(undefined4 param_1)

{
  undefined2 uVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar1 = 0x40;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  if (*(char *)(iVar2 + 5) == '\x01') {
    if (*(char *)(iVar2 + 6) == '.') {
      uVar1 = F_F18A7_link_start_auto_1();
    }
    else if (*(char *)(iVar2 + 6) == ' ') {
      uVar1 = F_F18D7_link_start_auto_2();
    }
    else if (*(char *)(iVar2 + 6) == '!') {
      uVar1 = F_F1907_link_start_auto_3();
    }
    else if (*(char *)(iVar2 + 6) == 'E') {
      uVar1 = F_F1937_link_start_auto_4();
    }
  }
  return uVar1;
}


/* ==== F_F18A7_link_start_auto_1 f0c4:0c67 */

void __cdecl16far F_F18A7_link_start_auto_1(void)

{
  F_F5B52_port320_bit7(1);
  F_F915A_set_auto_scan_timer_2(0xd5);
  F_FAE3A_bus_send_2(1);
  DAT_0000_2812_link_auto_kind = 1;
  return;
}


/* ==== F_F18D7_link_start_auto_2 f0c4:0c97 */

void __cdecl16far F_F18D7_link_start_auto_2(void)

{
  F_F5B52_port320_bit7(1);
  F_F915A_set_auto_scan_timer_2(0xd5);
  F_FAE3A_bus_send_2(1);
  DAT_0000_2812_link_auto_kind = 2;
  return;
}


/* ==== F_F1907_link_start_auto_3 f0c4:0cc7 */

void __cdecl16far F_F1907_link_start_auto_3(void)

{
  F_F5B52_port320_bit7(1);
  F_F915A_set_auto_scan_timer_2(0xb1);
  F_FAE3A_bus_send_2(1);
  DAT_0000_2812_link_auto_kind = 3;
  return;
}


/* ==== F_F1937_link_start_auto_4 f0c4:0cf7 */

void __cdecl16far F_F1937_link_start_auto_4(void)

{
  F_F5B52_port320_bit7(1);
  F_F915A_set_auto_scan_timer_2(0xb1);
  F_FAE3A_bus_send_2(1);
  DAT_0000_2812_link_auto_kind = 4;
  return;
}


/* ==== F_F1967_link_auto_finish f0c4:0d27 */

void __cdecl16far F_F1967_link_auto_finish(void)

{
  if ((((DAT_0000_2812_link_auto_kind == 1) || (DAT_0000_2812_link_auto_kind == 2)) || (DAT_0000_2812_link_auto_kind == 3)) ||
     (DAT_0000_2812_link_auto_kind == 4)) {
    F_FAE3A_bus_send_2(0);
  }
  F_F5B52_port320_bit7(0);
  return;
}


/* ==== F_F19B3_link_msg_10_reply f0c4:0d73 */

void __cdecl16far F_F19B3_link_msg_10_reply(undefined4 param_1)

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
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 == 0) {
      return;
    }
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 == 1) {
      F_F9E19_set_reg_92_AFD(1);
      return;
    }
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 == 2) {
      F_F9E35_set_reg_91_ASD(1);
      return;
    }
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 == 3) {
      F_F9E51_set_reg_90_ACB(1);
      return;
    }
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 == 4) {
      F_F9E6D_set_reg_93_AGC(1);
      return;
    }
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 == 5) {
      F_F9EC1_set_reg_94_PHOTO_AUTO(1);
      return;
    }
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 == 6) {
      F_F9EA5_set_reg_98_AGA(1);
      return;
    }
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 == 7) {
      F_F9E89_set_reg_97_AFS(1);
      return;
    }
    return;
  case 0xf1aab:
    iVar2 = F_F0C35_get_link_pending();
    if (iVar2 == 1) {
      F_F0C23_set_link_pending(0);
      F_F9048_report_timer_stop();
      F_F2291_scsi_finish();
      F_F0BD7_debug_puts(s_reply_ppi_0000_04ba);
      F_F0B8C_debug_putc(0xd);
      return;
    }
    return;
  case 0xf1aee:
override_jmp_f000_19d7_case_3:
    F_F9E35_set_reg_91_ASD(0);
    break;
  case 0xf1af9:
override_jmp_f000_19d7_case_4:
    F_F9E51_set_reg_90_ACB(0);
    break;
  case 0xf1b04:
override_jmp_f000_19d7_case_5:
    F_F9E6D_set_reg_93_AGC(0);
    break;
  case 0xf1b0e:
override_jmp_f000_19d7_case_6:
    F_F9EA5_set_reg_98_AGA(0);
    break;
  case 0xf1b18:
override_jmp_f000_19d7_case_7:
    F_F9EC1_set_reg_94_PHOTO_AUTO(0);
    break;
  case 0xf1b22:
    F_F9EDD_set_reg_95_ACCV_AUTO(1);
    return;
  case 0xf1b2e:
    F_F9EDD_set_reg_95_ACCV_AUTO(0);
    break;
  case 0xf1b38:
    iVar2 = F_F9748_get_link_auto_running();
    if (iVar2 != 1) {
      iVar2 = F_F9748_get_link_auto_running();
      if (iVar2 != 2) {
        iVar2 = F_F9748_get_link_auto_running();
        if (iVar2 != 3) {
          iVar2 = F_F9748_get_link_auto_running();
          if (iVar2 != 4) {
            iVar2 = F_F9748_get_link_auto_running();
            if (iVar2 == 5) goto override_jmp_f000_19d7_case_7;
            iVar2 = F_F9748_get_link_auto_running();
            if (iVar2 != 6) {
              iVar2 = F_F9748_get_link_auto_running();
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
    F_F9E19_set_reg_92_AFD(0);
    break;
  case 0xf1b7e:
override_jmp_f000_19d7_case_11:
    F_F9E89_set_reg_97_AFS(0);
  }
  F_F9736_set_link_auto_running(0);
  F_F1967_link_auto_finish();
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
        F_F11F7_link_msg_02_vacuum_state(param_1);
        break;
      case 0xf1cd5:
        F_F9CF5_msg_4E_empty();
        break;
      case 0xf1ce7:
        F_F9B6E_set_reg_37_OLWobb((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1cf9:
        F_F139E_link_msg_09_pcd(param_1);
        break;
      case 0xf1d05:
        F_F13D5_link_msg_0A_holder(param_1);
        break;
      case 0xf1d11:
        F_F19B3_link_msg_10_reply(param_1);
        break;
      case 0xf1d1d:
        F_F9A41_set_reg_24_BeamBlank((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1d2f:
        F_F9B52_set_reg_34_OLCL_RESET((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1d41:
        F_F9B8A_set_reg_36_DFC((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1d53:
        F_F9A5D_set_reg_25_EmpMode((uint)*(byte *)(puVar7 + 3));
        break;
      case 0xf1d65:
        F_F98C4_set_reg_10_HT((uint)(*(char *)(puVar7 + 3) != '\x1c'));
      }
    }
    break;
  case 0xf1d7f:
    F_F1402_link_msg_0008_magnification(param_1);
    break;
  case 0xf1d8c:
    F_F14CE_link_msg_0009_accv(param_1);
    break;
  case 0xf1d99:
    F_F1127_link_msg_000A_events(param_1);
    break;
  case 0xf1da6:
    F_F17C4_link_msg_0022_signal(param_1);
    break;
  case 0xf1db3:
    F_F1290_link_msg_0E00_vacuum_error(param_1);
    break;
  case 0xf1dc0:
    uVar10 = 0;
    goto LAB_f000_1dc2;
  case 0xf1dcb:
    F_F1562_link_msg_0803_meter(param_1);
    break;
  case 0xf1dd8:
    F_F0C84_link_msg_0F01_version(param_1);
    break;
  case 0xf1de5:
    if (*(char *)((int)puVar7 + 5) != '\x01') {
      return;
    }
    uVar10 = 1;
LAB_f000_1dc2:
    F_FA03C_set_reg_E5_StgMove(uVar10);
    break;
  case 0xf1df7:
    F_F9393_link_msg_0F08_lv_picture(param_1);
    break;
  case 0xf1e05:
    F_F0F3A_link_msg_0444_events(param_1);
    break;
  case 0xf1e12:
    F_F1649_link_msg_0A40_esitf_error(param_1);
    break;
  case 0xf1e1f:
    F_F106A_link_msg_041A(param_1);
    break;
  case 0xf1e2c:
    F_F10D7_link_msg_2402_vt1(param_1);
    break;
  case 0xf1e39:
    F_F9316_link_msg_0080_spot_texts(param_1);
    break;
  case 0xf1e47:
    F_F94D8_link_msg_0811_auto_data(param_1);
    break;
  case 0xf1e55:
    F_F1856_link_msg_0813_auto_key(param_1);
    break;
  case 0xf1e62:
    F_F1332_link_msg_0416(param_1);
    break;
  case 0xf1e6f:
    if ((*(char *)((int)puVar7 + 5) == '\x03') && (*(char *)(puVar7 + 3) == '\x01')) {
      F_F99B5_set_reg_16_FilaLamp(0xff);
    }
    else if (*(char *)((int)puVar7 + 5) == '\x04') {
      F_F9961_set_reg_1A_Fila_D_A((uint)*(byte *)(puVar7 + 3));
    }
    break;
  case 0xf1ea8:
    if (*(char *)((int)puVar7 + 5) == '\x01') {
      F_FA058_set_reg_E6_StgBacklash_mode((uint)*(byte *)(puVar7 + 3));
    }
    break;
  case 0xf1ec4:
    F_F9F24_set_reg_F3_PcdStatus(*(byte *)((int)puVar7 + 5) & 0xf);
    break;
  case 0xf1ed7:
    F_F16BA_link_msg_0462_vent_lock(param_1);
    break;
  case 0xf1ee4:
    F_F1715_link_msg_0460_esitf(param_1);
    break;
  case 0xf1ef1:
    F_F0C44_link_msg_04FE_status(param_1);
    break;
  case 0xf1efe:
    if (*(char *)((int)puVar7 + 5) == '\x06') {
      F_F997D_set_reg_13_GunBiasC((uint)*(byte *)((int)puVar7 + 7));
      F_F9999_set_reg_14_GunBiasF((uint)*(byte *)(puVar7 + 3));
    }
    break;
  case 0xf1f2b:
    F_F9D71_set_reg_1B_CollectorVoltage((uint)*(byte *)((int)puVar7 + 5));
    break;
  case 0xf1f3d:
    F_F98E0_set_reg_15_LoadCurr((uint)*(byte *)((int)puVar7 + 5));
    break;
  case 0xf1f4f:
    F_F9AD2_set_reg_32_OLC(CONCAT11(*(undefined1 *)(puVar7 + 3),*(undefined1 *)((int)puVar7 + 5)));
    F_F9AEE_set_reg_33_OLF(CONCAT11(*(undefined1 *)(puVar7 + 4),*(undefined1 *)((int)puVar7 + 7)));
    uVar3 = *(undefined1 *)(puVar7 + 5);
    uVar5 = *(undefined1 *)((int)puVar7 + 9);
    goto LAB_f000_1f9c;
  case 0xf1fa9:
    F_F9BA6_set_reg_35_DFCLevel(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf1fc8:
    uVar3 = *(undefined1 *)(puVar7 + 3);
    uVar5 = *(undefined1 *)((int)puVar7 + 5);
LAB_f000_1f9c:
    F_F9B0A_set_reg_38_WD(CONCAT11(uVar3,uVar5));
    break;
  case 0xf1fdc:
    F_F9BC2_set_reg_40_StigX(CONCAT11(*(undefined1 *)(puVar7 + 3),*(undefined1 *)((int)puVar7 + 5)));
    F_F9BDE_set_reg_41_StigY(CONCAT11(*(undefined1 *)(puVar7 + 4),*(undefined1 *)((int)puVar7 + 7)));
    break;
  case 0xf2019:
    F_F9D8D_set_reg_80_Cont(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf2038:
    F_F9DA9_set_reg_81_Brt(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf2057:
    F_F9D01_set_reg_52_Scan_rotation(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf2076:
    F_F99D1_set_reg_20_GunAlinXT((uint)*(byte *)((int)puVar7 + 7));
    F_F99ED_set_reg_22_GunAlinXS((uint)*(byte *)((int)puVar7 + 5));
    F_F9A09_set_reg_21_GunAlinYT((uint)*(byte *)(puVar7 + 4));
    F_F9A25_set_reg_23_GunAlinYS((uint)*(byte *)(puVar7 + 3));
    break;
  case 0xf20b8:
    F_F9945_set_reg_12_Fila((uint)*(byte *)((int)puVar7 + 5));
    break;
  case 0xf20ca:
    F_F9D39_set_reg_60_FineShiftX(CONCAT11(*(undefined1 *)(puVar7 + 3),*(undefined1 *)((int)puVar7 + 5)) + 0x28f);
    F_F9D55_set_reg_61_FineShiftY(CONCAT11(*(undefined1 *)(puVar7 + 4),*(undefined1 *)((int)puVar7 + 7)) + 0x28f);
    break;
  case 0xf210c:
    F_F9DFD_set_reg_84_ShadowLevel((uint)*(byte *)(puVar7 + 3));
    break;
  case 0xf211d:
    F_F9A88_set_reg_30_CL(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf213b:
    F_F9D1D_set_reg_70_AfcCurr(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
    break;
  case 0xf2159:
    F_F9DC5_set_reg_8C_BrtFine(CONCAT11(*(undefined1 *)((int)puVar7 + 7),*(undefined1 *)(puVar7 + 3)));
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


/* ==== F_F22A5_set_scsi_request f217:0135 */

void __cdecl16far F_F22A5_set_scsi_request(undefined1 param_1)

{
  DAT_0000_04c6_scsi_command_waiting = param_1;
  return;
}


/* ==== F_F22B7_scsi_clear_selected f217:0147 */

void __cdecl16far F_F22B7_scsi_clear_selected(void)

{
  DAT_0000_04c6_scsi_command_waiting = 0;
  return;
}


/* ==== F_F22C8_scsi_is_selected f217:0158 */

undefined1 __cdecl16far F_F22C8_scsi_is_selected(void)

{
  return DAT_0000_04c6_scsi_command_waiting;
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
    uVar4 = F_F22A5_set_scsi_request(1);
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
  DAT_0000_04c7_scsi_status_byte = param_1;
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
  DAT_0000_04c8_scsi_transfer_direction = param_1;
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
  DAT_0000_04c8_scsi_transfer_direction = param_1;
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
  if (DAT_0000_04c8_scsi_transfer_direction == 0) {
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
  out(0x124,DAT_0000_04c7_scsi_status_byte);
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
  DAT_0000_04d2_awaited_report = param_1;
  return;
}


/* ==== F_F2659_get_awaited_report f264:0019 */

undefined1 __cdecl16far F_F2659_get_awaited_report(void)

{
  return DAT_0000_04d2_awaited_report;
}


/* ==== F_F2668_set_04D4_unused f264:0028 */

void __cdecl16far F_F2668_set_04D4_unused(undefined2 param_1)

{
  DAT_0000_04d4_unused_word_04D4 = param_1;
  return;
}


/* ==== F_F267A_get_04D4_unused f264:003a */

undefined2 __cdecl16far F_F267A_get_04D4_unused(void)

{
  return DAT_0000_04d4_unused_word_04D4;
}


/* ==== F_F2689_report_timeout f264:0049 */

void __cdecl16far F_F2689_report_timeout(void)

{
  DAT_0000_04cc_sense_key = 9;
  DAT_0000_04ce_sense_code = 0x82;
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
      F_F3335_cdb_00_test_ready();
      break;
    case 0xf273c:
      F_F3390_cdb_02_anything_new();
      F_F70C0_set_pc_alive(1);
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
      F_F4A2D_cdb_D4_D5_read_buffer(param_1,param_2,param_3,param_4,param_5);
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
  if (DAT_0000_291e_fa_buffer == '\0') {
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
       (((((DAT_0000_291e_fa_buffer == '\x01' || (DAT_0000_291e_fa_buffer == '\x02')) || (DAT_0000_291e_fa_buffer == '\x03')) ||
         ((DAT_0000_291e_fa_buffer == '\x04' || (DAT_0000_291e_fa_buffer == '\b')))) ||
        ((DAT_0000_291e_fa_buffer == '\t' || (DAT_0000_291e_fa_buffer == '\a')))))) {
      if ((DAT_0000_291e_fa_buffer != '\x04') ||
         (((DAT_0000_2922 != 'S' && (DAT_0000_2922 != 'T')) &&
          ((DAT_0000_2922 != 'R' &&
           (((DAT_0000_2922 != 'a' && (DAT_0000_2922 != '^')) && (DAT_0000_2922 != 'j')))))))) {
        F_F08A9_link_send(&DAT_0000_2922,CONCAT11(uVar1,bVar3));
        iVar4 = (int)((uint3)_DAT_0000_2922 >> 8);
        if (iVar4 == 0xa06) {
          DAT_0000_52be_reg_E5_new = 1;
          _DAT_0000_52c0_reg_E5_value = 1;
          F_F4BFC_mark_something_new();
        }
        else if (iVar4 == 0x21) {
          DAT_0000_04d6_link_flags_1 = DAT_0000_292d;
          DAT_0000_04d7_link_flags_2 = DAT_0000_2930;
        }
        if (DAT_0000_291f == '\0') goto LAB_f000_2ab2;
        F_F0C23_set_link_pending(1);
        goto LAB_f000_2caa;
      }
      if (DAT_0000_2922 != 'j') {
        uVar6 = F_F2CC1_link_auto_function(DAT_0000_2922,DAT_0000_2923);
        return uVar6;
      }
      F_F9EF9_set_reg_96_AGCTYPE((uint)DAT_0000_2923);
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
          uVar6 = F_F5C5A_wait_queue_room(iVar4,in_DX);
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
      DAT_0000_04cc_sense_key = 9;
      DAT_0000_04ce_sense_code = 0x81;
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
  
  local_8 = DAT_0000_1ec4_link_auto_messages;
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
    if ((DAT_0000_04d6_link_flags_1 & 8) == 0) {
      F_F18A7_link_start_auto_1();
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
    if (((DAT_0000_04d7_link_flags_2 & 0x10) == 0) && ((DAT_0000_04d7_link_flags_2 & 8) == 0)) {
      F_F18D7_link_start_auto_2();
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
    F_F1907_link_start_auto_3();
    F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_24),6);
    uVar3 = 3;
  }
  else if (param_1 == 'a') {
    if (param_2 == -0x80) {
      F_F1937_link_start_auto_4();
      iVar1 = F_F9F15_get_reg_96_AGCTYPE();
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
      F_F1937_link_start_auto_4();
      F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_3e),6);
      uVar3 = 6;
    }
    else {
      if (param_2 != -0x60) goto LAB_f000_2e78;
      F_F1937_link_start_auto_4();
      F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_44),6);
      uVar3 = 7;
    }
  }
  else {
    if (param_1 != '^') goto LAB_f000_2e78;
    F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_4c),7);
    uVar3 = 5;
  }
  F_F9736_set_link_auto_running(uVar3);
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
    DAT_0000_2d1e_dc_buffer = (int)cVar2;
  }
  else if (param_1._1_1_ == '\x01') {
    DAT_0000_2d1e_dc_buffer = in(iVar1);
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
    out(iVar1,DAT_0000_2d20_dd_buffer);
  }
  else if (param_1._1_1_ == '\x01') {
    out(iVar1,CONCAT11(DAT_0000_2d21,DAT_0000_2d20_dd_buffer));
  }
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F3335_cdb_00_test_ready f264:0cf5 */
/* BRANCH LOST at F264:0D21 (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f3362) overlaps instruction at (ram,0x000f3361)
    */

void __cdecl16near F_F3335_cdb_00_test_ready(void)

{
  int iVar1;
  
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_F1118_get_link_up();
  }
  DAT_0000_04cc_sense_key = 2;
  DAT_0000_04ce_sense_code = 4;
  F_F244A_scsi_set_status(2);
  return;
}


/* ==== F_F336F_set_first_poll f264:0d2f */

void __cdecl16far F_F336F_set_first_poll(undefined2 param_1)

{
  DAT_0000_04d0_first_poll = param_1;
  return;
}


/* ==== F_F3381_is_first_poll f264:0d41 */

undefined2 __cdecl16far F_F3381_is_first_poll(void)

{
  return DAT_0000_04d0_first_poll;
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
    DAT_0000_04cc_sense_key = 6;
    DAT_0000_04ce_sense_code = 0x29;
    F_F244A_scsi_set_status(2);
    F_F336F_set_first_poll(0);
  }
  else {
    F_F4C0D_is_something_new();
    DAT_0000_04cc_sense_key = 9;
    DAT_0000_04ce_sense_code = 0x80;
    F_F244A_scsi_set_status(2);
  }
  return;
}


/* ==== F_F33E7_cdb_03_request_sense f264:0da7 */

void __cdecl16near F_F33E7_cdb_03_request_sense(byte param_1)

{
  DAT_0000_04da = (undefined1)DAT_0000_04cc_sense_key;
  DAT_0000_04e4 = (undefined1)DAT_0000_04ce_sense_code;
  F_F245C_dma_setup(0,0xd8,0x40,(uint)param_1);
  F_F2556_scsi_data_phase(0,(uint)param_1);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  DAT_0000_04cc_sense_key = 0;
  DAT_0000_04ce_sense_code = 0;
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
  DAT_0000_04cc_sense_key = 9;
  DAT_0000_04ce_sense_code = 0x81;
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
  uVar2 = F_F5C5A_wait_queue_room(iVar1,in_DX);
  F_F3530_queue_message_4(uVar2,uVar3);
  DAT_0000_04cc_sense_key = 9;
  DAT_0000_04ce_sense_code = 0x81;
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
  F_F3555_queue_message_8(CONCAT11(DAT_0000_2d32_c0_8_buffer,DAT_0000_2d33),CONCAT11(DAT_0000_2d34,DAT_0000_2d35),
          CONCAT11(DAT_0000_2d36,DAT_0000_2d37),CONCAT11(DAT_0000_2d38,DAT_0000_2d39));
  DAT_0000_04cc_sense_key = 9;
  DAT_0000_04ce_sense_code = 0x81;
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
  DAT_0000_04cc_sense_key = 9;
  DAT_0000_04ce_sense_code = 0x81;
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
         (pcVar2 = (char *)F_F010F_get_model_number(),
         pcVar2 == (char *)s_Warning__memory_at_addr_0_modifi_0000_1af4 + 0x18)) {
        F_F5B77_port320_bits1_2(1);
      }
      F_F6F2B_set_meter_allowed(1);
      iVar3 = F_F6ED6_is_meter_on();
      if ((iVar3 == 0) && (iVar3 = F_F6F1C_get_meter_choice(), iVar3 == 1)) {
        F_F6E76_meter_show();
      }
    }
    else {
      iVar3 = F_F011E_is_5900_family();
      if ((iVar3 == 1) &&
         (pcVar2 = (char *)F_F010F_get_model_number(),
         pcVar2 == (char *)s_Warning__memory_at_addr_0_modifi_0000_1af4 + 0x18)) {
        F_F5B77_port320_bits1_2(0);
      }
      F_F6F2B_set_meter_allowed(0);
      iVar3 = F_F6ED6_is_meter_on();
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
      F_F6EE5_meter_select((uint)(byte)param_3);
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
  iVar2 = F_F70E1_set_reg_C1_VideoPrinter((uint)(bVar1 & 1));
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


/* ==== F_F3BE6_clear_marks_later_unused f264:15a6 */

void __cdecl16near F_F3BE6_clear_marks_later_unused(void)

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
  DAT_0000_2df4_link_events = 0;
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
      DAT_0000_2dbe_c8_answer = DAT_0000_50d6_reg_20_new;
      DAT_0000_2dbf = DAT_0000_50d7;
      DAT_0000_2dc0 = DAT_0000_50d8_reg_20_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50d8_reg_20_value;
      break;
    case 0xf3d07:
      DAT_0000_2dbe_c8_answer = DAT_0000_50da_reg_21_new;
      DAT_0000_2dbf = DAT_0000_50db;
      DAT_0000_2dc0 = DAT_0000_50dc_reg_21_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50dc_reg_21_value;
      break;
    case 0xf3d1f:
      DAT_0000_2dbe_c8_answer = DAT_0000_50de_reg_22_new;
      DAT_0000_2dbf = DAT_0000_50df;
      DAT_0000_2dc0 = DAT_0000_50e0_reg_22_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50e0_reg_22_value;
      break;
    case 0xf3d37:
      DAT_0000_2dbe_c8_answer = DAT_0000_50e2_reg_23_new;
      DAT_0000_2dbf = DAT_0000_50e3;
      DAT_0000_2dc0 = DAT_0000_50e4_reg_23_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50e4_reg_23_value;
      break;
    case 0xf3d4f:
      DAT_0000_2dbe_c8_answer = DAT_0000_50e6_reg_24_new;
      DAT_0000_2dbf = DAT_0000_50e7;
      DAT_0000_2dc0 = DAT_0000_50e8_reg_24_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50e8_reg_24_value;
      break;
    case 0xf3d67:
      DAT_0000_2dbe_c8_answer = DAT_0000_52b2_reg_25_new;
      DAT_0000_2dbf = DAT_0000_52b3;
      DAT_0000_2dc0 = DAT_0000_52b4_reg_25_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_52b4_reg_25_value;
      break;
    case 0xf3d7f:
      DAT_0000_2dbe_c8_answer = DAT_0000_50ea_reg_30_new;
      DAT_0000_2dbf = DAT_0000_50eb;
      DAT_0000_2dc0 = DAT_0000_50ec_reg_30_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50ec_reg_30_value;
      break;
    case 0xf3d97:
      DAT_0000_2dbe_c8_answer = DAT_0000_50ee_reg_32_new;
      DAT_0000_2dbf = DAT_0000_50ef;
      DAT_0000_2dc0 = DAT_0000_50f0_reg_32_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50f0_reg_32_value;
      break;
    case 0xf3daf:
      DAT_0000_2dbe_c8_answer = DAT_0000_50f2_reg_33_new;
      DAT_0000_2dbf = DAT_0000_50f3;
      DAT_0000_2dc0 = DAT_0000_50f4_reg_33_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50f4_reg_33_value;
      break;
    case 0xf3dc7:
      DAT_0000_2dbe_c8_answer = DAT_0000_50f6_reg_34_new;
      DAT_0000_2dbf = DAT_0000_50f7;
      DAT_0000_2dc0 = DAT_0000_50f8_reg_34_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50f8_reg_34_value;
      break;
    case 0xf3ddf:
      DAT_0000_2dbe_c8_answer = DAT_0000_50fa_reg_35_new;
      DAT_0000_2dbf = DAT_0000_50fb;
      DAT_0000_2dc0 = DAT_0000_50fc_reg_35_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_50fc_reg_35_value;
      break;
    case 0xf3df7:
      DAT_0000_2dbe_c8_answer = DAT_0000_50fe_reg_36_new;
      DAT_0000_2dbf = DAT_0000_50ff;
      DAT_0000_2dc0 = DAT_0000_5100_reg_36_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5100_reg_36_value;
      break;
    case 0xf3e0f:
      DAT_0000_2dbe_c8_answer = DAT_0000_5102_reg_37_new;
      DAT_0000_2dbf = DAT_0000_5103;
      DAT_0000_2dc0 = DAT_0000_5104_reg_37_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5104_reg_37_value;
      break;
    case 0xf3e27:
      DAT_0000_2dbe_c8_answer = DAT_0000_5106_reg_38_new;
      DAT_0000_2dbf = DAT_0000_5107;
      DAT_0000_2dc0 = DAT_0000_5108_reg_38_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5108_reg_38_value;
      break;
    case 0xf3e3f:
      DAT_0000_2dbe_c8_answer = DAT_0000_510a_reg_40_new;
      DAT_0000_2dbf = DAT_0000_510b;
      DAT_0000_2dc0 = DAT_0000_510c_reg_40_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_510c_reg_40_value;
      break;
    case 0xf3e57:
      DAT_0000_2dbe_c8_answer = DAT_0000_510e_reg_41_new;
      DAT_0000_2dbf = DAT_0000_510f;
      DAT_0000_2dc0 = DAT_0000_5110_reg_41_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5110_reg_41_value;
      break;
    case 0xf3e6f:
      DAT_0000_2dbe_c8_answer = DAT_0000_5112_reg_50_new;
      DAT_0000_2dbf = DAT_0000_5113;
      DAT_0000_2dc0 = DAT_0000_5114_reg_50_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5114_reg_50_value;
      break;
    case 0xf3e87:
      DAT_0000_2dbe_c8_answer = DAT_0000_5116_reg_51_new;
      DAT_0000_2dbf = DAT_0000_5117;
      DAT_0000_2dc0 = DAT_0000_5118_reg_51_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5118_reg_51_value;
      break;
    case 0xf3e9f:
      DAT_0000_2dbe_c8_answer = DAT_0000_511a_reg_52_new;
      DAT_0000_2dbf = DAT_0000_511b;
      DAT_0000_2dc0 = DAT_0000_511c_reg_52_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_511c_reg_52_value;
      break;
    case 0xf3eb7:
      DAT_0000_2dbe_c8_answer = DAT_0000_511e_reg_53_new;
      DAT_0000_2dbf = DAT_0000_511f;
      DAT_0000_2dc0 = DAT_0000_5121;
      DAT_0000_2dc1 = DAT_0000_5120_reg_53_value;
      break;
    case 0xf3ecf:
      DAT_0000_2dbe_c8_answer = DAT_0000_5122_reg_60_new;
      DAT_0000_2dbf = DAT_0000_5123;
      DAT_0000_2dc0 = DAT_0000_5124_reg_60_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5124_reg_60_value;
      break;
    case 0xf3ee7:
      DAT_0000_2dbe_c8_answer = DAT_0000_5126_reg_61_new;
      DAT_0000_2dbf = DAT_0000_5127;
      DAT_0000_2dc0 = DAT_0000_5128_reg_61_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5128_reg_61_value;
      break;
    case 0xf3eff:
      DAT_0000_2dbe_c8_answer = DAT_0000_512a_reg_62_new;
      DAT_0000_2dbf = DAT_0000_512b;
      DAT_0000_2dc0 = DAT_0000_512c_reg_62_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_512c_reg_62_value;
      break;
    case 0xf3f17:
      DAT_0000_2dbe_c8_answer = DAT_0000_512e_reg_63_new;
      DAT_0000_2dbf = DAT_0000_512f;
      DAT_0000_2dc0 = DAT_0000_5130_reg_63_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5130_reg_63_value;
      break;
    case 0xf3f2f:
      DAT_0000_2dbe_c8_answer = DAT_0000_5132_reg_64_new;
      DAT_0000_2dbf = DAT_0000_5133;
      DAT_0000_2dc0 = DAT_0000_5134_reg_64_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5134_reg_64_value;
      break;
    case 0xf3f47:
      DAT_0000_2dbe_c8_answer = DAT_0000_5136_reg_65_new;
      DAT_0000_2dbf = DAT_0000_5137;
      DAT_0000_2dc0 = DAT_0000_5138_reg_65_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5138_reg_65_value;
      break;
    case 0xf3f5f:
      DAT_0000_2dbe_c8_answer = DAT_0000_513a_reg_70_new;
      DAT_0000_2dbf = DAT_0000_513b;
      DAT_0000_2dc0 = DAT_0000_513c_reg_70_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_513c_reg_70_value;
      break;
    case 0xf3f77:
      DAT_0000_2dbe_c8_answer = DAT_0000_513e_reg_71_new;
      DAT_0000_2dbf = DAT_0000_513f;
      DAT_0000_2dc0 = DAT_0000_5140_reg_71_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5140_reg_71_value;
      break;
    case 0xf3f8f:
      DAT_0000_2dbe_c8_answer = DAT_0000_5142_reg_80_new;
      DAT_0000_2dbf = DAT_0000_5143;
      DAT_0000_2dc0 = DAT_0000_5144_reg_80_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5144_reg_80_value;
      break;
    case 0xf3fa7:
      DAT_0000_2dbe_c8_answer = DAT_0000_5146_reg_81_new;
      DAT_0000_2dbf = DAT_0000_5147;
      DAT_0000_2dc0 = DAT_0000_5148_reg_81_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5148_reg_81_value;
      break;
    case 0xf3fbf:
      DAT_0000_2dbe_c8_answer = DAT_0000_514a_reg_82_new;
      DAT_0000_2dbf = DAT_0000_514b;
      DAT_0000_2dc0 = DAT_0000_514c_reg_82_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_514c_reg_82_value;
      break;
    case 0xf3fd7:
      DAT_0000_2dbe_c8_answer = DAT_0000_514e_reg_83_new;
      DAT_0000_2dbf = DAT_0000_514f;
      DAT_0000_2dc0 = DAT_0000_5150_reg_83_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5150_reg_83_value;
      break;
    case 0xf3fee:
      DAT_0000_2dbe_c8_answer = DAT_0000_5152_reg_84_new;
      DAT_0000_2dbf = DAT_0000_5153;
      DAT_0000_2dc0 = DAT_0000_5154_reg_84_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5154_reg_84_value;
      break;
    case 0xf4005:
      DAT_0000_2dbe_c8_answer = DAT_0000_5156_reg_85_new;
      DAT_0000_2dbf = DAT_0000_5157;
      DAT_0000_2dc0 = DAT_0000_5158_reg_85_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5158_reg_85_value;
      break;
    case 0xf401c:
      DAT_0000_2dbe_c8_answer = DAT_0000_515a_reg_86_new;
      DAT_0000_2dbf = DAT_0000_515b;
      DAT_0000_2dc0 = DAT_0000_515c_reg_86_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_515c_reg_86_value;
      break;
    case 0xf4033:
      DAT_0000_2dbe_c8_answer = DAT_0000_515e_reg_87_new;
      DAT_0000_2dbf = DAT_0000_515f;
      DAT_0000_2dc0 = DAT_0000_5160_reg_87_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_5160_reg_87_value;
      break;
    case 0xf404a:
      DAT_0000_2dbe_c8_answer = DAT_0000_52ca_reg_8C_new;
      DAT_0000_2dbf = DAT_0000_52cb;
      DAT_0000_2dc0 = DAT_0000_52cc_reg_8C_value._1_1_;
      DAT_0000_2dc1 = (undefined1)DAT_0000_52cc_reg_8C_value;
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
      DAT_0000_2dc2_c6_answer = DAT_0000_50be_reg_10_new;
      DAT_0000_2dc3 = DAT_0000_50bf;
      DAT_0000_2dc4 = DAT_0000_50c0_reg_10_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50c0_reg_10_value;
      break;
    case 0xf40e1:
      DAT_0000_2dc2_c6_answer = DAT_0000_50c2_reg_11_new;
      DAT_0000_2dc3 = DAT_0000_50c3;
      DAT_0000_2dc4 = DAT_0000_50c4_reg_11_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50c4_reg_11_value;
      break;
    case 0xf40f9:
      DAT_0000_2dc2_c6_answer = DAT_0000_50c6_reg_12_new;
      DAT_0000_2dc3 = DAT_0000_50c7;
      DAT_0000_2dc4 = DAT_0000_50c8_reg_12_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50c8_reg_12_value;
      break;
    case 0xf4111:
      DAT_0000_2dc2_c6_answer = DAT_0000_50ca_reg_13_new;
      DAT_0000_2dc3 = DAT_0000_50cb;
      DAT_0000_2dc4 = DAT_0000_50cc_reg_13_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50cc_reg_13_value;
      break;
    case 0xf4128:
      DAT_0000_2dc2_c6_answer = DAT_0000_50ce_reg_14_new;
      DAT_0000_2dc3 = DAT_0000_50cf;
      DAT_0000_2dc4 = DAT_0000_50d0_reg_14_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50d0_reg_14_value;
      break;
    case 0xf413f:
      DAT_0000_2dc2_c6_answer = DAT_0000_50d2_reg_15_new;
      DAT_0000_2dc3 = DAT_0000_50d3;
      DAT_0000_2dc4 = DAT_0000_50d4_reg_15_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_50d4_reg_15_value;
      break;
    case 0xf4156:
      DAT_0000_2dc2_c6_answer = DAT_0000_523e_reg_16_new;
      DAT_0000_2dc3 = DAT_0000_523f;
      DAT_0000_2dc4 = DAT_0000_5240_reg_16_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_5240_reg_16_value;
      break;
    case 0xf416d:
      DAT_0000_2dc2_c6_answer = DAT_0000_52b6_reg_1A_new;
      DAT_0000_2dc3 = DAT_0000_52b7;
      DAT_0000_2dc4 = DAT_0000_52b8_reg_1A_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_52b8_reg_1A_value;
      break;
    case 0xf4184:
      DAT_0000_2dc2_c6_answer = DAT_0000_52de_reg_1B_new;
      DAT_0000_2dc3 = DAT_0000_52df;
      DAT_0000_2dc4 = DAT_0000_52e0_reg_1B_value._1_1_;
      DAT_0000_2dc5 = (undefined1)DAT_0000_52e0_reg_1B_value;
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
    DAT_0000_2dc6_c7_answer = 0;
    DAT_0000_2dc7 = (DAT_0000_5094_reg_03_value & 4) != 0;
    DAT_0000_2dc8 = DAT_0000_5245;
    DAT_0000_2dc9 = DAT_0000_5244_reg_19_value;
    DAT_0000_2dca = DAT_0000_5249;
    DAT_0000_2dcb = DAT_0000_5248_reg_E9_value;
    DAT_0000_2dcc = DAT_0000_524d;
    DAT_0000_2dcd = DAT_0000_524c_reg_EA_value;
    DAT_0000_2dce = DAT_0000_5251;
    DAT_0000_2dcf = DAT_0000_5250_reg_EB_value;
    DAT_0000_2dd0 = DAT_0000_5255;
    DAT_0000_2dd1 = DAT_0000_5254_reg_EC_value;
    DAT_0000_2dd2 = DAT_0000_5259;
    DAT_0000_2dd3 = DAT_0000_5258_reg_ED_value;
    DAT_0000_2dd4 = DAT_0000_525d;
    DAT_0000_2dd5 = DAT_0000_525c_reg_EE_value;
    DAT_0000_2dd6 = DAT_0000_5261;
    DAT_0000_2dd7 = DAT_0000_5260_reg_EF_value;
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
      DAT_0000_2dd8_c4_answer = DAT_0000_5086_reg_00_new;
      DAT_0000_2dd9 = DAT_0000_5087;
      DAT_0000_2dda = DAT_0000_5088_reg_00_value._1_1_;
      DAT_0000_2ddb = (undefined1)DAT_0000_5088_reg_00_value;
      break;
    case 0xf42ce:
      DAT_0000_2dd8_c4_answer = DAT_0000_508a_reg_01_new;
      DAT_0000_2dd9 = DAT_0000_508b;
      DAT_0000_2dda = DAT_0000_508c_reg_01_value._1_1_;
      DAT_0000_2ddb = (undefined1)DAT_0000_508c_reg_01_value;
      break;
    case 0xf42e5:
      DAT_0000_2dd8_c4_answer = DAT_0000_508e_reg_02_new;
      DAT_0000_2dd9 = DAT_0000_508f;
      DAT_0000_2dda = DAT_0000_5091;
      DAT_0000_2ddb = DAT_0000_5090_reg_02_value;
      break;
    case 0xf42fc:
      DAT_0000_2dd8_c4_answer = DAT_0000_5092_reg_03_new;
      DAT_0000_2dd9 = DAT_0000_5093;
      DAT_0000_2dda = DAT_0000_5095;
      DAT_0000_2ddb = DAT_0000_5094_reg_03_value;
      break;
    case 0xf4313:
      DAT_0000_2dd8_c4_answer = DAT_0000_50ba_reg_0F_new;
      DAT_0000_2dd9 = DAT_0000_50bb;
      DAT_0000_2dda = DAT_0000_50bc_reg_0F_value._1_1_;
      DAT_0000_2ddb = (undefined1)DAT_0000_50bc_reg_0F_value;
      break;
    case 0xf432a:
      DAT_0000_2dd8_c4_answer = DAT_0000_52da_reg_0E_new;
      DAT_0000_2dd9 = DAT_0000_52db;
      DAT_0000_2dda = DAT_0000_52dd;
      DAT_0000_2ddb = DAT_0000_52dc_reg_0E_value;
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
      DAT_0000_2ddc_c5_answer = DAT_0000_5096_reg_04_new;
      DAT_0000_2ddd = DAT_0000_5097;
      DAT_0000_2dde = DAT_0000_5099;
      DAT_0000_2ddf = DAT_0000_5098_reg_04_value;
      break;
    case 0xf43ca:
      DAT_0000_2ddc_c5_answer = DAT_0000_509a_reg_05_new;
      DAT_0000_2ddd = DAT_0000_509b;
      DAT_0000_2dde = DAT_0000_509d;
      DAT_0000_2ddf = DAT_0000_509c_reg_05_value;
      break;
    case 0xf43e2:
      DAT_0000_2ddc_c5_answer = DAT_0000_509e_reg_06_new;
      DAT_0000_2ddd = DAT_0000_509f;
      DAT_0000_2dde = DAT_0000_50a1;
      DAT_0000_2ddf = DAT_0000_50a0_reg_06_value;
      break;
    case 0xf43fa:
      DAT_0000_2ddc_c5_answer = DAT_0000_50a2_reg_07_new;
      DAT_0000_2ddd = DAT_0000_50a3;
      DAT_0000_2dde = DAT_0000_50a4_reg_07_value._1_1_;
      DAT_0000_2ddf = (undefined1)DAT_0000_50a4_reg_07_value;
      break;
    case 0xf4412:
      DAT_0000_2ddc_c5_answer = DAT_0000_50a6_reg_08_new;
      DAT_0000_2ddd = DAT_0000_50a7;
      DAT_0000_2dde = DAT_0000_50a9;
      DAT_0000_2ddf = DAT_0000_50a8_reg_08_value;
      break;
    case 0xf442a:
      DAT_0000_2ddc_c5_answer = DAT_0000_50aa_reg_09_new;
      DAT_0000_2ddd = DAT_0000_50ab;
      DAT_0000_2dde = DAT_0000_50ad;
      DAT_0000_2ddf = DAT_0000_50ac_reg_09_value;
      break;
    case 0xf4441:
      DAT_0000_2ddc_c5_answer = DAT_0000_50ae_reg_0A_new;
      DAT_0000_2ddd = DAT_0000_50af;
      DAT_0000_2dde = DAT_0000_50b1;
      DAT_0000_2ddf = DAT_0000_50b0_reg_0A_value;
      break;
    case 0xf4458:
      DAT_0000_2ddc_c5_answer = DAT_0000_50b2_reg_0B_new;
      DAT_0000_2ddd = DAT_0000_50b3;
      DAT_0000_2dde = DAT_0000_50b5;
      DAT_0000_2ddf = DAT_0000_50b4_reg_0B_value;
      break;
    case 0xf446f:
      iVar2 = 100;
      uVar1 = F_F91EB_lv_table_ptr();
      F_F245C_dma_setup(0,uVar1,in_DX,iVar2);
      F_F2556_scsi_data_phase(0,100);
      F_F25CD_scsi_run_transfer();
      F_F244A_scsi_set_status(0);
      F_F4B6B_set_reg_4B_LvTableEnd();
      return;
    case 0xf44a4:
      DAT_0000_2ddc_c5_answer = DAT_0000_52ae_reg_4B_new;
      DAT_0000_2ddd = DAT_0000_52af;
      DAT_0000_2dde = DAT_0000_52b0_reg_4B_value._1_1_;
      DAT_0000_2ddf = (undefined1)DAT_0000_52b0_reg_4B_value;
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
      DAT_0000_2de0_ca_answer = DAT_0000_5162_reg_90_new;
      DAT_0000_2de1 = DAT_0000_5163;
      DAT_0000_2de2 = DAT_0000_5164_reg_90_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_5164_reg_90_value;
      break;
    case 0xf4549:
      DAT_0000_2de0_ca_answer = DAT_0000_5166_reg_91_new;
      DAT_0000_2de1 = DAT_0000_5167;
      DAT_0000_2de2 = DAT_0000_5168_reg_91_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_5168_reg_91_value;
      break;
    case 0xf4561:
      DAT_0000_2de0_ca_answer = DAT_0000_516a_reg_92_new;
      DAT_0000_2de1 = DAT_0000_516b;
      DAT_0000_2de2 = DAT_0000_516c_reg_92_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_516c_reg_92_value;
      break;
    case 0xf4579:
      DAT_0000_2de0_ca_answer = DAT_0000_51b6_reg_93_new;
      DAT_0000_2de1 = DAT_0000_51b7;
      DAT_0000_2de2 = DAT_0000_51b8_reg_93_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_51b8_reg_93_value;
      break;
    case 0xf4591:
      DAT_0000_2de0_ca_answer = DAT_0000_51ce_reg_94_new;
      DAT_0000_2de1 = DAT_0000_51cf;
      DAT_0000_2de2 = DAT_0000_51d0_reg_94_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_51d0_reg_94_value;
      break;
    case 0xf45a9:
      DAT_0000_2de0_ca_answer = DAT_0000_5236_reg_BD_new;
      DAT_0000_2de1 = DAT_0000_5237;
      DAT_0000_2de2 = DAT_0000_5238_reg_BD_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_5238_reg_BD_value;
      break;
    case 0xf45c1:
      DAT_0000_2de0_ca_answer = DAT_0000_528a_reg_C7_new;
      DAT_0000_2de1 = DAT_0000_528b;
      DAT_0000_2de2 = DAT_0000_528d;
      DAT_0000_2de3 = DAT_0000_528c_reg_C7_value;
      break;
    case 0xf45d9:
      DAT_0000_2de0_ca_answer = DAT_0000_528e_reg_C8_new;
      DAT_0000_2de1 = DAT_0000_528f;
      DAT_0000_2de2 = DAT_0000_5291;
      DAT_0000_2de3 = DAT_0000_5290_reg_C8_value;
      break;
    case 0xf45f1:
      DAT_0000_2de0_ca_answer = DAT_0000_5292_reg_C9_new;
      DAT_0000_2de1 = DAT_0000_5293;
      DAT_0000_2de2 = DAT_0000_5295;
      DAT_0000_2de3 = DAT_0000_5294_reg_C9_value;
      break;
    case 0xf4609:
      DAT_0000_2de0_ca_answer = DAT_0000_5296_reg_CA_new;
      DAT_0000_2de1 = DAT_0000_5297;
      DAT_0000_2de2 = DAT_0000_5299;
      DAT_0000_2de3 = DAT_0000_5298_reg_CA_value;
      break;
    case 0xf4621:
      DAT_0000_2de0_ca_answer = DAT_0000_529a_reg_CB_new;
      DAT_0000_2de1 = DAT_0000_529b;
      DAT_0000_2de2 = DAT_0000_529d;
      DAT_0000_2de3 = DAT_0000_529c_reg_CB_value;
      break;
    case 0xf4638:
      DAT_0000_2de0_ca_answer = DAT_0000_529e_reg_CC_new;
      DAT_0000_2de1 = DAT_0000_529f;
      DAT_0000_2de2 = DAT_0000_52a1;
      DAT_0000_2de3 = DAT_0000_52a0_reg_CC_value;
      break;
    case 0xf464f:
      DAT_0000_2de0_ca_answer = 0;
      DAT_0000_2de1 = 0;
      DAT_0000_2de2 = 0;
      uVar1 = F_F9727_get_holder();
      DAT_0000_2de3 = (undefined1)uVar1;
      break;
    case 0xf4665:
      DAT_0000_2de0_ca_answer = DAT_0000_52ce_reg_96_new;
      DAT_0000_2de1 = DAT_0000_52cf;
      DAT_0000_2de2 = DAT_0000_52d0_reg_96_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_52d0_reg_96_value;
      break;
    case 0xf467c:
      DAT_0000_2de0_ca_answer = DAT_0000_52d2_reg_97_new;
      DAT_0000_2de1 = DAT_0000_52d3;
      DAT_0000_2de2 = DAT_0000_52d4_reg_97_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_52d4_reg_97_value;
      break;
    case 0xf4693:
      DAT_0000_2de0_ca_answer = DAT_0000_52d6_reg_98_new;
      DAT_0000_2de1 = DAT_0000_52d7;
      DAT_0000_2de2 = DAT_0000_52d8_reg_98_value._1_1_;
      DAT_0000_2de3 = (undefined1)DAT_0000_52d8_reg_98_value;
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
    DAT_0000_2de4_cb_answer = DAT_0000_52be_reg_E5_new;
    DAT_0000_2de5 = DAT_0000_52bf;
    DAT_0000_2de6 = DAT_0000_52c1;
    DAT_0000_2de7 = DAT_0000_52c0_reg_E5_value;
  }
  else if (param_1._1_1_ == -0x19) {
    DAT_0000_2de4_cb_answer = DAT_0000_52c6_reg_E7_new;
    DAT_0000_2de5 = DAT_0000_52c7;
    DAT_0000_2de6 = DAT_0000_52c9;
    DAT_0000_2de7 = DAT_0000_52c8_reg_E7_value;
  }
  else if (param_1._1_1_ == -0x1a) {
    puVar1 = (undefined1 *)&DAT_0000_2df4_link_events;
    goto LAB_f000_4740;
  }
  puVar1 = (undefined1 *)&DAT_0000_2de4_cb_answer;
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
    DAT_0000_2de8_cc_answer = 0;
    DAT_0000_2de9 = 2;
    uVar1 = F_F6F1C_get_meter_choice();
    DAT_0000_2dea = (undefined1)((uint)uVar1 >> 8);
    uVar1 = F_F6F1C_get_meter_choice();
    DAT_0000_2deb = (undefined1)uVar1;
  }
  else if (param_1._1_1_ == -0x80) {
    DAT_0000_2de8_cc_answer = 2;
    DAT_0000_2de9 = 0x60;
    DAT_0000_2dea = 0;
    DAT_0000_2deb = 0x98;
  }
  else if (param_1._1_1_ == -0x7f) {
    DAT_0000_2de8_cc_answer = 0;
    DAT_0000_2de9 = 0;
    uVar1 = F_F010F_get_model_number();
    DAT_0000_2dea = (undefined1)((uint)uVar1 >> 8);
    uVar1 = F_F010F_get_model_number();
    DAT_0000_2deb = (undefined1)uVar1;
  }
  else {
    DAT_0000_2de8_cc_answer = 0;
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
      DAT_0000_2dec_ce_answer = DAT_0000_51de_reg_F0_new;
      DAT_0000_2ded = DAT_0000_51df;
      DAT_0000_2dee = DAT_0000_51e0_reg_F0_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51e0_reg_F0_value;
      break;
    case 0xf4894:
      DAT_0000_2dec_ce_answer = DAT_0000_51e2_reg_F1_new;
      DAT_0000_2ded = DAT_0000_51e3;
      DAT_0000_2dee = DAT_0000_51e4_reg_F1_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51e4_reg_F1_value;
      break;
    case 0xf48ac:
      DAT_0000_2dec_ce_answer = DAT_0000_51e6_reg_C2_new;
      DAT_0000_2ded = DAT_0000_51e7;
      DAT_0000_2dee = DAT_0000_51e8_reg_C2_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51e8_reg_C2_value;
      break;
    case 0xf48c4:
      DAT_0000_2dec_ce_answer = DAT_0000_51ea_reg_C3_new;
      DAT_0000_2ded = DAT_0000_51eb;
      DAT_0000_2dee = DAT_0000_51ec_reg_C3_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51ec_reg_C3_value;
      break;
    case 0xf48dc:
      DAT_0000_2dec_ce_answer = DAT_0000_51ee_reg_C4_new;
      DAT_0000_2ded = DAT_0000_51ef;
      DAT_0000_2dee = DAT_0000_51f0_reg_C4_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51f0_reg_C4_value;
      break;
    case 0xf48f4:
      DAT_0000_2dec_ce_answer = DAT_0000_51f2_reg_C5_new;
      DAT_0000_2ded = DAT_0000_51f3;
      DAT_0000_2dee = DAT_0000_51f5;
      DAT_0000_2def = DAT_0000_51f4_reg_C5_value;
      break;
    case 0xf490c:
      DAT_0000_2dec_ce_answer = DAT_0000_51fa_reg_F3_new;
      DAT_0000_2ded = DAT_0000_51fb;
      DAT_0000_2dee = DAT_0000_51fc_reg_F3_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_51fc_reg_F3_value;
      break;
    case 0xf4924:
      DAT_0000_2dec_ce_answer = DAT_0000_51fe_reg_F2_new;
      DAT_0000_2ded = DAT_0000_51ff;
      DAT_0000_2dee = DAT_0000_5200_reg_F2_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_5200_reg_F2_value;
      break;
    case 0xf493c:
      DAT_0000_2dec_ce_answer = DAT_0000_5202_reg_F4_new;
      DAT_0000_2ded = DAT_0000_5203;
      DAT_0000_2dee = DAT_0000_5204_reg_F4_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_5204_reg_F4_value;
      break;
    case 0xf4954:
      DAT_0000_2dec_ce_answer = DAT_0000_5206_reg_D3_new;
      DAT_0000_2ded = DAT_0000_5207;
      DAT_0000_2dee = DAT_0000_5208_reg_D3_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_5208_reg_D3_value;
      break;
    case 0xf496c:
      DAT_0000_2dec_ce_answer = DAT_0000_52e2_reg_BE_new;
      DAT_0000_2ded = DAT_0000_52e3;
      DAT_0000_2dee = DAT_0000_52e4_reg_BE_value._1_1_;
      DAT_0000_2def = (undefined1)DAT_0000_52e4_reg_BE_value;
      break;
    case 0xf4983:
      F_F9356_cdb_CE_80_spot_texts(param_1,param_2,(byte)param_3);
      return;
    case 0xf499f:
      DAT_0000_2dec_ce_answer = 0;
      DAT_0000_2ded = 0;
      F_F94C7_get_semdata_ready();
      DAT_0000_2dee = extraout_AH;
      DAT_0000_2def = F_F94C7_get_semdata_ready();
      break;
    case 0xf49bc:
      DAT_0000_2dec_ce_answer = 0;
      DAT_0000_2ded = 0;
      F_F9648_get_autodata_ready();
      DAT_0000_2dee = extraout_AH_00;
      DAT_0000_2def = F_F9648_get_autodata_ready();
      break;
    case 0xf49d9:
      DAT_0000_2dec_ce_answer = 0;
      DAT_0000_2ded = 0;
      uVar2 = F_F96C1_get_autodata_size();
      DAT_0000_2dee = (undefined1)((uint)uVar2 >> 8);
      uVar2 = F_F96C1_get_autodata_size();
      DAT_0000_2def = (undefined1)uVar2;
    }
  }
  F_F245C_dma_setup(0,0x29ec,0x40,param_3 & 0xff);
  F_F2556_scsi_data_phase(0,param_3 & 0xff);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F4A2D_cdb_D4_D5_read_buffer f264:23ed */

void __cdecl16far
F_F4A2D_cdb_D4_D5_read_buffer(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
       undefined2 param_5)

{
  if (param_1._1_1_ == -0x7e) {
    F_F945F_cdb_D5_82_read_auto_data();
  }
  else if (param_1._1_1_ == -0x7c) {
    F_F9659_cdb_D5_84_read_auto_data();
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
  
  puVar1 = F_F0000_version_table_ptr();
  F_F245C_dma_setup(0,(uint)(puVar1 + (param_1 >> 8) * 0xc),in_DX,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F4B1C_set_FB_evac_request f264:24dc */

undefined2 __cdecl16far F_F4B1C_set_FB_evac_request(void)

{
  DAT_0000_5282_reg_FB_new = 1;
  DAT_0000_5283 = 0xfb;
  DAT_0000_5284_reg_FB_value = 0;
  return 1;
}


/* ==== F_F4B3B_set_reg_07_quietly f264:24fb */

void __cdecl16far F_F4B3B_set_reg_07_quietly(undefined2 param_1)

{
  DAT_0000_50a4_reg_07_value = param_1;
  return;
}


/* ==== F_F4B4D_get_reg_07_ManualPressure f264:250d */

undefined2 __cdecl16far F_F4B4D_get_reg_07_ManualPressure(void)

{
  return DAT_0000_50a4_reg_07_value;
}


/* ==== F_F4B5C_get_reg_0B_unused f264:251c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16far F_F4B5C_get_reg_0B_unused(void)

{
  return _DAT_0000_50b4_reg_0B_value;
}


/* ==== F_F4B6B_set_reg_4B_LvTableEnd f264:252b */

undefined2 __cdecl16far F_F4B6B_set_reg_4B_LvTableEnd(void)

{
  DAT_0000_52ae_reg_4B_new = 1;
  DAT_0000_52af = 0x4b;
  DAT_0000_52b0_reg_4B_value = 0;
  return 1;
}


/* ==== F_F4B8A_set_reg_64_unused f264:254a */
/* BRANCH LOST at F264:256F (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f4bb0) overlaps instruction at (ram,0x000f4baf)
    */

undefined2 __cdecl16far F_F4B8A_set_reg_64_unused(undefined2 param_1)

{
  DAT_0000_5132_reg_64_new = 1;
  DAT_0000_5133 = 100;
  DAT_0000_5134_reg_64_value = param_1;
  return 1;
}


/* ==== F_F4BB5_set_reg_65_unused f264:2575 */
/* BRANCH LOST at F264:259A (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f4bdb) overlaps instruction at (ram,0x000f4bda)
    */

undefined2 __cdecl16far F_F4BB5_set_reg_65_unused(undefined2 param_1)

{
  DAT_0000_5136_reg_65_new = 1;
  DAT_0000_5137 = 0x65;
  DAT_0000_5138_reg_65_value = param_1;
  return 1;
}


/* ==== F_F4BE0_set_reg_D0_V_BLK f264:25a0 */

void __cdecl16far F_F4BE0_set_reg_D0_V_BLK(void)

{
  DAT_0000_51ca_reg_D0_new = 1;
  DAT_0000_51cb = 0xd0;
  DAT_0000_51cc_reg_D0_value = 1;
  return;
}


/* ==== F_F4BFC_mark_something_new f264:25bc */

void __cdecl16far F_F4BFC_mark_something_new(void)

{
  DAT_0000_04ca_something_new = 1;
  return;
}


/* ==== F_F4C0D_is_something_new f264:25cd */

undefined1 __cdecl16far F_F4C0D_is_something_new(void)

{
  return DAT_0000_04ca_something_new;
}


/* ==== F_F4C1E_clear_new_marks f264:25de */

void __cdecl16far F_F4C1E_clear_new_marks(void)

{
  undefined1 *local_a;
  int local_4;
  
  local_a = &DAT_0000_5086_reg_00_new;
  for (local_4 = 0; local_4 < 0x98; local_4 = local_4 + 1) {
    *local_a = 0;
    local_a = (undefined1 *)CONCAT22(local_a._2_2_,(undefined1 *)local_a + 4);
  }
  DAT_0000_04ca_something_new = 0;
  return;
}


/* ==== F_F4C5E_answer_evac_request f264:261e */

void __cdecl16far F_F4C5E_answer_evac_request(void)

{
  int iVar1;
  
  iVar1 = F_F70D2_get_pc_alive();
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
  
  iVar1 = F_F70D2_get_pc_alive();
  if (iVar1 == 1) {
    F_F70C0_set_pc_alive(0);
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


/* ==== F_F502B_lut_hold f4cb:037b */

void __cdecl16far F_F502B_lut_hold(void)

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
    DAT_0000_2e12_memory_mode = 0;
  }
  else if (param_1 == 1) {
    F_F57FE_port218_bit3_on();
    DAT_0000_2e12_memory_mode = 1;
  }
  return;
}


/* ==== F_F51DF_get_memory_mode f4cb:052f */

undefined2 __cdecl16far F_F51DF_get_memory_mode(void)

{
  return DAT_0000_2e12_memory_mode;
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
  if (DAT_0000_0542_text_attribute != 0) {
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
    if (DAT_0000_0542_text_attribute != 0) {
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
    if (DAT_0000_0542_text_attribute != 0) {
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
  DAT_0000_0542_text_attribute = param_1;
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
  
  if ((DAT_0000_2e1a_freeze_pending == 1) && (bVar1 = in(0xf800), (bVar1 & 0x80) == 0)) {
    F_F5694_frame_interrupt_on();
    DAT_0000_2e1a_freeze_pending = 0;
  }
  return;
}


/* ==== F_F56E5_set_freeze_pending f4cb:0a35 */

void __cdecl16far F_F56E5_set_freeze_pending(undefined2 param_1)

{
  DAT_0000_2e1a_freeze_pending = param_1;
  return;
}


/* ==== F_F56F7_frame_end_report f4cb:0a47 */

void __cdecl16far F_F56F7_frame_end_report(void)

{
  if (DAT_0000_2e1c_frame_ended == 1) {
    F_F4BE0_set_reg_D0_V_BLK();
    F_F4BFC_mark_something_new();
    DAT_0000_2e1c_frame_ended = 0;
  }
  return;
}


/* ==== F_F571A_set_frame_end_flag f4cb:0a6a */

void __cdecl16far F_F571A_set_frame_end_flag(undefined2 param_1)

{
  DAT_0000_2e1c_frame_ended = param_1;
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
  DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy | 1;
  out(0x218,DAT_0000_2e16_port218_copy);
  return DAT_0000_2e16_port218_copy;
}


/* ==== F_F57B6_port218_bit0_off f4cb:0b06 */

byte __cdecl16far F_F57B6_port218_bit0_off(void)

{
  DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0xfe;
  out(0x218,DAT_0000_2e16_port218_copy);
  return DAT_0000_2e16_port218_copy;
}


/* ==== F_F57CE_port218_bit1_off f4cb:0b1e */

byte __cdecl16far F_F57CE_port218_bit1_off(void)

{
  DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0xfd;
  out(0x218,DAT_0000_2e16_port218_copy);
  return DAT_0000_2e16_port218_copy;
}


/* ==== F_F57E6_port218_bit1_on f4cb:0b36 */

byte __cdecl16far F_F57E6_port218_bit1_on(void)

{
  DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy | 2;
  out(0x218,DAT_0000_2e16_port218_copy);
  return DAT_0000_2e16_port218_copy;
}


/* ==== F_F57FE_port218_bit3_on f4cb:0b4e */

byte __cdecl16far F_F57FE_port218_bit3_on(void)

{
  DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy | 8;
  out(0x218,DAT_0000_2e16_port218_copy);
  return DAT_0000_2e16_port218_copy;
}


/* ==== F_F5816_port218_bit3_off f4cb:0b66 */

byte __cdecl16far F_F5816_port218_bit3_off(void)

{
  DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0xf7;
  out(0x218,DAT_0000_2e16_port218_copy);
  return DAT_0000_2e16_port218_copy;
}


/* ==== F_F582E_get_scan_mode f4cb:0b7e */

undefined2 __cdecl16far F_F582E_get_scan_mode(void)

{
  return DAT_0000_2e14_scan_mode;
}


/* ==== F_F583D_set_scan_mode f4cb:0b8d */

uint __cdecl16far F_F583D_set_scan_mode(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  DAT_0000_2e14_scan_mode = param_1;
  if (0x10 < param_1) {
    return param_1;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(param_1 * 2 + 0xbae)) {
  case 0xf5880:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0xe0;
    out(0x218,DAT_0000_2e16_port218_copy);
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
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f;
    out(0x218,DAT_0000_2e16_port218_copy);
    F_F5B30_is_mains_60Hz();
    iVar1 = F_F9A79_get_emp_mode();
    if (iVar1 == 0) {
      uVar2 = 0xc;
      break;
    }
    goto LAB_f000_5a22;
  case 0xf58cf:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f;
    out(0x218,DAT_0000_2e16_port218_copy);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0x51;
    }
    else {
      uVar2 = 0x55;
    }
    break;
  case 0xf58ef:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0x20;
    goto LAB_f000_58f9;
  case 0xf5914:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0x20;
    out(0x218,DAT_0000_2e16_port218_copy);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0xe2;
    }
    else {
      uVar2 = 0xe6;
    }
    break;
  case 0xf5939:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0x60;
    out(0x218,DAT_0000_2e16_port218_copy);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0xeb;
    }
    else {
      uVar2 = 0xef;
    }
    break;
  case 0xf595e:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0x80;
LAB_f000_58f9:
    out(0x218,DAT_0000_2e16_port218_copy);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0x9a;
    }
    else {
      uVar2 = 0x9e;
    }
    break;
  case 0xf596a:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f;
    out(0x218,DAT_0000_2e16_port218_copy);
    F_F5B30_is_mains_60Hz();
    uVar2 = 0xc;
    break;
  case 0xf598a:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0x20;
    out(0x218,DAT_0000_2e16_port218_copy);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 10;
    }
    else {
      uVar2 = 0xe;
    }
    break;
  case 0xf59ad:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0x60;
    out(0x218,DAT_0000_2e16_port218_copy);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0xb;
    }
    else {
      uVar2 = 0xf;
    }
    break;
  case 0xf59d0:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0x20;
    out(0x218,DAT_0000_2e16_port218_copy);
    iVar1 = F_F5B30_is_mains_60Hz();
    if (iVar1 == 0) {
      uVar2 = 0x52;
    }
    else {
      uVar2 = 0x56;
    }
    break;
  case 0xf59f3:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f | 0xe0;
    out(0x218,DAT_0000_2e16_port218_copy);
    F_F5B30_is_mains_60Hz();
    uVar2 = 0x30;
    break;
  case 0xf5a10:
    DAT_0000_2e16_port218_copy = DAT_0000_2e16_port218_copy & 0x1f;
    out(0x218,DAT_0000_2e16_port218_copy);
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
  DAT_0000_2e17_port210_copy = DAT_0000_2e17_port210_copy & 0xf0 | param_1 & 0xf;
  out(0x210,DAT_0000_2e17_port210_copy);
  return DAT_0000_2e17_port210_copy;
}


/* ==== F_F5A4D_port210_bit7 f4cb:0d9d */

byte __cdecl16far F_F5A4D_port210_bit7(char param_1)

{
  if (param_1 == '\0') {
    DAT_0000_2e17_port210_copy = DAT_0000_2e17_port210_copy & 0x7f;
  }
  else {
    DAT_0000_2e17_port210_copy = DAT_0000_2e17_port210_copy | 0x80;
  }
  out(0x210,DAT_0000_2e17_port210_copy);
  return DAT_0000_2e17_port210_copy;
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
  DAT_0000_2e1e_mains_60hz = param_1;
  return;
}


/* ==== F_F5B30_is_mains_60Hz f4cb:0e80 */

undefined2 __cdecl16far F_F5B30_is_mains_60Hz(void)

{
  return DAT_0000_2e1e_mains_60hz;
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
    DAT_0000_2e18_port320_copy = DAT_0000_2e18_port320_copy | 0x80;
  }
  else {
    DAT_0000_2e18_port320_copy = DAT_0000_2e18_port320_copy & 0x7f;
  }
  out(800,DAT_0000_2e18_port320_copy);
  return DAT_0000_2e18_port320_copy;
}


/* ==== F_F5B77_port320_bits1_2 f4cb:0ec7 */

byte __cdecl16far F_F5B77_port320_bits1_2(int param_1)

{
  if (param_1 == 0) {
    DAT_0000_2e18_port320_copy = DAT_0000_2e18_port320_copy & 0xf9;
  }
  else {
    DAT_0000_2e18_port320_copy = DAT_0000_2e18_port320_copy | 6;
  }
  out(800,DAT_0000_2e18_port320_copy);
  return DAT_0000_2e18_port320_copy;
}


/* ==== F_F5B9C_port330_bit0 f4cb:0eec */

byte __cdecl16far F_F5B9C_port330_bit0(int param_1)

{
  if (param_1 == 0) {
    DAT_0000_2e19_port330_copy = DAT_0000_2e19_port330_copy & 0xfe;
  }
  else {
    DAT_0000_2e19_port330_copy = DAT_0000_2e19_port330_copy | 1;
  }
  out(0x330,DAT_0000_2e19_port330_copy);
  return DAT_0000_2e19_port330_copy;
}


/* ==== F_F5BC1_init_image_board f4cb:0f11 */

void __cdecl16far F_F5BC1_init_image_board(void)

{
  uRam000003fc = 0xd9;
  uRam000003fe = 0xf051;
  F_F583D_set_scan_mode(1);
  F_F502B_lut_hold();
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


/* ==== F_F5C5A_wait_queue_room f5c5:000a */

undefined2 __cdecl16far F_F5C5A_wait_queue_room(undefined2 param_1,undefined2 param_2)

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


/* ==== F_F5D78_copy_bytes_unused f5c5:0128 */

void __cdecl16far F_F5D78_copy_bytes_unused(undefined4 param_1,undefined4 param_2,int param_3)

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
      uVar1 = F_F5F0B_set_spot_table(param_2);
      break;
    case 0xf5e13:
      uVar1 = F_F5F1D_photo_text_draw();
      break;
    case 0xf5e1a:
      uVar1 = F_F5F58_photo_text_refresh();
      break;
    case 0xf5e21:
      uVar1 = F_F60EB_photo_text_set_inverse(param_2);
      break;
    case 0xf5e2b:
      uVar1 = F_F615F_photo_text_init();
      break;
    case 0xf5e32:
      uVar1 = F_F6245_photo_text_clear_values();
      break;
    case 0xf5e39:
      uVar1 = F_F637A_set_accv(cVar2);
      break;
    case 0xf5e43:
      uVar1 = F_F6450_set_magnification(cVar2);
      break;
    case 0xf5e4d:
      uVar1 = F_F6949_set_wd(param_2);
      break;
    case 0xf5e57:
      uVar1 = F_F6A70_set_cl_for_spot_size(param_2);
      break;
    case 0xf5e61:
      uVar1 = F_F6798_set_title(param_3,param_4);
      break;
    case 0xf5e71:
      uVar1 = F_F6653_set_photo_number(param_3,param_4);
      break;
    case 0xf5e7d:
      uVar1 = F_F6832_set_second_text(param_3,param_4);
      break;
    case 0xf5e89:
      uVar1 = F_F6B98_set_signal(cVar2);
      break;
    case 0xf5e92:
      uVar1 = F_F6BBC_set_gain_filter(cVar2);
      break;
    case 0xf5e9b:
      uVar1 = F_F6CB6_set_pressure(param_2);
      break;
    case 0xf5ea4:
      uVar1 = F_F6351_show_accv(param_2);
      break;
    case 0xf5ead:
      uVar1 = F_F6427_show_magnification(param_2);
      break;
    case 0xf5eb6:
      F_F6509_show_scale_value(param_2);
      uVar1 = F_F65A6_show_scale_bar(param_2);
      break;
    case 0xf5ec8:
      uVar1 = F_F662A_show_photo_number(param_2);
      break;
    case 0xf5ed1:
      uVar1 = F_F6715_show_last_field(param_2);
      break;
    case 0xf5eda:
      uVar1 = F_F673E_choose_last_field(cVar2);
      break;
    case 0xf5ee3:
      uVar1 = F_F6B1F_choose_signal_or_pressure(cVar2);
      break;
    case 0xf5eec:
      uVar1 = F_F6087_photo_text_clear_lines();
      break;
    case 0xf5ef2:
      uVar1 = F_F6CFA_photo_text_show_label((undefined1 *)CONCAT22(param_4,param_3));
      break;
    case 0xf5eff:
      uVar1 = F_F6E0C_photo_text_field_mask(param_2);
    }
  }
  return uVar1;
}


/* ==== F_F5F0B_set_spot_table f5db:015b */

void __cdecl16far F_F5F0B_set_spot_table(undefined2 param_1)

{
  DAT_0000_12d6_spot_table_choice = param_1;
  return;
}


/* ==== F_F5F1D_photo_text_draw f5db:016d */
/* BRANCH LOST at F5DB:0197 (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f5f48) overlaps instruction at (ram,0x000f5f47)
    */

void __cdecl16far F_F5F1D_photo_text_draw(void)

{
  char *pcVar1;
  
  pcVar1 = (char *)F_F010F_get_model_number();
  if ((pcVar1 != (char *)s_CNT__________________0000_19aa + 4) &&
     (pcVar1 = (char *)F_F010F_get_model_number(), pcVar1 != (char *)s_PANEL_0000_1a10 + 2)) {
    F_F010F_get_model_number();
  }
  F_F5F0B_set_spot_table(1);
  F_F62A2_photo_text_draw_all();
  return;
}


/* ==== F_F5F58_photo_text_refresh f5db:01a8 */

void __cdecl16far F_F5F58_photo_text_refresh(void)

{
  if (DAT_0000_0552_accv_new != 0) {
    if (DAT_0000_0550_accv_shown != 0) {
      F_F62E9_draw_accv();
    }
    DAT_0000_0552_accv_new = 0;
  }
  if (DAT_0000_0796_mag_new != 0) {
    if (DAT_0000_0794_mag_shown != 0) {
      F_F63BE_draw_magnification();
    }
    if (DAT_0000_10fc_scale_shown != 0) {
      F_F6494_draw_scale_value();
      F_F6532_draw_scale_bar();
    }
    DAT_0000_0796_mag_new = 0;
  }
  if (DAT_0000_11fc_number_new != 0) {
    if (DAT_0000_11fa_number_shown != 0) {
      F_F65CF_draw_photo_number();
    }
    DAT_0000_11fc_number_new = 0;
  }
  if (DAT_0000_1222_title_new != 0) {
    if ((DAT_0000_121c_last_field_choice == '\0') && (DAT_0000_120a_last_field_shown != 0)) {
      F_F66EB_blank_last_field();
      F_F6767_draw_title();
    }
    DAT_0000_1222_title_new = 0;
  }
  if (DAT_0000_1240_second_new != 0) {
    if ((DAT_0000_121c_last_field_choice == '\x01') && (DAT_0000_120a_last_field_shown != 0)) {
      F_F6801_draw_second_text();
    }
    DAT_0000_1240_second_new = 0;
  }
  if (DAT_0000_12c2_wd_new != 0) {
    if ((DAT_0000_121c_last_field_choice == '\x02') && (DAT_0000_120a_last_field_shown != 0)) {
      F_F68B3_draw_wd();
    }
    DAT_0000_12c2_wd_new = 0;
  }
  if (DAT_0000_12ce_spot_new != 0) {
    if ((DAT_0000_121c_last_field_choice == '\x02') && (DAT_0000_120a_last_field_shown != 0)) {
      F_F698D_draw_spot_size();
    }
    DAT_0000_12ce_spot_new = 0;
  }
  if (DAT_0000_1600_signal_new != 0) {
    if (((DAT_0000_121c_last_field_choice == '\x02') && (DAT_0000_15fa_signal_or_pressure == '\0')) && (DAT_0000_120a_last_field_shown != 0)) {
      F_F6B4E_draw_signal_name();
    }
    DAT_0000_1600_signal_new = 0;
  }
  if (DAT_0000_16cc_pressure_new != 0) {
    if (((DAT_0000_121c_last_field_choice == '\x02') && (DAT_0000_15fa_signal_or_pressure == '\x01')) && (DAT_0000_120a_last_field_shown != 0)) {
      F_F6BEE_draw_pressure();
    }
    DAT_0000_16cc_pressure_new = 0;
  }
  return;
}


/* ==== F_F6087_photo_text_clear_lines f5db:02d7 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6087_photo_text_clear_lines(void)

{
  F_F5618_set_text_attribute(0);
  F_F54F8_put_string((char *)0x4012d4,(byte)DAT_0000_054a_text_start_columns,(byte)_DAT_0000_054c_text_start_rows);
  F_F54F8_put_string((char *)0x4012fd,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 1);
  F_F54F8_put_string((char *)0x401326,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 2);
  F_F54F8_put_string((char *)0x40134f,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 3);
  return;
}


/* ==== F_F60EB_photo_text_set_inverse f5db:033b */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F60EB_photo_text_set_inverse(int param_1)

{
  if (DAT_0000_0546_field_attribute != param_1) {
    DAT_0000_0546_field_attribute = param_1;
    F_F5618_set_text_attribute(param_1);
    F_F54F8_put_string((char *)0x401378,(byte)DAT_0000_054a_text_start_columns,(byte)_DAT_0000_054c_text_start_rows);
    F_F54F8_put_string((char *)0x4013a1,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 1);
    F_F54F8_put_string((char *)0x4013ca,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 2);
    F_F54F8_put_string((char *)0x4013f3,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 3);
    F_F62A2_photo_text_draw_all();
  }
  return;
}


/* ==== F_F615F_photo_text_init f5db:03af */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F615F_photo_text_init(void)

{
  DAT_0000_0548_mode_reset = 0;
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x40141c,(byte)DAT_0000_054a_text_start_columns,(byte)_DAT_0000_054c_text_start_rows);
  F_F54F8_put_string((char *)0x401445,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 1);
  F_F54F8_put_string((char *)0x40146e,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 2);
  F_F54F8_put_string((char *)0x401497,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 3);
  F_F639E_clear_accv(0);
  F_F6474_clear_magnification(0);
  F_F668E_clear_photo_number(0);
  F_F67D3_clear_title(0);
  F_F686D_clear_second_text(0);
  F_F696D_clear_wd(0);
  F_F6A94_clear_spot_size(0);
  F_F6BCE_clear_signal(0);
  F_F6CDA_clear_pressure(0);
  DAT_0000_054e_accv_field_on = 1;
  DAT_0000_0792_mag_field_on = 1;
  DAT_0000_11f8_number_field_on = 1;
  DAT_0000_121e_title_field_on = 1;
  _DAT_0000_123c_second_field_on = 1;
  DAT_0000_12be_wd_field_on = 1;
  DAT_0000_12ca_spot_field_on = 1;
  DAT_0000_15fc_signal_field_on = 1;
  DAT_0000_16c8_pressure_field_on = 1;
  F_F62A2_photo_text_draw_all();
  return;
}


/* ==== F_F6245_photo_text_clear_values f5db:0495 */

void __cdecl16far F_F6245_photo_text_clear_values(void)

{
  DAT_0000_0548_mode_reset = 1;
  F_F639E_clear_accv(1);
  F_F6474_clear_magnification(1);
  F_F668E_clear_photo_number(1);
  F_F67D3_clear_title(1);
  F_F686D_clear_second_text(1);
  F_F696D_clear_wd(1);
  F_F6A94_clear_spot_size(1);
  F_F6BCE_clear_signal(1);
  F_F6CDA_clear_pressure(1);
  return;
}


/* ==== F_F62A2_photo_text_draw_all f5db:04f2 */

void __cdecl16far F_F62A2_photo_text_draw_all(void)

{
  if (DAT_0000_0550_accv_shown != 0) {
    F_F62E9_draw_accv();
  }
  if (DAT_0000_0794_mag_shown != 0) {
    F_F63BE_draw_magnification();
  }
  if (DAT_0000_10fc_scale_shown != 0) {
    F_F6494_draw_scale_value();
    F_F6532_draw_scale_bar();
  }
  if (DAT_0000_11fa_number_shown != 0) {
    F_F65CF_draw_photo_number();
  }
  if (DAT_0000_120a_last_field_shown != 0) {
    F_F66BC_draw_last_field();
  }
  return;
}


/* ==== F_F62E9_draw_accv f5db:0539 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F62E9_draw_accv(void)

{
  if (DAT_0000_054e_accv_field_on != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_0554_accv_code * 4 + 0x15a),
                             (char *)*(undefined2 *)((uint)DAT_0000_0554_accv_code * 4 + 0x158)),
            (byte)_DAT_0000_0556_accv_column,(byte)((uint3)_DAT_0000_0556_accv_column >> 8));
  }
  return;
}


/* ==== F_F6327_blank_accv f5db:0577 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6327_blank_accv(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x4014c0,(byte)_DAT_0000_0556_accv_column,(byte)((uint3)_DAT_0000_0556_accv_column >> 8));
  return;
}


/* ==== F_F6351_show_accv f5db:05a1 */

void __cdecl16far F_F6351_show_accv(int param_1)

{
  if (DAT_0000_0550_accv_shown != param_1) {
    DAT_0000_0550_accv_shown = param_1;
    if (param_1 == 0) {
      F_F6327_blank_accv();
    }
    else {
      F_F62E9_draw_accv();
    }
  }
  return;
}


/* ==== F_F637A_set_accv f5db:05ca */

void __cdecl16far F_F637A_set_accv(undefined1 param_1)

{
  if (DAT_0000_0548_mode_reset == 0) {
    DAT_0000_0554_accv_code = param_1;
    DAT_0000_0552_accv_new = 1;
  }
  else {
    DAT_0000_0555 = param_1;
  }
  return;
}


/* ==== F_F639E_clear_accv f5db:05ee */

void __cdecl16far F_F639E_clear_accv(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_0555 = DAT_0000_0554_accv_code;
  }
  DAT_0000_0554_accv_code = DAT_0000_0555;
  return;
}


/* ==== F_F63BE_draw_magnification f5db:060e */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F63BE_draw_magnification(void)

{
  if (DAT_0000_0792_mag_field_on != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_0798_mag_code * 6 + 0x39e),
                             (char *)*(undefined2 *)((uint)DAT_0000_0798_mag_code * 6 + 0x39c)),
            (byte)_DAT_0000_079a_mag_column,(byte)((uint3)_DAT_0000_079a_mag_column >> 8));
  }
  return;
}


/* ==== F_F63FD_blank_magnification f5db:064d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F63FD_blank_magnification(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x4014c6,(byte)_DAT_0000_079a_mag_column,(byte)((uint3)_DAT_0000_079a_mag_column >> 8));
  return;
}


/* ==== F_F6427_show_magnification f5db:0677 */

void __cdecl16far F_F6427_show_magnification(int param_1)

{
  if (DAT_0000_0794_mag_shown != param_1) {
    DAT_0000_0794_mag_shown = param_1;
    if (param_1 == 0) {
      F_F63FD_blank_magnification();
    }
    else {
      F_F63BE_draw_magnification();
    }
  }
  return;
}


/* ==== F_F6450_set_magnification f5db:06a0 */

void __cdecl16far F_F6450_set_magnification(undefined1 param_1)

{
  if (DAT_0000_0548_mode_reset == 0) {
    DAT_0000_0798_mag_code = param_1;
    DAT_0000_0796_mag_new = 1;
  }
  else {
    DAT_0000_0799 = param_1;
  }
  return;
}


/* ==== F_F6474_clear_magnification f5db:06c4 */

void __cdecl16far F_F6474_clear_magnification(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_0799 = DAT_0000_0798_mag_code;
  }
  DAT_0000_0798_mag_code = DAT_0000_0799;
  return;
}


/* ==== F_F6494_draw_scale_value f5db:06e4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6494_draw_scale_value(void)

{
  if (DAT_0000_0792_mag_field_on != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F558B_put_chars(5,CONCAT22(0x40,(uint)*(byte *)((uint)DAT_0000_0798_mag_code * 6 + 0x3a0) * 5 + 0xd04),
            (byte)_DAT_0000_1101_scale_text_column,(byte)((uint3)_DAT_0000_1101_scale_text_column >> 8));
  }
  return;
}


/* ==== F_F64DF_blank_scale_value f5db:072f */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F64DF_blank_scale_value(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x4014cf,(byte)_DAT_0000_1101_scale_text_column,(byte)((uint3)_DAT_0000_1101_scale_text_column >> 8));
  return;
}


/* ==== F_F6509_show_scale_value f5db:0759 */

void __cdecl16far F_F6509_show_scale_value(int param_1)

{
  if (DAT_0000_10fc_scale_shown != param_1) {
    DAT_0000_10fc_scale_shown = param_1;
    if (param_1 == 0) {
      F_F64DF_blank_scale_value();
    }
    else {
      F_F6494_draw_scale_value();
    }
  }
  return;
}


/* ==== F_F6532_draw_scale_bar f5db:0782 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6532_draw_scale_bar(void)

{
  if (DAT_0000_0792_mag_field_on != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F558B_put_chars(8,CONCAT22(0x40,(uint)*(byte *)((uint)DAT_0000_0798_mag_code * 6 + 0x3a1) * 8 + 0xd58),
            (byte)_DAT_0000_1155_scale_bar_column,(byte)((uint3)_DAT_0000_1155_scale_bar_column >> 8));
  }
  return;
}


/* ==== F_F657C_blank_scale_bar f5db:07cc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F657C_blank_scale_bar(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x4014d5,(byte)_DAT_0000_1155_scale_bar_column,(byte)((uint3)_DAT_0000_1155_scale_bar_column >> 8));
  return;
}


/* ==== F_F65A6_show_scale_bar f5db:07f6 */

void __cdecl16far F_F65A6_show_scale_bar(int param_1)

{
  if (DAT_0000_1150_scale_bar_shown != param_1) {
    DAT_0000_1150_scale_bar_shown = param_1;
    if (param_1 == 0) {
      F_F657C_blank_scale_bar();
    }
    else {
      F_F6532_draw_scale_bar();
    }
  }
  return;
}


/* ==== F_F65CF_draw_photo_number f5db:081f */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F65CF_draw_photo_number(void)

{
  if (DAT_0000_11f8_number_field_on != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)0x400dfe,(byte)_DAT_0000_1208_number_column,(byte)((uint3)_DAT_0000_1208_number_column >> 8));
  }
  return;
}


/* ==== F_F6600_blank_photo_number f5db:0850 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6600_blank_photo_number(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x4014de,(byte)_DAT_0000_1208_number_column,(byte)((uint3)_DAT_0000_1208_number_column >> 8));
  return;
}


/* ==== F_F662A_show_photo_number f5db:087a */

void __cdecl16far F_F662A_show_photo_number(int param_1)

{
  if (DAT_0000_11fa_number_shown != param_1) {
    DAT_0000_11fa_number_shown = param_1;
    if (param_1 == 0) {
      F_F6600_blank_photo_number();
    }
    else {
      F_F65CF_draw_photo_number();
    }
  }
  return;
}


/* ==== F_F6653_set_photo_number f5db:08a3 */

void __cdecl16far F_F6653_set_photo_number(char *param_1,undefined2 param_2)

{
  if (DAT_0000_0548_mode_reset == 0) {
    F_FAFCF_strcpy((char *)0x400dfe,(char *)CONCAT22(param_2,param_1));
    DAT_0000_11fc_number_new = 1;
  }
  else {
    F_FAFCF_strcpy((char *)0x400e03,(char *)CONCAT22(param_2,param_1));
  }
  return;
}


/* ==== F_F668E_clear_photo_number f5db:08de */

void __cdecl16far F_F668E_clear_photo_number(int param_1)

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


/* ==== F_F66BC_draw_last_field f5db:090c */

void __cdecl16far F_F66BC_draw_last_field(void)

{
  if (DAT_0000_121c_last_field_choice == '\0') {
    F_F6767_draw_title();
  }
  else if (DAT_0000_121c_last_field_choice == '\x01') {
    F_F6801_draw_second_text();
  }
  else if (DAT_0000_121c_last_field_choice == '\x02') {
    F_F689B_draw_auto_data();
  }
  return;
}


/* ==== F_F66EB_blank_last_field f5db:093b */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F66EB_blank_last_field(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x400e0e,(byte)_DAT_0000_121a_last_field_column,(byte)((uint3)_DAT_0000_121a_last_field_column >> 8));
  return;
}


/* ==== F_F6715_show_last_field f5db:0965 */

void __cdecl16far F_F6715_show_last_field(int param_1)

{
  if (DAT_0000_120a_last_field_shown != param_1) {
    DAT_0000_120a_last_field_shown = param_1;
    if (param_1 == 0) {
      F_F66EB_blank_last_field();
    }
    else {
      F_F66BC_draw_last_field();
    }
  }
  return;
}


/* ==== F_F673E_choose_last_field f5db:098e */

void __cdecl16far F_F673E_choose_last_field(char param_1)

{
  if (DAT_0000_121c_last_field_choice != param_1) {
    DAT_0000_121c_last_field_choice = param_1;
    F_F66EB_blank_last_field();
    if (DAT_0000_120a_last_field_shown != 0) {
      F_F66BC_draw_last_field();
    }
  }
  return;
}


/* ==== F_F6767_draw_title f5db:09b7 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6767_draw_title(void)

{
  if (DAT_0000_121e_title_field_on != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)0x400e24,(byte)_DAT_0000_123a_title_column,(byte)((uint3)_DAT_0000_123a_title_column >> 8));
  }
  return;
}


/* ==== F_F6798_set_title f5db:09e8 */

void __cdecl16far F_F6798_set_title(char *param_1,undefined2 param_2)

{
  if (DAT_0000_0548_mode_reset == 0) {
    F_FAFCF_strcpy((char *)0x400e24,(char *)CONCAT22(param_2,param_1));
    DAT_0000_1222_title_new = 1;
  }
  else {
    F_FAFCF_strcpy((char *)0x400e2f,(char *)CONCAT22(param_2,param_1));
  }
  return;
}


/* ==== F_F67D3_clear_title f5db:0a23 */

void __cdecl16far F_F67D3_clear_title(int param_1)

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


/* ==== F_F6801_draw_second_text f5db:0a51 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6801_draw_second_text(void)

{
  if (_DAT_0000_123c_second_field_on != 0) {
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)0x400e42,(byte)_DAT_0000_1256_second_column,(byte)((uint3)_DAT_0000_1256_second_column >> 8));
  }
  return;
}


/* ==== F_F6832_set_second_text f5db:0a82 */

void __cdecl16far F_F6832_set_second_text(char *param_1,undefined2 param_2)

{
  if (DAT_0000_0548_mode_reset == 0) {
    F_FAFCF_strcpy((char *)0x400e42,(char *)CONCAT22(param_2,param_1));
    DAT_0000_1240_second_new = 1;
  }
  else {
    F_FAFCF_strcpy((char *)0x400e4c,(char *)CONCAT22(param_2,param_1));
  }
  return;
}


/* ==== F_F686D_clear_second_text f5db:0abd */

void __cdecl16far F_F686D_clear_second_text(int param_1)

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


/* ==== F_F689B_draw_auto_data f5db:0aeb */

void __cdecl16far F_F689B_draw_auto_data(void)

{
  F_F68B3_draw_wd();
  F_F698D_draw_spot_size();
  F_F6AB4_draw_signal_or_pressure();
  return;
}


/* ==== F_F68B3_draw_wd f5db:0b03 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F68B3_draw_wd(void)

{
  uint uVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined1 uVar3;
  char local_1a;
  char local_19;
  char local_16 [20];
  
  if (DAT_0000_12be_wd_field_on != 0) {
    uVar1 = DAT_0000_12c4_wd_value + 5;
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
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_12c8_wd_column,
            (byte)((uint3)_DAT_0000_12c8_wd_column >> 8));
  }
  return;
}


/* ==== F_F6949_set_wd f5db:0b99 */

void __cdecl16far F_F6949_set_wd(undefined2 param_1)

{
  if (DAT_0000_0548_mode_reset == 0) {
    DAT_0000_12c4_wd_value = param_1;
    DAT_0000_12c2_wd_new = 1;
  }
  else {
    DAT_0000_12c6 = param_1;
  }
  return;
}


/* ==== F_F696D_clear_wd f5db:0bbd */

void __cdecl16far F_F696D_clear_wd(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_12c6 = DAT_0000_12c4_wd_value;
  }
  DAT_0000_12c4_wd_value = DAT_0000_12c6;
  return;
}


/* ==== F_F698D_draw_spot_size f5db:0bdd */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F698D_draw_spot_size(void)

{
  uint uVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined1 uVar3;
  uint local_1c;
  char local_1a;
  char local_19;
  char local_16 [20];
  
  if (DAT_0000_12ca_spot_field_on != 0) {
    for (local_1c = 0; (int)local_1c < 100; local_1c = local_1c + 1) {
      if (DAT_0000_12d6_spot_table_choice == 1) {
        if (DAT_0000_12d0_cl_value <= *(uint *)(local_1c * 4 + 0x1068)) {
          uVar1 = *(uint *)(local_1c * 4 + 0x106a);
joined_r0x000f69f2:
          if (uVar1 <= DAT_0000_12d0_cl_value) break;
        }
      }
      else if (DAT_0000_12d0_cl_value <= *(uint *)(local_1c * 4 + 0xed8)) {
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
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_12d4_spot_column,
            (byte)((ulong)_DAT_0000_12d4_spot_column >> 8));
  }
  return;
}


/* ==== F_F6A70_set_cl_for_spot_size f5db:0cc0 */

void __cdecl16far F_F6A70_set_cl_for_spot_size(undefined2 param_1)

{
  if (DAT_0000_0548_mode_reset == 0) {
    DAT_0000_12d0_cl_value = param_1;
    DAT_0000_12ce_spot_new = 1;
  }
  else {
    DAT_0000_12d2 = param_1;
  }
  return;
}


/* ==== F_F6A94_clear_spot_size f5db:0ce4 */

void __cdecl16far F_F6A94_clear_spot_size(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_12d2 = DAT_0000_12d0_cl_value;
  }
  DAT_0000_12d0_cl_value = DAT_0000_12d2;
  return;
}


/* ==== F_F6AB4_draw_signal_or_pressure f5db:0d04 */

void __cdecl16far F_F6AB4_draw_signal_or_pressure(void)

{
  if ((DAT_0000_15fc_signal_field_on == 1) && (DAT_0000_16c8_pressure_field_on == 1)) {
    if (DAT_0000_15fa_signal_or_pressure == '\0') {
LAB_f000_6ada:
      F_F6B4E_draw_signal_name();
      return;
    }
    if (DAT_0000_15fa_signal_or_pressure != '\x01') {
      return;
    }
  }
  else {
    if (DAT_0000_15fc_signal_field_on != 0) goto LAB_f000_6ada;
    if (DAT_0000_16c8_pressure_field_on == 0) {
      return;
    }
  }
  F_F6BEE_draw_pressure();
  return;
}


/* ==== F_F6AF5_blank_signal_or_pressure f5db:0d45 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6AF5_blank_signal_or_pressure(void)

{
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x4014e9,(byte)_DAT_0000_15f8,(byte)((uint3)_DAT_0000_15f8 >> 8));
  return;
}


/* ==== F_F6B1F_choose_signal_or_pressure f5db:0d6f */

void __cdecl16far F_F6B1F_choose_signal_or_pressure(undefined1 param_1)

{
  DAT_0000_15fa_signal_or_pressure = param_1;
  if (((DAT_0000_121c_last_field_choice == '\x02') && (DAT_0000_0548_mode_reset == 0)) && (DAT_0000_120a_last_field_shown == 1)) {
    F_F6AF5_blank_signal_or_pressure();
    F_F6AB4_draw_signal_or_pressure();
  }
  return;
}


/* ==== F_F6B4E_draw_signal_name f5db:0d9e */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6B4E_draw_signal_name(void)

{
  if (DAT_0000_15fc_signal_field_on != 0) {
    if (0x17 < DAT_0000_1602_signal_code) {
      DAT_0000_1602_signal_code = 0x17;
    }
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_1602_signal_code * 4 + 0x120a),
                             (char *)*(undefined2 *)((uint)DAT_0000_1602_signal_code * 4 + 0x1208)),
            (byte)_DAT_0000_1604_signal_column,(byte)((uint3)_DAT_0000_1604_signal_column >> 8));
  }
  return;
}


/* ==== F_F6B98_set_signal f5db:0de8 */

void __cdecl16far F_F6B98_set_signal(undefined1 param_1)

{
  if (DAT_0000_0548_mode_reset == 0) {
    DAT_0000_1602_signal_code = param_1;
    DAT_0000_1600_signal_new = 1;
  }
  else {
    DAT_0000_1603 = param_1;
  }
  return;
}


/* ==== F_F6BBC_set_gain_filter f5db:0e0c */

void __cdecl16far F_F6BBC_set_gain_filter(undefined1 param_1)

{
  DAT_0000_1606_gain_filter_value = param_1;
  return;
}


/* ==== F_F6BCE_clear_signal f5db:0e1e */

void __cdecl16far F_F6BCE_clear_signal(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_1603 = DAT_0000_1602_signal_code;
  }
  DAT_0000_1602_signal_code = DAT_0000_1603;
  return;
}


/* ==== F_F6BEE_draw_pressure f5db:0e3e */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6BEE_draw_pressure(void)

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
  
  if (DAT_0000_16c8_pressure_field_on != 0) {
    if (999 < DAT_0000_16ce_pressure_value) {
      DAT_0000_16ce_pressure_value = 999;
    }
    uVar4 = (undefined1)((uint)unaff_SS >> 8);
    F_FAFCF_strcpy((char *)CONCAT13(uVar4,CONCAT12((char)unaff_SS,&local_1a)),(char *)0x4014ef);
    if (DAT_0000_16ce_pressure_value != 0) {
      F_FAF94_itoa(DAT_0000_16ce_pressure_value,(char *)CONCAT13(uVar4,CONCAT12((char)unaff_SS,local_16)));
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
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54F8_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_16d2_pressure_column,
            (byte)((uint3)_DAT_0000_16d2_pressure_column >> 8));
    F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
    F_F54A4_put_char_attr(0x1a,DAT_0000_16d2_pressure_column + 3,(byte)((uint3)_DAT_0000_16d2_pressure_column >> 8));
  }
  return;
}


/* ==== F_F6CB6_set_pressure f5db:0f06 */

void __cdecl16far F_F6CB6_set_pressure(undefined2 param_1)

{
  if (DAT_0000_0548_mode_reset == 0) {
    DAT_0000_16ce_pressure_value = param_1;
    DAT_0000_16cc_pressure_new = 1;
  }
  else {
    DAT_0000_16d0 = param_1;
  }
  return;
}


/* ==== F_F6CDA_clear_pressure f5db:0f2a */

void __cdecl16far F_F6CDA_clear_pressure(int param_1)

{
  if (param_1 != 0) {
    DAT_0000_16d0 = DAT_0000_16ce_pressure_value;
  }
  DAT_0000_16ce_pressure_value = DAT_0000_16d0;
  return;
}


/* ==== F_F6CFA_photo_text_show_label f5db:0f4a */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6CFA_photo_text_show_label(undefined1 *param_1)

{
  undefined1 *puVar1;
  undefined2 uVar2;
  
  DAT_0000_0554_accv_code = *param_1;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  puVar1 = (undefined1 *)param_1;
  DAT_0000_0798_mag_code = puVar1[1];
  F_FAFCF_strcpy((char *)0x400dfe,(char *)CONCAT22(uVar2,puVar1 + 2));
  F_FAFCF_strcpy((char *)0x400e24,(char *)CONCAT22(uVar2,puVar1 + 7));
  F_FAFCF_strcpy((char *)0x400e42,(char *)CONCAT22(uVar2,puVar1 + 0x12));
  DAT_0000_12c4_wd_value = CONCAT11(puVar1[0x1c],puVar1[0x1d]);
  DAT_0000_12d0_cl_value = CONCAT11(puVar1[0x1e],puVar1[0x1f]);
  DAT_0000_1602_signal_code = puVar1[0x20];
  DAT_0000_16ce_pressure_value = CONCAT11(puVar1[0x21],puVar1[0x22]);
  F_F5618_set_text_attribute(DAT_0000_0546_field_attribute);
  F_F54F8_put_string((char *)0x4014f3,(byte)DAT_0000_054a_text_start_columns,(byte)_DAT_0000_054c_text_start_rows);
  F_F54F8_put_string((char *)0x40151c,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 1);
  F_F54F8_put_string((char *)0x401545,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 2);
  F_F54F8_put_string((char *)0x40156e,(byte)DAT_0000_054a_text_start_columns,DAT_0000_054c_text_start_rows + 3);
  F_F62A2_photo_text_draw_all();
  return;
}


/* ==== F_F6E0C_photo_text_field_mask f5db:105c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6E0C_photo_text_field_mask(uint param_1)

{
  DAT_0000_054e_accv_field_on = param_1 & 0x8000;
  DAT_0000_0792_mag_field_on = param_1 & 0x4000;
  DAT_0000_11f8_number_field_on = param_1 & 0x2000;
  DAT_0000_121e_title_field_on = param_1 & 0x1000;
  _DAT_0000_123c_second_field_on = param_1 & 0x800;
  DAT_0000_12be_wd_field_on = param_1 & 0x400;
  DAT_0000_12ca_spot_field_on = param_1 & 0x200;
  DAT_0000_15fc_signal_field_on = param_1 & 0x100;
  DAT_0000_16c8_pressure_field_on = param_1 & 0x80;
  if ((param_1 & 0x80) == 1) {
    DAT_0000_15fc_signal_field_on = 0;
  }
  return;
}


/* ==== F_F6E76_meter_show f6e7:0006 */

void __cdecl16far F_F6E76_meter_show(void)

{
  F_F7012_meter_save_text();
  DAT_0000_199a_meter_on = 1;
  F_F5618_set_text_attribute(1);
  F_F54F8_put_string((char *)CONCAT22(DAT_0000_19a4,DAT_0000_19a2_meter_text_1_ptr),10,0x16);
  F_F54F8_put_string((char *)CONCAT22(DAT_0000_19a8,DAT_0000_19a6_meter_text_2_ptr),10,0x17);
  return;
}


/* ==== F_F6EC0_meter_hide f6e7:0050 */

void __cdecl16far F_F6EC0_meter_hide(void)

{
  F_F7069_meter_restore_text();
  DAT_0000_199a_meter_on = 0;
  return;
}


/* ==== F_F6ED6_is_meter_on f6e7:0066 */

undefined2 __cdecl16far F_F6ED6_is_meter_on(void)

{
  return DAT_0000_199a_meter_on;
}


/* ==== F_F6EE5_meter_select f6e7:0075 */

void __cdecl16far F_F6EE5_meter_select(int param_1)

{
  DAT_0000_1998_meter_choice = param_1;
  if (param_1 == 1) {
    if ((DAT_0000_199a_meter_on == 0) && (DAT_0000_199c_meter_allowed == 1)) {
      F_F6E76_meter_show();
    }
  }
  else if (DAT_0000_199a_meter_on == 1) {
    F_F6EC0_meter_hide();
  }
  return;
}


/* ==== F_F6F1C_get_meter_choice f6e7:00ac */

undefined2 __cdecl16far F_F6F1C_get_meter_choice(void)

{
  return DAT_0000_1998_meter_choice;
}


/* ==== F_F6F2B_set_meter_allowed f6e7:00bb */

void __cdecl16far F_F6F2B_set_meter_allowed(undefined2 param_1)

{
  DAT_0000_199c_meter_allowed = param_1;
  return;
}


/* ==== F_F6F3D_get_meter_allowed_unused f6e7:00cd */

undefined2 __cdecl16far F_F6F3D_get_meter_allowed_unused(void)

{
  return DAT_0000_199c_meter_allowed;
}


/* ==== F_F6F4C_msg_61_meter_bars f6e7:00dc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F6F4C_msg_61_meter_bars(char param_1,char param_2)

{
  byte local_3;
  
  if ((((-9 < param_1) && (param_1 < '\t')) && (-9 < param_2)) && (param_2 < '\t')) {
    F_F5618_set_text_attribute(1);
    DAT_0000_199e_meter_contrast = param_1;
    DAT_0000_199f_meter_brightness = param_2;
    if ((byte)DAT_0000_19a0_meter_mark_column_1 == 0x15) {
      local_3 = 0x2b;
    }
    else {
      local_3 = 0x2d;
    }
    F_F54A4_put_char_attr(local_3,(byte)DAT_0000_19a0_meter_mark_column_1,0x16);
    if (DAT_0000_19a0_meter_mark_column_1._1_1_ == 0x15) {
      local_3 = 0x2b;
    }
    else {
      local_3 = 0x2d;
    }
    F_F54A4_put_char_attr(local_3,DAT_0000_19a0_meter_mark_column_1._1_1_,0x17);
    _DAT_0000_19a0_meter_mark_column_1 = CONCAT21(ram0x000019a1,DAT_0000_199e_meter_contrast + 0x15U);
    F_F54A4_put_char_attr(0x1b,DAT_0000_199e_meter_contrast + 0x15U,0x16);
    DAT_0000_19a0_meter_mark_column_1 = CONCAT11(DAT_0000_199f_meter_brightness + 0x15U,(byte)DAT_0000_19a0_meter_mark_column_1);
    F_F54A4_put_char_attr(0x1b,DAT_0000_199f_meter_brightness + 0x15U,0x17);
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


/* ==== F_F70C0_set_pc_alive f70c:0000 */

void __cdecl16far F_F70C0_set_pc_alive(undefined2 param_1)

{
  DAT_0000_34a0_pc_alive = param_1;
  return;
}


/* ==== F_F70D2_get_pc_alive f70c:0012 */

undefined2 __cdecl16far F_F70D2_get_pc_alive(void)

{
  return DAT_0000_34a0_pc_alive;
}


/* ==== F_F70E1_set_reg_C1_VideoPrinter f70c:0021 */
/* BRANCH LOST at F70C:0041 (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000f7102) overlaps instruction at (ram,0x000f7101)
    */

undefined2 __cdecl16far F_F70E1_set_reg_C1_VideoPrinter(undefined2 param_1)

{
  DAT_0000_51c6_reg_C1_new = 1;
  DAT_0000_51c8_reg_C1_value = param_1;
  return 1;
}


/* ==== F_F7107_msg_40_ht f70c:0047 */

int __cdecl16far F_F7107_msg_40_ht(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x66)) {
    case 0xf7132:
      iVar1 = F_F98C4_set_reg_10_HT((int)(uint)*(byte *)(iVar1 + 1) >> 2);
    }
  }
  return iVar1;
}


/* ==== F_F714A_msg_41_gun_alignment f70c:008a */

void __cdecl16far F_F714A_msg_41_gun_alignment(undefined4 param_1)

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
    F_F9E6D_set_reg_93_AGC((int)uVar2 >> 2);
    break;
  case 0xf71c5:
    iVar3 = F_F011E_is_5900_family();
    if (iVar3 == 0) {
      F_F9E89_set_reg_97_AFS((int)(*(byte *)(iVar4 + 1) & 0xf) >> 2);
    }
    break;
  case 0xf71e4:
    iVar3 = F_F011E_is_5900_family();
    if (iVar3 == 0) {
      F_F9EA5_set_reg_98_AGA((int)(*(byte *)(iVar4 + 1) & 0xf) >> 2);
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
    DAT_0000_526e_reg_F6_new = 1;
    DAT_0000_5270_reg_F6_value = (int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2;
    F_F4BFC_mark_something_new();
  }
  else if (cVar1 == -0x80) {
    F_F8F3D_set_pc_was_silent(1);
    F_F70C0_set_pc_alive(0);
  }
  return;
}


/* ==== F_F725A_msg_43_vent f70c:019a */

void __cdecl16far F_F725A_msg_43_vent(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  cVar1 = *(char *)(iVar2 + 1);
  if ((cVar1 == '\"') || (cVar1 == '$')) {
    F_F98A8_set_reg_0E_VentMode((int)(*(byte *)(iVar2 + 1) & 0xf) >> 2);
  }
  else if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    DAT_0000_5272_reg_F7_new = 1;
    DAT_0000_5274_reg_F7_value = (int)(*(byte *)(iVar2 + 1) & 0xf) >> 2;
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
      F_F97F4_set_vacuum_mode((int)(uint)*(byte *)(iVar2 + 1) >> 2);
    }
    else if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
      DAT_0000_5276_reg_F8_new = 1;
      DAT_0000_5278_reg_F8_value = (int)(*(byte *)(iVar2 + 1) & 0xf) >> 2;
      F_F4BFC_mark_something_new();
    }
  }
  return;
}


/* ==== F_F734D_msg_45_airlock_pump f70c:028d */

void __cdecl16far F_F734D_msg_45_airlock_pump(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    DAT_0000_527a_reg_F9_new = 1;
    DAT_0000_527c_reg_F9_value = (int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2;
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F7385_msg_46_airlock_vent f70c:02c5 */

void __cdecl16far F_F7385_msg_46_airlock_vent(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    DAT_0000_527e_reg_FA_new = 1;
    DAT_0000_5280_reg_FA_value = (int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2;
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F73BD_msg_47_blank f70c:02fd */

int __cdecl16far F_F73BD_msg_47_blank(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x31c)) {
    case 0xf73e8:
      iVar1 = F_F9A41_set_reg_24_BeamBlank((int)(uint)*(byte *)(iVar1 + 1) >> 2);
    }
  }
  return iVar1;
}


/* ==== F_F7400_msg_48_lens_reset f70c:0340 */

void __cdecl16far F_F7400_msg_48_lens_reset(undefined4 param_1)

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
    F_F9B52_set_reg_34_OLCL_RESET((int)uVar2 >> 2);
  }
  return;
}


/* ==== F_F7450_msg_49_focus_wobbler f70c:0390 */

int __cdecl16far F_F7450_msg_49_focus_wobbler(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x3af)) {
    case 0xf747b:
      iVar1 = F_F9B6E_set_reg_37_OLWobb((int)(uint)*(byte *)(iVar1 + 1) >> 2);
    }
  }
  return iVar1;
}


/* ==== F_F7493_msg_4A_dynamic_focus f70c:03d3 */

int __cdecl16far F_F7493_msg_4A_dynamic_focus(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x3f2)) {
    case 0xf74be:
      iVar1 = F_F9B8A_set_reg_36_DFC((int)(uint)*(byte *)(iVar1 + 1) >> 2);
    }
  }
  return iVar1;
}


/* ==== F_F74D6_msg_4B_scan_mode f70c:0416 */

void __cdecl16far F_F74D6_msg_4B_scan_mode(undefined4 param_1)

{
  undefined2 uVar1;
  
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  if ((*(byte *)((int)param_1 + 1) & 0xf0) == 0x80) {
    DAT_0000_5116_reg_51_new = 1;
    DAT_0000_5118_reg_51_value = *(byte *)((int)param_1 + 1) & 0xf;
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F7512_msg_4D_focus_coil_sweep f70c:0452 */

int __cdecl16far F_F7512_msg_4D_focus_coil_sweep(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x471)) {
    case 0xf753d:
      DAT_0000_513e_reg_71_new = 1;
      DAT_0000_5140_reg_71_value = (int)(uint)*(byte *)(iVar1 + 1) >> 2;
      iVar1 = F_F4BFC_mark_something_new();
    }
  }
  return iVar1;
}


/* ==== F_F755A_msg_4E f70c:049a */

int __cdecl16far F_F755A_msg_4E(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x4b9)) {
    case 0xf7585:
      iVar1 = F_F9CF5_msg_4E_empty();
    }
  }
  return iVar1;
}


/* ==== F_F759D_msg_4F_signal f70c:04dd */

void __cdecl16far F_F759D_msg_4F_signal(undefined4 param_1)

{
  F_F9BFA_set_image_source(*(byte *)((int)param_1 + 1) & 0x1f);
  return;
}


/* ==== F_F75BB_msg_50_shadow f70c:04fb */

int __cdecl16far F_F75BB_msg_50_shadow(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x51a)) {
    case 0xf75e6:
      DAT_0000_514e_reg_83_new = 1;
      DAT_0000_5150_reg_83_value = (int)(uint)*(byte *)(iVar1 + 1) >> 2;
      F_F4BFC_mark_something_new();
      iVar1 = F_F5DB8_photo_text(0x15,(int)(uint)*(byte *)(iVar1 + 1) >> 2,(undefined1 *)0x0,0);
    }
  }
  return iVar1;
}


/* ==== F_F7621_msg_52_auto_contrast f70c:0561 */

int __cdecl16far F_F7621_msg_52_auto_contrast(undefined4 param_1)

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
        iVar1 = F_F9E51_set_reg_90_ACB((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F766D_msg_53_auto_focus f70c:05ad */

int __cdecl16far F_F766D_msg_53_auto_focus(undefined4 param_1)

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
        iVar1 = F_F9E19_set_reg_92_AFD((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F76B9_msg_54_auto_stigmator f70c:05f9 */

int __cdecl16far F_F76B9_msg_54_auto_stigmator(undefined4 param_1)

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
        iVar1 = F_F9E35_set_reg_91_ASD((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F7705_msg_59_line_scan f70c:0645 */

void __cdecl16far F_F7705_msg_59_line_scan(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    DAT_0000_521e_reg_D2_new = 1;
    DAT_0000_5220_reg_D2_value = (int)(uint)*(byte *)((int)param_1 + 1) >> 2;
    F_F4BFC_mark_something_new();
  }
  return;
}


/* ==== F_F773C_msg_5C_polarity f70c:067c */

int __cdecl16far F_F773C_msg_5C_polarity(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x69b)) {
    case 0xf7767:
      DAT_0000_5156_reg_85_new = 1;
      DAT_0000_5158_reg_85_value = (int)(uint)*(byte *)(iVar1 + 1) >> 2;
      iVar1 = F_F4BFC_mark_something_new();
    }
  }
  return iVar1;
}


/* ==== F_F7784_msg_5E_photo_auto f70c:06c4 */

int __cdecl16far F_F7784_msg_5E_photo_auto(undefined4 param_1)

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
        iVar1 = F_F9EC1_set_reg_94_PHOTO_AUTO((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F77D0_msg_5F_accv_auto f70c:0710 */

int __cdecl16far F_F77D0_msg_5F_accv_auto(undefined4 param_1)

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
        iVar1 = F_F9EDD_set_reg_95_ACCV_AUTO((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      }
    }
  }
  return iVar1;
}


/* ==== F_F781C_msg_6E_search_curve f70c:075c */

int __cdecl16far F_F781C_msg_6E_search_curve(undefined4 param_1)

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
          F_F96E2_autodata_add_word((char)*(undefined2 *)(iVar2 + 0x42));
          iVar2 = F_F9636_set_autodata_ready(1);
          return iVar2;
        }
        return iVar1;
      }
      F_F9636_set_autodata_ready(0);
      F_F96AF_set_autodata_size(0);
      F_F96D0_set_autodata_position(0);
      uVar5 = 1;
      break;
    case 0xf78a4:
      F_F96E2_autodata_add_word((char)*(undefined2 *)(iVar2 + 0x42));
      F_F96E2_autodata_add_word((char)*(undefined2 *)(iVar2 + 0x44));
      uVar5 = (undefined1)*(undefined2 *)(iVar2 + 0x46);
      break;
    case 0xf78c8:
      uVar5 = (undefined1)*(undefined2 *)(iVar2 + 0x42);
      break;
    case 0xf78d6:
      goto override_jmp_f000_783c_case_3;
    }
    iVar2 = F_F96E2_autodata_add_word(uVar5);
  }
override_jmp_f000_783c_case_3:
  return iVar2;
}


/* ==== F_F78D9_msg_70_photo_unit f70c:0819 */

int __cdecl16far F_F78D9_msg_70_photo_unit(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                    /* WARNING: Switch is manually overridden */
    switch((undefined4)*(undefined2 *)((uint)*(byte *)(iVar1 + 1) * 2 + 0x838)) {
    case 0xf7904:
      DAT_0000_51c2_reg_C0_new = 1;
      DAT_0000_51c4_reg_C0_value = (int)(uint)*(byte *)(iVar1 + 1) >> 2;
      iVar1 = F_F4BFC_mark_something_new();
    }
  }
  return iVar1;
}


/* ==== F_F7921_msg_71_low_vacuum f70c:0861 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F7921_msg_71_low_vacuum(undefined4 param_1)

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
      uVar2 = F_F4B4D_get_reg_07_ManualPressure();
      F_F5DB8_photo_text(10,uVar2,puVar8,uVar9);
    }
    else if (*(char *)(iVar4 + 3) != '\x04') {
      return;
    }
    DAT_0000_5096_reg_04_new = 1;
    _DAT_0000_5098_reg_04_value = *(uint *)(iVar4 + 0x42) >> 2;
    break;
  case 0xf79b6:
    if ((*(char *)(iVar4 + 3) != '\x02') && (*(char *)(iVar4 + 3) != '\x04')) {
      return;
    }
    DAT_0000_50ae_reg_0A_new = 1;
    _DAT_0000_50b0_reg_0A_value = *(uint *)(iVar4 + 0x42) >> 2;
    break;
  case 0xf79e0:
    if ((*(char *)(iVar4 + 3) != '\x02') && (*(char *)(iVar4 + 3) != '\x04')) {
      return;
    }
    DAT_0000_509a_reg_05_new = 1;
    _DAT_0000_509c_reg_05_value = *(uint *)(iVar4 + 0x42) >> 2;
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
    DAT_0000_50b2_reg_0B_new = 1;
    _DAT_0000_50b4_reg_0B_value = *(undefined2 *)(iVar4 + 0x42);
    break;
  case 0xf7a5a:
    DAT_0000_50aa_reg_09_new = 1;
    _DAT_0000_50ac_reg_09_value = *(uint *)(iVar4 + 0x42) & 0xff;
    break;
  case 0xf7a6e:
    DAT_0000_50a2_reg_07_new = 1;
    DAT_0000_50a4_reg_07_value = *(undefined2 *)(iVar4 + 0x42);
    F_F4BFC_mark_something_new();
    F_F5DB8_photo_text(10,*(uint *)(iVar4 + 0x42),(undefined1 *)0x0,0);
    return;
  case 0xf7a9c:
    DAT_0000_509e_reg_06_new = 1;
    _DAT_0000_50a0_reg_06_value = *(undefined2 *)(iVar4 + 0x42);
    break;
  case 0xf7aae:
    DAT_0000_50a6_reg_08_new = 1;
    _DAT_0000_50a8_reg_08_value = *(uint *)(iVar4 + 0x42) & 0xf;
    break;
  case 0xf7ac3:
    DAT_0000_50b6_reg_0C_new = 1;
    DAT_0000_50b8_reg_0C_value = 0;
    break;
  case 0xf7ad1:
    DAT_0000_52a2_reg_48_new = 1;
    DAT_0000_52a4_reg_48_value = *(undefined2 *)(iVar4 + 0x42);
    break;
  case 0xf7ae3:
    if ((*(char *)(iVar4 + 2) != '\x02') && (*(char *)(iVar4 + 2) != '\x04')) {
      return;
    }
    DAT_0000_52a6_reg_49_new = 1;
    DAT_0000_52a8_reg_49_value = (uint)(*(byte *)(iVar4 + 2) >> 2);
    break;
  case 0xf7b0b:
    if ((*(char *)(iVar4 + 2) != '\x02') && (*(char *)(iVar4 + 2) != '\x04')) {
      return;
    }
    DAT_0000_52aa_reg_4A_new = 1;
    DAT_0000_52ac_reg_4A_value = (uint)(*(byte *)(iVar4 + 2) >> 2);
    break;
  case 0xf7b33:
    F_F91C3_set_lv_table_entry(*(byte *)(iVar4 + 2),*(undefined1 *)(iVar4 + 4),*(undefined1 *)(iVar4 + 3));
    return;
  case 0xf7b59:
    DAT_0000_52ae_reg_4B_new = 1;
    DAT_0000_52b0_reg_4B_value = 1;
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
      DAT_0000_520a_reg_D4_new = 1;
      DAT_0000_520c_reg_D4_value = *(uint *)(iVar3 + 0x42) >> 2;
      break;
    case 0xf7bc9:
      DAT_0000_520e_reg_D5_new = 1;
      DAT_0000_5210_reg_D5_value = *(byte *)(iVar3 + 3) & 0xf;
      break;
    case 0xf7bde:
      DAT_0000_5212_reg_D6_new = 1;
      DAT_0000_5214_reg_D6_value = *(uint *)(iVar3 + 0x42) >> 2;
      break;
    case 0xf7bf3:
      DAT_0000_5216_reg_D7_new = 1;
      DAT_0000_5218_reg_D7_value = *(uint *)(iVar3 + 0x42) & 0xf;
      break;
    case 0xf7c07:
      DAT_0000_521a_reg_D8_new = 1;
      DAT_0000_521c_reg_D8_value = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf7c18:
      DAT_0000_5206_reg_D3_new = 1;
      DAT_0000_5208_reg_D3_value = 1;
      break;
    case 0xf7c25:
      DAT_0000_522e_reg_DA_new = 1;
      DAT_0000_5230_reg_DA_value = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf7c36:
      DAT_0000_5232_reg_DB_new = 1;
      DAT_0000_5234_reg_DB_value = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf7c47:
      DAT_0000_5226_reg_DC_new = 1;
      DAT_0000_5228_reg_DC_value = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf7c58:
      DAT_0000_522a_reg_DD_new = 1;
      DAT_0000_522c_reg_DD_value = *(undefined2 *)(iVar3 + 0x42);
    }
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F7C70_msg_73_pcd f70c:0bb0 */

void __cdecl16far F_F7C70_msg_73_pcd(undefined4 param_1)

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
        F_F9F24_set_reg_F3_PcdStatus(1);
        return;
      }
      if (cVar1 == -0x11) {
        F_F9F5C_set_reg_F4_PcdWarning(1);
        return;
      }
      return;
    }
    uVar2 = 2;
  }
  F_F9F40_set_reg_F2_PcdMode(uVar2);
  return;
}


/* ==== F_F7CC5_msg_74_vent_lock f70c:0c05 */

void __cdecl16far F_F7CC5_msg_74_vent_lock(undefined4 param_1)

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
        F_F9F78_set_reg_F0_VsitfStatus(1);
        return;
      }
      return;
    }
    uVar2 = 1;
  }
  F_F9F94_set_reg_F1_VentLockMode(uVar2);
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
    F_F9FCC_set_reg_C3_EsitfExt(uVar2);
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
    F_FA020_set_reg_C6_EsitfErr(1);
    goto LAB_f000_7d75;
  case 0xf7d6a:
    F_F9FB0_set_reg_C2_EsitfStatus(1);
    goto LAB_f000_7d75;
  }
  F_F9FE8_set_reg_C4_EsitfCh(uVar2);
LAB_f000_7d75:
  if ((*(byte *)(iVar4 + 1) & 0xf0) == 0x20) {
    F_FA004_set_reg_C5_EsitfPort(*(byte *)(iVar4 + 1) & 0xf);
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
  pcVar4 = (char *)((int)(undefined2 *)&DAT_0000_1101_scale_text_column + 1);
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
      F_FA0D1_set_reg_19_FilaMode((int)(uint)*(byte *)(iVar3 + 1) >> 2);
      break;
    case 0xf7e17:
      F_FA0ED_set_reg_E9_VT1(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e2a:
      F_FA109_set_reg_EA_VT3(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e3d:
      F_FA125_set_reg_EB_ChamberPressure(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e50:
      F_FA141_set_reg_EC_GunPressure(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e63:
      F_FA15D_set_reg_ED_SipMode(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e75:
      F_FA179_set_reg_EE_SipPowerMode(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e87:
      F_FA195_set_reg_EF_UHV_ProtectionMode(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf7e99:
      F_FAE3A_bus_send_2(_DAT_0000_5244_reg_19_value != 0);
      break;
    case 0xf7eb0:
      F_F9A5D_set_reg_25_EmpMode((int)(*(byte *)(iVar3 + 1) & 0xf) >> 2);
      break;
    case 0xf7ec6:
      if (*(char *)(iVar3 + 2) == '\x02') {
        F_F9945_set_reg_12_Fila((uint)*(byte *)(iVar3 + 3));
      }
      else {
        F_F9961_set_reg_1A_Fila_D_A((uint)*(byte *)(iVar3 + 3));
      }
    }
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F7EF4_msg_78_stage_type f70c:0e34 */

void __cdecl16far F_F7EF4_msg_78_stage_type(undefined4 param_1)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((((cVar1 == -0x80) || (cVar1 == -0x7f)) || (cVar1 == -0x7e)) || (cVar1 == -0x7d)) {
    DAT_0000_5286_reg_FC_new = 1;
    DAT_0000_5288_reg_FC_value = *(byte *)((int)param_1 + 1) & 0xf;
  }
  else if (cVar1 == -1) {
    if (DAT_0000_5288_reg_FC_value == 0) {
      uVar2 = 0;
    }
    else if (DAT_0000_5288_reg_FC_value == 1) {
      uVar2 = 1;
    }
    else if (DAT_0000_5288_reg_FC_value == 2) {
      uVar2 = 2;
    }
    else {
      if (DAT_0000_5288_reg_FC_value != 3) goto LAB_f000_7f66;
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
  
  puVar1 = F_F0000_version_table_ptr();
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


/* ==== F_F82BE_msg_89_objective f70c:11fe */

void __cdecl16far F_F82BE_msg_89_objective(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 1) == '\0') {
    F_F9AD2_set_reg_32_OLC(*(undefined2 *)(iVar1 + 0x42));
  }
  else {
    if (*(char *)(iVar1 + 1) != '\x01') {
      return;
    }
    F_F9AEE_set_reg_33_OLF(*(undefined2 *)(iVar1 + 0x42));
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F82FE_msg_1F_tables f70c:123e */

void __cdecl16far F_F82FE_msg_1F_tables(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  cVar1 = *(char *)(iVar2 + 1);
  if (cVar1 == '\0') {
    F_F9B0A_set_reg_38_WD(*(uint *)(iVar2 + 0x42));
  }
  else if (cVar1 == '\x01') {
    DAT_0000_5172_reg_A2_new = 1;
    DAT_0000_5174_reg_A2_value = (uint)*(byte *)(iVar2 + 5);
    DAT_0000_5176_reg_A3_new = 1;
    DAT_0000_5178_reg_A3_value = (uint)*(byte *)(iVar2 + 7);
    DAT_0000_516e_reg_A0_new = 1;
    DAT_0000_5170_reg_A0_value = (uint)*(byte *)(iVar2 + 3);
  }
  else if (cVar1 == '\x03') {
    DAT_0000_518a_reg_AA_new = 1;
    DAT_0000_518c_reg_AA_value = (uint)*(byte *)(iVar2 + 5);
    DAT_0000_518e_reg_AB_new = 1;
    DAT_0000_5190_reg_AB_value = (uint)*(byte *)(iVar2 + 7);
    DAT_0000_5186_reg_A8_new = 1;
    DAT_0000_5188_reg_A8_value =
         (uint)(byte)((*(byte *)(iVar2 + 3) & 0xf) * '\x03' +
                     (char)((int)(uint)*(byte *)(iVar2 + 3) >> 4));
  }
  else if (cVar1 == '\x06') {
    DAT_0000_517e_reg_A6_new = 1;
    DAT_0000_5180_reg_A6_value = *(undefined2 *)(iVar2 + 0x44);
    DAT_0000_5182_reg_A7_new = 1;
    DAT_0000_5184_reg_A7_value = *(undefined2 *)(iVar2 + 0x46);
    DAT_0000_517a_reg_A4_new = 1;
    DAT_0000_517c_reg_A4_value =
         (uint)(byte)((*(byte *)(iVar2 + 3) & 0xf) * '\b' +
                     (char)((int)(uint)*(byte *)(iVar2 + 3) >> 4));
  }
  else {
    if (cVar1 != '\n') {
      return;
    }
    DAT_0000_5266_reg_AE_new = 1;
    DAT_0000_5268_reg_AE_value = (uint)*(byte *)(iVar2 + 5);
    DAT_0000_526a_reg_AF_new = 1;
    DAT_0000_526c_reg_AF_value = (uint)*(byte *)(iVar2 + 7);
    DAT_0000_5262_reg_AC_new = 1;
    DAT_0000_5264_reg_AC_value = (uint)*(byte *)(iVar2 + 3);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F8469_msg_79_chamber_scope f70c:13a9 */

void __cdecl16far F_F8469_msg_79_chamber_scope(undefined4 param_1)

{
  char cVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_FA09F_set_reg_BE_SCS_mode((int)(uint)*(byte *)((int)param_1 + 1) >> 2);
  }
  return;
}


/* ==== F_F849B_msg_1E_calibration f70c:13db */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F849B_msg_1E_calibration(undefined4 param_1)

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
      DAT_0000_528a_reg_C7_new = 1;
      _DAT_0000_528c_reg_C7_value = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf850b:
      DAT_0000_528e_reg_C8_new = 1;
      _DAT_0000_5290_reg_C8_value = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf8523:
      DAT_0000_5292_reg_C9_new = 1;
      _DAT_0000_5294_reg_C9_value = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf853b:
      DAT_0000_5296_reg_CA_new = 1;
      _DAT_0000_5298_reg_CA_value = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf8553:
      DAT_0000_529a_reg_CB_new = 1;
      _DAT_0000_529c_reg_CB_value = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf856b:
      DAT_0000_529e_reg_CC_new = 1;
      _DAT_0000_52a0_reg_CC_value = (int)(uint)*(byte *)(iVar3 + 3) >> 2;
      break;
    case 0xf8583:
      DAT_0000_5192_reg_B0_new = 1;
      DAT_0000_5194_reg_B0_value = CONCAT11(*(undefined1 *)(iVar3 + 2),*(undefined1 *)(iVar3 + 3));
      break;
    case 0xf85a4:
      DAT_0000_5196_reg_B1_new = 1;
      DAT_0000_5198_reg_B1_value = CONCAT11(*(undefined1 *)(iVar3 + 2),*(undefined1 *)(iVar3 + 3));
      break;
    case 0xf85c5:
      DAT_0000_519a_reg_B2_new = 1;
      DAT_0000_519c_reg_B2_value = CONCAT11(*(undefined1 *)(iVar3 + 2),*(undefined1 *)(iVar3 + 3));
      break;
    case 0xf85e6:
      DAT_0000_519e_reg_B3_new = 1;
      DAT_0000_51a0_reg_B3_value = CONCAT11(*(undefined1 *)(iVar3 + 2),*(undefined1 *)(iVar3 + 3));
      break;
    case 0xf8607:
      DAT_0000_51a2_reg_B4_new = 1;
      DAT_0000_51a4_reg_B4_value = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf8619:
      if (*(char *)(iVar3 + 2) == '\0') {
        DAT_0000_51a6_reg_B5_new = 1;
        DAT_0000_51a8_reg_B5_value = (uint)*(byte *)(iVar3 + 3);
      }
      else {
        DAT_0000_51aa_reg_B6_new = 1;
        DAT_0000_51ac_reg_B6_value = (uint)*(byte *)(iVar3 + 3);
      }
      break;
    case 0xf864b:
      if (*(char *)(iVar3 + 2) == '\0') {
        DAT_0000_51ae_reg_B7_new = 1;
        DAT_0000_51b0_reg_B7_value = (uint)*(byte *)(iVar3 + 3);
      }
      else {
        DAT_0000_51b2_reg_B8_new = 1;
        DAT_0000_51b4_reg_B8_value = (uint)*(byte *)(iVar3 + 3);
      }
      break;
    case 0xf867b:
      if (*(char *)(iVar3 + 2) == '\0') {
        DAT_0000_51ba_reg_B9_new = 1;
        DAT_0000_51bc_reg_B9_value = (uint)*(byte *)(iVar3 + 3);
      }
      else {
        DAT_0000_51be_reg_BA_new = 1;
        DAT_0000_51c0_reg_BA_value = (uint)*(byte *)(iVar3 + 3);
      }
      break;
    case 0xf86ab:
      DAT_0000_51d6_reg_BB_new = 1;
      DAT_0000_51d8_reg_BB_value = *(undefined2 *)(iVar3 + 0x42);
      break;
    case 0xf86bc:
      DAT_0000_51da_reg_BC_new = 1;
      DAT_0000_51dc_reg_BC_value = *(undefined2 *)(iVar3 + 0x42);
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
  F_FA377_bus_get_message(&DAT_0000_34a2_bus_message_bytes);
  if (DAT_0000_34a2_bus_message_bytes == 0x1e) {
    uVar3 = F_F2659_get_awaited_report();
    uVar4 = CONCAT11(extraout_AH,uVar3);
    bVar5 = DAT_0000_34a3;
  }
  else {
    uVar3 = F_F2659_get_awaited_report();
    uVar4 = CONCAT11(extraout_AH_00,uVar3);
    bVar5 = DAT_0000_34a2_bus_message_bytes;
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
    bVar9 = DAT_0000_34a2_bus_message_bytes == *pbVar1;
  } while (!bVar9);
  if (!bVar9) {
    return;
  }
                    /* WARNING: Switch is manually overridden */
  switch((undefined4)*(undefined2 *)(pbVar7 + (0x96 - iVar6))) {
  case 0xf882c:
    F_F849B_msg_1E_calibration(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf883b:
    F_F82FE_msg_1F_tables(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8846:
    DAT_0000_5136_reg_65_new = 1;
    if (DAT_0000_34a3 == 0xff) {
      DAT_0000_5138_reg_65_value = 0;
    }
    else {
      DAT_0000_5138_reg_65_value = 1;
    }
    goto LAB_f000_8c3a;
  case 0xf8864:
    DAT_0000_5236_reg_BD_new = 1;
    DAT_0000_5238_reg_BD_value = (uint)DAT_0000_34a3;
    goto LAB_f000_8c3a;
  case 0xf8874:
    F_F7107_msg_40_ht(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf887f:
    F_F714A_msg_41_gun_alignment(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf888a:
    F_F7207_msg_42_evac_request(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8895:
    F_F725A_msg_43_vent(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88a0:
    F_F72EC_msg_44_vacuum_mode(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88ab:
    F_F734D_msg_45_airlock_pump(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88b7:
    F_F7385_msg_46_airlock_vent(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88c3:
    F_F73BD_msg_47_blank(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88cf:
    F_F7400_msg_48_lens_reset(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88db:
    F_F7450_msg_49_focus_wobbler(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88e7:
    F_F7493_msg_4A_dynamic_focus(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88f3:
    F_F74D6_msg_4B_scan_mode(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf88ff:
    F_F7512_msg_4D_focus_coil_sweep(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf890b:
    F_F755A_msg_4E(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8917:
    F_F759D_msg_4F_signal(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8923:
    F_F75BB_msg_50_shadow(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf892f:
    DAT_0000_515e_reg_87_new = 1;
    DAT_0000_5160_reg_87_value = DAT_0000_34a3 & 0xf;
    goto LAB_f000_8c3a;
  case 0xf8940:
    F_F7621_msg_52_auto_contrast(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf894c:
    F_F766D_msg_53_auto_focus(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8958:
    F_F76B9_msg_54_auto_stigmator(&DAT_0000_34a2_bus_message_bytes);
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
    F_F7705_msg_59_line_scan(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8992:
    F_F773C_msg_5C_polarity(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf899e:
    F_F7784_msg_5E_photo_auto(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf89aa:
    F_F77D0_msg_5F_accv_auto(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf89b6:
    F_F99B5_set_reg_16_FilaLamp((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf89c6:
    F_F98E0_set_reg_15_LoadCurr((uint)DAT_0000_34a3);
    break;
  case 0xf89d3:
    F_F9778_set_reg_01_EvacSeq((uint)DAT_0000_34a3);
    break;
  case 0xf89e0:
    F_F9861_set_reg_02_EvacErr((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf89ed:
    F_F987D_set_reg_03_EvacAtt((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf89fa:
    iVar6 = F_F6ED6_is_meter_on();
    if (iVar6 != 0) {
      F_F6F4C_msg_61_meter_bars(DAT_0000_34a3,DAT_0000_34a4);
    }
    break;
  case 0xf8a18:
    F_F97D8_set_reg_0F_AlcSeq((uint)DAT_0000_34a3);
    break;
  case 0xf8a26:
    DAT_0000_52ba_reg_5E_new = 1;
    DAT_0000_52bc_reg_5E_value = DAT_0000_34e4;
    goto LAB_f000_8c3a;
  case 0xf8a34:
    F_F9D71_set_reg_1B_CollectorVoltage((int)(uint)DAT_0000_34a3 >> 2);
    goto LAB_f000_8c3a;
  case 0xf8a46:
    F_F9EF9_set_reg_96_AGCTYPE(DAT_0000_34a3 & 0xf);
    goto LAB_f000_8c3a;
  case 0xf8a55:
    F_F921C_msg_6B_line_profile(&DAT_0000_34a2_bus_message_bytes);
    DAT_0000_5222_reg_D9_new = 1;
    DAT_0000_5224_reg_D9_value = CONCAT11(DAT_0000_34a3,DAT_0000_34a4);
    goto LAB_f000_8c3a;
  case 0xf8a7c:
    F_F781C_msg_6E_search_curve(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8a88:
    F_F78D9_msg_70_photo_unit(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8a94:
    F_F7921_msg_71_low_vacuum(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8aa0:
    F_F7B6D_msg_72_scan(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8aac:
    F_F7C70_msg_73_pcd(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8ab8:
    F_F7CC5_msg_74_vent_lock(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8ac4:
    F_F7D02_msg_75(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8ad0:
    F_F7D9A_msg_77(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8adc:
    F_F7EF4_msg_78_stage_type(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8ae8:
    F_F8469_msg_79_chamber_scope(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8af4:
    F_F98FC_set_reg_11_Accv((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b02:
    F_F9945_set_reg_12_Fila((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b10:
    F_F997D_set_reg_13_GunBiasC((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b1e:
    F_F9999_set_reg_14_GunBiasF((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b2c:
    F_F99D1_set_reg_20_GunAlinXT((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b3a:
    F_F99ED_set_reg_22_GunAlinXS((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b48:
    F_F9A09_set_reg_21_GunAlinYT((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b56:
    F_F9A25_set_reg_23_GunAlinYS((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8b64:
    F_F9A88_set_reg_30_CL(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8b70:
    F_F82BE_msg_89_objective(&DAT_0000_34a2_bus_message_bytes);
    break;
  case 0xf8b7c:
    F_F9BC2_set_reg_40_StigX(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8b88:
    F_F9BDE_set_reg_41_StigY(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8b94:
    F_F9BA6_set_reg_35_DFCLevel((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8ba2:
    F_F9C99_set_reg_50_Mag((uint)DAT_0000_34a3);
    goto LAB_f000_8c3a;
  case 0xf8bb0:
    F_F9D39_set_reg_60_FineShiftX(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8bbc:
    F_F9D55_set_reg_61_FineShiftY(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8bc8:
    F_F9D1D_set_reg_70_AfcCurr(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8bd4:
    DAT_0000_512a_reg_62_new = 1;
    DAT_0000_512c_reg_62_value = (uint)DAT_0000_34a3;
    goto LAB_f000_8c3a;
  case 0xf8be3:
    DAT_0000_512e_reg_63_new = 1;
    DAT_0000_5130_reg_63_value = (uint)DAT_0000_34a3;
    goto LAB_f000_8c3a;
  case 0xf8bf2:
    F_F9D01_set_reg_52_Scan_rotation(DAT_0000_34ea);
    goto LAB_f000_8c3a;
  case 0xf8bfe:
    F_F9D8D_set_reg_80_Cont(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8c0a:
    F_F9DA9_set_reg_81_Brt(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8c16:
    F_F9DFD_set_reg_84_ShadowLevel(DAT_0000_34e4);
    goto LAB_f000_8c3a;
  case 0xf8c22:
    F_F9DE1_set_reg_86_Suppress(DAT_0000_34e4);
LAB_f000_8c3a:
    F_F4BFC_mark_something_new();
    break;
  case 0xf8c2e:
    F_F7F6E_msg_EF_version(&DAT_0000_34a2_bus_message_bytes);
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


/* ==== F_F8F3D_set_pc_was_silent f8f3:000d */

void __cdecl16far F_F8F3D_set_pc_was_silent(undefined2 param_1)

{
  DAT_0000_352e_pc_was_silent = param_1;
  return;
}


/* ==== F_F8F4F_get_pc_was_silent f8f3:001f */

undefined2 __cdecl16far F_F8F4F_get_pc_was_silent(void)

{
  return DAT_0000_352e_pc_was_silent;
}


/* ==== F_F8F5E_timed_jobs f8f3:002e */

void __cdecl16far F_F8F5E_timed_jobs(void)

{
  if (DAT_0000_3522_job_every_tick == 1) {
    DAT_0000_3522_job_every_tick = 0;
  }
  if (DAT_0000_3524_job_freeze_250ms == 1) {
    F_F56C0_freeze_pending_check();
    DAT_0000_3524_job_freeze_250ms = 0;
  }
  if (DAT_0000_3526_job_photo_text_50ms == 1) {
    F_F5DB8_photo_text(1,0,(undefined1 *)0x0,0);
    DAT_0000_3526_job_photo_text_50ms = 0;
  }
  if (DAT_0000_3528_job_evac_request_500ms == 1) {
    F_F4C5E_answer_evac_request();
    DAT_0000_3528_job_evac_request_500ms = 0;
  }
  if (DAT_0000_352a_job_pc_watchdog == 1) {
    F_F4C88_pc_watchdog_check();
    DAT_0000_352a_job_pc_watchdog = 0;
  }
  if (DAT_0000_352c_job_report_timeout == 1) {
    F_F2647_set_awaited_report(0xff);
    F_F2689_report_timeout();
    DAT_0000_352c_job_report_timeout = 0;
    F_F0BD7_debug_puts(s_timer6_timeout_0000_1a50);
    F_F0B8C_debug_putc(0xd);
  }
  return;
}


/* ==== F_F8FFC_panel_watchdog_start f8f3:00cc */

void __cdecl16far F_F8FFC_panel_watchdog_start(void)

{
  DAT_0000_3534_pc_watchdog_ticks = 0;
  DAT_0000_3530_pc_watchdog_on = 1;
  F_F70C0_set_pc_alive(0);
  return;
}


/* ==== F_F901E_panel_watchdog_stop f8f3:00ee */

void __cdecl16far F_F901E_panel_watchdog_stop(void)

{
  DAT_0000_3530_pc_watchdog_on = 0;
  return;
}


/* ==== F_F9030_report_timer_start f8f3:0100 */

void __cdecl16far F_F9030_report_timer_start(void)

{
  DAT_0000_3536_report_timer_ticks = 0;
  DAT_0000_3532_report_timer_on = 1;
  return;
}


/* ==== F_F9048_report_timer_stop f8f3:0118 */

void __cdecl16far F_F9048_report_timer_stop(void)

{
  DAT_0000_3532_report_timer_on = 0;
  return;
}


/* ==== F_F905A_tick_5ms f8f3:012a */

void __cdecl16far F_F905A_tick_5ms(void)

{
  int iVar1;
  
  DAT_0000_3538_tick_count_every = DAT_0000_3538_tick_count_every + 1;
  if (DAT_0000_3538_tick_count_every == 1) {
    DAT_0000_3538_tick_count_every = 0;
    DAT_0000_3522_job_every_tick = 1;
  }
  DAT_0000_353a_freeze_ticks = DAT_0000_353a_freeze_ticks + 1;
  if (DAT_0000_353a_freeze_ticks == 0x32) {
    DAT_0000_353a_freeze_ticks = 0;
    DAT_0000_3524_job_freeze_250ms = 1;
  }
  DAT_0000_353c_photo_text_ticks = DAT_0000_353c_photo_text_ticks + 1;
  if (DAT_0000_353c_photo_text_ticks == 10) {
    DAT_0000_353c_photo_text_ticks = 0;
    DAT_0000_3526_job_photo_text_50ms = 1;
  }
  iVar1 = F_F8F4F_get_pc_was_silent();
  if ((iVar1 == 1) && (DAT_0000_353e_evac_request_ticks = DAT_0000_353e_evac_request_ticks + 1, DAT_0000_353e_evac_request_ticks == 100)) {
    DAT_0000_353e_evac_request_ticks = 0;
    DAT_0000_3528_job_evac_request_500ms = 1;
    F_F8F3D_set_pc_was_silent(0);
  }
  if ((DAT_0000_3530_pc_watchdog_on == 1) && (DAT_0000_3534_pc_watchdog_ticks = DAT_0000_3534_pc_watchdog_ticks + 1, DAT_0000_3534_pc_watchdog_ticks == 500)) {
    DAT_0000_3534_pc_watchdog_ticks = 0;
    DAT_0000_352a_job_pc_watchdog = 1;
  }
  if ((DAT_0000_3532_report_timer_on == 1) && (DAT_0000_3536_report_timer_ticks = DAT_0000_3536_report_timer_ticks + 1, DAT_0000_3536_report_timer_ticks == 200)) {
    DAT_0000_3536_report_timer_ticks = 0;
    DAT_0000_352c_job_report_timeout = 1;
    DAT_0000_3532_report_timer_on = 0;
  }
  return;
}


/* ==== F_F9118_set_auto_scan_timer_0 f8f3:01e8 */

undefined1 __cdecl16far F_F9118_set_auto_scan_timer_0(undefined2 param_1)

{
  out(0x316,0x36);
  out(0x310,(undefined1)param_1);
  out(0x310,param_1._1_1_);
  return param_1._1_1_;
}


/* ==== F_F9139_set_auto_scan_timer_1 f8f3:0209 */

undefined1 __cdecl16far F_F9139_set_auto_scan_timer_1(undefined2 param_1)

{
  out(0x316,0x76);
  out(0x312,(undefined1)param_1);
  out(0x312,param_1._1_1_);
  return param_1._1_1_;
}


/* ==== F_F915A_set_auto_scan_timer_2 f8f3:022a */

undefined1 __cdecl16far F_F915A_set_auto_scan_timer_2(undefined2 param_1)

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
  F_F9118_set_auto_scan_timer_0(0xd5);
  F_F9139_set_auto_scan_timer_1(0xd5);
  F_F915A_set_auto_scan_timer_2(0xd5);
  return;
}


/* ==== F_F91C3_set_lv_table_entry f91c:0003 */

void __cdecl16far F_F91C3_set_lv_table_entry(byte param_1,undefined1 param_2,undefined1 param_3)

{
  *(undefined1 *)((uint)param_1 * 2 + 0x3140) = param_3;
  *(undefined1 *)((uint)param_1 * 2 + 0x3141) = param_2;
  return;
}


/* ==== F_F91EB_lv_table_ptr f91c:002b */

undefined2 __cdecl16far F_F91EB_lv_table_ptr(void)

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


/* ==== F_F9316_link_msg_0080_spot_texts f931:0006 */

void __cdecl16far F_F9316_link_msg_0080_spot_texts(undefined4 param_1)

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


/* ==== F_F9356_cdb_CE_80_spot_texts f931:0046 */

void __cdecl16far F_F9356_cdb_CE_80_spot_texts(undefined2 param_1,undefined2 param_2,byte param_3)

{
  F_F245C_dma_setup(0,0x342c,0x40,(uint)param_3);
  F_F2556_scsi_data_phase(0,(uint)param_3);
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  return;
}


/* ==== F_F9393_link_msg_0F08_lv_picture f931:0083 */

void __cdecl16far F_F9393_link_msg_0F08_lv_picture(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined2 local_8;
  undefined2 uStack_6;
  undefined2 uStack_4;
  
  local_8 = DAT_0000_1f0a_link_ack_lv;
  uStack_6 = DAT_0000_1f0c;
  uStack_4 = DAT_0000_1f0e;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 5) == '\x02') {
    DAT_0000_3824_lv_picture_blocks = CONCAT11(*(undefined1 *)(iVar1 + 7),*(undefined1 *)(iVar1 + 6));
    F_F0371_delay(1000);
    DAT_0000_3828_lv_picture_position = 0;
    DAT_0000_3826_lv_picture_block_number = 0;
  }
  else {
    if (*(char *)(iVar1 + 5) != '\x04') {
      return;
    }
    F_FB2B2_memcpy((undefined2 *)CONCAT22(0x40,(undefined2 *)(DAT_0000_3828_lv_picture_position + 0x347c)),
            (undefined2 *)CONCAT22(uVar2,(undefined2 *)(iVar1 + 6)),0x283);
    DAT_0000_3828_lv_picture_position = DAT_0000_3828_lv_picture_position + 0x283;
    DAT_0000_3826_lv_picture_block_number = DAT_0000_3826_lv_picture_block_number + 1;
    if (DAT_0000_3826_lv_picture_block_number == DAT_0000_3824_lv_picture_blocks) {
      F_F94B5_set_semdata_ready(1);
      return;
    }
    F_F0371_delay(1000);
  }
  F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_8),6);
  F_F086A_link_put_byte(DAT_0000_3826_lv_picture_block_number);
  return;
}


/* ==== F_F945F_cdb_D5_82_read_auto_data f931:014f */

void __cdecl16far F_F945F_cdb_D5_82_read_auto_data(void)

{
  undefined1 in_stack_0000000b;
  undefined1 in_stack_0000000c;
  
  F_F245C_dma_setup(0,0x347c,0x40,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F2556_scsi_data_phase(0,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  F_F94B5_set_semdata_ready(0);
  return;
}


/* ==== F_F94B5_set_semdata_ready f931:01a5 */

void __cdecl16far F_F94B5_set_semdata_ready(undefined1 param_1)

{
  DAT_0000_507c_semdata_ready = param_1;
  return;
}


/* ==== F_F94C7_get_semdata_ready f931:01b7 */

undefined1 __cdecl16far F_F94C7_get_semdata_ready(void)

{
  return DAT_0000_507c_semdata_ready;
}


/* ==== F_F94D8_link_msg_0811_auto_data f931:01c8 */

void __cdecl16far F_F94D8_link_msg_0811_auto_data(undefined4 param_1)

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
  
  local_c = DAT_0000_1f10_link_ack_auto;
  uStack_a = DAT_0000_1f12;
  uStack_8 = DAT_0000_1f14;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 6) == '\0') {
    F_F9636_set_autodata_ready(0);
    DAT_0000_382a_auto_data_position = 0;
    F_F96AF_set_autodata_size(0);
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
  F_FB2B2_memcpy((undefined2 *)(ulong)CONCAT12(0x40,DAT_0000_382a_auto_data_position + 0x347c),
          (undefined2 *)CONCAT22(uVar2,(undefined2 *)(iVar1 + 7)),local_6);
  DAT_0000_382a_auto_data_position = DAT_0000_382a_auto_data_position + local_6;
  F_F96AF_set_autodata_size(DAT_0000_382a_auto_data_position);
  if ((uint)local_3 == local_4 + 1) {
    F_F9636_set_autodata_ready(1);
    F_F0BD7_debug_puts(s_auto_data_end_0000_1a7f);
    F_F0B8C_debug_putc(0xd);
  }
  else {
    F_F0371_delay(1000);
    F_F08A9_link_send((undefined2 *)CONCAT22(unaff_SS,&local_c),6);
  }
  return;
}


/* ==== F_F9636_set_autodata_ready f931:0326 */

void __cdecl16far F_F9636_set_autodata_ready(undefined1 param_1)

{
  DAT_0000_507d_autodata_ready = param_1;
  return;
}


/* ==== F_F9648_get_autodata_ready f931:0338 */

undefined1 __cdecl16far F_F9648_get_autodata_ready(void)

{
  return DAT_0000_507d_autodata_ready;
}


/* ==== F_F9659_cdb_D5_84_read_auto_data f931:0349 */

void __cdecl16far F_F9659_cdb_D5_84_read_auto_data(void)

{
  undefined1 in_stack_0000000b;
  undefined1 in_stack_0000000c;
  
  F_F245C_dma_setup(0,0x347c,0x40,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F2556_scsi_data_phase(0,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F25CD_scsi_run_transfer();
  F_F244A_scsi_set_status(0);
  F_F9636_set_autodata_ready(0);
  return;
}


/* ==== F_F96AF_set_autodata_size f931:039f */

void __cdecl16far F_F96AF_set_autodata_size(undefined2 param_1)

{
  DAT_0000_507e_autodata_size = param_1;
  return;
}


/* ==== F_F96C1_get_autodata_size f931:03b1 */

undefined2 __cdecl16far F_F96C1_get_autodata_size(void)

{
  return DAT_0000_507e_autodata_size;
}


/* ==== F_F96D0_set_autodata_position f931:03c0 */

void __cdecl16far F_F96D0_set_autodata_position(undefined2 param_1)

{
  DAT_0000_5080_autodata_position = param_1;
  return;
}


/* ==== F_F96E2_autodata_add_word f931:03d2 */

void __cdecl16far F_F96E2_autodata_add_word(undefined1 param_1)

{
  undefined2 unaff_SS;
  
  F_FB2B2_memcpy((undefined2 *)CONCAT22(0x40,(undefined2 *)(DAT_0000_5080_autodata_position + 0x347c)),
          (undefined2 *)CONCAT22(unaff_SS,&param_1),2);
  DAT_0000_5080_autodata_position = DAT_0000_5080_autodata_position + 2;
  F_F96AF_set_autodata_size(DAT_0000_5080_autodata_position);
  return;
}


/* ==== F_F9715_set_holder f971:0005 */

void __cdecl16far F_F9715_set_holder(undefined2 param_1)

{
  DAT_0000_5082_holder = param_1;
  return;
}


/* ==== F_F9727_get_holder f971:0017 */

undefined2 __cdecl16far F_F9727_get_holder(void)

{
  return DAT_0000_5082_holder;
}


/* ==== F_F9736_set_link_auto_running f971:0026 */

void __cdecl16far F_F9736_set_link_auto_running(undefined2 param_1)

{
  DAT_0000_5084_link_auto_running = param_1;
  return;
}


/* ==== F_F9748_get_link_auto_running f971:0038 */

undefined2 __cdecl16far F_F9748_get_link_auto_running(void)

{
  return DAT_0000_5084_link_auto_running;
}


/* ==== F_F9757_set_link_hv_ready f975:0007 */

void __cdecl16far F_F9757_set_link_hv_ready(undefined2 param_1)

{
  DAT_0000_1a8e_link_hv_ready = param_1;
  return;
}


/* ==== F_F9769_get_link_hv_ready f975:0019 */

undefined2 __cdecl16far F_F9769_get_link_hv_ready(void)

{
  return DAT_0000_1a8e_link_hv_ready;
}


/* ==== F_F9778_set_reg_01_EvacSeq f975:0028 */

void __cdecl16far F_F9778_set_reg_01_EvacSeq(int param_1)

{
  int iVar1;
  
  DAT_0000_508a_reg_01_new = 1;
  DAT_0000_508c_reg_01_value = param_1;
  if (param_1 == 5) {
    F_F5DB8_photo_text(10,0,(undefined1 *)0x0,0);
    F_F4B3B_set_reg_07_quietly(0);
  }
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    iVar1 = F_F9769_get_link_hv_ready();
    if (iVar1 == 1) {
      F_FAE3A_bus_send_2((char)DAT_0000_508c_reg_01_value);
    }
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F97D8_set_reg_0F_AlcSeq f975:0088 */

void __cdecl16far F_F97D8_set_reg_0F_AlcSeq(undefined2 param_1)

{
  DAT_0000_50ba_reg_0F_new = 1;
  DAT_0000_50bc_reg_0F_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F97F4_set_vacuum_mode f975:00a4 */

void __cdecl16far F_F97F4_set_vacuum_mode(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  
  DAT_0000_5086_reg_00_new = 1;
  DAT_0000_5088_reg_00_value = param_1;
  DAT_0000_50a4_reg_07_value = 0;
  F_F5DB8_photo_text(10,0,(undefined1 *)0x0,0);
  F_F5DB8_photo_text(0x14,param_1,(undefined1 *)0x0,0);
  iVar2 = F_F011E_is_5900_family();
  if (iVar2 == 1) {
    iVar2 = F_F9769_get_link_hv_ready();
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


/* ==== F_F9861_set_reg_02_EvacErr f975:0111 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F9861_set_reg_02_EvacErr(undefined2 param_1)

{
  DAT_0000_508e_reg_02_new = 1;
  _DAT_0000_5090_reg_02_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F987D_set_reg_03_EvacAtt f975:012d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F987D_set_reg_03_EvacAtt(undefined2 param_1)

{
  DAT_0000_5092_reg_03_new = 1;
  _DAT_0000_5094_reg_03_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9899_get_reg_03_EvacAtt f975:0149 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16far F_F9899_get_reg_03_EvacAtt(void)

{
  return _DAT_0000_5094_reg_03_value;
}


/* ==== F_F98A8_set_reg_0E_VentMode f975:0158 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_F98A8_set_reg_0E_VentMode(undefined2 param_1)

{
  DAT_0000_52da_reg_0E_new = 1;
  _DAT_0000_52dc_reg_0E_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F98C4_set_reg_10_HT f975:0174 */

void __cdecl16far F_F98C4_set_reg_10_HT(undefined2 param_1)

{
  DAT_0000_50be_reg_10_new = 1;
  DAT_0000_50c0_reg_10_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F98E0_set_reg_15_LoadCurr f975:0190 */

void __cdecl16far F_F98E0_set_reg_15_LoadCurr(undefined2 param_1)

{
  DAT_0000_50d2_reg_15_new = 1;
  DAT_0000_50d4_reg_15_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F98FC_set_reg_11_Accv f975:01ac */

void __cdecl16far F_F98FC_set_reg_11_Accv(uint param_1)

{
  int iVar1;
  
  DAT_0000_50c2_reg_11_new = 1;
  DAT_0000_50c4_reg_11_value = param_1;
  F_F5DB8_photo_text(2,param_1,(undefined1 *)0x0,0);
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_FAE3A_bus_send_2((char)param_1);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9945_set_reg_12_Fila f975:01f5 */

void __cdecl16far F_F9945_set_reg_12_Fila(undefined2 param_1)

{
  DAT_0000_50c6_reg_12_new = 1;
  DAT_0000_50c8_reg_12_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9961_set_reg_1A_Fila_D_A f975:0211 */

void __cdecl16far F_F9961_set_reg_1A_Fila_D_A(undefined2 param_1)

{
  DAT_0000_52b6_reg_1A_new = 1;
  DAT_0000_52b8_reg_1A_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F997D_set_reg_13_GunBiasC f975:022d */

void __cdecl16far F_F997D_set_reg_13_GunBiasC(undefined2 param_1)

{
  DAT_0000_50ca_reg_13_new = 1;
  DAT_0000_50cc_reg_13_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9999_set_reg_14_GunBiasF f975:0249 */

void __cdecl16far F_F9999_set_reg_14_GunBiasF(undefined2 param_1)

{
  DAT_0000_50ce_reg_14_new = 1;
  DAT_0000_50d0_reg_14_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F99B5_set_reg_16_FilaLamp f975:0265 */

void __cdecl16far F_F99B5_set_reg_16_FilaLamp(undefined2 param_1)

{
  DAT_0000_523e_reg_16_new = 1;
  DAT_0000_5240_reg_16_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F99D1_set_reg_20_GunAlinXT f975:0281 */

void __cdecl16far F_F99D1_set_reg_20_GunAlinXT(undefined2 param_1)

{
  DAT_0000_50d6_reg_20_new = 1;
  DAT_0000_50d8_reg_20_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F99ED_set_reg_22_GunAlinXS f975:029d */

void __cdecl16far F_F99ED_set_reg_22_GunAlinXS(undefined2 param_1)

{
  DAT_0000_50de_reg_22_new = 1;
  DAT_0000_50e0_reg_22_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A09_set_reg_21_GunAlinYT f975:02b9 */

void __cdecl16far F_F9A09_set_reg_21_GunAlinYT(undefined2 param_1)

{
  DAT_0000_50da_reg_21_new = 1;
  DAT_0000_50dc_reg_21_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A25_set_reg_23_GunAlinYS f975:02d5 */

void __cdecl16far F_F9A25_set_reg_23_GunAlinYS(undefined2 param_1)

{
  DAT_0000_50e2_reg_23_new = 1;
  DAT_0000_50e4_reg_23_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A41_set_reg_24_BeamBlank f975:02f1 */

void __cdecl16far F_F9A41_set_reg_24_BeamBlank(undefined2 param_1)

{
  DAT_0000_50e6_reg_24_new = 1;
  DAT_0000_50e8_reg_24_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A5D_set_reg_25_EmpMode f975:030d */

void __cdecl16far F_F9A5D_set_reg_25_EmpMode(undefined2 param_1)

{
  DAT_0000_52b2_reg_25_new = 1;
  DAT_0000_52b4_reg_25_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9A79_get_emp_mode f975:0329 */

undefined2 __cdecl16far F_F9A79_get_emp_mode(void)

{
  return DAT_0000_52b4_reg_25_value;
}


/* ==== F_F9A88_set_reg_30_CL f975:0338 */

void __cdecl16far F_F9A88_set_reg_30_CL(uint param_1)

{
  int iVar1;
  
  DAT_0000_50ea_reg_30_new = 1;
  DAT_0000_50ec_reg_30_value = param_1;
  F_F5DB8_photo_text(5,param_1,(undefined1 *)0x0,0);
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_FAE6B_bus_send_4(0,(char)DAT_0000_50ec_reg_30_value);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9AD2_set_reg_32_OLC f975:0382 */

void __cdecl16far F_F9AD2_set_reg_32_OLC(undefined2 param_1)

{
  DAT_0000_50ee_reg_32_new = 1;
  DAT_0000_50f0_reg_32_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9AEE_set_reg_33_OLF f975:039e */

void __cdecl16far F_F9AEE_set_reg_33_OLF(undefined2 param_1)

{
  DAT_0000_50f2_reg_33_new = 1;
  DAT_0000_50f4_reg_33_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9B0A_set_reg_38_WD f975:03ba */

void __cdecl16far F_F9B0A_set_reg_38_WD(uint param_1)

{
  int iVar1;
  
  DAT_0000_5106_reg_38_new = 1;
  DAT_0000_5108_reg_38_value = param_1;
  F_F5DB8_photo_text(4,param_1,(undefined1 *)0x0,0);
  iVar1 = F_F011E_is_5900_family();
  if (iVar1 == 1) {
    F_FAE6B_bus_send_4(0,(char)param_1);
  }
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9B52_set_reg_34_OLCL_RESET f975:0402 */

void __cdecl16far F_F9B52_set_reg_34_OLCL_RESET(undefined2 param_1)

{
  DAT_0000_50f6_reg_34_new = 1;
  DAT_0000_50f8_reg_34_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9B6E_set_reg_37_OLWobb f975:041e */

void __cdecl16far F_F9B6E_set_reg_37_OLWobb(undefined2 param_1)

{
  DAT_0000_5102_reg_37_new = 1;
  DAT_0000_5104_reg_37_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9B8A_set_reg_36_DFC f975:043a */

void __cdecl16far F_F9B8A_set_reg_36_DFC(undefined2 param_1)

{
  DAT_0000_50fe_reg_36_new = 1;
  DAT_0000_5100_reg_36_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9BA6_set_reg_35_DFCLevel f975:0456 */

void __cdecl16far F_F9BA6_set_reg_35_DFCLevel(undefined2 param_1)

{
  DAT_0000_50fa_reg_35_new = 1;
  DAT_0000_50fc_reg_35_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9BC2_set_reg_40_StigX f975:0472 */

void __cdecl16far F_F9BC2_set_reg_40_StigX(undefined2 param_1)

{
  DAT_0000_510a_reg_40_new = 1;
  DAT_0000_510c_reg_40_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9BDE_set_reg_41_StigY f975:048e */

void __cdecl16far F_F9BDE_set_reg_41_StigY(undefined2 param_1)

{
  DAT_0000_510e_reg_41_new = 1;
  DAT_0000_5110_reg_41_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9BFA_set_image_source f975:04aa */

void __cdecl16far F_F9BFA_set_image_source(uint param_1)

{
  int iVar1;
  
  DAT_0000_514a_reg_82_new = 1;
  DAT_0000_514c_reg_82_value = param_1;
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


/* ==== F_F9C8A_get_reg_82_Ims f975:053a */

undefined2 __cdecl16far F_F9C8A_get_reg_82_Ims(void)

{
  return DAT_0000_514c_reg_82_value;
}


/* ==== F_F9C99_set_reg_50_Mag f975:0549 */

void __cdecl16far F_F9C99_set_reg_50_Mag(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  DAT_0000_5112_reg_50_new = 1;
  DAT_0000_5114_reg_50_value = param_1;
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


/* ==== F_F9CF5_msg_4E_empty f975:05a5 */

undefined2 __cdecl16far F_F9CF5_msg_4E_empty(void)

{
  return 0x40;
}


/* ==== F_F9D01_set_reg_52_Scan_rotation f975:05b1 */

void __cdecl16far F_F9D01_set_reg_52_Scan_rotation(undefined2 param_1)

{
  DAT_0000_511a_reg_52_new = 1;
  DAT_0000_511c_reg_52_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D1D_set_reg_70_AfcCurr f975:05cd */

void __cdecl16far F_F9D1D_set_reg_70_AfcCurr(undefined2 param_1)

{
  DAT_0000_513a_reg_70_new = 1;
  DAT_0000_513c_reg_70_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D39_set_reg_60_FineShiftX f975:05e9 */

void __cdecl16far F_F9D39_set_reg_60_FineShiftX(undefined2 param_1)

{
  DAT_0000_5122_reg_60_new = 1;
  DAT_0000_5124_reg_60_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D55_set_reg_61_FineShiftY f975:0605 */

void __cdecl16far F_F9D55_set_reg_61_FineShiftY(undefined2 param_1)

{
  DAT_0000_5126_reg_61_new = 1;
  DAT_0000_5128_reg_61_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D71_set_reg_1B_CollectorVoltage f975:0621 */

void __cdecl16far F_F9D71_set_reg_1B_CollectorVoltage(undefined2 param_1)

{
  DAT_0000_52de_reg_1B_new = 1;
  DAT_0000_52e0_reg_1B_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9D8D_set_reg_80_Cont f975:063d */

void __cdecl16far F_F9D8D_set_reg_80_Cont(undefined2 param_1)

{
  DAT_0000_5142_reg_80_new = 1;
  DAT_0000_5144_reg_80_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9DA9_set_reg_81_Brt f975:0659 */

void __cdecl16far F_F9DA9_set_reg_81_Brt(undefined2 param_1)

{
  DAT_0000_5146_reg_81_new = 1;
  DAT_0000_5148_reg_81_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9DC5_set_reg_8C_BrtFine f975:0675 */

void __cdecl16far F_F9DC5_set_reg_8C_BrtFine(undefined2 param_1)

{
  DAT_0000_52ca_reg_8C_new = 1;
  DAT_0000_52cc_reg_8C_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9DE1_set_reg_86_Suppress f975:0691 */

void __cdecl16far F_F9DE1_set_reg_86_Suppress(undefined2 param_1)

{
  DAT_0000_515a_reg_86_new = 1;
  DAT_0000_515c_reg_86_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9DFD_set_reg_84_ShadowLevel f975:06ad */

void __cdecl16far F_F9DFD_set_reg_84_ShadowLevel(undefined2 param_1)

{
  DAT_0000_5152_reg_84_new = 1;
  DAT_0000_5154_reg_84_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E19_set_reg_92_AFD f975:06c9 */

void __cdecl16far F_F9E19_set_reg_92_AFD(undefined2 param_1)

{
  DAT_0000_516a_reg_92_new = 1;
  DAT_0000_516c_reg_92_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E35_set_reg_91_ASD f975:06e5 */

void __cdecl16far F_F9E35_set_reg_91_ASD(undefined2 param_1)

{
  DAT_0000_5166_reg_91_new = 1;
  DAT_0000_5168_reg_91_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E51_set_reg_90_ACB f975:0701 */

void __cdecl16far F_F9E51_set_reg_90_ACB(undefined2 param_1)

{
  DAT_0000_5162_reg_90_new = 1;
  DAT_0000_5164_reg_90_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E6D_set_reg_93_AGC f975:071d */

void __cdecl16far F_F9E6D_set_reg_93_AGC(undefined2 param_1)

{
  DAT_0000_51b6_reg_93_new = 1;
  DAT_0000_51b8_reg_93_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9E89_set_reg_97_AFS f975:0739 */

void __cdecl16far F_F9E89_set_reg_97_AFS(undefined2 param_1)

{
  DAT_0000_52d2_reg_97_new = 1;
  DAT_0000_52d4_reg_97_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9EA5_set_reg_98_AGA f975:0755 */

void __cdecl16far F_F9EA5_set_reg_98_AGA(undefined2 param_1)

{
  DAT_0000_52d6_reg_98_new = 1;
  DAT_0000_52d8_reg_98_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9EC1_set_reg_94_PHOTO_AUTO f975:0771 */

void __cdecl16far F_F9EC1_set_reg_94_PHOTO_AUTO(undefined2 param_1)

{
  DAT_0000_51ce_reg_94_new = 1;
  DAT_0000_51d0_reg_94_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9EDD_set_reg_95_ACCV_AUTO f975:078d */

void __cdecl16far F_F9EDD_set_reg_95_ACCV_AUTO(undefined2 param_1)

{
  DAT_0000_523a_reg_95_new = 1;
  DAT_0000_523c_reg_95_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9EF9_set_reg_96_AGCTYPE f975:07a9 */

void __cdecl16far F_F9EF9_set_reg_96_AGCTYPE(undefined2 param_1)

{
  DAT_0000_52ce_reg_96_new = 1;
  DAT_0000_52d0_reg_96_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F15_get_reg_96_AGCTYPE f975:07c5 */

undefined2 __cdecl16far F_F9F15_get_reg_96_AGCTYPE(void)

{
  return DAT_0000_52d0_reg_96_value;
}


/* ==== F_F9F24_set_reg_F3_PcdStatus f975:07d4 */

void __cdecl16far F_F9F24_set_reg_F3_PcdStatus(undefined2 param_1)

{
  DAT_0000_51fa_reg_F3_new = 1;
  DAT_0000_51fc_reg_F3_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F40_set_reg_F2_PcdMode f975:07f0 */

void __cdecl16far F_F9F40_set_reg_F2_PcdMode(undefined2 param_1)

{
  DAT_0000_51fe_reg_F2_new = 1;
  DAT_0000_5200_reg_F2_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F5C_set_reg_F4_PcdWarning f975:080c */

void __cdecl16far F_F9F5C_set_reg_F4_PcdWarning(undefined2 param_1)

{
  DAT_0000_5202_reg_F4_new = 1;
  DAT_0000_5204_reg_F4_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F78_set_reg_F0_VsitfStatus f975:0828 */

void __cdecl16far F_F9F78_set_reg_F0_VsitfStatus(undefined2 param_1)

{
  DAT_0000_51de_reg_F0_new = 1;
  DAT_0000_51e0_reg_F0_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9F94_set_reg_F1_VentLockMode f975:0844 */

void __cdecl16far F_F9F94_set_reg_F1_VentLockMode(undefined2 param_1)

{
  DAT_0000_51e2_reg_F1_new = 1;
  DAT_0000_51e4_reg_F1_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9FB0_set_reg_C2_EsitfStatus f975:0860 */

void __cdecl16far F_F9FB0_set_reg_C2_EsitfStatus(undefined2 param_1)

{
  DAT_0000_51e6_reg_C2_new = 1;
  DAT_0000_51e8_reg_C2_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9FCC_set_reg_C3_EsitfExt f975:087c */

void __cdecl16far F_F9FCC_set_reg_C3_EsitfExt(undefined2 param_1)

{
  DAT_0000_51ea_reg_C3_new = 1;
  DAT_0000_51ec_reg_C3_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_F9FE8_set_reg_C4_EsitfCh f975:0898 */

void __cdecl16far F_F9FE8_set_reg_C4_EsitfCh(undefined2 param_1)

{
  DAT_0000_51ee_reg_C4_new = 1;
  DAT_0000_51f0_reg_C4_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA004_set_reg_C5_EsitfPort f975:08b4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA004_set_reg_C5_EsitfPort(undefined2 param_1)

{
  DAT_0000_51f2_reg_C5_new = 1;
  _DAT_0000_51f4_reg_C5_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA020_set_reg_C6_EsitfErr f975:08d0 */

void __cdecl16far F_FA020_set_reg_C6_EsitfErr(undefined2 param_1)

{
  DAT_0000_51f6_reg_C6_new = 1;
  DAT_0000_51f8_reg_C6_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA03C_set_reg_E5_StgMove f975:08ec */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA03C_set_reg_E5_StgMove(undefined2 param_1)

{
  DAT_0000_52be_reg_E5_new = 1;
  _DAT_0000_52c0_reg_E5_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA058_set_reg_E6_StgBacklash_mode f975:0908 */

void __cdecl16far F_FA058_set_reg_E6_StgBacklash_mode(undefined2 param_1)

{
  DAT_0000_52c2_reg_E6_new = 1;
  DAT_0000_52c4_reg_E6_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA074_set_reg_E7_holder f975:0924 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA074_set_reg_E7_holder(undefined2 param_1)

{
  DAT_0000_52c6_reg_E7_new = 1;
  _DAT_0000_52c8_reg_E7_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA090_get_reg_E7_holder f975:0940 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 __cdecl16far F_FA090_get_reg_E7_holder(void)

{
  return _DAT_0000_52c8_reg_E7_value;
}


/* ==== F_FA09F_set_reg_BE_SCS_mode f975:094f */

void __cdecl16far F_FA09F_set_reg_BE_SCS_mode(int param_1)

{
  undefined2 uVar1;
  
  if (param_1 == 0) {
    uVar1 = DAT_0000_5114_reg_50_value;
  }
  else {
    uVar1 = 0;
  }
  F_F5B3F_out_170_mag_code((char)uVar1);
  DAT_0000_52e2_reg_BE_new = 1;
  DAT_0000_52e4_reg_BE_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA0D1_set_reg_19_FilaMode f975:0981 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA0D1_set_reg_19_FilaMode(undefined2 param_1)

{
  DAT_0000_5242_reg_19_new = 1;
  _DAT_0000_5244_reg_19_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA0ED_set_reg_E9_VT1 f975:099d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA0ED_set_reg_E9_VT1(undefined2 param_1)

{
  DAT_0000_5246_reg_E9_new = 1;
  _DAT_0000_5248_reg_E9_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA109_set_reg_EA_VT3 f975:09b9 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA109_set_reg_EA_VT3(undefined2 param_1)

{
  DAT_0000_524a_reg_EA_new = 1;
  _DAT_0000_524c_reg_EA_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA125_set_reg_EB_ChamberPressure f975:09d5 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA125_set_reg_EB_ChamberPressure(undefined2 param_1)

{
  DAT_0000_524e_reg_EB_new = 1;
  _DAT_0000_5250_reg_EB_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA141_set_reg_EC_GunPressure f975:09f1 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA141_set_reg_EC_GunPressure(undefined2 param_1)

{
  DAT_0000_5252_reg_EC_new = 1;
  _DAT_0000_5254_reg_EC_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA15D_set_reg_ED_SipMode f975:0a0d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA15D_set_reg_ED_SipMode(undefined2 param_1)

{
  DAT_0000_5256_reg_ED_new = 1;
  _DAT_0000_5258_reg_ED_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA179_set_reg_EE_SipPowerMode f975:0a29 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA179_set_reg_EE_SipPowerMode(undefined2 param_1)

{
  DAT_0000_525a_reg_EE_new = 1;
  _DAT_0000_525c_reg_EE_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA195_set_reg_EF_UHV_ProtectionMode f975:0a45 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FA195_set_reg_EF_UHV_ProtectionMode(undefined2 param_1)

{
  DAT_0000_525e_reg_EF_new = 1;
  _DAT_0000_5260_reg_EF_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA1B1_set_reg_F6_EvacPermission f975:0a61 */

void __cdecl16far F_FA1B1_set_reg_F6_EvacPermission(undefined2 param_1)

{
  DAT_0000_526e_reg_F6_new = 1;
  DAT_0000_5270_reg_F6_value = param_1;
  F_F4BFC_mark_something_new();
  return;
}


/* ==== F_FA1CD_set_single_capture fa1c:000d */

void __cdecl16far F_FA1CD_set_single_capture(undefined2 param_1)

{
  DAT_0000_52ee_single_capture_on = param_1;
  return;
}


/* ==== F_FA1DF_get_single_capture fa1c:001f */

undefined2 __cdecl16far F_FA1DF_get_single_capture(void)

{
  return DAT_0000_52ee_single_capture_on;
}


/* ==== F_FA1EE_set_single_capture_frames fa1c:002e */

void __cdecl16far F_FA1EE_set_single_capture_frames(undefined1 param_1)

{
  DAT_0000_52f0_single_capture_frames = param_1;
  return;
}


/* ==== F_FA200_get_single_capture_frames fa1c:0040 */

undefined1 __cdecl16far F_FA200_get_single_capture_frames(void)

{
  return DAT_0000_52f0_single_capture_frames;
}


/* ==== F_FA20F_set_prescan fa1c:004f */

void __cdecl16far F_FA20F_set_prescan(undefined2 param_1)

{
  DAT_0000_52e6_prescan_on = param_1;
  return;
}


/* ==== F_FA221_get_prescan fa1c:0061 */

undefined2 __cdecl16far F_FA221_get_prescan(void)

{
  return DAT_0000_52e6_prescan_on;
}


/* ==== F_FA230_set_acquire fa1c:0070 */

void __cdecl16far F_FA230_set_acquire(undefined2 param_1)

{
  DAT_0000_52e8_acquire_on = param_1;
  return;
}


/* ==== F_FA242_get_acquire fa1c:0082 */

undefined2 __cdecl16far F_FA242_get_acquire(void)

{
  return DAT_0000_52e8_acquire_on;
}


/* ==== F_FA251_set_prescan_frames fa1c:0091 */

void __cdecl16far F_FA251_set_prescan_frames(undefined1 param_1)

{
  DAT_0000_52ea_prescan_frames = param_1;
  return;
}


/* ==== F_FA263_get_prescan_frames fa1c:00a3 */

undefined1 __cdecl16far F_FA263_get_prescan_frames(void)

{
  return DAT_0000_52ea_prescan_frames;
}


/* ==== F_FA272_set_acquire_frames fa1c:00b2 */

void __cdecl16far F_FA272_set_acquire_frames(undefined1 param_1)

{
  DAT_0000_52eb_acquire_frames = param_1;
  return;
}


/* ==== F_FA284_get_acquire_frames fa1c:00c4 */

undefined1 __cdecl16far F_FA284_get_acquire_frames(void)

{
  return DAT_0000_52eb_acquire_frames;
}


/* ==== F_FA293_empty_C1 fa1c:00d3 */

void __cdecl16far F_FA293_empty_C1(void)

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
    F_FA251_set_prescan_frames((char)local_40);
    F_FA272_set_acquire_frames((char)((uint3)local_40 >> 8));
    goto LAB_f000_a365;
  }
  if (local_44 == '\0' && local_43 == '\0') {
    F_FA293_empty_C1();
    F_FA20F_set_prescan(1);
  }
  else {
    if ((local_44 != '\x01') || (local_43 != '\0')) goto LAB_f000_a365;
    F_FA1EE_set_single_capture_frames((char)local_40);
    F_FA293_empty_C1();
    F_FA1CD_set_single_capture(1);
    iVar1 = F_F582E_get_scan_mode();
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
    local_4 = ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_537d_bus_rx_read];
    while ((local_3 < local_4 && (DAT_0000_537d_bus_rx_read != DAT_0000_537e_bus_rx_end))) {
      DAT_0000_537d_bus_rx_read = DAT_0000_537d_bus_rx_read + 1;
      if (DAT_0000_537d_bus_rx_read == 0x80) {
        DAT_0000_537d_bus_rx_read = 0;
      }
      *(undefined1 *)(iVar4 + (uint)local_3) = ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_537d_bus_rx_read];
      local_3 = local_3 + 1;
    }
    iVar1 = (uint)extraout_AH << 8;
    DAT_0000_537d_bus_rx_read = DAT_0000_537d_bus_rx_read + 1;
    if (DAT_0000_537d_bus_rx_read == 0x80) {
      DAT_0000_537d_bus_rx_read = 0;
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
  ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] = uVar1;
  bVar2 = in(0xf812);
  if ((bVar2 & 0x38) != 0) {
    out(0xf812,0x35);
    DAT_0000_5376_bus_rx_position = DAT_0000_537e_bus_rx_end;
    ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_537e_bus_rx_end] = 0;
  }
  out(0xf800,0x26);
  DAT_0000_5378_bus_rx_checksum = DAT_0000_5378_bus_rx_checksum + ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position];
  if (DAT_0000_5400_bus_timer_on != '\0') {
    DAT_0000_537b_bus_state_ticks = DAT_0000_537b_bus_state_ticks + '\x01';
  }
  if (((DAT_0000_5376_bus_rx_position == DAT_0000_537e_bus_rx_end) && (DAT_0000_52f5_bus_rx_length == 0xff)) &&
     (((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] != '\0')) {
    DAT_0000_5378_bus_rx_checksum = '\0';
    DAT_0000_537b_bus_state_ticks = '3';
    DAT_0000_5400_bus_timer_on = '\x01';
    if ((((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == -6) && (DAT_0000_537c_bus_state != -0xc)) {
      DAT_0000_5379_bus_node_now = 0;
      DAT_0000_5402_bus_node_index = 0;
      DAT_0000_5403_bus_tx_next = '\0';
      if (DAT_0000_537a_bus_own_address == ' ') {
        DAT_0000_537c_bus_state = -6;
LAB_f000_a54f:
        DAT_0000_5400_bus_timer_on = '\0';
        DAT_0000_537b_bus_state_ticks = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      else if (DAT_0000_537f_bus_retry_count == '\0') {
        DAT_0000_537c_bus_state = -0xb;
      }
      else {
        DAT_0000_537c_bus_state = -3;
      }
    }
    else if (DAT_0000_537c_bus_state == -0xd) {
      if (((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == DAT_0000_537a_bus_own_address) {
        if (DAT_0000_5401_bus_tx_read == DAT_0000_5404_bus_tx_write) {
          DAT_0000_537c_bus_state = -4;
        }
        else {
          DAT_0000_537c_bus_state = -0xf;
        }
        DAT_0000_537b_bus_state_ticks = '\0';
        DAT_0000_5400_bus_timer_on = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      else if (((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == -0xf) {
        DAT_0000_537c_bus_state = -0xc;
      }
LAB_f000_a5d3:
      DAT_0000_537f_bus_retry_count = '\x01';
    }
    else if (DAT_0000_537c_bus_state == -3) {
      if (((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == DAT_0000_537a_bus_own_address) {
        if (DAT_0000_5403_bus_tx_next != DAT_0000_537a_bus_own_address) {
          DAT_0000_5403_bus_tx_next = DAT_0000_537a_bus_own_address;
          goto LAB_f000_a54f;
        }
      }
      else if (((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == -2) {
LAB_f000_a61e:
        DAT_0000_537c_bus_state = -0xd;
      }
      else if (DAT_0000_5403_bus_tx_next != DAT_0000_537a_bus_own_address) {
        DAT_0000_5379_bus_node_now = ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position];
      }
    }
    else if (DAT_0000_537c_bus_state == -0xb) {
      if ((((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == -5) && (DAT_0000_5402_bus_node_index != 0xfd)) {
        DAT_0000_5402_bus_node_index = 0xfb;
      }
      else if ((DAT_0000_5402_bus_node_index == 0xfb) &&
              (DAT_0000_5402_bus_node_index = 0, ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == DAT_0000_537a_bus_own_address)) {
        DAT_0000_537b_bus_state_ticks = '\0';
        DAT_0000_5400_bus_timer_on = '\0';
        DAT_0000_5402_bus_node_index = 0xfd;
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      if (((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == -3) {
        DAT_0000_537c_bus_state = -3;
        goto LAB_f000_a5d3;
      }
    }
    else if (DAT_0000_537c_bus_state == -5) {
      if (DAT_0000_5379_bus_node_now == 0) {
        if (((undefined1 *)&DAT_0000_5405_bus_tx_step)[DAT_0000_5402_bus_node_index] !=
            ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position]) {
          DAT_0000_5402_bus_node_index = DAT_0000_5402_bus_node_index - 1;
        }
      }
      else if ((uint)(byte)((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == DAT_0000_5379_bus_node_now + 0x20) {
        ((undefined1 *)&DAT_0000_5406_bus_nodes)[DAT_0000_5402_bus_node_index] =
             ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position];
        DAT_0000_5402_bus_node_index = DAT_0000_5402_bus_node_index + 1;
        ((undefined1 *)&DAT_0000_5406_bus_nodes)[DAT_0000_5402_bus_node_index] = 0;
      }
      DAT_0000_537b_bus_state_ticks = '\0';
      DAT_0000_5400_bus_timer_on = '\0';
    }
    else {
      if (DAT_0000_537c_bus_state == -0x10) {
LAB_f000_a72d:
        DAT_0000_537c_bus_state = -4;
        goto LAB_f000_a54f;
      }
      if (DAT_0000_537c_bus_state == -0xc) {
        DAT_0000_52f3_bus_rx_bytes_left = ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] + '\x01';
        DAT_0000_52f5_bus_rx_length = ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position];
        DAT_0000_5378_bus_rx_checksum = ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position];
      }
      else if (DAT_0000_537c_bus_state == -0xe) {
        if ((((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] == -0xf) && (DAT_0000_5405_bus_tx_step != -0xc)) {
          DAT_0000_5405_bus_tx_step = -0xf;
        }
        else if (DAT_0000_5405_bus_tx_step == -0xf) {
          DAT_0000_5405_bus_tx_step = -0xc;
          DAT_0000_52f3_bus_rx_bytes_left = ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] + '\x01';
        }
        else {
          if (DAT_0000_5405_bus_tx_step != -0xc) {
            if (((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] != DAT_0000_537a_bus_own_address) goto LAB_f000_a61e;
            if (DAT_0000_5401_bus_tx_read != DAT_0000_5404_bus_tx_write) {
              DAT_0000_537c_bus_state = -0xf;
              goto LAB_f000_a54f;
            }
            goto LAB_f000_a72d;
          }
          if (DAT_0000_52f3_bus_rx_bytes_left == '\0') {
            DAT_0000_52f5_bus_rx_length = 0xff;
            DAT_0000_5376_bus_rx_position = DAT_0000_537e_bus_rx_end;
            DAT_0000_5378_bus_rx_checksum = '\0';
            ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_537e_bus_rx_end] = 0;
            DAT_0000_5405_bus_tx_step = '\0';
          }
          DAT_0000_52f3_bus_rx_bytes_left = DAT_0000_52f3_bus_rx_bytes_left + -1;
        }
      }
      else if (DAT_0000_537c_bus_state == -2) {
        DAT_0000_537b_bus_state_ticks = '\0';
        DAT_0000_5400_bus_timer_on = '\0';
        DAT_0000_5379_bus_node_now = ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position];
        if (((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_5376_bus_rx_position] !=
            ((undefined1 *)&DAT_0000_5406_bus_nodes)[DAT_0000_5402_bus_node_index]) {
          DAT_0000_537c_bus_state = -6;
          DAT_0000_5379_bus_node_now = 0;
          DAT_0000_5403_bus_tx_next = '\0';
        }
      }
    }
  }
  if (DAT_0000_52f5_bus_rx_length < 0x41) {
    if (DAT_0000_52f3_bus_rx_bytes_left == '\0') {
      if (((DAT_0000_5378_bus_rx_checksum == '\0') && (3 < DAT_0000_52f2_bus_rx_room)) && (DAT_0000_52f4_bus_rx_full == '\0')) {
        DAT_0000_537e_bus_rx_end = DAT_0000_5376_bus_rx_position;
        DAT_0000_537c_bus_state = -0xe;
      }
      else {
        DAT_0000_537b_bus_state_ticks = '\0';
        DAT_0000_537c_bus_state = -7;
        DAT_0000_5400_bus_timer_on = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
        DAT_0000_52f4_bus_rx_full = '\0';
      }
      DAT_0000_52f5_bus_rx_length = 0xff;
      DAT_0000_5376_bus_rx_position = DAT_0000_537e_bus_rx_end;
      DAT_0000_5378_bus_rx_checksum = '\0';
      ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_537e_bus_rx_end] = 0;
    }
  }
  else {
    if (DAT_0000_52f5_bus_rx_length == 0xff) goto LAB_f000_a8f9;
    if (DAT_0000_52f3_bus_rx_bytes_left == '\0') {
      DAT_0000_52f5_bus_rx_length = 0xff;
      DAT_0000_5376_bus_rx_position = DAT_0000_537e_bus_rx_end;
      DAT_0000_5378_bus_rx_checksum = '\0';
      ((undefined1 *)&DAT_0000_52f6_bus_rx_ring)[DAT_0000_537e_bus_rx_end] = 0;
      DAT_0000_537c_bus_state = -0xe;
    }
  }
  DAT_0000_52f3_bus_rx_bytes_left = DAT_0000_52f3_bus_rx_bytes_left + -1;
LAB_f000_a8f9:
  if (DAT_0000_52f5_bus_rx_length < 0x41) {
    if (DAT_0000_5376_bus_rx_position < DAT_0000_537d_bus_rx_read) {
      cVar3 = -DAT_0000_5376_bus_rx_position;
    }
    else {
      cVar3 = -0x80 - DAT_0000_5376_bus_rx_position;
    }
    DAT_0000_52f2_bus_rx_room = DAT_0000_537d_bus_rx_read + cVar3;
    if (DAT_0000_52f2_bus_rx_room == 0) {
      DAT_0000_52f2_bus_rx_room = 0x7f;
    }
    if (DAT_0000_52f2_bus_rx_room < 3) {
      DAT_0000_52f4_bus_rx_full = '\x01';
    }
    else {
      DAT_0000_5376_bus_rx_position = DAT_0000_5376_bus_rx_position + 1;
      if (DAT_0000_5376_bus_rx_position == 0x80) {
        DAT_0000_5376_bus_rx_position = 0;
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
  if (DAT_0000_5400_bus_timer_on != '\0') {
    out(0x202,0);
    out(0xf812,0x35);
    DAT_0000_537b_bus_state_ticks = DAT_0000_537b_bus_state_ticks - 1;
    if (DAT_0000_537b_bus_state_ticks == 0) {
      DAT_0000_5400_bus_timer_on = '\0';
      if (DAT_0000_537c_bus_state == -0x10) {
        DAT_0000_5401_bus_tx_read = DAT_0000_5403_bus_tx_next;
LAB_f000_a9a1:
        DAT_0000_537c_bus_state = -4;
      }
      else if (DAT_0000_537c_bus_state == -2) {
        DAT_0000_537c_bus_state = -6;
      }
      else if (DAT_0000_537c_bus_state == -0xd) {
        DAT_0000_537f_bus_retry_count = DAT_0000_537f_bus_retry_count + 1;
        if (DAT_0000_537f_bus_retry_count < 0xb) goto LAB_f000_a9a1;
        DAT_0000_537c_bus_state = -6;
        DAT_0000_537f_bus_retry_count = 1;
      }
      else if (DAT_0000_537c_bus_state == -5) {
        if (DAT_0000_5379_bus_node_now < 0x60) {
          if (DAT_0000_5379_bus_node_now == 0) goto LAB_f000_a9ff;
        }
        else {
          DAT_0000_537c_bus_state = -2;
          DAT_0000_5379_bus_node_now = 0;
          DAT_0000_537f_bus_retry_count = 1;
          DAT_0000_5402_bus_node_index = 0;
        }
      }
      else {
LAB_f000_a9ff:
        DAT_0000_5377_bus_tx_last_node = 0xff;
        DAT_0000_537c_bus_state = -6;
        DAT_0000_5379_bus_node_now = 0;
        DAT_0000_5402_bus_node_index = 0;
        DAT_0000_5403_bus_tx_next = 0;
      }
      DAT_0000_52f5_bus_rx_length = 0xff;
      DAT_0000_5376_bus_rx_position = DAT_0000_537e_bus_rx_end;
      DAT_0000_5378_bus_rx_checksum = '\0';
    }
LAB_f000_aca3:
    out(0xf810,local_3);
    bVar1 = in(0xf816);
    bVar1 = bVar1 & 0xfd;
    uVar2 = 0xf816;
    goto LAB_f000_acb3;
  }
  if (DAT_0000_537b_bus_state_ticks == 0) {
    out(0xf812,0x31);
    DAT_0000_5405_bus_tx_step = '\0';
    goto LAB_f000_aa3e;
  }
  if ((1 < DAT_0000_537b_bus_state_ticks) && (DAT_0000_537b_bus_state_ticks < 3)) {
    out(0x202,1);
    if (DAT_0000_537c_bus_state == -2) {
      local_3 = ((undefined1 *)&DAT_0000_5406_bus_nodes)[DAT_0000_5402_bus_node_index];
      DAT_0000_5377_bus_tx_last_node = ((undefined1 *)&DAT_0000_5406_bus_nodes)[DAT_0000_5402_bus_node_index];
      if (((undefined1 *)&DAT_0000_5406_bus_nodes)[DAT_0000_5402_bus_node_index] != '\0') {
        if (DAT_0000_5405_bus_tx_step == '\0') {
          DAT_0000_537b_bus_state_ticks = DAT_0000_537b_bus_state_ticks - 1;
LAB_f000_aaae:
          DAT_0000_5402_bus_node_index = DAT_0000_5402_bus_node_index + 1;
        }
        goto LAB_f000_aab2;
      }
      local_3 = 0xfe;
      DAT_0000_537c_bus_state = -4;
      DAT_0000_537b_bus_state_ticks = 0;
      DAT_0000_537f_bus_retry_count = 1;
    }
    else if (DAT_0000_537c_bus_state == -5) {
      if (DAT_0000_5405_bus_tx_step == '\0') {
        DAT_0000_537b_bus_state_ticks = DAT_0000_537b_bus_state_ticks - 1;
        local_3 = 0xfb;
      }
      else {
        if (((undefined1 *)&DAT_0000_5406_bus_nodes)[DAT_0000_5402_bus_node_index] != '\0') {
          local_3 = ((undefined1 *)&DAT_0000_5406_bus_nodes)[DAT_0000_5402_bus_node_index];
          goto LAB_f000_aaae;
        }
        local_3 = DAT_0000_5379_bus_node_now + 0x21;
        DAT_0000_5379_bus_node_now = DAT_0000_5379_bus_node_now + 1;
        if (0x5f < DAT_0000_5379_bus_node_now) {
          local_3 = 0xfd;
        }
      }
LAB_f000_aab2:
      DAT_0000_5405_bus_tx_step = DAT_0000_5405_bus_tx_step + '\x01';
    }
    else if ((DAT_0000_537c_bus_state == -3) || (DAT_0000_537c_bus_state == -0xb)) {
      local_3 = DAT_0000_537a_bus_own_address;
    }
    else if (DAT_0000_537c_bus_state == -6) {
      local_3 = 0xfa;
    }
    else if (DAT_0000_537c_bus_state == -4) {
      local_3 = DAT_0000_5379_bus_node_now;
    }
    else if (DAT_0000_537c_bus_state == -0xf) {
      bVar1 = DAT_0000_537b_bus_state_ticks - 1;
      if (DAT_0000_5405_bus_tx_step == '\0') {
        local_3 = 0xf1;
        DAT_0000_5402_bus_node_index = *(char *)(DAT_0000_5401_bus_tx_read + 0x4f80) + 2;
        DAT_0000_5403_bus_tx_next = DAT_0000_5401_bus_tx_read;
        DAT_0000_5378_bus_rx_checksum = '\0';
        DAT_0000_537b_bus_state_ticks = bVar1;
      }
      else if (DAT_0000_5402_bus_node_index == 0) {
        local_3 = -DAT_0000_5378_bus_rx_checksum;
      }
      else {
        DAT_0000_5378_bus_rx_checksum = DAT_0000_5378_bus_rx_checksum + *(char *)(DAT_0000_5403_bus_tx_next + 0x4f80);
        local_3 = *(byte *)(DAT_0000_5403_bus_tx_next + 0x4f80);
        DAT_0000_5403_bus_tx_next = DAT_0000_5403_bus_tx_next + 1;
        DAT_0000_537b_bus_state_ticks = bVar1;
        if (0x7f < DAT_0000_5403_bus_tx_next) {
          DAT_0000_5403_bus_tx_next = 0;
        }
      }
      DAT_0000_5405_bus_tx_step = DAT_0000_5405_bus_tx_step + '\x01';
      DAT_0000_5402_bus_node_index = DAT_0000_5402_bus_node_index - 1;
    }
    else if (DAT_0000_537c_bus_state == -7) {
      local_3 = 0xf9;
    }
LAB_f000_aa3e:
    DAT_0000_537b_bus_state_ticks = DAT_0000_537b_bus_state_ticks + 1;
    goto LAB_f000_aca3;
  }
  DAT_0000_537b_bus_state_ticks = DAT_0000_537b_bus_state_ticks + 1;
  if (DAT_0000_537b_bus_state_ticks < 5) goto LAB_f000_aca3;
  out(0x202,0);
  if (DAT_0000_537c_bus_state == -6) {
    if (DAT_0000_537a_bus_own_address == 0x20) {
      DAT_0000_537b_bus_state_ticks = 0;
      DAT_0000_5400_bus_timer_on = '\0';
      if (DAT_0000_537f_bus_retry_count == 0) {
        DAT_0000_537c_bus_state = -5;
        DAT_0000_5402_bus_node_index = 1;
      }
      else {
        DAT_0000_537f_bus_retry_count = DAT_0000_537f_bus_retry_count + 1;
        if (DAT_0000_537f_bus_retry_count < 0xb) {
          DAT_0000_537c_bus_state = -2;
          DAT_0000_5402_bus_node_index = 0;
        }
        else {
          DAT_0000_537f_bus_retry_count = 0;
        }
      }
    }
    else {
      DAT_0000_5400_bus_timer_on = '\x01';
      DAT_0000_537b_bus_state_ticks = 0x65;
    }
    DAT_0000_5379_bus_node_now = 0;
LAB_f000_ac31:
    bVar1 = in(0xf816);
    bVar1 = bVar1 & 0xfd;
    uVar2 = 0xf816;
  }
  else {
    if (DAT_0000_537c_bus_state == -5) {
      DAT_0000_537b_bus_state_ticks = 0xb;
LAB_f000_ac48:
      DAT_0000_5400_bus_timer_on = '\x01';
      goto LAB_f000_ac31;
    }
    if (DAT_0000_537c_bus_state == -2) {
      DAT_0000_537b_bus_state_ticks = 0x33;
      goto LAB_f000_ac48;
    }
    if (DAT_0000_537c_bus_state == -4) {
      DAT_0000_537c_bus_state = -0xd;
      DAT_0000_5400_bus_timer_on = '\x01';
      DAT_0000_537b_bus_state_ticks = 0xb;
      goto LAB_f000_ac31;
    }
    if (DAT_0000_537c_bus_state == -0xf) {
      DAT_0000_537b_bus_state_ticks = 0xb;
      DAT_0000_537c_bus_state = -0x10;
      goto LAB_f000_ac48;
    }
    if (DAT_0000_537c_bus_state == -7) {
      DAT_0000_537c_bus_state = -0xd;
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
  if (DAT_0000_537d_bus_rx_read != DAT_0000_537e_bus_rx_end) {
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
  if (DAT_0000_537e_bus_rx_end < DAT_0000_537d_bus_rx_read) {
    cVar1 = -DAT_0000_537e_bus_rx_end;
  }
  else {
    cVar1 = -0x80 - DAT_0000_537e_bus_rx_end;
  }
  local_4 = DAT_0000_537d_bus_rx_read + cVar1;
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
      local_4 = DAT_0000_5404_bus_tx_write;
      *(byte *)(DAT_0000_5404_bus_tx_write + 0x4f80) = param_1;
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
      DAT_0000_5404_bus_tx_write = local_4;
    }
  }
  return CONCAT11(uVar3,local_3);
}


/* ==== F_FADF1_bus_queue_room fadf:0001 */

char __cdecl16far F_FADF1_bus_queue_room(void)

{
  char cVar1;
  byte local_3;
  
  if (DAT_0000_5404_bus_tx_write < DAT_0000_5401_bus_tx_read) {
    cVar1 = -DAT_0000_5404_bus_tx_write;
  }
  else {
    cVar1 = -0x80 - DAT_0000_5404_bus_tx_write;
  }
  local_3 = DAT_0000_5401_bus_tx_read + cVar1;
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
  
  DAT_0000_537a_bus_own_address = param_1;
  DAT_0000_5379_bus_node_now = 1;
  out(0xffe9,0x40);
  DAT_0000_5376_bus_rx_position = 0;
  DAT_0000_5403_bus_tx_next = 0;
  DAT_0000_537d_bus_rx_read = 0;
  DAT_0000_537e_bus_rx_end = 0;
  DAT_0000_5401_bus_tx_read = 0;
  DAT_0000_5404_bus_tx_write = 0;
  DAT_0000_52f5_bus_rx_length = 0xff;
  in(0xf810);
  DAT_0000_537c_bus_state = 0xfa;
  DAT_0000_5400_bus_timer_on = param_1 != ' ';
  if (DAT_0000_5400_bus_timer_on) {
    out(0x202,0);
  }
  else {
    out(0x202,1);
  }
  DAT_0000_537b_bus_state_ticks = DAT_0000_5400_bus_timer_on;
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


/* ==== F_FB01B_lmul_in_place faf7:00ab */

void __cdecl16far F_FB01B_lmul_in_place(void)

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
    uVar5 = F_FB23B_udiv32();
    uVar1 = (uint)uVar5;
  }
  if (uVar2 != 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}


/* ==== F_FB08B_lrem_unused faf7:011b */

void __stdcall16far F_FB08B_lrem_unused(void)

{
  int in_AX;
  int in_DX;
  
  if (in_DX < 0) {
    in_DX = -(uint)(in_AX != 0) - in_DX;
  }
  if (in_DX != 0) {
    F_FB23B_udiv32();
  }
  return;
}


/* ==== F_FB0D6_uldiv_unused faf7:0166 */

uint __stdcall16far F_FB0D6_uldiv_unused(uint param_1,int param_2)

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
    uVar2 = F_FB23B_udiv32();
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}


/* ==== F_FB0FC_ulrem_unused faf7:018c */

void __stdcall16far F_FB0FC_ulrem_unused(undefined2 param_1,int param_2)

{
  int in_DX;
  
  if ((in_DX != 0) || (param_2 == 0)) {
    F_FB23B_udiv32();
  }
  return;
}


/* ==== F_FB23B_udiv32 faf7:02cb */

ulong __cdecl16near F_FB23B_udiv32(void)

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


/* ==== F_FB284_strncmp faf7:0314 */

undefined2 __cdecl16far F_FB284_strncmp(char *param_1,char *param_2,int param_3)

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


/* ==== F_FB2D1_abort_message faf7:0361 */

void __cdecl16near F_FB2D1_abort_message(void)

{
  F_FB3E4_divide_error();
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
  DAT_0000_1a94_c_library_variables = 0;
  DAT_0000_1aa6 = (undefined1 *)0x5220;
  DAT_0000_1aa4 = 0x1000;
  puVar8 = (undefined2 *)0x6;
  for (iVar3 = 0x1b81; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar1 = puVar8;
    puVar8 = puVar8 + 1;
    *puVar1 = 0;
  }
  DAT_0000_661e = 0xb31f;
  F_FB3A5_set_c_vectors();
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
      F_FB574_exit();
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
             F_FC282_dos_exit((undefined1 *)*(undefined2 *)((int)puVar8 + -8),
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


/* ==== F_FB3A5_set_c_vectors faf7:0435 */

/* WARNING: Removing unreachable block (ram,0x000fb3af) */
/* WARNING: Removing unreachable block (ram,0x000fb3b5) */
/* WARNING: Removing unreachable block (ram,0x000fb3c4) */
/* WARNING: Removing unreachable block (ram,0x000fb3bb) */
/* WARNING: Removing unreachable block (ram,0x000fb3ce) */
/* WARNING: Removing unreachable block (ram,0x000fb3d0) */
/* WARNING: Removing unreachable block (ram,0x000fb3d2) */
/* WARNING: Removing unreachable block (ram,0x000fb3d7) */

void __cdecl16near F_FB3A5_set_c_vectors(void)

{
  return;
}


/* ==== F_FB3E4_divide_error faf7:0474 */

void __cdecl16far F_FB3E4_divide_error(void)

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
    F_FC282_dos_exit((char *)s_Warning__memory_at_addr_0_modifi_0000_1af4,0x40,0x43,0);
  }
  return;
}


/* ==== F_FB406_write_message faf7:0496 */

void __cdecl16far
F_FB406_write_message(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 *param_4,uint param_5)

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


/* ==== F_FB427_c_lib_ret_1 faf7:04b7 */

undefined2 __cdecl16far F_FB427_c_lib_ret_1(void)

{
  return 3;
}


/* ==== F_FB42F_c_lib_ret_2 faf7:04bf */

undefined2 __cdecl16far F_FB42F_c_lib_ret_2(void)

{
  return 0;
}


/* ==== F_FB43A_c_lib_unused_1 faf7:04ca */

void __cdecl16near F_FB43A_c_lib_unused_1(void)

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


/* ==== F_FB49B_c_lib_unused_2 faf7:052b */

void __cdecl16far F_FB49B_c_lib_unused_2(void)

{
  F_FC282_dos_exit((undefined1 *)0x8,0xfaf7,0x22,1);
  F_FB4DB_c_lib_unused_3();
  return;
}


/* ==== F_FB4DB_c_lib_unused_3 fb4b:002b */

void __cdecl16far F_FB4DB_c_lib_unused_3(void)

{
  F_FC282_dos_exit((undefined1 *)0x8,0xfb4b,0x22,1);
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
  F_FB574_exit();
  return;
}


/* ==== F_FB574_exit fb57:0004 */

void __cdecl16far F_FB574_exit(void)

{
  int iVar1;
  undefined2 *puVar2;
  
  F_FBCFB_run_atexit();
  iVar1 = 0;
  puVar2 = (undefined2 *)0x50ca;
  do {
    if ((*(byte *)(puVar2 + 5) & 3) != 0) {
      F_FB5AC_run_exit_list((undefined2 *)CONCAT22(0x40,puVar2));
    }
    puVar2 = puVar2 + 6;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x14);
  F_FB2D1_abort_message();
  return;
}


/* ==== F_FB5AC_run_exit_list fb5a:000c */

undefined2 __cdecl16far F_FB5AC_run_exit_list(undefined2 *param_1)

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
      uVar3 = F_FBC24_flush_all(param_1);
    }
    if ((*(byte *)(puVar2 + 5) & 8) != 0) {
      F_FB82D_free(puVar2[3],puVar2[4]);
      *(byte *)(puVar2 + 5) = *(byte *)(puVar2 + 5) & 0xf7;
    }
    iVar1 = F_FB646_c_lib_ret_3();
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


/* ==== F_FB646_c_lib_ret_3 fb64:0006 */

undefined2 __cdecl16far F_FB646_c_lib_ret_3(void)

{
  return 0;
}


/* ==== F_FB64A_heap_lock fb64:000a */

int __cdecl16far F_FB64A_heap_lock(uint param_1,uint param_2)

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


/* ==== F_FB66A_heap_unlock fb64:002a */

uint __cdecl16far F_FB66A_heap_unlock(uint param_1)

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


/* ==== F_FB694_malloc_unused fb64:0054 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __cdecl16far F_FB694_malloc_unused(uint param_1)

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
            uVar3 = F_FB64A_heap_lock((uint)puVar1,uVar8);
            uVar3 = F_FB66A_heap_unlock(uVar3);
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
          uVar3 = F_FB64A_heap_lock((uint)puVar1,uVar8);
          uVar3 = F_FB66A_heap_unlock(uVar3);
          return uVar3 + 6;
        }
        iVar5 = F_FB64A_heap_lock((uint)puVar1,uVar8);
        uVar7 = uVar8;
        iVar6 = F_FB64A_heap_lock((uint)DAT_0000_55f6,DAT_0000_55f8);
        if ((uVar7 == uVar8) && (iVar5 == iVar6)) {
          uVar8 = 0x80;
          if (0x7f < uVar4) {
            uVar8 = uVar4;
          }
          uVar9 = (uint)((ulong)uVar8 * 6 >> 0x10);
          uVar7 = F_FBBA4_sbrk_unused((uint)((ulong)uVar8 * 6));
          if ((uVar9 == 0xffff) && (uVar7 == 0xffff)) {
            return 0;
          }
          *(uint *)(uVar7 + 4) = uVar8;
          uVar8 = F_FB64A_heap_lock(uVar7,uVar9);
          uVar8 = F_FB66A_heap_unlock(uVar8);
          F_FB82D_free(uVar8 + 6,uVar9);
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


/* ==== F_FB82D_free fb64:01ed */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far F_FB82D_free(uint param_1,uint param_2)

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
  uVar1 = F_FB64A_heap_lock(param_1,param_2);
  uVar9 = in_DX - (uint)(uVar1 < 6);
  puVar2 = (uint *)F_FB66A_heap_unlock(uVar1 - 6);
  local_6 = (uint *)CONCAT22(uVar9,puVar2);
  local_a = _DAT_0000_55f6;
  uVar1 = uVar9;
  do {
    uVar3 = F_FB64A_heap_lock((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar4 = F_FB64A_heap_lock((uint)(uint *)local_a,local_a._2_2_);
    if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
      uVar3 = F_FB64A_heap_lock((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_FB64A_heap_lock(*local_a,((uint *)local_a)[1]);
      if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_b963;
    }
    uVar3 = F_FB64A_heap_lock((uint)(uint *)local_a,local_a._2_2_);
    uVar13 = uVar1;
    uVar4 = F_FB64A_heap_lock(*local_a,((uint *)local_a)[1]);
    if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
      uVar3 = F_FB64A_heap_lock((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_FB64A_heap_lock((uint)(uint *)local_a,local_a._2_2_);
      if ((uVar1 < uVar13) || ((uVar13 == uVar1 && (uVar4 <= uVar3)))) {
LAB_f000_b963:
        lVar14 = (ulong)puVar2[2] * 6;
        uVar1 = F_FB64A_heap_lock((uint)puVar2,uVar9);
        uVar3 = F_FB66A_heap_unlock(uVar1);
        uVar10 = (uint)((ulong)lVar14 >> 0x10);
        uVar3 = uVar3 + (int)lVar14;
        lVar14 = (ulong)((uint *)local_a)[2] * 6;
        uVar1 = F_FB64A_heap_lock((uint)(uint *)local_a,local_a._2_2_);
        uVar4 = F_FB66A_heap_unlock(uVar1);
        uVar11 = (uint)((ulong)lVar14 >> 0x10);
        uVar4 = uVar4 + (int)lVar14;
        uVar1 = uVar11;
        uVar5 = F_FB64A_heap_lock((uint)puVar2,uVar9);
        uVar13 = uVar1;
        uVar6 = F_FB64A_heap_lock(uVar4,uVar11);
        if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
          uVar5 = F_FB64A_heap_lock(uVar3,uVar10);
          uVar13 = uVar1;
          uVar6 = F_FB64A_heap_lock(uVar4,uVar11);
          if (uVar1 < uVar13) {
            DAT_0000_55fa = 1;
            return;
          }
          if ((uVar13 == uVar1) && (uVar6 < uVar5)) {
            DAT_0000_55fa = 1;
            return;
          }
        }
        uVar5 = F_FB64A_heap_lock((uint)puVar2,uVar9);
        uVar13 = uVar1;
        uVar6 = F_FB64A_heap_lock(*local_a,((uint *)local_a)[1]);
        if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
          uVar5 = F_FB64A_heap_lock(uVar3,uVar10);
          uVar13 = uVar1;
          uVar6 = F_FB64A_heap_lock(*local_a,((uint *)local_a)[1]);
          if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 < uVar5)))) {
            DAT_0000_55fa = 1;
            return;
          }
        }
        iVar7 = F_FB64A_heap_lock((uint)puVar2,uVar9);
        uVar13 = uVar1;
        iVar8 = F_FB64A_heap_lock(*local_a,((uint *)local_a)[1]);
        if ((uVar13 != uVar1) || (iVar7 != iVar8)) {
          uVar5 = F_FB64A_heap_lock((uint)puVar2,uVar9);
          uVar13 = uVar1;
          uVar6 = F_FB64A_heap_lock((uint)(uint *)local_a,local_a._2_2_);
          if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 <= uVar5)))) {
            uVar5 = F_FB64A_heap_lock(uVar3,uVar10);
            uVar13 = uVar1;
            uVar6 = F_FB64A_heap_lock(uVar4,uVar11);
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
          iVar7 = F_FB64A_heap_lock(uVar3,uVar10);
          uVar3 = uVar1;
          iVar8 = F_FB64A_heap_lock(*local_a,((uint *)local_a)[1]);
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
          iVar7 = F_FB64A_heap_lock(uVar4,uVar11);
          uVar13 = uVar1;
          iVar8 = F_FB64A_heap_lock((uint)puVar2,uVar9);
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
      uVar3 = F_FB64A_heap_lock((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_FB64A_heap_lock(*local_a,((uint *)local_a)[1]);
      if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_b963;
    }
    uVar1 = ((uint *)local_a)[1];
    local_a = (uint *)CONCAT22(uVar1,(uint *)*local_a);
  } while( true );
}


/* ==== F_FBBA4_sbrk_unused fbba:0004 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint __cdecl16far F_FBBA4_sbrk_unused(uint param_1)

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


/* ==== F_FBC24_flush_all fbc2:0004 */
/* BRANCH LOST at FBC2:007E (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000fbc9f) overlaps instruction at (ram,0x000fbc9e)
    */

undefined2 __cdecl16far F_FBC24_flush_all(int *param_1)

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
    F_FBCA4_restore_vectors((int)*(char *)((int)piVar4 + 0xb),
            (undefined1 *)CONCAT22(piVar4[4],(undefined1 *)piVar4[3]),iVar1 - iVar2);
  }
  *(byte *)(piVar4 + 5) = *(byte *)(piVar4 + 5) | 0x20;
  return 0xffff;
}


/* ==== F_FBCA4_restore_vectors fbca:0004 */

int __cdecl16far F_FBCA4_restore_vectors(undefined2 param_1,undefined1 *param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  
  for (iVar2 = param_3; puVar1 = param_2, iVar2 != 0; iVar2 = iVar2 + -1) {
    param_2 = (undefined1 *)CONCAT22(param_2._2_2_,(undefined1 *)param_2 + 1);
    DAT_0000_040a = *puVar1;
  }
  return param_3;
}


/* ==== F_FBCCE_atexit_unused fbca:002e */

undefined2 __cdecl16far F_FBCCE_atexit_unused(undefined2 param_1,undefined2 param_2)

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


/* ==== F_FBCFB_run_atexit fbcc:003b */

void __cdecl16far F_FBCFB_run_atexit(void)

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
  
  pcVar2 = (char *)F_FB42F_c_lib_ret_2();
  local_12 = (char *)CONCAT22(in_DX,pcVar2);
  if (*local_12 != -1) {
    bVar1 = true;
    while (bVar1) {
      local_8 = local_12;
      local_12 = F_FC0AE_stdio_init(local_12,(int *)CONCAT22(unaff_SS,&local_e),
                         (char *)CONCAT22(unaff_SS,&local_3),(int *)CONCAT22(unaff_SS,&local_a));
      local_8 = local_12;
      if (local_3 == -0x7c) {
        F_FBDC4_set_arguments((byte *)CONCAT22(local_c,local_e));
        local_12 = local_8;
      }
      else if (local_3 == -0x7a) {
        F_FBE11_set_environment((byte *)CONCAT22(local_c,local_e));
        local_12 = local_8;
      }
      else if (local_3 == -1) {
        bVar1 = false;
      }
      else {
        F_FB2D1_abort_message();
        local_12 = local_8;
      }
    }
  }
  return;
}


/* ==== F_FBDC4_set_arguments fbd1:00b4 */

void __cdecl16near F_FBDC4_set_arguments(byte *param_1)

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
  F_FC063_fatal_error(pbVar2 + 3,uVar3,CONCAT11(pbVar2[1],bVar1),(int *)CONCAT22(unaff_SS,&local_4),
          in_stack_00000006 - 3);
  return;
}


/* ==== F_FBE11_set_environment fbd1:0101 */

void __cdecl16near F_FBE11_set_environment(byte *param_1)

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
  F_FBF04_parse_environment((char *)CONCAT22(uVar3,pbVar2 + 3),CONCAT11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
          (char *)CONCAT22(in_stack_0000000a,in_stack_00000008));
  return;
}


/* ==== F_FBE64_null_check fbd1:0154 */

undefined1 * __cdecl16near F_FBE64_null_check(undefined1 *param_1)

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
  
  iVar2 = F_FB427_c_lib_ret_1();
  if (iVar2 != 3) {
    F_FB2D1_abort_message();
  }
  puVar1 = (undefined1 *)param_1;
  param_1 = (undefined1 *)CONCAT22(param_1._2_2_,(undefined1 *)param_1 + 1);
  uVar3 = CONCAT11(puVar1[2],*param_1);
  puVar1 = puVar1 + 3;
  param_1 = (undefined1 *)CONCAT22(param_1._2_2_,puVar1);
  F_FC1C7_find_message(puVar1,param_1._2_2_,(uint *)CONCAT22(unaff_SS,&local_4),
          (uint *)CONCAT22(unaff_SS,&local_6),1);
  F_FC1EB_c_lib_write(local_4,local_6,(int *)CONCAT22(unaff_SS,&local_a));
  bVar4 = CARRY2(local_a,uVar3);
  local_a = local_a + uVar3;
  local_8 = local_8 + bVar4;
  F_FC213_c_lib_putch(local_a,local_8,(uint *)CONCAT22(unaff_SS,&local_4),(uint *)CONCAT22(unaff_SS,&local_6),1)
  ;
  F_FC178_print_error(local_4,local_6,(uint *)CONCAT22(unaff_SS,&param_1),1);
  return param_1;
}


/* ==== F_FBF04_parse_environment fbd1:01f4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char * __cdecl16near
F_FBF04_parse_environment(char *param_1,undefined2 param_2,int *param_3,undefined2 param_4,char *param_5)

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
          F_FC063_fatal_error((undefined1 *)&DAT_0000_55fe,0x40,param_2,(int *)CONCAT22(param_4,param_3),0x14);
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
        param_1 = F_FBF04_parse_environment(param_1,param_2,param_3,param_4,param_5);
      }
    }
  }
  if (0 < (int)DAT_0000_55fc) {
    F_FC063_fatal_error((undefined1 *)&DAT_0000_55fe,0x40,param_2,(int *)CONCAT22(param_4,param_3),DAT_0000_55fc
           );
    DAT_0000_55fc = 0;
    _DAT_0000_5612 = &DAT_0000_55fe;
  }
  return param_1;
}


/* ==== F_FC063_fatal_error fbd1:0353 */

void __cdecl16near
F_FC063_fatal_error(undefined2 param_1,undefined2 param_2,undefined2 param_3,int *param_4,uint param_5)

{
  undefined2 *puVar1;
  undefined2 unaff_SS;
  undefined2 *local_6;
  undefined2 local_4;
  
  puVar1 = (undefined2 *)*param_4;
  F_FC1C7_find_message(param_1,param_2,(undefined2 *)CONCAT22(unaff_SS,&local_4),
          (undefined2 **)CONCAT22(unaff_SS,&local_6),1);
  F_FB406_write_message(local_4,local_6,param_3,puVar1,param_5);
  *param_4 = (int)puVar1 + param_5;
  return;
}


/* ==== F_FC0AE_stdio_init fbd1:039e */

char * __cdecl16near F_FC0AE_stdio_init(char *param_1,int *param_2,char *param_3,int *param_4)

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
        param_1 = F_FBE64_null_check(param_1);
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


/* ==== F_FC178_print_error fbd1:0468 */

void __cdecl16near F_FC178_print_error(uint param_1,uint param_2,uint *param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  
  if (param_4 == 0) {
    if (param_1 != 0x40) {
      F_FB2D1_abort_message();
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


/* ==== F_FC1C7_find_message fbd1:04b7 */

void __cdecl16near
F_FC1C7_find_message(undefined2 param_1,undefined2 param_2,undefined2 *param_3,undefined2 *param_4,int param_5)

{
  if (param_5 == 0) {
    param_2 = 0x40;
  }
  *param_3 = param_2;
  *param_4 = param_1;
  return;
}


/* ==== F_FC1EB_c_lib_write fbd1:04db */

void __cdecl16near F_FC1EB_c_lib_write(uint param_1,uint param_2,int *param_3)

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


/* ==== F_FC213_c_lib_putch fbd1:0503 */

void __cdecl16near F_FC213_c_lib_putch(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)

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


/* ==== F_FC25E_c_lib_unused_4 fbd1:054e */
/* BRANCH LOST at FBD1:056B (other way: sub ax, ax) */

/* WARNING: Instruction at (ram,0x000fc27c) overlaps instruction at (ram,0x000fc27b)
    */

undefined2 __cdecl16near F_FC25E_c_lib_unused_4(void)

{
  F_FB427_c_lib_ret_1();
  return 1;
}


/* ==== F_FC282_dos_exit fc28:0002 */

void __cdecl16far F_FC282_dos_exit(undefined1 *param_1,undefined2 param_2,int param_3,int param_4)

{
  F_FBCA4_restore_vectors(2,(undefined1 *)CONCAT22(param_2,param_1),param_3);
  if (param_4 != 0) {
    F_FB2D1_abort_message();
  }
  return;
}


