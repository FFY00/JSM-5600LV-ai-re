/* V50-AUTO V2.05, CD board U22 and U23 (FFY00). Pseudo-C from Ghidra, shortened. Header: address in memory, segment:offset, name.
   D_xxxx and named variables are in segment 0040. COPYWORDS is a block copy. Where it differs from the .asm listing, the .asm is right. */
/* ==== E0078 E007:0008 F_E0078 (no caller found) */
undefined2 F_E0078(void)
 return 0x40;
/* ==== E0084 E008:0004 F_E0084 */
undefined1 F_E0084(void)
 return first_afd_done;
/* ==== E0094 E008:0014 F_E0094 */
void F_E0094(undefined1 param_1)
 first_afd_done = param_1;
 return;
/* ==== E00A6 E008:0026 main */
void main(void)
 
 F_E07A6();
 init_rs485('!');
 F_E0094(0);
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
   sample_zsensor(&D_0A42); }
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
/* ==== E01BE E008:013E F_E01BE (no caller found) */
undefined2 F_E01BE(void)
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
/* ==== E0276 E01B:00C6 F_E0276 */
undefined4 near F_E0276(void)
 out(0xffe9,0x40);
 out(0xf816,3);
 out(0xf814,0x4e);
 out(0xf812,0x10);
 return 0xf8120010;
/* ==== E029E E01B:00EE F_E029E */
undefined4 near F_E029E(void)
 out(0xf800,0x13);
 out(0xf802,0xf8);
 out(0xf802,1);
 out(0xf802,0xff);
 return 0xf80200ff;
/* ==== E02C6 E01B:0116 F_E02C6 */
undefined4 near F_E02C6(byte param_1,undefined1 param_2)
 out(0xf80e,0x36);
 out(0xf808,param_2);
 out(0xf808,param_1);
 return C22(0xf808,(uint)param_1);
/* ==== E02E8 E01B:0138 F_E02E8 */
undefined4 near F_E02E8(byte param_1,undefined1 param_2)
 out(0xf80e,0x76);
 out(0xf80a,param_2);
 out(0xf80a,param_1);
 return C22(0xf80a,(uint)param_1);
/* ==== E030A E01B:015A F_E030A */
undefined4 near F_E030A(byte param_1,undefined1 param_2)
 out(0xf80e,0xb6);
 out(0xf80c,param_2);
 out(0xf80c,param_1);
 return C22(0xf80c,(uint)param_1);
/* ==== E032C E01B:017C F_E032C */
undefined4 near F_E032C(void)
 
 F_E02C6(0xc3,0x50);
 F_E02E8(1,0x50);
 uVar1 = F_E030A(0,0x1e);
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
 F_E0276();
 F_E029E();
 uVar1 = F_E032C();
 return (int)uVar1;
/* ==== E03CE E01B:021E F_E03CE */
undefined1 F_E03CE(undefined1 param_1,undefined1 param_2)
 out(0xf80e,0x36);
 out(0xf808,param_2);
 out(0xf808,param_1);
 return param_1;
/* ==== E03F0 E01B:0240 F_E03F0 */
undefined1 F_E03F0(undefined1 param_1,undefined1 param_2)
 out(0xf80e,0x76);
 out(0xf80a,param_2);
 out(0xf80a,param_1);
 return param_1;
/* ==== E0412 E01B:0262 set_sample_clock */
undefined1 set_sample_clock(undefined1 param_1,undefined1 param_2)
 
 if ((sample_clock_from_scan != '\0') && (sample_clock_from_scan == '\x01')) {
  local_4 = (u8)(D_000E * 0x19);
  param_2 = local_4;
  uStack_3 = (u8)((uint)(D_000E * 0x19) >> 8);
  param_1 = uStack_3; }
 out(0xf80e,0xb6);
 out(0xf80c,param_2);
 out(0xf80c,param_1);
 return param_1;
/* ==== E0462 E046:0002 delay_100us_units */
void delay_100us_units(int param_1)
 do {
  F_E0484();
  param_1 = param_1 + -1; } while (param_1 != 0);
 return;
/* ==== E0471 E046:0011 F_E0471 (no caller found) */
void F_E0471(int param_1)
 do {
  F_E05F4();
  param_1 = param_1 + -1; } while (param_1 != 0);
 return;
/* ==== E0484 E046:0024 F_E0484 */
void near F_E0484(void)
 return;
/* ==== E05F4 E046:0194 F_E05F4 */
void near F_E05F4(void)
 return;
/* ==== E0604 E046:01A4 isr_timer0_report (no caller found) */
undefined4 isr_timer0_report(void)
 
 report_calibration();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0628 E046:01C8 F_E0628 (no caller found) */
undefined4 F_E0628(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0640 E046:01E0 isr_timer1_report (no caller found) */
undefined4 isr_timer1_report(void)
 
 report_contrast_brightness();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0664 E046:0204 F_E0664 (no caller found) */
undefined2 F_E0664(void)
 
 return in_AX;
/* ==== E0672 E046:0212 F_E0672 (no caller found) */
undefined2 F_E0672(void)
 
 return in_AX;
/* ==== E0680 E046:0220 isr_sampling_done (no caller found) */
undefined4 isr_sampling_done(void)
 
 F_E073E();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06A4 E046:0244 F_E06A4 (no caller found) */
undefined4 F_E06A4(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06BC E046:025C F_E06BC (no caller found) */
undefined4 F_E06BC(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06D4 E046:0274 F_E06D4 (no caller found) */
undefined4 F_E06D4(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06EC E046:028C F_E06EC (no caller found) */
undefined2 F_E06EC(void)
 
 return in_AX;
/* ==== E06FA E046:029A isr_timer0_countdown (no caller found) */
undefined4 isr_timer0_countdown(void)
 
 iVar1 = timeout_running();
 if (iVar1 == 0) {
  stop_timeout(); }
 else {
  iVar1 = timeout_running();
  F_EE82C(iVar1 + -1); }
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E073E E073:000E F_E073E */
void F_E073E(void)
 sampling_done_flag = 1;
 return;
/* ==== E0750 E073:0020 clear_sampling_done */
void clear_sampling_done(void)
 sampling_done_flag = 0;
 return;
/* ==== E0762 E073:0032 sampling_done */
undefined2 sampling_done(void)
 return sampling_done_flag;
/* ==== E0772 E073:0042 F_E0772 (no caller found) */
void F_E0772(void)
 D_0010 = 1;
 return;
/* ==== E0784 E073:0054 F_E0784 (no caller found) */
undefined2 F_E0784(void)
 return D_0010;
/* ==== E0794 E073:0064 F_E0794 (no caller found) */
void F_E0794(void)
 D_0010 = 0;
 return;
/* ==== E07A6 E073:0076 F_E07A6 */
byte F_E07A6(void)
 
 out(0x10,0x68);
 out(0x12,0x34);
 vec_FD_off = 0x80;
 vec_FD_seg = 0xe060;
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xdf);
 return bVar1 & 0xdf;
/* ==== E07DC E07D:000C F_E07DC */
undefined2 F_E07DC(void)
 return 0x40;
/* ==== E07E8 E07D:0018 F_E07E8 */
void F_E07E8(void)
 
 uVar1 = get_scan_mode();
 if ((uVar1 == 1) || (uVar1 = get_scan_mode(), uVar1 == 4)) {
  F_F66AA('\x01');
  return; }
 return;
/* ==== E0814 E07D:0044 run_auto_function */
void run_auto_function(uint param_1)
 
 puVar1 = (u16 *)((param_1 >> 8 & 0xf) * 4 + 0x14);
 (*(code *)*puVar1)(0xe07d,0x40);
 F_E35E0();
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
  bVar1 = F_F6698();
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
   F_E07E8(); } }
 release_io_bus();
 send_scan_speed();
 send_finished(uVar2 + 0x4101);
 return;
/* ==== E0A6E E07D:029E cmd_5201_acb */
void cmd_5201_acb(void)
 
 F_ED364();
 uVar2 = request_io_bus();
 if ((char)uVar2 == '\x01') {
  uVar2 = auto_allowed();
  if ((char)uVar2 == '\x01') {
   send_started((u16 *)&D_5204);
   run_auto_function(0x5201);
   F_E07E8(); } }
 release_io_bus();
 uVar1 = F_EBA16();
 if (C11(xo_AH,uVar1) == 1) {
  send_OL();
  F_EBA04(); }
 send_scan_speed();
 send_finished((u16 *)&D_5202);
 return;
/* ==== E0AE6 E07D:0316 cmd_5301_afd */
void cmd_5301_afd(void)
 
 local_6 = 0x5301;
 uVar1 = F_ED364();
 if ((uVar1 & 0x80) == 0x80) {
  local_6 = 0x5501; }
 uVar2 = request_io_bus();
 if ((char)uVar2 == '\x01') {
  uVar2 = auto_allowed();
  if ((char)uVar2 == '\x01') {
   send_started(0x5304);
   run_auto_function(local_6);
   F_E07E8(); } }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== E0B60 E07D:0390 cmd_5401_asd */
void cmd_5401_asd(void)
 
 local_6 = 0x5401;
 uVar2 = F_ED364();
 uVar2 = uVar2 & 0x30;
 if (uVar2 == 0x20) {
  local_6 = 0x5601; }
 else if (uVar2 == 0x10) {
  local_6 = 0x5701; }
 else if (uVar2 == 0x30) {
  local_6 = 0x5801; }
 uVar3 = request_io_bus();
 if (((char)uVar3 == '\x01') && (uVar3 = auto_allowed(), (char)uVar3 == '\x01')) {
  send_started((u16 *)&D_5404);
  run_auto_function(local_6);
  F_E07E8(); }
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
 uVar1 = F_EBA16();
 if (C11(xo_AH,uVar1) == 1) {
  send_OL();
  F_EBA04(); }
 send_scan_speed();
 send_finished(0x5402);
 return;
/* ==== E1854 E07D:1084 F_E1854 (no caller found) */
void F_E1854(void)
 
 iVar1 = OL_from_working_distance();
 F_FB0E8(iVar1 - D_098E,0);
 F_FB0E8(100,0);
 F_FAC2F();
 F_FABF6();
 return;
/* ==== E19B0 E07D:11E0 F_E19B0 (no caller found) */
/* WARNING: Removing unreachable block (ram,0x000e1b64) */
void near F_E19B0(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x1a)),
     in_stack_0000ffe6);
 F_FABDA(in_stack_0000ffe6,in_stack_0000ffe8);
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
   F_FB0E8(0x79e,0);
   F_FAF4F(uVar3,iVar5);
   F_FAB68();
   F_FABF6();
   uVar4 = fp_to_int();
   local_a = (uint)uVar4;
   if (0xfff < local_a) {
    local_4 = local_4 - 1;
    local_a = local_a / 10; }
   if ((local_a < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1;
    local_a = local_a * 10; }
   uVar4 = F_FB0E8(local_8,0);
   if (0x8d06db < uVar4) {
    local_4 = local_4 - 1;
    local_8 = local_8 / 10; }
   D_5432 = (byte)(local_4 + 1) & 3;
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
/* ==== E1BF0 E0C5:0FA0 F_E1BF0 */
void near F_E1BF0(void)
 
 F_FABF6();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 F_F8874();
 F_F50DC();
 F_F4FEE();
 F_F7DEA();
 F_F7F2C();
 return;
/* ==== E1C7E E0C5:102E set_OL */
void set_OL(uint param_1)
 OL = param_1;
 F_F8C14();
 F_E1BF0();
 F_F50DC();
 F_F4FEE();
 F_F7F2C();
 F_F7DEA();
 io_board_write(0xf0,4,'$',OL);
 F_E1BF0();
 return;
/* ==== E1CD2 E0C5:1082 set_OL_fine */
void set_OL_fine(uint param_1)
 OL_fine = param_1;
 io_board_write(0xf0,0,' ',param_1);
 return;
/* ==== E1CFE E0C5:10AE F_E1CFE (no caller found) */
void F_E1CFE(void)
 delay_100us_units(100);
 delay_100us_units(100);
 delay_100us_units(100);
 return;
/* ==== E1D28 E0C5:10D8 F_E1D28 */
undefined4 near F_E1D28(void)
 
 uVar4 = 0xe0c5;
 puVar3 = (u16 *)0x1d39;
 bVar1 = get_kV_code();
 local_6 = (uint)bVar1;
 working_distance_mm((u16 *)C22(unaff_SS,local_a + -3),puVar3);
 F_FABDA(puVar3,uVar4);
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
 F_E1D28();
 return;
/* ==== E1DE2 E0C5:1192 F_E1DE2 (no caller found) */
uint F_E1DE2(void)
 
 uVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(3);
 delay_100(5);
 return uVar1;
/* ==== E1E1E E0C5:11CE F_E1E1E (no caller found) */
uint F_E1E1E(void)
 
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
/* ==== E1EB6 E0C5:1266 F_E1EB6 (no caller found) */
int F_E1EB6(void)
 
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
/* ==== E1F3C E0C5:12EC F_E1F3C */
uint F_E1F3C(void)
 
 set_OL(0x666);
 delay_1000(2);
 uVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(2);
 return uVar1;
/* ==== E1F80 E0C5:1330 F_E1F80 (no caller found) */
void F_E1F80(uint param_1)
 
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
/* ==== E2024 E0C5:13D4 F_E2024 (no caller found) */
uint F_E2024(uint param_1)
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E2040 E0C5:13F0 move_AFC_offset_into_OL */
void move_AFC_offset_into_OL(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_10 + -3),in_stack_0000ffea);
 F_FABDA(in_stack_0000ffea,in_stack_0000ffec);
 uVar4 = fp_to_int();
 uVar3 = (uint)uVar4;
 uVar1 = F_EA25C();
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
 F_E225C();
 set_video_adc_dacs();
 F_F64B8(0);
 io_board_write(0xf3,0x88,'\0',0);
 io_board_write(0xf3,0x84,'\0',0x20);
 delay_100(1);
 return;
/* ==== E2202 E0C5:15B2 scan_auto_off */
void scan_auto_off(void)
 
 io_board_write(0xf3,0x84,'\0',0);
 bVar1 = F_F6698();
 F_F64B8(bVar1);
 return;
/* ==== E2238 E0C5:15E8 set_scan_pattern */
undefined1 set_scan_pattern(undefined1 param_1)
 out(0,param_1);
 return param_1;
/* ==== E224A E0C5:15FA start_sampling */
undefined2 start_sampling(void)
 out(0xc,6);
 return 6;
/* ==== E225C E0C5:160C F_E225C */
undefined2 F_E225C(void)
 out(4,0);
 return 0;
/* ==== E226C E0C5:161C set_video_adc_dacs */
void set_video_adc_dacs(void)
 
 uVar1 = F_EDE9A();
 out(0x10,uVar1);
 uVar1 = F_EDE78();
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
/* ==== E2396 E0C5:1746 F_E2396 */
int F_E2396(int param_1)
 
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
/* ==== E24B0 E0C5:1860 F_E24B0 */
void near F_E24B0(void)
 D_0038 = 0;
 D_003A = 0;
 D_003C = 0;
 D_003E = 0;
 D_0040 = 0;
 return;
/* ==== E24D2 E0C5:1882 F_E24D2 (no caller found) */
undefined1 near F_E24D2(uint param_1,uint param_2,int param_3)
 
 uVar1 = get_magnification();
 if ((C11(xo_AH,uVar1) < 0x4e) || (0x67 < C11(xo_AH,uVar1))) {
  return 1; }
 if ((D_003E < param_2) || ((param_2 == D_003E && (D_003C <= param_1)))) {
  D_0040 = 0; }
 else {
  D_0040 = D_0040 + 1;
  if (param_3 <= D_0040) {
   D_003C = param_1;
   D_003E = param_2;
   D_0040 = 0;
   return 0; } }
 D_003E = param_2;
 D_003C = param_1;
 return 1;
/* ==== E2550 E0C5:1900 F_E2550 */
undefined1 near F_E2550(uint param_1,uint param_2,int param_3)
 if ((param_2 < D_003A) || ((param_2 == D_003A && (param_1 <= D_0038)))) {
  if ((param_2 < D_003E) || ((param_2 == D_003E && (param_1 <= D_003C)))) {
   D_0040 = D_0040 + 1;
   if (D_0040 < param_3) {
    D_003C = param_1;
    D_003E = param_2;
    return 1; }
   D_003C = param_1;
   D_003E = param_2;
   return 0; } }
 else {
  D_0038 = param_1;
  D_003A = param_2; }
 D_0040 = 0;
 D_003C = param_1;
 D_003E = param_2;
 return 1;
/* ==== E25C8 E0C5:1978 F_E25C8 */
uint near F_E25C8(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5)
 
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
 F_E24B0();
 return local_6;
/* ==== E2684 E0C5:1A34 F_E2684 */
uint near F_E2684(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5)
 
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
 F_E24B0();
 return local_6;
/* ==== E2752 E0C5:1B02 F_E2752 */
uint __cdecl16near
F_E2752(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6)
 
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
  cVar2 = F_E2550(*puVar7,puVar7[1],param_6);
  if (cVar2 == '\0') break;
  local_6 = local_6 + 1; }
 local_6 = local_6 + 1;
LAB_e000_2827:
 F_E24B0();
 return local_6;
/* ==== E2832 E0C5:1BE2 F_E2832 */
uint __cdecl16near
F_E2832(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6)
 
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
  cVar2 = F_E2550(*puVar7,puVar7[1],param_6);
  if (cVar2 == '\0') break;
  local_6 = local_6 + 1; }
 local_6 = local_6 + 1;
LAB_e000_291a:
 F_E24B0();
 return local_6;
/* ==== E2926 E0C5:1CD6 F_E2926 */
uint __cdecl16near
F_E2926(uint param_1,uint param_2,uint param_3,int param_4,undefined4 param_5,int param_6)
 
 set_OL(param_1);
 set_AFC(0x800);
 delay_1000(1);
 local_8 = 0;
 local_4 = param_1;
 do {
  if (param_2 < local_4) {
LAB_e000_2a39:
   F_E24B0();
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
  cVar2 = F_E2550(*puVar8,puVar8[1],param_6);
  if (cVar2 == '\0') {
   local_8 = local_8 + 1;
   goto LAB_e000_2a39; }
  local_4 = local_4 + uVar3;
  local_8 = local_8 + 1; } while( true );
/* ==== E2A44 E0C5:1DF4 F_E2A44 */
uint near F_E2A44(uint param_1,uint param_2,uint param_3,int param_4,undefined4 param_5)
 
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
/* ==== E2F40 E0C5:22F0 F_E2F40 */
int near F_E2F40(uint param_1,uint param_2,int param_3,int param_4,undefined4 param_5)
 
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
/* ==== E3070 E0C5:2420 F_E3070 */
void F_E3070(uint *param_1,undefined2 param_2,int param_3)
 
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
/* ==== E3120 E0C5:24D0 F_E3120 */
void F_E3120(uint *param_1,undefined2 param_2,int param_3)
 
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
/* ==== E31D4 E0C5:2584 F_E31D4 */
uint __cdecl16far
F_E31D4(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_10(1);
 local_4 = F_E25C8(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 F_E3070(local_a,0x40,local_4);
 return local_4;
/* ==== E3226 E0C5:25D6 F_E3226 */
uint __cdecl16far
F_E3226(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = F_E2684(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 F_E3120(local_a,0x40,local_4);
 return local_4;
/* ==== E3278 E0C5:2628 F_E3278 (no caller found) */
uint __cdecl16far
F_E3278(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = F_E2A44(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 F_E3120(local_a,0x40,local_4);
 return local_4;
/* ==== E32CA E0C5:267A F_E32CA (no caller found) */
uint __cdecl16far
F_E32CA(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = F_E2926(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 F_E3120(local_a,0x40,local_4);
 return local_4;
/* ==== E331E E0C5:26CE F_E331E */
uint __cdecl16far
F_E331E(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_10(1);
 local_4 = F_E2752(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 F_E3070(local_a,0x40,local_4);
 return local_4;
/* ==== E3372 E0C5:2722 F_E3372 (no caller found) */
uint __cdecl16far
F_E3372(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = F_E2832(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 F_E3120(local_a,0x40,local_4);
 return local_4;
/* ==== E33C6 E0C5:2776 F_E33C6 */
void __cdecl16far
F_E33C6(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_AFC(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E33FC E0C5:27AC F_E33FC (no caller found) */
void __cdecl16far
F_E33FC(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 F_E2F40(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3432 E0C5:27E2 F_E3432 */
void __cdecl16far
F_E3432(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_OL(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3468 E0C5:2818 F_E3468 */
void __cdecl16far
F_E3468(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_OL_wide(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E349E E0C5:284E F_E349E (no caller found) */
void near F_E349E(undefined2 *param_1,undefined2 param_2,uint param_3)
 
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
/* ==== E34F4 E0C5:28A4 F_E34F4 */
undefined2 F_E34F4(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_EA25C();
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
  uVar1 = F_EA25C();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E35AA E0C5:295A F_E35AA (no caller found) */
undefined2 F_E35AA(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_2_words(0,(char)focus_distance);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E35E0 E0C5:2990 F_E35E0 */
void F_E35E0(void)
 io_board_write(0xff,0xff,-1,0xffff);
 return;
/* ==== E35FE E0C5:29AE F_E35FE */
uint F_E35FE(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x18) {
  F_F79DC(0xd18);
  return C11(xo_AH,uVar1); }
 return 0xffff;
/* ==== E363C E0C5:29EC F_E363C (no caller found) */
undefined2 F_E363C(int param_1)
 
 uVar1 = 0x40;
 if (param_1 != -1) {
  uVar1 = F_F79DC(param_1 + 0xd00); }
 return uVar1;
/* ==== E3660 E0C5:2A10 F_E3660 */
void F_E3660(void)
 
 bVar1 = get_magnification();
 D_0042 = (uint)bVar1;
 return;
/* ==== E3676 E0C5:2A26 F_E3676 */
undefined2 F_E3676(void)
 return D_0042;
/* ==== E3686 E0C5:2A36 F_E3686 */
void F_E3686(void)
 D_0044 = get_contrast();
 return;
/* ==== E369A E0C5:2A4A F_E369A */
undefined2 F_E369A(void)
 return D_0044;
/* ==== E36AA E0C5:2A5A F_E36AA */
void F_E36AA(void)
 
 uVar2 = F_E3676();
 bVar1 = get_magnification();
 if (uVar2 != bVar1) {
  F_F79DC(uVar2 + 0xd00); }
 return;
/* ==== E36E6 E0C5:2A96 F_E36E6 */
void F_E36E6(void)
 
 iVar1 = get_contrast();
 iVar2 = F_E369A();
 if (iVar2 != iVar1) {
  uVar3 = F_E369A();
  set_contrast_PMT(uVar3); }
 return;
/* ==== E370E E0C5:2ABE F_E370E */
void F_E370E(void)
 working_distance_mm(&D_0046,(u16 *)&D_0040);
 return;
/* ==== E3728 E0C5:2AD8 F_E3728 */
void F_E3728(undefined2 *param_1)
 *param_1 = D_0046;
 ((u16 *)param_1)[1] = D_0048;
 return;
/* ==== E3744 E0C5:2AF4 F_E3744 (no caller found) */
uint F_E3744(void)
 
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
/* ==== E3794 E0C5:2B44 F_E3794 (no caller found) */
undefined2 F_E3794(int param_1)
 
 uVar1 = 0x40;
 if (param_1 != -1) {
  uVar1 = set_contrast_PMT(param_1); }
 return uVar1;
/* ==== E37B0 E0C5:2B60 F_E37B0 (no caller found) */
void F_E37B0(void)
 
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
  uVar2 = F_E2396(0x200);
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
/* ==== E38E0 E38E:0000 F_E38E0 */
uint near F_E38E0(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E3902 E38E:0022 F_E3902 */
int near F_E3902(uint param_1,uint param_2)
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
   D_01C0 = param_1;
   break;
  case 0xe398c:
   lvse_brightness = param_1;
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
   D_01C2 = param_1;
   break;
  case 0xe3a61:
   lvse_contrast = param_1;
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
  D_01BA = param_1; }
 else if (uVar1 == 3) {
  D_01BE = param_1; }
 else if (uVar1 == 4) {
  D_01DA = param_1; }
 else {
  contrast = param_1; }
 io_board_write(0xf2,0xac,-0x40,param_1);
 return;
/* ==== E3BF2 E38E:0312 F_E3BF2 */
void F_E3BF2(uint param_1)
 
 uVar1 = get_signal();
 if (uVar1 == 2) {
  D_01B8 = param_1; }
 else if (uVar1 == 3) {
  D_01BC = param_1; }
 else if (uVar1 == 4) {
  D_01DC = param_1; }
 else {
  brightness = param_1; }
 io_board_write(0xf2,0xad,-0x40,param_1);
 return;
/* ==== E3C6C E38E:038C F_E3C6C (no caller found) */
void F_E3C6C(uint param_1)
 D_01B6 = param_1;
 io_board_write(0xf2,0xbc,-0x3c,param_1);
 return;
/* ==== E3C98 E38E:03B8 F_E3C98 */
void F_E3C98(uint param_1)
 D_01C4 = param_1;
 io_board_write(0xf2,0xbd,-0x3c,param_1);
 return;
/* ==== E3CC4 E38E:03E4 set_CL */
void set_CL(uint param_1)
 io_board_write(0xf0,5,'$',param_1);
 return;
/* ==== E3CE6 E38E:0406 F_E3CE6 */
undefined2 F_E3CE6(byte param_1)
 
 uVar1 = 0x40;
 if (param_1 < 8) {
  D_01D9 = D_01D9 & 0x80 | param_1;
  uVar1 = io_board_write(0xf2,0xb0,'\0',(uint)D_01D9); }
 return uVar1;
/* ==== E3D2A E38E:044A F_E3D2A */
byte F_E3D2A(void)
 return D_01D9 & 0xf;
/* ==== E3D42 E38E:0462 mode_DC_on */
undefined2 mode_DC_on(void)
 out(4,8);
 return 8;
/* ==== E3D54 E38E:0474 F_E3D54 (no caller found) */
char F_E3D54(void)
 
 uVar1 = F_EDE9A();
 out(0x10,uVar1);
 cVar2 = F_EDE78();
 out(0x12,cVar2 + -0x20);
 return cVar2 + -0x20;
/* ==== E3D70 E38E:0490 scan_auto_DC */
void scan_auto_DC(void)
 mode_DC_on();
 set_video_adc_dacs();
 F_F64B8(0);
 io_board_write(0xf3,0x88,'\0',0);
 io_board_write(0xf3,0x84,'\0',0x20);
 delay_100(1);
 return;
/* ==== E3DC4 E38E:04E4 scan_restore */
void scan_restore(void)
 
 io_board_write(0xf3,0x84,'\0',0);
 bVar1 = F_F6698();
 F_F64B8(bVar1);
 return;
/* ==== E3DFA E38E:051A F_E3DFA */
void F_E3DFA(void)
 
 bVar1 = F_F6698();
 if (((bVar1 != 0) && (bVar1 != 1)) && (1 < bVar1)) {
  bVar1 = F_E3D2A();
  F_E3CE6((bVar1 & 4) + 3); }
 return;
/* ==== E3E42 E38E:0562 F_E3E42 */
undefined4 near F_E3E42(uint param_1,int param_2,byte param_3)
 
 if ((param_2 != 0) || (param_3 < param_1)) {
  bVar1 = param_1 < param_3;
  param_1 = param_1 - param_3;
  param_2 = param_2 - (uint)bVar1;
  if ((param_2 == 0) && (param_1 < 4)) {
   param_1 = 4;
   param_2 = 0; } }
 return C22(param_2,param_1);
/* ==== E3E8C E38E:05AC F_E3E8C */
uint near F_E3E8C(uint param_1,int param_2,byte param_3)
 
 bVar1 = CARRY2(param_1,(uint)param_3);
 param_1 = param_1 + param_3;
 if ((param_2 + (uint)bVar1 != 0) || (0xff < param_1)) {
  param_1 = 0xff; }
 return param_1;
/* ==== E3EC4 E38E:05E4 F_E3EC4 */
void F_E3EC4(int param_1,uint param_2,uint param_3,uint param_4)
 
 local_5 = -1;
 if (param_1 == 0x1e0d) {
  D_006C = param_2 >> 8;
  uVar2 = 0;
  D_006E = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = F_E3E42(*(uint *)(local_4 * 4 + 0x58),*(int *)(local_4 * 4 + 0x5a),10);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0x5c) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x5e) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = F_E3E8C(*(uint *)(local_4 * 4 + 0x60),*(int *)(local_4 * 4 + 0x62),10);
   *(uint *)(local_4 * 4 + 0x5c) = uVar1;
   *(u16 *)(local_4 * 4 + 0x5e) = uVar2; }
  D_0090 = param_2 & 0xff;
  uVar2 = 0;
  D_0092 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = F_E3E8C(*(uint *)(local_4 * 4 + 0x7c),*(int *)(local_4 * 4 + 0x7e),7);
   *(uint *)(local_4 * 4 + 0x80) = uVar1;
   *(u16 *)(local_4 * 4 + 0x82) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = F_E3E42(*(uint *)(local_4 * 4 + 0x84),*(int *)(local_4 * 4 + 0x86),7);
   *(u16 *)(local_4 * 4 + 0x80) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x82) = (int)((ulong)uVar3 >> 0x10); }
  D_00B4 = param_3 >> 8;
  uVar2 = 0;
  D_00B6 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = F_E3E42(*(uint *)(local_4 * 4 + 0xa0),*(int *)(local_4 * 4 + 0xa2),10);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0xa4) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xa6) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = F_E3E8C(*(uint *)(local_4 * 4 + 0xa8),*(int *)(local_4 * 4 + 0xaa),10);
   *(uint *)(local_4 * 4 + 0xa4) = uVar1;
   *(u16 *)(local_4 * 4 + 0xa6) = uVar2; }
  D_00D8 = param_3 & 0xff;
  uVar2 = 0;
  D_00DA = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = F_E3E8C(*(uint *)(local_4 * 4 + 0xc4),*(int *)(local_4 * 4 + 0xc6),7);
   *(uint *)(local_4 * 4 + 200) = uVar1;
   *(u16 *)(local_4 * 4 + 0xca) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = F_E3E42(*(uint *)(local_4 * 4 + 0xcc),*(int *)(local_4 * 4 + 0xce),7);
   *(u16 *)(local_4 * 4 + 200) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xca) = (int)((ulong)uVar3 >> 0x10); }
  D_00FC = param_4 >> 8;
  uVar2 = 0;
  D_00FE = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = F_E3E42(*(uint *)(local_4 * 4 + 0xe8),*(int *)(local_4 * 4 + 0xea),5);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0xec) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xee) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = F_E3E8C(*(uint *)(local_4 * 4 + 0xf0),*(int *)(local_4 * 4 + 0xf2),6);
   *(uint *)(local_4 * 4 + 0xec) = uVar1;
   *(u16 *)(local_4 * 4 + 0xee) = uVar2; }
  D_0120 = param_4 & 0xff;
  uVar2 = 0;
  D_0122 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = F_E3E8C(*(uint *)(local_4 * 4 + 0x10c),*(int *)(local_4 * 4 + 0x10e),7);
   *(uint *)(local_4 * 4 + 0x110) = uVar1;
   *(u16 *)(local_4 * 4 + 0x112) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = F_E3E42(*(uint *)(local_4 * 4 + 0x114),*(int *)(local_4 * 4 + 0x116),7);
   *(u16 *)(local_4 * 4 + 0x110) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x112) = (int)((ulong)uVar3 >> 0x10); }
  while (local_5 != '\0') {
   local_5 = send_4_words(0x8d,(char)param_2,(char)param_3,(char)param_4); } }
 D_0180 = param_2;
 D_0182 = param_3;
 D_0184 = param_4;
 return;
/* ==== E4216 E38E:0936 F_E4216 */
void F_E4216(void)
 
 uVar2 = F_ED53E();
 uVar3 = F_ED53E();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)((int)(u16 *)&D_0978 + 1);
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
   target_peak_to_peak = D_0080;
   D_004E = D_0082;
   D_0054 = D_0900;
   break;
  case 0xe4297:
   target_peak_to_peak = D_0084;
   D_004E = D_0086;
   D_0054 = D_0902;
   break;
  case 0xe42b1:
   target_peak_to_peak = D_0088;
   D_004E = D_008A;
   D_0054 = D_0904;
   break;
  case 0xe42cb:
   target_peak_to_peak = D_008C;
   D_004E = D_008E;
   D_0054 = D_0906;
   break;
  case 0xe42e4:
   target_peak_to_peak = D_0090;
   D_004E = D_0092;
   D_0054 = D_0908;
   break;
  case 0xe42fd:
   target_peak_to_peak = D_0094;
   D_004E = D_0096;
   D_0054 = D_090A;
   break;
  case 0xe4316:
   target_peak_to_peak = D_0098;
   D_004E = D_009A;
   D_0054 = D_090C;
   break;
  case 0xe432f:
   target_peak_to_peak = D_009C;
   D_004E = D_009E;
   D_0054 = D_090E;
   break;
  case 0xe4348:
   target_peak_to_peak = D_00A0;
   D_004E = D_00A2;
   D_0054 = D_0910; }
  D_0056 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xa9a)) {
  case 0xe439a:
   target_average = D_005C;
   D_0052 = D_005E;
   D_0058 = D_0936;
   break;
  case 0xe43b4:
   target_average = D_0060;
   D_0052 = D_0062;
   D_0058 = D_0934;
   break;
  case 0xe43ce:
   target_average = D_0064;
   D_0052 = D_0066;
   D_0058 = D_0932;
   break;
  case 0xe43e8:
   target_average = D_0068;
   D_0052 = D_006A;
   D_0058 = D_0930;
   break;
  case 0xe4401:
   target_average = D_006C;
   D_0052 = D_006E;
   D_0058 = D_092E;
   break;
  case 0xe441a:
   target_average = D_0070;
   D_0052 = D_0072;
   D_0058 = D_092C;
   break;
  case 0xe4433:
   target_average = D_0074;
   D_0052 = D_0076;
   D_0058 = D_092A;
   break;
  case 0xe444c:
   target_average = D_0078;
   D_0052 = D_007A;
   D_0058 = D_0928;
   break;
  case 0xe4465:
   target_average = D_007C;
   D_0052 = D_007E;
   D_0058 = D_0926;
   break;
  case 0xe4485:
   goto override_jmp_e000_4375_case_5; }
  D_005A = 0; }
override_jmp_e000_4375_case_5:
 return;
/* ==== E448C E38E:0BAC F_E448C */
void F_E448C(void)
 
 uVar2 = F_ED53E();
 uVar3 = F_ED53E();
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
   target_peak_to_peak = D_0080;
   D_004E = D_0082;
   D_0054 = D_0900;
   break;
  case 0xe450d:
   target_peak_to_peak = D_0084;
   D_004E = D_0086;
   D_0054 = D_0902;
   break;
  case 0xe4527:
   target_peak_to_peak = D_0088;
   D_004E = D_008A;
   D_0054 = D_0904;
   break;
  case 0xe4541:
   target_peak_to_peak = D_008C;
   D_004E = D_008E;
   D_0054 = D_0906;
   break;
  case 0xe455a:
   target_peak_to_peak = D_0090;
   D_004E = D_0092;
   D_0054 = D_0908;
   break;
  case 0xe4573:
   target_peak_to_peak = D_0094;
   D_004E = D_0096;
   D_0054 = D_090A;
   break;
  case 0xe458c:
   target_peak_to_peak = D_0098;
   D_004E = D_009A;
   D_0054 = D_090C;
   break;
  case 0xe45a5:
   target_peak_to_peak = D_009C;
   D_004E = D_009E;
   D_0054 = D_090E;
   break;
  case 0xe45be:
   target_peak_to_peak = D_00A0;
   D_004E = D_00A2;
   D_0054 = D_0910; }
  D_0056 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xd10)) {
  case 0xe4610:
   target_average = D_005C;
   D_0052 = D_005E;
   D_0058 = D_0936;
   break;
  case 0xe462a:
   target_average = D_0060;
   D_0052 = D_0062;
   D_0058 = D_0934;
   break;
  case 0xe4644:
   target_average = D_0064;
   D_0052 = D_0066;
   D_0058 = D_0932;
   break;
  case 0xe465e:
   target_average = D_0068;
   D_0052 = D_006A;
   D_0058 = D_0930;
   break;
  case 0xe4677:
   target_average = D_006C;
   D_0052 = D_006E;
   D_0058 = D_092E;
   break;
  case 0xe4690:
   target_average = D_0070;
   D_0052 = D_0072;
   D_0058 = D_092C;
   break;
  case 0xe46a9:
   target_average = D_0074;
   D_0052 = D_0076;
   D_0058 = D_092A;
   break;
  case 0xe46c2:
   target_average = D_0078;
   D_0052 = D_007A;
   D_0058 = D_0928;
   break;
  case 0xe46db:
   target_average = D_007C;
   D_0052 = D_007E;
   D_0058 = D_0926;
   break;
  case 0xe46fb:
   goto override_jmp_e000_45eb_case_5; }
  D_005A = 0; }
override_jmp_e000_45eb_case_5:
 return;
/* ==== E4702 E38E:0E22 F_E4702 */
void F_E4702(void)
 
 uVar2 = F_ED53E();
 uVar3 = F_ED53E();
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
   target_peak_to_peak = D_00C8;
   D_004E = D_00CA;
   D_0054 = D_0900;
   break;
  case 0xe478c:
   target_peak_to_peak = D_00CC;
   D_004E = D_00CE;
   D_0054 = D_0902;
   break;
  case 0xe47a5:
   target_peak_to_peak = D_00D0;
   D_004E = D_00D2;
   D_0054 = D_0904;
   break;
  case 0xe47be:
   target_peak_to_peak = D_00D4;
   D_004E = D_00D6;
   D_0054 = D_0906;
   break;
  case 0xe47d7:
   target_peak_to_peak = D_00D8;
   D_004E = D_00DA;
   D_0054 = D_0908;
   break;
  case 0xe47f0:
   target_peak_to_peak = D_00DC;
   D_004E = D_00DE;
   D_0054 = D_090A;
   break;
  case 0xe480a:
   target_peak_to_peak = D_00E0;
   D_004E = D_00E2;
   D_0054 = D_090C;
   break;
  case 0xe4824:
   target_peak_to_peak = D_00E4;
   D_004E = D_00E6;
   D_0054 = D_090E;
   break;
  case 0xe483e:
   D_0054 = D_0910;
   D_0056 = 0;
   target_peak_to_peak = D_00E8;
   D_004E = D_00EA;
   goto LAB_e000_485e; }
  D_0056 = 0; }
LAB_e000_485e:
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xf90)) {
  case 0xe4890:
   target_average = D_00A4;
   D_0052 = D_00A6;
   D_0058 = D_0936;
   break;
  case 0xe48aa:
   target_average = D_00A8;
   D_0052 = D_00AA;
   D_0058 = D_0934;
   break;
  case 0xe48c4:
   target_average = D_00AC;
   D_0052 = D_00AE;
   D_0058 = D_0932;
   break;
  case 0xe48de:
   target_average = D_00B0;
   D_0052 = D_00B2;
   D_0058 = D_0930;
   break;
  case 0xe48f7:
   target_average = D_00B4;
   D_0052 = D_00B6;
   D_0058 = D_092E;
   break;
  case 0xe4910:
   target_average = D_00B8;
   D_0052 = D_00BA;
   D_0058 = D_092C;
   break;
  case 0xe4929:
   target_average = D_00BC;
   D_0052 = D_00BE;
   D_0058 = D_092A;
   break;
  case 0xe4942:
   target_average = D_00C0;
   D_0052 = D_00C2;
   D_0058 = D_0928;
   break;
  case 0xe495b:
   target_average = D_00C4;
   D_0052 = D_00C6;
   D_0058 = D_0926;
   break;
  case 0xe497b:
   goto override_jmp_e000_486b_case_5; }
  D_005A = 0; }
override_jmp_e000_486b_case_5:
 return;
/* ==== E4982 E38E:10A2 F_E4982 */
void F_E4982(void)
 
 uVar2 = F_ED53E();
 uVar3 = F_ED53E();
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
   target_peak_to_peak = D_0110;
   D_004E = D_0112;
   D_0054 = D_0900;
   break;
  case 0xe4a03:
   target_peak_to_peak = D_0114;
   D_004E = D_0116;
   D_0054 = D_0902;
   break;
  case 0xe4a1d:
   target_peak_to_peak = D_0118;
   D_004E = D_011A;
   D_0054 = D_0904;
   break;
  case 0xe4a37:
   target_peak_to_peak = D_011C;
   D_004E = D_011E;
   D_0054 = D_0906;
   break;
  case 0xe4a50:
   target_peak_to_peak = D_0120;
   D_004E = D_0122;
   D_0054 = D_0908;
   break;
  case 0xe4a69:
   target_peak_to_peak = D_0124;
   D_004E = D_0126;
   D_0054 = D_090A;
   break;
  case 0xe4a82:
   target_peak_to_peak = D_0128;
   D_004E = D_012A;
   D_0054 = D_090C;
   break;
  case 0xe4a9b:
   target_peak_to_peak = D_012C;
   D_004E = D_012E;
   D_0054 = D_090E;
   break;
  case 0xe4ab4:
   target_peak_to_peak = D_0130;
   D_004E = D_0132;
   D_0054 = D_0910; }
  D_0056 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x1206)) {
  case 0xe4b06:
   target_average = D_00EC;
   D_0052 = D_00EE;
   D_0058 = D_0936;
   break;
  case 0xe4b20:
   target_average = D_00F0;
   D_0052 = D_00F2;
   D_0058 = D_0934;
   break;
  case 0xe4b3a:
   target_average = D_00F4;
   D_0052 = D_00F6;
   D_0058 = D_0932;
   break;
  case 0xe4b54:
   target_average = D_00F8;
   D_0052 = D_00FA;
   D_0058 = D_0930;
   break;
  case 0xe4b6d:
   target_average = D_00FC;
   D_0052 = D_00FE;
   D_0058 = D_092E;
   break;
  case 0xe4b86:
   target_average = D_0100;
   D_0052 = D_0102;
   D_0058 = D_092C;
   break;
  case 0xe4b9f:
   target_average = D_0104;
   D_0052 = D_0106;
   D_0058 = D_092A;
   break;
  case 0xe4bb8:
   target_average = D_0108;
   D_0052 = D_010A;
   D_0058 = D_0928;
   break;
  case 0xe4bd1:
   target_average = D_010C;
   D_0052 = D_010E;
   D_0058 = D_0926;
   break;
  case 0xe4bf1:
   goto override_jmp_e000_4ae1_case_5; }
  D_005A = 0; }
override_jmp_e000_4ae1_case_5:
 return;
/* ==== E4BF8 E38E:1318 F_E4BF8 */
void F_E4BF8(void)
 
 uVar2 = F_ED53E();
 uVar3 = F_ED53E();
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
   target_peak_to_peak = D_0110;
   D_004E = D_0112;
   break;
  case 0xe4c65:
   target_peak_to_peak = D_0114;
   D_004E = D_0116;
   break;
  case 0xe4c6e:
   target_peak_to_peak = D_0118;
   D_004E = D_011A;
   break;
  case 0xe4c77:
   target_peak_to_peak = D_011C;
   D_004E = D_011E;
   break;
  case 0xe4c80:
   target_peak_to_peak = D_0120;
   D_004E = D_0122;
   break;
  case 0xe4c89:
   target_peak_to_peak = D_0124;
   D_004E = D_0126;
   break;
  case 0xe4c92:
   target_peak_to_peak = D_0128;
   D_004E = D_012A;
   break;
  case 0xe4c9b:
   target_peak_to_peak = D_012C;
   D_004E = D_012E;
   break;
  case 0xe4ca4:
   target_peak_to_peak = D_0130;
   D_004E = D_0132; } }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x13e4)) {
  case 0xe4ce4:
   target_average = D_00EC;
   D_0052 = D_00EE;
   D_0058 = D_0936;
   break;
  case 0xe4cfe:
   target_average = D_00F0;
   D_0052 = D_00F2;
   D_0058 = D_0934;
   break;
  case 0xe4d18:
   target_average = D_00F4;
   D_0052 = D_00F6;
   D_0058 = D_0932;
   break;
  case 0xe4d32:
   target_average = D_00F8;
   D_0052 = D_00FA;
   D_0058 = D_0930;
   break;
  case 0xe4d4b:
   target_average = D_00FC;
   D_0052 = D_00FE;
   D_0058 = D_092E;
   break;
  case 0xe4d64:
   target_average = D_0100;
   D_0052 = D_0102;
   D_0058 = D_092C;
   break;
  case 0xe4d7d:
   target_average = D_0104;
   D_0052 = D_0106;
   D_0058 = D_092A;
   break;
  case 0xe4d96:
   target_average = D_0108;
   D_0052 = D_010A;
   D_0058 = D_0928;
   break;
  case 0xe4daf:
   target_average = D_010C;
   D_0052 = D_010E;
   D_0058 = D_0926;
   break;
  case 0xe4dcf:
   goto override_jmp_e000_4cbf_case_5; }
  D_005A = 0; }
override_jmp_e000_4cbf_case_5:
 return;
/* ==== E4DD6 E38E:14F6 F_E4DD6 */
void F_E4DD6(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x151c)) {
  case 0xe4e2e:
   F_E448C();
   return;
  case 0xe4e37:
   F_E4702();
   return;
  case 0xe4e40:
   F_E4982();
   return;
  case 0xe4e49:
   F_E4BF8();
   return; } }
 F_E4216();
 return;
/* ==== E4E5C E38E:157C send_contrast_brightness */
void send_contrast_brightness(void)
 
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_contrast();
  local_3 = send_2_words(0,(char)uVar1); }
 D_0186 = get_contrast();
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_brightness();
  local_3 = send_2_words(0,(char)uVar1); }
 return;
/* ==== E4EB6 E38E:15D6 F_E4EB6 */
void F_E4EB6(void)
 
 local_3 = -1;
 uVar1 = F_ED7B8();
 local_8 = F_F0478();
 if (uVar1 == 2) {
  local_8 = ~local_8 & 0xfff; }
 while (local_3 != '\0') {
  local_3 = send_2_words(0,(char)local_8); }
 D_0188 = local_8;
 return;
/* ==== E4F16 E38E:1636 F_E4F16 */
void F_E4F16(void)
 
 local_3 = -1;
 bVar1 = F_E3D2A();
 iVar2 = (int)(u16 *)&D_5180 + (bVar1 & 0xf);
 while (local_3 != '\0') {
  local_3 = send_1_word((char)iVar2); }
 D_018A = iVar2;
 return;
/* ==== E4F58 E38E:1678 average_level */
void average_level(uint *param_1,undefined2 param_2,int param_3,undefined *param_4)
 
 local_6 = 0;
 local_4 = 0;
 for (local_8 = 0; (int)local_8 < param_3; local_8 = local_8 + 1) {
  bVar1 = CARRY2(local_6,(uint)*(byte *)(local_8 | 0x8000));
  local_6 = local_6 + *(byte *)(local_8 | 0x8000);
  local_4 = local_4 + bVar1; }
 D_12CA = local_6;
 D_12CC = local_4;
 D_12CE = (*(code *)param_4)(0xe38e);
 *param_1 = D_12CA;
 param_1[1] = D_12CC;
 param_1[2] = D_12CE;
 return;
/* ==== E4FD1 E38E:16F1 F_E4FD1 */
void F_E4FD1(uint *param_1,undefined2 param_2,int param_3,undefined *param_4)
 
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
 D_12D0 = local_6;
 D_12D2 = local_4;
 D_12D4 = (*(code *)param_4)(0xeddd);
 *param_1 = D_12D0;
 param_1[1] = D_12D2;
 param_1[2] = D_12D4;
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
 D_12D6 = local_6;
 D_12D8 = local_4;
 D_12DA = (*(code *)param_5)(0xe38e);
 *param_1 = D_12D6;
 param_1[1] = D_12D8;
 param_1[2] = D_12DA;
 return;
/* ==== E515E E38E:187E F_E515E (no caller found) */
void __cdecl16far
F_E515E(uint *param_1,u16 param_2,int param_3,int param_4,undefined *param_5)
 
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
   D_12DC = local_6;
   D_12DE = local_4;
   D_12E0 = (*(code *)param_5)(uVar4);
   *param_1 = D_12DC;
   param_1[1] = D_12DE;
   param_1[2] = D_12E0;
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
/* ==== E527C E38E:199C F_E527C (no caller found) */
void near F_E527C(undefined4 param_1,int param_2)
 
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
/* ==== E53CA E38E:1AEA F_E53CA */
int near F_E53CA(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 scan_auto_DC();
 local_4 = param_1;
 F_E3BF2(param_1);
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
  F_E3BF2(local_4);
  average_level((uint *)&D_12E2,0x40,param_4,(undefined *)0x586);
  iVar1 = get_brightness();
  D_12E6 = iVar1 - param_3;
  if ((D_12E4 == 0) && (D_12E2 < param_4)) {
   D_12E2 = 0;
   D_12E4 = 0; }
  else {
   F_FB050(); }
  iVar1 = get_curve_pass();
  uVar2 = D_12E4;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x1bb6) = D_12E2;
   *(uint *)(local_6 * 4 + 0x1bb8) = uVar2; }
  else {
   iVar1 = get_curve_pass();
   uVar2 = D_12E4;
   if (iVar1 == 1) {
    *(uint *)((undefined *)&D_27B6 + local_6 * 4) = D_12E2;
    *(uint *)((undefined *)&D_27B8 + local_6 * 4) = uVar2; }
   else {
    iVar1 = get_curve_pass();
    uVar2 = D_12E4;
    if (iVar1 == 2) {
     *(uint *)((undefined *)&D_2BB6 + local_6 * 4) = D_12E2;
     *(uint *)((undefined *)&D_2BB8 + local_6 * 4) = uVar2; } } }
  local_6 = local_6 + 1; } while ((D_0052 < D_12E4) ||
     ((D_12E4 == D_0052 && (target_average < D_12E2))));
 F_E3BF2(D_12E6);
 uVar2 = D_12E6;
LAB_e000_5528:
 keep_result(uVar2,0,D_12E2,D_12E4);
 return local_6;
/* ==== E553A E38E:1C5A bisect_brightness_BEI */
undefined2 near bisect_brightness_BEI(uint param_1,int param_2,uint param_3)
 
 local_10 = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 F_E3BF2(param_1 + local_6 >> 1);
 delay_1000(2);
 while ((local_4 <= local_6 && (local_10 < 0x14))) {
  uVar1 = local_4 + local_6 >> 1;
  F_E3BF2(uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&D_12E8,0x40,param_3,(undefined *)0x586);
  if ((D_12EA == 0) && (D_12E8 < param_3)) {
   D_12E8 = param_3;
   D_12EA = 0; }
  iVar2 = get_curve_pass();
  if (iVar2 == 0) {
   uVar4 = D_12EA;
   uVar3 = F_FAF4F(param_3,0);
   *(uint *)(local_10 * 4 + 0x1bb6) = uVar3;
   *(uint *)(local_10 * 4 + 0x1bb8) = uVar4; }
  else {
   iVar2 = get_curve_pass();
   if (iVar2 == 1) {
    uVar4 = D_12EA;
    uVar3 = F_FAF4F(param_3,0);
    *(uint *)((undefined *)&D_27B6 + local_10 * 4) = uVar3;
    *(uint *)((undefined *)&D_27B8 + local_10 * 4) = uVar4; }
   else {
    iVar2 = get_curve_pass();
    if (iVar2 == 2) {
     uVar4 = D_12EA;
     uVar3 = F_FAF4F(param_3,0);
     *(uint *)((undefined *)&D_2BB6 + local_10 * 4) = uVar3;
     *(uint *)((undefined *)&D_2BB8 + local_10 * 4) = uVar4; } } }
  local_10 = local_10 + 1;
  uVar4 = D_12EA;
  uVar3 = F_FAF4F(param_3,0);
  if ((D_0052 < uVar4) || ((uVar4 == D_0052 && (target_average <= uVar3)))) {
   uVar4 = D_12EA;
   uVar3 = F_FAF4F(param_3,0);
   if ((uVar4 < D_0052) || ((uVar4 == D_0052 && (uVar3 <= target_average))))
   goto LAB_e000_573e;
   local_4 = uVar1 + 1;
   uVar1 = D_12EA;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0052) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_12EA;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0052 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 3)) goto LAB_e000_573e; }
 if (0x13 < local_10) {
  return C11((char)(local_4 >> 8),0xff); }
LAB_e000_573e:
 uVar1 = D_12EA;
 uVar4 = F_FAF4F(param_3,0);
 keep_result(D_12EC,0,uVar4,uVar1);
 return C11(xo_AH,(u8)local_10);
/* ==== E576C E38E:1E8C F_E576C */
int near F_E576C(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 scan_auto_AC();
 F_E3CE6(5);
 D_018C = param_1;
 local_4 = param_1;
 set_gain(param_1);
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_018C = D_018C + param_3;
  if (param_2 < local_4) break;
  set_gain(local_4);
  mean_peak_to_peak((uint *)&D_12EE,0x40,param_4,0x20,(undefined *)0x4fe);
  iVar1 = get_contrast();
  D_12F2 = iVar1 - param_3;
  if ((D_12F0 == 0) && (D_12EE < param_4 >> 5)) {
   D_12EE = 0;
   D_12F0 = 0; }
  else {
   F_FB050(); }
  iVar1 = get_curve_pass();
  uVar2 = D_12F0;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = D_12EE;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar2; }
  else {
   *(uint *)((undefined *)&D_23B6 + local_6 * 4) = D_12EE;
   *(uint *)((undefined *)&D_23B8 + local_6 * 4) = uVar2; }
  local_6 = local_6 + 1;
  if ((D_004E <= D_12F0) &&
   ((D_12F0 != D_004E || (target_peak_to_peak <= D_12EE)))) {
   set_gain(D_12F2);
   uVar2 = D_12F2;
LAB_e000_58cc:
   keep_result(uVar2,0,D_12EE,D_12F0);
   D_018C = D_018C - param_3;
   return local_6; } }
 local_6 = -1;
 set_gain(local_4 - param_3);
 uVar2 = local_4 - param_3;
 goto LAB_e000_58cc;
/* ==== E58E5 E38E:2005 F_E58E5 */
int near F_E58E5(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 bVar1 = false;
 F_E3CE6(1);
 local_4 = param_1;
 D_018C = param_1 + 0xc00;
 set_gain(param_1);
 delay_1000(2);
 do {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_018C = D_018C + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   set_gain(local_4 - param_3);
   uVar3 = local_4 - param_3;
   goto LAB_e000_5a68; }
  if ((0x7ff < local_4) && (!bVar1)) {
   F_E3CE6(3);
   bVar1 = true; }
  set_gain(local_4);
  mean_peak_to_peak((uint *)&D_12F4,0x40,param_4,0x20,(undefined *)0x4fe);
  iVar2 = get_contrast();
  D_12F8 = iVar2 - param_3;
  if ((D_12F6 == 0) && (D_12F4 < param_4 >> 5)) {
   D_12F4 = 0;
   D_12F6 = 0; }
  else {
   F_FB050(); }
  iVar2 = get_curve_pass();
  uVar3 = D_12F6;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = D_12F4;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar3; }
  else {
   *(uint *)((undefined *)&D_23B6 + local_6 * 4) = D_12F4;
   *(uint *)((undefined *)&D_23B8 + local_6 * 4) = uVar3; }
  local_6 = local_6 + 1; } while ((D_12F6 < D_004E) ||
     ((D_12F6 == D_004E && (D_12F4 < target_peak_to_peak))));
 set_gain(D_12F8);
 uVar3 = D_12F8;
LAB_e000_5a68:
 keep_result(uVar3,0,D_12F4,D_12F6);
 D_018C = D_018C - param_3;
 return local_6;
/* ==== E5A81 E38E:21A1 F_E5A81 */
int near F_E5A81(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 scan_auto_AC();
 F_E3CE6(5);
 D_018C = param_1;
 local_4 = param_1;
 set_gain(param_1);
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_018C = D_018C + param_3;
  if (param_2 < local_4) break;
  set_gain(local_4);
  mean_peak_to_peak((uint *)&D_12FA,0x40,param_4,0x40,(undefined *)0x4fe);
  iVar1 = get_contrast();
  D_12FE = iVar1 - param_3;
  if ((D_12FC == 0) && (D_12FA < param_4 >> 6)) {
   D_12FA = 0;
   D_12FC = 0; }
  else {
   F_FB050(); }
  iVar1 = get_curve_pass();
  uVar2 = D_12FC;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = D_12FA;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar2; }
  else {
   *(uint *)((undefined *)&D_23B6 + local_6 * 4) = D_12FA;
   *(uint *)((undefined *)&D_23B8 + local_6 * 4) = uVar2; }
  local_6 = local_6 + 1;
  if ((D_004E <= D_12FC) &&
   ((D_12FC != D_004E || (target_peak_to_peak <= D_12FA)))) {
   set_gain(D_12FE);
   uVar2 = D_12FE;
LAB_e000_5be1:
   keep_result(uVar2,0,D_12FA,D_12FC);
   D_018C = D_018C - param_3;
   return local_6; } }
 local_6 = -1;
 set_gain(local_4 - param_3);
 uVar2 = local_4 - param_3;
 goto LAB_e000_5be1;
/* ==== E5BFA E38E:231A F_E5BFA */
int near F_E5BFA(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 bVar1 = false;
 F_E3CE6(1);
 local_4 = param_1;
 D_018C = param_1 + 0xc00;
 set_gain(param_1);
 delay_1000(2);
 do {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_018C = D_018C + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   set_gain(local_4 - param_3);
   uVar3 = local_4 - param_3;
   goto LAB_e000_5d7d; }
  if ((0x7ff < local_4) && (!bVar1)) {
   F_E3CE6(3);
   bVar1 = true; }
  set_gain(local_4);
  mean_peak_to_peak((uint *)&D_1300,0x40,param_4,0x40,(undefined *)0x4fe);
  iVar2 = get_contrast();
  D_1304 = iVar2 - param_3;
  if ((D_1302 == 0) && (D_1300 < param_4 >> 6)) {
   D_1300 = 0;
   D_1302 = 0; }
  else {
   F_FB050(); }
  iVar2 = get_curve_pass();
  uVar3 = D_1302;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = D_1300;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar3; }
  else {
   *(uint *)((undefined *)&D_23B6 + local_6 * 4) = D_1300;
   *(uint *)((undefined *)&D_23B8 + local_6 * 4) = uVar3; }
  local_6 = local_6 + 1; } while ((D_1302 < D_004E) ||
     ((D_1302 == D_004E && (D_1300 < target_peak_to_peak))));
 set_gain(D_1304);
 uVar3 = D_1304;
LAB_e000_5d7d:
 keep_result(uVar3,0,D_1300,D_1302);
 D_018C = D_018C - param_3;
 return local_6;
/* ==== E5D96 E38E:24B6 F_E5D96 (no caller found) */
undefined2 F_E5D96(void)
 return D_018C;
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
  average_level((uint *)&D_1306,0x40,param_4,(undefined *)0x4fe);
  if ((D_1308 == 0) && (D_1306 < param_4)) {
   D_1306 = 0;
   D_1308 = 0; }
  else {
   F_FB050(); }
  iVar1 = get_contrast();
  D_130A = iVar1 - param_3; } while ((D_0052 < D_1308) ||
     ((D_1308 == D_0052 && (target_average < D_1306))));
 local_4 = D_130A;
LAB_e000_5e76:
 set_contrast_PMT(local_4);
 return local_6;
/* ==== E5E86 E38E:25A6 F_E5E86 (no caller found) */
undefined2 near F_E5E86(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 local_4 = param_1;
 local_6 = param_2 - 1;
 set_contrast_PMT(param_1 + local_6 >> 1);
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_c)) {
   if (local_c < 0x14) {
    uVar1 = D_130E;
    uVar4 = F_FAF4F(param_3,0);
    keep_result(D_1310,0,uVar4,uVar1);
    return C11(xo_AH,(u8)local_c); }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  set_contrast_PMT(uVar1);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&D_130C,0x40,param_3,(undefined *)0x4fe);
  if ((D_130E == 0) && (D_130C < param_3)) {
   D_130C = param_3;
   D_130E = 0; }
  uVar4 = D_130E;
  uVar3 = F_FAF4F(param_3,0);
  if ((D_0052 < uVar4) || ((uVar4 == D_0052 && (target_average <= uVar3)))) {
   uVar4 = D_130E;
   uVar3 = F_FAF4F(param_3,0);
   if (uVar4 < D_0052) {
    return 1; }
   if ((uVar4 == D_0052) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = D_130E;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0052) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_130E;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0052 - uVar1) - (uint)(target_average < uVar3); }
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
  average_level((uint *)&D_1312,0x40,param_4,(undefined *)0x586);
  iVar1 = get_brightness();
  D_1316 = iVar1 - param_3;
  if ((D_1314 == 0) && (D_1312 < param_4)) {
   D_1312 = 0;
   D_1314 = 0; }
  else {
   F_FB050(); }
  iVar1 = get_curve_pass();
  uVar2 = D_1314;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x1bb6) = D_1312;
   *(uint *)(local_6 * 4 + 0x1bb8) = uVar2; }
  else {
   iVar1 = get_curve_pass();
   uVar2 = D_1314;
   if (iVar1 == 1) {
    *(uint *)((undefined *)&D_27B6 + local_6 * 4) = D_1312;
    *(uint *)((undefined *)&D_27B8 + local_6 * 4) = uVar2; }
   else {
    iVar1 = get_curve_pass();
    uVar2 = D_1314;
    if (iVar1 == 2) {
     *(uint *)((undefined *)&D_2BB6 + local_6 * 4) = D_1312;
     *(uint *)((undefined *)&D_2BB8 + local_6 * 4) = uVar2; } } }
  local_6 = local_6 + 1; } while ((D_0052 < D_1314) ||
     ((D_1314 == D_0052 && (target_average < D_1312))));
 set_brightness(D_1316);
 uVar2 = D_1316;
LAB_e000_619e:
 keep_result(uVar2,0,D_1312,D_1314);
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
  average_level((uint *)&D_1318,0x40,param_3,(undefined *)0x586);
  if ((D_131A == 0) && (D_1318 < param_3)) {
   D_1318 = param_3;
   D_131A = 0; }
  iVar2 = get_curve_pass();
  if (iVar2 == 0) {
   uVar4 = D_131A;
   uVar3 = F_FAF4F(param_3,0);
   *(uint *)(local_10 * 4 + 0x1bb6) = uVar3;
   *(uint *)(local_10 * 4 + 0x1bb8) = uVar4; }
  else {
   iVar2 = get_curve_pass();
   if (iVar2 == 1) {
    uVar4 = D_131A;
    uVar3 = F_FAF4F(param_3,0);
    *(uint *)((undefined *)&D_27B6 + local_10 * 4) = uVar3;
    *(uint *)((undefined *)&D_27B8 + local_10 * 4) = uVar4; }
   else {
    iVar2 = get_curve_pass();
    if (iVar2 == 2) {
     uVar4 = D_131A;
     uVar3 = F_FAF4F(param_3,0);
     *(uint *)((undefined *)&D_2BB6 + local_10 * 4) = uVar3;
     *(uint *)((undefined *)&D_2BB8 + local_10 * 4) = uVar4; } } }
  local_10 = local_10 + 1;
  uVar4 = D_131A;
  uVar3 = F_FAF4F(param_3,0);
  if ((D_0052 < uVar4) || ((uVar4 == D_0052 && (target_average <= uVar3)))) {
   uVar4 = D_131A;
   uVar3 = F_FAF4F(param_3,0);
   if ((uVar4 < D_0052) || ((uVar4 == D_0052 && (uVar3 <= target_average))))
   goto LAB_e000_63b1;
   local_4 = uVar1 + 1;
   uVar1 = D_131A;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0052) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_131A;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0052 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 3)) goto LAB_e000_63b1; }
 if (0x13 < local_10) {
  return 0xffff; }
LAB_e000_63b1:
 uVar1 = D_131A;
 uVar4 = F_FAF4F(param_3,0);
 keep_result(D_131C,0,uVar4,uVar1);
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
   D_004E = D_004E << 1 | (uint)bVar3;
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
  mean_peak_to_peak((uint *)&D_131E,0x40,param_4,0x20,(undefined *)0x4fe);
  iVar2 = get_contrast();
  D_1322 = iVar2 - param_3;
  if ((D_1320 == 0) && (D_131E < local_8)) {
   D_131E = 1;
   D_1320 = 0; }
  else {
   F_FB050(); }
  iVar2 = get_curve_pass();
  uVar1 = D_1320;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = D_131E;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar1; }
  else {
   *(uint *)((undefined *)&D_23B6 + local_6 * 4) = D_131E;
   *(uint *)((undefined *)&D_23B8 + local_6 * 4) = uVar1; }
  local_6 = local_6 + 1;
  if ((D_004E <= D_1320) &&
   ((D_1320 != D_004E || (target_peak_to_peak <= D_131E)))) {
   set_contrast_PMT(D_1322);
   uVar1 = D_1322;
LAB_e000_6560:
   keep_result(uVar1,0,D_131E,D_1320);
   uVar1 = get_signal();
   if ((uVar1 == 0xc) || (uVar1 = get_signal(), uVar1 == 0x17)) {
    iVar2 = 4;
    do {
     uVar1 = D_004E & 1;
     D_004E = D_004E >> 1;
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
  mean_peak_to_peak((uint *)&D_1324,0x40,param_4,0x40,(undefined *)0x4fe);
  iVar1 = get_contrast();
  D_1328 = iVar1 - param_3;
  if ((D_1326 == 0) && (D_1324 <= param_4 >> 6)) {
   D_1324 = 1;
   D_1326 = 0; }
  else {
   F_FB050(); }
  iVar1 = get_curve_pass();
  uVar2 = D_1326;
  if (iVar1 == 0) {
   *(uint *)(local_8 * 4 + 0x13b6) = D_1324;
   *(uint *)(local_8 * 4 + 0x13b8) = uVar2; }
  else {
   *(uint *)((undefined *)&D_23B6 + local_8 * 4) = D_1324;
   *(uint *)((undefined *)&D_23B8 + local_8 * 4) = uVar2; }
  local_8 = local_8 + 1;
  if ((D_004E <= D_1326) &&
   ((D_1326 != D_004E || (target_peak_to_peak <= D_1324)))) {
   set_contrast_PMT(D_1328);
   uVar2 = D_1328;
LAB_e000_66ec:
   keep_result(uVar2,0,D_1324,D_1326);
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
  local_4 = F_E53CA(0x200,0xe00,0x10,0x200); }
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
 local_6 = F_E576C(0x100,0xe00,0x40,0x200);
 if (local_6 == 0xffff) {
  local_6 = F_E58E5(0x200,0xf80,0x40,0x200);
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
   F_E3CE6(5);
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
 iVar1 = F_E5A81(0x100,0xe00,0x40,0x200);
 if (iVar1 != -1) {
  local_7 = 1;
  goto LAB_e000_69a8; }
 local_6 = F_E5BFA(0x200,0xf80,0x40,0x200);
 if (local_6 == 0xffff) {
  local_7 = 0;
  local_a = 0xe00;
  local_c = 0x1d80;
LAB_e000_6955:
  local_6 = (uint)(local_c - local_a) / 0x40; }
 else {
  if (local_6 == 1) {
   F_E3CE6(5);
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
 uVar2 = F_E3902(uVar1,0x100);
 uVar1 = F_E38E0(uVar1,0x100);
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
 uVar2 = F_E3902(uVar1,0x100);
 uVar1 = F_E38E0(uVar1,0x100);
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
/* ==== E6C6F E38E:338F F_E6C6F (no caller found) */
void F_E6C6F(void)
 
 scan_auto_DC();
 delay_1000(1);
 set_sample_clock(0,0x28);
 set_scan_pattern(0);
 local_a = step_brightness(0,0x800,0x20,0x100);
 if (local_a == -1) {
  local_a = 0x40; }
 keep_contrast_curve(0,0x800,0x20,local_a,1);
 return;
/* ==== E6CEF E38E:340F F_E6CEF (no caller found) */
void F_E6CEF(void)
 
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
 uVar2 = F_E3902(uVar1,0x100);
 uVar1 = F_E38E0(uVar1,0x100);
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
/* ==== E6E31 E38E:3551 F_E6E31 (no caller found) */
void F_E6E31(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0);
 uVar1 = get_brightness();
 uVar2 = F_E3902(uVar1,0x80);
 uVar1 = F_E38E0(uVar1,0x100);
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
 uVar2 = F_E3902(uVar1,0x100);
 local_c = F_E38E0(uVar1,0x100);
 if (0xf00 < local_c) {
  local_c = 0xf00; }
 uVar1 = step_contrast_to_peak(uVar2,local_c,8,0x200);
 if (uVar1 == 0xffff) {
  uVar3 = (local_c - uVar2) / 8; }
 else {
  uVar3 = uVar1; }
 keep_contrast_curve(uVar2,local_c,8,uVar3,2);
 return uVar1;
/* ==== E70E7 E38E:3807 F_E70E7 (no caller found) */
void F_E70E7(undefined1 param_1)
 D_018E = param_1;
 return;
/* ==== E70F9 E38E:3819 F_E70F9 (no caller found) */
void F_E70F9(void)
 D_018E = 0;
 return;
/* ==== E710A E38E:382A F_E710A (no caller found) */
undefined1 F_E710A(void)
 return D_018E;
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
 average_level((uint *)&D_132A,0x40,0x200,(undefined *)0x586);
 if ((D_132C == 0) && (D_132A < 0x200)) {
  D_132A = 0;
  D_132C = 0; }
 else {
  iVar1 = 9;
  do {
   uVar2 = D_132C & 1;
   D_132C = D_132C >> 1;
   D_132A = (uint)(CONCAT12(uVar2 != 0,D_132A) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_1000(1);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 mean_peak_to_peak((uint *)&D_1330,0x40,0x200,0x20,(undefined *)0x4fe);
 if ((D_1332 == 0) && (D_1330 < 0x10)) {
  D_1330 = 0;
  D_1332 = 0; }
 else {
  iVar1 = 4;
  do {
   uVar2 = D_1332 & 1;
   D_1332 = D_1332 >> 1;
   D_1330 = (uint)(CONCAT12(uVar2 != 0,D_1330) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 if ((D_0052 < D_132C) ||
  ((D_0052 == D_132C && (target_average <= D_132A)))) {
  uVar2 = D_132A - target_average;
  iVar1 = (D_132C - D_0052) - (uint)(D_132A < target_average); }
 else {
  uVar2 = target_average - D_132A;
  iVar1 = (D_0052 - D_132C) - (uint)(target_average < D_132A); }
 if ((D_004E < D_1332) ||
  ((D_004E == D_1332 && (target_peak_to_peak <= D_1330)))) {
  uVar3 = D_1330 - target_peak_to_peak;
  iVar4 = (D_1332 - D_004E) - (uint)(D_1330 < target_peak_to_peak); }
 else {
  uVar3 = target_peak_to_peak - D_1330;
  iVar4 = (D_004E - D_1332) - (uint)(target_peak_to_peak < D_1330); }
 if ((((iVar1 == 0) && (uVar2 < 0xb)) && (iVar4 == 0)) && (uVar3 < 8)) {
  return 1; }
 return 0;
/* ==== E72E1 E38E:3A01 acb_mode2 */
void acb_mode2(void)
 set_contrast_method(1);
 set_curve_pass(0);
 F_E3BF2(0x800);
 gain_search_all();
 brightness_search_BEI();
 F_E3DFA();
 send_contrast_brightness();
 F_E4F16();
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
  while ((local_4 != 0 && (D_1376 >> 8 != 0x62))) {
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
/* ==== E7596 E752:0076 F_E7596 (no caller found) */
void near F_E7596(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3),in_stack_0000ffec);
 F_FABDA(in_stack_0000ffec,in_stack_0000ffee);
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
/* ==== E7700 E752:01E0 F_E7700 (no caller found) */
int __cdecl16near
F_E7700(uint param_1,uint param_2,uint param_3,uint param_4,int param_5,int param_6)
 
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
/* ==== E77FA E752:02DA F_E77FA */
uint F_E77FA(uint param_1)
 if ((0xfff < param_1) || (param_1 < 0x40)) {
  param_1 = 0x800; }
 return param_1;
/* ==== E781C E752:02FC stig_grid */
int near stig_grid(void)
 
 set_stig_X(D_3B46);
 set_stig_Y(D_3B48);
 delay_1000(1);
 local_4 = 0;
 for (local_6 = D_3B46; local_6 <= D_3B4A; local_6 = local_6 + D_3B50) {
  set_stig_X(local_6);
  for (local_8 = D_3B48; local_8 <= D_3B4C; local_8 = local_8 + D_3B50) {
   set_stig_Y(local_8);
   delay_10(8);
   start_sampling();
   do {
    iVar1 = sampling_done(); } while (iVar1 == 0);
   clear_sampling_done();
   iVar1 = sharpness(D_3B4E);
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
 local_8 = F_E77FA(local_6);
 local_a = F_E77FA(local_4);
 D_3B46 = local_8 - 0xa0;
 D_3B48 = local_a - 0xa0;
 D_3B4A = local_8 + 0xa0;
 D_3B4C = local_a + 0xa0;
 D_3B4E = 0x400;
 D_3B50 = 0x40;
 iVar1 = stig_grid();
 pick_best_stig(local_14,0x40,iVar1);
 local_c = (uint)(D_3B4A - D_3B46) / D_3B50 + 1;
 local_c = local_c * local_c;
 keep_stig_curve(D_3B46,D_3B4A,D_3B50,local_c,0);
 return;
/* ==== E79DE E752:04BE F_E79DE (no caller found) */
void F_E79DE(undefined1 param_1)
 D_0192 = param_1;
 return;
/* ==== E79F0 E752:04D0 F_E79F0 (no caller found) */
void F_E79F0(void)
 D_0192 = 0;
 return;
/* ==== E7A02 E752:04E2 F_E7A02 (no caller found) */
undefined1 F_E7A02(void)
 return D_0192;
/* ==== E7A12 E752:04F2 F_E7A12 */
void F_E7A12(void)
 set_stig_method(0);
 auto_stig_grid();
 send_stigmators();
 return;
/* ==== E7A30 E752:0510 F_E7A30 */
void F_E7A30(void)
 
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
   F_E7A30();
   return;
  case 0xe7ae8:
   F_E7A12(); } }
 return;
/* ==== E7AF2 E7AF:0002 set_filament_and_wait */
uint set_filament_and_wait(undefined2 param_1)
 
 local_4 = 0xff;
 while (local_4 != 0) {
  cVar1 = send_1_word((u8)param_1);
  local_4 = (uint)cVar1; }
 local_6 = 0;
 D_3B70 = 0;
 while( true ) {
  if (D_3B70 == 0x8100) {
   return local_4; }
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
  local_4 = D_3B70;
  if (D_3B70 == stop_word) break;
  if (200 < local_6) {
   return D_3B70; }
  D_3B70 = D_3B70 & 0xff00;
  local_6 = local_6 + 1; }
 return D_3B70;
/* ==== E7B6E E7AF:007E measure_average */
void measure_average(undefined2 *param_1,undefined2 param_2)
 
 scan_auto_DC();
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 average_level((uint *)&D_3B52,0x40,0xff,(undefined *)(u16 *)&D_00E4);
 *param_1 = D_3B52;
 param_1[1] = D_3B54;
 param_1[2] = D_3B56;
 return;
/* ==== E7BD4 E7AF:00E4 F_E7BD4 (no caller found) */
undefined2 F_E7BD4(void)
 
 return local_4;
/* ==== E7BF0 E7AF:0100 find_filament_saturation */
void find_filament_saturation(void)
 
 D_3B52 = 0;
 D_3B54 = 0;
 D_3B58 = 0;
 D_3B5A = 0;
 D_3B98 = 0x1c8;
 D_3B9A = 0;
 iVar7 = 0x2f;
 while ((iVar7 != 0 && (D_3B9A = set_filament_and_wait(D_3B98), D_3B9A != stop_word))) {
  delay_100(3);
  measure_average((u16 *)&D_3B52,0x40);
  uVar4 = D_3B54;
  ((u16 *)&D_3B9C)[iVar7 * 2] = D_3B52;
  ((u16 *)&D_3B9E)[iVar7 * 2] = uVar4;
  delay_100(2);
  measure_average((u16 *)&D_3B52,0x40);
  D_3B9C = D_3B52;
  D_3B9E = D_3B54;
  uVar4 = ((u16 *)&D_3B9E)[iVar7 * 2] + D_3B54 +
      (uint)CARRY2(((u16 *)&D_3B9C)[iVar7 * 2],D_3B52);
  ((u16 *)&D_3B9C)[iVar7 * 2] =
    (int)(CONCAT12((uVar4 & 1) != 0,((u16 *)&D_3B9C)[iVar7 * 2] + D_3B52)
       >> 1);
  ((u16 *)&D_3B9E)[iVar7 * 2] = uVar4 >> 1;
  get_message((uint *)&D_3B70,0x40);
  D_3B98 = D_3B98 + -2;
  iVar7 = iVar7 + -1; }
 if (D_3B9A != stop_word) {
  for (iVar7 = 0x2e; iVar7 != 1; iVar7 = iVar7 + -1) {
   uVar3 = ((u16 *)&D_3B9A)[iVar7 * 2] + ((u16 *)&D_3BA2)[iVar7 * 2]
       + (uint)CARRY2(((u16 *)&D_3B98)[iVar7 * 2],
              ((u16 *)&D_3BA0)[iVar7 * 2]);
   uVar4 = (uint)(CONCAT12((uVar3 & 1) != 0,
               ((u16 *)&D_3B98)[iVar7 * 2] +
               ((u16 *)&D_3BA0)[iVar7 * 2]) >> 1);
   uVar3 = (uVar3 >> 1) + ((u16 *)&D_3B9E)[iVar7 * 2] +
       (uint)CARRY2(uVar4,((u16 *)&D_3B9C)[iVar7 * 2]);
   *(u16 *)(iVar7 * 4 + 0x3ddc) =
     (int)(CONCAT12((uVar3 & 1) != 0,uVar4 + ((u16 *)&D_3B9C)[iVar7 * 2]) >> 1);
   *(uint *)(iVar7 * 4 + 0x3dde) = uVar3 >> 1; }
  uVar4 = D_3BA2 + D_3BA6 + (uint)CARRY2(D_3BA0,D_3BA4);
  D_3DE2 = uVar4 >> 1;
  D_3DE0 = (u16)(CONCAT12((uVar4 & 1) != 0,D_3BA0 + D_3BA4) >> 1);
  uVar4 = D_3C5A + D_3C56 + (uint)CARRY2(D_3C58,D_3C54);
  D_3E9A = uVar4 >> 1;
  D_3E98 = (u16)(CONCAT12((uVar4 & 1) != 0,D_3C58 + D_3C54) >> 1);
  COPYWORDS(0x2f);
  D_3B52 = 0xffff;
  D_3B54 = 0x7fff;
  COPYWORDS(0x2d);
   else {
    uVar4 = *(uint *)(iVar7 * 4 + 0x3ddc);
    iVar2 = uVar4 - D_3E90;
    iVar5 = (*(int *)(iVar7 * 4 + 0x3dde) - D_3E92) - (uint)(uVar4 < D_3E90); }
   ((u16 *)&D_3D1C)[iVar7 * 2] = iVar2;
   ((u16 *)&D_3D1E)[iVar7 * 2] = iVar5;
   uVar4 = *(uint *)(iVar7 * 4 + 0x3dde);
   if ((D_3B5A <= uVar4) &&
    ((uVar4 != D_3B5A || (D_3B58 < *(uint *)(iVar7 * 4 + 0x3ddc))))) {
    D_3B58 = *(uint *)(iVar7 * 4 + 0x3ddc);
    D_3B5A = *(uint *)(iVar7 * 4 + 0x3dde); }
   uVar4 = *(uint *)(iVar7 * 4 + 0x3dde);
   if ((uVar4 <= D_3B54) &&
    ((uVar4 != D_3B54 || (*(uint *)(iVar7 * 4 + 0x3ddc) < D_3B52)))) {
    D_3B52 = *(uint *)(iVar7 * 4 + 0x3ddc);
    D_3B54 = *(uint *)(iVar7 * 4 + 0x3dde); } }
  D_3B5E = D_3B58 - D_3B52;
  D_3B60 = (D_3B5A - D_3B54) - (uint)(D_3B58 < D_3B52);
  F_FAB1F();
  F_FAADE();
  F_FAB1F();
  F_FA916();
  uVar6 = F_FA9F6();
  D_3B60 = (uint)(uVar6 >> 0x10);
  D_3B5E = (uint)uVar6;
  COPYWORDS(0x2d);
  D_3B98 = D_3B98 + iVar7 * 2;
  set_filament_and_wait(D_3B98);
  wait_load_current(); }
 return;
/* ==== E7F3C E7AF:044C F_E7F3C (no caller found) */
void F_E7F3C(void)
 
 D_3B52 = 0;
 D_3B54 = 0;
 D_3B58 = 0;
 D_3B5A = 0;
 D_3B98 = 0x1c8;
 D_3B9A = 0;
 local_4 = 0x2f;
 while ((local_4 != 0 && (D_3B9A = set_filament_and_wait(D_3B98), D_3B9A != stop_word)))
 {
  delay_100(8);
  measure_average((u16 *)&D_3B52,0x40);
  uVar3 = D_3B54;
  ((u16 *)&D_3B9C)[local_4 * 2] = D_3B52;
  ((u16 *)&D_3B9E)[local_4 * 2] = uVar3;
  delay_100(4);
  measure_average((u16 *)&D_3B52,0x40);
  D_3B9C = D_3B52;
  D_3B9E = D_3B54;
  uVar3 = ((u16 *)&D_3B9E)[local_4 * 2] + D_3B54 +
      (uint)CARRY2(((u16 *)&D_3B9C)[local_4 * 2],D_3B52);
  ((u16 *)&D_3B9C)[local_4 * 2] =
    (int)(CONCAT12((uVar3 & 1) != 0,((u16 *)&D_3B9C)[local_4 * 2] + D_3B52
           ) >> 1);
  ((u16 *)&D_3B9E)[local_4 * 2] = uVar3 >> 1;
  get_message((uint *)&D_3B70,0x40);
  D_3B98 = D_3B98 + -2;
  local_4 = local_4 + -1; }
 if (D_3B9A != stop_word) {
  for (local_4 = 0x2e; local_4 != 1; local_4 = local_4 + -1) {
   uVar2 = ((u16 *)&D_3B9A)[local_4 * 2] +
       ((u16 *)&D_3BA2)[local_4 * 2] +
       (uint)CARRY2(((u16 *)&D_3B98)[local_4 * 2],
             ((u16 *)&D_3BA0)[local_4 * 2]);
   uVar3 = (uint)(CONCAT12((uVar2 & 1) != 0,
               ((u16 *)&D_3B98)[local_4 * 2] +
               ((u16 *)&D_3BA0)[local_4 * 2]) >> 1);
   uVar2 = (uVar2 >> 1) + ((u16 *)&D_3B9E)[local_4 * 2] +
       (uint)CARRY2(uVar3,((u16 *)&D_3B9C)[local_4 * 2]);
   *(u16 *)(local_4 * 4 + 0x3ddc) =
     (int)(CONCAT12((uVar2 & 1) != 0,uVar3 + ((u16 *)&D_3B9C)[local_4 * 2]) >> 1
        );
   *(uint *)(local_4 * 4 + 0x3dde) = uVar2 >> 1; }
  uVar3 = D_3BA2 + D_3BA6 + (uint)CARRY2(D_3BA0,D_3BA4);
  D_3DE2 = uVar3 >> 1;
  D_3DE0 = (u16)(CONCAT12((uVar3 & 1) != 0,D_3BA0 + D_3BA4) >> 1);
  uVar3 = D_3C5A + D_3C56 + (uint)CARRY2(D_3C58,D_3C54);
  D_3E9A = uVar3 >> 1;
  D_3E98 = (uint)(CONCAT12((uVar3 & 1) != 0,D_3C58 + D_3C54) >> 1);
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   *(uint *)(local_4 * 4 + 0x3ddc) = *(uint *)(local_4 * 4 + 0x3ddc) & 0xff00;
   *(u16 *)(local_4 * 4 + 0x3dde) = 0; }
  D_3B52 = 0xffff;
  D_3B54 = 0x7fff;
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
   if ((uVar3 < D_3E9A) ||
    ((uVar3 == D_3E9A && (*(uint *)(local_4 * 4 + 0x3ddc) <= D_3E98)))) {
    puVar1 = (uint *)(local_4 * 4 + 0x3ddc);
    D_3B5E = D_3E98 - *puVar1;
    iVar4 = (D_3E9A - *(int *)(local_4 * 4 + 0x3dde)) - (uint)(D_3E98 < *puVar1); }
   else {
    uVar3 = *(uint *)(local_4 * 4 + 0x3ddc);
    D_3B5E = uVar3 - D_3E98;
    iVar4 = (*(int *)(local_4 * 4 + 0x3dde) - D_3E9A) - (uint)(uVar3 < D_3E98); }
   D_3B60 = iVar4;
   ((u16 *)&D_3D1C)[local_4 * 2] = D_3B5E;
   ((u16 *)&D_3D1E)[local_4 * 2] = iVar4;
   uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
   if ((D_3B5A <= uVar3) &&
    ((uVar3 != D_3B5A || (D_3B58 < *(uint *)(local_4 * 4 + 0x3ddc))))) {
    D_3B58 = *(uint *)(local_4 * 4 + 0x3ddc);
    D_3B5A = *(uint *)(local_4 * 4 + 0x3dde); }
   uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
   if ((uVar3 <= D_3B54) &&
    ((uVar3 != D_3B54 || (*(uint *)(local_4 * 4 + 0x3ddc) < D_3B52)))) {
    D_3B52 = *(uint *)(local_4 * 4 + 0x3ddc);
    D_3B54 = *(uint *)(local_4 * 4 + 0x3dde); } }
  for (local_4 = 0x2d; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
   if (((uint)((u16 *)&D_3DE2)[local_4 * 2] <= uVar3) &&
    ((((u16 *)&D_3DE2)[local_4 * 2] != uVar3 ||
     ((uint)((u16 *)&D_3DE0)[local_4 * 2] < *(uint *)(local_4 * 4 + 0x3ddc))))) {
    uVar3 = *(uint *)(local_4 * 4 + 0x3dde);
    if ((uVar3 <= (uint)((u16 *)&D_3DDA)[local_4 * 2]) &&
     ((uVar3 != ((u16 *)&D_3DDA)[local_4 * 2] ||
      (*(uint *)(local_4 * 4 + 0x3ddc) < (uint)((u16 *)&D_3DD8)[local_4 * 2]))))
    break; } }
  D_3D1C = 0;
  D_3D1E = 0;
  for (local_a = 0x2f; local_a != local_4; local_a = local_a + -1) {
   bVar5 = CARRY2(D_3D1C,((u16 *)&D_3D1C)[local_a * 2]);
   D_3D1C = D_3D1C + ((u16 *)&D_3D1C)[local_a * 2];
   D_3D1E = D_3D1E + ((u16 *)&D_3D1E)[local_a * 2] + (uint)bVar5; }
  F_FB050();
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = D_3D1E << 1 | (uint)((int)D_3D1C < 0);
   if ((uVar3 <= (uint)((u16 *)&D_3D1E)[local_4 * 2]) &&
    ((uVar3 != ((u16 *)&D_3D1E)[local_4 * 2] ||
     (D_3D1C << 1 < (uint)((u16 *)&D_3D1C)[local_4 * 2])))) break; }
  D_3B98 = D_3B98 + local_4 * 2;
  set_filament_and_wait(D_3B98);
  wait_load_current(); }
 return;
/* ==== E82DC E7AF:07EC F_E82DC (no caller found) */
void F_E82DC(void)
 
 local_4 = 0x1c8;
 local_6 = 0;
 D_3B52 = 0;
 D_3B54 = 0;
 D_3B58 = 0;
 D_3B5A = 0;
 local_8 = 0x2f;
 while ((local_8 != 0 && (local_6 = set_filament_and_wait(local_4), local_6 != stop_word))) {
  delay_100(3);
  measure_average((u16 *)&D_3B52,0x40);
  uVar2 = D_3B54;
  ((u16 *)&D_3B9C)[local_8 * 2] = D_3B52;
  ((u16 *)&D_3B9E)[local_8 * 2] = uVar2;
  delay_100(2);
  measure_average((u16 *)&D_3B52,0x40);
  D_3B9C = D_3B52;
  D_3B9E = D_3B54;
  uVar2 = ((u16 *)&D_3B9E)[local_8 * 2] + D_3B54 +
      (uint)CARRY2(((u16 *)&D_3B9C)[local_8 * 2],D_3B52);
  ((u16 *)&D_3B9C)[local_8 * 2] =
    (int)(CONCAT12((uVar2 & 1) != 0,((u16 *)&D_3B9C)[local_8 * 2] + D_3B52
           ) >> 1);
  ((u16 *)&D_3B9E)[local_8 * 2] = uVar2 >> 1;
  local_4 = local_4 + -2;
  local_8 = local_8 + -1; }
 if (local_6 != stop_word) {
  for (local_8 = 0x2e; local_8 != 1; local_8 = local_8 + -1) {
   uVar3 = ((u16 *)&D_3B9A)[local_8 * 2] +
       ((u16 *)&D_3BA2)[local_8 * 2] +
       (uint)CARRY2(((u16 *)&D_3B98)[local_8 * 2],
             ((u16 *)&D_3BA0)[local_8 * 2]);
   uVar2 = (uint)(CONCAT12((uVar3 & 1) != 0,
               ((u16 *)&D_3B98)[local_8 * 2] +
               ((u16 *)&D_3BA0)[local_8 * 2]) >> 1);
   uVar3 = (uVar3 >> 1) + ((u16 *)&D_3B9E)[local_8 * 2] +
       (uint)CARRY2(uVar2,((u16 *)&D_3B9C)[local_8 * 2]);
   *(u16 *)(local_8 * 4 + 0x3ddc) =
     (int)(CONCAT12((uVar3 & 1) != 0,uVar2 + ((u16 *)&D_3B9C)[local_8 * 2]) >> 1
        );
   *(uint *)(local_8 * 4 + 0x3dde) = uVar3 >> 1; }
  D_3DE0 = D_3BA0;
  D_3DE2 = D_3BA2;
  D_3E98 = D_3C58;
  D_3E9A = D_3C5A;
  D_3B52 = 0xffff;
  D_3B54 = 0x7fff;
  for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
   uVar2 = *(uint *)(local_8 * 4 + 0x3dde);
   if (((uint)((u16 *)&D_3DDA)[local_8 * 2] < uVar2) ||
    ((uVar2 == ((u16 *)&D_3DDA)[local_8 * 2] &&
     ((uint)((u16 *)&D_3DD8)[local_8 * 2] <= *(uint *)(local_8 * 4 + 0x3ddc)))))
   {
    uVar2 = *(uint *)(local_8 * 4 + 0x3ddc);
    D_3B5E = uVar2 - ((u16 *)&D_3DD8)[local_8 * 2];
    iVar4 = (*(int *)(local_8 * 4 + 0x3dde) - ((u16 *)&D_3DDA)[local_8 * 2]) -
        (uint)(uVar2 < (uint)((u16 *)&D_3DD8)[local_8 * 2]); }
   else {
    puVar1 = (uint *)(local_8 * 4 + 0x3ddc);
    D_3B5E = ((u16 *)&D_3DD8)[local_8 * 2] - *puVar1;
    iVar4 = (((u16 *)&D_3DDA)[local_8 * 2] - *(int *)(local_8 * 4 + 0x3dde)) -
        (uint)((uint)((u16 *)&D_3DD8)[local_8 * 2] < *puVar1); }
   D_3B60 = iVar4;
   ((u16 *)&D_3D1C)[local_8 * 2] = D_3B5E;
   ((u16 *)&D_3D1E)[local_8 * 2] = iVar4;
   uVar2 = *(uint *)(local_8 * 4 + 0x3dde);
   if ((D_3B5A <= uVar2) &&
    ((uVar2 != D_3B5A || (D_3B58 < *(uint *)(local_8 * 4 + 0x3ddc))))) {
    D_3B58 = *(uint *)(local_8 * 4 + 0x3ddc);
    D_3B5A = *(uint *)(local_8 * 4 + 0x3dde); }
   uVar2 = *(uint *)(local_8 * 4 + 0x3dde);
   if ((uVar2 <= D_3B54) &&
    ((uVar2 != D_3B54 || (*(uint *)(local_8 * 4 + 0x3ddc) < D_3B52)))) {
    D_3B52 = *(uint *)(local_8 * 4 + 0x3ddc);
    D_3B54 = *(uint *)(local_8 * 4 + 0x3dde); } }
  bVar5 = D_3B58 < D_3B52;
  D_3B58 = D_3B58 - D_3B52;
  D_3B5A = (D_3B5A - D_3B54) - (uint)bVar5;
  if ((D_3B5A == 0) && (D_3B58 < 0x1001)) {
   for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
    *(uint *)(local_8 * 4 + 0x3ddc) = *(uint *)(local_8 * 4 + 0x3ddc) & 0xff00;
    *(u16 *)(local_8 * 4 + 0x3dde) = 0; } }
  else {
   for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
    *(uint *)(local_8 * 4 + 0x3ddc) = *(uint *)(local_8 * 4 + 0x3ddc) & 0xf000;
    *(u16 *)(local_8 * 4 + 0x3dde) = 0; } }
  for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
   if ((((u16 *)&D_3DDA)[local_8 * 2] != *(int *)(local_8 * 4 + 0x3dde)) ||
    (((u16 *)&D_3DD8)[local_8 * 2] != *(int *)(local_8 * 4 + 0x3ddc))) break; }
  set_filament_and_wait(local_4 + local_8 * 2); }
 return;
/* ==== E8612 E7AF:0B22 F_E8612 */
void F_E8612(int param_1,int param_2,int param_3)
 D_3B58 = 0xffff;
 D_3B5A = 0x7fff;
 for (; param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x31,'\0',param_3);
  param_3 = param_3 + param_2; }
 return;
/* ==== E8650 E7AF:0B60 F_E8650 */
void F_E8650(int param_1,int param_2,int param_3)
 
 D_3B5E = 0xffff;
 D_3B60 = 0x7fff;
 for (; param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x35,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B52,0x40);
  uVar1 = D_3B54;
  uVar2 = (uint)D_0194;
  *(u16 *)(uVar2 * 4 + 0x429c) = D_3B52;
  *(u16 *)(uVar2 * 4 + 0x429e) = uVar1;
  D_0194 = D_0194 + 1;
  param_3 = param_3 + param_2; }
 return;
/* ==== E86C4 E7AF:0BD4 gun_tilt_pass1 */
void gun_tilt_pass1(void)
 
 local_4 = 0;
 D_0194 = 0;
 for (local_8 = 0x10; local_8 != 0; local_8 = local_8 + -1) {
  F_E8612(1,0,local_4);
  F_E8650(0x10,0x10,0);
  local_4 = local_4 + 0x10;
  get_message((uint *)&D_3B70,0x40);
  if (D_3B70 == stop_word) break; }
 if (D_3B70 != stop_word) {
  for (local_8 = 0; local_8 != 0x100; local_8 = local_8 + 1) {
   uVar1 = *(uint *)(local_8 * 4 + 0x429e);
   if ((uVar1 <= D_3B60) &&
    ((uVar1 != D_3B60 || (*(uint *)(local_8 * 4 + 0x429c) < D_3B5E)))) {
    D_3B5E = *(uint *)(local_8 * 4 + 0x429c);
    D_3B60 = *(uint *)(local_8 * 4 + 0x429e);
    D_0194 = (byte)local_8; } }
  result_tilt_X = D_0194 & 0xf0;
  result_tilt_Y = D_0194 * '\x10';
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
 D_0194 = 0;
 for (local_a = 8; local_a != 0; local_a = local_a + -1) {
  F_E8612(1,0,local_4);
  F_E8650(8,8,local_6);
  local_4 = local_4 + 8;
  get_message((uint *)&D_3B70,0x40);
  if (D_3B70 == stop_word) break; }
 if (D_3B70 != stop_word) {
  for (local_a = 0; local_a != 0x40; local_a = local_a + 1) {
   uVar1 = *(uint *)(local_a * 4 + 0x429e);
   if ((uVar1 <= D_3B60) &&
    ((uVar1 != D_3B60 || (*(uint *)(local_a * 4 + 0x429c) < D_3B5E)))) {
    D_3B5E = *(uint *)(local_a * 4 + 0x429c);
    D_3B60 = *(uint *)(local_a * 4 + 0x429e);
    D_0194 = (byte)local_a; } }
  result_tilt_X = result_tilt_X + (D_0194 & 0xf8);
  result_tilt_Y = result_tilt_Y + (D_0194 + (D_0194 >> 3) * -8) * '\b';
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
 D_0194 = 0;
 for (local_a = 8; local_a != 0; local_a = local_a + -1) {
  F_E8612(1,0,local_4);
  F_E8650(8,8,local_6);
  local_4 = local_4 + 8;
  get_message((uint *)&D_3B70,0x40);
  if (D_3B70 == stop_word) break; }
 if (D_3B70 != stop_word) {
  for (local_a = 0; local_a != 0x40; local_a = local_a + 1) {
   uVar1 = *(uint *)(local_a * 4 + 0x429e);
   if ((uVar1 <= D_3B60) &&
    ((uVar1 != D_3B60 || (*(uint *)(local_a * 4 + 0x429c) < D_3B5E)))) {
    D_3B5E = *(uint *)(local_a * 4 + 0x429c);
    D_3B60 = *(uint *)(local_a * 4 + 0x429e);
    D_0194 = (byte)local_a; }
   uVar1 = *(uint *)(local_a * 4 + 0x429e);
   if ((uVar1 <= D_3B60) &&
    ((uVar1 != D_3B60 || (*(uint *)(local_a * 4 + 0x429c) <= D_3B5E)))) {
    D_0195 = (byte)local_a; } }
  uVar1 = ((uint)D_0194 + (uint)D_0195) / 2;
  D_0194 = (byte)uVar1;
  result_tilt_X = result_tilt_X + (char)(uVar1 >> 3) * '\x02';
  result_tilt_Y = result_tilt_Y + (D_0194 + (D_0194 >> 3) * -8) * '\x02';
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
 D_3B52 = 0;
 D_3B54 = 0;
 for (; iVar3 = iVar4, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x31,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B52,0x40);
  uVar2 = D_3B54;
  *(u16 *)(param_1 * 4 + 0x3c5c) = D_3B52;
  *(u16 *)(param_1 * 4 + 0x3c5e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar3 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&D_3C5A)[param_1 * 2] +
      ((u16 *)&D_3C62)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&D_3C58)[param_1 * 2],
            ((u16 *)&D_3C60)[param_1 * 2]);
  uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&D_3C58)[param_1 * 2] +
              ((u16 *)&D_3C60)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c5c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c5e) + (uint)CARRY2(uVar5,*puVar1);
  *(int *)((undefined *)&D_3E9C + param_1 * 4) =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar5 + *puVar1) >> 1);
  *(uint *)((undefined *)&D_3E9E + param_1 * 4) = uVar6 >> 1;
  iVar3 = param_1; }
 D_3EA0 = D_3C60;
 D_3EA2 = D_3C62;
 uVar2 = *(u16 *)(iVar4 * 4 + 0x3c5e);
 *(u16 *)((undefined *)&D_3E9C + iVar4 * 4) = *(u16 *)(iVar4 * 4 + 0x3c5c);
 *(u16 *)((undefined *)&D_3E9E + iVar4 * 4) = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) <= D_3B5A) &&
   ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) != D_3B5A ||
    (*(uint *)((undefined *)&D_3E9C + local_4 * 4) < D_3B58)))) {
   D_3B58 = *(uint *)((undefined *)&D_3E9C + local_4 * 4);
   D_3B5A = *(uint *)((undefined *)&D_3E9E + local_4 * 4);
   result_tilt_X = (byte)local_6; }
  if ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) <= D_3B5A) &&
   ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) != D_3B5A ||
    (*(uint *)((undefined *)&D_3E9C + local_4 * 4) <= D_3B58)))) {
   D_019A = (byte)local_6; }
  local_6 = local_6 + param_2; }
 uVar5 = ((uint)result_tilt_X + (uint)D_019A) / 2;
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
 D_3B52 = 0;
 D_3B54 = 0;
 for (; iVar3 = iVar4, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x35,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B52,0x40);
  uVar2 = D_3B54;
  *(u16 *)(param_1 * 4 + 0x3c5c) = D_3B52;
  *(u16 *)(param_1 * 4 + 0x3c5e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar3 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&D_3C5A)[param_1 * 2] +
      ((u16 *)&D_3C62)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&D_3C58)[param_1 * 2],
            ((u16 *)&D_3C60)[param_1 * 2]);
  uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&D_3C58)[param_1 * 2] +
              ((u16 *)&D_3C60)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c5c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c5e) + (uint)CARRY2(uVar5,*puVar1);
  *(int *)((undefined *)&D_3E9C + param_1 * 4) =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar5 + *puVar1) >> 1);
  *(uint *)((undefined *)&D_3E9E + param_1 * 4) = uVar6 >> 1;
  iVar3 = param_1; }
 D_3EA0 = D_3C60;
 D_3EA2 = D_3C62;
 uVar2 = *(u16 *)(iVar4 * 4 + 0x3c5e);
 *(u16 *)((undefined *)&D_3E9C + iVar4 * 4) = *(u16 *)(iVar4 * 4 + 0x3c5c);
 *(u16 *)((undefined *)&D_3E9E + iVar4 * 4) = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) <= D_3B5A) &&
   ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) != D_3B5A ||
    (*(uint *)((undefined *)&D_3E9C + local_4 * 4) < D_3B58)))) {
   D_3B58 = *(uint *)((undefined *)&D_3E9C + local_4 * 4);
   D_3B5A = *(uint *)((undefined *)&D_3E9E + local_4 * 4);
   result_tilt_Y = (byte)local_6; }
  if ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) <= D_3B5A) &&
   ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) != D_3B5A ||
    (*(uint *)((undefined *)&D_3E9C + local_4 * 4) <= D_3B58)))) {
   D_019B = (byte)local_6; }
  local_6 = local_6 + param_2; }
 uVar5 = ((uint)result_tilt_Y + (uint)D_019B) / 2;
 result_tilt_Y = (byte)uVar5;
 io_board_write(0xf0,0x35,'\0',uVar5);
 return;
/* ==== E8E1A E7AF:132A gun_tilt_search */
void gun_tilt_search(void)
 gun_tilt_pass1();
 if (D_3B70 != stop_word) {
  delay_1000(2);
  quick_contrast_DC();
  gun_tilt_pass2();
  if (D_3B70 != stop_word) {
   delay_1000(2);
   quick_contrast_DC();
   gun_tilt_pass3();
   if (D_3B70 != stop_word) {
    delay_1000(1);
    D_3B5E = 0xffff;
    D_3B60 = 0x7fff;
    D_3B58 = 0xffff;
    D_3B5A = 0x7fff;
    gun_line_tilt_X(0x20,1,(uint)result_tilt_X);
    if (D_3B70 != stop_word) {
     delay_1000(2);
     quick_contrast_DC();
     D_3B5E = 0xffff;
     D_3B60 = 0x7fff;
     D_3B58 = 0xffff;
     D_3B5A = 0x7fff;
     gun_line_tilt_Y(0x20,1,(uint)result_tilt_Y);
     if (D_3B70 != stop_word) {
      delay_1000(2);
      quick_contrast_DC();
      D_3B5E = 0xffff;
      D_3B60 = 0x7fff;
      D_3B58 = 0xffff;
      D_3B5A = 0x7fff;
      gun_line_tilt_X(0x20,1,(uint)result_tilt_X); } } } } }
 return;
/* ==== E8F32 E7AF:1442 gun_line_shift_X */
void gun_line_shift_X(int param_1,int param_2,int param_3)
 
 iVar5 = param_1;
 local_4 = param_1;
 local_6 = param_3;
 D_3B52 = 0;
 D_3B54 = 0;
 for (; iVar4 = iVar5, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x30,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B52,0x40);
  uVar2 = D_3B54;
  *(u16 *)(param_1 * 4 + 0x3c5c) = D_3B52;
  *(u16 *)(param_1 * 4 + 0x3c5e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar4 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&D_3C5A)[param_1 * 2] +
      ((u16 *)&D_3C62)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&D_3C58)[param_1 * 2],
            ((u16 *)&D_3C60)[param_1 * 2]);
  uVar3 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&D_3C58)[param_1 * 2] +
              ((u16 *)&D_3C60)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c5c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c5e) + (uint)CARRY2(uVar3,*puVar1);
  *(int *)((undefined *)&D_3E9C + param_1 * 4) =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar3 + *puVar1) >> 1);
  *(uint *)((undefined *)&D_3E9E + param_1 * 4) = uVar6 >> 1;
  iVar4 = param_1; }
 D_3EA0 = D_3C60;
 D_3EA2 = D_3C62;
 uVar2 = *(u16 *)(iVar5 * 4 + 0x3c5e);
 *(u16 *)((undefined *)&D_3E9C + iVar5 * 4) = *(u16 *)(iVar5 * 4 + 0x3c5c);
 *(u16 *)((undefined *)&D_3E9E + iVar5 * 4) = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) <= D_3B5A) &&
   ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) != D_3B5A ||
    (*(uint *)((undefined *)&D_3E9C + local_4 * 4) < D_3B58)))) {
   D_3B58 = *(uint *)((undefined *)&D_3E9C + local_4 * 4);
   D_3B5A = *(uint *)((undefined *)&D_3E9E + local_4 * 4);
   result_shift_X = (byte)local_6; }
  if ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) <= D_3B5A) &&
   ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) != D_3B5A ||
    (*(uint *)((undefined *)&D_3E9C + local_4 * 4) <= D_3B58)))) {
   D_019C = (byte)local_6; }
  local_6 = local_6 + param_2; }
 result_shift_X = (char)(((uint)result_shift_X + (uint)D_019C) / 2);
 return;
/* ==== E90B0 E7AF:15C0 gun_line_shift_Y */
void gun_line_shift_Y(int param_1,int param_2,int param_3)
 
 iVar5 = param_1;
 local_4 = param_1;
 local_6 = param_3;
 D_3B52 = 0;
 D_3B54 = 0;
 for (; iVar4 = iVar5, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x34,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B52,0x40);
  uVar2 = D_3B54;
  *(u16 *)(param_1 * 4 + 0x3c5c) = D_3B52;
  *(u16 *)(param_1 * 4 + 0x3c5e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar4 + -1, param_1 != 1) {
  uVar6 = ((u16 *)&D_3C5A)[param_1 * 2] +
      ((u16 *)&D_3C62)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&D_3C58)[param_1 * 2],
            ((u16 *)&D_3C60)[param_1 * 2]);
  uVar3 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&D_3C58)[param_1 * 2] +
              ((u16 *)&D_3C60)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c5c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c5e) + (uint)CARRY2(uVar3,*puVar1);
  *(int *)((undefined *)&D_3E9C + param_1 * 4) =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar3 + *puVar1) >> 1);
  *(uint *)((undefined *)&D_3E9E + param_1 * 4) = uVar6 >> 1;
  iVar4 = param_1; }
 D_3EA0 = D_3C60;
 D_3EA2 = D_3C62;
 uVar2 = *(u16 *)(iVar5 * 4 + 0x3c5e);
 *(u16 *)((undefined *)&D_3E9C + iVar5 * 4) = *(u16 *)(iVar5 * 4 + 0x3c5c);
 *(u16 *)((undefined *)&D_3E9E + iVar5 * 4) = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) <= D_3B60) &&
   ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) != D_3B60 ||
    (*(uint *)((undefined *)&D_3E9C + local_4 * 4) < D_3B5E)))) {
   D_3B5E = *(uint *)((undefined *)&D_3E9C + local_4 * 4);
   D_3B60 = *(uint *)((undefined *)&D_3E9E + local_4 * 4);
   result_shift_Y = (byte)local_6; }
  if ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) <= D_3B60) &&
   ((*(uint *)((undefined *)&D_3E9E + local_4 * 4) != D_3B60 ||
    (*(uint *)((undefined *)&D_3E9C + local_4 * 4) <= D_3B5E)))) {
   D_019D = (byte)local_6; }
  local_6 = local_6 + param_2; }
 result_shift_Y = (char)(((uint)result_shift_Y + (uint)D_019D) / 2);
 return;
/* ==== E922E E7AF:173E gun_shift_search */
void gun_shift_search(void)
 
 D_3B5E = 0xffff;
 D_3B60 = 0x7fff;
 D_3B58 = 0xffff;
 D_3B5A = 0x7fff;
 gun_line_shift_X(0x30,1,0x70);
 uVar1 = (uint)result_shift_X;
 get_message((uint *)&D_3B70,0x40);
 if (D_3B70 != stop_word) {
  io_board_write(0xf0,0x30,'\0',uVar1);
  delay_100(10);
  quick_contrast_DC();
  D_3B5E = 0xffff;
  D_3B60 = 0x7fff;
  D_3B58 = 0xffff;
  D_3B5A = 0x7fff;
  gun_line_shift_Y(0x30,1,0x70);
  uVar1 = (uint)result_shift_Y;
  get_message((uint *)&D_3B70,0x40);
  if (D_3B70 != stop_word) {
   io_board_write(0xf0,0x34,'\0',uVar1);
   delay_100(10);
   quick_contrast_DC();
   D_3B5E = 0xffff;
   D_3B60 = 0x7fff;
   D_3B58 = 0xffff;
   D_3B5A = 0x7fff;
   gun_line_shift_X(0x30,1,0x70);
   uVar1 = (uint)result_shift_X;
   get_message((uint *)&D_3B70,0x40);
   if (D_3B70 != stop_word) {
    io_board_write(0xf0,0x30,'\0',uVar1); } } }
 return;
/* ==== E939E E7AF:18AE agun_release_bus */
void agun_release_bus(void)
 
 local_4 = 0xff;
 while (local_4 != 0) {
  cVar1 = send_1_word(0);
  local_4 = (uint)cVar1; }
 local_4 = 0;
 D_3B70 = 0;
 while( true ) {
  if (D_3B70 == 0x5d02) {
   return; }
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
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
 D_3B70 = 0;
 while( true ) {
  if (D_3B70 == 0x5d04) {
   return; }
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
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
 D_3B70 = 0;
 while( true ) {
  if (D_3B70 == 0x4702) {
   return; }
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
  if (D_3B70 == stop_word) break;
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
  if (D_3B70 != stop_word) {
   agun_request_bus(); } }
 uVar4 = get_CL();
 agun_request_bus();
 set_CL(0x297);
 set_filament_and_wait(0x1c8);
 for (local_4 = 0; local_4 != 0x32; local_4 = local_4 + 1) {
  delay_1000(1);
  get_message((uint *)&D_3B70,0x40); }
 quick_contrast_DC();
 delay_100(1);
 find_filament_saturation();
 wait_load_current();
 if (uVar3 != local_c) {
  agun_release_bus();
  agun_set_kV_and_wait(uVar3);
  delay_1000(4);
  agun_request_bus(); }
 set_filament_and_wait(D_3B98);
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
 if (D_3B70 != stop_word) {
  agun_request_bus(); }
LAB_e000_966a:
 if (D_3B70 != stop_word) {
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
  get_message((uint *)&D_3B70,0x40);
  if (D_3B70 != stop_word) {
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
  cVar4 = send_1_word((char)D_01A0);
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
 for (D_3B70 = 0; D_3B70 != 0x8400; D_3B70 = D_3B70 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
  if (0x50 < local_c) break;
  local_c = local_c + 1; }
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word(bVar2);
  local_c = (uint)cVar4; }
 local_c = 0;
 for (D_3B70 = 0; D_3B70 != 0x8600; D_3B70 = D_3B70 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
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
 for (D_3B70 = 0; D_3B70 != 0x8500; D_3B70 = D_3B70 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
  if (0x50 < local_c) break;
  local_c = local_c + 1; }
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word(bVar2);
  local_c = (uint)cVar4; }
 local_c = 0;
 for (D_3B70 = 0; D_3B70 != 0x8700; D_3B70 = D_3B70 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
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
  if (D_3B70 != stop_word) {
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
  cVar4 = send_1_word((char)D_01A0);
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
 for (D_3B70 = 0; D_3B70 != 0x8400; D_3B70 = D_3B70 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
  if (0x50 < local_8) break;
  local_8 = local_8 + 1; }
 local_8 = 0xff;
 while (local_8 != 0) {
  cVar4 = send_1_word(bVar2);
  local_8 = (uint)cVar4; }
 local_8 = 0;
 for (D_3B70 = 0; D_3B70 != 0x8600; D_3B70 = D_3B70 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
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
 for (D_3B70 = 0; D_3B70 != 0x8500; D_3B70 = D_3B70 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
  if (0x50 < local_8) break;
  local_8 = local_8 + 1; }
 local_8 = 0xff;
 while (local_8 != 0) {
  cVar4 = send_1_word(bVar2);
  local_8 = (uint)cVar4; }
 local_8 = 0;
 for (D_3B70 = 0; D_3B70 != 0x8700; D_3B70 = D_3B70 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B70,0x40);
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
 if (D_3B70 != stop_word) {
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
/* ==== E9DB6 E9DB:0006 F_E9DB6 */
void F_E9DB6(undefined1 param_1)
 kV_index = param_1;
 set_afd_level(0);
 F_F8D87();
 F_F4E94();
 F_F8A72();
 F_F83E4();
 F_F7EA2();
 F_F4E94();
 return;
/* ==== E9DF0 E9DB:0040 F_E9DF0 */
void F_E9DF0(undefined1 param_1)
 D_01D6 = param_1;
 return;
/* ==== E9E02 E9DB:0052 F_E9E02 */
void F_E9E02(undefined1 param_1)
 D_01D7 = param_1;
 return;
/* ==== E9E14 E9DB:0064 F_E9E14 */
void F_E9E14(undefined1 param_1)
 D_01D8 = param_1;
 return;
/* ==== E9E26 E9DB:0076 F_E9E26 */
void F_E9E26(undefined1 param_1)
 D_01CB = param_1;
 return;
/* ==== E9E38 E9DB:0088 F_E9E38 */
void F_E9E38(undefined1 param_1)
 D_01C9 = param_1;
 return;
/* ==== E9E4A E9DB:009A F_E9E4A */
void F_E9E4A(undefined1 param_1)
 D_01CC = param_1;
 return;
/* ==== E9E5C E9DB:00AC F_E9E5C */
void F_E9E5C(undefined1 param_1)
 D_01CA = param_1;
 return;
/* ==== E9E6E E9DB:00BE F_E9E6E */
void F_E9E6E(undefined2 param_1,undefined2 param_2)
 CL = param_2;
 return;
/* ==== E9E80 E9DB:00D0 F_E9E80 */
void F_E9E80(int param_1,undefined2 param_2)
 if (param_1 == -0x7700) {
  OL = param_2;
  F_F8D87();
  F_F4E94();
  F_F8A72();
  F_F83E4();
  F_F7EA2();
  F_F4E94();
  return; }
 if (param_1 == -0x76ff) {
  OL_fine = param_2; }
 return;
/* ==== E9EC8 E9DB:0118 F_E9EC8 */
void F_E9EC8(undefined2 param_1,undefined2 param_2)
 stig_X = param_2;
 return;
/* ==== E9EDA E9DB:012A F_E9EDA */
void F_E9EDA(undefined2 param_1,undefined2 param_2)
 stig_Y = param_2;
 return;
/* ==== E9EEC E9DB:013C F_E9EEC */
void F_E9EEC(undefined1 param_1)
 D_01D4._0_1_ = param_1;
 return;
/* ==== E9EFE E9DB:014E F_E9EFE */
void F_E9EFE(undefined1 param_1)
 magnification = param_1;
 return;
/* ==== E9F10 E9DB:0160 F_E9F10 */
void F_E9F10(undefined1 param_1)
 D_01CD = param_1;
 return;
/* ==== E9F22 E9DB:0172 F_E9F22 */
void F_E9F22(undefined1 param_1)
 D_01CE = param_1;
 return;
/* ==== E9F34 E9DB:0184 F_E9F34 */
void F_E9F34(undefined2 param_1,undefined2 param_2)
 AFC = param_2;
 return;
/* ==== E9F46 E9DB:0196 F_E9F46 */
void F_E9F46(undefined1 param_1)
 D_01CF = param_1;
 return;
/* ==== E9F58 E9DB:01A8 F_E9F58 */
void F_E9F58(undefined1 param_1)
 D_01D0 = param_1;
 return;
/* ==== E9F6A E9DB:01BA F_E9F6A */
undefined2 F_E9F6A(void)
 return 0x40;
/* ==== E9F76 E9DB:01C6 F_E9F76 */
void F_E9F76(undefined2 param_1,undefined2 param_2)
 scan_rotation_deg = param_2;
 return;
/* ==== E9F88 E9DB:01D8 F_E9F88 */
void F_E9F88(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x1fe)) {
  case 0xe9fe0:
   D_01BA = param_2;
   return;
  case 0xe9feb:
   D_01BE = param_2;
   return;
  case 0xe9ff6:
   D_01DA = param_2;
   return;
  case 0xea001:
   D_01C2 = param_2;
   return;
  case 0xea00c:
   lvse_contrast = param_2;
   return; } }
 contrast = param_2;
 return;
/* ==== EA022 E9DB:0272 F_EA022 */
void F_EA022(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x298)) {
  case 0xea07a:
   D_01B8 = param_2;
   return;
  case 0xea085:
   D_01BC = param_2;
   return;
  case 0xea090:
   D_01DC = param_2;
   return;
  case 0xea09b:
   D_01C0 = param_2;
   return;
  case 0xea0a6:
   lvse_brightness = param_2;
   return; } }
 brightness = param_2;
 return;
/* ==== EA0BC E9DB:030C F_EA0BC */
void F_EA0BC(undefined2 param_1,undefined2 param_2)
 D_01B6 = param_2;
 return;
/* ==== EA0CE E9DB:031E F_EA0CE */
void F_EA0CE(undefined2 param_1,undefined2 param_2)
 D_01C4 = param_2;
 return;
/* ==== EA0E0 E9DB:0330 F_EA0E0 */
undefined2 F_EA0E0(void)
 return 0x40;
/* ==== EA0EC E9DB:033C F_EA0EC */
undefined2 F_EA0EC(void)
 return 0x40;
/* ==== EA0F8 E9DB:0348 F_EA0F8 */
undefined2 F_EA0F8(void)
 return 0x40;
/* ==== EA104 E9DB:0354 F_EA104 */
undefined2 F_EA104(void)
 return 0x40;
/* ==== EA110 E9DB:0360 F_EA110 */
undefined2 F_EA110(void)
 return 0x40;
/* ==== EA11C E9DB:036C F_EA11C */
undefined2 F_EA11C(void)
 return 0x40;
/* ==== EA128 E9DB:0378 F_EA128 */
undefined2 F_EA128(void)
 return 0x40;
/* ==== EA134 E9DB:0384 get_kV_code */
undefined1 get_kV_code(void)
 return kV_index;
/* ==== EA146 E9DB:0396 F_EA146 */
undefined1 F_EA146(void)
 return D_01D6;
/* ==== EA158 E9DB:03A8 F_EA158 */
undefined1 F_EA158(void)
 return D_01D7;
/* ==== EA16A E9DB:03BA F_EA16A */
undefined1 F_EA16A(void)
 return D_01D8;
/* ==== EA17C E9DB:03CC F_EA17C */
undefined1 F_EA17C(void)
 return D_01CB;
/* ==== EA18E E9DB:03DE F_EA18E */
undefined1 F_EA18E(void)
 return D_01C9;
/* ==== EA1A0 E9DB:03F0 F_EA1A0 */
undefined1 F_EA1A0(void)
 return D_01CC;
/* ==== EA1B2 E9DB:0402 F_EA1B2 */
undefined1 F_EA1B2(void)
 return D_01CA;
/* ==== EA1C4 E9DB:0414 get_CL */
undefined2 get_CL(void)
 return CL;
/* ==== EA1D4 E9DB:0424 get_OL */
undefined2 get_OL(void)
 return OL;
/* ==== EA1E4 E9DB:0434 get_stig_X */
undefined2 get_stig_X(void)
 return stig_X;
/* ==== EA1F4 E9DB:0444 F_EA1F4 */
undefined2 F_EA1F4(void)
 return OL_fine;
/* ==== EA204 E9DB:0454 get_stig_Y */
undefined2 get_stig_Y(void)
 return stig_Y;
/* ==== EA214 E9DB:0464 F_EA214 */
undefined1 F_EA214(void)
 return (u8)D_01D4;
/* ==== EA226 E9DB:0476 get_magnification */
undefined1 get_magnification(void)
 return magnification;
/* ==== EA238 E9DB:0488 F_EA238 */
undefined1 F_EA238(void)
 return D_01CD;
/* ==== EA24A E9DB:049A F_EA24A */
undefined1 F_EA24A(void)
 return D_01CE;
/* ==== EA25C E9DB:04AC F_EA25C */
undefined2 F_EA25C(void)
 return AFC;
/* ==== EA26C E9DB:04BC F_EA26C */
undefined1 F_EA26C(void)
 return D_01CF;
/* ==== EA27E E9DB:04CE F_EA27E */
undefined1 F_EA27E(void)
 return D_01D0;
/* ==== EA290 E9DB:04E0 F_EA290 */
undefined2 F_EA290(void)
 return 0;
/* ==== EA29E E9DB:04EE F_EA29E (no caller found) */
undefined2 F_EA29E(void)
 return scan_rotation_deg;
/* ==== EA2AE E9DB:04FE get_contrast */
undefined2 get_contrast(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x524)) {
  case 0xea306:
   return D_01BA;
  case 0xea30e:
   return D_01BE;
  case 0xea316:
   return D_01DA;
  case 0xea31e:
   return D_01C2;
  case 0xea326:
   return lvse_contrast; } }
 return contrast;
/* ==== EA336 E9DB:0586 get_brightness */
undefined2 get_brightness(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x5ac)) {
  case 0xea38e:
   return D_01B8;
  case 0xea396:
   return D_01BC;
  case 0xea39e:
   return D_01DC;
  case 0xea3a6:
   return D_01C0;
  case 0xea3ae:
   return lvse_brightness; } }
 return brightness;
/* ==== EA3BE E9DB:060E F_EA3BE */
undefined2 F_EA3BE(void)
 return D_01B6;
/* ==== EA3CE E9DB:061E F_EA3CE */
undefined2 F_EA3CE(void)
 return D_01C4;
/* ==== EA3DE E9DB:062E F_EA3DE */
undefined2 F_EA3DE(void)
 return 1;
/* ==== EA3EE E9DB:063E F_EA3EE */
undefined2 F_EA3EE(void)
 return 1;
/* ==== EA3FE E9DB:064E F_EA3FE */
undefined2 F_EA3FE(void)
 return 1;
/* ==== EA40E E9DB:065E F_EA40E */
undefined2 F_EA40E(void)
 return 1;
/* ==== EA41E E9DB:066E F_EA41E */
undefined2 F_EA41E(void)
 return 1;
/* ==== EA42E E9DB:067E F_EA42E */
undefined2 F_EA42E(void)
 return 1;
/* ==== EA43E E9DB:068E F_EA43E */
undefined2 F_EA43E(void)
 return 1;
/* ==== EA44E EA44:000E F_EA44E */
undefined2 F_EA44E(void)
 out(4,2);
 return 2;
/* ==== EA460 EA44:0020 F_EA460 */
void F_EA460(void)
 
 uVar1 = F_EDEDE();
 out(0x10,uVar1);
 uVar1 = F_EDEBC();
 out(0x12,uVar1);
 return;
/* ==== EA48A EA44:004A sample_zsensor */
void sample_zsensor(uint *param_1)
 
 local_8 = 0;
 set_sample_clock(0,0x28);
 F_EA44E();
 F_EA460();
 set_scan_pattern(0);
 delay_10(5);
 clear_sampling_done();
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 F_E225C();
 set_video_adc_dacs();
 for (local_a = 0; (int)local_a < 0x100; local_a = local_a + 1) {
  local_8 = local_8 + *(byte *)((local_a & 0xff) + 0x8000); }
 local_8 = local_8 >> 8;
 F_FA977();
 F_FA93C();
 F_FAADE();
 F_FA912();
 F_FA8E8();
 working_distance_fp = local_8;
 D_46A2 = local_8;
 *param_1 = local_8;
 ((uint *)param_1)[1] = local_8;
 return;
/* ==== EA584 EA44:0144 working_distance_mm */
void working_distance_mm(undefined2 *param_1,undefined2 *param_2)
 
 uVar1 = F_ED918();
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
   F_FA807();
   F_FA93C();
   F_FA8E8(); }
  else {
   unaff_BP = working_distance_fp;
   in_stack_00000000 = D_46A2; } }
 F_FA764();
 iVar9 = (int)((ulong)param_1 >> 0x10);
 if (!(bool)uVar3 && cVar6 == cVar5) {
  puVar8 = (u16 *)0x4250;
  cVar6 = '\0';
  cVar5 = '\0';
  iVar7 = 0;
  F_FA76E(0,0x4250,unaff_BP,in_stack_00000000);
  if (cVar6 != cVar5) {
   iVar2 = xo_DX;
   F_ED584();
   cVar6 = SBORROW2(iVar2,iVar2);
   cVar5 = '\0';
   F_FAB68();
   param_1 = (u16 *)C22(iVar7,param_2);
   F_FA76E(iVar9,(uint)param_2,iVar7,(uint)puVar8);
   if (cVar6 == cVar5) {
    F_FA73B();
    F_FA72D(iVar9,param_2);
    param_1 = (u16 *)C22(iVar9,puVar8);
    cVar6 = '\0';
    cVar5 = '\0';
    F_FA76E(0,0x40a0,iVar7,(uint)puVar8);
    if (cVar6 == cVar5) {
     param_1 = (u16 *)C22(iVar9,puVar8);
     cVar6 = '\0';
     cVar5 = '\0';
     bVar4 = true;
     F_FA76E(0,0x4240,iVar7,(uint)puVar8);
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
/* ==== EA6BA EA44:027A F_EA6BA */
void F_EA6BA(undefined2 *param_1)
 
 uVar2 = D_46A2;
 iVar1 = working_distance_fp;
 cVar5 = '\0';
 cVar4 = '\0';
 bVar3 = true;
 local_a = working_distance_fp;
 local_8 = D_46A2;
 F_FA764();
 if (!bVar3 && cVar5 == cVar4) {
  cVar5 = '\0';
  cVar4 = '\0';
  F_FA76E(0,0x4250,iVar1,uVar2);
  if (cVar5 != cVar4) {
   cVar5 = '\0';
   cVar4 = '\0';
   F_FA76E(0,0x40a0,iVar1,uVar2);
   if (cVar5 == cVar4) {
    cVar5 = '\0';
    cVar4 = '\0';
    bVar3 = true;
    F_FA76E(0,0x4240,iVar1,uVar2);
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
 F_EA6BA((u16 *)C22(unaff_SS,local_c + -3));
 F_FABDA(in_stack_0000ffee,in_stack_0000fff0);
 uVar1 = fp_to_int();
 if ((int)uVar1 != D_02E2) {
  while (local_7 != '\0') {
   local_7 = send_1_word((char)uVar1); } }
 D_02E2 = (int)uVar1;
 return;
/* ==== EA7BC EA7B:000C F_EA7BC */
void F_EA7BC(void)
 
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
/* ==== EA89A EA7B:00EA F_EA89A */
void F_EA89A(void)
 D_02E4 = get_OL();
 return;
/* ==== EA8AE EA7B:00FE F_EA8AE */
undefined2 F_EA8AE(void)
 return D_02E4;
/* ==== EA8BE EA7B:010E F_EA8BE */
void F_EA8BE(void)
 
 uVar1 = get_magnification();
 D_02E6 = C11(xo_AH,uVar1);
 return;
/* ==== EA8D2 EA7B:0122 F_EA8D2 */
undefined2 F_EA8D2(void)
 return D_02E6;
/* ==== EA8E2 EA7B:0132 F_EA8E2 */
void F_EA8E2(void)
 D_02E8 = get_CL();
 return;
/* ==== EA8F6 EA7B:0146 F_EA8F6 */
undefined2 F_EA8F6(void)
 return D_02E8;
/* ==== EA906 EA7B:0156 F_EA906 */
void F_EA906(void)
 
 uVar1 = get_kV_code();
 D_02EA = C11(xo_AH,uVar1);
 return;
/* ==== EA91A EA7B:016A F_EA91A */
undefined2 F_EA91A(void)
 return D_02EA;
/* ==== EA92A EA7B:017A F_EA92A */
void F_EA92A(void)
 F_EA8AE();
 get_OL();
 return;
/* ==== EA96A EA7B:01BA F_EA96A */
undefined2 F_EA96A(void)
 
 iVar2 = F_EA8D2();
 uVar1 = get_magnification();
 if (iVar2 == C11(xo_AH,uVar1)) {
  return 0; }
 return 1;
/* ==== EA9A6 EA7B:01F6 F_EA9A6 */
undefined2 F_EA9A6(void)
 
 iVar1 = F_EA8F6();
 iVar2 = get_CL();
 if (iVar1 == iVar2) {
  return 0; }
 return 1;
/* ==== EA9E2 EA7B:0232 F_EA9E2 */
undefined2 F_EA9E2(void)
 
 iVar2 = F_EA91A();
 uVar1 = get_kV_code();
 if (iVar2 == C11(xo_AH,uVar1)) {
  return 0; }
 return 1;
/* ==== EAA1E EA7B:026E F_EAA1E */
void F_EAA1E(void)
 
 F_EAD1E((u16 *)C22(unaff_SS,local_6 + -3));
 F_FABDA(in_stack_0000fff4,in_stack_0000fff6);
 F_FA72D(in_stack_0000fff4,in_stack_0000fff6);
 return;
/* ==== EAA4E EA7B:029E F_EAA4E (no caller found) */
void F_EAA4E(void)
 get_kV_code();
 return;
/* ==== EAA60 EA7B:02B0 F_EAA60 */
void F_EAA60(void)
 F_EAB6A();
 return;
/* ==== EAA70 EA7B:02C0 F_EAA70 (no caller found) */
void near F_EAA70(void)
 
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
/* ==== EAAA4 EA7B:02F4 F_EAAA4 (no caller found) */
undefined2 near F_EAAA4(void)
 
 uVar4 = 0xea7b;
 puVar3 = (u16 *)0xaaba;
 uVar1 = get_kV_code();
 if (C11(xo_AH,uVar1) < 0x19) {
  local_4 = 0x1c; }
 else {
  local_4 = 0x24; }
 working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3),puVar3);
 F_FABDA(puVar3,uVar4);
 uVar2 = fp_to_int();
 if ((uint)uVar2 < 10) {
  uVar1 = get_kV_code();
  if (C11(xo_AH_00,uVar1) < 0x19) {
   local_4 = 0x24; } }
 return local_4;
/* ==== EAB04 EA7B:0354 F_EAB04 */
int F_EAB04(void)
 if ((D_004E == 0) && (target_peak_to_peak < 0x14)) {
  return 0x20; }
 return target_peak_to_peak - 0xe;
/* ==== EAB48 EA7B:0398 F_EAB48 (no caller found) */
void near F_EAB48(void)
 scan_auto_DC();
 scan_auto_AC();
 delay_100(1);
 return;
/* ==== EAB6A EA7B:03BA F_EAB6A */
uint F_EAB6A(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_10(5);
 start_sampling();
 do {
  iVar2 = sampling_done(); } while (iVar2 == 0);
 clear_sampling_done();
 mean_peak_to_peak((uint *)&D_46A4,0x40,0x200,0x20,(undefined *)0x4fe);
 if ((D_46A6 == 0) && (D_46A4 < 0x10)) {
  D_02EE = 0; }
 else {
  iVar2 = 4;
  D_02EE = D_46A4;
  uVar3 = D_46A6;
  do {
   uVar1 = uVar3 & 1;
   uVar3 = uVar3 >> 1;
   D_02EE = (uint)(CONCAT12(uVar1 != 0,D_02EE) >> 1);
   iVar2 = iVar2 + -1; } while (iVar2 != 0); }
 return D_02EE;
/* ==== EABFE EA7B:044E F_EABFE (no caller found) */
uint near F_EABFE(void)
 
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
 uVar2 = F_FAF4F(0x1fc,0);
 return uVar2;
/* ==== EAC86 EA7B:04D6 F_EAC86 */
int F_EAC86(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3),in_stack_0000ffee);
 F_FABDA(in_stack_0000ffee,in_stack_0000fff0);
 uVar3 = fp_to_int();
 uVar1 = (uint)uVar3;
 uVar2 = F_F6C08();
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
/* ==== EAD1E EA7B:056E F_EAD1E */
void F_EAD1E(undefined2 *param_1)
 
 working_distance_mm((int *)C22(0x40,&local_6),(u16 *)&D_0040);
 F_E3728((int *)C22(0x40,&local_a));
 cVar2 = SCARRY2((int)(auStackY_98 + 0x84),4);
 cVar1 = (int)(local_c + -4) < 0;
 F_FA76E(local_a,local_8,local_6,local_4);
 if (cVar2 == cVar1) {
  iVar3 = local_6;
  uVar4 = local_4; }
 else {
  iVar3 = local_a;
  uVar4 = local_8; }
 F_FA2F9();
 F_E370E();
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
 average_level((uint *)&D_46AA,0x40,0x200,(undefined *)0x586);
 if ((D_46AC == 0) && (D_46AA < 0x200)) {
  D_46AA = 0;
  D_46AC = 0; }
 else {
  iVar1 = 9;
  do {
   uVar2 = D_46AC & 1;
   D_46AC = D_46AC >> 1;
   D_46AA = (uint)(CONCAT12(uVar2 != 0,D_46AA) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 if ((D_0052 < D_46AC) ||
  ((D_0052 == D_46AC && (target_average <= D_46AA)))) {
  uVar2 = D_46AA - target_average;
  iVar1 = (D_46AC - D_0052) - (uint)(D_46AA < target_average); }
 else {
  uVar2 = target_average - D_46AA;
  iVar1 = (D_0052 - D_46AC) - (uint)(target_average < D_46AA); }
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
/* ==== EAED0 EA7B:0720 F_EAED0 */
undefined1 near F_EAED0(void)
 
 uVar1 = F_EA25C();
 if ((uVar1 < 0x401) || (0xbff < uVar1)) {
  if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
   local_5 = 0; }
  else {
   local_5 = 2; } }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EAF22 EA7B:0772 F_EAF22 */
undefined1 near F_EAF22(void)
 
 uVar1 = F_EA25C();
 if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EAF60 EA7B:07B0 F_EAF60 (no caller found) */
undefined1 near F_EAF60(void)
 
 uVar1 = F_EA25C();
 if ((uVar1 < 0x701) || (0x8ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EAF9E EA7B:07EE F_EAF9E */
void near F_EAF9E(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 uVar1 = F_E33C6(0,0xfff,0xc0,0x100,0xdca,0x40);
 keep_focus_curve(0,0xfff,0xc0,uVar1,1);
 F_EAED0();
 return;
/* ==== EB00E EA7B:085E F_EB00E */
void near F_EB00E(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 uVar1 = F_E33C6(0,0xfff,0x100,0x200,0xdca,0x40);
 keep_focus_curve(0,0xfff,0x100,uVar1,1);
 F_EAED0();
 return;
/* ==== EB080 EA7B:08D0 F_EB080 */
void near F_EB080(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 uVar1 = F_E33C6(0x400,0xc00,0x40,0x100,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x40,uVar1,2);
 F_EAF22();
 return;
/* ==== EB0F0 EA7B:0940 F_EB0F0 (no caller found) */
void near F_EB0F0(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0x21);
 uVar1 = F_E33C6(0x400,0xc00,0x40,0x200,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x40,uVar1,2);
 F_EAF22();
 return;
/* ==== EB162 EA7B:09B2 F_EB162 */
void near F_EB162(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 uVar2 = F_E33C6(0x400,0xc00,0x80,0x400,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x80,uVar2,2);
 F_EAF22();
 return;
/* ==== EB1E2 EA7B:0A32 F_EB1E2 */
void F_EB1E2(void)
 
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 uVar1 = F_E33C6(0x400,0xc00,0x40,0x200,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x40,uVar1,2);
 F_EAF22();
 return;
/* ==== EB254 EA7B:0AA4 F_EB254 */
void F_EB254(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0xfc);
 uVar2 = F_E33C6(0x400,0xc00,0x80,0x400,0xf4a,0x40);
 keep_focus_curve(0x400,0xc00,0x80,uVar2,2);
 F_EAF22();
 return;
/* ==== EB2DA EA7B:0B2A F_EB2DA */
undefined1 near F_EB2DA(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar2 = F_EA25C();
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
 uVar3 = F_E331E(local_8,iVar2,local_c,0x200,0x10ca,0x40,5);
 keep_focus_curve(local_8,iVar2,local_c,uVar3,3);
 if ((0x37 < uVar4) && (uVar4 < 0x6f)) {
  uVar4 = F_EA25C();
  if ((uVar4 <= local_c * 2 + local_8) || ((uint)(iVar2 + local_c * -2) <= uVar4)) {
   return 0; } }
 return 1;
/* ==== EB442 EA7B:0C92 F_EB442 */
undefined1 near F_EB442(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar2 = F_EA25C();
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
 uVar3 = F_E331E(local_8,iVar2,local_c,0x200,0x10ca,0x40,5);
 keep_focus_curve(local_8,iVar2,local_c,uVar3,3);
 if ((0x37 < uVar4) && (uVar4 < 0x6f)) {
  uVar4 = F_EA25C();
  if ((uVar4 <= local_c * 2 + local_8) || ((uint)(iVar2 + local_c * -2) <= uVar4)) {
   return 0; } }
 return 1;
/* ==== EB53C EA7B:0D8C F_EB53C */
void F_EB53C(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xfc);
 uVar4 = 0xe0c5;
 puVar3 = (u16 *)0xb562;
 iVar1 = F_EA25C();
 working_distance_mm((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x20)),puVar3);
 F_FABDA(puVar3,uVar4);
 fp_to_int();
 uVar2 = F_E31D4(iVar1 - 0x18U,iVar1 + 0x18,8,0x400,0x124a,0x40);
 keep_focus_curve(iVar1 - 0x18U,iVar1 + 0x18,8,uVar2,4);
 return;
/* ==== EB5DA EA7B:0E2A F_EB5DA */
void near F_EB5DA(void)
 
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x22) {
  uVar1 = 0xe6; }
 else {
  uVar1 = 0xb4; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 iVar2 = F_EA25C();
 uVar3 = F_E331E(iVar2 - 0x100U,iVar2 + 0x100,0x18,0x400,0x10ca,0x40,5);
 keep_focus_curve(iVar2 - 0x100U,iVar2 + 0x100,0x18,uVar3,3);
 F_EAF22();
 return;
/* ==== EB67A EA7B:0ECA F_EB67A */
undefined1 F_EB67A(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3),in_stack_0000ffee);
 F_FABDA(in_stack_0000ffee,in_stack_0000fff0);
 uVar2 = fp_to_int();
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_7 = F_EB5DA(); }
 else if ((uint)uVar2 < 0x28) {
  local_7 = F_EB2DA(); }
 else {
  local_7 = F_EB442(); }
 return local_7;
/* ==== EB6E8 EA7B:0F38 afd_fine */
void afd_fine(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3),in_stack_0000ffee);
 F_FABDA(in_stack_0000ffee,in_stack_0000fff0);
 uVar3 = fp_to_int();
 uVar1 = get_magnification();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_7 = F_EB5DA();
  iVar2 = 3; }
 else {
  if ((uint)uVar3 < 0x28) {
   local_7 = F_EB2DA(); }
  else {
   local_7 = F_EB442(); }
  if (local_7 == '\0') goto LAB_e000_b760;
  F_EB53C();
  iVar2 = 4; }
 set_focus_method(iVar2);
LAB_e000_b760:
 if (local_7 == '\0') {
  if (C11(xo_AH,uVar1) < 0x42) {
   F_EB254();
   F_EB5DA();
   iVar2 = 2; }
  else {
   F_EB1E2();
   F_EB67A();
   F_EB53C();
   iVar2 = 5; }
  set_focus_method(iVar2); }
 return;
/* ==== EB794 EA7B:0FE4 afd_AFC_loop */
void near afd_AFC_loop(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3),in_stack_0000ffec);
 F_FABDA(in_stack_0000ffec,in_stack_0000ffee);
 fp_to_int();
 local_4 = 0;
 do {
  if (4 < local_4) {
   return; }
  uVar1 = get_magnification();
  if (C11(xo_AH,uVar1) < 0x42) {
   cVar2 = F_EB00E(); }
  else {
   cVar2 = F_EAF9E(); }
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
  cVar2 = F_EB162();
  if (cVar2 == '\0') {
   F_EB89C(); }
  cVar2 = F_EB5DA();
  if (cVar2 == '\0') {
   F_EB89C();
   F_EB5DA(); } }
 else {
  cVar2 = F_EB080();
  if (cVar2 == '\0') {
   F_EB89C(); }
  cVar2 = F_EB67A();
  if (cVar2 == '\0') {
   F_EB89C();
   F_EB67A();
   return; } }
 return;
/* ==== EB888 EA7B:10D8 afd_AFC_then_medium */
void afd_AFC_then_medium(void)
 afd_AFC_loop();
 afd_medium();
 return;
/* ==== EB89C EA7B:10EC F_EB89C */
void F_EB89C(void)
 
 uVar1 = get_magnification();
 if (0x17 < C11(xo_AH,uVar1)) {
  uVar1 = get_magnification();
  if (0x41 < C11(xo_AH_00,uVar1)) {
   move_AFC_offset_into_OL();
   F_EB1E2();
   return; }
  move_AFC_offset_into_OL();
  F_EB254(); }
 return;
/* ==== EB8E6 EA7B:1136 afd_full_by_mag */
void afd_full_by_mag(void)
 
 uVar1 = get_magnification();
 uVar2 = C11(xo_AH,uVar1);
 uVar6 = 0xe9db;
 puVar5 = (u16 *)0xb912;
 get_kV_code();
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3),puVar5);
 F_FABDA(puVar5,uVar6);
 uVar4 = fp_to_int();
 uVar3 = (uint)uVar4;
 if (uVar2 < 0x42) {
  F_F023A();
  return; }
 if ((uVar2 < 0x42) || (0x71 < uVar2)) {
  F_F0040();
  return; }
 if ((uVar3 != 0) && (uVar3 < 0x28)) {
  F_EFCD0();
  return; }
 if ((uVar3 < 0x28) || (0x3c < uVar3)) {
  afd_wide_search();
  return; }
 F_EFEF4();
 return;
/* ==== EB990 EA7B:11E0 F_EB990 (no caller found) */
void near F_EB990(char param_1)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3),in_stack_0000fff2);
 F_FABDA(in_stack_0000fff2,in_stack_0000fff4);
 uVar1 = fp_to_int();
 if (((uint)uVar1 < 0x10) || (param_1 != '\x03')) {
  D_02F1 = param_1;
  return; }
 D_02F1 = 2;
 return;
/* ==== EB9E2 EA7B:1232 F_EB9E2 (no caller found) */
undefined1 F_EB9E2(void)
 return D_02F1;
/* ==== EB9F2 EA7B:1242 F_EB9F2 (no caller found) */
void F_EB9F2(undefined1 param_1)
 kV_run_pending = param_1;
 return;
/* ==== EBA04 EA7B:1254 F_EBA04 */
void F_EBA04(void)
 kV_run_pending = 0;
 return;
/* ==== EBA16 EA7B:1266 F_EBA16 */
undefined1 F_EBA16(void)
 return kV_run_pending;
/* ==== EBA26 EA7B:1276 F_EBA26 (no caller found) */
void near F_EBA26(void)
 scan_auto_AC();
 F_E3660();
 F_E3686();
 F_E35FE();
 get_magnification();
 F_EFAFE();
 afd_AFC_then_medium();
 F_E36AA();
 F_E36E6();
 F_E370E();
 send_AFC();
 return;
/* ==== EBA7A EA7B:12CA afd_secondary */
void afd_secondary(void)
 
 F_EA7BC();
 cVar1 = F_E0084();
 if (cVar1 == '\0') {
  quick_contrast_DC();
  scan_auto_AC();
  afd_wide_search();
  afd_AFC_then_medium();
  auto_contrast_brightness();
  F_E0094(1);
  set_afd_level(0);
  set_focus_method(0);
  return; }
 F_E3660();
 uVar4 = F_EA92A();
 if (uVar4 < 8) {
  if (uVar4 < 5) {
   if ((((uVar4 < 3) && (iVar7 = F_EA96A(), iVar7 != 1)) && (iVar7 = F_EA9A6(), iVar7 != 1)) &&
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
 F_EAA1E();
 cVar6 = SCARRY2((int)(auStackY_98 + 0x80),4);
 cVar1 = (int)(auStackY_98 + 0x84) < 0;
 F_FABDA(iVar7,uVar4);
 F_FA76E(-0x6666,0x3e99,iVar7,uVar4);
 if (cVar6 == cVar1) {
  set_afd_level(0); }
 cVar1 = contrast_usable();
 if (cVar1 == '\0') {
  quick_contrast_DC(); }
 uVar4 = F_EAB04();
 uVar5 = F_EAA60();
 if (uVar5 < uVar4) {
  set_afd_level(0); }
 iVar7 = F_EA9E2();
 if (iVar7 != 0) {
  set_afd_level(0); }
 uVar4 = F_EAC86();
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
 F_EA89A();
 F_EA8E2();
 F_EA906();
 F_EA8BE();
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
/* ==== EBFB8 EBFB:0008 F_EBFB8 */
void F_EBFB8(uint param_1,undefined2 param_2)
 D_02F4 = param_1;
 F_F7B68(param_1);
 set_afd_level(0);
 return;
/* ==== EBFE0 EBFB:0030 F_EBFE0 */
void F_EBFE0(undefined2 param_1)
 D_02F6 = param_1;
 return;
/* ==== EBFF2 EBFB:0042 F_EBFF2 */
void F_EBFF2(undefined2 param_1)
 D_02F8 = param_1;
 return;
/* ==== EC004 EBFB:0054 F_EC004 */
void F_EC004(undefined2 param_1)
 D_02FA = param_1;
 return;
/* ==== EC016 EBFB:0066 F_EC016 */
void F_EC016(undefined2 param_1)
 D_02FC = param_1;
 return;
/* ==== EC028 EBFB:0078 F_EC028 */
void F_EC028(undefined2 param_1)
 D_02FE = param_1;
 return;
/* ==== EC03A EBFB:008A F_EC03A */
void F_EC03A(undefined2 param_1)
 D_0300 = param_1;
 return;
/* ==== EC04C EBFB:009C F_EC04C */
void F_EC04C(undefined2 param_1)
 D_0302 = param_1;
 return;
/* ==== EC05E EBFB:00AE F_EC05E */
void F_EC05E(undefined2 param_1,undefined2 param_2)
 D_0304 = param_2;
 CL = param_2;
 return;
/* ==== EC07C EBFB:00CC F_EC07C */
void F_EC07C(int param_1,undefined2 param_2)
 if (param_1 == 0x900) {
  D_0306 = param_2; }
 else {
  D_0308 = param_2; }
 set_afd_level(0);
 return;
/* ==== EC0A4 EBFB:00F4 F_EC0A4 */
void F_EC0A4(undefined2 param_1,undefined2 param_2)
 D_030A = param_2;
 return;
/* ==== EC0B6 EBFB:0106 F_EC0B6 */
void F_EC0B6(undefined2 param_1,undefined2 param_2)
 D_030C = param_2;
 return;
/* ==== EC0C8 EBFB:0118 F_EC0C8 */
void F_EC0C8(uint param_1,undefined2 param_2)
 D_030E = param_1;
 F_F6926(param_1);
 return;
/* ==== EC0E8 EBFB:0138 F_EC0E8 */
void F_EC0E8(uint param_1,undefined2 param_2)
 D_0310 = param_1;
 F_F7A5F(param_1);
 return;
/* ==== EC108 EBFB:0158 F_EC108 */
void F_EC108(undefined2 param_1)
 D_0312 = param_1;
 return;
/* ==== EC11A EBFB:016A F_EC11A */
void F_EC11A(undefined2 param_1)
 D_0314 = param_1;
 return;
/* ==== EC12C EBFB:017C F_EC12C */
void F_EC12C(undefined2 param_1,undefined2 param_2)
 D_0316 = param_2;
 return;
/* ==== EC13E EBFB:018E F_EC13E */
void F_EC13E(undefined2 param_1)
 D_0318 = param_1;
 return;
/* ==== EC150 EBFB:01A0 F_EC150 */
void F_EC150(undefined2 param_1)
 D_031A = param_1;
 return;
/* ==== EC162 EBFB:01B2 F_EC162 */
undefined2 F_EC162(void)
 return 0x40;
/* ==== EC16E EBFB:01BE F_EC16E */
void F_EC16E(int param_1,uint param_2)
 D_031C = param_2;
 F_F74B2(param_1,param_2);
 return;
/* ==== EC18E EBFB:01DE F_EC18E */
void F_EC18E(undefined2 param_1,undefined2 param_2)
 D_031E = param_2;
 return;
/* ==== EC1A0 EBFB:01F0 F_EC1A0 */
void F_EC1A0(undefined2 param_1,undefined2 param_2)
 D_0320 = param_2;
 return;
/* ==== EC1B2 EBFB:0202 F_EC1B2 */
void F_EC1B2(undefined2 param_1,undefined2 param_2)
 D_0322 = param_2;
 return;
/* ==== EC1C4 EBFB:0214 F_EC1C4 */
void F_EC1C4(undefined2 param_1,undefined2 param_2)
 D_0324 = param_2;
 return;
/* ==== EC1D6 EBFB:0226 F_EC1D6 */
void F_EC1D6(int param_1,undefined2 param_2)
 if (param_1 == 0x1900) {
  D_0326 = param_2;
  return; }
 D_0328 = param_2;
 return;
/* ==== EC1F6 EBFB:0246 F_EC1F6 */
void F_EC1F6(int param_1,undefined2 param_2)
 if (param_1 == 0x1a00) {
  D_032A = param_2;
  return; }
 D_032C = param_2;
 return;
/* ==== EC216 EBFB:0266 F_EC216 */
void F_EC216(uint param_1)
 D_0332 = param_1 & 0xf0;
 D_0334 = param_1 & 0xf;
 F_E4DD6();
 return;
/* ==== EC23A EBFB:028A F_EC23A */
void F_EC23A(uint param_1,undefined2 param_2)
 
 if (param_1 < 0x1c04) {
  ((u16 *)&D_46B0)[param_1 & 0xff] = param_2;
  return; }
 if ((0x1c03 < param_1) && (param_1 < 0x1c0c)) {
  *(u16 *)(((param_1 & 0xff) - 4) * 2 + 0x46b8) = param_2;
  return; }
 if ((0x1c0b < param_1) && (param_1 < 0x1c16)) {
  iVar1 = (param_1 & 0xff) - 0xc;
  *(u16 *)(iVar1 * 2 + 0x46c8) = param_2;
  *(u16 *)(iVar1 * 2 + 0x46dc) = param_2; }
 return;
/* ==== EC2C8 EBFB:0318 F_EC2C8 */
void F_EC2C8(uint param_1)
 D_033A = param_1 & 0xff;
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
  F_EE18A(in_stack_0000ffce,in_stack_0000ffd0);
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
  F_E3EC4(in_stack_0000ffce,in_stack_0000ffd0,in_stack_0000ffd2,in_stack_0000ffd4);
  F_E4DD6();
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
   F_F33CC();
   F_F33BA();
   start_timeout(0x5c,0xf33b,100); }
  else {
   if (param_2 != 0) {
    return; }
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x15,2); } }
  D_032E = param_2 + 0x1500;
  break;
 case 0xec4b9:
  if (param_2 == 1) {
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x16,4); }
   stop_timeout();
   F_F33CC();
   F_F33BA();
   start_timeout(0x214,0xf33b,100); }
  else {
   if (param_2 != 0) {
    return; }
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x16,2); } }
  D_032E = param_2 + 0x1600; }
 return;
/* ==== EC538 EBFB:0588 F_EC538 */
void F_EC538(int param_1)
 
 D_0330 = param_1;
 if (0xb < param_1 + 0xe100U) {
  return; }
          /* WARNING: Switch is manually overridden */
 switch((undefined4)*(u16 *)((param_1 + 0xe100U) * 2 + 0x5ac)) {
 case 0xec574:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  F_F6BF6(in_stack_0000ffd0,in_stack_0000ffd2);
  break;
 case 0xec592:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  F_EE1C8(in_stack_0000ffd0,in_stack_0000ffd2,(char)in_stack_0000ffd4,(char)in_stack_0000ffd6);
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
/* ==== EC5D2 EBFB:0622 F_EC5D2 */
void F_EC5D2(uint param_1,undefined2 param_2)
 D_033C = param_1;
 F_F7B68(param_1);
 set_afd_level(0);
 return;
/* ==== EC5FA EBFB:064A F_EC5FA */
void F_EC5FA(undefined2 param_1)
 D_033E = param_1;
 return;
/* ==== EC60C EBFB:065C F_EC60C */
void F_EC60C(undefined2 param_1)
 D_0340 = param_1;
 return;
/* ==== EC61E EBFB:066E F_EC61E */
void F_EC61E(undefined2 param_1)
 D_0342 = param_1;
 return;
/* ==== EC630 EBFB:0680 F_EC630 */
void F_EC630(undefined2 param_1)
 D_0344 = param_1;
 return;
/* ==== EC642 EBFB:0692 F_EC642 */
void F_EC642(undefined2 param_1)
 D_0346 = param_1;
 return;
/* ==== EC654 EBFB:06A4 F_EC654 */
void F_EC654(undefined2 param_1)
 D_0348 = param_1;
 return;
/* ==== EC666 EBFB:06B6 F_EC666 */
void F_EC666(undefined2 param_1)
 D_034A = param_1;
 return;
/* ==== EC678 EBFB:06C8 F_EC678 */
void F_EC678(undefined2 param_1,undefined2 param_2)
 D_034C = param_2;
 return;
/* ==== EC68A EBFB:06DA F_EC68A */
void F_EC68A(int param_1,undefined2 param_2)
 if (param_1 == 0x2900) {
  D_034E = param_2;
  return; }
 D_0350 = param_2;
 return;
/* ==== EC6AA EBFB:06FA F_EC6AA */
void F_EC6AA(undefined2 param_1,undefined2 param_2)
 D_0352 = param_2;
 return;
/* ==== EC6BC EBFB:070C F_EC6BC */
void F_EC6BC(undefined2 param_1,undefined2 param_2)
 D_0354 = param_2;
 return;
/* ==== EC6CE EBFB:071E F_EC6CE */
void F_EC6CE(uint param_1,undefined2 param_2)
 D_0356 = param_1;
 F_F6926(param_1);
 return;
/* ==== EC6EE EBFB:073E F_EC6EE */
void F_EC6EE(uint param_1,undefined2 param_2)
 D_0358 = param_1;
 F_F7A5F(param_1);
 return;
/* ==== EC70E EBFB:075E F_EC70E */
void F_EC70E(undefined2 param_1)
 D_035A = param_1;
 return;
/* ==== EC720 EBFB:0770 F_EC720 */
void F_EC720(undefined2 param_1)
 D_035C = param_1;
 return;
/* ==== EC732 EBFB:0782 F_EC732 */
void F_EC732(undefined2 param_1,undefined2 param_2)
 D_035E = param_2;
 return;
/* ==== EC744 EBFB:0794 F_EC744 */
void F_EC744(undefined2 param_1)
 D_0360 = param_1;
 return;
/* ==== EC756 EBFB:07A6 F_EC756 */
void F_EC756(undefined2 param_1)
 D_0362 = param_1;
 return;
/* ==== EC768 EBFB:07B8 F_EC768 */
undefined2 F_EC768(void)
 return 0x40;
/* ==== EC774 EBFB:07C4 F_EC774 */
void F_EC774(int param_1,uint param_2)
 D_0364 = param_2;
 F_F74B2(param_1,param_2);
 return;
/* ==== EC794 EBFB:07E4 F_EC794 */
void F_EC794(undefined2 param_1,undefined2 param_2)
 D_0366 = param_2;
 return;
/* ==== EC7A6 EBFB:07F6 F_EC7A6 */
void F_EC7A6(undefined2 param_1,undefined2 param_2)
 D_0368 = param_2;
 return;
/* ==== EC7B8 EBFB:0808 F_EC7B8 */
void F_EC7B8(undefined2 param_1,undefined2 param_2)
 D_036A = param_2;
 return;
/* ==== EC7CA EBFB:081A F_EC7CA */
void F_EC7CA(undefined2 param_1,undefined2 param_2)
 D_036C = param_2;
 return;
/* ==== EC7DC EBFB:082C F_EC7DC */
undefined2 F_EC7DC(void)
 return 0x40;
/* ==== EC7E8 EBFB:0838 F_EC7E8 */
undefined2 F_EC7E8(void)
 return 0x40;
/* ==== EC7F4 EBFB:0844 F_EC7F4 */
undefined2 F_EC7F4(void)
 return 0x40;
/* ==== EC800 EBFB:0850 F_EC800 */
undefined2 F_EC800(void)
 return 0x40;
/* ==== EC80C EBFB:085C F_EC80C */
undefined2 F_EC80C(void)
 return 0x40;
/* ==== EC818 EBFB:0868 F_EC818 */
void F_EC818(uint param_1)
 st_3E_kV_mode = param_1 & 0xf;
 return;
/* ==== EC82E EBFB:087E F_EC82E */
undefined2 F_EC82E(void)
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
/* ==== EC882 EBFB:08D2 F_EC882 */
void F_EC882(undefined2 param_1)
 D_0374 = param_1;
 return;
/* ==== EC894 EBFB:08E4 F_EC894 */
void F_EC894(undefined2 param_1)
 D_0376 = param_1;
 return;
/* ==== EC8A6 EBFB:08F6 F_EC8A6 */
void F_EC8A6(undefined2 param_1)
 st_44_vacuum_mode = param_1;
 set_afd_level(0);
 return;
/* ==== EC8C2 EBFB:0912 F_EC8C2 */
void F_EC8C2(undefined2 param_1)
 D_037A = param_1;
 return;
/* ==== EC8D4 EBFB:0924 F_EC8D4 */
void F_EC8D4(undefined2 param_1)
 D_037C = param_1;
 return;
/* ==== EC8E6 EBFB:0936 F_EC8E6 */
void F_EC8E6(undefined2 param_1)
 st_47_kV_change = param_1;
 return;
/* ==== EC8F8 EBFB:0948 F_EC8F8 */
void F_EC8F8(undefined2 param_1)
 D_0380 = param_1;
 set_afd_level(0);
 return;
/* ==== EC914 EBFB:0964 F_EC914 */
void F_EC914(undefined2 param_1)
 D_0382 = param_1;
 return;
/* ==== EC926 EBFB:0976 F_EC926 */
void F_EC926(uint param_1)
 F_F6735((char)param_1);
 D_0384 = param_1 & 0xff;
 return;
/* ==== EC944 EBFB:0994 F_EC944 */
void F_EC944(uint param_1)
 D_0386 = param_1;
 if ((byte)param_1 < 6) {
  F_F6592((byte)param_1); }
 if ((param_1 & 0xf0) == 0x80) {
  F_F6592((byte)param_1 & 0xf); }
 if ((byte)param_1 == 0x80) {
  F_EE8F1(0x40,0xe060);
  return; }
 F_EE92D();
 return;
/* ==== EC99C EBFB:09EC F_EC99C */
void F_EC99C(undefined2 param_1)
 D_0388 = param_1;
 return;
/* ==== EC9AE EBFB:09FE F_EC9AE */
void F_EC9AE(undefined2 param_1)
 D_038A = param_1;
 return;
/* ==== EC9C0 EBFB:0A10 F_EC9C0 */
void F_EC9C0(undefined2 param_1)
 D_038C = param_1;
 return;
/* ==== EC9D2 EBFB:0A22 F_EC9D2 */
void F_EC9D2(uint param_1)
 st_4F_signal = param_1 & 0x1f;
 select_signal_shadow((byte)param_1 & 0x1f);
 F_E4DD6();
 set_afd_level(0);
 return;
/* ==== ECA02 EBFB:0A52 F_ECA02 */
void F_ECA02(uint param_1)
 D_0390 = param_1 & 0xf;
 F_F5EBA((byte)param_1 & 0xf);
 F_E4DD6();
 return;
/* ==== ECA2A EBFB:0A7A F_ECA2A */
void F_ECA2A(uint param_1)
 D_0392 = param_1 & 0xf;
 F_F5E29((byte)param_1);
 return;
/* ==== ECA4A EBFB:0A9A F_ECA4A */
void F_ECA4A(uint param_1)
 D_0394 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5201_acb(); }
 return;
/* ==== ECA6C EBFB:0ABC F_ECA6C */
void F_ECA6C(uint param_1)
 D_0396 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5301_afd();
  D_0396 = 0; }
 return;
/* ==== ECA94 EBFB:0AE4 F_ECA94 */
void F_ECA94(uint param_1)
 D_0398 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5401_asd(); }
 return;
/* ==== ECAB6 EBFB:0B06 F_ECAB6 */
void F_ECAB6(undefined2 param_1)
 st_55_options = param_1;
 return;
/* ==== ECAC8 EBFB:0B18 F_ECAC8 */
void F_ECAC8(undefined2 param_1)
 D_039C = param_1;
 return;
/* ==== ECADA EBFB:0B2A F_ECADA */
void F_ECADA(uint param_1)
 D_039E = param_1 & 0xf;
 return;
/* ==== ECAF0 EBFB:0B40 F_ECAF0 */
void F_ECAF0(undefined2 param_1)
 D_03A0 = param_1;
 return;
/* ==== ECB02 EBFB:0B52 cmd_59_line_scan */
void cmd_59_line_scan(uint param_1)
 
 local_3 = -1;
 st_59_line_scan = param_1 & 0xf;
 if ((param_1 & 0xf) == 1) {
  F_F1F3B();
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
  F_F1F12(); }
 return;
/* ==== ECB8E EBFB:0BDE F_ECB8E */
void F_ECB8E(undefined2 param_1)
 D_03A4 = param_1;
 return;
/* ==== ECBA0 EBFB:0BF0 F_ECBA0 */
undefined2 F_ECBA0(void)
 return 0x40;
/* ==== ECBAC EBFB:0BFC F_ECBAC */
void F_ECBAC(uint param_1)
 st_5C_polarity = param_1;
 F_F5DAC((byte)param_1 & 0x1f);
 F_E4DD6();
 return;
/* ==== ECBD0 EBFB:0C20 F_ECBD0 */
undefined2 F_ECBD0(void)
 return 0x40;
/* ==== ECBDC EBFB:0C2C F_ECBDC */
void F_ECBDC(uint param_1)
 D_03A8 = param_1 & 3;
 cmd_5E_chain();
 return;
/* ==== ECBF6 EBFB:0C46 F_ECBF6 */
undefined2 F_ECBF6(void)
 return 0x40;
/* ==== ECC02 EBFB:0C52 F_ECC02 */
void F_ECC02(undefined2 param_1)
 D_03AA = param_1;
 return;
/* ==== ECC14 EBFB:0C64 F_ECC14 */
void F_ECC14(undefined2 param_1)
 D_03AC = param_1;
 return;
/* ==== ECC26 EBFB:0C76 F_ECC26 */
void F_ECC26(undefined2 param_1)
 D_03AE = param_1;
 return;
/* ==== ECC38 EBFB:0C88 F_ECC38 */
void F_ECC38(undefined2 param_1)
 D_03B0 = param_1;
 return;
/* ==== ECC4A EBFB:0C9A F_ECC4A */
void F_ECC4A(undefined2 param_1)
 D_03B2 = param_1;
 return;
/* ==== ECC5C EBFB:0CAC F_ECC5C */
void F_ECC5C(undefined2 param_1)
 D_03B4 = param_1;
 return;
/* ==== ECC6E EBFB:0CBE F_ECC6E */
void F_ECC6E(undefined2 param_1)
 D_03B6 = param_1;
 return;
/* ==== ECC80 EBFB:0CD0 F_ECC80 */
void F_ECC80(undefined2 param_1)
 D_03B8 = param_1;
 return;
/* ==== ECC92 EBFB:0CE2 F_ECC92 */
void F_ECC92(undefined2 param_1)
 D_03BA = param_1;
 return;
/* ==== ECCA4 EBFB:0CF4 F_ECCA4 */
void F_ECCA4(undefined2 param_1)
 D_03BC = param_1;
 return;
/* ==== ECCB6 EBFB:0D06 cmd_6A_gun_kV_option */
void cmd_6A_gun_kV_option(uint param_1)
 
 D_03BE = param_1;
 gun_kV_option = param_1 & 0xf;
 cVar1 = (char)gun_kV_option;
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(cVar1 + -0x80); }
 return;
/* ==== ECCFE EBFB:0D4E F_ECCFE */
void F_ECCFE(undefined2 param_1)
 D_03C0 = param_1;
 return;
/* ==== ECD10 EBFB:0D60 F_ECD10 */
void F_ECD10(undefined2 param_1)
 D_03C4 = param_1;
 return;
/* ==== ECD22 EBFB:0D72 F_ECD22 */
void F_ECD22(undefined2 param_1)
 D_03C6 = param_1;
 return;
/* ==== ECD34 EBFB:0D84 cmd_6E */
void cmd_6E(int param_1,int param_2)
 
 D_03C8 = param_1;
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
 
 D_03CA = param_1;
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x21,0,2,5); }
 return;
/* ==== ECDF8 EBFB:0E48 F_ECDF8 */
undefined2 F_ECDF8(void)
 return 0x40;
/* ==== ECE04 EBFB:0E54 F_ECE04 */
undefined2 F_ECE04(void)
 return 0x40;
/* ==== ECE10 EBFB:0E60 F_ECE10 */
void F_ECE10(char param_1,uint param_2)
 if (param_1 == '\0') {
  D_041C = param_2 & 0xff;
  return; }
 if (param_1 == '\x04') {
  D_041E = param_2; }
 return;
/* ==== ECE48 EBFB:0E98 F_ECE48 */
undefined2 F_ECE48(void)
 return 0x40;
/* ==== ECE54 EBFB:0EA4 F_ECE54 */
undefined2 F_ECE54(void)
 return 0x40;
/* ==== ECE60 EBFB:0EB0 F_ECE60 */
undefined2 F_ECE60(void)
 return 0x40;
/* ==== ECE6C EBFB:0EBC F_ECE6C */
undefined2 F_ECE6C(void)
 return 0x40;
/* ==== ECE78 EBFB:0EC8 F_ECE78 */
undefined2 F_ECE78(void)
 return 0x40;
/* ==== ECE84 EBFB:0ED4 F_ECE84 */
void F_ECE84(uint param_1)
 st_78_zsensor_type = param_1 & 0xf;
 return;
/* ==== ECE9A EBFB:0EEA F_ECE9A */
undefined2 F_ECE9A(void)
 return 0x40;
/* ==== ECEA6 EBFB:0EF6 F_ECEA6 */
undefined2 F_ECEA6(void)
 return 0x40;
/* ==== ECEB2 EBFB:0F02 F_ECEB2 */
undefined2 F_ECEB2(void)
 return 0x40;
/* ==== ECEBE EBFB:0F0E F_ECEBE */
undefined2 F_ECEBE(void)
 return 0x40;
/* ==== ECECA EBFB:0F1A F_ECECA */
undefined2 F_ECECA(void)
 return 0x40;
/* ==== ECED6 EBFB:0F26 F_ECED6 */
undefined2 F_ECED6(void)
 return 0x40;
/* ==== ECEE2 EBFB:0F32 F_ECEE2 */
undefined2 F_ECEE2(void)
 return 0x40;
/* ==== ECEEE EBFB:0F3E F_ECEEE */
void F_ECEEE(undefined2 param_1)
 D_03CC = param_1;
 kV_index = (u8)param_1;
 set_afd_level(0);
 F_F8D87();
 F_F4E94();
 F_F8A72();
 F_F83E4();
 F_F7EA2();
 F_EF92E();
 return;
/* ==== ECF34 EBFB:0F84 F_ECF34 */
void F_ECF34(undefined2 param_1)
 D_03CE = param_1;
 return;
/* ==== ECF46 EBFB:0F96 F_ECF46 */
void F_ECF46(undefined2 param_1)
 D_03D0 = param_1;
 return;
/* ==== ECF58 EBFB:0FA8 F_ECF58 */
void F_ECF58(undefined2 param_1)
 D_03D2 = param_1;
 return;
/* ==== ECF6A EBFB:0FBA F_ECF6A */
void F_ECF6A(undefined2 param_1)
 D_03D4 = param_1;
 return;
/* ==== ECF7C EBFB:0FCC F_ECF7C */
void F_ECF7C(undefined2 param_1)
 D_03D6 = param_1;
 return;
/* ==== ECF8E EBFB:0FDE F_ECF8E */
void F_ECF8E(undefined2 param_1)
 D_03D8 = param_1;
 return;
/* ==== ECFA0 EBFB:0FF0 F_ECFA0 */
void F_ECFA0(undefined2 param_1)
 D_03DA = param_1;
 return;
/* ==== ECFB2 EBFB:1002 F_ECFB2 */
void F_ECFB2(undefined2 param_1,undefined2 param_2)
 D_03DC = param_2;
 CL = param_2;
 return;
/* ==== ECFD0 EBFB:1020 F_ECFD0 */
void F_ECFD0(int param_1,undefined2 param_2)
 if (param_1 == -0x7700) {
  D_03DE = param_2;
  OL = param_2;
  F_F8D87();
  F_F4E94();
  F_F8A72();
  F_F83E4();
  F_F7EA2();
  return; }
 D_03E0 = param_2;
 return;
/* ==== ED014 EBFB:1064 F_ED014 */
void F_ED014(undefined2 param_1,undefined2 param_2)
 D_03E2 = param_2;
 return;
/* ==== ED026 EBFB:1076 F_ED026 */
void F_ED026(undefined2 param_1,undefined2 param_2)
 D_03E4 = param_2;
 return;
/* ==== ED038 EBFB:1088 F_ED038 */
void F_ED038(uint param_1,undefined2 param_2)
 D_03E6 = param_1;
 F_F6926(param_1);
 return;
/* ==== ED058 EBFB:10A8 F_ED058 */
void F_ED058(undefined2 param_1)
 D_03E8 = param_1;
 return;
/* ==== ED06A EBFB:10BA F_ED06A */
void F_ED06A(undefined2 param_1)
 D_03EA = param_1;
 return;
/* ==== ED07C EBFB:10CC F_ED07C */
void F_ED07C(undefined2 param_1)
 D_03EC = param_1;
 return;
/* ==== ED08E EBFB:10DE F_ED08E */
void F_ED08E(undefined2 param_1,undefined2 param_2)
 D_03EE = param_2;
 return;
/* ==== ED0A0 EBFB:10F0 F_ED0A0 */
void F_ED0A0(undefined2 param_1)
 D_03F0 = param_1;
 return;
/* ==== ED0B2 EBFB:1102 F_ED0B2 */
void F_ED0B2(undefined2 param_1)
 D_03F2 = param_1;
 return;
/* ==== ED0C4 EBFB:1114 F_ED0C4 */
undefined2 F_ED0C4(void)
 return 0x40;
/* ==== ED0D0 EBFB:1120 F_ED0D0 */
void F_ED0D0(int param_1,uint param_2)
 D_03F4 = param_2;
 F_F74B2(param_1,param_2);
 return;
/* ==== ED0F0 EBFB:1140 F_ED0F0 */
void F_ED0F0(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x1165)) {
  case 0xed147:
   D_03F8 = param_2;
   return;
  case 0xed152:
   D_03FA = param_2;
   return;
  case 0xed15d:
   D_03FC = param_2;
   return;
  case 0xed168:
   D_03FE = param_2;
   return;
  case 0xed173:
   D_0400 = param_2;
   return; } }
 D_03F6 = param_2;
 return;
/* ==== ED18A EBFB:11DA F_ED18A */
void F_ED18A(undefined2 param_1,undefined2 param_2)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x11ff)) {
  case 0xed1e1:
   D_0404 = param_2;
   return;
  case 0xed1ec:
   D_0406 = param_2;
   return;
  case 0xed1f7:
   D_0408 = param_2;
   return;
  case 0xed202:
   D_040A = param_2;
   return;
  case 0xed20d:
   D_0410 = param_2;
   return; } }
 D_0402 = param_2;
 return;
/* ==== ED224 EBFB:1274 F_ED224 */
void F_ED224(undefined2 param_1,int param_2)
 
 D_040C = param_2;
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
   D_041A = 0;
   return;
  case 0xed27c:
   D_041A = 1;
   return;
  case 0xed286:
   D_041A = 2;
   return;
  case 0xed290:
   D_041A = 3;
   return;
  case 0xed29a:
   D_041A = 4;
   return;
  case 0xed2a4:
   D_041A = 5;
   return;
  case 0xed2ae:
   D_041A = 6;
   return;
  case 0xed2b8:
   D_041A = 7;
   return;
  case 0xed2c2:
   D_041A = 8;
   return;
  case 0xed2cc:
   D_041A = 9; } }
 return;
/* ==== ED2D6 EBFB:1326 F_ED2D6 */
void F_ED2D6(undefined2 param_1,undefined2 param_2)
 D_040E = param_2;
 return;
/* ==== ED2E8 EBFB:1338 F_ED2E8 */
void F_ED2E8(int param_1,undefined2 param_2)
 if (param_1 == 0x1900) {
  D_0412 = param_2;
  return; }
 D_0414 = param_2;
 return;
/* ==== ED308 EBFB:1358 F_ED308 */
void F_ED308(int param_1,undefined2 param_2)
 if (param_1 == 0x1a00) {
  D_0416 = param_2;
  return; }
 D_0418 = param_2;
 return;
/* ==== ED328 EBFB:1378 F_ED328 */
undefined2 F_ED328(void)
 return 0x40;
/* ==== ED334 EBFB:1384 F_ED334 */
undefined2 F_ED334(void)
 return 0x40;
/* ==== ED340 EBFB:1390 F_ED340 */
undefined2 F_ED340(void)
 return 0x40;
/* ==== ED34C EBFB:139C F_ED34C */
undefined2 F_ED34C(void)
 return 0x40;
/* ==== ED358 EBFB:13A8 F_ED358 */
undefined2 F_ED358(void)
 return 0x40;
/* ==== ED364 EBFB:13B4 F_ED364 */
undefined2 F_ED364(void)
 return st_55_options;
/* ==== ED374 EBFB:13C4 F_ED374 */
uint F_ED374(void)
 return D_02F4 & 0xff;
/* ==== ED386 EBFB:13D6 F_ED386 */
uint F_ED386(void)
 return D_02F6 & 0xff;
/* ==== ED398 EBFB:13E8 F_ED398 */
uint F_ED398(void)
 return D_02F8 & 0xff;
/* ==== ED3AA EBFB:13FA F_ED3AA */
uint F_ED3AA(void)
 return D_02FA & 0xff;
/* ==== ED3BC EBFB:140C F_ED3BC */
uint F_ED3BC(void)
 return D_02FC & 0xff;
/* ==== ED3CE EBFB:141E F_ED3CE */
uint F_ED3CE(void)
 return D_02FE & 0xff;
/* ==== ED3E0 EBFB:1430 F_ED3E0 */
uint F_ED3E0(void)
 return D_0300 & 0xff;
/* ==== ED3F2 EBFB:1442 F_ED3F2 */
uint F_ED3F2(void)
 return D_0302 & 0xff;
/* ==== ED404 EBFB:1454 F_ED404 */
undefined2 F_ED404(void)
 return D_0304;
/* ==== ED414 EBFB:1464 F_ED414 */
undefined2 F_ED414(void)
 return D_0306;
/* ==== ED424 EBFB:1474 F_ED424 */
undefined2 F_ED424(void)
 return D_030A;
/* ==== ED434 EBFB:1484 F_ED434 */
undefined2 F_ED434(void)
 return D_030C;
/* ==== ED444 EBFB:1494 F_ED444 */
uint F_ED444(void)
 return D_030E & 0xff;
/* ==== ED456 EBFB:14A6 F_ED456 */
uint F_ED456(void)
 return D_0310 & 0xff;
/* ==== ED468 EBFB:14B8 F_ED468 */
uint F_ED468(void)
 return D_0312 & 0xff;
/* ==== ED47A EBFB:14CA F_ED47A */
uint F_ED47A(void)
 return D_0314 & 0xff;
/* ==== ED48C EBFB:14DC F_ED48C */
undefined2 F_ED48C(void)
 return D_0316;
/* ==== ED49C EBFB:14EC F_ED49C */
uint F_ED49C(void)
 return D_0318 & 0xff;
/* ==== ED4AE EBFB:14FE F_ED4AE */
uint F_ED4AE(void)
 return D_031A & 0xff;
/* ==== ED4C0 EBFB:1510 F_ED4C0 */
undefined2 F_ED4C0(void)
 return 0;
/* ==== ED4CE EBFB:151E F_ED4CE */
undefined2 F_ED4CE(void)
 return D_031C;
/* ==== ED4DE EBFB:152E F_ED4DE */
undefined2 F_ED4DE(void)
 return D_031E;
/* ==== ED4EE EBFB:153E F_ED4EE */
undefined2 F_ED4EE(void)
 return D_0320;
/* ==== ED4FE EBFB:154E F_ED4FE */
undefined2 F_ED4FE(void)
 return D_0322;
/* ==== ED50E EBFB:155E F_ED50E */
undefined2 F_ED50E(void)
 return D_0324;
/* ==== ED51E EBFB:156E F_ED51E */
undefined2 F_ED51E(void)
 return D_0326;
/* ==== ED52E EBFB:157E F_ED52E */
undefined2 F_ED52E(void)
 return D_032A;
/* ==== ED53E EBFB:158E F_ED53E */
uint F_ED53E(void)
 return D_0332 + D_0334 & 0xff;
/* ==== ED554 EBFB:15A4 F_ED554 */
undefined2 F_ED554(void)
 return 0;
/* ==== ED562 EBFB:15B2 F_ED562 */
void F_ED562(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&D_46B0;
 COPYWORDS(0x16);
 return;
/* ==== ED584 EBFB:15D4 F_ED584 */
undefined2 F_ED584(void)
 return D_033A;
/* ==== ED594 EBFB:15E4 F_ED594 */
undefined2 F_ED594(void)
 return D_032E;
/* ==== ED5A4 EBFB:15F4 F_ED5A4 */
undefined2 F_ED5A4(void)
 return D_0330;
/* ==== ED5B4 EBFB:1604 get_kV_change_mode */
undefined2 get_kV_change_mode(void)
 return st_3E_kV_mode;
/* ==== ED5C4 EBFB:1614 get_HT_state */
uint get_HT_state(void)
 return st_40_HT & 0xf;
/* ==== ED5D6 EBFB:1626 get_41 */
uint get_41(void)
 return st_41 & 0xff;
/* ==== ED5E8 EBFB:1638 F_ED5E8 */
uint F_ED5E8(void)
 return D_0374 & 0xff;
/* ==== ED5FA EBFB:164A F_ED5FA */
uint F_ED5FA(void)
 return D_0376 & 0xff;
/* ==== ED60C EBFB:165C get_vacuum_mode */
uint get_vacuum_mode(void)
 return st_44_vacuum_mode & 0xf;
/* ==== ED61E EBFB:166E F_ED61E */
uint F_ED61E(void)
 return D_037A & 0xff;
/* ==== ED630 EBFB:1680 F_ED630 */
uint F_ED630(void)
 return D_037C & 0xff;
/* ==== ED642 EBFB:1692 get_kV_change_state */
uint get_kV_change_state(void)
 return st_47_kV_change & 0xf;
/* ==== ED654 EBFB:16A4 F_ED654 */
uint F_ED654(void)
 return D_0380 & 0xff;
/* ==== ED666 EBFB:16B6 F_ED666 */
uint F_ED666(void)
 return D_0382 & 0xff;
/* ==== ED678 EBFB:16C8 get_scan_mode */
uint get_scan_mode(void)
 return D_0384 & 0xf;
/* ==== ED68A EBFB:16DA F_ED68A */
uint F_ED68A(void)
 return D_0386 & 0xff;
/* ==== ED69C EBFB:16EC F_ED69C */
uint F_ED69C(void)
 return D_0388 & 0xff;
/* ==== ED6AE EBFB:16FE F_ED6AE */
uint F_ED6AE(void)
 return D_038A & 0xff;
/* ==== ED6C0 EBFB:1710 F_ED6C0 */
uint F_ED6C0(void)
 return D_038C & 0xf;
/* ==== ED6D2 EBFB:1722 get_signal */
uint get_signal(void)
 return st_4F_signal & 0x1f;
/* ==== ED6E4 EBFB:1734 F_ED6E4 */
uint F_ED6E4(void)
 return D_0390 & 0xf;
/* ==== ED6F6 EBFB:1746 F_ED6F6 */
uint F_ED6F6(void)
 return D_0392 & 0xf;
/* ==== ED708 EBFB:1758 F_ED708 */
uint F_ED708(void)
 return D_0394 & 0xff;
/* ==== ED71A EBFB:176A F_ED71A */
uint F_ED71A(void)
 return D_0396 & 0xff;
/* ==== ED72C EBFB:177C F_ED72C */
uint F_ED72C(void)
 return D_0398 & 0xff;
/* ==== ED73E EBFB:178E get_55_options */
uint get_55_options(void)
 return st_55_options & 0xff;
/* ==== ED750 EBFB:17A0 F_ED750 */
uint F_ED750(void)
 return D_039C & 0xff;
/* ==== ED762 EBFB:17B2 F_ED762 */
uint F_ED762(void)
 return D_039E & 0xf;
/* ==== ED774 EBFB:17C4 F_ED774 */
uint F_ED774(void)
 return D_03A0 & 0xff;
/* ==== ED786 EBFB:17D6 get_line_scan_state */
uint get_line_scan_state(void)
 return st_59_line_scan & 0xf;
/* ==== ED798 EBFB:17E8 F_ED798 */
uint F_ED798(void)
 return D_03A4 & 0xff;
/* ==== ED7AA EBFB:17FA F_ED7AA */
undefined2 F_ED7AA(void)
 return 0;
/* ==== ED7B8 EBFB:1808 F_ED7B8 */
uint F_ED7B8(void)
 return st_5C_polarity & 0xf;
/* ==== ED7CA EBFB:181A F_ED7CA */
undefined2 F_ED7CA(void)
 return 1;
/* ==== ED7DA EBFB:182A F_ED7DA */
uint F_ED7DA(void)
 return D_03A8 & 3;
/* ==== ED7EC EBFB:183C F_ED7EC */
undefined2 F_ED7EC(void)
 return 1;
/* ==== ED7FC EBFB:184C F_ED7FC */
uint F_ED7FC(void)
 return D_03AA & 0xff;
/* ==== ED80E EBFB:185E F_ED80E */
uint F_ED80E(void)
 return D_03AC & 0xff;
/* ==== ED820 EBFB:1870 F_ED820 */
uint F_ED820(void)
 return D_03AE & 0xff;
/* ==== ED832 EBFB:1882 F_ED832 */
uint F_ED832(void)
 return D_03B0 & 0xff;
/* ==== ED844 EBFB:1894 F_ED844 */
uint F_ED844(void)
 return D_03B2 & 0xff;
/* ==== ED856 EBFB:18A6 get_gun_kV_option */
uint get_gun_kV_option(void)
 return gun_kV_option & 0xf;
/* ==== ED868 EBFB:18B8 F_ED868 */
undefined2 F_ED868(void)
 return 1;
/* ==== ED878 EBFB:18C8 F_ED878 */
undefined2 F_ED878(void)
 return 1;
/* ==== ED888 EBFB:18D8 F_ED888 */
undefined2 F_ED888(void)
 return 1;
/* ==== ED898 EBFB:18E8 F_ED898 (no caller found) */
undefined2 F_ED898(void)
 return D_041C;
/* ==== ED8A8 EBFB:18F8 F_ED8A8 */
undefined2 F_ED8A8(void)
 return D_041E;
/* ==== ED8B8 EBFB:1908 F_ED8B8 (no caller found) */
undefined2 F_ED8B8(void)
 return D_0420;
/* ==== ED8C8 EBFB:1918 F_ED8C8 */
undefined2 F_ED8C8(void)
 return 1;
/* ==== ED8D8 EBFB:1928 F_ED8D8 */
undefined2 F_ED8D8(void)
 return 1;
/* ==== ED8E8 EBFB:1938 F_ED8E8 */
undefined2 F_ED8E8(void)
 return 1;
/* ==== ED8F8 EBFB:1948 F_ED8F8 */
undefined2 F_ED8F8(void)
 return 1;
/* ==== ED908 EBFB:1958 F_ED908 */
undefined2 F_ED908(void)
 return 1;
/* ==== ED918 EBFB:1968 F_ED918 */
uint F_ED918(void)
 return st_78_zsensor_type & 0xf;
/* ==== ED92A EBFB:197A F_ED92A */
undefined2 F_ED92A(void)
 return 1;
/* ==== ED93A EBFB:198A F_ED93A */
undefined2 F_ED93A(void)
 return 1;
/* ==== ED94A EBFB:199A F_ED94A */
undefined2 F_ED94A(void)
 return 1;
/* ==== ED95A EBFB:19AA F_ED95A */
undefined2 F_ED95A(void)
 return 1;
/* ==== ED96A EBFB:19BA F_ED96A */
undefined2 F_ED96A(void)
 return 1;
/* ==== ED97A EBFB:19CA F_ED97A */
undefined2 F_ED97A(void)
 return 1;
/* ==== ED98A EBFB:19DA F_ED98A */
undefined2 F_ED98A(void)
 return 1;
/* ==== ED99A EBFB:19EA F_ED99A */
uint F_ED99A(void)
 return D_03CC & 0xff;
/* ==== ED9AC EBFB:19FC F_ED9AC */
uint F_ED9AC(void)
 return D_03CE & 0xff;
/* ==== ED9BE EBFB:1A0E F_ED9BE */
uint F_ED9BE(void)
 return D_03D0 & 0xff;
/* ==== ED9D0 EBFB:1A20 F_ED9D0 */
uint F_ED9D0(void)
 return D_03D2 & 0xff;
/* ==== ED9E2 EBFB:1A32 F_ED9E2 */
uint F_ED9E2(void)
 return D_03D4 & 0xff;
/* ==== ED9F4 EBFB:1A44 F_ED9F4 */
uint F_ED9F4(void)
 return D_03D6 & 0xff;
/* ==== EDA06 EBFB:1A56 F_EDA06 */
uint F_EDA06(void)
 return D_03D8 & 0xff;
/* ==== EDA18 EBFB:1A68 F_EDA18 */
uint F_EDA18(void)
 return D_03DA & 0xff;
/* ==== EDA2A EBFB:1A7A F_EDA2A */
undefined2 F_EDA2A(void)
 return D_03DC;
/* ==== EDA3A EBFB:1A8A F_EDA3A */
undefined2 F_EDA3A(void)
 return D_03DE;
/* ==== EDA4A EBFB:1A9A F_EDA4A */
undefined2 F_EDA4A(void)
 return D_03E2;
/* ==== EDA5A EBFB:1AAA F_EDA5A */
undefined2 F_EDA5A(void)
 return D_03E4;
/* ==== EDA6A EBFB:1ABA F_EDA6A */
uint F_EDA6A(void)
 return D_03E6 & 0xff;
/* ==== EDA7C EBFB:1ACC F_EDA7C */
uint F_EDA7C(void)
 return D_03E8 & 0xff;
/* ==== EDA8E EBFB:1ADE F_EDA8E */
uint F_EDA8E(void)
 return D_03EA & 0xff;
/* ==== EDAA0 EBFB:1AF0 F_EDAA0 */
uint F_EDAA0(void)
 return D_03EC & 0xff;
/* ==== EDAB2 EBFB:1B02 F_EDAB2 */
undefined2 F_EDAB2(void)
 return D_03EE;
/* ==== EDAC2 EBFB:1B12 F_EDAC2 */
uint F_EDAC2(void)
 return D_03F0 & 0xff;
/* ==== EDAD4 EBFB:1B24 F_EDAD4 */
uint F_EDAD4(void)
 return D_03F2 & 0xff;
/* ==== EDAE6 EBFB:1B36 F_EDAE6 */
undefined2 F_EDAE6(void)
 return 0;
/* ==== EDAF4 EBFB:1B44 F_EDAF4 */
undefined2 F_EDAF4(void)
 return D_03F4;
/* ==== EDB04 EBFB:1B54 F_EDB04 */
undefined2 F_EDB04(void)
          /* WARNING: Switch is manually overridden */
 switch(0xef700) {
 case 0xedb55:
  return D_03F8;
 case 0xedb5d:
  return D_03FA;
 case 0xedb65:
  return D_03FC;
 case 0xedb6d:
  return D_03FE;
 case 0xedb75:
  return D_0400;
 case 0xedb7d:
  return D_03F6; }
/* ==== EDB86 EBFB:1BD6 F_EDB86 */
undefined2 F_EDB86(void)
          /* WARNING: Switch is manually overridden */
 switch((undefined4)F_E1BF0) {
 case 0xedbd7:
  return D_0404;
 case 0xedbdf:
  return D_0406;
 case 0xedbe7:
  return D_0408;
 case 0xedbef:
  return D_040A;
 case 0xedbf7:
  return D_0410;
 case 0xedbff:
  return D_0402; }
/* ==== EDC08 EBFB:1C58 F_EDC08 */
undefined2 F_EDC08(void)
 return D_040C;
/* ==== EDC18 EBFB:1C68 F_EDC18 */
uint F_EDC18(void)
 return D_041A & 0xf;
/* ==== EDC2A EBFB:1C7A F_EDC2A */
undefined2 F_EDC2A(void)
 return D_040E;
/* ==== EDC3A EBFB:1C8A F_EDC3A */
undefined2 F_EDC3A(void)
 return D_0412;
/* ==== EDC4A EBFB:1C9A F_EDC4A */
undefined2 F_EDC4A(void)
 return 0;
/* ==== EDC58 EBFB:1CA8 F_EDC58 */
undefined2 F_EDC58(void)
 return 0;
/* ==== EDC66 EBFB:1CB6 F_EDC66 */
undefined2 F_EDC66(void)
 return 0;
/* ==== EDC74 EBFB:1CC4 F_EDC74 */
undefined2 F_EDC74(void)
 return 0;
/* ==== EDC82 EBFB:1CD2 F_EDC82 */
undefined2 F_EDC82(void)
 return 0;
/* ==== EDC90 EBFB:1CE0 F_EDC90 */
undefined2 F_EDC90(void)
 return D_0416;
/* ==== EDCA0 EBFB:1CF0 F_EDCA0 */
undefined2 F_EDCA0(void)
 return 0x40;
/* ==== EDCAC EBFB:1CFC F_EDCAC */
undefined2 F_EDCAC(void)
 return 0x40;
/* ==== EDCB8 EBFB:1D08 F_EDCB8 */
undefined2 F_EDCB8(void)
 return 0x40;
/* ==== EDCC4 EBFB:1D14 F_EDCC4 (no caller found) */
undefined2 F_EDCC4(void)
 return 0x40;
/* ==== EDCD0 EBFB:1D20 F_EDCD0 (no caller found) */
undefined2 F_EDCD0(void)
 return 0x40;
/* ==== EDCDC EBFB:1D2C F_EDCDC (no caller found) */
undefined2 F_EDCDC(void)
 return 0x40;
/* ==== EDCE8 EBFB:1D38 F_EDCE8 (no caller found) */
undefined2 F_EDCE8(void)
 return 0x40;
/* ==== EDCF4 EBFB:1D44 F_EDCF4 (no caller found) */
undefined2 F_EDCF4(void)
 return 0x40;
/* ==== EDD00 EBFB:1D50 F_EDD00 (no caller found) */
undefined2 F_EDD00(void)
 return 0x40;
/* ==== EDD0C EBFB:1D5C F_EDD0C (no caller found) */
undefined2 F_EDD0C(void)
 return 0x40;
/* ==== EDD18 EBFB:1D68 F_EDD18 (no caller found) */
undefined2 F_EDD18(void)
 return 0x40;
/* ==== EDD24 EBFB:1D74 F_EDD24 (no caller found) */
undefined2 F_EDD24(void)
 return 0x40;
/* ==== EDD30 EBFB:1D80 F_EDD30 (no caller found) */
undefined2 F_EDD30(void)
 return 0x40;
/* ==== EDD3C EBFB:1D8C F_EDD3C (no caller found) */
undefined2 F_EDD3C(void)
 return 0x40;
/* ==== EDD48 EBFB:1D98 F_EDD48 (no caller found) */
undefined2 F_EDD48(void)
 return 0x40;
/* ==== EDD54 EBFB:1DA4 F_EDD54 */
undefined2 F_EDD54(void)
 return 0x40;
/* ==== EDD60 EBFB:1DB0 F_EDD60 */
undefined2 F_EDD60(void)
 return 0x40;
/* ==== EDD6C EBFB:1DBC F_EDD6C */
undefined2 F_EDD6C(void)
 return 0x40;
/* ==== EDD78 EBFB:1DC8 F_EDD78 (no caller found) */
undefined2 F_EDD78(void)
 return 0x40;
/* ==== EDD84 EBFB:1DD4 F_EDD84 (no caller found) */
undefined2 F_EDD84(void)
 return 0x40;
/* ==== EDD90 EBFB:1DE0 F_EDD90 (no caller found) */
undefined2 F_EDD90(void)
 return 0x40;
/* ==== EDD9C EBFB:1DEC F_EDD9C (no caller found) */
undefined2 F_EDD9C(void)
 return 0x40;
/* ==== EDDA8 EBFB:1DF8 F_EDDA8 */
undefined2 F_EDDA8(void)
 return 0x40;
/* ==== EDDB4 EBFB:1E04 F_EDDB4 */
undefined2 F_EDDB4(void)
 return 0x40;
/* ==== EDDC0 EBFB:1E10 F_EDDC0 */
undefined2 F_EDDC0(void)
 return 0x40;
/* ==== EDDCC EBFB:1E1C F_EDDCC */
undefined2 F_EDDCC(void)
 return 0x40;
/* ==== EDDD8 EDDD:0008 report_calibration */
void report_calibration(void)
 
 if (D_08F0 == 0) {
  working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3),in_stack_0000fff2);
  F_FABDA(in_stack_0000fff2,in_stack_0000fff4);
  uVar2 = fp_to_int();
  send_2_words(0x87,(char)uVar2);
  uVar1 = get_video_zero();
  send_2_words(0x87,(char)uVar1);
  D_08F0 = 0x46;
  return; }
 D_08F0 = D_08F0 + -1;
 return;
/* ==== EDE44 EDDD:0074 set_video_zero */
void set_video_zero(undefined2 param_1)
 video_zero = param_1;
 return;
/* ==== EDE56 EDDD:0086 get_video_zero */
undefined2 get_video_zero(void)
 return video_zero;
/* ==== EDE66 EDDD:0096 F_EDE66 */
void F_EDE66(undefined1 param_1)
 video_dac_offset = param_1;
 return;
/* ==== EDE78 EDDD:00A8 F_EDE78 */
undefined1 F_EDE78(void)
 return video_dac_offset;
/* ==== EDE88 EDDD:00B8 F_EDE88 */
void F_EDE88(undefined1 param_1)
 video_dac_gain = param_1;
 return;
/* ==== EDE9A EDDD:00CA F_EDE9A */
undefined1 F_EDE9A(void)
 return video_dac_gain;
/* ==== EDEAA EDDD:00DA F_EDEAA */
void F_EDEAA(undefined1 param_1)
 z_dac_offset = param_1;
 return;
/* ==== EDEBC EDDD:00EC F_EDEBC */
undefined1 F_EDEBC(void)
 return z_dac_offset;
/* ==== EDECC EDDD:00FC F_EDECC */
void F_EDECC(undefined1 param_1)
 z_dac_gain = param_1;
 return;
/* ==== EDEDE EDDD:010E F_EDEDE */
undefined1 F_EDEDE(void)
 return z_dac_gain;
/* ==== EDEEE EDDD:011E measure_video_zero */
void measure_video_zero(void)
 
 local_6 = 0;
 local_4 = 0;
 F_E225C();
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
  F_E225C();
  set_video_adc_dacs();
  set_scan_pattern(0xba);
  if (param_2._1_1_ == '\x01') {
   out(0x10,(u8)param_2);
   F_EDE88((u8)param_2); }
  else {
   if (param_2._1_1_ != '\0') {
    return 0; }
   out(0x12,(u8)param_2);
   F_EDE66((u8)param_2); }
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
  F_EA44E();
  F_EA460();
  set_scan_pattern(0);
  local_4 = (uint)param_2._1_1_ * 0x100 + (param_2 & 0xff);
  if (param_2._1_1_ == 1) {
   out(0x10,(u8)param_2);
   F_EDECC((u8)param_2); }
  else {
   if (param_2._1_1_ != 0) {
    return 0; }
   out(0x12,(u8)param_2);
   F_EDEAA((u8)param_2); }
  local_9 = -1;
  while (local_9 != '\0') {
   local_9 = send_2_words(0x85,(char)local_4); }
  puVar2 = (uint *)C22(0x40,local_e);
  sample_zsensor(puVar2);
  working_distance_mm((uint *)C22(unaff_SS,local_e + -3),(uint *)puVar2);
  F_FABDA((uint *)puVar2,(int)((ulong)puVar2 >> 0x10));
  uVar1 = fp_to_int();
  local_8 = (u16)uVar1;
  local_9 = -1;
  while (local_9 != '\0') {
   local_9 = send_2_words(0x87,(char)local_8); } }
 return 0;
/* ==== EE17A EDDD:03AA F_EE17A */
undefined1 F_EE17A(void)
 return D_08F2;
/* ==== EE18A EDDD:03BA F_EE18A */
void F_EE18A(undefined2 param_1,undefined2 param_2)
 if (param_2._1_1_ == '\0') {
  F_EE892(4,0xe060);
  D_08F2 = 1;
  return; }
 if (param_2._1_1_ == '\x01') {
  stop_timeout();
  D_08F2 = 0;
  return; }
 return;
/* ==== EE1C8 EDDD:03F8 F_EE1C8 */
void F_EE1C8(undefined2 param_1,uint param_2,undefined1 param_3,undefined1 param_4)
 
 if ((param_2 & 0xff00) == 0) {
  iVar1 = (int)(param_2 & 0xff) >> 4;
  *(u8 *)(iVar1 * 3 + (uint)((byte)param_2 & 0xf) + 0x47ea) = param_3;
  *(u8 *)(iVar1 * 3 + (uint)((byte)param_2 & 0xf) + 0x47f4) = param_4;
  D_47FE = param_3;
  D_4808 = param_4; }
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
 uVar1 = F_ED99A();
 working_distance_mm((u16 *)C22(unaff_SS,local_10 + -3),puVar4);
 F_FABDA(puVar4,uVar5);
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
/* ==== EE43E EDDD:066E F_EE43E */
/* WARNING: Removing unreachable block (ram,0x000ee4f6) */
ulong near F_EE43E(void)
 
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
  if ((D_46F2 == 0) && (D_46F0 < 8)) {
   local_8 = 0;
   local_6 = 0; }
  else {
   iVar4 = 3;
   local_8 = D_46F0;
   local_6 = D_46F2;
   do {
    uVar3 = local_6 & 1;
    local_6 = local_6 >> 1;
    local_8 = (uint)(CONCAT12(uVar3 != 0,local_8) >> 1);
    iVar4 = iVar4 + -1; } while (iVar4 != 0); } }
 release_io_bus();
 send_scan_speed();
 return C22(local_6 >> 2,local_8 >> 2) & 0xffff00ff;
/* ==== EE67A EDDD:08AA F_EE67A */
ulong near F_EE67A(void)
 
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
 
 F_EE43E();
 uVar1 = F_EE67A();
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x8f,(char)uVar1); }
 return;
/* ==== EE7B6 EDDD:09E6 F_EE7B6 (no caller found) */
void F_EE7B6(void)
 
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
/* ==== EE82C EE82:000C F_EE82C */
void F_EE82C(undefined2 param_1)
 D_08F4 = param_1;
 return;
/* ==== EE83E EE82:001E timeout_running */
undefined2 timeout_running(void)
 return D_08F4;
/* ==== EE84E EE82:002E start_timeout */
uint start_timeout(undefined2 param_1,undefined2 param_2,undefined2 param_3)
 
 F_EE82C(param_3);
 F_E03CE(0xc3,0x50);
 vec_F8_off = param_1;
 vec_F8_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffe;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE892 EE82:0072 F_EE892 */
uint F_EE892(undefined2 param_1,undefined2 param_2)
 
 F_E03CE(0xc3,0x50);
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
/* ==== EE8F1 EE82:00D1 F_EE8F1 */
uint F_EE8F1(undefined2 param_1,undefined2 param_2)
 
 F_E03F0(0xc3,0x50);
 vec_FA_off = param_1;
 vec_FA_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffb;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE92D EE82:010D F_EE92D */
byte F_EE92D(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 4);
 return bVar1 | 4;
/* ==== EE950 EE95:0000 report_contrast_brightness */
void report_contrast_brightness(void)
 
 if (D_0942 == 0) {
  uVar1 = F_EEDC0();
  iVar2 = F_EEC7E();
  send_2_words((char)uVar1,(char)iVar2);
  D_0942 = 0x46;
  return; }
 D_0942 = D_0942 + -1;
 return;
/* ==== EE996 EE82:0176 F_EE996 (no caller found) */
undefined2 F_EE996(void)
 
 set_sample_clock(0,0xfa);
 F_E225C();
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
 mean_peak_to_peak((uint *)&D_4812,0x40,0x400,0x40,(undefined *)0x4fe);
 return D_4812;
/* ==== EEA30 EE95:00E0 F_EEA30 */
undefined2 F_EEA30(void)
 
 set_sample_clock(0,0xfa);
 F_E225C();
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
 F_E4FD1((uint *)&D_4818,0x40,0x400,(undefined *)0x4fe);
 return D_4818;
/* ==== EEAC6 EE95:0176 F_EEAC6 */
undefined2 F_EEAC6(void)
 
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
 F_E225C();
 get_message(local_2a,0x40);
 puVar4 = local_2a;
 puVar5 = auStackY_162 + 0x81;
 COPYWORDS(0x14);
 dispatch_message(in_stack_0000ffa0,in_stack_0000ffa2);
 average_level((uint *)&D_481E,0x40,0x200,(undefined *)0x586);
 return D_481E;
/* ==== EEB66 EE95:0216 idle_contrast */
void idle_contrast(void)
 
 D_0944 = F_EEA30();
 if ((in_DX == 0) && (D_0944 < 0x200)) {
  D_0944 = 0;
  return; }
 iVar2 = 9;
 do {
  uVar1 = in_DX & 1;
  in_DX = in_DX >> 1;
  D_0944 = (uint)(CONCAT12(uVar1 != 0,D_0944) >> 1);
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return;
/* ==== EEBB6 EE95:0266 idle_brightness */
void idle_brightness(void)
 
 D_0946 = F_EEAC6();
 if ((in_DX == 0) && (D_0946 < 0x200)) {
  D_0946 = 0;
  return; }
 iVar2 = 9;
 do {
  uVar1 = in_DX & 1;
  in_DX = in_DX >> 1;
  D_0946 = (uint)(CONCAT12(uVar1 != 0,D_0946) >> 1);
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return;
/* ==== EEC06 EE95:02B6 F_EEC06 (no caller found) */
undefined2 F_EEC06(void)
 return D_0944;
/* ==== EEC16 EE95:02C6 F_EEC16 (no caller found) */
uint F_EEC16(void)
 
 if ((D_0946 & 0xf0) < 0x81) {
  local_4 = D_0946 >> 4 & 0xf;
  if (7 < local_4) {
   local_4 = local_4 - 8;
   goto LAB_e000_ec73; } }
 else {
  if (0xf8 < D_0946) {
   local_4 = 0xf8;
   goto LAB_e000_ec73; }
  local_4 = D_0946 >> 4 & 0xf; }
 local_4 = 8 - local_4;
LAB_e000_ec73:
 return local_4 & 0xff;
/* ==== EEC7E EE95:032E F_EEC7E */
int F_EEC7E(void)
 
 if (D_092C < D_0946) {
  if (D_092E < D_0946) {
   if (D_0930 < D_0946) {
    if (D_0932 < D_0946) {
     if (D_0934 < D_0946) {
      if (D_0936 < D_0946) {
       if (D_0938 < D_0946) {
        if (D_093A < D_0946) {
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
 else if (D_091C < D_0946) {
  if (D_091E < D_0946) {
   if (D_0920 < D_0946) {
    if (D_0922 < D_0946) {
     if (D_0924 < D_0946) {
      if (D_0926 < D_0946) {
       if (D_0928 < D_0946) {
        if (D_092A < D_0946) {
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
/* ==== EEDC0 EE95:0470 F_EEDC0 */
undefined2 F_EEDC0(void)
 
 if (D_0944 < D_0908) {
  if (D_0944 < D_0906) {
   if (D_0944 < D_0904) {
    if (D_0944 < D_0902) {
     if (D_0944 < D_0900) {
      if (D_0944 < D_08FE) {
       if (D_0944 < D_08FC) {
        if (D_0944 < D_08FA) {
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
 else if (D_0944 < D_0918) {
  if (D_0944 < D_0916) {
   if (D_0944 < D_0914) {
    if (D_0944 < D_0912) {
     if (D_0944 < D_0910) {
      if (D_0944 < D_090E) {
       if (D_0944 < D_090C) {
        if (D_0944 < D_090A) {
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
/* ==== EEEF8 EE95:05A8 F_EEEF8 */
int F_EEEF8(uint param_1,uint param_2)
 if (param_1 < param_2) {
  param_1 = 0; }
 else {
  param_1 = param_1 - param_2; }
 return param_1;
/* ==== EEF1C EE95:05CC F_EEF1C */
uint F_EEF1C(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfe < param_1) {
  param_1 = 0xff; }
 return param_1;
/* ==== EEF3E EE95:05EE F_EEF3E */
uint F_EEF3E(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0x80 < param_1) {
  param_1 = 0x80; }
 return param_1;
/* ==== EEF60 EE95:0610 F_EEF60 */
int F_EEF60(uint param_1,uint param_2)
 if ((param_1 < param_2) || (param_1 = param_1 - param_2, param_1 == 0)) {
  param_1 = 1; }
 return param_1;
/* ==== EEF88 EE95:0638 F_EEF88 */
void F_EEF88(uint param_1)
 
 if (param_1 < 9) {
  iVar1 = param_1 * 0xb;
  D_091C = F_EEF1C(0x14,iVar1);
  D_091E = F_EEF1C(0x20,iVar1);
  D_0920 = F_EEF1C(0x2c,iVar1);
  D_0922 = F_EEF1C(0x38,iVar1);
  D_0924 = F_EEF1C(0x44,iVar1);
  D_0926 = F_EEF1C(0x50,iVar1);
  D_0928 = F_EEF1C(0x5c,iVar1);
  D_092A = F_EEF1C(0x68,iVar1);
  D_092C = F_EEF1C(0x74,iVar1);
  D_092E = F_EEF1C(0x80,iVar1);
  D_0930 = F_EEF1C(0x8c,iVar1);
  D_0932 = F_EEF1C(0x98,iVar1);
  D_0934 = F_EEF1C(0xa4,iVar1);
  D_0936 = F_EEF1C(0xb0,iVar1);
  D_0938 = F_EEF1C(0xbc,iVar1);
  D_093A = F_EEF1C(200,iVar1);
  D_093C = F_EEF1C(0xd4,iVar1);
  D_093E = F_EEF1C(0xe0,iVar1);
  D_0940 = F_EEF1C(0xec,iVar1); }
 else {
  uVar2 = (0x100 - param_1) * 0xb;
  D_091C = F_EEEF8(0x14,uVar2);
  D_091E = F_EEEF8(0x20,uVar2);
  D_0920 = F_EEEF8(0x2c,uVar2);
  D_0922 = F_EEEF8(0x38,uVar2);
  D_0924 = F_EEEF8(0x44,uVar2);
  D_0926 = F_EEEF8(0x50,uVar2);
  D_0928 = F_EEEF8(0x5c,uVar2);
  D_092A = F_EEEF8(0x68,uVar2);
  D_092C = F_EEEF8(0x74,uVar2);
  D_092E = F_EEEF8(0x80,uVar2);
  D_0930 = F_EEEF8(0x8c,uVar2);
  D_0932 = F_EEEF8(0x98,uVar2);
  D_0934 = F_EEEF8(0xa4,uVar2);
  D_0936 = F_EEEF8(0xb0,uVar2);
  D_0938 = F_EEEF8(0xbc,uVar2);
  D_093A = F_EEEF8(200,uVar2);
  D_093C = F_EEEF8(0xd4,uVar2);
  D_093E = F_EEEF8(0xe0,uVar2);
  D_0940 = F_EEEF8(0xec,uVar2); }
 return;
/* ==== EF1D8 EE95:0888 F_EF1D8 */
void F_EF1D8(uint param_1)
 
 if (param_1 < 9) {
  uVar1 = param_1 << 1;
  D_08F6 = F_EEF60(3,uVar1);
  D_08F8 = F_EEF60(4,uVar1);
  D_08FA = F_EEF60(5,uVar1);
  D_08FC = F_EEF60(6,uVar1);
  D_08FE = F_EEF60(7,uVar1);
  D_0900 = F_EEF60(8,uVar1);
  D_0902 = F_EEF60(9,uVar1);
  D_0904 = F_EEF60(0xb,uVar1);
  D_0906 = F_EEF60(0xd,uVar1);
  D_0908 = F_EEF60(0xe,uVar1);
  D_090A = F_EEF60(0x10,uVar1);
  D_090C = F_EEF60(0x12,uVar1);
  D_090E = F_EEF60(0x15,uVar1);
  D_0910 = F_EEF60(0x18,uVar1);
  D_0912 = F_EEF60(0x1b,uVar1);
  D_0914 = F_EEF60(0x1e,uVar1);
  D_0916 = F_EEF60(0x22,uVar1);
  D_0918 = F_EEF60(0x26,uVar1);
  D_091A = F_EEF60(0x29,uVar1); }
 else {
  iVar2 = (0x100 - param_1) * 2;
  D_08F6 = F_EEF3E(3,iVar2);
  D_08F8 = F_EEF3E(4,iVar2);
  D_08FA = F_EEF3E(5,iVar2);
  D_08FC = F_EEF3E(6,iVar2);
  D_08FE = F_EEF3E(7,iVar2);
  D_0900 = F_EEF3E(8,iVar2);
  D_0902 = F_EEF3E(9,iVar2);
  D_0904 = F_EEF3E(0xb,iVar2);
  D_0906 = F_EEF3E(0xd,iVar2);
  D_0908 = F_EEF3E(0xe,iVar2);
  D_090A = F_EEF3E(0x10,iVar2);
  D_090C = F_EEF3E(0x12,iVar2);
  D_090E = F_EEF3E(0x15,iVar2);
  D_0910 = F_EEF3E(0x18,iVar2);
  D_0912 = F_EEF3E(0x1b,iVar2);
  D_0914 = F_EEF3E(0x1e,iVar2);
  D_0916 = F_EEF3E(0x22,iVar2);
  D_0918 = F_EEF3E(0x26,iVar2);
  D_091A = F_EEF3E(0x29,iVar2); }
 return;
/* ==== EF424 EE95:0AD4 svc_1E0C_report_scale */
void svc_1E0C_report_scale(undefined2 param_1,uint param_2)
 
 D_0948 = param_2;
 F_EF1D8(param_2 & 0xff);
 F_EEF88(param_2 >> 8);
 local_d = -1;
 while (local_d != '\0') {
  local_d = send_2_words(0x8c,(char)D_0948); }
 return;
/* ==== EF496 EE95:0B46 F_EF496 (no caller found) */
undefined2 F_EF496(void)
 return D_0948;
/* ==== EF4A6 EF4A:0006 F_EF4A6 */
void near F_EF4A6(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x32)) {
  case 0xef507:
   F_F1B26();
   return;
  case 0xef511:
   F_E3BF2(0x800);
   F_E3CE6(1);
   set_gain(0x800);
   return;
  case 0xef534:
   F_F1A9E();
   return;
  case 0xef53e:
   quick_contrast_DC(); } }
 return;
/* ==== EF548 EF4A:00A8 F_EF548 */
void near F_EF548(void)
 
 uVar1 = get_signal();
 if (uVar1 < 0x18) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0xce)) {
  case 0xef5a0:
   F_F1ABA();
   return;
  case 0xef5aa:
   auto_contrast_brightness(); } }
 return;
/* ==== EF5B4 EF4A:0114 F_EF5B4 */
void F_EF5B4(void)
 F_EF4A6();
 auto_focus_by_signal();
 F_EF548();
 return;
/* ==== EF5D4 EF4A:0134 F_EF5D4 */
void F_EF5D4(void)
 F_EF4A6();
 auto_stigmator();
 F_EF548();
 return;
/* ==== EF5EC EF4A:014C F_EF5EC */
void F_EF5EC(void)
 
 uVar1 = stig_default_for_kV_WD();
 set_stig_X(uVar1);
 set_stig_Y(in_DX);
 delay_1000(2);
 auto_focus_by_signal();
 auto_stigmator();
 scan_auto_AC();
 F_EB67A();
 send_AFC();
 return;
/* ==== EF646 EF4A:01A6 F_EF646 */
void F_EF646(void)
 
 F_EF4A6();
 uVar2 = xo_DX;
 uVar1 = stig_default_for_kV_WD();
 set_stig_X(uVar1);
 set_stig_Y(uVar2);
 delay_1000(2);
 auto_focus_by_signal();
 auto_stigmator();
 F_EF548();
 scan_auto_AC();
 F_EB67A();
 send_AFC();
 return;
/* ==== EF69E EF4A:01FE F_EF69E (no caller found) */
void F_EF69E(void)
 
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
 
 uVar4 = F_ED364();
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
  get_message((uint *)&D_4824,0x40);
  puVar8 = auStackY_138 + 0x81;
  puVar7 = (u16 *)&D_4824;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ffca,in_stack_0000ffcc); } while ((D_4824 != 0x4702) && (iVar6 = timeout_running(), iVar6 != 0));
 stop_timeout();
 delay_1000(7);
 uVar5 = request_io_bus();
 if ((((char)uVar5 == '\x01') && (uVar4 = get_HT_state(), uVar4 == 4)) &&
  ((iVar6 = get_kV_change_mode(), iVar6 != 0 || (uVar4 = get_kV_change_state(), uVar4 != 4)))) {
  send_started(0x5f04);
  run_auto_function(local_6);
  F_E07E8(); }
 cVar3 = F_EE17A();
 if (cVar3 != '\0') {
  F_EE892(4,0xe060); }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5f02);
 return;
/* ==== EF830 EF4A:0390 F_EF830 */
void F_EF830(void)
 
 start_timeout(0xfa,0xe060,0xfa);
 do {
  get_message((uint *)&D_4824,0x40);
  puVar8 = auStackY_13a + 0x81;
  puVar7 = (u16 *)&D_4824;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ffc8,in_stack_0000ffca);
  if (D_4824 == 0x4702) break;
  iVar6 = timeout_running(); } while (iVar6 != 0);
 stop_timeout();
 delay_1000(5);
 F_ED364();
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
   F_E07E8(); } }
LAB_e000_f8f8:
 cVar3 = F_EE17A();
 if (cVar3 != '\0') {
  F_EE892(4,0xe060); }
 release_io_bus();
 send_scan_speed();
 send_finished(0x5f02);
 return;
/* ==== EF92E EF4A:048E F_EF92E */
void F_EF92E(void)
 
 uVar1 = F_ED364();
 uVar1 = uVar1 & 0xc;
 uVar2 = get_HT_state();
 if ((uVar2 == 4) && (uVar1 != 0)) {
  if ((uVar1 == 0xc) || (uVar1 == 4)) {
   after_kv_change();
   return; }
  if (uVar1 == 8) {
   F_EF830(); } }
 return;
/* ==== EF980 EF4A:04E0 cmd_5E_chain */
void cmd_5E_chain(void)
 
 local_6 = 0;
 uVar1 = F_ED364();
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
  F_E07E8(); }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5e02);
 return;
/* ==== EFA1E EF4A:057E F_EFA1E (no caller found) */
void near F_EFA1E(void)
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
 uVar4 = F_E3468(uVar3,uVar2,uVar1,local_a,uVar4,uVar5);
 uVar3 = 0;
 uVar1 = clamp_OL_666_FFF(0xfff);
 uVar2 = clamp_OL_666_FFF(0x666);
 keep_focus_curve(uVar2,uVar1,local_8,uVar4,uVar3);
 delay_1000(2);
 return;
/* ==== EFAFE EFA1:00EE F_EFAFE */
void F_EFAFE(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0);
 local_14 = get_OL();
 uVar8 = 0xe9db;
 puVar7 = (u16 *)0xfb3f;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_18 + -6),puVar7);
 F_FABDA(puVar7,uVar8);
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
 uVar8 = F_E3432(uVar5,uVar4,iVar1,local_a,uVar8,uVar9);
 uVar4 = 0;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 keep_focus_curve(uVar2,uVar3,local_8,uVar8,uVar4);
 delay_100(3);
 return;
/* ==== EFCD0 EFA1:02C0 F_EFCD0 */
void F_EFCD0(void)
 
 set_sample_clock(0,0x50);
 set_scan_pattern(0);
 local_1a = get_OL();
 uVar9 = 0xe9db;
 puVar8 = (u16 *)0xfd23;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_1e + -3),puVar8);
 F_FABDA(puVar8,uVar9);
 uVar6 = fp_to_int();
 uVar2 = (uint)uVar6;
 if ((uVar2 == 0) || (7 < uVar2)) {
  if ((uVar2 < 8) || (0xd < uVar2)) {
   if ((uVar2 < 0xe) || (0x16 < uVar2)) {
    if ((uVar2 < 0x17) || (0x19 < uVar2)) {
     if ((uVar2 < 0x1a) || (0x27 < uVar2)) {
      F_E1F3C();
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
 uVar9 = F_E3432(uVar5,uVar4,iVar1,local_a,(int)uVar7,(int)((ulong)uVar7 >> 0x10));
 uVar4 = 0;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 keep_focus_curve(uVar2,uVar3,local_8,uVar9,uVar4);
 delay_100(3);
 return;
/* ==== EFEF4 EFA1:04E4 F_EFEF4 */
void F_EFEF4(void)
 
 uVar9 = 0x50;
 puVar8 = (u16 *)0x0;
 set_sample_clock(0,0x50);
 set_scan_pattern(0);
 working_distance_mm((u16 *)C22(unaff_SS,local_1c + -3),puVar8);
 F_FABDA(puVar8,uVar9);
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
  uVar9 = F_E3432(uVar5,uVar4,iVar1,local_a,uVar9,uVar7);
  uVar4 = 0;
  uVar3 = clamp_OL_666_FFF(uVar3);
  uVar2 = clamp_OL_666_FFF(uVar2);
  keep_focus_curve(uVar2,uVar3,local_8,uVar9,uVar4);
  delay_100(3);
  return; }
 F_E1F3C();
 return;
/* ==== F0040 EFA1:0630 F_F0040 */
void F_F0040(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = get_OL();
 uVar8 = 0xe9db;
 puVar7 = (u16 *)&D_008C;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_1c + -6),puVar7);
 F_FABDA(puVar7,uVar8);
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
 uVar8 = F_E3432(uVar5,uVar4,iVar1,local_a,uVar8,uVar9);
 uVar4 = 0;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 keep_focus_curve(uVar2,uVar3,local_8,uVar8,uVar4);
 delay_100(3);
 return;
/* ==== F023A EFA1:082A F_F023A */
void F_F023A(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = get_OL();
 uVar8 = 0xe9db;
 puVar7 = (u16 *)0x286;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_1c + -6),puVar7);
 F_FABDA(puVar7,uVar8);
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
 uVar8 = F_E3432(uVar5,uVar4,iVar1,local_a,uVar8,uVar9);
 uVar4 = 0;
 uVar3 = clamp_OL_666_FFF(uVar3);
 uVar2 = clamp_OL_666_FFF(uVar2);
 keep_focus_curve(uVar2,uVar3,local_8,uVar8,uVar4);
 delay_100(3);
 return;
/* ==== F0434 F043:0004 F_F0434 */
int F_F0434(uint param_1,uint param_2)
 if (param_1 < param_2) {
  return 0; }
 return param_1 - param_2;
/* ==== F0456 F043:0026 F_F0456 */
uint F_F0456(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== F0478 F043:0048 F_F0478 */
undefined2 F_F0478(void)
 return D_094A;
/* ==== F0488 F043:0058 F_F0488 */
void F_F0488(uint param_1)
 
 D_4E78 = 0;
 D_4E7A = 0;
 D_4E7C = 0;
 D_4E7E = 0;
 D_094A = param_1;
 D_094C = param_1;
 D_094E = 0;
 uVar3 = F_ED7B8();
 F_ED562((u16 *)0x4e4c,0x40);
 bVar1 = F_E3D2A();
 bVar2 = F_E3D2A();
 if ((bVar1 & 4) == 0) {
  uVar7 = *(uint *)((bVar2 & 3) * 2 + 0x4e4c); }
 else {
  D_4E7A = (int)D_4E58 >> 0xf;
  D_4E78 = D_4E58;
  D_4E7E = D_4E5A >> 0xf;
  D_4E7C = D_4E5A;
  if (uVar3 == 2) {
   D_094C = ~D_094C & 0xfff;
   D_094E = 0; }
  iVar8 = 0;
  uVar7 = 0x600;
  uVar6 = F_FB0E8(0xb00 - D_094C,-(uint)(0xb00 < D_094C) - D_094E);
  iVar4 = (int)((ulong)uVar6 >> 0x10);
  uVar7 = F_FAEBA(uVar7,iVar8);
  bVar5 = CARRY2(D_094C,D_4E78 - uVar7);
  D_094C = D_094C + (D_4E78 - uVar7);
  D_094E =
    D_094E + ((D_4E7A - iVar4) - (uint)(D_4E78 < uVar7)) + (uint)bVar5;
  if (D_094E < 0) {
   D_094C = 0;
   D_094E = 0; }
  else if ((SBORROW2(0,D_094E) != SBORROW2(-D_094E,(uint)(0xfff < D_094C)))
      != (int)(-D_094E - (uint)(0xfff < D_094C)) < 0) {
   D_094C = 0xfff;
   D_094E = 0; }
  if (uVar3 == 2) {
   D_094C = ~D_094C & 0xfff;
   D_094E = 0; }
  uVar7 = *(uint *)((bVar2 & 3) * 2 + 0x4e4c);
  bVar5 = CARRY2(D_094C,uVar7);
  D_094C = D_094C + uVar7;
  D_094E = D_094E + ((int)uVar7 >> 0xf) + (uint)bVar5;
  uVar7 = get_signal();
  if (uVar7 != 4) goto LAB_f000_0603;
  uVar7 = F_EDC18();
  uVar7 = *(uint *)(uVar7 * 2 + 0x4e64); }
 bVar5 = CARRY2(D_094C,uVar7);
 D_094C = D_094C + uVar7;
 D_094E = D_094E + ((int)uVar7 >> 0xf) + (uint)bVar5;
LAB_f000_0603:
 if (D_094E < 0) {
  D_094C = 0;
  D_094E = 0; }
 else if ((SBORROW2(0,D_094E) != SBORROW2(-D_094E,(uint)(0xfff < D_094C))) !=
     (int)(-D_094E - (uint)(0xfff < D_094C)) < 0) {
  D_094C = 0xfff;
  D_094E = 0; }
 if (uVar3 == 2) {
  D_094C = ~D_094C & 0xfff;
  D_094E = 0; }
 F_E3C98(D_094C);
 return;
/* ==== F0658 F043:0228 F_F0658 */
int near F_F0658(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 local_4 = param_1;
 F_F0488(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) break;
  delay_10(5);
  F_F0488(local_4);
  average_level((uint *)&D_4E80,0x40,param_4,(undefined *)(u16 *)&D_0048);
  iVar2 = F_F0478();
  D_4E84 = iVar2 - param_3;
  if ((D_4E82 == 0) && (D_4E80 < param_4)) {
   D_4E80 = 0;
   D_4E82 = 0; }
  else {
   F_FB050(); }
  iVar2 = get_curve_pass();
  uVar1 = D_4E82;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x1bb6) = D_4E80;
   *(uint *)(local_6 * 4 + 0x1bb8) = uVar1; }
  else {
   *(uint *)((undefined *)&D_27B6 + local_6 * 4) = D_4E80;
   *(uint *)((undefined *)&D_27B8 + local_6 * 4) = uVar1; }
  local_6 = local_6 + 1;
  if ((D_4E82 <= D_0052) &&
   ((D_4E82 != D_0052 || (D_4E80 <= target_average)))) {
   F_F0488(D_4E84);
   keep_result(D_4E84,0,D_4E80,D_4E82);
   return local_6; } }
 iVar2 = FUN_f000_0788();
 return iVar2;
/* ==== F07BE F043:038E F_F07BE */
int near F_F07BE(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 local_4 = param_1;
 F_F0488(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar1 = sampling_done(); } while (iVar1 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) break;
  delay_10(5);
  F_F0488(local_4);
  average_level((uint *)&D_4E86,0x40,param_4,(undefined *)(u16 *)&D_0048);
  iVar1 = F_F0478();
  D_4E8A = iVar1 - param_3;
  if ((D_4E88 == 0) && (D_4E86 < param_4)) {
   D_4E86 = 0;
   D_4E88 = 0; }
  else {
   F_FB050(); }
  iVar1 = get_curve_pass();
  uVar2 = D_4E88;
  if (iVar1 == 0) {
   *(uint *)(local_6 * 4 + 0x1bb6) = D_4E86;
   *(uint *)(local_6 * 4 + 0x1bb8) = uVar2; }
  else {
   *(uint *)((undefined *)&D_27B6 + local_6 * 4) = D_4E86;
   *(uint *)((undefined *)&D_27B8 + local_6 * 4) = uVar2; }
  local_6 = local_6 + 1;
  if ((D_4E88 <= D_0052) &&
   ((D_4E88 != D_0052 || (D_4E86 <= target_average)))) {
   F_F0488(D_4E8A);
   uVar2 = D_4E8A;
LAB_f000_0912:
   keep_result(uVar2,0,D_4E86,D_4E88);
   return local_6; } }
 local_6 = -1;
 F_F0488(local_4 - param_3);
 uVar2 = local_4 - param_3;
 goto LAB_f000_0912;
/* ==== F0924 F043:04F4 F_F0924 */
uint near F_F0924(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 F_F0488(param_1 + local_6 >> 1);
 delay_1000(2);
 while ((local_4 <= local_6 && (local_c < 0x14))) {
  uVar1 = local_4 + local_6 >> 1;
  F_F0488(uVar1);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&D_4E8C,0x40,param_3,(undefined *)(u16 *)&D_0048);
  if ((D_4E8E == 0) && (D_4E8C < param_3)) {
   D_4E8C = param_3;
   D_4E8E = 0; }
  iVar2 = get_curve_pass();
  if (iVar2 == 0) {
   uVar4 = D_4E8E;
   uVar3 = F_FAF4F(param_3,0);
   *(uint *)(local_c * 4 + 0x1bb6) = uVar3;
   *(uint *)(local_c * 4 + 0x1bb8) = uVar4; }
  else {
   uVar4 = D_4E8E;
   uVar3 = F_FAF4F(param_3,0);
   *(uint *)((undefined *)&D_27B6 + local_c * 4) = uVar3;
   *(uint *)((undefined *)&D_27B8 + local_c * 4) = uVar4; }
  local_c = local_c + 1;
  uVar4 = D_4E8E;
  uVar3 = F_FAF4F(param_3,0);
  if ((D_0052 < uVar4) || ((uVar4 == D_0052 && (target_average <= uVar3)))) {
   uVar4 = D_4E8E;
   uVar3 = F_FAF4F(param_3,0);
   if ((uVar4 < D_0052) || ((uVar4 == D_0052 && (uVar3 <= target_average))))
   goto LAB_f000_0b17;
   local_4 = uVar1 + 1;
   uVar1 = D_4E8E;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0052) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_4E8E;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0052 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 2)) goto LAB_f000_0b17; }
 if (0x13 < local_c) {
  return 0xffff; }
LAB_f000_0b17:
 uVar1 = D_4E8E;
 uVar4 = F_FAF4F(param_3,0);
 keep_result(D_4E90,0,uVar4,uVar1);
 return local_c;
/* ==== F0B46 F043:0716 F_F0B46 */
uint near F_F0B46(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 F_F0488(param_1 + local_6 >> 1);
 delay_1000(2);
 while ((local_4 <= local_6 && (local_c < 0x14))) {
  uVar1 = local_4 + local_6 >> 1;
  F_F0488(uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&D_4E92,0x40,param_3,(undefined *)(u16 *)&D_0048);
  if ((D_4E94 == 0) && (D_4E92 < param_3)) {
   D_4E92 = param_3;
   D_4E94 = 0; }
  iVar2 = get_curve_pass();
  if (iVar2 == 0) {
   uVar4 = D_4E94;
   uVar3 = F_FAF4F(param_3,0);
   *(uint *)(local_c * 4 + 0x1bb6) = uVar3;
   *(uint *)(local_c * 4 + 0x1bb8) = uVar4; }
  else {
   uVar4 = D_4E94;
   uVar3 = F_FAF4F(param_3,0);
   *(uint *)((undefined *)&D_27B6 + local_c * 4) = uVar3;
   *(uint *)((undefined *)&D_27B8 + local_c * 4) = uVar4; }
  local_c = local_c + 1;
  uVar4 = D_4E94;
  uVar3 = F_FAF4F(param_3,0);
  if ((D_0052 < uVar4) || ((uVar4 == D_0052 && (target_average <= uVar3)))) {
   uVar4 = D_4E94;
   uVar3 = F_FAF4F(param_3,0);
   if ((uVar4 < D_0052) || ((uVar4 == D_0052 && (uVar3 <= target_average))))
   goto LAB_f000_0d39;
   local_4 = uVar1 + 1;
   uVar1 = D_4E94;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0052) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_4E94;
   uVar3 = F_FAF4F(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0052 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 2)) goto LAB_f000_0d39; }
 if (0x13 < local_c) {
  return 0xffff; }
LAB_f000_0d39:
 uVar1 = D_4E94;
 uVar4 = F_FAF4F(param_3,0);
 keep_result(D_4E96,0,uVar4,uVar1);
 return local_c;
/* ==== F0D68 F043:0938 F_F0D68 */
undefined4 near F_F0D68(void)
 
 local_4 = D_004E;
 uVar1 = target_peak_to_peak;
 local_6 = target_peak_to_peak;
 uVar2 = get_CL();
 if ((uVar2 < 0x1e4) && ((local_4 != 0 || (0xc < uVar1)))) {
  local_6 = uVar1 - 0xc;
  local_4 = local_4 - (uint)(uVar1 < 0xc); }
 return C22(local_4,local_6);
/* ==== F0DBC F043:098C F_F0DBC */
/* WARNING: Removing unreachable block (ram,0x000f0f04) */
int near F_F0DBC(uint param_1,uint param_2,int param_3,int param_4,uint param_5)
 
 local_6 = 0;
 F_E3CE6(5);
 uVar1 = F_F0478();
 F_F0488(uVar1);
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_4 = param_1;
 set_gain(param_1);
 D_0950 = param_1;
 delay_1000(4);
 do {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_0950 = D_0950 + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   set_gain(local_4 - param_3);
   uVar1 = local_4 - param_3;
   goto LAB_f000_0f4e; }
  delay_10(5);
  set_gain(local_4);
  mean_peak_to_peak((uint *)&D_4E98,0x40,param_4,param_5,(undefined *)0x4fe);
  iVar2 = get_contrast();
  D_4E9C = iVar2 - param_3;
  if ((D_4E9A == 0) && (D_4E98 < param_5 >> 1)) {
   D_4E98 = 0;
   D_4E9A = 0; }
  else {
   F_FB050(); }
  iVar3 = get_curve_pass();
  iVar2 = D_4E9A;
  if (iVar3 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = D_4E98;
   *(int *)(local_6 * 4 + 0x13b8) = iVar2; }
  else {
   *(uint *)((undefined *)&D_23B6 + local_6 * 4) = D_4E98;
   *(int *)((undefined *)&D_23B8 + local_6 * 4) = iVar2; }
  local_6 = local_6 + 1;
  uVar4 = F_F0D68(); } while (C22(D_4E9A,D_4E98) < uVar4);
 set_gain(D_4E9C);
 uVar1 = D_4E9C;
LAB_f000_0f4e:
 keep_result(uVar1,0,D_4E98,D_4E9A);
 D_0950 = D_0950 - param_3;
 return local_6;
/* ==== F0F68 F043:0B38 F_F0F68 */
int near F_F0F68(uint param_1,uint param_2,int param_3,int param_4,uint param_5)
 
 local_6 = 0;
 D_0952 = '\0';
 F_E3CE6(1);
 uVar1 = F_F0478();
 F_F0488(uVar1);
 local_4 = param_1;
 set_gain(param_1);
 D_0950 = param_1 + 0xc00;
 F_F12B2();
 delay_1000(1);
 do {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_0950 = D_0950 + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   set_gain(local_4 - param_3);
   uVar1 = local_4 - param_3;
   goto LAB_f000_1124; }
  delay_10(5);
  if ((0x7ff < local_4) && (D_0952 == '\0')) {
   F_E3CE6(3);
   uVar1 = F_F0478();
   F_F0488(uVar1);
   D_0952 = '\x01'; }
  set_gain(local_4);
  F_F12B2();
  mean_peak_to_peak((uint *)&D_4E9E,0x40,param_4,param_5,(undefined *)0x4fe);
  iVar2 = get_contrast();
  D_4EA2 = iVar2 - param_3;
  if ((D_4EA0 == 0) && (D_4E9E < param_5 >> 1)) {
   D_4E9E = 0;
   D_4EA0 = 0; }
  else {
   F_FB050(); }
  iVar2 = get_curve_pass();
  uVar1 = D_4EA0;
  if (iVar2 == 0) {
   *(uint *)(local_6 * 4 + 0x13b6) = D_4E9E;
   *(uint *)(local_6 * 4 + 0x13b8) = uVar1; }
  else {
   *(uint *)((undefined *)&D_23B6 + local_6 * 4) = D_4E9E;
   *(uint *)((undefined *)&D_23B8 + local_6 * 4) = uVar1; }
  local_6 = local_6 + 1; } while ((D_4EA0 < D_004E) ||
     ((D_4EA0 == D_004E && (D_4E9E < target_peak_to_peak))));
 set_gain(D_4EA2);
 uVar1 = D_4EA2;
LAB_f000_1124:
 keep_result(uVar1,0,D_4E9E,D_4EA0);
 D_0950 = D_0950 - param_3;
 return local_6;
/* ==== F113E F043:0D0E F_F113E (no caller found) */
undefined2 F_F113E(void)
 return D_0950;
/* ==== F114E F043:0D1E F_F114E */
void F_F114E(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_6 = 0;
 local_8 = 0xde0;
 local_4 = F_F0DBC(0,0xde0,0x40,0x200,0x20);
 if (local_4 != 0xffff) goto LAB_f000_1295;
 local_4 = F_F0F68(0x200,0xf80,0x40,0x200,0x20);
 if (local_4 == 1) {
LAB_f000_11da:
  F_E3CE6(5);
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
  local_4 = F_F0DBC(0,0xde0,0x40,0x200,0x40);
  if (local_4 != 0xffff) goto LAB_f000_1295;
  local_4 = F_F0F68(0x200,0xf80,0x40,0x200,0x40);
  if (local_4 == 1) goto LAB_f000_11da;
  if (local_4 != 0xffff) goto LAB_f000_128a;
  local_6 = 0xe00;
  local_8 = 0x1d80; }
 local_4 = (uint)(local_8 - local_6) / 0x40;
LAB_f000_1295:
 keep_contrast_curve(local_6,local_8,0x40,local_4,0);
 return;
/* ==== F12B2 F043:0E82 F_F12B2 */
undefined2 F_F12B2(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 average_level((uint *)&D_4EA4,0x40,0x200,(undefined *)(u16 *)&D_0048);
 if ((D_4EA6 == 0) && (D_4EA4 < 0x200)) {
  local_4 = 0; }
 else {
  iVar2 = 9;
  local_4 = D_4EA4;
  uVar3 = D_4EA6;
  do {
   uVar1 = uVar3 & 1;
   uVar3 = uVar3 >> 1;
   local_4 = (uint)(CONCAT12(uVar1 != 0,local_4) >> 1);
   iVar2 = iVar2 + -1; } while (iVar2 != 0); }
 if ((local_4 < 0x60) || (0xa0 < local_4)) {
  F_F1790();
  return 0; }
 return 1;
/* ==== F1342 F043:0F12 F_F1342 */
void F_F1342(void)
 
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
 uVar1 = F_ED7B8();
 if (uVar1 == 2) {
  local_6 = ~local_8 & 0xfff;
  local_8 = 0xd3f; }
 D_0954 = F_EA25C();
 set_AFC(0xfff);
 local_e = F_F0924(local_6,local_8,0x200);
 if (local_e == 0xffff) {
  local_e = F_F0658(local_6,local_8,local_a,0x200); }
 set_AFC(D_0954);
 if (local_e == 0xffff) {
  local_e = (local_8 - local_6) / local_a; }
 keep_contrast_curve(local_6,local_8,local_a,local_e,1);
 return;
/* ==== F148C F043:105C F_F148C (no caller found) */
void F_F148C(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 uVar1 = get_CL();
 local_e = F_F0478();
 uVar2 = F_ED7B8();
 if (uVar2 == 2) {
  local_e = ~local_e & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    local_6 = F_F0434(local_e,0xc0);
    iVar3 = 0xc0; }
   else {
    local_6 = F_F0434(local_e,0x80);
    iVar3 = 0x80; } }
  else {
   local_6 = F_F0434(local_e,0x60);
   iVar3 = 0x60; } }
 else {
  local_6 = F_F0434(local_e,0x40);
  iVar3 = 0x40; }
 uVar1 = F_F0456(local_e,iVar3);
 uVar2 = F_ED7B8();
 local_8 = uVar1;
 if (uVar2 == 2) {
  local_8 = ~local_6 & 0xfff;
  local_6 = ~uVar1 & 0xfff; }
 D_0954 = F_EA25C();
 set_AFC(0xfff);
 local_10 = F_F0658(local_6,local_8,2,0x200);
 set_AFC(D_0954);
 if (local_10 == 0xffff) {
  local_10 = (local_8 - local_6) / 2; }
 keep_contrast_curve(local_6,local_8,2,local_10,3);
 return;
/* ==== F1602 F043:11D2 F_F1602 */
void F_F1602(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x78);
 set_scan_pattern(0xba);
 uVar1 = get_CL();
 local_e = F_F0478();
 uVar2 = F_ED7B8();
 if (uVar2 == 2) {
  local_e = ~local_e & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    local_6 = F_F0434(local_e,0x80);
    iVar3 = 0x80; }
   else {
    local_6 = F_F0434(local_e,0x50);
    iVar3 = 0x50; }
   local_8 = F_F0456(local_e,iVar3);
   local_a = 2;
   goto LAB_f000_16fe; }
  local_6 = F_F0434(local_e,0x30);
  iVar3 = 0x30; }
 else {
  local_6 = F_F0434(local_e,0x20);
  iVar3 = 0x20; }
 local_8 = F_F0456(local_e,iVar3);
 local_a = 1;
LAB_f000_16fe:
 uVar1 = F_ED7B8();
 if (uVar1 == 2) {
  uVar1 = ~local_6;
  local_6 = ~local_8 & 0xfff;
  local_8 = uVar1 & 0xfff; }
 local_10 = F_F0B46(local_6,local_8,0x200);
 if (local_10 == 0xffff) {
  local_10 = F_F07BE(local_6,local_8,local_a,0x200); }
 if (local_10 == 0xffff) {
  local_10 = (local_8 - local_6) / local_a; }
 keep_contrast_curve(local_6,local_8,local_a,local_10,3);
 return;
/* ==== F1790 F043:1360 F_F1790 */
void F_F1790(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_c = F_F0478();
 uVar1 = F_ED7B8();
 if (uVar1 == 2) {
  local_c = ~local_c & 0xfff; }
 local_4 = F_F0434(local_c,0x100);
 uVar1 = F_F0456(local_c,0x100);
 uVar2 = F_ED7B8();
 local_6 = uVar1;
 if (uVar2 == 2) {
  local_6 = ~local_4 & 0xfff;
  local_4 = ~uVar1 & 0xfff; }
 uVar1 = F_F0B46(local_4,local_6,0x200);
 if (uVar1 == 0xf) {
  F_F07BE(local_4,local_6,2,0x200); }
 return;
/* ==== F186C F043:143C F_F186C */
void F_F186C(void)
 
 scan_auto_DC();
 F_E3BF2(0x800);
 uVar1 = get_CL();
 if (uVar1 < 0x2a6) {
  F_E3CE6(5);
  uVar1 = 0x800; }
 else {
  uVar1 = get_CL();
  if (uVar1 < 0x4c5) {
   F_E3CE6(1);
   uVar1 = 0x200; }
  else {
   F_E3CE6(1);
   uVar1 = 0x400; } }
 set_gain(uVar1);
 delay_1000(1);
 return;
/* ==== F18D8 F043:14A8 acb_mode3_4 */
void acb_mode3_4(void)
 
 F_F186C();
 set_contrast_method(0);
 set_curve_pass(0);
 F_F1342();
 F_F114E();
 set_curve_pass(1);
 F_F1602();
 F_E3DFA();
 uVar1 = F_F0478();
 F_F0488(uVar1);
 send_contrast_brightness();
 F_E4EB6();
 F_E4F16();
 return;
/* ==== F192E F043:14FE F_F192E */
undefined2 __cdecl16near
F_F192E(uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6)
 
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
  average_level((uint *)&D_4EAA,0x40,param_4,(undefined *)0x4fe);
  iVar1 = get_contrast();
  D_4EAE = iVar1 - param_3;
  if ((D_4EAC <= param_6) && ((D_4EAC != param_6 || (D_4EAA <= param_5)))) {
   set_contrast_PMT(D_4EAE);
   local_5 = 1;
   uVar2 = xo_AH;
LAB_f000_19e1:
   return C11(uVar2,local_5); } }
 local_5 = 0;
 set_contrast_PMT(local_4 - param_3);
 uVar2 = xo_AH_00;
 goto LAB_f000_19e1;
/* ==== F19EC F043:15BC F_F19EC (no caller found) */
void near F_F19EC(void)
 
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
/* ==== F1A50 F043:1620 F_F1A50 */
void F_F1A50(void)
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 F_F192E(0x180,0xfff,0x40,0x200,0xa800,1);
 return;
/* ==== F1A9E F192:017E F_F1A9E */
void F_F1A9E(void)
 scan_auto_DC();
 F_F186C();
 F_F1342();
 return;
/* ==== F1ABA F192:019A F_F1ABA */
void F_F1ABA(void)
 
 scan_auto_AC();
 F_F114E();
 scan_auto_DC();
 F_F1602();
 F_E3DFA();
 uVar1 = F_F0478();
 F_F0488(uVar1);
 send_contrast_brightness();
 F_E4EB6();
 F_E4F16();
 return;
/* ==== F1AFC F192:01DC F_F1AFC (no caller found) */
void F_F1AFC(void)
 scan_auto_DC();
 set_brightness(0);
 F_F1A50();
 set_brightness(0x400);
 return;
/* ==== F1B26 F192:0206 F_F1B26 */
void F_F1B26(void)
 
 iVar1 = acb_already_good();
 if (iVar1 == 0) {
  quick_contrast_DC(); }
 return;
/* ==== F1B40 F1B4:0000 auto_focus_BEI_a */
void auto_focus_BEI_a(void)
 
 F_E3660();
 uVar3 = F_EA92A();
 if (uVar3 < 6) {
  if (uVar3 < 4) {
   if (uVar3 < 2) {
    if (uVar3 == 0) {
     iVar7 = F_EA96A();
     if (((iVar7 != 1) && (iVar7 = F_EA9A6(), iVar7 != 1)) &&
      (cVar5 = get_afd_level(), cVar5 != '\x03')) goto LAB_f000_1b99; }
    else {
     iVar7 = F_EA96A();
     if ((iVar7 != 1) && (iVar7 = F_EA9A6(), iVar7 != 1)) {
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
 F_EAA1E();
 cVar6 = SCARRY2((int)(auStackY_96 + 0x80),4);
 cVar5 = (int)(auStackY_96 + 0x84) < 0;
 F_FABDA(iVar7,uVar3);
 F_FA76E(-0x6666,0x3e99,iVar7,uVar3);
 if (cVar6 == cVar5) {
  set_afd_level(0); }
 uVar3 = F_EAB04();
 uVar4 = F_EAA60();
 if (uVar4 < uVar3) {
  set_afd_level(0); }
 iVar7 = F_EA9E2();
 if (iVar7 != 0) {
  set_afd_level(0); }
 uVar3 = F_EAC86();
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
 F_EA89A();
 F_EA8E2();
 F_EA906();
 F_EA8BE();
 return;
/* ==== F1CCE F1CC:000E auto_focus_BEI_b */
void auto_focus_BEI_b(void)
 
 F_E3660();
 uVar3 = F_EA92A();
 if (uVar3 < 6) {
  if (uVar3 < 4) {
   if (uVar3 < 2) {
    if (uVar3 == 0) {
     iVar7 = F_EA96A();
     if (((iVar7 != 1) && (iVar7 = F_EA9A6(), iVar7 != 1)) &&
      (cVar5 = get_afd_level(), cVar5 != '\x03')) goto LAB_f000_1d27; }
    else {
     iVar7 = F_EA96A();
     if ((iVar7 != 1) && (iVar7 = F_EA9A6(), iVar7 != 1)) {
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
 F_EAA1E();
 cVar6 = SCARRY2((int)(auStackY_96 + 0x80),4);
 cVar5 = (int)(auStackY_96 + 0x84) < 0;
 F_FABDA(iVar7,uVar3);
 F_FA76E(-0x6666,0x3e99,iVar7,uVar3);
 if (cVar6 == cVar5) {
  set_afd_level(0); }
 uVar3 = F_EAB04();
 uVar4 = F_EAA60();
 if (uVar4 < uVar3) {
  set_afd_level(0); }
 iVar7 = F_EA9E2();
 if (iVar7 != 0) {
  set_afd_level(0); }
 uVar3 = F_EAC86();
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
 F_EA89A();
 F_EA8E2();
 F_EA906();
 F_EA8BE();
 return;
/* ==== F1E5C F1CC:019C F_F1E5C (no caller found) */
void F_F1E5C(void)
 D_0956 = 1;
 return;
/* ==== F1E6E F1CC:01AE F_F1E6E (no caller found) */
void F_F1E6E(void)
 D_0956 = 0;
 return;
/* ==== F1E80 F1CC:01C0 F_F1E80 (no caller found) */
undefined1 F_F1E80(void)
 return D_0956;
/* ==== F1E90 F1CC:01D0 F_F1E90 (no caller found) */
byte F_F1E90(void)
 
 vec_FC_off = 0x72;
 vec_FC_seg = 0xe060;
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xef);
 return bVar1 & 0xef;
/* ==== F1EBC F1CC:01FC F_F1EBC (no caller found) */
byte F_F1EBC(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 0x10);
 return bVar1 | 0x10;
/* ==== F1EDF F1E5:008F F_F1EDF */
undefined2 near F_F1EDF(void)
 out(4,9);
 return 9;
/* ==== F1EF0 F1E5:00A0 F_F1EF0 (no caller found) */
undefined2 near F_F1EF0(void)
 out(4,0xd);
 return 0xd;
/* ==== F1F01 F1E5:00B1 F_F1F01 (no caller found) */
void F_F1F01(void)
 D_0958 = in(2);
 return;
/* ==== F1F12 F1E5:00C2 F_F1F12 */
void F_F1F12(void)
 D_0962 = 0xff;
 D_095A = 0;
 D_095E = 0;
 D_0960 = 0;
 D_095C = 1;
 return;
/* ==== F1F3B F1E5:00EB F_F1F3B */
void F_F1F3B(void)
 
 D_0966 = F_ED762();
 uVar2 = F_ED8A8();
 D_0968 = uVar2 & 0xff;
 F_F1EDF();
 if (D_0966 == 2) {
  if (D_0968 == 0) {
   uVar1 = 0x11; }
  else {
   if (D_0968 != 1) {
    return; }
   uVar1 = 0x88; } }
 else {
  if (D_0966 != 4) {
   return; }
  if (D_0968 == 0) {
   uVar1 = 0xe; }
  else {
   if (D_0968 != 1) {
    return; }
   uVar1 = 0x70; } }
 set_sample_clock(0,uVar1);
 return;
/* ==== F1FA4 F1E5:0154 line_scan_block */
void line_scan_block(void)
 
 F_F1F3B();
 uVar1 = F_ED8A8();
 D_096E = uVar1 >> 8;
 iVar2 = in(2);
 D_096C = iVar2 * 2 + 0x8000;
 if ((uint)(D_095C * 0x10) <= D_096C) {
  for (D_4ED8 = 3; D_4ED8 < 0x13; D_4ED8 = D_4ED8 + 1) {
   D_096B = *(char *)(D_095A + -0x8000);
   ((u8 *)&D_4EB0)[D_4ED8] = -1 - D_096B;
   D_095A = D_095A + 1; }
  D_4EB0 = 0x6b;
  D_4EB1 = (u8)D_095E;
  D_4EB2 = (u8)D_0960;
  D_096A = -1;
  while (D_096A != '\0') {
   uVar3 = queue_message(0x13,&D_4EB0);
   D_096A = (char)uVar3; }
  D_095C = D_095C + 1;
  D_0960 = D_0960 + 1; }
 if (D_0960 == 0x28) {
  D_095E = D_095E + 1;
  D_0960 = 0;
  D_095C = 1;
  D_095A = 0;
  do {
   iVar2 = in(2); } while (0x400f < iVar2); }
 if (D_096E == 0) {
  D_095E = 0;
  return; }
 if (D_096E == D_095E) {
  D_096A = -1;
  while (D_096A != '\0') {
   D_096A = send_1_word(2); }
  st_59_line_scan = 2;
  F_F1F12(); }
 return;
/* ==== F20CA F1E5:027A F_F20CA (no caller found) */
void F_F20CA(void)
 
 for (local_6 = 3; local_6 < 0x13; local_6 = local_6 + 1) {
  ((u8 *)&D_4EB0)[local_6] = D_0962; }
 D_4EB0 = 0x6b;
 D_4EB1 = (u8)D_095E;
 D_4EB2 = (u8)D_0960;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = queue_message(0x13,&D_4EB0);
  local_3 = (char)uVar1; }
 D_0960 = D_0960 + 1;
 if (D_0960 == 0x28) {
  D_095E = D_095E + 1;
  D_0960 = 0;
  D_0962 = D_0962 + -10; }
 if (D_095E == 0x10) {
  local_3 = -1;
  while (local_3 != '\0') {
   local_3 = send_1_word(2); }
  st_59_line_scan = 2;
  F_F1F12(); }
 return;
/* ==== F2186 F217:0016 F_F2186 */
void near F_F2186(uint *param_1)
 
 local_8 = 0;
 set_sample_clock(0,0x28);
 F_EA44E();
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
 F_FA977();
 F_FA93C();
 F_FAADE();
 F_FA912();
 F_FA8E8();
 working_distance_fp = local_8;
 D_46A2 = local_8;
 *param_1 = local_8;
 ((uint *)param_1)[1] = local_8;
 return;
/* ==== F2272 F217:0102 F_F2272 */
ulong near F_F2272(void)
 
 uVar2 = D_46A2;
 iVar1 = working_distance_fp;
 cVar4 = '\0';
 cVar3 = '\0';
 F_FA76E(0,0x40a0,working_distance_fp,D_46A2);
 if (cVar4 == cVar3) {
  F_FA76E(0,0x4248,iVar1,uVar2); }
 uVar5 = fp_to_int();
 return uVar5;
/* ==== F22EC F217:017C F_F22EC */
void near F_F22EC(void)
 D_0970 = 0;
 D_0972 = 0;
 D_0974 = 0;
 D_0976 = 0;
 D_0978 = 0;
 return;
/* ==== F2316 F217:01A6 F_F2316 */
void near F_F2316(undefined2 *param_1,undefined2 param_2,int param_3,undefined1 param_4)
 
 if (param_3 - 0x12U < 5) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)((param_3 - 0x12U) * 2 + 0x1c9)) {
  case 0xf2343:
   *(u8 *)(D_0970 + 0x4f94) = (u8)param_3;
   *(u8 *)(D_0970 + 0x4fa8) = param_4;
   D_0970 = D_0970 + 1;
   D_4FD0 = D_0970;
   break;
  case 0xf2366:
   *(u8 *)(D_0972 + 0x4f18) = (u8)param_3;
   ((undefined *)&D_4F2C)[D_0972] = param_4;
   D_0972 = D_0972 + 1;
   D_4F54 = D_0972;
   break;
  case 0xf2388:
   *(u8 *)(D_0974 + 0x4eda) = (u8)param_3;
   ((u8 *)&D_4EEE)[D_0974] = param_4;
   D_0974 = D_0974 + 1;
   D_4F16 = D_0974;
   break;
  case 0xf23aa:
   *(u8 *)(D_0976 + 0x4f56) = (u8)param_3;
   *(u8 *)(D_0976 + 0x4f6a) = param_4;
   D_0976 = D_0976 + 1;
   D_4F92 = D_0976;
   break;
  case 0xf23cc:
   *(u8 *)(D_0978 + 0x4fd2) = (u8)param_3;
   *(u8 *)(D_0978 + 0x4fe6) = param_4;
   D_0978 = D_0978 + 1;
   D_500E = D_0978; } }
 *param_1 = local_8;
 param_1[1] = uStack_6;
 param_1[2] = uStack_4;
 return;
/* ==== F2404 F217:0294 F_F2404 */
int near F_F2404(undefined2 *param_1,undefined2 param_2,int param_3)
 
 local_8 = 0;
 local_e = (uint)(byte)local_e;
 for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
  for (local_6 = 0; local_6 < (int)((u16 *)&D_4F16)[local_4 * 0x1f];
    local_6 = local_6 + 1) {
   out(0x12,((u8 *)&D_4EEE)[local_4 * 0x3e + local_6]);
   delay_100(1);
   puVar2 = (uint *)C22(0x40,local_24);
   F_F2186(puVar2);
   working_distance_mm((u16 *)C22(unaff_SS,auStackY_132 + 0x82),(uint *)puVar2);
   uVar1 = fp_to_int();
   local_a = (int)uVar1;
   if ((int)uVar1 == param_3) {
    local_e = C11(1,(byte)local_e);
    auStack_20[local_8] = ((u8 *)&D_4EEE)[local_4 * 0x3e + local_6];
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
 F_EA44E();
 for (local_4 = 100; local_4 < 0xb4; local_4 = local_4 + 1) {
  out(0x12,(u8)local_4);
  delay_100(1);
  puVar2 = (uint *)C22(0x40,local_14);
  F_F2186(puVar2);
  working_distance_mm((u16 *)C22(unaff_SS,auStackY_12c + 0x82),(uint *)puVar2);
  uVar1 = fp_to_int();
  local_6 = (int)uVar1;
  F_F2316(local_1a,0x40,local_6,(char)local_4); }
 out(0x12,D_4EEE);
 out(0x10,0x99);
 _m54cb = C11(0x99,D_4EEE);
 F_EDEAA(D_4EEE);
 F_EDECC((char)((uint3)_m54cb >> 8));
 F_F2186((uint *)C22(0x40,local_1e));
 uVar1 = F_F2272();
 D_50CA = (byte)uVar1;
 local_c = (uint)D_50CB;
 _local_a = C11(1,D_50CC);
 local_e = (uint)D_50CA;
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x85,(char)local_c); }
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x85,(char)_local_a); }
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x87,(char)local_e); }
 F_F22EC();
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
 out(0x12,D_50CB);
 F_F2186((uint *)C22(0x40,local_1c));
 F_F2186((uint *)C22(0x40,local_1c));
 delay_100(1);
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_12e + 0x82),puVar1);
 uVar2 = fp_to_int();
 local_10 = (int)uVar2;
 if (local_10 != 0x30) {
  for (local_a = 0; local_a < 3; local_a = local_a + 1) {
   F_F2404((u16 *)&local_18,0x40,local_e);
   if (local_15 != '\0') {
    out(0x12,local_18);
    out(0x10,local_17);
    _m54ce = C11(local_17,local_18);
    F_EDEAA(local_18);
    F_EDECC((char)((uint3)_m54ce >> 8));
    delay_100(1);
    F_F2186((uint *)C22(0x40,local_20));
    uVar2 = F_F2272();
    D_50CD = (byte)uVar2;
    local_6 = (uint)D_50CE;
    _local_4 = C11(1,D_50CF);
    local_8 = (uint)D_50CD;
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
/* ==== F2818 F217:06A8 F_F2818 */
void near F_F2818(void)
 
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  iVar2 = auto_allowed();
  if (iVar2 == 1) {
   F_E225C();
   F_F64B8(0);
   io_board_write(0xf3,0x88,'\0',0);
   io_board_write(0xf3,0x84,'\0',0x20);
   delay_100(1); } }
 return;
/* ==== F2872 F217:0702 F_F2872 */
void near F_F2872(void)
 
 release_io_bus();
 local_3 = -1;
 while (local_3 != '\0') {
  bVar1 = F_F6698();
  local_3 = send_1_word(bVar1 & 0xf); }
 return;
/* ==== F28AE F217:073E F_F28AE */
void near F_F28AE(void)
 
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
 F_F2818();
 out(0x10,0x80);
 for (local_4 = 100; local_4 < 200; local_4 = local_4 + 1) {
  out(0x12,(u8)local_4);
  iVar4 = F_F28AE();
  set_video_zero(iVar4);
  if (iVar4 == 0x80) break; }
 out(0x12,(u8)local_4);
 out(0x10,0x80);
 _m54d1 = C11(0x80,(u8)local_4);
 D_50D0 = F_F28AE();
 F_EDE88((char)((uint3)_m54d1 >> 8));
 F_EDE66((char)_m54d1);
 uVar1 = D_50D0;
 uVar2 = D_50D1;
 uVar3 = D_50D2;
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x86,uVar3); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x86,uVar2); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x87,uVar1); }
 F_F2872();
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x13,2); }
 return;
/* ==== F2AA2 F217:0932 F_F2AA2 */
undefined2 near F_F2AA2(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_EA1F4();
  uVar1 = send_2_words(1,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== F2AD4 F217:0964 F_F2AD4 */
void near F_F2AD4(void)
 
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
 F_E3226(uVar2,uVar3,local_8,local_a,uVar5,uVar6);
 F_E34F4();
 return;
/* ==== F2BC6 F217:0A56 F_F2BC6 (no caller found) */
void near F_F2BC6(void)
 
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
 F_E3226(uVar2,uVar3,local_8,local_a,uVar5,uVar6);
 F_E34F4();
 return;
/* ==== F2CB8 F217:0B48 svc_1E12_OL_WD */
void svc_1E12_OL_WD(void)
 
 cmd_5201_acb();
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  iVar2 = auto_allowed();
  if (iVar2 == 1) {
   send_started(0x5304);
   F_F2AD4(); } }
 release_io_bus();
 send_OL();
 F_F2AA2();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== F2D1A F2D1:000A F_F2D1A */
void near F_F2D1A(uint param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)param_1);
  D_5180 = param_1; }
 return;
/* ==== F2D52 F2D1:0042 F_F2D52 */
void near F_F2D52(uint param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)param_1);
  D_5182 = param_1; }
 return;
/* ==== F2D8A F2D1:007A F_F2D8A */
void near F_F2D8A(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x10,4,(u8)param_1,0); }
 return;
/* ==== F2DC0 F2D1:00B0 F_F2DC0 */
void near F_F2DC0(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x10,2,(u8)param_1,0); }
 return;
/* ==== F2DF6 F2D1:00E6 F_F2DF6 */
undefined2 near F_F2DF6(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_2_words(0x11,4);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== F2E26 F2D1:0116 F_F2E26 */
undefined2 near F_F2E26(void)
 return D_517C;
/* ==== F2E36 F2D1:0126 F_F2E36 */
undefined2 near F_F2E36(void)
 return D_517E;
/* ==== F2E46 F2D1:0136 F_F2E46 */
void near F_F2E46(void)
 
 F_F2D1A(0xff);
 F_F2D52(0xff);
 local_4 = 0x800;
 do {
  bVar1 = local_4 != 0;
  local_4 = local_4 + -1; } while (bVar1);
 receive_message(0x4050d4);
 return;
/* ==== F2E80 F2D1:0170 F_F2E80 */
undefined2 near F_F2E80(void)
 
 uVar1 = F_F2E36();
 uVar2 = F_F2E26();
 if (uVar2 < uVar1) {
  return 0; }
 return 1;
/* ==== F2EA0 F2D1:0190 F_F2EA0 */
void near F_F2EA0(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((u8)param_1); }
 start_timeout(0xfa,0xe060,0xfa);
 do {
  receive_message(0x4050d4);
  if (D_5114 == 0x4702) break;
  iVar2 = timeout_running(); } while (iVar2 != 0);
 stop_timeout();
 delay_1000(7);
 cVar1 = F_EE17A();
 if (cVar1 != '\0') {
  F_EE892(4,0xe060); }
 local_6 = 0x800;
 while (local_6 != 0) {
  receive_message(0x4050d4);
  local_6 = local_6 + -1; }
 return;
/* ==== F2F4C F2D1:023C F_F2F4C */
void near F_F2F4C(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(2); }
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(1,(u8)param_1,(char)D_5180,(char)D_5182); }
 return;
/* ==== F2F9C F2D1:028C F_F2F9C */
undefined4 near F_F2F9C(int param_1)
 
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
 D_5180 = local_6;
 D_5182 = local_4;
 return C22(local_4,local_6);
/* ==== F306C F2D1:035C F_F306C */
uint near F_F306C(uint param_1,uint param_2)
 
 uVar2 = 0;
 D_5180 = param_1;
 fp_load_int();
 F_FAADE();
 uVar1 = F_FA9F6();
 D_517E = (int)uVar1;
 D_517C = 0;
 for (; param_2 <= param_1; param_1 = param_1 - 1) {
  F_F2D1A(param_1);
  param_1 = 0x40;
  uVar2 = 0x50;
  receive_message(0x4050d4);
  while ((D_5114 >> 8 != 0x62 && ((param_1 | 0x8200) != D_5114))) {
   iVar3 = 0x40;
   param_1 = 0x50d4;
   uVar2 = 0xf9;
   receive_message(0x4050d4);
   if (iVar3 == 0) break;
   if (D_5114 == 0x1e11) goto LAB_f000_30e0; }
  if (D_5114 >> 8 == 0x62) {
LAB_f000_310d:
   D_517C = D_5114 & 0xff;
   if (D_517E - 6U <= D_517C) {
    uVar2 = 1;
    break; } }
  else if ((param_1 | 0x8200) == D_5114) {
   for (iVar3 = 0x100; (D_5114 >> 8 != 0x62 && (iVar3 != 0)); iVar3 = iVar3 + -1) {
    iVar3 = 0x40;
    param_1 = 0x50d4;
    uVar2 = 0xf9;
    receive_message(0x4050d4);
    if (D_5114 == 0x1e11) goto LAB_f000_30e0; }
   if (D_5114 >> 8 == 0x62) goto LAB_f000_310d; }
  if ((D_517E - D_517C < 0x29) || (param_1 < 5)) {
   if ((0x14 < D_517E - D_517C) && (3 < param_1)) {
    param_1 = param_1 - 1; } }
  else {
   param_1 = param_1 - 2; }
  if (D_5180 == 0) break; }
LAB_f000_31af:
 D_5180 = param_1;
 return C11((char)(param_1 >> 8),uVar2);
LAB_f000_30e0:
 F_F2DF6();
 uVar2 = 0xff;
 goto LAB_f000_31af;
/* ==== F31BE F2D1:04AE F_F31BE */
uint near F_F31BE(uint param_1,uint param_2)
 
 uVar2 = 0;
 D_5182 = param_1;
 fp_load_int();
 F_FAADE();
 uVar1 = F_FA9F6();
 D_517E = (uint)uVar1;
 D_517C = 0;
 for (; param_2 <= param_1; param_1 = param_1 - 1) {
  F_F2D52(param_1);
  param_1 = 0x40;
  uVar2 = 0x50;
  receive_message(0x4050d4);
  while ((D_5114 >> 8 != 0x62 && ((param_1 | 0x8300) != D_5114))) {
   iVar3 = 0x40;
   param_1 = 0x50d4;
   uVar2 = 0xf9;
   receive_message(0x4050d4);
   if (iVar3 == 0) break;
   if (D_5114 == 0x1e11) goto LAB_f000_3232; }
  if (D_5114 >> 8 == 0x62) {
LAB_f000_325f:
   D_517C = D_5114 & 0xff;
   if (D_517E <= D_517C) {
    uVar2 = 1;
    break; } }
  else if ((param_1 | 0x8300) == D_5114) {
   for (iVar3 = 0x100; (D_5114 >> 8 != 0x62 && (iVar3 != 0)); iVar3 = iVar3 + -1) {
    iVar3 = 0x40;
    param_1 = 0x50d4;
    uVar2 = 0xf9;
    receive_message(0x4050d4);
    if (D_5114 == 0x1e11) goto LAB_f000_3232; }
   if (D_5114 >> 8 == 0x62) goto LAB_f000_325f; }
  if ((D_517E - D_517C < 0x29) || (param_1 < 5)) {
   if ((0x14 < D_517E - D_517C) && (3 < param_1)) {
    param_1 = param_1 - 1; } }
  else {
   param_1 = param_1 - 2; }
  if (D_5182 == 0) break; }
LAB_f000_32fb:
 D_5182 = param_1;
 return C11((char)(param_1 >> 8),uVar2);
LAB_f000_3232:
 F_F2DF6();
 uVar2 = 0xff;
 goto LAB_f000_32fb;
/* ==== F330A F2D1:05FA svc_1E10_gun_bias */
void svc_1E10_gun_bias(uint param_1)
 
 F_F2D8A(param_1);
 uVar1 = param_1 >> 8;
 uVar4 = F_F2F9C(uVar1);
 F_F2EA0(uVar1);
 local_c = (uint)uVar4;
 uVar2 = F_F306C(local_c,0);
 local_a = (uint)((ulong)uVar4 >> 0x10);
 if ((char)uVar2 == '\0') {
  uVar2 = F_F31BE(local_a,0);
  if ((char)uVar2 == '\0') {
   F_F2E46(); } }
 else if (((char)uVar2 == '\x01') && (uVar3 = F_F2E80(), (char)uVar3 == '\0')) {
  F_F31BE(local_a,0); }
 F_F2F4C(uVar1);
 F_F2DC0(param_1);
 return;
/* ==== F33BA F33B:000A F_F33BA */
void F_F33BA(void)
 D_097A = 0;
 return;
/* ==== F33CC F33B:001C F_F33CC */
void F_F33CC(void)
 D_097C = get_stig_X();
 D_097E = get_stig_Y();
 return;
/* ==== F33E8 F33B:0038 F_F33E8 */
undefined4 near F_F33E8(void)
 return C22(D_097E,D_097C);
/* ==== F340C F33B:005C stig_X_wobble (no caller found) */
undefined4 stig_X_wobble(void)
 
 uVar4 = F_F33E8();
 uVar2 = F_E77FA((uint)uVar4);
 iVar3 = timeout_running();
 if (iVar3 == 0) {
  cVar1 = (char)uVar2;
  if (D_097A < 0x5b) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB0E8(0x300,0);
   uVar2 = F_FAF4F(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((D_097A < 0xb5) && (0x5a < D_097A)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB0E8(0x300,0);
   uVar2 = F_FAF4F(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((D_097A < 0x10f) && (0xb4 < D_097A)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB0E8(0x300,0);
   uVar2 = F_FAF4F(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  if ((D_097A < 0x168) && (0x10e < D_097A)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB0E8(0x300,0);
   uVar2 = F_FAF4F(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  iVar3 = F_ED594();
  if ((iVar3 == 0x1500) && (D_097A == 0)) {
   uVar4 = F_F33E8();
   local_4 = (char)uVar4;
   stop_timeout(); }
  D_097A = D_097A + 0x14;
  if (0x167 < D_097A) {
   D_097A = 0; }
  send_2_words(0,local_4);
  iVar3 = 8; }
 else {
  iVar3 = timeout_running();
  iVar3 = iVar3 + -1; }
 F_EE82C(iVar3);
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== F35C4 F33B:0214 stig_Y_wobble (no caller found) */
undefined4 stig_Y_wobble(void)
 
 uVar4 = F_F33E8();
 uVar2 = F_E77FA((uint)((ulong)uVar4 >> 0x10));
 iVar3 = timeout_running();
 if (iVar3 == 0) {
  cVar1 = (char)uVar2;
  if (D_097A < 0x5b) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB0E8(0x300,0);
   uVar2 = F_FAF4F(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((D_097A < 0xb5) && (0x5a < D_097A)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB0E8(0x300,0);
   uVar2 = F_FAF4F(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((D_097A < 0x10f) && (0xb4 < D_097A)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB0E8(0x300,0);
   uVar2 = F_FAF4F(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  if ((D_097A < 0x168) && (0x10e < D_097A)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB0E8(0x300,0);
   uVar2 = F_FAF4F(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  iVar3 = F_ED594();
  if ((iVar3 == 0x1600) && (D_097A == 0)) {
   uVar4 = F_F33E8();
   local_4 = (char)((ulong)uVar4 >> 0x10);
   stop_timeout(); }
  D_097A = D_097A + 0x14;
  if (0x167 < D_097A) {
   D_097A = 0; }
  send_2_words(0,local_4);
  iVar3 = 8; }
 else {
  iVar3 = timeout_running();
  iVar3 = iVar3 + -1; }
 F_EE82C(iVar3);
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
   D_5184 = param_1;
   D_5186 = param_2;
   D_5188 = param_3;
   D_518A = param_4;
   D_518C = local_a[0];
   D_5190 = local_6;
   D_5192 = local_4;
   D_5194 = 0x484c;
   D_5196 = 0x40;
   return;
  case 0xf3862:
   D_5198 = param_1;
   D_519A = param_2;
   D_519C = param_3;
   D_519E = param_4;
   D_51A0 = local_a[0];
   D_51A4 = local_6;
   D_51A6 = local_4;
   D_51A8 = 0xdca;
   D_51AA = 0x40;
   return;
  case 0xf38a0:
   D_51AC = param_1;
   D_51AE = param_2;
   D_51B0 = param_3;
   D_51B2 = param_4;
   D_51B4 = local_a[0];
   D_51B8 = local_6;
   D_51BA = local_4;
   D_51BC = 0xf4a;
   D_51BE = 0x40;
   return;
  case 0xf38de:
   D_51C0 = param_1;
   D_51C2 = param_2;
   D_51C4 = param_3;
   D_51C6 = param_4;
   D_51C8 = local_a[0];
   D_51CC = local_6;
   D_51CE = local_4;
   D_51D0 = 0x10ca;
   D_51D2 = 0x40;
   return;
  case 0xf391c:
   D_51D4 = param_1;
   D_51D6 = param_2;
   D_51D8 = param_3;
   D_51DA = param_4;
   D_51DC = local_a[0];
   D_51E0 = local_6;
   D_51E2 = local_4;
   D_51E4 = 0x124a;
   D_51E6 = 0x40; } }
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
    send_focus_curve(0,1,&D_5184);
    delay_1000(2);
   case 0xf3add:
    send_focus_curve(2,3,&D_5198);
    delay_1000(2);
   case 0xf3af7:
    send_focus_curve(4,5,&D_51AC);
    delay_1000(2);
   case 0xf3b11:
    puVar4 = &D_51C0;
    iVar3 = 7;
    break;
   case 0xf3b1b:
    send_focus_curve(4,5,&D_51AC);
    delay_1000(2);
   case 0xf3b35:
    send_focus_curve(6,7,&D_51C0);
    delay_1000(2);
    puVar4 = &D_51D4;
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
  D_51E8 = param_1;
  D_51EA = param_2;
  D_51EC = param_3;
  D_51EE = param_4;
  D_51F0 = local_a;
  D_51F2 = local_8;
  D_51F4 = local_6;
  D_51F6 = local_4;
  D_51F8 = 0x3946;
  D_51FA = 0x40; }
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
   send_stig_curve(0,1,&D_51E8);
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
   D_51FC = param_1;
   D_51FE = param_2;
   D_5200 = param_3;
   D_5202 = param_4;
   D_5204 = local_a;
   D_5206 = local_8;
   D_5208 = local_6;
   D_520A = local_4;
   D_520C = 0x13b6;
   D_520E = 0x40;
   return;
  case 0xf3e52:
   D_5224 = param_1;
   D_5226 = param_2;
   D_5228 = param_3;
   D_522A = param_4;
   D_522C = local_a;
   D_522E = local_8;
   D_5230 = local_6;
   D_5232 = local_4;
   D_5234 = 0x1bb6;
   D_5236 = 0x40;
   return;
  case 0xf3e96:
   D_5210 = param_1;
   D_5212 = param_2;
   D_5214 = param_3;
   D_5216 = param_4;
   D_5218 = local_a;
   D_521A = local_8;
   D_521C = local_6;
   D_521E = local_4;
   D_5220 = (undefined *)&D_23B6;
   D_5222 = 0x40;
   return;
  case 0xf3eda:
   D_5238 = param_1;
   D_523A = param_2;
   D_523C = param_3;
   D_523E = param_4;
   D_5240 = local_a;
   D_5242 = local_8;
   D_5244 = local_6;
   D_5246 = local_4;
   D_5248 = (undefined *)&D_27B6;
   D_524A = 0x40;
   return;
  case 0xf3f1e:
   D_524C = param_1;
   D_524E = param_2;
   D_5250 = param_3;
   D_5252 = param_4;
   D_5254 = local_a;
   D_5256 = local_8;
   D_5258 = local_6;
   D_525A = local_4;
   D_525C = (undefined *)&D_2BB6;
   D_525E = 0x40; } }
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
    send_contrast_curve(0,1,&D_51FC);
    delay_1000(2);
    send_contrast_curve(2,3,&D_5224);
    delay_1000(2);
    get_signal();
   case 0xf410d:
    send_contrast_curve(4,5,&D_5210);
    delay_1000(2);
    puVar4 = &D_5238;
    iVar3 = 7;
    break;
   case 0xf4131:
    send_contrast_curve(0,1,&D_51FC);
    delay_1000(2);
    puVar4 = &D_5224;
    iVar3 = 3;
    break;
   case 0xf4155:
    send_contrast_curve(0,1,&D_51FC);
    delay_1000(2);
    send_contrast_curve(6,7,&D_5238);
    delay_1000(2);
    send_contrast_curve(4,5,&D_5210);
    delay_1000(2);
    puVar4 = &D_524C;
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
/* ==== F47FE F377:108E F_F47FE (no caller found) */
void F_F47FE(undefined1 param_1,uint param_2,undefined1 param_3)
 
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
/* ==== F48AE F47F:00BE F_F48AE */
void F_F48AE(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x52fc) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x8b;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4932 F47F:0142 F_F4932 (no caller found) */
void F_F4932(undefined1 param_1,uint param_2,undefined1 param_3)
 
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
/* ==== F49E2 F493:00B2 F_F49E2 */
void F_F49E2(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x529c) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x8a;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4A66 F493:0136 F_F4A66 (no caller found) */
void F_F4A66(undefined1 param_1,uint param_2,undefined1 param_3)
 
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
/* ==== F4B16 F4A6:00B6 F_F4B16 */
void F_F4B16(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x52cc) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x89;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4B9A F4A6:013A F_F4B9A (no caller found) */
void F_F4B9A(undefined1 param_1,uint param_2,undefined1 param_3)
 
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
/* ==== F4C4A F4B9:00BA F_F4C4A */
void F_F4C4A(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x526c) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x88;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4CCE F4B9:013E F_F4CCE (no caller found) */
void F_F4CCE(void)
 
 if (((in_stack_00000044 == 0x1e04) && (OL < 0x735)) && (0x6b7 < OL)) {
  D_098E = OL - 0x6f3;
  F_F8C14();
  F_F4D3A(); }
 return;
/* ==== F4D04 F4CC:0044 F_F4D04 */
void F_F4D04(void)
 
 if (((in_stack_00000044 == 0x1e04) && (OL < 0x735)) && (0x6b7 < OL)) {
  D_098E = OL - 0x6f3;
  F_F8D87();
  F_F4E94(); }
 return;
/* ==== F4D3A F4D3:000A F_F4D3A */
void F_F4D3A(void)
 
 F_FABF6();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 F_F8874();
 F_F50DC();
 F_F4FEE();
 F_F7DEA();
 F_F7F2C();
 return;
/* ==== F4DBE F4CC:00FE F_F4DBE (no caller found) */
void F_F4DBE(void)
 
 F_FABF6();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 return;
/* ==== F4E29 F4CC:0169 F_F4E29 */
void F_F4E29(void)
 
 F_FABF6();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 return;
/* ==== F4E94 F4D3:0164 F_F4E94 */
void F_F4E94(void)
 
 F_FABF6();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 F_F8A72();
 F_F5172();
 F_F50B1();
 F_F7EA2();
 F_F83E4();
 return;
/* ==== F4F18 F4D3:01E8 F_F4F18 (no caller found) */
void F_F4F18(void)
 
 F_FABF6();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 return;
/* ==== F4F83 F4D3:0253 F_F4F83 */
void F_F4F83(void)
 
 F_FABF6();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x20e) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 return;
/* ==== F4FEE F4FE:000E F_F4FEE */
void F_F4FEE(void)
 
 bVar1 = D_0986;
 local_3 = D_5432 & 0xf;
 if (local_3 == 0) {
  local_3 = 4; }
 local_3 = local_3 - 1;
 io_board_write(0xf3,0x8d,-0x54,*(uint *)((uint)D_0986 * 8 + (uint)local_3 * 2 + 0x526c));
 io_board_write(0xf3,0x8c,-0x54,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x529c));
 io_board_write(0xf3,0x91,-0x50,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x52cc));
 io_board_write(0xf3,0x90,-0x50,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x52fc));
 return;
/* ==== F50B1 F4FE:00D1 F_F50B1 */
void F_F50B1(void)
 return;
/* ==== F50DC F50D:000C F_F50DC */
void F_F50DC(void)
 
 local_3 = D_5432 & 0xf;
 if (local_3 == 0) {
  local_3 = 4; }
 local_3 = local_3 - 1;
 if (local_3 < 4) {
  io_board_write(0xf1,0x58,'\0',(uint)*(byte *)(local_3 + 0x541e));
  io_board_write(0xf1,0x59,'\0',(uint)*(byte *)(local_3 + 0x5422));
  io_board_write(0xf1,0x54,'\0',(uint)*(byte *)(local_3 + 0x5426));
  io_board_write(0xf1,0x55,'\0',(uint)*(byte *)(local_3 + 0x542a)); }
 return;
/* ==== F5172 F50D:00A2 F_F5172 */
void F_F5172(void)
 return;
/* ==== F519C F50D:00CC F_F519C (no caller found) */
void F_F519C(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x542a) = param_2._1_1_;
  io_board_write(0xf1,0x55,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x542a)); }
 return;
/* ==== F51F3 F519:0063 F_F51F3 */
void F_F51F3(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x542a) = param_2._1_1_; }
 return;
/* ==== F5236 F519:00A6 F_F5236 (no caller found) */
void F_F5236(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x5422) = param_2._1_1_;
  io_board_write(0xf1,0x59,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x5422)); }
 return;
/* ==== F528D F523:005D F_F528D */
void F_F528D(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x5422) = param_2._1_1_; }
 return;
/* ==== F52D0 F523:00A0 F_F52D0 (no caller found) */
void F_F52D0(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x5426) = param_2._1_1_;
  io_board_write(0xf1,0x54,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x5426)); }
 return;
/* ==== F5327 F52D:0057 F_F5327 */
void F_F5327(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x5426) = param_2._1_1_; }
 return;
/* ==== F536A F52D:009A F_F536A (no caller found) */
void F_F536A(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x541e) = param_2._1_1_;
  io_board_write(0xf1,0x58,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x541e)); }
 return;
/* ==== F53C1 F536:0061 F_F53C1 */
void F_F53C1(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x541e) = param_2._1_1_; }
 return;
/* ==== F5404 F536:00A4 F_F5404 (no caller found) */
void F_F5404(undefined2 param_1,uint param_2)
 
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
    uVar7 = F_FB0E8(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x124);
    iVar4 = (uint)uVar7 - *puVar1;
    iVar6 = ((int)((ulong)uVar7 >> 0x10) - *(int *)((uint)local_8[3] * 4 + 0x126)) -
        (uint)((uint)uVar7 < *puVar1); }
   else {
    uVar7 = F_FB0E8(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x124);
    iVar4 = (uint)uVar7 + *puVar1;
    iVar6 = (int)((ulong)uVar7 >> 0x10) + *(int *)((uint)local_8[3] * 4 + 0x126) +
        (uint)CARRY2((uint)uVar7,*puVar1); }
   uVar5 = (uint)local_9;
   local_16[uVar5 * 2] = iVar4;
   local_16[uVar5 * 2 + 1] = iVar6;
   F_FB10A();
   F_FB050();
   OL = local_16[(uint)local_9 * 2] + D_098E;
   F_F8C14();
   uVar5 = F_F4E29();
   auStack_20[local_9] = uVar5;
   if (auStack_20[local_9] < uVar2) {
    auStack_20[local_9] = uVar2 - auStack_20[local_9]; }
   else {
    auStack_20[local_9] = auStack_20[local_9] + uVar3 * -10; }
   if (auStack_20[local_9] < local_22) {
    local_22 = auStack_20[local_9];
    auStack_20[3] = local_16[(uint)local_9 * 2];
    local_18 = local_16[(uint)local_9 * 2 + 1]; } }
  OL = auStack_20[3] + D_098E;
  F_F8C14();
  F_F4D3A();
  F_F50DC();
  F_F4FEE();
  F_F7F2C();
  F_F7DEA();
  F_F4D3A();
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
    uVar7 = F_FB0E8(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x124);
    iVar4 = (uint)uVar7 - *puVar1;
    iVar6 = ((int)((ulong)uVar7 >> 0x10) - *(int *)((uint)local_8[3] * 4 + 0x126)) -
        (uint)((uint)uVar7 < *puVar1); }
   else {
    uVar7 = F_FB0E8(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x124);
    iVar4 = (uint)uVar7 + *puVar1;
    iVar6 = (int)((ulong)uVar7 >> 0x10) + *(int *)((uint)local_8[3] * 4 + 0x126) +
        (uint)CARRY2((uint)uVar7,*puVar1); }
   uVar5 = (uint)local_9;
   local_16[uVar5 * 2] = iVar4;
   local_16[uVar5 * 2 + 1] = iVar6;
   F_FB10A();
   F_FB050();
   OL = local_16[(uint)local_9 * 2] + D_098E;
   F_F8D87();
   uVar5 = F_F4F83();
   auStack_20[local_9] = uVar5;
   if (auStack_20[local_9] < uVar2) {
    auStack_20[local_9] = uVar2 - auStack_20[local_9]; }
   else {
    auStack_20[local_9] = auStack_20[local_9] + uVar3 * -10; }
   if (auStack_20[local_9] < local_22) {
    local_22 = auStack_20[local_9];
    auStack_20[3] = local_16[(uint)local_9 * 2];
    local_18 = local_16[(uint)local_9 * 2 + 1]; } }
  OL = auStack_20[3] + D_098E;
  F_F8D87();
  F_F4E94();
  F_F5172();
  F_F50B1();
  F_F83E4();
  F_F7EA2();
  F_F4E94(); }
 return;
/* ==== F5922 F540:0522 F_F5922 (no caller found) */
void F_F5922(undefined2 param_1,undefined2 param_2)
 
 if (param_1._1_1_ == '\x06') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 7) && ((byte)iVar2 < 8)) {
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x532c) = in_stack_00000048;
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x532e) = in_stack_0000004a;
   D_098C = 0xff; } }
 if (param_1._1_1_ == '\a') {
  if (((param_2._1_1_ & 0xf) < 7) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 8)) {
   D_098C = param_2._1_1_; } }
 if ((param_1._1_1_ == '\b') && (D_098C != 0xff)) {
  *(u16 *)
  (((int)(uint)D_098C >> 4) * 0x1c + (uint)(D_098C & 0xf) * 4 + 0x532c) =
    stig_X;
  *(u16 *)
  (((int)(uint)D_098C >> 4) * 0x1c + (uint)(D_098C & 0xf) * 4 + 0x532e) =
    stig_Y;
  D_0988 = stig_X;
  D_098A = stig_Y;
  D_098C = 0xff; }
 return;
/* ==== F5A3C F592:011C F_F5A3C */
void F_F5A3C(undefined2 param_1,undefined2 param_2)
 
 if (param_1._1_1_ == '\x06') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 7) && ((byte)iVar2 < 8)) {
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x532c) = in_stack_00000048;
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x532e) = in_stack_0000004a;
   D_098C = 0xff; } }
 if (param_1._1_1_ == '\a') {
  if (((param_2._1_1_ & 0xf) < 7) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 8)) {
   D_098C = param_2._1_1_; } }
 if ((param_1._1_1_ == '\b') && (D_098C != 0xff)) {
  *(u16 *)
  (((int)(uint)D_098C >> 4) * 0x1c + (uint)(D_098C & 0xf) * 4 + 0x532c) =
    stig_X;
  *(u16 *)
  (((int)(uint)D_098C >> 4) * 0x1c + (uint)(D_098C & 0xf) * 4 + 0x532e) =
    stig_Y;
  D_0988 = stig_X;
  D_098A = stig_Y;
  D_098C = 0xff; }
 return;
/* ==== F5B56 F592:0236 F_F5B56 (no caller found) */
void __cdecl16far
F_F5B56(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 if (param_1._1_1_ == '\x03') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 3) && ((byte)iVar2 < 3)) {
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x540c) = param_3._1_1_;
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x540d) = param_4._1_1_;
   D_098D = 0xff; } }
 if (param_1._1_1_ == '\x04') {
  if (((param_2._1_1_ & 0xf) < 3) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 3)) {
   D_098D = param_2._1_1_; } }
 if ((param_1._1_1_ == '\x05') && (D_098D != 0xff)) {
  *(u8 *)(((int)(uint)D_098D >> 4) * 6 + (uint)(D_098D & 0xf) * 2 + 0x540c)
    = D_01CF;
  *(u8 *)(((int)(uint)D_098D >> 4) * 6 + (uint)(D_098D & 0xf) * 2 + 0x540d)
    = D_01D0;
  D_098D = 0xff; }
 return;
/* ==== F5C59 F5B5:0109 F_F5C59 */
void __cdecl16far
F_F5C59(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 if (param_1._1_1_ == '\x03') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 3) && ((byte)iVar2 < 3)) {
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x540c) = param_3._1_1_;
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x540d) = param_4._1_1_;
   D_098D = 0xff; } }
 if (param_1._1_1_ == '\x04') {
  if (((param_2._1_1_ & 0xf) < 3) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 3)) {
   D_098D = param_2._1_1_; } }
 if ((param_1._1_1_ == '\x05') && (D_098D != 0xff)) {
  *(u8 *)(((int)(uint)D_098D >> 4) * 6 + (uint)(D_098D & 0xf) * 2 + 0x540c)
    = D_01CF;
  *(u8 *)(((int)(uint)D_098D >> 4) * 6 + (uint)(D_098D & 0xf) * 2 + 0x540d)
    = D_01D0;
  D_098D = 0xff; }
 return;
/* ==== F5D5C F5B5:020C F_F5D5C (no caller found) */
void F_F5D5C(char param_1)
 if (param_1 == '\0') {
  detector_relays = detector_relays | 0x80;
  io_board_write(0xf2,0xa0,'\0',(uint)detector_relays); }
 if (param_1 == '\x01') {
  detector_relays = detector_relays & 0x7f;
  io_board_write(0xf2,0xa0,'\0',(uint)detector_relays); }
 return;
/* ==== F5DAC F5D5:005C F_F5DAC */
void F_F5DAC(char param_1)
 if (param_1 == '\0') {
  detector_relays = detector_relays | 0x80; }
 if (param_1 == '\x01') {
  detector_relays = detector_relays & 0x7f; }
 return;
/* ==== F5DCE F5D5:007E F_F5DCE (no caller found) */
void F_F5DCE(byte param_1)
 if (param_1 < 8) {
  D_01D9 = D_01D9 & 0x80 | param_1;
  io_board_write(0xf2,0xb0,'\0',(uint)D_01D9); }
 else if ((0x7f < param_1) || (param_1 < 0x88)) {
  D_01D9 = D_01D9 & 0x80 | param_1 & 0x7f; }
 return;
/* ==== F5E29 F5DC:0069 F_F5E29 */
void F_F5E29(byte param_1)
 
 if (7 < param_1) {
  if ((param_1 < 0x80) && (0x87 < param_1)) {
   return; }
  param_1 = param_1 & 0x7f; }
 local_3 = D_01D9 & 0x80;
 D_01D9 = local_3 | param_1;
 return;
/* ==== F5E6A F5DC:00AA F_F5E6A */
void F_F5E6A(char param_1)
 if (param_1 == '\0') {
  D_01D9 = D_01D9 | 0x80;
  io_board_write(0xf2,0xb0,'\0',(uint)D_01D9); }
 if (param_1 == '\x01') {
  D_01D9 = D_01D9 & 0x7f;
  io_board_write(0xf2,0xb0,'\0',(uint)D_01D9); }
 return;
/* ==== F5EBA F5E6:005A F_F5EBA */
void F_F5EBA(char param_1)
 if (param_1 == '\0') {
  D_01D9 = D_01D9 | 0x80; }
 if (param_1 == '\x01') {
  D_01D9 = D_01D9 & 0x7f; }
 return;
/* ==== F5EDC F5E6:007C select_signal (no caller found) */
void select_signal(byte param_1)
 
 if (param_1 < 0x10) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_6 = D_01B2;
    local_4 = D_01B4; }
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
    F_F5E6A('\0');
    local_9 = 2;
    local_4 = D_01BA;
    local_6 = D_01B8; }
   if (param_1 == 3) {
    F_F5E6A('\0');
    local_9 = 3;
    local_4 = D_01BE;
    local_6 = D_01BC; }
   if (param_1 == 4) {
    F_F5E6A('\x01');
    local_9 = 3;
    local_4 = D_01DA;
    local_6 = D_01DC; }
   if (param_1 == 5) {
    local_9 = detector_relays;
    send_2_words(2,0); }
   if (param_1 == 6) {
    local_9 = detector_relays;
    send_2_words(2,1); }
   if (((6 < param_1) && (param_1 < 0xc)) && (param_1 != 8)) {
    local_9 = 1;
    local_4 = D_01C2;
    local_6 = D_01C0;
    pmt_law(D_01C2,(byte *)C22(unaff_SS,&local_7),
        (byte *)C22(unaff_SS,&local_8));
    io_board_write(0xf2,0xb4,'\0',~(uint)local_8);
    io_board_write(0xf2,0xb8,'\0',~(uint)local_7);
    local_4 = 0x400; }
   if (param_1 == 0xc) {
    local_4 = 0x400;
    local_6 = 0x800;
    if (HT_on_flag == '\x01') {
     detector_relays = detector_relays | 0x40; }
    io_board_write(0xf2,0xbd,-0x3c,~lvse_brightness);
    lVar2 = C22(lvse_contrast,0xc4);
    bVar1 = 0xbc;
    goto LAB_f000_61e7; } }
  detector_relays = detector_relays & 0xbf; }
 else {
  if (0x17 < param_1) goto LAB_f000_61f3;
  if ((param_1 != 0x16) && (param_1 != 0x14)) {
   local_4 = D_01C2;
   pmt_law(D_01C2,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8))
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
   io_board_write(0xf2,0xbd,-0x3c,~lvse_brightness);
   io_board_write(0xf2,0xbc,-0x3c,lvse_contrast); }
  else {
   local_6 = D_01C0;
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
    local_6 = D_01B2;
    local_4 = D_01B4; }
   else {
    local_6 = brightness;
    local_4 = contrast; }
   pmt_law(local_4,(u8 *)C22(unaff_SS,&local_7),
       (u8 *)C22(unaff_SS,&local_8));
   local_9 = 0; }
  else {
   if (param_1 == 2) {
    F_F5EBA('\0');
    local_9 = 2;
    local_4 = D_01BA;
    local_6 = D_01B8; }
   if (param_1 == 3) {
    F_F5EBA('\0');
    local_9 = 3;
    local_4 = D_01BE;
    local_6 = D_01BC; }
   if (param_1 == 4) {
    F_F5EBA('\x01');
    local_9 = 3;
    local_6 = D_01DC; }
   if (param_1 == 5) {
    local_9 = detector_relays; }
   if (param_1 == 6) {
    local_9 = detector_relays; }
   if (((6 < param_1) && (param_1 < 0xc)) && (param_1 != 8)) {
    local_9 = 1;
    local_4 = D_01C2;
    local_6 = D_01C0;
    pmt_law(D_01C2,(u8 *)C22(unaff_SS,&local_7),
        (u8 *)C22(unaff_SS,&local_8)); }
   if (param_1 == 0xc) goto LAB_f000_63db; }
  detector_relays = detector_relays & 0xbf; }
 else {
  if (0x17 < param_1) goto LAB_f000_647b;
  if ((param_1 != 0x16) && (param_1 != 0x14)) {
   local_4 = D_01C2;
   pmt_law(D_01C2,(u8 *)C22(unaff_SS,&local_7),
       (u8 *)C22(unaff_SS,&local_8)); }
  if (signal_now < 0x10) {
   local_4 = 0;
   pmt_law(0,(u8 *)C22(unaff_SS,&local_7),(u8 *)C22(unaff_SS,&local_8))
   ; }
  local_9 = 1;
  if (param_1 != 0x17) {
   local_6 = D_01C0;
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
/* ==== F64B8 F64B:0008 F_F64B8 */
void F_F64B8(byte param_1)
 
 D_01D1 = D_01D1 & 0x7f;
 if (param_1 < 3) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_4 = 0xd;
    local_3 = 0; }
   else {
    local_4 = 0xc;
    local_3 = 0;
    D_01D1 = D_01D1 | 0x80; } }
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
 D_0986 = param_1;
 D_01D1 = D_01D1 & 0x83;
 detector_relays = detector_relays & 0xf3 | local_3;
 io_board_write(0xf3,0x84,'\0',0);
 io_board_write(0xf2,0xa0,'\0',(uint)detector_relays);
 io_board_write(0xf3,0x80,'\0',(uint)local_4);
 F_F8874();
 F_F50DC();
 F_F4FEE();
 F_F7DEA();
 D_0986 = param_1;
 return;
/* ==== F6592 F64B:00E2 F_F6592 */
void F_F6592(byte param_1)
 
 D_0991 = param_1;
 D_01D1 = D_01D1 & 0x7f;
 if (param_1 < 3) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_3 = 0; }
   else {
    local_3 = 0;
    D_01D1 = D_01D1 | 0x80; } }
  else {
   local_3 = 4; } }
 else {
  if (param_1 < 4) {
   local_3 = 8; }
  else {
   local_3 = 0xc; }
  if (param_1 == 5) {
   local_3 = 0xc; } }
 D_0986 = param_1;
 D_01D1 = D_01D1 & 0x83;
 detector_relays = detector_relays & 0xf3 | local_3;
 F_F8A72();
 F_F5172();
 F_F50B1();
 F_F7EA2();
 D_0986 = param_1;
 return;
/* ==== F6638 F64B:0188 F_F6638 (no caller found) */
undefined1 F_F6638(void)
 return detector_relays;
/* ==== F6649 F64B:0199 F_F6649 (no caller found) */
undefined1 F_F6649(void)
 return D_5432;
/* ==== F665A F64B:01AA F_F665A (no caller found) */
undefined1 F_F665A(void)
 return D_0990;
/* ==== F666B F64B:01BB F_F666B (no caller found) */
undefined1 F_F666B(void)
 return D_01D1;
/* ==== F667C F64B:01CC F_F667C (no caller found) */
void F_F667C(undefined2 *param_1)
 *param_1 = D_5434;
 ((u16 *)param_1)[1] = D_5436;
 return;
/* ==== F6698 F64B:01E8 F_F6698 */
undefined1 F_F6698(void)
 return D_0991;
/* ==== F66AA F66A:000A F_F66AA */
void F_F66AA(char param_1)
 
 if (param_1 == '\x01') {
  local_3 = 0x21;
  D_01D4._1_1_ = 1;
  F_F6786((byte)D_01D4 | 0xc00); }
 if (param_1 == '\0') {
  local_3 = 0;
  D_01D4._1_1_ = 0;
  io_board_write(0xf0,0x10,'\0',0xf); }
 io_board_write(0xf3,0x84,'\0',0);
 io_board_write(0xf3,0x88,'\0',(uint)local_3);
 return;
/* ==== F6735 F66A:0095 F_F6735 */
void F_F6735(char param_1)
 if (param_1 == '\x01') {
  D_01D4._1_1_ = 1;
  F_F6926((byte)D_01D4 | 0xc00); }
 if (param_1 == '\0') {
  D_01D4._1_1_ = 0; }
 return;
/* ==== F6786 F678:0006 F_F6786 */
void F_F6786(uint param_1)
 
 if (param_1 >> 8 == 0xc) {
  D_01D4 = param_1 & 0xff; }
 if (param_1 >> 8 == 0x2c) {
  uVar1 = (int)(char)param_1 + D_01D4;
  D_01D4 = uVar1 & 0xff;
  if (0xff < (int)uVar1) {
   D_01D4 = 0xff; }
  if ((int)uVar1 < 0) {
   D_01D4 = 0; } }
 if (D_01D4._1_1_ == '\x01') {
  local_5 = magnification >> 5;
  uVar1 = (uint)*(byte *)((magnification & 0x1f) + 0xe);
  iVar3 = 0;
  F_FB0E8(0x12,0);
  uVar1 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 0x12;
  F_FB0E8(uVar1,0);
  local_4 = F_FAF4F(uVar2,iVar3);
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
  F_FB0E8(D_01D4,0);
  uVar1 = F_FAF4F(uVar1,iVar3);
  io_board_write(0xf0,9,'(',uVar1);
  io_board_write(0xf0,0x10,'\0',(uint)local_5); }
 return;
/* ==== F6926 F678:01A6 F_F6926 */
void F_F6926(uint param_1)
 
 if (param_1 >> 8 == 0xc) {
  D_01D4 = param_1 & 0xff; }
 if (param_1 >> 8 == 0x2c) {
  uVar1 = (int)(char)param_1 + D_01D4;
  D_01D4 = uVar1 & 0xff;
  if (0xff < (int)uVar1) {
   D_01D4 = 0xff; }
  if ((int)uVar1 < 0) {
   D_01D4 = 0; } }
 if (D_01D4._1_1_ == '\x01') {
  uVar1 = (uint)*(byte *)((magnification & 0x1f) + 0xe);
  iVar3 = 0;
  F_FB0E8(0x12,0);
  uVar1 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 0x12;
  F_FB0E8(uVar1,0);
  F_FAF4F(uVar2,iVar3);
  iVar3 = 0;
  uVar1 = 0xff;
  F_FB0E8(D_01D4,0);
  F_FAF4F(uVar1,iVar3); }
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
/* ==== F6BF6 F6BF:0006 F_F6BF6 */
void F_F6BF6(undefined2 param_1,undefined2 param_2)
 focus_distance = param_2;
 return;
/* ==== F6C08 F6BF:0018 F_F6C08 */
undefined2 F_F6C08(void)
 return focus_distance;
/* ==== F6C17 F6BF:0027 F_F6C17 (no caller found) */
void F_F6C17(uint param_1,uint param_2)
 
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
   F_FB0E8(local_6,0);
   uVar1 = F_FAEBA(0xfff,0);
   OL = uVar1 + OL;
   iVar2 = F_FAF04();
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
  F_F8C14();
  F_F4D3A();
  F_F8874();
  F_F50DC();
  F_F4FEE();
  F_F7F2C();
  F_F7DEA();
  io_board_write(0xf0,0,' ',OL_fine);
  io_board_write(0xf0,4,'$',OL);
  F_F4D3A(); }
 else {
  if (param_1 == 0x900) {
   OL = param_2;
   F_F8C14();
   F_F4D3A();
   F_F50DC();
   F_F4FEE();
   F_F7F2C();
   F_F7DEA();
   io_board_write(0xf0,4,'$',OL);
   F_F4D3A(); }
  if (param_1 == 0x901) {
   OL_fine = param_2;
   io_board_write(0xf0,0,' ',param_2); } }
 return;
/* ==== F6E53 F6BF:0263 F_F6E53 (no caller found) */
void F_F6E53(uint param_1,uint param_2)
 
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
   F_FB0E8(local_6,0);
   uVar1 = F_FAEBA(0xfff,0);
   OL = uVar1 + OL;
   iVar2 = F_FAF04();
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
  F_F8D87();
  F_F4E94();
  F_F8A72();
  F_F5172();
  F_F50B1();
  F_F83E4();
  F_F7EA2();
  F_F4E94(); }
 else {
  if (param_1 == 0x900) {
   OL = param_2;
   F_F8D87();
   F_F4E94();
   F_F5172();
   F_F50B1();
   F_F83E4();
   F_F7EA2();
   F_F4E94(); }
  if (param_1 == 0x901) {
   OL_fine = param_2; } }
 return;
/* ==== F703E F6BF:044E F_F703E (no caller found) */
void F_F703E(int param_1,uint param_2)
 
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
  F_FB0E8(0x7ff,0);
  local_4 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_6 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = local_4 + 0x800;
  local_a = 0x800 - local_6;
  local_c = local_6 + 0x800;
  local_e = local_4 + 0x800; }
 if ((local_10 < 0xb5) && (0x5a < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_4 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_6 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = 0x800 - local_4;
  local_a = 0x800 - local_6;
  local_c = local_6 + 0x800;
  local_e = 0x800 - local_4; }
 if ((local_10 < 0x10f) && (0xb4 < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_4 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_6 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = 0x800 - local_4;
  local_a = local_6 + 0x800;
  local_c = 0x800 - local_6;
  local_e = 0x800 - local_4; }
 if ((local_10 < 0x169) && (0x10e < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_4 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_6 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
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
/* ==== F74B2 F703:0482 F_F74B2 */
void F_F74B2(int param_1,uint param_2)
 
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
  F_FB0E8(0x7ff,0);
  F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF75(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF75(uVar2,iVar3); }
 if ((local_10 < 0xb5) && (0x5a < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF75(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF75(uVar2,iVar3); }
 if ((local_10 < 0x10f) && (0xb4 < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF75(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  F_FAF75(uVar2,iVar3); }
 if ((local_10 < 0x169) && (0x10e < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_4 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB0E8(0x7ff,0);
  local_6 = F_FAF4F(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB0E8(0x7ff,0);
  uVar1 = F_FAF75(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  D_0992 = local_4 + 0x800;
  D_0994 = local_6 + 0x800;
  D_0996 = 0x800 - local_6;
  D_0998 = local_4 + 0x800; }
 return;
/* ==== F78E6 F703:08B6 F_F78E6 */
undefined2 F_F78E6(void)
 return D_0992;
/* ==== F78F5 F703:08C5 F_F78F5 */
undefined2 F_F78F5(void)
 return D_0994;
/* ==== F7904 F703:08D4 F_F7904 */
undefined2 F_F7904(void)
 return D_0996;
/* ==== F7913 F703:08E3 F_F7913 */
undefined2 F_F7913(void)
 return D_0998;
/* ==== F7922 F703:08F2 F_F7922 (no caller found) */
void F_F7922(void)
 
 uVar1 = F_F78E6();
 io_board_write(0xf3,0x99,-0x5c,uVar1);
 uVar1 = F_F78F5();
 io_board_write(0xf3,0x98,-0x5c,uVar1);
 uVar1 = F_F7904();
 io_board_write(0xf3,0x9d,-0x58,uVar1);
 uVar1 = F_F7913();
 io_board_write(0xf3,0x9c,-0x58,uVar1);
 return;
/* ==== F7981 F703:0951 F_F7981 (no caller found) */
void F_F7981(void)
 io_board_write(0xf3,0x99,-0x5c,0xfff);
 io_board_write(0xf3,0x98,-0x5c,0x800);
 io_board_write(0xf3,0x9d,-0x58,0x800);
 io_board_write(0xf3,0x9c,-0x58,0xfff);
 return;
/* ==== F79DC F79D:000C F_F79DC */
void F_F79DC(uint param_1)
 
 if ((param_1 >> 8 == 0xd) && (magnification = (byte)param_1, 0x87 < (byte)param_1)) {
  magnification = 0x87; }
 if (param_1 >> 8 == 0x2d) {
  local_6 = (uint)magnification + (int)(char)(byte)param_1;
  if (local_6 < 0) {
   local_6 = 0; }
  if (0x87 < local_6) {
   local_6 = 0x87; }
  magnification = (byte)local_6; }
 F_F8874();
 F_F50DC();
 F_F4FEE();
 return;
/* ==== F7A5F F79D:008F F_F7A5F */
void F_F7A5F(uint param_1)
 
 if ((param_1 >> 8 == 0xd) && (magnification = (byte)param_1, 0x87 < (byte)param_1)) {
  magnification = 0x87; }
 if (param_1 >> 8 == 0x2d) {
  local_6 = (uint)magnification + (int)(char)(byte)param_1;
  if (local_6 < 0) {
   local_6 = 0; }
  if (0x87 < local_6) {
   local_6 = 0x87; }
  magnification = (byte)local_6; }
 F_F8A72();
 F_F5172();
 F_F50B1();
 return;
/* ==== F7AE2 F79D:0112 F_F7AE2 (no caller found) */
void F_F7AE2(uint param_1)
 if ((param_1 & 0xff00) == 0) {
  kV_index = (byte)param_1; }
 else {
  if ((param_1 == 0x2001) && (kV_index != 0)) {
   kV_index = kV_index - 1; }
  if ((param_1 == 0x2000) && (kV_index < 0x36)) {
   kV_index = kV_index + 1; } }
 D_098C = 0xff;
 D_098D = 0xff;
 F_F7DD2();
 F_F7BEE('\x01');
 F_F8C14();
 F_F4D3A();
 F_F8874();
 F_F50DC();
 F_F4FEE();
 F_F7F2C();
 F_F7DEA();
 F_F4D3A();
 return;
/* ==== F7B68 F7AE:0088 F_F7B68 */
void F_F7B68(uint param_1)
 if ((param_1 & 0xff00) == 0) {
  kV_index = (byte)param_1; }
 else {
  if ((param_1 == 0x2001) && (kV_index != 0)) {
   kV_index = kV_index - 1; }
  if ((param_1 == 0x2000) && (kV_index < 0x36)) {
   kV_index = kV_index + 1; } }
 D_098C = 0xff;
 D_098D = 0xff;
 F_F7DDE();
 F_F7C3E('\x01');
 F_F8D87();
 F_F4E94();
 F_F8A72();
 F_F5172();
 F_F50B1();
 F_F83E4();
 F_F7EA2();
 F_F4E94();
 return;
/* ==== F7BEE F7BE:000E F_F7BEE */
void F_F7BEE(char param_1)
 D_469E = 0;
 if (param_1 == '\x01') {
  F_F7DD2();
  F_F7DBA();
  AFC = 0x800;
  io_board_write(0xf0,8,'(',0x800);
  F_F8C14();
  F_F4D3A();
  set_ACC_REF_from_kV_unused(); }
 return;
/* ==== F7C3E F7BE:005E F_F7C3E */
void F_F7C3E(char param_1)
 D_469E = 0;
 if (param_1 == '\x01') {
  F_F7DDE();
  F_F7DC6();
  AFC = 0x800;
  F_F8D87();
  F_F4E94();
  F_F7D24(); }
 return;
/* ==== F7C7A F7C7:000A set_ACC_REF_from_kV_unused */
void set_ACC_REF_from_kV_unused(void)
 
 local_4 = *(uint *)((uint)kV_index * 2 + 0x2e);
 uVar1 = local_4 >> 7;
 bVar2 = (byte)uVar1 * -2 + 0x50;
 D_469E = D_469E + 1;
 if (D_469E < (byte)uVar1) {
  local_4 = local_4 + (uint)D_469E * -0x80; }
 else {
  if (D_469E < 0x4f) {
   local_4 = (((uint)D_469E - (uVar1 & 0xff)) - (uint)bVar2) * 0x80; }
  if ((uint)D_469E < (uVar1 & 0xff) + (uint)bVar2) {
   local_4 = 0; } }
 io_board_write(0xf0,1,' ',local_4);
 return;
/* ==== F7D24 F7C7:00B4 F_F7D24 */
void F_F7D24(void)
 D_469E = D_469E + '\x01';
 return;
/* ==== F7DBA F7DB:000A F_F7DBA */
undefined2 F_F7DBA(void)
 return 0x40;
/* ==== F7DC6 F7DB:0016 F_F7DC6 */
undefined2 F_F7DC6(void)
 return 0x40;
/* ==== F7DD2 F7DD:0002 F_F7DD2 */
undefined2 F_F7DD2(void)
 return 0x40;
/* ==== F7DDE F7DD:000E F_F7DDE */
undefined2 F_F7DDE(void)
 return 0x40;
/* ==== F7DEA F7DE:000A F_F7DEA */
void F_F7DEA(void)
 
 if (D_098D == -1) {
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
  D_01CF = *(byte *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x540c);
  D_01D0 = *(byte *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x540d);
  io_board_write(0xf1,0x75,'\0',(uint)D_01CF);
  io_board_write(0xf1,0x74,'\0',(uint)D_01D0); }
 return;
/* ==== F7EA2 F7DE:00C2 F_F7EA2 */
void F_F7EA2(void)
 
 if (D_098D == -1) {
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
  D_01CF = *(u8 *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x540c);
  D_01D0 = *(u8 *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x540d); }
 return;
/* ==== F7F2C F7F2:000C F_F7F2C */
void F_F7F2C(void)
 
 if (D_098C == -1) {
  F_FA9E5();
  F_FAB68();
  F_FA991();
  F_FAB68();
  F_FA996();
  uVar4 = fp_to_int();
  iVar1 = D_6B0C - (int)uVar4;
  F_FA9E5();
  F_FAB68();
  F_FA991();
  F_FAB68();
  F_FA996();
  fp_to_int();
  F_FA9E5();
  F_FAB68();
  F_FA991();
  F_FAB68();
  F_FA996();
  uVar4 = fp_to_int();
  iVar2 = (int)uVar4;
  D_0988 = iVar1 - iVar2;
  if (0xfff < iVar1 - iVar2) {
   D_0988 = 0xfff; }
  if (iVar1 - iVar2 < 0) {
   D_0988 = 0; }
  stig_X = D_0988 + 0x80c3;
  if (0xfff < D_0988 + -0x7f3d) {
   stig_X = 0xfff; }
  if (D_0988 + -0x7f3d < 0) {
   stig_X = 0; }
  iVar1 = stig_Y - D_098A;
  F_FA9E5();
  F_FAB68();
  F_FA991();
  F_FAB68();
  F_FA996();
  uVar4 = fp_to_int();
  iVar2 = D_6B0E - (int)uVar4;
  F_FA9E5();
  F_FAB68();
  F_FA991();
  F_FAB68();
  F_FA996();
  fp_to_int();
  F_FA9E5();
  F_FAB68();
  F_FA991();
  F_FAB68();
  F_FA996();
  uVar4 = fp_to_int();
  iVar3 = (int)uVar4;
  D_098A = iVar2 - iVar3;
  if (0xfff < iVar2 - iVar3) {
   D_098A = 0xfff; }
  if (iVar2 - iVar3 < 0) {
   D_098A = 0; }
  stig_Y = D_098A + iVar1; }
 io_board_write(0xf0,0xd,',',stig_X);
 io_board_write(0xf0,0xc,',',stig_Y);
 return;
/* ==== F83E4 F7F2:04C4 F_F83E4 */
void F_F83E4(void)
 
 if (D_098C == -1) {
  F_FA9E5();
  F_FAB68();
  F_FA991();
  F_FAB68();
  F_FA996();
  uVar4 = fp_to_int();
  iVar1 = D_6340 - (int)uVar4;
  uStack0006 = 0xf9c6;
  uStack0004 = 0x85ea;
  F_FA9E5();
  uStack000c = 0xf9c6;
  uStack000a = 0x85f7;
  F_FAB68();
  uStack0014 = 0xf9c6;
  uStack0012 = 0x85fc;
  F_FA991();
  uStack0018 = 0xf9c6;
  uStack0016 = 0x8606;
  F_FAB68();
  uStack0020 = 0xf9c6;
  uStack001e = 0x860b;
  F_FA996();
  uStack0024 = 0xf9c6;
  uStack0022 = 0x8610;
  fp_to_int();
  uStack0028 = 0xf9c6;
  uStack0026 = 0x8641;
  F_FA9E5();
  uStack002e = 0xf9c6;
  uStack002c = 0x864e;
  F_FAB68();
  uStack0036 = 0xf9c6;
  uStack0034 = 0x8653;
  F_FA991();
  uStack003a = 0xf9c6;
  uStack0038 = 0x865f;
  F_FAB68();
  uStack0042 = 0xf9c6;
  uStack0040 = 0x8664;
  F_FA996();
  uStack0046 = 0xf9c6;
  uStack0044 = 0x8669;
  uVar4 = fp_to_int();
  iVar2 = (int)uVar4;
  D_0988 = iVar1 - iVar2;
  if (0xfff < iVar1 - iVar2) {
   D_0988 = 0xfff; }
  if (iVar1 - iVar2 < 0) {
   D_0988 = 0; }
  stig_X = D_0988 + -0x7a85;
  if (0xfff < D_0988 + -0x7a85) {
   stig_X = 0xfff; }
  if (D_0988 + -0x7a85 < 0) {
   stig_X = 0; }
  iVar1 = stig_Y - D_098A;
  uStack004a = 0xf9c6;
  uStack0048 = 0x8708;
  F_FA9E5();
  uStack0050 = 0xf9c6;
  uStack004e = 0x8715;
  F_FAB68();
  uStack0058 = 0xf9c6;
  uStack0056 = 0x871a;
  F_FA991();
  uStack005c = 0xf9c6;
  uStack005a = 0x8724;
  F_FAB68();
  uStack0064 = 0xf9c6;
  uStack0062 = 0x8729;
  F_FA996();
  uStack0068 = 0xf9c6;
  uStack0066 = 0x872e;
  uVar4 = fp_to_int();
  iVar2 = D_6342 - (int)uVar4;
  uStack006c = 0xf9c6;
  uStack006a = 0x8793;
  F_FA9E5();
  uStack0072 = 0xf9c6;
  uStack0070 = 0x87a0;
  F_FAB68();
  uStack007a = 0xf9c6;
  uStack0078 = 0x87a5;
  F_FA991();
  uStack007e = 0xf9c6;
  uStack007c = 0x87af;
  F_FAB68();
  uStack0086 = 0xf9c6;
  uStack0084 = 0x87b4;
  F_FA996();
  uStack008a = 0xf9c6;
  uStack0088 = 0x87b9;
  fp_to_int();
  uStack008e = 0xf9c6;
  uStack008c = 0x87ea;
  F_FA9E5();
  uStack0094 = 0xf9c6;
  uStack0092 = 0x87f7;
  F_FAB68();
  uStack009c = 0xf9c6;
  uStack009a = 0x87fc;
  F_FA991();
  uStack00a0 = 0xf9c6;
  uStack009e = 0x8808;
  F_FAB68();
  uStack00a8 = 0xf9c6;
  uStack00a6 = 0x880d;
  F_FA996();
  uStack00ac = 0xf9c6;
  uStack00aa = 0x8812;
  uVar4 = fp_to_int();
  iVar3 = (int)uVar4;
  D_098A = iVar2 - iVar3;
  if (0xfff < iVar2 - iVar3) {
   D_098A = 0xfff; }
  if (iVar2 - iVar3 < 0) {
   D_098A = 0; }
  stig_Y = D_098A + iVar1; }
 return;
/* ==== F8874 F887:0004 F_F8874 */
/* WARNING: Removing unreachable block (ram,0x000f89f0) */
void F_F8874(void)
 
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
   F_FB0E8(0x79e,0);
   F_FAF4F(uVar3,iVar4);
   F_FAB68();
   F_FABF4();
   uVar2 = fp_to_int();
   uVar3 = (uint)uVar2;
   if (0xfff < uVar3) {
    local_4 = local_4 - 1;
    uVar3 = uVar3 / 10; }
   if ((uVar3 < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1; }
   uVar2 = F_FB0E8(in_stack_0000fff8,0);
   if (0x8d06db < uVar2) {
    local_4 = local_4 - 1; }
   D_5432 = (byte)(local_4 + 1) & 3;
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
/* ==== F8A72 F887:0202 F_F8A72 */
/* WARNING: Removing unreachable block (ram,0x000f8bee) */
void F_F8A72(void)
 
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
   F_FB0E8(0x79e,0);
   F_FAF4F(uVar3,iVar4);
   F_FAB68();
   F_FABF4();
   uVar2 = fp_to_int();
   local_a = (uint)uVar2;
   if (0xfff < local_a) {
    local_4 = local_4 - 1;
    local_a = local_a / 10; }
   if ((local_a < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1; }
   uVar2 = F_FB0E8(in_stack_0000fff8,0);
   if (0x8d06db < uVar2) {
    local_4 = local_4 - 1; }
   D_5432 = local_4 + 1 & 3;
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
/* ==== F8C14 F8C1:0004 F_F8C14 */
void F_F8C14(void)
 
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
 local_10 = (OL - D_098E) + local_10;
 uVar3 = F_FB0E8(local_10,0);
 uVar4 = F_FB0E8(100,0);
 local_4 = (int)((ulong)uVar3 >> 0x10);
 local_6 = (uint)uVar3;
 iVar2 = (int)((ulong)uVar4 >> 0x10);
 uVar1 = (uint)uVar4;
 if (local_11 == '\b') {
  iVar2 = local_4 + iVar2 + (uint)CARRY2(local_6,uVar1); }
 else {
  iVar2 = (local_4 - iVar2) - (uint)(local_6 < uVar1); }
 F_FAC2F();
 F_FABF6();
 D_5434 = iVar2;
 D_5436 = uVar1;
 return;
/* ==== F8D87 F8C1:0177 F_F8D87 */
void F_F8D87(void)
 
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
 local_10 = (OL - D_098E) + local_10;
 uVar3 = F_FB0E8(local_10,0);
 uVar4 = F_FB0E8(100,0);
 local_4 = (int)((ulong)uVar3 >> 0x10);
 local_6 = (uint)uVar3;
 iVar2 = (int)((ulong)uVar4 >> 0x10);
 uVar1 = (uint)uVar4;
 if (local_11 == '\b') {
  iVar2 = local_4 + iVar2 + (uint)CARRY2(local_6,uVar1); }
 else {
  iVar2 = (local_4 - iVar2) - (uint)(local_6 < uVar1); }
 F_FAC2F();
 F_FABF6();
 D_5434 = iVar2;
 D_5436 = uVar1;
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
  bVar2 = F_F9124();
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
/* ==== F9124 F912:0004 F_F9124 */
char F_F9124(void)
 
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
 if (D_54B8 != '\0') {
  out(6,0);
  out(0xf812,0x35);
  D_5567 = D_5567 - 1;
  if (D_5567 == 0) {
   D_54B8 = '\0';
   if (bus_state == -0x10) {
    tx_read = D_54BB;
LAB_f000_91bf:
    bus_state = -4; }
   else if (bus_state == -2) {
    bus_state = -6; }
   else if (bus_state == -0xd) {
    D_556B = D_556B + 1;
    if (D_556B < 0xb) goto LAB_f000_91bf;
    bus_state = -6;
    D_556B = 1; }
   else if (bus_state == -5) {
    if (D_5565 < 0x60) {
     if (D_5565 == 0) goto LAB_f000_921d; }
    else {
     bus_state = -2;
     D_5565 = 0;
     D_556B = 1;
     D_54BA = 0; } }
   else {
LAB_f000_921d:
    D_5563 = 0xff;
    bus_state = -6;
    D_5565 = 0;
    D_54BA = 0;
    D_54BB = 0; }
   D_54E1 = 0xff;
   D_5562 = rx_write;
   D_5564 = '\0'; }
LAB_f000_94bd:
  out(0xf810,local_3);
  bVar1 = in(0xf816);
  bVar1 = bVar1 & 0xfd;
  uVar2 = 0xf816;
  goto LAB_f000_94cd; }
 if (D_5567 == 0) {
  out(0xf812,0x31);
  D_54BD = '\0';
  goto LAB_f000_925c; }
 if ((1 < D_5567) && (D_5567 < 3)) {
  out(6,1);
  if (bus_state == -2) {
   local_3 = *(byte *)(D_54BA + 0x54be);
   D_5563 = *(u8 *)(D_54BA + 0x54be);
   if (*(char *)(D_54BA + 0x54be) != '\0') {
    if (D_54BD == '\0') {
     D_5567 = D_5567 - 1;
LAB_f000_92ca:
     D_54BA = D_54BA + 1; }
    goto LAB_f000_92ce; }
   local_3 = 0xfe;
   bus_state = -4;
   D_5567 = 0;
   D_556B = 1; }
  else if (bus_state == -5) {
   if (D_54BD == '\0') {
    D_5567 = D_5567 - 1;
    local_3 = 0xfb; }
   else {
    if (*(char *)(D_54BA + 0x54be) != '\0') {
     local_3 = *(byte *)(D_54BA + 0x54be);
     goto LAB_f000_92ca; }
    local_3 = D_5565 + 0x21;
    D_5565 = D_5565 + 1;
    if (0x5f < D_5565) {
     local_3 = 0xfd; } }
LAB_f000_92ce:
   D_54BD = D_54BD + '\x01'; }
  else if ((bus_state == -3) || (bus_state == -0xb)) {
   local_3 = my_address; }
  else if (bus_state == -6) {
   local_3 = 0xfa; }
  else if (bus_state == -4) {
   local_3 = D_5565; }
  else if (bus_state == -0xf) {
   bVar1 = D_5567 - 1;
   if (D_54BD == '\0') {
    local_3 = 0xf1;
    D_54BA = *(char *)(tx_read + 0x5438) + 2;
    D_54BB = tx_read;
    D_5564 = '\0';
    D_5567 = bVar1; }
   else if (D_54BA == 0) {
    local_3 = -D_5564; }
   else {
    D_5564 = D_5564 + *(char *)(D_54BB + 0x5438);
    local_3 = *(byte *)(D_54BB + 0x5438);
    D_54BB = D_54BB + 1;
    D_5567 = bVar1;
    if (0x7f < D_54BB) {
     D_54BB = 0; } }
   D_54BD = D_54BD + '\x01';
   D_54BA = D_54BA - 1; }
  else if (bus_state == -7) {
   local_3 = 0xf9; }
LAB_f000_925c:
  D_5567 = D_5567 + 1;
  goto LAB_f000_94bd; }
 D_5567 = D_5567 + 1;
 if (D_5567 < 5) goto LAB_f000_94bd;
 out(6,0);
 if (bus_state == -6) {
  if (my_address == 0x20) {
   D_5567 = 0;
   D_54B8 = '\0';
   if (D_556B == 0) {
    bus_state = -5;
    D_54BA = 1; }
   else {
    D_556B = D_556B + 1;
    if (D_556B < 0xb) {
     bus_state = -2;
     D_54BA = 0; }
    else {
     D_556B = 0; } } }
  else {
   D_54B8 = '\x01';
   D_5567 = 0x65; }
  D_5565 = 0;
LAB_f000_944b:
  bVar1 = in(0xf816);
  bVar1 = bVar1 & 0xfd;
  uVar2 = 0xf816; }
 else {
  if (bus_state == -5) {
   D_5567 = 0xb;
LAB_f000_9462:
   D_54B8 = '\x01';
   goto LAB_f000_944b; }
  if (bus_state == -2) {
   D_5567 = 0x33;
   goto LAB_f000_9462; }
  if (bus_state == -4) {
   bus_state = -0xd;
   D_54B8 = '\x01';
   D_5567 = 0xb;
   goto LAB_f000_944b; }
  if (bus_state == -0xf) {
   D_5567 = 0xb;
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
 ((u8 *)&rx_ring)[D_5562] = uVar1;
 bVar2 = in(0xf812);
 if ((bVar2 & 0x38) != 0) {
  out(0xf812,0x35);
  D_5562 = rx_write;
  ((u8 *)&rx_ring)[rx_write] = 0; }
 out(0xf800,0x26);
 D_5564 = D_5564 + ((u8 *)&rx_ring)[D_5562];
 if (D_54B8 != '\0') {
  D_5567 = D_5567 + '\x01'; }
 if (((D_5562 == rx_write) && (D_54E1 == 0xff)) &&
  (((u8 *)&rx_ring)[D_5562] != '\0')) {
  D_5564 = '\0';
  D_5567 = '3';
  D_54B8 = '\x01';
  if ((((u8 *)&rx_ring)[D_5562] == -6) && (bus_state != -0xc)) {
   D_5565 = 0;
   D_54BA = 0;
   D_54BB = '\0';
   if (my_address == ' ') {
    bus_state = -6;
LAB_f000_95a7:
    D_5567 = '\0';
    D_54B8 = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   else if (D_556B == '\0') {
    bus_state = -0xb; }
   else {
    bus_state = -3; } }
  else if (bus_state == -0xd) {
   if (((u8 *)&rx_ring)[D_5562] == my_address) {
    if (tx_read == tx_write) {
     bus_state = -4; }
    else {
     bus_state = -0xf; }
    D_5567 = '\0';
    D_54B8 = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   else if (((u8 *)&rx_ring)[D_5562] == -0xf) {
    bus_state = -0xc; }
LAB_f000_962b:
   D_556B = '\x01'; }
  else if (bus_state == -3) {
   if (((u8 *)&rx_ring)[D_5562] == my_address) {
    if (D_54BB != my_address) {
     D_54BB = my_address;
     goto LAB_f000_95a7; } }
   else if (((u8 *)&rx_ring)[D_5562] == -2) {
LAB_f000_9676:
    bus_state = -0xd; }
   else if (D_54BB != my_address) {
    D_5565 = ((u8 *)&rx_ring)[D_5562]; } }
  else if (bus_state == -0xb) {
   if ((((u8 *)&rx_ring)[D_5562] == -5) && (D_54BA != 0xfd)) {
    D_54BA = 0xfb; }
   else if ((D_54BA == 0xfb) &&
       (D_54BA = 0, ((u8 *)&rx_ring)[D_5562] == my_address)) {
    D_5567 = '\0';
    D_54B8 = '\0';
    D_54BA = 0xfd;
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   if (((u8 *)&rx_ring)[D_5562] == -3) {
    bus_state = -3;
    goto LAB_f000_962b; } }
  else if (bus_state == -5) {
   if (D_5565 == 0) {
    if (((u8 *)&D_54BD)[D_54BA] !=
      ((u8 *)&rx_ring)[D_5562]) {
     D_54BA = D_54BA - 1; } }
   else if ((uint)(byte)((u8 *)&rx_ring)[D_5562] == D_5565 + 0x20) {
    *(u8 *)(D_54BA + 0x54be) = ((u8 *)&rx_ring)[D_5562];
    D_54BA = D_54BA + 1;
    *(u8 *)(D_54BA + 0x54be) = 0; }
   D_5567 = '\0';
   D_54B8 = '\0'; }
  else {
   if (bus_state == -0x10) {
LAB_f000_9785:
    bus_state = -4;
    goto LAB_f000_95a7; }
   if (bus_state == -0xc) {
    D_54DF = ((u8 *)&rx_ring)[D_5562] + '\x01';
    D_54E1 = ((u8 *)&rx_ring)[D_5562];
    D_5564 = ((u8 *)&rx_ring)[D_5562]; }
   else if (bus_state == -0xe) {
    if ((((u8 *)&rx_ring)[D_5562] == -0xf) && (D_54BD != -0xc)) {
     D_54BD = -0xf; }
    else if (D_54BD == -0xf) {
     D_54BD = -0xc;
     D_54DF = ((u8 *)&rx_ring)[D_5562] + '\x01'; }
    else {
     if (D_54BD != -0xc) {
      if (((u8 *)&rx_ring)[D_5562] != my_address) goto LAB_f000_9676;
      if (tx_read != tx_write) {
       bus_state = -0xf;
       goto LAB_f000_95a7; }
      goto LAB_f000_9785; }
     if (D_54DF == '\0') {
      D_54E1 = 0xff;
      D_5562 = rx_write;
      D_5564 = '\0';
      ((u8 *)&rx_ring)[rx_write] = 0;
      D_54BD = '\0'; }
     D_54DF = D_54DF + -1; } }
   else if (bus_state == -2) {
    D_5567 = '\0';
    D_54B8 = '\0';
    D_5565 = ((u8 *)&rx_ring)[D_5562];
    if (((u8 *)&rx_ring)[D_5562] != *(char *)(D_54BA + 0x54be)) {
     bus_state = -6;
     D_5565 = 0;
     D_54BB = '\0'; } } } }
 if (D_54E1 < 0x41) {
  if (D_54DF == '\0') {
   if (((D_5564 == '\0') && (3 < D_54DE)) && (D_54E0 == '\0')) {
    rx_write = D_5562;
    bus_state = -0xe; }
   else {
    D_5567 = '\0';
    bus_state = -7;
    D_54B8 = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd);
    D_54E0 = '\0'; }
   D_54E1 = 0xff;
   D_5562 = rx_write;
   D_5564 = '\0';
   ((u8 *)&rx_ring)[rx_write] = 0; } }
 else {
  if (D_54E1 == 0xff) goto LAB_f000_9951;
  if (D_54DF == '\0') {
   D_54E1 = 0xff;
   D_5562 = rx_write;
   D_5564 = '\0';
   ((u8 *)&rx_ring)[rx_write] = 0;
   bus_state = -0xe; } }
 D_54DF = D_54DF + -1;
LAB_f000_9951:
 if (D_54E1 < 0x41) {
  if (D_5562 < rx_read) {
   cVar3 = -D_5562; }
  else {
   cVar3 = -0x80 - D_5562; }
  D_54DE = rx_read + cVar3;
  if (D_54DE == 0) {
   D_54DE = 0x7f; }
  if (D_54DE < 3) {
   D_54E0 = '\x01'; }
  else {
   D_5562 = D_5562 + 1;
   if (D_5562 == 0x80) {
    D_5562 = 0; } } }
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
 D_5565 = 1;
 out(0xffe9,0x40);
 D_5562 = 0;
 D_54BB = 0;
 rx_read = 0;
 rx_write = 0;
 tx_read = 0;
 tx_write = 0;
 D_54E1 = 0xff;
 in(0xf810);
 bus_state = 0xfa;
 D_5567 = param_1 != ' ';
 if (D_5567) {
  out(6,0); }
 else {
  out(6,1); }
 D_54B8 = D_5567;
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
/* ==== F9C6D F9C6:000D F_F9C6D */
void F_F9C6D(void)
 F_F9FCC();
 return;
/* ==== F9C94 F9C6:0034 fp_load_int */
void fp_load_int(void)
 F_F9FCC();
 return;
/* ==== F9E4B F9C6:01EB F_F9E4B */
void near F_F9E4B(void)
 
 uVar14 = F_FA215();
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
   F_FA2E9();
   return; }
  if ((unaff_DI[3] & 0xf) == 0) goto LAB_f000_9e78; }
 FUN_f000_a2d6();
 return;
/* ==== F9FCC F9C6:036C F_F9FCC */
void near F_F9FCC(void)
 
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
/* ==== FA01C F9C6:03BC F_FA01C */
undefined4 near F_FA01C(void)
 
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
/* ==== FA0A1 F9C6:0441 F_FA0A1 */
undefined4 near F_FA0A1(void)
 
 uVar3 = F_FA01C();
 iVar1 = (int)uVar3;
 if ((in_CH < '\0') && (in_BH != '\0')) {
  iVar2 = (int)((ulong)uVar3 >> 0x10) - (uint)(iVar1 == 0);
  uVar3 = C22(iVar2,iVar1 + -1);
  if (-1 < iVar2) {
   uVar3 = C22(iVar2 + 1,iVar1); } }
 return uVar3;
/* ==== FA215 F9C6:05B5 F_FA215 */
undefined4 near F_FA215(void)
 
 return C22((int)*(uint *)(unaff_SI + 6) >> 0xf,(*(uint *)(unaff_SI + 6) >> 4 & 0x7ff) - 0x3ff
        );
/* ==== FA2E9 F9C6:0689 F_FA2E9 */
void near F_FA2E9(void)
 
 D_556C = in_AL;
 return;
/* ==== FA2F9 F9C6:0699 F_FA2F9 */
void F_FA2F9(void)
 F_FA463();
 return;
/* ==== FA463 F9C6:0803 F_FA463 */
void near F_FA463(void)
 
 uVar12 = F_FA6C4();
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
       F_FA719();
       return; }
      FUN_f000_a6e8();
      return; }
     if (iVar5 != 0) goto LAB_f000_a4ae; }
    uVar1 = *(u16 *)pbVar10;
    *(u16 *)(unaff_DI + 2) = *(u16 *)(pbVar10 + 2);
    *(u16 *)unaff_DI = uVar1; }
LAB_f000_a4ae:
   F_FA719();
   return; }
  if ((unaff_DI[2] & 0x7f) == 0) goto LAB_f000_a489; }
 FUN_f000_a704();
 return;
/* ==== FA6C4 F9C6:0A64 F_FA6C4 */
undefined4 near F_FA6C4(void)
 
 return C22(in_DX,((*(uint *)(unaff_SI + 2) & 0x7fff) >> 7) - 0x7f);
/* ==== FA719 F9C6:0AB9 F_FA719 */
void near F_FA719(void)
 
 D_556C = in_AL;
 return;
/* ==== FA72D F9C6:0ACD F_FA72D */
void F_FA72D(undefined2 param_1,undefined2 param_2)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 return;
/* ==== FA73B F9C6:0ADB F_FA73B */
void F_FA73B(void)
 F_FA463();
 return;
/* ==== FA764 F9C6:0B04 F_FA764 */
void F_FA764(void)
 
 F_FA76E(0,0,in_stack_00000004,in_stack_00000006);
 return;
/* ==== FA76E F9C6:0B0E F_FA76E */
void __stdcall16far F_FA76E(int param_1,uint param_2,int param_3,uint param_4)
 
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
/* ==== FA807 F9C6:0BA7 F_FA807 */
void __stdcall16far F_FA807(void)
 F_FA894();
 return;
/* ==== FA831 F9C6:0BD1 F_FA831 */
void near F_FA831(void)
 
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
/* ==== FA894 F9C6:0C34 F_FA894 */
void near F_FA894(void)
 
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
/* ==== FA8E8 F9C6:0C88 F_FA8E8 */
void __stdcall16far F_FA8E8(void)
 F_FA831();
 return;
/* ==== FA912 F9C6:0CB2 F_FA912 */
void __stdcall16far F_FA912(void)
 F_F9E4B();
 return;
/* ==== FA916 F9C6:0CB6 F_FA916 */
/* WARNING: Removing unreachable block (ram,0x000fa928) */
void __stdcall16far F_FA916(void)
 F_F9E4B();
 return;
/* ==== FA93C F9C6:0CDC F_FA93C */
void F_FA93C(void)
 FUN_f000_a948();
 return;
/* ==== FA977 F9C6:0D17 F_FA977 */
void F_FA977(void)
 F_F9FCC();
 return;
/* ==== FA991 F9C6:0D31 F_FA991 */
void __stdcall16far F_FA991(void)
 FUN_f000_07a8(0x40);
 return;
/* ==== FA996 F9C6:0D36 F_FA996 */
void __stdcall16far F_FA996(void)
 FUN_f000_06d7(0x40);
 return;
/* ==== FA9E5 F9C6:0D85 F_FA9E5 */
void F_FA9E5(void)
 FUN_f000_a9c4();
 return;
/* ==== FA9F6 F9C6:0D96 F_FA9F6 */
ulong __stdcall16far F_FA9F6(void)
 
 iVar3 = 0x40;
 uVar2 = F_FA0A1();
 if ((uVar2 & 0x80000000) != 0) {
  uVar1 = &uStack0000 == (u8 *)0x14;
  F_FA977();
  F_FAA41(in_stack_00000004,in_stack_00000006,in_stack_00000008,in_stack_0000000a,
      (int)(uVar2 >> 0x10),(int)uVar2,iVar3,unaff_DI);
  uVar2 = C22(unaff_SI,unaff_BP);
  if (!(bool)uVar1) {
   uVar2 = C22(unaff_SI + (uint)(0xfffe < unaff_BP),unaff_BP + 1); } }
 return uVar2;
/* ==== FAA35 F9C6:0DD5 F_FAA35 */
void F_FAA35(void)
 
 F_FAA41(0,0,0,0,in_stack_00000004,in_stack_00000006,in_stack_00000008,in_stack_0000000a);
 return;
/* ==== FAA41 F9C6:0DE1 F_FAA41 */
void __stdcall16far
F_FAA41(int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6,int param_7,
   uint param_8)
 
 uVar7 = F_FA215();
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
/* ==== FAADA F9C6:0E7A F_FAADA */
void F_FAADA(void)
 
 (*(code *)0xf0189)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAADE F9C6:0E7E F_FAADE */
void F_FAADE(void)
 
 (*(code *)0xf0189)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAAE9 F9C6:0E89 F_FAAE9 */
void F_FAAE9(void)
 
 (*(code *)0xf0052)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAAF0 F9C6:0E90 F_FAAF0 */
void F_FAAF0(void)
 
 (*(code *)0xf0045)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAB1F F9C6:0EBF F_FAB1F */
void F_FAB1F(void)
 
 F_F9FCC();
 if (in_DX < 0) {
  F_F9E4B(); }
 return;
/* ==== FAB68 F9C6:0F08 F_FAB68 */
void __stdcall16far F_FAB68(void)
 F_F9FCC();
 F_FA831();
 return;
/* ==== FAB8C F9C6:0F2C fp_to_int */
ulong __stdcall16far fp_to_int(void)
 
 F_FA894();
 uVar2 = F_FA0A1();
 if ((uVar2 & 0x80000000) != 0) {
  uVar1 = &uStack0000 == (u8 *)0x1c;
  iVar3 = iStack_c;
  uVar4 = unaff_SS;
  iVar5 = in_stack_0000fff0;
  uVar6 = in_stack_0000fff2;
  F_FA977();
  F_FAA41(in_stack_0000fff0,in_stack_0000fff2,iVar3,uVar4,(int)(uVar2 >> 0x10),(int)uVar2,iVar5,
      uVar6);
  uVar2 = C22(iStack_c,unaff_SS);
  if (!(bool)uVar1) {
   uVar2 = C22(iStack_c + (uint)(0xfffe < unaff_SS),unaff_SS + 1); } }
 return uVar2;
/* ==== FABDA F9C6:0F7A F_FABDA */
void F_FABDA(undefined2 param_1,undefined2 param_2)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 return;
/* ==== FABF4 F9C6:0F94 F_FABF4 */
void F_FABF4(void)
 
 FUN_f000_07a8(*in_BX,in_BX[1],0x40);
 return;
/* ==== FABF6 F9C6:0F96 F_FABF6 */
void F_FABF6(void)
 
 FUN_f000_07a8(*in_BX,in_BX[1],0x40);
 return;
/* ==== FAC2F F9C6:0FCF F_FAC2F */
void __stdcall16far F_FAC2F(void)
 
 F_F9FCC();
 if (in_DX < 0) {
  F_F9E4B(); }
 F_FA831();
 return;
/* ==== FAC84 F9C6:1024 F_FAC84 */
void F_FAC84(void)
 F_FA831();
 return;
/* ==== FAC9E F9C6:103E F_FAC9E (no caller found) */
void __stdcall16far F_FAC9E(void)
 F_FA831();
 return;
/* ==== FACBA F9C6:105A F_FACBA */
void F_FACBA(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
      u16 param_5)
 
 *in_BX = param_2;
 in_BX[1] = param_3;
 in_BX[2] = param_4;
 in_BX[3] = param_5;
 return;
/* ==== FACBE F9C6:105E F_FACBE */
void __cdecl16far
F_FACBE(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FACD4 F9C6:1074 F_FACD4 */
void F_FACD4(undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,
      u16 param_5)
 
 *in_BX = param_2;
 in_BX[1] = param_3;
 in_BX[2] = param_4;
 in_BX[3] = param_5;
 return;
/* ==== FACD8 F9C6:1078 F_FACD8 (no caller found) */
void __cdecl16far
F_FACD8(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FACFA F9C6:109A F_FACFA */
void F_FACFA(void)
 return;
/* ==== FACFE F9C6:109E F_FACFE */
void F_FACFE(void)
 return;
/* ==== FAD14 F9C6:10B4 F_FAD14 */
void F_FAD14(void)
 F_F9E4B();
 return;
/* ==== FAD18 F9C6:10B8 F_FAD18 (no caller found) */
void F_FAD18(void)
 F_F9E4B();
 return;
/* ==== FAD45 F9C6:10E5 F_FAD45 */
void F_FAD45(void)
 F_FAE5E();
 do {
          /* WARNING: Do nothing block with infinite loop */ } while( true );
/* ==== FAD50 F9C6:10F0 F_FAD50 */
/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */
/* WARNING: This function may have set the stack pointer */
void F_FAD50(void)
 
 D_636E = 0xf9c6;
 D_636C = 0xad62;
 init_v50();
 D_636E = 0xe01b;
 uVar9 = 0xfc5e;
 D_636C = 0xad67;
 F_FC5E8();
 D_09A0 = 0;
 D_09B2 = (u8 *)0x5770;
 D_09B0 = 0xc00;
 puVar8 = (u16 *)&D_0002;
 COPYWORDS(0x2690);
 D_636E = 0xad98;
 F_FAE1F();
 if ((D_09B0 & 0xfffe) < 0x40) {
  uVar5 = 0x9ba;
  uVar4 = 0x15;
  puVar8 = (u16 *)(u8 *)0x6370; }
 else {
  puVar8 = (u16 *)&D_636E;
  D_636E = 0;
  D_09A4 = 0x677;
  D_09A2 = 0;
  uVar6 = D_09B8 - 0x676;
  if (D_09B8 + 1U < 0x677 || uVar6 == 0) {
   uVar5 = 0x9cf;
   uVar4 = 0x16; }
  else {
   uVar4 = 4;
   D_09A6 = uVar6 * 0x10;
   D_09A8 = uVar6 >> 0xc;
   uVar5 = 0;
   D_636E = 0xfc5e;
   D_636C = 0xadf2;
   D_636E = F_FBDDE();
   D_636C = 0xfbdd;
   uVar9 = 0xfbe5;
   D_636A = 0xadf8;
   F_FBE5E();
   puVar8 = (u16 *)&D_636E; } }
 while( true ) {
  *(u16 *)((int)puVar8 + -2) = 1;
  *(u16 *)((int)puVar8 + -4) = uVar4;
  *(u16 *)((int)puVar8 + -6) = 0x40;
  *(u16 *)((int)puVar8 + -8) = uVar5;
  *(u16 *)((int)puVar8 + -10) = uVar9;
  uVar9 = 0xfcb5;
  *(u16 *)((int)puVar8 + -0xc) = 0xae04;
  puVar2 = (u8 *)F_FCB50();
  uVar5 = *(u16 *)((int)puVar8 + -8);
  puVar7 = (u8 *)((int)puVar8 + (-4 - (int)puVar2));
  if ((puVar2 <= (u8 *)((int)puVar8 + -4)) && (D_09B2 <= puVar7)) break;
  uVar5 = 0x9e5;
  uVar4 = 0x19;
  puVar8 = (u16 *)((int)puVar8 + -4); }
 *(u16 *)(puVar7 + -2) = *(u16 *)((int)puVar8 + -6);
 *(u16 *)(puVar7 + -4) = uVar5;
 return;
/* ==== FAE1F F9C6:11BF F_FAE1F */
/* WARNING: Removing unreachable block (ram,0x000fae29) */
/* WARNING: Removing unreachable block (ram,0x000fae2f) */
/* WARNING: Removing unreachable block (ram,0x000fae3e) */
/* WARNING: Removing unreachable block (ram,0x000fae35) */
/* WARNING: Removing unreachable block (ram,0x000fae48) */
/* WARNING: Removing unreachable block (ram,0x000fae4a) */
/* WARNING: Removing unreachable block (ram,0x000fae4c) */
/* WARNING: Removing unreachable block (ram,0x000fae51) */
void near F_FAE1F(void)
 return;
/* ==== FAE5E F9C6:11FE F_FAE5E */
void F_FAE5E(void)
 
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
  F_FCB50(); }
 return;
/* ==== FAE80 F9C6:1220 F_FAE80 */
void __cdecl16far
F_FAE80(u16 param_1,u16 *param_2,u16 param_3,u16 *param_4,uint param_5)
 
 for (uVar3 = param_5 >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
  puVar2 = param_4;
  param_4 = param_4 + 1;
  puVar1 = param_2;
  param_2 = param_2 + 1;
  *puVar2 = *puVar1; }
 if ((param_5 & 1) != 0) {
  *(u8 *)param_4 = *(u8 *)param_2; }
 return;
/* ==== FAEA1 F9C6:1241 F_FAEA1 */
undefined2 F_FAEA1(void)
 return 3;
/* ==== FAEA9 F9C6:1249 F_FAEA9 */
undefined2 F_FAEA9(void)
 return 4;
/* ==== FAEB4 F9C6:1254 F_FAEB4 (no caller found) */
void F_FAEB4(void)
 do {
          /* WARNING: Do nothing block with infinite loop */ } while( true );
/* ==== FAEBA F9C6:125A F_FAEBA */
uint __stdcall16far F_FAEBA(uint param_1,int param_2)
 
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
  uVar5 = F_FB0B4();
  uVar1 = (uint)uVar5; }
 if (uVar2 != 0) {
  uVar1 = -uVar1; }
 return uVar1;
/* ==== FAF04 F9C6:12A4 F_FAF04 */
void __stdcall16far F_FAF04(void)
 
 if (in_DX < 0) {
  in_DX = -(uint)(in_AX != 0) - in_DX; }
 if (in_DX != 0) {
  F_FB0B4(); }
 return;
/* ==== FAF4F F9C6:12EF F_FAF4F */
uint __stdcall16far F_FAF4F(uint param_1,int param_2)
 
 if (in_DX == 0) {
  if (param_2 == 0) {
   uVar1 = in_AX / param_1; }
  else {
   uVar1 = 0; } }
 else {
  uVar2 = F_FB0B4();
  uVar1 = (uint)uVar2; }
 return uVar1;
/* ==== FAF75 F9C6:1315 F_FAF75 */
void __stdcall16far F_FAF75(undefined2 param_1,int param_2)
 
 if ((in_DX != 0) || (param_2 == 0)) {
  F_FB0B4(); }
 return;
/* ==== FB050 F9C6:13F0 F_FB050 */
void F_FB050(void)
 
 if (in_BX[1] == 0) {
  if (in_DX == 0) {
   uVar1 = (ulong)(*in_BX / in_AX); }
  else {
   uVar1 = 0; } }
 else {
  uVar1 = F_FB0B4(); }
 in_BX[1] = (uint)(uVar1 >> 0x10);
 *in_BX = (uint)uVar1;
 return;
/* ==== FB0B4 F9C6:1454 F_FB0B4 */
ulong near F_FB0B4(void)
 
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
/* ==== FB0E8 F9C6:1488 F_FB0E8 */
undefined4 __stdcall16far F_FB0E8(uint param_1,int param_2)
 
 return C22((int)((ulong)in_AX * (ulong)param_1 >> 0x10) + in_DX * param_1 + in_AX * param_2,
         (int)((ulong)in_AX * (ulong)param_1));
/* ==== FB10A F9C6:14AA F_FB10A */
void F_FB10A(void)
 
 uVar1 = *in_BX;
 in_BX[1] = (int)((ulong)in_AX * (ulong)uVar1 >> 0x10) + in_DX * *in_BX + in_AX * in_BX[1];
 *in_BX = (uint)((ulong)in_AX * (ulong)uVar1);
 return;
/* ==== FB12E F9C6:14CE F_FB12E */
char * F_FB12E(uint param_1,uint param_2,char *param_3)
 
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
/* ==== FB181 F9C6:1521 F_FB181 */
char * F_FB181(char *param_1,char *param_2)
 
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
/* ==== FB1AE F9C6:154E F_FB1AE (no caller found) */
void __cdecl16far
F_FB1AE(u16 *param_1,u16 param_2,char *param_3,u16 param_4,int param_5)
 
 F_FB542(auStackY_a2 + 0x88,unaff_SS,param_3,param_4);
 F_FACD4(0xfb21,in_stack_0000ffe6,in_stack_0000ffe8,in_stack_0000ffea,in_stack_0000ffec);
 F_FACBA(0xf9c6,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2,in_stack_0000fff4);
 if (param_5 == 0) {
  F_FAC84();
  F_FA72D(in_stack_0000fff6,in_stack_0000fff8); }
 else {
  *param_1 = in_stack_0000fff6;
  param_1[1] = in_stack_0000fff8;
  param_1[2] = uStack_6;
  param_1[3] = uStack_4; }
 return;
/* ==== FB25A FB21:004A F_FB25A */
/* WARNING: Instruction at (ram,0x000fb327) overlaps instruction at (ram,0x000fb326)
  */
int near F_FB25A(undefined2 *param_1,char *param_2,undefined2 *param_3,undefined2 *param_4)
 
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
   F_FACFA();
   F_FACFA();
   F_FAA41(unaff_DI,unaff_SI,uVar10,(uint)(char *)param_2,(int)((ulong)param_2 >> 0x10),iVar13,
       iVar14,uVar15);
   if (cVar8 == cVar7) {
    iVar4 = iVar4 + 1; } }
  F_FA977();
  F_FACFA();
  F_FAADE();
  uVar12 = (u16)((ulong)param_2 >> 0x10);
  F_FA916();
  pcVar11 = (char *)0xf9c6;
  uVar9 = 0x26;
  F_FACBA(0xf9c6,uVar12,iVar13,iVar14,uVar15);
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
     F_FACFE();
     F_FAAF0(); }
    else {
     F_FACFE();
     F_FAADA(); }
    F_FACBE(unaff_DI,unaff_SI,uVar10,(char *)param_2); }
   if (iVar4 == 0) break;
   local_c = local_c >> 1;
   iVar3 = iVar3 + -1; } while (-1 < iVar3); }
 pcVar11 = (char *)param_2;
 if (param_3 != (u16 *)0x0) {
  if ((char)(uVar10 >> 8) != '\0') {
   param_2 = (char *)C22(local_a._2_2_,(char *)local_a + -1); }
  *param_3 = (char *)param_2;
  ((u16 *)param_3)[1] = (int)((ulong)param_2 >> 0x10); }
 F_FACFA();
 bVar6 = true;
 F_FAA41(0,0,0,0x7ff0,unaff_DI,unaff_SI,uVar10,(uint)pcVar11);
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
 F_FACFA();
 F_FACFA();
 F_FAA41(unaff_DI,unaff_SI,uVar10,(uint)(char *)param_2,(int)((ulong)param_2 >> 0x10),iVar13,iVar14
     ,uVar15);
 if (cVar8 != cVar7) {
LAB_f000_b369:
  uVar12 = (u16)((ulong)param_2 >> 0x10);
  F_FA977();
  F_FACFA();
  F_FAADE();
  F_FA916();
  pcVar11 = (char *)0xf9c6;
  uVar9 = 0x91;
  F_FACBA(0xf9c6,uVar12,iVar13,iVar14,uVar15);
  param_2 = (char *)C22(uVar12,pcVar11);
  iVar4 = iVar4 + -1;
  uVar10 = C11(1,uVar9); }
 goto LAB_f000_b396;
/* ==== FB507 F9C6:18A7 F_FB507 (no caller found) */
void __cdecl16far
F_FB507(u16 param_1,u16 param_2,char *param_3,u16 param_4,u16 *param_5,
   u16 param_6)
 
 F_FB25A((u16 *)C22(unaff_SS,auStackY_122 + 0x88),(char *)C22(param_4,param_3),
     (u16 *)C22(param_6,param_5),&D_5704);
 F_FACD4(0xf9c6,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2,in_stack_0000fff4);
 F_FACBE(in_stack_0000fff6,in_stack_0000fff8,in_stack_0000fffa,in_stack_0000fffc);
 return;
/* ==== FB542 FB21:0332 F_FB542 */
void F_FB542(undefined2 param_1,undefined2 param_2,char *param_3,undefined2 param_4)
 
 F_FB25A((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x14)),
     (char *)C22(param_4,param_3),(u16 *)0x0,
     (u16 *)C22(unaff_SS,&local_4));
 F_FACD4(0xfb21,in_stack_0000ffec,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2);
 F_FACBE(in_stack_0000fff4,in_stack_0000fff6,in_stack_0000fff8,in_stack_0000fffa);
 return;
/* ==== FB606 F9C6:19A6 F_FB606 (no caller found) */
byte * __cdecl16far
F_FB606(int param_1,int param_2,int param_3,uint param_4,byte *param_5,byte param_6,int param_7)
 
 pbVar4 = param_5;
 if ((param_4 & 0x7ff0) == 0x7ff0) {
  if ((((param_4 & 0xf) == 0) && (param_3 == 0)) && (param_2 == 0 && param_1 == 0)) {
   bVar15 = (param_4 & 0x8000) != 0;
   if (bVar15) {
    param_5 = (byte *)C22(param_5._2_2_,(byte *)param_5 + 1);
    *pbVar4 = 0x2d; }
   local_1e = (uint)bVar15;
   F_FB181((char *)param_5,&UNK_f000_9cdc);
   local_1e = local_1e + 0xb; }
  else {
   F_FB181((char *)param_5,&UNK_f000_9ce8);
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
 F_FACFA();
 F_FAA35();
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
  F_FBD5C((int *)((int)register0x00000010 + -0x48),unaff_SS,param_1,param_2,param_3,param_4,
      (int *)C22(unaff_SS,&local_38));
  uVar18 = F_FB0E8(0x134,0);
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
     F_FACFE();
     F_FAAF0(); }
    else {
     F_FACFE();
     F_FAADA(); }
    F_FACBE(unaff_DI,unaff_SI,(int)in_stack_0000ffb4,(int)((ulong)in_stack_0000ffb4 >> 0x10)); }
   local_6 = local_6 + 8; }
  F_FACFA();
  cVar17 = '\0';
  cVar16 = '\0';
  F_FAA41(0,0,0,0x3ff0,unaff_DI,unaff_SI,(int)in_stack_0000ffb4,
      (uint)((ulong)in_stack_0000ffb4 >> 0x10));
  if (cVar17 == cVar16) {
   F_FACFA();
   cVar17 = '\0';
   cVar16 = '\0';
   F_FAA41(0,0,0,0x4024,in_stack_0000ffb8,in_stack_0000ffba,(int)in_stack_0000ffbc,
       (uint)((ulong)in_stack_0000ffbc >> 0x10));
   if (cVar17 != cVar16) goto LAB_f000_b856;
   local_2e = local_2e + 1;
   in_stack_0000ffbc = 0x40240000;
   in_stack_0000ffba = 0;
   in_stack_0000ffb8 = 0;
   F_FAAF0(); }
  else {
   local_2e = local_2e - 1;
   F_FAADA(); }
  F_FACBE(in_stack_0000ffb8,in_stack_0000ffba,(int)in_stack_0000ffbc,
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
   F_FAAF0();
   F_FACBE(uVar14,uVar20,(int)uVar22,(int)((ulong)uVar22 >> 0x10));
   local_24 = local_24 - 9; }
  local_26 = 0;
  do {
   F_FACFA();
   uVar19 = F_FA9F6();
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
    pcVar5 = F_FB12E((uint)uVar19,uVar7,(char *)local_a);
    local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + (int)pcVar5);
    F_F9C6D();
    F_FAD14();
    in_stack_0000ffbc = 0xf9c6b95f;
    F_FACBE(iVar9,iVar12,iVar24,uVar10);
    uVar18 = uVar19; }
   uVar8 = uVar8 - local_24;
   if (uVar8 == 0) break;
   local_24 = 9;
   if (local_26 < 2) {
    in_stack_0000ffbc = 0x41cdcd65;
    uVar14 = 0;
    iVar11 = 0;
    F_FAADA();
    F_FACBE(iVar11,uVar14,(int)in_stack_0000ffbc,(int)((ulong)in_stack_0000ffbc >> 0x10));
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
   F_FACFA();
   F_FAAE9();
   F_FACBA(0xf9c6,(int)uVar18,(int)(uVar18 >> 0x10),(int)in_stack_0000ffbc,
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
    F_FAADA();
    F_FACBE(uVar14,uVar20,(int)uVar22,(int)((ulong)uVar22 >> 0x10));
    F_FACFA();
    uVar19 = F_FA9F6();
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
    pcVar5 = F_FB12E((uint)local_2c,local_2c._2_2_,(char *)local_a);
    local_2c = uVar19;
    local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + (int)pcVar5);
    if (param_7 < 10) break;
    if (iVar9 == 0) {
     F_F9C6D();
     F_FAD14();
     F_FACBE((int)uVar18,(int)(uVar18 >> 0x10),(int)in_stack_0000ffbc,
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
/* ==== FBD5C FBD5:000C F_FBD5C */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
void __cdecl16far
F_FBD5C(int *param_1,u16 param_2,int param_3,int param_4,int param_5,uint param_6,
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
/* ==== FBDDE FBDD:000E F_FBDDE */
void F_FBDDE(void)
 D_570A = 1;
 D_570C = 0;
 D_573A = (u16 *)&D_573A;
 D_573C = 0x40;
 D_5740 = (u16 *)&D_573A;
 D_5742 = 0x40;
 D_561F = 0;
 D_561E = 5;
 D_562B = 1;
 D_562A = 6;
 D_5637 = 2;
 D_5636 = 6;
 D_5643 = 3;
 D_5642 = 7;
 D_564F = 4;
 D_564E = 6;
 D_5572 = 0;
 D_5574 = 0;
 main();
 F_FBE5E();
 return;
/* ==== FBE5E FBE5:000E F_FBE5E */
void F_FBE5E(void)
 
 F_FC5C9();
 iVar1 = 0;
 puVar2 = (u16 *)0x5614;
 do {
  if ((*(byte *)(puVar2 + 5) & 3) != 0) {
   F_FBE96((u16 *)C22(0x40,puVar2)); }
  puVar2 = puVar2 + 6;
  iVar1 = iVar1 + 1; } while (iVar1 < 0x14);
 F_FAD45();
 return;
/* ==== FBE96 FBE9:0006 F_FBE96 */
undefined2 F_FBE96(undefined2 *param_1)
 
 uVar3 = 0;
 uVar4 = (u16)((ulong)param_1 >> 0x10);
 puVar2 = (u16 *)param_1;
 if ((*(byte *)(puVar2 + 5) & 3) == 0) {
  uVar3 = 0xffff; }
 else {
  if ((*(byte *)(puVar2 + 5) & 2) != 0) {
   uVar3 = F_FC50E(param_1); }
  if ((*(byte *)(puVar2 + 5) & 8) != 0) {
   F_FC117(puVar2[3],puVar2[4]);
   *(byte *)(puVar2 + 5) = *(byte *)(puVar2 + 5) & 0xf7; }
  iVar1 = F_FBF30();
  if (iVar1 == -1) {
   uVar3 = 0xffff; }
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[2] = 0;
  *param_1 = 0;
  puVar2[1] = 0;
  *(u8 *)(puVar2 + 5) = 0; }
 return uVar3;
/* ==== FBF30 FBF3:0000 F_FBF30 */
undefined2 F_FBF30(void)
 return 0;
/* ==== FBF34 FBF3:0004 F_FBF34 */
int F_FBF34(uint param_1,uint param_2)
 
 iVar3 = 0xc;
 uVar2 = param_1;
 do {
  uVar1 = param_2 & 1;
  param_2 = param_2 >> 1;
  uVar2 = (uint)(CONCAT12(uVar1 != 0,uVar2) >> 1);
  iVar3 = iVar3 + -1; } while (iVar3 != 0);
 return (uVar2 & 0xfff0) + param_1;
/* ==== FBF54 FBF3:0024 F_FBF54 */
uint F_FBF54(uint param_1)
 
 uVar1 = param_1 & 0xfff0;
 iVar2 = 0xc;
 do {
  uVar1 = uVar1 << 1;
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return uVar1 | param_1 & 0xf;
/* ==== FBF7E FBF3:004E F_FBF7E (no caller found) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
int F_FBF7E(uint param_1)
 
 if ((param_1 != 0) && (param_1 < 0xffea)) {
  uVar3 = (param_1 + 5) / 6;
  uVar4 = uVar3 + 1;
  uVar11 = (u16)((ulong)_m5b40 >> 0x10);
  puVar10 = (uint *)_m5b40;
  local_a = _m5b40;
  if (D_5744 == '\0') {
   do {
    puVar1 = (uint *)*puVar10;
    uVar8 = puVar10[1];
    local_6 = (uint *)C22(uVar8,puVar1);
    if (uVar4 <= puVar1[2]) {
     uVar11 = (u16)((ulong)local_a >> 0x10);
     if (uVar3 + 3 < puVar1[2]) {
      lVar12 = (ulong)uVar4 * 6;
      uVar3 = F_FBF34((uint)puVar1,uVar8);
      uVar3 = F_FBF54(uVar3);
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
     uVar3 = F_FBF34((uint)puVar1,uVar8);
     uVar3 = F_FBF54(uVar3);
     return uVar3 + 6; }
    iVar5 = F_FBF34((uint)puVar1,uVar8);
    uVar7 = uVar8;
    iVar6 = F_FBF34((uint)D_5740,D_5742);
    if ((uVar7 == uVar8) && (iVar5 == iVar6)) {
     uVar8 = 0x80;
     if (0x7f < uVar4) {
      uVar8 = uVar4; }
     uVar9 = (uint)((ulong)uVar8 * 6 >> 0x10);
     uVar7 = F_FC48E((uint)((ulong)uVar8 * 6));
     if ((uVar9 == 0xffff) && (uVar7 == 0xffff)) {
      return 0; }
     *(uint *)(uVar7 + 4) = uVar8;
     uVar8 = F_FBF34(uVar7,uVar9);
     uVar8 = F_FBF54(uVar8);
     F_FC117(uVar8 + 6,uVar9);
     local_6 = _m5b40; }
    uVar11 = (u16)((ulong)local_6 >> 0x10);
    local_a = local_6;
    puVar10 = (uint *)local_6; } while( true ); } }
 return 0;
/* ==== FC117 FBF3:01E7 F_FC117 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void F_FC117(uint param_1,uint param_2)
 
 if (param_2 == 0 && param_1 == 0) {
  return; }
 uVar1 = F_FBF34(param_1,param_2);
 uVar9 = in_DX - (uint)(uVar1 < 6);
 puVar2 = (uint *)F_FBF54(uVar1 - 6);
 local_6 = (uint *)C22(uVar9,puVar2);
 local_a = _m5b40;
 uVar1 = uVar9;
 do {
  uVar3 = F_FBF34((uint)puVar2,uVar9);
  uVar13 = uVar1;
  uVar4 = F_FBF34((uint)(uint *)local_a,local_a._2_2_);
  if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
   uVar3 = F_FBF34((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = F_FBF34(*local_a,((uint *)local_a)[1]);
   if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_c24d; }
  uVar3 = F_FBF34((uint)(uint *)local_a,local_a._2_2_);
  uVar13 = uVar1;
  uVar4 = F_FBF34(*local_a,((uint *)local_a)[1]);
  if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
   uVar3 = F_FBF34((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = F_FBF34((uint)(uint *)local_a,local_a._2_2_);
   if ((uVar1 < uVar13) || ((uVar13 == uVar1 && (uVar4 <= uVar3)))) {
LAB_f000_c24d:
    lVar14 = (ulong)puVar2[2] * 6;
    uVar1 = F_FBF34((uint)puVar2,uVar9);
    uVar3 = F_FBF54(uVar1);
    uVar10 = (uint)((ulong)lVar14 >> 0x10);
    uVar3 = uVar3 + (int)lVar14;
    lVar14 = (ulong)((uint *)local_a)[2] * 6;
    uVar1 = F_FBF34((uint)(uint *)local_a,local_a._2_2_);
    uVar4 = F_FBF54(uVar1);
    uVar11 = (uint)((ulong)lVar14 >> 0x10);
    uVar4 = uVar4 + (int)lVar14;
    uVar1 = uVar11;
    uVar5 = F_FBF34((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar6 = F_FBF34(uVar4,uVar11);
    if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
     uVar5 = F_FBF34(uVar3,uVar10);
     uVar13 = uVar1;
     uVar6 = F_FBF34(uVar4,uVar11);
     if (uVar1 < uVar13) {
      D_5744 = 1;
      return; }
     if ((uVar13 == uVar1) && (uVar6 < uVar5)) {
      D_5744 = 1;
      return; } }
    uVar5 = F_FBF34((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar6 = F_FBF34(*local_a,((uint *)local_a)[1]);
    if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
     uVar5 = F_FBF34(uVar3,uVar10);
     uVar13 = uVar1;
     uVar6 = F_FBF34(*local_a,((uint *)local_a)[1]);
     if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 < uVar5)))) {
      D_5744 = 1;
      return; } }
    iVar7 = F_FBF34((uint)puVar2,uVar9);
    uVar13 = uVar1;
    iVar8 = F_FBF34(*local_a,((uint *)local_a)[1]);
    if ((uVar13 != uVar1) || (iVar7 != iVar8)) {
     uVar5 = F_FBF34((uint)puVar2,uVar9);
     uVar13 = uVar1;
     uVar6 = F_FBF34((uint)(uint *)local_a,local_a._2_2_);
     if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 <= uVar5)))) {
      uVar5 = F_FBF34(uVar3,uVar10);
      uVar13 = uVar1;
      uVar6 = F_FBF34(uVar4,uVar11);
      if (uVar13 <= uVar1) {
       if (uVar13 != uVar1) {
        _m5b40 = local_a;
        return; }
       if (uVar5 <= uVar6) {
        _m5b40 = local_a;
        return; } } }
     iVar7 = F_FBF34(uVar3,uVar10);
     uVar3 = uVar1;
     iVar8 = F_FBF34(*local_a,((uint *)local_a)[1]);
     puVar12 = (uint *)local_a;
     uVar13 = local_a._2_2_;
     if ((uVar3 == uVar1) && (iVar7 == iVar8)) {
      puVar2[2] = puVar2[2] + *(int *)((int)*(undefined4 *)local_a + 4);
      puVar12 = (uint *)*(uint **)local_a;
      uVar13 = (uint)((ulong)*(uint **)local_a >> 0x10); }
     uVar1 = puVar12[1];
     *local_6 = *puVar12;
     puVar2[1] = uVar1;
     iVar7 = F_FBF34(uVar4,uVar11);
     uVar13 = uVar1;
     iVar8 = F_FBF34((uint)puVar2,uVar9);
     if ((uVar13 == uVar1) && (iVar7 == iVar8)) {
      ((uint *)local_a)[2] = ((uint *)local_a)[2] + puVar2[2];
      uVar9 = puVar2[1];
      puVar2 = (uint *)*local_6; }
     *local_a = (uint)puVar2;
     ((uint *)local_a)[1] = uVar9; }
    _m5b40 = local_a;
    return; }
   uVar3 = F_FBF34((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = F_FBF34(*local_a,((uint *)local_a)[1]);
   if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_c24d; }
  uVar1 = ((uint *)local_a)[1];
  local_a = (uint *)C22(uVar1,(uint *)*local_a); } while( true );
/* ==== FC29B FB07:122B F_FC29B */
void F_FC29B(void)
 
 *(u16 *)(unaff_BP + -0x10) = in_AX;
 *(uint *)(unaff_BP + -0xe) = in_DX;
 uVar4 = F_FBF34(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
 uVar14 = in_DX;
 uVar5 = F_FBF34(*(uint *)(unaff_BP + -0x10),*(uint *)(unaff_BP + -0xe));
 if ((uVar14 <= in_DX) && ((uVar14 != in_DX || (uVar4 < uVar5)))) {
  uVar4 = F_FBF34(*(uint *)(unaff_BP + -0xc),*(uint *)(unaff_BP + -10));
  uVar14 = in_DX;
  uVar5 = F_FBF34(*(uint *)(unaff_BP + -0x10),*(uint *)(unaff_BP + -0xe));
  if (in_DX < uVar14) {
   D_5744 = 1;
   return; }
  if ((uVar14 == in_DX) && (uVar5 < uVar4)) {
   D_5744 = 1;
   return; } }
 uVar4 = F_FBF34(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
 puVar2 = (uint *)*(undefined4 *)(unaff_BP + -8);
 uVar14 = in_DX;
 uVar5 = F_FBF34(*puVar2,((uint *)puVar2)[1]);
 if ((uVar14 <= in_DX) && ((uVar14 != in_DX || (uVar4 < uVar5)))) {
  uVar4 = F_FBF34(*(uint *)(unaff_BP + -0xc),*(uint *)(unaff_BP + -10));
  puVar2 = (uint *)*(undefined4 *)(unaff_BP + -8);
  uVar14 = in_DX;
  uVar5 = F_FBF34(*puVar2,((uint *)puVar2)[1]);
  if ((in_DX <= uVar14) && ((uVar14 != in_DX || (uVar5 < uVar4)))) {
   D_5744 = 1;
   return; } }
 iVar6 = F_FBF34(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
 puVar2 = (uint *)*(undefined4 *)(unaff_BP + -8);
 uVar14 = in_DX;
 iVar7 = F_FBF34(*puVar2,((uint *)puVar2)[1]);
 if ((uVar14 != in_DX) || (iVar6 != iVar7)) {
  uVar4 = F_FBF34(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
  uVar14 = in_DX;
  uVar5 = F_FBF34(*(uint *)(unaff_BP + -8),*(uint *)(unaff_BP + -6));
  if ((in_DX <= uVar14) && ((uVar14 != in_DX || (uVar5 <= uVar4)))) {
   uVar4 = F_FBF34(*(uint *)(unaff_BP + -0xc),*(uint *)(unaff_BP + -10));
   uVar14 = in_DX;
   uVar5 = F_FBF34(*(uint *)(unaff_BP + -0x10),*(uint *)(unaff_BP + -0xe));
   if ((uVar14 <= in_DX) && ((uVar14 != in_DX || (uVar4 <= uVar5)))) goto LAB_f000_c47e; }
  iVar6 = F_FBF34(*(uint *)(unaff_BP + -0xc),*(uint *)(unaff_BP + -10));
  puVar2 = (uint *)*(undefined4 *)(unaff_BP + -8);
  uVar14 = in_DX;
  iVar7 = F_FBF34(*puVar2,((uint *)puVar2)[1]);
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
  iVar8 = F_FBF34(*(uint *)(unaff_BP + -0x10),*(uint *)(unaff_BP + -0xe));
  iVar7 = iVar6;
  iVar9 = F_FBF34(*(uint *)(unaff_BP + -4),*(uint *)(unaff_BP + -2));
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
 D_5742 = (int)((ulong)*(undefined4 *)(unaff_BP + -8) >> 0x10);
 D_5740 = (int)*(undefined4 *)(unaff_BP + -8);
 return;
/* ==== FC48E FC48:000E F_FC48E */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
uint F_FC48E(uint param_1)
 
 uVar1 = D_09A2;
 if (param_1 != 0) {
  if ((D_09A8 == 0) && (D_09A6 < param_1)) {
   D_5704 = 0xc;
   uVar1 = 0xffff; }
  else {
   bVar2 = D_09A6 < param_1;
   D_09A6 = D_09A6 - param_1;
   D_09A8 = D_09A8 - (uint)bVar2;
   if (D_09A2 + param_1 < D_09A2) {
    D_09A4 = D_09A4 + 0x1000; }
   _m0da2 = C22(D_09A4,D_09A2 + param_1); } }
 return uVar1;
/* ==== FC50E FC50:000E F_FC50E */
/* WARNING: Instruction at (ram,0x000fc589) overlaps instruction at (ram,0x000fc588)
  */
undefined2 F_FC50E(int *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 piVar2 = (int *)param_1;
 if ((((*(byte *)(piVar2 + 5) & 6) == 2) && (piVar2[3] != 0 || piVar2[4] != 0)) &&
  (0 < *param_1 - piVar2[3])) {
  piVar2[2] = 0x200;
  iVar1 = piVar2[4];
  *param_1 = piVar2[3];
  piVar2[1] = iVar1;
  F_FC58E(); }
 *(byte *)(piVar2 + 5) = *(byte *)(piVar2 + 5) | 0x20;
 return 0xffff;
/* ==== FC58E FC58:000E F_FC58E */
undefined2 F_FC58E(void)
 return 0;
/* ==== FC59C FC58:001C F_FC59C (no caller found) */
undefined2 F_FC59C(undefined2 param_1,undefined2 param_2)
 
 if (D_55F6 == 0x20) {
  return 1; }
 iVar1 = D_55F6 * 4;
 D_55F6 = D_55F6 + 1;
 *(u16 *)(iVar1 + 0x5576) = param_1;
 *(u16 *)(iVar1 + 0x5578) = param_2;
 return 0;
/* ==== FC5C9 FC59:0039 F_FC5C9 */
void F_FC5C9(void)
 
 while (0 < D_55F6) {
  D_55F6 = D_55F6 + -1;
  puVar1 = (u16 *)(D_55F6 * 4 + 0x5576);
  (*(code *)*puVar1)(0xfc59); }
 return;
/* ==== FC5E8 FC5E:0008 F_FC5E8 */
void F_FC5E8(void)
 
 pcVar2 = (char *)F_FAEA9();
 local_12 = (char *)C22(in_DX,pcVar2);
 if (*local_12 != -1) {
  bVar1 = true;
  while (bVar1) {
   local_8 = local_12;
   local_12 = F_FC97C(local_12,(int *)C22(unaff_SS,&local_e),
            (char *)C22(unaff_SS,&local_3),(int *)C22(unaff_SS,&local_a));
   local_8 = local_12;
   if (local_3 == -0x7c) {
    F_FC692((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -0x7a) {
    F_FC6DF((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -1) {
    bVar1 = false; }
   else {
    F_FAD45();
    local_12 = local_8; } } }
 return;
/* ==== FC692 FC5E:00B2 F_FC692 */
void near F_FC692(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 F_FC931(pbVar2 + 3,uVar3,C11(pbVar2[1],bVar1),(int *)C22(unaff_SS,&local_4),
     in_stack_00000006 - 3);
 return;
/* ==== FC6DF FC5E:00FF F_FC6DF */
void near F_FC6DF(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 F_FC7D2((char *)C22(uVar3,pbVar2 + 3),C11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
     (char *)C22(in_stack_0000000a,in_stack_00000008));
 return;
/* ==== FC732 FC5E:0152 F_FC732 */
undefined1 * near F_FC732(undefined1 *param_1)
 
 iVar2 = F_FAEA1();
 if (iVar2 != 3) {
  F_FAD45(); }
 puVar1 = (u8 *)param_1;
 param_1 = (u8 *)C22(param_1._2_2_,(u8 *)param_1 + 1);
 uVar3 = C11(puVar1[2],*param_1);
 puVar1 = puVar1 + 3;
 param_1 = (u8 *)C22(param_1._2_2_,puVar1);
 F_FCA95(puVar1,param_1._2_2_,(uint *)C22(unaff_SS,&local_4),
     (uint *)C22(unaff_SS,&local_6),1);
 F_FCAB9(local_4,local_6,(int *)C22(unaff_SS,&local_a));
 bVar4 = CARRY2(local_a,uVar3);
 local_a = local_a + uVar3;
 local_8 = local_8 + bVar4;
 F_FCAE1(local_a,local_8,(uint *)C22(unaff_SS,&local_4),(uint *)C22(unaff_SS,&local_6),1)
 ;
 F_FCA46(local_4,local_6,(uint *)C22(unaff_SS,&param_1),1);
 return param_1;
/* ==== FC7D2 FC5E:01F2 F_FC7D2 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
char * __cdecl16near
F_FC7D2(char *param_1,u16 param_2,int *param_3,u16 param_4,char *param_5)
 
 pcVar5 = param_1;
 if (*param_5 != '\0') {
  D_5746 = 0;
  _m5b5c = &D_5748;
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
    if (D_5746 == 0x14) {
     F_FC931((u8 *)&D_5748,0x40,param_2,(int *)C22(param_4,param_3),0x14);
     D_5746 = 0;
     _m5b5c = &D_5748; }
    pcVar3 = _m5b5c;
    param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
    _m5b5c = (char *)C22(_m5b5e,D_575C + 1);
    *pcVar3 = *pcVar5;
    D_5746 = D_5746 + 1;
    iVar8 = iVar8 + -1; } }
  else {
   param_1 = (char *)C22(uVar7,pcVar4 + 4);
   for (iVar8 = 1; iVar8 <= C11(cVar2,cVar1); iVar8 = iVar8 + 1) {
    param_1 = F_FC7D2(param_1,param_2,param_3,param_4,param_5); } } }
 if (0 < (int)D_5746) {
  F_FC931((u8 *)&D_5748,0x40,param_2,(int *)C22(param_4,param_3),D_5746
     );
  D_5746 = 0;
  _m5b5c = &D_5748; }
 return param_1;
/* ==== FC931 FC5E:0351 F_FC931 */
void __cdecl16near
F_FC931(u16 param_1,u16 param_2,u16 param_3,int *param_4,uint param_5)
 
 puVar1 = (u16 *)*param_4;
 F_FCA95(param_1,param_2,(u16 *)C22(unaff_SS,&local_4),
     (u16 **)C22(unaff_SS,&local_6),1);
 F_FAE80(local_4,local_6,param_3,puVar1,param_5);
 *param_4 = (int)puVar1 + param_5;
 return;
/* ==== FC97C FC5E:039C F_FC97C */
char * near F_FC97C(char *param_1,int *param_2,char *param_3,int *param_4)
 
 if (*param_1 == -1) {
  *param_3 = -1; }
 else {
  if (*param_1 != -0x76) {
   if (*param_1 == -2) {
    param_1 = F_FC732(param_1); }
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
/* ==== FCA46 FC5E:0466 F_FCA46 */
void near F_FCA46(uint param_1,uint param_2,uint *param_3,int param_4)
 
 if (param_4 == 0) {
  if (param_1 != 0x40) {
   F_FAD45();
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
/* ==== FCA95 FC5E:04B5 F_FCA95 */
void __cdecl16near
F_FCA95(u16 param_1,u16 param_2,u16 *param_3,u16 *param_4,int param_5)
 if (param_5 == 0) {
  param_2 = 0x40; }
 *param_3 = param_2;
 *param_4 = param_1;
 return;
/* ==== FCAB9 FC5E:04D9 F_FCAB9 */
void near F_FCAB9(uint param_1,uint param_2,int *param_3)
 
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
/* ==== FCAE1 FC5E:0501 F_FCAE1 */
void near F_FCAE1(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)
 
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
/* ==== FCB2C FC5E:054C F_FCB2C (no caller found) */
/* WARNING: Instruction at (ram,0x000fcb4a) overlaps instruction at (ram,0x000fcb49)
  */
undefined2 near F_FCB2C(void)
 F_FAEA1();
 return 1;
/* ==== FCB50 FCB5:0000 F_FCB50 */
void F_FCB50(void)
 
 F_FC58E();
 if (in_stack_0000000a != 0) {
  F_FAD45(); }
 return;
/* ==== FD880 FCB5:0D30 F_FD880 (no caller found) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
undefined2 F_FD880(uint param_1)
 
 uVar1 = s_Insufficient_memory_0000_0dcf._19_2_;
 if (param_1 != 0) {
  if ((s_____STACK_OVERFLOW_____0000_0de5._3_2_ == 0) &&
   ((uint)s_____STACK_OVERFLOW_____0000_0de5._1_2_ < param_1)) {
   D_4FFA = 0xc;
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
/* ==== FD900 FCB5:0DB0 F_FD900 (no caller found) */
/* WARNING: Instruction at (ram,0x000fd97b) overlaps instruction at (ram,0x000fd97a)
  */
undefined2 F_FD900(int *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 piVar2 = (int *)param_1;
 if ((((*(byte *)(piVar2 + 5) & 6) == 2) && (piVar2[3] != 0 || piVar2[4] != 0)) &&
  (0 < *param_1 - piVar2[3])) {
  piVar2[2] = 0x200;
  iVar1 = piVar2[4];
  *param_1 = piVar2[3];
  piVar2[1] = iVar1;
  F_FD980(); }
 *(byte *)(piVar2 + 5) = *(byte *)(piVar2 + 5) | 0x20;
 return 0xffff;
/* ==== FD980 FD98:0000 F_FD980 */
undefined2 F_FD980(void)
 return 0;
/* ==== FD98E FCB5:0E3E F_FD98E (no caller found) */
undefined2 F_FD98E(undefined2 param_1,undefined2 param_2)
 
 if (D_4EEC == 0x20) {
  return 1; }
 iVar1 = D_4EEC * 4;
 D_4EEC = D_4EEC + 1;
 *(u16 *)((undefined *)&D_4E6C + iVar1) = param_1;
 *(u16 *)(iVar1 + 0x4e6e) = param_2;
 return 0;
/* ==== FD9BB FCB5:0E6B F_FD9BB (no caller found) */
void F_FD9BB(void)
 while (0 < D_4EEC) {
  D_4EEC = D_4EEC + -1;
  (**(code **)((undefined *)&D_4E6C + D_4EEC * 4))(0xfcb5); }
 return;
/* ==== FD9DA FCB5:0E8A F_FD9DA (no caller found) */
void F_FD9DA(void)
 
 pcVar2 = (char *)F_FC29B();
 local_12 = (char *)C22(in_DX,pcVar2);
 if (*local_12 != -1) {
  bVar1 = true;
  while (bVar1) {
   local_8 = local_12;
   local_12 = F_FDD6E(local_12,(int *)C22(unaff_SS,&local_e),
            (char *)C22(unaff_SS,&local_3),(int *)C22(unaff_SS,&local_a));
   local_8 = local_12;
   if (local_3 == -0x7c) {
    F_FDA84((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -0x7a) {
    F_FDAD1((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -1) {
    bVar1 = false; }
   else {
    func_0x000fc137(0xfb07,1);
    local_12 = local_8; } } }
 return;
/* ==== FDA84 FCB5:0F34 F_FDA84 */
void near F_FDA84(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 F_FDD23(pbVar2 + 3,uVar3,C11(pbVar2[1],bVar1),(int *)C22(unaff_SS,&local_4),
     in_stack_00000006 + -3);
 return;
/* ==== FDAD1 FCB5:0F81 F_FDAD1 */
void near F_FDAD1(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 F_FDBC4((char *)C22(uVar3,pbVar2 + 3),C11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
     (char *)C22(in_stack_0000000a,in_stack_00000008));
 return;
/* ==== FDB24 FCB5:0FD4 F_FDB24 */
undefined1 * near F_FDB24(undefined1 *param_1)
 
 iVar2 = func_0x000fc293(0xfcb5);
 if (iVar2 != 3) {
  func_0x000fc137(); }
 puVar1 = (u8 *)param_1;
 param_1 = (u8 *)C22(param_1._2_2_,(u8 *)param_1 + 1);
 uVar3 = C11(puVar1[2],*param_1);
 puVar1 = puVar1 + 3;
 param_1 = (u8 *)C22(param_1._2_2_,puVar1);
 F_FDE87(puVar1,param_1._2_2_,(uint *)C22(unaff_SS,&local_4),
     (uint *)C22(unaff_SS,&local_6),1);
 F_FDEAB(local_4,local_6,(int *)C22(unaff_SS,&local_a));
 bVar4 = CARRY2(local_a,uVar3);
 local_a = local_a + uVar3;
 local_8 = local_8 + bVar4;
 F_FDED3(local_a,local_8,(uint *)C22(unaff_SS,&local_4),(uint *)C22(unaff_SS,&local_6),1)
 ;
 F_FDE38(local_4,local_6,(uint *)C22(unaff_SS,&param_1),1);
 return param_1;
/* ==== FDBC4 FCB5:1074 F_FDBC4 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
char * __cdecl16near
F_FDBC4(char *param_1,u16 param_2,int *param_3,u16 param_4,char *param_5)
 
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
     F_FDD23((u8 *)&D_503E,0x40,param_2,(int *)C22(param_4,param_3),0x14);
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
    param_1 = F_FDBC4(param_1,param_2,param_3,param_4,param_5); } } }
 if (0 < D_503C) {
  F_FDD23((u8 *)&D_503E,0x40,param_2,(int *)C22(param_4,param_3),D_503C
     );
  D_503C = 0;
  _m5452 = &D_503E; }
 return param_1;
/* ==== FDD23 FCB5:11D3 F_FDD23 */
void __cdecl16near
F_FDD23(u16 param_1,u16 param_2,u16 param_3,int *param_4,int param_5)
 
 iVar1 = *param_4;
 F_FDE87(param_1,param_2,(u16 *)C22(unaff_SS,&local_4),
     (u16 *)C22(unaff_SS,&local_6),1);
 func_0x000fc272(0xfcb5,local_4,local_6,param_3,iVar1,param_5);
 *param_4 = iVar1 + param_5;
 return;
/* ==== FDD6E FCB5:121E F_FDD6E */
char * near F_FDD6E(char *param_1,int *param_2,char *param_3,int *param_4)
 
 if (*param_1 == -1) {
  *param_3 = -1; }
 else {
  if (*param_1 != -0x76) {
   if (*param_1 == -2) {
    param_1 = F_FDB24(param_1); }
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
/* ==== FDE38 FCB5:12E8 F_FDE38 */
void near F_FDE38(uint param_1,uint param_2,uint *param_3,int param_4)
 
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
/* ==== FDE87 FCB5:1337 F_FDE87 */
void __cdecl16near
F_FDE87(u16 param_1,u16 param_2,u16 *param_3,u16 *param_4,int param_5)
 if (param_5 == 0) {
  param_2 = 0x40; }
 *param_3 = param_2;
 *param_4 = param_1;
 return;
/* ==== FDEAB FCB5:135B F_FDEAB */
void near F_FDEAB(uint param_1,uint param_2,int *param_3)
 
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
/* ==== FDED3 FCB5:1383 F_FDED3 */
void near F_FDED3(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)
 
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
/* ==== FDF1E FCB5:13CE F_FDF1E (no caller found) */
/* WARNING: Instruction at (ram,0x000fdf3c) overlaps instruction at (ram,0x000fdf3b)
  */
undefined2 near F_FDF1E(void)
 func_0x000fc293(0xfcb5);
 return 1;
/* ==== FDF42 FCB5:13F2 F_FDF42 (no caller found) */
void F_FDF42(void)
 
 F_FD980();
 if (in_stack_0000000a != 0) {
  func_0x000fc137(0xfd98,1); }
 return;