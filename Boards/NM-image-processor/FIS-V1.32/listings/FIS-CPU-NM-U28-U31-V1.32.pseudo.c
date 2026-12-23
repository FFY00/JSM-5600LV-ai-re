/* FIS CPU V1.32, NM board U28 + U31. C-like text made by Ghidra 12.2, with names from ../tools/names.txt.
   A reading aid only: not compilable. The listing (.asm) is the reference.
   Names: F_<linear address>_<name>. DAT_0000_18b4_reg_00_new is offset 14B4 in the data segment (0040).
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
    F_F8A78_bus_get_message(&DAT_0000_182a_message);
    bVar8 = true;
    pcVar6 = (char *)0x3e;
    iVar5 = 0x48;
    do {
      if (iVar5 == 0) break;
      iVar5 = iVar5 + -1;
      pcVar1 = pcVar6;
      pcVar6 = pcVar6 + 1;
      bVar8 = DAT_0000_182a_message == *pcVar1;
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
            F_F1ECB_msg_1E10(&DAT_0000_182a_message);
            break;
          case 0xf016f:
            F_F06C3_msg_1E80_gun_bias_adj(&DAT_0000_182a_message);
            break;
          case 0xf017b:
            F_F06F2_msg_1E81(&DAT_0000_182a_message);
            break;
          case 0xf0187:
            F_F0721_msg_1E82(&DAT_0000_182a_message);
            break;
          case 0xf0193:
            F_F0750_msg_1E83(&DAT_0000_182a_message);
            break;
          case 0xf019f:
            F_F077F_msg_1E84_OL_WD(&DAT_0000_182a_message);
            break;
          case 0xf01ab:
            F_F07C0_msg_1E85_ZsensorOff(&DAT_0000_182a_message);
            break;
          case 0xf01b7:
            F_F07F6_msg_1E86_VideoOff(&DAT_0000_182a_message);
            break;
          case 0xf01c3:
            F_F082C_msg_1E87_Zsensor_A_D(&DAT_0000_182a_message);
            break;
          case 0xf01cf:
            F_F0862_msg_1E8E(&DAT_0000_182a_message);
            break;
          case 0xf01db:
            F_F0881_msg_1E8F(&DAT_0000_182a_message);
          }
        }
        break;
      case 0xf01e7:
        if (DAT_0000_182b < 0xb) {
                              switch(DAT_0000_182b) {
          case 0:
            F_F0A97_msg_1F00_wd(&DAT_0000_182a_message);
            break;
          case 1:
            F_F08A0_msg_1F01(&DAT_0000_182a_message);
            break;
          case 3:
            F_F0987_msg_1F03(&DAT_0000_182a_message);
            break;
          case 6:
            F_F0922_msg_1F06(&DAT_0000_182a_message);
            break;
          case 10:
            F_F08E1_msg_1F0A(&DAT_0000_182a_message);
          }
        }
        break;
      case 0xf024e:
        F_F529E_set_reg_65_FineShiftMode((uint)(DAT_0000_182b != 0xff));
        F_F5D36_mark_something_new();
        break;
      case 0xf026c:
        F_F079E_msg_3F_WdZsensor(&DAT_0000_182a_message);
        break;
      case 0xf0278:
        F_F0B77_msg_40_HT(&DAT_0000_182a_message);
        break;
      case 0xf0284:
        F_F11EA_msg_41_AGC(&DAT_0000_182a_message);
        break;
      case 0xf0290:
        F_F0BBF_msg_42_evac_request(&DAT_0000_182a_message);
        break;
      case 0xf029c:
        F_F0C5F_msg_43_VentPermission(&DAT_0000_182a_message);
        break;
      case 0xf02a8:
        F_F0C97_msg_44_vacuum_mode(&DAT_0000_182a_message);
        break;
      case 0xf02b4:
        F_F0D33_msg_45_AlcEvacPermission(&DAT_0000_182a_message);
        break;
      case 0xf02c0:
        F_F0D6B_msg_46_AlcVentPermission(&DAT_0000_182a_message);
        break;
      case 0xf02cc:
        F_F0DE7_msg_47_BeamBlank(&DAT_0000_182a_message);
        break;
      case 0xf02d8:
        F_F0E2F_msg_48_OLCL_RESET(&DAT_0000_182a_message);
        break;
      case 0xf02e4:
        F_F0E84_msg_49_OLWobb(&DAT_0000_182a_message);
        break;
      case 0xf02f0:
        F_F0ECC_msg_4A_DFC(&DAT_0000_182a_message);
        break;
      case 0xf02fc:
        F_F0F14_msg_4B_ScanSpeed(&DAT_0000_182a_message);
        break;
      case 0xf0308:
        F_F0F4D_msg_4D_AfcWobb(&DAT_0000_182a_message);
        break;
      case 0xf0314:
        F_F0F95_msg_4E_Rrd(&DAT_0000_182a_message);
        break;
      case 0xf0320:
        F_F0FDD_msg_4F_image_signal(&DAT_0000_182a_message);
        break;
      case 0xf032c:
        F_F1043_msg_50_Polarity(&DAT_0000_182a_message);
        break;
      case 0xf0338:
        F_F10A7_msg_51_GainFilter(&DAT_0000_182a_message);
        break;
      case 0xf0344:
        F_F1112_msg_52_ACB(&DAT_0000_182a_message);
        break;
      case 0xf0350:
        F_F11A2_msg_53_AFD(&DAT_0000_182a_message);
        break;
      case 0xf035c:
        F_F115A_msg_54_ASD(&DAT_0000_182a_message);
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
        F_F1BCD_msg_59_BcxLsp(&DAT_0000_182a_message);
        break;
      case 0xf0396:
        F_F10CA_msg_5C_Polarity(&DAT_0000_182a_message);
        break;
      case 0xf03a2:
        F_F1232_msg_5E_PHOTO_AUTO(&DAT_0000_182a_message);
        break;
      case 0xf03ae:
        F_F127A_msg_5F_ACCV_AUTO(&DAT_0000_182a_message);
        break;
      case 0xf03ba:
        F_F0DA3_msg_61_FilaLamp(&DAT_0000_182a_message);
        break;
      case 0xf03c6:
        F_F0DC5_msg_62_LoadCurr(&DAT_0000_182a_message);
        break;
      case 0xf03d2:
        F_F0ACB_msg_63_vacuum_status(&DAT_0000_182a_message);
        break;
      case 0xf03de:
        F_F0B33_msg_64_evac_fault(&DAT_0000_182a_message);
        break;
      case 0xf03ea:
        F_F0B55_msg_65_evac_switches(&DAT_0000_182a_message);
        break;
      case 0xf03f6:
        iVar5 = F_F7D60_is_meter_on();
        if (iVar5 != 0) {
          F_F7DD6_msg_61_meter_bars(DAT_0000_182b,DAT_0000_182c);
        }
        break;
      case 0xf0414:
        F_F0B11_msg_67_airlock_status(&DAT_0000_182a_message);
        break;
      case 0xf0420:
        F_F1F84_msg_68_MagRatio(&DAT_0000_182a_message);
        break;
      case 0xf042c:
        F_F302B_msg_6B_line_profile(&DAT_0000_182a_message);
        break;
      case 0xf0439:
        if (DAT_0000_182b - 8 < 5) {
                              F_F2B89_msg_6E_lv_tables(&DAT_0000_182a_message);
        }
        break;
      case 0xf0468:
        F_F159F_msg_70_PRD_PHOTO(&DAT_0000_182a_message);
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
            F_F15E7_msg_7100_lv(&DAT_0000_182a_message);
            break;
          case 0xf04c4:
            F_F180B_msg_7101_SearchStatus(&DAT_0000_182a_message);
            break;
          case 0xf04d0:
            F_F1634_msg_7102_Orifice(&DAT_0000_182a_message);
            break;
          case 0xf04dc:
            F_F16BF_msg_7185_AutoPressure(&DAT_0000_182a_message);
            break;
          case 0xf04e8:
            F_F1669_msg_7186_ValvePosition(&DAT_0000_182a_message);
            break;
          case 0xf04f4:
            F_F168B_msg_7107_lv_pressure(&DAT_0000_182a_message);
            break;
          case 0xf0500:
            F_F16DE_msg_7108_ArrivalPressure(&DAT_0000_182a_message);
            break;
          case 0xf050c:
            F_F16FD_msg_7109_ValveLockStatus(&DAT_0000_182a_message);
            break;
          case 0xf0518:
            F_F1720_msg_710A_SearchError();
            break;
          case 0xf051f:
            F_F1736_msg_710B_ValveErr(&DAT_0000_182a_message);
            break;
          case 0xf052b:
            F_F1755_msg_7142_LvValveAdjMode(&DAT_0000_182a_message);
            break;
          case 0xf0537:
            F_F178C_msg_7143_LvMonMode(&DAT_0000_182a_message);
            break;
          case 0xf0543:
            F_F17C3_msg_71C1_lv_table(&DAT_0000_182a_message);
            break;
          case 0xf054f:
            F_F17F5_msg_71CF_LvTableEnd();
          }
        }
        break;
      case 0xf0556:
        F_F1AE2_msg_72_scan(&DAT_0000_182a_message);
        break;
      case 0xf0562:
        F_F1C04_msg_73_PcdMode(&DAT_0000_182a_message);
        break;
      case 0xf056e:
        F_F1C5E_msg_74_VsitfStatus(&DAT_0000_182a_message);
        break;
      case 0xf057a:
        F_F1CA0_msg_75(&DAT_0000_182a_message);
        break;
      case 0xf0586:
        F_F1D39_msg_77(&DAT_0000_182a_message);
        break;
      case 0xf0592:
        F_F1E82_msg_78_CRU_TSLD_HS_SHIC_StageTyp(&DAT_0000_182a_message);
        break;
      case 0xf059e:
        F_F12C2_msg_80_accv(&DAT_0000_182a_message);
        break;
      case 0xf05aa:
        F_F12FC_msg_81_Fila(&DAT_0000_182a_message);
        break;
      case 0xf05b6:
        F_F131E_msg_82_GunBiasC(&DAT_0000_182a_message);
        break;
      case 0xf05c2:
        F_F1340_msg_83_GunBiasF(&DAT_0000_182a_message);
        break;
      case 0xf05ce:
        F_F1362_msg_84_GunAlinXT(&DAT_0000_182a_message);
        break;
      case 0xf05da:
        F_F13A6_msg_85_GunAlinXS(&DAT_0000_182a_message);
        break;
      case 0xf05e6:
        F_F1384_msg_86_GunAlinYT(&DAT_0000_182a_message);
        break;
      case 0xf05f2:
        F_F13C8_msg_87_GunAlinYS(&DAT_0000_182a_message);
        break;
      case 0xf05fe:
        F_F1430_msg_88_spot_size(&DAT_0000_182a_message);
        break;
      case 0xf060a:
        F_F1464_msg_89_OLC(&DAT_0000_182a_message);
        break;
      case 0xf0616:
        F_F14A4_msg_8A_StigX(&DAT_0000_182a_message);
        break;
      case 0xf0622:
        F_F14C3_msg_8B_StigY(&DAT_0000_182a_message);
        break;
      case 0xf062e:
        F_F14E2_msg_8C_DFCLevel(&DAT_0000_182a_message);
        break;
      case 0xf063a:
        F_F13EA_msg_8D_mag(&DAT_0000_182a_message);
        break;
      case 0xf0645:
        F_F0A59_msg_8E_FineShiftX(&DAT_0000_182a_message);
        break;
      case 0xf0650:
        F_F0A78_msg_8F_FineShiftY(&DAT_0000_182a_message);
        break;
      case 0xf065b:
        F_F09F6_msg_90_AfcCurr(&DAT_0000_182a_message);
        break;
      case 0xf0666:
        F_F0A15_msg_91_AfcAlinX(&DAT_0000_182a_message);
        break;
      case 0xf0671:
        F_F0A37_msg_92_AfcAlinY(&DAT_0000_182a_message);
        break;
      case 0xf067c:
        F_F1580_msg_94_Scan_rotation(&DAT_0000_182a_message);
        break;
      case 0xf0687:
        F_F1504_msg_95_Cont(&DAT_0000_182a_message);
        break;
      case 0xf0692:
        F_F1523_msg_96_Brt(&DAT_0000_182a_message);
        break;
      case 0xf069d:
        F_F1542_msg_97_ShadowLevel(&DAT_0000_182a_message);
        break;
      case 0xf06a8:
        F_F1561_msg_98_Suppress(&DAT_0000_182a_message);
        break;
      case 0xf06b3:
        F_F1840_msg_EF_version(&DAT_0000_182a_message);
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
  F_F5669_set_reg_B0(CONCAT11(*(undefined1 *)((int)param_1 + 2),*(undefined1 *)((int)param_1 + 3)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F06F2_msg_1E81 f000:06f2 */
