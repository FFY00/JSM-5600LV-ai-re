/* V50-AUTO V1.24 pseudo-C, made with Ghidra 12.2 (x86 real mode) and shortened.
   Read it together with the .asm file, which is the reference.
   - Numbers in the header of each routine: address in the processor, then segment:offset.
   - Variables are in segment 0040, see variables.tsv. name_p2 = 2 bytes (hex) after the start of that variable. Constants used as addresses are too.
   - C22(a,b) joins two words, C11(a,b) two bytes.
   - The decompiler shortens some message words to one byte. The .asm file has the full words.
   - Values returned in DX show up as in_DX. */

/* ==== E0078 DAEB:51C8 empty_E0078 (no caller found) */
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
   if (uVar3 == 4) break;
   get_message(local_2a,0x40);
   puVar5 = local_2a;
   puVar6 = auStackY_182 + 0x81;
   COPYWORDS(0x14);
   dispatch_message(in_stack_0000ff80,in_stack_0000ff82);
   sample_zsensor(&zsensor_now);
   get_message(local_2a,0x40);
   puVar5 = local_2a;
   puVar6 = auStackY_182 + 0x81;
   COPYWORDS(0x14);
   dispatch_message(in_stack_0000ff80,in_stack_0000ff82);
   idle_contrast();
   get_message(local_2a,0x40);
   puVar5 = local_2a;
   puVar6 = auStackY_182 + 0x81;
   COPYWORDS(0x14);
   dispatch_message(in_stack_0000ff80,in_stack_0000ff82);
   idle_brightness();
   report_working_distance(); }
  line_scan_block();
  get_message(local_52,0x40);
  puVar5 = local_52;
  puVar6 = auStackY_182 + 0x81;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ff80,in_stack_0000ff82); } while( true );
/* ==== E01A0 E01A:0000 init_v50_other (no caller found) */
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
/* ==== E0258 E01A:00B8 init_serial_unit */
undefined4 near init_serial_unit(void)
 out(0xffe9,0x40);
 out(0xf816,3);
 out(0xf814,0x4e);
 out(0xf812,0x10);
 return 0xf8120010;
/* ==== E0280 E01A:00E0 init_interrupt_unit */
undefined4 near init_interrupt_unit(void)
 out(0xf800,0x13);
 out(0xf802,0xf8);
 out(0xf802,1);
 out(0xf802,0xff);
 return 0xf80200ff;
/* ==== E02A8 E01A:0108 set_timer0 */
undefined4 near set_timer0(byte param_1,undefined1 param_2)
 out(0xf80e,0x36);
 out(0xf808,param_2);
 out(0xf808,param_1);
 return C22(0xf808,(uint)param_1);
/* ==== E02CA E01A:012A set_timer1 */
undefined4 near set_timer1(byte param_1,undefined1 param_2)
 out(0xf80e,0x76);
 out(0xf80a,param_2);
 out(0xf80a,param_1);
 return C22(0xf80a,(uint)param_1);
/* ==== E02EC E01A:014C set_timer2 */
undefined4 near set_timer2(byte param_1,undefined1 param_2)
 out(0xf80e,0xb6);
 out(0xf80c,param_2);
 out(0xf80c,param_1);
 return C22(0xf80c,(uint)param_1);
/* ==== E030E E01A:016E init_timers */
undefined4 near init_timers(void)
 
 set_timer0(0xc3,0x50);
 set_timer1(1,0x50);
 uVar1 = set_timer2(0,0x1e);
 return uVar1;
/* ==== E033C E01A:019C init_v50 */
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
/* ==== E03B0 E01A:0210 load_timer0 */
undefined1 load_timer0(undefined1 param_1,undefined1 param_2)
 out(0xf80e,0x36);
 out(0xf808,param_2);
 out(0xf808,param_1);
 return param_1;
/* ==== E03D2 E01A:0232 load_timer1 */
undefined1 load_timer1(undefined1 param_1,undefined1 param_2)
 out(0xf80e,0x76);
 out(0xf80a,param_2);
 out(0xf80a,param_1);
 return param_1;
/* ==== E03F4 E01A:0254 set_sample_clock */
undefined1 set_sample_clock(undefined1 param_1,undefined1 param_2)
 out(0xf80e,0xb6);
 out(0xf80c,param_2);
 out(0xf80c,param_1);
 return param_1;
/* ==== E0416 E041:0006 delay_100us_units */
void delay_100us_units(int param_1)
 do {
  empty_E0438();
  param_1 = param_1 + -1; } while (param_1 != 0);
 return;
/* ==== E0425 E041:0015 delay_loop_empty (no caller found) */
void delay_loop_empty(int param_1)
 do {
  empty_E05A8();
  param_1 = param_1 + -1; } while (param_1 != 0);
 return;
/* ==== E0438 E041:0028 empty_E0438 */
void near empty_E0438(void)
 return;
/* ==== E05A8 E041:0198 empty_E05A8 (no caller found) */
void near empty_E05A8(void)
 return;
/* ==== E05B8 E05B:0008 isr_timer0_report */
undefined4 isr_timer0_report(void)
 
 report_calibration();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E05DC E05B:002C isr_unused_1 */
undefined4 isr_unused_1(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E05F4 E05B:0044 isr_timer1_report */
undefined4 isr_timer1_report(void)
 
 report_contrast_brightness();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0618 E05B:0068 empty_E0618 (no caller found) */
undefined2 empty_E0618(void)
 
 return in_AX;
/* ==== E0626 E05B:0076 empty_E0626 (no caller found) */
undefined2 empty_E0626(void)
 
 return in_AX;
/* ==== E0634 E05B:0084 isr_sampling_done */
undefined4 isr_sampling_done(void)
 
 set_sampling_done();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0658 E05B:00A8 isr_unused_2 (no caller found) */
undefined4 isr_unused_2(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0670 E05B:00C0 isr_unused_3 (no caller found) */
undefined4 isr_unused_3(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0688 E05B:00D8 isr_unused_4 (no caller found) */
undefined4 isr_unused_4(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06A0 E05B:00F0 empty_E06A0 (no caller found) */
undefined2 empty_E06A0(void)
 
 return in_AX;
/* ==== E06AE E05B:00FE isr_timer0_countdown */
undefined4 isr_timer0_countdown(void)
 
 iVar1 = timeout_running();
 if (iVar1 == 0) {
  stop_timeout(); }
 else {
  iVar1 = timeout_running();
  set_timeout_left(iVar1 + -1); }
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06F2 E06F:0002 set_sampling_done */
void set_sampling_done(void)
 sampling_done_flag = 1;
 return;
/* ==== E0704 E06F:0014 clear_sampling_done */
void clear_sampling_done(void)
 sampling_done_flag = 0;
 return;
/* ==== E0716 E06F:0026 sampling_done */
undefined2 sampling_done(void)
 return sampling_done_flag;
/* ==== E0726 E06F:0036 clear_flag_unused_a (no caller found) */
void clear_flag_unused_a(void)
 flag_unused_a = 1;
 return;
/* ==== E0738 E06F:0048 set_flag_unused_a (no caller found) */
undefined2 set_flag_unused_a(void)
 return flag_unused_a;
/* ==== E0748 E06F:0058 get_flag_unused_a (no caller found) */
void get_flag_unused_a(void)
 flag_unused_a = 0;
 return;
/* ==== E075A E06F:006A init_sampling */
byte init_sampling(void)
 
 out(0x10,0x68);
 out(0x12,0x34);
 vec_FD_off = 0x84;
 vec_FD_seg = 0xe05b;
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xdf);
 return bVar1 & 0xdf;
/* ==== E0790 E079:0000 auto_nothing */
undefined2 auto_nothing(void)
 return 0x40;
/* ==== E079C E079:000C restore_dynamic_focus */
void restore_dynamic_focus(void)
 
 uVar1 = get_dynamic_focus_state();
 if ((uVar1 == 1) || (uVar1 = get_dynamic_focus_state(), uVar1 == 4)) {
  eos_dynamic_focus_onoff_hw('\x01');
  return; }
 return;
/* ==== E07C8 E079:0038 auto_scan_pass_AC_unused (no caller found) */
void near auto_scan_pass_AC_unused(void)
 
 scan_auto_AC();
 out(0xc,6);
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 scan_auto_off();
 return;
/* ==== E07F2 E079:0062 auto_scan_pass_DC_unused (no caller found) */
void auto_scan_pass_DC_unused(void)
 
 scan_auto_DC();
 out(4,8);
 set_sample_clock(0,0x50);
 set_scan_pattern(0xfc);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 scan_restore();
 return;
/* ==== E0838 E079:00A8 scan_loop_test_unused (no caller found) */
void scan_loop_test_unused(void)
 
 local_4 = 0;
 do {
  cVar1 = message_waiting();
  if (cVar1 == '\0') {
   uVar2 = receive_message((u8 *)C22(unaff_SS,local_86));
   local_4 = (int)(char)uVar2;
   if (local_4 != 0) {
    local_6 = local_46 & 0xff00;
    if (local_46 == 0x3600) {
     scan_restore();
     return; }
    if (local_46 == 0x1600) {
     old_brightness_word_unused(0x1600,local_44); }
    else if (local_46 != 0x800) {
     scan_auto_DC();
     out(0,0x10);
     out(0xc,6);
     do {
      iVar3 = sampling_done(); } while (iVar3 == 0);
     clear_sampling_done(); } } }
  scan_auto_DC();
  out(0,0x10);
  out(0xc,6);
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done(); } while( true );
/* ==== E08E2 E079:0152 run_auto_function */
void run_auto_function(uint param_1)
 
 puVar1 = (u16 *)((param_1 >> 8 & 0xf) * 4 + 0x12);
 (*(code *)*puVar1)(0xe079,0x40);
 bus_end_of_block();
 return;
/* ==== E0914 E079:0184 set_AFC_800_a_unused (no caller found) */
void set_AFC_800_a_unused(void)
 set_AFC(0x800);
 return;
/* ==== E092C E079:019C set_AFC_FFF_unused (no caller found) */
void set_AFC_FFF_unused(void)
 set_AFC(0xfff);
 return;
/* ==== E0944 E079:01B4 set_AFC_800_b_unused (no caller found) */
void set_AFC_800_b_unused(void)
 set_AFC(0x800);
 return;
/* ==== E095C E079:01CC set_AFC_500_unused (no caller found) */
void set_AFC_500_unused(void)
 set_AFC(0x500);
 return;
/* ==== E0974 E079:01E4 set_AFC_B00_unused (no caller found) */
void set_AFC_B00_unused(void)
 set_AFC(0xb00);
 return;
/* ==== E098C E079:01FC set_AFC_0_unused (no caller found) */
void set_AFC_0_unused(void)
 set_AFC(0);
 return;
/* ==== E09A2 E079:0212 send_started */
undefined2 send_started(undefined2 param_1)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_1_word((u8)param_1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E09D0 E079:0240 send_finished */
undefined2 send_finished(undefined2 param_1)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_1_word((u8)param_1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E09FE E079:026E send_scan_speed */
undefined2 send_scan_speed(void)
 
 uVar2 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  bVar1 = get_scan_mode_number();
  uVar2 = send_1_word(bVar1 & 0xf);
  local_3 = (char)uVar2; }
 return uVar2;
/* ==== E0A34 E079:02A4 request_io_bus */
undefined2 request_io_bus(void)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(1); }
 for (local_6 = 0x1000; (bus_reply != 0x5d04 && (local_6 != 0)); local_6 = local_6 + -1) {
  receive_message(0x4009ee); }
 if (local_6 == 0) {
  return 0; }
 return 1;
/* ==== E0A9E E079:030E release_io_bus */
undefined2 release_io_bus(void)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(0); }
 for (local_6 = 0x1000; (bus_reply != 0x5d02 && (local_6 != 0)); local_6 = local_6 + -1) {
  receive_message(0x4009ee); }
 if (local_6 == 0) {
  return 0; }
 return 1;
/* ==== E0B08 E079:0378 auto_allowed */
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
/* ==== E0B58 E079:03C8 cmd_4101_auto_gun */
void cmd_4101_auto_gun(void)
 
 get_rx_55_chain_options();
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  uVar1 = auto_allowed();
  if ((char)uVar1 == '\x01') {
   send_started(0x4104);
   run_auto_function(0x4101);
   restore_dynamic_focus(); } }
 release_io_bus();
 send_scan_speed();
 send_finished(0x4102);
 return;
/* ==== E0BBC E079:042C cmd_5201_acb */
void cmd_5201_acb(void)
 
 get_rx_55_chain_options();
 uVar2 = request_io_bus();
 if ((char)uVar2 == '\x01') {
  uVar2 = auto_allowed();
  if ((char)uVar2 == '\x01') {
   send_started(0x5204);
   run_auto_function(0x5201);
   restore_dynamic_focus(); } }
 release_io_bus();
 uVar1 = get_kV_run_pending();
 if (C11(xo_AH,uVar1) == 1) {
  send_OL();
  clear_kV_run_pending(); }
 send_scan_speed();
 send_finished(0x5202);
 return;
/* ==== E0C34 E079:04A4 cmd_5301_afd */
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
/* ==== E0CAE E079:051E cmd_5401_asd */
void cmd_5401_asd(void)
 
 local_6 = (u8 *)0x5401;
 uVar2 = get_rx_55_chain_options();
 uVar2 = uVar2 & 0x30;
 if (uVar2 == 0x20) {
  local_6 = (u8 *)0x5601; }
 else if (uVar2 == 0x10) {
  local_6 = (u8 *)&lib_files_pC5; }
 else if (uVar2 == 0x30) {
  local_6 = (u8 *)0x5801; }
 uVar3 = request_io_bus();
 if (((char)uVar3 == '\x01') && (uVar3 = auto_allowed(), (char)uVar3 == '\x01')) {
  send_started(0x5404);
  run_auto_function((uint)local_6);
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
/* ==== E0DAA E079:061A after_kv_change */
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
 start_timeout(0xfe,0xe05b,0xfa);
 do {
  get_message((uint *)&chain_message,0x40);
  puVar8 = auStackY_138 + 0x81;
  puVar7 = (u16 *)&chain_message;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ffca,in_stack_0000ffcc); } while ((chain_message != 0x4702) && (iVar6 = timeout_running(), iVar6 != 0));
 stop_timeout();
 delay_1000(7);
 uVar5 = request_io_bus();
 if (((char)uVar5 == '\x01') && (uVar4 = get_HT_state(), uVar4 == 4)) {
  send_started(0x5f04);
  run_auto_function(local_6);
  restore_dynamic_focus(); }
 cVar3 = get_1E07_running();
 if (cVar3 != '\0') {
  start_timer0_reports(8,0xe05b); }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5f02);
 return;
/* ==== E0ECA E079:073A wait_beam_on */
void wait_beam_on(void)
 
 start_timeout(0xfe,0xe05b,0xfa);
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
   send_started(0x5f04);
   run_auto_function(0x200);
   restore_dynamic_focus(); } }
 cVar3 = get_1E07_running();
 if (cVar3 != '\0') {
  start_timer0_reports(8,0xe05b); }
 release_io_bus();
 send_scan_speed();
 send_finished(0x5f02);
 return;
/* ==== E0FAE E079:081E run_after_kV */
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
/* ==== E1000 E079:0870 cmd_5E_chain */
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
 if (((char)uVar2 == '\x01') && (uVar2 = auto_allowed(), (char)uVar2 == '\x01')) {
  send_started(0x5e04);
  run_auto_function(local_6);
  restore_dynamic_focus(); }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5e02);
 return;
/* ==== E1094 E079:0904 command_switch_old (no caller found) */
void command_switch_old(int param_1)
 if (param_1 == 0x4101) {
  cmd_4101_auto_gun();
  return; }
 if (param_1 == 0x5201) {
  cmd_5201_acb();
  return; }
 if (param_1 == 0x5301) {
  cmd_5301_afd();
  return; }
 if (param_1 == 0x5401) {
  cmd_5301_copy();
  return; }
 return;
/* ==== E10D4 E079:0944 sharpness_20_times_unused (no caller found) */
void sharpness_20_times_unused(void)
 
 for (local_4 = 0; local_4 < 0x14; local_4 = local_4 + 1) {
  scan_auto_AC();
  set_sample_clock(0,0x50);
  set_scan_pattern(0xba);
  delay_100(5);
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  iVar1 = sharpness(0x200);
  *(int *)(local_4 * 4 + 0xa96) = iVar1;
  *(u16 *)(local_4 * 4 + 0xa98) = in_DX; }
 return;
/* ==== E114A E079:09BA sharpness_once_unused (no caller found) */
void sharpness_once_unused(void)
 
 for (local_4 = 0; local_4 < 1; local_4 = local_4 + 1) {
  select_video_input();
  set_video_adc_dacs();
  set_sample_clock(0,200);
  set_scan_pattern(0xba);
  delay_100(5);
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  iVar1 = sharpness(0x200);
  *(int *)(local_4 * 4 + 0xa96) = iVar1;
  *(u16 *)(local_4 * 4 + 0xa98) = in_DX; }
 return;
/* ==== E11C6 E079:0A36 cmd_5301_copy (no caller found) */
void cmd_5301_copy(void)
 
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  uVar1 = auto_allowed();
  if ((char)uVar1 == '\x01') {
   send_started(0x5304);
   run_auto_function(0x5301);
   restore_dynamic_focus(); } }
 release_io_bus();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== E1218 E079:0A88 step_contrast_to_average_old_unused (no caller found) */
undefined2 near step_contrast_to_average_old_unused(uint param_1,uint param_2,int param_3,int param_4)
 
 local_a = 0;
 local_4 = param_1;
 set_contrast_PMT(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  set_contrast_PMT(local_4);
  if (param_2 < local_4) {
   local_b = 0;
   set_contrast_PMT(local_4 - param_3);
   uVar4 = xo_AH_00;
   goto LAB_e000_1372; }
  average_level((uint *)(local_a * 6 + 0x2126),0x40,param_4,(undefined *)0x4e4);
  iVar2 = get_contrast();
  *(int *)(local_a * 6 + 0x212a) = iVar2 - param_3;
  if ((*(int *)(local_a * 6 + 0x2128) == 0) && (*(uint *)(local_a * 6 + 0x2126) < 0x200)) {
   *(u16 *)(local_a * 6 + 0x2126) = 0;
   *(u16 *)(local_a * 6 + 0x2128) = 0; }
  else {
   iVar2 = local_a * 6;
   iVar5 = 9;
   uVar3 = *(u16 *)(iVar2 + 0x2126);
   uVar6 = *(uint *)(iVar2 + 0x2128);
   do {
    uVar1 = uVar6 & 1;
    uVar6 = uVar6 >> 1;
    uVar3 = (u16)(CONCAT12(uVar1 != 0,uVar3) >> 1);
    iVar5 = iVar5 + -1; } while (iVar5 != 0);
   *(u16 *)(iVar2 + 0x2126) = uVar3;
   *(uint *)(iVar2 + 0x2128) = uVar6; }
  if ((*(int *)(local_a * 6 + 0x2128) == 0) && (*(uint *)(local_a * 6 + 0x2126) <= old_contrast_target))
  break;
  local_a = local_a + 1; }
 set_contrast_PMT(*(u16 *)(local_a * 6 + 0x212a));
 local_b = 1;
 uVar4 = xo_AH;
LAB_e000_1372:
 return C11(uVar4,local_b);
/* ==== E137C E079:0BEC set_contrast_to_average_old_unused (no caller found) */
void set_contrast_to_average_old_unused(void)
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 set_brightness(old_brightness_start);
 delay_1000(1);
 step_contrast_to_average_old_unused(0,0xfff,0x40,0x200);
 old_contrast_result = get_contrast();
 send_contrast_brightness();
 return;
/* ==== E13E0 E079:0C50 cmd_5401_copy (no caller found) */
void cmd_5401_copy(void)
 
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  uVar1 = auto_allowed();
  if ((char)uVar1 == '\x01') {
   send_started(0x5404);
   run_auto_function(0x5401);
   restore_dynamic_focus(); } }
 release_io_bus();
 send_scan_speed();
 send_finished(0x5402);
 return;
/* ==== E202A E143:0BFA WD_to_raw_unused (no caller found) */
void WD_to_raw_unused(void)
 
 iVar1 = OL_from_working_distance();
 long_multiply(iVar1 - WD_zero_offset,0);
 long_multiply(100,0);
 fp_ulong_to_float();
 fp_mul_mem_f();
 return;
/* ==== E2186 E143:0D56 set_scan_width_EOS_copy (no caller found) */
/* WARNING: Removing unreachable block (ram,0x000e233a) */
void near set_scan_width_EOS_copy(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x1a)));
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
LAB_e000_229c:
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
  local_8 = (uint)(0xd800 / (ulong)*(byte *)((magnification & 0x1f) + 6));
  if (local_4 < bVar1) {
   local_8 = local_8 / 10; }
  if (bVar1 < local_4) {
   local_8 = local_8 * 10; }
  if (bVar1 == 4) {
   local_8 = local_8 / 10; }
  if (0x198 < local_8) goto LAB_e000_2291;
  if (2 < local_4) break;
  local_4 = local_4 + 1; }
 local_4 = 3;
 goto LAB_e000_2298;
LAB_e000_2291:
 if (local_8 < 0xfff) {
LAB_e000_2298:
  bVar2 = true; }
 goto LAB_e000_229c;
/* ==== E23C6 E143:0F96 update_focus_distance */
void near update_focus_distance(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 eos_magnification_limits_hw();
 write_scan_offsets_hw();
 write_scan_fine_tables_hw();
 eos_AFC_alignment_hw();
 eos_stig_rotation_hw();
 return;
/* ==== E2454 E143:1024 set_OL */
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
/* ==== E24A8 E143:1078 set_OL_fine */
void set_OL_fine(uint param_1)
 OL_fine = param_1;
 io_board_write(0xf0,0,' ',param_1);
 return;
/* ==== E24D4 E143:10A4 empty_E24D4 (no caller found) */
undefined2 empty_E24D4(void)
 return 0xde6;
/* ==== E24E6 E143:10B6 set_curve_pass (no caller found) */
undefined2 set_curve_pass(void)
 return 0xfe6;
/* ==== E24F8 E143:10C8 get_gun_kV_option (no caller found) */
undefined2 get_gun_kV_option(void)
 return 0xfea;
/* ==== E250A E143:10DA delay_300_units (no caller found) */
void delay_300_units(void)
 delay_100us_units(100);
 delay_100us_units(100);
 delay_100us_units(100);
 return;
/* ==== E2534 E143:1104 kV_row_and_WD */
undefined4 near kV_row_and_WD(void)
 
 uVar4 = 0xe143;
 uVar3 = 0x2545;
 bVar1 = get_kV_code();
 local_6 = (uint)bVar1;
 working_distance_mm((u16 *)C22(unaff_SS,local_a + -3));
 fp_store_f_local(uVar3,uVar4);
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
/* ==== E25B8 E143:1188 OL_from_working_distance */
void OL_from_working_distance(void)
 kV_row_and_WD();
 return;
/* ==== E25EE E143:11BE set_OL_from_WD (no caller found) */
uint set_OL_from_WD(void)
 
 uVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(3);
 delay_100(5);
 return uVar1;
/* ==== E262A E143:11FA ramp_OL_to_WD (no caller found) */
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
/* ==== E26C2 E143:1292 ramp_OL_up_to_WD (no caller found) */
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
/* ==== E2748 E143:1318 focus_from_WD */
uint focus_from_WD(void)
 
 set_OL(0x666);
 delay_1000(2);
 uVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(2);
 return uVar1;
/* ==== E278C E143:135C send_table_value (no caller found) */
void send_table_value(uint param_1)
 
 bVar1 = get_kV_code();
 local_4 = (uint)bVar1;
 if (0x2f < local_4) {
  local_4 = 0x2f; }
 local_6 = (char)*(u16 *)(local_4 * 0x66 + (param_1 & 0xff) * 2 + 2);
 if (param_1 < 0x28) {
  local_6 = local_6 + ' '; }
 else {
  local_6 = local_6 + '\b'; }
 local_7 = -1;
 while (local_7 != '\0') {
  local_7 = send_2_words(0,local_6); }
 return;
/* ==== E2806 E143:13D6 clamp_OL_666_FFF */
uint clamp_OL_666_FFF(uint param_1)
 if (param_1 < 0x666) {
  param_1 = 0x666; }
 else if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E2830 E143:1400 clamp_FFF (no caller found) */
uint clamp_FFF(uint param_1)
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E284C E143:141C move_AFC_offset_into_OL */
void move_AFC_offset_into_OL(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_10 + -3));
 fp_store_f_local(in_stack_0000ffea,in_stack_0000ffec);
 uVar4 = fp_to_int();
 uVar3 = (uint)uVar4;
 uVar1 = get_AFC();
 iVar2 = get_OL();
 if (uVar3 < 0x15) {
  if (10 < uVar3) {
   if (0x7ff < uVar1) {
    if (uVar1 < 0x801) goto LAB_e000_297f;
    uVar3 = 0x18;
    goto LAB_e000_2963; }
   uVar1 = 0x800 - uVar1;
   uVar3 = 0x19;
   goto LAB_e000_28a2; }
  if (uVar3 < 9) {
   if (0x7ff < uVar1) {
    if (uVar1 < 0x801) goto LAB_e000_297f;
    uVar3 = 0x13;
    goto LAB_e000_2963; }
   uVar1 = 0x800 - uVar1;
   uVar3 = 0x13;
   goto LAB_e000_28a2; }
  if (uVar1 < 0x800) {
   uVar1 = 0x800 - uVar1;
   uVar3 = 0x17;
   goto LAB_e000_28a2; }
  if (uVar1 < 0x801) goto LAB_e000_297f;
  uVar3 = 0x15;
LAB_e000_2963:
  uVar3 = (uVar1 - 0x800) / uVar3; }
 else {
  if (0x7ff < uVar1) {
   if (uVar1 < 0x801) goto LAB_e000_297f;
   uVar3 = 0x19;
   goto LAB_e000_2963; }
  uVar1 = 0x800 - uVar1;
  uVar3 = 0x1c;
LAB_e000_28a2:
  uVar3 = -(uVar1 / uVar3); }
 uVar3 = clamp_OL_666_FFF(iVar2 + uVar3);
 set_OL(uVar3);
LAB_e000_297f:
 set_AFC(0x800);
 delay_1000(2);
 return;
/* ==== E2998 E143:1568 set_AFC */
void set_AFC(uint param_1)
 AFC = param_1;
 io_board_write(0xf0,8,'(',param_1);
 return;
/* ==== E29C4 E143:1594 scan_auto_AC */
void scan_auto_AC(void)
 select_video_input();
 set_video_adc_dacs();
 set_scan_mode_hw(0);
 io_board_write(0xf3,0x88,'\0',0);
 io_board_write(0xf3,0x84,'\0',0x20);
 delay_100(1);
 return;
/* ==== E2A0E E143:15DE scan_auto_off */
void scan_auto_off(void)
 
 io_board_write(0xf3,0x84,'\0',0);
 bVar1 = get_scan_mode_number();
 set_scan_mode_hw(bVar1);
 return;
/* ==== E2A44 E143:1614 set_scan_pattern */
undefined1 set_scan_pattern(undefined1 param_1)
 out(0,param_1);
 return param_1;
/* ==== E2A56 E143:1626 start_sampling */
undefined2 start_sampling(void)
 out(0xc,6);
 return 6;
/* ==== E2A68 E143:1638 select_video_input */
undefined2 select_video_input(void)
 out(4,0);
 return 0;
/* ==== E2A78 E143:1648 set_video_adc_dacs */
void set_video_adc_dacs(void)
 
 uVar1 = get_video_gain();
 out(0x10,uVar1);
 uVar1 = get_video_offset();
 out(0x12,uVar1);
 return;
/* ==== E2A92 E143:1662 sharpness */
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
/* ==== E2B0E E143:16DE sharpness_while_sampling */
int sharpness_while_sampling(int param_1)
 
 local_6 = 0;
 uVar2 = get_video_zero();
 bVar1 = (byte)uVar2;
 local_8 = 2;
LAB_e000_2b8d:
 if (param_1 + -2 <= local_8) {
  return local_6; }
 uVar3 = in(2);
 if ((int)((uVar3 & 0xfff) * 2) <= local_8) goto code_r0x000e2b4f;
 goto LAB_e000_2b58;
code_r0x000e2b4f:
 iVar4 = sampling_done();
 if (iVar4 != 0) {
LAB_e000_2b58:
  local_b = *(byte *)(local_8 + -0x8000);
  if (local_b < bVar1) {
   local_b = bVar1 - local_b; }
  else {
   local_b = local_b - bVar1; }
  local_6 = local_6 + (uint)local_b;
  local_8 = local_8 + 1; }
 goto LAB_e000_2b8d;
/* ==== E2BA2 E143:1772 sum_of_block_swings (no caller found) */
int sum_of_block_swings(int param_1)
 
 local_6 = 0;
 if (param_1 != 0x100) {
  if (param_1 == 0x200) {
   local_10 = 0x80;
   goto LAB_e000_2c04; }
  if (param_1 == 0x400) {
   local_10 = 0x100;
   goto LAB_e000_2c04; } }
 local_10 = 0x40;
LAB_e000_2c04:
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
  *(int *)(local_a * 4 + 0x2d26) = (uint)local_11 - (uint)local_12;
  *(int *)(local_a * 4 + 0x2d28) = (int)((uint)local_11 - (uint)local_12) >> 0xf;
  local_a = local_a + 1; }
 for (local_8 = 0; local_8 < local_a; local_8 = local_8 + 1) {
  local_6 = local_6 + *(int *)(local_8 * 4 + 0x2d26); }
 return local_6;
/* ==== E2CBC E143:188C reset_peak_watch */
void near reset_peak_watch(void)
 watch_best = 0;
 watch_best_p2 = 0;
 watch_last = 0;
 watch_last_p2 = 0;
 watch_falls = 0;
 return;
/* ==== E2CDE E143:18AE peak_passed_mag (no caller found) */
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
/* ==== E2D5C E143:192C peak_not_passed */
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
/* ==== E2DD4 E143:19A4 scan_AFC_all */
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
  *(u16 *)(local_6 * 6 + 0xae6) = *puVar4;
  *(u16 *)(local_6 * 6 + 0xae8) = uVar1;
  in_DX = (int)((ulong)local_6 * 6 >> 0x10);
  *(int *)((int)((ulong)local_6 * 6) + 0xaea) = local_4 - param_3;
  local_6 = local_6 + 1; }
 reset_peak_watch();
 return local_6;
/* ==== E2E90 E143:1A60 scan_OL_all */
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
  *(u16 *)(local_6 * 6 + 0xae6) = *puVar4;
  *(u16 *)(local_6 * 6 + 0xae8) = uVar1;
  in_DX = (int)((ulong)local_6 * 6 >> 0x10);
  *(int *)((int)((ulong)local_6 * 6) + 0xaea) = local_4 - param_3;
  local_6 = local_6 + 1; }
 reset_peak_watch();
 return local_6;
/* ==== E2F5E E143:1B2E scan_AFC_until_peak */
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
  if ((uint)(param_2 + param_3) < local_4) goto LAB_e000_3033;
  set_AFC(local_4);
  iVar3 = sharpness(param_4);
  uVar8 = (u16)((ulong)param_5 >> 0x10);
  iVar4 = (int)param_5;
  piVar5 = (int *)(iVar4 + local_6 * 4);
  *piVar5 = iVar3;
  piVar5[1] = in_DX;
  puVar6 = (u16 *)(iVar4 + local_6 * 4);
  uVar1 = puVar6[1];
  *(u16 *)(local_6 * 6 + 0xae6) = *puVar6;
  *(u16 *)(local_6 * 6 + 0xae8) = uVar1;
  in_DX = (int)((ulong)local_6 * 6 >> 0x10);
  *(int *)((int)((ulong)local_6 * 6) + 0xaea) = local_4 - param_3;
  puVar7 = (uint *)(iVar4 + local_6 * 4);
  cVar2 = peak_not_passed(*puVar7,puVar7[1],param_6);
  if (cVar2 == '\0') break;
  local_6 = local_6 + 1; }
 local_6 = local_6 + 1;
LAB_e000_3033:
 reset_peak_watch();
 return local_6;
/* ==== E303E E143:1C0E scan_OL_until_peak (no caller found) */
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
  if ((uint)(param_2 + param_3) < local_4) goto LAB_e000_3126;
  set_OL(local_4);
  iVar3 = sharpness(param_4);
  uVar8 = (u16)((ulong)param_5 >> 0x10);
  iVar4 = (int)param_5;
  piVar5 = (int *)(iVar4 + local_6 * 4);
  *piVar5 = iVar3;
  piVar5[1] = in_DX;
  puVar6 = (u16 *)(iVar4 + local_6 * 4);
  uVar1 = puVar6[1];
  *(u16 *)(local_6 * 6 + 0xae6) = *puVar6;
  *(u16 *)(local_6 * 6 + 0xae8) = uVar1;
  in_DX = (int)((ulong)local_6 * 6 >> 0x10);
  *(int *)((int)((ulong)local_6 * 6) + 0xaea) = local_4 - param_3;
  puVar7 = (uint *)(iVar4 + local_6 * 4);
  cVar2 = peak_not_passed(*puVar7,puVar7[1],param_6);
  if (cVar2 == '\0') break;
  local_6 = local_6 + 1; }
 local_6 = local_6 + 1;
LAB_e000_3126:
 reset_peak_watch();
 return local_6;
/* ==== E3132 E143:1D02 scan_OL_wide_until_peak (no caller found) */
uint __cdecl16near
scan_OL_wide_until_peak(uint param_1,uint param_2,uint param_3,int param_4,undefined4 param_5,int param_6)
 
 set_OL(param_1);
 set_AFC(0x800);
 delay_1000(1);
 local_8 = 0;
 local_4 = param_1;
 do {
  if (param_2 < local_4) {
LAB_e000_3245:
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
  *(u16 *)(local_8 * 6 + 0xae6) = *puVar7;
  *(u16 *)(local_8 * 6 + 0xae8) = uVar1;
  in_DX = (int)((ulong)local_8 * 6 >> 0x10);
  *(uint *)((int)((ulong)local_8 * 6) + 0xaea) = local_4;
  puVar8 = (uint *)(iVar5 + local_8 * 4);
  cVar2 = peak_not_passed(*puVar8,puVar8[1],param_6);
  if (cVar2 == '\0') {
   local_8 = local_8 + 1;
   goto LAB_e000_3245; }
  local_4 = local_4 + uVar3;
  local_8 = local_8 + 1; } while( true );
/* ==== E3250 E143:1E20 scan_OL_wide_all (no caller found) */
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
  *(u16 *)(local_8 * 6 + 0xae6) = *puVar5;
  *(u16 *)(local_8 * 6 + 0xae8) = uVar1;
  in_DX = (int)((ulong)local_8 * 6 >> 0x10);
  *(uint *)((int)((ulong)local_8 * 6) + 0xaea) = local_4;
  local_8 = local_8 + 1; }
 return local_8;
/* ==== E334A E143:1F1A sweep_OL_wide */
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
LAB_e000_3487:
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
   if ((local_12 <= uVar3) && ((uVar3 != local_12 || (local_14 < uVar2)))) goto LAB_e000_343b;
   local_6 = local_6 + 1;
   if (4 < local_6) {
    local_8 = local_8 + 1;
    goto LAB_e000_3487; } }
  else {
   local_16 = local_4;
   local_c = uVar2;
   local_a = uVar3;
LAB_e000_343b:
   local_6 = 0; }
  in_DX = uVar3;
  clear_sampling_done();
  local_4 = local_4 + uVar1;
  local_8 = local_8 + 1;
  local_14 = uVar2;
  local_12 = uVar3; } while( true );
/* ==== E34AE E143:207E sweep_OL */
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
LAB_e000_35be:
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
   if ((local_12 <= uVar2) && ((uVar2 != local_12 || (local_14 < uVar1)))) goto LAB_e000_3572;
   local_6 = local_6 + 1;
   if (4 < local_6) {
    local_8 = local_8 + 1;
    goto LAB_e000_35be; } }
  else {
   local_16 = local_4;
   local_c = uVar1;
   local_a = uVar2;
LAB_e000_3572:
   local_6 = 0; }
  in_DX = uVar2;
  clear_sampling_done();
  local_4 = local_4 + param_3;
  local_8 = local_8 + 1;
  local_14 = uVar1;
  local_12 = uVar2; } while( true );
/* ==== E35E6 E143:21B6 sweep_AFC */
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
LAB_e000_36e5:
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
   if ((local_12 <= uVar2) && ((uVar2 != local_12 || (local_14 < uVar1)))) goto LAB_e000_3699;
   local_6 = local_6 + 1;
   if (4 < local_6) {
    local_8 = local_8 + 1;
    goto LAB_e000_36e5; } }
  else {
   local_16 = local_4;
   local_c = uVar1;
   local_a = uVar2;
LAB_e000_3699:
   local_6 = 0; }
  in_DX = uVar2;
  clear_sampling_done();
  local_4 = local_4 + param_3;
  local_8 = local_8 + 1;
  local_14 = uVar1;
  local_12 = uVar2; } while( true );
/* ==== E36FC E143:22CC sweep_AFC_slow (no caller found) */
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
LAB_e000_37fb:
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
   if ((local_12 <= uVar2) && ((uVar2 != local_12 || (local_14 < uVar1)))) goto LAB_e000_37af;
   local_6 = local_6 + 1;
   if (4 < local_6) {
    local_8 = local_8 + 1;
    goto LAB_e000_37fb; } }
  else {
   local_16 = local_4;
   local_c = uVar1;
   local_a = uVar2;
LAB_e000_37af:
   local_6 = 0; }
  in_DX = uVar2;
  clear_sampling_done();
  local_4 = local_4 + param_3;
  local_8 = local_8 + 1;
  local_14 = uVar1;
  local_12 = uVar2; } while( true );
/* ==== E3812 E143:23E2 set_best_AFC */
void set_best_AFC(uint *param_1,undefined2 param_2,int param_3)
 
 local_6 = 0;
 local_4 = 0;
 local_a = 0;
 for (local_8 = 0; local_8 < param_3; local_8 = local_8 + 1) {
  uVar1 = *(uint *)(local_8 * 6 + 0xae8);
  if ((local_4 <= uVar1) && ((uVar1 != local_4 || (local_6 < *(uint *)(local_8 * 6 + 0xae6))))) {
   local_6 = *(uint *)(local_8 * 6 + 0xae6);
   local_4 = *(uint *)(local_8 * 6 + 0xae8);
   local_a = *(uint *)(local_8 * 6 + 0xaea); } }
 set_AFC(local_a);
 *param_1 = local_6;
 param_1[1] = local_4;
 param_1[2] = local_a;
 return;
/* ==== E38B0 E143:2480 set_best_OL */
void set_best_OL(uint *param_1,undefined2 param_2,int param_3)
 
 local_6 = 0;
 local_4 = 0;
 for (local_8 = 0; local_8 < param_3; local_8 = local_8 + 1) {
  uVar1 = *(uint *)(local_8 * 6 + 0xae8);
  if ((local_4 <= uVar1) && ((uVar1 != local_4 || (local_6 < *(uint *)(local_8 * 6 + 0xae6))))) {
   local_6 = *(uint *)(local_8 * 6 + 0xae6);
   local_4 = *(uint *)(local_8 * 6 + 0xae8);
   local_a = *(uint *)(local_8 * 6 + 0xaea); } }
 set_OL(local_a);
 delay_1000(2);
 *param_1 = local_6;
 param_1[1] = local_4;
 param_1[2] = local_a;
 return;
/* ==== E3952 E143:2522 find_AFC_all */
uint __cdecl16far
find_AFC_all(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_10(1);
 local_4 = scan_AFC_all(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 set_best_AFC(local_a,0x40,local_4);
 return local_4;
/* ==== E39A4 E143:2574 find_OL_all */
uint __cdecl16far
find_OL_all(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = scan_OL_all(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 set_best_OL(local_a,0x40,local_4);
 return local_4;
/* ==== E39F6 E143:25C6 find_OL_wide_all (no caller found) */
uint __cdecl16far
find_OL_wide_all(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = scan_OL_wide_all(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 set_best_OL(local_a,0x40,local_4);
 return local_4;
/* ==== E3A48 E143:2618 find_OL_wide_until_peak (no caller found) */
uint __cdecl16far
find_OL_wide_until_peak(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = scan_OL_wide_until_peak(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 set_best_OL(local_a,0x40,local_4);
 return local_4;
/* ==== E3A9C E143:266C find_AFC_until_peak */
uint __cdecl16far
find_AFC_until_peak(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_10(1);
 local_4 = scan_AFC_until_peak(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 set_best_AFC(local_a,0x40,local_4);
 return local_4;
/* ==== E3AF0 E143:26C0 find_OL_until_peak (no caller found) */
uint __cdecl16far
find_OL_until_peak(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = scan_OL_until_peak(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 set_best_OL(local_a,0x40,local_4);
 return local_4;
/* ==== E3B44 E143:2714 find_AFC_sweep */
void __cdecl16far
find_AFC_sweep(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_AFC(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3B7A E143:274A find_AFC_sweep_slow (no caller found) */
void __cdecl16far
find_AFC_sweep_slow(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_AFC_slow(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3BB0 E143:2780 find_OL_sweep */
void __cdecl16far
find_OL_sweep(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_OL(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3BE6 E143:27B6 find_OL_sweep_wide */
void __cdecl16far
find_OL_sweep_wide(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_OL_wide(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3C1C E143:27EC AFC_range_by_mag (no caller found) */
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
/* ==== E3C72 E143:2842 send_focus_debug */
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
/* ==== E3CC4 DAEB:8E14 send_OL */
undefined2 send_OL(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_OL();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3CF6 E143:28C6 send_AFC */
undefined2 send_AFC(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_AFC();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3D28 E143:28F8 send_distance_debug (no caller found) */
undefined2 send_distance_debug(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_2_words(0,(char)focus_distance);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3D5E E143:292E bus_end_of_block */
void bus_end_of_block(void)
 io_board_write(0xff,0xff,-1,0xffff);
 return;
/* ==== E3D7C E143:294C min_magnification_18 (no caller found) */
uint min_magnification_18(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x18) {
  eos_magnification_hw(0xd18);
  return C11(xo_AH,uVar1); }
 return 0xffff;
/* ==== E3DBA E143:298A restore_magnification (no caller found) */
undefined2 restore_magnification(int param_1)
 
 uVar1 = 0x40;
 if (param_1 != -1) {
  uVar1 = eos_magnification_hw(param_1 + 0xd00); }
 return uVar1;
/* ==== E3DDE E143:29AE save_magnification */
void save_magnification(void)
 
 bVar1 = get_magnification();
 saved_magnification = (uint)bVar1;
 return;
/* ==== E3DF4 E143:29C4 get_saved_magnification (no caller found) */
undefined2 get_saved_magnification(void)
 return saved_magnification;
/* ==== E3E04 E143:29D4 save_contrast (no caller found) */
void save_contrast(void)
 saved_contrast = get_contrast();
 return;
/* ==== E3E18 E143:29E8 get_saved_contrast (no caller found) */
undefined2 get_saved_contrast(void)
 return saved_contrast;
/* ==== E3E28 E143:29F8 restore_magnification_if_changed (no caller found) */
void restore_magnification_if_changed(void)
 
 uVar2 = get_saved_magnification();
 bVar1 = get_magnification();
 if (uVar2 != bVar1) {
  eos_magnification_hw(uVar2 + 0xd00); }
 return;
/* ==== E3E64 E143:2A34 restore_contrast_if_changed (no caller found) */
void restore_contrast_if_changed(void)
 
 iVar1 = get_contrast();
 iVar2 = get_saved_contrast();
 if (iVar2 != iVar1) {
  uVar3 = get_saved_contrast();
  set_contrast_PMT(uVar3); }
 return;
/* ==== E3E8C E143:2A5C save_WD_mm */
void save_WD_mm(void)
 working_distance_mm(&saved_WD_mm);
 return;
/* ==== E3EA6 E143:2A76 get_saved_WD_mm */
void get_saved_WD_mm(undefined2 *param_1)
 *param_1 = saved_WD_mm;
 ((u16 *)param_1)[1] = saved_WD_mm_p2;
 return;
/* ==== E3EC2 E143:2A92 contrast_into_600_E00 (no caller found) */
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
/* ==== E3F12 E143:2AE2 restore_contrast (no caller found) */
undefined2 restore_contrast(int param_1)
 
 uVar1 = 0x40;
 if (param_1 != -1) {
  uVar1 = set_contrast_PMT(param_1); }
 return uVar1;
/* ==== E3F2E E143:2AFE contrast_FF00_loop (no caller found) */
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
/* ==== E3FB4 E143:2B84 auto_focus_by_signal */
void auto_focus_by_signal(void)
 
 get_signal();
 uVar1 = get_vacuum_mode();
 uVar2 = get_signal();
 if (0x15 < uVar2) {
  return; }
          /* WARNING: Switch is manually overridden */
 switch((undefined4)*(u16 *)(uVar2 * 2 + 0x2bc0)) {
 case 0xe401c:
  afd_secondary();
  return;
 case 0xe4026:
  break;
 case 0xe403c:
  break;
 case 0xe4048:
  goto override_jmp_e000_3feb_case_1;
 case 0xe404d:
  return; }
 if ((uVar1 != 2) && (uVar1 == 4)) {
  auto_focus_BEI_a();
  return; }
override_jmp_e000_3feb_case_1:
 auto_focus_BEI_b();
 return;
/* ==== E4052 E405:0002 add_max_FFF */
uint near add_max_FFF(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E4074 E405:0024 sub_min_0 */
int near sub_min_0(uint param_1,uint param_2)
 if (param_1 < param_2) {
  param_1 = 0; }
 else {
  param_1 = param_1 - param_2; }
 return param_1;
/* ==== E4098 E405:0048 set_brightness */
void set_brightness(uint param_1)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x6e)) {
  case 0xe40ec:
   brightness_other = param_1;
   goto LAB_e000_4106; } }
 brightness = param_1;
LAB_e000_4106:
 io_board_write(0xf2,0xad,-0x40,param_1);
 return;
/* ==== E4120 E405:00D0 set_contrast_PMT */
void set_contrast_PMT(undefined2 param_1)
 
 uVar2 = get_signal();
 if (uVar2 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar2 * 2 + 0xf7)) {
  case 0xe4175:
   contrast_other = param_1;
   goto LAB_e000_418f; } }
 contrast = param_1;
LAB_e000_418f:
 pmt_law(param_1,(byte *)C22(unaff_SS,&local_3),(byte *)C22(unaff_SS,&local_4));
 io_board_write(0xf2,0xac,-0x40,0x400);
 if (uVar2 < 2) {
  io_board_write(0xf2,0xa4,'\0',~(uint)local_4);
  bVar1 = 0xa8; }
 else {
  if (uVar2 < 7) {
   return; }
  io_board_write(0xf2,0xb4,'\0',~(uint)local_4);
  bVar1 = 0xb8; }
 io_board_write(0xf2,bVar1,'\0',~(uint)local_3);
 return;
/* ==== E4222 E405:01D2 set_gain */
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
/* ==== E429C E405:024C set_brightness_by_signal */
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
/* ==== E4316 E405:02C6 set_shadow_contrast (no caller found) */
void set_shadow_contrast(uint param_1)
 shadow_contrast = param_1;
 io_board_write(0xf2,0xbc,-0x3c,param_1);
 return;
/* ==== E4342 E405:02F2 set_COMPO_brightness */
void set_COMPO_brightness(uint param_1)
 COMPO_brightness_now = param_1;
 io_board_write(0xf2,0xbd,-0x3c,param_1);
 return;
/* ==== E436E E405:031E set_CL */
void set_CL(uint param_1)
 io_board_write(0xf0,5,'$',param_1);
 return;
/* ==== E4390 E405:0340 set_BEI_gain_relays */
undefined2 set_BEI_gain_relays(byte param_1)
 
 uVar1 = 0x40;
 if (param_1 < 8) {
  BEI_gain_relays = BEI_gain_relays & 0x80 | param_1;
  uVar1 = io_board_write(0xf2,0xb0,'\0',(uint)BEI_gain_relays); }
 return uVar1;
/* ==== E43D4 E405:0384 get_BEI_gain_relays */
byte get_BEI_gain_relays(void)
 return BEI_gain_relays & 0xf;
/* ==== E43EC E405:039C mode_DC_on */
undefined2 mode_DC_on(void)
 out(4,8);
 return 8;
/* ==== E43FE E405:03AE set_video_adc_dacs_minus_20 (no caller found) */
char set_video_adc_dacs_minus_20(void)
 
 uVar1 = get_video_gain();
 out(0x10,uVar1);
 cVar2 = get_video_offset();
 out(0x12,cVar2 + -0x20);
 return cVar2 + -0x20;
/* ==== E441A E405:03CA scan_auto_DC */
void scan_auto_DC(void)
 mode_DC_on();
 set_video_adc_dacs();
 set_scan_mode_hw(0);
 io_board_write(0xf3,0x88,'\0',0);
 io_board_write(0xf3,0x84,'\0',0x20);
 delay_100(1);
 return;
/* ==== E446E E405:041E scan_restore */
void scan_restore(void)
 
 io_board_write(0xf3,0x84,'\0',0);
 bVar1 = get_scan_mode_number();
 set_scan_mode_hw(bVar1);
 return;
/* ==== E44A4 E405:0454 slow_scan_gain_relay */
void slow_scan_gain_relay(void)
 
 bVar1 = get_scan_mode_number();
 if (((bVar1 != 0) && (bVar1 != 1)) && (1 < bVar1)) {
  bVar1 = get_BEI_gain_relays();
  set_BEI_gain_relays((bVar1 & 4) + 3); }
 return;
/* ==== E44EC E405:049C target_minus */
undefined4 near target_minus(uint param_1,int param_2,byte param_3)
 
 if ((param_2 != 0) || (param_3 < param_1)) {
  bVar1 = param_1 < param_3;
  param_1 = param_1 - param_3;
  param_2 = param_2 - (uint)bVar1;
  if ((param_2 == 0) && (param_1 < 4)) {
   param_1 = 4;
   param_2 = 0; } }
 return C22(param_2,param_1);
/* ==== E4536 E405:04E6 target_plus */
uint near target_plus(uint param_1,int param_2,byte param_3)
 
 bVar1 = CARRY2(param_1,(uint)param_3);
 param_1 = param_1 + param_3;
 if ((param_2 + (uint)bVar1 != 0) || (0xff < param_1)) {
  param_1 = 0xff; }
 return param_1;
/* ==== E456E E405:051E svc_1E0D_targets */
void svc_1E0D_targets(int param_1,uint param_2,uint param_3,uint param_4)
 
 local_5 = -1;
 if (param_1 == 0x1e0d) {
  targets_avg_SEI_p10 = param_2 >> 8;
  uVar2 = 0;
  targets_avg_SEI_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0x5a),*(int *)(local_4 * 4 + 0x5c),10);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0x5e) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x60) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0x62),*(int *)(local_4 * 4 + 100),10);
   *(uint *)(local_4 * 4 + 0x5e) = uVar1;
   *(u16 *)(local_4 * 4 + 0x60) = uVar2; }
  targets_pp_SEI_p10 = param_2 & 0xff;
  uVar2 = 0;
  targets_pp_SEI_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0x7e),*(int *)(local_4 * 4 + 0x80),7);
   *(uint *)(local_4 * 4 + 0x82) = uVar1;
   *(u16 *)(local_4 * 4 + 0x84) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0x86),*(int *)(local_4 * 4 + 0x88),7);
   *(u16 *)(local_4 * 4 + 0x82) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x84) = (int)((ulong)uVar3 >> 0x10); }
  targets_avg_TOPO_p10 = param_3 >> 8;
  uVar2 = 0;
  targets_avg_TOPO_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0xa2),*(int *)(local_4 * 4 + 0xa4),10);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0xa6) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xa8) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0xaa),*(int *)(local_4 * 4 + 0xac),10);
   *(uint *)(local_4 * 4 + 0xa6) = uVar1;
   *(u16 *)(local_4 * 4 + 0xa8) = uVar2; }
  targets_pp_TOPO_p10 = param_3 & 0xff;
  uVar2 = 0;
  targets_pp_TOPO_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0xc6),*(int *)(local_4 * 4 + 200),7);
   *(uint *)(local_4 * 4 + 0xca) = uVar1;
   *(u16 *)(local_4 * 4 + 0xcc) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0xce),*(int *)(local_4 * 4 + 0xd0),7);
   *(u16 *)(local_4 * 4 + 0xca) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xcc) = (int)((ulong)uVar3 >> 0x10); }
  targets_avg_COMPO_p10 = param_4 >> 8;
  uVar2 = 0;
  targets_avg_COMPO_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0xea),*(int *)(local_4 * 4 + 0xec),5);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0xee) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xf0) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0xf2),*(int *)(local_4 * 4 + 0xf4),6);
   *(uint *)(local_4 * 4 + 0xee) = uVar1;
   *(u16 *)(local_4 * 4 + 0xf0) = uVar2; }
  targets_pp_COMPO_p10 = param_4 & 0xff;
  uVar2 = 0;
  targets_pp_COMPO_p12 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = target_plus(*(uint *)(local_4 * 4 + 0x10e),*(int *)(local_4 * 4 + 0x110),7);
   *(uint *)(local_4 * 4 + 0x112) = uVar1;
   *(u16 *)(local_4 * 4 + 0x114) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = target_minus(*(uint *)(local_4 * 4 + 0x116),*(int *)(local_4 * 4 + 0x118),7);
   *(u16 *)(local_4 * 4 + 0x112) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x114) = (int)((ulong)uVar3 >> 0x10); }
  while (local_5 != '\0') {
   local_5 = send_4_words(0x8d,(char)param_2,(char)param_3,(char)param_4); } }
 last_1E0D = param_2;
 last_1E0D_p2 = param_3;
 last_1E0D_p4 = param_4;
 return;
/* ==== E48C0 E405:0870 set_targets_SEI */
void set_targets_SEI(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)((int)(u16 *)&levels_contrast_p16 + 1);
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
  case 0xe4927:
   target_peak_to_peak = targets_pp_SEI;
   target_peak_to_peak_p2 = targets_pp_SEI_p2;
   report_target_contrast = levels_contrast_pA;
   break;
  case 0xe4941:
   target_peak_to_peak = targets_pp_SEI_p4;
   target_peak_to_peak_p2 = targets_pp_SEI_p6;
   report_target_contrast = levels_contrast_pC;
   break;
  case 0xe495b:
   target_peak_to_peak = targets_pp_SEI_p8;
   target_peak_to_peak_p2 = targets_pp_SEI_pA;
   report_target_contrast = levels_contrast_pE;
   break;
  case 0xe4975:
   target_peak_to_peak = targets_pp_SEI_pC;
   target_peak_to_peak_p2 = targets_pp_SEI_pE;
   report_target_contrast = levels_contrast_p10;
   break;
  case 0xe498e:
   target_peak_to_peak = targets_pp_SEI_p10;
   target_peak_to_peak_p2 = targets_pp_SEI_p12;
   report_target_contrast = levels_contrast_p12;
   break;
  case 0xe49a7:
   target_peak_to_peak = targets_pp_SEI_p14;
   target_peak_to_peak_p2 = targets_pp_SEI_p16;
   report_target_contrast = levels_contrast_p14;
   break;
  case 0xe49c0:
   target_peak_to_peak = targets_pp_SEI_p18;
   target_peak_to_peak_p2 = targets_pp_SEI_p1A;
   report_target_contrast = levels_contrast_p16;
   break;
  case 0xe49d9:
   target_peak_to_peak = targets_pp_SEI_p1C;
   target_peak_to_peak_p2 = targets_pp_SEI_p1E;
   report_target_contrast = levels_contrast_p18;
   break;
  case 0xe49f2:
   target_peak_to_peak = targets_pp_SEI_p20;
   target_peak_to_peak_p2 = targets_pp_SEI_p22;
   report_target_contrast = levels_contrast_p1A; }
  report_target_contrast_p2 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x9d4)) {
  case 0xe4a44:
   target_average = targets_avg_SEI;
   target_average_p2 = targets_avg_SEI_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe4a5e:
   target_average = targets_avg_SEI_p4;
   target_average_p2 = targets_avg_SEI_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe4a78:
   target_average = targets_avg_SEI_p8;
   target_average_p2 = targets_avg_SEI_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe4a92:
   target_average = targets_avg_SEI_pC;
   target_average_p2 = targets_avg_SEI_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe4aab:
   target_average = targets_avg_SEI_p10;
   target_average_p2 = targets_avg_SEI_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe4ac4:
   target_average = targets_avg_SEI_p14;
   target_average_p2 = targets_avg_SEI_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe4add:
   target_average = targets_avg_SEI_p18;
   target_average_p2 = targets_avg_SEI_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe4af6:
   target_average = targets_avg_SEI_p1C;
   target_average_p2 = targets_avg_SEI_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe4b0f:
   target_average = targets_avg_SEI_p20;
   target_average_p2 = targets_avg_SEI_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe4b2f:
   goto override_jmp_e000_4a1f_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_4a1f_case_5:
 return;
/* ==== E4B36 E405:0AE6 set_targets_PMT2 */
void set_targets_PMT2(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)0xb29;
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
  case 0xe4b9d:
   target_peak_to_peak = targets_pp_SEI;
   target_peak_to_peak_p2 = targets_pp_SEI_p2;
   report_target_contrast = levels_contrast_pA;
   break;
  case 0xe4bb7:
   target_peak_to_peak = targets_pp_SEI_p4;
   target_peak_to_peak_p2 = targets_pp_SEI_p6;
   report_target_contrast = levels_contrast_pC;
   break;
  case 0xe4bd1:
   target_peak_to_peak = targets_pp_SEI_p8;
   target_peak_to_peak_p2 = targets_pp_SEI_pA;
   report_target_contrast = levels_contrast_pE;
   break;
  case 0xe4beb:
   target_peak_to_peak = targets_pp_SEI_pC;
   target_peak_to_peak_p2 = targets_pp_SEI_pE;
   report_target_contrast = levels_contrast_p10;
   break;
  case 0xe4c04:
   target_peak_to_peak = targets_pp_SEI_p10;
   target_peak_to_peak_p2 = targets_pp_SEI_p12;
   report_target_contrast = levels_contrast_p12;
   break;
  case 0xe4c1d:
   target_peak_to_peak = targets_pp_SEI_p14;
   target_peak_to_peak_p2 = targets_pp_SEI_p16;
   report_target_contrast = levels_contrast_p14;
   break;
  case 0xe4c36:
   target_peak_to_peak = targets_pp_SEI_p18;
   target_peak_to_peak_p2 = targets_pp_SEI_p1A;
   report_target_contrast = levels_contrast_p16;
   break;
  case 0xe4c4f:
   target_peak_to_peak = targets_pp_SEI_p1C;
   target_peak_to_peak_p2 = targets_pp_SEI_p1E;
   report_target_contrast = levels_contrast_p18;
   break;
  case 0xe4c68:
   target_peak_to_peak = targets_pp_SEI_p20;
   target_peak_to_peak_p2 = targets_pp_SEI_p22;
   report_target_contrast = levels_contrast_p1A; }
  report_target_contrast_p2 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xc4a)) {
  case 0xe4cba:
   target_average = targets_avg_SEI;
   target_average_p2 = targets_avg_SEI_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe4cd4:
   target_average = targets_avg_SEI_p4;
   target_average_p2 = targets_avg_SEI_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe4cee:
   target_average = targets_avg_SEI_p8;
   target_average_p2 = targets_avg_SEI_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe4d08:
   target_average = targets_avg_SEI_pC;
   target_average_p2 = targets_avg_SEI_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe4d21:
   target_average = targets_avg_SEI_p10;
   target_average_p2 = targets_avg_SEI_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe4d3a:
   target_average = targets_avg_SEI_p14;
   target_average_p2 = targets_avg_SEI_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe4d53:
   target_average = targets_avg_SEI_p18;
   target_average_p2 = targets_avg_SEI_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe4d6c:
   target_average = targets_avg_SEI_p1C;
   target_average_p2 = targets_avg_SEI_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe4d85:
   target_average = targets_avg_SEI_p20;
   target_average_p2 = targets_avg_SEI_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe4da5:
   goto override_jmp_e000_4c95_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_4c95_case_5:
 return;
/* ==== E4DAC E405:0D5C set_targets_TOPO */
void set_targets_TOPO(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)0xd9f;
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
  case 0xe4e13:
   target_peak_to_peak = targets_pp_TOPO;
   target_peak_to_peak_p2 = targets_pp_TOPO_p2;
   report_target_contrast = levels_contrast_pA;
   break;
  case 0xe4e36:
   target_peak_to_peak = targets_pp_TOPO_p4;
   target_peak_to_peak_p2 = targets_pp_TOPO_p6;
   report_target_contrast = levels_contrast_pC;
   break;
  case 0xe4e4f:
   target_peak_to_peak = targets_pp_TOPO_p8;
   target_peak_to_peak_p2 = targets_pp_TOPO_pA;
   report_target_contrast = levels_contrast_pE;
   break;
  case 0xe4e68:
   target_peak_to_peak = targets_pp_TOPO_pC;
   target_peak_to_peak_p2 = targets_pp_TOPO_pE;
   report_target_contrast = levels_contrast_p10;
   break;
  case 0xe4e81:
   target_peak_to_peak = targets_pp_TOPO_p10;
   target_peak_to_peak_p2 = targets_pp_TOPO_p12;
   report_target_contrast = levels_contrast_p12;
   break;
  case 0xe4e9a:
   target_peak_to_peak = targets_pp_TOPO_p14;
   target_peak_to_peak_p2 = targets_pp_TOPO_p16;
   report_target_contrast = levels_contrast_p14;
   break;
  case 0xe4eb4:
   target_peak_to_peak = targets_pp_TOPO_p18;
   target_peak_to_peak_p2 = targets_pp_TOPO_p1A;
   report_target_contrast = levels_contrast_p16;
   break;
  case 0xe4ece:
   target_peak_to_peak = targets_pp_TOPO_p1C;
   target_peak_to_peak_p2 = targets_pp_TOPO_p1E;
   report_target_contrast = levels_contrast_p18;
   break;
  case 0xe4ee8:
   report_target_contrast = levels_contrast_p1A;
   report_target_contrast_p2 = 0;
   target_peak_to_peak = targets_pp_TOPO_p20;
   target_peak_to_peak_p2 = targets_pp_TOPO_p22;
   goto LAB_e000_4f08; }
  report_target_contrast_p2 = 0; }
LAB_e000_4f08:
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xeca)) {
  case 0xe4f3a:
   target_average = targets_avg_TOPO;
   target_average_p2 = targets_avg_TOPO_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe4f54:
   target_average = targets_avg_TOPO_p4;
   target_average_p2 = targets_avg_TOPO_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe4f6e:
   target_average = targets_avg_TOPO_p8;
   target_average_p2 = targets_avg_TOPO_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe4f88:
   target_average = targets_avg_TOPO_pC;
   target_average_p2 = targets_avg_TOPO_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe4fa1:
   target_average = targets_avg_TOPO_p10;
   target_average_p2 = targets_avg_TOPO_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe4fba:
   target_average = targets_avg_TOPO_p14;
   target_average_p2 = targets_avg_TOPO_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe4fd3:
   target_average = targets_avg_TOPO_p18;
   target_average_p2 = targets_avg_TOPO_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe4fec:
   target_average = targets_avg_TOPO_p1C;
   target_average_p2 = targets_avg_TOPO_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe5005:
   target_average = targets_avg_TOPO_p20;
   target_average_p2 = targets_avg_TOPO_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe5025:
   goto override_jmp_e000_4f15_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_4f15_case_5:
 return;
/* ==== E502C E405:0FDC set_targets_COMPO */
void set_targets_COMPO(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)0x101f;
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
  case 0xe5093:
   target_peak_to_peak = targets_pp_COMPO;
   target_peak_to_peak_p2 = targets_pp_COMPO_p2;
   report_target_contrast = levels_contrast_pA;
   break;
  case 0xe50ad:
   target_peak_to_peak = targets_pp_COMPO_p4;
   target_peak_to_peak_p2 = targets_pp_COMPO_p6;
   report_target_contrast = levels_contrast_pC;
   break;
  case 0xe50c7:
   target_peak_to_peak = targets_pp_COMPO_p8;
   target_peak_to_peak_p2 = targets_pp_COMPO_pA;
   report_target_contrast = levels_contrast_pE;
   break;
  case 0xe50e1:
   target_peak_to_peak = targets_pp_COMPO_pC;
   target_peak_to_peak_p2 = targets_pp_COMPO_pE;
   report_target_contrast = levels_contrast_p10;
   break;
  case 0xe50fa:
   target_peak_to_peak = targets_pp_COMPO_p10;
   target_peak_to_peak_p2 = targets_pp_COMPO_p12;
   report_target_contrast = levels_contrast_p12;
   break;
  case 0xe5113:
   target_peak_to_peak = targets_pp_COMPO_p14;
   target_peak_to_peak_p2 = targets_pp_COMPO_p16;
   report_target_contrast = levels_contrast_p14;
   break;
  case 0xe512c:
   target_peak_to_peak = targets_pp_COMPO_p18;
   target_peak_to_peak_p2 = targets_pp_COMPO_p1A;
   report_target_contrast = levels_contrast_p16;
   break;
  case 0xe5145:
   target_peak_to_peak = targets_pp_COMPO_p1C;
   target_peak_to_peak_p2 = targets_pp_COMPO_p1E;
   report_target_contrast = levels_contrast_p18;
   break;
  case 0xe515e:
   target_peak_to_peak = targets_pp_COMPO_p20;
   target_peak_to_peak_p2 = targets_pp_COMPO_p22;
   report_target_contrast = levels_contrast_p1A; }
  report_target_contrast_p2 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x1140)) {
  case 0xe51b0:
   target_average = targets_avg_COMPO;
   target_average_p2 = targets_avg_COMPO_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe51ca:
   target_average = targets_avg_COMPO_p4;
   target_average_p2 = targets_avg_COMPO_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe51e4:
   target_average = targets_avg_COMPO_p8;
   target_average_p2 = targets_avg_COMPO_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe51fe:
   target_average = targets_avg_COMPO_pC;
   target_average_p2 = targets_avg_COMPO_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe5217:
   target_average = targets_avg_COMPO_p10;
   target_average_p2 = targets_avg_COMPO_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe5230:
   target_average = targets_avg_COMPO_p14;
   target_average_p2 = targets_avg_COMPO_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe5249:
   target_average = targets_avg_COMPO_p18;
   target_average_p2 = targets_avg_COMPO_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe5262:
   target_average = targets_avg_COMPO_p1C;
   target_average_p2 = targets_avg_COMPO_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe527b:
   target_average = targets_avg_COMPO_p20;
   target_average_p2 = targets_avg_COMPO_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe529b:
   goto override_jmp_e000_518b_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_518b_case_5:
 return;
/* ==== E52A2 E405:1252 set_targets_other */
void set_targets_other(void)
 
 uVar2 = get_rx_1B_ACB_target();
 uVar3 = get_rx_1B_ACB_target();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)0x1292;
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
  case 0xe5306:
   target_peak_to_peak = targets_pp_COMPO;
   target_peak_to_peak_p2 = targets_pp_COMPO_p2;
   break;
  case 0xe530f:
   target_peak_to_peak = targets_pp_COMPO_p4;
   target_peak_to_peak_p2 = targets_pp_COMPO_p6;
   break;
  case 0xe5318:
   target_peak_to_peak = targets_pp_COMPO_p8;
   target_peak_to_peak_p2 = targets_pp_COMPO_pA;
   break;
  case 0xe5321:
   target_peak_to_peak = targets_pp_COMPO_pC;
   target_peak_to_peak_p2 = targets_pp_COMPO_pE;
   break;
  case 0xe532a:
   target_peak_to_peak = targets_pp_COMPO_p10;
   target_peak_to_peak_p2 = targets_pp_COMPO_p12;
   break;
  case 0xe5333:
   target_peak_to_peak = targets_pp_COMPO_p14;
   target_peak_to_peak_p2 = targets_pp_COMPO_p16;
   break;
  case 0xe533c:
   target_peak_to_peak = targets_pp_COMPO_p18;
   target_peak_to_peak_p2 = targets_pp_COMPO_p1A;
   break;
  case 0xe5345:
   target_peak_to_peak = targets_pp_COMPO_p1C;
   target_peak_to_peak_p2 = targets_pp_COMPO_p1E;
   break;
  case 0xe534e:
   target_peak_to_peak = targets_pp_COMPO_p20;
   target_peak_to_peak_p2 = targets_pp_COMPO_p22; } }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x131e)) {
  case 0xe538e:
   target_average = targets_avg_COMPO;
   target_average_p2 = targets_avg_COMPO_p2;
   report_target_brightness = levels_brightness_p1A;
   break;
  case 0xe53a8:
   target_average = targets_avg_COMPO_p4;
   target_average_p2 = targets_avg_COMPO_p6;
   report_target_brightness = levels_brightness_p18;
   break;
  case 0xe53c2:
   target_average = targets_avg_COMPO_p8;
   target_average_p2 = targets_avg_COMPO_pA;
   report_target_brightness = levels_brightness_p16;
   break;
  case 0xe53dc:
   target_average = targets_avg_COMPO_pC;
   target_average_p2 = targets_avg_COMPO_pE;
   report_target_brightness = levels_brightness_p14;
   break;
  case 0xe53f5:
   target_average = targets_avg_COMPO_p10;
   target_average_p2 = targets_avg_COMPO_p12;
   report_target_brightness = levels_brightness_p12;
   break;
  case 0xe540e:
   target_average = targets_avg_COMPO_p14;
   target_average_p2 = targets_avg_COMPO_p16;
   report_target_brightness = levels_brightness_p10;
   break;
  case 0xe5427:
   target_average = targets_avg_COMPO_p18;
   target_average_p2 = targets_avg_COMPO_p1A;
   report_target_brightness = levels_brightness_pE;
   break;
  case 0xe5440:
   target_average = targets_avg_COMPO_p1C;
   target_average_p2 = targets_avg_COMPO_p1E;
   report_target_brightness = levels_brightness_pC;
   break;
  case 0xe5459:
   target_average = targets_avg_COMPO_p20;
   target_average_p2 = targets_avg_COMPO_p22;
   report_target_brightness = levels_brightness_pA;
   break;
  case 0xe5479:
   goto override_jmp_e000_5369_case_5; }
  report_target_brightness_p2 = 0; }
override_jmp_e000_5369_case_5:
 return;
/* ==== E5480 E405:1430 set_targets */
void set_targets(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x1456)) {
  case 0xe54d4:
   set_targets_PMT2();
   return;
  case 0xe54dd:
   set_targets_TOPO();
   return;
  case 0xe54e6:
   set_targets_COMPO();
   return;
  case 0xe54ef:
   set_targets_other();
   return; } }
 set_targets_SEI();
 return;
/* ==== E5502 E405:14B2 send_contrast_brightness */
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
/* ==== E555C E405:150C send_COMPO_brightness */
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
/* ==== E55BC E405:156C send_BEI_gain */
void send_BEI_gain(void)
 
 local_3 = -1;
 bVar1 = get_BEI_gain_relays();
 iVar2 = (bVar1 & 0xf) + 0x5180;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)iVar2); }
 sent_BEI_gain = iVar2;
 return;
/* ==== E55FE E405:15AE average_level */
void average_level(uint *param_1,undefined2 param_2,int param_3,undefined *param_4)
 
 local_6 = 0;
 local_4 = 0;
 for (local_8 = 0; (int)local_8 < param_3; local_8 = local_8 + 1) {
  bVar1 = CARRY2(local_6,(uint)*(byte *)(local_8 | 0x8000));
  local_6 = local_6 + *(byte *)(local_8 | 0x8000);
  local_4 = local_4 + bVar1; }
 average_parts = local_6;
 average_parts_p2 = local_4;
 average_parts_p4 = (*(code *)param_4)(0xe405);
 *param_1 = average_parts;
 param_1[1] = average_parts_p2;
 param_1[2] = average_parts_p4;
 return;
/* ==== E5677 E405:1627 mean_distance_from_zero */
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
 distance_parts_p4 = (*(code *)param_4)(0xed62);
 *param_1 = distance_parts;
 param_1[1] = distance_parts_p2;
 param_1[2] = distance_parts_p4;
 return;
/* ==== E5708 E405:16B8 mean_peak_to_peak */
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
  *(int *)(local_a * 4 + 0x2d26) = (uint)local_e - (uint)local_f;
  *(int *)(local_a * 4 + 0x2d28) = (int)((uint)local_e - (uint)local_f) >> 0xf;
  local_a = local_a + 1; }
 for (local_8 = 0; (int)local_8 < local_a; local_8 = local_8 + 1) {
  uVar2 = *(uint *)(local_8 * 4 + 0x2d26);
  bVar3 = CARRY2(local_6,uVar2);
  local_6 = local_6 + uVar2;
  local_4 = local_4 + *(int *)(local_8 * 4 + 0x2d28) + (uint)bVar3; }
 swing_parts = local_6;
 swing_parts_p2 = local_4;
 swing_parts_p4 = (*(code *)param_5)(0xe405);
 *param_1 = swing_parts;
 param_1[1] = swing_parts_p2;
 param_1[2] = swing_parts_p4;
 return;
/* ==== E5804 E405:17B4 peak_to_peak_while_sampling (no caller found) */
void __cdecl16far
peak_to_peak_while_sampling(uint *param_1,u16 param_2,int param_3,int param_4,undefined *param_5)
 
 uVar4 = 0xe405;
 local_6 = 0;
 local_4 = 0;
 local_8 = 0;
 local_a = 0;
 do {
  local_11 = 0;
  local_12 = 0xff;
  if (param_3 <= (int)local_8) {
   for (local_8 = 0; (int)local_8 < local_a; local_8 = local_8 + 1) {
    uVar2 = *(uint *)(local_8 * 4 + 0x2d26);
    bVar5 = CARRY2(local_6,uVar2);
    local_6 = local_6 + uVar2;
    local_4 = local_4 + *(int *)(local_8 * 4 + 0x2d28) + (uint)bVar5; }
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
LAB_e000_5867:
    bVar1 = *(byte *)(local_8 | 0x8000);
    if (bVar1 < local_11) {
     if (bVar1 < local_12) {
      local_12 = bVar1; } }
    else {
     local_11 = bVar1; }
    local_8 = local_8 + 1; }
   else {
    uVar4 = 0xe06f;
    iVar3 = sampling_done();
    if (iVar3 != 0) goto LAB_e000_5867; } }
  *(int *)(local_a * 4 + 0x2d26) = (uint)local_11 - (uint)local_12;
  *(int *)(local_a * 4 + 0x2d28) = (int)((uint)local_11 - (uint)local_12) >> 0xf;
  local_a = local_a + 1; } while( true );
/* ==== E5922 E405:18D2 sort_samples (no caller found) */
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
/* ==== E5A70 E405:1A20 step_brightness_down_to_target */
int near step_brightness_down_to_target(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 set_brightness_by_signal(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 < local_4) {
   return -1; }
  local_6 = local_6 + 1;
  set_brightness_by_signal(local_4);
  average_level((uint *)(local_c * 6 + 0x1526),0x40,param_4,(undefined *)0x560);
  iVar2 = get_brightness();
  *(int *)(local_c * 6 + 0x152a) = iVar2 - param_3;
  if ((*(int *)(local_c * 6 + 0x1528) == 0) && (*(uint *)(local_c * 6 + 0x1526) < param_4)) {
   *(u16 *)(local_c * 6 + 0x1526) = 0;
   *(u16 *)(local_c * 6 + 0x1528) = 0; }
  else {
   long_divide_assign(); }
  uVar1 = *(uint *)(local_c * 6 + 0x1528);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_c * 6 + 0x1526) <= target_average)))) break;
  local_c = local_c + 1; }
 set_brightness_by_signal(*(uint *)(local_c * 6 + 0x152a));
 return local_6;
/* ==== E5B9B E405:1B4B bisect_brightness_BEI */
undefined2 near bisect_brightness_BEI(uint param_1,int param_2,uint param_3)
 
 local_10 = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_brightness_by_signal(param_1 + local_6 >> 1);
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_10)) {
   if (local_10 < 0x14) {
    return 0; }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  set_brightness_by_signal(uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&acb_work,0x40,param_3,(undefined *)0x560);
  if ((acb_work_p2 == 0) && (acb_work < param_3)) {
   acb_work = param_3;
   acb_work_p2 = 0; }
  uVar4 = acb_work_p2;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = acb_work_p2;
   uVar3 = long_divide_unsigned(param_3,0);
   if (uVar4 < target_average_p2) {
    return 1; }
   if ((uVar4 == target_average_p2) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = acb_work_p2;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = acb_work_p2;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 2)) {
   return 1; }
  local_10 = local_10 + 1; } while( true );
/* ==== E5D2B E405:1CDB step_BEI_gain_5 */
int near step_BEI_gain_5(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_c = 0;
 scan_auto_AC();
 set_BEI_gain_relays(5);
 BEI_gain_total = param_1;
 local_4 = param_1;
 set_gain(param_1);
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  BEI_gain_total = BEI_gain_total + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_e000_5e6c; }
  local_6 = local_6 + 1;
  set_gain(local_4);
  mean_peak_to_peak((uint *)(local_c * 6 + 0x2126),0x40,param_4,0x20,(undefined *)0x4e4);
  iVar2 = get_contrast();
  *(int *)(local_c * 6 + 0x212a) = iVar2 - param_3;
  if ((*(int *)(local_c * 6 + 0x2128) == 0) && (*(uint *)(local_c * 6 + 0x2126) < 0x10)) {
   *(u16 *)(local_c * 6 + 0x2126) = 0;
   *(u16 *)(local_c * 6 + 0x2128) = 0; }
  else {
   iVar2 = local_c * 6;
   iVar4 = 4;
   uVar3 = *(u16 *)(iVar2 + 0x2126);
   uVar5 = *(uint *)(iVar2 + 0x2128);
   do {
    uVar1 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar3 = (u16)(CONCAT12(uVar1 != 0,uVar3) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0);
   *(u16 *)(iVar2 + 0x2126) = uVar3;
   *(uint *)(iVar2 + 0x2128) = uVar5; }
  uVar5 = *(uint *)(local_c * 6 + 0x2128);
  if ((target_peak_to_peak_p2 <= uVar5) &&
   ((uVar5 != target_peak_to_peak_p2 || (target_peak_to_peak <= *(uint *)(local_c * 6 + 0x2126))))) break;
  local_c = local_c + 1; }
 local_4 = *(uint *)(local_c * 6 + 0x212a);
LAB_e000_5e6c:
 set_gain(local_4);
 BEI_gain_total = BEI_gain_total - param_3;
 return local_6;
/* ==== E5E83 E405:1E33 step_BEI_gain_1_3 */
int near step_BEI_gain_1_3(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_c = 0;
 bVar2 = false;
 set_BEI_gain_relays(1);
 local_4 = param_1;
 BEI_gain_total = param_1 + 0xc00;
 set_gain(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  BEI_gain_total = BEI_gain_total + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_e000_5fe7; }
  local_6 = local_6 + 1;
  if ((0x7ff < local_4) && (!bVar2)) {
   set_BEI_gain_relays(3);
   bVar2 = true; }
  set_gain(local_4);
  mean_peak_to_peak((uint *)(local_c * 6 + 0x2126),0x40,param_4,0x20,(undefined *)0x4e4);
  iVar3 = get_contrast();
  *(int *)(local_c * 6 + 0x212a) = iVar3 - param_3;
  if ((*(int *)(local_c * 6 + 0x2128) == 0) && (*(uint *)(local_c * 6 + 0x2126) < 0x10)) {
   *(u16 *)(local_c * 6 + 0x2126) = 0;
   *(u16 *)(local_c * 6 + 0x2128) = 0; }
  else {
   iVar3 = local_c * 6;
   iVar5 = 4;
   uVar4 = *(u16 *)(iVar3 + 0x2126);
   uVar6 = *(uint *)(iVar3 + 0x2128);
   do {
    uVar1 = uVar6 & 1;
    uVar6 = uVar6 >> 1;
    uVar4 = (u16)(CONCAT12(uVar1 != 0,uVar4) >> 1);
    iVar5 = iVar5 + -1; } while (iVar5 != 0);
   *(u16 *)(iVar3 + 0x2126) = uVar4;
   *(uint *)(iVar3 + 0x2128) = uVar6; }
  uVar6 = *(uint *)(local_c * 6 + 0x2128);
  if ((target_peak_to_peak_p2 <= uVar6) &&
   ((uVar6 != target_peak_to_peak_p2 || (target_peak_to_peak <= *(uint *)(local_c * 6 + 0x2126))))) break;
  local_c = local_c + 1; }
 local_4 = *(uint *)(local_c * 6 + 0x212a);
LAB_e000_5fe7:
 set_gain(local_4);
 BEI_gain_total = BEI_gain_total - param_3;
 return local_6;
/* ==== E5FFE E405:1FAE step_BEI_gain_5_long */
int near step_BEI_gain_5_long(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_c = 0;
 scan_auto_AC();
 set_BEI_gain_relays(5);
 BEI_gain_total = param_1;
 local_4 = param_1;
 set_gain(param_1);
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  BEI_gain_total = BEI_gain_total + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_e000_613f; }
  local_6 = local_6 + 1;
  set_gain(local_4);
  mean_peak_to_peak((uint *)(local_c * 6 + 0x2126),0x40,param_4,0x40,(undefined *)0x4e4);
  iVar2 = get_contrast();
  *(int *)(local_c * 6 + 0x212a) = iVar2 - param_3;
  if ((*(int *)(local_c * 6 + 0x2128) == 0) && (*(uint *)(local_c * 6 + 0x2126) < 8)) {
   *(u16 *)(local_c * 6 + 0x2126) = 0;
   *(u16 *)(local_c * 6 + 0x2128) = 0; }
  else {
   iVar2 = local_c * 6;
   iVar4 = 3;
   uVar3 = *(u16 *)(iVar2 + 0x2126);
   uVar5 = *(uint *)(iVar2 + 0x2128);
   do {
    uVar1 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar3 = (u16)(CONCAT12(uVar1 != 0,uVar3) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0);
   *(u16 *)(iVar2 + 0x2126) = uVar3;
   *(uint *)(iVar2 + 0x2128) = uVar5; }
  uVar5 = *(uint *)(local_c * 6 + 0x2128);
  if ((target_peak_to_peak_p2 <= uVar5) &&
   ((uVar5 != target_peak_to_peak_p2 || (target_peak_to_peak <= *(uint *)(local_c * 6 + 0x2126))))) break;
  local_c = local_c + 1; }
 local_4 = *(uint *)(local_c * 6 + 0x212a);
LAB_e000_613f:
 set_gain(local_4);
 BEI_gain_total = BEI_gain_total - param_3;
 return local_6;
/* ==== E6156 E405:2106 step_BEI_gain_1_3_long */
int near step_BEI_gain_1_3_long(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_c = 0;
 bVar2 = false;
 set_BEI_gain_relays(1);
 local_4 = param_1;
 BEI_gain_total = param_1 + 0xc00;
 set_gain(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  BEI_gain_total = BEI_gain_total + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_e000_62ba; }
  local_6 = local_6 + 1;
  if ((0x7ff < local_4) && (!bVar2)) {
   set_BEI_gain_relays(3);
   bVar2 = true; }
  set_gain(local_4);
  mean_peak_to_peak((uint *)(local_c * 6 + 0x2126),0x40,param_4,0x40,(undefined *)0x4e4);
  iVar3 = get_contrast();
  *(int *)(local_c * 6 + 0x212a) = iVar3 - param_3;
  if ((*(int *)(local_c * 6 + 0x2128) == 0) && (*(uint *)(local_c * 6 + 0x2126) < 8)) {
   *(u16 *)(local_c * 6 + 0x2126) = 0;
   *(u16 *)(local_c * 6 + 0x2128) = 0; }
  else {
   iVar3 = local_c * 6;
   iVar5 = 3;
   uVar4 = *(u16 *)(iVar3 + 0x2126);
   uVar6 = *(uint *)(iVar3 + 0x2128);
   do {
    uVar1 = uVar6 & 1;
    uVar6 = uVar6 >> 1;
    uVar4 = (u16)(CONCAT12(uVar1 != 0,uVar4) >> 1);
    iVar5 = iVar5 + -1; } while (iVar5 != 0);
   *(u16 *)(iVar3 + 0x2126) = uVar4;
   *(uint *)(iVar3 + 0x2128) = uVar6; }
  uVar6 = *(uint *)(local_c * 6 + 0x2128);
  if ((target_peak_to_peak_p2 <= uVar6) &&
   ((uVar6 != target_peak_to_peak_p2 || (target_peak_to_peak <= *(uint *)(local_c * 6 + 0x2126))))) break;
  local_c = local_c + 1; }
 local_4 = *(uint *)(local_c * 6 + 0x212a);
LAB_e000_62ba:
 set_gain(local_4);
 BEI_gain_total = BEI_gain_total - param_3;
 return local_6;
/* ==== E62D1 E405:2281 get_BEI_gain_total (no caller found) */
undefined2 get_BEI_gain_total(void)
 return BEI_gain_total;
/* ==== E62E0 E405:2290 step_contrast_to_average */
int near step_contrast_to_average(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_a = 0;
 local_c = 0;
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
  if (param_2 < local_4) {
   local_c = -1;
   iVar2 = local_4 - param_3;
   goto LAB_e000_63fe; }
  local_c = local_c + 1;
  average_level((uint *)(local_a * 6 + 0x2126),0x40,param_4,(undefined *)0x4e4);
  if ((*(int *)(local_a * 6 + 0x2128) == 0) && (*(uint *)(local_a * 6 + 0x2126) < param_4)) {
   *(u16 *)(local_a * 6 + 0x2126) = 0;
   *(u16 *)(local_a * 6 + 0x2128) = 0; }
  else {
   long_divide_assign(); }
  iVar2 = get_contrast();
  *(int *)(local_a * 6 + 0x212a) = iVar2 - param_3;
  uVar1 = *(uint *)(local_a * 6 + 0x2128);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_a * 6 + 0x2126) <= target_average)))) break;
  local_a = local_a + 1; }
 iVar2 = *(int *)(local_a * 6 + 0x212a);
LAB_e000_63fe:
 set_contrast_PMT(iVar2);
 return local_c;
/* ==== E640E E405:23BE bisect_contrast (no caller found) */
undefined2 near bisect_contrast(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_contrast_PMT(param_1 + local_6 >> 1);
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_c)) {
   if (local_c < 0x14) {
    return 0; }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  set_contrast_PMT(uVar1);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&acb_work_p6,0x40,param_3,(undefined *)0x4e4);
  if ((acb_work_p8 == 0) && (acb_work_p6 < param_3)) {
   acb_work_p6 = param_3;
   acb_work_p8 = 0; }
  uVar4 = acb_work_p8;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = acb_work_p8;
   uVar3 = long_divide_unsigned(param_3,0);
   if (uVar4 < target_average_p2) {
    return 1; }
   if ((uVar4 == target_average_p2) && (uVar3 <= target_average)) {
    return 1; }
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
  if ((iVar2 == 0) && (uVar4 < 3)) {
   return 1; }
  local_c = local_c + 1; } while( true );
/* ==== E659A E405:254A step_brightness */
int near step_brightness(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_c = 0;
 local_e = 0;
 get_magnification();
 local_4 = param_1;
 set_brightness(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 < local_4) {
   set_brightness(local_4 - param_3);
   return -1; }
  local_e = local_e + 1;
  set_brightness(local_4);
  average_level((uint *)(local_c * 6 + 0x1526),0x40,param_4,(undefined *)0x560);
  if ((*(int *)(local_c * 6 + 0x1528) == 0) && (*(uint *)(local_c * 6 + 0x1526) < param_4)) {
   *(u16 *)(local_c * 6 + 0x1526) = 0;
   *(u16 *)(local_c * 6 + 0x1528) = 0; }
  else {
   long_divide_assign(); }
  iVar2 = get_brightness();
  *(int *)(local_c * 6 + 0x152a) = iVar2 - param_3;
  uVar1 = *(uint *)(local_c * 6 + 0x1528);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_c * 6 + 0x1526) <= target_average)))) break;
  local_c = local_c + 1; }
 set_brightness(*(uint *)(local_c * 6 + 0x152a));
 return local_e;
/* ==== E66DB E405:268B bisect_brightness */
undefined2 bisect_brightness(uint param_1,int param_2,uint param_3)
 
 local_10 = 0;
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_brightness(param_1 + local_6 >> 1);
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_10)) {
   if (local_10 < 0x14) {
    return 0; }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  set_brightness(uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&acb_work_p12,0x40,param_3,(undefined *)0x560);
  if ((acb_work_p14 == 0) && (acb_work_p12 < param_3)) {
   acb_work_p12 = param_3;
   acb_work_p14 = 0; }
  uVar4 = acb_work_p14;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = acb_work_p14;
   uVar3 = long_divide_unsigned(param_3,0);
   if (uVar4 < target_average_p2) {
    return 1; }
   if ((uVar4 == target_average_p2) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = acb_work_p14;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = acb_work_p14;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 2)) {
   return 1; }
  local_10 = local_10 + 1; } while( true );
/* ==== E6867 E405:2817 step_contrast_to_peak */
int step_contrast_to_peak(uint param_1,uint param_2,int param_3,int param_4)
 
 local_a = 0;
 local_c = 0;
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
  if (param_2 < local_4) {
   local_c = -1;
   iVar2 = local_4 - param_3;
   goto LAB_e000_6993; }
  local_c = local_c + 1;
  mean_peak_to_peak((uint *)(local_a * 6 + 0x2126),0x40,param_4,0x20,(undefined *)0x4e4);
  iVar2 = get_contrast();
  *(int *)(local_a * 6 + 0x212a) = iVar2 - param_3;
  if ((*(int *)(local_a * 6 + 0x2128) == 0) && (*(uint *)(local_a * 6 + 0x2126) < 0x10)) {
   *(u16 *)(local_a * 6 + 0x2126) = 0;
   *(u16 *)(local_a * 6 + 0x2128) = 0; }
  else {
   iVar2 = local_a * 6;
   iVar4 = 4;
   uVar3 = *(u16 *)(iVar2 + 0x2126);
   uVar5 = *(uint *)(iVar2 + 0x2128);
   do {
    uVar1 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar3 = (u16)(CONCAT12(uVar1 != 0,uVar3) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0);
   *(u16 *)(iVar2 + 0x2126) = uVar3;
   *(uint *)(iVar2 + 0x2128) = uVar5; }
  uVar5 = *(uint *)(local_a * 6 + 0x2128);
  if ((target_peak_to_peak_p2 <= uVar5) &&
   ((uVar5 != target_peak_to_peak_p2 || (target_peak_to_peak <= *(uint *)(local_a * 6 + 0x2126))))) break;
  local_a = local_a + 1; }
 iVar2 = *(int *)(local_a * 6 + 0x212a);
LAB_e000_6993:
 set_contrast_PMT(iVar2);
 return local_c;
/* ==== E69A3 E405:2953 step_contrast_wide */
int step_contrast_wide(uint param_1,uint param_2,int param_3,int param_4)
 
 local_a = 0;
 local_c = 0;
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
  if (param_2 < local_4) {
   local_c = -1;
   iVar2 = local_4 - param_3;
   goto LAB_e000_6acf; }
  local_c = local_c + 1;
  mean_peak_to_peak((uint *)(local_a * 6 + 0x2126),0x40,param_4,0x40,(undefined *)0x4e4);
  iVar2 = get_contrast();
  *(int *)(local_a * 6 + 0x212a) = iVar2 - param_3;
  if ((*(int *)(local_a * 6 + 0x2128) == 0) && (*(uint *)(local_a * 6 + 0x2126) < 8)) {
   *(u16 *)(local_a * 6 + 0x2126) = 0;
   *(u16 *)(local_a * 6 + 0x2128) = 0; }
  else {
   iVar2 = local_a * 6;
   iVar4 = 3;
   uVar3 = *(u16 *)(iVar2 + 0x2126);
   uVar5 = *(uint *)(iVar2 + 0x2128);
   do {
    uVar1 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar3 = (u16)(CONCAT12(uVar1 != 0,uVar3) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0);
   *(u16 *)(iVar2 + 0x2126) = uVar3;
   *(uint *)(iVar2 + 0x2128) = uVar5; }
  uVar5 = *(uint *)(local_a * 6 + 0x2128);
  if ((target_peak_to_peak_p2 <= uVar5) &&
   ((uVar5 != target_peak_to_peak_p2 || (target_peak_to_peak <= *(uint *)(local_a * 6 + 0x2126))))) break;
  local_a = local_a + 1; }
 iVar2 = *(int *)(local_a * 6 + 0x212a);
LAB_e000_6acf:
 set_contrast_PMT(iVar2);
 return local_c;
/* ==== E6ADF E405:2A8F brightness_search_BEI */
void brightness_search_BEI(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 uVar1 = bisect_brightness_BEI(0x200,0xf00,0x200);
 if ((char)uVar1 == '\x0f') {
  step_brightness_down_to_target(0x200,0xe00,0x10,0x200); }
 return;
/* ==== E6B30 E405:2AE0 gain_search */
undefined1 gain_search(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = step_BEI_gain_5(0x100,0xe00,0x40,0x200);
 if (iVar1 == -1) {
  iVar1 = step_BEI_gain_1_3(0x200,0xf80,0x40,0x200);
  if (iVar1 == -1) {
   return 0; }
  if (iVar1 == 1) {
   set_BEI_gain_relays(5);
   set_gain(0xdff); } }
 return 1;
/* ==== E6BCA E405:2B7A gain_search_long */
undefined1 gain_search_long(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = step_BEI_gain_5_long(0x100,0xe00,0x40,0x200);
 if (iVar1 == -1) {
  iVar1 = step_BEI_gain_1_3_long(0x200,0xf80,0x40,0x200);
  if (iVar1 == -1) {
   return 0; }
  if (iVar1 == 1) {
   set_BEI_gain_relays(5);
   set_gain(0xdff); } }
 return 1;
/* ==== E6C64 E405:2C14 gain_search_all */
void gain_search_all(void)
 
 cVar1 = gain_search();
 if (cVar1 == '\0') {
  cVar1 = gain_search_long();
  if (cVar1 == '\0') {
   set_gain(0x800); } }
 return;
/* ==== E6C8A E405:2C3A quick_contrast_DC */
void quick_contrast_DC(void)
 set_brightness(0x620);
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0);
 step_contrast_to_average(0x280,0xfff,8,0x100);
 return;
/* ==== E6CD5 E405:2C85 fine_brightness */
void fine_brightness(void)
 
 uVar1 = get_brightness();
 uVar2 = sub_min_0(uVar1,0x100);
 uVar1 = add_max_FFF(uVar1,0x100);
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 uVar3 = bisect_brightness(uVar2,uVar1,0x200);
 if ((char)uVar3 == '\x0f') {
  step_brightness(uVar2,uVar1,0x10,0x200); }
 return;
/* ==== E6D4F E405:2CFF fine_contrast */
void fine_contrast(void)
 
 local_a = 0;
 uVar1 = get_contrast();
 uVar2 = sub_min_0(uVar1,0x100);
 uVar1 = add_max_FFF(uVar1,0x100);
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar3 = step_contrast_to_peak(uVar2,uVar1,0x10,0x200);
 if (iVar3 == -1) {
  iVar3 = step_contrast_wide(uVar2,uVar1,0x10,0x200);
  if (iVar3 == -1) {
   local_a = quick_contrast_DC(); } }
 if (local_a == -1) {
  full_brightness(); }
 return;
/* ==== E6DEB E405:2D9B full_brightness */
void full_brightness(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 uVar1 = bisect_brightness(0,0xfff,0x200);
 if ((char)uVar1 == '\x0f') {
  step_brightness(0,0xfff,0x40,0x200); }
 return;
/* ==== E6E4F E405:2DFF full_contrast */
void full_contrast(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = step_contrast_to_peak(0x180,0xfff,0x40,0x200);
 if (iVar1 == -1) {
  step_contrast_wide(0x180,0xfff,0x40,0x200); }
 return;
/* ==== E6EB1 E405:2E61 set_flag_unused_b (no caller found) */
void set_flag_unused_b(undefined1 param_1)
 flag_unused_b = param_1;
 return;
/* ==== E6EC3 E405:2E73 clear_flag_unused_b (no caller found) */
void clear_flag_unused_b(void)
 flag_unused_b = 0;
 return;
/* ==== E6ED4 E405:2E84 get_flag_unused_b (no caller found) */
undefined1 get_flag_unused_b(void)
 return flag_unused_b;
/* ==== E6EE3 E405:2E93 acb_already_good */
undefined2 acb_already_good(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 delay_100(5);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 average_level((uint *)&acb_work_p18,0x40,0x200,(undefined *)0x560);
 if ((acb_work_p1A == 0) && (acb_work_p18 < 0x200)) {
  acb_work_p18 = 0;
  acb_work_p1A = 0; }
 else {
  iVar1 = 9;
  do {
   uVar2 = acb_work_p1A & 1;
   acb_work_p1A = acb_work_p1A >> 1;
   acb_work_p18 = (uint)(CONCAT12(uVar2 != 0,acb_work_p18) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_1000(1);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 mean_peak_to_peak((uint *)&acb_work_p1E,0x40,0x200,0x20,(undefined *)0x4e4);
 if ((acb_work_p20 == 0) && (acb_work_p1E < 0x10)) {
  acb_work_p1E = 0;
  acb_work_p20 = 0; }
 else {
  iVar1 = 4;
  do {
   uVar2 = acb_work_p20 & 1;
   acb_work_p20 = acb_work_p20 >> 1;
   acb_work_p1E = (uint)(CONCAT12(uVar2 != 0,acb_work_p1E) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 if ((target_average_p2 < acb_work_p1A) ||
  ((target_average_p2 == acb_work_p1A && (target_average <= acb_work_p18)))) {
  uVar2 = acb_work_p18 - target_average;
  iVar1 = (acb_work_p1A - target_average_p2) - (uint)(acb_work_p18 < target_average); }
 else {
  uVar2 = target_average - acb_work_p18;
  iVar1 = (target_average_p2 - acb_work_p1A) - (uint)(target_average < acb_work_p18); }
 if ((target_peak_to_peak_p2 < acb_work_p20) ||
  ((target_peak_to_peak_p2 == acb_work_p20 && (target_peak_to_peak <= acb_work_p1E)))) {
  uVar3 = acb_work_p1E - target_peak_to_peak;
  iVar4 = (acb_work_p20 - target_peak_to_peak_p2) - (uint)(acb_work_p1E < target_peak_to_peak); }
 else {
  uVar3 = target_peak_to_peak - acb_work_p1E;
  iVar4 = (target_peak_to_peak_p2 - acb_work_p20) - (uint)(target_peak_to_peak < acb_work_p1E); }
 if ((((iVar1 == 0) && (uVar2 < 0xb)) && (iVar4 == 0)) && (uVar3 < 8)) {
  return 1; }
 return 0;
/* ==== E70AB E405:305B acb_mode2 */
void acb_mode2(void)
 set_brightness_by_signal(0x800);
 gain_search_all();
 brightness_search_BEI();
 slow_scan_gain_relay();
 send_contrast_brightness();
 send_BEI_gain();
 return;
/* ==== E70D5 E405:3085 acb_mode1 */
void acb_mode1(void)
 set_brightness(0x800);
 delay_1000(1);
 full_contrast();
 full_brightness();
 fine_contrast();
 fine_brightness();
 send_contrast_brightness();
 return;
/* ==== E7109 E405:30B9 wait_load_current */
void wait_load_current(void)
 
 local_4 = 0x28;
 uVar1 = get_41();
 if (uVar1 == 1) {
  receive_message(0x4014a6);
  while ((local_4 != 0 && (load_message >> 8 != 0x62))) {
   receive_message(0x4014a6);
   delay_10(8);
   local_4 = local_4 + -1; } }
 return;
/* ==== E7160 E405:3110 acb_standard */
void acb_standard(void)
 
 wait_load_current();
 uVar1 = acb_already_good();
 if ((char)uVar1 == '\0') {
  set_brightness(0x680);
  delay_100(8);
  full_contrast();
  full_brightness(); }
 fine_contrast();
 fine_brightness();
 send_contrast_brightness();
 return;
/* ==== E71A0 E405:3150 auto_contrast_brightness */
void auto_contrast_brightness(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x3176)) {
  case 0xe71f4:
   acb_mode1();
   return;
  case 0xe71fd:
   acb_mode2();
   return;
  case 0xe7206:
   acb_mode3_4();
   return;
  case 0xe7210:
   acb_standard(); } }
 return;
/* ==== E722A E721:001A set_stig_Y */
void set_stig_Y(uint param_1)
 stig_Y = param_1;
 io_board_write(0xf0,0xc,',',param_1);
 return;
/* ==== E7256 E721:0046 set_stig_X */
void set_stig_X(uint param_1)
 stig_X = param_1;
 io_board_write(0xf0,0xd,',',param_1);
 return;
/* ==== E7282 E721:0072 set_OL_again_unused (no caller found) */
void near set_OL_again_unused(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3));
 fp_store_f_local(in_stack_0000ffec,in_stack_0000ffee);
 fp_to_int();
 get_kV_code();
 uVar1 = get_OL();
 set_OL(uVar1);
 return;
/* ==== E72D4 E721:00C4 send_stigmators */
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
/* ==== E7326 E721:0116 pick_best_stig */
void pick_best_stig(uint *param_1,undefined2 param_2,int param_3)
 
 local_6 = 0;
 local_4 = 0;
 for (local_8 = 0; local_8 < param_3; local_8 = local_8 + 1) {
  uVar1 = *(uint *)(local_8 * 8 + 0x3368);
  if ((local_4 <= uVar1) && ((uVar1 != local_4 || (local_6 < *(uint *)(local_8 * 8 + 0x3366))))) {
   local_6 = *(uint *)(local_8 * 8 + 0x3366);
   local_4 = *(uint *)(local_8 * 8 + 0x3368);
   local_a = *(uint *)(local_8 * 8 + 0x336a);
   local_c = *(uint *)(local_8 * 8 + 0x336c); } }
 set_stig_X(local_a);
 set_stig_Y(local_c);
 *param_1 = local_6;
 param_1[1] = local_4;
 param_1[2] = local_a;
 param_1[3] = local_c;
 return;
/* ==== E73DC E721:01CC stig_grid_with_arguments (no caller found) */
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
   *(int *)(local_4 * 4 + 0x2eb6) = iVar1;
   *(u16 *)(local_4 * 4 + 0x2eb8) = in_DX;
   in_DX = *(u16 *)(local_4 * 4 + 0x2eb8);
   *(u16 *)(local_4 * 8 + 0x3366) = *(u16 *)(local_4 * 4 + 0x2eb6);
   *(u16 *)(local_4 * 8 + 0x3368) = in_DX;
   *(uint *)(local_4 * 8 + 0x336a) = local_6;
   *(uint *)(local_4 * 8 + 0x336c) = local_8;
   local_4 = local_4 + 1; } }
 return local_4;
/* ==== E74D6 E721:02C6 stig_or_middle */
uint stig_or_middle(uint param_1)
 if ((0xfff < param_1) || (param_1 < 0x40)) {
  param_1 = 0x800; }
 return param_1;
/* ==== E74F8 E721:02E8 stig_grid */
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
   *(int *)(local_4 * 4 + 0x2eb6) = iVar1;
   *(u16 *)(local_4 * 4 + 0x2eb8) = in_DX;
   in_DX = *(u16 *)(local_4 * 4 + 0x2eb8);
   *(u16 *)(local_4 * 8 + 0x3366) = *(u16 *)(local_4 * 4 + 0x2eb6);
   *(u16 *)(local_4 * 8 + 0x3368) = in_DX;
   *(uint *)(local_4 * 8 + 0x336a) = local_6;
   *(uint *)(local_4 * 8 + 0x336c) = local_8;
   local_4 = local_4 + 1; } }
 return local_4;
/* ==== E75F6 E721:03E6 auto_stig_grid */
void auto_stig_grid(void)
 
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
 pick_best_stig(local_12,0x40,iVar1);
 return;
/* ==== E7688 E721:0478 set_flag_unused_c (no caller found) */
void set_flag_unused_c(undefined1 param_1)
 flag_unused_c = param_1;
 return;
/* ==== E769A E721:048A clear_flag_unused_c (no caller found) */
void clear_flag_unused_c(void)
 flag_unused_c = 0;
 return;
/* ==== E76AC E721:049C get_flag_unused_c (no caller found) */
undefined1 get_flag_unused_c(void)
 return flag_unused_c;
/* ==== E76BC E721:04AC auto_stig_plain */
void auto_stig_plain(void)
 auto_stig_grid();
 send_stigmators();
 return;
/* ==== E76D0 E721:04C0 auto_stig_SEI */
void auto_stig_SEI(void)
 
 local_5 = '\0';
 uVar1 = get_signal();
 if (uVar1 == 0) {
  local_5 = contrast_usable();
  if (local_5 == '\0') {
   quick_contrast_DC(); } }
 auto_stig_grid();
 if ((uVar1 == 0) && (local_5 == '\0')) {
  auto_contrast_brightness(); }
 send_stigmators();
 return;
/* ==== E7724 E721:0514 auto_stigmator */
void auto_stigmator(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x535)) {
  case 0xe7771:
   auto_stig_SEI();
   return;
  case 0xe777a:
   auto_stig_plain(); } }
 return;
/* ==== E7784 E778:0004 set_filament_and_wait */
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
/* ==== E7800 E778:0080 measure_average */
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
/* ==== E7866 E778:00E6 empty_E7866 (no caller found) */
undefined2 empty_E7866(void)
 
 return local_4;
/* ==== E7882 E778:0102 find_filament_saturation */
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
   *(u16 *)(iVar7 * 4 + 0x3dfc) =
     (int)(CONCAT12((uVar3 & 1) != 0,uVar4 + ((u16 *)&filament_curve)[iVar7 * 2]) >> 1);
   *(uint *)(iVar7 * 4 + 0x3dfe) = uVar3 >> 1; }
  uVar4 = filament_curve_p6 + filament_curve_pA + (uint)CARRY2(filament_curve_p4,filament_curve_p8);
  filament_smooth_p6 = uVar4 >> 1;
  filament_smooth_p4 = (u16)(CONCAT12((uVar4 & 1) != 0,filament_curve_p4 + filament_curve_p8) >> 1);
  uVar4 = filament_curve_pBE + filament_curve_pBA + (uint)CARRY2(filament_curve_pBC,filament_curve_pB8);
  gun_line_smooth_p2 = uVar4 >> 1;
  gun_line_smooth = (uint)(CONCAT12((uVar4 & 1) != 0,filament_curve_pBC + filament_curve_pB8) >> 1);
  COPYWORDS(0x2f);
  gun_reading = 0xffff;
  gun_reading_p2 = 0x7fff;
  COPYWORDS(0x2f);
   else {
    uVar4 = *(uint *)(iVar7 * 4 + 0x3dfc);
    iVar2 = uVar4 - gun_line_smooth;
    iVar5 = (*(int *)(iVar7 * 4 + 0x3dfe) - gun_line_smooth_p2) - (uint)(uVar4 < gun_line_smooth); }
   ((u16 *)&filament_differences)[iVar7 * 2] = iVar2;
   ((u16 *)&filament_differences_p2)[iVar7 * 2] = iVar5;
   uVar4 = *(uint *)(iVar7 * 4 + 0x3dfe);
   if ((gun_best_line_p2 <= uVar4) &&
    ((uVar4 != gun_best_line_p2 || (gun_best_line < *(uint *)(iVar7 * 4 + 0x3dfc))))) {
    gun_best_line = *(uint *)(iVar7 * 4 + 0x3dfc);
    gun_best_line_p2 = *(uint *)(iVar7 * 4 + 0x3dfe); }
   uVar4 = *(uint *)(iVar7 * 4 + 0x3dfe);
   if ((uVar4 <= gun_reading_p2) &&
    ((uVar4 != gun_reading_p2 || (*(uint *)(iVar7 * 4 + 0x3dfc) < gun_reading)))) {
    gun_reading = *(uint *)(iVar7 * 4 + 0x3dfc);
    gun_reading_p2 = *(uint *)(iVar7 * 4 + 0x3dfe); } }
  gun_best_grid = gun_best_line - gun_reading;
  gun_best_grid_p2 = (gun_best_line_p2 - gun_reading_p2) - (uint)(gun_best_line < gun_reading);
  fp_ulong_to_double_b();
  fp_mul_mem_d();
  fp_ulong_to_double_b();
  fp_add_d();
  uVar6 = fp_double_to_ulong();
  gun_best_grid_p2 = (uint)(uVar6 >> 0x10);
  gun_best_grid = (uint)uVar6;
  COPYWORDS(0x2f);
  filament_word = filament_word + iVar7 * 2;
  set_filament_and_wait(filament_word);
  wait_load_current(); }
 return;
/* ==== E7BCE E778:044E find_filament_old_a (no caller found) */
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
   *(u16 *)(local_4 * 4 + 0x3dfc) =
     (int)(CONCAT12((uVar2 & 1) != 0,uVar3 + ((u16 *)&filament_curve)[local_4 * 2]) >> 1
        );
   *(uint *)(local_4 * 4 + 0x3dfe) = uVar2 >> 1; }
  uVar3 = filament_curve_p6 + filament_curve_pA + (uint)CARRY2(filament_curve_p4,filament_curve_p8);
  filament_smooth_p6 = uVar3 >> 1;
  filament_smooth_p4 = (u16)(CONCAT12((uVar3 & 1) != 0,filament_curve_p4 + filament_curve_p8) >> 1);
  uVar3 = filament_curve_pBE + filament_curve_pBA + (uint)CARRY2(filament_curve_pBC,filament_curve_pB8);
  gun_line_smooth_p2 = uVar3 >> 1;
  gun_line_smooth = (uint)(CONCAT12((uVar3 & 1) != 0,filament_curve_pBC + filament_curve_pB8) >> 1);
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   *(uint *)(local_4 * 4 + 0x3dfc) = *(uint *)(local_4 * 4 + 0x3dfc) & 0xff00;
   *(u16 *)(local_4 * 4 + 0x3dfe) = 0; }
  gun_reading = 0xffff;
  gun_reading_p2 = 0x7fff;
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
   if ((uVar3 < gun_line_smooth_p2) ||
    ((uVar3 == gun_line_smooth_p2 && (*(uint *)(local_4 * 4 + 0x3dfc) <= gun_line_smooth)))) {
    puVar1 = (uint *)(local_4 * 4 + 0x3dfc);
    gun_best_grid = gun_line_smooth - *puVar1;
    iVar4 = (gun_line_smooth_p2 - *(int *)(local_4 * 4 + 0x3dfe)) - (uint)(gun_line_smooth < *puVar1); }
   else {
    uVar3 = *(uint *)(local_4 * 4 + 0x3dfc);
    gun_best_grid = uVar3 - gun_line_smooth;
    iVar4 = (*(int *)(local_4 * 4 + 0x3dfe) - gun_line_smooth_p2) - (uint)(uVar3 < gun_line_smooth); }
   gun_best_grid_p2 = iVar4;
   ((u16 *)&filament_differences)[local_4 * 2] = gun_best_grid;
   ((u16 *)&filament_differences_p2)[local_4 * 2] = iVar4;
   uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
   if ((gun_best_line_p2 <= uVar3) &&
    ((uVar3 != gun_best_line_p2 || (gun_best_line < *(uint *)(local_4 * 4 + 0x3dfc))))) {
    gun_best_line = *(uint *)(local_4 * 4 + 0x3dfc);
    gun_best_line_p2 = *(uint *)(local_4 * 4 + 0x3dfe); }
   uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
   if ((uVar3 <= gun_reading_p2) &&
    ((uVar3 != gun_reading_p2 || (*(uint *)(local_4 * 4 + 0x3dfc) < gun_reading)))) {
    gun_reading = *(uint *)(local_4 * 4 + 0x3dfc);
    gun_reading_p2 = *(uint *)(local_4 * 4 + 0x3dfe); } }
  for (local_4 = 0x2d; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
   if (((uint)((u16 *)&filament_smooth_p6)[local_4 * 2] <= uVar3) &&
    ((((u16 *)&filament_smooth_p6)[local_4 * 2] != uVar3 ||
     (*(uint *)(local_4 * 4 + 0x3e00) < *(uint *)(local_4 * 4 + 0x3dfc))))) {
    uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
    if ((uVar3 <= (uint)((u16 *)&filament_differences_pBE)[local_4 * 2]) &&
     ((uVar3 != ((u16 *)&filament_differences_pBE)[local_4 * 2] ||
      (*(uint *)(local_4 * 4 + 0x3dfc) < (uint)((u16 *)&filament_differences_pBC)[local_4 * 2]))))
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
/* ==== E7F6E E778:07EE find_filament_old_b (no caller found) */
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
   *(u16 *)(local_8 * 4 + 0x3dfc) =
     (int)(CONCAT12((uVar3 & 1) != 0,uVar2 + ((u16 *)&filament_curve)[local_8 * 2]) >> 1
        );
   *(uint *)(local_8 * 4 + 0x3dfe) = uVar3 >> 1; }
  filament_smooth_p4 = filament_curve_p4;
  filament_smooth_p6 = filament_curve_p6;
  gun_line_smooth = filament_curve_pBC;
  gun_line_smooth_p2 = filament_curve_pBE;
  gun_reading = 0xffff;
  gun_reading_p2 = 0x7fff;
  for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
   uVar2 = *(uint *)(local_8 * 4 + 0x3dfe);
   if (((uint)((u16 *)&filament_differences_pBE)[local_8 * 2] < uVar2) ||
    ((uVar2 == ((u16 *)&filament_differences_pBE)[local_8 * 2] &&
     ((uint)((u16 *)&filament_differences_pBC)[local_8 * 2] <= *(uint *)(local_8 * 4 + 0x3dfc)))))
   {
    uVar2 = *(uint *)(local_8 * 4 + 0x3dfc);
    gun_best_grid = uVar2 - ((u16 *)&filament_differences_pBC)[local_8 * 2];
    iVar4 = (*(int *)(local_8 * 4 + 0x3dfe) - ((u16 *)&filament_differences_pBE)[local_8 * 2]) -
        (uint)(uVar2 < (uint)((u16 *)&filament_differences_pBC)[local_8 * 2]); }
   else {
    puVar1 = (uint *)(local_8 * 4 + 0x3dfc);
    gun_best_grid = ((u16 *)&filament_differences_pBC)[local_8 * 2] - *puVar1;
    iVar4 = (((u16 *)&filament_differences_pBE)[local_8 * 2] - *(int *)(local_8 * 4 + 0x3dfe)) -
        (uint)((uint)((u16 *)&filament_differences_pBC)[local_8 * 2] < *puVar1); }
   gun_best_grid_p2 = iVar4;
   ((u16 *)&filament_differences)[local_8 * 2] = gun_best_grid;
   ((u16 *)&filament_differences_p2)[local_8 * 2] = iVar4;
   uVar2 = *(uint *)(local_8 * 4 + 0x3dfe);
   if ((gun_best_line_p2 <= uVar2) &&
    ((uVar2 != gun_best_line_p2 || (gun_best_line < *(uint *)(local_8 * 4 + 0x3dfc))))) {
    gun_best_line = *(uint *)(local_8 * 4 + 0x3dfc);
    gun_best_line_p2 = *(uint *)(local_8 * 4 + 0x3dfe); }
   uVar2 = *(uint *)(local_8 * 4 + 0x3dfe);
   if ((uVar2 <= gun_reading_p2) &&
    ((uVar2 != gun_reading_p2 || (*(uint *)(local_8 * 4 + 0x3dfc) < gun_reading)))) {
    gun_reading = *(uint *)(local_8 * 4 + 0x3dfc);
    gun_reading_p2 = *(uint *)(local_8 * 4 + 0x3dfe); } }
  bVar5 = gun_best_line < gun_reading;
  gun_best_line = gun_best_line - gun_reading;
  gun_best_line_p2 = (gun_best_line_p2 - gun_reading_p2) - (uint)bVar5;
  if ((gun_best_line_p2 == 0) && (gun_best_line < 0x1001)) {
   for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
    *(uint *)(local_8 * 4 + 0x3dfc) = *(uint *)(local_8 * 4 + 0x3dfc) & 0xff00;
    *(u16 *)(local_8 * 4 + 0x3dfe) = 0; } }
  else {
   for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
    *(uint *)(local_8 * 4 + 0x3dfc) = *(uint *)(local_8 * 4 + 0x3dfc) & 0xf000;
    *(u16 *)(local_8 * 4 + 0x3dfe) = 0; } }
  for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
   if ((((u16 *)&filament_differences_pBE)[local_8 * 2] != *(int *)(local_8 * 4 + 0x3dfe)) ||
    (((u16 *)&filament_differences_pBC)[local_8 * 2] != *(int *)(local_8 * 4 + 0x3dfc))) break; }
  set_filament_and_wait(local_4 + local_8 * 2); }
 return;
/* ==== E82A4 E778:0B24 gun_tilt_set_X */
void gun_tilt_set_X(int param_1,int param_2,int param_3)
 gun_best_line = 0xffff;
 gun_best_line_p2 = 0x7fff;
 for (; param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x31,'\0',param_3);
  param_3 = param_3 + param_2; }
 return;
/* ==== E82E2 E778:0B62 gun_tilt_row */
void gun_tilt_row(int param_1,int param_2,int param_3)
 
 gun_best_grid = 0xffff;
 gun_best_grid_p2 = 0x7fff;
 for (; param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x35,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&gun_reading,0x40);
  uVar1 = gun_reading_p2;
  uVar2 = (uint)tilt_index_first;
  *(u16 *)(uVar2 * 4 + 0x42bc) = gun_reading;
  *(u16 *)(uVar2 * 4 + 0x42be) = uVar1;
  tilt_index_first = tilt_index_first + 1;
  param_3 = param_3 + param_2; }
 return;
/* ==== E8356 E778:0BD6 gun_tilt_pass1 */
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
   uVar1 = *(uint *)(local_8 * 4 + 0x42be);
   if ((uVar1 <= gun_best_grid_p2) &&
    ((uVar1 != gun_best_grid_p2 || (*(uint *)(local_8 * 4 + 0x42bc) < gun_best_grid)))) {
    gun_best_grid = *(uint *)(local_8 * 4 + 0x42bc);
    gun_best_grid_p2 = *(uint *)(local_8 * 4 + 0x42be);
    tilt_index_first = (byte)local_8; } }
  result_tilt_X = tilt_index_first & 0xf0;
  result_tilt_Y = tilt_index_first * '\x10';
  io_board_write(0xf0,0x31,'\0',(uint)result_tilt_X);
  io_board_write(0xf0,0x35,'\0',(uint)result_tilt_Y); }
 return;
/* ==== E8462 E778:0CE2 gun_tilt_pass2 */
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
   uVar1 = *(uint *)(local_a * 4 + 0x42be);
   if ((uVar1 <= gun_best_grid_p2) &&
    ((uVar1 != gun_best_grid_p2 || (*(uint *)(local_a * 4 + 0x42bc) < gun_best_grid)))) {
    gun_best_grid = *(uint *)(local_a * 4 + 0x42bc);
    gun_best_grid_p2 = *(uint *)(local_a * 4 + 0x42be);
    tilt_index_first = (byte)local_a; } }
  result_tilt_X = result_tilt_X + (tilt_index_first & 0xf8);
  result_tilt_Y = result_tilt_Y + (tilt_index_first + (tilt_index_first >> 3) * -8) * '\b';
  io_board_write(0xf0,0x31,'\0',(uint)result_tilt_X);
  io_board_write(0xf0,0x35,'\0',(uint)result_tilt_Y); }
 return;
/* ==== E85B6 E778:0E36 gun_tilt_pass3 */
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
   uVar1 = *(uint *)(local_a * 4 + 0x42be);
   if ((uVar1 <= gun_best_grid_p2) &&
    ((uVar1 != gun_best_grid_p2 || (*(uint *)(local_a * 4 + 0x42bc) < gun_best_grid)))) {
    gun_best_grid = *(uint *)(local_a * 4 + 0x42bc);
    gun_best_grid_p2 = *(uint *)(local_a * 4 + 0x42be);
    tilt_index_first = (byte)local_a; }
   uVar1 = *(uint *)(local_a * 4 + 0x42be);
   if ((uVar1 <= gun_best_grid_p2) &&
    ((uVar1 != gun_best_grid_p2 || (*(uint *)(local_a * 4 + 0x42bc) <= gun_best_grid)))) {
    tilt_index_last = (byte)local_a; } }
  uVar1 = ((uint)tilt_index_first + (uint)tilt_index_last) / 2;
  tilt_index_first = (byte)uVar1;
  result_tilt_X = result_tilt_X + (char)(uVar1 >> 3) * '\x02';
  result_tilt_Y = result_tilt_Y + (tilt_index_first + (tilt_index_first >> 3) * -8) * '\x02';
  io_board_write(0xf0,0x31,'\0',(uint)result_tilt_X);
  io_board_write(0xf0,0x35,'\0',(uint)result_tilt_Y); }
 return;
/* ==== E873C E778:0FBC gun_line_tilt_X */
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
  *(u16 *)(param_1 * 4 + 0x3c7c) = gun_reading;
  *(u16 *)(param_1 * 4 + 0x3c7e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar3 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&filament_curve_pBE)[param_1 * 2] +
      ((u16 *)&gun_line_curve_p6)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&filament_curve_pBC)[param_1 * 2],
            ((u16 *)&gun_line_curve_p4)[param_1 * 2]);
  uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&filament_curve_pBC)[param_1 * 2] +
              ((u16 *)&gun_line_curve_p4)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c7c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c7e) + (uint)CARRY2(uVar5,*puVar1);
  ((u16 *)&gun_line_smooth_p4)[param_1 * 2] =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar5 + *puVar1) >> 1);
  ((u16 *)&gun_line_smooth_p6)[param_1 * 2] = uVar6 >> 1;
  iVar3 = param_1; }
 gun_line_smooth_p8 = gun_line_curve_p4;
 gun_line_smooth_pA = gun_line_curve_p6;
 uVar2 = *(u16 *)(iVar4 * 4 + 0x3c7e);
 ((u16 *)&gun_line_smooth_p4)[iVar4 * 2] = *(u16 *)(iVar4 * 4 + 0x3c7c);
 ((u16 *)&gun_line_smooth_p6)[iVar4 * 2] = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if (((uint)((u16 *)&gun_line_smooth_p6)[local_4 * 2] <= gun_best_line_p2) &&
   ((((u16 *)&gun_line_smooth_p6)[local_4 * 2] != gun_best_line_p2 ||
    ((uint)((u16 *)&gun_line_smooth_p4)[local_4 * 2] < gun_best_line)))) {
   gun_best_line = ((u16 *)&gun_line_smooth_p4)[local_4 * 2];
   gun_best_line_p2 = ((u16 *)&gun_line_smooth_p6)[local_4 * 2];
   result_tilt_X = (byte)local_6; }
  if (((uint)((u16 *)&gun_line_smooth_p6)[local_4 * 2] <= gun_best_line_p2) &&
   ((((u16 *)&gun_line_smooth_p6)[local_4 * 2] != gun_best_line_p2 ||
    ((uint)((u16 *)&gun_line_smooth_p4)[local_4 * 2] <= gun_best_line)))) {
   tilt_X_last_minimum = (byte)local_6; }
  local_6 = local_6 + param_2; }
 uVar5 = ((uint)result_tilt_X + (uint)tilt_X_last_minimum) / 2;
 result_tilt_X = (byte)uVar5;
 io_board_write(0xf0,0x31,'\0',uVar5);
 return;
/* ==== E88F4 E778:1174 gun_line_tilt_Y */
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
  *(u16 *)(param_1 * 4 + 0x3c7c) = gun_reading;
  *(u16 *)(param_1 * 4 + 0x3c7e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar3 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&filament_curve_pBE)[param_1 * 2] +
      ((u16 *)&gun_line_curve_p6)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&filament_curve_pBC)[param_1 * 2],
            ((u16 *)&gun_line_curve_p4)[param_1 * 2]);
  uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&filament_curve_pBC)[param_1 * 2] +
              ((u16 *)&gun_line_curve_p4)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c7c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c7e) + (uint)CARRY2(uVar5,*puVar1);
  ((u16 *)&gun_line_smooth_p4)[param_1 * 2] =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar5 + *puVar1) >> 1);
  ((u16 *)&gun_line_smooth_p6)[param_1 * 2] = uVar6 >> 1;
  iVar3 = param_1; }
 gun_line_smooth_p8 = gun_line_curve_p4;
 gun_line_smooth_pA = gun_line_curve_p6;
 uVar2 = *(u16 *)(iVar4 * 4 + 0x3c7e);
 ((u16 *)&gun_line_smooth_p4)[iVar4 * 2] = *(u16 *)(iVar4 * 4 + 0x3c7c);
 ((u16 *)&gun_line_smooth_p6)[iVar4 * 2] = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if (((uint)((u16 *)&gun_line_smooth_p6)[local_4 * 2] <= gun_best_line_p2) &&
   ((((u16 *)&gun_line_smooth_p6)[local_4 * 2] != gun_best_line_p2 ||
    ((uint)((u16 *)&gun_line_smooth_p4)[local_4 * 2] < gun_best_line)))) {
   gun_best_line = ((u16 *)&gun_line_smooth_p4)[local_4 * 2];
   gun_best_line_p2 = ((u16 *)&gun_line_smooth_p6)[local_4 * 2];
   result_tilt_Y = (byte)local_6; }
  if (((uint)((u16 *)&gun_line_smooth_p6)[local_4 * 2] <= gun_best_line_p2) &&
   ((((u16 *)&gun_line_smooth_p6)[local_4 * 2] != gun_best_line_p2 ||
    ((uint)((u16 *)&gun_line_smooth_p4)[local_4 * 2] <= gun_best_line)))) {
   tilt_Y_last_minimum = (byte)local_6; }
  local_6 = local_6 + param_2; }
 uVar5 = ((uint)result_tilt_Y + (uint)tilt_Y_last_minimum) / 2;
 result_tilt_Y = (byte)uVar5;
 io_board_write(0xf0,0x35,'\0',uVar5);
 return;
/* ==== E8AAC E778:132C gun_tilt_search */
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
/* ==== E8BC4 E778:1444 gun_line_shift_X */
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
  *(u16 *)(param_1 * 4 + 0x3c7c) = gun_reading;
  *(u16 *)(param_1 * 4 + 0x3c7e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar4 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&filament_curve_pBE)[param_1 * 2] +
      ((u16 *)&gun_line_curve_p6)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&filament_curve_pBC)[param_1 * 2],
            ((u16 *)&gun_line_curve_p4)[param_1 * 2]);
  uVar3 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&filament_curve_pBC)[param_1 * 2] +
              ((u16 *)&gun_line_curve_p4)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c7c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c7e) + (uint)CARRY2(uVar3,*puVar1);
  ((u16 *)&gun_line_smooth_p4)[param_1 * 2] =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar3 + *puVar1) >> 1);
  ((u16 *)&gun_line_smooth_p6)[param_1 * 2] = uVar6 >> 1;
  iVar4 = param_1; }
 gun_line_smooth_p8 = gun_line_curve_p4;
 gun_line_smooth_pA = gun_line_curve_p6;
 uVar2 = *(u16 *)(iVar5 * 4 + 0x3c7e);
 ((u16 *)&gun_line_smooth_p4)[iVar5 * 2] = *(u16 *)(iVar5 * 4 + 0x3c7c);
 ((u16 *)&gun_line_smooth_p6)[iVar5 * 2] = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if (((uint)((u16 *)&gun_line_smooth_p6)[local_4 * 2] <= gun_best_line_p2) &&
   ((((u16 *)&gun_line_smooth_p6)[local_4 * 2] != gun_best_line_p2 ||
    ((uint)((u16 *)&gun_line_smooth_p4)[local_4 * 2] < gun_best_line)))) {
   gun_best_line = ((u16 *)&gun_line_smooth_p4)[local_4 * 2];
   gun_best_line_p2 = ((u16 *)&gun_line_smooth_p6)[local_4 * 2];
   result_shift_X = (byte)local_6; }
  if (((uint)((u16 *)&gun_line_smooth_p6)[local_4 * 2] <= gun_best_line_p2) &&
   ((((u16 *)&gun_line_smooth_p6)[local_4 * 2] != gun_best_line_p2 ||
    ((uint)((u16 *)&gun_line_smooth_p4)[local_4 * 2] <= gun_best_line)))) {
   shift_X_last_minimum = (byte)local_6; }
  local_6 = local_6 + param_2; }
 result_shift_X = (char)(((uint)result_shift_X + (uint)shift_X_last_minimum) / 2);
 return;
/* ==== E8D42 E778:15C2 gun_line_shift_Y */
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
  *(u16 *)(param_1 * 4 + 0x3c7c) = gun_reading;
  *(u16 *)(param_1 * 4 + 0x3c7e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar4 + -1, param_1 != 1) {
  uVar6 = ((u16 *)&filament_curve_pBE)[param_1 * 2] +
      ((u16 *)&gun_line_curve_p6)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&filament_curve_pBC)[param_1 * 2],
            ((u16 *)&gun_line_curve_p4)[param_1 * 2]);
  uVar3 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&filament_curve_pBC)[param_1 * 2] +
              ((u16 *)&gun_line_curve_p4)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c7c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c7e) + (uint)CARRY2(uVar3,*puVar1);
  ((u16 *)&gun_line_smooth_p4)[param_1 * 2] =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar3 + *puVar1) >> 1);
  ((u16 *)&gun_line_smooth_p6)[param_1 * 2] = uVar6 >> 1;
  iVar4 = param_1; }
 gun_line_smooth_p8 = gun_line_curve_p4;
 gun_line_smooth_pA = gun_line_curve_p6;
 uVar2 = *(u16 *)(iVar5 * 4 + 0x3c7e);
 ((u16 *)&gun_line_smooth_p4)[iVar5 * 2] = *(u16 *)(iVar5 * 4 + 0x3c7c);
 ((u16 *)&gun_line_smooth_p6)[iVar5 * 2] = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if (((uint)((u16 *)&gun_line_smooth_p6)[local_4 * 2] <= gun_best_grid_p2) &&
   ((((u16 *)&gun_line_smooth_p6)[local_4 * 2] != gun_best_grid_p2 ||
    ((uint)((u16 *)&gun_line_smooth_p4)[local_4 * 2] < gun_best_grid)))) {
   gun_best_grid = ((u16 *)&gun_line_smooth_p4)[local_4 * 2];
   gun_best_grid_p2 = ((u16 *)&gun_line_smooth_p6)[local_4 * 2];
   result_shift_Y = (byte)local_6; }
  if (((uint)((u16 *)&gun_line_smooth_p6)[local_4 * 2] <= gun_best_grid_p2) &&
   ((((u16 *)&gun_line_smooth_p6)[local_4 * 2] != gun_best_grid_p2 ||
    ((uint)((u16 *)&gun_line_smooth_p4)[local_4 * 2] <= gun_best_grid)))) {
   shift_Y_last_minimum = (byte)local_6; }
  local_6 = local_6 + param_2; }
 result_shift_Y = (char)(((uint)result_shift_Y + (uint)shift_Y_last_minimum) / 2);
 return;
/* ==== E8EC0 E778:1740 gun_shift_search */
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
/* ==== E9030 E778:18B0 agun_release_bus */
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
/* ==== E9096 E778:1916 agun_request_bus */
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
/* ==== E90FC E778:197C agun_set_kV_and_wait */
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
/* ==== E916C E778:19EC auto_filament */
void auto_filament(void)
 
 uVar1 = get_CL();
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
 set_filament_and_wait(filament_word);
 set_CL(uVar1);
 auto_contrast_brightness();
 return;
/* ==== E91FE E778:1A7E auto_gun_full */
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
 if (uVar8 != 0) {
  agun_release_bus();
  agun_set_kV_and_wait(0);
  if (gun_message != stop_word) {
   agun_request_bus(); } }
 if (gun_message != stop_word) {
  if (uVar8 < 0x10) {
   iVar9 = 10; }
  else {
   iVar9 = 0x14; }
  delay_1000(iVar9);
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
   quick_contrast_DC();
   gun_tilt_search();
   if (gun_message != stop_word) {
    set_CL(0x65);
    delay_100(0x14);
    quick_contrast_DC();
    gun_shift_search();
    delay_1000(2);
    quick_contrast_DC();
    find_filament_saturation(); } } }
 if (uVar8 != 0) {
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
/* ==== E95F8 E778:1E78 auto_gun */
void auto_gun(void)
 
 iVar1 = get_kV_change_mode();
 if (iVar1 == 1) {
  auto_filament();
  return; }
 auto_gun_full();
 return;
/* ==== E9628 E962:0008 now_80_kV */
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
/* ==== E9662 E962:0042 now_81_filament */
void now_81_filament(undefined1 param_1)
 val_81_filament = param_1;
 return;
/* ==== E9674 E962:0054 now_82_bias_coarse */
void now_82_bias_coarse(undefined1 param_1)
 val_82_bias_coarse = param_1;
 return;
/* ==== E9686 E962:0066 now_83_bias_fine */
void now_83_bias_fine(undefined1 param_1)
 val_83_bias_fine = param_1;
 return;
/* ==== E9698 E962:0078 now_84_tilt_X */
void now_84_tilt_X(undefined1 param_1)
 val_84_tilt_X = param_1;
 return;
/* ==== E96AA E962:008A now_85_shift_X */
void now_85_shift_X(undefined1 param_1)
 val_85_shift_X = param_1;
 return;
/* ==== E96BC E962:009C now_86_tilt_Y */
void now_86_tilt_Y(undefined1 param_1)
 val_86_tilt_Y = param_1;
 return;
/* ==== E96CE E962:00AE now_87_shift_Y */
void now_87_shift_Y(undefined1 param_1)
 val_87_shift_Y = param_1;
 return;
/* ==== E96E0 E962:00C0 now_88_CL */
void now_88_CL(undefined2 param_1,undefined2 param_2)
 CL = param_2;
 return;
/* ==== E96F2 E962:00D2 now_89_OL */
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
/* ==== E973A E962:011A now_8A_stig_X */
void now_8A_stig_X(undefined2 param_1,undefined2 param_2)
 stig_X = param_2;
 return;
/* ==== E974C E962:012C now_8B_stig_Y */
void now_8B_stig_Y(undefined2 param_1,undefined2 param_2)
 stig_Y = param_2;
 return;
/* ==== E975E E962:013E now_8C_dyn_focus_amount */
void now_8C_dyn_focus_amount(undefined1 param_1)
 dynamic_focus = param_1;
 return;
/* ==== E9770 E962:0150 now_8D_magnification */
void now_8D_magnification(undefined1 param_1)
 magnification = param_1;
 return;
/* ==== E9782 E962:0162 now_8E_image_shift_X */
void now_8E_image_shift_X(undefined1 param_1)
 val_8E = param_1;
 return;
/* ==== E9794 E962:0174 now_8F_image_shift_Y */
void now_8F_image_shift_Y(undefined1 param_1)
 val_8F = param_1;
 return;
/* ==== E97A6 E962:0186 now_90_AFC */
void now_90_AFC(undefined2 param_1,undefined2 param_2)
 AFC = param_2;
 return;
/* ==== E97B8 E962:0198 now_91_AFC_align_X */
void now_91_AFC_align_X(undefined1 param_1)
 val_91_AFC_align_X = param_1;
 return;
/* ==== E97CA E962:01AA now_92_AFC_align_Y */
void now_92_AFC_align_Y(undefined1 param_1)
 val_92_AFC_align_Y = param_1;
 return;
/* ==== E97DC E962:01BC now_93_none */
undefined2 now_93_none(void)
 return 0x40;
/* ==== E97E8 E962:01C8 now_94_scan_rotation */
void now_94_scan_rotation(undefined2 param_1,undefined2 param_2)
 scan_rotation_deg = param_2;
 return;
/* ==== E97FA E962:01DA now_95_contrast */
void now_95_contrast(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x200)) {
  case 0xe984e:
   contrast_TOPO = param_2;
   return;
  case 0xe9859:
   contrast_COMPO = param_2;
   return;
  case 0xe9864:
   contrast_SHADOW = param_2;
   return;
  case 0xe986f:
   contrast_other = param_2;
   return; } }
 contrast = param_2;
 return;
/* ==== E9886 E962:0266 now_96_brightness */
void now_96_brightness(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x28c)) {
  case 0xe98da:
   brightness_TOPO = param_2;
   return;
  case 0xe98e5:
   brightness_COMPO = param_2;
   return;
  case 0xe98f0:
   brightness_SHADOW = param_2;
   return;
  case 0xe98fb:
   brightness_other = param_2;
   return; } }
 brightness = param_2;
 return;
/* ==== E9912 E962:02F2 now_97_shadow_contrast */
void now_97_shadow_contrast(undefined2 param_1,undefined2 param_2)
 shadow_contrast = param_2;
 return;
/* ==== E9924 E962:0304 now_98_COMPO_brightness */
void now_98_COMPO_brightness(undefined2 param_1,undefined2 param_2)
 COMPO_brightness_now = param_2;
 return;
/* ==== E9936 E962:0316 now_99_area_X */
undefined2 now_99_area_X(void)
 return 0x40;
/* ==== E9942 E962:0322 now_9A_area_Y */
undefined2 now_9A_area_Y(void)
 return 0x40;
/* ==== E994E E962:032E now_9B_none */
undefined2 now_9B_none(void)
 return 0x40;
/* ==== E995A E962:033A now_9C_none */
undefined2 now_9C_none(void)
 return 0x40;
/* ==== E9966 E962:0346 now_9D_none */
undefined2 now_9D_none(void)
 return 0x40;
/* ==== E9972 E962:0352 now_9E_none */
undefined2 now_9E_none(void)
 return 0x40;
/* ==== E997E E962:035E now_9F_none */
undefined2 now_9F_none(void)
 return 0x40;
/* ==== E998A E962:036A get_kV_code */
undefined1 get_kV_code(void)
 return kV_index;
/* ==== E999C E962:037C get_now_81_filament */
undefined1 get_now_81_filament(void)
 return val_81_filament;
/* ==== E99AE E962:038E get_now_82_bias_coarse */
undefined1 get_now_82_bias_coarse(void)
 return val_82_bias_coarse;
/* ==== E99C0 E962:03A0 get_now_83_bias_fine */
undefined1 get_now_83_bias_fine(void)
 return val_83_bias_fine;
/* ==== E99D2 E962:03B2 get_now_84_tilt_X */
undefined1 get_now_84_tilt_X(void)
 return val_84_tilt_X;
/* ==== E99E4 E962:03C4 get_now_85_shift_X */
undefined1 get_now_85_shift_X(void)
 return val_85_shift_X;
/* ==== E99F6 E962:03D6 get_now_86_tilt_Y */
undefined1 get_now_86_tilt_Y(void)
 return val_86_tilt_Y;
/* ==== E9A08 E962:03E8 get_now_87_shift_Y */
undefined1 get_now_87_shift_Y(void)
 return val_87_shift_Y;
/* ==== E9A1A E962:03FA get_CL */
undefined2 get_CL(void)
 return CL;
/* ==== E9A2A E962:040A get_OL */
undefined2 get_OL(void)
 return OL;
/* ==== E9A3A E962:041A get_stig_X */
undefined2 get_stig_X(void)
 return stig_X;
/* ==== E9A4A E962:042A get_OL_fine */
undefined2 get_OL_fine(void)
 return OL_fine;
/* ==== E9A5A E962:043A get_stig_Y */
undefined2 get_stig_Y(void)
 return stig_Y;
/* ==== E9A6A E962:044A get_dynamic_focus */
undefined1 get_dynamic_focus(void)
 return dynamic_focus;
/* ==== E9A7C E962:045C get_magnification */
undefined1 get_magnification(void)
 return magnification;
/* ==== E9A8E E962:046E get_now_8E_image_shift_X */
undefined1 get_now_8E_image_shift_X(void)
 return val_8E;
/* ==== E9AA0 E962:0480 get_now_8F_image_shift_Y */
undefined1 get_now_8F_image_shift_Y(void)
 return val_8F;
/* ==== E9AB2 E962:0492 get_AFC */
undefined2 get_AFC(void)
 return AFC;
/* ==== E9AC2 E962:04A2 get_now_91_AFC_align_X */
undefined1 get_now_91_AFC_align_X(void)
 return val_91_AFC_align_X;
/* ==== E9AD4 E962:04B4 get_now_92_AFC_align_Y */
undefined1 get_now_92_AFC_align_Y(void)
 return val_92_AFC_align_Y;
/* ==== E9AE6 E962:04C6 empty_E9AE6 */
undefined2 empty_E9AE6(void)
 return 0;
/* ==== E9AF4 E962:04D4 get_scan_rotation_deg (no caller found) */
undefined2 get_scan_rotation_deg(void)
 return scan_rotation_deg;
/* ==== E9B04 E962:04E4 get_contrast */
undefined2 get_contrast(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x50a)) {
  case 0xe9b58:
   return contrast_TOPO;
  case 0xe9b60:
   return contrast_COMPO;
  case 0xe9b68:
   return contrast_SHADOW;
  case 0xe9b70:
   return contrast_other; } }
 return contrast;
/* ==== E9B80 E962:0560 get_brightness */
undefined2 get_brightness(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x586)) {
  case 0xe9bd4:
   return brightness_TOPO;
  case 0xe9bdc:
   return brightness_COMPO;
  case 0xe9be4:
   return brightness_SHADOW;
  case 0xe9bec:
   return brightness_other; } }
 return brightness;
/* ==== E9BFC E962:05DC get_now_97_shadow_contrast */
undefined2 get_now_97_shadow_contrast(void)
 return shadow_contrast;
/* ==== E9C0C E962:05EC get_now_98_COMPO_brightness */
undefined2 get_now_98_COMPO_brightness(void)
 return COMPO_brightness_now;
/* ==== E9C1C E962:05FC empty_E9C1C */
undefined2 empty_E9C1C(void)
 return 1;
/* ==== E9C2C E962:060C empty_E9C2C */
undefined2 empty_E9C2C(void)
 return 1;
/* ==== E9C3C E962:061C empty_E9C3C */
undefined2 empty_E9C3C(void)
 return 1;
/* ==== E9C4C E962:062C empty_E9C4C */
undefined2 empty_E9C4C(void)
 return 1;
/* ==== E9C5C E962:063C empty_E9C5C */
undefined2 empty_E9C5C(void)
 return 1;
/* ==== E9C6C E962:064C empty_E9C6C */
undefined2 empty_E9C6C(void)
 return 1;
/* ==== E9C7C E962:065C empty_E9C7C */
undefined2 empty_E9C7C(void)
 return 1;
/* ==== E9C8C E9C8:000C select_zsensor_input */
undefined2 select_zsensor_input(void)
 out(4,2);
 return 2;
/* ==== E9C9E E9C8:001E set_zsensor_adc_dacs */
void set_zsensor_adc_dacs(void)
 
 uVar1 = get_zsensor_gain();
 out(0x10,uVar1);
 uVar1 = get_zsensor_offset();
 out(0x12,uVar1);
 return;
/* ==== E9CC8 E9C8:0048 sample_zsensor */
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
/* ==== E9DBA E9C8:013A working_distance_mm */
void working_distance_mm(undefined2 *param_1)
 
 uVar1 = get_rx_78_stage_type();
 cVar5 = SBORROW2(uVar1,1);
 cVar4 = (int)(uVar1 - 1) < 0;
 bVar3 = uVar1 == 1;
 if (bVar3) {
LAB_e000_9de4:
  iVar6 = 0;
  uVar1 = 0x41a0; }
 else {
  cVar5 = SBORROW2(uVar1,2);
  cVar4 = (int)(uVar1 - 2) < 0;
  bVar3 = true;
  if (uVar1 == 2) goto LAB_e000_9de4;
  cVar5 = SBORROW2(uVar1,3);
  cVar4 = (int)(uVar1 - 3) < 0;
  bVar3 = uVar1 == 3;
  if (bVar3) goto LAB_e000_9de4;
  iVar6 = working_distance_fp;
  uVar1 = working_distance_fp_p2; }
 fp_test_f();
 if (!bVar3 && cVar5 == cVar4) {
  cVar5 = '\0';
  cVar4 = '\0';
  fp_compare_f(0,0x4250,iVar6,uVar1);
  if (cVar5 != cVar4) {
   iVar2 = xo_DX;
   get_rx_1D_WD_correction();
   cVar5 = SBORROW2(iVar2,iVar2);
   cVar4 = '\0';
   fp_long_to_float();
   fp_compare_f(iVar6,uVar1,iVar6,uVar1);
   if (cVar5 == cVar4) {
    fp_rsub_mem_f();
    fp_store_f(iVar6,uVar1);
    cVar5 = '\0';
    cVar4 = '\0';
    fp_compare_f(0,0x40a0,iVar6,uVar1);
    if (cVar5 == cVar4) {
     cVar5 = '\0';
     cVar4 = '\0';
     bVar3 = true;
     fp_compare_f(0,0x4240,iVar6,uVar1);
     if (!bVar3 && cVar5 == cVar4) {
      iVar6 = 0;
      uVar1 = 0x4240; } }
    else {
     iVar6 = 0;
     uVar1 = 0x40a0; } }
   else {
    iVar6 = 0;
    uVar1 = 0; }
   *param_1 = iVar6;
   goto LAB_e000_9ec1; } }
 uVar1 = 0;
 *param_1 = 0;
LAB_e000_9ec1:
 ((u16 *)param_1)[1] = uVar1;
 return;
/* ==== E9ECA E9C8:024A zsensor_mm_limited */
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
   goto LAB_e000_9f64; } }
 local_8 = 0;
 *param_1 = 0;
LAB_e000_9f64:
 ((u16 *)param_1)[1] = local_8;
 return;
/* ==== E9F6E E9C8:02EE report_working_distance */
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
/* ==== E9FCC E9FC:000C clear_focus_curves */
void clear_focus_curves(void)
 
 for (local_4 = 0; local_4 < 0x180; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0x4844) = 0;
  *(u16 *)(local_4 * 4 + 0x4846) = 0; }
 for (local_4 = 0; local_4 < 0x80; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0xde6) = 0;
  *(u16 *)(local_4 * 4 + 0xde8) = 0; }
 for (local_4 = 0; local_4 < 0x80; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0xfea) = 0;
  *(u16 *)(local_4 * 4 + 0xfec) = 0; }
 for (local_4 = 0; local_4 < 0x80; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0x11ea) = 0;
  *(u16 *)(local_4 * 4 + 0x11ec) = 0; }
 for (local_4 = 0; local_4 < 0x20; local_4 = local_4 + 1) {
  *(u16 *)(local_4 * 4 + 0x13ea) = 0;
  *(u16 *)(local_4 * 4 + 0x13ec) = 0; }
 return;
/* ==== EA0AE E9FC:00EE save_OL_last_focus */
void save_OL_last_focus(void)
 OL_last_focus = get_OL();
 return;
/* ==== EA0C2 E9FC:0102 get_OL_last_focus */
undefined2 get_OL_last_focus(void)
 return OL_last_focus;
/* ==== EA0D2 E9FC:0112 save_mag_last_focus */
void save_mag_last_focus(void)
 
 uVar1 = get_magnification();
 mag_last_focus = C11(xo_AH,uVar1);
 return;
/* ==== EA0E6 E9FC:0126 get_mag_last_focus */
undefined2 get_mag_last_focus(void)
 return mag_last_focus;
/* ==== EA0F6 E9FC:0136 save_CL_last_focus */
void save_CL_last_focus(void)
 CL_last_focus = get_CL();
 return;
/* ==== EA10A E9FC:014A get_CL_last_focus */
undefined2 get_CL_last_focus(void)
 return CL_last_focus;
/* ==== EA11A E9FC:015A save_kV_last_focus */
void save_kV_last_focus(void)
 
 uVar1 = get_kV_code();
 kV_last_focus = C11(xo_AH,uVar1);
 return;
/* ==== EA12E E9FC:016E get_kV_last_focus */
undefined2 get_kV_last_focus(void)
 return kV_last_focus;
/* ==== EA13E E9FC:017E OL_change */
void OL_change(void)
 get_OL_last_focus();
 get_OL();
 return;
/* ==== EA17E E9FC:01BE mag_changed */
undefined2 mag_changed(void)
 
 iVar2 = get_mag_last_focus();
 uVar1 = get_magnification();
 if (iVar2 == C11(xo_AH,uVar1)) {
  return 0; }
 return 1;
/* ==== EA1BA E9FC:01FA CL_changed */
undefined2 CL_changed(void)
 
 iVar1 = get_CL_last_focus();
 iVar2 = get_CL();
 if (iVar1 == iVar2) {
  return 0; }
 return 1;
/* ==== EA1F6 E9FC:0236 kV_changed */
undefined2 kV_changed(void)
 
 iVar2 = get_kV_last_focus();
 uVar1 = get_kV_code();
 if (iVar2 == C11(xo_AH,uVar1)) {
  return 0; }
 return 1;
/* ==== EA232 E9FC:0272 WD_changed_mm */
void WD_changed_mm(void)
 
 WD_change_abs((u16 *)C22(unaff_SS,local_6 + -3));
 fp_store_f_local(in_stack_0000fff4,in_stack_0000fff6);
 fp_store_f(in_stack_0000fff4,in_stack_0000fff6);
 return;
/* ==== EA262 E9FC:02A2 read_kV_unused (no caller found) */
void read_kV_unused(void)
 get_kV_code();
 return;
/* ==== EA274 E9FC:02B4 swing_now */
void swing_now(void)
 measure_swing();
 return;
/* ==== EA284 E9FC:02C4 clock_by_kV_mag (no caller found) */
void near clock_by_kV_mag(void)
 
 uVar1 = get_kV_code();
 if (C11(xo_AH,uVar1) < 0x15) {
  uVar1 = get_magnification();
  if (0x37 < C11(xo_AH_00,uVar1)) {
   uVar1 = 0x3c;
   goto LAB_e000_a2a9; } }
 uVar1 = 0x50;
LAB_e000_a2a9:
 set_sample_clock(0,uVar1);
 return;
/* ==== EA2B8 E9FC:02F8 pattern_1C_24_by_WD (no caller found) */
undefined2 near pattern_1C_24_by_WD(void)
 
 uVar4 = 0xe9fc;
 uVar3 = 0xa2ce;
 uVar1 = get_kV_code();
 if (C11(xo_AH,uVar1) < 0x19) {
  local_4 = 0x1c; }
 else {
  local_4 = 0x24; }
 working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3));
 fp_store_f_local(uVar3,uVar4);
 uVar2 = fp_to_int();
 if ((uint)uVar2 < 10) {
  uVar1 = get_kV_code();
  if (C11(xo_AH_00,uVar1) < 0x19) {
   local_4 = 0x24; } }
 return local_4;
/* ==== EA318 E9FC:0358 min_swing_for_focus */
int min_swing_for_focus(void)
 if ((target_peak_to_peak_p2 == 0) && (target_peak_to_peak < 0x14)) {
  return 0x20; }
 return target_peak_to_peak - 0xe;
/* ==== EA35C E9FC:039C settle_video (no caller found) */
void near settle_video(void)
 scan_auto_DC();
 scan_auto_AC();
 delay_100(1);
 return;
/* ==== EA37E E9FC:03BE measure_swing */
uint measure_swing(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_10(5);
 start_sampling();
 do {
  iVar2 = sampling_done(); } while (iVar2 == 0);
 clear_sampling_done();
 mean_peak_to_peak((uint *)&swing_reading,0x40,0x200,0x20,(undefined *)0x4e4);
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
/* ==== EA412 E9FC:0452 measure_swing_raw (no caller found) */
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
/* ==== EA49A E9FC:04DA zsensor_minus_EOS_distance */
int zsensor_minus_EOS_distance(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3));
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
/* ==== EA532 E9FC:0572 WD_change_abs */
void WD_change_abs(undefined2 *param_1)
 
 uStack_10 = 0x40;
 local_e = 0;
 local_c = 0;
 working_distance_mm((int *)C22(0x40,&local_6));
 get_saved_WD_mm((int *)C22(0x40,&local_a));
 cVar4 = SCARRY2((int)register0x00000010 + -0x14,4);
 cVar3 = (int)&uStack_10 < 0;
 fp_compare_f(local_a,local_8,local_6,local_4);
 if (cVar4 != cVar3) {
  local_6 = local_a;
  local_4 = local_8; }
 iVar1 = local_6;
 uVar2 = local_4;
 fp_sub_mem_f();
 local_c = uVar2;
 local_e = iVar1;
 save_WD_mm();
 *param_1 = local_e;
 ((u16 *)param_1)[1] = local_c;
 return;
/* ==== EA5AC E9FC:05EC contrast_usable */
undefined1 contrast_usable(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 delay_10(5);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 average_level((uint *)&usable_reading,0x40,0x200,(undefined *)0x560);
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
/* ==== EA6C2 E9FC:0702 set_afd_level */
void set_afd_level(undefined1 param_1)
 afd_level = param_1;
 return;
/* ==== EA6D4 E9FC:0714 get_afd_level */
undefined1 get_afd_level(void)
 return afd_level;
/* ==== EA6E4 E9FC:0724 AFC_result_zone */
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
/* ==== EA736 E9FC:0776 AFC_in_600_A00 */
undefined1 near AFC_in_600_A00(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EA774 E9FC:07B4 AFC_in_700_900 (no caller found) */
undefined1 near AFC_in_700_900(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x701) || (0x8ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EA7B2 E9FC:07F2 AFC_sweep_full_100_a_unused (no caller found) */
void near AFC_sweep_full_100_a_unused(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 find_AFC_sweep(0,0xfff,0x100,0x100,0xde6,0x40);
 AFC_result_zone();
 return;
/* ==== EA80E E9FC:084E AFC_full_range_low_mag */
void near AFC_full_range_low_mag(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 find_AFC_sweep(0,0xfff,0x100,0x200,0xde6,0x40);
 AFC_result_zone();
 return;
/* ==== EA86A E9FC:08AA AFC_sweep_full_100_b_unused (no caller found) */
void near AFC_sweep_full_100_b_unused(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xfc);
 find_AFC_sweep(0,0xfff,0x100,0x400,0xde6,0x40);
 AFC_result_zone();
 return;
/* ==== EA8C6 E9FC:0906 AFC_full_range */
void near AFC_full_range(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 find_AFC_sweep(0,0xfff,0xc0,0x100,0xde6,0x40);
 AFC_result_zone();
 return;
/* ==== EA922 E9FC:0962 AFC_sweep_100_F00_a_unused (no caller found) */
void near AFC_sweep_100_F00_a_unused(void)
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 find_AFC_sweep(0x100,0xf00,0x80,0x200,0xde6,0x40);
 AFC_result_zone();
 return;
/* ==== EA97E E9FC:09BE AFC_sweep_100_F00_b_unused (no caller found) */
void near AFC_sweep_100_F00_b_unused(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xfc);
 find_AFC_sweep(0x100,0xf00,0x80,0x400,0xde6,0x40);
 AFC_result_zone();
 return;
/* ==== EA9DA E9FC:0A1A AFC_medium */
void near AFC_medium(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 find_AFC_sweep(0x400,0xc00,0x40,0x100,0xfea,0x40);
 AFC_in_600_A00();
 return;
/* ==== EAA36 E9FC:0A76 AFC_medium_pattern21 (no caller found) */
void near AFC_medium_pattern21(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0x21);
 find_AFC_sweep(0x400,0xc00,0x40,0x200,0xfea,0x40);
 AFC_in_600_A00();
 return;
/* ==== EAA92 E9FC:0AD2 AFC_medium_low_mag */
void near AFC_medium_low_mag(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 find_AFC_sweep(0x400,0xc00,0x80,0x400,0xfea,0x40);
 AFC_in_600_A00();
 return;
/* ==== EAAFE E9FC:0B3E AFC_medium_again */
void AFC_medium_again(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 find_AFC_sweep(0x400,0xc00,0x40,0x200,0xfea,0x40);
 AFC_in_600_A00();
 return;
/* ==== EAB5A E9FC:0B9A AFC_medium_low_mag_again */
void AFC_medium_low_mag_again(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0xfc);
 find_AFC_sweep(0x400,0xc00,0x80,0x400,0xfea,0x40);
 AFC_in_600_A00();
 return;
/* ==== EABCA E9FC:0C0A AFC_sweep_600_A00_a_unused (no caller found) */
void near AFC_sweep_600_A00_a_unused(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 find_AFC_sweep(0x600,0xa00,0x40,0x100,0xfea,0x40);
 AFC_in_700_900();
 return;
/* ==== EAC26 E9FC:0C66 AFC_sweep_600_A00_b_unused (no caller found) */
void near AFC_sweep_600_A00_b_unused(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 find_AFC_sweep(0x600,0xa00,0x60,0x400,0xfea,0x40);
 AFC_in_700_900();
 return;
/* ==== EAC92 E9FC:0CD2 AFC_fine_WD_below_40 */
undefined1 near AFC_fine_WD_below_40(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar2 = get_AFC();
 uVar1 = get_magnification();
 uVar3 = C11(xo_AH,uVar1);
 if ((uVar3 < 0x62) || (0x87 < uVar3)) {
  if ((uVar3 < 0x58) || (0x61 < uVar3)) {
   if ((uVar3 < 0x47) || (0x57 < uVar3)) {
    if ((uVar3 < 0x38) || (0x46 < uVar3)) {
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
 find_AFC_until_peak(local_8,iVar2,local_c,0x200,0x11ea,0x40,5);
 if ((0x37 < uVar3) && (uVar3 < 0x6f)) {
  uVar3 = get_AFC();
  if ((uVar3 <= local_c * 2 + local_8) || ((uint)(iVar2 + local_c * -2) <= uVar3)) {
   return 0; } }
 return 1;
/* ==== EADE4 E9FC:0E24 AFC_fine_WD_from_40 */
undefined1 near AFC_fine_WD_from_40(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar2 = get_AFC();
 uVar1 = get_magnification();
 uVar3 = C11(xo_AH,uVar1);
 if (uVar3 < 0x4e) {
  local_c = 10;
  local_8 = iVar2 - 0xc0;
  iVar2 = iVar2 + 0xc0; }
 else {
  local_c = 8;
  local_8 = iVar2 - 0x80;
  iVar2 = iVar2 + 0x80; }
 find_AFC_until_peak(local_8,iVar2,local_c,0x200,0x11ea,0x40,5);
 if ((0x37 < uVar3) && (uVar3 < 0x6f)) {
  uVar3 = get_AFC();
  if ((uVar3 <= local_c * 2 + local_8) || ((uint)(iVar2 + local_c * -2) <= uVar3)) {
   return 0; } }
 return 1;
/* ==== EAECA E9FC:0F0A AFC_finest */
void AFC_finest(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xfc);
 uVar3 = 0xe143;
 uVar2 = 0xaef0;
 iVar1 = get_AFC();
 working_distance_mm((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x20)));
 fp_store_f_local(uVar2,uVar3);
 fp_to_int();
 find_AFC_all(iVar1 - 0x18,iVar1 + 0x18,8,0x400,0x13ea,0x40);
 return;
/* ==== EAF52 E9FC:0F92 AFC_fine_low_mag */
void near AFC_fine_low_mag(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x22) {
  uVar1 = 0xe6; }
 else {
  uVar1 = 0xb4; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 iVar2 = get_AFC();
 find_AFC_until_peak(iVar2 - 0x100,iVar2 + 0x100,0x18,0x400,0x11ea,0x40,5);
 AFC_in_600_A00();
 return;
/* ==== EAFDC E9FC:101C AFC_fine */
undefined1 AFC_fine(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3));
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
/* ==== EB04A E9FC:108A afd_fine */
void afd_fine(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3));
 fp_store_f_local(in_stack_0000ffee,in_stack_0000fff0);
 uVar2 = fp_to_int();
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_7 = AFC_fine_low_mag(); }
 else {
  if ((uint)uVar2 < 0x28) {
   local_7 = AFC_fine_WD_below_40(); }
  else {
   local_7 = AFC_fine_WD_from_40(); }
  if (local_7 != '\0') {
   AFC_finest(); } }
 if (local_7 == '\0') {
  if (0x41 < C11(xo_AH,uVar1)) {
   AFC_medium_again();
   AFC_fine();
   AFC_finest();
   return; }
  AFC_medium_low_mag_again();
  AFC_fine_low_mag(); }
 return;
/* ==== EB0DC E9FC:111C afd_AFC_loop */
void near afd_AFC_loop(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3));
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
/* ==== EB16E E9FC:11AE afd_medium */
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
/* ==== EB1D0 E9FC:1210 afd_AFC_then_medium */
void afd_AFC_then_medium(void)
 afd_AFC_loop();
 afd_medium();
 return;
/* ==== EB1E4 E9FC:1224 move_OL_and_AFC_again */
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
/* ==== EB22E E9FC:126E afd_full_by_mag */
void afd_full_by_mag(void)
 
 uVar1 = get_magnification();
 uVar2 = C11(xo_AH,uVar1);
 uVar6 = 0xe962;
 uVar5 = 0xb25a;
 get_kV_code();
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3));
 fp_store_f_local(uVar5,uVar6);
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
/* ==== EB2D8 E9FC:1318 afd_level_by_WD_unused (no caller found) */
void near afd_level_by_WD_unused(char param_1)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3));
 fp_store_f_local(in_stack_0000fff2,in_stack_0000fff4);
 uVar1 = fp_to_int();
 if (((uint)uVar1 < 0x10) || (param_1 != '\x03')) {
  unused_level = param_1;
  return; }
 unused_level = 2;
 return;
/* ==== EB32A E9FC:136A get_unused_level */
undefined1 get_unused_level(void)
 return unused_level;
/* ==== EB33A E9FC:137A set_kV_run_pending (no caller found) */
void set_kV_run_pending(undefined1 param_1)
 kV_run_pending = param_1;
 return;
/* ==== EB34C E9FC:138C clear_kV_run_pending */
void clear_kV_run_pending(void)
 kV_run_pending = 0;
 return;
/* ==== EB35E E9FC:139E get_kV_run_pending */
undefined1 get_kV_run_pending(void)
 return kV_run_pending;
/* ==== EB36E E9FC:13AE afd_old_sequence (no caller found) */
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
/* ==== EB3C2 E9FC:1402 afd_secondary */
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
  return; }
 save_magnification();
 uVar3 = OL_change();
 if (uVar3 < 8) {
  if (uVar3 < 5) {
   if ((((uVar3 < 3) && (iVar6 = mag_changed(), iVar6 != 1)) && (iVar6 = CL_changed(), iVar6 != 1)) &&
    (cVar1 = get_afd_level(), cVar1 != '\x03')) {
    uVar3 = 3; }
   else {
    uVar3 = 2; } }
  else {
   uVar3 = 1; } }
 else {
  uVar3 = 0; }
 iVar6 = -0x1ebd;
 set_afd_level((char)uVar3);
 WD_changed_mm();
 cVar5 = SCARRY2((int)(auStackY_98 + 0x80),4);
 cVar1 = (int)(auStackY_98 + 0x84) < 0;
 fp_store_f_local(iVar6,uVar3);
 fp_compare_f(-0x6666,0x3e99,iVar6,uVar3);
 if (cVar5 == cVar1) {
  set_afd_level(0); }
 cVar1 = contrast_usable();
 if (cVar1 == '\0') {
  quick_contrast_DC(); }
 uVar3 = min_swing_for_focus();
 uVar4 = swing_now();
 if (uVar4 < uVar3) {
  set_afd_level(0); }
 iVar6 = kV_changed();
 if (iVar6 != 0) {
  set_afd_level(0); }
 uVar3 = zsensor_minus_EOS_distance();
 if (uVar3 < 6) {
  if (uVar3 == 0xffff) {
   uVar2 = 0xff;
   goto LAB_e000_b4ed; } }
 else {
  uVar2 = 0;
LAB_e000_b4ed:
  set_afd_level(uVar2); }
 scan_auto_AC();
 cVar5 = get_afd_level();
 if (cVar5 == '\0') {
LAB_e000_b533:
  afd_full_by_mag(); }
 else {
  cVar5 = get_afd_level();
  if (cVar5 != '\x01') {
   cVar5 = get_afd_level();
   if (cVar5 == '\x02') {
    afd_medium();
    goto LAB_e000_b53a; }
   cVar5 = get_afd_level();
   if (cVar5 == '\x03') {
    afd_fine();
    goto LAB_e000_b53a; }
   cVar5 = get_afd_level();
   if (cVar5 != -1) goto LAB_e000_b533;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_e000_b53a:
 send_AFC();
 if (cVar1 == '\0') {
  auto_contrast_brightness(); }
 save_OL_last_focus();
 save_CL_last_focus();
 save_kV_last_focus();
 save_mag_last_focus();
 return;
/* ==== EB560 EB56:0000 delay_1000 */
void delay_1000(int param_1)
 
 for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
  delay_100us_units(1000); }
 return;
/* ==== EB58E EB56:002E delay_100 */
void delay_100(int param_1)
 
 for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
  delay_100us_units(100); }
 return;
/* ==== EB5BC EB56:005C delay_10 */
void delay_10(int param_1)
 
 for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
  delay_100us_units(10); }
 return;
/* ==== EB5EA EB5E:000A dispatch_message */
void dispatch_message(uint param_1,undefined2 param_2)
 
 if (param_1 != 0xffff) {
  if ((param_1 & 0xf000) == 0x7000) {
   puVar6 = auStack_34;
   puVar5 = &param_1;
   COPYWORDS(0x14);
   puVar3 = (u16 *)((param_1 >> 8 & 0xf) * 4 + 0x58e);
   (*(code *)*puVar3)(0xeb5e); }
  else {
   if ((param_1 & 0xf000) == 0x8000) {
    local_4 = param_1 >> 8 & 0xf; }
   else {
    if ((param_1 & 0xf000) != 0x9000) {
     if ((param_1 != 0) && (param_1 < 0x1f0c)) {
      puVar6 = auStack_34;
      puVar5 = &param_1;
      COPYWORDS(0x14);
      puVar3 = (u16 *)((param_1 >> 8) * 4 + 0x3ce);
      (*(code *)*puVar3)(0xeb5e);
      return; }
     if ((0x1fff < (param_1 & 0xff00)) && ((param_1 & 0xff00) < 0x3f01)) {
      local_6 = (param_1 & 0xf00) >> 8;
      if ((param_1 & 0xf000) == 0x3000) {
       local_6 = local_6 + 0x10; }
      puVar6 = auStack_34;
      puVar5 = &param_1;
      COPYWORDS(0x14);
      puVar3 = (u16 *)(local_6 * 4 + 0x44e);
      (*(code *)*puVar3)(0xeb5e);
      return; }
     if ((0x3fff < (param_1 & 0xff00)) && ((param_1 & 0xff00) < 0x5f01)) {
      local_6 = (param_1 & 0xf00) >> 8;
      if ((param_1 & 0xf000) == 0x5000) {
       local_6 = local_6 + 0x10; }
      puVar6 = auStack_34;
      puVar5 = &param_1;
      COPYWORDS(0x14);
      puVar3 = (u16 *)(local_6 * 4 + 0x4ce);
      (*(code *)*puVar3)(0xeb5e);
      return; }
     if ((param_1 & 0xff00) < 0x6000) {
      return; }
     if (0x6f00 < (param_1 & 0xff00)) {
      return; }
     puVar6 = auStack_34;
     puVar5 = &param_1;
     COPYWORDS(0x14);
     puVar3 = (u16 *)(((param_1 & 0xf00) >> 8) * 4 + 0x54e);
     (*(code *)*puVar3)(0xeb5e);
     return; }
    local_4 = (param_1 >> 8 & 0xf) + 0x10; }
   uStack_e = param_2;
   uStack_10 = param_1;
   puVar3 = (u16 *)(local_4 * 4 + 0x192);
   uStack_12 = 0xeb5e;
   uStack_14 = 0xb674;
   (*(code *)*puVar3)();
   puVar6 = auStack_34;
   puVar5 = &param_1;
   COPYWORDS(0x14);
   puVar3 = (u16 *)(local_4 * 4 + 0x5ce);
   (*(code *)*puVar3)(0xeb5e); } }
 return;
/* ==== EB7EE EB5E:020E get_message */
undefined2 * get_message(uint *param_1,undefined2 param_2)
 
 uVar11 = 0xfa09;
 cVar5 = message_waiting();
 if (cVar5 == '\0') {
  uStack_b8 = 0xfa09;
  uVar11 = 0xf9f8;
  uStack_ba = 0xb817;
  uVar6 = receive_message((byte *)C22(unaff_SS,local_82));
  if (((char)uVar6 != '\0') && (local_82[0] < 0xa1)) {
   local_aa = local_42;
   local_a8 = local_40;
   local_a6 = local_3e;
   local_a4 = local_3c;
   goto LAB_e000_b849; } }
 local_aa = 0xffff;
LAB_e000_b849:
 if ((local_aa < 0x1e00) || (0x1e0f < local_aa)) {
  if ((0x1eff < local_aa) && (local_aa < 0x1f0a)) {
   uVar7 = local_aa & 0xf;
   unaff_DI = auStack_132;
   pbVar9 = local_82;
   COPYWORDS(0x40);
   puVar3 = (u16 *)(uVar7 * 4 + 0x82a);
   (*(code *)*puVar3)(uVar11); } }
 else {
  uVar7 = local_aa & 0xf;
  unaff_DI = auStack_132;
  pbVar9 = local_82;
  COPYWORDS(0x40);
  puVar3 = (u16 *)(uVar7 * 4 + 0x852);
  (*(code *)*puVar3)(uVar11); }
 puVar10 = &local_aa;
 COPYWORDS(0x14);
 return unaff_DI;
/* ==== EB8EA EB8E:000A rx_00_kV */
void rx_00_kV(uint param_1,undefined2 param_2)
 word_00_kV = param_1;
 eos_kV_shadow(param_1);
 set_afd_level(0);
 return;
/* ==== EB912 EB8E:0032 rx_01_filament */
void rx_01_filament(undefined2 param_1)
 word_01_filament = param_1;
 return;
/* ==== EB924 EB8E:0044 rx_02_bias_coarse */
void rx_02_bias_coarse(undefined2 param_1)
 word_02_bias_coarse = param_1;
 return;
/* ==== EB936 EB8E:0056 rx_03_bias_fine */
void rx_03_bias_fine(undefined2 param_1)
 word_03_bias_fine = param_1;
 return;
/* ==== EB948 EB8E:0068 rx_04_tilt_X */
void rx_04_tilt_X(undefined2 param_1)
 word_04_tilt_X = param_1;
 return;
/* ==== EB95A EB8E:007A rx_05_shift_X */
void rx_05_shift_X(undefined2 param_1)
 word_05_shift_X = param_1;
 return;
/* ==== EB96C EB8E:008C rx_06_tilt_Y */
void rx_06_tilt_Y(undefined2 param_1)
 word_06_tilt_Y = param_1;
 return;
/* ==== EB97E EB8E:009E rx_07_shift_Y */
void rx_07_shift_Y(undefined2 param_1)
 word_07_shift_Y = param_1;
 return;
/* ==== EB990 EB8E:00B0 rx_08_CL */
void rx_08_CL(undefined2 param_1,undefined2 param_2)
 word_08_CL = param_2;
 CL = param_2;
 return;
/* ==== EB9AE EB8E:00CE rx_09_OL */
void rx_09_OL(int param_1,undefined2 param_2)
 if (param_1 == 0x900) {
  word_09_OL = param_2; }
 else {
  word_0901_OL_fine = param_2; }
 set_afd_level(0);
 return;
/* ==== EB9D6 EB8E:00F6 rx_0A_stig_X */
void rx_0A_stig_X(undefined2 param_1,undefined2 param_2)
 word_0A_stig_X = param_2;
 return;
/* ==== EB9E8 EB8E:0108 rx_0B_stig_Y */
void rx_0B_stig_Y(undefined2 param_1,undefined2 param_2)
 word_0B_stig_Y = param_2;
 return;
/* ==== EB9FA EB8E:011A rx_0C_dyn_focus_amount */
void rx_0C_dyn_focus_amount(uint param_1,undefined2 param_2)
 word_0C_dyn_focus_amount = param_1;
 eos_dynamic_focus_amount_shadow(param_1);
 return;
/* ==== EBA1A EB8E:013A rx_0D_magnification */
void rx_0D_magnification(uint param_1,undefined2 param_2)
 word_0D_magnification = param_1;
 eos_magnification_shadow(param_1);
 return;
/* ==== EBA3A EB8E:015A rx_0E_image_shift_X */
void rx_0E_image_shift_X(undefined2 param_1)
 word_0E_image_shift_X = param_1;
 return;
/* ==== EBA4C EB8E:016C rx_0F_image_shift_Y */
void rx_0F_image_shift_Y(undefined2 param_1)
 word_0F_image_shift_Y = param_1;
 return;
/* ==== EBA5E EB8E:017E rx_10_AFC */
void rx_10_AFC(undefined2 param_1,undefined2 param_2)
 word_10_AFC = param_2;
 return;
/* ==== EBA70 EB8E:0190 rx_11_AFC_align_X */
void rx_11_AFC_align_X(undefined2 param_1)
 word_11_AFC_align_X = param_1;
 return;
/* ==== EBA82 EB8E:01A2 rx_12_AFC_align_Y */
void rx_12_AFC_align_Y(undefined2 param_1)
 word_12_AFC_align_Y = param_1;
 return;
/* ==== EBA94 EB8E:01B4 rx_13_none */
undefined2 rx_13_none(void)
 return 0x40;
/* ==== EBAA0 EB8E:01C0 rx_14_scan_rotation */
void rx_14_scan_rotation(int param_1,uint param_2)
 word_14_scan_rotation = param_2;
 eos_scan_rotation_shadow(param_1,param_2);
 return;
/* ==== EBAC0 EB8E:01E0 rx_15_contrast */
void rx_15_contrast(undefined2 param_1,undefined2 param_2)
 word_15_contrast = param_2;
 return;
/* ==== EBAD2 EB8E:01F2 rx_16_brightness */
void rx_16_brightness(undefined2 param_1,undefined2 param_2)
 word_16_brightness = param_2;
 return;
/* ==== EBAE4 EB8E:0204 rx_17_shadow_contrast */
void rx_17_shadow_contrast(undefined2 param_1,undefined2 param_2)
 word_17_shadow_contrast = param_2;
 return;
/* ==== EBAF6 EB8E:0216 rx_18_COMPO_brightness */
void rx_18_COMPO_brightness(undefined2 param_1,undefined2 param_2)
 word_18_COMPO_brightness = param_2;
 return;
/* ==== EBB08 EB8E:0228 rx_19_area_X */
void rx_19_area_X(int param_1,undefined2 param_2)
 if (param_1 == 0x1900) {
  word_19_area_X = param_2;
  return; }
 word_1901 = param_2;
 return;
/* ==== EBB28 EB8E:0248 rx_1A_area_Y */
void rx_1A_area_Y(int param_1,undefined2 param_2)
 if (param_1 == 0x1a00) {
  word_1A_area_Y = param_2;
  return; }
 word_1A01 = param_2;
 return;
/* ==== EBB48 EB8E:0268 rx_1B_ACB_target */
void rx_1B_ACB_target(uint param_1)
 word_1B_ACB_target = param_1 & 0xf0;
 word_1B_brightness_level = param_1 & 0xf;
 set_targets();
 return;
/* ==== EBB6C EB8E:028C cmd_1C_BEI_tables */
void cmd_1C_BEI_tables(uint param_1,undefined2 param_2)
 
 if (param_1 < 0x1c04) {
  ((u16 *)&BEI_tables)[param_1 & 0xff] = param_2;
  return; }
 if ((0x1c03 < param_1) && (param_1 < 0x1c0c)) {
  *(u16 *)(((param_1 & 0xff) - 4) * 2 + 0x46d8) = param_2;
  return; }
 if ((0x1c0b < param_1) && (param_1 < 0x1c16)) {
  iVar1 = (param_1 & 0xff) - 0xc;
  *(u16 *)(iVar1 * 2 + 0x46e8) = param_2;
  *(u16 *)(iVar1 * 2 + 0x46fc) = param_2; }
 return;
/* ==== EBBFA EB8E:031A rx_1D_WD_correction */
void rx_1D_WD_correction(uint param_1)
 word_1D_WD_correction = param_1 & 0xff;
 return;
/* ==== EBC0E EB8E:032E cmd_1E_service */
void cmd_1E_service(int param_1,uint param_2,uint param_3)
 
 if (0x12 < param_1 + 0xe1fbU) {
  return; }
          /* WARNING: Switch is manually overridden */
 switch((undefined4)*(u16 *)((param_1 + 0xe1fbU) * 2 + 0x355)) {
 case 0xebc5b:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E05_z_dac(in_stack_0000ffce,in_stack_0000ffd0);
  return;
 case 0xebc7b:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E06_video_dac(in_stack_0000ffce,in_stack_0000ffd0);
  return;
 case 0xebc93:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E07_reports(in_stack_0000ffce,in_stack_0000ffd0);
  return;
 case 0xebcab:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E0C_report_scale(in_stack_0000ffce,in_stack_0000ffd0);
  return;
 case 0xebcc3:
  piVar5 = aiStackY_134 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  svc_1E0D_targets(in_stack_0000ffce,in_stack_0000ffd0,in_stack_0000ffd2,in_stack_0000ffd4);
  set_targets();
  return;
 case 0xebce8:
  svc_1E0F_measure();
  return;
 case 0xebcf4:
  if ((param_2 & 0xf) == 1) {
   svc_1E10_gun_bias(param_3);
   return; }
  break;
 case 0xebd13:
  if ((param_2 & 0xf) == 1) {
   svc_1E12_OL_WD();
   return; }
  break;
 case 0xebd2d:
  if ((param_2 & 0xf) == 1) {
   svc_1E13_video_offset();
   return; }
  break;
 case 0xebd47:
  if (param_2 == 0x1401) {
   svc_1E14_z_table();
   return; }
  if (param_2 == 0x3001) {
   svc_1E14_z_check();
   return; }
  break;
 case 0xebd70:
  if (param_2 == 1) {
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x15,4); }
   stop_timeout();
   save_stig_for_wobble();
   reset_wobble_angle();
   start_timeout(0x5a,0xf437,100); }
  else {
   if (param_2 != 0) {
    return; }
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x15,2); } }
  word_1E_service = param_2 + 0x1500;
  break;
 case 0xebdeb:
  if (param_2 == 1) {
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x16,4); }
   stop_timeout();
   save_stig_for_wobble();
   reset_wobble_angle();
   start_timeout(0x21a,0xf437,100); }
  else {
   if (param_2 != 0) {
    return; }
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x16,2); } }
  word_1E_service = param_2 + 0x1600; }
 return;
/* ==== EBE6A EB8E:058A rx_1F_tables */
void rx_1F_tables(int param_1)
 
 word_1F_tables = param_1;
 if (0xb < param_1 + 0xe100U) {
  return; }
          /* WARNING: Switch is manually overridden */
 switch((undefined4)*(u16 *)((param_1 + 0xe100U) * 2 + 0x5ae)) {
 case 0xebea6:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  store_focus_distance(in_stack_0000ffd0,in_stack_0000ffd2);
  break;
 case 0xebec4:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  store_AFC_alignment_default(in_stack_0000ffd0,in_stack_0000ffd2,(char)in_stack_0000ffd4,(char)in_stack_0000ffd6);
  break;
 case 0xebedc:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  set_stig_default(in_stack_0000ffd0,in_stack_0000ffd2,in_stack_0000ffd4,in_stack_0000ffd6);
  break;
 case 0xebef4:
  set_afd_level(0);
 case 0xebefe:
  return; }
 return;
/* ==== EBF04 EB8E:0624 rx_20_kV */
void rx_20_kV(uint param_1,undefined2 param_2)
 word_20_kV = param_1;
 eos_kV_shadow(param_1);
 set_afd_level(0);
 return;
/* ==== EBF2C EB8E:064C rx_21_filament */
void rx_21_filament(undefined2 param_1)
 word_21_filament = param_1;
 return;
/* ==== EBF3E EB8E:065E rx_22_bias_coarse */
void rx_22_bias_coarse(undefined2 param_1)
 word_22_bias_coarse = param_1;
 return;
/* ==== EBF50 EB8E:0670 rx_23_bias_fine */
void rx_23_bias_fine(undefined2 param_1)
 word_23_bias_fine = param_1;
 return;
/* ==== EBF62 EB8E:0682 rx_24_tilt_X */
void rx_24_tilt_X(undefined2 param_1)
 word_24_tilt_X = param_1;
 return;
/* ==== EBF74 EB8E:0694 rx_25_shift_X */
void rx_25_shift_X(undefined2 param_1)
 word_25_shift_X = param_1;
 return;
/* ==== EBF86 EB8E:06A6 rx_26_tilt_Y */
void rx_26_tilt_Y(undefined2 param_1)
 word_26_tilt_Y = param_1;
 return;
/* ==== EBF98 EB8E:06B8 rx_27_shift_Y */
void rx_27_shift_Y(undefined2 param_1)
 word_27_shift_Y = param_1;
 return;
/* ==== EBFAA EB8E:06CA rx_28_CL */
void rx_28_CL(undefined2 param_1,undefined2 param_2)
 word_28_CL = param_2;
 return;
/* ==== EBFBC EB8E:06DC rx_29_OL */
void rx_29_OL(int param_1,undefined2 param_2)
 if (param_1 == 0x2900) {
  word_29_OL = param_2;
  return; }
 word_2901_OL_fine = param_2;
 return;
/* ==== EBFDC EB8E:06FC rx_2A_stig_X */
void rx_2A_stig_X(undefined2 param_1,undefined2 param_2)
 word_2A_stig_X = param_2;
 return;
/* ==== EBFEE EB8E:070E rx_2B_stig_Y */
void rx_2B_stig_Y(undefined2 param_1,undefined2 param_2)
 word_2B_stig_Y = param_2;
 return;
/* ==== EC000 EB8E:0720 rx_2C_dyn_focus_amount */
void rx_2C_dyn_focus_amount(uint param_1,undefined2 param_2)
 word_2C_dyn_focus_amount = param_1;
 eos_dynamic_focus_amount_shadow(param_1);
 return;
/* ==== EC020 EB8E:0740 rx_2D_magnification */
void rx_2D_magnification(uint param_1,undefined2 param_2)
 word_2D_magnification = param_1;
 eos_magnification_shadow(param_1);
 return;
/* ==== EC040 EB8E:0760 rx_2E_image_shift_X */
void rx_2E_image_shift_X(undefined2 param_1)
 word_2E_image_shift_X = param_1;
 return;
/* ==== EC052 EB8E:0772 rx_2F_image_shift_Y */
void rx_2F_image_shift_Y(undefined2 param_1)
 word_2F_image_shift_Y = param_1;
 return;
/* ==== EC064 EB8E:0784 rx_30_AFC */
void rx_30_AFC(undefined2 param_1,undefined2 param_2)
 word_30_AFC = param_2;
 return;
/* ==== EC076 EB8E:0796 rx_31_AFC_align_X */
void rx_31_AFC_align_X(undefined2 param_1)
 word_31_AFC_align_X = param_1;
 return;
/* ==== EC088 EB8E:07A8 rx_32_AFC_align_Y */
void rx_32_AFC_align_Y(undefined2 param_1)
 word_32_AFC_align_Y = param_1;
 return;
/* ==== EC09A EB8E:07BA rx_33_none */
undefined2 rx_33_none(void)
 return 0x40;
/* ==== EC0A6 EB8E:07C6 rx_34_scan_rotation */
void rx_34_scan_rotation(int param_1,uint param_2)
 word_34_scan_rotation = param_2;
 eos_scan_rotation_shadow(param_1,param_2);
 return;
/* ==== EC0C6 EB8E:07E6 rx_35_contrast */
void rx_35_contrast(undefined2 param_1,undefined2 param_2)
 word_35_contrast = param_2;
 return;
/* ==== EC0D8 EB8E:07F8 rx_36_brightness */
void rx_36_brightness(undefined2 param_1,undefined2 param_2)
 word_36_brightness = param_2;
 return;
/* ==== EC0EA EB8E:080A rx_37_shadow_contrast */
void rx_37_shadow_contrast(undefined2 param_1,undefined2 param_2)
 word_37_shadow_contrast = param_2;
 return;
/* ==== EC0FC EB8E:081C rx_38_COMPO_brightness */
void rx_38_COMPO_brightness(undefined2 param_1,undefined2 param_2)
 word_38_COMPO_brightness = param_2;
 return;
/* ==== EC10E EB8E:082E rx_39_none */
undefined2 rx_39_none(void)
 return 0x40;
/* ==== EC11A EB8E:083A rx_3A_none */
undefined2 rx_3A_none(void)
 return 0x40;
/* ==== EC126 EB8E:0846 rx_3B_none */
undefined2 rx_3B_none(void)
 return 0x40;
/* ==== EC132 EB8E:0852 rx_3C_none */
undefined2 rx_3C_none(void)
 return 0x40;
/* ==== EC13E EB8E:085E rx_3D_image_move */
undefined2 rx_3D_image_move(void)
 return 0x40;
/* ==== EC14A EB8E:086A rx_3E_kV_mode */
void rx_3E_kV_mode(uint param_1)
 st_3E_kV_mode = param_1 & 0xf;
 return;
/* ==== EC160 EB8E:0880 rx_3F_WD_zsensor */
undefined2 rx_3F_WD_zsensor(void)
 return 0x40;
/* ==== EC16C EB8E:088C cmd_40_HT_state */
void cmd_40_HT_state(undefined2 param_1)
 st_40_HT = param_1;
 set_afd_level(0);
 return;
/* ==== EC188 EB8E:08A8 cmd_41_gun */
void cmd_41_gun(uint param_1)
 st_41 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_4101_auto_gun();
  st_41 = 0x4102; }
 return;
/* ==== EC1B0 EB8E:08D0 rx_42_pump */
void rx_42_pump(undefined2 param_1)
 word_42_pump = param_1;
 return;
/* ==== EC1C2 EB8E:08E2 rx_43_vent */
void rx_43_vent(undefined2 param_1)
 word_43_vent = param_1;
 return;
/* ==== EC1D4 EB8E:08F4 rx_44_vacuum_mode */
void rx_44_vacuum_mode(undefined2 param_1)
 st_44_vacuum_mode = param_1;
 set_afd_level(0);
 return;
/* ==== EC1F0 EB8E:0910 rx_45_airlock_pump */
void rx_45_airlock_pump(undefined2 param_1)
 word_45_airlock_pump = param_1;
 return;
/* ==== EC202 EB8E:0922 rx_46_airlock_vent */
void rx_46_airlock_vent(undefined2 param_1)
 word_46_airlock_vent = param_1;
 return;
/* ==== EC214 EB8E:0934 rx_47_kV_change */
void rx_47_kV_change(undefined2 param_1)
 st_47_kV_change = param_1;
 return;
/* ==== EC226 EB8E:0946 rx_48_lens_reset */
void rx_48_lens_reset(undefined2 param_1)
 word_48_lens_reset = param_1;
 set_afd_level(0);
 return;
/* ==== EC242 EB8E:0962 rx_49_focus_wobbler */
void rx_49_focus_wobbler(undefined2 param_1)
 word_49_focus_wobbler = param_1;
 return;
/* ==== EC254 EB8E:0974 rx_4A_dynamic_focus */
void rx_4A_dynamic_focus(uint param_1)
 eos_dynamic_focus_onoff_shadow((char)param_1);
 word_4A_dynamic_focus = param_1 & 0xff;
 return;
/* ==== EC272 EB8E:0992 rx_4B_scan_mode */
void rx_4B_scan_mode(uint param_1)
 word_4B_scan_mode = param_1;
 if ((byte)param_1 < 6) {
  set_scan_mode_shadow((byte)param_1); }
 if ((param_1 & 0xf0) == 0x80) {
  set_scan_mode_shadow((byte)param_1 & 0xf); }
 if ((byte)param_1 == 0x80) {
  start_timer1_reports(0x44,0xe05b);
  return; }
 stop_timer1_reports();
 return;
/* ==== EC2CA EB8E:09EA rx_4C_image_move */
void rx_4C_image_move(undefined2 param_1)
 word_4C_image_move = param_1;
 return;
/* ==== EC2DC EB8E:09FC rx_4D_AFC_sweep */
void rx_4D_AFC_sweep(undefined2 param_1)
 word_4D_AFC_sweep = param_1;
 return;
/* ==== EC2EE EB8E:0A0E rx_4E_4E */
void rx_4E_4E(undefined2 param_1)
 word_4E_4E = param_1;
 return;
/* ==== EC300 EB8E:0A20 rx_4F_signal */
void rx_4F_signal(uint param_1)
 st_4F_signal = param_1 & 0x1f;
 select_signal_shadow((byte)param_1 & 0x1f);
 set_targets();
 set_afd_level(0);
 return;
/* ==== EC330 EB8E:0A50 rx_50_shadow */
void rx_50_shadow(uint param_1)
 word_50_shadow = param_1 & 0xf;
 eos_shadow_switch_shadow((byte)param_1 & 0xf);
 set_targets();
 return;
/* ==== EC358 EB8E:0A78 rx_51_BEI_gain */
void rx_51_BEI_gain(uint param_1)
 word_51_BEI_gain = param_1 & 0xf;
 eos_BEI_gain_shadow((byte)param_1);
 return;
/* ==== EC378 EB8E:0A98 rx_52_acb */
void rx_52_acb(uint param_1)
 word_52_acb = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5201_acb(); }
 return;
/* ==== EC39A EB8E:0ABA rx_53_afd */
void rx_53_afd(uint param_1)
 word_53_afd = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5301_afd();
  word_53_afd = 0; }
 return;
/* ==== EC3C2 EB8E:0AE2 rx_54_asd */
void rx_54_asd(uint param_1)
 word_54_asd = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5401_asd(); }
 return;
/* ==== EC3E4 EB8E:0B04 rx_55_chain_options */
void rx_55_chain_options(undefined2 param_1)
 st_55_options = param_1;
 return;
/* ==== EC3F6 EB8E:0B16 rx_56_freeze */
void rx_56_freeze(undefined2 param_1)
 word_56_freeze = param_1;
 return;
/* ==== EC408 EB8E:0B28 rx_57_mains */
void rx_57_mains(uint param_1)
 word_57_mains = param_1 & 0xf;
 return;
/* ==== EC41E EB8E:0B3E rx_58_stig_reset */
void rx_58_stig_reset(undefined2 param_1)
 word_58_stig_reset = param_1;
 return;
/* ==== EC430 EB8E:0B50 cmd_59_line_scan */
void cmd_59_line_scan(uint param_1)
 
 local_3 = -1;
 st_59_line_scan = param_1 & 0xf;
 if ((param_1 & 0xf) == 1) {
  while (local_3 != '\0') {
   local_3 = send_1_word(4);
   st_59_line_scan = 4; }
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
/* ==== EC4B6 EB8E:0BD6 rx_5A_external_scan */
void rx_5A_external_scan(undefined2 param_1)
 word_5A_external_scan = param_1;
 return;
/* ==== EC4C8 EB8E:0BE8 rx_5B_stop_gun */
undefined2 rx_5B_stop_gun(void)
 return 0x40;
/* ==== EC4D4 EB8E:0BF4 rx_5C_polarity */
void rx_5C_polarity(uint param_1)
 st_5C_polarity = param_1;
 eos_detector_polarity_shadow((byte)param_1 & 0x1f);
 set_targets();
 return;
/* ==== EC4F8 EB8E:0C18 rx_5D_io_bus */
undefined2 rx_5D_io_bus(void)
 return 0x40;
/* ==== EC504 EB8E:0C24 rx_5E_chain */
void rx_5E_chain(uint param_1)
 word_5E_chain = param_1 & 3;
 cmd_5E_chain();
 return;
/* ==== EC51E EB8E:0C3E rx_5F_after_kV */
undefined2 rx_5F_after_kV(void)
 return 0x40;
/* ==== EC52A EB8E:0C4A rx_60_kV_start */
void rx_60_kV_start(undefined2 param_1)
 word_60_kV_start = param_1;
 return;
/* ==== EC53C EB8E:0C5C rx_61_filament_test */
void rx_61_filament_test(undefined2 param_1)
 word_61_filament_test = param_1;
 return;
/* ==== EC54E EB8E:0C6E rx_62_load_current */
void rx_62_load_current(undefined2 param_1)
 word_62_load_current = param_1;
 return;
/* ==== EC560 EB8E:0C80 rx_63_vacuum_state */
void rx_63_vacuum_state(undefined2 param_1)
 word_63_vacuum_state = param_1;
 return;
/* ==== EC572 EB8E:0C92 rx_64_vacuum_fault */
void rx_64_vacuum_fault(undefined2 param_1)
 word_64_vacuum_fault = param_1;
 return;
/* ==== EC584 EB8E:0CA4 rx_65_switches */
void rx_65_switches(undefined2 param_1)
 word_65_switches = param_1;
 return;
/* ==== EC596 EB8E:0CB6 rx_66_66 */
void rx_66_66(undefined2 param_1)
 word_66_66 = param_1;
 return;
/* ==== EC5A8 EB8E:0CC8 rx_67_airlock_state */
void rx_67_airlock_state(undefined2 param_1)
 word_67_airlock_state = param_1;
 return;
/* ==== EC5BA EB8E:0CDA rx_68_WD_raw */
void rx_68_WD_raw(undefined2 param_1)
 word_68_WD_raw = param_1;
 return;
/* ==== EC5CC EB8E:0CEC rx_69_collector */
void rx_69_collector(undefined2 param_1)
 word_69_collector = param_1;
 return;
/* ==== EC5DE EB8E:0CFE rx_6A_6A */
void rx_6A_6A(undefined2 param_1)
 word_6A_6A = param_1;
 return;
/* ==== EC5F0 EB8E:0D10 rx_6B_line_data */
void rx_6B_line_data(undefined2 param_1)
 word_6B_line_data = param_1;
 return;
/* ==== EC602 EB8E:0D22 rx_6C_6C */
void rx_6C_6C(undefined2 param_1)
 word_6C_6C = param_1;
 return;
/* ==== EC614 EB8E:0D34 rx_6D_6D */
void rx_6D_6D(undefined2 param_1)
 word_6D_6D = param_1;
 return;
/* ==== EC626 EB8E:0D46 cmd_6E */
void cmd_6E(undefined2 param_1)
 
 word_6E_curves = param_1;
 puVar5 = auStackY_132 + 0x81;
 puVar4 = &param_1;
 COPYWORDS(0x14);
 dump_focus_curves(in_stack_0000ffd0,in_stack_0000ffd2);
 return;
/* ==== EC656 EB8E:0D76 cmd_6F_version */
void cmd_6F_version(undefined2 param_1)
 
 word_6F_version = param_1;
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x21,2,0x99,0x16); }
 return;
/* ==== EC694 EB8E:0DB4 rx_70_70 */
undefined2 rx_70_70(void)
 return 0x40;
/* ==== EC6A0 EB8E:0DC0 rx_71_LV */
undefined2 rx_71_LV(void)
 return 0x40;
/* ==== EC6AC EB8E:0DCC rx_72_line_scan_speed */
void rx_72_line_scan_speed(char param_1,uint param_2)
 if (param_1 == '\0') {
  word_7200_X_ray_scan = param_2 & 0xff;
  return; }
 if (param_1 == '\x04') {
  word_7204_line_scan = param_2; }
 return;
/* ==== EC6E4 EB8E:0E04 rx_73_PCD */
undefined2 rx_73_PCD(void)
 return 0x40;
/* ==== EC6F0 EB8E:0E10 rx_74_74 */
undefined2 rx_74_74(void)
 return 0x40;
/* ==== EC6FC EB8E:0E1C rx_75_ext_scan_unit */
undefined2 rx_75_ext_scan_unit(void)
 return 0x40;
/* ==== EC708 EB8E:0E28 rx_76_DMASW */
undefined2 rx_76_DMASW(void)
 return 0x40;
/* ==== EC714 EB8E:0E34 rx_77_77 */
undefined2 rx_77_77(void)
 return 0x40;
/* ==== EC720 EB8E:0E40 rx_78_stage_type */
void rx_78_stage_type(uint param_1)
 st_78_zsensor_type = param_1 & 0xf;
 return;
/* ==== EC736 EB8E:0E56 rx_79_none */
undefined2 rx_79_none(void)
 return 0x40;
/* ==== EC742 EB8E:0E62 rx_7A_none */
undefined2 rx_7A_none(void)
 return 0x40;
/* ==== EC74E EB8E:0E6E rx_7B_none */
undefined2 rx_7B_none(void)
 return 0x40;
/* ==== EC75A EB8E:0E7A rx_7C_none */
undefined2 rx_7C_none(void)
 return 0x40;
/* ==== EC766 EB8E:0E86 rx_7D_none */
undefined2 rx_7D_none(void)
 return 0x40;
/* ==== EC772 EB8E:0E92 rx_7E_none */
undefined2 rx_7E_none(void)
 return 0x40;
/* ==== EC77E EB8E:0E9E rx_7F_none */
undefined2 rx_7F_none(void)
 return 0x40;
/* ==== EC78A EB8E:0EAA rx_80_kV */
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
/* ==== EC7D0 EB8E:0EF0 rx_81_filament */
void rx_81_filament(undefined2 param_1)
 word_81_filament = param_1;
 return;
/* ==== EC7E2 EB8E:0F02 rx_82_bias_coarse */
void rx_82_bias_coarse(undefined2 param_1)
 word_82_bias_coarse = param_1;
 return;
/* ==== EC7F4 EB8E:0F14 rx_83_bias_fine */
void rx_83_bias_fine(undefined2 param_1)
 word_83_bias_fine = param_1;
 return;
/* ==== EC806 EB8E:0F26 rx_84_tilt_X */
void rx_84_tilt_X(undefined2 param_1)
 word_84_tilt_X = param_1;
 return;
/* ==== EC818 EB8E:0F38 rx_85_shift_X */
void rx_85_shift_X(undefined2 param_1)
 word_85_shift_X = param_1;
 return;
/* ==== EC82A EB8E:0F4A rx_86_tilt_Y */
void rx_86_tilt_Y(undefined2 param_1)
 word_86_tilt_Y = param_1;
 return;
/* ==== EC83C EB8E:0F5C rx_87_shift_Y */
void rx_87_shift_Y(undefined2 param_1)
 word_87_shift_Y = param_1;
 return;
/* ==== EC84E EB8E:0F6E rx_88_CL */
void rx_88_CL(undefined2 param_1,undefined2 param_2)
 word_88_CL = param_2;
 CL = param_2;
 return;
/* ==== EC86C EB8E:0F8C rx_89_OL */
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
/* ==== EC8B0 EB8E:0FD0 rx_8A_stig_X */
void rx_8A_stig_X(undefined2 param_1,undefined2 param_2)
 word_8A_stig_X = param_2;
 return;
/* ==== EC8C2 EB8E:0FE2 rx_8B_stig_Y */
void rx_8B_stig_Y(undefined2 param_1,undefined2 param_2)
 word_8B_stig_Y = param_2;
 return;
/* ==== EC8D4 EB8E:0FF4 rx_8C_dyn_focus_amount */
void rx_8C_dyn_focus_amount(uint param_1,undefined2 param_2)
 word_8C_dyn_focus_amount = param_1;
 eos_dynamic_focus_amount_shadow(param_1);
 return;
/* ==== EC8F4 EB8E:1014 rx_8D_magnification */
void rx_8D_magnification(undefined2 param_1)
 word_8D_magnification = param_1;
 return;
/* ==== EC906 EB8E:1026 rx_8E_image_shift_X */
void rx_8E_image_shift_X(undefined2 param_1)
 word_8E_image_shift_X = param_1;
 return;
/* ==== EC918 EB8E:1038 rx_8F_image_shift_Y */
void rx_8F_image_shift_Y(undefined2 param_1)
 word_8F_image_shift_Y = param_1;
 return;
/* ==== EC92A EB8E:104A rx_90_AFC */
void rx_90_AFC(undefined2 param_1,undefined2 param_2)
 word_90_AFC = param_2;
 return;
/* ==== EC93C EB8E:105C rx_91_AFC_align_X */
void rx_91_AFC_align_X(undefined2 param_1)
 word_91_AFC_align_X = param_1;
 return;
/* ==== EC94E EB8E:106E rx_92_AFC_align_Y */
void rx_92_AFC_align_Y(undefined2 param_1)
 word_92_AFC_align_Y = param_1;
 return;
/* ==== EC960 EB8E:1080 rx_93_none */
undefined2 rx_93_none(void)
 return 0x40;
/* ==== EC96C EB8E:108C rx_94_scan_rotation */
void rx_94_scan_rotation(int param_1,uint param_2)
 word_94_scan_rotation = param_2;
 eos_scan_rotation_shadow(param_1,param_2);
 return;
/* ==== EC98C EB8E:10AC rx_95_contrast */
void rx_95_contrast(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x10d1)) {
  case 0xec9df:
   word_95_TOPO = param_2;
   return;
  case 0xec9ea:
   word_95_other_signals = param_2;
   return;
  case 0xec9f5:
   word_96_by_signal_p2 = param_2;
   return;
  case 0xeca00:
   word_96_by_signal_p4 = param_2;
   return; } }
 word_95_by_signal = param_2;
 return;
/* ==== ECA16 EB8E:1136 rx_96_brightness */
void rx_96_brightness(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x115b)) {
  case 0xeca69:
   word_96_TOPO = param_2;
   return;
  case 0xeca74:
   word_95_by_signal_p4 = param_2;
   return;
  case 0xeca7f:
   word_95_by_signal_p6 = param_2;
   return;
  case 0xeca8a:
   word_95_by_signal_p8 = param_2;
   return; } }
 word_96_by_signal = param_2;
 return;
/* ==== ECAA0 EB8E:11C0 rx_97_shadow_contrast */
void rx_97_shadow_contrast(undefined2 param_1,int param_2)
 
 word_97_shadow_contrast = param_2;
 piVar3 = (int *)0x11e6;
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
  case 0xecaee:
   word_9700_level = 0;
   return;
  case 0xecaf8:
   word_9700_level = 1;
   return;
  case 0xecb02:
   word_9700_level = 2;
   return;
  case 0xecb0c:
   word_9700_level = 3;
   return;
  case 0xecb16:
   word_9700_level = 4;
   return;
  case 0xecb20:
   word_9700_level = 5;
   return;
  case 0xecb2a:
   word_9700_level = 6;
   return;
  case 0xecb34:
   word_9700_level = 7;
   return;
  case 0xecb3e:
   word_9700_level = 8;
   return;
  case 0xecb48:
   word_9700_level = 9; } }
 return;
/* ==== ECB52 EB8E:1272 rx_98_COMPO_brightness */
void rx_98_COMPO_brightness(undefined2 param_1,undefined2 param_2)
 word_98_COMPO_brightness = param_2;
 return;
/* ==== ECB64 EB8E:1284 rx_99_area_X */
void rx_99_area_X(int param_1,undefined2 param_2)
 if (param_1 == 0x1900) {
  word_99_area_X = param_2;
  return; }
 word_9901 = param_2;
 return;
/* ==== ECB84 EB8E:12A4 rx_9A_area_Y */
void rx_9A_area_Y(int param_1,undefined2 param_2)
 if (param_1 == 0x1a00) {
  word_9A_area_Y = param_2;
  return; }
 word_9A01 = param_2;
 return;
/* ==== ECBA4 EB8E:12C4 rx_9B_none */
undefined2 rx_9B_none(void)
 return 0x40;
/* ==== ECBB0 EB8E:12D0 rx_9C_none */
undefined2 rx_9C_none(void)
 return 0x40;
/* ==== ECBBC EB8E:12DC rx_9D_none */
undefined2 rx_9D_none(void)
 return 0x40;
/* ==== ECBC8 EB8E:12E8 rx_9E_none */
undefined2 rx_9E_none(void)
 return 0x40;
/* ==== ECBD4 EB8E:12F4 rx_9F_none */
undefined2 rx_9F_none(void)
 return 0x40;
/* ==== ECBE0 EB8E:1300 get_rx_55_chain_options */
undefined2 get_rx_55_chain_options(void)
 return st_55_options;
/* ==== ECBF0 EB8E:1310 get_rx_00_kV */
uint get_rx_00_kV(void)
 return word_00_kV & 0xff;
/* ==== ECC02 EB8E:1322 get_rx_01_filament */
uint get_rx_01_filament(void)
 return word_01_filament & 0xff;
/* ==== ECC14 EB8E:1334 get_rx_02_bias_coarse */
uint get_rx_02_bias_coarse(void)
 return word_02_bias_coarse & 0xff;
/* ==== ECC26 EB8E:1346 get_rx_03_bias_fine */
uint get_rx_03_bias_fine(void)
 return word_03_bias_fine & 0xff;
/* ==== ECC38 EB8E:1358 get_rx_04_tilt_X */
uint get_rx_04_tilt_X(void)
 return word_04_tilt_X & 0xff;
/* ==== ECC4A EB8E:136A get_rx_05_shift_X */
uint get_rx_05_shift_X(void)
 return word_05_shift_X & 0xff;
/* ==== ECC5C EB8E:137C get_rx_06_tilt_Y */
uint get_rx_06_tilt_Y(void)
 return word_06_tilt_Y & 0xff;
/* ==== ECC6E EB8E:138E get_rx_07_shift_Y */
uint get_rx_07_shift_Y(void)
 return word_07_shift_Y & 0xff;
/* ==== ECC80 EB8E:13A0 get_rx_08_CL */
undefined2 get_rx_08_CL(void)
 return word_08_CL;
/* ==== ECC90 EB8E:13B0 get_rx_09_OL */
undefined2 get_rx_09_OL(void)
 return word_09_OL;
/* ==== ECCA0 EB8E:13C0 get_rx_0A_stig_X */
undefined2 get_rx_0A_stig_X(void)
 return word_0A_stig_X;
/* ==== ECCB0 EB8E:13D0 get_rx_0B_stig_Y */
undefined2 get_rx_0B_stig_Y(void)
 return word_0B_stig_Y;
/* ==== ECCC0 EB8E:13E0 get_rx_0C_dyn_focus_amount */
uint get_rx_0C_dyn_focus_amount(void)
 return word_0C_dyn_focus_amount & 0xff;
/* ==== ECCD2 EB8E:13F2 get_rx_0D_magnification */
uint get_rx_0D_magnification(void)
 return word_0D_magnification & 0xff;
/* ==== ECCE4 EB8E:1404 get_rx_0E_image_shift_X */
uint get_rx_0E_image_shift_X(void)
 return word_0E_image_shift_X & 0xff;
/* ==== ECCF6 EB8E:1416 get_rx_0F_image_shift_Y */
uint get_rx_0F_image_shift_Y(void)
 return word_0F_image_shift_Y & 0xff;
/* ==== ECD08 EB8E:1428 get_rx_10_AFC */
undefined2 get_rx_10_AFC(void)
 return word_10_AFC;
/* ==== ECD18 EB8E:1438 get_rx_11_AFC_align_X */
uint get_rx_11_AFC_align_X(void)
 return word_11_AFC_align_X & 0xff;
/* ==== ECD2A EB8E:144A get_rx_12_AFC_align_Y */
uint get_rx_12_AFC_align_Y(void)
 return word_12_AFC_align_Y & 0xff;
/* ==== ECD3C EB8E:145C empty_ECD3C */
undefined2 empty_ECD3C(void)
 return 0;
/* ==== ECD4A EB8E:146A get_rx_14_scan_rotation */
undefined2 get_rx_14_scan_rotation(void)
 return word_14_scan_rotation;
/* ==== ECD5A EB8E:147A get_rx_15_contrast */
undefined2 get_rx_15_contrast(void)
 return word_15_contrast;
/* ==== ECD6A EB8E:148A get_rx_16_brightness */
undefined2 get_rx_16_brightness(void)
 return word_16_brightness;
/* ==== ECD7A EB8E:149A get_rx_17_shadow_contrast */
undefined2 get_rx_17_shadow_contrast(void)
 return word_17_shadow_contrast;
/* ==== ECD8A EB8E:14AA get_rx_18_COMPO_brightness */
undefined2 get_rx_18_COMPO_brightness(void)
 return word_18_COMPO_brightness;
/* ==== ECD9A EB8E:14BA get_rx_19_area_X */
undefined2 get_rx_19_area_X(void)
 return word_19_area_X;
/* ==== ECDAA EB8E:14CA get_rx_1A_area_Y */
undefined2 get_rx_1A_area_Y(void)
 return word_1A_area_Y;
/* ==== ECDBA EB8E:14DA get_rx_1B_ACB_target */
uint get_rx_1B_ACB_target(void)
 return word_1B_ACB_target + word_1B_brightness_level & 0xff;
/* ==== ECDD0 EB8E:14F0 empty_ECDD0 */
undefined2 empty_ECDD0(void)
 return 0;
/* ==== ECDDE EB8E:14FE get_BEI_tables */
void get_BEI_tables(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&BEI_tables;
 COPYWORDS(0x16);
 return;
/* ==== ECE00 EB8E:1520 get_rx_1D_WD_correction */
undefined2 get_rx_1D_WD_correction(void)
 return word_1D_WD_correction;
/* ==== ECE10 EB8E:1530 get_rx_1E */
undefined2 get_rx_1E(void)
 return word_1E_service;
/* ==== ECE20 EB8E:1540 get_rx_1F */
undefined2 get_rx_1F(void)
 return word_1F_tables;
/* ==== ECE30 EB8E:1550 get_kV_change_mode */
undefined2 get_kV_change_mode(void)
 return st_3E_kV_mode;
/* ==== ECE40 EB8E:1560 get_HT_state */
uint get_HT_state(void)
 return st_40_HT & 0xf;
/* ==== ECE52 EB8E:1572 get_41 */
uint get_41(void)
 return st_41 & 0xff;
/* ==== ECE64 EB8E:1584 get_rx_42_pump */
uint get_rx_42_pump(void)
 return word_42_pump & 0xff;
/* ==== ECE76 EB8E:1596 get_rx_43_vent */
uint get_rx_43_vent(void)
 return word_43_vent & 0xff;
/* ==== ECE88 EB8E:15A8 get_vacuum_mode */
uint get_vacuum_mode(void)
 return st_44_vacuum_mode & 0xf;
/* ==== ECE9A EB8E:15BA get_rx_45_airlock_pump */
uint get_rx_45_airlock_pump(void)
 return word_45_airlock_pump & 0xff;
/* ==== ECEAC EB8E:15CC get_rx_46_airlock_vent */
uint get_rx_46_airlock_vent(void)
 return word_46_airlock_vent & 0xff;
/* ==== ECEBE EB8E:15DE get_kV_change_state */
uint get_kV_change_state(void)
 return st_47_kV_change & 0xf;
/* ==== ECED0 EB8E:15F0 get_rx_48_lens_reset */
uint get_rx_48_lens_reset(void)
 return word_48_lens_reset & 0xff;
/* ==== ECEE2 EB8E:1602 get_rx_49_focus_wobbler */
uint get_rx_49_focus_wobbler(void)
 return word_49_focus_wobbler & 0xff;
/* ==== ECEF4 EB8E:1614 get_dynamic_focus_state */
uint get_dynamic_focus_state(void)
 return word_4A_dynamic_focus & 0xf;
/* ==== ECF06 EB8E:1626 get_rx_4B_scan_mode */
uint get_rx_4B_scan_mode(void)
 return word_4B_scan_mode & 0xff;
/* ==== ECF18 EB8E:1638 get_rx_4C_image_move */
uint get_rx_4C_image_move(void)
 return word_4C_image_move & 0xff;
/* ==== ECF2A EB8E:164A get_rx_4D_AFC_sweep */
uint get_rx_4D_AFC_sweep(void)
 return word_4D_AFC_sweep & 0xff;
/* ==== ECF3C EB8E:165C get_rx_4E_4E */
uint get_rx_4E_4E(void)
 return word_4E_4E & 0xf;
/* ==== ECF4E EB8E:166E get_signal */
uint get_signal(void)
 return st_4F_signal & 0x1f;
/* ==== ECF60 EB8E:1680 get_rx_50_shadow */
uint get_rx_50_shadow(void)
 return word_50_shadow & 0xf;
/* ==== ECF72 EB8E:1692 get_rx_51_BEI_gain */
uint get_rx_51_BEI_gain(void)
 return word_51_BEI_gain & 0xf;
/* ==== ECF84 EB8E:16A4 get_rx_52_acb */
uint get_rx_52_acb(void)
 return word_52_acb & 0xff;
/* ==== ECF96 EB8E:16B6 get_rx_53_afd */
uint get_rx_53_afd(void)
 return word_53_afd & 0xff;
/* ==== ECFA8 EB8E:16C8 get_rx_54_asd */
uint get_rx_54_asd(void)
 return word_54_asd & 0xff;
/* ==== ECFBA EB8E:16DA get_55_options */
uint get_55_options(void)
 return st_55_options & 0xff;
/* ==== ECFCC EB8E:16EC get_rx_56_freeze */
uint get_rx_56_freeze(void)
 return word_56_freeze & 0xff;
/* ==== ECFDE EB8E:16FE get_rx_57_mains */
uint get_rx_57_mains(void)
 return word_57_mains & 0xf;
/* ==== ECFF0 EB8E:1710 get_rx_58_stig_reset */
uint get_rx_58_stig_reset(void)
 return word_58_stig_reset & 0xff;
/* ==== ED002 EB8E:1722 get_line_scan_state */
uint get_line_scan_state(void)
 return st_59_line_scan & 0xf;
/* ==== ED014 EB8E:1734 get_rx_5A_external_scan */
uint get_rx_5A_external_scan(void)
 return word_5A_external_scan & 0xff;
/* ==== ED026 EB8E:1746 empty_ED026 */
undefined2 empty_ED026(void)
 return 0;
/* ==== ED034 EB8E:1754 get_rx_5C_polarity */
uint get_rx_5C_polarity(void)
 return st_5C_polarity & 0xf;
/* ==== ED046 EB8E:1766 empty_ED046 */
undefined2 empty_ED046(void)
 return 1;
/* ==== ED056 EB8E:1776 get_rx_5E_chain */
uint get_rx_5E_chain(void)
 return word_5E_chain & 3;
/* ==== ED068 EB8E:1788 empty_ED068 */
undefined2 empty_ED068(void)
 return 1;
/* ==== ED078 EB8E:1798 get_rx_60_kV_start */
uint get_rx_60_kV_start(void)
 return word_60_kV_start & 0xff;
/* ==== ED08A EB8E:17AA get_rx_61_filament_test */
uint get_rx_61_filament_test(void)
 return word_61_filament_test & 0xff;
/* ==== ED09C EB8E:17BC get_rx_62_load_current */
uint get_rx_62_load_current(void)
 return word_62_load_current & 0xff;
/* ==== ED0AE EB8E:17CE get_rx_63_vacuum_state */
uint get_rx_63_vacuum_state(void)
 return word_63_vacuum_state & 0xff;
/* ==== ED0C0 EB8E:17E0 get_rx_64_vacuum_fault */
uint get_rx_64_vacuum_fault(void)
 return word_64_vacuum_fault & 0xff;
/* ==== ED0D2 EB8E:17F2 empty_ED0D2 */
undefined2 empty_ED0D2(void)
 return 1;
/* ==== ED0E2 EB8E:1802 empty_ED0E2 */
undefined2 empty_ED0E2(void)
 return 1;
/* ==== ED0F2 EB8E:1812 empty_ED0F2 */
undefined2 empty_ED0F2(void)
 return 1;
/* ==== ED102 EB8E:1822 get_rx_72_line_scan_speed (no caller found) */
undefined2 get_rx_72_line_scan_speed(void)
 return word_7200_X_ray_scan;
/* ==== ED112 EB8E:1832 get_line_scan_speed */
undefined2 get_line_scan_speed(void)
 return word_7204_line_scan;
/* ==== ED122 EB8E:1842 get_rx_72_other (no caller found) */
undefined2 get_rx_72_other(void)
 return word_72_other;
/* ==== ED132 EB8E:1852 empty_ED132 */
undefined2 empty_ED132(void)
 return 1;
/* ==== ED142 EB8E:1862 empty_ED142 */
undefined2 empty_ED142(void)
 return 1;
/* ==== ED152 EB8E:1872 empty_ED152 */
undefined2 empty_ED152(void)
 return 1;
/* ==== ED162 EB8E:1882 empty_ED162 */
undefined2 empty_ED162(void)
 return 1;
/* ==== ED172 EB8E:1892 empty_ED172 */
undefined2 empty_ED172(void)
 return 1;
/* ==== ED182 EB8E:18A2 get_rx_78_stage_type */
uint get_rx_78_stage_type(void)
 return st_78_zsensor_type & 0xf;
/* ==== ED194 EB8E:18B4 empty_ED194 */
undefined2 empty_ED194(void)
 return 1;
/* ==== ED1A4 EB8E:18C4 empty_ED1A4 */
undefined2 empty_ED1A4(void)
 return 1;
/* ==== ED1B4 EB8E:18D4 empty_ED1B4 */
undefined2 empty_ED1B4(void)
 return 1;
/* ==== ED1C4 EB8E:18E4 empty_ED1C4 */
undefined2 empty_ED1C4(void)
 return 1;
/* ==== ED1D4 EB8E:18F4 empty_ED1D4 */
undefined2 empty_ED1D4(void)
 return 1;
/* ==== ED1E4 EB8E:1904 empty_ED1E4 */
undefined2 empty_ED1E4(void)
 return 1;
/* ==== ED1F4 EB8E:1914 empty_ED1F4 */
undefined2 empty_ED1F4(void)
 return 1;
/* ==== ED204 EB8E:1924 get_rx_80_kV */
uint get_rx_80_kV(void)
 return word_80_kV & 0xff;
/* ==== ED216 EB8E:1936 get_rx_81_filament */
uint get_rx_81_filament(void)
 return word_81_filament & 0xff;
/* ==== ED228 EB8E:1948 get_rx_82_bias_coarse */
uint get_rx_82_bias_coarse(void)
 return word_82_bias_coarse & 0xff;
/* ==== ED23A EB8E:195A get_rx_83_bias_fine */
uint get_rx_83_bias_fine(void)
 return word_83_bias_fine & 0xff;
/* ==== ED24C EB8E:196C get_rx_84_tilt_X */
uint get_rx_84_tilt_X(void)
 return word_84_tilt_X & 0xff;
/* ==== ED25E EB8E:197E get_rx_85_shift_X */
uint get_rx_85_shift_X(void)
 return word_85_shift_X & 0xff;
/* ==== ED270 EB8E:1990 get_rx_86_tilt_Y */
uint get_rx_86_tilt_Y(void)
 return word_86_tilt_Y & 0xff;
/* ==== ED282 EB8E:19A2 get_rx_87_shift_Y */
uint get_rx_87_shift_Y(void)
 return word_87_shift_Y & 0xff;
/* ==== ED294 EB8E:19B4 get_rx_88_CL */
undefined2 get_rx_88_CL(void)
 return word_88_CL;
/* ==== ED2A4 EB8E:19C4 get_rx_89_OL */
undefined2 get_rx_89_OL(void)
 return word_89_OL;
/* ==== ED2B4 EB8E:19D4 get_rx_8A_stig_X */
undefined2 get_rx_8A_stig_X(void)
 return word_8A_stig_X;
/* ==== ED2C4 EB8E:19E4 get_rx_8B_stig_Y */
undefined2 get_rx_8B_stig_Y(void)
 return word_8B_stig_Y;
/* ==== ED2D4 EB8E:19F4 get_rx_8C_dyn_focus_amount */
uint get_rx_8C_dyn_focus_amount(void)
 return word_8C_dyn_focus_amount & 0xff;
/* ==== ED2E6 EB8E:1A06 get_rx_8D_magnification */
uint get_rx_8D_magnification(void)
 return word_8D_magnification & 0xff;
/* ==== ED2F8 EB8E:1A18 get_rx_8E_image_shift_X */
uint get_rx_8E_image_shift_X(void)
 return word_8E_image_shift_X & 0xff;
/* ==== ED30A EB8E:1A2A get_rx_8F_image_shift_Y */
uint get_rx_8F_image_shift_Y(void)
 return word_8F_image_shift_Y & 0xff;
/* ==== ED31C EB8E:1A3C get_rx_90_AFC */
undefined2 get_rx_90_AFC(void)
 return word_90_AFC;
/* ==== ED32C EB8E:1A4C get_rx_91_AFC_align_X */
uint get_rx_91_AFC_align_X(void)
 return word_91_AFC_align_X & 0xff;
/* ==== ED33E EB8E:1A5E get_rx_92_AFC_align_Y */
uint get_rx_92_AFC_align_Y(void)
 return word_92_AFC_align_Y & 0xff;
/* ==== ED350 EB8E:1A70 empty_ED350 */
undefined2 empty_ED350(void)
 return 0;
/* ==== ED35E EB8E:1A7E get_rx_94_scan_rotation */
undefined2 get_rx_94_scan_rotation(void)
 return word_94_scan_rotation;
/* ==== ED36E EB8E:1A8E get_rx_95_contrast */
undefined2 get_rx_95_contrast(void)
          /* WARNING: Switch is manually overridden */
 switch(0xe7f0a) {
 case 0xed3bb:
  return word_95_TOPO;
 case 0xed3c3:
  return word_95_other_signals;
 case 0xed3cb:
  return word_96_by_signal_p2;
 case 0xed3d3:
  return word_96_by_signal_p4;
 case 0xed3db:
  return word_95_by_signal; }
/* ==== ED3E4 EB8E:1B04 get_rx_96_brightness */
undefined2 get_rx_96_brightness(void)
          /* WARNING: Switch is manually overridden */
 switch(0xe2009) {
 case 0xed431:
  return word_96_TOPO;
 case 0xed439:
  return word_95_by_signal_p4;
 case 0xed441:
  return word_95_by_signal_p6;
 case 0xed449:
  return word_95_by_signal_p8;
 case 0xed451:
  return word_96_by_signal; }
/* ==== ED45A EB8E:1B7A get_rx_97_shadow_contrast */
undefined2 get_rx_97_shadow_contrast(void)
 return word_97_shadow_contrast;
/* ==== ED46A EB8E:1B8A get_shadow_level */
uint get_shadow_level(void)
 return word_9700_level & 0xf;
/* ==== ED47C EB8E:1B9C get_rx_98_COMPO_brightness */
undefined2 get_rx_98_COMPO_brightness(void)
 return word_98_COMPO_brightness;
/* ==== ED48C EB8E:1BAC get_rx_99_area_X */
undefined2 get_rx_99_area_X(void)
 return word_99_area_X;
/* ==== ED49C EB8E:1BBC empty_ED49C */
undefined2 empty_ED49C(void)
 return 0;
/* ==== ED4AA EB8E:1BCA empty_ED4AA */
undefined2 empty_ED4AA(void)
 return 0;
/* ==== ED4B8 EB8E:1BD8 empty_ED4B8 */
undefined2 empty_ED4B8(void)
 return 0;
/* ==== ED4C6 EB8E:1BE6 empty_ED4C6 */
undefined2 empty_ED4C6(void)
 return 0;
/* ==== ED4D4 EB8E:1BF4 empty_ED4D4 */
undefined2 empty_ED4D4(void)
 return 0;
/* ==== ED4E2 EB8E:1C02 get_rx_9A_area_Y */
undefined2 get_rx_9A_area_Y(void)
 return word_9A_area_Y;
/* ==== ED4F2 EB8E:1C12 svc_1F00_empty */
undefined2 svc_1F00_empty(void)
 return 0x40;
/* ==== ED4FE EB8E:1C1E svc_1F01_empty */
undefined2 svc_1F01_empty(void)
 return 0x40;
/* ==== ED50A EB8E:1C2A svc_1F02_empty */
undefined2 svc_1F02_empty(void)
 return 0x40;
/* ==== ED516 EB8E:1C36 empty_ED516 (no caller found) */
undefined2 empty_ED516(void)
 return 0x40;
/* ==== ED522 EB8E:1C42 empty_ED522 (no caller found) */
undefined2 empty_ED522(void)
 return 0x40;
/* ==== ED52E EB8E:1C4E empty_ED52E (no caller found) */
undefined2 empty_ED52E(void)
 return 0x40;
/* ==== ED53A EB8E:1C5A empty_ED53A (no caller found) */
undefined2 empty_ED53A(void)
 return 0x40;
/* ==== ED546 EB8E:1C66 empty_ED546 (no caller found) */
undefined2 empty_ED546(void)
 return 0x40;
/* ==== ED552 EB8E:1C72 empty_ED552 (no caller found) */
undefined2 empty_ED552(void)
 return 0x40;
/* ==== ED55E EB8E:1C7E empty_ED55E (no caller found) */
undefined2 empty_ED55E(void)
 return 0x40;
/* ==== ED56A EB8E:1C8A empty_ED56A (no caller found) */
undefined2 empty_ED56A(void)
 return 0x40;
/* ==== ED576 EB8E:1C96 empty_ED576 (no caller found) */
undefined2 empty_ED576(void)
 return 0x40;
/* ==== ED582 EB8E:1CA2 empty_ED582 (no caller found) */
undefined2 empty_ED582(void)
 return 0x40;
/* ==== ED58E EB8E:1CAE empty_ED58E (no caller found) */
undefined2 empty_ED58E(void)
 return 0x40;
/* ==== ED59A EB8E:1CBA empty_ED59A (no caller found) */
undefined2 empty_ED59A(void)
 return 0x40;
/* ==== ED5A6 EB8E:1CC6 svc_1E05_empty */
undefined2 svc_1E05_empty(void)
 return 0x40;
/* ==== ED5B2 EB8E:1CD2 svc_1E06_empty */
undefined2 svc_1E06_empty(void)
 return 0x40;
/* ==== ED5BE EB8E:1CDE svc_1E07_empty */
undefined2 svc_1E07_empty(void)
 return 0x40;
/* ==== ED5CA EB8E:1CEA empty_ED5CA (no caller found) */
undefined2 empty_ED5CA(void)
 return 0x40;
/* ==== ED5D6 EB8E:1CF6 empty_ED5D6 (no caller found) */
undefined2 empty_ED5D6(void)
 return 0x40;
/* ==== ED5E2 EB8E:1D02 empty_ED5E2 (no caller found) */
undefined2 empty_ED5E2(void)
 return 0x40;
/* ==== ED5EE EB8E:1D0E empty_ED5EE (no caller found) */
undefined2 empty_ED5EE(void)
 return 0x40;
/* ==== ED5FA EB8E:1D1A svc_1E0C_empty */
undefined2 svc_1E0C_empty(void)
 return 0x40;
/* ==== ED606 EB8E:1D26 svc_1E0D_empty */
undefined2 svc_1E0D_empty(void)
 return 0x40;
/* ==== ED612 EB8E:1D32 svc_1E0E_empty */
undefined2 svc_1E0E_empty(void)
 return 0x40;
/* ==== ED61E EB8E:1D3E svc_1E0F_empty */
undefined2 svc_1E0F_empty(void)
 return 0x40;
/* ==== ED62A ED62:000A report_calibration */
void report_calibration(void)
 
 if (report_ticks_1E07 != 0) {
  report_ticks_1E07 = report_ticks_1E07 + -1;
  return; }
 local_3 = -1;
 while (local_3 != '\0') {
  working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3));
  fp_store_f_local(in_stack_0000fff2,in_stack_0000fff4);
  uVar2 = fp_to_int();
  in_stack_0000fff4 = (u16)uVar2;
  in_stack_0000fff2 = 0x1e87;
  local_3 = send_2_words(0x87,(char)uVar2); }
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_video_zero();
  local_3 = send_2_words(0x87,(char)uVar1); }
 report_ticks_1E07 = 0x32;
 return;
/* ==== ED6B0 ED62:0090 set_video_zero */
void set_video_zero(undefined2 param_1)
 video_zero = param_1;
 return;
/* ==== ED6C2 ED62:00A2 get_video_zero */
undefined2 get_video_zero(void)
 return video_zero;
/* ==== ED6D2 ED62:00B2 store_video_offset */
void store_video_offset(undefined1 param_1)
 video_dac_offset = param_1;
 return;
/* ==== ED6E4 ED62:00C4 get_video_offset */
undefined1 get_video_offset(void)
 return video_dac_offset;
/* ==== ED6F4 ED62:00D4 store_video_gain */
void store_video_gain(undefined1 param_1)
 video_dac_gain = param_1;
 return;
/* ==== ED706 ED62:00E6 get_video_gain */
undefined1 get_video_gain(void)
 return video_dac_gain;
/* ==== ED716 ED62:00F6 store_zsensor_offset */
void store_zsensor_offset(undefined1 param_1)
 z_dac_offset = param_1;
 return;
/* ==== ED728 ED62:0108 get_zsensor_offset */
undefined1 get_zsensor_offset(void)
 return z_dac_offset;
/* ==== ED738 ED62:0118 store_zsensor_gain */
void store_zsensor_gain(undefined1 param_1)
 z_dac_gain = param_1;
 return;
/* ==== ED74A ED62:012A get_zsensor_gain */
undefined1 get_zsensor_gain(void)
 return z_dac_gain;
/* ==== ED75A ED62:013A measure_video_zero */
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
/* ==== ED82C ED62:020C svc_1E06_video_dac */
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
/* ==== ED8FE ED62:02DE svc_1E05_z_dac */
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
  working_distance_mm((uint *)C22(unaff_SS,local_e + -3));
  fp_store_f_local((uint *)puVar2,(int)((ulong)puVar2 >> 0x10));
  uVar1 = fp_to_int();
  local_8 = (u16)uVar1;
  local_9 = -1;
  while (local_9 != '\0') {
   local_9 = send_2_words(0x87,(char)local_8); } }
 return 0;
/* ==== ED9E6 ED62:03C6 get_1E07_running */
undefined1 get_1E07_running(void)
 return report_1E07_on;
/* ==== ED9F6 ED62:03D6 svc_1E07_reports */
void svc_1E07_reports(undefined2 param_1,undefined2 param_2)
 if (param_2._1_1_ == '\0') {
  start_timer0_reports(8,0xe05b);
  report_1E07_on = 1;
  return; }
 if (param_2._1_1_ == '\x01') {
  stop_timeout();
  report_1E07_on = 0;
  return; }
 return;
/* ==== EDA34 ED62:0414 store_AFC_alignment_default */
void store_AFC_alignment_default(undefined2 param_1,uint param_2,undefined1 param_3,undefined1 param_4)
 
 if ((param_2 & 0xff00) == 0) {
  iVar1 = (int)(param_2 & 0xff) >> 4;
  *(u8 *)(iVar1 * 3 + (uint)((byte)param_2 & 0xf) + 0x480a) = param_3;
  *(u8 *)(iVar1 * 3 + (uint)((byte)param_2 & 0xf) + 0x4814) = param_4;
  AFC_align_last_X = param_3;
  AFC_align_last_Y = param_4; }
 return;
/* ==== EDABA ED62:049A set_stig_default */
void set_stig_default(undefined2 param_1,uint param_2,undefined2 param_3,undefined2 param_4)
 
 if ((param_2 & 0xff00) == 0) {
  iVar1 = (int)(param_2 & 0xff) >> 4;
  *(u16 *)(iVar1 * 0xe + (uint)((byte)param_2 & 0xf) * 2 + 0x472a) = param_3;
  *(u16 *)(iVar1 * 0xe + (uint)((byte)param_2 & 0xf) * 2 + 0x479a) = param_4; }
 return;
/* ==== EDB26 ED62:0506 stig_default_for_kV_WD */
undefined2 stig_default_for_kV_WD(void)
 
 uVar5 = 0xed62;
 uVar4 = 0xdb49;
 uVar1 = get_rx_80_kV();
 working_distance_mm((u16 *)C22(unaff_SS,local_10 + -3));
 fp_store_f_local(uVar4,uVar5);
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
       if ((uVar1 < 0x34) || (0x40 < uVar1)) goto LAB_e000_dbef;
       local_7 = 7; }
      else {
       local_7 = 6; } }
     else {
      local_7 = 5; } }
    else {
     local_7 = 4; } }
   else {
LAB_e000_dbef:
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
     goto LAB_e000_dc69; }
    if ((0x25 < uVar2) && (uVar2 < 0x2d)) {
     local_8 = 5;
     goto LAB_e000_dc69; }
    if ((0x2c < uVar2) && (uVar2 < 0x3d)) {
     local_8 = 6;
     goto LAB_e000_dc69; } }
   local_8 = 3; }
  else {
   local_8 = 2; } }
 else {
  local_8 = 1; }
LAB_e000_dc69:
 return *(u16 *)((uint)local_7 * 0xe + (uint)local_8 * 2 + 0x472a);
/* ==== EDCAA ED62:068A measure_swing_4 */
/* WARNING: Removing unreachable block (ram,0x000edd63) */
ulong near measure_swing_4(void)
 
 local_8 = 0;
 local_6 = 0;
 iVar2 = request_io_bus();
 if ((iVar2 == 1) && (uVar3 = auto_allowed(), (char)uVar3 == '\x01')) {
  for (local_4 = 0; local_4 < 4; local_4 = local_4 + 1) {
   scan_auto_AC();
   set_sample_clock(0,0x50);
   set_scan_pattern(0xba);
   delay_100(5);
   start_sampling();
   do {
    iVar2 = sampling_done(); } while (iVar2 == 0);
   clear_sampling_done();
   uVar4 = get_signal();
   if ((uVar4 == 0) || (uVar4 = get_signal(), 10 < uVar4)) {
    mean_peak_to_peak((uint *)(local_4 * 6 + 0x4710),0x40,0x200,0x20,(undefined *)0x4e4);
    if ((*(int *)(local_4 * 6 + 0x4712) == 0) && (*(uint *)(local_4 * 6 + 0x4710) < 0x10))
    goto LAB_e000_de4f;
    uVar4 = *(uint *)(local_4 * 6 + 0x4710);
    uVar5 = *(uint *)(local_4 * 6 + 0x4712);
    iVar2 = 4;
    do {
     uVar1 = uVar5 & 1;
     uVar5 = uVar5 >> 1;
     uVar4 = (uint)(CONCAT12(uVar1 != 0,uVar4) >> 1);
     iVar2 = iVar2 + -1; } while (iVar2 != 0);
LAB_e000_dd8a:
    bVar6 = CARRY2(local_8,uVar4);
    local_8 = local_8 + uVar4;
    local_6 = local_6 + uVar5 + (uint)bVar6; }
   else {
    uVar4 = get_signal();
    if ((uVar4 == 0) || (uVar4 = get_signal(), 10 < uVar4)) {
     mean_peak_to_peak((uint *)(local_4 * 6 + 0x4710),0x40,0x200,0x20,(undefined *)0x4e4);
     if ((*(int *)(local_4 * 6 + 0x4712) == 0) && (*(uint *)(local_4 * 6 + 0x4710) < 0x10))
     goto LAB_e000_de4f;
     uVar4 = *(uint *)(local_4 * 6 + 0x4710);
     uVar5 = *(uint *)(local_4 * 6 + 0x4712);
     iVar2 = 4;
     do {
      uVar1 = uVar5 & 1;
      uVar5 = uVar5 >> 1;
      uVar4 = (uint)(CONCAT12(uVar1 != 0,uVar4) >> 1);
      iVar2 = iVar2 + -1; } while (iVar2 != 0);
     goto LAB_e000_dd8a; }
    mean_peak_to_peak((uint *)(local_4 * 6 + 0x4710),0x40,0x200,0x20,(undefined *)0x4e4);
    if ((*(int *)(local_4 * 6 + 0x4712) != 0) || (0xf < *(uint *)(local_4 * 6 + 0x4710))) {
     uVar4 = *(uint *)(local_4 * 6 + 0x4710);
     uVar5 = *(uint *)(local_4 * 6 + 0x4712);
     iVar2 = 4;
     do {
      uVar1 = uVar5 & 1;
      uVar5 = uVar5 >> 1;
      uVar4 = (uint)(CONCAT12(uVar1 != 0,uVar4) >> 1);
      iVar2 = iVar2 + -1; } while (iVar2 != 0);
     goto LAB_e000_dd8a; }
LAB_e000_de4f:
    bVar6 = 0xfffe < local_8;
    local_8 = local_8 + 1;
    local_6 = local_6 + bVar6; } } }
 else {
  mean_peak_to_peak((uint *)0x4710,0x40,0x200,0x40,(undefined *)0x4e4);
  if ((four_readings_p2 == 0) && (four_readings < 8)) {
   local_8 = 0;
   local_6 = 0; }
  else {
   iVar2 = 3;
   local_8 = four_readings;
   local_6 = four_readings_p2;
   do {
    uVar4 = local_6 & 1;
    local_6 = local_6 >> 1;
    local_8 = (uint)(CONCAT12(uVar4 != 0,local_8) >> 1);
    iVar2 = iVar2 + -1; } while (iVar2 != 0); } }
 release_io_bus();
 send_scan_speed();
 return C22(local_6 >> 2,local_8 >> 2) & 0xffff00ff;
/* ==== EDEE6 ED62:08C6 measure_average_4 */
ulong near measure_average_4(void)
 
 local_8 = 0;
 local_6 = 0;
 iVar2 = request_io_bus();
 if (iVar2 == 1) {
  for (local_4 = 0; local_4 < 4; local_4 = local_4 + 1) {
   scan_auto_DC();
   set_sample_clock(0,0x28);
   set_scan_pattern(0xba);
   delay_100(5);
   start_sampling();
   do {
    iVar2 = sampling_done(); } while (iVar2 == 0);
   clear_sampling_done();
   average_level((uint *)(local_4 * 6 + 0x4710),0x40,0x200,(undefined *)0x560);
   if ((*(int *)(local_4 * 6 + 0x4712) == 0) && (*(uint *)(local_4 * 6 + 0x4710) < 0x200)) {
    bVar5 = 0xfffe < local_8;
    local_8 = local_8 + 1;
    local_6 = local_6 + bVar5; }
   else {
    uVar3 = *(uint *)(local_4 * 6 + 0x4710);
    uVar4 = *(uint *)(local_4 * 6 + 0x4712);
    iVar2 = 9;
    do {
     uVar1 = uVar4 & 1;
     uVar4 = uVar4 >> 1;
     uVar3 = (uint)(CONCAT12(uVar1 != 0,uVar3) >> 1);
     iVar2 = iVar2 + -1; } while (iVar2 != 0);
    bVar5 = CARRY2(local_8,uVar3);
    local_8 = local_8 + uVar3;
    local_6 = local_6 + uVar4 + (uint)bVar5; } } }
 release_io_bus();
 send_scan_speed();
 return C22(local_6 >> 2,local_8 >> 2) & 0xffff00ff;
/* ==== EDFDC ED62:09BC svc_1E0F_measure */
void svc_1E0F_measure(void)
 
 measure_swing_4();
 uVar1 = measure_average_4();
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x8f,(char)uVar1); }
 return;
/* ==== EE024 ED62:0A04 scan_until_1E20 (no caller found) */
void scan_until_1E20(void)
 
 iVar1 = request_io_bus();
 if (iVar1 == 1) {
  scan_auto_AC();
  set_sample_clock(0,0x50);
  set_scan_pattern(0xba);
  delay_100(5);
  do {
   start_sampling();
   do {
    iVar1 = sampling_done(); } while (iVar1 == 0);
   clear_sampling_done();
   get_message(local_2a,0x40); } while (local_2a[0] != 0x1e20); }
 release_io_bus();
 send_scan_speed();
 return;
/* ==== EE09A EE09:000A set_timeout_left */
void set_timeout_left(undefined2 param_1)
 timeout_left = param_1;
 return;
/* ==== EE0AC EE09:001C timeout_running */
undefined2 timeout_running(void)
 return timeout_left;
/* ==== EE0BC EE09:002C start_timeout */
uint start_timeout(undefined2 param_1,undefined2 param_2,undefined2 param_3)
 
 set_timeout_left(param_3);
 load_timer0(0xc3,0x50);
 vec_F8_off = param_1;
 vec_F8_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffe;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE100 EE09:0070 start_timer0_reports */
uint start_timer0_reports(undefined2 param_1,undefined2 param_2)
 
 load_timer0(0xc3,0x50);
 vec_F8_off = param_1;
 vec_F8_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffe;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE13C EE09:00AC stop_timeout */
byte stop_timeout(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 1);
 return bVar1 | 1;
/* ==== EE15F EE09:00CF start_timer1_reports */
uint start_timer1_reports(undefined2 param_1,undefined2 param_2)
 
 load_timer1(0xc3,0x50);
 vec_FA_off = param_1;
 vec_FA_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffb;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE19B EE09:010B stop_timer1_reports */
byte stop_timer1_reports(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 4);
 return bVar1 | 4;
/* ==== EE1BE EE1B:000E report_contrast_brightness */
void report_contrast_brightness(void)
 
 if (report_ticks_4B == 0) {
  uVar1 = idle_contrast_level();
  iVar2 = idle_brightness_level();
  send_2_words((char)uVar1,(char)iVar2);
  report_ticks_4B = 0x46;
  return; }
 report_ticks_4B = report_ticks_4B + -1;
 return;
/* ==== EE204 EE1B:0054 idle_swing_old (no caller found) */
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
 mean_peak_to_peak((uint *)&idle_reading_old,0x40,0x400,0x40,(undefined *)0x4e4);
 return idle_reading_old;
/* ==== EE29E EE1B:00EE idle_swing_measure */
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
 mean_distance_from_zero((uint *)&idle_contrast_reading,0x40,0x400,(undefined *)0x4e4);
 return idle_contrast_reading;
/* ==== EE334 EE1B:0184 idle_average_measure */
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
 average_level((uint *)&idle_brightness_reading,0x40,0x200,(undefined *)0x560);
 return idle_brightness_reading;
/* ==== EE3D4 EE1B:0224 idle_contrast */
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
/* ==== EE424 EE1B:0274 idle_brightness */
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
/* ==== EE474 EE1B:02C4 get_idle_contrast (no caller found) */
undefined2 get_idle_contrast(void)
 return idle_contrast_value;
/* ==== EE484 EE1B:02D4 idle_brightness_level_old (no caller found) */
uint idle_brightness_level_old(void)
 
 if ((idle_brightness_value & 0xf0) < 0x81) {
  local_4 = idle_brightness_value >> 4 & 0xf;
  if (7 < local_4) {
   local_4 = local_4 - 8;
   goto LAB_e000_e4e1; } }
 else {
  if (0xf8 < idle_brightness_value) {
   local_4 = 0xf8;
   goto LAB_e000_e4e1; }
  local_4 = idle_brightness_value >> 4 & 0xf; }
 local_4 = 8 - local_4;
LAB_e000_e4e1:
 return local_4 & 0xff;
/* ==== EE4EC EE1B:033C idle_brightness_level */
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
/* ==== EE62E EE1B:047E idle_contrast_level */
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
/* ==== EE766 EE1B:05B6 sub_min_0_b */
int sub_min_0_b(uint param_1,uint param_2)
 if (param_1 < param_2) {
  param_1 = 0; }
 else {
  param_1 = param_1 - param_2; }
 return param_1;
/* ==== EE78A EE1B:05DA add_max_FF */
uint add_max_FF(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfe < param_1) {
  param_1 = 0xff; }
 return param_1;
/* ==== EE7AC EE1B:05FC add_max_80 */
uint add_max_80(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0x80 < param_1) {
  param_1 = 0x80; }
 return param_1;
/* ==== EE7CE EE1B:061E sub_min_1 */
int sub_min_1(uint param_1,uint param_2)
 if ((param_1 < param_2) || (param_1 = param_1 - param_2, param_1 == 0)) {
  param_1 = 1; }
 return param_1;
/* ==== EE7F6 EE1B:0646 build_brightness_levels */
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
/* ==== EEA46 EE1B:0896 build_contrast_levels */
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
/* ==== EEC92 EE1B:0AE2 svc_1E0C_report_scale */
void svc_1E0C_report_scale(undefined2 param_1,uint param_2)
 
 report_scale = param_2;
 build_contrast_levels(param_2 & 0xff);
 build_brightness_levels(param_2 >> 8);
 local_d = -1;
 while (local_d != '\0') {
  local_d = send_2_words(0x8c,(char)report_scale); }
 return;
/* ==== EED04 EE1B:0B54 get_report_scale (no caller found) */
undefined2 get_report_scale(void)
 return report_scale;
/* ==== EED14 EE1B:0B64 AFC_sweep_by_mag_unused (no caller found) */
void near AFC_sweep_by_mag_unused(void)
 
 set_sample_clock(0,0x50);
 set_scan_pattern(0xfc);
 iVar2 = get_AFC();
 uVar1 = get_magnification();
 uVar3 = C11(xo_AH,uVar1);
 if (uVar3 < 0x62) {
  if (uVar3 < 0x58) {
   if (uVar3 < 0x4b) {
    local_c = 0x40;
    iVar5 = iVar2 + 0x300;
    uVar4 = iVar2 - 0x300; }
   else {
    local_c = 0x28;
    uVar4 = iVar2 - 0x200;
    iVar5 = iVar2 + 0x200; } }
  else {
   local_c = 0x20;
   uVar4 = iVar2 - 0x180;
   iVar5 = iVar2 + 0x180; } }
 else {
  local_c = 0x18;
  uVar4 = iVar2 - 0x100;
  iVar5 = iVar2 + 0x100; }
 find_AFC_all(uVar4,iVar5,local_c,0x400,0xfea,0x40);
 return;
/* ==== EEE00 EE1B:0C50 afd_AFC_by_mag_unused (no caller found) */
void afd_AFC_by_mag_unused(void)
 
 scan_auto_AC();
 move_AFC_offset_into_OL();
 AFC_sweep_by_mag_unused();
 scan_auto_off();
 uVar1 = get_AFC();
 delay_100(1);
 set_AFC(uVar1);
 send_focus_debug();
 delay_100(1);
 return;
/* ==== EEE52 EEE5:0002 before_chain */
void near before_chain(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x2e)) {
  case 0xeeeaf:
   set_brightness_by_signal(0x800);
   set_BEI_gain_relays(1);
   set_gain(0x800);
   return;
  case 0xeeed2:
   quick_COMPO();
   return;
  case 0xeeedc:
   quick_contrast_if_needed(); } }
 return;
/* ==== EEEE6 EEE5:0096 after_chain */
void near after_chain(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0xbc)) {
  case 0xeef3a:
   fine_COMPO();
   return;
  case 0xeef44:
   auto_contrast_brightness(); } }
 return;
/* ==== EEF4E EEE5:00FE chain_focus */
void chain_focus(void)
 before_chain();
 auto_focus_by_signal();
 after_chain();
 return;
/* ==== EEF6E EEE5:011E chain_stig */
void chain_stig(void)
 before_chain();
 auto_stigmator();
 after_chain();
 return;
/* ==== EEF86 EEE5:0136 chain_focus_stig_fine */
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
/* ==== EEFE0 EEE5:0190 chain_focus_stig */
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
/* ==== EF038 EEE5:01E8 chain_all_old (no caller found) */
void chain_all_old(void)
 
 auto_contrast_brightness();
 get_message(local_2a,0x40);
 set_stig_X(0x800);
 set_stig_Y(0x800);
 delay_1000(2);
 auto_focus_by_signal();
 get_message(local_2a,0x40);
 return;
/* ==== EF090 EF09:0000 set_clock_3C (no caller found) */
void near set_clock_3C(void)
 set_sample_clock(0,0x3c);
 return;
/* ==== EF0AC EF09:001C afd_wide_search */
void afd_wide_search(void)
 
 set_OL(0x666);
 delay_1000(5);
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_8 = 0x10;
 local_a = 0x200;
 uVar1 = clamp_OL_666_FFF(0x666);
 set_OL(uVar1);
 uVar4 = 0x40;
 uVar3 = 0x4844;
 uVar1 = clamp_OL_666_FFF(0xfff);
 uVar2 = clamp_OL_666_FFF(0x666);
 find_OL_sweep_wide(uVar2,uVar1,local_8,local_a,uVar3,uVar4);
 delay_1000(2);
 return;
/* ==== EF14C EF09:00BC OL_sweep_older (no caller found) */
void OL_sweep_older(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0);
 local_14 = get_OL();
 uVar7 = 0xe962;
 uVar6 = 0xf18d;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_12c + 0x84));
 fp_store_f_local(uVar6,uVar7);
 uVar5 = fp_to_int();
 uVar2 = (uint)uVar5;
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
   goto LAB_e000_f227; }
  local_4 = iVar1 - 0x200;
  local_6 = iVar1 + 0x280; }
 local_8 = 0x20;
LAB_e000_f227:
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
 uVar7 = 0x40;
 uVar6 = 0x4844;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_sweep(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
 delay_100(3);
 return;
/* ==== EF2FA EF09:026A OL_sweep_by_WD_below_40 */
void OL_sweep_by_WD_below_40(void)
 
 set_sample_clock(0,0x50);
 set_scan_pattern(0);
 local_1a = get_OL();
 uVar8 = 0xe962;
 uVar7 = 0xf34d;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_1e + -3));
 fp_store_f_local(uVar7,uVar8);
 uVar5 = fp_to_int();
 uVar2 = (uint)uVar5;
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
   goto LAB_e000_f405; }
  local_e = 0x200;
  local_10 = 0x200; }
 else {
  local_e = 0x280;
  local_10 = 0x280; }
 local_8 = 0x28;
LAB_e000_f405:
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
 uVar6 = 0x404844;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_sweep(uVar2,uVar3,local_8,local_a,(int)uVar6,(int)((ulong)uVar6 >> 0x10));
 delay_100(3);
 return;
/* ==== EF4FA EF09:046A OL_sweep_WD_40_60 */
void OL_sweep_WD_40_60(void)
 
 uVar7 = 0x50;
 uVar6 = 0;
 set_sample_clock(0,0x50);
 set_scan_pattern(0);
 working_distance_mm((u16 *)C22(unaff_SS,local_1c + -3));
 fp_store_f_local(uVar6,uVar7);
 uVar5 = fp_to_int();
 uVar2 = (uint)uVar5;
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
  uVar6 = 0x4844;
  uVar3 = clamp_OL_666_FFF(uVar3);
  uVar2 = clamp_OL_666_FFF(uVar2);
  find_OL_sweep(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
  delay_100(3);
  return; }
 focus_from_WD();
 return;
/* ==== EF622 EF09:0592 OL_sweep_high_mag */
void OL_sweep_high_mag(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = get_OL();
 uVar7 = 0xe962;
 uVar6 = 0xf66e;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_130 + 0x84));
 fp_store_f_local(uVar6,uVar7);
 uVar5 = fp_to_int();
 uVar2 = (uint)uVar5;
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
    goto LAB_e000_f726; }
   local_e = 0x180;
   local_10 = 0x180; }
  else {
   local_e = 0x200;
   local_10 = 0x200; } }
 else {
  local_e = 0x280;
  local_10 = 0x280; }
 local_8 = 0x18;
LAB_e000_f726:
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
 uVar7 = 0x40;
 uVar6 = 0x4844;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_sweep(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
 delay_100(3);
 return;
/* ==== EF7F8 EF09:0768 OL_sweep_low_mag */
void OL_sweep_low_mag(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = get_OL();
 uVar7 = 0xe962;
 uVar6 = 0xf844;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_130 + 0x84));
 fp_store_f_local(uVar6,uVar7);
 uVar5 = fp_to_int();
 uVar2 = (uint)uVar5;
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
    goto LAB_e000_f8fc; }
   local_e = 0x180;
   local_10 = 0x180; }
  else {
   local_e = 0x200;
   local_10 = 0x200; } }
 else {
  local_e = 0x280;
  local_10 = 0x280; }
 local_8 = 0x20;
LAB_e000_f8fc:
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
 uVar7 = 0x40;
 uVar6 = 0x4844;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_sweep(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
 delay_100(3);
 return;
/* ==== EF9CE EF9C:000E sub_min_0_c */
int sub_min_0_c(uint param_1,uint param_2)
 if (param_1 < param_2) {
  return 0; }
 return param_1 - param_2;
/* ==== EF9F0 EF9C:0030 add_max_FFF_b */
uint add_max_FFF_b(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== EFA12 EF9C:0052 get_COMPO_brightness */
undefined2 get_COMPO_brightness(void)
 return COMPO_brightness_set;
/* ==== EFA22 EF9C:0062 set_COMPO_brightness_gain */
void set_COMPO_brightness_gain(uint param_1)
 
 COMPO_work = 0;
 COMPO_work_p2 = 0;
 COMPO_work_p4 = 0;
 COMPO_work_p6 = 0;
 COMPO_brightness_set = param_1;
 COMPO_brightness_out = param_1;
 COMPO_brightness_out_p2 = 0;
 uVar3 = get_rx_5C_polarity();
 get_BEI_tables((u16 *)0x4e44,0x40);
 bVar1 = get_BEI_gain_relays();
 bVar2 = get_BEI_gain_relays();
 if ((bVar1 & 4) == 0) {
  uVar7 = *(uint *)((bVar2 & 3) * 2 + 0x4e44); }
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
  uVar7 = *(uint *)((bVar2 & 3) * 2 + 0x4e44);
  bVar5 = CARRY2(COMPO_brightness_out,uVar7);
  COMPO_brightness_out = COMPO_brightness_out + uVar7;
  COMPO_brightness_out_p2 = COMPO_brightness_out_p2 + ((int)uVar7 >> 0xf) + (uint)bVar5;
  uVar7 = get_signal();
  if (uVar7 != 4) goto LAB_e000_fb9d;
  uVar7 = get_shadow_level();
  uVar7 = *(uint *)(uVar7 * 2 + 0x4e5c); }
 bVar5 = CARRY2(COMPO_brightness_out,uVar7);
 COMPO_brightness_out = COMPO_brightness_out + uVar7;
 COMPO_brightness_out_p2 = COMPO_brightness_out_p2 + ((int)uVar7 >> 0xf) + (uint)bVar5;
LAB_e000_fb9d:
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
/* ==== EFBF2 EF9C:0232 step_COMPO_brightness_down_a_unused (no caller found) */
undefined2 near step_COMPO_brightness_down_a_unused(uint param_1,uint param_2,int param_3,int param_4)
 
 set_COMPO_brightness(param_2);
 delay_1000(2);
 local_6 = 0;
 local_4 = param_2;
 while( true ) {
  if (local_4 <= param_1) {
   return 0; }
  set_COMPO_brightness(local_4);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)(local_6 * 6 + 0x1526),0x40,param_4,(undefined *)0x5ec);
  uVar1 = *(uint *)(local_6 * 6 + 0x1528);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_6 * 6 + 0x1526) <= target_average)))) break;
  local_4 = local_4 - param_3;
  local_6 = local_6 + 1; }
 set_COMPO_brightness(*(uint *)(local_6 * 6 + 0x152a));
 return 0;
/* ==== EFCDC EF9C:031C step_COMPO_brightness_up_a_unused (no caller found) */
undefined2 near step_COMPO_brightness_up_a_unused(uint param_1,uint param_2,int param_3,int param_4)
 
 set_COMPO_brightness(param_1);
 delay_1000(2);
 local_6 = 0;
 local_4 = param_1;
 while( true ) {
  if (param_2 <= local_4) {
   return 0; }
  set_COMPO_brightness(local_4);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)(local_6 * 6 + 0x1526),0x40,param_4,(undefined *)0x5ec);
  uVar1 = *(uint *)(local_6 * 6 + 0x1528);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_6 * 6 + 0x1526) <= target_average)))) break;
  local_4 = local_4 + param_3;
  local_6 = local_6 + 1; }
 set_COMPO_brightness(*(uint *)(local_6 * 6 + 0x152a));
 return 0;
/* ==== EFDC6 EF9C:0406 step_COMPO_brightness_down_b_unused (no caller found) */
undefined2 near step_COMPO_brightness_down_b_unused(uint param_1,uint param_2,int param_3,int param_4)
 
 local_8 = 0;
 local_4 = param_2;
 set_COMPO_brightness(param_2);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 - param_3;
  if (local_4 <= param_1) break;
  delay_10(5);
  set_COMPO_brightness(local_4);
  average_level((uint *)(local_8 * 6 + 0x1526),0x40,param_4,(undefined *)0x5ec);
  iVar2 = get_now_98_COMPO_brightness();
  *(int *)(local_8 * 6 + 0x152a) = iVar2 + param_3;
  uVar1 = *(uint *)(local_8 * 6 + 0x1528);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_8 * 6 + 0x1526) <= target_average)))) {
   set_COMPO_brightness(*(uint *)(local_8 * 6 + 0x152a));
   local_5 = 1;
   uVar3 = xo_AH;
LAB_e000_fece:
   return C11(uVar3,local_5); }
  local_8 = local_8 + 1; }
 local_5 = 0;
 set_COMPO_brightness(local_4 + param_3);
 uVar3 = xo_AH_00;
 goto LAB_e000_fece;
/* ==== EFED8 EF9C:0518 step_COMPO_brightness_up_b_unused (no caller found) */
undefined2 near step_COMPO_brightness_up_b_unused(uint param_1,uint param_2,int param_3,int param_4)
 
 local_8 = 0;
 local_4 = param_1;
 set_COMPO_brightness(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) break;
  delay_10(5);
  set_COMPO_brightness(local_4);
  average_level((uint *)(local_8 * 6 + 0x1526),0x40,param_4,(undefined *)0x5ec);
  iVar2 = get_now_98_COMPO_brightness();
  *(int *)(local_8 * 6 + 0x152a) = iVar2 - param_3;
  uVar1 = *(uint *)(local_8 * 6 + 0x1528);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_8 * 6 + 0x1526) <= target_average)))) {
   set_COMPO_brightness(*(uint *)(local_8 * 6 + 0x152a));
   local_5 = 1;
   uVar3 = xo_AH;
LAB_e000_ffe0:
   return C11(uVar3,local_5); }
  local_8 = local_8 + 1; }
 local_5 = 0;
 set_COMPO_brightness(local_4 - param_3);
 uVar3 = xo_AH_00;
 goto LAB_e000_ffe0;
/* ==== EFFEA EF9C:062A step_COMPO_brightness */
undefined2 near step_COMPO_brightness(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_8 = 0;
 local_4 = param_1;
 set_COMPO_brightness_gain(0xef9c,param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) {
   local_5 = 0;
   set_COMPO_brightness_gain(0xe06f,local_4 - param_3);
   uVar3 = xo_AH_00;
   goto LAB_f000_015c; }
  delay_10(5);
  set_COMPO_brightness_gain(0xeb56,local_4);
  uVar4 = 0xe405;
  average_level((uint *)(local_8 * 6 + 0x1526),0x40,param_4,(undefined *)(u16 *)&target_average);
  iVar2 = get_COMPO_brightness(0xe405);
  *(int *)(local_8 * 6 + 0x152a) = iVar2 - param_3;
  if ((*(int *)(local_8 * 6 + 0x1528) == 0) && (*(uint *)(local_8 * 6 + 0x1526) < param_4)) {
   local_c = 0;
   local_a = 0; }
  else {
   local_a = *(u16 *)(local_8 * 6 + 0x1528);
   uVar4 = 0xfa18;
   local_c = long_divide_unsigned(param_4,0); }
  *(uint *)(local_8 * 6 + 0x1526) = local_c;
  *(u16 *)(local_8 * 6 + 0x1528) = local_a;
  uVar1 = *(uint *)(local_8 * 6 + 0x1528);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_8 * 6 + 0x1526) <= target_average)))) break;
  local_8 = local_8 + 1; }
 set_COMPO_brightness_gain(uVar4,*(u16 *)(local_8 * 6 + 0x152a));
 local_5 = 1;
 uVar3 = xo_AH;
LAB_f000_015c:
 return C11(uVar3,local_5);
/* ==== F0166 EF9C:07A6 step_COMPO_brightness_b */
undefined2 near step_COMPO_brightness_b(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_8 = 0;
 local_4 = param_1;
 set_COMPO_brightness_gain(0xef9c,param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) {
   local_5 = 0;
   set_COMPO_brightness_gain(0xe06f,local_4 - param_3);
   uVar3 = xo_AH_00;
   goto LAB_f000_02d8; }
  delay_10(5);
  set_COMPO_brightness_gain(0xeb56,local_4);
  uVar4 = 0xe405;
  average_level((uint *)(local_8 * 6 + 0x1526),0x40,param_4,(undefined *)(u16 *)&target_average);
  iVar2 = get_COMPO_brightness(0xe405);
  *(int *)(local_8 * 6 + 0x152a) = iVar2 - param_3;
  if ((*(int *)(local_8 * 6 + 0x1528) == 0) && (*(uint *)(local_8 * 6 + 0x1526) < param_4)) {
   local_c = 0;
   local_a = 0; }
  else {
   local_a = *(u16 *)(local_8 * 6 + 0x1528);
   uVar4 = 0xfa18;
   local_c = long_divide_unsigned(param_4,0); }
  *(uint *)(local_8 * 6 + 0x1526) = local_c;
  *(u16 *)(local_8 * 6 + 0x1528) = local_a;
  uVar1 = *(uint *)(local_8 * 6 + 0x1528);
  if ((uVar1 <= target_average_p2) &&
   ((uVar1 != target_average_p2 || (*(uint *)(local_8 * 6 + 0x1526) <= target_average)))) break;
  local_8 = local_8 + 1; }
 set_COMPO_brightness_gain(uVar4,*(u16 *)(local_8 * 6 + 0x152a));
 local_5 = 1;
 uVar3 = xo_AH;
LAB_f000_02d8:
 return C11(uVar3,local_5);
/* ==== F02E2 EF9C:0922 bisect_COMPO_brightness */
undefined2 near bisect_COMPO_brightness(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_COMPO_brightness_gain(0xe405,param_1 + local_6 >> 1);
 uVar5 = 0xeb56;
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_c)) {
   if (local_c < 0x14) {
    return 0; }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  set_COMPO_brightness_gain(uVar5,uVar1);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&COMPO_work_p8,0x40,param_3,(undefined *)(u16 *)&target_average);
  if ((COMPO_work_pA == 0) && (COMPO_work_p8 < param_3)) {
   COMPO_work_p8 = param_3;
   COMPO_work_pA = 0; }
  uVar4 = COMPO_work_pA;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = COMPO_work_pA;
   uVar3 = long_divide_unsigned(param_3,0);
   if (uVar4 < target_average_p2) {
    return 1; }
   if ((uVar4 == target_average_p2) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = COMPO_work_pA;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = COMPO_work_pA;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  uVar5 = 0xfa18;
  if ((iVar2 == 0) && (uVar4 < 2)) {
   return 1; }
  local_c = local_c + 1; } while( true );
/* ==== F048E EF9C:0ACE bisect_COMPO_brightness_b */
undefined2 near bisect_COMPO_brightness_b(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_COMPO_brightness_gain(0xe405,param_1 + local_6 >> 1);
 uVar5 = 0xeb56;
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_c)) {
   if (local_c < 0x14) {
    return 0; }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  set_COMPO_brightness_gain(uVar5,uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&COMPO_work_pE,0x40,param_3,(undefined *)(u16 *)&target_average);
  if ((COMPO_work_p10 == 0) && (COMPO_work_pE < param_3)) {
   COMPO_work_pE = param_3;
   COMPO_work_p10 = 0; }
  uVar4 = COMPO_work_p10;
  uVar3 = long_divide_unsigned(param_3,0);
  if ((target_average_p2 < uVar4) || ((uVar4 == target_average_p2 && (target_average <= uVar3)))) {
   uVar4 = COMPO_work_p10;
   uVar3 = long_divide_unsigned(param_3,0);
   if (uVar4 < target_average_p2) {
    return 1; }
   if ((uVar4 == target_average_p2) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = COMPO_work_p10;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - target_average_p2) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = COMPO_work_p10;
   uVar3 = long_divide_unsigned(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (target_average_p2 - uVar1) - (uint)(target_average < uVar3); }
  uVar5 = 0xfa18;
  if ((iVar2 == 0) && (uVar4 < 2)) {
   return 1; }
  local_c = local_c + 1; } while( true );
/* ==== F063A EF9C:0C7A lower_target_at_low_current */
undefined4 near lower_target_at_low_current(void)
 
 local_4 = target_peak_to_peak_p2;
 uVar1 = target_peak_to_peak;
 local_6 = target_peak_to_peak;
 uVar2 = get_CL();
 if ((uVar2 < 0x1e4) && ((local_4 != 0 || (0xc < uVar1)))) {
  local_6 = uVar1 - 0xc;
  local_4 = local_4 - (uint)(uVar1 < 0xc); }
 return C22(local_4,local_6);
/* ==== F068E EF9C:0CCE COMPO_gain_relay5 */
/* WARNING: Removing unreachable block (ram,0x000f07f5) */
int near COMPO_gain_relay5(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_8 = 0;
 set_BEI_gain_relays(5);
 uVar2 = get_COMPO_brightness(0xe405);
 set_COMPO_brightness_gain(0xe405,uVar2);
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_4 = param_1;
 set_gain(param_1);
 COMPO_gain_total = param_1;
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  COMPO_gain_total = COMPO_gain_total + param_3;
  if (param_2 <= local_4) {
   iVar3 = FUN_f000_0812();
   return iVar3; }
  local_6 = local_6 + 1;
  delay_10(5);
  set_gain(local_4);
  mean_peak_to_peak((uint *)(local_8 * 6 + 0x2126),0x40,param_4,0x20,(undefined *)0x4e4);
  iVar3 = get_contrast();
  *(int *)(local_8 * 6 + 0x212a) = iVar3 - param_3;
  if ((*(int *)(local_8 * 6 + 0x2128) == 0) && (*(uint *)(local_8 * 6 + 0x2126) < 0x10)) {
   *(u16 *)(local_8 * 6 + 0x2126) = 0;
   *(u16 *)(local_8 * 6 + 0x2128) = 0; }
  else {
   iVar3 = local_8 * 6;
   iVar4 = 4;
   uVar2 = *(u16 *)(iVar3 + 0x2126);
   uVar5 = *(uint *)(iVar3 + 0x2128);
   do {
    uVar1 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar2 = (u16)(CONCAT12(uVar1 != 0,uVar2) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0);
   *(u16 *)(iVar3 + 0x2126) = uVar2;
   *(uint *)(iVar3 + 0x2128) = uVar5; }
  uVar6 = lower_target_at_low_current();
  if (uVar6 <= C22(*(u16 *)(local_8 * 6 + 0x2128),
             *(u16 *)(local_8 * 6 + 0x2126))) break;
  local_8 = local_8 + 1; }
 set_gain(*(uint *)(local_8 * 6 + 0x212a));
 COMPO_gain_total = COMPO_gain_total - param_3;
 return local_6;
/* ==== F0836 EF9C:0E76 COMPO_gain_relay1_3 */
int near COMPO_gain_relay1_3(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_8 = 0;
 COMPO_relay3 = '\0';
 set_BEI_gain_relays(1);
 uVar2 = get_COMPO_brightness(0xe405);
 set_COMPO_brightness_gain(0xe405,uVar2);
 local_4 = param_1;
 set_gain(param_1);
 COMPO_gain_total = param_1 + 0xc00;
 delay_1000(1);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  COMPO_gain_total = COMPO_gain_total + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_f000_09e6; }
  local_6 = local_6 + 1;
  delay_10(5);
  if ((0x7ff < local_4) && (COMPO_relay3 == '\0')) {
   set_BEI_gain_relays(3);
   uVar2 = get_COMPO_brightness(0xe405);
   set_COMPO_brightness_gain(0xe405,uVar2);
   COMPO_relay3 = '\x01'; }
  set_gain(local_4);
  mean_peak_to_peak((uint *)(local_8 * 6 + 0x2126),0x40,param_4,0x20,(undefined *)0x4e4);
  iVar3 = get_contrast();
  *(int *)(local_8 * 6 + 0x212a) = iVar3 - param_3;
  if ((*(int *)(local_8 * 6 + 0x2128) == 0) && (*(uint *)(local_8 * 6 + 0x2126) < 0x10)) {
   *(u16 *)(local_8 * 6 + 0x2126) = 0;
   *(u16 *)(local_8 * 6 + 0x2128) = 0; }
  else {
   iVar3 = local_8 * 6;
   iVar4 = 4;
   uVar2 = *(u16 *)(iVar3 + 0x2126);
   uVar5 = *(uint *)(iVar3 + 0x2128);
   do {
    uVar1 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar2 = (u16)(CONCAT12(uVar1 != 0,uVar2) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0);
   *(u16 *)(iVar3 + 0x2126) = uVar2;
   *(uint *)(iVar3 + 0x2128) = uVar5; }
  uVar5 = *(uint *)(local_8 * 6 + 0x2128);
  if ((target_peak_to_peak_p2 <= uVar5) &&
   ((uVar5 != target_peak_to_peak_p2 || (target_peak_to_peak <= *(uint *)(local_8 * 6 + 0x2126))))) break;
  local_8 = local_8 + 1; }
 local_4 = *(uint *)(local_8 * 6 + 0x212a);
LAB_f000_09e6:
 set_gain(local_4);
 COMPO_gain_total = COMPO_gain_total - param_3;
 return local_6;
/* ==== F09FE EF9C:103E COMPO_gain_relay5_by_distance */
int near COMPO_gain_relay5_by_distance(uint param_1,uint param_2,int param_3)
 
 local_6 = 0;
 local_8 = 0;
 scan_auto_AC();
 set_BEI_gain_relays(5);
 uVar2 = get_COMPO_brightness(0xe405);
 set_COMPO_brightness_gain(0xe405,uVar2);
 local_4 = param_1;
 set_gain(param_1);
 COMPO_gain_total = param_1;
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  COMPO_gain_total = COMPO_gain_total + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_f000_0b80; }
  local_6 = local_6 + 1;
  delay_10(5);
  set_gain(local_4);
  mean_distance_from_zero((uint *)(local_8 * 6 + 0x2126),0x40,0x400,(undefined *)0x4e4);
  iVar3 = get_contrast();
  *(int *)(local_8 * 6 + 0x212a) = iVar3 - param_3;
  if ((*(int *)(local_8 * 6 + 0x2128) == 0) && (*(uint *)(local_8 * 6 + 0x2126) < 0x200)) {
   *(u16 *)(local_8 * 6 + 0x2126) = 0;
   *(u16 *)(local_8 * 6 + 0x2128) = 0; }
  else {
   iVar3 = local_8 * 6;
   iVar4 = 9;
   uVar2 = *(u16 *)(iVar3 + 0x2126);
   uVar5 = *(uint *)(iVar3 + 0x2128);
   do {
    uVar1 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar2 = (u16)(CONCAT12(uVar1 != 0,uVar2) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0);
   *(u16 *)(iVar3 + 0x2126) = uVar2;
   *(uint *)(iVar3 + 0x2128) = uVar5; }
  uVar5 = *(uint *)(local_8 * 6 + 0x2128);
  if ((report_target_contrast_p2 <= uVar5) &&
   ((uVar5 != report_target_contrast_p2 || (report_target_contrast <= *(uint *)(local_8 * 6 + 0x2126))))) break;
  local_8 = local_8 + 1; }
 local_4 = *(uint *)(local_8 * 6 + 0x212a);
LAB_f000_0b80:
 set_gain(local_4);
 COMPO_gain_total = COMPO_gain_total - param_3;
 return local_6;
/* ==== F0B98 EF9C:11D8 COMPO_gain_relay1_3_by_distance */
int near COMPO_gain_relay1_3_by_distance(uint param_1,uint param_2,int param_3)
 
 local_6 = 0;
 local_8 = 0;
 COMPO_relay3_b = '\0';
 set_BEI_gain_relays(1);
 uVar2 = get_COMPO_brightness(0xe405);
 set_COMPO_brightness_gain(0xe405,uVar2);
 local_4 = param_1;
 set_gain(param_1);
 COMPO_gain_total = param_1 + 0xc00;
 delay_1000(1);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  COMPO_gain_total = COMPO_gain_total + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_f000_0d46; }
  local_6 = local_6 + 1;
  delay_10(5);
  if ((0x7ff < local_4) && (COMPO_relay3_b == '\0')) {
   set_BEI_gain_relays(3);
   uVar2 = get_COMPO_brightness(0xe405);
   set_COMPO_brightness_gain(0xe405,uVar2);
   COMPO_relay3_b = '\x01'; }
  set_gain(local_4);
  mean_distance_from_zero((uint *)(local_8 * 6 + 0x2126),0x40,0x400,(undefined *)0x4e4);
  iVar3 = get_contrast();
  *(int *)(local_8 * 6 + 0x212a) = iVar3 - param_3;
  if ((*(int *)(local_8 * 6 + 0x2128) == 0) && (*(uint *)(local_8 * 6 + 0x2126) < 0x200)) {
   *(u16 *)(local_8 * 6 + 0x2126) = 0;
   *(u16 *)(local_8 * 6 + 0x2128) = 0; }
  else {
   iVar3 = local_8 * 6;
   iVar4 = 9;
   uVar2 = *(u16 *)(iVar3 + 0x2126);
   uVar5 = *(uint *)(iVar3 + 0x2128);
   do {
    uVar1 = uVar5 & 1;
    uVar5 = uVar5 >> 1;
    uVar2 = (u16)(CONCAT12(uVar1 != 0,uVar2) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0);
   *(u16 *)(iVar3 + 0x2126) = uVar2;
   *(uint *)(iVar3 + 0x2128) = uVar5; }
  uVar5 = *(uint *)(local_8 * 6 + 0x2128);
  if ((report_target_contrast_p2 <= uVar5) &&
   ((uVar5 != report_target_contrast_p2 || (report_target_contrast <= *(uint *)(local_8 * 6 + 0x2126))))) break;
  local_8 = local_8 + 1; }
 local_4 = *(uint *)(local_8 * 6 + 0x212a);
LAB_f000_0d46:
 set_gain(local_4);
 COMPO_gain_total = COMPO_gain_total - param_3;
 return local_6;
/* ==== F0D5E EF9C:139E get_COMPO_gain_total (no caller found) */
undefined2 get_COMPO_gain_total(void)
 return COMPO_gain_total;
/* ==== F0D6E EF9C:13AE COMPO_gain_by_distance */
void near COMPO_gain_by_distance(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = COMPO_gain_relay5_by_distance(0,0xde0,0x60);
 if (iVar1 == -1) {
  iVar1 = COMPO_gain_relay1_3_by_distance(0x200,0xf80,0x60);
  if (iVar1 == -1) {
   set_gain(0xa00);
   set_BEI_gain_relays(3); } }
 return;
/* ==== F0DEA EF9C:142A COMPO_contrast_search */
void COMPO_contrast_search(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 uVar3 = 0xe143;
 set_scan_pattern(0xba);
 iVar1 = COMPO_gain_relay5(0,0xde0,0x40,0x200);
 if (iVar1 == -1) {
  iVar1 = COMPO_gain_relay1_3(0x200,0xf80,0x40,0x200);
  if (iVar1 == -1) {
   COMPO_gain_by_distance(); }
  else if (iVar1 == 1) {
   set_BEI_gain_relays(5);
   uVar3 = 0xe405;
   set_gain(0xdff); } }
 uVar2 = get_COMPO_brightness(uVar3);
 set_COMPO_brightness_gain(uVar3,uVar2);
 return;
/* ==== F0E7C EF9C:14BC COMPO_keep_average (no caller found) */
undefined2 near COMPO_keep_average(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 average_level((uint *)&COMPO_work_p14,0x40,0x200,(undefined *)(u16 *)&target_average);
 if ((COMPO_work_p16 == 0) && (COMPO_work_p14 < 0x200)) {
  local_4 = 0; }
 else {
  iVar2 = 9;
  local_4 = COMPO_work_p14;
  uVar3 = COMPO_work_p16;
  do {
   uVar1 = uVar3 & 1;
   uVar3 = uVar3 >> 1;
   local_4 = (uint)(CONCAT12(uVar1 != 0,local_4) >> 1);
   iVar2 = iVar2 + -1; } while (iVar2 != 0); }
 if ((local_4 < 0x70) || (0x90 < local_4)) {
  return 0; }
 return 1;
/* ==== F0F08 EF9C:1548 COMPO_brightness_search */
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
 uVar2 = bisect_COMPO_brightness(local_6,local_8,0x200);
 if ((char)uVar2 == '\x0f') {
  step_COMPO_brightness(local_6,local_8,local_a,0x200); }
 set_AFC(saved_AFC);
 return;
/* ==== F101C EF9C:165C COMPO_brightness_search_old_unused (no caller found) */
void COMPO_brightness_search_old_unused(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x46);
 set_scan_pattern(0xba);
 uVar1 = get_CL();
 if (uVar1 < 0x942) {
  if (uVar1 < 0x538) {
   if (uVar1 < 0x369) {
    if (uVar1 < 0x1e3) {
     if (uVar1 < 0x180) {
      local_8 = 0xfff;
      local_a = 0x10; }
     else {
      local_8 = 0xf00;
      local_a = 8; } }
    else {
     local_8 = 0xd00;
     local_a = 6; }
    goto LAB_f000_10e0; }
   local_8 = 0x780; }
  else {
   local_8 = 0x680; }
  local_a = 4; }
 else {
  local_8 = 0x4a0;
  local_a = 2; }
LAB_f000_10e0:
 local_6 = 0x2c0;
 uVar1 = get_rx_5C_polarity();
 if (uVar1 == 2) {
  local_6 = ~local_8 & 0xfff;
  local_8 = 0xd3f; }
 saved_AFC = get_AFC();
 set_AFC(0xfff);
 step_COMPO_brightness(local_6,local_8,local_a,0x200);
 set_AFC(saved_AFC);
 return;
/* ==== F1144 EF9C:1784 COMPO_brightness_medium (no caller found) */
void COMPO_brightness_medium(void)
 
 uVar5 = 0x40;
 uVar10 = 0;
 uVar9 = 0;
 uVar8 = 0;
 uVar7 = 0;
 uVar6 = 0;
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 uVar1 = get_CL();
 uVar2 = get_COMPO_brightness(0xe962,uVar5,uVar6,uVar7,uVar8,uVar9,uVar10);
 uVar3 = get_rx_5C_polarity();
 if (uVar3 == 2) {
  uVar2 = ~uVar2 & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    uVar1 = sub_min_0_c(0xeb8e,uVar2,0xc0);
    uVar5 = 0xc0; }
   else {
    uVar1 = sub_min_0_c(0xeb8e,uVar2,0x80);
    uVar5 = 0x80; } }
  else {
   uVar1 = sub_min_0_c(0xeb8e,uVar2,0x60);
   uVar5 = 0x60; } }
 else {
  uVar1 = sub_min_0_c(0xeb8e,uVar2,0x40);
  uVar5 = 0x40; }
 uVar3 = add_max_FFF_b(0xeb8e,uVar2,uVar5);
 uVar5 = 2;
 uVar4 = get_rx_5C_polarity();
 uVar2 = uVar3;
 if (uVar4 == 2) {
  uVar2 = ~uVar1 & 0xfff;
  uVar1 = ~uVar3 & 0xfff; }
 saved_AFC = get_AFC();
 set_AFC(0xfff);
 step_COMPO_brightness(uVar1,uVar2,uVar5,0x200);
 set_AFC(saved_AFC);
 return;
/* ==== F128E EF9C:18CE COMPO_brightness_fine */
void COMPO_brightness_fine(void)
 
 uVar5 = 0x40;
 uVar11 = 0;
 uVar10 = 0;
 uVar8 = 0;
 uVar7 = 0;
 uVar6 = 0;
 scan_auto_DC();
 set_sample_clock(0,0x78);
 set_scan_pattern(0xba);
 uVar1 = get_CL();
 uVar2 = get_COMPO_brightness(0xe962,uVar5,uVar6,uVar7,uVar8,uVar10,uVar11);
 uVar3 = get_rx_5C_polarity();
 if (uVar3 == 2) {
  uVar2 = ~uVar2 & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    uVar1 = sub_min_0_c(0xeb8e,uVar2,0x80);
    uVar5 = 0x80; }
   else {
    uVar1 = sub_min_0_c(0xeb8e,uVar2,0x50);
    uVar5 = 0x50; }
   uVar2 = add_max_FFF_b(0xeb8e,uVar2,uVar5);
   iVar9 = 2;
   goto LAB_f000_138a; }
  uVar1 = sub_min_0_c(0xeb8e,uVar2,0x30);
  uVar5 = 0x30; }
 else {
  uVar1 = sub_min_0_c(0xeb8e,uVar2,0x20);
  uVar5 = 0x20; }
 uVar2 = add_max_FFF_b(0xeb8e,uVar2,uVar5);
 iVar9 = 1;
LAB_f000_138a:
 uVar4 = get_rx_5C_polarity();
 uVar3 = uVar2;
 if (uVar4 == 2) {
  uVar3 = ~uVar1 & 0xfff;
  uVar1 = ~uVar2 & 0xfff; }
 uVar5 = bisect_COMPO_brightness_b(uVar1,uVar3,0x200);
 if ((char)uVar5 == '\x0f') {
  step_COMPO_brightness_b(uVar1,uVar3,iVar9,0x200); }
 return;
/* ==== F13E8 EF9C:1A28 COMPO_brightness_fine_old_unused (no caller found) */
void COMPO_brightness_fine_old_unused(void)
 
 scan_auto_off();
 set_scan_mode_hw(0);
 mode_DC_on();
 set_video_adc_dacs();
 set_sample_clock(1,0x40);
 uVar1 = get_CL();
 local_e = get_COMPO_brightness(0xe962);
 uVar2 = get_rx_5C_polarity();
 if (uVar2 == 2) {
  local_e = ~local_e & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    local_6 = sub_min_0_c(0xeb8e,local_e,0x80);
    uVar3 = 0x80; }
   else {
    local_6 = sub_min_0_c(0xeb8e,local_e,0x50);
    uVar3 = 0x50; }
   local_8 = add_max_FFF_b(0xeb8e,local_e,uVar3);
   local_a = 2;
   goto LAB_f000_14ed; }
  local_6 = sub_min_0_c(0xeb8e,local_e,0x30);
  uVar3 = 0x30; }
 else {
  local_6 = sub_min_0_c(0xeb8e,local_e,0x20);
  uVar3 = 0x20; }
 local_8 = add_max_FFF_b(0xeb8e,local_e,uVar3);
 local_a = 1;
LAB_f000_14ed:
 uVar1 = get_rx_5C_polarity();
 if (uVar1 == 2) {
  uVar1 = ~local_6;
  local_6 = ~local_8 & 0xfff;
  local_8 = uVar1 & 0xfff; }
 step_COMPO_brightness_b(local_6,local_8,local_a,0x200);
 return;
/* ==== F1538 EF9C:1B78 COMPO_start_gain */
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
   set_BEI_gain_relays((byte)COMPO_gain_start_a);
   uVar1 = COMPO_gain_start_b;
   goto LAB_f000_1595; }
  set_BEI_gain_relays(1);
  uVar1 = 0x400; }
LAB_f000_1595:
 set_gain(uVar1);
 delay_1000(1);
 return;
/* ==== F15AA EF9C:1BEA acb_mode3_4 */
void acb_mode3_4(void)
 
 COMPO_start_gain();
 COMPO_brightness_search();
 COMPO_contrast_search();
 COMPO_brightness_fine();
 slow_scan_gain_relay();
 uVar1 = get_COMPO_brightness(0xe405);
 set_COMPO_brightness_gain(0xe405,uVar1);
 send_contrast_brightness();
 send_COMPO_brightness();
 send_BEI_gain();
 return;
/* ==== F15E6 F15E:0006 get_focus_curve_OL (no caller found) */
void get_focus_curve_OL(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&COMPO_work_p1A;
 COPYWORDS(7);
 return;
/* ==== F1608 F15E:0028 get_focus_curve_AFC_full (no caller found) */
void get_focus_curve_AFC_full(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&COMPO_work_p28;
 COPYWORDS(7);
 return;
/* ==== F162A F15E:004A get_focus_curve_unused (no caller found) */
void get_focus_curve_unused(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&COMPO_work_p36;
 COPYWORDS(7);
 return;
/* ==== F164C F15E:006C get_focus_curve_AFC_medium */
void get_focus_curve_AFC_medium(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&dump_AFC_medium;
 COPYWORDS(7);
 return;
/* ==== F166E F15E:008E get_focus_curve_AFC_medium_b_unused (no caller found) */
void get_focus_curve_AFC_medium_b_unused(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&dump_AFC_medium_b;
 COPYWORDS(7);
 return;
/* ==== F1690 F15E:00B0 get_result */
void get_result(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&dump_last;
 COPYWORDS(7);
 return;
/* ==== F16B2 F15E:00D2 keep_focus_curve (no caller found) */
void __cdecl16far
keep_focus_curve(u16 param_1,u16 param_2,u16 param_3,u16 param_4,
   u16 param_5,uint param_6)
 if (param_6 < 5) {
  COMPO_work_p1A = param_1;
  COMPO_work_p1C = param_2;
  COMPO_work_p1E = param_3;
  COMPO_work_p20 = param_4;
  COMPO_work_p22 = param_5;
  COMPO_work_p24 = 0x4844;
  COMPO_work_p26 = 0x40;
  return; }
 if (((4 < param_6) && (param_6 < 10)) || ((9 < param_6 && (param_6 < 0xf)))) {
  COMPO_work_p28 = param_1;
  COMPO_work_p2A = param_2;
  COMPO_work_p2C = param_3;
  COMPO_work_p2E = param_4;
  COMPO_work_p30 = param_5;
  COMPO_work_p32 = 0xde6;
  COMPO_work_p34 = 0x40;
  return; }
 if ((0xe < param_6) && (param_6 < 0x14)) {
  dump_AFC_medium = param_1;
  dump_AFC_medium_p2 = param_2;
  dump_AFC_medium_p4 = param_3;
  dump_AFC_medium_p6 = param_4;
  dump_AFC_medium_p8 = param_5;
  dump_AFC_medium_pA = 0xfea;
  dump_AFC_medium_pC = 0x40;
  return; }
 if ((0x13 < param_6) && (param_6 < 0x19)) {
  dump_AFC_medium_b = param_1;
  dump_AFC_medium_b_p2 = param_2;
  dump_AFC_medium_b_p4 = param_3;
  dump_AFC_medium_b_p6 = param_4;
  dump_AFC_medium_b_p8 = param_5;
  dump_AFC_medium_b_pA = 0xfea;
  dump_AFC_medium_b_pC = 0x40;
  return; }
 if ((0x18 < param_6) && (param_6 < 0x1e)) {
  dump_last = param_1;
  dump_last_p2 = param_2;
  dump_last_p4 = param_3;
  dump_last_p6 = param_4;
  dump_last_p8 = param_5;
  dump_last_pA = 0x11ea;
  dump_last_pC = 0x40; }
 return;
/* ==== F17DE F15E:01FE dump_curve_1_unused (no caller found) */
void near dump_curve_1_unused(void)
 
 local_16 = 0;
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(9,0); }
 get_focus_curve_AFC_full(local_10,0x40);
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_4_words(10,(char)local_10[0],(char)local_10[1],(char)local_10[2]); }
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(0xb,(char)local_8); }
 local_12 = 0;
 do {
  local_13 = -1;
  if (local_8 <= local_12) {
   while (local_13 != '\0') {
    local_13 = send_2_words(9,1); }
   return; }
  while (local_13 != '\0') {
   iVar1 = (int)local_6;
   uVar2 = (u16)((ulong)local_6 >> 0x10);
   if (local_a == 0x100) {
    local_16 = *(uint *)(iVar1 + local_12 * 4); }
   else {
    if (local_a == 0x200) {
     local_16 = *(uint *)(iVar1 + local_12 * 4); }
    else {
     if (local_a != 0x400) goto LAB_f000_18c1;
     local_16 = *(uint *)(iVar1 + local_12 * 4) >> 1; }
    local_16 = local_16 >> 1; }
LAB_f000_18c1:
   local_13 = send_2_words(0xc,(char)local_16); }
  local_12 = local_12 + 1; } while( true );
/* ==== F190A F15E:032A dump_curve_2_unused (no caller found) */
void near dump_curve_2_unused(void)
 
 local_16 = 0;
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(9,2); }
 get_focus_curve_AFC_full(local_10,0x40);
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_4_words(10,(char)local_10[0],(char)local_10[1],(char)local_10[2]); }
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(0xb,(char)local_8); }
 local_12 = 0;
 do {
  local_13 = -1;
  if (local_8 <= local_12) {
   while (local_13 != '\0') {
    local_13 = send_2_words(9,3); }
   return; }
  while (local_13 != '\0') {
   iVar1 = (int)local_6;
   uVar2 = (u16)((ulong)local_6 >> 0x10);
   if (local_a == 0x100) {
    local_16 = *(uint *)(iVar1 + local_12 * 4); }
   else {
    if (local_a == 0x200) {
     local_16 = *(uint *)(iVar1 + local_12 * 4); }
    else {
     if (local_a != 0x400) goto LAB_f000_19ee;
     local_16 = *(uint *)(iVar1 + local_12 * 4) >> 1; }
    local_16 = local_16 >> 1; }
LAB_f000_19ee:
   local_13 = send_2_words(0xc,(char)local_16); }
  local_12 = local_12 + 1; } while( true );
/* ==== F1A38 F15E:0458 dump_curve_AFC_medium */
void near dump_curve_AFC_medium(void)
 
 local_16 = 0;
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(9,4); }
 get_focus_curve_AFC_medium(local_10,0x40);
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_4_words(10,(char)local_10[0],(char)local_10[1],(char)local_10[2]); }
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(0xb,(char)local_8); }
 local_12 = 0;
 do {
  local_13 = -1;
  if (local_8 <= local_12) {
   while (local_13 != '\0') {
    local_13 = send_2_words(9,5); }
   return; }
  while (local_13 != '\0') {
   iVar1 = (int)local_6;
   uVar2 = (u16)((ulong)local_6 >> 0x10);
   if (local_a == 0x100) {
    local_16 = *(uint *)(iVar1 + local_12 * 4); }
   else {
    if (local_a == 0x200) {
     local_16 = *(uint *)(iVar1 + local_12 * 4); }
    else {
     if (local_a != 0x400) goto LAB_f000_1b1c;
     local_16 = *(uint *)(iVar1 + local_12 * 4) >> 1; }
    local_16 = local_16 >> 1; }
LAB_f000_1b1c:
   local_13 = send_2_words(0xc,(char)local_16); }
  local_12 = local_12 + 1; } while( true );
/* ==== F1B66 F15E:0586 dump_curve_last */
void near dump_curve_last(void)
 
 local_16 = 0;
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(9,6); }
 get_result(local_10,0x40);
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_4_words(10,(char)local_10[0],(char)local_10[1],(char)local_10[2]); }
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(0xb,(char)local_8); }
 for (local_12 = 0; local_13 = -1, local_12 < local_8; local_12 = local_12 + 1) {
  while (local_13 != '\0') {
   iVar3 = (int)local_6;
   uVar4 = (u16)((ulong)local_6 >> 0x10);
   if (local_a == 0x100) {
    local_16 = *(u16 *)(iVar3 + local_12 * 4);
    *(u16 *)(local_12 * 2 + 0x4ede) = local_16; }
   else if (local_a == 0x200) {
    puVar2 = (u16 *)(iVar3 + local_12 * 4);
    local_16 = (u16)(CONCAT12((puVar2[1] & 1) != 0,*puVar2) >> 1);
    *(u16 *)(local_12 * 2 + 0x4f5e) = local_16; }
   else if (local_a == 0x400) {
    puVar2 = (u16 *)(iVar3 + local_12 * 4);
    uVar1 = puVar2[1];
    local_16 = (u16)
         (((ulong)((uVar1 >> 1 & 1) != 0) << 0x10 |
          (ulong)(CONCAT12((uVar1 & 1) != 0,*puVar2) >> 1)) >> 1);
    *(u16 *)(local_12 * 2 + 0x4fde) = local_16; }
   local_13 = send_2_words(0xc,(char)local_16); } }
 while (local_13 != '\0') {
  local_13 = send_2_words(9,7); }
 return;
/* ==== F1CC6 F15E:06E6 dump_focus_curves */
char dump_focus_curves(undefined2 param_1,int param_2)
 
 if (param_2 != 1) {
  return '@'; }
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_2_words(8,4); }
 cVar1 = get_unused_level();
 if (cVar1 != '\0') {
  if (cVar1 != '\x01') {
   if ((cVar1 != '\x02') && (cVar1 != '\x03')) goto LAB_f000_1d35;
   dump_curve_AFC_medium(); }
  delay_1000(2);
  dump_curve_last();
  cVar1 = delay_1000(2); }
LAB_f000_1d35:
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_2_words(8,0);
  cVar1 = local_3; }
 return cVar1;
/* ==== F1D58 F15E:0778 get_focus_method (no caller found) */
undefined2 get_focus_method(void)
 return 0x40;
/* ==== F1D64 F1D6:0004 step_contrast_down_unused (no caller found) */
undefined2 __cdecl16near
step_contrast_down_unused(uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6)
 
 local_a = 0;
 local_4 = param_1;
 set_contrast_PMT(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  set_contrast_PMT(local_4);
  if (param_2 < local_4) break;
  average_level((uint *)(local_a * 6 + 0x2126),0x40,param_4,(undefined *)0x4e4);
  iVar2 = get_contrast();
  *(int *)(local_a * 6 + 0x212a) = iVar2 - param_3;
  uVar1 = *(uint *)(local_a * 6 + 0x2128);
  if ((uVar1 <= param_6) && ((uVar1 != param_6 || (*(uint *)(local_a * 6 + 0x2126) <= param_5))))
  {
   set_contrast_PMT(*(u16 *)(local_a * 6 + 0x212a));
   local_b = 1;
   uVar3 = xo_AH;
LAB_f000_1e59:
   return C11(uVar3,local_b); }
  local_a = local_a + 1; }
 local_b = 0;
 set_contrast_PMT(local_4 - param_3);
 uVar3 = xo_AH_00;
 goto LAB_f000_1e59;
/* ==== F1E64 F1D6:0104 quick_contrast_AC_old (no caller found) */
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
/* ==== F1EC8 F1D6:0168 quick_contrast_average (no caller found) */
void quick_contrast_average(void)
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 step_contrast_down_unused(0x180,0xfff,0x40,0x200,0xa800,1);
 return;
/* ==== F1F16 F1D6:01B6 quick_COMPO */
void quick_COMPO(void)
 scan_auto_DC();
 COMPO_start_gain();
 COMPO_brightness_search();
 return;
/* ==== F1F32 F1D6:01D2 fine_COMPO */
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
/* ==== F1F74 F1D6:0214 quick_contrast_brightness_old (no caller found) */
void quick_contrast_brightness_old(void)
 scan_auto_DC();
 set_brightness(0);
 quick_contrast_average();
 set_brightness(0x400);
 return;
/* ==== F1F9E F1D6:023E quick_contrast_if_needed */
void quick_contrast_if_needed(void)
 
 iVar1 = acb_already_good();
 if (iVar1 == 0) {
  quick_contrast_DC(); }
 return;
/* ==== F1FB8 F1FB:0008 AFC_in_400_C00_a_unused (no caller found) */
undefined1 near AFC_in_400_C00_a_unused(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x401) || (0xbff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== F1FF6 F1FB:0046 AFC_in_600_A00_a_unused (no caller found) */
undefined1 near AFC_in_600_A00_a_unused(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== F2034 F1FB:0084 old_OL_sweep_unused (no caller found) */
void old_OL_sweep_unused(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = get_OL();
 uVar7 = 0xe962;
 uVar6 = 0x2080;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_130 + 0x84));
 fp_store_f_local(uVar6,uVar7);
 uVar5 = fp_to_int();
 uVar2 = (uint)uVar5;
 if ((uVar2 == 0) || (7 < uVar2)) {
  if ((uVar2 < 8) || (0xd < uVar2)) {
   if ((uVar2 < 0xe) || (0x16 < uVar2)) {
    if ((uVar2 < 0x17) || (0x19 < uVar2)) {
     if ((uVar2 < 0x1a) || (0x27 < uVar2)) {
      local_e = 0x140;
      local_10 = 0x140;
      local_8 = 8; }
     else {
      local_e = 0x140;
      local_10 = 0x140;
      local_8 = 0xc; }
     goto LAB_f000_2133; }
    local_e = 0x180;
    local_10 = 0x180; }
   else {
    local_e = 0x200;
    local_10 = 0x200; } }
  else {
   local_e = 0x280;
   local_10 = 0x280; } }
 else {
  local_e = 0x300;
  local_10 = 0x300; }
 local_8 = 0x10;
LAB_f000_2133:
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
 uVar7 = 0x40;
 uVar6 = 0x4844;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_all(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
 delay_100(3);
 return;
/* ==== F2208 F1FB:0258 old_AFC_full_a_unused (no caller found) */
void near old_AFC_full_a_unused(void)
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 find_AFC_all(0,0xfff,0xc0,0x200,0xde6,0x40);
 AFC_in_400_C00_a_unused();
 return;
/* ==== F2264 F1FB:02B4 old_AFC_medium_a_unused (no caller found) */
void near old_AFC_medium_a_unused(void)
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 find_AFC_all(0x400,0xc00,0x40,0x200,0xfea,0x40);
 AFC_in_600_A00_a_unused();
 return;
/* ==== F22C0 F1FB:0310 old_AFC_wide_a_unused (no caller found) */
undefined2 near old_AFC_wide_a_unused(void)
 
 set_sample_clock(0,0x78);
 set_scan_pattern(0xfc);
 find_AFC_all(0x200,0xe00,0xc0,0x400,0xfea,0x40);
 uVar1 = get_AFC();
 if ((uVar1 < 0x501) || (0xaff < uVar1)) {
  return 0; }
 return 1;
/* ==== F233E F1FB:038E old_AFC_fine_low_mag_a_unused (no caller found) */
void near old_AFC_fine_low_mag_a_unused(void)
 
 set_sample_clock(0,0x82);
 set_scan_pattern(0xfc);
 local_a = get_AFC();
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_8 = local_a - 0x200;
  local_a = local_a + 0x200;
  local_c = 0x60; }
 else {
  local_8 = local_a - 0x180;
  local_a = local_a + 0x180;
  local_c = 0x40; }
 find_AFC_all(local_8,local_a,local_c,0x400,0x11ea,0x40);
 AFC_in_600_A00_a_unused();
 return;
/* ==== F23D8 F1FB:0428 old_AFC_fine_a_unused (no caller found) */
/* WARNING: Removing unreachable block (ram,0x000f244d) */
/* WARNING: Removing unreachable block (ram,0x000f2453) */
/* WARNING: Removing unreachable block (ram,0x000f247d) */
/* WARNING: Removing unreachable block (ram,0x000f2482) */
undefined1 near old_AFC_fine_a_unused(void)
 
 set_sample_clock(0,0x82);
 set_scan_pattern(0xfc);
 iVar1 = get_AFC();
 find_AFC_all(iVar1 - 0x180,iVar1 + 0x180,0x10,0x400,0x11ea,0x40);
 return 1;
/* ==== F2494 F1FB:04E4 old_AFC_fine_choice_a_unused (no caller found) */
void old_AFC_fine_choice_a_unused(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x48) {
  old_AFC_fine_low_mag_a_unused(); }
 else {
  old_AFC_fine_a_unused(); }
 return;
/* ==== F24BE F1FB:050E get_contrast_method (no caller found) */
void get_contrast_method(void)
 old_OL_sweep_unused();
 return;
/* ==== F24CE F1FB:051E old_AFC_centre_loop_a_unused (no caller found) */
undefined2 old_AFC_centre_loop_a_unused(void)
 
 uVar2 = 0x40;
 local_4 = 0;
 while( true ) {
  if (4 < local_4) {
   return uVar2; }
  cVar1 = old_AFC_full_a_unused();
  if (cVar1 != '\0') break;
  uVar2 = move_AFC_offset_into_OL();
  local_4 = local_4 + 1; }
 uVar2 = move_AFC_offset_into_OL();
 return uVar2;
/* ==== F2516 F1FB:0566 old_AFC_medium_then_fine_a_unused (no caller found) */
void old_AFC_medium_then_fine_a_unused(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x48) {
  uVar3 = old_AFC_wide_a_unused();
  if ((char)uVar3 == '\0') {
   move_AFC_offset_into_OL();
   old_AFC_wide_a_unused(); }
  cVar2 = old_AFC_fine_choice_a_unused();
  if (cVar2 != '\0') {
   return; }
  move_AFC_offset_into_OL();
  old_AFC_wide_a_unused(); }
 else {
  cVar2 = old_AFC_medium_a_unused();
  if (cVar2 == '\0') {
   move_AFC_offset_into_OL();
   old_AFC_medium_a_unused(); }
  cVar2 = old_AFC_fine_choice_a_unused();
  if (cVar2 != '\0') {
   return; }
  move_AFC_offset_into_OL();
  old_AFC_medium_a_unused(); }
 old_AFC_fine_choice_a_unused();
 return;
/* ==== F2570 F1FB:05C0 old_afd_by_AFC_a_unused (no caller found) */
void old_afd_by_AFC_a_unused(void)
 old_AFC_centre_loop_a_unused();
 old_AFC_medium_then_fine_a_unused();
 return;
/* ==== F2584 F1FB:05D4 auto_focus_BEI_a */
void auto_focus_BEI_a(void)
 
 save_magnification();
 uVar2 = OL_change();
 if (uVar2 < 6) {
  if (uVar2 < 4) {
   if (uVar2 < 2) {
    if (uVar2 == 0) {
     iVar6 = mag_changed();
     if (((iVar6 != 1) && (iVar6 = CL_changed(), iVar6 != 1)) &&
      (cVar4 = get_afd_level(), cVar4 != '\x03')) goto LAB_f000_25dd; }
    else {
     iVar6 = mag_changed();
     if ((iVar6 != 1) && (iVar6 = CL_changed(), iVar6 != 1)) {
LAB_f000_25dd:
      uVar2 = 3;
      goto LAB_f000_2609; } } }
   uVar2 = 2; }
  else {
   uVar2 = 1; } }
 else {
  uVar2 = 0; }
LAB_f000_2609:
 iVar6 = -0x1604;
 set_afd_level((char)uVar2);
 WD_changed_mm();
 cVar5 = SCARRY2((int)(auStackY_96 + 0x80),4);
 cVar4 = (int)(auStackY_96 + 0x84) < 0;
 fp_store_f_local(iVar6,uVar2);
 fp_compare_f(-0x6666,0x3e99,iVar6,uVar2);
 if (cVar5 == cVar4) {
  set_afd_level(0); }
 uVar2 = min_swing_for_focus();
 uVar3 = swing_now();
 if (uVar3 < uVar2) {
  set_afd_level(0); }
 iVar6 = kV_changed();
 if (iVar6 != 0) {
  set_afd_level(0); }
 uVar2 = zsensor_minus_EOS_distance();
 if (uVar2 < 6) {
  if (uVar2 == 0xffff) {
   uVar1 = 0xff;
   goto LAB_f000_268b; } }
 else {
  uVar1 = 0;
LAB_f000_268b:
  set_afd_level(uVar1); }
 scan_auto_AC();
 cVar4 = get_afd_level();
 if (cVar4 == '\0') {
LAB_f000_26da:
  afd_full_by_mag(); }
 else {
  cVar4 = get_afd_level();
  if (cVar4 != '\x01') {
   cVar4 = get_afd_level();
   if (cVar4 == '\x02') {
    afd_medium();
    goto LAB_f000_26e4; }
   cVar4 = get_afd_level();
   if (cVar4 == '\x03') {
    afd_fine();
    goto LAB_f000_26e4; }
   cVar4 = get_afd_level();
   if (cVar4 != -1) goto LAB_f000_26da;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_f000_26e4:
 send_AFC();
 save_OL_last_focus();
 save_CL_last_focus();
 save_kV_last_focus();
 save_mag_last_focus();
 return;
/* ==== F2702 F270:0002 old_contrast_usable_unused (no caller found) */
undefined1 near old_contrast_usable_unused(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 delay_10(5);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 average_level(&local_8,0x40,0x200,(undefined *)(u16 *)&target_average);
 if ((local_6 == 0) && (local_8 < 0x200)) {
  local_8 = 1;
  local_6 = 0; }
 else {
  iVar1 = 9;
  do {
   uVar2 = local_6 & 1;
   local_6 = local_6 >> 1;
   local_8 = (uint)(CONCAT12(uVar2 != 0,local_8) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 if (((local_6 == 0) && (local_8 < 0xb0)) && (0x50 < local_8)) {
  local_9 = 1; }
 else {
  local_9 = 0; }
 uVar2 = get_signal();
 if (uVar2 == 2) {
  local_9 = 1; }
 return local_9;
/* ==== F27D2 F270:00D2 AFC_in_400_C00_b_unused (no caller found) */
undefined1 AFC_in_400_C00_b_unused(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x401) || (0xbff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== F2810 F270:0110 AFC_in_600_A00_b_unused (no caller found) */
undefined1 AFC_in_600_A00_b_unused(void)
 
 uVar1 = get_AFC();
 if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== F284E F270:014E old_AFC_full_b_unused (no caller found) */
void near old_AFC_full_b_unused(void)
 set_sample_clock(0,100);
 set_scan_pattern(0);
 find_AFC_all(0,0xfff,0xc0,0x100,0xde6,0x40);
 AFC_in_400_C00_b_unused();
 return;
/* ==== F28AA F270:01AA old_AFC_full_low_mag_b_unused (no caller found) */
void near old_AFC_full_low_mag_b_unused(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 find_AFC_all(0,0xfff,0x100,0x200,0xde6,0x40);
 AFC_in_400_C00_b_unused();
 return;
/* ==== F2908 F270:0208 old_AFC_medium_b_unused (no caller found) */
void near old_AFC_medium_b_unused(void)
 set_sample_clock(0,100);
 set_scan_pattern(0);
 find_AFC_all(0x400,0xc00,0x40,0x100,0xfea,0x40);
 AFC_in_600_A00_b_unused();
 return;
/* ==== F2964 F270:0264 old_AFC_medium_c_unused (no caller found) */
void near old_AFC_medium_c_unused(void)
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 find_AFC_all(0x400,0xc00,0x40,0x200,0xfea,0x40);
 AFC_in_600_A00_b_unused();
 return;
/* ==== F29C2 F270:02C2 old_AFC_wide_b_unused (no caller found) */
undefined2 old_AFC_wide_b_unused(void)
 
 set_sample_clock(0,0x78);
 set_scan_pattern(0xfc);
 find_AFC_all(0x200,0xe00,0xc0,0x400,0xfea,0x40);
 uVar1 = get_AFC();
 if ((uVar1 < 0x501) || (0xaff < uVar1)) {
  return 0; }
 return 1;
/* ==== F2A40 F270:0340 old_AFC_fine_low_mag_b_unused (no caller found) */
void near old_AFC_fine_low_mag_b_unused(void)
 
 set_sample_clock(0,0x82);
 set_scan_pattern(0xfc);
 local_a = get_AFC();
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_8 = local_a - 0x200;
  local_a = local_a + 0x200;
  local_c = 0x60; }
 else {
  local_8 = local_a - 0x180;
  local_a = local_a + 0x180;
  local_c = 0x40; }
 find_AFC_all(local_8,local_a,local_c,0x400,0x11ea,0x40);
 AFC_in_600_A00_b_unused();
 return;
/* ==== F2ADC F270:03DC old_AFC_fine_b_unused (no caller found) */
/* WARNING: Removing unreachable block (ram,0x000f2b51) */
/* WARNING: Removing unreachable block (ram,0x000f2b57) */
/* WARNING: Removing unreachable block (ram,0x000f2b81) */
/* WARNING: Removing unreachable block (ram,0x000f2b86) */
undefined1 old_AFC_fine_b_unused(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar1 = get_AFC();
 find_AFC_all(iVar1 - 0x180,iVar1 + 0x180,0x10,0x200,0x11ea,0x40);
 return 1;
/* ==== F2B98 F270:0498 old_AFC_fine_choice_b_unused (no caller found) */
void old_AFC_fine_choice_b_unused(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x48) {
  old_AFC_fine_low_mag_b_unused(); }
 else {
  old_AFC_fine_b_unused(); }
 return;
/* ==== F2BC2 F270:04C2 get_stig_method (no caller found) */
void get_stig_method(void)
 afd_full_by_mag();
 return;
/* ==== F2BD4 F270:04D4 old_AFC_centre_loop_b_unused (no caller found) */
undefined2 old_AFC_centre_loop_b_unused(void)
 
 uVar3 = 0x40;
 local_4 = 0;
 while( true ) {
  if (4 < local_4) {
   return uVar3; }
  uVar1 = get_magnification();
  if (C11(xo_AH,uVar1) < 0x48) {
   cVar2 = old_AFC_full_low_mag_b_unused(); }
  else {
   cVar2 = old_AFC_full_b_unused(); }
  if (cVar2 != '\0') break;
  uVar3 = move_AFC_offset_into_OL();
  local_4 = local_4 + 1; }
 uVar3 = move_AFC_offset_into_OL();
 return uVar3;
/* ==== F2C2A F270:052A old_AFC_medium_then_fine_b_unused (no caller found) */
void old_AFC_medium_then_fine_b_unused(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x48) {
  uVar3 = old_AFC_wide_b_unused();
  if ((char)uVar3 == '\0') {
   move_AFC_offset_into_OL();
   old_AFC_wide_b_unused(); }
  cVar2 = old_AFC_fine_choice_b_unused();
  if (cVar2 != '\0') {
   return; }
  move_AFC_offset_into_OL();
  old_AFC_wide_b_unused(); }
 else {
  cVar2 = old_AFC_medium_b_unused();
  if (cVar2 == '\0') {
   move_AFC_offset_into_OL();
   old_AFC_medium_c_unused(); }
  cVar2 = old_AFC_fine_choice_b_unused();
  if (cVar2 != '\0') {
   return; }
  move_AFC_offset_into_OL();
  old_AFC_medium_c_unused(); }
 old_AFC_fine_choice_b_unused();
 return;
/* ==== F2C88 F270:0588 old_afd_by_AFC_b_unused (no caller found) */
void old_afd_by_AFC_b_unused(void)
 old_AFC_centre_loop_b_unused();
 old_AFC_medium_then_fine_b_unused();
 return;
/* ==== F2C9C F270:059C auto_focus_BEI_b */
void auto_focus_BEI_b(void)
 
 save_magnification();
 uVar2 = OL_change();
 if (uVar2 < 6) {
  if (uVar2 < 4) {
   if (uVar2 < 2) {
    if (uVar2 == 0) {
     iVar6 = mag_changed();
     if (((iVar6 != 1) && (iVar6 = CL_changed(), iVar6 != 1)) &&
      (cVar4 = get_afd_level(), cVar4 != '\x03')) goto LAB_f000_2cf5; }
    else {
     iVar6 = mag_changed();
     if ((iVar6 != 1) && (iVar6 = CL_changed(), iVar6 != 1)) {
LAB_f000_2cf5:
      uVar2 = 3;
      goto LAB_f000_2d21; } } }
   uVar2 = 2; }
  else {
   uVar2 = 1; } }
 else {
  uVar2 = 0; }
LAB_f000_2d21:
 iVar6 = -0x1604;
 set_afd_level((char)uVar2);
 WD_changed_mm();
 cVar5 = SCARRY2((int)(auStackY_96 + 0x80),4);
 cVar4 = (int)(auStackY_96 + 0x84) < 0;
 fp_store_f_local(iVar6,uVar2);
 fp_compare_f(-0x6666,0x3e99,iVar6,uVar2);
 if (cVar5 == cVar4) {
  set_afd_level(0); }
 uVar2 = min_swing_for_focus();
 uVar3 = swing_now();
 if (uVar3 < uVar2) {
  set_afd_level(0); }
 iVar6 = kV_changed();
 if (iVar6 != 0) {
  set_afd_level(0); }
 uVar2 = zsensor_minus_EOS_distance();
 if (uVar2 < 6) {
  if (uVar2 == 0xffff) {
   uVar1 = 0xff;
   goto LAB_f000_2da3; } }
 else {
  uVar1 = 0;
LAB_f000_2da3:
  set_afd_level(uVar1); }
 scan_auto_AC();
 cVar4 = get_afd_level();
 if (cVar4 == '\0') {
LAB_f000_2df2:
  afd_full_by_mag(); }
 else {
  cVar4 = get_afd_level();
  if (cVar4 != '\x01') {
   cVar4 = get_afd_level();
   if (cVar4 == '\x02') {
    afd_medium();
    goto LAB_f000_2dfc; }
   cVar4 = get_afd_level();
   if (cVar4 == '\x03') {
    afd_fine();
    goto LAB_f000_2dfc; }
   cVar4 = get_afd_level();
   if (cVar4 != -1) goto LAB_f000_2df2;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_f000_2dfc:
 send_AFC();
 save_OL_last_focus();
 save_CL_last_focus();
 save_kV_last_focus();
 save_mag_last_focus();
 return;
/* ==== F2E1A F2E1:000A set_flag_unused_d (no caller found) */
void set_flag_unused_d(void)
 flag_unused_d = 1;
 return;
/* ==== F2E2C F2E1:001C clear_flag_unused_d (no caller found) */
void clear_flag_unused_d(void)
 flag_unused_d = 0;
 return;
/* ==== F2E3E F2E1:002E get_flag_unused_d (no caller found) */
undefined1 get_flag_unused_d(void)
 return flag_unused_d;
/* ==== F2E4E F2E1:003E install_line_interrupt (no caller found) */
byte install_line_interrupt(void)
 
 vec_FC_off = 0x76;
 vec_FC_seg = 0xe05b;
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xef);
 return bVar1 & 0xef;
/* ==== F2E7A F2E1:006A mask_line_interrupt (no caller found) */
byte mask_line_interrupt(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 0x10);
 return bVar1 | 0x10;
/* ==== F2E9D F2E1:008D start_line_mode */
undefined2 near start_line_mode(void)
 out(4,9);
 return 9;
/* ==== F2EAE F2E1:009E start_line_mode_b (no caller found) */
undefined2 near start_line_mode_b(void)
 out(4,0xd);
 return 0xd;
/* ==== F2EBF F2E1:00AF read_sample_count (no caller found) */
void read_sample_count(void)
 sample_count_copy = in(2);
 return;
/* ==== F2ED0 F2E1:00C0 reset_line_scan */
void reset_line_scan(void)
 line_test_value = 0xff;
 line_read = 0;
 line_number = 0;
 line_block = 0;
 line_block_limit = 1;
 return;
/* ==== F2EF9 F2E1:00E9 set_line_scan_clock */
void near set_line_scan_clock(void)
 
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
/* ==== F2F62 F2E1:0152 line_scan_block */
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
/* ==== F3087 F2E1:0277 send_line_test_pattern (no caller found) */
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
/* ==== F3142 F313:0012 zsensor_average */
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
/* ==== F322E F313:00FE zsensor_result_mm */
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
/* ==== F32A8 F313:0178 clear_z_bins */
void near clear_z_bins(void)
 z_bin_counts = 0;
 z_bin_counts_p2 = 0;
 z_bin_counts_p4 = 0;
 z_bin_counts_p6 = 0;
 z_bin_counts_p8 = 0;
 return;
/* ==== F32D2 F313:01A2 store_z_bin */
void near store_z_bin(undefined2 *param_1,undefined2 param_2,int param_3,undefined1 param_4)
 
 if (param_3 - 0x12U < 5) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)((param_3 - 0x12U) * 2 + 0x1c5)) {
  case 0xf32ff:
   *(u8 *)(z_bin_counts + 0x5142) = (u8)param_3;
   *(u8 *)(z_bin_counts + 0x5156) = param_4;
   z_bin_counts = z_bin_counts + 1;
   z_bins_pF6 = z_bin_counts;
   break;
  case 0xf3322:
   *(u8 *)(z_bin_counts_p2 + 0x50c6) = (u8)param_3;
   *(u8 *)(z_bin_counts_p2 + 0x50da) = param_4;
   z_bin_counts_p2 = z_bin_counts_p2 + 1;
   z_bins_p7A = z_bin_counts_p2;
   break;
  case 0xf3344:
   *(u8 *)(z_bin_counts_p4 + 0x5088) = (u8)param_3;
   ((u8 *)&z_bins_p14)[z_bin_counts_p4] = param_4;
   z_bin_counts_p4 = z_bin_counts_p4 + 1;
   z_bins_p3C = z_bin_counts_p4;
   break;
  case 0xf3366:
   *(u8 *)(z_bin_counts_p6 + 0x5104) = (u8)param_3;
   *(u8 *)(z_bin_counts_p6 + 0x5118) = param_4;
   z_bin_counts_p6 = z_bin_counts_p6 + 1;
   z_bins_pB8 = z_bin_counts_p6;
   break;
  case 0xf3388:
   *(u8 *)(z_bin_counts_p8 + 0x5180) = (u8)param_3;
   *(u8 *)(z_bin_counts_p8 + 0x5194) = param_4;
   z_bin_counts_p8 = z_bin_counts_p8 + 1;
   z_bins_p134 = z_bin_counts_p8; } }
 *param_1 = local_8;
 param_1[1] = uStack_6;
 param_1[2] = uStack_4;
 return;
/* ==== F33C0 F313:0290 offset_for_distance */
int near offset_for_distance(undefined2 *param_1,undefined2 param_2,int param_3)
 
 local_8 = 0;
 local_e = (uint)(byte)local_e;
 for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
  for (local_6 = 0; local_6 < (int)((u16 *)&z_bins_p3C)[local_4 * 0x1f];
    local_6 = local_6 + 1) {
   out(0x12,((u8 *)&z_bins_p14)[local_4 * 0x3e + local_6]);
   delay_100(1);
   zsensor_average((uint *)C22(0x40,local_24));
   working_distance_mm((u16 *)C22(unaff_SS,auStackY_132 + 0x82));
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
 local_e = C11(local_e._1_1_,*(u8 *)(local_4 * 0x3e + local_6 + 0x5088));
 *param_1 = local_10;
 param_1[1] = local_e;
 param_1[2] = uStack_c;
 return local_8;
/* ==== F34B0 F313:0380 svc_1E14_z_table */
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
  zsensor_average((uint *)C22(0x40,local_14));
  working_distance_mm((u16 *)C22(unaff_SS,auStackY_12c + 0x82));
  uVar1 = fp_to_int();
  local_6 = (int)uVar1;
  store_z_bin(local_1a,0x40,local_6,(char)local_4); }
 out(0x12,z_bins_p14);
 out(0x10,0x99);
 _m5679 = C11(0x99,z_bins_p14);
 store_zsensor_offset(z_bins_p14);
 store_zsensor_gain((char)((uint3)_m5679 >> 8));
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
/* ==== F3626 F313:04F6 svc_1E14_z_check */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void svc_1E14_z_check(void)
 
 local_c = 0;
 local_e = 0x30;
 local_11 = -1;
 while (local_11 != '\0') {
  local_11 = send_2_words(0x14,4); }
 out(0x10,0x99);
 out(0x12,z_result_p1);
 zsensor_average((uint *)C22(0x40,local_1c));
 zsensor_average((uint *)C22(0x40,local_1c));
 delay_100(1);
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_12e + 0x82));
 uVar1 = fp_to_int();
 local_10 = (int)uVar1;
 if (local_10 != 0x30) {
  for (local_a = 0; local_a < 3; local_a = local_a + 1) {
   offset_for_distance((u16 *)&local_18,0x40,local_e);
   if (local_15 != '\0') {
    out(0x12,local_18);
    out(0x10,local_17);
    _m567c = C11(local_17,local_18);
    store_zsensor_offset(local_18);
    store_zsensor_gain((char)((uint3)_m567c >> 8));
    delay_100(1);
    zsensor_average((uint *)C22(0x40,local_20));
    uVar1 = zsensor_result_mm();
    z_result_p3 = (byte)uVar1;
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
/* ==== F37D4 F313:06A4 start_video_calibration */
void near start_video_calibration(void)
 
 iVar1 = request_io_bus();
 if (iVar1 == 1) {
  iVar1 = auto_allowed();
  if (iVar1 == 1) {
   select_video_input();
   set_scan_mode_hw(0);
   io_board_write(0xf3,0x88,'\0',0);
   io_board_write(0xf3,0x84,'\0',0x20);
   delay_100(1); } }
 return;
/* ==== F382E F313:06FE end_video_calibration */
void near end_video_calibration(void)
 
 release_io_bus();
 local_3 = -1;
 while (local_3 != '\0') {
  bVar1 = get_scan_mode_number();
  local_3 = send_1_word(bVar1 & 0xf); }
 return;
/* ==== F386A F313:073A video_average_once */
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
/* ==== F392C F313:07FC svc_1E13_video_offset */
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
 _m567f = C11(0x80,(u8)local_4);
 video_result = video_average_once();
 store_video_gain((char)((uint3)_m567f >> 8));
 store_video_offset((char)_m567f);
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
/* ==== F3A5E F313:092E send_8901_OL_fine */
undefined2 near send_8901_OL_fine(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_OL_fine();
  uVar1 = send_2_words(1,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== F3A90 F313:0960 OL_sweep_C0 */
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
 uVar5 = 0x4844;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_all(uVar2,uVar3,local_8,local_a,uVar5,uVar6);
 send_focus_debug();
 return;
/* ==== F3B82 F313:0A52 OL_sweep_20 (no caller found) */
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
 uVar5 = 0x4844;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 find_OL_all(uVar2,uVar3,local_8,local_a,uVar5,uVar6);
 send_focus_debug();
 return;
/* ==== F3C74 F313:0B44 svc_1E12_OL_WD */
void svc_1E12_OL_WD(void)
 
 cmd_5201_acb();
 iVar1 = request_io_bus();
 if (iVar1 == 1) {
  iVar1 = auto_allowed();
  if (iVar1 == 1) {
   send_started(0x5304);
   OL_sweep_C0(); } }
 release_io_bus();
 send_OL();
 send_8901_OL_fine();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== F3CD8 F3CD:0008 send_bias_coarse */
void near send_bias_coarse(uint param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)param_1);
  bias_coarse_now = param_1; }
 return;
/* ==== F3D10 F3CD:0040 send_bias_fine */
void near send_bias_fine(uint param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)param_1);
  bias_fine_now = param_1; }
 return;
/* ==== F3D48 F3CD:0078 send_1E10_started */
void near send_1E10_started(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x10,4,(u8)param_1,0); }
 return;
/* ==== F3D7E F3CD:00AE send_1E10_finished */
void near send_1E10_finished(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x10,2,(u8)param_1,0); }
 return;
/* ==== F3DB4 F3CD:00E4 send_1E11_stopped */
undefined2 near send_1E11_stopped(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_2_words(0x11,4);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== F3DE4 F3CD:0114 get_load_current_seen */
undefined2 near get_load_current_seen(void)
 return load_current_seen;
/* ==== F3DF4 F3CD:0124 get_load_current_target */
undefined2 near get_load_current_target(void)
 return load_current_target;
/* ==== F3E04 F3CD:0134 bias_to_maximum */
void near bias_to_maximum(void)
 
 send_bias_coarse(0xff);
 send_bias_fine(0xff);
 local_4 = 0x800;
 do {
  bVar1 = local_4 != 0;
  local_4 = local_4 + -1; } while (bVar1);
 receive_message(0x405282);
 return;
/* ==== F3E3E F3CD:016E load_current_reached */
undefined2 near load_current_reached(void)
 
 uVar1 = get_load_current_target();
 uVar2 = get_load_current_seen();
 if (uVar2 < uVar1) {
  return 0; }
 return 1;
/* ==== F3E5E F3CD:018E set_kV_and_wait_4702 */
void near set_kV_and_wait_4702(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((u8)param_1); }
 start_timeout(0xfe,0xe05b,0xfa);
 do {
  receive_message(0x405282);
  if (bias_message == 0x4702) break;
  iVar2 = timeout_running(); } while (iVar2 != 0);
 stop_timeout();
 delay_1000(7);
 cVar1 = get_1E07_running();
 if (cVar1 != '\0') {
  start_timer0_reports(8,0xe05b); }
 local_6 = 0x800;
 while (local_6 != 0) {
  receive_message(0x405282);
  local_6 = local_6 + -1; }
 return;
/* ==== F3F0A F3CD:023A send_bias_result */
void near send_bias_result(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(2); }
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(1,(u8)param_1,(char)bias_coarse_now,(char)bias_fine_now); }
 return;
/* ==== F3F5A F3CD:028A bias_start_values */
undefined4 near bias_start_values(int param_1)
 
 bVar4 = &uStack0000 == (u8 *)0x8;
 piVar3 = (int *)&word_03_bias_fine;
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
  case 0xf3fa6:
   local_6 = 0xff;
   break;
  case 0xf3fad:
   local_6 = 0xb4;
   break;
  case 0xf3fb4:
   local_6 = 0xa0;
   break;
  case 0xf3fbb:
   local_6 = 0x8c;
   break;
  case 0xf3fc2:
   local_6 = 100;
   break;
  case 0xf3fc9:
   local_6 = 0x50;
   break;
  case 0xf3fd0:
   local_6 = 0x3c;
   local_4 = 0xfa;
   goto LAB_f000_3fe6;
  case 0xf3fdc:
   local_6 = 0x1e; }
  local_4 = 200; }
LAB_f000_3fe6:
 local_7 = -1;
 while (local_7 != '\0') {
  local_7 = send_4_words(1,(char)param_1,(char)local_6,(char)local_4); }
 bias_coarse_now = local_6;
 bias_fine_now = local_4;
 return C22(local_4,local_6);
/* ==== F402A F3CD:035A bias_coarse_search */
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
  uVar2 = 0x52;
  receive_message(0x405282);
  while ((bias_message >> 8 != 0x62 && ((param_1 | 0x8200) != bias_message))) {
   iVar3 = 0x40;
   param_1 = 0x5282;
   uVar2 = 0xf9;
   receive_message(0x405282);
   if (iVar3 == 0) break;
   if (bias_message == 0x1e11) goto LAB_f000_409e; }
  if (bias_message >> 8 == 0x62) {
LAB_f000_40cb:
   load_current_seen = bias_message & 0xff;
   if (load_current_target - 6U <= load_current_seen) {
    uVar2 = 1;
    break; } }
  else if ((param_1 | 0x8200) == bias_message) {
   for (iVar3 = 0x100; (bias_message >> 8 != 0x62 && (iVar3 != 0)); iVar3 = iVar3 + -1) {
    iVar3 = 0x40;
    param_1 = 0x5282;
    uVar2 = 0xf9;
    receive_message(0x405282);
    if (bias_message == 0x1e11) goto LAB_f000_409e; }
   if (bias_message >> 8 == 0x62) goto LAB_f000_40cb; }
  if ((load_current_target - load_current_seen < 0x29) || (param_1 < 5)) {
   if ((0x14 < load_current_target - load_current_seen) && (3 < param_1)) {
    param_1 = param_1 - 1; } }
  else {
   param_1 = param_1 - 2; }
  if (bias_coarse_now == 0) break; }
LAB_f000_416d:
 bias_coarse_now = param_1;
 return C11((char)(param_1 >> 8),uVar2);
LAB_f000_409e:
 send_1E11_stopped();
 uVar2 = 0xff;
 goto LAB_f000_416d;
/* ==== F417C F3CD:04AC bias_fine_search */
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
  uVar2 = 0x52;
  receive_message(0x405282);
  while ((bias_message >> 8 != 0x62 && ((param_1 | 0x8300) != bias_message))) {
   iVar3 = 0x40;
   param_1 = 0x5282;
   uVar2 = 0xf9;
   receive_message(0x405282);
   if (iVar3 == 0) break;
   if (bias_message == 0x1e11) goto LAB_f000_41f0; }
  if (bias_message >> 8 == 0x62) {
LAB_f000_421d:
   load_current_seen = bias_message & 0xff;
   if (load_current_target <= load_current_seen) {
    uVar2 = 1;
    break; } }
  else if ((param_1 | 0x8300) == bias_message) {
   for (iVar3 = 0x100; (bias_message >> 8 != 0x62 && (iVar3 != 0)); iVar3 = iVar3 + -1) {
    iVar3 = 0x40;
    param_1 = 0x5282;
    uVar2 = 0xf9;
    receive_message(0x405282);
    if (bias_message == 0x1e11) goto LAB_f000_41f0; }
   if (bias_message >> 8 == 0x62) goto LAB_f000_421d; }
  if ((load_current_target - load_current_seen < 0x29) || (param_1 < 5)) {
   if ((0x14 < load_current_target - load_current_seen) && (3 < param_1)) {
    param_1 = param_1 - 1; } }
  else {
   param_1 = param_1 - 2; }
  if (bias_fine_now == 0) break; }
LAB_f000_42b9:
 bias_fine_now = param_1;
 return C11((char)(param_1 >> 8),uVar2);
LAB_f000_41f0:
 send_1E11_stopped();
 uVar2 = 0xff;
 goto LAB_f000_42b9;
/* ==== F42C8 F3CD:05F8 svc_1E10_gun_bias */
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
/* ==== F4378 F437:0008 reset_wobble_angle */
void reset_wobble_angle(void)
 wobble_angle = 0;
 return;
/* ==== F438A F437:001A save_stig_for_wobble */
void save_stig_for_wobble(void)
 wobble_saved_X = get_stig_X();
 wobble_saved_Y = get_stig_Y();
 return;
/* ==== F43A6 F437:0036 get_stig_before_wobble */
undefined4 near get_stig_before_wobble(void)
 return C22(wobble_saved_Y,wobble_saved_X);
/* ==== F43CA F437:005A stig_X_wobble */
undefined4 stig_X_wobble(void)
 
 local_9 = -1;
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
  while (local_9 != '\0') {
   local_9 = send_2_words(0,local_4); }
  iVar3 = 8; }
 else {
  iVar3 = timeout_running();
  iVar3 = iVar3 + -1; }
 set_timeout_left(iVar3);
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== F458A F437:021A stig_Y_wobble */
undefined4 stig_Y_wobble(void)
 
 local_9 = -1;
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
  while (local_9 != '\0') {
   local_9 = send_2_words(0,local_4); }
  iVar3 = 8; }
 else {
  iVar3 = timeout_running();
  iVar3 = iVar3 + -1; }
 set_timeout_left(iVar3);
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== F4D46 F4D4:0006 svc_1E0B_scan_table_hw (no caller found) */
void svc_1E0B_scan_table_hw(undefined1 param_1,uint param_2,undefined1 param_3)
 
 local_3 = (byte)param_2 & 0xf;
 iVar1 = (int)(param_2 & 0xff) >> 4;
 local_4 = (byte)iVar1;
 if ((local_3 < 4) && (local_4 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)local_3 * 2 + 0x53c4) = C11(param_2._1_1_,param_3);
  io_board_write(0xf3,0x90,-0x50,*(uint *)(iVar1 * 8 + (uint)local_3 * 2 + 0x53c4));
  uStack0005 = 0x8b;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4DF6 F4D4:00B6 svc_1E0B_scan_table_shadow */
void svc_1E0B_scan_table_shadow(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x53c4) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x8b;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4E7A F4E7:000A svc_1E0A_scan_table_hw (no caller found) */
void svc_1E0A_scan_table_hw(undefined1 param_1,uint param_2,undefined1 param_3)
 
 local_3 = (byte)param_2 & 0xf;
 iVar1 = (int)(param_2 & 0xff) >> 4;
 local_4 = (byte)iVar1;
 if ((local_3 < 4) && (local_4 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)local_3 * 2 + 0x5364) = C11(param_2._1_1_,param_3);
  io_board_write(0xf3,0x8c,-0x54,*(uint *)(iVar1 * 8 + (uint)local_3 * 2 + 0x5364));
  uStack0005 = 0x8a;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4F2A F4E7:00BA svc_1E0A_scan_table_shadow */
void svc_1E0A_scan_table_shadow(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x5364) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x8a;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4FAE F4FA:000E svc_1E09_scan_table_hw (no caller found) */
void svc_1E09_scan_table_hw(undefined1 param_1,uint param_2,undefined1 param_3)
 
 local_3 = (byte)param_2 & 0xf;
 iVar1 = (int)(param_2 & 0xff) >> 4;
 local_4 = (byte)iVar1;
 if ((local_3 < 4) && (local_4 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)local_3 * 2 + 0x5394) = C11(param_2._1_1_,param_3);
  io_board_write(0xf3,0x91,-0x50,*(uint *)(iVar1 * 8 + (uint)local_3 * 2 + 0x5394));
  uStack0005 = 0x89;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F505E F4FA:00BE svc_1E09_scan_table_shadow */
void svc_1E09_scan_table_shadow(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x5394) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x89;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F50E2 F50E:0002 svc_1E08_scan_table_hw (no caller found) */
void svc_1E08_scan_table_hw(undefined1 param_1,uint param_2,undefined1 param_3)
 
 local_3 = (byte)param_2 & 0xf;
 iVar1 = (int)(param_2 & 0xff) >> 4;
 local_4 = (byte)iVar1;
 if ((local_3 < 4) && (local_4 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)local_3 * 2 + 0x5334) = C11(param_2._1_1_,param_3);
  io_board_write(0xf3,0x8d,-0x54,*(uint *)(iVar1 * 8 + (uint)local_3 * 2 + 0x5334));
  uStack0005 = 0x88;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F5192 F50E:00B2 svc_1E08_scan_table_shadow */
void svc_1E08_scan_table_shadow(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x5334) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x88;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F5216 F521:0006 write_1E04_WD_zero (no caller found) */
void write_1E04_WD_zero(void)
 
 if (((in_stack_00000044 == 0x1e04) && (OL < 0x735)) && (0x6b7 < OL)) {
  WD_zero_offset = OL - 0x6f3;
  eos_lens_currents_hw();
  calc_focus_distance_hw(); }
 return;
/* ==== F524C F521:003C svc_1E04_WD_zero */
void svc_1E04_WD_zero(void)
 
 if (((in_stack_00000044 == 0x1e04) && (OL < 0x735)) && (0x6b7 < OL)) {
  WD_zero_offset = OL - 0x6f3;
  eos_lens_currents_shadow();
  calc_focus_distance(); }
 return;
/* ==== F5282 F528:0002 calc_focus_distance_hw (no caller found) */
void calc_focus_distance_hw(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 eos_magnification_limits_hw();
 write_scan_offsets_hw();
 write_scan_fine_tables_hw();
 eos_AFC_alignment_hw();
 eos_stig_rotation_hw();
 return;
/* ==== F5306 F528:0086 calc_focus_distance_b (no caller found) */
void calc_focus_distance_b(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 return;
/* ==== F5371 F528:00F1 calc_focus_distance_c (no caller found) */
void calc_focus_distance_c(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 return;
/* ==== F53DC F528:015C calc_focus_distance */
void calc_focus_distance(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 eos_magnification_limits_shadow();
 empty_F56BA();
 empty_F55F9();
 eos_AFC_alignment_shadow();
 eos_stig_rotation_shadow();
 return;
/* ==== F5460 F528:01E0 calc_focus_distance_d (no caller found) */
void calc_focus_distance_d(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 return;
/* ==== F54CB F528:024B calc_focus_distance_e */
void calc_focus_distance_e(void)
 
 fp_mul_mem_f();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 return;
/* ==== F5536 F553:0006 write_scan_fine_tables_hw */
void write_scan_fine_tables_hw(void)
 
 bVar1 = scan_range_row;
 local_3 = scan_range & 0xf;
 if (local_3 == 0) {
  local_3 = 4; }
 local_3 = local_3 - 1;
 io_board_write(0xf3,0x8d,-0x54,*(uint *)((uint)scan_range_row * 8 + (uint)local_3 * 2 + 0x5334));
 io_board_write(0xf3,0x8c,-0x54,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x5364));
 io_board_write(0xf3,0x91,-0x50,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x5394));
 io_board_write(0xf3,0x90,-0x50,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x53c4));
 return;
/* ==== F55F9 F553:00C9 empty_F55F9 */
void empty_F55F9(void)
 return;
/* ==== F5624 F562:0004 write_scan_offsets_hw */
void write_scan_offsets_hw(void)
 
 local_3 = scan_range & 0xf;
 if (local_3 == 0) {
  local_3 = 4; }
 local_3 = local_3 - 1;
 if (local_3 < 4) {
  io_board_write(0xf1,0x58,'\0',(uint)*(byte *)(local_3 + 0x54e6));
  io_board_write(0xf1,0x59,'\0',(uint)*(byte *)(local_3 + 0x54ea));
  io_board_write(0xf1,0x54,'\0',(uint)*(byte *)(local_3 + 0x54ee));
  io_board_write(0xf1,0x55,'\0',(uint)*(byte *)(local_3 + 0x54f2)); }
 return;
/* ==== F56BA F562:009A empty_F56BA */
void empty_F56BA(void)
 return;
/* ==== F56E4 F56E:0004 svc_1E03_scan_offset_hw (no caller found) */
void svc_1E03_scan_offset_hw(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54f2) = param_2._1_1_;
  io_board_write(0xf1,0x55,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x54f2)); }
 return;
/* ==== F573B F56E:005B svc_1E03_scan_offset_shadow */
void svc_1E03_scan_offset_shadow(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54f2) = param_2._1_1_; }
 return;
/* ==== F577E F577:000E svc_1E02_scan_offset_hw (no caller found) */
void svc_1E02_scan_offset_hw(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54ea) = param_2._1_1_;
  io_board_write(0xf1,0x59,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x54ea)); }
 return;
/* ==== F57D5 F577:0065 svc_1E02_scan_offset_shadow */
void svc_1E02_scan_offset_shadow(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54ea) = param_2._1_1_; }
 return;
/* ==== F5818 F581:0008 svc_1E01_scan_offset_hw (no caller found) */
void svc_1E01_scan_offset_hw(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54ee) = param_2._1_1_;
  io_board_write(0xf1,0x54,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x54ee)); }
 return;
/* ==== F586F F581:005F svc_1E01_scan_offset_shadow */
void svc_1E01_scan_offset_shadow(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54ee) = param_2._1_1_; }
 return;
/* ==== F58B2 F58B:0002 svc_1E00_scan_offset_hw (no caller found) */
void svc_1E00_scan_offset_hw(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54e6) = param_2._1_1_;
  io_board_write(0xf1,0x58,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x54e6)); }
 return;
/* ==== F5909 F58B:0059 svc_1E00_scan_offset_shadow */
void svc_1E00_scan_offset_shadow(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54e6) = param_2._1_1_; }
 return;
/* ==== F594C F594:000C svc_1F09_OL_WD_hw (no caller found) */
void svc_1F09_OL_WD_hw(undefined2 param_1,uint param_2)
 
 uVar3 = param_2 >> 8;
 uVar2 = uVar3 * 10;
 if ((0x1d < uVar2) && (uVar2 < 0x21e)) {
  local_4 = *(u16 *)(uVar3 * 0x14 + 0x1ca);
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
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x11c);
    iVar4 = (uint)uVar7 - *puVar1;
    iVar6 = ((int)((ulong)uVar7 >> 0x10) - *(int *)((uint)local_8[3] * 4 + 0x11e)) -
        (uint)((uint)uVar7 < *puVar1); }
   else {
    uVar7 = long_multiply(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x11c);
    iVar4 = (uint)uVar7 + *puVar1;
    iVar6 = (int)((ulong)uVar7 >> 0x10) + *(int *)((uint)local_8[3] * 4 + 0x11e) +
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
/* ==== F5BEF F594:02AF tbl_1F09_OL_WD */
void tbl_1F09_OL_WD(undefined2 param_1,uint param_2)
 
 uVar3 = param_2 >> 8;
 uVar2 = uVar3 * 10;
 if ((0x1d < uVar2) && (uVar2 < 0x21e)) {
  local_4 = *(u16 *)(uVar3 * 0x14 + 0x1ca);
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
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x11c);
    iVar4 = (uint)uVar7 - *puVar1;
    iVar6 = ((int)((ulong)uVar7 >> 0x10) - *(int *)((uint)local_8[3] * 4 + 0x11e)) -
        (uint)((uint)uVar7 < *puVar1); }
   else {
    uVar7 = long_multiply(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x11c);
    iVar4 = (uint)uVar7 + *puVar1;
    iVar6 = (int)((ulong)uVar7 >> 0x10) + *(int *)((uint)local_8[3] * 4 + 0x11e) +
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
  empty_F56BA();
  empty_F55F9();
  eos_stig_rotation_shadow();
  eos_AFC_alignment_shadow();
  calc_focus_distance(); }
 return;
/* ==== F5E6A F5E6:000A svc_1F06_stig_table_hw (no caller found) */
void svc_1F06_stig_table_hw(undefined2 param_1,undefined2 param_2)
 
 if (param_1._1_1_ == '\x06') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 7) && ((byte)iVar2 < 8)) {
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x53f4) = in_stack_00000048;
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x53f6) = in_stack_0000004a;
   stig_table_lock = 0xff; } }
 if (param_1._1_1_ == '\a') {
  if (((param_2._1_1_ & 0xf) < 7) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 8)) {
   stig_table_lock = param_2._1_1_; } }
 if ((param_1._1_1_ == '\b') && (stig_table_lock != 0xff)) {
  *(u16 *)
  (((int)(uint)stig_table_lock >> 4) * 0x1c + (uint)(stig_table_lock & 0xf) * 4 + 0x53f4) =
    stig_X;
  *(u16 *)
  (((int)(uint)stig_table_lock >> 4) * 0x1c + (uint)(stig_table_lock & 0xf) * 4 + 0x53f6) =
    stig_Y;
  stig_table_word_1 = stig_X;
  stig_table_word_2 = stig_Y;
  stig_table_lock = 0xff; }
 return;
/* ==== F5F84 F5E6:0124 svc_1F06_stig_table_shadow */
void svc_1F06_stig_table_shadow(undefined2 param_1,undefined2 param_2)
 
 if (param_1._1_1_ == '\x06') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 7) && ((byte)iVar2 < 8)) {
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x53f4) = in_stack_00000048;
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x53f6) = in_stack_0000004a;
   stig_table_lock = 0xff; } }
 if (param_1._1_1_ == '\a') {
  if (((param_2._1_1_ & 0xf) < 7) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 8)) {
   stig_table_lock = param_2._1_1_; } }
 if ((param_1._1_1_ == '\b') && (stig_table_lock != 0xff)) {
  *(u16 *)
  (((int)(uint)stig_table_lock >> 4) * 0x1c + (uint)(stig_table_lock & 0xf) * 4 + 0x53f4) =
    stig_X;
  *(u16 *)
  (((int)(uint)stig_table_lock >> 4) * 0x1c + (uint)(stig_table_lock & 0xf) * 4 + 0x53f6) =
    stig_Y;
  stig_table_word_1 = stig_X;
  stig_table_word_2 = stig_Y;
  stig_table_lock = 0xff; }
 return;
/* ==== F609E F609:000E svc_1F03_AFC_alignment_hw (no caller found) */
void __cdecl16far
svc_1F03_AFC_alignment_hw(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 if (param_1._1_1_ == '\x03') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 3) && ((byte)iVar2 < 3)) {
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x54d4) = param_3._1_1_;
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x54d5) = param_4._1_1_;
   AFC_table_lock = 0xff; } }
 if (param_1._1_1_ == '\x04') {
  if (((param_2._1_1_ & 0xf) < 3) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 3)) {
   AFC_table_lock = param_2._1_1_; } }
 if ((param_1._1_1_ == '\x05') && (AFC_table_lock != 0xff)) {
  *(u8 *)(((int)(uint)AFC_table_lock >> 4) * 6 + (uint)(AFC_table_lock & 0xf) * 2 + 0x54d4)
    = val_91_AFC_align_X;
  *(u8 *)(((int)(uint)AFC_table_lock >> 4) * 6 + (uint)(AFC_table_lock & 0xf) * 2 + 0x54d5)
    = val_92_AFC_align_Y;
  AFC_table_lock = 0xff; }
 return;
/* ==== F61A1 F609:0111 svc_1F03_AFC_alignment_shadow */
void __cdecl16far
svc_1F03_AFC_alignment_shadow(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 if (param_1._1_1_ == '\x03') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 3) && ((byte)iVar2 < 3)) {
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x54d4) = param_3._1_1_;
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x54d5) = param_4._1_1_;
   AFC_table_lock = 0xff; } }
 if (param_1._1_1_ == '\x04') {
  if (((param_2._1_1_ & 0xf) < 3) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 3)) {
   AFC_table_lock = param_2._1_1_; } }
 if ((param_1._1_1_ == '\x05') && (AFC_table_lock != 0xff)) {
  *(u8 *)(((int)(uint)AFC_table_lock >> 4) * 6 + (uint)(AFC_table_lock & 0xf) * 2 + 0x54d4)
    = val_91_AFC_align_X;
  *(u8 *)(((int)(uint)AFC_table_lock >> 4) * 6 + (uint)(AFC_table_lock & 0xf) * 2 + 0x54d5)
    = val_92_AFC_align_Y;
  AFC_table_lock = 0xff; }
 return;
/* ==== F62A4 F62A:0004 eos_detector_polarity_hw (no caller found) */
void eos_detector_polarity_hw(char param_1)
 if (param_1 == '\0') {
  detector_relays = detector_relays | 0x80;
  io_board_write(0xf2,0xa0,'\0',(uint)detector_relays); }
 if (param_1 == '\x01') {
  detector_relays = detector_relays & 0x7f;
  io_board_write(0xf2,0xa0,'\0',(uint)detector_relays); }
 return;
/* ==== F62F4 F62A:0054 eos_detector_polarity_shadow */
void eos_detector_polarity_shadow(char param_1)
 if (param_1 == '\0') {
  detector_relays = detector_relays | 0x80; }
 if (param_1 == '\x01') {
  detector_relays = detector_relays & 0x7f; }
 return;
/* ==== F6316 F631:0006 eos_BEI_gain_hw (no caller found) */
void eos_BEI_gain_hw(byte param_1)
 if (param_1 < 8) {
  BEI_gain_relays = BEI_gain_relays & 0x80 | param_1;
  io_board_write(0xf2,0xb0,'\0',(uint)BEI_gain_relays); }
 else if ((0x7f < param_1) || (param_1 < 0x88)) {
  BEI_gain_relays = BEI_gain_relays & 0x80 | param_1 & 0x7f; }
 return;
/* ==== F6371 F631:0061 eos_BEI_gain_shadow */
void eos_BEI_gain_shadow(byte param_1)
 
 if (7 < param_1) {
  if ((param_1 < 0x80) && (0x87 < param_1)) {
   return; }
  param_1 = param_1 & 0x7f; }
 local_3 = BEI_gain_relays & 0x80;
 BEI_gain_relays = local_3 | param_1;
 return;
/* ==== F63B2 F63B:0002 eos_shadow_switch_hw (no caller found) */
void eos_shadow_switch_hw(char param_1)
 if (param_1 == '\0') {
  BEI_gain_relays = BEI_gain_relays | 0x80;
  io_board_write(0xf2,0xb0,'\0',(uint)BEI_gain_relays); }
 if (param_1 == '\x01') {
  BEI_gain_relays = BEI_gain_relays & 0x7f;
  io_board_write(0xf2,0xb0,'\0',(uint)BEI_gain_relays); }
 return;
/* ==== F6402 F63B:0052 eos_shadow_switch_shadow */
void eos_shadow_switch_shadow(char param_1)
 if (param_1 == '\0') {
  BEI_gain_relays = BEI_gain_relays | 0x80; }
 if (param_1 == '\x01') {
  BEI_gain_relays = BEI_gain_relays & 0x7f; }
 return;
/* ==== F6424 F642:0004 select_signal (no caller found) */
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
    local_4 = 0x400; } } }
 else if (param_1 < 0x17) {
  if ((param_1 != 0x16) && (param_1 != 0x14)) {
   local_4 = contrast_other;
   pmt_law(contrast_other,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8))
   ;
   io_board_write(0xf2,0xb4,'\0',~(uint)local_8);
   io_board_write(0xf2,0xb8,'\0',~(uint)local_7); }
  local_9 = 1;
  local_6 = brightness_other;
  local_4 = 0x400;
  io_board_write(0xf2,200,'\0',0);
  io_board_write(0xf2,200,'\0',param_1 & 7 | 0x80); }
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
/* ==== F6713 F642:02F3 select_signal_shadow */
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
        (u8 *)C22(unaff_SS,&local_8)); } } }
 else if (param_1 < 0x17) {
  if ((param_1 != 0x16) && (param_1 != 0x14)) {
   local_4 = contrast_other;
   pmt_law(contrast_other,(u8 *)C22(unaff_SS,&local_7),
       (u8 *)C22(unaff_SS,&local_8)); }
  local_9 = 1;
  local_6 = brightness_other; }
 if ((param_1 < 0x10) && (0xf < signal_now)) {
  local_4 = 0;
  pmt_law(0,(u8 *)C22(unaff_SS,&local_7),(u8 *)C22(unaff_SS,&local_8)); }
 detector_relays = detector_relays & 0xfc | local_9;
 signal_now = param_1;
 return;
/* ==== F68B4 F68B:0004 set_scan_mode_hw */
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
/* ==== F698E F68B:00DE set_scan_mode_shadow */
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
 empty_F56BA();
 empty_F55F9();
 eos_AFC_alignment_shadow();
 scan_range_row = param_1;
 return;
/* ==== F6A34 F68B:0184 get_detector_relays (no caller found) */
undefined1 get_detector_relays(void)
 return detector_relays;
/* ==== F6A45 F68B:0195 get_scan_range (no caller found) */
undefined1 get_scan_range(void)
 return scan_range;
/* ==== F6A56 F68B:01A6 get_scan_mode_hw (no caller found) */
undefined1 get_scan_mode_hw(void)
 return scan_mode_hw;
/* ==== F6A67 F68B:01B7 get_scan_mode_relays (no caller found) */
undefined1 get_scan_mode_relays(void)
 return scan_mode_relays;
/* ==== F6A78 F68B:01C8 get_scan_widths (no caller found) */
void get_scan_widths(undefined2 *param_1)
 *param_1 = scan_widths;
 ((u16 *)param_1)[1] = scan_widths_p2;
 return;
/* ==== F6A94 F68B:01E4 get_scan_mode_number */
undefined1 get_scan_mode_number(void)
 return scan_mode_number;
/* ==== F6AA6 F6AA:0006 eos_dynamic_focus_onoff_hw */
void eos_dynamic_focus_onoff_hw(char param_1)
 
 if (param_1 == '\x01') {
  local_3 = 0x21;
  dynamic_focus_p1 = 1;
  eos_dynamic_focus_amount_hw(dynamic_focus | 0xc00); }
 if (param_1 == '\0') {
  local_3 = 0;
  dynamic_focus_p1 = 0;
  io_board_write(0xf0,0x10,'\0',0xf); }
 io_board_write(0xf3,0x84,'\0',0);
 io_board_write(0xf3,0x88,'\0',(uint)local_3);
 return;
/* ==== F6B31 F6AA:0091 eos_dynamic_focus_onoff_shadow */
void eos_dynamic_focus_onoff_shadow(char param_1)
 if (param_1 == '\x01') {
  dynamic_focus_p1 = 1;
  eos_dynamic_focus_amount_shadow(dynamic_focus | 0xc00); }
 if (param_1 == '\0') {
  dynamic_focus_p1 = 0; }
 return;
/* ==== F6B82 F6B8:0002 eos_dynamic_focus_amount_hw */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void eos_dynamic_focus_amount_hw(uint param_1)
 
 if (param_1 >> 8 == 0xc) {
  _m0588 = param_1 & 0xff; }
 if (param_1 >> 8 == 0x2c) {
  uVar1 = (int)(char)param_1 + _m0588;
  _m0588 = uVar1 & 0xff;
  if (0xff < (int)uVar1) {
   _m0588 = 0xff; }
  if ((int)uVar1 < 0) {
   _m0588 = 0; } }
 if (dynamic_focus_p1 == '\x01') {
  local_5 = magnification >> 5;
  uVar1 = (uint)*(byte *)((magnification & 0x1f) + 6);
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
  long_multiply(_m0588,0);
  uVar1 = long_divide_unsigned(uVar1,iVar3);
  io_board_write(0xf0,9,'(',uVar1);
  io_board_write(0xf0,0x10,'\0',(uint)local_5); }
 return;
/* ==== F6D22 F6B8:01A2 eos_dynamic_focus_amount_shadow */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void eos_dynamic_focus_amount_shadow(uint param_1)
 
 if (param_1 >> 8 == 0xc) {
  _m0588 = param_1 & 0xff; }
 if (param_1 >> 8 == 0x2c) {
  uVar1 = (int)(char)param_1 + _m0588;
  _m0588 = uVar1 & 0xff;
  if (0xff < (int)uVar1) {
   _m0588 = 0xff; }
  if ((int)uVar1 < 0) {
   _m0588 = 0; } }
 if (dynamic_focus_p1 == '\x01') {
  uVar1 = (uint)*(byte *)((magnification & 0x1f) + 6);
  iVar3 = 0;
  long_multiply(0x12,0);
  uVar1 = long_divide_unsigned(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 0x12;
  long_multiply(uVar1,0);
  long_divide_unsigned(uVar2,iVar3);
  iVar3 = 0;
  uVar1 = 0xff;
  long_multiply(_m0588,0);
  long_divide_unsigned(uVar1,iVar3); }
 return;
/* ==== F6E9C F6E9:000C store_focus_distance */
void store_focus_distance(undefined2 param_1,undefined2 param_2)
 focus_distance = param_2;
 return;
/* ==== F6EAE F6E9:001E get_focus_distance */
undefined2 get_focus_distance(void)
 return focus_distance;
/* ==== F6EBD F6E9:002D eos_image_shift_X_hw (no caller found) */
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
/* ==== F70F9 F6E9:0269 eos_image_shift_X_shadow (no caller found) */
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
  empty_F56BA();
  empty_F55F9();
  eos_stig_rotation_shadow();
  eos_AFC_alignment_shadow();
  calc_focus_distance(); }
 else {
  if (param_1 == 0x900) {
   OL = param_2;
   eos_lens_currents_shadow();
   calc_focus_distance();
   empty_F56BA();
   empty_F55F9();
   eos_stig_rotation_shadow();
   eos_AFC_alignment_shadow();
   calc_focus_distance(); }
  if (param_1 == 0x901) {
   OL_fine = param_2; } }
 return;
/* ==== F72E4 F72E:0004 eos_scan_rotation_hw (no caller found) */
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
/* ==== F7758 F72E:0478 eos_scan_rotation_shadow */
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
/* ==== F7B8C F72E:08AC get_rotation_XX (no caller found) */
undefined2 get_rotation_XX(void)
 return rotation_matrix;
/* ==== F7B9B F72E:08BB get_rotation_XY (no caller found) */
undefined2 get_rotation_XY(void)
 return rotation_matrix_p2;
/* ==== F7BAA F72E:08CA get_rotation_YX (no caller found) */
undefined2 get_rotation_YX(void)
 return rotation_matrix_p4;
/* ==== F7BB9 F72E:08D9 get_rotation_YY (no caller found) */
undefined2 get_rotation_YY(void)
 return rotation_matrix_p6;
/* ==== F7BC8 F72E:08E8 write_rotation_hw (no caller found) */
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
/* ==== F7C27 F72E:0947 write_no_rotation_hw (no caller found) */
void write_no_rotation_hw(void)
 io_board_write(0xf3,0x99,-0x5c,0xfff);
 io_board_write(0xf3,0x98,-0x5c,0x800);
 io_board_write(0xf3,0x9d,-0x58,0x800);
 io_board_write(0xf3,0x9c,-0x58,0xfff);
 return;
/* ==== F7C82 F7C8:0002 eos_magnification_hw (no caller found) */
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
/* ==== F7D05 F7C8:0085 eos_magnification_shadow */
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
 empty_F56BA();
 empty_F55F9();
 return;
/* ==== F7D88 F7D8:0008 eos_kV_hw (no caller found) */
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
 empty_F8078();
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
/* ==== F7E0E F7D8:008E eos_kV_shadow */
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
 empty_F8084();
 eos_lens_reset_shadow('\x01');
 eos_lens_currents_shadow();
 calc_focus_distance();
 eos_magnification_limits_shadow();
 empty_F56BA();
 empty_F55F9();
 eos_stig_rotation_shadow();
 eos_AFC_alignment_shadow();
 calc_focus_distance();
 return;
/* ==== F7E94 F7E9:0004 eos_lens_reset_hw (no caller found) */
void eos_lens_reset_hw(char param_1)
 lens_reset_count = 0;
 if (param_1 == '\x01') {
  empty_F8078();
  empty_F8060();
  AFC = 0x800;
  io_board_write(0xf0,8,'(',0x800);
  eos_lens_currents_hw();
  calc_focus_distance_hw();
  set_ACC_REF_from_kV_unused(); }
 return;
/* ==== F7EE4 F7E9:0054 eos_lens_reset_shadow */
void eos_lens_reset_shadow(char param_1)
 lens_reset_count = 0;
 if (param_1 == '\x01') {
  empty_F8084();
  empty_F806C();
  AFC = 0x800;
  eos_lens_currents_shadow();
  calc_focus_distance();
  count_lens_resets(); }
 return;
/* ==== F7F20 F7F2:0000 set_ACC_REF_from_kV_unused (no caller found) */
void set_ACC_REF_from_kV_unused(void)
 
 local_4 = *(uint *)((uint)kV_index * 2 + 0x26);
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
/* ==== F7FCA F7F2:00AA count_lens_resets */
void count_lens_resets(void)
 lens_reset_count = lens_reset_count + '\x01';
 return;
/* ==== F8060 F806:0000 empty_F8060 */
undefined2 empty_F8060(void)
 return 0x40;
/* ==== F806C F806:000C empty_F806C */
undefined2 empty_F806C(void)
 return 0x40;
/* ==== F8078 F807:0008 empty_F8078 (no caller found) */
undefined2 empty_F8078(void)
 return 0x40;
/* ==== F8084 F807:0014 empty_F8084 */
undefined2 empty_F8084(void)
 return 0x40;
/* ==== F8090 F809:0000 eos_AFC_alignment_hw */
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
  val_91_AFC_align_X = *(byte *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x54d4);
  val_92_AFC_align_Y = *(byte *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x54d5);
  io_board_write(0xf1,0x75,'\0',(uint)val_91_AFC_align_X);
  io_board_write(0xf1,0x74,'\0',(uint)val_92_AFC_align_Y); }
 return;
/* ==== F8148 F809:00B8 eos_AFC_alignment_shadow */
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
  val_91_AFC_align_X = *(u8 *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x54d4);
  val_92_AFC_align_Y = *(u8 *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x54d5); }
 return;
/* ==== F81D2 F81D:0002 eos_stig_rotation_hw */
void eos_stig_rotation_hw(void)
 
 local_4 = 4 < kV_index;
 if (9 < kV_index) {
  local_4 = 2; }
 if (0xe < kV_index) {
  local_4 = 3; }
 if (0x13 < kV_index) {
  local_4 = 4; }
 if (0x18 < kV_index) {
  local_4 = 5; }
 if (0x2e < kV_index) {
  local_4 = 6; }
 local_18 = 0x50;
 local_3 = 0x50 < focus_distance;
 if ((bool)local_3) {
  local_18 = 0x96; }
 if (local_18 < focus_distance) {
  local_3 = 2;
  local_18 = 200; }
 if (local_18 < focus_distance) {
  local_3 = 3;
  local_18 = 300; }
 if (local_18 < focus_distance) {
  local_3 = 4;
  local_18 = 0x17c; }
 if (local_18 < focus_distance) {
  local_3 = 5; }
 if (stig_table_lock == -1) {
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  uVar4 = fp_to_int();
  iVar1 = *(int *)((uint)local_4 * 0x1c + (uint)local_3 * 4 + 0x53f4) - (int)uVar4;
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
  stig_X = stig_table_word_1 - 0x5e8;
  if (0xfff < stig_table_word_1 + -0x5e8) {
   stig_X = 0xfff; }
  if (stig_table_word_1 + -0x5e8 < 0) {
   stig_X = 0; }
  iVar1 = stig_Y - stig_table_word_2;
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  uVar4 = fp_to_int();
  iVar2 = *(int *)((uint)local_4 * 0x1c + (uint)local_3 * 4 + 0x53f6) - (int)uVar4;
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
/* ==== F868A F81D:04BA eos_stig_rotation_shadow */
void eos_stig_rotation_shadow(void)
 
 local_4 = 4 < kV_index;
 if (9 < kV_index) {
  local_4 = 2; }
 if (0xe < kV_index) {
  local_4 = 3; }
 if (0x13 < kV_index) {
  local_4 = 4; }
 if (0x18 < kV_index) {
  local_4 = 5; }
 if (0x2e < kV_index) {
  local_4 = 6; }
 local_18 = 0x50;
 local_3 = 0x50 < focus_distance;
 if ((bool)local_3) {
  local_18 = 0x96; }
 if (local_18 < focus_distance) {
  local_3 = 2;
  local_18 = 200; }
 if (local_18 < focus_distance) {
  local_3 = 3;
  local_18 = 300; }
 if (local_18 < focus_distance) {
  local_3 = 4;
  local_18 = 0x17c; }
 if (local_18 < focus_distance) {
  local_3 = 5; }
 if (stig_table_lock == -1) {
  fp_int_to_float_mem();
  fp_long_to_float();
  fp_mul_f();
  fp_long_to_float();
  fp_div_f();
  uStack0004 = 0xfa18;
  uVar4 = fp_to_int();
  iVar1 = *(int *)((uint)local_4 * 0x1c + (uint)local_3 * 4 + 0x53f4) - (int)uVar4;
  uStack0008 = 0xfa18;
  uStack0006 = 0x8890;
  fp_int_to_float_mem();
  uStack0010 = 0xfa18;
  uStack000e = 0x889d;
  fp_long_to_float();
  uStack0018 = 0xfa18;
  uStack0016 = 0x88a2;
  fp_mul_f();
  uStack001c = 0xfa18;
  uStack001a = 0x88ac;
  fp_long_to_float();
  uStack0024 = 0xfa18;
  uStack0022 = 0x88b1;
  fp_div_f();
  uStack0028 = 0xfa18;
  uStack0026 = 0x88b6;
  fp_to_int();
  uStack002c = 0xfa18;
  uStack002a = 0x88e7;
  fp_int_to_float_mem();
  uStack0034 = 0xfa18;
  uStack0032 = 0x88f4;
  fp_long_to_float();
  uStack003c = 0xfa18;
  uStack003a = 0x88f9;
  fp_mul_f();
  uStack0040 = 0xfa18;
  uStack003e = 0x8905;
  fp_long_to_float();
  uStack0048 = 0xfa18;
  uStack0046 = 0x890a;
  fp_div_f();
  uStack004c = 0xfa18;
  uStack004a = 0x890f;
  uVar4 = fp_to_int();
  iVar2 = (int)uVar4;
  stig_table_word_1 = iVar1 - iVar2;
  if (0xfff < iVar1 - iVar2) {
   stig_table_word_1 = 0xfff; }
  if (iVar1 - iVar2 < 0) {
   stig_table_word_1 = 0; }
  stig_X = stig_table_word_1 + -0x5e8;
  if (0xfff < stig_table_word_1 + -0x5e8) {
   stig_X = 0xfff; }
  if (stig_table_word_1 + -0x5e8 < 0) {
   stig_X = 0; }
  iVar1 = stig_Y - stig_table_word_2;
  uStack0050 = 0xfa18;
  uStack004e = 0x89ae;
  fp_int_to_float_mem();
  uStack0058 = 0xfa18;
  uStack0056 = 0x89bb;
  fp_long_to_float();
  uStack0060 = 0xfa18;
  uStack005e = 0x89c0;
  fp_mul_f();
  uStack0064 = 0xfa18;
  uStack0062 = 0x89ca;
  fp_long_to_float();
  uStack006c = 0xfa18;
  uStack006a = 0x89cf;
  fp_div_f();
  uStack0070 = 0xfa18;
  uStack006e = 0x89d4;
  uVar4 = fp_to_int();
  iVar2 = *(int *)((uint)local_4 * 0x1c + (uint)local_3 * 4 + 0x53f6) - (int)uVar4;
  uStack0074 = 0xfa18;
  uStack0072 = 0x8a39;
  fp_int_to_float_mem();
  uStack007c = 0xfa18;
  uStack007a = 0x8a46;
  fp_long_to_float();
  uStack0084 = 0xfa18;
  uStack0082 = 0x8a4b;
  fp_mul_f();
  uStack0088 = 0xfa18;
  uStack0086 = 0x8a55;
  fp_long_to_float();
  uStack0090 = 0xfa18;
  uStack008e = 0x8a5a;
  fp_div_f();
  uStack0094 = 0xfa18;
  uStack0092 = 0x8a5f;
  fp_to_int();
  uStack0098 = 0xfa18;
  uStack0096 = 0x8a90;
  fp_int_to_float_mem();
  uStack00a0 = 0xfa18;
  uStack009e = 0x8a9d;
  fp_long_to_float();
  uStack00a8 = 0xfa18;
  uStack00a6 = 0x8aa2;
  fp_mul_f();
  uStack00ac = 0xfa18;
  uStack00aa = 0x8aae;
  fp_long_to_float();
  uStack00b4 = 0xfa18;
  uStack00b2 = 0x8ab3;
  fp_div_f();
  uStack00b8 = 0xfa18;
  uStack00b6 = 0x8ab8;
  uVar4 = fp_to_int();
  iVar3 = (int)uVar4;
  stig_table_word_2 = iVar2 - iVar3;
  if (0xfff < iVar2 - iVar3) {
   stig_table_word_2 = 0xfff; }
  if (iVar2 - iVar3 < 0) {
   stig_table_word_2 = 0; }
  stig_Y = stig_table_word_2 + iVar1; }
 return;
/* ==== F8B1A F8B1:000A eos_magnification_limits_hw */
/* WARNING: Removing unreachable block (ram,0x000f8c96) */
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
LAB_f000_8c03:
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
  in_stack_0000fff8 = (uint)(0xd800 / (ulong)*(byte *)((magnification & 0x1f) + 6));
  if (local_4 < bVar6) {
   in_stack_0000fff8 = in_stack_0000fff8 / 10; }
  if (bVar6 < local_4) {
   in_stack_0000fff8 = in_stack_0000fff8 * 10; }
  if (bVar6 == 4) {
   in_stack_0000fff8 = in_stack_0000fff8 / 10; }
  if (0x198 < in_stack_0000fff8) goto LAB_f000_8bf8;
  if (2 < local_4) break;
  local_4 = local_4 + 1; }
 local_4 = 3;
 goto LAB_f000_8bff;
LAB_f000_8bf8:
 if (in_stack_0000fff8 < 0xfff) {
LAB_f000_8bff:
  bVar1 = true; }
 goto LAB_f000_8c03;
/* ==== F8D18 F8B1:0208 eos_magnification_limits_shadow */
/* WARNING: Removing unreachable block (ram,0x000f8e94) */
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
LAB_f000_8e01:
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
  in_stack_0000fff8 = (uint)(0xd800 / (ulong)*(byte *)((magnification & 0x1f) + 6));
  if (local_4 < bVar5) {
   in_stack_0000fff8 = in_stack_0000fff8 / 10; }
  if (bVar5 < local_4) {
   in_stack_0000fff8 = in_stack_0000fff8 * 10; }
  if (bVar5 == 4) {
   in_stack_0000fff8 = in_stack_0000fff8 / 10; }
  if (0x198 < in_stack_0000fff8) goto LAB_f000_8df6;
  if (2 < local_4) break;
  local_4 = local_4 + 1; }
 local_4 = 3;
 goto LAB_f000_8dfd;
LAB_f000_8df6:
 if (in_stack_0000fff8 < 0xfff) {
LAB_f000_8dfd:
  bVar1 = true; }
 goto LAB_f000_8e01;
/* ==== F8EBA F8EB:000A eos_lens_currents_hw */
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
  goto LAB_f000_8f65; }
 if (kV_index < 0x2b) {
  if (0x96f < OL) {
   local_11 = '\f';
   goto LAB_f000_8f65; }
  if (0x19 < kV_index) {
   local_11 = '\x01';
   goto LAB_f000_8f65; } }
 else {
  if (OL < 0x970) {
   local_11 = '\0';
   goto LAB_f000_8f65; }
  if (kV_index < 0x31) {
   local_11 = '\t';
   goto LAB_f000_8f65; }
  if (kV_index < 0x34) {
   local_11 = '\x03';
   goto LAB_f000_8f65; } }
 local_11 = '\x02';
LAB_f000_8f65:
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
/* ==== F902D F8EB:017D eos_lens_currents_shadow */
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
  goto LAB_f000_90d8; }
 if (kV_index < 0x2b) {
  if (0x96f < OL) {
   local_11 = '\f';
   goto LAB_f000_90d8; }
  if (0x19 < kV_index) {
   local_11 = '\x01';
   goto LAB_f000_90d8; } }
 else {
  if (OL < 0x970) {
   local_11 = '\0';
   goto LAB_f000_90d8; }
  if (kV_index < 0x31) {
   local_11 = '\t';
   goto LAB_f000_90d8; }
  if (kV_index < 0x34) {
   local_11 = '\x03';
   goto LAB_f000_90d8; } }
 local_11 = '\x02';
LAB_f000_90d8:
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
/* ==== F91A0 F91A:0000 pmt_law */
void pmt_law(undefined2 param_1,undefined1 *param_2,undefined1 *param_3)
 *param_3 = (u8)param_1;
 *param_2 = param_1._1_1_;
 return;
/* ==== F91D6 F91D:0006 io_board_write */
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
/* ==== F9316 F91D:0146 old_brightness_word_unused (no caller found) */
void old_brightness_word_unused(uint param_1,uint param_2)
 
 if (signal_now == '\0') {
  local_4 = brightness; }
 if (signal_now == '\x01') {
  local_4 = contrast_PMT2; }
 if (signal_now == '\x02') {
  local_4 = brightness_TOPO; }
 if (signal_now == '\x03') {
  local_4 = brightness_COMPO; }
 if (signal_now == '\x04') {
  local_4 = brightness_SHADOW; }
 if (signal_now == '\n') {
  local_4 = brightness_other; }
 if (param_1 == 0x9600) {
  local_4 = param_2; }
 else {
  if (param_1 == 0x1600) {
   local_4 = param_2; }
  if (param_1 >> 8 == 0x36) {
   uVar1 = (int)(char)param_1 + local_4;
   local_4 = uVar1;
   if (0xfff < (int)uVar1) {
    local_4 = 0xfff; }
   if ((int)uVar1 < 0) {
    local_4 = 0; } }
  io_board_write(0xf2,0xad,-0x40,local_4);
  send_2_words(0,(char)local_4); }
 if (signal_now == '\0') {
  brightness = local_4; }
 if (signal_now == '\x01') {
  contrast_PMT2 = local_4; }
 if (signal_now == '\x02') {
  brightness_TOPO = local_4; }
 if (signal_now == '\x03') {
  brightness_COMPO = local_4; }
 if (signal_now == '\x04') {
  brightness_SHADOW = local_4; }
 if (signal_now == '\n') {
  brightness_other = local_4; }
 return;
/* ==== F9431 F91D:0261 old_brightness_store_unused (no caller found) */
void old_brightness_store_unused(uint param_1,int param_2)
 
 if (signal_now == '\0') {
  local_4 = brightness; }
 if (signal_now == '\x01') {
  local_4 = contrast_PMT2; }
 if (signal_now == '\x02') {
  local_4 = brightness_TOPO; }
 if (signal_now == '\x03') {
  local_4 = brightness_COMPO; }
 if (signal_now == '\x04') {
  local_4 = brightness_SHADOW; }
 if (signal_now == '\n') {
  local_4 = brightness_other; }
 if (param_1 == 0x9600) {
  local_4 = param_2; }
 else {
  if (param_1 == 0x1600) {
   local_4 = param_2; }
  if (param_1 >> 8 == 0x36) {
   iVar1 = (char)param_1 + local_4;
   local_4 = iVar1;
   if (0xfff < iVar1) {
    local_4 = 0xfff; }
   if (iVar1 < 0) {
    local_4 = 0; } } }
 if (signal_now == '\0') {
  brightness = local_4; }
 if (signal_now == '\x01') {
  contrast_PMT2 = local_4; }
 if (signal_now == '\x02') {
  brightness_TOPO = local_4; }
 if (signal_now == '\x03') {
  brightness_COMPO = local_4; }
 if (signal_now == '\x04') {
  brightness_SHADOW = local_4; }
 if (signal_now == '\n') {
  brightness_other = local_4; }
 return;
/* ==== F952C F952:000C queue_message */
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
   *(byte *)(tx_write + 0x5500) = param_1;
   for (local_5 = 0; local_5 < param_1; local_5 = local_5 + 1) {
    local_4 = local_4 + 1;
    if (local_4 == 0x80) {
     local_4 = 0; }
    uVar3 = 0;
    *(u8 *)(local_4 + 0x5500) = *(u8 *)((int)param_2 + (uint)local_5); }
   local_4 = local_4 + 1;
   if (local_4 == 0x80) {
    local_4 = 0; }
   local_3 = 0;
   tx_write = local_4; } }
 return C11(uVar3,local_3);
/* ==== F95E0 F95E:0000 tx_space */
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
/* ==== F962A F95E:004A isr_serial_tx (no caller found) */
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
LAB_f000_967b:
    bus_state = -4; }
   else if (bus_state == -2) {
    bus_state = -6; }
   else if (bus_state == -0xd) {
    if (bus_work != '\0') {
     bus_retries = bus_retries + 1;
     if (bus_retries < 4) goto LAB_f000_967b;
     bus_state = -6;
     bus_work = '\0';
     bus_retries = 1; } }
   else if (bus_state == -5) {
    if (bus_candidate < 0x60) {
     if (bus_candidate == 0) goto LAB_f000_96e5; }
    else {
     bus_state = -2;
     bus_candidate = 0;
     bus_retries = 1;
     bus_index = 0; } }
   else {
LAB_f000_96e5:
    bus_next = 0xff;
    bus_state = -6;
    bus_candidate = 0;
    bus_index = 0;
    bus_index_2 = 0; }
   rx_length = 0xff;
   rx_index = rx_write;
   checksum = '\0'; }
LAB_f000_9996:
  out(0xf810,local_3);
  bVar1 = in(0xf816);
  bVar1 = bVar1 & 0xfd;
  uVar2 = 0xf816;
  goto LAB_f000_99a6; }
 if (bus_ticks == 0) {
  out(0xf812,0x31);
  bus_byte_number = '\0';
  goto LAB_f000_9724; }
 if ((1 < bus_ticks) && (bus_ticks < 3)) {
  out(6,1);
  if (bus_state == -2) {
   local_3 = *(byte *)(bus_index + 0x5582);
   bus_next = *(u8 *)(bus_index + 0x5582);
   if (*(char *)(bus_index + 0x5582) != '\0') {
    if (bus_byte_number == '\0') {
     bus_ticks = bus_ticks - 1;
LAB_f000_9792:
     bus_index = bus_index + 1; }
    goto LAB_f000_9796; }
   local_3 = 0xfe;
   bus_state = -4;
   bus_ticks = 0;
   bus_retries = 1; }
  else if (bus_state == -5) {
   if (bus_byte_number == '\0') {
    bus_ticks = bus_ticks - 1;
    local_3 = 0xfb; }
   else {
    if (*(char *)(bus_index + 0x5582) != '\0') {
     local_3 = *(byte *)(bus_index + 0x5582);
     goto LAB_f000_9792; }
    local_3 = bus_candidate + 0x21;
    bus_candidate = bus_candidate + 1;
    if (0x5f < bus_candidate) {
     local_3 = 0xfd; } }
LAB_f000_9796:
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
    bus_ticks = bVar1; }
   else if (bus_byte_number == '\x01') {
    bus_index = *(char *)(tx_read + 0x5500) + 2;
    bus_index_2 = tx_read;
    checksum = '\0';
    bus_ticks = bVar1; }
   else if (bus_index == 0) {
    local_3 = -checksum; }
   else {
    checksum = checksum + *(char *)(bus_index_2 + 0x5500);
    local_3 = *(byte *)(bus_index_2 + 0x5500);
    bus_index_2 = bus_index_2 + 1;
    bus_ticks = bVar1;
    if (0x7f < bus_index_2) {
     bus_index_2 = 0; } }
   bus_byte_number = bus_byte_number + '\x01';
   bus_index = bus_index - 1; }
  else if (bus_state == -7) {
   local_3 = 0xf9; }
LAB_f000_9724:
  bus_ticks = bus_ticks + 1;
  goto LAB_f000_9996; }
 bus_ticks = bus_ticks + 1;
 if (bus_ticks < 5) goto LAB_f000_9996;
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
LAB_f000_991f:
  bVar1 = in(0xf816);
  bVar1 = bVar1 & 0xfd;
  uVar2 = 0xf816; }
 else {
  if (bus_state == -5) {
   bus_ticks = 0xb;
LAB_f000_9936:
   bus_timer_on = '\x01';
   goto LAB_f000_991f; }
  if (bus_state == -2) {
   bus_ticks = 0x33;
   goto LAB_f000_9936; }
  if (bus_state == -4) {
   bus_state = -0xd;
   bus_timer_on = '\x01';
   bus_work = '\x01';
   bus_ticks = 0x1f;
   goto LAB_f000_991f; }
  if (bus_state == -0xf) {
   bus_ticks = 0xb;
   bus_state = -0x10;
   goto LAB_f000_9936; }
  if (bus_state == -7) {
   bus_state = -0xd; }
  bVar1 = 0x35;
  uVar2 = 0xf812; }
 out(uVar2,bVar1);
 bVar1 = 0;
 uVar2 = 0xf810;
LAB_f000_99a6:
 out(uVar2,bVar1);
 out(0xf800,0x26);
 return C22(in_DX,in_AX);
/* ==== F99B8 F99B:0008 isr_serial_rx */
undefined4 isr_serial_rx(void)
 
 uVar1 = in(0xf810);
 ((u8 *)&rx_ring)[rx_index] = uVar1;
 bVar2 = in(0xf812);
 if ((bVar2 & 0x38) != 0) {
  out(0xf812,0x35);
  rx_index = rx_write;
  if (bus_state == -0x10) {
   bus_state = -0xf;
   bus_ticks = '\0';
   bus_timer_on = '\0'; }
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
LAB_f000_9a97:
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
    bus_retries = '\x01';
    bus_work = '\0';
    goto LAB_f000_9a97; }
   if (((u8 *)&rx_ring)[rx_index] == -0xf) {
    bus_state = -0xc;
    bus_retries = '\x01'; }
   else if ((0x7f < (byte)((u8 *)&rx_ring)[rx_index]) &&
       (bus_work != '\0')) {
    bus_ticks = '\x01';
    goto LAB_f000_9dce; }
   bus_work = '\0'; }
  else if (bus_state == -3) {
   if (((u8 *)&rx_ring)[rx_index] == my_address) {
    if (bus_index_2 != my_address) {
     bus_index_2 = my_address;
     goto LAB_f000_9a97; } }
   else if (((u8 *)&rx_ring)[rx_index] == -2) {
LAB_f000_9b81:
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
    bus_retries = '\x01'; } }
  else if (bus_state == -5) {
   bus_ticks = '\0';
   bus_timer_on = '\0';
   if (bus_candidate == 0) {
    if (*(char *)(bus_index + 0x5581) != ((u8 *)&rx_ring)[rx_index])
    goto LAB_f000_9c76; }
   else if ((uint)(byte)((u8 *)&rx_ring)[rx_index] == bus_candidate + 0x20) {
    *(u8 *)(bus_index + 0x5582) = ((u8 *)&rx_ring)[rx_index];
    bus_index = bus_index + 1;
    *(u8 *)(bus_index + 0x5582) = 0; }
   else {
LAB_f000_9c76:
    bus_state = -6; } }
  else if (bus_state == -0x10) {
   bus_state = -0xf;
   bus_ticks = '\0';
   bus_timer_on = '\0'; }
  else if (bus_state == -0xc) {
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
     if (((u8 *)&rx_ring)[rx_index] != my_address) goto LAB_f000_9b81;
     if (tx_read == tx_write) {
      bus_state = -4; }
     else {
      bus_state = -0xf; }
     goto LAB_f000_9a97; }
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
   if (((u8 *)&rx_ring)[rx_index] != *(char *)(bus_index + 0x5582)) {
    bus_state = -6;
    bus_candidate = 0;
    bus_index_2 = '\0'; } } }
LAB_f000_9dce:
 if (rx_length < 0x41) {
  if (rx_left == '\0') {
   if ((checksum == '\0') && (3 < rx_space)) {
    rx_write = rx_index;
    bus_state = -0xe; }
   else {
    bus_ticks = '\0';
    bus_state = -7;
    bus_timer_on = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   rx_length = 0xff;
   rx_index = rx_write;
   checksum = '\0';
   ((u8 *)&rx_ring)[rx_write] = 0; } }
 else {
  if (rx_length == 0xff) goto LAB_f000_9e68;
  if (rx_left == '\0') {
   rx_length = 0xff;
   rx_index = rx_write;
   checksum = '\0';
   ((u8 *)&rx_ring)[rx_write] = 0;
   bus_state = -0xe; } }
 rx_left = rx_left + -1;
LAB_f000_9e68:
 if (rx_length < 0x41) {
  if (rx_index < rx_read) {
   cVar3 = -rx_index; }
  else {
   cVar3 = -0x80 - rx_index; }
  rx_space = rx_read + cVar3;
  if (rx_space == 0) {
   rx_space = 0x7f; }
  if (rx_space < 3) {
   checksum = checksum - ((u8 *)&rx_ring)[rx_index]; }
  else {
   rx_index = rx_index + 1;
   if (rx_index == 0x80) {
    rx_index = 0; } } }
 return C22(in_DX,in_AX);
/* ==== F9EC6 F9EC:0006 send_4_words */
void __cdecl16far
send_4_words(u8 param_1,u8 param_2,u8 param_3,u8 param_4)
 
 local_9 = param_1;
 local_7 = param_2;
 local_5 = param_3;
 local_3 = param_4;
 queue_message(8,(u8 *)C22(unaff_SS,&local_a));
 return;
/* ==== F9F1C F9F1:000C send_2_words */
void send_2_words(undefined1 param_1,undefined1 param_2)
 
 local_7 = param_1;
 local_5 = param_2;
 queue_message(4,(u8 *)C22(unaff_SS,&local_8));
 return;
/* ==== F9F5A F9F5:000A send_1_word */
void send_1_word(undefined1 param_1)
 
 local_5 = param_1;
 queue_message(2,(u8 *)C22(unaff_SS,&local_6));
 return;
/* ==== F9F8C F9F8:000C receive_message */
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
/* ==== FA09E FA09:000E message_waiting */
undefined1 message_waiting(void)
 
 local_3 = 0xff;
 if (rx_read != rx_write) {
  local_3 = 0; }
 return local_3;
/* ==== FA0C2 FA0C:0002 init_rs485 */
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
 vec_F9_off = 10;
 vec_F9_seg = 0xf962;
 vec_FE_off = 8;
 vec_FE_seg = 0xf99b;
 bVar1 = in(0xf816);
 out(0xf816,bVar1 & 0xfd);
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xbf);
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xfd);
 return bVar1 & 0xfd;
/* ==== FA18D FA18:000D fp_long_to_double_mem (no caller found) */
void fp_long_to_double_mem(void)
 fp_long_to_double_core();
 return;
/* ==== FA1B4 FA18:0034 fp_load_int */
void fp_load_int(void)
 fp_long_to_double_core();
 return;
/* ==== FA36B FA18:01EB fp_add_core_d */
void near fp_add_core_d(void)
 
 uVar14 = fp_exponents_d();
 iVar8 = (int)uVar14;
 cVar7 = (char)((uint)in_CX >> 8);
 if (iVar8 == 0x400) {
  if (((unaff_SI[3] & 0xf) == 0) &&
   ((in_BX != 0x400 || (((unaff_DI[3] & 0xf) == 0 && (cVar7 == (char)in_CX)))))) {
LAB_f000_a398:
   FUN_f000_a7d2();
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
         FUN_f000_a7ff();
         return; } }
       for (; (uVar5 & 0x1000) == 0; uVar5 = uVar5 << 1 | (uint)((uVar2 & 0x10000) != 0)) {
        bVar13 = iVar8 < 0;
        iVar8 = iVar8 << 1;
        uVar2 = (ulong)CONCAT12(bVar13,uVar11) << 1;
        uVar11 = (uint)uVar2 | (uint)bVar13;
        bVar13 = (uVar2 & 0x10000) != 0;
        uVar2 = (ulong)CONCAT12(bVar13,uVar9) << 1;
        uVar9 = (uint)uVar2 | (uint)bVar13; } } }
     FUN_f000_a6cc();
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
  if ((unaff_DI[3] & 0xf) == 0) goto LAB_f000_a398; }
 FUN_f000_a7f6();
 return;
/* ==== FA4EC FA18:036C fp_long_to_double_core */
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
/* ==== FA53C FA18:03BC fp_double_to_long_core */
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
/* ==== FA5C1 FA18:0441 fp_double_to_long_round */
undefined4 near fp_double_to_long_round(void)
 
 uVar3 = fp_double_to_long_core();
 iVar1 = (int)uVar3;
 if ((in_CH < '\0') && (in_BH != '\0')) {
  iVar2 = (int)((ulong)uVar3 >> 0x10) - (uint)(iVar1 == 0);
  uVar3 = C22(iVar2,iVar1 + -1);
  if (-1 < iVar2) {
   uVar3 = C22(iVar2 + 1,iVar1); } }
 return uVar3;
/* ==== FA735 FA18:05B5 fp_exponents_d */
undefined4 near fp_exponents_d(void)
 
 return C22((int)*(uint *)(unaff_SI + 6) >> 0xf,(*(uint *)(unaff_SI + 6) >> 4 & 0x7ff) - 0x3ff
        );
/* ==== FA809 FA18:0689 fp_status_d */
void near fp_status_d(void)
 
 fp_error = in_AL;
 return;
/* ==== FA819 FA18:0699 fp_sub_mem_f */
void fp_sub_mem_f(void)
 fp_add_core_f();
 return;
/* ==== FA983 FA18:0803 fp_add_core_f */
void near fp_add_core_f(void)
 
 uVar12 = fp_exponents_f();
 iVar8 = (int)uVar12;
 if (iVar8 == 0x80) {
  if (((unaff_SI[2] & 0x7f) == 0) &&
   ((in_BX != 0x80 || (((unaff_DI[2] & 0x7f) == 0 && (in_CL == in_CH)))))) {
LAB_f000_a9a9:
   FUN_f000_ac08();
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
         FUN_f000_ac2d();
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
       FUN_f000_ac35();
       return; }
      if (iVar8 < 0x80) {
       unaff_DI[3] = (byte)(((uint)(in_CH & 1) << 8 | iVar8 + 0x7fU & 0xff) >> 1);
       *(uint *)(unaff_DI + 1) =
         C11((char)(C11(((iVar8 + 0x7fU) * 0x100 & 0x100) != 0,
                      (char)(uVar6 >> 8) << 1) >> 1),(char)uVar6);
       *unaff_DI = (byte)(uVar3 + 0x80 >> 8);
       fp_status_f();
       return; }
      FUN_f000_ac08();
      return; }
     if (iVar5 != 0) goto LAB_f000_a9ce; }
    uVar1 = *(u16 *)pbVar10;
    *(u16 *)(unaff_DI + 2) = *(u16 *)(pbVar10 + 2);
    *(u16 *)unaff_DI = uVar1; }
LAB_f000_a9ce:
   fp_status_f();
   return; }
  if ((unaff_DI[2] & 0x7f) == 0) goto LAB_f000_a9a9; }
 FUN_f000_ac24();
 return;
/* ==== FABE4 FA18:0A64 fp_exponents_f */
undefined4 near fp_exponents_f(void)
 
 return C22(in_DX,((*(uint *)(unaff_SI + 2) & 0x7fff) >> 7) - 0x7f);
/* ==== FAC39 FA18:0AB9 fp_status_f */
void near fp_status_f(void)
 
 fp_error = in_AL;
 return;
/* ==== FAC4D FA18:0ACD fp_store_f */
void fp_store_f(undefined2 param_1,undefined2 param_2)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 return;
/* ==== FAC5B FA18:0ADB fp_rsub_mem_f */
void fp_rsub_mem_f(void)
 fp_add_core_f();
 return;
/* ==== FAC84 FA18:0B04 fp_test_f */
void __stdcall16far fp_test_f(void)
 
 fp_compare_f(0,0,in_stack_00000004,in_stack_00000006);
 return;
/* ==== FAC8E FA18:0B0E fp_compare_f */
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
/* ==== FAD23 FA18:0BA3 fp_double_to_float */
void __stdcall16far fp_double_to_float(void)
 fp_pack_f();
 return;
/* ==== FAD4D FA18:0BCD fp_pack_f */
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
LAB_f000_ad9a:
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
    goto LAB_f000_ad9a; }
   if (-0x7f < iVar4) goto LAB_f000_ad87;
   uVar7 = 0;
   bVar5 = 0; }
  iVar4 = 0x81; }
LAB_f000_ad87:
 bVar2 = (char)iVar4 + 0x7f;
 unaff_DI[3] = (char)(C11((int)*(uint *)(unaff_SI + 6) < 0,bVar2) >> 1);
 *(int *)(unaff_DI + 1) = (int)(CONCAT12((bVar2 & 1) != 0,uVar7) >> 1);
 *unaff_DI = (char)(C11((uVar7 & 1) != 0,bVar5) >> 1);
 return;
/* ==== FADB0 FA18:0C30 fp_unpack_f */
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
/* ==== FAE04 FA18:0C84 fp_sub_d */
void __stdcall16far fp_sub_d(void)
 fp_add_core_d();
 return;
/* ==== FAE08 FA18:0C88 fp_add_d */
/* WARNING: Removing unreachable block (ram,0x000fae1a) */
void __stdcall16far fp_add_d(void)
 fp_add_core_d();
 return;
/* ==== FAE2E FA18:0CAE fp_sub_mem_d */
void fp_sub_mem_d(void)
 FUN_f000_ae3a();
 return;
/* ==== FAE69 FA18:0CE9 fp_ulong_to_double */
void fp_ulong_to_double(void)
 fp_long_to_double_core();
 return;
/* ==== FAE83 FA18:0D03 fp_mul_f */
void __stdcall16far fp_mul_f(void)
 FUN_f000_07a8(0x40);
 return;
/* ==== FAE88 FA18:0D08 fp_div_f */
void __stdcall16far fp_div_f(void)
 FUN_f000_06d7(0x40);
 return;
/* ==== FAED7 FA18:0D57 fp_int_to_float_mem */
void __stdcall16far fp_int_to_float_mem(void)
 FUN_f000_aeb6();
 return;
/* ==== FAEE8 FA18:0D68 fp_double_to_ulong */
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
/* ==== FAF27 FA18:0DA7 fp_test_d (no caller found) */
void __stdcall16far fp_test_d(void)
 
 fp_compare_d(0,0,0,0,in_stack_00000004,in_stack_00000006,in_stack_00000008,in_stack_0000000a);
 return;
/* ==== FAF33 FA18:0DB3 fp_compare_d */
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
/* ==== FAFCC FA18:0E4C fp_mul_local_d (no caller found) */
void fp_mul_local_d(void)
 
 (*(code *)0xf0189)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAFD0 FA18:0E50 fp_mul_mem_d */
void fp_mul_mem_d(void)
 
 (*(code *)0xf0189)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAFDB FA18:0E5B fp_div_mem_d (no caller found) */
void fp_div_mem_d(void)
 
 (*(code *)0xf0052)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAFE2 FA18:0E62 fp_op_local_d (no caller found) */
void fp_op_local_d(void)
 
 (*(code *)0xf0045)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FB011 FA18:0E91 fp_ulong_to_double_b */
void fp_ulong_to_double_b(void)
 
 fp_long_to_double_core();
 if (in_DX < 0) {
  fp_add_core_d(); }
 return;
/* ==== FB05A FA18:0EDA fp_long_to_float */
void __stdcall16far fp_long_to_float(void)
 fp_long_to_double_core();
 fp_pack_f();
 return;
/* ==== FB07E FA18:0EFE fp_to_int */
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
/* ==== FB0CC FA18:0F4C fp_store_f_local */
void fp_store_f_local(undefined2 param_1,undefined2 param_2)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 return;
/* ==== FB0E6 FA18:0F66 fp_mul_data_f */
void fp_mul_data_f(void)
 
 FUN_f000_07a8(*in_BX,in_BX[1],0x40);
 return;
/* ==== FB0E8 FA18:0F68 fp_mul_mem_f */
void fp_mul_mem_f(void)
 
 FUN_f000_07a8(*in_BX,in_BX[1],0x40);
 return;
/* ==== FB121 FA18:0FA1 fp_ulong_to_float */
void __stdcall16far fp_ulong_to_float(void)
 
 fp_long_to_double_core();
 if (in_DX < 0) {
  fp_add_core_d(); }
 fp_pack_f();
 return;
/* ==== FB176 FA18:0FF6 fp_int_to_float_local (no caller found) */
void __stdcall16far fp_int_to_float_local(void)
 fp_pack_f();
 return;
/* ==== FB190 FA18:1010 fp_long_to_float_mem (no caller found) */
void __stdcall16far fp_long_to_float_mem(void)
 fp_pack_f();
 return;
/* ==== FB1AC FA18:102C store_double_stack (no caller found) */
void __cdecl16far
store_double_stack(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FB1B0 FA18:1030 store_double (no caller found) */
void __cdecl16far
store_double(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FB1C6 FA18:1046 load_double (no caller found) */
void __cdecl16far
load_double(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FB1CA FA18:104A load_double_b (no caller found) */
void __cdecl16far
load_double_b(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FB1EC FA18:106C empty_FB1EC (no caller found) */
void empty_FB1EC(void)
 return;
/* ==== FB1F0 FA18:1070 empty_FB1F0 (no caller found) */
void empty_FB1F0(void)
 return;
/* ==== FB206 FA18:1086 fp_sub_local_d (no caller found) */
void fp_sub_local_d(void)
 fp_add_core_d();
 return;
/* ==== FB20A FA18:108A fp_add_local_d (no caller found) */
void fp_add_local_d(void)
 fp_add_core_d();
 return;
/* ==== FB237 FA18:10B7 run_time_error_stop */
void run_time_error_stop(void)
 find_error_text();
 do {
          /* WARNING: Do nothing block with infinite loop */ } while( true );
/* ==== FB242 FA18:10C2 reset_entry */
/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */
/* WARNING: This function may have set the stack pointer */
void reset_entry(void)
 
 D_782E = 0xfa18;
 D_782C = 0xb254;
 init_v50();
 D_782E = 0xe01a;
 uVar9 = 0xfcad;
 D_782C = 0xb259;
 lib_init_variables();
 lib_stack_limit = 0;
 lib_stack_limit_p12 = (u8 *)0x5830;
 lib_stack_limit_p10 = 0x2000;
 puVar8 = (u16 *)0x6;
 COPYWORDS(0x2723);
 D_782E = 0xb28a;
 empty_FB311();
 if ((lib_stack_limit_p10 & 0xfffe) < 0x40) {
  uVar5 = 0x95e;
  uVar4 = 0x15;
  puVar8 = (u16 *)(u8 *)0x7830; }
 else {
  puVar8 = (u16 *)&D_782E;
  D_782E = 0;
  lib_stack_limit_p4 = 0x7c3;
  lib_stack_limit_p2 = 0;
  uVar6 = lib_stack_limit_p18 - 0x7c2;
  if (lib_stack_limit_p18 + 1U < 0x7c3 || uVar6 == 0) {
   uVar5 = 0x973;
   uVar4 = 0x16; }
  else {
   uVar4 = 4;
   lib_stack_limit_p6 = uVar6 * 0x10;
   lib_stack_limit_p8 = uVar6 >> 0xc;
   uVar5 = 0;
   D_782E = 0xfcad;
   D_782C = 0xb2e4;
   D_782E = lib_init_heap_and_files();
   D_782C = 0xfc2d;
   uVar9 = 0xfc35;
   D_782A = 0xb2ea;
   lib_exit_flush();
   puVar8 = (u16 *)&D_782E; } }
 while( true ) {
  *(u16 *)((int)puVar8 + -2) = 1;
  *(u16 *)((int)puVar8 + -4) = uVar4;
  *(u16 *)((int)puVar8 + -6) = 0x40;
  *(u16 *)((int)puVar8 + -8) = uVar5;
  *(u16 *)((int)puVar8 + -10) = uVar9;
  uVar9 = 0xfd04;
  *(u16 *)((int)puVar8 + -0xc) = 0xb2f6;
  puVar2 = (u8 *)lib_assert();
  uVar5 = *(u16 *)((int)puVar8 + -8);
  puVar7 = (u8 *)((int)puVar8 + (-4 - (int)puVar2));
  if ((puVar2 <= (u8 *)((int)puVar8 + -4)) && (lib_stack_limit_p12 <= puVar7)) break;
  uVar5 = 0x989;
  uVar4 = 0x19;
  puVar8 = (u16 *)((int)puVar8 + -4); }
 *(u16 *)(puVar7 + -2) = *(u16 *)((int)puVar8 + -6);
 *(u16 *)(puVar7 + -4) = uVar5;
 return;
/* ==== FB311 FA18:1191 empty_FB311 */
/* WARNING: Removing unreachable block (ram,0x000fb31b) */
/* WARNING: Removing unreachable block (ram,0x000fb321) */
/* WARNING: Removing unreachable block (ram,0x000fb330) */
/* WARNING: Removing unreachable block (ram,0x000fb327) */
/* WARNING: Removing unreachable block (ram,0x000fb33a) */
/* WARNING: Removing unreachable block (ram,0x000fb33c) */
/* WARNING: Removing unreachable block (ram,0x000fb33e) */
/* WARNING: Removing unreachable block (ram,0x000fb343) */
void near empty_FB311(void)
 return;
/* ==== FB350 FA18:11D0 find_error_text */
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
/* ==== FB372 FA18:11F2 copy_words */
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
/* ==== FB393 FA18:1213 return_3 */
undefined2 return_3(void)
 return 3;
/* ==== FB39B FA18:121B return_init_table */
undefined2 return_init_table(void)
 return 4;
/* ==== FB3A6 FA18:1226 endless_loop (no caller found) */
void endless_loop(void)
 do {
          /* WARNING: Do nothing block with infinite loop */ } while( true );
/* ==== FB3AC FA18:122C long_divide_signed */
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
/* ==== FB3F6 FA18:1276 long_remainder_signed (no caller found) */
void __stdcall16far long_remainder_signed(void)
 
 if (in_DX < 0) {
  in_DX = -(uint)(in_AX != 0) - in_DX; }
 if (in_DX != 0) {
  long_divide_core(); }
 return;
/* ==== FB441 FA18:12C1 long_divide_unsigned */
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
/* ==== FB467 FA18:12E7 long_remainder_unsigned */
void __stdcall16far long_remainder_unsigned(undefined2 param_1,int param_2)
 
 if ((in_DX != 0) || (param_2 == 0)) {
  long_divide_core(); }
 return;
/* ==== FB542 FA18:13C2 long_divide_assign */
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
/* ==== FB5A6 FA18:1426 long_divide_core */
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
/* ==== FB5DA FA18:145A long_multiply */
undefined4 __stdcall16far long_multiply(uint param_1,int param_2)
 
 return C22((int)((ulong)in_AX * (ulong)param_1 >> 0x10) + in_DX * param_1 + in_AX * param_2,
         (int)((ulong)in_AX * (ulong)param_1));
/* ==== FB5FC FA18:147C long_multiply_assign */
void long_multiply_assign(void)
 
 uVar1 = *in_BX;
 in_BX[1] = (int)((ulong)in_AX * (ulong)uVar1 >> 0x10) + in_DX * *in_BX + in_AX * in_BX[1];
 *in_BX = (uint)((ulong)in_AX * (ulong)uVar1);
 return;
/* ==== FB620 FA18:14A0 lib_long_to_text (no caller found) */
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
/* ==== FB673 FA18:14F3 lib_append_text (no caller found) */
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
/* ==== FB6A0 FA18:1520 lib_atof (no caller found) */
void __cdecl16far
lib_atof(u16 *param_1,u16 param_2,char *param_3,u16 param_4,int param_5)
 
 lib_text_to_double(auStack_10 + -10,unaff_SS,param_3,param_4);
 load_double(in_stack_0000ffe6,in_stack_0000ffe8,in_stack_0000ffea,in_stack_0000ffec);
 store_double_stack(in_stack_0000ffe6,in_stack_0000ffe8,in_stack_0000ffea,in_stack_0000ffec);
 if (param_5 == 0) {
  fp_int_to_float_local();
  fp_store_f(in_stack_0000ffe6,in_stack_0000ffe8); }
 else {
  *param_1 = local_a;
  param_1[1] = uStack_8;
  param_1[2] = uStack_6;
  param_1[3] = uStack_4; }
 return;
/* ==== FB74C FA18:15CC lib_strtod_core (no caller found) */
/* WARNING: Instruction at (ram,0x000fb819) overlaps instruction at (ram,0x000fb818)
  */
int near lib_strtod_core(undefined2 *param_1,char *param_2,undefined2 *param_3,undefined2 *param_4)
 
 iVar13 = -0x7c26;
 iVar14 = 0x1eec;
 uVar15 = 0xec8b;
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
LAB_f000_b7c0:
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1); }
 else if (*local_a == '+') goto LAB_f000_b7c0;
 while( true ) {
  pcVar2 = local_a;
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1);
  iVar3 = (int)*pcVar2;
  if ((iVar3 < 0x30) || (0x39 < iVar3)) break;
  iVar3 = local_12 + 1;
  cVar8 = SBORROW2(iVar3,0x10);
  cVar7 = local_12 + -0xf < 0;
  if (0xf < iVar3) {
   empty_FB1EC();
   empty_FB1EC();
   fp_compare_d(unaff_DI,unaff_SI,uVar10,(uint)(char *)param_2,(int)((ulong)param_2 >> 0x10),iVar13,
       iVar14,uVar15);
   if (cVar8 == cVar7) {
    iVar4 = iVar4 + 1; } }
  fp_ulong_to_double();
  empty_FB1EC();
  fp_mul_mem_d();
  uVar12 = (u16)((ulong)param_2 >> 0x10);
  fp_add_d();
  pcVar11 = (char *)0xfa18;
  uVar9 = 0x18;
  store_double_stack(uVar12,iVar13,iVar14,uVar15);
  param_2 = (char *)C22(uVar12,pcVar11);
  uVar10 = C11(1,uVar9);
  local_12 = iVar3; }
 if (iVar3 == 0x2e) {
LAB_f000_b888:
  pcVar2 = local_a;
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1);
  iVar3 = (int)*pcVar2;
  if ((0x2f < iVar3) && (iVar3 < 0x3a)) {
   iVar3 = local_12 + 1;
   cVar8 = SBORROW2(iVar3,0x10);
   cVar7 = local_12 + -0xf < 0;
   local_12 = iVar3;
   if (0xf < iVar3) goto code_r0x000fb844;
   goto LAB_f000_b85b; } }
 bVar6 = false;
 local_c = 0;
 if ((iVar3 != 0x45) && (iVar3 != 0x65)) goto LAB_f000_b8ff;
 if (*local_a == '+') {
LAB_f000_b8be:
  local_a = (char *)C22(local_a._2_2_,(char *)local_a + 1); }
 else if (*local_a == '-') {
  bVar6 = true;
  goto LAB_f000_b8be; }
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
LAB_f000_b8ff:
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
     empty_FB1F0();
     fp_op_local_d(); }
    else {
     empty_FB1F0();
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
 empty_FB1EC();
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
code_r0x000fb844:
 empty_FB1EC();
 empty_FB1EC();
 fp_compare_d(unaff_DI,unaff_SI,uVar10,(uint)(char *)param_2,(int)((ulong)param_2 >> 0x10),iVar13,iVar14
     ,uVar15);
 if (cVar8 != cVar7) {
LAB_f000_b85b:
  uVar12 = (u16)((ulong)param_2 >> 0x10);
  fp_ulong_to_double();
  empty_FB1EC();
  fp_mul_mem_d();
  fp_add_d();
  pcVar11 = (char *)0xfa18;
  uVar9 = 0x83;
  store_double_stack(uVar12,iVar13,iVar14,uVar15);
  param_2 = (char *)C22(uVar12,pcVar11);
  iVar4 = iVar4 + -1;
  uVar10 = C11(1,uVar9); }
 goto LAB_f000_b888;
/* ==== FB9F9 FA18:1879 lib_strtod (no caller found) */
void __cdecl16far
lib_strtod(u16 param_1,u16 param_2,char *param_3,u16 param_4,u16 *param_5,
   u16 param_6)
 
 lib_strtod_core((u16 *)C22(unaff_SS,auStack_8 + -5),(char *)C22(param_4,param_3),
     (u16 *)C22(param_6,param_5),&lib_files_p192);
 load_double(in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2,in_stack_0000fff4);
 store_double(in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2,in_stack_0000fff4);
 return;
/* ==== FBA34 FA18:18B4 lib_text_to_double (no caller found) */
void lib_text_to_double(undefined2 param_1,undefined2 param_2,char *param_3,undefined2 param_4)
 
 lib_strtod_core((u16 *)C22(unaff_SS,auStack_a + -5),(char *)C22(param_4,param_3),
     (u16 *)0x0,(u16 *)C22(unaff_SS,&local_4));
 load_double(in_stack_0000ffec,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2);
 store_double(in_stack_0000ffec,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2);
 return;
/* ==== FBAF8 FA18:1978 lib_ecvt (no caller found) */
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
   lib_append_text((char *)param_5,&UNK_f000_a1fe);
   local_1e = local_1e + 0xb; }
  else {
   lib_append_text((char *)param_5,"");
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
 empty_FB1EC();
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
  local_6 = 0x36;
  uStack_4 = 0xfa18;
  for (; local_38 != 0; local_38 = local_38 >> 1) {
   if ((local_38 & 1) != 0) {
    if (local_22 == '\0') {
     empty_FB1F0();
     fp_op_local_d(); }
    else {
     empty_FB1F0();
     fp_mul_local_d(); }
    store_double(unaff_DI,unaff_SI,(int)in_stack_0000ffb4,(int)((ulong)in_stack_0000ffb4 >> 0x10)); }
   local_6 = local_6 + 8; }
  empty_FB1EC();
  cVar17 = '\0';
  cVar16 = '\0';
  fp_compare_d(0,0,0,0x3ff0,unaff_DI,unaff_SI,(int)in_stack_0000ffb4,
      (uint)((ulong)in_stack_0000ffb4 >> 0x10));
  if (cVar17 == cVar16) {
   empty_FB1EC();
   cVar17 = '\0';
   cVar16 = '\0';
   fp_compare_d(0,0,0,0x4024,in_stack_0000ffb8,in_stack_0000ffba,(int)in_stack_0000ffbc,
       (uint)((ulong)in_stack_0000ffbc >> 0x10));
   if (cVar17 != cVar16) goto LAB_f000_bd48;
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
LAB_f000_bd48:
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
   empty_FB1EC();
   uVar19 = fp_double_to_ulong();
   uVar7 = (uint)(uVar19 >> 0x10);
   if (local_26 != 0) {
    iVar11 = 0;
    while (pbVar4 = local_a, piVar1 = (int *)(iVar11 * 4 + 0x10),
       uVar2 = (uint)((uint)uVar19 < *(uint *)(iVar11 * 4 + 0xe)), iVar3 = uVar7 - *piVar1,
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
    in_stack_0000ffbc = 0xfa18be51;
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
   empty_FB1EC();
   fp_div_mem_d();
   store_double_stack((int)uVar18,(int)(uVar18 >> 0x10),(int)in_stack_0000ffbc,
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
    empty_FB1EC();
    uVar19 = fp_double_to_ulong();
    iVar12 = 0;
    while( true ) {
     pbVar4 = local_a;
     local_2c._2_2_ = (uint)(uVar19 >> 0x10);
     local_2c._0_2_ = (uint)uVar19;
     piVar1 = (int *)(iVar12 * 4 + 0x10);
     uVar10 = (uint)((uint)local_2c < *(uint *)(iVar12 * 4 + 0xe));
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
   if ((char)*local_a < ':') goto LAB_f000_c162;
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
LAB_f000_c162:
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
/* ==== FC24E FA18:20CE lib_frexp_like (no caller found) */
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
/* ==== FC2D0 FC2D:0000 lib_init_heap_and_files */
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
/* ==== FC350 FC35:0000 lib_exit_flush */
void lib_exit_flush(void)
 
 lib_run_atexit();
 iVar1 = 0;
 puVar2 = (u16 *)0x56de;
 do {
  if ((*(byte *)(puVar2 + 5) & 3) != 0) {
   lib_fclose((u16 *)C22(0x40,puVar2)); }
  puVar2 = puVar2 + 6;
  iVar1 = iVar1 + 1; } while (iVar1 < 0x14);
 run_time_error_stop();
 return;
/* ==== FC388 FC38:0008 lib_fclose */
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
   lib_free_block(puVar2[3],puVar2[4]);
   *(byte *)(puVar2 + 5) = *(byte *)(puVar2 + 5) & 0xf7; }
  iVar1 = empty_FC422();
  if (iVar1 == -1) {
   uVar3 = 0xffff; }
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[2] = 0;
  *param_1 = 0;
  puVar2[1] = 0;
  *(u8 *)(puVar2 + 5) = 0; }
 return uVar3;
/* ==== FC422 FC42:0002 empty_FC422 */
undefined2 empty_FC422(void)
 return 0;
/* ==== FC426 FC42:0006 lib_far_to_linear */
int lib_far_to_linear(uint param_1,uint param_2)
 
 iVar3 = 0xc;
 uVar2 = param_1;
 do {
  uVar1 = param_2 & 1;
  param_2 = param_2 >> 1;
  uVar2 = (uint)(CONCAT12(uVar1 != 0,uVar2) >> 1);
  iVar3 = iVar3 + -1; } while (iVar3 != 0);
 return (uVar2 & 0xfff0) + param_1;
/* ==== FC446 FC42:0026 lib_linear_to_far */
uint lib_linear_to_far(uint param_1)
 
 uVar1 = param_1 & 0xfff0;
 iVar2 = 0xc;
 do {
  uVar1 = uVar1 << 1;
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return uVar1 | param_1 & 0xf;
/* ==== FC470 FC42:0050 lib_malloc (no caller found) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
int lib_malloc(uint param_1)
 
 if ((param_1 != 0) && (param_1 < 0xffea)) {
  uVar3 = (param_1 + 5) / 6;
  uVar4 = uVar3 + 1;
  uVar11 = (u16)((ulong)_m5c0a >> 0x10);
  puVar10 = (uint *)_m5c0a;
  local_a = _m5c0a;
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
     _m5c0a = local_a;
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
     lib_free_block(uVar8 + 6,uVar9);
     local_6 = _m5c0a; }
    uVar11 = (u16)((ulong)local_6 >> 0x10);
    local_a = local_6;
    puVar10 = (uint *)local_6; } while( true ); } }
 return 0;
/* ==== FC609 FC42:01E9 lib_free_block */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void lib_free_block(uint param_1,uint param_2)
 
 if (param_2 == 0 && param_1 == 0) {
  return; }
 uVar1 = lib_far_to_linear(param_1,param_2);
 uVar9 = in_DX - (uint)(uVar1 < 6);
 puVar2 = (uint *)lib_linear_to_far(uVar1 - 6);
 local_6 = (uint *)C22(uVar9,puVar2);
 local_a = _m5c0a;
 uVar1 = uVar9;
 do {
  uVar3 = lib_far_to_linear((uint)puVar2,uVar9);
  uVar13 = uVar1;
  uVar4 = lib_far_to_linear((uint)(uint *)local_a,local_a._2_2_);
  if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
   uVar3 = lib_far_to_linear((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
   if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_c73f; }
  uVar3 = lib_far_to_linear((uint)(uint *)local_a,local_a._2_2_);
  uVar13 = uVar1;
  uVar4 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
  if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
   uVar3 = lib_far_to_linear((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = lib_far_to_linear((uint)(uint *)local_a,local_a._2_2_);
   if ((uVar1 < uVar13) || ((uVar13 == uVar1 && (uVar4 <= uVar3)))) {
LAB_f000_c73f:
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
        _m5c0a = local_a;
        return; }
       if (uVar5 <= uVar6) {
        _m5c0a = local_a;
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
    _m5c0a = local_a;
    return; }
   uVar3 = lib_far_to_linear((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = lib_far_to_linear(*local_a,((uint *)local_a)[1]);
   if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_c73f; }
  uVar1 = ((uint *)local_a)[1];
  local_a = (uint *)C22(uVar1,(uint *)*local_a); } while( true );
/* ==== FC980 FC42:0560 lib_sbrk (no caller found) */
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
   _m0d46 = C22(lib_stack_limit_p4,lib_stack_limit_p2 + param_1); } }
 return uVar1;
/* ==== FCA00 FCA0:0000 lib_fflush */
/* WARNING: Instruction at (ram,0x000fca7b) overlaps instruction at (ram,0x000fca7a)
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
  empty_FCA80(); }
 *(byte *)(piVar2 + 5) = *(byte *)(piVar2 + 5) | 0x20;
 return 0xffff;
/* ==== FCA80 FCA8:0000 empty_FCA80 */
undefined2 empty_FCA80(void)
 return 0;
/* ==== FCA8E FCA8:000E lib_atexit (no caller found) */
undefined2 lib_atexit(undefined2 param_1,undefined2 param_2)
 
 if (lib_files_p84 == 0x20) {
  return 1; }
 iVar1 = lib_files_p84 * 4;
 lib_files_p84 = lib_files_p84 + 1;
 *(u16 *)(iVar1 + 0x5640) = param_1;
 *(u16 *)(iVar1 + 0x5642) = param_2;
 return 0;
/* ==== FCABB FCA8:003B lib_run_atexit */
void lib_run_atexit(void)
 
 while (0 < lib_files_p84) {
  lib_files_p84 = lib_files_p84 + -1;
  puVar1 = (u16 *)(lib_files_p84 * 4 + 0x5640);
  (*(code *)*puVar1)(0xfca8); }
 return;
/* ==== FCADA FCAD:000A lib_init_variables */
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
/* ==== FCB84 FCAD:00B4 lib_init_block_a */
void near lib_init_block_a(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 lib_init_zero(pbVar2 + 3,uVar3,C11(pbVar2[1],bVar1),(int *)C22(unaff_SS,&local_4),
     in_stack_00000006 - 3);
 return;
/* ==== FCBD1 FCAD:0101 lib_init_block_b */
void near lib_init_block_b(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 lib_init_pattern((char *)C22(uVar3,pbVar2 + 3),C11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
     (char *)C22(in_stack_0000000a,in_stack_00000008));
 return;
/* ==== FCC24 FCAD:0154 lib_init_next */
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
/* ==== FCCC4 FCAD:01F4 lib_init_pattern */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
char * __cdecl16near
lib_init_pattern(char *param_1,u16 param_2,int *param_3,u16 param_4,char *param_5)
 
 pcVar5 = param_1;
 if (*param_5 != '\0') {
  lib_files_p1D4 = 0;
  _m5c26 = &D_5812;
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
     lib_init_zero((u8 *)&D_5812,0x40,param_2,(int *)C22(param_4,param_3),0x14);
     lib_files_p1D4 = 0;
     _m5c26 = &D_5812; }
    pcVar3 = _m5c26;
    param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
    _m5c26 = (char *)C22(_m5c28,D_5826 + 1);
    *pcVar3 = *pcVar5;
    lib_files_p1D4 = lib_files_p1D4 + 1;
    iVar8 = iVar8 + -1; } }
  else {
   param_1 = (char *)C22(uVar7,pcVar4 + 4);
   for (iVar8 = 1; iVar8 <= C11(cVar2,cVar1); iVar8 = iVar8 + 1) {
    param_1 = lib_init_pattern(param_1,param_2,param_3,param_4,param_5); } } }
 if (0 < (int)lib_files_p1D4) {
  lib_init_zero((u8 *)&D_5812,0x40,param_2,(int *)C22(param_4,param_3),lib_files_p1D4
     );
  lib_files_p1D4 = 0;
  _m5c26 = &D_5812; }
 return param_1;
/* ==== FCE23 FCAD:0353 lib_init_zero */
void __cdecl16near
lib_init_zero(u16 param_1,u16 param_2,u16 param_3,int *param_4,uint param_5)
 
 puVar1 = (u16 *)*param_4;
 lib_set_pointer(param_1,param_2,(u16 *)C22(unaff_SS,&local_4),
     (u16 **)C22(unaff_SS,&local_6),1);
 copy_words(local_4,local_6,param_3,puVar1,param_5);
 *param_4 = (int)puVar1 + param_5;
 return;
/* ==== FCE6E FCAD:039E lib_init_read_entry */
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
/* ==== FCF38 FCAD:0468 lib_make_pointer */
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
/* ==== FCF87 FCAD:04B7 lib_set_pointer */
void __cdecl16near
lib_set_pointer(u16 param_1,u16 param_2,u16 *param_3,u16 *param_4,int param_5)
 if (param_5 == 0) {
  param_2 = 0x40; }
 *param_3 = param_2;
 *param_4 = param_1;
 return;
/* ==== FCFAB FCAD:04DB lib_long_shift */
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
/* ==== FCFD3 FCAD:0503 lib_normalise_pointer */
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
/* ==== FD01E FCAD:054E lib_return_1 (no caller found) */
/* WARNING: Instruction at (ram,0x000fd03c) overlaps instruction at (ram,0x000fd03b)
  */
undefined2 near lib_return_1(void)
 return_3();
 return 1;
/* ==== FD042 FD04:0002 lib_assert */
void lib_assert(void)
 
 empty_FCA80();
 if (in_stack_0000000a != 0) {
  run_time_error_stop(); }
 return;
/* ==== FFFF0 FFFF:0000 reset_and_startup */
/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */
/* WARNING: This function may have set the stack pointer */
void reset_and_startup(void)
 
 D_782E = 0xfa18;
 D_782C = 0xb254;
 init_v50();
 D_782E = 0xe01a;
 uVar9 = 0xfcad;
 D_782C = 0xb259;
 lib_init_variables();
 lib_stack_limit = 0;
 lib_stack_limit_p12 = (u8 *)0x5830;
 lib_stack_limit_p10 = 0x2000;
 puVar8 = (u16 *)0x6;
 COPYWORDS(0x2723);
 D_782E = 0xb28a;
 empty_FB311();
 if ((lib_stack_limit_p10 & 0xfffe) < 0x40) {
  uVar5 = 0x95e;
  uVar4 = 0x15;
  puVar8 = (u16 *)(u8 *)0x7830; }
 else {
  puVar8 = (u16 *)&D_782E;
  D_782E = 0;
  lib_stack_limit_p4 = 0x7c3;
  lib_stack_limit_p2 = 0;
  uVar6 = lib_stack_limit_p18 - 0x7c2;
  if (lib_stack_limit_p18 + 1U < 0x7c3 || uVar6 == 0) {
   uVar5 = 0x973;
   uVar4 = 0x16; }
  else {
   uVar4 = 4;
   lib_stack_limit_p6 = uVar6 * 0x10;
   lib_stack_limit_p8 = uVar6 >> 0xc;
   uVar5 = 0;
   D_782E = 0xfcad;
   D_782C = 0xb2e4;
   D_782E = lib_init_heap_and_files();
   D_782C = 0xfc2d;
   uVar9 = 0xfc35;
   D_782A = 0xb2ea;
   lib_exit_flush();
   puVar8 = (u16 *)&D_782E; } }
 while( true ) {
  *(u16 *)((int)puVar8 + -2) = 1;
  *(u16 *)((int)puVar8 + -4) = uVar4;
  *(u16 *)((int)puVar8 + -6) = 0x40;
  *(u16 *)((int)puVar8 + -8) = uVar5;
  *(u16 *)((int)puVar8 + -10) = uVar9;
  uVar9 = 0xfd04;
  *(u16 *)((int)puVar8 + -0xc) = 0xb2f6;
  puVar2 = (u8 *)lib_assert();
  uVar5 = *(u16 *)((int)puVar8 + -8);
  puVar7 = (u8 *)((int)puVar8 + (-4 - (int)puVar2));
  if ((puVar2 <= (u8 *)((int)puVar8 + -4)) && (lib_stack_limit_p12 <= puVar7)) break;
  uVar5 = 0x989;
  uVar4 = 0x19;
  puVar8 = (u16 *)((int)puVar8 + -4); }
 *(u16 *)(puVar7 + -2) = *(u16 *)((int)puVar8 + -6);
 *(u16 *)(puVar7 + -4) = uVar5;
 return;