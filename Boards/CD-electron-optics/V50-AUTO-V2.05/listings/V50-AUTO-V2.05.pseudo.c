/* V50-AUTO V2.05, CD board U22 and U23 (FFY00). Pseudo-C from Ghidra, shortened. Header: address in memory, segment:offset, name.
   Variables are in segment 0040, see variables.tsv. name_p2 = 2 bytes (hex) after the start of that variable. COPYWORDS is a block copy. Where it differs from the .asm listing, the .asm is right. */
/* ==== E0078 E007:0008 empty_E0078 (no caller found) */
undefined2 empty_E0078(void)
 return 0x40;
/* ==== E0084 E008:0004 get_first_afd_done */
undefined1 get_first_afd_done(void)
 return first_afd_done;
/* ==== E0094 E008:0014 set_first_afd_done */
void set_first_afd_done(undefined1 param_1)
 first_afd_done = param_1;
 return;
/* ==== E00A6 E008:0026 main */
void main(void)
 
 init_sampling();
 init_rs485('!');
 set_first_afd_done(0);
 do {
  while( true ) {
   uVar3 = get_line_scan_state();
   if (uVar3 != 4) break;
   line_scan_block();
   get_message(local_52,0x40);
   puVar5 = local_52;
   puVar6 = auStackY_182 + 0x81;
   COPYWORDS(0x14);
   dispatch_message(in_stack_0000ff80,in_stack_0000ff82); }
  get_message(local_2a,0x40);
  puVar5 = local_2a;
  puVar6 = auStackY_182 + 0x81;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ff80,in_stack_0000ff82);
  uVar3 = get_line_scan_state();
  if (uVar3 != 4) {
   sample_zsensor(&zsensor_now); }
  get_message(local_2a,0x40);
  puVar5 = local_2a;
  puVar6 = auStackY_182 + 0x81;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ff80,in_stack_0000ff82);
  uVar3 = get_line_scan_state();
  if (uVar3 != 4) {
   idle_contrast(); }
  get_message(local_2a,0x40);
  puVar5 = local_2a;
  puVar6 = auStackY_182 + 0x81;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ff80,in_stack_0000ff82);
  uVar3 = get_line_scan_state();
  if (uVar3 != 4) {
   idle_brightness(); }
  report_working_distance(); } while( true );
/* ==== E01BE E008:013E init_v50_other (no caller found) */
undefined2 init_v50_other(void)
 out(0xfffe,0xf);
 out(0xfffd,0xf);
 out(0xfff7,0x10);
 out(0xfffc,0xf8);
 out(0xfffb,0x20);
 out(0xfffa,0);
 out(0xfff8,0x10);
 out(0xfff9,8);
 out(0xfff2,0x92);
 out(0xfff4,0x73);
 out(0xfff5,4);
 out(0xf800,0x13);
 out(0xf802,0xf8);
 out(0xf802,1);
 out(0xf802,0xff);
 out(0xfff0,0);
 out(0xf80e,0x36);
 out(0xf80e,0x76);
 out(0xf80e,0xb6);
 out(0xf808,0xff);
 out(0xf808,1);
 out(0xf80a,0xff);
 out(0xf80a,1);
 out(0xf80c,0x20);
 out(0xf80c,0);
 return 0;
/* ==== E0276 E01B:00C6 init_serial_unit */
undefined4 near init_serial_unit(void)
 out(0xffe9,0x40);
 out(0xf816,3);
 out(0xf814,0x4e);
 out(0xf812,0x10);
 return 0xf8120010;
/* ==== E029E E01B:00EE init_interrupt_unit */
undefined4 near init_interrupt_unit(void)
 out(0xf800,0x13);
 out(0xf802,0xf8);
 out(0xf802,1);
 out(0xf802,0xff);
 return 0xf80200ff;
/* ==== E02C6 E01B:0116 set_timer0 */
undefined4 near set_timer0(byte param_1,undefined1 param_2)
 out(0xf80e,0x36);
 out(0xf808,param_2);
 out(0xf808,param_1);
 return C22(0xf808,(uint)param_1);
/* ==== E02E8 E01B:0138 set_timer1 */
undefined4 near set_timer1(byte param_1,undefined1 param_2)
 out(0xf80e,0x76);
 out(0xf80a,param_2);
 out(0xf80a,param_1);
 return C22(0xf80a,(uint)param_1);
/* ==== E030A E01B:015A set_timer2 */
undefined4 near set_timer2(byte param_1,undefined1 param_2)
 out(0xf80e,0xb6);
 out(0xf80c,param_2);
 out(0xf80c,param_1);
 return C22(0xf80c,(uint)param_1);
/* ==== E032C E01B:017C init_timers */
undefined4 near init_timers(void)
 
 set_timer0(0xc3,0x50);
 set_timer1(1,0x50);
 uVar1 = set_timer2(0,0x1e);
 return uVar1;
/* ==== E035A E01B:01AA init_v50 */
undefined2 init_v50(void)
 
 out(0xfff2,0x92);
 out(0xfff4,0x73);
 out(0xffed,0);
 out(0xfff5,0);
 out(0xfff6,4);
 out(0xfffe,0xf);
 out(0xfff7,0x10);
 out(0xfffc,0xf8);
 out(0xfffb,0x20);
 out(0xfffa,0);
 out(0xfff8,0x10);
 out(0xfff9,8);
 out(0xfffd,0xe);
 out(0xfff0,0);
 init_serial_unit();
 init_interrupt_unit();
 uVar1 = init_timers();
 return (int)uVar1;
/* ==== E03CE E01B:021E load_timer0 */
undefined1 load_timer0(undefined1 param_1,undefined1 param_2)
 out(0xf80e,0x36);
 out(0xf808,param_2);
 out(0xf808,param_1);
 return param_1;
/* ==== E03F0 E01B:0240 load_timer1 */
undefined1 load_timer1(undefined1 param_1,undefined1 param_2)
 out(0xf80e,0x76);
 out(0xf80a,param_2);
 out(0xf80a,param_1);
 return param_1;
/* ==== E0412 E01B:0262 set_sample_clock */
undefined1 set_sample_clock(undefined1 param_1,undefined1 param_2)
 
 if ((sample_clock_from_scan != '\0') && (sample_clock_from_scan == '\x01')) {
  local_4 = (u8)(clock_factor * 0x19);
  param_2 = local_4;
  uStack_3 = (u8)((uint)(clock_factor * 0x19) >> 8);
  param_1 = uStack_3; }
 out(0xf80e,0xb6);
 out(0xf80c,param_2);
 out(0xf80c,param_1);
 return param_1;
/* ==== E0462 E046:0002 delay_100us_units */
void delay_100us_units(int param_1)
 do {
  empty_E0484();
  param_1 = param_1 + -1; } while (param_1 != 0);
 return;
/* ==== E0471 E046:0011 delay_loop_empty (no caller found) */
void delay_loop_empty(int param_1)
 do {
  empty_E05F4();
  param_1 = param_1 + -1; } while (param_1 != 0);
 return;
/* ==== E0484 E046:0024 empty_E0484 */
void near empty_E0484(void)
 return;
/* ==== E05F4 E046:0194 empty_E05F4 */
void near empty_E05F4(void)
 return;
/* ==== E0604 E046:01A4 isr_timer0_report (no caller found) */
undefined4 isr_timer0_report(void)
 
 report_calibration();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0628 E046:01C8 isr_unused_1 (no caller found) */
undefined4 isr_unused_1(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0640 E046:01E0 isr_timer1_report (no caller found) */
undefined4 isr_timer1_report(void)
 
 report_contrast_brightness();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0664 E046:0204 empty_E0664 (no caller found) */
undefined2 empty_E0664(void)
 
 return in_AX;
/* ==== E0672 E046:0212 empty_E0672 (no caller found) */
undefined2 empty_E0672(void)
 
 return in_AX;
/* ==== E0680 E046:0220 isr_sampling_done (no caller found) */
undefined4 isr_sampling_done(void)
 
 set_sampling_done();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06A4 E046:0244 isr_unused_2 (no caller found) */
undefined4 isr_unused_2(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06BC E046:025C isr_unused_3 (no caller found) */
undefined4 isr_unused_3(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06D4 E046:0274 isr_unused_4 (no caller found) */
undefined4 isr_unused_4(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06EC E046:028C empty_E06EC (no caller found) */
undefined2 empty_E06EC(void)
 
 return in_AX;
/* ==== E06FA E046:029A isr_timer0_countdown (no caller found) */
undefined4 isr_timer0_countdown(void)
 
 iVar1 = timeout_running();
 if (iVar1 == 0) {
  stop_timeout(); }
 else {
  iVar1 = timeout_running();
  set_timeout_left(iVar1 + -1); }
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E073E E073:000E set_sampling_done */
void set_sampling_done(void)
 sampling_done_flag = 1;
 return;
/* ==== E0750 E073:0020 clear_sampling_done */
void clear_sampling_done(void)
 sampling_done_flag = 0;
 return;
/* ==== E0762 E073:0032 sampling_done */
undefined2 sampling_done(void)
 return sampling_done_flag;
/* ==== E0772 E073:0042 set_flag_unused_a (no caller found) */
void set_flag_unused_a(void)
 flag_unused_a = 1;
 return;
/* ==== E0784 E073:0054 get_flag_unused_a (no caller found) */
undefined2 get_flag_unused_a(void)
 return flag_unused_a;
/* ==== E0794 E073:0064 clear_flag_unused_a (no caller found) */
void clear_flag_unused_a(void)
 flag_unused_a = 0;
 return;
/* ==== E07A6 E073:0076 init_sampling */
byte init_sampling(void)
 
 out(0x10,0x68);
 out(0x12,0x34);
 vec_FD_off = 0x80;
 vec_FD_seg = 0xe060;
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xdf);
 return bVar1 & 0xdf;
/* ==== E07DC E07D:000C auto_nothing */
undefined2 auto_nothing(void)
 return 0x40;
/* ==== E07E8 E07D:0018 restore_dynamic_focus */
void restore_dynamic_focus(void)
 
 uVar1 = get_dynamic_focus_state();
 if ((uVar1 == 1) || (uVar1 = get_dynamic_focus_state(), uVar1 == 4)) {
  eos_dynamic_focus_onoff_hw('\x01');
  return; }
 return;
/* ==== E0814 E07D:0044 run_auto_function */
void run_auto_function(uint param_1)
 
 puVar1 = (u16 *)((param_1 >> 8 & 0xf) * 4 + 0x14);
 (*(code *)*puVar1)(0xe07d,0x40);
 bus_end_of_block();
 return;
/* ==== E0846 E07D:0076 send_started */
undefined2 send_started(undefined2 param_1)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_1_word((u8)param_1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E0874 E07D:00A4 send_finished */
undefined2 send_finished(undefined2 param_1)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_1_word((u8)param_1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E08A2 E07D:00D2 send_scan_speed */
undefined2 send_scan_speed(void)
 
 uVar2 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  bVar1 = get_scan_mode_number();
  uVar2 = send_1_word(bVar1 & 0xf);
  local_3 = (char)uVar2; }
 return uVar2;
/* ==== E08D8 E07D:0108 request_io_bus */
undefined2 request_io_bus(void)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(1); }
 for (local_6 = 0x1000; (bus_reply != 0x5d04 && (local_6 != 0)); local_6 = local_6 + -1) {
  receive_message(0x400a4a); }
 if (local_6 == 0) {
  return 0; }
 return 1;
/* ==== E0942 E07D:0172 release_io_bus */
undefined2 release_io_bus(void)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(0); }
 for (local_6 = 0x1000; (bus_reply != 0x5d02 && (local_6 != 0)); local_6 = local_6 + -1) {
  receive_message(0x400a4a); }
 if (local_6 == 0) {
  return 0; }
 return 1;
/* ==== E09AC E07D:01DC auto_allowed */
undefined2 auto_allowed(void)
 
 uVar1 = get_HT_state();
 if (uVar1 != 0) {
  uVar1 = get_HT_state();
  if (uVar1 != 2) {
   uVar1 = get_kV_change_state();
   if (uVar1 != 1) {
    uVar1 = get_kV_change_state();
    if (uVar1 != 4) {
     uVar1 = get_line_scan_state();
     if (uVar1 != 1) {
      uVar1 = get_line_scan_state();
      if (uVar1 != 4) {
       return 1; } } } } } }
 return 0;
/* ==== E09FC E07D:022C cmd_4101_auto_gun */
void cmd_4101_auto_gun(void)
 
 uVar1 = get_41();
 uVar2 = get_41();
 uVar3 = request_io_bus();
 if ((char)uVar3 == '\x01') {
  uVar3 = auto_allowed();
  if ((char)uVar3 == '\x01') {
   send_started(uVar1 + 0x4103);
   run_auto_function(0x4101);
   restore_dynamic_focus(); } }
 release_io_bus();
 send_scan_speed();
 send_finished(uVar2 + 0x4101);
 return;
/* ==== E0A6E E07D:029E cmd_5201_acb */
void cmd_5201_acb(void)
 
 get_rx_55_chain_options();
 uVar2 = request_io_bus();
 if ((char)uVar2 == '\x01') {
  uVar2 = auto_allowed();
  if ((char)uVar2 == '\x01') {
   send_started((u16 *)&dump_contrast_p8);
   run_auto_function(0x5201);
   restore_dynamic_focus(); } }
 release_io_bus();
 uVar1 = get_kV_run_pending();
 if (C11(xo_AH,uVar1) == 1) {
  send_OL();
  clear_kV_run_pending(); }
 send_scan_speed();
 send_finished((u16 *)&dump_contrast_p6);
 return;
/* ==== E0AE6 E07D:0316 cmd_5301_afd */
void cmd_5301_afd(void)
 
 local_6 = 0x5301;
 uVar1 = get_rx_55_chain_options();
 if ((uVar1 & 0x80) == 0x80) {
  local_6 = 0x5501; }
 uVar2 = request_io_bus();
 if ((char)uVar2 == '\x01') {
  uVar2 = auto_allowed();
  if ((char)uVar2 == '\x01') {
   send_started(0x5304);
   run_auto_function(local_6);
   restore_dynamic_focus(); } }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== E0B60 E07D:0390 cmd_5401_asd */
void cmd_5401_asd(void)
 
 local_6 = 0x5401;
 uVar2 = get_rx_55_chain_options();
 uVar2 = uVar2 & 0x30;
 if (uVar2 == 0x20) {
  local_6 = 0x5601; }
 else if (uVar2 == 0x10) {
  local_6 = 0x5701; }
 else if (uVar2 == 0x30) {
  local_6 = 0x5801; }
 uVar3 = request_io_bus();
 if (((char)uVar3 == '\x01') && (uVar3 = auto_allowed(), (char)uVar3 == '\x01')) {
  send_started((u16 *)&stig_table_pD8);
  run_auto_function(local_6);
  restore_dynamic_focus(); }
 release_io_bus();
 if ((uVar2 == 0x10) || (uVar2 == 0x30)) {
  send_OL();
  local_7 = -1;
  while (local_7 != '\0') {
   uVar3 = get_stig_X();
   local_7 = send_2_words(0,(char)uVar3); }
  local_7 = -1;
  while (local_7 != '\0') {
   uVar3 = get_stig_Y();
   local_7 = send_2_words(0,(char)uVar3); } }
 uVar1 = get_kV_run_pending();
 if (C11(xo_AH,uVar1) == 1) {
  send_OL();
  clear_kV_run_pending(); }
 send_scan_speed();
 send_finished(0x5402);
 return;
/* ==== E1854 E07D:1084 WD_to_raw_unused (no caller found) */
void WD_to_raw_unused(void)
 
 iVar1 = OL_from_working_distance();
 long_multiply(iVar1 - WD_zero_offset,0);
 long_multiply(100,0);
 fp_ulong_to_float();
 fp_mul_mem_f();
 return;
/* ==== E19B0 E07D:11E0 set_scan_width_EOS_copy (no caller found) */
/* WARNING: Removing unreachable block (ram,0x000e1b64) */
void near set_scan_width_EOS_copy(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x1a)),
     in_stack_0000ffe6);
 fp_store_f_local(in_stack_0000ffe6,in_stack_0000ffe8);
 uVar4 = fp_to_int();
 uVar3 = (uint)((uVar4 & 0xffff) * 10);
 local_5 = 0;
 if (uVar3 < 0x1c2) {
  local_5 = 5; }
 if (uVar3 < 300) {
  local_5 = 9; }
 if (uVar3 < 0xb4) {
  local_5 = 0xe; }
 if (uVar3 < 0x6e) {
  local_5 = 0x12; }
 if (magnification < local_5) {
  magnification = local_5; }
 bVar1 = magnification >> 5;
 bVar2 = false;
 local_4 = bVar1;
LAB_e000_1ac6:
 while( true ) {
  if (bVar2) {
   iVar5 = 0;
   uVar3 = 1000;
   long_multiply(0x79e,0);
   long_divide_unsigned(uVar3,iVar5);
   fp_long_to_float();
   fp_mul_mem_f();
   uVar4 = fp_to_int();
   local_a = (uint)uVar4;
   if (0xfff < local_a) {
    local_4 = local_4 - 1;
    local_a = local_a / 10; }
   if ((local_a < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1;
    local_a = local_a * 10; }
   uVar4 = long_multiply(local_8,0);
   if (0x8d06db < uVar4) {
    local_4 = local_4 - 1;
    local_8 = local_8 / 10; }
   scan_range = (byte)(local_4 + 1) & 3;
   io_board_write(0xf1,0x50,'\0',local_4 + 1 & 3);
   io_board_write(0xf1,0x40,'`',local_8);
   io_board_write(0xf1,0x41,'`',local_8);
   io_board_write(0xf3,0x94,-0x60,local_a);
   io_board_write(0xf3,0x95,-0x60,local_a);
   return; }
  local_8 = (uint)(0xd800 / (ulong)*(byte *)((magnification & 0x1f) + 0xe));
  if (local_4 < bVar1) {
   local_8 = local_8 / 10; }
  if (bVar1 < local_4) {
   local_8 = local_8 * 10; }
  if (bVar1 == 4) {
   local_8 = local_8 / 10; }
  if (0x198 < local_8) goto LAB_e000_1abb;
  if (2 < local_4) break;
  local_4 = local_4 + 1; }
 local_4 = 3;
 goto LAB_e000_1ac2;
LAB_e000_1abb:
 if (local_8 < 0xfff) {
LAB_e000_1ac2:
  bVar2 = true; }
 goto LAB_e000_1ac6;
/* ==== E1BF0 E0C5:0FA0 update_focus_distance */
void near update_focus_distance(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 eos_magnification_limits_hw();
 write_scan_offsets_hw();
 write_scan_fine_tables_hw();
 eos_AFC_alignment_hw();
 eos_stig_rotation_hw();
 return;
/* ==== E1C7E E0C5:102E set_OL */
void set_OL(uint param_1)
 OL = param_1;
 eos_lens_currents_hw();
 update_focus_distance();
 write_scan_offsets_hw();
 write_scan_fine_tables_hw();
 eos_stig_rotation_hw();
 eos_AFC_alignment_hw();
 io_board_write(0xf0,4,'$',OL);
 update_focus_distance();
 return;
/* ==== E1CD2 E0C5:1082 set_OL_fine */
void set_OL_fine(uint param_1)
 OL_fine = param_1;
 io_board_write(0xf0,0,' ',param_1);
 return;
/* ==== E1CFE E0C5:10AE delay_300_units (no caller found) */
void delay_300_units(void)
 delay_100us_units(100);
 delay_100us_units(100);
 delay_100us_units(100);
 return;
/* ==== E1D28 E0C5:10D8 kV_row_and_WD */
undefined4 near kV_row_and_WD(void)
 
 uVar4 = 0xe0c5;
 puVar3 = (u16 *)0x1d39;
 bVar1 = get_kV_code();
 local_6 = (uint)bVar1;
 working_distance_mm((u16 *)C22(unaff_SS,local_a + -3),puVar3);
 fp_store_f_local(puVar3,uVar4);
 uVar2 = fp_to_int();
 if (0x1a < local_6) {
  if ((local_6 < 0x1b) || (0x24 < local_6)) {
   if ((local_6 < 0x25) || (0x2e < local_6)) {
    if ((local_6 < 0x2f) || (0x34 < local_6)) {
     local_6 = 0; }
    else {
     local_6 = 0x1d; } }
   else {
    local_6 = 0x1c; } }
  else {
   local_6 = 0x1b; } }
 return C22((int)uVar2,local_6);
/* ==== E1DAC E0C5:115C OL_from_working_distance */
void OL_from_working_distance(void)
 kV_row_and_WD();
 return;
/* ==== E1DE2 E0C5:1192 set_OL_from_WD (no caller found) */
uint set_OL_from_WD(void)
 
 uVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(3);
 delay_100(5);
 return uVar1;
/* ==== E1E1E E0C5:11CE ramp_OL_to_WD (no caller found) */
uint ramp_OL_to_WD(void)
 
 local_8 = get_OL();
 uVar1 = OL_from_working_distance();
 if (uVar1 < local_8) {
  for (; uVar1 <= local_8; local_8 = local_8 - 8) {
   delay_10(1);
   uVar2 = clamp_OL_666_FFF(local_8);
   set_OL(uVar2); } }
 else {
  for (; local_8 <= uVar1; local_8 = local_8 + 8) {
   delay_10(1);
   uVar2 = clamp_OL_666_FFF(local_8);
   set_OL(uVar2); } }
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(1);
 return uVar1;
/* ==== E1EB6 E0C5:1266 ramp_OL_up_to_WD (no caller found) */
int ramp_OL_up_to_WD(void)
 
 set_OL(0x666);
 delay_1000(3);
 local_8 = get_OL();
 iVar1 = OL_from_working_distance();
 for (; local_8 <= iVar1 - 8U; local_8 = local_8 + 4) {
  delay_10(1);
  uVar2 = clamp_OL_666_FFF(local_8);
  set_OL(uVar2); }
 uVar2 = clamp_OL_666_FFF(iVar1 - 8);
 set_OL(uVar2);
 delay_100(5);
 return iVar1;
/* ==== E1F3C E0C5:12EC focus_from_WD */
uint focus_from_WD(void)
 
 set_OL(0x666);
 delay_1000(2);
 uVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(2);
 return uVar1;
/* ==== E1F80 E0C5:1330 send_table_value (no caller found) */
void send_table_value(uint param_1)
 
 bVar1 = get_kV_code();
 local_4 = (uint)bVar1;
 if (0x2f < local_4) {
  local_4 = 0x2f; }
 local_6 = (char)*(u16 *)(local_4 * 0x66 + (param_1 & 0xff) * 2 + 0xc);
 if (param_1 < 0x28) {
  local_6 = local_6 + ' '; }
 else {
  local_6 = local_6 + '\b'; }
 local_7 = -1;
 while (local_7 != '\0') {
  local_7 = send_2_words(0,local_6); }
 return;
/* ==== E1FFA E0C5:13AA clamp_OL_666_FFF */
uint clamp_OL_666_FFF(uint param_1)
 if (param_1 < 0x666) {
  param_1 = 0x666; }
 else if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E2024 E0C5:13D4 clamp_FFF (no caller found) */
uint clamp_FFF(uint param_1)
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E2040 E0C5:13F0 move_AFC_offset_into_OL */
void move_AFC_offset_into_OL(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_10 + -3),in_stack_0000ffea);
 fp_store_f_local(in_stack_0000ffea,in_stack_0000ffec);
 uVar4 = fp_to_int();
 uVar3 = (uint)uVar4;
 uVar1 = get_AFC();
 iVar2 = get_OL();
 if (uVar3 < 0x15) {
  if (10 < uVar3) {
   if (0x7ff < uVar1) {
    if (uVar1 < 0x801) goto LAB_e000_2173;
    uVar3 = 0x18;
    goto LAB_e000_2157; }
   uVar1 = 0x800 - uVar1;
   uVar3 = 0x19;
   goto LAB_e000_2096; }
  if (uVar3 < 9) {
   if (0x7ff < uVar1) {
    if (uVar1 < 0x801) goto LAB_e000_2173;
    uVar3 = 0x13;
    goto LAB_e000_2157; }
   uVar1 = 0x800 - uVar1;
   uVar3 = 0x13;
   goto LAB_e000_2096; }
  if (uVar1 < 0x800) {
   uVar1 = 0x800 - uVar1;
   uVar3 = 0x17;
   goto LAB_e000_2096; }
  if (uVar1 < 0x801) goto LAB_e000_2173;
  uVar3 = 0x15;
LAB_e000_2157:
  uVar3 = (uVar1 - 0x800) / uVar3; }
 else {
  if (0x7ff < uVar1) {
   if (uVar1 < 0x801) goto LAB_e000_2173;
   uVar3 = 0x19;
   goto LAB_e000_2157; }
  uVar1 = 0x800 - uVar1;
  uVar3 = 0x1c;
LAB_e000_2096:
  uVar3 = -(uVar1 / uVar3); }
 uVar3 = clamp_OL_666_FFF(iVar2 + uVar3);
 set_OL(uVar3);
LAB_e000_2173:
 set_AFC(0x800);
 delay_1000(2);
 return;
/* ==== E218C E0C5:153C set_AFC */
void set_AFC(uint param_1)
 AFC = param_1;
 io_board_write(0xf0,8,'(',param_1);
 return;
/* ==== E21B8 E0C5:1568 scan_auto_AC */
void scan_auto_AC(void)
 select_video_input();
 set_video_adc_dacs();
 set_scan_mode_hw(0);
 io_board_write(0xf3,0x88,'\0',0);
 io_board_write(0xf3,0x84,'\0',0x20);
 delay_100(1);
 return;
/* ==== E2202 E0C5:15B2 scan_auto_off */
void scan_auto_off(void)
 
 io_board_write(0xf3,0x84,'\0',0);
 bVar1 = get_scan_mode_number();
 set_scan_mode_hw(bVar1);
 return;
/* ==== E2238 E0C5:15E8 set_scan_pattern */
undefined1 set_scan_pattern(undefined1 param_1)
 out(0,param_1);
 return param_1;
/* ==== E224A E0C5:15FA start_sampling */
undefined2 start_sampling(void)
 out(0xc,6);
 return 6;
/* ==== E225C E0C5:160C select_video_input */
undefined2 select_video_input(void)
 out(4,0);
 return 0;
/* ==== E226C E0C5:161C set_video_adc_dacs */
void set_video_adc_dacs(void)
 
 uVar1 = get_video_gain();
 out(0x10,uVar1);
 uVar1 = get_video_offset();
 out(0x12,uVar1);
 return;
/* ==== E2286 E0C5:1636 sharpness */
int sharpness(int param_1)
 
 local_6 = 0;
 uVar2 = get_video_zero();
 bVar1 = (byte)uVar2;
 for (local_8 = 2; local_8 < param_1 + -2; local_8 = local_8 + 1) {
  local_9 = *(byte *)(local_8 + -0x8000);
  if (local_9 < bVar1) {
   local_9 = bVar1 - local_9; }
  else {
   local_9 = local_9 - bVar1; }
  local_6 = local_6 + (uint)local_9; }
 return local_6;
/* ==== E2302 E0C5:16B2 sharpness_while_sampling */
int sharpness_while_sampling(int param_1)
 
 local_6 = 0;
 uVar2 = get_video_zero();
 bVar1 = (byte)uVar2;
 local_8 = 2;
LAB_e000_2381:
 if (param_1 + -2 <= local_8) {
  return local_6; }
 uVar3 = in(2);
 if ((int)((uVar3 & 0xfff) * 2) <= local_8) goto code_r0x000e2343;
 goto LAB_e000_234c;
code_r0x000e2343:
 iVar4 = sampling_done();
 if (iVar4 != 0) {
LAB_e000_234c:
  local_b = *(byte *)(local_8 + -0x8000);
  if (local_b < bVar1) {
   local_b = bVar1 - local_b; }
  else {
   local_b = local_b - bVar1; }
  local_6 = local_6 + (uint)local_b;
  local_8 = local_8 + 1; }
 goto LAB_e000_2381;
/* ==== E2396 E0C5:1746 sum_of_block_swings */
int sum_of_block_swings(int param_1)
 
 local_6 = 0;
 if (param_1 != 0x100) {
  if (param_1 == 0x200) {
   local_10 = 0x80;
   goto LAB_e000_23f8; }
  if (param_1 == 0x400) {
   local_10 = 0x100;
   goto LAB_e000_23f8; } }
 local_10 = 0x40;
LAB_e000_23f8:
 local_8 = 0;
 local_a = 0;
 while (local_11 = 0, local_12 = 0xff, local_8 < param_1) {
  for (local_c = 0; local_c < local_10; local_c = local_c + 1) {
   bVar1 = *(byte *)(local_8 + -0x8000);
   if (local_11 <= bVar1) {
    local_11 = bVar1; }
   if (bVar1 <= local_12) {
    local_12 = bVar1; }
   local_8 = local_8 + 1; }
  *(int *)(local_a * 4 + 0x2fb6) = (uint)local_11 - (uint)local_12;
  *(int *)(local_a * 4 + 0x2fb8) = (int)((uint)local_11 - (uint)local_12) >> 0xf;
  local_a = local_a + 1; }
 for (local_8 = 0; local_8 < local_a; local_8 = local_8 + 1) {
  local_6 = local_6 + *(int *)(local_8 * 4 + 0x2fb6); }
 return local_6;
/* ==== E24B0 E0C5:1860 reset_peak_watch */
void near reset_peak_watch(void)
 watch_best = 0;
 watch_best_p2 = 0;
 watch_last = 0;
 watch_last_p2 = 0;
 watch_falls = 0;
 return;
/* ==== E24D2 E0C5:1882 peak_passed_mag (no caller found) */
undefined1 near peak_passed_mag(uint param_1,uint param_2,int param_3)
 
 uVar1 = get_magnification();
 if ((C11(xo_AH,uVar1) < 0x4e) || (0x67 < C11(xo_AH,uVar1))) {
  return 1; }
 if ((watch_last_p2 < param_2) || ((param_2 == watch_last_p2 && (watch_last <= param_1)))) {
  watch_falls = 0; }
 else {
  watch_falls = watch_falls + 1;
  if (param_3 <= watch_falls) {
   watch_last = param_1;
   watch_last_p2 = param_2;
   watch_falls = 0;
   return 0; } }
 watch_last_p2 = param_2;
 watch_last = param_1;
 return 1;
/* ==== E2550 E0C5:1900 peak_not_passed */
undefined1 near peak_not_passed(uint param_1,uint param_2,int param_3)
 if ((param_2 < watch_best_p2) || ((param_2 == watch_best_p2 && (param_1 <= watch_best)))) {
  if ((param_2 < watch_last_p2) || ((param_2 == watch_last_p2 && (param_1 <= watch_last)))) {
   watch_falls = watch_falls + 1;
   if (watch_falls < param_3) {
    watch_last = param_1;
    watch_last_p2 = param_2;
    return 1; }
   watch_last = param_1;
   watch_last_p2 = param_2;
   return 0; } }
 else {
  watch_best = param_1;
  watch_best_p2 = param_2; }
 watch_falls = 0;
 watch_last = param_1;
 watch_last_p2 = param_2;
 return 1;
/* ==== E25C8 E0C5:1978 scan_AFC_all */
uint near scan_AFC_all(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5)
 
 local_6 = 0;
 local_4 = param_1;
 set_AFC(param_1);
 delay_100(5);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if ((uint)(param_2 + param_3) < local_4) break;
  set_AFC(local_4);
  iVar2 = sharpness(param_4);
  uVar5 = (u16)((ulong)param_5 >> 0x10);
  piVar3 = (int *)((int)param_5 + local_6 * 4);
  *piVar3 = iVar2;
  piVar3[1] = in_DX;
  puVar4 = (u16 *)((int)param_5 + local_6 * 4);
  uVar1 = puVar4[1];
  *(u16 *)(local_6 * 6 + 0xaca) = *puVar4;
  *(u16 *)(local_6 * 6 + 0xacc) = uVar1;
  in_DX = (int)((ulong)local_6 * 6 >> 0x10);
  *(int *)((int)((ulong)local_6 * 6) + 0xace) = local_4 - param_3;
  local_6 = local_6 + 1; }
 reset_peak_watch();
 return local_6;
/* ==== E2684 E0C5:1A34 scan_OL_all */
uint near scan_OL_all(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5)
 
 local_6 = 0;
 set_AFC(0x800);
 local_4 = param_1;
 set_OL(param_1);
 delay_1000(1);
 while( true ) {
  delay_10(5);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if ((uint)(param_2 + param_3) < local_4) break;
  set_OL(local_4);
  iVar2 = sharpness(param_4);
  uVar5 = (u16)((ulong)param_5 >> 0x10);
  piVar3 = (int *)((int)param_5 + local_6 * 4);
  *piVar3 = iVar2;
  piVar3[1] = in_DX;
  puVar4 = (u16 *)((int)param_5 + local_6 * 4);
  uVar1 = puVar4[1];
  *(u16 *)(local_6 * 6 + 0xaca) = *puVar4;
  *(u16 *)(local_6 * 6 + 0xacc) = uVar1;
  in_DX = (int)((ulong)local_6 * 6 >> 0x10);
  *(int *)((int)((ulong)local_6 * 6) + 0xace) = local_4 - param_3;
  local_6 = local_6 + 1; }
 reset_peak_watch();
 return local_6;
/* ==== E2752 E0C5:1B02 scan_AFC_until_peak */
uint __cdecl16near
scan_AFC_until_peak(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6)
 
 local_6 = 0;
 local_4 = param_1;
 set_AFC(param_1);
 delay_100(5);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if ((uint)(param_2 + param_3) < local_4) goto LAB_e000_2827;
  set_AFC(local_4);
  iVar3 = sharpness(param_4);
  uVar8 = (u16)((ulong)param_5 >> 0x10);
  iVar4 = (int)param_5;
  piVar5 = (int *)(iVar4 + local_6 * 4);
  *piVar5 = iVar3;
  piVar5[1] = in_DX;
  puVar6 = (u16 *)(iVar4 + local_6 * 4);
  uVar1 = puVar6[1];
  *(u16 *)(local_6 * 6 + 0xaca) = *puVar6;
  *(u16 *)(local_6 * 6 + 0xacc) = uVar1;
  in_DX = (int)((ulong)local_6 * 6 >> 0x10);
  *(int *)((int)((ulong)local_6 * 6) + 0xace) = local_4 - param_3;
  puVar7 = (uint *)(iVar4 + local_6 * 4);
  cVar2 = peak_not_passed(*puVar7,puVar7[1],param_6);
  if (cVar2 == '\0') break;
  local_6 = local_6 + 1; }
 local_6 = local_6 + 1;
LAB_e000_2827:
 reset_peak_watch();
 return local_6;
/* ==== E2832 E0C5:1BE2 scan_OL_until_peak */
uint __cdecl16near
scan_OL_until_peak(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6)
 
 local_6 = 0;
 set_AFC(0x800);
 local_4 = param_1;
 set_OL(param_1);
 delay_1000(1);
 while( true ) {
  delay_10(5);
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if ((uint)(param_2 + param_3) < local_4) goto LAB_e000_291a;
  set_OL(local_4);
  iVar3 = sharpness(param_4);
  uVar8 = (u16)((ulong)param_5 >> 0x10);
  iVar4 = (int)param_5;
  piVar5 = (int *)(iVar4 + local_6 * 4);
  *piVar5 = iVar3;
  piVar5[1] = in_DX;
  puVar6 = (u16 *)(iVar4 + local_6 * 4);
  uVar1 = puVar6[1];
  *(u16 *)(local_6 * 6 + 0xaca) = *puVar6;
  *(u16 *)(local_6 * 6 + 0xacc) = uVar1;
  in_DX = (int)((ulong)local_6 * 6 >> 0x10);
  *(int *)((int)((ulong)local_6 * 6) + 0xace) = local_4 - param_3;
  puVar7 = (uint *)(iVar4 + local_6 * 4);
  cVar2 = peak_not_passed(*puVar7,puVar7[1],param_6);
  if (cVar2 == '\0') break;
  local_6 = local_6 + 1; }
 local_6 = local_6 + 1;
LAB_e000_291a:
 reset_peak_watch();
 return local_6;
/* ==== E2926 E0C5:1CD6 scan_OL_wide_until_peak */
uint __cdecl16near
scan_OL_wide_until_peak(uint param_1,uint param_2,uint param_3,int param_4,undefined4 param_5,int param_6)
 
 set_OL(param_1);
 set_AFC(0x800);
 delay_1000(1);
 local_8 = 0;
 local_4 = param_1;
 do {
  if (param_2 < local_4) {
LAB_e000_2a39:
   reset_peak_watch();
   return local_8; }
  set_OL(local_4);
  delay_100(1);
  delay_10(2);
  uVar3 = param_3;
  if (local_4 < 0x800) {
   uVar3 = param_3 >> 1; }
  start_sampling();
  do {
   iVar4 = sampling_done(); } while (iVar4 == 0);
  clear_sampling_done();
  iVar4 = sharpness(param_4);
  uVar9 = (u16)((ulong)param_5 >> 0x10);
  iVar5 = (int)param_5;
  piVar6 = (int *)(iVar5 + local_8 * 4);
  *piVar6 = iVar4;
  piVar6[1] = in_DX;
  puVar7 = (u16 *)(iVar5 + local_8 * 4);
  uVar1 = puVar7[1];
  *(u16 *)(local_8 * 6 + 0xaca) = *puVar7;
  *(u16 *)(local_8 * 6 + 0xacc) = uVar1;
  in_DX = (int)((ulong)local_8 * 6 >> 0x10);
  *(uint *)((int)((ulong)local_8 * 6) + 0xace) = local_4;
  puVar8 = (uint *)(iVar5 + local_8 * 4);
  cVar2 = peak_not_passed(*puVar8,puVar8[1],param_6);
  if (cVar2 == '\0') {
   local_8 = local_8 + 1;
   goto LAB_e000_2a39; }
  local_4 = local_4 + uVar3;
  local_8 = local_8 + 1; } while( true );
/* ==== E2A44 E0C5:1DF4 scan_OL_wide_all */
uint near scan_OL_wide_all(uint param_1,uint param_2,uint param_3,int param_4,undefined4 param_5)
 
 set_OL(param_1);
 set_AFC(0x800);
 delay_1000(1);
 local_8 = 0;
 for (local_4 = param_1; local_4 <= param_2; local_4 = local_4 + uVar2) {
  set_OL(local_4);
  delay_100(1);
  delay_10(2);
  uVar2 = param_3;
  if (local_4 < 0x800) {
   uVar2 = param_3 >> 1; }
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  iVar3 = sharpness(param_4);
  uVar6 = (u16)((ulong)param_5 >> 0x10);
  piVar4 = (int *)((int)param_5 + local_8 * 4);
  *piVar4 = iVar3;
  piVar4[1] = in_DX;
  puVar5 = (u16 *)((int)param_5 + local_8 * 4);
  uVar1 = puVar5[1];
  *(u16 *)(local_8 * 6 + 0xaca) = *puVar5;
  *(u16 *)(local_8 * 6 + 0xacc) = uVar1;
  in_DX = (int)((ulong)local_8 * 6 >> 0x10);
  *(uint *)((int)((ulong)local_8 * 6) + 0xace) = local_4;
  local_8 = local_8 + 1; }
 return local_8;
/* ==== E2B3E E0C5:1EEE sweep_OL_wide */
int near sweep_OL_wide(uint param_1,uint param_2,uint param_3,int param_4,undefined4 param_5)
 
 local_6 = 0;
 local_c = 0;
 local_a = 0;
 local_14 = 0;
 local_12 = 0;
 set_OL(param_1);
 set_AFC(0x800);
 delay_1000(1);
 delay_100(3);
 local_8 = 0;
 local_4 = param_1;
 do {
  uVar3 = in_DX;
  if (param_2 < local_4) {
LAB_e000_2c96:
   clear_sampling_done();
   set_OL(local_16);
   set_AFC(0);
   delay_1000(2);
   return local_8; }
  set_OL(local_4);
  delay_100(1);
  delay_10(2);
  uVar1 = param_3;
  if (local_4 < 0x800) {
   uVar1 = param_3 >> 1; }
  start_sampling();
  uVar2 = sharpness_while_sampling(param_4);
  uVar5 = (u16)((ulong)param_5 >> 0x10);
  puVar4 = (uint *)((int)param_5 + local_8 * 4);
  *puVar4 = uVar2;
  puVar4[1] = uVar3;
  set_OL(local_4 + uVar1);
  if ((uVar3 < local_a) || ((uVar3 == local_a && (uVar2 <= local_c)))) {
   if ((uVar3 < local_12) || ((uVar3 == local_12 && (uVar2 <= local_14)))) {
    local_6 = local_6 + 1;
    if (4 < local_6) {
     local_8 = local_8 + 1;
     goto LAB_e000_2c96; } }
   else {
    local_6 = 0; } }
  else {
   local_16 = local_4;
   local_6 = 0;
   keep_result(local_4,0,uVar2,uVar3);
   local_c = uVar2;
   local_a = uVar3; }
  in_DX = uVar3;
  clear_sampling_done();
  local_4 = local_4 + uVar1;
  local_8 = local_8 + 1;
  local_14 = uVar2;
  local_12 = uVar3; } while( true );
/* ==== E2CBE E0C5:206E sweep_OL */
int near sweep_OL(uint param_1,uint param_2,int param_3,int param_4,undefined4 param_5)
 
 local_6 = 0;
 local_c = 0;
 local_a = 0;
 local_14 = 0;
 local_12 = 0;
 set_OL(param_1);
 set_AFC(0x800);
 delay_1000(1);
 delay_100(3);
 local_8 = 0;
 local_4 = param_1;
 do {
  uVar2 = in_DX;
  if (param_2 < local_4) {
LAB_e000_2de9:
   clear_sampling_done();
   set_OL(local_16);
   set_AFC(0);
   delay_1000(2);
   return local_8; }
  set_OL(local_4);
  delay_100(1);
  start_sampling();
  uVar1 = sharpness_while_sampling(param_4);
  uVar4 = (u16)((ulong)param_5 >> 0x10);
  puVar3 = (uint *)((int)param_5 + local_8 * 4);
  *puVar3 = uVar1;
  puVar3[1] = uVar2;
  set_OL(local_4 + param_3);
  if ((uVar2 < local_a) || ((uVar2 == local_a && (uVar1 <= local_c)))) {
   if ((uVar2 < local_12) || ((uVar2 == local_12 && (uVar1 <= local_14)))) {
    local_6 = local_6 + 1;
    if (4 < local_6) {
     local_8 = local_8 + 1;
     goto LAB_e000_2de9; } }
   else {
    local_6 = 0; } }
  else {
   local_16 = local_4;
   local_6 = 0;
   keep_result(local_4,0,uVar1,uVar2);
   local_c = uVar1;
   local_a = uVar2; }
  in_DX = uVar2;
  clear_sampling_done();
  local_4 = local_4 + param_3;
  local_8 = local_8 + 1;
  local_14 = uVar1;
  local_12 = uVar2; } while( true );
/* ==== E2E10 E0C5:21C0 sweep_AFC */
int near sweep_AFC(uint param_1,uint param_2,int param_3,int param_4,undefined4 param_5)
 
 local_6 = 0;
 local_c = 0;
 local_a = 0;
 local_14 = 0;
 local_12 = 0;
 set_AFC(param_1);
 delay_100(5);
 local_8 = 0;
 local_4 = param_1;
 do {
  uVar2 = in_DX;
  if (param_2 < local_4) {
LAB_e000_2f2a:
   clear_sampling_done();
   set_AFC(local_16);
   return local_8; }
  set_AFC(local_4);
  delay_10(2);
  start_sampling();
  uVar1 = sharpness_while_sampling(param_4);
  uVar4 = (u16)((ulong)param_5 >> 0x10);
  puVar3 = (uint *)((int)param_5 + local_8 * 4);
  *puVar3 = uVar1;
  puVar3[1] = uVar2;
  set_AFC(local_4 + param_3);
  if ((uVar2 < local_a) || ((uVar2 == local_a && (uVar1 <= local_c)))) {
   if ((uVar2 < local_12) || ((uVar2 == local_12 && (uVar1 <= local_14)))) {
    local_6 = local_6 + 1;
    if (4 < local_6) {
     local_8 = local_8 + 1;
     goto LAB_e000_2f2a; } }
   else {
    local_6 = 0; } }
  else {
   local_16 = local_4;
   local_6 = 0;
   keep_result(local_4,0,uVar1,uVar2);
   local_c = uVar1;
   local_a = uVar2; }
  in_DX = uVar2;
  clear_sampling_done();
  local_4 = local_4 + param_3;
  local_8 = local_8 + 1;
  local_14 = uVar1;
  local_12 = uVar2; } while( true );
/* ==== E2F40 E0C5:22F0 sweep_AFC_slow */
int near sweep_AFC_slow(uint param_1,uint param_2,int param_3,int param_4,undefined4 param_5)
 
 local_6 = 0;
 local_c = 0;
 local_a = 0;
 local_14 = 0;
 local_12 = 0;
 set_AFC(param_1);
 delay_100(5);
 local_8 = 0;
 local_4 = param_1;
 do {
  uVar2 = in_DX;
  if (param_2 < local_4) {
LAB_e000_305a:
   clear_sampling_done();
   set_AFC(local_16);
   return local_8; }
  set_AFC(local_4);
  delay_10(5);
  start_sampling();
  uVar1 = sharpness_while_sampling(param_4);
  uVar4 = (u16)((ulong)param_5 >> 0x10);
  puVar3 = (uint *)((int)param_5 + local_8 * 4);
  *puVar3 = uVar1;
  puVar3[1] = uVar2;
  set_AFC(local_4 + param_3);
  if ((uVar2 < local_a) || ((uVar2 == local_a && (uVar1 <= local_c)))) {
   if ((uVar2 < local_12) || ((uVar2 == local_12 && (uVar1 <= local_14)))) {
    local_6 = local_6 + 1;
    if (4 < local_6) {
     local_8 = local_8 + 1;
     goto LAB_e000_305a; } }
   else {
    local_6 = 0; } }
  else {
   local_16 = local_4;
   local_6 = 0;
   keep_result(local_4,0,uVar1,uVar2);
   local_c = uVar1;
   local_a = uVar2; }
  in_DX = uVar2;
  clear_sampling_done();
  local_4 = local_4 + param_3;
  local_8 = local_8 + 1;
  local_14 = uVar1;
  local_12 = uVar2; } while( true );
/* ==== E3070 E0C5:2420 set_best_AFC */
void set_best_AFC(uint *param_1,undefined2 param_2,int param_3)
 
 local_6 = 0;
 local_4 = 0;
 local_a = 0;
 for (local_8 = 0; local_8 < param_3; local_8 = local_8 + 1) {
  uVar1 = *(uint *)(local_8 * 6 + 0xacc);
  if ((local_4 <= uVar1) && ((uVar1 != local_4 || (local_6 < *(uint *)(local_8 * 6 + 0xaca))))) {
   local_6 = *(uint *)(local_8 * 6 + 0xaca);
   local_4 = *(uint *)(local_8 * 6 + 0xacc);
   local_a = *(uint *)(local_8 * 6 + 0xace); } }
 set_AFC(local_a);
 keep_result(local_a,0,local_6,local_4);
 *param_1 = local_6;
 param_1[1] = local_4;
 param_1[2] = local_a;
 return;
/* ==== E3120 E0C5:24D0 set_best_OL */
void set_best_OL(uint *param_1,undefined2 param_2,int param_3)
 
 local_6 = 0;
 local_4 = 0;
 for (local_8 = 0; local_8 < param_3; local_8 = local_8 + 1) {
  uVar1 = *(uint *)(local_8 * 6 + 0xacc);
  if ((local_4 <= uVar1) && ((uVar1 != local_4 || (local_6 < *(uint *)(local_8 * 6 + 0xaca))))) {
   local_6 = *(uint *)(local_8 * 6 + 0xaca);
   local_4 = *(uint *)(local_8 * 6 + 0xacc);
   local_a = *(uint *)(local_8 * 6 + 0xace); } }
 set_OL(local_a);
 delay_1000(2);
 keep_result(local_a,0,local_6,local_4);
 *param_1 = local_6;
 param_1[1] = local_4;
 param_1[2] = local_a;
 return;
/* ==== E31D4 E0C5:2584 find_AFC_all */
uint __cdecl16far
find_AFC_all(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_10(1);
 local_4 = scan_AFC_all(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 set_best_AFC(local_a,0x40,local_4);
 return local_4;
/* ==== E3226 E0C5:25D6 find_OL_all */
uint __cdecl16far
find_OL_all(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = scan_OL_all(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 set_best_OL(local_a,0x40,local_4);
 return local_4;
/* ==== E3278 E0C5:2628 find_OL_wide_all (no caller found) */
uint __cdecl16far
find_OL_wide_all(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = scan_OL_wide_all(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 set_best_OL(local_a,0x40,local_4);
 return local_4;
/* ==== E32CA E0C5:267A find_OL_wide_until_peak (no caller found) */
uint __cdecl16far
find_OL_wide_until_peak(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = scan_OL_wide_until_peak(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 set_best_OL(local_a,0x40,local_4);
 return local_4;
/* ==== E331E E0C5:26CE find_AFC_until_peak */
uint __cdecl16far
find_AFC_until_peak(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_10(1);
 local_4 = scan_AFC_until_peak(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 set_best_AFC(local_a,0x40,local_4);
 return local_4;
/* ==== E3372 E0C5:2722 find_OL_until_peak (no caller found) */
uint __cdecl16far
find_OL_until_peak(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = scan_OL_until_peak(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 set_best_OL(local_a,0x40,local_4);
 return local_4;
/* ==== E33C6 E0C5:2776 find_AFC_sweep */
void __cdecl16far
find_AFC_sweep(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_AFC(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E33FC E0C5:27AC find_AFC_sweep_slow (no caller found) */
void __cdecl16far
find_AFC_sweep_slow(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_AFC_slow(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3432 E0C5:27E2 find_OL_sweep */
void __cdecl16far
find_OL_sweep(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_OL(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3468 E0C5:2818 find_OL_sweep_wide */
void __cdecl16far
find_OL_sweep_wide(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_OL_wide(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E349E E0C5:284E AFC_range_by_mag (no caller found) */
void near AFC_range_by_mag(undefined2 *param_1,undefined2 param_2,uint param_3)
 
 if (param_3 < 0x62) {
  local_6 = 0x40;
  local_a = 0x600;
  local_8 = 0xa40; }
 else {
  local_6 = 0x20;
  local_a = 0x700;
  local_8 = 0x940; }
 *param_1 = local_a;
 param_1[1] = local_8;
 param_1[2] = local_6;
 param_1[3] = 0x400;
 return;
/* ==== E34F4 E0C5:28A4 send_focus_debug */
undefined2 send_focus_debug(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_AFC();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_OL();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3546 E0C5:28F6 send_OL */
undefined2 send_OL(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_OL();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3578 E0C5:2928 send_AFC */
undefined2 send_AFC(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_AFC();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E35AA E0C5:295A send_distance_debug (no caller found) */
undefined2 send_distance_debug(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_2_words(0,(char)focus_distance);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E35E0 E0C5:2990 bus_end_of_block */
void bus_end_of_block(void)
 io_board_write(0xff,0xff,-1,0xffff);
 return;
/* ==== E35FE E0C5:29AE min_magnification_18 */
uint min_magnification_18(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x18) {
  eos_magnification_hw(0xd18);
  return C11(xo_AH,uVar1); }
 return 0xffff;
/* ==== E363C E0C5:29EC restore_magnification (no caller found) */
undefined2 restore_magnification(int param_1)
 
 uVar1 = 0x40;
 if (param_1 != -1) {
  uVar1 = eos_magnification_hw(param_1 + 0xd00); }
 return uVar1;
/* ==== E3660 E0C5:2A10 save_magnification */
void save_magnification(void)
 
 bVar1 = get_magnification();
 saved_magnification = (uint)bVar1;
 return;
/* ==== E3676 E0C5:2A26 get_saved_magnification */
undefined2 get_saved_magnification(void)
 return saved_magnification;
/* ==== E3686 E0C5:2A36 save_contrast */
void save_contrast(void)
 saved_contrast = get_contrast();
 return;
/* ==== E369A E0C5:2A4A get_saved_contrast */
undefined2 get_saved_contrast(void)
 return saved_contrast;
/* ==== E36AA E0C5:2A5A restore_magnification_if_changed */
void restore_magnification_if_changed(void)
 
 uVar2 = get_saved_magnification();
 bVar1 = get_magnification();
 if (uVar2 != bVar1) {
  eos_magnification_hw(uVar2 + 0xd00); }
 return;
/* ==== E36E6 E0C5:2A96 restore_contrast_if_changed */
void restore_contrast_if_changed(void)
 
 iVar1 = get_contrast();
 iVar2 = get_saved_contrast();
 if (iVar2 != iVar1) {
  uVar3 = get_saved_contrast();
  set_contrast_PMT(uVar3); }
 return;
/* ==== E370E E0C5:2ABE save_WD_mm */
void save_WD_mm(void)
 working_distance_mm(&saved_WD_mm,(u16 *)&watch_falls);
 return;
/* ==== E3728 E0C5:2AD8 get_saved_WD_mm */
void get_saved_WD_mm(undefined2 *param_1)
 *param_1 = saved_WD_mm;
 ((u16 *)param_1)[1] = saved_WD_mm_p2;
 return;
/* ==== E3744 E0C5:2AF4 contrast_into_600_E00 (no caller found) */
uint contrast_into_600_E00(void)
 
 uVar1 = get_contrast();
 if (uVar1 < 0x600) {
  uVar2 = 0x600; }
 else {
  if (uVar1 < 0xe01) {
   return 0xffff; }
  uVar2 = 0xe00; }
 set_contrast_PMT(uVar2);
 delay_100(5);
 return uVar1;
/* ==== E3794 E0C5:2B44 restore_contrast (no caller found) */
undefined2 restore_contrast(int param_1)
 
 uVar1 = 0x40;
 if (param_1 != -1) {
  uVar1 = set_contrast_PMT(param_1); }
 return uVar1;
/* ==== E37B0 E0C5:2B60 contrast_FF00_loop (no caller found) */
void contrast_FF00_loop(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 local_4 = 0;
 while( true ) {
  if (4 < local_4) {
   return; }
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  uVar2 = sum_of_block_swings(0x200);
  if ((in_DX == 0) && (uVar2 < 0xc0)) break;
  get_contrast();
  set_contrast_PMT(0xff00);
  local_4 = local_4 + 1; }
 return;
/* ==== E3836 E0C5:2BE6 auto_focus_by_signal */
void auto_focus_by_signal(void)
 
 get_signal();
 uVar1 = get_vacuum_mode();
 uVar2 = get_signal();
 if (uVar2 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar2 * 2 + 0x2c22)) {
  case 0xe38a2:
   afd_secondary();
   return;
  case 0xe38b6:
   if ((uVar1 != 2) && (uVar1 == 4)) {
    auto_focus_BEI_a();
    return; }
  case 0xe38ac:
   auto_focus_BEI_b();
   return;
  case 0xe38cc:
   sample_clock_from_scan = 1;
   auto_focus_BEI_a();
   sample_clock_from_scan = 0; } }
 return;
/* ==== E38E0 E38E:0000 add_max_FFF */
uint near add_max_FFF(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E3902 E38E:0022 sub_min_0 */
int near sub_min_0(uint param_1,uint param_2)
 if (param_1 < param_2) {
  param_1 = 0; }
 else {
  param_1 = param_1 - param_2; }
 return param_1;
/* ==== E3926 E38E:0046 set_brightness */
void set_brightness(uint param_1)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x6c)) {
  case 0xe397e:
   brightness_other = param_1;
   break;
  case 0xe398c:
   LVSE_brightness = param_1;
   break;
  case 0xe399a:
   goto override_jmp_e000_3947_case_0; } }
 else {
override_jmp_e000_3947_case_0:
  brightness = param_1; }
 if ((uVar1 == 0xc) || (signal_now == '\x17')) {
  io_board_write(0xf2,0xbd,-0x3c,~param_1);
  delay_100(lvse_brightness_wait);
  return; }
 io_board_write(0xf2,0xad,-0x40,param_1);
 return;
/* ==== E39FA E38E:011A set_contrast_PMT */
void set_contrast_PMT(uint param_1)
 
 uVar2 = get_signal();
 if (uVar2 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar2 * 2 + 0x141)) {
  case 0xe3a53:
   contrast_other = param_1;
   break;
  case 0xe3a61:
   LVSE_contrast = param_1;
   break;
  case 0xe3a6f:
   goto override_jmp_e000_3a1c_case_0; } }
 else {
override_jmp_e000_3a1c_case_0:
  contrast = param_1; }
 if (uVar2 < 2) {
  pmt_law(param_1,(byte *)C22(unaff_SS,&local_3),(byte *)C22(unaff_SS,&local_4));
  io_board_write(0xf2,0xac,-0x40,0x400);
  io_board_write(0xf2,0xa4,'\0',~(uint)local_4);
  bVar1 = 0xa8; }
 else {
  if ((uVar2 == 0xc) || (uVar2 == 0x17)) {
   io_board_write(0xf2,0xbc,-0x3c,param_1);
   delay_100(lvse_contrast_wait);
   return; }
  if ((((uVar2 < 7) || (0xb < uVar2)) && ((uVar2 < 0x10 || (0x13 < uVar2)))) && (uVar2 != 0x15)) {
   return; }
  pmt_law(param_1,(byte *)C22(unaff_SS,&local_3),(byte *)C22(unaff_SS,&local_4));
  io_board_write(0xf2,0xac,-0x40,0x400);
  io_board_write(0xf2,0xb4,'\0',~(uint)local_4);
  bVar1 = 0xb8; }
 io_board_write(0xf2,bVar1,'\0',~(uint)local_3);
 return;
/* ==== E3B78 E38E:0298 set_gain */
void set_gain(uint param_1)
 
 uVar1 = get_signal();
 if (uVar1 == 2) {
  contrast_TOPO = param_1; }
 else if (uVar1 == 3) {
  contrast_COMPO = param_1; }
 else if (uVar1 == 4) {
  contrast_SHADOW = param_1; }
 else {
  contrast = param_1; }
 io_board_write(0xf2,0xac,-0x40,param_1);
 return;
/* ==== E3BF2 E38E:0312 set_brightness_by_signal */
void set_brightness_by_signal(uint param_1)
 
 uVar1 = get_signal();
 if (uVar1 == 2) {
  brightness_TOPO = param_1; }
 else if (uVar1 == 3) {
  brightness_COMPO = param_1; }
 else if (uVar1 == 4) {
  brightness_SHADOW = param_1; }
 else {
  brightness = param_1; }
 io_board_write(0xf2,0xad,-0x40,param_1);
 return;
/* ==== E3C6C E38E:038C set_shadow_contrast (no caller found) */
void set_shadow_contrast(uint param_1)
 shadow_contrast = param_1;
 io_board_write(0xf2,0xbc,-0x3c,param_1);
 return;
/* ==== E3C98 E38E:03B8 set_COMPO_brightness */
void set_COMPO_brightness(uint param_1)
 COMPO_brightness_now = param_1;
 io_board_write(0xf2,0xbd,-0x3c,param_1);
 return;
/* ==== E3CC4 E38E:03E4 set_CL */
void set_CL(uint param_1)
 io_board_write(0xf0,5,'$',param_1);
 return;
/* ==== E3CE6 E38E:0406 set_BEI_gain_relays */
undefined2 set_BEI_gain_relays(byte param_1)
 
 uVar1 = 0x40;
 if (param_1 < 8) {
  BEI_gain_relays = BEI_gain_relays & 0x80 | param_1;
  uVar1 = io_board_write(0xf2,0xb0,'\0',(uint)BEI_gain_relays); }
 return uVar1;
/* ==== E3D2A E38E:044A get_BEI_gain_relays */
byte get_BEI_gain_relays(void)
 return BEI_gain_relays & 0xf;
/* ==== E3D42 E38E:0462 mode_DC_on */
undefined2 mode_DC_on(void)
 out(4,8);
 return 8;
/* ==== E3D54 E38E:0474 set_video_adc_dacs_minus_20 (no caller found) */
char set_video_adc_dacs_minus_20(void)
 
 uVar1 = get_video_gain();
 out(0x10,uVar1);
 cVar2 = get_video_offset();
 out(0x12,cVar2 + -0x20);
 return cVar2 + -0x20;
/* ==== E3D70 E38E:0490 scan_auto_DC */
void scan_auto_DC(void)
 mode_DC_on();
 set_video_adc_dacs();
 set_scan_mode_hw(0);
 io_board_write(0xf3,0x88,'\0',0);
 io_board_write(0xf3,0x84,'\0',0x20);
 delay_100(1);
 return;
/* ==== E3DC4 E38E:04E4 scan_restore */
void scan_restore(void)
 
 io_board_write(0xf3,0x84,'\0',0);
 bVar1 = get_scan_mode_number();
 set_scan_mode_hw(bVar1);
 return;
/* ==== E3DFA E38E:051A slow_scan_gain_relay */
void slow_scan_gain_relay(void)
 
 bVar1 = get_scan_mode_number();
 if (((bVar1 != 0) && (bVar1 != 1)) && (1 < bVar1)) {
  bVar1 = get_BEI_gain_relays();
  set_BEI_gain_relays((bVar1 & 4) + 3); }
 return;
/* ==== E3E42 E38E:0562 target_minus */
undefined4 near target_minus(uint param_1,int param_2,byte param_3)
 
 if ((param_2 != 0) || (param_3 < param_1)) {
  bVar1 = param_1 < param_3;
  param_1 = param_1 - param_3;
  param_2 = param_2 - (uint)bVar1;
  if ((param_2 == 0) && (param_1 < 4)) {
   param_1 = 4;
   param_2 = 0; } }
 return C22(param_2,param_1);
/* ==== E3E8C E38E:05AC target_plus */
uint near target_plus(uint param_1,int param_2,byte param_3)
 
 bVar1 = CARRY2(param_1,(uint)param_3);
 param_1 = param_1 + param_3;
 if ((param_2 + (uint)bVar1 != 0) || (0xff < param_1)) {
  param_1 = 0xff; }
 return param_1;
/* ==== E3EC4 E38E:05E4 svc_1E0D_targets */
void svc_1E0D_targets(int param_1,uint param_2,uint param_3,uint param_4)
 
 local_5 = -1;
 if (param_1 == 0x1e0d) {
  targets_avg_SEI_p10 = param_2 >> 8;
  uVar2 = 0;
  targets_avg_SEI_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0x58),*(int *)(local_4 * 4 + 0x5a),10);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0x5c) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x5e) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0x60),*(int *)(local_4 * 4 + 0x62),10);
   *(uint *)(local_4 * 4 + 0x5c) = uVar1;
   *(u16 *)(local_4 * 4 + 0x5e) = uVar2; }
  targets_pp_SEI_p10 = param_2 & 0xff;
  uVar2 = 0;
  targets_pp_SEI_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0x7c),*(int *)(local_4 * 4 + 0x7e),7);
   *(uint *)(local_4 * 4 + 0x80) = uVar1;
   *(u16 *)(local_4 * 4 + 0x82) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0x84),*(int *)(local_4 * 4 + 0x86),7);
   *(u16 *)(local_4 * 4 + 0x80) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x82) = (int)((ulong)uVar3 >> 0x10); }
  targets_avg_TOPO_p10 = param_3 >> 8;
  uVar2 = 0;
  targets_avg_TOPO_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0xa0),*(int *)(local_4 * 4 + 0xa2),10);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0xa4) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xa6) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0xa8),*(int *)(local_4 * 4 + 0xaa),10);
   *(uint *)(local_4 * 4 + 0xa4) = uVar1;
   *(u16 *)(local_4 * 4 + 0xa6) = uVar2; }
  targets_pp_TOPO_p10 = param_3 & 0xff;
  uVar2 = 0;
  targets_pp_TOPO_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0xc4),*(int *)(local_4 * 4 + 0xc6),7);
   *(uint *)(local_4 * 4 + 200) = uVar1;
   *(u16 *)(local_4 * 4 + 0xca) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0xcc),*(int *)(local_4 * 4 + 0xce),7);
   *(u16 *)(local_4 * 4 + 200) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xca) = (int)((ulong)uVar3 >> 0x10); }
  targets_avg_COMPO_p10 = param_4 >> 8;
  uVar2 = 0;
  targets_avg_COMPO_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0xe8),*(int *)(local_4 * 4 + 0xea),5);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0xec) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xee) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0xf0),*(int *)(local_4 * 4 + 0xf2),6);
   *(uint *)(local_4 * 4 + 0xec) = uVar1;
   *(u16 *)(local_4 * 4 + 0xee) = uVar2; }
  targets_pp_COMPO_p10 = param_4 & 0xff;
  uVar2 = 0;
  targets_pp_COMPO_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0x10c),*(int *)(local_4 * 4 + 0x10e),7);
   *(uint *)(local_4 * 4 + 0x110) = uVar1;
   *(u16 *)(local_4 * 4 + 0x112) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0x114),*(int *)(local_4 * 4 + 0x116),7);
   *(u16 *)(local_4 * 4 + 0x110) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x112) = (int)((ulong)uVar3 >> 0x10); }
  while (local_5 != '\0') {
   local_5 = send_4_words(0x8d,(char)param_2,(char)param_3,(char)param_4); } }
 last_1E0D = param_2;
 last_1E0D_p2 = param_3;
 last_1E0D_p4 = param_4;
 return;
/* ==== E4216 E38E:0936 set_targets_SEI */
void set_targets_SEI(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)((int)(u16 *)&z_bin_counts_p8 + 1);
 iVar4 = 9;
 do {
  if (iVar4 == 0) break;
  iVar4 = iVar4 + -1;
  puVar1 = puVar5;
  puVar5 = puVar5 + 1;
  bVar6 = (uVar2 & 0xf0) == *puVar1; } while (!bVar6);
 if (bVar6) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)puVar5[8]) {
  case 0xe427d:
   target_peak_to_peak = targets_pp_SEI;
   target_peak_to_peak_p2 = targets_pp_SEI_p2;
   report_target_contrast = levels_contrast_pA;
   break;
  case 0xe4297:
   target_peak_to_peak = targets_pp_SEI_p4;
   target_peak_to_peak_p2 = targets_pp_SEI_p6;
   report_target_contrast = levels_contrast_pC;
   break;
  case 0xe42b1:
   target_peak_to_peak = targets_pp_SEI_p8;
   target_peak_to_peak_p2 = targets_pp_SEI_pA;
   report_target_contrast = levels_contrast_pE;
   break;
  case 0xe42cb:
   target_peak_to_peak = targets_pp_SEI_pC;
   target_peak_to_peak_p2 = targets_pp_SEI_pE;
   report_target_contrast = levels_contrast_p10;
   break;
  case 0xe42e4:
   target_peak_to_peak = targets_pp_SEI_p10;
   target_peak_to_peak_p2 = targets_pp_SEI_p12;
   report_target_contrast = levels_contrast_p12;
   break;
  case 0xe42fd:
   target_peak_to_peak = targets_pp_SEI_p14;
   target_peak_to_peak_p2 = targets_pp_SEI_p16;
   report_target_contrast = levels_contrast_p14;
   break;
  case 0xe4316:
   target_peak_to_peak = targets_pp_SEI_p18;
   target_peak_to_peak_p2 = targets_pp_SEI_p1A;
   report_target_contrast = levels_contrast_p16;
   break;
  case 0xe432f:
   target_peak_to_peak = targets_pp_SEI_p1C;
   target_peak_to_peak_p2 = targets_pp_SEI_p1E;
   report_target_contrast = levels_contrast_p18;
   break;
  case 0xe4348:
   target_peak_to_peak = targets_pp_SEI_p20;
   target_peak_to_peak_p2 = targets_pp_SEI_p22;
   report_target_contrast = levels_contrast_p1A; }
  report_target_contrast_p2 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xa9a)) {
  case 0xe439a:
   target_average = targets_avg_SEI;
   target_average_p2 = targets_avg_SEI_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe43b4:
   target_average = targets_avg_SEI_p4;
   target_average_p2 = targets_avg_SEI_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe43ce:
   target_average = targets_avg_SEI_p8;
   target_average_p2 = targets_avg_SEI_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe43e8:
   target_average = targets_avg_SEI_pC;
   target_average_p2 = targets_avg_SEI_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe4401:
   target_average = targets_avg_SEI_p10;
   target_average_p2 = targets_avg_SEI_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe441a:
   target_average = targets_avg_SEI_p14;
   target_average_p2 = targets_avg_SEI_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe4433:
   target_average = targets_avg_SEI_p18;
   target_average_p2 = targets_avg_SEI_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe444c:
   target_average = targets_avg_SEI_p1C;
   target_average_p2 = targets_avg_SEI_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe4465:
   target_average = targets_avg_SEI_p20;
   target_average_p2 = targets_avg_SEI_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe4485:
   goto override_jmp_e000_4375_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_4375_case_5:
 return;
/* ==== E448C E38E:0BAC set_targets_PMT2 */
void set_targets_PMT2(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)0xbef;
 iVar4 = 9;
 do {
  if (iVar4 == 0) break;
  iVar4 = iVar4 + -1;
  puVar1 = puVar5;
  puVar5 = puVar5 + 1;
  bVar6 = (uVar2 & 0xf0) == *puVar1; } while (!bVar6);
 if (bVar6) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)puVar5[8]) {
  case 0xe44f3:
   target_peak_to_peak = targets_pp_SEI;
   target_peak_to_peak_p2 = targets_pp_SEI_p2;
   report_target_contrast = levels_contrast_pA;
   break;
  case 0xe450d:
   target_peak_to_peak = targets_pp_SEI_p4;
   target_peak_to_peak_p2 = targets_pp_SEI_p6;
   report_target_contrast = levels_contrast_pC;
   break;
  case 0xe4527:
   target_peak_to_peak = targets_pp_SEI_p8;
   target_peak_to_peak_p2 = targets_pp_SEI_pA;
   report_target_contrast = levels_contrast_pE;
   break;
  case 0xe4541:
   target_peak_to_peak = targets_pp_SEI_pC;
   target_peak_to_peak_p2 = targets_pp_SEI_pE;
   report_target_contrast = levels_contrast_p10;
   break;
  case 0xe455a:
   target_peak_to_peak = targets_pp_SEI_p10;
   target_peak_to_peak_p2 = targets_pp_SEI_p12;
   report_target_contrast = levels_contrast_p12;
   break;
  case 0xe4573:
   target_peak_to_peak = targets_pp_SEI_p14;
   target_peak_to_peak_p2 = targets_pp_SEI_p16;
   report_target_contrast = levels_contrast_p14;
   break;
  case 0xe458c:
   target_peak_to_peak = targets_pp_SEI_p18;
   target_peak_to_peak_p2 = targets_pp_SEI_p1A;
   report_target_contrast = levels_contrast_p16;
   break;
  case 0xe45a5:
   target_peak_to_peak = targets_pp_SEI_p1C;
   target_peak_to_peak_p2 = targets_pp_SEI_p1E;
   report_target_contrast = levels_contrast_p18;
   break;
  case 0xe45be:
   target_peak_to_peak = targets_pp_SEI_p20;
   target_peak_to_peak_p2 = targets_pp_SEI_p22;
   report_target_contrast = levels_contrast_p1A; }
  report_target_contrast_p2 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xd10)) {
  case 0xe4610:
   target_average = targets_avg_SEI;
   target_average_p2 = targets_avg_SEI_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe462a:
   target_average = targets_avg_SEI_p4;
   target_average_p2 = targets_avg_SEI_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe4644:
   target_average = targets_avg_SEI_p8;
   target_average_p2 = targets_avg_SEI_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe465e:
   target_average = targets_avg_SEI_pC;
   target_average_p2 = targets_avg_SEI_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe4677:
   target_average = targets_avg_SEI_p10;
   target_average_p2 = targets_avg_SEI_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe4690:
   target_average = targets_avg_SEI_p14;
   target_average_p2 = targets_avg_SEI_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe46a9:
   target_average = targets_avg_SEI_p18;
   target_average_p2 = targets_avg_SEI_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe46c2:
   target_average = targets_avg_SEI_p1C;
   target_average_p2 = targets_avg_SEI_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe46db:
   target_average = targets_avg_SEI_p20;
   target_average_p2 = targets_avg_SEI_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe46fb:
   goto override_jmp_e000_45eb_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_45eb_case_5:
 return;
/* ==== E4702 E38E:0E22 set_targets_TOPO */
void set_targets_TOPO(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)0xe65;
 iVar4 = 9;
 do {
  if (iVar4 == 0) break;
  iVar4 = iVar4 + -1;
  puVar1 = puVar5;
  puVar5 = puVar5 + 1;
  bVar6 = (uVar2 & 0xf0) == *puVar1; } while (!bVar6);
 if (bVar6) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)puVar5[8]) {
  case 0xe4769:
   target_peak_to_peak = targets_pp_TOPO;
   target_peak_to_peak_p2 = targets_pp_TOPO_p2;
   report_target_contrast = levels_contrast_pA;
   break;
  case 0xe478c:
   target_peak_to_peak = targets_pp_TOPO_p4;
   target_peak_to_peak_p2 = targets_pp_TOPO_p6;
   report_target_contrast = levels_contrast_pC;
   break;
  case 0xe47a5:
   target_peak_to_peak = targets_pp_TOPO_p8;
   target_peak_to_peak_p2 = targets_pp_TOPO_pA;
   report_target_contrast = levels_contrast_pE;
   break;
  case 0xe47be:
   target_peak_to_peak = targets_pp_TOPO_pC;
   target_peak_to_peak_p2 = targets_pp_TOPO_pE;
   report_target_contrast = levels_contrast_p10;
   break;
  case 0xe47d7:
   target_peak_to_peak = targets_pp_TOPO_p10;
   target_peak_to_peak_p2 = targets_pp_TOPO_p12;
   report_target_contrast = levels_contrast_p12;
   break;
  case 0xe47f0:
   target_peak_to_peak = targets_pp_TOPO_p14;
   target_peak_to_peak_p2 = targets_pp_TOPO_p16;
   report_target_contrast = levels_contrast_p14;
   break;
  case 0xe480a:
   target_peak_to_peak = targets_pp_TOPO_p18;
   target_peak_to_peak_p2 = targets_pp_TOPO_p1A;
   report_target_contrast = levels_contrast_p16;
   break;
  case 0xe4824:
   target_peak_to_peak = targets_pp_TOPO_p1C;
   target_peak_to_peak_p2 = targets_pp_TOPO_p1E;
   report_target_contrast = levels_contrast_p18;
   break;
  case 0xe483e:
   report_target_contrast = levels_contrast_p1A;
   report_target_contrast_p2 = 0;
   target_peak_to_peak = targets_pp_TOPO_p20;
   target_peak_to_peak_p2 = targets_pp_TOPO_p22;
   goto LAB_e000_485e; }
  report_target_contrast_p2 = 0; }
LAB_e000_485e:
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xf90)) {
  case 0xe4890:
   target_average = targets_avg_TOPO;
   target_average_p2 = targets_avg_TOPO_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe48aa:
   target_average = targets_avg_TOPO_p4;
   target_average_p2 = targets_avg_TOPO_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe48c4:
   target_average = targets_avg_TOPO_p8;
   target_average_p2 = targets_avg_TOPO_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe48de:
   target_average = targets_avg_TOPO_pC;
   target_average_p2 = targets_avg_TOPO_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe48f7:
   target_average = targets_avg_TOPO_p10;
   target_average_p2 = targets_avg_TOPO_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe4910:
   target_average = targets_avg_TOPO_p14;
   target_average_p2 = targets_avg_TOPO_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe4929:
   target_average = targets_avg_TOPO_p18;
   target_average_p2 = targets_avg_TOPO_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe4942:
   target_average = targets_avg_TOPO_p1C;
   target_average_p2 = targets_avg_TOPO_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe495b:
   target_average = targets_avg_TOPO_p20;
   target_average_p2 = targets_avg_TOPO_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe497b:
   goto override_jmp_e000_486b_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_486b_case_5:
 return;
/* ==== E4982 E38E:10A2 set_targets_COMPO */
void set_targets_COMPO(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)0x10e5;
 iVar4 = 9;
 do {
  if (iVar4 == 0) break;
  iVar4 = iVar4 + -1;
  puVar1 = puVar5;
  puVar5 = puVar5 + 1;
  bVar6 = (uVar2 & 0xf0) == *puVar1; } while (!bVar6);
 if (bVar6) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)puVar5[8]) {
  case 0xe49e9:
   target_peak_to_peak = targets_pp_COMPO;
   target_peak_to_peak_p2 = targets_pp_COMPO_p2;
   report_target_contrast = levels_contrast_pA;
   break;
  case 0xe4a03:
   target_peak_to_peak = targets_pp_COMPO_p4;
   target_peak_to_peak_p2 = targets_pp_COMPO_p6;
   report_target_contrast = levels_contrast_pC;
   break;
  case 0xe4a1d:
   target_peak_to_peak = targets_pp_COMPO_p8;
   target_peak_to_peak_p2 = targets_pp_COMPO_pA;
   report_target_contrast = levels_contrast_pE;
   break;
  case 0xe4a37:
   target_peak_to_peak = targets_pp_COMPO_pC;
   target_peak_to_peak_p2 = targets_pp_COMPO_pE;
   report_target_contrast = levels_contrast_p10;
   break;
  case 0xe4a50:
   target_peak_to_peak = targets_pp_COMPO_p10;
   target_peak_to_peak_p2 = targets_pp_COMPO_p12;
   report_target_contrast = levels_contrast_p12;
   break;
  case 0xe4a69:
   target_peak_to_peak = targets_pp_COMPO_p14;
   target_peak_to_peak_p2 = targets_pp_COMPO_p16;
   report_target_contrast = levels_contrast_p14;
   break;
  case 0xe4a82:
   target_peak_to_peak = targets_pp_COMPO_p18;
   target_peak_to_peak_p2 = targets_pp_COMPO_p1A;
   report_target_contrast = levels_contrast_p16;
   break;
  case 0xe4a9b:
   target_peak_to_peak = targets_pp_COMPO_p1C;
   target_peak_to_peak_p2 = targets_pp_COMPO_p1E;
   report_target_contrast = levels_contrast_p18;
   break;
  case 0xe4ab4:
   target_peak_to_peak = targets_pp_COMPO_p20;
   target_peak_to_peak_p2 = targets_pp_COMPO_p22;
   report_target_contrast = levels_contrast_p1A; }
  report_target_contrast_p2 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x1206)) {
  case 0xe4b06:
   target_average = targets_avg_COMPO;
   target_average_p2 = targets_avg_COMPO_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe4b20:
   target_average = targets_avg_COMPO_p4;
   target_average_p2 = targets_avg_COMPO_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe4b3a:
   target_average = targets_avg_COMPO_p8;
   target_average_p2 = targets_avg_COMPO_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe4b54:
   target_average = targets_avg_COMPO_pC;
   target_average_p2 = targets_avg_COMPO_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe4b6d:
   target_average = targets_avg_COMPO_p10;
   target_average_p2 = targets_avg_COMPO_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe4b86:
   target_average = targets_avg_COMPO_p14;
   target_average_p2 = targets_avg_COMPO_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe4b9f:
   target_average = targets_avg_COMPO_p18;
   target_average_p2 = targets_avg_COMPO_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe4bb8:
   target_average = targets_avg_COMPO_p1C;
   target_average_p2 = targets_avg_COMPO_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe4bd1:
   target_average = targets_avg_COMPO_p20;
   target_average_p2 = targets_avg_COMPO_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe4bf1:
   goto override_jmp_e000_4ae1_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_4ae1_case_5:
 return;
/* ==== E4BF8 E38E:1318 set_targets_other */
void set_targets_other(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)0x1358;
 iVar4 = 9;
 do {
  if (iVar4 == 0) break;
  iVar4 = iVar4 + -1;
  puVar1 = puVar5;
  puVar5 = puVar5 + 1;
  bVar6 = (uVar2 & 0xf0) == *puVar1; } while (!bVar6);
 if (bVar6) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)puVar5[8]) {
  case 0xe4c5c:
   target_peak_to_peak = targets_pp_COMPO;
   target_peak_to_peak_p2 = targets_pp_COMPO_p2;
   break;
  case 0xe4c65:
   target_peak_to_peak = targets_pp_COMPO_p4;
   target_peak_to_peak_p2 = targets_pp_COMPO_p6;
   break;
  case 0xe4c6e:
   target_peak_to_peak = targets_pp_COMPO_p8;
   target_peak_to_peak_p2 = targets_pp_COMPO_pA;
   break;
  case 0xe4c77:
   target_peak_to_peak = targets_pp_COMPO_pC;
   target_peak_to_peak_p2 = targets_pp_COMPO_pE;
   break;
  case 0xe4c80:
   target_peak_to_peak = targets_pp_COMPO_p10;
   target_peak_to_peak_p2 = targets_pp_COMPO_p12;
   break;
  case 0xe4c89:
   target_peak_to_peak = targets_pp_COMPO_p14;
   target_peak_to_peak_p2 = targets_pp_COMPO_p16;
   break;
  case 0xe4c92:
   target_peak_to_peak = targets_pp_COMPO_p18;
   target_peak_to_peak_p2 = targets_pp_COMPO_p1A;
   break;
  case 0xe4c9b:
   target_peak_to_peak = targets_pp_COMPO_p1C;
   target_peak_to_peak_p2 = targets_pp_COMPO_p1E;
   break;
  case 0xe4ca4:
   target_peak_to_peak = targets_pp_COMPO_p20;
   target_peak_to_peak_p2 = targets_pp_COMPO_p22; } }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x13e4)) {
  case 0xe4ce4:
   target_average = targets_avg_COMPO;
   target_average_p2 = targets_avg_COMPO_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe4cfe:
   target_average = targets_avg_COMPO_p4;
   target_average_p2 = targets_avg_COMPO_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe4d18:
   target_average = targets_avg_COMPO_p8;
   target_average_p2 = targets_avg_COMPO_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe4d32:
   target_average = targets_avg_COMPO_pC;
   target_average_p2 = targets_avg_COMPO_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe4d4b:
   target_average = targets_avg_COMPO_p10;
   target_average_p2 = targets_avg_COMPO_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe4d64:
   target_average = targets_avg_COMPO_p14;
   target_average_p2 = targets_avg_COMPO_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe4d7d:
   target_average = targets_avg_COMPO_p18;
   target_average_p2 = targets_avg_COMPO_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe4d96:
   target_average = targets_avg_COMPO_p1C;
   target_average_p2 = targets_avg_COMPO_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe4daf:
   target_average = targets_avg_COMPO_p20;
   target_average_p2 = targets_avg_COMPO_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe4dcf:
   goto override_jmp_e000_4cbf_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_4cbf_case_5:
 return;
/* ==== E4DD6 E38E:14F6 set_targets */
void set_targets(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x151c)) {
  case 0xe4e2e:
   set_targets_PMT2();
   return;
  case 0xe4e37:
   set_targets_TOPO();
   return;
  case 0xe4e40:
   set_targets_COMPO();
   return;
  case 0xe4e49:
   set_targets_other();
   return; } }
 set_targets_SEI();
 return;
/* ==== E4E5C E38E:157C send_contrast_brightness */
void send_contrast_brightness(void)
 
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_contrast();
  local_3 = send_2_words(0,(char)uVar1); }
 sent_contrast = get_contrast();
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_brightness();
  local_3 = send_2_words(0,(char)uVar1); }
 return;
/* ==== E4EB6 E38E:15D6 send_COMPO_brightness */
void send_COMPO_brightness(void)
 
 local_3 = -1;
 uVar1 = get_rx_5C_polarity();
 local_8 = get_COMPO_brightness();
 if (uVar1 == 2) {
  local_8 = ~local_8 & 0xfff; }
 while (local_3 != '\0') {
  local_3 = send_2_words(0,(char)local_8); }
 sent_COMPO_brightness = local_8;
 return;
/* ==== E4F16 E38E:1636 send_BEI_gain */
void send_BEI_gain(void)
 
 local_3 = -1;
 bVar1 = get_BEI_gain_relays();
 iVar2 = (int)(u16 *)&bias_coarse_now + (bVar1 & 0xf);
 while (local_3 != '\0') {
  local_3 = send_1_word((char)iVar2); }
 sent_BEI_gain = iVar2;
 return;
/* ==== E4F58 E38E:1678 average_level */
void average_level(uint *param_1,undefined2 param_2,int param_3,undefined *param_4)
 
 local_6 = 0;
 local_4 = 0;
 for (local_8 = 0; (int)local_8 < param_3; local_8 = local_8 + 1) {
  bVar1 = CARRY2(local_6,(uint)*(byte *)(local_8 | 0x8000));
  local_6 = local_6 + *(byte *)(local_8 | 0x8000);
  local_4 = local_4 + bVar1; }
 average_parts = local_6;
 average_parts_p2 = local_4;
 average_parts_p4 = (*(code *)param_4)(0xe38e);
 *param_1 = average_parts;
 param_1[1] = average_parts_p2;
 param_1[2] = average_parts_p4;
 return;
/* ==== E4FD1 E38E:16F1 mean_distance_from_zero */
void mean_distance_from_zero(uint *param_1,undefined2 param_2,int param_3,undefined *param_4)
 
 local_6 = 0;
 local_4 = 0;
 get_video_zero();
 for (local_8 = 0; (int)local_8 < param_3; local_8 = local_8 + 1) {
  local_9 = *(byte *)(local_8 | 0x8000);
  if (local_9 < 0x80) {
   local_9 = -local_9; }
  bVar1 = CARRY2(local_6,(uint)(byte)(local_9 + 0x80));
  local_6 = local_6 + (byte)(local_9 + 0x80);
  local_4 = local_4 + bVar1; }
 distance_parts = local_6;
 distance_parts_p2 = local_4;
 distance_parts_p4 = (*(code *)param_4)(0xeddd);
 *param_1 = distance_parts;
 param_1[1] = distance_parts_p2;
 param_1[2] = distance_parts_p4;
 return;
/* ==== E5062 E38E:1782 mean_peak_to_peak */
void __cdecl16far
mean_peak_to_peak(uint *param_1,u16 param_2,int param_3,int param_4,undefined *param_5)
 
 local_6 = 0;
 local_4 = 0;
 local_8 = 0;
 local_a = 0;
 while (local_e = 0, local_f = 0xff, (int)local_8 < param_3) {
  for (local_c = 0; local_c < param_4; local_c = local_c + 1) {
   bVar1 = *(byte *)(local_8 | 0x8000);
   if (local_e <= bVar1) {
    local_e = bVar1; }
   if (bVar1 <= local_f) {
    local_f = bVar1; }
   local_8 = local_8 + 1; }
  *(int *)(local_a * 4 + 0x2fb6) = (uint)local_e - (uint)local_f;
  *(int *)(local_a * 4 + 0x2fb8) = (int)((uint)local_e - (uint)local_f) >> 0xf;
  local_a = local_a + 1; }
 for (local_8 = 0; (int)local_8 < local_a; local_8 = local_8 + 1) {
  uVar2 = *(uint *)(local_8 * 4 + 0x2fb6);
  bVar3 = CARRY2(local_6,uVar2);
  local_6 = local_6 + uVar2;
  local_4 = local_4 + *(int *)(local_8 * 4 + 0x2fb8) + (uint)bVar3; }
 swing_parts = local_6;
 swing_parts_p2 = local_4;
 swing_parts_p4 = (*(code *)param_5)(0xe38e);
 *param_1 = swing_parts;
 param_1[1] = swing_parts_p2;
 param_1[2] = swing_parts_p4;
 return;
/* ==== E515E E38E:187E peak_to_peak_while_sampling (no caller found) */
void __cdecl16far
peak_to_peak_while_sampling(uint *param_1,u16 param_2,int param_3,int param_4,undefined *param_5)
 
 uVar4 = 0xe38e;
 local_6 = 0;
 local_4 = 0;
 local_8 = 0;
 local_a = 0;
 do {
  local_11 = 0;
  local_12 = 0xff;
  if (param_3 <= (int)local_8) {
   for (local_8 = 0; (int)local_8 < local_a; local_8 = local_8 + 1) {
    uVar2 = *(uint *)(local_8 * 4 + 0x2fb6);
    bVar5 = CARRY2(local_6,uVar2);
    local_6 = local_6 + uVar2;
    local_4 = local_4 + *(int *)(local_8 * 4 + 0x2fb8) + (uint)bVar5; }
   swing_parts_p6 = local_6;
   swing_parts_p8 = local_4;
   swing_parts_pA = (*(code *)param_5)(uVar4);
   *param_1 = swing_parts_p6;
   param_1[1] = swing_parts_p8;
   param_1[2] = swing_parts_pA;
   return; }
  for (local_c = 0; local_c < param_4; local_c = local_c + 1) {
   uVar2 = in(2);
   if ((int)local_8 < (int)((uVar2 & 0xfff) * 2)) {
LAB_e000_51c1:
    bVar1 = *(byte *)(local_8 | 0x8000);
    if (bVar1 < local_11) {
     if (bVar1 < local_12) {
      local_12 = bVar1; } }
    else {
     local_11 = bVar1; }
    local_8 = local_8 + 1; }
   else {
    uVar4 = 0xe073;
    iVar3 = sampling_done();
    if (iVar3 != 0) goto LAB_e000_51c1; } }
  *(int *)(local_a * 4 + 0x2fb6) = (uint)local_11 - (uint)local_12;
  *(int *)(local_a * 4 + 0x2fb8) = (int)((uint)local_11 - (uint)local_12) >> 0xf;
  local_a = local_a + 1; } while( true );
/* ==== E527C E38E:199C sort_samples (no caller found) */
void near sort_samples(undefined4 param_1,int param_2)
 
 iVar6 = param_2;
 do {
  iVar6 = iVar6 / 2;
  if (iVar6 < 1) {
   return; }
  for (local_6 = iVar6; local_6 < param_2; local_6 = local_6 + 1) {
   for (local_8 = local_6 - iVar6; -1 < local_8; local_8 = local_8 - iVar6) {
    uVar12 = (u16)((ulong)param_1 >> 0x10);
    iVar9 = (int)param_1;
    puVar10 = (uint *)(iVar9 + local_8 * 6);
    uVar4 = puVar10[1];
    puVar11 = (uint *)(iVar9 + (local_8 + iVar6) * 6);
    uVar5 = puVar11[1];
    if ((uVar4 <= uVar5) && ((uVar4 != uVar5 || (*puVar10 <= *puVar11)))) break;
    puVar7 = (u16 *)(iVar9 + local_8 * 6);
    uVar1 = *puVar7;
    uVar2 = puVar7[1];
    puVar7 = (u16 *)(iVar9 + (local_8 + iVar6) * 6);
    uVar3 = puVar7[1];
    puVar8 = (u16 *)(iVar9 + local_8 * 6);
    *puVar8 = *puVar7;
    puVar8[1] = uVar3;
    puVar7 = (u16 *)(iVar9 + (local_8 + iVar6) * 6);
    *puVar7 = uVar1;
    puVar7[1] = uVar2;
    uVar1 = *(u16 *)(iVar9 + local_8 * 6 + 4);
    *(u16 *)(local_8 * 6 + iVar9 + 4) =
      *(u16 *)(iVar9 + (local_8 + iVar6) * 6 + 4);
    *(u16 *)(iVar9 + (local_8 + iVar6) * 6 + 4) = uVar1; } } } while( true );
/* ==== E53CA E38E:1AEA step_brightness_down_to_target */
int near step_brightness_down_to_target(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 scan_auto_DC();
 local_4 = param_1;
 set_brightness_by_signal(param_1);
 delay_1000(2);
 do {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   uVar2 = local_4 - param_3;
   goto LAB_e000_5528; }
  set_brightness_by_signal(local_4);
  average_level((uint *)&acb_work,0x40,param_4,(undefined *)0x586);
  iVar1 = get_brightness();
  acb_work_p4 = iVar1 - param_3;
  if ((acb_work_p2 == 0) && (acb_work < param_4)) {
   acb_work = 0;
   acb_work_p2 = 0; }
  else {
   long_divide_assign(); }
  iVar1 = get_curve_pass();
  uVar2 = acb_work_p2;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x1bb6) = acb_work;
   *(uint *)(local_6 * 4 + 0x1bb8) = uVar2; }
  else {
   iVar1 = get_curve_pass();
   uVar2 = acb_work_p2;
   if (iVar1 == 1) {
    *(uint *)((undefined *)&curve_brightness_2 + local_6 * 4) = acb_work;
    *(uint *)((undefined *)&curve_brightness_2_p2 + local_6 * 4) = uVar2; }
   else {
    iVar1 = get_curve_pass();
    uVar2 = acb_work_p2;
    if (iVar1 == 2) {
     *(uint *)((undefined *)&curve_brightness_3 + local_6 * 4) = acb_work;
     *(uint *)((undefined *)&curve_brightness_3_p2 + local_6 * 4) = uVar2; } } }
  local_6 = local_6 + 1; } while ((target_average_p2 < acb_work_p2) ||
     ((acb_work_p2 == target_average_p2 && (target_average < acb_work))));
 set_brightness_by_signal(acb_work_p4);
 uVar2 = acb_work_p4;
LAB_e000_5528:
 keep_result(uVar2,0,acb_work,acb_work_p2);
 return local_6;
/* ==== E553A E38E:1C5A bisect_brightness_BEI */
undefined2 near bisect_brightness_BEI(uint param_1,int param_2,uint param_3)
 
 local_10 = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_brightness_by_signal(param_1 + local_6 >> 1);
 delay_1000(2);
 while ((local_4 <= local_6 && (local_10 < 0x14))) {
  uVar1 = local_4 + local_6 >> 1;
  set_brightness_by_signal(uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&acb_work_p6,0x40,param_3,(undefined *)0x586);
  if ((acb_work_p8 == 0) && (acb_work_p6 < param_3)) {
   acb_work_p6 = param_3;
   acb_work_p8 = 0; }
  iVar2 = get_curve_pass();
  if (iVar2 == 0) {
   uVar4 = acb_work_p8;
   uVar3 = long_divide_unsigned(param_3,0);
   *(uint *)(local_10 * 4 + 0x1bb6) = uVar3;
   *(uint *)(local_10 * 4 + 0x1bb8) = uVar4; }
  else {
   iVar2 = get_curve_pass();
   if (iVar2 == 1) {
    uVar4 = acb_work_p8;
    uVar3 = long_divide_unsigned(param_3,0);
    *(uint *)((undefined *)&curve_brightness_2 + local_10 * 4) = uVar3;
    *(uint *)((undefined *)&curve_brightness_2_p2 + local_10 * 4) = uVar4; }
   else {
    iVar2 = get_curve_pass();
    if (iVar2 == 2) {
     uVar4 = acb_work_p8;
     uVar3 = long_divide_unsigned(param_3,0);
     *(uint *)((undefined *)&curve_brightness_3 + local_10 * 4) = uVar3;
     *(uint *)((undefined *)&curve_brightness_3_p2 + local_10 * 4) = uVar4; } } }
  local_10 = local_10 + 1;
  uVar4 = acb_work_p8;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = acb_work_p8;
   uVar3 = long_divide_unsigned(param_3,0);
   if ((uVar4 < target_average_p2) || ((uVar4 == target_average_p2 && (uVar3 <= target_average))))
   goto LAB_e000_573e;
   local_4 = uVar1 + 1;
   uVar1 = acb_work_p8;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = acb_work_p8;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 3)) goto LAB_e000_573e; }
 if (0x13 < local_10) {
  return C11((char)(local_4 >> 8),0xff); }
LAB_e000_573e:
 uVar1 = acb_work_p8;
 uVar4 = long_divide_unsigned(param_3,0);
 keep_result(acb_work_pA,0,uVar4,uVar1);
 return C11(xo_AH,(u8)local_10);
/* ==== E576C E38E:1E8C step_BEI_gain_5 */
int near step_BEI_gain_5(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 scan_auto_AC();
 set_BEI_gain_relays(5);
 BEI_gain_total = param_1;
 local_4 = param_1;
 set_gain(param_1);
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  BEI_gain_total = BEI_gain_total + param_3;
  if (param_2 < local_4) break;
  set_gain(local_4);
  mean_peak_to_peak((uint *)&acb_work_pC,0x40,param_4,0x20,(undefined *)0x4fe);
  iVar1 = get_contrast();
  acb_work_p10 = iVar1 - param_3;
  if ((acb_work_pE == 0) && (acb_work_pC < param_4 >> 5)) {
   acb_work_pC = 0;
   acb_work_pE = 0; }
  else {
   long_divide_assign(); }
  iVar1 = get_curve_pass();
  uVar2 = acb_work_pE;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = acb_work_pC;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar2; }
  else {
   *(uint *)((undefined *)&curve_contrast_2 + local_6 * 4) = acb_work_pC;
   *(uint *)((undefined *)&curve_contrast_2_p2 + local_6 * 4) = uVar2; }
  local_6 = local_6 + 1;
  if ((target_peak_to_peak_p2 <= acb_work_pE) &&
   ((acb_work_pE != target_peak_to_peak_p2 || (target_peak_to_peak <= acb_work_pC)))) {
   set_gain(acb_work_p10);
   uVar2 = acb_work_p10;
LAB_e000_58cc:
   keep_result(uVar2,0,acb_work_pC,acb_work_pE);
   BEI_gain_total = BEI_gain_total - param_3;
   return local_6; } }
 local_6 = -1;
 set_gain(local_4 - param_3);
 uVar2 = local_4 - param_3;
 goto LAB_e000_58cc;
/* ==== E58E5 E38E:2005 step_BEI_gain_1_3 */
int near step_BEI_gain_1_3(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 bVar1 = false;
 set_BEI_gain_relays(1);
 local_4 = param_1;
 BEI_gain_total = param_1 + 0xc00;
 set_gain(param_1);
 delay_1000(2);
 do {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  BEI_gain_total = BEI_gain_total + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   set_gain(local_4 - param_3);
   uVar3 = local_4 - param_3;
   goto LAB_e000_5a68; }
  if ((0x7ff < local_4) && (!bVar1)) {
   set_BEI_gain_relays(3);
   bVar1 = true; }
  set_gain(local_4);
  mean_peak_to_peak((uint *)&acb_work_p12,0x40,param_4,0x20,(undefined *)0x4fe);
  iVar2 = get_contrast();
  acb_work_p16 = iVar2 - param_3;
  if ((acb_work_p14 == 0) && (acb_work_p12 < param_4 >> 5)) {
   acb_work_p12 = 0;
   acb_work_p14 = 0; }
  else {
   long_divide_assign(); }
  iVar2 = get_curve_pass();
  uVar3 = acb_work_p14;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = acb_work_p12;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar3; }
  else {
   *(uint *)((undefined *)&curve_contrast_2 + local_6 * 4) = acb_work_p12;
   *(uint *)((undefined *)&curve_contrast_2_p2 + local_6 * 4) = uVar3; }
  local_6 = local_6 + 1; } while ((acb_work_p14 < target_peak_to_peak_p2) ||
     ((acb_work_p14 == target_peak_to_peak_p2 && (acb_work_p12 < target_peak_to_peak))));
 set_gain(acb_work_p16);
 uVar3 = acb_work_p16;
LAB_e000_5a68:
 keep_result(uVar3,0,acb_work_p12,acb_work_p14);
 BEI_gain_total = BEI_gain_total - param_3;
 return local_6;
/* ==== E5A81 E38E:21A1 step_BEI_gain_5_long */
int near step_BEI_gain_5_long(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 scan_auto_AC();
 set_BEI_gain_relays(5);
 BEI_gain_total = param_1;
 local_4 = param_1;
 set_gain(param_1);
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  BEI_gain_total = BEI_gain_total + param_3;
  if (param_2 < local_4) break;
  set_gain(local_4);
  mean_peak_to_peak((uint *)&acb_work_p18,0x40,param_4,0x40,(undefined *)0x4fe);
  iVar1 = get_contrast();
  acb_work_p1C = iVar1 - param_3;
  if ((acb_work_p1A == 0) && (acb_work_p18 < param_4 >> 6)) {
   acb_work_p18 = 0;
   acb_work_p1A = 0; }
  else {
   long_divide_assign(); }
  iVar1 = get_curve_pass();
  uVar2 = acb_work_p1A;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = acb_work_p18;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar2; }
  else {
   *(uint *)((undefined *)&curve_contrast_2 + local_6 * 4) = acb_work_p18;
   *(uint *)((undefined *)&curve_contrast_2_p2 + local_6 * 4) = uVar2; }
  local_6 = local_6 + 1;
  if ((target_peak_to_peak_p2 <= acb_work_p1A) &&
   ((acb_work_p1A != target_peak_to_peak_p2 || (target_peak_to_peak <= acb_work_p18)))) {
   set_gain(acb_work_p1C);
   uVar2 = acb_work_p1C;
LAB_e000_5be1:
   keep_result(uVar2,0,acb_work_p18,acb_work_p1A);
   BEI_gain_total = BEI_gain_total - param_3;
   return local_6; } }
 local_6 = -1;
 set_gain(local_4 - param_3);
 uVar2 = local_4 - param_3;
 goto LAB_e000_5be1;
/* ==== E5BFA E38E:231A step_BEI_gain_1_3_long */
int near step_BEI_gain_1_3_long(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 bVar1 = false;
 set_BEI_gain_relays(1);
 local_4 = param_1;
 BEI_gain_total = param_1 + 0xc00;
 set_gain(param_1);
 delay_1000(2);
 do {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  BEI_gain_total = BEI_gain_total + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   set_gain(local_4 - param_3);
   uVar3 = local_4 - param_3;
   goto LAB_e000_5d7d; }
  if ((0x7ff < local_4) && (!bVar1)) {
   set_BEI_gain_relays(3);
   bVar1 = true; }
  set_gain(local_4);
  mean_peak_to_peak((uint *)&acb_work_p1E,0x40,param_4,0x40,(undefined *)0x4fe);
  iVar2 = get_contrast();
  acb_work_p22 = iVar2 - param_3;
  if ((acb_work_p20 == 0) && (acb_work_p1E < param_4 >> 6)) {
   acb_work_p1E = 0;
   acb_work_p20 = 0; }
  else {
   long_divide_assign(); }
  iVar2 = get_curve_pass();
  uVar3 = acb_work_p20;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = acb_work_p1E;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar3; }
  else {
   *(uint *)((undefined *)&curve_contrast_2 + local_6 * 4) = acb_work_p1E;
   *(uint *)((undefined *)&curve_contrast_2_p2 + local_6 * 4) = uVar3; }
  local_6 = local_6 + 1; } while ((acb_work_p20 < target_peak_to_peak_p2) ||
     ((acb_work_p20 == target_peak_to_peak_p2 && (acb_work_p1E < target_peak_to_peak))));
 set_gain(acb_work_p22);
 uVar3 = acb_work_p22;
LAB_e000_5d7d:
 keep_result(uVar3,0,acb_work_p1E,acb_work_p20);
 BEI_gain_total = BEI_gain_total - param_3;
 return local_6;
/* ==== E5D96 E38E:24B6 get_BEI_gain_total (no caller found) */
undefined2 get_BEI_gain_total(void)
 return BEI_gain_total;
/* ==== E5DA5 E38E:24C5 step_contrast_to_average */
undefined2 near step_contrast_to_average(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 local_4 = param_1;
 set_contrast_PMT(param_1);
 delay_1000(3);
 do {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  set_contrast_PMT(local_4);
  if (param_2 < local_4) {
   local_6 = 0xffff;
   local_4 = local_4 - param_3;
   goto LAB_e000_5e76; }
  average_level((uint *)&acb_work_p24,0x40,param_4,(undefined *)0x4fe);
  if ((acb_work_p26 == 0) && (acb_work_p24 < param_4)) {
   acb_work_p24 = 0;
   acb_work_p26 = 0; }
  else {
   long_divide_assign(); }
  iVar1 = get_contrast();
  acb_work_p28 = iVar1 - param_3; } while ((target_average_p2 < acb_work_p26) ||
     ((acb_work_p26 == target_average_p2 && (target_average < acb_work_p24))));
 local_4 = acb_work_p28;
LAB_e000_5e76:
 set_contrast_PMT(local_4);
 return local_6;
/* ==== E5E86 E38E:25A6 bisect_contrast (no caller found) */
undefined2 near bisect_contrast(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_contrast_PMT(param_1 + local_6 >> 1);
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_c)) {
   if (local_c < 0x14) {
    uVar1 = acb_work_p2C;
    uVar4 = long_divide_unsigned(param_3,0);
    keep_result(acb_work_p2E,0,uVar4,uVar1);
    return C11(xo_AH,(u8)local_c); }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  set_contrast_PMT(uVar1);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&acb_work_p2A,0x40,param_3,(undefined *)0x4fe);
  if ((acb_work_p2C == 0) && (acb_work_p2A < param_3)) {
   acb_work_p2A = param_3;
   acb_work_p2C = 0; }
  uVar4 = acb_work_p2C;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = acb_work_p2C;
   uVar3 = long_divide_unsigned(param_3,0);
   if (uVar4 < target_average_p2) {
    return 1; }
   if ((uVar4 == target_average_p2) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = acb_work_p2C;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = acb_work_p2C;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 3)) {
   return 1; }
  local_c = local_c + 1; } while( true );
/* ==== E6037 E38E:2757 step_brightness */
int near step_brightness(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 local_4 = param_1;
 set_brightness(param_1);
 delay_1000(2);
 do {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 < local_4) {
   set_brightness(local_4 - param_3);
   local_6 = -1;
   uVar2 = local_4 - param_3;
   goto LAB_e000_619e; }
  set_brightness(local_4);
  average_level((uint *)&acb_work_p30,0x40,param_4,(undefined *)0x586);
  iVar1 = get_brightness();
  acb_work_p34 = iVar1 - param_3;
  if ((acb_work_p32 == 0) && (acb_work_p30 < param_4)) {
   acb_work_p30 = 0;
   acb_work_p32 = 0; }
  else {
   long_divide_assign(); }
  iVar1 = get_curve_pass();
  uVar2 = acb_work_p32;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x1bb6) = acb_work_p30;
   *(uint *)(local_6 * 4 + 0x1bb8) = uVar2; }
  else {
   iVar1 = get_curve_pass();
   uVar2 = acb_work_p32;
   if (iVar1 == 1) {
    *(uint *)((undefined *)&curve_brightness_2 + local_6 * 4) = acb_work_p30;
    *(uint *)((undefined *)&curve_brightness_2_p2 + local_6 * 4) = uVar2; }
   else {
    iVar1 = get_curve_pass();
    uVar2 = acb_work_p32;
    if (iVar1 == 2) {
     *(uint *)((undefined *)&curve_brightness_3 + local_6 * 4) = acb_work_p30;
     *(uint *)((undefined *)&curve_brightness_3_p2 + local_6 * 4) = uVar2; } } }
  local_6 = local_6 + 1; } while ((target_average_p2 < acb_work_p32) ||
     ((acb_work_p32 == target_average_p2 && (target_average < acb_work_p30))));
 set_brightness(acb_work_p34);
 uVar2 = acb_work_p34;
LAB_e000_619e:
 keep_result(uVar2,0,acb_work_p30,acb_work_p32);
 return local_6;
/* ==== E61B0 E38E:28D0 bisect_brightness */
uint bisect_brightness(uint param_1,int param_2,uint param_3)
 
 local_10 = 0;
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_brightness(param_1 + local_6 >> 1);
 delay_1000(2);
 while ((local_4 <= local_6 && (local_10 < 0x14))) {
  uVar1 = local_4 + local_6 >> 1;
  set_brightness(uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&acb_work_p36,0x40,param_3,(undefined *)0x586);
  if ((acb_work_p38 == 0) && (acb_work_p36 < param_3)) {
   acb_work_p36 = param_3;
   acb_work_p38 = 0; }
  iVar2 = get_curve_pass();
  if (iVar2 == 0) {
   uVar4 = acb_work_p38;
   uVar3 = long_divide_unsigned(param_3,0);
   *(uint *)(local_10 * 4 + 0x1bb6) = uVar3;
   *(uint *)(local_10 * 4 + 0x1bb8) = uVar4; }
  else {
   iVar2 = get_curve_pass();
   if (iVar2 == 1) {
    uVar4 = acb_work_p38;
    uVar3 = long_divide_unsigned(param_3,0);
    *(uint *)((undefined *)&curve_brightness_2 + local_10 * 4) = uVar3;
    *(uint *)((undefined *)&curve_brightness_2_p2 + local_10 * 4) = uVar4; }
   else {
    iVar2 = get_curve_pass();
    if (iVar2 == 2) {
     uVar4 = acb_work_p38;
     uVar3 = long_divide_unsigned(param_3,0);
     *(uint *)((undefined *)&curve_brightness_3 + local_10 * 4) = uVar3;
     *(uint *)((undefined *)&curve_brightness_3_p2 + local_10 * 4) = uVar4; } } }
  local_10 = local_10 + 1;
  uVar4 = acb_work_p38;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = acb_work_p38;
   uVar3 = long_divide_unsigned(param_3,0);
   if ((uVar4 < target_average_p2) || ((uVar4 == target_average_p2 && (uVar3 <= target_average))))
   goto LAB_e000_63b1;
   local_4 = uVar1 + 1;
   uVar1 = acb_work_p38;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = acb_work_p38;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 3)) goto LAB_e000_63b1; }
 if (0x13 < local_10) {
  return 0xffff; }
LAB_e000_63b1:
 uVar1 = acb_work_p38;
 uVar4 = long_divide_unsigned(param_3,0);
 keep_result(acb_work_p3A,0,uVar4,uVar1);
 return local_10;
/* ==== E63DF E38E:2AFF step_contrast_to_peak */
int step_contrast_to_peak(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 uVar1 = get_signal();
 if ((uVar1 == 0xc) || (uVar1 = get_signal(), uVar1 == 0x17)) {
  local_8 = 1;
  iVar2 = 4;
  do {
   bVar3 = (int)target_peak_to_peak < 0;
   target_peak_to_peak = target_peak_to_peak << 1;
   target_peak_to_peak_p2 = target_peak_to_peak_p2 << 1 | (uint)bVar3;
   iVar2 = iVar2 + -1; } while (iVar2 != 0); }
 else {
  local_8 = param_4 >> 5; }
 scan_auto_AC();
 local_4 = param_1;
 set_contrast_PMT(param_1);
 delay_1000(3);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  set_contrast_PMT(local_4);
  if (param_2 < local_4) break;
  mean_peak_to_peak((uint *)&acb_work_p3C,0x40,param_4,0x20,(undefined *)0x4fe);
  iVar2 = get_contrast();
  acb_work_p40 = iVar2 - param_3;
  if ((acb_work_p3E == 0) && (acb_work_p3C < local_8)) {
   acb_work_p3C = 1;
   acb_work_p3E = 0; }
  else {
   long_divide_assign(); }
  iVar2 = get_curve_pass();
  uVar1 = acb_work_p3E;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = acb_work_p3C;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar1; }
  else {
   *(uint *)((undefined *)&curve_contrast_2 + local_6 * 4) = acb_work_p3C;
   *(uint *)((undefined *)&curve_contrast_2_p2 + local_6 * 4) = uVar1; }
  local_6 = local_6 + 1;
  if ((target_peak_to_peak_p2 <= acb_work_p3E) &&
   ((acb_work_p3E != target_peak_to_peak_p2 || (target_peak_to_peak <= acb_work_p3C)))) {
   set_contrast_PMT(acb_work_p40);
   uVar1 = acb_work_p40;
LAB_e000_6560:
   keep_result(uVar1,0,acb_work_p3C,acb_work_p3E);
   uVar1 = get_signal();
   if ((uVar1 == 0xc) || (uVar1 = get_signal(), uVar1 == 0x17)) {
    iVar2 = 4;
    do {
     uVar1 = target_peak_to_peak_p2 & 1;
     target_peak_to_peak_p2 = target_peak_to_peak_p2 >> 1;
     target_peak_to_peak = (uint)(CONCAT12(uVar1 != 0,target_peak_to_peak) >> 1);
     iVar2 = iVar2 + -1; } while (iVar2 != 0); }
   return local_6; } }
 local_6 = -1;
 set_contrast_PMT(local_4 - param_3);
 uVar1 = local_4 - param_3;
 goto LAB_e000_6560;
/* ==== E659D E38E:2CBD step_contrast_wide */
int step_contrast_wide(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_8 = 0;
 scan_auto_AC();
 local_4 = param_1;
 set_contrast_PMT(param_1);
 delay_1000(3);
 while( true ) {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  set_contrast_PMT(local_4);
  if (param_2 < local_4) break;
  mean_peak_to_peak((uint *)&acb_work_p42,0x40,param_4,0x40,(undefined *)0x4fe);
  iVar1 = get_contrast();
  acb_work_p46 = iVar1 - param_3;
  if ((acb_work_p44 == 0) && (acb_work_p42 <= param_4 >> 6)) {
   acb_work_p42 = 1;
   acb_work_p44 = 0; }
  else {
   long_divide_assign(); }
  iVar1 = get_curve_pass();
  uVar2 = acb_work_p44;
  if (iVar1 == 0) {
   *(uint *)(local_8 * 4 + 0x13b6) = acb_work_p42;
   *(uint *)(local_8 * 4 + 0x13b8) = uVar2; }
  else {
   *(uint *)((undefined *)&curve_contrast_2 + local_8 * 4) = acb_work_p42;
   *(uint *)((undefined *)&curve_contrast_2_p2 + local_8 * 4) = uVar2; }
  local_8 = local_8 + 1;
  if ((target_peak_to_peak_p2 <= acb_work_p44) &&
   ((acb_work_p44 != target_peak_to_peak_p2 || (target_peak_to_peak <= acb_work_p42)))) {
   set_contrast_PMT(acb_work_p46);
   uVar2 = acb_work_p46;
LAB_e000_66ec:
   keep_result(uVar2,0,acb_work_p42,acb_work_p44);
   return local_8; } }
 local_8 = -1;
 set_contrast_PMT(local_4 - param_3);
 uVar2 = local_4 - param_3;
 goto LAB_e000_66ec;
/* ==== E66FE E38E:2E1E brightness_search_BEI */
void brightness_search_BEI(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 local_8 = 0xf00;
 local_4 = bisect_brightness_BEI(0x200,0xf00,0x200);
 local_4 = local_4 & 0xff;
 if (local_4 == 0xffff) {
  local_8 = 0xe00;
  local_4 = step_brightness_down_to_target(0x200,0xe00,0x10,0x200); }
 if (local_4 == 0xffff) {
  local_4 = (local_8 - 0x200U) / 0x10; }
 keep_contrast_curve(0x200,local_8,0x10,local_4,1);
 return;
/* ==== E67A3 E38E:2EC3 gain_search */
undefined2 gain_search(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_a = 0x100;
 local_c = 0xe00;
 local_6 = step_BEI_gain_5(0x100,0xe00,0x40,0x200);
 if (local_6 == 0xffff) {
  local_6 = step_BEI_gain_1_3(0x200,0xf80,0x40,0x200);
  if (local_6 == 0xffff) {
   local_7 = 0;
   local_a = 0xe00;
   local_c = 0x1d80; }
  else {
   if (local_6 != 1) {
    local_7 = 1;
    local_a = 0xe00;
    local_c = 0x1d80;
    goto LAB_e000_6890; }
   set_BEI_gain_relays(5);
   set_gain(0xdff);
   local_7 = 1;
   local_a = 0x100;
   local_c = 0xe00; }
  local_6 = (uint)(local_c - local_a) / 0x40; }
 else {
  local_7 = 1; }
LAB_e000_6890:
 keep_contrast_curve(local_a,local_c,0x40,local_6,0);
 return C11(xo_AH,local_7);
/* ==== E68AF E38E:2FCF gain_search_coarse */
undefined2 gain_search_coarse(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_a = 0x100;
 local_c = 0xe00;
 local_e = 0x40;
 iVar1 = step_BEI_gain_5_long(0x100,0xe00,0x40,0x200);
 if (iVar1 != -1) {
  local_7 = 1;
  goto LAB_e000_69a8; }
 local_6 = step_BEI_gain_1_3_long(0x200,0xf80,0x40,0x200);
 if (local_6 == 0xffff) {
  local_7 = 0;
  local_a = 0xe00;
  local_c = 0x1d80;
LAB_e000_6955:
  local_6 = (uint)(local_c - local_a) / 0x40; }
 else {
  if (local_6 == 1) {
   set_BEI_gain_relays(5);
   set_gain(0xdff);
   local_7 = 1;
   local_a = 0x100;
   local_c = 0xe00;
   goto LAB_e000_6955; }
  local_7 = 1;
  local_a = 0xe00;
  local_c = 0x1d80; }
 local_e = local_6;
LAB_e000_69a8:
 keep_contrast_curve(local_a,local_c,0x40,local_e,0);
 return C11(xo_AH,local_7);
/* ==== E69C1 E38E:30E1 gain_search_all */
void gain_search_all(void)
 
 uVar1 = gain_search();
 if ((char)uVar1 == '\0') {
  uVar1 = gain_search_coarse();
  if ((char)uVar1 == '\0') {
   set_gain(0x800); } }
 return;
/* ==== E69E7 E38E:3107 quick_contrast_DC */
void quick_contrast_DC(void)
 
 uVar1 = get_signal();
 if (uVar1 != 0xc) {
  uVar1 = get_signal();
  if (uVar1 != 0x17) {
   uVar1 = 0x680;
   goto LAB_e000_6a13; } }
 uVar1 = 0x578;
LAB_e000_6a13:
 set_brightness(uVar1);
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0);
 step_contrast_to_average(0x280,0xfff,0x10,0x100);
 return;
/* ==== E6A4B E38E:316B fine_brightness */
void fine_brightness(void)
 
 uVar1 = get_brightness();
 uVar2 = sub_min_0(uVar1,0x100);
 uVar1 = add_max_FFF(uVar1,0x100);
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 local_c = bisect_brightness(uVar2,uVar1,0x200);
 if (local_c == 0xffff) {
  local_c = step_brightness(uVar2,uVar1,0x10,0x200); }
 if (local_c == 0xffff) {
  local_c = (uVar1 - uVar2) / 0x10; }
 keep_contrast_curve(uVar2,uVar1,0x10,local_c,3);
 return;
/* ==== E6AFD E38E:321D fine_contrast */
void fine_contrast(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 uVar1 = get_contrast();
 uVar2 = sub_min_0(uVar1,0x100);
 uVar1 = add_max_FFF(uVar1,0x100);
 local_c = step_contrast_to_peak(uVar2,uVar1,0x10,0x200);
 if ((local_c == 0xffff) && (local_c = step_contrast_wide(uVar2,uVar1,0x10,0x200), local_c == 0xffff)) {
  local_c = quick_contrast_DC(); }
 if (local_c == 0xffff) {
  full_brightness();
  local_c = (uVar1 - uVar2) / 0x10; }
 keep_contrast_curve(uVar2,uVar1,0x10,local_c,2);
 return;
/* ==== E6BD0 E38E:32F0 full_brightness */
void full_brightness(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 local_e = bisect_brightness(0,0xfff,0x200);
 if (local_e == 0xffff) {
  local_e = step_brightness(0,0xfff,0x40,0x200); }
 if (local_e == 0xffff) {
  local_e = 0x3f; }
 keep_contrast_curve(0,0xfff,0x40,local_e,1);
 return;
/* ==== E6C6F E38E:338F brightness_first_guess_a (no caller found) */
void brightness_first_guess_a(void)
 
 scan_auto_DC();
 delay_1000(1);
 set_sample_clock(0,0x28);
 set_scan_pattern(0);
 local_a = step_brightness(0,0x800,0x20,0x100);
 if (local_a == -1) {
  local_a = 0x40; }
 keep_contrast_curve(0,0x800,0x20,local_a,1);
 return;
/* ==== E6CEF E38E:340F brightness_first_guess_b (no caller found) */
void brightness_first_guess_b(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 local_a = step_brightness(0x200,0xfff,0x10,0x200);
 if (local_a == -1) {
  local_a = 0xdf; }
 keep_contrast_curve(0x200,0xfff,0x10,local_a,1);
 return;
/* ==== E6D67 E38E:3487 fine_brightness_BEI */
void fine_brightness_BEI(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0);
 uVar1 = get_brightness();
 uVar2 = sub_min_0(uVar1,0x100);
 uVar1 = add_max_FFF(uVar1,0x100);
 local_c = bisect_brightness(uVar2,uVar1,0x100);
 if (local_c == 0xffff) {
  local_c = step_brightness(uVar2,uVar1,5,0x100); }
 if (local_c == 0xffff) {
  local_c = (uVar1 - uVar2) / 5; }
 iVar3 = get_curve_pass();
 if (iVar3 == 1) {
  uVar4 = 3; }
 else {
  iVar3 = get_curve_pass();
  if (iVar3 != 2) {
   return; }
  uVar4 = 4; }
 keep_contrast_curve(uVar2,uVar1,5,local_c,uVar4);
 return;
/* ==== E6E31 E38E:3551 brightness_first_guess_c (no caller found) */
void brightness_first_guess_c(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0);
 uVar1 = get_brightness();
 uVar2 = sub_min_0(uVar1,0x80);
 uVar1 = add_max_FFF(uVar1,0x100);
 local_c = step_brightness(uVar2,uVar1,5,0x100);
 if (local_c == 0xffff) {
  local_c = (uVar1 - uVar2) / 5; }
 iVar3 = get_curve_pass();
 if (iVar3 == 1) {
  uVar4 = 3; }
 else {
  iVar3 = get_curve_pass();
  if (iVar3 != 2) {
   return; }
  uVar4 = 4; }
 keep_contrast_curve(uVar2,uVar1,5,local_c,uVar4);
 return;
/* ==== E6EE1 E38E:3601 full_contrast */
void full_contrast(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_6 = step_contrast_to_peak(0x180,0xfff,0x40,0x200);
 if (local_6 == -1) {
  local_6 = step_contrast_wide(0x180,0xfff,0x40,0x200); }
 if (local_6 == -1) {
  local_6 = 0x39; }
 keep_contrast_curve(0x180,0xfff,0x40,local_6,0);
 return;
/* ==== E6F7F E38E:369F contrast_search_BEI */
int contrast_search_BEI(void)
 
 scan_auto_AC();
 delay_1000(1);
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_6 = -1;
 local_4 = 0x6a4;
 while ((1099 < local_4 && (local_6 == -1))) {
  set_brightness(local_4);
  local_6 = step_contrast_to_peak(0x600,0xe00,0x80,0x200);
  local_4 = local_4 - 0x32; }
 if (local_6 == -1) {
  iVar1 = 0x10; }
 else {
  iVar1 = local_6; }
 keep_contrast_curve(0x600,0xe00,0x80,iVar1,0);
 return local_6;
/* ==== E7033 E38E:3753 fine_contrast_BEI */
uint fine_contrast_BEI(void)
 
 scan_auto_AC();
 delay_1000(1);
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 uVar1 = get_contrast();
 uVar2 = sub_min_0(uVar1,0x100);
 local_c = add_max_FFF(uVar1,0x100);
 if (0xf00 < local_c) {
  local_c = 0xf00; }
 uVar1 = step_contrast_to_peak(uVar2,local_c,8,0x200);
 if (uVar1 == 0xffff) {
  uVar3 = (local_c - uVar2) / 8; }
 else {
  uVar3 = uVar1; }
 keep_contrast_curve(uVar2,local_c,8,uVar3,2);
 return uVar1;
/* ==== E70E7 E38E:3807 set_flag_unused_b (no caller found) */
void set_flag_unused_b(undefined1 param_1)
 flag_unused_b = param_1;
 return;
/* ==== E70F9 E38E:3819 clear_flag_unused_b (no caller found) */
void clear_flag_unused_b(void)
 flag_unused_b = 0;
 return;
/* ==== E710A E38E:382A get_flag_unused_b (no caller found) */
undefined1 get_flag_unused_b(void)
 return flag_unused_b;
/* ==== E7119 E38E:3839 acb_already_good */
undefined2 acb_already_good(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 delay_100(5);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 average_level((uint *)&acb_work_p48,0x40,0x200,(undefined *)0x586);
 if ((acb_work_p4A == 0) && (acb_work_p48 < 0x200)) {
  acb_work_p48 = 0;
  acb_work_p4A = 0; }
 else {
  iVar1 = 9;
  do {
   uVar2 = acb_work_p4A & 1;
   acb_work_p4A = acb_work_p4A >> 1;
   acb_work_p48 = (uint)(CONCAT12(uVar2 != 0,acb_work_p48) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_1000(1);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 mean_peak_to_peak((uint *)&acb_work_p4E,0x40,0x200,0x20,(undefined *)0x4fe);
 if ((acb_work_p50 == 0) && (acb_work_p4E < 0x10)) {
  acb_work_p4E = 0;
  acb_work_p50 = 0; }
 else {
  iVar1 = 4;
  do {
   uVar2 = acb_work_p50 & 1;
   acb_work_p50 = acb_work_p50 >> 1;
   acb_work_p4E = (uint)(CONCAT12(uVar2 != 0,acb_work_p4E) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 if ((target_average_p2 < acb_work_p4A) ||
  ((target_average_p2 == acb_work_p4A && (target_average <= acb_work_p48)))) {
  uVar2 = acb_work_p48 - target_average;
  iVar1 = (acb_work_p4A - target_average_p2) - (uint)(acb_work_p48 < target_average); }
 else {
  uVar2 = target_average - acb_work_p48;
  iVar1 = (target_average_p2 - acb_work_p4A) - (uint)(target_average < acb_work_p48); }
 if ((target_peak_to_peak_p2 < acb_work_p50) ||
  ((target_peak_to_peak_p2 == acb_work_p50 && (target_peak_to_peak <= acb_work_p4E)))) {
  uVar3 = acb_work_p4E - target_peak_to_peak;
  iVar4 = (acb_work_p50 - target_peak_to_peak_p2) - (uint)(acb_work_p4E < target_peak_to_peak); }
 else {
  uVar3 = target_peak_to_peak - acb_work_p4E;
  iVar4 = (target_peak_to_peak_p2 - acb_work_p50) - (uint)(target_peak_to_peak < acb_work_p4E); }
 if ((((iVar1 == 0) && (uVar2 < 0xb)) && (iVar4 == 0)) && (uVar3 < 8)) {
  return 1; }
 return 0;
/* ==== E72E1 E38E:3A01 acb_mode2 */
void acb_mode2(void)
 set_contrast_method(1);
 set_curve_pass(0);
 set_brightness_by_signal(0x800);
 gain_search_all();
 brightness_search_BEI();
 slow_scan_gain_relay();
 send_contrast_brightness();
 send_BEI_gain();
 return;
/* ==== E731D E38E:3A3D acb_mode1 */
void acb_mode1(void)
 set_contrast_method(0);
 set_brightness(0x800);
 delay_1000(1);
 set_curve_pass(0);
 full_contrast();
 full_brightness();
 set_curve_pass(1);
 fine_contrast();
 fine_brightness();
 send_contrast_brightness();
 return;
/* ==== E736A E38E:3A8A wait_load_current */
void wait_load_current(void)
 
 local_4 = 0x28;
 uVar1 = get_41();
 if (uVar1 == 1) {
  receive_message(0x401336);
  while ((local_4 != 0 && (load_message >> 8 != 0x62))) {
   receive_message(0x401336);
   delay_10(8);
   local_4 = local_4 + -1; } }
 return;
/* ==== E73C1 E38E:3AE1 acb_standard */
void acb_standard(void)
 
 wait_load_current();
 uVar1 = acb_already_good();
 if ((char)uVar1 == '\0') {
  set_contrast_method(0);
  set_brightness(0x680);
  delay_100(8);
  set_curve_pass(0);
  full_contrast();
  full_brightness();
  set_curve_pass(1);
  fine_contrast();
  fine_brightness();
  send_contrast_brightness(); }
 else {
  set_contrast_method(2);
  set_curve_pass(1);
  fine_contrast();
  fine_brightness(); }
 send_contrast_brightness();
 return;
/* ==== E7446 E38E:3B66 acb_BEI_signals */
void acb_BEI_signals(void)
 
 set_contrast_method(3);
 set_curve_pass(0);
 iVar1 = contrast_search_BEI();
 if (iVar1 == -1) {
  quick_contrast_DC(); }
 else {
  set_curve_pass(1);
  fine_brightness_BEI();
  fine_contrast_BEI();
  set_curve_pass(2);
  fine_brightness_BEI(); }
 send_contrast_brightness();
 return;
/* ==== E74A9 E38E:3BC9 auto_contrast_brightness */
void auto_contrast_brightness(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x3bef)) {
  case 0xe74ff:
   acb_standard();
   return;
  case 0xe7508:
   acb_mode1();
   return;
  case 0xe7511:
   acb_mode2();
   return;
  case 0xe751a:
   acb_mode3_4();
   return;
  case 0xe7524:
   acb_BEI_signals(); } }
 return;
/* ==== E753E E752:001E set_stig_Y */
void set_stig_Y(uint param_1)
 stig_Y = param_1;
 io_board_write(0xf0,0xc,',',param_1);
 return;
/* ==== E756A E752:004A set_stig_X */
void set_stig_X(uint param_1)
 stig_X = param_1;
 io_board_write(0xf0,0xd,',',param_1);
 return;
/* ==== E7596 E752:0076 set_OL_again_unused (no caller found) */
void near set_OL_again_unused(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3),in_stack_0000ffec);
 fp_store_f_local(in_stack_0000ffec,in_stack_0000ffee);
 fp_to_int();
 get_kV_code();
 uVar1 = get_OL();
 set_OL(uVar1);
 return;
/* ==== E75E8 E752:00C8 send_stigmators */
undefined2 send_stigmators(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_stig_X();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_stig_Y();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E763A E752:011A pick_best_stig */
void pick_best_stig(uint *param_1,undefined2 param_2,int param_3)
 
 local_6 = 0;
 local_4 = 0;
 for (local_8 = 0; local_8 < param_3; local_8 = local_8 + 1) {
  uVar1 = *(uint *)(local_8 * 8 + 0x3148);
  if ((local_4 <= uVar1) && ((uVar1 != local_4 || (local_6 < *(uint *)(local_8 * 8 + 0x3146))))) {
   local_6 = *(uint *)(local_8 * 8 + 0x3146);
   local_4 = *(uint *)(local_8 * 8 + 0x3148);
   local_a = *(uint *)(local_8 * 8 + 0x314a);
   local_c = *(uint *)(local_8 * 8 + 0x314c); } }
 set_stig_X(local_a);
 set_stig_Y(local_c);
 keep_result(local_a,local_c,local_6,local_4);
 *param_1 = local_6;
 param_1[1] = local_4;
 param_1[2] = local_a;
 param_1[3] = local_c;
 return;
/* ==== E7700 E752:01E0 stig_grid_with_arguments (no caller found) */
int __cdecl16near
stig_grid_with_arguments(uint param_1,uint param_2,uint param_3,uint param_4,int param_5,int param_6)
 
 set_stig_X(param_1);
 set_stig_Y(param_2);
 delay_1000(1);
 local_4 = 0;
 for (local_6 = param_1; local_6 <= param_3; local_6 = local_6 + param_5) {
  set_stig_X(local_6);
  for (local_8 = param_2; local_8 <= param_4; local_8 = local_8 + param_5) {
   set_stig_Y(local_8);
   delay_10(8);
   start_sampling();
   do {
    iVar1 = sampling_done(); } while (iVar1 == 0);
   clear_sampling_done();
   iVar1 = sharpness(param_6);
   *(int *)(local_4 * 4 + 0x3946) = iVar1;
   *(u16 *)(local_4 * 4 + 0x3948) = in_DX;
   in_DX = *(u16 *)(local_4 * 4 + 0x3948);
   *(u16 *)(local_4 * 8 + 0x3146) = *(u16 *)(local_4 * 4 + 0x3946);
   *(u16 *)(local_4 * 8 + 0x3148) = in_DX;
   *(uint *)(local_4 * 8 + 0x314a) = local_6;
   *(uint *)(local_4 * 8 + 0x314c) = local_8;
   local_4 = local_4 + 1; } }
 return local_4;
/* ==== E77FA E752:02DA stig_or_middle */
uint stig_or_middle(uint param_1)
 if ((0xfff < param_1) || (param_1 < 0x40)) {
  param_1 = 0x800; }
 return param_1;
/* ==== E781C E752:02FC stig_grid */
int near stig_grid(void)
 
 set_stig_X(stig_X_first);
 set_stig_Y(stig_Y_first);
 delay_1000(1);
 local_4 = 0;
 for (local_6 = stig_X_first; local_6 <= stig_X_last; local_6 = local_6 + stig_step) {
  set_stig_X(local_6);
  for (local_8 = stig_Y_first; local_8 <= stig_Y_last; local_8 = local_8 + stig_step) {
   set_stig_Y(local_8);
   delay_10(8);
   start_sampling();
   do {
    iVar1 = sampling_done(); } while (iVar1 == 0);
   clear_sampling_done();
   iVar1 = sharpness(stig_samples);
   *(int *)(local_4 * 4 + 0x3946) = iVar1;
   *(u16 *)(local_4 * 4 + 0x3948) = in_DX;
   in_DX = *(u16 *)(local_4 * 4 + 0x3948);
   *(u16 *)(local_4 * 8 + 0x3146) = *(u16 *)(local_4 * 4 + 0x3946);
   *(u16 *)(local_4 * 8 + 0x3148) = in_DX;
   *(uint *)(local_4 * 8 + 0x314a) = local_6;
   *(uint *)(local_4 * 8 + 0x314c) = local_8;
   local_4 = local_4 + 1; } }
 return local_4;
/* ==== E791A E752:03FA auto_stig_grid */
void auto_stig_grid(void)
 
 local_c = 0;
 scan_auto_AC();
 set_sample_clock(0,0x82);
 set_scan_pattern(0xfc);
 local_6 = stig_default_for_kV_WD();
 local_4 = in_DX;
 local_8 = stig_or_middle(local_6);
 local_a = stig_or_middle(local_4);
 stig_X_first = local_8 - 0xa0;
 stig_Y_first = local_a - 0xa0;
 stig_X_last = local_8 + 0xa0;
 stig_Y_last = local_a + 0xa0;
 stig_samples = 0x400;
 stig_step = 0x40;
 iVar1 = stig_grid();
 pick_best_stig(local_14,0x40,iVar1);
 local_c = (uint)(stig_X_last - stig_X_first) / stig_step + 1;
 local_c = local_c * local_c;
 keep_stig_curve(stig_X_first,stig_X_last,stig_step,local_c,0);
 return;
/* ==== E79DE E752:04BE set_flag_unused_c (no caller found) */
void set_flag_unused_c(undefined1 param_1)
 flag_unused_c = param_1;
 return;
/* ==== E79F0 E752:04D0 clear_flag_unused_c (no caller found) */
void clear_flag_unused_c(void)
 flag_unused_c = 0;
 return;
/* ==== E7A02 E752:04E2 get_flag_unused_c (no caller found) */
undefined1 get_flag_unused_c(void)
 return flag_unused_c;
/* ==== E7A12 E752:04F2 auto_stig_plain */
void auto_stig_plain(void)
 set_stig_method(0);
 auto_stig_grid();
 send_stigmators();
 return;
/* ==== E7A30 E752:0510 auto_stig_SEI */
void auto_stig_SEI(void)
 
 local_5 = '\0';
 uVar1 = get_signal();
 if (uVar1 == 0) {
  local_5 = contrast_usable();
  if (local_5 == '\0') {
   quick_contrast_DC(); } }
 set_stig_method(0);
 auto_stig_grid();
 if ((uVar1 == 0) && (local_5 == '\0')) {
  auto_contrast_brightness(); }
 send_stigmators();
 return;
/* ==== E7A8E E752:056E auto_stigmator */
void auto_stigmator(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x58f)) {
  case 0xe7adf:
   auto_stig_SEI();
   return;
  case 0xe7ae8:
   auto_stig_plain(); } }
 return;
/* ==== E7AF2 E7AF:0002 set_filament_and_wait */
uint set_filament_and_wait(undefined2 param_1)
 
 local_4 = 0xff;
 while (local_4 != 0) {
  cVar1 = send_1_word((u8)param_1);
  local_4 = (uint)cVar1; }
 local_6 = 0;
 gun_message = 0;
 while( true ) {
  if (gun_message == 0x8100) {
   return local_4; }
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  local_4 = gun_message;
  if (gun_message == stop_word) break;
  if (200 < local_6) {
   return gun_message; }
  gun_message = gun_message & 0xff00;
  local_6 = local_6 + 1; }
 return gun_message;
/* ==== E7B6E E7AF:007E measure_average */
void measure_average(undefined2 *param_1,undefined2 param_2)
 
 scan_auto_DC();
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 average_level((uint *)&gun_reading,0x40,0xff,(undefined *)(u16 *)&targets_pp_TOPO_p1C);
 *param_1 = gun_reading;
 param_1[1] = gun_reading_p2;
 param_1[2] = gun_reading_p4;
 return;
/* ==== E7BD4 E7AF:00E4 empty_E7BD4 (no caller found) */
undefined2 empty_E7BD4(void)
 
 return local_4;
/* ==== E7BF0 E7AF:0100 find_filament_saturation */
void find_filament_saturation(void)
 
 gun_reading = 0;
 gun_reading_p2 = 0;
 gun_best_line = 0;
 gun_best_line_p2 = 0;
 filament_word = 0x1c8;
 filament_answer = 0;
 iVar7 = 0x2f;
 while ((iVar7 != 0 && (filament_answer = set_filament_and_wait(filament_word), filament_answer != stop_word))) {
  delay_100(3);
  measure_average((u16 *)&gun_reading,0x40);
  uVar4 = gun_reading_p2;
  ((u16 *)&filament_curve)[iVar7 * 2] = gun_reading;
  ((u16 *)&filament_curve_p2)[iVar7 * 2] = uVar4;
  delay_100(2);
  measure_average((u16 *)&gun_reading,0x40);
  filament_curve = gun_reading;
  filament_curve_p2 = gun_reading_p2;
  uVar4 = ((u16 *)&filament_curve_p2)[iVar7 * 2] + gun_reading_p2 +
      (uint)CARRY2(((u16 *)&filament_curve)[iVar7 * 2],gun_reading);
  ((u16 *)&filament_curve)[iVar7 * 2] =
    (int)(CONCAT12((uVar4 & 1) != 0,((u16 *)&filament_curve)[iVar7 * 2] + gun_reading)
       >> 1);
  ((u16 *)&filament_curve_p2)[iVar7 * 2] = uVar4 >> 1;
  get_message((uint *)&gun_message,0x40);
  filament_word = filament_word + -2;
  iVar7 = iVar7 + -1; }
 if (filament_answer != stop_word) {
  for (iVar7 = 0x2e; iVar7 != 1; iVar7 = iVar7 + -1) {
   uVar3 = ((u16 *)&filament_answer)[iVar7 * 2] + ((u16 *)&filament_curve_p6)[iVar7 * 2]
       + (uint)CARRY2(((u16 *)&filament_word)[iVar7 * 2],
              ((u16 *)&filament_curve_p4)[iVar7 * 2]);
   uVar4 = (uint)(CONCAT12((uVar3 & 1) != 0,
               ((u16 *)&filament_word)[iVar7 * 2] +
               ((u16 *)&filament_curve_p4)[iVar7 * 2]) >> 1);
   uVar3 = (uVar3 >> 1) + ((u16 *)&filament_curve_p2)[iVar7 * 2] +
       (uint)CARRY2(uVar4,((u16 *)&filament_curve)[iVar7 * 2]);
   *(u16 *)(iVar7 * 4 + 0x3ddc) =
     (int)(CONCAT12((uVar3 & 1) != 0,uVar4 + ((u16 *)&filament_curve)[iVar7 * 2]) >> 1);
   *(uint *)(iVar7 * 4 + 0x3dde) = uVar3 >> 1; }
  uVar4 = filament_curve_p6 + filament_curve_pA + (uint)CARRY2(filament_curve_p4,filament_curve_p8);
  filament_smooth_p6 = uVar4 >> 1;
  filament_smooth_p4 = (u16)(CONCAT12((uVar4 & 1) != 0,filament_curve_p4 + filament_curve_p8) >> 1);
  uVar4 = filament_curve_pBE + filament_curve_pBA + (uint)CARRY2(filament_curve_pBC,filament_curve_pB8);
  gun_line_smooth_p2 = uVar4 >> 1;
  gun_line_smooth = (u16)(CONCAT12((uVar4 & 1) != 0,filament_curve_pBC + filament_curve_pB8) >> 1);
  COPYWORDS(0x2f);
  gun_reading = 0xffff;
  gun_reading_p2 = 0x7fff;
  COPYWORDS(0x2d);
   else {
    uVar4 = *(uint *)(iVar7 * 4 + 0x3ddc);
    iVar2 = uVar4 - filament_smooth_pB4;
    iVar5 = (*(int *)(iVar7 * 4 + 0x3dde) - filament_smooth_pB6) - (uint)(uVar4 < filament_smooth_pB4); }
   ((u16 *)&filament_differences)[iVar7 * 2] = iVar2;
   ((u16 *)&filament_differences_p2)[iVar7 * 2] = iVar5;
   uVar4 = *(uint *)(iVar7 * 4 + 0x3dde);
   if ((gun_best_line_p2 <= uVar4) &&
    ((uVar4 != gun_best_line_p2 || (gun_best_line < *(uint *)(iVar7 * 4 + 0x3ddc))))) {
    gun_best_line = *(uint *)(iVar7 * 4 + 0x3ddc);
    gun_best_line_p2 = *(uint *)(iVar7 * 4 + 0x3dde); }
   uVar4 = *(uint *)(iVar7 * 4 + 0x3dde);
   if ((uVar4 <= gun_reading_p2) &&
    ((uVar4 != gun_reading_p2 || (*(uint *)(iVar7 * 4 + 0x3ddc) < gun_reading)))) {
    gun_reading = *(uint *)(iVar7 * 4 + 0x3ddc);
    gun_reading_p2 = *(uint *)(iVar7 * 4 + 0x3dde); } }
  gun_best_grid = gun_best_line - gun_reading;
  gun_best_grid_p2 = (gun_best_line_p2 - gun_reading_p2) - (uint)(gun_best_line < gun_reading);
  fp_ulong_to_double_b();
  fp_mul_mem_d();
  fp_ulong_to_double_b();
  fp_add_d();
  uVar6 = fp_double_to_ulong();
  gun_best_grid_p2 = (uint)(uVar6 >> 0x10);
  gun_best_grid = (uint)uVar6;
  COPYWORDS(0x2d);
  filament_word = filament_word + iVar7 * 2;
  set_filament_and_wait(filament_word);
  wait_load_current(); }
 return;
/* ==== E7F3C E7AF:044C find_filament_old_a (no caller found) */
void find_filament_old_a(void)
 
 gun_reading = 0;
 gun_reading_p2 = 0;
 gun_best_line = 0;
 gun_best_line_p2 = 0;
 filament_word = 0x1c8;
 filament_answer = 0;
 local_4 = 0x2f;
 while ((local_4 != 0 && (filament_answer = set_filament_and_wait(filament_word), filament_answer != stop_word)))
 {
  delay_100(8);
  measure_average((u16 *)&gun_reading,0x40);
  uVar3 = gun_reading_p2;
  ((u16 *)&filament_curve)[local_4 * 2] = gun_reading;
  ((u16 *)&filament_curve_p2)[local_4 * 2] = uVar3;
  delay_100(4);
  measure_average((u16 *)&gun_reading,0x40);
  filament_curve = gun_reading;
  filament_curve_p2 = gun_reading_p2;
  uVar3 = ((u16 *)&filament_curve_p2)[local_4 * 2] + gun_reading_p2 +
      (uint)CARRY2(((u16 *)&filament_curve)[local_4 * 2],gun_reading);
  ((u16 *)&filament_curve)[local_4 * 2] =
    (int)(CONCAT12((uVar3 & 1) != 0,((u16 *)&filament_curve)[local_4 * 2] + gun_reading
           ) >> 1);
  ((u16 *)&filament_curve_p2)[local_4 * 2] = uVar3 >> 1;
  get_message((uint *)&gun_message,0x40);
  filament_word = filament_word + -2;
  local_4 = local_4 + -1; }
 if (filament_answer != stop_word) {
  for (local_4 = 0x2e; local_4 != 1; local_4 = local_4 + -1) {
   uVar2 = ((u16 *)&filament_answer)[local_4 * 2] +
       ((u16 *)&filament_curve_p6)[local_4 * 2] +
       (uint)CARRY2(((u16 *)&filament_word)[local_4 * 2],
             ((u16 *)&filament_curve_p4)[local_4 * 2]);
   uVar3 = (uint)(CONCAT12((uVar2 & 1) != 0,
               ((u16 *)&filament_word)[local_4 * 2] +
               ((u16 *)&filament_curve_p4)[local_4 * 2]) >> 1);
   uVar2 = (uVar2 >> 1) + ((u16 *)&filament_curve_p2)[local_4 * 2] +
       (uint)CARRY2(uVar3,((u16 *)&filament_curve)[local_4 * 2]);
   *(u16 *)(local_4 * 4 + 0x3ddc) =
     (int)(CONCAT12((uVar2 & 1) != 0,uVar3 + ((u16 *)&filament_curve)[local_4 * 2]) >> 1
        );
   *(uint *)(local_4 * 4 + 0x3dde) = uVar2 >> 1; }
  uVar3 = filament_curve_p6 + filament_curve_pA + (uint)CARRY2(filament_curve_p4,filament_curve_p8);
  filament_smooth_p6 = uVar3 >> 1;
  filament_smooth_p4 = (u16)(CONCAT12((uVar3 & 1) != 0,filament_curve_p4 + filament_curve_p8) >> 1);
  uVar3 = filament_curve_pBE + filament_curve_pBA + (uint)CARRY2(filament_curve_pBC,filament_curve_pB8);
  gun_line_smooth_p2 = uVar3 >> 1;
  gun_line_smooth = (uint)(CONCAT12((uVar3 & 1) != 0,filament_curve_pBC + filament_curve_pB8) >> 1);
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   *(uint *)(local_4 * 4 + 0x3ddc) = *(uint *)(local_4 * 4 + 0x3ddc) & 0xff00;
   *(u16 *)(local_4 * 4 + 0x3dde) = 0; }
  gun_reading = 0xffff;
  gun_reading_p2 = 0x7fff;
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
   if ((uVar3 < gun_line_smooth_p2) ||
    ((uVar3 == gun_line_smooth_p2 && (*(uint *)(local_4 * 4 + 0x3ddc) <= gun_line_smooth)))) {
    puVar1 = (uint *)(local_4 * 4 + 0x3ddc);
    gun_best_grid = gun_line_smooth - *puVar1;
    iVar4 = (gun_line_smooth_p2 - *(int *)(local_4 * 4 + 0x3dde)) - (uint)(gun_line_smooth < *puVar1); }
   else {
    uVar3 = *(uint *)(local_4 * 4 + 0x3ddc);
    gun_best_grid = uVar3 - gun_line_smooth;
    iVar4 = (*(int *)(local_4 * 4 + 0x3dde) - gun_line_smooth_p2) - (uint)(uVar3 < gun_line_smooth); }
   gun_best_grid_p2 = iVar4;
   ((u16 *)&filament_differences)[local_4 * 2] = gun_best_grid;
   ((u16 *)&filament_differences_p2)[local_4 * 2] = iVar4;
   uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
   if ((gun_best_line_p2 <= uVar3) &&
    ((uVar3 != gun_best_line_p2 || (gun_best_line < *(uint *)(local_4 * 4 + 0x3ddc))))) {
    gun_best_line = *(uint *)(local_4 * 4 + 0x3ddc);
    gun_best_line_p2 = *(uint *)(local_4 * 4 + 0x3dde); }
   uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
   if ((uVar3 <= gun_reading_p2) &&
    ((uVar3 != gun_reading_p2 || (*(uint *)(local_4 * 4 + 0x3ddc) < gun_reading)))) {
    gun_reading = *(uint *)(local_4 * 4 + 0x3ddc);
    gun_reading_p2 = *(uint *)(local_4 * 4 + 0x3dde); } }
  for (local_4 = 0x2d; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
   if (((uint)((u16 *)&filament_smooth_p6)[local_4 * 2] <= uVar3) &&
    ((((u16 *)&filament_smooth_p6)[local_4 * 2] != uVar3 ||
     ((uint)((u16 *)&filament_smooth_p4)[local_4 * 2] < *(uint *)(local_4 * 4 + 0x3ddc))))) {
    uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
    if ((uVar3 <= (uint)((u16 *)&filament_differences_pBE)[local_4 * 2]) &&
     ((uVar3 != ((u16 *)&filament_differences_pBE)[local_4 * 2] ||
      (*(uint *)(local_4 * 4 + 0x3ddc) < (uint)((u16 *)&filament_differences_pBC)[local_4 * 2]))))
    break; } }
  filament_differences = 0;
  filament_differences_p2 = 0;
  for (local_a = 0x2f; local_a != local_4; local_a = local_a + -1) {
   bVar5 = CARRY2(filament_differences,((u16 *)&filament_differences)[local_a * 2]);
   filament_differences = filament_differences + ((u16 *)&filament_differences)[local_a * 2];
   filament_differences_p2 = filament_differences_p2 + ((u16 *)&filament_differences_p2)[local_a * 2] + (uint)bVar5; }
  long_divide_assign();
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = filament_differences_p2 << 1 | (uint)((int)filament_differences < 0);
   if ((uVar3 <= (uint)((u16 *)&filament_differences_p2)[local_4 * 2]) &&
    ((uVar3 != ((u16 *)&filament_differences_p2)[local_4 * 2] ||
     (filament_differences << 1 < (uint)((u16 *)&filament_differences)[local_4 * 2])))) break; }
  filament_word = filament_word + local_4 * 2;
  set_filament_and_wait(filament_word);
  wait_load_current(); }
 return;
/* ==== E82DC E7AF:07EC find_filament_old_b (no caller found) */
void find_filament_old_b(void)
 
 local_4 = 0x1c8;
 local_6 = 0;
 gun_reading = 0;
 gun_reading_p2 = 0;
 gun_best_line = 0;
 gun_best_line_p2 = 0;
 local_8 = 0x2f;
 while ((local_8 != 0 && (local_6 = set_filament_and_wait(local_4), local_6 != stop_word))) {
  delay_100(3);
  measure_average((u16 *)&gun_reading,0x40);
  uVar2 = gun_reading_p2;
  ((u16 *)&filament_curve)[local_8 * 2] = gun_reading;
  ((u16 *)&filament_curve_p2)[local_8 * 2] = uVar2;
  delay_100(2);
  measure_average((u16 *)&gun_reading,0x40);
  filament_curve = gun_reading;
  filament_curve_p2 = gun_reading_p2;
  uVar2 = ((u16 *)&filament_curve_p2)[local_8 * 2] + gun_reading_p2 +
      (uint)CARRY2(((u16 *)&filament_curve)[local_8 * 2],gun_reading);
  ((u16 *)&filament_curve)[local_8 * 2] =
    (int)(CONCAT12((uVar2 & 1) != 0,((u16 *)&filament_curve)[local_8 * 2] + gun_reading
           ) >> 1);
  ((u16 *)&filament_curve_p2)[local_8 * 2] = uVar2 >> 1;
  local_4 = local_4 + -2;
  local_8 = local_8 + -1; }
 if (local_6 != stop_word) {
  for (local_8 = 0x2e; local_8 != 1; local_8 = local_8 + -1) {
   uVar3 = ((u16 *)&filament_answer)[local_8 * 2] +
       ((u16 *)&filament_curve_p6)[local_8 * 2] +
       (uint)CARRY2(((u16 *)&filament_word)[local_8 * 2],
             ((u16 *)&filament_curve_p4)[local_8 * 2]);
   uVar2 = (uint)(CONCAT12((uVar3 & 1) != 0,
               ((u16 *)&filament_word)[local_8 * 2] +
               ((u16 *)&filament_curve_p4)[local_8 * 2]) >> 1);
   uVar3 = (uVar3 >> 1) + ((u16 *)&filament_curve_p2)[local_8 * 2] +
       (uint)CARRY2(uVar2,((u16 *)&filament_curve)[local_8 * 2]);
   *(u16 *)(local_8 * 4 + 0x3ddc) =
     (int)(CONCAT12((uVar3 & 1) != 0,uVar2 + ((u16 *)&filament_curve)[local_8 * 2]) >> 1
        );
   *(uint *)(local_8 * 4 + 0x3dde) = uVar3 >> 1; }
  filament_smooth_p4 = filament_curve_p4;
  filament_smooth_p6 = filament_curve_p6;
  gun_line_smooth = filament_curve_pBC;
  gun_line_smooth_p2 = filament_curve_pBE;
  gun_reading = 0xffff;
  gun_reading_p2 = 0x7fff;
  for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
   uVar2 = *(uint *)(local_8 * 4 + 0x3dde);
   if (((uint)((u16 *)&filament_differences_pBE)[local_8 * 2] < uVar2) ||
    ((uVar2 == ((u16 *)&filament_differences_pBE)[local_8 * 2] &&
     ((uint)((u16 *)&filament_differences_pBC)[local_8 * 2] <= *(uint *)(local_8 * 4 + 0x3ddc)))))
   {
    uVar2 = *(uint *)(local_8 * 4 + 0x3ddc);
    gun_best_grid = uVar2 - ((u16 *)&filament_differences_pBC)[local_8 * 2];
    iVar4 = (*(int *)(local_8 * 4 + 0x3dde) - ((u16 *)&filament_differences_pBE)[local_8 * 2]) -
        (uint)(uVar2 < (uint)((u16 *)&filament_differences_pBC)[local_8 * 2]); }
   else {
    puVar1 = (uint *)(local_8 * 4 + 0x3ddc);
    gun_best_grid = ((u16 *)&filament_differences_pBC)[local_8 * 2] - *puVar1;
    iVar4 = (((u16 *)&filament_differences_pBE)[local_8 * 2] - *(int *)(local_8 * 4 + 0x3dde)) -
        (uint)((uint)((u16 *)&filament_differences_pBC)[local_8 * 2] < *puVar1); }
   gun_best_grid_p2 = iVar4;
   ((u16 *)&filament_differences)[local_8 * 2] = gun_best_grid;
   ((u16 *)&filament_differences_p2)[local_8 * 2] = iVar4;
   uVar2 = *(uint *)(local_8 * 4 + 0x3dde);
   if ((gun_best_line_p2 <= uVar2) &&
    ((uVar2 != gun_best_line_p2 || (gun_best_line < *(uint *)(local_8 * 4 + 0x3ddc))))) {
    gun_best_line = *(uint *)(local_8 * 4 + 0x3ddc);
    gun_best_line_p2 = *(uint *)(local_8 * 4 + 0x3dde); }
   uVar2 = *(uint *)(local_8 * 4 + 0x3dde);
   if ((uVar2 <= gun_reading_p2) &&
    ((uVar2 != gun_reading_p2 || (*(uint *)(local_8 * 4 + 0x3ddc) < gun_reading)))) {
    gun_reading = *(uint *)(local_8 * 4 + 0x3ddc);
    gun_reading_p2 = *(uint *)(local_8 * 4 + 0x3dde); } }
  bVar5 = gun_best_line < gun_reading;
  gun_best_line = gun_best_line - gun_reading;
  gun_best_line_p2 = (gun_best_line_p2 - gun_reading_p2) - (uint)bVar5;
  if ((gun_best_line_p2 == 0) && (gun_best_line < 0x1001)) {
   for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
    *(uint *)(local_8 * 4 + 0x3ddc) = *(uint *)(local_8 * 4 + 0x3ddc) & 0xff00;
    *(u16 *)(local_8 * 4 + 0x3dde) = 0; } }
  else {
   for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
    *(uint *)(local_8 * 4 + 0x3ddc) = *(uint *)(local_8 * 4 + 0x3ddc) & 0xf000;
    *(u16 *)(local_8 * 4 + 0x3dde) = 0; } }
  for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
   if ((((u16 *)&filament_differences_pBE)[local_8 * 2] != *(int *)(local_8 * 4 + 0x3dde)) ||
    (((u16 *)&filament_differences_pBC)[local_8 * 2] != *(int *)(local_8 * 4 + 0x3ddc))) break; }
  set_filament_and_wait(local_4 + local_8 * 2); }
 return;
/* ==== E8612 E7AF:0B22 gun_tilt_set_X */
void gun_tilt_set_X(int param_1,int param_2,int param_3)
 gun_best_line = 0xffff;
 gun_best_line_p2 = 0x7fff;
 for (; param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x31,'\0',param_3);
  param_3 = param_3 + param_2; }
 return;
/* ==== E8650 E7AF:0B60 gun_tilt_row */
void gun_tilt_row(int param_1,int param_2,int param_3)
 
 gun_best_grid = 0xffff;
 gun_best_grid_p2 = 0x7fff;
 for (; param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x35,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&gun_reading,0x40);
  uVar1 = gun_reading_p2;
  uVar2 = (uint)tilt_index_first;
  *(u16 *)(uVar2 * 4 + 0x429c) = gun_reading;
  *(u16 *)(uVar2 * 4 + 0x429e) = uVar1;
  tilt_index_first = tilt_index_first + 1;
  param_3 = param_3 + param_2; }
 return;
/* ==== E86C4 E7AF:0BD4 gun_tilt_pass1 */
void gun_tilt_pass1(void)
 
 local_4 = 0;
 tilt_index_first = 0;
 for (local_8 = 0x10; local_8 != 0; local_8 = local_8 + -1) {
  gun_tilt_set_X(1,0,local_4);
  gun_tilt_row(0x10,0x10,0);
  local_4 = local_4 + 0x10;
  get_message((uint *)&gun_message,0x40);
  if (gun_message == stop_word) break; }
 if (gun_message != stop_word) {
  for (local_8 = 0; local_8 != 0x100; local_8 = local_8 + 1) {
   uVar1 = *(uint *)(local_8 * 4 + 0x429e);
   if ((uVar1 <= gun_best_grid_p2) &&
    ((uVar1 != gun_best_grid_p2 || (*(uint *)(local_8 * 4 + 0x429c) < gun_best_grid)))) {
    gun_best_grid = *(uint *)(local_8 * 4 + 0x429c);
    gun_best_grid_p2 = *(uint *)(local_8 * 4 + 0x429e);
    tilt_index_first = (byte)local_8; } }
  result_tilt_X = tilt_index_first & 0xf0;
  result_tilt_Y = tilt_index_first * '\x10';
  io_board_write(0xf0,0x31,'\0',(uint)result_tilt_X);
  io_board_write(0xf0,0x35,'\0',(uint)result_tilt_Y); }
 return;
/* ==== E87D0 E7AF:0CE0 gun_tilt_pass2 */
void gun_tilt_pass2(void)
 
 if (result_tilt_X < 0x21) {
  local_4 = 0; }
 else {
  local_4 = result_tilt_X - 0x20; }
 if (result_tilt_Y < 0x21) {
  local_6 = 0; }
 else {
  local_6 = result_tilt_Y - 0x20; }
 result_tilt_X = (byte)local_4;
 result_tilt_Y = (byte)local_6;
 tilt_index_first = 0;
 for (local_a = 8; local_a != 0; local_a = local_a + -1) {
  gun_tilt_set_X(1,0,local_4);
  gun_tilt_row(8,8,local_6);
  local_4 = local_4 + 8;
  get_message((uint *)&gun_message,0x40);
  if (gun_message == stop_word) break; }
 if (gun_message != stop_word) {
  for (local_a = 0; local_a != 0x40; local_a = local_a + 1) {
   uVar1 = *(uint *)(local_a * 4 + 0x429e);
   if ((uVar1 <= gun_best_grid_p2) &&
    ((uVar1 != gun_best_grid_p2 || (*(uint *)(local_a * 4 + 0x429c) < gun_best_grid)))) {
    gun_best_grid = *(uint *)(local_a * 4 + 0x429c);
    gun_best_grid_p2 = *(uint *)(local_a * 4 + 0x429e);
    tilt_index_first = (byte)local_a; } }
  result_tilt_X = result_tilt_X + (tilt_index_first & 0xf8);
  result_tilt_Y = result_tilt_Y + (tilt_index_first + (tilt_index_first >> 3) * -8) * '\b';
  io_board_write(0xf0,0x31,'\0',(uint)result_tilt_X);
  io_board_write(0xf0,0x35,'\0',(uint)result_tilt_Y); }
 return;
/* ==== E8924 E7AF:0E34 gun_tilt_pass3 */
void gun_tilt_pass3(void)
 
 if (result_tilt_X < 9) {
  local_4 = 0; }
 else {
  local_4 = result_tilt_X - 8; }
 if (result_tilt_Y < 9) {
  local_6 = 0; }
 else {
  local_6 = result_tilt_Y - 8; }
 result_tilt_X = (byte)local_4;
 result_tilt_Y = (byte)local_6;
 tilt_index_first = 0;
 for (local_a = 8; local_a != 0; local_a = local_a + -1) {
  gun_tilt_set_X(1,0,local_4);
  gun_tilt_row(8,8,local_6);
  local_4 = local_4 + 8;
  get_message((uint *)&gun_message,0x40);
  if (gun_message == stop_word) break; }
 if (gun_message != stop_word) {
  for (local_a = 0; local_a != 0x40; local_a = local_a + 1) {
   uVar1 = *(uint *)(local_a * 4 + 0x429e);
   if ((uVar1 <= gun_best_grid_p2) &&
    ((uVar1 != gun_best_grid_p2 || (*(uint *)(local_a * 4 + 0x429c) < gun_best_grid)))) {
    gun_best_grid = *(uint *)(local_a * 4 + 0x429c);
    gun_best_grid_p2 = *(uint *)(local_a * 4 + 0x429e);
    tilt_index_first = (byte)local_a; }
   uVar1 = *(uint *)(local_a * 4 + 0x429e);
   if ((uVar1 <= gun_best_grid_p2) &&
    ((uVar1 != gun_best_grid_p2 || (*(uint *)(local_a * 4 + 0x429c) <= gun_best_grid)))) {
    tilt_index_last = (byte)local_a; } }
  uVar1 = ((uint)tilt_index_first + (uint)tilt_index_last) / 2;
  tilt_index_first = (byte)uVar1;
  result_tilt_X = result_tilt_X + (char)(uVar1 >> 3) * '\x02';
  result_tilt_Y = result_tilt_Y + (tilt_index_first + (tilt_index_first >> 3) * -8) * '\x02';
  io_board_write(0xf0,0x31,'\0',(uint)result_tilt_X);
  io_board_write(0xf0,0x35,'\0',(uint)result_tilt_Y); }
 return;
/* ==== E8AAA E7AF:0FBA gun_line_tilt_X */
void gun_line_tilt_X(int param_1,int param_2,int param_3)
 
 iVar4 = param_1;
 local_4 = param_1;
 if (param_3 - param_1 / 2 < 1) {
  param_3 = 0; }
 else {
  param_3 = param_3 - param_1 / 2; }
 local_6 = param_3;
 gun_reading = 0;
 gun_reading_p2 = 0;
 for (; iVar3 = iVar4, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x31,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&gun_reading,0x40);
  uVar2 = gun_reading_p2;
  *(u16 *)(param_1 * 4 + 0x3c5c) = gun_reading;
  *(u16 *)(param_1 * 4 + 0x3c5e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar3 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&filament_curve_pBE)[param_1 * 2] +
      ((u16 *)&gun_line_curve_p6)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&filament_curve_pBC)[param_1 * 2],
            ((u16 *)&gun_line_curve_p4)[param_1 * 2]);
  uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&filament_curve_pBC)[param_1 * 2] +
              ((u16 *)&gun_line_curve_p4)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c5c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c5e) + (uint)CARRY2(uVar5,*puVar1);
  *(int *)((undefined *)&gun_line_smooth_p4 + param_1 * 4) =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar5 + *puVar1) >> 1);
  *(uint *)((undefined *)&gun_line_smooth_p6 + param_1 * 4) = uVar6 >> 1;
  iVar3 = param_1; }
 gun_line_smooth_p8 = gun_line_curve_p4;
 gun_line_smooth_pA = gun_line_curve_p6;
 uVar2 = *(u16 *)(iVar4 * 4 + 0x3c5e);
 *(u16 *)((undefined *)&gun_line_smooth_p4 + iVar4 * 4) = *(u16 *)(iVar4 * 4 + 0x3c5c);
 *(u16 *)((undefined *)&gun_line_smooth_p6 + iVar4 * 4) = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) <= gun_best_line_p2) &&
   ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) != gun_best_line_p2 ||
    (*(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4) < gun_best_line)))) {
   gun_best_line = *(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4);
   gun_best_line_p2 = *(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4);
   result_tilt_X = (byte)local_6; }
  if ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) <= gun_best_line_p2) &&
   ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) != gun_best_line_p2 ||
    (*(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4) <= gun_best_line)))) {
   tilt_X_last_minimum = (byte)local_6; }
  local_6 = local_6 + param_2; }
 uVar5 = ((uint)result_tilt_X + (uint)tilt_X_last_minimum) / 2;
 result_tilt_X = (byte)uVar5;
 io_board_write(0xf0,0x31,'\0',uVar5);
 return;
/* ==== E8C62 E7AF:1172 gun_line_tilt_Y */
void gun_line_tilt_Y(int param_1,int param_2,int param_3)
 
 iVar4 = param_1;
 local_4 = param_1;
 if (param_3 - param_1 / 2 < 1) {
  param_3 = 0; }
 else {
  param_3 = param_3 - param_1 / 2; }
 local_6 = param_3;
 gun_reading = 0;
 gun_reading_p2 = 0;
 for (; iVar3 = iVar4, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x35,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&gun_reading,0x40);
  uVar2 = gun_reading_p2;
  *(u16 *)(param_1 * 4 + 0x3c5c) = gun_reading;
  *(u16 *)(param_1 * 4 + 0x3c5e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar3 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&filament_curve_pBE)[param_1 * 2] +
      ((u16 *)&gun_line_curve_p6)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&filament_curve_pBC)[param_1 * 2],
            ((u16 *)&gun_line_curve_p4)[param_1 * 2]);
  uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&filament_curve_pBC)[param_1 * 2] +
              ((u16 *)&gun_line_curve_p4)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c5c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c5e) + (uint)CARRY2(uVar5,*puVar1);
  *(int *)((undefined *)&gun_line_smooth_p4 + param_1 * 4) =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar5 + *puVar1) >> 1);
  *(uint *)((undefined *)&gun_line_smooth_p6 + param_1 * 4) = uVar6 >> 1;
  iVar3 = param_1; }
 gun_line_smooth_p8 = gun_line_curve_p4;
 gun_line_smooth_pA = gun_line_curve_p6;
 uVar2 = *(u16 *)(iVar4 * 4 + 0x3c5e);
 *(u16 *)((undefined *)&gun_line_smooth_p4 + iVar4 * 4) = *(u16 *)(iVar4 * 4 + 0x3c5c);
 *(u16 *)((undefined *)&gun_line_smooth_p6 + iVar4 * 4) = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) <= gun_best_line_p2) &&
   ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) != gun_best_line_p2 ||
    (*(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4) < gun_best_line)))) {
   gun_best_line = *(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4);
   gun_best_line_p2 = *(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4);
   result_tilt_Y = (byte)local_6; }
  if ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) <= gun_best_line_p2) &&
   ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) != gun_best_line_p2 ||
    (*(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4) <= gun_best_line)))) {
   tilt_Y_last_minimum = (byte)local_6; }
  local_6 = local_6 + param_2; }
 uVar5 = ((uint)result_tilt_Y + (uint)tilt_Y_last_minimum) / 2;
 result_tilt_Y = (byte)uVar5;
 io_board_write(0xf0,0x35,'\0',uVar5);
 return;
/* ==== E8E1A E7AF:132A gun_tilt_search */
void gun_tilt_search(void)
 gun_tilt_pass1();
 if (gun_message != stop_word) {
  delay_1000(2);
  quick_contrast_DC();
  gun_tilt_pass2();
  if (gun_message != stop_word) {
   delay_1000(2);
   quick_contrast_DC();
   gun_tilt_pass3();
   if (gun_message != stop_word) {
    delay_1000(1);
    gun_best_grid = 0xffff;
    gun_best_grid_p2 = 0x7fff;
    gun_best_line = 0xffff;
    gun_best_line_p2 = 0x7fff;
    gun_line_tilt_X(0x20,1,(uint)result_tilt_X);
    if (gun_message != stop_word) {
     delay_1000(2);
     quick_contrast_DC();
     gun_best_grid = 0xffff;
     gun_best_grid_p2 = 0x7fff;
     gun_best_line = 0xffff;
     gun_best_line_p2 = 0x7fff;
     gun_line_tilt_Y(0x20,1,(uint)result_tilt_Y);
     if (gun_message != stop_word) {
      delay_1000(2);
      quick_contrast_DC();
      gun_best_grid = 0xffff;
      gun_best_grid_p2 = 0x7fff;
      gun_best_line = 0xffff;
      gun_best_line_p2 = 0x7fff;
      gun_line_tilt_X(0x20,1,(uint)result_tilt_X); } } } } }
 return;
/* ==== E8F32 E7AF:1442 gun_line_shift_X */
void gun_line_shift_X(int param_1,int param_2,int param_3)
 
 iVar5 = param_1;
 local_4 = param_1;
 local_6 = param_3;
 gun_reading = 0;
 gun_reading_p2 = 0;
 for (; iVar4 = iVar5, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x30,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&gun_reading,0x40);
  uVar2 = gun_reading_p2;
  *(u16 *)(param_1 * 4 + 0x3c5c) = gun_reading;
  *(u16 *)(param_1 * 4 + 0x3c5e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar4 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&filament_curve_pBE)[param_1 * 2] +
      ((u16 *)&gun_line_curve_p6)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&filament_curve_pBC)[param_1 * 2],
            ((u16 *)&gun_line_curve_p4)[param_1 * 2]);
  uVar3 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&filament_curve_pBC)[param_1 * 2] +
              ((u16 *)&gun_line_curve_p4)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c5c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c5e) + (uint)CARRY2(uVar3,*puVar1);
  *(int *)((undefined *)&gun_line_smooth_p4 + param_1 * 4) =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar3 + *puVar1) >> 1);
  *(uint *)((undefined *)&gun_line_smooth_p6 + param_1 * 4) = uVar6 >> 1;
  iVar4 = param_1; }
 gun_line_smooth_p8 = gun_line_curve_p4;
 gun_line_smooth_pA = gun_line_curve_p6;
 uVar2 = *(u16 *)(iVar5 * 4 + 0x3c5e);
 *(u16 *)((undefined *)&gun_line_smooth_p4 + iVar5 * 4) = *(u16 *)(iVar5 * 4 + 0x3c5c);
 *(u16 *)((undefined *)&gun_line_smooth_p6 + iVar5 * 4) = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) <= gun_best_line_p2) &&
   ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) != gun_best_line_p2 ||
    (*(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4) < gun_best_line)))) {
   gun_best_line = *(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4);
   gun_best_line_p2 = *(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4);
   result_shift_X = (byte)local_6; }
  if ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) <= gun_best_line_p2) &&
   ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) != gun_best_line_p2 ||
    (*(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4) <= gun_best_line)))) {
   shift_X_last_minimum = (byte)local_6; }
  local_6 = local_6 + param_2; }
 result_shift_X = (char)(((uint)result_shift_X + (uint)shift_X_last_minimum) / 2);
 return;
/* ==== E90B0 E7AF:15C0 gun_line_shift_Y */
void gun_line_shift_Y(int param_1,int param_2,int param_3)
 
 iVar5 = param_1;
 local_4 = param_1;
 local_6 = param_3;
 gun_reading = 0;
 gun_reading_p2 = 0;
 for (; iVar4 = iVar5, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x34,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&gun_reading,0x40);
  uVar2 = gun_reading_p2;
  *(u16 *)(param_1 * 4 + 0x3c5c) = gun_reading;
  *(u16 *)(param_1 * 4 + 0x3c5e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar4 + -1, param_1 != 1) {
  uVar6 = ((u16 *)&filament_curve_pBE)[param_1 * 2] +
      ((u16 *)&gun_line_curve_p6)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&filament_curve_pBC)[param_1 * 2],
            ((u16 *)&gun_line_curve_p4)[param_1 * 2]);
  uVar3 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&filament_curve_pBC)[param_1 * 2] +
              ((u16 *)&gun_line_curve_p4)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c5c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c5e) + (uint)CARRY2(uVar3,*puVar1);
  *(int *)((undefined *)&gun_line_smooth_p4 + param_1 * 4) =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar3 + *puVar1) >> 1);
  *(uint *)((undefined *)&gun_line_smooth_p6 + param_1 * 4) = uVar6 >> 1;
  iVar4 = param_1; }
 gun_line_smooth_p8 = gun_line_curve_p4;
 gun_line_smooth_pA = gun_line_curve_p6;
 uVar2 = *(u16 *)(iVar5 * 4 + 0x3c5e);
 *(u16 *)((undefined *)&gun_line_smooth_p4 + iVar5 * 4) = *(u16 *)(iVar5 * 4 + 0x3c5c);
 *(u16 *)((undefined *)&gun_line_smooth_p6 + iVar5 * 4) = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) <= gun_best_grid_p2) &&
   ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) != gun_best_grid_p2 ||
    (*(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4) < gun_best_grid)))) {
   gun_best_grid = *(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4);
   gun_best_grid_p2 = *(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4);
   result_shift_Y = (byte)local_6; }
  if ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) <= gun_best_grid_p2) &&
   ((*(uint *)((undefined *)&gun_line_smooth_p6 + local_4 * 4) != gun_best_grid_p2 ||
    (*(uint *)((undefined *)&gun_line_smooth_p4 + local_4 * 4) <= gun_best_grid)))) {
   shift_Y_last_minimum = (byte)local_6; }
  local_6 = local_6 + param_2; }
 result_shift_Y = (char)(((uint)result_shift_Y + (uint)shift_Y_last_minimum) / 2);
 return;
/* ==== E922E E7AF:173E gun_shift_search */
void gun_shift_search(void)
 
 gun_best_grid = 0xffff;
 gun_best_grid_p2 = 0x7fff;
 gun_best_line = 0xffff;
 gun_best_line_p2 = 0x7fff;
 gun_line_shift_X(0x30,1,0x70);
 uVar1 = (uint)result_shift_X;
 get_message((uint *)&gun_message,0x40);
 if (gun_message != stop_word) {
  io_board_write(0xf0,0x30,'\0',uVar1);
  delay_100(10);
  quick_contrast_DC();
  gun_best_grid = 0xffff;
  gun_best_grid_p2 = 0x7fff;
  gun_best_line = 0xffff;
  gun_best_line_p2 = 0x7fff;
  gun_line_shift_Y(0x30,1,0x70);
  uVar1 = (uint)result_shift_Y;
  get_message((uint *)&gun_message,0x40);
  if (gun_message != stop_word) {
   io_board_write(0xf0,0x34,'\0',uVar1);
   delay_100(10);
   quick_contrast_DC();
   gun_best_grid = 0xffff;
   gun_best_grid_p2 = 0x7fff;
   gun_best_line = 0xffff;
   gun_best_line_p2 = 0x7fff;
   gun_line_shift_X(0x30,1,0x70);
   uVar1 = (uint)result_shift_X;
   get_message((uint *)&gun_message,0x40);
   if (gun_message != stop_word) {
    io_board_write(0xf0,0x30,'\0',uVar1); } } }
 return;
/* ==== E939E E7AF:18AE agun_release_bus */
void agun_release_bus(void)
 
 local_4 = 0xff;
 while (local_4 != 0) {
  cVar1 = send_1_word(0);
  local_4 = (uint)cVar1; }
 local_4 = 0;
 gun_message = 0;
 while( true ) {
  if (gun_message == 0x5d02) {
   return; }
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (100 < local_4) break;
  local_4 = local_4 + 1; }
 return;
/* ==== E9404 E7AF:1914 agun_request_bus */
void agun_request_bus(void)
 
 local_4 = 0xff;
 while (local_4 != 0) {
  cVar1 = send_1_word(1);
  local_4 = (uint)cVar1; }
 local_4 = 0;
 gun_message = 0;
 while( true ) {
  if (gun_message == 0x5d04) {
   return; }
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (100 < local_4) break;
  local_4 = local_4 + 1; }
 return;
/* ==== E946A E7AF:197A agun_set_kV_and_wait */
void agun_set_kV_and_wait(undefined2 param_1)
 
 local_4 = 0xff;
 while (local_4 != 0) {
  cVar1 = send_1_word((u8)param_1);
  local_4 = (uint)cVar1; }
 local_4 = 0;
 gun_message = 0;
 while( true ) {
  if (gun_message == 0x4702) {
   return; }
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (gun_message == stop_word) break;
  if (400 < local_4) {
   return; }
  local_4 = local_4 + 1; }
 return;
/* ==== E94DA E7AF:19EA auto_filament */
void auto_filament(void)
 
 uVar1 = get_kV_code();
 uVar3 = C11(xo_AH,uVar1);
 local_c = uVar3;
 if (0x19 < uVar3) {
  agun_release_bus();
  local_c = 0x19;
  agun_set_kV_and_wait(0x19);
  if (gun_message != stop_word) {
   agun_request_bus(); } }
 uVar4 = get_CL();
 agun_request_bus();
 set_CL(0x297);
 set_filament_and_wait(0x1c8);
 for (local_4 = 0; local_4 != 0x32; local_4 = local_4 + 1) {
  delay_1000(1);
  get_message((uint *)&gun_message,0x40); }
 quick_contrast_DC();
 delay_100(1);
 find_filament_saturation();
 wait_load_current();
 if (uVar3 != local_c) {
  agun_release_bus();
  agun_set_kV_and_wait(uVar3);
  delay_1000(4);
  agun_request_bus(); }
 set_filament_and_wait(filament_word);
 set_CL(uVar4);
 local_e = 0xff;
 while (local_e != 0) {
  cVar2 = send_2_words(0,(char)uVar4);
  local_e = (int)cVar2; }
 auto_contrast_brightness();
 return;
/* ==== E95E6 E7AF:1AF6 auto_gun_full */
void auto_gun_full(void)
 
 result_shift_Y = 0x80;
 result_shift_X = 0x80;
 result_tilt_Y = 0x80;
 result_tilt_X = 0x80;
 uVar5 = get_CL();
 uVar6 = get_brightness();
 uVar7 = get_contrast();
 uVar3 = get_kV_code();
 uVar8 = C11(xo_AH,uVar3);
 uVar9 = get_gun_kV_option();
 local_10 = uVar8;
 if (uVar9 == 1) {
  if (uVar8 < 0x1a) goto LAB_e000_966a;
  agun_release_bus();
  local_10 = 0x19; }
 else {
  if (uVar8 == 0) goto LAB_e000_966a;
  agun_release_bus();
  local_10 = 0; }
 agun_set_kV_and_wait(local_10);
 if (gun_message != stop_word) {
  agun_request_bus(); }
LAB_e000_966a:
 if (gun_message != stop_word) {
  if (uVar8 < 0x10) {
   iVar10 = 10; }
  else {
   iVar10 = 0x14; }
  delay_1000(iVar10);
  set_filament_and_wait(0x1c8);
  set_CL(0x369);
  io_board_write(0xf0,0x31,'\0',0x80);
  io_board_write(0xf0,0x35,'\0',0x80);
  io_board_write(0xf0,0x30,'\0',0x80);
  io_board_write(0xf0,0x34,'\0',0x80);
  delay_100(10);
  get_message((uint *)&gun_message,0x40);
  if (gun_message != stop_word) {
   delay_1000(4);
   gun_tilt_then_shift();
   delay_1000(2);
   quick_contrast_DC();
   find_filament_saturation(); } }
 if (uVar8 != local_10) {
  agun_release_bus();
  agun_set_kV_and_wait(uVar8);
  delay_1000(4);
  agun_request_bus(); }
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word((char)end_word_5B04);
  local_c = (uint)cVar4; }
 io_board_write(0xf0,0x31,'\0',(uint)result_tilt_X);
 io_board_write(0xf0,0x35,'\0',(uint)result_tilt_Y);
 bVar2 = result_tilt_Y;
 bVar1 = result_tilt_X;
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word(bVar1);
  local_c = (uint)cVar4; }
 local_c = 0;
 for (gun_message = 0; gun_message != 0x8400; gun_message = gun_message & 0xff00) {
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (0x50 < local_c) break;
  local_c = local_c + 1; }
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word(bVar2);
  local_c = (uint)cVar4; }
 local_c = 0;
 for (gun_message = 0; gun_message != 0x8600; gun_message = gun_message & 0xff00) {
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (0x50 < local_c) break;
  local_c = local_c + 1; }
 io_board_write(0xf0,0x30,'\0',(uint)result_shift_X);
 io_board_write(0xf0,0x34,'\0',(uint)result_shift_Y);
 bVar2 = result_shift_Y;
 bVar1 = result_shift_X;
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word(bVar1);
  local_c = (uint)cVar4; }
 local_c = 0;
 for (gun_message = 0; gun_message != 0x8500; gun_message = gun_message & 0xff00) {
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (0x50 < local_c) break;
  local_c = local_c + 1; }
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word(bVar2);
  local_c = (uint)cVar4; }
 local_c = 0;
 for (gun_message = 0; gun_message != 0x8700; gun_message = gun_message & 0xff00) {
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (0x50 < local_c) break;
  local_c = local_c + 1; }
 scan_restore();
 set_brightness(uVar6);
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_2_words(0,(char)uVar6);
  local_c = (uint)cVar4; }
 set_contrast_PMT(uVar7);
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_2_words(0,(char)uVar7);
  local_c = (uint)cVar4; }
 delay_100(1);
 set_CL(uVar5);
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_2_words(0,(char)uVar5);
  local_c = (uint)cVar4; }
 return;
/* ==== E99DC E7AF:1EEC auto_gun_align_only */
void auto_gun_align_only(void)
 
 uVar3 = get_kV_code();
 uVar5 = C11(xo_AH,uVar3);
 local_c = uVar5;
 if (0x19 < uVar5) {
  agun_release_bus();
  local_c = 0x19;
  agun_set_kV_and_wait(0x19);
  if (gun_message != stop_word) {
   agun_request_bus(); } }
 uVar6 = get_CL();
 io_board_write(0xf0,0x31,'\0',0x80);
 io_board_write(0xf0,0x35,'\0',0x80);
 io_board_write(0xf0,0x30,'\0',0x80);
 io_board_write(0xf0,0x34,'\0',0x80);
 delay_100(10);
 gun_tilt_then_shift();
 delay_1000(2);
 if (uVar5 != local_c) {
  agun_release_bus();
  agun_set_kV_and_wait(uVar5);
  delay_1000(4);
  agun_request_bus(); }
 local_8 = 0xff;
 while (local_8 != 0) {
  cVar4 = send_1_word((char)end_word_5B04);
  local_8 = (uint)cVar4; }
 io_board_write(0xf0,0x31,'\0',(uint)result_tilt_X);
 io_board_write(0xf0,0x35,'\0',(uint)result_tilt_Y);
 bVar2 = result_tilt_Y;
 bVar1 = result_tilt_X;
 local_8 = 0xff;
 while (local_8 != 0) {
  cVar4 = send_1_word(bVar1);
  local_8 = (uint)cVar4; }
 local_8 = 0;
 for (gun_message = 0; gun_message != 0x8400; gun_message = gun_message & 0xff00) {
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (0x50 < local_8) break;
  local_8 = local_8 + 1; }
 local_8 = 0xff;
 while (local_8 != 0) {
  cVar4 = send_1_word(bVar2);
  local_8 = (uint)cVar4; }
 local_8 = 0;
 for (gun_message = 0; gun_message != 0x8600; gun_message = gun_message & 0xff00) {
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (0x50 < local_8) break;
  local_8 = local_8 + 1; }
 io_board_write(0xf0,0x30,'\0',(uint)result_shift_X);
 io_board_write(0xf0,0x34,'\0',(uint)result_shift_Y);
 bVar2 = result_shift_Y;
 bVar1 = result_shift_X;
 local_8 = 0xff;
 while (local_8 != 0) {
  cVar4 = send_1_word(bVar1);
  local_8 = (uint)cVar4; }
 local_8 = 0;
 for (gun_message = 0; gun_message != 0x8500; gun_message = gun_message & 0xff00) {
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (0x50 < local_8) break;
  local_8 = local_8 + 1; }
 local_8 = 0xff;
 while (local_8 != 0) {
  cVar4 = send_1_word(bVar2);
  local_8 = (uint)cVar4; }
 local_8 = 0;
 for (gun_message = 0; gun_message != 0x8700; gun_message = gun_message & 0xff00) {
  delay_100(1);
  get_message((uint *)&gun_message,0x40);
  if (0x50 < local_8) break;
  local_8 = local_8 + 1; }
 set_CL(uVar6);
 local_8 = 0xff;
 while (local_8 != 0) {
  cVar4 = send_2_words(0,(char)uVar6);
  local_8 = (uint)cVar4; }
 auto_contrast_brightness();
 return;
/* ==== E9CD8 E7AF:21E8 auto_gun (no caller found) */
void auto_gun(void)
 
 iVar1 = get_kV_change_mode();
 if (iVar1 == 1) {
  auto_filament();
  return; }
 auto_gun_full();
 return;
/* ==== E9D08 E7AF:2218 gun_tilt_then_shift */
void gun_tilt_then_shift(void)
 set_CL(0x369);
 quick_contrast_DC();
 gun_tilt_search();
 if (gun_message != stop_word) {
  set_CL(0x65);
  delay_100(0x14);
  quick_contrast_DC();
  gun_shift_search(); }
 return;
/* ==== E9D50 E7AF:2260 auto_gun_dispatch */
void auto_gun_dispatch(void)
 
 iVar2 = get_kV_change_mode();
 if (iVar2 != 1) {
  if (iVar2 != 0) {
   return; }
  uVar3 = get_41();
  cVar1 = (char)uVar3;
  if ((cVar1 == -0x6f) || (cVar1 == '\x01')) {
   auto_gun_full();
   return; }
  if (cVar1 != -0x5f) {
   if (cVar1 == -0x4f) {
    auto_gun_align_only(); }
   return; } }
 auto_filament();
 return;
/* ==== E9DB6 E9DB:0006 now_80_kV */
void now_80_kV(undefined1 param_1)
 kV_index = param_1;
 set_afd_level(0);
 eos_lens_currents_shadow();
 calc_focus_distance();
 eos_magnification_limits_shadow();
 eos_stig_rotation_shadow();
 eos_AFC_alignment_shadow();
 calc_focus_distance();
 return;
/* ==== E9DF0 E9DB:0040 now_81_filament */
void now_81_filament(undefined1 param_1)
 val_81_filament = param_1;
 return;
/* ==== E9E02 E9DB:0052 now_82_bias_coarse */
void now_82_bias_coarse(undefined1 param_1)
 val_82_bias_coarse = param_1;
 return;
/* ==== E9E14 E9DB:0064 now_83_bias_fine */
void now_83_bias_fine(undefined1 param_1)
 val_83_bias_fine = param_1;
 return;
/* ==== E9E26 E9DB:0076 now_84_tilt_X */
void now_84_tilt_X(undefined1 param_1)
 val_84_tilt_X = param_1;
 return;
/* ==== E9E38 E9DB:0088 now_85_shift_X */
void now_85_shift_X(undefined1 param_1)
 val_85_shift_X = param_1;
 return;
/* ==== E9E4A E9DB:009A now_86_tilt_Y */
void now_86_tilt_Y(undefined1 param_1)
 val_86_tilt_Y = param_1;
 return;
/* ==== E9E5C E9DB:00AC now_87_shift_Y */
void now_87_shift_Y(undefined1 param_1)
 val_87_shift_Y = param_1;
 return;
/* ==== E9E6E E9DB:00BE now_88_CL */
void now_88_CL(undefined2 param_1,undefined2 param_2)
 CL = param_2;
 return;
/* ==== E9E80 E9DB:00D0 now_89_OL */
void now_89_OL(int param_1,undefined2 param_2)
 if (param_1 == -0x7700) {
  OL = param_2;
  eos_lens_currents_shadow();
  calc_focus_distance();
  eos_magnification_limits_shadow();
  eos_stig_rotation_shadow();
  eos_AFC_alignment_shadow();
  calc_focus_distance();
  return; }
 if (param_1 == -0x76ff) {
  OL_fine = param_2; }
 return;
/* ==== E9EC8 E9DB:0118 now_8A_stig_X */
void now_8A_stig_X(undefined2 param_1,undefined2 param_2)
 stig_X = param_2;
 return;
/* ==== E9EDA E9DB:012A now_8B_stig_Y */
void now_8B_stig_Y(undefined2 param_1,undefined2 param_2)
 stig_Y = param_2;
 return;
/* ==== E9EEC E9DB:013C now_8C_dyn_focus_amount */
void now_8C_dyn_focus_amount(undefined1 param_1)
 dynamic_focus._0_1_ = param_1;
 return;
/* ==== E9EFE E9DB:014E now_8D_magnification */
void now_8D_magnification(undefined1 param_1)
 magnification = param_1;
 return;
/* ==== E9F10 E9DB:0160 now_8E_image_shift_X */
void now_8E_image_shift_X(undefined1 param_1)
 val_8E = param_1;
 return;
/* ==== E9F22 E9DB:0172 now_8F_image_shift_Y */
void now_8F_image_shift_Y(undefined1 param_1)
 val_8F = param_1;
 return;
/* ==== E9F34 E9DB:0184 now_90_AFC */
void now_90_AFC(undefined2 param_1,undefined2 param_2)
 AFC = param_2;
 return;
/* ==== E9F46 E9DB:0196 now_91_AFC_align_X */
void now_91_AFC_align_X(undefined1 param_1)
 val_91_AFC_align_X = param_1;
 return;
/* ==== E9F58 E9DB:01A8 now_92_AFC_align_Y */
void now_92_AFC_align_Y(undefined1 param_1)
 val_92_AFC_align_Y = param_1;
 return;
/* ==== E9F6A E9DB:01BA now_93_none */
undefined2 now_93_none(void)
 return 0x40;
/* ==== E9F76 E9DB:01C6 now_94_scan_rotation */
void now_94_scan_rotation(undefined2 param_1,undefined2 param_2)
 scan_rotation_deg = param_2;
 return;
/* ==== E9F88 E9DB:01D8 now_95_contrast */
void now_95_contrast(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x1fe)) {
  case 0xe9fe0:
   contrast_TOPO = param_2;
   return;
  case 0xe9feb:
   contrast_COMPO = param_2;
   return;
  case 0xe9ff6:
   contrast_SHADOW = param_2;
   return;
  case 0xea001:
   contrast_other = param_2;
   return;
  case 0xea00c:
   LVSE_contrast = param_2;
   return; } }
 contrast = param_2;
 return;
/* ==== EA022 E9DB:0272 now_96_brightness */
void now_96_brightness(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x298)) {
  case 0xea07a:
   brightness_TOPO = param_2;
   return;
  case 0xea085:
   brightness_COMPO = param_2;
   return;
  case 0xea090:
   brightness_SHADOW = param_2;
   return;
  case 0xea09b:
   brightness_other = param_2;
   return;
  case 0xea0a6:
   LVSE_brightness = param_2;
   return; } }
 brightness = param_2;
 return;
/* ==== EA0BC E9DB:030C now_97_shadow_contrast */
void now_97_shadow_contrast(undefined2 param_1,undefined2 param_2)
 shadow_contrast = param_2;
 return;
/* ==== EA0CE E9DB:031E now_98_COMPO_brightness */
void now_98_COMPO_brightness(undefined2 param_1,undefined2 param_2)
 COMPO_brightness_now = param_2;
 return;
/* ==== EA0E0 E9DB:0330 now_99_area_X */
undefined2 now_99_area_X(void)
 return 0x40;
/* ==== EA0EC E9DB:033C now_9A_area_Y */
undefined2 now_9A_area_Y(void)
 return 0x40;
/* ==== EA0F8 E9DB:0348 now_9B_none */
undefined2 now_9B_none(void)
 return 0x40;
/* ==== EA104 E9DB:0354 now_9C_none */
undefined2 now_9C_none(void)
 return 0x40;
/* ==== EA110 E9DB:0360 now_9D_none */
undefined2 now_9D_none(void)
 return 0x40;
/* ==== EA11C E9DB:036C now_9E_none */
undefined2 now_9E_none(void)
 return 0x40;
/* ==== EA128 E9DB:0378 now_9F_none */
undefined2 now_9F_none(void)
 return 0x40;
/* ==== EA134 E9DB:0384 get_kV_code */
undefined1 get_kV_code(void)
 return kV_index;
/* ==== EA146 E9DB:0396 get_now_81_filament */
undefined1 get_now_81_filament(void)
 return val_81_filament;
/* ==== EA158 E9DB:03A8 get_now_82_bias_coarse */
undefined1 get_now_82_bias_coarse(void)
 return val_82_bias_coarse;
/* ==== EA16A E9DB:03BA get_now_83_bias_fine */
undefined1 get_now_83_bias_fine(void)
 return val_83_bias_fine;
/* ==== EA17C E9DB:03CC get_now_84_tilt_X */
undefined1 get_now_84_tilt_X(void)
 return val_84_tilt_X;
/* ==== EA18E E9DB:03DE get_now_85_shift_X */
undefined1 get_now_85_shift_X(void)
 return val_85_shift_X;
/* ==== EA1A0 E9DB:03F0 get_now_86_tilt_Y */
undefined1 get_now_86_tilt_Y(void)
 return val_86_tilt_Y;
/* ==== EA1B2 E9DB:0402 get_now_87_shift_Y */
undefined1 get_now_87_shift_Y(void)
 return val_87_shift_Y;
/* ==== EA1C4 E9DB:0414 get_CL */
undefined2 get_CL(void)
 return CL;
/* ==== EA1D4 E9DB:0424 get_OL */
undefined2 get_OL(void)
 return OL;
/* ==== EA1E4 E9DB:0434 get_stig_X */
undefined2 get_stig_X(void)
 return stig_X;
/* ==== EA1F4 E9DB:0444 get_OL_fine */
undefined2 get_OL_fine(void)
 return OL_fine;
/* ==== EA204 E9DB:0454 get_stig_Y */
undefined2 get_stig_Y(void)
 return stig_Y;
/* ==== EA214 E9DB:0464 get_dynamic_focus */
undefined1 get_dynamic_focus(void)
 return (u8)dynamic_focus;
/* ==== EA226 E9DB:0476 get_magnification */
undefined1 get_magnification(void)
 return magnification;
/* ==== EA238 E9DB:0488 get_now_8E_image_shift_X */
undefined1 get_now_8E_image_shift_X(void)
 return val_8E;
/* ==== EA24A E9DB:049A get_now_8F_image_shift_Y */
undefined1 get_now_8F_image_shift_Y(void)
 return val_8F;
/* ==== EA25C E9DB:04AC get_AFC */
undefined2 get_AFC(void)
 return AFC;
/* ==== EA26C E9DB:04BC get_now_91_AFC_align_X */
undefined1 get_now_91_AFC_align_X(void)
 return val_91_AFC_align_X;
/* ==== EA27E E9DB:04CE get_now_92_AFC_align_Y */
undefined1 get_now_92_AFC_align_Y(void)
 return val_92_AFC_align_Y;
/* ==== EA290 E9DB:04E0 empty_EA290 */
undefined2 empty_EA290(void)
 return 0;
/* ==== EA29E E9DB:04EE get_scan_rotation_deg (no caller found) */
undefined2 get_scan_rotation_deg(void)
 return scan_rotation_deg;
/* ==== EA2AE E9DB:04FE get_contrast */
undefined2 get_contrast(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x524)) {
  case 0xea306:
   return contrast_TOPO;
  case 0xea30e:
   return contrast_COMPO;
  case 0xea316:
   return contrast_SHADOW;
  case 0xea31e:
   return contrast_other;
  case 0xea326:
   return LVSE_contrast; } }
 return contrast;
/* ==== EA336 E9DB:0586 get_brightness */
undefined2 get_brightness(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x5ac)) {
  case 0xea38e:
   return brightness_TOPO;
  case 0xea396:
   return brightness_COMPO;
  case 0xea39e:
   return brightness_SHADOW;
  case 0xea3a6:
   return brightness_other;
  case 0xea3ae:
   return LVSE_brightness; } }
 return brightness;
/* ==== EA3BE E9DB:060E get_now_97_shadow_contrast */
undefined2 get_now_97_shadow_contrast(void)
 return shadow_contrast;
/* ==== EA3CE E9DB:061E get_now_98_COMPO_brightness */
undefined2 get_now_98_COMPO_brightness(void)
 return COMPO_brightness_now;
/* ==== EA3DE E9DB:062E empty_EA3DE */
undefined2 empty_EA3DE(void)
 return 1;
/* ==== EA3EE E9DB:063E empty_EA3EE */
undefined2 empty_EA3EE(void)
 return 1;
/* ==== EA3FE E9DB:064E empty_EA3FE */
undefined2 empty_EA3FE(void)
 return 1;
/* ==== EA40E E9DB:065E empty_EA40E */
undefined2 empty_EA40E(void)
 return 1;
/* ==== EA41E E9DB:066E empty_EA41E */
undefined2 empty_EA41E(void)
 return 1;
/* ==== EA42E E9DB:067E empty_EA42E */
undefined2 empty_EA42E(void)
 return 1;
/* ==== EA43E E9DB:068E empty_EA43E */
undefined2 empty_EA43E(void)
 return 1;
/* ==== EA44E EA44:000E select_zsensor_input */
undefined2 select_zsensor_input(void)
 out(4,2);
 return 2;
/* ==== EA460 EA44:0020 set_zsensor_adc_dacs */
void set_zsensor_adc_dacs(void)
 
 uVar1 = get_zsensor_gain();
 out(0x10,uVar1);
 uVar1 = get_zsensor_offset();
 out(0x12,uVar1);
 return;
/* ==== EA48A EA44:004A sample_zsensor */
void sample_zsensor(uint *param_1)
 
 local_8 = 0;
 set_sample_clock(0,0x28);
 select_zsensor_input();
 set_zsensor_adc_dacs();
 set_scan_pattern(0);
 delay_10(5);
 clear_sampling_done();
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 select_video_input();
 set_video_adc_dacs();
 for (local_a = 0; (int)local_a < 0x100; local_a = local_a + 1) {
  local_8 = local_8 + *(byte *)((local_a & 0xff) + 0x8000); }
 local_8 = local_8 >> 8;
 fp_ulong_to_double();
 fp_sub_mem_d();
 fp_mul_mem_d();
 fp_sub_d();
 fp_double_to_float();
 working_distance_fp = local_8;
 working_distance_fp_p2 = local_8;
 *param_1 = local_8;
 ((uint *)param_1)[1] = local_8;
 return;
/* ==== EA584 EA44:0144 working_distance_mm */
void working_distance_mm(undefined2 *param_1,undefined2 *param_2)
 
 uVar1 = get_rx_78_stage_type();
 cVar6 = SBORROW2(uVar1,1);
 cVar5 = (int)(uVar1 - 1) < 0;
 uVar3 = uVar1 == 1;
 if ((bool)uVar3) {
LAB_e000_a5ae:
  in_stack_00000000 = 0x41a0;
  unaff_BP = 0; }
 else {
  cVar6 = SBORROW2(uVar1,2);
  cVar5 = (int)(uVar1 - 2) < 0;
  uVar3 = true;
  if (uVar1 == 2) goto LAB_e000_a5ae;
  cVar6 = SBORROW2(uVar1,3);
  cVar5 = (int)(uVar1 - 3) < 0;
  uVar3 = true;
  if (uVar1 == 3) goto LAB_e000_a5ae;
  cVar6 = SBORROW2(uVar1,4);
  cVar5 = (int)(uVar1 - 4) < 0;
  uVar3 = uVar1 == 4;
  if ((bool)uVar3) {
   fp_load_f_to_d();
   fp_sub_mem_d();
   fp_double_to_float(); }
  else {
   unaff_BP = working_distance_fp;
   in_stack_00000000 = working_distance_fp_p2; } }
 fp_test_f();
 iVar9 = (int)((ulong)param_1 >> 0x10);
 if (!(bool)uVar3 && cVar6 == cVar5) {
  puVar8 = (u16 *)0x4250;
  cVar6 = '\0';
  cVar5 = '\0';
  iVar7 = 0;
  fp_compare_f(0,0x4250,unaff_BP,in_stack_00000000);
  if (cVar6 != cVar5) {
   iVar2 = xo_DX;
   get_rx_1D_WD_correction();
   cVar6 = SBORROW2(iVar2,iVar2);
   cVar5 = '\0';
   fp_long_to_float();
   param_1 = (u16 *)C22(iVar7,param_2);
   fp_compare_f(iVar9,(uint)param_2,iVar7,(uint)puVar8);
   if (cVar6 == cVar5) {
    fp_rsub_mem_f();
    fp_store_f(iVar9,param_2);
    param_1 = (u16 *)C22(iVar9,puVar8);
    cVar6 = '\0';
    cVar5 = '\0';
    fp_compare_f(0,0x40a0,iVar7,(uint)puVar8);
    if (cVar6 == cVar5) {
     param_1 = (u16 *)C22(iVar9,puVar8);
     cVar6 = '\0';
     cVar5 = '\0';
     bVar4 = true;
     fp_compare_f(0,0x4240,iVar7,(uint)puVar8);
     if (!bVar4 && cVar6 == cVar5) {
      iVar7 = 0;
      puVar8 = (u16 *)0x4240; } }
    else {
     iVar7 = 0;
     puVar8 = (u16 *)0x40a0; } }
   else {
    iVar7 = 0;
    puVar8 = (u16 *)0x0; }
   *param_1 = iVar7;
   goto LAB_e000_a6b0; } }
 puVar8 = (u16 *)0x0;
 *param_1 = 0;
LAB_e000_a6b0:
 ((u16 *)param_1)[1] = puVar8;
 return;
/* ==== EA6BA EA44:027A zsensor_mm_limited */
void zsensor_mm_limited(undefined2 *param_1)
 
 uVar2 = working_distance_fp_p2;
 iVar1 = working_distance_fp;
 cVar5 = '\0';
 cVar4 = '\0';
 bVar3 = true;
 local_a = working_distance_fp;
 local_8 = working_distance_fp_p2;
 fp_test_f();
 if (!bVar3 && cVar5 == cVar4) {
  cVar5 = '\0';
  cVar4 = '\0';
  fp_compare_f(0,0x4250,iVar1,uVar2);
  if (cVar5 != cVar4) {
   cVar5 = '\0';
   cVar4 = '\0';
   fp_compare_f(0,0x40a0,iVar1,uVar2);
   if (cVar5 == cVar4) {
    cVar5 = '\0';
    cVar4 = '\0';
    bVar3 = true;
    fp_compare_f(0,0x4240,iVar1,uVar2);
    if (!bVar3 && cVar5 == cVar4) {
     local_a = 0;
     local_8 = 0x4240; } }
   else {
    local_a = 0;
    local_8 = 0x40a0; }
   *param_1 = local_a;
   goto LAB_e000_a754; } }
 local_8 = 0;
 *param_1 = 0;
LAB_e000_a754:
 ((u16 *)param_1)[1] = local_8;
 return;
/* ==== EA75E EA44:031E report_working_distance */
void report_working_distance(void)
 
 local_7 = -1;
 zsensor_mm_limited((u16 *)C22(unaff_SS,local_c + -3));
 fp_store_f_local(in_stack_0000ffee,in_stack_0000fff0);
 uVar1 = fp_to_int();
 if ((int)uVar1 != sent_WD) {
  while (local_7 != '\0') {
   local_7 = send_1_word((char)uVar1); } }
 sent_WD = (int)uVar1;
 return;
/* ==== EA7BC EA7B:000C clear_focus_curves */
void clear_focus_curves(void)
 
 for (local_4 = 0; local_4 < 0x180; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0x484c) = 0;
  *(u16 *)(local_4 * 4 + 0x484e) = 0; }
 for (local_4 = 0; local_4 < 0x60; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0xdca) = 0;
  *(u16 *)(local_4 * 4 + 0xdcc) = 0; }
 for (local_4 = 0; local_4 < 0x60; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0xf4a) = 0;
  *(u16 *)(local_4 * 4 + 0xf4c) = 0; }
 for (local_4 = 0; local_4 < 0x60; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0x10ca) = 0;
  *(u16 *)(local_4 * 4 + 0x10cc) = 0; }
 for (local_4 = 0; local_4 < 0x20; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0x124a) = 0;
  *(u16 *)(local_4 * 4 + 0x124c) = 0; }
 return;
/* ==== EA89A EA7B:00EA save_OL_last_focus */
void save_OL_last_focus(void)
 OL_last_focus = get_OL();
 return;
/* ==== EA8AE EA7B:00FE get_OL_last_focus */
undefined2 get_OL_last_focus(void)
 return OL_last_focus;
/* ==== EA8BE EA7B:010E save_mag_last_focus */
void save_mag_last_focus(void)
 
 uVar1 = get_magnification();
 mag_last_focus = C11(xo_AH,uVar1);
 return;
/* ==== EA8D2 EA7B:0122 get_mag_last_focus */
undefined2 get_mag_last_focus(void)
 return mag_last_focus;
/* ==== EA8E2 EA7B:0132 save_CL_last_focus */
void save_CL_last_focus(void)
 CL_last_focus = get_CL();
 return;
/* ==== EA8F6 EA7B:0146 get_CL_last_focus */
undefined2 get_CL_last_focus(void)
 return CL_last_focus;
/* ==== EA906 EA7B:0156 save_kV_last_focus */
void save_kV_last_focus(void)
 
 uVar1 = get_kV_code();
 kV_last_focus = C11(xo_AH,uVar1);
 return;
/* ==== EA91A EA7B:016A get_kV_last_focus */
undefined2 get_kV_last_focus(void)
 return kV_last_focus;
/* ==== EA92A EA7B:017A OL_change */
void OL_change(void)
 get_OL_last_focus();
 get_OL();
 return;
/* ==== EA96A EA7B:01BA mag_changed */
undefined2 mag_changed(void)
 
 iVar2 = get_mag_last_focus();
 uVar1 = get_magnification();
 if (iVar2 == C11(xo_AH,uVar1)) {
  return 0; }
 return 1;
/* ==== EA9A6 EA7B:01F6 CL_changed */
undefined2 CL_changed(void)
 
 iVar1 = get_CL_last_focus();
 iVar2 = get_CL();
 if (iVar1 == iVar2) {
  return 0; }
 return 1;
/* ==== EA9E2 EA7B:0232 kV_changed */
undefined2 kV_changed(void)
 
 iVar2 = get_kV_last_focus();
 uVar1 = get_kV_code();
 if (iVar2 == C11(xo_AH,uVar1)) {
  return 0; }
 return 1;
/* ==== EAA1E EA7B:026E WD_changed_mm */
void WD_changed_mm(void)
 
 WD_change_abs((u16 *)C22(unaff_SS,local_6 + -3));
 fp_store_f_local(in_stack_0000fff4,in_stack_0000fff6);
 fp_store_f(in_stack_0000fff4,in_stack_0000fff6);
 return;
/* ==== EAA4E EA7B:029E read_kV_unused (no caller found) */
void read_kV_unused(void)
 get_kV_code();
 return;
/* ==== EAA60 EA7B:02B0 swing_now */
void swing_now(void)
 measure_swing();
 return;
/* ==== EAA70 EA7B:02C0 clock_by_kV_mag (no caller found) */
void near clock_by_kV_mag(void)
 
 uVar1 = get_kV_code();
 if (C11(xo_AH,uVar1) < 0x15) {
  uVar1 = get_magnification();
  if (0x37 < C11(xo_AH_00,uVar1)) {
   uVar1 = 0x3c;
   goto LAB_e000_aa95; } }
 uVar1 = 0x50;
LAB_e000_aa95:
 set_sample_clock(0,uVar1);
 return;
/* ==== EAAA4 EA7B:02F4 pattern_1C_24_by_WD (no caller found) */
undefined2 near pattern_1C_24_by_WD(void)
 
 uVar4 = 0xea7b;
 puVar3 = (u16 *)0xaaba;
 uVar1 = get_kV_code();
 if (C11(xo_AH,uVar1) < 0x19) {
  local_4 = 0x1c; }
 else {
  local_4 = 0x24; }
 working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3),puVar3);
 fp_store_f_local(puVar3,uVar4);
 uVar2 = fp_to_int();
 if ((uint)uVar2 < 10) {
  uVar1 = get_kV_code();
  if (C11(xo_AH_00,uVar1) < 0x19) {
   local_4 = 0x24; } }
 return local_4;
/* ==== EAB04 EA7B:0354 min_swing_for_focus */
int min_swing_for_focus(void)
 if ((target_peak_to_peak_p2 == 0) && (target_peak_to_peak < 0x14)) {
  return 0x20; }
 return target_peak_to_peak - 0xe;
/* ==== EAB48 EA7B:0398 settle_video (no caller found) */
void near settle_video(void)
 scan_auto_DC();
 scan_auto_AC();
 delay_100(1);
 return;
/* ==== EAB6A EA7B:03BA measure_swing */
uint measure_swing(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_10(5);
 start_sampling();
 do {
  iVar2 = sampling_done(); } while (iVar2 == 0);
 clear_sampling_done();
 mean_peak_to_peak((uint *)&swing_reading,0x40,0x200,0x20,(undefined *)0x4fe);
 if ((swing_reading_p2 == 0) && (swing_reading < 0x10)) {
  swing_result = 0; }
 else {
  iVar2 = 4;
  swing_result = swing_reading;
  uVar3 = swing_reading_p2;
  do {
   uVar1 = uVar3 & 1;
   uVar3 = uVar3 >> 1;
   swing_result = (uint)(CONCAT12(uVar1 != 0,swing_result) >> 1);
   iVar2 = iVar2 + -1; } while (iVar2 != 0); }
 return swing_result;
/* ==== EABFE EA7B:044E measure_swing_raw (no caller found) */
uint near measure_swing_raw(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_10(5);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 uVar2 = sharpness(0x200);
 if ((in_DX == 0) && (uVar2 < 0x1fc)) {
  return 0; }
 uVar2 = long_divide_unsigned(0x1fc,0);
 return uVar2;
/* ==== EAC86 EA7B:04D6 zsensor_minus_EOS_distance */
int zsensor_minus_EOS_distance(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3),in_stack_0000ffee);
 fp_store_f_local(in_stack_0000ffee,in_stack_0000fff0);
 uVar3 = fp_to_int();
 uVar1 = (uint)uVar3;
 uVar2 = get_focus_distance();
 if ((uVar2 < 0x14) || (600 < uVar2)) {
  return -1; }
 uVar2 = uVar2 / 10;
 if ((uVar1 < 3) || (0x34 < uVar1)) {
  local_8 = -1; }
 else if (uVar1 < uVar2) {
  local_8 = uVar2 - uVar1; }
 else {
  local_8 = uVar1 - uVar2; }
 return local_8;
/* ==== EAD1E EA7B:056E WD_change_abs */
void WD_change_abs(undefined2 *param_1)
 
 working_distance_mm((int *)C22(0x40,&local_6),(u16 *)&watch_falls);
 get_saved_WD_mm((int *)C22(0x40,&local_a));
 cVar2 = SCARRY2((int)(auStackY_98 + 0x84),4);
 cVar1 = (int)(local_c + -4) < 0;
 fp_compare_f(local_a,local_8,local_6,local_4);
 if (cVar2 == cVar1) {
  iVar3 = local_6;
  uVar4 = local_4; }
 else {
  iVar3 = local_a;
  uVar4 = local_8; }
 fp_sub_mem_f();
 save_WD_mm();
 *param_1 = iVar3;
 ((u16 *)param_1)[1] = uVar4;
 return;
/* ==== EAD98 EA7B:05E8 contrast_usable */
undefined1 contrast_usable(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 delay_10(5);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 average_level((uint *)&usable_reading,0x40,0x200,(undefined *)0x586);
 if ((usable_reading_p2 == 0) && (usable_reading < 0x200)) {
  usable_reading = 0;
  usable_reading_p2 = 0; }
 else {
  iVar1 = 9;
  do {
   uVar2 = usable_reading_p2 & 1;
   usable_reading_p2 = usable_reading_p2 >> 1;
   usable_reading = (uint)(CONCAT12(uVar2 != 0,usable_reading) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 if ((target_average_p2 < usable_reading_p2) ||
  ((target_average_p2 == usable_reading_p2 && (target_average <= usable_reading)))) {
  uVar2 = usable_reading - target_average;
  iVar1 = (usable_reading_p2 - target_average_p2) - (uint)(usable_reading < target_average); }
 else {
  uVar2 = target_average - usable_reading;
  iVar1 = (target_average_p2 - usable_reading_p2) - (uint)(target_average < usable_reading); }
 uVar3 = get_contrast();
 if (((uVar3 < 0x4c0) || (iVar1 != 0)) || (0x31 < uVar2)) {
  local_3 = 0; }
 else {
  local_3 = 1; }
 return local_3;
/* ==== EAEAE EA7B:06FE set_afd_level */
void set_afd_level(undefined1 param_1)
 afd_level = param_1;
 return;
/* ==== EAEC0 EA7B:0710 get_afd_level */
undefined1 get_afd_level(void)
 return afd_level;
/* ==== EAED0 EA7B:0720 AFC_result_zone */
undefined1 near AFC_result_zone(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x401) || (0xbff < uVar1)) {
  if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
   local_5 = 0; }
  else {
   local_5 = 2; } }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EAF22 EA7B:0772 AFC_in_600_A00 */
undefined1 near AFC_in_600_A00(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EAF60 EA7B:07B0 AFC_in_700_900 (no caller found) */
undefined1 near AFC_in_700_900(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x701) || (0x8ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EAF9E EA7B:07EE AFC_full_range */
void near AFC_full_range(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 uVar1 = find_AFC_sweep(0,0xfff,0xc0,0x100,0xdca,0x40);
 keep_focus_curve(0,0xfff,0xc0,uVar1,1);
 AFC_result_zone();
 return;
/* ==== EB00E EA7B:085E AFC_full_range_low_mag */
void near AFC_full_range_low_mag(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 uVar1 = find_AFC_sweep(0,0xfff,0x100,0x200,0xdca,0x40);
 keep_focus_curve(0,0xfff,0x100,uVar1,1);
 AFC_result_zone();
 return;
/* ==== EB080 EA7B:08D0 AFC_medium */
void near AFC_medium(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 uVar1 = find_AFC_sweep(0x400,0xc00,0x40,0x100,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x40,uVar1,2);
 AFC_in_600_A00();
 return;
/* ==== EB0F0 EA7B:0940 AFC_medium_pattern21 (no caller found) */
void near AFC_medium_pattern21(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0x21);
 uVar1 = find_AFC_sweep(0x400,0xc00,0x40,0x200,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x40,uVar1,2);
 AFC_in_600_A00();
 return;
/* ==== EB162 EA7B:09B2 AFC_medium_low_mag */
void near AFC_medium_low_mag(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 uVar2 = find_AFC_sweep(0x400,0xc00,0x80,0x400,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x80,uVar2,2);
 AFC_in_600_A00();
 return;
/* ==== EB1E2 EA7B:0A32 AFC_medium_again */
void AFC_medium_again(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 uVar1 = find_AFC_sweep(0x400,0xc00,0x40,0x200,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x40,uVar1,2);
 AFC_in_600_A00();
 return;
/* ==== EB254 EA7B:0AA4 AFC_medium_low_mag_again */
void AFC_medium_low_mag_again(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0xfc);
 uVar2 = find_AFC_sweep(0x400,0xc00,0x80,0x400,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x80,uVar2,2);
 AFC_in_600_A00();
 return;
/* ==== EB2DA EA7B:0B2A AFC_fine_WD_below_40 */
undefined1 near AFC_fine_WD_below_40(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar2 = get_AFC();
 uVar1 = get_magnification();
 uVar4 = C11(xo_AH,uVar1);
 if ((uVar4 < 0x62) || (0x87 < uVar4)) {
  if ((uVar4 < 0x58) || (0x61 < uVar4)) {
   if ((uVar4 < 0x47) || (0x57 < uVar4)) {
    if ((uVar4 < 0x38) || (0x46 < uVar4)) {
     local_c = 0x18;
     local_8 = iVar2 - 0x120;
     iVar2 = iVar2 + 0x120; }
    else {
     local_c = 0x14;
     local_8 = iVar2 - 0xe0;
     iVar2 = iVar2 + 0xe0; } }
   else {
    local_c = 0x10;
    local_8 = iVar2 - 0xb0;
    iVar2 = iVar2 + 0xb0; } }
  else {
   local_c = 0x10;
   local_8 = iVar2 - 0x90;
   iVar2 = iVar2 + 0x90; } }
 else {
  local_c = 0xc;
  local_8 = iVar2 - 0x80;
  iVar2 = iVar2 + 0x80; }
 uVar3 = find_AFC_until_peak(local_8,iVar2,local_c,0x200,0x10ca,0x40,5);
 keep_focus_curve(local_8,iVar2,local_c,uVar3,3);
 if ((0x37 < uVar4) && (uVar4 < 0x6f)) {
  uVar4 = get_AFC();
  if ((uVar4 <= local_c * 2 + local_8) || ((uint)(iVar2 + local_c * -2) <= uVar4)) {
   return 0; } }
 return 1;
/* ==== EB442 EA7B:0C92 AFC_fine_WD_from_40 */
undefined1 near AFC_fine_WD_from_40(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar2 = get_AFC();
 uVar1 = get_magnification();
 uVar4 = C11(xo_AH,uVar1);
 if (uVar4 < 0x4e) {
  local_c = 10;
  local_8 = iVar2 - 0xc0;
  iVar2 = iVar2 + 0xc0; }
 else {
  local_c = 8;
  local_8 = iVar2 - 0x80;
  iVar2 = iVar2 + 0x80; }
 uVar3 = find_AFC_until_peak(local_8,iVar2,local_c,0x200,0x10ca,0x40,5);
 keep_focus_curve(local_8,iVar2,local_c,uVar3,3);
 if ((0x37 < uVar4) && (uVar4 < 0x6f)) {
  uVar4 = get_AFC();
  if ((uVar4 <= local_c * 2 + local_8) || ((uint)(iVar2 + local_c * -2) <= uVar4)) {
   return 0; } }
 return 1;
/* ==== EB53C EA7B:0D8C AFC_finest */
void AFC_finest(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xfc);
 uVar4 = 0xe0c5;
 puVar3 = (u16 *)0xb562;
 iVar1 = get_AFC();
 working_distance_mm((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x20)),puVar3);
 fp_store_f_local(puVar3,uVar4);
 fp_to_int();
 uVar2 = find_AFC_all(iVar1 - 0x18U,iVar1 + 0x18,8,0x400,0x124a,0x40);
 keep_focus_curve(iVar1 - 0x18U,iVar1 + 0x18,8,uVar2,4);
 return;
/* ==== EB5DA EA7B:0E2A AFC_fine_low_mag */
void near AFC_fine_low_mag(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x22) {
  uVar1 = 0xe6; }
 else {
  uVar1 = 0xb4; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 iVar2 = get_AFC();
 uVar3 = find_AFC_until_peak(iVar2 - 0x100U,iVar2 + 0x100,0x18,0x400,0x10ca,0x40,5);
 keep_focus_curve(iVar2 - 0x100U,iVar2 + 0x100,0x18,uVar3,3);
 AFC_in_600_A00();
 return;
/* ==== EB67A EA7B:0ECA AFC_fine */
undefined1 AFC_fine(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3),in_stack_0000ffee);
 fp_store_f_local(in_stack_0000ffee,in_stack_0000fff0);
 uVar2 = fp_to_int();
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_7 = AFC_fine_low_mag(); }
 else if ((uint)uVar2 < 0x28) {
  local_7 = AFC_fine_WD_below_40(); }
 else {
  local_7 = AFC_fine_WD_from_40(); }
 return local_7;
/* ==== EB6E8 EA7B:0F38 afd_fine */
void afd_fine(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3),in_stack_0000ffee);
 fp_store_f_local(in_stack_0000ffee,in_stack_0000fff0);
 uVar3 = fp_to_int();
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_7 = AFC_fine_low_mag();
  iVar2 = 3; }
 else {
  if ((uint)uVar3 < 0x28) {
   local_7 = AFC_fine_WD_below_40(); }
  else {
   local_7 = AFC_fine_WD_from_40(); }
  if (local_7 == '\0') goto LAB_e000_b760;
  AFC_finest();
  iVar2 = 4; }
 set_focus_method(iVar2);
LAB_e000_b760:
 if (local_7 == '\0') {
  if (C11(xo_AH,uVar1) < 0x42) {
   AFC_medium_low_mag_again();
   AFC_fine_low_mag();
   iVar2 = 2; }
  else {
   AFC_medium_again();
   AFC_fine();
   AFC_finest();
   iVar2 = 5; }
  set_focus_method(iVar2); }
 return;
/* ==== EB794 EA7B:0FE4 afd_AFC_loop */
void near afd_AFC_loop(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3),in_stack_0000ffec);
 fp_store_f_local(in_stack_0000ffec,in_stack_0000ffee);
 fp_to_int();
 local_4 = 0;
 do {
  if (4 < local_4) {
   return; }
  uVar1 = get_magnification();
  if (C11(xo_AH,uVar1) < 0x42) {
   cVar2 = AFC_full_range_low_mag(); }
  else {
   cVar2 = AFC_full_range(); }
  if (cVar2 == '\0') {
   move_AFC_offset_into_OL(); }
  else {
   if (cVar2 == '\x01') {
    move_AFC_offset_into_OL();
    return; }
   if (cVar2 == '\x02') {
    return; } }
  local_4 = local_4 + 1; } while( true );
/* ==== EB826 EA7B:1076 afd_medium */
void afd_medium(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x42) {
  cVar2 = AFC_medium_low_mag();
  if (cVar2 == '\0') {
   move_OL_and_AFC_again(); }
  cVar2 = AFC_fine_low_mag();
  if (cVar2 == '\0') {
   move_OL_and_AFC_again();
   AFC_fine_low_mag(); } }
 else {
  cVar2 = AFC_medium();
  if (cVar2 == '\0') {
   move_OL_and_AFC_again(); }
  cVar2 = AFC_fine();
  if (cVar2 == '\0') {
   move_OL_and_AFC_again();
   AFC_fine();
   return; } }
 return;
/* ==== EB888 EA7B:10D8 afd_AFC_then_medium */
void afd_AFC_then_medium(void)
 afd_AFC_loop();
 afd_medium();
 return;
/* ==== EB89C EA7B:10EC move_OL_and_AFC_again */
void move_OL_and_AFC_again(void)
 
 uVar1 = get_magnification();
 if (0x17 < C11(xo_AH,uVar1)) {
  uVar1 = get_magnification();
  if (0x41 < C11(xo_AH_00,uVar1)) {
   move_AFC_offset_into_OL();
   AFC_medium_again();
   return; }
  move_AFC_offset_into_OL();
  AFC_medium_low_mag_again(); }
 return;
/* ==== EB8E6 EA7B:1136 afd_full_by_mag */
void afd_full_by_mag(void)
 
 uVar1 = get_magnification();
 uVar2 = C11(xo_AH,uVar1);
 uVar6 = 0xe9db;
 puVar5 = (u16 *)0xb912;
 get_kV_code();
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3),puVar5);
 fp_store_f_local(puVar5,uVar6);
 uVar4 = fp_to_int();
 uVar3 = (uint)uVar4;
 if (uVar2 < 0x42) {
  OL_sweep_low_mag();
  return; }
 if ((uVar2 < 0x42) || (0x71 < uVar2)) {
  OL_sweep_high_mag();
  return; }
 if ((uVar3 != 0) && (uVar3 < 0x28)) {
  OL_sweep_by_WD_below_40();
  return; }
 if ((uVar3 < 0x28) || (0x3c < uVar3)) {
  afd_wide_search();
  return; }
 OL_sweep_WD_40_60();
 return;
/* ==== EB990 EA7B:11E0 afd_level_by_WD_unused (no caller found) */
void near afd_level_by_WD_unused(char param_1)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3),in_stack_0000fff2);
 fp_store_f_local(in_stack_0000fff2,in_stack_0000fff4);
 uVar1 = fp_to_int();
 if (((uint)uVar1 < 0x10) || (param_1 != '\x03')) {
  unused_level = param_1;
  return; }
 unused_level = 2;
 return;
/* ==== EB9E2 EA7B:1232 get_unused_level (no caller found) */
undefined1 get_unused_level(void)
 return unused_level;
/* ==== EB9F2 EA7B:1242 set_kV_run_pending (no caller found) */
void set_kV_run_pending(undefined1 param_1)
 kV_run_pending = param_1;
 return;
/* ==== EBA04 EA7B:1254 clear_kV_run_pending */
void clear_kV_run_pending(void)
 kV_run_pending = 0;
 return;
/* ==== EBA16 EA7B:1266 get_kV_run_pending */
undefined1 get_kV_run_pending(void)
 return kV_run_pending;
/* ==== EBA26 EA7B:1276 afd_old_sequence (no caller found) */
void near afd_old_sequence(void)
 scan_auto_AC();
 save_magnification();
 save_contrast();
 min_magnification_18();
 get_magnification();
 OL_sweep_older();
 afd_AFC_then_medium();
 restore_magnification_if_changed();
 restore_contrast_if_changed();
 save_WD_mm();
 send_AFC();
 return;
/* ==== EBA7A EA7B:12CA afd_secondary */
void afd_secondary(void)
 
 clear_focus_curves();
 cVar1 = get_first_afd_done();
 if (cVar1 == '\0') {
  quick_contrast_DC();
  scan_auto_AC();
  afd_wide_search();
  afd_AFC_then_medium();
  auto_contrast_brightness();
  set_first_afd_done(1);
  set_afd_level(0);
  set_focus_method(0);
  return; }
 save_magnification();
 uVar4 = OL_change();
 if (uVar4 < 8) {
  if (uVar4 < 5) {
   if ((((uVar4 < 3) && (iVar7 = mag_changed(), iVar7 != 1)) && (iVar7 = CL_changed(), iVar7 != 1)) &&
    (cVar1 = get_afd_level(), cVar1 != '\x03')) {
    uVar4 = 3; }
   else {
    uVar4 = 2; } }
  else {
   uVar4 = 1; } }
 else {
  uVar4 = 0; }
 iVar7 = -0x1f3b;
 set_afd_level((char)uVar4);
 WD_changed_mm();
 cVar6 = SCARRY2((int)(auStackY_98 + 0x80),4);
 cVar1 = (int)(auStackY_98 + 0x84) < 0;
 fp_store_f_local(iVar7,uVar4);
 fp_compare_f(-0x6666,0x3e99,iVar7,uVar4);
 if (cVar6 == cVar1) {
  set_afd_level(0); }
 cVar1 = contrast_usable();
 if (cVar1 == '\0') {
  quick_contrast_DC(); }
 uVar4 = min_swing_for_focus();
 uVar5 = swing_now();
 if (uVar5 < uVar4) {
  set_afd_level(0); }
 iVar7 = kV_changed();
 if (iVar7 != 0) {
  set_afd_level(0); }
 uVar4 = zsensor_minus_EOS_distance();
 if (uVar4 < 6) {
  if (uVar4 == 0xffff) {
   uVar2 = 0xff;
   goto LAB_e000_bbad; } }
 else {
  uVar2 = 0;
LAB_e000_bbad:
  set_afd_level(uVar2); }
 bVar3 = get_afd_level();
 set_focus_method((uint)bVar3);
 scan_auto_AC();
 cVar6 = get_afd_level();
 if (cVar6 == '\0') {
LAB_e000_bc01:
  afd_full_by_mag(); }
 else {
  cVar6 = get_afd_level();
  if (cVar6 != '\x01') {
   cVar6 = get_afd_level();
   if (cVar6 == '\x02') {
    afd_medium();
    goto LAB_e000_bc08; }
   cVar6 = get_afd_level();
   if (cVar6 == '\x03') {
    afd_fine();
    goto LAB_e000_bc08; }
   cVar6 = get_afd_level();
   if (cVar6 != -1) goto LAB_e000_bc01;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_e000_bc08:
 send_AFC();
 if (cVar1 == '\0') {
  auto_contrast_brightness(); }
 save_OL_last_focus();
 save_CL_last_focus();
 save_kV_last_focus();
 save_mag_last_focus();
 return;
/* ==== EBC2E EBC2:000E delay_1000 */
void delay_1000(int param_1)
 
 for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
  delay_100us_units(1000); }
 return;
/* ==== EBC5C EBC2:003C delay_100 */
void delay_100(int param_1)
 
 for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
  delay_100us_units(100); }
 return;
/* ==== EBC8A EBC2:006A delay_10 */
void delay_10(int param_1)
 
 for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
  delay_100us_units(10); }
 return;
/* ==== EBCB8 EBCB:0008 dispatch_message */
void dispatch_message(uint param_1,undefined2 param_2)
 
 if (param_1 != 0xffff) {
  if ((param_1 & 0xf000) == 0x7000) {
   puVar6 = auStack_34;
   puVar5 = &param_1;
   COPYWORDS(0x14);
   puVar3 = (u16 *)((param_1 >> 8 & 0xf) * 4 + 0x5e4);
   (*(code *)*puVar3)(0xebcb); }
  else {
   if ((param_1 & 0xf000) == 0x8000) {
    local_4 = param_1 >> 8 & 0xf; }
   else {
    if ((param_1 & 0xf000) != 0x9000) {
     if ((param_1 != 0) && (param_1 < 0x1f0c)) {
      puVar6 = auStack_34;
      puVar5 = &param_1;
      COPYWORDS(0x14);
      puVar3 = (u16 *)((param_1 >> 8) * 4 + 0x424);
      (*(code *)*puVar3)(0xebcb);
      return; }
     if ((0x1fff < (param_1 & 0xff00)) && ((param_1 & 0xff00) < 0x3f01)) {
      local_6 = (param_1 & 0xf00) >> 8;
      if ((param_1 & 0xf000) == 0x3000) {
       local_6 = local_6 + 0x10; }
      puVar6 = auStack_34;
      puVar5 = &param_1;
      COPYWORDS(0x14);
      puVar3 = (u16 *)(local_6 * 4 + 0x4a4);
      (*(code *)*puVar3)(0xebcb);
      return; }
     if ((0x3fff < (param_1 & 0xff00)) && ((param_1 & 0xff00) < 0x5f01)) {
      local_6 = (param_1 & 0xf00) >> 8;
      if ((param_1 & 0xf000) == 0x5000) {
       local_6 = local_6 + 0x10; }
      puVar6 = auStack_34;
      puVar5 = &param_1;
      COPYWORDS(0x14);
      puVar3 = (u16 *)(local_6 * 4 + 0x524);
      (*(code *)*puVar3)(0xebcb);
      return; }
     if ((param_1 & 0xff00) < 0x6000) {
      return; }
     if (0x6f00 < (param_1 & 0xff00)) {
      return; }
     puVar6 = auStack_34;
     puVar5 = &param_1;
     COPYWORDS(0x14);
     puVar3 = (u16 *)(((param_1 & 0xf00) >> 8) * 4 + 0x5a4);
     (*(code *)*puVar3)(0xebcb);
     return; }
    local_4 = (param_1 >> 8 & 0xf) + 0x10; }
   uStack_e = param_2;
   uStack_10 = param_1;
   puVar3 = (u16 *)(local_4 * 4 + 0x1e2);
   uStack_12 = 0xebcb;
   uStack_14 = 0xbd42;
   (*(code *)*puVar3)();
   puVar6 = auStack_34;
   puVar5 = &param_1;
   COPYWORDS(0x14);
   puVar3 = (u16 *)(local_4 * 4 + 0x624);
   (*(code *)*puVar3)(0xebcb); } }
 return;
/* ==== EBEBC EBCB:020C get_message */
undefined2 * get_message(uint *param_1,undefined2 param_2)
 
 uVar11 = 0xf99a;
 cVar5 = message_waiting();
 if (cVar5 == '\0') {
  uStack_b8 = 0xf99a;
  uVar11 = 0xf9a5;
  uStack_ba = 0xbee5;
  uVar6 = receive_message((byte *)C22(unaff_SS,local_82));
  if (((char)uVar6 != '\0') && (local_82[0] < 0xa1)) {
   local_aa = local_42;
   local_a8 = local_40;
   local_a6 = local_3e;
   local_a4 = local_3c;
   goto LAB_e000_bf17; } }
 local_aa = 0xffff;
LAB_e000_bf17:
 if ((local_aa < 0x1e00) || (0x1e0f < local_aa)) {
  if ((0x1eff < local_aa) && (local_aa < 0x1f0a)) {
   uVar7 = local_aa & 0xf;
   unaff_DI = auStack_132;
   pbVar9 = local_82;
   COPYWORDS(0x40);
   puVar3 = (u16 *)(uVar7 * 4 + 0x884);
   (*(code *)*puVar3)(uVar11); } }
 else {
  uVar7 = local_aa & 0xf;
  unaff_DI = auStack_132;
  pbVar9 = local_82;
  COPYWORDS(0x40);
  puVar3 = (u16 *)(uVar7 * 4 + 0x8ac);
  (*(code *)*puVar3)(uVar11); }
 puVar10 = &local_aa;
 COPYWORDS(0x14);
 return unaff_DI;
/* ==== EBFB8 EBFB:0008 rx_00_kV */
void rx_00_kV(uint param_1,undefined2 param_2)
 word_00_kV = param_1;
 eos_kV_shadow(param_1);
 set_afd_level(0);
 return;
/* ==== EBFE0 EBFB:0030 rx_01_filament */
void rx_01_filament(undefined2 param_1)
 word_01_filament = param_1;
 return;
/* ==== EBFF2 EBFB:0042 rx_02_bias_coarse */
void rx_02_bias_coarse(undefined2 param_1)
 word_02_bias_coarse = param_1;
 return;
/* ==== EC004 EBFB:0054 rx_03_bias_fine */
void rx_03_bias_fine(undefined2 param_1)
 word_03_bias_fine = param_1;
 return;
/* ==== EC016 EBFB:0066 rx_04_tilt_X */
void rx_04_tilt_X(undefined2 param_1)
 word_04_tilt_X = param_1;
 return;
/* ==== EC028 EBFB:0078 rx_05_shift_X */
void rx_05_shift_X(undefined2 param_1)
 word_05_shift_X = param_1;
 return;
/* ==== EC03A EBFB:008A rx_06_tilt_Y */
void rx_06_tilt_Y(undefined2 param_1)
 word_06_tilt_Y = param_1;
 return;
/* ==== EC04C EBFB:009C rx_07_shift_Y */
void rx_07_shift_Y(undefined2 param_1)
 word_07_shift_Y = param_1;
 return;
/* ==== EC05E EBFB:00AE rx_08_CL */
void rx_08_CL(undefined2 param_1,undefined2 param_2)
 word_08_CL = param_2;
 CL = param_2;
 return;
/* ==== EC07C EBFB:00CC rx_09_OL */
void rx_09_OL(int param_1,undefined2 param_2)
 if (param_1 == 0x900) {
  word_09_OL = param_2; }
 else {
  word_0901_OL_fine = param_2; }
 set_afd_level(0);
 return;
/* ==== EC0A4 EBFB:00F4 rx_0A_stig_X */
void rx_0A_stig_X(undefined2 param_1,undefined2 param_2)
 word_0A_stig_X = param_2;
 return;
/* ==== EC0B6 EBFB:0106 rx_0B_stig_Y */
void rx_0B_stig_Y(undefined2 param_1,undefined2 param_2)
 word_0B_stig_Y = param_2;
 return;
/* ==== EC0C8 EBFB:0118 rx_0C_dyn_focus_amount */
void rx_0C_dyn_focus_amount(uint param_1,undefined2 param_2)
 word_0C_dyn_focus_amount = param_1;
 eos_dynamic_focus_amount_shadow(param_1);
 return;
/* ==== EC0E8 EBFB:0138 rx_0D_magnification */
void rx_0D_magnification(uint param_1,undefined2 param_2)
 word_0D_magnification = param_1;
 eos_magnification_shadow(param_1);
 return;
/* ==== EC108 EBFB:0158 rx_0E_image_shift_X */
void rx_0E_image_shift_X(undefined2 param_1)
 word_0E_image_shift_X = param_1;
 return;
/* ==== EC11A EBFB:016A rx_0F_image_shift_Y */
void rx_0F_image_shift_Y(undefined2 param_1)
 word_0F_image_shift_Y = param_1;
 return;
/* ==== EC12C EBFB:017C rx_10_AFC */
void rx_10_AFC(undefined2 param_1,undefined2 param_2)
 word_10_AFC = param_2;
 return;
/* ==== EC13E EBFB:018E rx_11_AFC_align_X */
void rx_11_AFC_align_X(undefined2 param_1)
 word_11_AFC_align_X = param_1;
 return;
/* ==== EC150 EBFB:01A0 rx_12_AFC_align_Y */
void rx_12_AFC_align_Y(undefined2 param_1)
 word_12_AFC_align_Y = param_1;
 return;
/* ==== EC162 EBFB:01B2 rx_13_none */
undefined2 rx_13_none(void)
 return 0x40;
/* ==== EC16E EBFB:01BE rx_14_scan_rotation */
void rx_14_scan_rotation(int param_1,uint param_2)
 word_14_scan_rotation = param_2;
 eos_scan_rotation_shadow(param_1,param_2);
 return;
/* ==== EC18E EBFB:01DE rx_15_contrast */
void rx_15_contrast(undefined2 param_1,undefined2 param_2)
 word_15_contrast = param_2;
 return;
/* ==== EC1A0 EBFB:01F0 rx_16_brightness */
void rx_16_brightness(undefined2 param_1,undefined2 param_2)
 word_16_brightness = param_2;
 return;
/* ==== EC1B2 EBFB:0202 rx_17_shadow_contrast */
void rx_17_shadow_contrast(undefined2 param_1,undefined2 param_2)
 word_17_shadow_contrast = param_2;
 return;
/* ==== EC1C4 EBFB:0214 rx_18_COMPO_brightness */
void rx_18_COMPO_brightness(undefined2 param_1,undefined2 param_2)
 word_18_COMPO_brightness = param_2;
 return;
/* ==== EC1D6 EBFB:0226 rx_19_area_X */
void rx_19_area_X(int param_1,undefined2 param_2)
 if (param_1 == 0x1900) {
  word_19_area_X = param_2;
  return; }
 word_1901 = param_2;
 return;
/* ==== EC1F6 EBFB:0246 rx_1A_area_Y */
void rx_1A_area_Y(int param_1,undefined2 param_2)
 if (param_1 == 0x1a00) {
  word_1A_area_Y = param_2;
  return; }
 word_1A01 = param_2;
 return;
/* ==== EC216 EBFB:0266 rx_1B_ACB_target */
void rx_1B_ACB_target(uint param_1)
 word_1B_ACB_target = param_1 & 0xf0;
 word_1B_brightness_level = param_1 & 0xf;
 set_targets();
 return;
/* ==== EC23A EBFB:028A cmd_1C_BEI_tables */
void cmd_1C_BEI_tables(uint param_1,undefined2 param_2)
 
 if (param_1 < 0x1c04) {
  ((u16 *)&BEI_tables)[param_1 & 0xff] = param_2;
  return; }
 if ((0x1c03 < param_1) && (param_1 < 0x1c0c)) {
  *(u16 *)(((param_1 & 0xff) - 4) * 2 + 0x46b8) = param_2;
  return; }
 if ((0x1c0b < param_1) && (param_1 < 0x1c16)) {
  iVar1 = (param_1 & 0xff) - 0xc;
  *(u16 *)(iVar1 * 2 + 0x46c8) = param_2;
  *(u16 *)(iVar1 * 2 + 0x46dc) = param_2; }
 return;
/* ==== EC2C8 EBFB:0318 rx_1D_WD_correction */
void rx_1D_WD_correction(uint param_1)
 word_1D_WD_correction = param_1 & 0xff;
 return;
/* ==== EC2DC EBFB:032C cmd_1E_service */
void cmd_1E_service(int param_1,uint param_2,uint param_3)
 
 if (0x12 < param_1 + 0xe1fbU) {
  return; }
          /* WARNING: Switch is manually overridden */
 switch((undefined4)*(u16 *)((param_1 + 0xe1fbU) * 2 + 0x353)) {
 case 0xec329:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E05_z_dac(in_stack_0000ffce,in_stack_0000ffd0);
  return;
 case 0xec349:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E06_video_dac(in_stack_0000ffce,in_stack_0000ffd0);
  return;
 case 0xec361:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E07_reports(in_stack_0000ffce,in_stack_0000ffd0);
  return;
 case 0xec379:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E0C_report_scale(in_stack_0000ffce,in_stack_0000ffd0);
  return;
 case 0xec391:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E0D_targets(in_stack_0000ffce,in_stack_0000ffd0,in_stack_0000ffd2,in_stack_0000ffd4);
  set_targets();
  return;
 case 0xec3b6:
  svc_1E0F_measure();
  return;
 case 0xec3c2:
  if ((param_2 & 0xf) == 1) {
   svc_1E10_gun_bias(param_3);
   return; }
  break;
 case 0xec3e1:
  if ((param_2 & 0xf) == 1) {
   svc_1E12_OL_WD();
   return; }
  break;
 case 0xec3fb:
  if ((param_2 & 0xf) == 1) {
   svc_1E13_video_offset();
   return; }
  break;
 case 0xec415:
  if (param_2 == 0x1401) {
   svc_1E14_z_table();
   return; }
  if (param_2 == 0x3001) {
   svc_1E14_z_check();
   return; }
  break;
 case 0xec43e:
  if (param_2 == 1) {
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x15,4); }
   stop_timeout();
   save_stig_for_wobble();
   reset_wobble_angle();
   start_timeout(0x5c,0xf33b,100); }
  else {
   if (param_2 != 0) {
    return; }
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x15,2); } }
  word_1E_service = param_2 + 0x1500;
  break;
 case 0xec4b9:
  if (param_2 == 1) {
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x16,4); }
   stop_timeout();
   save_stig_for_wobble();
   reset_wobble_angle();
   start_timeout(0x214,0xf33b,100); }
  else {
   if (param_2 != 0) {
    return; }
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x16,2); } }
  word_1E_service = param_2 + 0x1600; }
 return;
/* ==== EC538 EBFB:0588 rx_1F_tables */
void rx_1F_tables(int param_1)
 
 word_1F_tables = param_1;
 if (0xb < param_1 + 0xe100U) {
  return; }
          /* WARNING: Switch is manually overridden */
 switch((undefined4)*(u16 *)((param_1 + 0xe100U) * 2 + 0x5ac)) {
 case 0xec574:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  store_focus_distance(in_stack_0000ffd0,in_stack_0000ffd2);
  break;
 case 0xec592:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  store_AFC_alignment_default(in_stack_0000ffd0,in_stack_0000ffd2,(char)in_stack_0000ffd4,(char)in_stack_0000ffd6);
  break;
 case 0xec5aa:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  set_stig_default(in_stack_0000ffd0,in_stack_0000ffd2,in_stack_0000ffd4,in_stack_0000ffd6);
  break;
 case 0xec5c2:
  set_afd_level(0);
 case 0xec5cc:
  return; }
 return;
/* ==== EC5D2 EBFB:0622 rx_20_kV */
void rx_20_kV(uint param_1,undefined2 param_2)
 word_20_kV = param_1;
 eos_kV_shadow(param_1);
 set_afd_level(0);
 return;
/* ==== EC5FA EBFB:064A rx_21_filament */
void rx_21_filament(undefined2 param_1)
 word_21_filament = param_1;
 return;
/* ==== EC60C EBFB:065C rx_22_bias_coarse */
void rx_22_bias_coarse(undefined2 param_1)
 word_22_bias_coarse = param_1;
 return;
/* ==== EC61E EBFB:066E rx_23_bias_fine */
void rx_23_bias_fine(undefined2 param_1)
 word_23_bias_fine = param_1;
 return;
/* ==== EC630 EBFB:0680 rx_24_tilt_X */
void rx_24_tilt_X(undefined2 param_1)
 word_24_tilt_X = param_1;
 return;
/* ==== EC642 EBFB:0692 rx_25_shift_X */
void rx_25_shift_X(undefined2 param_1)
 word_25_shift_X = param_1;
 return;
/* ==== EC654 EBFB:06A4 rx_26_tilt_Y */
void rx_26_tilt_Y(undefined2 param_1)
 word_26_tilt_Y = param_1;
 return;
/* ==== EC666 EBFB:06B6 rx_27_shift_Y */
void rx_27_shift_Y(undefined2 param_1)
 word_27_shift_Y = param_1;
 return;
/* ==== EC678 EBFB:06C8 rx_28_CL */
void rx_28_CL(undefined2 param_1,undefined2 param_2)
 word_28_CL = param_2;
 return;
/* ==== EC68A EBFB:06DA rx_29_OL */
void rx_29_OL(int param_1,undefined2 param_2)
 if (param_1 == 0x2900) {
  word_29_OL = param_2;
  return; }
 word_2901_OL_fine = param_2;
 return;
/* ==== EC6AA EBFB:06FA rx_2A_stig_X */
void rx_2A_stig_X(undefined2 param_1,undefined2 param_2)
 word_2A_stig_X = param_2;
 return;
/* ==== EC6BC EBFB:070C rx_2B_stig_Y */
void rx_2B_stig_Y(undefined2 param_1,undefined2 param_2)
 word_2B_stig_Y = param_2;
 return;
/* ==== EC6CE EBFB:071E rx_2C_dyn_focus_amount */
void rx_2C_dyn_focus_amount(uint param_1,undefined2 param_2)
 word_2C_dyn_focus_amount = param_1;
 eos_dynamic_focus_amount_shadow(param_1);
 return;
/* ==== EC6EE EBFB:073E rx_2D_magnification */
void rx_2D_magnification(uint param_1,undefined2 param_2)
 word_2D_magnification = param_1;
 eos_magnification_shadow(param_1);
 return;
/* ==== EC70E EBFB:075E rx_2E_image_shift_X */
void rx_2E_image_shift_X(undefined2 param_1)
 word_2E_image_shift_X = param_1;
 return;
/* ==== EC720 EBFB:0770 rx_2F_image_shift_Y */
void rx_2F_image_shift_Y(undefined2 param_1)
 word_2F_image_shift_Y = param_1;
 return;
/* ==== EC732 EBFB:0782 rx_30_AFC */
void rx_30_AFC(undefined2 param_1,undefined2 param_2)
 word_30_AFC = param_2;
 return;
/* ==== EC744 EBFB:0794 rx_31_AFC_align_X */
void rx_31_AFC_align_X(undefined2 param_1)
 word_31_AFC_align_X = param_1;
 return;
/* ==== EC756 EBFB:07A6 rx_32_AFC_align_Y */
void rx_32_AFC_align_Y(undefined2 param_1)
 word_32_AFC_align_Y = param_1;
 return;
/* ==== EC768 EBFB:07B8 rx_33_none */
undefined2 rx_33_none(void)
 return 0x40;
/* ==== EC774 EBFB:07C4 rx_34_scan_rotation */
void rx_34_scan_rotation(int param_1,uint param_2)
 word_34_scan_rotation = param_2;
 eos_scan_rotation_shadow(param_1,param_2);
 return;
/* ==== EC794 EBFB:07E4 rx_35_contrast */
void rx_35_contrast(undefined2 param_1,undefined2 param_2)
 word_35_contrast = param_2;
 return;
/* ==== EC7A6 EBFB:07F6 rx_36_brightness */
void rx_36_brightness(undefined2 param_1,undefined2 param_2)
 word_36_brightness = param_2;
 return;
/* ==== EC7B8 EBFB:0808 rx_37_shadow_contrast */
void rx_37_shadow_contrast(undefined2 param_1,undefined2 param_2)
 word_37_shadow_contrast = param_2;
 return;
/* ==== EC7CA EBFB:081A rx_38_COMPO_brightness */
void rx_38_COMPO_brightness(undefined2 param_1,undefined2 param_2)
 word_38_COMPO_brightness = param_2;
 return;
/* ==== EC7DC EBFB:082C rx_39_none */
undefined2 rx_39_none(void)
 return 0x40;
/* ==== EC7E8 EBFB:0838 rx_3A_none */
undefined2 rx_3A_none(void)
 return 0x40;
/* ==== EC7F4 EBFB:0844 rx_3B_none */
undefined2 rx_3B_none(void)
 return 0x40;
/* ==== EC800 EBFB:0850 rx_3C_none */
undefined2 rx_3C_none(void)
 return 0x40;
/* ==== EC80C EBFB:085C rx_3D_image_move */
undefined2 rx_3D_image_move(void)
 return 0x40;
/* ==== EC818 EBFB:0868 rx_3E_kV_mode */
void rx_3E_kV_mode(uint param_1)
 st_3E_kV_mode = param_1 & 0xf;
 return;
/* ==== EC82E EBFB:087E rx_3F_WD_zsensor */
undefined2 rx_3F_WD_zsensor(void)
 return 0x40;
/* ==== EC83A EBFB:088A cmd_40_HT_state */
void cmd_40_HT_state(undefined2 param_1)
 lvse_follow_HT((char)param_1);
 st_40_HT = param_1;
 set_afd_level(0);
 return;
/* ==== EC860 EBFB:08B0 cmd_41_gun */
void cmd_41_gun(uint param_1)
 st_41 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_4101_auto_gun(); }
 return;
/* ==== EC882 EBFB:08D2 rx_42_pump */
void rx_42_pump(undefined2 param_1)
 word_42_pump = param_1;
 return;
/* ==== EC894 EBFB:08E4 rx_43_vent */
void rx_43_vent(undefined2 param_1)
 word_43_vent = param_1;
 return;
/* ==== EC8A6 EBFB:08F6 rx_44_vacuum_mode */
void rx_44_vacuum_mode(undefined2 param_1)
 st_44_vacuum_mode = param_1;
 set_afd_level(0);
 return;
/* ==== EC8C2 EBFB:0912 rx_45_airlock_pump */
void rx_45_airlock_pump(undefined2 param_1)
 word_45_airlock_pump = param_1;
 return;
/* ==== EC8D4 EBFB:0924 rx_46_airlock_vent */
void rx_46_airlock_vent(undefined2 param_1)
 word_46_airlock_vent = param_1;
 return;
/* ==== EC8E6 EBFB:0936 rx_47_kV_change */
void rx_47_kV_change(undefined2 param_1)
 st_47_kV_change = param_1;
 return;
/* ==== EC8F8 EBFB:0948 rx_48_lens_reset */
void rx_48_lens_reset(undefined2 param_1)
 word_48_lens_reset = param_1;
 set_afd_level(0);
 return;
/* ==== EC914 EBFB:0964 rx_49_focus_wobbler */
void rx_49_focus_wobbler(undefined2 param_1)
 word_49_focus_wobbler = param_1;
 return;
/* ==== EC926 EBFB:0976 rx_4A_dynamic_focus */
void rx_4A_dynamic_focus(uint param_1)
 eos_dynamic_focus_onoff_shadow((char)param_1);
 word_4A_dynamic_focus = param_1 & 0xff;
 return;
/* ==== EC944 EBFB:0994 rx_4B_scan_mode */
void rx_4B_scan_mode(uint param_1)
 word_4B_scan_mode = param_1;
 if ((byte)param_1 < 6) {
  set_scan_mode_shadow((byte)param_1); }
 if ((param_1 & 0xf0) == 0x80) {
  set_scan_mode_shadow((byte)param_1 & 0xf); }
 if ((byte)param_1 == 0x80) {
  start_timer1_reports(0x40,0xe060);
  return; }
 stop_timer1_reports();
 return;
/* ==== EC99C EBFB:09EC rx_4C_image_move */
void rx_4C_image_move(undefined2 param_1)
 word_4C_image_move = param_1;
 return;
/* ==== EC9AE EBFB:09FE rx_4D_AFC_sweep */
void rx_4D_AFC_sweep(undefined2 param_1)
 word_4D_AFC_sweep = param_1;
 return;
/* ==== EC9C0 EBFB:0A10 rx_4E_4E */
void rx_4E_4E(undefined2 param_1)
 word_4E_4E = param_1;
 return;
/* ==== EC9D2 EBFB:0A22 rx_4F_signal */
void rx_4F_signal(uint param_1)
 st_4F_signal = param_1 & 0x1f;
 select_signal_shadow((byte)param_1 & 0x1f);
 set_targets();
 set_afd_level(0);
 return;
/* ==== ECA02 EBFB:0A52 rx_50_shadow */
void rx_50_shadow(uint param_1)
 word_50_shadow = param_1 & 0xf;
 eos_shadow_switch_shadow((byte)param_1 & 0xf);
 set_targets();
 return;
/* ==== ECA2A EBFB:0A7A rx_51_BEI_gain */
void rx_51_BEI_gain(uint param_1)
 word_51_BEI_gain = param_1 & 0xf;
 eos_BEI_gain_shadow((byte)param_1);
 return;
/* ==== ECA4A EBFB:0A9A rx_52_acb */
void rx_52_acb(uint param_1)
 word_52_acb = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5201_acb(); }
 return;
/* ==== ECA6C EBFB:0ABC rx_53_afd */
void rx_53_afd(uint param_1)
 word_53_afd = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5301_afd();
  word_53_afd = 0; }
 return;
/* ==== ECA94 EBFB:0AE4 rx_54_asd */
void rx_54_asd(uint param_1)
 word_54_asd = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5401_asd(); }
 return;
/* ==== ECAB6 EBFB:0B06 rx_55_chain_options */
void rx_55_chain_options(undefined2 param_1)
 st_55_options = param_1;
 return;
/* ==== ECAC8 EBFB:0B18 rx_56_freeze */
void rx_56_freeze(undefined2 param_1)
 word_56_freeze = param_1;
 return;
/* ==== ECADA EBFB:0B2A rx_57_mains */
void rx_57_mains(uint param_1)
 word_57_mains = param_1 & 0xf;
 return;
/* ==== ECAF0 EBFB:0B40 rx_58_stig_reset */
void rx_58_stig_reset(undefined2 param_1)
 word_58_stig_reset = param_1;
 return;
/* ==== ECB02 EBFB:0B52 cmd_59_line_scan */
void cmd_59_line_scan(uint param_1)
 
 local_3 = -1;
 st_59_line_scan = param_1 & 0xf;
 if ((param_1 & 0xf) == 1) {
  set_line_scan_clock();
  while (st_59_line_scan = 4, local_3 != '\0') {
   local_3 = send_1_word(4); }
  return; }
 if ((param_1 & 0xf) != 0) {
  if (param_1 == 0x59ff) {
   st_59_line_scan = 4; }
  return; }
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(2);
  st_59_line_scan = 2;
  reset_line_scan(); }
 return;
/* ==== ECB8E EBFB:0BDE rx_5A_external_scan */
void rx_5A_external_scan(undefined2 param_1)
 word_5A_external_scan = param_1;
 return;
/* ==== ECBA0 EBFB:0BF0 rx_5B_stop_gun */
undefined2 rx_5B_stop_gun(void)
 return 0x40;
/* ==== ECBAC EBFB:0BFC rx_5C_polarity */
void rx_5C_polarity(uint param_1)
 st_5C_polarity = param_1;
 eos_detector_polarity_shadow((byte)param_1 & 0x1f);
 set_targets();
 return;
/* ==== ECBD0 EBFB:0C20 rx_5D_io_bus */
undefined2 rx_5D_io_bus(void)
 return 0x40;
/* ==== ECBDC EBFB:0C2C rx_5E_chain */
void rx_5E_chain(uint param_1)
 word_5E_chain = param_1 & 3;
 cmd_5E_chain();
 return;
/* ==== ECBF6 EBFB:0C46 rx_5F_after_kV */
undefined2 rx_5F_after_kV(void)
 return 0x40;
/* ==== ECC02 EBFB:0C52 rx_60_kV_start */
void rx_60_kV_start(undefined2 param_1)
 word_60_kV_start = param_1;
 return;
/* ==== ECC14 EBFB:0C64 rx_61_filament_test */
void rx_61_filament_test(undefined2 param_1)
 word_61_filament_test = param_1;
 return;
/* ==== ECC26 EBFB:0C76 rx_62_load_current */
void rx_62_load_current(undefined2 param_1)
 word_62_load_current = param_1;
 return;
/* ==== ECC38 EBFB:0C88 rx_63_vacuum_state */
void rx_63_vacuum_state(undefined2 param_1)
 word_63_vacuum_state = param_1;
 return;
/* ==== ECC4A EBFB:0C9A rx_64_vacuum_fault */
void rx_64_vacuum_fault(undefined2 param_1)
 word_64_vacuum_fault = param_1;
 return;
/* ==== ECC5C EBFB:0CAC rx_65_switches */
void rx_65_switches(undefined2 param_1)
 word_65_switches = param_1;
 return;
/* ==== ECC6E EBFB:0CBE rx_66_66 */
void rx_66_66(undefined2 param_1)
 word_66_66 = param_1;
 return;
/* ==== ECC80 EBFB:0CD0 rx_67_airlock_state */
void rx_67_airlock_state(undefined2 param_1)
 word_67_airlock_state = param_1;
 return;
/* ==== ECC92 EBFB:0CE2 rx_68_WD_raw */
void rx_68_WD_raw(undefined2 param_1)
 word_68_WD_raw = param_1;
 return;
/* ==== ECCA4 EBFB:0CF4 rx_69_collector */
void rx_69_collector(undefined2 param_1)
 word_69_collector = param_1;
 return;
/* ==== ECCB6 EBFB:0D06 cmd_6A_gun_kV_option */
void cmd_6A_gun_kV_option(uint param_1)
 
 word_6A_gun_kV_option = param_1;
 gun_kV_option = param_1 & 0xf;
 cVar1 = (char)gun_kV_option;
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(cVar1 + -0x80); }
 return;
/* ==== ECCFE EBFB:0D4E rx_6B_line_data */
void rx_6B_line_data(undefined2 param_1)
 word_6B_line_data = param_1;
 return;
/* ==== ECD10 EBFB:0D60 rx_6C_6C */
void rx_6C_6C(undefined2 param_1)
 word_6C_6C = param_1;
 return;
/* ==== ECD22 EBFB:0D72 rx_6D_6D */
void rx_6D_6D(undefined2 param_1)
 word_6D_6D = param_1;
 return;
/* ==== ECD34 EBFB:0D84 cmd_6E */
void cmd_6E(int param_1,int param_2)
 
 word_6E_curves = param_1;
 if (param_1 == 0x6e08) {
  if (param_2 == 1) {
   piVar5 = aiStackY_132 + 0x81;
   piVar4 = &param_1;
   COPYWORDS(0x14);
   dump_focus_curves(in_stack_0000ffd0,in_stack_0000ffd2); } }
 else if (param_1 == 0x6e09) {
  if (param_2 == 1) {
   piVar5 = aiStackY_132 + 0x81;
   piVar4 = &param_1;
   COPYWORDS(0x14);
   dump_stig_curve(in_stack_0000ffd0,in_stack_0000ffd2); } }
 else if ((param_1 == 0x6e0a) && (param_2 == 1)) {
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  dump_contrast_curves(in_stack_0000ffd0,in_stack_0000ffd2); }
 return;
/* ==== ECDBA EBFB:0E0A cmd_6F_version */
void cmd_6F_version(undefined2 param_1)
 
 word_6F_version = param_1;
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x21,0,2,5); }
 return;
/* ==== ECDF8 EBFB:0E48 rx_70_70 */
undefined2 rx_70_70(void)
 return 0x40;
/* ==== ECE04 EBFB:0E54 rx_71_LV */
undefined2 rx_71_LV(void)
 return 0x40;
/* ==== ECE10 EBFB:0E60 rx_72_line_scan_speed */
void rx_72_line_scan_speed(char param_1,uint param_2)
 if (param_1 == '\0') {
  word_7200_X_ray_scan = param_2 & 0xff;
  return; }
 if (param_1 == '\x04') {
  word_7204_line_scan = param_2; }
 return;
/* ==== ECE48 EBFB:0E98 rx_73_PCD */
undefined2 rx_73_PCD(void)
 return 0x40;
/* ==== ECE54 EBFB:0EA4 rx_74_74 */
undefined2 rx_74_74(void)
 return 0x40;
/* ==== ECE60 EBFB:0EB0 rx_75_ext_scan_unit */
undefined2 rx_75_ext_scan_unit(void)
 return 0x40;
/* ==== ECE6C EBFB:0EBC rx_76_DMASW */
undefined2 rx_76_DMASW(void)
 return 0x40;
/* ==== ECE78 EBFB:0EC8 rx_77_77 */
undefined2 rx_77_77(void)
 return 0x40;
/* ==== ECE84 EBFB:0ED4 rx_78_stage_type */
void rx_78_stage_type(uint param_1)
 st_78_zsensor_type = param_1 & 0xf;
 return;
/* ==== ECE9A EBFB:0EEA rx_79_none */
undefined2 rx_79_none(void)
 return 0x40;
/* ==== ECEA6 EBFB:0EF6 rx_7A_none */
undefined2 rx_7A_none(void)
 return 0x40;
/* ==== ECEB2 EBFB:0F02 rx_7B_none */
undefined2 rx_7B_none(void)
 return 0x40;
/* ==== ECEBE EBFB:0F0E rx_7C_none */
undefined2 rx_7C_none(void)
 return 0x40;
/* ==== ECECA EBFB:0F1A rx_7D_none */
undefined2 rx_7D_none(void)
 return 0x40;
/* ==== ECED6 EBFB:0F26 rx_7E_none */
undefined2 rx_7E_none(void)
 return 0x40;
/* ==== ECEE2 EBFB:0F32 rx_7F_none */
undefined2 rx_7F_none(void)
 return 0x40;
/* ==== ECEEE EBFB:0F3E rx_80_kV */
void rx_80_kV(undefined2 param_1)
 word_80_kV = param_1;
 kV_index = (u8)param_1;
 set_afd_level(0);
 eos_lens_currents_shadow();
 calc_focus_distance();
 eos_magnification_limits_shadow();
 eos_stig_rotation_shadow();
 eos_AFC_alignment_shadow();
 run_after_kV();
 return;
/* ==== ECF34 EBFB:0F84 rx_81_filament */
void rx_81_filament(undefined2 param_1)
 word_81_filament = param_1;
 return;
/* ==== ECF46 EBFB:0F96 rx_82_bias_coarse */
void rx_82_bias_coarse(undefined2 param_1)
 word_82_bias_coarse = param_1;
 return;
/* ==== ECF58 EBFB:0FA8 rx_83_bias_fine */
void rx_83_bias_fine(undefined2 param_1)
 word_83_bias_fine = param_1;
 return;
/* ==== ECF6A EBFB:0FBA rx_84_tilt_X */
void rx_84_tilt_X(undefined2 param_1)
 word_84_tilt_X = param_1;
 return;
/* ==== ECF7C EBFB:0FCC rx_85_shift_X */
void rx_85_shift_X(undefined2 param_1)
 word_85_shift_X = param_1;
 return;
/* ==== ECF8E EBFB:0FDE rx_86_tilt_Y */
void rx_86_tilt_Y(undefined2 param_1)
 word_86_tilt_Y = param_1;
 return;
/* ==== ECFA0 EBFB:0FF0 rx_87_shift_Y */
void rx_87_shift_Y(undefined2 param_1)
 word_87_shift_Y = param_1;
 return;
/* ==== ECFB2 EBFB:1002 rx_88_CL */
void rx_88_CL(undefined2 param_1,undefined2 param_2)
 word_88_CL = param_2;
 CL = param_2;
 return;
/* ==== ECFD0 EBFB:1020 rx_89_OL */
void rx_89_OL(int param_1,undefined2 param_2)
 if (param_1 == -0x7700) {
  word_89_OL = param_2;
  OL = param_2;
  eos_lens_currents_shadow();
  calc_focus_distance();
  eos_magnification_limits_shadow();
  eos_stig_rotation_shadow();
  eos_AFC_alignment_shadow();
  return; }
 word_8901_OL_fine = param_2;
 return;
/* ==== ED014 EBFB:1064 rx_8A_stig_X */
void rx_8A_stig_X(undefined2 param_1,undefined2 param_2)
 word_8A_stig_X = param_2;
 return;
/* ==== ED026 EBFB:1076 rx_8B_stig_Y */
void rx_8B_stig_Y(undefined2 param_1,undefined2 param_2)
 word_8B_stig_Y = param_2;
 return;
/* ==== ED038 EBFB:1088 rx_8C_dyn_focus_amount */
void rx_8C_dyn_focus_amount(uint param_1,undefined2 param_2)
 word_8C_dyn_focus_amount = param_1;
 eos_dynamic_focus_amount_shadow(param_1);
 return;
/* ==== ED058 EBFB:10A8 rx_8D_magnification */
void rx_8D_magnification(undefined2 param_1)
 word_8D_magnification = param_1;
 return;
/* ==== ED06A EBFB:10BA rx_8E_image_shift_X */
void rx_8E_image_shift_X(undefined2 param_1)
 word_8E_image_shift_X = param_1;
 return;
/* ==== ED07C EBFB:10CC rx_8F_image_shift_Y */
void rx_8F_image_shift_Y(undefined2 param_1)
 word_8F_image_shift_Y = param_1;
 return;
/* ==== ED08E EBFB:10DE rx_90_AFC */
void rx_90_AFC(undefined2 param_1,undefined2 param_2)
 word_90_AFC = param_2;
 return;
/* ==== ED0A0 EBFB:10F0 rx_91_AFC_align_X */
void rx_91_AFC_align_X(undefined2 param_1)
 word_91_AFC_align_X = param_1;
 return;
/* ==== ED0B2 EBFB:1102 rx_92_AFC_align_Y */
void rx_92_AFC_align_Y(undefined2 param_1)
 word_92_AFC_align_Y = param_1;
 return;
/* ==== ED0C4 EBFB:1114 rx_93_none */
undefined2 rx_93_none(void)
 return 0x40;
/* ==== ED0D0 EBFB:1120 rx_94_scan_rotation */
void rx_94_scan_rotation(int param_1,uint param_2)
 word_94_scan_rotation = param_2;
 eos_scan_rotation_shadow(param_1,param_2);
 return;
/* ==== ED0F0 EBFB:1140 rx_95_contrast */
void rx_95_contrast(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x1165)) {
  case 0xed147:
   word_95_contrast = param_2;
   return;
  case 0xed152:
   word_95_by_signal_p4 = param_2;
   return;
  case 0xed15d:
   word_95_by_signal_p6 = param_2;
   return;
  case 0xed168:
   word_95_by_signal_p8 = param_2;
   return;
  case 0xed173:
   word_95_by_signal_pA = param_2;
   return; } }
 word_95_by_signal = param_2;
 return;
/* ==== ED18A EBFB:11DA rx_96_brightness */
void rx_96_brightness(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x11ff)) {
  case 0xed1e1:
   word_96_brightness = param_2;
   return;
  case 0xed1ec:
   word_96_by_signal_p4 = param_2;
   return;
  case 0xed1f7:
   word_96_by_signal_p6 = param_2;
   return;
  case 0xed202:
   word_96_by_signal_p8 = param_2;
   return;
  case 0xed20d:
   word_96_other = param_2;
   return; } }
 word_96_by_signal = param_2;
 return;
/* ==== ED224 EBFB:1274 rx_97_shadow_contrast */
void rx_97_shadow_contrast(undefined2 param_1,int param_2)
 
 word_97_shadow_contrast = param_2;
 piVar3 = (int *)0x129a;
 iVar2 = 10;
 do {
  if (iVar2 == 0) break;
  iVar2 = iVar2 + -1;
  piVar1 = piVar3;
  piVar3 = piVar3 + 1;
  in_ZF = param_2 == *piVar1; } while (!(bool)in_ZF);
 if ((bool)in_ZF) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)piVar3[9]) {
  case 0xed272:
   word_9700_level = 0;
   return;
  case 0xed27c:
   word_9700_level = 1;
   return;
  case 0xed286:
   word_9700_level = 2;
   return;
  case 0xed290:
   word_9700_level = 3;
   return;
  case 0xed29a:
   word_9700_level = 4;
   return;
  case 0xed2a4:
   word_9700_level = 5;
   return;
  case 0xed2ae:
   word_9700_level = 6;
   return;
  case 0xed2b8:
   word_9700_level = 7;
   return;
  case 0xed2c2:
   word_9700_level = 8;
   return;
  case 0xed2cc:
   word_9700_level = 9; } }
 return;
/* ==== ED2D6 EBFB:1326 rx_98_COMPO_brightness */
void rx_98_COMPO_brightness(undefined2 param_1,undefined2 param_2)
 word_98_COMPO_brightness = param_2;
 return;
/* ==== ED2E8 EBFB:1338 rx_99_area_X */
void rx_99_area_X(int param_1,undefined2 param_2)
 if (param_1 == 0x1900) {
  word_99_area_X = param_2;
  return; }
 word_9901 = param_2;
 return;
/* ==== ED308 EBFB:1358 rx_9A_area_Y */
void rx_9A_area_Y(int param_1,undefined2 param_2)
 if (param_1 == 0x1a00) {
  word_9A_area_Y = param_2;
  return; }
 word_9A01 = param_2;
 return;
/* ==== ED328 EBFB:1378 rx_9B_none */
undefined2 rx_9B_none(void)
 return 0x40;
/* ==== ED334 EBFB:1384 rx_9C_none */
undefined2 rx_9C_none(void)
 return 0x40;
/* ==== ED340 EBFB:1390 rx_9D_none */
undefined2 rx_9D_none(void)
 return 0x40;
/* ==== ED34C EBFB:139C rx_9E_none */
undefined2 rx_9E_none(void)
 return 0x40;
/* ==== ED358 EBFB:13A8 rx_9F_none */
undefined2 rx_9F_none(void)
 return 0x40;
/* ==== ED364 EBFB:13B4 get_rx_55_chain_options */
undefined2 get_rx_55_chain_options(void)
 return st_55_options;
/* ==== ED374 EBFB:13C4 get_rx_00_kV */
uint get_rx_00_kV(void)
 return word_00_kV & 0xff;
/* ==== ED386 EBFB:13D6 get_rx_01_filament */
uint get_rx_01_filament(void)
 return word_01_filament & 0xff;
/* ==== ED398 EBFB:13E8 get_rx_02_bias_coarse */
uint get_rx_02_bias_coarse(void)
 return word_02_bias_coarse & 0xff;
/* ==== ED3AA EBFB:13FA get_rx_03_bias_fine */
uint get_rx_03_bias_fine(void)
 return word_03_bias_fine & 0xff;
/* ==== ED3BC EBFB:140C get_rx_04_tilt_X */
uint get_rx_04_tilt_X(void)
 return word_04_tilt_X & 0xff;
/* ==== ED3CE EBFB:141E get_rx_05_shift_X */
uint get_rx_05_shift_X(void)
 return word_05_shift_X & 0xff;
/* ==== ED3E0 EBFB:1430 get_rx_06_tilt_Y */
uint get_rx_06_tilt_Y(void)
 return word_06_tilt_Y & 0xff;
/* ==== ED3F2 EBFB:1442 get_rx_07_shift_Y */
uint get_rx_07_shift_Y(void)
 return word_07_shift_Y & 0xff;
/* ==== ED404 EBFB:1454 get_rx_08_CL */
undefined2 get_rx_08_CL(void)
 return word_08_CL;
/* ==== ED414 EBFB:1464 get_rx_09_OL */
undefined2 get_rx_09_OL(void)
 return word_09_OL;
/* ==== ED424 EBFB:1474 get_rx_0A_stig_X */
undefined2 get_rx_0A_stig_X(void)
 return word_0A_stig_X;
/* ==== ED434 EBFB:1484 get_rx_0B_stig_Y */
undefined2 get_rx_0B_stig_Y(void)
 return word_0B_stig_Y;
/* ==== ED444 EBFB:1494 get_rx_0C_dyn_focus_amount */
uint get_rx_0C_dyn_focus_amount(void)
 return word_0C_dyn_focus_amount & 0xff;
/* ==== ED456 EBFB:14A6 get_rx_0D_magnification */
uint get_rx_0D_magnification(void)
 return word_0D_magnification & 0xff;
/* ==== ED468 EBFB:14B8 get_rx_0E_image_shift_X */
uint get_rx_0E_image_shift_X(void)
 return word_0E_image_shift_X & 0xff;
/* ==== ED47A EBFB:14CA get_rx_0F_image_shift_Y */
uint get_rx_0F_image_shift_Y(void)
 return word_0F_image_shift_Y & 0xff;
/* ==== ED48C EBFB:14DC get_rx_10_AFC */
undefined2 get_rx_10_AFC(void)
 return word_10_AFC;
/* ==== ED49C EBFB:14EC get_rx_11_AFC_align_X */
uint get_rx_11_AFC_align_X(void)
 return word_11_AFC_align_X & 0xff;
/* ==== ED4AE EBFB:14FE get_rx_12_AFC_align_Y */
uint get_rx_12_AFC_align_Y(void)
 return word_12_AFC_align_Y & 0xff;
/* ==== ED4C0 EBFB:1510 empty_ED4C0 */
undefined2 empty_ED4C0(void)
 return 0;
/* ==== ED4CE EBFB:151E get_rx_14_scan_rotation */
undefined2 get_rx_14_scan_rotation(void)
 return word_14_scan_rotation;
/* ==== ED4DE EBFB:152E get_rx_15_contrast */
undefined2 get_rx_15_contrast(void)
 return word_15_contrast;
/* ==== ED4EE EBFB:153E get_rx_16_brightness */
undefined2 get_rx_16_brightness(void)
 return word_16_brightness;
/* ==== ED4FE EBFB:154E get_rx_17_shadow_contrast */
undefined2 get_rx_17_shadow_contrast(void)
 return word_17_shadow_contrast;
/* ==== ED50E EBFB:155E get_rx_18_COMPO_brightness */
undefined2 get_rx_18_COMPO_brightness(void)
 return word_18_COMPO_brightness;
/* ==== ED51E EBFB:156E get_rx_19_area_X */
undefined2 get_rx_19_area_X(void)
 return word_19_area_X;
/* ==== ED52E EBFB:157E get_rx_1A_area_Y */
undefined2 get_rx_1A_area_Y(void)
 return word_1A_area_Y;
/* ==== ED53E EBFB:158E get_rx_1B_ACB_target */
uint get_rx_1B_ACB_target(void)
 return word_1B_ACB_target + word_1B_brightness_level & 0xff;
/* ==== ED554 EBFB:15A4 empty_ED554 */
undefined2 empty_ED554(void)
 return 0;
/* ==== ED562 EBFB:15B2 get_BEI_tables */
void get_BEI_tables(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&BEI_tables;
 COPYWORDS(0x16);
 return;
/* ==== ED584 EBFB:15D4 get_rx_1D_WD_correction */
undefined2 get_rx_1D_WD_correction(void)
 return word_1D_WD_correction;
/* ==== ED594 EBFB:15E4 get_rx_1E */
undefined2 get_rx_1E(void)
 return word_1E_service;
/* ==== ED5A4 EBFB:15F4 get_rx_1F */
undefined2 get_rx_1F(void)
 return word_1F_tables;
/* ==== ED5B4 EBFB:1604 get_kV_change_mode */
undefined2 get_kV_change_mode(void)
 return st_3E_kV_mode;
/* ==== ED5C4 EBFB:1614 get_HT_state */
uint get_HT_state(void)
 return st_40_HT & 0xf;
/* ==== ED5D6 EBFB:1626 get_41 */
uint get_41(void)
 return st_41 & 0xff;
/* ==== ED5E8 EBFB:1638 get_rx_42_pump */
uint get_rx_42_pump(void)
 return word_42_pump & 0xff;
/* ==== ED5FA EBFB:164A get_rx_43_vent */
uint get_rx_43_vent(void)
 return word_43_vent & 0xff;
/* ==== ED60C EBFB:165C get_vacuum_mode */
uint get_vacuum_mode(void)
 return st_44_vacuum_mode & 0xf;
/* ==== ED61E EBFB:166E get_rx_45_airlock_pump */
uint get_rx_45_airlock_pump(void)
 return word_45_airlock_pump & 0xff;
/* ==== ED630 EBFB:1680 get_rx_46_airlock_vent */
uint get_rx_46_airlock_vent(void)
 return word_46_airlock_vent & 0xff;
/* ==== ED642 EBFB:1692 get_kV_change_state */
uint get_kV_change_state(void)
 return st_47_kV_change & 0xf;
/* ==== ED654 EBFB:16A4 get_rx_48_lens_reset */
uint get_rx_48_lens_reset(void)
 return word_48_lens_reset & 0xff;
/* ==== ED666 EBFB:16B6 get_rx_49_focus_wobbler */
uint get_rx_49_focus_wobbler(void)
 return word_49_focus_wobbler & 0xff;
/* ==== ED678 EBFB:16C8 get_dynamic_focus_state */
uint get_dynamic_focus_state(void)
 return word_4A_dynamic_focus & 0xf;
/* ==== ED68A EBFB:16DA get_rx_4B_scan_mode */
uint get_rx_4B_scan_mode(void)
 return word_4B_scan_mode & 0xff;
/* ==== ED69C EBFB:16EC get_rx_4C_image_move */
uint get_rx_4C_image_move(void)
 return word_4C_image_move & 0xff;
/* ==== ED6AE EBFB:16FE get_rx_4D_AFC_sweep */
uint get_rx_4D_AFC_sweep(void)
 return word_4D_AFC_sweep & 0xff;
/* ==== ED6C0 EBFB:1710 get_rx_4E_4E */
uint get_rx_4E_4E(void)
 return word_4E_4E & 0xf;
/* ==== ED6D2 EBFB:1722 get_signal */
uint get_signal(void)
 return st_4F_signal & 0x1f;
/* ==== ED6E4 EBFB:1734 get_rx_50_shadow */
uint get_rx_50_shadow(void)
 return word_50_shadow & 0xf;
/* ==== ED6F6 EBFB:1746 get_rx_51_BEI_gain */
uint get_rx_51_BEI_gain(void)
 return word_51_BEI_gain & 0xf;
/* ==== ED708 EBFB:1758 get_rx_52_acb */
uint get_rx_52_acb(void)
 return word_52_acb & 0xff;
/* ==== ED71A EBFB:176A get_rx_53_afd */
uint get_rx_53_afd(void)
 return word_53_afd & 0xff;
/* ==== ED72C EBFB:177C get_rx_54_asd */
uint get_rx_54_asd(void)
 return word_54_asd & 0xff;
/* ==== ED73E EBFB:178E get_55_options */
uint get_55_options(void)
 return st_55_options & 0xff;
/* ==== ED750 EBFB:17A0 get_rx_56_freeze */
uint get_rx_56_freeze(void)
 return word_56_freeze & 0xff;
/* ==== ED762 EBFB:17B2 get_rx_57_mains */
uint get_rx_57_mains(void)
 return word_57_mains & 0xf;
/* ==== ED774 EBFB:17C4 get_rx_58_stig_reset */
uint get_rx_58_stig_reset(void)
 return word_58_stig_reset & 0xff;
/* ==== ED786 EBFB:17D6 get_line_scan_state */
uint get_line_scan_state(void)
 return st_59_line_scan & 0xf;
/* ==== ED798 EBFB:17E8 get_rx_5A_external_scan */
uint get_rx_5A_external_scan(void)
 return word_5A_external_scan & 0xff;
/* ==== ED7AA EBFB:17FA empty_ED7AA */
undefined2 empty_ED7AA(void)
 return 0;
/* ==== ED7B8 EBFB:1808 get_rx_5C_polarity */
uint get_rx_5C_polarity(void)
 return st_5C_polarity & 0xf;
/* ==== ED7CA EBFB:181A empty_ED7CA */
undefined2 empty_ED7CA(void)
 return 1;
/* ==== ED7DA EBFB:182A get_rx_5E_chain */
uint get_rx_5E_chain(void)
 return word_5E_chain & 3;
/* ==== ED7EC EBFB:183C empty_ED7EC */
undefined2 empty_ED7EC(void)
 return 1;
/* ==== ED7FC EBFB:184C get_rx_60_kV_start */
uint get_rx_60_kV_start(void)
 return word_60_kV_start & 0xff;
/* ==== ED80E EBFB:185E get_rx_61_filament_test */
uint get_rx_61_filament_test(void)
 return word_61_filament_test & 0xff;
/* ==== ED820 EBFB:1870 get_rx_62_load_current */
uint get_rx_62_load_current(void)
 return word_62_load_current & 0xff;
/* ==== ED832 EBFB:1882 get_rx_63_vacuum_state */
uint get_rx_63_vacuum_state(void)
 return word_63_vacuum_state & 0xff;
/* ==== ED844 EBFB:1894 get_rx_64_vacuum_fault */
uint get_rx_64_vacuum_fault(void)
 return word_64_vacuum_fault & 0xff;
/* ==== ED856 EBFB:18A6 get_gun_kV_option */
uint get_gun_kV_option(void)
 return gun_kV_option & 0xf;
/* ==== ED868 EBFB:18B8 empty_ED868 */
undefined2 empty_ED868(void)
 return 1;
/* ==== ED878 EBFB:18C8 empty_ED878 */
undefined2 empty_ED878(void)
 return 1;
/* ==== ED888 EBFB:18D8 empty_ED888 */
undefined2 empty_ED888(void)
 return 1;
/* ==== ED898 EBFB:18E8 get_rx_72_line_scan_speed (no caller found) */
undefined2 get_rx_72_line_scan_speed(void)
 return word_7200_X_ray_scan;
/* ==== ED8A8 EBFB:18F8 get_line_scan_speed */
undefined2 get_line_scan_speed(void)
 return word_7204_line_scan;
/* ==== ED8B8 EBFB:1908 get_rx_72_other (no caller found) */
undefined2 get_rx_72_other(void)
 return word_72_other;
/* ==== ED8C8 EBFB:1918 empty_ED8C8 */
undefined2 empty_ED8C8(void)
 return 1;
/* ==== ED8D8 EBFB:1928 empty_ED8D8 */
undefined2 empty_ED8D8(void)
 return 1;
/* ==== ED8E8 EBFB:1938 empty_ED8E8 */
undefined2 empty_ED8E8(void)
 return 1;
/* ==== ED8F8 EBFB:1948 empty_ED8F8 */
undefined2 empty_ED8F8(void)
 return 1;
/* ==== ED908 EBFB:1958 empty_ED908 */
undefined2 empty_ED908(void)
 return 1;
/* ==== ED918 EBFB:1968 get_rx_78_stage_type */
uint get_rx_78_stage_type(void)
 return st_78_zsensor_type & 0xf;
/* ==== ED92A EBFB:197A empty_ED92A */
undefined2 empty_ED92A(void)
 return 1;
/* ==== ED93A EBFB:198A empty_ED93A */
undefined2 empty_ED93A(void)
 return 1;
/* ==== ED94A EBFB:199A empty_ED94A */
undefined2 empty_ED94A(void)
 return 1;
/* ==== ED95A EBFB:19AA empty_ED95A */
undefined2 empty_ED95A(void)
 return 1;
/* ==== ED96A EBFB:19BA empty_ED96A */
undefined2 empty_ED96A(void)
 return 1;
/* ==== ED97A EBFB:19CA empty_ED97A */
undefined2 empty_ED97A(void)
 return 1;
/* ==== ED98A EBFB:19DA empty_ED98A */
undefined2 empty_ED98A(void)
 return 1;
/* ==== ED99A EBFB:19EA get_rx_80_kV */
uint get_rx_80_kV(void)
 return word_80_kV & 0xff;
/* ==== ED9AC EBFB:19FC get_rx_81_filament */
uint get_rx_81_filament(void)
 return word_81_filament & 0xff;
/* ==== ED9BE EBFB:1A0E get_rx_82_bias_coarse */
uint get_rx_82_bias_coarse(void)
 return word_82_bias_coarse & 0xff;
/* ==== ED9D0 EBFB:1A20 get_rx_83_bias_fine */
uint get_rx_83_bias_fine(void)
 return word_83_bias_fine & 0xff;
/* ==== ED9E2 EBFB:1A32 get_rx_84_tilt_X */
uint get_rx_84_tilt_X(void)
 return word_84_tilt_X & 0xff;
/* ==== ED9F4 EBFB:1A44 get_rx_85_shift_X */
uint get_rx_85_shift_X(void)
 return word_85_shift_X & 0xff;
/* ==== EDA06 EBFB:1A56 get_rx_86_tilt_Y */
uint get_rx_86_tilt_Y(void)
 return word_86_tilt_Y & 0xff;
/* ==== EDA18 EBFB:1A68 get_rx_87_shift_Y */
uint get_rx_87_shift_Y(void)
 return word_87_shift_Y & 0xff;
/* ==== EDA2A EBFB:1A7A get_rx_88_CL */
undefined2 get_rx_88_CL(void)
 return word_88_CL;
/* ==== EDA3A EBFB:1A8A get_rx_89_OL */
undefined2 get_rx_89_OL(void)
 return word_89_OL;
/* ==== EDA4A EBFB:1A9A get_rx_8A_stig_X */
undefined2 get_rx_8A_stig_X(void)
 return word_8A_stig_X;
/* ==== EDA5A EBFB:1AAA get_rx_8B_stig_Y */
undefined2 get_rx_8B_stig_Y(void)
 return word_8B_stig_Y;
/* ==== EDA6A EBFB:1ABA get_rx_8C_dyn_focus_amount */
uint get_rx_8C_dyn_focus_amount(void)
 return word_8C_dyn_focus_amount & 0xff;
/* ==== EDA7C EBFB:1ACC get_rx_8D_magnification */
uint get_rx_8D_magnification(void)
 return word_8D_magnification & 0xff;
/* ==== EDA8E EBFB:1ADE get_rx_8E_image_shift_X */
uint get_rx_8E_image_shift_X(void)
 return word_8E_image_shift_X & 0xff;
/* ==== EDAA0 EBFB:1AF0 get_rx_8F_image_shift_Y */
uint get_rx_8F_image_shift_Y(void)
 return word_8F_image_shift_Y & 0xff;
/* ==== EDAB2 EBFB:1B02 get_rx_90_AFC */
undefined2 get_rx_90_AFC(void)
 return word_90_AFC;
/* ==== EDAC2 EBFB:1B12 get_rx_91_AFC_align_X */
uint get_rx_91_AFC_align_X(void)
 return word_91_AFC_align_X & 0xff;
/* ==== EDAD4 EBFB:1B24 get_rx_92_AFC_align_Y */
uint get_rx_92_AFC_align_Y(void)
 return word_92_AFC_align_Y & 0xff;
/* ==== EDAE6 EBFB:1B36 empty_EDAE6 */
undefined2 empty_EDAE6(void)
 return 0;
/* ==== EDAF4 EBFB:1B44 get_rx_94_scan_rotation */
undefined2 get_rx_94_scan_rotation(void)
 return word_94_scan_rotation;
/* ==== EDB04 EBFB:1B54 get_rx_95_contrast */
undefined2 get_rx_95_contrast(void)
          /* WARNING: Switch is manually overridden */
 switch(0xef700) {
 case 0xedb55:
  return word_95_contrast;
 case 0xedb5d:
  return word_95_by_signal_p4;
 case 0xedb65:
  return word_95_by_signal_p6;
 case 0xedb6d:
  return word_95_by_signal_p8;
 case 0xedb75:
  return word_95_by_signal_pA;
 case 0xedb7d:
  return word_95_by_signal; }
/* ==== EDB86 EBFB:1BD6 get_rx_96_brightness */
undefined2 get_rx_96_brightness(void)
          /* WARNING: Switch is manually overridden */
 switch((undefined4)update_focus_distance) {
 case 0xedbd7:
  return word_96_brightness;
 case 0xedbdf:
  return word_96_by_signal_p4;
 case 0xedbe7:
  return word_96_by_signal_p6;
 case 0xedbef:
  return word_96_by_signal_p8;
 case 0xedbf7:
  return word_96_other;
 case 0xedbff:
  return word_96_by_signal; }
/* ==== EDC08 EBFB:1C58 get_rx_97_shadow_contrast */
undefined2 get_rx_97_shadow_contrast(void)
 return word_97_shadow_contrast;
/* ==== EDC18 EBFB:1C68 get_shadow_level */
uint get_shadow_level(void)
 return word_9700_level & 0xf;
/* ==== EDC2A EBFB:1C7A get_rx_98_COMPO_brightness */
undefined2 get_rx_98_COMPO_brightness(void)
 return word_98_COMPO_brightness;
/* ==== EDC3A EBFB:1C8A get_rx_99_area_X */
undefined2 get_rx_99_area_X(void)
 return word_99_area_X;
/* ==== EDC4A EBFB:1C9A empty_EDC4A */
undefined2 empty_EDC4A(void)
 return 0;
/* ==== EDC58 EBFB:1CA8 empty_EDC58 */
undefined2 empty_EDC58(void)
 return 0;
/* ==== EDC66 EBFB:1CB6 empty_EDC66 */
undefined2 empty_EDC66(void)
 return 0;
/* ==== EDC74 EBFB:1CC4 empty_EDC74 */
undefined2 empty_EDC74(void)
 return 0;
/* ==== EDC82 EBFB:1CD2 empty_EDC82 */
undefined2 empty_EDC82(void)
 return 0;
/* ==== EDC90 EBFB:1CE0 get_rx_9A_area_Y */
undefined2 get_rx_9A_area_Y(void)
 return word_9A_area_Y;
/* ==== EDCA0 EBFB:1CF0 svc_1F00_empty */
undefined2 svc_1F00_empty(void)
 return 0x40;
/* ==== EDCAC EBFB:1CFC svc_1F01_empty */
undefined2 svc_1F01_empty(void)
 return 0x40;
/* ==== EDCB8 EBFB:1D08 svc_1F02_empty */
undefined2 svc_1F02_empty(void)
 return 0x40;
/* ==== EDCC4 EBFB:1D14 empty_EDCC4 (no caller found) */
undefined2 empty_EDCC4(void)
 return 0x40;
/* ==== EDCD0 EBFB:1D20 empty_EDCD0 (no caller found) */
undefined2 empty_EDCD0(void)
 return 0x40;
/* ==== EDCDC EBFB:1D2C empty_EDCDC (no caller found) */
undefined2 empty_EDCDC(void)
 return 0x40;
/* ==== EDCE8 EBFB:1D38 empty_EDCE8 (no caller found) */
undefined2 empty_EDCE8(void)
 return 0x40;
/* ==== EDCF4 EBFB:1D44 empty_EDCF4 (no caller found) */
undefined2 empty_EDCF4(void)
 return 0x40;
/* ==== EDD00 EBFB:1D50 empty_EDD00 (no caller found) */
undefined2 empty_EDD00(void)
 return 0x40;
/* ==== EDD0C EBFB:1D5C empty_EDD0C (no caller found) */
undefined2 empty_EDD0C(void)
 return 0x40;
/* ==== EDD18 EBFB:1D68 empty_EDD18 (no caller found) */
undefined2 empty_EDD18(void)
 return 0x40;
/* ==== EDD24 EBFB:1D74 empty_EDD24 (no caller found) */
undefined2 empty_EDD24(void)
 return 0x40;
/* ==== EDD30 EBFB:1D80 empty_EDD30 (no caller found) */
undefined2 empty_EDD30(void)
 return 0x40;
/* ==== EDD3C EBFB:1D8C empty_EDD3C (no caller found) */
undefined2 empty_EDD3C(void)
 return 0x40;
/* ==== EDD48 EBFB:1D98 empty_EDD48 (no caller found) */
undefined2 empty_EDD48(void)
 return 0x40;
/* ==== EDD54 EBFB:1DA4 svc_1E05_empty */
undefined2 svc_1E05_empty(void)
 return 0x40;
/* ==== EDD60 EBFB:1DB0 svc_1E06_empty */
undefined2 svc_1E06_empty(void)
 return 0x40;
/* ==== EDD6C EBFB:1DBC svc_1E07_empty */
undefined2 svc_1E07_empty(void)
 return 0x40;
/* ==== EDD78 EBFB:1DC8 empty_EDD78 (no caller found) */
undefined2 empty_EDD78(void)
 return 0x40;
/* ==== EDD84 EBFB:1DD4 empty_EDD84 (no caller found) */
undefined2 empty_EDD84(void)
 return 0x40;
/* ==== EDD90 EBFB:1DE0 empty_EDD90 (no caller found) */
undefined2 empty_EDD90(void)
 return 0x40;
/* ==== EDD9C EBFB:1DEC empty_EDD9C (no caller found) */
undefined2 empty_EDD9C(void)
 return 0x40;
/* ==== EDDA8 EBFB:1DF8 svc_1E0C_empty */
undefined2 svc_1E0C_empty(void)
 return 0x40;
/* ==== EDDB4 EBFB:1E04 svc_1E0D_empty */
undefined2 svc_1E0D_empty(void)
 return 0x40;
/* ==== EDDC0 EBFB:1E10 svc_1E0E_empty */
undefined2 svc_1E0E_empty(void)
 return 0x40;
/* ==== EDDCC EBFB:1E1C svc_1E0F_empty */
undefined2 svc_1E0F_empty(void)
 return 0x40;
/* ==== EDDD8 EDDD:0008 report_calibration */
void report_calibration(void)
 
 if (report_ticks_1E07 == 0) {
  working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3),in_stack_0000fff2);
  fp_store_f_local(in_stack_0000fff2,in_stack_0000fff4);
  uVar2 = fp_to_int();
  send_2_words(0x87,(char)uVar2);
  uVar1 = get_video_zero();
  send_2_words(0x87,(char)uVar1);
  report_ticks_1E07 = 0x46;
  return; }
 report_ticks_1E07 = report_ticks_1E07 + -1;
 return;
/* ==== EDE44 EDDD:0074 set_video_zero */
void set_video_zero(undefined2 param_1)
 video_zero = param_1;
 return;
/* ==== EDE56 EDDD:0086 get_video_zero */
undefined2 get_video_zero(void)
 return video_zero;
/* ==== EDE66 EDDD:0096 store_video_offset */
void store_video_offset(undefined1 param_1)
 video_dac_offset = param_1;
 return;
/* ==== EDE78 EDDD:00A8 get_video_offset */
undefined1 get_video_offset(void)
 return video_dac_offset;
/* ==== EDE88 EDDD:00B8 store_video_gain */
void store_video_gain(undefined1 param_1)
 video_dac_gain = param_1;
 return;
/* ==== EDE9A EDDD:00CA get_video_gain */
undefined1 get_video_gain(void)
 return video_dac_gain;
/* ==== EDEAA EDDD:00DA store_zsensor_offset */
void store_zsensor_offset(undefined1 param_1)
 z_dac_offset = param_1;
 return;
/* ==== EDEBC EDDD:00EC get_zsensor_offset */
undefined1 get_zsensor_offset(void)
 return z_dac_offset;
/* ==== EDECC EDDD:00FC store_zsensor_gain */
void store_zsensor_gain(undefined1 param_1)
 z_dac_gain = param_1;
 return;
/* ==== EDEDE EDDD:010E get_zsensor_gain */
undefined1 get_zsensor_gain(void)
 return z_dac_gain;
/* ==== EDEEE EDDD:011E measure_video_zero */
void measure_video_zero(void)
 
 local_6 = 0;
 local_4 = 0;
 select_video_input();
 set_video_adc_dacs();
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 delay_10(5);
 clear_sampling_done();
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 scan_auto_off();
 for (local_8 = 0; (int)local_8 < 0x200; local_8 = local_8 + 1) {
  uVar2 = (uint)*(byte *)((local_8 & 0xff) + 0x8000);
  bVar3 = CARRY2(local_6,uVar2);
  local_6 = local_6 + uVar2;
  local_4 = local_4 + (uint)bVar3; }
 if ((local_4 != 0) || (0x1ff < local_6)) {
  iVar1 = 9;
  do {
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 return;
/* ==== EDFC0 EDDD:01F0 svc_1E06_video_dac */
undefined2 svc_1E06_video_dac(int param_1,undefined2 param_2)
 
 if (param_1 == 0x1e06) {
  select_video_input();
  set_video_adc_dacs();
  set_scan_pattern(0xba);
  if (param_2._1_1_ == '\x01') {
   out(0x10,(u8)param_2);
   store_video_gain((u8)param_2); }
  else {
   if (param_2._1_1_ != '\0') {
    return 0; }
   out(0x12,(u8)param_2);
   store_video_offset((u8)param_2); }
  local_b = -1;
  while (local_b != '\0') {
   local_b = send_2_words(0x86,(u8)param_2); }
  uVar1 = measure_video_zero();
  set_video_zero(uVar1);
  local_b = -1;
  while (local_b != '\0') {
   local_b = send_2_words(0x87,(char)uVar1); } }
 return 0;
/* ==== EE092 EDDD:02C2 svc_1E05_z_dac */
undefined2 svc_1E05_z_dac(int param_1,uint param_2)
 
 local_4 = 0;
 local_6 = 0;
 local_8 = 0;
 local_9 = 0xff;
 if (param_1 == 0x1e05) {
  select_zsensor_input();
  set_zsensor_adc_dacs();
  set_scan_pattern(0);
  local_4 = (uint)param_2._1_1_ * 0x100 + (param_2 & 0xff);
  if (param_2._1_1_ == 1) {
   out(0x10,(u8)param_2);
   store_zsensor_gain((u8)param_2); }
  else {
   if (param_2._1_1_ != 0) {
    return 0; }
   out(0x12,(u8)param_2);
   store_zsensor_offset((u8)param_2); }
  local_9 = -1;
  while (local_9 != '\0') {
   local_9 = send_2_words(0x85,(char)local_4); }
  puVar2 = (uint *)C22(0x40,local_e);
  sample_zsensor(puVar2);
  working_distance_mm((uint *)C22(unaff_SS,local_e + -3),(uint *)puVar2);
  fp_store_f_local((uint *)puVar2,(int)((ulong)puVar2 >> 0x10));
  uVar1 = fp_to_int();
  local_8 = (u16)uVar1;
  local_9 = -1;
  while (local_9 != '\0') {
   local_9 = send_2_words(0x87,(char)local_8); } }
 return 0;
/* ==== EE17A EDDD:03AA get_1E07_running */
undefined1 get_1E07_running(void)
 return report_1E07_on;
/* ==== EE18A EDDD:03BA svc_1E07_reports */
void svc_1E07_reports(undefined2 param_1,undefined2 param_2)
 if (param_2._1_1_ == '\0') {
  start_timer0_reports(4,0xe060);
  report_1E07_on = 1;
  return; }
 if (param_2._1_1_ == '\x01') {
  stop_timeout();
  report_1E07_on = 0;
  return; }
 return;
/* ==== EE1C8 EDDD:03F8 store_AFC_alignment_default */
void store_AFC_alignment_default(undefined2 param_1,uint param_2,undefined1 param_3,undefined1 param_4)
 
 if ((param_2 & 0xff00) == 0) {
  iVar1 = (int)(param_2 & 0xff) >> 4;
  *(u8 *)(iVar1 * 3 + (uint)((byte)param_2 & 0xf) + 0x47ea) = param_3;
  *(u8 *)(iVar1 * 3 + (uint)((byte)param_2 & 0xf) + 0x47f4) = param_4;
  AFC_align_last_X = param_3;
  AFC_align_last_Y = param_4; }
 return;
/* ==== EE24E EDDD:047E set_stig_default */
void set_stig_default(undefined2 param_1,uint param_2,undefined2 param_3,undefined2 param_4)
 
 if ((param_2 & 0xff00) == 0) {
  iVar1 = (int)(param_2 & 0xff) >> 4;
  *(u16 *)(iVar1 * 0xe + (uint)((byte)param_2 & 0xf) * 2 + 0x470a) = param_3;
  *(u16 *)(iVar1 * 0xe + (uint)((byte)param_2 & 0xf) * 2 + 0x477a) = param_4; }
 return;
/* ==== EE2BA EDDD:04EA stig_default_for_kV_WD */
undefined2 stig_default_for_kV_WD(void)
 
 uVar5 = 0xeddd;
 puVar4 = (u16 *)0xe2dd;
 uVar1 = get_rx_80_kV();
 working_distance_mm((u16 *)C22(unaff_SS,local_10 + -3),puVar4);
 fp_store_f_local(puVar4,uVar5);
 uVar3 = fp_to_int();
 uVar2 = (uint)uVar3;
 if (uVar1 < 5) {
  local_7 = 0; }
 else if ((uVar1 < 5) || (9 < uVar1)) {
  if ((uVar1 < 10) || (0xe < uVar1)) {
   if ((uVar1 < 0xf) || (0x13 < uVar1)) {
    if ((uVar1 < 0x14) || (0x18 < uVar1)) {
     if ((uVar1 < 0x19) || (0x2e < uVar1)) {
      if ((uVar1 < 0x2f) || (0x33 < uVar1)) {
       if ((uVar1 < 0x34) || (0x40 < uVar1)) goto LAB_e000_e383;
       local_7 = 7; }
      else {
       local_7 = 6; } }
     else {
      local_7 = 5; } }
    else {
     local_7 = 4; } }
   else {
LAB_e000_e383:
    local_7 = 3; } }
  else {
   local_7 = 2; } }
 else {
  local_7 = 1; }
 if (uVar2 < 8) {
  local_8 = 0; }
 else if ((uVar2 < 8) || (0xe < uVar2)) {
  if ((uVar2 < 0xf) || (0x13 < uVar2)) {
   if ((uVar2 < 0x14) || (0x1d < uVar2)) {
    if ((0x1d < uVar2) && (uVar2 < 0x26)) {
     local_8 = 4;
     goto LAB_e000_e3fd; }
    if ((0x25 < uVar2) && (uVar2 < 0x2d)) {
     local_8 = 5;
     goto LAB_e000_e3fd; }
    if ((0x2c < uVar2) && (uVar2 < 0x3d)) {
     local_8 = 6;
     goto LAB_e000_e3fd; } }
   local_8 = 3; }
  else {
   local_8 = 2; } }
 else {
  local_8 = 1; }
LAB_e000_e3fd:
 return *(u16 *)((uint)local_7 * 0xe + (uint)local_8 * 2 + 0x470a);
/* ==== EE43E EDDD:066E measure_swing_4 */
/* WARNING: Removing unreachable block (ram,0x000ee4f6) */
ulong near measure_swing_4(void)
 
 local_8 = 0;
 local_6 = 0;
 uVar2 = request_io_bus();
 if (((char)uVar2 == '\x01') && (uVar2 = auto_allowed(), (char)uVar2 == '\x01')) {
  for (local_4 = 0; local_4 < 4; local_4 = local_4 + 1) {
   scan_auto_AC();
   set_sample_clock(0,0x50);
   set_scan_pattern(0xba);
   delay_100(5);
   start_sampling();
   do {
    iVar4 = sampling_done(); } while (iVar4 == 0);
   clear_sampling_done();
   uVar3 = get_signal();
   if ((uVar3 == 0) || (uVar3 = get_signal(), 10 < uVar3)) {
    mean_peak_to_peak((uint *)(local_4 * 6 + 0x46f0),0x40,0x200,0x20,(undefined *)0x4fe);
    if ((*(int *)(local_4 * 6 + 0x46f2) == 0) && (*(uint *)(local_4 * 6 + 0x46f0) < 0x10))
    goto LAB_e000_e5e2;
    uVar3 = *(uint *)(local_4 * 6 + 0x46f0);
    uVar5 = *(uint *)(local_4 * 6 + 0x46f2);
    iVar4 = 4;
    do {
     uVar1 = uVar5 & 1;
     uVar5 = uVar5 >> 1;
     uVar3 = (uint)(CONCAT12(uVar1 != 0,uVar3) >> 1);
     iVar4 = iVar4 + -1; } while (iVar4 != 0);
LAB_e000_e51d:
    bVar6 = CARRY2(local_8,uVar3);
    local_8 = local_8 + uVar3;
    local_6 = local_6 + uVar5 + (uint)bVar6; }
   else {
    uVar3 = get_signal();
    if ((uVar3 == 0) || (uVar3 = get_signal(), 10 < uVar3)) {
     mean_peak_to_peak((uint *)(local_4 * 6 + 0x46f0),0x40,0x200,0x20,(undefined *)0x4fe);
     if ((*(int *)(local_4 * 6 + 0x46f2) == 0) && (*(uint *)(local_4 * 6 + 0x46f0) < 0x10))
     goto LAB_e000_e5e2;
     uVar3 = *(uint *)(local_4 * 6 + 0x46f0);
     uVar5 = *(uint *)(local_4 * 6 + 0x46f2);
     iVar4 = 4;
     do {
      uVar1 = uVar5 & 1;
      uVar5 = uVar5 >> 1;
      uVar3 = (uint)(CONCAT12(uVar1 != 0,uVar3) >> 1);
      iVar4 = iVar4 + -1; } while (iVar4 != 0);
     goto LAB_e000_e51d; }
    mean_peak_to_peak((uint *)(local_4 * 6 + 0x46f0),0x40,0x200,0x20,(undefined *)0x4fe);
    if ((*(int *)(local_4 * 6 + 0x46f2) != 0) || (0xf < *(uint *)(local_4 * 6 + 0x46f0))) {
     uVar3 = *(uint *)(local_4 * 6 + 0x46f0);
     uVar5 = *(uint *)(local_4 * 6 + 0x46f2);
     iVar4 = 4;
     do {
      uVar1 = uVar5 & 1;
      uVar5 = uVar5 >> 1;
      uVar3 = (uint)(CONCAT12(uVar1 != 0,uVar3) >> 1);
      iVar4 = iVar4 + -1; } while (iVar4 != 0);
     goto LAB_e000_e51d; }
LAB_e000_e5e2:
    bVar6 = 0xfffe < local_8;
    local_8 = local_8 + 1;
    local_6 = local_6 + bVar6; } } }
 else {
  mean_peak_to_peak((uint *)0x46f0,0x40,0x200,0x40,(undefined *)0x4fe);
  if ((four_readings_p2 == 0) && (four_readings < 8)) {
   local_8 = 0;
   local_6 = 0; }
  else {
   iVar4 = 3;
   local_8 = four_readings;
   local_6 = four_readings_p2;
   do {
    uVar3 = local_6 & 1;
    local_6 = local_6 >> 1;
    local_8 = (uint)(CONCAT12(uVar3 != 0,local_8) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0); } }
 release_io_bus();
 send_scan_speed();
 return C22(local_6 >> 2,local_8 >> 2) & 0xffff00ff;
/* ==== EE67A EDDD:08AA measure_average_4 */
ulong near measure_average_4(void)
 
 local_8 = 0;
 local_6 = 0;
 uVar2 = request_io_bus();
 if ((char)uVar2 == '\x01') {
  for (local_4 = 0; local_4 < 4; local_4 = local_4 + 1) {
   scan_auto_DC();
   set_sample_clock(0,0x28);
   set_scan_pattern(0xba);
   delay_100(5);
   start_sampling();
   do {
    iVar3 = sampling_done(); } while (iVar3 == 0);
   clear_sampling_done();
   average_level((uint *)(local_4 * 6 + 0x46f0),0x40,0x200,(undefined *)0x586);
   if ((*(int *)(local_4 * 6 + 0x46f2) == 0) && (*(uint *)(local_4 * 6 + 0x46f0) < 0x200)) {
    bVar6 = 0xfffe < local_8;
    local_8 = local_8 + 1;
    local_6 = local_6 + bVar6; }
   else {
    uVar4 = *(uint *)(local_4 * 6 + 0x46f0);
    uVar5 = *(uint *)(local_4 * 6 + 0x46f2);
    iVar3 = 9;
    do {
     uVar1 = uVar5 & 1;
     uVar5 = uVar5 >> 1;
     uVar4 = (uint)(CONCAT12(uVar1 != 0,uVar4) >> 1);
     iVar3 = iVar3 + -1; } while (iVar3 != 0);
    bVar6 = CARRY2(local_8,uVar4);
    local_8 = local_8 + uVar4;
    local_6 = local_6 + uVar5 + (uint)bVar6; } } }
 release_io_bus();
 send_scan_speed();
 return C22(local_6 >> 2,local_8 >> 2) & 0xffff00ff;
/* ==== EE76E EDDD:099E svc_1E0F_measure */
void svc_1E0F_measure(void)
 
 measure_swing_4();
 uVar1 = measure_average_4();
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x8f,(char)uVar1); }
 return;
/* ==== EE7B6 EDDD:09E6 scan_until_1E20 (no caller found) */
void scan_until_1E20(void)
 
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  scan_auto_AC();
  set_sample_clock(0,0x50);
  set_scan_pattern(0xba);
  delay_100(5);
  do {
   start_sampling();
   do {
    iVar2 = sampling_done(); } while (iVar2 == 0);
   clear_sampling_done();
   get_message(local_2a,0x40); } while (local_2a[0] != 0x1e20); }
 release_io_bus();
 send_scan_speed();
 return;
/* ==== EE82C EE82:000C set_timeout_left */
void set_timeout_left(undefined2 param_1)
 timeout_left = param_1;
 return;
/* ==== EE83E EE82:001E timeout_running */
undefined2 timeout_running(void)
 return timeout_left;
/* ==== EE84E EE82:002E start_timeout */
uint start_timeout(undefined2 param_1,undefined2 param_2,undefined2 param_3)
 
 set_timeout_left(param_3);
 load_timer0(0xc3,0x50);
 vec_F8_off = param_1;
 vec_F8_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffe;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE892 EE82:0072 start_timer0_reports */
uint start_timer0_reports(undefined2 param_1,undefined2 param_2)
 
 load_timer0(0xc3,0x50);
 vec_F8_off = param_1;
 vec_F8_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffe;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE8CE EE82:00AE stop_timeout */
byte stop_timeout(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 1);
 return bVar1 | 1;
/* ==== EE8F1 EE82:00D1 start_timer1_reports */
uint start_timer1_reports(undefined2 param_1,undefined2 param_2)
 
 load_timer1(0xc3,0x50);
 vec_FA_off = param_1;
 vec_FA_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffb;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE92D EE82:010D stop_timer1_reports */
byte stop_timer1_reports(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 4);
 return bVar1 | 4;
/* ==== EE950 EE95:0000 report_contrast_brightness */
void report_contrast_brightness(void)
 
 if (report_ticks_4B == 0) {
  uVar1 = idle_contrast_level();
  iVar2 = idle_brightness_level();
  send_2_words((char)uVar1,(char)iVar2);
  report_ticks_4B = 0x46;
  return; }
 report_ticks_4B = report_ticks_4B + -1;
 return;
/* ==== EE996 EE82:0176 idle_swing_old (no caller found) */
undefined2 idle_swing_old(void)
 
 set_sample_clock(0,0xfa);
 select_video_input();
 set_video_adc_dacs();
 set_scan_pattern(0xfc);
 delay_10(5);
 start_sampling();
 do {
  iVar3 = sampling_done(); } while (iVar3 == 0);
 clear_sampling_done();
 get_message(local_2a,0x40);
 puVar4 = local_2a;
 puVar5 = auStackY_162 + 0x81;
 COPYWORDS(0x14);
 dispatch_message(in_stack_0000ffa0,in_stack_0000ffa2);
 mean_peak_to_peak((uint *)&idle_reading_old,0x40,0x400,0x40,(undefined *)0x4fe);
 return idle_reading_old;
/* ==== EEA30 EE95:00E0 idle_swing_measure */
undefined2 idle_swing_measure(void)
 
 set_sample_clock(0,0xfa);
 select_video_input();
 set_video_adc_dacs();
 set_scan_pattern(0xfc);
 delay_10(5);
 start_sampling();
 do {
  iVar3 = sampling_done(); } while (iVar3 == 0);
 clear_sampling_done();
 get_message(local_2a,0x40);
 puVar4 = local_2a;
 puVar5 = auStackY_162 + 0x81;
 COPYWORDS(0x14);
 dispatch_message(in_stack_0000ffa0,in_stack_0000ffa2);
 mean_distance_from_zero((uint *)&idle_contrast_reading,0x40,0x400,(undefined *)0x4fe);
 return idle_contrast_reading;
/* ==== EEAC6 EE95:0176 idle_average_measure */
undefined2 idle_average_measure(void)
 
 set_sample_clock(1,0x40);
 mode_DC_on();
 set_video_adc_dacs();
 set_scan_pattern(0xba);
 delay_10(5);
 clear_sampling_done();
 start_sampling();
 do {
  iVar3 = sampling_done(); } while (iVar3 == 0);
 clear_sampling_done();
 select_video_input();
 get_message(local_2a,0x40);
 puVar4 = local_2a;
 puVar5 = auStackY_162 + 0x81;
 COPYWORDS(0x14);
 dispatch_message(in_stack_0000ffa0,in_stack_0000ffa2);
 average_level((uint *)&idle_brightness_reading,0x40,0x200,(undefined *)0x586);
 return idle_brightness_reading;
/* ==== EEB66 EE95:0216 idle_contrast */
void idle_contrast(void)
 
 idle_contrast_value = idle_swing_measure();
 if ((in_DX == 0) && (idle_contrast_value < 0x200)) {
  idle_contrast_value = 0;
  return; }
 iVar2 = 9;
 do {
  uVar1 = in_DX & 1;
  in_DX = in_DX >> 1;
  idle_contrast_value = (uint)(CONCAT12(uVar1 != 0,idle_contrast_value) >> 1);
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return;
/* ==== EEBB6 EE95:0266 idle_brightness */
void idle_brightness(void)
 
 idle_brightness_value = idle_average_measure();
 if ((in_DX == 0) && (idle_brightness_value < 0x200)) {
  idle_brightness_value = 0;
  return; }
 iVar2 = 9;
 do {
  uVar1 = in_DX & 1;
  in_DX = in_DX >> 1;
  idle_brightness_value = (uint)(CONCAT12(uVar1 != 0,idle_brightness_value) >> 1);
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return;
/* ==== EEC06 EE95:02B6 get_idle_contrast (no caller found) */
undefined2 get_idle_contrast(void)
 return idle_contrast_value;
/* ==== EEC16 EE95:02C6 idle_brightness_level_old (no caller found) */
uint idle_brightness_level_old(void)
 
 if ((idle_brightness_value & 0xf0) < 0x81) {
  local_4 = idle_brightness_value >> 4 & 0xf;
  if (7 < local_4) {
   local_4 = local_4 - 8;
   goto LAB_e000_ec73; } }
 else {
  if (0xf8 < idle_brightness_value) {
   local_4 = 0xf8;
   goto LAB_e000_ec73; }
  local_4 = idle_brightness_value >> 4 & 0xf; }
 local_4 = 8 - local_4;
LAB_e000_ec73:
 return local_4 & 0xff;
/* ==== EEC7E EE95:032E idle_brightness_level */
int idle_brightness_level(void)
 
 if (levels_brightness_p10 < idle_brightness_value) {
  if (levels_brightness_p12 < idle_brightness_value) {
   if (levels_brightness_p14 < idle_brightness_value) {
    if (levels_brightness_p16 < idle_brightness_value) {
     if (levels_brightness_p18 < idle_brightness_value) {
      if (levels_brightness_p1A < idle_brightness_value) {
       if (levels_brightness_p1C < idle_brightness_value) {
        if (levels_brightness_p1E < idle_brightness_value) {
         local_4 = 0xf8; }
        else {
         local_4 = 0xf9; } }
       else {
        local_4 = 0xfa; } }
      else {
       local_4 = 0xfb; } }
     else {
      local_4 = 0xfc; } }
    else {
     local_4 = 0xfd; } }
   else {
    local_4 = 0xfe; } }
  else {
   local_4 = 0xff; } }
 else if (levels_brightness < idle_brightness_value) {
  if (levels_brightness_p2 < idle_brightness_value) {
   if (levels_brightness_p4 < idle_brightness_value) {
    if (levels_brightness_p6 < idle_brightness_value) {
     if (levels_brightness_p8 < idle_brightness_value) {
      if (levels_brightness_pA < idle_brightness_value) {
       if (levels_brightness_pC < idle_brightness_value) {
        if (levels_brightness_pE < idle_brightness_value) {
         local_4 = 0; }
        else {
         local_4 = 1; } }
       else {
        local_4 = 2; } }
      else {
       local_4 = 3; } }
     else {
      local_4 = 4; } }
    else {
     local_4 = 5; } }
   else {
    local_4 = 6; } }
  else {
   local_4 = 7; } }
 else {
  local_4 = 8; }
 return local_4 << 8;
/* ==== EEDC0 EE95:0470 idle_contrast_level */
undefined2 idle_contrast_level(void)
 
 if (idle_contrast_value < levels_contrast_p12) {
  if (idle_contrast_value < levels_contrast_p10) {
   if (idle_contrast_value < levels_contrast_pE) {
    if (idle_contrast_value < levels_contrast_pC) {
     if (idle_contrast_value < levels_contrast_pA) {
      if (idle_contrast_value < levels_contrast_p8) {
       if (idle_contrast_value < levels_contrast_p6) {
        if (idle_contrast_value < levels_contrast_p4) {
         local_4 = 0xf8; }
        else {
         local_4 = 0xf9; } }
       else {
        local_4 = 0xfa; } }
      else {
       local_4 = 0xfb; } }
     else {
      local_4 = 0xfc; } }
    else {
     local_4 = 0xfd; } }
   else {
    local_4 = 0xfe; } }
  else {
   local_4 = 0xff; } }
 else if (idle_contrast_value < levels_contrast_p22) {
  if (idle_contrast_value < levels_contrast_p20) {
   if (idle_contrast_value < levels_contrast_p1E) {
    if (idle_contrast_value < levels_contrast_p1C) {
     if (idle_contrast_value < levels_contrast_p1A) {
      if (idle_contrast_value < levels_contrast_p18) {
       if (idle_contrast_value < levels_contrast_p16) {
        if (idle_contrast_value < levels_contrast_p14) {
         local_4 = 0; }
        else {
         local_4 = 1; } }
       else {
        local_4 = 2; } }
      else {
       local_4 = 3; } }
     else {
      local_4 = 4; } }
    else {
     local_4 = 5; } }
   else {
    local_4 = 6; } }
  else {
   local_4 = 7; } }
 else {
  local_4 = 8; }
 return local_4;
/* ==== EEEF8 EE95:05A8 sub_min_0_b */
int sub_min_0_b(uint param_1,uint param_2)
 if (param_1 < param_2) {
  param_1 = 0; }
 else {
  param_1 = param_1 - param_2; }
 return param_1;
/* ==== EEF1C EE95:05CC add_max_FF */
uint add_max_FF(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfe < param_1) {
  param_1 = 0xff; }
 return param_1;
/* ==== EEF3E EE95:05EE add_max_80 */
uint add_max_80(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0x80 < param_1) {
  param_1 = 0x80; }
 return param_1;
/* ==== EEF60 EE95:0610 sub_min_1 */
int sub_min_1(uint param_1,uint param_2)
 if ((param_1 < param_2) || (param_1 = param_1 - param_2, param_1 == 0)) {
  param_1 = 1; }
 return param_1;
/* ==== EEF88 EE95:0638 build_brightness_levels */
void build_brightness_levels(uint param_1)
 
 if (param_1 < 9) {
  iVar1 = param_1 * 0xb;
  levels_brightness = add_max_FF(0x14,iVar1);
  levels_brightness_p2 = add_max_FF(0x20,iVar1);
  levels_brightness_p4 = add_max_FF(0x2c,iVar1);
  levels_brightness_p6 = add_max_FF(0x38,iVar1);
  levels_brightness_p8 = add_max_FF(0x44,iVar1);
  levels_brightness_pA = add_max_FF(0x50,iVar1);
  levels_brightness_pC = add_max_FF(0x5c,iVar1);
  levels_brightness_pE = add_max_FF(0x68,iVar1);
  levels_brightness_p10 = add_max_FF(0x74,iVar1);
  levels_brightness_p12 = add_max_FF(0x80,iVar1);
  levels_brightness_p14 = add_max_FF(0x8c,iVar1);
  levels_brightness_p16 = add_max_FF(0x98,iVar1);
  levels_brightness_p18 = add_max_FF(0xa4,iVar1);
  levels_brightness_p1A = add_max_FF(0xb0,iVar1);
  levels_brightness_p1C = add_max_FF(0xbc,iVar1);
  levels_brightness_p1E = add_max_FF(200,iVar1);
  levels_brightness_p20 = add_max_FF(0xd4,iVar1);
  levels_brightness_p22 = add_max_FF(0xe0,iVar1);
  levels_brightness_p24 = add_max_FF(0xec,iVar1); }
 else {
  uVar2 = (0x100 - param_1) * 0xb;
  levels_brightness = sub_min_0_b(0x14,uVar2);
  levels_brightness_p2 = sub_min_0_b(0x20,uVar2);
  levels_brightness_p4 = sub_min_0_b(0x2c,uVar2);
  levels_brightness_p6 = sub_min_0_b(0x38,uVar2);
  levels_brightness_p8 = sub_min_0_b(0x44,uVar2);
  levels_brightness_pA = sub_min_0_b(0x50,uVar2);
  levels_brightness_pC = sub_min_0_b(0x5c,uVar2);
  levels_brightness_pE = sub_min_0_b(0x68,uVar2);
  levels_brightness_p10 = sub_min_0_b(0x74,uVar2);
  levels_brightness_p12 = sub_min_0_b(0x80,uVar2);
  levels_brightness_p14 = sub_min_0_b(0x8c,uVar2);
  levels_brightness_p16 = sub_min_0_b(0x98,uVar2);
  levels_brightness_p18 = sub_min_0_b(0xa4,uVar2);
  levels_brightness_p1A = sub_min_0_b(0xb0,uVar2);
  levels_brightness_p1C = sub_min_0_b(0xbc,uVar2);
  levels_brightness_p1E = sub_min_0_b(200,uVar2);
  levels_brightness_p20 = sub_min_0_b(0xd4,uVar2);
  levels_brightness_p22 = sub_min_0_b(0xe0,uVar2);
  levels_brightness_p24 = sub_min_0_b(0xec,uVar2); }
 return;
/* ==== EF1D8 EE95:0888 build_contrast_levels */
void build_contrast_levels(uint param_1)
 
 if (param_1 < 9) {
  uVar1 = param_1 << 1;
  levels_contrast = sub_min_1(3,uVar1);
  levels_contrast_p2 = sub_min_1(4,uVar1);
  levels_contrast_p4 = sub_min_1(5,uVar1);
  levels_contrast_p6 = sub_min_1(6,uVar1);
  levels_contrast_p8 = sub_min_1(7,uVar1);
  levels_contrast_pA = sub_min_1(8,uVar1);
  levels_contrast_pC = sub_min_1(9,uVar1);
  levels_contrast_pE = sub_min_1(0xb,uVar1);
  levels_contrast_p10 = sub_min_1(0xd,uVar1);
  levels_contrast_p12 = sub_min_1(0xe,uVar1);
  levels_contrast_p14 = sub_min_1(0x10,uVar1);
  levels_contrast_p16 = sub_min_1(0x12,uVar1);
  levels_contrast_p18 = sub_min_1(0x15,uVar1);
  levels_contrast_p1A = sub_min_1(0x18,uVar1);
  levels_contrast_p1C = sub_min_1(0x1b,uVar1);
  levels_contrast_p1E = sub_min_1(0x1e,uVar1);
  levels_contrast_p20 = sub_min_1(0x22,uVar1);
  levels_contrast_p22 = sub_min_1(0x26,uVar1);
  levels_contrast_p24 = sub_min_1(0x29,uVar1); }
 else {
  iVar2 = (0x100 - param_1) * 2;
  levels_contrast = add_max_80(3,iVar2);
  levels_contrast_p2 = add_max_80(4,iVar2);
  levels_contrast_p4 = add_max_80(5,iVar2);
  levels_contrast_p6 = add_max_80(6,iVar2);
  levels_contrast_p8 = add_max_80(7,iVar2);
  levels_contrast_pA = add_max_80(8,iVar2);
  levels_contrast_pC = add_max_80(9,iVar2);
  levels_contrast_pE = add_max_80(0xb,iVar2);
  levels_contrast_p10 = add_max_80(0xd,iVar2);
  levels_contrast_p12 = add_max_80(0xe,iVar2);
  levels_contrast_p14 = add_max_80(0x10,iVar2);
  levels_contrast_p16 = add_max_80(0x12,iVar2);
  levels_contrast_p18 = add_max_80(0x15,iVar2);
  levels_contrast_p1A = add_max_80(0x18,iVar2);
  levels_contrast_p1C = add_max_80(0x1b,iVar2);
  levels_contrast_p1E = add_max_80(0x1e,iVar2);
  levels_contrast_p20 = add_max_80(0x22,iVar2);
  levels_contrast_p22 = add_max_80(0x26,iVar2);
  levels_contrast_p24 = add_max_80(0x29,iVar2); }
 return;
/* ==== EF424 EE95:0AD4 svc_1E0C_report_scale */
void svc_1E0C_report_scale(undefined2 param_1,uint param_2)
 
 report_scale = param_2;
 build_contrast_levels(param_2 & 0xff);
 build_brightness_levels(param_2 >> 8);
 local_d = -1;
 while (local_d != '\0') {
  local_d = send_2_words(0x8c,(char)report_scale); }
 return;
/* ==== EF496 EE95:0B46 get_report_scale (no caller found) */
undefined2 get_report_scale(void)
 return report_scale;
/* ==== EF4A6 EF4A:0006 before_chain */
void near before_chain(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x32)) {
  case 0xef507:
   quick_contrast_if_needed();
   return;
  case 0xef511:
   set_brightness_by_signal(0x800);
   set_BEI_gain_relays(1);
   set_gain(0x800);
   return;
  case 0xef534:
   quick_COMPO();
   return;
  case 0xef53e:
   quick_contrast_DC(); } }
 return;
/* ==== EF548 EF4A:00A8 after_chain */
void near after_chain(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0xce)) {
  case 0xef5a0:
   fine_COMPO();
   return;
  case 0xef5aa:
   auto_contrast_brightness(); } }
 return;
/* ==== EF5B4 EF4A:0114 chain_focus */
void chain_focus(void)
 before_chain();
 auto_focus_by_signal();
 after_chain();
 return;
/* ==== EF5D4 EF4A:0134 chain_stig */
void chain_stig(void)
 before_chain();
 auto_stigmator();
 after_chain();
 return;
/* ==== EF5EC EF4A:014C chain_focus_stig_fine */
void chain_focus_stig_fine(void)
 
 uVar1 = stig_default_for_kV_WD();
 set_stig_X(uVar1);
 set_stig_Y(in_DX);
 delay_1000(2);
 auto_focus_by_signal();
 auto_stigmator();
 scan_auto_AC();
 AFC_fine();
 send_AFC();
 return;
/* ==== EF646 EF4A:01A6 chain_focus_stig */
void chain_focus_stig(void)
 
 before_chain();
 uVar2 = xo_DX;
 uVar1 = stig_default_for_kV_WD();
 set_stig_X(uVar1);
 set_stig_Y(uVar2);
 delay_1000(2);
 auto_focus_by_signal();
 auto_stigmator();
 after_chain();
 scan_auto_AC();
 AFC_fine();
 send_AFC();
 return;
/* ==== EF69E EF4A:01FE chain_all_old (no caller found) */
void chain_all_old(void)
 
 auto_contrast_brightness();
 get_message(local_2a,0x40);
 set_stig_X(0x800);
 set_stig_Y(0x800);
 delay_1000(2);
 auto_focus_by_signal();
 get_message(local_2a,0x40);
 return;
/* ==== EF6F6 EF4A:0256 after_kv_change */
void after_kv_change(void)
 
 uVar4 = get_rx_55_chain_options();
 uVar4 = uVar4 & 0xc;
 if (uVar4 == 0xc) {
  local_6 = 0x500; }
 else if (uVar4 == 8) {
  local_6 = 0x200; }
 else {
  if (uVar4 != 4) {
   if (uVar4 == 0) {
    return; }
   return; }
  local_6 = 0x300; }
 start_timeout(0xfa,0xe060,0xfa);
 do {
  get_message((uint *)&chain_message,0x40);
  puVar8 = auStackY_138 + 0x81;
  puVar7 = (u16 *)&chain_message;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ffca,in_stack_0000ffcc); } while ((chain_message != 0x4702) && (iVar6 = timeout_running(), iVar6 != 0));
 stop_timeout();
 delay_1000(7);
 uVar5 = request_io_bus();
 if ((((char)uVar5 == '\x01') && (uVar4 = get_HT_state(), uVar4 == 4)) &&
  ((iVar6 = get_kV_change_mode(), iVar6 != 0 || (uVar4 = get_kV_change_state(), uVar4 != 4)))) {
  send_started(0x5f04);
  run_auto_function(local_6);
  restore_dynamic_focus(); }
 cVar3 = get_1E07_running();
 if (cVar3 != '\0') {
  start_timer0_reports(4,0xe060); }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5f02);
 return;
/* ==== EF830 EF4A:0390 wait_beam_on */
void wait_beam_on(void)
 
 start_timeout(0xfa,0xe060,0xfa);
 do {
  get_message((uint *)&chain_message,0x40);
  puVar8 = auStackY_13a + 0x81;
  puVar7 = (u16 *)&chain_message;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ffc8,in_stack_0000ffca);
  if (chain_message == 0x4702) break;
  iVar6 = timeout_running(); } while (iVar6 != 0);
 stop_timeout();
 delay_1000(5);
 get_rx_55_chain_options();
 uVar4 = request_io_bus();
 if ((char)uVar4 == '\x01') {
  uVar5 = get_HT_state();
  if (uVar5 == 4) {
   iVar6 = get_kV_change_mode();
   if (iVar6 == 0) {
    uVar5 = get_kV_change_state();
    if (uVar5 == 4) goto LAB_e000_f8f8; }
   send_started(0x5f04);
   run_auto_function(0x200);
   restore_dynamic_focus(); } }
LAB_e000_f8f8:
 cVar3 = get_1E07_running();
 if (cVar3 != '\0') {
  start_timer0_reports(4,0xe060); }
 release_io_bus();
 send_scan_speed();
 send_finished(0x5f02);
 return;
/* ==== EF92E EF4A:048E run_after_kV */
void run_after_kV(void)
 
 uVar1 = get_rx_55_chain_options();
 uVar1 = uVar1 & 0xc;
 uVar2 = get_HT_state();
 if ((uVar2 == 4) && (uVar1 != 0)) {
  if ((uVar1 == 0xc) || (uVar1 == 4)) {
   after_kv_change();
   return; }
  if (uVar1 == 8) {
   wait_beam_on(); } }
 return;
/* ==== EF980 EF4A:04E0 cmd_5E_chain */
void cmd_5E_chain(void)
 
 local_6 = 0;
 uVar1 = get_rx_55_chain_options();
 uVar1 = uVar1 & 3;
 if (uVar1 == 1) {
  local_6 = 0x300; }
 else if (uVar1 == 2) {
  local_6 = 0x200; }
 else if (uVar1 == 3) {
  local_6 = 0x500; }
 uVar2 = request_io_bus();
 if (((char)uVar2 == '\x01') && (iVar3 = auto_allowed(), iVar3 == 1)) {
  send_started(0x5e04);
  run_auto_function(local_6);
  restore_dynamic_focus(); }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5e02);
 return;
/* ==== EFA1E EF4A:057E set_clock_3C (no caller found) */
void near set_clock_3C(void)
 set_sample_clock(0,0x3c);
 return;
/* ==== EFA3A EFA1:002A afd_wide_search */
void afd_wide_search(void)
 
 set_OL(0x666);
 delay_1000(5);
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_8 = 0x10;
 local_a = 0x200;
 uVar1 = clamp_OL_666_FFF(0x666);
 set_OL(uVar1);
 uVar5 = 0x40;
 uVar4 = 0x484c;
 uVar1 = local_8;
 uVar2 = clamp_OL_666_FFF(0xfff);
 uVar3 = clamp_OL_666_FFF(0x666);
 uVar4 = find_OL_sweep_wide(uVar3,uVar2,uVar1,local_a,uVar4,uVar5);
 uVar3 = 0;
 uVar1 = clamp_OL_666_FFF(0xfff);
 uVar2 = clamp_OL_666_FFF(0x666);
 keep_focus_curve(uVar2,uVar1,local_8,uVar4,uVar3);
 delay_1000(2);
 return;
/* ==== EFAFE EFA1:00EE OL_sweep_older */
void OL_sweep_older(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0);
 local_14 = get_OL();
 uVar8 = 0xe9db;
 puVar7 = (u16 *)0xfb3f;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_18 + -6),puVar7);
 fp_store_f_local(puVar7,uVar8);
 uVar6 = fp_to_int();
 uVar2 = (uint)uVar6;
 if (uVar2 < 0x10) {
  local_4 = iVar1 - 0x280;
  local_6 = iVar1 + 0x300; }
 else {
  if ((uVar2 < 0x10) || (0x19 < uVar2)) {
   if ((uVar2 < 0x1a) || (0x23 < uVar2)) {
    local_4 = iVar1 - 0xc0;
    local_6 = iVar1 + 0x100;
    local_8 = 0x10; }
   else {
    local_4 = iVar1 - 0x100;
    local_6 = iVar1 + 0x180;
    local_8 = 0x18; }
   goto LAB_e000_fbd9; }
  local_4 = iVar1 - 0x200;
  local_6 = iVar1 + 0x280; }
 local_8 = 0x20;
LAB_e000_fbd9:
 uVar2 = clamp_OL_666_FFF(local_4);
 uVar3 = clamp_OL_666_FFF(local_6);
 local_a = 0x100;
 if (uVar2 < local_14) {
  for (; uVar2 <= local_14; local_14 = local_14 - 8) {
   delay_10(1);
   uVar4 = clamp_OL_666_FFF(local_14);
   set_OL(uVar4); } }
 else {
  for (; local_14 <= uVar2; local_14 = local_14 + 8) {
   delay_10(1);
   uVar4 = clamp_OL_666_FFF(local_14);
   set_OL(uVar4); } }
 uVar4 = clamp_OL_666_FFF(uVar2);
 set_OL(uVar4);
 delay_1000(1);
 uVar9 = 0x40;
 uVar8 = 0x484c;
 iVar1 = local_8;
 uVar4 = clamp_OL_666_FFF(uVar3);
 uVar5 = clamp_OL_666_FFF(uVar2);
 uVar8 = find_OL_sweep(uVar5,uVar4,iVar1,local_a,uVar8,uVar9);
 uVar4 = 0;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 keep_focus_curve(uVar2,uVar3,local_8,uVar8,uVar4);
 delay_100(3);
 return;
/* ==== EFCD0 EFA1:02C0 OL_sweep_by_WD_below_40 */
void OL_sweep_by_WD_below_40(void)
 
 set_sample_clock(0,0x50);
 set_scan_pattern(0);
 local_1a = get_OL();
 uVar9 = 0xe9db;
 puVar8 = (u16 *)0xfd23;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_1e + -3),puVar8);
 fp_store_f_local(puVar8,uVar9);
 uVar6 = fp_to_int();
 uVar2 = (uint)uVar6;
 if ((uVar2 == 0) || (7 < uVar2)) {
  if ((uVar2 < 8) || (0xd < uVar2)) {
   if ((uVar2 < 0xe) || (0x16 < uVar2)) {
    if ((uVar2 < 0x17) || (0x19 < uVar2)) {
     if ((uVar2 < 0x1a) || (0x27 < uVar2)) {
      focus_from_WD();
      return; }
     local_e = 0x100;
     local_10 = 0x100;
     local_8 = 0x10; }
    else {
     local_e = 0x100;
     local_10 = 0x100;
     local_8 = 0x18; } }
   else {
    local_e = 0x140;
    local_10 = 0x1c0;
    local_8 = 0x20; }
   goto LAB_e000_fddb; }
  local_e = 0x200;
  local_10 = 0x200; }
 else {
  local_e = 0x280;
  local_10 = 0x280; }
 local_8 = 0x28;
LAB_e000_fddb:
 uVar2 = clamp_OL_666_FFF(iVar1 - local_e);
 uVar3 = clamp_OL_666_FFF(iVar1 + local_10);
 local_a = 0x100;
 if (uVar2 < local_1a) {
  if (0x17 < local_1a - uVar2) {
   for (; uVar2 <= local_1a; local_1a = local_1a - 0x18) {
    uVar4 = clamp_OL_666_FFF(local_1a);
    set_OL(uVar4); } } }
 else if (0x17 < uVar2 - local_1a) {
  for (; local_1a <= uVar2; local_1a = local_1a + 0x18) {
   uVar4 = clamp_OL_666_FFF(local_1a);
   set_OL(uVar4); } }
 uVar4 = clamp_OL_666_FFF(uVar2);
 set_OL(uVar4);
 delay_1000(1);
 uVar7 = 0x40484c;
 iVar1 = local_8;
 uVar4 = clamp_OL_666_FFF(uVar3);
 uVar5 = clamp_OL_666_FFF(uVar2);
 uVar9 = find_OL_sweep(uVar5,uVar4,iVar1,local_a,(int)uVar7,(int)((ulong)uVar7 >> 0x10));
 uVar4 = 0;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 keep_focus_curve(uVar2,uVar3,local_8,uVar9,uVar4);
 delay_100(3);
 return;
/* ==== EFEF4 EFA1:04E4 OL_sweep_WD_40_60 */
void OL_sweep_WD_40_60(void)
 
 uVar9 = 0x50;
 puVar8 = (u16 *)0x0;
 set_sample_clock(0,0x50);
 set_scan_pattern(0);
 working_distance_mm((u16 *)C22(unaff_SS,local_1c + -3),puVar8);
 fp_store_f_local(puVar8,uVar9);
 uVar6 = fp_to_int();
 uVar2 = (uint)uVar6;
 if ((((uVar2 < 0x1a) || (0x27 < uVar2)) && (0x27 < uVar2)) && (uVar2 < 0x3d)) {
  local_8 = 0xc;
  iVar1 = OL_from_working_distance();
  uVar2 = clamp_OL_666_FFF(iVar1 - 0x100);
  uVar3 = clamp_OL_666_FFF(iVar1 + 0x100);
  local_a = 0x100;
  set_OL(0x666);
  delay_1000(2);
  uVar4 = clamp_OL_666_FFF(uVar2);
  set_OL(uVar4);
  delay_1000(2);
  uVar7 = 0x40;
  uVar9 = 0x484c;
  iVar1 = local_8;
  uVar4 = clamp_OL_666_FFF(uVar3);
  uVar5 = clamp_OL_666_FFF(uVar2);
  uVar9 = find_OL_sweep(uVar5,uVar4,iVar1,local_a,uVar9,uVar7);
  uVar4 = 0;
  uVar3 = clamp_OL_666_FFF(uVar3);
  uVar2 = clamp_OL_666_FFF(uVar2);
  keep_focus_curve(uVar2,uVar3,local_8,uVar9,uVar4);
  delay_100(3);
  return; }
 focus_from_WD();
 return;
/* ==== F0040 EFA1:0630 OL_sweep_high_mag */
void OL_sweep_high_mag(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = get_OL();
 uVar8 = 0xe9db;
 puVar7 = (u16 *)&targets_pp_SEI_pC;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_1c + -6),puVar7);
 fp_store_f_local(puVar7,uVar8);
 uVar6 = fp_to_int();
 uVar2 = (uint)uVar6;
 if ((uVar2 == 0) || (7 < uVar2)) {
  if ((uVar2 < 8) || (0xd < uVar2)) {
   if ((uVar2 < 0xe) || (0x16 < uVar2)) {
    if ((uVar2 < 0x17) || (0x19 < uVar2)) {
     if ((uVar2 < 0x1a) || (0x27 < uVar2)) {
      local_e = 0x100;
      local_10 = 0x100;
      local_8 = 8; }
     else {
      local_e = 0x100;
      local_10 = 0x100;
      local_8 = 0xc; } }
    else {
     local_e = 0x100;
     local_10 = 0x100;
     local_8 = 0x10; }
    goto LAB_f000_0144; }
   local_e = 0x180;
   local_10 = 0x180; }
  else {
   local_e = 0x200;
   local_10 = 0x200; } }
 else {
  local_e = 0x280;
  local_10 = 0x280; }
 local_8 = 0x18;
LAB_f000_0144:
 uVar2 = clamp_OL_666_FFF(iVar1 - local_e);
 uVar3 = clamp_OL_666_FFF(iVar1 + local_10);
 local_a = 0x200;
 if (uVar2 < local_18) {
  for (; uVar2 <= local_18; local_18 = local_18 - 0x10) {
   uVar4 = clamp_OL_666_FFF(local_18);
   set_OL(uVar4); } }
 else {
  for (; local_18 <= uVar2; local_18 = local_18 + 0x10) {
   uVar4 = clamp_OL_666_FFF(local_18);
   set_OL(uVar4); } }
 uVar4 = clamp_OL_666_FFF(uVar2);
 set_OL(uVar4);
 delay_1000(2);
 uVar9 = 0x40;
 uVar8 = 0x484c;
 iVar1 = local_8;
 uVar4 = clamp_OL_666_FFF(uVar3);
 uVar5 = clamp_OL_666_FFF(uVar2);
 uVar8 = find_OL_sweep(uVar5,uVar4,iVar1,local_a,uVar8,uVar9);
 uVar4 = 0;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 keep_focus_curve(uVar2,uVar3,local_8,uVar8,uVar4);
 delay_100(3);
 return;
/* ==== F023A EFA1:082A OL_sweep_low_mag */
void OL_sweep_low_mag(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = get_OL();
 uVar8 = 0xe9db;
 puVar7 = (u16 *)0x286;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_1c + -6),puVar7);
 fp_store_f_local(puVar7,uVar8);
 uVar6 = fp_to_int();
 uVar2 = (uint)uVar6;
 if ((uVar2 == 0) || (7 < uVar2)) {
  if ((uVar2 < 8) || (0xd < uVar2)) {
   if ((uVar2 < 0xe) || (0x16 < uVar2)) {
    if ((uVar2 < 0x17) || (0x19 < uVar2)) {
     if ((uVar2 < 0x1a) || (0x27 < uVar2)) {
      local_e = 0x100;
      local_10 = 0x100;
      local_8 = 8; }
     else {
      local_e = 0x100;
      local_10 = 0x100;
      local_8 = 0xc; } }
    else {
     local_e = 0x100;
     local_10 = 0x100;
     local_8 = 0x10; }
    goto LAB_f000_033e; }
   local_e = 0x180;
   local_10 = 0x180; }
  else {
   local_e = 0x200;
   local_10 = 0x200; } }
 else {
  local_e = 0x280;
  local_10 = 0x280; }
 local_8 = 0x20;
LAB_f000_033e:
 uVar2 = clamp_OL_666_FFF(iVar1 - local_e);
 uVar3 = clamp_OL_666_FFF(iVar1 + local_10);
 local_a = 0x200;
 if (uVar2 < local_18) {
  for (; uVar2 <= local_18; local_18 = local_18 - 0x18) {
   uVar4 = clamp_OL_666_FFF(local_18);
   set_OL(uVar4); } }
 else {
  for (; local_18 <= uVar2; local_18 = local_18 + 0x18) {
   uVar4 = clamp_OL_666_FFF(local_18);
   set_OL(uVar4); } }
 uVar4 = clamp_OL_666_FFF(uVar2);
 set_OL(uVar4);
 delay_1000(2);
 uVar9 = 0x40;
 uVar8 = 0x484c;
 iVar1 = local_8;
 uVar4 = clamp_OL_666_FFF(uVar3);
 uVar5 = clamp_OL_666_FFF(uVar2);
 uVar8 = find_OL_sweep(uVar5,uVar4,iVar1,local_a,uVar8,uVar9);
 uVar4 = 0;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 keep_focus_curve(uVar2,uVar3,local_8,uVar8,uVar4);
 delay_100(3);
 return;
/* ==== F0434 F043:0004 sub_min_0_c */
int sub_min_0_c(uint param_1,uint param_2)
 if (param_1 < param_2) {
  return 0; }
 return param_1 - param_2;
/* ==== F0456 F043:0026 add_max_FFF_b */
uint add_max_FFF_b(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== F0478 F043:0048 get_COMPO_brightness */
undefined2 get_COMPO_brightness(void)
 return COMPO_brightness_set;
/* ==== F0488 F043:0058 set_COMPO_brightness_gain */
void set_COMPO_brightness_gain(uint param_1)
 
 COMPO_work = 0;
 COMPO_work_p2 = 0;
 COMPO_work_p4 = 0;
 COMPO_work_p6 = 0;
 COMPO_brightness_set = param_1;
 COMPO_brightness_out = param_1;
 COMPO_brightness_out_p2 = 0;
 uVar3 = get_rx_5C_polarity();
 get_BEI_tables((u16 *)0x4e4c,0x40);
 bVar1 = get_BEI_gain_relays();
 bVar2 = get_BEI_gain_relays();
 if ((bVar1 & 4) == 0) {
  uVar7 = *(uint *)((bVar2 & 3) * 2 + 0x4e4c); }
 else {
  COMPO_work_p2 = (int)BEI_tables_copy_pC >> 0xf;
  COMPO_work = BEI_tables_copy_pC;
  COMPO_work_p6 = BEI_tables_copy_pE >> 0xf;
  COMPO_work_p4 = BEI_tables_copy_pE;
  if (uVar3 == 2) {
   COMPO_brightness_out = ~COMPO_brightness_out & 0xfff;
   COMPO_brightness_out_p2 = 0; }
  iVar8 = 0;
  uVar7 = 0x600;
  uVar6 = long_multiply(0xb00 - COMPO_brightness_out,-(uint)(0xb00 < COMPO_brightness_out) - COMPO_brightness_out_p2);
  iVar4 = (int)((ulong)uVar6 >> 0x10);
  uVar7 = long_divide_signed(uVar7,iVar8);
  bVar5 = CARRY2(COMPO_brightness_out,COMPO_work - uVar7);
  COMPO_brightness_out = COMPO_brightness_out + (COMPO_work - uVar7);
  COMPO_brightness_out_p2 =
    COMPO_brightness_out_p2 + ((COMPO_work_p2 - iVar4) - (uint)(COMPO_work < uVar7)) + (uint)bVar5;
  if (COMPO_brightness_out_p2 < 0) {
   COMPO_brightness_out = 0;
   COMPO_brightness_out_p2 = 0; }
  else if ((SBORROW2(0,COMPO_brightness_out_p2) != SBORROW2(-COMPO_brightness_out_p2,(uint)(0xfff < COMPO_brightness_out)))
      != (int)(-COMPO_brightness_out_p2 - (uint)(0xfff < COMPO_brightness_out)) < 0) {
   COMPO_brightness_out = 0xfff;
   COMPO_brightness_out_p2 = 0; }
  if (uVar3 == 2) {
   COMPO_brightness_out = ~COMPO_brightness_out & 0xfff;
   COMPO_brightness_out_p2 = 0; }
  uVar7 = *(uint *)((bVar2 & 3) * 2 + 0x4e4c);
  bVar5 = CARRY2(COMPO_brightness_out,uVar7);
  COMPO_brightness_out = COMPO_brightness_out + uVar7;
  COMPO_brightness_out_p2 = COMPO_brightness_out_p2 + ((int)uVar7 >> 0xf) + (uint)bVar5;
  uVar7 = get_signal();
  if (uVar7 != 4) goto LAB_f000_0603;
  uVar7 = get_shadow_level();
  uVar7 = *(uint *)(uVar7 * 2 + 0x4e64); }
 bVar5 = CARRY2(COMPO_brightness_out,uVar7);
 COMPO_brightness_out = COMPO_brightness_out + uVar7;
 COMPO_brightness_out_p2 = COMPO_brightness_out_p2 + ((int)uVar7 >> 0xf) + (uint)bVar5;
LAB_f000_0603:
 if (COMPO_brightness_out_p2 < 0) {
  COMPO_brightness_out = 0;
  COMPO_brightness_out_p2 = 0; }
 else if ((SBORROW2(0,COMPO_brightness_out_p2) != SBORROW2(-COMPO_brightness_out_p2,(uint)(0xfff < COMPO_brightness_out))) !=
     (int)(-COMPO_brightness_out_p2 - (uint)(0xfff < COMPO_brightness_out)) < 0) {
  COMPO_brightness_out = 0xfff;
  COMPO_brightness_out_p2 = 0; }
 if (uVar3 == 2) {
  COMPO_brightness_out = ~COMPO_brightness_out & 0xfff;
  COMPO_brightness_out_p2 = 0; }
 set_COMPO_brightness(COMPO_brightness_out);
 return;
/* ==== F0658 F043:0228 step_COMPO_brightness */
int near step_COMPO_brightness(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 local_4 = param_1;
 set_COMPO_brightness_gain(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) break;
  delay_10(5);
  set_COMPO_brightness_gain(local_4);
  average_level((uint *)&COMPO_work_p8,0x40,param_4,(undefined *)(u16 *)&saved_WD_mm_p2);
  iVar2 = get_COMPO_brightness();
  COMPO_work_pC = iVar2 - param_3;
  if ((COMPO_work_pA == 0) && (COMPO_work_p8 < param_4)) {
   COMPO_work_p8 = 0;
   COMPO_work_pA = 0; }
  else {
   long_divide_assign(); }
  iVar2 = get_curve_pass();
  uVar1 = COMPO_work_pA;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x1bb6) = COMPO_work_p8;
   *(uint *)(local_6 * 4 + 0x1bb8) = uVar1; }
  else {
   *(uint *)((undefined *)&curve_brightness_2 + local_6 * 4) = COMPO_work_p8;
   *(uint *)((undefined *)&curve_brightness_2_p2 + local_6 * 4) = uVar1; }
  local_6 = local_6 + 1;
  if ((COMPO_work_pA <= target_average_p2) &&
   ((COMPO_work_pA != target_average_p2 || (COMPO_work_p8 <= target_average)))) {
   set_COMPO_brightness_gain(COMPO_work_pC);
   keep_result(COMPO_work_pC,0,COMPO_work_p8,COMPO_work_pA);
   return local_6; } }
 iVar2 = FUN_f000_0788();
 return iVar2;
/* ==== F07BE F043:038E step_COMPO_brightness_b */
int near step_COMPO_brightness_b(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 local_4 = param_1;
 set_COMPO_brightness_gain(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) break;
  delay_10(5);
  set_COMPO_brightness_gain(local_4);
  average_level((uint *)&COMPO_work_pE,0x40,param_4,(undefined *)(u16 *)&saved_WD_mm_p2);
  iVar1 = get_COMPO_brightness();
  COMPO_work_p12 = iVar1 - param_3;
  if ((COMPO_work_p10 == 0) && (COMPO_work_pE < param_4)) {
   COMPO_work_pE = 0;
   COMPO_work_p10 = 0; }
  else {
   long_divide_assign(); }
  iVar1 = get_curve_pass();
  uVar2 = COMPO_work_p10;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x1bb6) = COMPO_work_pE;
   *(uint *)(local_6 * 4 + 0x1bb8) = uVar2; }
  else {
   *(uint *)((undefined *)&curve_brightness_2 + local_6 * 4) = COMPO_work_pE;
   *(uint *)((undefined *)&curve_brightness_2_p2 + local_6 * 4) = uVar2; }
  local_6 = local_6 + 1;
  if ((COMPO_work_p10 <= target_average_p2) &&
   ((COMPO_work_p10 != target_average_p2 || (COMPO_work_pE <= target_average)))) {
   set_COMPO_brightness_gain(COMPO_work_p12);
   uVar2 = COMPO_work_p12;
LAB_f000_0912:
   keep_result(uVar2,0,COMPO_work_pE,COMPO_work_p10);
   return local_6; } }
 local_6 = -1;
 set_COMPO_brightness_gain(local_4 - param_3);
 uVar2 = local_4 - param_3;
 goto LAB_f000_0912;
/* ==== F0924 F043:04F4 bisect_COMPO_brightness */
uint near bisect_COMPO_brightness(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_COMPO_brightness_gain(param_1 + local_6 >> 1);
 delay_1000(2);
 while ((local_4 <= local_6 && (local_c < 0x14))) {
  uVar1 = local_4 + local_6 >> 1;
  set_COMPO_brightness_gain(uVar1);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&COMPO_work_p14,0x40,param_3,(undefined *)(u16 *)&saved_WD_mm_p2);
  if ((COMPO_work_p16 == 0) && (COMPO_work_p14 < param_3)) {
   COMPO_work_p14 = param_3;
   COMPO_work_p16 = 0; }
  iVar2 = get_curve_pass();
  if (iVar2 == 0) {
   uVar4 = COMPO_work_p16;
   uVar3 = long_divide_unsigned(param_3,0);
   *(uint *)(local_c * 4 + 0x1bb6) = uVar3;
   *(uint *)(local_c * 4 + 0x1bb8) = uVar4; }
  else {
   uVar4 = COMPO_work_p16;
   uVar3 = long_divide_unsigned(param_3,0);
   *(uint *)((undefined *)&curve_brightness_2 + local_c * 4) = uVar3;
   *(uint *)((undefined *)&curve_brightness_2_p2 + local_c * 4) = uVar4; }
  local_c = local_c + 1;
  uVar4 = COMPO_work_p16;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = COMPO_work_p16;
   uVar3 = long_divide_unsigned(param_3,0);
   if ((uVar4 < target_average_p2) || ((uVar4 == target_average_p2 && (uVar3 <= target_average))))
   goto LAB_f000_0b17;
   local_4 = uVar1 + 1;
   uVar1 = COMPO_work_p16;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = COMPO_work_p16;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 2)) goto LAB_f000_0b17; }
 if (0x13 < local_c) {
  return 0xffff; }
LAB_f000_0b17:
 uVar1 = COMPO_work_p16;
 uVar4 = long_divide_unsigned(param_3,0);
 keep_result(COMPO_work_p18,0,uVar4,uVar1);
 return local_c;
/* ==== F0B46 F043:0716 bisect_COMPO_brightness_b */
uint near bisect_COMPO_brightness_b(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_COMPO_brightness_gain(param_1 + local_6 >> 1);
 delay_1000(2);
 while ((local_4 <= local_6 && (local_c < 0x14))) {
  uVar1 = local_4 + local_6 >> 1;
  set_COMPO_brightness_gain(uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&COMPO_work_p1A,0x40,param_3,(undefined *)(u16 *)&saved_WD_mm_p2);
  if ((COMPO_work_p1C == 0) && (COMPO_work_p1A < param_3)) {
   COMPO_work_p1A = param_3;
   COMPO_work_p1C = 0; }
  iVar2 = get_curve_pass();
  if (iVar2 == 0) {
   uVar4 = COMPO_work_p1C;
   uVar3 = long_divide_unsigned(param_3,0);
   *(uint *)(local_c * 4 + 0x1bb6) = uVar3;
   *(uint *)(local_c * 4 + 0x1bb8) = uVar4; }
  else {
   uVar4 = COMPO_work_p1C;
   uVar3 = long_divide_unsigned(param_3,0);
   *(uint *)((undefined *)&curve_brightness_2 + local_c * 4) = uVar3;
   *(uint *)((undefined *)&curve_brightness_2_p2 + local_c * 4) = uVar4; }
  local_c = local_c + 1;
  uVar4 = COMPO_work_p1C;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = COMPO_work_p1C;
   uVar3 = long_divide_unsigned(param_3,0);
   if ((uVar4 < target_average_p2) || ((uVar4 == target_average_p2 && (uVar3 <= target_average))))
   goto LAB_f000_0d39;
   local_4 = uVar1 + 1;
   uVar1 = COMPO_work_p1C;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = COMPO_work_p1C;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 2)) goto LAB_f000_0d39; }
 if (0x13 < local_c) {
  return 0xffff; }
LAB_f000_0d39:
 uVar1 = COMPO_work_p1C;
 uVar4 = long_divide_unsigned(param_3,0);
 keep_result(COMPO_work_p1E,0,uVar4,uVar1);
 return local_c;
/* ==== F0D68 F043:0938 lower_target_at_low_current */
undefined4 near lower_target_at_low_current(void)
 
 local_4 = target_peak_to_peak_p2;
 uVar1 = target_peak_to_peak;
 local_6 = target_peak_to_peak;
 uVar2 = get_CL();
 if ((uVar2 < 0x1e4) && ((local_4 != 0 || (0xc < uVar1)))) {
  local_6 = uVar1 - 0xc;
  local_4 = local_4 - (uint)(uVar1 < 0xc); }
 return C22(local_4,local_6);
/* ==== F0DBC F043:098C COMPO_gain_relay5 */
/* WARNING: Removing unreachable block (ram,0x000f0f04) */
int near COMPO_gain_relay5(uint param_1,uint param_2,int param_3,int param_4,uint param_5)
 
 local_6 = 0;
 set_BEI_gain_relays(5);
 uVar1 = get_COMPO_brightness();
 set_COMPO_brightness_gain(uVar1);
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_4 = param_1;
 set_gain(param_1);
 COMPO_gain_total = param_1;
 delay_1000(4);
 do {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  COMPO_gain_total = COMPO_gain_total + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   set_gain(local_4 - param_3);
   uVar1 = local_4 - param_3;
   goto LAB_f000_0f4e; }
  delay_10(5);
  set_gain(local_4);
  mean_peak_to_peak((uint *)&COMPO_work_p20,0x40,param_4,param_5,(undefined *)0x4fe);
  iVar2 = get_contrast();
  COMPO_work_p24 = iVar2 - param_3;
  if ((COMPO_work_p22 == 0) && (COMPO_work_p20 < param_5 >> 1)) {
   COMPO_work_p20 = 0;
   COMPO_work_p22 = 0; }
  else {
   long_divide_assign(); }
  iVar3 = get_curve_pass();
  iVar2 = COMPO_work_p22;
  if (iVar3 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = COMPO_work_p20;
   *(int *)(local_6 * 4 + 0x13b8) = iVar2; }
  else {
   *(uint *)((undefined *)&curve_contrast_2 + local_6 * 4) = COMPO_work_p20;
   *(int *)((undefined *)&curve_contrast_2_p2 + local_6 * 4) = iVar2; }
  local_6 = local_6 + 1;
  uVar4 = lower_target_at_low_current(); } while (C22(COMPO_work_p22,COMPO_work_p20) < uVar4);
 set_gain(COMPO_work_p24);
 uVar1 = COMPO_work_p24;
LAB_f000_0f4e:
 keep_result(uVar1,0,COMPO_work_p20,COMPO_work_p22);
 COMPO_gain_total = COMPO_gain_total - param_3;
 return local_6;
/* ==== F0F68 F043:0B38 COMPO_gain_relay1_3 */
int near COMPO_gain_relay1_3(uint param_1,uint param_2,int param_3,int param_4,uint param_5)
 
 local_6 = 0;
 COMPO_relay3 = '\0';
 set_BEI_gain_relays(1);
 uVar1 = get_COMPO_brightness();
 set_COMPO_brightness_gain(uVar1);
 local_4 = param_1;
 set_gain(param_1);
 COMPO_gain_total = param_1 + 0xc00;
 COMPO_keep_average();
 delay_1000(1);
 do {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  COMPO_gain_total = COMPO_gain_total + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   set_gain(local_4 - param_3);
   uVar1 = local_4 - param_3;
   goto LAB_f000_1124; }
  delay_10(5);
  if ((0x7ff < local_4) && (COMPO_relay3 == '\0')) {
   set_BEI_gain_relays(3);
   uVar1 = get_COMPO_brightness();
   set_COMPO_brightness_gain(uVar1);
   COMPO_relay3 = '\x01'; }
  set_gain(local_4);
  COMPO_keep_average();
  mean_peak_to_peak((uint *)&COMPO_work_p26,0x40,param_4,param_5,(undefined *)0x4fe);
  iVar2 = get_contrast();
  COMPO_work_p2A = iVar2 - param_3;
  if ((COMPO_work_p28 == 0) && (COMPO_work_p26 < param_5 >> 1)) {
   COMPO_work_p26 = 0;
   COMPO_work_p28 = 0; }
  else {
   long_divide_assign(); }
  iVar2 = get_curve_pass();
  uVar1 = COMPO_work_p28;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = COMPO_work_p26;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar1; }
  else {
   *(uint *)((undefined *)&curve_contrast_2 + local_6 * 4) = COMPO_work_p26;
   *(uint *)((undefined *)&curve_contrast_2_p2 + local_6 * 4) = uVar1; }
  local_6 = local_6 + 1; } while ((COMPO_work_p28 < target_peak_to_peak_p2) ||
     ((COMPO_work_p28 == target_peak_to_peak_p2 && (COMPO_work_p26 < target_peak_to_peak))));
 set_gain(COMPO_work_p2A);
 uVar1 = COMPO_work_p2A;
LAB_f000_1124:
 keep_result(uVar1,0,COMPO_work_p26,COMPO_work_p28);
 COMPO_gain_total = COMPO_gain_total - param_3;
 return local_6;
/* ==== F113E F043:0D0E get_COMPO_gain_total (no caller found) */
undefined2 get_COMPO_gain_total(void)
 return COMPO_gain_total;
/* ==== F114E F043:0D1E COMPO_contrast_search */
void COMPO_contrast_search(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_6 = 0;
 local_8 = 0xde0;
 local_4 = COMPO_gain_relay5(0,0xde0,0x40,0x200,0x20);
 if (local_4 != 0xffff) goto LAB_f000_1295;
 local_4 = COMPO_gain_relay1_3(0x200,0xf80,0x40,0x200,0x20);
 if (local_4 == 1) {
LAB_f000_11da:
  set_BEI_gain_relays(5);
  set_gain(0xdff);
  local_6 = 0;
  local_8 = 0xde0; }
 else {
  if (local_4 != 0xffff) {
LAB_f000_128a:
   local_6 = 0xe00;
   local_8 = 0x1d80;
   goto LAB_f000_1295; }
  local_6 = 0;
  local_8 = 0xde0;
  local_4 = COMPO_gain_relay5(0,0xde0,0x40,0x200,0x40);
  if (local_4 != 0xffff) goto LAB_f000_1295;
  local_4 = COMPO_gain_relay1_3(0x200,0xf80,0x40,0x200,0x40);
  if (local_4 == 1) goto LAB_f000_11da;
  if (local_4 != 0xffff) goto LAB_f000_128a;
  local_6 = 0xe00;
  local_8 = 0x1d80; }
 local_4 = (uint)(local_8 - local_6) / 0x40;
LAB_f000_1295:
 keep_contrast_curve(local_6,local_8,0x40,local_4,0);
 return;
/* ==== F12B2 F043:0E82 COMPO_keep_average */
undefined2 COMPO_keep_average(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 average_level((uint *)&COMPO_work_p2C,0x40,0x200,(undefined *)(u16 *)&saved_WD_mm_p2);
 if ((COMPO_work_p2E == 0) && (COMPO_work_p2C < 0x200)) {
  local_4 = 0; }
 else {
  iVar2 = 9;
  local_4 = COMPO_work_p2C;
  uVar3 = COMPO_work_p2E;
  do {
   uVar1 = uVar3 & 1;
   uVar3 = uVar3 >> 1;
   local_4 = (uint)(CONCAT12(uVar1 != 0,local_4) >> 1);
   iVar2 = iVar2 + -1; } while (iVar2 != 0); }
 if ((local_4 < 0x60) || (0xa0 < local_4)) {
  COMPO_brightness_100();
  return 0; }
 return 1;
/* ==== F1342 F043:0F12 COMPO_brightness_search */
void COMPO_brightness_search(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 uVar1 = get_CL();
 if (uVar1 < 0x703) {
  if (uVar1 < 0x2a6) {
   if (uVar1 < 0x1e3) {
    local_8 = 0xfff;
    local_a = 8; }
   else {
    local_8 = 0xc00;
    local_a = 6; } }
  else {
   local_8 = 0x800;
   local_a = 4; } }
 else {
  local_8 = 0x4c0;
  local_a = 2; }
 local_6 = 0x2c0;
 uVar1 = get_rx_5C_polarity();
 if (uVar1 == 2) {
  local_6 = ~local_8 & 0xfff;
  local_8 = 0xd3f; }
 saved_AFC = get_AFC();
 set_AFC(0xfff);
 local_e = bisect_COMPO_brightness(local_6,local_8,0x200);
 if (local_e == 0xffff) {
  local_e = step_COMPO_brightness(local_6,local_8,local_a,0x200); }
 set_AFC(saved_AFC);
 if (local_e == 0xffff) {
  local_e = (local_8 - local_6) / local_a; }
 keep_contrast_curve(local_6,local_8,local_a,local_e,1);
 return;
/* ==== F148C F043:105C COMPO_brightness_medium (no caller found) */
void COMPO_brightness_medium(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 uVar1 = get_CL();
 local_e = get_COMPO_brightness();
 uVar2 = get_rx_5C_polarity();
 if (uVar2 == 2) {
  local_e = ~local_e & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    local_6 = sub_min_0_c(local_e,0xc0);
    iVar3 = 0xc0; }
   else {
    local_6 = sub_min_0_c(local_e,0x80);
    iVar3 = 0x80; } }
  else {
   local_6 = sub_min_0_c(local_e,0x60);
   iVar3 = 0x60; } }
 else {
  local_6 = sub_min_0_c(local_e,0x40);
  iVar3 = 0x40; }
 uVar1 = add_max_FFF_b(local_e,iVar3);
 uVar2 = get_rx_5C_polarity();
 local_8 = uVar1;
 if (uVar2 == 2) {
  local_8 = ~local_6 & 0xfff;
  local_6 = ~uVar1 & 0xfff; }
 saved_AFC = get_AFC();
 set_AFC(0xfff);
 local_10 = step_COMPO_brightness(local_6,local_8,2,0x200);
 set_AFC(saved_AFC);
 if (local_10 == 0xffff) {
  local_10 = (local_8 - local_6) / 2; }
 keep_contrast_curve(local_6,local_8,2,local_10,3);
 return;
/* ==== F1602 F043:11D2 COMPO_brightness_fine */
void COMPO_brightness_fine(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x78);
 set_scan_pattern(0xba);
 uVar1 = get_CL();
 local_e = get_COMPO_brightness();
 uVar2 = get_rx_5C_polarity();
 if (uVar2 == 2) {
  local_e = ~local_e & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    local_6 = sub_min_0_c(local_e,0x80);
    iVar3 = 0x80; }
   else {
    local_6 = sub_min_0_c(local_e,0x50);
    iVar3 = 0x50; }
   local_8 = add_max_FFF_b(local_e,iVar3);
   local_a = 2;
   goto LAB_f000_16fe; }
  local_6 = sub_min_0_c(local_e,0x30);
  iVar3 = 0x30; }
 else {
  local_6 = sub_min_0_c(local_e,0x20);
  iVar3 = 0x20; }
 local_8 = add_max_FFF_b(local_e,iVar3);
 local_a = 1;
LAB_f000_16fe:
 uVar1 = get_rx_5C_polarity();
 if (uVar1 == 2) {
  uVar1 = ~local_6;
  local_6 = ~local_8 & 0xfff;
  local_8 = uVar1 & 0xfff; }
 local_10 = bisect_COMPO_brightness_b(local_6,local_8,0x200);
 if (local_10 == 0xffff) {
  local_10 = step_COMPO_brightness_b(local_6,local_8,local_a,0x200); }
 if (local_10 == 0xffff) {
  local_10 = (local_8 - local_6) / local_a; }
 keep_contrast_curve(local_6,local_8,local_a,local_10,3);
 return;
/* ==== F1790 F043:1360 COMPO_brightness_100 */
void COMPO_brightness_100(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_c = get_COMPO_brightness();
 uVar1 = get_rx_5C_polarity();
 if (uVar1 == 2) {
  local_c = ~local_c & 0xfff; }
 local_4 = sub_min_0_c(local_c,0x100);
 uVar1 = add_max_FFF_b(local_c,0x100);
 uVar2 = get_rx_5C_polarity();
 local_6 = uVar1;
 if (uVar2 == 2) {
  local_6 = ~local_4 & 0xfff;
  local_4 = ~uVar1 & 0xfff; }
 uVar1 = bisect_COMPO_brightness_b(local_4,local_6,0x200);
 if (uVar1 == 0xf) {
  step_COMPO_brightness_b(local_4,local_6,2,0x200); }
 return;
/* ==== F186C F043:143C COMPO_start_gain */
void COMPO_start_gain(void)
 
 scan_auto_DC();
 set_brightness_by_signal(0x800);
 uVar1 = get_CL();
 if (uVar1 < 0x2a6) {
  set_BEI_gain_relays(5);
  uVar1 = 0x800; }
 else {
  uVar1 = get_CL();
  if (uVar1 < 0x4c5) {
   set_BEI_gain_relays(1);
   uVar1 = 0x200; }
  else {
   set_BEI_gain_relays(1);
   uVar1 = 0x400; } }
 set_gain(uVar1);
 delay_1000(1);
 return;
/* ==== F18D8 F043:14A8 acb_mode3_4 */
void acb_mode3_4(void)
 
 COMPO_start_gain();
 set_contrast_method(0);
 set_curve_pass(0);
 COMPO_brightness_search();
 COMPO_contrast_search();
 set_curve_pass(1);
 COMPO_brightness_fine();
 slow_scan_gain_relay();
 uVar1 = get_COMPO_brightness();
 set_COMPO_brightness_gain(uVar1);
 send_contrast_brightness();
 send_COMPO_brightness();
 send_BEI_gain();
 return;
/* ==== F192E F043:14FE step_contrast_down */
undefined2 __cdecl16near
step_contrast_down(uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6)
 
 local_4 = param_1;
 set_contrast_PMT(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  set_contrast_PMT(local_4);
  if (param_2 < local_4) break;
  average_level((uint *)&COMPO_work_p32,0x40,param_4,(undefined *)0x4fe);
  iVar1 = get_contrast();
  COMPO_work_p36 = iVar1 - param_3;
  if ((COMPO_work_p34 <= param_6) && ((COMPO_work_p34 != param_6 || (COMPO_work_p32 <= param_5)))) {
   set_contrast_PMT(COMPO_work_p36);
   local_5 = 1;
   uVar2 = xo_AH;
LAB_f000_19e1:
   return C11(uVar2,local_5); } }
 local_5 = 0;
 set_contrast_PMT(local_4 - param_3);
 uVar2 = xo_AH_00;
 goto LAB_f000_19e1;
/* ==== F19EC F043:15BC quick_contrast_AC_old (no caller found) */
void near quick_contrast_AC_old(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = step_contrast_to_peak(0x180,0xfff,0x40,0x200);
 if (iVar1 == -1) {
  uVar2 = get_signal();
  if ((uVar2 != 0) && (uVar2 = get_signal(), uVar2 < 7)) {
   return; }
  quick_contrast_DC(); }
 return;
/* ==== F1A50 F043:1620 quick_contrast_average */
void quick_contrast_average(void)
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 step_contrast_down(0x180,0xfff,0x40,0x200,0xa800,1);
 return;
/* ==== F1A9E F192:017E quick_COMPO */
void quick_COMPO(void)
 scan_auto_DC();
 COMPO_start_gain();
 COMPO_brightness_search();
 return;
/* ==== F1ABA F192:019A fine_COMPO */
void fine_COMPO(void)
 
 scan_auto_AC();
 COMPO_contrast_search();
 scan_auto_DC();
 COMPO_brightness_fine();
 slow_scan_gain_relay();
 uVar1 = get_COMPO_brightness();
 set_COMPO_brightness_gain(uVar1);
 send_contrast_brightness();
 send_COMPO_brightness();
 send_BEI_gain();
 return;
/* ==== F1AFC F192:01DC quick_contrast_brightness_old (no caller found) */
void quick_contrast_brightness_old(void)
 scan_auto_DC();
 set_brightness(0);
 quick_contrast_average();
 set_brightness(0x400);
 return;
/* ==== F1B26 F192:0206 quick_contrast_if_needed */
void quick_contrast_if_needed(void)
 
 iVar1 = acb_already_good();
 if (iVar1 == 0) {
  quick_contrast_DC(); }
 return;
/* ==== F1B40 F1B4:0000 auto_focus_BEI_a */
void auto_focus_BEI_a(void)
 
 save_magnification();
 uVar3 = OL_change();
 if (uVar3 < 6) {
  if (uVar3 < 4) {
   if (uVar3 < 2) {
    if (uVar3 == 0) {
     iVar7 = mag_changed();
     if (((iVar7 != 1) && (iVar7 = CL_changed(), iVar7 != 1)) &&
      (cVar5 = get_afd_level(), cVar5 != '\x03')) goto LAB_f000_1b99; }
    else {
     iVar7 = mag_changed();
     if ((iVar7 != 1) && (iVar7 = CL_changed(), iVar7 != 1)) {
LAB_f000_1b99:
      uVar3 = 3;
      goto LAB_f000_1bc5; } } }
   uVar3 = 2; }
  else {
   uVar3 = 1; } }
 else {
  uVar3 = 0; }
LAB_f000_1bc5:
 iVar7 = -0x1585;
 set_afd_level((char)uVar3);
 WD_changed_mm();
 cVar6 = SCARRY2((int)(auStackY_96 + 0x80),4);
 cVar5 = (int)(auStackY_96 + 0x84) < 0;
 fp_store_f_local(iVar7,uVar3);
 fp_compare_f(-0x6666,0x3e99,iVar7,uVar3);
 if (cVar6 == cVar5) {
  set_afd_level(0); }
 uVar3 = min_swing_for_focus();
 uVar4 = swing_now();
 if (uVar4 < uVar3) {
  set_afd_level(0); }
 iVar7 = kV_changed();
 if (iVar7 != 0) {
  set_afd_level(0); }
 uVar3 = zsensor_minus_EOS_distance();
 if (uVar3 < 6) {
  if (uVar3 == 0xffff) {
   uVar1 = 0xff;
   goto LAB_f000_1c47; } }
 else {
  uVar1 = 0;
LAB_f000_1c47:
  set_afd_level(uVar1); }
 bVar2 = get_afd_level();
 set_focus_method((uint)bVar2);
 scan_auto_AC();
 cVar5 = get_afd_level();
 if (cVar5 == '\0') {
LAB_f000_1ca5:
  afd_full_by_mag(); }
 else {
  cVar5 = get_afd_level();
  if (cVar5 != '\x01') {
   cVar5 = get_afd_level();
   if (cVar5 == '\x02') {
    afd_medium();
    goto LAB_f000_1caf; }
   cVar5 = get_afd_level();
   if (cVar5 == '\x03') {
    afd_fine();
    goto LAB_f000_1caf; }
   cVar5 = get_afd_level();
   if (cVar5 != -1) goto LAB_f000_1ca5;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_f000_1caf:
 send_AFC();
 save_OL_last_focus();
 save_CL_last_focus();
 save_kV_last_focus();
 save_mag_last_focus();
 return;
/* ==== F1CCE F1CC:000E auto_focus_BEI_b */
void auto_focus_BEI_b(void)
 
 save_magnification();
 uVar3 = OL_change();
 if (uVar3 < 6) {
  if (uVar3 < 4) {
   if (uVar3 < 2) {
    if (uVar3 == 0) {
     iVar7 = mag_changed();
     if (((iVar7 != 1) && (iVar7 = CL_changed(), iVar7 != 1)) &&
      (cVar5 = get_afd_level(), cVar5 != '\x03')) goto LAB_f000_1d27; }
    else {
     iVar7 = mag_changed();
     if ((iVar7 != 1) && (iVar7 = CL_changed(), iVar7 != 1)) {
LAB_f000_1d27:
      uVar3 = 3;
      goto LAB_f000_1d53; } } }
   uVar3 = 2; }
  else {
   uVar3 = 1; } }
 else {
  uVar3 = 0; }
LAB_f000_1d53:
 iVar7 = -0x1585;
 set_afd_level((char)uVar3);
 WD_changed_mm();
 cVar6 = SCARRY2((int)(auStackY_96 + 0x80),4);
 cVar5 = (int)(auStackY_96 + 0x84) < 0;
 fp_store_f_local(iVar7,uVar3);
 fp_compare_f(-0x6666,0x3e99,iVar7,uVar3);
 if (cVar6 == cVar5) {
  set_afd_level(0); }
 uVar3 = min_swing_for_focus();
 uVar4 = swing_now();
 if (uVar4 < uVar3) {
  set_afd_level(0); }
 iVar7 = kV_changed();
 if (iVar7 != 0) {
  set_afd_level(0); }
 uVar3 = zsensor_minus_EOS_distance();
 if (uVar3 < 6) {
  if (uVar3 == 0xffff) {
   uVar1 = 0xff;
   goto LAB_f000_1dd5; } }
 else {
  uVar1 = 0;
LAB_f000_1dd5:
  set_afd_level(uVar1); }
 bVar2 = get_afd_level();
 set_focus_method((uint)bVar2);
 scan_auto_AC();
 cVar5 = get_afd_level();
 if (cVar5 == '\0') {
LAB_f000_1e33:
  afd_full_by_mag(); }
 else {
  cVar5 = get_afd_level();
  if (cVar5 != '\x01') {
   cVar5 = get_afd_level();
   if (cVar5 == '\x02') {
    afd_medium();
    goto LAB_f000_1e3d; }
   cVar5 = get_afd_level();
   if (cVar5 == '\x03') {
    afd_fine();
    goto LAB_f000_1e3d; }
   cVar5 = get_afd_level();
   if (cVar5 != -1) goto LAB_f000_1e33;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_f000_1e3d:
 send_AFC();
 save_OL_last_focus();
 save_CL_last_focus();
 save_kV_last_focus();
 save_mag_last_focus();
 return;
/* ==== F1E5C F1CC:019C set_flag_unused_d (no caller found) */
void set_flag_unused_d(void)
 flag_unused_d = 1;
 return;
/* ==== F1E6E F1CC:01AE clear_flag_unused_d (no caller found) */
void clear_flag_unused_d(void)
 flag_unused_d = 0;
 return;
/* ==== F1E80 F1CC:01C0 get_flag_unused_d (no caller found) */
undefined1 get_flag_unused_d(void)
 return flag_unused_d;
/* ==== F1E90 F1CC:01D0 install_line_interrupt (no caller found) */
byte install_line_interrupt(void)
 
 vec_FC_off = 0x72;
 vec_FC_seg = 0xe060;
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xef);
 return bVar1 & 0xef;
/* ==== F1EBC F1CC:01FC mask_line_interrupt (no caller found) */
byte mask_line_interrupt(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 0x10);
 return bVar1 | 0x10;
/* ==== F1EDF F1E5:008F start_line_mode */
undefined2 near start_line_mode(void)
 out(4,9);
 return 9;
/* ==== F1EF0 F1E5:00A0 start_line_mode_b (no caller found) */
undefined2 near start_line_mode_b(void)
 out(4,0xd);
 return 0xd;
/* ==== F1F01 F1E5:00B1 read_sample_count (no caller found) */
void read_sample_count(void)
 sample_count_copy = in(2);
 return;
/* ==== F1F12 F1E5:00C2 reset_line_scan */
void reset_line_scan(void)
 line_test_value = 0xff;
 line_read = 0;
 line_number = 0;
 line_block = 0;
 line_block_limit = 1;
 return;
/* ==== F1F3B F1E5:00EB set_line_scan_clock */
void set_line_scan_clock(void)
 
 line_mains = get_rx_57_mains();
 uVar2 = get_line_scan_speed();
 line_speed = uVar2 & 0xff;
 start_line_mode();
 if (line_mains == 2) {
  if (line_speed == 0) {
   uVar1 = 0x11; }
  else {
   if (line_speed != 1) {
    return; }
   uVar1 = 0x88; } }
 else {
  if (line_mains != 4) {
   return; }
  if (line_speed == 0) {
   uVar1 = 0xe; }
  else {
   if (line_speed != 1) {
    return; }
   uVar1 = 0x70; } }
 set_sample_clock(0,uVar1);
 return;
/* ==== F1FA4 F1E5:0154 line_scan_block */
void line_scan_block(void)
 
 set_line_scan_clock();
 uVar1 = get_line_scan_speed();
 line_count_wanted = uVar1 >> 8;
 iVar2 = in(2);
 line_samples_ready = iVar2 * 2 + 0x8000;
 if ((uint)(line_block_limit * 0x10) <= line_samples_ready) {
  for (line_message_index = 3; line_message_index < 0x13; line_message_index = line_message_index + 1) {
   line_sample = *(char *)(line_read + -0x8000);
   ((u8 *)&line_message)[line_message_index] = -1 - line_sample;
   line_read = line_read + 1; }
  line_message = 0x6b;
  line_message_p1 = (u8)line_number;
  line_message_p2 = (u8)line_block;
  send_state = -1;
  while (send_state != '\0') {
   uVar3 = queue_message(0x13,&line_message);
   send_state = (char)uVar3; }
  line_block_limit = line_block_limit + 1;
  line_block = line_block + 1; }
 if (line_block == 0x28) {
  line_number = line_number + 1;
  line_block = 0;
  line_block_limit = 1;
  line_read = 0;
  do {
   iVar2 = in(2); } while (0x400f < iVar2); }
 if (line_count_wanted == 0) {
  line_number = 0;
  return; }
 if (line_count_wanted == line_number) {
  send_state = -1;
  while (send_state != '\0') {
   send_state = send_1_word(2); }
  st_59_line_scan = 2;
  reset_line_scan(); }
 return;
/* ==== F20CA F1E5:027A send_line_test_pattern (no caller found) */
void send_line_test_pattern(void)
 
 for (local_6 = 3; local_6 < 0x13; local_6 = local_6 + 1) {
  ((u8 *)&line_message)[local_6] = line_test_value; }
 line_message = 0x6b;
 line_message_p1 = (u8)line_number;
 line_message_p2 = (u8)line_block;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = queue_message(0x13,&line_message);
  local_3 = (char)uVar1; }
 line_block = line_block + 1;
 if (line_block == 0x28) {
  line_number = line_number + 1;
  line_block = 0;
  line_test_value = line_test_value + -10; }
 if (line_number == 0x10) {
  local_3 = -1;
  while (local_3 != '\0') {
   local_3 = send_1_word(2); }
  st_59_line_scan = 2;
  reset_line_scan(); }
 return;
/* ==== F2186 F217:0016 zsensor_average */
void near zsensor_average(uint *param_1)
 
 local_8 = 0;
 set_sample_clock(0,0x28);
 select_zsensor_input();
 set_scan_pattern(0);
 delay_10(5);
 clear_sampling_done();
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 for (local_a = 0; (int)local_a < 0x100; local_a = local_a + 1) {
  local_8 = local_8 + *(byte *)((local_a & 0xff) + 0x8000); }
 local_8 = local_8 >> 8;
 fp_ulong_to_double();
 fp_sub_mem_d();
 fp_mul_mem_d();
 fp_sub_d();
 fp_double_to_float();
 working_distance_fp = local_8;
 working_distance_fp_p2 = local_8;
 *param_1 = local_8;
 ((uint *)param_1)[1] = local_8;
 return;
/* ==== F2272 F217:0102 zsensor_result_mm */
ulong near zsensor_result_mm(void)
 
 uVar2 = working_distance_fp_p2;
 iVar1 = working_distance_fp;
 cVar4 = '\0';
 cVar3 = '\0';
 fp_compare_f(0,0x40a0,working_distance_fp,working_distance_fp_p2);
 if (cVar4 == cVar3) {
  fp_compare_f(0,0x4248,iVar1,uVar2); }
 uVar5 = fp_to_int();
 return uVar5;
/* ==== F22EC F217:017C clear_z_bins */
void near clear_z_bins(void)
 z_bin_counts = 0;
 z_bin_counts_p2 = 0;
 z_bin_counts_p4 = 0;
 z_bin_counts_p6 = 0;
 z_bin_counts_p8 = 0;
 return;
/* ==== F2316 F217:01A6 store_z_bin */
void near store_z_bin(undefined2 *param_1,undefined2 param_2,int param_3,undefined1 param_4)
 
 if (param_3 - 0x12U < 5) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)((param_3 - 0x12U) * 2 + 0x1c9)) {
  case 0xf2343:
   *(u8 *)(z_bin_counts + 0x4f94) = (u8)param_3;
   *(u8 *)(z_bin_counts + 0x4fa8) = param_4;
   z_bin_counts = z_bin_counts + 1;
   z_bins_pF6 = z_bin_counts;
   break;
  case 0xf2366:
   *(u8 *)(z_bin_counts_p2 + 0x4f18) = (u8)param_3;
   ((undefined *)&z_bins_p52)[z_bin_counts_p2] = param_4;
   z_bin_counts_p2 = z_bin_counts_p2 + 1;
   z_bins_p7A = z_bin_counts_p2;
   break;
  case 0xf2388:
   *(u8 *)(z_bin_counts_p4 + 0x4eda) = (u8)param_3;
   ((u8 *)&z_bins_p14)[z_bin_counts_p4] = param_4;
   z_bin_counts_p4 = z_bin_counts_p4 + 1;
   z_bins_p3C = z_bin_counts_p4;
   break;
  case 0xf23aa:
   *(u8 *)(z_bin_counts_p6 + 0x4f56) = (u8)param_3;
   *(u8 *)(z_bin_counts_p6 + 0x4f6a) = param_4;
   z_bin_counts_p6 = z_bin_counts_p6 + 1;
   z_bins_pB8 = z_bin_counts_p6;
   break;
  case 0xf23cc:
   *(u8 *)(z_bin_counts_p8 + 0x4fd2) = (u8)param_3;
   *(u8 *)(z_bin_counts_p8 + 0x4fe6) = param_4;
   z_bin_counts_p8 = z_bin_counts_p8 + 1;
   z_bins_p134 = z_bin_counts_p8; } }
 *param_1 = local_8;
 param_1[1] = uStack_6;
 param_1[2] = uStack_4;
 return;
/* ==== F2404 F217:0294 offset_for_distance */
int near offset_for_distance(undefined2 *param_1,undefined2 param_2,int param_3)
 
 local_8 = 0;
 local_e = (uint)(byte)local_e;
 for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
  for (local_6 = 0; local_6 < (int)((u16 *)&z_bins_p3C)[local_4 * 0x1f];
    local_6 = local_6 + 1) {
   out(0x12,((u8 *)&z_bins_p14)[local_4 * 0x3e + local_6]);
   delay_100(1);
   puVar2 = (uint *)C22(0x40,local_24);
   zsensor_average(puVar2);
   working_distance_mm((u16 *)C22(unaff_SS,auStackY_132 + 0x82),(uint *)puVar2);
   uVar1 = fp_to_int();
   local_a = (int)uVar1;
   if ((int)uVar1 == param_3) {
    local_e = C11(1,(byte)local_e);
    auStack_20[local_8] = ((u8 *)&z_bins_p14)[local_4 * 0x3e + local_6];
    local_8 = local_8 + 1; } }
  if (local_e._1_1_ == '\x01') break; }
 if (1 < local_8) {
  local_8 = local_8 / 2; }
 local_10 = C11(0x99,auStack_20[local_8]);
 local_e = C11(local_e._1_1_,*(u8 *)(local_4 * 0x3e + local_6 + 0x4eda));
 *param_1 = local_10;
 param_1[1] = local_e;
 param_1[2] = uStack_c;
 return local_8;
/* ==== F24F4 F217:0384 svc_1E14_z_table */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void svc_1E14_z_table(void)
 
 local_6 = 0;
 local_8 = 0;
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x14,4); }
 out(0x10,0x99);
 select_zsensor_input();
 for (local_4 = 100; local_4 < 0xb4; local_4 = local_4 + 1) {
  out(0x12,(u8)local_4);
  delay_100(1);
  puVar2 = (uint *)C22(0x40,local_14);
  zsensor_average(puVar2);
  working_distance_mm((u16 *)C22(unaff_SS,auStackY_12c + 0x82),(uint *)puVar2);
  uVar1 = fp_to_int();
  local_6 = (int)uVar1;
  store_z_bin(local_1a,0x40,local_6,(char)local_4); }
 out(0x12,z_bins_p14);
 out(0x10,0x99);
 _m54cb = C11(0x99,z_bins_p14);
 store_zsensor_offset(z_bins_p14);
 store_zsensor_gain((char)((uint3)_m54cb >> 8));
 zsensor_average((uint *)C22(0x40,local_1e));
 uVar1 = zsensor_result_mm();
 z_result = (byte)uVar1;
 local_c = (uint)z_result_p1;
 _local_a = C11(1,z_result_p2);
 local_e = (uint)z_result;
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x85,(char)local_c); }
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x85,(char)_local_a); }
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x87,(char)local_e); }
 clear_z_bins();
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x14,2); }
 return;
/* ==== F266A F217:04FA svc_1E14_z_check */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void svc_1E14_z_check(void)
 
 puVar1 = (u16 *)0xf217;
 local_c = 0;
 local_e = 0x30;
 local_11 = -1;
 while (local_11 != '\0') {
  puVar1 = (u16 *)0xf9a2;
  local_11 = send_2_words(0x14,4); }
 out(0x10,0x99);
 out(0x12,z_result_p1);
 zsensor_average((uint *)C22(0x40,local_1c));
 zsensor_average((uint *)C22(0x40,local_1c));
 delay_100(1);
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_12e + 0x82),puVar1);
 uVar2 = fp_to_int();
 local_10 = (int)uVar2;
 if (local_10 != 0x30) {
  for (local_a = 0; local_a < 3; local_a = local_a + 1) {
   offset_for_distance((u16 *)&local_18,0x40,local_e);
   if (local_15 != '\0') {
    out(0x12,local_18);
    out(0x10,local_17);
    _m54ce = C11(local_17,local_18);
    store_zsensor_offset(local_18);
    store_zsensor_gain((char)((uint3)_m54ce >> 8));
    delay_100(1);
    zsensor_average((uint *)C22(0x40,local_20));
    uVar2 = zsensor_result_mm();
    z_result_p3 = (byte)uVar2;
    local_6 = (uint)z_result_p4;
    _local_4 = C11(1,z_result_p5);
    local_8 = (uint)z_result_p3;
    local_11 = -1;
    while (local_11 != '\0') {
     local_11 = send_2_words(0x85,(char)local_6); }
    local_11 = -1;
    while (local_11 != '\0') {
     local_11 = send_2_words(0x85,(char)_local_4); }
    local_11 = -1;
    while (local_11 != '\0') {
     local_11 = send_2_words(0x87,(char)local_8); }
    break; }
   if (local_a == 0) {
    local_e = 0x31; }
   else if (local_a == 1) {
    local_e = 0x2f; } } }
 local_11 = -1;
 while (local_11 != '\0') {
  local_11 = send_2_words(0x14,2); }
 return;
/* ==== F2818 F217:06A8 start_video_calibration */
void near start_video_calibration(void)
 
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  iVar2 = auto_allowed();
  if (iVar2 == 1) {
   select_video_input();
   set_scan_mode_hw(0);
   io_board_write(0xf3,0x88,'\0',0);
   io_board_write(0xf3,0x84,'\0',0x20);
   delay_100(1); } }
 return;
/* ==== F2872 F217:0702 end_video_calibration */
void near end_video_calibration(void)
 
 release_io_bus();
 local_3 = -1;
 while (local_3 != '\0') {
  bVar1 = get_scan_mode_number();
  local_3 = send_1_word(bVar1 & 0xf); }
 return;
/* ==== F28AE F217:073E video_average_once */
void near video_average_once(void)
 
 local_6 = 0;
 local_4 = 0;
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 delay_10(5);
 clear_sampling_done();
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 for (local_8 = 0; (int)local_8 < 0x100; local_8 = local_8 + 1) {
  uVar2 = (uint)*(byte *)((local_8 & 0xff) + 0x8000);
  bVar3 = CARRY2(local_6,uVar2);
  local_6 = local_6 + uVar2;
  local_4 = local_4 + (uint)bVar3; }
 if ((local_4 != 0) || (0xff < local_6)) {
  iVar1 = 8;
  do {
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 return;
/* ==== F2970 F217:0800 svc_1E13_video_offset */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void svc_1E13_video_offset(void)
 
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x13,4); }
 start_video_calibration();
 out(0x10,0x80);
 for (local_4 = 100; local_4 < 200; local_4 = local_4 + 1) {
  out(0x12,(u8)local_4);
  iVar4 = video_average_once();
  set_video_zero(iVar4);
  if (iVar4 == 0x80) break; }
 out(0x12,(u8)local_4);
 out(0x10,0x80);
 _m54d1 = C11(0x80,(u8)local_4);
 video_result = video_average_once();
 store_video_gain((char)((uint3)_m54d1 >> 8));
 store_video_offset((char)_m54d1);
 uVar1 = video_result;
 uVar2 = video_result_p1;
 uVar3 = video_result_p2;
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x86,uVar3); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x86,uVar2); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x87,uVar1); }
 end_video_calibration();
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x13,2); }
 return;
/* ==== F2AA2 F217:0932 send_8901_OL_fine */
undefined2 near send_8901_OL_fine(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_OL_fine();
  uVar1 = send_2_words(1,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== F2AD4 F217:0964 OL_sweep_C0 */
void near OL_sweep_C0(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_8 = 2;
 iVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(iVar1 - 0xc0);
 uVar3 = clamp_OL_666_FFF(iVar1 + 0xc0);
 local_a = 0x200;
 set_OL_fine(0x800);
 set_OL(0);
 delay_1000(0xf);
 uVar4 = clamp_OL_666_FFF(uVar2);
 set_OL(uVar4);
 delay_1000(0xf);
 uVar6 = 0x40;
 uVar5 = 0x484c;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_all(uVar2,uVar3,local_8,local_a,uVar5,uVar6);
 send_focus_debug();
 return;
/* ==== F2BC6 F217:0A56 OL_sweep_20 (no caller found) */
void near OL_sweep_20(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_8 = 1;
 iVar1 = get_OL();
 uVar2 = clamp_OL_666_FFF(iVar1 - 0x20);
 uVar3 = clamp_OL_666_FFF(iVar1 + 0x20);
 local_a = 0x200;
 set_OL_fine(0x800);
 set_OL(0);
 delay_1000(0xf);
 uVar4 = clamp_OL_666_FFF(uVar2);
 set_OL(uVar4);
 delay_1000(0xf);
 uVar6 = 0x40;
 uVar5 = 0x484c;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_all(uVar2,uVar3,local_8,local_a,uVar5,uVar6);
 send_focus_debug();
 return;
/* ==== F2CB8 F217:0B48 svc_1E12_OL_WD */
void svc_1E12_OL_WD(void)
 
 cmd_5201_acb();
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  iVar2 = auto_allowed();
  if (iVar2 == 1) {
   send_started(0x5304);
   OL_sweep_C0(); } }
 release_io_bus();
 send_OL();
 send_8901_OL_fine();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== F2D1A F2D1:000A send_bias_coarse */
void near send_bias_coarse(uint param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)param_1);
  bias_coarse_now = param_1; }
 return;
/* ==== F2D52 F2D1:0042 send_bias_fine */
void near send_bias_fine(uint param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)param_1);
  bias_fine_now = param_1; }
 return;
/* ==== F2D8A F2D1:007A send_1E10_started */
void near send_1E10_started(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x10,4,(u8)param_1,0); }
 return;
/* ==== F2DC0 F2D1:00B0 send_1E10_finished */
void near send_1E10_finished(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x10,2,(u8)param_1,0); }
 return;
/* ==== F2DF6 F2D1:00E6 send_1E11_stopped */
undefined2 near send_1E11_stopped(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_2_words(0x11,4);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== F2E26 F2D1:0116 get_load_current_seen */
undefined2 near get_load_current_seen(void)
 return load_current_seen;
/* ==== F2E36 F2D1:0126 get_load_current_target */
undefined2 near get_load_current_target(void)
 return load_current_target;
/* ==== F2E46 F2D1:0136 bias_to_maximum */
void near bias_to_maximum(void)
 
 send_bias_coarse(0xff);
 send_bias_fine(0xff);
 local_4 = 0x800;
 do {
  bVar1 = local_4 != 0;
  local_4 = local_4 + -1; } while (bVar1);
 receive_message(0x4050d4);
 return;
/* ==== F2E80 F2D1:0170 load_current_reached */
undefined2 near load_current_reached(void)
 
 uVar1 = get_load_current_target();
 uVar2 = get_load_current_seen();
 if (uVar2 < uVar1) {
  return 0; }
 return 1;
/* ==== F2EA0 F2D1:0190 set_kV_and_wait_4702 */
void near set_kV_and_wait_4702(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((u8)param_1); }
 start_timeout(0xfa,0xe060,0xfa);
 do {
  receive_message(0x4050d4);
  if (bias_message_p40 == 0x4702) break;
  iVar2 = timeout_running(); } while (iVar2 != 0);
 stop_timeout();
 delay_1000(7);
 cVar1 = get_1E07_running();
 if (cVar1 != '\0') {
  start_timer0_reports(4,0xe060); }
 local_6 = 0x800;
 while (local_6 != 0) {
  receive_message(0x4050d4);
  local_6 = local_6 + -1; }
 return;
/* ==== F2F4C F2D1:023C send_bias_result */
void near send_bias_result(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(2); }
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(1,(u8)param_1,(char)bias_coarse_now,(char)bias_fine_now); }
 return;
/* ==== F2F9C F2D1:028C bias_start_values */
undefined4 near bias_start_values(int param_1)
 
 bVar4 = &uStack0000 == (u8 *)0x8;
 piVar3 = (int *)0x2ac;
 iVar2 = 0xb;
 do {
  if (iVar2 == 0) break;
  iVar2 = iVar2 + -1;
  piVar1 = piVar3;
  piVar3 = piVar3 + 1;
  bVar4 = param_1 == *piVar1; } while (!bVar4);
 if (bVar4) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)piVar3[10]) {
  case 0xf2fe8:
   local_6 = 0xff;
   break;
  case 0xf2fef:
   local_6 = 0xb4;
   break;
  case 0xf2ff6:
   local_6 = 0xa0;
   break;
  case 0xf2ffd:
   local_6 = 0x8c;
   break;
  case 0xf3004:
   local_6 = 100;
   break;
  case 0xf300b:
   local_6 = 0x50;
   break;
  case 0xf3012:
   local_6 = 0x3c;
   local_4 = 0xfa;
   goto LAB_f000_3028;
  case 0xf301e:
   local_6 = 0x1e; }
  local_4 = 200; }
LAB_f000_3028:
 local_7 = -1;
 while (local_7 != '\0') {
  local_7 = send_4_words(1,(char)param_1,(char)local_6,(char)local_4); }
 bias_coarse_now = local_6;
 bias_fine_now = local_4;
 return C22(local_4,local_6);
/* ==== F306C F2D1:035C bias_coarse_search */
uint near bias_coarse_search(uint param_1,uint param_2)
 
 uVar2 = 0;
 bias_coarse_now = param_1;
 fp_load_int();
 fp_mul_mem_d();
 uVar1 = fp_double_to_ulong();
 load_current_target = (int)uVar1;
 load_current_seen = 0;
 for (; param_2 <= param_1; param_1 = param_1 - 1) {
  send_bias_coarse(param_1);
  param_1 = 0x40;
  uVar2 = 0x50;
  receive_message(0x4050d4);
  while ((bias_message_p40 >> 8 != 0x62 && ((param_1 | 0x8200) != bias_message_p40))) {
   iVar3 = 0x40;
   param_1 = 0x50d4;
   uVar2 = 0xf9;
   receive_message(0x4050d4);
   if (iVar3 == 0) break;
   if (bias_message_p40 == 0x1e11) goto LAB_f000_30e0; }
  if (bias_message_p40 >> 8 == 0x62) {
LAB_f000_310d:
   load_current_seen = bias_message_p40 & 0xff;
   if (load_current_target - 6U <= load_current_seen) {
    uVar2 = 1;
    break; } }
  else if ((param_1 | 0x8200) == bias_message_p40) {
   for (iVar3 = 0x100; (bias_message_p40 >> 8 != 0x62 && (iVar3 != 0)); iVar3 = iVar3 + -1) {
    iVar3 = 0x40;
    param_1 = 0x50d4;
    uVar2 = 0xf9;
    receive_message(0x4050d4);
    if (bias_message_p40 == 0x1e11) goto LAB_f000_30e0; }
   if (bias_message_p40 >> 8 == 0x62) goto LAB_f000_310d; }
  if ((load_current_target - load_current_seen < 0x29) || (param_1 < 5)) {
   if ((0x14 < load_current_target - load_current_seen) && (3 < param_1)) {
    param_1 = param_1 - 1; } }
  else {
   param_1 = param_1 - 2; }
  if (bias_coarse_now == 0) break; }
LAB_f000_31af:
 bias_coarse_now = param_1;
 return C11((char)(param_1 >> 8),uVar2);
LAB_f000_30e0:
 send_1E11_stopped();
 uVar2 = 0xff;
 goto LAB_f000_31af;
/* ==== F31BE F2D1:04AE bias_fine_search */
uint near bias_fine_search(uint param_1,uint param_2)
 
 uVar2 = 0;
 bias_fine_now = param_1;
 fp_load_int();
 fp_mul_mem_d();
 uVar1 = fp_double_to_ulong();
 load_current_target = (uint)uVar1;
 load_current_seen = 0;
 for (; param_2 <= param_1; param_1 = param_1 - 1) {
  send_bias_fine(param_1);
  param_1 = 0x40;
  uVar2 = 0x50;
  receive_message(0x4050d4);
  while ((bias_message_p40 >> 8 != 0x62 && ((param_1 | 0x8300) != bias_message_p40))) {
   iVar3 = 0x40;
   param_1 = 0x50d4;
   uVar2 = 0xf9;
   receive_message(0x4050d4);
   if (iVar3 == 0) break;
   if (bias_message_p40 == 0x1e11) goto LAB_f000_3232; }
  if (bias_message_p40 >> 8 == 0x62) {
LAB_f000_325f:
   load_current_seen = bias_message_p40 & 0xff;
   if (load_current_target <= load_current_seen) {
    uVar2 = 1;
    break; } }
  else if ((param_1 | 0x8300) == bias_message_p40) {
   for (iVar3 = 0x100; (bias_message_p40 >> 8 != 0x62 && (iVar3 != 0)); iVar3 = iVar3 + -1) {
    iVar3 = 0x40;
    param_1 = 0x50d4;
    uVar2 = 0xf9;
    receive_message(0x4050d4);
    if (bias_message_p40 == 0x1e11) goto LAB_f000_3232; }
   if (bias_message_p40 >> 8 == 0x62) goto LAB_f000_325f; }
  if ((load_current_target - load_current_seen < 0x29) || (param_1 < 5)) {
   if ((0x14 < load_current_target - load_current_seen) && (3 < param_1)) {
    param_1 = param_1 - 1; } }
  else {
   param_1 = param_1 - 2; }
  if (bias_fine_now == 0) break; }
LAB_f000_32fb:
 bias_fine_now = param_1;
 return C11((char)(param_1 >> 8),uVar2);
LAB_f000_3232:
 send_1E11_stopped();
 uVar2 = 0xff;
 goto LAB_f000_32fb;
/* ==== F330A F2D1:05FA svc_1E10_gun_bias */
void svc_1E10_gun_bias(uint param_1)
 
 send_1E10_started(param_1);
 uVar1 = param_1 >> 8;
 uVar4 = bias_start_values(uVar1);
 set_kV_and_wait_4702(uVar1);
 local_c = (uint)uVar4;
 uVar2 = bias_coarse_search(local_c,0);
 local_a = (uint)((ulong)uVar4 >> 0x10);
 if ((char)uVar2 == '\0') {
  uVar2 = bias_fine_search(local_a,0);
  if ((char)uVar2 == '\0') {
   bias_to_maximum(); } }
 else if (((char)uVar2 == '\x01') && (uVar3 = load_current_reached(), (char)uVar3 == '\0')) {
  bias_fine_search(local_a,0); }
 send_bias_result(uVar1);
 send_1E10_finished(param_1);
 return;
/* ==== F33BA F33B:000A reset_wobble_angle */
void reset_wobble_angle(void)
 wobble_angle = 0;
 return;
/* ==== F33CC F33B:001C save_stig_for_wobble */
void save_stig_for_wobble(void)
 wobble_saved_X = get_stig_X();
 wobble_saved_Y = get_stig_Y();
 return;
/* ==== F33E8 F33B:0038 get_stig_before_wobble */
undefined4 near get_stig_before_wobble(void)
 return C22(wobble_saved_Y,wobble_saved_X);
/* ==== F340C F33B:005C stig_X_wobble (no caller found) */
undefined4 stig_X_wobble(void)
 
 uVar4 = get_stig_before_wobble();
 uVar2 = stig_or_middle((uint)uVar4);
 iVar3 = timeout_running();
 if (iVar3 == 0) {
  cVar1 = (char)uVar2;
  if (wobble_angle < 0x5b) {
   iVar3 = 0;
   uVar2 = 10000;
   long_multiply(0x300,0);
   uVar2 = long_divide_unsigned(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((wobble_angle < 0xb5) && (0x5a < wobble_angle)) {
   iVar3 = 0;
   uVar2 = 10000;
   long_multiply(0x300,0);
   uVar2 = long_divide_unsigned(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((wobble_angle < 0x10f) && (0xb4 < wobble_angle)) {
   iVar3 = 0;
   uVar2 = 10000;
   long_multiply(0x300,0);
   uVar2 = long_divide_unsigned(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  if ((wobble_angle < 0x168) && (0x10e < wobble_angle)) {
   iVar3 = 0;
   uVar2 = 10000;
   long_multiply(0x300,0);
   uVar2 = long_divide_unsigned(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  iVar3 = get_rx_1E();
  if ((iVar3 == 0x1500) && (wobble_angle == 0)) {
   uVar4 = get_stig_before_wobble();
   local_4 = (char)uVar4;
   stop_timeout(); }
  wobble_angle = wobble_angle + 0x14;
  if (0x167 < wobble_angle) {
   wobble_angle = 0; }
  send_2_words(0,local_4);
  iVar3 = 8; }
 else {
  iVar3 = timeout_running();
  iVar3 = iVar3 + -1; }
 set_timeout_left(iVar3);
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== F35C4 F33B:0214 stig_Y_wobble (no caller found) */
undefined4 stig_Y_wobble(void)
 
 uVar4 = get_stig_before_wobble();
 uVar2 = stig_or_middle((uint)((ulong)uVar4 >> 0x10));
 iVar3 = timeout_running();
 if (iVar3 == 0) {
  cVar1 = (char)uVar2;
  if (wobble_angle < 0x5b) {
   iVar3 = 0;
   uVar2 = 10000;
   long_multiply(0x300,0);
   uVar2 = long_divide_unsigned(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((wobble_angle < 0xb5) && (0x5a < wobble_angle)) {
   iVar3 = 0;
   uVar2 = 10000;
   long_multiply(0x300,0);
   uVar2 = long_divide_unsigned(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((wobble_angle < 0x10f) && (0xb4 < wobble_angle)) {
   iVar3 = 0;
   uVar2 = 10000;
   long_multiply(0x300,0);
   uVar2 = long_divide_unsigned(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  if ((wobble_angle < 0x168) && (0x10e < wobble_angle)) {
   iVar3 = 0;
   uVar2 = 10000;
   long_multiply(0x300,0);
   uVar2 = long_divide_unsigned(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  iVar3 = get_rx_1E();
  if ((iVar3 == 0x1600) && (wobble_angle == 0)) {
   uVar4 = get_stig_before_wobble();
   local_4 = (char)((ulong)uVar4 >> 0x10);
   stop_timeout(); }
  wobble_angle = wobble_angle + 0x14;
  if (0x167 < wobble_angle) {
   wobble_angle = 0; }
  send_2_words(0,local_4);
  iVar3 = 8; }
 else {
  iVar3 = timeout_running();
  iVar3 = iVar3 + -1; }
 set_timeout_left(iVar3);
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== F3778 F377:0008 keep_result */
void __cdecl16far
keep_result(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 result_setting = param_1;
 result_setting_2 = param_2;
 result_level_lo = param_3;
 result_level_hi = param_4;
 return;
/* ==== F379E F377:002E get_result */
void get_result(undefined2 *param_1,undefined2 param_2)
 *param_1 = result_setting;
 param_1[1] = result_setting_2;
 param_1[2] = result_level_lo;
 param_1[3] = result_level_hi;
 return;
/* ==== F37C0 F377:0050 set_focus_method */
void set_focus_method(int param_1)
 if (param_1 == 0xff) {
  param_1 = 0; }
 focus_method = param_1;
 return;
/* ==== F37DE F377:006E get_focus_method */
undefined2 get_focus_method(void)
 return focus_method;
/* ==== F37EE F377:007E keep_focus_curve */
void __cdecl16far
keep_focus_curve(u16 param_1,u16 param_2,u16 param_3,u16 param_4,uint param_5)
 
 get_result(local_a,0x40);
 if (param_5 < 5) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(param_5 * 2 + 0xaa)) {
  case 0xf3824:
   dump_focus = param_1;
   dump_focus_p2 = param_2;
   dump_focus_p4 = param_3;
   dump_focus_p6 = param_4;
   dump_focus_p8 = local_a[0];
   dump_focus_pC = local_6;
   dump_focus_pE = local_4;
   dump_focus_p10 = 0x484c;
   dump_focus_p12 = 0x40;
   return;
  case 0xf3862:
   dump_focus_p14 = param_1;
   dump_focus_p16 = param_2;
   dump_focus_p18 = param_3;
   dump_focus_p1A = param_4;
   dump_focus_p1C = local_a[0];
   dump_focus_p20 = local_6;
   dump_focus_p22 = local_4;
   dump_focus_p24 = 0xdca;
   dump_focus_p26 = 0x40;
   return;
  case 0xf38a0:
   dump_focus_p28 = param_1;
   dump_focus_p2A = param_2;
   dump_focus_p2C = param_3;
   dump_focus_p2E = param_4;
   dump_focus_p30 = local_a[0];
   dump_focus_p34 = local_6;
   dump_focus_p36 = local_4;
   dump_focus_p38 = 0xf4a;
   dump_focus_p3A = 0x40;
   return;
  case 0xf38de:
   dump_focus_p3C = param_1;
   dump_focus_p3E = param_2;
   dump_focus_p40 = param_3;
   dump_focus_p42 = param_4;
   dump_focus_p44 = local_a[0];
   dump_focus_p48 = local_6;
   dump_focus_p4A = local_4;
   dump_focus_p4C = 0x10ca;
   dump_focus_p4E = 0x40;
   return;
  case 0xf391c:
   dump_focus_p50 = param_1;
   dump_focus_p52 = param_2;
   dump_focus_p54 = param_3;
   dump_focus_p56 = param_4;
   dump_focus_p58 = local_a[0];
   dump_focus_p5C = local_6;
   dump_focus_p5E = local_4;
   dump_focus_p60 = 0x124a;
   dump_focus_p62 = 0x40; } }
 return;
/* ==== F395A F377:01EA send_focus_curve */
void near send_focus_curve(undefined2 param_1,undefined2 param_2,undefined2 *param_3)
 
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x10,(u8)param_1); }
 local_5 = -1;
 while( true ) {
  puVar1 = (u16 *)param_3;
  uVar2 = (u16)((ulong)param_3 >> 0x10);
  if (local_5 == '\0') break;
  local_5 = send_4_words(0xb,(char)*param_3,(char)puVar1[1],(char)puVar1[2]); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0xc,(char)puVar1[3]); }
 for (local_4 = 0; local_5 = -1, local_4 < (uint)puVar1[3]; local_4 = local_4 + 1) {
  while (local_5 != '\0') {
   local_5 = send_2_words(0xd,(char)*(u16 *)((int)*(undefined4 *)(puVar1 + 8) + local_4 * 4)); } }
 while (local_5 != '\0') {
  local_5 = send_4_words(0xf,(char)puVar1[4],(char)puVar1[5],(char)puVar1[6]); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x10,(u8)param_2); }
 return;
/* ==== F3A6C F377:02FC dump_focus_curves */
undefined2 dump_focus_curves(undefined2 param_1,int param_2)
 
 uVar1 = 0x40;
 if (param_2 == 1) {
  local_3 = -1;
  uVar1 = in_BX;
  while (local_3 != '\0') {
   local_3 = send_2_words(8,4); }
  uVar2 = get_focus_method();
  if (uVar2 < 6) {
          /* WARNING: Switch is manually overridden */
   switch((undefined4)*(u16 *)(uVar2 * 2 + 0x347)) {
   case 0xf3ac3:
    send_focus_curve(0,1,&dump_focus);
    delay_1000(2);
   case 0xf3add:
    send_focus_curve(2,3,&dump_focus_p14);
    delay_1000(2);
   case 0xf3af7:
    send_focus_curve(4,5,&dump_focus_p28);
    delay_1000(2);
   case 0xf3b11:
    puVar4 = &dump_focus_p3C;
    iVar3 = 7;
    break;
   case 0xf3b1b:
    send_focus_curve(4,5,&dump_focus_p28);
    delay_1000(2);
   case 0xf3b35:
    send_focus_curve(6,7,&dump_focus_p3C);
    delay_1000(2);
    puVar4 = &dump_focus_p50;
    iVar3 = 9; }
   send_focus_curve(iVar3 + -1,iVar3,puVar4);
   uVar1 = delay_1000(2); }
  local_3 = -1;
  while (local_3 != '\0') {
   uVar1 = send_2_words(8,2);
   local_3 = (char)uVar1; } }
 return uVar1;
/* ==== F3B8E F377:041E set_stig_method */
void set_stig_method(undefined2 param_1)
 stig_method = param_1;
 return;
/* ==== F3BA0 F377:0430 get_stig_method */
undefined2 get_stig_method(void)
 return stig_method;
/* ==== F3BB0 F377:0440 keep_stig_curve */
void __cdecl16far
keep_stig_curve(u16 param_1,u16 param_2,u16 param_3,u16 param_4,int param_5)
 
 get_result(&local_a,0x40);
 if (param_5 == 0) {
  dump_stig = param_1;
  dump_stig_p2 = param_2;
  dump_stig_p4 = param_3;
  dump_stig_p6 = param_4;
  dump_stig_p8 = local_a;
  dump_stig_pA = local_8;
  dump_stig_pC = local_6;
  dump_stig_pE = local_4;
  dump_stig_p10 = 0x3946;
  dump_stig_p12 = 0x40; }
 else if (param_5 != 1) {
  return; }
 return;
/* ==== F3C22 F377:04B2 send_stig_curve */
void near send_stig_curve(undefined2 param_1,undefined2 param_2,undefined2 *param_3)
 
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x11,(u8)param_1); }
 local_5 = -1;
 while( true ) {
  puVar1 = (u16 *)param_3;
  uVar2 = (u16)((ulong)param_3 >> 0x10);
  if (local_5 == '\0') break;
  local_5 = send_4_words(0xb,(char)*param_3,(char)puVar1[1],(char)puVar1[2]); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0xc,(char)puVar1[3]); }
 for (local_4 = 0; local_5 = -1, local_4 < (uint)puVar1[3]; local_4 = local_4 + 1) {
  while (local_5 != '\0') {
   local_5 = send_2_words(0xd,(char)*(u16 *)((int)*(undefined4 *)(puVar1 + 8) + local_4 * 4)); } }
 while (local_5 != '\0') {
  local_5 = send_4_words(0xf,(char)puVar1[4],(char)puVar1[5],(char)puVar1[6]); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x11,(u8)param_2); }
 return;
/* ==== F3D34 F377:05C4 dump_stig_curve */
void dump_stig_curve(undefined2 param_1,int param_2)
 
 if (param_2 == 1) {
  local_3 = -1;
  while (local_3 != '\0') {
   local_3 = send_2_words(9,4); }
  iVar1 = get_stig_method();
  if (iVar1 == 0) {
   send_stig_curve(0,1,&dump_stig);
   delay_1000(2); }
  local_3 = -1;
  while (local_3 != '\0') {
   local_3 = send_2_words(9,2); } }
 return;
/* ==== F3DB6 F377:0646 set_contrast_method */
void set_contrast_method(undefined2 param_1)
 contrast_method = param_1;
 return;
/* ==== F3DC8 F377:0658 get_contrast_method */
undefined2 get_contrast_method(void)
 return contrast_method;
/* ==== F3DD8 F377:0668 keep_contrast_curve */
void __cdecl16far
keep_contrast_curve(u16 param_1,u16 param_2,u16 param_3,u16 param_4,uint param_5)
 
 get_result(&local_a,0x40);
 if (param_5 < 5) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(param_5 * 2 + 0x694)) {
  case 0xf3e0e:
   dump_contrast = param_1;
   dump_contrast_p2 = param_2;
   dump_contrast_p4 = param_3;
   dump_contrast_p6 = param_4;
   dump_contrast_p8 = local_a;
   dump_contrast_pA = local_8;
   dump_contrast_pC = local_6;
   dump_contrast_pE = local_4;
   dump_contrast_p10 = 0x13b6;
   dump_contrast_p12 = 0x40;
   return;
  case 0xf3e52:
   dump_contrast_p28 = param_1;
   dump_contrast_p2A = param_2;
   dump_contrast_p2C = param_3;
   dump_contrast_p2E = param_4;
   dump_contrast_p30 = local_a;
   dump_contrast_p32 = local_8;
   dump_contrast_p34 = local_6;
   dump_contrast_p36 = local_4;
   dump_contrast_p38 = 0x1bb6;
   dump_contrast_p3A = 0x40;
   return;
  case 0xf3e96:
   dump_contrast_p14 = param_1;
   dump_contrast_p16 = param_2;
   dump_contrast_p18 = param_3;
   dump_contrast_p1A = param_4;
   dump_contrast_p1C = local_a;
   dump_contrast_p1E = local_8;
   dump_contrast_p20 = local_6;
   dump_contrast_p22 = local_4;
   dump_contrast_p24 = (undefined *)&curve_contrast_2;
   dump_contrast_p26 = 0x40;
   return;
  case 0xf3eda:
   dump_contrast_p3C = param_1;
   dump_contrast_p3E = param_2;
   dump_contrast_p40 = param_3;
   dump_contrast_p42 = param_4;
   dump_contrast_p44 = local_a;
   dump_contrast_p46 = local_8;
   dump_contrast_p48 = local_6;
   dump_contrast_p4A = local_4;
   dump_contrast_p4C = (undefined *)&curve_brightness_2;
   dump_contrast_p4E = 0x40;
   return;
  case 0xf3f1e:
   dump_contrast_p50 = param_1;
   dump_contrast_p52 = param_2;
   dump_contrast_p54 = param_3;
   dump_contrast_p56 = param_4;
   dump_contrast_p58 = local_a;
   dump_contrast_p5A = local_8;
   dump_contrast_p5C = local_6;
   dump_contrast_p5E = local_4;
   dump_contrast_p60 = (undefined *)&curve_brightness_3;
   dump_contrast_p62 = 0x40; } }
 return;
/* ==== F3F62 F377:07F2 send_contrast_curve */
void near send_contrast_curve(undefined2 param_1,undefined2 param_2,undefined2 *param_3)
 
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x12,(u8)param_1); }
 local_5 = -1;
 while( true ) {
  puVar1 = (u16 *)param_3;
  uVar2 = (u16)((ulong)param_3 >> 0x10);
  if (local_5 == '\0') break;
  local_5 = send_4_words(0xb,(char)*param_3,(char)puVar1[1],(char)puVar1[2]); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0xc,(char)puVar1[3]); }
 for (local_4 = 0; local_5 = -1, local_4 < (uint)puVar1[3]; local_4 = local_4 + 1) {
  while (local_5 != '\0') {
   local_5 = send_2_words(0xd,(char)*(u16 *)((int)*(undefined4 *)(puVar1 + 8) + local_4 * 4)); } }
 while (local_5 != '\0') {
  local_5 = send_4_words(0xf,(char)puVar1[4],(char)puVar1[5],(char)puVar1[6]); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x12,(u8)param_2); }
 return;
/* ==== F4074 F377:0904 dump_contrast_curves */
undefined2 dump_contrast_curves(undefined2 param_1,int param_2)
 
 uVar1 = 0x40;
 if (param_2 == 1) {
  local_3 = -1;
  uVar1 = in_BX;
  while (local_3 != '\0') {
   local_3 = send_2_words(10,4); }
  uVar2 = get_contrast_method();
  if (uVar2 < 4) {
          /* WARNING: Switch is manually overridden */
   switch((undefined4)*(u16 *)(uVar2 * 2 + 0x950)) {
   case 0xf40c8:
    send_contrast_curve(0,1,&dump_contrast);
    delay_1000(2);
    send_contrast_curve(2,3,&dump_contrast_p28);
    delay_1000(2);
    get_signal();
   case 0xf410d:
    send_contrast_curve(4,5,&dump_contrast_p14);
    delay_1000(2);
    puVar4 = &dump_contrast_p3C;
    iVar3 = 7;
    break;
   case 0xf4131:
    send_contrast_curve(0,1,&dump_contrast);
    delay_1000(2);
    puVar4 = &dump_contrast_p28;
    iVar3 = 3;
    break;
   case 0xf4155:
    send_contrast_curve(0,1,&dump_contrast);
    delay_1000(2);
    send_contrast_curve(6,7,&dump_contrast_p3C);
    delay_1000(2);
    send_contrast_curve(4,5,&dump_contrast_p14);
    delay_1000(2);
    puVar4 = &dump_contrast_p50;
    iVar3 = 9; }
   send_contrast_curve(iVar3 + -1,iVar3,puVar4);
   uVar1 = delay_1000(2); }
  local_3 = -1;
  while (local_3 != '\0') {
   uVar1 = send_2_words(10,2);
   local_3 = (char)uVar1; } }
 return uVar1;
/* ==== F41DC F377:0A6C set_curve_pass */
void set_curve_pass(undefined2 param_1)
 curve_pass = param_1;
 return;
/* ==== F41EE F377:0A7E get_curve_pass */
undefined2 get_curve_pass(void)
 return curve_pass;
/* ==== F47FE F377:108E svc_1E0B_scan_table_hw (no caller found) */
void svc_1E0B_scan_table_hw(undefined1 param_1,uint param_2,undefined1 param_3)
 
 local_3 = (byte)param_2 & 0xf;
 iVar1 = (int)(param_2 & 0xff) >> 4;
 local_4 = (byte)iVar1;
 if ((local_3 < 4) && (local_4 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)local_3 * 2 + 0x52fc) = C11(param_2._1_1_,param_3);
  io_board_write(0xf3,0x90,-0x50,*(uint *)(iVar1 * 8 + (uint)local_3 * 2 + 0x52fc));
  uStack0005 = 0x8b;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F48AE F47F:00BE svc_1E0B_scan_table_shadow */
void svc_1E0B_scan_table_shadow(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x52fc) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x8b;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4932 F47F:0142 svc_1E0A_scan_table_hw (no caller found) */
void svc_1E0A_scan_table_hw(undefined1 param_1,uint param_2,undefined1 param_3)
 
 local_3 = (byte)param_2 & 0xf;
 iVar1 = (int)(param_2 & 0xff) >> 4;
 local_4 = (byte)iVar1;
 if ((local_3 < 4) && (local_4 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)local_3 * 2 + 0x529c) = C11(param_2._1_1_,param_3);
  io_board_write(0xf3,0x8c,-0x54,*(uint *)(iVar1 * 8 + (uint)local_3 * 2 + 0x529c));
  uStack0005 = 0x8a;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F49E2 F493:00B2 svc_1E0A_scan_table_shadow */
void svc_1E0A_scan_table_shadow(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x529c) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x8a;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4A66 F493:0136 svc_1E09_scan_table_hw (no caller found) */
void svc_1E09_scan_table_hw(undefined1 param_1,uint param_2,undefined1 param_3)
 
 local_3 = (byte)param_2 & 0xf;
 iVar1 = (int)(param_2 & 0xff) >> 4;
 local_4 = (byte)iVar1;
 if ((local_3 < 4) && (local_4 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)local_3 * 2 + 0x52cc) = C11(param_2._1_1_,param_3);
  io_board_write(0xf3,0x91,-0x50,*(uint *)(iVar1 * 8 + (uint)local_3 * 2 + 0x52cc));
  uStack0005 = 0x89;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4B16 F4A6:00B6 svc_1E09_scan_table_shadow */
void svc_1E09_scan_table_shadow(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x52cc) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x89;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4B9A F4A6:013A svc_1E08_scan_table_hw (no caller found) */
void svc_1E08_scan_table_hw(undefined1 param_1,uint param_2,undefined1 param_3)
 
 local_3 = (byte)param_2 & 0xf;
 iVar1 = (int)(param_2 & 0xff) >> 4;
 local_4 = (byte)iVar1;
 if ((local_3 < 4) && (local_4 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)local_3 * 2 + 0x526c) = C11(param_2._1_1_,param_3);
  io_board_write(0xf3,0x8d,-0x54,*(uint *)(iVar1 * 8 + (uint)local_3 * 2 + 0x526c));
  uStack0005 = 0x88;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4C4A F4B9:00BA svc_1E08_scan_table_shadow */
void svc_1E08_scan_table_shadow(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x526c) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x88;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4CCE F4B9:013E write_1E04_WD_zero (no caller found) */
void write_1E04_WD_zero(void)
 
 if (((in_stack_00000044 == 0x1e04) && (OL < 0x735)) && (0x6b7 < OL)) {
  WD_zero_offset = OL - 0x6f3;
  eos_lens_currents_hw();
  calc_focus_distance_hw(); }
 return;
/* ==== F4D04 F4CC:0044 svc_1E04_WD_zero */
void svc_1E04_WD_zero(void)
 
 if (((in_stack_00000044 == 0x1e04) && (OL < 0x735)) && (0x6b7 < OL)) {
  WD_zero_offset = OL - 0x6f3;
  eos_lens_currents_shadow();
  calc_focus_distance(); }
 return;
/* ==== F4D3A F4D3:000A calc_focus_distance_hw */
void calc_focus_distance_hw(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 eos_magnification_limits_hw();
 write_scan_offsets_hw();
 write_scan_fine_tables_hw();
 eos_AFC_alignment_hw();
 eos_stig_rotation_hw();
 return;
/* ==== F4DBE F4CC:00FE calc_focus_distance_b (no caller found) */
void calc_focus_distance_b(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 return;
/* ==== F4E29 F4CC:0169 calc_focus_distance_c */
void calc_focus_distance_c(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 return;
/* ==== F4E94 F4D3:0164 calc_focus_distance */
void calc_focus_distance(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 eos_magnification_limits_shadow();
 empty_F5172();
 empty_F50B1();
 eos_AFC_alignment_shadow();
 eos_stig_rotation_shadow();
 return;
/* ==== F4F18 F4D3:01E8 calc_focus_distance_d (no caller found) */
void calc_focus_distance_d(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 return;
/* ==== F4F83 F4D3:0253 calc_focus_distance_e */
void calc_focus_distance_e(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 return;
/* ==== F4FEE F4FE:000E write_scan_fine_tables_hw */
void write_scan_fine_tables_hw(void)
 
 bVar1 = scan_range_row;
 local_3 = scan_range & 0xf;
 if (local_3 == 0) {
  local_3 = 4; }
 local_3 = local_3 - 1;
 io_board_write(0xf3,0x8d,-0x54,*(uint *)((uint)scan_range_row * 8 + (uint)local_3 * 2 + 0x526c));
 io_board_write(0xf3,0x8c,-0x54,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x529c));
 io_board_write(0xf3,0x91,-0x50,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x52cc));
 io_board_write(0xf3,0x90,-0x50,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x52fc));
 return;
/* ==== F50B1 F4FE:00D1 empty_F50B1 */
void empty_F50B1(void)
 return;
/* ==== F50DC F50D:000C write_scan_offsets_hw */
void write_scan_offsets_hw(void)
 
 local_3 = scan_range & 0xf;
 if (local_3 == 0) {
  local_3 = 4; }
 local_3 = local_3 - 1;
 if (local_3 < 4) {
  io_board_write(0xf1,0x58,'\0',(uint)*(byte *)(local_3 + 0x541e));
  io_board_write(0xf1,0x59,'\0',(uint)*(byte *)(local_3 + 0x5422));
  io_board_write(0xf1,0x54,'\0',(uint)*(byte *)(local_3 + 0x5426));
  io_board_write(0xf1,0x55,'\0',(uint)*(byte *)(local_3 + 0x542a)); }
 return;
/* ==== F5172 F50D:00A2 empty_F5172 */
void empty_F5172(void)
 return;
/* ==== F519C F50D:00CC svc_1E03_scan_offset_hw (no caller found) */
void svc_1E03_scan_offset_hw(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x542a) = param_2._1_1_;
  io_board_write(0xf1,0x55,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x542a)); }
 return;
/* ==== F51F3 F519:0063 svc_1E03_scan_offset_shadow */
void svc_1E03_scan_offset_shadow(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x542a) = param_2._1_1_; }
 return;
/* ==== F5236 F519:00A6 svc_1E02_scan_offset_hw (no caller found) */
void svc_1E02_scan_offset_hw(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x5422) = param_2._1_1_;
  io_board_write(0xf1,0x59,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x5422)); }
 return;
/* ==== F528D F523:005D svc_1E02_scan_offset_shadow */
void svc_1E02_scan_offset_shadow(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x5422) = param_2._1_1_; }
 return;
/* ==== F52D0 F523:00A0 svc_1E01_scan_offset_hw (no caller found) */
void svc_1E01_scan_offset_hw(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x5426) = param_2._1_1_;
  io_board_write(0xf1,0x54,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x5426)); }
 return;
/* ==== F5327 F52D:0057 svc_1E01_scan_offset_shadow */
void svc_1E01_scan_offset_shadow(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x5426) = param_2._1_1_; }
 return;
/* ==== F536A F52D:009A svc_1E00_scan_offset_hw (no caller found) */
void svc_1E00_scan_offset_hw(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x541e) = param_2._1_1_;
  io_board_write(0xf1,0x58,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x541e)); }
 return;
/* ==== F53C1 F536:0061 svc_1E00_scan_offset_shadow */
void svc_1E00_scan_offset_shadow(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x541e) = param_2._1_1_; }
 return;
/* ==== F5404 F536:00A4 svc_1F09_OL_WD_hw (no caller found) */
void svc_1F09_OL_WD_hw(undefined2 param_1,uint param_2)
 
 uVar3 = param_2 >> 8;
 uVar2 = uVar3 * 10;
 if ((0x1d < uVar2) && (uVar2 < 0x21e)) {
  local_4 = *(u16 *)(uVar3 * 0x14 + 0x1d2);
  local_8[0] = 2;
  local_8[1] = 3;
  local_8[2] = 8;
  if (kV_index != 0) {
   local_8[2] = 7; }
  if (1 < kV_index) {
   local_8[2] = 6; }
  if (2 < kV_index) {
   local_8[2] = 5; }
  if (3 < kV_index) {
   local_8[2] = 4; }
  if (4 < kV_index) {
   local_8[1] = 9;
   local_8[2] = 0xb; }
  if (6 < kV_index) {
   local_8[2] = 10; }
  if (9 < kV_index) {
   local_8[1] = 0xc;
   local_8[2] = 0xc; }
  if (0x19 < kV_index) {
   local_8[0] = 1; }
  if (0x2a < kV_index) {
   local_8[0] = 0;
   local_8[1] = 9;
   local_8[2] = 9; }
  if (0x30 < kV_index) {
   local_8[1] = 3;
   local_8[2] = 3; }
  if (0x33 < kV_index) {
   local_8[1] = 2;
   local_8[2] = 2; }
  AFC = 0x800;
  local_22 = 0xffff;
  for (local_9 = 0; local_9 < 3; local_9 = local_9 + 1) {
   local_8[3] = local_8[local_9];
   if (local_8[3] == 8) {
    uVar7 = long_multiply(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x124);
    iVar4 = (uint)uVar7 - *puVar1;
    iVar6 = ((int)((ulong)uVar7 >> 0x10) - *(int *)((uint)local_8[3] * 4 + 0x126)) -
        (uint)((uint)uVar7 < *puVar1); }
   else {
    uVar7 = long_multiply(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x124);
    iVar4 = (uint)uVar7 + *puVar1;
    iVar6 = (int)((ulong)uVar7 >> 0x10) + *(int *)((uint)local_8[3] * 4 + 0x126) +
        (uint)CARRY2((uint)uVar7,*puVar1); }
   uVar5 = (uint)local_9;
   local_16[uVar5 * 2] = iVar4;
   local_16[uVar5 * 2 + 1] = iVar6;
   long_multiply_assign();
   long_divide_assign();
   OL = local_16[(uint)local_9 * 2] + WD_zero_offset;
   eos_lens_currents_hw();
   uVar5 = calc_focus_distance_c();
   auStack_20[local_9] = uVar5;
   if (auStack_20[local_9] < uVar2) {
    auStack_20[local_9] = uVar2 - auStack_20[local_9]; }
   else {
    auStack_20[local_9] = auStack_20[local_9] + uVar3 * -10; }
   if (auStack_20[local_9] < local_22) {
    local_22 = auStack_20[local_9];
    auStack_20[3] = local_16[(uint)local_9 * 2];
    local_18 = local_16[(uint)local_9 * 2 + 1]; } }
  OL = auStack_20[3] + WD_zero_offset;
  eos_lens_currents_hw();
  calc_focus_distance_hw();
  write_scan_offsets_hw();
  write_scan_fine_tables_hw();
  eos_stig_rotation_hw();
  eos_AFC_alignment_hw();
  calc_focus_distance_hw();
  io_board_write(0xf0,4,'$',OL);
  io_board_write(0xf0,8,'(',AFC); }
 return;
/* ==== F56A7 F540:02A7 tbl_1F09_OL_WD */
void tbl_1F09_OL_WD(undefined2 param_1,uint param_2)
 
 uVar3 = param_2 >> 8;
 uVar2 = uVar3 * 10;
 if ((0x1d < uVar2) && (uVar2 < 0x21e)) {
  local_4 = *(u16 *)(uVar3 * 0x14 + 0x1d2);
  local_8[0] = 2;
  local_8[1] = 3;
  local_8[2] = 8;
  if (kV_index != 0) {
   local_8[2] = 7; }
  if (1 < kV_index) {
   local_8[2] = 6; }
  if (2 < kV_index) {
   local_8[2] = 5; }
  if (3 < kV_index) {
   local_8[2] = 4; }
  if (4 < kV_index) {
   local_8[1] = 9;
   local_8[2] = 0xb; }
  if (6 < kV_index) {
   local_8[2] = 10; }
  if (9 < kV_index) {
   local_8[1] = 0xc;
   local_8[2] = 0xc; }
  if (0x19 < kV_index) {
   local_8[0] = 1; }
  if (0x2a < kV_index) {
   local_8[0] = 0;
   local_8[1] = 9;
   local_8[2] = 9; }
  if (0x30 < kV_index) {
   local_8[1] = 3;
   local_8[2] = 3; }
  if (0x33 < kV_index) {
   local_8[1] = 2;
   local_8[2] = 2; }
  AFC = 0x800;
  local_22 = 0xffff;
  for (local_9 = 0; local_9 < 3; local_9 = local_9 + 1) {
   local_8[3] = local_8[local_9];
   if (local_8[3] == 8) {
    uVar7 = long_multiply(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x124);
    iVar4 = (uint)uVar7 - *puVar1;
    iVar6 = ((int)((ulong)uVar7 >> 0x10) - *(int *)((uint)local_8[3] * 4 + 0x126)) -
        (uint)((uint)uVar7 < *puVar1); }
   else {
    uVar7 = long_multiply(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x124);
    iVar4 = (uint)uVar7 + *puVar1;
    iVar6 = (int)((ulong)uVar7 >> 0x10) + *(int *)((uint)local_8[3] * 4 + 0x126) +
        (uint)CARRY2((uint)uVar7,*puVar1); }
   uVar5 = (uint)local_9;
   local_16[uVar5 * 2] = iVar4;
   local_16[uVar5 * 2 + 1] = iVar6;
   long_multiply_assign();
   long_divide_assign();
   OL = local_16[(uint)local_9 * 2] + WD_zero_offset;
   eos_lens_currents_shadow();
   uVar5 = calc_focus_distance_e();
   auStack_20[local_9] = uVar5;
   if (auStack_20[local_9] < uVar2) {
    auStack_20[local_9] = uVar2 - auStack_20[local_9]; }
   else {
    auStack_20[local_9] = auStack_20[local_9] + uVar3 * -10; }
   if (auStack_20[local_9] < local_22) {
    local_22 = auStack_20[local_9];
    auStack_20[3] = local_16[(uint)local_9 * 2];
    local_18 = local_16[(uint)local_9 * 2 + 1]; } }
  OL = auStack_20[3] + WD_zero_offset;
  eos_lens_currents_shadow();
  calc_focus_distance();
  empty_F5172();
  empty_F50B1();
  eos_stig_rotation_shadow();
  eos_AFC_alignment_shadow();
  calc_focus_distance(); }
 return;
/* ==== F5922 F540:0522 svc_1F06_stig_table_hw (no caller found) */
void svc_1F06_stig_table_hw(undefined2 param_1,undefined2 param_2)
 
 if (param_1._1_1_ == '\x06') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 7) && ((byte)iVar2 < 8)) {
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x532c) = in_stack_00000048;
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x532e) = in_stack_0000004a;
   stig_table_lock = 0xff; } }
 if (param_1._1_1_ == '\a') {
  if (((param_2._1_1_ & 0xf) < 7) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 8)) {
   stig_table_lock = param_2._1_1_; } }
 if ((param_1._1_1_ == '\b') && (stig_table_lock != 0xff)) {
  *(u16 *)
  (((int)(uint)stig_table_lock >> 4) * 0x1c + (uint)(stig_table_lock & 0xf) * 4 + 0x532c) =
    stig_X;
  *(u16 *)
  (((int)(uint)stig_table_lock >> 4) * 0x1c + (uint)(stig_table_lock & 0xf) * 4 + 0x532e) =
    stig_Y;
  stig_table_word_1 = stig_X;
  stig_table_word_2 = stig_Y;
  stig_table_lock = 0xff; }
 return;
/* ==== F5A3C F592:011C svc_1F06_stig_table_shadow */
void svc_1F06_stig_table_shadow(undefined2 param_1,undefined2 param_2)
 
 if (param_1._1_1_ == '\x06') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 7) && ((byte)iVar2 < 8)) {
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x532c) = in_stack_00000048;
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x532e) = in_stack_0000004a;
   stig_table_lock = 0xff; } }
 if (param_1._1_1_ == '\a') {
  if (((param_2._1_1_ & 0xf) < 7) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 8)) {
   stig_table_lock = param_2._1_1_; } }
 if ((param_1._1_1_ == '\b') && (stig_table_lock != 0xff)) {
  *(u16 *)
  (((int)(uint)stig_table_lock >> 4) * 0x1c + (uint)(stig_table_lock & 0xf) * 4 + 0x532c) =
    stig_X;
  *(u16 *)
  (((int)(uint)stig_table_lock >> 4) * 0x1c + (uint)(stig_table_lock & 0xf) * 4 + 0x532e) =
    stig_Y;
  stig_table_word_1 = stig_X;
  stig_table_word_2 = stig_Y;
  stig_table_lock = 0xff; }
 return;
/* ==== F5B56 F592:0236 svc_1F03_AFC_alignment_hw (no caller found) */
void __cdecl16far
svc_1F03_AFC_alignment_hw(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 if (param_1._1_1_ == '\x03') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 3) && ((byte)iVar2 < 3)) {
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x540c) = param_3._1_1_;
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x540d) = param_4._1_1_;
   AFC_table_lock = 0xff; } }
 if (param_1._1_1_ == '\x04') {
  if (((param_2._1_1_ & 0xf) < 3) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 3)) {
   AFC_table_lock = param_2._1_1_; } }
 if ((param_1._1_1_ == '\x05') && (AFC_table_lock != 0xff)) {
  *(u8 *)(((int)(uint)AFC_table_lock >> 4) * 6 + (uint)(AFC_table_lock & 0xf) * 2 + 0x540c)
    = val_91_AFC_align_X;
  *(u8 *)(((int)(uint)AFC_table_lock >> 4) * 6 + (uint)(AFC_table_lock & 0xf) * 2 + 0x540d)
    = val_92_AFC_align_Y;
  AFC_table_lock = 0xff; }
 return;
/* ==== F5C59 F5B5:0109 svc_1F03_AFC_alignment_shadow */
void __cdecl16far
svc_1F03_AFC_alignment_shadow(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 if (param_1._1_1_ == '\x03') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 3) && ((byte)iVar2 < 3)) {
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x540c) = param_3._1_1_;
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x540d) = param_4._1_1_;
   AFC_table_lock = 0xff; } }
 if (param_1._1_1_ == '\x04') {
  if (((param_2._1_1_ & 0xf) < 3) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 3)) {
   AFC_table_lock = param_2._1_1_; } }
 if ((param_1._1_1_ == '\x05') && (AFC_table_lock != 0xff)) {
  *(u8 *)(((int)(uint)AFC_table_lock >> 4) * 6 + (uint)(AFC_table_lock & 0xf) * 2 + 0x540c)
    = val_91_AFC_align_X;
  *(u8 *)(((int)(uint)AFC_table_lock >> 4) * 6 + (uint)(AFC_table_lock & 0xf) * 2 + 0x540d)
    = val_92_AFC_align_Y;
  AFC_table_lock = 0xff; }
 return;
/* ==== F5D5C F5B5:020C eos_detector_polarity_hw (no caller found) */
void eos_detector_polarity_hw(char param_1)
 if (param_1 == '\0') {
  detector_relays = detector_relays | 0x80;
  io_board_write(0xf2,0xa0,'\0',(uint)detector_relays); }
 if (param_1 == '\x01') {
  detector_relays = detector_relays & 0x7f;
  io_board_write(0xf2,0xa0,'\0',(uint)detector_relays); }
 return;
/* ==== F5DAC F5D5:005C eos_detector_polarity_shadow */
void eos_detector_polarity_shadow(char param_1)
 if (param_1 == '\0') {
  detector_relays = detector_relays | 0x80; }
 if (param_1 == '\x01') {
  detector_relays = detector_relays & 0x7f; }
 return;
/* ==== F5DCE F5D5:007E eos_BEI_gain_hw (no caller found) */
void eos_BEI_gain_hw(byte param_1)
 if (param_1 < 8) {
  BEI_gain_relays = BEI_gain_relays & 0x80 | param_1;
  io_board_write(0xf2,0xb0,'\0',(uint)BEI_gain_relays); }
 else if ((0x7f < param_1) || (param_1 < 0x88)) {
  BEI_gain_relays = BEI_gain_relays & 0x80 | param_1 & 0x7f; }
 return;
/* ==== F5E29 F5DC:0069 eos_BEI_gain_shadow */
void eos_BEI_gain_shadow(byte param_1)
 
 if (7 < param_1) {
  if ((param_1 < 0x80) && (0x87 < param_1)) {
   return; }
  param_1 = param_1 & 0x7f; }
 local_3 = BEI_gain_relays & 0x80;
 BEI_gain_relays = local_3 | param_1;
 return;
/* ==== F5E6A F5DC:00AA eos_shadow_switch_hw */
void eos_shadow_switch_hw(char param_1)
 if (param_1 == '\0') {
  BEI_gain_relays = BEI_gain_relays | 0x80;
  io_board_write(0xf2,0xb0,'\0',(uint)BEI_gain_relays); }
 if (param_1 == '\x01') {
  BEI_gain_relays = BEI_gain_relays & 0x7f;
  io_board_write(0xf2,0xb0,'\0',(uint)BEI_gain_relays); }
 return;
/* ==== F5EBA F5E6:005A eos_shadow_switch_shadow */
void eos_shadow_switch_shadow(char param_1)
 if (param_1 == '\0') {
  BEI_gain_relays = BEI_gain_relays | 0x80; }
 if (param_1 == '\x01') {
  BEI_gain_relays = BEI_gain_relays & 0x7f; }
 return;
/* ==== F5EDC F5E6:007C select_signal (no caller found) */
void select_signal(byte param_1)
 
 if (param_1 < 0x10) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_6 = contrast_PMT2;
    local_4 = brightness_PMT2; }
   else {
    local_6 = brightness;
    local_4 = contrast; }
   pmt_law(local_4,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8));
   io_board_write(0xf2,0xa4,'\0',~(uint)local_8);
   io_board_write(0xf2,0xa8,'\0',~(uint)local_7);
   local_4 = 0x400;
   local_9 = 0; }
  else {
   if (param_1 == 2) {
    eos_shadow_switch_hw('\0');
    local_9 = 2;
    local_4 = contrast_TOPO;
    local_6 = brightness_TOPO; }
   if (param_1 == 3) {
    eos_shadow_switch_hw('\0');
    local_9 = 3;
    local_4 = contrast_COMPO;
    local_6 = brightness_COMPO; }
   if (param_1 == 4) {
    eos_shadow_switch_hw('\x01');
    local_9 = 3;
    local_4 = contrast_SHADOW;
    local_6 = brightness_SHADOW; }
   if (param_1 == 5) {
    local_9 = detector_relays;
    send_2_words(2,0); }
   if (param_1 == 6) {
    local_9 = detector_relays;
    send_2_words(2,1); }
   if (((6 < param_1) && (param_1 < 0xc)) && (param_1 != 8)) {
    local_9 = 1;
    local_4 = contrast_other;
    local_6 = brightness_other;
    pmt_law(contrast_other,(byte *)C22(unaff_SS,&local_7),
        (byte *)C22(unaff_SS,&local_8));
    io_board_write(0xf2,0xb4,'\0',~(uint)local_8);
    io_board_write(0xf2,0xb8,'\0',~(uint)local_7);
    local_4 = 0x400; }
   if (param_1 == 0xc) {
    local_4 = 0x400;
    local_6 = 0x800;
    if (HT_on_flag == '\x01') {
     detector_relays = detector_relays | 0x40; }
    io_board_write(0xf2,0xbd,-0x3c,~LVSE_brightness);
    lVar2 = C22(LVSE_contrast,0xc4);
    bVar1 = 0xbc;
    goto LAB_f000_61e7; } }
  detector_relays = detector_relays & 0xbf; }
 else {
  if (0x17 < param_1) goto LAB_f000_61f3;
  if ((param_1 != 0x16) && (param_1 != 0x14)) {
   local_4 = contrast_other;
   pmt_law(contrast_other,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8))
   ;
   io_board_write(0xf2,0xb4,'\0',~(uint)local_8);
   io_board_write(0xf2,0xb8,'\0',~(uint)local_7); }
  if (signal_now < 0x10) {
   local_4 = 0;
   pmt_law(0,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8));
   io_board_write(0xf2,0xa4,'\0',~(uint)local_8);
   io_board_write(0xf2,0xa8,'\0',~(uint)local_7); }
  if (param_1 == 0x17) {
   local_4 = 0x400;
   local_6 = 0x800;
   local_a = 5;
   if (HT_on_flag == '\x01') {
    detector_relays = detector_relays | 0x40; }
   io_board_write(0xf2,0xbd,-0x3c,~LVSE_brightness);
   io_board_write(0xf2,0xbc,-0x3c,LVSE_contrast); }
  else {
   local_6 = brightness_other;
   local_4 = 0x400;
   detector_relays = detector_relays & 0xbf;
   local_a = param_1 & 7 | 0x80; }
  io_board_write(0xf2,200,'\0',0);
  lVar2 = (ulong)local_a << 0x10;
  bVar1 = 200;
LAB_f000_61e7:
  local_9 = 1;
  io_board_write(0xf2,bVar1,(char)lVar2,(uint)((ulong)lVar2 >> 0x10)); }
LAB_f000_61f3:
 if ((param_1 < 0x10) && (0xf < signal_now)) {
  local_4 = 0;
  pmt_law(0,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8));
  io_board_write(0xf2,0xb4,'\0',~(uint)local_8);
  io_board_write(0xf2,0xb8,'\0',~(uint)local_7);
  io_board_write(0xf2,200,'\0',0); }
 detector_relays = detector_relays & 0xfc | local_9;
 io_board_write(0xf2,0xa0,'\0',(uint)detector_relays);
 io_board_write(0xf2,0xad,-0x40,local_6);
 io_board_write(0xf2,0xac,-0x40,local_4);
 signal_now = param_1;
 send_1_word(param_1 | 0x80);
 return;
/* ==== F62B1 F5ED:03E1 select_signal_shadow */
void select_signal_shadow(byte param_1)
 
 if (param_1 < 0x10) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_6 = contrast_PMT2;
    local_4 = brightness_PMT2; }
   else {
    local_6 = brightness;
    local_4 = contrast; }
   pmt_law(local_4,(u8 *)C22(unaff_SS,&local_7),
       (u8 *)C22(unaff_SS,&local_8));
   local_9 = 0; }
  else {
   if (param_1 == 2) {
    eos_shadow_switch_shadow('\0');
    local_9 = 2;
    local_4 = contrast_TOPO;
    local_6 = brightness_TOPO; }
   if (param_1 == 3) {
    eos_shadow_switch_shadow('\0');
    local_9 = 3;
    local_4 = contrast_COMPO;
    local_6 = brightness_COMPO; }
   if (param_1 == 4) {
    eos_shadow_switch_shadow('\x01');
    local_9 = 3;
    local_6 = brightness_SHADOW; }
   if (param_1 == 5) {
    local_9 = detector_relays; }
   if (param_1 == 6) {
    local_9 = detector_relays; }
   if (((6 < param_1) && (param_1 < 0xc)) && (param_1 != 8)) {
    local_9 = 1;
    local_4 = contrast_other;
    local_6 = brightness_other;
    pmt_law(contrast_other,(u8 *)C22(unaff_SS,&local_7),
        (u8 *)C22(unaff_SS,&local_8)); }
   if (param_1 == 0xc) goto LAB_f000_63db; }
  detector_relays = detector_relays & 0xbf; }
 else {
  if (0x17 < param_1) goto LAB_f000_647b;
  if ((param_1 != 0x16) && (param_1 != 0x14)) {
   local_4 = contrast_other;
   pmt_law(contrast_other,(u8 *)C22(unaff_SS,&local_7),
       (u8 *)C22(unaff_SS,&local_8)); }
  if (signal_now < 0x10) {
   local_4 = 0;
   pmt_law(0,(u8 *)C22(unaff_SS,&local_7),(u8 *)C22(unaff_SS,&local_8))
   ; }
  local_9 = 1;
  if (param_1 != 0x17) {
   local_6 = brightness_other;
   detector_relays = detector_relays & 0xbf;
   goto LAB_f000_647b; }
LAB_f000_63db:
  local_6 = 0x800;
  local_9 = 1;
  if (HT_on_flag == '\x01') {
   detector_relays = detector_relays | 0x40; } }
LAB_f000_647b:
 if ((param_1 < 0x10) && (0xf < signal_now)) {
  local_4 = 0;
  pmt_law(0,(u8 *)C22(unaff_SS,&local_7),(u8 *)C22(unaff_SS,&local_8)); }
 detector_relays = detector_relays & 0xfc | local_9;
 signal_now = param_1;
 return;
/* ==== F64B8 F64B:0008 set_scan_mode_hw */
void set_scan_mode_hw(byte param_1)
 
 scan_mode_relays = scan_mode_relays & 0x7f;
 if (param_1 < 3) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_4 = 0xd;
    local_3 = 0; }
   else {
    local_4 = 0xc;
    local_3 = 0;
    scan_mode_relays = scan_mode_relays | 0x80; } }
  else {
   local_4 = 9;
   local_3 = 4; } }
 else {
  if (param_1 < 4) {
   local_4 = 2;
   local_3 = 8; }
  else {
   local_4 = 6;
   local_3 = 0xc; }
  if (param_1 == 5) {
   local_4 = 3;
   local_3 = 0xc; } }
 scan_range_row = param_1;
 scan_mode_relays = scan_mode_relays & 0x83;
 detector_relays = detector_relays & 0xf3 | local_3;
 io_board_write(0xf3,0x84,'\0',0);
 io_board_write(0xf2,0xa0,'\0',(uint)detector_relays);
 io_board_write(0xf3,0x80,'\0',(uint)local_4);
 eos_magnification_limits_hw();
 write_scan_offsets_hw();
 write_scan_fine_tables_hw();
 eos_AFC_alignment_hw();
 scan_range_row = param_1;
 return;
/* ==== F6592 F64B:00E2 set_scan_mode_shadow */
void set_scan_mode_shadow(byte param_1)
 
 scan_mode_number = param_1;
 scan_mode_relays = scan_mode_relays & 0x7f;
 if (param_1 < 3) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_3 = 0; }
   else {
    local_3 = 0;
    scan_mode_relays = scan_mode_relays | 0x80; } }
  else {
   local_3 = 4; } }
 else {
  if (param_1 < 4) {
   local_3 = 8; }
  else {
   local_3 = 0xc; }
  if (param_1 == 5) {
   local_3 = 0xc; } }
 scan_range_row = param_1;
 scan_mode_relays = scan_mode_relays & 0x83;
 detector_relays = detector_relays & 0xf3 | local_3;
 eos_magnification_limits_shadow();
 empty_F5172();
 empty_F50B1();
 eos_AFC_alignment_shadow();
 scan_range_row = param_1;
 return;
/* ==== F6638 F64B:0188 get_detector_relays (no caller found) */
undefined1 get_detector_relays(void)
 return detector_relays;
/* ==== F6649 F64B:0199 get_scan_range (no caller found) */
undefined1 get_scan_range(void)
 return scan_range;
/* ==== F665A F64B:01AA get_scan_mode_hw (no caller found) */
undefined1 get_scan_mode_hw(void)
 return scan_mode_hw;
/* ==== F666B F64B:01BB get_scan_mode_relays (no caller found) */
undefined1 get_scan_mode_relays(void)
 return scan_mode_relays;
/* ==== F667C F64B:01CC get_scan_widths (no caller found) */
void get_scan_widths(undefined2 *param_1)
 *param_1 = scan_widths;
 ((u16 *)param_1)[1] = scan_widths_p2;
 return;
/* ==== F6698 F64B:01E8 get_scan_mode_number */
undefined1 get_scan_mode_number(void)
 return scan_mode_number;
/* ==== F66AA F66A:000A eos_dynamic_focus_onoff_hw */
void eos_dynamic_focus_onoff_hw(char param_1)
 
 if (param_1 == '\x01') {
  local_3 = 0x21;
  dynamic_focus._1_1_ = 1;
  eos_dynamic_focus_amount_hw((byte)dynamic_focus | 0xc00); }
 if (param_1 == '\0') {
  local_3 = 0;
  dynamic_focus._1_1_ = 0;
  io_board_write(0xf0,0x10,'\0',0xf); }
 io_board_write(0xf3,0x84,'\0',0);
 io_board_write(0xf3,0x88,'\0',(uint)local_3);
 return;
/* ==== F6735 F66A:0095 eos_dynamic_focus_onoff_shadow */
void eos_dynamic_focus_onoff_shadow(char param_1)
 if (param_1 == '\x01') {
  dynamic_focus._1_1_ = 1;
  eos_dynamic_focus_amount_shadow((byte)dynamic_focus | 0xc00); }
 if (param_1 == '\0') {
  dynamic_focus._1_1_ = 0; }
 return;
/* ==== F6786 F678:0006 eos_dynamic_focus_amount_hw */
void eos_dynamic_focus_amount_hw(uint param_1)
 
 if (param_1 >> 8 == 0xc) {
  dynamic_focus = param_1 & 0xff; }
 if (param_1 >> 8 == 0x2c) {
  uVar1 = (int)(char)param_1 + dynamic_focus;
  dynamic_focus = uVar1 & 0xff;
  if (0xff < (int)uVar1) {
   dynamic_focus = 0xff; }
  if ((int)uVar1 < 0) {
   dynamic_focus = 0; } }
 if (dynamic_focus._1_1_ == '\x01') {
  local_5 = magnification >> 5;
  uVar1 = (uint)*(byte *)((magnification & 0x1f) + 0xe);
  iVar3 = 0;
  long_multiply(0x12,0);
  uVar1 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 0x12;
  long_multiply(uVar1,0);
  local_4 = long_divide_unsigned(uVar2,iVar3);
  if (local_4 < 0xff) {
   local_4 = local_4 * 10;
   local_5 = local_5 + 1; }
  if ((0xfff < local_4) && (local_5 != 0)) {
   local_5 = local_5 - 1; }
  if (local_5 < 4) {
   local_5 = local_5 * '\x04' + 1; }
  else {
   local_5 = 0x1f; }
  iVar3 = 0;
  uVar1 = 0xff;
  long_multiply(dynamic_focus,0);
  uVar1 = long_divide_unsigned(uVar1,iVar3);
  io_board_write(0xf0,9,'(',uVar1);
  io_board_write(0xf0,0x10,'\0',(uint)local_5); }
 return;
/* ==== F6926 F678:01A6 eos_dynamic_focus_amount_shadow */
void eos_dynamic_focus_amount_shadow(uint param_1)
 
 if (param_1 >> 8 == 0xc) {
  dynamic_focus = param_1 & 0xff; }
 if (param_1 >> 8 == 0x2c) {
  uVar1 = (int)(char)param_1 + dynamic_focus;
  dynamic_focus = uVar1 & 0xff;
  if (0xff < (int)uVar1) {
   dynamic_focus = 0xff; }
  if ((int)uVar1 < 0) {
   dynamic_focus = 0; } }
 if (dynamic_focus._1_1_ == '\x01') {
  uVar1 = (uint)*(byte *)((magnification & 0x1f) + 0xe);
  iVar3 = 0;
  long_multiply(0x12,0);
  uVar1 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 0x12;
  long_multiply(uVar1,0);
  long_divide_unsigned(uVar2,iVar3);
  iVar3 = 0;
  uVar1 = 0xff;
  long_multiply(dynamic_focus,0);
  long_divide_unsigned(uVar1,iVar3); }
 return;
/* ==== F6AA0 F678:0320 lvse_relay_and_pmt (no caller found) */
void lvse_relay_and_pmt(char param_1)
 
 if (param_1 == '\x04') {
  if ((signal_now == '\f') || (signal_now == '\x17')) {
   detector_relays = detector_relays | 0x40;
   io_board_write(0xf2,0xa0,'\0',(uint)detector_relays); }
  pmt_law(contrast,(byte *)C22(unaff_SS,&local_3),(byte *)C22(unaff_SS,&local_4));
  io_board_write(0xf2,0xa4,'\0',~(uint)local_4);
  io_board_write(0xf2,0xa8,'\0',~(uint)local_3);
  HT_on_flag = 1; }
 if (param_1 == '\x02') {
  pmt_law(0,(byte *)C22(unaff_SS,&local_3),(byte *)C22(unaff_SS,&local_4));
  io_board_write(0xf2,0xa4,'\0',~(uint)local_4);
  io_board_write(0xf2,0xa8,'\0',~(uint)local_3);
  detector_relays = detector_relays & 0xbf;
  io_board_write(0xf2,0xa0,'\0',(uint)detector_relays);
  HT_on_flag = 0; }
 return;
/* ==== F6B8C F6AA:00EC lvse_follow_HT */
void lvse_follow_HT(char param_1)
 
 if (param_1 == '\x04') {
  if ((signal_now == '\f') || (signal_now == '\x17')) {
   detector_relays = detector_relays | 0x40; }
  pmt_law(contrast,(u8 *)C22(unaff_SS,&local_3),
      (u8 *)C22(unaff_SS,&local_4));
  HT_on_flag = 1; }
 if (param_1 == '\x02') {
  pmt_law(0,(u8 *)C22(unaff_SS,&local_3),(u8 *)C22(unaff_SS,&local_4));
  detector_relays = detector_relays & 0xbf;
  HT_on_flag = 0; }
 return;
/* ==== F6BF6 F6BF:0006 store_focus_distance */
void store_focus_distance(undefined2 param_1,undefined2 param_2)
 focus_distance = param_2;
 return;
/* ==== F6C08 F6BF:0018 get_focus_distance */
undefined2 get_focus_distance(void)
 return focus_distance;
/* ==== F6C17 F6BF:0027 eos_image_shift_X_hw (no caller found) */
void eos_image_shift_X_hw(uint param_1,uint param_2)
 
 if (param_1 >> 8 == 0x29) {
  if (magnification < 0x4f) {
   local_6 = 300;
   local_4 = 2; }
  else {
   local_4 = 1;
   local_6 = 200; }
  if (magnification < 0x47) {
   local_4 = 2;
   local_6 = 400; }
  if (magnification < 0x3f) {
   local_4 = 3;
   local_6 = 600; }
  if (magnification < 0x38) {
   local_4 = 4;
   local_6 = 800; }
  if (magnification < 0x2f) {
   local_4 = 6;
   local_6 = 0x4b0; }
  if (magnification < 0x27) {
   local_4 = 10;
   local_6 = 2000; }
  if (magnification < 0x1f) {
   local_4 = 0xf;
   local_6 = 3000; }
  if (magnification < 0x18) {
   if (param_1 == 0x2901) {
    param_1 = 0x2900;
    local_4 = 1; }
   else {
    local_4 = 0x14; } }
  if (param_1 == 0x2900) {
   OL = (char)param_2 * local_4 + OL; }
  if (param_1 == 0x2901) {
   long_multiply(local_6,0);
   uVar1 = long_divide_signed(0xfff,0);
   OL = uVar1 + OL;
   iVar2 = long_remainder_signed();
   uVar1 = iVar2 + OL_fine;
   OL_fine = uVar1;
   if ((int)uVar1 < 0) {
    OL_fine = uVar1 + 0xfff;
    OL = OL - 1; }
   if (0xfff < (int)uVar1) {
    OL_fine = uVar1 - 0xfff;
    OL = OL + 1; } }
  if (0xfff < OL) {
   OL = 0xfff;
   OL_fine = 0xfff; }
  if (OL < 0x666) {
   OL = 0x666;
   OL_fine = 0; }
  eos_lens_currents_hw();
  calc_focus_distance_hw();
  eos_magnification_limits_hw();
  write_scan_offsets_hw();
  write_scan_fine_tables_hw();
  eos_stig_rotation_hw();
  eos_AFC_alignment_hw();
  io_board_write(0xf0,0,' ',OL_fine);
  io_board_write(0xf0,4,'$',OL);
  calc_focus_distance_hw(); }
 else {
  if (param_1 == 0x900) {
   OL = param_2;
   eos_lens_currents_hw();
   calc_focus_distance_hw();
   write_scan_offsets_hw();
   write_scan_fine_tables_hw();
   eos_stig_rotation_hw();
   eos_AFC_alignment_hw();
   io_board_write(0xf0,4,'$',OL);
   calc_focus_distance_hw(); }
  if (param_1 == 0x901) {
   OL_fine = param_2;
   io_board_write(0xf0,0,' ',param_2); } }
 return;
/* ==== F6E53 F6BF:0263 eos_image_shift_X_shadow (no caller found) */
void eos_image_shift_X_shadow(uint param_1,uint param_2)
 
 if (param_1 >> 8 == 0x29) {
  if (magnification < 0x4f) {
   local_6 = 300;
   local_4 = 2; }
  else {
   local_4 = 1;
   local_6 = 200; }
  if (magnification < 0x47) {
   local_4 = 2;
   local_6 = 400; }
  if (magnification < 0x3f) {
   local_4 = 3;
   local_6 = 600; }
  if (magnification < 0x38) {
   local_4 = 4;
   local_6 = 800; }
  if (magnification < 0x2f) {
   local_4 = 6;
   local_6 = 0x4b0; }
  if (magnification < 0x27) {
   local_4 = 10;
   local_6 = 2000; }
  if (magnification < 0x1f) {
   local_4 = 0xf;
   local_6 = 3000; }
  if (magnification < 0x18) {
   if (param_1 == 0x2901) {
    param_1 = 0x2900;
    local_4 = 1; }
   else {
    local_4 = 0x14; } }
  if (param_1 == 0x2900) {
   OL = (char)param_2 * local_4 + OL; }
  if (param_1 == 0x2901) {
   long_multiply(local_6,0);
   uVar1 = long_divide_signed(0xfff,0);
   OL = uVar1 + OL;
   iVar2 = long_remainder_signed();
   uVar1 = iVar2 + OL_fine;
   OL_fine = uVar1;
   if ((int)uVar1 < 0) {
    OL_fine = uVar1 + 0xfff;
    OL = OL - 1; }
   if (0xfff < (int)uVar1) {
    OL_fine = uVar1 - 0xfff;
    OL = OL + 1; } }
  if (0xfff < OL) {
   OL = 0xfff;
   OL_fine = 0xfff; }
  if (OL < 0x666) {
   OL = 0x666;
   OL_fine = 0; }
  eos_lens_currents_shadow();
  calc_focus_distance();
  eos_magnification_limits_shadow();
  empty_F5172();
  empty_F50B1();
  eos_stig_rotation_shadow();
  eos_AFC_alignment_shadow();
  calc_focus_distance(); }
 else {
  if (param_1 == 0x900) {
   OL = param_2;
   eos_lens_currents_shadow();
   calc_focus_distance();
   empty_F5172();
   empty_F50B1();
   eos_stig_rotation_shadow();
   eos_AFC_alignment_shadow();
   calc_focus_distance(); }
  if (param_1 == 0x901) {
   OL_fine = param_2; } }
 return;
/* ==== F703E F6BF:044E eos_scan_rotation_hw (no caller found) */
void eos_scan_rotation_hw(int param_1,uint param_2)
 
 if (param_1 == 0x3400) {
  uVar1 = (int)(char)param_2 + scan_rotation_deg;
  scan_rotation_deg = uVar1;
  if (0x167 < (int)uVar1) {
   scan_rotation_deg = uVar1 - 0x168; }
  if ((int)uVar1 < 0) {
   scan_rotation_deg = 0x168 - uVar1; } }
 if (param_1 == 0x1400) {
  scan_rotation_deg = param_2; }
 local_10 = scan_rotation_deg;
 if (param_1 == 0x4e00) {
  local_10 = param_2; }
 if (local_10 < 0x5b) {
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_4 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_6 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = local_4 + 0x800;
  local_a = 0x800 - local_6;
  local_c = local_6 + 0x800;
  local_e = local_4 + 0x800; }
 if ((local_10 < 0xb5) && (0x5a < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_4 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_6 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = 0x800 - local_4;
  local_a = 0x800 - local_6;
  local_c = local_6 + 0x800;
  local_e = 0x800 - local_4; }
 if ((local_10 < 0x10f) && (0xb4 < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_4 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_6 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = 0x800 - local_4;
  local_a = local_6 + 0x800;
  local_c = 0x800 - local_6;
  local_e = 0x800 - local_4; }
 if ((local_10 < 0x169) && (0x10e < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_4 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_6 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = local_4 + 0x800;
  local_a = local_6 + 0x800;
  local_c = 0x800 - local_6;
  local_e = local_4 + 0x800; }
 io_board_write(0xf3,0x99,-0x5c,local_8);
 io_board_write(0xf3,0x98,-0x5c,local_a);
 io_board_write(0xf3,0x9d,-0x58,local_c);
 io_board_write(0xf3,0x9c,-0x58,local_e);
 send_2_words(0,(char)scan_rotation_deg);
 return;
/* ==== F74B2 F703:0482 eos_scan_rotation_shadow */
void eos_scan_rotation_shadow(int param_1,uint param_2)
 
 if (param_1 == 0x3400) {
  uVar1 = (int)(char)param_2 + scan_rotation_deg;
  scan_rotation_deg = uVar1;
  if (0x167 < (int)uVar1) {
   scan_rotation_deg = uVar1 - 0x168; }
  if ((int)uVar1 < 0) {
   scan_rotation_deg = 0x168 - uVar1; } }
 if (param_1 == 0x1400) {
  scan_rotation_deg = param_2; }
 local_10 = scan_rotation_deg;
 if (param_1 == 0x4e00) {
  local_10 = param_2; }
 if (local_10 < 0x5b) {
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  long_remainder_unsigned(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  long_remainder_unsigned(uVar2,iVar3); }
 if ((local_10 < 0xb5) && (0x5a < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  long_remainder_unsigned(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  long_remainder_unsigned(uVar2,iVar3); }
 if ((local_10 < 0x10f) && (0xb4 < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  long_remainder_unsigned(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  long_remainder_unsigned(uVar2,iVar3); }
 if ((local_10 < 0x169) && (0x10e < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_4 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  long_multiply(0x7ff,0);
  local_6 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  long_multiply(0x7ff,0);
  uVar1 = long_remainder_unsigned(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  rotation_matrix = local_4 + 0x800;
  rotation_matrix_p2 = local_6 + 0x800;
  rotation_matrix_p4 = 0x800 - local_6;
  rotation_matrix_p6 = local_4 + 0x800; }
 return;
/* ==== F78E6 F703:08B6 get_rotation_XX */
undefined2 get_rotation_XX(void)
 return rotation_matrix;
/* ==== F78F5 F703:08C5 get_rotation_XY */
undefined2 get_rotation_XY(void)
 return rotation_matrix_p2;
/* ==== F7904 F703:08D4 get_rotation_YX */
undefined2 get_rotation_YX(void)
 return rotation_matrix_p4;
/* ==== F7913 F703:08E3 get_rotation_YY */
undefined2 get_rotation_YY(void)
 return rotation_matrix_p6;
/* ==== F7922 F703:08F2 write_rotation_hw (no caller found) */
void write_rotation_hw(void)
 
 uVar1 = get_rotation_XX();
 io_board_write(0xf3,0x99,-0x5c,uVar1);
 uVar1 = get_rotation_XY();
 io_board_write(0xf3,0x98,-0x5c,uVar1);
 uVar1 = get_rotation_YX();
 io_board_write(0xf3,0x9d,-0x58,uVar1);
 uVar1 = get_rotation_YY();
 io_board_write(0xf3,0x9c,-0x58,uVar1);
 return;
/* ==== F7981 F703:0951 write_no_rotation_hw (no caller found) */
void write_no_rotation_hw(void)
 io_board_write(0xf3,0x99,-0x5c,0xfff);
 io_board_write(0xf3,0x98,-0x5c,0x800);
 io_board_write(0xf3,0x9d,-0x58,0x800);
 io_board_write(0xf3,0x9c,-0x58,0xfff);
 return;
/* ==== F79DC F79D:000C eos_magnification_hw */
void eos_magnification_hw(uint param_1)
 
 if ((param_1 >> 8 == 0xd) && (magnification = (byte)param_1, 0x87 < (byte)param_1)) {
  magnification = 0x87; }
 if (param_1 >> 8 == 0x2d) {
  local_6 = (uint)magnification + (int)(char)(byte)param_1;
  if (local_6 < 0) {
   local_6 = 0; }
  if (0x87 < local_6) {
   local_6 = 0x87; }
  magnification = (byte)local_6; }
 eos_magnification_limits_hw();
 write_scan_offsets_hw();
 write_scan_fine_tables_hw();
 return;
/* ==== F7A5F F79D:008F eos_magnification_shadow */
void eos_magnification_shadow(uint param_1)
 
 if ((param_1 >> 8 == 0xd) && (magnification = (byte)param_1, 0x87 < (byte)param_1)) {
  magnification = 0x87; }
 if (param_1 >> 8 == 0x2d) {
  local_6 = (uint)magnification + (int)(char)(byte)param_1;
  if (local_6 < 0) {
   local_6 = 0; }
  if (0x87 < local_6) {
   local_6 = 0x87; }
  magnification = (byte)local_6; }
 eos_magnification_limits_shadow();
 empty_F5172();
 empty_F50B1();
 return;
/* ==== F7AE2 F79D:0112 eos_kV_hw (no caller found) */
void eos_kV_hw(uint param_1)
 if ((param_1 & 0xff00) == 0) {
  kV_index = (byte)param_1; }
 else {
  if ((param_1 == 0x2001) && (kV_index != 0)) {
   kV_index = kV_index - 1; }
  if ((param_1 == 0x2000) && (kV_index < 0x36)) {
   kV_index = kV_index + 1; } }
 stig_table_lock = 0xff;
 AFC_table_lock = 0xff;
 empty_F7DD2();
 eos_lens_reset_hw('\x01');
 eos_lens_currents_hw();
 calc_focus_distance_hw();
 eos_magnification_limits_hw();
 write_scan_offsets_hw();
 write_scan_fine_tables_hw();
 eos_stig_rotation_hw();
 eos_AFC_alignment_hw();
 calc_focus_distance_hw();
 return;
/* ==== F7B68 F7AE:0088 eos_kV_shadow */
void eos_kV_shadow(uint param_1)
 if ((param_1 & 0xff00) == 0) {
  kV_index = (byte)param_1; }
 else {
  if ((param_1 == 0x2001) && (kV_index != 0)) {
   kV_index = kV_index - 1; }
  if ((param_1 == 0x2000) && (kV_index < 0x36)) {
   kV_index = kV_index + 1; } }
 stig_table_lock = 0xff;
 AFC_table_lock = 0xff;
 empty_F7DDE();
 eos_lens_reset_shadow('\x01');
 eos_lens_currents_shadow();
 calc_focus_distance();
 eos_magnification_limits_shadow();
 empty_F5172();
 empty_F50B1();
 eos_stig_rotation_shadow();
 eos_AFC_alignment_shadow();
 calc_focus_distance();
 return;
/* ==== F7BEE F7BE:000E eos_lens_reset_hw */
void eos_lens_reset_hw(char param_1)
 lens_reset_count = 0;
 if (param_1 == '\x01') {
  empty_F7DD2();
  empty_F7DBA();
  AFC = 0x800;
  io_board_write(0xf0,8,'(',0x800);
  eos_lens_currents_hw();
  calc_focus_distance_hw();
  set_ACC_REF_from_kV_unused(); }
 return;
/* ==== F7C3E F7BE:005E eos_lens_reset_shadow */
void eos_lens_reset_shadow(char param_1)
 lens_reset_count = 0;
 if (param_1 == '\x01') {
  empty_F7DDE();
  empty_F7DC6();
  AFC = 0x800;
  eos_lens_currents_shadow();
  calc_focus_distance();
  count_lens_resets(); }
 return;
/* ==== F7C7A F7C7:000A set_ACC_REF_from_kV_unused */
void set_ACC_REF_from_kV_unused(void)
 
 local_4 = *(uint *)((uint)kV_index * 2 + 0x2e);
 uVar1 = local_4 >> 7;
 bVar2 = (byte)uVar1 * -2 + 0x50;
 lens_reset_count = lens_reset_count + 1;
 if (lens_reset_count < (byte)uVar1) {
  local_4 = local_4 + (uint)lens_reset_count * -0x80; }
 else {
  if (lens_reset_count < 0x4f) {
   local_4 = (((uint)lens_reset_count - (uVar1 & 0xff)) - (uint)bVar2) * 0x80; }
  if ((uint)lens_reset_count < (uVar1 & 0xff) + (uint)bVar2) {
   local_4 = 0; } }
 io_board_write(0xf0,1,' ',local_4);
 return;
/* ==== F7D24 F7C7:00B4 count_lens_resets */
void count_lens_resets(void)
 lens_reset_count = lens_reset_count + '\x01';
 return;
/* ==== F7DBA F7DB:000A empty_F7DBA */
undefined2 empty_F7DBA(void)
 return 0x40;
/* ==== F7DC6 F7DB:0016 empty_F7DC6 */
undefined2 empty_F7DC6(void)
 return 0x40;
/* ==== F7DD2 F7DD:0002 empty_F7DD2 */
undefined2 empty_F7DD2(void)
 return 0x40;
/* ==== F7DDE F7DD:000E empty_F7DDE */
undefined2 empty_F7DDE(void)
 return 0x40;
/* ==== F7DEA F7DE:000A eos_AFC_alignment_hw */
void eos_AFC_alignment_hw(void)
 
 if (AFC_table_lock == -1) {
  if (kV_index < 0x15) {
   local_3 = 0; }
  else if (kV_index < 0x1b) {
   local_3 = 1; }
  else {
   local_3 = 2; }
  if (focus_distance < 100) {
   local_4 = 0; }
  else if (focus_distance < 0x104) {
   local_4 = 1; }
  else {
   local_4 = 2; }
  val_91_AFC_align_X = *(byte *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x540c);
  val_92_AFC_align_Y = *(byte *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x540d);
  io_board_write(0xf1,0x75,'\0',(uint)val_91_AFC_align_X);
  io_board_write(0xf1,0x74,'\0',(uint)val_92_AFC_align_Y); }
 return;
/* ==== F7EA2 F7DE:00C2 eos_AFC_alignment_shadow */
void eos_AFC_alignment_shadow(void)
 
 if (AFC_table_lock == -1) {
  if (kV_index < 0x15) {
   local_3 = 0; }
  else if (kV_index < 0x1b) {
   local_3 = 1; }
  else {
   local_3 = 2; }
  if (focus_distance < 100) {
   local_4 = 0; }
  else if (focus_distance < 0x104) {
   local_4 = 1; }
  else {
   local_4 = 2; }
  val_91_AFC_align_X = *(u8 *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x540c);
  val_92_AFC_align_Y = *(u8 *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x540d); }
 return;
/* ==== F7F2C F7F2:000C eos_stig_rotation_hw */
void eos_stig_rotation_hw(void)
 
 if (stig_table_lock == -1) {
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  uVar4 = fp_to_int();
  iVar1 = D_6B0C - (int)uVar4;
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  fp_to_int();
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  uVar4 = fp_to_int();
  iVar2 = (int)uVar4;
  stig_table_word_1 = iVar1 - iVar2;
  if (0xfff < iVar1 - iVar2) {
   stig_table_word_1 = 0xfff; }
  if (iVar1 - iVar2 < 0) {
   stig_table_word_1 = 0; }
  stig_X = stig_table_word_1 + 0x80c3;
  if (0xfff < stig_table_word_1 + -0x7f3d) {
   stig_X = 0xfff; }
  if (stig_table_word_1 + -0x7f3d < 0) {
   stig_X = 0; }
  iVar1 = stig_Y - stig_table_word_2;
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  uVar4 = fp_to_int();
  iVar2 = D_6B0E - (int)uVar4;
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  fp_to_int();
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  uVar4 = fp_to_int();
  iVar3 = (int)uVar4;
  stig_table_word_2 = iVar2 - iVar3;
  if (0xfff < iVar2 - iVar3) {
   stig_table_word_2 = 0xfff; }
  if (iVar2 - iVar3 < 0) {
   stig_table_word_2 = 0; }
  stig_Y = stig_table_word_2 + iVar1; }
 io_board_write(0xf0,0xd,',',stig_X);
 io_board_write(0xf0,0xc,',',stig_Y);
 return;
/* ==== F83E4 F7F2:04C4 eos_stig_rotation_shadow */
void eos_stig_rotation_shadow(void)
 
 if (stig_table_lock == -1) {
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  uVar4 = fp_to_int();
  iVar1 = D_6340 - (int)uVar4;
  uStack0006 = 0xf9c6;
  uStack0004 = 0x85ea;
  fp_int_to_float_mem();
  uStack000c = 0xf9c6;
  uStack000a = 0x85f7;
  fp_long_to_float();
  uStack0014 = 0xf9c6;
  uStack0012 = 0x85fc;
  fp_mul_f();
  uStack0018 = 0xf9c6;
  uStack0016 = 0x8606;
  fp_long_to_float();
  uStack0020 = 0xf9c6;
  uStack001e = 0x860b;
  fp_div_f();
  uStack0024 = 0xf9c6;
  uStack0022 = 0x8610;
  fp_to_int();
  uStack0028 = 0xf9c6;
  uStack0026 = 0x8641;
  fp_int_to_float_mem();
  uStack002e = 0xf9c6;
  uStack002c = 0x864e;
  fp_long_to_float();
  uStack0036 = 0xf9c6;
  uStack0034 = 0x8653;
  fp_mul_f();
  uStack003a = 0xf9c6;
  uStack0038 = 0x865f;
  fp_long_to_float();
  uStack0042 = 0xf9c6;
  uStack0040 = 0x8664;
  fp_div_f();
  uStack0046 = 0xf9c6;
  uStack0044 = 0x8669;
  uVar4 = fp_to_int();
  iVar2 = (int)uVar4;
  stig_table_word_1 = iVar1 - iVar2;
  if (0xfff < iVar1 - iVar2) {
   stig_table_word_1 = 0xfff; }
  if (iVar1 - iVar2 < 0) {
   stig_table_word_1 = 0; }
  stig_X = stig_table_word_1 + -0x7a85;
  if (0xfff < stig_table_word_1 + -0x7a85) {
   stig_X = 0xfff; }
  if (stig_table_word_1 + -0x7a85 < 0) {
   stig_X = 0; }
  iVar1 = stig_Y - stig_table_word_2;
  uStack004a = 0xf9c6;
  uStack0048 = 0x8708;
  fp_int_to_float_mem();
  uStack0050 = 0xf9c6;
  uStack004e = 0x8715;
  fp_long_to_float();
  uStack0058 = 0xf9c6;
  uStack0056 = 0x871a;
  fp_mul_f();
  uStack005c = 0xf9c6;
  uStack005a = 0x8724;
  fp_long_to_float();
  uStack0064 = 0xf9c6;
  uStack0062 = 0x8729;
  fp_div_f();
  uStack0068 = 0xf9c6;
  uStack0066 = 0x872e;
  uVar4 = fp_to_int();
  iVar2 = D_6342 - (int)uVar4;
  uStack006c = 0xf9c6;
  uStack006a = 0x8793;
  fp_int_to_float_mem();
  uStack0072 = 0xf9c6;
  uStack0070 = 0x87a0;
  fp_long_to_float();
  uStack007a = 0xf9c6;
  uStack0078 = 0x87a5;
  fp_mul_f();
  uStack007e = 0xf9c6;
  uStack007c = 0x87af;
  fp_long_to_float();
  uStack0086 = 0xf9c6;
  uStack0084 = 0x87b4;
  fp_div_f();
  uStack008a = 0xf9c6;
  uStack0088 = 0x87b9;
  fp_to_int();
  uStack008e = 0xf9c6;
  uStack008c = 0x87ea;
  fp_int_to_float_mem();
  uStack0094 = 0xf9c6;
  uStack0092 = 0x87f7;
  fp_long_to_float();
  uStack009c = 0xf9c6;
  uStack009a = 0x87fc;
  fp_mul_f();
  uStack00a0 = 0xf9c6;
  uStack009e = 0x8808;
  fp_long_to_float();
  uStack00a8 = 0xf9c6;
  uStack00a6 = 0x880d;
  fp_div_f();
  uStack00ac = 0xf9c6;
  uStack00aa = 0x8812;
  uVar4 = fp_to_int();
  iVar3 = (int)uVar4;
  stig_table_word_2 = iVar2 - iVar3;
  if (0xfff < iVar2 - iVar3) {
   stig_table_word_2 = 0xfff; }
  if (iVar2 - iVar3 < 0) {
   stig_table_word_2 = 0; }
  stig_Y = stig_table_word_2 + iVar1; }
 return;
/* ==== F8874 F887:0004 eos_magnification_limits_hw */
/* WARNING: Removing unreachable block (ram,0x000f89f0) */
void eos_magnification_limits_hw(void)
 
 bVar6 = 0;
 if (focus_distance < 0x1c2) {
  bVar6 = 5; }
 if (focus_distance < 300) {
  bVar6 = 9; }
 if (focus_distance < 0xb4) {
  bVar6 = 0xe; }
 if (focus_distance < 0x6e) {
  bVar6 = 0x12; }
 if (magnification < bVar6) {
  magnification = bVar6; }
 bVar6 = magnification >> 5;
 bVar1 = false;
 local_4 = bVar6;
LAB_f000_895d:
 while( true ) {
  if (bVar1) {
   iVar4 = 0;
   uVar3 = 1000;
   long_multiply(0x79e,0);
   long_divide_unsigned(uVar3,iVar4);
   fp_long_to_float();
   fp_mul_data_f();
   uVar2 = fp_to_int();
   uVar3 = (uint)uVar2;
   if (0xfff < uVar3) {
    local_4 = local_4 - 1;
    uVar3 = uVar3 / 10; }
   if ((uVar3 < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1; }
   uVar2 = long_multiply(in_stack_0000fff8,0);
   if (0x8d06db < uVar2) {
    local_4 = local_4 - 1; }
   scan_range = (byte)(local_4 + 1) & 3;
   uVar5 = 0;
   uVar3 = 0x50;
   io_board_write(0xf1,0x50,'\0',local_4 + 1 & 3);
   io_board_write(0xf1,0x40,'`',uVar5);
   io_board_write(0xf1,0x41,'`',uVar5);
   io_board_write(0xf3,0x94,-0x60,uVar3);
   io_board_write(0xf3,0x95,-0x60,uVar3);
   return; }
  in_stack_0000fff8 = (uint)(0xd800 / (ulong)*(byte *)((magnification & 0x1f) + 0xe));
  if (local_4 < bVar6) {
   in_stack_0000fff8 = in_stack_0000fff8 / 10; }
  if (bVar6 < local_4) {
   in_stack_0000fff8 = in_stack_0000fff8 * 10; }
  if (bVar6 == 4) {
   in_stack_0000fff8 = in_stack_0000fff8 / 10; }
  if (0x198 < in_stack_0000fff8) goto LAB_f000_8952;
  if (2 < local_4) break;
  local_4 = local_4 + 1; }
 local_4 = 3;
 goto LAB_f000_8959;
LAB_f000_8952:
 if (in_stack_0000fff8 < 0xfff) {
LAB_f000_8959:
  bVar1 = true; }
 goto LAB_f000_895d;
/* ==== F8A72 F887:0202 eos_magnification_limits_shadow */
/* WARNING: Removing unreachable block (ram,0x000f8bee) */
void eos_magnification_limits_shadow(void)
 
 bVar5 = 0;
 if (focus_distance < 0x1c2) {
  bVar5 = 5; }
 if (focus_distance < 300) {
  bVar5 = 9; }
 if (focus_distance < 0xb4) {
  bVar5 = 0xe; }
 if (focus_distance < 0x6e) {
  bVar5 = 0x12; }
 if (magnification < bVar5) {
  magnification = bVar5; }
 bVar5 = magnification >> 5;
 bVar1 = false;
 local_4 = bVar5;
LAB_f000_8b5b:
 while( true ) {
  if (bVar1) {
   iVar4 = 0;
   uVar3 = 1000;
   long_multiply(0x79e,0);
   long_divide_unsigned(uVar3,iVar4);
   fp_long_to_float();
   fp_mul_data_f();
   uVar2 = fp_to_int();
   local_a = (uint)uVar2;
   if (0xfff < local_a) {
    local_4 = local_4 - 1;
    local_a = local_a / 10; }
   if ((local_a < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1; }
   uVar2 = long_multiply(in_stack_0000fff8,0);
   if (0x8d06db < uVar2) {
    local_4 = local_4 - 1; }
   scan_range = local_4 + 1 & 3;
   return; }
  in_stack_0000fff8 = (uint)(0xd800 / (ulong)*(byte *)((magnification & 0x1f) + 0xe));
  if (local_4 < bVar5) {
   in_stack_0000fff8 = in_stack_0000fff8 / 10; }
  if (bVar5 < local_4) {
   in_stack_0000fff8 = in_stack_0000fff8 * 10; }
  if (bVar5 == 4) {
   in_stack_0000fff8 = in_stack_0000fff8 / 10; }
  if (0x198 < in_stack_0000fff8) goto LAB_f000_8b50;
  if (2 < local_4) break;
  local_4 = local_4 + 1; }
 local_4 = 3;
 goto LAB_f000_8b57;
LAB_f000_8b50:
 if (in_stack_0000fff8 < 0xfff) {
LAB_f000_8b57:
  bVar1 = true; }
 goto LAB_f000_8b5b;
/* ==== F8C14 F8C1:0004 eos_lens_currents_hw */
void eos_lens_currents_hw(void)
 
 if (kV_index < 10) {
  local_11 = '\x02';
  if (0x96f < OL) {
   if (kV_index < 5) {
    local_11 = '\x03'; }
   else {
    local_11 = '\t'; } }
  if (0xc39 < OL) {
   if (kV_index < 5) {
    local_11 = '\b' - kV_index; }
   else if (kV_index < 7) {
    local_11 = '\v'; }
   else {
    local_11 = '\n'; } }
  goto LAB_f000_8cbf; }
 if (kV_index < 0x2b) {
  if (0x96f < OL) {
   local_11 = '\f';
   goto LAB_f000_8cbf; }
  if (0x19 < kV_index) {
   local_11 = '\x01';
   goto LAB_f000_8cbf; } }
 else {
  if (OL < 0x970) {
   local_11 = '\0';
   goto LAB_f000_8cbf; }
  if (kV_index < 0x31) {
   local_11 = '\t';
   goto LAB_f000_8cbf; }
  if (kV_index < 0x34) {
   local_11 = '\x03';
   goto LAB_f000_8cbf; } }
 local_11 = '\x02';
LAB_f000_8cbf:
 if (AFC < 0x801) {
  local_10 = -((0x800 - AFC) / 0x18); }
 else {
  local_10 = (AFC - 0x800) / 0x18; }
 local_10 = (OL - WD_zero_offset) + local_10;
 uVar3 = long_multiply(local_10,0);
 uVar4 = long_multiply(100,0);
 local_4 = (int)((ulong)uVar3 >> 0x10);
 local_6 = (uint)uVar3;
 iVar2 = (int)((ulong)uVar4 >> 0x10);
 uVar1 = (uint)uVar4;
 if (local_11 == '\b') {
  iVar2 = local_4 + iVar2 + (uint)CARRY2(local_6,uVar1); }
 else {
  iVar2 = (local_4 - iVar2) - (uint)(local_6 < uVar1); }
 fp_ulong_to_float();
 fp_mul_mem_f();
 scan_widths = iVar2;
 scan_widths_p2 = uVar1;
 return;
/* ==== F8D87 F8C1:0177 eos_lens_currents_shadow */
void eos_lens_currents_shadow(void)
 
 if (kV_index < 10) {
  local_11 = '\x02';
  if (0x96f < OL) {
   if (kV_index < 5) {
    local_11 = '\x03'; }
   else {
    local_11 = '\t'; } }
  if (0xc39 < OL) {
   if (kV_index < 5) {
    local_11 = '\b' - kV_index; }
   else if (kV_index < 7) {
    local_11 = '\v'; }
   else {
    local_11 = '\n'; } }
  goto LAB_f000_8e32; }
 if (kV_index < 0x2b) {
  if (0x96f < OL) {
   local_11 = '\f';
   goto LAB_f000_8e32; }
  if (0x19 < kV_index) {
   local_11 = '\x01';
   goto LAB_f000_8e32; } }
 else {
  if (OL < 0x970) {
   local_11 = '\0';
   goto LAB_f000_8e32; }
  if (kV_index < 0x31) {
   local_11 = '\t';
   goto LAB_f000_8e32; }
  if (kV_index < 0x34) {
   local_11 = '\x03';
   goto LAB_f000_8e32; } }
 local_11 = '\x02';
LAB_f000_8e32:
 if (AFC < 0x801) {
  local_10 = -((0x800 - AFC) / 0x18); }
 else {
  local_10 = (AFC - 0x800) / 0x18; }
 local_10 = (OL - WD_zero_offset) + local_10;
 uVar3 = long_multiply(local_10,0);
 uVar4 = long_multiply(100,0);
 local_4 = (int)((ulong)uVar3 >> 0x10);
 local_6 = (uint)uVar3;
 iVar2 = (int)((ulong)uVar4 >> 0x10);
 uVar1 = (uint)uVar4;
 if (local_11 == '\b') {
  iVar2 = local_4 + iVar2 + (uint)CARRY2(local_6,uVar1); }
 else {
  iVar2 = (local_4 - iVar2) - (uint)(local_6 < uVar1); }
 fp_ulong_to_float();
 fp_mul_mem_f();
 scan_widths = iVar2;
 scan_widths_p2 = uVar1;
 return;
/* ==== F8EFA F8EF:000A pmt_law */
void pmt_law(undefined2 param_1,undefined1 *param_2,undefined1 *param_3)
 *param_3 = (u8)param_1;
 *param_2 = param_1._1_1_;
 return;
/* ==== F8F30 F8F3:0000 io_board_write */
undefined2 io_board_write(byte param_1,byte param_2,char param_3,uint param_4)
 
 uVar2 = (u8)param_4;
 if (param_3 != '\0') {
  param_4 = param_4 >> 8; }
 bVar3 = param_1 & 7 | 0x10;
 bVar4 = param_1 & 7 | 0x20;
 bVar5 = param_1 & 7 | 0x30;
 out(8,param_2 | 2);
 out(10,bVar5);
 out(10,bVar5);
 bVar1 = false;
 while (!bVar1) {
  out(10,bVar3);
  bVar1 = true; }
 out(10,bVar5);
 out(10,bVar5);
 out(8,(u8)param_4);
 out(10,bVar5);
 out(10,bVar5);
 bVar1 = false;
 while (!bVar1) {
  out(10,bVar4);
  bVar1 = true; }
 out(10,bVar5);
 out(10,bVar5);
 out(8,param_2);
 out(10,bVar5);
 out(10,bVar5);
 bVar1 = false;
 while (!bVar1) {
  out(10,bVar3);
  bVar1 = true; }
 out(10,bVar5);
 out(10,bVar5);
 out(8,uVar2);
 out(10,bVar5);
 out(10,bVar5);
 bVar1 = false;
 while (!bVar1) {
  out(10,bVar4);
  bVar1 = true; }
 out(10,bVar5);
 out(10,bVar5);
 if (param_3 != '\0') {
  out(10,bVar5);
  out(10,bVar5);
  out(8,param_3);
  bVar1 = false;
  while (!bVar1) {
   out(10,bVar3);
   bVar1 = true; }
  out(10,bVar5);
  out(10,bVar5); }
 out(8,0xff);
 out(10,0xff);
 return 0xff;
/* ==== F9070 F907:0000 queue_message */
undefined2 queue_message(byte param_1,undefined4 param_2)
 
 local_3 = 0xff;
 if (rx_write < rx_read) {
  cVar1 = -rx_write; }
 else {
  cVar1 = -0x80 - rx_write; }
 local_4 = rx_read + cVar1;
 uVar3 = 0;
 if (local_4 == 0) {
  local_4 = 0x7f; }
 if (local_4 < 3) {
  local_3 = 0x80; }
 else {
  bVar2 = tx_space();
  uVar3 = xo_AH;
  if (param_1 <= bVar2) {
   local_4 = tx_write;
   *(byte *)(tx_write + 0x5438) = param_1;
   for (local_5 = 0; local_5 < param_1; local_5 = local_5 + 1) {
    local_4 = local_4 + 1;
    if (local_4 == 0x80) {
     local_4 = 0; }
    uVar3 = 0;
    *(u8 *)(local_4 + 0x5438) = *(u8 *)((int)param_2 + (uint)local_5); }
   local_4 = local_4 + 1;
   if (local_4 == 0x80) {
    local_4 = 0; }
   local_3 = 0;
   tx_write = local_4; } }
 return C11(uVar3,local_3);
/* ==== F9124 F912:0004 tx_space */
char tx_space(void)
 
 if (tx_write < tx_read) {
  cVar1 = -tx_write; }
 else {
  cVar1 = -0x80 - tx_write; }
 local_3 = tx_read + cVar1;
 if (local_3 == 0) {
  local_3 = 0x80; }
 if (local_3 < 2) {
  local_3 = '\0'; }
 else {
  local_3 = local_3 - 2; }
 return local_3;
/* ==== F916E F912:004E isr_serial_tx (no caller found) */
undefined4 isr_serial_tx(void)
 
 local_3 = 0;
 bVar1 = in(0xf816);
 out(0xf816,bVar1 | 2);
 if (bus_timer_on != '\0') {
  out(6,0);
  out(0xf812,0x35);
  bus_ticks = bus_ticks - 1;
  if (bus_ticks == 0) {
   bus_timer_on = '\0';
   if (bus_state == -0x10) {
    tx_read = bus_index_2;
LAB_f000_91bf:
    bus_state = -4; }
   else if (bus_state == -2) {
    bus_state = -6; }
   else if (bus_state == -0xd) {
    bus_retries = bus_retries + 1;
    if (bus_retries < 0xb) goto LAB_f000_91bf;
    bus_state = -6;
    bus_retries = 1; }
   else if (bus_state == -5) {
    if (bus_candidate < 0x60) {
     if (bus_candidate == 0) goto LAB_f000_921d; }
    else {
     bus_state = -2;
     bus_candidate = 0;
     bus_retries = 1;
     bus_index = 0; } }
   else {
LAB_f000_921d:
    bus_next = 0xff;
    bus_state = -6;
    bus_candidate = 0;
    bus_index = 0;
    bus_index_2 = 0; }
   rx_length = 0xff;
   rx_index = rx_write;
   checksum = '\0'; }
LAB_f000_94bd:
  out(0xf810,local_3);
  bVar1 = in(0xf816);
  bVar1 = bVar1 & 0xfd;
  uVar2 = 0xf816;
  goto LAB_f000_94cd; }
 if (bus_ticks == 0) {
  out(0xf812,0x31);
  bus_byte_number = '\0';
  goto LAB_f000_925c; }
 if ((1 < bus_ticks) && (bus_ticks < 3)) {
  out(6,1);
  if (bus_state == -2) {
   local_3 = *(byte *)(bus_index + 0x54be);
   bus_next = *(u8 *)(bus_index + 0x54be);
   if (*(char *)(bus_index + 0x54be) != '\0') {
    if (bus_byte_number == '\0') {
     bus_ticks = bus_ticks - 1;
LAB_f000_92ca:
     bus_index = bus_index + 1; }
    goto LAB_f000_92ce; }
   local_3 = 0xfe;
   bus_state = -4;
   bus_ticks = 0;
   bus_retries = 1; }
  else if (bus_state == -5) {
   if (bus_byte_number == '\0') {
    bus_ticks = bus_ticks - 1;
    local_3 = 0xfb; }
   else {
    if (*(char *)(bus_index + 0x54be) != '\0') {
     local_3 = *(byte *)(bus_index + 0x54be);
     goto LAB_f000_92ca; }
    local_3 = bus_candidate + 0x21;
    bus_candidate = bus_candidate + 1;
    if (0x5f < bus_candidate) {
     local_3 = 0xfd; } }
LAB_f000_92ce:
   bus_byte_number = bus_byte_number + '\x01'; }
  else if ((bus_state == -3) || (bus_state == -0xb)) {
   local_3 = my_address; }
  else if (bus_state == -6) {
   local_3 = 0xfa; }
  else if (bus_state == -4) {
   local_3 = bus_candidate; }
  else if (bus_state == -0xf) {
   bVar1 = bus_ticks - 1;
   if (bus_byte_number == '\0') {
    local_3 = 0xf1;
    bus_index = *(char *)(tx_read + 0x5438) + 2;
    bus_index_2 = tx_read;
    checksum = '\0';
    bus_ticks = bVar1; }
   else if (bus_index == 0) {
    local_3 = -checksum; }
   else {
    checksum = checksum + *(char *)(bus_index_2 + 0x5438);
    local_3 = *(byte *)(bus_index_2 + 0x5438);
    bus_index_2 = bus_index_2 + 1;
    bus_ticks = bVar1;
    if (0x7f < bus_index_2) {
     bus_index_2 = 0; } }
   bus_byte_number = bus_byte_number + '\x01';
   bus_index = bus_index - 1; }
  else if (bus_state == -7) {
   local_3 = 0xf9; }
LAB_f000_925c:
  bus_ticks = bus_ticks + 1;
  goto LAB_f000_94bd; }
 bus_ticks = bus_ticks + 1;
 if (bus_ticks < 5) goto LAB_f000_94bd;
 out(6,0);
 if (bus_state == -6) {
  if (my_address == 0x20) {
   bus_ticks = 0;
   bus_timer_on = '\0';
   if (bus_retries == 0) {
    bus_state = -5;
    bus_index = 1; }
   else {
    bus_retries = bus_retries + 1;
    if (bus_retries < 0xb) {
     bus_state = -2;
     bus_index = 0; }
    else {
     bus_retries = 0; } } }
  else {
   bus_timer_on = '\x01';
   bus_ticks = 0x65; }
  bus_candidate = 0;
LAB_f000_944b:
  bVar1 = in(0xf816);
  bVar1 = bVar1 & 0xfd;
  uVar2 = 0xf816; }
 else {
  if (bus_state == -5) {
   bus_ticks = 0xb;
LAB_f000_9462:
   bus_timer_on = '\x01';
   goto LAB_f000_944b; }
  if (bus_state == -2) {
   bus_ticks = 0x33;
   goto LAB_f000_9462; }
  if (bus_state == -4) {
   bus_state = -0xd;
   bus_timer_on = '\x01';
   bus_ticks = 0xb;
   goto LAB_f000_944b; }
  if (bus_state == -0xf) {
   bus_ticks = 0xb;
   bus_state = -0x10;
   goto LAB_f000_9462; }
  if (bus_state == -7) {
   bus_state = -0xd; }
  bVar1 = 0x35;
  uVar2 = 0xf812; }
 out(uVar2,bVar1);
 bVar1 = 0;
 uVar2 = 0xf810;
LAB_f000_94cd:
 out(uVar2,bVar1);
 out(0xf800,0x26);
 return C22(in_DX,in_AX);
/* ==== F94E0 F912:03C0 isr_serial_rx (no caller found) */
undefined4 isr_serial_rx(void)
 
 uVar1 = in(0xf810);
 ((u8 *)&rx_ring)[rx_index] = uVar1;
 bVar2 = in(0xf812);
 if ((bVar2 & 0x38) != 0) {
  out(0xf812,0x35);
  rx_index = rx_write;
  ((u8 *)&rx_ring)[rx_write] = 0; }
 out(0xf800,0x26);
 checksum = checksum + ((u8 *)&rx_ring)[rx_index];
 if (bus_timer_on != '\0') {
  bus_ticks = bus_ticks + '\x01'; }
 if (((rx_index == rx_write) && (rx_length == 0xff)) &&
  (((u8 *)&rx_ring)[rx_index] != '\0')) {
  checksum = '\0';
  bus_ticks = '3';
  bus_timer_on = '\x01';
  if ((((u8 *)&rx_ring)[rx_index] == -6) && (bus_state != -0xc)) {
   bus_candidate = 0;
   bus_index = 0;
   bus_index_2 = '\0';
   if (my_address == ' ') {
    bus_state = -6;
LAB_f000_95a7:
    bus_ticks = '\0';
    bus_timer_on = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   else if (bus_retries == '\0') {
    bus_state = -0xb; }
   else {
    bus_state = -3; } }
  else if (bus_state == -0xd) {
   if (((u8 *)&rx_ring)[rx_index] == my_address) {
    if (tx_read == tx_write) {
     bus_state = -4; }
    else {
     bus_state = -0xf; }
    bus_ticks = '\0';
    bus_timer_on = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   else if (((u8 *)&rx_ring)[rx_index] == -0xf) {
    bus_state = -0xc; }
LAB_f000_962b:
   bus_retries = '\x01'; }
  else if (bus_state == -3) {
   if (((u8 *)&rx_ring)[rx_index] == my_address) {
    if (bus_index_2 != my_address) {
     bus_index_2 = my_address;
     goto LAB_f000_95a7; } }
   else if (((u8 *)&rx_ring)[rx_index] == -2) {
LAB_f000_9676:
    bus_state = -0xd; }
   else if (bus_index_2 != my_address) {
    bus_candidate = ((u8 *)&rx_ring)[rx_index]; } }
  else if (bus_state == -0xb) {
   if ((((u8 *)&rx_ring)[rx_index] == -5) && (bus_index != 0xfd)) {
    bus_index = 0xfb; }
   else if ((bus_index == 0xfb) &&
       (bus_index = 0, ((u8 *)&rx_ring)[rx_index] == my_address)) {
    bus_ticks = '\0';
    bus_timer_on = '\0';
    bus_index = 0xfd;
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   if (((u8 *)&rx_ring)[rx_index] == -3) {
    bus_state = -3;
    goto LAB_f000_962b; } }
  else if (bus_state == -5) {
   if (bus_candidate == 0) {
    if (((u8 *)&bus_byte_number)[bus_index] !=
      ((u8 *)&rx_ring)[rx_index]) {
     bus_index = bus_index - 1; } }
   else if ((uint)(byte)((u8 *)&rx_ring)[rx_index] == bus_candidate + 0x20) {
    *(u8 *)(bus_index + 0x54be) = ((u8 *)&rx_ring)[rx_index];
    bus_index = bus_index + 1;
    *(u8 *)(bus_index + 0x54be) = 0; }
   bus_ticks = '\0';
   bus_timer_on = '\0'; }
  else {
   if (bus_state == -0x10) {
LAB_f000_9785:
    bus_state = -4;
    goto LAB_f000_95a7; }
   if (bus_state == -0xc) {
    rx_left = ((u8 *)&rx_ring)[rx_index] + '\x01';
    rx_length = ((u8 *)&rx_ring)[rx_index];
    checksum = ((u8 *)&rx_ring)[rx_index]; }
   else if (bus_state == -0xe) {
    if ((((u8 *)&rx_ring)[rx_index] == -0xf) && (bus_byte_number != -0xc)) {
     bus_byte_number = -0xf; }
    else if (bus_byte_number == -0xf) {
     bus_byte_number = -0xc;
     rx_left = ((u8 *)&rx_ring)[rx_index] + '\x01'; }
    else {
     if (bus_byte_number != -0xc) {
      if (((u8 *)&rx_ring)[rx_index] != my_address) goto LAB_f000_9676;
      if (tx_read != tx_write) {
       bus_state = -0xf;
       goto LAB_f000_95a7; }
      goto LAB_f000_9785; }
     if (rx_left == '\0') {
      rx_length = 0xff;
      rx_index = rx_write;
      checksum = '\0';
      ((u8 *)&rx_ring)[rx_write] = 0;
      bus_byte_number = '\0'; }
     rx_left = rx_left + -1; } }
   else if (bus_state == -2) {
    bus_ticks = '\0';
    bus_timer_on = '\0';
    bus_candidate = ((u8 *)&rx_ring)[rx_index];
    if (((u8 *)&rx_ring)[rx_index] != *(char *)(bus_index + 0x54be)) {
     bus_state = -6;
     bus_candidate = 0;
     bus_index_2 = '\0'; } } } }
 if (rx_length < 0x41) {
  if (rx_left == '\0') {
   if (((checksum == '\0') && (3 < rx_space)) && (rx_full == '\0')) {
    rx_write = rx_index;
    bus_state = -0xe; }
   else {
    bus_ticks = '\0';
    bus_state = -7;
    bus_timer_on = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd);
    rx_full = '\0'; }
   rx_length = 0xff;
   rx_index = rx_write;
   checksum = '\0';
   ((u8 *)&rx_ring)[rx_write] = 0; } }
 else {
  if (rx_length == 0xff) goto LAB_f000_9951;
  if (rx_left == '\0') {
   rx_length = 0xff;
   rx_index = rx_write;
   checksum = '\0';
   ((u8 *)&rx_ring)[rx_write] = 0;
   bus_state = -0xe; } }
 rx_left = rx_left + -1;
LAB_f000_9951:
 if (rx_length < 0x41) {
  if (rx_index < rx_read) {
   cVar3 = -rx_index; }
  else {
   cVar3 = -0x80 - rx_index; }
  rx_space = rx_read + cVar3;
  if (rx_space == 0) {
   rx_space = 0x7f; }
  if (rx_space < 3) {
   rx_full = '\x01'; }
  else {
   rx_index = rx_index + 1;
   if (rx_index == 0x80) {
    rx_index = 0; } } }
 return C22(in_DX,in_AX);
/* ==== F99A6 F99A:0006 message_waiting */
undefined1 message_waiting(void)
 
 local_3 = 0xff;
 if (rx_read != rx_write) {
  local_3 = 0; }
 return local_3;
/* ==== F99CA F99C:000A send_4_words */
void __cdecl16far
send_4_words(u8 param_1,u8 param_2,u8 param_3,u8 param_4)
 
 local_9 = param_1;
 local_7 = param_2;
 local_5 = param_3;
 local_3 = param_4;
 queue_message(8,(u8 *)C22(unaff_SS,&local_a));
 return;
/* ==== F9A20 F9A2:0000 send_2_words */
void send_2_words(undefined1 param_1,undefined1 param_2)
 
 local_7 = param_1;
 local_5 = param_2;
 queue_message(4,(u8 *)C22(unaff_SS,&local_8));
 return;
/* ==== F9A5E F9A5:000E receive_message */
undefined2 receive_message(undefined4 param_1)
 
 local_3 = 0;
 local_4 = message_waiting();
 uVar2 = C11(xo_AH,local_4);
 iVar4 = (int)param_1;
 uVar5 = (u16)((ulong)param_1 >> 0x10);
 if (local_4 == 0) {
  local_4 = ((u8 *)&rx_ring)[rx_read];
  while ((local_3 < local_4 && (rx_read != rx_write))) {
   rx_read = rx_read + 1;
   if (rx_read == 0x80) {
    rx_read = 0; }
   *(u8 *)(iVar4 + (uint)local_3) = ((u8 *)&rx_ring)[rx_read];
   local_3 = local_3 + 1; }
  iVar1 = (uint)xo_AH << 8;
  rx_read = rx_read + 1;
  if (rx_read == 0x80) {
   rx_read = 0; }
  local_5 = 0;
  for (local_3 = 1; uVar3 = (u8)((uint)iVar1 >> 8), local_3 <= local_4;
    local_3 = local_3 + 2) {
   iVar1 = C11(*(u8 *)(iVar4 + (uint)local_3 + -1),
           *(u8 *)(iVar4 + (uint)local_3));
   *(int *)(iVar4 + (uint)local_5 * 2 + 0x40) = iVar1;
   local_5 = local_5 + 1; } }
 else {
  for (local_3 = 0; local_3 < 0x41; local_3 = local_3 + 1) {
   uVar2 = (uint)local_3;
   *(u8 *)(iVar4 + uVar2) = 0; }
  for (local_3 = 0; uVar3 = (u8)(uVar2 >> 8), local_3 < 0x21; local_3 = local_3 + 1) {
   uVar2 = (uint)local_3 * 2;
   *(u16 *)(iVar4 + uVar2 + 0x40) = 0; } }
 return C11(uVar3,local_4);
/* ==== F9B70 F9B7:0000 send_1_word */
void send_1_word(undefined1 param_1)
 
 local_5 = param_1;
 queue_message(2,(u8 *)C22(unaff_SS,&local_6));
 return;
/* ==== F9BA2 F9BA:0002 init_rs485 */
byte init_rs485(char param_1)
 
 my_address = param_1;
 bus_candidate = 1;
 out(0xffe9,0x40);
 rx_index = 0;
 bus_index_2 = 0;
 rx_read = 0;
 rx_write = 0;
 tx_read = 0;
 tx_write = 0;
 rx_length = 0xff;
 in(0xf810);
 bus_state = 0xfa;
 bus_ticks = param_1 != ' ';
 if (bus_ticks) {
  out(6,0); }
 else {
  out(6,1); }
 bus_timer_on = bus_ticks;
 out(0xf814,0x4e);
 out(0xf812,0x35);
 vec_F9_off = 0xe;
 vec_F9_seg = 0xf916;
 vec_FE_off = 0;
 vec_FE_seg = 0xf94e;
 bVar1 = in(0xf816);
 out(0xf816,bVar1 & 0xfd);
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xbf);
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xfd);
 return bVar1 & 0xfd;
/* ==== F9C6D F9C6:000D fp_long_to_double_mem */
void fp_long_to_double_mem(void)
 fp_long_to_double_core();
 return;
/* ==== F9C94 F9C6:0034 fp_load_int */
void fp_load_int(void)
 fp_long_to_double_core();
 return;
/* ==== F9E4B F9C6:01EB fp_add_core_d */
void near fp_add_core_d(void)
 
 uVar14 = fp_exponents_d();
 iVar8 = (int)uVar14;
 cVar7 = (char)((uint)in_CX >> 8);
 if (iVar8 == 0x400) {
  if (((unaff_SI[3] & 0xf) == 0) &&
   ((in_BX != 0x400 || (((unaff_DI[3] & 0xf) == 0 && (cVar7 == (char)in_CX)))))) {
LAB_f000_9e78:
   FUN_f000_a2b2();
   return; } }
 else {
  if (in_BX != 0x400) {
   if (iVar8 != -0x3ff) {
    if (in_BX != -0x3ff) {
     iVar3 = iVar8;
     puVar10 = unaff_SI;
     if (iVar8 < in_BX) {
      in_CX = C11((char)in_CX,cVar7);
      iVar3 = in_BX;
      in_BX = iVar8;
      puVar10 = unaff_DI;
      unaff_DI = unaff_SI; }
     local_7 = (u8)puVar10[2];
     uStack_6 = (u8)(puVar10[2] >> 8);
     uStack_9 = (u8)puVar10[1];
     uStack_8 = (u8)(puVar10[1] >> 8);
     uVar1 = *puVar10;
     uStack_a = (u8)(uVar1 >> 8);
     if ((uint)(iVar3 - in_BX) < 0x36) {
      uVar4 = *(uint *)((int)unaff_DI + 5) & 0xfff | 0x1000;
      uVar6 = *(uint *)((int)unaff_DI + 3);
      uVar5 = *(uint *)((int)unaff_DI + 1);
      uVar9 = (uint)(byte)*unaff_DI << 8;
      uVar11 = iVar3 - in_BX;
      while (7 < uVar11) {
       uVar9 = C11((char)uVar5,(char)(uVar9 >> 8));
       uVar5 = C11((char)uVar6,(char)(uVar5 >> 8));
       uVar6 = C11((char)uVar4,(char)(uVar6 >> 8));
       uVar4 = uVar4 >> 8;
       uVar11 = uVar11 - 8; }
      for (; uVar11 != 0; uVar11 = uVar11 - 1) {
       uVar12 = uVar4 & 1;
       uVar4 = uVar4 >> 1;
       uVar9 = (uint)(CONCAT12((uVar5 & 1) != 0,uVar9) >> 1);
       uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,uVar5) >> 1);
       uVar6 = (uint)(CONCAT12(uVar12 != 0,uVar6) >> 1); }
      if ((char)in_CX != (char)((uint)in_CX >> 8)) {
       uVar12 = 0x36;
       iVar8 = uVar9 + (uVar1 & 0xff) * -0x100;
       uVar1 = (uint)(uVar9 < uVar1 << 8);
       uVar9 = uVar5 - C11(uStack_9,uStack_a);
       uVar11 = uVar9 - uVar1;
       uVar1 = (uint)(uVar5 < C11(uStack_9,uStack_a) || uVar9 < uVar1);
       uVar5 = uVar6 - C11(local_7,uStack_8);
       uVar9 = uVar5 - uVar1;
       uVar1 = (uint)(uVar6 < C11(local_7,uStack_8) || uVar5 < uVar1);
       uVar6 = uVar4 - (C11((byte)puVar10[3],uStack_6) & 0xfff | 0x1000);
       uVar5 = uVar6 - uVar1;
       if (uVar4 < (C11((byte)puVar10[3],uStack_6) & 0xfff | 0x1000) || uVar6 < uVar1) {
        uVar4 = ~uVar9;
        uVar6 = ~uVar11;
        bVar13 = iVar8 != 0;
        iVar8 = -iVar8;
        uVar1 = uVar6 + 1;
        uVar11 = uVar1 - bVar13;
        uVar1 = (uint)(uVar6 != 0xffff || uVar1 < bVar13);
        uVar6 = uVar4 + 1;
        uVar9 = uVar6 - uVar1;
        uVar5 = (~uVar5 + 1) - (uint)(uVar4 != 0xffff || uVar6 < uVar1); }
       while ((uVar5 & 0x1fe0) == 0) {
        uVar5 = C11((char)uVar5,(char)(uVar9 >> 8));
        uVar9 = C11((char)uVar9,(char)(uVar11 >> 8));
        uVar11 = C11((char)uVar11,(char)((uint)iVar8 >> 8));
        iVar8 = iVar8 << 8;
        bVar13 = uVar12 < 8;
        uVar12 = uVar12 - 8;
        if (bVar13) {
         FUN_f000_a2df();
         return; } }
       for (; (uVar5 & 0x1000) == 0; uVar5 = uVar5 << 1 | (uint)((uVar2 & 0x10000) != 0)) {
        bVar13 = iVar8 < 0;
        iVar8 = iVar8 << 1;
        uVar2 = (ulong)CONCAT12(bVar13,uVar11) << 1;
        uVar11 = (uint)uVar2 | (uint)bVar13;
        bVar13 = (uVar2 & 0x10000) != 0;
        uVar2 = (ulong)CONCAT12(bVar13,uVar9) << 1;
        uVar9 = (uint)uVar2 | (uint)bVar13; } } }
     FUN_f000_a1ac();
     return; }
    uVar1 = unaff_SI[2];
    uVar6 = unaff_SI[1];
    uVar5 = *unaff_SI;
    unaff_DI[3] = unaff_SI[3];
    unaff_DI[2] = uVar1;
    unaff_DI[1] = uVar6;
    *unaff_DI = uVar5; }
   fp_status_d();
   return; }
  if ((unaff_DI[3] & 0xf) == 0) goto LAB_f000_9e78; }
 FUN_f000_a2d6();
 return;
/* ==== F9FCC F9C6:036C fp_long_to_double_core */
void near fp_long_to_double_core(void)
 
 uVar4 = 0;
 if (in_AX != 0 || in_DX != 0) {
  uVar4 = 0x41f;
  uVar2 = in_AX;
  if ((int)in_DX < 0) {
   uVar4 = 0xc1f;
   uVar2 = -in_AX;
   in_DX = (~in_DX + 1) - (uint)(in_AX != 0); }
  in_AX = uVar2;
  if (in_DX == 0) {
   in_AX = 0;
   uVar4 = uVar4 - 0x10;
   in_DX = uVar2; }
  if ((char)(in_DX >> 8) == '\0') {
   in_DX = C11((char)in_DX,(char)(in_AX >> 8));
   in_AX = in_AX << 8;
   uVar4 = uVar4 - 8; }
  do {
   uVar4 = uVar4 - 1;
   bVar5 = (int)in_AX < 0;
   in_AX = in_AX << 1;
   uVar1 = (ulong)CONCAT12(bVar5,in_DX) << 1;
   in_DX = (uint)uVar1 | (uint)bVar5; } while ((uVar1 & 0x10000) == 0);
  iVar3 = 4;
  do {
   bVar5 = (int)in_AX < 0;
   in_AX = in_AX << 1;
   uVar1 = (ulong)CONCAT12(bVar5,in_DX) << 1;
   in_DX = (uint)uVar1 | (uint)bVar5;
   uVar4 = uVar4 << 1 | (uint)((uVar1 & 0x10000) != 0);
   iVar3 = iVar3 + -1; } while (iVar3 != 0); }
 unaff_DI[3] = uVar4;
 unaff_DI[2] = in_DX;
 unaff_DI[1] = in_AX;
 *unaff_DI = 0;
 return;
/* ==== FA01C F9C6:03BC fp_double_to_long_core */
undefined4 near fp_double_to_long_core(void)
 
 cVar1 = (char)(C11((int)*(uint *)(unaff_SI + 6) < 0,in_CH) >> 1);
 iVar9 = ((*(uint *)(unaff_SI + 6) & 0x7fff) >> 4) - 0x3ff;
 if (iVar9 < 0) {
  return 0; }
 if (0x1e < iVar9) {
  uVar7 = 0x7fff;
  uVar3 = 0xffff;
  if (cVar1 < '\0') {
   uVar3 = 0;
   uVar7 = 0x8000; }
  return C22(uVar7,uVar3); }
 bVar4 = *(byte *)(unaff_SI + 6) & 0xf | 0x10;
 uVar6 = *(uint *)(unaff_SI + 4);
 iVar2 = *(int *)(unaff_SI + 2);
 cVar8 = (char)iVar9 + -0x24;
 while ((char)(cVar8 + '\b') == '\0' || cVar8 < -8) {
  iVar2 = C11((char)uVar6,(char)((uint)iVar2 >> 8));
  uVar6 = C11(bVar4,(char)(uVar6 >> 8));
  bVar4 = 0;
  cVar8 = cVar8 + '\b'; }
 if (cVar8 != '\0') {
  uVar5 = uVar6;
  do {
   uVar6 = (uint)((CONCAT12(bVar4,uVar5) & 0x1ffff) >> 1);
   iVar2 = (int)(CONCAT12((uVar5 & 1) != 0,iVar2) >> 1);
   cVar8 = cVar8 + '\x01';
   bVar4 = bVar4 >> 1;
   uVar5 = uVar6; } while (cVar8 != '\0'); }
 if (cVar1 < '\0') {
  bVar10 = iVar2 != 0;
  iVar2 = -iVar2;
  uVar6 = (~uVar6 + 1) - (uint)bVar10; }
 return C22(uVar6,iVar2);
/* ==== FA0A1 F9C6:0441 fp_double_to_long_round */
undefined4 near fp_double_to_long_round(void)
 
 uVar3 = fp_double_to_long_core();
 iVar1 = (int)uVar3;
 if ((in_CH < '\0') && (in_BH != '\0')) {
  iVar2 = (int)((ulong)uVar3 >> 0x10) - (uint)(iVar1 == 0);
  uVar3 = C22(iVar2,iVar1 + -1);
  if (-1 < iVar2) {
   uVar3 = C22(iVar2 + 1,iVar1); } }
 return uVar3;
/* ==== FA215 F9C6:05B5 fp_exponents_d */
undefined4 near fp_exponents_d(void)
 
 return C22((int)*(uint *)(unaff_SI + 6) >> 0xf,(*(uint *)(unaff_SI + 6) >> 4 & 0x7ff) - 0x3ff
        );
/* ==== FA2E9 F9C6:0689 fp_status_d */
void near fp_status_d(void)
 
 fp_error = in_AL;
 return;
/* ==== FA2F9 F9C6:0699 fp_sub_mem_f */
void fp_sub_mem_f(void)
 fp_add_core_f();
 return;
/* ==== FA463 F9C6:0803 fp_add_core_f */
void near fp_add_core_f(void)
 
 uVar12 = fp_exponents_f();
 iVar8 = (int)uVar12;
 if (iVar8 == 0x80) {
  if (((unaff_SI[2] & 0x7f) == 0) &&
   ((in_BX != 0x80 || (((unaff_DI[2] & 0x7f) == 0 && (in_CL == in_CH)))))) {
LAB_f000_a489:
   FUN_f000_a6e8();
   return; } }
 else {
  if (in_BX != 0x80) {
   if (iVar8 != -0x7f) {
    pbVar10 = unaff_SI;
    if (in_BX != -0x7f) {
     bVar4 = in_CL;
     if (iVar8 < in_BX) {
      uVar12 = C22((int)((ulong)uVar12 >> 0x10) + -1,in_BX);
      bVar4 = in_CH;
      in_CH = in_CL;
      in_BX = iVar8;
      pbVar10 = unaff_DI;
      unaff_DI = unaff_SI; }
     iVar5 = (int)((ulong)uVar12 >> 0x10);
     iVar8 = (int)uVar12;
     if ((uint)(iVar8 - in_BX) < 0x19) {
      uVar7 = *(uint *)(unaff_DI + 1) | 0x8000;
      uVar9 = (uint)*unaff_DI << 8;
      uVar2 = iVar8 - in_BX;
      while (7 < uVar2) {
       uVar9 = C11((char)uVar7,(char)(uVar9 >> 8));
       uVar7 = uVar7 >> 8;
       uVar2 = uVar2 - 8; }
      for (; uVar2 != 0; uVar2 = uVar2 - 1) {
       uVar3 = uVar7 & 1;
       uVar7 = uVar7 >> 1;
       uVar9 = (uint)(CONCAT12(uVar3 != 0,uVar9) >> 1); }
      if (bVar4 == in_CH) {
       bVar4 = (byte)(uVar9 >> 8);
       uVar3 = C11(bVar4 + *pbVar10,(char)uVar9);
       uVar9 = (uint)CARRY1(bVar4,*pbVar10);
       uVar2 = (*(uint *)(pbVar10 + 1) | 0x8000) + uVar7;
       uVar6 = uVar2 + uVar9;
       if (CARRY2(*(uint *)(pbVar10 + 1) | 0x8000,uVar7) || CARRY2(uVar2,uVar9)) {
        iVar8 = iVar8 + 1;
        uVar9 = uVar6 & 1;
        uVar6 = uVar6 >> 1;
        uVar3 = (uint)(CONCAT12(uVar9 != 0,uVar3) >> 1); } }
      else {
       uVar3 = (uint)*pbVar10 * 0x100 - uVar9;
       uVar9 = (uint)((uint)*pbVar10 * 0x100 < uVar9);
       uVar2 = (*(uint *)(pbVar10 + 1) | 0x8000) - uVar7;
       uVar6 = uVar2 - uVar9;
       if ((*(uint *)(pbVar10 + 1) | 0x8000) < uVar7 || uVar2 < uVar9) {
        bVar11 = uVar3 != 0;
        uVar3 = -uVar3;
        uVar6 = (~uVar6 + 1) - (uint)bVar11;
        bVar4 = ~bVar4; }
       uVar9 = 0x19;
       while ((char)(uVar6 >> 8) == '\0') {
        uVar6 = C11((char)uVar6,(char)(uVar3 >> 8));
        uVar3 = uVar3 << 8;
        bVar11 = uVar9 < 8;
        uVar9 = uVar9 - 8;
        if (bVar11) {
         FUN_f000_a70d();
         return; } }
       for (; -1 < (int)uVar6; uVar6 = uVar6 << 1 | (uint)bVar11) {
        bVar11 = (int)uVar3 < 0;
        uVar3 = uVar3 << 1;
        uVar9 = uVar9 - 1; }
       iVar8 = (uVar9 - 0x19) + iVar8;
       in_CH = bVar4; }
      if ((0xff7f < uVar3) && (uVar6 = uVar6 + 1, uVar6 == 0)) {
       iVar8 = iVar8 + 1;
       uVar6 = 0; }
      if (iVar5 != 0) {
       unaff_DI = pbVar10; }
      if (iVar8 < -0x7e) {
       FUN_f000_a715();
       return; }
      if (iVar8 < 0x80) {
       unaff_DI[3] = (byte)(((uint)(in_CH & 1) << 8 | iVar8 + 0x7fU & 0xff) >> 1);
       *(uint *)(unaff_DI + 1) =
         C11((char)(C11(((iVar8 + 0x7fU) * 0x100 & 0x100) != 0,
                      (char)(uVar6 >> 8) << 1) >> 1),(char)uVar6);
       *unaff_DI = (byte)(uVar3 + 0x80 >> 8);
       fp_status_f();
       return; }
      FUN_f000_a6e8();
      return; }
     if (iVar5 != 0) goto LAB_f000_a4ae; }
    uVar1 = *(u16 *)pbVar10;
    *(u16 *)(unaff_DI + 2) = *(u16 *)(pbVar10 + 2);
    *(u16 *)unaff_DI = uVar1; }
LAB_f000_a4ae:
   fp_status_f();
   return; }
  if ((unaff_DI[2] & 0x7f) == 0) goto LAB_f000_a489; }
 FUN_f000_a704();
 return;
/* ==== FA6C4 F9C6:0A64 fp_exponents_f */
undefined4 near fp_exponents_f(void)
 
 return C22(in_DX,((*(uint *)(unaff_SI + 2) & 0x7fff) >> 7) - 0x7f);
/* ==== FA719 F9C6:0AB9 fp_status_f */
void near fp_status_f(void)
 
 fp_error = in_AL;
 return;
/* ==== FA72D F9C6:0ACD fp_store_f */
void fp_store_f(undefined2 param_1,undefined2 param_2)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 return;
/* ==== FA73B F9C6:0ADB fp_rsub_mem_f */
void fp_rsub_mem_f(void)
 fp_add_core_f();
 return;
/* ==== FA764 F9C6:0B04 fp_test_f */
void fp_test_f(void)
 
 fp_compare_f(0,0,in_stack_00000004,in_stack_00000006);
 return;
/* ==== FA76E F9C6:0B0E fp_compare_f */
void __stdcall16far fp_compare_f(int param_1,uint param_2,int param_3,uint param_4)
 
 uVar2 = C11(param_2._1_1_,param_4._1_1_) & 0x8080;
 uVar1 = param_4 << 1;
 uVar5 = param_2 << 1;
 if (((((char)(uVar1 >> 8) != -1) || ((param_4 & 0x7f) == 0 && param_3 == 0)) &&
   (((char)(uVar5 >> 8) != -1 || ((param_2 & 0x7f) == 0 && param_1 == 0)))) &&
  (cVar3 = (char)uVar2, cVar3 == (char)(uVar2 >> 8))) {
  uVar2 = uVar1;
  piVar6 = &param_3;
  piVar8 = &param_1;
  if (cVar3 != '\0') {
   uVar2 = uVar5;
   uVar5 = uVar1;
   piVar6 = &param_1;
   piVar8 = &param_3; }
  if (uVar2 >> 1 == uVar5 >> 1) {
   iVar4 = 3;
   pcVar7 = (char *)((int)piVar6 + 3);
   pcVar9 = (char *)((int)piVar8 + 3);
   do {
    pcVar7 = pcVar7 + -1;
    pcVar9 = pcVar9 + -1;
    if (*pcVar7 != *pcVar9) {
     return; }
    iVar4 = iVar4 + -1; } while (iVar4 != 0); } }
 return;
/* ==== FA807 F9C6:0BA7 fp_load_f_to_d */
void __stdcall16far fp_load_f_to_d(void)
 fp_unpack_f();
 return;
/* ==== FA831 F9C6:0BD1 fp_pack_f */
void near fp_pack_f(void)
 
 uVar3 = *(uint *)(unaff_SI + 6) & 0x7fff;
 bVar5 = *(byte *)(unaff_SI + 3);
 iVar4 = 4;
 uVar6 = *(uint *)(unaff_SI + 4);
 do {
  uVar7 = uVar3 & 1;
  uVar3 = uVar3 >> 1;
  uVar7 = (uint)(CONCAT12(uVar7 != 0,uVar6) >> 1);
  bVar5 = (byte)(C11((uVar6 & 1) != 0,bVar5) >> 1);
  iVar4 = iVar4 + -1;
  uVar6 = uVar7; } while (iVar4 != 0);
 iVar4 = uVar3 - 0x3ff;
 if (iVar4 == 0x400) {
LAB_f000_a87e:
  iVar4 = 0x80; }
 else {
  if (iVar4 != -0x3ff) {
   bVar8 = 0xfe < bVar5;
   bVar5 = bVar5 + 1;
   bVar1 = CARRY2(uVar7,(uint)bVar8);
   uVar7 = uVar7 + bVar8;
   iVar4 = iVar4 + (uint)bVar1;
   if (0x7f < iVar4) {
    uVar7 = 0;
    bVar5 = 0;
    goto LAB_f000_a87e; }
   if (-0x7f < iVar4) goto LAB_f000_a86b;
   uVar7 = 0;
   bVar5 = 0; }
  iVar4 = 0x81; }
LAB_f000_a86b:
 bVar2 = (char)iVar4 + 0x7f;
 unaff_DI[3] = (char)(C11((int)*(uint *)(unaff_SI + 6) < 0,bVar2) >> 1);
 *(int *)(unaff_DI + 1) = (int)(CONCAT12((bVar2 & 1) != 0,uVar7) >> 1);
 *unaff_DI = (char)(C11((uVar7 & 1) != 0,bVar5) >> 1);
 return;
/* ==== FA894 F9C6:0C34 fp_unpack_f */
void near fp_unpack_f(void)
 
 bVar8 = (int)((uint)*unaff_SI << 8) < 0;
 bVar5 = *unaff_SI << 1;
 uVar1 = (ulong)CONCAT12(bVar8,*(u16 *)(unaff_SI + 1)) << 1;
 uVar7 = (uint)uVar1 | (uint)bVar8;
 iVar2 = ((unaff_SI[3] & 0x7f) << 1 | (uint)((uVar1 & 0x10000) != 0)) - 0x7f;
 iVar4 = (uint)bVar5 << 8;
 if (iVar2 == -0x7f) {
  iVar2 = -0x3ff; }
 else if (iVar2 == 0x80) {
  iVar2 = 0x400;
  iVar4 = C11(bVar5,(char)(uVar1 >> 8)); }
 uVar3 = iVar2 + 0x3ff;
 iVar2 = 4;
 do {
  bVar8 = iVar4 < 0;
  bVar5 = (byte)iVar4;
  bVar6 = (char)((uint)iVar4 >> 8) << 1;
  iVar4 = C11(bVar6,bVar5);
  uVar1 = (ulong)CONCAT12(bVar8,uVar7) << 1;
  uVar7 = (uint)uVar1 | (uint)bVar8;
  uVar3 = uVar3 << 1 | (uint)((uVar1 & 0x10000) != 0);
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 unaff_DI[3] = (int)(CONCAT12((unaff_SI[3] & 0x80) != 0,uVar3 << 1) >> 1);
 unaff_DI[2] = uVar7;
 *(byte *)((int)unaff_DI + 3) = bVar6 | bVar5;
 *(byte *)(unaff_DI + 1) = bVar5;
 *unaff_DI = C11(bVar5,bVar5);
 return;
/* ==== FA8E8 F9C6:0C88 fp_double_to_float */
void __stdcall16far fp_double_to_float(void)
 fp_pack_f();
 return;
/* ==== FA912 F9C6:0CB2 fp_sub_d */
void __stdcall16far fp_sub_d(void)
 fp_add_core_d();
 return;
/* ==== FA916 F9C6:0CB6 fp_add_d */
/* WARNING: Removing unreachable block (ram,0x000fa928) */
void __stdcall16far fp_add_d(void)
 fp_add_core_d();
 return;
/* ==== FA93C F9C6:0CDC fp_sub_mem_d */
void fp_sub_mem_d(void)
 FUN_f000_a948();
 return;
/* ==== FA977 F9C6:0D17 fp_ulong_to_double */
void fp_ulong_to_double(void)
 fp_long_to_double_core();
 return;
/* ==== FA991 F9C6:0D31 fp_mul_f */
void __stdcall16far fp_mul_f(void)
 FUN_f000_07a8(0x40);
 return;
/* ==== FA996 F9C6:0D36 fp_div_f */
void __stdcall16far fp_div_f(void)
 FUN_f000_06d7(0x40);
 return;
/* ==== FA9E5 F9C6:0D85 fp_int_to_float_mem */
void fp_int_to_float_mem(void)
 FUN_f000_a9c4();
 return;
/* ==== FA9F6 F9C6:0D96 fp_double_to_ulong */
ulong __stdcall16far fp_double_to_ulong(void)
 
 iVar3 = 0x40;
 uVar2 = fp_double_to_long_round();
 if ((uVar2 & 0x80000000) != 0) {
  uVar1 = &uStack0000 == (u8 *)0x14;
  fp_ulong_to_double();
  fp_compare_d(in_stack_00000004,in_stack_00000006,in_stack_00000008,in_stack_0000000a,
      (int)(uVar2 >> 0x10),(int)uVar2,iVar3,unaff_DI);
  uVar2 = C22(unaff_SI,unaff_BP);
  if (!(bool)uVar1) {
   uVar2 = C22(unaff_SI + (uint)(0xfffe < unaff_BP),unaff_BP + 1); } }
 return uVar2;
/* ==== FAA35 F9C6:0DD5 fp_test_d */
void fp_test_d(void)
 
 fp_compare_d(0,0,0,0,in_stack_00000004,in_stack_00000006,in_stack_00000008,in_stack_0000000a);
 return;
/* ==== FAA41 F9C6:0DE1 fp_compare_d */
void __stdcall16far
fp_compare_d(int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6,int param_7,
   uint param_8)
 
 uVar7 = fp_exponents_d();
 iVar2 = (int)uVar7;
 if ((((iVar2 != 0x7ff) ||
   ((((param_8 & 0xf) == 0 && param_7 == 0) && param_6 == 0) && param_5 == 0)) &&
   ((in_BX != 0x7ff || ((((param_4 & 0xf) == 0 && param_3 == 0) && param_2 == 0) && param_1 == 0)
   ))) && ((char)in_CX == (char)((uint)in_CX >> 8))) {
  iVar1 = iVar2;
  piVar3 = &param_5;
  piVar5 = &param_1;
  if ((char)in_CX != '\0') {
   iVar1 = in_BX;
   in_BX = iVar2;
   piVar3 = &param_1;
   piVar5 = &param_5; }
  if (iVar1 == in_BX) {
   iVar2 = 7;
   pcVar4 = (char *)((int)piVar3 + 7);
   pcVar6 = (char *)((int)piVar5 + 7);
   do {
    pcVar4 = pcVar4 + -1;
    pcVar6 = pcVar6 + -1;
    if (*pcVar4 != *pcVar6) {
     return; }
    iVar2 = iVar2 + -1; } while (iVar2 != 0); } }
 return;
/* ==== FAADA F9C6:0E7A fp_mul_local_d */
void fp_mul_local_d(void)
 
 (*(code *)0xf0189)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAADE F9C6:0E7E fp_mul_mem_d */
void fp_mul_mem_d(void)
 
 (*(code *)0xf0189)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAAE9 F9C6:0E89 fp_div_mem_d */
void fp_div_mem_d(void)
 
 (*(code *)0xf0052)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAAF0 F9C6:0E90 fp_op_local_d */
void fp_op_local_d(void)
 
 (*(code *)0xf0045)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAB1F F9C6:0EBF fp_ulong_to_double_b */
void fp_ulong_to_double_b(void)
 
 fp_long_to_double_core();
 if (in_DX < 0) {
  fp_add_core_d(); }
 return;
/* ==== FAB68 F9C6:0F08 fp_long_to_float */
void __stdcall16far fp_long_to_float(void)
 fp_long_to_double_core();
 fp_pack_f();
 return;
/* ==== FAB8C F9C6:0F2C fp_to_int */
ulong __stdcall16far fp_to_int(void)
 
 fp_unpack_f();
 uVar2 = fp_double_to_long_round();
 if ((uVar2 & 0x80000000) != 0) {
  uVar1 = &uStack0000 == (u8 *)0x1c;
  iVar3 = iStack_c;
  uVar4 = unaff_SS;
  iVar5 = in_stack_0000fff0;
  uVar6 = in_stack_0000fff2;
  fp_ulong_to_double();
  fp_compare_d(in_stack_0000fff0,in_stack_0000fff2,iVar3,uVar4,(int)(uVar2 >> 0x10),(int)uVar2,iVar5,
      uVar6);
  uVar2 = C22(iStack_c,unaff_SS);
  if (!(bool)uVar1) {
   uVar2 = C22(iStack_c + (uint)(0xfffe < unaff_SS),unaff_SS + 1); } }
 return uVar2;
/* ==== FABDA F9C6:0F7A fp_store_f_local */
void fp_store_f_local(undefined2 param_1,undefined2 param_2)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 return;
/* ==== FABF4 F9C6:0F94 fp_mul_data_f */
void fp_mul_data_f(void)
 
 FUN_f000_07a8(*in_BX,in_BX[1],0x40);
 return;
/* ==== FABF6 F9C6:0F96 fp_mul_mem_f */
void fp_mul_mem_f(void)
 
 FUN_f000_07a8(*in_BX,in_BX[1],0x40);
 return;
/* ==== FAC2F F9C6:0FCF fp_ulong_to_float */
void __stdcall16far fp_ulong_to_float(void)
 
 fp_long_to_double_core();
 if (in_DX < 0) {
  fp_add_core_d(); }
 fp_pack_f();
 return;
/* ==== FAC84 F9C6:1024 fp_int_to_float_local */
void fp_int_to_float_local(void)
 fp_pack_f();
 return;
/* ==== FAC9E F9C6:103E fp_long_to_float_mem (no caller found) */
void __stdcall16far fp_long_to_float_mem(void)
 fp_pack_f();
 return;
/* ==== FACBA F9C6:105A store_double_stack */
void store_double_stack(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
      u16 param_5)
 
 *in_BX = param_2;
 in_BX[1] = param_3;
 in_BX[2] = param_4;
 in_BX[3] = param_5;
 return;
/* ==== FACBE F9C6:105E store_double */
void __cdecl16far
store_double(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FACD4 F9C6:1074 load_double */
void load_double(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
      u16 param_5)
 
 *in_BX = param_2;
 in_BX[1] = param_3;
 in_BX[2] = param_4;
 in_BX[3] = param_5;
 return;
/* ==== FACD8 F9C6:1078 load_double_b (no caller found) */
void __cdecl16far
load_double_b(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FACFA F9C6:109A empty_FACFA */
void empty_FACFA(void)
 return;
/* ==== FACFE F9C6:109E empty_FACFE */
void empty_FACFE(void)
 return;
/* ==== FAD14 F9C6:10B4 fp_sub_local_d */
void fp_sub_local_d(void)
 fp_add_core_d();
 return;
/* ==== FAD18 F9C6:10B8 fp_add_local_d (no caller found) */
void fp_add_local_d(void)
 fp_add_core_d();
 return;
/* ==== FAD45 F9C6:10E5 run_time_error_stop */
void run_time_error_stop(void)
 find_error_text();
 do {
          /* WARNING: Do nothing block with infinite loop */ } while( true );
/* ==== FAD50 F9C6:10F0 reset_entry */
/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */
/* WARNING: This function may have set the stack pointer */
void reset_entry(void)
 
 D_636E = 0xf9c6;
 D_636C = 0xad62;
 init_v50();
 D_636E = 0xe01b;
 uVar9 = 0xfc5e;
 D_636C = 0xad67;
 lib_init_variables();
 lib_stack_limit = 0;
 lib_stack_limit_p12 = (u8 *)0x5770;
 lib_stack_limit_p10 = 0xc00;
 puVar8 = (u16 *)&lib_variables;
 COPYWORDS(0x2690);
 D_636E = 0xad98;
 empty_FAE1F();
 if ((lib_stack_limit_p10 & 0xfffe) < 0x40) {
  uVar5 = 0x9ba;
  uVar4 = 0x15;
  puVar8 = (u16 *)(u8 *)0x6370; }
 else {
  puVar8 = (u16 *)&D_636E;
  D_636E = 0;
  lib_stack_limit_p4 = 0x677;
  lib_stack_limit_p2 = 0;
  uVar6 = lib_stack_limit_p18 - 0x676;
  if (lib_stack_limit_p18 + 1U < 0x677 || uVar6 == 0) {
   uVar5 = 0x9cf;
   uVar4 = 0x16; }
  else {
   uVar4 = 4;
   lib_stack_limit_p6 = uVar6 * 0x10;
   lib_stack_limit_p8 = uVar6 >> 0xc;
   uVar5 = 0;
   D_636E = 0xfc5e;
   D_636C = 0xadf2;
   D_636E = lib_init_heap_and_files();
   D_636C = 0xfbdd;
   uVar9 = 0xfbe5;
   D_636A = 0xadf8;
   lib_exit_flush();
   puVar8 = (u16 *)&D_636E; } }
 while( true ) {
  *(u16 *)((int)puVar8 + -2) = 1;
  *(u16 *)((int)puVar8 + -4) = uVar4;
  *(u16 *)((int)puVar8 + -6) = 0x40;
  *(u16 *)((int)puVar8 + -8) = uVar5;
  *(u16 *)((int)puVar8 + -10) = uVar9;
  uVar9 = 0xfcb5;
  *(u16 *)((int)puVar8 + -0xc) = 0xae04;
  puVar2 = (u8 *)lib_assert();
  uVar5 = *(u16 *)((int)puVar8 + -8);
  puVar7 = (u8 *)((int)puVar8 + (-4 - (int)puVar2));
  if ((puVar2 <= (u8 *)((int)puVar8 + -4)) && (lib_stack_limit_p12 <= puVar7)) break;
  uVar5 = 0x9e5;
  uVar4 = 0x19;
  puVar8 = (u16 *)((int)puVar8 + -4); }
 *(u16 *)(puVar7 + -2) = *(u16 *)((int)puVar8 + -6);
 *(u16 *)(puVar7 + -4) = uVar5;
 return;
/* ==== FAE1F F9C6:11BF empty_FAE1F */
/* WARNING: Removing unreachable block (ram,0x000fae29) */
/* WARNING: Removing unreachable block (ram,0x000fae2f) */
/* WARNING: Removing unreachable block (ram,0x000fae3e) */
/* WARNING: Removing unreachable block (ram,0x000fae35) */
/* WARNING: Removing unreachable block (ram,0x000fae48) */
/* WARNING: Removing unreachable block (ram,0x000fae4a) */
/* WARNING: Removing unreachable block (ram,0x000fae4c) */
/* WARNING: Removing unreachable block (ram,0x000fae51) */
void near empty_FAE1F(void)
 return;
/* ==== FAE5E F9C6:11FE find_error_text */
void find_error_text(void)
 
 iVar2 = 4;
 bVar4 = true;
 piVar3 = (int *)0x0;
 do {
  if (iVar2 == 0) break;
  iVar2 = iVar2 + -1;
  piVar1 = piVar3;
  piVar3 = piVar3 + 1;
  bVar4 = *piVar1 == 0; } while (bVar4);
 if (!bVar4) {
  lib_assert(); }
 return;
/* ==== FAE80 F9C6:1220 copy_words */
void __cdecl16far
copy_words(u16 param_1,u16 *param_2,u16 param_3,u16 *param_4,uint param_5)
 
 for (uVar3 = param_5 >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
  puVar2 = param_4;
  param_4 = param_4 + 1;
  puVar1 = param_2;
  param_2 = param_2 + 1;
  *puVar2 = *puVar1; }
 if ((param_5 & 1) != 0) {
  *(u8 *)param_4 = *(u8 *)param_2; }
 return;
/* ==== FAEA1 F9C6:1241 return_3 */
undefined2 return_3(void)
 return 3;
/* ==== FAEA9 F9C6:1249 return_init_table */
undefined2 return_init_table(void)
 return 4;
/* ==== FAEB4 F9C6:1254 endless_loop (no caller found) */
void endless_loop(void)
 do {
          /* WARNING: Do nothing block with infinite loop */ } while( true );
/* ==== FAEBA F9C6:125A long_divide_signed */
uint __stdcall16far long_divide_signed(uint param_1,int param_2)
 
 bVar4 = in_DX < 0;
 if (bVar4) {
  bVar3 = in_AX != 0;
  in_AX = -in_AX;
  in_DX = -(uint)bVar3 - in_DX; }
 uVar2 = (uint)bVar4;
 if (param_2 < 0) {
  bVar4 = param_1 != 0;
  param_1 = -param_1;
  param_2 = -(uint)bVar4 - param_2;
  uVar2 = uVar2 - 1; }
 if (in_DX == 0) {
  if (param_2 == 0) {
   uVar1 = in_AX / param_1; }
  else {
   uVar1 = 0; } }
 else {
  uVar5 = long_divide_core();
  uVar1 = (uint)uVar5; }
 if (uVar2 != 0) {
  uVar1 = -uVar1; }
 return uVar1;
/* ==== FAF04 F9C6:12A4 long_remainder_signed */
void __stdcall16far long_remainder_signed(void)
 
 if (in_DX < 0) {
  in_DX = -(uint)(in_AX != 0) - in_DX; }
 if (in_DX != 0) {
  long_divide_core(); }
 return;
/* ==== FAF4F F9C6:12EF long_divide_unsigned */
uint __stdcall16far long_divide_unsigned(uint param_1,int param_2)
 
 if (in_DX == 0) {
  if (param_2 == 0) {
   uVar1 = in_AX / param_1; }
  else {
   uVar1 = 0; } }
 else {
  uVar2 = long_divide_core();
  uVar1 = (uint)uVar2; }
 return uVar1;
/* ==== FAF75 F9C6:1315 long_remainder_unsigned */
void __stdcall16far long_remainder_unsigned(undefined2 param_1,int param_2)
 
 if ((in_DX != 0) || (param_2 == 0)) {
  long_divide_core(); }
 return;
/* ==== FB050 F9C6:13F0 long_divide_assign */
void long_divide_assign(void)
 
 if (in_BX[1] == 0) {
  if (in_DX == 0) {
   uVar1 = (ulong)(*in_BX / in_AX); }
  else {
   uVar1 = 0; } }
 else {
  uVar1 = long_divide_core(); }
 in_BX[1] = (uint)(uVar1 >> 0x10);
 *in_BX = (uint)uVar1;
 return;
/* ==== FB0B4 F9C6:1454 long_divide_core */
ulong near long_divide_core(void)
 
 iVar5 = 0;
 if (unaff_DI == 0) {
  return C22(in_DX / in_CX,
          (int)(((ulong)in_DX % (ulong)in_CX << 0x10 | (ulong)in_AX) / (ulong)in_CX)); }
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
   iVar3 = iVar3 + -1; }
  in_AX = iVar3 + 1;
  iVar4 = iVar4 + -1; } while (iVar4 != 0);
 return (ulong)in_AX;
/* ==== FB0E8 F9C6:1488 long_multiply */
undefined4 __stdcall16far long_multiply(uint param_1,int param_2)
 
 return C22((int)((ulong)in_AX * (ulong)param_1 >> 0x10) + in_DX * param_1 + in_AX * param_2,
         (int)((ulong)in_AX * (ulong)param_1));
/* ==== FB10A F9C6:14AA long_multiply_assign */
void long_multiply_assign(void)
 
 uVar1 = *in_BX;
 in_BX[1] = (int)((ulong)in_AX * (ulong)uVar1 >> 0x10) + in_DX * *in_BX + in_AX * in_BX[1];
 *in_BX = (uint)((ulong)in_AX * (ulong)uVar1);
 return;
/* ==== FB12E F9C6:14CE lib_long_to_text */
char * lib_long_to_text(uint param_1,uint param_2,char *param_3)
 
 uVar5 = (u16)((ulong)param_3 >> 0x10);
 pcVar3 = (char *)param_3;
 iVar2 = 1;
 pcVar4 = pcVar3;
 if ((int)param_2 < 0) {
  bVar6 = param_1 != 0;
  param_1 = -param_1;
  param_2 = -(uint)bVar6 - param_2;
  *param_3 = '-';
  pcVar4 = pcVar3 + 1; }
 for (; param_2 != 0; param_2 = param_2 / 10) {
  uVar1 = (ulong)param_2 % 10 << 0x10 | (ulong)param_1;
  param_1 = (uint)(uVar1 / 10);
  unaff_SI = (uint)(uVar1 % 10);
  iVar2 = iVar2 + 1; }
 for (; 9 < param_1; param_1 = param_1 / 10) {
  unaff_SI = param_1 % 10;
  iVar2 = iVar2 + 1; }
 while( true ) {
  *pcVar4 = (char)param_1 + '0';
  iVar2 = iVar2 + -1;
  if (iVar2 == 0) break;
  param_1 = unaff_SI;
  pcVar4 = pcVar4 + 1; }
 pcVar4[1] = '\0';
 return pcVar4 + (1 - (int)pcVar3);
/* ==== FB181 F9C6:1521 lib_append_text */
char * lib_append_text(char *param_1,char *param_2)
 
 uVar8 = (u16)((ulong)param_2 >> 0x10);
 pcVar6 = (char *)param_2;
 uVar4 = 0xffff;
 pcVar7 = pcVar6;
 do {
  if (uVar4 == 0) break;
  uVar4 = uVar4 - 1;
  pcVar1 = pcVar7;
  pcVar7 = pcVar7 + 1; } while (*pcVar1 != '\0');
 uVar9 = (u16)((ulong)param_1 >> 0x10);
 pcVar7 = (char *)param_1;
 pcVar3 = pcVar7;
 for (uVar5 = ~uVar4 >> 1; uVar5 != 0; uVar5 = uVar5 - 1) {
  pcVar2 = pcVar7;
  pcVar7 = pcVar7 + 2;
  pcVar1 = pcVar6;
  pcVar6 = pcVar6 + 2;
  *(u16 *)pcVar2 = *(u16 *)pcVar1; }
 if ((~uVar4 & 1) != 0) {
  *pcVar7 = *pcVar6; }
 return pcVar3;
/* ==== FB1AE F9C6:154E lib_atof (no caller found) */
void __cdecl16far
lib_atof(u16 *param_1,u16 param_2,char *param_3,u16 param_4,int param_5)
 
 lib_text_to_double(auStackY_a2 + 0x88,unaff_SS,param_3,param_4);
 load_double(0xfb21,in_stack_0000ffe6,in_stack_0000ffe8,in_stack_0000ffea,in_stack_0000ffec);
 store_double_stack(0xf9c6,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2,in_stack_0000fff4);
 if (param_5 == 0) {
  fp_int_to_float_local();
  fp_store_f(in_stack_0000fff6,in_stack_0000fff8); }
 else {
  *param_1 = in_stack_0000fff6;
  param_1[1] = in_stack_0000fff8;
  param_1[2] = uStack_6;
  param_1[3] = uStack_4; }
 return;
/* ==== FB25A FB21:004A lib_strtod_core */
/* WARNING: Instruction at (ram,0x000fb327) overlaps instruction at (ram,0x000fb326)
  */
int near lib_strtod_core(undefined2 *param_1,char *param_2,undefined2 *param_3,undefined2 *param_4)
 
 iVar13 = 0;
 iVar14 = 0;
 uVar15 = 0;
 uVar10 = (uint)in_stack_0000ffd8;
 iVar4 = 0;
 bVar1 = false;
 local_12 = 0;
 uStack_14 = 0;
 local_a = param_2;
 while( true ) {
  if ((*local_a != ' ') && ((*local_a < '\t' || ('\r' < *local_a)))) break;
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1); }
 if (*local_a == '-') {
  bVar1 = true;
LAB_f000_b2ce:
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1); }
 else if (*local_a == '+') goto LAB_f000_b2ce;
 while( true ) {
  pcVar2 = local_a;
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1);
  iVar3 = (int)*pcVar2;
  if ((iVar3 < 0x30) || (0x39 < iVar3)) break;
  iVar3 = local_12 + 1;
  cVar8 = SBORROW2(iVar3,0x10);
  cVar7 = local_12 + -0xf < 0;
  if (0xf < iVar3) {
   empty_FACFA();
   empty_FACFA();
   fp_compare_d(unaff_DI,unaff_SI,uVar10,(uint)(char *)param_2,(int)((ulong)param_2 >> 0x10),iVar13,
       iVar14,uVar15);
   if (cVar8 == cVar7) {
    iVar4 = iVar4 + 1; } }
  fp_ulong_to_double();
  empty_FACFA();
  fp_mul_mem_d();
  uVar12 = (u16)((ulong)param_2 >> 0x10);
  fp_add_d();
  pcVar11 = (char *)0xf9c6;
  uVar9 = 0x26;
  store_double_stack(0xf9c6,uVar12,iVar13,iVar14,uVar15);
  param_2 = (char *)C22(uVar12,pcVar11);
  uVar10 = C11(1,uVar9);
  local_12 = iVar3; }
 if (iVar3 == 0x2e) {
LAB_f000_b396:
  pcVar2 = local_a;
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1);
  iVar3 = (int)*pcVar2;
  if ((0x2f < iVar3) && (iVar3 < 0x3a)) {
   iVar3 = local_12 + 1;
   cVar8 = SBORROW2(iVar3,0x10);
   cVar7 = local_12 + -0xf < 0;
   local_12 = iVar3;
   if (0xf < iVar3) goto code_r0x000fb352;
   goto LAB_f000_b369; } }
 bVar6 = false;
 local_c = 0;
 if ((iVar3 != 0x45) && (iVar3 != 0x65)) goto LAB_f000_b40d;
 if (*local_a == '+') {
LAB_f000_b3cc:
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1); }
 else if (*local_a == '-') {
  bVar6 = true;
  goto LAB_f000_b3cc; }
 while( true ) {
  pcVar2 = local_a;
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1);
  iVar3 = (int)*pcVar2;
  if ((iVar3 < 0x30) || (0x39 < iVar3)) break;
  local_c = local_c * 10 + iVar3 + -0x30; }
 if (bVar6) {
  iVar4 = iVar4 - local_c; }
 else {
  iVar4 = iVar4 + local_c; }
LAB_f000_b40d:
 bVar6 = false;
 puVar5 = (u16 *)param_1;
 uVar12 = (u16)((ulong)param_1 >> 0x10);
 if (iVar4 < 0) {
  if (local_12 + iVar4 < -0x133) {
   *param_4 = 0x22;
   *param_1 = 0;
   puVar5[1] = 0;
   puVar5[2] = 0;
   puVar5[3] = 0;
   return 0; }
  bVar6 = true;
  iVar4 = -iVar4; }
 if (iVar4 != 0) {
  local_c = 0x80;
  iVar3 = 7;
  do {
   for (; local_c <= iVar4; iVar4 = iVar4 - local_c) {
    if (bVar6) {
     empty_FACFE();
     fp_op_local_d(); }
    else {
     empty_FACFE();
     fp_mul_local_d(); }
    store_double(unaff_DI,unaff_SI,uVar10,(char *)param_2); }
   if (iVar4 == 0) break;
   local_c = local_c >> 1;
   iVar3 = iVar3 + -1; } while (-1 < iVar3); }
 pcVar11 = (char *)param_2;
 if (param_3 != (u16 *)0x0) {
  if ((char)(uVar10 >> 8) != '\0') {
   param_2 = (char *)C22(local_a._2_2_,(char *)local_a + -1); }
  *param_3 = (char *)param_2;
  ((u16 *)param_3)[1] = (int)((ulong)param_2 >> 0x10); }
 empty_FACFA();
 bVar6 = true;
 fp_compare_d(0,0,0,0x7ff0,unaff_DI,unaff_SI,uVar10,(uint)pcVar11);
 if (bVar6) {
  *param_4 = 0x22; }
 if (bVar1) {
  uStack_14 = 0x8000; }
 *param_1 = 0;
 puVar5[1] = 0;
 puVar5[2] = 0;
 puVar5[3] = uStack_14;
 return iVar3;
code_r0x000fb352:
 empty_FACFA();
 empty_FACFA();
 fp_compare_d(unaff_DI,unaff_SI,uVar10,(uint)(char *)param_2,(int)((ulong)param_2 >> 0x10),iVar13,iVar14
     ,uVar15);
 if (cVar8 != cVar7) {
LAB_f000_b369:
  uVar12 = (u16)((ulong)param_2 >> 0x10);
  fp_ulong_to_double();
  empty_FACFA();
  fp_mul_mem_d();
  fp_add_d();
  pcVar11 = (char *)0xf9c6;
  uVar9 = 0x91;
  store_double_stack(0xf9c6,uVar12,iVar13,iVar14,uVar15);
  param_2 = (char *)C22(uVar12,pcVar11);
  iVar4 = iVar4 + -1;
  uVar10 = C11(1,uVar9); }
 goto LAB_f000_b396;
/* ==== FB507 F9C6:18A7 lib_strtod (no caller found) */
void __cdecl16far
lib_strtod(u16 param_1,u16 param_2,char *param_3,u16 param_4,u16 *param_5,
   u16 param_6)
 
 lib_strtod_core((u16 *)C22(unaff_SS,auStackY_122 + 0x88),(char *)C22(param_4,param_3),
     (u16 *)C22(param_6,param_5),&lib_files_p192);
 load_double(0xf9c6,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2,in_stack_0000fff4);
 store_double(in_stack_0000fff6,in_stack_0000fff8,in_stack_0000fffa,in_stack_0000fffc);
 return;
/* ==== FB542 FB21:0332 lib_text_to_double */
void lib_text_to_double(undefined2 param_1,undefined2 param_2,char *param_3,undefined2 param_4)
 
 lib_strtod_core((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x14)),
     (char *)C22(param_4,param_3),(u16 *)0x0,
     (u16 *)C22(unaff_SS,&local_4));
 load_double(0xfb21,in_stack_0000ffec,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2);
 store_double(in_stack_0000fff4,in_stack_0000fff6,in_stack_0000fff8,in_stack_0000fffa);
 return;
/* ==== FB606 F9C6:19A6 lib_ecvt (no caller found) */
byte * __cdecl16far
lib_ecvt(int param_1,int param_2,int param_3,uint param_4,byte *param_5,byte param_6,int param_7)
 
 pbVar4 = param_5;
 if ((param_4 & 0x7ff0) == 0x7ff0) {
  if ((((param_4 & 0xf) == 0) && (param_3 == 0)) && (param_2 == 0 && param_1 == 0)) {
   bVar15 = (param_4 & 0x8000) != 0;
   if (bVar15) {
    param_5 = (byte *)C22(param_5._2_2_,(byte *)param_5 + 1);
    *pbVar4 = 0x2d; }
   local_1e = (uint)bVar15;
   lib_append_text((char *)param_5,&UNK_f000_9cdc);
   local_1e = local_1e + 0xb; }
  else {
   lib_append_text((char *)param_5,&UNK_f000_9ce8);
   local_1e = 6; }
  return (byte *)(local_1e + -1); }
 bVar15 = (param_6 & 0x80) != 0;
 if (bVar15) {
  param_6 = param_6 & 0x7f; }
 local_c = (uint)!bVar15;
 local_1e = 0;
 local_20 = '\0';
 local_1f = '\0';
 local_21 = '\0';
 if (param_7 < 0) {
  param_7 = 6; }
 if ((param_6 == 0x67) || (param_6 == 0x47)) {
  local_20 = '\x01';
  if (param_7 == 0) {
   param_7 = 1; } }
 else {
  param_7 = param_7 + 1;
  if (param_6 == 0x66) {
   local_1f = '\x01'; } }
 local_28 = param_7;
 cVar17 = SBORROW2(param_7,0x11);
 cVar16 = param_7 + -0x11 < 0;
 if (0x11 < param_7) {
  local_28 = 0x11; }
 iVar9 = param_1;
 iVar12 = param_2;
 iVar24 = param_3;
 uVar10 = param_4;
 empty_FACFA();
 fp_test_d();
 if (cVar17 != cVar16) {
  param_5 = (byte *)C22(param_5._2_2_,(byte *)param_5 + 1);
  *pbVar4 = 0x2d;
  local_1e = local_1e + 1;
  param_4 = param_4 ^ 0x8000; }
 local_36 = param_1;
 iStack_34 = param_2;
 iStack_32 = param_3;
 local_30 = param_4;
 if ((param_4 & 0x7ff0) == 0) {
  local_2e = 0;
  local_21 = '\x01'; }
 else {
  lib_frexp_like((int *)((int)register0x00000010 + -0x48),unaff_SS,param_1,param_2,param_3,param_4,
      (int *)C22(unaff_SS,&local_38));
  uVar18 = long_multiply(0x134,0);
  iVar13 = 10;
  do {
   local_2e = (uint)(((ulong)((uVar18 & 0x10000) != 0) << 0x10 | uVar18 & 0xffff) >> 1);
   uVar18 = C22((int)((long)uVar18 >> 0x11),local_2e);
   iVar13 = iVar13 + -1; } while (iVar13 != 0);
  local_22 = (int)local_2e < 0;
  local_38 = local_2e;
  if ((bool)local_22) {
   local_38 = -local_2e; }
  local_6 = 0x34;
  uStack_4 = 0xf9c6;
  for (; local_38 != 0; local_38 = local_38 >> 1) {
   if ((local_38 & 1) != 0) {
    if (local_22 == '\0') {
     empty_FACFE();
     fp_op_local_d(); }
    else {
     empty_FACFE();
     fp_mul_local_d(); }
    store_double(unaff_DI,unaff_SI,(int)in_stack_0000ffb4,(int)((ulong)in_stack_0000ffb4 >> 0x10)); }
   local_6 = local_6 + 8; }
  empty_FACFA();
  cVar17 = '\0';
  cVar16 = '\0';
  fp_compare_d(0,0,0,0x3ff0,unaff_DI,unaff_SI,(int)in_stack_0000ffb4,
      (uint)((ulong)in_stack_0000ffb4 >> 0x10));
  if (cVar17 == cVar16) {
   empty_FACFA();
   cVar17 = '\0';
   cVar16 = '\0';
   fp_compare_d(0,0,0,0x4024,in_stack_0000ffb8,in_stack_0000ffba,(int)in_stack_0000ffbc,
       (uint)((ulong)in_stack_0000ffbc >> 0x10));
   if (cVar17 != cVar16) goto LAB_f000_b856;
   local_2e = local_2e + 1;
   in_stack_0000ffbc = 0x40240000;
   in_stack_0000ffba = 0;
   in_stack_0000ffb8 = 0;
   fp_op_local_d(); }
  else {
   local_2e = local_2e - 1;
   fp_mul_local_d(); }
  store_double(in_stack_0000ffb8,in_stack_0000ffba,(int)in_stack_0000ffbc,
      (int)((ulong)in_stack_0000ffbc >> 0x10)); }
LAB_f000_b856:
 uVar18 = C22(in_stack_0000ffba,in_stack_0000ffb8);
 if (((local_20 != '\0') && (-5 < (int)local_2e)) && ((int)local_2e < param_7)) {
  local_1f = '\x01'; }
 iVar13 = (int)((ulong)param_5 >> 0x10);
 pbVar21 = (byte *)param_5;
 local_a = param_5;
 local_14 = pbVar21;
 local_12 = iVar13;
 if (local_21 == '\0') {
  if (local_1f == '\0') {
   param_1 = local_36;
   param_2 = iStack_34;
   param_3 = iStack_32;
   param_4 = local_30;
   uVar8 = 1; }
  else {
   uVar8 = local_2e;
   if ((int)local_2e < 0) {
    uVar8 = 1; } }
  local_24 = uVar8;
  while( true ) {
   uVar18 = C22(in_stack_0000ffba,in_stack_0000ffb8);
   if ((int)local_24 < 9) break;
   uVar22 = 0x41cdcd65;
   uVar20 = 0;
   uVar14 = 0;
   fp_op_local_d();
   store_double(uVar14,uVar20,(int)uVar22,(int)((ulong)uVar22 >> 0x10));
   local_24 = local_24 - 9; }
  local_26 = 0;
  do {
   empty_FACFA();
   uVar19 = fp_double_to_ulong();
   uVar7 = (uint)(uVar19 >> 0x10);
   if (local_26 != 0) {
    iVar11 = 0;
    while (pbVar4 = local_a, piVar1 = (int *)(iVar11 * 4 + 0xe),
       uVar2 = (uint)((uint)uVar19 < *(uint *)(iVar11 * 4 + 0xc)), iVar3 = uVar7 - *piVar1,
       (SBORROW2(uVar7,*piVar1) != SBORROW2(iVar3,uVar2)) != (int)(iVar3 - uVar2) < 0) {
     local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
     *pbVar4 = 0x30;
     iVar11 = iVar11 + 1; } }
   local_2c = uVar19;
   if (uVar19 != 0) {
    pcVar5 = lib_long_to_text((uint)uVar19,uVar7,(char *)local_a);
    local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + (int)pcVar5);
    fp_long_to_double_mem();
    fp_sub_local_d();
    in_stack_0000ffbc = 0xf9c6b95f;
    store_double(iVar9,iVar12,iVar24,uVar10);
    uVar18 = uVar19; }
   uVar8 = uVar8 - local_24;
   if (uVar8 == 0) break;
   local_24 = 9;
   if (local_26 < 2) {
    in_stack_0000ffbc = 0x41cdcd65;
    uVar14 = 0;
    iVar11 = 0;
    fp_mul_local_d();
    store_double(iVar11,uVar14,(int)in_stack_0000ffbc,(int)((ulong)in_stack_0000ffbc >> 0x10));
    uVar18 = C22(uVar14,iVar11); }
   local_26 = local_26 + 1; } while (local_26 < 3);
  if (local_1f != '\0') {
   if (0x11 < (int)local_2e) {
    local_10 = (byte *)C22(local_12,local_14 + 0x11);
    while( true ) {
     if ((byte *)local_a <= (byte *)local_10) break;
     *local_10 = 0x30;
     local_10 = (byte *)C22(local_10._2_2_,(byte *)local_10 + 1); } }
   if ((int)local_2e < 0) {
    uVar8 = 1; }
   while (pbVar4 = local_a, uVar8 = uVar8 - 1, -1 < (int)uVar8) {
    local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
    *pbVar4 = 0x30; }
   if ((0x10 < (int)(local_2e + local_28)) && (local_28 = 0x11 - local_2e, local_28 < 1)) {
    local_21 = '\x01';
    local_28 = 1; } } }
 else {
  local_a = (byte *)C22(iVar13,pbVar21 + 1);
  *param_5 = 0x30; }
 pbVar4 = local_a;
 local_16 = (u16)((ulong)local_a >> 0x10);
 local_18 = (byte *)local_a;
 local_a = (byte *)C22(local_16,local_18 + 1);
 *pbVar4 = 0x2e;
 if (local_21 == '\0') {
  if ((local_1f != '\0') && ((int)local_2e < 0)) {
   empty_FACFA();
   fp_div_mem_d();
   store_double_stack(0xf9c6,(int)uVar18,(int)(uVar18 >> 0x10),(int)in_stack_0000ffbc,
       (int)((ulong)in_stack_0000ffbc >> 0x10));
   uVar10 = local_2e;
   while (pbVar4 = local_a, uVar10 = uVar10 + 1, uVar10 != 0) {
    local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
    *pbVar4 = 0x30; } }
  iVar9 = 0;
  do {
   if ((((param_4 & 0x7fff) == 0 && param_3 == 0) && param_2 == 0) && param_1 == 0) {
    local_24 = 9;
    while (pbVar4 = local_a, local_24 = local_24 - 1, -1 < (int)local_24) {
     local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
     *pbVar4 = 0x30; } }
   else {
    uVar22 = 0x41cdcd65;
    uVar20 = 0;
    uVar14 = 0;
    fp_mul_local_d();
    store_double(uVar14,uVar20,(int)uVar22,(int)((ulong)uVar22 >> 0x10));
    empty_FACFA();
    uVar19 = fp_double_to_ulong();
    iVar12 = 0;
    while( true ) {
     pbVar4 = local_a;
     local_2c._2_2_ = (uint)(uVar19 >> 0x10);
     local_2c._0_2_ = (uint)uVar19;
     piVar1 = (int *)(iVar12 * 4 + 0xe);
     uVar10 = (uint)((uint)local_2c < *(uint *)(iVar12 * 4 + 0xc));
     iVar24 = local_2c._2_2_ - *piVar1;
     if ((SBORROW2(local_2c._2_2_,*piVar1) != SBORROW2(iVar24,uVar10)) ==
       (int)(iVar24 - uVar10) < 0) break;
     local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
     *pbVar4 = 0x30;
     iVar12 = iVar12 + 1; }
    pcVar5 = lib_long_to_text((uint)local_2c,local_2c._2_2_,(char *)local_a);
    local_2c = uVar19;
    local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + (int)pcVar5);
    if (param_7 < 10) break;
    if (iVar9 == 0) {
     fp_long_to_double_mem();
     fp_sub_local_d();
     store_double((int)uVar18,(int)(uVar18 >> 0x10),(int)in_stack_0000ffbc,
         (int)((ulong)in_stack_0000ffbc >> 0x10)); } }
   iVar9 = iVar9 + 1; } while (iVar9 < 2);
  if ((local_20 != '\0') && (local_1f != '\0')) {
   local_28 = local_28 - local_2e; }
  local_10 = (byte *)C22(local_16,local_18 + local_28 + 1);
  while( true ) {
   if ((byte *)local_a <= (byte *)local_10) break;
   *local_10 = 0x30;
   local_10 = (byte *)C22(local_10._2_2_,(byte *)local_10 + 1); } }
 else {
  iVar9 = param_7;
  while (pbVar4 = local_a, iVar9 = iVar9 + -1, iVar9 != 0) {
   local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
   *pbVar4 = 0x30; } }
 *local_a = 0;
 if (local_20 == '\0') {
  local_10 = (byte *)C22(local_16,local_18 + param_7);
  while (pbVar4 = local_a, (byte *)local_a <= local_18 + param_7) {
   local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
   *pbVar4 = 0x30; } }
 else {
  if (param_7 < local_28) {
   param_7 = local_28; }
  pbVar6 = local_14 + param_7;
  if (local_18 <= pbVar6) {
   pbVar6 = pbVar6 + 1; }
  local_10 = (byte *)C22(local_12,pbVar6);
  if ((byte *)local_a < pbVar6) {
   local_10 = local_a; } }
 pbVar4 = local_10;
 local_18 = local_18 + local_28;
 local_1c = (byte *)C22(local_16,local_18);
 local_a = (byte *)C22(local_16,local_18);
 local_10 = pbVar4;
 if ('4' < (char)*local_a) {
  do {
   pbVar6 = (byte *)local_a;
   local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + -1);
   if (*local_a == 0x2e) {
    local_a = (byte *)C22(local_a._2_2_,pbVar6 + -2); }
   *local_a = *local_a + 1;
   if ((char)*local_a < ':') goto LAB_f000_bc70;
   *local_a = 0x30;
   pbVar6 = (byte *)local_a; } while ((local_a._2_2_ != iVar13) || ((byte *)local_a != pbVar21));
  local_10 = (byte *)C22(local_10._2_2_,(byte *)local_10 + 1);
  local_1c = (byte *)C22(local_16,local_18 + 1);
  pbVar23 = (byte *)C22(local_16,local_18 + 1);
  while( true ) {
   pbVar21 = (byte *)pbVar23;
   iVar9 = (int)((ulong)pbVar23 >> 0x10);
   if ((iVar9 == local_a._2_2_) && (pbVar21 == (byte *)local_a)) break;
   *pbVar23 = pbVar21[-1];
   pbVar23 = (byte *)C22(iVar9,pbVar21 + -1); }
  *local_a = 0x31;
  local_14 = pbVar6;
  if (local_1f == '\0') {
   local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
   *local_a = 0x2e;
   local_a = (byte *)C22(local_a._2_2_,pbVar6 + 2);
   *local_a = 0x30;
   local_2e = local_2e + 1;
   local_10 = pbVar4; } }
LAB_f000_bc70:
 *local_1c = 0x30;
 *local_10 = 0;
 local_a = local_10;
 if ((local_20 != '\0') && (local_c != 0)) {
  do {
   pbVar4 = local_a;
   local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + -1); } while (*local_a == 0x30);
  *pbVar4 = 0;
  param_6 = param_6 - 2;
  local_a = pbVar4; }
 uVar14 = (u16)((ulong)local_a >> 0x10);
 if ((((byte *)local_a)[-1] == 0x2e) && (local_c != 0)) {
  local_a = (byte *)C22(uVar14,(byte *)local_a + -1);
  *local_a = 0; }
 pbVar4 = local_a;
 if (local_1f == '\0') {
  pbVar21 = (byte *)local_a;
  local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
  *pbVar4 = param_6;
  if ((int)local_2e < 0) {
   *local_a = 0x2d;
   local_2e = -local_2e; }
  else {
   *local_a = 0x2b; }
  local_a = (byte *)C22(local_a._2_2_,pbVar21 + 2);
  pbVar4 = local_a;
  if (99 < (int)local_2e) {
   local_a = (byte *)C22(local_a._2_2_,pbVar21 + 3);
   *pbVar4 = (char)((int)local_2e / 100) + 0x30;
   local_2e = (int)local_2e % 100; }
  pbVar4 = local_a;
  pbVar21 = (byte *)local_a;
  local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + 1);
  pbVar23 = local_a;
  *pbVar4 = (char)((int)local_2e / 10) + 0x30;
  local_a = (byte *)C22(local_a._2_2_,pbVar21 + 2);
  *pbVar23 = (char)((int)local_2e % 10) + 0x30;
  *local_a = 0; }
 return (byte *)local_a + (local_1e - (int)local_14);
/* ==== FBD5C FBD5:000C lib_frexp_like */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
void __cdecl16far
lib_frexp_like(int *param_1,u16 param_2,int param_3,int param_4,int param_5,uint param_6,
   int *param_7)
 if ((((param_6 & 0x7fff) == 0 && param_5 == 0) && param_4 == 0) && param_3 == 0) {
  *param_7 = 0; }
 else {
  *param_7 = ((param_6 & 0x7ff0) >> 4) - 0x3fe; }
 *param_1 = param_3;
 param_1[1] = param_4;
 param_1[2] = param_5;
 param_1[3] = param_6;
 return;
/* ==== FBDDE FBDD:000E lib_init_heap_and_files */
void lib_init_heap_and_files(void)
 lib_files_p198 = 1;
 lib_files_p19A = 0;
 lib_files_p1C8 = (u16 *)&lib_files_p1C8;
 lib_files_p1CA = 0x40;
 lib_files_p1CE = (u16 *)&lib_files_p1C8;
 lib_files_p1D0 = 0x40;
 lib_files_pAD = 0;
 lib_files_pAC = 5;
 lib_files_pB9 = 1;
 lib_files_pB8 = 6;
 lib_files_pC5 = 2;
 lib_files_pC4 = 6;
 lib_files_pD1 = 3;
 lib_files_pD0 = 7;
 lib_files_pDD = 4;
 lib_files_pDC = 6;
 lib_files = 0;
 lib_files_p2 = 0;
 main();
 lib_exit_flush();
 return;
/* ==== FBE5E FBE5:000E lib_exit_flush */
void lib_exit_flush(void)
 
 lib_run_atexit();
 iVar1 = 0;
 puVar2 = (u16 *)0x5614;
 do {
  if ((*(byte *)(puVar2 + 5) & 3) != 0) {
   lib_fclose((u16 *)C22(0x40,puVar2)); }
  puVar2 = puVar2 + 6;
  iVar1 = iVar1 + 1; } while (iVar1 < 0x14);
 run_time_error_stop();
 return;
/* ==== FBE96 FBE9:0006 lib_fclose */
undefined2 lib_fclose(undefined2 *param_1)
 
 uVar3 = 0;
 uVar4 = (u16)((ulong)param_1 >> 0x10);
 puVar2 = (u16 *)param_1;
 if ((*(byte *)(puVar2 + 5) & 3) == 0) {
  uVar3 = 0xffff; }
 else {
  if ((*(byte *)(puVar2 + 5) & 2) != 0) {
   uVar3 = lib_fflush(param_1); }
  if ((*(byte *)(puVar2 + 5) & 8) != 0) {
   lib_free(puVar2[3],puVar2[4]);
   *(byte *)(puVar2 + 5) = *(byte *)(puVar2 + 5) & 0xf7; }
  iVar1 = empty_FBF30();
  if (iVar1 == -1) {
   uVar3 = 0xffff; }
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[2] = 0;
  *param_1 = 0;
  puVar2[1] = 0;
  *(u8 *)(puVar2 + 5) = 0; }
 return uVar3;
/* ==== FBF30 FBF3:0000 empty_FBF30 */
undefined2 empty_FBF30(void)
 return 0;
/* ==== FBF34 FBF3:0004 lib_far_to_linear */
int lib_far_to_linear(uint param_1,uint param_2)
 
 iVar3 = 0xc;
 uVar2 = param_1;
 do {
  uVar1 = param_2 & 1;
  param_2 = param_2 >> 1;
  uVar2 = (uint)(CONCAT12(uVar1 != 0,uVar2) >> 1);
  iVar3 = iVar3 + -1; } while (iVar3 != 0);
 return (uVar2 & 0xfff0) + param_1;
/* ==== FBF54 FBF3:0024 lib_linear_to_far */
uint lib_linear_to_far(uint param_1)
 
 uVar1 = param_1 & 0xfff0;
 iVar2 = 0xc;
 do {
  uVar1 = uVar1 << 1;
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return uVar1 | param_1 & 0xf;
/* ==== FBF7E FBF3:004E lib_malloc (no caller found) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
int lib_malloc(uint param_1)
 
 if ((param_1 != 0) && (param_1 < 0xffea)) {
  uVar3 = (param_1 + 5) / 6;
  uVar4 = uVar3 + 1;
  uVar11 = (u16)((ulong)_m5b40 >> 0x10);
  puVar10 = (uint *)_m5b40;
  local_a = _m5b40;
  if (lib_files_p1D2 == '\0') {
   do {
    puVar1 = (uint *)*puVar10;
    uVar8 = puVar10[1];
    local_6 = (uint *)C22(uVar8,puVar1);
    if (uVar4 <= puVar1[2]) {
     uVar11 = (u16)((ulong)local_a >> 0x10);
     if (uVar3 + 3 < puVar1[2]) {
      lVar12 = (ulong)uVar4 * 6;
      uVar3 = lib_far_to_linear((uint)puVar1,uVar8);
      uVar3 = lib_linear_to_far(uVar3);
      *local_a = uVar3 + (int)lVar12;
      ((uint *)local_a)[1] = (uint)((ulong)lVar12 >> 0x10);
      *(int *)((int)*(undefined4 *)local_a + 4) = puVar1[2] - uVar4;
      uVar3 = puVar1[1];
      puVar2 = *(uint **)local_a;
      *puVar2 = *local_6;
      ((uint *)puVar2)[1] = uVar3;
      puVar1[2] = uVar4; }
     else {
      uVar3 = puVar1[1];
      *local_a = *local_6;
      ((uint *)local_a)[1] = uVar3; }
     _m5b40 = local_a;
     uVar3 = lib_far_to_linear((uint)puVar1,uVar8);
     uVar3 = lib_linear_to_far(uVar3);
     return uVar3 + 6; }
    iVar5 = lib_far_to_linear((uint)puVar1,uVar8);
    uVar7 = uVar8;
    iVar6 = lib_far_to_linear((uint)lib_files_p1CE,lib_files_p1D0);
    if ((uVar7 == uVar8) && (iVar5 == iVar6)) {
     uVar8 = 0x80;
     if (0x7f < uVar4) {
      uVar8 = uVar4; }
     uVar9 = (uint)((ulong)uVar8 * 6 >> 0x10);
     uVar7 = lib_sbrk((uint)((ulong)uVar8 * 6));
     if ((uVar9 == 0xffff) && (uVar7 == 0xffff)) {
      return 0; }
     *(uint *)(uVar7 + 4) = uVar8;
     uVar8 = lib_far_to_linear(uVar7,uVar9);
     uVar8 = lib_linear_to_far(uVar8);
     lib_free(uVar8 + 6,uVar9);
     local_6 = _m5b40; }
    uVar11 = (u16)((ulong)local_6 >> 0x10);
    local_a = local_6;
    puVar10 = (uint *)local_6; } while( true ); } }
 return 0;
/* ==== FC117 FBF3:01E7 lib_free */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void lib_free(uint param_1,uint param_2)
 
 if (param_2 == 0 && param_1 == 0) {
  return; }
 uVar1 = lib_far_to_linear(param_1,param_2);
 uVar9 = in_DX - (uint)(uVar1 < 6);
 puVar2 = (uint *)lib_linear_to_far(uVar1 - 6);
 local_6 = (uint *)C22(uVar9,puVar2);
 local_a = _m5b40;
 uVar1 = uVar9;
 do {
  uVar3 = lib_far_to_linear((uint)puVar2,uVar9);
  uVar13 = uVar1;
  uVar4 = lib_far_to_linear((uint)(uint *)local_a,local_a._2_2_);
  if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
   uVar3 = lib_far_to_linear((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
   if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_c24d; }
  uVar3 = lib_far_to_linear((uint)(uint *)local_a,local_a._2_2_);
  uVar13 = uVar1;
  uVar4 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
  if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
   uVar3 = lib_far_to_linear((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = lib_far_to_linear((uint)(uint *)local_a,local_a._2_2_);
   if ((uVar1 < uVar13) || ((uVar13 == uVar1 && (uVar4 <= uVar3)))) {
LAB_f000_c24d:
    lVar14 = (ulong)puVar2[2] * 6;
    uVar1 = lib_far_to_linear((uint)puVar2,uVar9);
    uVar3 = lib_linear_to_far(uVar1);
    uVar10 = (uint)((ulong)lVar14 >> 0x10);
    uVar3 = uVar3 + (int)lVar14;
    lVar14 = (ulong)((uint *)local_a)[2] * 6;
    uVar1 = lib_far_to_linear((uint)(uint *)local_a,local_a._2_2_);
    uVar4 = lib_linear_to_far(uVar1);
    uVar11 = (uint)((ulong)lVar14 >> 0x10);
    uVar4 = uVar4 + (int)lVar14;
    uVar1 = uVar11;
    uVar5 = lib_far_to_linear((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar6 = lib_far_to_linear(uVar4,uVar11);
    if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
     uVar5 = lib_far_to_linear(uVar3,uVar10);
     uVar13 = uVar1;
     uVar6 = lib_far_to_linear(uVar4,uVar11);
     if (uVar1 < uVar13) {
      lib_files_p1D2 = 1;
      return; }
     if ((uVar13 == uVar1) && (uVar6 < uVar5)) {
      lib_files_p1D2 = 1;
      return; } }
    uVar5 = lib_far_to_linear((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar6 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
    if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
     uVar5 = lib_far_to_linear(uVar3,uVar10);
     uVar13 = uVar1;
     uVar6 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
     if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 < uVar5)))) {
      lib_files_p1D2 = 1;
      return; } }
    iVar7 = lib_far_to_linear((uint)puVar2,uVar9);
    uVar13 = uVar1;
    iVar8 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
    if ((uVar13 != uVar1) || (iVar7 != iVar8)) {
     uVar5 = lib_far_to_linear((uint)puVar2,uVar9);
     uVar13 = uVar1;
     uVar6 = lib_far_to_linear((uint)(uint *)local_a,local_a._2_2_);
     if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 <= uVar5)))) {
      uVar5 = lib_far_to_linear(uVar3,uVar10);
      uVar13 = uVar1;
      uVar6 = lib_far_to_linear(uVar4,uVar11);
      if (uVar13 <= uVar1) {
       if (uVar13 != uVar1) {
        _m5b40 = local_a;
        return; }
       if (uVar5 <= uVar6) {
        _m5b40 = local_a;
        return; } } }
     iVar7 = lib_far_to_linear(uVar3,uVar10);
     uVar3 = uVar1;
     iVar8 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
     puVar12 = (uint *)local_a;
     uVar13 = local_a._2_2_;
     if ((uVar3 == uVar1) && (iVar7 == iVar8)) {
      puVar2[2] = puVar2[2] + *(int *)((int)*(undefined4 *)local_a + 4);
      puVar12 = (uint *)*(uint **)local_a;
      uVar13 = (uint)((ulong)*(uint **)local_a >> 0x10); }
     uVar1 = puVar12[1];
     *local_6 = *puVar12;
     puVar2[1] = uVar1;
     iVar7 = lib_far_to_linear(uVar4,uVar11);
     uVar13 = uVar1;
     iVar8 = lib_far_to_linear((uint)puVar2,uVar9);
     if ((uVar13 == uVar1) && (iVar7 == iVar8)) {
      ((uint *)local_a)[2] = ((uint *)local_a)[2] + puVar2[2];
      uVar9 = puVar2[1];
      puVar2 = (uint *)*local_6; }
     *local_a = (uint)puVar2;
     ((uint *)local_a)[1] = uVar9; }
    _m5b40 = local_a;
    return; }
   uVar3 = lib_far_to_linear((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
   if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_c24d; }
  uVar1 = ((uint *)local_a)[1];
  local_a = (uint *)C22(uVar1,(uint *)*local_a); } while( true );
/* ==== FC29B FB07:122B lib_heap_step */
void lib_heap_step(void)
 
 *(u16 *)(unaff_BP + -0x10) = in_AX;
 *(uint *)(unaff_BP + -0xe) = in_DX;
 uVar4 = lib_far_to_linear(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
 uVar14 = in_DX;
 uVar5 = lib_far_to_linear(*(uint *)(unaff_BP + -0x10),*(uint *)(unaff_BP + -0xe));
 if ((uVar14 <= in_DX) && ((uVar14 != in_DX || (uVar4 < uVar5)))) {
  uVar4 = lib_far_to_linear(*(uint *)(unaff_BP + -0xc),*(uint *)(unaff_BP + -10));
  uVar14 = in_DX;
  uVar5 = lib_far_to_linear(*(uint *)(unaff_BP + -0x10),*(uint *)(unaff_BP + -0xe));
  if (in_DX < uVar14) {
   lib_files_p1D2 = 1;
   return; }
  if ((uVar14 == in_DX) && (uVar5 < uVar4)) {
   lib_files_p1D2 = 1;
   return; } }
 uVar4 = lib_far_to_linear(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
 puVar2 = (uint *)*(undefined4 *)(unaff_BP + -8);
 uVar14 = in_DX;
 uVar5 = lib_far_to_linear(*puVar2,((uint *)puVar2)[1]);
 if ((uVar14 <= in_DX) && ((uVar14 != in_DX || (uVar4 < uVar5)))) {
  uVar4 = lib_far_to_linear(*(uint *)(unaff_BP + -0xc),*(uint *)(unaff_BP + -10));
  puVar2 = (uint *)*(undefined4 *)(unaff_BP + -8);
  uVar14 = in_DX;
  uVar5 = lib_far_to_linear(*puVar2,((uint *)puVar2)[1]);
  if ((in_DX <= uVar14) && ((uVar14 != in_DX || (uVar5 < uVar4)))) {
   lib_files_p1D2 = 1;
   return; } }
 iVar6 = lib_far_to_linear(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
 puVar2 = (uint *)*(undefined4 *)(unaff_BP + -8);
 uVar14 = in_DX;
 iVar7 = lib_far_to_linear(*puVar2,((uint *)puVar2)[1]);
 if ((uVar14 != in_DX) || (iVar6 != iVar7)) {
  uVar4 = lib_far_to_linear(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
  uVar14 = in_DX;
  uVar5 = lib_far_to_linear(*(uint *)(unaff_BP + -8),*(uint *)(unaff_BP + -6));
  if ((in_DX <= uVar14) && ((uVar14 != in_DX || (uVar5 <= uVar4)))) {
   uVar4 = lib_far_to_linear(*(uint *)(unaff_BP + -0xc),*(uint *)(unaff_BP + -10));
   uVar14 = in_DX;
   uVar5 = lib_far_to_linear(*(uint *)(unaff_BP + -0x10),*(uint *)(unaff_BP + -0xe));
   if ((uVar14 <= in_DX) && ((uVar14 != in_DX || (uVar4 <= uVar5)))) goto LAB_f000_c47e; }
  iVar6 = lib_far_to_linear(*(uint *)(unaff_BP + -0xc),*(uint *)(unaff_BP + -10));
  puVar2 = (uint *)*(undefined4 *)(unaff_BP + -8);
  uVar14 = in_DX;
  iVar7 = lib_far_to_linear(*puVar2,((uint *)puVar2)[1]);
  if ((uVar14 == in_DX) && (iVar6 == iVar7)) {
   piVar1 = (int *)((int)*(undefined4 *)(unaff_BP + -4) + 4);
   *piVar1 = *piVar1 + *(int *)((int)*(undefined4 *)*(undefined4 *)(unaff_BP + -8) + 4);
   uVar12 = (u16)((ulong)*(u16 **)*(undefined4 *)(unaff_BP + -8) >> 0x10);
   puVar11 = (u16 *)*(u16 **)*(undefined4 *)(unaff_BP + -8); }
  else {
   uVar12 = (u16)((ulong)*(undefined4 *)(unaff_BP + -8) >> 0x10);
   puVar11 = (u16 *)(u16 *)*(undefined4 *)(unaff_BP + -8); }
  iVar6 = puVar11[1];
  puVar3 = (u16 *)*(undefined4 *)(unaff_BP + -4);
  *puVar3 = *puVar11;
  ((u16 *)puVar3)[1] = iVar6;
  iVar8 = lib_far_to_linear(*(uint *)(unaff_BP + -0x10),*(uint *)(unaff_BP + -0xe));
  iVar7 = iVar6;
  iVar9 = lib_far_to_linear(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
  if ((iVar7 == iVar6) && (iVar8 == iVar9)) {
   piVar1 = (int *)((int)*(undefined4 *)(unaff_BP + -8) + 4);
   *piVar1 = *piVar1 + *(int *)((int)*(undefined4 *)(unaff_BP + -4) + 4);
   puVar3 = (u16 *)*(undefined4 *)(unaff_BP + -4);
   uVar12 = *puVar3;
   uVar10 = ((u16 *)puVar3)[1];
   uVar13 = (u16)((ulong)*(undefined4 *)(unaff_BP + -8) >> 0x10);
   puVar11 = (u16 *)(u16 *)*(undefined4 *)(unaff_BP + -8); }
  else {
   uVar13 = (u16)((ulong)*(undefined4 *)(unaff_BP + -8) >> 0x10);
   puVar11 = (u16 *)(u16 *)*(undefined4 *)(unaff_BP + -8);
   uVar12 = *(u16 *)(unaff_BP + -4);
   uVar10 = *(u16 *)(unaff_BP + -2); }
  *puVar11 = uVar12;
  puVar11[1] = uVar10; }
LAB_f000_c47e:
 lib_files_p1D0 = (int)((ulong)*(undefined4 *)(unaff_BP + -8) >> 0x10);
 lib_files_p1CE = (int)*(undefined4 *)(unaff_BP + -8);
 return;
/* ==== FC48E FC48:000E lib_sbrk */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
uint lib_sbrk(uint param_1)
 
 uVar1 = lib_stack_limit_p2;
 if (param_1 != 0) {
  if ((lib_stack_limit_p8 == 0) && (lib_stack_limit_p6 < param_1)) {
   lib_files_p192 = 0xc;
   uVar1 = 0xffff; }
  else {
   bVar2 = lib_stack_limit_p6 < param_1;
   lib_stack_limit_p6 = lib_stack_limit_p6 - param_1;
   lib_stack_limit_p8 = lib_stack_limit_p8 - (uint)bVar2;
   if (lib_stack_limit_p2 + param_1 < lib_stack_limit_p2) {
    lib_stack_limit_p4 = lib_stack_limit_p4 + 0x1000; }
   _m0da2 = C22(lib_stack_limit_p4,lib_stack_limit_p2 + param_1); } }
 return uVar1;
/* ==== FC50E FC50:000E lib_fflush */
/* WARNING: Instruction at (ram,0x000fc589) overlaps instruction at (ram,0x000fc588)
  */
undefined2 lib_fflush(int *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 piVar2 = (int *)param_1;
 if ((((*(byte *)(piVar2 + 5) & 6) == 2) && (piVar2[3] != 0 || piVar2[4] != 0)) &&
  (0 < *param_1 - piVar2[3])) {
  piVar2[2] = 0x200;
  iVar1 = piVar2[4];
  *param_1 = piVar2[3];
  piVar2[1] = iVar1;
  empty_FC58E(); }
 *(byte *)(piVar2 + 5) = *(byte *)(piVar2 + 5) | 0x20;
 return 0xffff;
/* ==== FC58E FC58:000E empty_FC58E */
undefined2 empty_FC58E(void)
 return 0;
/* ==== FC59C FC58:001C lib_atexit (no caller found) */
undefined2 lib_atexit(undefined2 param_1,undefined2 param_2)
 
 if (lib_files_p84 == 0x20) {
  return 1; }
 iVar1 = lib_files_p84 * 4;
 lib_files_p84 = lib_files_p84 + 1;
 *(u16 *)(iVar1 + 0x5576) = param_1;
 *(u16 *)(iVar1 + 0x5578) = param_2;
 return 0;
/* ==== FC5C9 FC59:0039 lib_run_atexit */
void lib_run_atexit(void)
 
 while (0 < lib_files_p84) {
  lib_files_p84 = lib_files_p84 + -1;
  puVar1 = (u16 *)(lib_files_p84 * 4 + 0x5576);
  (*(code *)*puVar1)(0xfc59); }
 return;
/* ==== FC5E8 FC5E:0008 lib_init_variables */
void lib_init_variables(void)
 
 pcVar2 = (char *)return_init_table();
 local_12 = (char *)C22(in_DX,pcVar2);
 if (*local_12 != -1) {
  bVar1 = true;
  while (bVar1) {
   local_8 = local_12;
   local_12 = lib_init_read_entry(local_12,(int *)C22(unaff_SS,&local_e),
            (char *)C22(unaff_SS,&local_3),(int *)C22(unaff_SS,&local_a));
   local_8 = local_12;
   if (local_3 == -0x7c) {
    lib_init_block_a((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -0x7a) {
    lib_init_block_b((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -1) {
    bVar1 = false; }
   else {
    run_time_error_stop();
    local_12 = local_8; } } }
 return;
/* ==== FC692 FC5E:00B2 lib_init_block_a */
void near lib_init_block_a(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 lib_init_zero(pbVar2 + 3,uVar3,C11(pbVar2[1],bVar1),(int *)C22(unaff_SS,&local_4),
     in_stack_00000006 - 3);
 return;
/* ==== FC6DF FC5E:00FF lib_init_block_b */
void near lib_init_block_b(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 lib_init_pattern((char *)C22(uVar3,pbVar2 + 3),C11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
     (char *)C22(in_stack_0000000a,in_stack_00000008));
 return;
/* ==== FC732 FC5E:0152 lib_init_next */
undefined1 * near lib_init_next(undefined1 *param_1)
 
 iVar2 = return_3();
 if (iVar2 != 3) {
  run_time_error_stop(); }
 puVar1 = (u8 *)param_1;
 param_1 = (u8 *)C22(param_1._2_2_,(u8 *)param_1 + 1);
 uVar3 = C11(puVar1[2],*param_1);
 puVar1 = puVar1 + 3;
 param_1 = (u8 *)C22(param_1._2_2_,puVar1);
 lib_set_pointer(puVar1,param_1._2_2_,(uint *)C22(unaff_SS,&local_4),
     (uint *)C22(unaff_SS,&local_6),1);
 lib_long_shift(local_4,local_6,(int *)C22(unaff_SS,&local_a));
 bVar4 = CARRY2(local_a,uVar3);
 local_a = local_a + uVar3;
 local_8 = local_8 + bVar4;
 lib_normalise_pointer(local_a,local_8,(uint *)C22(unaff_SS,&local_4),(uint *)C22(unaff_SS,&local_6),1)
 ;
 lib_make_pointer(local_4,local_6,(uint *)C22(unaff_SS,&param_1),1);
 return param_1;
/* ==== FC7D2 FC5E:01F2 lib_init_pattern */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
char * __cdecl16near
lib_init_pattern(char *param_1,u16 param_2,int *param_3,u16 param_4,char *param_5)
 
 pcVar5 = param_1;
 if (*param_5 != '\0') {
  lib_files_p1D4 = 0;
  _m5b5c = &lib_buffer;
  *param_5 = '\0'; }
 pcVar4 = (char *)param_1;
 uVar7 = param_1._2_2_;
 param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
 pcVar3 = param_1;
 param_1 = (char *)C22(param_1._2_2_,pcVar4 + 2);
 pcVar6 = param_1;
 param_1 = (char *)C22(param_1._2_2_,pcVar4 + 3);
 cVar1 = *pcVar6;
 cVar2 = *param_1;
 param_1 = (char *)C22(local_4,local_6);
 for (local_8 = C11(*pcVar3,*pcVar5); 0 < local_8; local_8 = local_8 + -1) {
  param_1 = (char *)C22(uVar7,pcVar4 + 4);
  pcVar5 = param_1;
  if (C11(cVar2,cVar1) == 0) {
   param_1 = (char *)C22(uVar7,pcVar4 + 5);
   iVar8 = (int)*pcVar5;
   while( true ) {
    pcVar5 = param_1;
    if (iVar8 < 1) break;
    if (lib_files_p1D4 == 0x14) {
     lib_init_zero((u8 *)&lib_buffer,0x40,param_2,(int *)C22(param_4,param_3),0x14);
     lib_files_p1D4 = 0;
     _m5b5c = &lib_buffer; }
    pcVar3 = _m5b5c;
    param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
    _m5b5c = (char *)C22(_m5b5e,lib_buffer_p14 + 1);
    *pcVar3 = *pcVar5;
    lib_files_p1D4 = lib_files_p1D4 + 1;
    iVar8 = iVar8 + -1; } }
  else {
   param_1 = (char *)C22(uVar7,pcVar4 + 4);
   for (iVar8 = 1; iVar8 <= C11(cVar2,cVar1); iVar8 = iVar8 + 1) {
    param_1 = lib_init_pattern(param_1,param_2,param_3,param_4,param_5); } } }
 if (0 < (int)lib_files_p1D4) {
  lib_init_zero((u8 *)&lib_buffer,0x40,param_2,(int *)C22(param_4,param_3),lib_files_p1D4
     );
  lib_files_p1D4 = 0;
  _m5b5c = &lib_buffer; }
 return param_1;
/* ==== FC931 FC5E:0351 lib_init_zero */
void __cdecl16near
lib_init_zero(u16 param_1,u16 param_2,u16 param_3,int *param_4,uint param_5)
 
 puVar1 = (u16 *)*param_4;
 lib_set_pointer(param_1,param_2,(u16 *)C22(unaff_SS,&local_4),
     (u16 **)C22(unaff_SS,&local_6),1);
 copy_words(local_4,local_6,param_3,puVar1,param_5);
 *param_4 = (int)puVar1 + param_5;
 return;
/* ==== FC97C FC5E:039C lib_init_read_entry */
char * near lib_init_read_entry(char *param_1,int *param_2,char *param_3,int *param_4)
 
 if (*param_1 == -1) {
  *param_3 = -1; }
 else {
  if (*param_1 != -0x76) {
   if (*param_1 == -2) {
    param_1 = lib_init_next(param_1); }
   *param_3 = *param_1;
   pcVar1 = (char *)param_1;
   param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
   cVar2 = *param_1;
   param_1 = (char *)C22(param_1._2_2_,pcVar1 + 2);
   cVar3 = *param_1;
   pcVar1 = pcVar1 + 3;
   param_1 = (char *)C22(param_1._2_2_,pcVar1);
   *param_2 = (int)pcVar1;
   ((int *)param_2)[1] = param_1._2_2_;
   for (iVar4 = 0; iVar4 < C11(cVar3,cVar2); iVar4 = iVar4 + 1) {
    param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1); }
   *param_4 = C11(cVar3,cVar2);
   return param_1; }
  *param_3 = -0x76; }
 *param_4 = 0;
 return param_1;
/* ==== FCA46 FC5E:0466 lib_make_pointer */
void near lib_make_pointer(uint param_1,uint param_2,uint *param_3,int param_4)
 
 if (param_4 == 0) {
  if (param_1 != 0x40) {
   run_time_error_stop();
   return; }
  uVar3 = 0; }
 else {
  uVar2 = (int)param_2 >> 0xf;
  uVar3 = (int)param_1 >> 0xf;
  iVar1 = 0x10;
  do {
   bVar4 = (int)param_1 < 0;
   param_1 = param_1 << 1;
   uVar3 = uVar3 << 1 | (uint)bVar4;
   iVar1 = iVar1 + -1; } while (iVar1 != 0);
  param_2 = param_1 | param_2;
  uVar3 = uVar3 | uVar2; }
 *param_3 = param_2;
 ((uint *)param_3)[1] = uVar3;
 return;
/* ==== FCA95 FC5E:04B5 lib_set_pointer */
void __cdecl16near
lib_set_pointer(u16 param_1,u16 param_2,u16 *param_3,u16 *param_4,int param_5)
 if (param_5 == 0) {
  param_2 = 0x40; }
 *param_3 = param_2;
 *param_4 = param_1;
 return;
/* ==== FCAB9 FC5E:04D9 lib_long_shift */
void near lib_long_shift(uint param_1,uint param_2,int *param_3)
 
 uVar2 = (int)param_1 >> 0xf;
 iVar1 = 4;
 do {
  bVar3 = (int)param_1 < 0;
  param_1 = param_1 * 2;
  uVar2 = uVar2 << 1 | (uint)bVar3;
  iVar1 = iVar1 + -1; } while (iVar1 != 0);
 *param_3 = param_1 + param_2;
 ((int *)param_3)[1] = uVar2 + ((int)param_2 >> 0xf) + (uint)CARRY2(param_1,param_2);
 return;
/* ==== FCAE1 FC5E:0501 lib_normalise_pointer */
void near lib_normalise_pointer(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)
 
 if (param_5 == 0) {
  *param_3 = 0x40;
  *param_4 = param_1 + *param_3 * -0x10;
  return; }
 iVar3 = 4;
 uVar2 = param_1;
 do {
  uVar1 = param_2 & 1;
  param_2 = param_2 >> 1;
  uVar2 = (uint)(CONCAT12(uVar1 != 0,uVar2) >> 1);
  iVar3 = iVar3 + -1; } while (iVar3 != 0);
 *param_3 = uVar2;
 *param_4 = param_1 & 0xf;
 return;
/* ==== FCB2C FC5E:054C lib_return_1 (no caller found) */
/* WARNING: Instruction at (ram,0x000fcb4a) overlaps instruction at (ram,0x000fcb49)
  */
undefined2 near lib_return_1(void)
 return_3();
 return 1;
/* ==== FCB50 FCB5:0000 lib_assert */
void lib_assert(void)
 
 empty_FC58E();
 if (in_stack_0000000a != 0) {
  run_time_error_stop(); }
 return;
/* ==== FD880 FCB5:0D30 old_lib_sbrk (no caller found) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
undefined2 old_lib_sbrk(uint param_1)
 
 uVar1 = s_Insufficient_memory_0000_0dcf._19_2_;
 if (param_1 != 0) {
  if ((s_____STACK_OVERFLOW_____0000_0de5._3_2_ == 0) &&
   ((uint)s_____STACK_OVERFLOW_____0000_0de5._1_2_ < param_1)) {
   z_bins_p120 = 0xc;
   uVar1._0_1_ = -1;
   uVar1._1_1_ = -1; }
  else {
   bVar2 = (uint)s_____STACK_OVERFLOW_____0000_0de5._1_2_ < param_1;
   s_____STACK_OVERFLOW_____0000_0de5._1_2_ = s_____STACK_OVERFLOW_____0000_0de5._1_2_ - param_1;
   s_____STACK_OVERFLOW_____0000_0de5._3_2_ =
     s_____STACK_OVERFLOW_____0000_0de5._3_2_ - (uint)bVar2;
   if (s_Insufficient_memory_0000_0dcf._19_2_ + param_1 <
     (uint)s_Insufficient_memory_0000_0dcf._19_2_) {
    s_Insufficient_memory_0000_0dcf_21 = s_Insufficient_memory_0000_0dcf_21 + 0x1000; }
   ram0x00000de2 =
     C22(s_Insufficient_memory_0000_0dcf_21,
          s_Insufficient_memory_0000_0dcf._19_2_ + param_1); } }
 return uVar1;
/* ==== FD900 FCB5:0DB0 old_lib_fflush (no caller found) */
/* WARNING: Instruction at (ram,0x000fd97b) overlaps instruction at (ram,0x000fd97a)
  */
undefined2 old_lib_fflush(int *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 piVar2 = (int *)param_1;
 if ((((*(byte *)(piVar2 + 5) & 6) == 2) && (piVar2[3] != 0 || piVar2[4] != 0)) &&
  (0 < *param_1 - piVar2[3])) {
  piVar2[2] = 0x200;
  iVar1 = piVar2[4];
  *param_1 = piVar2[3];
  piVar2[1] = iVar1;
  empty_FD980(); }
 *(byte *)(piVar2 + 5) = *(byte *)(piVar2 + 5) | 0x20;
 return 0xffff;
/* ==== FD980 FD98:0000 empty_FD980 */
undefined2 empty_FD980(void)
 return 0;
/* ==== FD98E FCB5:0E3E old_lib_atexit (no caller found) */
undefined2 old_lib_atexit(undefined2 param_1,undefined2 param_2)
 
 if (z_bins_p12 == 0x20) {
  return 1; }
 iVar1 = z_bins_p12 * 4;
 z_bins_p12 = z_bins_p12 + 1;
 *(u16 *)((undefined *)&BEI_tables_copy_p20 + iVar1) = param_1;
 *(u16 *)(iVar1 + 0x4e6e) = param_2;
 return 0;
/* ==== FD9BB FCB5:0E6B old_lib_run_atexit (no caller found) */
void old_lib_run_atexit(void)
 while (0 < z_bins_p12) {
  z_bins_p12 = z_bins_p12 + -1;
  (**(code **)((undefined *)&BEI_tables_copy_p20 + z_bins_p12 * 4))(0xfcb5); }
 return;
/* ==== FD9DA FCB5:0E8A old_lib_init_variables (no caller found) */
void old_lib_init_variables(void)
 
 pcVar2 = (char *)lib_heap_step();
 local_12 = (char *)C22(in_DX,pcVar2);
 if (*local_12 != -1) {
  bVar1 = true;
  while (bVar1) {
   local_8 = local_12;
   local_12 = old_lib_init_read_entry(local_12,(int *)C22(unaff_SS,&local_e),
            (char *)C22(unaff_SS,&local_3),(int *)C22(unaff_SS,&local_a));
   local_8 = local_12;
   if (local_3 == -0x7c) {
    old_lib_init_block_a((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -0x7a) {
    old_lib_init_block_b((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -1) {
    bVar1 = false; }
   else {
    func_0x000fc137(0xfb07,1);
    local_12 = local_8; } } }
 return;
/* ==== FDA84 FCB5:0F34 old_lib_init_block_a */
void near old_lib_init_block_a(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 old_lib_init_zero(pbVar2 + 3,uVar3,C11(pbVar2[1],bVar1),(int *)C22(unaff_SS,&local_4),
     in_stack_00000006 + -3);
 return;
/* ==== FDAD1 FCB5:0F81 old_lib_init_block_b */
void near old_lib_init_block_b(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 old_lib_init_pattern((char *)C22(uVar3,pbVar2 + 3),C11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
     (char *)C22(in_stack_0000000a,in_stack_00000008));
 return;
/* ==== FDB24 FCB5:0FD4 old_lib_init_next */
undefined1 * near old_lib_init_next(undefined1 *param_1)
 
 iVar2 = func_0x000fc293(0xfcb5);
 if (iVar2 != 3) {
  func_0x000fc137(); }
 puVar1 = (u8 *)param_1;
 param_1 = (u8 *)C22(param_1._2_2_,(u8 *)param_1 + 1);
 uVar3 = C11(puVar1[2],*param_1);
 puVar1 = puVar1 + 3;
 param_1 = (u8 *)C22(param_1._2_2_,puVar1);
 old_lib_set_pointer(puVar1,param_1._2_2_,(uint *)C22(unaff_SS,&local_4),
     (uint *)C22(unaff_SS,&local_6),1);
 old_lib_long_shift(local_4,local_6,(int *)C22(unaff_SS,&local_a));
 bVar4 = CARRY2(local_a,uVar3);
 local_a = local_a + uVar3;
 local_8 = local_8 + bVar4;
 old_lib_normalise_pointer(local_a,local_8,(uint *)C22(unaff_SS,&local_4),(uint *)C22(unaff_SS,&local_6),1)
 ;
 old_lib_make_pointer(local_4,local_6,(uint *)C22(unaff_SS,&param_1),1);
 return param_1;
/* ==== FDBC4 FCB5:1074 old_lib_init_pattern */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
char * __cdecl16near
old_lib_init_pattern(char *param_1,u16 param_2,int *param_3,u16 param_4,char *param_5)
 
 pcVar5 = param_1;
 if (*param_5 != '\0') {
  D_503C = 0;
  _m5452 = &D_503E;
  *param_5 = '\0'; }
 pcVar4 = (char *)param_1;
 uVar7 = param_1._2_2_;
 param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
 pcVar3 = param_1;
 param_1 = (char *)C22(param_1._2_2_,pcVar4 + 2);
 pcVar6 = param_1;
 param_1 = (char *)C22(param_1._2_2_,pcVar4 + 3);
 cVar1 = *pcVar6;
 cVar2 = *param_1;
 param_1 = (char *)C22(local_4,local_6);
 for (local_8 = C11(*pcVar3,*pcVar5); 0 < local_8; local_8 = local_8 + -1) {
  param_1 = (char *)C22(uVar7,pcVar4 + 4);
  pcVar5 = param_1;
  if (C11(cVar2,cVar1) == 0) {
   param_1 = (char *)C22(uVar7,pcVar4 + 5);
   iVar8 = (int)*pcVar5;
   while( true ) {
    pcVar5 = param_1;
    if (iVar8 < 1) break;
    if (D_503C == 0x14) {
     old_lib_init_zero((u8 *)&D_503E,0x40,param_2,(int *)C22(param_4,param_3),0x14);
     D_503C = 0;
     _m5452 = &D_503E; }
    pcVar3 = _m5452;
    param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
    _m5452 = (char *)C22(_m5454,D_5052 + 1);
    *pcVar3 = *pcVar5;
    D_503C = D_503C + 1;
    iVar8 = iVar8 + -1; } }
  else {
   param_1 = (char *)C22(uVar7,pcVar4 + 4);
   for (iVar8 = 1; iVar8 <= C11(cVar2,cVar1); iVar8 = iVar8 + 1) {
    param_1 = old_lib_init_pattern(param_1,param_2,param_3,param_4,param_5); } } }
 if (0 < D_503C) {
  old_lib_init_zero((u8 *)&D_503E,0x40,param_2,(int *)C22(param_4,param_3),D_503C
     );
  D_503C = 0;
  _m5452 = &D_503E; }
 return param_1;
/* ==== FDD23 FCB5:11D3 old_lib_init_zero */
void __cdecl16near
old_lib_init_zero(u16 param_1,u16 param_2,u16 param_3,int *param_4,int param_5)
 
 iVar1 = *param_4;
 old_lib_set_pointer(param_1,param_2,(u16 *)C22(unaff_SS,&local_4),
     (u16 *)C22(unaff_SS,&local_6),1);
 func_0x000fc272(0xfcb5,local_4,local_6,param_3,iVar1,param_5);
 *param_4 = iVar1 + param_5;
 return;
/* ==== FDD6E FCB5:121E old_lib_init_read_entry */
char * near old_lib_init_read_entry(char *param_1,int *param_2,char *param_3,int *param_4)
 
 if (*param_1 == -1) {
  *param_3 = -1; }
 else {
  if (*param_1 != -0x76) {
   if (*param_1 == -2) {
    param_1 = old_lib_init_next(param_1); }
   *param_3 = *param_1;
   pcVar1 = (char *)param_1;
   param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
   cVar2 = *param_1;
   param_1 = (char *)C22(param_1._2_2_,pcVar1 + 2);
   cVar3 = *param_1;
   pcVar1 = pcVar1 + 3;
   param_1 = (char *)C22(param_1._2_2_,pcVar1);
   *param_2 = (int)pcVar1;
   ((int *)param_2)[1] = param_1._2_2_;
   for (iVar4 = 0; iVar4 < C11(cVar3,cVar2); iVar4 = iVar4 + 1) {
    param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1); }
   *param_4 = C11(cVar3,cVar2);
   return param_1; }
  *param_3 = -0x76; }
 *param_4 = 0;
 return param_1;
/* ==== FDE38 FCB5:12E8 old_lib_make_pointer */
void near old_lib_make_pointer(uint param_1,uint param_2,uint *param_3,int param_4)
 
 if (param_4 == 0) {
  if (param_1 != 0x40) {
   func_0x000fc137(0xfcb5,1);
   return; }
  uVar3 = 0; }
 else {
  uVar2 = (int)param_2 >> 0xf;
  uVar3 = (int)param_1 >> 0xf;
  iVar1 = 0x10;
  do {
   bVar4 = (int)param_1 < 0;
   param_1 = param_1 << 1;
   uVar3 = uVar3 << 1 | (uint)bVar4;
   iVar1 = iVar1 + -1; } while (iVar1 != 0);
  param_2 = param_1 | param_2;
  uVar3 = uVar3 | uVar2; }
 *param_3 = param_2;
 ((uint *)param_3)[1] = uVar3;
 return;
/* ==== FDE87 FCB5:1337 old_lib_set_pointer */
void __cdecl16near
old_lib_set_pointer(u16 param_1,u16 param_2,u16 *param_3,u16 *param_4,int param_5)
 if (param_5 == 0) {
  param_2 = 0x40; }
 *param_3 = param_2;
 *param_4 = param_1;
 return;
/* ==== FDEAB FCB5:135B old_lib_long_shift */
void near old_lib_long_shift(uint param_1,uint param_2,int *param_3)
 
 uVar2 = (int)param_1 >> 0xf;
 iVar1 = 4;
 do {
  bVar3 = (int)param_1 < 0;
  param_1 = param_1 * 2;
  uVar2 = uVar2 << 1 | (uint)bVar3;
  iVar1 = iVar1 + -1; } while (iVar1 != 0);
 *param_3 = param_1 + param_2;
 ((int *)param_3)[1] = uVar2 + ((int)param_2 >> 0xf) + (uint)CARRY2(param_1,param_2);
 return;
/* ==== FDED3 FCB5:1383 old_lib_normalise_pointer */
void near old_lib_normalise_pointer(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)
 
 if (param_5 == 0) {
  *param_3 = 0x40;
  *param_4 = param_1 + *param_3 * -0x10;
  return; }
 iVar3 = 4;
 uVar2 = param_1;
 do {
  uVar1 = param_2 & 1;
  param_2 = param_2 >> 1;
  uVar2 = (uint)(CONCAT12(uVar1 != 0,uVar2) >> 1);
  iVar3 = iVar3 + -1; } while (iVar3 != 0);
 *param_3 = uVar2;
 *param_4 = param_1 & 0xf;
 return;
/* ==== FDF1E FCB5:13CE old_lib_return_1 (no caller found) */
/* WARNING: Instruction at (ram,0x000fdf3c) overlaps instruction at (ram,0x000fdf3b)
  */
undefined2 near old_lib_return_1(void)
 func_0x000fc293(0xfcb5);
 return 1;
/* ==== FDF42 FCB5:13F2 old_lib_assert (no caller found) */
void old_lib_assert(void)
 
 empty_FD980();
 if (in_stack_0000000a != 0) {
  func_0x000fc137(0xfd98,1); }
 return;