void __cdecl16far F_F06F2_msg_1E81(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F5688_set_reg_B1(CONCAT11(*(undefined1 *)((int)param_1 + 2),*(undefined1 *)((int)param_1 + 3)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0721_msg_1E82 f000:0721 */
void __cdecl16far F_F0721_msg_1E82(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F56A7_set_reg_B2(CONCAT11(*(undefined1 *)((int)param_1 + 2),*(undefined1 *)((int)param_1 + 3)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0750_msg_1E83 f000:0750 */
void __cdecl16far F_F0750_msg_1E83(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F56C6_set_reg_B3(CONCAT11(*(undefined1 *)((int)param_1 + 2),*(undefined1 *)((int)param_1 + 3)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F077F_msg_1E84_OL_WD f000:077f */
void __cdecl16far F_F077F_msg_1E84_OL_WD(undefined4 param_1)
{
  F_F56E5_set_reg_B4_OL_WD(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F079E_msg_3F_WdZsensor f000:079e */
void __cdecl16far F_F079E_msg_3F_WdZsensor(undefined4 param_1)
{
  F_F5780_set_reg_BD_WdZsensor((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F07C0_msg_1E85_ZsensorOff f000:07c0 */
void __cdecl16far F_F07C0_msg_1E85_ZsensorOff(undefined4 param_1)
{
  byte bVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  bVar1 = *(byte *)((int)param_1 + 3);
  if (*(char *)((int)param_1 + 2) == '\0') {
    F_F5704_set_reg_B5_ZsensorOff((uint)bVar1);
  }
  else {
    F_F5723_set_reg_B6_ZsensorGain((uint)bVar1);
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F07F6_msg_1E86_VideoOff f000:07f6 */
void __cdecl16far F_F07F6_msg_1E86_VideoOff(undefined4 param_1)
{
  byte bVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  bVar1 = *(byte *)((int)param_1 + 3);
  if (*(char *)((int)param_1 + 2) == '\0') {
    F_F5742_set_reg_B7_VideoOff((uint)bVar1);
  }
  else {
    F_F5761_set_reg_B8_VideoGain((uint)bVar1);
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F082C_msg_1E87_Zsensor_A_D f000:082c */
void __cdecl16far F_F082C_msg_1E87_Zsensor_A_D(undefined4 param_1)
{
  byte bVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  bVar1 = *(byte *)((int)param_1 + 3);
  if (*(char *)((int)param_1 + 2) == '\0') {
    F_F579F_set_reg_B9_Zsensor_A_D((uint)bVar1);
  }
  else {
    F_F57BE_set_reg_BA_Video_A_D((uint)bVar1);
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0862_msg_1E8E f000:0862 */
void __cdecl16far F_F0862_msg_1E8E(undefined4 param_1)
{
  F_F57DD_set_reg_BB(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0881_msg_1E8F f000:0881 */
void __cdecl16far F_F0881_msg_1E8F(undefined4 param_1)
{
  F_F57FC_set_reg_BC(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F08A0_msg_1F01 f000:08a0 */
void __cdecl16far F_F08A0_msg_1F01(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  F_F5514_set_reg_A2((uint)*(byte *)(iVar1 + 5));
  F_F5533_set_reg_A3((uint)*(byte *)(iVar1 + 7));
  F_F54F5_set_reg_A0((uint)*(byte *)(iVar1 + 3));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F08E1_msg_1F0A f000:08e1 */
void __cdecl16far F_F08E1_msg_1F0A(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  F_F5571_set_reg_AE((uint)*(byte *)(iVar1 + 5));
  F_F5590_set_reg_AF((uint)*(byte *)(iVar1 + 7));
  F_F5552_set_reg_AC((uint)*(byte *)(iVar1 + 3));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0922_msg_1F06 f000:0922 */
void __cdecl16far F_F0922_msg_1F06(undefined4 param_1)
{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined2 uVar4;
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  bVar1 = *(byte *)(iVar3 + 3);
  bVar2 = *(byte *)(iVar3 + 3);
  F_F55CE_set_reg_A6(*(undefined2 *)(iVar3 + 0x44));
  F_F55ED_set_reg_A7(*(undefined2 *)(iVar3 + 0x46));
  F_F55AF_set_reg_A4((uint)(byte)((bVar1 & 0xf) * '\b' + (char)((int)(uint)bVar2 >> 4)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0987_msg_1F03 f000:0987 */
void __cdecl16far F_F0987_msg_1F03(undefined4 param_1)
{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined2 uVar4;
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  iVar3 = (int)param_1;
  bVar1 = *(byte *)(iVar3 + 3);
  bVar2 = *(byte *)(iVar3 + 3);
  F_F562B_set_reg_AA((uint)*(byte *)(iVar3 + 5));
  F_F564A_set_reg_AB((uint)*(byte *)(iVar3 + 7));
  F_F560C_set_reg_A8((uint)(byte)((bVar1 & 0xf) * '\x03' + (char)((int)(uint)bVar2 >> 4)));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F09F6_msg_90_AfcCurr f000:09f6 */
void __cdecl16far F_F09F6_msg_90_AfcCurr(undefined4 param_1)
{
  F_F52BD_set_reg_70_AfcCurr(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A15_msg_91_AfcAlinX f000:0a15 */
void __cdecl16far F_F0A15_msg_91_AfcAlinX(undefined4 param_1)
{
  F_F521D_set_reg_62_AfcAlinX((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A37_msg_92_AfcAlinY f000:0a37 */
void __cdecl16far F_F0A37_msg_92_AfcAlinY(undefined4 param_1)
{
  F_F5248_set_reg_63_AfcAlinY((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A59_msg_8E_FineShiftX f000:0a59 */
void __cdecl16far F_F0A59_msg_8E_FineShiftX(undefined4 param_1)
{
  F_F51C7_set_reg_60_FineShiftX(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A78_msg_8F_FineShiftY f000:0a78 */
void __cdecl16far F_F0A78_msg_8F_FineShiftY(undefined4 param_1)
{
  F_F51F2_set_reg_61_FineShiftY(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0A97_msg_1F00_wd f000:0a97 */
void __cdecl16far F_F0A97_msg_1F00_wd(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F50B7_set_reg_38_WD(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  F_F6CB3_photo_text(4,*(uint *)((int)param_1 + 0x42),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F0ACB_msg_63_vacuum_status f000:0acb */
void __cdecl16far F_F0ACB_msg_63_vacuum_status(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F4A97_set_reg_01_EvacSeq((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  if (*(char *)((int)param_1 + 1) == '\x05') {
    F_F6CB3_photo_text(10,0,(undefined1 *)0x0,0);
    F_F4B9B_set_shown_pressure(0);
  }
  return;
}

/* ==== F_F0B11_msg_67_airlock_status f000:0b11 */
void __cdecl16far F_F0B11_msg_67_airlock_status(undefined4 param_1)
{
  F_F4D01_set_reg_0F_AlcSeq((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0B33_msg_64_evac_fault f000:0b33 */
void __cdecl16far F_F0B33_msg_64_evac_fault(undefined4 param_1)
{
  F_F4AC2_set_reg_02_EvacErr((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0B55_msg_65_evac_switches f000:0b55 */
void __cdecl16far F_F0B55_msg_65_evac_switches(undefined4 param_1)
{
  F_F4AE1_set_reg_03_EvacAtt((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0B77_msg_40_HT f000:0b77 */
int __cdecl16far F_F0B77_msg_40_HT(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F4DC7_set_reg_10_HT((int)(uint)*(byte *)(iVar1 + 1) >> 2);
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
    F_F4D2C_set_reg_F6_EvacPermission((int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2);
    F_F5D36_mark_something_new();
  }
  else if (cVar1 == -0x80) {
    DAT_0000_1722_evac_answer_wait = 1;
    DAT_0000_040c_pc_alive = 0;
  }
  return;
}

/* ==== F_F0C0B_answer_evac_request f000:0c0b */
void __cdecl16far F_F0C0B_answer_evac_request(void)
{
  if (DAT_0000_040c_pc_alive == 1) {
    F_F4B00_set_reg_FB_EvacSwitch_ON();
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
  if (DAT_0000_040c_pc_alive == 1) {
    DAT_0000_040c_pc_alive = 0;
  }
  else {
    F_F1FC1_pc_watchdog_stop();
    F_F379F_bus_send_2_checked(0x77e1);
  }
  return;
}

/* ==== F_F0C5F_msg_43_VentPermission f000:0c5f */
void __cdecl16far F_F0C5F_msg_43_VentPermission(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    F_F4D4B_set_reg_F7_VentPermission((int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2);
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
      F_F4A78_set_reg_00_EvacMode((int)(uint)*(byte *)(iVar2 + 1) >> 2);
      F_F4B9B_set_shown_pressure(0);
      F_F5D36_mark_something_new();
      F_F6CB3_photo_text(10,0,(undefined1 *)0x0,0);
      F_F6CB3_photo_text(0x14,(int)(uint)*(byte *)(iVar2 + 1) >> 2,(undefined1 *)0x0,0);
    }
    else if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
      F_F4D6A_set_reg_F8_LvPermission((int)(*(byte *)(iVar2 + 1) & 0xf) >> 2);
      F_F5D36_mark_something_new();
    }
  }
  return;
}

/* ==== F_F0D33_msg_45_AlcEvacPermission f000:0d33 */
void __cdecl16far F_F0D33_msg_45_AlcEvacPermission(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    F_F4D89_set_reg_F9_AlcEvacPermission((int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0D6B_msg_46_AlcVentPermission f000:0d6b */
void __cdecl16far F_F0D6B_msg_46_AlcVentPermission(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == -0xe) || (cVar1 == -0xc)) {
    F_F4DA8_set_reg_FA_AlcVentPermission((int)(*(byte *)((int)param_1 + 1) & 0xf) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0DA3_msg_61_FilaLamp f000:0da3 */
void __cdecl16far F_F0DA3_msg_61_FilaLamp(undefined4 param_1)
{
  F_F4EA5_set_reg_16_FilaLamp((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0DC5_msg_62_LoadCurr f000:0dc5 */
void __cdecl16far F_F0DC5_msg_62_LoadCurr(undefined4 param_1)
{
  F_F4EC4_set_reg_15_LoadCurr((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F0DE7_msg_47_BeamBlank f000:0de7 */
int __cdecl16far F_F0DE7_msg_47_BeamBlank(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F4F9B_set_reg_24_BeamBlank((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0E2F_msg_48_OLCL_RESET f000:0e2f */
void __cdecl16far F_F0E2F_msg_48_OLCL_RESET(undefined4 param_1)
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
    F_F5017_set_reg_34_OLCL_RESET((int)uVar2 >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0E84_msg_49_OLWobb f000:0e84 */
int __cdecl16far F_F0E84_msg_49_OLWobb(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F508C_set_reg_37_OLWobb((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0ECC_msg_4A_DFC f000:0ecc */
int __cdecl16far F_F0ECC_msg_4A_DFC(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F5061_set_reg_36_DFC((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0F14_msg_4B_ScanSpeed f000:0f14 */
void __cdecl16far F_F0F14_msg_4B_ScanSpeed(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  if ((*(byte *)((int)param_1 + 1) & 0xf0) == 0x80) {
    F_F5133_set_reg_51_ScanSpeed(*(byte *)((int)param_1 + 1) & 0xf);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F0F4D_msg_4D_AfcWobb f000:0f4d */
int __cdecl16far F_F0F4D_msg_4D_AfcWobb(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F52E8_set_reg_71_AfcWobb((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F0F95_msg_4E_Rrd f000:0f95 */
int __cdecl16far F_F0F95_msg_4E_Rrd(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F517D_set_reg_53_Rrd((int)(uint)*(byte *)(iVar1 + 1) >> 2);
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
  F_F5351_set_reg_82_Ims(*(byte *)((int)param_1 + 1) & 0x1f);
  F_F5D36_mark_something_new();
  F_F6A50_out_210_bit7('\x01');
  F_F6CB3_photo_text(9,*(byte *)((int)param_1 + 1) & 0x1f,(undefined1 *)0x0,0);
  return;
}

/* ==== F_F1043_msg_50_Polarity f000:1043 */
int __cdecl16far F_F1043_msg_50_Polarity(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F5370_set_reg_83_Polarity((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      F_F5D36_mark_something_new();
      iVar1 = F_F6CB3_photo_text(0x15,(int)(uint)*(byte *)(iVar1 + 1) >> 2,(undefined1 *)0x0,0);
    }
  }
  return iVar1;
}

/* ==== F_F10A7_msg_51_GainFilter f000:10a7 */
void __cdecl16far F_F10A7_msg_51_GainFilter(undefined4 param_1)
{
  F_F5410_set_reg_87_GainFilter(*(byte *)((int)param_1 + 1) & 0xf);
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F10CA_msg_5C_Polarity f000:10ca */
int __cdecl16far F_F10CA_msg_5C_Polarity(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F53C6_set_reg_85_Polarity((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F1112_msg_52_ACB f000:1112 */
int __cdecl16far F_F1112_msg_52_ACB(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F543B_set_reg_90_ACB((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F115A_msg_54_ASD f000:115a */
int __cdecl16far F_F115A_msg_54_ASD(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F545A_set_reg_91_ASD((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F11A2_msg_53_AFD f000:11a2 */
int __cdecl16far F_F11A2_msg_53_AFD(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F5479_set_reg_92_AFD((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F11EA_msg_41_AGC f000:11ea */
int __cdecl16far F_F11EA_msg_41_AGC(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F5498_set_reg_93_AGC((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F1232_msg_5E_PHOTO_AUTO f000:1232 */
int __cdecl16far F_F1232_msg_5E_PHOTO_AUTO(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F54B7_set_reg_94_PHOTO_AUTO((int)(uint)*(byte *)(iVar1 + 1) >> 2);
      iVar1 = F_F5D36_mark_something_new();
    }
  }
  return iVar1;
}

/* ==== F_F127A_msg_5F_ACCV_AUTO f000:127a */
int __cdecl16far F_F127A_msg_5F_ACCV_AUTO(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F54D6_set_reg_95_ACCV_AUTO((int)(uint)*(byte *)(iVar1 + 1) >> 2);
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
  F_F4DE6_set_reg_11_Accv((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  F_F6CB3_photo_text(2,(uint)*(byte *)((int)param_1 + 1),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F12FC_msg_81_Fila f000:12fc */
void __cdecl16far F_F12FC_msg_81_Fila(undefined4 param_1)
{
  F_F4E05_set_reg_12_Fila((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F131E_msg_82_GunBiasC f000:131e */
void __cdecl16far F_F131E_msg_82_GunBiasC(undefined4 param_1)
{
  F_F4E4F_set_reg_13_GunBiasC((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1340_msg_83_GunBiasF f000:1340 */
void __cdecl16far F_F1340_msg_83_GunBiasF(undefined4 param_1)
{
  F_F4E7A_set_reg_14_GunBiasF((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1362_msg_84_GunAlinXT f000:1362 */
void __cdecl16far F_F1362_msg_84_GunAlinXT(undefined4 param_1)
{
  F_F4EEF_set_reg_20_GunAlinXT((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1384_msg_86_GunAlinYT f000:1384 */
void __cdecl16far F_F1384_msg_86_GunAlinYT(undefined4 param_1)
{
  F_F4F1A_set_reg_21_GunAlinYT((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F13A6_msg_85_GunAlinXS f000:13a6 */
void __cdecl16far F_F13A6_msg_85_GunAlinXS(undefined4 param_1)
{
  F_F4F45_set_reg_22_GunAlinXS((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F13C8_msg_87_GunAlinYS f000:13c8 */
void __cdecl16far F_F13C8_msg_87_GunAlinYS(undefined4 param_1)
{
  F_F4F70_set_reg_23_GunAlinYS((uint)*(byte *)((int)param_1 + 1));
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
  F_F5114_set_reg_50_Mag((uint)*(byte *)(iVar1 + 1));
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
  F_F4FBA_set_reg_30_CL(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  F_F6CB3_photo_text(5,*(uint *)((int)param_1 + 0x42),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F1464_msg_89_OLC f000:1464 */
void __cdecl16far F_F1464_msg_89_OLC(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(char *)(iVar1 + 1) == '\0') {
    F_F4FD9_set_reg_32_OLC(*(undefined2 *)(iVar1 + 0x42));
  }
  else if (*(char *)(iVar1 + 1) == '\x01') {
    F_F4FF8_set_reg_33_OLF(*(undefined2 *)(iVar1 + 0x42));
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F14A4_msg_8A_StigX f000:14a4 */
void __cdecl16far F_F14A4_msg_8A_StigX(undefined4 param_1)
{
  F_F50D6_set_reg_40_StigX(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F14C3_msg_8B_StigY f000:14c3 */
void __cdecl16far F_F14C3_msg_8B_StigY(undefined4 param_1)
{
  F_F50F5_set_reg_41_StigY(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F14E2_msg_8C_DFCLevel f000:14e2 */
void __cdecl16far F_F14E2_msg_8C_DFCLevel(undefined4 param_1)
{
  F_F5036_set_reg_35_DFCLevel((uint)*(byte *)((int)param_1 + 1));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1504_msg_95_Cont f000:1504 */
void __cdecl16far F_F1504_msg_95_Cont(undefined4 param_1)
{
  F_F5313_set_reg_80_Cont(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1523_msg_96_Brt f000:1523 */
void __cdecl16far F_F1523_msg_96_Brt(undefined4 param_1)
{
  F_F5332_set_reg_81_Brt(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1542_msg_97_ShadowLevel f000:1542 */
void __cdecl16far F_F1542_msg_97_ShadowLevel(undefined4 param_1)
{
  F_F539B_set_reg_84_ShadowLevel(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1561_msg_98_Suppress f000:1561 */
void __cdecl16far F_F1561_msg_98_Suppress(undefined4 param_1)
{
  F_F53F1_set_reg_86_Suppress(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1580_msg_94_Scan_rotation f000:1580 */
void __cdecl16far F_F1580_msg_94_Scan_rotation(undefined4 param_1)
{
  F_F5152_set_reg_52_Scan_rotation(*(undefined2 *)((int)param_1 + 0x48));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F159F_msg_70_PRD_PHOTO f000:159f */
int __cdecl16far F_F159F_msg_70_PRD_PHOTO(undefined4 param_1)
{
  int iVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(byte *)(iVar1 + 1) < 5) {
                        switch(*(byte *)(iVar1 + 1)) {
    case 2:
      F_F581B_set_reg_C0_PRD_PHOTO((int)(uint)*(byte *)(iVar1 + 1) >> 2);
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
    uVar2 = F_F4BAD_get_shown_pressure();
    F_F6CB3_photo_text(10,uVar2,puVar4,uVar5);
  }
  else if (cVar1 != '\x04') {
    return;
  }
  F_F4B1F_set_reg_04_PressureAdjMode(*(uint *)((int)param_1 + 0x42) >> 2);
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1634_msg_7102_Orifice f000:1634 */
void __cdecl16far F_F1634_msg_7102_Orifice(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 3);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F4B3E_set_reg_05_Orifice(*(uint *)((int)param_1 + 0x42) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F1669_msg_7186_ValvePosition f000:1669 */
void __cdecl16far F_F1669_msg_7186_ValvePosition(undefined4 param_1)
{
  F_F4BDB_set_reg_09_ValvePosition(*(uint *)((int)param_1 + 0x42) & 0xff);
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F168B_msg_7107_lv_pressure f000:168b */
void __cdecl16far F_F168B_msg_7107_lv_pressure(undefined4 param_1)
{
  undefined2 uVar1;
  uVar1 = (undefined2)((ulong)param_1 >> 0x10);
  F_F4B7C_set_reg_07_ManualPressure(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  F_F6CB3_photo_text(10,*(uint *)((int)param_1 + 0x42),(undefined1 *)0x0,0);
  return;
}

/* ==== F_F16BF_msg_7185_AutoPressure f000:16bf */
void __cdecl16far F_F16BF_msg_7185_AutoPressure(undefined4 param_1)
{
  F_F4C19_set_reg_0B_AutoPressure(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F16DE_msg_7108_ArrivalPressure f000:16de */
void __cdecl16far F_F16DE_msg_7108_ArrivalPressure(undefined4 param_1)
{
  F_F4B5D_set_reg_06_ArrivalPressure(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F16FD_msg_7109_ValveLockStatus f000:16fd */
void __cdecl16far F_F16FD_msg_7109_ValveLockStatus(undefined4 param_1)
{
  F_F4BBC_set_reg_08_ValveLockStatus(*(uint *)((int)param_1 + 0x42) & 0xf);
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1720_msg_710A_SearchError f000:1720 */
void __cdecl16far F_F1720_msg_710A_SearchError(void)
{
  F_F4C47_set_reg_0C_SearchError();
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1736_msg_710B_ValveErr f000:1736 */
void __cdecl16far F_F1736_msg_710B_ValveErr(undefined4 param_1)
{
  F_F4C66_set_reg_48_ValveErr(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1755_msg_7142_LvValveAdjMode f000:1755 */
void __cdecl16far F_F1755_msg_7142_LvValveAdjMode(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 2);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F4C85_set_reg_49_LvValveAdjMode((uint)(*(byte *)((int)param_1 + 2) >> 2));
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F178C_msg_7143_LvMonMode f000:178c */
void __cdecl16far F_F178C_msg_7143_LvMonMode(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 2);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F4CA4_set_reg_4A_LvMonMode((uint)(*(byte *)((int)param_1 + 2) >> 2));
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

/* ==== F_F17F5_msg_71CF_LvTableEnd f000:17f5 */
void __cdecl16far F_F17F5_msg_71CF_LvTableEnd(void)
{
  F_F4CC3_set_reg_4B_LvTableEnd();
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F180B_msg_7101_SearchStatus f000:180b */
void __cdecl16far F_F180B_msg_7101_SearchStatus(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 3);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F4BFA_set_reg_0A_SearchStatus(*(uint *)((int)param_1 + 0x42) >> 2);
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
      F_F59B5_set_reg_D4_BcxMode(*(uint *)(iVar3 + 0x42) >> 2);
      break;
    case 0xf1b3c:
      F_F59D1_set_reg_D5_BcxPosMode(*(byte *)(iVar3 + 3) & 0xf);
      break;
    case 0xf1b4e:
      F_F59ED_set_reg_D6_BcxCh(*(uint *)(iVar3 + 0x42) >> 2);
      break;
    case 0xf1b61:
      F_F5A09_set_reg_D7_BcxSignal(*(uint *)(iVar3 + 0x42) & 0xf);
      break;
    case 0xf1b73:
      F_F5A25_set_reg_D8_BcxTime(*(undefined2 *)(iVar3 + 0x42));
      break;
    case 0xf1b81:
      F_F5A41_set_reg_D3_BcxStatus(1);
      break;
    case 0xf1b8c:
      F_F5A79_set_reg_DA_BcxHorGain(*(undefined2 *)(iVar3 + 0x42));
      break;
    case 0xf1b9a:
      F_F5A95_set_reg_DB_BcxVertGain(*(undefined2 *)(iVar3 + 0x42));
      break;
    case 0xf1ba8:
      F_F5AB1_set_reg_DC_BcxHorOffset(*(undefined2 *)(iVar3 + 0x42));
      break;
    case 0xf1bb6:
      F_F5ACD_set_reg_DD_BcxVertOffset(*(undefined2 *)(iVar3 + 0x42));
    }
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1BCD_msg_59_BcxLsp f000:1bcd */
void __cdecl16far F_F1BCD_msg_59_BcxLsp(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((cVar1 == '\x02') || (cVar1 == '\x04')) {
    F_F5A5D_set_reg_D2_BcxLsp((int)(uint)*(byte *)((int)param_1 + 1) >> 2);
    F_F5D36_mark_something_new();
  }
  return;
}

/* ==== F_F1C04_msg_73_PcdMode f000:1c04 */
void __cdecl16far F_F1C04_msg_73_PcdMode(undefined4 param_1)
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
        F_F589D_set_reg_F3_PcdStatus(1);
      }
      else if (cVar1 == -0x11) {
        F_F58D5_set_reg_F4_PcdWarning(1);
      }
      goto LAB_f000_1c56;
    }
    uVar2 = 2;
  }
  F_F58B9_set_reg_F2_PcdMode(uVar2);
LAB_f000_1c56:
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1C5E_msg_74_VsitfStatus f000:1c5e */
void __cdecl16far F_F1C5E_msg_74_VsitfStatus(undefined4 param_1)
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
        F_F58F1_set_reg_F0_VsitfStatus(1);
      }
      goto LAB_f000_1c98;
    }
    uVar2 = 1;
  }
  F_F590D_set_reg_F1_VentLockMode(uVar2);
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
    F_F5945_set_reg_C3_EsitfExt(uVar2);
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
    F_F5999_set_reg_C6_EsitfErr();
    goto LAB_f000_1d0f;
  case 0xf1d04:
    F_F5929_set_reg_C2_EsitfStatus(1);
    goto LAB_f000_1d0f;
  }
  F_F5961_set_reg_C4_EsitfCh(uVar2);
LAB_f000_1d0f:
  if ((*(byte *)(iVar4 + 1) & 0xf0) == 0x20) {
    F_F597D_set_reg_C5_EsitfPort(*(byte *)(iVar4 + 1) & 0xf);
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
      F_F5AE9_set_reg_19_FilaMode((int)(uint)*(byte *)(iVar3 + 1) >> 2);
      break;
    case 0xf1db6:
      F_F5B28_set_reg_E9_VT1(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1dc9:
      F_F5B44_set_reg_EA_VT3(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1ddc:
      F_F5B60_set_reg_EB_ChamberPressure(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1def:
      F_F5B7C_set_reg_EC_GunPressure(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1e01:
      F_F5B98_set_reg_ED_SipMode(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1e13:
      F_F5BB4_set_reg_EE_SipPowerMode(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1e25:
      F_F5BD0_set_reg_EF_UHV_ProtectionMode(*(byte *)(iVar3 + 1) & 0xf);
      break;
    case 0xf1e37:
      F_F5B05_send_reg_19_answer();
      break;
    case 0xf1e3e:
      F_F5BEC_set_reg_25_EmpMode((int)(*(byte *)(iVar3 + 1) & 0xf) >> 2);
      break;
    case 0xf1e54:
      if (*(char *)(iVar3 + 2) == '\x02') {
        F_F4E05_set_reg_12_Fila((uint)*(byte *)(iVar3 + 3));
      }
      else {
        F_F4E30_set_reg_1A_Fila_D_A((uint)*(byte *)(iVar3 + 3));
      }
    }
  }
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1E82_msg_78_CRU_TSLD_HS_SHIC_StageTyp f000:1e82 */
void __cdecl16far F_F1E82_msg_78_CRU_TSLD_HS_SHIC_StageTyp(undefined4 param_1)
{
  char cVar1;
  undefined2 uVar2;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  cVar1 = *(char *)((int)param_1 + 1);
  if ((((cVar1 == -0x80) || (cVar1 == -0x7f)) || (cVar1 == -0x7e)) || (cVar1 == -0x7d)) {
    F_F5C08_set_reg_FC_CRU_TSLD_HS_SHIC_StageTyp(*(byte *)((int)param_1 + 1) & 0xf);
  }
  else if (cVar1 == -1) {
    F_F5C24_send_reg_78_answer();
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
      F_F5C66_set_reg_C7_AGB((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 1:
      goto override_jmp_f000_1eeb_case_6;
    case 2:
      F_F5C82_set_reg_C8_OLWD_AdjMode((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 3:
      F_F5C9E_set_reg_C9_AD_AdjMode((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 4:
      F_F5CBA_set_reg_CA_Zsensor_AdjMode((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 5:
      F_F5CD6_set_reg_CB_StigXWobbMode((int)(uint)*(byte *)(iVar1 + 3) >> 2);
      break;
    case 6:
      F_F5CF2_set_reg_CC_StigYWobbMode((int)(uint)*(byte *)(iVar1 + 3) >> 2);
    }
    iVar1 = F_F5D36_mark_something_new();
  }
override_jmp_f000_1eeb_case_6:
  return iVar1;
}

/* ==== F_F1F84_msg_68_MagRatio f000:1f84 */
void __cdecl16far F_F1F84_msg_68_MagRatio(undefined4 param_1)
{
  F_F51A8_set_reg_5E_MagRatio(*(undefined2 *)((int)param_1 + 0x42));
  F_F5D36_mark_something_new();
  return;
}

/* ==== F_F1FA3_pc_watchdog_start f000:1fa3 */
void __cdecl16far F_F1FA3_pc_watchdog_start(void)
{
  DAT_0000_1726_pc_watchdog_ticks = 0;
  DAT_0000_1724_pc_watchdog_on = 1;
  DAT_0000_040c_pc_alive = 0;
  return;
}

/* ==== F_F1FC1_pc_watchdog_stop f000:1fc1 */
void __cdecl16far F_F1FC1_pc_watchdog_stop(void)
{
  DAT_0000_1724_pc_watchdog_on = 0;
  return;
}

/* ==== F_F1FD3_set_required_nodes f000:1fd3 */
void __cdecl16near F_F1FD3_set_required_nodes(void)
{
  DAT_0000_2dd6_bus_nodes = 0x20;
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
  F_F610C_lut_hold();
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
  DAT_0000_1732_ticks_5ms = DAT_0000_1732_ticks_5ms + 1;
  if (DAT_0000_1732_ticks_5ms == 1) {
    DAT_0000_1732_ticks_5ms = 0;
    DAT_0000_1728_flag_5ms = 1;
  }
  DAT_0000_1734_ticks_250ms = DAT_0000_1734_ticks_250ms + 1;
  if (DAT_0000_1734_ticks_250ms == 0x32) {
    DAT_0000_1734_ticks_250ms = 0;
    DAT_0000_172a_flag_250ms = 1;
  }
  DAT_0000_1736_ticks_50ms = DAT_0000_1736_ticks_50ms + 1;
  if (DAT_0000_1736_ticks_50ms == 10) {
    DAT_0000_1736_ticks_50ms = 0;
    DAT_0000_172c_flag_50ms = 1;
  }
  if ((DAT_0000_1722_evac_answer_wait == 1) && (DAT_0000_1738_ticks_500ms = DAT_0000_1738_ticks_500ms + 1, DAT_0000_1738_ticks_500ms == 100)) {
    DAT_0000_1738_ticks_500ms = 0;
    DAT_0000_172e_flag_500ms = 1;
    DAT_0000_1722_evac_answer_wait = 0;
  }
  if ((DAT_0000_1724_pc_watchdog_on == 1) && (DAT_0000_1726_pc_watchdog_ticks = DAT_0000_1726_pc_watchdog_ticks + 1, DAT_0000_1726_pc_watchdog_ticks == 500)) {
    DAT_0000_1726_pc_watchdog_ticks = 0;
    DAT_0000_1730_flag_pc_silent = 1;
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
    if (DAT_0000_1728_flag_5ms == 1) {
      DAT_0000_1728_flag_5ms = 0;
    }
    if (DAT_0000_172a_flag_250ms == 1) {
      F_F67A1_freeze_pending_check();
      DAT_0000_172a_flag_250ms = 0;
    }
    if (DAT_0000_172c_flag_50ms == 1) {
      F_F6CB3_photo_text(1,0,(undefined1 *)0x0,0);
      DAT_0000_172c_flag_50ms = 0;
    }
    if (DAT_0000_172e_flag_500ms == 1) {
      F_F0C0B_answer_evac_request();
      DAT_0000_172e_flag_500ms = 0;
    }
    if (DAT_0000_1730_flag_pc_silent == 1) {
      F_F0C35_pc_watchdog_check();
      DAT_0000_1730_flag_pc_silent = 0;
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

/* ==== F_F2345_timer0_init f223:0115 */
undefined1 __cdecl16far F_F2345_timer0_init(void)
{
  out(0xf80e,0x36);
  out(0xf808,0);
  out(0xf808,0x60);
  return 0x60;
}

/* ==== F_F236F_timer1_init f223:013f */
undefined2 __cdecl16far F_F236F_timer1_init(void)
{
  out(0xf80e,0x76);
  out(0xf80a,0x20);
  out(0xf80a,0);
  return 0;
}

/* ==== F_F238F_timer2_init f223:015f */
undefined2 __cdecl16far F_F238F_timer2_init(void)
{
  out(0xf80e,0xb6);
  out(0xf80c,0x20);
  out(0xf80c,0);
  return 0;
}

/* ==== F_F23AF_timers_init f223:017f */
void __cdecl16far F_F23AF_timers_init(void)
{
  F_F2345_timer0_init();
  F_F236F_timer1_init();
  F_F238F_timer2_init();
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
    F_F245B_delay_unit();
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return;
}

/* ==== F_F2448_short_delay_unused f243:0018 */
void __cdecl16far F_F2448_short_delay_unused(int param_1)
{
  do {
    F_F25CB_short_delay_unit();
    param_1 = param_1 + -1;
  } while (param_1 != 0);
  return;
}

/* ==== F_F245B_delay_unit f243:002b */
void __cdecl16near F_F245B_delay_unit(void)
{
  return;
}

/* ==== F_F25CB_short_delay_unit f243:019b */
void __cdecl16near F_F25CB_short_delay_unit(void)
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

/* ==== F_F25FD_isr_unused_0 f243:01cd */
undefined4 __cdecl16near F_F25FD_isr_unused_0(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F2614_isr_unused_1 f243:01e4 */
undefined4 __cdecl16near F_F2614_isr_unused_1(void)
{
  undefined2 in_AX;
  undefined2 in_DX;
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F262B_isr_mask_int3_unused f243:01fb */
undefined4 __cdecl16near F_F262B_isr_mask_int3_unused(void)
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

/* ==== F_F2656_isr_unused_2 f243:0226 */
undefined4 __cdecl16near F_F2656_isr_unused_2(void)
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

/* ==== F_F268F_isr_unused_3 f243:025f */
undefined4 __cdecl16near F_F268F_isr_unused_3(void)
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
  F_F5865_set_reg_D0_V_BLK();
  F_F5D36_mark_something_new();
  out(0xf800,0x20);
  return CONCAT22(in_DX,in_AX);
}

/* ==== F_F26CD_empty_unused_1 f243:029d */
undefined2 __cdecl16near F_F26CD_empty_unused_1(void)
{
  undefined2 in_AX;
  return in_AX;
}

/* ==== F_F26DB_empty_unused_2 f243:02ab */
undefined2 __cdecl16near F_F26DB_empty_unused_2(void)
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
  DAT_0000_0484_scsi_command_waiting = param_1;
  return;
}

/* ==== F_F27EF_scsi_clear_selected f26e:010f */
void __cdecl16far F_F27EF_scsi_clear_selected(void)
{
  DAT_0000_0484_scsi_command_waiting = 0;
  return;
}

/* ==== F_F2800_scsi_is_selected f26e:0120 */
undefined1 __cdecl16far F_F2800_scsi_is_selected(void)
{
  return DAT_0000_0484_scsi_command_waiting;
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
    ((undefined1 *)&DAT_0000_18aa_scsi_command)[local_e] = uVar2;
    out(0x124,0xc0);
    do {
      bVar1 = in(0x12a);
    } while ((bVar1 & 0x40) != 0);
  }
  if ((DAT_0000_18aa_scsi_command & 0xe0) == 0xe0) {
    for (local_e = 6; local_e < 10; local_e = local_e + 1) {
      out(0x124,0xe0);
      do {
        bVar1 = in(0x12a);
      } while ((bVar1 & 0x40) == 0);
      uVar2 = in(0x136);
      ((undefined1 *)&DAT_0000_18aa_scsi_command)[local_e] = uVar2;
      out(0x124,0xc0);
      do {
        bVar1 = in(0x12a);
      } while ((bVar1 & 0x40) != 0);
    }
  }
  local_c = CONCAT11(DAT_0000_18ab,DAT_0000_18aa_scsi_command);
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
  out(0x136,DAT_0000_0485_scsi_status_byte);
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
  DAT_0000_0485_scsi_status_byte = param_1;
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
        DAT_0000_1e3e_lv_table_0 = 0;
        DAT_0000_2048_lv_table_1 = 0;
        DAT_0000_2252_lv_table_2 = 0;
        DAT_0000_245c_lv_table_3 = 0;
        DAT_0000_1d6c_lv_table_now = 0xff;
        uVar3 = 1;
      }
      F_F5881_set_reg_D1(uVar3);
      iVar1 = F_F5D36_mark_something_new();
      break;
    case 0xf2bfe:
      if (*(uint *)(iVar1 + 0x42) < 8) {
                            switch((undefined4)*(undefined2 *)(*(uint *)(iVar1 + 0x42) * 2 + 0x94)) {
        case 0xf2c24:
          DAT_0000_1e3e_lv_table_0 = 1;
          DAT_0000_1d6c_lv_table_now = 0;
          break;
        case 0xf2c39:
          DAT_0000_1d6c_lv_table_now = 0xff;
          return iVar1;
        case 0xf2c42:
          DAT_0000_2048_lv_table_1 = 1;
          DAT_0000_1d6c_lv_table_now = 1;
          break;
        case 0xf2c50:
          DAT_0000_2252_lv_table_2 = 1;
          DAT_0000_1d6c_lv_table_now = 2;
          break;
        case 0xf2c5e:
          DAT_0000_245c_lv_table_3 = 1;
          DAT_0000_1d6c_lv_table_now = 3;
        }
        DAT_0000_1d6e_lv_table_position = 0;
      }
      break;
    case 0xf2c6c:
      if (DAT_0000_1d6c_lv_table_now != 0xff) {
        *(undefined2 *)(DAT_0000_1d6c_lv_table_now * 0x20a + 0x1a40) = *(undefined2 *)(iVar1 + 0x42);
        *(undefined2 *)(DAT_0000_1d6c_lv_table_now * 0x20a + 0x1a42) = *(undefined2 *)(iVar1 + 0x44);
        iVar1 = *(int *)(iVar1 + 0x46);
        *(int *)(DAT_0000_1d6c_lv_table_now * 0x20a + 0x1a44) = iVar1;
      }
      break;
    case 0xf2cb5:
      if (DAT_0000_1d6c_lv_table_now != 0xff) {
        iVar1 = *(int *)(iVar1 + 0x42);
        *(int *)(DAT_0000_1d6c_lv_table_now * 0x20a + 0x1a46) = iVar1;
      }
      break;
    case 0xf2cd3:
      if ((DAT_0000_1d6c_lv_table_now != 0xff) && (DAT_0000_1d6e_lv_table_position < 0x100)) {
        iVar1 = *(int *)(iVar1 + 0x42);
        *(int *)(DAT_0000_1d6c_lv_table_now * 0x20a + DAT_0000_1d6e_lv_table_position * 2 + 0x1a48) = iVar1;
        DAT_0000_1d6e_lv_table_position = DAT_0000_1d6e_lv_table_position + 1;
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
      DAT_0000_040c_pc_alive = 1;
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

/* ==== F_F2FF8_line_profile_test_unused f2b8:0478 */
void __cdecl16far F_F2FF8_line_profile_test_unused(void)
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
  DAT_0000_1a50_reg_D9_new = 1;
  DAT_0000_1a51 = 0xd9;
  DAT_0000_1a52_reg_D9_value = CONCAT11(*(undefined1 *)(iVar1 + 1),*(undefined1 *)(iVar1 + 2));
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
    DAT_0000_1d70_dc_buffer = (int)cVar2;
  }
  else if (param_1._1_1_ == '\x01') {
    DAT_0000_1d70_dc_buffer = in(iVar1);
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
    out(iVar1,DAT_0000_1d72_dd_buffer);
  }
  else if (param_1._1_1_ == '\x01') {
    out(iVar1,CONCAT11(DAT_0000_1d73,DAT_0000_1d72_dd_buffer));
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
  DAT_0000_048c_first_poll = param_1;
  return;
}

/* ==== F_F361D_is_first_poll f2b8:0a9d */
undefined2 __cdecl16far F_F361D_is_first_poll(void)
{
  return DAT_0000_048c_first_poll;
}

/* ==== F_F362C_cdb_02_anything_new f2b8:0aac */
/* BRANCH LOST at F2B8:0AF5 (other way: sub ax, ax) */
void __cdecl16near F_F362C_cdb_02_anything_new(void)
{
  int iVar1;
  iVar1 = F_F361D_is_first_poll();
  if (iVar1 == 1) {
    DAT_0000_0488_sense_key = 6;
    DAT_0000_048a_sense_code = 0x29;
    F_F29B7_scsi_set_status(2);
    F_F360B_set_first_poll(0);
  }
  else {
    F_F5D47_is_something_new();
    DAT_0000_0488_sense_key = 9;
    DAT_0000_048a_sense_code = 0x80;
    F_F29B7_scsi_set_status(2);
  }
  return;
}

/* ==== F_F3683_cdb_03_request_sense f2b8:0b03 */
void __cdecl16near F_F3683_cdb_03_request_sense(byte param_1)
{
  DAT_0000_0490_sense_key_copy = (undefined1)DAT_0000_0488_sense_key;
  DAT_0000_049a_sense_code_copy = (undefined1)DAT_0000_048a_sense_code;
  F_F2A08_dma_setup(0,0x8e,0x40,(uint)param_1);
  F_F2B02_scsi_data_phase(0,(uint)param_1);
  F_F2B67_scsi_run_transfer();
  F_F29B7_scsi_set_status(0);
  DAT_0000_0488_sense_key = 0;
  DAT_0000_048a_sense_code = 0;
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
  uVar2 = F_F6B55_wait_queue_room(iVar1,in_DX);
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
            (CONCAT11(DAT_0000_1d84_c0_buffer_8,DAT_0000_1d85),CONCAT11(DAT_0000_1d86,DAT_0000_1d87),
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
      F_F7DB5_set_meter_wanted(1);
      iVar2 = F_F7D60_is_meter_on();
      if ((iVar2 == 0) && (iVar2 = F_F7DA6_get_meter_choice(), iVar2 == 1)) {
        F_F7D00_meter_show();
      }
    }
    else {
      F_F7DB5_set_meter_wanted(0);
      iVar2 = F_F7D60_is_meter_on();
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
      F_F7D6F_meter_select((uint)(byte)param_3);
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
  iVar2 = F_F583A_set_reg_C1_VideoPrinter((uint)(bVar1 & 1));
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
      DAT_0000_1e10_c8_answer = DAT_0000_1904_reg_20_new;
      DAT_0000_1e11 = DAT_0000_1905;
      DAT_0000_1e12 = DAT_0000_1906_reg_20_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1906_reg_20_value;
      break;
    case 0xf3e8d:
      DAT_0000_1e10_c8_answer = DAT_0000_1908_reg_21_new;
      DAT_0000_1e11 = DAT_0000_1909;
      DAT_0000_1e12 = DAT_0000_190a_reg_21_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_190a_reg_21_value;
      break;
    case 0xf3ea5:
      DAT_0000_1e10_c8_answer = DAT_0000_190c_reg_22_new;
      DAT_0000_1e11 = DAT_0000_190d;
      DAT_0000_1e12 = DAT_0000_190e_reg_22_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_190e_reg_22_value;
      break;
    case 0xf3ebd:
      DAT_0000_1e10_c8_answer = DAT_0000_1910_reg_23_new;
      DAT_0000_1e11 = DAT_0000_1911;
      DAT_0000_1e12 = DAT_0000_1912_reg_23_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1912_reg_23_value;
      break;
    case 0xf3ed5:
      DAT_0000_1e10_c8_answer = DAT_0000_1914_reg_24_new;
      DAT_0000_1e11 = DAT_0000_1915;
      DAT_0000_1e12 = DAT_0000_1916_reg_24_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1916_reg_24_value;
      break;
    case 0xf3eed:
      DAT_0000_1e10_c8_answer = DAT_0000_1ae0_reg_25_new;
      DAT_0000_1e11 = DAT_0000_1ae1;
      DAT_0000_1e12 = DAT_0000_1ae2_reg_25_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1ae2_reg_25_value;
      break;
    case 0xf3f05:
      DAT_0000_1e10_c8_answer = DAT_0000_1918_reg_30_new;
      DAT_0000_1e11 = DAT_0000_1919;
      DAT_0000_1e12 = DAT_0000_191a_reg_30_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_191a_reg_30_value;
      break;
    case 0xf3f1d:
      DAT_0000_1e10_c8_answer = DAT_0000_191c_reg_32_new;
      DAT_0000_1e11 = DAT_0000_191d;
      DAT_0000_1e12 = DAT_0000_191e_reg_32_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_191e_reg_32_value;
      break;
    case 0xf3f35:
      DAT_0000_1e10_c8_answer = DAT_0000_1920_reg_33_new;
      DAT_0000_1e11 = DAT_0000_1921;
      DAT_0000_1e12 = DAT_0000_1922_reg_33_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1922_reg_33_value;
      break;
    case 0xf3f4d:
      DAT_0000_1e10_c8_answer = DAT_0000_1924_reg_34_new;
      DAT_0000_1e11 = DAT_0000_1925;
      DAT_0000_1e12 = DAT_0000_1927;
      DAT_0000_1e13 = DAT_0000_1926_reg_34_value;
      break;
    case 0xf3f65:
      DAT_0000_1e10_c8_answer = DAT_0000_1928_reg_35_new;
      DAT_0000_1e11 = DAT_0000_1929;
      DAT_0000_1e12 = DAT_0000_192b;
      DAT_0000_1e13 = DAT_0000_192a_reg_35_value;
      break;
    case 0xf3f7d:
      DAT_0000_1e10_c8_answer = DAT_0000_192c_reg_36_new;
      DAT_0000_1e11 = DAT_0000_192d;
      DAT_0000_1e12 = DAT_0000_192f;
      DAT_0000_1e13 = DAT_0000_192e_reg_36_value;
      break;
    case 0xf3f95:
      DAT_0000_1e10_c8_answer = DAT_0000_1930_reg_37_new;
      DAT_0000_1e11 = DAT_0000_1931;
      DAT_0000_1e12 = DAT_0000_1933;
      DAT_0000_1e13 = DAT_0000_1932_reg_37_value;
      break;
    case 0xf3fad:
      DAT_0000_1e10_c8_answer = DAT_0000_1934_reg_38_new;
      DAT_0000_1e11 = DAT_0000_1935;
      DAT_0000_1e12 = DAT_0000_1937;
      DAT_0000_1e13 = DAT_0000_1936_reg_38_value;
      break;
    case 0xf3fc5:
      DAT_0000_1e10_c8_answer = DAT_0000_1938_reg_40_new;
      DAT_0000_1e11 = DAT_0000_1939;
      DAT_0000_1e12 = DAT_0000_193b;
      DAT_0000_1e13 = DAT_0000_193a_reg_40_value;
      break;
    case 0xf3fdd:
      DAT_0000_1e10_c8_answer = DAT_0000_193c_reg_41_new;
      DAT_0000_1e11 = DAT_0000_193d;
      DAT_0000_1e12 = DAT_0000_193f;
      DAT_0000_1e13 = DAT_0000_193e_reg_41_value;
      break;
    case 0xf3ff5:
      DAT_0000_1e10_c8_answer = DAT_0000_1940_reg_50_new;
      DAT_0000_1e11 = DAT_0000_1941;
      DAT_0000_1e12 = DAT_0000_1943;
      DAT_0000_1e13 = DAT_0000_1942_reg_50_value;
      break;
    case 0xf400d:
      DAT_0000_1e10_c8_answer = DAT_0000_1944_reg_51_new;
      DAT_0000_1e11 = DAT_0000_1945;
      DAT_0000_1e12 = DAT_0000_1947;
      DAT_0000_1e13 = DAT_0000_1946_reg_51_value;
      break;
    case 0xf4025:
      DAT_0000_1e10_c8_answer = DAT_0000_1948_reg_52_new;
      DAT_0000_1e11 = DAT_0000_1949;
      DAT_0000_1e12 = DAT_0000_194b;
      DAT_0000_1e13 = DAT_0000_194a_reg_52_value;
      break;
    case 0xf403d:
      DAT_0000_1e10_c8_answer = DAT_0000_194c_reg_53_new;
      DAT_0000_1e11 = DAT_0000_194d;
      DAT_0000_1e12 = DAT_0000_194f;
      DAT_0000_1e13 = DAT_0000_194e_reg_53_value;
      break;
    case 0xf4055:
      DAT_0000_1e10_c8_answer = DAT_0000_1950_reg_60_new;
      DAT_0000_1e11 = DAT_0000_1951;
      DAT_0000_1e12 = DAT_0000_1953;
      DAT_0000_1e13 = DAT_0000_1952_reg_60_value;
      break;
    case 0xf406d:
      DAT_0000_1e10_c8_answer = DAT_0000_1954_reg_61_new;
      DAT_0000_1e11 = DAT_0000_1955;
      DAT_0000_1e12 = DAT_0000_1957;
      DAT_0000_1e13 = DAT_0000_1956_reg_61_value;
      break;
    case 0xf4085:
      DAT_0000_1e10_c8_answer = DAT_0000_1958_reg_62_new;
      DAT_0000_1e11 = DAT_0000_1959;
      DAT_0000_1e12 = DAT_0000_195a_reg_62_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_195a_reg_62_value;
      break;
    case 0xf409d:
      DAT_0000_1e10_c8_answer = DAT_0000_195c_reg_63_new;
      DAT_0000_1e11 = DAT_0000_195d;
      DAT_0000_1e12 = DAT_0000_195e_reg_63_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_195e_reg_63_value;
      break;
    case 0xf40b5:
      DAT_0000_1e10_c8_answer = DAT_0000_1960_reg_64_new;
      DAT_0000_1e11 = DAT_0000_1961;
      DAT_0000_1e12 = DAT_0000_1962_reg_64_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1962_reg_64_value;
      break;
    case 0xf40cd:
      DAT_0000_1e10_c8_answer = DAT_0000_1964_reg_65_new;
      DAT_0000_1e11 = DAT_0000_1965;
      DAT_0000_1e12 = DAT_0000_1966_reg_65_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1966_reg_65_value;
      break;
    case 0xf40e5:
      DAT_0000_1e10_c8_answer = DAT_0000_1968_reg_70_new;
      DAT_0000_1e11 = DAT_0000_1969;
      DAT_0000_1e12 = DAT_0000_196a_reg_70_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_196a_reg_70_value;
      break;
    case 0xf40fd:
      DAT_0000_1e10_c8_answer = DAT_0000_196c_reg_71_new;
      DAT_0000_1e11 = DAT_0000_196d;
      DAT_0000_1e12 = DAT_0000_196e_reg_71_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_196e_reg_71_value;
      break;
    case 0xf4115:
      DAT_0000_1e10_c8_answer = DAT_0000_1970_reg_80_new;
      DAT_0000_1e11 = DAT_0000_1971;
      DAT_0000_1e12 = DAT_0000_1972_reg_80_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1972_reg_80_value;
      break;
    case 0xf412d:
      DAT_0000_1e10_c8_answer = DAT_0000_1974_reg_81_new;
      DAT_0000_1e11 = DAT_0000_1975;
      DAT_0000_1e12 = DAT_0000_1976_reg_81_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1976_reg_81_value;
      break;
    case 0xf4145:
      DAT_0000_1e10_c8_answer = DAT_0000_1978_reg_82_new;
      DAT_0000_1e11 = DAT_0000_1979;
      DAT_0000_1e12 = DAT_0000_197a_reg_82_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_197a_reg_82_value;
      break;
    case 0xf415c:
      DAT_0000_1e10_c8_answer = DAT_0000_197c_reg_83_new;
      DAT_0000_1e11 = DAT_0000_197d;
      DAT_0000_1e12 = DAT_0000_197e_reg_83_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_197e_reg_83_value;
      break;
    case 0xf4173:
      DAT_0000_1e10_c8_answer = DAT_0000_1980_reg_84_new;
      DAT_0000_1e11 = DAT_0000_1981;
      DAT_0000_1e12 = DAT_0000_1982_reg_84_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1982_reg_84_value;
      break;
    case 0xf418a:
      DAT_0000_1e10_c8_answer = DAT_0000_1984_reg_85_new;
      DAT_0000_1e11 = DAT_0000_1985;
      DAT_0000_1e12 = DAT_0000_1986_reg_85_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_1986_reg_85_value;
      break;
    case 0xf41a1:
      DAT_0000_1e10_c8_answer = DAT_0000_1988_reg_86_new;
      DAT_0000_1e11 = DAT_0000_1989;
      DAT_0000_1e12 = DAT_0000_198a_reg_86_value._1_1_;
      DAT_0000_1e13 = (undefined1)DAT_0000_198a_reg_86_value;
      break;
    case 0xf41b8:
      DAT_0000_1e10_c8_answer = DAT_0000_198c_reg_87_new;
      DAT_0000_1e11 = DAT_0000_198d;
      DAT_0000_1e12 = DAT_0000_198f;
      DAT_0000_1e13 = DAT_0000_198e_reg_87_value;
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
      DAT_0000_1e14_c6_answer = DAT_0000_18ec_reg_10_new;
      DAT_0000_1e15 = DAT_0000_18ed;
      DAT_0000_1e16 = DAT_0000_18ef;
      DAT_0000_1e17 = DAT_0000_18ee_reg_10_value;
      break;
    case 0xf424d:
      DAT_0000_1e14_c6_answer = DAT_0000_18f0_reg_11_new;
      DAT_0000_1e15 = DAT_0000_18f1;
      DAT_0000_1e16 = DAT_0000_18f3;
      DAT_0000_1e17 = DAT_0000_18f2_reg_11_value;
      break;
    case 0xf4265:
      DAT_0000_1e14_c6_answer = DAT_0000_18f4_reg_12_new;
      DAT_0000_1e15 = DAT_0000_18f5;
      DAT_0000_1e16 = DAT_0000_18f6_reg_12_value._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_18f6_reg_12_value;
      break;
    case 0xf427c:
      DAT_0000_1e14_c6_answer = DAT_0000_18f8_reg_13_new;
      DAT_0000_1e15 = DAT_0000_18f9;
      DAT_0000_1e16 = DAT_0000_18fa_reg_13_value._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_18fa_reg_13_value;
      break;
    case 0xf4293:
      DAT_0000_1e14_c6_answer = DAT_0000_18fc_reg_14_new;
      DAT_0000_1e15 = DAT_0000_18fd;
      DAT_0000_1e16 = DAT_0000_18fe_reg_14_value._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_18fe_reg_14_value;
      break;
    case 0xf42aa:
      DAT_0000_1e14_c6_answer = DAT_0000_1900_reg_15_new;
      DAT_0000_1e15 = DAT_0000_1901;
      DAT_0000_1e16 = DAT_0000_1902_reg_15_value._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_1902_reg_15_value;
      break;
    case 0xf42c1:
      DAT_0000_1e14_c6_answer = DAT_0000_1a6c_reg_16_new;
      DAT_0000_1e15 = DAT_0000_1a6d;
      DAT_0000_1e16 = DAT_0000_1a6e_reg_16_value._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_1a6e_reg_16_value;
      break;
    case 0xf42d8:
      DAT_0000_1e14_c6_answer = DAT_0000_1ae4_reg_1A_new;
      DAT_0000_1e15 = DAT_0000_1ae5;
      DAT_0000_1e16 = DAT_0000_1ae6_reg_1A_value._1_1_;
      DAT_0000_1e17 = (undefined1)DAT_0000_1ae6_reg_1A_value;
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
    DAT_0000_1e18_c7_answer = 0;
    DAT_0000_1e19 = (DAT_0000_18c2_reg_03_value & 4) != 0;
    DAT_0000_1e1a = DAT_0000_1a73;
    DAT_0000_1e1b = DAT_0000_1a72_reg_19_value;
    DAT_0000_1e1c = DAT_0000_1a77;
    DAT_0000_1e1d = DAT_0000_1a76_reg_E9_value;
    DAT_0000_1e1e = DAT_0000_1a7a_reg_EA_value._1_1_;
    DAT_0000_1e1f = (undefined1)DAT_0000_1a7a_reg_EA_value;
    DAT_0000_1e20 = DAT_0000_1a7e_reg_EB_value._1_1_;
    DAT_0000_1e21 = (undefined1)DAT_0000_1a7e_reg_EB_value;
    DAT_0000_1e22 = DAT_0000_1a82_reg_EC_value._1_1_;
    DAT_0000_1e23 = (undefined1)DAT_0000_1a82_reg_EC_value;
    DAT_0000_1e24 = DAT_0000_1a86_reg_ED_value._1_1_;
    DAT_0000_1e25 = (undefined1)DAT_0000_1a86_reg_ED_value;
    DAT_0000_1e26 = DAT_0000_1a8a_reg_EE_value._1_1_;
    DAT_0000_1e27 = (undefined1)DAT_0000_1a8a_reg_EE_value;
    DAT_0000_1e28 = DAT_0000_1a8e_reg_EF_value._1_1_;
    DAT_0000_1e29 = (undefined1)DAT_0000_1a8e_reg_EF_value;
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
      DAT_0000_1e2a_c4_answer = DAT_0000_18b4_reg_00_new;
      DAT_0000_1e2b = DAT_0000_18b5;
      DAT_0000_1e2c = DAT_0000_18b7;
      DAT_0000_1e2d = DAT_0000_18b6_reg_00_value;
      break;
    case 0xf4420:
      DAT_0000_1e2a_c4_answer = DAT_0000_18b8_reg_01_new;
      DAT_0000_1e2b = DAT_0000_18b9;
      DAT_0000_1e2c = DAT_0000_18bb;
      DAT_0000_1e2d = DAT_0000_18ba_reg_01_value;
      break;
    case 0xf4437:
      DAT_0000_1e2a_c4_answer = DAT_0000_18bc_reg_02_new;
      DAT_0000_1e2b = DAT_0000_18bd;
      DAT_0000_1e2c = DAT_0000_18bf;
      DAT_0000_1e2d = DAT_0000_18be_reg_02_value;
      break;
    case 0xf444e:
      DAT_0000_1e2a_c4_answer = DAT_0000_18c0_reg_03_new;
      DAT_0000_1e2b = DAT_0000_18c1;
      DAT_0000_1e2c = DAT_0000_18c3;
      DAT_0000_1e2d = DAT_0000_18c2_reg_03_value;
      break;
    case 0xf4465:
      DAT_0000_1e2a_c4_answer = DAT_0000_18e8_reg_0F_new;
      DAT_0000_1e2b = DAT_0000_18e9;
      DAT_0000_1e2c = DAT_0000_18eb;
      DAT_0000_1e2d = DAT_0000_18ea_reg_0F_value;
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
      DAT_0000_1e2e_c5_answer = DAT_0000_18c4_reg_04_new;
      DAT_0000_1e2f = DAT_0000_18c5;
      DAT_0000_1e30 = DAT_0000_18c6_reg_04_value._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18c6_reg_04_value;
      break;
    case 0xf4505:
      DAT_0000_1e2e_c5_answer = DAT_0000_18c8_reg_05_new;
      DAT_0000_1e2f = DAT_0000_18c9;
      DAT_0000_1e30 = DAT_0000_18ca_reg_05_value._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18ca_reg_05_value;
      break;
    case 0xf451d:
      DAT_0000_1e2e_c5_answer = DAT_0000_18cc_reg_06_new;
      DAT_0000_1e2f = DAT_0000_18cd;
      DAT_0000_1e30 = DAT_0000_18ce_reg_06_value._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18ce_reg_06_value;
      break;
    case 0xf4535:
      DAT_0000_1e2e_c5_answer = DAT_0000_18d0_reg_07_new;
      DAT_0000_1e2f = DAT_0000_18d1;
      DAT_0000_1e30 = DAT_0000_18d2_reg_07_value._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18d2_reg_07_value;
      break;
    case 0xf454d:
      DAT_0000_1e2e_c5_answer = DAT_0000_18d4_reg_08_new;
      DAT_0000_1e2f = DAT_0000_18d5;
      DAT_0000_1e30 = DAT_0000_18d6_reg_08_value._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18d6_reg_08_value;
      break;
    case 0xf4565:
      DAT_0000_1e2e_c5_answer = DAT_0000_18d8_reg_09_new;
      DAT_0000_1e2f = DAT_0000_18d9;
      DAT_0000_1e30 = DAT_0000_18da_reg_09_value._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18da_reg_09_value;
      break;
    case 0xf457c:
      DAT_0000_1e2e_c5_answer = DAT_0000_18dc_reg_0A_new;
      DAT_0000_1e2f = DAT_0000_18dd;
      DAT_0000_1e30 = DAT_0000_18de_reg_0A_value._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_18de_reg_0A_value;
      break;
    case 0xf4593:
      DAT_0000_1e2e_c5_answer = DAT_0000_18e0_reg_0B_new;
      DAT_0000_1e2f = DAT_0000_18e1;
      DAT_0000_1e30 = DAT_0000_18e3;
      DAT_0000_1e31 = DAT_0000_18e2_reg_0B_value;
      break;
    case 0xf45aa:
      F_F2A08_dma_setup(0,0x2266,0x40,100);
      F_F2B02_scsi_data_phase(0,100);
      F_F2B67_scsi_run_transfer();
      F_F29B7_scsi_set_status(0);
      F_F4CE2_clear_reg_4B();
      return;
    case 0xf45dd:
      DAT_0000_1e2e_c5_answer = DAT_0000_1adc_reg_4B_new;
      DAT_0000_1e2f = DAT_0000_1add;
      DAT_0000_1e30 = DAT_0000_1ade_reg_4B_value._1_1_;
      DAT_0000_1e31 = (undefined1)DAT_0000_1ade_reg_4B_value;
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
      DAT_0000_1e32_ca_answer = DAT_0000_1990_reg_90_new;
      DAT_0000_1e33 = DAT_0000_1991;
      DAT_0000_1e34 = DAT_0000_1993;
      DAT_0000_1e35 = DAT_0000_1992_reg_90_value;
      break;
    case 0xf467a:
      DAT_0000_1e32_ca_answer = DAT_0000_1994_reg_91_new;
      DAT_0000_1e33 = DAT_0000_1995;
      DAT_0000_1e34 = DAT_0000_1997;
      DAT_0000_1e35 = DAT_0000_1996_reg_91_value;
      break;
    case 0xf4692:
      DAT_0000_1e32_ca_answer = DAT_0000_1998_reg_92_new;
      DAT_0000_1e33 = DAT_0000_1999;
      DAT_0000_1e34 = DAT_0000_199b;
      DAT_0000_1e35 = DAT_0000_199a_reg_92_value;
      break;
    case 0xf46aa:
      DAT_0000_1e32_ca_answer = DAT_0000_19e4_reg_93_new;
      DAT_0000_1e33 = DAT_0000_19e5;
      DAT_0000_1e34 = DAT_0000_19e7;
      DAT_0000_1e35 = DAT_0000_19e6_reg_93_value;
      break;
    case 0xf46c2:
      DAT_0000_1e32_ca_answer = DAT_0000_19fc_reg_94_new;
      DAT_0000_1e33 = DAT_0000_19fd;
      DAT_0000_1e34 = DAT_0000_19ff;
      DAT_0000_1e35 = DAT_0000_19fe_reg_94_value;
      break;
    case 0xf46da:
      DAT_0000_1e32_ca_answer = DAT_0000_1a64_reg_BD_new;
      DAT_0000_1e33 = DAT_0000_1a65;
      DAT_0000_1e34 = DAT_0000_1a66_reg_BD_value._1_1_;
      DAT_0000_1e35 = (undefined1)DAT_0000_1a66_reg_BD_value;
      break;
    case 0xf46f2:
      DAT_0000_1e32_ca_answer = DAT_0000_1ab8_reg_C7_new;
      DAT_0000_1e33 = DAT_0000_1ab9;
      DAT_0000_1e34 = DAT_0000_1abb;
      DAT_0000_1e35 = DAT_0000_1aba_reg_C7_value;
      break;
    case 0xf4709:
      DAT_0000_1e32_ca_answer = DAT_0000_1abc_reg_C8_new;
      DAT_0000_1e33 = DAT_0000_1abd;
      DAT_0000_1e34 = DAT_0000_1abf;
      DAT_0000_1e35 = DAT_0000_1abe_reg_C8_value;
      break;
    case 0xf4720:
      DAT_0000_1e32_ca_answer = DAT_0000_1ac0_reg_C9_new;
      DAT_0000_1e33 = DAT_0000_1ac1;
      DAT_0000_1e34 = DAT_0000_1ac3;
      DAT_0000_1e35 = DAT_0000_1ac2_reg_C9_value;
      break;
    case 0xf4737:
      DAT_0000_1e32_ca_answer = DAT_0000_1ac4_reg_CA_new;
      DAT_0000_1e33 = DAT_0000_1ac5;
      DAT_0000_1e34 = DAT_0000_1ac7;
      DAT_0000_1e35 = DAT_0000_1ac6_reg_CA_value;
      break;
    case 0xf474e:
      DAT_0000_1e32_ca_answer = DAT_0000_1ac8_reg_CB_new;
      DAT_0000_1e33 = DAT_0000_1ac9;
      DAT_0000_1e34 = DAT_0000_1acb;
      DAT_0000_1e35 = DAT_0000_1aca_reg_CB_value;
      break;
    case 0xf4765:
      DAT_0000_1e32_ca_answer = DAT_0000_1acc_reg_CC_new;
      DAT_0000_1e33 = DAT_0000_1acd;
      DAT_0000_1e34 = DAT_0000_1acf;
      DAT_0000_1e35 = DAT_0000_1ace_reg_CC_value;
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
    DAT_0000_1e36_cc_answer = 0;
    DAT_0000_1e37 = 2;
    uVar1 = F_F7DA6_get_meter_choice();
    DAT_0000_1e38 = (undefined1)((uint)uVar1 >> 8);
    uVar1 = F_F7DA6_get_meter_choice();
    DAT_0000_1e39 = (undefined1)uVar1;
  }
  else if (param_1._1_1_ == -0x80) {
    DAT_0000_1e36_cc_answer = 2;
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
      DAT_0000_1e3a_ce_answer = DAT_0000_1a0c_reg_F0_new;
      DAT_0000_1e3b = DAT_0000_1a0d;
      DAT_0000_1e3c = DAT_0000_1a0e_reg_F0_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a0e_reg_F0_value;
      break;
    case 0xf4886:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a10_reg_F1_new;
      DAT_0000_1e3b = DAT_0000_1a11;
      DAT_0000_1e3c = DAT_0000_1a12_reg_F1_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a12_reg_F1_value;
      break;
    case 0xf489e:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a14_reg_C2_new;
      DAT_0000_1e3b = DAT_0000_1a15;
      DAT_0000_1e3c = DAT_0000_1a16_reg_C2_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a16_reg_C2_value;
      break;
    case 0xf48b6:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a18_reg_C3_new;
      DAT_0000_1e3b = DAT_0000_1a19;
      DAT_0000_1e3c = DAT_0000_1a1a_reg_C3_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a1a_reg_C3_value;
      break;
    case 0xf48ce:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a1c_reg_C4_new;
      DAT_0000_1e3b = DAT_0000_1a1d;
      DAT_0000_1e3c = DAT_0000_1a1e_reg_C4_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a1e_reg_C4_value;
      break;
    case 0xf48e5:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a20_reg_C5_new;
      DAT_0000_1e3b = DAT_0000_1a21;
      DAT_0000_1e3c = DAT_0000_1a22_reg_C5_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a22_reg_C5_value;
      break;
    case 0xf48fc:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a28_reg_F3_new;
      DAT_0000_1e3b = DAT_0000_1a29;
      DAT_0000_1e3c = DAT_0000_1a2a_reg_F3_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a2a_reg_F3_value;
      break;
    case 0xf4913:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a2c_reg_F2_new;
      DAT_0000_1e3b = DAT_0000_1a2d;
      DAT_0000_1e3c = DAT_0000_1a2e_reg_F2_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a2e_reg_F2_value;
      break;
    case 0xf492a:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a30_reg_F4_new;
      DAT_0000_1e3b = DAT_0000_1a31;
      DAT_0000_1e3c = DAT_0000_1a32_reg_F4_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a32_reg_F4_value;
      break;
    case 0xf4941:
      DAT_0000_1e3a_ce_answer = DAT_0000_1a34_reg_D3_new;
      DAT_0000_1e3b = DAT_0000_1a35;
      DAT_0000_1e3c = DAT_0000_1a36_reg_D3_value._1_1_;
      DAT_0000_1e3d = (undefined1)DAT_0000_1a36_reg_D3_value;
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
  F_F2A08_dma_setup(0,(uint)((undefined2 *)&DAT_0000_1e3e_lv_table_0 + (param_1 >> 8) * 0x105),0x40,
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

/* ==== F_F4A78_set_reg_00_EvacMode f2b8:1ef8 */
undefined2 __cdecl16far F_F4A78_set_reg_00_EvacMode(undefined2 param_1)
{
  DAT_0000_18b4_reg_00_new = 1;
  DAT_0000_18b5 = 0;
  _DAT_0000_18b6_reg_00_value = param_1;
  return 1;
}

/* ==== F_F4A97_set_reg_01_EvacSeq f2b8:1f17 */
/* BRANCH LOST at F2B8:1F3C (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4A97_set_reg_01_EvacSeq(undefined2 param_1)
{
  DAT_0000_18b8_reg_01_new = 1;
  DAT_0000_18b9 = 1;
  _DAT_0000_18ba_reg_01_value = param_1;
  return 1;
}

/* ==== F_F4AC2_set_reg_02_EvacErr f2b8:1f42 */
undefined2 __cdecl16far F_F4AC2_set_reg_02_EvacErr(undefined2 param_1)
{
  DAT_0000_18bc_reg_02_new = 1;
  DAT_0000_18bd = 2;
  _DAT_0000_18be_reg_02_value = param_1;
  return 1;
}

/* ==== F_F4AE1_set_reg_03_EvacAtt f2b8:1f61 */
undefined2 __cdecl16far F_F4AE1_set_reg_03_EvacAtt(undefined2 param_1)
{
  DAT_0000_18c0_reg_03_new = 1;
  DAT_0000_18c1 = 3;
  _DAT_0000_18c2_reg_03_value = param_1;
  return 1;
}

/* ==== F_F4B00_set_reg_FB_EvacSwitch_ON f2b8:1f80 */
undefined2 __cdecl16far F_F4B00_set_reg_FB_EvacSwitch_ON(void)
{
  DAT_0000_1ab0_reg_FB_new = 1;
  DAT_0000_1ab1 = 0xfb;
  DAT_0000_1ab2_reg_FB_value = 0;
  return 1;
}

/* ==== F_F4B1F_set_reg_04_PressureAdjMode f2b8:1f9f */
undefined2 __cdecl16far F_F4B1F_set_reg_04_PressureAdjMode(undefined2 param_1)
{
  DAT_0000_18c4_reg_04_new = 1;
  DAT_0000_18c5 = 4;
  DAT_0000_18c6_reg_04_value = param_1;
  return 1;
}

/* ==== F_F4B3E_set_reg_05_Orifice f2b8:1fbe */
undefined2 __cdecl16far F_F4B3E_set_reg_05_Orifice(undefined2 param_1)
{
  DAT_0000_18c8_reg_05_new = 1;
  DAT_0000_18c9 = 5;
  DAT_0000_18ca_reg_05_value = param_1;
  return 1;
}

/* ==== F_F4B5D_set_reg_06_ArrivalPressure f2b8:1fdd */
undefined2 __cdecl16far F_F4B5D_set_reg_06_ArrivalPressure(undefined2 param_1)
{
  DAT_0000_18cc_reg_06_new = 1;
  DAT_0000_18cd = 6;
  DAT_0000_18ce_reg_06_value = param_1;
  return 1;
}

/* ==== F_F4B7C_set_reg_07_ManualPressure f2b8:1ffc */
undefined2 __cdecl16far F_F4B7C_set_reg_07_ManualPressure(undefined2 param_1)
{
  DAT_0000_18d0_reg_07_new = 1;
  DAT_0000_18d1 = 7;
  DAT_0000_18d2_reg_07_value = param_1;
  return 1;
}

/* ==== F_F4B9B_set_shown_pressure f2b8:201b */
void __cdecl16far F_F4B9B_set_shown_pressure(undefined2 param_1)
{
  DAT_0000_18d2_reg_07_value = param_1;
  return;
}

/* ==== F_F4BAD_get_shown_pressure f2b8:202d */
undefined2 __cdecl16far F_F4BAD_get_shown_pressure(void)
{
  return DAT_0000_18d2_reg_07_value;
}

/* ==== F_F4BBC_set_reg_08_ValveLockStatus f2b8:203c */
undefined2 __cdecl16far F_F4BBC_set_reg_08_ValveLockStatus(undefined2 param_1)
{
  DAT_0000_18d4_reg_08_new = 1;
  DAT_0000_18d5 = 8;
  DAT_0000_18d6_reg_08_value = param_1;
  return 1;
}

/* ==== F_F4BDB_set_reg_09_ValvePosition f2b8:205b */
undefined2 __cdecl16far F_F4BDB_set_reg_09_ValvePosition(undefined2 param_1)
{
  DAT_0000_18d8_reg_09_new = 1;
  DAT_0000_18d9 = 9;
  DAT_0000_18da_reg_09_value = param_1;
  return 1;
}

/* ==== F_F4BFA_set_reg_0A_SearchStatus f2b8:207a */
undefined2 __cdecl16far F_F4BFA_set_reg_0A_SearchStatus(undefined2 param_1)
{
  DAT_0000_18dc_reg_0A_new = 1;
  DAT_0000_18dd = 10;
  DAT_0000_18de_reg_0A_value = param_1;
  return 1;
}

/* ==== F_F4C19_set_reg_0B_AutoPressure f2b8:2099 */
undefined2 __cdecl16far F_F4C19_set_reg_0B_AutoPressure(undefined2 param_1)
{
  DAT_0000_18e0_reg_0B_new = 1;
  DAT_0000_18e1 = 0xb;
  _DAT_0000_18e2_reg_0B_value = param_1;
  return 1;
}

/* ==== F_F4C38_get_reg_0B_unused f2b8:20b8 */
undefined2 __cdecl16far F_F4C38_get_reg_0B_unused(void)
{
  return _DAT_0000_18e2_reg_0B_value;
}

/* ==== F_F4C47_set_reg_0C_SearchError f2b8:20c7 */
undefined2 __cdecl16far F_F4C47_set_reg_0C_SearchError(void)
{
  DAT_0000_18e4_reg_0C_new = 1;
  DAT_0000_18e5 = 0xc;
  DAT_0000_18e6_reg_0C_value = 0;
  return 1;
}

/* ==== F_F4C66_set_reg_48_ValveErr f2b8:20e6 */
undefined2 __cdecl16far F_F4C66_set_reg_48_ValveErr(undefined2 param_1)
{
  DAT_0000_1ad0_reg_48_new = 1;
  DAT_0000_1ad1 = 0x48;
  DAT_0000_1ad2_reg_48_value = param_1;
  return 1;
}

/* ==== F_F4C85_set_reg_49_LvValveAdjMode f2b8:2105 */
undefined2 __cdecl16far F_F4C85_set_reg_49_LvValveAdjMode(undefined2 param_1)
{
  DAT_0000_1ad4_reg_49_new = 1;
  DAT_0000_1ad5 = 0x49;
  DAT_0000_1ad6_reg_49_value = param_1;
  return 1;
}

/* ==== F_F4CA4_set_reg_4A_LvMonMode f2b8:2124 */
undefined2 __cdecl16far F_F4CA4_set_reg_4A_LvMonMode(undefined2 param_1)
{
  DAT_0000_1ad8_reg_4A_new = 1;
  DAT_0000_1ad9 = 0x4a;
  DAT_0000_1ada_reg_4A_value = param_1;
  return 1;
}

/* ==== F_F4CC3_set_reg_4B_LvTableEnd f2b8:2143 */
undefined2 __cdecl16far F_F4CC3_set_reg_4B_LvTableEnd(void)
{
  DAT_0000_1adc_reg_4B_new = 1;
  DAT_0000_1add = 0x4b;
  DAT_0000_1ade_reg_4B_value = 1;
  return 1;
}

/* ==== F_F4CE2_clear_reg_4B f2b8:2162 */
undefined2 __cdecl16far F_F4CE2_clear_reg_4B(void)
{
  DAT_0000_1adc_reg_4B_new = 1;
  DAT_0000_1add = 0x4b;
  DAT_0000_1ade_reg_4B_value = 0;
  return 1;
}

/* ==== F_F4D01_set_reg_0F_AlcSeq f2b8:2181 */
/* BRANCH LOST at F2B8:21A6 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4D01_set_reg_0F_AlcSeq(undefined2 param_1)
{
  DAT_0000_18e8_reg_0F_new = 1;
  DAT_0000_18e9 = 0xf;
  _DAT_0000_18ea_reg_0F_value = param_1;
  return 1;
}

/* ==== F_F4D2C_set_reg_F6_EvacPermission f2b8:21ac */
undefined2 __cdecl16far F_F4D2C_set_reg_F6_EvacPermission(undefined2 param_1)
{
  DAT_0000_1a9c_reg_F6_new = 1;
  DAT_0000_1a9d = 0xf6;
  DAT_0000_1a9e_reg_F6_value = param_1;
  return 1;
}

/* ==== F_F4D4B_set_reg_F7_VentPermission f2b8:21cb */
undefined2 __cdecl16far F_F4D4B_set_reg_F7_VentPermission(undefined2 param_1)
{
  DAT_0000_1aa0_reg_F7_new = 1;
  DAT_0000_1aa1 = 0xf7;
  DAT_0000_1aa2_reg_F7_value = param_1;
  return 1;
}

/* ==== F_F4D6A_set_reg_F8_LvPermission f2b8:21ea */
undefined2 __cdecl16far F_F4D6A_set_reg_F8_LvPermission(undefined2 param_1)
{
  DAT_0000_1aa4_reg_F8_new = 1;
  DAT_0000_1aa5 = 0xf8;
  DAT_0000_1aa6_reg_F8_value = param_1;
  return 1;
}

/* ==== F_F4D89_set_reg_F9_AlcEvacPermission f2b8:2209 */
undefined2 __cdecl16far F_F4D89_set_reg_F9_AlcEvacPermission(undefined2 param_1)
{
  DAT_0000_1aa8_reg_F9_new = 1;
  DAT_0000_1aa9 = 0xf9;
  DAT_0000_1aaa_reg_F9_value = param_1;
  return 1;
}

/* ==== F_F4DA8_set_reg_FA_AlcVentPermission f2b8:2228 */
undefined2 __cdecl16far F_F4DA8_set_reg_FA_AlcVentPermission(undefined2 param_1)
{
  DAT_0000_1aac_reg_FA_new = 1;
  DAT_0000_1aad = 0xfa;
  DAT_0000_1aae_reg_FA_value = param_1;
  return 1;
}

/* ==== F_F4DC7_set_reg_10_HT f2b8:2247 */
undefined2 __cdecl16far F_F4DC7_set_reg_10_HT(undefined2 param_1)
{
  DAT_0000_18ec_reg_10_new = 1;
  DAT_0000_18ed = 0x10;
  _DAT_0000_18ee_reg_10_value = param_1;
  return 1;
}

/* ==== F_F4DE6_set_reg_11_Accv f2b8:2266 */
undefined2 __cdecl16far F_F4DE6_set_reg_11_Accv(undefined2 param_1)
{
  DAT_0000_18f0_reg_11_new = 1;
  DAT_0000_18f1 = 0x11;
  _DAT_0000_18f2_reg_11_value = param_1;
  return 1;
}

/* ==== F_F4E05_set_reg_12_Fila f2b8:2285 */
/* BRANCH LOST at F2B8:22AA (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4E05_set_reg_12_Fila(undefined2 param_1)
{
  DAT_0000_18f4_reg_12_new = 1;
  DAT_0000_18f5 = 0x12;
  DAT_0000_18f6_reg_12_value = param_1;
  return 1;
}

/* ==== F_F4E30_set_reg_1A_Fila_D_A f2b8:22b0 */
undefined2 __cdecl16far F_F4E30_set_reg_1A_Fila_D_A(undefined2 param_1)
{
  DAT_0000_1ae4_reg_1A_new = 1;
  DAT_0000_1ae5 = 0x1a;
  DAT_0000_1ae6_reg_1A_value = param_1;
  return 1;
}

/* ==== F_F4E4F_set_reg_13_GunBiasC f2b8:22cf */
/* BRANCH LOST at F2B8:22F4 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4E4F_set_reg_13_GunBiasC(undefined2 param_1)
{
  DAT_0000_18f8_reg_13_new = 1;
  DAT_0000_18f9 = 0x13;
  DAT_0000_18fa_reg_13_value = param_1;
  return 1;
}

/* ==== F_F4E7A_set_reg_14_GunBiasF f2b8:22fa */
/* BRANCH LOST at F2B8:231F (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4E7A_set_reg_14_GunBiasF(undefined2 param_1)
{
  DAT_0000_18fc_reg_14_new = 1;
  DAT_0000_18fd = 0x14;
  DAT_0000_18fe_reg_14_value = param_1;
  return 1;
}

/* ==== F_F4EA5_set_reg_16_FilaLamp f2b8:2325 */
undefined2 __cdecl16far F_F4EA5_set_reg_16_FilaLamp(undefined2 param_1)
{
  DAT_0000_1a6c_reg_16_new = 1;
  DAT_0000_1a6d = 0x16;
  DAT_0000_1a6e_reg_16_value = param_1;
  return 1;
}

/* ==== F_F4EC4_set_reg_15_LoadCurr f2b8:2344 */
/* BRANCH LOST at F2B8:2369 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4EC4_set_reg_15_LoadCurr(undefined2 param_1)
{
  DAT_0000_1900_reg_15_new = 1;
  DAT_0000_1901 = 0x15;
  DAT_0000_1902_reg_15_value = param_1;
  return 1;
}

/* ==== F_F4EEF_set_reg_20_GunAlinXT f2b8:236f */
/* BRANCH LOST at F2B8:2394 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4EEF_set_reg_20_GunAlinXT(undefined2 param_1)
{
  DAT_0000_1904_reg_20_new = 1;
  DAT_0000_1905 = 0x20;
  DAT_0000_1906_reg_20_value = param_1;
  return 1;
}

/* ==== F_F4F1A_set_reg_21_GunAlinYT f2b8:239a */
/* BRANCH LOST at F2B8:23BF (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4F1A_set_reg_21_GunAlinYT(undefined2 param_1)
{
  DAT_0000_1908_reg_21_new = 1;
  DAT_0000_1909 = 0x21;
  DAT_0000_190a_reg_21_value = param_1;
  return 1;
}

/* ==== F_F4F45_set_reg_22_GunAlinXS f2b8:23c5 */
/* BRANCH LOST at F2B8:23EA (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4F45_set_reg_22_GunAlinXS(undefined2 param_1)
{
  DAT_0000_190c_reg_22_new = 1;
  DAT_0000_190d = 0x22;
  DAT_0000_190e_reg_22_value = param_1;
  return 1;
}

/* ==== F_F4F70_set_reg_23_GunAlinYS f2b8:23f0 */
/* BRANCH LOST at F2B8:2415 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F4F70_set_reg_23_GunAlinYS(undefined2 param_1)
{
  DAT_0000_1910_reg_23_new = 1;
  DAT_0000_1911 = 0x23;
  DAT_0000_1912_reg_23_value = param_1;
  return 1;
}

/* ==== F_F4F9B_set_reg_24_BeamBlank f2b8:241b */
undefined2 __cdecl16far F_F4F9B_set_reg_24_BeamBlank(undefined2 param_1)
{
  DAT_0000_1914_reg_24_new = 1;
  DAT_0000_1915 = 0x24;
  DAT_0000_1916_reg_24_value = param_1;
  return 1;
}

/* ==== F_F4FBA_set_reg_30_CL f2b8:243a */
undefined2 __cdecl16far F_F4FBA_set_reg_30_CL(undefined2 param_1)
{
  DAT_0000_1918_reg_30_new = 1;
  DAT_0000_1919 = 0x30;
  DAT_0000_191a_reg_30_value = param_1;
  return 1;
}

/* ==== F_F4FD9_set_reg_32_OLC f2b8:2459 */
undefined2 __cdecl16far F_F4FD9_set_reg_32_OLC(undefined2 param_1)
{
  DAT_0000_191c_reg_32_new = 1;
  DAT_0000_191d = 0x32;
  DAT_0000_191e_reg_32_value = param_1;
  return 1;
}

/* ==== F_F4FF8_set_reg_33_OLF f2b8:2478 */
undefined2 __cdecl16far F_F4FF8_set_reg_33_OLF(undefined2 param_1)
{
  DAT_0000_1920_reg_33_new = 1;
  DAT_0000_1921 = 0x33;
  DAT_0000_1922_reg_33_value = param_1;
  return 1;
}

/* ==== F_F5017_set_reg_34_OLCL_RESET f2b8:2497 */
undefined2 __cdecl16far F_F5017_set_reg_34_OLCL_RESET(undefined2 param_1)
{
  DAT_0000_1924_reg_34_new = 1;
  DAT_0000_1925 = 0x34;
  _DAT_0000_1926_reg_34_value = param_1;
  return 1;
}

/* ==== F_F5036_set_reg_35_DFCLevel f2b8:24b6 */
/* BRANCH LOST at F2B8:24DB (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5036_set_reg_35_DFCLevel(undefined2 param_1)
{
  DAT_0000_1928_reg_35_new = 1;
  DAT_0000_1929 = 0x35;
  _DAT_0000_192a_reg_35_value = param_1;
  return 1;
}

/* ==== F_F5061_set_reg_36_DFC f2b8:24e1 */
/* BRANCH LOST at F2B8:2506 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5061_set_reg_36_DFC(undefined2 param_1)
{
  DAT_0000_192c_reg_36_new = 1;
  DAT_0000_192d = 0x36;
  _DAT_0000_192e_reg_36_value = param_1;
  return 1;
}

/* ==== F_F508C_set_reg_37_OLWobb f2b8:250c */
/* BRANCH LOST at F2B8:2531 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F508C_set_reg_37_OLWobb(undefined2 param_1)
{
  DAT_0000_1930_reg_37_new = 1;
  DAT_0000_1931 = 0x37;
  _DAT_0000_1932_reg_37_value = param_1;
  return 1;
}

/* ==== F_F50B7_set_reg_38_WD f2b8:2537 */
undefined2 __cdecl16far F_F50B7_set_reg_38_WD(undefined2 param_1)
{
  DAT_0000_1934_reg_38_new = 1;
  DAT_0000_1935 = 0x38;
  _DAT_0000_1936_reg_38_value = param_1;
  return 1;
}

/* ==== F_F50D6_set_reg_40_StigX f2b8:2556 */
undefined2 __cdecl16far F_F50D6_set_reg_40_StigX(undefined2 param_1)
{
  DAT_0000_1938_reg_40_new = 1;
  DAT_0000_1939 = 0x40;
  _DAT_0000_193a_reg_40_value = param_1;
  return 1;
}

/* ==== F_F50F5_set_reg_41_StigY f2b8:2575 */
undefined2 __cdecl16far F_F50F5_set_reg_41_StigY(undefined2 param_1)
{
  DAT_0000_193c_reg_41_new = 1;
  DAT_0000_193d = 0x41;
  _DAT_0000_193e_reg_41_value = param_1;
  return 1;
}

/* ==== F_F5114_set_reg_50_Mag f2b8:2594 */
undefined2 __cdecl16far F_F5114_set_reg_50_Mag(undefined2 param_1)
{
  DAT_0000_1940_reg_50_new = 1;
  DAT_0000_1941 = 0x50;
  _DAT_0000_1942_reg_50_value = param_1;
  return 1;
}

/* ==== F_F5133_set_reg_51_ScanSpeed f2b8:25b3 */
undefined2 __cdecl16far F_F5133_set_reg_51_ScanSpeed(undefined2 param_1)
{
  DAT_0000_1944_reg_51_new = 1;
  DAT_0000_1945 = 0x51;
  _DAT_0000_1946_reg_51_value = param_1;
  return 1;
}

/* ==== F_F5152_set_reg_52_Scan_rotation f2b8:25d2 */
/* BRANCH LOST at F2B8:25F7 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5152_set_reg_52_Scan_rotation(undefined2 param_1)
{
  DAT_0000_1948_reg_52_new = 1;
  DAT_0000_1949 = 0x52;
  _DAT_0000_194a_reg_52_value = param_1;
  return 1;
}

/* ==== F_F517D_set_reg_53_Rrd f2b8:25fd */
/* BRANCH LOST at F2B8:2622 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F517D_set_reg_53_Rrd(undefined2 param_1)
{
  DAT_0000_194c_reg_53_new = 1;
  DAT_0000_194d = 0x53;
  _DAT_0000_194e_reg_53_value = param_1;
  return 1;
}

/* ==== F_F51A8_set_reg_5E_MagRatio f2b8:2628 */
undefined2 __cdecl16far F_F51A8_set_reg_5E_MagRatio(undefined2 param_1)
{
  DAT_0000_1ae8_reg_5E_new = 1;
  DAT_0000_1ae9 = 0x5e;
  DAT_0000_1aea_reg_5E_value = param_1;
  return 1;
}

/* ==== F_F51C7_set_reg_60_FineShiftX f2b8:2647 */
/* BRANCH LOST at F2B8:266C (other way: sub ax, ax) */
undefined2 __cdecl16far F_F51C7_set_reg_60_FineShiftX(undefined2 param_1)
{
  DAT_0000_1950_reg_60_new = 1;
  DAT_0000_1951 = 0x60;
  _DAT_0000_1952_reg_60_value = param_1;
  return 1;
}

/* ==== F_F51F2_set_reg_61_FineShiftY f2b8:2672 */
/* BRANCH LOST at F2B8:2697 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F51F2_set_reg_61_FineShiftY(undefined2 param_1)
{
  DAT_0000_1954_reg_61_new = 1;
  DAT_0000_1955 = 0x61;
  _DAT_0000_1956_reg_61_value = param_1;
  return 1;
}

/* ==== F_F521D_set_reg_62_AfcAlinX f2b8:269d */
/* BRANCH LOST at F2B8:26C2 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F521D_set_reg_62_AfcAlinX(undefined2 param_1)
{
  DAT_0000_1958_reg_62_new = 1;
  DAT_0000_1959 = 0x62;
  DAT_0000_195a_reg_62_value = param_1;
  return 1;
}

/* ==== F_F5248_set_reg_63_AfcAlinY f2b8:26c8 */
/* BRANCH LOST at F2B8:26ED (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5248_set_reg_63_AfcAlinY(undefined2 param_1)
{
  DAT_0000_195c_reg_63_new = 1;
  DAT_0000_195d = 99;
  DAT_0000_195e_reg_63_value = param_1;
  return 1;
}

/* ==== F_F5273_set_reg_64_FineShiftSpeed f2b8:26f3 */
/* BRANCH LOST at F2B8:2718 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5273_set_reg_64_FineShiftSpeed(undefined2 param_1)
{
  DAT_0000_1960_reg_64_new = 1;
  DAT_0000_1961 = 100;
  DAT_0000_1962_reg_64_value = param_1;
  return 1;
}

/* ==== F_F529E_set_reg_65_FineShiftMode f2b8:271e */
undefined2 __cdecl16far F_F529E_set_reg_65_FineShiftMode(undefined2 param_1)
{
  DAT_0000_1964_reg_65_new = 1;
  DAT_0000_1965 = 0x65;
  DAT_0000_1966_reg_65_value = param_1;
  return 1;
}

/* ==== F_F52BD_set_reg_70_AfcCurr f2b8:273d */
/* BRANCH LOST at F2B8:2762 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F52BD_set_reg_70_AfcCurr(undefined2 param_1)
{
  DAT_0000_1968_reg_70_new = 1;
  DAT_0000_1969 = 0x70;
  DAT_0000_196a_reg_70_value = param_1;
  return 1;
}

/* ==== F_F52E8_set_reg_71_AfcWobb f2b8:2768 */
/* BRANCH LOST at F2B8:278D (other way: sub ax, ax) */
undefined2 __cdecl16far F_F52E8_set_reg_71_AfcWobb(undefined2 param_1)
{
  DAT_0000_196c_reg_71_new = 1;
  DAT_0000_196d = 0x71;
  DAT_0000_196e_reg_71_value = param_1;
  return 1;
}

/* ==== F_F5313_set_reg_80_Cont f2b8:2793 */
undefined2 __cdecl16far F_F5313_set_reg_80_Cont(undefined2 param_1)
{
  DAT_0000_1970_reg_80_new = 1;
  DAT_0000_1971 = 0x80;
  DAT_0000_1972_reg_80_value = param_1;
  return 1;
}

/* ==== F_F5332_set_reg_81_Brt f2b8:27b2 */
undefined2 __cdecl16far F_F5332_set_reg_81_Brt(undefined2 param_1)
{
  DAT_0000_1974_reg_81_new = 1;
  DAT_0000_1975 = 0x81;
  DAT_0000_1976_reg_81_value = param_1;
  return 1;
}

/* ==== F_F5351_set_reg_82_Ims f2b8:27d1 */
undefined2 __cdecl16far F_F5351_set_reg_82_Ims(undefined2 param_1)
{
  DAT_0000_1978_reg_82_new = 1;
  DAT_0000_1979 = 0x82;
  DAT_0000_197a_reg_82_value = param_1;
  return 1;
}

/* ==== F_F5370_set_reg_83_Polarity f2b8:27f0 */
/* BRANCH LOST at F2B8:2815 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5370_set_reg_83_Polarity(undefined2 param_1)
{
  DAT_0000_197c_reg_83_new = 1;
  DAT_0000_197d = 0x83;
  DAT_0000_197e_reg_83_value = param_1;
  return 1;
}

/* ==== F_F539B_set_reg_84_ShadowLevel f2b8:281b */
/* BRANCH LOST at F2B8:2840 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F539B_set_reg_84_ShadowLevel(undefined2 param_1)
{
  DAT_0000_1980_reg_84_new = 1;
  DAT_0000_1981 = 0x84;
  DAT_0000_1982_reg_84_value = param_1;
  return 1;
}

/* ==== F_F53C6_set_reg_85_Polarity f2b8:2846 */
/* BRANCH LOST at F2B8:286B (other way: sub ax, ax) */
undefined2 __cdecl16far F_F53C6_set_reg_85_Polarity(undefined2 param_1)
{
  DAT_0000_1984_reg_85_new = 1;
  DAT_0000_1985 = 0x85;
  DAT_0000_1986_reg_85_value = param_1;
  return 1;
}

/* ==== F_F53F1_set_reg_86_Suppress f2b8:2871 */
undefined2 __cdecl16far F_F53F1_set_reg_86_Suppress(undefined2 param_1)
{
  DAT_0000_1988_reg_86_new = 1;
  DAT_0000_1989 = 0x86;
  DAT_0000_198a_reg_86_value = param_1;
  return 1;
}

/* ==== F_F5410_set_reg_87_GainFilter f2b8:2890 */
/* BRANCH LOST at F2B8:28B5 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F5410_set_reg_87_GainFilter(undefined2 param_1)
{
  DAT_0000_198c_reg_87_new = 1;
  DAT_0000_198d = 0x87;
  _DAT_0000_198e_reg_87_value = param_1;
  return 1;
}

/* ==== F_F543B_set_reg_90_ACB f2b8:28bb */
undefined2 __cdecl16far F_F543B_set_reg_90_ACB(undefined2 param_1)
{
  DAT_0000_1990_reg_90_new = 1;
  DAT_0000_1991 = 0x90;
  _DAT_0000_1992_reg_90_value = param_1;
  return 1;
}

/* ==== F_F545A_set_reg_91_ASD f2b8:28da */
undefined2 __cdecl16far F_F545A_set_reg_91_ASD(undefined2 param_1)
{
  DAT_0000_1994_reg_91_new = 1;
  DAT_0000_1995 = 0x91;
  _DAT_0000_1996_reg_91_value = param_1;
  return 1;
}

/* ==== F_F5479_set_reg_92_AFD f2b8:28f9 */
undefined2 __cdecl16far F_F5479_set_reg_92_AFD(undefined2 param_1)
{
  DAT_0000_1998_reg_92_new = 1;
  DAT_0000_1999 = 0x92;
  _DAT_0000_199a_reg_92_value = param_1;
  return 1;
}

/* ==== F_F5498_set_reg_93_AGC f2b8:2918 */
undefined2 __cdecl16far F_F5498_set_reg_93_AGC(undefined2 param_1)
{
  DAT_0000_19e4_reg_93_new = 1;
  DAT_0000_19e5 = 0x93;
  _DAT_0000_19e6_reg_93_value = param_1;
  return 1;
}

/* ==== F_F54B7_set_reg_94_PHOTO_AUTO f2b8:2937 */
undefined2 __cdecl16far F_F54B7_set_reg_94_PHOTO_AUTO(undefined2 param_1)
{
  DAT_0000_19fc_reg_94_new = 1;
  DAT_0000_19fd = 0x94;
  _DAT_0000_19fe_reg_94_value = param_1;
  return 1;
}

/* ==== F_F54D6_set_reg_95_ACCV_AUTO f2b8:2956 */
undefined2 __cdecl16far F_F54D6_set_reg_95_ACCV_AUTO(undefined2 param_1)
{
  DAT_0000_1a68_reg_95_new = 1;
  DAT_0000_1a69 = 0x95;
  DAT_0000_1a6a_reg_95_value = param_1;
  return 1;
}

/* ==== F_F54F5_set_reg_A0 f2b8:2975 */
undefined2 __cdecl16far F_F54F5_set_reg_A0(undefined2 param_1)
{
  DAT_0000_199c_reg_A0_new = 1;
  DAT_0000_199d = 0xa0;
  DAT_0000_199e_reg_A0_value = param_1;
  return 1;
}

/* ==== F_F5514_set_reg_A2 f2b8:2994 */
undefined2 __cdecl16far F_F5514_set_reg_A2(undefined2 param_1)
{
  DAT_0000_19a0_reg_A2_new = 1;
  DAT_0000_19a1 = 0xa2;
  DAT_0000_19a2_reg_A2_value = param_1;
  return 1;
}

/* ==== F_F5533_set_reg_A3 f2b8:29b3 */
undefined2 __cdecl16far F_F5533_set_reg_A3(undefined2 param_1)
{
  DAT_0000_19a4_reg_A3_new = 1;
  DAT_0000_19a5 = 0xa3;
  DAT_0000_19a6_reg_A3_value = param_1;
  return 1;
}

/* ==== F_F5552_set_reg_AC f2b8:29d2 */
undefined2 __cdecl16far F_F5552_set_reg_AC(undefined2 param_1)
{
  DAT_0000_1a90_reg_AC_new = 1;
  DAT_0000_1a91 = 0xac;
  DAT_0000_1a92_reg_AC_value = param_1;
  return 1;
}

/* ==== F_F5571_set_reg_AE f2b8:29f1 */
undefined2 __cdecl16far F_F5571_set_reg_AE(undefined2 param_1)
{
  DAT_0000_1a94_reg_AE_new = 1;
  DAT_0000_1a95 = 0xae;
  DAT_0000_1a96_reg_AE_value = param_1;
  return 1;
}

/* ==== F_F5590_set_reg_AF f2b8:2a10 */
undefined2 __cdecl16far F_F5590_set_reg_AF(undefined2 param_1)
{
  DAT_0000_1a98_reg_AF_new = 1;
  DAT_0000_1a99 = 0xaf;
  DAT_0000_1a9a_reg_AF_value = param_1;
  return 1;
}

/* ==== F_F55AF_set_reg_A4 f2b8:2a2f */
undefined2 __cdecl16far F_F55AF_set_reg_A4(undefined2 param_1)
{
  DAT_0000_19a8_reg_A4_new = 1;
  DAT_0000_19a9 = 0xa4;
  DAT_0000_19aa_reg_A4_value = param_1;
  return 1;
}

/* ==== F_F55CE_set_reg_A6 f2b8:2a4e */
undefined2 __cdecl16far F_F55CE_set_reg_A6(undefined2 param_1)
{
  DAT_0000_19ac_reg_A6_new = 1;
  DAT_0000_19ad = 0xa6;
  DAT_0000_19ae_reg_A6_value = param_1;
  return 1;
}

/* ==== F_F55ED_set_reg_A7 f2b8:2a6d */
undefined2 __cdecl16far F_F55ED_set_reg_A7(undefined2 param_1)
{
  DAT_0000_19b0_reg_A7_new = 1;
  DAT_0000_19b1 = 0xa7;
  DAT_0000_19b2_reg_A7_value = param_1;
  return 1;
}

/* ==== F_F560C_set_reg_A8 f2b8:2a8c */
undefined2 __cdecl16far F_F560C_set_reg_A8(undefined2 param_1)
{
  DAT_0000_19b4_reg_A8_new = 1;
  DAT_0000_19b5 = 0xa8;
  DAT_0000_19b6_reg_A8_value = param_1;
  return 1;
}

/* ==== F_F562B_set_reg_AA f2b8:2aab */
undefined2 __cdecl16far F_F562B_set_reg_AA(undefined2 param_1)
{
  DAT_0000_19b8_reg_AA_new = 1;
  DAT_0000_19b9 = 0xaa;
  DAT_0000_19ba_reg_AA_value = param_1;
  return 1;
}

/* ==== F_F564A_set_reg_AB f2b8:2aca */
undefined2 __cdecl16far F_F564A_set_reg_AB(undefined2 param_1)
{
  DAT_0000_19bc_reg_AB_new = 1;
  DAT_0000_19bd = 0xab;
  DAT_0000_19be_reg_AB_value = param_1;
  return 1;
}

/* ==== F_F5669_set_reg_B0 f2b8:2ae9 */
undefined2 __cdecl16far F_F5669_set_reg_B0(undefined2 param_1)
{
  DAT_0000_19c0_reg_B0_new = 1;
  DAT_0000_19c1 = 0xb0;
  DAT_0000_19c2_reg_B0_value = param_1;
  return 1;
}

/* ==== F_F5688_set_reg_B1 f2b8:2b08 */
undefined2 __cdecl16far F_F5688_set_reg_B1(undefined2 param_1)
{
  DAT_0000_19c4_reg_B1_new = 1;
  DAT_0000_19c5 = 0xb1;
  DAT_0000_19c6_reg_B1_value = param_1;
  return 1;
}

/* ==== F_F56A7_set_reg_B2 f2b8:2b27 */
undefined2 __cdecl16far F_F56A7_set_reg_B2(undefined2 param_1)
{
  DAT_0000_19c8_reg_B2_new = 1;
  DAT_0000_19c9 = 0xb2;
  DAT_0000_19ca_reg_B2_value = param_1;
  return 1;
}

/* ==== F_F56C6_set_reg_B3 f2b8:2b46 */
undefined2 __cdecl16far F_F56C6_set_reg_B3(undefined2 param_1)
{
  DAT_0000_19cc_reg_B3_new = 1;
  DAT_0000_19cd = 0xb3;
  DAT_0000_19ce_reg_B3_value = param_1;
  return 1;
}

/* ==== F_F56E5_set_reg_B4_OL_WD f2b8:2b65 */
undefined2 __cdecl16far F_F56E5_set_reg_B4_OL_WD(undefined2 param_1)
{
  DAT_0000_19d0_reg_B4_new = 1;
  DAT_0000_19d1 = 0xb4;
  DAT_0000_19d2_reg_B4_value = param_1;
  return 1;
}

/* ==== F_F5704_set_reg_B5_ZsensorOff f2b8:2b84 */
undefined2 __cdecl16far F_F5704_set_reg_B5_ZsensorOff(undefined2 param_1)
{
  DAT_0000_19d4_reg_B5_new = 1;
  DAT_0000_19d5 = 0xb5;
  DAT_0000_19d6_reg_B5_value = param_1;
  return 1;
}

/* ==== F_F5723_set_reg_B6_ZsensorGain f2b8:2ba3 */
undefined2 __cdecl16far F_F5723_set_reg_B6_ZsensorGain(undefined2 param_1)
{
  DAT_0000_19d8_reg_B6_new = 1;
  DAT_0000_19d9 = 0xb6;
  DAT_0000_19da_reg_B6_value = param_1;
  return 1;
}

/* ==== F_F5742_set_reg_B7_VideoOff f2b8:2bc2 */
undefined2 __cdecl16far F_F5742_set_reg_B7_VideoOff(undefined2 param_1)
{
  DAT_0000_19dc_reg_B7_new = 1;
  DAT_0000_19dd = 0xb7;
  DAT_0000_19de_reg_B7_value = param_1;
  return 1;
}

/* ==== F_F5761_set_reg_B8_VideoGain f2b8:2be1 */
undefined2 __cdecl16far F_F5761_set_reg_B8_VideoGain(undefined2 param_1)
{
  DAT_0000_19e0_reg_B8_new = 1;
  DAT_0000_19e1 = 0xb8;
  DAT_0000_19e2_reg_B8_value = param_1;
  return 1;
}

/* ==== F_F5780_set_reg_BD_WdZsensor f2b8:2c00 */
undefined2 __cdecl16far F_F5780_set_reg_BD_WdZsensor(undefined2 param_1)
{
  DAT_0000_1a64_reg_BD_new = 1;
  DAT_0000_1a65 = 0xbd;
  DAT_0000_1a66_reg_BD_value = param_1;
  return 1;
}

/* ==== F_F579F_set_reg_B9_Zsensor_A_D f2b8:2c1f */
undefined2 __cdecl16far F_F579F_set_reg_B9_Zsensor_A_D(undefined2 param_1)
{
  DAT_0000_19e8_reg_B9_new = 1;
  DAT_0000_19e9 = 0xb9;
  DAT_0000_19ea_reg_B9_value = param_1;
  return 1;
}

/* ==== F_F57BE_set_reg_BA_Video_A_D f2b8:2c3e */
undefined2 __cdecl16far F_F57BE_set_reg_BA_Video_A_D(undefined2 param_1)
{
  DAT_0000_19ec_reg_BA_new = 1;
  DAT_0000_19ed = 0xba;
  DAT_0000_19ee_reg_BA_value = param_1;
  return 1;
}

/* ==== F_F57DD_set_reg_BB f2b8:2c5d */
undefined2 __cdecl16far F_F57DD_set_reg_BB(undefined2 param_1)
{
  DAT_0000_1a04_reg_BB_new = 1;
  DAT_0000_1a05 = 0xbb;
  DAT_0000_1a06_reg_BB_value = param_1;
  return 1;
}

/* ==== F_F57FC_set_reg_BC f2b8:2c7c */
undefined2 __cdecl16far F_F57FC_set_reg_BC(undefined2 param_1)
{
  DAT_0000_1a08_reg_BC_new = 1;
  DAT_0000_1a09 = 0xbc;
  DAT_0000_1a0a_reg_BC_value = param_1;
  return 1;
}

/* ==== F_F581B_set_reg_C0_PRD_PHOTO f2b8:2c9b */
undefined2 __cdecl16far F_F581B_set_reg_C0_PRD_PHOTO(undefined2 param_1)
{
  DAT_0000_19f0_reg_C0_new = 1;
  DAT_0000_19f1 = 0xc0;
  DAT_0000_19f2_reg_C0_value = param_1;
  return 1;
}

/* ==== F_F583A_set_reg_C1_VideoPrinter f2b8:2cba */
/* BRANCH LOST at F2B8:2CDF (other way: sub ax, ax) */
undefined2 __cdecl16far F_F583A_set_reg_C1_VideoPrinter(undefined2 param_1)
{
  DAT_0000_19f4_reg_C1_new = 1;
  DAT_0000_19f5 = 0xc1;
  DAT_0000_19f6_reg_C1_value = param_1;
  return 1;
}

/* ==== F_F5865_set_reg_D0_V_BLK f2b8:2ce5 */
void __cdecl16far F_F5865_set_reg_D0_V_BLK(void)
{
  DAT_0000_19f8_reg_D0_new = 1;
  DAT_0000_19f9 = 0xd0;
  DAT_0000_19fa_reg_D0_value = 1;
  return;
}

/* ==== F_F5881_set_reg_D1 f2b8:2d01 */
void __cdecl16far F_F5881_set_reg_D1(undefined2 param_1)
{
  DAT_0000_1a00_reg_D1_new = 1;
  DAT_0000_1a01 = 0xd1;
  DAT_0000_1a02_reg_D1_value = param_1;
  return;
}

/* ==== F_F589D_set_reg_F3_PcdStatus f2b8:2d1d */
void __cdecl16far F_F589D_set_reg_F3_PcdStatus(undefined2 param_1)
{
  DAT_0000_1a28_reg_F3_new = 1;
  DAT_0000_1a29 = 0xf3;
  DAT_0000_1a2a_reg_F3_value = param_1;
  return;
}

/* ==== F_F58B9_set_reg_F2_PcdMode f2b8:2d39 */
void __cdecl16far F_F58B9_set_reg_F2_PcdMode(undefined2 param_1)
{
  DAT_0000_1a2c_reg_F2_new = 1;
  DAT_0000_1a2d = 0xf2;
  DAT_0000_1a2e_reg_F2_value = param_1;
  return;
}

/* ==== F_F58D5_set_reg_F4_PcdWarning f2b8:2d55 */
void __cdecl16far F_F58D5_set_reg_F4_PcdWarning(undefined2 param_1)
{
  DAT_0000_1a30_reg_F4_new = 1;
  DAT_0000_1a31 = 0xf4;
  DAT_0000_1a32_reg_F4_value = param_1;
  return;
}

/* ==== F_F58F1_set_reg_F0_VsitfStatus f2b8:2d71 */
void __cdecl16far F_F58F1_set_reg_F0_VsitfStatus(undefined2 param_1)
{
  DAT_0000_1a0c_reg_F0_new = 1;
  DAT_0000_1a0d = 0xf0;
  DAT_0000_1a0e_reg_F0_value = param_1;
  return;
}

/* ==== F_F590D_set_reg_F1_VentLockMode f2b8:2d8d */
void __cdecl16far F_F590D_set_reg_F1_VentLockMode(undefined2 param_1)
{
  DAT_0000_1a10_reg_F1_new = 1;
  DAT_0000_1a11 = 0xf1;
  DAT_0000_1a12_reg_F1_value = param_1;
  return;
}

/* ==== F_F5929_set_reg_C2_EsitfStatus f2b8:2da9 */
void __cdecl16far F_F5929_set_reg_C2_EsitfStatus(undefined2 param_1)
{
  DAT_0000_1a14_reg_C2_new = 1;
  DAT_0000_1a15 = 0xc2;
  DAT_0000_1a16_reg_C2_value = param_1;
  return;
}

/* ==== F_F5945_set_reg_C3_EsitfExt f2b8:2dc5 */
void __cdecl16far F_F5945_set_reg_C3_EsitfExt(undefined2 param_1)
{
  DAT_0000_1a18_reg_C3_new = 1;
  DAT_0000_1a19 = 0xc3;
  DAT_0000_1a1a_reg_C3_value = param_1;
  return;
}

/* ==== F_F5961_set_reg_C4_EsitfCh f2b8:2de1 */
void __cdecl16far F_F5961_set_reg_C4_EsitfCh(undefined2 param_1)
{
  DAT_0000_1a1c_reg_C4_new = 1;
  DAT_0000_1a1d = 0xc4;
  DAT_0000_1a1e_reg_C4_value = param_1;
  return;
}

/* ==== F_F597D_set_reg_C5_EsitfPort f2b8:2dfd */
void __cdecl16far F_F597D_set_reg_C5_EsitfPort(undefined2 param_1)
{
  DAT_0000_1a20_reg_C5_new = 1;
  DAT_0000_1a21 = 0xc5;
  DAT_0000_1a22_reg_C5_value = param_1;
  return;
}

/* ==== F_F5999_set_reg_C6_EsitfErr f2b8:2e19 */
void __cdecl16far F_F5999_set_reg_C6_EsitfErr(void)
{
  DAT_0000_1a24_reg_C6_new = 1;
  DAT_0000_1a25 = 0xc6;
  DAT_0000_1a26_reg_C6_value = 1;
  return;
}

/* ==== F_F59B5_set_reg_D4_BcxMode f2b8:2e35 */
void __cdecl16far F_F59B5_set_reg_D4_BcxMode(undefined2 param_1)
{
  DAT_0000_1a38_reg_D4_new = 1;
  DAT_0000_1a39 = 0xd4;
  DAT_0000_1a3a_reg_D4_value = param_1;
  return;
}

/* ==== F_F59D1_set_reg_D5_BcxPosMode f2b8:2e51 */
void __cdecl16far F_F59D1_set_reg_D5_BcxPosMode(undefined2 param_1)
{
  DAT_0000_1a3c_reg_D5_new = 1;
  DAT_0000_1a3d = 0xd5;
  DAT_0000_1a3e_reg_D5_value = param_1;
  return;
}

/* ==== F_F59ED_set_reg_D6_BcxCh f2b8:2e6d */
void __cdecl16far F_F59ED_set_reg_D6_BcxCh(undefined2 param_1)
{
  DAT_0000_1a40_reg_D6_new = 1;
  DAT_0000_1a41 = 0xd6;
  DAT_0000_1a42_reg_D6_value = param_1;
  return;
}

/* ==== F_F5A09_set_reg_D7_BcxSignal f2b8:2e89 */
void __cdecl16far F_F5A09_set_reg_D7_BcxSignal(undefined2 param_1)
{
  DAT_0000_1a44_reg_D7_new = 1;
  DAT_0000_1a45 = 0xd7;
  DAT_0000_1a46_reg_D7_value = param_1;
  return;
}

/* ==== F_F5A25_set_reg_D8_BcxTime f2b8:2ea5 */
void __cdecl16far F_F5A25_set_reg_D8_BcxTime(undefined2 param_1)
{
  DAT_0000_1a48_reg_D8_new = 1;
  DAT_0000_1a49 = 0xd8;
  DAT_0000_1a4a_reg_D8_value = param_1;
  return;
}

/* ==== F_F5A41_set_reg_D3_BcxStatus f2b8:2ec1 */
void __cdecl16far F_F5A41_set_reg_D3_BcxStatus(undefined2 param_1)
{
  DAT_0000_1a34_reg_D3_new = 1;
  DAT_0000_1a35 = 0xd3;
  DAT_0000_1a36_reg_D3_value = param_1;
  return;
}

/* ==== F_F5A5D_set_reg_D2_BcxLsp f2b8:2edd */
void __cdecl16far F_F5A5D_set_reg_D2_BcxLsp(undefined2 param_1)
{
  DAT_0000_1a4c_reg_D2_new = 1;
  DAT_0000_1a4d = 0xd2;
  DAT_0000_1a4e_reg_D2_value = param_1;
  return;
}

/* ==== F_F5A79_set_reg_DA_BcxHorGain f2b8:2ef9 */
void __cdecl16far F_F5A79_set_reg_DA_BcxHorGain(undefined2 param_1)
{
  DAT_0000_1a5c_reg_DA_new = 1;
  DAT_0000_1a5d = 0xda;
  DAT_0000_1a5e_reg_DA_value = param_1;
  return;
}

/* ==== F_F5A95_set_reg_DB_BcxVertGain f2b8:2f15 */
void __cdecl16far F_F5A95_set_reg_DB_BcxVertGain(undefined2 param_1)
{
  DAT_0000_1a60_reg_DB_new = 1;
  DAT_0000_1a61 = 0xdb;
  DAT_0000_1a62_reg_DB_value = param_1;
  return;
}

/* ==== F_F5AB1_set_reg_DC_BcxHorOffset f2b8:2f31 */
void __cdecl16far F_F5AB1_set_reg_DC_BcxHorOffset(undefined2 param_1)
{
  DAT_0000_1a54_reg_DC_new = 1;
  DAT_0000_1a55 = 0xdc;
  DAT_0000_1a56_reg_DC_value = param_1;
  return;
}

/* ==== F_F5ACD_set_reg_DD_BcxVertOffset f2b8:2f4d */
void __cdecl16far F_F5ACD_set_reg_DD_BcxVertOffset(undefined2 param_1)
{
  DAT_0000_1a58_reg_DD_new = 1;
  DAT_0000_1a59 = 0xdd;
  DAT_0000_1a5a_reg_DD_value = param_1;
  return;
}

/* ==== F_F5AE9_set_reg_19_FilaMode f2b8:2f69 */
void __cdecl16far F_F5AE9_set_reg_19_FilaMode(undefined2 param_1)
{
  DAT_0000_1a70_reg_19_new = 1;
  DAT_0000_1a71 = 0x19;
  _DAT_0000_1a72_reg_19_value = param_1;
  return;
}

/* ==== F_F5B05_send_reg_19_answer f2b8:2f85 */
void __cdecl16far F_F5B05_send_reg_19_answer(void)
{
  F_F897A_bus_send_2(_DAT_0000_1a72_reg_19_value != 0);
  return;
}

/* ==== F_F5B28_set_reg_E9_VT1 f2b8:2fa8 */
void __cdecl16far F_F5B28_set_reg_E9_VT1(undefined2 param_1)
{
  DAT_0000_1a74_reg_E9_new = 1;
  DAT_0000_1a75 = 0xe9;
  _DAT_0000_1a76_reg_E9_value = param_1;
  return;
}

/* ==== F_F5B44_set_reg_EA_VT3 f2b8:2fc4 */
void __cdecl16far F_F5B44_set_reg_EA_VT3(undefined2 param_1)
{
  DAT_0000_1a78_reg_EA_new = 1;
  DAT_0000_1a79 = 0xea;
  DAT_0000_1a7a_reg_EA_value = param_1;
  return;
}

/* ==== F_F5B60_set_reg_EB_ChamberPressure f2b8:2fe0 */
void __cdecl16far F_F5B60_set_reg_EB_ChamberPressure(undefined2 param_1)
{
  DAT_0000_1a7c_reg_EB_new = 1;
  DAT_0000_1a7d = 0xeb;
  DAT_0000_1a7e_reg_EB_value = param_1;
  return;
}

/* ==== F_F5B7C_set_reg_EC_GunPressure f2b8:2ffc */
void __cdecl16far F_F5B7C_set_reg_EC_GunPressure(undefined2 param_1)
{
  DAT_0000_1a80_reg_EC_new = 1;
  DAT_0000_1a81 = 0xec;
  DAT_0000_1a82_reg_EC_value = param_1;
  return;
}

/* ==== F_F5B98_set_reg_ED_SipMode f2b8:3018 */
void __cdecl16far F_F5B98_set_reg_ED_SipMode(undefined2 param_1)
{
  DAT_0000_1a84_reg_ED_new = 1;
  DAT_0000_1a85 = 0xed;
  DAT_0000_1a86_reg_ED_value = param_1;
  return;
}

/* ==== F_F5BB4_set_reg_EE_SipPowerMode f2b8:3034 */
void __cdecl16far F_F5BB4_set_reg_EE_SipPowerMode(undefined2 param_1)
{
  DAT_0000_1a88_reg_EE_new = 1;
  DAT_0000_1a89 = 0xee;
  DAT_0000_1a8a_reg_EE_value = param_1;
  return;
}

/* ==== F_F5BD0_set_reg_EF_UHV_ProtectionMode f2b8:3050 */
void __cdecl16far F_F5BD0_set_reg_EF_UHV_ProtectionMode(undefined2 param_1)
{
  DAT_0000_1a8c_reg_EF_new = 1;
  DAT_0000_1a8d = 0xef;
  DAT_0000_1a8e_reg_EF_value = param_1;
  return;
}

/* ==== F_F5BEC_set_reg_25_EmpMode f2b8:306c */
void __cdecl16far F_F5BEC_set_reg_25_EmpMode(undefined2 param_1)
{
  DAT_0000_1ae0_reg_25_new = 1;
  DAT_0000_1ae1 = 0x25;
  DAT_0000_1ae2_reg_25_value = param_1;
  return;
}

/* ==== F_F5C08_set_reg_FC_CRU_TSLD_HS_SHIC_StageTyp f2b8:3088 */
void __cdecl16far F_F5C08_set_reg_FC_CRU_TSLD_HS_SHIC_StageTyp(undefined2 param_1)
{
  DAT_0000_1ab4_reg_FC_new = 1;
  DAT_0000_1ab5 = 0xfc;
  DAT_0000_1ab6_reg_FC_value = param_1;
  return;
}

/* ==== F_F5C24_send_reg_78_answer f2b8:30a4 */
void __cdecl16far F_F5C24_send_reg_78_answer(void)
{
  undefined1 uVar1;
  if (DAT_0000_1ab6_reg_FC_value == 0) {
    uVar1 = 0;
  }
  else if (DAT_0000_1ab6_reg_FC_value == 1) {
    uVar1 = 1;
  }
  else if (DAT_0000_1ab6_reg_FC_value == 2) {
    uVar1 = 2;
  }
  else {
    if (DAT_0000_1ab6_reg_FC_value != 3) {
      return;
    }
    uVar1 = 3;
  }
  F_F897A_bus_send_2(uVar1);
  return;
}

/* ==== F_F5C66_set_reg_C7_AGB f2b8:30e6 */
void __cdecl16far F_F5C66_set_reg_C7_AGB(undefined2 param_1)
{
  DAT_0000_1ab8_reg_C7_new = 1;
  DAT_0000_1ab9 = 199;
  _DAT_0000_1aba_reg_C7_value = param_1;
  return;
}

/* ==== F_F5C82_set_reg_C8_OLWD_AdjMode f2b8:3102 */
void __cdecl16far F_F5C82_set_reg_C8_OLWD_AdjMode(undefined2 param_1)
{
  DAT_0000_1abc_reg_C8_new = 1;
  DAT_0000_1abd = 200;
  _DAT_0000_1abe_reg_C8_value = param_1;
  return;
}

/* ==== F_F5C9E_set_reg_C9_AD_AdjMode f2b8:311e */
void __cdecl16far F_F5C9E_set_reg_C9_AD_AdjMode(undefined2 param_1)
{
  DAT_0000_1ac0_reg_C9_new = 1;
  DAT_0000_1ac1 = 0xc9;
  _DAT_0000_1ac2_reg_C9_value = param_1;
  return;
}

/* ==== F_F5CBA_set_reg_CA_Zsensor_AdjMode f2b8:313a */
void __cdecl16far F_F5CBA_set_reg_CA_Zsensor_AdjMode(undefined2 param_1)
{
  DAT_0000_1ac4_reg_CA_new = 1;
  DAT_0000_1ac5 = 0xca;
  _DAT_0000_1ac6_reg_CA_value = param_1;
  return;
}

/* ==== F_F5CD6_set_reg_CB_StigXWobbMode f2b8:3156 */
void __cdecl16far F_F5CD6_set_reg_CB_StigXWobbMode(undefined2 param_1)
{
  DAT_0000_1ac8_reg_CB_new = 1;
  DAT_0000_1ac9 = 0xcb;
  _DAT_0000_1aca_reg_CB_value = param_1;
  return;
}

/* ==== F_F5CF2_set_reg_CC_StigYWobbMode f2b8:3172 */
void __cdecl16far F_F5CF2_set_reg_CC_StigYWobbMode(undefined2 param_1)
{
  DAT_0000_1acc_reg_CC_new = 1;
  DAT_0000_1acd = 0xcc;
  _DAT_0000_1ace_reg_CC_value = param_1;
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
  DAT_0000_0486_something_new = 1;
  return;
}

/* ==== F_F5D47_is_something_new f2b8:31c7 */
undefined1 __cdecl16far F_F5D47_is_something_new(void)
{
  return DAT_0000_0486_something_new;
}

/* ==== F_F5D58_clear_new_marks f2b8:31d8 */
void __cdecl16far F_F5D58_clear_new_marks(void)
{
  undefined1 *local_a;
  int local_4;
  local_a = &DAT_0000_18b4_reg_00_new;
  for (local_4 = 0; local_4 < 0x8e; local_4 = local_4 + 1) {
    *local_a = 0;
    local_a = (undefined1 *)CONCAT22(local_a._2_2_,(undefined1 *)local_a + 4);
  }
  DAT_0000_0486_something_new = 0;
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

/* ==== F_F610C_lut_hold f5d9:037c */
void __cdecl16far F_F610C_lut_hold(void)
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
    DAT_0000_26ca_memory_mode = 0;
  }
  else if (param_1 == 1) {
    F_F68AA_port218_bit3_on();
    DAT_0000_26ca_memory_mode = 1;
  }
  return;
}

/* ==== F_F62C0_get_memory_mode f5d9:0530 */
undefined2 __cdecl16far F_F62C0_get_memory_mode(void)
{
  return DAT_0000_26ca_memory_mode;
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
  if (DAT_0000_04f8_text_attribute != 0) {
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
    if (DAT_0000_04f8_text_attribute != 0) {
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
    if (DAT_0000_04f8_text_attribute != 0) {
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
  DAT_0000_04f8_text_attribute = param_1;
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
  if (DAT_0000_26ce_freeze_pending == 1) {
    do {
      bVar1 = in(0xf800);
    } while ((bVar1 & 0x80) != 0);
    F_F6775_frame_interrupt_on();
    DAT_0000_26ce_freeze_pending = 0;
  }
  return;
}

/* ==== F_F67C6_set_freeze_pending f5d9:0a36 */
void __cdecl16far F_F67C6_set_freeze_pending(undefined2 param_1)
{
  DAT_0000_26ce_freeze_pending = param_1;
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
  DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy | 1;
  out(0x218,DAT_0000_26cc_port218_copy);
  return DAT_0000_26cc_port218_copy;
}

/* ==== F_F6862_port218_bit0_off f5d9:0ad2 */
byte __cdecl16far F_F6862_port218_bit0_off(void)
{
  DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0xfe;
  out(0x218,DAT_0000_26cc_port218_copy);
  return DAT_0000_26cc_port218_copy;
}

/* ==== F_F687A_port218_bit1_off f5d9:0aea */
byte __cdecl16far F_F687A_port218_bit1_off(void)
{
  DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0xfd;
  out(0x218,DAT_0000_26cc_port218_copy);
  return DAT_0000_26cc_port218_copy;
}

/* ==== F_F6892_port218_bit1_on f5d9:0b02 */
byte __cdecl16far F_F6892_port218_bit1_on(void)
{
  DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy | 2;
  out(0x218,DAT_0000_26cc_port218_copy);
  return DAT_0000_26cc_port218_copy;
}

/* ==== F_F68AA_port218_bit3_on f5d9:0b1a */
byte __cdecl16far F_F68AA_port218_bit3_on(void)
{
  DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy | 8;
  out(0x218,DAT_0000_26cc_port218_copy);
  return DAT_0000_26cc_port218_copy;
}

/* ==== F_F68C2_port218_bit3_off f5d9:0b32 */
byte __cdecl16far F_F68C2_port218_bit3_off(void)
{
  DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0xf7;
  out(0x218,DAT_0000_26cc_port218_copy);
  return DAT_0000_26cc_port218_copy;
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
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f | 0xe0;
    out(0x218,DAT_0000_26cc_port218_copy);
    F_F6B33_is_mains_60Hz();
    uVar1 = 0;
    break;
  case 0xf692d:
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f;
    out(0x218,DAT_0000_26cc_port218_copy);
    F_F6B33_is_mains_60Hz();
    uVar1 = 0xc;
    break;
  case 0xf694d:
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f;
    out(0x218,DAT_0000_26cc_port218_copy);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0x51;
    }
    else {
      uVar1 = 0x55;
    }
    break;
  case 0xf696d:
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f | 0x20;
    goto LAB_f000_6977;
  case 0xf6992:
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f | 0x20;
    out(0x218,DAT_0000_26cc_port218_copy);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0xe2;
    }
    else {
      uVar1 = 0xe6;
    }
    break;
  case 0xf69b5:
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f | 0x60;
    out(0x218,DAT_0000_26cc_port218_copy);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0xeb;
    }
    else {
      uVar1 = 0xef;
    }
    break;
  case 0xf69d8:
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f | 0x80;
LAB_f000_6977:
    out(0x218,DAT_0000_26cc_port218_copy);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 0x9a;
    }
    else {
      uVar1 = 0x9e;
    }
    break;
  case 0xf69e4:
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f | 0x20;
    out(0x218,DAT_0000_26cc_port218_copy);
    iVar2 = F_F6B33_is_mains_60Hz();
    if (iVar2 == 0) {
      uVar1 = 10;
    }
    else {
      uVar1 = 0xe;
    }
    break;
  case 0xf6a07:
    DAT_0000_26cc_port218_copy = DAT_0000_26cc_port218_copy & 0x1f | 0x60;
    out(0x218,DAT_0000_26cc_port218_copy);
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
  DAT_0000_26cd_port210_copy = DAT_0000_26cd_port210_copy & 0xf0 | param_1 & 0xf;
  out(0x210,DAT_0000_26cd_port210_copy);
  return DAT_0000_26cd_port210_copy;
}

/* ==== F_F6A50_out_210_bit7 f5d9:0cc0 */
byte __cdecl16far F_F6A50_out_210_bit7(char param_1)
{
  if (param_1 == '\0') {
    DAT_0000_26cd_port210_copy = DAT_0000_26cd_port210_copy & 0x7f;
  }
  else {
    DAT_0000_26cd_port210_copy = DAT_0000_26cd_port210_copy | 0x80;
  }
  out(0x210,DAT_0000_26cd_port210_copy);
  return DAT_0000_26cd_port210_copy;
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
  DAT_0000_26d0_mains_60hz = param_1;
  return;
}

/* ==== F_F6B33_is_mains_60Hz f5d9:0da3 */
undefined2 __cdecl16far F_F6B33_is_mains_60Hz(void)
{
  return DAT_0000_26d0_mains_60hz;
}

/* ==== F_F6B42_out_170_mag_code f5d9:0db2 */
undefined1 __cdecl16far F_F6B42_out_170_mag_code(undefined1 param_1)
{
  out(0x170,param_1);
  return param_1;
}

/* ==== F_F6B55_wait_queue_room f6b5:0005 */
undefined2 __cdecl16far F_F6B55_wait_queue_room(undefined2 param_1,undefined2 param_2)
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

/* ==== F_F6C73_copy_bytes_unused f6b5:0123 */
void __cdecl16far F_F6C73_copy_bytes_unused(undefined4 param_1,undefined4 param_2,int param_3)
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
      uVar1 = F_F6F9D_photo_text_set_inverse(param_2);
      break;
    case 0xf6d1a:
      uVar1 = F_F7011_photo_text_init();
      break;
    case 0xf6d21:
      uVar1 = F_F70F7_photo_text_clear_values();
      break;
    case 0xf6d28:
      uVar1 = F_F722C_set_accv(cVar2);
      break;
    case 0xf6d32:
      uVar1 = F_F7302_set_magnification(cVar2);
      break;
    case 0xf6d3c:
      uVar1 = F_F77FB_set_wd(param_2);
      break;
    case 0xf6d46:
      uVar1 = F_F78FA_set_cl_for_spot_size(param_2);
      break;
    case 0xf6d50:
      uVar1 = F_F764A_set_title(param_3,param_4);
      break;
    case 0xf6d60:
      uVar1 = F_F7505_set_photo_number(param_3,param_4);
      break;
    case 0xf6d6c:
      uVar1 = F_F76E4_set_second_text(param_3,param_4);
      break;
    case 0xf6d78:
      uVar1 = F_F7A22_set_signal(cVar2);
      break;
    case 0xf6d81:
      uVar1 = F_F7A46_set_gain_filter(cVar2);
      break;
    case 0xf6d8a:
      uVar1 = F_F7B40_set_pressure(param_2);
      break;
    case 0xf6d93:
      uVar1 = F_F7203_show_accv(param_2);
      break;
    case 0xf6d9c:
      uVar1 = F_F72D9_show_magnification(param_2);
      break;
    case 0xf6da5:
      F_F73BB_show_scale_value(param_2);
      uVar1 = F_F7458_show_scale_bar(param_2);
      break;
    case 0xf6db7:
      uVar1 = F_F74DC_show_photo_number(param_2);
      break;
    case 0xf6dc0:
      uVar1 = F_F75C7_show_last_field(param_2);
      break;
    case 0xf6dc9:
      uVar1 = F_F75F0_choose_last_field(cVar2);
      break;
    case 0xf6dd2:
      uVar1 = F_F79A9_choose_signal_or_pressure(cVar2);
      break;
    case 0xf6ddb:
      uVar1 = F_F6F39_photo_text_clear_lines();
      break;
    case 0xf6de1:
      uVar1 = F_F7B84_photo_text_show_label((undefined1 *)CONCAT22(param_4,param_3));
      break;
    case 0xf6dee:
      uVar1 = F_F7C96_photo_text_field_mask(param_2);
    }
  }
  return uVar1;
}

/* ==== F_F6DFA_photo_text_draw f6cb:014a */
void __cdecl16far F_F6DFA_photo_text_draw(void)
{
  F_F7154_photo_text_draw_all();
  return;
}

/* ==== F_F6E0A_photo_text_refresh f6cb:015a */
void __cdecl16far F_F6E0A_photo_text_refresh(void)
{
  if (DAT_0000_0508_accv_new != 0) {
    if (DAT_0000_0506_accv_shown != 0) {
      F_F719B_draw_accv();
    }
    DAT_0000_0508_accv_new = 0;
  }
  if (DAT_0000_074c_mag_new != 0) {
    if (DAT_0000_074a_mag_shown != 0) {
      F_F7270_draw_magnification();
    }
    if (DAT_0000_0f4a_scale_shown != 0) {
      F_F7346_draw_scale_value();
      F_F73E4_draw_scale_bar();
    }
    DAT_0000_074c_mag_new = 0;
  }
  if (DAT_0000_1044_number_new != 0) {
    if (DAT_0000_1042_number_shown != 0) {
      F_F7481_draw_photo_number();
    }
    DAT_0000_1044_number_new = 0;
  }
  if (DAT_0000_106a_title_new != 0) {
    if ((DAT_0000_1064_last_field_choice == '\0') && (DAT_0000_1052_last_field_shown != 0)) {
      F_F759D_blank_last_field();
      F_F7619_draw_title();
    }
    DAT_0000_106a_title_new = 0;
  }
  if (DAT_0000_1088_second_new != 0) {
    if ((DAT_0000_1064_last_field_choice == '\x01') && (DAT_0000_1052_last_field_shown != 0)) {
      F_F76B3_draw_second_text();
    }
    DAT_0000_1088_second_new = 0;
  }
  if (DAT_0000_110a_wd_new != 0) {
    if ((DAT_0000_1064_last_field_choice == '\x02') && (DAT_0000_1052_last_field_shown != 0)) {
      F_F7765_draw_wd();
    }
    DAT_0000_110a_wd_new = 0;
  }
  if (DAT_0000_1116_spot_new != 0) {
    if ((DAT_0000_1064_last_field_choice == '\x02') && (DAT_0000_1052_last_field_shown != 0)) {
      F_F783F_draw_spot_size();
    }
    DAT_0000_1116_spot_new = 0;
  }
  if (DAT_0000_12b6_signal_new != 0) {
    if (((DAT_0000_1064_last_field_choice == '\x02') && (DAT_0000_12b0_signal_or_pressure == '\0')) && (DAT_0000_1052_last_field_shown != 0)) {
      F_F79D8_draw_signal_name();
    }
    DAT_0000_12b6_signal_new = 0;
  }
  if (DAT_0000_1372_pressure_new != 0) {
    if (((DAT_0000_1064_last_field_choice == '\x02') && (DAT_0000_12b0_signal_or_pressure == '\x01')) && (DAT_0000_1052_last_field_shown != 0)) {
      F_F7A78_draw_pressure();
    }
    DAT_0000_1372_pressure_new = 0;
  }
  return;
}

/* ==== F_F6F39_photo_text_clear_lines f6cb:0289 */
void __cdecl16far F_F6F39_photo_text_clear_lines(void)
{
  F_F66F9_set_text_attribute(0);
  F_F65D9_put_string((char *)0x400f7a,(byte)DAT_0000_0500_text_start_columns,(byte)_DAT_0000_0502_text_start_rows);
  F_F65D9_put_string((char *)0x400fa3,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 1);
  F_F65D9_put_string((char *)0x400fcc,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 2);
  F_F65D9_put_string((char *)0x400ff5,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 3);
  return;
}

/* ==== F_F6F9D_photo_text_set_inverse f6cb:02ed */
void __cdecl16far F_F6F9D_photo_text_set_inverse(int param_1)
{
  if (DAT_0000_04fc_field_attribute != param_1) {
    DAT_0000_04fc_field_attribute = param_1;
    F_F66F9_set_text_attribute(param_1);
    F_F65D9_put_string((char *)0x40101e,(byte)DAT_0000_0500_text_start_columns,(byte)_DAT_0000_0502_text_start_rows);
    F_F65D9_put_string((char *)0x401047,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 1);
    F_F65D9_put_string((char *)0x401070,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 2);
    F_F65D9_put_string((char *)0x401099,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 3);
    F_F7154_photo_text_draw_all();
  }
  return;
}

/* ==== F_F7011_photo_text_init f6cb:0361 */
void __cdecl16far F_F7011_photo_text_init(void)
{
  DAT_0000_04fe_mode_reset = 0;
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x4010c2,(byte)DAT_0000_0500_text_start_columns,(byte)_DAT_0000_0502_text_start_rows);
  F_F65D9_put_string((char *)0x4010eb,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 1);
  F_F65D9_put_string((char *)0x401114,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 2);
  F_F65D9_put_string((char *)0x40113d,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 3);
  F_F7250_clear_accv(0);
  F_F7326_clear_magnification(0);
  F_F7540_clear_photo_number(0);
  F_F7685_clear_title(0);
  F_F771F_clear_second_text(0);
  F_F781F_clear_wd(0);
  F_F791E_clear_spot_size(0);
  F_F7A58_clear_signal(0);
  F_F7B64_clear_pressure(0);
  DAT_0000_0504_accv_field_on = 1;
  DAT_0000_0748_mag_field_on = 1;
  DAT_0000_1040_number_field_on = 1;
  DAT_0000_1066_title_field_on = 1;
  DAT_0000_1084_second_field_on = 1;
  DAT_0000_1106_wd_field_on = 1;
  _DAT_0000_1112_spot_field_on = 1;
  DAT_0000_12b2_signal_field_on = 1;
  DAT_0000_136e_pressure_field_on = 1;
  F_F7154_photo_text_draw_all();
  return;
}

/* ==== F_F70F7_photo_text_clear_values f6cb:0447 */
void __cdecl16far F_F70F7_photo_text_clear_values(void)
{
  DAT_0000_04fe_mode_reset = 1;
  F_F7250_clear_accv(1);
  F_F7326_clear_magnification(1);
  F_F7540_clear_photo_number(1);
  F_F7685_clear_title(1);
  F_F771F_clear_second_text(1);
  F_F781F_clear_wd(1);
  F_F791E_clear_spot_size(1);
  F_F7A58_clear_signal(1);
  F_F7B64_clear_pressure(1);
  return;
}

/* ==== F_F7154_photo_text_draw_all f6cb:04a4 */
void __cdecl16far F_F7154_photo_text_draw_all(void)
{
  if (DAT_0000_0506_accv_shown != 0) {
    F_F719B_draw_accv();
  }
  if (DAT_0000_074a_mag_shown != 0) {
    F_F7270_draw_magnification();
  }
  if (DAT_0000_0f4a_scale_shown != 0) {
    F_F7346_draw_scale_value();
    F_F73E4_draw_scale_bar();
  }
  if (DAT_0000_1042_number_shown != 0) {
    F_F7481_draw_photo_number();
  }
  if (DAT_0000_1052_last_field_shown != 0) {
    F_F756E_draw_last_field();
  }
  return;
}

/* ==== F_F719B_draw_accv f6cb:04eb */
void __cdecl16far F_F719B_draw_accv(void)
{
  if (DAT_0000_0504_accv_field_on != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_050a_accv_code * 4 + 0x110),
                                        (char *)*(undefined2 *)((uint)DAT_0000_050a_accv_code * 4 + 0x10e)),
                       (byte)_DAT_0000_050c_accv_column,(byte)((uint3)_DAT_0000_050c_accv_column >> 8));
  }
  return;
}

/* ==== F_F71D9_blank_accv f6cb:0529 */
void __cdecl16far F_F71D9_blank_accv(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x401166,(byte)_DAT_0000_050c_accv_column,(byte)((uint3)_DAT_0000_050c_accv_column >> 8));
  return;
}

/* ==== F_F7203_show_accv f6cb:0553 */
void __cdecl16far F_F7203_show_accv(int param_1)
{
  if (DAT_0000_0506_accv_shown != param_1) {
    DAT_0000_0506_accv_shown = param_1;
    if (param_1 == 0) {
      F_F71D9_blank_accv();
    }
    else {
      F_F719B_draw_accv();
    }
  }
  return;
}

/* ==== F_F722C_set_accv f6cb:057c */
void __cdecl16far F_F722C_set_accv(undefined1 param_1)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    DAT_0000_050a_accv_code = param_1;
    DAT_0000_0508_accv_new = 1;
  }
  else {
    DAT_0000_050b_accv_code_high = param_1;
  }
  return;
}

/* ==== F_F7250_clear_accv f6cb:05a0 */
void __cdecl16far F_F7250_clear_accv(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_050b_accv_code_high = DAT_0000_050a_accv_code;
  }
  DAT_0000_050a_accv_code = DAT_0000_050b_accv_code_high;
  return;
}

/* ==== F_F7270_draw_magnification f6cb:05c0 */
void __cdecl16far F_F7270_draw_magnification(void)
{
  if (DAT_0000_0748_mag_field_on != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_074e_mag_code * 6 + 0x354),
                                        (char *)*(undefined2 *)((uint)DAT_0000_074e_mag_code * 6 + 0x352)),
                       (byte)_DAT_0000_0750_mag_column,(byte)((uint3)_DAT_0000_0750_mag_column >> 8));
  }
  return;
}

/* ==== F_F72AF_blank_magnification f6cb:05ff */
void __cdecl16far F_F72AF_blank_magnification(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x40116c,(byte)_DAT_0000_0750_mag_column,(byte)((uint3)_DAT_0000_0750_mag_column >> 8));
  return;
}

/* ==== F_F72D9_show_magnification f6cb:0629 */
void __cdecl16far F_F72D9_show_magnification(int param_1)
{
  if (DAT_0000_074a_mag_shown != param_1) {
    DAT_0000_074a_mag_shown = param_1;
    if (param_1 == 0) {
      F_F72AF_blank_magnification();
    }
    else {
      F_F7270_draw_magnification();
    }
  }
  return;
}

/* ==== F_F7302_set_magnification f6cb:0652 */
void __cdecl16far F_F7302_set_magnification(undefined1 param_1)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    DAT_0000_074e_mag_code = param_1;
    DAT_0000_074c_mag_new = 1;
  }
  else {
    DAT_0000_074f_mag_code_high = param_1;
  }
  return;
}

/* ==== F_F7326_clear_magnification f6cb:0676 */
void __cdecl16far F_F7326_clear_magnification(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_074f_mag_code_high = DAT_0000_074e_mag_code;
  }
  DAT_0000_074e_mag_code = DAT_0000_074f_mag_code_high;
  return;
}

/* ==== F_F7346_draw_scale_value f6cb:0696 */
void __cdecl16far F_F7346_draw_scale_value(void)
{
  if (DAT_0000_0748_mag_field_on != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F666C_put_chars(5,CONCAT22(0x40,(uint)*(byte *)((uint)DAT_0000_074e_mag_code * 6 + 0x356) * 5 + 0xb52),
                      (byte)_DAT_0000_0f4f_scale_text_column,(byte)((uint3)_DAT_0000_0f4f_scale_text_column >> 8));
  }
  return;
}

/* ==== F_F7391_blank_scale_value f6cb:06e1 */
void __cdecl16far F_F7391_blank_scale_value(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x401175,(byte)_DAT_0000_0f4f_scale_text_column,(byte)((uint3)_DAT_0000_0f4f_scale_text_column >> 8));
  return;
}

/* ==== F_F73BB_show_scale_value f6cb:070b */
void __cdecl16far F_F73BB_show_scale_value(int param_1)
{
  if (DAT_0000_0f4a_scale_shown != param_1) {
    DAT_0000_0f4a_scale_shown = param_1;
    if (param_1 == 0) {
      F_F7391_blank_scale_value();
    }
    else {
      F_F7346_draw_scale_value();
    }
  }
  return;
}

/* ==== F_F73E4_draw_scale_bar f6cb:0734 */
void __cdecl16far F_F73E4_draw_scale_bar(void)
{
  if (DAT_0000_0748_mag_field_on != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F666C_put_chars(8,CONCAT22(0x40,(uint)*(byte *)((uint)DAT_0000_074e_mag_code * 6 + 0x357) * 8 + 0xba0),
                      (byte)_DAT_0000_0f9d_scale_bar_column,(byte)((uint3)_DAT_0000_0f9d_scale_bar_column >> 8));
  }
  return;
}

/* ==== F_F742E_blank_scale_bar f6cb:077e */
void __cdecl16far F_F742E_blank_scale_bar(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x40117b,(byte)_DAT_0000_0f9d_scale_bar_column,(byte)((uint3)_DAT_0000_0f9d_scale_bar_column >> 8));
  return;
}

/* ==== F_F7458_show_scale_bar f6cb:07a8 */
void __cdecl16far F_F7458_show_scale_bar(int param_1)
{
  if (DAT_0000_0f98_scale_bar_shown != param_1) {
    DAT_0000_0f98_scale_bar_shown = param_1;
    if (param_1 == 0) {
      F_F742E_blank_scale_bar();
    }
    else {
      F_F73E4_draw_scale_bar();
    }
  }
  return;
}

/* ==== F_F7481_draw_photo_number f6cb:07d1 */
void __cdecl16far F_F7481_draw_photo_number(void)
{
  if (DAT_0000_1040_number_field_on != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)0x400c46,(byte)_DAT_0000_1050_number_column,(byte)((uint3)_DAT_0000_1050_number_column >> 8));
  }
  return;
}

/* ==== F_F74B2_blank_photo_number f6cb:0802 */
void __cdecl16far F_F74B2_blank_photo_number(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x401184,(byte)_DAT_0000_1050_number_column,(byte)((uint3)_DAT_0000_1050_number_column >> 8));
  return;
}

/* ==== F_F74DC_show_photo_number f6cb:082c */
void __cdecl16far F_F74DC_show_photo_number(int param_1)
{
  if (DAT_0000_1042_number_shown != param_1) {
    DAT_0000_1042_number_shown = param_1;
    if (param_1 == 0) {
      F_F74B2_blank_photo_number();
    }
    else {
      F_F7481_draw_photo_number();
    }
  }
  return;
}

/* ==== F_F7505_set_photo_number f6cb:0855 */
void __cdecl16far F_F7505_set_photo_number(char *param_1,undefined2 param_2)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    F_F8BE8_strcpy((char *)0x400c46,(char *)CONCAT22(param_2,param_1));
    DAT_0000_1044_number_new = 1;
  }
  else {
    F_F8BE8_strcpy((char *)0x400c4b,(char *)CONCAT22(param_2,param_1));
  }
  return;
}

/* ==== F_F7540_clear_photo_number f6cb:0890 */
void __cdecl16far F_F7540_clear_photo_number(int param_1)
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

/* ==== F_F756E_draw_last_field f6cb:08be */
void __cdecl16far F_F756E_draw_last_field(void)
{
  if (DAT_0000_1064_last_field_choice == '\0') {
    F_F7619_draw_title();
  }
  else if (DAT_0000_1064_last_field_choice == '\x01') {
    F_F76B3_draw_second_text();
  }
  else if (DAT_0000_1064_last_field_choice == '\x02') {
    F_F774D_draw_auto_data();
  }
  return;
}

/* ==== F_F759D_blank_last_field f6cb:08ed */
void __cdecl16far F_F759D_blank_last_field(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x400c56,(byte)_DAT_0000_1062_last_field_column,(byte)((uint3)_DAT_0000_1062_last_field_column >> 8));
  return;
}

/* ==== F_F75C7_show_last_field f6cb:0917 */
void __cdecl16far F_F75C7_show_last_field(int param_1)
{
  if (DAT_0000_1052_last_field_shown != param_1) {
    DAT_0000_1052_last_field_shown = param_1;
    if (param_1 == 0) {
      F_F759D_blank_last_field();
    }
    else {
      F_F756E_draw_last_field();
    }
  }
  return;
}

/* ==== F_F75F0_choose_last_field f6cb:0940 */
void __cdecl16far F_F75F0_choose_last_field(char param_1)
{
  if (DAT_0000_1064_last_field_choice != param_1) {
    DAT_0000_1064_last_field_choice = param_1;
    F_F759D_blank_last_field();
    if (DAT_0000_1052_last_field_shown != 0) {
      F_F756E_draw_last_field();
    }
  }
  return;
}

/* ==== F_F7619_draw_title f6cb:0969 */
void __cdecl16far F_F7619_draw_title(void)
{
  if (DAT_0000_1066_title_field_on != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)0x400c6c,(byte)_DAT_0000_1082_title_column,(byte)((uint3)_DAT_0000_1082_title_column >> 8));
  }
  return;
}

/* ==== F_F764A_set_title f6cb:099a */
void __cdecl16far F_F764A_set_title(char *param_1,undefined2 param_2)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    F_F8BE8_strcpy((char *)0x400c6c,(char *)CONCAT22(param_2,param_1));
    DAT_0000_106a_title_new = 1;
  }
  else {
    F_F8BE8_strcpy((char *)0x400c77,(char *)CONCAT22(param_2,param_1));
  }
  return;
}

/* ==== F_F7685_clear_title f6cb:09d5 */
void __cdecl16far F_F7685_clear_title(int param_1)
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

/* ==== F_F76B3_draw_second_text f6cb:0a03 */
void __cdecl16far F_F76B3_draw_second_text(void)
{
  if (DAT_0000_1084_second_field_on != 0) {
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)0x400c8a,(byte)_DAT_0000_109e_second_column,(byte)((uint3)_DAT_0000_109e_second_column >> 8));
  }
  return;
}

/* ==== F_F76E4_set_second_text f6cb:0a34 */
void __cdecl16far F_F76E4_set_second_text(char *param_1,undefined2 param_2)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    F_F8BE8_strcpy((char *)0x400c8a,(char *)CONCAT22(param_2,param_1));
    DAT_0000_1088_second_new = 1;
  }
  else {
    F_F8BE8_strcpy((char *)0x400c94,(char *)CONCAT22(param_2,param_1));
  }
  return;
}

/* ==== F_F771F_clear_second_text f6cb:0a6f */
void __cdecl16far F_F771F_clear_second_text(int param_1)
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

/* ==== F_F774D_draw_auto_data f6cb:0a9d */
void __cdecl16far F_F774D_draw_auto_data(void)
{
  F_F7765_draw_wd();
  F_F783F_draw_spot_size();
  F_F793E_draw_signal_or_pressure();
  return;
}

/* ==== F_F7765_draw_wd f6cb:0ab5 */
void __cdecl16far F_F7765_draw_wd(void)
{
  uint uVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined1 uVar3;
  char local_1a;
  char local_19;
  char local_16 [20];
  if (DAT_0000_1106_wd_field_on != 0) {
    uVar1 = DAT_0000_110c_wd_value + 5;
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
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_1110_wd_column,
                       (byte)((uint3)_DAT_0000_1110_wd_column >> 8));
  }
  return;
}

/* ==== F_F77FB_set_wd f6cb:0b4b */
void __cdecl16far F_F77FB_set_wd(undefined2 param_1)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    DAT_0000_110c_wd_value = param_1;
    DAT_0000_110a_wd_new = 1;
  }
  else {
    DAT_0000_110e_wd_value_high = param_1;
  }
  return;
}

/* ==== F_F781F_clear_wd f6cb:0b6f */
void __cdecl16far F_F781F_clear_wd(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_110e_wd_value_high = DAT_0000_110c_wd_value;
  }
  DAT_0000_110c_wd_value = DAT_0000_110e_wd_value_high;
  return;
}

/* ==== F_F783F_draw_spot_size f6cb:0b8f */
void __cdecl16far F_F783F_draw_spot_size(void)
{
  int iVar1;
  undefined2 unaff_SS;
  undefined1 uVar2;
  uint local_1c;
  char local_1a;
  char local_19;
  char local_16 [20];
  if (_DAT_0000_1112_spot_field_on != 0) {
    local_1c = 0;
    while (((int)local_1c < 100 &&
           ((*(uint *)(local_1c * 4 + 0xd1e) < DAT_0000_1118_cl_value ||
            (DAT_0000_1118_cl_value < *(uint *)(local_1c * 4 + 0xd20)))))) {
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
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_111c_spot_column,
                       (byte)((uint3)_DAT_0000_111c_spot_column >> 8));
  }
  return;
}

/* ==== F_F78FA_set_cl_for_spot_size f6cb:0c4a */
void __cdecl16far F_F78FA_set_cl_for_spot_size(undefined2 param_1)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    DAT_0000_1118_cl_value = param_1;
    DAT_0000_1116_spot_new = 1;
  }
  else {
    DAT_0000_111a_cl_value_high = param_1;
  }
  return;
}

/* ==== F_F791E_clear_spot_size f6cb:0c6e */
void __cdecl16far F_F791E_clear_spot_size(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_111a_cl_value_high = DAT_0000_1118_cl_value;
  }
  DAT_0000_1118_cl_value = DAT_0000_111a_cl_value_high;
  return;
}

/* ==== F_F793E_draw_signal_or_pressure f6cb:0c8e */
void __cdecl16far F_F793E_draw_signal_or_pressure(void)
{
  if ((DAT_0000_12b2_signal_field_on == 1) && (DAT_0000_136e_pressure_field_on == 1)) {
    if (DAT_0000_12b0_signal_or_pressure == '\0') {
LAB_f000_7964:
      F_F79D8_draw_signal_name();
      return;
    }
    if (DAT_0000_12b0_signal_or_pressure != '\x01') {
      return;
    }
  }
  else {
    if (DAT_0000_12b2_signal_field_on != 0) goto LAB_f000_7964;
    if (DAT_0000_136e_pressure_field_on == 0) {
      return;
    }
  }
  F_F7A78_draw_pressure();
  return;
}

/* ==== F_F797F_blank_signal_or_pressure f6cb:0ccf */
void __cdecl16far F_F797F_blank_signal_or_pressure(void)
{
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x40118f,(byte)_DAT_0000_12ae_signal_or_pressure_column,(byte)((uint3)_DAT_0000_12ae_signal_or_pressure_column >> 8));
  return;
}

/* ==== F_F79A9_choose_signal_or_pressure f6cb:0cf9 */
void __cdecl16far F_F79A9_choose_signal_or_pressure(undefined1 param_1)
{
  DAT_0000_12b0_signal_or_pressure = param_1;
  if (((DAT_0000_1064_last_field_choice == '\x02') && (DAT_0000_04fe_mode_reset == 0)) && (DAT_0000_1052_last_field_shown == 1)) {
    F_F797F_blank_signal_or_pressure();
    F_F793E_draw_signal_or_pressure();
  }
  return;
}

/* ==== F_F79D8_draw_signal_name f6cb:0d28 */
void __cdecl16far F_F79D8_draw_signal_name(void)
{
  if (DAT_0000_12b2_signal_field_on != 0) {
    if (0x15 < DAT_0000_12b8_signal_code) {
      DAT_0000_12b8_signal_code = 0x15;
    }
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)CONCAT22(*(undefined2 *)((uint)DAT_0000_12b8_signal_code * 4 + 0xec0),
                                        (char *)*(undefined2 *)((uint)DAT_0000_12b8_signal_code * 4 + 0xebe)),
                       (byte)_DAT_0000_12ba_signal_column,(byte)((uint3)_DAT_0000_12ba_signal_column >> 8));
  }
  return;
}

/* ==== F_F7A22_set_signal f6cb:0d72 */
void __cdecl16far F_F7A22_set_signal(undefined1 param_1)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    DAT_0000_12b8_signal_code = param_1;
    DAT_0000_12b6_signal_new = 1;
  }
  else {
    DAT_0000_12b9_signal_code_high = param_1;
  }
  return;
}

/* ==== F_F7A46_set_gain_filter f6cb:0d96 */
void __cdecl16far F_F7A46_set_gain_filter(undefined1 param_1)
{
  DAT_0000_12bc_gain_filter_value = param_1;
  return;
}

/* ==== F_F7A58_clear_signal f6cb:0da8 */
void __cdecl16far F_F7A58_clear_signal(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_12b9_signal_code_high = DAT_0000_12b8_signal_code;
  }
  DAT_0000_12b8_signal_code = DAT_0000_12b9_signal_code_high;
  return;
}

/* ==== F_F7A78_draw_pressure f6cb:0dc8 */
void __cdecl16far F_F7A78_draw_pressure(void)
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
  if (DAT_0000_136e_pressure_field_on != 0) {
    if (999 < DAT_0000_1374_pressure_value) {
      DAT_0000_1374_pressure_value = 999;
    }
    uVar4 = (undefined1)((uint)unaff_SS >> 8);
    F_F8BE8_strcpy((char *)CONCAT13(uVar4,CONCAT12((char)unaff_SS,&local_1a)),(char *)0x401195);
    if (DAT_0000_1374_pressure_value != 0) {
      F_F8BAD_itoa(DAT_0000_1374_pressure_value,(char *)CONCAT13(uVar4,CONCAT12((char)unaff_SS,local_16)));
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
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F65D9_put_string((char *)CONCAT22(unaff_SS,&local_1a),(byte)_DAT_0000_1378_pressure_column,
                       (byte)((uint3)_DAT_0000_1378_pressure_column >> 8));
    F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
    F_F6585_put_char_attr(0x1a,DAT_0000_1378_pressure_column + 3,(byte)((uint3)_DAT_0000_1378_pressure_column >> 8));
  }
  return;
}

/* ==== F_F7B40_set_pressure f6cb:0e90 */
void __cdecl16far F_F7B40_set_pressure(undefined2 param_1)
{
  if (DAT_0000_04fe_mode_reset == 0) {
    DAT_0000_1374_pressure_value = param_1;
    DAT_0000_1372_pressure_new = 1;
  }
  else {
    DAT_0000_1376_pressure_value_high = param_1;
  }
  return;
}

/* ==== F_F7B64_clear_pressure f6cb:0eb4 */
void __cdecl16far F_F7B64_clear_pressure(int param_1)
{
  if (param_1 != 0) {
    DAT_0000_1376_pressure_value_high = DAT_0000_1374_pressure_value;
  }
  DAT_0000_1374_pressure_value = DAT_0000_1376_pressure_value_high;
  return;
}

/* ==== F_F7B84_photo_text_show_label f6cb:0ed4 */
void __cdecl16far F_F7B84_photo_text_show_label(undefined1 *param_1)
{
  undefined1 *puVar1;
  undefined2 uVar2;
  DAT_0000_050a_accv_code = *param_1;
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  puVar1 = (undefined1 *)param_1;
  DAT_0000_074e_mag_code = puVar1[1];
  F_F8BE8_strcpy((char *)0x400c46,(char *)CONCAT22(uVar2,puVar1 + 2));
  F_F8BE8_strcpy((char *)0x400c6c,(char *)CONCAT22(uVar2,puVar1 + 7));
  F_F8BE8_strcpy((char *)0x400c8a,(char *)CONCAT22(uVar2,puVar1 + 0x12));
  DAT_0000_110c_wd_value = CONCAT11(puVar1[0x1c],puVar1[0x1d]);
  DAT_0000_1118_cl_value = CONCAT11(puVar1[0x1e],puVar1[0x1f]);
  DAT_0000_12b8_signal_code = puVar1[0x20];
  DAT_0000_1374_pressure_value = CONCAT11(puVar1[0x21],puVar1[0x22]);
  F_F66F9_set_text_attribute(DAT_0000_04fc_field_attribute);
  F_F65D9_put_string((char *)0x401199,(byte)DAT_0000_0500_text_start_columns,(byte)_DAT_0000_0502_text_start_rows);
  F_F65D9_put_string((char *)0x4011c2,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 1);
  F_F65D9_put_string((char *)0x4011eb,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 2);
  F_F65D9_put_string((char *)0x401214,(byte)DAT_0000_0500_text_start_columns,DAT_0000_0502_text_start_rows + 3);
  F_F7154_photo_text_draw_all();
  return;
}

/* ==== F_F7C96_photo_text_field_mask f6cb:0fe6 */
void __cdecl16far F_F7C96_photo_text_field_mask(uint param_1)
{
  DAT_0000_0504_accv_field_on = param_1 & 0x8000;
  DAT_0000_0748_mag_field_on = param_1 & 0x4000;
  DAT_0000_1040_number_field_on = param_1 & 0x2000;
  DAT_0000_1066_title_field_on = param_1 & 0x1000;
  DAT_0000_1084_second_field_on = param_1 & 0x800;
  DAT_0000_1106_wd_field_on = param_1 & 0x400;
  _DAT_0000_1112_spot_field_on = param_1 & 0x200;
  DAT_0000_12b2_signal_field_on = param_1 & 0x100;
  DAT_0000_136e_pressure_field_on = param_1 & 0x80;
  if ((param_1 & 0x80) == 1) {
    DAT_0000_12b2_signal_field_on = 0;
  }
  return;
}

/* ==== F_F7D00_meter_show f7d0:0000 */
void __cdecl16far F_F7D00_meter_show(void)
{
  F_F7E9C_meter_save_text();
  DAT_0000_1640_meter_on = 1;
  F_F66F9_set_text_attribute(1);
  F_F65D9_put_string((char *)CONCAT22(DAT_0000_164a,DAT_0000_1648_meter_text_1_ptr),10,0x16);
  F_F65D9_put_string((char *)CONCAT22(DAT_0000_164e,DAT_0000_164c_meter_text_2_ptr),10,0x17);
  return;
}

/* ==== F_F7D4A_meter_hide f7d0:004a */
void __cdecl16far F_F7D4A_meter_hide(void)
{
  F_F7EF3_meter_restore_text();
  DAT_0000_1640_meter_on = 0;
  return;
}

/* ==== F_F7D60_is_meter_on f7d0:0060 */
undefined2 __cdecl16far F_F7D60_is_meter_on(void)
{
  return DAT_0000_1640_meter_on;
}

/* ==== F_F7D6F_meter_select f7d0:006f */
void __cdecl16far F_F7D6F_meter_select(int param_1)
{
  DAT_0000_163e_meter_choice = param_1;
  if (param_1 == 1) {
    if ((DAT_0000_1640_meter_on == 0) && (DAT_0000_1642_meter_allowed == 1)) {
      F_F7D00_meter_show();
    }
  }
  else if (DAT_0000_1640_meter_on == 1) {
    F_F7D4A_meter_hide();
  }
  return;
}

/* ==== F_F7DA6_get_meter_choice f7d0:00a6 */
undefined2 __cdecl16far F_F7DA6_get_meter_choice(void)
{
  return DAT_0000_163e_meter_choice;
}

/* ==== F_F7DB5_set_meter_wanted f7d0:00b5 */
void __cdecl16far F_F7DB5_set_meter_wanted(undefined2 param_1)
{
  DAT_0000_1642_meter_allowed = param_1;
  return;
}

/* ==== F_F7DC7_get_meter_wanted_unused f7d0:00c7 */
undefined2 __cdecl16far F_F7DC7_get_meter_wanted_unused(void)
{
  return DAT_0000_1642_meter_allowed;
}

/* ==== F_F7DD6_msg_61_meter_bars f7d0:00d6 */
void __cdecl16far F_F7DD6_msg_61_meter_bars(char param_1,char param_2)
{
  byte local_3;
  if ((((-9 < param_1) && (param_1 < '\t')) && (-9 < param_2)) && (param_2 < '\t')) {
    F_F66F9_set_text_attribute(1);
    DAT_0000_1644_meter_contrast = param_1;
    DAT_0000_1645_meter_brightness = param_2;
    if ((byte)DAT_0000_1646_meter_mark_column_1 == 0x15) {
      local_3 = 0x2b;
    }
    else {
      local_3 = 0x2d;
    }
    F_F6585_put_char_attr(local_3,(byte)DAT_0000_1646_meter_mark_column_1,0x16);
    if (DAT_0000_1646_meter_mark_column_1._1_1_ == 0x15) {
      local_3 = 0x2b;
    }
    else {
      local_3 = 0x2d;
    }
    F_F6585_put_char_attr(local_3,DAT_0000_1646_meter_mark_column_1._1_1_,0x17);
    _DAT_0000_1646_meter_mark_column_1 = CONCAT21(ram0x00001647,DAT_0000_1644_meter_contrast + 0x15U);
    F_F6585_put_char_attr(0x1b,DAT_0000_1644_meter_contrast + 0x15U,0x16);
    DAT_0000_1646_meter_mark_column_1 = CONCAT11(DAT_0000_1645_meter_brightness + 0x15U,(byte)DAT_0000_1646_meter_mark_column_1);
    F_F6585_put_char_attr(0x1b,DAT_0000_1645_meter_brightness + 0x15U,0x17);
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
  if (DAT_0000_2e87_bus_rx_end < DAT_0000_2dfc_bus_rx_read) {
    cVar1 = -DAT_0000_2e87_bus_rx_end;
  }
  else {
    cVar1 = -0x80 - DAT_0000_2e87_bus_rx_end;
  }
  local_4 = DAT_0000_2dfc_bus_rx_read + cVar1;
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
      local_4 = DAT_0000_2d52_bus_tx_write;
      *(byte *)(DAT_0000_2d52_bus_tx_write + 0x2954) = param_1;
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
      DAT_0000_2d52_bus_tx_write = local_4;
    }
  }
  return CONCAT11(uVar3,local_3);
}

/* ==== F_F7FFD_bus_queue_room f7ff:000d */
char __cdecl16far F_F7FFD_bus_queue_room(void)
{
  char cVar1;
  byte local_3;
  if (DAT_0000_2d52_bus_tx_write < DAT_0000_2df7_bus_tx_read) {
    cVar1 = -DAT_0000_2d52_bus_tx_write;
  }
  else {
    cVar1 = -0x80 - DAT_0000_2d52_bus_tx_write;
  }
  local_3 = DAT_0000_2df7_bus_tx_read + cVar1;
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
  if (DAT_0000_2dd4_bus_timer_on != '\0') {
    out(0x202,0);
    out(0xf812,0x35);
    DAT_0000_2dfd_bus_state_ticks = DAT_0000_2dfd_bus_state_ticks - 1;
    if (DAT_0000_2dfd_bus_state_ticks == 0) {
      DAT_0000_2dd4_bus_timer_on = '\0';
      if (DAT_0000_2e88_bus_state == -0x10) {
        DAT_0000_2df7_bus_tx_read = DAT_0000_2df6_bus_tx_next;
LAB_f000_8099:
        DAT_0000_2e88_bus_state = -4;
      }
      else if (DAT_0000_2e88_bus_state == -2) {
        DAT_0000_2e88_bus_state = -6;
      }
      else if (DAT_0000_2e88_bus_state == -0xd) {
        if (DAT_0000_2dfe_bus_repeat_wait != '\0') {
          DAT_0000_2e80_bus_retry = DAT_0000_2e80_bus_retry + 1;
          if (DAT_0000_2e80_bus_retry < 4) goto LAB_f000_8099;
          DAT_0000_2e88_bus_state = -6;
          DAT_0000_2dfe_bus_repeat_wait = '\0';
          DAT_0000_2e80_bus_retry = 1;
        }
      }
      else if (DAT_0000_2e88_bus_state == -5) {
        if (DAT_0000_2e85_bus_node_now < 0x60) {
          if (DAT_0000_2e85_bus_node_now == 0) goto LAB_f000_8103;
        }
        else {
          DAT_0000_2e88_bus_state = -2;
          DAT_0000_2e85_bus_node_now = 0;
          DAT_0000_2e80_bus_retry = 1;
          DAT_0000_2df8_bus_tx_length = 0;
        }
      }
      else {
LAB_f000_8103:
        DAT_0000_2e84_bus_node_asked = 0xff;
        DAT_0000_2e88_bus_state = -6;
        DAT_0000_2e85_bus_node_now = 0;
        DAT_0000_2df8_bus_tx_length = 0;
        DAT_0000_2df6_bus_tx_next = 0;
      }
      DAT_0000_2e86_bus_rx_length = 0xff;
      DAT_0000_2e83_bus_rx_position = DAT_0000_2e87_bus_rx_end;
      DAT_0000_2e81_bus_checksum = '\0';
    }
LAB_f000_83b8:
    out(0xf810,local_3);
    bVar1 = in(0xf816);
    bVar1 = bVar1 & 0xfd;
    uVar2 = 0xf816;
    goto LAB_f000_83c8;
  }
  if (DAT_0000_2dfd_bus_state_ticks == 0) {
    out(0xf812,0x31);
    DAT_0000_2d53_bus_tx_step = '\0';
    goto LAB_f000_8142;
  }
  if ((1 < DAT_0000_2dfd_bus_state_ticks) && (DAT_0000_2dfd_bus_state_ticks < 3)) {
    out(0x202,1);
    if (DAT_0000_2e88_bus_state == -2) {
      local_3 = ((undefined1 *)&DAT_0000_2dd6_bus_nodes)[DAT_0000_2df8_bus_tx_length];
      DAT_0000_2e84_bus_node_asked = ((undefined1 *)&DAT_0000_2dd6_bus_nodes)[DAT_0000_2df8_bus_tx_length];
      if (((undefined1 *)&DAT_0000_2dd6_bus_nodes)[DAT_0000_2df8_bus_tx_length] != '\0') {
        if (DAT_0000_2d53_bus_tx_step == '\0') {
          DAT_0000_2dfd_bus_state_ticks = DAT_0000_2dfd_bus_state_ticks - 1;
LAB_f000_81b2:
          DAT_0000_2df8_bus_tx_length = DAT_0000_2df8_bus_tx_length + 1;
        }
        goto LAB_f000_81b6;
      }
      local_3 = 0xfe;
      DAT_0000_2e88_bus_state = -4;
      DAT_0000_2dfd_bus_state_ticks = 0;
      DAT_0000_2e80_bus_retry = 1;
    }
    else if (DAT_0000_2e88_bus_state == -5) {
      if (DAT_0000_2d53_bus_tx_step == '\0') {
        DAT_0000_2dfd_bus_state_ticks = DAT_0000_2dfd_bus_state_ticks - 1;
        local_3 = 0xfb;
      }
      else {
        if (((undefined1 *)&DAT_0000_2dd6_bus_nodes)[DAT_0000_2df8_bus_tx_length] != '\0') {
          local_3 = ((undefined1 *)&DAT_0000_2dd6_bus_nodes)[DAT_0000_2df8_bus_tx_length];
          goto LAB_f000_81b2;
        }
        local_3 = DAT_0000_2e85_bus_node_now + 0x21;
        DAT_0000_2e85_bus_node_now = DAT_0000_2e85_bus_node_now + 1;
        if (0x5f < DAT_0000_2e85_bus_node_now) {
          local_3 = 0xfd;
        }
      }
LAB_f000_81b6:
      DAT_0000_2d53_bus_tx_step = DAT_0000_2d53_bus_tx_step + '\x01';
    }
    else if ((DAT_0000_2e88_bus_state == -3) || (DAT_0000_2e88_bus_state == -0xb)) {
      local_3 = DAT_0000_2e82_bus_own_address;
    }
    else if (DAT_0000_2e88_bus_state == -6) {
      local_3 = 0xfa;
    }
    else if (DAT_0000_2e88_bus_state == -4) {
      local_3 = DAT_0000_2e85_bus_node_now;
    }
    else if (DAT_0000_2e88_bus_state == -0xf) {
      bVar1 = DAT_0000_2dfd_bus_state_ticks - 1;
      if (DAT_0000_2d53_bus_tx_step == '\0') {
        local_3 = 0xf1;
        DAT_0000_2dfd_bus_state_ticks = bVar1;
      }
      else if (DAT_0000_2d53_bus_tx_step == '\x01') {
        DAT_0000_2df8_bus_tx_length = *(char *)(DAT_0000_2df7_bus_tx_read + 0x2954) + 2;
        DAT_0000_2df6_bus_tx_next = DAT_0000_2df7_bus_tx_read;
        DAT_0000_2e81_bus_checksum = '\0';
        DAT_0000_2dfd_bus_state_ticks = bVar1;
      }
      else if (DAT_0000_2df8_bus_tx_length == 0) {
        local_3 = -DAT_0000_2e81_bus_checksum;
      }
      else {
        DAT_0000_2e81_bus_checksum = DAT_0000_2e81_bus_checksum + *(char *)(DAT_0000_2df6_bus_tx_next + 0x2954);
        local_3 = *(byte *)(DAT_0000_2df6_bus_tx_next + 0x2954);
        DAT_0000_2df6_bus_tx_next = DAT_0000_2df6_bus_tx_next + 1;
        DAT_0000_2dfd_bus_state_ticks = bVar1;
        if (0x7f < DAT_0000_2df6_bus_tx_next) {
          DAT_0000_2df6_bus_tx_next = 0;
        }
      }
      DAT_0000_2d53_bus_tx_step = DAT_0000_2d53_bus_tx_step + '\x01';
      DAT_0000_2df8_bus_tx_length = DAT_0000_2df8_bus_tx_length - 1;
    }
    else if (DAT_0000_2e88_bus_state == -7) {
      local_3 = 0xf9;
    }
LAB_f000_8142:
    DAT_0000_2dfd_bus_state_ticks = DAT_0000_2dfd_bus_state_ticks + 1;
    goto LAB_f000_83b8;
  }
  DAT_0000_2dfd_bus_state_ticks = DAT_0000_2dfd_bus_state_ticks + 1;
  if (DAT_0000_2dfd_bus_state_ticks < 5) goto LAB_f000_83b8;
  out(0x202,0);
  if (DAT_0000_2e88_bus_state == -6) {
    if (DAT_0000_2e82_bus_own_address == 0x20) {
      DAT_0000_2dfd_bus_state_ticks = 0;
      DAT_0000_2dd4_bus_timer_on = '\0';
      if (DAT_0000_2e80_bus_retry == 0) {
        DAT_0000_2e88_bus_state = -5;
        DAT_0000_2df8_bus_tx_length = 1;
      }
      else {
        DAT_0000_2e80_bus_retry = DAT_0000_2e80_bus_retry + 1;
        if (DAT_0000_2e80_bus_retry < 0xb) {
          DAT_0000_2e88_bus_state = -2;
          DAT_0000_2df8_bus_tx_length = 0;
        }
        else {
          DAT_0000_2e80_bus_retry = 0;
        }
      }
    }
    else {
      DAT_0000_2dd4_bus_timer_on = '\x01';
      DAT_0000_2dfd_bus_state_ticks = 0x65;
    }
    DAT_0000_2e85_bus_node_now = 0;
LAB_f000_8341:
    bVar1 = in(0xf816);
    bVar1 = bVar1 & 0xfd;
    uVar2 = 0xf816;
  }
  else {
    if (DAT_0000_2e88_bus_state == -5) {
      DAT_0000_2dfd_bus_state_ticks = 0xb;
LAB_f000_8358:
      DAT_0000_2dd4_bus_timer_on = '\x01';
      goto LAB_f000_8341;
    }
    if (DAT_0000_2e88_bus_state == -2) {
      DAT_0000_2dfd_bus_state_ticks = 0x33;
      goto LAB_f000_8358;
    }
    if (DAT_0000_2e88_bus_state == -4) {
      DAT_0000_2e88_bus_state = -0xd;
      DAT_0000_2dd4_bus_timer_on = '\x01';
      DAT_0000_2dfe_bus_repeat_wait = '\x01';
      DAT_0000_2dfd_bus_state_ticks = 0x1f;
      goto LAB_f000_8341;
    }
    if (DAT_0000_2e88_bus_state == -0xf) {
      DAT_0000_2dfd_bus_state_ticks = 0xb;
      DAT_0000_2e88_bus_state = -0x10;
      goto LAB_f000_8358;
    }
    if (DAT_0000_2e88_bus_state == -7) {
      DAT_0000_2e88_bus_state = -0xd;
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
  ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] = uVar1;
  bVar2 = in(0xf812);
  if ((bVar2 & 0x38) != 0) {
    out(0xf812,0x35);
    DAT_0000_2e83_bus_rx_position = DAT_0000_2e87_bus_rx_end;
    if (DAT_0000_2e88_bus_state == -0x10) {
      DAT_0000_2e88_bus_state = -0xf;
      DAT_0000_2dfd_bus_state_ticks = '\0';
      DAT_0000_2dd4_bus_timer_on = '\0';
    }
    ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e87_bus_rx_end] = 0;
  }
  out(0xf800,0x26);
  DAT_0000_2e81_bus_checksum = DAT_0000_2e81_bus_checksum + ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position];
  if (DAT_0000_2dd4_bus_timer_on != '\0') {
    DAT_0000_2dfd_bus_state_ticks = DAT_0000_2dfd_bus_state_ticks + '\x01';
  }
  if (((DAT_0000_2e83_bus_rx_position == DAT_0000_2e87_bus_rx_end) && (DAT_0000_2e86_bus_rx_length == 0xff)) &&
     (((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] != '\0')) {
    DAT_0000_2e81_bus_checksum = '\0';
    DAT_0000_2dfd_bus_state_ticks = '3';
    DAT_0000_2dd4_bus_timer_on = '\x01';
    if ((((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == -6) && (DAT_0000_2e88_bus_state != -0xc)) {
      DAT_0000_2e85_bus_node_now = 0;
      DAT_0000_2df8_bus_tx_length = 0;
      DAT_0000_2df6_bus_tx_next = '\0';
      if (DAT_0000_2e82_bus_own_address == ' ') {
        DAT_0000_2e88_bus_state = -6;
LAB_f000_84b9:
        DAT_0000_2dfd_bus_state_ticks = '\0';
        DAT_0000_2dd4_bus_timer_on = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      else if (DAT_0000_2e80_bus_retry == '\0') {
        DAT_0000_2e88_bus_state = -0xb;
      }
      else {
        DAT_0000_2e88_bus_state = -3;
      }
    }
    else if (DAT_0000_2e88_bus_state == -0xd) {
      if (((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == DAT_0000_2e82_bus_own_address) {
        if (DAT_0000_2df7_bus_tx_read == DAT_0000_2d52_bus_tx_write) {
          DAT_0000_2e88_bus_state = -4;
        }
        else {
          DAT_0000_2e88_bus_state = -0xf;
        }
        DAT_0000_2e80_bus_retry = '\x01';
        DAT_0000_2dfe_bus_repeat_wait = '\0';
        goto LAB_f000_84b9;
      }
      if (((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == -0xf) {
        DAT_0000_2e88_bus_state = -0xc;
        DAT_0000_2e80_bus_retry = '\x01';
      }
      else if ((0x7f < (byte)((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position]) &&
              (DAT_0000_2dfe_bus_repeat_wait != '\0')) {
        DAT_0000_2dfd_bus_state_ticks = '\x01';
        goto LAB_f000_87f0;
      }
      DAT_0000_2dfe_bus_repeat_wait = '\0';
    }
    else if (DAT_0000_2e88_bus_state == -3) {
      if (((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == DAT_0000_2e82_bus_own_address) {
        if (DAT_0000_2df6_bus_tx_next != DAT_0000_2e82_bus_own_address) {
          DAT_0000_2df6_bus_tx_next = DAT_0000_2e82_bus_own_address;
          goto LAB_f000_84b9;
        }
      }
      else if (((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == -2) {
LAB_f000_85a3:
        DAT_0000_2e88_bus_state = -0xd;
      }
      else if (DAT_0000_2df6_bus_tx_next != DAT_0000_2e82_bus_own_address) {
        DAT_0000_2e85_bus_node_now = ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position];
      }
    }
    else if (DAT_0000_2e88_bus_state == -0xb) {
      if ((((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == -5) && (DAT_0000_2df8_bus_tx_length != 0xfd)) {
        DAT_0000_2df8_bus_tx_length = 0xfb;
      }
      else if ((DAT_0000_2df8_bus_tx_length == 0xfb) &&
              (DAT_0000_2df8_bus_tx_length = 0, ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == DAT_0000_2e82_bus_own_address)) {
        DAT_0000_2dfd_bus_state_ticks = '\0';
        DAT_0000_2dd4_bus_timer_on = '\0';
        DAT_0000_2df8_bus_tx_length = 0xfd;
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      if (((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == -3) {
        DAT_0000_2e88_bus_state = -3;
        DAT_0000_2e80_bus_retry = '\x01';
      }
    }
    else if (DAT_0000_2e88_bus_state == -5) {
      DAT_0000_2dfd_bus_state_ticks = '\0';
      DAT_0000_2dd4_bus_timer_on = '\0';
      if (DAT_0000_2e85_bus_node_now == 0) {
        if (*(char *)(DAT_0000_2df8_bus_tx_length + 0x29d5) != ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position])
        goto LAB_f000_8698;
      }
      else if ((uint)(byte)((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == DAT_0000_2e85_bus_node_now + 0x20) {
        ((undefined1 *)&DAT_0000_2dd6_bus_nodes)[DAT_0000_2df8_bus_tx_length] =
             ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position];
        DAT_0000_2df8_bus_tx_length = DAT_0000_2df8_bus_tx_length + 1;
        ((undefined1 *)&DAT_0000_2dd6_bus_nodes)[DAT_0000_2df8_bus_tx_length] = 0;
      }
      else {
LAB_f000_8698:
        DAT_0000_2e88_bus_state = -6;
      }
    }
    else if (DAT_0000_2e88_bus_state == -0x10) {
      DAT_0000_2e88_bus_state = -0xf;
      DAT_0000_2dfd_bus_state_ticks = '\0';
      DAT_0000_2dd4_bus_timer_on = '\0';
    }
    else if (DAT_0000_2e88_bus_state == -0xc) {
      DAT_0000_2dfa_bus_rx_left = ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] + '\x01';
      DAT_0000_2e86_bus_rx_length = ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position];
      DAT_0000_2e81_bus_checksum = ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position];
    }
    else if (DAT_0000_2e88_bus_state == -0xe) {
      if ((((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] == -0xf) && (DAT_0000_2d53_bus_tx_step != -0xc)) {
        DAT_0000_2d53_bus_tx_step = -0xf;
      }
      else if (DAT_0000_2d53_bus_tx_step == -0xf) {
        DAT_0000_2d53_bus_tx_step = -0xc;
        DAT_0000_2dfa_bus_rx_left = ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] + '\x01';
      }
      else {
        if (DAT_0000_2d53_bus_tx_step != -0xc) {
          if (((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] != DAT_0000_2e82_bus_own_address) goto LAB_f000_85a3;
          if (DAT_0000_2df7_bus_tx_read == DAT_0000_2d52_bus_tx_write) {
            DAT_0000_2e88_bus_state = -4;
          }
          else {
            DAT_0000_2e88_bus_state = -0xf;
          }
          goto LAB_f000_84b9;
        }
        if (DAT_0000_2dfa_bus_rx_left == '\0') {
          DAT_0000_2e86_bus_rx_length = 0xff;
          DAT_0000_2e83_bus_rx_position = DAT_0000_2e87_bus_rx_end;
          DAT_0000_2e81_bus_checksum = '\0';
          ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e87_bus_rx_end] = 0;
          DAT_0000_2d53_bus_tx_step = '\0';
        }
        DAT_0000_2dfa_bus_rx_left = DAT_0000_2dfa_bus_rx_left + -1;
      }
    }
    else if (DAT_0000_2e88_bus_state == -2) {
      DAT_0000_2dfd_bus_state_ticks = '\0';
      DAT_0000_2dd4_bus_timer_on = '\0';
      DAT_0000_2e85_bus_node_now = ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position];
      if (((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position] !=
          ((undefined1 *)&DAT_0000_2dd6_bus_nodes)[DAT_0000_2df8_bus_tx_length]) {
        DAT_0000_2e88_bus_state = -6;
        DAT_0000_2e85_bus_node_now = 0;
        DAT_0000_2df6_bus_tx_next = '\0';
      }
    }
  }
LAB_f000_87f0:
  if (DAT_0000_2e86_bus_rx_length < 0x41) {
    if (DAT_0000_2dfa_bus_rx_left == '\0') {
      if ((DAT_0000_2e81_bus_checksum == '\0') && (3 < DAT_0000_2dfb_bus_rx_room)) {
        DAT_0000_2e87_bus_rx_end = DAT_0000_2e83_bus_rx_position;
        DAT_0000_2e88_bus_state = -0xe;
      }
      else {
        DAT_0000_2dfd_bus_state_ticks = '\0';
        DAT_0000_2e88_bus_state = -7;
        DAT_0000_2dd4_bus_timer_on = '\0';
        out(0xf810,0);
        bVar2 = in(0xf816);
        out(0xf816,bVar2 & 0xfd);
      }
      DAT_0000_2e86_bus_rx_length = 0xff;
      DAT_0000_2e83_bus_rx_position = DAT_0000_2e87_bus_rx_end;
      DAT_0000_2e81_bus_checksum = '\0';
      ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e87_bus_rx_end] = 0;
    }
  }
  else {
    if (DAT_0000_2e86_bus_rx_length == 0xff) goto LAB_f000_888a;
    if (DAT_0000_2dfa_bus_rx_left == '\0') {
      DAT_0000_2e86_bus_rx_length = 0xff;
      DAT_0000_2e83_bus_rx_position = DAT_0000_2e87_bus_rx_end;
      DAT_0000_2e81_bus_checksum = '\0';
      ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e87_bus_rx_end] = 0;
      DAT_0000_2e88_bus_state = -0xe;
    }
  }
  DAT_0000_2dfa_bus_rx_left = DAT_0000_2dfa_bus_rx_left + -1;
LAB_f000_888a:
  if (DAT_0000_2e86_bus_rx_length < 0x41) {
    if (DAT_0000_2e83_bus_rx_position < DAT_0000_2dfc_bus_rx_read) {
      cVar3 = -DAT_0000_2e83_bus_rx_position;
    }
    else {
      cVar3 = -0x80 - DAT_0000_2e83_bus_rx_position;
    }
    DAT_0000_2dfb_bus_rx_room = DAT_0000_2dfc_bus_rx_read + cVar3;
    if (DAT_0000_2dfb_bus_rx_room == 0) {
      DAT_0000_2dfb_bus_rx_room = 0x7f;
    }
    if (DAT_0000_2dfb_bus_rx_room < 3) {
      DAT_0000_2e81_bus_checksum = DAT_0000_2e81_bus_checksum - ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2e83_bus_rx_position];
    }
    else {
      DAT_0000_2e83_bus_rx_position = DAT_0000_2e83_bus_rx_position + 1;
      if (DAT_0000_2e83_bus_rx_position == 0x80) {
        DAT_0000_2e83_bus_rx_position = 0;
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
  DAT_0000_2e82_bus_own_address = param_1;
  DAT_0000_2e85_bus_node_now = 1;
  out(0xffe9,0x40);
  DAT_0000_2e83_bus_rx_position = 0;
  DAT_0000_2df6_bus_tx_next = 0;
  DAT_0000_2dfc_bus_rx_read = 0;
  DAT_0000_2e87_bus_rx_end = 0;
  DAT_0000_2df7_bus_tx_read = 0;
  DAT_0000_2d52_bus_tx_write = 0;
  DAT_0000_2e86_bus_rx_length = 0xff;
  in(0xf810);
  DAT_0000_2e88_bus_state = 0xfa;
  DAT_0000_2dfd_bus_state_ticks = param_1 != ' ';
  if (DAT_0000_2dfd_bus_state_ticks) {
    out(0x202,0);
  }
  else {
    out(0x202,1);
  }
  DAT_0000_2dd4_bus_timer_on = DAT_0000_2dfd_bus_state_ticks;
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
    local_4 = ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2dfc_bus_rx_read];
    while ((local_3 < local_4 && (DAT_0000_2dfc_bus_rx_read != DAT_0000_2e87_bus_rx_end))) {
      DAT_0000_2dfc_bus_rx_read = DAT_0000_2dfc_bus_rx_read + 1;
      if (DAT_0000_2dfc_bus_rx_read == 0x80) {
        DAT_0000_2dfc_bus_rx_read = 0;
      }
      *(undefined1 *)(iVar4 + (uint)local_3) = ((undefined1 *)&DAT_0000_2e00_bus_rx_ring)[DAT_0000_2dfc_bus_rx_read];
      local_3 = local_3 + 1;
    }
    iVar1 = (uint)extraout_AH << 8;
    DAT_0000_2dfc_bus_rx_read = DAT_0000_2dfc_bus_rx_read + 1;
    if (DAT_0000_2dfc_bus_rx_read == 0x80) {
      DAT_0000_2dfc_bus_rx_read = 0;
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
  if (DAT_0000_2dfc_bus_rx_read != DAT_0000_2e87_bus_rx_end) {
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
    uVar5 = F_F8E54_udiv32();
    uVar1 = (uint)uVar5;
  }
  if (uVar2 != 0) {
    uVar1 = -uVar1;
  }
  return uVar1;
}

/* ==== F_F8CA4_lrem_unused f8ba:0104 */
void __stdcall16far F_F8CA4_lrem_unused(void)
{
  int in_AX;
  int in_DX;
  if (in_DX < 0) {
    in_DX = -(uint)(in_AX != 0) - in_DX;
  }
  if (in_DX != 0) {
    F_F8E54_udiv32();
  }
  return;
}

/* ==== F_F8CEF_uldiv_unused f8ba:014f */
uint __stdcall16far F_F8CEF_uldiv_unused(uint param_1,int param_2)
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
    uVar2 = F_F8E54_udiv32();
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}

/* ==== F_F8D15_ulrem_unused f8ba:0175 */
void __stdcall16far F_F8D15_ulrem_unused(undefined2 param_1,int param_2)
{
  int in_DX;
  if ((in_DX != 0) || (param_2 == 0)) {
    F_F8E54_udiv32();
  }
  return;
}

/* ==== F_F8E54_udiv32 f8ba:02b4 */
ulong __cdecl16near F_F8E54_udiv32(void)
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

/* ==== F_F8EBC_abort_message f8ba:031c */
void __cdecl16near F_F8EBC_abort_message(void)
{
  F_F8FEA_divide_error();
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
  DAT_0000_167e_heap_start = 0;
  DAT_0000_1690_stack_size = (undefined1 *)0x2c80;
  DAT_0000_168e_stack_top = 0x1000;
  puVar8 = (undefined2 *)&DAT_0000_0402;
  for (iVar3 = 0xcad; iVar3 != 0; iVar3 = iVar3 + -1) {
    puVar1 = puVar8;
    puVar8 = puVar8 + 1;
    *puVar1 = 0;
  }
  DAT_0000_407e = 0x8f24;
  F_F8FAB_set_c_vectors();
  if ((DAT_0000_168e_stack_top & 0xfffe) < 0x40) {
    pcVar5 = (char *)s_Invalid_stack_size_0000_1698;
    uVar4 = 0x15;
    puVar8 = (undefined2 *)(undefined1 *)0x3c80;
  }
  else {
    puVar8 = (undefined2 *)&DAT_0000_407e;
    DAT_0000_407e = 0;
    DAT_0000_1682_heap_2 = 0x408;
    DAT_0000_1680_heap_1 = 0;
    uVar6 = DAT_0000_1696_c_start_value - 0x407;
    if (DAT_0000_1696_c_start_value + 1U < 0x408 || uVar6 == 0) {
      pcVar5 = (char *)s_Insufficient_memory_0000_16ad;
      uVar4 = 0x16;
    }
    else {
      uVar4 = 4;
      DAT_0000_1684_heap_3 = uVar6 * 0x10;
      DAT_0000_1686_heap_4 = uVar6 >> 0xc;
      pcVar5 = (char *)0x0;
      DAT_0000_407e = 0xf993;
      DAT_0000_407c = 0x8f7e;
      DAT_0000_407e = F_F9118_call_main();
      DAT_0000_407c = 0xf911;
      uVar9 = 0xf919;
      DAT_0000_407a = 0x8f84;
      F_F9198_exit();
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
             F_F9EA6_dos_exit((undefined1 *)*(undefined2 *)((int)puVar8 + -8),
                     *(undefined2 *)((int)puVar8 + -6),*(int *)((int)puVar8 + -4),
                     *(int *)((int)puVar8 + -2));
    uVar4 = *(undefined2 *)((int)puVar8 + -8);
    puVar7 = (undefined1 *)((int)puVar8 + (-4 - (int)puVar2));
    if ((puVar2 <= (undefined1 *)((int)puVar8 + -4)) && (DAT_0000_1690_stack_size <= puVar7)) break;
    pcVar5 = (char *)s_____STACK_OVERFLOW_____0000_16c3;
    uVar4 = 0x19;
    puVar8 = (undefined2 *)((int)puVar8 + -4);
  }
  *(undefined2 *)(puVar7 + -2) = *(undefined2 *)((int)puVar8 + -6);
  *(undefined2 *)(puVar7 + -4) = uVar4;
  return;
}

/* ==== F_F8FAB_set_c_vectors f8ba:040b */
void __cdecl16near F_F8FAB_set_c_vectors(void)
{
  return;
}

/* ==== F_F8FEA_divide_error f8ba:044a */
void __cdecl16far F_F8FEA_divide_error(void)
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
    F_F9EA6_dos_exit((char *)s_Warning__memory_at_addr_0_modifi_0000_16de,0x40,0x43,0);
  }
  return;
}

/* ==== F_F900C_write_message f8ba:046c */
void __cdecl16far
F_F900C_write_message(undefined2 param_1,undefined2 *param_2,undefined2 param_3,undefined2 *param_4,uint param_5)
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

/* ==== F_F902D_c_lib_ret_1 f8ba:048d */
undefined2 __cdecl16far F_F902D_c_lib_ret_1(void)
{
  return 3;
}

/* ==== F_F9035_c_lib_ret_2 f8ba:0495 */
undefined2 __cdecl16far F_F9035_c_lib_ret_2(void)
{
  return 0;
}

/* ==== F_F9040_c_lib_unused_halt f8ba:04a0 */
void __cdecl16near F_F9040_c_lib_unused_halt(void)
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

/* ==== F_F90BF_c_lib_unused_2 f8ba:051f */
void __cdecl16far F_F90BF_c_lib_unused_2(void)
{
  F_F9EA6_dos_exit((undefined1 *)(undefined2 *)&DAT_0000_040c_pc_alive,0xf8ba,0x22,1);
  F_F90FF_c_lib_unused_3();
  return;
}

/* ==== F_F90FF_c_lib_unused_3 f90d:002f */
void __cdecl16far F_F90FF_c_lib_unused_3(void)
{
  F_F9EA6_dos_exit((undefined1 *)(undefined2 *)&DAT_0000_040c_pc_alive,0xf90d,0x22,1);
  return;
}

/* ==== F_F9118_call_main f911:0008 */
void __cdecl16far F_F9118_call_main(void)
{
  DAT_0000_3024 = 1;
  DAT_0000_3026 = 0;
  DAT_0000_3054 = (undefined2 *)&DAT_0000_3054;
  DAT_0000_3056 = 0x40;
  DAT_0000_305a_c_heap_variables = (undefined2 *)&DAT_0000_3054;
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
  F_F9198_exit();
  return;
}

/* ==== F_F9198_exit f919:0008 */
void __cdecl16far F_F9198_exit(void)
{
  int iVar1;
  undefined2 *puVar2;
  F_F991F_run_atexit();
  iVar1 = 0;
  puVar2 = (undefined2 *)0x2b2e;
  do {
    if ((*(byte *)(puVar2 + 5) & 3) != 0) {
      F_F91D0_run_exit_list((undefined2 *)CONCAT22(0x40,puVar2));
    }
    puVar2 = puVar2 + 6;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x14);
  F_F8EBC_abort_message();
  return;
}

/* ==== F_F91D0_run_exit_list f91d:0000 */
undefined2 __cdecl16far F_F91D0_run_exit_list(undefined2 *param_1)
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
      uVar3 = F_F9848_flush_all(param_1);
    }
    if ((*(byte *)(puVar2 + 5) & 8) != 0) {
      F_F9451_free(puVar2[3],puVar2[4]);
      *(byte *)(puVar2 + 5) = *(byte *)(puVar2 + 5) & 0xf7;
    }
    iVar1 = F_F926A_c_lib_ret_3();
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

/* ==== F_F926A_c_lib_ret_3 f926:000a */
undefined2 __cdecl16far F_F926A_c_lib_ret_3(void)
{
  return 0;
}

/* ==== F_F926E_heap_lock f926:000e */
int __cdecl16far F_F926E_heap_lock(uint param_1,uint param_2)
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

/* ==== F_F928E_heap_unlock f926:002e */
uint __cdecl16far F_F928E_heap_unlock(uint param_1)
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

/* ==== F_F92B8_malloc_unused f926:0058 */
int __cdecl16far F_F92B8_malloc_unused(uint param_1)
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
    uVar11 = (undefined2)((ulong)_DAT_0000_305a_c_heap_variables >> 0x10);
    puVar10 = (uint *)_DAT_0000_305a_c_heap_variables;
    local_a = _DAT_0000_305a_c_heap_variables;
    if (DAT_0000_305e == '\0') {
      do {
        puVar1 = (uint *)*puVar10;
        uVar8 = puVar10[1];
        local_6 = (uint *)CONCAT22(uVar8,puVar1);
        if (uVar4 <= puVar1[2]) {
          uVar11 = (undefined2)((ulong)local_a >> 0x10);
          if (uVar3 + 3 < puVar1[2]) {
            lVar12 = (ulong)uVar4 * 6;
            uVar3 = F_F926E_heap_lock((uint)puVar1,uVar8);
            uVar3 = F_F928E_heap_unlock(uVar3);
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
          _DAT_0000_305a_c_heap_variables = local_a;
          uVar3 = F_F926E_heap_lock((uint)puVar1,uVar8);
          uVar3 = F_F928E_heap_unlock(uVar3);
          return uVar3 + 6;
        }
        iVar5 = F_F926E_heap_lock((uint)puVar1,uVar8);
        uVar7 = uVar8;
        iVar6 = F_F926E_heap_lock((uint)DAT_0000_305a_c_heap_variables,DAT_0000_305c);
        if ((uVar7 == uVar8) && (iVar5 == iVar6)) {
          uVar8 = 0x80;
          if (0x7f < uVar4) {
            uVar8 = uVar4;
          }
          uVar9 = (uint)((ulong)uVar8 * 6 >> 0x10);
          uVar7 = F_F97C8_sbrk_unused((uint)((ulong)uVar8 * 6));
          if ((uVar9 == 0xffff) && (uVar7 == 0xffff)) {
            return 0;
          }
          *(uint *)(uVar7 + 4) = uVar8;
          uVar8 = F_F926E_heap_lock(uVar7,uVar9);
          uVar8 = F_F928E_heap_unlock(uVar8);
          F_F9451_free(uVar8 + 6,uVar9);
          local_6 = _DAT_0000_305a_c_heap_variables;
        }
        uVar11 = (undefined2)((ulong)local_6 >> 0x10);
        local_a = local_6;
        puVar10 = (uint *)local_6;
      } while( true );
    }
  }
  return 0;
}

/* ==== F_F9451_free f926:01f1 */
void __cdecl16far F_F9451_free(uint param_1,uint param_2)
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
  uVar1 = F_F926E_heap_lock(param_1,param_2);
  uVar9 = in_DX - (uint)(uVar1 < 6);
  puVar2 = (uint *)F_F928E_heap_unlock(uVar1 - 6);
  local_6 = (uint *)CONCAT22(uVar9,puVar2);
  local_a = _DAT_0000_305a_c_heap_variables;
  uVar1 = uVar9;
  do {
    uVar3 = F_F926E_heap_lock((uint)puVar2,uVar9);
    uVar13 = uVar1;
    uVar4 = F_F926E_heap_lock((uint)(uint *)local_a,local_a._2_2_);
    if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
      uVar3 = F_F926E_heap_lock((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_F926E_heap_lock(*local_a,((uint *)local_a)[1]);
      if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_9587;
    }
    uVar3 = F_F926E_heap_lock((uint)(uint *)local_a,local_a._2_2_);
    uVar13 = uVar1;
    uVar4 = F_F926E_heap_lock(*local_a,((uint *)local_a)[1]);
    if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar4 <= uVar3)))) {
      uVar3 = F_F926E_heap_lock((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_F926E_heap_lock((uint)(uint *)local_a,local_a._2_2_);
      if ((uVar1 < uVar13) || ((uVar13 == uVar1 && (uVar4 <= uVar3)))) {
LAB_f000_9587:
        lVar14 = (ulong)puVar2[2] * 6;
        uVar1 = F_F926E_heap_lock((uint)puVar2,uVar9);
        uVar3 = F_F928E_heap_unlock(uVar1);
        uVar10 = (uint)((ulong)lVar14 >> 0x10);
        uVar3 = uVar3 + (int)lVar14;
        lVar14 = (ulong)((uint *)local_a)[2] * 6;
        uVar1 = F_F926E_heap_lock((uint)(uint *)local_a,local_a._2_2_);
        uVar4 = F_F928E_heap_unlock(uVar1);
        uVar11 = (uint)((ulong)lVar14 >> 0x10);
        uVar4 = uVar4 + (int)lVar14;
        uVar1 = uVar11;
        uVar5 = F_F926E_heap_lock((uint)puVar2,uVar9);
        uVar13 = uVar1;
        uVar6 = F_F926E_heap_lock(uVar4,uVar11);
        if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
          uVar5 = F_F926E_heap_lock(uVar3,uVar10);
          uVar13 = uVar1;
          uVar6 = F_F926E_heap_lock(uVar4,uVar11);
          if (uVar1 < uVar13) {
            DAT_0000_305e = 1;
            return;
          }
          if ((uVar13 == uVar1) && (uVar6 < uVar5)) {
            DAT_0000_305e = 1;
            return;
          }
        }
        uVar5 = F_F926E_heap_lock((uint)puVar2,uVar9);
        uVar13 = uVar1;
        uVar6 = F_F926E_heap_lock(*local_a,((uint *)local_a)[1]);
        if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar5 < uVar6)))) {
          uVar5 = F_F926E_heap_lock(uVar3,uVar10);
          uVar13 = uVar1;
          uVar6 = F_F926E_heap_lock(*local_a,((uint *)local_a)[1]);
          if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 < uVar5)))) {
            DAT_0000_305e = 1;
            return;
          }
        }
        iVar7 = F_F926E_heap_lock((uint)puVar2,uVar9);
        uVar13 = uVar1;
        iVar8 = F_F926E_heap_lock(*local_a,((uint *)local_a)[1]);
        if ((uVar13 != uVar1) || (iVar7 != iVar8)) {
          uVar5 = F_F926E_heap_lock((uint)puVar2,uVar9);
          uVar13 = uVar1;
          uVar6 = F_F926E_heap_lock((uint)(uint *)local_a,local_a._2_2_);
          if ((uVar1 <= uVar13) && ((uVar13 != uVar1 || (uVar6 <= uVar5)))) {
            uVar5 = F_F926E_heap_lock(uVar3,uVar10);
            uVar13 = uVar1;
            uVar6 = F_F926E_heap_lock(uVar4,uVar11);
            if (uVar13 <= uVar1) {
              if (uVar13 != uVar1) {
                _DAT_0000_305a_c_heap_variables = local_a;
                return;
              }
              if (uVar5 <= uVar6) {
                _DAT_0000_305a_c_heap_variables = local_a;
                return;
              }
            }
          }
          iVar7 = F_F926E_heap_lock(uVar3,uVar10);
          uVar3 = uVar1;
          iVar8 = F_F926E_heap_lock(*local_a,((uint *)local_a)[1]);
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
          iVar7 = F_F926E_heap_lock(uVar4,uVar11);
          uVar13 = uVar1;
          iVar8 = F_F926E_heap_lock((uint)puVar2,uVar9);
          if ((uVar13 == uVar1) && (iVar7 == iVar8)) {
            ((uint *)local_a)[2] = ((uint *)local_a)[2] + puVar2[2];
            uVar9 = puVar2[1];
            puVar2 = (uint *)*local_6;
          }
          *local_a = (uint)puVar2;
          ((uint *)local_a)[1] = uVar9;
        }
        _DAT_0000_305a_c_heap_variables = local_a;
        return;
      }
      uVar3 = F_F926E_heap_lock((uint)puVar2,uVar9);
      uVar13 = uVar1;
      uVar4 = F_F926E_heap_lock(*local_a,((uint *)local_a)[1]);
      if ((uVar13 <= uVar1) && ((uVar13 != uVar1 || (uVar3 <= uVar4)))) goto LAB_f000_9587;
    }
    uVar1 = ((uint *)local_a)[1];
    local_a = (uint *)CONCAT22(uVar1,(uint *)*local_a);
  } while( true );
}

/* ==== F_F97C8_sbrk_unused f97c:0008 */
uint __cdecl16far F_F97C8_sbrk_unused(uint param_1)
{
  uint uVar1;
  bool bVar2;
  uVar1 = DAT_0000_1680_heap_1;
  if (param_1 != 0) {
    if ((DAT_0000_1686_heap_4 == 0) && (DAT_0000_1684_heap_3 < param_1)) {
      DAT_0000_301e = 0xc;
      uVar1 = 0xffff;
    }
    else {
      bVar2 = DAT_0000_1684_heap_3 < param_1;
      DAT_0000_1684_heap_3 = DAT_0000_1684_heap_3 - param_1;
      DAT_0000_1686_heap_4 = DAT_0000_1686_heap_4 - (uint)bVar2;
      if (DAT_0000_1680_heap_1 + param_1 < DAT_0000_1680_heap_1) {
        DAT_0000_1682_heap_2 = DAT_0000_1682_heap_2 + 0x1000;
      }
      _DAT_0000_1680_heap_1 = CONCAT22(DAT_0000_1682_heap_2,DAT_0000_1680_heap_1 + param_1);
    }
  }
  return uVar1;
}

/* ==== F_F9848_flush_all f984:0008 */
/* BRANCH LOST at F984:0082 (other way: sub ax, ax) */
undefined2 __cdecl16far F_F9848_flush_all(int *param_1)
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
    F_F98C8_restore_vectors((int)*(char *)((int)piVar4 + 0xb),
            (undefined1 *)CONCAT22(piVar4[4],(undefined1 *)piVar4[3]),iVar1 - iVar2);
  }
  *(byte *)(piVar4 + 5) = *(byte *)(piVar4 + 5) | 0x20;
  return 0xffff;
}

/* ==== F_F98C8_restore_vectors f98c:0008 */
int __cdecl16far F_F98C8_restore_vectors(undefined2 param_1,undefined1 *param_2,int param_3)
{
  undefined1 *puVar1;
  int iVar2;
  for (iVar2 = param_3; puVar1 = param_2, iVar2 != 0; iVar2 = iVar2 + -1) {
    param_2 = (undefined1 *)CONCAT22(param_2._2_2_,(undefined1 *)param_2 + 1);
    DAT_0000_040a_c_vector_save = *puVar1;
  }
  return param_3;
}

/* ==== F_F98F2_atexit_unused f98c:0032 */
undefined2 __cdecl16far F_F98F2_atexit_unused(undefined2 param_1,undefined2 param_2)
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

/* ==== F_F991F_run_atexit f98f:002f */
void __cdecl16far F_F991F_run_atexit(void)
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
  pcVar2 = (char *)F_F9035_c_lib_ret_2();
  local_12 = (char *)CONCAT22(in_DX,pcVar2);
  if (*local_12 != -1) {
    bVar1 = true;
    while (bVar1) {
      local_8 = local_12;
      local_12 = F_F9CD2_stdio_init(local_12,(int *)CONCAT22(unaff_SS,&local_e),
                         (char *)CONCAT22(unaff_SS,&local_3),(int *)CONCAT22(unaff_SS,&local_a));
      local_8 = local_12;
      if (local_3 == -0x7c) {
        F_F99E8_set_arguments((byte *)CONCAT22(local_c,local_e));
        local_12 = local_8;
      }
      else if (local_3 == -0x7a) {
        F_F9A35_set_environment((byte *)CONCAT22(local_c,local_e));
        local_12 = local_8;
      }
      else if (local_3 == -1) {
        bVar1 = false;
      }
      else {
        F_F8EBC_abort_message();
        local_12 = local_8;
      }
    }
  }
  return;
}

/* ==== F_F99E8_set_arguments f993:00b8 */
void __cdecl16near F_F99E8_set_arguments(byte *param_1)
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
  F_F9C87_fatal_error(pbVar2 + 3,uVar3,CONCAT11(pbVar2[1],bVar1),(int *)CONCAT22(unaff_SS,&local_4),
          in_stack_00000006 - 3);
  return;
}

/* ==== F_F9A35_set_environment f993:0105 */
void __cdecl16near F_F9A35_set_environment(byte *param_1)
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
  F_F9B28_parse_environment((char *)CONCAT22(uVar3,pbVar2 + 3),CONCAT11(pbVar2[1],bVar1),(int *)&local_4,unaff_SS,
          (char *)CONCAT22(in_stack_0000000a,in_stack_00000008));
  return;
}

/* ==== F_F9A88_null_check f993:0158 */
undefined1 * __cdecl16near F_F9A88_null_check(undefined1 *param_1)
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
  iVar2 = F_F902D_c_lib_ret_1();
  if (iVar2 != 3) {
    F_F8EBC_abort_message();
  }
  puVar1 = (undefined1 *)param_1;
  param_1 = (undefined1 *)CONCAT22(param_1._2_2_,(undefined1 *)param_1 + 1);
  uVar3 = CONCAT11(puVar1[2],*param_1);
  puVar1 = puVar1 + 3;
  param_1 = (undefined1 *)CONCAT22(param_1._2_2_,puVar1);
  F_F9DEB_find_message(puVar1,param_1._2_2_,(uint *)CONCAT22(unaff_SS,&local_4),
          (uint *)CONCAT22(unaff_SS,&local_6),1);
  F_F9E0F_c_lib_write(local_4,local_6,(int *)CONCAT22(unaff_SS,&local_a));
  bVar4 = CARRY2(local_a,uVar3);
  local_a = local_a + uVar3;
  local_8 = local_8 + bVar4;
  F_F9E37_c_lib_putch(local_a,local_8,(uint *)CONCAT22(unaff_SS,&local_4),(uint *)CONCAT22(unaff_SS,&local_6),1)
  ;
  F_F9D9C_print_error(local_4,local_6,(uint *)CONCAT22(unaff_SS,&param_1),1);
  return param_1;
}

/* ==== F_F9B28_parse_environment f993:01f8 */
char * __cdecl16near
F_F9B28_parse_environment(char *param_1,undefined2 param_2,int *param_3,undefined2 param_4,char *param_5)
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
    DAT_0000_3060_c_environment = 0;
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
        if (DAT_0000_3060_c_environment == 0x14) {
          F_F9C87_fatal_error((undefined1 *)&DAT_0000_3062,0x40,param_2,(int *)CONCAT22(param_4,param_3),0x14);
          DAT_0000_3060_c_environment = 0;
          _DAT_0000_3076 = &DAT_0000_3062;
        }
        pcVar3 = _DAT_0000_3076;
        param_1 = (char *)CONCAT22(param_1._2_2_,(char *)param_1 + 1);
        _DAT_0000_3076 = (char *)CONCAT22(_DAT_0000_3078,DAT_0000_3076 + 1);
        *pcVar3 = *pcVar5;
        DAT_0000_3060_c_environment = DAT_0000_3060_c_environment + 1;
        iVar8 = iVar8 + -1;
      }
    }
    else {
      param_1 = (char *)CONCAT22(uVar7,pcVar4 + 4);
      for (iVar8 = 1; iVar8 <= CONCAT11(cVar2,cVar1); iVar8 = iVar8 + 1) {
        param_1 = F_F9B28_parse_environment(param_1,param_2,param_3,param_4,param_5);
      }
    }
  }
  if (0 < (int)DAT_0000_3060_c_environment) {
    F_F9C87_fatal_error((undefined1 *)&DAT_0000_3062,0x40,param_2,(int *)CONCAT22(param_4,param_3),DAT_0000_3060_c_environment
           );
    DAT_0000_3060_c_environment = 0;
    _DAT_0000_3076 = &DAT_0000_3062;
  }
  return param_1;
}

/* ==== F_F9C87_fatal_error f993:0357 */
void __cdecl16near
F_F9C87_fatal_error(undefined2 param_1,undefined2 param_2,undefined2 param_3,int *param_4,uint param_5)
{
  undefined2 *puVar1;
  undefined2 unaff_SS;
  undefined2 *local_6;
  undefined2 local_4;
  puVar1 = (undefined2 *)*param_4;
  F_F9DEB_find_message(param_1,param_2,(undefined2 *)CONCAT22(unaff_SS,&local_4),
          (undefined2 **)CONCAT22(unaff_SS,&local_6),1);
  F_F900C_write_message(local_4,local_6,param_3,puVar1,param_5);
  *param_4 = (int)puVar1 + param_5;
  return;
}

/* ==== F_F9CD2_stdio_init f993:03a2 */
char * __cdecl16near F_F9CD2_stdio_init(char *param_1,int *param_2,char *param_3,int *param_4)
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
        param_1 = F_F9A88_null_check(param_1);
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

/* ==== F_F9D9C_print_error f993:046c */
void __cdecl16near F_F9D9C_print_error(uint param_1,uint param_2,uint *param_3,int param_4)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  bool bVar4;
  if (param_4 == 0) {
    if (param_1 != 0x40) {
      F_F8EBC_abort_message();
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

/* ==== F_F9DEB_find_message f993:04bb */
void __cdecl16near
F_F9DEB_find_message(undefined2 param_1,undefined2 param_2,undefined2 *param_3,undefined2 *param_4,int param_5)
{
  if (param_5 == 0) {
    param_2 = 0x40;
  }
  *param_3 = param_2;
  *param_4 = param_1;
  return;
}

/* ==== F_F9E0F_c_lib_write f993:04df */
void __cdecl16near F_F9E0F_c_lib_write(uint param_1,uint param_2,int *param_3)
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

/* ==== F_F9E37_c_lib_putch f993:0507 */
void __cdecl16near F_F9E37_c_lib_putch(uint param_1,uint param_2,uint *param_3,uint *param_4,int param_5)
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

/* ==== F_F9E82_c_lib_unused_4 f993:0552 */
/* BRANCH LOST at F993:056F (other way: sub ax, ax) */
undefined2 __cdecl16near F_F9E82_c_lib_unused_4(void)
{
  F_F902D_c_lib_ret_1();
  return 1;
}

/* ==== F_F9EA6_dos_exit f9ea:0006 */
void __cdecl16far F_F9EA6_dos_exit(undefined1 *param_1,undefined2 param_2,int param_3,int param_4)
{
  F_F98C8_restore_vectors(2,(undefined1 *)CONCAT22(param_2,param_1),param_3);
  if (param_4 != 0) {
    F_F8EBC_abort_message();
  }
  return;
}
