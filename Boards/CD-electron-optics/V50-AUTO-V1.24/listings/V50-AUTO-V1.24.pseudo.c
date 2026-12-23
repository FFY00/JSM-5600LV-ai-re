/* V50-AUTO V1.24 pseudo-C, made with Ghidra 12.2 (x86 real mode) and shortened.
   Read it together with the .asm file, which is the reference.
   - Numbers in the header of each routine: address in the processor, then segment:offset.
   - D_xxxx and named variables are offsets in segment 0040. Constants used as addresses are too.
   - C22(a,b) joins two words, C11(a,b) two bytes.
   - The decompiler shortens some message words to one byte. The .asm file has the full words.
   - Values returned in DX show up as in_DX. */

/* ==== E0078 DAEB:51C8 F_E0078 (no caller found) */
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
 
 F_E075A();
 init_rs485('!');
 F_E0094(0);
 do {
  while( true ) {
   uVar3 = F_ED002();
   if (uVar3 == 4) break;
   get_message(local_2a,0x40);
   puVar5 = local_2a;
   puVar6 = auStackY_182 + 0x81;
   COPYWORDS(0x14);
   dispatch_message(in_stack_0000ff80,in_stack_0000ff82);
   sample_zsensor(&D_09E6);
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
/* ==== E01A0 E01A:0000 F_E01A0 (no caller found) */
undefined2 F_E01A0(void)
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
/* ==== E0258 E01A:00B8 F_E0258 */
undefined4 near F_E0258(void)
 out(0xffe9,0x40);
 out(0xf816,3);
 out(0xf814,0x4e);
 out(0xf812,0x10);
 return 0xf8120010;
/* ==== E0280 E01A:00E0 F_E0280 */
undefined4 near F_E0280(void)
 out(0xf800,0x13);
 out(0xf802,0xf8);
 out(0xf802,1);
 out(0xf802,0xff);
 return 0xf80200ff;
/* ==== E02A8 E01A:0108 F_E02A8 */
undefined4 near F_E02A8(byte param_1,undefined1 param_2)
 out(0xf80e,0x36);
 out(0xf808,param_2);
 out(0xf808,param_1);
 return C22(0xf808,(uint)param_1);
/* ==== E02CA E01A:012A F_E02CA */
undefined4 near F_E02CA(byte param_1,undefined1 param_2)
 out(0xf80e,0x76);
 out(0xf80a,param_2);
 out(0xf80a,param_1);
 return C22(0xf80a,(uint)param_1);
/* ==== E02EC E01A:014C F_E02EC */
undefined4 near F_E02EC(byte param_1,undefined1 param_2)
 out(0xf80e,0xb6);
 out(0xf80c,param_2);
 out(0xf80c,param_1);
 return C22(0xf80c,(uint)param_1);
/* ==== E030E E01A:016E F_E030E */
undefined4 near F_E030E(void)
 
 F_E02A8(0xc3,0x50);
 F_E02CA(1,0x50);
 uVar1 = F_E02EC(0,0x1e);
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
 F_E0258();
 F_E0280();
 uVar1 = F_E030E();
 return (int)uVar1;
/* ==== E03B0 E01A:0210 F_E03B0 */
undefined1 F_E03B0(undefined1 param_1,undefined1 param_2)
 out(0xf80e,0x36);
 out(0xf808,param_2);
 out(0xf808,param_1);
 return param_1;
/* ==== E03D2 E01A:0232 F_E03D2 */
undefined1 F_E03D2(undefined1 param_1,undefined1 param_2)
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
  F_E0438();
  param_1 = param_1 + -1; } while (param_1 != 0);
 return;
/* ==== E0425 E041:0015 F_E0425 (no caller found) */
void F_E0425(int param_1)
 do {
  F_E05A8();
  param_1 = param_1 + -1; } while (param_1 != 0);
 return;
/* ==== E0438 E041:0028 F_E0438 */
void near F_E0438(void)
 return;
/* ==== E05A8 E041:0198 F_E05A8 (no caller found) */
void near F_E05A8(void)
 return;
/* ==== E05B8 E05B:0008 isr_timer0_report */
undefined4 isr_timer0_report(void)
 
 report_calibration();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E05DC E05B:002C F_E05DC */
undefined4 F_E05DC(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E05F4 E05B:0044 isr_timer1_report */
undefined4 isr_timer1_report(void)
 
 report_contrast_brightness();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0618 E05B:0068 F_E0618 (no caller found) */
undefined2 F_E0618(void)
 
 return in_AX;
/* ==== E0626 E05B:0076 F_E0626 (no caller found) */
undefined2 F_E0626(void)
 
 return in_AX;
/* ==== E0634 E05B:0084 isr_sampling_done */
undefined4 isr_sampling_done(void)
 
 F_E06F2();
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0658 E05B:00A8 F_E0658 (no caller found) */
undefined4 F_E0658(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0670 E05B:00C0 F_E0670 (no caller found) */
undefined4 F_E0670(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E0688 E05B:00D8 F_E0688 (no caller found) */
undefined4 F_E0688(void)
 
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06A0 E05B:00F0 F_E06A0 (no caller found) */
undefined2 F_E06A0(void)
 
 return in_AX;
/* ==== E06AE E05B:00FE isr_timer0_countdown */
undefined4 isr_timer0_countdown(void)
 
 iVar1 = F_EE0AC();
 if (iVar1 == 0) {
  F_EE13C(); }
 else {
  iVar1 = F_EE0AC();
  F_EE09A(iVar1 + -1); }
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== E06F2 E06F:0002 F_E06F2 */
void F_E06F2(void)
 sampling_done_flag = 1;
 return;
/* ==== E0704 E06F:0014 clear_sampling_done */
void clear_sampling_done(void)
 sampling_done_flag = 0;
 return;
/* ==== E0716 E06F:0026 sampling_done */
undefined2 sampling_done(void)
 return sampling_done_flag;
/* ==== E0726 E06F:0036 F_E0726 (no caller found) */
void F_E0726(void)
 D_000E = 1;
 return;
/* ==== E0738 E06F:0048 F_E0738 (no caller found) */
undefined2 F_E0738(void)
 return D_000E;
/* ==== E0748 E06F:0058 F_E0748 (no caller found) */
void F_E0748(void)
 D_000E = 0;
 return;
/* ==== E075A E06F:006A F_E075A */
byte F_E075A(void)
 
 out(0x10,0x68);
 out(0x12,0x34);
 vec_FD_off = 0x84;
 vec_FD_seg = 0xe05b;
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xdf);
 return bVar1 & 0xdf;
/* ==== E0790 E079:0000 F_E0790 */
undefined2 F_E0790(void)
 return 0x40;
/* ==== E079C E079:000C F_E079C */
void F_E079C(void)
 
 uVar1 = F_ECEF4();
 if ((uVar1 == 1) || (uVar1 = F_ECEF4(), uVar1 == 4)) {
  F_F6AA6('\x01');
  return; }
 return;
/* ==== E07C8 E079:0038 F_E07C8 (no caller found) */
void near F_E07C8(void)
 
 scan_auto_AC();
 out(0xc,6);
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 scan_auto_off();
 return;
/* ==== E07F2 E079:0062 F_E07F2 (no caller found) */
void F_E07F2(void)
 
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
/* ==== E0838 E079:00A8 F_E0838 (no caller found) */
void F_E0838(void)
 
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
     F_F9316(0x1600,local_44); }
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
 F_E3D5E();
 return;
/* ==== E0914 E079:0184 F_E0914 (no caller found) */
void F_E0914(void)
 set_AFC(0x800);
 return;
/* ==== E092C E079:019C F_E092C (no caller found) */
void F_E092C(void)
 set_AFC(0xfff);
 return;
/* ==== E0944 E079:01B4 F_E0944 (no caller found) */
void F_E0944(void)
 set_AFC(0x800);
 return;
/* ==== E095C E079:01CC F_E095C (no caller found) */
void F_E095C(void)
 set_AFC(0x500);
 return;
/* ==== E0974 E079:01E4 F_E0974 (no caller found) */
void F_E0974(void)
 set_AFC(0xb00);
 return;
/* ==== E098C E079:01FC F_E098C (no caller found) */
void F_E098C(void)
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
  bVar1 = F_F6A94();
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
 
 uVar1 = F_ECE40();
 if (uVar1 != 0) {
  uVar1 = F_ECE40();
  if (uVar1 != 2) {
   uVar1 = F_ECEBE();
   if (uVar1 != 1) {
    uVar1 = F_ECEBE();
    if (uVar1 != 4) {
     uVar1 = F_ED002();
     if (uVar1 != 1) {
      uVar1 = F_ED002();
      if (uVar1 != 4) {
       return 1; } } } } } }
 return 0;
/* ==== E0B58 E079:03C8 cmd_4101_auto_gun */
void cmd_4101_auto_gun(void)
 
 F_ECBE0();
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  uVar1 = auto_allowed();
  if ((char)uVar1 == '\x01') {
   send_started(0x4104);
   run_auto_function(0x4101);
   F_E079C(); } }
 release_io_bus();
 send_scan_speed();
 send_finished(0x4102);
 return;
/* ==== E0BBC E079:042C cmd_5201_acb */
void cmd_5201_acb(void)
 
 F_ECBE0();
 uVar2 = request_io_bus();
 if ((char)uVar2 == '\x01') {
  uVar2 = auto_allowed();
  if ((char)uVar2 == '\x01') {
   send_started(0x5204);
   run_auto_function(0x5201);
   F_E079C(); } }
 release_io_bus();
 uVar1 = F_EB35E();
 if (C11(xo_AH,uVar1) == 1) {
  send_OL();
  F_EB34C(); }
 send_scan_speed();
 send_finished(0x5202);
 return;
/* ==== E0C34 E079:04A4 cmd_5301_afd */
void cmd_5301_afd(void)
 
 local_6 = 0x5301;
 uVar1 = F_ECBE0();
 if ((uVar1 & 0x80) == 0x80) {
  local_6 = 0x5501; }
 uVar2 = request_io_bus();
 if ((char)uVar2 == '\x01') {
  uVar2 = auto_allowed();
  if ((char)uVar2 == '\x01') {
   send_started(0x5304);
   run_auto_function(local_6);
   F_E079C(); } }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== E0CAE E079:051E cmd_5401_asd */
void cmd_5401_asd(void)
 
 local_6 = (u8 *)0x5401;
 uVar2 = F_ECBE0();
 uVar2 = uVar2 & 0x30;
 if (uVar2 == 0x20) {
  local_6 = (u8 *)0x5601; }
 else if (uVar2 == 0x10) {
  local_6 = (u8 *)&D_5701; }
 else if (uVar2 == 0x30) {
  local_6 = (u8 *)0x5801; }
 uVar3 = request_io_bus();
 if (((char)uVar3 == '\x01') && (uVar3 = auto_allowed(), (char)uVar3 == '\x01')) {
  send_started(0x5404);
  run_auto_function((uint)local_6);
  F_E079C(); }
 release_io_bus();
 if ((uVar2 == 0x10) || (uVar2 == 0x30)) {
  send_OL();
  local_7 = -1;
  while (local_7 != '\0') {
   uVar3 = F_E9A3A();
   local_7 = send_2_words(0,(char)uVar3); }
  local_7 = -1;
  while (local_7 != '\0') {
   uVar3 = F_E9A5A();
   local_7 = send_2_words(0,(char)uVar3); } }
 uVar1 = F_EB35E();
 if (C11(xo_AH,uVar1) == 1) {
  send_OL();
  F_EB34C(); }
 send_scan_speed();
 send_finished(0x5402);
 return;
/* ==== E0DAA E079:061A after_kv_change */
void after_kv_change(void)
 
 uVar4 = F_ECBE0();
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
 F_EE0BC(0xfe,0xe05b,0xfa);
 do {
  get_message((uint *)&D_0A6E,0x40);
  puVar8 = auStackY_138 + 0x81;
  puVar7 = (u16 *)&D_0A6E;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ffca,in_stack_0000ffcc); } while ((D_0A6E != 0x4702) && (iVar6 = F_EE0AC(), iVar6 != 0));
 F_EE13C();
 delay_1000(7);
 uVar5 = request_io_bus();
 if (((char)uVar5 == '\x01') && (uVar4 = F_ECE40(), uVar4 == 4)) {
  send_started(0x5f04);
  run_auto_function(local_6);
  F_E079C(); }
 cVar3 = F_ED9E6();
 if (cVar3 != '\0') {
  F_EE100(8,0xe05b); }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5f02);
 return;
/* ==== E0ECA E079:073A F_E0ECA */
void F_E0ECA(void)
 
 F_EE0BC(0xfe,0xe05b,0xfa);
 do {
  get_message((uint *)&D_0A6E,0x40);
  puVar8 = auStackY_13a + 0x81;
  puVar7 = (u16 *)&D_0A6E;
  COPYWORDS(0x14);
  dispatch_message(in_stack_0000ffc8,in_stack_0000ffca);
  if (D_0A6E == 0x4702) break;
  iVar6 = F_EE0AC(); } while (iVar6 != 0);
 F_EE13C();
 delay_1000(5);
 F_ECBE0();
 uVar4 = request_io_bus();
 if ((char)uVar4 == '\x01') {
  uVar5 = F_ECE40();
  if (uVar5 == 4) {
   send_started(0x5f04);
   run_auto_function(0x200);
   F_E079C(); } }
 cVar3 = F_ED9E6();
 if (cVar3 != '\0') {
  F_EE100(8,0xe05b); }
 release_io_bus();
 send_scan_speed();
 send_finished(0x5f02);
 return;
/* ==== E0FAE E079:081E F_E0FAE */
void F_E0FAE(void)
 
 uVar1 = F_ECBE0();
 uVar1 = uVar1 & 0xc;
 uVar2 = F_ECE40();
 if ((uVar2 == 4) && (uVar1 != 0)) {
  if ((uVar1 == 0xc) || (uVar1 == 4)) {
   after_kv_change();
   return; }
  if (uVar1 == 8) {
   F_E0ECA(); } }
 return;
/* ==== E1000 E079:0870 cmd_5E_chain */
void cmd_5E_chain(void)
 
 local_6 = 0;
 uVar1 = F_ECBE0();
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
  F_E079C(); }
 release_io_bus();
 send_OL();
 send_scan_speed();
 send_finished(0x5e02);
 return;
/* ==== E1094 E079:0904 F_E1094 (no caller found) */
void F_E1094(int param_1)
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
  F_E11C6();
  return; }
 return;
/* ==== E10D4 E079:0944 F_E10D4 (no caller found) */
void F_E10D4(void)
 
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
/* ==== E114A E079:09BA F_E114A (no caller found) */
void F_E114A(void)
 
 for (local_4 = 0; local_4 < 1; local_4 = local_4 + 1) {
  F_E2A68();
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
/* ==== E11C6 E079:0A36 F_E11C6 (no caller found) */
void F_E11C6(void)
 
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  uVar1 = auto_allowed();
  if ((char)uVar1 == '\x01') {
   send_started(0x5304);
   run_auto_function(0x5301);
   F_E079C(); } }
 release_io_bus();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== E1218 E079:0A88 F_E1218 (no caller found) */
undefined2 near F_E1218(uint param_1,uint param_2,int param_3,int param_4)
 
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
  if ((*(int *)(local_a * 6 + 0x2128) == 0) && (*(uint *)(local_a * 6 + 0x2126) <= D_0036))
  break;
  local_a = local_a + 1; }
 set_contrast_PMT(*(u16 *)(local_a * 6 + 0x212a));
 local_b = 1;
 uVar4 = xo_AH;
LAB_e000_1372:
 return C11(uVar4,local_b);
/* ==== E137C E079:0BEC F_E137C (no caller found) */
void F_E137C(void)
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 set_brightness(D_003A);
 delay_1000(1);
 F_E1218(0,0xfff,0x40,0x200);
 D_0038 = get_contrast();
 send_contrast_brightness();
 return;
/* ==== E13E0 E079:0C50 F_E13E0 (no caller found) */
void F_E13E0(void)
 
 uVar1 = request_io_bus();
 if ((char)uVar1 == '\x01') {
  uVar1 = auto_allowed();
  if ((char)uVar1 == '\x01') {
   send_started(0x5404);
   run_auto_function(0x5401);
   F_E079C(); } }
 release_io_bus();
 send_scan_speed();
 send_finished(0x5402);
 return;
/* ==== E202A E143:0BFA F_E202A (no caller found) */
void F_E202A(void)
 
 iVar1 = OL_from_working_distance();
 F_FB5DA(iVar1 - D_0932,0);
 F_FB5DA(100,0);
 F_FB121();
 F_FB0E8();
 return;
/* ==== E2186 E143:0D56 F_E2186 (no caller found) */
/* WARNING: Removing unreachable block (ram,0x000e233a) */
void near F_E2186(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x1a)));
 F_FB0CC(in_stack_0000ffe6,in_stack_0000ffe8);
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
   F_FB5DA(0x79e,0);
   F_FB441(uVar3,iVar5);
   F_FB05A();
   F_FB0E8();
   uVar4 = fp_to_int();
   local_a = (uint)uVar4;
   if (0xfff < local_a) {
    local_4 = local_4 - 1;
    local_a = local_a / 10; }
   if ((local_a < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1;
    local_a = local_a * 10; }
   uVar4 = F_FB5DA(local_8,0);
   if (0x8d06db < uVar4) {
    local_4 = local_4 - 1;
    local_8 = local_8 / 10; }
   D_54F8 = (byte)(local_4 + 1) & 3;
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
/* ==== E23C6 E143:0F96 F_E23C6 */
void near F_E23C6(void)
 
 F_FB0E8();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 F_F8B1A();
 F_F5624();
 F_F5536();
 F_F8090();
 F_F81D2();
 return;
/* ==== E2454 E143:1024 set_OL */
void set_OL(uint param_1)
 OL = param_1;
 F_F8EBA();
 F_E23C6();
 F_F5624();
 F_F5536();
 F_F81D2();
 F_F8090();
 io_board_write(0xf0,4,'$',OL);
 F_E23C6();
 return;
/* ==== E24A8 E143:1078 set_OL_fine */
void set_OL_fine(uint param_1)
 OL_fine = param_1;
 io_board_write(0xf0,0,' ',param_1);
 return;
/* ==== E24D4 E143:10A4 F_E24D4 (no caller found) */
undefined2 F_E24D4(void)
 return 0xde6;
/* ==== E24E6 E143:10B6 F_E24E6 (no caller found) */
undefined2 F_E24E6(void)
 return 0xfe6;
/* ==== E24F8 E143:10C8 F_E24F8 (no caller found) */
undefined2 F_E24F8(void)
 return 0xfea;
/* ==== E250A E143:10DA F_E250A (no caller found) */
void F_E250A(void)
 delay_100us_units(100);
 delay_100us_units(100);
 delay_100us_units(100);
 return;
/* ==== E2534 E143:1104 F_E2534 */
undefined4 near F_E2534(void)
 
 uVar4 = 0xe143;
 uVar3 = 0x2545;
 bVar1 = F_E998A();
 local_6 = (uint)bVar1;
 working_distance_mm((u16 *)C22(unaff_SS,local_a + -3));
 F_FB0CC(uVar3,uVar4);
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
 F_E2534();
 return;
/* ==== E25EE E143:11BE F_E25EE (no caller found) */
uint F_E25EE(void)
 
 uVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(3);
 delay_100(5);
 return uVar1;
/* ==== E262A E143:11FA F_E262A (no caller found) */
uint F_E262A(void)
 
 local_8 = F_E9A2A();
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
/* ==== E26C2 E143:1292 F_E26C2 (no caller found) */
int F_E26C2(void)
 
 set_OL(0x666);
 delay_1000(3);
 local_8 = F_E9A2A();
 iVar1 = OL_from_working_distance();
 for (; local_8 <= iVar1 - 8U; local_8 = local_8 + 4) {
  delay_10(1);
  uVar2 = clamp_OL_666_FFF(local_8);
  set_OL(uVar2); }
 uVar2 = clamp_OL_666_FFF(iVar1 - 8);
 set_OL(uVar2);
 delay_100(5);
 return iVar1;
/* ==== E2748 E143:1318 F_E2748 */
uint F_E2748(void)
 
 set_OL(0x666);
 delay_1000(2);
 uVar1 = OL_from_working_distance();
 uVar2 = clamp_OL_666_FFF(uVar1);
 set_OL(uVar2);
 delay_1000(2);
 return uVar1;
/* ==== E278C E143:135C F_E278C (no caller found) */
void F_E278C(uint param_1)
 
 bVar1 = F_E998A();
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
/* ==== E2830 E143:1400 F_E2830 (no caller found) */
uint F_E2830(uint param_1)
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E284C E143:141C move_AFC_offset_into_OL */
void move_AFC_offset_into_OL(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_10 + -3));
 F_FB0CC(in_stack_0000ffea,in_stack_0000ffec);
 uVar4 = fp_to_int();
 uVar3 = (uint)uVar4;
 uVar1 = F_E9AB2();
 iVar2 = F_E9A2A();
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
 F_E2A68();
 set_video_adc_dacs();
 F_F68B4(0);
 io_board_write(0xf3,0x88,'\0',0);
 io_board_write(0xf3,0x84,'\0',0x20);
 delay_100(1);
 return;
/* ==== E2A0E E143:15DE scan_auto_off */
void scan_auto_off(void)
 
 io_board_write(0xf3,0x84,'\0',0);
 bVar1 = F_F6A94();
 F_F68B4(bVar1);
 return;
/* ==== E2A44 E143:1614 set_scan_pattern */
undefined1 set_scan_pattern(undefined1 param_1)
 out(0,param_1);
 return param_1;
/* ==== E2A56 E143:1626 start_sampling */
undefined2 start_sampling(void)
 out(0xc,6);
 return 6;
/* ==== E2A68 E143:1638 F_E2A68 */
undefined2 F_E2A68(void)
 out(4,0);
 return 0;
/* ==== E2A78 E143:1648 set_video_adc_dacs */
void set_video_adc_dacs(void)
 
 uVar1 = F_ED706();
 out(0x10,uVar1);
 uVar1 = F_ED6E4();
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
/* ==== E2BA2 E143:1772 F_E2BA2 (no caller found) */
int F_E2BA2(int param_1)
 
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
/* ==== E2CBC E143:188C F_E2CBC */
void near F_E2CBC(void)
 D_003C = 0;
 D_003E = 0;
 D_0040 = 0;
 D_0042 = 0;
 D_0044 = 0;
 return;
/* ==== E2CDE E143:18AE F_E2CDE (no caller found) */
undefined1 near F_E2CDE(uint param_1,uint param_2,int param_3)
 
 uVar1 = F_E9A7C();
 if ((C11(xo_AH,uVar1) < 0x4e) || (0x67 < C11(xo_AH,uVar1))) {
  return 1; }
 if ((D_0042 < param_2) || ((param_2 == D_0042 && (D_0040 <= param_1)))) {
  D_0044 = 0; }
 else {
  D_0044 = D_0044 + 1;
  if (param_3 <= D_0044) {
   D_0040 = param_1;
   D_0042 = param_2;
   D_0044 = 0;
   return 0; } }
 D_0042 = param_2;
 D_0040 = param_1;
 return 1;
/* ==== E2D5C E143:192C F_E2D5C */
undefined1 near F_E2D5C(uint param_1,uint param_2,int param_3)
 if ((param_2 < D_003E) || ((param_2 == D_003E && (param_1 <= D_003C)))) {
  if ((param_2 < D_0042) || ((param_2 == D_0042 && (param_1 <= D_0040)))) {
   D_0044 = D_0044 + 1;
   if (D_0044 < param_3) {
    D_0040 = param_1;
    D_0042 = param_2;
    return 1; }
   D_0040 = param_1;
   D_0042 = param_2;
   return 0; } }
 else {
  D_003C = param_1;
  D_003E = param_2; }
 D_0044 = 0;
 D_0040 = param_1;
 D_0042 = param_2;
 return 1;
/* ==== E2DD4 E143:19A4 F_E2DD4 */
uint near F_E2DD4(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5)
 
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
 F_E2CBC();
 return local_6;
/* ==== E2E90 E143:1A60 F_E2E90 */
uint near F_E2E90(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5)
 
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
 F_E2CBC();
 return local_6;
/* ==== E2F5E E143:1B2E F_E2F5E */
uint __cdecl16near
F_E2F5E(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6)
 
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
  cVar2 = F_E2D5C(*puVar7,puVar7[1],param_6);
  if (cVar2 == '\0') break;
  local_6 = local_6 + 1; }
 local_6 = local_6 + 1;
LAB_e000_3033:
 F_E2CBC();
 return local_6;
/* ==== E303E E143:1C0E F_E303E (no caller found) */
uint __cdecl16near
F_E303E(uint param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6)
 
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
  cVar2 = F_E2D5C(*puVar7,puVar7[1],param_6);
  if (cVar2 == '\0') break;
  local_6 = local_6 + 1; }
 local_6 = local_6 + 1;
LAB_e000_3126:
 F_E2CBC();
 return local_6;
/* ==== E3132 E143:1D02 F_E3132 (no caller found) */
uint __cdecl16near
F_E3132(uint param_1,uint param_2,uint param_3,int param_4,undefined4 param_5,int param_6)
 
 set_OL(param_1);
 set_AFC(0x800);
 delay_1000(1);
 local_8 = 0;
 local_4 = param_1;
 do {
  if (param_2 < local_4) {
LAB_e000_3245:
   F_E2CBC();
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
  cVar2 = F_E2D5C(*puVar8,puVar8[1],param_6);
  if (cVar2 == '\0') {
   local_8 = local_8 + 1;
   goto LAB_e000_3245; }
  local_4 = local_4 + uVar3;
  local_8 = local_8 + 1; } while( true );
/* ==== E3250 E143:1E20 F_E3250 (no caller found) */
uint near F_E3250(uint param_1,uint param_2,uint param_3,int param_4,undefined4 param_5)
 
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
/* ==== E36FC E143:22CC F_E36FC (no caller found) */
int near F_E36FC(uint param_1,uint param_2,int param_3,int param_4,undefined4 param_5)
 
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
/* ==== E3812 E143:23E2 F_E3812 */
void F_E3812(uint *param_1,undefined2 param_2,int param_3)
 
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
/* ==== E38B0 E143:2480 F_E38B0 */
void F_E38B0(uint *param_1,undefined2 param_2,int param_3)
 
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
/* ==== E3952 E143:2522 F_E3952 */
uint __cdecl16far
F_E3952(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_10(1);
 local_4 = F_E2DD4(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 F_E3812(local_a,0x40,local_4);
 return local_4;
/* ==== E39A4 E143:2574 F_E39A4 */
uint __cdecl16far
F_E39A4(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = F_E2E90(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 F_E38B0(local_a,0x40,local_4);
 return local_4;
/* ==== E39F6 E143:25C6 F_E39F6 (no caller found) */
uint __cdecl16far
F_E39F6(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = F_E3250(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 F_E38B0(local_a,0x40,local_4);
 return local_4;
/* ==== E3A48 E143:2618 F_E3A48 (no caller found) */
uint __cdecl16far
F_E3A48(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = F_E3132(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 F_E38B0(local_a,0x40,local_4);
 return local_4;
/* ==== E3A9C E143:266C F_E3A9C */
uint __cdecl16far
F_E3A9C(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_10(1);
 local_4 = F_E2F5E(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 F_E3812(local_a,0x40,local_4);
 return local_4;
/* ==== E3AF0 E143:26C0 F_E3AF0 (no caller found) */
uint __cdecl16far
F_E3AF0(uint param_1,int param_2,int param_3,int param_4,u16 param_5,u16 param_6,
   int param_7)
 
 set_AFC(0x800);
 delay_100(2);
 local_4 = F_E303E(param_1,param_2,param_3,param_4,C22(param_6,param_5),param_7);
 F_E38B0(local_a,0x40,local_4);
 return local_4;
/* ==== E3B44 E143:2714 F_E3B44 */
void __cdecl16far
F_E3B44(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_AFC(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3B7A E143:274A F_E3B7A (no caller found) */
void __cdecl16far
F_E3B7A(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 F_E36FC(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3BB0 E143:2780 F_E3BB0 */
void __cdecl16far
F_E3BB0(uint param_1,uint param_2,int param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_OL(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3BE6 E143:27B6 F_E3BE6 */
void __cdecl16far
F_E3BE6(uint param_1,uint param_2,uint param_3,int param_4,u16 param_5,u16 param_6)
 set_AFC(0x800);
 delay_10(1);
 sweep_OL_wide(param_1,param_2,param_3,param_4,C22(param_6,param_5));
 return;
/* ==== E3C1C E143:27EC F_E3C1C (no caller found) */
void near F_E3C1C(undefined2 *param_1,undefined2 param_2,uint param_3)
 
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
/* ==== E3C72 E143:2842 F_E3C72 */
undefined2 F_E3C72(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_E9AB2();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_E9A2A();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3CC4 DAEB:8E14 send_OL */
undefined2 send_OL(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_E9A2A();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3CF6 E143:28C6 send_AFC */
undefined2 send_AFC(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_E9AB2();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3D28 E143:28F8 F_E3D28 (no caller found) */
undefined2 F_E3D28(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_2_words(0,(char)focus_distance);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== E3D5E E143:292E F_E3D5E */
void F_E3D5E(void)
 io_board_write(0xff,0xff,-1,0xffff);
 return;
/* ==== E3D7C E143:294C F_E3D7C (no caller found) */
uint F_E3D7C(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x18) {
  F_F7C82(0xd18);
  return C11(xo_AH,uVar1); }
 return 0xffff;
/* ==== E3DBA E143:298A F_E3DBA (no caller found) */
undefined2 F_E3DBA(int param_1)
 
 uVar1 = 0x40;
 if (param_1 != -1) {
  uVar1 = F_F7C82(param_1 + 0xd00); }
 return uVar1;
/* ==== E3DDE E143:29AE F_E3DDE */
void F_E3DDE(void)
 
 bVar1 = F_E9A7C();
 D_0046 = (uint)bVar1;
 return;
/* ==== E3DF4 E143:29C4 F_E3DF4 (no caller found) */
undefined2 F_E3DF4(void)
 return D_0046;
/* ==== E3E04 E143:29D4 F_E3E04 (no caller found) */
void F_E3E04(void)
 D_0048 = get_contrast();
 return;
/* ==== E3E18 E143:29E8 F_E3E18 (no caller found) */
undefined2 F_E3E18(void)
 return D_0048;
/* ==== E3E28 E143:29F8 F_E3E28 (no caller found) */
void F_E3E28(void)
 
 uVar2 = F_E3DF4();
 bVar1 = F_E9A7C();
 if (uVar2 != bVar1) {
  F_F7C82(uVar2 + 0xd00); }
 return;
/* ==== E3E64 E143:2A34 F_E3E64 (no caller found) */
void F_E3E64(void)
 
 iVar1 = get_contrast();
 iVar2 = F_E3E18();
 if (iVar2 != iVar1) {
  uVar3 = F_E3E18();
  set_contrast_PMT(uVar3); }
 return;
/* ==== E3E8C E143:2A5C F_E3E8C */
void F_E3E8C(void)
 working_distance_mm(&D_004A);
 return;
/* ==== E3EA6 E143:2A76 F_E3EA6 */
void F_E3EA6(undefined2 *param_1)
 *param_1 = D_004A;
 ((u16 *)param_1)[1] = D_004C;
 return;
/* ==== E3EC2 E143:2A92 F_E3EC2 (no caller found) */
uint F_E3EC2(void)
 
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
/* ==== E3F12 E143:2AE2 F_E3F12 (no caller found) */
undefined2 F_E3F12(int param_1)
 
 uVar1 = 0x40;
 if (param_1 != -1) {
  uVar1 = set_contrast_PMT(param_1); }
 return uVar1;
/* ==== E3F2E E143:2AFE F_E3F2E (no caller found) */
void F_E3F2E(void)
 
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
  uVar2 = F_E2BA2(0x200);
  if ((in_DX == 0) && (uVar2 < 0xc0)) break;
  get_contrast();
  set_contrast_PMT(0xff00);
  local_4 = local_4 + 1; }
 return;
/* ==== E3FB4 E143:2B84 auto_focus_by_signal */
void auto_focus_by_signal(void)
 
 F_ECF4E();
 uVar1 = F_ECE88();
 uVar2 = F_ECF4E();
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
/* ==== E4052 E405:0002 F_E4052 */
uint near F_E4052(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== E4074 E405:0024 F_E4074 */
int near F_E4074(uint param_1,uint param_2)
 if (param_1 < param_2) {
  param_1 = 0; }
 else {
  param_1 = param_1 - param_2; }
 return param_1;
/* ==== E4098 E405:0048 set_brightness */
void set_brightness(uint param_1)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x6e)) {
  case 0xe40ec:
   D_0174 = param_1;
   goto LAB_e000_4106; } }
 brightness = param_1;
LAB_e000_4106:
 io_board_write(0xf2,0xad,-0x40,param_1);
 return;
/* ==== E4120 E405:00D0 set_contrast_PMT */
void set_contrast_PMT(undefined2 param_1)
 
 uVar2 = F_ECF4E();
 if (uVar2 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar2 * 2 + 0xf7)) {
  case 0xe4175:
   D_0176 = param_1;
   goto LAB_e000_418f; } }
 contrast = param_1;
LAB_e000_418f:
 F_F91A0(param_1,(byte *)C22(unaff_SS,&local_3),(byte *)C22(unaff_SS,&local_4));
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
 
 uVar1 = F_ECF4E();
 if (uVar1 == 2) {
  D_016E = param_1; }
 else if (uVar1 == 3) {
  D_0172 = param_1; }
 else if (uVar1 == 4) {
  D_018E = param_1; }
 else {
  contrast = param_1; }
 io_board_write(0xf2,0xac,-0x40,param_1);
 return;
/* ==== E429C E405:024C F_E429C */
void F_E429C(uint param_1)
 
 uVar1 = F_ECF4E();
 if (uVar1 == 2) {
  D_016C = param_1; }
 else if (uVar1 == 3) {
  D_0170 = param_1; }
 else if (uVar1 == 4) {
  D_0190 = param_1; }
 else {
  brightness = param_1; }
 io_board_write(0xf2,0xad,-0x40,param_1);
 return;
/* ==== E4316 E405:02C6 F_E4316 (no caller found) */
void F_E4316(uint param_1)
 D_016A = param_1;
 io_board_write(0xf2,0xbc,-0x3c,param_1);
 return;
/* ==== E4342 E405:02F2 F_E4342 */
void F_E4342(uint param_1)
 D_0178 = param_1;
 io_board_write(0xf2,0xbd,-0x3c,param_1);
 return;
/* ==== E436E E405:031E set_CL */
void set_CL(uint param_1)
 io_board_write(0xf0,5,'$',param_1);
 return;
/* ==== E4390 E405:0340 F_E4390 */
undefined2 F_E4390(byte param_1)
 
 uVar1 = 0x40;
 if (param_1 < 8) {
  D_018D = D_018D & 0x80 | param_1;
  uVar1 = io_board_write(0xf2,0xb0,'\0',(uint)D_018D); }
 return uVar1;
/* ==== E43D4 E405:0384 F_E43D4 */
byte F_E43D4(void)
 return D_018D & 0xf;
/* ==== E43EC E405:039C mode_DC_on */
undefined2 mode_DC_on(void)
 out(4,8);
 return 8;
/* ==== E43FE E405:03AE F_E43FE (no caller found) */
char F_E43FE(void)
 
 uVar1 = F_ED706();
 out(0x10,uVar1);
 cVar2 = F_ED6E4();
 out(0x12,cVar2 + -0x20);
 return cVar2 + -0x20;
/* ==== E441A E405:03CA scan_auto_DC */
void scan_auto_DC(void)
 mode_DC_on();
 set_video_adc_dacs();
 F_F68B4(0);
 io_board_write(0xf3,0x88,'\0',0);
 io_board_write(0xf3,0x84,'\0',0x20);
 delay_100(1);
 return;
/* ==== E446E E405:041E scan_restore */
void scan_restore(void)
 
 io_board_write(0xf3,0x84,'\0',0);
 bVar1 = F_F6A94();
 F_F68B4(bVar1);
 return;
/* ==== E44A4 E405:0454 F_E44A4 */
void F_E44A4(void)
 
 bVar1 = F_F6A94();
 if (((bVar1 != 0) && (bVar1 != 1)) && (1 < bVar1)) {
  bVar1 = F_E43D4();
  F_E4390((bVar1 & 4) + 3); }
 return;
/* ==== E44EC E405:049C F_E44EC */
undefined4 near F_E44EC(uint param_1,int param_2,byte param_3)
 
 if ((param_2 != 0) || (param_3 < param_1)) {
  bVar1 = param_1 < param_3;
  param_1 = param_1 - param_3;
  param_2 = param_2 - (uint)bVar1;
  if ((param_2 == 0) && (param_1 < 4)) {
   param_1 = 4;
   param_2 = 0; } }
 return C22(param_2,param_1);
/* ==== E4536 E405:04E6 F_E4536 */
uint near F_E4536(uint param_1,int param_2,byte param_3)
 
 bVar1 = CARRY2(param_1,(uint)param_3);
 param_1 = param_1 + param_3;
 if ((param_2 + (uint)bVar1 != 0) || (0xff < param_1)) {
  param_1 = 0xff; }
 return param_1;
/* ==== E456E E405:051E F_E456E */
void F_E456E(int param_1,uint param_2,uint param_3,uint param_4)
 
 local_5 = -1;
 if (param_1 == 0x1e0d) {
  D_006E = param_2 >> 8;
  uVar2 = 0;
  D_0070 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = F_E44EC(*(uint *)(local_4 * 4 + 0x5a),*(int *)(local_4 * 4 + 0x5c),10);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0x5e) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x60) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = F_E4536(*(uint *)(local_4 * 4 + 0x62),*(int *)(local_4 * 4 + 100),10);
   *(uint *)(local_4 * 4 + 0x5e) = uVar1;
   *(u16 *)(local_4 * 4 + 0x60) = uVar2; }
  D_0092 = param_2 & 0xff;
  uVar2 = 0;
  D_0094 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = F_E4536(*(uint *)(local_4 * 4 + 0x7e),*(int *)(local_4 * 4 + 0x80),7);
   *(uint *)(local_4 * 4 + 0x82) = uVar1;
   *(u16 *)(local_4 * 4 + 0x84) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = F_E44EC(*(uint *)(local_4 * 4 + 0x86),*(int *)(local_4 * 4 + 0x88),7);
   *(u16 *)(local_4 * 4 + 0x82) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x84) = (int)((ulong)uVar3 >> 0x10); }
  D_00B6 = param_3 >> 8;
  uVar2 = 0;
  D_00B8 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = F_E44EC(*(uint *)(local_4 * 4 + 0xa2),*(int *)(local_4 * 4 + 0xa4),10);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0xa6) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xa8) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = F_E4536(*(uint *)(local_4 * 4 + 0xaa),*(int *)(local_4 * 4 + 0xac),10);
   *(uint *)(local_4 * 4 + 0xa6) = uVar1;
   *(u16 *)(local_4 * 4 + 0xa8) = uVar2; }
  D_00DA = param_3 & 0xff;
  uVar2 = 0;
  D_00DC = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = F_E4536(*(uint *)(local_4 * 4 + 0xc6),*(int *)(local_4 * 4 + 200),7);
   *(uint *)(local_4 * 4 + 0xca) = uVar1;
   *(u16 *)(local_4 * 4 + 0xcc) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = F_E44EC(*(uint *)(local_4 * 4 + 0xce),*(int *)(local_4 * 4 + 0xd0),7);
   *(u16 *)(local_4 * 4 + 0xca) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xcc) = (int)((ulong)uVar3 >> 0x10); }
  D_00FE = param_4 >> 8;
  uVar2 = 0;
  D_0100 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar3 = F_E44EC(*(uint *)(local_4 * 4 + 0xea),*(int *)(local_4 * 4 + 0xec),5);
   uVar2 = (u16)((ulong)uVar3 >> 0x10);
   *(u16 *)(local_4 * 4 + 0xee) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0xf0) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar1 = F_E4536(*(uint *)(local_4 * 4 + 0xf2),*(int *)(local_4 * 4 + 0xf4),6);
   *(uint *)(local_4 * 4 + 0xee) = uVar1;
   *(u16 *)(local_4 * 4 + 0xf0) = uVar2; }
  D_0122 = param_4 & 0xff;
  uVar2 = 0;
  D_0124 = 0;
  for (local_4 = 5; local_4 < 9; local_4 = local_4 + 1) {
   uVar1 = F_E4536(*(uint *)(local_4 * 4 + 0x10e),*(int *)(local_4 * 4 + 0x110),7);
   *(uint *)(local_4 * 4 + 0x112) = uVar1;
   *(u16 *)(local_4 * 4 + 0x114) = uVar2; }
  for (local_4 = 3; local_4 != -1; local_4 = local_4 + -1) {
   uVar3 = F_E44EC(*(uint *)(local_4 * 4 + 0x116),*(int *)(local_4 * 4 + 0x118),7);
   *(u16 *)(local_4 * 4 + 0x112) = (int)uVar3;
   *(u16 *)(local_4 * 4 + 0x114) = (int)((ulong)uVar3 >> 0x10); }
  while (local_5 != '\0') {
   local_5 = send_4_words(0x8d,(char)param_2,(char)param_3,(char)param_4); } }
 D_0136 = param_2;
 D_0138 = param_3;
 D_013A = param_4;
 return;
/* ==== E48C0 E405:0870 F_E48C0 */
void F_E48C0(void)
 
 uVar2 = F_ECDBA();
 uVar3 = F_ECDBA();
 uVar3 = uVar3 & 0xf;
 bVar6 = uVar3 == 0;
 puVar5 = (uint *)((int)(u16 *)&D_08B2 + 1);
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
   target_peak_to_peak = D_0082;
   D_0050 = D_0084;
   D_0056 = D_08A6;
   break;
  case 0xe4941:
   target_peak_to_peak = D_0086;
   D_0050 = D_0088;
   D_0056 = D_08A8;
   break;
  case 0xe495b:
   target_peak_to_peak = D_008A;
   D_0050 = D_008C;
   D_0056 = D_08AA;
   break;
  case 0xe4975:
   target_peak_to_peak = D_008E;
   D_0050 = D_0090;
   D_0056 = D_08AC;
   break;
  case 0xe498e:
   target_peak_to_peak = D_0092;
   D_0050 = D_0094;
   D_0056 = D_08AE;
   break;
  case 0xe49a7:
   target_peak_to_peak = D_0096;
   D_0050 = D_0098;
   D_0056 = D_08B0;
   break;
  case 0xe49c0:
   target_peak_to_peak = D_009A;
   D_0050 = D_009C;
   D_0056 = D_08B2;
   break;
  case 0xe49d9:
   target_peak_to_peak = D_009E;
   D_0050 = D_00A0;
   D_0056 = D_08B4;
   break;
  case 0xe49f2:
   target_peak_to_peak = D_00A2;
   D_0050 = D_00A4;
   D_0056 = D_08B6; }
  D_0058 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x9d4)) {
  case 0xe4a44:
   target_average = D_005E;
   D_0054 = D_0060;
   D_005A = D_08DC;
   break;
  case 0xe4a5e:
   target_average = D_0062;
   D_0054 = D_0064;
   D_005A = D_08DA;
   break;
  case 0xe4a78:
   target_average = D_0066;
   D_0054 = D_0068;
   D_005A = D_08D8;
   break;
  case 0xe4a92:
   target_average = D_006A;
   D_0054 = D_006C;
   D_005A = D_08D6;
   break;
  case 0xe4aab:
   target_average = D_006E;
   D_0054 = D_0070;
   D_005A = D_08D4;
   break;
  case 0xe4ac4:
   target_average = D_0072;
   D_0054 = D_0074;
   D_005A = D_08D2;
   break;
  case 0xe4add:
   target_average = D_0076;
   D_0054 = D_0078;
   D_005A = D_08D0;
   break;
  case 0xe4af6:
   target_average = D_007A;
   D_0054 = D_007C;
   D_005A = D_08CE;
   break;
  case 0xe4b0f:
   target_average = D_007E;
   D_0054 = D_0080;
   D_005A = D_08CC;
   break;
  case 0xe4b2f:
   goto override_jmp_e000_4a1f_case_5; }
  D_005C = 0; }
override_jmp_e000_4a1f_case_5:
 return;
/* ==== E4B36 E405:0AE6 F_E4B36 */
void F_E4B36(void)
 
 uVar2 = F_ECDBA();
 uVar3 = F_ECDBA();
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
   target_peak_to_peak = D_0082;
   D_0050 = D_0084;
   D_0056 = D_08A6;
   break;
  case 0xe4bb7:
   target_peak_to_peak = D_0086;
   D_0050 = D_0088;
   D_0056 = D_08A8;
   break;
  case 0xe4bd1:
   target_peak_to_peak = D_008A;
   D_0050 = D_008C;
   D_0056 = D_08AA;
   break;
  case 0xe4beb:
   target_peak_to_peak = D_008E;
   D_0050 = D_0090;
   D_0056 = D_08AC;
   break;
  case 0xe4c04:
   target_peak_to_peak = D_0092;
   D_0050 = D_0094;
   D_0056 = D_08AE;
   break;
  case 0xe4c1d:
   target_peak_to_peak = D_0096;
   D_0050 = D_0098;
   D_0056 = D_08B0;
   break;
  case 0xe4c36:
   target_peak_to_peak = D_009A;
   D_0050 = D_009C;
   D_0056 = D_08B2;
   break;
  case 0xe4c4f:
   target_peak_to_peak = D_009E;
   D_0050 = D_00A0;
   D_0056 = D_08B4;
   break;
  case 0xe4c68:
   target_peak_to_peak = D_00A2;
   D_0050 = D_00A4;
   D_0056 = D_08B6; }
  D_0058 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xc4a)) {
  case 0xe4cba:
   target_average = D_005E;
   D_0054 = D_0060;
   D_005A = D_08DC;
   break;
  case 0xe4cd4:
   target_average = D_0062;
   D_0054 = D_0064;
   D_005A = D_08DA;
   break;
  case 0xe4cee:
   target_average = D_0066;
   D_0054 = D_0068;
   D_005A = D_08D8;
   break;
  case 0xe4d08:
   target_average = D_006A;
   D_0054 = D_006C;
   D_005A = D_08D6;
   break;
  case 0xe4d21:
   target_average = D_006E;
   D_0054 = D_0070;
   D_005A = D_08D4;
   break;
  case 0xe4d3a:
   target_average = D_0072;
   D_0054 = D_0074;
   D_005A = D_08D2;
   break;
  case 0xe4d53:
   target_average = D_0076;
   D_0054 = D_0078;
   D_005A = D_08D0;
   break;
  case 0xe4d6c:
   target_average = D_007A;
   D_0054 = D_007C;
   D_005A = D_08CE;
   break;
  case 0xe4d85:
   target_average = D_007E;
   D_0054 = D_0080;
   D_005A = D_08CC;
   break;
  case 0xe4da5:
   goto override_jmp_e000_4c95_case_5; }
  D_005C = 0; }
override_jmp_e000_4c95_case_5:
 return;
/* ==== E4DAC E405:0D5C F_E4DAC */
void F_E4DAC(void)
 
 uVar2 = F_ECDBA();
 uVar3 = F_ECDBA();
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
   target_peak_to_peak = D_00CA;
   D_0050 = D_00CC;
   D_0056 = D_08A6;
   break;
  case 0xe4e36:
   target_peak_to_peak = D_00CE;
   D_0050 = D_00D0;
   D_0056 = D_08A8;
   break;
  case 0xe4e4f:
   target_peak_to_peak = D_00D2;
   D_0050 = D_00D4;
   D_0056 = D_08AA;
   break;
  case 0xe4e68:
   target_peak_to_peak = D_00D6;
   D_0050 = D_00D8;
   D_0056 = D_08AC;
   break;
  case 0xe4e81:
   target_peak_to_peak = D_00DA;
   D_0050 = D_00DC;
   D_0056 = D_08AE;
   break;
  case 0xe4e9a:
   target_peak_to_peak = D_00DE;
   D_0050 = D_00E0;
   D_0056 = D_08B0;
   break;
  case 0xe4eb4:
   target_peak_to_peak = D_00E2;
   D_0050 = D_00E4;
   D_0056 = D_08B2;
   break;
  case 0xe4ece:
   target_peak_to_peak = D_00E6;
   D_0050 = D_00E8;
   D_0056 = D_08B4;
   break;
  case 0xe4ee8:
   D_0056 = D_08B6;
   D_0058 = 0;
   target_peak_to_peak = D_00EA;
   D_0050 = D_00EC;
   goto LAB_e000_4f08; }
  D_0058 = 0; }
LAB_e000_4f08:
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0xeca)) {
  case 0xe4f3a:
   target_average = D_00A6;
   D_0054 = D_00A8;
   D_005A = D_08DC;
   break;
  case 0xe4f54:
   target_average = D_00AA;
   D_0054 = D_00AC;
   D_005A = D_08DA;
   break;
  case 0xe4f6e:
   target_average = D_00AE;
   D_0054 = D_00B0;
   D_005A = D_08D8;
   break;
  case 0xe4f88:
   target_average = D_00B2;
   D_0054 = D_00B4;
   D_005A = D_08D6;
   break;
  case 0xe4fa1:
   target_average = D_00B6;
   D_0054 = D_00B8;
   D_005A = D_08D4;
   break;
  case 0xe4fba:
   target_average = D_00BA;
   D_0054 = D_00BC;
   D_005A = D_08D2;
   break;
  case 0xe4fd3:
   target_average = D_00BE;
   D_0054 = D_00C0;
   D_005A = D_08D0;
   break;
  case 0xe4fec:
   target_average = D_00C2;
   D_0054 = D_00C4;
   D_005A = D_08CE;
   break;
  case 0xe5005:
   target_average = D_00C6;
   D_0054 = D_00C8;
   D_005A = D_08CC;
   break;
  case 0xe5025:
   goto override_jmp_e000_4f15_case_5; }
  D_005C = 0; }
override_jmp_e000_4f15_case_5:
 return;
/* ==== E502C E405:0FDC F_E502C */
void F_E502C(void)
 
 uVar2 = F_ECDBA();
 uVar3 = F_ECDBA();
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
   target_peak_to_peak = D_0112;
   D_0050 = D_0114;
   D_0056 = D_08A6;
   break;
  case 0xe50ad:
   target_peak_to_peak = D_0116;
   D_0050 = D_0118;
   D_0056 = D_08A8;
   break;
  case 0xe50c7:
   target_peak_to_peak = D_011A;
   D_0050 = D_011C;
   D_0056 = D_08AA;
   break;
  case 0xe50e1:
   target_peak_to_peak = D_011E;
   D_0050 = D_0120;
   D_0056 = D_08AC;
   break;
  case 0xe50fa:
   target_peak_to_peak = D_0122;
   D_0050 = D_0124;
   D_0056 = D_08AE;
   break;
  case 0xe5113:
   target_peak_to_peak = D_0126;
   D_0050 = D_0128;
   D_0056 = D_08B0;
   break;
  case 0xe512c:
   target_peak_to_peak = D_012A;
   D_0050 = D_012C;
   D_0056 = D_08B2;
   break;
  case 0xe5145:
   target_peak_to_peak = D_012E;
   D_0050 = D_0130;
   D_0056 = D_08B4;
   break;
  case 0xe515e:
   target_peak_to_peak = D_0132;
   D_0050 = D_0134;
   D_0056 = D_08B6; }
  D_0058 = 0; }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x1140)) {
  case 0xe51b0:
   target_average = D_00EE;
   D_0054 = D_00F0;
   D_005A = D_08DC;
   break;
  case 0xe51ca:
   target_average = D_00F2;
   D_0054 = D_00F4;
   D_005A = D_08DA;
   break;
  case 0xe51e4:
   target_average = D_00F6;
   D_0054 = D_00F8;
   D_005A = D_08D8;
   break;
  case 0xe51fe:
   target_average = D_00FA;
   D_0054 = D_00FC;
   D_005A = D_08D6;
   break;
  case 0xe5217:
   target_average = D_00FE;
   D_0054 = D_0100;
   D_005A = D_08D4;
   break;
  case 0xe5230:
   target_average = D_0102;
   D_0054 = D_0104;
   D_005A = D_08D2;
   break;
  case 0xe5249:
   target_average = D_0106;
   D_0054 = D_0108;
   D_005A = D_08D0;
   break;
  case 0xe5262:
   target_average = D_010A;
   D_0054 = D_010C;
   D_005A = D_08CE;
   break;
  case 0xe527b:
   target_average = D_010E;
   D_0054 = D_0110;
   D_005A = D_08CC;
   break;
  case 0xe529b:
   goto override_jmp_e000_518b_case_5; }
  D_005C = 0; }
override_jmp_e000_518b_case_5:
 return;
/* ==== E52A2 E405:1252 F_E52A2 */
void F_E52A2(void)
 
 uVar2 = F_ECDBA();
 uVar3 = F_ECDBA();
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
   target_peak_to_peak = D_0112;
   D_0050 = D_0114;
   break;
  case 0xe530f:
   target_peak_to_peak = D_0116;
   D_0050 = D_0118;
   break;
  case 0xe5318:
   target_peak_to_peak = D_011A;
   D_0050 = D_011C;
   break;
  case 0xe5321:
   target_peak_to_peak = D_011E;
   D_0050 = D_0120;
   break;
  case 0xe532a:
   target_peak_to_peak = D_0122;
   D_0050 = D_0124;
   break;
  case 0xe5333:
   target_peak_to_peak = D_0126;
   D_0050 = D_0128;
   break;
  case 0xe533c:
   target_peak_to_peak = D_012A;
   D_0050 = D_012C;
   break;
  case 0xe5345:
   target_peak_to_peak = D_012E;
   D_0050 = D_0130;
   break;
  case 0xe534e:
   target_peak_to_peak = D_0132;
   D_0050 = D_0134; } }
 if (uVar3 < 0x10) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar3 * 2 + 0x131e)) {
  case 0xe538e:
   target_average = D_00EE;
   D_0054 = D_00F0;
   D_005A = D_08DC;
   break;
  case 0xe53a8:
   target_average = D_00F2;
   D_0054 = D_00F4;
   D_005A = D_08DA;
   break;
  case 0xe53c2:
   target_average = D_00F6;
   D_0054 = D_00F8;
   D_005A = D_08D8;
   break;
  case 0xe53dc:
   target_average = D_00FA;
   D_0054 = D_00FC;
   D_005A = D_08D6;
   break;
  case 0xe53f5:
   target_average = D_00FE;
   D_0054 = D_0100;
   D_005A = D_08D4;
   break;
  case 0xe540e:
   target_average = D_0102;
   D_0054 = D_0104;
   D_005A = D_08D2;
   break;
  case 0xe5427:
   target_average = D_0106;
   D_0054 = D_0108;
   D_005A = D_08D0;
   break;
  case 0xe5440:
   target_average = D_010A;
   D_0054 = D_010C;
   D_005A = D_08CE;
   break;
  case 0xe5459:
   target_average = D_010E;
   D_0054 = D_0110;
   D_005A = D_08CC;
   break;
  case 0xe5479:
   goto override_jmp_e000_5369_case_5; }
  D_005C = 0; }
override_jmp_e000_5369_case_5:
 return;
/* ==== E5480 E405:1430 F_E5480 */
void F_E5480(void)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x1456)) {
  case 0xe54d4:
   F_E4B36();
   return;
  case 0xe54dd:
   F_E4DAC();
   return;
  case 0xe54e6:
   F_E502C();
   return;
  case 0xe54ef:
   F_E52A2();
   return; } }
 F_E48C0();
 return;
/* ==== E5502 E405:14B2 send_contrast_brightness */
void send_contrast_brightness(void)
 
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_contrast();
  local_3 = send_2_words(0,(char)uVar1); }
 D_013C = get_contrast();
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_brightness();
  local_3 = send_2_words(0,(char)uVar1); }
 return;
/* ==== E555C E405:150C F_E555C */
void F_E555C(void)
 
 local_3 = -1;
 uVar1 = F_ED034();
 local_8 = F_EFA12();
 if (uVar1 == 2) {
  local_8 = ~local_8 & 0xfff; }
 while (local_3 != '\0') {
  local_3 = send_2_words(0,(char)local_8); }
 D_013E = local_8;
 return;
/* ==== E55BC E405:156C F_E55BC */
void F_E55BC(void)
 
 local_3 = -1;
 bVar1 = F_E43D4();
 iVar2 = (bVar1 & 0xf) + 0x5180;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)iVar2); }
 D_0140 = iVar2;
 return;
/* ==== E55FE E405:15AE average_level */
void average_level(uint *param_1,undefined2 param_2,int param_3,undefined *param_4)
 
 local_6 = 0;
 local_4 = 0;
 for (local_8 = 0; (int)local_8 < param_3; local_8 = local_8 + 1) {
  bVar1 = CARRY2(local_6,(uint)*(byte *)(local_8 | 0x8000));
  local_6 = local_6 + *(byte *)(local_8 | 0x8000);
  local_4 = local_4 + bVar1; }
 D_146A = local_6;
 D_146C = local_4;
 D_146E = (*(code *)param_4)(0xe405);
 *param_1 = D_146A;
 param_1[1] = D_146C;
 param_1[2] = D_146E;
 return;
/* ==== E5677 E405:1627 F_E5677 */
void F_E5677(uint *param_1,undefined2 param_2,int param_3,undefined *param_4)
 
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
 D_1470 = local_6;
 D_1472 = local_4;
 D_1474 = (*(code *)param_4)(0xed62);
 *param_1 = D_1470;
 param_1[1] = D_1472;
 param_1[2] = D_1474;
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
 D_1476 = local_6;
 D_1478 = local_4;
 D_147A = (*(code *)param_5)(0xe405);
 *param_1 = D_1476;
 param_1[1] = D_1478;
 param_1[2] = D_147A;
 return;
/* ==== E5804 E405:17B4 F_E5804 (no caller found) */
void __cdecl16far
F_E5804(uint *param_1,u16 param_2,int param_3,int param_4,undefined *param_5)
 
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
   D_147C = local_6;
   D_147E = local_4;
   D_1480 = (*(code *)param_5)(uVar4);
   *param_1 = D_147C;
   param_1[1] = D_147E;
   param_1[2] = D_1480;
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
/* ==== E5922 E405:18D2 F_E5922 (no caller found) */
void near F_E5922(undefined4 param_1,int param_2)
 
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
/* ==== E5A70 E405:1A20 F_E5A70 */
int near F_E5A70(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_6 = 0;
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 F_E429C(param_1);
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
  F_E429C(local_4);
  average_level((uint *)(local_c * 6 + 0x1526),0x40,param_4,(undefined *)0x560);
  iVar2 = get_brightness();
  *(int *)(local_c * 6 + 0x152a) = iVar2 - param_3;
  if ((*(int *)(local_c * 6 + 0x1528) == 0) && (*(uint *)(local_c * 6 + 0x1526) < param_4)) {
   *(u16 *)(local_c * 6 + 0x1526) = 0;
   *(u16 *)(local_c * 6 + 0x1528) = 0; }
  else {
   F_FB542(); }
  uVar1 = *(uint *)(local_c * 6 + 0x1528);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_c * 6 + 0x1526) <= target_average)))) break;
  local_c = local_c + 1; }
 F_E429C(*(uint *)(local_c * 6 + 0x152a));
 return local_6;
/* ==== E5B9B E405:1B4B bisect_brightness_BEI */
undefined2 near bisect_brightness_BEI(uint param_1,int param_2,uint param_3)
 
 local_10 = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 F_E429C(param_1 + local_6 >> 1);
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_10)) {
   if (local_10 < 0x14) {
    return 0; }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  F_E429C(uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&D_1482,0x40,param_3,(undefined *)0x560);
  if ((D_1484 == 0) && (D_1482 < param_3)) {
   D_1482 = param_3;
   D_1484 = 0; }
  uVar4 = D_1484;
  uVar3 = F_FB441(param_3,0);
  if ((D_0054 < uVar4) || ((uVar4 == D_0054 && (target_average <= uVar3)))) {
   uVar4 = D_1484;
   uVar3 = F_FB441(param_3,0);
   if (uVar4 < D_0054) {
    return 1; }
   if ((uVar4 == D_0054) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = D_1484;
   uVar3 = F_FB441(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0054) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_1484;
   uVar3 = F_FB441(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0054 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 2)) {
   return 1; }
  local_10 = local_10 + 1; } while( true );
/* ==== E5D2B E405:1CDB F_E5D2B */
int near F_E5D2B(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_c = 0;
 scan_auto_AC();
 F_E4390(5);
 D_0142 = param_1;
 local_4 = param_1;
 set_gain(param_1);
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_0142 = D_0142 + param_3;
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
  if ((D_0050 <= uVar5) &&
   ((uVar5 != D_0050 || (target_peak_to_peak <= *(uint *)(local_c * 6 + 0x2126))))) break;
  local_c = local_c + 1; }
 local_4 = *(uint *)(local_c * 6 + 0x212a);
LAB_e000_5e6c:
 set_gain(local_4);
 D_0142 = D_0142 - param_3;
 return local_6;
/* ==== E5E83 E405:1E33 F_E5E83 */
int near F_E5E83(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_c = 0;
 bVar2 = false;
 F_E4390(1);
 local_4 = param_1;
 D_0142 = param_1 + 0xc00;
 set_gain(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_0142 = D_0142 + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_e000_5fe7; }
  local_6 = local_6 + 1;
  if ((0x7ff < local_4) && (!bVar2)) {
   F_E4390(3);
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
  if ((D_0050 <= uVar6) &&
   ((uVar6 != D_0050 || (target_peak_to_peak <= *(uint *)(local_c * 6 + 0x2126))))) break;
  local_c = local_c + 1; }
 local_4 = *(uint *)(local_c * 6 + 0x212a);
LAB_e000_5fe7:
 set_gain(local_4);
 D_0142 = D_0142 - param_3;
 return local_6;
/* ==== E5FFE E405:1FAE F_E5FFE */
int near F_E5FFE(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_c = 0;
 scan_auto_AC();
 F_E4390(5);
 D_0142 = param_1;
 local_4 = param_1;
 set_gain(param_1);
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_0142 = D_0142 + param_3;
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
  if ((D_0050 <= uVar5) &&
   ((uVar5 != D_0050 || (target_peak_to_peak <= *(uint *)(local_c * 6 + 0x2126))))) break;
  local_c = local_c + 1; }
 local_4 = *(uint *)(local_c * 6 + 0x212a);
LAB_e000_613f:
 set_gain(local_4);
 D_0142 = D_0142 - param_3;
 return local_6;
/* ==== E6156 E405:2106 F_E6156 */
int near F_E6156(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_c = 0;
 bVar2 = false;
 F_E4390(1);
 local_4 = param_1;
 D_0142 = param_1 + 0xc00;
 set_gain(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_0142 = D_0142 + param_3;
  if (param_2 < local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_e000_62ba; }
  local_6 = local_6 + 1;
  if ((0x7ff < local_4) && (!bVar2)) {
   F_E4390(3);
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
  if ((D_0050 <= uVar6) &&
   ((uVar6 != D_0050 || (target_peak_to_peak <= *(uint *)(local_c * 6 + 0x2126))))) break;
  local_c = local_c + 1; }
 local_4 = *(uint *)(local_c * 6 + 0x212a);
LAB_e000_62ba:
 set_gain(local_4);
 D_0142 = D_0142 - param_3;
 return local_6;
/* ==== E62D1 E405:2281 F_E62D1 (no caller found) */
undefined2 F_E62D1(void)
 return D_0142;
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
   F_FB542(); }
  iVar2 = get_contrast();
  *(int *)(local_a * 6 + 0x212a) = iVar2 - param_3;
  uVar1 = *(uint *)(local_a * 6 + 0x2128);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_a * 6 + 0x2126) <= target_average)))) break;
  local_a = local_a + 1; }
 iVar2 = *(int *)(local_a * 6 + 0x212a);
LAB_e000_63fe:
 set_contrast_PMT(iVar2);
 return local_c;
/* ==== E640E E405:23BE F_E640E (no caller found) */
undefined2 near F_E640E(uint param_1,int param_2,uint param_3)
 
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
  average_level((uint *)&D_1488,0x40,param_3,(undefined *)0x4e4);
  if ((D_148A == 0) && (D_1488 < param_3)) {
   D_1488 = param_3;
   D_148A = 0; }
  uVar4 = D_148A;
  uVar3 = F_FB441(param_3,0);
  if ((D_0054 < uVar4) || ((uVar4 == D_0054 && (target_average <= uVar3)))) {
   uVar4 = D_148A;
   uVar3 = F_FB441(param_3,0);
   if (uVar4 < D_0054) {
    return 1; }
   if ((uVar4 == D_0054) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = D_148A;
   uVar3 = F_FB441(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0054) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_148A;
   uVar3 = F_FB441(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0054 - uVar1) - (uint)(target_average < uVar3); }
  if ((iVar2 == 0) && (uVar4 < 3)) {
   return 1; }
  local_c = local_c + 1; } while( true );
/* ==== E659A E405:254A F_E659A */
int near F_E659A(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_c = 0;
 local_e = 0;
 F_E9A7C();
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
   F_FB542(); }
  iVar2 = get_brightness();
  *(int *)(local_c * 6 + 0x152a) = iVar2 - param_3;
  uVar1 = *(uint *)(local_c * 6 + 0x1528);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_c * 6 + 0x1526) <= target_average)))) break;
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
  average_level((uint *)&D_1494,0x40,param_3,(undefined *)0x560);
  if ((D_1496 == 0) && (D_1494 < param_3)) {
   D_1494 = param_3;
   D_1496 = 0; }
  uVar4 = D_1496;
  uVar3 = F_FB441(param_3,0);
  if ((D_0054 < uVar4) || ((uVar4 == D_0054 && (target_average <= uVar3)))) {
   uVar4 = D_1496;
   uVar3 = F_FB441(param_3,0);
   if (uVar4 < D_0054) {
    return 1; }
   if ((uVar4 == D_0054) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = D_1496;
   uVar3 = F_FB441(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0054) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_1496;
   uVar3 = F_FB441(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0054 - uVar1) - (uint)(target_average < uVar3); }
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
  if ((D_0050 <= uVar5) &&
   ((uVar5 != D_0050 || (target_peak_to_peak <= *(uint *)(local_a * 6 + 0x2126))))) break;
  local_a = local_a + 1; }
 iVar2 = *(int *)(local_a * 6 + 0x212a);
LAB_e000_6993:
 set_contrast_PMT(iVar2);
 return local_c;
/* ==== E69A3 E405:2953 F_E69A3 */
int F_E69A3(uint param_1,uint param_2,int param_3,int param_4)
 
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
  if ((D_0050 <= uVar5) &&
   ((uVar5 != D_0050 || (target_peak_to_peak <= *(uint *)(local_a * 6 + 0x2126))))) break;
  local_a = local_a + 1; }
 iVar2 = *(int *)(local_a * 6 + 0x212a);
LAB_e000_6acf:
 set_contrast_PMT(iVar2);
 return local_c;
/* ==== E6ADF E405:2A8F F_E6ADF */
void F_E6ADF(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 uVar1 = bisect_brightness_BEI(0x200,0xf00,0x200);
 if ((char)uVar1 == '\x0f') {
  F_E5A70(0x200,0xe00,0x10,0x200); }
 return;
/* ==== E6B30 E405:2AE0 F_E6B30 */
undefined1 F_E6B30(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = F_E5D2B(0x100,0xe00,0x40,0x200);
 if (iVar1 == -1) {
  iVar1 = F_E5E83(0x200,0xf80,0x40,0x200);
  if (iVar1 == -1) {
   return 0; }
  if (iVar1 == 1) {
   F_E4390(5);
   set_gain(0xdff); } }
 return 1;
/* ==== E6BCA E405:2B7A F_E6BCA */
undefined1 F_E6BCA(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = F_E5FFE(0x100,0xe00,0x40,0x200);
 if (iVar1 == -1) {
  iVar1 = F_E6156(0x200,0xf80,0x40,0x200);
  if (iVar1 == -1) {
   return 0; }
  if (iVar1 == 1) {
   F_E4390(5);
   set_gain(0xdff); } }
 return 1;
/* ==== E6C64 E405:2C14 F_E6C64 */
void F_E6C64(void)
 
 cVar1 = F_E6B30();
 if (cVar1 == '\0') {
  cVar1 = F_E6BCA();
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
 uVar2 = F_E4074(uVar1,0x100);
 uVar1 = F_E4052(uVar1,0x100);
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 uVar3 = bisect_brightness(uVar2,uVar1,0x200);
 if ((char)uVar3 == '\x0f') {
  F_E659A(uVar2,uVar1,0x10,0x200); }
 return;
/* ==== E6D4F E405:2CFF fine_contrast */
void fine_contrast(void)
 
 local_a = 0;
 uVar1 = get_contrast();
 uVar2 = F_E4074(uVar1,0x100);
 uVar1 = F_E4052(uVar1,0x100);
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar3 = step_contrast_to_peak(uVar2,uVar1,0x10,0x200);
 if (iVar3 == -1) {
  iVar3 = F_E69A3(uVar2,uVar1,0x10,0x200);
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
  F_E659A(0,0xfff,0x40,0x200); }
 return;
/* ==== E6E4F E405:2DFF full_contrast */
void full_contrast(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = step_contrast_to_peak(0x180,0xfff,0x40,0x200);
 if (iVar1 == -1) {
  F_E69A3(0x180,0xfff,0x40,0x200); }
 return;
/* ==== E6EB1 E405:2E61 F_E6EB1 (no caller found) */
void F_E6EB1(undefined1 param_1)
 D_0144 = param_1;
 return;
/* ==== E6EC3 E405:2E73 F_E6EC3 (no caller found) */
void F_E6EC3(void)
 D_0144 = 0;
 return;
/* ==== E6ED4 E405:2E84 F_E6ED4 (no caller found) */
undefined1 F_E6ED4(void)
 return D_0144;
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
 average_level((uint *)&D_149A,0x40,0x200,(undefined *)0x560);
 if ((D_149C == 0) && (D_149A < 0x200)) {
  D_149A = 0;
  D_149C = 0; }
 else {
  iVar1 = 9;
  do {
   uVar2 = D_149C & 1;
   D_149C = D_149C >> 1;
   D_149A = (uint)(CONCAT12(uVar2 != 0,D_149A) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_1000(1);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 mean_peak_to_peak((uint *)&D_14A0,0x40,0x200,0x20,(undefined *)0x4e4);
 if ((D_14A2 == 0) && (D_14A0 < 0x10)) {
  D_14A0 = 0;
  D_14A2 = 0; }
 else {
  iVar1 = 4;
  do {
   uVar2 = D_14A2 & 1;
   D_14A2 = D_14A2 >> 1;
   D_14A0 = (uint)(CONCAT12(uVar2 != 0,D_14A0) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 if ((D_0054 < D_149C) ||
  ((D_0054 == D_149C && (target_average <= D_149A)))) {
  uVar2 = D_149A - target_average;
  iVar1 = (D_149C - D_0054) - (uint)(D_149A < target_average); }
 else {
  uVar2 = target_average - D_149A;
  iVar1 = (D_0054 - D_149C) - (uint)(target_average < D_149A); }
 if ((D_0050 < D_14A2) ||
  ((D_0050 == D_14A2 && (target_peak_to_peak <= D_14A0)))) {
  uVar3 = D_14A0 - target_peak_to_peak;
  iVar4 = (D_14A2 - D_0050) - (uint)(D_14A0 < target_peak_to_peak); }
 else {
  uVar3 = target_peak_to_peak - D_14A0;
  iVar4 = (D_0050 - D_14A2) - (uint)(target_peak_to_peak < D_14A0); }
 if ((((iVar1 == 0) && (uVar2 < 0xb)) && (iVar4 == 0)) && (uVar3 < 8)) {
  return 1; }
 return 0;
/* ==== E70AB E405:305B acb_mode2 */
void acb_mode2(void)
 F_E429C(0x800);
 F_E6C64();
 F_E6ADF();
 F_E44A4();
 send_contrast_brightness();
 F_E55BC();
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
 uVar1 = F_ECE52();
 if (uVar1 == 1) {
  receive_message(0x4014a6);
  while ((local_4 != 0 && (D_14E6 >> 8 != 0x62))) {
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
 
 uVar1 = F_ECF4E();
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
/* ==== E7282 E721:0072 F_E7282 (no caller found) */
void near F_E7282(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3));
 F_FB0CC(in_stack_0000ffec,in_stack_0000ffee);
 fp_to_int();
 F_E998A();
 uVar1 = F_E9A2A();
 set_OL(uVar1);
 return;
/* ==== E72D4 E721:00C4 send_stigmators */
undefined2 send_stigmators(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_E9A3A();
  uVar1 = send_2_words(0,(char)uVar1);
  local_3 = (char)uVar1; }
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_E9A5A();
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
/* ==== E73DC E721:01CC F_E73DC (no caller found) */
int __cdecl16near
F_E73DC(uint param_1,uint param_2,uint param_3,uint param_4,int param_5,int param_6)
 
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
/* ==== E74D6 E721:02C6 F_E74D6 */
uint F_E74D6(uint param_1)
 if ((0xfff < param_1) || (param_1 < 0x40)) {
  param_1 = 0x800; }
 return param_1;
/* ==== E74F8 E721:02E8 stig_grid */
int near stig_grid(void)
 
 set_stig_X(D_3B66);
 set_stig_Y(D_3B68);
 delay_1000(1);
 local_4 = 0;
 for (local_6 = D_3B66; local_6 <= D_3B6A; local_6 = local_6 + D_3B70) {
  set_stig_X(local_6);
  for (local_8 = D_3B68; local_8 <= D_3B6C; local_8 = local_8 + D_3B70) {
   set_stig_Y(local_8);
   delay_10(8);
   start_sampling();
   do {
    iVar1 = sampling_done(); } while (iVar1 == 0);
   clear_sampling_done();
   iVar1 = sharpness(D_3B6E);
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
 local_8 = F_E74D6(local_6);
 local_a = F_E74D6(local_4);
 D_3B66 = local_8 - 0xa0;
 D_3B68 = local_a - 0xa0;
 D_3B6A = local_8 + 0xa0;
 D_3B6C = local_a + 0xa0;
 D_3B6E = 0x400;
 D_3B70 = 0x40;
 iVar1 = stig_grid();
 pick_best_stig(local_12,0x40,iVar1);
 return;
/* ==== E7688 E721:0478 F_E7688 (no caller found) */
void F_E7688(undefined1 param_1)
 D_0146 = param_1;
 return;
/* ==== E769A E721:048A F_E769A (no caller found) */
void F_E769A(void)
 D_0146 = 0;
 return;
/* ==== E76AC E721:049C F_E76AC (no caller found) */
undefined1 F_E76AC(void)
 return D_0146;
/* ==== E76BC E721:04AC F_E76BC */
void F_E76BC(void)
 auto_stig_grid();
 send_stigmators();
 return;
/* ==== E76D0 E721:04C0 F_E76D0 */
void F_E76D0(void)
 
 local_5 = '\0';
 uVar1 = F_ECF4E();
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
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x535)) {
  case 0xe7771:
   F_E76D0();
   return;
  case 0xe777a:
   F_E76BC(); } }
 return;
/* ==== E7784 E778:0004 set_filament_and_wait */
uint set_filament_and_wait(undefined2 param_1)
 
 local_4 = 0xff;
 while (local_4 != 0) {
  cVar1 = send_1_word((u8)param_1);
  local_4 = (uint)cVar1; }
 local_6 = 0;
 D_3B90 = 0;
 while( true ) {
  if (D_3B90 == 0x8100) {
   return local_4; }
  delay_100(1);
  get_message((uint *)&D_3B90,0x40);
  local_4 = D_3B90;
  if (D_3B90 == stop_word) break;
  if (200 < local_6) {
   return D_3B90; }
  D_3B90 = D_3B90 & 0xff00;
  local_6 = local_6 + 1; }
 return D_3B90;
/* ==== E7800 E778:0080 measure_average */
void measure_average(undefined2 *param_1,undefined2 param_2)
 
 scan_auto_DC();
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 average_level((uint *)&D_3B72,0x40,0xff,(undefined *)(u16 *)&D_00E6);
 *param_1 = D_3B72;
 param_1[1] = D_3B74;
 param_1[2] = D_3B76;
 return;
/* ==== E7866 E778:00E6 F_E7866 (no caller found) */
undefined2 F_E7866(void)
 
 return local_4;
/* ==== E7882 E778:0102 find_filament_saturation */
void find_filament_saturation(void)
 
 D_3B72 = 0;
 D_3B74 = 0;
 D_3B78 = 0;
 D_3B7A = 0;
 D_3BB8 = 0x1c8;
 D_3BBA = 0;
 iVar7 = 0x2f;
 while ((iVar7 != 0 && (D_3BBA = set_filament_and_wait(D_3BB8), D_3BBA != stop_word))) {
  delay_100(3);
  measure_average((u16 *)&D_3B72,0x40);
  uVar4 = D_3B74;
  ((u16 *)&D_3BBC)[iVar7 * 2] = D_3B72;
  ((u16 *)&D_3BBE)[iVar7 * 2] = uVar4;
  delay_100(2);
  measure_average((u16 *)&D_3B72,0x40);
  D_3BBC = D_3B72;
  D_3BBE = D_3B74;
  uVar4 = ((u16 *)&D_3BBE)[iVar7 * 2] + D_3B74 +
      (uint)CARRY2(((u16 *)&D_3BBC)[iVar7 * 2],D_3B72);
  ((u16 *)&D_3BBC)[iVar7 * 2] =
    (int)(CONCAT12((uVar4 & 1) != 0,((u16 *)&D_3BBC)[iVar7 * 2] + D_3B72)
       >> 1);
  ((u16 *)&D_3BBE)[iVar7 * 2] = uVar4 >> 1;
  get_message((uint *)&D_3B90,0x40);
  D_3BB8 = D_3BB8 + -2;
  iVar7 = iVar7 + -1; }
 if (D_3BBA != stop_word) {
  for (iVar7 = 0x2e; iVar7 != 1; iVar7 = iVar7 + -1) {
   uVar3 = ((u16 *)&D_3BBA)[iVar7 * 2] + ((u16 *)&D_3BC2)[iVar7 * 2]
       + (uint)CARRY2(((u16 *)&D_3BB8)[iVar7 * 2],
              ((u16 *)&D_3BC0)[iVar7 * 2]);
   uVar4 = (uint)(CONCAT12((uVar3 & 1) != 0,
               ((u16 *)&D_3BB8)[iVar7 * 2] +
               ((u16 *)&D_3BC0)[iVar7 * 2]) >> 1);
   uVar3 = (uVar3 >> 1) + ((u16 *)&D_3BBE)[iVar7 * 2] +
       (uint)CARRY2(uVar4,((u16 *)&D_3BBC)[iVar7 * 2]);
   *(u16 *)(iVar7 * 4 + 0x3dfc) =
     (int)(CONCAT12((uVar3 & 1) != 0,uVar4 + ((u16 *)&D_3BBC)[iVar7 * 2]) >> 1);
   *(uint *)(iVar7 * 4 + 0x3dfe) = uVar3 >> 1; }
  uVar4 = D_3BC2 + D_3BC6 + (uint)CARRY2(D_3BC0,D_3BC4);
  D_3E02 = uVar4 >> 1;
  D_3E00 = (u16)(CONCAT12((uVar4 & 1) != 0,D_3BC0 + D_3BC4) >> 1);
  uVar4 = D_3C7A + D_3C76 + (uint)CARRY2(D_3C78,D_3C74);
  D_3EBA = uVar4 >> 1;
  D_3EB8 = (uint)(CONCAT12((uVar4 & 1) != 0,D_3C78 + D_3C74) >> 1);
  COPYWORDS(0x2f);
  D_3B72 = 0xffff;
  D_3B74 = 0x7fff;
  COPYWORDS(0x2f);
   else {
    uVar4 = *(uint *)(iVar7 * 4 + 0x3dfc);
    iVar2 = uVar4 - D_3EB8;
    iVar5 = (*(int *)(iVar7 * 4 + 0x3dfe) - D_3EBA) - (uint)(uVar4 < D_3EB8); }
   ((u16 *)&D_3D3C)[iVar7 * 2] = iVar2;
   ((u16 *)&D_3D3E)[iVar7 * 2] = iVar5;
   uVar4 = *(uint *)(iVar7 * 4 + 0x3dfe);
   if ((D_3B7A <= uVar4) &&
    ((uVar4 != D_3B7A || (D_3B78 < *(uint *)(iVar7 * 4 + 0x3dfc))))) {
    D_3B78 = *(uint *)(iVar7 * 4 + 0x3dfc);
    D_3B7A = *(uint *)(iVar7 * 4 + 0x3dfe); }
   uVar4 = *(uint *)(iVar7 * 4 + 0x3dfe);
   if ((uVar4 <= D_3B74) &&
    ((uVar4 != D_3B74 || (*(uint *)(iVar7 * 4 + 0x3dfc) < D_3B72)))) {
    D_3B72 = *(uint *)(iVar7 * 4 + 0x3dfc);
    D_3B74 = *(uint *)(iVar7 * 4 + 0x3dfe); } }
  D_3B7E = D_3B78 - D_3B72;
  D_3B80 = (D_3B7A - D_3B74) - (uint)(D_3B78 < D_3B72);
  F_FB011();
  F_FAFD0();
  F_FB011();
  F_FAE08();
  uVar6 = F_FAEE8();
  D_3B80 = (uint)(uVar6 >> 0x10);
  D_3B7E = (uint)uVar6;
  COPYWORDS(0x2f);
  D_3BB8 = D_3BB8 + iVar7 * 2;
  set_filament_and_wait(D_3BB8);
  wait_load_current(); }
 return;
/* ==== E7BCE E778:044E F_E7BCE (no caller found) */
void F_E7BCE(void)
 
 D_3B72 = 0;
 D_3B74 = 0;
 D_3B78 = 0;
 D_3B7A = 0;
 D_3BB8 = 0x1c8;
 D_3BBA = 0;
 local_4 = 0x2f;
 while ((local_4 != 0 && (D_3BBA = set_filament_and_wait(D_3BB8), D_3BBA != stop_word)))
 {
  delay_100(8);
  measure_average((u16 *)&D_3B72,0x40);
  uVar3 = D_3B74;
  ((u16 *)&D_3BBC)[local_4 * 2] = D_3B72;
  ((u16 *)&D_3BBE)[local_4 * 2] = uVar3;
  delay_100(4);
  measure_average((u16 *)&D_3B72,0x40);
  D_3BBC = D_3B72;
  D_3BBE = D_3B74;
  uVar3 = ((u16 *)&D_3BBE)[local_4 * 2] + D_3B74 +
      (uint)CARRY2(((u16 *)&D_3BBC)[local_4 * 2],D_3B72);
  ((u16 *)&D_3BBC)[local_4 * 2] =
    (int)(CONCAT12((uVar3 & 1) != 0,((u16 *)&D_3BBC)[local_4 * 2] + D_3B72
           ) >> 1);
  ((u16 *)&D_3BBE)[local_4 * 2] = uVar3 >> 1;
  get_message((uint *)&D_3B90,0x40);
  D_3BB8 = D_3BB8 + -2;
  local_4 = local_4 + -1; }
 if (D_3BBA != stop_word) {
  for (local_4 = 0x2e; local_4 != 1; local_4 = local_4 + -1) {
   uVar2 = ((u16 *)&D_3BBA)[local_4 * 2] +
       ((u16 *)&D_3BC2)[local_4 * 2] +
       (uint)CARRY2(((u16 *)&D_3BB8)[local_4 * 2],
             ((u16 *)&D_3BC0)[local_4 * 2]);
   uVar3 = (uint)(CONCAT12((uVar2 & 1) != 0,
               ((u16 *)&D_3BB8)[local_4 * 2] +
               ((u16 *)&D_3BC0)[local_4 * 2]) >> 1);
   uVar2 = (uVar2 >> 1) + ((u16 *)&D_3BBE)[local_4 * 2] +
       (uint)CARRY2(uVar3,((u16 *)&D_3BBC)[local_4 * 2]);
   *(u16 *)(local_4 * 4 + 0x3dfc) =
     (int)(CONCAT12((uVar2 & 1) != 0,uVar3 + ((u16 *)&D_3BBC)[local_4 * 2]) >> 1
        );
   *(uint *)(local_4 * 4 + 0x3dfe) = uVar2 >> 1; }
  uVar3 = D_3BC2 + D_3BC6 + (uint)CARRY2(D_3BC0,D_3BC4);
  D_3E02 = uVar3 >> 1;
  D_3E00 = (u16)(CONCAT12((uVar3 & 1) != 0,D_3BC0 + D_3BC4) >> 1);
  uVar3 = D_3C7A + D_3C76 + (uint)CARRY2(D_3C78,D_3C74);
  D_3EBA = uVar3 >> 1;
  D_3EB8 = (uint)(CONCAT12((uVar3 & 1) != 0,D_3C78 + D_3C74) >> 1);
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   *(uint *)(local_4 * 4 + 0x3dfc) = *(uint *)(local_4 * 4 + 0x3dfc) & 0xff00;
   *(u16 *)(local_4 * 4 + 0x3dfe) = 0; }
  D_3B72 = 0xffff;
  D_3B74 = 0x7fff;
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
   if ((uVar3 < D_3EBA) ||
    ((uVar3 == D_3EBA && (*(uint *)(local_4 * 4 + 0x3dfc) <= D_3EB8)))) {
    puVar1 = (uint *)(local_4 * 4 + 0x3dfc);
    D_3B7E = D_3EB8 - *puVar1;
    iVar4 = (D_3EBA - *(int *)(local_4 * 4 + 0x3dfe)) - (uint)(D_3EB8 < *puVar1); }
   else {
    uVar3 = *(uint *)(local_4 * 4 + 0x3dfc);
    D_3B7E = uVar3 - D_3EB8;
    iVar4 = (*(int *)(local_4 * 4 + 0x3dfe) - D_3EBA) - (uint)(uVar3 < D_3EB8); }
   D_3B80 = iVar4;
   ((u16 *)&D_3D3C)[local_4 * 2] = D_3B7E;
   ((u16 *)&D_3D3E)[local_4 * 2] = iVar4;
   uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
   if ((D_3B7A <= uVar3) &&
    ((uVar3 != D_3B7A || (D_3B78 < *(uint *)(local_4 * 4 + 0x3dfc))))) {
    D_3B78 = *(uint *)(local_4 * 4 + 0x3dfc);
    D_3B7A = *(uint *)(local_4 * 4 + 0x3dfe); }
   uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
   if ((uVar3 <= D_3B74) &&
    ((uVar3 != D_3B74 || (*(uint *)(local_4 * 4 + 0x3dfc) < D_3B72)))) {
    D_3B72 = *(uint *)(local_4 * 4 + 0x3dfc);
    D_3B74 = *(uint *)(local_4 * 4 + 0x3dfe); } }
  for (local_4 = 0x2d; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
   if (((uint)((u16 *)&D_3E02)[local_4 * 2] <= uVar3) &&
    ((((u16 *)&D_3E02)[local_4 * 2] != uVar3 ||
     (*(uint *)(local_4 * 4 + 0x3e00) < *(uint *)(local_4 * 4 + 0x3dfc))))) {
    uVar3 = *(uint *)(local_4 * 4 + 0x3dfe);
    if ((uVar3 <= (uint)((u16 *)&D_3DFA)[local_4 * 2]) &&
     ((uVar3 != ((u16 *)&D_3DFA)[local_4 * 2] ||
      (*(uint *)(local_4 * 4 + 0x3dfc) < (uint)((u16 *)&D_3DF8)[local_4 * 2]))))
    break; } }
  D_3D3C = 0;
  D_3D3E = 0;
  for (local_a = 0x2f; local_a != local_4; local_a = local_a + -1) {
   bVar5 = CARRY2(D_3D3C,((u16 *)&D_3D3C)[local_a * 2]);
   D_3D3C = D_3D3C + ((u16 *)&D_3D3C)[local_a * 2];
   D_3D3E = D_3D3E + ((u16 *)&D_3D3E)[local_a * 2] + (uint)bVar5; }
  F_FB542();
  for (local_4 = 0x2f; local_4 != 0; local_4 = local_4 + -1) {
   uVar3 = D_3D3E << 1 | (uint)((int)D_3D3C < 0);
   if ((uVar3 <= (uint)((u16 *)&D_3D3E)[local_4 * 2]) &&
    ((uVar3 != ((u16 *)&D_3D3E)[local_4 * 2] ||
     (D_3D3C << 1 < (uint)((u16 *)&D_3D3C)[local_4 * 2])))) break; }
  D_3BB8 = D_3BB8 + local_4 * 2;
  set_filament_and_wait(D_3BB8);
  wait_load_current(); }
 return;
/* ==== E7F6E E778:07EE F_E7F6E (no caller found) */
void F_E7F6E(void)
 
 local_4 = 0x1c8;
 local_6 = 0;
 D_3B72 = 0;
 D_3B74 = 0;
 D_3B78 = 0;
 D_3B7A = 0;
 local_8 = 0x2f;
 while ((local_8 != 0 && (local_6 = set_filament_and_wait(local_4), local_6 != stop_word))) {
  delay_100(3);
  measure_average((u16 *)&D_3B72,0x40);
  uVar2 = D_3B74;
  ((u16 *)&D_3BBC)[local_8 * 2] = D_3B72;
  ((u16 *)&D_3BBE)[local_8 * 2] = uVar2;
  delay_100(2);
  measure_average((u16 *)&D_3B72,0x40);
  D_3BBC = D_3B72;
  D_3BBE = D_3B74;
  uVar2 = ((u16 *)&D_3BBE)[local_8 * 2] + D_3B74 +
      (uint)CARRY2(((u16 *)&D_3BBC)[local_8 * 2],D_3B72);
  ((u16 *)&D_3BBC)[local_8 * 2] =
    (int)(CONCAT12((uVar2 & 1) != 0,((u16 *)&D_3BBC)[local_8 * 2] + D_3B72
           ) >> 1);
  ((u16 *)&D_3BBE)[local_8 * 2] = uVar2 >> 1;
  local_4 = local_4 + -2;
  local_8 = local_8 + -1; }
 if (local_6 != stop_word) {
  for (local_8 = 0x2e; local_8 != 1; local_8 = local_8 + -1) {
   uVar3 = ((u16 *)&D_3BBA)[local_8 * 2] +
       ((u16 *)&D_3BC2)[local_8 * 2] +
       (uint)CARRY2(((u16 *)&D_3BB8)[local_8 * 2],
             ((u16 *)&D_3BC0)[local_8 * 2]);
   uVar2 = (uint)(CONCAT12((uVar3 & 1) != 0,
               ((u16 *)&D_3BB8)[local_8 * 2] +
               ((u16 *)&D_3BC0)[local_8 * 2]) >> 1);
   uVar3 = (uVar3 >> 1) + ((u16 *)&D_3BBE)[local_8 * 2] +
       (uint)CARRY2(uVar2,((u16 *)&D_3BBC)[local_8 * 2]);
   *(u16 *)(local_8 * 4 + 0x3dfc) =
     (int)(CONCAT12((uVar3 & 1) != 0,uVar2 + ((u16 *)&D_3BBC)[local_8 * 2]) >> 1
        );
   *(uint *)(local_8 * 4 + 0x3dfe) = uVar3 >> 1; }
  D_3E00 = D_3BC0;
  D_3E02 = D_3BC2;
  D_3EB8 = D_3C78;
  D_3EBA = D_3C7A;
  D_3B72 = 0xffff;
  D_3B74 = 0x7fff;
  for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
   uVar2 = *(uint *)(local_8 * 4 + 0x3dfe);
   if (((uint)((u16 *)&D_3DFA)[local_8 * 2] < uVar2) ||
    ((uVar2 == ((u16 *)&D_3DFA)[local_8 * 2] &&
     ((uint)((u16 *)&D_3DF8)[local_8 * 2] <= *(uint *)(local_8 * 4 + 0x3dfc)))))
   {
    uVar2 = *(uint *)(local_8 * 4 + 0x3dfc);
    D_3B7E = uVar2 - ((u16 *)&D_3DF8)[local_8 * 2];
    iVar4 = (*(int *)(local_8 * 4 + 0x3dfe) - ((u16 *)&D_3DFA)[local_8 * 2]) -
        (uint)(uVar2 < (uint)((u16 *)&D_3DF8)[local_8 * 2]); }
   else {
    puVar1 = (uint *)(local_8 * 4 + 0x3dfc);
    D_3B7E = ((u16 *)&D_3DF8)[local_8 * 2] - *puVar1;
    iVar4 = (((u16 *)&D_3DFA)[local_8 * 2] - *(int *)(local_8 * 4 + 0x3dfe)) -
        (uint)((uint)((u16 *)&D_3DF8)[local_8 * 2] < *puVar1); }
   D_3B80 = iVar4;
   ((u16 *)&D_3D3C)[local_8 * 2] = D_3B7E;
   ((u16 *)&D_3D3E)[local_8 * 2] = iVar4;
   uVar2 = *(uint *)(local_8 * 4 + 0x3dfe);
   if ((D_3B7A <= uVar2) &&
    ((uVar2 != D_3B7A || (D_3B78 < *(uint *)(local_8 * 4 + 0x3dfc))))) {
    D_3B78 = *(uint *)(local_8 * 4 + 0x3dfc);
    D_3B7A = *(uint *)(local_8 * 4 + 0x3dfe); }
   uVar2 = *(uint *)(local_8 * 4 + 0x3dfe);
   if ((uVar2 <= D_3B74) &&
    ((uVar2 != D_3B74 || (*(uint *)(local_8 * 4 + 0x3dfc) < D_3B72)))) {
    D_3B72 = *(uint *)(local_8 * 4 + 0x3dfc);
    D_3B74 = *(uint *)(local_8 * 4 + 0x3dfe); } }
  bVar5 = D_3B78 < D_3B72;
  D_3B78 = D_3B78 - D_3B72;
  D_3B7A = (D_3B7A - D_3B74) - (uint)bVar5;
  if ((D_3B7A == 0) && (D_3B78 < 0x1001)) {
   for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
    *(uint *)(local_8 * 4 + 0x3dfc) = *(uint *)(local_8 * 4 + 0x3dfc) & 0xff00;
    *(u16 *)(local_8 * 4 + 0x3dfe) = 0; } }
  else {
   for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
    *(uint *)(local_8 * 4 + 0x3dfc) = *(uint *)(local_8 * 4 + 0x3dfc) & 0xf000;
    *(u16 *)(local_8 * 4 + 0x3dfe) = 0; } }
  for (local_8 = 0x2f; local_8 != 0; local_8 = local_8 + -1) {
   if ((((u16 *)&D_3DFA)[local_8 * 2] != *(int *)(local_8 * 4 + 0x3dfe)) ||
    (((u16 *)&D_3DF8)[local_8 * 2] != *(int *)(local_8 * 4 + 0x3dfc))) break; }
  set_filament_and_wait(local_4 + local_8 * 2); }
 return;
/* ==== E82A4 E778:0B24 F_E82A4 */
void F_E82A4(int param_1,int param_2,int param_3)
 D_3B78 = 0xffff;
 D_3B7A = 0x7fff;
 for (; param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x31,'\0',param_3);
  param_3 = param_3 + param_2; }
 return;
/* ==== E82E2 E778:0B62 F_E82E2 */
void F_E82E2(int param_1,int param_2,int param_3)
 
 D_3B7E = 0xffff;
 D_3B80 = 0x7fff;
 for (; param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x35,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B72,0x40);
  uVar1 = D_3B74;
  uVar2 = (uint)D_0148;
  *(u16 *)(uVar2 * 4 + 0x42bc) = D_3B72;
  *(u16 *)(uVar2 * 4 + 0x42be) = uVar1;
  D_0148 = D_0148 + 1;
  param_3 = param_3 + param_2; }
 return;
/* ==== E8356 E778:0BD6 gun_tilt_pass1 */
void gun_tilt_pass1(void)
 
 local_4 = 0;
 D_0148 = 0;
 for (local_8 = 0x10; local_8 != 0; local_8 = local_8 + -1) {
  F_E82A4(1,0,local_4);
  F_E82E2(0x10,0x10,0);
  local_4 = local_4 + 0x10;
  get_message((uint *)&D_3B90,0x40);
  if (D_3B90 == stop_word) break; }
 if (D_3B90 != stop_word) {
  for (local_8 = 0; local_8 != 0x100; local_8 = local_8 + 1) {
   uVar1 = *(uint *)(local_8 * 4 + 0x42be);
   if ((uVar1 <= D_3B80) &&
    ((uVar1 != D_3B80 || (*(uint *)(local_8 * 4 + 0x42bc) < D_3B7E)))) {
    D_3B7E = *(uint *)(local_8 * 4 + 0x42bc);
    D_3B80 = *(uint *)(local_8 * 4 + 0x42be);
    D_0148 = (byte)local_8; } }
  result_tilt_X = D_0148 & 0xf0;
  result_tilt_Y = D_0148 * '\x10';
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
 D_0148 = 0;
 for (local_a = 8; local_a != 0; local_a = local_a + -1) {
  F_E82A4(1,0,local_4);
  F_E82E2(8,8,local_6);
  local_4 = local_4 + 8;
  get_message((uint *)&D_3B90,0x40);
  if (D_3B90 == stop_word) break; }
 if (D_3B90 != stop_word) {
  for (local_a = 0; local_a != 0x40; local_a = local_a + 1) {
   uVar1 = *(uint *)(local_a * 4 + 0x42be);
   if ((uVar1 <= D_3B80) &&
    ((uVar1 != D_3B80 || (*(uint *)(local_a * 4 + 0x42bc) < D_3B7E)))) {
    D_3B7E = *(uint *)(local_a * 4 + 0x42bc);
    D_3B80 = *(uint *)(local_a * 4 + 0x42be);
    D_0148 = (byte)local_a; } }
  result_tilt_X = result_tilt_X + (D_0148 & 0xf8);
  result_tilt_Y = result_tilt_Y + (D_0148 + (D_0148 >> 3) * -8) * '\b';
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
 D_0148 = 0;
 for (local_a = 8; local_a != 0; local_a = local_a + -1) {
  F_E82A4(1,0,local_4);
  F_E82E2(8,8,local_6);
  local_4 = local_4 + 8;
  get_message((uint *)&D_3B90,0x40);
  if (D_3B90 == stop_word) break; }
 if (D_3B90 != stop_word) {
  for (local_a = 0; local_a != 0x40; local_a = local_a + 1) {
   uVar1 = *(uint *)(local_a * 4 + 0x42be);
   if ((uVar1 <= D_3B80) &&
    ((uVar1 != D_3B80 || (*(uint *)(local_a * 4 + 0x42bc) < D_3B7E)))) {
    D_3B7E = *(uint *)(local_a * 4 + 0x42bc);
    D_3B80 = *(uint *)(local_a * 4 + 0x42be);
    D_0148 = (byte)local_a; }
   uVar1 = *(uint *)(local_a * 4 + 0x42be);
   if ((uVar1 <= D_3B80) &&
    ((uVar1 != D_3B80 || (*(uint *)(local_a * 4 + 0x42bc) <= D_3B7E)))) {
    D_0149 = (byte)local_a; } }
  uVar1 = ((uint)D_0148 + (uint)D_0149) / 2;
  D_0148 = (byte)uVar1;
  result_tilt_X = result_tilt_X + (char)(uVar1 >> 3) * '\x02';
  result_tilt_Y = result_tilt_Y + (D_0148 + (D_0148 >> 3) * -8) * '\x02';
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
 D_3B72 = 0;
 D_3B74 = 0;
 for (; iVar3 = iVar4, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x31,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B72,0x40);
  uVar2 = D_3B74;
  *(u16 *)(param_1 * 4 + 0x3c7c) = D_3B72;
  *(u16 *)(param_1 * 4 + 0x3c7e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar3 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&D_3C7A)[param_1 * 2] +
      ((u16 *)&D_3C82)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&D_3C78)[param_1 * 2],
            ((u16 *)&D_3C80)[param_1 * 2]);
  uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&D_3C78)[param_1 * 2] +
              ((u16 *)&D_3C80)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c7c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c7e) + (uint)CARRY2(uVar5,*puVar1);
  ((u16 *)&D_3EBC)[param_1 * 2] =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar5 + *puVar1) >> 1);
  ((u16 *)&D_3EBE)[param_1 * 2] = uVar6 >> 1;
  iVar3 = param_1; }
 D_3EC0 = D_3C80;
 D_3EC2 = D_3C82;
 uVar2 = *(u16 *)(iVar4 * 4 + 0x3c7e);
 ((u16 *)&D_3EBC)[iVar4 * 2] = *(u16 *)(iVar4 * 4 + 0x3c7c);
 ((u16 *)&D_3EBE)[iVar4 * 2] = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if (((uint)((u16 *)&D_3EBE)[local_4 * 2] <= D_3B7A) &&
   ((((u16 *)&D_3EBE)[local_4 * 2] != D_3B7A ||
    ((uint)((u16 *)&D_3EBC)[local_4 * 2] < D_3B78)))) {
   D_3B78 = ((u16 *)&D_3EBC)[local_4 * 2];
   D_3B7A = ((u16 *)&D_3EBE)[local_4 * 2];
   result_tilt_X = (byte)local_6; }
  if (((uint)((u16 *)&D_3EBE)[local_4 * 2] <= D_3B7A) &&
   ((((u16 *)&D_3EBE)[local_4 * 2] != D_3B7A ||
    ((uint)((u16 *)&D_3EBC)[local_4 * 2] <= D_3B78)))) {
   D_014E = (byte)local_6; }
  local_6 = local_6 + param_2; }
 uVar5 = ((uint)result_tilt_X + (uint)D_014E) / 2;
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
 D_3B72 = 0;
 D_3B74 = 0;
 for (; iVar3 = iVar4, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x35,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B72,0x40);
  uVar2 = D_3B74;
  *(u16 *)(param_1 * 4 + 0x3c7c) = D_3B72;
  *(u16 *)(param_1 * 4 + 0x3c7e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar3 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&D_3C7A)[param_1 * 2] +
      ((u16 *)&D_3C82)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&D_3C78)[param_1 * 2],
            ((u16 *)&D_3C80)[param_1 * 2]);
  uVar5 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&D_3C78)[param_1 * 2] +
              ((u16 *)&D_3C80)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c7c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c7e) + (uint)CARRY2(uVar5,*puVar1);
  ((u16 *)&D_3EBC)[param_1 * 2] =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar5 + *puVar1) >> 1);
  ((u16 *)&D_3EBE)[param_1 * 2] = uVar6 >> 1;
  iVar3 = param_1; }
 D_3EC0 = D_3C80;
 D_3EC2 = D_3C82;
 uVar2 = *(u16 *)(iVar4 * 4 + 0x3c7e);
 ((u16 *)&D_3EBC)[iVar4 * 2] = *(u16 *)(iVar4 * 4 + 0x3c7c);
 ((u16 *)&D_3EBE)[iVar4 * 2] = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if (((uint)((u16 *)&D_3EBE)[local_4 * 2] <= D_3B7A) &&
   ((((u16 *)&D_3EBE)[local_4 * 2] != D_3B7A ||
    ((uint)((u16 *)&D_3EBC)[local_4 * 2] < D_3B78)))) {
   D_3B78 = ((u16 *)&D_3EBC)[local_4 * 2];
   D_3B7A = ((u16 *)&D_3EBE)[local_4 * 2];
   result_tilt_Y = (byte)local_6; }
  if (((uint)((u16 *)&D_3EBE)[local_4 * 2] <= D_3B7A) &&
   ((((u16 *)&D_3EBE)[local_4 * 2] != D_3B7A ||
    ((uint)((u16 *)&D_3EBC)[local_4 * 2] <= D_3B78)))) {
   D_014F = (byte)local_6; }
  local_6 = local_6 + param_2; }
 uVar5 = ((uint)result_tilt_Y + (uint)D_014F) / 2;
 result_tilt_Y = (byte)uVar5;
 io_board_write(0xf0,0x35,'\0',uVar5);
 return;
/* ==== E8AAC E778:132C gun_tilt_search */
void gun_tilt_search(void)
 gun_tilt_pass1();
 if (D_3B90 != stop_word) {
  delay_1000(2);
  quick_contrast_DC();
  gun_tilt_pass2();
  if (D_3B90 != stop_word) {
   delay_1000(2);
   quick_contrast_DC();
   gun_tilt_pass3();
   if (D_3B90 != stop_word) {
    delay_1000(1);
    D_3B7E = 0xffff;
    D_3B80 = 0x7fff;
    D_3B78 = 0xffff;
    D_3B7A = 0x7fff;
    gun_line_tilt_X(0x20,1,(uint)result_tilt_X);
    if (D_3B90 != stop_word) {
     delay_1000(2);
     quick_contrast_DC();
     D_3B7E = 0xffff;
     D_3B80 = 0x7fff;
     D_3B78 = 0xffff;
     D_3B7A = 0x7fff;
     gun_line_tilt_Y(0x20,1,(uint)result_tilt_Y);
     if (D_3B90 != stop_word) {
      delay_1000(2);
      quick_contrast_DC();
      D_3B7E = 0xffff;
      D_3B80 = 0x7fff;
      D_3B78 = 0xffff;
      D_3B7A = 0x7fff;
      gun_line_tilt_X(0x20,1,(uint)result_tilt_X); } } } } }
 return;
/* ==== E8BC4 E778:1444 gun_line_shift_X */
void gun_line_shift_X(int param_1,int param_2,int param_3)
 
 iVar5 = param_1;
 local_4 = param_1;
 local_6 = param_3;
 D_3B72 = 0;
 D_3B74 = 0;
 for (; iVar4 = iVar5, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x30,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B72,0x40);
  uVar2 = D_3B74;
  *(u16 *)(param_1 * 4 + 0x3c7c) = D_3B72;
  *(u16 *)(param_1 * 4 + 0x3c7e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar4 + -1, param_1 != 0) {
  uVar6 = ((u16 *)&D_3C7A)[param_1 * 2] +
      ((u16 *)&D_3C82)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&D_3C78)[param_1 * 2],
            ((u16 *)&D_3C80)[param_1 * 2]);
  uVar3 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&D_3C78)[param_1 * 2] +
              ((u16 *)&D_3C80)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c7c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c7e) + (uint)CARRY2(uVar3,*puVar1);
  ((u16 *)&D_3EBC)[param_1 * 2] =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar3 + *puVar1) >> 1);
  ((u16 *)&D_3EBE)[param_1 * 2] = uVar6 >> 1;
  iVar4 = param_1; }
 D_3EC0 = D_3C80;
 D_3EC2 = D_3C82;
 uVar2 = *(u16 *)(iVar5 * 4 + 0x3c7e);
 ((u16 *)&D_3EBC)[iVar5 * 2] = *(u16 *)(iVar5 * 4 + 0x3c7c);
 ((u16 *)&D_3EBE)[iVar5 * 2] = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if (((uint)((u16 *)&D_3EBE)[local_4 * 2] <= D_3B7A) &&
   ((((u16 *)&D_3EBE)[local_4 * 2] != D_3B7A ||
    ((uint)((u16 *)&D_3EBC)[local_4 * 2] < D_3B78)))) {
   D_3B78 = ((u16 *)&D_3EBC)[local_4 * 2];
   D_3B7A = ((u16 *)&D_3EBE)[local_4 * 2];
   result_shift_X = (byte)local_6; }
  if (((uint)((u16 *)&D_3EBE)[local_4 * 2] <= D_3B7A) &&
   ((((u16 *)&D_3EBE)[local_4 * 2] != D_3B7A ||
    ((uint)((u16 *)&D_3EBC)[local_4 * 2] <= D_3B78)))) {
   D_0150 = (byte)local_6; }
  local_6 = local_6 + param_2; }
 result_shift_X = (char)(((uint)result_shift_X + (uint)D_0150) / 2);
 return;
/* ==== E8D42 E778:15C2 gun_line_shift_Y */
void gun_line_shift_Y(int param_1,int param_2,int param_3)
 
 iVar5 = param_1;
 local_4 = param_1;
 local_6 = param_3;
 D_3B72 = 0;
 D_3B74 = 0;
 for (; iVar4 = iVar5, param_1 != 0; param_1 = param_1 + -1) {
  io_board_write(0xf0,0x34,'\0',param_3);
  delay_100(2);
  measure_average((u16 *)&D_3B72,0x40);
  uVar2 = D_3B74;
  *(u16 *)(param_1 * 4 + 0x3c7c) = D_3B72;
  *(u16 *)(param_1 * 4 + 0x3c7e) = uVar2;
  param_3 = param_3 + param_2; }
 while (param_1 = iVar4 + -1, param_1 != 1) {
  uVar6 = ((u16 *)&D_3C7A)[param_1 * 2] +
      ((u16 *)&D_3C82)[param_1 * 2] +
      (uint)CARRY2(((u16 *)&D_3C78)[param_1 * 2],
            ((u16 *)&D_3C80)[param_1 * 2]);
  uVar3 = (uint)(CONCAT12((uVar6 & 1) != 0,
              ((u16 *)&D_3C78)[param_1 * 2] +
              ((u16 *)&D_3C80)[param_1 * 2]) >> 1);
  puVar1 = (uint *)(param_1 * 4 + 0x3c7c);
  uVar6 = (uVar6 >> 1) + *(int *)(param_1 * 4 + 0x3c7e) + (uint)CARRY2(uVar3,*puVar1);
  ((u16 *)&D_3EBC)[param_1 * 2] =
    (int)(CONCAT12((uVar6 & 1) != 0,uVar3 + *puVar1) >> 1);
  ((u16 *)&D_3EBE)[param_1 * 2] = uVar6 >> 1;
  iVar4 = param_1; }
 D_3EC0 = D_3C80;
 D_3EC2 = D_3C82;
 uVar2 = *(u16 *)(iVar5 * 4 + 0x3c7e);
 ((u16 *)&D_3EBC)[iVar5 * 2] = *(u16 *)(iVar5 * 4 + 0x3c7c);
 ((u16 *)&D_3EBE)[iVar5 * 2] = uVar2;
 for (; local_4 != 0; local_4 = local_4 + -1) {
  if (((uint)((u16 *)&D_3EBE)[local_4 * 2] <= D_3B80) &&
   ((((u16 *)&D_3EBE)[local_4 * 2] != D_3B80 ||
    ((uint)((u16 *)&D_3EBC)[local_4 * 2] < D_3B7E)))) {
   D_3B7E = ((u16 *)&D_3EBC)[local_4 * 2];
   D_3B80 = ((u16 *)&D_3EBE)[local_4 * 2];
   result_shift_Y = (byte)local_6; }
  if (((uint)((u16 *)&D_3EBE)[local_4 * 2] <= D_3B80) &&
   ((((u16 *)&D_3EBE)[local_4 * 2] != D_3B80 ||
    ((uint)((u16 *)&D_3EBC)[local_4 * 2] <= D_3B7E)))) {
   D_0151 = (byte)local_6; }
  local_6 = local_6 + param_2; }
 result_shift_Y = (char)(((uint)result_shift_Y + (uint)D_0151) / 2);
 return;
/* ==== E8EC0 E778:1740 gun_shift_search */
void gun_shift_search(void)
 
 D_3B7E = 0xffff;
 D_3B80 = 0x7fff;
 D_3B78 = 0xffff;
 D_3B7A = 0x7fff;
 gun_line_shift_X(0x30,1,0x70);
 uVar1 = (uint)result_shift_X;
 get_message((uint *)&D_3B90,0x40);
 if (D_3B90 != stop_word) {
  io_board_write(0xf0,0x30,'\0',uVar1);
  delay_100(10);
  quick_contrast_DC();
  D_3B7E = 0xffff;
  D_3B80 = 0x7fff;
  D_3B78 = 0xffff;
  D_3B7A = 0x7fff;
  gun_line_shift_Y(0x30,1,0x70);
  uVar1 = (uint)result_shift_Y;
  get_message((uint *)&D_3B90,0x40);
  if (D_3B90 != stop_word) {
   io_board_write(0xf0,0x34,'\0',uVar1);
   delay_100(10);
   quick_contrast_DC();
   D_3B7E = 0xffff;
   D_3B80 = 0x7fff;
   D_3B78 = 0xffff;
   D_3B7A = 0x7fff;
   gun_line_shift_X(0x30,1,0x70);
   uVar1 = (uint)result_shift_X;
   get_message((uint *)&D_3B90,0x40);
   if (D_3B90 != stop_word) {
    io_board_write(0xf0,0x30,'\0',uVar1); } } }
 return;
/* ==== E9030 E778:18B0 agun_release_bus */
void agun_release_bus(void)
 
 local_4 = 0xff;
 while (local_4 != 0) {
  cVar1 = send_1_word(0);
  local_4 = (uint)cVar1; }
 local_4 = 0;
 D_3B90 = 0;
 while( true ) {
  if (D_3B90 == 0x5d02) {
   return; }
  delay_100(1);
  get_message((uint *)&D_3B90,0x40);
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
 D_3B90 = 0;
 while( true ) {
  if (D_3B90 == 0x5d04) {
   return; }
  delay_100(1);
  get_message((uint *)&D_3B90,0x40);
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
 D_3B90 = 0;
 while( true ) {
  if (D_3B90 == 0x4702) {
   return; }
  delay_100(1);
  get_message((uint *)&D_3B90,0x40);
  if (D_3B90 == stop_word) break;
  if (400 < local_4) {
   return; }
  local_4 = local_4 + 1; }
 return;
/* ==== E916C E778:19EC auto_filament */
void auto_filament(void)
 
 uVar1 = F_E9A1A();
 agun_request_bus();
 set_CL(0x297);
 set_filament_and_wait(0x1c8);
 for (local_4 = 0; local_4 != 0x32; local_4 = local_4 + 1) {
  delay_1000(1);
  get_message((uint *)&D_3B90,0x40); }
 quick_contrast_DC();
 delay_100(1);
 find_filament_saturation();
 wait_load_current();
 set_filament_and_wait(D_3BB8);
 set_CL(uVar1);
 auto_contrast_brightness();
 return;
/* ==== E91FE E778:1A7E auto_gun_full */
void auto_gun_full(void)
 
 result_shift_Y = 0x80;
 result_shift_X = 0x80;
 result_tilt_Y = 0x80;
 result_tilt_X = 0x80;
 uVar5 = F_E9A1A();
 uVar6 = get_brightness();
 uVar7 = get_contrast();
 uVar3 = F_E998A();
 uVar8 = C11(xo_AH,uVar3);
 if (uVar8 != 0) {
  agun_release_bus();
  agun_set_kV_and_wait(0);
  if (D_3B90 != stop_word) {
   agun_request_bus(); } }
 if (D_3B90 != stop_word) {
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
  get_message((uint *)&D_3B90,0x40);
  if (D_3B90 != stop_word) {
   delay_1000(4);
   quick_contrast_DC();
   gun_tilt_search();
   if (D_3B90 != stop_word) {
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
  cVar4 = send_1_word((char)D_0154);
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
 for (D_3B90 = 0; D_3B90 != 0x8400; D_3B90 = D_3B90 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B90,0x40);
  if (0x50 < local_c) break;
  local_c = local_c + 1; }
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word(bVar2);
  local_c = (uint)cVar4; }
 local_c = 0;
 for (D_3B90 = 0; D_3B90 != 0x8600; D_3B90 = D_3B90 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B90,0x40);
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
 for (D_3B90 = 0; D_3B90 != 0x8500; D_3B90 = D_3B90 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B90,0x40);
  if (0x50 < local_c) break;
  local_c = local_c + 1; }
 local_c = 0xff;
 while (local_c != 0) {
  cVar4 = send_1_word(bVar2);
  local_c = (uint)cVar4; }
 local_c = 0;
 for (D_3B90 = 0; D_3B90 != 0x8700; D_3B90 = D_3B90 & 0xff00) {
  delay_100(1);
  get_message((uint *)&D_3B90,0x40);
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
 
 iVar1 = F_ECE30();
 if (iVar1 == 1) {
  auto_filament();
  return; }
 auto_gun_full();
 return;
/* ==== E9628 E962:0008 F_E9628 */
void F_E9628(undefined1 param_1)
 kV_index = param_1;
 F_EA6C2(0);
 F_F902D();
 F_F53DC();
 F_F8D18();
 F_F868A();
 F_F8148();
 F_F53DC();
 return;
/* ==== E9662 E962:0042 F_E9662 */
void F_E9662(undefined1 param_1)
 D_018A = param_1;
 return;
/* ==== E9674 E962:0054 F_E9674 */
void F_E9674(undefined1 param_1)
 D_018B = param_1;
 return;
/* ==== E9686 E962:0066 F_E9686 */
void F_E9686(undefined1 param_1)
 D_018C = param_1;
 return;
/* ==== E9698 E962:0078 F_E9698 */
void F_E9698(undefined1 param_1)
 D_017F = param_1;
 return;
/* ==== E96AA E962:008A F_E96AA */
void F_E96AA(undefined1 param_1)
 D_017D = param_1;
 return;
/* ==== E96BC E962:009C F_E96BC */
void F_E96BC(undefined1 param_1)
 D_0180 = param_1;
 return;
/* ==== E96CE E962:00AE F_E96CE */
void F_E96CE(undefined1 param_1)
 D_017E = param_1;
 return;
/* ==== E96E0 E962:00C0 F_E96E0 */
void F_E96E0(undefined2 param_1,undefined2 param_2)
 CL = param_2;
 return;
/* ==== E96F2 E962:00D2 F_E96F2 */
void F_E96F2(int param_1,undefined2 param_2)
 if (param_1 == -0x7700) {
  OL = param_2;
  F_F902D();
  F_F53DC();
  F_F8D18();
  F_F868A();
  F_F8148();
  F_F53DC();
  return; }
 if (param_1 == -0x76ff) {
  OL_fine = param_2; }
 return;
/* ==== E973A E962:011A F_E973A */
void F_E973A(undefined2 param_1,undefined2 param_2)
 stig_X = param_2;
 return;
/* ==== E974C E962:012C F_E974C */
void F_E974C(undefined2 param_1,undefined2 param_2)
 stig_Y = param_2;
 return;
/* ==== E975E E962:013E F_E975E */
void F_E975E(undefined1 param_1)
 D_0188 = param_1;
 return;
/* ==== E9770 E962:0150 F_E9770 */
void F_E9770(undefined1 param_1)
 magnification = param_1;
 return;
/* ==== E9782 E962:0162 F_E9782 */
void F_E9782(undefined1 param_1)
 D_0181 = param_1;
 return;
/* ==== E9794 E962:0174 F_E9794 */
void F_E9794(undefined1 param_1)
 D_0182 = param_1;
 return;
/* ==== E97A6 E962:0186 F_E97A6 */
void F_E97A6(undefined2 param_1,undefined2 param_2)
 AFC = param_2;
 return;
/* ==== E97B8 E962:0198 F_E97B8 */
void F_E97B8(undefined1 param_1)
 D_0183 = param_1;
 return;
/* ==== E97CA E962:01AA F_E97CA */
void F_E97CA(undefined1 param_1)
 D_0184 = param_1;
 return;
/* ==== E97DC E962:01BC F_E97DC */
undefined2 F_E97DC(void)
 return 0x40;
/* ==== E97E8 E962:01C8 F_E97E8 */
void F_E97E8(undefined2 param_1,undefined2 param_2)
 scan_rotation_deg = param_2;
 return;
/* ==== E97FA E962:01DA F_E97FA */
void F_E97FA(undefined2 param_1,undefined2 param_2)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x200)) {
  case 0xe984e:
   D_016E = param_2;
   return;
  case 0xe9859:
   D_0172 = param_2;
   return;
  case 0xe9864:
   D_018E = param_2;
   return;
  case 0xe986f:
   D_0176 = param_2;
   return; } }
 contrast = param_2;
 return;
/* ==== E9886 E962:0266 F_E9886 */
void F_E9886(undefined2 param_1,undefined2 param_2)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x28c)) {
  case 0xe98da:
   D_016C = param_2;
   return;
  case 0xe98e5:
   D_0170 = param_2;
   return;
  case 0xe98f0:
   D_0190 = param_2;
   return;
  case 0xe98fb:
   D_0174 = param_2;
   return; } }
 brightness = param_2;
 return;
/* ==== E9912 E962:02F2 F_E9912 */
void F_E9912(undefined2 param_1,undefined2 param_2)
 D_016A = param_2;
 return;
/* ==== E9924 E962:0304 F_E9924 */
void F_E9924(undefined2 param_1,undefined2 param_2)
 D_0178 = param_2;
 return;
/* ==== E9936 E962:0316 F_E9936 */
undefined2 F_E9936(void)
 return 0x40;
/* ==== E9942 E962:0322 F_E9942 */
undefined2 F_E9942(void)
 return 0x40;
/* ==== E994E E962:032E F_E994E */
undefined2 F_E994E(void)
 return 0x40;
/* ==== E995A E962:033A F_E995A */
undefined2 F_E995A(void)
 return 0x40;
/* ==== E9966 E962:0346 F_E9966 */
undefined2 F_E9966(void)
 return 0x40;
/* ==== E9972 E962:0352 F_E9972 */
undefined2 F_E9972(void)
 return 0x40;
/* ==== E997E E962:035E F_E997E */
undefined2 F_E997E(void)
 return 0x40;
/* ==== E998A E962:036A F_E998A */
undefined1 F_E998A(void)
 return kV_index;
/* ==== E999C E962:037C F_E999C */
undefined1 F_E999C(void)
 return D_018A;
/* ==== E99AE E962:038E F_E99AE */
undefined1 F_E99AE(void)
 return D_018B;
/* ==== E99C0 E962:03A0 F_E99C0 */
undefined1 F_E99C0(void)
 return D_018C;
/* ==== E99D2 E962:03B2 F_E99D2 */
undefined1 F_E99D2(void)
 return D_017F;
/* ==== E99E4 E962:03C4 F_E99E4 */
undefined1 F_E99E4(void)
 return D_017D;
/* ==== E99F6 E962:03D6 F_E99F6 */
undefined1 F_E99F6(void)
 return D_0180;
/* ==== E9A08 E962:03E8 F_E9A08 */
undefined1 F_E9A08(void)
 return D_017E;
/* ==== E9A1A E962:03FA F_E9A1A */
undefined2 F_E9A1A(void)
 return CL;
/* ==== E9A2A E962:040A F_E9A2A */
undefined2 F_E9A2A(void)
 return OL;
/* ==== E9A3A E962:041A F_E9A3A */
undefined2 F_E9A3A(void)
 return stig_X;
/* ==== E9A4A E962:042A F_E9A4A */
undefined2 F_E9A4A(void)
 return OL_fine;
/* ==== E9A5A E962:043A F_E9A5A */
undefined2 F_E9A5A(void)
 return stig_Y;
/* ==== E9A6A E962:044A F_E9A6A */
undefined1 F_E9A6A(void)
 return D_0188;
/* ==== E9A7C E962:045C F_E9A7C */
undefined1 F_E9A7C(void)
 return magnification;
/* ==== E9A8E E962:046E F_E9A8E */
undefined1 F_E9A8E(void)
 return D_0181;
/* ==== E9AA0 E962:0480 F_E9AA0 */
undefined1 F_E9AA0(void)
 return D_0182;
/* ==== E9AB2 E962:0492 F_E9AB2 */
undefined2 F_E9AB2(void)
 return AFC;
/* ==== E9AC2 E962:04A2 F_E9AC2 */
undefined1 F_E9AC2(void)
 return D_0183;
/* ==== E9AD4 E962:04B4 F_E9AD4 */
undefined1 F_E9AD4(void)
 return D_0184;
/* ==== E9AE6 E962:04C6 F_E9AE6 */
undefined2 F_E9AE6(void)
 return 0;
/* ==== E9AF4 E962:04D4 F_E9AF4 (no caller found) */
undefined2 F_E9AF4(void)
 return scan_rotation_deg;
/* ==== E9B04 E962:04E4 get_contrast */
undefined2 get_contrast(void)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x50a)) {
  case 0xe9b58:
   return D_016E;
  case 0xe9b60:
   return D_0172;
  case 0xe9b68:
   return D_018E;
  case 0xe9b70:
   return D_0176; } }
 return contrast;
/* ==== E9B80 E962:0560 get_brightness */
undefined2 get_brightness(void)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x586)) {
  case 0xe9bd4:
   return D_016C;
  case 0xe9bdc:
   return D_0170;
  case 0xe9be4:
   return D_0190;
  case 0xe9bec:
   return D_0174; } }
 return brightness;
/* ==== E9BFC E962:05DC F_E9BFC */
undefined2 F_E9BFC(void)
 return D_016A;
/* ==== E9C0C E962:05EC F_E9C0C */
undefined2 F_E9C0C(void)
 return D_0178;
/* ==== E9C1C E962:05FC F_E9C1C */
undefined2 F_E9C1C(void)
 return 1;
/* ==== E9C2C E962:060C F_E9C2C */
undefined2 F_E9C2C(void)
 return 1;
/* ==== E9C3C E962:061C F_E9C3C */
undefined2 F_E9C3C(void)
 return 1;
/* ==== E9C4C E962:062C F_E9C4C */
undefined2 F_E9C4C(void)
 return 1;
/* ==== E9C5C E962:063C F_E9C5C */
undefined2 F_E9C5C(void)
 return 1;
/* ==== E9C6C E962:064C F_E9C6C */
undefined2 F_E9C6C(void)
 return 1;
/* ==== E9C7C E962:065C F_E9C7C */
undefined2 F_E9C7C(void)
 return 1;
/* ==== E9C8C E9C8:000C F_E9C8C */
undefined2 F_E9C8C(void)
 out(4,2);
 return 2;
/* ==== E9C9E E9C8:001E F_E9C9E */
void F_E9C9E(void)
 
 uVar1 = F_ED74A();
 out(0x10,uVar1);
 uVar1 = F_ED728();
 out(0x12,uVar1);
 return;
/* ==== E9CC8 E9C8:0048 sample_zsensor */
void sample_zsensor(uint *param_1)
 
 local_8 = 0;
 set_sample_clock(0,0x28);
 F_E9C8C();
 F_E9C9E();
 set_scan_pattern(0);
 delay_10(5);
 clear_sampling_done();
 start_sampling();
 do {
  iVar1 = sampling_done(); } while (iVar1 == 0);
 clear_sampling_done();
 F_E2A68();
 set_video_adc_dacs();
 for (local_a = 0; (int)local_a < 0x100; local_a = local_a + 1) {
  local_8 = local_8 + *(byte *)((local_a & 0xff) + 0x8000); }
 local_8 = local_8 >> 8;
 F_FAE69();
 F_FAE2E();
 F_FAFD0();
 F_FAE04();
 F_FAD23();
 working_distance_fp = local_8;
 D_46C2 = local_8;
 *param_1 = local_8;
 ((uint *)param_1)[1] = local_8;
 return;
/* ==== E9DBA E9C8:013A working_distance_mm */
void working_distance_mm(undefined2 *param_1)
 
 uVar1 = F_ED182();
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
  uVar1 = D_46C2; }
 F_FAC84();
 if (!bVar3 && cVar5 == cVar4) {
  cVar5 = '\0';
  cVar4 = '\0';
  F_FAC8E(0,0x4250,iVar6,uVar1);
  if (cVar5 != cVar4) {
   iVar2 = xo_DX;
   F_ECE00();
   cVar5 = SBORROW2(iVar2,iVar2);
   cVar4 = '\0';
   F_FB05A();
   F_FAC8E(iVar6,uVar1,iVar6,uVar1);
   if (cVar5 == cVar4) {
    F_FAC5B();
    F_FAC4D(iVar6,uVar1);
    cVar5 = '\0';
    cVar4 = '\0';
    F_FAC8E(0,0x40a0,iVar6,uVar1);
    if (cVar5 == cVar4) {
     cVar5 = '\0';
     cVar4 = '\0';
     bVar3 = true;
     F_FAC8E(0,0x4240,iVar6,uVar1);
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
/* ==== E9ECA E9C8:024A F_E9ECA */
void F_E9ECA(undefined2 *param_1)
 
 uVar2 = D_46C2;
 iVar1 = working_distance_fp;
 cVar5 = '\0';
 cVar4 = '\0';
 bVar3 = true;
 local_a = working_distance_fp;
 local_8 = D_46C2;
 F_FAC84();
 if (!bVar3 && cVar5 == cVar4) {
  cVar5 = '\0';
  cVar4 = '\0';
  F_FAC8E(0,0x4250,iVar1,uVar2);
  if (cVar5 != cVar4) {
   cVar5 = '\0';
   cVar4 = '\0';
   F_FAC8E(0,0x40a0,iVar1,uVar2);
   if (cVar5 == cVar4) {
    cVar5 = '\0';
    cVar4 = '\0';
    bVar3 = true;
    F_FAC8E(0,0x4240,iVar1,uVar2);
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
 F_E9ECA((u16 *)C22(unaff_SS,local_c + -3));
 F_FB0CC(in_stack_0000ffee,in_stack_0000fff0);
 uVar1 = fp_to_int();
 if ((int)uVar1 != D_0292) {
  while (local_7 != '\0') {
   local_7 = send_1_word((char)uVar1); } }
 D_0292 = (int)uVar1;
 return;
/* ==== E9FCC E9FC:000C F_E9FCC */
void F_E9FCC(void)
 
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
/* ==== EA0AE E9FC:00EE F_EA0AE */
void F_EA0AE(void)
 D_0294 = F_E9A2A();
 return;
/* ==== EA0C2 E9FC:0102 F_EA0C2 */
undefined2 F_EA0C2(void)
 return D_0294;
/* ==== EA0D2 E9FC:0112 F_EA0D2 */
void F_EA0D2(void)
 
 uVar1 = F_E9A7C();
 D_0296 = C11(xo_AH,uVar1);
 return;
/* ==== EA0E6 E9FC:0126 F_EA0E6 */
undefined2 F_EA0E6(void)
 return D_0296;
/* ==== EA0F6 E9FC:0136 F_EA0F6 */
void F_EA0F6(void)
 D_0298 = F_E9A1A();
 return;
/* ==== EA10A E9FC:014A F_EA10A */
undefined2 F_EA10A(void)
 return D_0298;
/* ==== EA11A E9FC:015A F_EA11A */
void F_EA11A(void)
 
 uVar1 = F_E998A();
 D_029A = C11(xo_AH,uVar1);
 return;
/* ==== EA12E E9FC:016E F_EA12E */
undefined2 F_EA12E(void)
 return D_029A;
/* ==== EA13E E9FC:017E F_EA13E */
void F_EA13E(void)
 F_EA0C2();
 F_E9A2A();
 return;
/* ==== EA17E E9FC:01BE F_EA17E */
undefined2 F_EA17E(void)
 
 iVar2 = F_EA0E6();
 uVar1 = F_E9A7C();
 if (iVar2 == C11(xo_AH,uVar1)) {
  return 0; }
 return 1;
/* ==== EA1BA E9FC:01FA F_EA1BA */
undefined2 F_EA1BA(void)
 
 iVar1 = F_EA10A();
 iVar2 = F_E9A1A();
 if (iVar1 == iVar2) {
  return 0; }
 return 1;
/* ==== EA1F6 E9FC:0236 F_EA1F6 */
undefined2 F_EA1F6(void)
 
 iVar2 = F_EA12E();
 uVar1 = F_E998A();
 if (iVar2 == C11(xo_AH,uVar1)) {
  return 0; }
 return 1;
/* ==== EA232 E9FC:0272 F_EA232 */
void F_EA232(void)
 
 F_EA532((u16 *)C22(unaff_SS,local_6 + -3));
 F_FB0CC(in_stack_0000fff4,in_stack_0000fff6);
 F_FAC4D(in_stack_0000fff4,in_stack_0000fff6);
 return;
/* ==== EA262 E9FC:02A2 F_EA262 (no caller found) */
void F_EA262(void)
 F_E998A();
 return;
/* ==== EA274 E9FC:02B4 F_EA274 */
void F_EA274(void)
 F_EA37E();
 return;
/* ==== EA284 E9FC:02C4 F_EA284 (no caller found) */
void near F_EA284(void)
 
 uVar1 = F_E998A();
 if (C11(xo_AH,uVar1) < 0x15) {
  uVar1 = F_E9A7C();
  if (0x37 < C11(xo_AH_00,uVar1)) {
   uVar1 = 0x3c;
   goto LAB_e000_a2a9; } }
 uVar1 = 0x50;
LAB_e000_a2a9:
 set_sample_clock(0,uVar1);
 return;
/* ==== EA2B8 E9FC:02F8 F_EA2B8 (no caller found) */
undefined2 near F_EA2B8(void)
 
 uVar4 = 0xe9fc;
 uVar3 = 0xa2ce;
 uVar1 = F_E998A();
 if (C11(xo_AH,uVar1) < 0x19) {
  local_4 = 0x1c; }
 else {
  local_4 = 0x24; }
 working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3));
 F_FB0CC(uVar3,uVar4);
 uVar2 = fp_to_int();
 if ((uint)uVar2 < 10) {
  uVar1 = F_E998A();
  if (C11(xo_AH_00,uVar1) < 0x19) {
   local_4 = 0x24; } }
 return local_4;
/* ==== EA318 E9FC:0358 F_EA318 */
int F_EA318(void)
 if ((D_0050 == 0) && (target_peak_to_peak < 0x14)) {
  return 0x20; }
 return target_peak_to_peak - 0xe;
/* ==== EA35C E9FC:039C F_EA35C (no caller found) */
void near F_EA35C(void)
 scan_auto_DC();
 scan_auto_AC();
 delay_100(1);
 return;
/* ==== EA37E E9FC:03BE F_EA37E */
uint F_EA37E(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 delay_10(5);
 start_sampling();
 do {
  iVar2 = sampling_done(); } while (iVar2 == 0);
 clear_sampling_done();
 mean_peak_to_peak((uint *)&D_46C4,0x40,0x200,0x20,(undefined *)0x4e4);
 if ((D_46C6 == 0) && (D_46C4 < 0x10)) {
  D_029E = 0; }
 else {
  iVar2 = 4;
  D_029E = D_46C4;
  uVar3 = D_46C6;
  do {
   uVar1 = uVar3 & 1;
   uVar3 = uVar3 >> 1;
   D_029E = (uint)(CONCAT12(uVar1 != 0,D_029E) >> 1);
   iVar2 = iVar2 + -1; } while (iVar2 != 0); }
 return D_029E;
/* ==== EA412 E9FC:0452 F_EA412 (no caller found) */
uint near F_EA412(void)
 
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
 uVar2 = F_FB441(0x1fc,0);
 return uVar2;
/* ==== EA49A E9FC:04DA F_EA49A */
int F_EA49A(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3));
 F_FB0CC(in_stack_0000ffee,in_stack_0000fff0);
 uVar3 = fp_to_int();
 uVar1 = (uint)uVar3;
 uVar2 = F_F6EAE();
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
/* ==== EA532 E9FC:0572 F_EA532 */
void F_EA532(undefined2 *param_1)
 
 uStack_10 = 0x40;
 local_e = 0;
 local_c = 0;
 working_distance_mm((int *)C22(0x40,&local_6));
 F_E3EA6((int *)C22(0x40,&local_a));
 cVar4 = SCARRY2((int)register0x00000010 + -0x14,4);
 cVar3 = (int)&uStack_10 < 0;
 F_FAC8E(local_a,local_8,local_6,local_4);
 if (cVar4 != cVar3) {
  local_6 = local_a;
  local_4 = local_8; }
 iVar1 = local_6;
 uVar2 = local_4;
 F_FA819();
 local_c = uVar2;
 local_e = iVar1;
 F_E3E8C();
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
 average_level((uint *)&D_46CA,0x40,0x200,(undefined *)0x560);
 if ((D_46CC == 0) && (D_46CA < 0x200)) {
  D_46CA = 0;
  D_46CC = 0; }
 else {
  iVar1 = 9;
  do {
   uVar2 = D_46CC & 1;
   D_46CC = D_46CC >> 1;
   D_46CA = (uint)(CONCAT12(uVar2 != 0,D_46CA) >> 1);
   iVar1 = iVar1 + -1; } while (iVar1 != 0); }
 if ((D_0054 < D_46CC) ||
  ((D_0054 == D_46CC && (target_average <= D_46CA)))) {
  uVar2 = D_46CA - target_average;
  iVar1 = (D_46CC - D_0054) - (uint)(D_46CA < target_average); }
 else {
  uVar2 = target_average - D_46CA;
  iVar1 = (D_0054 - D_46CC) - (uint)(target_average < D_46CA); }
 uVar3 = get_contrast();
 if (((uVar3 < 0x4c0) || (iVar1 != 0)) || (0x31 < uVar2)) {
  local_3 = 0; }
 else {
  local_3 = 1; }
 return local_3;
/* ==== EA6C2 E9FC:0702 F_EA6C2 */
void F_EA6C2(undefined1 param_1)
 afd_level = param_1;
 return;
/* ==== EA6D4 E9FC:0714 F_EA6D4 */
undefined1 F_EA6D4(void)
 return afd_level;
/* ==== EA6E4 E9FC:0724 F_EA6E4 */
undefined1 near F_EA6E4(void)
 
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x401) || (0xbff < uVar1)) {
  if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
   local_5 = 0; }
  else {
   local_5 = 2; } }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EA736 E9FC:0776 F_EA736 */
undefined1 near F_EA736(void)
 
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EA774 E9FC:07B4 F_EA774 (no caller found) */
undefined1 near F_EA774(void)
 
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x701) || (0x8ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== EA7B2 E9FC:07F2 F_EA7B2 (no caller found) */
void near F_EA7B2(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 F_E3B44(0,0xfff,0x100,0x100,0xde6,0x40);
 F_EA6E4();
 return;
/* ==== EA80E E9FC:084E F_EA80E */
void near F_EA80E(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 F_E3B44(0,0xfff,0x100,0x200,0xde6,0x40);
 F_EA6E4();
 return;
/* ==== EA86A E9FC:08AA F_EA86A (no caller found) */
void near F_EA86A(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xfc);
 F_E3B44(0,0xfff,0x100,0x400,0xde6,0x40);
 F_EA6E4();
 return;
/* ==== EA8C6 E9FC:0906 F_EA8C6 */
void near F_EA8C6(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 F_E3B44(0,0xfff,0xc0,0x100,0xde6,0x40);
 F_EA6E4();
 return;
/* ==== EA922 E9FC:0962 F_EA922 (no caller found) */
void near F_EA922(void)
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 F_E3B44(0x100,0xf00,0x80,0x200,0xde6,0x40);
 F_EA6E4();
 return;
/* ==== EA97E E9FC:09BE F_EA97E (no caller found) */
void near F_EA97E(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xfc);
 F_E3B44(0x100,0xf00,0x80,0x400,0xde6,0x40);
 F_EA6E4();
 return;
/* ==== EA9DA E9FC:0A1A F_EA9DA */
void near F_EA9DA(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 F_E3B44(0x400,0xc00,0x40,0x100,0xfea,0x40);
 F_EA736();
 return;
/* ==== EAA36 E9FC:0A76 F_EAA36 (no caller found) */
void near F_EAA36(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0x21);
 F_E3B44(0x400,0xc00,0x40,0x200,0xfea,0x40);
 F_EA736();
 return;
/* ==== EAA92 E9FC:0AD2 F_EAA92 */
void near F_EAA92(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 F_E3B44(0x400,0xc00,0x80,0x400,0xfea,0x40);
 F_EA736();
 return;
/* ==== EAAFE E9FC:0B3E F_EAAFE */
void F_EAAFE(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 F_E3B44(0x400,0xc00,0x40,0x200,0xfea,0x40);
 F_EA736();
 return;
/* ==== EAB5A E9FC:0B9A F_EAB5A */
void F_EAB5A(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0xfc);
 F_E3B44(0x400,0xc00,0x80,0x400,0xfea,0x40);
 F_EA736();
 return;
/* ==== EABCA E9FC:0C0A F_EABCA (no caller found) */
void near F_EABCA(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0);
 F_E3B44(0x600,0xa00,0x40,0x100,0xfea,0x40);
 F_EA774();
 return;
/* ==== EAC26 E9FC:0C66 F_EAC26 (no caller found) */
void near F_EAC26(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x38) {
  uVar1 = 0x78; }
 else {
  uVar1 = 0x46; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 F_E3B44(0x600,0xa00,0x60,0x400,0xfea,0x40);
 F_EA774();
 return;
/* ==== EAC92 E9FC:0CD2 F_EAC92 */
undefined1 near F_EAC92(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar2 = F_E9AB2();
 uVar1 = F_E9A7C();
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
 F_E3A9C(local_8,iVar2,local_c,0x200,0x11ea,0x40,5);
 if ((0x37 < uVar3) && (uVar3 < 0x6f)) {
  uVar3 = F_E9AB2();
  if ((uVar3 <= local_c * 2 + local_8) || ((uint)(iVar2 + local_c * -2) <= uVar3)) {
   return 0; } }
 return 1;
/* ==== EADE4 E9FC:0E24 F_EADE4 */
undefined1 near F_EADE4(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar2 = F_E9AB2();
 uVar1 = F_E9A7C();
 uVar3 = C11(xo_AH,uVar1);
 if (uVar3 < 0x4e) {
  local_c = 10;
  local_8 = iVar2 - 0xc0;
  iVar2 = iVar2 + 0xc0; }
 else {
  local_c = 8;
  local_8 = iVar2 - 0x80;
  iVar2 = iVar2 + 0x80; }
 F_E3A9C(local_8,iVar2,local_c,0x200,0x11ea,0x40,5);
 if ((0x37 < uVar3) && (uVar3 < 0x6f)) {
  uVar3 = F_E9AB2();
  if ((uVar3 <= local_c * 2 + local_8) || ((uint)(iVar2 + local_c * -2) <= uVar3)) {
   return 0; } }
 return 1;
/* ==== EAECA E9FC:0F0A F_EAECA */
void F_EAECA(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xfc);
 uVar3 = 0xe143;
 uVar2 = 0xaef0;
 iVar1 = F_E9AB2();
 working_distance_mm((u16 *)C22(unaff_SS,(u16 *)((int)register0x00000010 + -0x20)));
 F_FB0CC(uVar2,uVar3);
 fp_to_int();
 F_E3952(iVar1 - 0x18,iVar1 + 0x18,8,0x400,0x13ea,0x40);
 return;
/* ==== EAF52 E9FC:0F92 F_EAF52 */
void near F_EAF52(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x22) {
  uVar1 = 0xe6; }
 else {
  uVar1 = 0xb4; }
 set_sample_clock(0,uVar1);
 set_scan_pattern(0x96);
 iVar2 = F_E9AB2();
 F_E3A9C(iVar2 - 0x100,iVar2 + 0x100,0x18,0x400,0x11ea,0x40,5);
 F_EA736();
 return;
/* ==== EAFDC E9FC:101C F_EAFDC */
undefined1 F_EAFDC(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3));
 F_FB0CC(in_stack_0000ffee,in_stack_0000fff0);
 uVar2 = fp_to_int();
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_7 = F_EAF52(); }
 else if ((uint)uVar2 < 0x28) {
  local_7 = F_EAC92(); }
 else {
  local_7 = F_EADE4(); }
 return local_7;
/* ==== EB04A E9FC:108A afd_fine */
void afd_fine(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_c + -3));
 F_FB0CC(in_stack_0000ffee,in_stack_0000fff0);
 uVar2 = fp_to_int();
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_7 = F_EAF52(); }
 else {
  if ((uint)uVar2 < 0x28) {
   local_7 = F_EAC92(); }
  else {
   local_7 = F_EADE4(); }
  if (local_7 != '\0') {
   F_EAECA(); } }
 if (local_7 == '\0') {
  if (0x41 < C11(xo_AH,uVar1)) {
   F_EAAFE();
   F_EAFDC();
   F_EAECA();
   return; }
  F_EAB5A();
  F_EAF52(); }
 return;
/* ==== EB0DC E9FC:111C afd_AFC_loop */
void near afd_AFC_loop(void)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3));
 F_FB0CC(in_stack_0000ffec,in_stack_0000ffee);
 fp_to_int();
 local_4 = 0;
 do {
  if (4 < local_4) {
   return; }
  uVar1 = F_E9A7C();
  if (C11(xo_AH,uVar1) < 0x42) {
   cVar2 = F_EA80E(); }
  else {
   cVar2 = F_EA8C6(); }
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
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x42) {
  cVar2 = F_EAA92();
  if (cVar2 == '\0') {
   F_EB1E4(); }
  cVar2 = F_EAF52();
  if (cVar2 == '\0') {
   F_EB1E4();
   F_EAF52(); } }
 else {
  cVar2 = F_EA9DA();
  if (cVar2 == '\0') {
   F_EB1E4(); }
  cVar2 = F_EAFDC();
  if (cVar2 == '\0') {
   F_EB1E4();
   F_EAFDC();
   return; } }
 return;
/* ==== EB1D0 E9FC:1210 afd_AFC_then_medium */
void afd_AFC_then_medium(void)
 afd_AFC_loop();
 afd_medium();
 return;
/* ==== EB1E4 E9FC:1224 F_EB1E4 */
void F_EB1E4(void)
 
 uVar1 = F_E9A7C();
 if (0x17 < C11(xo_AH,uVar1)) {
  uVar1 = F_E9A7C();
  if (0x41 < C11(xo_AH_00,uVar1)) {
   move_AFC_offset_into_OL();
   F_EAAFE();
   return; }
  move_AFC_offset_into_OL();
  F_EAB5A(); }
 return;
/* ==== EB22E E9FC:126E afd_full_by_mag */
void afd_full_by_mag(void)
 
 uVar1 = F_E9A7C();
 uVar2 = C11(xo_AH,uVar1);
 uVar6 = 0xe962;
 uVar5 = 0xb25a;
 F_E998A();
 working_distance_mm((u16 *)C22(unaff_SS,local_e + -3));
 F_FB0CC(uVar5,uVar6);
 uVar4 = fp_to_int();
 uVar3 = (uint)uVar4;
 if (uVar2 < 0x42) {
  F_EF7F8();
  return; }
 if ((uVar2 < 0x42) || (0x71 < uVar2)) {
  F_EF622();
  return; }
 if ((uVar3 != 0) && (uVar3 < 0x28)) {
  F_EF2FA();
  return; }
 if ((uVar3 < 0x28) || (0x3c < uVar3)) {
  afd_wide_search();
  return; }
 F_EF4FA();
 return;
/* ==== EB2D8 E9FC:1318 F_EB2D8 (no caller found) */
void near F_EB2D8(char param_1)
 
 working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3));
 F_FB0CC(in_stack_0000fff2,in_stack_0000fff4);
 uVar1 = fp_to_int();
 if (((uint)uVar1 < 0x10) || (param_1 != '\x03')) {
  D_02A1 = param_1;
  return; }
 D_02A1 = 2;
 return;
/* ==== EB32A E9FC:136A F_EB32A */
undefined1 F_EB32A(void)
 return D_02A1;
/* ==== EB33A E9FC:137A F_EB33A (no caller found) */
void F_EB33A(undefined1 param_1)
 kV_run_pending = param_1;
 return;
/* ==== EB34C E9FC:138C F_EB34C */
void F_EB34C(void)
 kV_run_pending = 0;
 return;
/* ==== EB35E E9FC:139E F_EB35E */
undefined1 F_EB35E(void)
 return kV_run_pending;
/* ==== EB36E E9FC:13AE F_EB36E (no caller found) */
void near F_EB36E(void)
 scan_auto_AC();
 F_E3DDE();
 F_E3E04();
 F_E3D7C();
 F_E9A7C();
 F_EF14C();
 afd_AFC_then_medium();
 F_E3E28();
 F_E3E64();
 F_E3E8C();
 send_AFC();
 return;
/* ==== EB3C2 E9FC:1402 afd_secondary */
void afd_secondary(void)
 
 F_E9FCC();
 cVar1 = F_E0084();
 if (cVar1 == '\0') {
  quick_contrast_DC();
  scan_auto_AC();
  afd_wide_search();
  afd_AFC_then_medium();
  auto_contrast_brightness();
  F_E0094(1);
  F_EA6C2(0);
  return; }
 F_E3DDE();
 uVar3 = F_EA13E();
 if (uVar3 < 8) {
  if (uVar3 < 5) {
   if ((((uVar3 < 3) && (iVar6 = F_EA17E(), iVar6 != 1)) && (iVar6 = F_EA1BA(), iVar6 != 1)) &&
    (cVar1 = F_EA6D4(), cVar1 != '\x03')) {
    uVar3 = 3; }
   else {
    uVar3 = 2; } }
  else {
   uVar3 = 1; } }
 else {
  uVar3 = 0; }
 iVar6 = -0x1ebd;
 F_EA6C2((char)uVar3);
 F_EA232();
 cVar5 = SCARRY2((int)(auStackY_98 + 0x80),4);
 cVar1 = (int)(auStackY_98 + 0x84) < 0;
 F_FB0CC(iVar6,uVar3);
 F_FAC8E(-0x6666,0x3e99,iVar6,uVar3);
 if (cVar5 == cVar1) {
  F_EA6C2(0); }
 cVar1 = contrast_usable();
 if (cVar1 == '\0') {
  quick_contrast_DC(); }
 uVar3 = F_EA318();
 uVar4 = F_EA274();
 if (uVar4 < uVar3) {
  F_EA6C2(0); }
 iVar6 = F_EA1F6();
 if (iVar6 != 0) {
  F_EA6C2(0); }
 uVar3 = F_EA49A();
 if (uVar3 < 6) {
  if (uVar3 == 0xffff) {
   uVar2 = 0xff;
   goto LAB_e000_b4ed; } }
 else {
  uVar2 = 0;
LAB_e000_b4ed:
  F_EA6C2(uVar2); }
 scan_auto_AC();
 cVar5 = F_EA6D4();
 if (cVar5 == '\0') {
LAB_e000_b533:
  afd_full_by_mag(); }
 else {
  cVar5 = F_EA6D4();
  if (cVar5 != '\x01') {
   cVar5 = F_EA6D4();
   if (cVar5 == '\x02') {
    afd_medium();
    goto LAB_e000_b53a; }
   cVar5 = F_EA6D4();
   if (cVar5 == '\x03') {
    afd_fine();
    goto LAB_e000_b53a; }
   cVar5 = F_EA6D4();
   if (cVar5 != -1) goto LAB_e000_b533;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_e000_b53a:
 send_AFC();
 if (cVar1 == '\0') {
  auto_contrast_brightness(); }
 F_EA0AE();
 F_EA0F6();
 F_EA11A();
 F_EA0D2();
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
/* ==== EB8EA EB8E:000A F_EB8EA */
void F_EB8EA(uint param_1,undefined2 param_2)
 D_02A4 = param_1;
 F_F7E0E(param_1);
 F_EA6C2(0);
 return;
/* ==== EB912 EB8E:0032 F_EB912 */
void F_EB912(undefined2 param_1)
 D_02A6 = param_1;
 return;
/* ==== EB924 EB8E:0044 F_EB924 */
void F_EB924(undefined2 param_1)
 D_02A8 = param_1;
 return;
/* ==== EB936 EB8E:0056 F_EB936 */
void F_EB936(undefined2 param_1)
 D_02AA = param_1;
 return;
/* ==== EB948 EB8E:0068 F_EB948 */
void F_EB948(undefined2 param_1)
 D_02AC = param_1;
 return;
/* ==== EB95A EB8E:007A F_EB95A */
void F_EB95A(undefined2 param_1)
 D_02AE = param_1;
 return;
/* ==== EB96C EB8E:008C F_EB96C */
void F_EB96C(undefined2 param_1)
 D_02B0 = param_1;
 return;
/* ==== EB97E EB8E:009E F_EB97E */
void F_EB97E(undefined2 param_1)
 D_02B2 = param_1;
 return;
/* ==== EB990 EB8E:00B0 F_EB990 */
void F_EB990(undefined2 param_1,undefined2 param_2)
 D_02B4 = param_2;
 CL = param_2;
 return;
/* ==== EB9AE EB8E:00CE F_EB9AE */
void F_EB9AE(int param_1,undefined2 param_2)
 if (param_1 == 0x900) {
  D_02B6 = param_2; }
 else {
  D_02B8 = param_2; }
 F_EA6C2(0);
 return;
/* ==== EB9D6 EB8E:00F6 F_EB9D6 */
void F_EB9D6(undefined2 param_1,undefined2 param_2)
 D_02BA = param_2;
 return;
/* ==== EB9E8 EB8E:0108 F_EB9E8 */
void F_EB9E8(undefined2 param_1,undefined2 param_2)
 D_02BC = param_2;
 return;
/* ==== EB9FA EB8E:011A F_EB9FA */
void F_EB9FA(uint param_1,undefined2 param_2)
 D_02BE = param_1;
 F_F6D22(param_1);
 return;
/* ==== EBA1A EB8E:013A F_EBA1A */
void F_EBA1A(uint param_1,undefined2 param_2)
 D_02C0 = param_1;
 F_F7D05(param_1);
 return;
/* ==== EBA3A EB8E:015A F_EBA3A */
void F_EBA3A(undefined2 param_1)
 D_02C2 = param_1;
 return;
/* ==== EBA4C EB8E:016C F_EBA4C */
void F_EBA4C(undefined2 param_1)
 D_02C4 = param_1;
 return;
/* ==== EBA5E EB8E:017E F_EBA5E */
void F_EBA5E(undefined2 param_1,undefined2 param_2)
 D_02C6 = param_2;
 return;
/* ==== EBA70 EB8E:0190 F_EBA70 */
void F_EBA70(undefined2 param_1)
 D_02C8 = param_1;
 return;
/* ==== EBA82 EB8E:01A2 F_EBA82 */
void F_EBA82(undefined2 param_1)
 D_02CA = param_1;
 return;
/* ==== EBA94 EB8E:01B4 F_EBA94 */
undefined2 F_EBA94(void)
 return 0x40;
/* ==== EBAA0 EB8E:01C0 F_EBAA0 */
void F_EBAA0(int param_1,uint param_2)
 D_02CC = param_2;
 F_F7758(param_1,param_2);
 return;
/* ==== EBAC0 EB8E:01E0 F_EBAC0 */
void F_EBAC0(undefined2 param_1,undefined2 param_2)
 D_02CE = param_2;
 return;
/* ==== EBAD2 EB8E:01F2 F_EBAD2 */
void F_EBAD2(undefined2 param_1,undefined2 param_2)
 D_02D0 = param_2;
 return;
/* ==== EBAE4 EB8E:0204 F_EBAE4 */
void F_EBAE4(undefined2 param_1,undefined2 param_2)
 D_02D2 = param_2;
 return;
/* ==== EBAF6 EB8E:0216 F_EBAF6 */
void F_EBAF6(undefined2 param_1,undefined2 param_2)
 D_02D4 = param_2;
 return;
/* ==== EBB08 EB8E:0228 F_EBB08 */
void F_EBB08(int param_1,undefined2 param_2)
 if (param_1 == 0x1900) {
  D_02D6 = param_2;
  return; }
 D_02D8 = param_2;
 return;
/* ==== EBB28 EB8E:0248 F_EBB28 */
void F_EBB28(int param_1,undefined2 param_2)
 if (param_1 == 0x1a00) {
  D_02DA = param_2;
  return; }
 D_02DC = param_2;
 return;
/* ==== EBB48 EB8E:0268 F_EBB48 */
void F_EBB48(uint param_1)
 D_02E2 = param_1 & 0xf0;
 D_02E4 = param_1 & 0xf;
 F_E5480();
 return;
/* ==== EBB6C EB8E:028C F_EBB6C */
void F_EBB6C(uint param_1,undefined2 param_2)
 
 if (param_1 < 0x1c04) {
  ((u16 *)&D_46D0)[param_1 & 0xff] = param_2;
  return; }
 if ((0x1c03 < param_1) && (param_1 < 0x1c0c)) {
  *(u16 *)(((param_1 & 0xff) - 4) * 2 + 0x46d8) = param_2;
  return; }
 if ((0x1c0b < param_1) && (param_1 < 0x1c16)) {
  iVar1 = (param_1 & 0xff) - 0xc;
  *(u16 *)(iVar1 * 2 + 0x46e8) = param_2;
  *(u16 *)(iVar1 * 2 + 0x46fc) = param_2; }
 return;
/* ==== EBBFA EB8E:031A F_EBBFA */
void F_EBBFA(uint param_1)
 D_02EA = param_1 & 0xff;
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
  F_ED9F6(in_stack_0000ffce,in_stack_0000ffd0);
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
  F_E456E(in_stack_0000ffce,in_stack_0000ffd0,in_stack_0000ffd2,in_stack_0000ffd4);
  F_E5480();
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
   F_EE13C();
   F_F438A();
   F_F4378();
   F_EE0BC(0x5a,0xf437,100); }
  else {
   if (param_2 != 0) {
    return; }
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x15,2); } }
  D_02DE = param_2 + 0x1500;
  break;
 case 0xebdeb:
  if (param_2 == 1) {
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x16,4); }
   F_EE13C();
   F_F438A();
   F_F4378();
   F_EE0BC(0x21a,0xf437,100); }
  else {
   if (param_2 != 0) {
    return; }
   local_3 = -1;
   while (local_3 != '\0') {
    local_3 = send_2_words(0x16,2); } }
  D_02DE = param_2 + 0x1600; }
 return;
/* ==== EBE6A EB8E:058A F_EBE6A */
void F_EBE6A(int param_1)
 
 D_02E0 = param_1;
 if (0xb < param_1 + 0xe100U) {
  return; }
          /* WARNING: Switch is manually overridden */
 switch((undefined4)*(u16 *)((param_1 + 0xe100U) * 2 + 0x5ae)) {
 case 0xebea6:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  F_F6E9C(in_stack_0000ffd0,in_stack_0000ffd2);
  break;
 case 0xebec4:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  F_EDA34(in_stack_0000ffd0,in_stack_0000ffd2,(char)in_stack_0000ffd4,(char)in_stack_0000ffd6);
  break;
 case 0xebedc:
  piVar5 = aiStackY_132 + 0x81;
  piVar4 = &param_1;
  COPYWORDS(0x14);
  set_stig_default(in_stack_0000ffd0,in_stack_0000ffd2,in_stack_0000ffd4,in_stack_0000ffd6);
  break;
 case 0xebef4:
  F_EA6C2(0);
 case 0xebefe:
  return; }
 return;
/* ==== EBF04 EB8E:0624 F_EBF04 */
void F_EBF04(uint param_1,undefined2 param_2)
 D_02EC = param_1;
 F_F7E0E(param_1);
 F_EA6C2(0);
 return;
/* ==== EBF2C EB8E:064C F_EBF2C */
void F_EBF2C(undefined2 param_1)
 D_02EE = param_1;
 return;
/* ==== EBF3E EB8E:065E F_EBF3E */
void F_EBF3E(undefined2 param_1)
 D_02F0 = param_1;
 return;
/* ==== EBF50 EB8E:0670 F_EBF50 */
void F_EBF50(undefined2 param_1)
 D_02F2 = param_1;
 return;
/* ==== EBF62 EB8E:0682 F_EBF62 */
void F_EBF62(undefined2 param_1)
 D_02F4 = param_1;
 return;
/* ==== EBF74 EB8E:0694 F_EBF74 */
void F_EBF74(undefined2 param_1)
 D_02F6 = param_1;
 return;
/* ==== EBF86 EB8E:06A6 F_EBF86 */
void F_EBF86(undefined2 param_1)
 D_02F8 = param_1;
 return;
/* ==== EBF98 EB8E:06B8 F_EBF98 */
void F_EBF98(undefined2 param_1)
 D_02FA = param_1;
 return;
/* ==== EBFAA EB8E:06CA F_EBFAA */
void F_EBFAA(undefined2 param_1,undefined2 param_2)
 D_02FC = param_2;
 return;
/* ==== EBFBC EB8E:06DC F_EBFBC */
void F_EBFBC(int param_1,undefined2 param_2)
 if (param_1 == 0x2900) {
  D_02FE = param_2;
  return; }
 D_0300 = param_2;
 return;
/* ==== EBFDC EB8E:06FC F_EBFDC */
void F_EBFDC(undefined2 param_1,undefined2 param_2)
 D_0302 = param_2;
 return;
/* ==== EBFEE EB8E:070E F_EBFEE */
void F_EBFEE(undefined2 param_1,undefined2 param_2)
 D_0304 = param_2;
 return;
/* ==== EC000 EB8E:0720 F_EC000 */
void F_EC000(uint param_1,undefined2 param_2)
 D_0306 = param_1;
 F_F6D22(param_1);
 return;
/* ==== EC020 EB8E:0740 F_EC020 */
void F_EC020(uint param_1,undefined2 param_2)
 D_0308 = param_1;
 F_F7D05(param_1);
 return;
/* ==== EC040 EB8E:0760 F_EC040 */
void F_EC040(undefined2 param_1)
 D_030A = param_1;
 return;
/* ==== EC052 EB8E:0772 F_EC052 */
void F_EC052(undefined2 param_1)
 D_030C = param_1;
 return;
/* ==== EC064 EB8E:0784 F_EC064 */
void F_EC064(undefined2 param_1,undefined2 param_2)
 D_030E = param_2;
 return;
/* ==== EC076 EB8E:0796 F_EC076 */
void F_EC076(undefined2 param_1)
 D_0310 = param_1;
 return;
/* ==== EC088 EB8E:07A8 F_EC088 */
void F_EC088(undefined2 param_1)
 D_0312 = param_1;
 return;
/* ==== EC09A EB8E:07BA F_EC09A */
undefined2 F_EC09A(void)
 return 0x40;
/* ==== EC0A6 EB8E:07C6 F_EC0A6 */
void F_EC0A6(int param_1,uint param_2)
 D_0314 = param_2;
 F_F7758(param_1,param_2);
 return;
/* ==== EC0C6 EB8E:07E6 F_EC0C6 */
void F_EC0C6(undefined2 param_1,undefined2 param_2)
 D_0316 = param_2;
 return;
/* ==== EC0D8 EB8E:07F8 F_EC0D8 */
void F_EC0D8(undefined2 param_1,undefined2 param_2)
 D_0318 = param_2;
 return;
/* ==== EC0EA EB8E:080A F_EC0EA */
void F_EC0EA(undefined2 param_1,undefined2 param_2)
 D_031A = param_2;
 return;
/* ==== EC0FC EB8E:081C F_EC0FC */
void F_EC0FC(undefined2 param_1,undefined2 param_2)
 D_031C = param_2;
 return;
/* ==== EC10E EB8E:082E F_EC10E */
undefined2 F_EC10E(void)
 return 0x40;
/* ==== EC11A EB8E:083A F_EC11A */
undefined2 F_EC11A(void)
 return 0x40;
/* ==== EC126 EB8E:0846 F_EC126 */
undefined2 F_EC126(void)
 return 0x40;
/* ==== EC132 EB8E:0852 F_EC132 */
undefined2 F_EC132(void)
 return 0x40;
/* ==== EC13E EB8E:085E F_EC13E */
undefined2 F_EC13E(void)
 return 0x40;
/* ==== EC14A EB8E:086A F_EC14A */
void F_EC14A(uint param_1)
 D_031E = param_1 & 0xf;
 return;
/* ==== EC160 EB8E:0880 F_EC160 */
undefined2 F_EC160(void)
 return 0x40;
/* ==== EC16C EB8E:088C F_EC16C */
void F_EC16C(undefined2 param_1)
 st_40_HT = param_1;
 F_EA6C2(0);
 return;
/* ==== EC188 EB8E:08A8 F_EC188 */
void F_EC188(uint param_1)
 st_41 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_4101_auto_gun();
  st_41 = 0x4102; }
 return;
/* ==== EC1B0 EB8E:08D0 F_EC1B0 */
void F_EC1B0(undefined2 param_1)
 D_0324 = param_1;
 return;
/* ==== EC1C2 EB8E:08E2 F_EC1C2 */
void F_EC1C2(undefined2 param_1)
 D_0326 = param_1;
 return;
/* ==== EC1D4 EB8E:08F4 F_EC1D4 */
void F_EC1D4(undefined2 param_1)
 st_44_vacuum_mode = param_1;
 F_EA6C2(0);
 return;
/* ==== EC1F0 EB8E:0910 F_EC1F0 */
void F_EC1F0(undefined2 param_1)
 D_032A = param_1;
 return;
/* ==== EC202 EB8E:0922 F_EC202 */
void F_EC202(undefined2 param_1)
 D_032C = param_1;
 return;
/* ==== EC214 EB8E:0934 F_EC214 */
void F_EC214(undefined2 param_1)
 st_47_kV_change = param_1;
 return;
/* ==== EC226 EB8E:0946 F_EC226 */
void F_EC226(undefined2 param_1)
 D_0330 = param_1;
 F_EA6C2(0);
 return;
/* ==== EC242 EB8E:0962 F_EC242 */
void F_EC242(undefined2 param_1)
 D_0332 = param_1;
 return;
/* ==== EC254 EB8E:0974 F_EC254 */
void F_EC254(uint param_1)
 F_F6B31((char)param_1);
 D_0334 = param_1 & 0xff;
 return;
/* ==== EC272 EB8E:0992 F_EC272 */
void F_EC272(uint param_1)
 D_0336 = param_1;
 if ((byte)param_1 < 6) {
  F_F698E((byte)param_1); }
 if ((param_1 & 0xf0) == 0x80) {
  F_F698E((byte)param_1 & 0xf); }
 if ((byte)param_1 == 0x80) {
  F_EE15F(0x44,0xe05b);
  return; }
 F_EE19B();
 return;
/* ==== EC2CA EB8E:09EA F_EC2CA */
void F_EC2CA(undefined2 param_1)
 D_0338 = param_1;
 return;
/* ==== EC2DC EB8E:09FC F_EC2DC */
void F_EC2DC(undefined2 param_1)
 D_033A = param_1;
 return;
/* ==== EC2EE EB8E:0A0E F_EC2EE */
void F_EC2EE(undefined2 param_1)
 D_033C = param_1;
 return;
/* ==== EC300 EB8E:0A20 F_EC300 */
void F_EC300(uint param_1)
 st_4F_signal = param_1 & 0x1f;
 F_F6713((byte)param_1 & 0x1f);
 F_E5480();
 F_EA6C2(0);
 return;
/* ==== EC330 EB8E:0A50 F_EC330 */
void F_EC330(uint param_1)
 D_0340 = param_1 & 0xf;
 F_F6402((byte)param_1 & 0xf);
 F_E5480();
 return;
/* ==== EC358 EB8E:0A78 F_EC358 */
void F_EC358(uint param_1)
 D_0342 = param_1 & 0xf;
 F_F6371((byte)param_1);
 return;
/* ==== EC378 EB8E:0A98 F_EC378 */
void F_EC378(uint param_1)
 D_0344 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5201_acb(); }
 return;
/* ==== EC39A EB8E:0ABA F_EC39A */
void F_EC39A(uint param_1)
 D_0346 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5301_afd();
  D_0346 = 0; }
 return;
/* ==== EC3C2 EB8E:0AE2 F_EC3C2 */
void F_EC3C2(uint param_1)
 D_0348 = param_1;
 if ((param_1 & 0xf) == 1) {
  cmd_5401_asd(); }
 return;
/* ==== EC3E4 EB8E:0B04 F_EC3E4 */
void F_EC3E4(undefined2 param_1)
 st_55_options = param_1;
 return;
/* ==== EC3F6 EB8E:0B16 F_EC3F6 */
void F_EC3F6(undefined2 param_1)
 D_034C = param_1;
 return;
/* ==== EC408 EB8E:0B28 F_EC408 */
void F_EC408(uint param_1)
 D_034E = param_1 & 0xf;
 return;
/* ==== EC41E EB8E:0B3E F_EC41E */
void F_EC41E(undefined2 param_1)
 D_0350 = param_1;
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
  F_F2ED0(); }
 return;
/* ==== EC4B6 EB8E:0BD6 F_EC4B6 */
void F_EC4B6(undefined2 param_1)
 D_0354 = param_1;
 return;
/* ==== EC4C8 EB8E:0BE8 F_EC4C8 */
undefined2 F_EC4C8(void)
 return 0x40;
/* ==== EC4D4 EB8E:0BF4 F_EC4D4 */
void F_EC4D4(uint param_1)
 st_5C_polarity = param_1;
 F_F62F4((byte)param_1 & 0x1f);
 F_E5480();
 return;
/* ==== EC4F8 EB8E:0C18 F_EC4F8 */
undefined2 F_EC4F8(void)
 return 0x40;
/* ==== EC504 EB8E:0C24 F_EC504 */
void F_EC504(uint param_1)
 D_0358 = param_1 & 3;
 cmd_5E_chain();
 return;
/* ==== EC51E EB8E:0C3E F_EC51E */
undefined2 F_EC51E(void)
 return 0x40;
/* ==== EC52A EB8E:0C4A F_EC52A */
void F_EC52A(undefined2 param_1)
 D_035A = param_1;
 return;
/* ==== EC53C EB8E:0C5C F_EC53C */
void F_EC53C(undefined2 param_1)
 D_035C = param_1;
 return;
/* ==== EC54E EB8E:0C6E F_EC54E */
void F_EC54E(undefined2 param_1)
 D_035E = param_1;
 return;
/* ==== EC560 EB8E:0C80 F_EC560 */
void F_EC560(undefined2 param_1)
 D_0360 = param_1;
 return;
/* ==== EC572 EB8E:0C92 F_EC572 */
void F_EC572(undefined2 param_1)
 D_0362 = param_1;
 return;
/* ==== EC584 EB8E:0CA4 F_EC584 */
void F_EC584(undefined2 param_1)
 D_0364 = param_1;
 return;
/* ==== EC596 EB8E:0CB6 F_EC596 */
void F_EC596(undefined2 param_1)
 D_0366 = param_1;
 return;
/* ==== EC5A8 EB8E:0CC8 F_EC5A8 */
void F_EC5A8(undefined2 param_1)
 D_0368 = param_1;
 return;
/* ==== EC5BA EB8E:0CDA F_EC5BA */
void F_EC5BA(undefined2 param_1)
 D_036A = param_1;
 return;
/* ==== EC5CC EB8E:0CEC F_EC5CC */
void F_EC5CC(undefined2 param_1)
 D_036C = param_1;
 return;
/* ==== EC5DE EB8E:0CFE F_EC5DE */
void F_EC5DE(undefined2 param_1)
 D_036E = param_1;
 return;
/* ==== EC5F0 EB8E:0D10 F_EC5F0 */
void F_EC5F0(undefined2 param_1)
 D_0370 = param_1;
 return;
/* ==== EC602 EB8E:0D22 F_EC602 */
void F_EC602(undefined2 param_1)
 D_0372 = param_1;
 return;
/* ==== EC614 EB8E:0D34 F_EC614 */
void F_EC614(undefined2 param_1)
 D_0374 = param_1;
 return;
/* ==== EC626 EB8E:0D46 F_EC626 */
void F_EC626(undefined2 param_1)
 
 D_0376 = param_1;
 puVar5 = auStackY_132 + 0x81;
 puVar4 = &param_1;
 COPYWORDS(0x14);
 cmd_6E_debug_dump(in_stack_0000ffd0,in_stack_0000ffd2);
 return;
/* ==== EC656 EB8E:0D76 cmd_6F_version */
void cmd_6F_version(undefined2 param_1)
 
 D_0378 = param_1;
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x21,2,0x99,0x16); }
 return;
/* ==== EC694 EB8E:0DB4 F_EC694 */
undefined2 F_EC694(void)
 return 0x40;
/* ==== EC6A0 EB8E:0DC0 F_EC6A0 */
undefined2 F_EC6A0(void)
 return 0x40;
/* ==== EC6AC EB8E:0DCC F_EC6AC */
void F_EC6AC(char param_1,uint param_2)
 if (param_1 == '\0') {
  D_03C6 = param_2 & 0xff;
  return; }
 if (param_1 == '\x04') {
  D_03C8 = param_2; }
 return;
/* ==== EC6E4 EB8E:0E04 F_EC6E4 */
undefined2 F_EC6E4(void)
 return 0x40;
/* ==== EC6F0 EB8E:0E10 F_EC6F0 */
undefined2 F_EC6F0(void)
 return 0x40;
/* ==== EC6FC EB8E:0E1C F_EC6FC */
undefined2 F_EC6FC(void)
 return 0x40;
/* ==== EC708 EB8E:0E28 F_EC708 */
undefined2 F_EC708(void)
 return 0x40;
/* ==== EC714 EB8E:0E34 F_EC714 */
undefined2 F_EC714(void)
 return 0x40;
/* ==== EC720 EB8E:0E40 F_EC720 */
void F_EC720(uint param_1)
 st_78_zsensor_type = param_1 & 0xf;
 return;
/* ==== EC736 EB8E:0E56 F_EC736 */
undefined2 F_EC736(void)
 return 0x40;
/* ==== EC742 EB8E:0E62 F_EC742 */
undefined2 F_EC742(void)
 return 0x40;
/* ==== EC74E EB8E:0E6E F_EC74E */
undefined2 F_EC74E(void)
 return 0x40;
/* ==== EC75A EB8E:0E7A F_EC75A */
undefined2 F_EC75A(void)
 return 0x40;
/* ==== EC766 EB8E:0E86 F_EC766 */
undefined2 F_EC766(void)
 return 0x40;
/* ==== EC772 EB8E:0E92 F_EC772 */
undefined2 F_EC772(void)
 return 0x40;
/* ==== EC77E EB8E:0E9E F_EC77E */
undefined2 F_EC77E(void)
 return 0x40;
/* ==== EC78A EB8E:0EAA F_EC78A */
void F_EC78A(undefined2 param_1)
 D_037A = param_1;
 kV_index = (u8)param_1;
 F_EA6C2(0);
 F_F902D();
 F_F53DC();
 F_F8D18();
 F_F868A();
 F_F8148();
 F_E0FAE();
 return;
/* ==== EC7D0 EB8E:0EF0 F_EC7D0 */
void F_EC7D0(undefined2 param_1)
 D_037C = param_1;
 return;
/* ==== EC7E2 EB8E:0F02 F_EC7E2 */
void F_EC7E2(undefined2 param_1)
 D_037E = param_1;
 return;
/* ==== EC7F4 EB8E:0F14 F_EC7F4 */
void F_EC7F4(undefined2 param_1)
 D_0380 = param_1;
 return;
/* ==== EC806 EB8E:0F26 F_EC806 */
void F_EC806(undefined2 param_1)
 D_0382 = param_1;
 return;
/* ==== EC818 EB8E:0F38 F_EC818 */
void F_EC818(undefined2 param_1)
 D_0384 = param_1;
 return;
/* ==== EC82A EB8E:0F4A F_EC82A */
void F_EC82A(undefined2 param_1)
 D_0386 = param_1;
 return;
/* ==== EC83C EB8E:0F5C F_EC83C */
void F_EC83C(undefined2 param_1)
 D_0388 = param_1;
 return;
/* ==== EC84E EB8E:0F6E F_EC84E */
void F_EC84E(undefined2 param_1,undefined2 param_2)
 D_038A = param_2;
 CL = param_2;
 return;
/* ==== EC86C EB8E:0F8C F_EC86C */
void F_EC86C(int param_1,undefined2 param_2)
 if (param_1 == -0x7700) {
  D_038C = param_2;
  OL = param_2;
  F_F902D();
  F_F53DC();
  F_F8D18();
  F_F868A();
  F_F8148();
  return; }
 D_038E = param_2;
 return;
/* ==== EC8B0 EB8E:0FD0 F_EC8B0 */
void F_EC8B0(undefined2 param_1,undefined2 param_2)
 D_0390 = param_2;
 return;
/* ==== EC8C2 EB8E:0FE2 F_EC8C2 */
void F_EC8C2(undefined2 param_1,undefined2 param_2)
 D_0392 = param_2;
 return;
/* ==== EC8D4 EB8E:0FF4 F_EC8D4 */
void F_EC8D4(uint param_1,undefined2 param_2)
 D_0394 = param_1;
 F_F6D22(param_1);
 return;
/* ==== EC8F4 EB8E:1014 F_EC8F4 */
void F_EC8F4(undefined2 param_1)
 D_0396 = param_1;
 return;
/* ==== EC906 EB8E:1026 F_EC906 */
void F_EC906(undefined2 param_1)
 D_0398 = param_1;
 return;
/* ==== EC918 EB8E:1038 F_EC918 */
void F_EC918(undefined2 param_1)
 D_039A = param_1;
 return;
/* ==== EC92A EB8E:104A F_EC92A */
void F_EC92A(undefined2 param_1,undefined2 param_2)
 D_039C = param_2;
 return;
/* ==== EC93C EB8E:105C F_EC93C */
void F_EC93C(undefined2 param_1)
 D_039E = param_1;
 return;
/* ==== EC94E EB8E:106E F_EC94E */
void F_EC94E(undefined2 param_1)
 D_03A0 = param_1;
 return;
/* ==== EC960 EB8E:1080 F_EC960 */
undefined2 F_EC960(void)
 return 0x40;
/* ==== EC96C EB8E:108C F_EC96C */
void F_EC96C(int param_1,uint param_2)
 D_03A2 = param_2;
 F_F7758(param_1,param_2);
 return;
/* ==== EC98C EB8E:10AC F_EC98C */
void F_EC98C(undefined2 param_1,undefined2 param_2)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x10d1)) {
  case 0xec9df:
   D_03A6 = param_2;
   return;
  case 0xec9ea:
   D_03A8 = param_2;
   return;
  case 0xec9f5:
   D_03AA = param_2;
   return;
  case 0xeca00:
   D_03AC = param_2;
   return; } }
 D_03A4 = param_2;
 return;
/* ==== ECA16 EB8E:1136 F_ECA16 */
void F_ECA16(undefined2 param_1,undefined2 param_2)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x115b)) {
  case 0xeca69:
   D_03B0 = param_2;
   return;
  case 0xeca74:
   D_03B2 = param_2;
   return;
  case 0xeca7f:
   D_03B4 = param_2;
   return;
  case 0xeca8a:
   D_03B6 = param_2;
   return; } }
 D_03AE = param_2;
 return;
/* ==== ECAA0 EB8E:11C0 F_ECAA0 */
void F_ECAA0(undefined2 param_1,int param_2)
 
 D_03B8 = param_2;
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
   D_03C4 = 0;
   return;
  case 0xecaf8:
   D_03C4 = 1;
   return;
  case 0xecb02:
   D_03C4 = 2;
   return;
  case 0xecb0c:
   D_03C4 = 3;
   return;
  case 0xecb16:
   D_03C4 = 4;
   return;
  case 0xecb20:
   D_03C4 = 5;
   return;
  case 0xecb2a:
   D_03C4 = 6;
   return;
  case 0xecb34:
   D_03C4 = 7;
   return;
  case 0xecb3e:
   D_03C4 = 8;
   return;
  case 0xecb48:
   D_03C4 = 9; } }
 return;
/* ==== ECB52 EB8E:1272 F_ECB52 */
void F_ECB52(undefined2 param_1,undefined2 param_2)
 D_03BA = param_2;
 return;
/* ==== ECB64 EB8E:1284 F_ECB64 */
void F_ECB64(int param_1,undefined2 param_2)
 if (param_1 == 0x1900) {
  D_03BC = param_2;
  return; }
 D_03BE = param_2;
 return;
/* ==== ECB84 EB8E:12A4 F_ECB84 */
void F_ECB84(int param_1,undefined2 param_2)
 if (param_1 == 0x1a00) {
  D_03C0 = param_2;
  return; }
 D_03C2 = param_2;
 return;
/* ==== ECBA4 EB8E:12C4 F_ECBA4 */
undefined2 F_ECBA4(void)
 return 0x40;
/* ==== ECBB0 EB8E:12D0 F_ECBB0 */
undefined2 F_ECBB0(void)
 return 0x40;
/* ==== ECBBC EB8E:12DC F_ECBBC */
undefined2 F_ECBBC(void)
 return 0x40;
/* ==== ECBC8 EB8E:12E8 F_ECBC8 */
undefined2 F_ECBC8(void)
 return 0x40;
/* ==== ECBD4 EB8E:12F4 F_ECBD4 */
undefined2 F_ECBD4(void)
 return 0x40;
/* ==== ECBE0 EB8E:1300 F_ECBE0 */
undefined2 F_ECBE0(void)
 return st_55_options;
/* ==== ECBF0 EB8E:1310 F_ECBF0 */
uint F_ECBF0(void)
 return D_02A4 & 0xff;
/* ==== ECC02 EB8E:1322 F_ECC02 */
uint F_ECC02(void)
 return D_02A6 & 0xff;
/* ==== ECC14 EB8E:1334 F_ECC14 */
uint F_ECC14(void)
 return D_02A8 & 0xff;
/* ==== ECC26 EB8E:1346 F_ECC26 */
uint F_ECC26(void)
 return D_02AA & 0xff;
/* ==== ECC38 EB8E:1358 F_ECC38 */
uint F_ECC38(void)
 return D_02AC & 0xff;
/* ==== ECC4A EB8E:136A F_ECC4A */
uint F_ECC4A(void)
 return D_02AE & 0xff;
/* ==== ECC5C EB8E:137C F_ECC5C */
uint F_ECC5C(void)
 return D_02B0 & 0xff;
/* ==== ECC6E EB8E:138E F_ECC6E */
uint F_ECC6E(void)
 return D_02B2 & 0xff;
/* ==== ECC80 EB8E:13A0 F_ECC80 */
undefined2 F_ECC80(void)
 return D_02B4;
/* ==== ECC90 EB8E:13B0 F_ECC90 */
undefined2 F_ECC90(void)
 return D_02B6;
/* ==== ECCA0 EB8E:13C0 F_ECCA0 */
undefined2 F_ECCA0(void)
 return D_02BA;
/* ==== ECCB0 EB8E:13D0 F_ECCB0 */
undefined2 F_ECCB0(void)
 return D_02BC;
/* ==== ECCC0 EB8E:13E0 F_ECCC0 */
uint F_ECCC0(void)
 return D_02BE & 0xff;
/* ==== ECCD2 EB8E:13F2 F_ECCD2 */
uint F_ECCD2(void)
 return D_02C0 & 0xff;
/* ==== ECCE4 EB8E:1404 F_ECCE4 */
uint F_ECCE4(void)
 return D_02C2 & 0xff;
/* ==== ECCF6 EB8E:1416 F_ECCF6 */
uint F_ECCF6(void)
 return D_02C4 & 0xff;
/* ==== ECD08 EB8E:1428 F_ECD08 */
undefined2 F_ECD08(void)
 return D_02C6;
/* ==== ECD18 EB8E:1438 F_ECD18 */
uint F_ECD18(void)
 return D_02C8 & 0xff;
/* ==== ECD2A EB8E:144A F_ECD2A */
uint F_ECD2A(void)
 return D_02CA & 0xff;
/* ==== ECD3C EB8E:145C F_ECD3C */
undefined2 F_ECD3C(void)
 return 0;
/* ==== ECD4A EB8E:146A F_ECD4A */
undefined2 F_ECD4A(void)
 return D_02CC;
/* ==== ECD5A EB8E:147A F_ECD5A */
undefined2 F_ECD5A(void)
 return D_02CE;
/* ==== ECD6A EB8E:148A F_ECD6A */
undefined2 F_ECD6A(void)
 return D_02D0;
/* ==== ECD7A EB8E:149A F_ECD7A */
undefined2 F_ECD7A(void)
 return D_02D2;
/* ==== ECD8A EB8E:14AA F_ECD8A */
undefined2 F_ECD8A(void)
 return D_02D4;
/* ==== ECD9A EB8E:14BA F_ECD9A */
undefined2 F_ECD9A(void)
 return D_02D6;
/* ==== ECDAA EB8E:14CA F_ECDAA */
undefined2 F_ECDAA(void)
 return D_02DA;
/* ==== ECDBA EB8E:14DA F_ECDBA */
uint F_ECDBA(void)
 return D_02E2 + D_02E4 & 0xff;
/* ==== ECDD0 EB8E:14F0 F_ECDD0 */
undefined2 F_ECDD0(void)
 return 0;
/* ==== ECDDE EB8E:14FE F_ECDDE */
void F_ECDDE(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&D_46D0;
 COPYWORDS(0x16);
 return;
/* ==== ECE00 EB8E:1520 F_ECE00 */
undefined2 F_ECE00(void)
 return D_02EA;
/* ==== ECE10 EB8E:1530 F_ECE10 */
undefined2 F_ECE10(void)
 return D_02DE;
/* ==== ECE20 EB8E:1540 F_ECE20 */
undefined2 F_ECE20(void)
 return D_02E0;
/* ==== ECE30 EB8E:1550 F_ECE30 */
undefined2 F_ECE30(void)
 return D_031E;
/* ==== ECE40 EB8E:1560 F_ECE40 */
uint F_ECE40(void)
 return st_40_HT & 0xf;
/* ==== ECE52 EB8E:1572 F_ECE52 */
uint F_ECE52(void)
 return st_41 & 0xff;
/* ==== ECE64 EB8E:1584 F_ECE64 */
uint F_ECE64(void)
 return D_0324 & 0xff;
/* ==== ECE76 EB8E:1596 F_ECE76 */
uint F_ECE76(void)
 return D_0326 & 0xff;
/* ==== ECE88 EB8E:15A8 F_ECE88 */
uint F_ECE88(void)
 return st_44_vacuum_mode & 0xf;
/* ==== ECE9A EB8E:15BA F_ECE9A */
uint F_ECE9A(void)
 return D_032A & 0xff;
/* ==== ECEAC EB8E:15CC F_ECEAC */
uint F_ECEAC(void)
 return D_032C & 0xff;
/* ==== ECEBE EB8E:15DE F_ECEBE */
uint F_ECEBE(void)
 return st_47_kV_change & 0xf;
/* ==== ECED0 EB8E:15F0 F_ECED0 */
uint F_ECED0(void)
 return D_0330 & 0xff;
/* ==== ECEE2 EB8E:1602 F_ECEE2 */
uint F_ECEE2(void)
 return D_0332 & 0xff;
/* ==== ECEF4 EB8E:1614 F_ECEF4 */
uint F_ECEF4(void)
 return D_0334 & 0xf;
/* ==== ECF06 EB8E:1626 F_ECF06 */
uint F_ECF06(void)
 return D_0336 & 0xff;
/* ==== ECF18 EB8E:1638 F_ECF18 */
uint F_ECF18(void)
 return D_0338 & 0xff;
/* ==== ECF2A EB8E:164A F_ECF2A */
uint F_ECF2A(void)
 return D_033A & 0xff;
/* ==== ECF3C EB8E:165C F_ECF3C */
uint F_ECF3C(void)
 return D_033C & 0xf;
/* ==== ECF4E EB8E:166E F_ECF4E */
uint F_ECF4E(void)
 return st_4F_signal & 0x1f;
/* ==== ECF60 EB8E:1680 F_ECF60 */
uint F_ECF60(void)
 return D_0340 & 0xf;
/* ==== ECF72 EB8E:1692 F_ECF72 */
uint F_ECF72(void)
 return D_0342 & 0xf;
/* ==== ECF84 EB8E:16A4 F_ECF84 */
uint F_ECF84(void)
 return D_0344 & 0xff;
/* ==== ECF96 EB8E:16B6 F_ECF96 */
uint F_ECF96(void)
 return D_0346 & 0xff;
/* ==== ECFA8 EB8E:16C8 F_ECFA8 */
uint F_ECFA8(void)
 return D_0348 & 0xff;
/* ==== ECFBA EB8E:16DA F_ECFBA */
uint F_ECFBA(void)
 return st_55_options & 0xff;
/* ==== ECFCC EB8E:16EC F_ECFCC */
uint F_ECFCC(void)
 return D_034C & 0xff;
/* ==== ECFDE EB8E:16FE F_ECFDE */
uint F_ECFDE(void)
 return D_034E & 0xf;
/* ==== ECFF0 EB8E:1710 F_ECFF0 */
uint F_ECFF0(void)
 return D_0350 & 0xff;
/* ==== ED002 EB8E:1722 F_ED002 */
uint F_ED002(void)
 return st_59_line_scan & 0xf;
/* ==== ED014 EB8E:1734 F_ED014 */
uint F_ED014(void)
 return D_0354 & 0xff;
/* ==== ED026 EB8E:1746 F_ED026 */
undefined2 F_ED026(void)
 return 0;
/* ==== ED034 EB8E:1754 F_ED034 */
uint F_ED034(void)
 return st_5C_polarity & 0xf;
/* ==== ED046 EB8E:1766 F_ED046 */
undefined2 F_ED046(void)
 return 1;
/* ==== ED056 EB8E:1776 F_ED056 */
uint F_ED056(void)
 return D_0358 & 3;
/* ==== ED068 EB8E:1788 F_ED068 */
undefined2 F_ED068(void)
 return 1;
/* ==== ED078 EB8E:1798 F_ED078 */
uint F_ED078(void)
 return D_035A & 0xff;
/* ==== ED08A EB8E:17AA F_ED08A */
uint F_ED08A(void)
 return D_035C & 0xff;
/* ==== ED09C EB8E:17BC F_ED09C */
uint F_ED09C(void)
 return D_035E & 0xff;
/* ==== ED0AE EB8E:17CE F_ED0AE */
uint F_ED0AE(void)
 return D_0360 & 0xff;
/* ==== ED0C0 EB8E:17E0 F_ED0C0 */
uint F_ED0C0(void)
 return D_0362 & 0xff;
/* ==== ED0D2 EB8E:17F2 F_ED0D2 */
undefined2 F_ED0D2(void)
 return 1;
/* ==== ED0E2 EB8E:1802 F_ED0E2 */
undefined2 F_ED0E2(void)
 return 1;
/* ==== ED0F2 EB8E:1812 F_ED0F2 */
undefined2 F_ED0F2(void)
 return 1;
/* ==== ED102 EB8E:1822 F_ED102 (no caller found) */
undefined2 F_ED102(void)
 return D_03C6;
/* ==== ED112 EB8E:1832 F_ED112 */
undefined2 F_ED112(void)
 return D_03C8;
/* ==== ED122 EB8E:1842 F_ED122 (no caller found) */
undefined2 F_ED122(void)
 return D_03CA;
/* ==== ED132 EB8E:1852 F_ED132 */
undefined2 F_ED132(void)
 return 1;
/* ==== ED142 EB8E:1862 F_ED142 */
undefined2 F_ED142(void)
 return 1;
/* ==== ED152 EB8E:1872 F_ED152 */
undefined2 F_ED152(void)
 return 1;
/* ==== ED162 EB8E:1882 F_ED162 */
undefined2 F_ED162(void)
 return 1;
/* ==== ED172 EB8E:1892 F_ED172 */
undefined2 F_ED172(void)
 return 1;
/* ==== ED182 EB8E:18A2 F_ED182 */
uint F_ED182(void)
 return st_78_zsensor_type & 0xf;
/* ==== ED194 EB8E:18B4 F_ED194 */
undefined2 F_ED194(void)
 return 1;
/* ==== ED1A4 EB8E:18C4 F_ED1A4 */
undefined2 F_ED1A4(void)
 return 1;
/* ==== ED1B4 EB8E:18D4 F_ED1B4 */
undefined2 F_ED1B4(void)
 return 1;
/* ==== ED1C4 EB8E:18E4 F_ED1C4 */
undefined2 F_ED1C4(void)
 return 1;
/* ==== ED1D4 EB8E:18F4 F_ED1D4 */
undefined2 F_ED1D4(void)
 return 1;
/* ==== ED1E4 EB8E:1904 F_ED1E4 */
undefined2 F_ED1E4(void)
 return 1;
/* ==== ED1F4 EB8E:1914 F_ED1F4 */
undefined2 F_ED1F4(void)
 return 1;
/* ==== ED204 EB8E:1924 F_ED204 */
uint F_ED204(void)
 return D_037A & 0xff;
/* ==== ED216 EB8E:1936 F_ED216 */
uint F_ED216(void)
 return D_037C & 0xff;
/* ==== ED228 EB8E:1948 F_ED228 */
uint F_ED228(void)
 return D_037E & 0xff;
/* ==== ED23A EB8E:195A F_ED23A */
uint F_ED23A(void)
 return D_0380 & 0xff;
/* ==== ED24C EB8E:196C F_ED24C */
uint F_ED24C(void)
 return D_0382 & 0xff;
/* ==== ED25E EB8E:197E F_ED25E */
uint F_ED25E(void)
 return D_0384 & 0xff;
/* ==== ED270 EB8E:1990 F_ED270 */
uint F_ED270(void)
 return D_0386 & 0xff;
/* ==== ED282 EB8E:19A2 F_ED282 */
uint F_ED282(void)
 return D_0388 & 0xff;
/* ==== ED294 EB8E:19B4 F_ED294 */
undefined2 F_ED294(void)
 return D_038A;
/* ==== ED2A4 EB8E:19C4 F_ED2A4 */
undefined2 F_ED2A4(void)
 return D_038C;
/* ==== ED2B4 EB8E:19D4 F_ED2B4 */
undefined2 F_ED2B4(void)
 return D_0390;
/* ==== ED2C4 EB8E:19E4 F_ED2C4 */
undefined2 F_ED2C4(void)
 return D_0392;
/* ==== ED2D4 EB8E:19F4 F_ED2D4 */
uint F_ED2D4(void)
 return D_0394 & 0xff;
/* ==== ED2E6 EB8E:1A06 F_ED2E6 */
uint F_ED2E6(void)
 return D_0396 & 0xff;
/* ==== ED2F8 EB8E:1A18 F_ED2F8 */
uint F_ED2F8(void)
 return D_0398 & 0xff;
/* ==== ED30A EB8E:1A2A F_ED30A */
uint F_ED30A(void)
 return D_039A & 0xff;
/* ==== ED31C EB8E:1A3C F_ED31C */
undefined2 F_ED31C(void)
 return D_039C;
/* ==== ED32C EB8E:1A4C F_ED32C */
uint F_ED32C(void)
 return D_039E & 0xff;
/* ==== ED33E EB8E:1A5E F_ED33E */
uint F_ED33E(void)
 return D_03A0 & 0xff;
/* ==== ED350 EB8E:1A70 F_ED350 */
undefined2 F_ED350(void)
 return 0;
/* ==== ED35E EB8E:1A7E F_ED35E */
undefined2 F_ED35E(void)
 return D_03A2;
/* ==== ED36E EB8E:1A8E F_ED36E */
undefined2 F_ED36E(void)
          /* WARNING: Switch is manually overridden */
 switch(0xe7f0a) {
 case 0xed3bb:
  return D_03A6;
 case 0xed3c3:
  return D_03A8;
 case 0xed3cb:
  return D_03AA;
 case 0xed3d3:
  return D_03AC;
 case 0xed3db:
  return D_03A4; }
/* ==== ED3E4 EB8E:1B04 F_ED3E4 */
undefined2 F_ED3E4(void)
          /* WARNING: Switch is manually overridden */
 switch(0xe2009) {
 case 0xed431:
  return D_03B0;
 case 0xed439:
  return D_03B2;
 case 0xed441:
  return D_03B4;
 case 0xed449:
  return D_03B6;
 case 0xed451:
  return D_03AE; }
/* ==== ED45A EB8E:1B7A F_ED45A */
undefined2 F_ED45A(void)
 return D_03B8;
/* ==== ED46A EB8E:1B8A F_ED46A */
uint F_ED46A(void)
 return D_03C4 & 0xf;
/* ==== ED47C EB8E:1B9C F_ED47C */
undefined2 F_ED47C(void)
 return D_03BA;
/* ==== ED48C EB8E:1BAC F_ED48C */
undefined2 F_ED48C(void)
 return D_03BC;
/* ==== ED49C EB8E:1BBC F_ED49C */
undefined2 F_ED49C(void)
 return 0;
/* ==== ED4AA EB8E:1BCA F_ED4AA */
undefined2 F_ED4AA(void)
 return 0;
/* ==== ED4B8 EB8E:1BD8 F_ED4B8 */
undefined2 F_ED4B8(void)
 return 0;
/* ==== ED4C6 EB8E:1BE6 F_ED4C6 */
undefined2 F_ED4C6(void)
 return 0;
/* ==== ED4D4 EB8E:1BF4 F_ED4D4 */
undefined2 F_ED4D4(void)
 return 0;
/* ==== ED4E2 EB8E:1C02 F_ED4E2 */
undefined2 F_ED4E2(void)
 return D_03C0;
/* ==== ED4F2 EB8E:1C12 F_ED4F2 */
undefined2 F_ED4F2(void)
 return 0x40;
/* ==== ED4FE EB8E:1C1E F_ED4FE */
undefined2 F_ED4FE(void)
 return 0x40;
/* ==== ED50A EB8E:1C2A F_ED50A */
undefined2 F_ED50A(void)
 return 0x40;
/* ==== ED516 EB8E:1C36 F_ED516 (no caller found) */
undefined2 F_ED516(void)
 return 0x40;
/* ==== ED522 EB8E:1C42 F_ED522 (no caller found) */
undefined2 F_ED522(void)
 return 0x40;
/* ==== ED52E EB8E:1C4E F_ED52E (no caller found) */
undefined2 F_ED52E(void)
 return 0x40;
/* ==== ED53A EB8E:1C5A F_ED53A (no caller found) */
undefined2 F_ED53A(void)
 return 0x40;
/* ==== ED546 EB8E:1C66 F_ED546 (no caller found) */
undefined2 F_ED546(void)
 return 0x40;
/* ==== ED552 EB8E:1C72 F_ED552 (no caller found) */
undefined2 F_ED552(void)
 return 0x40;
/* ==== ED55E EB8E:1C7E F_ED55E (no caller found) */
undefined2 F_ED55E(void)
 return 0x40;
/* ==== ED56A EB8E:1C8A F_ED56A (no caller found) */
undefined2 F_ED56A(void)
 return 0x40;
/* ==== ED576 EB8E:1C96 F_ED576 (no caller found) */
undefined2 F_ED576(void)
 return 0x40;
/* ==== ED582 EB8E:1CA2 F_ED582 (no caller found) */
undefined2 F_ED582(void)
 return 0x40;
/* ==== ED58E EB8E:1CAE F_ED58E (no caller found) */
undefined2 F_ED58E(void)
 return 0x40;
/* ==== ED59A EB8E:1CBA F_ED59A (no caller found) */
undefined2 F_ED59A(void)
 return 0x40;
/* ==== ED5A6 EB8E:1CC6 F_ED5A6 */
undefined2 F_ED5A6(void)
 return 0x40;
/* ==== ED5B2 EB8E:1CD2 F_ED5B2 */
undefined2 F_ED5B2(void)
 return 0x40;
/* ==== ED5BE EB8E:1CDE F_ED5BE */
undefined2 F_ED5BE(void)
 return 0x40;
/* ==== ED5CA EB8E:1CEA F_ED5CA (no caller found) */
undefined2 F_ED5CA(void)
 return 0x40;
/* ==== ED5D6 EB8E:1CF6 F_ED5D6 (no caller found) */
undefined2 F_ED5D6(void)
 return 0x40;
/* ==== ED5E2 EB8E:1D02 F_ED5E2 (no caller found) */
undefined2 F_ED5E2(void)
 return 0x40;
/* ==== ED5EE EB8E:1D0E F_ED5EE (no caller found) */
undefined2 F_ED5EE(void)
 return 0x40;
/* ==== ED5FA EB8E:1D1A F_ED5FA */
undefined2 F_ED5FA(void)
 return 0x40;
/* ==== ED606 EB8E:1D26 F_ED606 */
undefined2 F_ED606(void)
 return 0x40;
/* ==== ED612 EB8E:1D32 F_ED612 */
undefined2 F_ED612(void)
 return 0x40;
/* ==== ED61E EB8E:1D3E F_ED61E */
undefined2 F_ED61E(void)
 return 0x40;
/* ==== ED62A ED62:000A report_calibration */
void report_calibration(void)
 
 if (D_0896 != 0) {
  D_0896 = D_0896 + -1;
  return; }
 local_3 = -1;
 while (local_3 != '\0') {
  working_distance_mm((u16 *)C22(unaff_SS,local_8 + -3));
  F_FB0CC(in_stack_0000fff2,in_stack_0000fff4);
  uVar2 = fp_to_int();
  in_stack_0000fff4 = (u16)uVar2;
  in_stack_0000fff2 = 0x1e87;
  local_3 = send_2_words(0x87,(char)uVar2); }
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = get_video_zero();
  local_3 = send_2_words(0x87,(char)uVar1); }
 D_0896 = 0x32;
 return;
/* ==== ED6B0 ED62:0090 set_video_zero */
void set_video_zero(undefined2 param_1)
 video_zero = param_1;
 return;
/* ==== ED6C2 ED62:00A2 get_video_zero */
undefined2 get_video_zero(void)
 return video_zero;
/* ==== ED6D2 ED62:00B2 F_ED6D2 */
void F_ED6D2(undefined1 param_1)
 video_dac_offset = param_1;
 return;
/* ==== ED6E4 ED62:00C4 F_ED6E4 */
undefined1 F_ED6E4(void)
 return video_dac_offset;
/* ==== ED6F4 ED62:00D4 F_ED6F4 */
void F_ED6F4(undefined1 param_1)
 video_dac_gain = param_1;
 return;
/* ==== ED706 ED62:00E6 F_ED706 */
undefined1 F_ED706(void)
 return video_dac_gain;
/* ==== ED716 ED62:00F6 F_ED716 */
void F_ED716(undefined1 param_1)
 z_dac_offset = param_1;
 return;
/* ==== ED728 ED62:0108 F_ED728 */
undefined1 F_ED728(void)
 return z_dac_offset;
/* ==== ED738 ED62:0118 F_ED738 */
void F_ED738(undefined1 param_1)
 z_dac_gain = param_1;
 return;
/* ==== ED74A ED62:012A F_ED74A */
undefined1 F_ED74A(void)
 return z_dac_gain;
/* ==== ED75A ED62:013A measure_video_zero */
void measure_video_zero(void)
 
 local_6 = 0;
 local_4 = 0;
 F_E2A68();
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
  F_E2A68();
  set_video_adc_dacs();
  set_scan_pattern(0xba);
  if (param_2._1_1_ == '\x01') {
   out(0x10,(u8)param_2);
   F_ED6F4((u8)param_2); }
  else {
   if (param_2._1_1_ != '\0') {
    return 0; }
   out(0x12,(u8)param_2);
   F_ED6D2((u8)param_2); }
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
  F_E9C8C();
  F_E9C9E();
  set_scan_pattern(0);
  local_4 = (uint)param_2._1_1_ * 0x100 + (param_2 & 0xff);
  if (param_2._1_1_ == 1) {
   out(0x10,(u8)param_2);
   F_ED738((u8)param_2); }
  else {
   if (param_2._1_1_ != 0) {
    return 0; }
   out(0x12,(u8)param_2);
   F_ED716((u8)param_2); }
  local_9 = -1;
  while (local_9 != '\0') {
   local_9 = send_2_words(0x85,(char)local_4); }
  puVar2 = (uint *)C22(0x40,local_e);
  sample_zsensor(puVar2);
  working_distance_mm((uint *)C22(unaff_SS,local_e + -3));
  F_FB0CC((uint *)puVar2,(int)((ulong)puVar2 >> 0x10));
  uVar1 = fp_to_int();
  local_8 = (u16)uVar1;
  local_9 = -1;
  while (local_9 != '\0') {
   local_9 = send_2_words(0x87,(char)local_8); } }
 return 0;
/* ==== ED9E6 ED62:03C6 F_ED9E6 */
undefined1 F_ED9E6(void)
 return D_0898;
/* ==== ED9F6 ED62:03D6 F_ED9F6 */
void F_ED9F6(undefined2 param_1,undefined2 param_2)
 if (param_2._1_1_ == '\0') {
  F_EE100(8,0xe05b);
  D_0898 = 1;
  return; }
 if (param_2._1_1_ == '\x01') {
  F_EE13C();
  D_0898 = 0;
  return; }
 return;
/* ==== EDA34 ED62:0414 F_EDA34 */
void F_EDA34(undefined2 param_1,uint param_2,undefined1 param_3,undefined1 param_4)
 
 if ((param_2 & 0xff00) == 0) {
  iVar1 = (int)(param_2 & 0xff) >> 4;
  *(u8 *)(iVar1 * 3 + (uint)((byte)param_2 & 0xf) + 0x480a) = param_3;
  *(u8 *)(iVar1 * 3 + (uint)((byte)param_2 & 0xf) + 0x4814) = param_4;
  D_481E = param_3;
  D_4828 = param_4; }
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
 uVar1 = F_ED204();
 working_distance_mm((u16 *)C22(unaff_SS,local_10 + -3));
 F_FB0CC(uVar4,uVar5);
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
/* ==== EDCAA ED62:068A F_EDCAA */
/* WARNING: Removing unreachable block (ram,0x000edd63) */
ulong near F_EDCAA(void)
 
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
   uVar4 = F_ECF4E();
   if ((uVar4 == 0) || (uVar4 = F_ECF4E(), 10 < uVar4)) {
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
    uVar4 = F_ECF4E();
    if ((uVar4 == 0) || (uVar4 = F_ECF4E(), 10 < uVar4)) {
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
  if ((D_4712 == 0) && (D_4710 < 8)) {
   local_8 = 0;
   local_6 = 0; }
  else {
   iVar2 = 3;
   local_8 = D_4710;
   local_6 = D_4712;
   do {
    uVar4 = local_6 & 1;
    local_6 = local_6 >> 1;
    local_8 = (uint)(CONCAT12(uVar4 != 0,local_8) >> 1);
    iVar2 = iVar2 + -1; } while (iVar2 != 0); } }
 release_io_bus();
 send_scan_speed();
 return C22(local_6 >> 2,local_8 >> 2) & 0xffff00ff;
/* ==== EDEE6 ED62:08C6 F_EDEE6 */
ulong near F_EDEE6(void)
 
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
 
 F_EDCAA();
 uVar1 = F_EDEE6();
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x8f,(char)uVar1); }
 return;
/* ==== EE024 ED62:0A04 F_EE024 (no caller found) */
void F_EE024(void)
 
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
/* ==== EE09A EE09:000A F_EE09A */
void F_EE09A(undefined2 param_1)
 D_089A = param_1;
 return;
/* ==== EE0AC EE09:001C F_EE0AC */
undefined2 F_EE0AC(void)
 return D_089A;
/* ==== EE0BC EE09:002C F_EE0BC */
uint F_EE0BC(undefined2 param_1,undefined2 param_2,undefined2 param_3)
 
 F_EE09A(param_3);
 F_E03B0(0xc3,0x50);
 vec_F8_off = param_1;
 vec_F8_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffe;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE100 EE09:0070 F_EE100 */
uint F_EE100(undefined2 param_1,undefined2 param_2)
 
 F_E03B0(0xc3,0x50);
 vec_F8_off = param_1;
 vec_F8_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffe;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE13C EE09:00AC F_EE13C */
byte F_EE13C(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 1);
 return bVar1 | 1;
/* ==== EE15F EE09:00CF F_EE15F */
uint F_EE15F(undefined2 param_1,undefined2 param_2)
 
 F_E03D2(0xc3,0x50);
 vec_FA_off = param_1;
 vec_FA_seg = param_2;
 uVar1 = in(0xf802);
 uVar2 = C11((char)((uint)param_1 >> 8),uVar1) & 0xfffb;
 out(0xf802,(char)uVar2);
 return uVar2;
/* ==== EE19B EE09:010B F_EE19B */
byte F_EE19B(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 4);
 return bVar1 | 4;
/* ==== EE1BE EE1B:000E report_contrast_brightness */
void report_contrast_brightness(void)
 
 if (D_08E8 == 0) {
  uVar1 = F_EE62E();
  iVar2 = F_EE4EC();
  send_2_words((char)uVar1,(char)iVar2);
  D_08E8 = 0x46;
  return; }
 D_08E8 = D_08E8 + -1;
 return;
/* ==== EE204 EE1B:0054 F_EE204 (no caller found) */
undefined2 F_EE204(void)
 
 set_sample_clock(0,0xfa);
 F_E2A68();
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
 mean_peak_to_peak((uint *)&D_4832,0x40,0x400,0x40,(undefined *)0x4e4);
 return D_4832;
/* ==== EE29E EE1B:00EE F_EE29E */
undefined2 F_EE29E(void)
 
 set_sample_clock(0,0xfa);
 F_E2A68();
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
 F_E5677((uint *)&D_4838,0x40,0x400,(undefined *)0x4e4);
 return D_4838;
/* ==== EE334 EE1B:0184 F_EE334 */
undefined2 F_EE334(void)
 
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
 F_E2A68();
 get_message(local_2a,0x40);
 puVar4 = local_2a;
 puVar5 = auStackY_162 + 0x81;
 COPYWORDS(0x14);
 dispatch_message(in_stack_0000ffa0,in_stack_0000ffa2);
 average_level((uint *)&D_483E,0x40,0x200,(undefined *)0x560);
 return D_483E;
/* ==== EE3D4 EE1B:0224 idle_contrast */
void idle_contrast(void)
 
 D_08EA = F_EE29E();
 if ((in_DX == 0) && (D_08EA < 0x200)) {
  D_08EA = 0;
  return; }
 iVar2 = 9;
 do {
  uVar1 = in_DX & 1;
  in_DX = in_DX >> 1;
  D_08EA = (uint)(CONCAT12(uVar1 != 0,D_08EA) >> 1);
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return;
/* ==== EE424 EE1B:0274 idle_brightness */
void idle_brightness(void)
 
 D_08EC = F_EE334();
 if ((in_DX == 0) && (D_08EC < 0x200)) {
  D_08EC = 0;
  return; }
 iVar2 = 9;
 do {
  uVar1 = in_DX & 1;
  in_DX = in_DX >> 1;
  D_08EC = (uint)(CONCAT12(uVar1 != 0,D_08EC) >> 1);
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return;
/* ==== EE474 EE1B:02C4 F_EE474 (no caller found) */
undefined2 F_EE474(void)
 return D_08EA;
/* ==== EE484 EE1B:02D4 F_EE484 (no caller found) */
uint F_EE484(void)
 
 if ((D_08EC & 0xf0) < 0x81) {
  local_4 = D_08EC >> 4 & 0xf;
  if (7 < local_4) {
   local_4 = local_4 - 8;
   goto LAB_e000_e4e1; } }
 else {
  if (0xf8 < D_08EC) {
   local_4 = 0xf8;
   goto LAB_e000_e4e1; }
  local_4 = D_08EC >> 4 & 0xf; }
 local_4 = 8 - local_4;
LAB_e000_e4e1:
 return local_4 & 0xff;
/* ==== EE4EC EE1B:033C F_EE4EC */
int F_EE4EC(void)
 
 if (D_08D2 < D_08EC) {
  if (D_08D4 < D_08EC) {
   if (D_08D6 < D_08EC) {
    if (D_08D8 < D_08EC) {
     if (D_08DA < D_08EC) {
      if (D_08DC < D_08EC) {
       if (D_08DE < D_08EC) {
        if (D_08E0 < D_08EC) {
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
 else if (D_08C2 < D_08EC) {
  if (D_08C4 < D_08EC) {
   if (D_08C6 < D_08EC) {
    if (D_08C8 < D_08EC) {
     if (D_08CA < D_08EC) {
      if (D_08CC < D_08EC) {
       if (D_08CE < D_08EC) {
        if (D_08D0 < D_08EC) {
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
/* ==== EE62E EE1B:047E F_EE62E */
undefined2 F_EE62E(void)
 
 if (D_08EA < D_08AE) {
  if (D_08EA < D_08AC) {
   if (D_08EA < D_08AA) {
    if (D_08EA < D_08A8) {
     if (D_08EA < D_08A6) {
      if (D_08EA < D_08A4) {
       if (D_08EA < D_08A2) {
        if (D_08EA < D_08A0) {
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
 else if (D_08EA < D_08BE) {
  if (D_08EA < D_08BC) {
   if (D_08EA < D_08BA) {
    if (D_08EA < D_08B8) {
     if (D_08EA < D_08B6) {
      if (D_08EA < D_08B4) {
       if (D_08EA < D_08B2) {
        if (D_08EA < D_08B0) {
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
/* ==== EE766 EE1B:05B6 F_EE766 */
int F_EE766(uint param_1,uint param_2)
 if (param_1 < param_2) {
  param_1 = 0; }
 else {
  param_1 = param_1 - param_2; }
 return param_1;
/* ==== EE78A EE1B:05DA F_EE78A */
uint F_EE78A(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfe < param_1) {
  param_1 = 0xff; }
 return param_1;
/* ==== EE7AC EE1B:05FC F_EE7AC */
uint F_EE7AC(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0x80 < param_1) {
  param_1 = 0x80; }
 return param_1;
/* ==== EE7CE EE1B:061E F_EE7CE */
int F_EE7CE(uint param_1,uint param_2)
 if ((param_1 < param_2) || (param_1 = param_1 - param_2, param_1 == 0)) {
  param_1 = 1; }
 return param_1;
/* ==== EE7F6 EE1B:0646 F_EE7F6 */
void F_EE7F6(uint param_1)
 
 if (param_1 < 9) {
  iVar1 = param_1 * 0xb;
  D_08C2 = F_EE78A(0x14,iVar1);
  D_08C4 = F_EE78A(0x20,iVar1);
  D_08C6 = F_EE78A(0x2c,iVar1);
  D_08C8 = F_EE78A(0x38,iVar1);
  D_08CA = F_EE78A(0x44,iVar1);
  D_08CC = F_EE78A(0x50,iVar1);
  D_08CE = F_EE78A(0x5c,iVar1);
  D_08D0 = F_EE78A(0x68,iVar1);
  D_08D2 = F_EE78A(0x74,iVar1);
  D_08D4 = F_EE78A(0x80,iVar1);
  D_08D6 = F_EE78A(0x8c,iVar1);
  D_08D8 = F_EE78A(0x98,iVar1);
  D_08DA = F_EE78A(0xa4,iVar1);
  D_08DC = F_EE78A(0xb0,iVar1);
  D_08DE = F_EE78A(0xbc,iVar1);
  D_08E0 = F_EE78A(200,iVar1);
  D_08E2 = F_EE78A(0xd4,iVar1);
  D_08E4 = F_EE78A(0xe0,iVar1);
  D_08E6 = F_EE78A(0xec,iVar1); }
 else {
  uVar2 = (0x100 - param_1) * 0xb;
  D_08C2 = F_EE766(0x14,uVar2);
  D_08C4 = F_EE766(0x20,uVar2);
  D_08C6 = F_EE766(0x2c,uVar2);
  D_08C8 = F_EE766(0x38,uVar2);
  D_08CA = F_EE766(0x44,uVar2);
  D_08CC = F_EE766(0x50,uVar2);
  D_08CE = F_EE766(0x5c,uVar2);
  D_08D0 = F_EE766(0x68,uVar2);
  D_08D2 = F_EE766(0x74,uVar2);
  D_08D4 = F_EE766(0x80,uVar2);
  D_08D6 = F_EE766(0x8c,uVar2);
  D_08D8 = F_EE766(0x98,uVar2);
  D_08DA = F_EE766(0xa4,uVar2);
  D_08DC = F_EE766(0xb0,uVar2);
  D_08DE = F_EE766(0xbc,uVar2);
  D_08E0 = F_EE766(200,uVar2);
  D_08E2 = F_EE766(0xd4,uVar2);
  D_08E4 = F_EE766(0xe0,uVar2);
  D_08E6 = F_EE766(0xec,uVar2); }
 return;
/* ==== EEA46 EE1B:0896 F_EEA46 */
void F_EEA46(uint param_1)
 
 if (param_1 < 9) {
  uVar1 = param_1 << 1;
  D_089C = F_EE7CE(3,uVar1);
  D_089E = F_EE7CE(4,uVar1);
  D_08A0 = F_EE7CE(5,uVar1);
  D_08A2 = F_EE7CE(6,uVar1);
  D_08A4 = F_EE7CE(7,uVar1);
  D_08A6 = F_EE7CE(8,uVar1);
  D_08A8 = F_EE7CE(9,uVar1);
  D_08AA = F_EE7CE(0xb,uVar1);
  D_08AC = F_EE7CE(0xd,uVar1);
  D_08AE = F_EE7CE(0xe,uVar1);
  D_08B0 = F_EE7CE(0x10,uVar1);
  D_08B2 = F_EE7CE(0x12,uVar1);
  D_08B4 = F_EE7CE(0x15,uVar1);
  D_08B6 = F_EE7CE(0x18,uVar1);
  D_08B8 = F_EE7CE(0x1b,uVar1);
  D_08BA = F_EE7CE(0x1e,uVar1);
  D_08BC = F_EE7CE(0x22,uVar1);
  D_08BE = F_EE7CE(0x26,uVar1);
  D_08C0 = F_EE7CE(0x29,uVar1); }
 else {
  iVar2 = (0x100 - param_1) * 2;
  D_089C = F_EE7AC(3,iVar2);
  D_089E = F_EE7AC(4,iVar2);
  D_08A0 = F_EE7AC(5,iVar2);
  D_08A2 = F_EE7AC(6,iVar2);
  D_08A4 = F_EE7AC(7,iVar2);
  D_08A6 = F_EE7AC(8,iVar2);
  D_08A8 = F_EE7AC(9,iVar2);
  D_08AA = F_EE7AC(0xb,iVar2);
  D_08AC = F_EE7AC(0xd,iVar2);
  D_08AE = F_EE7AC(0xe,iVar2);
  D_08B0 = F_EE7AC(0x10,iVar2);
  D_08B2 = F_EE7AC(0x12,iVar2);
  D_08B4 = F_EE7AC(0x15,iVar2);
  D_08B6 = F_EE7AC(0x18,iVar2);
  D_08B8 = F_EE7AC(0x1b,iVar2);
  D_08BA = F_EE7AC(0x1e,iVar2);
  D_08BC = F_EE7AC(0x22,iVar2);
  D_08BE = F_EE7AC(0x26,iVar2);
  D_08C0 = F_EE7AC(0x29,iVar2); }
 return;
/* ==== EEC92 EE1B:0AE2 svc_1E0C_report_scale */
void svc_1E0C_report_scale(undefined2 param_1,uint param_2)
 
 D_08EE = param_2;
 F_EEA46(param_2 & 0xff);
 F_EE7F6(param_2 >> 8);
 local_d = -1;
 while (local_d != '\0') {
  local_d = send_2_words(0x8c,(char)D_08EE); }
 return;
/* ==== EED04 EE1B:0B54 F_EED04 (no caller found) */
undefined2 F_EED04(void)
 return D_08EE;
/* ==== EED14 EE1B:0B64 F_EED14 (no caller found) */
void near F_EED14(void)
 
 set_sample_clock(0,0x50);
 set_scan_pattern(0xfc);
 iVar2 = F_E9AB2();
 uVar1 = F_E9A7C();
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
 F_E3952(uVar4,iVar5,local_c,0x400,0xfea,0x40);
 return;
/* ==== EEE00 EE1B:0C50 F_EEE00 (no caller found) */
void F_EEE00(void)
 
 scan_auto_AC();
 move_AFC_offset_into_OL();
 F_EED14();
 scan_auto_off();
 uVar1 = F_E9AB2();
 delay_100(1);
 set_AFC(uVar1);
 F_E3C72();
 delay_100(1);
 return;
/* ==== EEE52 EEE5:0002 F_EEE52 */
void near F_EEE52(void)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0x2e)) {
  case 0xeeeaf:
   F_E429C(0x800);
   F_E4390(1);
   set_gain(0x800);
   return;
  case 0xeeed2:
   F_F1F16();
   return;
  case 0xeeedc:
   F_F1F9E(); } }
 return;
/* ==== EEEE6 EEE5:0096 F_EEEE6 */
void near F_EEEE6(void)
 
 uVar1 = F_ECF4E();
 if (uVar1 < 0x16) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)(uVar1 * 2 + 0xbc)) {
  case 0xeef3a:
   F_F1F32();
   return;
  case 0xeef44:
   auto_contrast_brightness(); } }
 return;
/* ==== EEF4E EEE5:00FE F_EEF4E */
void F_EEF4E(void)
 F_EEE52();
 auto_focus_by_signal();
 F_EEEE6();
 return;
/* ==== EEF6E EEE5:011E F_EEF6E */
void F_EEF6E(void)
 F_EEE52();
 auto_stigmator();
 F_EEEE6();
 return;
/* ==== EEF86 EEE5:0136 F_EEF86 */
void F_EEF86(void)
 
 uVar1 = stig_default_for_kV_WD();
 set_stig_X(uVar1);
 set_stig_Y(in_DX);
 delay_1000(2);
 auto_focus_by_signal();
 auto_stigmator();
 scan_auto_AC();
 F_EAFDC();
 send_AFC();
 return;
/* ==== EEFE0 EEE5:0190 F_EEFE0 */
void F_EEFE0(void)
 
 F_EEE52();
 uVar2 = xo_DX;
 uVar1 = stig_default_for_kV_WD();
 set_stig_X(uVar1);
 set_stig_Y(uVar2);
 delay_1000(2);
 auto_focus_by_signal();
 auto_stigmator();
 F_EEEE6();
 scan_auto_AC();
 F_EAFDC();
 send_AFC();
 return;
/* ==== EF038 EEE5:01E8 F_EF038 (no caller found) */
void F_EF038(void)
 
 auto_contrast_brightness();
 get_message(local_2a,0x40);
 set_stig_X(0x800);
 set_stig_Y(0x800);
 delay_1000(2);
 auto_focus_by_signal();
 get_message(local_2a,0x40);
 return;
/* ==== EF090 EF09:0000 F_EF090 (no caller found) */
void near F_EF090(void)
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
 F_E3BE6(uVar2,uVar1,local_8,local_a,uVar3,uVar4);
 delay_1000(2);
 return;
/* ==== EF14C EF09:00BC F_EF14C (no caller found) */
void F_EF14C(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0);
 local_14 = F_E9A2A();
 uVar7 = 0xe962;
 uVar6 = 0xf18d;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_12c + 0x84));
 F_FB0CC(uVar6,uVar7);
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
 F_E3BB0(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
 delay_100(3);
 return;
/* ==== EF2FA EF09:026A F_EF2FA */
void F_EF2FA(void)
 
 set_sample_clock(0,0x50);
 set_scan_pattern(0);
 local_1a = F_E9A2A();
 uVar8 = 0xe962;
 uVar7 = 0xf34d;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,local_1e + -3));
 F_FB0CC(uVar7,uVar8);
 uVar5 = fp_to_int();
 uVar2 = (uint)uVar5;
 if ((uVar2 == 0) || (7 < uVar2)) {
  if ((uVar2 < 8) || (0xd < uVar2)) {
   if ((uVar2 < 0xe) || (0x16 < uVar2)) {
    if ((uVar2 < 0x17) || (0x19 < uVar2)) {
     if ((uVar2 < 0x1a) || (0x27 < uVar2)) {
      F_E2748();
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
 F_E3BB0(uVar2,uVar3,local_8,local_a,(int)uVar6,(int)((ulong)uVar6 >> 0x10));
 delay_100(3);
 return;
/* ==== EF4FA EF09:046A F_EF4FA */
void F_EF4FA(void)
 
 uVar7 = 0x50;
 uVar6 = 0;
 set_sample_clock(0,0x50);
 set_scan_pattern(0);
 working_distance_mm((u16 *)C22(unaff_SS,local_1c + -3));
 F_FB0CC(uVar6,uVar7);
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
  F_E3BB0(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
  delay_100(3);
  return; }
 F_E2748();
 return;
/* ==== EF622 EF09:0592 F_EF622 */
void F_EF622(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = F_E9A2A();
 uVar7 = 0xe962;
 uVar6 = 0xf66e;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_130 + 0x84));
 F_FB0CC(uVar6,uVar7);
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
 F_E3BB0(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
 delay_100(3);
 return;
/* ==== EF7F8 EF09:0768 F_EF7F8 */
void F_EF7F8(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = F_E9A2A();
 uVar7 = 0xe962;
 uVar6 = 0xf844;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_130 + 0x84));
 F_FB0CC(uVar6,uVar7);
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
 F_E3BB0(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
 delay_100(3);
 return;
/* ==== EF9CE EF9C:000E F_EF9CE */
int F_EF9CE(uint param_1,uint param_2)
 if (param_1 < param_2) {
  return 0; }
 return param_1 - param_2;
/* ==== EF9F0 EF9C:0030 F_EF9F0 */
uint F_EF9F0(uint param_1,int param_2)
 param_1 = param_1 + param_2;
 if (0xfff < param_1) {
  param_1 = 0xfff; }
 return param_1;
/* ==== EFA12 EF9C:0052 F_EFA12 */
undefined2 F_EFA12(void)
 return D_08F0;
/* ==== EFA22 EF9C:0062 F_EFA22 */
void F_EFA22(uint param_1)
 
 D_4E70 = 0;
 D_4E72 = 0;
 D_4E74 = 0;
 D_4E76 = 0;
 D_08F0 = param_1;
 D_08F2 = param_1;
 D_08F4 = 0;
 uVar3 = F_ED034();
 F_ECDDE((u16 *)0x4e44,0x40);
 bVar1 = F_E43D4();
 bVar2 = F_E43D4();
 if ((bVar1 & 4) == 0) {
  uVar7 = *(uint *)((bVar2 & 3) * 2 + 0x4e44); }
 else {
  D_4E72 = (int)D_4E50 >> 0xf;
  D_4E70 = D_4E50;
  D_4E76 = D_4E52 >> 0xf;
  D_4E74 = D_4E52;
  if (uVar3 == 2) {
   D_08F2 = ~D_08F2 & 0xfff;
   D_08F4 = 0; }
  iVar8 = 0;
  uVar7 = 0x600;
  uVar6 = F_FB5DA(0xb00 - D_08F2,-(uint)(0xb00 < D_08F2) - D_08F4);
  iVar4 = (int)((ulong)uVar6 >> 0x10);
  uVar7 = F_FB3AC(uVar7,iVar8);
  bVar5 = CARRY2(D_08F2,D_4E70 - uVar7);
  D_08F2 = D_08F2 + (D_4E70 - uVar7);
  D_08F4 =
    D_08F4 + ((D_4E72 - iVar4) - (uint)(D_4E70 < uVar7)) + (uint)bVar5;
  if (D_08F4 < 0) {
   D_08F2 = 0;
   D_08F4 = 0; }
  else if ((SBORROW2(0,D_08F4) != SBORROW2(-D_08F4,(uint)(0xfff < D_08F2)))
      != (int)(-D_08F4 - (uint)(0xfff < D_08F2)) < 0) {
   D_08F2 = 0xfff;
   D_08F4 = 0; }
  if (uVar3 == 2) {
   D_08F2 = ~D_08F2 & 0xfff;
   D_08F4 = 0; }
  uVar7 = *(uint *)((bVar2 & 3) * 2 + 0x4e44);
  bVar5 = CARRY2(D_08F2,uVar7);
  D_08F2 = D_08F2 + uVar7;
  D_08F4 = D_08F4 + ((int)uVar7 >> 0xf) + (uint)bVar5;
  uVar7 = F_ECF4E();
  if (uVar7 != 4) goto LAB_e000_fb9d;
  uVar7 = F_ED46A();
  uVar7 = *(uint *)(uVar7 * 2 + 0x4e5c); }
 bVar5 = CARRY2(D_08F2,uVar7);
 D_08F2 = D_08F2 + uVar7;
 D_08F4 = D_08F4 + ((int)uVar7 >> 0xf) + (uint)bVar5;
LAB_e000_fb9d:
 if (D_08F4 < 0) {
  D_08F2 = 0;
  D_08F4 = 0; }
 else if ((SBORROW2(0,D_08F4) != SBORROW2(-D_08F4,(uint)(0xfff < D_08F2))) !=
     (int)(-D_08F4 - (uint)(0xfff < D_08F2)) < 0) {
  D_08F2 = 0xfff;
  D_08F4 = 0; }
 if (uVar3 == 2) {
  D_08F2 = ~D_08F2 & 0xfff;
  D_08F4 = 0; }
 F_E4342(D_08F2);
 return;
/* ==== EFBF2 EF9C:0232 F_EFBF2 (no caller found) */
undefined2 near F_EFBF2(uint param_1,uint param_2,int param_3,int param_4)
 
 F_E4342(param_2);
 delay_1000(2);
 local_6 = 0;
 local_4 = param_2;
 while( true ) {
  if (local_4 <= param_1) {
   return 0; }
  F_E4342(local_4);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)(local_6 * 6 + 0x1526),0x40,param_4,(undefined *)0x5ec);
  uVar1 = *(uint *)(local_6 * 6 + 0x1528);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_6 * 6 + 0x1526) <= target_average)))) break;
  local_4 = local_4 - param_3;
  local_6 = local_6 + 1; }
 F_E4342(*(uint *)(local_6 * 6 + 0x152a));
 return 0;
/* ==== EFCDC EF9C:031C F_EFCDC (no caller found) */
undefined2 near F_EFCDC(uint param_1,uint param_2,int param_3,int param_4)
 
 F_E4342(param_1);
 delay_1000(2);
 local_6 = 0;
 local_4 = param_1;
 while( true ) {
  if (param_2 <= local_4) {
   return 0; }
  F_E4342(local_4);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)(local_6 * 6 + 0x1526),0x40,param_4,(undefined *)0x5ec);
  uVar1 = *(uint *)(local_6 * 6 + 0x1528);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_6 * 6 + 0x1526) <= target_average)))) break;
  local_4 = local_4 + param_3;
  local_6 = local_6 + 1; }
 F_E4342(*(uint *)(local_6 * 6 + 0x152a));
 return 0;
/* ==== EFDC6 EF9C:0406 F_EFDC6 (no caller found) */
undefined2 near F_EFDC6(uint param_1,uint param_2,int param_3,int param_4)
 
 local_8 = 0;
 local_4 = param_2;
 F_E4342(param_2);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 - param_3;
  if (local_4 <= param_1) break;
  delay_10(5);
  F_E4342(local_4);
  average_level((uint *)(local_8 * 6 + 0x1526),0x40,param_4,(undefined *)0x5ec);
  iVar2 = F_E9C0C();
  *(int *)(local_8 * 6 + 0x152a) = iVar2 + param_3;
  uVar1 = *(uint *)(local_8 * 6 + 0x1528);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_8 * 6 + 0x1526) <= target_average)))) {
   F_E4342(*(uint *)(local_8 * 6 + 0x152a));
   local_5 = 1;
   uVar3 = xo_AH;
LAB_e000_fece:
   return C11(uVar3,local_5); }
  local_8 = local_8 + 1; }
 local_5 = 0;
 F_E4342(local_4 + param_3);
 uVar3 = xo_AH_00;
 goto LAB_e000_fece;
/* ==== EFED8 EF9C:0518 F_EFED8 (no caller found) */
undefined2 near F_EFED8(uint param_1,uint param_2,int param_3,int param_4)
 
 local_8 = 0;
 local_4 = param_1;
 F_E4342(param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) break;
  delay_10(5);
  F_E4342(local_4);
  average_level((uint *)(local_8 * 6 + 0x1526),0x40,param_4,(undefined *)0x5ec);
  iVar2 = F_E9C0C();
  *(int *)(local_8 * 6 + 0x152a) = iVar2 - param_3;
  uVar1 = *(uint *)(local_8 * 6 + 0x1528);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_8 * 6 + 0x1526) <= target_average)))) {
   F_E4342(*(uint *)(local_8 * 6 + 0x152a));
   local_5 = 1;
   uVar3 = xo_AH;
LAB_e000_ffe0:
   return C11(uVar3,local_5); }
  local_8 = local_8 + 1; }
 local_5 = 0;
 F_E4342(local_4 - param_3);
 uVar3 = xo_AH_00;
 goto LAB_e000_ffe0;
/* ==== EFFEA EF9C:062A F_EFFEA */
undefined2 near F_EFFEA(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_8 = 0;
 local_4 = param_1;
 FUN_f000_fa22(0xef9c,param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) {
   local_5 = 0;
   FUN_f000_fa22(0xe06f,local_4 - param_3);
   uVar3 = xo_AH_00;
   goto LAB_f000_015c; }
  delay_10(5);
  FUN_f000_fa22(0xeb56,local_4);
  uVar4 = 0xe405;
  average_level((uint *)(local_8 * 6 + 0x1526),0x40,param_4,(undefined *)(u16 *)&target_average);
  iVar2 = FUN_f000_fa12(0xe405);
  *(int *)(local_8 * 6 + 0x152a) = iVar2 - param_3;
  if ((*(int *)(local_8 * 6 + 0x1528) == 0) && (*(uint *)(local_8 * 6 + 0x1526) < param_4)) {
   local_c = 0;
   local_a = 0; }
  else {
   local_a = *(u16 *)(local_8 * 6 + 0x1528);
   uVar4 = 0xfa18;
   local_c = F_FB441(param_4,0); }
  *(uint *)(local_8 * 6 + 0x1526) = local_c;
  *(u16 *)(local_8 * 6 + 0x1528) = local_a;
  uVar1 = *(uint *)(local_8 * 6 + 0x1528);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_8 * 6 + 0x1526) <= target_average)))) break;
  local_8 = local_8 + 1; }
 FUN_f000_fa22(uVar4,*(u16 *)(local_8 * 6 + 0x152a));
 local_5 = 1;
 uVar3 = xo_AH;
LAB_f000_015c:
 return C11(uVar3,local_5);
/* ==== F0166 EF9C:07A6 F_F0166 */
undefined2 near F_F0166(uint param_1,uint param_2,int param_3,uint param_4)
 
 local_8 = 0;
 local_4 = param_1;
 FUN_f000_fa22(0xef9c,param_1);
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  if (param_2 <= local_4) {
   local_5 = 0;
   FUN_f000_fa22(0xe06f,local_4 - param_3);
   uVar3 = xo_AH_00;
   goto LAB_f000_02d8; }
  delay_10(5);
  FUN_f000_fa22(0xeb56,local_4);
  uVar4 = 0xe405;
  average_level((uint *)(local_8 * 6 + 0x1526),0x40,param_4,(undefined *)(u16 *)&target_average);
  iVar2 = FUN_f000_fa12(0xe405);
  *(int *)(local_8 * 6 + 0x152a) = iVar2 - param_3;
  if ((*(int *)(local_8 * 6 + 0x1528) == 0) && (*(uint *)(local_8 * 6 + 0x1526) < param_4)) {
   local_c = 0;
   local_a = 0; }
  else {
   local_a = *(u16 *)(local_8 * 6 + 0x1528);
   uVar4 = 0xfa18;
   local_c = F_FB441(param_4,0); }
  *(uint *)(local_8 * 6 + 0x1526) = local_c;
  *(u16 *)(local_8 * 6 + 0x1528) = local_a;
  uVar1 = *(uint *)(local_8 * 6 + 0x1528);
  if ((uVar1 <= D_0054) &&
   ((uVar1 != D_0054 || (*(uint *)(local_8 * 6 + 0x1526) <= target_average)))) break;
  local_8 = local_8 + 1; }
 FUN_f000_fa22(uVar4,*(u16 *)(local_8 * 6 + 0x152a));
 local_5 = 1;
 uVar3 = xo_AH;
LAB_f000_02d8:
 return C11(uVar3,local_5);
/* ==== F02E2 EF9C:0922 F_F02E2 */
undefined2 near F_F02E2(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 FUN_f000_fa22(0xe405,param_1 + local_6 >> 1);
 uVar5 = 0xeb56;
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_c)) {
   if (local_c < 0x14) {
    return 0; }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  FUN_f000_fa22(uVar5,uVar1);
  delay_100(2);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&D_4E78,0x40,param_3,(undefined *)(u16 *)&target_average);
  if ((D_4E7A == 0) && (D_4E78 < param_3)) {
   D_4E78 = param_3;
   D_4E7A = 0; }
  uVar4 = D_4E7A;
  uVar3 = F_FB441(param_3,0);
  if ((D_0054 < uVar4) || ((uVar4 == D_0054 && (target_average <= uVar3)))) {
   uVar4 = D_4E7A;
   uVar3 = F_FB441(param_3,0);
   if (uVar4 < D_0054) {
    return 1; }
   if ((uVar4 == D_0054) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = D_4E7A;
   uVar3 = F_FB441(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0054) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_4E7A;
   uVar3 = F_FB441(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0054 - uVar1) - (uint)(target_average < uVar3); }
  uVar5 = 0xfa18;
  if ((iVar2 == 0) && (uVar4 < 2)) {
   return 1; }
  local_c = local_c + 1; } while( true );
/* ==== F048E EF9C:0ACE F_F048E */
undefined2 near F_F048E(uint param_1,int param_2,uint param_3)
 
 local_c = 0;
 scan_auto_DC();
 local_4 = param_1;
 local_6 = param_2 - 1;
 FUN_f000_fa22(0xe405,param_1 + local_6 >> 1);
 uVar5 = 0xeb56;
 delay_1000(2);
 do {
  if ((local_6 < local_4) || (0x13 < local_c)) {
   if (local_c < 0x14) {
    return 0; }
   return C11((char)(local_4 >> 8),0xf); }
  uVar1 = local_4 + local_6 >> 1;
  FUN_f000_fa22(uVar5,uVar1);
  delay_100(1);
  start_sampling();
  do {
   iVar2 = sampling_done(); } while (iVar2 == 0);
  clear_sampling_done();
  average_level((uint *)&D_4E7E,0x40,param_3,(undefined *)(u16 *)&target_average);
  if ((D_4E80 == 0) && (D_4E7E < param_3)) {
   D_4E7E = param_3;
   D_4E80 = 0; }
  uVar4 = D_4E80;
  uVar3 = F_FB441(param_3,0);
  if ((D_0054 < uVar4) || ((uVar4 == D_0054 && (target_average <= uVar3)))) {
   uVar4 = D_4E80;
   uVar3 = F_FB441(param_3,0);
   if (uVar4 < D_0054) {
    return 1; }
   if ((uVar4 == D_0054) && (uVar3 <= target_average)) {
    return 1; }
   local_4 = uVar1 + 1;
   uVar1 = D_4E80;
   uVar3 = F_FB441(param_3,0);
   uVar4 = uVar3 - target_average;
   iVar2 = (uVar1 - D_0054) - (uint)(uVar3 < target_average); }
  else {
   local_6 = uVar1 - 1;
   uVar1 = D_4E80;
   uVar3 = F_FB441(param_3,0);
   uVar4 = target_average - uVar3;
   iVar2 = (D_0054 - uVar1) - (uint)(target_average < uVar3); }
  uVar5 = 0xfa18;
  if ((iVar2 == 0) && (uVar4 < 2)) {
   return 1; }
  local_c = local_c + 1; } while( true );
/* ==== F063A EF9C:0C7A F_F063A */
undefined4 near F_F063A(void)
 
 local_4 = D_0050;
 uVar1 = target_peak_to_peak;
 local_6 = target_peak_to_peak;
 uVar2 = F_E9A1A();
 if ((uVar2 < 0x1e4) && ((local_4 != 0 || (0xc < uVar1)))) {
  local_6 = uVar1 - 0xc;
  local_4 = local_4 - (uint)(uVar1 < 0xc); }
 return C22(local_4,local_6);
/* ==== F068E EF9C:0CCE F_F068E */
/* WARNING: Removing unreachable block (ram,0x000f07f5) */
int near F_F068E(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_8 = 0;
 F_E4390(5);
 uVar2 = FUN_f000_fa12(0xe405);
 FUN_f000_fa22(0xe405,uVar2);
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_4 = param_1;
 set_gain(param_1);
 D_08F6 = param_1;
 delay_1000(4);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_08F6 = D_08F6 + param_3;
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
  uVar6 = F_F063A();
  if (uVar6 <= C22(*(u16 *)(local_8 * 6 + 0x2128),
             *(u16 *)(local_8 * 6 + 0x2126))) break;
  local_8 = local_8 + 1; }
 set_gain(*(uint *)(local_8 * 6 + 0x212a));
 D_08F6 = D_08F6 - param_3;
 return local_6;
/* ==== F0836 EF9C:0E76 F_F0836 */
int near F_F0836(uint param_1,uint param_2,int param_3,int param_4)
 
 local_6 = 0;
 local_8 = 0;
 D_08F8 = '\0';
 F_E4390(1);
 uVar2 = FUN_f000_fa12(0xe405);
 FUN_f000_fa22(0xe405,uVar2);
 local_4 = param_1;
 set_gain(param_1);
 D_08F6 = param_1 + 0xc00;
 delay_1000(1);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_08F6 = D_08F6 + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_f000_09e6; }
  local_6 = local_6 + 1;
  delay_10(5);
  if ((0x7ff < local_4) && (D_08F8 == '\0')) {
   F_E4390(3);
   uVar2 = FUN_f000_fa12(0xe405);
   FUN_f000_fa22(0xe405,uVar2);
   D_08F8 = '\x01'; }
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
  if ((D_0050 <= uVar5) &&
   ((uVar5 != D_0050 || (target_peak_to_peak <= *(uint *)(local_8 * 6 + 0x2126))))) break;
  local_8 = local_8 + 1; }
 local_4 = *(uint *)(local_8 * 6 + 0x212a);
LAB_f000_09e6:
 set_gain(local_4);
 D_08F6 = D_08F6 - param_3;
 return local_6;
/* ==== F09FE EF9C:103E F_F09FE */
int near F_F09FE(uint param_1,uint param_2,int param_3)
 
 local_6 = 0;
 local_8 = 0;
 scan_auto_AC();
 F_E4390(5);
 uVar2 = FUN_f000_fa12(0xe405);
 FUN_f000_fa22(0xe405,uVar2);
 local_4 = param_1;
 set_gain(param_1);
 D_08F6 = param_1;
 delay_1000(2);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_08F6 = D_08F6 + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_f000_0b80; }
  local_6 = local_6 + 1;
  delay_10(5);
  set_gain(local_4);
  F_E5677((uint *)(local_8 * 6 + 0x2126),0x40,0x400,(undefined *)0x4e4);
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
  if ((D_0058 <= uVar5) &&
   ((uVar5 != D_0058 || (D_0056 <= *(uint *)(local_8 * 6 + 0x2126))))) break;
  local_8 = local_8 + 1; }
 local_4 = *(uint *)(local_8 * 6 + 0x212a);
LAB_f000_0b80:
 set_gain(local_4);
 D_08F6 = D_08F6 - param_3;
 return local_6;
/* ==== F0B98 EF9C:11D8 F_F0B98 */
int near F_F0B98(uint param_1,uint param_2,int param_3)
 
 local_6 = 0;
 local_8 = 0;
 D_08F9 = '\0';
 F_E4390(1);
 uVar2 = FUN_f000_fa12(0xe405);
 FUN_f000_fa22(0xe405,uVar2);
 local_4 = param_1;
 set_gain(param_1);
 D_08F6 = param_1 + 0xc00;
 delay_1000(1);
 while( true ) {
  start_sampling();
  do {
   iVar3 = sampling_done(); } while (iVar3 == 0);
  clear_sampling_done();
  local_4 = local_4 + param_3;
  D_08F6 = D_08F6 + param_3;
  if (param_2 <= local_4) {
   local_6 = -1;
   local_4 = local_4 - param_3;
   goto LAB_f000_0d46; }
  local_6 = local_6 + 1;
  delay_10(5);
  if ((0x7ff < local_4) && (D_08F9 == '\0')) {
   F_E4390(3);
   uVar2 = FUN_f000_fa12(0xe405);
   FUN_f000_fa22(0xe405,uVar2);
   D_08F9 = '\x01'; }
  set_gain(local_4);
  F_E5677((uint *)(local_8 * 6 + 0x2126),0x40,0x400,(undefined *)0x4e4);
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
  if ((D_0058 <= uVar5) &&
   ((uVar5 != D_0058 || (D_0056 <= *(uint *)(local_8 * 6 + 0x2126))))) break;
  local_8 = local_8 + 1; }
 local_4 = *(uint *)(local_8 * 6 + 0x212a);
LAB_f000_0d46:
 set_gain(local_4);
 D_08F6 = D_08F6 - param_3;
 return local_6;
/* ==== F0D5E EF9C:139E F_F0D5E (no caller found) */
undefined2 F_F0D5E(void)
 return D_08F6;
/* ==== F0D6E EF9C:13AE F_F0D6E */
void near F_F0D6E(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = F_F09FE(0,0xde0,0x60);
 if (iVar1 == -1) {
  iVar1 = F_F0B98(0x200,0xf80,0x60);
  if (iVar1 == -1) {
   set_gain(0xa00);
   F_E4390(3); } }
 return;
/* ==== F0DEA EF9C:142A F_F0DEA */
void F_F0DEA(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 uVar3 = 0xe143;
 set_scan_pattern(0xba);
 iVar1 = F_F068E(0,0xde0,0x40,0x200);
 if (iVar1 == -1) {
  iVar1 = F_F0836(0x200,0xf80,0x40,0x200);
  if (iVar1 == -1) {
   F_F0D6E(); }
  else if (iVar1 == 1) {
   F_E4390(5);
   uVar3 = 0xe405;
   set_gain(0xdff); } }
 uVar2 = FUN_f000_fa12(uVar3);
 FUN_f000_fa22(uVar3,uVar2);
 return;
/* ==== F0E7C EF9C:14BC F_F0E7C (no caller found) */
undefined2 near F_F0E7C(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 average_level((uint *)&D_4E84,0x40,0x200,(undefined *)(u16 *)&target_average);
 if ((D_4E86 == 0) && (D_4E84 < 0x200)) {
  local_4 = 0; }
 else {
  iVar2 = 9;
  local_4 = D_4E84;
  uVar3 = D_4E86;
  do {
   uVar1 = uVar3 & 1;
   uVar3 = uVar3 >> 1;
   local_4 = (uint)(CONCAT12(uVar1 != 0,local_4) >> 1);
   iVar2 = iVar2 + -1; } while (iVar2 != 0); }
 if ((local_4 < 0x70) || (0x90 < local_4)) {
  return 0; }
 return 1;
/* ==== F0F08 EF9C:1548 F_F0F08 */
void F_F0F08(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 uVar1 = F_E9A1A();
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
 uVar1 = F_ED034();
 if (uVar1 == 2) {
  local_6 = ~local_8 & 0xfff;
  local_8 = 0xd3f; }
 D_08FA = F_E9AB2();
 set_AFC(0xfff);
 uVar2 = F_F02E2(local_6,local_8,0x200);
 if ((char)uVar2 == '\x0f') {
  FUN_f000_ffea(local_6,local_8,local_a,0x200); }
 set_AFC(D_08FA);
 return;
/* ==== F101C EF9C:165C F_F101C (no caller found) */
void F_F101C(void)
 
 scan_auto_DC();
 set_sample_clock(0,0x46);
 set_scan_pattern(0xba);
 uVar1 = F_E9A1A();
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
 uVar1 = F_ED034();
 if (uVar1 == 2) {
  local_6 = ~local_8 & 0xfff;
  local_8 = 0xd3f; }
 D_08FA = F_E9AB2();
 set_AFC(0xfff);
 FUN_f000_ffea(local_6,local_8,local_a,0x200);
 set_AFC(D_08FA);
 return;
/* ==== F1144 EF9C:1784 F_F1144 (no caller found) */
void F_F1144(void)
 
 uVar5 = 0x40;
 uVar10 = 0;
 uVar9 = 0;
 uVar8 = 0;
 uVar7 = 0;
 uVar6 = 0;
 scan_auto_DC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 uVar1 = F_E9A1A();
 uVar2 = FUN_f000_fa12(0xe962,uVar5,uVar6,uVar7,uVar8,uVar9,uVar10);
 uVar3 = F_ED034();
 if (uVar3 == 2) {
  uVar2 = ~uVar2 & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    uVar1 = FUN_f000_f9ce(0xeb8e,uVar2,0xc0);
    uVar5 = 0xc0; }
   else {
    uVar1 = FUN_f000_f9ce(0xeb8e,uVar2,0x80);
    uVar5 = 0x80; } }
  else {
   uVar1 = FUN_f000_f9ce(0xeb8e,uVar2,0x60);
   uVar5 = 0x60; } }
 else {
  uVar1 = FUN_f000_f9ce(0xeb8e,uVar2,0x40);
  uVar5 = 0x40; }
 uVar3 = FUN_f000_f9f0(0xeb8e,uVar2,uVar5);
 uVar5 = 2;
 uVar4 = F_ED034();
 uVar2 = uVar3;
 if (uVar4 == 2) {
  uVar2 = ~uVar1 & 0xfff;
  uVar1 = ~uVar3 & 0xfff; }
 D_08FA = F_E9AB2();
 set_AFC(0xfff);
 FUN_f000_ffea(uVar1,uVar2,uVar5,0x200);
 set_AFC(D_08FA);
 return;
/* ==== F128E EF9C:18CE F_F128E */
void F_F128E(void)
 
 uVar5 = 0x40;
 uVar11 = 0;
 uVar10 = 0;
 uVar8 = 0;
 uVar7 = 0;
 uVar6 = 0;
 scan_auto_DC();
 set_sample_clock(0,0x78);
 set_scan_pattern(0xba);
 uVar1 = F_E9A1A();
 uVar2 = FUN_f000_fa12(0xe962,uVar5,uVar6,uVar7,uVar8,uVar10,uVar11);
 uVar3 = F_ED034();
 if (uVar3 == 2) {
  uVar2 = ~uVar2 & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    uVar1 = FUN_f000_f9ce(0xeb8e,uVar2,0x80);
    uVar5 = 0x80; }
   else {
    uVar1 = FUN_f000_f9ce(0xeb8e,uVar2,0x50);
    uVar5 = 0x50; }
   uVar2 = FUN_f000_f9f0(0xeb8e,uVar2,uVar5);
   iVar9 = 2;
   goto LAB_f000_138a; }
  uVar1 = FUN_f000_f9ce(0xeb8e,uVar2,0x30);
  uVar5 = 0x30; }
 else {
  uVar1 = FUN_f000_f9ce(0xeb8e,uVar2,0x20);
  uVar5 = 0x20; }
 uVar2 = FUN_f000_f9f0(0xeb8e,uVar2,uVar5);
 iVar9 = 1;
LAB_f000_138a:
 uVar4 = F_ED034();
 uVar3 = uVar2;
 if (uVar4 == 2) {
  uVar3 = ~uVar1 & 0xfff;
  uVar1 = ~uVar2 & 0xfff; }
 uVar5 = F_F048E(uVar1,uVar3,0x200);
 if ((char)uVar5 == '\x0f') {
  F_F0166(uVar1,uVar3,iVar9,0x200); }
 return;
/* ==== F13E8 EF9C:1A28 F_F13E8 (no caller found) */
void F_F13E8(void)
 
 scan_auto_off();
 F_F68B4(0);
 mode_DC_on();
 set_video_adc_dacs();
 set_sample_clock(1,0x40);
 uVar1 = F_E9A1A();
 local_e = FUN_f000_fa12(0xe962);
 uVar2 = F_ED034();
 if (uVar2 == 2) {
  local_e = ~local_e & 0xfff; }
 if (uVar1 < 0x942) {
  if (uVar1 < 0x369) {
   if (uVar1 < 0x1e3) {
    local_6 = FUN_f000_f9ce(0xeb8e,local_e,0x80);
    uVar3 = 0x80; }
   else {
    local_6 = FUN_f000_f9ce(0xeb8e,local_e,0x50);
    uVar3 = 0x50; }
   local_8 = FUN_f000_f9f0(0xeb8e,local_e,uVar3);
   local_a = 2;
   goto LAB_f000_14ed; }
  local_6 = FUN_f000_f9ce(0xeb8e,local_e,0x30);
  uVar3 = 0x30; }
 else {
  local_6 = FUN_f000_f9ce(0xeb8e,local_e,0x20);
  uVar3 = 0x20; }
 local_8 = FUN_f000_f9f0(0xeb8e,local_e,uVar3);
 local_a = 1;
LAB_f000_14ed:
 uVar1 = F_ED034();
 if (uVar1 == 2) {
  uVar1 = ~local_6;
  local_6 = ~local_8 & 0xfff;
  local_8 = uVar1 & 0xfff; }
 F_F0166(local_6,local_8,local_a,0x200);
 return;
/* ==== F1538 EF9C:1B78 F_F1538 */
void F_F1538(void)
 
 scan_auto_DC();
 F_E429C(0x800);
 uVar1 = F_E9A1A();
 if (uVar1 < 0x2a6) {
  F_E4390(5);
  uVar1 = 0x800; }
 else {
  uVar1 = F_E9A1A();
  if (uVar1 < 0x4c5) {
   F_E4390((byte)D_08FC);
   uVar1 = D_08FE;
   goto LAB_f000_1595; }
  F_E4390(1);
  uVar1 = 0x400; }
LAB_f000_1595:
 set_gain(uVar1);
 delay_1000(1);
 return;
/* ==== F15AA EF9C:1BEA acb_mode3_4 */
void acb_mode3_4(void)
 
 F_F1538();
 F_F0F08();
 F_F0DEA();
 F_F128E();
 F_E44A4();
 uVar1 = FUN_f000_fa12(0xe405);
 FUN_f000_fa22(0xe405,uVar1);
 send_contrast_brightness();
 F_E555C();
 F_E55BC();
 return;
/* ==== F15E6 F15E:0006 F_F15E6 (no caller found) */
void F_F15E6(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&D_4E8A;
 COPYWORDS(7);
 return;
/* ==== F1608 F15E:0028 F_F1608 (no caller found) */
void F_F1608(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&D_4E98;
 COPYWORDS(7);
 return;
/* ==== F162A F15E:004A F_F162A (no caller found) */
void F_F162A(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&D_4EA6;
 COPYWORDS(7);
 return;
/* ==== F164C F15E:006C F_F164C */
void F_F164C(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&D_4EB4;
 COPYWORDS(7);
 return;
/* ==== F166E F15E:008E F_F166E (no caller found) */
void F_F166E(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&D_4EC2;
 COPYWORDS(7);
 return;
/* ==== F1690 F15E:00B0 F_F1690 */
void F_F1690(undefined2 *param_1,undefined2 param_2)
 
 puVar4 = (u16 *)&D_4ED0;
 COPYWORDS(7);
 return;
/* ==== F16B2 F15E:00D2 F_F16B2 (no caller found) */
void __cdecl16far
F_F16B2(u16 param_1,u16 param_2,u16 param_3,u16 param_4,
   u16 param_5,uint param_6)
 if (param_6 < 5) {
  D_4E8A = param_1;
  D_4E8C = param_2;
  D_4E8E = param_3;
  D_4E90 = param_4;
  D_4E92 = param_5;
  D_4E94 = 0x4844;
  D_4E96 = 0x40;
  return; }
 if (((4 < param_6) && (param_6 < 10)) || ((9 < param_6 && (param_6 < 0xf)))) {
  D_4E98 = param_1;
  D_4E9A = param_2;
  D_4E9C = param_3;
  D_4E9E = param_4;
  D_4EA0 = param_5;
  D_4EA2 = 0xde6;
  D_4EA4 = 0x40;
  return; }
 if ((0xe < param_6) && (param_6 < 0x14)) {
  D_4EB4 = param_1;
  D_4EB6 = param_2;
  D_4EB8 = param_3;
  D_4EBA = param_4;
  D_4EBC = param_5;
  D_4EBE = 0xfea;
  D_4EC0 = 0x40;
  return; }
 if ((0x13 < param_6) && (param_6 < 0x19)) {
  D_4EC2 = param_1;
  D_4EC4 = param_2;
  D_4EC6 = param_3;
  D_4EC8 = param_4;
  D_4ECA = param_5;
  D_4ECC = 0xfea;
  D_4ECE = 0x40;
  return; }
 if ((0x18 < param_6) && (param_6 < 0x1e)) {
  D_4ED0 = param_1;
  D_4ED2 = param_2;
  D_4ED4 = param_3;
  D_4ED6 = param_4;
  D_4ED8 = param_5;
  D_4EDA = 0x11ea;
  D_4EDC = 0x40; }
 return;
/* ==== F17DE F15E:01FE F_F17DE (no caller found) */
void near F_F17DE(void)
 
 local_16 = 0;
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(9,0); }
 F_F1608(local_10,0x40);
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
/* ==== F190A F15E:032A F_F190A (no caller found) */
void near F_F190A(void)
 
 local_16 = 0;
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(9,2); }
 F_F1608(local_10,0x40);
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
/* ==== F1A38 F15E:0458 F_F1A38 */
void near F_F1A38(void)
 
 local_16 = 0;
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(9,4); }
 F_F164C(local_10,0x40);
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
/* ==== F1B66 F15E:0586 F_F1B66 */
void near F_F1B66(void)
 
 local_16 = 0;
 local_13 = -1;
 while (local_13 != '\0') {
  local_13 = send_2_words(9,6); }
 F_F1690(local_10,0x40);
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
/* ==== F1CC6 F15E:06E6 cmd_6E_debug_dump */
char cmd_6E_debug_dump(undefined2 param_1,int param_2)
 
 if (param_2 != 1) {
  return '@'; }
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_2_words(8,4); }
 cVar1 = F_EB32A();
 if (cVar1 != '\0') {
  if (cVar1 != '\x01') {
   if ((cVar1 != '\x02') && (cVar1 != '\x03')) goto LAB_f000_1d35;
   F_F1A38(); }
  delay_1000(2);
  F_F1B66();
  cVar1 = delay_1000(2); }
LAB_f000_1d35:
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_2_words(8,0);
  cVar1 = local_3; }
 return cVar1;
/* ==== F1D58 F15E:0778 F_F1D58 (no caller found) */
undefined2 F_F1D58(void)
 return 0x40;
/* ==== F1D64 F1D6:0004 F_F1D64 (no caller found) */
undefined2 __cdecl16near
F_F1D64(uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6)
 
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
/* ==== F1E64 F1D6:0104 F_F1E64 (no caller found) */
void near F_F1E64(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 iVar1 = step_contrast_to_peak(0x180,0xfff,0x40,0x200);
 if (iVar1 == -1) {
  uVar2 = F_ECF4E();
  if ((uVar2 != 0) && (uVar2 = F_ECF4E(), uVar2 < 7)) {
   return; }
  quick_contrast_DC(); }
 return;
/* ==== F1EC8 F1D6:0168 F_F1EC8 (no caller found) */
void F_F1EC8(void)
 scan_auto_DC();
 set_sample_clock(0,0x28);
 set_scan_pattern(0xba);
 F_F1D64(0x180,0xfff,0x40,0x200,0xa800,1);
 return;
/* ==== F1F16 F1D6:01B6 F_F1F16 */
void F_F1F16(void)
 scan_auto_DC();
 F_F1538();
 F_F0F08();
 return;
/* ==== F1F32 F1D6:01D2 F_F1F32 */
void F_F1F32(void)
 
 scan_auto_AC();
 F_F0DEA();
 scan_auto_DC();
 F_F128E();
 F_E44A4();
 uVar1 = F_EFA12();
 F_EFA22(uVar1);
 send_contrast_brightness();
 F_E555C();
 F_E55BC();
 return;
/* ==== F1F74 F1D6:0214 F_F1F74 (no caller found) */
void F_F1F74(void)
 scan_auto_DC();
 set_brightness(0);
 F_F1EC8();
 set_brightness(0x400);
 return;
/* ==== F1F9E F1D6:023E F_F1F9E */
void F_F1F9E(void)
 
 iVar1 = acb_already_good();
 if (iVar1 == 0) {
  quick_contrast_DC(); }
 return;
/* ==== F1FB8 F1FB:0008 F_F1FB8 (no caller found) */
undefined1 near F_F1FB8(void)
 
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x401) || (0xbff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== F1FF6 F1FB:0046 F_F1FF6 (no caller found) */
undefined1 near F_F1FF6(void)
 
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== F2034 F1FB:0084 F_F2034 (no caller found) */
void F_F2034(void)
 
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 local_18 = F_E9A2A();
 uVar7 = 0xe962;
 uVar6 = 0x2080;
 iVar1 = OL_from_working_distance();
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_130 + 0x84));
 F_FB0CC(uVar6,uVar7);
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
 F_E39A4(uVar2,uVar3,local_8,local_a,uVar6,uVar7);
 delay_100(3);
 return;
/* ==== F2208 F1FB:0258 F_F2208 (no caller found) */
void near F_F2208(void)
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 F_E3952(0,0xfff,0xc0,0x200,0xde6,0x40);
 F_F1FB8();
 return;
/* ==== F2264 F1FB:02B4 F_F2264 (no caller found) */
void near F_F2264(void)
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 F_E3952(0x400,0xc00,0x40,0x200,0xfea,0x40);
 F_F1FF6();
 return;
/* ==== F22C0 F1FB:0310 F_F22C0 (no caller found) */
undefined2 near F_F22C0(void)
 
 set_sample_clock(0,0x78);
 set_scan_pattern(0xfc);
 F_E3952(0x200,0xe00,0xc0,0x400,0xfea,0x40);
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x501) || (0xaff < uVar1)) {
  return 0; }
 return 1;
/* ==== F233E F1FB:038E F_F233E (no caller found) */
void near F_F233E(void)
 
 set_sample_clock(0,0x82);
 set_scan_pattern(0xfc);
 local_a = F_E9AB2();
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_8 = local_a - 0x200;
  local_a = local_a + 0x200;
  local_c = 0x60; }
 else {
  local_8 = local_a - 0x180;
  local_a = local_a + 0x180;
  local_c = 0x40; }
 F_E3952(local_8,local_a,local_c,0x400,0x11ea,0x40);
 F_F1FF6();
 return;
/* ==== F23D8 F1FB:0428 F_F23D8 (no caller found) */
/* WARNING: Removing unreachable block (ram,0x000f244d) */
/* WARNING: Removing unreachable block (ram,0x000f2453) */
/* WARNING: Removing unreachable block (ram,0x000f247d) */
/* WARNING: Removing unreachable block (ram,0x000f2482) */
undefined1 near F_F23D8(void)
 
 set_sample_clock(0,0x82);
 set_scan_pattern(0xfc);
 iVar1 = F_E9AB2();
 F_E3952(iVar1 - 0x180,iVar1 + 0x180,0x10,0x400,0x11ea,0x40);
 return 1;
/* ==== F2494 F1FB:04E4 F_F2494 (no caller found) */
void F_F2494(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x48) {
  F_F233E(); }
 else {
  F_F23D8(); }
 return;
/* ==== F24BE F1FB:050E F_F24BE (no caller found) */
void F_F24BE(void)
 F_F2034();
 return;
/* ==== F24CE F1FB:051E F_F24CE (no caller found) */
undefined2 F_F24CE(void)
 
 uVar2 = 0x40;
 local_4 = 0;
 while( true ) {
  if (4 < local_4) {
   return uVar2; }
  cVar1 = F_F2208();
  if (cVar1 != '\0') break;
  uVar2 = move_AFC_offset_into_OL();
  local_4 = local_4 + 1; }
 uVar2 = move_AFC_offset_into_OL();
 return uVar2;
/* ==== F2516 F1FB:0566 F_F2516 (no caller found) */
void F_F2516(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x48) {
  uVar3 = F_F22C0();
  if ((char)uVar3 == '\0') {
   move_AFC_offset_into_OL();
   F_F22C0(); }
  cVar2 = F_F2494();
  if (cVar2 != '\0') {
   return; }
  move_AFC_offset_into_OL();
  F_F22C0(); }
 else {
  cVar2 = F_F2264();
  if (cVar2 == '\0') {
   move_AFC_offset_into_OL();
   F_F2264(); }
  cVar2 = F_F2494();
  if (cVar2 != '\0') {
   return; }
  move_AFC_offset_into_OL();
  F_F2264(); }
 F_F2494();
 return;
/* ==== F2570 F1FB:05C0 F_F2570 (no caller found) */
void F_F2570(void)
 F_F24CE();
 F_F2516();
 return;
/* ==== F2584 F1FB:05D4 auto_focus_BEI_a */
void auto_focus_BEI_a(void)
 
 F_E3DDE();
 uVar2 = F_EA13E();
 if (uVar2 < 6) {
  if (uVar2 < 4) {
   if (uVar2 < 2) {
    if (uVar2 == 0) {
     iVar6 = F_EA17E();
     if (((iVar6 != 1) && (iVar6 = F_EA1BA(), iVar6 != 1)) &&
      (cVar4 = F_EA6D4(), cVar4 != '\x03')) goto LAB_f000_25dd; }
    else {
     iVar6 = F_EA17E();
     if ((iVar6 != 1) && (iVar6 = F_EA1BA(), iVar6 != 1)) {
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
 F_EA6C2((char)uVar2);
 F_EA232();
 cVar5 = SCARRY2((int)(auStackY_96 + 0x80),4);
 cVar4 = (int)(auStackY_96 + 0x84) < 0;
 F_FB0CC(iVar6,uVar2);
 F_FAC8E(-0x6666,0x3e99,iVar6,uVar2);
 if (cVar5 == cVar4) {
  F_EA6C2(0); }
 uVar2 = F_EA318();
 uVar3 = F_EA274();
 if (uVar3 < uVar2) {
  F_EA6C2(0); }
 iVar6 = F_EA1F6();
 if (iVar6 != 0) {
  F_EA6C2(0); }
 uVar2 = F_EA49A();
 if (uVar2 < 6) {
  if (uVar2 == 0xffff) {
   uVar1 = 0xff;
   goto LAB_f000_268b; } }
 else {
  uVar1 = 0;
LAB_f000_268b:
  F_EA6C2(uVar1); }
 scan_auto_AC();
 cVar4 = F_EA6D4();
 if (cVar4 == '\0') {
LAB_f000_26da:
  afd_full_by_mag(); }
 else {
  cVar4 = F_EA6D4();
  if (cVar4 != '\x01') {
   cVar4 = F_EA6D4();
   if (cVar4 == '\x02') {
    afd_medium();
    goto LAB_f000_26e4; }
   cVar4 = F_EA6D4();
   if (cVar4 == '\x03') {
    afd_fine();
    goto LAB_f000_26e4; }
   cVar4 = F_EA6D4();
   if (cVar4 != -1) goto LAB_f000_26da;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_f000_26e4:
 send_AFC();
 F_EA0AE();
 F_EA0F6();
 F_EA11A();
 F_EA0D2();
 return;
/* ==== F2702 F270:0002 F_F2702 (no caller found) */
undefined1 near F_F2702(void)
 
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
 uVar2 = F_ECF4E();
 if (uVar2 == 2) {
  local_9 = 1; }
 return local_9;
/* ==== F27D2 F270:00D2 F_F27D2 (no caller found) */
undefined1 F_F27D2(void)
 
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x401) || (0xbff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== F2810 F270:0110 F_F2810 (no caller found) */
undefined1 F_F2810(void)
 
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x601) || (0x9ff < uVar1)) {
  local_5 = 0; }
 else {
  local_5 = 1; }
 return local_5;
/* ==== F284E F270:014E F_F284E (no caller found) */
void near F_F284E(void)
 set_sample_clock(0,100);
 set_scan_pattern(0);
 F_E3952(0,0xfff,0xc0,0x100,0xde6,0x40);
 F_F27D2();
 return;
/* ==== F28AA F270:01AA F_F28AA (no caller found) */
void near F_F28AA(void)
 set_sample_clock(0,0x3c);
 set_scan_pattern(0xba);
 F_E3952(0,0xfff,0x100,0x200,0xde6,0x40);
 F_F27D2();
 return;
/* ==== F2908 F270:0208 F_F2908 (no caller found) */
void near F_F2908(void)
 set_sample_clock(0,100);
 set_scan_pattern(0);
 F_E3952(0x400,0xc00,0x40,0x100,0xfea,0x40);
 F_F2810();
 return;
/* ==== F2964 F270:0264 F_F2964 (no caller found) */
void near F_F2964(void)
 set_sample_clock(0,100);
 set_scan_pattern(0xba);
 F_E3952(0x400,0xc00,0x40,0x200,0xfea,0x40);
 F_F2810();
 return;
/* ==== F29C2 F270:02C2 F_F29C2 (no caller found) */
undefined2 F_F29C2(void)
 
 set_sample_clock(0,0x78);
 set_scan_pattern(0xfc);
 F_E3952(0x200,0xe00,0xc0,0x400,0xfea,0x40);
 uVar1 = F_E9AB2();
 if ((uVar1 < 0x501) || (0xaff < uVar1)) {
  return 0; }
 return 1;
/* ==== F2A40 F270:0340 F_F2A40 (no caller found) */
void near F_F2A40(void)
 
 set_sample_clock(0,0x82);
 set_scan_pattern(0xfc);
 local_a = F_E9AB2();
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x42) {
  local_8 = local_a - 0x200;
  local_a = local_a + 0x200;
  local_c = 0x60; }
 else {
  local_8 = local_a - 0x180;
  local_a = local_a + 0x180;
  local_c = 0x40; }
 F_E3952(local_8,local_a,local_c,0x400,0x11ea,0x40);
 F_F2810();
 return;
/* ==== F2ADC F270:03DC F_F2ADC (no caller found) */
/* WARNING: Removing unreachable block (ram,0x000f2b51) */
/* WARNING: Removing unreachable block (ram,0x000f2b57) */
/* WARNING: Removing unreachable block (ram,0x000f2b81) */
/* WARNING: Removing unreachable block (ram,0x000f2b86) */
undefined1 F_F2ADC(void)
 
 set_sample_clock(0,200);
 set_scan_pattern(0xba);
 iVar1 = F_E9AB2();
 F_E3952(iVar1 - 0x180,iVar1 + 0x180,0x10,0x200,0x11ea,0x40);
 return 1;
/* ==== F2B98 F270:0498 F_F2B98 (no caller found) */
void F_F2B98(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x48) {
  F_F2A40(); }
 else {
  F_F2ADC(); }
 return;
/* ==== F2BC2 F270:04C2 F_F2BC2 (no caller found) */
void F_F2BC2(void)
 afd_full_by_mag();
 return;
/* ==== F2BD4 F270:04D4 F_F2BD4 (no caller found) */
undefined2 F_F2BD4(void)
 
 uVar3 = 0x40;
 local_4 = 0;
 while( true ) {
  if (4 < local_4) {
   return uVar3; }
  uVar1 = F_E9A7C();
  if (C11(xo_AH,uVar1) < 0x48) {
   cVar2 = F_F28AA(); }
  else {
   cVar2 = F_F284E(); }
  if (cVar2 != '\0') break;
  uVar3 = move_AFC_offset_into_OL();
  local_4 = local_4 + 1; }
 uVar3 = move_AFC_offset_into_OL();
 return uVar3;
/* ==== F2C2A F270:052A F_F2C2A (no caller found) */
void F_F2C2A(void)
 
 uVar1 = F_E9A7C();
 if (C11(xo_AH,uVar1) < 0x48) {
  uVar3 = F_F29C2();
  if ((char)uVar3 == '\0') {
   move_AFC_offset_into_OL();
   F_F29C2(); }
  cVar2 = F_F2B98();
  if (cVar2 != '\0') {
   return; }
  move_AFC_offset_into_OL();
  F_F29C2(); }
 else {
  cVar2 = F_F2908();
  if (cVar2 == '\0') {
   move_AFC_offset_into_OL();
   F_F2964(); }
  cVar2 = F_F2B98();
  if (cVar2 != '\0') {
   return; }
  move_AFC_offset_into_OL();
  F_F2964(); }
 F_F2B98();
 return;
/* ==== F2C88 F270:0588 F_F2C88 (no caller found) */
void F_F2C88(void)
 F_F2BD4();
 F_F2C2A();
 return;
/* ==== F2C9C F270:059C auto_focus_BEI_b */
void auto_focus_BEI_b(void)
 
 F_E3DDE();
 uVar2 = F_EA13E();
 if (uVar2 < 6) {
  if (uVar2 < 4) {
   if (uVar2 < 2) {
    if (uVar2 == 0) {
     iVar6 = F_EA17E();
     if (((iVar6 != 1) && (iVar6 = F_EA1BA(), iVar6 != 1)) &&
      (cVar4 = F_EA6D4(), cVar4 != '\x03')) goto LAB_f000_2cf5; }
    else {
     iVar6 = F_EA17E();
     if ((iVar6 != 1) && (iVar6 = F_EA1BA(), iVar6 != 1)) {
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
 F_EA6C2((char)uVar2);
 F_EA232();
 cVar5 = SCARRY2((int)(auStackY_96 + 0x80),4);
 cVar4 = (int)(auStackY_96 + 0x84) < 0;
 F_FB0CC(iVar6,uVar2);
 F_FAC8E(-0x6666,0x3e99,iVar6,uVar2);
 if (cVar5 == cVar4) {
  F_EA6C2(0); }
 uVar2 = F_EA318();
 uVar3 = F_EA274();
 if (uVar3 < uVar2) {
  F_EA6C2(0); }
 iVar6 = F_EA1F6();
 if (iVar6 != 0) {
  F_EA6C2(0); }
 uVar2 = F_EA49A();
 if (uVar2 < 6) {
  if (uVar2 == 0xffff) {
   uVar1 = 0xff;
   goto LAB_f000_2da3; } }
 else {
  uVar1 = 0;
LAB_f000_2da3:
  F_EA6C2(uVar1); }
 scan_auto_AC();
 cVar4 = F_EA6D4();
 if (cVar4 == '\0') {
LAB_f000_2df2:
  afd_full_by_mag(); }
 else {
  cVar4 = F_EA6D4();
  if (cVar4 != '\x01') {
   cVar4 = F_EA6D4();
   if (cVar4 == '\x02') {
    afd_medium();
    goto LAB_f000_2dfc; }
   cVar4 = F_EA6D4();
   if (cVar4 == '\x03') {
    afd_fine();
    goto LAB_f000_2dfc; }
   cVar4 = F_EA6D4();
   if (cVar4 != -1) goto LAB_f000_2df2;
   afd_wide_search(); } }
 afd_AFC_then_medium();
LAB_f000_2dfc:
 send_AFC();
 F_EA0AE();
 F_EA0F6();
 F_EA11A();
 F_EA0D2();
 return;
/* ==== F2E1A F2E1:000A F_F2E1A (no caller found) */
void F_F2E1A(void)
 D_0900 = 1;
 return;
/* ==== F2E2C F2E1:001C F_F2E2C (no caller found) */
void F_F2E2C(void)
 D_0900 = 0;
 return;
/* ==== F2E3E F2E1:002E F_F2E3E (no caller found) */
undefined1 F_F2E3E(void)
 return D_0900;
/* ==== F2E4E F2E1:003E F_F2E4E (no caller found) */
byte F_F2E4E(void)
 
 vec_FC_off = 0x76;
 vec_FC_seg = 0xe05b;
 bVar1 = in(0xf802);
 out(0xf802,bVar1 & 0xef);
 return bVar1 & 0xef;
/* ==== F2E7A F2E1:006A F_F2E7A (no caller found) */
byte F_F2E7A(void)
 
 bVar1 = in(0xf802);
 out(0xf802,bVar1 | 0x10);
 return bVar1 | 0x10;
/* ==== F2E9D F2E1:008D F_F2E9D */
undefined2 near F_F2E9D(void)
 out(4,9);
 return 9;
/* ==== F2EAE F2E1:009E F_F2EAE (no caller found) */
undefined2 near F_F2EAE(void)
 out(4,0xd);
 return 0xd;
/* ==== F2EBF F2E1:00AF F_F2EBF (no caller found) */
void F_F2EBF(void)
 D_0902 = in(2);
 return;
/* ==== F2ED0 F2E1:00C0 F_F2ED0 */
void F_F2ED0(void)
 D_090C = 0xff;
 D_0904 = 0;
 D_0908 = 0;
 D_090A = 0;
 D_0906 = 1;
 return;
/* ==== F2EF9 F2E1:00E9 F_F2EF9 */
void near F_F2EF9(void)
 
 D_0910 = F_ECFDE();
 uVar2 = F_ED112();
 D_0912 = uVar2 & 0xff;
 F_F2E9D();
 if (D_0910 == 2) {
  if (D_0912 == 0) {
   uVar1 = 0x11; }
  else {
   if (D_0912 != 1) {
    return; }
   uVar1 = 0x88; } }
 else {
  if (D_0910 != 4) {
   return; }
  if (D_0912 == 0) {
   uVar1 = 0xe; }
  else {
   if (D_0912 != 1) {
    return; }
   uVar1 = 0x70; } }
 set_sample_clock(0,uVar1);
 return;
/* ==== F2F62 F2E1:0152 line_scan_block */
void line_scan_block(void)
 
 F_F2EF9();
 uVar1 = F_ED112();
 D_0918 = uVar1 >> 8;
 iVar2 = in(2);
 D_0916 = iVar2 * 2 + 0x8000;
 if ((uint)(D_0906 * 0x10) <= D_0916) {
  for (D_5086 = 3; D_5086 < 0x13; D_5086 = D_5086 + 1) {
   D_0915 = *(char *)(D_0904 + -0x8000);
   ((u8 *)&D_505E)[D_5086] = -1 - D_0915;
   D_0904 = D_0904 + 1; }
  D_505E = 0x6b;
  D_505F = (u8)D_0908;
  D_5060 = (u8)D_090A;
  D_0914 = -1;
  while (D_0914 != '\0') {
   uVar3 = queue_message(0x13,&D_505E);
   D_0914 = (char)uVar3; }
  D_0906 = D_0906 + 1;
  D_090A = D_090A + 1; }
 if (D_090A == 0x28) {
  D_0908 = D_0908 + 1;
  D_090A = 0;
  D_0906 = 1;
  D_0904 = 0;
  do {
   iVar2 = in(2); } while (0x400f < iVar2); }
 if (D_0918 == 0) {
  D_0908 = 0;
  return; }
 if (D_0918 == D_0908) {
  D_0914 = -1;
  while (D_0914 != '\0') {
   D_0914 = send_1_word(2); }
  st_59_line_scan = 2;
  F_F2ED0(); }
 return;
/* ==== F3087 F2E1:0277 F_F3087 (no caller found) */
void F_F3087(void)
 
 for (local_6 = 3; local_6 < 0x13; local_6 = local_6 + 1) {
  ((u8 *)&D_505E)[local_6] = D_090C; }
 D_505E = 0x6b;
 D_505F = (u8)D_0908;
 D_5060 = (u8)D_090A;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = queue_message(0x13,&D_505E);
  local_3 = (char)uVar1; }
 D_090A = D_090A + 1;
 if (D_090A == 0x28) {
  D_0908 = D_0908 + 1;
  D_090A = 0;
  D_090C = D_090C + -10; }
 if (D_0908 == 0x10) {
  local_3 = -1;
  while (local_3 != '\0') {
   local_3 = send_1_word(2); }
  st_59_line_scan = 2;
  F_F2ED0(); }
 return;
/* ==== F3142 F313:0012 F_F3142 */
void near F_F3142(uint *param_1)
 
 local_8 = 0;
 set_sample_clock(0,0x28);
 F_E9C8C();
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
 F_FAE69();
 F_FAE2E();
 F_FAFD0();
 F_FAE04();
 F_FAD23();
 working_distance_fp = local_8;
 D_46C2 = local_8;
 *param_1 = local_8;
 ((uint *)param_1)[1] = local_8;
 return;
/* ==== F322E F313:00FE F_F322E */
ulong near F_F322E(void)
 
 uVar2 = D_46C2;
 iVar1 = working_distance_fp;
 cVar4 = '\0';
 cVar3 = '\0';
 F_FAC8E(0,0x40a0,working_distance_fp,D_46C2);
 if (cVar4 == cVar3) {
  F_FAC8E(0,0x4248,iVar1,uVar2); }
 uVar5 = fp_to_int();
 return uVar5;
/* ==== F32A8 F313:0178 F_F32A8 */
void near F_F32A8(void)
 D_091A = 0;
 D_091C = 0;
 D_091E = 0;
 D_0920 = 0;
 D_0922 = 0;
 return;
/* ==== F32D2 F313:01A2 F_F32D2 */
void near F_F32D2(undefined2 *param_1,undefined2 param_2,int param_3,undefined1 param_4)
 
 if (param_3 - 0x12U < 5) {
          /* WARNING: Switch is manually overridden */
  switch((undefined4)*(u16 *)((param_3 - 0x12U) * 2 + 0x1c5)) {
  case 0xf32ff:
   *(u8 *)(D_091A + 0x5142) = (u8)param_3;
   *(u8 *)(D_091A + 0x5156) = param_4;
   D_091A = D_091A + 1;
   D_517E = D_091A;
   break;
  case 0xf3322:
   *(u8 *)(D_091C + 0x50c6) = (u8)param_3;
   *(u8 *)(D_091C + 0x50da) = param_4;
   D_091C = D_091C + 1;
   D_5102 = D_091C;
   break;
  case 0xf3344:
   *(u8 *)(D_091E + 0x5088) = (u8)param_3;
   ((u8 *)&D_509C)[D_091E] = param_4;
   D_091E = D_091E + 1;
   D_50C4 = D_091E;
   break;
  case 0xf3366:
   *(u8 *)(D_0920 + 0x5104) = (u8)param_3;
   *(u8 *)(D_0920 + 0x5118) = param_4;
   D_0920 = D_0920 + 1;
   D_5140 = D_0920;
   break;
  case 0xf3388:
   *(u8 *)(D_0922 + 0x5180) = (u8)param_3;
   *(u8 *)(D_0922 + 0x5194) = param_4;
   D_0922 = D_0922 + 1;
   D_51BC = D_0922; } }
 *param_1 = local_8;
 param_1[1] = uStack_6;
 param_1[2] = uStack_4;
 return;
/* ==== F33C0 F313:0290 F_F33C0 */
int near F_F33C0(undefined2 *param_1,undefined2 param_2,int param_3)
 
 local_8 = 0;
 local_e = (uint)(byte)local_e;
 for (local_4 = 0; local_4 < 5; local_4 = local_4 + 1) {
  for (local_6 = 0; local_6 < (int)((u16 *)&D_50C4)[local_4 * 0x1f];
    local_6 = local_6 + 1) {
   out(0x12,((u8 *)&D_509C)[local_4 * 0x3e + local_6]);
   delay_100(1);
   F_F3142((uint *)C22(0x40,local_24));
   working_distance_mm((u16 *)C22(unaff_SS,auStackY_132 + 0x82));
   uVar1 = fp_to_int();
   local_a = (int)uVar1;
   if ((int)uVar1 == param_3) {
    local_e = C11(1,(byte)local_e);
    auStack_20[local_8] = ((u8 *)&D_509C)[local_4 * 0x3e + local_6];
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
 F_E9C8C();
 for (local_4 = 100; local_4 < 0xb4; local_4 = local_4 + 1) {
  out(0x12,(u8)local_4);
  delay_100(1);
  F_F3142((uint *)C22(0x40,local_14));
  working_distance_mm((u16 *)C22(unaff_SS,auStackY_12c + 0x82));
  uVar1 = fp_to_int();
  local_6 = (int)uVar1;
  F_F32D2(local_1a,0x40,local_6,(char)local_4); }
 out(0x12,D_509C);
 out(0x10,0x99);
 _m5679 = C11(0x99,D_509C);
 F_ED716(D_509C);
 F_ED738((char)((uint3)_m5679 >> 8));
 F_F3142((uint *)C22(0x40,local_1e));
 uVar1 = F_F322E();
 D_5278 = (byte)uVar1;
 local_c = (uint)D_5279;
 _local_a = C11(1,D_527A);
 local_e = (uint)D_5278;
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x85,(char)local_c); }
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x85,(char)_local_a); }
 local_f = -1;
 while (local_f != '\0') {
  local_f = send_2_words(0x87,(char)local_e); }
 F_F32A8();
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
 out(0x12,D_5279);
 F_F3142((uint *)C22(0x40,local_1c));
 F_F3142((uint *)C22(0x40,local_1c));
 delay_100(1);
 working_distance_mm((u16 *)C22(unaff_SS,auStackY_12e + 0x82));
 uVar1 = fp_to_int();
 local_10 = (int)uVar1;
 if (local_10 != 0x30) {
  for (local_a = 0; local_a < 3; local_a = local_a + 1) {
   F_F33C0((u16 *)&local_18,0x40,local_e);
   if (local_15 != '\0') {
    out(0x12,local_18);
    out(0x10,local_17);
    _m567c = C11(local_17,local_18);
    F_ED716(local_18);
    F_ED738((char)((uint3)_m567c >> 8));
    delay_100(1);
    F_F3142((uint *)C22(0x40,local_20));
    uVar1 = F_F322E();
    D_527B = (byte)uVar1;
    local_6 = (uint)D_527C;
    _local_4 = C11(1,D_527D);
    local_8 = (uint)D_527B;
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
/* ==== F37D4 F313:06A4 F_F37D4 */
void near F_F37D4(void)
 
 iVar1 = request_io_bus();
 if (iVar1 == 1) {
  iVar1 = auto_allowed();
  if (iVar1 == 1) {
   F_E2A68();
   F_F68B4(0);
   io_board_write(0xf3,0x88,'\0',0);
   io_board_write(0xf3,0x84,'\0',0x20);
   delay_100(1); } }
 return;
/* ==== F382E F313:06FE F_F382E */
void near F_F382E(void)
 
 release_io_bus();
 local_3 = -1;
 while (local_3 != '\0') {
  bVar1 = F_F6A94();
  local_3 = send_1_word(bVar1 & 0xf); }
 return;
/* ==== F386A F313:073A F_F386A */
void near F_F386A(void)
 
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
 F_F37D4();
 out(0x10,0x80);
 for (local_4 = 100; local_4 < 200; local_4 = local_4 + 1) {
  out(0x12,(u8)local_4);
  iVar4 = F_F386A();
  set_video_zero(iVar4);
  if (iVar4 == 0x80) break; }
 out(0x12,(u8)local_4);
 out(0x10,0x80);
 _m567f = C11(0x80,(u8)local_4);
 D_527E = F_F386A();
 F_ED6F4((char)((uint3)_m567f >> 8));
 F_ED6D2((char)_m567f);
 uVar1 = D_527E;
 uVar2 = D_527F;
 uVar3 = D_5280;
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x86,uVar3); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x86,uVar2); }
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x87,uVar1); }
 F_F382E();
 local_5 = -1;
 while (local_5 != '\0') {
  local_5 = send_2_words(0x13,2); }
 return;
/* ==== F3A5E F313:092E F_F3A5E */
undefined2 near F_F3A5E(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = F_E9A4A();
  uVar1 = send_2_words(1,(char)uVar1);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== F3A90 F313:0960 F_F3A90 */
void near F_F3A90(void)
 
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
 F_E39A4(uVar2,uVar3,local_8,local_a,uVar5,uVar6);
 F_E3C72();
 return;
/* ==== F3B82 F313:0A52 F_F3B82 (no caller found) */
void near F_F3B82(void)
 
 scan_auto_AC();
 set_sample_clock(0,0x50);
 set_scan_pattern(0xba);
 local_8 = 1;
 iVar1 = F_E9A2A();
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
 F_E39A4(uVar2,uVar3,local_8,local_a,uVar5,uVar6);
 F_E3C72();
 return;
/* ==== F3C74 F313:0B44 svc_1E12_OL_WD */
void svc_1E12_OL_WD(void)
 
 cmd_5201_acb();
 iVar1 = request_io_bus();
 if (iVar1 == 1) {
  iVar1 = auto_allowed();
  if (iVar1 == 1) {
   send_started(0x5304);
   F_F3A90(); } }
 release_io_bus();
 send_OL();
 F_F3A5E();
 send_scan_speed();
 send_finished(0x5302);
 return;
/* ==== F3CD8 F3CD:0008 F_F3CD8 */
void near F_F3CD8(uint param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)param_1);
  D_532E = param_1; }
 return;
/* ==== F3D10 F3CD:0040 F_F3D10 */
void near F_F3D10(uint param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((char)param_1);
  D_5330 = param_1; }
 return;
/* ==== F3D48 F3CD:0078 F_F3D48 */
void near F_F3D48(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x10,4,(u8)param_1,0); }
 return;
/* ==== F3D7E F3CD:00AE F_F3D7E */
void near F_F3D7E(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(0x10,2,(u8)param_1,0); }
 return;
/* ==== F3DB4 F3CD:00E4 F_F3DB4 */
undefined2 near F_F3DB4(void)
 
 uVar1 = 0x40;
 local_3 = -1;
 while (local_3 != '\0') {
  uVar1 = send_2_words(0x11,4);
  local_3 = (char)uVar1; }
 return uVar1;
/* ==== F3DE4 F3CD:0114 F_F3DE4 */
undefined2 near F_F3DE4(void)
 return D_532A;
/* ==== F3DF4 F3CD:0124 F_F3DF4 */
undefined2 near F_F3DF4(void)
 return D_532C;
/* ==== F3E04 F3CD:0134 F_F3E04 */
void near F_F3E04(void)
 
 F_F3CD8(0xff);
 F_F3D10(0xff);
 local_4 = 0x800;
 do {
  bVar1 = local_4 != 0;
  local_4 = local_4 + -1; } while (bVar1);
 receive_message(0x405282);
 return;
/* ==== F3E3E F3CD:016E F_F3E3E */
undefined2 near F_F3E3E(void)
 
 uVar1 = F_F3DF4();
 uVar2 = F_F3DE4();
 if (uVar2 < uVar1) {
  return 0; }
 return 1;
/* ==== F3E5E F3CD:018E F_F3E5E */
void near F_F3E5E(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word((u8)param_1); }
 F_EE0BC(0xfe,0xe05b,0xfa);
 do {
  receive_message(0x405282);
  if (D_52C2 == 0x4702) break;
  iVar2 = F_EE0AC(); } while (iVar2 != 0);
 F_EE13C();
 delay_1000(7);
 cVar1 = F_ED9E6();
 if (cVar1 != '\0') {
  F_EE100(8,0xe05b); }
 local_6 = 0x800;
 while (local_6 != 0) {
  receive_message(0x405282);
  local_6 = local_6 + -1; }
 return;
/* ==== F3F0A F3CD:023A F_F3F0A */
void near F_F3F0A(undefined2 param_1)
 
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_1_word(2); }
 local_3 = -1;
 while (local_3 != '\0') {
  local_3 = send_4_words(1,(u8)param_1,(char)D_532E,(char)D_5330); }
 return;
/* ==== F3F5A F3CD:028A F_F3F5A */
undefined4 near F_F3F5A(int param_1)
 
 bVar4 = &uStack0000 == (u8 *)0x8;
 piVar3 = (int *)&D_02AA;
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
 D_532E = local_6;
 D_5330 = local_4;
 return C22(local_4,local_6);
/* ==== F402A F3CD:035A F_F402A */
uint near F_F402A(uint param_1,uint param_2)
 
 uVar2 = 0;
 D_532E = param_1;
 fp_load_int();
 F_FAFD0();
 uVar1 = F_FAEE8();
 D_532C = (int)uVar1;
 D_532A = 0;
 for (; param_2 <= param_1; param_1 = param_1 - 1) {
  F_F3CD8(param_1);
  param_1 = 0x40;
  uVar2 = 0x52;
  receive_message(0x405282);
  while ((D_52C2 >> 8 != 0x62 && ((param_1 | 0x8200) != D_52C2))) {
   iVar3 = 0x40;
   param_1 = 0x5282;
   uVar2 = 0xf9;
   receive_message(0x405282);
   if (iVar3 == 0) break;
   if (D_52C2 == 0x1e11) goto LAB_f000_409e; }
  if (D_52C2 >> 8 == 0x62) {
LAB_f000_40cb:
   D_532A = D_52C2 & 0xff;
   if (D_532C - 6U <= D_532A) {
    uVar2 = 1;
    break; } }
  else if ((param_1 | 0x8200) == D_52C2) {
   for (iVar3 = 0x100; (D_52C2 >> 8 != 0x62 && (iVar3 != 0)); iVar3 = iVar3 + -1) {
    iVar3 = 0x40;
    param_1 = 0x5282;
    uVar2 = 0xf9;
    receive_message(0x405282);
    if (D_52C2 == 0x1e11) goto LAB_f000_409e; }
   if (D_52C2 >> 8 == 0x62) goto LAB_f000_40cb; }
  if ((D_532C - D_532A < 0x29) || (param_1 < 5)) {
   if ((0x14 < D_532C - D_532A) && (3 < param_1)) {
    param_1 = param_1 - 1; } }
  else {
   param_1 = param_1 - 2; }
  if (D_532E == 0) break; }
LAB_f000_416d:
 D_532E = param_1;
 return C11((char)(param_1 >> 8),uVar2);
LAB_f000_409e:
 F_F3DB4();
 uVar2 = 0xff;
 goto LAB_f000_416d;
/* ==== F417C F3CD:04AC F_F417C */
uint near F_F417C(uint param_1,uint param_2)
 
 uVar2 = 0;
 D_5330 = param_1;
 fp_load_int();
 F_FAFD0();
 uVar1 = F_FAEE8();
 D_532C = (uint)uVar1;
 D_532A = 0;
 for (; param_2 <= param_1; param_1 = param_1 - 1) {
  F_F3D10(param_1);
  param_1 = 0x40;
  uVar2 = 0x52;
  receive_message(0x405282);
  while ((D_52C2 >> 8 != 0x62 && ((param_1 | 0x8300) != D_52C2))) {
   iVar3 = 0x40;
   param_1 = 0x5282;
   uVar2 = 0xf9;
   receive_message(0x405282);
   if (iVar3 == 0) break;
   if (D_52C2 == 0x1e11) goto LAB_f000_41f0; }
  if (D_52C2 >> 8 == 0x62) {
LAB_f000_421d:
   D_532A = D_52C2 & 0xff;
   if (D_532C <= D_532A) {
    uVar2 = 1;
    break; } }
  else if ((param_1 | 0x8300) == D_52C2) {
   for (iVar3 = 0x100; (D_52C2 >> 8 != 0x62 && (iVar3 != 0)); iVar3 = iVar3 + -1) {
    iVar3 = 0x40;
    param_1 = 0x5282;
    uVar2 = 0xf9;
    receive_message(0x405282);
    if (D_52C2 == 0x1e11) goto LAB_f000_41f0; }
   if (D_52C2 >> 8 == 0x62) goto LAB_f000_421d; }
  if ((D_532C - D_532A < 0x29) || (param_1 < 5)) {
   if ((0x14 < D_532C - D_532A) && (3 < param_1)) {
    param_1 = param_1 - 1; } }
  else {
   param_1 = param_1 - 2; }
  if (D_5330 == 0) break; }
LAB_f000_42b9:
 D_5330 = param_1;
 return C11((char)(param_1 >> 8),uVar2);
LAB_f000_41f0:
 F_F3DB4();
 uVar2 = 0xff;
 goto LAB_f000_42b9;
/* ==== F42C8 F3CD:05F8 svc_1E10_gun_bias */
void svc_1E10_gun_bias(uint param_1)
 
 F_F3D48(param_1);
 uVar1 = param_1 >> 8;
 uVar4 = F_F3F5A(uVar1);
 F_F3E5E(uVar1);
 local_c = (uint)uVar4;
 uVar2 = F_F402A(local_c,0);
 local_a = (uint)((ulong)uVar4 >> 0x10);
 if ((char)uVar2 == '\0') {
  uVar2 = F_F417C(local_a,0);
  if ((char)uVar2 == '\0') {
   F_F3E04(); } }
 else if (((char)uVar2 == '\x01') && (uVar3 = F_F3E3E(), (char)uVar3 == '\0')) {
  F_F417C(local_a,0); }
 F_F3F0A(uVar1);
 F_F3D7E(param_1);
 return;
/* ==== F4378 F437:0008 F_F4378 */
void F_F4378(void)
 D_0924 = 0;
 return;
/* ==== F438A F437:001A F_F438A */
void F_F438A(void)
 D_0926 = F_E9A3A();
 D_0928 = F_E9A5A();
 return;
/* ==== F43A6 F437:0036 F_F43A6 */
undefined4 near F_F43A6(void)
 return C22(D_0928,D_0926);
/* ==== F43CA F437:005A stig_X_wobble */
undefined4 stig_X_wobble(void)
 
 local_9 = -1;
 uVar4 = F_F43A6();
 uVar2 = F_E74D6((uint)uVar4);
 iVar3 = F_EE0AC();
 if (iVar3 == 0) {
  cVar1 = (char)uVar2;
  if (D_0924 < 0x5b) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB5DA(0x300,0);
   uVar2 = F_FB441(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((D_0924 < 0xb5) && (0x5a < D_0924)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB5DA(0x300,0);
   uVar2 = F_FB441(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((D_0924 < 0x10f) && (0xb4 < D_0924)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB5DA(0x300,0);
   uVar2 = F_FB441(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  if ((D_0924 < 0x168) && (0x10e < D_0924)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB5DA(0x300,0);
   uVar2 = F_FB441(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  iVar3 = F_ECE10();
  if ((iVar3 == 0x1500) && (D_0924 == 0)) {
   uVar4 = F_F43A6();
   local_4 = (char)uVar4;
   F_EE13C(); }
  D_0924 = D_0924 + 0x14;
  if (0x167 < D_0924) {
   D_0924 = 0; }
  while (local_9 != '\0') {
   local_9 = send_2_words(0,local_4); }
  iVar3 = 8; }
 else {
  iVar3 = F_EE0AC();
  iVar3 = iVar3 + -1; }
 F_EE09A(iVar3);
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== F458A F437:021A stig_Y_wobble */
undefined4 stig_Y_wobble(void)
 
 local_9 = -1;
 uVar4 = F_F43A6();
 uVar2 = F_E74D6((uint)((ulong)uVar4 >> 0x10));
 iVar3 = F_EE0AC();
 if (iVar3 == 0) {
  cVar1 = (char)uVar2;
  if (D_0924 < 0x5b) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB5DA(0x300,0);
   uVar2 = F_FB441(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((D_0924 < 0xb5) && (0x5a < D_0924)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB5DA(0x300,0);
   uVar2 = F_FB441(uVar2,iVar3);
   local_4 = cVar1 + (char)uVar2; }
  if ((D_0924 < 0x10f) && (0xb4 < D_0924)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB5DA(0x300,0);
   uVar2 = F_FB441(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  if ((D_0924 < 0x168) && (0x10e < D_0924)) {
   iVar3 = 0;
   uVar2 = 10000;
   F_FB5DA(0x300,0);
   uVar2 = F_FB441(uVar2,iVar3);
   local_4 = cVar1 - (char)uVar2; }
  iVar3 = F_ECE10();
  if ((iVar3 == 0x1600) && (D_0924 == 0)) {
   uVar4 = F_F43A6();
   local_4 = (char)((ulong)uVar4 >> 0x10);
   F_EE13C(); }
  D_0924 = D_0924 + 0x14;
  if (0x167 < D_0924) {
   D_0924 = 0; }
  while (local_9 != '\0') {
   local_9 = send_2_words(0,local_4); }
  iVar3 = 8; }
 else {
  iVar3 = F_EE0AC();
  iVar3 = iVar3 + -1; }
 F_EE09A(iVar3);
 out(0xf800,0x20);
 return C22(in_DX,in_AX);
/* ==== F4D46 F4D4:0006 F_F4D46 (no caller found) */
void F_F4D46(undefined1 param_1,uint param_2,undefined1 param_3)
 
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
/* ==== F4DF6 F4D4:00B6 F_F4DF6 */
void F_F4DF6(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x53c4) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x8b;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4E7A F4E7:000A F_F4E7A (no caller found) */
void F_F4E7A(undefined1 param_1,uint param_2,undefined1 param_3)
 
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
/* ==== F4F2A F4E7:00BA F_F4F2A */
void F_F4F2A(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x5364) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x8a;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F4FAE F4FA:000E F_F4FAE (no caller found) */
void F_F4FAE(undefined1 param_1,uint param_2,undefined1 param_3)
 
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
/* ==== F505E F4FA:00BE F_F505E */
void F_F505E(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x5394) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x89;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F50E2 F50E:0002 F_F50E2 (no caller found) */
void F_F50E2(undefined1 param_1,uint param_2,undefined1 param_3)
 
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
/* ==== F5192 F50E:00B2 F_F5192 */
void F_F5192(undefined1 param_1,uint param_2,undefined1 param_3)
 
 iVar1 = (int)(param_2 & 0xff) >> 4;
 if ((((byte)param_2 & 0xf) < 4) && ((byte)iVar1 < 6)) {
  *(u16 *)(iVar1 * 8 + (uint)((byte)param_2 & 0xf) * 2 + 0x5334) =
    C11(param_2._1_1_,param_3);
  uStack0005 = 0x88;
  for (local_5 = 0; local_5 < 5; local_5 = local_5 + 1) {
   auStack_a[local_5] = (&param_1)[local_5]; } }
 return;
/* ==== F5216 F521:0006 F_F5216 (no caller found) */
void F_F5216(void)
 
 if (((in_stack_00000044 == 0x1e04) && (OL < 0x735)) && (0x6b7 < OL)) {
  D_0932 = OL - 0x6f3;
  F_F8EBA();
  F_F5282(); }
 return;
/* ==== F524C F521:003C F_F524C */
void F_F524C(void)
 
 if (((in_stack_00000044 == 0x1e04) && (OL < 0x735)) && (0x6b7 < OL)) {
  D_0932 = OL - 0x6f3;
  F_F902D();
  F_F53DC(); }
 return;
/* ==== F5282 F528:0002 F_F5282 (no caller found) */
void F_F5282(void)
 
 F_FB0E8();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 F_F8B1A();
 F_F5624();
 F_F5536();
 F_F8090();
 F_F81D2();
 return;
/* ==== F5306 F528:0086 F_F5306 (no caller found) */
void F_F5306(void)
 
 F_FB0E8();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 return;
/* ==== F5371 F528:00F1 F_F5371 (no caller found) */
void F_F5371(void)
 
 F_FB0E8();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 return;
/* ==== F53DC F528:015C F_F53DC */
void F_F53DC(void)
 
 F_FB0E8();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 F_F8D18();
 F_F56BA();
 F_F55F9();
 F_F8148();
 F_F868A();
 return;
/* ==== F5460 F528:01E0 F_F5460 (no caller found) */
void F_F5460(void)
 
 F_FB0E8();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 focus_distance = local_6 + 0x1e;
 return;
/* ==== F54CB F528:024B F_F54CB */
void F_F54CB(void)
 
 F_FB0E8();
 uVar2 = fp_to_int();
 local_6 = 0x100;
 for (local_4 = 0x80; local_4 != 0; local_4 = local_4 >> 1) {
  uVar1 = local_4;
  if (*(uint *)(local_6 * 2 + 0x206) <= (uint)uVar2) {
   uVar1 = -local_4; }
  local_6 = local_6 + uVar1; }
 return;
/* ==== F5536 F553:0006 F_F5536 */
void F_F5536(void)
 
 bVar1 = D_092A;
 local_3 = D_54F8 & 0xf;
 if (local_3 == 0) {
  local_3 = 4; }
 local_3 = local_3 - 1;
 io_board_write(0xf3,0x8d,-0x54,*(uint *)((uint)D_092A * 8 + (uint)local_3 * 2 + 0x5334));
 io_board_write(0xf3,0x8c,-0x54,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x5364));
 io_board_write(0xf3,0x91,-0x50,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x5394));
 io_board_write(0xf3,0x90,-0x50,*(uint *)((uint)bVar1 * 8 + (uint)local_3 * 2 + 0x53c4));
 return;
/* ==== F55F9 F553:00C9 F_F55F9 */
void F_F55F9(void)
 return;
/* ==== F5624 F562:0004 F_F5624 */
void F_F5624(void)
 
 local_3 = D_54F8 & 0xf;
 if (local_3 == 0) {
  local_3 = 4; }
 local_3 = local_3 - 1;
 if (local_3 < 4) {
  io_board_write(0xf1,0x58,'\0',(uint)*(byte *)(local_3 + 0x54e6));
  io_board_write(0xf1,0x59,'\0',(uint)*(byte *)(local_3 + 0x54ea));
  io_board_write(0xf1,0x54,'\0',(uint)*(byte *)(local_3 + 0x54ee));
  io_board_write(0xf1,0x55,'\0',(uint)*(byte *)(local_3 + 0x54f2)); }
 return;
/* ==== F56BA F562:009A F_F56BA */
void F_F56BA(void)
 return;
/* ==== F56E4 F56E:0004 F_F56E4 (no caller found) */
void F_F56E4(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54f2) = param_2._1_1_;
  io_board_write(0xf1,0x55,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x54f2)); }
 return;
/* ==== F573B F56E:005B F_F573B */
void F_F573B(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54f2) = param_2._1_1_; }
 return;
/* ==== F577E F577:000E F_F577E (no caller found) */
void F_F577E(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54ea) = param_2._1_1_;
  io_board_write(0xf1,0x59,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x54ea)); }
 return;
/* ==== F57D5 F577:0065 F_F57D5 */
void F_F57D5(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54ea) = param_2._1_1_; }
 return;
/* ==== F5818 F581:0008 F_F5818 (no caller found) */
void F_F5818(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54ee) = param_2._1_1_;
  io_board_write(0xf1,0x54,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x54ee)); }
 return;
/* ==== F586F F581:005F F_F586F */
void F_F586F(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54ee) = param_2._1_1_; }
 return;
/* ==== F58B2 F58B:0002 F_F58B2 (no caller found) */
void F_F58B2(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54e6) = param_2._1_1_;
  io_board_write(0xf1,0x58,'\0',(uint)*(byte *)((param_2 & 0xff) + 0x54e6)); }
 return;
/* ==== F5909 F58B:0059 F_F5909 */
void F_F5909(undefined2 param_1,uint param_2)
 if ((byte)param_2 < 4) {
  *(u8 *)((param_2 & 0xff) + 0x54e6) = param_2._1_1_; }
 return;
/* ==== F594C F594:000C F_F594C (no caller found) */
void F_F594C(undefined2 param_1,uint param_2)
 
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
    uVar7 = F_FB5DA(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x11c);
    iVar4 = (uint)uVar7 - *puVar1;
    iVar6 = ((int)((ulong)uVar7 >> 0x10) - *(int *)((uint)local_8[3] * 4 + 0x11e)) -
        (uint)((uint)uVar7 < *puVar1); }
   else {
    uVar7 = F_FB5DA(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x11c);
    iVar4 = (uint)uVar7 + *puVar1;
    iVar6 = (int)((ulong)uVar7 >> 0x10) + *(int *)((uint)local_8[3] * 4 + 0x11e) +
        (uint)CARRY2((uint)uVar7,*puVar1); }
   uVar5 = (uint)local_9;
   local_16[uVar5 * 2] = iVar4;
   local_16[uVar5 * 2 + 1] = iVar6;
   F_FB5FC();
   F_FB542();
   OL = local_16[(uint)local_9 * 2] + D_0932;
   F_F8EBA();
   uVar5 = F_F5371();
   auStack_20[local_9] = uVar5;
   if (auStack_20[local_9] < uVar2) {
    auStack_20[local_9] = uVar2 - auStack_20[local_9]; }
   else {
    auStack_20[local_9] = auStack_20[local_9] + uVar3 * -10; }
   if (auStack_20[local_9] < local_22) {
    local_22 = auStack_20[local_9];
    auStack_20[3] = local_16[(uint)local_9 * 2];
    local_18 = local_16[(uint)local_9 * 2 + 1]; } }
  OL = auStack_20[3] + D_0932;
  F_F8EBA();
  F_F5282();
  F_F5624();
  F_F5536();
  F_F81D2();
  F_F8090();
  F_F5282();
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
    uVar7 = F_FB5DA(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x11c);
    iVar4 = (uint)uVar7 - *puVar1;
    iVar6 = ((int)((ulong)uVar7 >> 0x10) - *(int *)((uint)local_8[3] * 4 + 0x11e)) -
        (uint)((uint)uVar7 < *puVar1); }
   else {
    uVar7 = F_FB5DA(10,0);
    puVar1 = (uint *)((uint)local_8[3] * 4 + 0x11c);
    iVar4 = (uint)uVar7 + *puVar1;
    iVar6 = (int)((ulong)uVar7 >> 0x10) + *(int *)((uint)local_8[3] * 4 + 0x11e) +
        (uint)CARRY2((uint)uVar7,*puVar1); }
   uVar5 = (uint)local_9;
   local_16[uVar5 * 2] = iVar4;
   local_16[uVar5 * 2 + 1] = iVar6;
   F_FB5FC();
   F_FB542();
   OL = local_16[(uint)local_9 * 2] + D_0932;
   F_F902D();
   uVar5 = F_F54CB();
   auStack_20[local_9] = uVar5;
   if (auStack_20[local_9] < uVar2) {
    auStack_20[local_9] = uVar2 - auStack_20[local_9]; }
   else {
    auStack_20[local_9] = auStack_20[local_9] + uVar3 * -10; }
   if (auStack_20[local_9] < local_22) {
    local_22 = auStack_20[local_9];
    auStack_20[3] = local_16[(uint)local_9 * 2];
    local_18 = local_16[(uint)local_9 * 2 + 1]; } }
  OL = auStack_20[3] + D_0932;
  F_F902D();
  F_F53DC();
  F_F56BA();
  F_F55F9();
  F_F868A();
  F_F8148();
  F_F53DC(); }
 return;
/* ==== F5E6A F5E6:000A F_F5E6A (no caller found) */
void F_F5E6A(undefined2 param_1,undefined2 param_2)
 
 if (param_1._1_1_ == '\x06') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 7) && ((byte)iVar2 < 8)) {
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x53f4) = in_stack_00000048;
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x53f6) = in_stack_0000004a;
   D_0930 = 0xff; } }
 if (param_1._1_1_ == '\a') {
  if (((param_2._1_1_ & 0xf) < 7) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 8)) {
   D_0930 = param_2._1_1_; } }
 if ((param_1._1_1_ == '\b') && (D_0930 != 0xff)) {
  *(u16 *)
  (((int)(uint)D_0930 >> 4) * 0x1c + (uint)(D_0930 & 0xf) * 4 + 0x53f4) =
    stig_X;
  *(u16 *)
  (((int)(uint)D_0930 >> 4) * 0x1c + (uint)(D_0930 & 0xf) * 4 + 0x53f6) =
    stig_Y;
  D_092C = stig_X;
  D_092E = stig_Y;
  D_0930 = 0xff; }
 return;
/* ==== F5F84 F5E6:0124 F_F5F84 */
void F_F5F84(undefined2 param_1,undefined2 param_2)
 
 if (param_1._1_1_ == '\x06') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 7) && ((byte)iVar2 < 8)) {
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x53f4) = in_stack_00000048;
   *(u16 *)(iVar2 * 0x1c + (uint)bVar1 * 4 + 0x53f6) = in_stack_0000004a;
   D_0930 = 0xff; } }
 if (param_1._1_1_ == '\a') {
  if (((param_2._1_1_ & 0xf) < 7) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 8)) {
   D_0930 = param_2._1_1_; } }
 if ((param_1._1_1_ == '\b') && (D_0930 != 0xff)) {
  *(u16 *)
  (((int)(uint)D_0930 >> 4) * 0x1c + (uint)(D_0930 & 0xf) * 4 + 0x53f4) =
    stig_X;
  *(u16 *)
  (((int)(uint)D_0930 >> 4) * 0x1c + (uint)(D_0930 & 0xf) * 4 + 0x53f6) =
    stig_Y;
  D_092C = stig_X;
  D_092E = stig_Y;
  D_0930 = 0xff; }
 return;
/* ==== F609E F609:000E F_F609E (no caller found) */
void __cdecl16far
F_F609E(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 if (param_1._1_1_ == '\x03') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 3) && ((byte)iVar2 < 3)) {
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x54d4) = param_3._1_1_;
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x54d5) = param_4._1_1_;
   D_0931 = 0xff; } }
 if (param_1._1_1_ == '\x04') {
  if (((param_2._1_1_ & 0xf) < 3) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 3)) {
   D_0931 = param_2._1_1_; } }
 if ((param_1._1_1_ == '\x05') && (D_0931 != 0xff)) {
  *(u8 *)(((int)(uint)D_0931 >> 4) * 6 + (uint)(D_0931 & 0xf) * 2 + 0x54d4)
    = D_0183;
  *(u8 *)(((int)(uint)D_0931 >> 4) * 6 + (uint)(D_0931 & 0xf) * 2 + 0x54d5)
    = D_0184;
  D_0931 = 0xff; }
 return;
/* ==== F61A1 F609:0111 F_F61A1 */
void __cdecl16far
F_F61A1(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 if (param_1._1_1_ == '\x03') {
  bVar1 = param_2._1_1_ & 0xf;
  iVar2 = (int)(uint)param_2._1_1_ >> 4;
  if ((bVar1 < 3) && ((byte)iVar2 < 3)) {
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x54d4) = param_3._1_1_;
   *(u8 *)(iVar2 * 6 + (uint)bVar1 * 2 + 0x54d5) = param_4._1_1_;
   D_0931 = 0xff; } }
 if (param_1._1_1_ == '\x04') {
  if (((param_2._1_1_ & 0xf) < 3) && ((byte)((int)(uint)param_2._1_1_ >> 4) < 3)) {
   D_0931 = param_2._1_1_; } }
 if ((param_1._1_1_ == '\x05') && (D_0931 != 0xff)) {
  *(u8 *)(((int)(uint)D_0931 >> 4) * 6 + (uint)(D_0931 & 0xf) * 2 + 0x54d4)
    = D_0183;
  *(u8 *)(((int)(uint)D_0931 >> 4) * 6 + (uint)(D_0931 & 0xf) * 2 + 0x54d5)
    = D_0184;
  D_0931 = 0xff; }
 return;
/* ==== F62A4 F62A:0004 F_F62A4 (no caller found) */
void F_F62A4(char param_1)
 if (param_1 == '\0') {
  D_46BD = D_46BD | 0x80;
  io_board_write(0xf2,0xa0,'\0',(uint)D_46BD); }
 if (param_1 == '\x01') {
  D_46BD = D_46BD & 0x7f;
  io_board_write(0xf2,0xa0,'\0',(uint)D_46BD); }
 return;
/* ==== F62F4 F62A:0054 F_F62F4 */
void F_F62F4(char param_1)
 if (param_1 == '\0') {
  D_46BD = D_46BD | 0x80; }
 if (param_1 == '\x01') {
  D_46BD = D_46BD & 0x7f; }
 return;
/* ==== F6316 F631:0006 F_F6316 (no caller found) */
void F_F6316(byte param_1)
 if (param_1 < 8) {
  D_018D = D_018D & 0x80 | param_1;
  io_board_write(0xf2,0xb0,'\0',(uint)D_018D); }
 else if ((0x7f < param_1) || (param_1 < 0x88)) {
  D_018D = D_018D & 0x80 | param_1 & 0x7f; }
 return;
/* ==== F6371 F631:0061 F_F6371 */
void F_F6371(byte param_1)
 
 if (7 < param_1) {
  if ((param_1 < 0x80) && (0x87 < param_1)) {
   return; }
  param_1 = param_1 & 0x7f; }
 local_3 = D_018D & 0x80;
 D_018D = local_3 | param_1;
 return;
/* ==== F63B2 F63B:0002 F_F63B2 (no caller found) */
void F_F63B2(char param_1)
 if (param_1 == '\0') {
  D_018D = D_018D | 0x80;
  io_board_write(0xf2,0xb0,'\0',(uint)D_018D); }
 if (param_1 == '\x01') {
  D_018D = D_018D & 0x7f;
  io_board_write(0xf2,0xb0,'\0',(uint)D_018D); }
 return;
/* ==== F6402 F63B:0052 F_F6402 */
void F_F6402(char param_1)
 if (param_1 == '\0') {
  D_018D = D_018D | 0x80; }
 if (param_1 == '\x01') {
  D_018D = D_018D & 0x7f; }
 return;
/* ==== F6424 F642:0004 F_F6424 (no caller found) */
void F_F6424(byte param_1)
 
 if (param_1 < 0x10) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_6 = D_0166;
    local_4 = D_0168; }
   else {
    local_6 = brightness;
    local_4 = contrast; }
   F_F91A0(local_4,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8));
   io_board_write(0xf2,0xa4,'\0',~(uint)local_8);
   io_board_write(0xf2,0xa8,'\0',~(uint)local_7);
   local_4 = 0x400;
   local_9 = 0; }
  else {
   if (param_1 == 2) {
    F_F63B2('\0');
    local_9 = 2;
    local_4 = D_016E;
    local_6 = D_016C; }
   if (param_1 == 3) {
    F_F63B2('\0');
    local_9 = 3;
    local_4 = D_0172;
    local_6 = D_0170; }
   if (param_1 == 4) {
    F_F63B2('\x01');
    local_9 = 3;
    local_4 = D_018E;
    local_6 = D_0190; }
   if (param_1 == 5) {
    local_9 = D_46BD;
    send_2_words(2,0); }
   if (param_1 == 6) {
    local_9 = D_46BD;
    send_2_words(2,1); }
   if (((6 < param_1) && (param_1 < 0xc)) && (param_1 != 8)) {
    local_9 = 1;
    local_4 = D_0176;
    local_6 = D_0174;
    F_F91A0(D_0176,(byte *)C22(unaff_SS,&local_7),
        (byte *)C22(unaff_SS,&local_8));
    io_board_write(0xf2,0xb4,'\0',~(uint)local_8);
    io_board_write(0xf2,0xb8,'\0',~(uint)local_7);
    local_4 = 0x400; } } }
 else if (param_1 < 0x17) {
  if ((param_1 != 0x16) && (param_1 != 0x14)) {
   local_4 = D_0176;
   F_F91A0(D_0176,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8))
   ;
   io_board_write(0xf2,0xb4,'\0',~(uint)local_8);
   io_board_write(0xf2,0xb8,'\0',~(uint)local_7); }
  local_9 = 1;
  local_6 = D_0174;
  local_4 = 0x400;
  io_board_write(0xf2,200,'\0',0);
  io_board_write(0xf2,200,'\0',param_1 & 7 | 0x80); }
 if ((param_1 < 0x10) && (0xf < D_0187)) {
  local_4 = 0;
  F_F91A0(0,(byte *)C22(unaff_SS,&local_7),(byte *)C22(unaff_SS,&local_8));
  io_board_write(0xf2,0xb4,'\0',~(uint)local_8);
  io_board_write(0xf2,0xb8,'\0',~(uint)local_7);
  io_board_write(0xf2,200,'\0',0); }
 D_46BD = D_46BD & 0xfc | local_9;
 io_board_write(0xf2,0xa0,'\0',(uint)D_46BD);
 io_board_write(0xf2,0xad,-0x40,local_6);
 io_board_write(0xf2,0xac,-0x40,local_4);
 D_0187 = param_1;
 send_1_word(param_1 | 0x80);
 return;
/* ==== F6713 F642:02F3 F_F6713 */
void F_F6713(byte param_1)
 
 if (param_1 < 0x10) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_6 = D_0166;
    local_4 = D_0168; }
   else {
    local_6 = brightness;
    local_4 = contrast; }
   F_F91A0(local_4,(u8 *)C22(unaff_SS,&local_7),
       (u8 *)C22(unaff_SS,&local_8));
   local_9 = 0; }
  else {
   if (param_1 == 2) {
    F_F6402('\0');
    local_9 = 2;
    local_4 = D_016E;
    local_6 = D_016C; }
   if (param_1 == 3) {
    F_F6402('\0');
    local_9 = 3;
    local_4 = D_0172;
    local_6 = D_0170; }
   if (param_1 == 4) {
    F_F6402('\x01');
    local_9 = 3;
    local_6 = D_0190; }
   if (param_1 == 5) {
    local_9 = D_46BD; }
   if (param_1 == 6) {
    local_9 = D_46BD; }
   if (((6 < param_1) && (param_1 < 0xc)) && (param_1 != 8)) {
    local_9 = 1;
    local_4 = D_0176;
    local_6 = D_0174;
    F_F91A0(D_0176,(u8 *)C22(unaff_SS,&local_7),
        (u8 *)C22(unaff_SS,&local_8)); } } }
 else if (param_1 < 0x17) {
  if ((param_1 != 0x16) && (param_1 != 0x14)) {
   local_4 = D_0176;
   F_F91A0(D_0176,(u8 *)C22(unaff_SS,&local_7),
       (u8 *)C22(unaff_SS,&local_8)); }
  local_9 = 1;
  local_6 = D_0174; }
 if ((param_1 < 0x10) && (0xf < D_0187)) {
  local_4 = 0;
  F_F91A0(0,(u8 *)C22(unaff_SS,&local_7),(u8 *)C22(unaff_SS,&local_8)); }
 D_46BD = D_46BD & 0xfc | local_9;
 D_0187 = param_1;
 return;
/* ==== F68B4 F68B:0004 F_F68B4 */
void F_F68B4(byte param_1)
 
 D_0185 = D_0185 & 0x7f;
 if (param_1 < 3) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_4 = 0xd;
    local_3 = 0; }
   else {
    local_4 = 0xc;
    local_3 = 0;
    D_0185 = D_0185 | 0x80; } }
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
 D_092A = param_1;
 D_0185 = D_0185 & 0x83;
 D_46BD = D_46BD & 0xf3 | local_3;
 io_board_write(0xf3,0x84,'\0',0);
 io_board_write(0xf2,0xa0,'\0',(uint)D_46BD);
 io_board_write(0xf3,0x80,'\0',(uint)local_4);
 F_F8B1A();
 F_F5624();
 F_F5536();
 F_F8090();
 D_092A = param_1;
 return;
/* ==== F698E F68B:00DE F_F698E */
void F_F698E(byte param_1)
 
 D_0935 = param_1;
 D_0185 = D_0185 & 0x7f;
 if (param_1 < 3) {
  if (param_1 < 2) {
   if (param_1 == 1) {
    local_3 = 0; }
   else {
    local_3 = 0;
    D_0185 = D_0185 | 0x80; } }
  else {
   local_3 = 4; } }
 else {
  if (param_1 < 4) {
   local_3 = 8; }
  else {
   local_3 = 0xc; }
  if (param_1 == 5) {
   local_3 = 0xc; } }
 D_092A = param_1;
 D_0185 = D_0185 & 0x83;
 D_46BD = D_46BD & 0xf3 | local_3;
 F_F8D18();
 F_F56BA();
 F_F55F9();
 F_F8148();
 D_092A = param_1;
 return;
/* ==== F6A34 F68B:0184 F_F6A34 (no caller found) */
undefined1 F_F6A34(void)
 return D_46BD;
/* ==== F6A45 F68B:0195 F_F6A45 (no caller found) */
undefined1 F_F6A45(void)
 return D_54F8;
/* ==== F6A56 F68B:01A6 F_F6A56 (no caller found) */
undefined1 F_F6A56(void)
 return D_0934;
/* ==== F6A67 F68B:01B7 F_F6A67 (no caller found) */
undefined1 F_F6A67(void)
 return D_0185;
/* ==== F6A78 F68B:01C8 F_F6A78 (no caller found) */
void F_F6A78(undefined2 *param_1)
 *param_1 = D_54FA;
 ((u16 *)param_1)[1] = D_54FC;
 return;
/* ==== F6A94 F68B:01E4 F_F6A94 */
undefined1 F_F6A94(void)
 return D_0935;
/* ==== F6AA6 F6AA:0006 F_F6AA6 */
void F_F6AA6(char param_1)
 
 if (param_1 == '\x01') {
  local_3 = 0x21;
  D_0189 = 1;
  F_F6B82(D_0188 | 0xc00); }
 if (param_1 == '\0') {
  local_3 = 0;
  D_0189 = 0;
  io_board_write(0xf0,0x10,'\0',0xf); }
 io_board_write(0xf3,0x84,'\0',0);
 io_board_write(0xf3,0x88,'\0',(uint)local_3);
 return;
/* ==== F6B31 F6AA:0091 F_F6B31 */
void F_F6B31(char param_1)
 if (param_1 == '\x01') {
  D_0189 = 1;
  F_F6D22(D_0188 | 0xc00); }
 if (param_1 == '\0') {
  D_0189 = 0; }
 return;
/* ==== F6B82 F6B8:0002 F_F6B82 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void F_F6B82(uint param_1)
 
 if (param_1 >> 8 == 0xc) {
  _m0588 = param_1 & 0xff; }
 if (param_1 >> 8 == 0x2c) {
  uVar1 = (int)(char)param_1 + _m0588;
  _m0588 = uVar1 & 0xff;
  if (0xff < (int)uVar1) {
   _m0588 = 0xff; }
  if ((int)uVar1 < 0) {
   _m0588 = 0; } }
 if (D_0189 == '\x01') {
  local_5 = magnification >> 5;
  uVar1 = (uint)*(byte *)((magnification & 0x1f) + 6);
  iVar3 = 0;
  F_FB5DA(0x12,0);
  uVar1 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 0x12;
  F_FB5DA(uVar1,0);
  local_4 = F_FB441(uVar2,iVar3);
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
  F_FB5DA(_m0588,0);
  uVar1 = F_FB441(uVar1,iVar3);
  io_board_write(0xf0,9,'(',uVar1);
  io_board_write(0xf0,0x10,'\0',(uint)local_5); }
 return;
/* ==== F6D22 F6B8:01A2 F_F6D22 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void F_F6D22(uint param_1)
 
 if (param_1 >> 8 == 0xc) {
  _m0588 = param_1 & 0xff; }
 if (param_1 >> 8 == 0x2c) {
  uVar1 = (int)(char)param_1 + _m0588;
  _m0588 = uVar1 & 0xff;
  if (0xff < (int)uVar1) {
   _m0588 = 0xff; }
  if ((int)uVar1 < 0) {
   _m0588 = 0; } }
 if (D_0189 == '\x01') {
  uVar1 = (uint)*(byte *)((magnification & 0x1f) + 6);
  iVar3 = 0;
  F_FB5DA(0x12,0);
  uVar1 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 0x12;
  F_FB5DA(uVar1,0);
  F_FB441(uVar2,iVar3);
  iVar3 = 0;
  uVar1 = 0xff;
  F_FB5DA(_m0588,0);
  F_FB441(uVar1,iVar3); }
 return;
/* ==== F6E9C F6E9:000C F_F6E9C */
void F_F6E9C(undefined2 param_1,undefined2 param_2)
 focus_distance = param_2;
 return;
/* ==== F6EAE F6E9:001E F_F6EAE */
undefined2 F_F6EAE(void)
 return focus_distance;
/* ==== F6EBD F6E9:002D F_F6EBD (no caller found) */
void F_F6EBD(uint param_1,uint param_2)
 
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
   F_FB5DA(local_6,0);
   uVar1 = F_FB3AC(0xfff,0);
   OL = uVar1 + OL;
   iVar2 = F_FB3F6();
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
  F_F8EBA();
  F_F5282();
  F_F8B1A();
  F_F5624();
  F_F5536();
  F_F81D2();
  F_F8090();
  io_board_write(0xf0,0,' ',OL_fine);
  io_board_write(0xf0,4,'$',OL);
  F_F5282(); }
 else {
  if (param_1 == 0x900) {
   OL = param_2;
   F_F8EBA();
   F_F5282();
   F_F5624();
   F_F5536();
   F_F81D2();
   F_F8090();
   io_board_write(0xf0,4,'$',OL);
   F_F5282(); }
  if (param_1 == 0x901) {
   OL_fine = param_2;
   io_board_write(0xf0,0,' ',param_2); } }
 return;
/* ==== F70F9 F6E9:0269 F_F70F9 (no caller found) */
void F_F70F9(uint param_1,uint param_2)
 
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
   F_FB5DA(local_6,0);
   uVar1 = F_FB3AC(0xfff,0);
   OL = uVar1 + OL;
   iVar2 = F_FB3F6();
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
  F_F902D();
  F_F53DC();
  F_F8D18();
  F_F56BA();
  F_F55F9();
  F_F868A();
  F_F8148();
  F_F53DC(); }
 else {
  if (param_1 == 0x900) {
   OL = param_2;
   F_F902D();
   F_F53DC();
   F_F56BA();
   F_F55F9();
   F_F868A();
   F_F8148();
   F_F53DC(); }
  if (param_1 == 0x901) {
   OL_fine = param_2; } }
 return;
/* ==== F72E4 F72E:0004 F_F72E4 (no caller found) */
void F_F72E4(int param_1,uint param_2)
 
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
  F_FB5DA(0x7ff,0);
  local_4 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_6 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = local_4 + 0x800;
  local_a = 0x800 - local_6;
  local_c = local_6 + 0x800;
  local_e = local_4 + 0x800; }
 if ((local_10 < 0xb5) && (0x5a < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_4 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_6 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = 0x800 - local_4;
  local_a = 0x800 - local_6;
  local_c = local_6 + 0x800;
  local_e = 0x800 - local_4; }
 if ((local_10 < 0x10f) && (0xb4 < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_4 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_6 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  local_8 = 0x800 - local_4;
  local_a = local_6 + 0x800;
  local_c = 0x800 - local_6;
  local_e = 0x800 - local_4; }
 if ((local_10 < 0x169) && (0x10e < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_4 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_6 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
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
/* ==== F7758 F72E:0478 F_F7758 */
void F_F7758(int param_1,uint param_2)
 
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
  F_FB5DA(0x7ff,0);
  F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB467(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB467(uVar2,iVar3); }
 if ((local_10 < 0xb5) && (0x5a < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB467(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB467(uVar2,iVar3); }
 if ((local_10 < 0x10f) && (0xb4 < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB467(uVar2,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  F_FB467(uVar2,iVar3); }
 if ((local_10 < 0x169) && (0x10e < local_10)) {
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_4 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar1 = 10000;
  F_FB5DA(0x7ff,0);
  local_6 = F_FB441(uVar1,iVar3);
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_4 = local_4 + 1; }
  iVar3 = 0;
  uVar2 = 10000;
  F_FB5DA(0x7ff,0);
  uVar1 = F_FB467(uVar2,iVar3);
  if (4999 < uVar1) {
   local_6 = local_6 + 1; }
  D_0936 = local_4 + 0x800;
  D_0938 = local_6 + 0x800;
  D_093A = 0x800 - local_6;
  D_093C = local_4 + 0x800; }
 return;
/* ==== F7B8C F72E:08AC F_F7B8C (no caller found) */
undefined2 F_F7B8C(void)
 return D_0936;
/* ==== F7B9B F72E:08BB F_F7B9B (no caller found) */
undefined2 F_F7B9B(void)
 return D_0938;
/* ==== F7BAA F72E:08CA F_F7BAA (no caller found) */
undefined2 F_F7BAA(void)
 return D_093A;
/* ==== F7BB9 F72E:08D9 F_F7BB9 (no caller found) */
undefined2 F_F7BB9(void)
 return D_093C;
/* ==== F7BC8 F72E:08E8 F_F7BC8 (no caller found) */
void F_F7BC8(void)
 
 uVar1 = F_F7B8C();
 io_board_write(0xf3,0x99,-0x5c,uVar1);
 uVar1 = F_F7B9B();
 io_board_write(0xf3,0x98,-0x5c,uVar1);
 uVar1 = F_F7BAA();
 io_board_write(0xf3,0x9d,-0x58,uVar1);
 uVar1 = F_F7BB9();
 io_board_write(0xf3,0x9c,-0x58,uVar1);
 return;
/* ==== F7C27 F72E:0947 F_F7C27 (no caller found) */
void F_F7C27(void)
 io_board_write(0xf3,0x99,-0x5c,0xfff);
 io_board_write(0xf3,0x98,-0x5c,0x800);
 io_board_write(0xf3,0x9d,-0x58,0x800);
 io_board_write(0xf3,0x9c,-0x58,0xfff);
 return;
/* ==== F7C82 F7C8:0002 F_F7C82 (no caller found) */
void F_F7C82(uint param_1)
 
 if ((param_1 >> 8 == 0xd) && (magnification = (byte)param_1, 0x87 < (byte)param_1)) {
  magnification = 0x87; }
 if (param_1 >> 8 == 0x2d) {
  local_6 = (uint)magnification + (int)(char)(byte)param_1;
  if (local_6 < 0) {
   local_6 = 0; }
  if (0x87 < local_6) {
   local_6 = 0x87; }
  magnification = (byte)local_6; }
 F_F8B1A();
 F_F5624();
 F_F5536();
 return;
/* ==== F7D05 F7C8:0085 F_F7D05 */
void F_F7D05(uint param_1)
 
 if ((param_1 >> 8 == 0xd) && (magnification = (byte)param_1, 0x87 < (byte)param_1)) {
  magnification = 0x87; }
 if (param_1 >> 8 == 0x2d) {
  local_6 = (uint)magnification + (int)(char)(byte)param_1;
  if (local_6 < 0) {
   local_6 = 0; }
  if (0x87 < local_6) {
   local_6 = 0x87; }
  magnification = (byte)local_6; }
 F_F8D18();
 F_F56BA();
 F_F55F9();
 return;
/* ==== F7D88 F7D8:0008 F_F7D88 (no caller found) */
void F_F7D88(uint param_1)
 if ((param_1 & 0xff00) == 0) {
  kV_index = (byte)param_1; }
 else {
  if ((param_1 == 0x2001) && (kV_index != 0)) {
   kV_index = kV_index - 1; }
  if ((param_1 == 0x2000) && (kV_index < 0x36)) {
   kV_index = kV_index + 1; } }
 D_0930 = 0xff;
 D_0931 = 0xff;
 F_F8078();
 F_F7E94('\x01');
 F_F8EBA();
 F_F5282();
 F_F8B1A();
 F_F5624();
 F_F5536();
 F_F81D2();
 F_F8090();
 F_F5282();
 return;
/* ==== F7E0E F7D8:008E F_F7E0E */
void F_F7E0E(uint param_1)
 if ((param_1 & 0xff00) == 0) {
  kV_index = (byte)param_1; }
 else {
  if ((param_1 == 0x2001) && (kV_index != 0)) {
   kV_index = kV_index - 1; }
  if ((param_1 == 0x2000) && (kV_index < 0x36)) {
   kV_index = kV_index + 1; } }
 D_0930 = 0xff;
 D_0931 = 0xff;
 F_F8084();
 F_F7EE4('\x01');
 F_F902D();
 F_F53DC();
 F_F8D18();
 F_F56BA();
 F_F55F9();
 F_F868A();
 F_F8148();
 F_F53DC();
 return;
/* ==== F7E94 F7E9:0004 F_F7E94 (no caller found) */
void F_F7E94(char param_1)
 D_46BE = 0;
 if (param_1 == '\x01') {
  F_F8078();
  F_F8060();
  AFC = 0x800;
  io_board_write(0xf0,8,'(',0x800);
  F_F8EBA();
  F_F5282();
  set_ACC_REF_from_kV_unused(); }
 return;
/* ==== F7EE4 F7E9:0054 F_F7EE4 */
void F_F7EE4(char param_1)
 D_46BE = 0;
 if (param_1 == '\x01') {
  F_F8084();
  F_F806C();
  AFC = 0x800;
  F_F902D();
  F_F53DC();
  F_F7FCA(); }
 return;
/* ==== F7F20 F7F2:0000 set_ACC_REF_from_kV_unused (no caller found) */
void set_ACC_REF_from_kV_unused(void)
 
 local_4 = *(uint *)((uint)kV_index * 2 + 0x26);
 uVar1 = local_4 >> 7;
 bVar2 = (byte)uVar1 * -2 + 0x50;
 D_46BE = D_46BE + 1;
 if (D_46BE < (byte)uVar1) {
  local_4 = local_4 + (uint)D_46BE * -0x80; }
 else {
  if (D_46BE < 0x4f) {
   local_4 = (((uint)D_46BE - (uVar1 & 0xff)) - (uint)bVar2) * 0x80; }
  if ((uint)D_46BE < (uVar1 & 0xff) + (uint)bVar2) {
   local_4 = 0; } }
 io_board_write(0xf0,1,' ',local_4);
 return;
/* ==== F7FCA F7F2:00AA F_F7FCA */
void F_F7FCA(void)
 D_46BE = D_46BE + '\x01';
 return;
/* ==== F8060 F806:0000 F_F8060 */
undefined2 F_F8060(void)
 return 0x40;
/* ==== F806C F806:000C F_F806C */
undefined2 F_F806C(void)
 return 0x40;
/* ==== F8078 F807:0008 F_F8078 (no caller found) */
undefined2 F_F8078(void)
 return 0x40;
/* ==== F8084 F807:0014 F_F8084 */
undefined2 F_F8084(void)
 return 0x40;
/* ==== F8090 F809:0000 F_F8090 */
void F_F8090(void)
 
 if (D_0931 == -1) {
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
  D_0183 = *(byte *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x54d4);
  D_0184 = *(byte *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x54d5);
  io_board_write(0xf1,0x75,'\0',(uint)D_0183);
  io_board_write(0xf1,0x74,'\0',(uint)D_0184); }
 return;
/* ==== F8148 F809:00B8 F_F8148 */
void F_F8148(void)
 
 if (D_0931 == -1) {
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
  D_0183 = *(u8 *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x54d4);
  D_0184 = *(u8 *)((uint)local_3 * 6 + (uint)local_4 * 2 + 0x54d5); }
 return;
/* ==== F81D2 F81D:0002 F_F81D2 */
void F_F81D2(void)
 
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
 if (D_0930 == -1) {
  F_FAED7();
  F_FB05A();
  F_FAE83();
  F_FB05A();
  F_FAE88();
  uVar4 = fp_to_int();
  iVar1 = *(int *)((uint)local_4 * 0x1c + (uint)local_3 * 4 + 0x53f4) - (int)uVar4;
  F_FAED7();
  F_FB05A();
  F_FAE83();
  F_FB05A();
  F_FAE88();
  fp_to_int();
  F_FAED7();
  F_FB05A();
  F_FAE83();
  F_FB05A();
  F_FAE88();
  uVar4 = fp_to_int();
  iVar2 = (int)uVar4;
  D_092C = iVar1 - iVar2;
  if (0xfff < iVar1 - iVar2) {
   D_092C = 0xfff; }
  if (iVar1 - iVar2 < 0) {
   D_092C = 0; }
  stig_X = D_092C - 0x5e8;
  if (0xfff < D_092C + -0x5e8) {
   stig_X = 0xfff; }
  if (D_092C + -0x5e8 < 0) {
   stig_X = 0; }
  iVar1 = stig_Y - D_092E;
  F_FAED7();
  F_FB05A();
  F_FAE83();
  F_FB05A();
  F_FAE88();
  uVar4 = fp_to_int();
  iVar2 = *(int *)((uint)local_4 * 0x1c + (uint)local_3 * 4 + 0x53f6) - (int)uVar4;
  F_FAED7();
  F_FB05A();
  F_FAE83();
  F_FB05A();
  F_FAE88();
  fp_to_int();
  F_FAED7();
  F_FB05A();
  F_FAE83();
  F_FB05A();
  F_FAE88();
  uVar4 = fp_to_int();
  iVar3 = (int)uVar4;
  D_092E = iVar2 - iVar3;
  if (0xfff < iVar2 - iVar3) {
   D_092E = 0xfff; }
  if (iVar2 - iVar3 < 0) {
   D_092E = 0; }
  stig_Y = D_092E + iVar1; }
 io_board_write(0xf0,0xd,',',stig_X);
 io_board_write(0xf0,0xc,',',stig_Y);
 return;
/* ==== F868A F81D:04BA F_F868A */
void F_F868A(void)
 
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
 if (D_0930 == -1) {
  F_FAED7();
  F_FB05A();
  F_FAE83();
  F_FB05A();
  F_FAE88();
  uStack0004 = 0xfa18;
  uVar4 = fp_to_int();
  iVar1 = *(int *)((uint)local_4 * 0x1c + (uint)local_3 * 4 + 0x53f4) - (int)uVar4;
  uStack0008 = 0xfa18;
  uStack0006 = 0x8890;
  F_FAED7();
  uStack0010 = 0xfa18;
  uStack000e = 0x889d;
  F_FB05A();
  uStack0018 = 0xfa18;
  uStack0016 = 0x88a2;
  F_FAE83();
  uStack001c = 0xfa18;
  uStack001a = 0x88ac;
  F_FB05A();
  uStack0024 = 0xfa18;
  uStack0022 = 0x88b1;
  F_FAE88();
  uStack0028 = 0xfa18;
  uStack0026 = 0x88b6;
  fp_to_int();
  uStack002c = 0xfa18;
  uStack002a = 0x88e7;
  F_FAED7();
  uStack0034 = 0xfa18;
  uStack0032 = 0x88f4;
  F_FB05A();
  uStack003c = 0xfa18;
  uStack003a = 0x88f9;
  F_FAE83();
  uStack0040 = 0xfa18;
  uStack003e = 0x8905;
  F_FB05A();
  uStack0048 = 0xfa18;
  uStack0046 = 0x890a;
  F_FAE88();
  uStack004c = 0xfa18;
  uStack004a = 0x890f;
  uVar4 = fp_to_int();
  iVar2 = (int)uVar4;
  D_092C = iVar1 - iVar2;
  if (0xfff < iVar1 - iVar2) {
   D_092C = 0xfff; }
  if (iVar1 - iVar2 < 0) {
   D_092C = 0; }
  stig_X = D_092C + -0x5e8;
  if (0xfff < D_092C + -0x5e8) {
   stig_X = 0xfff; }
  if (D_092C + -0x5e8 < 0) {
   stig_X = 0; }
  iVar1 = stig_Y - D_092E;
  uStack0050 = 0xfa18;
  uStack004e = 0x89ae;
  F_FAED7();
  uStack0058 = 0xfa18;
  uStack0056 = 0x89bb;
  F_FB05A();
  uStack0060 = 0xfa18;
  uStack005e = 0x89c0;
  F_FAE83();
  uStack0064 = 0xfa18;
  uStack0062 = 0x89ca;
  F_FB05A();
  uStack006c = 0xfa18;
  uStack006a = 0x89cf;
  F_FAE88();
  uStack0070 = 0xfa18;
  uStack006e = 0x89d4;
  uVar4 = fp_to_int();
  iVar2 = *(int *)((uint)local_4 * 0x1c + (uint)local_3 * 4 + 0x53f6) - (int)uVar4;
  uStack0074 = 0xfa18;
  uStack0072 = 0x8a39;
  F_FAED7();
  uStack007c = 0xfa18;
  uStack007a = 0x8a46;
  F_FB05A();
  uStack0084 = 0xfa18;
  uStack0082 = 0x8a4b;
  F_FAE83();
  uStack0088 = 0xfa18;
  uStack0086 = 0x8a55;
  F_FB05A();
  uStack0090 = 0xfa18;
  uStack008e = 0x8a5a;
  F_FAE88();
  uStack0094 = 0xfa18;
  uStack0092 = 0x8a5f;
  fp_to_int();
  uStack0098 = 0xfa18;
  uStack0096 = 0x8a90;
  F_FAED7();
  uStack00a0 = 0xfa18;
  uStack009e = 0x8a9d;
  F_FB05A();
  uStack00a8 = 0xfa18;
  uStack00a6 = 0x8aa2;
  F_FAE83();
  uStack00ac = 0xfa18;
  uStack00aa = 0x8aae;
  F_FB05A();
  uStack00b4 = 0xfa18;
  uStack00b2 = 0x8ab3;
  F_FAE88();
  uStack00b8 = 0xfa18;
  uStack00b6 = 0x8ab8;
  uVar4 = fp_to_int();
  iVar3 = (int)uVar4;
  D_092E = iVar2 - iVar3;
  if (0xfff < iVar2 - iVar3) {
   D_092E = 0xfff; }
  if (iVar2 - iVar3 < 0) {
   D_092E = 0; }
  stig_Y = D_092E + iVar1; }
 return;
/* ==== F8B1A F8B1:000A F_F8B1A */
/* WARNING: Removing unreachable block (ram,0x000f8c96) */
void F_F8B1A(void)
 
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
   F_FB5DA(0x79e,0);
   F_FB441(uVar3,iVar4);
   F_FB05A();
   F_FB0E6();
   uVar2 = fp_to_int();
   uVar3 = (uint)uVar2;
   if (0xfff < uVar3) {
    local_4 = local_4 - 1;
    uVar3 = uVar3 / 10; }
   if ((uVar3 < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1; }
   uVar2 = F_FB5DA(in_stack_0000fff8,0);
   if (0x8d06db < uVar2) {
    local_4 = local_4 - 1; }
   D_54F8 = (byte)(local_4 + 1) & 3;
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
/* ==== F8D18 F8B1:0208 F_F8D18 */
/* WARNING: Removing unreachable block (ram,0x000f8e94) */
void F_F8D18(void)
 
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
   F_FB5DA(0x79e,0);
   F_FB441(uVar3,iVar4);
   F_FB05A();
   F_FB0E6();
   uVar2 = fp_to_int();
   local_a = (uint)uVar2;
   if (0xfff < local_a) {
    local_4 = local_4 - 1;
    local_a = local_a / 10; }
   if ((local_a < 0xc0) && (local_4 < 3)) {
    local_4 = local_4 + 1; }
   uVar2 = F_FB5DA(in_stack_0000fff8,0);
   if (0x8d06db < uVar2) {
    local_4 = local_4 - 1; }
   D_54F8 = local_4 + 1 & 3;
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
/* ==== F8EBA F8EB:000A F_F8EBA */
void F_F8EBA(void)
 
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
 local_10 = (OL - D_0932) + local_10;
 uVar3 = F_FB5DA(local_10,0);
 uVar4 = F_FB5DA(100,0);
 local_4 = (int)((ulong)uVar3 >> 0x10);
 local_6 = (uint)uVar3;
 iVar2 = (int)((ulong)uVar4 >> 0x10);
 uVar1 = (uint)uVar4;
 if (local_11 == '\b') {
  iVar2 = local_4 + iVar2 + (uint)CARRY2(local_6,uVar1); }
 else {
  iVar2 = (local_4 - iVar2) - (uint)(local_6 < uVar1); }
 F_FB121();
 F_FB0E8();
 D_54FA = iVar2;
 D_54FC = uVar1;
 return;
/* ==== F902D F8EB:017D F_F902D */
void F_F902D(void)
 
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
 local_10 = (OL - D_0932) + local_10;
 uVar3 = F_FB5DA(local_10,0);
 uVar4 = F_FB5DA(100,0);
 local_4 = (int)((ulong)uVar3 >> 0x10);
 local_6 = (uint)uVar3;
 iVar2 = (int)((ulong)uVar4 >> 0x10);
 uVar1 = (uint)uVar4;
 if (local_11 == '\b') {
  iVar2 = local_4 + iVar2 + (uint)CARRY2(local_6,uVar1); }
 else {
  iVar2 = (local_4 - iVar2) - (uint)(local_6 < uVar1); }
 F_FB121();
 F_FB0E8();
 D_54FA = iVar2;
 D_54FC = uVar1;
 return;
/* ==== F91A0 F91A:0000 F_F91A0 */
void F_F91A0(undefined2 param_1,undefined1 *param_2,undefined1 *param_3)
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
/* ==== F9316 F91D:0146 F_F9316 (no caller found) */
void F_F9316(uint param_1,uint param_2)
 
 if (D_0187 == '\0') {
  local_4 = brightness; }
 if (D_0187 == '\x01') {
  local_4 = D_0166; }
 if (D_0187 == '\x02') {
  local_4 = D_016C; }
 if (D_0187 == '\x03') {
  local_4 = D_0170; }
 if (D_0187 == '\x04') {
  local_4 = D_0190; }
 if (D_0187 == '\n') {
  local_4 = D_0174; }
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
 if (D_0187 == '\0') {
  brightness = local_4; }
 if (D_0187 == '\x01') {
  D_0166 = local_4; }
 if (D_0187 == '\x02') {
  D_016C = local_4; }
 if (D_0187 == '\x03') {
  D_0170 = local_4; }
 if (D_0187 == '\x04') {
  D_0190 = local_4; }
 if (D_0187 == '\n') {
  D_0174 = local_4; }
 return;
/* ==== F9431 F91D:0261 F_F9431 (no caller found) */
void F_F9431(uint param_1,int param_2)
 
 if (D_0187 == '\0') {
  local_4 = brightness; }
 if (D_0187 == '\x01') {
  local_4 = D_0166; }
 if (D_0187 == '\x02') {
  local_4 = D_016C; }
 if (D_0187 == '\x03') {
  local_4 = D_0170; }
 if (D_0187 == '\x04') {
  local_4 = D_0190; }
 if (D_0187 == '\n') {
  local_4 = D_0174; }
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
 if (D_0187 == '\0') {
  brightness = local_4; }
 if (D_0187 == '\x01') {
  D_0166 = local_4; }
 if (D_0187 == '\x02') {
  D_016C = local_4; }
 if (D_0187 == '\x03') {
  D_0170 = local_4; }
 if (D_0187 == '\x04') {
  D_0190 = local_4; }
 if (D_0187 == '\n') {
  D_0174 = local_4; }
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
  bVar2 = F_F95E0();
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
/* ==== F95E0 F95E:0000 F_F95E0 */
char F_F95E0(void)
 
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
 if (D_5580 != '\0') {
  out(6,0);
  out(0xf812,0x35);
  D_55A9 = D_55A9 - 1;
  if (D_55A9 == 0) {
   D_5580 = '\0';
   if (bus_state == -0x10) {
    tx_read = D_55A2;
LAB_f000_967b:
    bus_state = -4; }
   else if (bus_state == -2) {
    bus_state = -6; }
   else if (bus_state == -0xd) {
    if (D_55AA != '\0') {
     D_562C = D_562C + 1;
     if (D_562C < 4) goto LAB_f000_967b;
     bus_state = -6;
     D_55AA = '\0';
     D_562C = 1; } }
   else if (bus_state == -5) {
    if (D_5631 < 0x60) {
     if (D_5631 == 0) goto LAB_f000_96e5; }
    else {
     bus_state = -2;
     D_5631 = 0;
     D_562C = 1;
     D_55A4 = 0; } }
   else {
LAB_f000_96e5:
    D_5630 = 0xff;
    bus_state = -6;
    D_5631 = 0;
    D_55A4 = 0;
    D_55A2 = 0; }
   D_5632 = 0xff;
   D_562F = rx_write;
   D_562D = '\0'; }
LAB_f000_9996:
  out(0xf810,local_3);
  bVar1 = in(0xf816);
  bVar1 = bVar1 & 0xfd;
  uVar2 = 0xf816;
  goto LAB_f000_99a6; }
 if (D_55A9 == 0) {
  out(0xf812,0x31);
  D_54FF = '\0';
  goto LAB_f000_9724; }
 if ((1 < D_55A9) && (D_55A9 < 3)) {
  out(6,1);
  if (bus_state == -2) {
   local_3 = *(byte *)(D_55A4 + 0x5582);
   D_5630 = *(u8 *)(D_55A4 + 0x5582);
   if (*(char *)(D_55A4 + 0x5582) != '\0') {
    if (D_54FF == '\0') {
     D_55A9 = D_55A9 - 1;
LAB_f000_9792:
     D_55A4 = D_55A4 + 1; }
    goto LAB_f000_9796; }
   local_3 = 0xfe;
   bus_state = -4;
   D_55A9 = 0;
   D_562C = 1; }
  else if (bus_state == -5) {
   if (D_54FF == '\0') {
    D_55A9 = D_55A9 - 1;
    local_3 = 0xfb; }
   else {
    if (*(char *)(D_55A4 + 0x5582) != '\0') {
     local_3 = *(byte *)(D_55A4 + 0x5582);
     goto LAB_f000_9792; }
    local_3 = D_5631 + 0x21;
    D_5631 = D_5631 + 1;
    if (0x5f < D_5631) {
     local_3 = 0xfd; } }
LAB_f000_9796:
   D_54FF = D_54FF + '\x01'; }
  else if ((bus_state == -3) || (bus_state == -0xb)) {
   local_3 = my_address; }
  else if (bus_state == -6) {
   local_3 = 0xfa; }
  else if (bus_state == -4) {
   local_3 = D_5631; }
  else if (bus_state == -0xf) {
   bVar1 = D_55A9 - 1;
   if (D_54FF == '\0') {
    local_3 = 0xf1;
    D_55A9 = bVar1; }
   else if (D_54FF == '\x01') {
    D_55A4 = *(char *)(tx_read + 0x5500) + 2;
    D_55A2 = tx_read;
    D_562D = '\0';
    D_55A9 = bVar1; }
   else if (D_55A4 == 0) {
    local_3 = -D_562D; }
   else {
    D_562D = D_562D + *(char *)(D_55A2 + 0x5500);
    local_3 = *(byte *)(D_55A2 + 0x5500);
    D_55A2 = D_55A2 + 1;
    D_55A9 = bVar1;
    if (0x7f < D_55A2) {
     D_55A2 = 0; } }
   D_54FF = D_54FF + '\x01';
   D_55A4 = D_55A4 - 1; }
  else if (bus_state == -7) {
   local_3 = 0xf9; }
LAB_f000_9724:
  D_55A9 = D_55A9 + 1;
  goto LAB_f000_9996; }
 D_55A9 = D_55A9 + 1;
 if (D_55A9 < 5) goto LAB_f000_9996;
 out(6,0);
 if (bus_state == -6) {
  if (my_address == 0x20) {
   D_55A9 = 0;
   D_5580 = '\0';
   if (D_562C == 0) {
    bus_state = -5;
    D_55A4 = 1; }
   else {
    D_562C = D_562C + 1;
    if (D_562C < 0xb) {
     bus_state = -2;
     D_55A4 = 0; }
    else {
     D_562C = 0; } } }
  else {
   D_5580 = '\x01';
   D_55A9 = 0x65; }
  D_5631 = 0;
LAB_f000_991f:
  bVar1 = in(0xf816);
  bVar1 = bVar1 & 0xfd;
  uVar2 = 0xf816; }
 else {
  if (bus_state == -5) {
   D_55A9 = 0xb;
LAB_f000_9936:
   D_5580 = '\x01';
   goto LAB_f000_991f; }
  if (bus_state == -2) {
   D_55A9 = 0x33;
   goto LAB_f000_9936; }
  if (bus_state == -4) {
   bus_state = -0xd;
   D_5580 = '\x01';
   D_55AA = '\x01';
   D_55A9 = 0x1f;
   goto LAB_f000_991f; }
  if (bus_state == -0xf) {
   D_55A9 = 0xb;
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
 ((u8 *)&rx_ring)[D_562F] = uVar1;
 bVar2 = in(0xf812);
 if ((bVar2 & 0x38) != 0) {
  out(0xf812,0x35);
  D_562F = rx_write;
  if (bus_state == -0x10) {
   bus_state = -0xf;
   D_55A9 = '\0';
   D_5580 = '\0'; }
  ((u8 *)&rx_ring)[rx_write] = 0; }
 out(0xf800,0x26);
 D_562D = D_562D + ((u8 *)&rx_ring)[D_562F];
 if (D_5580 != '\0') {
  D_55A9 = D_55A9 + '\x01'; }
 if (((D_562F == rx_write) && (D_5632 == 0xff)) &&
  (((u8 *)&rx_ring)[D_562F] != '\0')) {
  D_562D = '\0';
  D_55A9 = '3';
  D_5580 = '\x01';
  if ((((u8 *)&rx_ring)[D_562F] == -6) && (bus_state != -0xc)) {
   D_5631 = 0;
   D_55A4 = 0;
   D_55A2 = '\0';
   if (my_address == ' ') {
    bus_state = -6;
LAB_f000_9a97:
    D_55A9 = '\0';
    D_5580 = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   else if (D_562C == '\0') {
    bus_state = -0xb; }
   else {
    bus_state = -3; } }
  else if (bus_state == -0xd) {
   if (((u8 *)&rx_ring)[D_562F] == my_address) {
    if (tx_read == tx_write) {
     bus_state = -4; }
    else {
     bus_state = -0xf; }
    D_562C = '\x01';
    D_55AA = '\0';
    goto LAB_f000_9a97; }
   if (((u8 *)&rx_ring)[D_562F] == -0xf) {
    bus_state = -0xc;
    D_562C = '\x01'; }
   else if ((0x7f < (byte)((u8 *)&rx_ring)[D_562F]) &&
       (D_55AA != '\0')) {
    D_55A9 = '\x01';
    goto LAB_f000_9dce; }
   D_55AA = '\0'; }
  else if (bus_state == -3) {
   if (((u8 *)&rx_ring)[D_562F] == my_address) {
    if (D_55A2 != my_address) {
     D_55A2 = my_address;
     goto LAB_f000_9a97; } }
   else if (((u8 *)&rx_ring)[D_562F] == -2) {
LAB_f000_9b81:
    bus_state = -0xd; }
   else if (D_55A2 != my_address) {
    D_5631 = ((u8 *)&rx_ring)[D_562F]; } }
  else if (bus_state == -0xb) {
   if ((((u8 *)&rx_ring)[D_562F] == -5) && (D_55A4 != 0xfd)) {
    D_55A4 = 0xfb; }
   else if ((D_55A4 == 0xfb) &&
       (D_55A4 = 0, ((u8 *)&rx_ring)[D_562F] == my_address)) {
    D_55A9 = '\0';
    D_5580 = '\0';
    D_55A4 = 0xfd;
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   if (((u8 *)&rx_ring)[D_562F] == -3) {
    bus_state = -3;
    D_562C = '\x01'; } }
  else if (bus_state == -5) {
   D_55A9 = '\0';
   D_5580 = '\0';
   if (D_5631 == 0) {
    if (*(char *)(D_55A4 + 0x5581) != ((u8 *)&rx_ring)[D_562F])
    goto LAB_f000_9c76; }
   else if ((uint)(byte)((u8 *)&rx_ring)[D_562F] == D_5631 + 0x20) {
    *(u8 *)(D_55A4 + 0x5582) = ((u8 *)&rx_ring)[D_562F];
    D_55A4 = D_55A4 + 1;
    *(u8 *)(D_55A4 + 0x5582) = 0; }
   else {
LAB_f000_9c76:
    bus_state = -6; } }
  else if (bus_state == -0x10) {
   bus_state = -0xf;
   D_55A9 = '\0';
   D_5580 = '\0'; }
  else if (bus_state == -0xc) {
   D_55A6 = ((u8 *)&rx_ring)[D_562F] + '\x01';
   D_5632 = ((u8 *)&rx_ring)[D_562F];
   D_562D = ((u8 *)&rx_ring)[D_562F]; }
  else if (bus_state == -0xe) {
   if ((((u8 *)&rx_ring)[D_562F] == -0xf) && (D_54FF != -0xc)) {
    D_54FF = -0xf; }
   else if (D_54FF == -0xf) {
    D_54FF = -0xc;
    D_55A6 = ((u8 *)&rx_ring)[D_562F] + '\x01'; }
   else {
    if (D_54FF != -0xc) {
     if (((u8 *)&rx_ring)[D_562F] != my_address) goto LAB_f000_9b81;
     if (tx_read == tx_write) {
      bus_state = -4; }
     else {
      bus_state = -0xf; }
     goto LAB_f000_9a97; }
    if (D_55A6 == '\0') {
     D_5632 = 0xff;
     D_562F = rx_write;
     D_562D = '\0';
     ((u8 *)&rx_ring)[rx_write] = 0;
     D_54FF = '\0'; }
    D_55A6 = D_55A6 + -1; } }
  else if (bus_state == -2) {
   D_55A9 = '\0';
   D_5580 = '\0';
   D_5631 = ((u8 *)&rx_ring)[D_562F];
   if (((u8 *)&rx_ring)[D_562F] != *(char *)(D_55A4 + 0x5582)) {
    bus_state = -6;
    D_5631 = 0;
    D_55A2 = '\0'; } } }
LAB_f000_9dce:
 if (D_5632 < 0x41) {
  if (D_55A6 == '\0') {
   if ((D_562D == '\0') && (3 < D_55A7)) {
    rx_write = D_562F;
    bus_state = -0xe; }
   else {
    D_55A9 = '\0';
    bus_state = -7;
    D_5580 = '\0';
    out(0xf810,0);
    bVar2 = in(0xf816);
    out(0xf816,bVar2 & 0xfd); }
   D_5632 = 0xff;
   D_562F = rx_write;
   D_562D = '\0';
   ((u8 *)&rx_ring)[rx_write] = 0; } }
 else {
  if (D_5632 == 0xff) goto LAB_f000_9e68;
  if (D_55A6 == '\0') {
   D_5632 = 0xff;
   D_562F = rx_write;
   D_562D = '\0';
   ((u8 *)&rx_ring)[rx_write] = 0;
   bus_state = -0xe; } }
 D_55A6 = D_55A6 + -1;
LAB_f000_9e68:
 if (D_5632 < 0x41) {
  if (D_562F < rx_read) {
   cVar3 = -D_562F; }
  else {
   cVar3 = -0x80 - D_562F; }
  D_55A7 = rx_read + cVar3;
  if (D_55A7 == 0) {
   D_55A7 = 0x7f; }
  if (D_55A7 < 3) {
   D_562D = D_562D - ((u8 *)&rx_ring)[D_562F]; }
  else {
   D_562F = D_562F + 1;
   if (D_562F == 0x80) {
    D_562F = 0; } } }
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
 D_5631 = 1;
 out(0xffe9,0x40);
 D_562F = 0;
 D_55A2 = 0;
 rx_read = 0;
 rx_write = 0;
 tx_read = 0;
 tx_write = 0;
 D_5632 = 0xff;
 in(0xf810);
 bus_state = 0xfa;
 D_55A9 = param_1 != ' ';
 if (D_55A9) {
  out(6,0); }
 else {
  out(6,1); }
 D_5580 = D_55A9;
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
/* ==== FA18D FA18:000D F_FA18D (no caller found) */
void F_FA18D(void)
 F_FA4EC();
 return;
/* ==== FA1B4 FA18:0034 fp_load_int */
void fp_load_int(void)
 F_FA4EC();
 return;
/* ==== FA36B FA18:01EB F_FA36B */
void near F_FA36B(void)
 
 uVar14 = F_FA735();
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
   F_FA809();
   return; }
  if ((unaff_DI[3] & 0xf) == 0) goto LAB_f000_a398; }
 FUN_f000_a7f6();
 return;
/* ==== FA4EC FA18:036C F_FA4EC */
void near F_FA4EC(void)
 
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
/* ==== FA53C FA18:03BC F_FA53C */
undefined4 near F_FA53C(void)
 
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
/* ==== FA5C1 FA18:0441 F_FA5C1 */
undefined4 near F_FA5C1(void)
 
 uVar3 = F_FA53C();
 iVar1 = (int)uVar3;
 if ((in_CH < '\0') && (in_BH != '\0')) {
  iVar2 = (int)((ulong)uVar3 >> 0x10) - (uint)(iVar1 == 0);
  uVar3 = C22(iVar2,iVar1 + -1);
  if (-1 < iVar2) {
   uVar3 = C22(iVar2 + 1,iVar1); } }
 return uVar3;
/* ==== FA735 FA18:05B5 F_FA735 */
undefined4 near F_FA735(void)
 
 return C22((int)*(uint *)(unaff_SI + 6) >> 0xf,(*(uint *)(unaff_SI + 6) >> 4 & 0x7ff) - 0x3ff
        );
/* ==== FA809 FA18:0689 F_FA809 */
void near F_FA809(void)
 
 D_5636 = in_AL;
 return;
/* ==== FA819 FA18:0699 F_FA819 */
void F_FA819(void)
 F_FA983();
 return;
/* ==== FA983 FA18:0803 F_FA983 */
void near F_FA983(void)
 
 uVar12 = F_FABE4();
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
       F_FAC39();
       return; }
      FUN_f000_ac08();
      return; }
     if (iVar5 != 0) goto LAB_f000_a9ce; }
    uVar1 = *(u16 *)pbVar10;
    *(u16 *)(unaff_DI + 2) = *(u16 *)(pbVar10 + 2);
    *(u16 *)unaff_DI = uVar1; }
LAB_f000_a9ce:
   F_FAC39();
   return; }
  if ((unaff_DI[2] & 0x7f) == 0) goto LAB_f000_a9a9; }
 FUN_f000_ac24();
 return;
/* ==== FABE4 FA18:0A64 F_FABE4 */
undefined4 near F_FABE4(void)
 
 return C22(in_DX,((*(uint *)(unaff_SI + 2) & 0x7fff) >> 7) - 0x7f);
/* ==== FAC39 FA18:0AB9 F_FAC39 */
void near F_FAC39(void)
 
 D_5636 = in_AL;
 return;
/* ==== FAC4D FA18:0ACD F_FAC4D */
void F_FAC4D(undefined2 param_1,undefined2 param_2)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 return;
/* ==== FAC5B FA18:0ADB F_FAC5B */
void F_FAC5B(void)
 F_FA983();
 return;
/* ==== FAC84 FA18:0B04 F_FAC84 */
void __stdcall16far F_FAC84(void)
 
 F_FAC8E(0,0,in_stack_00000004,in_stack_00000006);
 return;
/* ==== FAC8E FA18:0B0E F_FAC8E */
void __stdcall16far F_FAC8E(int param_1,uint param_2,int param_3,uint param_4)
 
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
/* ==== FAD23 FA18:0BA3 F_FAD23 */
void __stdcall16far F_FAD23(void)
 F_FAD4D();
 return;
/* ==== FAD4D FA18:0BCD F_FAD4D */
void near F_FAD4D(void)
 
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
/* ==== FADB0 FA18:0C30 F_FADB0 */
void near F_FADB0(void)
 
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
/* ==== FAE04 FA18:0C84 F_FAE04 */
void __stdcall16far F_FAE04(void)
 F_FA36B();
 return;
/* ==== FAE08 FA18:0C88 F_FAE08 */
/* WARNING: Removing unreachable block (ram,0x000fae1a) */
void __stdcall16far F_FAE08(void)
 F_FA36B();
 return;
/* ==== FAE2E FA18:0CAE F_FAE2E */
void F_FAE2E(void)
 FUN_f000_ae3a();
 return;
/* ==== FAE69 FA18:0CE9 F_FAE69 */
void F_FAE69(void)
 F_FA4EC();
 return;
/* ==== FAE83 FA18:0D03 F_FAE83 */
void __stdcall16far F_FAE83(void)
 FUN_f000_07a8(0x40);
 return;
/* ==== FAE88 FA18:0D08 F_FAE88 */
void __stdcall16far F_FAE88(void)
 FUN_f000_06d7(0x40);
 return;
/* ==== FAED7 FA18:0D57 F_FAED7 */
void __stdcall16far F_FAED7(void)
 FUN_f000_aeb6();
 return;
/* ==== FAEE8 FA18:0D68 F_FAEE8 */
ulong __stdcall16far F_FAEE8(void)
 
 iVar3 = 0x40;
 uVar2 = F_FA5C1();
 if ((uVar2 & 0x80000000) != 0) {
  uVar1 = &uStack0000 == (u8 *)0x14;
  F_FAE69();
  F_FAF33(in_stack_00000004,in_stack_00000006,in_stack_00000008,in_stack_0000000a,
      (int)(uVar2 >> 0x10),(int)uVar2,iVar3,unaff_DI);
  uVar2 = C22(unaff_SI,unaff_BP);
  if (!(bool)uVar1) {
   uVar2 = C22(unaff_SI + (uint)(0xfffe < unaff_BP),unaff_BP + 1); } }
 return uVar2;
/* ==== FAF27 FA18:0DA7 F_FAF27 (no caller found) */
void __stdcall16far F_FAF27(void)
 
 F_FAF33(0,0,0,0,in_stack_00000004,in_stack_00000006,in_stack_00000008,in_stack_0000000a);
 return;
/* ==== FAF33 FA18:0DB3 F_FAF33 */
void __stdcall16far
F_FAF33(int param_1,int param_2,int param_3,uint param_4,int param_5,int param_6,int param_7,
   uint param_8)
 
 uVar7 = F_FA735();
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
/* ==== FAFCC FA18:0E4C F_FAFCC (no caller found) */
void F_FAFCC(void)
 
 (*(code *)0xf0189)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAFD0 FA18:0E50 F_FAFD0 */
void F_FAFD0(void)
 
 (*(code *)0xf0189)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAFDB FA18:0E5B F_FAFDB (no caller found) */
void F_FAFDB(void)
 
 (*(code *)0xf0052)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FAFE2 FA18:0E62 F_FAFE2 (no caller found) */
void F_FAFE2(void)
 
 (*(code *)0xf0045)(*in_BX,in_BX[1],in_BX[2],in_BX[3],0x40);
 return;
/* ==== FB011 FA18:0E91 F_FB011 */
void F_FB011(void)
 
 F_FA4EC();
 if (in_DX < 0) {
  F_FA36B(); }
 return;
/* ==== FB05A FA18:0EDA F_FB05A */
void __stdcall16far F_FB05A(void)
 F_FA4EC();
 F_FAD4D();
 return;
/* ==== FB07E FA18:0EFE fp_to_int */
ulong __stdcall16far fp_to_int(void)
 
 F_FADB0();
 uVar2 = F_FA5C1();
 if ((uVar2 & 0x80000000) != 0) {
  uVar1 = &uStack0000 == (u8 *)0x1c;
  iVar3 = iStack_c;
  uVar4 = unaff_SS;
  iVar5 = in_stack_0000fff0;
  uVar6 = in_stack_0000fff2;
  F_FAE69();
  F_FAF33(in_stack_0000fff0,in_stack_0000fff2,iVar3,uVar4,(int)(uVar2 >> 0x10),(int)uVar2,iVar5,
      uVar6);
  uVar2 = C22(iStack_c,unaff_SS);
  if (!(bool)uVar1) {
   uVar2 = C22(iStack_c + (uint)(0xfffe < unaff_SS),unaff_SS + 1); } }
 return uVar2;
/* ==== FB0CC FA18:0F4C F_FB0CC */
void F_FB0CC(undefined2 param_1,undefined2 param_2)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 return;
/* ==== FB0E6 FA18:0F66 F_FB0E6 */
void F_FB0E6(void)
 
 FUN_f000_07a8(*in_BX,in_BX[1],0x40);
 return;
/* ==== FB0E8 FA18:0F68 F_FB0E8 */
void F_FB0E8(void)
 
 FUN_f000_07a8(*in_BX,in_BX[1],0x40);
 return;
/* ==== FB121 FA18:0FA1 F_FB121 */
void __stdcall16far F_FB121(void)
 
 F_FA4EC();
 if (in_DX < 0) {
  F_FA36B(); }
 F_FAD4D();
 return;
/* ==== FB176 FA18:0FF6 F_FB176 (no caller found) */
void __stdcall16far F_FB176(void)
 F_FAD4D();
 return;
/* ==== FB190 FA18:1010 F_FB190 (no caller found) */
void __stdcall16far F_FB190(void)
 F_FAD4D();
 return;
/* ==== FB1AC FA18:102C F_FB1AC (no caller found) */
void __cdecl16far
F_FB1AC(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FB1B0 FA18:1030 F_FB1B0 (no caller found) */
void __cdecl16far
F_FB1B0(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FB1C6 FA18:1046 F_FB1C6 (no caller found) */
void __cdecl16far
F_FB1C6(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FB1CA FA18:104A F_FB1CA (no caller found) */
void __cdecl16far
F_FB1CA(u16 param_1,u16 param_2,u16 param_3,u16 param_4)
 
 *in_BX = param_1;
 in_BX[1] = param_2;
 in_BX[2] = param_3;
 in_BX[3] = param_4;
 return;
/* ==== FB1EC FA18:106C F_FB1EC (no caller found) */
void F_FB1EC(void)
 return;
/* ==== FB1F0 FA18:1070 F_FB1F0 (no caller found) */
void F_FB1F0(void)
 return;
/* ==== FB206 FA18:1086 F_FB206 (no caller found) */
void F_FB206(void)
 F_FA36B();
 return;
/* ==== FB20A FA18:108A F_FB20A (no caller found) */
void F_FB20A(void)
 F_FA36B();
 return;
/* ==== FB237 FA18:10B7 F_FB237 */
void F_FB237(void)
 F_FB350();
 do {
          /* WARNING: Do nothing block with infinite loop */ } while( true );
/* ==== FB242 FA18:10C2 F_FB242 */
/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */
/* WARNING: This function may have set the stack pointer */
void F_FB242(void)
 
 D_782E = 0xfa18;
 D_782C = 0xb254;
 init_v50();
 D_782E = 0xe01a;
 uVar9 = 0xfcad;
 D_782C = 0xb259;
 F_FCADA();
 D_0944 = 0;
 D_0956 = (u8 *)0x5830;
 D_0954 = 0x2000;
 puVar8 = (u16 *)0x6;
 COPYWORDS(0x2723);
 D_782E = 0xb28a;
 F_FB311();
 if ((D_0954 & 0xfffe) < 0x40) {
  uVar5 = 0x95e;
  uVar4 = 0x15;
  puVar8 = (u16 *)(u8 *)0x7830; }
 else {
  puVar8 = (u16 *)&D_782E;
  D_782E = 0;
  D_0948 = 0x7c3;
  D_0946 = 0;
  uVar6 = D_095C - 0x7c2;
  if (D_095C + 1U < 0x7c3 || uVar6 == 0) {
   uVar5 = 0x973;
   uVar4 = 0x16; }
  else {
   uVar4 = 4;
   D_094A = uVar6 * 0x10;
   D_094C = uVar6 >> 0xc;
   uVar5 = 0;
   D_782E = 0xfcad;
   D_782C = 0xb2e4;
   D_782E = F_FC2D0();
   D_782C = 0xfc2d;
   uVar9 = 0xfc35;
   D_782A = 0xb2ea;
   F_FC350();
   puVar8 = (u16 *)&D_782E; } }
 while( true ) {
  *(u16 *)((int)puVar8 + -2) = 1;
  *(u16 *)((int)puVar8 + -4) = uVar4;
  *(u16 *)((int)puVar8 + -6) = 0x40;
  *(u16 *)((int)puVar8 + -8) = uVar5;
  *(u16 *)((int)puVar8 + -10) = uVar9;
  uVar9 = 0xfd04;
  *(u16 *)((int)puVar8 + -0xc) = 0xb2f6;
  puVar2 = (u8 *)F_FD042();
  uVar5 = *(u16 *)((int)puVar8 + -8);
  puVar7 = (u8 *)((int)puVar8 + (-4 - (int)puVar2));
  if ((puVar2 <= (u8 *)((int)puVar8 + -4)) && (D_0956 <= puVar7)) break;
  uVar5 = 0x989;
  uVar4 = 0x19;
  puVar8 = (u16 *)((int)puVar8 + -4); }
 *(u16 *)(puVar7 + -2) = *(u16 *)((int)puVar8 + -6);
 *(u16 *)(puVar7 + -4) = uVar5;
 return;
/* ==== FB311 FA18:1191 F_FB311 */
/* WARNING: Removing unreachable block (ram,0x000fb31b) */
/* WARNING: Removing unreachable block (ram,0x000fb321) */
/* WARNING: Removing unreachable block (ram,0x000fb330) */
/* WARNING: Removing unreachable block (ram,0x000fb327) */
/* WARNING: Removing unreachable block (ram,0x000fb33a) */
/* WARNING: Removing unreachable block (ram,0x000fb33c) */
/* WARNING: Removing unreachable block (ram,0x000fb33e) */
/* WARNING: Removing unreachable block (ram,0x000fb343) */
void near F_FB311(void)
 return;
/* ==== FB350 FA18:11D0 F_FB350 */
void F_FB350(void)
 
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
  F_FD042(); }
 return;
/* ==== FB372 FA18:11F2 F_FB372 */
void __cdecl16far
F_FB372(u16 param_1,u16 *param_2,u16 param_3,u16 *param_4,uint param_5)
 
 for (uVar3 = param_5 >> 1; uVar3 != 0; uVar3 = uVar3 - 1) {
  puVar2 = param_4;
  param_4 = param_4 + 1;
  puVar1 = param_2;
  param_2 = param_2 + 1;
  *puVar2 = *puVar1; }
 if ((param_5 & 1) != 0) {
  *(u8 *)param_4 = *(u8 *)param_2; }
 return;
/* ==== FB393 FA18:1213 F_FB393 */
undefined2 F_FB393(void)
 return 3;
/* ==== FB39B FA18:121B F_FB39B */
undefined2 F_FB39B(void)
 return 4;
/* ==== FB3A6 FA18:1226 F_FB3A6 (no caller found) */
void F_FB3A6(void)
 do {
          /* WARNING: Do nothing block with infinite loop */ } while( true );
/* ==== FB3AC FA18:122C F_FB3AC */
uint __stdcall16far F_FB3AC(uint param_1,int param_2)
 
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
  uVar5 = F_FB5A6();
  uVar1 = (uint)uVar5; }
 if (uVar2 != 0) {
  uVar1 = -uVar1; }
 return uVar1;
/* ==== FB3F6 FA18:1276 F_FB3F6 (no caller found) */
void __stdcall16far F_FB3F6(void)
 
 if (in_DX < 0) {
  in_DX = -(uint)(in_AX != 0) - in_DX; }
 if (in_DX != 0) {
  F_FB5A6(); }
 return;
/* ==== FB441 FA18:12C1 F_FB441 */
uint __stdcall16far F_FB441(uint param_1,int param_2)
 
 if (in_DX == 0) {
  if (param_2 == 0) {
   uVar1 = in_AX / param_1; }
  else {
   uVar1 = 0; } }
 else {
  uVar2 = F_FB5A6();
  uVar1 = (uint)uVar2; }
 return uVar1;
/* ==== FB467 FA18:12E7 F_FB467 */
void __stdcall16far F_FB467(undefined2 param_1,int param_2)
 
 if ((in_DX != 0) || (param_2 == 0)) {
  F_FB5A6(); }
 return;
/* ==== FB542 FA18:13C2 F_FB542 */
void F_FB542(void)
 
 if (in_BX[1] == 0) {
  if (in_DX == 0) {
   uVar1 = (ulong)(*in_BX / in_AX); }
  else {
   uVar1 = 0; } }
 else {
  uVar1 = F_FB5A6(); }
 in_BX[1] = (uint)(uVar1 >> 0x10);
 *in_BX = (uint)uVar1;
 return;
/* ==== FB5A6 FA18:1426 F_FB5A6 */
ulong near F_FB5A6(void)
 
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
/* ==== FB5DA FA18:145A F_FB5DA */
undefined4 __stdcall16far F_FB5DA(uint param_1,int param_2)
 
 return C22((int)((ulong)in_AX * (ulong)param_1 >> 0x10) + in_DX * param_1 + in_AX * param_2,
         (int)((ulong)in_AX * (ulong)param_1));
/* ==== FB5FC FA18:147C F_FB5FC */
void F_FB5FC(void)
 
 uVar1 = *in_BX;
 in_BX[1] = (int)((ulong)in_AX * (ulong)uVar1 >> 0x10) + in_DX * *in_BX + in_AX * in_BX[1];
 *in_BX = (uint)((ulong)in_AX * (ulong)uVar1);
 return;
/* ==== FB620 FA18:14A0 F_FB620 (no caller found) */
char * F_FB620(uint param_1,uint param_2,char *param_3)
 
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
/* ==== FB673 FA18:14F3 F_FB673 (no caller found) */
char * F_FB673(char *param_1,char *param_2)
 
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
/* ==== FB6A0 FA18:1520 F_FB6A0 (no caller found) */
void __cdecl16far
F_FB6A0(u16 *param_1,u16 param_2,char *param_3,u16 param_4,int param_5)
 
 F_FBA34(auStack_10 + -10,unaff_SS,param_3,param_4);
 F_FB1C6(in_stack_0000ffe6,in_stack_0000ffe8,in_stack_0000ffea,in_stack_0000ffec);
 F_FB1AC(in_stack_0000ffe6,in_stack_0000ffe8,in_stack_0000ffea,in_stack_0000ffec);
 if (param_5 == 0) {
  F_FB176();
  F_FAC4D(in_stack_0000ffe6,in_stack_0000ffe8); }
 else {
  *param_1 = local_a;
  param_1[1] = uStack_8;
  param_1[2] = uStack_6;
  param_1[3] = uStack_4; }
 return;
/* ==== FB74C FA18:15CC F_FB74C (no caller found) */
/* WARNING: Instruction at (ram,0x000fb819) overlaps instruction at (ram,0x000fb818)
  */
int near F_FB74C(undefined2 *param_1,char *param_2,undefined2 *param_3,undefined2 *param_4)
 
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
   F_FB1EC();
   F_FB1EC();
   F_FAF33(unaff_DI,unaff_SI,uVar10,(uint)(char *)param_2,(int)((ulong)param_2 >> 0x10),iVar13,
       iVar14,uVar15);
   if (cVar8 == cVar7) {
    iVar4 = iVar4 + 1; } }
  F_FAE69();
  F_FB1EC();
  F_FAFD0();
  uVar12 = (u16)((ulong)param_2 >> 0x10);
  F_FAE08();
  pcVar11 = (char *)0xfa18;
  uVar9 = 0x18;
  F_FB1AC(uVar12,iVar13,iVar14,uVar15);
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
     F_FB1F0();
     F_FAFE2(); }
    else {
     F_FB1F0();
     F_FAFCC(); }
    F_FB1B0(unaff_DI,unaff_SI,uVar10,(char *)param_2); }
   if (iVar4 == 0) break;
   local_c = local_c >> 1;
   iVar3 = iVar3 + -1; } while (-1 < iVar3); }
 pcVar11 = (char *)param_2;
 if (param_3 != (u16 *)0x0) {
  if ((char)(uVar10 >> 8) != '\0') {
   param_2 = (char *)C22(local_a._2_2_,(char *)local_a + -1); }
  *param_3 = (char *)param_2;
  ((u16 *)param_3)[1] = (int)((ulong)param_2 >> 0x10); }
 F_FB1EC();
 bVar6 = true;
 F_FAF33(0,0,0,0x7ff0,unaff_DI,unaff_SI,uVar10,(uint)pcVar11);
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
 F_FB1EC();
 F_FB1EC();
 F_FAF33(unaff_DI,unaff_SI,uVar10,(uint)(char *)param_2,(int)((ulong)param_2 >> 0x10),iVar13,iVar14
     ,uVar15);
 if (cVar8 != cVar7) {
LAB_f000_b85b:
  uVar12 = (u16)((ulong)param_2 >> 0x10);
  F_FAE69();
  F_FB1EC();
  F_FAFD0();
  F_FAE08();
  pcVar11 = (char *)0xfa18;
  uVar9 = 0x83;
  F_FB1AC(uVar12,iVar13,iVar14,uVar15);
  param_2 = (char *)C22(uVar12,pcVar11);
  iVar4 = iVar4 + -1;
  uVar10 = C11(1,uVar9); }
 goto LAB_f000_b888;
/* ==== FB9F9 FA18:1879 F_FB9F9 (no caller found) */
void __cdecl16far
F_FB9F9(u16 param_1,u16 param_2,char *param_3,u16 param_4,u16 *param_5,
   u16 param_6)
 
 F_FB74C((u16 *)C22(unaff_SS,auStack_8 + -5),(char *)C22(param_4,param_3),
     (u16 *)C22(param_6,param_5),&D_57CE);
 F_FB1C6(in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2,in_stack_0000fff4);
 F_FB1B0(in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2,in_stack_0000fff4);
 return;
/* ==== FBA34 FA18:18B4 F_FBA34 (no caller found) */
void F_FBA34(undefined2 param_1,undefined2 param_2,char *param_3,undefined2 param_4)
 
 F_FB74C((u16 *)C22(unaff_SS,auStack_a + -5),(char *)C22(param_4,param_3),
     (u16 *)0x0,(u16 *)C22(unaff_SS,&local_4));
 F_FB1C6(in_stack_0000ffec,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2);
 F_FB1B0(in_stack_0000ffec,in_stack_0000ffee,in_stack_0000fff0,in_stack_0000fff2);
 return;
/* ==== FBAF8 FA18:1978 F_FBAF8 (no caller found) */
byte * __cdecl16far
F_FBAF8(int param_1,int param_2,int param_3,uint param_4,byte *param_5,byte param_6,int param_7)
 
 pbVar4 = param_5;
 if ((param_4 & 0x7ff0) == 0x7ff0) {
  if ((((param_4 & 0xf) == 0) && (param_3 == 0)) && (param_2 == 0 && param_1 == 0)) {
   bVar15 = (param_4 & 0x8000) != 0;
   if (bVar15) {
    param_5 = (byte *)C22(param_5._2_2_,(byte *)param_5 + 1);
    *pbVar4 = 0x2d; }
   local_1e = (uint)bVar15;
   F_FB673((char *)param_5,&UNK_f000_a1fe);
   local_1e = local_1e + 0xb; }
  else {
   F_FB673((char *)param_5,"");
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
 F_FB1EC();
 F_FAF27();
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
  F_FC24E((int *)((int)register0x00000010 + -0x48),unaff_SS,param_1,param_2,param_3,param_4,
      (int *)C22(unaff_SS,&local_38));
  uVar18 = F_FB5DA(0x134,0);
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
     F_FB1F0();
     F_FAFE2(); }
    else {
     F_FB1F0();
     F_FAFCC(); }
    F_FB1B0(unaff_DI,unaff_SI,(int)in_stack_0000ffb4,(int)((ulong)in_stack_0000ffb4 >> 0x10)); }
   local_6 = local_6 + 8; }
  F_FB1EC();
  cVar17 = '\0';
  cVar16 = '\0';
  F_FAF33(0,0,0,0x3ff0,unaff_DI,unaff_SI,(int)in_stack_0000ffb4,
      (uint)((ulong)in_stack_0000ffb4 >> 0x10));
  if (cVar17 == cVar16) {
   F_FB1EC();
   cVar17 = '\0';
   cVar16 = '\0';
   F_FAF33(0,0,0,0x4024,in_stack_0000ffb8,in_stack_0000ffba,(int)in_stack_0000ffbc,
       (uint)((ulong)in_stack_0000ffbc >> 0x10));
   if (cVar17 != cVar16) goto LAB_f000_bd48;
   local_2e = local_2e + 1;
   in_stack_0000ffbc = 0x40240000;
   in_stack_0000ffba = 0;
   in_stack_0000ffb8 = 0;
   F_FAFE2(); }
  else {
   local_2e = local_2e - 1;
   F_FAFCC(); }
  F_FB1B0(in_stack_0000ffb8,in_stack_0000ffba,(int)in_stack_0000ffbc,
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
   F_FAFE2();
   F_FB1B0(uVar14,uVar20,(int)uVar22,(int)((ulong)uVar22 >> 0x10));
   local_24 = local_24 - 9; }
  local_26 = 0;
  do {
   F_FB1EC();
   uVar19 = F_FAEE8();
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
    pcVar5 = F_FB620((uint)uVar19,uVar7,(char *)local_a);
    local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + (int)pcVar5);
    F_FA18D();
    F_FB206();
    in_stack_0000ffbc = 0xfa18be51;
    F_FB1B0(iVar9,iVar12,iVar24,uVar10);
    uVar18 = uVar19; }
   uVar8 = uVar8 - local_24;
   if (uVar8 == 0) break;
   local_24 = 9;
   if (local_26 < 2) {
    in_stack_0000ffbc = 0x41cdcd65;
    uVar14 = 0;
    iVar11 = 0;
    F_FAFCC();
    F_FB1B0(iVar11,uVar14,(int)in_stack_0000ffbc,(int)((ulong)in_stack_0000ffbc >> 0x10));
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
   F_FB1EC();
   F_FAFDB();
   F_FB1AC((int)uVar18,(int)(uVar18 >> 0x10),(int)in_stack_0000ffbc,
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
    F_FAFCC();
    F_FB1B0(uVar14,uVar20,(int)uVar22,(int)((ulong)uVar22 >> 0x10));
    F_FB1EC();
    uVar19 = F_FAEE8();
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
    pcVar5 = F_FB620((uint)local_2c,local_2c._2_2_,(char *)local_a);
    local_2c = uVar19;
    local_a = (byte *)C22(local_a._2_2_,(byte *)local_a + (int)pcVar5);
    if (param_7 < 10) break;
    if (iVar9 == 0) {
     F_FA18D();
     F_FB206();
     F_FB1B0((int)uVar18,(int)(uVar18 >> 0x10),(int)in_stack_0000ffbc,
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
/* ==== FC24E FA18:20CE F_FC24E (no caller found) */
/* WARNING: Restarted to delay deadcode elimination for space: stack */
void __cdecl16far
F_FC24E(int *param_1,u16 param_2,int param_3,int param_4,int param_5,uint param_6,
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
/* ==== FC2D0 FC2D:0000 F_FC2D0 */
void F_FC2D0(void)
 D_57D4 = 1;
 D_57D6 = 0;
 D_5804 = (u16 *)&D_5804;
 D_5806 = 0x40;
 D_580A = (u16 *)&D_5804;
 D_580C = 0x40;
 D_56E9 = 0;
 D_56E8 = 5;
 D_56F5 = 1;
 D_56F4 = 6;
 D_5701 = 2;
 D_5700 = 6;
 D_570D = 3;
 D_570C = 7;
 D_5719 = 4;
 D_5718 = 6;
 D_563C = 0;
 D_563E = 0;
 main();
 F_FC350();
 return;
/* ==== FC350 FC35:0000 F_FC350 */
void F_FC350(void)
 
 F_FCABB();
 iVar1 = 0;
 puVar2 = (u16 *)0x56de;
 do {
  if ((*(byte *)(puVar2 + 5) & 3) != 0) {
   F_FC388((u16 *)C22(0x40,puVar2)); }
  puVar2 = puVar2 + 6;
  iVar1 = iVar1 + 1; } while (iVar1 < 0x14);
 F_FB237();
 return;
/* ==== FC388 FC38:0008 F_FC388 */
undefined2 F_FC388(undefined2 *param_1)
 
 uVar3 = 0;
 uVar4 = (u16)((ulong)param_1 >> 0x10);
 puVar2 = (u16 *)param_1;
 if ((*(byte *)(puVar2 + 5) & 3) == 0) {
  uVar3 = 0xffff; }
 else {
  if ((*(byte *)(puVar2 + 5) & 2) != 0) {
   uVar3 = F_FCA00(param_1); }
  if ((*(byte *)(puVar2 + 5) & 8) != 0) {
   F_FC609(puVar2[3],puVar2[4]);
   *(byte *)(puVar2 + 5) = *(byte *)(puVar2 + 5) & 0xf7; }
  iVar1 = F_FC422();
  if (iVar1 == -1) {
   uVar3 = 0xffff; }
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[2] = 0;
  *param_1 = 0;
  puVar2[1] = 0;
  *(u8 *)(puVar2 + 5) = 0; }
 return uVar3;
/* ==== FC422 FC42:0002 F_FC422 */
undefined2 F_FC422(void)
 return 0;
/* ==== FC426 FC42:0006 F_FC426 */
int F_FC426(uint param_1,uint param_2)
 
 iVar3 = 0xc;
 uVar2 = param_1;
 do {
  uVar1 = param_2 & 1;
  param_2 = param_2 >> 1;
  uVar2 = (uint)(CONCAT12(uVar1 != 0,uVar2) >> 1);
  iVar3 = iVar3 + -1; } while (iVar3 != 0);
 return (uVar2 & 0xfff0) + param_1;
/* ==== FC446 FC42:0026 F_FC446 */
uint F_FC446(uint param_1)
 
 uVar1 = param_1 & 0xfff0;
 iVar2 = 0xc;
 do {
  uVar1 = uVar1 << 1;
  iVar2 = iVar2 + -1; } while (iVar2 != 0);
 return uVar1 | param_1 & 0xf;
/* ==== FC470 FC42:0050 F_FC470 (no caller found) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
int F_FC470(uint param_1)
 
 if ((param_1 != 0) && (param_1 < 0xffea)) {
  uVar3 = (param_1 + 5) / 6;
  uVar4 = uVar3 + 1;
  uVar11 = (u16)((ulong)_m5c0a >> 0x10);
  puVar10 = (uint *)_m5c0a;
  local_a = _m5c0a;
  if (D_580E == '\0') {
   do {
    puVar1 = (uint *)*puVar10;
    uVar8 = puVar10[1];
    local_6 = (uint *)C22(uVar8,puVar1);
    if (uVar4 <= puVar1[2]) {
     uVar11 = (u16)((ulong)local_a >> 0x10);
     if (uVar3 + 3 < puVar1[2]) {
      lVar12 = (ulong)uVar4 * 6;
      uVar3 = F_FC426((uint)puVar1,uVar8);
      uVar3 = F_FC446(uVar3);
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
     uVar3 = F_FC426((uint)puVar1,uVar8);
     uVar3 = F_FC446(uVar3);
     return uVar3 + 6; }
    iVar5 = F_FC426((uint)puVar1,uVar8);
    uVar7 = uVar8;
    iVar6 = F_FC426((uint)D_580A,D_580C);
    if ((uVar7 == uVar8) && (iVar5 == iVar6)) {
     uVar8 = 0x80;
     if (0x7f < uVar4) {
      uVar8 = uVar4; }
     uVar9 = (uint)((ulong)uVar8 * 6 >> 0x10);
     uVar7 = F_FC980((uint)((ulong)uVar8 * 6));
     if ((uVar9 == 0xffff) && (uVar7 == 0xffff)) {
      return 0; }
     *(uint *)(uVar7 + 4) = uVar8;
     uVar8 = F_FC426(uVar7,uVar9);
     uVar8 = F_FC446(uVar8);
     F_FC609(uVar8 + 6,uVar9);
     local_6 = _m5c0a; }
    uVar11 = (u16)((ulong)local_6 >> 0x10);
    local_a = local_6;
    puVar10 = (uint *)local_6; } while( true ); } }
 return 0;
/* ==== FC609 FC42:01E9 F_FC609 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
void F_FC609(uint param_1,uint param_2)
 
 if (param_2 == 0 && param_1 == 0) {
  return; }
 uVar1 = F_FC426(param_1,param_2);
 uVar9 = in_DX - (uint)(uVar1 < 6);
 puVar2 = (uint *)F_FC446(uVar1 - 6);
 local_6 = (uint *)C22(uVar9,puVar2);
 local_a = _m5c0a;
 uVar1 = uVar9;
 do {
  uVar3 = F_FC426((uint)puVar2,uVar9);
  uVar13 = uVar1;
  uVar4 = F_FC426((uint)(uint *)local_a,local_a._2_2_);
  if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
   uVar3 = F_FC426((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = F_FC426(*local_a,((uint *)local_a)[1]);
   if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_c73f; }
  uVar3 = F_FC426((uint)(uint *)local_a,local_a._2_2_);
  uVar13 = uVar1;
  uVar4 = F_FC426(*local_a,((uint *)local_a)[1]);
  if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
   uVar3 = F_FC426((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = F_FC426((uint)(uint *)local_a,local_a._2_2_);
   if ((uVar1 < uVar13) || ((uVar13 == uVar1 && (uVar4 <= uVar3)))) {
LAB_f000_c73f:
    lVar14 = (ulong)puVar2[2] * 6;
    uVar1 = F_FC426((uint)puVar2,uVar9);
    uVar3 = F_FC446(uVar1);
    uVar10 = (uint)((ulong)lVar14 >> 0x10);
    uVar3 = uVar3 + (int)lVar14;
    lVar14 = (ulong)((uint *)local_a)[2] * 6;
    uVar1 = F_FC426((uint)(uint *)local_a,local_a._2_2_);
    uVar4 = F_FC446(uVar1);
    uVar11 = (uint)((ulong)lVar14 >> 0x10);
    uVar4 = uVar4 + (int)lVar14;
    uVar1 = uVar11;
    uVar5 = F_FC426((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar6 = F_FC426(uVar4,uVar11);
    if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
     uVar5 = F_FC426(uVar3,uVar10);
     uVar13 = uVar1;
     uVar6 = F_FC426(uVar4,uVar11);
     if (uVar1 < uVar13) {
      D_580E = 1;
      return; }
     if ((uVar13 == uVar1) && (uVar6 < uVar5)) {
      D_580E = 1;
      return; } }
    uVar5 = F_FC426((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar6 = F_FC426(*local_a,((uint *)local_a)[1]);
    if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
     uVar5 = F_FC426(uVar3,uVar10);
     uVar13 = uVar1;
     uVar6 = F_FC426(*local_a,((uint *)local_a)[1]);
     if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 < uVar5)))) {
      D_580E = 1;
      return; } }
    iVar7 = F_FC426((uint)puVar2,uVar9);
    uVar13 = uVar1;
    iVar8 = F_FC426(*local_a,((uint *)local_a)[1]);
    if ((uVar13 != uVar1) || (iVar7 != iVar8)) {
     uVar5 = F_FC426((uint)puVar2,uVar9);
     uVar13 = uVar1;
     uVar6 = F_FC426((uint)(uint *)local_a,local_a._2_2_);
     if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 <= uVar5)))) {
      uVar5 = F_FC426(uVar3,uVar10);
      uVar13 = uVar1;
      uVar6 = F_FC426(uVar4,uVar11);
      if (uVar13 <= uVar1) {
       if (uVar13 != uVar1) {
        _m5c0a = local_a;
        return; }
       if (uVar5 <= uVar6) {
        _m5c0a = local_a;
        return; } } }
     iVar7 = F_FC426(uVar3,uVar10);
     uVar3 = uVar1;
     iVar8 = F_FC426(*local_a,((uint *)local_a)[1]);
     puVar12 = (uint *)local_a;
     uVar13 = local_a._2_2_;
     if ((uVar3 == uVar1) && (iVar7 == iVar8)) {
      puVar2[2] = puVar2[2] + *(int *)((int)*(undefined4 *)local_a + 4);
      puVar12 = (uint *)*(uint **)local_a;
      uVar13 = (uint)((ulong)*(uint **)local_a >> 0x10); }
     uVar1 = puVar12[1];
     *local_6 = *puVar12;
     puVar2[1] = uVar1;
     iVar7 = F_FC426(uVar4,uVar11);
     uVar13 = uVar1;
     iVar8 = F_FC426((uint)puVar2,uVar9);
     if ((uVar13 == uVar1) && (iVar7 == iVar8)) {
      ((uint *)local_a)[2] = ((uint *)local_a)[2] + puVar2[2];
      uVar9 = puVar2[1];
      puVar2 = (uint *)*local_6; }
     *local_a = (uint)puVar2;
     ((uint *)local_a)[1] = uVar9; }
    _m5c0a = local_a;
    return; }
   uVar3 = F_FC426((uint)puVar2,uVar9);
   uVar13 = uVar1;
   uVar4 = F_FC426(*local_a,((uint *)local_a)[1]);
   if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_c73f; }
  uVar1 = ((uint *)local_a)[1];
  local_a = (uint *)C22(uVar1,(uint *)*local_a); } while( true );
/* ==== FC980 FC42:0560 F_FC980 (no caller found) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
uint F_FC980(uint param_1)
 
 uVar1 = D_0946;
 if (param_1 != 0) {
  if ((D_094C == 0) && (D_094A < param_1)) {
   D_57CE = 0xc;
   uVar1 = 0xffff; }
  else {
   bVar2 = D_094A < param_1;
   D_094A = D_094A - param_1;
   D_094C = D_094C - (uint)bVar2;
   if (D_0946 + param_1 < D_0946) {
    D_0948 = D_0948 + 0x1000; }
   _m0d46 = C22(D_0948,D_0946 + param_1); } }
 return uVar1;
/* ==== FCA00 FCA0:0000 F_FCA00 */
/* WARNING: Instruction at (ram,0x000fca7b) overlaps instruction at (ram,0x000fca7a)
  */
undefined2 F_FCA00(int *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 piVar2 = (int *)param_1;
 if ((((*(byte *)(piVar2 + 5) & 6) == 2) && (piVar2[3] != 0 || piVar2[4] != 0)) &&
  (0 < *param_1 - piVar2[3])) {
  piVar2[2] = 0x200;
  iVar1 = piVar2[4];
  *param_1 = piVar2[3];
  piVar2[1] = iVar1;
  F_FCA80(); }
 *(byte *)(piVar2 + 5) = *(byte *)(piVar2 + 5) | 0x20;
 return 0xffff;
/* ==== FCA80 FCA8:0000 F_FCA80 */
undefined2 F_FCA80(void)
 return 0;
/* ==== FCA8E FCA8:000E F_FCA8E (no caller found) */
undefined2 F_FCA8E(undefined2 param_1,undefined2 param_2)
 
 if (D_56C0 == 0x20) {
  return 1; }
 iVar1 = D_56C0 * 4;
 D_56C0 = D_56C0 + 1;
 *(u16 *)(iVar1 + 0x5640) = param_1;
 *(u16 *)(iVar1 + 0x5642) = param_2;
 return 0;
/* ==== FCABB FCA8:003B F_FCABB */
void F_FCABB(void)
 
 while (0 < D_56C0) {
  D_56C0 = D_56C0 + -1;
  puVar1 = (u16 *)(D_56C0 * 4 + 0x5640);
  (*(code *)*puVar1)(0xfca8); }
 return;
/* ==== FCADA FCAD:000A F_FCADA */
void F_FCADA(void)
 
 pcVar2 = (char *)F_FB39B();
 local_12 = (char *)C22(in_DX,pcVar2);
 if (*local_12 != -1) {
  bVar1 = true;
  while (bVar1) {
   local_8 = local_12;
   local_12 = F_FCE6E(local_12,(int *)C22(unaff_SS,&local_e),
            (char *)C22(unaff_SS,&local_3),(int *)C22(unaff_SS,&local_a));
   local_8 = local_12;
   if (local_3 == -0x7c) {
    F_FCB84((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -0x7a) {
    F_FCBD1((byte *)C22(local_c,local_e));
    local_12 = local_8; }
   else if (local_3 == -1) {
    bVar1 = false; }
   else {
    F_FB237();
    local_12 = local_8; } } }
 return;
/* ==== FCB84 FCAD:00B4 F_FCB84 */
void near F_FCB84(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 F_FCE23(pbVar2 + 3,uVar3,C11(pbVar2[1],bVar1),(int *)C22(unaff_SS,&local_4),
     in_stack_00000006 - 3);
 return;
/* ==== FCBD1 FCAD:0101 F_FCBD1 */
void near F_FCBD1(byte *param_1)
 
 uVar3 = (u16)((ulong)param_1 >> 0x10);
 pbVar2 = (byte *)param_1;
 bVar1 = *param_1;
 param_1 = (byte *)C22(uVar3,pbVar2 + 2);
 local_4 = (uint)*param_1;
 F_FCCC4((char *)C22(uVar3,pbVar2 + 3),C11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
     (char *)C22(in_stack_0000000a,in_stack_00000008));
 return;
/* ==== FCC24 FCAD:0154 F_FCC24 */
undefined1 * near F_FCC24(undefined1 *param_1)
 
 iVar2 = F_FB393();
 if (iVar2 != 3) {
  F_FB237(); }
 puVar1 = (u8 *)param_1;
 param_1 = (u8 *)C22(param_1._2_2_,(u8 *)param_1 + 1);
 uVar3 = C11(puVar1[2],*param_1);
 puVar1 = puVar1 + 3;
 param_1 = (u8 *)C22(param_1._2_2_,puVar1);
 F_FCF87(puVar1,param_1._2_2_,(uint *)C22(unaff_SS,&local_4),
     (uint *)C22(unaff_SS,&local_6),1);
 F_FCFAB(local_4,local_6,(int *)C22(unaff_SS,&local_a));
 bVar4 = CARRY2(local_a,uVar3);
 local_a = local_a + uVar3;
 local_8 = local_8 + bVar4;
 F_FCFD3(local_a,local_8,(uint *)C22(unaff_SS,&local_4),(uint *)C22(unaff_SS,&local_6),1)
 ;
 F_FCF38(local_4,local_6,(uint *)C22(unaff_SS,&param_1),1);
 return param_1;
/* ==== FCCC4 FCAD:01F4 F_FCCC4 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
char * __cdecl16near
F_FCCC4(char *param_1,u16 param_2,int *param_3,u16 param_4,char *param_5)
 
 pcVar5 = param_1;
 if (*param_5 != '\0') {
  D_5810 = 0;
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
    if (D_5810 == 0x14) {
     F_FCE23((u8 *)&D_5812,0x40,param_2,(int *)C22(param_4,param_3),0x14);
     D_5810 = 0;
     _m5c26 = &D_5812; }
    pcVar3 = _m5c26;
    param_1 = (char *)C22(param_1._2_2_,(char *)param_1 + 1);
    _m5c26 = (char *)C22(_m5c28,D_5826 + 1);
    *pcVar3 = *pcVar5;
    D_5810 = D_5810 + 1;
    iVar8 = iVar8 + -1; } }
  else {
   param_1 = (char *)C22(uVar7,pcVar4 + 4);
   for (iVar8 = 1; iVar8 <= C11(cVar2,cVar1); iVar8 = iVar8 + 1) {
    param_1 = F_FCCC4(param_1,param_2,param_3,param_4,param_5); } } }
 if (0 < (int)D_5810) {
  F_FCE23((u8 *)&D_5812,0x40,param_2,(int *)C22(param_4,param_3),D_5810
     );
  D_5810 = 0;
  _m5c26 = &D_5812; }
 return param_1;
/* ==== FCE23 FCAD:0353 F_FCE23 */
void __cdecl16near
F_FCE23(u16 param_1,u16 param_2,u16 param_3,int *param_4,uint param_5)
 
 puVar1 = (u16 *)*param_4;
 F_FCF87(param_1,param_2,(u16 *)C22(unaff_SS,&local_4),
     (u16 **)C22(unaff_SS,&local_6),1);
 F_FB372(local_4,local_6,param_3,puVar1,param_5);
 *param_4 = (int)puVar1 + param_5;
 return;
/* ==== FCE6E FCAD:039E F_FCE6E */
char * near F_FCE6E(char *param_1,int *param_2,char *param_3,int *param_4)
 
 if (*param_1 == -1) {
  *param_3 = -1; }
 else {
  if (*param_1 != -0x76) {
   if (*param_1 == -2) {
    param_1 = F_FCC24(param_1); }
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
/* ==== FCF38 FCAD:0468 F_FCF38 */
void near F_FCF38(uint param_1,uint param_2,uint *param_3,int param_4)
 
 if (param_4 == 0) {
  if (param_1 != 0x40) {
   F_FB237();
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
/* ==== FCF87 FCAD:04B7 F_FCF87 */
void __cdecl16near
F_FCF87(u16 param_1,u16 param_2,u16 *param_3,u16 *param_4,int param_5)
 if (param_5 == 0) {
  param_2 = 0x40; }
 *param_3 = param_2;
 *param_4 = param_1;
 return;
/* ==== FCFAB FCAD:04DB F_FCFAB */
void near F_FCFAB(uint param_1,uint param_2,int *param_3)
 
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
/* ==== FCFD3 FCAD:0503 F_FCFD3 */
void near F_FCFD3(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)
 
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
/* ==== FD01E FCAD:054E F_FD01E (no caller found) */
/* WARNING: Instruction at (ram,0x000fd03c) overlaps instruction at (ram,0x000fd03b)
  */
undefined2 near F_FD01E(void)
 F_FB393();
 return 1;
/* ==== FD042 FD04:0002 F_FD042 */
void F_FD042(void)
 
 F_FCA80();
 if (in_stack_0000000a != 0) {
  F_FB237(); }
 return;
/* ==== FFFF0 FFFF:0000 F_FFFF0 */
/* WARNING: Stack frame is not setup normally: Input value of stackpointer is not used */
/* WARNING: This function may have set the stack pointer */
void F_FFFF0(void)
 
 D_782E = 0xfa18;
 D_782C = 0xb254;
 init_v50();
 D_782E = 0xe01a;
 uVar9 = 0xfcad;
 D_782C = 0xb259;
 F_FCADA();
 D_0944 = 0;
 D_0956 = (u8 *)0x5830;
 D_0954 = 0x2000;
 puVar8 = (u16 *)0x6;
 COPYWORDS(0x2723);
 D_782E = 0xb28a;
 F_FB311();
 if ((D_0954 & 0xfffe) < 0x40) {
  uVar5 = 0x95e;
  uVar4 = 0x15;
  puVar8 = (u16 *)(u8 *)0x7830; }
 else {
  puVar8 = (u16 *)&D_782E;
  D_782E = 0;
  D_0948 = 0x7c3;
  D_0946 = 0;
  uVar6 = D_095C - 0x7c2;
  if (D_095C + 1U < 0x7c3 || uVar6 == 0) {
   uVar5 = 0x973;
   uVar4 = 0x16; }
  else {
   uVar4 = 4;
   D_094A = uVar6 * 0x10;
   D_094C = uVar6 >> 0xc;
   uVar5 = 0;
   D_782E = 0xfcad;
   D_782C = 0xb2e4;
   D_782E = F_FC2D0();
   D_782C = 0xfc2d;
   uVar9 = 0xfc35;
   D_782A = 0xb2ea;
   F_FC350();
   puVar8 = (u16 *)&D_782E; } }
 while( true ) {
  *(u16 *)((int)puVar8 + -2) = 1;
  *(u16 *)((int)puVar8 + -4) = uVar4;
  *(u16 *)((int)puVar8 + -6) = 0x40;
  *(u16 *)((int)puVar8 + -8) = uVar5;
  *(u16 *)((int)puVar8 + -10) = uVar9;
  uVar9 = 0xfd04;
  *(u16 *)((int)puVar8 + -0xc) = 0xb2f6;
  puVar2 = (u8 *)F_FD042();
  uVar5 = *(u16 *)((int)puVar8 + -8);
  puVar7 = (u8 *)((int)puVar8 + (-4 - (int)puVar2));
  if ((puVar2 <= (u8 *)((int)puVar8 + -4)) && (D_0956 <= puVar7)) break;
  uVar5 = 0x989;
  uVar4 = 0x19;
  puVar8 = (u16 *)((int)puVar8 + -4); }
 *(u16 *)(puVar7 + -2) = *(u16 *)((int)puVar8 + -6);
 *(u16 *)(puVar7 + -4) = uVar5;
 return;