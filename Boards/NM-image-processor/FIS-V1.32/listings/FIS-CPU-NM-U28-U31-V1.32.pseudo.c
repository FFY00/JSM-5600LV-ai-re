/* FIS CPU V1.32, NM board U28 + U31. C-like text made by Ghidra 12.2, with names from ../tools/names.txt.
   A reading aid only: not compilable. The listing (.asm) is the reference.
   Names: F_<linear address>_<name>. DAT_0000_18b4 is offset 14B4 in the data segment (0040).
   "BRANCH LOST" marks routines where Ghidra drops one branch, because the compiler jumps into the
   middle of an instruction there. Read those places in the listing. */

/* ==== F_F0000_bus_message f000:0000 */
void __cdecl16far F_F0000_bus_message(void)
{
  char *pcVar1;
  byte *pbVar2;
  char cVar3;
  undefined2 uVar4;
  int iVar5;
  char *pcVar6;
  byte *pbVar7;
  bool bVar8;
  cVar3 = F_F8B89_bus_is_empty();
  if (cVar3 == '\0') {
    F_F8A78_bus_get_message(&DAT_0000_182a);
    bVar8 = true;
    pcVar6 = (char *)0x3e;
    iVar5 = 0x48;
    do {
      if (iVar5 == 0) break;
      iVar5 = iVar5 + -1;
      pcVar1 = pcVar6;
      pcVar6 = pcVar6 + 1;
      bVar8 = DAT_0000_182a == *pcVar1;
    } while (!bVar8);
    if (bVar8) {
                          switch((undefined4)*(undefined2 *)(pcVar6 + (0x8e - iVar5))) {
      case 0xf0116:
        bVar8 = true;
        pbVar7 = (byte *)0x130;
        iVar5 = 0x11;
        do {
          if (iVar5 == 0) break;
          iVar5 = iVar5 + -1;
          pbVar2 = pbVar7;
          pbVar7 = pbVar7 + 1;
          bVar8 = DAT_0000_182b == *pbVar2;
        } while (!bVar8);
        if (bVar8) {
                              switch((undefined4)*(undefined2 *)(pbVar7 + (0x20 - iVar5))) {
          case 0xf0163:
            F_F1ECB_msg_1E10(&DAT_0000_182a);
            break;
          case 0xf016f:
            F_F06C3_msg_1E80_gun_bias_adj(&DAT_0000_182a);
            break;
          case 0xf017b:
            F_F06F2(&DAT_0000_182a);
            break;
          case 0xf0187:
            F_F0721(&DAT_0000_182a);
            break;
          case 0xf0193:
            F_F0750(&DAT_0000_182a);
            break;
          case 0xf019f:
            F_F077F(&DAT_0000_182a);
            break;
          case 0xf01ab:
            F_F07C0(&DAT_0000_182a);
            break;
          case 0xf01b7:
            F_F07F6(&DAT_0000_182a);
            break;
          case 0xf01c3:
            F_F082C(&DAT_0000_182a);
            break;
          case 0xf01cf:
            F_F0862(&DAT_0000_182a);
            break;
          case 0xf01db:
            F_F0881(&DAT_0000_182a);
          }
        }
        break;
      case 0xf01e7:
        if (DAT_0000_182b < 0xb) {
                              switch(DAT_0000_182b) {
          case 0:
            F_F0A97_msg_1F00_wd(&DAT_0000_182a);
            break;
          case 1:
            F_F08A0(&DAT_0000_182a);
            break;
          case 3:
            F_F0987(&DAT_0000_182a);
            break;
          case 6:
            F_F0922(&DAT_0000_182a);
            break;
          case 10:
            F_F08E1(&DAT_0000_182a);
          }
        }
        break;
      case 0xf024e:
        F_F529E((uint)(DAT_0000_182b != 0xff));
        F_F5D36_mark_something_new();
        break;
      case 0xf026c:
        F_F079E(&DAT_0000_182a);
        break;
      case 0xf0278:
        F_F0B77(&DAT_0000_182a);
        break;
      case 0xf0284:
        F_F11EA(&DAT_0000_182a);
        break;
      case 0xf0290:
        F_F0BBF_msg_42_evac_request(&DAT_0000_182a);
        break;
      case 0xf029c:
        F_F0C5F(&DAT_0000_182a);
        break;
      case 0xf02a8:
        F_F0C97_msg_44_vacuum_mode(&DAT_0000_182a);
        break;
      case 0xf02b4:
        F_F0D33(&DAT_0000_182a);
        break;
      case 0xf02c0:
        F_F0D6B(&DAT_0000_182a);
        break;
      case 0xf02cc:
        F_F0DE7(&DAT_0000_182a);
        break;
      case 0xf02d8:
        F_F0E2F(&DAT_0000_182a);
        break;
      case 0xf02e4:
        F_F0E84(&DAT_0000_182a);
        break;
      case 0xf02f0:
        F_F0ECC(&DAT_0000_182a);
        break;
      case 0xf02fc:
        F_F0F14(&DAT_0000_182a);
        break;
      case 0xf0308:
        F_F0F4D(&DAT_0000_182a);
        break;
      case 0xf0314:
        F_F0F95(&DAT_0000_182a);
        break;
      case 0xf0320:
        F_F0FDD_msg_4F_image_signal(&DAT_0000_182a);
        break;
      case 0xf032c:
        F_F1043(&DAT_0000_182a);
        break;
      case 0xf0338:
        F_F10A7(&DAT_0000_182a);
        break;
      case 0xf0344:
        F_F1112(&DAT_0000_182a);
        break;
      case 0xf0350:
        F_F11A2(&DAT_0000_182a);
        break;
      case 0xf035c:
        F_F115A(&DAT_0000_182a);
        break;
      case 0xf0368:
        if (DAT_0000_182b == 2) {
          uVar4 = 0;
        }
        else {
          if (DAT_0000_182b != 4) {
            return;
          }
          uVar4 = 1;
        }
        F_F6B21_set_mains_60Hz(uVar4);
        break;
      case 0xf038a:
        F_F1BCD(&DAT_0000_182a);
        break;
      case 0xf0396:
        F_F10CA(&DAT_0000_182a);
        break;
      case 0xf03a2:
        F_F1232(&DAT_0000_182a);
        break;
      case 0xf03ae:
        F_F127A(&DAT_0000_182a);
        break;
      case 0xf03ba:
        F_F0DA3(&DAT_0000_182a);
        break;
      case 0xf03c6:
        F_F0DC5(&DAT_0000_182a);
        break;
      case 0xf03d2:
        F_F0ACB_msg_63_vacuum_status(&DAT_0000_182a);
        break;
      case 0xf03de:
        F_F0B33_msg_64_evac_fault(&DAT_0000_182a);
        break;
      case 0xf03ea:
        F_F0B55_msg_65_evac_switches(&DAT_0000_182a);
        break;
      case 0xf03f6:
        iVar5 = F_F7D60();
        if (iVar5 != 0) {
          F_F7DD6_msg_61_meter_bars(DAT_0000_182b,DAT_0000_182c);
        }
        break;
      case 0xf0414:
        F_F0B11_msg_67_airlock_status(&DAT_0000_182a);
        break;
      case 0xf0420:
        F_F1F84(&DAT_0000_182a);
        break;
      case 0xf042c:
        F_F302B_msg_6B_line_profile(&DAT_0000_182a);
        break;
      case 0xf0439:
        if (DAT_0000_182b - 8 < 5) {
                              F_F2B89_msg_6E_lv_tables(&DAT_0000_182a);
        }
        break;
      case 0xf0468:
        F_F159F(&DAT_0000_182a);
        break;
      case 0xf0474:
        bVar8 = true;
        pbVar7 = (byte *)0x48e;
        iVar5 = 0xe;
        do {
          if (iVar5 == 0) break;
          iVar5 = iVar5 + -1;
          pbVar2 = pbVar7;
          pbVar7 = pbVar7 + 1;
          bVar8 = DAT_0000_182b == *pbVar2;
        } while (!bVar8);
        if (bVar8) {
                              switch((undefined4)*(undefined2 *)(pbVar7 + (0x1a - iVar5))) {
          case 0xf04b8:
            F_F15E7_msg_7100_lv(&DAT_0000_182a);
            break;
          case 0xf04c4:
            F_F180B(&DAT_0000_182a);
            break;
          case 0xf04d0:
            F_F1634(&DAT_0000_182a);
            break;
          case 0xf04dc:
            F_F16BF(&DAT_0000_182a);
            break;
          case 0xf04e8:
            F_F1669(&DAT_0000_182a);
            break;
          case 0xf04f4:
            F_F168B_msg_7107_lv_pressure(&DAT_0000_182a);
            break;
          case 0xf0500:
            F_F16DE(&DAT_0000_182a);
            break;
          case 0xf050c:
            F_F16FD(&DAT_0000_182a);
            break;
          case 0xf0518:
            F_F1720();
            break;
          case 0xf051f:
            F_F1736(&DAT_0000_182a);
            break;
          case 0xf052b:
            F_F1755(&DAT_0000_182a);
            break;
          case 0xf0537:
            F_F178C(&DAT_0000_182a);
            break;
          case 0xf0543:
            F_F17C3_msg_71C1_lv_table(&DAT_0000_182a);
            break;
          case 0xf054f:
            F_F17F5();
          }
        }
        break;
      case 0xf0556:
        F_F1AE2_msg_72_scan(&DAT_0000_182a);
        break;
      case 0xf0562:
        F_F1C04(&DAT_0000_182a);
        break;
      case 0xf056e:
        F_F1C5E(&DAT_0000_182a);
        break;
      case 0xf057a:
        F_F1CA0_msg_75(&DAT_0000_182a);
        break;
      case 0xf0586:
        F_F1D39_msg_77(&DAT_0000_182a);
        break;
      case 0xf0592:
        F_F1E82(&DAT_0000_182a);
        break;
      case 0xf059e:
        F_F12C2_msg_80_accv(&DAT_0000_182a);
        break;
      case 0xf05aa:
        F_F12FC(&DAT_0000_182a);
        break;
      case 0xf05b6:
        F_F131E(&DAT_0000_182a);
        break;
      case 0xf05c2:
        F_F1340(&DAT_0000_182a);
        break;
      case 0xf05ce:
        F_F1362(&DAT_0000_182a);
        break;
      case 0xf05da:
        F_F13A6(&DAT_0000_182a);
        break;
      case 0xf05e6:
        F_F1384(&DAT_0000_182a);
        break;
      case 0xf05f2:
        F_F13C8(&DAT_0000_182a);
        break;
      case 0xf05fe:
        F_F1430_msg_88_spot_size(&DAT_0000_182a);
        break;
      case 0xf060a:
        F_F1464(&DAT_0000_182a);
        break;
      case 0xf0616:
        F_F14A4(&DAT_0000_182a);
        break;
      case 0xf0622:
        F_F14C3(&DAT_0000_182a);
        break;
      case 0xf062e:
        F_F14E2(&DAT_0000_182a);
        break;
      case 0xf063a:
        F_F13EA_msg_8D_mag(&DAT_0000_182a);
        break;
      case 0xf0645:
        F_F0A59(&DAT_0000_182a);
        break;
      case 0xf0650:
        F_F0A78(&DAT_0000_182a);
        break;
      case 0xf065b:
        F_F09F6(&DAT_0000_182a);
        break;
      case 0xf0666:
        F_F0A15(&DAT_0000_182a);
        break;
      case 0xf0671:
        F_F0A37(&DAT_0000_182a);
        break;
      case 0xf067c:
        F_F1580(&DAT_0000_182a);
        break;
      case 0xf0687:
        F_F1504(&DAT_0000_182a);
        break;
      case 0xf0692:
        F_F1523(&DAT_0000_182a);
        break;
      case 0xf069d:
        F_F1542(&DAT_0000_182a);
        break;
      case 0xf06a8:
        F_F1561(&DAT_0000_182a);
        break;
      case 0xf06b3:
        F_F1840_msg_EF_version(&DAT_0000_182a);
      }
    }
  }
  return;
}

/* ==== F_F06C3_msg_1E80_gun_bias_adj f000:06c3 */
void __cdecl16far F_F06C3_msg_1E80_gun_bias_adj(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F5669(CONCAT11(*(undefined1 *)((int)param_1 + 2),*(undefined1 *)((int)param_1 + 3)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F06F2 f000:06f2 */
void __cdecl16far F_F06F2(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F5688(CONCAT11(*(undefined1 *)((int)param_1 + 2),*(undefined1 *)((int)param_1 + 3)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0721 f000:0721 */
void __cdecl16far F_F0721(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F56A7(CONCAT11(*(undefined1 *)((int)param_1 + 2),*(undefined1 *)((int)param_1 + 3)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0750 f000:0750 */
void __cdecl16far F_F0750(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F56C6(CONCAT11(*(undefined1 *)((int)param_1 + 2),*(undefined1 *)((int)param_1 + 3)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F077F f000:077f */
void __cdecl16far F_F077F(undefined4 param_1)
{
  F_F56E5(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F079E f000:079e */
void __cdecl16far F_F079E(undefined4 param_1)
{
  F_F5780((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F07C0 f000:07c0 */
void __cdecl16far F_F07C0(undefined4 param_1)
{
  byte bVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  bVar1 = *(byte *)((int)param_1 + 3);
  if (*(char *)((int)param_1 + 2) == '\0') {
    F_F5704((uint)bVar1);
  }
  else {
    F_F5723((uint)bVar1);
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F07F6 f000:07f6 */
void __cdecl16far F_F07F6(undefined4 param_1)
{
  byte bVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  bVar1 = *(byte *)((int)param_1 + 3);
  if (*(char *)((int)param_1 + 2) == '\0') {
    F_F5742((uint)bVar1);
  }
  else {
    F_F5761((uint)bVar1);
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F082C f000:082c */
void __cdecl16far F_F082C(undefined4 param_1)
{
  byte bVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  bVar1 = *(byte *)((int)param_1 + 3);
  if (*(char *)((int)param_1 + 2) == '\0') {
    F_F579F((uint)bVar1);
  }
  else {
    F_F57BE((uint)bVar1);
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0862 f000:0862 */
void __cdecl16far F_F0862(undefined4 param_1)
{
  F_F57DD(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0881 f000:0881 */
void __cdecl16far F_F0881(undefined4 param_1)
{
  F_F57FC(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F08A0 f000:08a0 */
void __cdecl16far F_F08A0(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  F_F5514((uint)*(byte *)(iVar1 + 5));
  F_F5533((uint)*(byte *)(iVar1 + 7));
  F_F54F5((uint)*(byte *)(iVar1 + 3));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F08E1 f000:08e1 */
void __cdecl16far F_F08E1(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  F_F5571((uint)*(byte *)(iVar1 + 5));
  F_F5590((uint)*(byte *)(iVar1 + 7));
  F_F5552((uint)*(byte *)(iVar1 + 3));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0922 f000:0922 */
void __cdecl16far F_F0922(undefined4 param_1)
{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined2 uVar4;
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  bVar1 = *(byte *)(iVar3 + 3);
  bVar2 = *(byte *)(iVar3 + 3);
  F_F55CE(*(undefined2 *)(iVar3 + 0x44));
  F_F55ED(*(undefined2 *)(iVar3 + 0x46));
  F_F55AF((uint)(byte)((bVar1 & 0xf) * '\b' + (char)((int)(uint)bVar2 >> 4)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0987 f000:0987 */
void __cdecl16far F_F0987(undefined4 param_1)
{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined2 uVar4;
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  bVar1 = *(byte *)(iVar3 + 3);
  bVar2 = *(byte *)(iVar3 + 3);
  F_F562B((uint)*(byte *)(iVar3 + 5));
  F_F564A((uint)*(byte *)(iVar3 + 7));
  F_F560C((uint)(byte)((bVar1 & 0xf) * '\x03' + (char)((int)(uint)bVar2 >> 4)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F09F6 f000:09f6 */
void __cdecl16far F_F09F6(undefined4 param_1)
{
  F_F52BD(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A15 f000:0a15 */
void __cdecl16far F_F0A15(undefined4 param_1)
{
  F_F521D((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A37 f000:0a37 */
void __cdecl16far F_F0A37(undefined4 param_1)
{
  F_F5248((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A59 f000:0a59 */
void __cdecl16far F_F0A59(undefined4 param_1)
{
  F_F51C7(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A78 f000:0a78 */
void __cdecl16far F_F0A78(undefined4 param_1)
{
  F_F51F2(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A97_msg_1F00_wd f000:0a97 */
void __cdecl16far F_F0A97_msg_1F00_wd(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F50B7(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  F_F6CB3_photo_text(4,*(uint *)((int)param_1 + 0x42),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F0ACB_msg_63_vacuum_status f000:0acb */
void __cdecl16far F_F0ACB_msg_63_vacuum_status(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F4A97((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  if (*(char *)((int)param_1 + 1) == '\x05') {
    F_F6CB3_photo_text(10,0,(undefined1 *)0x0,0);
    F_F4B9B(0);
  }
  return;
}

/* ==== F_F0B11_msg_67_airlock_status f000:0b11 */
void __cdecl16far F_F0B11_msg_67_airlock_status(undefined4 param_1)
{
  F_F4D01((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0B33_msg_64_evac_fault f000:0b33 */
void __cdecl16far F_F0B33_msg_64_evac_fault(undefined4 param_1)
{
  F_F4AC2((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0B55_msg_65_evac_switches f000:0b55 */
void __cdecl16far F_F0B55_msg_65_evac_switches(undefined4 param_1)
{
  F_F4AE1((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0B77 f000:0b77 */
int __cdecl16far F_F0B77(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F4DC7((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0BBF_msg_42_evac_request f000:0bbf */
void __cdecl16far F_F0BBF_msg_42_evac_request(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    F_F4D2C((int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2);
    F_F5D36_mark_something_new();
  }
  else if (cVar1 == -0x80) {
    DAT_0000_1722 = 1;
    DAT_0000_040c = 0;
  }
  return;
}

/* ==== F_F0C0B_answer_evac_request f000:0c0b */
void __cdecl16far F_F0C0B_answer_evac_request(void)
{
  if (DAT_0000_040c == 1) {
    F_F4B00_set_FB_evac_request();
    F_F5D36_mark_something_new();
  }
  else {
    F_F379F_bus_send_2_checked(0x4201);
  }
  return;
}

/* ==== F_F0C35_pc_watchdog_check f000:0c35 */
void __cdecl16far F_F0C35_pc_watchdog_check(void)
{
  if (DAT_0000_040c == 1) {
    DAT_0000_040c = 0;
  }
  else {
    F_F1FC1_pc_watchdog_stop();
    F_F379F_bus_send_2_checked(0x77e1);
  }
  return;
}

/* ==== F_F0C5F f000:0c5f */
void __cdecl16far F_F0C5F(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    F_F4D4B((int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0C97_msg_44_vacuum_mode f000:0c97 */
void __cdecl16far F_F0C97_msg_44_vacuum_mode(undefined4 param_1)
{
  char cVar1;
  int iVar2;
  undefined2 uVar3;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  cVar1 = *(char *)(iVar2 + 1);
  if ((cVar1 != '\0') && (cVar1 != '\x01')) {
    if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
      F_F4A78((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      F_F4B9B(0);
      F_F5D36_mark_something_new();
      F_F6CB3_photo_text(10,0,(undefined1 *)0x0,0);
      F_F6CB3_photo_text(0x14,(int)(uint)*(byte *)(iVar2 + 1) >> 2,(undefined1 *)0x0,0);
    }
    else if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
      F_F4D6A((int)(*(byte *)(iVar2 + 1) & 0xf) >> 2);
      F_F5D36_mark_something_new();
    }
  }
  return;
}

/* ==== F_F0D33 f000:0d33 */
void __cdecl16far F_F0D33(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    F_F4D89((int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0D6B f000:0d6b */
void __cdecl16far F_F0D6B(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    F_F4DA8((int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0DA3 f000:0da3 */
void __cdecl16far F_F0DA3(undefined4 param_1)
{
  F_F4EA5((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0DC5 f000:0dc5 */
void __cdecl16far F_F0DC5(undefined4 param_1)
{
  F_F4EC4((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0DE7 f000:0de7 */
int __cdecl16far F_F0DE7(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F4F9B((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0E2F f000:0e2f */
void __cdecl16far F_F0E2F(undefined4 param_1)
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
    F_F5017((int)uVar2 >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0E84 f000:0e84 */
int __cdecl16far F_F0E84(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F508C((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0ECC f000:0ecc */
int __cdecl16far F_F0ECC(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F5061((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0F14 f000:0f14 */
void __cdecl16far F_F0F14(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  if ((*(byte *)((int)param_1 + 1) & 0xf0) == 0x80) {
    F_F5133(*(byte *)((int)param_1 + 1) & 0xf);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0F4D f000:0f4d */
int __cdecl16far F_F0F4D(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F52E8((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0F95 f000:0f95 */
int __cdecl16far F_F0F95(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F517D((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0FDD_msg_4F_image_signal f000:0fdd */
/* BRANCH LOST at F000:101C (other way: sub ax, ax) */
void __cdecl16far F_F0FDD_msg_4F_image_signal(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F5351(*(byte *)((int)param_1 + 1) & 0x1f);
  F_F5D36_mark_something_new();
  F_F6A50_out_210_bit7('\x01');
  F_F6CB3_photo_text(9,*(byte *)((int)param_1 + 1) & 0x1f,(undefined1 *)0x0,0);
  return;
}

/* ==== F_F1043 f000:1043 */
int __cdecl16far F_F1043(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F5370((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      F_F5D36_mark_something_new();
      iVar1 = F_F6CB3_photo_text(0x15,(int)(uint)*(byte *)(iVar1 + 1) >> 2,(undefined1 *)0x0,0);
    }
  }
  return iVar1;
}

/* ==== F_F10A7 f000:10a7 */
void __cdecl16far F_F10A7(undefined4 param_1)
{
  F_F5410(*(byte *)((int)param_1 + 1) & 0xf);
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F10CA f000:10ca */
int __cdecl16far F_F10CA(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F53C6((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F1112 f000:1112 */
int __cdecl16far F_F1112(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F543B((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F115A f000:115a */
int __cdecl16far F_F115A(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F545A((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F11A2 f000:11a2 */
int __cdecl16far F_F11A2(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F5479((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F11EA f000:11ea */
int __cdecl16far F_F11EA(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F5498((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F1232 f000:1232 */
int __cdecl16far F_F1232(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F54B7((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F127A f000:127a */
int __cdecl16far F_F127A(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F54D6((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F12C2_msg_80_accv f000:12c2 */
void __cdecl16far F_F12C2_msg_80_accv(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F4DE6((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  F_F6CB3_photo_text(2,(uint)*(byte *)((int)param_1 + 1),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F12FC f000:12fc */
void __cdecl16far F_F12FC(undefined4 param_1)
{
  F_F4E05((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F131E f000:131e */
void __cdecl16far F_F131E(undefined4 param_1)
{
  F_F4E4F((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1340 f000:1340 */
void __cdecl16far F_F1340(undefined4 param_1)
{
  F_F4E7A((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1362 f000:1362 */
void __cdecl16far F_F1362(undefined4 param_1)
{
  F_F4EEF((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1384 f000:1384 */
void __cdecl16far F_F1384(undefined4 param_1)
{
  F_F4F1A((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F13A6 f000:13a6 */
void __cdecl16far F_F13A6(undefined4 param_1)
{
  F_F4F45((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F13C8 f000:13c8 */
void __cdecl16far F_F13C8(undefined4 param_1)
{
  F_F4F70((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F13EA_msg_8D_mag f000:13ea */
void __cdecl16far F_F13EA_msg_8D_mag(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  F_F5114((uint)*(byte *)(iVar1 + 1));
  F_F5D36_mark_something_new();
  F_F6B42_out_170_mag_code((char)*(undefined2 *)(iVar1 + 1));
  F_F6CB3_photo_text(3,(uint)*(byte *)(iVar1 + 1),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F1430_msg_88_spot_size f000:1430 */
void __cdecl16far F_F1430_msg_88_spot_size(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F4FBA(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  F_F6CB3_photo_text(5,*(uint *)((int)param_1 + 0x42),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F1464 f000:1464 */
void __cdecl16far F_F1464(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 1) == '\0') {
    F_F4FD9(*(undefined2 *)(iVar1 + 0x42));
  }
  else if (*(char *)(iVar1 + 1) == '\x01') {
    F_F4FF8(*(undefined2 *)(iVar1 + 0x42));
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F14A4 f000:14a4 */
void __cdecl16far F_F14A4(undefined4 param_1)
{
  F_F50D6(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F14C3 f000:14c3 */
void __cdecl16far F_F14C3(undefined4 param_1)
{
  F_F50F5(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F14E2 f000:14e2 */
void __cdecl16far F_F14E2(undefined4 param_1)
{
  F_F5036((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1504 f000:1504 */
void __cdecl16far F_F1504(undefined4 param_1)
{
  F_F5313(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1523 f000:1523 */
void __cdecl16far F_F1523(undefined4 param_1)
{
  F_F5332(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1542 f000:1542 */
void __cdecl16far F_F1542(undefined4 param_1)
{
  F_F539B(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1561 f000:1561 */
void __cdecl16far F_F1561(undefined4 param_1)
{
  F_F53F1(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1580 f000:1580 */
void __cdecl16far F_F1580(undefined4 param_1)
{
  F_F5152(*(undefined2 *)((int)param_1 + 0x48));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F159F f000:159f */
int __cdecl16far F_F159F(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F581B((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F15E7_msg_7100_lv f000:15e7 */
void __cdecl16far F_F15E7_msg_7100_lv(undefined4 param_1)
{
  char cVar1;
  uint uVar2;
  undefined2 uVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 3);
  if (cVar1 == '\x02') {
    uVar5 = 0;
    puVar4 = (undefined1 *)0x0;
    uVar2 = F_F4BAD();
    F_F6CB3_photo_text(10,uVar2,puVar4,uVar5);
  }
  else if (cVar1 != '\x04') {
    return;
  }
  F_F4B1F(*(uint *)((int)param_1 + 0x42) >> 2);
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1634 f000:1634 */
void __cdecl16far F_F1634(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 3);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F4B3E(*(uint *)((int)param_1 + 0x42) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F1669 f000:1669 */
void __cdecl16far F_F1669(undefined4 param_1)
{
  F_F4BDB(*(uint *)((int)param_1 + 0x42) & 0xff);
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F168B_msg_7107_lv_pressure f000:168b */
void __cdecl16far F_F168B_msg_7107_lv_pressure(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F4B7C(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  F_F6CB3_photo_text(10,*(uint *)((int)param_1 + 0x42),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F16BF f000:16bf */
void __cdecl16far F_F16BF(undefined4 param_1)
{
  F_F4C19(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F16DE f000:16de */
void __cdecl16far F_F16DE(undefined4 param_1)
{
  F_F4B5D(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F16FD f000:16fd */
void __cdecl16far F_F16FD(undefined4 param_1)
{
  F_F4BBC(*(uint *)((int)param_1 + 0x42) & 0xf);
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1720 f000:1720 */
void __cdecl16far F_F1720(void)
{
  F_F4C47();
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1736 f000:1736 */
void __cdecl16far F_F1736(undefined4 param_1)
{
  F_F4C66(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1755 f000:1755 */
void __cdecl16far F_F1755(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 2);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F4C85((uint)(*(byte *)((int)param_1 + 2) >> 2));
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F178C f000:178c */
void __cdecl16far F_F178C(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 2);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F4CA4((uint)(*(byte *)((int)param_1 + 2) >> 2));
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F17C3_msg_71C1_lv_table f000:17c3 */
void __cdecl16far F_F17C3_msg_71C1_lv_table(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  F_F5D0E_set_lv_table_entry
            (*(byte *)(iVar1 + 2),*(undefined1 *)(iVar1 + 3),*(undefined1 *)(iVar1 + 4));
  return;
}

/* ==== F_F17F5 f000:17f5 */
void __cdecl16far F_F17F5(void)
{
  F_F4CC3();
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F180B f000:180b */
void __cdecl16far F_F180B(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 3);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F4BFA(*(uint *)((int)param_1 + 0x42) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F1840_msg_EF_version f000:1840 */
void __cdecl16far F_F1840_msg_EF_version(undefined4 param_1)
{
  int iVar1;
  uint uVar2;
  undefined2 uVar3;
  int local_4;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  uVar2 = *(byte *)(iVar1 + 1) - 0x20;
  if (uVar2 < 0x14) {
                        switch(uVar2) {
    case 0:
      F_F907D_memcpy((undefined2 *)0x40133a,(undefined2 *)0x40000e,8);
      local_4 = 0;
      break;
    case 1:
      F_F907D_memcpy((undefined2 *)0x401352,(undefined2 *)0x400017,8);
      local_4 = 1;
      break;
    case 2:
      F_F907D_memcpy((undefined2 *)0x40136a,(undefined2 *)0x400020,8);
      local_4 = 2;
      break;
    case 3:
      F_F907D_memcpy((undefined2 *)0x401382,(undefined2 *)s_PANEL_0000_0429,8);
      local_4 = 3;
      break;
    case 4:
      F_F907D_memcpy((undefined2 *)0x40139a,(undefined2 *)0x400032,8);
      local_4 = 4;
      break;
    case 5:
      F_F907D_memcpy((undefined2 *)0x4013b2,(undefined2 *)0x40003b,8);
      local_4 = 5;
      break;
    case 0x10:
      F_F907D_memcpy((undefined2 *)0x4013ca,(undefined2 *)0x400044,8);
      local_4 = 6;
      break;
    case 0x11:
      F_F907D_memcpy((undefined2 *)0x4013e2,(undefined2 *)0x40004d,8);
      local_4 = 7;
      break;
    case 0x12:
      F_F907D_memcpy((undefined2 *)0x4013fa,(undefined2 *)s_OPTION_0000_0456,8);
      local_4 = 8;
      break;
    case 0x13:
      F_F907D_memcpy((undefined2 *)0x401412,(undefined2 *)0x40005f,8);
      local_4 = 9;
    }
  }
  *(undefined1 *)(local_4 * 0x18 + 0x1342) = 0x56;
  *(undefined1 *)(local_4 * 0x18 + 0x1343) = 0x65;
  *(undefined1 *)(local_4 * 0x18 + 0x1344) = 0x72;
  *(char *)(local_4 * 0x18 + 0x1345) = *(char *)(iVar1 + 2) + '0';
  *(undefined1 *)(local_4 * 0x18 + 0x1346) = 0x2e;
  *(char *)(local_4 * 0x18 + 0x1347) = *(char *)(iVar1 + 3) + '0';
  *(char *)(local_4 * 0x18 + 0x1348) = *(char *)(iVar1 + 4) + '0';
  *(undefined1 *)(local_4 * 0x18 + 0x1349) = 0x20;
  *(char *)(local_4 * 0x18 + 0x134a) = (char)((int)(uint)*(byte *)(iVar1 + 5) >> 4) + '0';
  *(char *)(local_4 * 0x18 + 0x134b) = (*(byte *)(iVar1 + 5) & 0xf) + 0x30;
  *(undefined1 *)(local_4 * 0x18 + 0x134c) = 0x2f;
  *(char *)(local_4 * 0x18 + 0x134d) = (char)((int)(uint)*(byte *)(iVar1 + 6) >> 4) + '0';
  *(char *)(local_4 * 0x18 + 0x134e) = (*(byte *)(iVar1 + 6) & 0xf) + 0x30;
  *(undefined1 *)(local_4 * 0x18 + 0x134f) = 0x2f;
  *(char *)(local_4 * 0x18 + 0x1350) = (char)((int)(uint)*(byte *)(iVar1 + 7) >> 4) + '0';
  *(char *)(local_4 * 0x18 + 0x1351) = (*(byte *)(iVar1 + 7) & 0xf) + 0x30;
  return;
}

/* ==== F_F1AE2_msg_72_scan f000:1ae2 */
void __cdecl16far F_F1AE2_msg_72_scan(undefined4 param_1)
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
  pcVar4 = (char *)0x1b0a;
  iVar2 = 10;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    bVar6 = *(char *)(iVar3 + 1) == *pcVar1;
  } while (!bVar6);
  if (bVar6) {
                        switch((undefined4)*(undefined2 *)(pcVar4 + (0x12 - iVar2))) {
    case 0xf1b28:
      F_F59B5(*(uint *)(iVar3 + 0x42) >> 2);
      break;
    case 0xf1b3c:
      F_F59D1(*(byte *)(iVar3 + 3) & 0xf);
      break;
    case 0xf1b4e:
      F_F59ED(*(uint *)(iVar3 + 0x42) >> 2);
      break;
    case 0xf1b61:
      F_F5A09(*(uint *)(iVar3 + 0x42) & 0xf);
      break;
    case 0xf1b73:
      F_F5A25(*(undefined2 *)(iVar3 + 0x42));
      break;
    case 0xf1b81:
      F_F5A41(1);
      break;
    case 0xf1b8c:
      F_F5A79(*(undefined2 *)(iVar3 + 0x42));
      break;
    case 0xf1b9a:
      F_F5A95(*(undefined2 *)(iVar3 + 0x42));
      break;
    case 0xf1ba8:
      F_F5AB1(*(undefined2 *)(iVar3 + 0x42));
      break;
    case 0xf1bb6:
      F_F5ACD(*(undefined2 *)(iVar3 + 0x42));
    }
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1BCD f000:1bcd */
void __cdecl16far F_F1BCD(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F5A5D((int)(uint)*(byte *)((int)param_1 + 1) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F1C04 f000:1c04 */
void __cdecl16far F_F1C04(undefined4 param_1)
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
        F_F589D(1);
      }
      else if (cVar1 == -0x11) {
        F_F58D5(1);
      }
      goto LAB_f000_1c56;
    }
    uVar2 = 2;
  }
  F_F58B9(uVar2);
LAB_f000_1c56:
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1C5E f000:1c5e */
void __cdecl16far F_F1C5E(undefined4 param_1)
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
        F_F58F1(1);
      }
      goto LAB_f000_1c98;
    }
    uVar2 = 1;
  }
  F_F590D(uVar2);
LAB_f000_1c98:
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1CA0_msg_75 f000:1ca0 */
void __cdecl16far F_F1CA0_msg_75(undefined4 param_1)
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
  pcVar5 = (char *)0x1cc5;
  iVar3 = 7;
  do {
    if (iVar3 == 0) break;
    iVar3 = iVar3 + -1;
    pcVar1 = pcVar5;
    pcVar5 = pcVar5 + 1;
    bVar7 = *(char *)(iVar4 + 1) == *pcVar1;
  } while (!bVar7);
  if (!bVar7) goto LAB_f000_1d0f;
                      switch((undefined4)*(undefined2 *)(pcVar5 + (0xc - iVar3))) {
  case 0xf1cda:
    uVar2 = 0;
    goto LAB_f000_1cdc;
  case 0xf1ce4:
    uVar2 = 1;
LAB_f000_1cdc:
    F_F5945(uVar2);
    goto LAB_f000_1d0f;
  case 0xf1ce9:
    uVar2 = 0;
    break;
  case 0xf1cf3:
    uVar2 = 1;
    break;
  case 0xf1cf8:
    uVar2 = 2;
    break;
  case 0xf1cfd:
    F_F5999();
    goto LAB_f000_1d0f;
  case 0xf1d04:
    F_F5929(1);
    goto LAB_f000_1d0f;
  }
  F_F5961(uVar2);
LAB_f000_1d0f:
  if ((*(byte *)(iVar4 + 1) & 0xf0) == 0x20) {
    F_F597D(*(byte *)(iVar4 + 1) & 0xf);
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1D39_msg_77 f000:1d39 */
void __cdecl16far F_F1D39_msg_77(undefined4 param_1)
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
  pcVar4 = (char *)0x1d61;
  iVar2 = 0x15;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar4;
    pcVar4 = pcVar4 + 1;
    bVar6 = *(char *)(iVar3 + 1) == *pcVar1;
  } while (!bVar6);
  if (bVar6) {
                        switch((undefined4)*(undefined2 *)(pcVar4 + (0x28 - iVar2))) {
    case 0xf1da0:
      F_F5AE9((int)(uint)*(byte *)(iVar3 + 1) >> 2);
      break;
    case 0xf1db6:
      F_F5B28(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1dc9:
      F_F5B44(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1ddc:
      F_F5B60(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1def:
      F_F5B7C(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1e01:
      F_F5B98(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1e13:
      F_F5BB4(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1e25:
      F_F5BD0(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1e37:
      F_F5B05();
      break;
    case 0xf1e3e:
      F_F5BEC((int)(*(byte *)(iVar3 + 1) & 0xf) >> 2);
      break;
    case 0xf1e54:
      if (*(char *)(iVar3 + 2) == '\x02') {
        F_F4E05((uint)*(byte *)(iVar3 + 3));
      }
      else {
        F_F4E30((uint)*(byte *)(iVar3 + 3));
      }
    }
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1E82 f000:1e82 */
void __cdecl16far F_F1E82(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((((cVar1 == -0x80) || (cVar1 == -0x7f)) || (cVar1 == -0x7e)) || (cVar1 == -0x7d)) {
    F_F5C08(*(byte *)((int)param_1 + 1) & 0xf);
  }
  else if (cVar1 == -1) {
    F_F5C24();
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1ECB_msg_1E10 f000:1ecb */
int __cdecl16far F_F1ECB_msg_1E10(undefined4 param_1)
{
  int iVar1;
  uint uVar2;
  undefined2 uVar3;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  uVar2 = *(byte *)(iVar1 + 1) - 0x10;
  if (uVar2 < 7) {
                        switch(uVar2) {
    case 0:
      F_F5C66((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 1:
      goto override_jmp_f000_1eeb_case_6;
    case 2:
      F_F5C82((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 3:
      F_F5C9E((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 4:
      F_F5CBA((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 5:
      F_F5CD6((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 6:
      F_F5CF2((int)(uint)*(byte *)(iVar1 + 3) >> 2);
    }
    iVar1 = F_F5D36_mark_something_new();
  }
override_jmp_f000_1eeb_case_6:
  return iVar1;
}

/* ==== F_F1F84 f000:1f84 */
void __cdecl16far F_F1F84(undefined4 param_1)
{
  F_F51A8(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1FA3_pc_watchdog_start f000:1fa3 */
void __cdecl16far F_F1FA3_pc_watchdog_start(void)
{
  DAT_0000_1726 = 0;
  DAT_0000_1724 = 1;
  DAT_0000_040c = 0;
  return;
}

/* ==== F_F1FC1_pc_watchdog_stop f000:1fc1 */
void __cdecl16far F_F1FC1_pc_watchdog_stop(void)
{
  DAT_0000_1724 = 0;
  return;
}

/* ==== F_F1FD3_set_required_nodes f000:1fd3 */
void __cdecl16near F_F1FD3_set_required_nodes(void)
{
  DAT_0000_2dd6 = 0x20;
  DAT_0000_2dd7 = 0x22;
  DAT_0000_2dd8 = 0x24;
  DAT_0000_2dd9 = 0x21;
  DAT_0000_2dda = 0x25;
  return;
}

/* ==== F_F1FF8_init_image_board f000:1ff8 */
void __cdecl16near F_F1FF8_init_image_board(void)
{
  uRam000003fc = 0xd6;
  uRam000003fe = 0xf25d;
  F_F68DA_set_scan_mode(1);
  F_F610C_lut_wide();
  F_F5FE3_lut_identity();
  F_F60B9_char_ram_clear();
  F_F6A75_clear_banks(0x14,0x80);
  F_F67EB_out_21A(0);
  F_F67FE_out_21E(0);
  F_F6811_out_21C(0);
  F_F6824_out_214(0);
  F_F6837_out_212(0);
  F_F6A2F_out_210_low(0);
  F_F6A50_out_210_bit7('\0');
  F_F6862_port218_bit0_off();
  F_F687A_port218_bit1_off();
  F_F6290_set_memory_mode(0);
  F_F684A_port218_bit0_on();
  F_F6CB3_photo_text(0,0,(undefined1 *)0x0,0);
  F_F9046_strncpy((char *)0x40133a,(char *)0x400068,8);
  F_F9046_strncpy((char *)0x401342,(char *)0x400071,8);
  F_F9046_strncpy((char *)0x40134a,(char *)0x40007a,8);
  return;
}

/* ==== F_F20D5_tick_5ms f000:20d5 */
void __cdecl16far F_F20D5_tick_5ms(void)
{
  DAT_0000_1732 = DAT_0000_1732 + 1;
  if (DAT_0000_1732 == 1) {
    DAT_0000_1732 = 0;
    DAT_0000_1728 = 1;
  }
  DAT_0000_1734 = DAT_0000_1734 + 1;
  if (DAT_0000_1734 == 0x32) {
    DAT_0000_1734 = 0;
    DAT_0000_172a = 1;
  }
  DAT_0000_1736 = DAT_0000_1736 + 1;
  if (DAT_0000_1736 == 10) {
    DAT_0000_1736 = 0;
    DAT_0000_172c = 1;
  }
  if ((DAT_0000_1722 == 1) && (DAT_0000_1738 = DAT_0000_1738 + 1, DAT_0000_1738 == 100)) {
    DAT_0000_1738 = 0;
    DAT_0000_172e = 1;
    DAT_0000_1722 = 0;
  }
  if ((DAT_0000_1724 == 1) && (DAT_0000_1726 = DAT_0000_1726 + 1, DAT_0000_1726 == 500)) {
    DAT_0000_1726 = 0;
    DAT_0000_1730 = 1;
  }
  return;
}

/* ==== F_F2169_enable_tick f000:2169 */
uint __cdecl16far F_F2169_enable_tick(void)
{
  undefined1 uVar1;
  undefined1 extraout_AH;
  uint uVar2;
  F_F23AF_timers_init();
  uRam000003e0 = 0xb;
  uRam000003e2 = 0xf25d;
  uVar1 = in(0xf802);
  uVar2 = CONCAT11(extraout_AH,uVar1) & 0xfffe;
  out(0xf802,(char)uVar2);
  return uVar2;
}

/* ==== F_F2196_main f000:2196 */
void __cdecl16near F_F2196_main(void)
{
  F_F360B_set_first_poll(1);
  F_F1FF8_init_image_board();
  F_F2169_enable_tick();
  F_F1FD3_set_required_nodes();
  F_F89AB_bus_init(' ');
  F_F5D98_palette_init();
  do {
    F_F0000_bus_message();
    F_F2782_scsi_serve();
    F_F3D66_photo_status_check();
    if (DAT_0000_1728 == 1) {
      DAT_0000_1728 = 0;
    }
    if (DAT_0000_172a == 1) {
      F_F67A1_freeze_pending_check();
      DAT_0000_172a = 0;
    }
    if (DAT_0000_172c == 1) {
      F_F6CB3_photo_text(1,0,(undefined1 *)0x0,0);
      DAT_0000_172c = 0;
    }
    if (DAT_0000_172e == 1) {
      F_F0C0B_answer_evac_request();
      DAT_0000_172e = 0;
    }
    if (DAT_0000_1730 == 1) {
      F_F0C35_pc_watchdog_check();
      DAT_0000_1730 = 0;
    }
  } while( true );
}

/* ==== F_F223E_cpu_init_unused f000:223e */
undefined2 __cdecl16far F_F223E_cpu_init_unused(void)
{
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
  out(0xf808,0);
  out(0xf808,0x60);
  out(0xf80a,0xff);
  out(0xf80a,1);
  out(0xf80c,0x20);
  out(0xf80c,0);
  return 0;
}

/* ==== F_F22F5_serial_init f223:00c5 */
undefined2 __cdecl16far F_F22F5_serial_init(void)
{
  out(0xffe9,0x40);
  out(0xf816,3);
  out(0xf814,0x4e);
  out(0xf812,0x10);
  return 0x10;
}

/* ==== F_F231D_interrupt_controller_init f223:00ed */
undefined4 __cdecl16near F_F231D_interrupt_controller_init(void)
{
  out(0xf800,0x13);
  out(0xf802,0xf8);
  out(0xf802,1);
  out(0xf802,0xff);
  return 0xf80200ff;
}

/* ==== F_F2345 f223:0115 */
undefined1 __cdecl16far F_F2345(void)
{
  out(0xf80e,0x36);
  out(0xf808,0);
  out(0xf808,0x60);
  return 0x60;
}

/* ==== F_F236F f223:013f */
undefined2 __cdecl16far F_F236F(void)
{
  out(0xf80e,0x76);
  out(0xf80a,0x20);
  out(0xf80a,0);
  return 0;
}

/* ==== F_F238F f223:015f */
undefined2 __cdecl16far F_F238F(void)
{
  out(0xf80e,0xb6);
  out(0xf80c,0x20);
  out(0xf80c,0);
  return 0;
}

/* ==== F_F23AF_timers_init f223:017f */
void __cdecl16far F_F23AF_timers_init(void)
{
  F_F2345();
  F_F236F();
  F_F238F();
  return;
}

/* ==== F_F23C7_cpu_init f223:0197 */
undefined2 __cdecl16far F_F23C7_cpu_init(void)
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
  F_F22F5_serial_init();
  uVar1 = F_F231D_interrupt_controller_init();
  return (int)uVar1;
}

/* ==== F_F2439_delay f243:0009 */
void __cdecl16far F_F2439_delay(int param_1)
{
  do {
    F_F245B();
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return;
}

/* ==== F_F2448 f243:0018 */
void __cdecl16far F_F2448(int param_1)
{
  do {
    F_F25CB();
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return;
}

/* ==== F_F245B f243:002b */
void __cdecl16near F_F245B(void)
{
  return;
}

/* ==== F_F25CB f243:019b */
void __cdecl16near F_F25CB(void)
{
  return;
}

/* ==== F_F25DB_isr_F8_tick f243:01ab */
undefined4 __cdecl16near F_F25DB_isr_F8_tick(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  F_F20D5_tick_5ms();
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F25FD f243:01cd */
undefined4 __cdecl16near F_F25FD(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F2614 f243:01e4 */
undefined4 __cdecl16near F_F2614(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F262B f243:01fb */
undefined4 __cdecl16near F_F262B(void)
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

/* ==== F_F2656 f243:0226 */
undefined4 __cdecl16near F_F2656(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F266D_isr_FD_scsi f243:023d */
undefined4 __cdecl16near F_F266D_isr_FD_scsi(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  F_F280F_scsi_interrupt();
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F268F f243:025f */
undefined4 __cdecl16near F_F268F(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F26A6_isr_FF_frame_end f243:0276 */
undefined4 __cdecl16near F_F26A6_isr_FF_frame_end(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  F_F5865();
  F_F5D36_mark_something_new();
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F26CD f243:029d */
undefined2 __cdecl16near F_F26CD(void)
{
  undefined2 in_AX;
  return in_AX;
}

/* ==== F_F26DB f243:02ab */
undefined2 __cdecl16near F_F26DB(void)
{
  undefined2 in_AX;
  return in_AX;
}

/* ==== F_F26E9_scsi_init f26e:0009 */
byte __cdecl16far F_F26E9_scsi_init(void)
{
  byte bVar1;
  int local_4;
  uRam000003f4 = 0x9d;
  uRam000003f6 = 0xf25d;
  out(0xf820,3);
  out(0xf828,1);
  out(0x120,0);
  out(0x124,0);
  out(0x130,0);
  out(0x138,0);
  out(0x13a,0);
  out(0x13c,0);
  out(0x136,0);
  out(0x122,0x80);
  out(0x122,0x17);
  for (local_4 = 0; local_4 < 0x10; local_4 = local_4 + 1) {
  }
  out(0x124,0x10);
  out(0x124,0);
  bVar1 = in(0x200);
  out(0x120,~bVar1);
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0xdf);
  return bVar1 & 0xdf;
}

/* ==== F_F2782_scsi_serve f26e:00a2 */
void __cdecl16far F_F2782_scsi_serve(void)
{
  char cVar1;
  uint local_c;
  uint uStack_a;
  undefined2 uStack_8;
  undefined2 uStack_6;
  undefined2 uStack_4;
  cVar1 = F_F2800_scsi_is_selected();
  if (cVar1 != '\0') {
    F_F284D_scsi_get_command(&local_c,0x40);
    F_F2D06_scsi_dispatch(local_c,uStack_a,uStack_8,uStack_6,uStack_4);
    F_F2977_scsi_send_status();
    F_F29C9_scsi_send_message();
    F_F27EF_scsi_clear_selected();
    F_F2965_scsi_bus_free();
    F_F2439_delay(9);
  }
  return;
}

/* ==== F_F27DD_scsi_set_selected f26e:00fd */
void __cdecl16far F_F27DD_scsi_set_selected(undefined1 param_1)
{
  DAT_0000_0484 = param_1;
  return;
}

/* ==== F_F27EF_scsi_clear_selected f26e:010f */
void __cdecl16far F_F27EF_scsi_clear_selected(void)
{
  DAT_0000_0484 = 0;
  return;
}

/* ==== F_F2800_scsi_is_selected f26e:0120 */
undefined1 __cdecl16far F_F2800_scsi_is_selected(void)
{
  return DAT_0000_0484;
}

/* ==== F_F280F_scsi_interrupt f26e:012f */
undefined2 __cdecl16far F_F280F_scsi_interrupt(void)
{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 extraout_AH;
  undefined2 uVar4;
  bVar1 = in(0x128);
  uVar2 = 0;
  if ((bVar1 & 0x80) != 0) {
    uVar2 = in(0x128);
    out(0x128,uVar2);
    F_F27DD_scsi_set_selected(1);
    uVar2 = extraout_AH;
  }
  bVar1 = in(0x128);
  uVar4 = CONCAT11(uVar2,bVar1);
  if ((bVar1 & 1) != 0) {
    do {
      uVar2 = (undefined1)((uint)uVar4 >> 8);
      bVar1 = in(300);
      uVar4 = CONCAT11(uVar2,bVar1);
    } while ((bVar1 & 8) != 0);
    uVar3 = in(0x128);
    uVar4 = CONCAT11(uVar2,uVar3);
    out(0x128,uVar3);
  }
  return uVar4;
}

/* ==== F_F284D_scsi_get_command f26e:016d */
void __cdecl16far F_F284D_scsi_get_command(undefined2 *param_1,undefined2 param_2)
{
  byte bVar1;
  undefined1 uVar2;
  int local_e;
  undefined2 local_c;
  undefined2 local_a;
  undefined2 local_8;
  undefined2 local_6;
  undefined2 local_4;
  bVar1 = in(0x12a);
  if ((bVar1 & 0x20) != 0) {
    out(0x130,6);
    out(0x124,0xe0);
    do {
      bVar1 = in(0x12a);
    } while ((bVar1 & 0x40) == 0);
    in(0x136);
    out(0x124,0xc0);
    do {
      bVar1 = in(0x12a);
    } while ((bVar1 & 0x40) != 0);
  }
  out(0x130,2);
  for (local_e = 0; local_e < 6; local_e = local_e + 1) {
    out(0x124,0xe0);
    do {
      bVar1 = in(0x12a);
    } while ((bVar1 & 0x40) == 0);
    uVar2 = in(0x136);
    ((undefined1 *)&DAT_0000_18aa)[local_e] = uVar2;
    out(0x124,0xc0);
    do {
      bVar1 = in(0x12a);
    } while ((bVar1 & 0x40) != 0);
  }
  if ((DAT_0000_18aa & 0xe0) == 0xe0) {
    for (local_e = 6; local_e < 10; local_e = local_e + 1) {
      out(0x124,0xe0);
      do {
        bVar1 = in(0x12a);
      } while ((bVar1 & 0x40) == 0);
      uVar2 = in(0x136);
      ((undefined1 *)&DAT_0000_18aa)[local_e] = uVar2;
      out(0x124,0xc0);
      do {
        bVar1 = in(0x12a);
      } while ((bVar1 & 0x40) != 0);
    }
  }
  local_c = CONCAT11(DAT_0000_18ab,DAT_0000_18aa);
  local_a = CONCAT11(DAT_0000_18ad,DAT_0000_18ac);
  local_8 = CONCAT11(DAT_0000_18af,DAT_0000_18ae);
  local_6 = CONCAT11(DAT_0000_18b1,DAT_0000_18b0);
  local_4 = CONCAT11(DAT_0000_18b3,DAT_0000_18b2);
  *param_1 = local_c;
  param_1[1] = local_a;
  param_1[2] = local_8;
  param_1[3] = local_6;
  param_1[4] = local_4;
  return;
}

/* ==== F_F2965_scsi_bus_free f26e:0285 */
undefined2 __cdecl16far F_F2965_scsi_bus_free(void)
{
  out(0x124,0);
  return 0;
}

/* ==== F_F2977_scsi_send_status f26e:0297 */
void __cdecl16far F_F2977_scsi_send_status(void)
{
  char cVar1;
  byte bVar2;
  out(0x130,3);
  do {
    cVar1 = in(0x12a);
  } while (cVar1 != '\v');
  out(0x136,DAT_0000_0485);
  out(0x124,0xe0);
  do {
    bVar2 = in(0x12a);
  } while ((bVar2 & 0x40) == 0);
  out(0x124,0xc0);
  do {
    bVar2 = in(0x12a);
  } while ((bVar2 & 0x40) != 0);
  return;
}

/* ==== F_F29B7_scsi_set_status f26e:02d7 */
void __cdecl16far F_F29B7_scsi_set_status(undefined1 param_1)
{
  DAT_0000_0485 = param_1;
  return;
}

/* ==== F_F29C9_scsi_send_message f26e:02e9 */
void __cdecl16far F_F29C9_scsi_send_message(void)
{
  char cVar1;
  byte bVar2;
  out(0x130,7);
  do {
    cVar1 = in(0x12a);
  } while (cVar1 != '\x0f');
  out(0x136,0);
  out(0x124,0xe0);
  do {
    bVar2 = in(0x12a);
  } while ((bVar2 & 0x40) == 0);
  out(0x124,0xc0);
  do {
    bVar2 = in(0x12a);
  } while ((bVar2 & 0x40) != 0);
  return;
}

/* ==== F_F2A08_dma_setup f26e:0328 */
undefined2 __cdecl16far F_F2A08_dma_setup(int param_1,uint param_2,uint param_3,int param_4)
{
  undefined1 uVar1;
  int iVar2;
  byte bVar3;
  bool bVar4;
  out(0xf821,0);
  if (param_1 == 0) {
    uVar1 = 0x48;
  }
  else {
    uVar1 = 0x44;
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

/* ==== F_F2A85_dma_setup_2 f26e:03a5 */
undefined2 __cdecl16far F_F2A85_dma_setup_2(int param_1,uint param_2,uint param_3,int param_4)
{
  undefined1 uVar1;
  int iVar2;
  byte bVar3;
  bool bVar4;
  out(0xf821,0);
  if (param_1 == 0) {
    uVar1 = 0x48;
  }
  else {
    uVar1 = 0x44;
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

/* ==== F_F2B02_scsi_data_phase f26e:0422 */
undefined1 __cdecl16far F_F2B02_scsi_data_phase(int param_1,undefined2 param_2)
{
  undefined1 uVar1;
  if (param_1 == 0) {
    uVar1 = 0x81;
  }
  else {
    uVar1 = 0x80;
  }
  out(0x130,uVar1);
  out(0x138,0);
  out(0x13a,param_2._1_1_);
  out(0x13c,(undefined1)param_2);
  return (undefined1)param_2;
}

/* ==== F_F2B34_scsi_data_phase_long f26e:0454 */
undefined1 __cdecl16far
F_F2B34_scsi_data_phase_long(int param_1,undefined2 param_2,undefined1 param_3)
{
  undefined1 uVar1;
  if (param_1 == 0) {
    uVar1 = 0x81;
  }
  else {
    uVar1 = 0x80;
  }
  out(0x130,uVar1);
  out(0x138,param_3);
  out(0x13a,param_2._1_1_);
  out(0x13c,(undefined1)param_2);
  return (undefined1)param_2;
}

/* ==== F_F2B67_scsi_run_transfer f26e:0487 */
undefined2 __cdecl16far F_F2B67_scsi_run_transfer(void)
{
  byte bVar1;
  out(0x124,0x80);
  do {
    bVar1 = in(0x128);
  } while ((bVar1 & 0x10) == 0);
  out(0x128,0x10);
  return 0x10;
}

/* ==== F_F2B89_msg_6E_lv_tables f2b8:0009 */
int __cdecl16far F_F2B89_msg_6E_lv_tables(undefined4 param_1)
{
  int iVar1;
  uint uVar2;
  undefined2 uVar3;
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  uVar2 = *(byte *)(iVar1 + 1) - 8;
  if (uVar2 < 5) {
                        switch((undefined4)*(undefined2 *)(uVar2 * 2 + 0x2e)) {
    case 0xf2bb8:
      iVar1 = *(int *)(iVar1 + 0x42);
      if (iVar1 == 0) {
        uVar3 = 0;
      }
      else {
        if (iVar1 != 4) {
          return iVar1;
        }
        DAT_0000_1e3e = 0;
        DAT_0000_2048 = 0;
        DAT_0000_2252 = 0;
        DAT_0000_245c = 0;
        DAT_0000_1d6c = 0xff;
        uVar3 = 1;
      }
      F_F5881(uVar3);
      iVar1 = F_F5D36_mark_something_new();
      break;
    case 0xf2bfe:
      if (*(uint *)(iVar1 + 0x42) < 8) {
                            switch((undefined4)*(undefined2 *)(*(uint *)(iVar1 + 0x42) * 2 + 0x94)) {
        case 0xf2c24:
          DAT_0000_1e3e = 1;
          DAT_0000_1d6c = 0;
          break;
        case 0xf2c39:
          DAT_0000_1d6c = 0xff;
          return iVar1;
        case 0xf2c42:
          DAT_0000_2048 = 1;
          DAT_0000_1d6c = 1;
          break;
        case 0xf2c50:
          DAT_0000_2252 = 1;
          DAT_0000_1d6c = 2;
          break;
        case 0xf2c5e:
          DAT_0000_245c = 1;
          DAT_0000_1d6c = 3;
        }
        DAT_0000_1d6e = 0;
      }
      break;
    case 0xf2c6c:
      if (DAT_0000_1d6c != 0xff) {
        *(undefined2 *)(DAT_0000_1d6c * 0x20a + 0x1a40) = *(undefined2 *)(iVar1 + 0x42);
        *(undefined2 *)(DAT_0000_1d6c * 0x20a + 0x1a42) = *(undefined2 *)(iVar1 + 0x44);
        iVar1 = *(int *)(iVar1 + 0x46);
        *(int *)(DAT_0000_1d6c * 0x20a + 0x1a44) = iVar1;
      }
      break;
    case 0xf2cb5:
      if (DAT_0000_1d6c != 0xff) {
        iVar1 = *(int *)(iVar1 + 0x42);
        *(int *)(DAT_0000_1d6c * 0x20a + 0x1a46) = iVar1;
      }
      break;
    case 0xf2cd3:
      if ((DAT_0000_1d6c != 0xff) && (DAT_0000_1d6e < 0x100)) {
        iVar1 = *(int *)(iVar1 + 0x42);
        *(int *)(DAT_0000_1d6c * 0x20a + DAT_0000_1d6e * 2 + 0x1a48) = iVar1;
        DAT_0000_1d6e = DAT_0000_1d6e + 1;
      }
    }
  }
  return iVar1;
}

/* ==== F_F2D06_scsi_dispatch f2b8:0186 */
int __cdecl16far
F_F2D06_scsi_dispatch(uint param_1,uint param_2,uint param_3,undefined2 param_4,undefined2 param_5)
{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  bool bVar4;
  undefined4 uVar5;
  bVar4 = true;
  pcVar3 = (char *)0x1ab;
  iVar2 = 0x1b;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
    bVar4 = (char)param_1 == *pcVar1;
  } while (!bVar4);
  if (bVar4) {
                        switch((undefined4)*(undefined2 *)(pcVar3 + (0x34 - iVar2))) {
    case 0xf2d7c:
      iVar2 = F_F35F5_cdb_00_test_ready();
      break;
    case 0xf2d82:
      iVar2 = F_F362C_cdb_02_anything_new();
      DAT_0000_040c = 1;
      break;
    case 0xf2d8e:
      iVar2 = F_F3683_cdb_03_request_sense((byte)param_3);
      break;
    case 0xf2d97:
      iVar2 = F_F36D8_cdb_12_inquiry(param_1,param_2,(byte)param_3);
      break;
    case 0xf2db1:
      if ((byte)param_3 == 3) {
        iVar2 = F_F3723_cdb_C0_bus_send_2(3);
      }
      else if ((byte)param_3 == 5) {
        uVar5 = F_F3810_cdb_C0_bus_send_4(5);
        iVar2 = (int)uVar5;
      }
      else if ((byte)param_3 == 9) {
        iVar2 = F_F3885_cdb_C0_bus_send_8(9);
      }
      else {
        iVar2 = F_F3927_cdb_C0_bus_send_n((byte)param_3);
      }
      break;
    case 0xf2de4:
      iVar2 = F_F397E_cdb_C2_scan_mode(param_1,param_2,(byte)param_3);
      break;
    case 0xf2dfa:
      iVar2 = F_F3AA1_cdb_C3_image_setting((byte)param_3);
      break;
    case 0xf2e04:
      iVar2 = F_F43E2_cdb_C4_read_vacuum(param_1,param_2,(byte)param_3);
      break;
    case 0xf2e1b:
      iVar2 = F_F44B1_cdb_C5_read_lv(param_1,param_2,(byte)param_3);
      break;
    case 0xf2e33:
      iVar2 = F_F4205_cdb_C6_read_gun(param_1,param_2,(byte)param_3);
      break;
    case 0xf2e4b:
      iVar2 = F_F4324_cdb_C7_read_lab6(param_1,param_2,(byte)param_3);
      break;
    case 0xf2e63:
      iVar2 = F_F3DE5_cdb_C8_read_optics(param_1,param_2,(byte)param_3);
      break;
    case 0xf2e7b:
      iVar2 = F_F4629_cdb_CA_read_auto(param_1,param_2,(byte)param_3);
      break;
    case 0xf2e93:
      iVar2 = F_F47B1_cdb_CC_read_system(param_1,param_2,(byte)param_3);
      break;
    case 0xf2eab:
      iVar2 = F_F4839_cdb_CE_read_options(param_1,param_2,(byte)param_3);
      break;
    case 0xf2ec3:
      iVar2 = F_F3D9C_cdb_D0_read_all_registers((byte)param_3);
      break;
    case 0xf2ecc:
      iVar2 = F_F6383_cdb_D2_test_pattern((uint)param_1._1_1_);
      break;
    case 0xf2ee0:
      iVar2 = F_F62CF_cdb_D3_fill_bank((uint)param_1._1_1_,(char)param_2);
      break;
    case 0xf2ef3:
      iVar2 = F_F34FB_cdb_DC_read_port(param_1,param_2,(byte)param_3);
      break;
    case 0xf2f0a:
      iVar2 = F_F356B_cdb_DD_write_port(param_1,param_2,(byte)param_3);
      break;
    case 0xf2f21:
      iVar2 = F_F314C_cdb_E0_write_lut(param_1,(char)param_2,param_3,param_4,(undefined1)param_5);
      break;
    case 0xf2f39:
      iVar2 = F_F3213_cdb_E8_read_image(param_1,param_2,param_3,param_4,(undefined1)param_5);
      break;
    case 0xf2f51:
      iVar2 = F_F3387_cdb_EA_write_image(param_1,param_2,param_3,param_4,(undefined1)param_5);
      break;
    case 0xf2f69:
      iVar2 = F_F30FF_cdb_EC_read_line_profile();
      break;
    case 0xf2f81:
      iVar2 = F_F498D_cdb_DE_read_version(param_1,param_2,(byte)param_3);
      break;
    case 0xf2f99:
      iVar2 = F_F49D4_cdb_D4_read_lv_table_head(param_1,param_2,(byte)param_3);
      break;
    case 0xf2fb1:
      iVar2 = F_F4A1B_cdb_D5_read_lv_table(param_1,param_2,(byte)param_3);
    }
  }
  else {
    iVar2 = F_F29B7_scsi_set_status(0);
  }
  return iVar2;
}

/* ==== F_F2FD8_line_profile_clear f2b8:0458 */
void __cdecl16far F_F2FD8_line_profile_clear(void)
{
  F_F8E9D_memset((undefined2 *)0x4016ec,0,0x280);
  return;
}

/* ==== F_F2FF8 f2b8:0478 */
void __cdecl16far F_F2FF8(void)
{
  char local_5;
  int local_4;
  local_5 = '\0';
  for (local_4 = 0; local_4 < 0x280; local_4 = local_4 + 1) {
    *(char *)(local_4 + 0x16ec) = local_5;
    local_5 = local_5 + '\x01';
  }
  return;
}

/* ==== F_F302B_msg_6B_line_profile f2b8:04ab */
void __cdecl16far F_F302B_msg_6B_line_profile(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  int local_4;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if ((*(char *)(iVar1 + 1) == '\0') && (*(char *)(iVar1 + 2) == '\0')) {
    F_F2FD8_line_profile_clear();
  }
  if (*(char *)(iVar1 + 1) == '\0') {
    F_F907D_memcpy((undefined2 *)
                   CONCAT22(0x40,(undefined2 *)((uint)*(byte *)(iVar1 + 2) * 0x10 + 0x16ec)),
                   (undefined2 *)CONCAT22(uVar2,(undefined2 *)(iVar1 + 3)),0x10);
  }
  else {
    for (local_4 = 0; local_4 < 0x10; local_4 = local_4 + 1) {
      *(undefined1 *)((uint)*(byte *)(iVar1 + 2) * 0x10 + local_4 + 0x16ec) =
           (char)((int)((uint)*(byte *)((uint)*(byte *)(iVar1 + 2) * 0x10 + local_4 + 0x16ec) +
                       (uint)*(byte *)(iVar1 + local_4 + 3)) >> 1);
    }
  }
  DAT_0000_1a50 = 1;
  DAT_0000_1a51 = 0xd9;
  DAT_0000_1a52 = CONCAT11(*(undefined1 *)(iVar1 + 1),*(undefined1 *)(iVar1 + 2));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F30FF_cdb_EC_read_line_profile f2b8:057f */
void __cdecl16far F_F30FF_cdb_EC_read_line_profile(void)
{
  undefined1 in_stack_0000000b;
  undefined1 in_stack_0000000c;
  F_F2A08_dma_setup(0,0x16ec,0x40,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F2B02_scsi_data_phase(0,CONCAT11(in_stack_0000000b,in_stack_0000000c));
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F314C_cdb_E0_write_lut f2b8:05cc */
void __cdecl16far
F_F314C_cdb_E0_write_lut
          (undefined2 param_1,char param_2,uint param_3,undefined2 param_4,undefined1 param_5)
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
  F_F67D8_select_bank(uVar2);
  do {
    bVar3 = in(0x150);
  } while ((bVar3 & 0x80) == 0);
  F_F2A08_dma_setup(1,param_3 * 0x100 + (param_3 >> 8),uVar6,iVar1);
  F_F2B34_scsi_data_phase_long(1,local_c,iVar1 == 0);
  F_F2B67_scsi_run_transfer();
  F_F67D8_select_bank(0x80);
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F3213_cdb_E8_read_image f2b8:0693 */
void __cdecl16far
F_F3213_cdb_E8_read_image
          (undefined2 param_1,undefined2 param_2,uint param_3,undefined2 param_4,undefined1 param_5)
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
  F_F68AA_port218_bit3_on();
  F_F67D8_select_bank(bVar3);
  do {
    bVar4 = in(0x150);
  } while ((bVar4 & 0x80) == 0);
  if (param_2._1_1_ == 3) {
    bVar4 = bVar8 + CARRY2(uVar2,uStack_10);
    if ((1 < bVar4) || ((bVar4 == 1 && (uVar2 + uStack_10 != 0)))) {
      uVar9 = 0;
      F_F2A08_dma_setup(0,uVar5 + uVar2,uVar7,-uVar2);
      F_F2B34_scsi_data_phase_long(0,-uVar2,uVar9);
      F_F2B67_scsi_run_transfer();
      F_F67D8_select_bank(bVar3 + 1);
      uVar9 = 0;
      F_F2A08_dma_setup(0,0,0x8000,uVar1 + uVar2);
      F_F2B34_scsi_data_phase_long(0,uVar1 + uVar2,uVar9);
      goto LAB_f000_335e;
    }
  }
  F_F2A08_dma_setup(0,uVar5 + uVar2,uVar7,uVar1);
  F_F2B34_scsi_data_phase_long(0,uStack_10,bVar8);
LAB_f000_335e:
  F_F2B67_scsi_run_transfer();
  F_F67D8_select_bank(0x80);
  iVar6 = F_F62C0_get_memory_mode();
  F_F6290_set_memory_mode(iVar6);
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F3387_cdb_EA_write_image f2b8:0807 */
void __cdecl16far
F_F3387_cdb_EA_write_image
          (undefined2 param_1,undefined2 param_2,uint param_3,undefined2 param_4,undefined1 param_5)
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
  F_F6290_set_memory_mode(1);
  F_F67D8_select_bank(bVar3);
  do {
    bVar4 = in(0x150);
  } while ((bVar4 & 0x80) == 0);
  if (param_2._1_1_ == 3) {
    bVar4 = bVar8 + CARRY2(uVar2,uStack_10);
    if ((1 < bVar4) || ((bVar4 == 1 && (uVar2 + uStack_10 != 0)))) {
      uVar9 = 1;
      F_F2A08_dma_setup(1,uVar5 + uVar2,uVar7,-uVar2);
      F_F2B34_scsi_data_phase_long(1,-uVar2,uVar9);
      F_F2B67_scsi_run_transfer();
      F_F67D8_select_bank(bVar3 + 1);
      uVar9 = 1;
      F_F2A08_dma_setup(1,0,0x8000,uVar1 + uVar2);
      F_F2B34_scsi_data_phase_long(1,uVar1 + uVar2,uVar9);
      goto LAB_f000_34dd;
    }
  }
  F_F2A08_dma_setup(1,uVar5 + uVar2,uVar7,uVar1);
  F_F2B34_scsi_data_phase_long(1,uStack_10,bVar8);
LAB_f000_34dd:
  F_F2B67_scsi_run_transfer();
  F_F67D8_select_bank(0x80);
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F34FB_cdb_DC_read_port f2b8:097b */
void __cdecl16near F_F34FB_cdb_DC_read_port(undefined2 param_1,uint param_2,byte param_3)
{
  int iVar1;
  char cVar2;
  iVar1 = param_2 * 0x100 + (param_2 >> 8);
  if (param_1._1_1_ == '\0') {
    cVar2 = in(iVar1);
    DAT_0000_1d70 = (int)cVar2;
  }
  else if (param_1._1_1_ == '\x01') {
    DAT_0000_1d70 = in(iVar1);
  }
  F_F2A08_dma_setup(0,0x1970,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F356B_cdb_DD_write_port f2b8:09eb */
void __cdecl16near F_F356B_cdb_DD_write_port(undefined2 param_1,uint param_2,byte param_3)
{
  int iVar1;
  F_F2A08_dma_setup(1,0x1972,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(1,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  iVar1 = param_2 * 0x100 + (param_2 >> 8);
  if (param_1._1_1_ == '\0') {
    out(iVar1,DAT_0000_1d72);
  }
  else if (param_1._1_1_ == '\x01') {
    out(iVar1,CONCAT11(DAT_0000_1d73,DAT_0000_1d72));
  }
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F35F5_cdb_00_test_ready f2b8:0a75 */
void __cdecl16near F_F35F5_cdb_00_test_ready(void)
{
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F360B_set_first_poll f2b8:0a8b */
void __cdecl16far F_F360B_set_first_poll(undefined2 param_1)
{
  DAT_0000_048c = param_1;
  return;
}

/* ==== F_F361D_is_first_poll f2b8:0a9d */
undefined2 __cdecl16far F_F361D_is_first_poll(void)
{
  return DAT_0000_048c;
}

/* ==== F_F362C_cdb_02_anything_new f2b8:0aac */
/* BRANCH LOST at F2B8:0AF5 (other way: sub ax, ax) */
void __cdecl16near F_F362C_cdb_02_anything_new(void)
{
  int iVar1;
  iVar1 = F_F361D_is_first_poll();
  if (iVar1 == 1) {
    DAT_0000_0488 = 6;
    DAT_0000_048a = 0x29;
    F_F29B7_scsi_set_status(2);
    F_F360B_set_first_poll(0);
  }
  else {
    F_F5D47_is_something_new();
    DAT_0000_0488 = 9;
    DAT_0000_048a = 0x80;
    F_F29B7_scsi_set_status(2);
  }
  return;
}

/* ==== F_F3683_cdb_03_request_sense f2b8:0b03 */
void __cdecl16near F_F3683_cdb_03_request_sense(byte param_1)
{
  DAT_0000_0490 = (undefined1)DAT_0000_0488;
  DAT_0000_049a = (undefined1)DAT_0000_048a;
  F_F2A08_dma_setup(0,0x8e,0x40,(uint)param_1);
  F_F2B02_scsi_data_phase(0,(uint)param_1);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  DAT_0000_0488 = 0;
  DAT_0000_048a = 0;
  return;
}

/* ==== F_F36D8_cdb_12_inquiry f2b8:0b58 */
void __cdecl16near F_F36D8_cdb_12_inquiry(uint param_1,undefined2 param_2,byte param_3)
{
  uint uVar1;
  if ((param_1 & 0xe000) == 0) {
    uVar1 = 0xa0;
  }
  else {
    uVar1 = 0xc4;
  }
  F_F2A08_dma_setup(0,uVar1,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F3723_cdb_C0_bus_send_2 f2b8:0ba3 */
/* BRANCH LOST at F2B8:0C0B (other way: sub ax, ax) */
int __cdecl16near F_F3723_cdb_C0_bus_send_2(byte param_1)
{
  int iVar1;
  F_F2A08_dma_setup(1,0x1974,0x40,(uint)param_1);
  F_F2B02_scsi_data_phase(1,(uint)param_1);
  F_F2B67_scsi_run_transfer();
  iVar1 = F_F6B78_read_word_argument();
  if (iVar1 == 0x77e0) {
    F_F1FA3_pc_watchdog_start();
  }
  else if (iVar1 == 0x77e1) {
    F_F1FC1_pc_watchdog_stop();
  }
  F_F379F_bus_send_2_checked(iVar1);
  F_F29B7_scsi_set_status(8);
  return iVar1;
}

/* ==== F_F379F_bus_send_2_checked f2b8:0c1f */
bool __cdecl16far F_F379F_bus_send_2_checked(undefined2 param_1)
{
  char cVar1;
  cVar1 = F_F897A_bus_send_2((undefined1)param_1);
  return cVar1 == '\0';
}

/* ==== F_F37C0_bus_send_4_checked f2b8:0c40 */
bool __cdecl16far F_F37C0_bus_send_4_checked(undefined2 param_1,undefined2 param_2)
{
  char cVar1;
  cVar1 = F_F893D_bus_send_4((undefined1)param_1,(undefined1)param_2);
  return cVar1 == '\0';
}

/* ==== F_F37E5_bus_send_8_checked f2b8:0c65 */
bool __cdecl16far
F_F37E5_bus_send_8_checked
          (undefined2 param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)
{
  char cVar1;
  cVar1 = F_F88E8_bus_send_8((undefined1)param_1,(undefined1)param_2,(undefined1)param_3,
                             (undefined1)param_4);
  return cVar1 == '\0';
}

/* ==== F_F3810_cdb_C0_bus_send_4 f2b8:0c90 */
/* BRANCH LOST at F2B8:0CEE (other way: sub ax, ax) */
undefined4 __cdecl16near F_F3810_cdb_C0_bus_send_4(byte param_1)
{
  int iVar1;
  undefined2 uVar2;
  undefined2 in_DX;
  undefined2 uVar3;
  F_F2A08_dma_setup(1,0x197a,0x40,(uint)param_1);
  F_F2B02_scsi_data_phase(1,(uint)param_1);
  F_F2B67_scsi_run_transfer();
  iVar1 = F_F6BB3_read_long_argument((byte *)0x40197a);
  uVar3 = in_DX;
  uVar2 = F_F6B55(iVar1,in_DX);
  F_F37C0_bus_send_4_checked(uVar2,uVar3);
  F_F29B7_scsi_set_status(8);
  return CONCAT22(in_DX,iVar1);
}

/* ==== F_F3885_cdb_C0_bus_send_8 f2b8:0d05 */
/* BRANCH LOST at F2B8:0D96 (other way: sub ax, ax) */
void __cdecl16near F_F3885_cdb_C0_bus_send_8(byte param_1)
{
  F_F2A08_dma_setup(1,0x1984,0x40,(uint)param_1);
  F_F2B02_scsi_data_phase(1,(uint)param_1);
  F_F2B67_scsi_run_transfer();
  F_F37E5_bus_send_8_checked
            (CONCAT11(DAT_0000_1d84,DAT_0000_1d85),CONCAT11(DAT_0000_1d86,DAT_0000_1d87),
             CONCAT11(DAT_0000_1d88,DAT_0000_1d89),CONCAT11(DAT_0000_1d8a,DAT_0000_1d8b));
  F_F29B7_scsi_set_status(8);
  return;
}

/* ==== F_F3927_cdb_C0_bus_send_n f2b8:0da7 */
/* BRANCH LOST at F2B8:0DEF (other way: sub ax, ax) */
void __cdecl16near F_F3927_cdb_C0_bus_send_n(byte param_1)
{
  F_F2A08_dma_setup(1,0x198e,0x40,(uint)param_1);
  F_F2B02_scsi_data_phase(1,(uint)param_1);
  F_F2B67_scsi_run_transfer();
  F_F7F4A_bus_queue(param_1 - 1,0x40198e);
  F_F29B7_scsi_set_status(8);
  return;
}

/* ==== F_F397E_cdb_C2_scan_mode f2b8:0dfe */
void __cdecl16near F_F397E_cdb_C2_scan_mode(undefined2 param_1,undefined2 param_2,char param_3)
{
  byte bVar1;
  int iVar2;
  if (param_1._1_1_ == '\0') {
    F_F68DA_set_scan_mode((uint)(byte)param_3);
    if (param_3 == '\0') {
      F_F7DB5(1);
      iVar2 = F_F7D60();
      if ((iVar2 == 0) && (iVar2 = F_F7DA6(), iVar2 == 1)) {
        F_F7D00_meter_show();
      }
    }
    else {
      F_F7DB5(0);
      iVar2 = F_F7D60();
      if (iVar2 == 1) {
        F_F7D4A_meter_hide();
      }
    }
    if ((param_3 == '\x01') || (param_3 == '\x02')) {
      iVar2 = 2;
    }
    else if ((param_3 == '\x03') || (param_3 == '\x04')) {
      iVar2 = 5;
    }
    else {
      if (param_3 != '\x05') {
        if ((param_3 == '\f') || (param_3 == '\r')) {
          F_F2FD8_line_profile_clear();
          return;
        }
        return;
      }
      iVar2 = 0x13;
    }
    F_F6A75_clear_banks(iVar2,0);
    return;
  }
  if (param_1._1_1_ != '\x01') {
    if (param_1._1_1_ == '\x02') {
      F_F7D6F((uint)(byte)param_3);
    }
    else if (param_1._1_1_ != '\x03') {
      return;
    }
    goto LAB_f000_3a94;
  }
  if (param_3 == '\0') {
    iVar2 = F_F62C0_get_memory_mode();
    if (iVar2 != 0) {
      bVar1 = 0x12;
      goto LAB_f000_3a63;
    }
  }
  else {
    iVar2 = F_F62C0_get_memory_mode();
    if (iVar2 != 1) {
      bVar1 = 0x13;
LAB_f000_3a63:
      F_F6CB3_photo_text(bVar1,0,(undefined1 *)0x0,0);
    }
  }
  F_F6290_set_memory_mode((uint)(byte)param_3);
LAB_f000_3a94:
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F3AA1_cdb_C3_image_setting f2b8:0f21 */
undefined2 __cdecl16far F_F3AA1_cdb_C3_image_setting(byte param_1)
{
  byte bVar1;
  uint unaff_SS;
  uint uVar2;
  undefined4 *puVar3;
  char local_44;
  byte local_43;
  undefined4 local_42;
  undefined2 local_4;
  F_F2A08_dma_setup(1,(uint)&local_44,unaff_SS,(uint)param_1);
  F_F2B02_scsi_data_phase(1,(uint)param_1);
  F_F2B67_scsi_run_transfer();
  local_4 = F_F6B78_read_word_argument();
  if (local_44 == '\b') {
    if (local_43 == 0) {
      F_F678B_frame_interrupt_off();
    }
    F_F67C6_set_freeze_pending((uint)(local_43 != 0));
  }
  else if (local_44 == '\a') {
    if (local_43 == 0) {
      F_F6862_port218_bit0_off();
    }
    else {
      F_F684A_port218_bit0_on();
    }
  }
  else if (local_44 == '\x06') {
    if (local_43 == 0) {
      F_F6892_port218_bit1_on();
    }
    else {
      F_F687A_port218_bit1_off();
    }
  }
  else if (local_44 == '\x05') {
    if (local_43 < 5) {
                          switch((undefined4)*(undefined2 *)((uint)local_43 * 2 + 0xfda)) {
      case 0xf3b64:
        F_F67EB_out_21A((undefined1)local_42);
        break;
      case 0xf3b6e:
        F_F67FE_out_21E(CONCAT11((undefined1)local_42,local_42._1_1_));
        break;
      case 0xf3b85:
        F_F6811_out_21C(CONCAT11((undefined1)local_42,local_42._1_1_));
        break;
      case 0xf3b9c:
        F_F6824_out_214(local_42._1_1_);
        break;
      case 0xf3ba7:
        F_F6837_out_212(local_42._1_1_);
      }
    }
  }
  else if (local_44 == '\x04') {
    F_F670B_clear_text_area();
  }
  else if (local_44 == '\x03') {
    F_F653C_put_char((undefined1)local_42,local_42._1_1_,(byte)(local_42 >> 0x10));
  }
  else if (local_44 == '\x02') {
    F_F3D53_photo_start();
  }
  else if (local_44 == '\x01') {
    if (local_43 == 0) {
      F_F6CB3_photo_text(0xc,(uint)((local_42 & 0x10) != 0),(undefined1 *)0x0,0);
      F_F6CB3_photo_text(0xd,(uint)((local_42 & 8) != 0),(undefined1 *)0x0,0);
      F_F6CB3_photo_text(0xe,(uint)((local_42 & 4) != 0),(undefined1 *)0x0,0);
      F_F6CB3_photo_text(0xf,(uint)((local_42 & 2) != 0),(undefined1 *)0x0,0);
      F_F6CB3_photo_text(0x11,local_42._1_1_ & 3,(undefined1 *)0x0,0);
      F_F6CB3_photo_text(0x10,(uint)((local_42 & 1) != 0),(undefined1 *)0x0,0);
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
      if (local_43 != 6) goto LAB_f000_3d41;
      unaff_SS = 0;
      puVar3 = (undefined4 *)0x0;
      uVar2 = CONCAT11((undefined1)local_42,local_42._1_1_);
      bVar1 = 0x18;
    }
    F_F6CB3_photo_text(bVar1,uVar2,(undefined1 *)puVar3,unaff_SS);
  }
LAB_f000_3d41:
  F_F29B7_scsi_set_status(0);
  return local_4;
}

/* ==== F_F3D53_photo_start f2b8:11d3 */
undefined2 __cdecl16far F_F3D53_photo_start(void)
{
  out(0x160,1);
  return 1;
}

/* ==== F_F3D66_photo_status_check f2b8:11e6 */
undefined2 __cdecl16far F_F3D66_photo_status_check(void)
{
  byte bVar1;
  int iVar2;
  undefined2 uVar3;
  bVar1 = in(0x150);
  iVar2 = F_F583A((uint)(bVar1 & 1));
  uVar3 = 0;
  if (iVar2 != 0) {
    uVar3 = F_F5D36_mark_something_new();
    if ((bVar1 & 1) == 0) {
      uVar3 = 0;
      out(0x160,0);
    }
  }
  return uVar3;
}

/* ==== F_F3D9C_cdb_D0_read_all_registers f2b8:121c */
void __cdecl16near F_F3D9C_cdb_D0_read_all_registers(byte param_1)
{
  F_F2A85_dma_setup_2(0,0x14b4,0x40,(uint)param_1 << 2);
  F_F2B02_scsi_data_phase(0,(uint)param_1 * 4);
  F_F2B67_scsi_run_transfer();
  F_F5D58_clear_new_marks();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F3DE5_cdb_C8_read_optics f2b8:1265 */
void __cdecl16far F_F3DE5_cdb_C8_read_optics(undefined2 param_1,undefined2 param_2,byte param_3)
{
  char *pcVar1;
  int iVar2;
  char *pcVar3;
  bool bVar4;
  bVar4 = true;
  pcVar3 = (char *)0x1289;
  iVar2 = 0x24;
  do {
    if (iVar2 == 0) break;
    iVar2 = iVar2 + -1;
    pcVar1 = pcVar3;
    pcVar3 = pcVar3 + 1;
    bVar4 = param_1._1_1_ == *pcVar1;
  } while (!bVar4);
  if (bVar4) {
                        switch((undefined4)*(undefined2 *)(pcVar3 + (0x46 - iVar2))) {
    case 0xf3e75:
      DAT_0000_1e10 = DAT_0000_1904;
      DAT_0000_1e11 = DAT_0000_1905;
      DAT_0000_1e12 = DAT_0000_1906._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1906;
      break;
    case 0xf3e8d:
      DAT_0000_1e10 = DAT_0000_1908;
      DAT_0000_1e11 = DAT_0000_1909;
      DAT_0000_1e12 = DAT_0000_190a._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_190a;
      break;
    case 0xf3ea5:
      DAT_0000_1e10 = DAT_0000_190c;
      DAT_0000_1e11 = DAT_0000_190d;
      DAT_0000_1e12 = DAT_0000_190e._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_190e;
      break;
    case 0xf3ebd:
      DAT_0000_1e10 = DAT_0000_1910;
      DAT_0000_1e11 = DAT_0000_1911;
      DAT_0000_1e12 = DAT_0000_1912._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1912;
      break;
    case 0xf3ed5:
      DAT_0000_1e10 = DAT_0000_1914;
      DAT_0000_1e11 = DAT_0000_1915;
      DAT_0000_1e12 = DAT_0000_1916._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1916;
      break;
    case 0xf3eed:
      DAT_0000_1e10 = DAT_0000_1ae0;
      DAT_0000_1e11 = DAT_0000_1ae1;
      DAT_0000_1e12 = DAT_0000_1ae2._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1ae2;
      break;
    case 0xf3f05:
      DAT_0000_1e10 = DAT_0000_1918;
      DAT_0000_1e11 = DAT_0000_1919;
      DAT_0000_1e12 = DAT_0000_191a._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_191a;
      break;
    case 0xf3f1d:
      DAT_0000_1e10 = DAT_0000_191c;
      DAT_0000_1e11 = DAT_0000_191d;
      DAT_0000_1e12 = DAT_0000_191e._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_191e;
      break;
    case 0xf3f35:
      DAT_0000_1e10 = DAT_0000_1920;
      DAT_0000_1e11 = DAT_0000_1921;
      DAT_0000_1e12 = DAT_0000_1922._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1922;
      break;
    case 0xf3f4d:
      DAT_0000_1e10 = DAT_0000_1924;
      DAT_0000_1e11 = DAT_0000_1925;
      DAT_0000_1e12 = DAT_0000_1927;
      DAT_0000_1e13 = DAT_0000_1926;
      break;
    case 0xf3f65:
      DAT_0000_1e10 = DAT_0000_1928;
      DAT_0000_1e11 = DAT_0000_1929;
      DAT_0000_1e12 = DAT_0000_192b;
      DAT_0000_1e13 = DAT_0000_192a;
      break;
    case 0xf3f7d:
      DAT_0000_1e10 = DAT_0000_192c;
      DAT_0000_1e11 = DAT_0000_192d;
      DAT_0000_1e12 = DAT_0000_192f;
      DAT_0000_1e13 = DAT_0000_192e;
      break;
    case 0xf3f95:
      DAT_0000_1e10 = DAT_0000_1930;
      DAT_0000_1e11 = DAT_0000_1931;
      DAT_0000_1e12 = DAT_0000_1933;
      DAT_0000_1e13 = DAT_0000_1932;
      break;
    case 0xf3fad:
      DAT_0000_1e10 = DAT_0000_1934;
      DAT_0000_1e11 = DAT_0000_1935;
      DAT_0000_1e12 = DAT_0000_1937;
      DAT_0000_1e13 = DAT_0000_1936;
      break;
    case 0xf3fc5:
      DAT_0000_1e10 = DAT_0000_1938;
      DAT_0000_1e11 = DAT_0000_1939;
      DAT_0000_1e12 = DAT_0000_193b;
      DAT_0000_1e13 = DAT_0000_193a;
      break;
    case 0xf3fdd:
      DAT_0000_1e10 = DAT_0000_193c;
      DAT_0000_1e11 = DAT_0000_193d;
      DAT_0000_1e12 = DAT_0000_193f;
      DAT_0000_1e13 = DAT_0000_193e;
      break;
    case 0xf3ff5:
      DAT_0000_1e10 = DAT_0000_1940;
      DAT_0000_1e11 = DAT_0000_1941;
      DAT_0000_1e12 = DAT_0000_1943;
      DAT_0000_1e13 = DAT_0000_1942;
      break;
    case 0xf400d:
      DAT_0000_1e10 = DAT_0000_1944;
      DAT_0000_1e11 = DAT_0000_1945;
      DAT_0000_1e12 = DAT_0000_1947;
      DAT_0000_1e13 = DAT_0000_1946;
      break;
    case 0xf4025:
      DAT_0000_1e10 = DAT_0000_1948;
      DAT_0000_1e11 = DAT_0000_1949;
      DAT_0000_1e12 = DAT_0000_194b;
      DAT_0000_1e13 = DAT_0000_194a;
      break;
    case 0xf403d:
      DAT_0000_1e10 = DAT_0000_194c;
      DAT_0000_1e11 = DAT_0000_194d;
      DAT_0000_1e12 = DAT_0000_194f;
      DAT_0000_1e13 = DAT_0000_194e;
      break;
    case 0xf4055:
      DAT_0000_1e10 = DAT_0000_1950;
      DAT_0000_1e11 = DAT_0000_1951;
      DAT_0000_1e12 = DAT_0000_1953;
      DAT_0000_1e13 = DAT_0000_1952;
      break;
    case 0xf406d:
      DAT_0000_1e10 = DAT_0000_1954;
      DAT_0000_1e11 = DAT_0000_1955;
      DAT_0000_1e12 = DAT_0000_1957;
      DAT_0000_1e13 = DAT_0000_1956;
      break;
    case 0xf4085:
      DAT_0000_1e10 = DAT_0000_1958;
      DAT_0000_1e11 = DAT_0000_1959;
      DAT_0000_1e12 = DAT_0000_195a._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_195a;
      break;
    case 0xf409d:
      DAT_0000_1e10 = DAT_0000_195c;
      DAT_0000_1e11 = DAT_0000_195d;
      DAT_0000_1e12 = DAT_0000_195e._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_195e;
      break;
    case 0xf40b5:
      DAT_0000_1e10 = DAT_0000_1960;
      DAT_0000_1e11 = DAT_0000_1961;
      DAT_0000_1e12 = DAT_0000_1962._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1962;
      break;
    case 0xf40cd:
      DAT_0000_1e10 = DAT_0000_1964;
      DAT_0000_1e11 = DAT_0000_1965;
      DAT_0000_1e12 = DAT_0000_1966._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1966;
      break;
    case 0xf40e5:
      DAT_0000_1e10 = DAT_0000_1968;
      DAT_0000_1e11 = DAT_0000_1969;
      DAT_0000_1e12 = DAT_0000_196a._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_196a;
      break;
    case 0xf40fd:
      DAT_0000_1e10 = DAT_0000_196c;
      DAT_0000_1e11 = DAT_0000_196d;
      DAT_0000_1e12 = DAT_0000_196e._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_196e;
      break;
    case 0xf4115:
      DAT_0000_1e10 = DAT_0000_1970;
      DAT_0000_1e11 = DAT_0000_1971;
      DAT_0000_1e12 = DAT_0000_1972._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1972;
      break;
    case 0xf412d:
      DAT_0000_1e10 = DAT_0000_1974;
      DAT_0000_1e11 = DAT_0000_1975;
      DAT_0000_1e12 = DAT_0000_1976._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1976;
      break;
    case 0xf4145:
      DAT_0000_1e10 = DAT_0000_1978;
      DAT_0000_1e11 = DAT_0000_1979;
      DAT_0000_1e12 = DAT_0000_197a._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_197a;
      break;
    case 0xf415c:
      DAT_0000_1e10 = DAT_0000_197c;
      DAT_0000_1e11 = DAT_0000_197d;
      DAT_0000_1e12 = DAT_0000_197e._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_197e;
      break;
    case 0xf4173:
      DAT_0000_1e10 = DAT_0000_1980;
      DAT_0000_1e11 = DAT_0000_1981;
      DAT_0000_1e12 = DAT_0000_1982._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1982;
      break;
    case 0xf418a:
      DAT_0000_1e10 = DAT_0000_1984;
      DAT_0000_1e11 = DAT_0000_1985;
      DAT_0000_1e12 = DAT_0000_1986._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1986;
      break;
    case 0xf41a1:
      DAT_0000_1e10 = DAT_0000_1988;
      DAT_0000_1e11 = DAT_0000_1989;
      DAT_0000_1e12 = DAT_0000_198a._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_198a;
      break;
    case 0xf41b8:
      DAT_0000_1e10 = DAT_0000_198c;
      DAT_0000_1e11 = DAT_0000_198d;
      DAT_0000_1e12 = DAT_0000_198f;
      DAT_0000_1e13 = DAT_0000_198e;
    }
  }
  F_F2A08_dma_setup(0,0x1a10,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F4205_cdb_C6_read_gun f2b8:1685 */
void __cdecl16far F_F4205_cdb_C6_read_gun(uint param_1,undefined2 param_2,byte param_3)
{
  uint uVar1;
  uVar1 = (param_1 >> 8) - 0x10;
  if (uVar1 < 8) {
                        switch((undefined4)*(undefined2 *)((undefined1 *)&DAT_0000_1aa5 + uVar1 * 2)) {
    case 0xf4235:
      DAT_0000_1e14 = DAT_0000_18ec;
      DAT_0000_1e15 = DAT_0000_18ed;
      DAT_0000_1e16 = DAT_0000_18ef;
      DAT_0000_1e17 = DAT_0000_18ee;
      break;
    case 0xf424d:
      DAT_0000_1e14 = DAT_0000_18f0;
      DAT_0000_1e15 = DAT_0000_18f1;
      DAT_0000_1e16 = DAT_0000_18f3;
      DAT_0000_1e17 = DAT_0000_18f2;
      break;
    case 0xf4265:
      DAT_0000_1e14 = DAT_0000_18f4;
      DAT_0000_1e15 = DAT_0000_18f5;
      DAT_0000_1e16 = DAT_0000_18f6._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_18f6;
      break;
    case 0xf427c:
      DAT_0000_1e14 = DAT_0000_18f8;
      DAT_0000_1e15 = DAT_0000_18f9;
      DAT_0000_1e16 = DAT_0000_18fa._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_18fa;
      break;
    case 0xf4293:
      DAT_0000_1e14 = DAT_0000_18fc;
      DAT_0000_1e15 = DAT_0000_18fd;
      DAT_0000_1e16 = DAT_0000_18fe._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_18fe;
      break;
    case 0xf42aa:
      DAT_0000_1e14 = DAT_0000_1900;
      DAT_0000_1e15 = DAT_0000_1901;
      DAT_0000_1e16 = DAT_0000_1902._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_1902;
      break;
    case 0xf42c1:
      DAT_0000_1e14 = DAT_0000_1a6c;
      DAT_0000_1e15 = DAT_0000_1a6d;
      DAT_0000_1e16 = DAT_0000_1a6e._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_1a6e;
      break;
    case 0xf42d8:
      DAT_0000_1e14 = DAT_0000_1ae4;
      DAT_0000_1e15 = DAT_0000_1ae5;
      DAT_0000_1e16 = DAT_0000_1ae6._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_1ae6;
    }
  }
  F_F2A08_dma_setup(0,0x1a14,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F4324_cdb_C7_read_lab6 f2b8:17a4 */
void __cdecl16far F_F4324_cdb_C7_read_lab6(undefined2 param_1,undefined2 param_2,byte param_3)
{
  if (param_1._1_1_ == '\0') {
    DAT_0000_1e18 = 0;
    DAT_0000_1e19 = (DAT_0000_18c2 & 4) != 0;
    DAT_0000_1e1a = DAT_0000_1a73;
    DAT_0000_1e1b = DAT_0000_1a72;
    DAT_0000_1e1c = DAT_0000_1a77;
    DAT_0000_1e1d = DAT_0000_1a76;
    DAT_0000_1e1e = DAT_0000_1a7a._1_1_;
    DAT_0000_1e1f = (undefined1)DAT_0000_1a7a;
    DAT_0000_1e20 = DAT_0000_1a7e._1_1_;
    DAT_0000_1e21 = (undefined1)DAT_0000_1a7e;
    DAT_0000_1e22 = DAT_0000_1a82._1_1_;
    DAT_0000_1e23 = (undefined1)DAT_0000_1a82;
    DAT_0000_1e24 = DAT_0000_1a86._1_1_;
    DAT_0000_1e25 = (undefined1)DAT_0000_1a86;
    DAT_0000_1e26 = DAT_0000_1a8a._1_1_;
    DAT_0000_1e27 = (undefined1)DAT_0000_1a8a;
    DAT_0000_1e28 = DAT_0000_1a8e._1_1_;
    DAT_0000_1e29 = (undefined1)DAT_0000_1a8e;
  }
  F_F2A08_dma_setup(0,0x1a18,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F43E2_cdb_C4_read_vacuum f2b8:1862 */
void __cdecl16far F_F43E2_cdb_C4_read_vacuum(uint param_1,undefined2 param_2,byte param_3)
{
  if (param_1 >> 8 < 5) {
                        switch((undefined4)*(undefined2 *)((param_1 >> 8) * 2 + 0x187f)) {
    case 0xf4409:
      DAT_0000_1e2a = DAT_0000_18b4;
      DAT_0000_1e2b = DAT_0000_18b5;
      DAT_0000_1e2c = DAT_0000_18b7;
      DAT_0000_1e2d = DAT_0000_18b6;
      break;
    case 0xf4420:
      DAT_0000_1e2a = DAT_0000_18b8;
      DAT_0000_1e2b = DAT_0000_18b9;
      DAT_0000_1e2c = DAT_0000_18bb;
      DAT_0000_1e2d = DAT_0000_18ba;
      break;
    case 0xf4437:
      DAT_0000_1e2a = DAT_0000_18bc;
      DAT_0000_1e2b = DAT_0000_18bd;
      DAT_0000_1e2c = DAT_0000_18bf;
      DAT_0000_1e2d = DAT_0000_18be;
      break;
    case 0xf444e:
      DAT_0000_1e2a = DAT_0000_18c0;
      DAT_0000_1e2b = DAT_0000_18c1;
      DAT_0000_1e2c = DAT_0000_18c3;
      DAT_0000_1e2d = DAT_0000_18c2;
      break;
    case 0xf4465:
      DAT_0000_1e2a = DAT_0000_18e8;
      DAT_0000_1e2b = DAT_0000_18e9;
      DAT_0000_1e2c = DAT_0000_18eb;
      DAT_0000_1e2d = DAT_0000_18ea;
    }
  }
  F_F2A08_dma_setup(0,0x1a2a,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F44B1_cdb_C5_read_lv f2b8:1931 */
void __cdecl16far F_F44B1_cdb_C5_read_lv(uint param_1,undefined2 param_2,byte param_3)
{
  uint uVar1;
  uVar1 = (param_1 >> 8) - 4;
  if (uVar1 < 0xe) {
                        switch((undefined4)*(undefined2 *)(uVar1 * 2 + 0x1951)) {
    case 0xf44ed:
      DAT_0000_1e2e = DAT_0000_18c4;
      DAT_0000_1e2f = DAT_0000_18c5;
      DAT_0000_1e30 = DAT_0000_18c6._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18c6;
      break;
    case 0xf4505:
      DAT_0000_1e2e = DAT_0000_18c8;
      DAT_0000_1e2f = DAT_0000_18c9;
      DAT_0000_1e30 = DAT_0000_18ca._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18ca;
      break;
    case 0xf451d:
      DAT_0000_1e2e = DAT_0000_18cc;
      DAT_0000_1e2f = DAT_0000_18cd;
      DAT_0000_1e30 = DAT_0000_18ce._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18ce;
      break;
    case 0xf4535:
      DAT_0000_1e2e = DAT_0000_18d0;
      DAT_0000_1e2f = DAT_0000_18d1;
      DAT_0000_1e30 = DAT_0000_18d2._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18d2;
      break;
    case 0xf454d:
      DAT_0000_1e2e = DAT_0000_18d4;
      DAT_0000_1e2f = DAT_0000_18d5;
      DAT_0000_1e30 = DAT_0000_18d6._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18d6;
      break;
    case 0xf4565:
      DAT_0000_1e2e = DAT_0000_18d8;
      DAT_0000_1e2f = DAT_0000_18d9;
      DAT_0000_1e30 = DAT_0000_18da._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18da;
      break;
    case 0xf457c:
      DAT_0000_1e2e = DAT_0000_18dc;
      DAT_0000_1e2f = DAT_0000_18dd;
      DAT_0000_1e30 = DAT_0000_18de._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18de;
      break;
    case 0xf4593:
      DAT_0000_1e2e = DAT_0000_18e0;
      DAT_0000_1e2f = DAT_0000_18e1;
      DAT_0000_1e30 = DAT_0000_18e3;
      DAT_0000_1e31 = DAT_0000_18e2;
      break;
    case 0xf45aa:
      F_F2A08_dma_setup(0,0x2266,0x40,100);
      F_F2B02_scsi_data_phase(0,100);
      F_F2B67_scsi_run_transfer();
      F_F29B7_scsi_set_status(0);
      F_F4CE2();
      return;
    case 0xf45dd:
      DAT_0000_1e2e = DAT_0000_1adc;
      DAT_0000_1e2f = DAT_0000_1add;
      DAT_0000_1e30 = DAT_0000_1ade._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_1ade;
    }
  }
  F_F2A08_dma_setup(0,0x1a2e,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F4629_cdb_CA_read_auto f2b8:1aa9 */
void __cdecl16far F_F4629_cdb_CA_read_auto(uint param_1,undefined2 param_2,byte param_3)
{
  uint uVar1;
  uVar1 = (param_1 >> 8) - 0x90;
  if (uVar1 < 0xc) {
                        switch((undefined4)*(undefined2 *)(uVar1 * 2 + 0x1aca)) {
    case 0xf4662:
      DAT_0000_1e32 = DAT_0000_1990;
      DAT_0000_1e33 = DAT_0000_1991;
      DAT_0000_1e34 = DAT_0000_1993;
      DAT_0000_1e35 = DAT_0000_1992;
      break;
    case 0xf467a:
      DAT_0000_1e32 = DAT_0000_1994;
      DAT_0000_1e33 = DAT_0000_1995;
      DAT_0000_1e34 = DAT_0000_1997;
      DAT_0000_1e35 = DAT_0000_1996;
      break;
    case 0xf4692:
      DAT_0000_1e32 = DAT_0000_1998;
      DAT_0000_1e33 = DAT_0000_1999;
      DAT_0000_1e34 = DAT_0000_199b;
      DAT_0000_1e35 = DAT_0000_199a;
      break;
    case 0xf46aa:
      DAT_0000_1e32 = DAT_0000_19e4;
      DAT_0000_1e33 = DAT_0000_19e5;
      DAT_0000_1e34 = DAT_0000_19e7;
      DAT_0000_1e35 = DAT_0000_19e6;
      break;
    case 0xf46c2:
      DAT_0000_1e32 = DAT_0000_19fc;
      DAT_0000_1e33 = DAT_0000_19fd;
      DAT_0000_1e34 = DAT_0000_19ff;
      DAT_0000_1e35 = DAT_0000_19fe;
      break;
    case 0xf46da:
      DAT_0000_1e32 = DAT_0000_1a64;
      DAT_0000_1e33 = DAT_0000_1a65;
      DAT_0000_1e34 = DAT_0000_1a66._1_1_;
      DAT_0000_1e35 = (undefined1)DAT_0000_1a66;
      break;
    case 0xf46f2:
      DAT_0000_1e32 = DAT_0000_1ab8;
      DAT_0000_1e33 = DAT_0000_1ab9;
      DAT_0000_1e34 = DAT_0000_1abb;
      DAT_0000_1e35 = DAT_0000_1aba;
      break;
    case 0xf4709:
      DAT_0000_1e32 = DAT_0000_1abc;
      DAT_0000_1e33 = DAT_0000_1abd;
      DAT_0000_1e34 = DAT_0000_1abf;
      DAT_0000_1e35 = DAT_0000_1abe;
      break;
    case 0xf4720:
      DAT_0000_1e32 = DAT_0000_1ac0;
      DAT_0000_1e33 = DAT_0000_1ac1;
      DAT_0000_1e34 = DAT_0000_1ac3;
      DAT_0000_1e35 = DAT_0000_1ac2;
      break;
    case 0xf4737:
      DAT_0000_1e32 = DAT_0000_1ac4;
      DAT_0000_1e33 = DAT_0000_1ac5;
      DAT_0000_1e34 = DAT_0000_1ac7;
      DAT_0000_1e35 = DAT_0000_1ac6;
      break;
    case 0xf474e:
      DAT_0000_1e32 = DAT_0000_1ac8;
      DAT_0000_1e33 = DAT_0000_1ac9;
      DAT_0000_1e34 = DAT_0000_1acb;
      DAT_0000_1e35 = DAT_0000_1aca;
      break;
    case 0xf4765:
      DAT_0000_1e32 = DAT_0000_1acc;
      DAT_0000_1e33 = DAT_0000_1acd;
      DAT_0000_1e34 = DAT_0000_1acf;
      DAT_0000_1e35 = DAT_0000_1ace;
    }
  }
  F_F2A08_dma_setup(0,0x1a32,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F47B1_cdb_CC_read_system f2b8:1c31 */
void __cdecl16far F_F47B1_cdb_CC_read_system(undefined2 param_1,undefined2 param_2,byte param_3)
{
  undefined2 uVar1;
  if (param_1._1_1_ == '\x02') {
    DAT_0000_1e36 = 0;
    DAT_0000_1e37 = 2;
    uVar1 = F_F7DA6();
    DAT_0000_1e38 = (undefined1)((uint)uVar1 >> 8);
    uVar1 = F_F7DA6();
    DAT_0000_1e39 = (undefined1)uVar1;
  }
  else if (param_1._1_1_ == -0x80) {
    DAT_0000_1e36 = 2;
    DAT_0000_1e37 = 0x38;
    DAT_0000_1e38 = 0;
    DAT_0000_1e39 = 0x8e;
  }
  F_F2A08_dma_setup(0,0x1a36,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F4839_cdb_CE_read_options f2b8:1cb9 */
void __cdecl16far F_F4839_cdb_CE_read_options(uint param_1,undefined2 param_2,byte param_3)
{
  if (param_1 >> 8 < 0xc) {
                        switch((undefined4)*(undefined2 *)((param_1 >> 8) * 2 + 0x1cd6)) {
    case 0xf486e:
      DAT_0000_1e3a = DAT_0000_1a0c;
      DAT_0000_1e3b = DAT_0000_1a0d;
      DAT_0000_1e3c = DAT_0000_1a0e._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a0e;
      break;
    case 0xf4886:
      DAT_0000_1e3a = DAT_0000_1a10;
      DAT_0000_1e3b = DAT_0000_1a11;
      DAT_0000_1e3c = DAT_0000_1a12._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a12;
      break;
    case 0xf489e:
      DAT_0000_1e3a = DAT_0000_1a14;
      DAT_0000_1e3b = DAT_0000_1a15;
      DAT_0000_1e3c = DAT_0000_1a16._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a16;
      break;
    case 0xf48b6:
      DAT_0000_1e3a = DAT_0000_1a18;
      DAT_0000_1e3b = DAT_0000_1a19;
      DAT_0000_1e3c = DAT_0000_1a1a._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a1a;
      break;
    case 0xf48ce:
      DAT_0000_1e3a = DAT_0000_1a1c;
      DAT_0000_1e3b = DAT_0000_1a1d;
      DAT_0000_1e3c = DAT_0000_1a1e._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a1e;
      break;
    case 0xf48e5:
      DAT_0000_1e3a = DAT_0000_1a20;
      DAT_0000_1e3b = DAT_0000_1a21;
      DAT_0000_1e3c = DAT_0000_1a22._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a22;
      break;
    case 0xf48fc:
      DAT_0000_1e3a = DAT_0000_1a28;
      DAT_0000_1e3b = DAT_0000_1a29;
      DAT_0000_1e3c = DAT_0000_1a2a._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a2a;
      break;
    case 0xf4913:
      DAT_0000_1e3a = DAT_0000_1a2c;
      DAT_0000_1e3b = DAT_0000_1a2d;
      DAT_0000_1e3c = DAT_0000_1a2e._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a2e;
      break;
    case 0xf492a:
      DAT_0000_1e3a = DAT_0000_1a30;
      DAT_0000_1e3b = DAT_0000_1a31;
      DAT_0000_1e3c = DAT_0000_1a32._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a32;
      break;
    case 0xf4941:
      DAT_0000_1e3a = DAT_0000_1a34;
      DAT_0000_1e3b = DAT_0000_1a35;
      DAT_0000_1e3c = DAT_0000_1a36._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a36;
    }
  }
  F_F2A08_dma_setup(0,0x1a3a,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F498D_cdb_DE_read_version f2b8:1e0d */
void __cdecl16far F_F498D_cdb_DE_read_version(uint param_1,undefined2 param_2,byte param_3)
{
  F_F2A08_dma_setup(0,(param_1 >> 8) * 0x18 + 0x133a,0x40,(uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F49D4_cdb_D4_read_lv_table_head f2b8:1e54 */
void __cdecl16far F_F49D4_cdb_D4_read_lv_table_head(uint param_1,undefined2 param_2,byte param_3)
{
  F_F2A08_dma_setup(0,(uint)((undefined2 *)&DAT_0000_1e3e + (param_1 >> 8) * 0x105),0x40,
                    (uint)param_3);
  F_F2B02_scsi_data_phase(0,(uint)param_3);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F4A1B_cdb_D5_read_lv_table f2b8:1e9b */
void __cdecl16far F_F4A1B_cdb_D5_read_lv_table(uint param_1,undefined2 param_2,byte param_3)
{
  uint local_4;
  if (param_3 == 0) {
    local_4 = 0x100;
  }
  else {
    local_4 = (uint)param_3;
  }
  F_F2A08_dma_setup(0,(param_1 >> 8) * 0x20a + 0x1a48,0x40,local_4 << 1);
  F_F2B02_scsi_data_phase(0,local_4 << 1);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F4A78 f2b8:1ef8 */
undefined2 __cdecl16far F_F4A78(undefined2 param_1)
{
  DAT_0000_18b4 = 1;
  DAT_0000_18b5 = 0;
  _DAT_0000_18b6 = param_1;
  return 1;
}

/* ==== F_F4A97 f2b8:1f17 */
/* BRANCH LOST at F2B8:1F3C (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4A97(undefined2 param_1)
{
  DAT_0000_18b8 = 1;
  DAT_0000_18b9 = 1;
  _DAT_0000_18ba = param_1;
  return 1;
}

/* ==== F_F4AC2 f2b8:1f42 */
undefined2 __cdecl16far F_F4AC2(undefined2 param_1)
{
  DAT_0000_18bc = 1;
  DAT_0000_18bd = 2;
  _DAT_0000_18be = param_1;
  return 1;
}

/* ==== F_F4AE1 f2b8:1f61 */
undefined2 __cdecl16far F_F4AE1(undefined2 param_1)
{
  DAT_0000_18c0 = 1;
  DAT_0000_18c1 = 3;
  _DAT_0000_18c2 = param_1;
  return 1;
}

/* ==== F_F4B00_set_FB_evac_request f2b8:1f80 */
undefined2 __cdecl16far F_F4B00_set_FB_evac_request(void)
{
  DAT_0000_1ab0 = 1;
  DAT_0000_1ab1 = 0xfb;
  DAT_0000_1ab2 = 0;
  return 1;
}

/* ==== F_F4B1F f2b8:1f9f */
undefined2 __cdecl16far F_F4B1F(undefined2 param_1)
{
  DAT_0000_18c4 = 1;
  DAT_0000_18c5 = 4;
  DAT_0000_18c6 = param_1;
  return 1;
}

/* ==== F_F4B3E f2b8:1fbe */
undefined2 __cdecl16far F_F4B3E(undefined2 param_1)
{
  DAT_0000_18c8 = 1;
  DAT_0000_18c9 = 5;
  DAT_0000_18ca = param_1;
  return 1;
}

/* ==== F_F4B5D f2b8:1fdd */
undefined2 __cdecl16far F_F4B5D(undefined2 param_1)
{
  DAT_0000_18cc = 1;
  DAT_0000_18cd = 6;
  DAT_0000_18ce = param_1;
  return 1;
}

/* ==== F_F4B7C f2b8:1ffc */
undefined2 __cdecl16far F_F4B7C(undefined2 param_1)
{
  DAT_0000_18d0 = 1;
  DAT_0000_18d1 = 7;
  DAT_0000_18d2 = param_1;
  return 1;
}

/* ==== F_F4B9B f2b8:201b */
void __cdecl16far F_F4B9B(undefined2 param_1)
{
  DAT_0000_18d2 = param_1;
  return;
}

/* ==== F_F4BAD f2b8:202d */
undefined2 __cdecl16far F_F4BAD(void)
{
  return DAT_0000_18d2;
}

/* ==== F_F4BBC f2b8:203c */
undefined2 __cdecl16far F_F4BBC(undefined2 param_1)
{
  DAT_0000_18d4 = 1;
  DAT_0000_18d5 = 8;
  DAT_0000_18d6 = param_1;
  return 1;
}

/* ==== F_F4BDB f2b8:205b */
undefined2 __cdecl16far F_F4BDB(undefined2 param_1)
{
  DAT_0000_18d8 = 1;
  DAT_0000_18d9 = 9;
  DAT_0000_18da = param_1;
  return 1;
}

/* ==== F_F4BFA f2b8:207a */
undefined2 __cdecl16far F_F4BFA(undefined2 param_1)
{
  DAT_0000_18dc = 1;
  DAT_0000_18dd = 10;
  DAT_0000_18de = param_1;
  return 1;
}

/* ==== F_F4C19 f2b8:2099 */
undefined2 __cdecl16far F_F4C19(undefined2 param_1)
{
  DAT_0000_18e0 = 1;
  DAT_0000_18e1 = 0xb;
  _DAT_0000_18e2 = param_1;
  return 1;
}

/* ==== F_F4C38 f2b8:20b8 */
undefined2 __cdecl16far F_F4C38(void)
{
  return _DAT_0000_18e2;
}

/* ==== F_F4C47 f2b8:20c7 */
undefined2 __cdecl16far F_F4C47(void)
{
  DAT_0000_18e4 = 1;
  DAT_0000_18e5 = 0xc;
  DAT_0000_18e6 = 0;
  return 1;
}

/* ==== F_F4C66 f2b8:20e6 */
undefined2 __cdecl16far F_F4C66(undefined2 param_1)
{
  DAT_0000_1ad0 = 1;
  DAT_0000_1ad1 = 0x48;
  DAT_0000_1ad2 = param_1;
  return 1;
}

/* ==== F_F4C85 f2b8:2105 */
undefined2 __cdecl16far F_F4C85(undefined2 param_1)
{
  DAT_0000_1ad4 = 1;
  DAT_0000_1ad5 = 0x49;
  DAT_0000_1ad6 = param_1;
  return 1;
}

/* ==== F_F4CA4 f2b8:2124 */
undefined2 __cdecl16far F_F4CA4(undefined2 param_1)
{
  DAT_0000_1ad8 = 1;
  DAT_0000_1ad9 = 0x4a;
  DAT_0000_1ada = param_1;
  return 1;
}

/* ==== F_F4CC3 f2b8:2143 */
undefined2 __cdecl16far F_F4CC3(void)
{
  DAT_0000_1adc = 1;
  DAT_0000_1add = 0x4b;
  DAT_0000_1ade = 1;
  return 1;
}

/* ==== F_F4CE2 f2b8:2162 */
undefined2 __cdecl16far F_F4CE2(void)
{
  DAT_0000_1adc = 1;
  DAT_0000_1add = 0x4b;
  DAT_0000_1ade = 0;
  return 1;
}

/* ==== F_F4D01 f2b8:2181 */
/* BRANCH LOST at F2B8:21A6 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4D01(undefined2 param_1)
{
  DAT_0000_18e8 = 1;
  DAT_0000_18e9 = 0xf;
  _DAT_0000_18ea = param_1;
  return 1;
}

/* ==== F_F4D2C f2b8:21ac */
undefined2 __cdecl16far F_F4D2C(undefined2 param_1)
{
  DAT_0000_1a9c = 1;
  DAT_0000_1a9d = 0xf6;
  DAT_0000_1a9e = param_1;
  return 1;
}

/* ==== F_F4D4B f2b8:21cb */
undefined2 __cdecl16far F_F4D4B(undefined2 param_1)
{
  DAT_0000_1aa0 = 1;
  DAT_0000_1aa1 = 0xf7;
  DAT_0000_1aa2 = param_1;
  return 1;
}

/* ==== F_F4D6A f2b8:21ea */
undefined2 __cdecl16far F_F4D6A(undefined2 param_1)
{
  DAT_0000_1aa4 = 1;
  DAT_0000_1aa5 = 0xf8;
  DAT_0000_1aa6 = param_1;
  return 1;
}

/* ==== F_F4D89 f2b8:2209 */
undefined2 __cdecl16far F_F4D89(undefined2 param_1)
{
  DAT_0000_1aa8 = 1;
  DAT_0000_1aa9 = 0xf9;
  DAT_0000_1aaa = param_1;
  return 1;
}

/* ==== F_F4DA8 f2b8:2228 */
undefined2 __cdecl16far F_F4DA8(undefined2 param_1)
{
  DAT_0000_1aac = 1;
  DAT_0000_1aad = 0xfa;
  DAT_0000_1aae = param_1;
  return 1;
}

/* ==== F_F4DC7 f2b8:2247 */
undefined2 __cdecl16far F_F4DC7(undefined2 param_1)
{
  DAT_0000_18ec = 1;
  DAT_0000_18ed = 0x10;
  _DAT_0000_18ee = param_1;
  return 1;
}

/* ==== F_F4DE6 f2b8:2266 */
undefined2 __cdecl16far F_F4DE6(undefined2 param_1)
{
  DAT_0000_18f0 = 1;
  DAT_0000_18f1 = 0x11;
  _DAT_0000_18f2 = param_1;
  return 1;
}

/* ==== F_F4E05 f2b8:2285 */
/* BRANCH LOST at F2B8:22AA (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4E05(undefined2 param_1)
{
  DAT_0000_18f4 = 1;
  DAT_0000_18f5 = 0x12;
  DAT_0000_18f6 = param_1;
  return 1;
}

/* ==== F_F4E30 f2b8:22b0 */
undefined2 __cdecl16far F_F4E30(undefined2 param_1)
{
  DAT_0000_1ae4 = 1;
  DAT_0000_1ae5 = 0x1a;
  DAT_0000_1ae6 = param_1;
  return 1;
}

/* ==== F_F4E4F f2b8:22cf */
/* BRANCH LOST at F2B8:22F4 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4E4F(undefined2 param_1)
{
  DAT_0000_18f8 = 1;
  DAT_0000_18f9 = 0x13;
  DAT_0000_18fa = param_1;
  return 1;
}

/* ==== F_F4E7A f2b8:22fa */
/* BRANCH LOST at F2B8:231F (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4E7A(undefined2 param_1)
{
  DAT_0000_18fc = 1;
  DAT_0000_18fd = 0x14;
  DAT_0000_18fe = param_1;
  return 1;
}

/* ==== F_F4EA5 f2b8:2325 */
undefined2 __cdecl16far F_F4EA5(undefined2 param_1)
{
  DAT_0000_1a6c = 1;
  DAT_0000_1a6d = 0x16;
  DAT_0000_1a6e = param_1;
  return 1;
}

/* ==== F_F4EC4 f2b8:2344 */
/* BRANCH LOST at F2B8:2369 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4EC4(undefined2 param_1)
{
  DAT_0000_1900 = 1;
  DAT_0000_1901 = 0x15;
  DAT_0000_1902 = param_1;
  return 1;
}

/* ==== F_F4EEF f2b8:236f */
/* BRANCH LOST at F2B8:2394 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4EEF(undefined2 param_1)
{
  DAT_0000_1904 = 1;
  DAT_0000_1905 = 0x20;
  DAT_0000_1906 = param_1;
  return 1;
}

/* ==== F_F4F1A f2b8:239a */
/* BRANCH LOST at F2B8:23BF (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4F1A(undefined2 param_1)
{
  DAT_0000_1908 = 1;
  DAT_0000_1909 = 0x21;
  DAT_0000_190a = param_1;
  return 1;
}

/* ==== F_F4F45 f2b8:23c5 */
/* BRANCH LOST at F2B8:23EA (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4F45(undefined2 param_1)
{
  DAT_0000_190c = 1;
  DAT_0000_190d = 0x22;
  DAT_0000_190e = param_1;
  return 1;
}

/* ==== F_F4F70 f2b8:23f0 */
/* BRANCH LOST at F2B8:2415 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4F70(undefined2 param_1)
{
  DAT_0000_1910 = 1;
  DAT_0000_1911 = 0x23;
  DAT_0000_1912 = param_1;
  return 1;
}

/* ==== F_F4F9B f2b8:241b */
undefined2 __cdecl16far F_F4F9B(undefined2 param_1)
{
  DAT_0000_1914 = 1;
  DAT_0000_1915 = 0x24;
  DAT_0000_1916 = param_1;
  return 1;
}

/* ==== F_F4FBA f2b8:243a */
undefined2 __cdecl16far F_F4FBA(undefined2 param_1)
{
  DAT_0000_1918 = 1;
  DAT_0000_1919 = 0x30;
  DAT_0000_191a = param_1;
  return 1;
}

/* ==== F_F4FD9 f2b8:2459 */
undefined2 __cdecl16far F_F4FD9(undefined2 param_1)
{
  DAT_0000_191c = 1;
  DAT_0000_191d = 0x32;
  DAT_0000_191e = param_1;
  return 1;
}

/* ==== F_F4FF8 f2b8:2478 */
undefined2 __cdecl16far F_F4FF8(undefined2 param_1)
{
  DAT_0000_1920 = 1;
  DAT_0000_1921 = 0x33;
  DAT_0000_1922 = param_1;
  return 1;
}

/* ==== F_F5017 f2b8:2497 */
undefined2 __cdecl16far F_F5017(undefined2 param_1)
{
  DAT_0000_1924 = 1;
  DAT_0000_1925 = 0x34;
  _DAT_0000_1926 = param_1;
  return 1;
}

/* ==== F_F5036 f2b8:24b6 */
/* BRANCH LOST at F2B8:24DB (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5036(undefined2 param_1)
{
  DAT_0000_1928 = 1;
  DAT_0000_1929 = 0x35;
  _DAT_0000_192a = param_1;
  return 1;
}

/* ==== F_F5061 f2b8:24e1 */
/* BRANCH LOST at F2B8:2506 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5061(undefined2 param_1)
{
  DAT_0000_192c = 1;
  DAT_0000_192d = 0x36;
  _DAT_0000_192e = param_1;
  return 1;
}

/* ==== F_F508C f2b8:250c */
/* BRANCH LOST at F2B8:2531 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F508C(undefined2 param_1)
{
  DAT_0000_1930 = 1;
  DAT_0000_1931 = 0x37;
  _DAT_0000_1932 = param_1;
  return 1;
}

/* ==== F_F50B7 f2b8:2537 */
undefined2 __cdecl16far F_F50B7(undefined2 param_1)
{
  DAT_0000_1934 = 1;
  DAT_0000_1935 = 0x38;
  _DAT_0000_1936 = param_1;
  return 1;
}

/* ==== F_F50D6 f2b8:2556 */
undefined2 __cdecl16far F_F50D6(undefined2 param_1)
{
  DAT_0000_1938 = 1;
  DAT_0000_1939 = 0x40;
  _DAT_0000_193a = param_1;
  return 1;
}

/* ==== F_F50F5 f2b8:2575 */
undefined2 __cdecl16far F_F50F5(undefined2 param_1)
{
  DAT_0000_193c = 1;
  DAT_0000_193d = 0x41;
  _DAT_0000_193e = param_1;
  return 1;
}

/* ==== F_F5114 f2b8:2594 */
undefined2 __cdecl16far F_F5114(undefined2 param_1)
{
  DAT_0000_1940 = 1;
  DAT_0000_1941 = 0x50;
  _DAT_0000_1942 = param_1;
  return 1;
}

/* ==== F_F5133 f2b8:25b3 */
undefined2 __cdecl16far F_F5133(undefined2 param_1)
{
  DAT_0000_1944 = 1;
  DAT_0000_1945 = 0x51;
  _DAT_0000_1946 = param_1;
  return 1;
}

/* ==== F_F5152 f2b8:25d2 */
/* BRANCH LOST at F2B8:25F7 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5152(undefined2 param_1)
{
  DAT_0000_1948 = 1;
  DAT_0000_1949 = 0x52;
  _DAT_0000_194a = param_1;
  return 1;
}

/* ==== F_F517D f2b8:25fd */
/* BRANCH LOST at F2B8:2622 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F517D(undefined2 param_1)
{
  DAT_0000_194c = 1;
  DAT_0000_194d = 0x53;
  _DAT_0000_194e = param_1;
  return 1;
}

/* ==== F_F51A8 f2b8:2628 */
undefined2 __cdecl16far F_F51A8(undefined2 param_1)
{
  DAT_0000_1ae8 = 1;
  DAT_0000_1ae9 = 0x5e;
  DAT_0000_1aea = param_1;
  return 1;
}

/* ==== F_F51C7 f2b8:2647 */
/* BRANCH LOST at F2B8:266C (other way: sub ax, ax) */
undefined2 __cdecl16far F_F51C7(undefined2 param_1)
{
  DAT_0000_1950 = 1;
  DAT_0000_1951 = 0x60;
  _DAT_0000_1952 = param_1;
  return 1;
}

/* ==== F_F51F2 f2b8:2672 */
/* BRANCH LOST at F2B8:2697 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F51F2(undefined2 param_1)
{
  DAT_0000_1954 = 1;
  DAT_0000_1955 = 0x61;
  _DAT_0000_1956 = param_1;
  return 1;
}

/* ==== F_F521D f2b8:269d */
/* BRANCH LOST at F2B8:26C2 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F521D(undefined2 param_1)
{
  DAT_0000_1958 = 1;
  DAT_0000_1959 = 0x62;
  DAT_0000_195a = param_1;
  return 1;
}

/* ==== F_F5248 f2b8:26c8 */
/* BRANCH LOST at F2B8:26ED (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5248(undefined2 param_1)
{
  DAT_0000_195c = 1;
  DAT_0000_195d = 99;
  DAT_0000_195e = param_1;
  return 1;
}

/* ==== F_F5273 f2b8:26f3 */
/* BRANCH LOST at F2B8:2718 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5273(undefined2 param_1)
{
  DAT_0000_1960 = 1;
  DAT_0000_1961 = 100;
  DAT_0000_1962 = param_1;
  return 1;
}

/* ==== F_F529E f2b8:271e */
undefined2 __cdecl16far F_F529E(undefined2 param_1)
{
  DAT_0000_1964 = 1;
  DAT_0000_1965 = 0x65;
  DAT_0000_1966 = param_1;
  return 1;
}

/* ==== F_F52BD f2b8:273d */
/* BRANCH LOST at F2B8:2762 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F52BD(undefined2 param_1)
{
  DAT_0000_1968 = 1;
  DAT_0000_1969 = 0x70;
  DAT_0000_196a = param_1;
  return 1;
}

/* ==== F_F52E8 f2b8:2768 */
/* BRANCH LOST at F2B8:278D (other way: sub ax, ax) */
undefined2 __cdecl16far F_F52E8(undefined2 param_1)
{
  DAT_0000_196c = 1;
  DAT_0000_196d = 0x71;
  DAT_0000_196e = param_1;
  return 1;
}

/* ==== F_F5313 f2b8:2793 */
undefined2 __cdecl16far F_F5313(undefined2 param_1)
{
  DAT_0000_1970 = 1;
  DAT_0000_1971 = 0x80;
  DAT_0000_1972 = param_1;
  return 1;
}

/* ==== F_F5332 f2b8:27b2 */
undefined2 __cdecl16far F_F5332(undefined2 param_1)
{
  DAT_0000_1974 = 1;
  DAT_0000_1975 = 0x81;
  DAT_0000_1976 = param_1;
  return 1;
}

/* ==== F_F5351 f2b8:27d1 */
undefined2 __cdecl16far F_F5351(undefined2 param_1)
{
  DAT_0000_1978 = 1;
  DAT_0000_1979 = 0x82;
  DAT_0000_197a = param_1;
  return 1;
}

/* ==== F_F5370 f2b8:27f0 */
/* BRANCH LOST at F2B8:2815 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5370(undefined2 param_1)
{
  DAT_0000_197c = 1;
  DAT_0000_197d = 0x83;
  DAT_0000_197e = param_1;
  return 1;
}

/* ==== F_F539B f2b8:281b */
/* BRANCH LOST at F2B8:2840 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F539B(undefined2 param_1)
{
  DAT_0000_1980 = 1;
  DAT_0000_1981 = 0x84;
  DAT_0000_1982 = param_1;
  return 1;
}

/* ==== F_F53C6 f2b8:2846 */
/* BRANCH LOST at F2B8:286B (other way: sub ax, ax) */
undefined2 __cdecl16far F_F53C6(undefined2 param_1)
{
  DAT_0000_1984 = 1;
  DAT_0000_1985 = 0x85;
  DAT_0000_1986 = param_1;
  return 1;
}

/* ==== F_F53F1 f2b8:2871 */
undefined2 __cdecl16far F_F53F1(undefined2 param_1)
{
  DAT_0000_1988 = 1;
  DAT_0000_1989 = 0x86;
  DAT_0000_198a = param_1;
  return 1;
}

/* ==== F_F5410 f2b8:2890 */
/* BRANCH LOST at F2B8:28B5 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5410(undefined2 param_1)
{
  DAT_0000_198c = 1;
  DAT_0000_198d = 0x87;
  _DAT_0000_198e = param_1;
  return 1;
}

/* ==== F_F543B f2b8:28bb */
undefined2 __cdecl16far F_F543B(undefined2 param_1)
{
  DAT_0000_1990 = 1;
  DAT_0000_1991 = 0x90;
  _DAT_0000_1992 = param_1;
  return 1;
}

/* ==== F_F545A f2b8:28da */
undefined2 __cdecl16far F_F545A(undefined2 param_1)
{
  DAT_0000_1994 = 1;
  DAT_0000_1995 = 0x91;
  _DAT_0000_1996 = param_1;
  return 1;
}

/* ==== F_F5479 f2b8:28f9 */
undefined2 __cdecl16far F_F5479(undefined2 param_1)
{
  DAT_0000_1998 = 1;
  DAT_0000_1999 = 0x92;
  _DAT_0000_199a = param_1;
  return 1;
}

/* ==== F_F5498 f2b8:2918 */
undefined2 __cdecl16far F_F5498(undefined2 param_1)
{
  DAT_0000_19e4 = 1;
  DAT_0000_19e5 = 0x93;
  _DAT_0000_19e6 = param_1;
  return 1;
}

/* ==== F_F54B7 f2b8:2937 */
undefined2 __cdecl16far F_F54B7(undefined2 param_1)
{
  DAT_0000_19fc = 1;
  DAT_0000_19fd = 0x94;
  _DAT_0000_19fe = param_1;
  return 1;
}

/* ==== F_F54D6 f2b8:2956 */
undefined2 __cdecl16far F_F54D6(undefined2 param_1)
{
  DAT_0000_1a68 = 1;
  DAT_0000_1a69 = 0x95;
  DAT_0000_1a6a = param_1;
  return 1;
}

/* ==== F_F54F5 f2b8:2975 */
undefined2 __cdecl16far F_F54F5(undefined2 param_1)
{
  DAT_0000_199c = 1;
  DAT_0000_199d = 0xa0;
  DAT_0000_199e = param_1;
  return 1;
}

/* ==== F_F5514 f2b8:2994 */
undefined2 __cdecl16far F_F5514(undefined2 param_1)
{
  DAT_0000_19a0 = 1;
  DAT_0000_19a1 = 0xa2;
  DAT_0000_19a2 = param_1;
  return 1;
}

/* ==== F_F5533 f2b8:29b3 */
undefined2 __cdecl16far F_F5533(undefined2 param_1)
{
  DAT_0000_19a4 = 1;
  DAT_0000_19a5 = 0xa3;
  DAT_0000_19a6 = param_1;
  return 1;
}

/* ==== F_F5552 f2b8:29d2 */
undefined2 __cdecl16far F_F5552(undefined2 param_1)
{
  DAT_0000_1a90 = 1;
  DAT_0000_1a91 = 0xac;
  DAT_0000_1a92 = param_1;
  return 1;
}

/* ==== F_F5571 f2b8:29f1 */
undefined2 __cdecl16far F_F5571(undefined2 param_1)
{
  DAT_0000_1a94 = 1;
  DAT_0000_1a95 = 0xae;
  DAT_0000_1a96 = param_1;
  return 1;
}

/* ==== F_F5590 f2b8:2a10 */
undefined2 __cdecl16far F_F5590(undefined2 param_1)
{
  DAT_0000_1a98 = 1;
  DAT_0000_1a99 = 0xaf;
  DAT_0000_1a9a = param_1;
  return 1;
}

/* ==== F_F55AF f2b8:2a2f */
undefined2 __cdecl16far F_F55AF(undefined2 param_1)
{
  DAT_0000_19a8 = 1;
  DAT_0000_19a9 = 0xa4;
  DAT_0000_19aa = param_1;
  return 1;
}

/* ==== F_F55CE f2b8:2a4e */
undefined2 __cdecl16far F_F55CE(undefined2 param_1)
{
  DAT_0000_19ac = 1;
  DAT_0000_19ad = 0xa6;
  DAT_0000_19ae = param_1;
  return 1;
}

/* ==== F_F55ED f2b8:2a6d */
undefined2 __cdecl16far F_F55ED(undefined2 param_1)
{
  DAT_0000_19b0 = 1;
  DAT_0000_19b1 = 0xa7;
  DAT_0000_19b2 = param_1;
  return 1;
}

/* ==== F_F560C f2b8:2a8c */
undefined2 __cdecl16far F_F560C(undefined2 param_1)
{
  DAT_0000_19b4 = 1;
  DAT_0000_19b5 = 0xa8;
  DAT_0000_19b6 = param_1;
  return 1;
}

/* ==== F_F562B f2b8:2aab */
undefined2 __cdecl16far F_F562B(undefined2 param_1)
{
  DAT_0000_19b8 = 1;
  DAT_0000_19b9 = 0xaa;
  DAT_0000_19ba = param_1;
  return 1;
}

/* ==== F_F564A f2b8:2aca */
undefined2 __cdecl16far F_F564A(undefined2 param_1)
{
  DAT_0000_19bc = 1;
  DAT_0000_19bd = 0xab;
  DAT_0000_19be = param_1;
  return 1;
}

/* ==== F_F5669 f2b8:2ae9 */
undefined2 __cdecl16far F_F5669(undefined2 param_1)
{
  DAT_0000_19c0 = 1;
  DAT_0000_19c1 = 0xb0;
  DAT_0000_19c2 = param_1;
  return 1;
}

/* ==== F_F5688 f2b8:2b08 */
undefined2 __cdecl16far F_F5688(undefined2 param_1)
{
  DAT_0000_19c4 = 1;
  DAT_0000_19c5 = 0xb1;
  DAT_0000_19c6 = param_1;
  return 1;
}

/* ==== F_F56A7 f2b8:2b27 */
undefined2 __cdecl16far F_F56A7(undefined2 param_1)
{
  DAT_0000_19c8 = 1;
  DAT_0000_19c9 = 0xb2;
  DAT_0000_19ca = param_1;
  return 1;
}

/* ==== F_F56C6 f2b8:2b46 */
undefined2 __cdecl16far F_F56C6(undefined2 param_1)
{
  DAT_0000_19cc = 1;
  DAT_0000_19cd = 0xb3;
  DAT_0000_19ce = param_1;
  return 1;
}

/* ==== F_F56E5 f2b8:2b65 */
undefined2 __cdecl16far F_F56E5(undefined2 param_1)
{
  DAT_0000_19d0 = 1;
  DAT_0000_19d1 = 0xb4;
  DAT_0000_19d2 = param_1;
  return 1;
}

/* ==== F_F5704 f2b8:2b84 */
undefined2 __cdecl16far F_F5704(undefined2 param_1)
{
  DAT_0000_19d4 = 1;
  DAT_0000_19d5 = 0xb5;
  DAT_0000_19d6 = param_1;
  return 1;
}

/* ==== F_F5723 f2b8:2ba3 */
undefined2 __cdecl16far F_F5723(undefined2 param_1)
{
  DAT_0000_19d8 = 1;
  DAT_0000_19d9 = 0xb6;
  DAT_0000_19da = param_1;
  return 1;
}

/* ==== F_F5742 f2b8:2bc2 */
undefined2 __cdecl16far F_F5742(undefined2 param_1)
{
  DAT_0000_19dc = 1;
  DAT_0000_19dd = 0xb7;
  DAT_0000_19de = param_1;
  return 1;
}

/* ==== F_F5761 f2b8:2be1 */
undefined2 __cdecl16far F_F5761(undefined2 param_1)
{
  DAT_0000_19e0 = 1;
  DAT_0000_19e1 = 0xb8;
  DAT_0000_19e2 = param_1;
  return 1;
}

/* ==== F_F5780 f2b8:2c00 */
undefined2 __cdecl16far F_F5780(undefined2 param_1)
{
  DAT_0000_1a64 = 1;
  DAT_0000_1a65 = 0xbd;
  DAT_0000_1a66 = param_1;
  return 1;
}

/* ==== F_F579F f2b8:2c1f */
undefined2 __cdecl16far F_F579F(undefined2 param_1)
{
  DAT_0000_19e8 = 1;
  DAT_0000_19e9 = 0xb9;
  DAT_0000_19ea = param_1;
  return 1;
}

/* ==== F_F57BE f2b8:2c3e */
undefined2 __cdecl16far F_F57BE(undefined2 param_1)
{
  DAT_0000_19ec = 1;
  DAT_0000_19ed = 0xba;
  DAT_0000_19ee = param_1;
  return 1;
}

/* ==== F_F57DD f2b8:2c5d */
undefined2 __cdecl16far F_F57DD(undefined2 param_1)
{
  DAT_0000_1a04 = 1;
  DAT_0000_1a05 = 0xbb;
  DAT_0000_1a06 = param_1;
  return 1;
}

/* ==== F_F57FC f2b8:2c7c */
undefined2 __cdecl16far F_F57FC(undefined2 param_1)
{
  DAT_0000_1a08 = 1;
  DAT_0000_1a09 = 0xbc;
  DAT_0000_1a0a = param_1;
  return 1;
}

/* ==== F_F581B f2b8:2c9b */
undefined2 __cdecl16far F_F581B(undefined2 param_1)
{
  DAT_0000_19f0 = 1;
  DAT_0000_19f1 = 0xc0;
  DAT_0000_19f2 = param_1;
  return 1;
}

/* ==== F_F583A f2b8:2cba */
/* BRANCH LOST at F2B8:2CDF (other way: sub ax, ax) */
undefined2 __cdecl16far F_F583A(undefined2 param_1)
{
  DAT_0000_19f4 = 1;
  DAT_0000_19f5 = 0xc1;
  DAT_0000_19f6 = param_1;
  return 1;
}

/* ==== F_F5865 f2b8:2ce5 */
void __cdecl16far F_F5865(void)
{
  DAT_0000_19f8 = 1;
  DAT_0000_19f9 = 0xd0;
  DAT_0000_19fa = 1;
  return;
}

/* ==== F_F5881 f2b8:2d01 */
void __cdecl16far F_F5881(undefined2 param_1)
{
  DAT_0000_1a00 = 1;
  DAT_0000_1a01 = 0xd1;
  DAT_0000_1a02 = param_1;
  return;
}

/* ==== F_F589D f2b8:2d1d */
void __cdecl16far F_F589D(undefined2 param_1)
{
  DAT_0000_1a28 = 1;
  DAT_0000_1a29 = 0xf3;
  DAT_0000_1a2a = param_1;
  return;
}

/* ==== F_F58B9 f2b8:2d39 */
void __cdecl16far F_F58B9(undefined2 param_1)
{
  DAT_0000_1a2c = 1;
  DAT_0000_1a2d = 0xf2;
  DAT_0000_1a2e = param_1;
  return;
}

/* ==== F_F58D5 f2b8:2d55 */
void __cdecl16far F_F58D5(undefined2 param_1)
{
  DAT_0000_1a30 = 1;
  DAT_0000_1a31 = 0xf4;
  DAT_0000_1a32 = param_1;
  return;
}

/* ==== F_F58F1 f2b8:2d71 */
void __cdecl16far F_F58F1(undefined2 param_1)
{
  DAT_0000_1a0c = 1;
  DAT_0000_1a0d = 0xf0;
  DAT_0000_1a0e = param_1;
  return;
}

/* ==== F_F590D f2b8:2d8d */
void __cdecl16far F_F590D(undefined2 param_1)
{
  DAT_0000_1a10 = 1;
  DAT_0000_1a11 = 0xf1;
  DAT_0000_1a12 = param_1;
  return;
}

/* ==== F_F5929 f2b8:2da9 */
void __cdecl16far F_F5929(undefined2 param_1)
{
  DAT_0000_1a14 = 1;
  DAT_0000_1a15 = 0xc2;
  DAT_0000_1a16 = param_1;
  return;
}

/* ==== F_F5945 f2b8:2dc5 */
void __cdecl16far F_F5945(undefined2 param_1)
{
  DAT_0000_1a18 = 1;
  DAT_0000_1a19 = 0xc3;
  DAT_0000_1a1a = param_1;
  return;
}

/* ==== F_F5961 f2b8:2de1 */
void __cdecl16far F_F5961(undefined2 param_1)
{
  DAT_0000_1a1c = 1;
  DAT_0000_1a1d = 0xc4;
  DAT_0000_1a1e = param_1;
  return;
}

/* ==== F_F597D f2b8:2dfd */
void __cdecl16far F_F597D(undefined2 param_1)
{
  DAT_0000_1a20 = 1;
  DAT_0000_1a21 = 0xc5;
  DAT_0000_1a22 = param_1;
  return;
}

/* ==== F_F5999 f2b8:2e19 */
void __cdecl16far F_F5999(void)
{
  DAT_0000_1a24 = 1;
  DAT_0000_1a25 = 0xc6;
  DAT_0000_1a26 = 1;
  return;
}

/* ==== F_F59B5 f2b8:2e35 */
void __cdecl16far F_F59B5(undefined2 param_1)
{
  DAT_0000_1a38 = 1;
  DAT_0000_1a39 = 0xd4;
  DAT_0000_1a3a = param_1;
  return;
}

/* ==== F_F59D1 f2b8:2e51 */
void __cdecl16far F_F59D1(undefined2 param_1)
{
  DAT_0000_1a3c = 1;
  DAT_0000_1a3d = 0xd5;
  DAT_0000_1a3e = param_1;
  return;
}

/* ==== F_F59ED f2b8:2e6d */
void __cdecl16far F_F59ED(undefined2 param_1)
{
  DAT_0000_1a40 = 1;
  DAT_0000_1a41 = 0xd6;
  DAT_0000_1a42 = param_1;
  return;
}

/* ==== F_F5A09 f2b8:2e89 */
void __cdecl16far F_F5A09(undefined2 param_1)
{
  DAT_0000_1a44 = 1;
  DAT_0000_1a45 = 0xd7;
  DAT_0000_1a46 = param_1;
  return;
}

/* ==== F_F5A25 f2b8:2ea5 */
void __cdecl16far F_F5A25(undefined2 param_1)
{
  DAT_0000_1a48 = 1;
  DAT_0000_1a49 = 0xd8;
  DAT_0000_1a4a = param_1;
  return;
}

/* ==== F_F5A41 f2b8:2ec1 */
void __cdecl16far F_F5A41(undefined2 param_1)
{
  DAT_0000_1a34 = 1;
  DAT_0000_1a35 = 0xd3;
  DAT_0000_1a36 = param_1;
  return;
}

/* ==== F_F5A5D f2b8:2edd */
void __cdecl16far F_F5A5D(undefined2 param_1)
{
  DAT_0000_1a4c = 1;
  DAT_0000_1a4d = 0xd2;
  DAT_0000_1a4e = param_1;
  return;
}

/* ==== F_F5A79 f2b8:2ef9 */
void __cdecl16far F_F5A79(undefined2 param_1)
{
  DAT_0000_1a5c = 1;
  DAT_0000_1a5d = 0xda;
  DAT_0000_1a5e = param_1;
  return;
}

/* ==== F_F5A95 f2b8:2f15 */
void __cdecl16far F_F5A95(undefined2 param_1)
{
  DAT_0000_1a60 = 1;
  DAT_0000_1a61 = 0xdb;
  DAT_0000_1a62 = param_1;
  return;
}

/* ==== F_F5AB1 f2b8:2f31 */
void __cdecl16far F_F5AB1(undefined2 param_1)
{
  DAT_0000_1a54 = 1;
  DAT_0000_1a55 = 0xdc;
  DAT_0000_1a56 = param_1;
  return;
}

/* ==== F_F5ACD f2b8:2f4d */
void __cdecl16far F_F5ACD(undefined2 param_1)
{
  DAT_0000_1a58 = 1;
  DAT_0000_1a59 = 0xdd;
  DAT_0000_1a5a = param_1;
  return;
}

/* ==== F_F5AE9 f2b8:2f69 */
void __cdecl16far F_F5AE9(undefined2 param_1)
{
  DAT_0000_1a70 = 1;
  DAT_0000_1a71 = 0x19;
  _DAT_0000_1a72 = param_1;
  return;
}

/* ==== F_F5B05 f2b8:2f85 */
void __cdecl16far F_F5B05(void)
{
  F_F897A_bus_send_2(_DAT_0000_1a72 != 0);
  return;
}

/* ==== F_F5B28 f2b8:2fa8 */
void __cdecl16far F_F5B28(undefined2 param_1)
{
  DAT_0000_1a74 = 1;
  DAT_0000_1a75 = 0xe9;
  _DAT_0000_1a76 = param_1;
  return;
}

/* ==== F_F5B44 f2b8:2fc4 */
void __cdecl16far F_F5B44(undefined2 param_1)
{
  DAT_0000_1a78 = 1;
  DAT_0000_1a79 = 0xea;
  DAT_0000_1a7a = param_1;
  return;
}

/* ==== F_F5B60 f2b8:2fe0 */
void __cdecl16far F_F5B60(undefined2 param_1)
{
  DAT_0000_1a7c = 1;
  DAT_0000_1a7d = 0xeb;
  DAT_0000_1a7e = param_1;
  return;
}

/* ==== F_F5B7C f2b8:2ffc */
void __cdecl16far F_F5B7C(undefined2 param_1)
{
  DAT_0000_1a80 = 1;
  DAT_0000_1a81 = 0xec;
  DAT_0000_1a82 = param_1;
  return;
}

/* ==== F_F5B98 f2b8:3018 */
void __cdecl16far F_F5B98(undefined2 param_1)
{
  DAT_0000_1a84 = 1;
  DAT_0000_1a85 = 0xed;
  DAT_0000_1a86 = param_1;
  return;
}

/* ==== F_F5BB4 f2b8:3034 */
void __cdecl16far F_F5BB4(undefined2 param_1)
{
  DAT_0000_1a88 = 1;
  DAT_0000_1a89 = 0xee;
  DAT_0000_1a8a = param_1;
  return;
}

/* ==== F_F5BD0 f2b8:3050 */
void __cdecl16far F_F5BD0(undefined2 param_1)
{
  DAT_0000_1a8c = 1;
  DAT_0000_1a8d = 0xef;
  DAT_0000_1a8e = param_1;
  return;
}

/* ==== F_F5BEC f2b8:306c */
void __cdecl16far F_F5BEC(undefined2 param_1)
{
  DAT_0000_1ae0 = 1;
  DAT_0000_1ae1 = 0x25;
  DAT_0000_1ae2 = param_1;
  return;
}

/* ==== F_F5C08 f2b8:3088 */
void __cdecl16far F_F5C08(undefined2 param_1)
{
  DAT_0000_1ab4 = 1;
  DAT_0000_1ab5 = 0xfc;
  DAT_0000_1ab6 = param_1;
  return;
}

/* ==== F_F5C24 f2b8:30a4 */
void __cdecl16far F_F5C24(void)
{
  undefined1 uVar1;
  if (DAT_0000_1ab6 == 0) {
    uVar1 = 0;
  }
  else if (DAT_0000_1ab6 == 1) {
    uVar1 = 1;
  }
  else if (DAT_0000_1ab6 == 2) {
    uVar1 = 2;
  }
  else {
    if (DAT_0000_1ab6 != 3) {
      return;
    }
    uVar1 = 3;
  }
  F_F897A_bus_send_2(uVar1);
  return;
}

/* ==== F_F5C66 f2b8:30e6 */
void __cdecl16far F_F5C66(undefined2 param_1)
{
  DAT_0000_1ab8 = 1;
  DAT_0000_1ab9 = 199;
  _DAT_0000_1aba = param_1;
  return;
}

/* ==== F_F5C82 f2b8:3102 */
void __cdecl16far F_F5C82(undefined2 param_1)
{
  DAT_0000_1abc = 1;
  DAT_0000_1abd = 200;
  _DAT_0000_1abe = param_1;
  return;
}

/* ==== F_F5C9E f2b8:311e */
void __cdecl16far F_F5C9E(undefined2 param_1)
{
  DAT_0000_1ac0 = 1;
  DAT_0000_1ac1 = 0xc9;
  _DAT_0000_1ac2 = param_1;
  return;
}

/* ==== F_F5CBA f2b8:313a */
void __cdecl16far F_F5CBA(undefined2 param_1)
{
  DAT_0000_1ac4 = 1;
  DAT_0000_1ac5 = 0xca;
  _DAT_0000_1ac6 = param_1;
  return;
}

/* ==== F_F5CD6 f2b8:3156 */
void __cdecl16far F_F5CD6(undefined2 param_1)
{
  DAT_0000_1ac8 = 1;
  DAT_0000_1ac9 = 0xcb;
  _DAT_0000_1aca = param_1;
  return;
}

/* ==== F_F5CF2 f2b8:3172 */
void __cdecl16far F_F5CF2(undefined2 param_1)
{
  DAT_0000_1acc = 1;
  DAT_0000_1acd = 0xcc;
  _DAT_0000_1ace = param_1;
  return;
}

/* ==== F_F5D0E_set_lv_table_entry f2b8:318e */
void __cdecl16far F_F5D0E_set_lv_table_entry(byte param_1,undefined1 param_2,undefined1 param_3)
{
  *(undefined1 *)((uint)param_1 * 2 + 0x2266) = param_2;
  *(undefined1 *)((uint)param_1 * 2 + 0x2267) = param_3;
  return;
}

/* ==== F_F5D36_mark_something_new f2b8:31b6 */
void __cdecl16far F_F5D36_mark_something_new(void)
{
  DAT_0000_0486 = 1;
  return;
}

/* ==== F_F5D47_is_something_new f2b8:31c7 */
undefined1 __cdecl16far F_F5D47_is_something_new(void)
{
  return DAT_0000_0486;
}

/* ==== F_F5D58_clear_new_marks f2b8:31d8 */
void __cdecl16far F_F5D58_clear_new_marks(void)
{
  undefined1 *local_a;
  int local_4;
  local_a = &DAT_0000_18b4;
  for (local_4 = 0; local_4 < 0x8e; local_4 = local_4 + 1) {
    *local_a = 0;
    local_a = (undefined1 *)CONCAT22(local_a._2_2_,(undefined1 *)local_a + 4);
  }
  DAT_0000_0486 = 0;
  return;
}

/* ==== F_F5D98_palette_init f5d9:0008 */
uint __cdecl16far F_F5D98_palette_init(void)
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
      F_F2439_delay(10);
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
      out(0x22a,*(undefined1 *)(local_4 + 0xe8));
      uVar2 = F_F2439_delay(10);
    }
  }
  return uVar2;
}

/* ==== F_F5E4D_average_lut_build f5d9:00bd */
void __cdecl16far F_F5E4D_average_lut_build(int param_1)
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
  F_F68C2_port218_bit3_off();
  F_F67D8_select_bank(0x1e);
  do {
    bVar3 = in(0x150);
  } while ((bVar3 & 0x80) == 0);
  iVar6 = 0;
  uVar4 = F_F8C5A_ldiv(param_1,param_1 >> 0xf);
  for (local_4 = 0; (int)local_4 < 0x80; local_4 = local_4 + 1) {
    for (local_6 = 0; local_6 < 0x100; local_6 = local_6 + 1) {
      lVar7 = F_F8C14_lmul(local_4,(int)local_4 >> 0xf);
      lVar8 = F_F8C14_lmul(uVar4,iVar6);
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
  F_F67D8_select_bank(0x1f);
  local_8 = (undefined1 *)0x0;
  for (local_4 = 0x80; (int)local_4 < 0x100; local_4 = local_4 + 1) {
    for (local_6 = 0; local_6 < 0x100; local_6 = local_6 + 1) {
      lVar7 = F_F8C14_lmul(local_4,(int)local_4 >> 0xf);
      lVar8 = F_F8C14_lmul(uVar4,iVar6);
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
  F_F67D8_select_bank(0x80);
  iVar6 = F_F62C0_get_memory_mode();
  F_F6290_set_memory_mode(iVar6);
  return;
}

/* ==== F_F5FE3_lut_identity f5d9:0253 */
void __cdecl16far F_F5FE3_lut_identity(void)
{
  byte bVar1;
  char *local_8;
  uint local_6;
  char local_3;
  F_F68C2_port218_bit3_off();
  F_F67D8_select_bank(0x1e);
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
  F_F67D8_select_bank(0x1f);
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
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F60B9_char_ram_clear f5d9:0329 */
void __cdecl16far F_F60B9_char_ram_clear(void)
{
  undefined1 *local_4;
  F_F67D8_select_bank(0x9d);
  for (local_4 = (undefined1 *)0x0; local_4 < (undefined1 *)0x8000; local_4 = local_4 + 1) {
    *local_4 = 0x20;
  }
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F610C_lut_wide f5d9:037c */
void __cdecl16far F_F610C_lut_wide(void)
{
  byte bVar1;
  char *local_8;
  uint local_6;
  char local_3;
  F_F68AA_port218_bit3_on();
  F_F67D8_select_bank(0x1e);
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
  F_F67D8_select_bank(0x1f);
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
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F61F0_test_ramp f5d9:0460 */
void __cdecl16far F_F61F0_test_ramp(void)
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
  F_F67D8_select_bank(0);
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
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F6290_set_memory_mode f5d9:0500 */
void __cdecl16far F_F6290_set_memory_mode(int param_1)
{
  if (param_1 == 0) {
    F_F68C2_port218_bit3_off();
    DAT_0000_26ca = 0;
  }
  else if (param_1 == 1) {
    F_F68AA_port218_bit3_on();
    DAT_0000_26ca = 1;
  }
  return;
}

/* ==== F_F62C0_get_memory_mode f5d9:0530 */
undefined2 __cdecl16far F_F62C0_get_memory_mode(void)
{
  return DAT_0000_26ca;
}

/* ==== F_F62CF_cdb_D3_fill_bank f5d9:053f */
void __cdecl16far F_F62CF_cdb_D3_fill_bank(undefined2 param_1,undefined1 param_2)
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
  F_F6290_set_memory_mode(1);
  F_F67D8_select_bank((undefined1)param_1);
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
  F_F67D8_select_bank(0x80);
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F6383_cdb_D2_test_pattern f5d9:05f3 */
void __cdecl16far F_F6383_cdb_D2_test_pattern(int param_1)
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
  F_F6290_set_memory_mode(1);
  F_F67D8_select_bank((char)local_14);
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
      F_F907D_memcpy((undefined2 *)CONCAT22(local_a16,local_a18),
                     (undefined2 *)CONCAT22(unaff_SS,local_a14),local_a);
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
      F_F907D_memcpy((undefined2 *)CONCAT22(local_a16,local_a18),
                     (undefined2 *)CONCAT22(unaff_SS,local_a14),local_6);
      cVar1 = (char)local_14 + '\x01';
      local_14 = CONCAT11(local_14._1_1_,cVar1);
      F_F67D8_select_bank(cVar1);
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
      F_F907D_memcpy((undefined2 *)((ulong)uVar3 << 0x10),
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
  F_F67D8_select_bank(0x80);
  F_F29B7_scsi_set_status(0);
  return;
}

/* ==== F_F653C_put_char f5d9:07ac */
void __cdecl16far F_F653C_put_char(undefined1 param_1,byte param_2,byte param_3)
{
  F_F67D8_select_bank(0x9d);
  *(undefined1 *)((uint)param_3 * 0x40 + (uint)param_2) = param_1;
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F6585_put_char_attr f5d9:07f5 */
void __cdecl16far F_F6585_put_char_attr(byte param_1,byte param_2,byte param_3)
{
  F_F67D8_select_bank(0x9d);
  if (DAT_0000_04f8 != 0) {
    param_1 = param_1 | 0x80;
  }
  *(byte *)((uint)param_3 * 0x40 + (uint)param_2) = param_1;
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F65D9_put_string f5d9:0849 */
void __cdecl16far F_F65D9_put_string(char *param_1,byte param_2,byte param_3)
{
  int iVar1;
  byte local_9;
  byte *local_8;
  int local_4;
  F_F67D8_select_bank(0x9d);
  local_8 = (byte *)((uint)param_3 * 0x40 + (uint)param_2);
  iVar1 = F_F8E88_strlen(param_1);
  for (local_4 = 0; local_4 < iVar1; local_4 = local_4 + 1) {
    local_9 = ((char *)param_1)[local_4];
    if (DAT_0000_04f8 != 0) {
      local_9 = local_9 | 0x80;
    }
    *local_8 = local_9;
    local_8 = local_8 + 1;
  }
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F666C_put_chars f5d9:08dc */
void __cdecl16far F_F666C_put_chars(byte param_1,undefined4 param_2,byte param_3,byte param_4)
{
  byte local_9;
  byte *local_8;
  int local_4;
  F_F67D8_select_bank(0x9d);
  local_8 = (byte *)((uint)param_4 * 0x40 + (uint)param_3);
  for (local_4 = 0; local_4 < (int)(uint)param_1; local_4 = local_4 + 1) {
    local_9 = *(byte *)((int)param_2 + local_4);
    if (DAT_0000_04f8 != 0) {
      local_9 = local_9 | 0x80;
    }
    *local_8 = local_9;
    local_8 = local_8 + 1;
  }
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F66F9_set_text_attribute f5d9:0969 */
void __cdecl16far F_F66F9_set_text_attribute(undefined2 param_1)
{
  DAT_0000_04f8 = param_1;
  return;
}

/* ==== F_F670B_clear_text_area f5d9:097b */
void __cdecl16far F_F670B_clear_text_area(void)
{
  int local_8;
  int local_6;
  int local_4;
  F_F67D8_select_bank(0x9d);
  local_8 = 0x82;
  for (local_4 = 0; local_4 < 0x18; local_4 = local_4 + 1) {
    for (local_6 = 0; local_6 < 0x24; local_6 = local_6 + 1) {
      *(undefined1 *)(local_8 + local_6) = 0x20;
    }
    local_8 = local_8 + 0x40;
  }
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F6775_frame_interrupt_on f5d9:09e5 */
byte __cdecl16far F_F6775_frame_interrupt_on(void)
{
  byte bVar1;
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0x7f);
  return bVar1 & 0x7f;
}

/* ==== F_F678B_frame_interrupt_off f5d9:09fb */
byte __cdecl16far F_F678B_frame_interrupt_off(void)
{
  byte bVar1;
  bVar1 = in(0xf802);
  out(0xf802,bVar1 | 0x80);
  return bVar1 | 0x80;
}

/* ==== F_F67A1_freeze_pending_check f5d9:0a11 */
void __cdecl16far F_F67A1_freeze_pending_check(void)
{
  byte bVar1;
  if (DAT_0000_26ce == 1) {
    do {
      bVar1 = in(0xf800);
    } while ((bVar1 & 0x80) != 0);
    F_F6775_frame_interrupt_on();
    DAT_0000_26ce = 0;
  }
  return;
}

/* ==== F_F67C6_set_freeze_pending f5d9:0a36 */
void __cdecl16far F_F67C6_set_freeze_pending(undefined2 param_1)
{
  DAT_0000_26ce = param_1;
  return;
}

/* ==== F_F67D8_select_bank f5d9:0a48 */
undefined1 __cdecl16far F_F67D8_select_bank(undefined1 param_1)
{
  out(0x100,param_1);
  return param_1;
}

/* ==== F_F67EB_out_21A f5d9:0a5b */
undefined1 __cdecl16far F_F67EB_out_21A(undefined1 param_1)
{
  out(0x21a,param_1);
  return param_1;
}

/* ==== F_F67FE_out_21E f5d9:0a6e */
undefined2 __cdecl16far F_F67FE_out_21E(undefined2 param_1)
{
  out(0x21e,(char)param_1);
  return param_1;
}

/* ==== F_F6811_out_21C f5d9:0a81 */
undefined2 __cdecl16far F_F6811_out_21C(undefined2 param_1)
{
  out(0x21c,(char)param_1);
  return param_1;
}

/* ==== F_F6824_out_214 f5d9:0a94 */
undefined1 __cdecl16far F_F6824_out_214(undefined1 param_1)
{
  out(0x214,param_1);
  return param_1;
}

/* ==== F_F6837_out_212 f5d9:0aa7 */
undefined1 __cdecl16far F_F6837_out_212(undefined1 param_1)
{
  out(0x212,param_1);
  return param_1;
}

/* ==== F_F684A_port218_bit0_on f5d9:0aba */
byte __cdecl16far F_F684A_port218_bit0_on(void)
{
  DAT_0000_26cc = DAT_0000_26cc | 1;
  out(0x218,DAT_0000_26cc);
  return DAT_0000_26cc;
}

/* ==== F_F6862_port218_bit0_off f5d9:0ad2 */
byte __cdecl16far F_F6862_port218_bit0_off(void)
{
  DAT_0000_26cc = DAT_0000_26cc & 0xfe;
  out(0x218,DAT_0000_26cc);
  return DAT_0000_26cc;
}

/* ==== F_F687A_port218_bit1_off f5d9:0aea */
byte __cdecl16far F_F687A_port218_bit1_off(void)
{
  DAT_0000_26cc = DAT_0000_26cc & 0xfd;
  out(0x218,DAT_0000_26cc);
  return DAT_0000_26cc;
}

/* ==== F_F6892_port218_bit1_on f5d9:0b02 */
byte __cdecl16far F_F6892_port218_bit1_on(void)
{
  DAT_0000_26cc = DAT_0000_26cc | 2;
  out(0x218,DAT_0000_26cc);
  return DAT_0000_26cc;
}

/* ==== F_F68AA_port218_bit3_on f5d9:0b1a */
byte __cdecl16far F_F68AA_port218_bit3_on(void)
{
  DAT_0000_26cc = DAT_0000_26cc | 8;
  out(0x218,DAT_0000_26cc);
  return DAT_0000_26cc;
}

/* ==== F_F68C2_port218_bit3_off f5d9:0b32 */
byte __cdecl16far F_F68C2_port218_bit3_off(void)
{
  DAT_0000_26cc = DAT_0000_26cc & 0xf7;
  out(0x218,DAT_0000_26cc);
  return DAT_0000_26cc;
}

/* ==== F_F68DA_set_scan_mode f5d9:0b4a */
undefined1 __cdecl16far F_F68DA_set_scan_mode(uint param_1)
{
  undefined1 uVar1;
  int iVar2;
  if (0xd < param_1) {
    return 0x40;
  }
                      switch((undefined4)*(undefined2 *)(param_1 * 2 + 0xb65)) {
  case 0xf6911:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f | 0xe0;
    out(0x218,DAT_0000_26cc);
    F_F6B33_is_mains_60Hz();
    uVar1 = 0;
    break;
  case 0xf692d:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f;
    out(0x218,DAT_0000_26cc);
    F_F6B33_is_mains_60Hz();
    uVar1 = 0xc;
    break;
  case 0xf694d:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f;
    out(0x218,DAT_0000_26cc);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0x51;
    }
    else {
      uVar1 = 0x55;
    }
    break;
  case 0xf696d:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f | 0x20;
    goto LAB_f000_6977;
  case 0xf6992:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f | 0x20;
    out(0x218,DAT_0000_26cc);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0xe2;
    }
    else {
      uVar1 = 0xe6;
    }
    break;
  case 0xf69b5:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f | 0x60;
    out(0x218,DAT_0000_26cc);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0xeb;
    }
    else {
      uVar1 = 0xef;
    }
    break;
  case 0xf69d8:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f | 0x80;
LAB_f000_6977:
    out(0x218,DAT_0000_26cc);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0x9a;
    }
    else {
      uVar1 = 0x9e;
    }
    break;
  case 0xf69e4:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f | 0x20;
    out(0x218,DAT_0000_26cc);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 10;
    }
    else {
      uVar1 = 0xe;
    }
    break;
  case 0xf6a07:
    DAT_0000_26cc = DAT_0000_26cc & 0x1f | 0x60;
    out(0x218,DAT_0000_26cc);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0xb;
    }
    else {
      uVar1 = 0xf;
    }
  }
  out(0x216,uVar1);
  return uVar1;
}

/* ==== F_F6A2F_out_210_low f5d9:0c9f */
byte __cdecl16far F_F6A2F_out_210_low(byte param_1)
{
  DAT_0000_26cd = DAT_0000_26cd & 0xf0 | param_1 & 0xf;
  out(0x210,DAT_0000_26cd);
  return DAT_0000_26cd;
}

/* ==== F_F6A50_out_210_bit7 f5d9:0cc0 */
byte __cdecl16far F_F6A50_out_210_bit7(char param_1)
{
  if (param_1 == '\0') {
    DAT_0000_26cd = DAT_0000_26cd & 0x7f;
  }
  else {
    DAT_0000_26cd = DAT_0000_26cd | 0x80;
  }
  out(0x210,DAT_0000_26cd);
  return DAT_0000_26cd;
}

/* ==== F_F6A75_clear_banks f5d9:0ce5 */
void __cdecl16far F_F6A75_clear_banks(int param_1,undefined1 param_2)
{
  undefined2 *puVar1;
  byte bVar2;
  int iVar3;
  undefined2 *puVar4;
  int local_4;
  if ((0 < param_1) && (param_1 < 0x15)) {
    F_F67D8_select_bank(0);
    do {
      bVar2 = in(0x150);
    } while ((bVar2 & 0x80) == 0);
    for (local_4 = 0; local_4 < param_1; local_4 = local_4 + 1) {
      F_F67D8_select_bank((char)local_4);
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
    F_F67D8_select_bank(0x80);
  }
  return;
}

/* ==== F_F6B21_set_mains_60Hz f5d9:0d91 */
void __cdecl16far F_F6B21_set_mains_60Hz(undefined2 param_1)
{
  DAT_0000_26d0 = param_1;
  return;
}

/* ==== F_F6B33_is_mains_60Hz f5d9:0da3 */
undefined2 __cdecl16far F_F6B33_is_mains_60Hz(void)
{
  return DAT_0000_26d0;
}

/* ==== F_F6B42_out_170_mag_code f5d9:0db2 */
undefined1 __cdecl16far F_F6B42_out_170_mag_code(undefined1 param_1)
{
  out(0x170,param_1);
  return param_1;
}

/* ==== F_F6B55 f6b5:0005 */
undefined2 __cdecl16far F_F6B55(undefined2 param_1,undefined2 param_2)
{
  return param_2;
}

/* ==== F_F6B78_read_word_argument f6b5:0028 */
void __cdecl16far F_F6B78_read_word_argument(void)
{
  return;
}

/* ==== F_F6BB3_read_long_argument f6b5:0063 */
int __cdecl16far F_F6BB3_read_long_argument(byte *param_1)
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

/* ==== F_F6C73 f6b5:0123 */
void __cdecl16far F_F6C73(undefined4 param_1,undefined4 param_2,int param_3)
{
  int local_4;
  for (local_4 = 0; local_4 < param_3; local_4 = local_4 + 1) {
    *(undefined1 *)((int)param_2 + local_4) = *(undefined1 *)((int)param_1 + local_4);
  }
  return;
}

/* ==== F_F6CB3_photo_text f6cb:0003 */
undefined2 __cdecl16far
F_F6CB3_photo_text(byte param_1,uint param_2,undefined1 *param_3,undefined2 param_4)
{
  undefined2 uVar1;
  char cVar2;
  uVar1 = 0x40;
  if (param_1 < 0x19) {
                        cVar2 = (char)param_2;
    switch((undefined4)*(undefined2 *)((uint)param_1 * 2 + 0x20)) {
    case 0xf6d02:
      uVar1 = F_F6DFA_photo_text_draw();
      break;
    case 0xf6d09:
      uVar1 = F_F6E0A_photo_text_refresh();
      break;
    case 0xf6d10:
      uVar1 = F_F6F9D(param_2);
      break;
    case 0xf6d1a:
      uVar1 = F_F7011();
      break;
    case 0xf6d21:
      uVar1 = F_F70F7();
      break;
    case 0xf6d28:
      uVar1 = F_F722C(cVar2);
      break;
    case 0xf6d32:
      uVar1 = F_F7302(cVar2);
      break;
    case 0xf6d3c:
      uVar1 = F_F77FB(param_2);
      break;
    case 0xf6d46:
      uVar1 = F_F78FA(param_2);
      break;
    case 0xf6d50:
      uVar1 = F_F764A(param_3,param_4);
      break;
    case 0xf6d60:
      uVar1 = F_F7505(param_3,param_4);
      break;
    case 0xf6d6c:
      uVar1 = F_F76E4(param_3,param_4);
      break;
    case 0xf6d78:
      uVar1 = F_F7A22(cVar2);
      break;
    case 0xf6d81:
      uVar1 = F_F7A46(cVar2);
      break;
    case 0xf6d8a:
      uVar1 = F_F7B40(param_2);
      break;
    case 0xf6d93:
      uVar1 = F_F7203(param_2);
      break;
    case 0xf6d9c:
      uVar1 = F_F72D9(param_2);
      break;
    case 0xf6da5:
      F_F73BB(param_2);
      uVar1 = F_F7458(param_2);
      break;
    case 0xf6db7:
      uVar1 = F_F74DC(param_2);
      break;
    case 0xf6dc0:
      uVar1 = F_F75C7(param_2);
      break;
    case 0xf6dc9:
      uVar1 = F_F75F0(cVar2);
      break;
    case 0xf6dd2:
      uVar1 = F_F79A9(cVar2);
      break;
    case 0xf6ddb:
      uVar1 = F_F6F39();
      break;
    case 0xf6de1:
      uVar1 = F_F7B84((undefined1 *)CONCAT22(param_4,param_3));
      break;
    case 0xf6dee:
      uVar1 = F_F7C96(param_2);
    }
  }
  return uVar1;
}

/* ==== F_F6DFA_photo_text_draw f6cb:014a */
void __cdecl16far F_F6DFA_photo_text_draw(void)
{
  F_F7154();
  return;
}

/* ==== F_F6E0A_photo_text_refresh f6cb:015a */
void __cdecl16far F_F6E0A_photo_text_refresh(void)
{
  if (DAT_0000_0508 != 0) {
    if (DAT_0000_0506 != 0) {
      F_F719B();
    }
    DAT_0000_0508 = 0;
  }
  if (DAT_0000_074c != 0) {
    if (DAT_0000_074a != 0) {
      F_F7270();
    }
    if (DAT_0000_0f4a != 0) {
      F_F7346();
      F_F73E4();
    }
    DAT_0000_074c = 0;
  }
  if (DAT_0000_1044 != 0) {
    if (DAT_0000_1042 != 0) {
      F_F7481();
    }
    DAT_0000_1044 = 0;
  }
  if (DAT_0000_106a != 0) {
    if ((DAT_0000_1064 == '\0') && (DAT_0000_1052 != 0)) {
      F_F759D();
      F_F7619();
    }
    DAT_0000_106a = 0;
  }
  if (DAT_0000_1088 != 0) {
    if ((DAT_0000_1064 == '\x01') && (DAT_0000_1052 != 0)) {
      F_F76B3();
    }
    DAT_0000_1088 = 0;
  }
  if (DAT_0000_110a != 0) {
    if ((DAT_0000_1064 == '\x02') && (DAT_0000_1052 != 0)) {
      F_F7765();
    }
    DAT_0000_110a = 0;
  }
  if (DAT_0000_1116 != 0) {
    if ((DAT_0000_1064 == '\x02') && (DAT_0000_1052 != 0)) {
      F_F783F();
    }
    DAT_0000_1116 = 0;
  }
  if (DAT_0000_12b6 != 0) {
    if (((DAT_0000_1064 == '\x02') && (DAT_0000_12b0 == '\0')) && (DAT_0000_1052 != 0)) {
      F_F79D8();
    }
    DAT_0000_12b6 = 0;
  }
  if (DAT_0000_1372 != 0) {
    if (((DAT_0000_1064 == '\x02') && (DAT_0000_12b0 == '\x01')) && (DAT_0000_1052 != 0)) {
      F_F7A78();
    }
    DAT_0000_1372 = 0;
  }
  return;
}

/* ==== F_F6F39 f6cb:0289 */
void __cdecl16far F_F6F39(void)
{
  F_F66F9_set_text_attribute(0);
  F_F65D9_put_string((char *)0x400f7a,(byte)DAT_0000_0500,(byte)_DAT_0000_0502);
  F_F65D9_put_string((char *)0x400fa3,(byte)DAT_0000_0500,DAT_0000_0502 + 1);
  F_F65D9_put_string((char *)0x400fcc,(byte)DAT_0000_0500,DAT_0000_0502 + 2);
  F_F65D9_put_string((char *)0x400ff5,(byte)DAT_0000_0500,DAT_0000_0502 + 3);
  return;
}

/* ==== F_F6F9D f6cb:02ed */
void __cdecl16far F_F6F9D(int param_1)
{
  if (DAT_0000_04fc != param_1) {
    DAT_0000_04fc = param_1;
    F_F66F9_set_text_attribute(param_1);
    F_F65D9_put_string((char *)0x40101e,(byte)DAT_0000_0500,(byte)_DAT_0000_0502);
    F_F65D9_put_string((char *)0x401047,(byte)DAT_0000_0500,DAT_0000_0502 + 1);
    F_F65D9_put_string((char *)0x401070,(byte)DAT_0000_0500,DAT_0000_0502 + 2);
    F_F65D9_put_string((char *)0x401099,(byte)DAT_0000_0500,DAT_0000_0502 + 3);
    F_F7154();
  }
  return;
}

/* ==== F_F7011 f6cb:0361 */
void __cdecl16far F_F7011(void)
{
  DAT_0000_04fe = 0;
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x4010c2,(byte)DAT_0000_0500,(byte)_DAT_0000_0502);
  F_F65D9_put_string((char *)0x4010eb,(byte)DAT_0000_0500,DAT_0000_0502 + 1);
  F_F65D9_put_string((char *)0x401114,(byte)DAT_0000_0500,DAT_0000_0502 + 2);
  F_F65D9_put_string((char *)0x40113d,(byte)DAT_0000_0500,DAT_0000_0502 + 3);
  F_F7250(0);
  F_F7326(0);
  F_F7540(0);
  F_F7685(0);
  F_F771F(0);
  F_F781F(0);
  F_F791E(0);
  F_F7A58(0);
  F_F7B64(0);
  DAT_0000_0504 = 1;
  DAT_0000_0748 = 1;
  DAT_0000_1040 = 1;
  DAT_0000_1066 = 1;
  DAT_0000_1084 = 1;
  DAT_0000_1106 = 1;
  _DAT_0000_1112 = 1;
  DAT_0000_12b2 = 1;
  DAT_0000_136e = 1;
  F_F7154();
  return;
}

/* ==== F_F70F7 f6cb:0447 */
void __cdecl16far F_F70F7(void)
{
  DAT_0000_04fe = 1;
  F_F7250(1);
  F_F7326(1);
  F_F7540(1);
  F_F7685(1);
  F_F771F(1);
  F_F781F(1);
  F_F791E(1);
  F_F7A58(1);
  F_F7B64(1);
  return;
}

/* ==== F_F7154 f6cb:04a4 */
void __cdecl16far F_F7154(void)
{
  if (DAT_0000_0506 != 0) {
    F_F719B();
  }
  if (DAT_0000_074a != 0) {
    F_F7270();
  }
  if (DAT_0000_0f4a != 0) {
    F_F7346();
    F_F73E4();
  }
  if (DAT_0000_1042 != 0) {
    F_F7481();
  }
  if (DAT_0000_1052 != 0) {
    F_F756E();
  }
  return;
}

/* ==== F_F719B f6cb:04eb */
void __cdecl16far F_F719B(void)
{
  if (DAT_0000_0504 != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_050a * 4 + 0x110),
                                        (char *)*(undefined2 *)((uint)DAT_0000_050a * 4 + 0x10e)),
                       (byte)_DAT_0000_050c,(byte)((uint3)_DAT_0000_050c >> 8));
  }
  return;
}

/* ==== F_F71D9 f6cb:0529 */
void __cdecl16far F_F71D9(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x401166,(byte)_DAT_0000_050c,(byte)((uint3)_DAT_0000_050c >> 8));
  return;
}

/* ==== F_F7203 f6cb:0553 */
void __cdecl16far F_F7203(int param_1)
{
  if (DAT_0000_0506 != param_1) {
    DAT_0000_0506 = param_1;
    if (param_1 == 0) {
      F_F71D9();
    }
    else {
      F_F719B();
    }
  }
  return;
}

/* ==== F_F722C f6cb:057c */
void __cdecl16far F_F722C(undefined1 param_1)
{
  if (DAT_0000_04fe == 0) {
    DAT_0000_050a = param_1;
    DAT_0000_0508 = 1;
  }
  else {
    DAT_0000_050b = param_1;
  }
  return;
}

/* ==== F_F7250 f6cb:05a0 */
void __cdecl16far F_F7250(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_050b = DAT_0000_050a;
  }
  DAT_0000_050a = DAT_0000_050b;
  return;
}

/* ==== F_F7270 f6cb:05c0 */
void __cdecl16far F_F7270(void)
{
  if (DAT_0000_0748 != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_074e * 6 + 0x354),
                                        (char *)*(undefined2 *)((uint)DAT_0000_074e * 6 + 0x352)),
                       (byte)_DAT_0000_0750,(byte)((uint3)_DAT_0000_0750 >> 8));
  }
  return;
}

/* ==== F_F72AF f6cb:05ff */
void __cdecl16far F_F72AF(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x40116c,(byte)_DAT_0000_0750,(byte)((uint3)_DAT_0000_0750 >> 8));
  return;
}

/* ==== F_F72D9 f6cb:0629 */
void __cdecl16far F_F72D9(int param_1)
{
  if (DAT_0000_074a != param_1) {
    DAT_0000_074a = param_1;
    if (param_1 == 0) {
      F_F72AF();
    }
    else {
      F_F7270();
    }
  }
  return;
}

/* ==== F_F7302 f6cb:0652 */
void __cdecl16far F_F7302(undefined1 param_1)
{
  if (DAT_0000_04fe == 0) {
    DAT_0000_074e = param_1;
    DAT_0000_074c = 1;
  }
  else {
    DAT_0000_074f = param_1;
  }
  return;
}

/* ==== F_F7326 f6cb:0676 */
void __cdecl16far F_F7326(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_074f = DAT_0000_074e;
  }
  DAT_0000_074e = DAT_0000_074f;
  return;
}

/* ==== F_F7346 f6cb:0696 */
void __cdecl16far F_F7346(void)
{
  if (DAT_0000_0748 != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F666C_put_chars(5,CONCAT22(0x40,(uint)*(byte *)((uint)DAT_0000_074e * 6 + 0x356) * 5 + 0xb52),
                      (byte)_DAT_0000_0f4f,(byte)((uint3)_DAT_0000_0f4f >> 8));
  }
  return;
}

/* ==== F_F7391 f6cb:06e1 */
void __cdecl16far F_F7391(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x401175,(byte)_DAT_0000_0f4f,(byte)((uint3)_DAT_0000_0f4f >> 8));
  return;
}

/* ==== F_F73BB f6cb:070b */
void __cdecl16far F_F73BB(int param_1)
{
  if (DAT_0000_0f4a != param_1) {
    DAT_0000_0f4a = param_1;
    if (param_1 == 0) {
      F_F7391();
    }
    else {
      F_F7346();
    }
  }
  return;
}

/* ==== F_F73E4 f6cb:0734 */
void __cdecl16far F_F73E4(void)
{
  if (DAT_0000_0748 != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F666C_put_chars(8,CONCAT22(0x40,(uint)*(byte *)((uint)DAT_0000_074e * 6 + 0x357) * 8 + 0xba0),
                      (byte)_DAT_0000_0f9d,(byte)((uint3)_DAT_0000_0f9d >> 8));
  }
  return;
}

/* ==== F_F742E f6cb:077e */
void __cdecl16far F_F742E(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x40117b,(byte)_DAT_0000_0f9d,(byte)((uint3)_DAT_0000_0f9d >> 8));
  return;
}

/* ==== F_F7458 f6cb:07a8 */
void __cdecl16far F_F7458(int param_1)
{
  if (DAT_0000_0f98 != param_1) {
    DAT_0000_0f98 = param_1;
    if (param_1 == 0) {
      F_F742E();
    }
    else {
      F_F73E4();
    }
  }
  return;
}

/* ==== F_F7481 f6cb:07d1 */
void __cdecl16far F_F7481(void)
{
  if (DAT_0000_1040 != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)0x400c46,(byte)_DAT_0000_1050,(byte)((uint3)_DAT_0000_1050 >> 8));
  }
  return;
}

/* ==== F_F74B2 f6cb:0802 */
void __cdecl16far F_F74B2(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x401184,(byte)_DAT_0000_1050,(byte)((uint3)_DAT_0000_1050 >> 8));
  return;
}

/* ==== F_F74DC f6cb:082c */
void __cdecl16far F_F74DC(int param_1)
{
  if (DAT_0000_1042 != param_1) {
    DAT_0000_1042 = param_1;
    if (param_1 == 0) {
      F_F74B2();
    }
    else {
      F_F7481();
    }
  }
  return;
}

/* ==== F_F7505 f6cb:0855 */
void __cdecl16far F_F7505(char *param_1,undefined2 param_2)
{
  if (DAT_0000_04fe == 0) {
    F_F8BE8_strcpy((char *)0x400c46,(char *)CONCAT22(param_2,param_1));
    DAT_0000_1044 = 1;
  }
  else {
    F_F8BE8_strcpy((char *)0x400c4b,(char *)CONCAT22(param_2,param_1));
  }
  return;
}

/* ==== F_F7540 f6cb:0890 */
void __cdecl16far F_F7540(int param_1)
{
  char *pcVar1;
  char *pcVar2;
  if (param_1 == 0) {
    pcVar2 = (char *)0x400c4b;
    pcVar1 = (char *)0xc46;
  }
  else {
    pcVar2 = (char *)0x400c46;
    pcVar1 = (char *)0xc4b;
  }
  F_F8BE8_strcpy((char *)CONCAT22(0x40,pcVar1),pcVar2);
  return;
}

/* ==== F_F756E f6cb:08be */
void __cdecl16far F_F756E(void)
{
  if (DAT_0000_1064 == '\0') {
    F_F7619();
  }
  else if (DAT_0000_1064 == '\x01') {
    F_F76B3();
  }
  else if (DAT_0000_1064 == '\x02') {
    F_F774D();
  }
  return;
}

/* ==== F_F759D f6cb:08ed */
void __cdecl16far F_F759D(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x400c56,(byte)_DAT_0000_1062,(byte)((uint3)_DAT_0000_1062 >> 8));
  return;
}

/* ==== F_F75C7 f6cb:0917 */
void __cdecl16far F_F75C7(int param_1)
{
  if (DAT_0000_1052 != param_1) {
    DAT_0000_1052 = param_1;
    if (param_1 == 0) {
      F_F759D();
    }
    else {
      F_F756E();
    }
  }
  return;
}

/* ==== F_F75F0 f6cb:0940 */
void __cdecl16far F_F75F0(char param_1)
{
  if (DAT_0000_1064 != param_1) {
    DAT_0000_1064 = param_1;
    F_F759D();
    if (DAT_0000_1052 != 0) {
      F_F756E();
    }
  }
  return;
}

/* ==== F_F7619 f6cb:0969 */
void __cdecl16far F_F7619(void)
{
  if (DAT_0000_1066 != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)0x400c6c,(byte)_DAT_0000_1082,(byte)((uint3)_DAT_0000_1082 >> 8));
  }
  return;
}

/* ==== F_F764A f6cb:099a */
void __cdecl16far F_F764A(char *param_1,undefined2 param_2)
{
  if (DAT_0000_04fe == 0) {
    F_F8BE8_strcpy((char *)0x400c6c,(char *)CONCAT22(param_2,param_1));
    DAT_0000_106a = 1;
  }
  else {
    F_F8BE8_strcpy((char *)0x400c77,(char *)CONCAT22(param_2,param_1));
  }
  return;
}

/* ==== F_F7685 f6cb:09d5 */
void __cdecl16far F_F7685(int param_1)
{
  char *pcVar1;
  char *pcVar2;
  if (param_1 == 0) {
    pcVar2 = (char *)0x400c77;
    pcVar1 = (char *)0xc6c;
  }
  else {
    pcVar2 = (char *)0x400c6c;
    pcVar1 = (char *)0xc77;
  }
  F_F8BE8_strcpy((char *)CONCAT22(0x40,pcVar1),pcVar2);
  return;
}

/* ==== F_F76B3 f6cb:0a03 */
void __cdecl16far F_F76B3(void)
{
  if (DAT_0000_1084 != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)0x400c8a,(byte)_DAT_0000_109e,(byte)((uint3)_DAT_0000_109e >> 8));
  }
  return;
}

/* ==== F_F76E4 f6cb:0a34 */
void __cdecl16far F_F76E4(char *param_1,undefined2 param_2)
{
  if (DAT_0000_04fe == 0) {
    F_F8BE8_strcpy((char *)0x400c8a,(char *)CONCAT22(param_2,param_1));
    DAT_0000_1088 = 1;
  }
  else {
    F_F8BE8_strcpy((char *)0x400c94,(char *)CONCAT22(param_2,param_1));
  }
  return;
}

/* ==== F_F771F f6cb:0a6f */
void __cdecl16far F_F771F(int param_1)
{
  char *pcVar1;
  char *pcVar2;
  if (param_1 == 0) {
    pcVar2 = (char *)0x400c94;
    pcVar1 = (char *)0xc8a;
  }
  else {
    pcVar2 = (char *)0x400c8a;
    pcVar1 = (char *)0xc94;
  }
  F_F8BE8_strcpy((char *)CONCAT22(0x40,pcVar1),pcVar2);
  return;
}

/* ==== F_F774D f6cb:0a9d */
void __cdecl16far F_F774D(void)
{
  F_F7765();
  F_F783F();
  F_F793E();
  return;
}

/* ==== F_F7765 f6cb:0ab5 */
void __cdecl16far F_F7765(void)
{
  uint uVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined1 uVar3;
  char local_1a;
  char local_19;
  char local_16 [20];
  if (DAT_0000_1106 != 0) {
    uVar1 = DAT_0000_110c + 5;
    uVar3 = (undefined1)((uint)unaff_SS >> 8);
    F_F8BE8_strcpy((char *)CONCAT13(uVar3,CONCAT12((char)unaff_SS,&local_1a)),(char *)0x401189);
    F_F8BAD_itoa(uVar1 / 10,(char *)CONCAT22(unaff_SS,local_16));
    iVar2 = F_F8E88_strlen((char *)CONCAT22(unaff_SS,local_16));
    if (iVar2 == 2) {
      F_F8BE8_strcpy((char *)CONCAT13(uVar3,CONCAT12((char)unaff_SS,&local_1a)),
                     (char *)CONCAT22(unaff_SS,local_16));
    }
    else {
      local_19 = local_16[0];
    }
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_1110,
                       (byte)((uint3)_DAT_0000_1110 >> 8));
  }
  return;
}

/* ==== F_F77FB f6cb:0b4b */
void __cdecl16far F_F77FB(undefined2 param_1)
{
  if (DAT_0000_04fe == 0) {
    DAT_0000_110c = param_1;
    DAT_0000_110a = 1;
  }
  else {
    DAT_0000_110e = param_1;
  }
  return;
}

/* ==== F_F781F f6cb:0b6f */
void __cdecl16far F_F781F(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_110e = DAT_0000_110c;
  }
  DAT_0000_110c = DAT_0000_110e;
  return;
}

/* ==== F_F783F f6cb:0b8f */
void __cdecl16far F_F783F(void)
{
  int iVar1;
  undefined2 unaff_SS;
  undefined1 uVar2;
  uint local_1c;
  char local_1a;
  char local_19;
  char local_16 [20];
  if (_DAT_0000_1112 != 0) {
    local_1c = 0;
    while (((int)local_1c < 100 &&
           ((*(uint *)(local_1c * 4 + 0xd1e) < DAT_0000_1118 ||
            (DAT_0000_1118 < *(uint *)(local_1c * 4 + 0xd20)))))) {
      local_1c = local_1c + 1;
    }
    uVar2 = (undefined1)((uint)unaff_SS >> 8);
    F_F8BE8_strcpy((char *)CONCAT13(uVar2,CONCAT12((char)unaff_SS,&local_1a)),(char *)0x40118c);
    F_F8BAD_itoa(local_1c,(char *)CONCAT22(unaff_SS,local_16));
    iVar1 = F_F8E88_strlen((char *)CONCAT22(unaff_SS,local_16));
    if (iVar1 == 2) {
      F_F8BE8_strcpy((char *)CONCAT13(uVar2,CONCAT12((char)unaff_SS,&local_1a)),
                     (char *)CONCAT22(unaff_SS,local_16));
    }
    else {
      local_19 = local_16[0];
    }
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_111c,
                       (byte)((uint3)_DAT_0000_111c >> 8));
  }
  return;
}

/* ==== F_F78FA f6cb:0c4a */
void __cdecl16far F_F78FA(undefined2 param_1)
{
  if (DAT_0000_04fe == 0) {
    DAT_0000_1118 = param_1;
    DAT_0000_1116 = 1;
  }
  else {
    DAT_0000_111a = param_1;
  }
  return;
}

/* ==== F_F791E f6cb:0c6e */
void __cdecl16far F_F791E(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_111a = DAT_0000_1118;
  }
  DAT_0000_1118 = DAT_0000_111a;
  return;
}

/* ==== F_F793E f6cb:0c8e */
void __cdecl16far F_F793E(void)
{
  if ((DAT_0000_12b2 == 1) && (DAT_0000_136e == 1)) {
    if (DAT_0000_12b0 == '\0') {
LAB_f000_7964:
      F_F79D8();
      return;
    }
    if (DAT_0000_12b0 != '\x01') {
      return;
    }
  }
  else {
    if (DAT_0000_12b2 != 0) goto LAB_f000_7964;
    if (DAT_0000_136e == 0) {
      return;
    }
  }
  F_F7A78();
  return;
}

/* ==== F_F797F f6cb:0ccf */
void __cdecl16far F_F797F(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x40118f,(byte)_DAT_0000_12ae,(byte)((uint3)_DAT_0000_12ae >> 8));
  return;
}

/* ==== F_F79A9 f6cb:0cf9 */
void __cdecl16far F_F79A9(undefined1 param_1)
{
  DAT_0000_12b0 = param_1;
  if (((DAT_0000_1064 == '\x02') && (DAT_0000_04fe == 0)) && (DAT_0000_1052 == 1)) {
    F_F797F();
    F_F793E();
  }
  return;
}

/* ==== F_F79D8 f6cb:0d28 */
void __cdecl16far F_F79D8(void)
{
  if (DAT_0000_12b2 != 0) {
    if (0x15 < DAT_0000_12b8) {
      DAT_0000_12b8 = 0x15;
    }
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_12b8 * 4 + 0xec0),
                                        (char *)*(undefined2 *)((uint)DAT_0000_12b8 * 4 + 0xebe)),
                       (byte)_DAT_0000_12ba,(byte)((uint3)_DAT_0000_12ba >> 8));
  }
  return;
}

/* ==== F_F7A22 f6cb:0d72 */
void __cdecl16far F_F7A22(undefined1 param_1)
{
  if (DAT_0000_04fe == 0) {
    DAT_0000_12b8 = param_1;
    DAT_0000_12b6 = 1;
  }
  else {
    DAT_0000_12b9 = param_1;
  }
  return;
}

/* ==== F_F7A46 f6cb:0d96 */
void __cdecl16far F_F7A46(undefined1 param_1)
{
  DAT_0000_12bc = param_1;
  return;
}

/* ==== F_F7A58 f6cb:0da8 */
void __cdecl16far F_F7A58(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_12b9 = DAT_0000_12b8;
  }
  DAT_0000_12b8 = DAT_0000_12b9;
  return;
}

/* ==== F_F7A78 f6cb:0dc8 */
void __cdecl16far F_F7A78(void)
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
  if (DAT_0000_136e != 0) {
    if (999 < DAT_0000_1374) {
      DAT_0000_1374 = 999;
    }
    uVar4 = (undefined1)((uint)unaff_SS >> 8);
    F_F8BE8_strcpy((char *)CONCAT13(uVar4,CONCAT12((char)unaff_SS,&local_1a)),(char *)0x401195);
    if (DAT_0000_1374 != 0) {
      F_F8BAD_itoa(DAT_0000_1374,(char *)CONCAT13(uVar4,CONCAT12((char)unaff_SS,local_16)));
      iVar1 = F_F8E88_strlen((char *)CONCAT22(unaff_SS,local_16));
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
      F_F8BE8_strcpy((char *)CONCAT22(unaff_SS,pcVar2),pcVar3);
    }
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F65D9_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_1378,
                       (byte)((uint3)_DAT_0000_1378 >> 8));
    F_F66F9_set_text_attribute(DAT_0000_04fc);
    F_F6585_put_char_attr(0x1a,DAT_0000_1378 + 3,(byte)((uint3)_DAT_0000_1378 >> 8));
  }
  return;
}

/* ==== F_F7B40 f6cb:0e90 */
void __cdecl16far F_F7B40(undefined2 param_1)
{
  if (DAT_0000_04fe == 0) {
    DAT_0000_1374 = param_1;
    DAT_0000_1372 = 1;
  }
  else {
    DAT_0000_1376 = param_1;
  }
  return;
}

/* ==== F_F7B64 f6cb:0eb4 */
void __cdecl16far F_F7B64(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_1376 = DAT_0000_1374;
  }
  DAT_0000_1374 = DAT_0000_1376;
  return;
}

/* ==== F_F7B84 f6cb:0ed4 */
void __cdecl16far F_F7B84(undefined1 *param_1)
{
  undefined1 *puVar1;
  undefined2 uVar2;
  DAT_0000_050a = *param_1;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  puVar1 = (undefined1 *)param_1;
  DAT_0000_074e = puVar1[1];
  F_F8BE8_strcpy((char *)0x400c46,(char *)CONCAT22(uVar2,puVar1 + 2));
  F_F8BE8_strcpy((char *)0x400c6c,(char *)CONCAT22(uVar2,puVar1 + 7));
  F_F8BE8_strcpy((char *)0x400c8a,(char *)CONCAT22(uVar2,puVar1 + 0x12));
  DAT_0000_110c = CONCAT11(puVar1[0x1c],puVar1[0x1d]);
  DAT_0000_1118 = CONCAT11(puVar1[0x1e],puVar1[0x1f]);
  DAT_0000_12b8 = puVar1[0x20];
  DAT_0000_1374 = CONCAT11(puVar1[0x21],puVar1[0x22]);
  F_F66F9_set_text_attribute(DAT_0000_04fc);
  F_F65D9_put_string((char *)0x401199,(byte)DAT_0000_0500,(byte)_DAT_0000_0502);
  F_F65D9_put_string((char *)0x4011c2,(byte)DAT_0000_0500,DAT_0000_0502 + 1);
  F_F65D9_put_string((char *)0x4011eb,(byte)DAT_0000_0500,DAT_0000_0502 + 2);
  F_F65D9_put_string((char *)0x401214,(byte)DAT_0000_0500,DAT_0000_0502 + 3);
  F_F7154();
  return;
}

/* ==== F_F7C96 f6cb:0fe6 */
void __cdecl16far F_F7C96(uint param_1)
{
  DAT_0000_0504 = param_1 & 0x8000;
  DAT_0000_0748 = param_1 & 0x4000;
  DAT_0000_1040 = param_1 & 0x2000;
  DAT_0000_1066 = param_1 & 0x1000;
  DAT_0000_1084 = param_1 & 0x800;
  DAT_0000_1106 = param_1 & 0x400;
  _DAT_0000_1112 = param_1 & 0x200;
  DAT_0000_12b2 = param_1 & 0x100;
  DAT_0000_136e = param_1 & 0x80;
  if ((param_1 & 0x80) == 1) {
    DAT_0000_12b2 = 0;
  }
  return;
}

/* ==== F_F7D00_meter_show f7d0:0000 */
void __cdecl16far F_F7D00_meter_show(void)
{
  F_F7E9C_meter_save_text();
  DAT_0000_1640 = 1;
  F_F66F9_set_text_attribute(1);
  F_F65D9_put_string((char *)CONCAT22(DAT_0000_164a,DAT_0000_1648),10,0x16);
  F_F65D9_put_string((char *)CONCAT22(DAT_0000_164e,DAT_0000_164c),10,0x17);
  return;
}

/* ==== F_F7D4A_meter_hide f7d0:004a */
void __cdecl16far F_F7D4A_meter_hide(void)
{
  F_F7EF3_meter_restore_text();
  DAT_0000_1640 = 0;
  return;
}

/* ==== F_F7D60 f7d0:0060 */
undefined2 __cdecl16far F_F7D60(void)
{
  return DAT_0000_1640;
}

/* ==== F_F7D6F f7d0:006f */
void __cdecl16far F_F7D6F(int param_1)
{
  DAT_0000_163e = param_1;
  if (param_1 == 1) {
    if ((DAT_0000_1640 == 0) && (DAT_0000_1642 == 1)) {
      F_F7D00_meter_show();
    }
  }
  else if (DAT_0000_1640 == 1) {
    F_F7D4A_meter_hide();
  }
  return;
}

/* ==== F_F7DA6 f7d0:00a6 */
undefined2 __cdecl16far F_F7DA6(void)
{
  return DAT_0000_163e;
}

/* ==== F_F7DB5 f7d0:00b5 */
void __cdecl16far F_F7DB5(undefined2 param_1)
{
  DAT_0000_1642 = param_1;
  return;
}

/* ==== F_F7DC7 f7d0:00c7 */
undefined2 __cdecl16far F_F7DC7(void)
{
  return DAT_0000_1642;
}

/* ==== F_F7DD6_msg_61_meter_bars f7d0:00d6 */
void __cdecl16far F_F7DD6_msg_61_meter_bars(char param_1,char param_2)
{
  byte local_3;
  if ((((-9 < param_1) && (param_1 < '\t')) && (-9 < param_2)) && (param_2 < '\t')) {
    F_F66F9_set_text_attribute(1);
    DAT_0000_1644 = param_1;
    DAT_0000_1645 = param_2;
    if ((byte)DAT_0000_1646 == 0x15) {
      local_3 = 0x2b;
    }
    else {
      local_3 = 0x2d;
    }
    F_F6585_put_char_attr(local_3,(byte)DAT_0000_1646,0x16);
    if (DAT_0000_1646._1_1_ == 0x15) {
      local_3 = 0x2b;
    }
    else {
      local_3 = 0x2d;
    }
    F_F6585_put_char_attr(local_3,DAT_0000_1646._1_1_,0x17);
    _DAT_0000_1646 = CONCAT21(ram0x00001647,DAT_0000_1644 + 0x15U);
    F_F6585_put_char_attr(0x1b,DAT_0000_1644 + 0x15U,0x16);
    DAT_0000_1646 = CONCAT11(DAT_0000_1645 + 0x15U,(byte)DAT_0000_1646);
    F_F6585_put_char_attr(0x1b,DAT_0000_1645 + 0x15U,0x17);
  }
  return;
}

/* ==== F_F7E9C_meter_save_text f7d0:019c */
void __cdecl16far F_F7E9C_meter_save_text(void)
{
  undefined1 *local_4;
  F_F67D8_select_bank(0x9d);
  for (local_4 = (undefined1 *)0x0; (int)local_4 < 0x680; local_4 = local_4 + 1) {
    local_4[0x22d2] = *local_4;
  }
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F7EF3_meter_restore_text f7d0:01f3 */
void __cdecl16far F_F7EF3_meter_restore_text(void)
{
  undefined1 *local_4;
  F_F67D8_select_bank(0x9d);
  for (local_4 = (undefined1 *)0x0; (int)local_4 < 0x680; local_4 = local_4 + 1) {
    *local_4 = local_4[0x22d2];
  }
  F_F67D8_select_bank(0x80);
  return;
}

/* ==== F_F7F4A_bus_queue f7f4:000a */
undefined2 __cdecl16far F_F7F4A_bus_queue(byte param_1,undefined4 param_2)
{
  char cVar1;
  byte bVar2;
  undefined1 extraout_AH;
  undefined1 uVar3;
  byte local_5;
  byte local_4;
  undefined1 local_3;
  local_3 = 0xff;
  if (DAT_0000_2e87 < DAT_0000_2dfc) {
    cVar1 = -DAT_0000_2e87;
  }
  else {
    cVar1 = -0x80 - DAT_0000_2e87;
  }
  local_4 = DAT_0000_2dfc + cVar1;
  uVar3 = 0;
  if (local_4 == 0) {
    local_4 = 0x7f;
  }
  if (local_4 < 3) {
    local_3 = 0x80;
  }
  else {
    bVar2 = F_F7FFD_bus_queue_room();
    uVar3 = extraout_AH;
    if (param_1 <= bVar2) {
      local_4 = DAT_0000_2d52;
      *(byte *)(DAT_0000_2d52 + 0x2954) = param_1;
      for (local_5 = 0; local_5 < param_1; local_5 = local_5 + 1) {
        local_4 = local_4 + 1;
        if (local_4 == 0x80) {
          local_4 = 0;
        }
        uVar3 = 0;
        *(undefined1 *)(local_4 + 0x2954) = *(undefined1 *)((int)param_2 + (uint)local_5);
      }
      local_4 = local_4 + 1;
      if (local_4 == 0x80) {
        local_4 = 0;
      }
      local_3 = 0;
      DAT_0000_2d52 = local_4;
    }
  }
  return CONCAT11(uVar3,local_3);
}

/* ==== F_F7FFD_bus_queue_room f7ff:000d */
char __cdecl16far F_F7FFD_bus_queue_room(void)
{
  char cVar1;
  byte local_3;
  if (DAT_0000_2d52 < DAT_0000_2df7) {
    cVar1 = -DAT_0000_2d52;
  }
  else {
    cVar1 = -0x80 - DAT_0000_2d52;
  }
  local_3 = DAT_0000_2df7 + cVar1;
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

/* ==== F_F8046_isr_F9_bus_send f7ff:0056 */
undefined4 __cdecl16near F_F8046_isr_F9_bus_send(void)
{
  byte bVar1;
  undefined2 in_AX;
  undefined2 in_DX;
  undefined2 uVar2;
  byte local_3;
  local_3 = 0;
  bVar1 = in(0xf816);
  out(0xf816,bVar1 | 2);
  if (DAT_0000_2dd4 != '\0') {
    out(0x202,0);
    out(0xf812,0x35);
    DAT_0000_2dfd = DAT_0000_2dfd - 1;
    if (DAT_0000_2dfd == 0) {
      DAT_0000_2dd4 = '\0';
      if (DAT_0000_2e88 == -0x10) {
        DAT_0000_2df7 = DAT_0000_2df6;
LAB_f000_8099:
        DAT_0000_2e88 = -4;
      }
      else if (DAT_0000_2e88 == -2) {
        DAT_0000_2e88 = -6;
      }
      else if (DAT_0000_2e88 == -0xd) {
        if (DAT_0000_2dfe != '\0') {
          DAT_0000_2e80 = DAT_0000_2e80 + 1;
          if (DAT_0000_2e80 < 4) goto LAB_f000_8099;
          DAT_0000_2e88 = -6;
          DAT_0000_2dfe = '\0';
          DAT_0000_2e80 = 1;
        }
      }
      else if (DAT_0000_2e88 == -5) {
        if (DAT_0000_2e85 < 0x60) {
          if (DAT_0000_2e85 == 0) goto LAB_f000_8103;
        }
        else {
          DAT_0000_2e88 = -2;
          DAT_0000_2e85 = 0;
          DAT_0000_2e80 = 1;
          DAT_0000_2df8 = 0;
        }
      }
      else {
LAB_f000_8103:
        DAT_0000_2e84 = 0xff;
        DAT_0000_2e88 = -6;
        DAT_0000_2e85 = 0;
        DAT_0000_2df8 = 0;
        DAT_0000_2df6 = 0;
      }
      DAT_0000_2e86 = 0xff;
      DAT_0000_2e83 = DAT_0000_2e87;
      DAT_0000_2e81 = '\0';
    }
LAB_f000_83b8:
    out(0xf810,local_3);
    bVar1 = in(0xf816);
    bVar1 = bVar1 & 0xfd;
    uVar2 = 0xf816;
    goto LAB_f000_83c8;
  }
  if (DAT_0000_2dfd == 0) {
    out(0xf812,0x31);
    DAT_0000_2d53 = '\0';
    goto LAB_f000_8142;
  }
  if ((1 < DAT_0000_2dfd) && (DAT_0000_2dfd < 3)) {
    out(0x202,1);
    if (DAT_0000_2e88 == -2) {
      local_3 = ((undefined1 *)&DAT_0000_2dd6)[DAT_0000_2df8];
      DAT_0000_2e84 = ((undefined1 *)&DAT_0000_2dd6)[DAT_0000_2df8];
      if (((undefined1 *)&DAT_0000_2dd6)[DAT_0000_2df8] != '\0') {
        if (DAT_0000_2d53 == '\0') {
          DAT_0000_2dfd = DAT_0000_2dfd - 1;
LAB_f000_81b2:
          DAT_0000_2df8 = DAT_0000_2df8 + 1;
        }
        goto LAB_f000_81b6;
      }
      local_3 = 0xfe;
      DAT_0000_2e88 = -4;
      DAT_0000_2dfd = 0;
      DAT_0000_2e80 = 1;
    }
    else if (DAT_0000_2e88 == -5) {
      if (DAT_0000_2d53 == '\0') {
        DAT_0000_2dfd = DAT_0000_2dfd - 1;
        local_3 = 0xfb;
      }
      else {
        if (((undefined1 *)&DAT_0000_2dd6)[DAT_0000_2df8] != '\0') {
          local_3 = ((undefined1 *)&DAT_0000_2dd6)[DAT_0000_2df8];
          goto LAB_f000_81b2;
        }
        local_3 = DAT_0000_2e85 + 0x21;
        DAT_0000_2e85 = DAT_0000_2e85 + 1;
        if (0x5f < DAT_0000_2e85) {
          local_3 = 0xfd;
        }
      }
LAB_f000_81b6:
      DAT_0000_2d53 = DAT_0000_2d53 + '\x01';
    }
    else if ((DAT_0000_2e88 == -3) || (DAT_0000_2e88 == -0xb)) {
      local_3 = DAT_0000_2e82;
    }
    else if (DAT_0000_2e88 == -6) {
      local_3 = 0xfa;
    }
    else if (DAT_0000_2e88 == -4) {
      local_3 = DAT_0000_2e85;
    }
    else if (DAT_0000_2e88 == -0xf) {
      bVar1 = DAT_0000_2dfd - 1;
      if (DAT_0000_2d53 == '\0') {
        local_3 = 0xf1;
        DAT_0000_2dfd = bVar1;
      }
      else if (DAT_0000_2d53 == '\x01') {
        DAT_0000_2df8 = *(char *)(DAT_0000_2df7 + 0x2954) + 2;
        DAT_0000_2df6 = DAT_0000_2df7;
        DAT_0000_2e81 = '\0';
        DAT_0000_2dfd = bVar1;
      }
      else if (DAT_0000_2df8 == 0) {
        local_3 = -DAT_0000_2e81;
      }
      else {
        DAT_0000_2e81 = DAT_0000_2e81 + *(char *)(DAT_0000_2df6 + 0x2954);
        local_3 = *(byte *)(DAT_0000_2df6 + 0x2954);
        DAT_0000_2df6 = DAT_0000_2df6 + 1;
        DAT_0000_2dfd = bVar1;
        if (0x7f < DAT_0000_2df6) {
          DAT_0000_2df6 = 0;
        }
      }
      DAT_0000_2d53 = DAT_0000_2d53 + '\x01';
      DAT_0000_2df8 = DAT_0000_2df8 - 1;
    }
    else if (DAT_0000_2e88 == -7) {
      local_3 = 0xf9;
    }
LAB_f000_8142:
    DAT_0000_2dfd = DAT_0000_2dfd + 1;
    goto LAB_f000_83b8;
  }
  DAT_0000_2dfd = DAT_0000_2dfd + 1;
  if (DAT_0000_2dfd < 5) goto LAB_f000_83b8;
  out(0x202,0);
  if (DAT_0000_2e88 == -6) {
    if (DAT_0000_2e82 == 0x20) {
      DAT_0000_2dfd = 0;
      DAT_0000_2dd4 = '\0';
      if (DAT_0000_2e80 == 0) {
        DAT_0000_2e88 = -5;
        DAT_0000_2df8 = 1;
      }
      else {
        DAT_0000_2e80 = DAT_0000_2e80 + 1;
        if (DAT_0000_2e80 < 0xb) {
          DAT_0000_2e88 = -2;
          DAT_0000_2df8 = 0;
        }
        else {
          DAT_0000_2e80 = 0;
        }
      }
    }
    else {
      DAT_0000_2dd4 = '\x01';
      DAT_0000_2dfd = 0x65;
    }
    DAT_0000_2e85 = 0;
LAB_f000_8341:
    bVar1 = in(0xf816);
    bVar1 = bVar1 & 0xfd;
    uVar2 = 0xf816;
  }
  else {
    if (DAT_0000_2e88 == -5) {
      DAT_0000_2dfd = 0xb;
LAB_f000_8358:
      DAT_0000_2dd4 = '\x01';
      goto LAB_f000_8341;
    }
    if (DAT_0000_2e88 == -2) {
      DAT_0000_2dfd = 0x33;
      goto LAB_f000_8358;
    }
    if (DAT_0000_2e88 == -4) {
      DAT_0000_2e88 = -0xd;
      DAT_0000_2dd4 = '\x01';
      DAT_0000_2dfe = '\x01';
      DAT_0000_2dfd = 0x1f;
      goto LAB_f000_8341;
    }
    if (DAT_0000_2e88 == -0xf) {
      DAT_0000_2dfd = 0xb;
      DAT_0000_2e88 = -0x10;
      goto LAB_f000_8358;
    }
    if (DAT_0000_2e88 == -7) {
      DAT_0000_2e88 = -0xd;
    }
    bVar1 = 0x35;
    uVar2 = 0xf812;
  }
  out(uVar2,bVar1);
  bVar1 = 0;
  uVar2 = 0xf810;
LAB_f000_83c8:
  out(uVar2,bVar1);
  out(0xf800,0x26);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F83DA_isr_FE_bus_receive f7ff:03ea */
undefined4 __cdecl16near F_F83DA_isr_FE_bus_receive(void)
{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  undefined2 in_AX;
  undefined2 in_DX;
  uVar1 = in(0xf810);
  ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] = uVar1;
  bVar2 = in(0xf812);
  if ((bVar2 & 0x38) != 0) {
    out(0xf812,0x35);
    DAT_0000_2e83 = DAT_0000_2e87;
    if (DAT_0000_2e88 == -0x10) {
      DAT_0000_2e88 = -0xf;
      DAT_0000_2dfd = '\0';
      DAT_0000_2dd4 = '\0';
    }
    ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e87] = 0;
  }
  out(0xf800,0x26);
  DAT_0000_2e81 = DAT_0000_2e81 + ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83];
  if (DAT_0000_2dd4 != '\0') {
    DAT_0000_2dfd = DAT_0000_2dfd + '\x01';
  }
  if (((DAT_0000_2e83 == DAT_0000_2e87) && (DAT_0000_2e86 == 0xff)) &&
     (((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] != '\0')) {
    DAT_0000_2e81 = '\0';
    DAT_0000_2dfd = '3';
    DAT_0000_2dd4 = '\x01';
    if ((((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == -6) && (DAT_0000_2e88 != -0xc)) {
      DAT_0000_2e85 = 0;
      DAT_0000_2df8 = 0;
      DAT_0000_2df6 = '\0';
      if (DAT_0000_2e82 == ' ') {
        DAT_0000_2e88 = -6;
LAB_f000_84b9:
        DAT_0000_2dfd = '\0';
        DAT_0000_2dd4 = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      else if (DAT_0000_2e80 == '\0') {
        DAT_0000_2e88 = -0xb;
      }
      else {
        DAT_0000_2e88 = -3;
      }
    }
    else if (DAT_0000_2e88 == -0xd) {
      if (((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == DAT_0000_2e82) {
        if (DAT_0000_2df7 == DAT_0000_2d52) {
          DAT_0000_2e88 = -4;
        }
        else {
          DAT_0000_2e88 = -0xf;
        }
        DAT_0000_2e80 = '\x01';
        DAT_0000_2dfe = '\0';
        goto LAB_f000_84b9;
      }
      if (((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == -0xf) {
        DAT_0000_2e88 = -0xc;
        DAT_0000_2e80 = '\x01';
      }
      else if ((0x7f < (byte)((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83]) &&
              (DAT_0000_2dfe != '\0')) {
        DAT_0000_2dfd = '\x01';
        goto LAB_f000_87f0;
      }
      DAT_0000_2dfe = '\0';
    }
    else if (DAT_0000_2e88 == -3) {
      if (((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == DAT_0000_2e82) {
        if (DAT_0000_2df6 != DAT_0000_2e82) {
          DAT_0000_2df6 = DAT_0000_2e82;
          goto LAB_f000_84b9;
        }
      }
      else if (((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == -2) {
LAB_f000_85a3:
        DAT_0000_2e88 = -0xd;
      }
      else if (DAT_0000_2df6 != DAT_0000_2e82) {
        DAT_0000_2e85 = ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83];
      }
    }
    else if (DAT_0000_2e88 == -0xb) {
      if ((((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == -5) && (DAT_0000_2df8 != 0xfd)) {
        DAT_0000_2df8 = 0xfb;
      }
      else if ((DAT_0000_2df8 == 0xfb) &&
              (DAT_0000_2df8 = 0, ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == DAT_0000_2e82)) {
        DAT_0000_2dfd = '\0';
        DAT_0000_2dd4 = '\0';
        DAT_0000_2df8 = 0xfd;
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      if (((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == -3) {
        DAT_0000_2e88 = -3;
        DAT_0000_2e80 = '\x01';
      }
    }
    else if (DAT_0000_2e88 == -5) {
      DAT_0000_2dfd = '\0';
      DAT_0000_2dd4 = '\0';
      if (DAT_0000_2e85 == 0) {
        if (*(char *)(DAT_0000_2df8 + 0x29d5) != ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83])
        goto LAB_f000_8698;
      }
      else if ((uint)(byte)((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == DAT_0000_2e85 + 0x20) {
        ((undefined1 *)&DAT_0000_2dd6)[DAT_0000_2df8] =
             ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83];
        DAT_0000_2df8 = DAT_0000_2df8 + 1;
        ((undefined1 *)&DAT_0000_2dd6)[DAT_0000_2df8] = 0;
      }
      else {
LAB_f000_8698:
        DAT_0000_2e88 = -6;
      }
    }
    else if (DAT_0000_2e88 == -0x10) {
      DAT_0000_2e88 = -0xf;
      DAT_0000_2dfd = '\0';
      DAT_0000_2dd4 = '\0';
    }
    else if (DAT_0000_2e88 == -0xc) {
      DAT_0000_2dfa = ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] + '\x01';
      DAT_0000_2e86 = ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83];
      DAT_0000_2e81 = ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83];
    }
    else if (DAT_0000_2e88 == -0xe) {
      if ((((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] == -0xf) && (DAT_0000_2d53 != -0xc)) {
        DAT_0000_2d53 = -0xf;
      }
      else if (DAT_0000_2d53 == -0xf) {
        DAT_0000_2d53 = -0xc;
        DAT_0000_2dfa = ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] + '\x01';
      }
      else {
        if (DAT_0000_2d53 != -0xc) {
          if (((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] != DAT_0000_2e82) goto LAB_f000_85a3;
          if (DAT_0000_2df7 == DAT_0000_2d52) {
            DAT_0000_2e88 = -4;
          }
          else {
            DAT_0000_2e88 = -0xf;
          }
          goto LAB_f000_84b9;
        }
        if (DAT_0000_2dfa == '\0') {
          DAT_0000_2e86 = 0xff;
          DAT_0000_2e83 = DAT_0000_2e87;
          DAT_0000_2e81 = '\0';
          ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e87] = 0;
          DAT_0000_2d53 = '\0';
        }
        DAT_0000_2dfa = DAT_0000_2dfa + -1;
      }
    }
    else if (DAT_0000_2e88 == -2) {
      DAT_0000_2dfd = '\0';
      DAT_0000_2dd4 = '\0';
      DAT_0000_2e85 = ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83];
      if (((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83] !=
          ((undefined1 *)&DAT_0000_2dd6)[DAT_0000_2df8]) {
        DAT_0000_2e88 = -6;
        DAT_0000_2e85 = 0;
        DAT_0000_2df6 = '\0';
      }
    }
  }
LAB_f000_87f0:
  if (DAT_0000_2e86 < 0x41) {
    if (DAT_0000_2dfa == '\0') {
      if ((DAT_0000_2e81 == '\0') && (3 < DAT_0000_2dfb)) {
        DAT_0000_2e87 = DAT_0000_2e83;
        DAT_0000_2e88 = -0xe;
      }
      else {
        DAT_0000_2dfd = '\0';
        DAT_0000_2e88 = -7;
        DAT_0000_2dd4 = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      DAT_0000_2e86 = 0xff;
      DAT_0000_2e83 = DAT_0000_2e87;
      DAT_0000_2e81 = '\0';
      ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e87] = 0;
    }
  }
  else {
    if (DAT_0000_2e86 == 0xff) goto LAB_f000_888a;
    if (DAT_0000_2dfa == '\0') {
      DAT_0000_2e86 = 0xff;
      DAT_0000_2e83 = DAT_0000_2e87;
      DAT_0000_2e81 = '\0';
      ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e87] = 0;
      DAT_0000_2e88 = -0xe;
    }
  }
  DAT_0000_2dfa = DAT_0000_2dfa + -1;
LAB_f000_888a:
  if (DAT_0000_2e86 < 0x41) {
    if (DAT_0000_2e83 < DAT_0000_2dfc) {
      cVar3 = -DAT_0000_2e83;
    }
    else {
      cVar3 = -0x80 - DAT_0000_2e83;
    }
    DAT_0000_2dfb = DAT_0000_2dfc + cVar3;
    if (DAT_0000_2dfb == 0) {
      DAT_0000_2dfb = 0x7f;
    }
    if (DAT_0000_2dfb < 3) {
      DAT_0000_2e81 = DAT_0000_2e81 - ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2e83];
    }
    else {
      DAT_0000_2e83 = DAT_0000_2e83 + 1;
      if (DAT_0000_2e83 == 0x80) {
        DAT_0000_2e83 = 0;
      }
    }
  }
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F88E8_bus_send_8 f88e:0008 */
void __cdecl16far
F_F88E8_bus_send_8(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)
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
  F_F7F4A_bus_queue(8,(undefined1 *)CONCAT22(unaff_SS,&local_a));
  return;
}

/* ==== F_F893D_bus_send_4 f893:000d */
void __cdecl16far F_F893D_bus_send_4(undefined1 param_1,undefined1 param_2)
{
  undefined2 unaff_SS;
  undefined1 local_8;
  undefined1 local_7;
  undefined1 local_5;
  local_7 = param_1;
  local_5 = param_2;
  F_F7F4A_bus_queue(4,(undefined1 *)CONCAT22(unaff_SS,&local_8));
  return;
}

/* ==== F_F897A_bus_send_2 f897:000a */
void __cdecl16far F_F897A_bus_send_2(undefined1 param_1)
{
  undefined2 unaff_SS;
  undefined1 local_6;
  undefined1 local_5;
  local_5 = param_1;
  F_F7F4A_bus_queue(2,(undefined1 *)CONCAT22(unaff_SS,&local_6));
  return;
}

/* ==== F_F89AB_bus_init f89a:000b */
byte __cdecl16far F_F89AB_bus_init(char param_1)
{
  byte bVar1;
  DAT_0000_2e82 = param_1;
  DAT_0000_2e85 = 1;
  out(0xffe9,0x40);
  DAT_0000_2e83 = 0;
  DAT_0000_2df6 = 0;
  DAT_0000_2dfc = 0;
  DAT_0000_2e87 = 0;
  DAT_0000_2df7 = 0;
  DAT_0000_2d52 = 0;
  DAT_0000_2e86 = 0xff;
  in(0xf810);
  DAT_0000_2e88 = 0xfa;
  DAT_0000_2dfd = param_1 != ' ';
  if (DAT_0000_2dfd) {
    out(0x202,0);
  }
  else {
    out(0x202,1);
  }
  DAT_0000_2dd4 = DAT_0000_2dfd;
  out(0xf814,0x4e);
  out(0xf812,0x35);
  uRam000003e4 = 6;
  uRam000003e6 = 0xf804;
  uRam000003f8 = 10;
  uRam000003fa = 0xf83d;
  bVar1 = in(0xf816);
  out(0xf816,bVar1 & 0xfd);
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0xbf);
  bVar1 = in(0xf802);
  out(0xf802,bVar1 & 0xfd);
  return bVar1 & 0xfd;
}

/* ==== F_F8A78_bus_get_message f8a7:0008 */
undefined2 __cdecl16far F_F8A78_bus_get_message(undefined4 param_1)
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
  local_4 = F_F8B89_bus_is_empty();
  uVar2 = CONCAT11(extraout_AH,local_4);
  iVar4 = (int)param_1;
  uVar5 = (undefined2)((ulong)param_1 >> 0x10);
  if (local_4 == 0) {
    local_4 = ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2dfc];
    while ((local_3 < local_4 && (DAT_0000_2dfc != DAT_0000_2e87))) {
      DAT_0000_2dfc = DAT_0000_2dfc + 1;
      if (DAT_0000_2dfc == 0x80) {
        DAT_0000_2dfc = 0;
      }
      *(undefined1 *)(iVar4 + (uint)local_3) = ((undefined1 *)&DAT_0000_2e00)[DAT_0000_2dfc];
      local_3 = local_3 + 1;
    }
    iVar1 = (uint)extraout_AH << 8;
    DAT_0000_2dfc = DAT_0000_2dfc + 1;
    if (DAT_0000_2dfc == 0x80) {
      DAT_0000_2dfc = 0;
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

/* ==== F_F8B89_bus_is_empty f8b8:0009 */
undefined1 __cdecl16far F_F8B89_bus_is_empty(void)
{
  undefined1 local_3;
  local_3 = 0xff;
  if (DAT_0000_2dfc != DAT_0000_2e87) {
    local_3 = 0;
  }
  return local_3;
}

/* ==== F_F8BAD_itoa f8ba:000d */
char * __cdecl16far F_F8BAD_itoa(uint param_1,char *param_2)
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

/* ==== F_F8BE8_strcpy f8ba:0048 */
char * __cdecl16far F_F8BE8_strcpy(char *param_1,char *param_2)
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

/* ==== F_F8C14_lmul f8ba:0074 */
undefined4 __stdcall16far F_F8C14_lmul(uint param_1,int param_2)
{
  uint in_AX;
  int in_DX;
  return CONCAT22((int)((ulong)in_AX * (ulong)param_1 >> 0x10) + in_DX * param_1 + in_AX * param_2,
                  (int)((ulong)in_AX * (ulong)param_1));
}

/* ==== F_F8C5A_ldiv f8ba:00ba */
uint __stdcall16far F_F8C5A_ldiv(uint param_1,int param_2)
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
    uVar5 = F_F8E54();
    uVar1 = (uint)uVar5;
  }
  if (uVar2 != 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}

/* ==== F_F8CA4 f8ba:0104 */
void __stdcall16far F_F8CA4(void)
{
  int in_AX;
  int in_DX;
  if (in_DX < 0) {
    in_DX = -(uint)(in_AX != 0) - in_DX;
  }
  if (in_DX != 0) {
    F_F8E54();
  }
  return;
}

/* ==== F_F8CEF f8ba:014f */
uint __stdcall16far F_F8CEF(uint param_1,int param_2)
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
    uVar2 = F_F8E54();
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}

/* ==== F_F8D15 f8ba:0175 */
void __stdcall16far F_F8D15(undefined2 param_1,int param_2)
{
  int in_DX;
  if ((in_DX != 0) || (param_2 == 0)) {
    F_F8E54();
  }
  return;
}

/* ==== F_F8E54 f8ba:02b4 */
ulong __cdecl16near F_F8E54(void)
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

/* ==== F_F8E88_strlen f8ba:02e8 */
int __cdecl16far F_F8E88_strlen(char *param_1)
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

/* ==== F_F8E9D_memset f8ba:02fd */
undefined2 * __cdecl16far F_F8E9D_memset(undefined2 *param_1,undefined1 param_2,uint param_3)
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

/* ==== F_F8EBC f8ba:031c */
void __cdecl16near F_F8EBC(void)
{
  F_F8FEA();
  do {
                      } while( true );
}

/* ==== F_F8EC7_start f8ba:0327 */
void __cdecl16far F_F8EC7_start(void)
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
  DAT_0000_407e = 0xf8ba;
  DAT_0000_407c = 0x8ed9;
  F_F23C7_cpu_init();
  DAT_0000_407e = 0xf223;
  DAT_0000_407c = 0x8ede;
  F_F26E9_scsi_init();
  out(0x224,9);
  out(0x100,1);
  DAT_0000_407e = 0xf26e;
  uVar9 = 0xf993;
  DAT_0000_407c = 0x8ef3;
  F_F993E_copy_initial_data();
  DAT_0000_167e = 0;
  DAT_0000_1690 = (undefined1 *)0x2c80;
  DAT_0000_168e = 0x1000;
  puVar8 = (undefined2 *)&DAT_0000_0402;
  for (iVar3 = 0xcad; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar1 = puVar8;
    puVar8 = puVar8 + 1;
    *puVar1 = 0;
  }
  DAT_0000_407e = 0x8f24;
  F_F8FAB();
  if ((DAT_0000_168e & 0xfffe) < 0x40) {
    pcVar5 = (char *)s_Invalid_stack_size_0000_1698;
    uVar4 = 0x15;
    puVar8 = (undefined2 *)(undefined1 *)0x3c80;
  }
  else {
    puVar8 = (undefined2 *)&DAT_0000_407e;
    DAT_0000_407e = 0;
    DAT_0000_1682 = 0x408;
    DAT_0000_1680 = 0;
    uVar6 = DAT_0000_1696 - 0x407;
    if (DAT_0000_1696 + 1U < 0x408 || uVar6 == 0) {
      pcVar5 = (char *)s_Insufficient_memory_0000_16ad;
      uVar4 = 0x16;
    }
    else {
      uVar4 = 4;
      DAT_0000_1684 = uVar6 * 0x10;
      DAT_0000_1686 = uVar6 >> 0xc;
      pcVar5 = (char *)0x0;
      DAT_0000_407e = 0xf993;
      DAT_0000_407c = 0x8f7e;
      DAT_0000_407e = F_F9118_call_main();
      DAT_0000_407c = 0xf911;
      uVar9 = 0xf919;
      DAT_0000_407a = 0x8f84;
      F_F9198();
      puVar8 = (undefined2 *)&DAT_0000_407e;
    }
  }
  while( true ) {
    *(undefined2 *)((int)puVar8 + -2) = 1;
    *(undefined2 *)((int)puVar8 + -4) = uVar4;
    *(undefined2 *)((int)puVar8 + -6) = 0x40;
    *(undefined2 *)((int)puVar8 + -8) = pcVar5;
    *(undefined2 *)((int)puVar8 + -10) = uVar9;
    uVar9 = 0xf9ea;
    *(undefined2 *)((int)puVar8 + -0xc) = 0x8f90;
    puVar2 = (undefined1 *)
             F_F9EA6((undefined1 *)*(undefined2 *)((int)puVar8 + -8),
                     *(undefined2 *)((int)puVar8 + -6),*(int *)((int)puVar8 + -4),
                     *(int *)((int)puVar8 + -2));
    uVar4 = *(undefined2 *)((int)puVar8 + -8);
    puVar7 = (undefined1 *)((int)puVar8 + (-4 - (int)puVar2));
    if ((puVar2 <= (undefined1 *)((int)puVar8 + -4)) && (DAT_0000_1690 <= puVar7)) break;
    pcVar5 = (char *)s_____STACK_OVERFLOW_____0000_16c3;
    uVar4 = 0x19;
    puVar8 = (undefined2 *)((int)puVar8 + -4);
  }
  *(undefined2 *)(puVar7 + -2) = *(undefined2 *)((int)puVar8 + -6);
  *(undefined2 *)(puVar7 + -4) = uVar4;
  return;
}

/* ==== F_F8FAB f8ba:040b */
void __cdecl16near F_F8FAB(void)
{
  return;
}

/* ==== F_F8FEA f8ba:044a */
void __cdecl16far F_F8FEA(void)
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
    F_F9EA6((char *)s_Warning__memory_at_addr_0_modifi_0000_16de,0x40,0x43,0);
  }
  return;
}

/* ==== F_F900C f8ba:046c */
void __cdecl16far
F_F900C(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 *param_4,uint param_5)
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

/* ==== F_F902D f8ba:048d */
undefined2 __cdecl16far F_F902D(void)
{
  return 3;
}

/* ==== F_F9035 f8ba:0495 */
undefined2 __cdecl16far F_F9035(void)
{
  return 0;
}

/* ==== F_F9040 f8ba:04a0 */
void __cdecl16near F_F9040(void)
{
  do {
                      } while( true );
}

/* ==== F_F9046_strncpy f8ba:04a6 */
char * __cdecl16far F_F9046_strncpy(char *param_1,char *param_2,uint param_3)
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

/* ==== F_F907D_memcpy f8ba:04dd */
undefined2 * __cdecl16far F_F907D_memcpy(undefined2 *param_1,undefined2 *param_2,uint param_3)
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

/* ==== F_F90BF f8ba:051f */
void __cdecl16far F_F90BF(void)
{
  F_F9EA6((undefined1 *)(undefined2 *)&DAT_0000_040c,0xf8ba,0x22,1);
  F_F90FF();
  return;
}

/* ==== F_F90FF f90d:002f */
void __cdecl16far F_F90FF(void)
{
  F_F9EA6((undefined1 *)(undefined2 *)&DAT_0000_040c,0xf90d,0x22,1);
  return;
}

/* ==== F_F9118_call_main f911:0008 */
void __cdecl16far F_F9118_call_main(void)
{
  DAT_0000_3024 = 1;
  DAT_0000_3026 = 0;
  DAT_0000_3054 = (undefined2 *)&DAT_0000_3054;
  DAT_0000_3056 = 0x40;
  DAT_0000_305a = (undefined2 *)&DAT_0000_3054;
  DAT_0000_305c = 0x40;
  DAT_0000_2f39 = 0;
  DAT_0000_2f38 = 5;
  DAT_0000_2f45 = 1;
  DAT_0000_2f44 = 6;
  DAT_0000_2f51 = 2;
  DAT_0000_2f50 = 6;
  DAT_0000_2f5d = 3;
  DAT_0000_2f5c = 7;
  DAT_0000_2f69 = 4;
  DAT_0000_2f68 = 6;
  DAT_0000_2e8c = 0;
  DAT_0000_2e8e = 0;
  F_F2196_main();
  F_F9198();
  return;
}

/* ==== F_F9198 f919:0008 */
void __cdecl16far F_F9198(void)
{
  int iVar1;
  undefined2 *puVar2;
  F_F991F();
  iVar1 = 0;
  puVar2 = (undefined2 *)0x2b2e;
  do {
    if ((*(byte *)(puVar2 + 5) & 3) != 0) {
      F_F91D0((undefined2 *)CONCAT22(0x40,puVar2));
    }
    puVar2 = puVar2 + 6;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x14);
  F_F8EBC();
  return;
}

/* ==== F_F91D0 f91d:0000 */
undefined2 __cdecl16far F_F91D0(undefined2 *param_1)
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
      uVar3 = F_F9848(param_1);
    }
    if ((*(byte *)(puVar2 + 5) & 8) != 0) {
      F_F9451(puVar2[3],puVar2[4]);
      *(byte *)(puVar2 + 5) = *(byte *)(puVar2 + 5) & 0xf7;
    }
    iVar1 = F_F926A();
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

/* ==== F_F926A f926:000a */
undefined2 __cdecl16far F_F926A(void)
{
  return 0;
}

/* ==== F_F926E f926:000e */
int __cdecl16far F_F926E(uint param_1,uint param_2)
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

/* ==== F_F928E f926:002e */
uint __cdecl16far F_F928E(uint param_1)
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

/* ==== F_F92B8 f926:0058 */
int __cdecl16far F_F92B8(uint param_1)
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
    uVar11 = (undefined2)((ulong)_DAT_0000_305a >> 0x10);
    puVar10 = (uint *)_DAT_0000_305a;
    local_a = _DAT_0000_305a;
    if (DAT_0000_305e == '\0') {
      do {
        puVar1 = (uint *)*puVar10;
        uVar8 = puVar10[1];
        local_6 = (uint *)CONCAT22(uVar8,puVar1);
        if (uVar4 <= puVar1[2]) {
          uVar11 = (undefined2)((ulong)local_a >> 0x10);
          if (uVar3 + 3 < puVar1[2]) {
            lVar12 = (ulong)uVar4 * 6;
            uVar3 = F_F926E((uint)puVar1,uVar8);
            uVar3 = F_F928E(uVar3);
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
          _DAT_0000_305a = local_a;
          uVar3 = F_F926E((uint)puVar1,uVar8);
          uVar3 = F_F928E(uVar3);
          return uVar3 + 6;
        }
        iVar5 = F_F926E((uint)puVar1,uVar8);
        uVar7 = uVar8;
        iVar6 = F_F926E((uint)DAT_0000_305a,DAT_0000_305c);
        if ((uVar7 == uVar8) && (iVar5 == iVar6)) {
          uVar8 = 0x80;
          if (0x7f < uVar4) {
            uVar8 = uVar4;
          }
          uVar9 = (uint)((ulong)uVar8 * 6 >> 0x10);
          uVar7 = F_F97C8((uint)((ulong)uVar8 * 6));
          if ((uVar9 == 0xffff) && (uVar7 == 0xffff)) {
            return 0;
          }
          *(uint *)(uVar7 + 4) = uVar8;
          uVar8 = F_F926E(uVar7,uVar9);
          uVar8 = F_F928E(uVar8);
          F_F9451(uVar8 + 6,uVar9);
          local_6 = _DAT_0000_305a;
        }
        uVar11 = (undefined2)((ulong)local_6 >> 0x10);
        local_a = local_6;
        puVar10 = (uint *)local_6;
      } while( true );
    }
  }
  return 0;
}

/* ==== F_F9451 f926:01f1 */
void __cdecl16far F_F9451(uint param_1,uint param_2)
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
  uVar1 = F_F926E(param_1,param_2);
  uVar9 = in_DX - (uint)(uVar1 < 6);
  puVar2 = (uint *)F_F928E(uVar1 - 6);
  local_6 = (uint *)CONCAT22(uVar9,puVar2);
  local_a = _DAT_0000_305a;
  uVar1 = uVar9;
  do {
    uVar3 = F_F926E((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar4 = F_F926E((uint)(uint *)local_a,local_a._2_2_);
    if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
      uVar3 = F_F926E((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_F926E(*local_a,((uint *)local_a)[1]);
      if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_9587;
    }
    uVar3 = F_F926E((uint)(uint *)local_a,local_a._2_2_);
    uVar13 = uVar1;
    uVar4 = F_F926E(*local_a,((uint *)local_a)[1]);
    if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
      uVar3 = F_F926E((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_F926E((uint)(uint *)local_a,local_a._2_2_);
      if ((uVar1 < uVar13) || ((uVar13 == uVar1 && (uVar4 <= uVar3)))) {
LAB_f000_9587:
        lVar14 = (ulong)puVar2[2] * 6;
        uVar1 = F_F926E((uint)puVar2,uVar9);
        uVar3 = F_F928E(uVar1);
        uVar10 = (uint)((ulong)lVar14 >> 0x10);
        uVar3 = uVar3 + (int)lVar14;
        lVar14 = (ulong)((uint *)local_a)[2] * 6;
        uVar1 = F_F926E((uint)(uint *)local_a,local_a._2_2_);
        uVar4 = F_F928E(uVar1);
        uVar11 = (uint)((ulong)lVar14 >> 0x10);
        uVar4 = uVar4 + (int)lVar14;
        uVar1 = uVar11;
        uVar5 = F_F926E((uint)puVar2,uVar9);
        uVar13 = uVar1;
        uVar6 = F_F926E(uVar4,uVar11);
        if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
          uVar5 = F_F926E(uVar3,uVar10);
          uVar13 = uVar1;
          uVar6 = F_F926E(uVar4,uVar11);
          if (uVar1 < uVar13) {
            DAT_0000_305e = 1;
            return;
          }
          if ((uVar13 == uVar1) && (uVar6 < uVar5)) {
            DAT_0000_305e = 1;
            return;
          }
        }
        uVar5 = F_F926E((uint)puVar2,uVar9);
        uVar13 = uVar1;
        uVar6 = F_F926E(*local_a,((uint *)local_a)[1]);
        if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
          uVar5 = F_F926E(uVar3,uVar10);
          uVar13 = uVar1;
          uVar6 = F_F926E(*local_a,((uint *)local_a)[1]);
          if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 < uVar5)))) {
            DAT_0000_305e = 1;
            return;
          }
        }
        iVar7 = F_F926E((uint)puVar2,uVar9);
        uVar13 = uVar1;
        iVar8 = F_F926E(*local_a,((uint *)local_a)[1]);
        if ((uVar13 != uVar1) || (iVar7 != iVar8)) {
          uVar5 = F_F926E((uint)puVar2,uVar9);
          uVar13 = uVar1;
          uVar6 = F_F926E((uint)(uint *)local_a,local_a._2_2_);
          if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 <= uVar5)))) {
            uVar5 = F_F926E(uVar3,uVar10);
            uVar13 = uVar1;
            uVar6 = F_F926E(uVar4,uVar11);
            if (uVar13 <= uVar1) {
              if (uVar13 != uVar1) {
                _DAT_0000_305a = local_a;
                return;
              }
              if (uVar5 <= uVar6) {
                _DAT_0000_305a = local_a;
                return;
              }
            }
          }
          iVar7 = F_F926E(uVar3,uVar10);
          uVar3 = uVar1;
          iVar8 = F_F926E(*local_a,((uint *)local_a)[1]);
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
          iVar7 = F_F926E(uVar4,uVar11);
          uVar13 = uVar1;
          iVar8 = F_F926E((uint)puVar2,uVar9);
          if ((uVar13 == uVar1) && (iVar7 == iVar8)) {
            ((uint *)local_a)[2] = ((uint *)local_a)[2] + puVar2[2];
            uVar9 = puVar2[1];
            puVar2 = (uint *)*local_6;
          }
          *local_a = (uint)puVar2;
          ((uint *)local_a)[1] = uVar9;
        }
        _DAT_0000_305a = local_a;
        return;
      }
      uVar3 = F_F926E((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_F926E(*local_a,((uint *)local_a)[1]);
      if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_9587;
    }
    uVar1 = ((uint *)local_a)[1];
    local_a = (uint *)CONCAT22(uVar1,(uint *)*local_a);
  } while( true );
}

/* ==== F_F97C8 f97c:0008 */
uint __cdecl16far F_F97C8(uint param_1)
{
  uint uVar1;
  bool bVar2;
  uVar1 = DAT_0000_1680;
  if (param_1 != 0) {
    if ((DAT_0000_1686 == 0) && (DAT_0000_1684 < param_1)) {
      DAT_0000_301e = 0xc;
      uVar1 = 0xffff;
    }
    else {
      bVar2 = DAT_0000_1684 < param_1;
      DAT_0000_1684 = DAT_0000_1684 - param_1;
      DAT_0000_1686 = DAT_0000_1686 - (uint)bVar2;
      if (DAT_0000_1680 + param_1 < DAT_0000_1680) {
        DAT_0000_1682 = DAT_0000_1682 + 0x1000;
      }
      _DAT_0000_1680 = CONCAT22(DAT_0000_1682,DAT_0000_1680 + param_1);
    }
  }
  return uVar1;
}

/* ==== F_F9848 f984:0008 */
/* BRANCH LOST at F984:0082 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F9848(int *param_1)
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
    F_F98C8((int)*(char *)((int)piVar4 + 0xb),
            (undefined1 *)CONCAT22(piVar4[4],(undefined1 *)piVar4[3]),iVar1 - iVar2);
  }
  *(byte *)(piVar4 + 5) = *(byte *)(piVar4 + 5) | 0x20;
  return 0xffff;
}

/* ==== F_F98C8 f98c:0008 */
int __cdecl16far F_F98C8(undefined2 param_1,undefined1 *param_2,int param_3)
{
  undefined1 *puVar1;
  int iVar2;
  for (iVar2 = param_3; puVar1 = param_2, iVar2 != 0; iVar2 = iVar2 + -1) {
    param_2 = (undefined1 *)CONCAT22(param_2._2_2_,(undefined1 *)param_2 + 1);
    DAT_0000_040a = *puVar1;
  }
  return param_3;
}

/* ==== F_F98F2 f98c:0032 */
undefined2 __cdecl16far F_F98F2(undefined2 param_1,undefined2 param_2)
{
  int iVar1;
  if (DAT_0000_2f10 == 0x20) {
    return 1;
  }
  iVar1 = DAT_0000_2f10 * 4;
  DAT_0000_2f10 = DAT_0000_2f10 + 1;
  *(undefined2 *)(iVar1 + 0x2a90) = param_1;
  *(undefined2 *)(iVar1 + 0x2a92) = param_2;
  return 0;
}

/* ==== F_F991F f98f:002f */
void __cdecl16far F_F991F(void)
{
  undefined2 *puVar1;
  while (0 < DAT_0000_2f10) {
    DAT_0000_2f10 = DAT_0000_2f10 + -1;
    puVar1 = (undefined2 *)(DAT_0000_2f10 * 4 + 0x2a90);
    (*(code *)*puVar1)(0xf98f);
  }
  return;
}

/* ==== F_F993E_copy_initial_data f993:000e */
void __cdecl16far F_F993E_copy_initial_data(void)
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
  pcVar2 = (char *)F_F9035();
  local_12 = (char *)CONCAT22(in_DX,pcVar2);
  if (*local_12 != -1) {
    bVar1 = true;
    while (bVar1) {
      local_8 = local_12;
      local_12 = F_F9CD2(local_12,(int *)CONCAT22(unaff_SS,&local_e),
                         (char *)CONCAT22(unaff_SS,&local_3),(int *)CONCAT22(unaff_SS,&local_a));
      local_8 = local_12;
      if (local_3 == -0x7c) {
        F_F99E8((byte *)CONCAT22(local_c,local_e));
        local_12 = local_8;
      }
      else if (local_3 == -0x7a) {
        F_F9A35((byte *)CONCAT22(local_c,local_e));
        local_12 = local_8;
      }
      else if (local_3 == -1) {
        bVar1 = false;
      }
      else {
        F_F8EBC();
        local_12 = local_8;
      }
    }
  }
  return;
}

/* ==== F_F99E8 f993:00b8 */
void __cdecl16near F_F99E8(byte *param_1)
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
  F_F9C87(pbVar2 + 3,uVar3,CONCAT11(pbVar2[1],bVar1),(int *)CONCAT22(unaff_SS,&local_4),
          in_stack_00000006 - 3);
  return;
}

/* ==== F_F9A35 f993:0105 */
void __cdecl16near F_F9A35(byte *param_1)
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
  F_F9B28((char *)CONCAT22(uVar3,pbVar2 + 3),CONCAT11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
          (char *)CONCAT22(in_stack_0000000a,in_stack_00000008));
  return;
}

/* ==== F_F9A88 f993:0158 */
undefined1 * __cdecl16near F_F9A88(undefined1 *param_1)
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
  iVar2 = F_F902D();
  if (iVar2 != 3) {
    F_F8EBC();
  }
  puVar1 = (undefined1 *)param_1;
  param_1 = (undefined1 *)CONCAT22(param_1._2_2_,(undefined1 *)param_1 + 1);
  uVar3 = CONCAT11(puVar1[2],*param_1);
  puVar1 = puVar1 + 3;
  param_1 = (undefined1 *)CONCAT22(param_1._2_2_,puVar1);
  F_F9DEB(puVar1,param_1._2_2_,(uint *)CONCAT22(unaff_SS,&local_4),
          (uint *)CONCAT22(unaff_SS,&local_6),1);
  F_F9E0F(local_4,local_6,(int *)CONCAT22(unaff_SS,&local_a));
  bVar4 = CARRY2(local_a,uVar3);
  local_a = local_a + uVar3;
  local_8 = local_8 + bVar4;
  F_F9E37(local_a,local_8,(uint *)CONCAT22(unaff_SS,&local_4),(uint *)CONCAT22(unaff_SS,&local_6),1)
  ;
  F_F9D9C(local_4,local_6,(uint *)CONCAT22(unaff_SS,&param_1),1);
  return param_1;
}

/* ==== F_F9B28 f993:01f8 */
char * __cdecl16near
F_F9B28(char *param_1,undefined2 param_2,int *param_3,undefined2 param_4,char *param_5)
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
    DAT_0000_3060 = 0;
    _DAT_0000_3076 = &DAT_0000_3062;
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
        if (DAT_0000_3060 == 0x14) {
          F_F9C87((undefined1 *)&DAT_0000_3062,0x40,param_2,(int *)CONCAT22(param_4,param_3),0x14);
          DAT_0000_3060 = 0;
          _DAT_0000_3076 = &DAT_0000_3062;
        }
        pcVar3 = _DAT_0000_3076;
        param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
        _DAT_0000_3076 = (char *)CONCAT22(_DAT_0000_3078,DAT_0000_3076 + 1);
        *pcVar3 = *pcVar5;
        DAT_0000_3060 = DAT_0000_3060 + 1;
        iVar8 = iVar8 + -1;
      }
    }
    else {
      param_1 = (char *)CONCAT22(uVar7,pcVar4 + 4);
      for (iVar8 = 1; iVar8 <= CONCAT11(cVar2,cVar1); iVar8 = iVar8 + 1) {
        param_1 = F_F9B28(param_1,param_2,param_3,param_4,param_5);
      }
    }
  }
  if (0 < (int)DAT_0000_3060) {
    F_F9C87((undefined1 *)&DAT_0000_3062,0x40,param_2,(int *)CONCAT22(param_4,param_3),DAT_0000_3060
           );
    DAT_0000_3060 = 0;
    _DAT_0000_3076 = &DAT_0000_3062;
  }
  return param_1;
}

/* ==== F_F9C87 f993:0357 */
void __cdecl16near
F_F9C87(undefined2 param_1,undefined2 param_2,undefined2 param_3,int *param_4,uint param_5)
{
  undefined2 *puVar1;
  undefined2 unaff_SS;
  undefined2 *local_6;
  undefined2 local_4;
  puVar1 = (undefined2 *)*param_4;
  F_F9DEB(param_1,param_2,(undefined2 *)CONCAT22(unaff_SS,&local_4),
          (undefined2 **)CONCAT22(unaff_SS,&local_6),1);
  F_F900C(local_4,local_6,param_3,puVar1,param_5);
  *param_4 = (int)puVar1 + param_5;
  return;
}

/* ==== F_F9CD2 f993:03a2 */
char * __cdecl16near F_F9CD2(char *param_1,int *param_2,char *param_3,int *param_4)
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
        param_1 = F_F9A88(param_1);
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

/* ==== F_F9D9C f993:046c */
void __cdecl16near F_F9D9C(uint param_1,uint param_2,uint *param_3,int param_4)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  if (param_4 == 0) {
    if (param_1 != 0x40) {
      F_F8EBC();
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

/* ==== F_F9DEB f993:04bb */
void __cdecl16near
F_F9DEB(undefined2 param_1,undefined2 param_2,undefined2 *param_3,undefined2 *param_4,int param_5)
{
  if (param_5 == 0) {
    param_2 = 0x40;
  }
  *param_3 = param_2;
  *param_4 = param_1;
  return;
}

/* ==== F_F9E0F f993:04df */
void __cdecl16near F_F9E0F(uint param_1,uint param_2,int *param_3)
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

/* ==== F_F9E37 f993:0507 */
void __cdecl16near F_F9E37(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)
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

/* ==== F_F9E82 f993:0552 */
/* BRANCH LOST at F993:056F (other way: sub ax, ax) */
undefined2 __cdecl16near F_F9E82(void)
{
  F_F902D();
  return 1;
}

/* ==== F_F9EA6 f9ea:0006 */
void __cdecl16far F_F9EA6(undefined1 *param_1,undefined2 param_2,int param_3,int param_4)
{
  F_F98C8(2,(undefined1 *)CONCAT22(param_2,param_1),param_3);
  if (param_4 != 0) {
    F_F8EBC();
  }
  return;
}
